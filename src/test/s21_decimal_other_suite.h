#ifndef S21_DECIMAL_OTHER_H
#define S21_DECIMAL_OTHER_H

#include <check.h>

#include "s21_decimal.h"

#define DEC(v0, v1, v2, v3) \
  {                         \
    { v0, v1, v2, v3 }      \
  }

#define S21_NULL ((void*)0)

#define S21_OTHER(name, function, s21_dec, expected_result, code_result) \
  START_TEST(test_other_##function##_##name) {                           \
    s21_decimal value = s21_dec;                                         \
    s21_decimal expected = expected_result;                              \
    s21_decimal result = {0};                                            \
                                                                         \
    int code = function(value, &result);                                 \
                                                                         \
    ck_assert_int_eq(code, code_result);                                 \
    for (int i = 0; code == kS21DecimalOtherResultOk && i < 4; i++) {    \
      ck_assert_int_eq(result.bits[i], expected.bits[i]);                \
    }                                                                    \
  }                                                                      \
  END_TEST

#define S21_OTHER_WITH_NULL(function)                    \
  START_TEST(test_other_with_null_##function) {          \
    s21_decimal value = {0};                             \
                                                         \
    int code = function(value, S21_NULL);                \
                                                         \
    ck_assert_int_eq(code, kS21DecimalOtherResultError); \
  }                                                      \
  END_TEST
#endif