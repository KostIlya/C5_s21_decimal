#include "./common/s21_decimal_extended.h"
#include "s21_decimal.h"

#define MAX_POW 8

int s21_pow(s21_decimal value, int power, s21_decimal *result);
int s21_is_odd(s21_decimal value);
int s21_get_first_digit(s21_decimal value, int *result);

int s21_floor(s21_decimal value, s21_decimal *result) {
  if (!result || !s21_is_correct(value)) return kS21DecimalOtherResultError;
  s21_truncate(value, result);
  int first_number_remainder = 0;
  int code = s21_get_first_digit(value, &first_number_remainder);
  if (!code && s21_get_sign(*result) && s21_get_scale(value) &&
      first_number_remainder) {
    s21_decimal one = {{1, 0, 0, 0}};
    code = s21_sub(*result, one, result);
    if (code != kS21DecimalOpResultOk) code = kS21DecimalOtherResultError;
  }
  return code;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  if (!result || !s21_is_correct(value)) return kS21DecimalOtherResultError;
  int code = s21_truncate(value, result);
  int scale = s21_get_scale(value);
  if (scale > 0) {
    int first_number_remainder = 0;
    code = s21_get_first_digit(value, &first_number_remainder);
    if ((first_number_remainder > 5) ||
        ((s21_is_odd(*result)) && (first_number_remainder == 5))) {
      int sign = s21_get_sign(*result);
      s21_set_sign(result, 0);
      s21_decimal one = {{1, 0, 0, 0}};
      code = s21_add(*result, one, result);
      s21_set_sign(result, sign);
    }
  }
  return code;
}

int s21_get_first_digit(s21_decimal value, int *result) {
  int scale = s21_get_scale(value);
  s21_decimal ten = {{10, 0, 0, 0}};
  s21_decimal divider = {{10, 0, 0, 0}};
  s21_decimal remainder = {0};
  s21_decimal plug = {0};

  s21_pow(divider, scale, &divider);
  s21_div_remain(value, divider, &plug, &remainder);
  int code = s21_div(divider, ten, &divider);
  s21_div_remain(remainder, divider, &remainder, &plug);

  *result = remainder.bits[0];
  return code;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  if (!result || !s21_is_correct(value)) return kS21DecimalOtherResultError;
  int code = kS21DecimalOtherResultOk;
  int scale = s21_get_scale(value);
  if (scale != 0) {
    int sign = s21_get_sign(value);

    s21_decimal divider = {{10, 0, 0, 0}};
    code = s21_pow(divider, scale, &divider);
    if (code == kS21DecimalOpResultOk) {
      s21_decimal plug = {0};
      s21_div_remain(value, divider, result, &plug);
      s21_set_sign(result, sign);
    } else {
      code = kS21DecimalOtherResultError;
    }
  } else {
    *result = value;
  }
  return code;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  if (!result || !s21_is_correct(value)) return kS21DecimalOtherResultError;
  int code = kS21DecimalOtherResultOk;
  *result = value;
  if (!s21_is_zero(value)) {
    int new_sign = ~s21_get_sign(value) & 1;
    s21_set_sign(result, new_sign);
  }
  return code;
}

int s21_pow(s21_decimal value, int power, s21_decimal *result) {
  if (!result) return kS21DecimalOtherResultError;
  int code = kS21DecimalOtherResultOk;
  result->bits[0] = 1;
  result->bits[1] = result->bits[2] = result->bits[3] = 0;
  for (int i = 0; code == kS21DecimalOtherResultOk && i < power; i++) {
    code = s21_mul(*result, value, result);
  }
  return code;
}

int s21_is_odd(s21_decimal value) { return value.bits[0] && 1; }