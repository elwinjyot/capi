#ifndef RESPONSE_H
#define RESPONSE_H

#include "codes.h"
#include "content_types.h"
#include <stdbool.h>

typedef struct {
    int fd;
    HTTPResponseCode status_code; // Pre-Defined MACRO
    HTTPContentTypes content_type; // Pre-Defined MACRO
    bool sent;
} Response;

static inline void set_status_code(const HTTPResponseCode code, Response *res) { res->status_code = code; }
static inline void set_content_type(const HTTPContentTypes content_type, Response *res) { res->content_type = content_type; }

#endif