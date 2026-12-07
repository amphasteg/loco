#include <bignum/bignum.h>
#include <bignum/operations.h>
#include <limits.h>
#include <loco_response_codes.h>

int bignum_add_int(struct big_num *num,
                   const unsigned long long number) {
  const unsigned long long max = LONG_LONG_MAX;
  unsigned long long digit_to_add = num->digits[num->array_len - 1];
  unsigned long long distance_from_max = max - digit_to_add;

  if (distance_from_max < number) {
    num->digits[num->array_len] += number;
    return LOCO_SUCCESS;
  }

  unsigned long long new_digit = distance_from_max - number;

  int err = alloc_digits(num, 1);

  if (err != LOCO_SUCCESS)
    return err;

  num->digits[num->array_len - 1] = new_digit;
  num->digits[num->array_len - 2] = max;

  return LOCO_SUCCESS;
}
