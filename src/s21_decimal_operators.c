#include <stdio.h>

#include "./common/s21_decimal_extended.h"
#include "s21_decimal.h"

int s21_add_simple(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result) {
  *result = (s21_decimal){0};
  int code = kS21DecimalOpResultOk;
  unsigned vume = 0;
  for (int i = 0; i < 3; i++) {
    unsigned b1 = value_1.bits[i], b2 = value_2.bits[i], sum = 0;
    sum = b1 + b2 + vume;
    result->bits[i] = sum;
    vume = (sum < b1 || sum < b2) ? 1 : 0;
    if (i == 2 && vume) code = kS21DecimalOpResultInf;
  }
  return code;
}

unsigned s21_div_simple(const s21_decimal *value, s21_decimal *result) {
  unsigned long long rem = 0ULL;
  for (int i = 2; i >= 0; --i) {
    unsigned long long cur = (rem << 32) | (unsigned)(value->bits[i]);
    result->bits[i] = (unsigned)(cur / 10U);
    rem = cur % 10U;
  }
  result->bits[3] = 0;
  return (unsigned)rem;
}

void s21_bank_round_3(s21_decimal *value, unsigned guard, int sticky) {
  s21_decimal one = {{1, 0, 0, 0}}, temp = {0}, q = {0};
  if (guard == 5) {
    s21_decimal val = *value;
    unsigned last_dec = s21_div_simple(&val, &q);
    if (sticky || (last_dec & 1u)) {
      int rc = s21_add_simple(*value, one, &temp);
      *value = temp;
      if (rc) {
        s21_decimal qq = {0};
        (void)s21_div_simple(value, &qq);
        *value = qq;
      }
    }
  } else if (guard >= 6) {
    int rc = s21_add_simple(*value, one, &temp);
    *value = temp;
    if (rc) {
      (void)s21_div_simple(value, &q);
      *value = q;
    }
  }
}

void s21_bank_round_6(unsigned val[6], unsigned guard) {
  int need_round = 0;
  if (guard == 5) {
    unsigned long long rem = 0ULL;
    for (int i = 5; i >= 0; --i) {
      unsigned long long cur = (rem << 32) | val[i];
      rem = cur % 10U;
    }
    if ((unsigned)rem & 1u) need_round = 1;
  } else if (guard >= 6) {
    need_round = 1;
  }
  if (need_round) {
    unsigned long long c = 1ULL;
    for (int i = 0; i < 6 && c; ++i) {
      unsigned long long s = (unsigned long long)val[i] + c;
      val[i] = (unsigned)s;
      c = s >> 32;
    }
  }
}

int s21_add_complex(s21_decimal value_1, s21_decimal value_2,
                    s21_decimal *result, int *scale) {
  *result = (s21_decimal){0};
  int code = kS21DecimalOpResultOk;
  int guard = -1;
  int sticky = 0;
  code = s21_add_simple(value_1, value_2, result);
  while (code && *scale > 0) {
    s21_decimal val1 = {0}, val2 = {0};
    unsigned g =
        s21_div_simple(&value_1, &val1) + s21_div_simple(&value_2, &val2);
    if (guard < 0)
      guard = (g) % 10u;
    else if (g % 10u)
      sticky = 1;
    --*scale;
    code = s21_add_simple(val1, val2, result);
    if (!code && g >= 10)
      code = s21_add_simple(*result, (s21_decimal){{1, 0, 0, 0}}, result);
  }
  if (!code && guard >= 0) s21_bank_round_3(result, (unsigned)guard, sticky);
  return code;
}

int s21_mul_simple(const s21_decimal *value, unsigned num,
                   s21_decimal *result) {
  *result = (s21_decimal){0};
  unsigned long long c = 0ULL;
  for (int i = 0; i < 3; ++i) {
    unsigned long long cur =
        (unsigned)value->bits[i] * (unsigned long long)num + c;
    result->bits[i] = (unsigned)cur;
    c = cur >> 32;
  }
  return c == 0ULL;
}

int s21_is_dev_by_num(s21_decimal value, int num) {
  return (value.bits[0] == num && value.bits[1] == 0 && value.bits[2] == 0 &&
          !s21_get_scale(value) && !s21_get_sign(value))
             ? 1
             : 0;
}

void s21_div_by_10(s21_decimal value_1, s21_decimal value_2,
                   s21_decimal *result) {
  s21_decimal num = value_1;
  num.bits[3] = 0;
  s21_set_sign(&num, 0);
  s21_decimal q = {0};
  unsigned guard = s21_div_simple(&num, &q);
  s21_bank_round_3(&q, guard, 0);
  s21_equate_values(q, result, 2);
  s21_set_scale(result, s21_get_scale(value_1));
  int sgn = s21_get_sign(value_1) ^ s21_get_sign(value_2);
  s21_set_sign(result, (q.bits[0] | q.bits[1] | q.bits[2]) ? sgn : 0);
}

int s21_get_digit(const s21_decimal *rem, const s21_decimal *den, unsigned *dig,
                  s21_decimal *new_rem) {
  s21_decimal rem10 = {0}, prod = {0};
  int success = 0;
  if (s21_mul_simple(rem, 10u, &rem10)) {
    unsigned lower = 0, higher = 9, best = 0;
    while (lower <= higher) {
      unsigned middle = (lower + higher) / 2;
      (void)s21_mul_simple(den, middle, &prod);
      int cmp = 0;
      for (int i = 2; i >= 0 && cmp == 0; --i) {
        unsigned aa = (unsigned)prod.bits[i], bb = (unsigned)rem10.bits[i];
        if (aa < bb) cmp = -1;
        if (aa > bb) cmp = 1;
      }
      if (cmp <= 0) {
        best = middle;
        lower = middle + 1;
      } else
        higher = middle - 1;
    }
    (void)s21_mul_simple(den, best, &prod);
    unsigned long long br = 0ULL;
    for (int i = 0; i < 3; ++i) {
      unsigned long long av = (unsigned)rem10.bits[i],
                         bv = (unsigned)prod.bits[i] + br;
      unsigned long long d = av - bv;
      new_rem->bits[i] = (unsigned)d;
      br = (av < bv) ? 1ULL : 0ULL;
    }
    new_rem->bits[3] = 0;
    *dig = best;
    success = 1;
  }
  return success;
}

void s21_div_remain(s21_decimal value_1, s21_decimal value_2,
                    s21_decimal *result, s21_decimal *remainder) {
  if ((value_2.bits[0] | value_2.bits[1] | value_2.bits[2]) == 0) return;
  *result = (s21_decimal){0};
  *remainder = (s21_decimal){0};
  value_1.bits[3] = 0;
  value_2.bits[3] = 0;
  for (int i = 95; i >= 0; --i) {
    unsigned carry = 0;
    for (int k = 0; k < 3; ++k) {
      unsigned v = (unsigned)remainder->bits[k];
      unsigned nv = (v << 1) | carry;
      carry = v >> 31;
      remainder->bits[k] = (int)nv;
    }
    remainder->bits[3] = 0;
    if (((unsigned)value_1.bits[i >> 5] >> (i & 31)) & 1u)
      remainder->bits[0] |= 1u;
    int cmp = 0;
    for (int j = 2; j >= 0 && cmp == 0; --j) {
      unsigned aa = (unsigned)remainder->bits[j],
               bb = (unsigned)value_2.bits[j];
      if (aa < bb) cmp = -1;
      if (aa > bb) cmp = 1;
    }
    if (cmp >= 0) {
      s21_decimal tmp = {0};
      unsigned long long borrow = 0ULL;
      for (int j = 0; j < 3; ++j) {
        unsigned long long av = (unsigned)remainder->bits[j];
        unsigned long long bv = (unsigned)value_2.bits[j] + borrow;
        unsigned long long diff = av - bv;
        tmp.bits[j] = (int)diff;
        borrow = (av < bv) ? 1ULL : 0ULL;
      }
      tmp.bits[3] = 0;
      *remainder = tmp;
      result->bits[i >> 5] |= (int)(1u << (i & 31));
    }
  }
  result->bits[3] = 0;
  remainder->bits[3] = 0;
}

int s21_div_without_remain(s21_decimal res, s21_decimal *result, int scale,
                           int sign) {
  int code = kS21DecimalOpResultOk;
  if (scale < 0) {
    int k = -scale;
    s21_decimal t = res;
    while (k-- > 0 && code == 0) {
      s21_decimal tmp = {0};
      if (!s21_mul_simple(&t, 10u, &tmp)) {
        code = sign ? kS21DecimalOpResultNegInf : kS21DecimalOpResultInf;
      }
      t = tmp;
    }
    res = t;
    scale = 0;
  }
  if (code == 0) {
    s21_equate_values(res, result, 2);
    if (scale < 0) scale = 0;
    if (scale > 28) scale = 28;
    s21_set_scale(result, scale);
    s21_set_sign(result, s21_is_zero(res) ? 0 : sign);
  }
  return code;
}

int s21_div_with_remain(s21_decimal res, s21_decimal rem, s21_decimal val,
                        s21_decimal *result, int scale, int sign, int budget) {
  int code = kS21DecimalOpResultOk;
  int inf = sign ? kS21DecimalOpResultNegInf : kS21DecimalOpResultInf;
  int produced = 0;
  while (!s21_is_zero(rem) && produced < budget && code == 0) {
    unsigned d = 0;
    s21_decimal nr = {0}, tmp = {0};
    if (!s21_get_digit(&rem, &val, &d, &nr)) code = inf;
    if (!s21_mul_simple(&res, 10u, &tmp)) code = inf;
    res = tmp;
    if (d) {
      s21_decimal dd = {{d, 0, 0, 0}};
      s21_add(res, dd, &res);
    }
    rem = nr;
    ++produced;
  }
  if (code == 0) {
    if (!s21_is_zero(rem) && produced == budget) {
      unsigned nd = 0;
      s21_decimal after = {0};
      if (!s21_get_digit(&rem, &val, &nd, &after)) code = inf;
      s21_bank_round_3(&res, nd, !s21_is_zero(after));
    }
    int final_scale = scale + produced;
    if (final_scale < 0) final_scale = 0;
    if (final_scale > 28) final_scale = 28;
    s21_equate_values(res, result, 2);
    s21_set_scale(result, final_scale);
    s21_set_sign(result, s21_is_zero(res) ? 0 : sign);
  }
  return code;
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  *result = (s21_decimal){0};
  if (s21_is_decimal_valid(value_1) + s21_is_decimal_valid(value_2)) return -1;
  int code = kS21DecimalOpResultOk;
  s21_normalize(&value_1, &value_2);
  int sign_1 = s21_get_sign(value_1), sign_2 = s21_get_sign(value_2),
      scale = s21_get_scale(value_1);
  if (s21_is_zero(value_1)) {
    s21_equate_values(value_2, result, 3);
  } else if (s21_is_zero(value_2)) {
    s21_equate_values(value_1, result, 3);
  } else if (sign_1 != sign_2) {
    if (sign_1)
      s21_set_sign(&value_1, 0);
    else
      s21_set_sign(&value_2, 0);
    if (s21_is_greater(value_1, value_2)) {
      s21_sub(value_1, value_2, result);
      s21_set_sign(result, sign_1);
    } else {
      s21_sub(value_2, value_1, result);
      s21_set_sign(result, sign_2);
    }
  } else {
    code = s21_add_complex(value_1, value_2, result, &scale);
    s21_set_sign(result, sign_1);
    s21_set_scale(result, scale);
  }
  if (code == 1 && sign_1) code = kS21DecimalOpResultNegInf;
  return code;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  *result = (s21_decimal){0};
  int code = kS21DecimalOpResultOk;
  s21_normalize(&value_1, &value_2);
  int sign_1 = s21_get_sign(value_1), sign_2 = s21_get_sign(value_2),
      scale = s21_get_scale(value_1);
  if (sign_1 != sign_2) {
    s21_set_sign(&value_2, !sign_2);
    code = s21_add_complex(value_1, value_2, result, &scale);
  } else {
    int cmp = s21_is_greater(value_1, value_2);
    if (!(cmp && !sign_1)) {
      s21_decimal temp = value_1;
      value_1 = value_2;
      value_2 = temp;
      sign_1 = !sign_1;
    }
    unsigned vume = 0;
    for (int i = 0; i < 3; i++) {
      unsigned val_1 = (unsigned)value_1.bits[i],
               val_2 = (unsigned)value_2.bits[i];
      unsigned diff = val_1 - val_2 - vume;
      if (diff > val_1) {
        vume = 1;
        diff += (1ULL << 32);
      } else
        vume = 0;
      result->bits[i] = diff;
    }
  }
  s21_set_sign(result, sign_1);
  s21_set_scale(result, scale);
  if (code == 1 && sign_1) code = kS21DecimalOpResultNegInf;
  return code;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int code = kS21DecimalOpResultOk;
  if (s21_is_zero(value_1) || s21_is_zero(value_2)) {
    *result = (s21_decimal){0};
  } else {
    int sign = s21_get_sign(value_1) ^ s21_get_sign(value_2);
    int scale = s21_get_scale(value_1) + s21_get_scale(value_2);
    int inf = sign ? kS21DecimalOpResultNegInf : kS21DecimalOpResultInf;
    unsigned a[3] = {(unsigned)value_1.bits[0], (unsigned)value_1.bits[1],
                     (unsigned)value_1.bits[2]};
    const unsigned b[3] = {(unsigned)value_2.bits[0], (unsigned)value_2.bits[1],
                           (unsigned)value_2.bits[2]};
    unsigned r[6] = {0};
    unsigned long long carry = 0ULL;
    for (int i = 0; i < 3 && carry == 0ULL; ++i) {
      for (int j = 0; j < 3; ++j) {
        unsigned long long cur = (unsigned long long)r[i + j] +
                                 (unsigned long long)a[i] * b[j] + carry;
        r[i + j] = (unsigned)cur;
        carry = cur >> 32;
      }
      for (int k = i + 3; carry && k < 6; ++k) {
        unsigned long long cur = (unsigned long long)r[k] + carry;
        r[k] = (unsigned)cur;
        carry = cur >> 32;
      }
      if (carry) code = inf;
    }
    while (((r[3] | r[4] | r[5]) != 0 || scale > 28)) {
      if (scale == 0) code = inf;
      unsigned long long rem = 0ULL;
      for (int i = 5; i >= 0; --i) {
        unsigned long long cur = (rem << 32) | r[i];
        r[i] = (unsigned)(cur / 10U);
        rem = (unsigned)(cur % 10U);
      }
      s21_bank_round_6(r, rem);
      --scale;
    }
    if (code == 0) {
      result->bits[0] = r[0];
      result->bits[1] = r[1];
      result->bits[2] = r[2];
      result->bits[3] = 0;
      s21_set_scale(result, (scale < 0 ? 0 : scale));
      s21_set_sign(result, (r[0] | r[1] | r[2]) ? sign : 0);
    }
  }
  return code;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int code = kS21DecimalOpResultOk;
  if (s21_is_zero(value_2)) {
    code = kS21DecimalOpResultDivZero;
  } else if (s21_is_zero(value_1)) {
    *result = (s21_decimal){0};
  } else if (s21_is_dev_by_num(value_2, 1)) {
    *result = value_1;
    s21_set_sign(result, s21_get_sign(value_1) ^ s21_get_sign(value_2));
  } else if (s21_is_dev_by_num(value_2, 10)) {
    s21_div_by_10(value_1, value_2, result);
  } else {
    int sign = s21_get_sign(value_1) ^ s21_get_sign(value_2),
        scale = s21_get_scale(value_1) - s21_get_scale(value_2),
        budget = (scale <= 0) ? (28 - scale) : 0;
    if (budget < 0) budget = 0;
    s21_decimal val1 = value_1, val2 = value_2;
    val1.bits[3] = val2.bits[3] = 0;
    s21_set_sign(&val1, 0);
    s21_set_sign(&val2, 0);
    s21_decimal res = {0}, rem = {0};
    s21_div_remain(val1, val2, &res, &rem);
    if (s21_is_zero(rem)) {
      code = s21_div_without_remain(res, result, scale, sign);
    } else {
      code = s21_div_with_remain(res, rem, val2, result, scale, sign, budget);
    }
  }
  return code;
}