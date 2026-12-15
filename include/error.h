#ifndef ERROR
#define ERROR

#include <loco_response_codes.h>
#include <loco_string.h>

const struct string *get_error_desc(void);

enum response_code get_error_code(void);

const struct string *error_message_from_code(enum response_code code);

#endif
