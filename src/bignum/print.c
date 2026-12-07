#include <bignum/bignum.h>
#include <stdio.h>

void print_big_num(const struct big_num *num) {
  if (num == NULL) {
    fputs("Cannot print null number.\n", stderr);
    return;
  }

  if (num->digits == NULL || num->array_len) {
    fputs("Cannot print null number.\n", stderr);
    return;
  }

  if (num->sign == 1)
    putchar('-');

  for (int digit = 0; digit < num->array_len; digit++) {
    printf("%llu", num->digits[digit]);
  }
}
