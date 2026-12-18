/* libkernl (Sony PS2 Runtime Library): kernel-mode ReleaseAlarm, built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 runtime library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv, as=ee-as): the T3_COUNT read is a plain volatile load; the assembler
 * moves it into the jal delay slot, as in the original. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: kernel_ReleaseAlarm.
 */
typedef struct { unsigned short target; unsigned short time; int id; void *callback; void *common; void *gp; } Alarm;
extern int alarm_count;
extern unsigned long alarm_id_bitmap;
extern Alarm alarm_table[];
extern int func_00076038(int, int);
extern void func_00076460(int);

int kernel_ReleaseAlarm(int id)
{
    int i, j;
    int ret = -1;
    unsigned short time;

    if (alarm_count > 0) {
        for (i = 0; i < alarm_count; i++) {
            if (id == alarm_table[i].id) {
                if (alarm_table[i].target == *(volatile int *)0xb0001820) {
                    if (*(volatile int *)0x1000f000 & 0x1000)
                        return -1;
                }
                time = alarm_table[i].time;
                for (j = i; j < alarm_count - 1; j++)
                    alarm_table[j] = alarm_table[j + 1];
                alarm_count--;
                alarm_id_bitmap &= ~(1UL << id);
                if (i == 0)
                    func_00076460(alarm_table[0].target);
                if (alarm_count == 0)
                    *(volatile int *)0xb0001810 = 0x83;
                ret = func_00076038(time, *(volatile int *)0xb0001800 /* T3_COUNT */) - time;
                break;
            }
        }
    }
    __asm__ volatile("sync");
    return ret;
}
