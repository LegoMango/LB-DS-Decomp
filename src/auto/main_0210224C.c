/* 9 functions from 0x021018F8 to 0x021025D4 (main), found by ds-decomp. */
#include "common.h"

static inline u8 *func_021018f8_lookup(u8 *table, u8 idx) {
    u8 *entry;
    if (table != NULL && idx < table[1]) {
        u16 off = M2C_FIELD(table, u16 *, 6);
        u16 stride = M2C_FIELD(table + off, u16 *, 0);
        entry = table + off + 4 + stride * idx;
    } else {
        entry = NULL;
    }
    return entry;
}

void Anim_ReadScaleAxis(u32 *out, s32 value, volatile u32 *info, u8 *data) {
    u32 offset = info[1], flags = info[0], index = value >> 12;
    s32 base = (s32)data + offset;
    u32 limit, i0, i1, avg;
    s32 a, b;
    s64 wide;
    if (!(flags & 3221225472U))
        goto simple;
    limit = (flags & 536805376) >> 16;
    if (flags & 1073741824) {
        if (!(index & 1))
            goto half_simple;
        if (index > limit) {
            index = (limit >> 1) + 1;
            goto simple;
        }
        avg = index >> 1;
        goto average;
    half_simple:
        index >>= 1;
        goto simple;
    }
    if (!(index & 3))
        goto quarter_simple;
    if (index > limit) {
        index = (index & 3) + (limit >> 2);
        goto simple;
    }
    if (!(index & 1))
        goto quarter_average;
    if (index & 2) {
        i1 = index >> 2;
        i0 = i1 + 1;
    } else {
        i0 = index >> 2;
        i1 = i0 + 1;
    }
    if (flags & 536870912) {
        a = *(s16 *)(base + i0 * 4);
        b = *(s16 *)(base + i1 * 4);
        out[0] = (b + a * 3) >> 2;
        a = *(s16 *)(base + i0 * 4 + 2);
        b = *(s16 *)(base + i1 * 4 + 2);
        out[1] = (b + a * 3) >> 2;
    } else {
        a = *(s32 *)(base + i0 * 8);
        b = *(s32 *)(base + i1 * 8);
        out[0] = ((s64)a * 3 + b) >> 2;
        a = *(s32 *)(base + i0 * 8 + 4);
        b = *(s32 *)(base + i1 * 8 + 4);
        out[1] = ((s64)a * 3 + b) >> 2;
    }
    return;
quarter_average:
    avg = index >> 2;
    goto average;
quarter_simple:
    index >>= 2;
simple:
    if (flags & 536870912) {
        out[0] = *(s16 *)(base + index * 4);
        out[1] = *(s16 *)(base + index * 4 + 2);
    } else {
        out[0] = *(s32 *)(base + index * 8);
        out[1] = *(s32 *)(base + index * 8 + 4);
    }
    return;
average:
    if (flags & 536870912) {
        out[0] = (*(s16 *)(base + avg * 4) + *(s16 *)(base + avg * 4 + 4)) >> 1;
        out[1] = (*(s16 *)(base + avg * 4 + 2) + *(s16 *)(base + avg * 4 + 6)) >> 1;
    } else {
        out[0] = (*(s32 *)(base + avg * 8) + *(s32 *)(base + avg * 8 + 8)) >> 1;
        out[1] = (*(s32 *)(base + avg * 8 + 4) + *(s32 *)(base + avg * 8 + 12)) >> 1;
    }
}

