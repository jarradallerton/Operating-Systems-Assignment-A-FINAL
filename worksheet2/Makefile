OBJECTS = source/loader.o \
	  source/kmain.o \
	  source/io.o \
	  drivers/frame_buffer.o \
	  drivers/hardware_interrupt_enabler.o \
          drivers/interrupt_asm.o \
          drivers/interrupt_handlers.o \
          drivers/interrupts.o \
          drivers/keyboard.o \
          drivers/pic.o \
	  source/terminal.o

CC = gcc

# changed: -Isource -Idrivers added so every header is found
CFLAGS = -I. -Isource -Idrivers -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c

LDFLAGS = -T ./source/link.ld -melf_i386

AS = nasm

ASFLAGS = -f elf

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R                              \
	            -b boot/grub/stage2_eltorito    \
	            -no-emul-boot                   \
	            -boot-load-size 4               \
	            -A os                           \
	            -input-charset utf8             \
	            -quiet                          \
	            -boot-info-table                \
	            -o os.iso                       \
	            iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

# changed: -display curses replaces -curses, which newer QEMU versions reject
# changed: the handout's port 75454 is out of range, so use your own port
# changed: -d cpu and -D logQ.txt removed, because the log grows very fast
run-curses: os.iso
	qemu-system-i386 -display curses \
	    -monitor telnet::20001,server,nowait \
	    -chardev stdio,id=char0 \
	    -serial chardev:char0 \
	    -boot d \
	    -cdrom os.iso \
	    -m 32 \
	    -no-reboot \
	    -no-shutdown

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

# changed: the handout says ios/boot/kernel.elf
clean:
	rm -rf *.o source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf
