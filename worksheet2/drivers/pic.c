#include "pic.h"
#include "io.h"

/** pic_remap:
 *  Reprograms both PICs so their interrupts start at the given numbers.
 *  By default they overlap the CPU's own exception numbers (0 to 31).
 *
 *  @param offset1 first interrupt number for PIC 1 (IRQ 0 to 7)
 *  @param offset2 first interrupt number for PIC 2 (IRQ 8 to 15)
 */
void pic_remap(s32int offset1, s32int offset2)
{
    /* ICW1: start the initialisation sequence on both PICs */
    outb(PIC_1_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);
    outb(PIC_2_COMMAND, PIC_ICW1_INIT | PIC_ICW1_ICW4);

    /* ICW2: the new first interrupt number for each PIC */
    outb(PIC_1_DATA, offset1);
    outb(PIC_2_DATA, offset2);

    /* ICW3: how the two chips are wired together */
    outb(PIC_1_DATA, 4);    /* PIC 1: there is a second PIC on IRQ 2 */
    outb(PIC_2_DATA, 2);    /* PIC 2: its cascade identity is 2 */

    /* ICW4: 8086 mode */
    outb(PIC_1_DATA, PIC_ICW4_8086);
    outb(PIC_2_DATA, PIC_ICW4_8086);

    /* mask every interrupt line; interrupts_install_idt then unmasks the keyboard */
    outb(PIC_1_DATA, 0xFF);
    outb(PIC_2_DATA, 0xFF);
}

/** pic_acknowledge:
 *  Acknowledges an interrupt from either PIC 1 or PIC 2.
 *
 *  @param interrupt The number of the interrupt
 */
void pic_acknowledge(u32int interrupt)
{
    if (interrupt < PIC_1_OFFSET || interrupt > PIC_2_END) {
        return;
    }

    if (interrupt >= PIC_2_OFFSET) {
        outb(PIC_2_COMMAND_PORT, PIC_ACKNOWLEDGE);
    }

    outb(PIC_1_COMMAND_PORT, PIC_ACKNOWLEDGE);
}
