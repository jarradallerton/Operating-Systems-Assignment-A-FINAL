#include "frame_buffer.h"
#include "io.h"

/* The I/O ports */
#define FB_COMMAND_PORT         0x3D4
#define FB_DATA_PORT            0x3D5

/* The I/O port commands */
#define FB_HIGH_BYTE_COMMAND    14
#define FB_LOW_BYTE_COMMAND     15

/* the framebuffer is memory starting at this address */
static char *fb = (char *) 0x000B8000;

/* driver state: where the next character goes, and in what colours */
static unsigned short fb_col = 0;
static unsigned short fb_row = 0;
static unsigned char  fb_fg  = FB_LIGHT_GREY;
static unsigned char  fb_bg  = FB_BLACK;

/* writes character c with the given colours at byte offset i (cell n is 2 * n) */
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg)
{
    fb[i] = c;
    fb[i + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

/* moves the hardware cursor to cell number pos (row * 80 + column) */
void fb_move_cursor(unsigned short pos)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT,    ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT,    pos & 0x00FF);
}

void fb_clear(void)
{
    for (unsigned int i = 0; i < 80 * 25; i++) {
        fb_write_cell(i * 2, ' ', fb_fg, fb_bg);
    }
    fb_col = 0;
    fb_row = 0;
    fb_move_cursor(0);
}

void fb_set_colour(unsigned char fg, unsigned char bg)
{
    fb_fg = fg;
    fb_bg = bg;
}

void fb_write_char(char c)
{
    if (c == '\n') {
        fb_col = 0;
        fb_row++;
    } else {
        fb_write_cell((fb_row * 80 + fb_col) * 2, c, fb_fg, fb_bg);
        fb_col++;
    }

    if (fb_col >= 80) {
        fb_col = 0;
        fb_row++;
    }

    if (fb_row >= 25) {
        fb_clear();
    }

    fb_move_cursor(fb_row * 80 + fb_col);
}

void fb_write_string(const char *s)
{
    while (*s != 0) {
        fb_write_char(*s);
        s++;
    }
}

void fb_write_int(int n)
{
    if (n == 0) {
        fb_write_char('0');
        return;
    }

    unsigned int u;
    if (n < 0) {
        fb_write_char('-');
        u = (unsigned int)(-(n + 1)) + 1;   /* safe for INT_MIN */
    } else {
        u = (unsigned int)n;
    }

    char digits[10];
    int count = 0;
    while (u > 0) {
        digits[count] = '0' + (u % 10);
        count++;
        u /= 10;
    }

    while (count > 0) {
        count--;
        fb_write_char(digits[count]);
    }
}

void fb_move(unsigned short x, unsigned short y)
{
    fb_col = x;
    fb_row = y;
    fb_move_cursor(y * 80 + x);
}
void fb_newline(void)
{
    fb_write_char('\n');
}

void fb_backspace(void)
{
    if (fb_col > 0) {
        fb_col--;
    } else if (fb_row > 0) {
        fb_row--;
        fb_col = 79;
    } else {
        return;
    }

    fb_write_cell((fb_row * 80 + fb_col) * 2, ' ', fb_fg, fb_bg);
    fb_move_cursor(fb_row * 80 + fb_col);
}
