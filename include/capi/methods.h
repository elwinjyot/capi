#ifndef HTTP_METHODS_H
#define HTTP_METHODS_H

#include "../../src/utils/slice.h"
#include <string.h>

typedef enum http_method {
  HTTP_GET,
  HTTP_POST,
  HTTP_PUT,
  HTTP_PATCH,
  HTTP_DELETE,
  HTTP_OPTIONS,
  HTTP_HEAD,
  HTTP_UNKNOWN = 0
} HTTPMethod;

static inline const char *method_enum_to_str(HTTPMethod method) {
  switch (method) {
  case HTTP_GET:
    return "GET";
  case HTTP_POST:
    return "POST";
  case HTTP_PUT:
    return "PUT";
  case HTTP_PATCH:
    return "PATCH";
  case HTTP_DELETE:
    return "DELETE";
  case HTTP_OPTIONS:
    return "OPTIONS";
  case HTTP_HEAD:
    return "HEAD";
  default:
    return "UNKNOWN";
  }
}

static inline HTTPMethod method_str_to_enum(const char* method_str) {
  if (strcmp(method_str, "GET") == 0) return HTTP_GET;
  if (strcmp(method_str, "POST") == 0) return HTTP_POST;
  if (strcmp(method_str, "PUT") == 0) return HTTP_PUT;
  if (strcmp(method_str, "PATCH") == 0) return HTTP_PATCH;
  if (strcmp(method_str, "DELETE") == 0) return HTTP_DELETE;
  if (strcmp(method_str, "OPTIONS") == 0) return HTTP_OPTIONS;
  if (strcmp(method_str, "HEAD") == 0) return HTTP_HEAD;

  return HTTP_UNKNOWN;
}

static inline HTTPMethod method_slice_to_enum(Slice sl) {
  if (slice_eq_cstr(sl, "GET")) return HTTP_GET;
  if (slice_eq_cstr(sl, "POST")) return HTTP_POST;
  if (slice_eq_cstr(sl, "PUT")) return HTTP_PUT;
  if (slice_eq_cstr(sl, "PATCH")) return HTTP_PATCH;
  if (slice_eq_cstr(sl, "DELETE")) return HTTP_DELETE;
  if (slice_eq_cstr(sl, "OPTIONS")) return HTTP_OPTIONS;
  if (slice_eq_cstr(sl, "HEAD")) return HTTP_HEAD;

  return HTTP_UNKNOWN;
}

#endif