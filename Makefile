LIBFT_DIR = ../
LIBFT = ../libft.a

CC = cc
CFLAGS += -Wall -Wextra -g

TESTS = $(wildcard tests/test_*.c)
BINS = $(patsubst tests/%.c, bin/%, $(TESTS))

all: $(BINS)

build/tester.o: tester.c tester.h
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

bin/test_%: tests/test_%.c build/tester.o tester.h $(LIBFT)
	mkdir -p bin logs
	rm -f $@
	$(CC) $(CFLAGS) $< build/tester.o -L$(LIBFT_DIR) -lft -o $@ 2> logs/test_$*.log

$(LIBFT): $(LIBFT_DIR)libft.h
	$(MAKE) -C $(LIBFT_DIR) re

clean:
	rm -rf bin build logs

re: clean all

.PHONY: all clean re
