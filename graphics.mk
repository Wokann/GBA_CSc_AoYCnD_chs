GFX := tools/gbagfx/gbagfx$(EXE)
BGMAP := tools/bgmap/bgmap$(EXE)

$(BUILD_DIR)/src/RenderTextChs.o: include/font.h
$(BUILD_DIR)/src/font_chs.o: graphics/font/chs12.4bpp include/font.h

graphics/font/chs12.4bpp: graphics/font/chs12.bmp $(GFX)
	$(GFX) $< $@ -mwidth 2 -mheight 2 -num_tiles 27440 -Werror=num_tiles

graphics/font/chs.4bpp: graphics/font/chs.bmp $(GFX)
	$(GFX) $< $@ -mheight 2 -num_tiles 13822 -Werror=num_tiles

# 237 glyphs, two vertically stacked tiles per glyph.
$(BUILD_DIR)/src/font.o: graphics/font/jp.4bpp include/gba_types.h

graphics/font/jp.4bpp: graphics/font/jp.bmp $(GFX) graphics.mk
	$(GFX) $< $@ -mheight 2 -num_tiles 474 -Werror=num_tiles

$(BUILD_DIR)/src/hud.o: graphics/hud/modes.4bpp include/gba_types.h

graphics/hud/modes.4bpp: graphics/hud/modes.bmp $(GFX)
	$(GFX) $< $@

# OBJ graphics use the row stride from each bank's upload descriptor.
define obj_graphics
OBJ_DIRS += graphics/$(1)
obj-graphics: $(BUILD_DIR)/src/packages/$(1).o
graphics/$(1)/%.4bpp: graphics/$(1)/%.bmp $(GFX)
	$(GFX) $$< $$@

$(BUILD_DIR)/src/packages/$(1).o: \
    $(patsubst %.bmp,%.4bpp,$(wildcard graphics/$(1)/*.bmp)) \
    $(patsubst %.pal,%.gbapal,$(wildcard graphics/$(1)/*.pal))
endef

.PHONY: obj-graphics
$(eval $(call obj_graphics,Package_06_OBJ00_Graphics))
$(eval $(call obj_graphics,Package_09_OBJ06_Graphics))
$(eval $(call obj_graphics,Package_12_OBJ01_Graphics))
$(eval $(call obj_graphics,Package_15_OBJ02_Graphics))
$(eval $(call obj_graphics,Package_18_OBJ03_Graphics))
$(eval $(call obj_graphics,Package_21_OBJ04_Graphics))
$(eval $(call obj_graphics,Package_24_OBJ05_Graphics))
OBJ_OUTPUTS := $(addsuffix /*.4bpp,$(OBJ_DIRS)) $(addsuffix /*.gbapal,$(OBJ_DIRS))


MENU_TILES := $(patsubst %.bmp,%.4bpp,$(wildcard graphics/Package_27_UI_Menu/*.bmp))
MENU_PALS := $(patsubst %.pal,%.gbapal,$(wildcard graphics/Package_27_UI_Menu/*.pal))
OVERLAY_MAPS := graphics/Package_29_UI_OverlayMaps
OVERLAYS := $(basename $(wildcard graphics/Package_28_UI_Overlays/*.bmp))
$(BUILD_DIR)/src/packages/Package_27_UI_Menu.o: $(MENU_TILES) $(MENU_PALS)
$(BUILD_DIR)/src/packages/Package_28_UI_Overlays.o: $(addsuffix .4bpp,$(OVERLAYS)) $(addsuffix .gbapal,$(OVERLAYS))
$(BUILD_DIR)/src/packages/Package_29_UI_OverlayMaps.o: $(addprefix $(OVERLAY_MAPS)/,$(addsuffix .map,$(notdir $(OVERLAYS))))

graphics/Package_27_UI_Menu/%.4bpp: graphics/Package_27_UI_Menu/%.bmp $(GFX) graphics.mk
	$(GFX) $< $@ $(TILE_FLAGS)

graphics/Package_27_UI_Menu/UI_Menu_021.4bpp: TILE_FLAGS := -num_tiles 106 -Werror=num_tiles
graphics/Package_27_UI_Menu/UI_Menu_022.4bpp: TILE_FLAGS := -num_tiles 94 -Werror=num_tiles
graphics/Package_27_UI_Menu/UI_Menu_045.4bpp: TILE_FLAGS := -num_tiles 262 -Werror=num_tiles

graphics/Package_28_UI_Overlays/%.4bpp $(OVERLAY_MAPS)/%.map &: graphics/Package_28_UI_Overlays/%.bmp $(BGMAP) graphics.mk
	@mkdir -p $(OVERLAY_MAPS)
	$(BGMAP) $< graphics/Package_28_UI_Overlays/$*.4bpp $(OVERLAY_MAPS)/$*.map 30 20 0 16 -4bpp -even

# Regular backgrounds and pictures
BG_MAP := graphics/Package_00_BG00_Maps
PIC_MAP := graphics/Package_31_BG01_Maps
BG := graphics/Package_01_BG00_Graphics
PIC := graphics/Package_30_BG01_Graphics
BG_IDS := $(filter-out %_map020,$(basename $(wildcard $(BG)/*.bmp)))
PIC_IDS := $(basename $(wildcard $(PIC)/*.bmp))
BG_FULL := $(addprefix $(BG)/BG00_,000 006 007 013 014)
BG_4BPP := $(filter-out $(BG_FULL),$(BG_IDS))
PIC_LZ := $(filter-out $(PIC)/BG01_000,$(PIC_IDS))
ANIM_PALS := $(patsubst %.pal,%.gbapal,$(wildcard graphics/Package_02_BG00_PaletteFrames/*.pal))
BG_MAPS := $(patsubst $(BG)/%,$(BG_MAP)/%.map,$(filter-out $(BG)/BG00_020,$(BG_IDS))) $(BG_MAP)/BG00_019_map020.map
PIC_MAPS := $(patsubst $(PIC)/%,$(PIC_MAP)/%.map,$(PIC_IDS))
BG_GENERATED := $(BG_MAPS) $(PIC_MAPS) $(addsuffix .4bpp,$(BG_4BPP)) \
                $(addsuffix .8bpp,$(BG_FULL) $(PIC_IDS)) $(addsuffix .8bpp.lz,$(PIC_LZ)) \
                $(addsuffix .gbapal,$(BG_IDS) $(PIC_IDS) $(BG)/BG00_016) $(ANIM_PALS)

$(BUILD_DIR)/src/packages/Package_00_BG00_Maps.o: $(BG_MAPS)
$(BUILD_DIR)/src/packages/Package_01_BG00_Graphics.o: $(addsuffix .4bpp,$(BG_4BPP)) $(addsuffix .8bpp,$(BG_FULL)) $(addsuffix .gbapal,$(BG_IDS) $(BG)/BG00_016)
$(BUILD_DIR)/src/packages/Package_02_BG00_PaletteFrames.o: $(ANIM_PALS)
$(BUILD_DIR)/src/packages/Package_30_BG01_Graphics.o: $(PIC)/BG01_000.8bpp $(addsuffix .8bpp.lz,$(PIC_LZ)) $(addsuffix .gbapal,$(PIC_IDS))
$(BUILD_DIR)/src/packages/Package_31_BG01_Maps.o: $(PIC_MAPS)

$(BGMAP): $(wildcard tools/bgmap/*.c) tools/bgmap/Makefile $(addprefix tools/gbagfx/,convert_bmp.c convert_bmp.h util.c gfx.h global.h)
	@mkdir -p $(BUILD_ROOT)/$(@D)
	$(MAKE) -C $(@D) CC=$(HOSTCC) TMPDIR=../../$(BUILD_ROOT)/$(@D)

graphics/%.gbapal: graphics/%.pal $(GFX)
	$(GFX) $< $@

$(BG)/BG00_020.4bpp: $(BG)/BG00_020.bmp $(GFX)
	$(GFX) $< $@

define bg4
$(BG)/BG00_$(1).4bpp $(BG_MAP)/BG00_$(1).map &: $(BG)/BG00_$(1).bmp $(BGMAP) graphics.mk
	@mkdir -p $(BG_MAP)
	$(BGMAP) maps $(2) $(BG)/BG00_$(1).4bpp $$< $(BG_MAP)/BG00_$(1).map
endef

$(eval $(call bg4,001,30 20 -solid 0 -solid 14 -solid 15))
$(eval $(call bg4,002,30 20 -solid 0 -solid 1 -solid 15))
$(eval $(call bg4,003,32 22 -solid 0 -flips -jp003))
$(eval $(call bg4,004,32 20 -columns))
$(eval $(call bg4,005,32 20 -columns -solid 0 -solid 1 -horizontal))
$(foreach n,008 009 010,$(eval $(call bg4,$(n),32 22 -solid 0)))
$(eval $(call bg4,011,30 20 -start 1 -solid 0))
$(eval $(call bg4,015,32 20 -start 2 -solid 0 -mirror -prime 270))
$(eval $(call bg4,017,30 22 -solid 0))
$(eval $(call bg4,018,30 22 -solid 1))

CLAPPER := $(BG)/BG00_012 graphics/Package_27_UI_Menu/UI_Menu_043_BG00_012 graphics/Package_27_UI_Menu/UI_Menu_044_BG00_012
$(BG_MAP)/BG00_012.map $(addsuffix .4bpp,$(CLAPPER)) &: $(addsuffix .bmp,$(CLAPPER)) $(BGMAP) graphics.mk
	@mkdir -p $(BG_MAP)
	$(BGMAP) frames 30 12 $(BG_MAP)/BG00_012.map $(foreach f,$(CLAPPER),$(f).bmp $(f).4bpp)

$(BG)/BG00_019.4bpp $(BG_MAP)/BG00_019.map $(BG_MAP)/BG00_019_map020.map &: $(BG)/BG00_019.bmp $(BG)/BG00_019_map020.bmp $(BGMAP) graphics.mk
	@mkdir -p $(BG_MAP)
	$(BGMAP) maps 32 20 -solid 0 $(BG)/BG00_019.4bpp $(BG)/BG00_019.bmp $(BG_MAP)/BG00_019.map $(BG)/BG00_019_map020.bmp $(BG_MAP)/BG00_019_map020.map

$(PIC)/%.8bpp.lz: $(PIC)/%.8bpp $(GFX)
	$(GFX) $< $@

# Map width and height in tiles, first color, color count, scanning options.
define build_bg
$(1).8bpp $(3)/$(notdir $(1)).map &: $(1).bmp $(BGMAP) graphics.mk
	@mkdir -p $(3)
	$(BGMAP) $$< $(1).8bpp $(3)/$(notdir $(1)).map $(2)
endef

$(eval $(call build_bg,$(BG)/BG00_000,30 20 128 128,$(BG_MAP)))
$(eval $(call build_bg,$(BG)/BG00_006,32 32 144 16,$(BG_MAP)))
$(eval $(call build_bg,$(BG)/BG00_007,30 20 128 16,$(BG_MAP)))
$(eval $(call build_bg,$(BG)/BG00_013,30 20 128 128 -start 63,$(BG_MAP)))
$(eval $(call build_bg,$(BG)/BG00_014,30 20 128 128 -defer 547,$(BG_MAP)))

# Most pictures reserve the upper-left pattern until the end of the scan.
PIC_SMALL := 000 096 098 101 102 103 104 105 119 $(filter-out 144,$(filter 12% 13% 14%,$(patsubst $(PIC)/BG01_%,%,$(PIC_IDS))))
$(foreach i,$(PIC_SMALL),$(eval opts_$(i) := 22 12 128 16))
$(foreach i,061 109 110 111 112 113 114 116,$(eval opts_$(i) := 22 12 128 128))
$(foreach i,091 092,$(eval opts_$(i) := 30 12 128 128 -start 1))
$(foreach i,093 094 095 099 100,$(eval opts_$(i) := 30 12 128 128 -last))
opts_115 := 22 12 128 128 -start 1
opts_144 := 22 12 128 128 -start 1 -skip-padding

# Seven historical palette attributes are independent of the displayed pixels.
opts_001 := 22 12 128 128 -last -row 13 0 5 -row 20 0 7 -row 9 1 1 -row 2 3 1 -row 11 4 7 -row 12 4 7 -row 12 5 0
$(foreach f,$(PIC_IDS),$(eval $(call build_bg,$(f),$(or $(opts_$(patsubst $(PIC)/BG01_%,%,$(f))),22 12 128 128 -last),$(PIC_MAP))))

$(BUILD_DIR)/src/packages/Package_03_BG00_PaletteAnimations.o: include/gba_types.h
STAGES := graphics/Package_04_BG02_Graphics

# Save panels share one background and two footers. Each prompt is one 16px row.
SAVE := $(STAGES)/BG02_12
META := graphics/Package_05_BG02_MetatileMaps/BG02_12
ROWS := $(addprefix $(BUILD_DIR)/save/,prompts.rows panel.rows special.rows mirror.rows terrain.rows)
SAVE_TABLES := $(META).attributes $(META).metatiles $(META).screens
SAVE_BANKS := $(addprefix $(SAVE)_,00.4bpp 01.4bpp 02.4bpp 03.4bpp 04.4bpp 05.4bpp)
TERRAIN := 032 033 034 035 036 037 038 039 048 049 050 051 052 053 054 055 064 065 066 067 068 069 070 071 080 081 082 083 084 085 086 087 096 097 098 099 100 101 102 103
SAVE_RULES := $(BGMAP) graphics.mk

$(BUILD_DIR)/save:
	@mkdir -p $@

$(SAVE)_03.4bpp $(word 1,$(ROWS)) &: $(SAVE)_prompts.strips $(SAVE)_prompts.bmp $(SAVE)_panel.bmp $(SAVE)_003.bmp $(SAVE)_extra.bmp $(SAVE_RULES) | $(BUILD_DIR)/save
	$(BGMAP) strips $< $(SAVE)_03.4bpp $(word 1,$(ROWS)) 512 512 prompts $(SAVE)_prompts.bmp panel $(SAVE)_panel.bmp 003 $(SAVE)_003.bmp extra $(SAVE)_extra.bmp

$(SAVE)_02.4bpp $(word 2,$(ROWS)) &: $(SAVE)_panel.strips $(SAVE)_panel.bmp $(SAVE)_prompts.bmp $(SAVE)_panel_extra.bmp $(SAVE_RULES) | $(BUILD_DIR)/save
	$(BGMAP) strips $< $(SAVE)_02.4bpp $(word 2,$(ROWS)) 0 512 panel $(SAVE)_panel.bmp prompts $(SAVE)_prompts.bmp extra $(SAVE)_panel_extra.bmp

$(SAVE)_04.4bpp $(SAVE)_05.4bpp $(word 3,$(ROWS)) &: $(SAVE)_screen025.strips $(SAVE)_025.bmp $(SAVE_RULES) | $(BUILD_DIR)/save
	$(BGMAP) strips $< $(SAVE)_04.4bpp $(word 3,$(ROWS)) 0 554 --split 512 $(SAVE)_05.4bpp 025 $(SAVE)_025.bmp

$(SAVE)_01.4bpp $(word 4,$(ROWS)) &: $(SAVE)_screen031.strips $(SAVE)_031.bmp $(SAVE)_screen031_extra.bmp $(SAVE_RULES) | $(BUILD_DIR)/save
	$(BGMAP) strips $< $(SAVE)_01.4bpp $(word 4,$(ROWS)) 512 292 031 $(SAVE)_031.bmp extra $(SAVE)_screen031_extra.bmp

$(SAVE)_00.4bpp $(word 5,$(ROWS)) &: $(SAVE)_terrain.strips $(SAVE)_terrain_extra.bmp $(SAVE)_terrain_cells.bmp $(foreach i,$(TERRAIN),$(SAVE)_$(i).bmp) $(SAVE_RULES) | $(BUILD_DIR)/save
	$(BGMAP) strips $< $(SAVE)_00.4bpp $(word 5,$(ROWS)) 0 158 extra $(SAVE)_terrain_extra.bmp cells $(SAVE)_terrain_cells.bmp $(foreach i,$(TERRAIN),$(i) $(SAVE)_$(i).bmp)

$(SAVE_TABLES) &: $(META).layout $(META).attrs $(ROWS) $(SAVE_RULES)
	$(BGMAP) compose $< $(META).attrs $(SAVE_TABLES) 15 10 104 $(ROWS)

STAGE_TILES := $(SAVE_BANKS) $(patsubst %.bmp,%.4bpp,$(filter-out $(SAVE)_%.bmp,$(wildcard $(STAGES)/*.bmp)))
STAGE_PALS := $(patsubst %.pal,%.gbapal,$(wildcard $(STAGES)/*.pal))
STAGE_MAPS := $(SAVE_TABLES) $(wildcard graphics/Package_05_BG02_MetatileMaps/*.metatiles graphics/Package_05_BG02_MetatileMaps/*.attributes graphics/Package_05_BG02_MetatileMaps/*.screens)

$(BUILD_DIR)/src/packages/Package_04_BG02_Graphics.o: $(STAGE_TILES) $(STAGE_PALS)
$(BUILD_DIR)/src/packages/Package_05_BG02_MetatileMaps.o: $(STAGE_MAPS) include/gba_types.h

$(STAGES)/%.4bpp: $(STAGES)/%.bmp $(GFX) graphics.mk
	$(GFX) $< $@ $(TILE_FLAGS)



# Ignore empty cells past the last tile, but reject nonempty ones.
$(STAGES)/BG02_00_00.4bpp: TILE_FLAGS := -num_tiles 48 -Werror=num_tiles
$(STAGES)/BG02_00_01.4bpp: TILE_FLAGS := -num_tiles 48 -Werror=num_tiles
$(STAGES)/BG02_01_03.4bpp: TILE_FLAGS := -num_tiles 500 -Werror=num_tiles
$(STAGES)/BG02_01_04.4bpp: TILE_FLAGS := -num_tiles 494 -Werror=num_tiles
$(STAGES)/BG02_02_01.4bpp: TILE_FLAGS := -num_tiles 492 -Werror=num_tiles
$(STAGES)/BG02_02_02.4bpp: TILE_FLAGS := -num_tiles 272 -Werror=num_tiles
$(STAGES)/BG02_02_03.4bpp: TILE_FLAGS := -num_tiles 412 -Werror=num_tiles
$(STAGES)/BG02_02_04.4bpp: TILE_FLAGS := -num_tiles 450 -Werror=num_tiles
$(STAGES)/BG02_02_07.4bpp: TILE_FLAGS := -num_tiles 496 -Werror=num_tiles
$(STAGES)/BG02_03_05.4bpp: TILE_FLAGS := -num_tiles 484 -Werror=num_tiles
$(STAGES)/BG02_03_08.4bpp: TILE_FLAGS := -num_tiles 74 -Werror=num_tiles
$(STAGES)/BG02_04_00.4bpp: TILE_FLAGS := -num_tiles 446 -Werror=num_tiles
$(STAGES)/BG02_04_01.4bpp: TILE_FLAGS := -num_tiles 492 -Werror=num_tiles
$(STAGES)/BG02_05_03.4bpp: TILE_FLAGS := -num_tiles 474 -Werror=num_tiles
$(STAGES)/BG02_05_04.4bpp: TILE_FLAGS := -num_tiles 430 -Werror=num_tiles
$(STAGES)/BG02_06_01.4bpp: TILE_FLAGS := -num_tiles 494 -Werror=num_tiles
$(STAGES)/BG02_08_02.4bpp: TILE_FLAGS := -num_tiles 510 -Werror=num_tiles
$(STAGES)/BG02_08_03.4bpp: TILE_FLAGS := -num_tiles 502 -Werror=num_tiles
$(STAGES)/BG02_08_04.4bpp: TILE_FLAGS := -num_tiles 508 -Werror=num_tiles
$(STAGES)/BG02_09_03.4bpp: TILE_FLAGS := -num_tiles 508 -Werror=num_tiles
$(STAGES)/BG02_09_04.4bpp: TILE_FLAGS := -num_tiles 472 -Werror=num_tiles
$(STAGES)/BG02_10_01.4bpp: TILE_FLAGS := -num_tiles 510 -Werror=num_tiles
$(STAGES)/BG02_10_02.4bpp: TILE_FLAGS := -num_tiles 446 -Werror=num_tiles
$(STAGES)/BG02_10_05.4bpp: TILE_FLAGS := -num_tiles 228 -Werror=num_tiles
$(STAGES)/BG02_10_06.4bpp: TILE_FLAGS := -num_tiles 424 -Werror=num_tiles
$(STAGES)/BG02_11_04.4bpp: TILE_FLAGS := -num_tiles 358 -Werror=num_tiles
$(STAGES)/BG02_13_01.4bpp: TILE_FLAGS := -num_tiles 398 -Werror=num_tiles
$(STAGES)/BG02_13_03.4bpp: TILE_FLAGS := -num_tiles 374 -Werror=num_tiles
$(STAGES)/BG02_14_13.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_14.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_15.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_16.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_17.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_18.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_19.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_20.4bpp: TILE_FLAGS := -num_tiles 126 -Werror=num_tiles
$(STAGES)/BG02_14_29.4bpp: TILE_FLAGS := -num_tiles 42 -Werror=num_tiles
$(STAGES)/BG02_14_30.4bpp: TILE_FLAGS := -num_tiles 42 -Werror=num_tiles
$(STAGES)/BG02_14_31.4bpp: TILE_FLAGS := -num_tiles 42 -Werror=num_tiles
$(STAGES)/BG02_14_32.4bpp: TILE_FLAGS := -num_tiles 42 -Werror=num_tiles
