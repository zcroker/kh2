/* libkernl (Sony PS2 Runtime Library): kernel-mode Get/SetOsdConfigParam2, built with ee-gcc 2.9-991111 -O2 -G0.
 * Third-party code notice: rebuilt to match Sony Computer Entertainment's PS2 runtime library code that
 * the game links. It is not covered by this project's MIT License.
 * Linked unit (linked_units.tsv): was an unwritten gap between kernel_load_osd_config and kernel_intc_ack_run_hooks.
 * as=ee-as only so that the object's .text is padded to 8 bytes and covers the trailing nop (0x36656c).
 * Both copy up to 128 bytes of the kernel's extended OSD config buffer (0x800747b0). The 64-bit kernel
 * config word at 0x80074700 is the one kernel_load_osd_config (src/sdk/sdk_w2374.c) fills in. */
/*
 * System overview: Sony PS2 SDK rebuild, libkernl: GetOsdConfigParam2, SetOsdConfigParam2.
 */
extern unsigned long osd_config;
extern unsigned char kernel_osd_config2_buf[128];

/* 00366450: returns field 44..47 of the config word when field 6..8 (version) is set, else 0. */
int GetOsdConfigParam2(unsigned char *config, unsigned int size, unsigned int offset)
{
    unsigned int i, j;

    if (size + offset > 128) {
        if (offset < 128) {
            size = 128 - offset;
        } else {
            offset = 128;
            size = 0;
        }
    }
    for (i = 0, j = offset; j < size + offset; j++, i++)
        config[i] = kernel_osd_config2_buf[j];
    if (((int)(osd_config >> 6) & 7) == 0)
        return 0;
    return (int)(osd_config >> 44) & 0xf;
}

/* 003664f8 */
void SetOsdConfigParam2(unsigned char *config, unsigned int size, unsigned int offset)
{
    unsigned int i, j;

    if (size + offset > 128) {
        if (offset < 128) {
            size = 128 - offset;
        } else {
            offset = 128;
            size = 0;
        }
    }
    for (i = 0, j = offset; j < size + offset; j++, i++)
        kernel_osd_config2_buf[j] = config[i];
}
