#ifndef WIN32
#include <sys/errno.h>
#endif
#define MOCK_IMPL <loco_string.c>
#include <tests.h>

enum response_code alloc_string_test(void) {
  struct string *test_str = ALLOC_STR("Test");

  ASSERT_PTR_NOT_NULL(test_str);
  ASSERT_STRING_EQUAL("Test", test_str->chars);

  END_TEST();
}

enum response_code alloc_fail_string_test(void) {
  set_mock_malloc_errno(ENOMEM);
  struct string *test_str = ALLOC_STR("Test");

  ASSERT_PTR_NULL(test_str);
  ASSERT_INT_EQUAL(ENOMEM, errno);

  END_TEST();
}

enum response_code free_string_test(void) {
  struct string *test_str = ALLOC_STR("Test");

  ASSERT_PTR_NOT_NULL(test_str);
  ASSERT_STRING_EQUAL("Test", test_str->chars);

  free_string(&test_str);

  ASSERT_PTR_NULL(test_str);

  END_TEST();
}

enum response_code free_null_string_test(void) {
  struct string *test_str = NULL;

  ASSERT_PTR_NULL(test_str);

  free_string(&test_str);

  ASSERT_PTR_NULL(test_str);

  END_TEST();
}

void run_string_test_suite(void) {
  CREATE_SUITE("String tests");

  ADD_TEST(alloc_string_test);
  ADD_TEST(alloc_fail_string_test);
  ADD_TEST(free_string_test);
  ADD_TEST(free_null_string_test);

  RUN_TESTS();
}
