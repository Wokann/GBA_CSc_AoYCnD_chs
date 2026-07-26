import binascii
import xlwings as xw
import xlsxwriter
import re
import win32com.client
import os
import psutil


def 读取初始码表文件(文件路径):
    码表字典= {}
    with open(文件路径, "r", encoding="utf8") as 文本码表:
         码表内容 = 文本码表.read()
    for  行 in 码表内容.splitlines():
         码值, 等号, 文字 = 行.partition('=')
         码表字典[码值] = 文字
    return 码表字典

def  读取指针列表(文件路径):
     指针=''
     指针列表= [] 
     i=0
     with open(文件路径, "rb") as ROM:
          指针开始地址=0x4990C8#48F1A0#4990C8#49C674#49CDE4
          指针结束地址=0x49BB68#48F2DC#49BB68#49CC04#49F96C
          ROM.seek(指针开始地址)
          二进制数据=ROM.read(指针结束地址-指针开始地址)
          指针列表数据=binascii.hexlify(二进制数据).decode().upper()
          while     i < len(指针列表数据):
                    四字节=指针列表数据[i+6:i+8]+指针列表数据[i+4:i+6]+指针列表数据[i+2:i+4]+指针列表数据[i:i+2]
                    i+=8
                    指针列表.append(四字节)
          return    指针列表



def 读取字节(N,ROM):
     缓存字节=''
     while     N>0:
               读取字节=format(ROM.read(1)[0], '02x').upper()
               缓存字节+=读取字节
               N-=1
     读取字节=缓存字节
     return 读取字节


def 读取文本(文件路径,STR指针):
     初始文本=''
     文本开始地址 = int(STR指针[1:8], 16) - 0x08000000
     with open(文件路径, "rb") as ROM:
          ROM.seek(文本开始地址)
          while     True:
                    双字节=读取字节(2,ROM)
                    if   双字节 in 码表字典:
                         初始文本 += 码表字典[双字节]  
                    elif 双字节[2:4] =='80':
                         break
                    elif 双字节[2:4] =='C0':
                         初始文本 += f"{{{双字节}}}"
                         break
                    else :
                         初始文本 += f"{{{双字节}}}"
                         print(STR指针)
                         print(双字节)
                         break

     return    初始文本

def 关闭Excel进程():
    # 遍历所有进程
    for proc in psutil.process_iter():
        try:
            # 检查进程名是否为 Excel
            if "EXCEL" in proc.name():
                print(f"发现 Excel 进程，PID: {proc.pid}，尝试关闭...")
                proc.terminate()  # 终止进程
                print("Excel 进程已关闭。")
        except (psutil.NoSuchProcess, psutil.AccessDenied, psutil.ZombieProcess):
            pass


def 建立EXCEL文件():
#建立EXCEL文件
    工作簿=xlsxwriter.Workbook(文件路径)
    工作表=工作簿.add_worksheet()
    黄色=工作簿.add_format({'font_color': 'yellow'})
    红色=工作簿.add_format({'font_color': 'red'})
    绿色=工作簿.add_format({'font_color': 'green'})
    灰色=工作簿.add_format({'font_color': 'grey'})
    黑色=工作簿.add_format({'font_color': 'black'})
    紫色=工作簿.add_format({'font_color': 'purple'})
    默认=工作簿.add_format({'font_color': 'black','text_wrap': True})
    蓝色=工作簿.add_format({'font_color': 'blue'})
    # 设置每列的宽度，并将text_wrap属性设置为True
    工作表.set_column(0,1,width=64, cell_format=工作簿.add_format({'text_wrap': True}))
    return 工作簿,工作表


文件路径="D:\\Project\\Game_translation\\02_GBA\\Shin-chan\\GBA_CSc_AoYCnD_chs\\charmap - 副本.txt"
码表字典=读取初始码表文件(文件路径)

文件路径="D:\\Project\\Game_translation\\02_GBA\\Shin-chan\\GBA_CSc_AoYCnD_chs\\蜡笔最新汉化.gba" 
指针列表=读取指针列表(文件路径)


文本列表= []
for  STR指针 in 指针列表:
     if STR指针!='00000000':
        初始文本=读取文本(文件路径,STR指针)
     else:
        初始文本=''
     文本列表.append(初始文本)

文件路径="D:\\Project\\Game_translation\\02_GBA\\Shin-chan\\GBA_CSc_AoYCnD_chs\\导出文本.xlsx"
关闭Excel进程()
工作簿,工作表=建立EXCEL文件()
for 行号, STR指针 in enumerate(指针列表):
    工作表.write(行号, 0, STR指针)
for 行号, 文本 in enumerate(文本列表):
    工作表.write(行号, 1, 文本)
工作簿.close()