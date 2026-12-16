#include <loco_string.h>
#include <stddef.h>

struct string_list {
  size_t size;
  size_t capacity;
  struct string **strings;
};
