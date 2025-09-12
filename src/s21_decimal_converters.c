#include <float.h>
#include <math.h>
#include <stdint.h>

#include "common/s21_decimal_extended.h"
#include "s21_decimal.h"

#define MIN_DECIMAL (1e-28)
#define MAX_DECIMAL (79228162514264337593543950335.0F)
#define SCALE_MAX (28)

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  if (!dst) return kS21DecimalConvResultErr;

  dst->bits[0] = dst->bits[1] = dst->bits[2] = dst->bits[3] = 0;

  if (src < 0) {
    s21_set_sign(dst, -1);
    dst->bits[0] = -src;
  } else {
    dst->bits[0] = src;
  }

  s21_set_scale(dst, 0);
  return kS21DecimalConvResultOk;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  if (!dst) return kS21DecimalConvResultErr;

  dst->bits[0] = dst->bits[1] = dst->bits[2] = dst->bits[3] = 0;

  if (src == 0.0F) {
    s21_set_sign(dst, signbit(src));
    return kS21DecimalConvResultOk;
  }

  if (isinf(src) || isnan(src)) {
    return kS21DecimalConvResultErr;
  }

  if (fabsf(src) > MAX_DECIMAL || fabsf(src) < MIN_DECIMAL) {
    return kS21DecimalConvResultErr;
  }

  int scale = 0;
  double result = fabsf(src);
  const double max_div_ten = MAX_DECIMAL / 10.0F;
  while (scale < 7) {
    if (fabs(round(result) - result) < 1e-6) {
      break;
    }

    if (result > max_div_ten) {
      break;
    }

    result *= 10.0F;
    scale++;
  }

  if (result > MAX_DECIMAL) {
    return kS21DecimalConvResultErr;
  }

  const uint64_t mantissa = (uint64_t)round(result);
  if (mantissa == 0) {
    return kS21DecimalConvResultErr;
  }

  dst->bits[0] = mantissa & 0xFFFFFFFF;
  dst->bits[1] = (mantissa >> 32) & 0xFFFFFFFF;
  dst->bits[2] = 0;

  s21_set_scale(dst, scale);
  s21_set_sign(dst, signbit(src));

  return kS21DecimalConvResultOk;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst) return kS21DecimalConvResultErr;
  if (src.bits[2]) {
    return kS21DecimalConvResultErr;
  }

  uint64_t v =
      (unsigned)src.bits[0] | ((uint64_t)((unsigned)src.bits[1]) << 32);

  const int scale = s21_get_scale(src);
  const int sign = s21_get_sign(src);
  v = v / (unsigned)powf(10, scale);
  if ((sign && v > (INT32_MAX + 1U)) || (!sign && v > INT32_MAX)) {
    return kS21DecimalConvResultErr;
  }

  *dst = sign ? -v : v;
  return kS21DecimalConvResultOk;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (!dst) return kS21DecimalConvResultErr;

  const int sign = s21_get_sign(src);
  if (s21_is_zero(src)) {
    *dst = sign ? -0.0F : 0.0F;
    return kS21DecimalConvResultOk;
  }

  double result = 0.0;
  uint64_t two_in_pow_32 = pow(2, 32);
  for (int i = 2; i >= 0; i--) {
    result = result * two_in_pow_32 + (unsigned)src.bits[i];
  }

  int scale = s21_get_scale(src);
  while (scale > 0) {
    result /= 10.0;
    scale--;
  }

  if (fabs(result) > FLT_MAX) {
    *dst = sign ? -INFINITY : INFINITY;
    return kS21DecimalConvResultErr;
  }

  if (fabs(result) < FLT_MIN && !s21_is_zero(src)) {
    *dst = sign ? -0.0F : 0.0F;
    return kS21DecimalConvResultOk;
  }

  *dst = (float)(sign ? -result : result);
  return kS21DecimalConvResultOk;
}
