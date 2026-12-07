#ifndef INCLUDE_FRAME_BUFFER_H
#define INCLUDE_FRAME_BUFFER_H

/* VGA text colours */
#define FB_BLACK       0
#define FB_BLUE        1
#define FB_GREEN       2
#define FB_CYAN        3
#define FB_RED         4
#define FB_MAGENTA     5
#define FB_BROWN       6
#define FB_LIGHT_GREY  7
#define FB_WHITE       15

/* low-level functions, from the OS book chapter 4 */
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_move_cursor(unsigned short pos);

/* driver functions */
void fb_clear(void);
void fb_set_colour(unsigned char fg, unsigned char bg);
void fb_write_char(char c);
void fb_write_string(const char *s);
void fb_write_int(int n);
void fb_move(unsigned short x, unsigned short y);
void fb_newline(void);
void fb_backspace(void);
#endif /* INCLUDE_FRAME_BUFFER_H */
