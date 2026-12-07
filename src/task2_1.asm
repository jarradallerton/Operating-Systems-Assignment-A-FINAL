%include "asm_io.inc"

segment .data
    name_prompt   db "Enter your name: ", 0
    count_prompt  db "Enter a number between 51 and 99: ", 0
    welcome_msg   db "Welcome, ", 0
    error_msg     db "Error: the number must be between 51 and 99", 0

segment .bss
    name_buf  resb 32
    count     resd 1

segment .text
    global asm_main
asm_main:
    pusha

    ; 1. print the name prompt
    mov  eax, name_prompt
    call print_string

    ; 2. read the name: EBX is the position in the buffer
    mov  ebx, 0
read_name:
    call read_char
    cmp  al, 10
    je   name_done
    cmp  ebx, 31
    je   read_name
    mov  [name_buf + ebx], al
    inc  ebx
    jmp  read_name
name_done:
    mov  byte [name_buf + ebx], 0

    ; 3. print the count prompt, read the count and store it
    mov  eax, count_prompt
    call print_string
    call read_int
    mov  [count], eax

    ; 4. range check: must be 51 to 99
    cmp  eax, 50
    jle  bad_count
    cmp  eax, 100
    jge  bad_count

    ; 5. print the welcome line count times
    mov  ecx, eax
print_loop:
    mov  eax, welcome_msg
    call print_string
    mov  eax, name_buf
    call print_string
    call print_nl
    loop print_loop
    jmp  finish

bad_count:
    ; 6. print the error text and a newline
    mov  eax, error_msg
    call print_string
    call print_nl

finish:
    popa
    mov  eax, 0
    ret
