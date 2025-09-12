#ifndef S21_DECIMAL_EXTENDED_H
#define S21_DECIMAL_EXTENDED_H

#include <stdio.h>

#include "../s21_decimal.h"

#define SIZE_INT(val) (int)(sizeof(val) / sizeof(int))

int s21_get_sign(s21_decimal decimal);
int s21_get_scale(s21_decimal decimal);
int s21_get_sign_big_decimal(s21_big_decimal decimal);
void s21_big_add_0_end(s21_big_decimal *big_dec);
void s21_set_sign(s21_decimal *value, int sign);
void s21_set_sign_big_decimal(s21_big_decimal *big_dec, int sign);
void s21_set_scale(s21_decimal *value, int scale);
void s21_set_scale_big_decimal(s21_big_decimal *big_dec, int scale);
void s21_normaliz_decimal(s21_decimal dec_1, s21_decimal dec_2,
                          s21_big_decimal *big_dec_1,
                          s21_big_decimal *big_dec_2);
int s21_is_correct(s21_decimal value);
int s21_is_zero(s21_decimal s21_dec);
int s21_is_decimal_valid(s21_decimal value);
void s21_equate_values(s21_decimal value, s21_decimal *result, int n);
void s21_normalize(s21_decimal *value_1, s21_decimal *value_2);

#endif