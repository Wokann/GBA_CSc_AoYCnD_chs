#include "eeprom.h"

#define NAKED __attribute__((naked))

asm(
    "    .equ HardwareSaveFlag, 0x06017FFC\n"
    "    .equ EEPROM_SaveAddress, 0x0DFFFF00\n"
);

/* 本EEPROM超容修复程序，可同时兼容EEPROM及SRAM存档格式 */
/* 通过SaveHardware_Check函数进行硬件检查识别。 */
/* 由于硬件检查耗费周期较长，故设置一个bit31标志位，将检查结果与其合并，并存入显存0x06017FFC处， */
/* 后续程序读取该地址的值处于(0x80000000-0x80000003)，则表示已经记录结果，可直接提取存储的检查结果，不再重复计算。 */
/* 0x06017FFC作为显存末尾，不一定会被用到，即便被用到，在读取和保存时，画面通常不会有大变动， */
/* 末尾4字节变动只会影响当前部分画面花屏，但也只需切换刷新游戏界面即可恢复图块（若有被使用到）。 */
/* 在读写的循环中，只需要保证第一次计算时更新硬件信息，后续循环就不用重复计算。 */
/* 0b00(0x0):NoSaveHardware 0b01(0x1):HaveEEPROM */
/* 0b10(0x2):HaveSRAM       0b11(0x3):HaveEEPROM_SRAM */
/* 存档兼容逻辑为，有EEPROM则使用EEPROM（1、3），无EEPROM则使用SRAM（0、2） */
NAKED u16 Save_Fix(void)
{
    asm(
        "    push {r1}\n"
        ".LCheckFlagSet:\n"
        "    ldr r2, =HardwareSaveFlag\n"
        "    ldr r0, [r2]\n"
        "    lsr r1, r0, #31\n"
        "    cmp r1, #1\n"
        "    bne .LDoHardware_Check\n" /* 检查bit31是否为1，若未设置则进行硬件检查 */
        "    lsl r0, r0, #3\n" /* 清除bit31 bit30 bit29 */
        "    lsr r0, r0, #3\n"
        "    cmp r0, #0\n"
        "    blt .LDoHardware_Check\n" /* 检查bit0-1是否为0-3（隐含条件，bit2-bit29为0），若未设置则进行硬件检查 */
        "    mov r1, #3\n"
        "    cmp r0, r1\n"
        "    bgt .LDoHardware_Check\n"
        "    b .LCheckReverseSet\n"
        /* 未存入检查结果，进行硬件检查，并写入bit31标志位，合并检查结果，并存入内存 */
        ".LDoHardware_Check:\n"
        "    b .LEEPROM_SRAM\n" /* b @@EEPROMOnly ;b @@SRAMOnly     选择仅eeprom、仅sram或eeprom、sram兼容 */
        ".LEEPROMOnly:\n"
        "    mov r0, #1\n"
        "    b .LStoreResult\n"
        ".LSRAMOnly:\n"
        "    mov r0, #2\n"
        "    b .LStoreResult\n"
        ".LEEPROM_SRAM:\n"
        "    bl SaveHardware_Check\n"
        ".LStoreResult:\n"
        "    mov r1, #1\n"
        "    lsl r1, r1, #31\n"
        "    add r0, r0, r1\n"
        "    str r0, [r2]\n"

        /* bit29 bit30 设定为存档是否反转的标志位，0为未定义，1为不反转，2为反转，3暂保留。 */
        ".LCheckReverseSet:\n"
        "    ldr r2, =HardwareSaveFlag\n"
        "    ldr r0, [r2]\n"
        "    lsl r1, r0, #1\n"
        "    lsr r1, r1, #30\n"
        "    cmp r1, #0\n"
        "    bne .LGoReadWrite\n"
        ".LDoReverseCheck:\n"
        "    b .LReverseCheck\n" /* b @@FixedNoReverse  ;b @@FixedReverse ;b @@ReverseCheck 选择固定不反转、固定反转或检查是否需要反转 */
        ".LFixedNoReverse:\n"
        "    mov r0, #1\n"
        "    b .LStoreResult2\n"
        ".LFixedReverse:\n"
        "    mov r0, #2\n"
        "    b .LStoreResult2\n"
        ".LReverseCheck:\n"
        "    bl SaveReverse_Check\n"
        ".LStoreResult2:\n"
        "    ldr r1, [r2]\n"
        "    lsl r0, r0, #29\n"
        "    add r0, r0, r1\n"
        "    str r0, [r2]\n"
        /* 已存入检查结果，直接从内存读取数据 */
        ".LGoReadWrite:\n"
        "    b .LCheckResult\n"
        "    .pool\n"

        /* 判断读取或写入情况，及硬件对应的存档类别 */
        ".LCheckResult:\n"
        "    ldr r2, =HardwareSaveFlag\n"
        "    ldr r0, [r2]\n"
        "    lsl r0, r0, #30\n"
        "    lsr r0, r0, #30\n" /* 获取存档硬件标记 */
        "    pop {r1}\n"
        "    lsl r1, r1, #0x1F\n"
        "    lsr r1, r1, #0x1F\n" /* 获取读写标记 */
        "    cmp r1, #0\n" /* 确认0-读取或1-写入存档 */
        "    bne .LSaveWrite\n"
        /* 读取存档 */
        ".LSaveRead:\n"
        "    cmp r0, #1\n"
        "    beq .LSaveType_EEPROMRead\n"
        "    cmp r0, #3\n"
        "    beq .LSaveType_EEPROMRead\n"
        "    b .LSaveType_SRAMRead\n"
        /* 写入存档 */
        ".LSaveWrite:\n"
        "    cmp r0, #1\n"
        "    beq .LSaveType_EEPROMWrite\n"
        "    cmp r0, #3\n"
        "    beq .LSaveType_EEPROMWrite\n"
        "    b .LSaveType_SRAMWrite\n"

        /* 读取EEPROM */
        ".LSaveType_EEPROMRead:\n"
        "    pop {r0-r2}\n"
        "    push {r1}\n"
        "    bl EEPROMRead_hack\n"
        "    pop {r1}\n"
        "    bl Reverse_8Bytes\n"
        "    b .LEnd_Save_Fix\n"
        /* 写入EEPROM */
        ".LSaveType_EEPROMWrite:\n"
        "    pop {r0-r2}\n"
        "    push {r1}\n"
        "    bl Reverse_8Bytes\n"
        "    bl EEPROMWrite_hack\n"
        "    pop {r1}\n"
        "    bl Reverse_8Bytes\n"
        "    b .LEnd_Save_Fix\n"
        /* 读取SRAM */
        ".LSaveType_SRAMRead:\n"
        "    pop {r0-r2}\n"
        "    push {r1}\n"
        "    bl SRAMRead_hack\n"
        "    pop {r1}\n"
        "    bl Reverse_8Bytes\n"
        "    b .LEnd_Save_Fix\n"
        /* 写入SRAM */
        ".LSaveType_SRAMWrite:\n"
        "    pop {r0-r2}\n"
        "    push {r1}\n"
        "    bl Reverse_8Bytes\n"
        "    bl SRAMWrite_hack\n"
        "    pop {r1}\n"
        "    bl Reverse_8Bytes\n"
        "    b .LEnd_Save_Fix\n"

        ".LEnd_Save_Fix:\n"
        "    pop {r1}\n"
        "    bx r1\n"
        "    .pool\n"
    );
}

/* 此处代码用于硬件检查，先检查SRAM，后检查EEPROM */
/* 检查思路为： */
/* 1、先从存档内读取初始字节，进行备份 */
/* 2、准备用于写入存档的检测数据，与备份数据进行对比，若相同，则更换检测数据 */
/* 3、将检测数据写入存档，并立即读取新数据 */
/* 4、对比检测数据与读取的新数据，若相同则硬件检查通过记录标志位，若不同则结束该硬件检查 */
/* 硬件检查标志位为：bit0(1-haveEEPROM),bit1(1-haveSRAM) */
/* 0b00(0x0):NoSaveHardware 0b01(0x1):HaveEEPROM */
/* 0b10(0x2):HaveSRAM       0b11(0x3):HaveEEPROM_SRAM */
/* SRAM检查为在0x0E000000地址上读写单字节数据进行比对 */
/* EEPROM检查为调用EEPROM读写函数得到8字节数据进行比对（有待简化） */
NAKED u32 SaveHardware_Check(void)
{
    asm(
        "    push {r2-r4, lr}\n"
        "    mov r4, #0b00\n"

        /* EEPROM硬件检查 */
        ".LEEPROM_check:\n"
        "    sub sp, #0x10\n"
        ".LBackUpEEPROM:\n"
        "    mov r0, #0\n"
        "    add r1, sp, #8\n"
        "    bl EEPROMRead_hack\n"
        "    ldr r0, [sp, #0x8]\n" /* 检查备份的8字节是否与校验8字节相同 */
        "    ldr r1, =Strings_For_EEPROM_check\n"
        "    ldr r1, [r1]\n"
        "    cmp r0, r1\n"
        "    bne .LUseStrings1\n"
        "    ldr r0, [sp, #0xC]\n"
        "    ldr r1, =(Strings_For_EEPROM_check+4)\n"
        "    ldr r1, [r1]\n"
        "    cmp r0, r1\n"
        "    beq .LUseStrings2\n"
        ".LUseStrings1:\n"
        "    ldr r1, =Strings_For_EEPROM_check\n"
        "    b .LTestWriteEEPROM\n"
        ".LUseStrings2:\n"
        "    ldr r1, =(Strings_For_EEPROM_check+8)\n"
        ".LTestWriteEEPROM:\n"
        "    push {r1}\n" /* 暂存用于校验的字符地址 */
        "    mov r0, #0\n"
        "    mov r2, #1\n"
        "    bl EEPROMWrite_hack\n" /* 写入校验8字节 */
        "    mov r0, #0\n"
        "    add r1, sp, #4\n"
        "    bl EEPROMRead_hack\n" /* 读取8字节 */
        "    pop {r1}\n"
        "    ldr r1, [r1]\n"
        "    ldr r0, [sp]\n"
        "    cmp r0, r1\n" /* 对比字节 */
        "    bne .LTestEEPROMEnd\n"
        ".LHaveEEPROM:\n"
        "    mov r0, #0\n"
        "    add r1, sp, #8\n"
        "    mov r2, #1\n"
        "    bl EEPROMWrite_hack\n" /* 还原备份字节 */
        "    add r4, #0b01\n"
        ".LTestEEPROMEnd:\n"
        "    add sp, #0x10\n"
        "    b .LSRAM_check\n"

        /* SRAM硬件检查 */
        ".LSRAM_check:\n"
        "    mov r1, #0xE0\n"
        "    lsl r1, r1, #0x14\n" /* SRAM存档地址 */
        ".LBackUpSRAM:\n"
        "    ldrb r3, [r1]\n" /* 备份该地址上第一个字节 */
        "    mov r0, #0x55\n"
        "    cmp r0, r3\n"
        "    bne .LTestWriteSRAM\n"
        "    mov r0, #0xAA\n"
        ".LTestWriteSRAM:\n"
        "    strb r0, [r1]\n"
        "    ldrb r2, [r1]\n"
        "    cmp r2, r0\n"
        "    bne .LTestSRAMEnd\n" /* sram异常 */
        ".LHaveSRAM:\n"
        "    strb r3, [r1]\n" /* sram正常，将备份的原字节还原 */
        "    add r4, #0b10\n" /* 记录SRAM标记 */
        ".LTestSRAMEnd:\n"
        "    b .LEnd_SaveHardware_Check\n"

        ".LEnd_SaveHardware_Check:\n"
        "    add r0, r4, #0\n"
        "    pop {r2-r4}\n"
        "    pop {r1}\n"
        "    bx r1\n"
        "    .pool\n"
    );
}

asm(
    "    .balign 4\n"
    "Strings_For_EEPROM_check:\n"
    "    .byte 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07\n"
    "    .byte 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09, 0x08\n"
);

NAKED u32 SaveReverse_Check(void)
{
    asm(
        "    push {r2-r4, lr}\n"
        "    sub sp, #0x10\n"
        "    ldr r2, =HardwareSaveFlag\n"
        "    ldr r0, [r2]\n"
        "    lsl r0, r0, #30\n"
        "    lsr r0, r0, #30\n" /* 获取存档硬件标记 */
        "    cmp r0, #1\n"
        "    beq .LEEPROM_ReverseCheck\n"
        "    cmp r0, #3\n"
        "    beq .LEEPROM_ReverseCheck\n"
        "    b .LSRAM_ReverseCheck\n"

        ".LEEPROM_ReverseCheck:\n"
        "    mov r0, #0\n"
        "    add r1, sp, #8\n"
        "    bl EEPROMRead_hack\n"
        "    b .LTryNormalCheck\n"
        ".LSRAM_ReverseCheck:\n"
        "    mov r0, #0\n"
        "    add r1, sp, #8\n"
        "    bl SRAMRead_hack\n"
        "    b .LTryNormalCheck\n"

        ".LTryNormalCheck:\n"
        "    ldr r0, [sp, #8]\n"
        "    ldr r1, =EEPROM_GameString_BE\n"
        "    ldr r1, [r1]\n"
        "    cmp r0, r1\n"
        "    bne .LTryReverseCheck\n"
        ".LThisGameOnlyCheckFirst4BytesBE:\n"
        "    mov r0, #0\n"
        "    str r0, [sp, #0xC]\n"
        ".LContinueOriginBE:\n"
        "    ldr r0, [sp, #0xC]\n"
        "    ldr r1, =(EEPROM_GameString_BE+4)\n"
        "    ldr r1, [r1]\n"
        "    cmp r0, r1\n"
        "    bne .LTryReverseCheck\n"
        ".LNoReverse:\n"
        "    mov r0, #1\n"
        "    b .LEnd_SaveReverse_Check\n"

        ".LTryReverseCheck:\n"
        ".LThisGameOnlyCheckLast4BytesLE:\n"
        "    mov r0, #0\n"
        "    str r0, [sp, #0x8]\n"
        ".LContinueOriginLE:\n"
        "    ldr r0, [sp, #8]\n"
        "    ldr r1, =EEPROM_GameString_LE\n"
        "    ldr r1, [r1]\n"
        "    cmp r0, r1\n"
        "    bne .LNoData\n"
        "    ldr r0, [sp, #0xC]\n"
        "    ldr r1, =(EEPROM_GameString_LE+4)\n"
        "    ldr r1, [r1]\n"
        "    cmp r0, r1\n"
        "    bne .LNoData\n"
        ".LNeedReverse:\n"
        "    mov r0, #2\n"
        "    b .LEnd_SaveReverse_Check\n"
        ".LNoData:\n"
        "    mov r0, #0\n"
        "    b .LEnd_SaveReverse_Check\n"

        ".LEnd_SaveReverse_Check:\n"
        "    add sp, #0x10\n"
        "    pop {r2-r4}\n"
        "    pop {pc}\n"
        "    .pool\n"
    );
}

asm(
    "    .balign 4\n"
    "EEPROM_GameString_BE:\n"
    "    .ascii \"INTI\"\n"
    "    .byte 0x00, 0x00, 0x00, 0x00\n"
);

asm(
    "    .balign 4\n"
    "EEPROM_GameString_LE:\n"
    "    .byte 0x00, 0x00, 0x00, 0x00\n"
    "    .ascii \"ITNI\"\n"
);

/* 输入参数r1 内存地址 */
NAKED void Reverse_8Bytes(void)
{
    asm(
        "    push {r0-r2, lr}\n"
        "    ldr r2, =HardwareSaveFlag\n"
        "    ldr r0, [r2]\n"
        "    lsl r2, r0, #1\n"
        "    lsr r2, r2, #30\n" /* 获取反转标记 */
        "    cmp r2, #2\n"
        "    bne .LEnd_Reverse_8Bytes\n"
        ".LReverse:\n"
        "    add r2, r1, #0\n"
        "    ldrb r0, [r2, #0]\n"
        "    ldrb r1, [r2, #7]\n"
        "    strb r0, [r2, #7]\n"
        "    strb r1, [r2, #0]\n"

        "    ldrb r0, [r2, #1]\n"
        "    ldrb r1, [r2, #6]\n"
        "    strb r0, [r2, #6]\n"
        "    strb r1, [r2, #1]\n"

        "    ldrb r0, [r2, #2]\n"
        "    ldrb r1, [r2, #5]\n"
        "    strb r0, [r2, #5]\n"
        "    strb r1, [r2, #2]\n"

        "    ldrb r0, [r2, #3]\n"
        "    ldrb r1, [r2, #4]\n"
        "    strb r0, [r2, #4]\n"
        "    strb r1, [r2, #3]\n"
        ".LEnd_Reverse_8Bytes:\n"
        "    pop {r0-r2}\n"
        "    pop {pc}\n"
        "    .pool\n"
    );
}

NAKED void DMA3Transfer_copy(const void *src, void *dest, u16 count)
{
    asm(
        "    push {r4, r5, r6, lr}\n"
        "    lsl r2, r2, #0x10\n"
        "    lsr r2, r2, #0x10\n"
        "    ldr r4, =0x04000208\n"
        "    ldrh r3, [r4]\n"
        "    add r6, r3, #0\n"
        "    mov r3, #0\n"
        "    strh r3, [r4]\n"
        "    ldr r5, =0x04000204\n"
        "    ldrh r4, [r5]\n"
        "    ldr r3, =0xF8FF\n"
        "    and r4, r3\n"
        "    ldr r3, =gEEPROMConfig\n"
        "    ldr r3, [r3]\n"
        "    ldrh r3, [r3, #6]\n"
        "    orr r4, r3\n"
        "    strh r4, [r5]\n"
        "    ldr r3, =0x040000D4\n"
        "    str r0, [r3]\n"
        "    ldr r0, =0x040000D8\n"
        "    str r1, [r0]\n"
        "    ldr r1, =0x040000DC\n"
        "    mov r0, #0x80\n"
        "    lsl r0, r0, #0x18\n"
        "    orr r2, r0\n"
        "    str r2, [r1]\n"
        "    add r1, #2\n"
        "    mov r2, #0x80\n"
        "    lsl r2, r2, #8\n"
        "    add r0, r2, #0\n"
        "    ldrh r1, [r1]\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    beq .LEnd_DMA3Transfer_copy\n"
        "    ldr r2, =0x040000DE\n"
        "    mov r0, #0x80\n"
        "    lsl r0, r0, #8\n"
        "    add r1, r0, #0\n"
        ".LLoop1_DMA3Transfer_copy:\n"
        "    ldrh r0, [r2]\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    bne .LLoop1_DMA3Transfer_copy\n"
        ".LEnd_DMA3Transfer_copy:\n"
        "    ldr r0, =0x04000208\n"
        "    strh r6, [r0]\n"
        "    pop {r4, r5, r6}\n"
        "    pop {r0}\n"
        "    bx r0\n"
        "    .pool\n"
    );
}

/* u16 address, u16* data */
NAKED u16 EEPROMRead_hack(u16 address, u16 *data)
{
    asm(
        "    push {r4, r5, r6, lr}\n"
        "    sub sp, #0x88\n" /* u16 buffer[0x44] */
        "    add r5, r1, #0\n" /* r5=data */
        "    lsl r0, r0, #0x10\n"
        "    lsr r3, r0, #0x10\n" /* r3=address */
        "    ldr r0, =gEEPROMConfig\n"
        "    ldr r0, [r0]\n"
        "    ldrh r0, [r0, #4]\n" /* r0=gEEPROMConfig->size */
        "    cmp r3, r0\n"
        "    bcc .LInRange_EEPROMRead_hack\n" /* if (address >= gEEPROMConfig->size) */
        "    ldr r0, =0x80FF\n" /* return EEPROM_OUT_OF_RANGE; */
        "    b .LEnd_EEPROMRead_hack\n"
        "    .pool\n"
        ".LInRange_EEPROMRead_hack:\n"
        "    ldr r1, =gEEPROMConfig\n"
        "    ldr r0, [r1]\n"
        "    ldrb r0, [r0, #8]\n"
        "    lsl r0, r0, #1\n" /* r0=(gEEPROMConfig->address_width << 1) */
        "    mov r4, sp\n" /* r4=&buffer */
        "    add r2, r0, r4\n" /* r2=u16 ptr */
        "    add r2, #2\n" /* r2=(gEEPROMConfig->address_width << 1)+&buffer+2 */
        "    mov r0, #0\n"
        "    strh r0, [r2, #2]\n" /* ptr[1]=0 */
        "    strh r0, [r2]\n" /* ptr[0]=0 */
        "    mov r4, #0\n" /* r4=t1=0 */
        "    ldr r0, [r1]\n"
        "    ldrb r0, [r0, #8]\n" /* r0=gEEPROMConfig->address_width */
        "    cmp r4, r0\n"
        "    bcs .LBatch1_EEPROMRead_hack\n" /* for (t1 = 0; t1 < gEEPROMConfig->address_width; t1++) */
        "    mov r6, #1\n"
        ".LLoop1_EEPROMRead_hack:\n"
        "    add r0, r3, #0\n" /* r0=address */
        "    and r0, r6\n"
        "    strh r0, [r2]\n" /* ptr[0]=1 & address */
        "    sub r2, #2\n" /* r2=ptr-2 */
        "    lsr r3, r3, #1\n" /* r3=address/2 */
        "    add r0, r4, #1\n"
        "    lsl r0, r0, #0x18\n"
        "    lsr r4, r0, #0x18\n" /* r4=t1++ */
        "    ldr r0, [r1]\n"
        "    ldrb r0, [r0, #8]\n" /* r0=gEEPROMConfig->address_width */
        "    cmp r4, r0\n" /* for (t1 = 0; t1 < gEEPROMConfig->address_width; t1++) */
        "    bcc .LLoop1_EEPROMRead_hack\n"
        ".LBatch1_EEPROMRead_hack:\n"
        "    mov r0, #1\n"
        "    strh r0, [r2]\n" /* ptr[0]=1 */
        "    sub r2, #2\n" /* r2=ptr-2 */
        "    strh r0, [r2]\n" /* ptr[0]=1 */
        "    ldr r4, =EEPROM_SaveAddress\n"
        "    ldr r0, =gEEPROMConfig\n"
        "    ldr r0, [r0]\n"
        "    ldrb r2, [r0, #8]\n"
        "    add r2, #3\n" /* r2=gEEPROMConfig->address_width + 3 */
        "    mov r0, sp\n" /* r0=&buffer */
        "    add r1, r4, #0\n" /* r1=0x0DFFFF00 */
        "    bl DMA3Transfer_copy\n" /* DMA3Transfer(buffer, (u16*)0xdffff00, gEEPROMConfig->address_width + 3) */
        "    add r0, r4, #0\n" /* r0=0x0DFFFF00 */
        "    mov r1, sp\n" /* r1=&buffer */
        "    mov r2, #0x44\n" /* r2=0x44 */
        "    bl DMA3Transfer_copy\n" /* DMA3Transfer((u16*)0xdffff00, buffer, 0x44) */
        "    add r2, sp, #8\n" /* r2=u16* ptr=&buffer+2*4 */
        "    add r5, #6\n" /* r5=u16 data+2*3 */
        "    mov r4, #0\n" /* r4=t1=0 */
        "    mov r6, #1\n"
        ".LLoop2_EEPROMRead_hack:\n"
        "    mov r1, #0\n"
        "    mov r3, #0\n"
        ".LLoop3_EEPROMRead_hack:\n"
        "    lsl r1, r1, #0x11\n"
        "    ldrh r0, [r2]\n"
        "    and r0, r6\n"
        "    lsr r1, r1, #0x10\n"
        "    orr r1, r0\n"
        "    add r2, #2\n"
        "    add r0, r3, #1\n"
        "    lsl r0, r0, #0x18\n"
        "    lsr r3, r0, #0x18\n"
        "    cmp r3, #0xf\n"
        "    bls .LLoop3_EEPROMRead_hack\n"
        "    strh r1, [r5]\n"
        "    sub r5, #2\n"
        "    add r0, r4, #1\n"
        "    lsl r0, r0, #0x18\n"
        "    lsr r4, r0, #0x18\n"
        "    cmp r4, #3\n"
        "    bls .LLoop2_EEPROMRead_hack\n"
        "    mov r0, #0\n"
        ".LEnd_EEPROMRead_hack:\n"
        "    add sp, #0x88\n"
        "    pop {r4, r5, r6}\n"
        "    pop {r1}\n"
        "    bx r1\n"
        "    .pool\n"
    );
}

NAKED u16 EEPROMWrite_hack(u16 address, const u16 *data, u8 wait)
{
    asm(
        "    push {r4, r5, r6, r7, lr}\n"
        "    mov r7, r8\n"
        "    push {r7}\n"
        "    sub sp, #0xb0\n"
        "    add r6, r1, #0\n"
        "    lsl r0, r0, #0x10\n"
        "    lsr r5, r0, #0x10\n"
        "    lsl r2, r2, #0x18\n"
        "    lsr r2, r2, #0x18\n"
        "    mov r8, r2\n"
        "    ldr r0, =gEEPROMConfig\n"
        "    ldr r0, [r0]\n"
        "    ldrh r0, [r0, #4]\n"
        "    cmp r5, r0\n"
        "    bcc .LInRange_EEPROMWrite_hack\n"
        "    ldr r0, =0x80FF\n"
        "    b .LEnd1\n"
        "    .pool\n"
        ".LInRange_EEPROMWrite_hack:\n"
        "    ldr r0, =gEEPROMConfig\n"
        "    ldr r0, [r0]\n"
        "    ldrb r0, [r0, #8]\n"
        "    lsl r0, r0, #1\n"
        "    mov r1, sp\n"
        "    add r3, r0, r1\n"
        "    add r3, #0x84\n"
        "    mov r0, #0\n"
        "    strh r0, [r3]\n"
        "    sub r3, #2\n"
        "    mov r4, #0\n"
        "    mov r7, #1\n"
        ".LLoop1_EEPROMWrite_hack:\n"
        "    ldrh r2, [r6]\n"
        "    add r6, #2\n"
        "    mov r1, #0\n"
        ".LLoop2_EEPROMWrite_hack:\n"
        "    add r0, r2, #0\n"
        "    and r0, r7\n"
        "    strh r0, [r3]\n"
        "    sub r3, #2\n"
        "    lsr r2, r2, #1\n"
        "    add r0, r1, #1\n"
        "    lsl r0, r0, #0x18\n"
        "    lsr r1, r0, #0x18\n"
        "    cmp r1, #0xf\n"
        "    bls .LLoop2_EEPROMWrite_hack\n"
        "    add r0, r4, #1\n"
        "    lsl r0, r0, #0x18\n"
        "    lsr r4, r0, #0x18\n"
        "    cmp r4, #3\n"
        "    bls .LLoop1_EEPROMWrite_hack\n"
        "    mov r4, #0\n"
        "    ldr r0, =gEEPROMConfig\n"
        "    add r1, r0, #0\n"
        "    ldr r0, [r0]\n"
        "    ldrb r0, [r0, #8]\n"
        "    cmp r4, r0\n"
        "    bcs .LBatch1_EEPROMWrite_hack\n"
        "    mov r2, #1\n"
        ".LLoop3_EEPROMWrite_hack:\n"
        "    add r0, r5, #0\n"
        "    and r0, r2\n"
        "    strh r0, [r3]\n"
        "    sub r3, #2\n"
        "    lsr r5, r5, #1\n"
        "    add r0, r4, #1\n"
        "    lsl r0, r0, #0x18\n"
        "    lsr r4, r0, #0x18\n"
        "    ldr r0, [r1]\n"
        "    ldrb r0, [r0, #8]\n"
        "    cmp r4, r0\n"
        "    bcc .LLoop3_EEPROMWrite_hack\n"
        ".LBatch1_EEPROMWrite_hack:\n"
        "    mov r0, #0\n"
        "    strh r0, [r3]\n"
        "    sub r3, #2\n"
        "    mov r6, #1\n"
        "    strh r6, [r3]\n"
        "    ldr r4, =EEPROM_SaveAddress\n"
        "    ldr r0, =gEEPROMConfig\n"
        "    ldr r0, [r0]\n"
        "    ldrb r2, [r0, #8]\n"
        "    add r2, #0x43\n"
        "    mov r0, sp\n"
        "    add r1, r4, #0\n"
        "    bl DMA3Transfer_copy\n"
        "    mov r5, #0\n"
        "    add r2, sp, #0xa4\n"
        "    strh r5, [r2]\n"
        "    mov r1, sp\n"
        "    add r1, #0xa6\n"
        "    ldr r0, =0x04000006\n"
        "    ldrh r0, [r0]\n"
        "    strh r0, [r1]\n"
        "    add r0, sp, #0xac\n"
        "    str r5, [r0]\n"
        "    ldrh r0, [r2]\n"
        "    cmp r0, #0\n"
        "    bne .LBatch2\n"
        "    ldrh r0, [r4]\n"
        "    and r0, r6\n"
        "    cmp r0, #0\n"
        "    beq .LBatch2\n"
        "    ldrh r0, [r2]\n"
        "    add r0, #1\n"
        "    strh r0, [r2]\n"
        "    mov r0, r8\n"
        "    cmp r0, #0\n"
        "    beq .LEnd2\n"
        ".LBatch2:\n"
        "    add r3, sp, #0xa8\n"
        "    ldr r0, =0x04000006\n"
        "    ldrh r0, [r0]\n"
        "    strh r0, [r3]\n"
        "    mov r4, sp\n"
        "    add r4, #0xa6\n"
        "    ldrh r1, [r3]\n"
        "    ldrh r0, [r4]\n"
        "    cmp r1, r0\n"
        "    beq .LBatch3\n"
        "    ldrh r1, [r3]\n"
        "    ldrh r0, [r4]\n"
        "    cmp r1, r0\n"
        "    bls .LBatch4\n"
        "    add r2, sp, #0xac\n"
        "    ldrh r1, [r3]\n"
        "    ldrh r0, [r4]\n"
        "    sub r1, r1, r0\n"
        "    ldr r0, [r2]\n"
        "    add r1, r1, r0\n"
        "    str r1, [r2]\n"
        "    b .LBatch5\n"
        "    .pool\n"
        ".LBatch4:\n"
        "    add r2, sp, #0xac\n"
        "    add r0, sp, #0xa8\n"
        "    ldrh r0, [r0]\n"
        "    add r0, #0xe4\n"
        "    mov r1, sp\n"
        "    add r1, #0xa6\n"
        "    ldrh r1, [r1]\n"
        "    sub r0, r0, r1\n"
        "    ldr r1, [r2]\n"
        "    add r0, r0, r1\n"
        "    str r0, [r2]\n"
        ".LBatch5:\n"
        "    add r0, sp, #0xac\n"
        "    ldr r0, [r0]\n"
        "    cmp r0, #0x88\n"
        "    bls .LBatch6\n"
        "    add r0, sp, #0xa4\n"
        "    ldrh r0, [r0]\n"
        "    cmp r0, #0\n"
        "    bne .LEnd2\n"
        "    ldr r0, =EEPROM_SaveAddress\n"
        "    ldrh r0, [r0]\n"
        "    mov r1, #1\n"
        "    and r0, r1\n"
        "    cmp r0, #0\n"
        "    bne .LEnd2\n"
        "    ldr r5, =0xC001\n"
        "    b .LEnd2\n"
        "    .pool\n"
        ".LBatch6:\n"
        "    mov r0, sp\n"
        "    add r0, #0xa6\n"
        "    add r1, sp, #0xa8\n"
        "    ldrh r1, [r1]\n"
        "    strh r1, [r0]\n"
        ".LBatch3:\n"
        "    add r2, sp, #0xa4\n"
        "    ldrh r0, [r2]\n"
        "    cmp r0, #0\n"
        "    bne .LBatch2\n"
        "    ldr r0, =EEPROM_SaveAddress\n"
        "    mov r1, #1\n"
        "    ldrh r0, [r0]\n"
        "    and r1, r0\n"
        "    cmp r1, #0\n"
        "    beq .LBatch2\n"
        "    ldrh r0, [r2]\n"
        "    add r0, #1\n"
        "    strh r0, [r2]\n"
        "    mov r1, r8\n"
        "    cmp r1, #0\n"
        "    bne .LBatch2\n"
        ".LEnd2:\n"
        "    add r0, r5, #0\n"
        ".LEnd1:\n"
        "    add sp, #0xb0\n"
        "    pop {r3}\n"
        "    mov r8, r3\n"
        "    pop {r4, r5, r6, r7}\n"
        "    pop {r1}\n"
        "    bx r1\n"
        "    .pool\n"
    );
}

NAKED u16 SRAMRead_hack(u16 address, u16 *data)
{
    asm(
        "    push {lr}\n"
        "    lsl r0, r0, #0x10\n"
        "    add r2, r1, #0\n"
        "    lsr r0, r0, #0xD\n"
        "    mov r1, #0xE0\n"
        "    lsl r1, r1, #0x14\n"
        "    add r1, r0, r1\n"
        "    mov r3, #0\n"
        ".LLoop1_SRAMRead_hack:\n"
        "    ldrb r0, [r1, #0]\n"
        "    strb r0, [r2, #0]\n"
        "    add r3, #1\n"
        "    add r2, #1\n"
        "    add r1, #1\n"
        "    cmp r3, #7\n"
        "    bls .LLoop1_SRAMRead_hack\n"
        "    mov r0, #0\n"
        "    pop {r1}\n"
        "    bx r1\n"
    );
}

NAKED u16 SRAMWrite_hack(u16 address, const u16 *data)
{
    asm(
        "    push {lr}\n"
        "    lsl r0, r0, #0x10\n"
        "    add r2, r1, #0\n"
        "    lsr r0, r0, #0xD\n"
        "    mov r1, #0xE0\n"
        "    lsl r1, r1, #0x14\n"
        "    add r1, r0, r1\n"
        "    mov r3, #0\n"
        ".LLoop1_SRAMWrite_hack:\n"
        "    ldrb r0, [r2, #0]\n"
        "    strb r0, [r1, #0]\n"
        "    add r3, #1\n"
        "    add r2, #1\n"
        "    add r1, #1\n"
        "    cmp r3, #7\n"
        "    bls .LLoop1_SRAMWrite_hack\n"
        "    mov r0, #0\n"
        "    pop {r1}\n"
        "    bx r1\n"
    );
}
