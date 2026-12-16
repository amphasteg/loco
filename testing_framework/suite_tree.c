#include <_stdio.h>
#include <loco_string.h>
#include <stdio.h>
#include <stdlib.h>
#include <suite_tree.h>
#include <testing_functions.h>

struct suite_node *alloc_node(void) {
  struct suite_node *tree = malloc(sizeof(struct suite_node));

  if (tree == NULL)
    return tree;

  tree->suite = NULL;
  tree->left = NULL;
  tree->right = NULL;

  return tree;
}

void init_next_node(struct suite_node **tree,
                    struct test_suite *new) {
  struct suite_node **next_node = tree;

  while (*next_node != NULL)
    next_node = (string_cmp((*next_node)->suite->name, new->name) > 0)
                    ? &(*next_node)->right
                    : &(*next_node)->left;

  *next_node = alloc_node();

  if (*next_node != NULL)
    (*next_node)->suite = new;
}

void append_item(struct suite_node **tree,
                 struct test_suite *new_item) {
  if (new_item == NULL) {
    fputs("Failed tp append to list. Provided null item.\n", stderr);
    return;
  }

  init_next_node(tree, new_item);

  return;
}

const struct suite_node *search_nodes(const struct string *name,
                                      const struct suite_node *tree) {
  const struct suite_node *node = tree;
  while (node != NULL) {
    unsigned cmp_result = string_cmp(name, node->suite->name);

    if (cmp_result == 0)
      break;

    node = (cmp_result > 0) ? node->right : node->left;
  }

  return node;
}

struct test_suite *find_suite(const struct suite_node *tree,
                              const struct string *str) {
  const struct suite_node *node = search_nodes(str, tree);

  if (node != NULL)
    return node->suite;

  return NULL;
};

void print_suite_names(const struct suite_node *tree) {}
