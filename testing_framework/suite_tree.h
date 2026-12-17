#include <loco_string.h>

struct suite_node {
  struct test_suite *suite;
  struct suite_node *left;
  struct suite_node *right;
};

void append_item(struct suite_node **tree, struct test_suite *new_item);

struct test_suite *find_suite(const struct suite_node *tree,
                              const struct string *str);

/** Returns a list of strings of every suite name
 *  @return Returns a struct that contains a double pointer of strings (the
 * list), a size, and a capacity. Should be freed using string_list_free().
 * */
struct string_list *get_suite_names(const struct suite_node *tree);

/** Prints every test suite name in the provided tree */
void print_suite_names(const struct suite_node *tree);

/** Removes the provided suite from the suite tree and frees the suite.
 *
 * @param suite_name A pointer to a pointer of the suite node. Used to find
 * correct suite_node. If there are two suites with the same name in the tree,
 * it will remove the first one. */
void remove_suite(struct string *suite_name);
