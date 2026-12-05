#include <ctype.h>
#include <error.h>
#include <loco_response_codes.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIGITS 19

struct big_num {
  unsigned sign : 1; // 0=positive, 1=negative
  unsigned array_len;
  /* Guranteed to be 64 bits, can represent 19
  base 10 digits (9,999,999,999,999,999,999) */
  unsigned long long *digits;
};

struct big_num *big_num_alloc(unsigned digits) {
  struct big_num *bignum = malloc(sizeof(struct big_num));

  if (bignum == NULL)
    goto alloc_error;

  bignum->sign = 0;
  bignum->array_len = digits;

  bignum->digits = calloc(digits, sizeof(unsigned long long));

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

unsigned first_not_space(char *str, unsigned len) {
  unsigned start;
  for (start = 0; start < len; start++)
    if (!isspace(str[start]))
      break;

  return start;
}

unsigned get_start_index(char *str, unsigned len) {
  unsigned start = first_not_space(str, len);

  if (start == len - 1)
    return LOCO_FAIL;

  return start;
}

void set_sign(struct big_num *num, const char sign) {
  num->sign = 0;

  if (sign == '-')
    num->sign = 1;
}

void skip_digits(const char *str, const unsigned len,
                 unsigned *new_len) {
  while ((*new_len)++ < len)
    if (!isdigit(str[*new_len]))
      return;
}

unsigned get_str_len(const char *str, const unsigned start_index,
                     unsigned len) {
  int new_len = 0;

  str += start_index;
  len -= start_index;

  if (*str == '+' || *str == '-')
    new_len++;

  for (; new_len < len; new_len++)
    if (!isdigit(str[new_len]))
      break;

  if (new_len == 0)
    return error_and_print_message("Did not provide a number.",
                                   LOCO_FAIL);

  return new_len;
}

int sanitize_and_validate(char **str, unsigned *len) {
  if (*str == NULL || *len == 0)
    return error_and_print_message("Provided null string.",
                                   LOCO_FAIL);

  unsigned start_index = get_start_index(*str, *len);

  if (start_index == LOCO_FAIL)
    return error_and_print_message("Provided only whitespace.",
                                   LOCO_FAIL);

  unsigned new_len = get_str_len(*str, start_index, *len);

  if (new_len == LOCO_FAIL)
    return error_and_print_message("Did not provide a number.",
                                   LOCO_FAIL);

  *str = (*str) + start_index;
  *len = new_len;

  return LOCO_SUCCESS;
};

unsigned long long atoull(const char digit) { return digit - '0'; }

unsigned long long get_digit(const char *str,
                             const unsigned str_index,
                             const unsigned len) {
  const unsigned base = 10;
  const unsigned place = str_index % MAX_DIGITS;

  const unsigned long long digit = atoull(str[len - 1 - str_index]);

  const unsigned long long multiplier = pow(base, place);
  return digit * multiplier;
}

void str_to_bignum(struct big_num *num, const char *str,
                   const unsigned len) {
  for (int str_index = 0; str_index < len; str_index++) {
    unsigned digit_index = str_index / MAX_DIGITS;

    num->digits[digit_index] = get_digit(str, str_index, len);
  }
}

int big_num_init(struct big_num **num, char *str, unsigned len) {
  if (sanitize_and_validate(&str, &len) != LOCO_SUCCESS)
    return error_and_print_message(
        "Failed to validate big number string.", LOCO_FAIL);

  unsigned num_digits = (len + MAX_DIGITS - 1) / MAX_DIGITS;

  *num = big_num_alloc(num_digits);

  if (*num == NULL)
    return ALLOC_ERROR;

  set_sign(*num, *str);
  str_to_bignum(*num, str, len);

  return LOCO_SUCCESS;
}
