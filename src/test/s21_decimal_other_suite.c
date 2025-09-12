#include "s21_decimal_other_suite.h"

#include "s21_decimal_test_suits.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat"

// // s21_floor
S21_OTHER(value_is_zero_1, s21_floor, DEC(0, 0, 0, 0), DEC(0, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_zero_2, s21_floor, DEC(0, 0, 0, 0x80000000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_1, s21_floor, DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_2, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00010000),
          // 7922816251426433759354395033,5
          DEC(0x99999999, 0x99999999, 0x19999999, 0),
          // 7922816251426433759354395033
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_3, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00050000),
          // 792281625142643375935439,50.335
          DEC(0x84230FCF, 0xAC471B47, 0x0000A7C5, 0),
          // 792281625142643375935439
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_4, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00080000),
          // 792281625142643375935,43.950.335
          DEC(0x1873BF3F, 0xF31DC461, 0x0000002A, 0),
          // 792281625142643375935
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_5, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000A0000),
          // 7922816251426433759,3.543.950.335
          DEC(0x5EF6EADF, 0x6DF37F67, 0, 0),
          // 7922816251426433759
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_6, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000C0000),
          // 79228162514264337,593.543.950.335
          DEC(0x12DEA111, 0x01197998, 0, 0),
          // 79228162514264337
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_7, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000F0000),
          // 79228162514264,337.593.543.950.335
          DEC(0xBE7B9D58, 0x0000480E, 0, 0),
          // 79228162514264
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_8, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00100000),
          // 7922816251426,4.337.593.543.950.335
          DEC(0xACA5F622, 0x00000734, 0, 0),
          // 7922816251426
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_9, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00120000),
          // 79228162514,264.337.593.543.950.335
          DEC(0x725DD1D2, 0x00000012, 0, 0),
          // 79228162514
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_10, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00190000),
          // 7922,8162.514.264.337.593.543.950.335
          DEC(0x00001EF2, 0, 0, 0),
          // 7922
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_11, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001C0000),
          // 7,9228.162514264337593543950335
          DEC(0x00000007, 0, 0, 0),
          // 7
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_12, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001D0000),
          // 79228162514264337593543950335
          DEC(0, 0, 0, 0),
          // NULL
          kS21DecimalOtherResultError);
S21_OTHER(value_is_max_13, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00FF0000),
          // 000079228162514264337593543950335
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          // NULL
          kS21DecimalOtherResultError);
S21_OTHER(value_is_min_1, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_2, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000),
          // 7922816251426433759354395033,5
          DEC(0x9999999A, 0x99999999, 0x19999999, 0x80000000),
          // 7922816251426433759354395034
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_3, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80050000),
          // 792281625142643375935439,50.335
          DEC(0x84230FD0, 0xAC471B47, 0x0000A7C5, 0x80000000),
          // 792281625142643375935440
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_4, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80080000),
          // 792281625142643375935,43.950.335
          DEC(0x1873BF40, 0xF31DC461, 0x0000002A, 0x80000000),
          // 792281625142643375936
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_5, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800A0000),
          // 7922816251426433759,3.543.950.335
          DEC(0x5EF6EAE0, 0x6DF37F67, 0, 0x80000000),
          // 7922816251426433760
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_6, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800C0000),
          // 79228162514264337,593.543.950.335
          DEC(0x12DEA112, 0x01197998, 0, 0x80000000),
          // 79228162514264338
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_7, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800F0000),
          // 79228162514264,337.593.543.950.335
          DEC(0xBE7B9D59, 0x0000480E, 0, 0x80000000),
          // 79228162514265
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_8, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80100000),
          // 7922816251426,4.337.593.543.950.335
          DEC(0xACA5F623, 0x00000734, 0, 0x80000000),
          // 7922816251427
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_9, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80120000),
          // 79228162514,264.337.593.543.950.335
          DEC(0x725DD1D3, 0x00000012, 0, 0x80000000),
          // 79228162515
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_10, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80190000),
          // 7922,8162.514.264.337.593.543.950.335
          DEC(0x00001EF3, 0, 0, 0x80000000),
          // 7923
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_11, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801C0000),
          // 7,9228.1625.1426.4337.5935.4395.0335
          DEC(0x00000008, 0, 0, 0x80000000),
          // 8
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_12, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801F0000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultError);
S21_OTHER(value_is_min_13, s21_floor,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80FF0000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultError);
// // //scale=28
S21_OTHER(positive_simple_1, s21_floor, DEC(5, 0, 0, 0x001C0000),
          // 5
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_2, s21_floor, DEC(0, 5, 0, 0x001C0000),
          // 21474836480
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_3, s21_floor, DEC(0, 0, 5, 0x001C0000),
          // 92233720368547758080
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_4, s21_floor, DEC(5, 5, 5, 0x001C0000),
          // 92233720390022594565
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
// //scale=0
S21_OTHER(positive_simple_5, s21_floor, DEC(5, 0, 0, 0), DEC(5, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_6, s21_floor, DEC(0, 5, 0, 0), DEC(0, 5, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_7, s21_floor, DEC(0, 0, 5, 0), DEC(0, 0, 5, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_8, s21_floor, DEC(5, 5, 5, 0), DEC(5, 5, 5, 0),
          kS21DecimalOtherResultOk);
// // //scale=8
S21_OTHER(positive_simple_9, s21_floor, DEC(0, 0, 5, 0x00080000),
          DEC(0xBF94D5E5, 0x000000D6, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_10, s21_floor, DEC(0, 5, 0, 0x00080000),
          DEC(0x000000D6, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_11, s21_floor, DEC(5, 0, 0, 0x00080000),
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_12, s21_floor, DEC(5, 5, 5, 0x00080000),
          DEC(0xBF94D6BC, 0x000000D6, 0, 0), kS21DecimalOtherResultOk);
// // //scale=28
S21_OTHER(negative_simple_1, s21_floor, DEC(5, 0, 0, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_2, s21_floor, DEC(0, 5, 0, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_3, s21_floor, DEC(0, 0, 5, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_4, s21_floor, DEC(5, 5, 5, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
// //scale=0
S21_OTHER(negative_simple_5, s21_floor, DEC(5, 0, 0, 0x80000000),
          DEC(5, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_6, s21_floor, DEC(0, 5, 0, 0x80000000),
          DEC(0, 5, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_7, s21_floor, DEC(0, 0, 5, 0x80000000),
          DEC(0, 0, 5, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_8, s21_floor, DEC(5, 5, 5, 0x80000000),
          DEC(5, 5, 5, 0x80000000), kS21DecimalOtherResultOk);
// // //scale=8
S21_OTHER(negative_simple_9, s21_floor, DEC(0, 0, 5, 0x80080000),
          DEC(0xBF94D5E6, 0x000000D6, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_10, s21_floor, DEC(0, 5, 0, 0x80080000),
          DEC(0x000000D7, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_11, s21_floor, DEC(5, 0, 0, 0x80080000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_12, s21_floor, DEC(5, 5, 5, 0x80080000),
          DEC(0xBF94D6BD, 0x000000D6, 0, 0x80000000), kS21DecimalOtherResultOk);
// // //scale=1
S21_OTHER(negative_simple_13, s21_floor, DEC(5, 0, 0, 0x80010000),
          DEC(1, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER_WITH_NULL(s21_floor);

// // s21_round
S21_OTHER(value_is_zero_1, s21_round, DEC(0, 0, 0, 0), DEC(0, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_zero_2, s21_round, DEC(0, 0, 0, 0x80000000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_1, s21_round, DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_2, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00010000),
          // 7922816251426433759354395033,5
          DEC(0x9999999A, 0x99999999, 0x19999999, 0),
          // 7922816251426433759354395034
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_3, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00050000),
          // 792281625142643375935439,50.335
          DEC(0x84230FD0, 0xAC471B47, 0x0000A7C5, 0),
          // 792281625142643375935440
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_4, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00080000),
          // 792281625142643375935,43.950.335
          DEC(0x1873BF3F, 0xF31DC461, 0x0000002A, 0),
          // 792281625142643375935
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_5, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000A0000),
          // 7922816251426433759,3.543.950.335
          DEC(0x5EF6EADF, 0x6DF37F67, 0, 0),
          // 7922816251426433759
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_6, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000C0000),
          // 79228162514264337,593.543.950.335
          DEC(0x12DEA112, 0x01197998, 0, 0),
          // 79228162514264338
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_7, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000F0000),
          // 79228162514264,337.593.543.950.335
          DEC(0xBE7B9D58, 0x0000480E, 0, 0),
          // 79228162514264
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_8, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00100000),
          // 7922816251426,4.337.593.543.950.335
          DEC(0xACA5F622, 0x00000734, 0, 0),
          // 7922816251426
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_9, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00120000),
          // 79228162514,264.337.593.543.950.335
          DEC(0x725DD1D2, 0x00000012, 0, 0),
          // 79228162514
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_10, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00190000),
          // 7922,8162.514.264.337.593.543.950.335
          DEC(0x00001EF3, 0, 0, 0),
          // 7923
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_11, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001C0000),
          // 7,9228.162514264337593543950335
          DEC(0x00000008, 0, 0, 0),
          // 8
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_12, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001D0000),
          // 79228162514264337593543950335
          DEC(0, 0, 0, 0),
          // NULL
          kS21DecimalOtherResultError);
S21_OTHER(value_is_max_13, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00FF0000),
          // 000079228162514264337593543950335
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          // NULL
          kS21DecimalOtherResultError);
S21_OTHER(value_is_min_1, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_2, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000),
          // 7922816251426433759354395033,5
          DEC(0x9999999A, 0x99999999, 0x19999999, 0x80000000),
          // 7922816251426433759354395034
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_3, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80050000),
          // 792281625142643375935439,50.335
          DEC(0x84230FD0, 0xAC471B47, 0x0000A7C5, 0x80000000),
          // 792281625142643375935440
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_4, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80080000),
          // 792281625142643375935,43.950.335
          DEC(0x1873BF3F, 0xF31DC461, 0x0000002A, 0x80000000),
          // 792281625142643375935
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_5, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800A0000),
          // 7922816251426433759,3.543.950.335
          DEC(0x5EF6EADF, 0x6DF37F67, 0, 0x80000000),
          // 7922816251426433759
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_6, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800C0000),
          // 79228162514264337,593.543.950.335
          DEC(0x12DEA112, 0x01197998, 0, 0x80000000),
          // 79228162514264338
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_7, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800F0000),
          // 79228162514264,337.593.543.950.335
          DEC(0xBE7B9D58, 0x0000480E, 0, 0x80000000),
          // 79228162514264
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_8, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80100000),
          // 7922816251426,4.337.593.543.950.335
          DEC(0xACA5F622, 0x00000734, 0, 0x80000000),
          // 7922816251426
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_9, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80120000),
          // 79228162514,264.337.593.543.950.335
          DEC(0x725DD1D2, 0x00000012, 0, 0x80000000),
          // 79228162514
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_10, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80190000),
          // 7922,8162.514.264.337.593.543.950.335
          DEC(0x00001EF3, 0, 0, 0x80000000),
          // 7923
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_11, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801C0000),
          // 7,9228.1625.1426.4337.5935.4395.0335
          DEC(0x00000008, 0, 0, 0x80000000),
          // 8
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_12, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801F0000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultError);
S21_OTHER(value_is_min_13, s21_round,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80FF0000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultError);
// // //scale=28
S21_OTHER(positive_simple_1, s21_round, DEC(5, 0, 0, 0x001C0000),
          // 5
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_2, s21_round, DEC(0, 5, 0, 0x001C0000),
          // 21474836480
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_3, s21_round, DEC(0, 0, 5, 0x001C0000),
          // 92233720368547758080
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_4, s21_round, DEC(5, 5, 5, 0x001C0000),
          // 92233720390022594565
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
// //scale=0
S21_OTHER(positive_simple_5, s21_round, DEC(5, 0, 0, 0), DEC(5, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_6, s21_round, DEC(0, 5, 0, 0), DEC(0, 5, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_7, s21_round, DEC(0, 0, 5, 0), DEC(0, 0, 5, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_8, s21_round, DEC(5, 5, 5, 0), DEC(5, 5, 5, 0),
          kS21DecimalOtherResultOk);
// // //scale=8
S21_OTHER(positive_simple_9, s21_round, DEC(5, 0, 0, 0x00080000),
          // 5
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);  // 0
S21_OTHER(positive_simple_10, s21_round,
          DEC(0, 5, 0, 0x00080000),                             // 214,74836480
          DEC(0x000000D7, 0, 0, 0), kS21DecimalOtherResultOk);  // 215
S21_OTHER(positive_simple_11, s21_round, DEC(0, 0, 5, 0x00080000),
          // 922337203685,47758080
          DEC(0xBF94D5E5, 0x000000D6, 0, 0),
          kS21DecimalOtherResultOk);  // 922337203685
S21_OTHER(positive_simple_12, s21_round, DEC(5, 5, 5, 0x00080000),
          // 922337203900,22594565
          DEC(0xBF94D6BC, 0x000000D6, 0, 0),
          kS21DecimalOtherResultOk);  // 922337203900
// // //scale=1
S21_OTHER(positive_simple_13, s21_round, DEC(5, 0, 0, 0x00010000),
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_14, s21_round, DEC(7, 0, 0, 0x00010000),
          DEC(1, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_15, s21_round, DEC(1, 0, 0, 0x00010000),
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_16, s21_round, DEC(15, 0, 0, 0x00010000),
          DEC(2, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_17, s21_round, DEC(18, 0, 0, 0x00010000),
          DEC(2, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_18, s21_round, DEC(13, 0, 0, 0x00010000),
          DEC(1, 0, 0, 0), kS21DecimalOtherResultOk);
// // //scale=28
S21_OTHER(negative_simple_1, s21_round, DEC(5, 0, 0, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_2, s21_round, DEC(0, 5, 0, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_3, s21_round, DEC(0, 0, 5, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_4, s21_round, DEC(5, 5, 5, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
// //scale=0
S21_OTHER(negative_simple_5, s21_round, DEC(5, 0, 0, 0x80000000),
          DEC(5, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_6, s21_round, DEC(0, 5, 0, 0x80000000),
          DEC(0, 5, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_7, s21_round, DEC(0, 0, 5, 0x80000000),
          DEC(0, 0, 5, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_8, s21_round, DEC(5, 5, 5, 0x80000000),
          DEC(5, 5, 5, 0x80000000), kS21DecimalOtherResultOk);
// // //scale=8
S21_OTHER(negative_simple_9, s21_round, DEC(5, 0, 0, 0x80080000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_10, s21_round, DEC(0, 5, 0, 0x80080000),
          DEC(0x000000D7, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_11, s21_round, DEC(0, 0, 5, 0x80080000),
          DEC(0xBF94D5E5, 0x000000D6, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_12, s21_round, DEC(5, 5, 5, 0x80080000),
          DEC(0xBF94D6BC, 0x000000D6, 0, 0x80000000), kS21DecimalOtherResultOk);
// // //scale=1
S21_OTHER(negative_simple_13, s21_round, DEC(5, 0, 0, 0x80010000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_14, s21_round, DEC(9, 0, 0, 0x80010000),
          DEC(1, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_15, s21_round, DEC(1, 0, 0, 0x80010000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_16, s21_round, DEC(15, 0, 0, 0x80010000),
          DEC(2, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_17, s21_round, DEC(16, 0, 0, 0x80010000),
          DEC(2, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_18, s21_round, DEC(14, 0, 0, 0x80010000),
          DEC(1, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER_WITH_NULL(s21_round);

// s21_truncate
S21_OTHER(value_is_zero_1, s21_truncate, DEC(0, 0, 0, 0), DEC(0, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_zero_2, s21_truncate, DEC(0, 0, 0, 0x80000000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_1, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_2, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00010000),
          // 7922816251426433759354395033,5
          DEC(0x99999999, 0x99999999, 0x19999999, 0),
          // 7922816251426433759354395033
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_3, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00050000),
          // 792281625142643375935439,50.335
          DEC(0x84230FCF, 0xAC471B47, 0x0000A7C5, 0),
          // 792281625142643375935439
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_4, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00080000),
          // 792281625142643375935,43.950.335
          DEC(0x1873BF3F, 0xF31DC461, 0x0000002A, 0),
          // 792281625142643375935
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_5, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000A0000),
          // 7922816251426433759,3.543.950.335
          DEC(0x5EF6EADF, 0x6DF37F67, 0, 0),
          // 7922816251426433759
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_6, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000C0000),
          // 79228162514264337,593.543.950.335
          DEC(0x12DEA111, 0x01197998, 0, 0),
          // 79228162514264337
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_7, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x000F0000),
          // 79228162514264,337.593.543.950.335
          DEC(0xBE7B9D58, 0x0000480E, 0, 0),
          // 79228162514264
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_8, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00100000),
          // 7922816251426,4.337.593.543.950.335
          DEC(0xACA5F622, 0x00000734, 0, 0),
          // 7922816251426
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_9, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00120000),
          // 79228162514,264.337.593.543.950.335
          DEC(0x725DD1D2, 0x00000012, 0, 0),
          // 79228162514
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_10, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00190000),
          // 7922,8162.514.264.337.593.543.950.335
          DEC(0x00001EF2, 0, 0, 0),
          // 7922
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_11, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001C0000),
          // 7,9228.162514264337593543950335
          DEC(0x00000007, 0, 0, 0),
          // 7
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_max_12, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x001D0000),
          // 79228162514264337593543950335
          DEC(0, 0, 0, 0),
          // null
          kS21DecimalOtherResultError);
S21_OTHER(value_is_max_13, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x00FF0000),
          // 000079228162514264337593543950335
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          // NULL
          kS21DecimalOtherResultError);
S21_OTHER(value_is_min_1, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_2, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000),
          DEC(0x99999999, 0x99999999, 0x19999999, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_3, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80050000),
          DEC(0x84230FCF, 0xAC471B47, 0x0000A7C5, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_4, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80080000),
          DEC(0x1873BF3F, 0xF31DC461, 0x0000002A, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_5, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800A0000),
          DEC(0x5EF6EADF, 0x6DF37F67, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_6, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800C0000),
          DEC(0x12DEA111, 0x01197998, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_7, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800F0000),
          DEC(0xBE7B9D58, 0x0000480E, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_8, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80100000),
          DEC(0xACA5F622, 0x00000734, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_9, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80120000),
          DEC(0x725DD1D2, 0x00000012, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_10, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80190000),
          DEC(0x00001EF2, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_11, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801C0000),
          DEC(0x00000007, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_min_12, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x801F0000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultError);
S21_OTHER(value_is_min_13, s21_truncate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80FF0000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultError);
// //scale=28
S21_OTHER(positive_simple_1, s21_truncate, DEC(5, 0, 0, 0x001C0000),
          // 5
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_2, s21_truncate, DEC(0, 5, 0, 0x001C0000),
          // 21474836480
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_3, s21_truncate, DEC(0, 0, 5, 0x001C0000),
          // 92233720368547758080
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_4, s21_truncate, DEC(5, 5, 5, 0x001C0000),
          // 92233720390022594565
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
// scale=0
S21_OTHER(positive_simple_5, s21_truncate, DEC(5, 0, 0, 0), DEC(5, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_6, s21_truncate, DEC(0, 5, 0, 0), DEC(0, 5, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_7, s21_truncate, DEC(0, 0, 5, 0), DEC(0, 0, 5, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_8, s21_truncate, DEC(5, 5, 5, 0), DEC(5, 5, 5, 0),
          kS21DecimalOtherResultOk);
// //scale=8
S21_OTHER(positive_simple_9, s21_truncate, DEC(5, 0, 0, 0x00080000),
          DEC(0, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_10, s21_truncate, DEC(0, 5, 0, 0x00080000),
          DEC(0x000000D6, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_11, s21_truncate, DEC(0, 0, 5, 0x00080000),
          DEC(0xBF94D5E5, 0x000000D6, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_12, s21_truncate, DEC(5, 5, 5, 0x00080000),
          DEC(0xBF94D6BC, 0x000000D6, 0, 0), kS21DecimalOtherResultOk);
// //scale=28
S21_OTHER(negative_simple_1, s21_truncate, DEC(5, 0, 0, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_2, s21_truncate, DEC(0, 5, 0, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_3, s21_truncate, DEC(0, 0, 5, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_4, s21_truncate, DEC(5, 5, 5, 0x801C0000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
// scale=0
S21_OTHER(negative_simple_5, s21_truncate, DEC(5, 0, 0, 0x80000000),
          DEC(5, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_6, s21_truncate, DEC(0, 5, 0, 0x80000000),
          DEC(0, 5, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_7, s21_truncate, DEC(0, 0, 5, 0x80000000),
          DEC(0, 0, 5, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_8, s21_truncate, DEC(5, 5, 5, 0x80000000),
          DEC(5, 5, 5, 0x80000000), kS21DecimalOtherResultOk);
// //scale=8
S21_OTHER(negative_simple_9, s21_truncate, DEC(5, 0, 0, 0x80080000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_10, s21_truncate, DEC(0, 5, 0, 0x80080000),
          DEC(0x000000D6, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_11, s21_truncate, DEC(0, 0, 5, 0x80080000),
          DEC(0xBF94D5E5, 0x000000D6, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_12, s21_truncate, DEC(5, 5, 5, 0x80080000),
          DEC(0xBF94D6BC, 0x000000D6, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER_WITH_NULL(s21_truncate);

// s21_negate
S21_OTHER(value_is_zero_1, s21_negate, DEC(0, 0, 0, 0), DEC(0, 0, 0, 0),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_zero_2, s21_negate, DEC(0, 0, 0, 0x80000000),
          DEC(0, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(value_is_max, s21_negate, DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          kS21DecimalOtherResultOk);
S21_OTHER(value_is_min, s21_negate,
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000),
          DEC(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_1, s21_negate, DEC(5, 0, 0, 0),
          DEC(5, 0, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_2, s21_negate, DEC(0, 5, 0, 0),
          DEC(0, 5, 0, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_3, s21_negate, DEC(0, 0, 5, 0),
          DEC(0, 0, 5, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(positive_simple_4, s21_negate, DEC(5, 5, 5, 0),
          DEC(5, 5, 5, 0x80000000), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_1, s21_negate, DEC(5, 0, 0, 0x80000000),
          DEC(5, 0, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_2, s21_negate, DEC(0, 5, 0, 0x80000000),
          DEC(0, 5, 0, 0), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_3, s21_negate, DEC(0, 0, 5, 0x80000000),
          DEC(0, 0, 5, 0), kS21DecimalOtherResultOk);
S21_OTHER(negative_simple_4, s21_negate, DEC(5, 5, 5, 0x80000000),
          DEC(5, 5, 5, 0), kS21DecimalOtherResultOk);
S21_OTHER(positive_scale_1, s21_negate, DEC(5, 5, 5, 0x00010000),
          DEC(5, 5, 5, 0x80010000), kS21DecimalOtherResultOk);
S21_OTHER(positive_scale_2, s21_negate, DEC(5, 5, 5, 0x00070000),
          DEC(5, 5, 5, 0x80070000), kS21DecimalOtherResultOk);
S21_OTHER(positive_scale_3, s21_negate, DEC(5, 5, 5, 0x000A0000),
          DEC(5, 5, 5, 0x800A0000), kS21DecimalOtherResultOk);
S21_OTHER(positive_scale_4, s21_negate, DEC(5, 5, 5, 0x000F0000),
          DEC(5, 5, 5, 0x800F0000), kS21DecimalOtherResultOk);
S21_OTHER(positive_scale_5, s21_negate, DEC(5, 5, 5, 0x00100000),
          DEC(5, 5, 5, 0x80100000), kS21DecimalOtherResultOk);
S21_OTHER(positive_scale_6, s21_negate, DEC(5, 5, 5, 0x001C0000),
          DEC(5, 5, 5, 0x801C0000), kS21DecimalOtherResultOk);
S21_OTHER(negative_scale_1, s21_negate, DEC(5, 5, 5, 0x80010000),
          DEC(5, 5, 5, 0x00010000), kS21DecimalOtherResultOk);
S21_OTHER(negative_scale_2, s21_negate, DEC(5, 5, 5, 0x80070000),
          DEC(5, 5, 5, 0x00070000), kS21DecimalOtherResultOk);
S21_OTHER(negative_scale_3, s21_negate, DEC(5, 5, 5, 0x800A0000),
          DEC(5, 5, 5, 0x000A0000), kS21DecimalOtherResultOk);
S21_OTHER(negative_scale_4, s21_negate, DEC(5, 5, 5, 0x800F0000),
          DEC(5, 5, 5, 0x000F0000), kS21DecimalOtherResultOk);
S21_OTHER(negative_scale_5, s21_negate, DEC(5, 5, 5, 0x80100000),
          DEC(5, 5, 5, 0x00100000), kS21DecimalOtherResultOk);
S21_OTHER(negative_scale_6, s21_negate, DEC(5, 5, 5, 0x801C0000),
          DEC(5, 5, 5, 0x001C0000), kS21DecimalOtherResultOk);
S21_OTHER_WITH_NULL(s21_negate);

#pragma GCC diagnostic pop

Suite *create_decimal_other_suite() {
  Suite *s = suite_create("s21_decimal_other");

  // s21_floor
  TCase *tc_floor = tcase_create("s21_floor");
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_zero_1);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_zero_2);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_1);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_2);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_3);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_4);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_5);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_6);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_7);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_8);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_9);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_10);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_11);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_12);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_max_13);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_1);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_2);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_3);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_4);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_5);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_6);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_7);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_8);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_9);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_10);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_11);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_12);
  tcase_add_test(tc_floor, test_other_s21_floor_value_is_min_13);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_1);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_2);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_3);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_4);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_5);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_6);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_7);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_8);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_9);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_10);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_11);
  tcase_add_test(tc_floor, test_other_s21_floor_positive_simple_12);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_1);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_2);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_3);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_4);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_5);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_6);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_7);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_8);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_9);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_10);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_11);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_12);
  tcase_add_test(tc_floor, test_other_s21_floor_negative_simple_13);
  tcase_add_test(tc_floor, test_other_with_null_s21_floor);
  suite_add_tcase(s, tc_floor);

  // s21_round
  TCase *tc_round = tcase_create("s21_round");
  tcase_add_test(tc_round, test_other_s21_round_value_is_zero_1);
  tcase_add_test(tc_round, test_other_s21_round_value_is_zero_2);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_1);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_2);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_3);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_4);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_5);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_6);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_7);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_8);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_9);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_10);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_11);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_12);
  tcase_add_test(tc_round, test_other_s21_round_value_is_max_13);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_1);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_2);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_3);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_4);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_5);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_6);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_7);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_8);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_9);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_10);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_11);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_12);
  tcase_add_test(tc_round, test_other_s21_round_value_is_min_13);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_1);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_2);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_3);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_4);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_5);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_6);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_7);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_8);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_9);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_10);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_11);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_12);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_13);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_14);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_15);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_16);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_17);
  tcase_add_test(tc_round, test_other_s21_round_positive_simple_18);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_1);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_2);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_3);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_4);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_5);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_6);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_7);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_8);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_9);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_10);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_11);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_12);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_13);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_14);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_15);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_16);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_17);
  tcase_add_test(tc_round, test_other_s21_round_negative_simple_18);
  tcase_add_test(tc_round, test_other_with_null_s21_round);
  suite_add_tcase(s, tc_round);

  // s21_truncate
  TCase *tc_truncate = tcase_create("s21_truncate");
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_zero_1);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_zero_2);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_1);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_2);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_3);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_4);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_5);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_6);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_7);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_8);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_9);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_10);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_11);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_12);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_max_13);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_1);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_2);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_3);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_4);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_5);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_6);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_7);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_8);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_9);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_10);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_11);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_12);
  tcase_add_test(tc_truncate, test_other_s21_truncate_value_is_min_13);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_1);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_2);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_3);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_4);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_5);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_6);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_7);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_8);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_9);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_10);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_11);
  tcase_add_test(tc_truncate, test_other_s21_truncate_positive_simple_12);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_1);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_2);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_3);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_4);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_5);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_6);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_7);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_8);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_9);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_10);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_11);
  tcase_add_test(tc_truncate, test_other_s21_truncate_negative_simple_12);
  tcase_add_test(tc_truncate, test_other_with_null_s21_truncate);
  suite_add_tcase(s, tc_truncate);

  // s21_negate
  TCase *tc_negate = tcase_create("s21_negate");
  tcase_add_test(tc_negate, test_other_s21_negate_value_is_zero_1);
  tcase_add_test(tc_negate, test_other_s21_negate_value_is_zero_2);
  tcase_add_test(tc_negate, test_other_s21_negate_value_is_max);
  tcase_add_test(tc_negate, test_other_s21_negate_value_is_min);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_simple_1);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_simple_2);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_simple_3);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_simple_4);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_simple_1);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_simple_2);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_simple_3);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_simple_4);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_scale_1);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_scale_2);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_scale_3);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_scale_4);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_scale_5);
  tcase_add_test(tc_negate, test_other_s21_negate_positive_scale_6);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_scale_1);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_scale_2);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_scale_3);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_scale_4);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_scale_5);
  tcase_add_test(tc_negate, test_other_s21_negate_negative_scale_6);
  tcase_add_test(tc_negate, test_other_with_null_s21_negate);
  suite_add_tcase(s, tc_negate);

  return s;
}
