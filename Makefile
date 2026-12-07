# Builds the task programs in src from .asm files, linked with driver.o and asm_io.o

# "all" is first, so plain "make" builds every program
all: src/task1 src/task1_2 src/task2_1 src/task2_2 src/task2_3

# one rule per program: what it is linked from, then the link command
src/task1: src/task1.o src/driver.o src/asm_io.o
	gcc -m32 src/task1.o src/driver.o src/asm_io.o -o src/task1

src/task1_2: src/task1_2.o src/driver.o src/asm_io.o
	gcc -m32 src/task1_2.o src/driver.o src/asm_io.o -o src/task1_2

src/task2_1: src/task2_1.o src/driver.o src/asm_io.o
	gcc -m32 src/task2_1.o src/driver.o src/asm_io.o -o src/task2_1

src/task2_2: src/task2_2.o src/driver.o src/asm_io.o
	gcc -m32 src/task2_2.o src/driver.o src/asm_io.o -o src/task2_2

src/task2_3: src/task2_3.o src/driver.o src/asm_io.o
	gcc -m32 src/task2_3.o src/driver.o src/asm_io.o -o src/task2_3

# pattern rule: any .asm file in src becomes a .o file
# -i src/ lets nasm find asm_io.inc; $< is the .asm file and $@ is the .o file
src/%.o: src/%.asm
	nasm -f elf -i src/ $< -o $@

# driver.c is C, not assembly, so it gets its own rule
src/driver.o: src/driver.c
	gcc -m32 -c src/driver.c -o src/driver.o

# "make clean" removes everything that was built
clean:
	rm -f src/*.o src/task1 src/task1_2 src/task2_1 src/task2_2 src/task2_3

# all and clean are commands, not files
.PHONY: all clean
