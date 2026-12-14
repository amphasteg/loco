#ifndef BIGNUM_OP
#define BIGNUM_OP
#include <bignum/addition.h>

int alloc_digits(struct big_num *num, unsigned amount);

void sanitize_and_validate(char **str, unsigned *len);

void set_sign(struct big_num *num, const char sign);

void str_to_bignum(struct big_num *num, const char *str, const unsigned len);
#endif
