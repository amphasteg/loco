#include <error_set.h>
#include <loco_response_codes.h>
#include <loco_string.h>
#include <stdint.h>
#include <stdlib.h>
#include <string_list.h>

enum response_code append(struct string_list *list,
                          struct string *str) {
  if (str == NULL) {
    return PROVIDED_NULL;
  }

  size_t new_size = list->size + 1;

  if (new_size < list->capacity) {
    *(list->strings + list->size) = str;
    list->size++;
  }

  size_t new_capacity = list->capacity * 2;
  struct string **new_strings =
      realloc(list->strings, sizeof(struct string *) * new_capacity);

  return LOCO_SUCCESS;
}

enum response_code pop_string(struct string_list *list);

enum response_code remove_at(struct string_list, size_t index);
