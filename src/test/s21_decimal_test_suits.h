#ifndef S21_DECIMAL_TEST_SUITS_H
#define S21_DECIMAL_TEST_SUITS_H

#include <check.h>

Suite* create_decimal_operators_suite();
Suite* create_decimal_comparators_suite();
Suite* create_decimal_converters_suite();
Suite* create_decimal_other_suite();

#endif