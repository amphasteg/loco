#include <error.h>
#include <stdio.h>

int error_and_print_message(
    const char *error_msg,
    enum loco_response_code response_code) {
  fprintf(stderr, "%s\n", error_msg);

  return response_code;
}
