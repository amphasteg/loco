#include <bignum/bignum.h>
#include <bignum/operations.h>
#include <error.h>
#include <loco_response_codes.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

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
