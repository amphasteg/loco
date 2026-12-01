struct big_num;

/**
 * @param len Length of the string - not including
 * the null terminator
 */
int big_num_init(struct big_num **num, const char *str, unsigned size);

int big_num_add_int(struct big_num *num, int number);
