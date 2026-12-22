#include <capi/codes.h>

const char *get_code_text(const HTTPResponseCode code) {
  switch (code) {
  /* 1xx */
  case HCODE_CONTINUE:                        return "Continue";
  case HCODE_SWITCHING_PROTOCOLS:             return "Switching Protocols";
  case HCODE_PROCESSING:                      return "Processing";
  case HCODE_EARLY_HINTS:                     return "Early Hints";
  /* 2xx */
  case HCODE_OK:                              return "OK";
  case HCODE_CREATED:                         return "Created";
  case HCODE_ACCEPTED:                        return "Accepted";
  case HCODE_NON_AUTHORITATIVE_INFORMATION:   return "Non-Authoritative Information";
  case HCODE_NO_CONTENT:                      return "No Content";
  case HCODE_RESET_CONTENT:                   return "Reset Content";
  case HCODE_PARTIAL_CONTENT:                 return "Partial Content";
  case HCODE_MULTI_STATUS:                    return "Multi-Status";
  case HCODE_ALREADY_REPORTED:                return "Already Reported";
  case HCODE_IM_USED:                         return "IM Used";
  /* 3xx */
  case HCODE_MULTIPLE_CHOICES:                return "Multiple Choices";
  case HCODE_MOVED_PERMANENTLY:               return "Moved Permanently";
  case HCODE_FOUND:                           return "Found";
  case HCODE_SEE_OTHER:                       return "See Other";
  case HCODE_NOT_MODIFIED:                    return "Not Modified";
  case HCODE_USE_PROXY:                       return "Use Proxy";
  case HCODE_TEMPORARY_REDIRECT:              return "Temporary Redirect";
  case HCODE_PERMANENT_REDIRECT:              return "Permanent Redirect";
  /* 4xx */
  case HCODE_BAD_REQUEST:                     return "Bad Request";
  case HCODE_UNAUTHORIZED:                    return "Unauthorized";
  case HCODE_PAYMENT_REQUIRED:                return "Payment Required";
  case HCODE_FORBIDDEN:                       return "Forbidden";
  case HCODE_NOT_FOUND:                       return "Not Found";
  case HCODE_METHOD_NOT_ALLOWED:              return "Method Not Allowed";
  case HCODE_NOT_ACCEPTABLE:                  return "Not Acceptable";
  case HCODE_PROXY_AUTHENTICATION_REQUIRED:   return "Proxy Authentication Required";
  case HCODE_REQUEST_TIMEOUT:                 return "Request Timeout";
  case HCODE_CONFLICT:                        return "Conflict";
  case HCODE_GONE:                            return "Gone";
  case HCODE_LENGTH_REQUIRED:                 return "Length Required";
  case HCODE_PRECONDITION_FAILED:             return "Precondition Failed";
  case HCODE_CONTENT_TOO_LARGE:               return "Content Too Large";
  case HCODE_URI_TOO_LONG:                    return "URI Too Long";
  case HCODE_UNSUPPORTED_MEDIA_TYPE:          return "Unsupported Media Type";
  case HCODE_RANGE_NOT_SATISFIABLE:           return "Range Not Satisfiable";
  case HCODE_EXPECTATION_FAILED:              return "Expectation Failed";
  case HCODE_IM_A_TEAPOT:                     return "I'm a teapot";
  case HCODE_MISDIRECTED_REQUEST:             return "Misdirected Request";
  case HCODE_UNPROCESSABLE_CONTENT:           return "Unprocessable Content";
  case HCODE_LOCKED:                          return "Locked";
  case HCODE_FAILED_DEPENDENCY:               return "Failed Dependency";
  case HCODE_TOO_EARLY:                       return "Too Early";
  case HCODE_UPGRADE_REQUIRED:                return "Upgrade Required";
  case HCODE_PRECONDITION_REQUIRED:           return "Precondition Required";
  case HCODE_TOO_MANY_REQUESTS:               return "Too Many Requests";
  case HCODE_REQUEST_HEADER_FIELDS_TOO_LARGE: return "Request Header Fields Too Large";
  case HCODE_UNAVAILABLE_FOR_LEGAL_REASONS:   return "Unavailable For Legal Reasons";
  /* 5xx */
  case HCODE_INTERNAL_SERVER_ERROR:           return "Internal Server Error";
  case HCODE_NOT_IMPLEMENTED:                 return "Not Implemented";
  case HCODE_BAD_GATEWAY:                     return "Bad Gateway";
  case HCODE_SERVICE_UNAVAILABLE:             return "Service Unavailable";
  case HCODE_GATEWAY_TIMEOUT:                 return "Gateway Timeout";
  case HCODE_HTTP_VERSION_NOT_SUPPORTED:      return "HTTP Version Not Supported";
  case HCODE_VARIANT_ALSO_NEGOTIATES:         return "Variant Also Negotiates";
  case HCODE_INSUFFICIENT_STORAGE:            return "Insufficient Storage";
  case HCODE_LOOP_DETECTED:                   return "Loop Detected";
  case HCODE_NOT_EXTENDED:                    return "Not Extended";
  case HCODE_NETWORK_AUTHENTICATION_REQUIRED: return "Network Authentication Required";
  default:                                    return "Unknown";
  }
}