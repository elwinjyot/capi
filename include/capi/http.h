#ifndef HTTP_H
#define HTTP_H

#include "router.h"
#include "response.h"
#include "../../src/utils/slice.h"
#include <netinet/in.h>

#define READ_BUF_LEN 4096
#define MAX_RESPONSE_SIZE 4096
#define MAX_EVENTS 64
#define REQUEST_HEAD_MAX_PARTS 3

#define LOCALHOST INADDR_ANY
 
// Represents a server instance
typedef struct {
    unsigned int host;
    unsigned int port;
} Server;

// Represents one header in a request
typedef struct {
    Slice key;
    Slice val;
} Header;

// Represents 1 connection from client to server
typedef struct {
    int fd;
    char buf[READ_BUF_LEN];
    size_t used;
    Request req;
} Conn;

void send_res(Response *res, const char *bytes);
int serve(const Route *router, size_t router_len, unsigned int host, unsigned int port);

#endif