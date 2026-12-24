# GBA_CSc_AoYCnD_chs

GBA《蜡笔小新呼风唤雨电影乐园大冒险》汉化工程。

Crayon Shin-chan - Arashi o Yobu Cinemaland no Daibouken! (Japan)

## 准备原版 ROM

将日版原版 ROM 重命名为 `baserom_jp.gba`，放在项目根目录，与 `Makefile` 同级。

原版 SHA-1 应为 `3c2820877f810d1cb4d56a4881b38a457356bdd1`。

## 安装依赖

### Windows（MSYS2 UCRT64）

在 MSYS2 UCRT64 终端执行以下命令。

```sh
pacman -S --needed git make coreutils diffutils \
    mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-arm-none-eabi-binutils \
    mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-libpng mingw-w64-ucrt-x86_64-zlib
```

### WSL（Ubuntu）

```sh
sudo apt update
sudo apt install build-essential git binutils-arm-none-eabi pkg-config libpng-dev zlib1g-dev
```

## 编译并安装 agbcc

在项目根目录执行以下命令。

```sh
git clone https://github.com/pret/agbcc.git ../agbcc
cd ../agbcc
./build.sh
./install.sh ../GBA_CSc_AoYCnD_chs
cd ../GBA_CSc_AoYCnD_chs
```

## 编译汉化版

```sh
make
```

或可以使用多个处理器加快编译速度。

```sh
make -j"$(nproc)"
```

`nproc` 返回当前环境可用的处理器数量，`-j` 指定同时执行的任务数。

生成的 `CSc_AoYCnD_chs.gba` 位于项目根目录。


## 清理

运行 `make clean` 清理构建产物。
