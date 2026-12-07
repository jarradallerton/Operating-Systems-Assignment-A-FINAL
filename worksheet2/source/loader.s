global loader                   ; the entry symbol for ELF
KERNEL_STACK_SIZE equ 4096      ; size of the kernel stack in bytes
MAGIC_NUMBER equ 0x1BADB002     ; define the magic number constant
FLAGS        equ 0x0            ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER  ; calculate the checksum
                                ; (magic number + checksum + flags should equal 0)
extern sum_of_three             ; the C functions are defined in kmain.c
extern larger_of_two
extern product_of_two
extern kmain

section .text                   ; start of the text (code) section
align 4                         ; the code must be 4 byte aligned
    dd MAGIC_NUMBER             ; write the magic number to the machine code,
    dd FLAGS                    ; the flags,
    dd CHECKSUM                 ; and the checksum
loader:                         ; the loader label (entry point in the linker script)
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; point esp at the top of the kernel stack
    mov eax, 0xCAFEBABE         ; place the number 0xCAFEBABE in the register eax

    push dword 3                ; arg3
    push dword 2                ; arg2
    push dword 1                ; arg1
    call sum_of_three           ; eax = 1 + 2 + 3
    add esp, 12                 ; remove the three arguments from the stack
    mov ebx, eax                ; keep the result in ebx

    push dword 4                ; arg2
    push dword 7                ; arg1
    call larger_of_two          ; eax = larger of 7 and 4
    add esp, 8                  ; remove the two arguments from the stack
    mov ecx, eax                ; keep the result in ecx

    push dword 5                ; arg2
    push dword 6                ; arg1
    call product_of_two         ; eax = 6 * 5
    add esp, 8                  ; remove the two arguments from the stack
    mov edx, eax                ; keep the result in edx
    call kmain			; run the C kernel, which prints to the screen
.loop:
    jmp .loop                   ; loop forever

section .bss
align 4
kernel_stack:                   ; label marks the bottom of the stack memory
    resb KERNEL_STACK_SIZE      ; reserves size for the stack
