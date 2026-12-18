/* libkernl (Sony PS2 Runtime Library): kernel-mode SetAlarm patch (T3_COUNT 0xb0001800, alarm table at 0x80076740),
 * built with ee-gcc 2.9-991111 -O2 -G0. The field types of Alarm matter for scheduling: id/gp are int,
 * callback is a function pointer, common a data pointer (different alias sets in sched1/sched2).
 * Partial asm (one instruction): $gp is read through `move` as in libkernl_00310048.c. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: kernel_SetAlarm.
 */
typedef void (*Fn)();
typedef struct { unsigned short target; unsigned short time; int id; Fn callback; void *common; int gp; } Alarm;
extern int alarm_count;
extern unsigned long alarm_id_bitmap;
extern Alarm alarm_table[];
extern int func_00076058(int, int);
extern void func_00076460(int);

static __inline__ int alloc_id(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        if (!((alarm_id_bitmap >> i) & 1)) {
            alarm_id_bitmap |= 1UL << i;
            return i;
        }
    }
    return -1;
}

int kernel_SetAlarm(unsigned short time, Fn callback, void *common)
{
    int target, now;
    int id, pos;
    int gp;

    target = time;
    now = *(volatile int *)0xb0001800;
    target += now;
    if (alarm_count >= 64)
        return -1;
    id = alloc_id();
    if (id < 0)
        return id;
    __asm__ volatile("move %0, $gp" : "=r"(gp));
    pos = func_00076058(now, target);
    alarm_table[pos].callback = callback;
    alarm_table[pos].target = target;
    alarm_table[pos].time = now;
    alarm_table[pos].common = common;
    alarm_table[pos].id = id;
    alarm_table[pos].gp = gp;
    alarm_count++;
    func_00076460(alarm_table[0].target);
    return alarm_table[pos].id;
}
