#include <bignum/bignum.h>
#include <stdio.h>

unsigned find_digits(const unsigned long long num) {
  /* This function is really bad looking, but as far as I can tell, it
   * is the fastest way to determine how many digits in a number. */
  if (num < 10)
    return 1;
  if (num < 100)
    return 2;
  if (num < 1000)
    return 3;
  if (num < 10000)
    return 4;
  if (num < 100000)
    return 5;
  if (num < 1000000)
    return 6;
  if (num < 10000000)
    return 7;
  if (num < 100000000)
    return 8;
  if (num < 1000000000)
    return 9;
  if (num < 10000000000)
    return 10;
  if (num < 100000000000)
    return 11;
  if (num < 1000000000000)
    return 12;
  if (num < 10000000000000)
    return 13;
  if (num < 100000000000000)
    return 14;
  if (num < 1000000000000000)
    return 15;
  if (num < 10000000000000000)
    return 16;
  if (num < 100000000000000000)
    return 17;
  if (num < 1000000000000000000)
    return 18;
  return 19;
}

void print_zeros(const unsigned digits) {
  unsigned zeros_to_print = MAX_DIGITS - digits;
  while (zeros_to_print-- > 0)
    putchar('0');
}

void print_digits(const struct big_num *num) {
  int digit = 0;
  // Print the leading digit with no leading zeros
  printf("%llu", num->digits[digit++]);

  while (digit++ < num->array_len) {
    const unsigned digits = find_digits(num->digits[digit]);
    print_zeros(digits);
    printf("%llu", num->digits[digit]);
  }
}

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

  print_digits(num);
}
