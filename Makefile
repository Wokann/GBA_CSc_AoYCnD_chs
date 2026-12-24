HOSTCC ?= gcc
ifeq ($(OS),Windows_NT)
EXE := .exe
endif

CHARMAP := charmap_chs.txt

CPP := cpp
AS := arm-none-eabi-as
LD := arm-none-eabi-ld
OBJCOPY := arm-none-eabi-objcopy

AGBCC ?= ../agbcc
CC1 ?= $(firstword $(wildcard tools/agbcc/bin/agbcc$(EXE) $(AGBCC)/agbcc$(EXE) $(AGBCC)/gcc/agbcc$(EXE)) agbcc$(EXE))
AGBCC_INCLUDES := -I tools/agbcc/include -I $(AGBCC)/ginclude -I $(AGBCC)/libc/include
PACK := tools/gbapack/gbapack$(EXE)
PREPROC := tools/text_preproc/text_preproc_shinchan$(EXE)
ASFLAGS := -mcpu=arm7tdmi
CFLAGS := -mthumb-interwork -Wimplicit -Wparentheses -Werror -O0 -fhex-asm
CPPFLAGS = -I . -I $(BUILD_DIR) -I include $(AGBCC_INCLUDES) -nostdinc -undef

BUILD_ROOT := build
BUILD_DIR := $(BUILD_ROOT)/chs
ROM := CSc_AoYCnD_chs
STRINGS_DIR := $(BUILD_DIR)/strings
STRINGS_OBJS := $(patsubst strings/%.c,$(STRINGS_DIR)/%.o,$(wildcard strings/*.c))

ASM := $(wildcard asm/*.s)
SRC := $(wildcard src/*.c src/packages/*.c)
OBJECTS := $(ASM:%.s=$(BUILD_DIR)/%.o) $(SRC:%.c=$(BUILD_DIR)/%.o) $(STRINGS_OBJS)

$(BUILD_DIR)/%.o: private export TMPDIR = $(@D)

.DEFAULT_GOAL := all
.SUFFIXES:
.SECONDARY:
.DELETE_ON_ERROR:
.PHONY: all chs clean tools strings
all chs: $(ROM).gba

include graphics.mk

strings: $(STRINGS_OBJS)

tools: $(PREPROC) $(GFX) $(BGMAP) $(PACK)

tools/gbagfx/gbagfx$(EXE): $(wildcard tools/gbagfx/*.c tools/gbagfx/*.h) tools/gbagfx/Makefile
	@mkdir -p $(BUILD_ROOT)/$(@D)
	$(MAKE) -C $(@D) CC=$(HOSTCC) TMPDIR=../../$(BUILD_ROOT)/$(@D)

$(PREPROC): tools/text_preproc/text_preproc_shinchan.c tools/text_preproc/Makefile
	@mkdir -p $(BUILD_ROOT)/$(@D)
	$(MAKE) -C $(@D) CC=$(HOSTCC) TMPDIR=../../$(BUILD_ROOT)/$(@D)

$(STRINGS_DIR)/%.c: strings/%.c $(CHARMAP) $(PREPROC)
	@mkdir -p $(@D)
	$(PREPROC) --strings $< $@ $(CHARMAP)

$(STRINGS_DIR)/%.o: $(STRINGS_DIR)/%.c include/text.h include/gba_types.h asm/align.inc
	@mkdir -p $(@D)
	$(CPP) -x c -P $(CPPFLAGS) $< -o $(@:.o=.i)
	$(CC1) $(CFLAGS) -o $(@:.o=.s) $(@:.o=.i)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.s) asm/align.inc

$(BUILD_DIR)/src/ObjResources.o: include/obj.h include/package.h include/gba_types.h
$(BUILD_DIR)/src/MenuResources.o: include/package.h include/gba_types.h
$(BUILD_DIR)/src/StageResources.o: include/package.h include/gba_types.h baserom_jp.gba
$(BUILD_DIR)/src/eeprom.o $(BUILD_DIR)/src/save.o: include/eeprom.h include/gba_types.h
$(BUILD_DIR)/src/eeprom.o $(BUILD_DIR)/src/save.o: CFLAGS := -mthumb-interwork -O1
FONT_FUNCS := DrawTextLineToMap.o RenderText.o
FONT_OBJS := $(addprefix $(BUILD_DIR)/src/,$(FONT_FUNCS) RenderTextChs.o GetTextMap.o SetTextMapEntry.o)
NONMATCHING_OBJS := $(BUILD_DIR)/nonmatching/DrawTextLineToMap.o

.PHONY: nonmatching
nonmatching: $(NONMATCHING_OBJS)
$(NONMATCHING_OBJS): CPPFLAGS += -DNONMATCHING
$(FONT_OBJS) $(NONMATCHING_OBJS): CFLAGS := -mthumb-interwork -O2 -fprologue-bugfix
$(FONT_OBJS) $(NONMATCHING_OBJS): include/font.h include/gba_types.h
$(BUILD_DIR)/src/strings.o: CFLAGS := -mthumb-interwork -O2
$(BUILD_DIR)/src/strings.o $(BUILD_DIR)/src/eeprom.o: include/gba_types.h

$(PACK): tools/gbapack/gbapack.c tools/gbapack/Makefile
	@mkdir -p $(BUILD_ROOT)/$(@D)
	$(MAKE) -C $(@D) CC=$(HOSTCC) TMPDIR=../../$(BUILD_ROOT)/$(@D)

# Stage map offsets share the address of the first field in each record.
PACKAGE_OBJS := $(filter $(BUILD_DIR)/src/packages/%.o,$(OBJECTS))
OBJ_TABLES := $(filter %_OAM.o %_Animations.o,$(PACKAGE_OBJS))
RELATIVE_OBJS := $(filter-out $(OBJ_TABLES) %_PaletteAnimations.o,$(PACKAGE_OBJS))
$(OBJ_TABLES): include/obj.h include/gba_types.h

$(BUILD_DIR)/src/packages/Package_05_BG02_MetatileMaps.o: OFFSET_FLAGS := --triples
$(RELATIVE_OBJS): $(BUILD_DIR)/src/packages/%.o: src/packages/%.c include/package.h include/gba_types.h $(PACK) $(PREPROC)
	@mkdir -p $(@D)
	$(PACK) --declare $< > $(@:.o=.h)
	$(CPP) -x c -P $(CPPFLAGS) -include $(@:.o=.h) $< -o $(@:.o=.i)
	$(PREPROC) --incbin $(@:.o=.i) $(@:.o=.pre.i)
	$(CC1) $(CFLAGS) -o $(@:.o=.s) $(@:.o=.pre.i)
	$(PACK) --relative $(OFFSET_FLAGS) $(@:.o=.s) > $(@:.o=.rel.s)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.rel.s)


$(BUILD_DIR)/src/%.o: src/%.c $(PREPROC) asm/align.inc
	$(compile_c)

$(BUILD_DIR)/nonmatching/%.o: src/%.c $(PREPROC) asm/align.inc
	$(compile_c)

define compile_c
	@mkdir -p $(@D)
	$(CPP) -x c -P $(CPPFLAGS) $< -o $(@:.o=.i)
	$(PREPROC) --incbin $(@:.o=.i) $(@:.o=.pre.i)
	$(CC1) $(CFLAGS) -o $(@:.o=.s) $(@:.o=.pre.i)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.s) asm/align.inc
endef

$(BUILD_DIR)/%.o: %.s baserom_jp.gba
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) -o $@ $<

$(ROM).elf: layout.ld $(OBJECTS)
	cd $(BUILD_DIR) && $(LD) -T ../../layout.ld -Map ../../$(ROM).map -o ../../$@ $(OBJECTS:$(BUILD_DIR)/%=%)

$(ROM).gba: $(ROM).elf
	$(OBJCOPY) -O binary --gap-fill 0xFF --pad-to 0x0A000000 $< $@

clean:
	$(MAKE) -C tools/text_preproc clean
	$(MAKE) -C tools/gbagfx clean
	$(MAKE) -C tools/bgmap clean
	$(MAKE) -C tools/gbapack clean
	$(RM) graphics/font/chs.4bpp graphics/font/jp.4bpp graphics/hud/modes.4bpp
	$(RM) $(OBJ_OUTPUTS)
	$(RM) graphics/Package_27_UI_Menu/*.4bpp graphics/Package_27_UI_Menu/*.gbapal
	$(RM) graphics/Package_28_UI_Overlays/*.4bpp graphics/Package_28_UI_Overlays/*.gbapal $(OVERLAY_MAPS)/*.map
	$(RM) $(filter %.map %.4bpp,$(BG_GENERATED))
	$(RM) $(filter %.8bpp,$(BG_GENERATED))
	$(RM) $(filter %.lz,$(BG_GENERATED))
	$(RM) $(filter %.gbapal,$(BG_GENERATED))
	$(RM) $(SAVE_TABLES)
	$(RM) $(STAGES)/*.4bpp $(STAGES)/*.gbapal
	$(RM) -r $(BUILD_DIR) $(BUILD_ROOT)/tools $(ROM).gba $(ROM).elf $(ROM).map
	@rmdir $(BG_MAP) $(OVERLAY_MAPS) $(PIC_MAP) $(BUILD_ROOT) 2>/dev/null || true
