#ifndef ERROR_SET
#define ERROR_SET
#define _CRT_SECURE_NO_WARNINGS

#include <loco_response_codes.h>
#include <loco_string.h>
#include <string.h> // IWYU pragma: keep - This is needed for SET_ERROR_DESC

#define SET_ERROR_DESC(str, error_code)                                        \
  set_error_desc(str, strlen("" str), error_code)

int error_and_print_message(const char *error_msg, enum response_code code);

void set_error_desc(const char *desc, const unsigned len,
                    enum response_code error_code);

#endif
