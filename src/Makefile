CC = gcc
CFLAGS = -Wall -Wextra -Werror -g -std=c11
COVFLAGS = -fprofile-arcs -ftest-coverage

TARGET = s21_decimal.a
TARGET_COV = s21_decimal_cov.a
TEST_TARGET = s21_decimal_test
TEST_TARGET_COV = s21_decimal_test_cov

SRCDIRS = ./ common
SRC = $(foreach dir,$(SRCDIRS),$(wildcard $(dir)/*.c))

SRCTESTDIRS = \ common test test/comparison_operators_tests
SRC_TEST = $(foreach dir,$(SRCTESTDIRS),$(wildcard $(dir)/*.c))

all: $(TARGET) $(TEST_TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -c $(SRC) -I.
	ar rcs $@ *.o
	rm -f *.o

$(TARGET_COV): $(SRC)
	$(CC) $(CFLAGS) $(COVFLAGS) -c $(SRC) -I.
	ar rcs $@ *.o
	rm -f *.o

$(TEST_TARGET): $(TARGET) $(SRC_TEST)
	$(CC) $(CFLAGS) $(SRC_TEST) -o $(TEST_TARGET) $(TARGET) -lcheck -lsubunit -lm -I.

$(TEST_TARGET_COV): $(TARGET_COV) $(SRC_TEST)
	$(CC) $(CFLAGS) $(COVFLAGS) $(SRC_TEST) -o $(TEST_TARGET_COV) $(TARGET_COV) -lcheck -lsubunit -lm -I.

test: $(TEST_TARGET)
	./$(TEST_TARGET)
	
gcov_report: $(TEST_TARGET_COV)
	./$(TEST_TARGET_COV)
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory coverage_report	
	rm -f *.o *.gcno *.gcda coverage.info

clean:
	rm -rf $(TARGET) $(TARGET_COV) $(TEST_TARGET) *.gcno *.gcda coverage.info coverage_report s21_decimal_test_cov

rebuild: clean all

clang-format-check:
	@find . -iname '*.h' -o -iname '*.c' | clang-format -n --files=/dev/stdin

clang-format-apply:
	@find . -iname '*.h' -o -iname '*.c' | clang-format -i --files=/dev/stdin

cppcheck:
	@cppcheck --enable=all --suppress=missingIncludeSystem . -I. --suppress=*:test/*

valgrind: $(TEST_TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST_TARGET)
