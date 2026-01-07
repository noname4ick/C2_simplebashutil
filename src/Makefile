CC = gcc
CFLAGS = -Wall -Wextra -Werror -g

all:
	$(MAKE) s21_cat
	$(MAKE) s21_grep

s21_cat:
	$(CC) $(CFLAGS) -o cat/s21_cat cat/cat_s21.c 
s21_grep:
	$(CC) $(CFLAGS) -o grep/s21_grep grep/grep_s21.c 

clean:
	rm -f cat/s21_cat
	rm -f grep/s21_grep

rebuild: clean all

.PHONY: all clean rebuild