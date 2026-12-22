#include <capi/http.h>
#include <capi/codes.h>
#include <capi/router.h>
#include <stdio.h>

#define ROUTE_COUNT 2

void get_hello(Request* _, Response* res) {
  set_status_code(HCODE_OK, res);
  set_content_type(CTTextPlain, res);

  send_res(res, "Hi from CAPI");
}

void tell_me_a_riddle(Request* _, Response* res) {
  set_status_code(HCODE_OK, res);
  set_content_type(CTTextPlain, res);
  send_res(res, "What is 3/7 chicken, 2/3 cat and 2/4 goat?");
}

int main() {
  const Route router[ROUTE_COUNT] = {
    (Route){ .method = HTTP_GET, .path = "/hello", .handler = get_hello  },
    (Route){ .method = HTTP_GET, .path = "/tell-me-a-riddle", .handler = tell_me_a_riddle },
  };

  return serve(router, ROUTE_COUNT, LOCALHOST, 3000);
}
