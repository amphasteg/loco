#include <error_set.h>
#include <loco_response_codes.h>
#include <loco_string.h>
#include <stdint.h>
#include <stdlib.h>
#include <string_list.h>

enum response_code ensure_capacity(struct string_list *list,
                                   size_t new_size) {
  if (new_size < list->capacity)
    return LOCO_SUCCESS;

  size_t new_capacity = list->capacity == 0
                            ? sizeof(struct string *) * 4
                            : list->capacity * 2;

  struct string **new_strings =
      realloc(list->strings, sizeof(struct string *) * new_capacity);

  if (new_strings == NULL)
    return ALLOC_ERROR;

  list->strings = new_strings;
  list->capacity = new_capacity;

  return LOCO_SUCCESS;
}

enum response_code append(struct string_list *list,
                          struct string *str) {
  if (str == NULL) {
    return PROVIDED_NULL;
  }

  size_t new_size = list->size + 1;

  enum response_code response = ensure_capacity(list, new_size);

  if (response != LOCO_SUCCESS)
    return response;

  list->strings[list->size++] = str;
  return LOCO_SUCCESS;
}

struct string *pop_string(struct string_list *list) {
  if (list->size == 0)
    NULL;

  struct string *popped = list->strings[--list->size];

  return popped;
}

void shift_left(struct string_list *list, size_t start) {
  for (int i = start; i < list->size - 1; i++)
    list->strings[i] = list->strings[i + 1];

  return;
}

struct string *remove_at(struct string_list *list, size_t index) {
  if (index >= list->size)
    return NULL;

  struct string *removed = list->strings[index];

  shift_left(list, index);

  list->size--;

  return removed;
};
