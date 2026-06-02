; filepath: /home/assumeengage/try/boot.s
BITS 64
section .text
global _start
_start:
    ; 设置栈
    mov rsp, stack_top
    extern kernel_main
    call kernel_main
    hlt

section .bss
    resb 4096
stack_top: