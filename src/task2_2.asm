%include "asm_io.inc"

segment .bss
    array  resd 100

segment .text
    global asm_main
asm_main:
    pusha

    ; 1. fill the array: element i holds i + 1
    mov  ebx, 0
fill_loop:
    mov  eax, ebx
    add  eax, 1
    mov  [array + 4*ebx], eax
    inc  ebx
    cmp  ebx, 100
    jl   fill_loop

    ; 2. sum the array into EDX
    mov  edx, 0
    mov  ebx, 0
sum_loop:
    add  edx, [array + 4*ebx]
    inc  ebx
    cmp  ebx, 100
    jl   sum_loop

    ; 3. print the total
    mov  eax, edx
    call print_int
    call print_nl

    popa
    mov  eax, 0
    ret
