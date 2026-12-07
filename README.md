# Operating Systems Assignment A

Jarrad Allerton

This repo holds my work on the worksheets from worksheet 1 to worksheet 2 part 1 and 2, below are the areas they are stored in

- Worksheet 1 is in this folder: `src/` and `Makefile`.
- Worksheet 2 and its readme are in [`worksheet2/`](worksheet2/README.md).

## Building and running the code

Tested on csctcloud.

    make            # builds every program into src/
    ./src/task1
    ./src/task1_2
    ./src/task2_1
    ./src/task2_2
    ./src/task2_3
    make clean      # removes the built files

The linker prints warnings about `asm_io.o` and an executable stack. They come
from the `asm_io` file that was given by the task and they do not affect the programs.

## Task 1

### task1.asm

The program adds two integers stored in the memory and prints the outcome.
It works through the `.data`, `.bss` and `.text` segments, `asm_main`, `print_int`.
As well as how `driver.c` calls `asm_main`, and why `asm_main` is declared globally.

![task1 finished and running](screenshots/ws1_task1_build_and_run.png)

### task1_2.asm

This program reads two integers, prints the sum with messages.
What `read_int` and `print_string` do, and the difference between
`mov eax, msg1` and `mov eax, [integer1]`.
It says which inputs I tested such as positive numbers, negative numbers and a zero.

![task1_2 tested with several inputs](screenshots/ws1_task1_2_input_tests.png)

## Task 2

### task2_1.asm

It shows how the loop and the comparison work and what I tested.

| Name and number | Expected | Actual |
| --- | --- | --- |
| Jarrad, 51 | 51 welcome lines | 51 welcome lines |
| Jarrad, 99 | 99 welcome lines | 99 welcome lines |
| Jarrad, 50 | error message | error message |
| Jarrad, 100 | error message | error message |
| Jarrad, -5 | error message | error message |
| a 40 letter name, 51 | first 31 letters on each line, no crash | first 31 letters on each line, no crash |

![task2_1 with 51](screenshots/ws1_task2_1.png)

![task2_1 rejecting 100](screenshots/ws1_task2_1_error.png)

### task2_2.asm

It shows how the array is defined and summed and what I tested.

| Expected | Actual |
| --- | --- |
| 5050 | 5050 |

![task2_2 printing 5050](screenshots/ws1_task2_2.png)

### task2_3.asm

It shows how the range is checked and summed and what I tested.

| Start and end | Expected | Actual |
| --- | --- | --- |
| 1 and 100 | 5050 | 5050 |
| 10 and 20 | 165 | 165 |
| 1 and 1 | 1 | 1 |
| 100 and 100 | 100 | 100 |
| 0 and 10 | error message | error message |
| 5 and 101 | error message | error message |
| 20 and 10 | error message | error message |

![task2_3 with a valid range and an invalid one](screenshots/ws1_task2_3.png)

## Task 3: Makefile

The reason I used a makefile was so that I didn't have to constantly type out nasm and gcc by hand each time I needed to. The reason I put `all` as the first target was because when you just type `make` with no argument it builds the first target in the file. It depends on all five programs, `src/task1`, `src/task1_2`, `src/task2_1`, `src/task2_2` and `src/task2_3`, meaning that one command just builds it all. Every one of the programs has its own rule that links it from its `.o` files. Some examples of what I did are: `src/task1` is linked from `task1.o`, `driver.o` and `asm_io.o`, and `src/task1_2` from `task1_2.o`, `driver.o` and `asm_io.o`, both with `gcc -m32`.

Instead of writing a separate rule for every `.asm` file, I used one pattern rule, so any new task I add gets assembled by the same rule without me having to write another one. The rule is `src/%.o: src/%.asm`, where `%` matches any file name, `$<` is the `.asm` file and `$@` is the `.o` file. `nasm -f elf` makes a 32-bit ELF object.

I also had to add `-i src/` to the nasm command. The `.asm` files use `%include "asm_io.inc"`, make runs from the project root, and nasm only searches the current folder plus `-i` folders, so without it nasm can't find `asm_io.inc` and the build fails with an error.

`driver.o` needed its own rule. `driver.c` is C, so the `.asm` pattern rule doesn't match it. `gcc -c` compiles it without linking, and `-m32` makes it 32-bit, because the assembly files are 32-bit code and everything linked together has to be the same, otherwise the linker gives an error.

I added a `clean` target so I can delete all the built files and start fresh. It runs `rm -f src/*.o` followed by the names of all five programs. The `-f` means rm doesn't complain if a file isn't there, so clean still works even if nothing has been built yet.

I put `all` and `clean` under `.PHONY` to tell make they aren't real files. `all` and `clean` are commands, not files, so without it, if a file called `all` or `clean` was ever made in the folder, make would think it was already up to date and wouldn't run the commands.

The screenshot below shows me running make three times to test that it works properly. Run 1: full build, every command runs. Run 2: ``Nothing to be done for 'all'``, because nothing has changed since the last build, so make sees every file is newer than the files it depends on and skips them. Run 3: after `touch src/task1.asm`, only `task1.o` is rebuilt and `task1` relinked. This proves make only rebuilds what has actually changed instead of everything, which saves time.

![Makefile test: full build, nothing to be done, rebuild after touch](screenshots/ws1_task3_makefile_checks.png)

## Sources and help

- Paul Carter, *PC Assembly Language* (the book provided), and the `asm_io` library.
- Lecture slides and worksheets.
- AI was used for checking over code, providing frameworks with pseudocode in areas I struggled with, fixing problems with the code and walking me through the steps. It was also used for grammar and spell checks.
- Worked alone.
