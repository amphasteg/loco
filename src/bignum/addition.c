#include <bignum/bignum.h>
#include <bignum/operations.h>
#include <limits.h>
#include <loco_response_codes.h>

int add_digit(unsigned long long augend,
              const unsigned long long addend) {
  unsigned carry = 0;
  unsigned long long difference = MAX_NUM - addend;

  if (difference <= addend) {
    difference = addend - difference;
    augend = difference;
    carry = 1;
  } else
    augend += addend;

  return carry;
}

int add_with_carry(struct big_num *num, unsigned long long addend) {
  int carry;

  for (unsigned current_index = num->array_len - 1;
       (carry = add_digit(num->digits[current_index], addend)) &&
       current_index >= 0;
       current_index--)
    addend = carry;

  return carry;
}

void positive_addition(struct big_num *num,
                       const unsigned long long addend) {
  if (!add_with_carry(num, addend))
    loco_errno = LOCO_SUCCESS;

  alloc_digits(num, 1);

  loco_errno = LOCO_SUCCESS;
}

int bignum_add_int(struct big_num *num,
                   const unsigned long long number) {
  if (num->sign == POSITIVE)
    positive_addition(num, number);

  return LOCO_SUCCESS;
}
