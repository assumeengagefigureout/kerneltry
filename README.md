# Minimal x86_64 Kernel with Shell

这是一个极简的 x86_64 内核示例，启动后提供一个简单的 shell，可以通过串口与之交互。适合教学和演示用途。

## 目录结构

- `boot.s`：启动汇编代码，设置栈并跳转到 C 入口
- `kernel.c`：内核主程序，包含串口驱动和 shell 实现
- `linker.ld`：链接脚本，定义内存布局
- `Makefile`：编译和运行脚本

## 构建环境

- Arch Linux x86_64
- 需要安装：
  - `x86_64-elf-gcc`
  - `nasm`
  - `grub-mkrescue`
  - `qemu-system-x86_64`
  - `xorriso`
  - `mtools`  

可通过如下命令安装依赖（如未安装）：

```sh
sudo pacman -S qemu grub nasm xorriso mtools
```

## 编译与运行

在项目目录下执行：

```sh
make
make iso
make run
```

- `make`：编译生成 `kernel.bin`
- `make iso`：生成可启动 ISO 镜像 `kernel.iso`
- `make run`：用 QEMU 启动内核，串口输出映射到终端

## 使用 shell

启动后会看到 shell 提示符 `$`，支持如下命令：

- `echo [text]`：回显输入内容
- `help`：显示可用命令
- 其他命令会提示 `Unknown command`


