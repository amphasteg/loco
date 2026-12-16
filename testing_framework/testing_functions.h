#ifndef LOCO_TESTING_FUNCS
#define LOCO_TESTING_FUNCS

#include <loco_response_codes.h>
#include <stddef.h>

struct test {
  size_t name_len;
  int (*function)(void);
  char *test_name;
  struct test *next;
};

struct test_suite {
  struct string *name;
  struct test *test_list;
};

struct test_suite;
typedef enum response_code (*test_func)(void);

/**Adds a new test to the supplied testing suite*/
void add_test(test_func func, const char *name, size_t name_len,
              struct test_suite *suite);

/**Creates a new testing_suite with a defined name*/
struct test_suite *create_test_suite(const char *suite_name, size_t name_len);

/** Returns the name of the provided testing suite **/
const struct string *get_suite_name(const struct test_suite *suite);

/**Runs all tests in given testing suite*/
int run_tests(struct test_suite *suite);

#endif
