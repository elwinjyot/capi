#ifndef HTTP_CONTENT_TYPES_H
#define HTTP_CONTENT_TYPES_H

typedef enum http_content_types {
  CTTextPlain = 0,
  CTApplicationJSON
} HTTPContentTypes;

static inline const char* ct_enum_to_str(HTTPContentTypes content_type) {
  if (content_type == CTTextPlain) return "text/plain";
  if (content_type == CTApplicationJSON) return "application/json";

  return "Unknown";
}

#endif