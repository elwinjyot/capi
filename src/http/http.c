#include <capi/http.h>
#include <capi/codes.h>
#include <capi/content_types.h>
#include <capi/methods.h>
#include <capi/router.h>
#include "../../src/utils/queue.h"
#include "../../src/utils/slice.h"
#include <errno.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/event.h>
#include <sys/socket.h>
#include <unistd.h>

/**
* Read buf for the length buf_len and return a @ref Slice representing
* a line (ending in `\r\n`, excluding it) in an HTTP header at lnum
* 
* @param[in] buf The buffer containing the bytes to search
* @param[in] buf_len The total number of bytes available
* @param[in] lnum The line number to fetch from the HTTP header
* @return Returns a @ref Slice with correct values if line is found, otherwise returns a @ref Slice {NULL, 0}
*
* @note The @ref Slice points to a buf. It is only valid for the lifetime of the buf. It is not a copy
* of the bytes
*/
static Slice find_line(char *buf, const size_t buf_len, size_t lnum) {
  char *end = buf + buf_len;
  char *start = buf;
  for (size_t i = 0; start < end; i++) {
    char *line_end = memmem(start, end - start, "\r\n", 2);

    if (line_end == NULL || line_end == start)
      break;

    if (lnum == i) {
      size_t line_len = line_end - start;
      return (Slice){start, line_len};
    }

    start = line_end + 2;
  }

  return (Slice){NULL, 0};
}

/**
 * Unpacks a @ref Slice with a valid header key-value pair to a @ref Header struct
 * 
 * @param[in] line @ref Slice struct representing a header line
 * @return @ref Header which represents an HTTP header
 * 
 * @note @ref Header stores @ref Slice which only lives for the lifetime of the address it points to
 * */
static Header parse_header_line(const Slice line) {
  char *end = line.str + line.length;
  char *separator = memchr(line.str, ':', line.length);
  Header header;

  if (separator == NULL) {
    return (Header){0};
  }

  header.key.str = line.str;
  header.key.length = (separator)-line.str;

  char *value = separator + 1;
  while (value < end && *value == ' ')
    value++;

  char *value_end = end;
  while (value_end > value && value_end[-1] == ' ')
    value_end--;

  header.val.str = value;
  header.val.length = value_end - value;
  return header;
}

/**
 * Looks up a header by key (case-insensitive) in a request buffer and
 * returns its value.
 *
 * @param[in] buf The buffer containing the HTTP request
 * @param[in] buf_len The total number of bytes available in buf
 * @param[in] header_lit NUL-terminated header name to search for
 * @return @ref Slice with the header's value if found, otherwise a @ref Slice {NULL, 0}
 *
 * @note Starts searching at line 1, skipping the request line (line 0)
 * @note The returned @ref Slice points into buf and is only valid for its lifetime
 * */
static Slice get_header(char *buf, size_t buf_len, const char *header_lit) {
  size_t lnum = 1;
  while (1) {
    Header header = parse_header_line(find_line(buf, buf_len, lnum));
    if (header.key.str == NULL)
      break;

    if (slice_is_eqnocase(header.key, header_lit)) {
      return header.val;
    }

    lnum++;
  }

  return (Slice){0};
}

/**
 * Closes the socket and/or client file descriptors passed in.
 *
 * @param[in] socket_fd The listening socket's file descriptor, or a negative/standard value to skip
 * @param[in] client_fd The client connection's file descriptor, or a negative/standard value to skip
 *
 * @note File descriptors 0-2 (stdin/stdout/stderr) are treated as "not set" and are left open
 * */
static void cleanup(int socket_fd, int client_fd) {
  if (client_fd > 2) {
    close(client_fd);
  }

  if (socket_fd > 2) {
    close(socket_fd);
  }
}

/**
 * Locates the end of the HTTP headers in a request buffer and returns a
 * @ref Slice representing the body that follows.
 *
 * @param[in] content_length The number of bytes to include in the returned body slice
 * @param[in] buf The buffer containing the full HTTP request
 * @param[in] buf_length The total number of bytes available in buf
 * @return @ref Slice pointing at the start of the body with length content_length,
 * or a @ref Slice {NULL, 0} if the header terminator (`\r\n\r\n`) is not found
 *
 * @note Does not verify that buf_length actually contains content_length bytes of body
 * @note The returned @ref Slice points into buf and is only valid for its lifetime
 * */
static Slice read_body(size_t content_length, char *buf, size_t buf_length) {
  char *header_end = memmem(buf, buf_length, "\r\n\r\n", 4);

  if (header_end == NULL)
    return (Slice){0};

  header_end += 4;
  return (Slice){header_end, content_length};
}

/**
 * Parses an HTTP request line (e.g. "GET /path HTTP/1.1") into a @ref Request,
 * populating the method, path and protocol fields.
 *
 * @param[in] line @ref Slice representing the request line (not a header line)
 * @return @ref Request with method/path/protocol populated, or a zeroed @ref Request
 * if the line does not split into exactly 3 space-separated parts
 *
 * @note @ref Request stores @ref Slice fields which only live for the lifetime
 * of the buffer line points into
 * */
static Request get_request_info(const Slice line) {
  Request req;
  Slice req_set[REQUEST_HEAD_MAX_PARTS];

  if (slice_split(line, ' ', req_set, REQUEST_HEAD_MAX_PARTS) != 3) {
    return (Request){0};
  }

  req.method = method_slice_to_enum(req_set[0]);
  req.path = req_set[1];
  req.protocol = req_set[2];

  return req;
}

/**
 * Formats an HTTP/1.1 response (status line, headers and body) into out.
 *
 * @param[in] res @ref Response containing the status code and content type to send
 * @param[in] body The response body bytes
 * @param[in] body_len The number of bytes in body
 * @param[out] out Buffer that the formatted response is written into; must be
 * at least @ref MAX_RESPONSE_SIZE bytes
 * @return The number of bytes written (as per snprintf), or a negative value on error
 *
 * @note Always sends `Connection: keep-alive`
 * */
static int write_response(const Response *res, const char *body, const size_t body_len,
                   char *out) {
  return snprintf(out, MAX_RESPONSE_SIZE,
                  "HTTP/1.1 %d %s\r\n"
                  "Content-Type: %s\r\n"
                  "Content-Length: %zu\r\n"
                  "Connection: keep-alive\r\n"
                  "\r\n"
                  "%.*s",
                  res->status_code, get_code_text(res->status_code), ct_enum_to_str(res->content_type), body_len, (int)body_len, body);
}

/**
 * Builds an HTTP response from bytes and sends it over the connection's
 * file descriptor.
 *
 * @param[in,out] res @ref Response describing the status/content type to send;
 * res->fd is used as the send target and res->sent is set to true on success
 * @param[in] bytes NUL-terminated response body
 *
 * @note Does nothing (and leaves res->sent false) if the formatted response
 * does not fit within @ref MAX_RESPONSE_SIZE
 * */
void send_res(Response *res, const char *bytes) {
  char response[MAX_RESPONSE_SIZE];
  const int n = write_response(res, bytes, strlen(bytes), response);
  if (n > 0 && n < MAX_RESPONSE_SIZE) {
    send(res->fd, response, n, 0);
    res->sent = true;
  }
}

/**
 * Configures, binds and starts listening on a server socket.
 *
 * @param[in] fd The socket file descriptor to configure
 * @param[in] address The address/port to bind the socket to
 * @return 0 on success, -1 on failure
 *
 * @note On failure, fd is closed via @ref cleanup before returning
 * @note Sets SO_REUSEADDR and listens with a backlog of 16
 * */
static int setup_server(const int fd, const struct sockaddr_in address) {
  if (fd < 0) {
    printf("Failed to initialize socket\n");
    cleanup(fd, -1);
    return -1;
  }

  int yes = 1;
  if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) < 0) {
    perror("setsockopt");
    cleanup(fd, -1);
    return -1;
  }
  if (bind(fd, (const struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind");
    cleanup(fd, -1);
    return -1;
  }

  if (listen(fd, 16) < 0) {
    perror("listen");
    cleanup(fd, -1);
    return -1;
  }

  return 0;
}

/**
 * Accepts a pending client connection on a listening socket.
 *
 * @param[in] socket The listening socket's file descriptor
 * @return The new client's file descriptor on success, or a negative value on failure
 *
 * @note On failure, the client fd (if any) is closed via @ref cleanup before returning
 * */
static int accept_connections(const int socket) {
  const int client = accept(socket, NULL, NULL);

  if (client < 0) {
    perror("accept");
    cleanup(-1, client);
    return client;
  }

  return client;
}

/**
 * Matches a connection's current request path against the router table and
 * dispatches to the matching route's handler, or sends a 404 response.
 *
 * @param[in] router Array of registered routes
 * @param[in] router_len Number of entries in router
 * @param[in,out] connection @ref Conn whose req.path is matched and whose fd
 * the response is sent to
 *
 * @note If a matched handler does not send a response itself, a 500
 * Internal Server Error is sent in its place
 * */
static void path_match(const Route *router, const size_t router_len, Conn *connection) {
  const Slice path = connection->req.path;
  
  bool path_matched = false;
  for (size_t i = 0; i < router_len; i++) {
    const Route curr_route = router[i];
    if (slice_eq_cstr(path, curr_route.path)) {
      path_matched = true;
      Response res = (Response){};
      res.fd = connection->fd;
      curr_route.handler(&connection->req, &res);

      if (!res.sent) {
        set_status_code(HCODE_INTERNAL_SERVER_ERROR, &res);
      }

      break;
    }
  }

  if (!path_matched) {
    Response res = (Response){.status_code = HCODE_NOT_FOUND, .fd = connection->fd, .content_type = CTTextPlain, .sent = false};
    send_res(&res, "Not Found");
  }
}

/**
 * Reads available bytes from a client connection into its buffer and
 * processes every complete HTTP request currently buffered, dispatching
 * each to @ref path_match.
 *
 * @param[in] router Array of registered routes
 * @param[in] router_len Number of entries in router
 * @param[in,out] connection @ref Conn to read from and process; its buffer
 * is compacted after each fully-processed request
 * @return true if the connection should be closed (peer closed, read error,
 * or a fatal/oversized request was rejected), false if it should remain open
 *
 * @note Rejects requests whose headers don't fit in the read buffer with
 * 431 Request Header Fields Too Large, and oversized bodies with 413 Content Too Large
 * */
static bool listen_client(const Route *router, const size_t router_len, Conn *connection) {
  const ssize_t bytes_read = recv(connection->fd, connection->buf + connection->used,
                            READ_BUF_LEN - 1 - connection->used, 0);

  if (bytes_read == 0) {
    printf("Connection closed\n");
    return true;
  }

  if (bytes_read < 0) {
    if (errno == EINTR) {
      return false;
    }

    perror("recv");
    return true;
  }

  connection->used += bytes_read;

  while (1) {
    connection->buf[connection->used] = '\0';
    Response res = (Response){.fd = connection->fd, .content_type = CTTextPlain};

    char *header_end = memmem(connection->buf, connection->used, "\r\n\r\n", 4);
    if (!header_end) {
      if (connection->used == READ_BUF_LEN - 1) {
        set_status_code(HCODE_REQUEST_HEADER_FIELDS_TOO_LARGE, &res);
        send_res(&res,
                  "Request Header Fields Too Large");
        return true;
      }

      return false;
    }

    const Slice content_length =
        get_header(connection->buf, connection->used, "Content-Length");
    size_t body_length = 0;

    if (content_length.str != NULL &&
        !slice_to_int(content_length, &body_length)) {
      printf("Content length is not valid value!\n");
      set_status_code(HCODE_BAD_REQUEST, &res);
      send_res(&res, "Content-Length invalid");
      connection->used = 0;
      return true;
    }

    const size_t req_len = (header_end + 4 - connection->buf) + body_length;
    if (req_len > READ_BUF_LEN - 1) {
      set_status_code(HCODE_CONTENT_TOO_LARGE, &res);
      send_res(&res, "Payload too large");
      return true;
    }

    if (connection->used < req_len) {
      return false;
    }

    Request req =
        get_request_info(find_line(connection->buf, connection->used, 0));

    req.fd = connection->fd;

    if (req.protocol.str == NULL || req.path.str == NULL) {
      set_status_code(HCODE_BAD_REQUEST, &res);
      send_res(&res, "NOT SO OK");
      printf("Invalid HTTP request received. Rejected\n");
      connection->used = 0;
      return false;
    }

    connection->req = req;
    printf("%.*s [%s] %.*s\n", (int)req.protocol.length, req.protocol.str,
           method_enum_to_str(req.method), (int)req.path.length,
           req.path.str);

    path_match(router, router_len, connection);

    memmove(connection->buf, connection->buf + req_len,
            connection->used - req_len);
    connection->used -= req_len;
    fflush(stdout);
  }

  return false;
}

int serve(const Route *router, const size_t router_len, unsigned int host, unsigned int port) {
  const int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  const struct sockaddr_in address =
      (struct sockaddr_in){.sin_addr = {.s_addr = htonl(host)},
                           .sin_port = htons(port),
                           .sin_family = AF_INET};

  if (setup_server(socket_fd, address) < 0) {
    return -1;
  }

  printf("CAPI is ready to accept connections\n");

  int kq = kqueue();
  if (kq < 0) {
    perror("kqueue");
    cleanup(socket_fd, -1);
    return -1;
  }

  struct kevent event_emitted[MAX_EVENTS];
  register_event_listener(kq, socket_fd, NULL);

  while (1) {
    int event_n = kevent(kq, NULL, 0, event_emitted, MAX_EVENTS, NULL);

    if (event_n == -1) {
      if (errno == EINTR) {
        continue;
      }

      perror("kevent()");
      break;
    }
    
    if (event_n > 0) {
      struct kevent curr_event;
      for (int i = 0; i < event_n; i++) {
        curr_event = event_emitted[i];

        if (curr_event.ident == (uintptr_t)socket_fd) {
          const int client = accept_connections(socket_fd);
          if (client < 0) {
            continue;
          }

          Conn *new_conn = calloc(1, sizeof *new_conn);
          if (!new_conn) {
            cleanup(-1, client);
            continue;
          }
          new_conn->fd = client;

          if (register_event_listener(kq, client, new_conn) < 0) {
            cleanup(-1, client);
            free(new_conn);
          }
        } else {
          const int should_close = listen_client(router, router_len, curr_event.udata);
          if (should_close) {
            cleanup(-1, curr_event.ident);
            free(curr_event.udata);
            continue;
          }
        }
      }
    }
  }

  close(kq);
  cleanup(socket_fd, -1);
  return 0;
}