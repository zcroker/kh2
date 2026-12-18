/* Sony PS2 Runtime Library: libkernl kernel-mode alarm interrupt handler (0x366xxx). ee-gcc 2.9-991111 -O2 -G0. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: kernel_alarm_handler.
 */
typedef struct {
    unsigned short id;
    int bit;
    int arg;
    int arg2;
    int gp;
} Alarm;

extern int alarm_count;
extern unsigned long alarm_id_bitmap;
extern Alarm alarm_table[];
extern void func_00076460(int id);
extern void func_00076680(int a0, int a1, int a2, int a3, int t0);

void kernel_alarm_handler(void)
{
    int i;
    int oldgp;
    Alarm e;

    for (i = 0; i < alarm_count; i++) {
        if (alarm_table[0].id != alarm_table[i].id) {
            func_00076460(alarm_table[i].id);
            break;
        }
    }
    do {
        e = alarm_table[0];
        alarm_count--;
        for (i = 0; i < alarm_count; i++)
            alarm_table[i] = alarm_table[i + 1];
        asm volatile("move %0,$gp" : "=r"(oldgp));
        asm volatile("move $gp,%0" : : "r"(e.gp));
        alarm_id_bitmap &= ~(1UL << e.bit);
        func_00076680(0x82000, e.arg, e.bit, e.id, e.arg2);
        asm volatile("move $gp,%0" : : "r"(oldgp));
    } while (alarm_count > 0 && e.id == alarm_table[0].id);
    if (alarm_count > 0)
        func_00076460(alarm_table[0].id);
    else
        *(volatile int *)0xb0001810 = 1155;
    asm volatile("sync; ei");
}
