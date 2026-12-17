#include <loco_response_codes.h>
#include <loco_string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string_list.h>
#include <suite_tree.h>
#include <testing_functions.h>

struct suite_node *alloc_node(void) {
  struct suite_node *tree = malloc(sizeof(struct suite_node));

  if (tree == NULL)
    return NULL;

  tree->suite = NULL;
  tree->left = NULL;
  tree->right = NULL;

  return tree;
}

void init_next_node(struct suite_node **root,
                    struct test_suite *new) {}

struct suite_node **get_next_node(struct suite_node **tree,
                                  const struct string *name) {
  while (*tree != NULL)
    tree = string_cmp((*tree)->suite->name, name) > 0
               ? &(*tree)->right
               : &(*tree)->left;

  return tree;
}

void append_item(struct suite_node **root,
                 struct test_suite *new_item) {
  if (new_item == NULL) {
    fputs("Failed to append to list. Provided null item.\n", stderr);
    return;
  }

  struct suite_node **next_node = get_next_node(root, new_item->name);

  *next_node = alloc_node();

  if (*next_node != NULL)
    (*next_node)->suite = new_item;
}

const struct suite_node *search_nodes(const struct string *name,
                                      const struct suite_node *root) {
  while (root != NULL) {
    unsigned cmp_result = string_cmp(name, root->suite->name);

    if (cmp_result == 0)
      break;

    root = cmp_result > 0 ? root->right : root->left;
  }

  return root;
}

struct test_suite *find_suite(const struct suite_node *tree,
                              const struct string *str) {
  const struct suite_node *node = search_nodes(str, tree);

  if (node != NULL)
    return node->suite;

  return NULL;
};

struct suite_node *
find_inorder_predecessor(struct suite_node *current) {
  if (current == NULL || current->left == NULL)
    return NULL;

  struct suite_node *prev = current->left;
  while (prev->right != NULL && prev->right != current)
    prev = prev->right;

  return prev;
}

void step_morris_traversal(struct suite_node **current,
                           struct string_list *list) {
  struct suite_node *prev = find_inorder_predecessor(*current);

  if (prev->right == NULL) {
    prev->right = *current;
    *current = (*current)->left;
  } else {
    prev->right = NULL;
    append_string(list, (*current)->suite->name);
    *current = (*current)->right;
  }
}

void morris_inorder_append(struct string_list *list,
                           struct suite_node *root) {
  while (root != NULL)
    if (root->left == NULL) {
      append_string(list, root->suite->name);

      root = root->right;
    } else
      step_morris_traversal(&root, list);
}

struct string_list *get_suite_names(const struct suite_node *root) {
  struct string_list *name_list = malloc(sizeof(struct string_list));

  if (name_list == NULL)
    return NULL;
}

void print_suite_names(const struct suite_node *tree) {}
