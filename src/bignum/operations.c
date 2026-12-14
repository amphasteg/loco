#include "bignum/bignum.h"
#include <bignum/operations.h>
#include <ctype.h>
#include <error.h>
#include <loco_response_codes.h>
#include <stdlib.h>

unsigned first_not_space(char *str, unsigned len) {
  unsigned start;
  for (start = 0; start < len; start++)
    if (!isspace(str[start]))
      break;

  return start;
}

unsigned get_start_index(char *str, unsigned len) {
  unsigned start = first_not_space(str, len);

  if (start == len - 1) {
    loco_errno = LOCO_FAIL;
    return -1;
  }

  return start;
}

void set_sign(struct big_num *num, const char sign) {
  num->sign = POSITIVE;

  if (sign == '-')
    num->sign = NEGATIVE;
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

void sanitize_and_validate(char **str, unsigned *len) {
  if (*str == NULL || *len == 0) {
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

  unsigned long long get_digit(
      const char *str, const unsigned str_index, const unsigned len) {
    const unsigned base = 10;
    const unsigned place = str_index % MAX_DIGITS;

    const unsigned long long digit = atoull(str[len - 1 - str_index]);

    const unsigned long long multiplier = pow(base, place);
    return digit * multiplier;
  }

  void str_to_bignum(struct big_num * num, const char *str,
                     const unsigned len) {
    for (int str_index = 0; str_index < len; str_index++) {
      unsigned digit_index = str_index / MAX_DIGITS;

      num->digits[digit_index] = get_digit(str, str_index, len);
    }
  }
  int alloc_digits(struct big_num * num, const unsigned amount) {
    unsigned new_len = num->array_len + amount;
    unsigned long long *new_digits = realloc(num->digits, new_len);
    if (new_digits == NULL)
      return error_and_print_message(
          "Failed to assign new digit for bignum.", ALLOC_ERROR);

    num->digits = new_digits;
    return LOCO_SUCCESS;
  }
