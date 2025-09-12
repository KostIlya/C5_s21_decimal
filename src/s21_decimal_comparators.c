#include "./common/s21_decimal_extended.h"
#include "s21_decimal.h"

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int result = kS21DecimalCompResultFalse;

  int sign_1 = s21_get_sign(value_1);
  int sign_2 = s21_get_sign(value_2);
  s21_big_decimal s21_big_dec_1 = {0};
  s21_big_decimal s21_big_dec_2 = {0};
  int is_comparisons = 0;

  is_comparisons = (!s21_is_zero(value_1) || !s21_is_zero(value_2));

  if (is_comparisons) {
    if (sign_1 != sign_2) {
      if (sign_1) {
        result = kS21DecimalCompResultTrue;
      }
    } else {
      s21_normaliz_decimal(value_1, value_2, &s21_big_dec_1, &s21_big_dec_2);
      for (int i = 6; i >= 0 && is_comparisons; i--) {
        if (sign_1) {
          if ((unsigned int)s21_big_dec_1.bits[i] >
              (unsigned int)s21_big_dec_2.bits[i]) {
            result = kS21DecimalCompResultTrue;
            is_comparisons = 0;
          } else if ((unsigned int)s21_big_dec_1.bits[i] <
                     (unsigned int)s21_big_dec_2.bits[i]) {
            is_comparisons = 0;
          }
        } else {
          if ((unsigned int)s21_big_dec_1.bits[i] <
              (unsigned int)s21_big_dec_2.bits[i]) {
            result = kS21DecimalCompResultTrue;
            is_comparisons = 0;
          } else if ((unsigned int)s21_big_dec_1.bits[i] >
                     (unsigned int)s21_big_dec_2.bits[i]) {
            is_comparisons = 0;
          }
        }
      }
    }
  }

  return result;
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  int result = 0;
  result = s21_is_less(value_2, value_1);
  return result;
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = kS21DecimalCompResultTrue;
  int sign_1 = s21_get_sign(value_1);
  int sign_2 = s21_get_sign(value_2);
  s21_big_decimal s21_big_dec_1 = {0};
  s21_big_decimal s21_big_dec_2 = {0};
  int is_comparisons = 0;

  is_comparisons = (!s21_is_zero(value_1) || !s21_is_zero(value_2));

  if (is_comparisons) {
    if (sign_1 != sign_2) {
      result = kS21DecimalCompResultFalse;
    } else {
      s21_normaliz_decimal(value_1, value_2, &s21_big_dec_1, &s21_big_dec_2);
      for (int i = 6; i >= 0 && is_comparisons; i--) {
        if ((unsigned int)s21_big_dec_1.bits[i] !=
            (unsigned int)s21_big_dec_2.bits[i]) {
          is_comparisons = 0;
          result = kS21DecimalCompResultFalse;
        }
      }
    }
  }

  return result;
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = !s21_is_equal(value_1, value_2);
  return result;
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  int result =
      s21_is_greater(value_1, value_2) || s21_is_equal(value_1, value_2);
  return result;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
  return result;
}
