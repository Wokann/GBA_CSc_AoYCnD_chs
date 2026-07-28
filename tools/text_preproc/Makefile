CC := gcc
CFLAGS := -std=c99 -Wall -Wextra -Werror -O2

all: text_preproc_shinchan.exe

text_preproc_shinchan.exe: text_preproc_shinchan.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f text_preproc_shinchan.exe

.PHONY: all clean
