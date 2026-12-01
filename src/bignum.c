#include <ctype.h>
#include <error.h>
#include <loco_response_codes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct big_num {
  unsigned sign : 1; // 0=positive, 1=negative
  unsigned array_len;
  /* Guranteed to be 64 bits, can represent 19
  base 10 digits (9,999,999,999,999,999,999) */
  unsigned long long *digits;
};

struct big_num *big_num_alloc(unsigned digits) {
  struct big_num *bignum =
      malloc(sizeof(struct big_num));

  if (bignum == NULL)
    goto alloc_error;

  bignum->sign = 0;
  bignum->array_len = digits;

  bignum->digits =
      calloc(digits, sizeof(unsigned long long));

  if (bignum->digits == NULL)
    goto alloc_error;

  return bignum;

alloc_error:
  free(bignum);
  fputs("Failed to assign memory for big_num "
        "struct.\n",
        stderr);
  return NULL;
}

int set_sign(struct big_num *num, const char *str,
             size_t str_len) {
  num->sign = 0;
  int i = 0;

  // Remove spaces
  for (i = 0; i < str_len - 1; i++)
    if (!isspace(str[i]))
      break;

  if (i >= str_len - 1)
    return error_and_print_message(
        "Error determining sign, string is only "
        "white space.",
        PROVIDED_NULL);

  if (str[i] == '-')
    num->sign = 1;

  return LOCO_SUCCESS;
}

int validate_string(const char *str,
                    unsigned len) {
  int string_start;
  int i;

  // Skip white space
  for (i = 0; i < len - 1; i++)
    if (!isspace(str[i]))
      break;

  if (i >= len - 1)
    return -1;

  string_start = i;

  if (str[i] == '+' || str[i] == '-')
    i++;

  if (isdigit(str[i]) != 0)
    return -1;

  return string_start;
};

int big_num_init(struct big_num **num,
                 const char *str, unsigned len) {
  if (str == NULL || len == 0)
    return error_and_print_message(
        "Provided null parameter to "
        "`big_num_init`.",
        PROVIDED_NULL);

  int string_start = validate_string(str, len);

  if (string_start >= len)
    return error_and_print_message(
        "Failed to validate big number string.",
        LOCO_FAIL);

  const unsigned max_digits = 19;
  unsigned num_digits =
      (len + max_digits - 1) / max_digits;

  *num = big_num_alloc(num_digits);

  if (*num == NULL)
    return ALLOC_ERROR;

  int error = set_sign(*num, str, len);
  if (error != LOCO_SUCCESS)
    return error;

  for (int i = 0; i < num_digits; i++) {
  }
}
