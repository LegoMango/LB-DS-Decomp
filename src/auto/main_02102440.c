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

/* Sample the scale channel of one joint at `frame` (12.12 fixed point) into the
 * two-wide `out` pair. Compressed key streams (bit 31 of `chanFlags`) decode a key
 * index with a 2- or 4-frame step and linearly blend the two neighbouring pairs;
 * other streams emit a single key. Its compressed-keyframe dispatch has the same
 * execution as Anim_ReadScalarInterp / Anim_ReadRotationInterp. */
void Anim_ReadScaleAxisInterp(s32 *out, s32 frame, void *info, void *anim) {
    u8 *keyData;
    unsigned key;
    u32 chanFlags;
    s32 frac, nextKey, scale, shift;
    u32 endFrame;
    s32 a0, a1, b0, b1;
    key = frame >> 12;
    keyData = (u8 *)anim + M2C_FIELD(info, u32 *, 4);
    chanFlags = M2C_FIELD(info, u32 *, 0);
    if (M2C_FIELD(anim, u16 *, 4) - 1 == (u32)((int)frame >> 12)) {
        if (chanFlags & ANIM_ROT_TIMING_MASK) {
            if (chanFlags & ANIM_ROT_HALF_STEP)
                key = (key & 1) + ((u32)key >> 1);
            else
                key = (key & 3) + ((u32)key >> 2);
        }
        if (M2C_FIELD(anim, u32 *, 8) & ANIM_FLAG_ROT_LOOP) {
            nextKey = 0;
            goto lerp;
        }
        if (chanFlags & ANIM_KEY_S16) {
            out[0] = *(s16 *)(keyData + ((u32)key << 2));
            out[1] = *(s16 *)(keyData + (key << 2) + 2);
        } else {
            out[0] = *(s32 *)(keyData + ((s32)key << 3));
            out[1] = *(s32 *)(keyData + (key << 3) + 4);
        }
        return;
    }
    if (chanFlags & ANIM_ROT_TIMING_MASK) {
        endFrame = (chanFlags & ANIM_ROT_END_MASK) >> ANIM_ROT_END_SHIFT;
        if (chanFlags & ANIM_ROT_HALF_STEP) {
            if ((u32)key >= endFrame) {
                key = endFrame >> 1;
                nextKey = key + 1;
                goto lerp;
            }
            key >>= 1;
            nextKey = key + 1;
            frac = frame & ANIM_ROT_HALF_FRAC_MASK;
            scale = 2;
            shift = 1;
            goto do_calc;
        }
        if (key >= endFrame) {
            nextKey = key & 3;
            key = nextKey + ((u32)key >> 2);
            nextKey = key + 1;
            goto lerp;
        }
        key >>= 2;
        nextKey = key + 1;
        frac = frame & ANIM_ROT_QUARTER_FRAC_MASK;
        scale = 4;
        shift = 2;
        goto do_calc;
    }
    nextKey = key + 1;
lerp:
    frac = frame & ANIM_FRAME_FRACTION_MASK;
    scale = 1;
    shift = 0;
do_calc:
    if (chanFlags & ANIM_KEY_S16) {
        a0 = *(s16 *)(keyData + (key << 2));
        a1 = *(s16 *)(keyData + (key << 2) + 2);
        b0 = *(s16 *)(keyData + (nextKey << 2));
        b1 = *(s16 *)(keyData + (nextKey << 2) + 2);
    } else {
        a0 = *(s32 *)(keyData + (key << 3));
        a1 = *(s32 *)(keyData + (key << 3) + 4);
        b0 = *(s32 *)(keyData + (nextKey << 3));
        b1 = *(s32 *)(keyData + (nextKey << 3) + 4);
    }
    out[0] = ((a0 * scale) + (((b0 - a0) * frac) >> 12)) >> shift;
    out[1] = ((a1 * scale) + (((b1 - a1) * frac) >> 12)) >> shift;
}
