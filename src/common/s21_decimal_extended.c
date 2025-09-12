#include "s21_decimal_extended.h"

#define META_INFO_WORD_INDEX (3)
#define SIGN_MASK ((unsigned int)1 << 31)
#define SCALE_MASK (0x00FF0000)
#define SCALE_OFFSET (16)
#define SCALE_MAX (0x1C)

int s21_get_sign(s21_decimal decimal) {
  return (decimal.bits[META_INFO_WORD_INDEX] & SIGN_MASK) != 0;
}

int s21_get_scale(s21_decimal decimal) {
  int scale;
  scale = (decimal.bits[3] >> 16) & 255;
  return scale;
}

int s21_get_sign_big_decimal(s21_big_decimal value) {
  return ((unsigned int)value.bits[7] >> 31) & 1;
}

void s21_big_add_0_end(s21_big_decimal *big_dec) {
  unsigned long offset = 0;
  for (int i = 0; i < 7; i++) {
    unsigned long temp =
        (unsigned long)(unsigned int)big_dec->bits[i] * 10 + offset;
    big_dec->bits[i] = (int)(temp & 0b11111111111111111111111111111111);
    offset = temp >> 32;
  }
}

void s21_set_sign(s21_decimal *value, int sign) {
  if (!sign)
    value->bits[META_INFO_WORD_INDEX] &= ~SIGN_MASK;
  else
    value->bits[META_INFO_WORD_INDEX] |= SIGN_MASK;
}

void s21_set_sign_big_decimal(s21_big_decimal *big_dec, int sign) {
  if (sign == 1) {
    big_dec->bits[7] |= (unsigned int)1 << 31;
  } else if (sign == 0) {
    big_dec->bits[7] &= ~((unsigned int)1 << 31);
  }
}

void s21_set_scale(s21_decimal *value, int scale) {
  scale = scale > SCALE_MAX ? SCALE_MAX : scale;
  value->bits[META_INFO_WORD_INDEX] &= ~SCALE_MASK;
  value->bits[META_INFO_WORD_INDEX] |= (scale << SCALE_OFFSET);
}

void s21_set_scale_big_decimal(s21_big_decimal *big_dec, int scale) {
  int sign = s21_get_sign_big_decimal(*big_dec);
  big_dec->bits[7] = 0;
  big_dec->bits[7] |= scale << 16;
  s21_set_sign_big_decimal(big_dec, sign);
}

void s21_normaliz_decimal(s21_decimal dec_1, s21_decimal dec_2,
                          s21_big_decimal *big_dec_1,
                          s21_big_decimal *big_dec_2) {
  for (int i = 0; i < 3; i++) {
    big_dec_1->bits[i] = dec_1.bits[i];
    big_dec_2->bits[i] = dec_2.bits[i];
  }

  big_dec_1->bits[7] = dec_1.bits[3];
  big_dec_2->bits[7] = dec_2.bits[3];

  int scale_dec_1 = s21_get_scale(dec_1);
  int scale_dec_2 = s21_get_scale(dec_2);

  int max_scale = (scale_dec_1 >= scale_dec_2) ? scale_dec_1 : scale_dec_2;

  for (int i = scale_dec_1; i < max_scale; i++) {
    s21_big_add_0_end(big_dec_1);
  }

  for (int i = scale_dec_2; i < max_scale; i++) {
    s21_big_add_0_end(big_dec_2);
  }

  s21_set_scale_big_decimal(big_dec_1, max_scale);
  s21_set_scale_big_decimal(big_dec_2, max_scale);
}

int s21_is_correct(s21_decimal value) {
  int result = 1;
  int mask = 0x7F00FFFF;
  if ((value.bits[META_INFO_WORD_INDEX] & mask) ||
      (s21_get_scale(value) > 28)) {
    result = 0;
  }
  return result;
}

int s21_is_zero(s21_decimal value) {
  return (value.bits[0] == 0 && value.bits[1] == 0 && value.bits[2] == 0) ? 1
                                                                          : 0;
}

int s21_is_decimal_valid(s21_decimal value) {
  int code = 0;
  if (s21_get_scale(value) > 28) code = 1;
  return code;
}

void s21_equate_values(s21_decimal value, s21_decimal *result, int n) {
  if (n == 2 || n == 3) {
    for (int i = 0; i <= 3; i++) result->bits[i] = value.bits[i];
    if (n == 2) result->bits[3] = 0;
  }
};

void s21_normalize(s21_decimal *value_1, s21_decimal *value_2) {
  if (!s21_is_zero((s21_decimal)*value_1) &&
      !s21_is_zero((s21_decimal)*value_2)) {
    int scale_1 = s21_get_scale(*value_1);
    int scale_2 = s21_get_scale(*value_2);
    while (scale_1 != scale_2) {
      if (scale_1 < scale_2) {
        s21_mul(*value_1, (s21_decimal){{10, 0, 0, 0}}, value_1);
        s21_set_scale(value_1, scale_1 + 1);
        scale_1++;
      } else {
        s21_mul(*value_2, (s21_decimal){{10, 0, 0, 0}}, value_2);
        s21_set_scale(value_2, scale_2 + 1);
        scale_2++;
      }
    }
  }
}
