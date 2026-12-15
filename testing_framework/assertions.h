#include <loco_response_codes.h>
#include <stdio.h>

#define ASSERT_INT_EQUAL(n1, n2)                                               \
  if (n1 != n2) {                                                              \
    printf("Assertion failed at line %u. '%d' is not equal to '%d'.\n",        \
           __LINE__, n1, n2);                                                  \
    return LOCO_FAIL;                                                          \
  }

#define ASSERT_INT_NOT_EQUAL(n1, n2)                                           \
  if (n1 == n2) {                                                              \
    printf("Assertion failed at line %u. Both values are equal to '%d'.\n",    \
           __LINE__, n1);                                                      \
    return LOCO_FAIL;                                                          \
  }

#define ASSERT_INT_NOT_ZERO(n)                                                 \
  if (n == 0) {                                                                \
    printf("Assertion failed at line %u. Value is zero.\n", __LINE__);         \
    return LOCO_FAIL;                                                          \
  }

#define ASSERT_INT_ZERO(n)                                                     \
  if (n != 0) {                                                                \
    printf("Assertion failed at line %u. '%d' is not zero", __LINE__, n);      \
    return LOCO_FAIL;                                                          \
  }

#define ASSERT_PTR_NOT_NULL(p1)                                                \
  if (p1 == NULL) {                                                            \
    printf("Assertion failed at line %u. Pointer is null.\n", __LINE__);       \
    return LOCO_FAIL;                                                          \
  }

#define ASSERT_PTR_NULL(p1)                                                    \
  if (p1 != NULL) {                                                            \
    printf("Assertion failed at line %u. Pointer '%p' is not null.\n",         \
           __LINE__, p1);                                                      \
    return LOCO_FAIL;                                                          \
  }

#define ASSERT_STRING_EQUAL(str1, str2)                                        \
  if (strcmp(str1, str2) != 0) {                                               \
    printf("Assertion failed at line %u. '%s' is not equal to '%s'.\n",        \
           __LINE__ - 1, str1, str2);                                          \
    return LOCO_FAIL;                                                          \
  }
