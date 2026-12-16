/* 10 functions from 0x021025D4 to 0x021035C0 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_021357c0[];
extern u8 data_021357c1[];
extern u8 data_021357c2[];
extern u8 data_021357c3[];

/* Semantically identical to target (same execution/behavior). Remaining diff is compiler register allocation only (target saves r4-r10 with specific param homes; MWCC emits r3-r9), not fixable from C without changing semantics. */

u32 Anim_ReadColor555(u8 *base, u32 ctrl, s32 frame) {
    /* Sample one RGB555 colour from an animation key stream. `ctrl` is a
     * channel word: bit 29 embeds the colour directly, bit 30 selects a
     * two-key gradient, and bits 16..28 are the last frame covered. `frame`
     * is 12.12 fixed point, so its low bits pick a fractional blend of two
     * neighbouring colours. Green and red|blue are blended separately so a
     * carry cannot bleed between the colour fields.
     * Same execution as Anim_ReadColorIndexed, the byte-wide palette-index variant
     * in this file. */
    u32 last, ca, cb, ja, sub, green, rb;
    if (ctrl & ANIM_COLOR_DIRECT)
        return (u16)ctrl;
    base += (u16)ctrl;
    if (!(ctrl & ANIM_COLOR_TIMING_MASK))
        return ((u16 *)base)[frame];
    last = (ctrl & ANIM_COLOR_END_MASK) >> ANIM_COLOR_END_SHIFT;
    if (ctrl & ANIM_COLOR_HALF_STEP) {
        if (frame & 1) {
            if ((u32)frame > last)
                return *(u16 *)(base + (last & ~1) + 2);
            ctrl = (u32)frame >> 1;
            goto half;
        }
        return *(u16 *)(base + ((u32)frame & ~1));
    }
    sub = frame & 3;
    if (sub) {
        if ((u32)frame > last)
            return ((u16 *)(base + ((last >> 2) << 1)))[sub];
        if (frame & 1) {
            if (frame & 2) {
                ja = ((u32)frame >> 2) + 1;
                sub = (u32)frame >> 2;
            } else {
                ja = (u32)frame >> 2;
                sub = ja + 1;
            }
            ca = ((u16 *)base)[ja];
            cb = ((u16 *)base)[sub];
            green = ca & ANIM_RGB555_GREEN_MASK;
            rb = ca & ANIM_RGB555_RB_MASK;
            ca = green * 3;
            green = ca + (cb & ANIM_RGB555_GREEN_MASK);
            ca = rb * 3;
            rb = ca + (cb & ANIM_RGB555_RB_MASK);
            return (u16)(((rb >> 2) & ANIM_RGB555_RB_MASK) | ((green >> 2) & ANIM_RGB555_GREEN_MASK));
        }
        ctrl = (u32)frame >> 2;
        goto half;
    }
    return ((u16 *)base)[(u32)frame >> 2];
half:
    ca = ((u16 *)base)[ctrl];
    cb = ((u16 *)(base + ctrl * 2))[1];
    green = (ca & ANIM_RGB555_GREEN_MASK) + (cb & ANIM_RGB555_GREEN_MASK);
    rb = (ca & ANIM_RGB555_RB_MASK) + (cb & ANIM_RGB555_RB_MASK);
    return (u16)(((rb >> 1) & ANIM_RGB555_RB_MASK) | ((green >> 1) & ANIM_RGB555_GREEN_MASK));
}

u32 Anim_ReadColorIndexed(u8 *base, u32 ctrl, u32 frame) {
    /* Sample one byte-wide palette-index colour from an animation key stream.
     * `ctrl` is a channel word: bit 29 embeds the value directly, bit 30 selects
     * a two-key blend and bits 16..28 hold the last frame covered. `frame` is a
     * whole-keyframe index whose low bits pick a 1:1 or 3:1 blend of neighbouring
     * bytes. Same execution as Anim_ReadColor555, the u16 RGB555 variant in this
     * file (and the key-stream walk of Anim_ReadColorScalar). */
    u8 *keys;
    u32 i0;
    u32 last;
    u32 sampleA;
    if (ctrl & ANIM_COLOR_DIRECT)
        return (u16)ctrl;
    keys = base + (u16)ctrl;
    if (!(ctrl & ANIM_COLOR_TIMING_MASK))
        return keys[frame];
    last = (ctrl & ANIM_COLOR_END_MASK) >> ANIM_COLOR_END_SHIFT;
    if (ctrl & ANIM_COLOR_HALF_STEP) {
        if (frame & 1) {
            if (frame > last)
                return (keys + (last >> 1))[1];
            return (u16)((keys[frame >> 1] + (keys + (frame >> 1))[1]) >> 1);
        }
        return keys[frame >> 1];
    }
    if (frame & 3) {
        if (frame > last)
            return (keys + (last >> 2))[frame & 3];
        if (frame & 1) {
            if (frame & 2) {
                frame >>= 2;
                i0 = frame + 1;
            } else {
                i0 = frame >> 2;
                frame = i0 + 1;
            }
            sampleA = keys[i0];
            return (u16)((sampleA * 3 + keys[frame]) >> 2);
        }
        return (u16)((keys[frame >> 2] + (keys + (frame >> 2))[1]) >> 1);
    }
    return keys[frame >> 2];
}

void anim_keyed_binding_init_rgb555_color(void *binding, void *keyedGroup, void *owner) {
    /* Builds an RGB555-colour keyed-animation binding: clears its u16 index map,
     * stores the RGB555 colour-apply callback at +12 and the owner's entry count
     * at +25, then for each key of `keyedGroup` found in `owner`'s lookup table
     * records map[keyIndex] = nodeIndex | ANIM_BIND_PRESENT_FLAG; absent keys are
     * left cleared. Same execution as anim_keyed_binding_init_split_color and
     * anim_keyed_binding_init_transform (identical key-walk/binding build,
     * differing only in the group offsets and the apply callback stored at +12). */
    extern s32 key_table_find_index(void *, void *);
    extern void u16_array_fill(s32, void *, s32);
    extern s32 anim_binding_apply_rgb555_color_fn;
    s32 keyTableOffset;
    void *sourceKeyTable;
    u8 entryCount;
    u32 nodeIndex;
    void *lookupTable;
    u32 keyByteOffset;
    void *nullKey;
    s32 notFound;
    void *searchKey;
    s32 foundIndex;

    if (owner != NULL && (keyTableOffset = *(s32 *)((u8 *)owner + ANIM_OWNER_KEY_TABLE_OFF)) != 0) {
        lookupTable = (u8 *)owner + keyTableOffset;
    } else {
        lookupTable = NULL;
    }

    *(s32 *)((u8 *)binding + ANIM_BIND_APPLY_FN_OFF) = anim_binding_apply_rgb555_color_fn;
    entryCount = *(u8 *)((u8 *)owner + ANIM_OWNER_KEY_COUNT_OFF);
    *(u8 *)((u8 *)binding + ANIM_BIND_COUNT_OFF) = entryCount;
    u16_array_fill(0, (u8 *)binding + ANIM_BIND_INDEX_MAP_OFF, (s32)entryCount << 1);

    nodeIndex = 0;
    if (nodeIndex >= (u32) * (u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_COUNT_OFF)) {
        return;
    }

    keyByteOffset = nodeIndex;
    sourceKeyTable = (u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_TABLE_OFF;
    nullKey = (void *)nodeIndex;
    notFound = -1;

    do {
        if (sourceKeyTable != NULL && nodeIndex < *(volatile u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_COUNT_OFF)) {
            u8 *keyBlock = (u8 *)sourceKeyTable + *(u16 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_BLOCK_OFF);
            searchKey = (keyBlock + *(u16 *)(keyBlock + ANIM_KEYED_GROUP_KEYS_OFF)) + keyByteOffset;
        } else {
            searchKey = nullKey;
        }

        if (lookupTable == NULL) {
            foundIndex = notFound;
        } else {
            foundIndex = key_table_find_index((u8 *)lookupTable + 4, searchKey);
        }

        if (foundIndex >= 0) {
            *(s16 *)((u8 *)binding + ANIM_BIND_INDEX_MAP_OFF + (foundIndex << 1)) = (s16)(nodeIndex | ANIM_BIND_PRESENT_FLAG);
        }

        nodeIndex++;
        keyByteOffset += KEY_TABLE_KEY_BYTES;
    } while (nodeIndex < *(volatile u8 *)((u8 *)keyedGroup + ANIM_KEYED_GROUP_COLOR_KEY_COUNT_OFF));
}

void anim_apply_rgb555_color_channels(u32 *result, s32 *anim, u32 channelIndex) {
    /* Resolve the three packed RGB555 colour groups of one keyed animation node
     * at the object's current frame and pack them into result[1..3], carrying
     * each group's presence bit through. Same execution as
     * anim_apply_split_color_channels, which reads the split green/rb layout. */
    extern u32 Anim_ReadColor555(u8 *, u32, s32);
    u8 *nodeData = (u8 *)anim[ANIM_OBJ_NODE_DATA_INDEX];
    s32 frame = anim[ANIM_OBJ_FRAME_INDEX] >> ANIM_FRAME_SHIFT;
    u32 *channels;
    u8 *keyTable;
    u32 colorA, colorB;
    keyTable = nodeData + ANIM_NODE_KEY_TABLE_OFF;
    if (keyTable && (u32)(u16)channelIndex < (u32)nodeData[ANIM_NODE_KEY_COUNT]) {
        u8 *keyBlock = keyTable + *(u16 *)(nodeData + ANIM_NODE_KEY_BLOCK_OFF);
        channels = (u32 *)(keyBlock + 4 + *(u16 *)keyBlock * (u16)channelIndex);
    } else
        channels = 0;
    colorA = Anim_ReadColor555(nodeData, channels[0], frame);
    colorB = Anim_ReadColor555(nodeData, channels[1], frame);
    result[1] = colorA | (colorB << 16) | ((u32)((result[1] & ANIM_COLOR_PRESENCE_BIT) != 0) << 15);
    colorA = Anim_ReadColor555(nodeData, channels[3], frame);
    colorB = Anim_ReadColor555(nodeData, channels[2], frame);
    result[2] = colorB | (colorA << 16) | ((u32)((result[2] & ANIM_COLOR_PRESENCE_BIT) != 0) << 15);
    colorB = Anim_ReadColorIndexed(nodeData, channels[4], frame);
    result[3] = (result[3] & ~ANIM_COLOR_INDEXED_MASK) | (colorB << 16);
}

s32 Anim_ReadColorScalar(u8 *keys, u32 ctrl, s32 off, u32 frame) {
    /* Sample one signed scalar keyframe (s32, or s16 when bit 28 is set), blending
     * two neighbouring keys with a 1:1 or 3:1 weight when a sparse frame lands
     * between them. `off` doubles as the literal value when the channel is direct.
     * Same execution as Anim_ReadColorSplit, which reads the same sparse key
     * layout but packs two s16 halves into a colour. */
    u32 last, i0;
    s32 sampleA, sampleB;
    if (ctrl & ANIM_SCALAR_DIRECT)
        return off;
    keys += off;
    if (ctrl & ANIM_SCALAR_TIMING_MASK) {
        last = (u16)ctrl;
        if (ctrl & ANIM_SCALAR_HALF_STEP) {
            if (frame & 1) {
                if (frame > last) {
                    frame = (last >> 1) + 1;
                    goto single;
                }
                frame >>= 1;
                goto average;
            }
            frame >>= 1;
            goto single;
        }
        if (frame & 3) {
            if (frame > last) {
                frame = (frame & 3) + (last >> 2);
                goto single;
            }
            if (frame & 1) {
                if (frame & 2) {
                    frame >>= 2;
                    i0 = frame + 1;
                } else {
                    i0 = frame >> 2;
                    frame = i0 + 1;
                }
                if (!(ctrl & ANIM_SCALAR_KEY_S16)) {
                    sampleA = ((s32 *)keys)[i0];
                    sampleB = ((s32 *)keys)[frame];
                } else {
                    sampleA = ((s16 *)keys)[i0];
                    sampleB = ((s16 *)keys)[frame];
                }
                sampleA *= 3;
                return (sampleA + sampleB) >> 2;
            }
            frame >>= 2;
            goto average;
        }
        frame >>= 2;
    }
single:
    if (ctrl & ANIM_SCALAR_KEY_S16)
        return ((s16 *)keys)[frame];
    else
        return ((s32 *)keys)[frame];
average:
    if (ctrl & ANIM_SCALAR_KEY_S16) {
        sampleA = ((s16 *)keys)[frame];
        sampleB = (((s16 *)keys) + frame)[1];
    } else {
        sampleA = ((s32 *)keys)[frame];
        sampleB = (((s32 *)keys) + frame)[1];
    }
    return (sampleA + sampleB) >> 1;
}

u32 Anim_ReadColorSplit(u8 *keys, u32 ctrl, s32 off, u32 frame) {
    /* Sample a colour key from an animation stream that stores red|blue and
     * green as separate s16 halves of each 4-byte key, so blending cannot carry
     * between the fields. Same execution as Anim_ReadColor555, which masks the
     * same fields out of a packed RGB555 u16 instead. */
    u32 last, ja;
    s32 greenA, greenB, rbA, rbB;
    if (ctrl & ANIM_COLOR_DIRECT)
        return off;
    keys += off;
    if (ctrl & ANIM_COLOR_TIMING_MASK) {
        last = (u16)ctrl;
        if (ctrl & ANIM_COLOR_HALF_STEP) {
            if (frame & 1) {
                if (frame > last) {
                    frame = (last >> 1) + 1;
                    goto single;
                }
                ja = frame >> 1;
                goto average;
            }
            frame >>= 1;
            goto single;
        }
        if (frame & 3) {
            if (frame > last) {
                frame = (frame & 3) + (last >> 2);
                goto single;
            }
            if (frame & 1) {
                if (frame & 2) {
                    frame >>= 2;
                    ctrl = frame + 1;
                } else {
                    ctrl = frame >> 2;
                    frame = ctrl + 1;
                }
                greenA = *(s16 *)(keys + ctrl * 4 + 2);
                rbA = *(s16 *)(keys + ctrl * 4);
                greenB = *(s16 *)(keys + frame * 4 + 2);
                rbB = *(s16 *)(keys + frame * 4);
                greenA *= 3;
                rbA *= 3;
                return (u16)((rbA + rbB) >> 2) | (((greenA + greenB) >> 2) << 16);
            }
            ja = frame >> 2;
            goto average;
        }
        frame >>= 2;
    }
single:
    return ((s32 *)keys)[frame];
average:
    greenA = (((s16 *)keys) + ja * 2)[1];
    greenB = (((s16 *)keys) + ja * 2)[3];
    rbA = *(s16 *)(keys + ja * 4);
    rbB = (((s16 *)keys) + ja * 2)[2];
    return (u16)((rbA + rbB) >> 1) | (((greenA + greenB) >> 1) << 16);
}

/* Sample the colour-control channels of the animation node's channelIndex-th keyed
 * record at `frame` and store the three resulting colour groups in `result`, with a
 * default/presence bit in result[0]. The first and last pairs use the scalar colour
 * sampler, the middle pair the split green/rb sampler; a channel left at its default
 * value sets a result bit instead of a field. Same execution as anim_apply_rgb555_color_channels, the
 * RGB555 variant of this pass (and the samplers share their key-stream walk).
 */
void anim_apply_split_color_channels(u8 *nodeData, u32 channelIndex, u32 frame, u32 *result) {
    extern u32 Anim_ReadColorSplit(u8 *, u32, s32, u32);
    u8 *channelTable;
    u32 resultFlags, colorA, colorB;
    u32 *channels;   /* five (control, offset) pairs */
    u8 *keyBlock;
    channelTable = nodeData + ANIM_NODE_KEY_TABLE_OFF;
    if (channelTable && channelIndex < (u32)nodeData[ANIM_NODE_KEY_COUNT]) {
        keyBlock = channelTable + *(u16 *)(nodeData + ANIM_NODE_KEY_BLOCK_OFF);
        channels = (u32 *)(keyBlock + 4 + *(u16 *)keyBlock * channelIndex);
    } else
        channels = 0;
    resultFlags = *result;
    colorA = Anim_ReadColorScalar(nodeData, channels[6], channels[7], frame);
    colorB = Anim_ReadColorScalar(nodeData, channels[8], channels[9], frame);
    if (!colorA && !colorB)
        resultFlags |= ANIM_COLOR_RESULT_SECOND_ZERO;
    else {
        result[9] = colorA;
        result[10] = colorB;
        resultFlags &= ~ANIM_COLOR_RESULT_SECOND_ZERO;
    }
    colorB = Anim_ReadColorSplit(nodeData, channels[4], channels[5], frame);
    if (colorB == ANIM_COLOR_SPLIT_NONE)
        resultFlags |= ANIM_COLOR_RESULT_SPLIT_NONE;
    else {
        ((u16 *)result)[16] = colorB;
        ((u16 *)result)[17] = colorB >> 16;
        resultFlags &= ~ANIM_COLOR_RESULT_SPLIT_NONE;
    }
    colorA = Anim_ReadColorScalar(nodeData, channels[0], channels[1], frame);
    colorB = Anim_ReadColorScalar(nodeData, channels[2], channels[3], frame);
    if (colorA == ANIM_COLOR_SCALAR_DEFAULT && colorB == ANIM_COLOR_SCALAR_DEFAULT)
        resultFlags |= ANIM_COLOR_RESULT_FIRST_DEFAULT;
    else {
        result[6] = colorA;
        result[7] = colorB;
        resultFlags &= ~ANIM_COLOR_RESULT_FIRST_DEFAULT;
    }
    *result = resultFlags;
}
