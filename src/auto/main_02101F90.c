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

void Anim_ReadScalar(s32 *out, s32 value, volatile u32 *info, u8 *data) {
    /* Sparse scalar-key reader. Its compressed-key dispatch has the same
       execution as Anim_ReadScaleAxis, but scalar keys are 2 or 4 bytes rather
       than paired components. Execution is not identical to Anim_ReadColorScalar
       or Anim_ReadColorSplit: bit 29 selects short keys here, and 32-bit averages
       truncate each operand before adding, so negative odd sums can differ. */
    u32 offset;
    u8 *keys;
    u32 index;
    u32 flags;
    u32 limit;
    u32 i0;
    u32 i1;
    u32 avg;
    s32 a;
    s32 b;
    offset = info[1];
    flags = info[0];
    index = value >> 12;
    keys = data + offset;
    if (!(flags & ANIM_SCALAR_TIMING_MASK))
        goto simple;
    limit = (flags & ANIM_ROT_END_MASK) >> ANIM_ROT_END_SHIFT;
    if (flags & ANIM_SCALAR_HALF_STEP) {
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
    if (flags & ANIM_KEY_S16) {
        a = *(s16 *)(keys + i0 * 2);
        *out = (a * 3 + *(s16 *)(keys + i1 * 2)) >> 2;
    } else {
        a = *(s32 *)(keys + i0 * 4);
        *out = ((s64)a * 3 + *(s16 *)(keys + i1 * 4)) >> 2;
    }
    return;
quarter_average:
    avg = index >> 2;
    goto average;
quarter_simple:
    index >>= 2;
    goto simple;
average:
    if (flags & ANIM_KEY_S16) {
        a = *(s16 *)(keys + avg * 2);
        b = *(s16 *)(keys + avg * 2 + 2);
        a = (a + b) >> 1;
    } else {
        a = *(s32 *)(keys + avg * 4) >> 1;
        b = *(s32 *)(keys + avg * 4 + 4) >> 1;
        a += b;
    }
    *out = a;
simple:
    if (flags & ANIM_KEY_S16) {
        *out = *(s16 *)(keys + index * 2);
        return;
    }
    *out = *(s32 *)(keys + index * 4);
}
