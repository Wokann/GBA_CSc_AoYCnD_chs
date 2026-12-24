CC ?= cc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -Werror -Wno-sign-compare
ifeq ($(OS),Windows_NT)
EXE := .exe
endif

GFX := ../gbagfx
SOURCES := bgmap.c banks.c strips.c metatiles.c $(GFX)/convert_bmp.c $(GFX)/util.c

.PHONY: all clean
all: bgmap$(EXE)

bgmap$(EXE): $(SOURCES) $(GFX)/convert_bmp.h $(GFX)/gfx.h $(GFX)/global.h Makefile
	$(CC) $(CFLAGS) -I$(GFX) $(SOURCES) -o $@

clean:
	$(RM) bgmap bgmap.exe
