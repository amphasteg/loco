struct suite_list {
  unsigned size;
  struct test_suite **ptr_list;
};

struct suite_list *init_suite_list(void);

void append_item(struct suite_list *list, struct test_suite *new_item);
