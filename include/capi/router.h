#ifndef ROUTER_H
#define ROUTER_H

#include "methods.h"
#include "response.h"
#include "../../src/utils/slice.h"
#include <stdbool.h>

// Represents a request
typedef struct {
    int fd;
    HTTPMethod method;
    Slice path;
    Slice protocol;
} Request;

typedef void (*RequestHandler) (Request* req, Response* res);

typedef struct {
    HTTPMethod method;
    const char *path;
    RequestHandler handler;
} Route;

#endif