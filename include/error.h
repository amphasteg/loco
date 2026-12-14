#ifndef ERROR
#define ERROR

#include <loco_response_codes.h>
#include <loco_string.h>

const string *get_error_desc(void);

response_code get_error_code(void);

const string *error_message_from_code(response_code code);

#endif
