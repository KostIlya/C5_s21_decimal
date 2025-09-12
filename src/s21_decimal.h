#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <stdio.h>

typedef struct {
  int bits[4];
} s21_decimal;

typedef struct {
  int bits[8];
} s21_big_decimal;

typedef enum s21_decimal_op_result {
  kS21DecimalOpResultOk,
  kS21DecimalOpResultInf,
  kS21DecimalOpResultNegInf,
  kS21DecimalOpResultDivZero,
} s21_decimal_op_result;

void s21_div_remain(s21_decimal value_1, s21_decimal value_2,
                    s21_decimal *result, s21_decimal *remainder);

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

typedef enum s21_decimal_comp_result {
  kS21DecimalCompResultFalse,
  kS21DecimalCompResultTrue
} s21_decimal_comp_result;

int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);

typedef enum s21_decimal_conv_result {
  kS21DecimalConvResultOk,
  kS21DecimalConvResultErr
} s21_decimal_conv_result;

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

typedef enum s21_decimal_other_result {
  kS21DecimalOtherResultOk,
  kS21DecimalOtherResultError
} s21_decimal_other_result;

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

#endif