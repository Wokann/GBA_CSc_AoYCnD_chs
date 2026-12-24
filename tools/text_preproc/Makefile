CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -O2
ifeq ($(OS),Windows_NT)
EXE := .exe
endif

all: text_preproc_shinchan$(EXE)

text_preproc_shinchan$(EXE): text_preproc_shinchan.c Makefile
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f text_preproc_shinchan text_preproc_shinchan.exe

.PHONY: all clean
