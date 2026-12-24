.gba
.thumb
.open "./baserom.gba", ROM_FILE, 0x08000000

.if JP
;定义函数地址
.include "./include/global.s"

;图片
.include "./graphic/graphics.s"

;文本
.include "./strings/strings.s"

.elseif CHS
;定义函数地址
.include "./include/global.s"

;原址修改的部分
.include "./asm/renderText.s"
.include "./asm/EEPROM_Fix_hook.s"


.org ExpandChineseFontAddress
;中文相关函数
.include "./asm/ExpandChineseFont.s"
;存档修复
.include "./asm/EEPROM_Fix_hack.s"

;图片及中文字模
.include "./graphic/graphics.s"

;文本
.include "./strings/strings.s"

;末尾字节填充
;若不填充满32MB也可，但需要注意以下使用情况
;1、SRAM盗卡烧录时，需确保32MB空间全部擦除，避免0x01FFFF00-0x01FFFFFF最后0x100字节有内容残留
;2、在ezo(de)运行时，由于auto模式读取rom头数据库确定存档类型，无法正常应用修复过的eeprom，解决方法有如下几种：
;  2-1:eeprom修复版rom，将rom头游戏代码改为铸剑3、蜡笔小新等游戏即可(ezo数据库内识别存档模式为0x23)
;  2-2:eeprom修复版rom，进入游戏前设置eeprom8K存档格式打开，且文件大小必须大于0x01200000(小于等于时不会切换为0x23存档模式)
   IfFill32MB equ 1
   .if (IfFill32MB == 1)
      .org 0x09FFFFFF
      .byte 0
   .elseif (IfFill32MB == 0)
      .org 0x0920000F
      .byte 0
   .endif
.endif

.close
