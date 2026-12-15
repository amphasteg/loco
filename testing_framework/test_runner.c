#include <loco_response_codes.h>
#include <stdio.h>
#include <suite_list.h>

#define ADD_SUITE(list, suite_runner)                                \
  struct test_suite *suite_runner();                                 \
  append_item(list, suite_runner());

int main(int argc, char *argv[]) {
  struct suite_list *list = init_suite_list();

  if (list == NULL) {
    fputs("Unable to create memory for suite list.\n", stderr);
    return 1;
  }

  ADD_SUITE(list, hostname_suite);
  ADD_SUITE(list, socket_test_suite);
  ADD_SUITE(list, run_addrinfo_test_suite);
  ADD_SUITE(list, run_server_options_suite);
  ADD_SUITE(list, run_string_test_suite);
  ADD_SUITE(list, run_error_test_suite);
}
