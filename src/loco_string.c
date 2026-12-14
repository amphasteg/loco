#include <loco_string.h>
#include <stdlib.h>
#include <string.h>

void free_string(string **str) {
  if (str == NULL || *str == NULL)
    return;

  free((*str)->string);
  (*str)->string = NULL;
  free(*str);
}

string *allocate_string(const char *text, const unsigned len) {
  if (text == NULL || len < 1) {
    return NULL;
  }

  string *str = malloc(sizeof(string));
  const unsigned size = len + 1;

  str->string = malloc(sizeof(*str->string) * size);

  if (str->string == NULL) {
    free_string(&str);
    return NULL;
  }

  str->string[len] = '\0';

  strncpy(str->string, text, len);
  str->string_size = len;

  return str;
}
