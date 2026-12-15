#ifndef LOCO_STRING
#define LOCO_STRING

#define ALLOC_STR(str) allocate_string("" str, strlen("" str))

/** A basic string representation. Contains a char pointer as well as the size
 * of the string including the null terminator
 *
 * @var unsigned string_size
 * Size of the string including null terminator '\0'
 * @var char* string*/
struct string {
  unsigned size;
  char *chars;
};

void free_string(struct string **str);

struct string *allocate_string(const char *text, const unsigned len);

int string_cmp(const struct string *str1, const struct string *str2);

#endif
