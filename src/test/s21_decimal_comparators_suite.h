#ifndef S21_DECIMAL_COMPARATORS_SUITE_H
#define S21_DECIMAL_COMPARATORS_SUITE_H

#include <check.h>

#include "s21_decimal.h"

#define DEC(v0, v1, v2, v3) \
  {                         \
    { v0, v1, v2, v3 }      \
  }

#define S21_TEST_CASE(name, s21_dec_1, s21_dec_2, is_less, is_greater,       \
                      is_equal, is_less_or_equal, is_greater_or_equal,       \
                      is_not_equal)                                          \
  START_TEST(comparison_tests_##name) {                                      \
    s21_decimal s21_decimal_1 = s21_dec_1;                                   \
    s21_decimal s21_decimal_2 = s21_dec_2;                                   \
                                                                             \
    ck_assert_int_eq(s21_is_less(s21_decimal_1, s21_decimal_2), is_less);    \
    ck_assert_int_eq(s21_is_less(s21_decimal_2, s21_decimal_1), is_greater); \
    ck_assert_int_eq(s21_is_greater(s21_decimal_1, s21_decimal_2),           \
                     is_greater);                                            \
    ck_assert_int_eq(s21_is_greater(s21_decimal_2, s21_decimal_1), is_less); \
    ck_assert_int_eq(s21_is_equal(s21_decimal_1, s21_decimal_2), is_equal);  \
    ck_assert_int_eq(s21_is_equal(s21_decimal_2, s21_decimal_1), is_equal);  \
    ck_assert_int_eq(s21_is_less_or_equal(s21_decimal_1, s21_decimal_2),     \
                     is_less_or_equal);                                      \
    ck_assert_int_eq(s21_is_less_or_equal(s21_decimal_2, s21_decimal_1),     \
                     is_greater_or_equal);                                   \
    ck_assert_int_eq(s21_is_greater_or_equal(s21_decimal_1, s21_decimal_2),  \
                     is_greater_or_equal);                                   \
    ck_assert_int_eq(s21_is_greater_or_equal(s21_decimal_2, s21_decimal_1),  \
                     is_less_or_equal);                                      \
    ck_assert_int_eq(s21_is_not_equal(s21_decimal_1, s21_decimal_2),         \
                     is_not_equal);                                          \
    ck_assert_int_eq(s21_is_not_equal(s21_decimal_2, s21_decimal_1),         \
                     is_not_equal);                                          \
  }                                                                          \
  END_TEST
#endif
