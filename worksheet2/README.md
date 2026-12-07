# Worksheet 2: a tiny operating system

This is a small kernal i made that boots with GRUB, it prints with its own framebuffer drive and it takes keyboard input such as letters, space, enter and backspace this is done through interrupts and it also can run its own Command Terminal

## How to build and run

Tested on csctcloud, from this `worksheet2` folder.

    type make clean in terminal
    type make run-curses in terminal    # boots the kernel in QEMU

To quit the kernal, you have to open a second terminal and run `telnet localhost 20001`, then `quit`.

if you type `make run` the kernal boots without a display and writes a CPU log to `logQ.txt`.
you can stop this one with Ctrl+A then x.

## Files

| File | Purpose |
| --- | --- |
| `source/loader.s` | this contains a Multiboot header, stack setup and it calls into C |
| `source/link.ld` | this contains a Linker script and it loads the kernel at 1 MB |
| `source/kmain.c` | this contains C functions for task 2 and the kernel entry under the file name `kmain` |
| `source/io.s`, `io.h` | this contains `outb` and `inb` port access |
| `drivers/frame_buffer.c`, `.h` | this contains all the Framebuffer driver |
| `drivers/interrupts.c`, `.h` | this contains IDT setup, all the keyboard handling and the input buffer, `getc`, `readline` |
| `drivers/pic.c`, `.h` | this contains PIC remapping |
| `drivers/keyboard.c`, `.h` | this contains the code to turn code into ASCII |
| `source/terminal.c`, `.h` | this contains the Command terminal |
| `iso/boot/grub/menu.lst` | this contains the GRUB menu |

# Part 1

## Task 1: booting the kernel

> The QEMU loaded through make run-cursed acts as the computer then the Bios starts and loads the GRUB from the ISO (stage2_eltorito)
> The GRUB reads the menu.lst file which names the /boot/kernal.elf then proceeds to load that into memory
> the GRUB will only allow a kernal that starts with the multiboot header which are the number -x1BADB002, the flags (0) and the checksum so the three add up to 0 those three are the DD lines in loader.s
> Link.ld sets the entry(loader) then places the kernal at 0x00100000 which is 1mb because the memory below that is used by the bios and GRUB aswell as memory mapped hardware
> geniso then packs the iso folder into a bootable
> then the loader puts 0xCAFEBABE in eax then proceeds to loop forever, then QEMU's -d cpu option logs the registers so finding EAX=cafebabe in logQ.txt proves that it ran
> there was a fix i made with the worksheet where it printers section .text: with a colon. This colon makes a differently named section which means the header is pushed to far into the file once C is linked meaning GRUB wont be able to find it.

![EAX=cafebabe in the QEMU CPU log](screenshots/part1_task1_boot_cafebabe.png)

## Task 2: calling C from assembler

> The C code needs a stack which is done in loader.s. Loader.s reserves 4096 bytes in .bss (kernal_stack) and sets ESP to kernel_stack + kernel_stack_size, at the top becase the stack grows down
> the cdecl: arguements are pushed from right to left, then call pushes the return address and jumps, this results it coming back as EAX and the calller removes the arguements with add esp,12 or add esp, 8
> extern also tells the nasm the function is defined in another file; then the linker joins.
> my functions are sum_of_three(1,2,3), larger_of_two(7,4),product_of_two(6,5)
> each result is then copied out of EAX into EBX,ECX and EDX because the next call will overwrite EAX
> The screenshots show the results
> the c file is complied with -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs, this is because a kernal has no C library


![Register dump showing the three results](screenshots/part1_task2_c_function_results.png)

## Task 3: framebuffer driver

> The screen of my kernal is 80 by 25, memory mapped at 0x000B8000. writing that changes the screen directly
> Each cell in the kernel is two bytes: the ascii character, then a colour byte with a background in the high 4 bits and then the foreground in the low 4. This is from the books example
> The cursor is separate hardware reached through the I/O ports: which send 14 to 0x3D4 then the high byte position 0x3D5, then 15 and the low byte. C cannot run the out instruction, so the outb within the io.s does it for it.
> i used fb_write_cell and fb_move_cursor which i got from the os book and my kernel is built around it
    > fb_clear writes a space to all 2000 cells and homes the cursor.
    > fb_set_colour stores the colours used from then on.
    > fb_write_char writes at (row * 80 + col) * 2, handles \n, wraps at column 80, clears at row 25, then moves the cursor.
    > fb_write_string calls fb_write_char until the 0 byte.
    > fb_write_int prints 0 directly, prints - for negatives, collects digits with % 10 and / 10 into an array and prints them in reverse.
    > fb_move sets the column and row.
> the limitation of this is when the screen fills it clears rather than scrolling.


![First character written to cell 0](screenshots/part1_task3_first_character.png)

![Driver demo: numbers, colours, wrapping, cursor move](screenshots/part1_task3_driver_demo.png)
