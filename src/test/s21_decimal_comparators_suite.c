#include "s21_decimal_comparators_suite.h"

// Базовые случаи

S21_TEST_CASE(positive_simple, DEC(5, 0, 0, 0), DEC(10, 0, 0, 0), 1, 0, 0, 1, 0,
              1);
S21_TEST_CASE(negativ_simple, DEC(5, 0, 0, 0x80000000),
              DEC(10, 0, 0, 0x80000000), 0, 1, 0, 0, 1, 1);
S21_TEST_CASE(equil_simple, DEC(5, 0, 0, 0), DEC(5, 0, 0, 0), 0, 0, 1, 1, 1, 0);
S21_TEST_CASE(diff_sign, DEC(5, 0, 0, 0), DEC(5, 0, 0, 0x80000000), 0, 1, 0, 0,
              1, 1);
S21_TEST_CASE(scale, DEC(100, 0, 0, 0x00010000), DEC(20, 0, 0, 0), 1, 0, 0, 1,
              0, 1);  // 10.0 (scale=1)
                      // 20 (scale=0)

S21_TEST_CASE(diff_sign_zero, DEC(0, 0, 0, 0), DEC(0, 0, 0, 0x80000000), 0, 0,
              1, 1, 1, 0);  // +0
                            // -0
S21_TEST_CASE(scale_diff1, DEC(100, 0, 0, 0x00010000),
              DEC(1000, 0, 0, 0x00020000), 0, 0, 1, 1, 1, 0);  // 10.0 vs 10.00
S21_TEST_CASE(scale_diff2, DEC(12345, 0, 0, 0x00030000),
              DEC(1234, 0, 0, 0x00020000), 0, 1, 0, 0, 1,
              1);  // 12.345 vs 12.34

S21_TEST_CASE(zero_pos_neg, DEC(0, 0, 0, 0), DEC(1, 0, 0, 0x80000000), 0, 1, 0,
              0, 1, 1);

// 5.0 < 5.1 (scale=1)
S21_TEST_CASE(scale_diff_value, DEC(50, 0, 0, 0x00010000),  // 5.0
              DEC(51, 0, 0, 0x00010000),                    // 5.1
              1, 0, 0, 1, 0, 1);

//-5.0 < 5.1
S21_TEST_CASE(scale_diff_sign, DEC(50, 0, 0, 0x80010000),  // -5.0
              DEC(51, 0, 0, 0x00010000),                   // 5.1
              1, 0, 0, 1, 0, 1);

//-5.0, 5.1
S21_TEST_CASE(scale_diff_sign2, DEC(50, 0, 0, 0x00010000),  // -5.0
              DEC(51, 0, 0, 0x80010000),                    // 5.1
              0, 1, 0, 0, 1, 1);

//-5.0, -5.1
S21_TEST_CASE(scale_negativ_sign, DEC(50, 0, 0, 0x80010000),  // -5.0
              DEC(51, 0, 0, 0x80010000),                      // 5.1
              0, 1, 0, 0, 1, 1);

// Тесты с масштабом

// 0.123 < 0.1234 (scale=3 и scale=4)
S21_TEST_CASE(scale_precision_diff, DEC(123, 0, 0, 0x00030000),  // 0.123
              DEC(1234, 0, 0, 0x00040000),                       // 0.1234
              1, 0, 0, 1, 0, 1);

// -0.123, 0.1234 (scale=3 и scale=4)
S21_TEST_CASE(scale_diff_precision_and_sign,
              DEC(123, 0, 0, 0x80030000),   // -0.123
              DEC(1234, 0, 0, 0x00040000),  // 0.1234
              1, 0, 0, 1, 0, 1);

// 0.123, -0.1234 (scale=3 и scale=4)
S21_TEST_CASE(scale_diff_precision_and_sign2,
              DEC(123, 0, 0, 0x00030000),   // 0.123
              DEC(1234, 0, 0, 0x80040000),  // -0.1234
              0, 1, 0, 0, 1, 1);

// -0.123, -0.1234 (scale=3 и scale=4)
S21_TEST_CASE(scale_diff_precision_and_negativ_sign2,
              DEC(123, 0, 0, 0x80030000),   // -0.123
              DEC(1234, 0, 0, 0x80040000),  // -0.1234
              0, 1, 0, 0, 1, 1);

// 0.0000001 (1e-7) < 1
S21_TEST_CASE(scale_large_diff, DEC(1, 0, 0, 0x00070000),  // 0.0000001
              DEC(1, 0, 0, 0),                             // 1
              1, 0, 0, 1, 0, 1);

// 1.0000000 (1e7), 1
S21_TEST_CASE(scale_large_diff2, DEC(10000000, 0, 0, 0x00070000),  // 1.0000000
              DEC(1, 0, 0, 0),                                     // 1
              0, 0, 1, 1, 1, 0);

// 1e-28 (минимальный масштаб) < 1e-27
S21_TEST_CASE(scale_min_scale, DEC(1, 0, 0, 0x001C0000),  // 1e-28 (scale=28)
              DEC(1, 0, 0, 0x001B0000),                   // 1e-27 (scale=27)
              1, 0, 0, 1, 0, 1);

// 1e-28 (минимальный масштаб) < 1e-27
S21_TEST_CASE(negativ_scale_min_scale,
              DEC(1, 0, 0, 0x801C0000),  // -1e-28 (scale=28)
              DEC(1, 0, 0, 0x801B0000),  // -1e-27 (scale=27)
              0, 1, 0, 0, 1, 1);

// 0.0000000000000000000000000001 (1e-28) > 0
S21_TEST_CASE(scale_tiny_gt_zero, DEC(1, 0, 0, 0x001C0000),  // 1e-28
              DEC(0, 0, 0, 0),                               // 0
              0, 1, 0, 0, 1, 1);

// -0.0000000000000000000000000001 < 0
S21_TEST_CASE(scale_tiny_lt_zero, DEC(1, 0, 0, 0x801C0000),  // -1e-28
              DEC(0, 0, 0, 0),                               // 0
              1, 0, 0, 1, 0, 1);

// -0.001 > -1.0
S21_TEST_CASE(scale_diff_sign_neg, DEC(1, 0, 0, 0x80030000),  // -0.001
              DEC(10, 0, 0, 0x80010000),                      // -1.0
              0, 1, 0, 0, 1, 1);

//  Большие числа с разными компонентами
S21_TEST_CASE(big_diff1, DEC(0, 1, 0, 0), DEC(0, 0, 1, 0), 1, 0, 0, 1, 0,
              1);  // 2^32 vs 2^64
S21_TEST_CASE(negativ_big_diff1, DEC(0, 1, 0, 0x80000000),
              DEC(0, 0, 1, 0x80000000), 0, 1, 0, 0, 1, 1);  // -2^32 vs -2^64
S21_TEST_CASE(big_diff2, DEC(0, 0, 1, 0), DEC(0, 0, 1, 0x00010000), 0, 1, 0, 0,
              1, 1);  // 2^64 vs 2^64/10
S21_TEST_CASE(min_scale, DEC(1234567, 0, 0, 0), DEC(1234567, 0, 0, 0x00010000),
              0, 1, 0, 0, 1, 1);  // 1234567 vs 123456.7

// Случаи с переполнением мантиссы
S21_TEST_CASE(overflow1, DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFE, 0), 0, 1, 0, 0, 1, 1);
S21_TEST_CASE(overflow2, DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFE, 0x80000000), 1, 0, 0, 1,
              0, 1);

// 79228162514264337593543950335 (макс. значение) vs
// 7922816251426433759354395033.5 (макс. / 10)
S21_TEST_CASE(scale_overflow,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX_DECIMAL
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00010000),  // MAX_DECIMAL / 10
              0, 1, 0, 0, 1, 1);

// -79228162514264337593543950335 (макс. значение) vs
// 7922816251426433759354395033.5 (макс. / 10)
S21_TEST_CASE(diff_sign_scale_overflow,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x80000000),  // -MAX_DECIMAL
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00010000),  // MAX_DECIMAL / 10
              1, 0, 0, 1, 0, 1);

// -79228162514264337593543950335 (макс. значение) vs
// -7922816251426433759354395033.5 (макс. / 10)
S21_TEST_CASE(negativ_sign_scale_overflow,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x80000000),  // -MAX_DECIMAL
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x80010000),  // -MAX_DECIMAL / 10
              1, 0, 0, 1, 0, 1);

S21_TEST_CASE(max_diff_sign, DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000), 0, 1, 0, 0,
              1, 1);

// Разница scale = 1
S21_TEST_CASE(scale_diff_1, DEC(10, 0, 0, 0x00010000),  // 1.0 (scale=1)
              DEC(100, 0, 0, 0x00020000),               // 1.00 (scale=2)
              0, 0, 1, 1, 1, 0);  // Должны быть равны

// Разница scale = 2
S21_TEST_CASE(scale_diff_2, DEC(10, 0, 0, 0x00010000),  // 1.0 (scale=1)
              DEC(1000, 0, 0, 0x00030000),              // 1.000 (scale=3)
              0, 0, 1, 1, 1, 0);

// Разница scale = 3
S21_TEST_CASE(scale_diff_3, DEC(1234, 0, 0, 0x00010000),  // 123.4 (scale=1)
              DEC(123400, 0, 0, 0x00040000),              // 12.3400 (scale=4)
              0, 1, 0, 0, 1, 1);

// Разница scale = 4
S21_TEST_CASE(scale_diff_4, DEC(500, 0, 0, 0x00010000),  // 50.0 (scale=1)
              DEC(500000, 0, 0, 0x00050000),             // 5.00000 (scale=5)
              0, 1, 0, 0, 1, 1);

// Разница scale = 5
S21_TEST_CASE(scale_diff_5, DEC(1, 0, 0, 0x00010000),  // 0.1 (scale=1)
              DEC(10000, 0, 0, 0x00060000),            // 0.010000 (scale=6)
              0, 1, 0, 0, 1, 1);

// Разница scale = 6
S21_TEST_CASE(scale_diff_6, DEC(999999, 0, 0, 0x00010000),  // 99999.9 (scale=1)
              DEC(999999, 0, 0, 0x00070000),  // 9.999990 (scale=7)
              0, 1, 0, 0, 1, 1);

// Разница scale = 7
S21_TEST_CASE(scale_diff_7, DEC(1234567, 0, 0, 0),  // 1234567 (scale=0)
              DEC(1234567, 0, 0, 0x00070000),       // 0.1234567 (scale=7)
              0, 1, 0, 0, 1, 1);

// Разница scale = 8
S21_TEST_CASE(scale_diff_8, DEC(1, 0, 0, 0),  // 1 (scale=0)
              DEC(1, 0, 0, 0x00080000),       // 0.00000001 (scale=8)
              0, 1, 0, 0, 1, 1);

// Разница scale = 9
S21_TEST_CASE(scale_diff_9,
              DEC(100000000, 0, 0, 0x00010000),  // 10000000.0 (scale=1)
              DEC(100000000, 0, 0, 0x000A0000),  // 0.100000000 (scale=10)
              0, 1, 0, 0, 1, 1);

// Разница scale = 10
S21_TEST_CASE(scale_diff_10, DEC(1, 0, 0, 0x00050000),  // 0.00001 (scale=5)
              DEC(1, 0, 0, 0x000F0000),  // 0.00000000001 (scale=15)
              0, 1, 0, 0, 1, 1);

// Разница scale = 11
S21_TEST_CASE(scale_diff_11, DEC(100, 0, 0, 0x00010000),  // 10.0 (scale=1)
              DEC(100, 0, 0, 0x000C0000),  // 0.00000000100 (scale=12)
              0, 1, 0, 0, 1, 1);

// Разница scale = 12
S21_TEST_CASE(scale_diff_12,
              DEC(123456789, 0, 0, 0x00010000),  // 12345678.9 (scale=1)
              DEC(123456789, 0, 0, 0x000D0000),  // 0.000123456789 (scale=13)
              0, 1, 0, 0, 1, 1);

// Разница scale = 13
S21_TEST_CASE(scale_diff_13, DEC(1, 0, 0, 0),  // 1 (scale=0)
              DEC(1, 0, 0, 0x000D0000),        // 0.0000000000001 (scale=13)
              0, 1, 0, 0, 1, 1);

// Разница scale = 14
S21_TEST_CASE(scale_diff_14,
              DEC(100000000, 0, 0, 0x00010000),  // 10000000.0 (scale=1)
              DEC(100000000, 0, 0,
                  0x000F0000),  // 0.0000000100000000 (scale=15)
              0, 1, 0, 0, 1, 1);

// Разница scale = 15
S21_TEST_CASE(scale_diff_15, DEC(1, 0, 0, 0x00010000),  // 0.1 (scale=1)
              DEC(1, 0, 0, 0x00100000),  // 0.0000000000000001 (scale=16)
              0, 1, 0, 0, 1, 1);

// Разница scale = 16
S21_TEST_CASE(scale_diff_16,
              DEC(999999999, 0, 0, 0x00010000),  // 99999999.9 (scale=1)
              DEC(999999999, 0, 0,
                  0x00110000),  // 0.000000000999999999 (scale=17)
              0, 1, 0, 0, 1, 1);

// Разница scale = 17
S21_TEST_CASE(scale_diff_17,
              DEC(123456789, 0, 0, 0x00010000),  // 12345678.9 (scale=1)
              DEC(123456789, 0, 0,
                  0x00120000),  // 0.00000000000123456789 (scale=18)
              0, 1, 0, 0, 1, 1);

// Разница scale = 18
S21_TEST_CASE(scale_diff_18, DEC(1, 0, 0, 0),  // 1 (scale=0)
              DEC(1, 0, 0, 0x00120000),  // 0.000000000000000001 (scale=18)
              0, 1, 0, 0, 1, 1);

// Разница scale = 19
S21_TEST_CASE(scale_diff_19,
              DEC(100000000, 0, 0, 0x00010000),  // 10000000.0 (scale=1)
              DEC(100000000, 0, 0,
                  0x00140000),  // 0.00000000000000100000000 (scale=20)
              0, 1, 0, 0, 1, 1);

// Разница scale = 20
S21_TEST_CASE(scale_diff_20, DEC(1, 0, 0, 0x00050000),  // 0.00001 (scale=5)
              DEC(1, 0, 0, 0x00190000),  // 0.00000000000000000001 (scale=25)
              0, 1, 0, 0, 1, 1);

// Разница scale = 21
S21_TEST_CASE(scale_diff_21,
              DEC(999999999, 0, 0, 0x00010000),  // 99999999.9 (scale=1)
              DEC(999999999, 0, 0,
                  0x00160000),  // 0.000000000000000000999999999 (scale=22)
              0, 1, 0, 0, 1, 1);

// Разница scale = 22
S21_TEST_CASE(scale_diff_22,
              DEC(123456789, 0, 0, 0x00010000),  // 12345678.9 (scale=1)
              DEC(123456789, 0, 0,
                  0x00170000),  // 0.000000000000000000123456789 (scale=23)
              0, 1, 0, 0, 1, 1);

// Разница scale = 23
S21_TEST_CASE(scale_diff_23, DEC(1, 0, 0, 0),  // 1 (scale=0)
              DEC(1, 0, 0, 0x00170000),  // 0.000000000000000000001 (scale=23)
              0, 1, 0, 0, 1, 1);

// Разница scale = 24
S21_TEST_CASE(scale_diff_24,
              DEC(100000000, 0, 0, 0x00010000),  // 10000000.0 (scale=1)
              DEC(100000000, 0, 0,
                  0x00190000),  // 0.00000000000000000000100000000 (scale=25)
              0, 1, 0, 0, 1, 1);

// Разница scale = 25
S21_TEST_CASE(scale_diff_25, DEC(1, 0, 0, 0x00010000),  // 0.1 (scale=1)
              DEC(1, 0, 0, 0x001A0000),  // 0.0000000000000000000001 (scale=26)
              0, 1, 0, 0, 1, 1);

// Разница scale = 26
S21_TEST_CASE(scale_diff_26,
              DEC(999999999, 0, 0, 0x00010000),  // 99999999.9 (scale=1)
              DEC(999999999, 0, 0,
                  0x001B0000),  // 0.000000000000000000000999999999 (scale=27)
              0, 1, 0, 0, 1, 1);

// Разница scale = 27
S21_TEST_CASE(scale_diff_27,
              DEC(123456789, 0, 0, 0x00010000),  // 12345678.9 (scale=1)
              DEC(123456789, 0, 0,
                  0x001C0000),  // 0.000000000000000000000123456789 (scale=28)
              0, 1, 0, 0, 1, 1);

// Разница scale = 28 (максимальная)
S21_TEST_CASE(scale_diff_28, DEC(1, 0, 0, 0),  // 1 (scale=0)
              DEC(1, 0, 0,
                  0x001C0000),  // 0.00000000000000000000000001 (scale=28)
              0, 1, 0, 0, 1, 1);

// Разница scale = 1
S21_TEST_CASE(max_scale_diff_1,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00010000),  // MAX/10 (scale=1)
              0, 1, 0, 0, 1, 1);

// Разница scale = 2
S21_TEST_CASE(max_scale_diff_2,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00020000),  // MAX/100 (scale=2)
              0, 1, 0, 0, 1, 1);

// Разница scale = 3
S21_TEST_CASE(max_scale_diff_3,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00030000),  // MAX/1000 (scale=3)
              0, 1, 0, 0, 1, 1);

// Разница scale = 4
S21_TEST_CASE(max_scale_diff_4,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00040000),  // MAX/10000 (scale=4)
              0, 1, 0, 0, 1, 1);

// Разница scale = 5
S21_TEST_CASE(max_scale_diff_5,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00050000),  // MAX/100000 (scale=5)
              0, 1, 0, 0, 1, 1);

// Разница scale = 6
S21_TEST_CASE(max_scale_diff_6,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00060000),  // MAX/1000000 (scale=6)
              0, 1, 0, 0, 1, 1);

// Разница scale = 7
S21_TEST_CASE(max_scale_diff_7,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00070000),  // MAX/10000000 (scale=7)
              0, 1, 0, 0, 1, 1);

// Разница scale = 8
S21_TEST_CASE(max_scale_diff_8,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00080000),  // MAX/100000000 (scale=8)
              0, 1, 0, 0, 1, 1);

// Разница scale = 9
S21_TEST_CASE(max_scale_diff_9,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00090000),  // MAX/1000000000 (scale=9)
              0, 1, 0, 0, 1, 1);

// Разница scale = 10
S21_TEST_CASE(max_scale_diff_10,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x000A0000),  // MAX/10^10 (scale=10)
              0, 1, 0, 0, 1, 1);

// Разница scale = 11
S21_TEST_CASE(max_scale_diff_11,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x000B0000),  // MAX/10^11 (scale=11)
              0, 1, 0, 0, 1, 1);

// Разница scale = 12
S21_TEST_CASE(max_scale_diff_12,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x000C0000),  // MAX/10^12 (scale=12)
              0, 1, 0, 0, 1, 1);

// Разница scale = 13
S21_TEST_CASE(max_scale_diff_13,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x000D0000),  // MAX/10^13 (scale=13)
              0, 1, 0, 0, 1, 1);

// Разница scale = 14
S21_TEST_CASE(max_scale_diff_14,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x000E0000),  // MAX/10^14 (scale=14)
              0, 1, 0, 0, 1, 1);

// Разница scale = 15
S21_TEST_CASE(max_scale_diff_15,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x000F0000),  // MAX/10^15 (scale=15)
              0, 1, 0, 0, 1, 1);

// Разница scale = 16
S21_TEST_CASE(max_scale_diff_16,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00100000),  // MAX/10^16 (scale=16)
              0, 1, 0, 0, 1, 1);

// Разница scale = 17
S21_TEST_CASE(max_scale_diff_17,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00110000),  // MAX/10^17 (scale=17)
              0, 1, 0, 0, 1, 1);

// Разница scale = 18
S21_TEST_CASE(max_scale_diff_18,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00120000),  // MAX/10^18 (scale=18)
              0, 1, 0, 0, 1, 1);

// Разница scale = 19
S21_TEST_CASE(max_scale_diff_19,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00130000),  // MAX/10^19 (scale=19)
              0, 1, 0, 0, 1, 1);

// Разница scale = 20
S21_TEST_CASE(max_scale_diff_20,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00140000),  // MAX/10^20 (scale=20)
              0, 1, 0, 0, 1, 1);

// Разница scale = 21
S21_TEST_CASE(max_scale_diff_21,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00150000),  // MAX/10^21 (scale=21)
              0, 1, 0, 0, 1, 1);

// Разница scale = 22
S21_TEST_CASE(max_scale_diff_22,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00160000),  // MAX/10^22 (scale=22)
              0, 1, 0, 0, 1, 1);

// Разница scale = 23
S21_TEST_CASE(max_scale_diff_23,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00170000),  // MAX/10^23 (scale=23)
              0, 1, 0, 0, 1, 1);

// Разница scale = 24
S21_TEST_CASE(max_scale_diff_24,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00180000),  // MAX/10^24 (scale=24)
              0, 1, 0, 0, 1, 1);

// Разница scale = 25
S21_TEST_CASE(max_scale_diff_25,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x00190000),  // MAX/10^25 (scale=25)
              0, 1, 0, 0, 1, 1);

// Разница scale = 26
S21_TEST_CASE(max_scale_diff_26,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x001A0000),  // MAX/10^26 (scale=26)
              0, 1, 0, 0, 1, 1);

// Разница scale = 27
S21_TEST_CASE(max_scale_diff_27,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x001B0000),  // MAX/10^27 (scale=27)
              0, 1, 0, 0, 1, 1);

// Разница scale = 28 (максимальная)
S21_TEST_CASE(max_scale_diff_28,
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),  // MAX (scale=0)
              DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                  0x001C0000),  // MAX/10^28 (scale=28)
              0, 1, 0, 0, 1, 1);

Suite *create_decimal_comparators_suite() {
  Suite *s = suite_create("s21_decimal_comparators");

  // Базовые тесты
  TCase *tc_basic = tcase_create("Basic cases");
  tcase_add_test(tc_basic, comparison_tests_positive_simple);
  tcase_add_test(tc_basic, comparison_tests_negativ_simple);
  tcase_add_test(tc_basic, comparison_tests_equil_simple);
  tcase_add_test(tc_basic, comparison_tests_diff_sign);
  tcase_add_test(tc_basic, comparison_tests_scale);
  tcase_add_test(tc_basic, comparison_tests_diff_sign_zero);
  tcase_add_test(tc_basic, comparison_tests_scale_diff1);
  tcase_add_test(tc_basic, comparison_tests_scale_diff2);
  tcase_add_test(tc_basic, comparison_tests_zero_pos_neg);
  tcase_add_test(tc_basic, comparison_tests_scale_diff_value);
  tcase_add_test(tc_basic, comparison_tests_scale_diff_sign);
  tcase_add_test(tc_basic, comparison_tests_scale_negativ_sign);
  tcase_add_test(tc_basic, comparison_tests_scale_diff_sign2);
  suite_add_tcase(s, tc_basic);

  // Тесты с масштабированием
  TCase *tc_scale = tcase_create("Scale cases");
  tcase_add_test(tc_scale, comparison_tests_scale_precision_diff);
  tcase_add_test(tc_scale, comparison_tests_scale_large_diff);
  tcase_add_test(tc_scale, comparison_tests_scale_large_diff2);
  tcase_add_test(tc_scale, comparison_tests_scale_min_scale);
  tcase_add_test(tc_scale, comparison_tests_scale_tiny_gt_zero);
  tcase_add_test(tc_scale, comparison_tests_scale_tiny_lt_zero);
  tcase_add_test(tc_scale, comparison_tests_scale_diff_sign_neg);
  tcase_add_test(tc_scale, comparison_tests_negativ_scale_min_scale);
  tcase_add_test(tc_scale,
                 comparison_tests_scale_diff_precision_and_negativ_sign2);
  tcase_add_test(tc_scale, comparison_tests_scale_diff_precision_and_sign2);
  tcase_add_test(tc_scale, comparison_tests_scale_diff_precision_and_sign);
  suite_add_tcase(s, tc_scale);

  // Большие числа с разными компонентами
  TCase *tc_big_numbers = tcase_create("Big numbers");
  tcase_add_test(tc_big_numbers, comparison_tests_big_diff1);
  tcase_add_test(tc_big_numbers, comparison_tests_big_diff2);

  tcase_add_test(tc_big_numbers, comparison_tests_negativ_big_diff1);
  tcase_add_test(tc_big_numbers, comparison_tests_min_scale);
  suite_add_tcase(s, tc_big_numbers);

  // Тесты с переполнением мантиссы
  TCase *tc_overflow = tcase_create("Overflow cases");
  tcase_add_test(tc_overflow, comparison_tests_overflow1);
  tcase_add_test(tc_overflow, comparison_tests_overflow2);
  tcase_add_test(tc_overflow, comparison_tests_scale_overflow);
  tcase_add_test(tc_overflow, comparison_tests_diff_sign_scale_overflow);
  tcase_add_test(tc_overflow, comparison_tests_negativ_sign_scale_overflow);
  tcase_add_test(tc_overflow, comparison_tests_max_diff_sign);
  suite_add_tcase(s, tc_overflow);

  // Тесты с разницей scale (1-28) для обычных значений
  TCase *tc_scale_diff = tcase_create("Scale difference 1-28");
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_1);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_2);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_3);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_4);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_5);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_6);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_7);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_8);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_9);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_10);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_11);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_12);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_13);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_14);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_15);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_16);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_17);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_18);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_19);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_20);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_21);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_22);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_23);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_24);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_25);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_26);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_27);
  tcase_add_test(tc_scale_diff, comparison_tests_scale_diff_28);
  suite_add_tcase(s, tc_scale_diff);

  // Тесты с разницей scale (1-28) для максимальных значений
  TCase *tc_max_scale_diff = tcase_create("Max value scale difference 1-28");
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_1);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_2);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_3);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_4);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_5);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_6);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_7);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_8);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_9);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_10);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_11);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_12);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_13);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_14);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_15);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_16);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_17);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_18);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_19);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_20);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_21);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_22);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_23);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_24);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_25);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_26);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_27);
  tcase_add_test(tc_max_scale_diff, comparison_tests_max_scale_diff_28);
  suite_add_tcase(s, tc_max_scale_diff);

  return s;
}