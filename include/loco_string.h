#ifndef LOCO_STRING
#define LOCO_STRING

#define ALLOC_STR(str) allocate_string("" str, strlen("" str))

/** A basic string representation. Contains a char pointer as well as the size
 * of the string including the null terminator
 *
 * @var unsigned string_size
 * Size of the string including null terminator '\0'
 * @var char* string*/
typedef struct {
  unsigned string_size;
  char *string;
} string;

void free_string(string **str);

string *allocate_string(const char *text, const unsigned len);

#endif
