#define MOCK_IMPL <loco_string.c>
#include <tests.h>

response_code alloc_string_test(void) {
  string *test_str = ALLOC_STR("Test");

  ASSERT_PTR_NOT_NULL(test_str);
  ASSERT_STRING_EQUAL("Test", test_str->chars);

  END_TEST();
}

void run_string_test_suite(void) {
  CREATE_SUITE("String tests");

  ADD_TEST(alloc_string_test);

  RUN_TESTS();
}
