#include "terminal.h"
#include "frame_buffer.h"
#include "interrupts.h"

#define LINE_SIZE 128

/* from the worksheet: a command is a name and the function that runs it */
struct command {
    const char* name;
    void (*function)(char* args);
};

/* returns 1 if the two strings are identical, 0 if not */
static int str_equal(const char *a, const char *b)
{
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static void cmd_echo(char *args)
{
    fb_write_string(args);
    fb_newline();
}

static void cmd_clear(char *args)
{
    (void)args;
    fb_clear();
}

static void cmd_version(char *args)
{
    (void)args;
    fb_write_string("myos version 0.1");
    fb_newline();
}

static void cmd_help(char *args);   /* defined below the table, because it reads the table */

static struct command commands[] = {
    { "echo",    cmd_echo },
    { "clear",   cmd_clear },
    { "version", cmd_version },
    { "help",    cmd_help },
};

#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))

static void cmd_help(char *args)
{
    (void)args;
    for (u32int i = 0; i < COMMAND_COUNT; i++) {
        fb_write_string(commands[i].name);
        fb_newline();
    }
}

void terminal_run(void)
{
    char line[LINE_SIZE];

    while (1) {
        /* 1. prompt */
        fb_write_string("myos> ");

        /* 2. read a line */
        readline(line, LINE_SIZE);

        /* 3. skip leading spaces; empty line means try again */
        char *name = line;
        while (*name == ' ') {
            name++;
        }
        if (*name == 0) {
            continue;
        }

        /* 4. split the command word from its arguments */
        char *args = name;
        while (*args != 0 && *args != ' ') {
            args++;
        }
        if (*args == ' ') {
            *args = 0;
            args++;
        }

        /* 5. find and run the command */
        int found = 0;
        for (u32int i = 0; i < COMMAND_COUNT; i++) {
            if (str_equal(name, commands[i].name)) {
                commands[i].function(args);
                found = 1;
                break;
            }
        }

        /* 6. no match */
        if (!found) {
            fb_write_string("Unknown command: ");
            fb_write_string(name);
            fb_newline();
        }
    }
}
