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

> Explain the stack setup (4096 bytes in .bss, ESP pointed at the top because
> the stack grows down).
> Explain the cdecl call: arguments pushed right to left, `call`, result in
> EAX, `add esp` to remove the arguments.
> Describe your three functions and the values you passed.
> Explain the screenshot: EBX=6, ECX=7, EDX=1e (30 in decimal).

![Register dump showing the three results](screenshots/part1_task2_c_function_results.png)

## Task 3: framebuffer driver

> Explain memory-mapped I/O at 0x000B8000, two bytes per cell, the colour
> byte, and the cursor through ports 0x3D4 and 0x3D5 using outb.
> List your functions (fb_clear, fb_set_colour, fb_write_char,
> fb_write_string, fb_write_int, fb_move, fb_newline, fb_backspace) with one
> line each on how it works.
> Mention wrapping at column 80, clearing at row 25, and how fb_write_int
> handles 0 and negative numbers.
> Note the change from the book: background in the high four bits.

![First character written to cell 0](screenshots/part1_task3_first_character.png)

![Driver demo: numbers, colours, wrapping, cursor move](screenshots/part1_task3_driver_demo.png)
