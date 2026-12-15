#define _CRT_SECURE_NO_WARNINGS

#include <loco_string.h>
#include <stdlib.h>
#include <string.h>

void free_string(string **str) {
  if (str == NULL || *str == NULL)
    return;

  free((*str)->chars);
  (*str)->chars = NULL;
  free(*str);
  *str = NULL;
}

string *allocate_string(const char *text, const unsigned len) {
  if (text == NULL || len < 1) {
    return NULL;
  }

  string *str = malloc(sizeof(string));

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
