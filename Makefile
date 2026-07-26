export DEVKITARM ?= C:/devkitPro/devkitARM

AS      := $(DEVKITARM)/bin/arm-none-eabi-as
CPP     := $(DEVKITARM)/bin/arm-none-eabi-cpp
OBJCOPY := $(DEVKITARM)/bin/arm-none-eabi-objcopy
CC1     := tools/agbcc/bin/agbcc
ARMIPS  := tools/armips/armips
PREPROC := tools/text_preproc/text_preproc_shinchan

ASFLAGS  := -mcpu=arm7tdmi
CFLAGS   := -mthumb-interwork -Wimplicit -Wparentheses -Werror -O0 -fhex-asm
CPPFLAGS := -I include -I tools/agbcc/include -I tools/agbcc -nostdinc -undef

ROM      := CSc_AoYCnD_chs.gba
BUILD    := build

.SECONDARY:

C_SRCS  := $(foreach d,src strings strings/jpn strings/chs,$(wildcard $(d)/*.c))
C_OBJS  := $(patsubst %.c,$(BUILD)/%.o,$(C_SRCS))


all: $(ROM)
	@echo "  ==> Build complete: $(ROM)"

clean:
	rm -f $(ROM)
	rm -rf $(BUILD)/

$(BUILD)/%.c: %.c charmap.txt
	@mkdir -p $(@D)
	$(PREPROC) $< $@ charmap.txt

$(BUILD)/%.i: $(BUILD)/%.c
	$(CPP) $(CPPFLAGS) $< -o $@

$(BUILD)/%.s: $(BUILD)/%.i
	$(CC1) $(CFLAGS) -o $@ $<
	echo .text >> $@
	echo "	.align 2, 0" >> $@

$(BUILD)/%.o: $(BUILD)/%.s
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/%.bin: $(BUILD)/%.o
	$(OBJCOPY) -O binary $< $@

# ============================================================
tools:
	@$(MAKE) -C tools

$(PREPROC): tools

$(ROM): main.s $(C_OBJS) | tools
	$(ARMIPS) main.s -sym $(ROM).sym
