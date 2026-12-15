#define MOCK_IMPL <error.c>
#include <tests.h>

enum response_code init_error_success(void) {
  enum response_code response = init_err_info_desc();

  ASSERT_INT_EQUAL(response, LOCO_SUCCESS);
  ASSERT_PTR_NOT_NULL(err_info.desc);

  END_TEST();
}

struct test_suite *run_error_test_suite(void) {
  CREATE_SUITE("Error Tests");

  ADD_TEST(init_error_success);

  return SUITE;
}
