all: keyfilter

TXT_FILE = adresy.txt
CC = gcc
override CFLAGS += -std=c11 -Wall -Wextra -Werror -Wno-unused-variable -Wno-unused-parameter -Wno-unused-result -Wno-unknown-pragmas -pedantic

.PHONY: run clean

keyfilter: keyfilter.c
	$(CC) $(CFLAGS) -O0 ./*.c -o "$@"

run: keyfilter
	./keyfilter $(ARGS) < $(TXT_FILE)

clean:
	rm -f keyfilter keyfilter-*
