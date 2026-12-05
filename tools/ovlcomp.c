/* ovlcomp: compress a file for KH2's OVL.IMG / KH2.IMG loader (the inverse of decompress() in
 * tools/ovl.py), with an optimal parse. stdin -> stdout.
 *
 * Format (read from the end backwards): trailing zero padding, the key byte, the 4-byte output size
 * (low byte first, read downwards), then tokens that fill the output from its end:
 *   byte != key                -> that byte
 *   key, 0                     -> the key byte itself
 *   key, dist (1..255), len-3  -> copy len (3..258) bytes from dist bytes above
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    size_t cap = 1 << 20, n = 0;
    unsigned char *d = malloc(cap);
    size_t r;
    while ((r = fread(d + n, 1, cap - n, stdin)) > 0) {
        n += r;
        if (n == cap) d = realloc(d, cap *= 2);
    }
    /* key: the least frequent non-zero byte */
    size_t freq[256] = {0};
    for (size_t i = 0; i < n; i++) freq[d[i]]++;
    int key = 1;
    for (int b = 1; b < 256; b++) if (freq[b] < freq[key]) key = b;

    /* decode order: step j decodes d[n-1-j]. cost[j] = bytes for the first j steps. */
    unsigned *cost = malloc((n + 1) * sizeof *cost);
    unsigned short *len = malloc((n + 1) * sizeof *len);
    unsigned char *dist = malloc((n + 1) * sizeof *dist);
    /* ml[D] at index i: how many bytes match going down from i at distance D */
    unsigned short *ml = calloc(256 * (size_t)n, sizeof *ml);
    for (size_t i = 0; i < n; i++)
        for (int D = 1; D < 256; D++) {
            if (i + D >= n) break;
            if (d[i] == d[i + D]) {
                unsigned v = (i ? ml[(i - 1) * 256 + D] : 0) + 1;
                ml[i * 256 + D] = v > 258 ? 258 : v;
            }
        }
    for (size_t j = 0; j <= n; j++) cost[j] = 0xFFFFFFFFu;
    cost[0] = 0;
    for (size_t j = 0; j < n; j++) {
        if (cost[j] == 0xFFFFFFFFu) continue;
        size_t i = n - 1 - j;
        unsigned c = cost[j] + (d[i] == key ? 2 : 1);
        if (c < cost[j + 1]) { cost[j + 1] = c; len[j + 1] = 1; dist[j + 1] = 0; }
        unsigned best = 0; int bd = 0;
        for (int D = 1; D < 256 && (size_t)D <= j; D++) {
            unsigned m = ml[i * 256 + D];
            if (m > best) { best = m; bd = D; }
        }
        if (best > i + 1) best = i + 1;
        for (unsigned L = 3; L <= best; L++) {
            unsigned c2 = cost[j] + 3;
            if (c2 < cost[j + L]) { cost[j + L] = c2; len[j + L] = L; dist[j + L] = bd; }
        }
    }
    /* backtrack into read order */
    size_t cnt = 0;
    size_t *steps = malloc((n + 1) * sizeof *steps);
    for (size_t j = n; j > 0; j -= len[j]) steps[cnt++] = j;
    unsigned char *outr = malloc(3 * n + 16);   /* read-order bytes */
    size_t o = 0;
    for (size_t k = cnt; k-- > 0;) {
        size_t j = steps[k];
        if (len[j] == 1) {
            unsigned char b = d[n - j];
            outr[o++] = b;
            if (b == key) outr[o++] = 0;
        } else {
            outr[o++] = key; outr[o++] = dist[j]; outr[o++] = len[j] - 3;
        }
    }
    unsigned char *out = malloc(o + 5);
    for (size_t k = 0; k < o; k++) out[k] = outr[o - 1 - k];
    out[o] = n >> 24; out[o + 1] = n >> 16; out[o + 2] = n >> 8; out[o + 3] = n; out[o + 4] = key;
    fwrite(out, 1, o + 5, stdout);
    return 0;
}
