#ifndef BIGNUM
#define BIGNUM
#define MAX_DIGITS 19
#define MAX_NUM 9999999999999999999ULL
#define POSITIVE 0
#define NEGATIVE 1

struct big_num {
  unsigned sign : 1; // 0=positive, 1=negative
  unsigned array_len;
  /* Guranteed to be 64 bits, can represent 19
  base 10 digits (9,999,999,999,999,999,999) */
  unsigned long long *digits;
};

/**
 * @param len Length of the string - not including
 * the null terminator
 */
int big_num_init(struct big_num **num, char *str, unsigned len);

void print_big_num(const struct big_num *num);

#endif
