# Worksheet 1 Operating Systems Assignment A

Jarrad Allerton

This repo holds my work on the worksheets from worksheet 1 to worksheet 2 part 1 and 2, below is the areas they are stored in

- Worksheet 1 is in this folder: `src/` and `Makefile`.
- Worksheet 2 and readme is in [`worksheet2/`](worksheet2/README.md).

## Building and running the code

Tested on my csctcloud.

    make            # builds every program into src/
    ./src/task1
    ./src/task1_2
    make clean      # removes the built files

The this screenshot prints warnings about `asm_io.o` and an executable stack. They come
from the `asm_io` file that was given by the task and they do not affect the programs.

## Task 1

### task1.asm

> The program adds two integers stored in the memory and prints the outcome.
> it works through the .data, .bss and .text segments, asm_main, print_int.
> aswell as how driver.c calls asm_main, and why asm_main is declared globally.

![task1 finished and running](screenshots/ws1_task1_build_and_run.png)

### task1_2.asm

> This program reads two integers, prints the sum with messages.
> What read_int and print_string do, and the difference between.
> `mov eax, msg1` and `mov eax, [integer1]`
> it says which inputs you tested such as positive numbers, negative Numbers and a zero).

![task1_2 tested with several inputs](screenshots/ws1_task1_2_input_tests.png)

## Task 2

### task2_1.asm

> it shows how the loop and the comparison work and what you tested.

![task2_1](screenshots/ws1_task2_1.png)

### task2_2.asm

> it shows how the array is defined and summed and what you tested.

![task2_2](screenshots/ws1_task2_2.png)

### task2_3.asm

> it shows how the range is checked and summed and what you tested.

![task2_3](screenshots/ws1_task2_3.png)

## Task 3: Makefile

The reason i used a makefile was so that i didnt have to constantly type out nasm and gcc by hand each time i needed to. The reason i put 'all' as the first target was because when you just type 'make' with no argument it builds the first target in the file aswell. It depends on 'src/task1' and 'src/task1_2', meaning that one command just builds it all. Everyone of the programs has its own rules that links it to the '.o' file. Some examples of what i did are: 'src/task1' is linked from 'task1.o', 'driver.o' and 'asm_io.o', and 'src/task1_2' from 'task1_2.o', 'driver.o' and 'asm_io.o', both with 'gcc -m32'.

Instead of writing a separate rule for every '.asm' file, i used one pattern rule, so any new task i add gets built automatically without me having to change the makefile. The rule is 'src/%.o: src/%.asm', where '%' matches any file name, '$<' is the '.asm' file and '$@' is the '.o' file. 'nasm -f elf' makes a 32-bit ELF object.

I also had to add '-i src/' to the nasm command. The '.asm' files use '%include "asm_io.inc"', make runs from the project root, and nasm only searches the current folder plus '-i' folders, so without it nasm can't find 'asm_io.inc' and the build fails with an error.

'driver.o' needed its own rule. 'driver.c' is C, so the '.asm' pattern rule doesn't match it. 'gcc -c' compiles it without linking, and '-m32' makes it 32-bit, because the assembly files are 32-bit code and everything linked together has to be the same, otherwise the linker gives an error.

I added a 'clean' target so i can delete all the built files and start fresh. It runs 'rm -f src/*.o src/task1 src/task1_2'. The '-f' means rm doesn't complain if a file isn't there, so clean still works even if nothing has been built yet.

I put 'all' and 'clean' under '.PHONY' to tell make they aren't real files. 'all' and 'clean' are commands, not files, so without it, if a file called 'all' or 'clean' was ever made in the folder, make would think it was already up to date and wouldn't run the commands.

The screenshot below shows me running make three times to test that it works properly. Run 1: full build, every command runs. Run 2: 'Nothing to be done for 'all'', because nothing has changed since the last build, so make sees every file is newer than the files it depends on and skips them. Run 3: after 'touch src/task1.asm', only 'task1.o' is rebuilt and 'task1' relinked. This proves make only rebuilds what has actually changed instead of everything, which saves time.

![Makefile test: full build, nothing to be done, rebuild after touch](screenshots/ws1_task3_makefile_checks.png)

## Sources and help

- Paul Carter, PC Assembly Language book provided, and the `asm_io` library.
- lecture slides and worksheets.
> ai was used for checking over code used to find errors ive made and for helping with commenting my code since i have a bad habit of not doing that. I gave it commands not to write any of its own code and if i got really stuck i asked it for psuedocode,
> It mainly found syntax errors i made and if i got stuck on a part of the code and i mentioned before hand i asked it for psuedocode of help leading me in the right direction to fixing it. I have also used ai for paragraph structure on my makefile section and formatting for my readme so it took my original readme and rearranged it to flow better, if asked i will provide my original makefile.
> I have read the pc assembly language book that was in the reading list aswell as i reviewed the slides multiple times to find solutions to my problems before i resorted to ai.
> Worked alone.
