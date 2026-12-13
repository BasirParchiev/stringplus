CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
GCOV_FLAGS = -fprofile-arcs -ftest-coverage

OBJ_DIR = obj
NAME = s21_string.a
TEST_BIN = test_s21_string
GCOV_REPORT = gcov_report.html

SRC = $(filter-out test_%.c, $(wildcard *.c))
TEST_SRC = $(filter test_%.c, $(wildcard *.c))

OBJ = $(patsubst %.c, $(OBJ_DIR)/%.o, $(SRC))
TEST_OBJ = $(patsubst %.c, $(OBJ_DIR)/%.test.o, $(TEST_SRC))

INCLUDES = -I.

.PHONY: all clean fclean re test gcov_report format check-format

all: $(NAME)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(OBJ_DIR)/%.test.o: %.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(NAME): $(OBJ)
	ar rcs $@ $^

test: all $(TEST_OBJ)
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_OBJ) $(NAME) -lcheck -lm -lsubunit -o $(TEST_BIN)
	./$(TEST_BIN)

gcov_report: CFLAGS += $(GCOV_FLAGS)
gcov_report:
	@rm -rf $(OBJ_DIR) $(TEST_BIN) *.gcda *.gcno *.gcov gcov_report.html
	@mkdir -p $(OBJ_DIR)
	$(MAKE) CFLAGS="$(CFLAGS) $(GCOV_FLAGS)" test
	gcovr --root=. --html --html-details -o gcov_report.html --exclude='test_.*\.c'
	@xdg-open gcov_report.html || open gcov_report.html || echo "Открой вручную: gcov_report.html"

format:
	clang-format -i $(wildcard *.c) $(wildcard *.h)

check-format:
	clang-format --dry-run --Werror $(wildcard *.c) $(wildcard *.h)

clean:
	rm -rf $(OBJ_DIR) $(TEST_BIN) *.gcda *.gcno *.gcov $(GCOV_REPORT)

fclean: clean
	rm -f $(NAME)

re: fclean all
