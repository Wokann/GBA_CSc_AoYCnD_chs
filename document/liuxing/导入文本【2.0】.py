#蜡笔小新，指针导入，码表文字统计
# -*- coding: utf-8 -*-
import xlsxwriter
import openpyxl
from openpyxl.styles import Font
import codecs
import os
import sys
import io
import re
import binascii
from collections import Counter
from itertools import cycle
import pygame
from PIL import Image, ImageOps
pygame.init()


# 获取当前脚本所在的目录
script_dir = os.path.dirname(os.path.abspath(__file__))
# 构造Excel文件的相对路径
excel_file_path = os.path.join(script_dir, '翻译.xlsx')
中文码表=os.path.join(script_dir, '导入码表.txt')
初始文件=os.path.join(script_dir, 'hack.gba')
测试文件=os.path.join(script_dir, '翻译.gba')
字符行列=os.path.join(script_dir, '字符行列.txt')
文本写入地址=0x1070000

def 读取EXCEL():
    指针列表= []
    译文列表= []
    工作簿= openpyxl.load_workbook(excel_file_path)
    工作表 =工作簿.active
    # 遍历每一行，获取第一列和第三列的内容
    for row in 工作表.iter_rows():
        指针 = row[0].value
        译文 = row[2].value
        # 排除指针为 '00000000' 的行
        if 指针 != '00000000':
            指针列表.append(指针)
            译文列表.append(译文)
    工作簿.close()
    return 指针列表,译文列表

def 还原控制符(译文列表):
    for i in range(len(译文列表)):
        if  译文列表[i] is not None:
            译文列表[i] = 译文列表[i].replace('{名词1}', '{E8}')
            译文列表[i] = 译文列表[i].replace('{名词2}', '{E9}')
            译文列表[i] = 译文列表[i].replace('{名词3}', '{EA}')
            译文列表[i] = 译文列表[i].replace('{名词4}', '{EB}')
            译文列表[i] = 译文列表[i].replace('{数值1}', '{EC}')
            译文列表[i] = 译文列表[i].replace('{数值2}', '{ED}')
            译文列表[i] = 译文列表[i].replace('{数值3}', '{EE}')
            译文列表[i] = 译文列表[i].replace('{白}', '{F1}')
            译文列表[i] = 译文列表[i].replace('{红}', '{F2}')
            译文列表[i] = 译文列表[i].replace('{黄}', '{F4}')
            译文列表[i] = 译文列表[i].replace('{绿}', '{F5}')
        else:
            pass
    return 译文列表

def 读取文本码表(中文码表):
    码表字典= {}
    with open(中文码表, "r", encoding="utf-16le") as 文本码表:
         码表内容 = 文本码表.read()
    for  行 in 码表内容.splitlines():
         码值, 等号, 文字 = 行.partition('=')
         码表字典[码值] = 文字
    return 码表字典

def 制作中文码表():
    # 使用 Counter 统计字符出现的次数
    字符次数= Counter( ''.join(char for item in 译文列表 if item for char in item if char != '\n'))
    # 按照字符出现的次数进行排序
    有序字符= sorted(字符次数.items(), key=lambda x: x[1], reverse=True)
    # 提取排好序的字符
    唯一字符= [char for char, _ in 有序字符]
    唯一字符 = list(唯一字符)  # 将集合转换回列表
    with codecs.open(字符行列, "w", encoding="utf-16le") as 文件:
        文件.write("\ufeff")  # 写入BOM
        for 字符 in 唯一字符:
            字符 = ''.join(字符)
            行 = f"{字符}\n"
            文件.write(行)

def 文本转数据(码表字典):
    不在码表中的文字=set()
    文本写入地址列表 = []
    译文指针列表=[]
    保留数据 = False
    十六进制 = ''
    文本写入地址列表.append(hex(文本写入地址))
    反向字典 = {字符: 码值 for 码值, 字符 in 码表字典.items()}
    print(反向字典)
    for 文本 in 译文列表:
        C0=False
        字数统计=0
        if not 文本:  # 如果文本为空或为None
            # 对于空文本，直接加入默认的十六进制数据并计算地址
            十六进制 += '0080'  # 假设空文本对应的十六进制是 '0000' 或其他默认值
            写入地址 = 文本写入地址 + len(十六进制) // 2  # 计算新地址
            文本写入地址列表.append(hex(写入地址))  # 为空文本添加地址
            continue  # 直接跳过空文本的处理，继续处理下一个
        for 文字 in 文本:
            if   文字 == '{':
                 保留数据 = True
                 C0=True
                 continue
            elif 文字 == '}':
                保留数据 = False
                continue
            if  保留数据 == True:
                pass
            else:
                if 文字 in 反向字典:
                    十六进制 += 反向字典[文字]
                    字数统计+=1
                else:
                    不在码表中的文字.add(文字)
                    十六进制 += '0000'
        if  字数统计>14:
            print(文本)
        if C0 == True:
            十六进制 += f'{字数统计:02X}C0'  # 直接拼接十六进制字符
            if len(f'{字数统计:02X}C0') % 2 != 0:
                print(字数统计,'数据非双数',f'{字数统计:02X}C0')
        else:
            十六进制 += f'{字数统计:02X}80'
            if len(f'{字数统计:02X}80') % 2 != 0:
               print(字数统计,'数据非双数',f'{字数统计:02X}C0')
        写入地址 = 文本写入地址+len(十六进制) // 2
        文本写入地址列表.append(hex(写入地址))  # 再将新地址添加到列表
    文本写入地址列表=文本写入地址列表[:-1]
    for k in range(len(文本写入地址列表)):
        元素 = 文本写入地址列表[k]
        映射元素=hex(int(元素, 16)+0x08000000)[2:].zfill(8)
        新元素=映射元素[6:8]+映射元素[4:6]+映射元素[2:4]+映射元素[0:2]
        译文指针列表.append(新元素)
    # 检查非法字符并打印
    非法字符 = []
    for i, char in enumerate(十六进制):
        if char not in '0123456789ABCDEF':
           非法字符.append((i, char))
    # 输出所有非法字符
    if 非法字符:
        for pos, char in 非法字符:
            print(f"非法字符 {char} 在位置 {pos}")
    else:
        print("没有找到非法字符")
    # 确保十六进制字符串的长度是偶数
    if len(十六进制) % 2 != 0:
        print('数据非双数')
    字节数据 =bytes.fromhex(十六进制)
    return 字节数据,译文指针列表,不在码表中的文字

def 写入文本指针():
    with open(初始文件, 'rb+') as 文件:
        测试数据= 文件.read()
    with open(测试文件, 'wb+') as 文件:
        十六进制数据=binascii.hexlify(测试数据).decode().upper()
        十六进制列表=[十六进制数据[i:i+8] for i in range(0, len(十六进制数据), 8)]
        翻转指针列表=[]
        for k in range(len(指针列表)):
            元素 = 指针列表[k]
            新元素=元素[6:8] + 元素[4:6] + 元素[2:4] +  '08'
            翻转指针列表.append(新元素)
        # 使用字典来建立翻转指针到译文指针的映射
        替换字典 = {翻转指针列表[i]: 译文指针列表[i] for i in range(len(翻转指针列表))}
        # 遍历十六进制列表并替换对应的元素
        十六进制列表 = [替换字典.get(item, item) for item in 十六进制列表]
        # 将更新后的十六进制字符串列表转换回字节数据
        指针替换后的数据= binascii.unhexlify(''.join(十六进制列表))
        文件.seek(0x0000)
        文件.write(指针替换后的数据)
        文件.seek(文本写入地址)
        文件.write(字节数据)


指针列表,译文列表= 读取EXCEL()
译文列表=还原控制符(译文列表)
中文字典=读取文本码表(中文码表)
字节数据,译文指针列表,不在码表中的文字=文本转数据(中文字典)
print(不在码表中的文字)
导入结束=写入文本指针()
#制作中文码表()