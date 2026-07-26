CC := gcc
CFLAGS := -std=c99 -Wall -O2

all: text_preproc/text_preproc_shinchan

text_preproc/text_preproc_shinchan: text_preproc/text_preproc_shinchan.c
	  -o $@ $<

clean:
	rm -f text_preproc/text_preproc_shinchan

.PHONY: all clean
