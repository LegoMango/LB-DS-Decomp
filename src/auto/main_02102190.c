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

/* Sample a scalar animation channel at `frame` (12.12 fixed point) into `*out`.
 * Compressed key streams (bit 31 of `chanFlags`) decode a key index with a 2- or
 * 4-frame step and linearly blend the two neighbouring samples; with the loop flag
 * set the last key blends back toward the first instead. Its compressed-keyframe
 * dispatch has the same execution as Anim_ReadScaleAxisInterp / Anim_ReadRotationInterp. */
void Anim_ReadScalarInterp(s32 *out, s32 frame, void *info, void *anim) {
    u8 *keyData;
    unsigned key;
    u32 chanFlags;
    s32 b0, a0, a1, scale, shift;
    u32 endFrame;
    key = frame >> 12;
    keyData = (u8 *)anim + M2C_FIELD(info, u32 *, 4);
    chanFlags = M2C_FIELD(info, u32 *, 0);
    if (M2C_FIELD(anim, u16 *, 4) - 1 == (u32)(frame >> 12)) {
        if (chanFlags & ANIM_ROT_TIMING_MASK) {
            if (chanFlags & ANIM_ROT_HALF_STEP)
                key = (key & 1) + (key >> 1);
            else
                key = (key & 3) + (key >> 2);
        }
        if (M2C_FIELD(anim, u32 *, 8) & ANIM_FLAG_ROT_LOOP) {
            b0 = frame & ANIM_FRAME_FRACTION_MASK;
            if (chanFlags & ANIM_KEY_S16) {
                a0 = *(s16 *)(keyData + (key << 1));
                a1 = *(s16 *)keyData;
            } else {
                a0 = *(s32 *)(keyData + (key << 2));
                a1 = *(s32 *)keyData;
            }
            *out = a0 + ((b0 * (a1 - a0)) >> 12);
            return;
        }
        if (chanFlags & ANIM_KEY_S16)
            *out = *(s16 *)(keyData + (key << 1));
        else
            *out = *(s32 *)(keyData + (key << 2));
        return;
    }
    if (chanFlags & ANIM_ROT_TIMING_MASK) {
        endFrame = (chanFlags & ANIM_ROT_END_MASK) >> ANIM_ROT_END_SHIFT;
        if (chanFlags & ANIM_ROT_HALF_STEP) {
            if (key >= endFrame) {
                key = endFrame >> 1;
                goto base;
            }
            key = key >> 1;
            frame &= ANIM_ROT_HALF_FRAC_MASK;
            scale = 2;
            shift = 1;
        } else {
            if (key >= endFrame) {
                key = (key & 3) + (key >> 2);
                goto base;
            }
            key = key >> 2;
            frame &= ANIM_ROT_QUARTER_FRAC_MASK;
            scale = 4;
            shift = 2;
        }
    } else {
    base:
        frame &= ANIM_FRAME_FRACTION_MASK;
        scale = 1;
        shift = 0;
    }
    if (chanFlags & ANIM_KEY_S16) {
        a0 = *(s16 *)(keyData + (key << 1));
        b0 = *(s16 *)((s16 *)keyData + key + 1);
    } else {
        a0 = *(s32 *)(keyData + (key << 2));
        b0 = *(s32 *)((keyData + (key << 2)) + 4);
    }
    *out = ((a0 * scale) + (((b0 - a0) * frame) >> 12)) >> shift;
}
