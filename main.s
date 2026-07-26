.gba
.thumb
.create "./CSc_AoYCnD_chs.gba",0x08000000
.close
.open "./baserom.gba","./CSc_AoYCnD_chs.gba",0x08000000

;定义函数地址
.include "./include/global.s"

;原址修改的部分
.include "./asm/renderText.s"
.include "./asm/GetStrings.s"


.org ExpandChineseFontAddress
;中文相关函数
.include "./asm/ExpandChineseFont.s"

;中文字模
.include "./graphic/graphic.s"

;汉化文本
.include "./strings/strings.s"

.close
