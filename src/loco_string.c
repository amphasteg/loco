#define _CRT_SECURE_NO_WARNINGS

#include <loco_string.h>
#include <stdlib.h>
#include <string.h>

void free_string(struct string **str) {
  if (str == NULL || *str == NULL)
    return;

  free((*str)->chars);
  (*str)->chars = NULL;
  free(*str);
  *str = NULL;
}

struct string *allocate_string(const char *text, const unsigned len) {
  if (text == NULL || len < 1) {
    return NULL;
  }

  struct string *str = malloc(sizeof(struct string));

  if (str == NULL)
    return NULL;

  const unsigned size = len + 1;

  str->chars = malloc(sizeof(*str->chars) * size);

  if (str->chars == NULL) {
    free_string(&str);
    return NULL;
  }

  str->chars[len] = '\0';

  strncpy(str->chars, text, len);
  str->size = len;

  return str;
}

int string_cmp(const struct string *str1, const struct string *str2) {
  unsigned max_cmp_size =
      (str1->size >= str2->size) ? str1->size : str2->size;

  return strncmp(str1->chars, str2->chars, max_cmp_size);
}
