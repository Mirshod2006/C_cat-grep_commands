CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wextra
TARGET=s21_cat
DIR_C=s21_cat.c
DIR_H=s21_cat.h
CLANG=clang-format
VAL=valgrind
VFLAGS=--tool=memcheck --leak-check=yes
TEST=test_s21_cat.sh
OBJS=$(DIR_C:.c=.o)

all: format $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

format:
	$(CLANG) -i $(DIR_C) $(DIR_H)

test: all
	$(VAL) $(VFLAGS) ./$(TARGET)
	./$(TEST)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS) $(TARGET)

rebuild: clean all