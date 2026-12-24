;EEPROM读写函数需避开前0x10字节，是因为gbarunner2通过识别eeprom函数前0x10字节并替换sram补丁
;为兼容gbarunner2运行，留出这部分数据不做改动，否则会白屏无法运行
;同时GBA Tool advance 的是否打过sram补丁也以同样方式进行识别。
;ezode的auto模式为通过文件头0xA0的game code识别clean rom的存档格式
;故必须强制切换eeprom8k或sram才可运行（也可将game code改为铸剑3、蜡笔食都等32MB eeprom）
.org EEPROMRead + 0x10
    add sp,0x88
    mov r1,r5
    mov r0,r3
    pop r4-r6              ;到此处为止的代码为将数据还原回初始输入的r0、r1和堆栈（除lr）
    push r0-r2             ;r0用作跳转地址，r1用作读写标记
    mov r1,0               ;读取存档
    ldr r0,=Save_Fix
    mov pc,r0              ;跳至修复代码
 .pool

   EEPROM_V120_V121_V122   equ 1
   EEPROM_V124             equ 2
   EEPROM_Version          equ EEPROM_V124
.org EEPROMWrite + 0x10
   .if (EEPROM_Version == EEPROM_V120_V121_V122)
    add sp,0xA4 
    mov r0,r4
    mov r1,r5
    pop r4-r5              ;到此处为止的代码为将数据还原回初始输入的r0、r1和堆栈（除lr）
   .elseif (EEPROM_Version == EEPROM_V124)
    add sp,0xB0 
    mov r0,r1
    mov r1,r5
    mov r2,r7
    pop r4-r7              ;到此处为止的代码为将数据还原回初始输入的r0、r1和堆栈（除lr）
   .endif
    push r0-r2             ;r0用作跳转地址，r1记录读写类别
    mov r1,1               ;写入存档
    ldr r0,=Save_Fix
    mov pc,r0              ;跳至修复代码
 .pool
