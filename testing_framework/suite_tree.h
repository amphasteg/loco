#include <loco_string.h>

struct suite_node {
  struct test_suite *suite;
  struct suite_node *left;
  struct suite_node *right;
};

void append_item(struct suite_node **tree, struct test_suite *new_item);

struct test_suite *find_suite(const struct suite_node *tree,
                              const struct string *str);

struct string **get_suite_names(const struct suite_node *tree);

void print_suite_names(const struct suite_node *tree);
