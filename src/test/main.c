#include <check.h>

#include "s21_decimal_test_suits.h"

int main() {
  int number_failed = 0;

  SRunner *sr = srunner_create(create_decimal_operators_suite());
  srunner_set_fork_status(sr, CK_NOFORK);

  srunner_add_suite(sr, create_decimal_comparators_suite());
  srunner_add_suite(sr, create_decimal_converters_suite());
  srunner_add_suite(sr, create_decimal_other_suite());

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? 0 : 1;
}