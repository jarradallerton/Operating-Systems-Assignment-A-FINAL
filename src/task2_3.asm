%include "asm_io.inc"

segment .data
    start_prompt  db "Enter the start of the range (1-100): ", 0
    end_prompt    db "Enter the end of the range (1-100): ", 0
    error_msg     db "Error: the range must be within 1-100 and start must not be after end", 0

segment .bss
    array    resd 100
    start    resd 1
    end_val  resd 1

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

    ; 2. read the range
    mov  eax, start_prompt
    call print_string
    call read_int
    mov  [start], eax

    mov  eax, end_prompt
    call print_string
    call read_int
    mov  [end_val], eax

    ; 3. check the range
    cmp  dword [start], 1
    jl   bad_range
    cmp  dword [end_val], 100
    jg   bad_range
    mov  eax, [start]
    cmp  eax, [end_val]
    jg   bad_range

    ; 4. sum only the range
    mov  edx, 0
    mov  ebx, [start]
    dec  ebx
sum_loop:
    add  edx, [array + 4*ebx]
    inc  ebx
    cmp  ebx, [end_val]
    jl   sum_loop

    ; 5. print the total
    mov  eax, edx
    call print_int
    call print_nl
    jmp  finish

bad_range:
    ; 6. print the error message and a newline
    mov  eax, error_msg
    call print_string
    call print_nl

finish:
    popa
    mov  eax, 0
    ret
