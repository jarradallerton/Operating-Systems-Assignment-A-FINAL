/* The C function */
#include "frame_buffer.h"
#include "interrupts.h"
#include "hardware_interrupt_enabler.h"

int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}
int larger_of_two(int arg1, int arg2)
{
    if (arg1 > arg2)
        return arg1;
    else
        return arg2;
}

int product_of_two(int arg1, int arg2)
{
    return arg1 * arg2;
}

void kmain(void)
{
    fb_clear();

    fb_write_string("Worksheet 2 part 1: framebuffer driver\n");

    fb_write_string("Numbers: ");
    fb_write_int(0);
    fb_write_char(' ');
    fb_write_int(42);
    fb_write_char(' ');
    fb_write_int(-17);
    fb_write_char('\n');

    fb_set_colour(FB_GREEN, FB_BLACK);
    fb_write_string("Green on black\n");
    fb_set_colour(FB_WHITE, FB_BLUE);
    fb_write_string("White on blue\n");
    fb_set_colour(FB_LIGHT_GREY, FB_BLACK);

    fb_write_string("This line is longer than eighty characters so that it runs past the right-hand edge and wraps onto the next row.\n");

    fb_write_string("sum_of_three(1, 2, 3) = ");
    fb_write_int(sum_of_three(1, 2, 3));
    fb_write_string("\nlarger_of_two(7, 4) = ");
    fb_write_int(larger_of_two(7, 4));
    fb_write_string("\nproduct_of_two(6, 5) = ");
    fb_write_int(product_of_two(6, 5));

    fb_move(30, 20);
    fb_write_string("Moved to column 30, row 20");
    interrupts_install_idt();
    enable_hardware_interrupts();
    char line[64];

    fb_write_string("\nType a line and press Enter:\n");
    while (1) {
        readline(line, 64);
        fb_set_colour(FB_GREEN, FB_BLACK);
        fb_write_string(line);
        fb_write_char('\n');
        fb_set_colour(FB_LIGHT_GREY, FB_BLACK);
    }
}
