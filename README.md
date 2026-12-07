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

> Explain each part in your own words: why `all` is first, the rule for each
> program and what it links, the pattern rule with `$<` and `$@`, why nasm
> needs `-i src/`, why driver.o has its own rule with `-m32`, what `clean`
> and `.PHONY` do.
> Explain what the screenshot proves: a full build, "Nothing to be done" on
> the second run, and only task1 rebuilt after `touch src/task1.asm`.

![make clean, make, make again, touch then make](screenshots/ws1_task3_makefile_checks.png)

## Sources and help

- Paul Carter, PC Assembly Language book provided, and the `asm_io` library.
- lecture slides and worksheets.
> ai was used for checking over code used to find errors ive made and for helping with commenting my code since i have a bad habit of not doing that. I gave it commands not to write any of its own code and if i got really stuck i asked it for psuedocode,
> It mainly found syntax errors i made and if i got stuck on a part of the code and i mentioned before hand i asked it for psuedocode of help leading me in the right direction to fixing it.
> I have read the pc assembly language book that was in the reading list aswell as i reviewed the slides multiple times to find solutions to my problems before i resorted to ai.
> Worked alone.
