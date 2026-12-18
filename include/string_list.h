#include <loco_response_codes.h>
#include <loco_string.h>
#include <stddef.h>

struct string_list {
  size_t size;
  size_t capacity;
  struct string **strings;
};

enum response_code append_string(struct string_list *list, struct string *str);

struct string *pop_string(struct string_list *list);

struct string *remove_at(struct string_list *list, size_t index);
