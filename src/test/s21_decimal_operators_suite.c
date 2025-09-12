#include "../s21_decimal.h"
#include "s21_decimal_test_suits.h"

#define MAX 4294967295
#define SCALE_1 65536
#define SCALE_2 131072
#define SCALE_3 196608
#define SCALE_14 917504
#define SCALE_15 983040
// #define SCALE_26 1703936
#define SCALE_27 1769472
#define SCALE_28 1835008
#define NEGATIVE 2147483648
#define NEG_SCALE_1 2147549184
#define NEG_SCALE_3 2147680256
#define NEG_SCALE_14 2148401152
#define NEG_SCALE_15 2148466688
#define NEG_SCALE_27 2149253120
#define NEG_SCALE_28 2149318656

// Addition

START_TEST(add_too_big) {
  s21_decimal value1 = {{MAX, MAX, MAX, 0}};
  s21_decimal value2 = {{MAX, MAX, MAX, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 1);
}
END_TEST

START_TEST(add_too_small) {
  s21_decimal value1 = {{MAX, MAX, MAX, NEGATIVE}};
  s21_decimal value2 = {{MAX, MAX, MAX, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 2);
}
END_TEST

START_TEST(max_plus_one) {
  s21_decimal value_1 = {{MAX, 0, 0, 0}};
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal correct = {{0, 1, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(add_zero) {
  s21_decimal value0 = {{5, 0, 0, 0}};
  s21_decimal value1 = {{5, 0, 0, 0}};
  s21_decimal value2 = {0};
  s21_decimal result;
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
  ck_assert_int_eq(value0.bits[3], result.bits[3]);
  ck_assert_int_eq(value0.bits[2], result.bits[2]);
  ck_assert_int_eq(value0.bits[1], result.bits[1]);
  ck_assert_int_eq(value0.bits[0], result.bits[0]);
}
END_TEST

START_TEST(add_zero_scale_1) {
  s21_decimal value0 = {{5, 0, 0, 0}};
  s21_decimal value1 = {{5, 0, 0, 0}};
  s21_decimal value2 = {{0, 0, 0, SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
  ck_assert_int_eq(value0.bits[3], result.bits[3]);
  ck_assert_int_eq(value0.bits[0], result.bits[0]);
  ck_assert_int_eq(value0.bits[1], result.bits[1]);
  ck_assert_int_eq(value0.bits[2], result.bits[2]);
}
END_TEST

START_TEST(max_scale_28) {
  s21_decimal value1 = {0};
  s21_decimal value2 = {{0, 0, 0, 8355840}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), -1);
}
END_TEST

START_TEST(value_2_is_greater) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{255, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
}
END_TEST

START_TEST(value_1_is_negative) {
  s21_decimal value1 = {{2, 0, 0, NEGATIVE}};
  s21_decimal value2 = {{256, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
}
END_TEST

START_TEST(two_minus_six) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{6, 0, 0, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
}
END_TEST

START_TEST(two_minus_two) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{2, 0, 0, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
}
END_TEST

START_TEST(two_minus_two_float) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{2, 0, 0, NEG_SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
}
END_TEST

START_TEST(neg_two_minus_two_float_004) {
  s21_decimal value0 = {{4004, 0, 0, NEG_SCALE_3}};
  s21_decimal value1 = {{2, 0, 0, NEGATIVE}};
  s21_decimal value2 = {{2004, 0, 0, NEG_SCALE_3}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value1, value2, &result), 0);
  ck_assert_int_eq(value0.bits[3], result.bits[3]);
  ck_assert_int_eq(value0.bits[2], result.bits[2]);
  ck_assert_int_eq(value0.bits[1], result.bits[1]);
  ck_assert_int_eq(value0.bits[0], result.bits[0]);
}

START_TEST(neg_zero_two_plus_two) {
  s21_decimal value_1 = {{2, 0, 0, NEG_SCALE_1}};
  s21_decimal value_2 = {{2, 0, 0, 0}};
  s21_decimal correct = {{18, 0, 0, SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(ten_plus_five) {
  s21_decimal value_1 = {{10, 0, 0, 0}};
  s21_decimal value_2 = {{5, 0, 0, 0}};
  s21_decimal correct = {{15, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(max_28_plus_max_28) {
  s21_decimal value_1 = {{MAX, MAX, MAX, SCALE_28}};
  s21_decimal value_2 = {{MAX, MAX, MAX, SCALE_28}};
  s21_decimal correct = {{858993459, 858993459, 858993459, SCALE_27}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(add_8790_minus_123456) {
  s21_decimal value_1 = {{8790, 0, 0, 0}};
  s21_decimal value_2 = {{123456, 0, 0, NEGATIVE}};
  s21_decimal correct = {{114666, 0, 0, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_add(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

// Subtraction

START_TEST(sub_too_big) {
  s21_decimal value1 = {{MAX, MAX, MAX, 0}};
  s21_decimal value2 = {{MAX, MAX, MAX, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 1);
}
END_TEST

START_TEST(sub_too_small) {
  s21_decimal value1 = {{MAX, MAX, MAX, NEGATIVE}};
  s21_decimal value2 = {{MAX, MAX, MAX, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 2);
}
END_TEST

START_TEST(sub_zero) {
  s21_decimal value0 = {{5, 0, 0, 0}};
  s21_decimal value1 = {{5, 0, 0, 0}};
  s21_decimal value2 = {0};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
  ck_assert_int_eq(value0.bits[3], result.bits[3]);
  ck_assert_int_eq(value0.bits[2], result.bits[2]);
  ck_assert_int_eq(value0.bits[1], result.bits[1]);
  ck_assert_int_eq(value0.bits[0], result.bits[0]);
}
END_TEST

START_TEST(max_munis_one) {
  s21_decimal value0 = {{MAX - 1, MAX, MAX, 0}};
  s21_decimal value1 = {{MAX, MAX, MAX, 0}};
  s21_decimal value2 = {{1, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
  ck_assert_int_eq(value0.bits[3], result.bits[3]);
  ck_assert_int_eq(value0.bits[2], result.bits[2]);
  ck_assert_int_eq(value0.bits[1], result.bits[1]);
  ck_assert_int_eq(value0.bits[0], result.bits[0]);
}
END_TEST

START_TEST(sub_value_2_is_greater) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{255, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
}
END_TEST

START_TEST(sub_value_1_is_negative) {
  s21_decimal value1 = {{2, 0, 0, NEGATIVE}};
  s21_decimal value2 = {{256, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
}
END_TEST

START_TEST(sub_two_max_negative) {
  s21_decimal value1 = {{MAX, MAX, MAX, NEGATIVE}};
  s21_decimal value2 = {{MAX, MAX, MAX, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
}
END_TEST

START_TEST(sub_two_minus_six) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{6, 0, 0, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
}
END_TEST

START_TEST(sub_two_minus_two) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{2, 0, 0, NEGATIVE}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
}
END_TEST

START_TEST(sub_two_minus_two_float) {
  s21_decimal value1 = {{2, 0, 0, 0}};
  s21_decimal value2 = {{2, 0, 0, NEG_SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value1, value2, &result), 0);
}
END_TEST

START_TEST(sub_neg_two_minus_two_float_004) {
  s21_decimal value_1 = {{2, 0, 0, NEGATIVE}};
  s21_decimal value_2 = {{2004, 0, 0, SCALE_3}};
  s21_decimal correct = {{4004, 0, 0, NEG_SCALE_3}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}

START_TEST(sub_neg_zero_two_plus_two) {
  s21_decimal value_1 = {{2, 0, 0, NEG_SCALE_1}};
  s21_decimal value_2 = {{2, 0, 0, 0}};
  s21_decimal correct = {{22, 0, 0, NEG_SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(small_two_minus_small_three) {
  s21_decimal value_1 = {{2, 0, 0, SCALE_14}};
  s21_decimal value_2 = {{3, 0, 0, SCALE_14}};
  s21_decimal correct = {{1, 0, 0, NEG_SCALE_14}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(neg_15_five_minus_neg_14_five) {
  s21_decimal value_1 = {{5, 0, 0, NEG_SCALE_15}};
  s21_decimal value_2 = {{5, 0, 0, NEG_SCALE_14}};
  s21_decimal correct = {{45, 0, 0, SCALE_15}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(neg_28_max_minus_small_four) {
  s21_decimal value_1 = {{MAX, MAX, MAX, NEG_SCALE_28}};
  s21_decimal value_2 = {{4, 0, 0, SCALE_14}};
  s21_decimal correct = {{3546552730, 2576989690, 429496729, NEG_SCALE_27}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

// Multiplying

START_TEST(mul_too_big) {
  s21_decimal value1 = {{MAX, MAX, MAX, 0}};
  s21_decimal value2 = {{MAX, MAX, MAX, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_mul(value1, value2, &result), 1);
}
END_TEST

START_TEST(one_times_one) {
  s21_decimal value_1 = {{1, 0, 0, 0}};
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal correct = {{1, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(five_times_one) {
  s21_decimal value_1 = {{5, 0, 0, 0}};
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal correct = {{5, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(five_times_one_dot_five) {
  s21_decimal value_1 = {{5, 0, 0, 0}};
  s21_decimal value_2 = {{15, 0, 0, SCALE_1}};
  s21_decimal correct = {{75, 0, 0, SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(seven_dot_five_times_one_dot_twensty_three) {
  s21_decimal value_1 = {{75, 0, 0, SCALE_1}};
  s21_decimal value_2 = {{123, 0, 0, SCALE_2}};
  s21_decimal correct = {{9225, 0, 0, SCALE_3}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(max_times_max_in_first_bites) {
  s21_decimal value_1 = {{MAX, 0, 0, 0}};
  s21_decimal value_2 = {{MAX, 0, 0, 0}};
  s21_decimal correct = {{1, 4294967294, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

// Division

START_TEST(divided_by_zero) {
  s21_decimal value1 = {{1, 0, 0, 0}};
  s21_decimal value2 = {0};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value1, value2, &result), 3);
}
END_TEST

START_TEST(six_divided_by_two) {
  s21_decimal value_1 = {{6, 0, 0, 0}};
  s21_decimal value_2 = {{2, 0, 0, 0}};
  s21_decimal correct = {{3, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(six_divided_by_four) {
  s21_decimal value_1 = {{6, 0, 0, 0}};
  s21_decimal value_2 = {{4, 0, 0, 0}};
  s21_decimal correct = {{15, 0, 0, SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(seven_dot_five_divided_by_one_dot_five) {
  s21_decimal value_1 = {{75, 0, 0, SCALE_1}};
  s21_decimal value_2 = {{15, 0, 0, SCALE_1}};
  s21_decimal correct = {{5, 0, 0, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(max_divided_by_two) {
  s21_decimal value_1 = {{MAX, 0, 0, 0}};
  s21_decimal value_2 = {{2, 0, 0, 0}};
  s21_decimal correct = {{4294967291, 4, 0, SCALE_1}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(total_max_divided_by_one) {
  s21_decimal value_1 = {{MAX, MAX, MAX, 0}};
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal correct = {{MAX, MAX, MAX, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(zero_divided_by_max) {
  s21_decimal value_1 = {0};
  s21_decimal value_2 = {{MAX, 0, 0, 0}};
  s21_decimal correct = {0};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(three_dot_five_divided_by_eight_hundredths) {
  s21_decimal value_1 = {{35, 0, 0, SCALE_1}};
  s21_decimal value_2 = {{8, 0, 0, SCALE_2}};
  s21_decimal correct = {{4375, 0, 0, SCALE_2}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(one_divided_by_three) {
  s21_decimal value_1 = {{1, 0, 0, 0}};
  s21_decimal value_2 = {{3, 0, 0, 0}};
  s21_decimal correct = {{89478485, 347537611, 180700362, SCALE_28}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(neg_28_max_divided_by_small_four) {
  s21_decimal value_1 = {{MAX, MAX, MAX, NEG_SCALE_28}};
  s21_decimal value_2 = {{4, 0, 0, SCALE_14}};
  s21_decimal correct = {{0, 0, 1073741824, NEG_SCALE_14}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

START_TEST(ten_25_divided_by_ten) {
  s21_decimal value_1 = {{1241513984, 370409800, 542101, 0}};
  s21_decimal value_2 = {{10, 0, 0, 0}};
  s21_decimal correct = {{2701131776, 466537709, 54210, 0}};
  s21_decimal result = {0};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(correct.bits[3], result.bits[3]);
  ck_assert_int_eq(correct.bits[2], result.bits[2]);
  ck_assert_int_eq(correct.bits[1], result.bits[1]);
  ck_assert_int_eq(correct.bits[0], result.bits[0]);
}
END_TEST

Suite* create_decimal_operators_suite() {
  Suite* s = suite_create("s21_decimal_operators");

  TCase* tc_add = tcase_create("addition");

  tcase_add_test(tc_add, add_too_big);
  tcase_add_test(tc_add, add_too_small);
  tcase_add_test(tc_add, max_plus_one);
  tcase_add_test(tc_add, add_zero);
  tcase_add_test(tc_add, add_zero_scale_1);
  tcase_add_test(tc_add, max_scale_28);
  tcase_add_test(tc_add, value_2_is_greater);
  tcase_add_test(tc_add, value_1_is_negative);
  tcase_add_test(tc_add, two_minus_six);
  tcase_add_test(tc_add, two_minus_two);
  tcase_add_test(tc_add, two_minus_two_float);
  tcase_add_test(tc_add, neg_two_minus_two_float_004);
  tcase_add_test(tc_add, neg_zero_two_plus_two);
  tcase_add_test(tc_add, ten_plus_five);
  tcase_add_test(tc_add, max_28_plus_max_28);
  tcase_add_test(tc_add, add_8790_minus_123456);

  TCase* tc_sub = tcase_create("subtraction");

  tcase_add_test(tc_sub, sub_too_big);
  tcase_add_test(tc_sub, sub_too_small);
  tcase_add_test(tc_sub, sub_zero);
  tcase_add_test(tc_sub, max_munis_one);
  tcase_add_test(tc_sub, sub_value_2_is_greater);
  tcase_add_test(tc_sub, sub_value_1_is_negative);
  tcase_add_test(tc_sub, sub_two_max_negative);
  tcase_add_test(tc_sub, sub_two_minus_six);
  tcase_add_test(tc_sub, sub_two_minus_two);
  tcase_add_test(tc_sub, sub_two_minus_two_float);
  tcase_add_test(tc_sub, sub_neg_two_minus_two_float_004);
  tcase_add_test(tc_sub, sub_neg_zero_two_plus_two);
  tcase_add_test(tc_sub, small_two_minus_small_three);
  tcase_add_test(tc_sub, neg_15_five_minus_neg_14_five);
  tcase_add_test(tc_sub, neg_28_max_minus_small_four);

  TCase* tc_mul = tcase_create("multiplying");

  tcase_add_test(tc_mul, mul_too_big);
  tcase_add_test(tc_mul, one_times_one);
  tcase_add_test(tc_mul, five_times_one);
  tcase_add_test(tc_mul, five_times_one_dot_five);
  tcase_add_test(tc_mul, seven_dot_five_times_one_dot_twensty_three);
  tcase_add_test(tc_mul, max_times_max_in_first_bites);

  TCase* tc_div = tcase_create("division");

  tcase_add_test(tc_div, divided_by_zero);
  tcase_add_test(tc_div, six_divided_by_two);
  tcase_add_test(tc_div, six_divided_by_four);
  tcase_add_test(tc_div, seven_dot_five_divided_by_one_dot_five);
  tcase_add_test(tc_div, max_divided_by_two);
  tcase_add_test(tc_div, total_max_divided_by_one);
  tcase_add_test(tc_div, zero_divided_by_max);
  tcase_add_test(tc_div, three_dot_five_divided_by_eight_hundredths);
  tcase_add_test(tc_div, one_divided_by_three);
  tcase_add_test(tc_div, neg_28_max_divided_by_small_four);
  tcase_add_test(tc_div, ten_25_divided_by_ten);

  suite_add_tcase(s, tc_add);
  suite_add_tcase(s, tc_sub);
  suite_add_tcase(s, tc_mul);
  suite_add_tcase(s, tc_div);

  return s;
}