#ifndef LOCO_TESTS
#define LOCO_TESTS

#include <assertions.h>
#include <loco_response_codes.h>
#include <string.h> // IWYU pragma: keep - This is needed for the macro strcmp and strlen functions
#include <testing_functions.h>
#include <testing_mocks.h>

#ifdef LOCO_TESTING_MOCKS
#include <mock_replacements.h>
#endif

#define ADD_TEST(func) add_test(func, #func, strlen(#func), suite)

#define CREATE_SUITE(name)                                                     \
  struct test_suite *suite = create_test_suite("" name, strlen("" name))

#define SUITE suite

#define RUN_TESTS() run_tests(suite)

#define END_TEST() return LOCO_SUCCESS
#endif
