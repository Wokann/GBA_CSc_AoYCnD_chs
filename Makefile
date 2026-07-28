export DEVKITARM ?= C:/devkitPro/devkitARM

LANGUAGE ?= chs
ifeq ($(LANGUAGE),jp)
REGION := jpn
CHARMAP := charmap_jp.txt
JP_MODE := 1
CHS_MODE := 0
C_SRCS :=
else ifeq ($(LANGUAGE),chs)
REGION := chs
CHARMAP := charmap.txt
JP_MODE := 0
CHS_MODE := 1
C_SRCS := src/render_text.c
else
$(error LANGUAGE must be jp or chs)
endif

AS := $(DEVKITARM)/bin/arm-none-eabi-as
CPP := $(DEVKITARM)/bin/arm-none-eabi-cpp
CC1 := tools/agbcc/bin/agbcc.exe
ARMIPS := tools/armips/armips.exe
PREPROC := tools/text_preproc/text_preproc_shinchan.exe
ASFLAGS := -mcpu=arm7tdmi
CFLAGS := -mthumb-interwork -Wimplicit -Wparentheses -Werror -O0 -fhex-asm
CPPFLAGS = -I $(BUILD_DIR) -I include -I tools/agbcc/include -I tools/agbcc -nostdinc -undef

BUILD_ROOT := build
BUILD_DIR := $(BUILD_ROOT)/$(LANGUAGE)
ROM := CSc_AoYCnD_$(LANGUAGE).gba
JP_ROM := CSc_AoYCnD_jp.gba
TEXT_NAMES := Intro Menu NameList Tips GetItemNote MoviePlot
ARTICLE_NAMES := Intro Menu Tips GetItemNote MoviePlot
PTR_NAMES := NameList Tips GetItemNote MoviePlot
TEXT_OBJS := $(addprefix $(BUILD_DIR)/strings/,$(addsuffix .o,$(TEXT_NAMES)))
SUBPTR_OBJS := $(addprefix $(BUILD_DIR)/strings/SubPtrOf_,$(addsuffix .o,$(ARTICLE_NAMES)))
PTR_OBJS := $(addprefix $(BUILD_DIR)/strings/PtrOf_,$(addsuffix .o,$(PTR_NAMES)))
C_OBJS := $(C_SRCS:%.c=$(BUILD_DIR)/%.o)
ASM_DEPS := strings/strings.s include/global.s
ifeq ($(LANGUAGE),chs)
ASM_DEPS := strings/strings.s asm/renderText.s asm/ExpandChineseFont.s asm/EEPROM_Fix_hook.s asm/EEPROM_Fix_hack.s include/global.s graphic/graphic.s graphic/fonts/gb2312_8x16-new.bin
endif

export TMPDIR := $(abspath $(BUILD_ROOT)/tmp)
export TMP := $(TMPDIR)
export TEMP := $(TMPDIR)

.DEFAULT_GOAL := all
.SECONDARY:
.DELETE_ON_ERROR:
.PHONY: all jp chs text compare clean tools
all: $(ROM)

jp:
	@mkdir -p $(TMPDIR)
	@$(MAKE) --no-print-directory LANGUAGE=jp all

chs:
	@mkdir -p $(TMPDIR)
	@$(MAKE) --no-print-directory LANGUAGE=chs all

text: $(TEXT_OBJS) $(SUBPTR_OBJS) $(PTR_OBJS)

compare: jp
	sha1sum -c baserom.sha1
	cmp -s $(JP_ROM) baserom.gba
	@echo "$(JP_ROM): matches baserom.gba"

tools: $(PREPROC)

$(PREPROC): tools/text_preproc/text_preproc_shinchan.c tools/text_preproc/Makefile
	@mkdir -p $(TMPDIR)
	$(MAKE) -C tools/text_preproc

define ARTICLE_RULE
$(BUILD_DIR)/strings/$(1).c $(BUILD_DIR)/strings/SubPtrOf_$(1).c $(BUILD_DIR)/strings/SubPtrOf_$(1).h &: strings/$(REGION)/$(1).shin.c $(CHARMAP) $(PREPROC)
	@mkdir -p $(BUILD_DIR)/strings $(TMPDIR)
	$(PREPROC) $$< $(BUILD_DIR)/strings/$(1).c $(BUILD_DIR)/strings/SubPtrOf_$(1).c $(BUILD_DIR)/strings/SubPtrOf_$(1).h $(CHARMAP)
endef
$(foreach name,$(ARTICLE_NAMES),$(eval $(call ARTICLE_RULE,$(name))))

$(BUILD_DIR)/strings/NameList.c: strings/$(REGION)/NameList.c $(CHARMAP) $(PREPROC)
	@mkdir -p $(@D) $(TMPDIR)
	$(PREPROC) $< $@ $(CHARMAP)

$(foreach name,Tips GetItemNote MoviePlot,$(eval $(BUILD_DIR)/strings/PtrOf_$(name).o: $(BUILD_DIR)/strings/SubPtrOf_$(name).h))

$(BUILD_DIR)/strings/PtrOf_%.o: strings/PtrOf_%.c
	$(CPP) -P $(CPPFLAGS) $< -o $(@:.o=.i)
	$(CC1) $(CFLAGS) -o $(@:.o=.s) $(@:.o=.i)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.s)

$(BUILD_DIR)/strings/%.o: $(BUILD_DIR)/strings/%.c
	$(CPP) -P $(CPPFLAGS) $< -o $(@:.o=.i)
	$(CC1) $(CFLAGS) -o $(@:.o=.s) $(@:.o=.i)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.s)

$(BUILD_DIR)/src/%.o: src/%.c
	@mkdir -p $(@D) $(TMPDIR)
	$(CPP) -P $(CPPFLAGS) $< -o $(@:.o=.i)
	$(CC1) $(CFLAGS) -o $(@:.o=.s) $(@:.o=.i)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.s)

$(ROM): main.s $(ASM_DEPS) $(TEXT_OBJS) $(SUBPTR_OBJS) $(PTR_OBJS) $(C_OBJS) baserom.gba
	$(ARMIPS) main.s -equ JP $(JP_MODE) -equ CHS $(CHS_MODE) -strequ BUILD_DIR $(BUILD_DIR) -strequ ROM_FILE $(ROM) -sym $(ROM).sym

clean:
	rm -f CSc_AoYCnD_jp.gba CSc_AoYCnD_jp.gba.sym CSc_AoYCnD_chs.gba CSc_AoYCnD_chs.gba.sym
	rm -rf $(BUILD_ROOT)/jp $(BUILD_ROOT)/chs
