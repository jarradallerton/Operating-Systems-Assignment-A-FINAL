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

# Part 2

## Setup: interrupts

> When the key is press the keyboard raises IRQ1 the pic then turns it into interrupt 33 then the cpu looks up entry 33 in the IDT and then moves to the interrupt_handler_33, then that pushes and error code of 0 and 33 which then it jumps to the common handler, which saves that then registers and calles the interrupt_hander again then it acknowledges the PIC then it gets saved and registered and the iret returns it
> The PIC is mapped to start at 32 because by default it interrupts the overlap the cpus own exception numbers from 0 to 31. then IRQ1 becomes 32+1 = 33
> the pic remap covers every line and then interrupts_install_idt uncovers only the keyboard. only interrupt 33 has a handler so when an uncovered timer would arrive with nowhere to and reset the machine
> type.h, pic.h, interrupts.h, interrupt_handlers.s, interrupt_asm.s, hardware_interrupt_enabler, keyboard, most of interrupts.c, and inb. pic.c was not printed; it follows the OS book and the OSDev wiki.
> some fixes where the header named type.h to match the includes -Isource -Idrivers added to CFLAGS; keyboard.c includes keyboard.h; -display curses instead of -curses; port 20001 instead of the out-of-range 75454.

## Task 1: displaying keyboard input

> The handler reacs the scan code from port 0x60 and then converts it using keyboard_scan_code_to_ascii.
> every key sends two codes which are the pressing and releasing of the key. the release has a set bit of 7 so that if (!(input & 0x80)) skips it; otherwise every key would appear twice.
> there are three branches for special inputs; backspace calls fb_backspace, newline calls fb_newline, anything else calls fb_write_char
> the fb_backspace function causes the cell to go back one, then writes and space ther and moves the cursor onto it.
> the only real limitations i have notices which i have yet to include is different keyboard languages, no shift meaning no captial letters.

![Typed text with Enter](screenshots/part2_task1_keyboard_input.png)

## Task 2: input buffer

> the handler function i have made only runs when a key input is detected but the kernel only wants the characters later, so a 256-byte circular buffer sits between them.
> Only the handler moves write_index; it only getc moves read_index. both wrap with %INPUT_BUFFER_SIZE
> The input buffer is empty when two are equal and its full when the write index + 1 % size is equal to read_index and when the new key is released and pressed.
> getc returns 0 when empty otherwise the next character
> the realine loops on getc, it ignores 0 then ends on a newline by writing the 0 terminator, the removes the last character on backspace. the most it can store is size -1 character so there is always room for the terminator
> the size limit is covered above
> the readline is called from kmain and the terminal, it is never inside the handler because interrupts are off in ther and it would wait forever for a key.
> in the screen shot there was a green echo this was a temp test look in kmain, later replaced by the terminal.

![A typed line returned by readline and printed in green](screenshots/part2_task2_readline.png)

## Task 3: terminal

> the function struct command pairs a name with a function pointer taking char *args. the table is an array containing 4: echo,clear,version,help.
> the terminal run is a loop which goes on forever till shutdown: it prints myos>, calls readline, skips leading spaces and ignores empty lines
> the terminal finds the first space and overwrites it with -, which then it splits the line in place: name is the command word and args points at the rest.
> It also seaches the table with str_equal (there is no C library in the code meaning ther eis no strcmp) and then it calls the matching function through its pointer. If there is no match found it prints Unknown Command: with its name.
> The Help function walks the table, so a new command added to the table appears in help automatically.


![Terminal session](screenshots/part2_task3_terminal.png)

## Sources and help

- Erik Helin and Adam Renberg, *The Little Book about OS Development*, chapters 2 to 6.
- OSDev wiki, "8259 PIC".
- Module lecture slides and worksheets, including the provided interrupt and keyboard code.
ai was used for checking over code used to find errors ive made and for helping with commenting my code since i have a bad habit of not doing that. I gave it commands not to write any of its own code and if i got really stuck i asked it for psuedocode, It mainly found syntax errors i made and if i got stuck on a part of the code and i mentioned before hand i asked it for psuedocode of help leading me in the right direction to fixing it. I have also used ai for paragraph structure on my makefile section and formatting for my readme so it took my original readme and rearranged it to flow better, if asked i will provide my original makefile. I have read the pc assembly language book that was in the reading list aswell as i reviewed the slides multiple times to find solutions to my problems before i resorted to ai. Worked alone.
