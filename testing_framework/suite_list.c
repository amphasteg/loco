#include <stdio.h>
#include <stdlib.h>
#include <suite_list.h>
#include <testing_functions.h>

struct suite_list *init_suite_list(void) {
  struct suite_list *list = malloc(sizeof(struct suite_list));

  if (list == NULL)
    return list;

  list->ptr_list = NULL;
  list->size = 0;

  return list;
}

void append_item(struct suite_list *list,
                 struct test_suite *new_item) {
  if (list == NULL) {
    fputs("Failed to append to list. Provided null list.\n", stderr);
    return;
  }

  if (new_item == NULL) {
    fputs("Failed tp append to list. Provided null item.\n", stderr);
    return;
  }

  struct test_suite **new_list;

  new_list = realloc(list->ptr_list,
                     sizeof(struct test_suite *) * list->size);

  if (new_list == NULL)
    return;

  list->ptr_list = new_list;
  list->size++;

  return;
}
