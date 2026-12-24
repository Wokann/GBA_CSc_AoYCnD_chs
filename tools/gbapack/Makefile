CC ?= cc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -Werror
ifeq ($(OS),Windows_NT)
EXE := .exe
endif

.PHONY: all clean
all: gbapack$(EXE)

gbapack$(EXE): gbapack.c Makefile
	$(CC) $(CFLAGS) -o $@ $<

clean:
	$(RM) gbapack gbapack.exe

