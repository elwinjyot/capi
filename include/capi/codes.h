#ifndef HTTP_CODE_H
#define HTTP_CODE_H

#include <string.h>

typedef enum http_response_code {
  /* 1xx Informational */
  HCODE_CONTINUE                        = 100,
  HCODE_SWITCHING_PROTOCOLS             = 101,
  HCODE_PROCESSING                      = 102,
  HCODE_EARLY_HINTS                     = 103,
  /* 2xx Success */
  HCODE_OK                              = 200,
  HCODE_CREATED                         = 201,
  HCODE_ACCEPTED                        = 202,
  HCODE_NON_AUTHORITATIVE_INFORMATION   = 203,
  HCODE_NO_CONTENT                      = 204,
  HCODE_RESET_CONTENT                   = 205,
  HCODE_PARTIAL_CONTENT                 = 206,
  HCODE_MULTI_STATUS                    = 207,
  HCODE_ALREADY_REPORTED                = 208,
  HCODE_IM_USED                         = 226,
  /* 3xx Redirection */
  HCODE_MULTIPLE_CHOICES                = 300,
  HCODE_MOVED_PERMANENTLY               = 301,
  HCODE_FOUND                           = 302,
  HCODE_SEE_OTHER                       = 303,
  HCODE_NOT_MODIFIED                    = 304,
  HCODE_USE_PROXY                       = 305,
  HCODE_TEMPORARY_REDIRECT              = 307,
  HCODE_PERMANENT_REDIRECT              = 308,
  /* 4xx Client Error */
  HCODE_BAD_REQUEST                     = 400,
  HCODE_UNAUTHORIZED                    = 401,
  HCODE_PAYMENT_REQUIRED                = 402,
  HCODE_FORBIDDEN                       = 403,
  HCODE_NOT_FOUND                       = 404,
  HCODE_METHOD_NOT_ALLOWED              = 405,
  HCODE_NOT_ACCEPTABLE                  = 406,
  HCODE_PROXY_AUTHENTICATION_REQUIRED   = 407,
  HCODE_REQUEST_TIMEOUT                 = 408,
  HCODE_CONFLICT                        = 409,
  HCODE_GONE                            = 410,
  HCODE_LENGTH_REQUIRED                 = 411,
  HCODE_PRECONDITION_FAILED             = 412,
  HCODE_CONTENT_TOO_LARGE               = 413,
  HCODE_URI_TOO_LONG                    = 414,
  HCODE_UNSUPPORTED_MEDIA_TYPE          = 415,
  HCODE_RANGE_NOT_SATISFIABLE           = 416,
  HCODE_EXPECTATION_FAILED              = 417,
  HCODE_IM_A_TEAPOT                     = 418,
  HCODE_MISDIRECTED_REQUEST             = 421,
  HCODE_UNPROCESSABLE_CONTENT           = 422,
  HCODE_LOCKED                          = 423,
  HCODE_FAILED_DEPENDENCY               = 424,
  HCODE_TOO_EARLY                       = 425,
  HCODE_UPGRADE_REQUIRED                = 426,
  HCODE_PRECONDITION_REQUIRED           = 428,
  HCODE_TOO_MANY_REQUESTS               = 429,
  HCODE_REQUEST_HEADER_FIELDS_TOO_LARGE = 431,
  HCODE_UNAVAILABLE_FOR_LEGAL_REASONS   = 451,
  /* 5xx Server Error */
  HCODE_INTERNAL_SERVER_ERROR           = 500,
  HCODE_NOT_IMPLEMENTED                 = 501,
  HCODE_BAD_GATEWAY                     = 502,
  HCODE_SERVICE_UNAVAILABLE             = 503,
  HCODE_GATEWAY_TIMEOUT                 = 504,
  HCODE_HTTP_VERSION_NOT_SUPPORTED      = 505,
  HCODE_VARIANT_ALSO_NEGOTIATES         = 506,
  HCODE_INSUFFICIENT_STORAGE            = 507,
  HCODE_LOOP_DETECTED                   = 508,
  HCODE_NOT_EXTENDED                    = 510,
  HCODE_NETWORK_AUTHENTICATION_REQUIRED = 511,

  /* Misc */
  HCODE_UNKNOWN                         = 0
} HTTPResponseCode;

const char* get_code_text(HTTPResponseCode);

#endif