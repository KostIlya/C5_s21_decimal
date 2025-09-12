#include <check.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>

#include "common/s21_decimal_extended.h"
#include "s21_decimal.h"

#define MAX_DECIMAL (79228162514264337593543950335.0F)

START_TEST(test_from_int_to_decimal) {
  s21_decimal dec;

  ck_assert_int_eq(s21_from_int_to_decimal(12345, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], 12345);
  ck_assert_int_eq(s21_get_scale(dec), 0);
  ck_assert_int_eq(s21_get_sign(dec), 0);

  ck_assert_int_eq(s21_from_int_to_decimal(-6789, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], 6789);
  ck_assert_int_eq(s21_get_sign(dec), 1);

  ck_assert_int_eq(s21_from_int_to_decimal(0, &dec), kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], 0);

  ck_assert_int_eq(s21_from_int_to_decimal(INT_MAX, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], INT_MAX);

  ck_assert_int_eq(s21_from_int_to_decimal(INT_MIN, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_uint_eq((unsigned int)dec.bits[0], (unsigned int)INT_MAX + 1);
  ck_assert_int_eq(s21_get_sign(dec), 1);

  ck_assert_int_eq(s21_from_int_to_decimal(123, NULL),
                   kS21DecimalConvResultErr);
}
END_TEST

START_TEST(test_from_float_to_decimal) {
  s21_decimal dec;

  ck_assert_int_eq(s21_from_float_to_decimal(123.456f, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], 1234560013);
  ck_assert_int_eq(s21_get_scale(dec), 7);

  ck_assert_int_eq(s21_from_float_to_decimal(-78.9f, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], 789000015);
  ck_assert_int_eq(s21_get_scale(dec), 7);
  ck_assert_int_eq(s21_get_sign(dec), 1);

  ck_assert_int_eq(s21_from_float_to_decimal(0.0f, &dec),
                   kS21DecimalConvResultOk);
  ck_assert_int_eq(dec.bits[0], 0);

  ck_assert_int_eq(s21_from_float_to_decimal(1.23e-10f, &dec),
                   kS21DecimalConvResultErr);
  ck_assert_int_eq(s21_get_scale(dec), 0);

  ck_assert_int_eq(s21_from_float_to_decimal(NAN, &dec),
                   kS21DecimalConvResultErr);
  ck_assert_int_eq(s21_from_float_to_decimal(INFINITY, &dec),
                   kS21DecimalConvResultErr);

  ck_assert_int_eq(s21_from_float_to_decimal(FLT_MAX, &dec),
                   kS21DecimalConvResultErr);
  ck_assert_int_eq(s21_from_float_to_decimal(FLT_MIN, &dec),
                   kS21DecimalConvResultErr);

  ck_assert_int_eq(s21_from_float_to_decimal(1.23f, NULL),
                   kS21DecimalConvResultErr);
}
END_TEST

START_TEST(test_from_decimal_to_int) {
  s21_decimal dec;
  int res;

  s21_from_int_to_decimal(12345, &dec);
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &res), kS21DecimalConvResultOk);
  ck_assert_int_eq(res, 12345);

  s21_from_int_to_decimal(-6789, &dec);
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &res), kS21DecimalConvResultOk);
  ck_assert_int_eq(res, -6789);

  s21_from_float_to_decimal(123.99f, &dec);
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &res), kS21DecimalConvResultOk);
  ck_assert_int_eq(res, 123);

  s21_from_int_to_decimal(INT_MAX, &dec);
  dec.bits[0] += 1;  // Делаем больше INT_MAX
  ck_assert_int_eq(s21_from_decimal_to_int(dec, &res),
                   kS21DecimalConvResultErr);

  ck_assert_int_eq(s21_from_decimal_to_int(dec, NULL),
                   kS21DecimalConvResultErr);
}
END_TEST

START_TEST(test_from_decimal_to_float) {
  s21_decimal dec;
  float res;

  s21_from_float_to_decimal(123.456f, &dec);
  ck_assert_int_eq(s21_from_decimal_to_float(dec, &res),
                   kS21DecimalConvResultOk);
  ck_assert(fabs(res - 123.456f) < 1e-6);

  s21_from_float_to_decimal(-78.9f, &dec);
  ck_assert_int_eq(s21_from_decimal_to_float(dec, &res),
                   kS21DecimalConvResultOk);
  ck_assert(fabs(res - (-78.9f)) < 1e-6);

  s21_set_scale(&dec, 0);
  s21_set_sign(&dec, 0);
  for (int i = 0; i < 3; i++) dec.bits[i] = 0xFFFFFFFF;
  ck_assert_int_eq(s21_from_decimal_to_float(dec, &res),
                   kS21DecimalConvResultOk);
  ck_assert_float_eq(res, MAX_DECIMAL);

  ck_assert_int_eq(s21_from_decimal_to_float(dec, NULL),
                   kS21DecimalConvResultErr);
}
END_TEST

START_TEST(test_float_rounding_more_than_7_digits) {
  s21_decimal dec;
  float src;
  float converted;

  src = 1.2345678f;
  ck_assert_int_eq(s21_from_float_to_decimal(src, &dec),
                   kS21DecimalConvResultOk);
  s21_from_decimal_to_float(dec, &converted);

  char buf[32];
  snprintf(buf, sizeof(buf), "%.7g", converted);
  int digit_count = 0;
  for (char *p = buf; *p; p++) {
    if (*p >= '0' && *p <= '9') digit_count++;
  }
  ck_assert_int_eq(digit_count, 7);

  ck_assert(fabs(converted - 1.234568f) < 1e-6);

  src = 9.87654321f;
  ck_assert_int_eq(s21_from_float_to_decimal(src, &dec),
                   kS21DecimalConvResultOk);
  s21_from_decimal_to_float(dec, &converted);

  snprintf(buf, sizeof(buf), "%.7g", converted);
  digit_count = 0;
  for (char *p = buf; *p; p++) {
    if (*p >= '0' && *p <= '9') digit_count++;
  }
  ck_assert_int_eq(digit_count, 7);
  ck_assert(fabs(converted - 9.876543f) < 1e-6);

  src = 1234567.8f;
  ck_assert_int_eq(s21_from_float_to_decimal(src, &dec),
                   kS21DecimalConvResultOk);
  s21_from_decimal_to_float(dec, &converted);

  snprintf(buf, sizeof(buf), "%.7g", converted);
  digit_count = 0;
  for (char *p = buf; *p; p++) {
    if (*p >= '0' && *p <= '9') digit_count++;
  }
  ck_assert_int_eq(digit_count, 7);
  ck_assert(fabs(converted - 1234568.0f) < 1.0f);
}
END_TEST

Suite *create_decimal_converters_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_decimal_converters");
  tc_core = tcase_create("");

  tcase_add_test(tc_core, test_from_int_to_decimal);
  tcase_add_test(tc_core, test_from_float_to_decimal);
  tcase_add_test(tc_core, test_from_decimal_to_int);
  tcase_add_test(tc_core, test_from_decimal_to_float);
  tcase_add_test(tc_core, test_float_rounding_more_than_7_digits);

  suite_add_tcase(s, tc_core);

  return s;
}