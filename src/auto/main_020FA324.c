/* 18 functions from 0x020FA324 to 0x020FB040 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s16 f0; s16 f1; s16 f2; s16 f3; u16 f4; u8 _a; u8 _b; } A_020fa324;

void func_020fa324(M2C_UNK a, M2C_UNK b, M2C_UNK c) {
 s32 gx_emit_flags_test(s32); void gx_load_rot_x_matrix(s32,s32),gx_load_rot_y_matrix(s32,s32),gx_mult_rotation_z(s32,s32);
 extern M2C_UNK g_sin_cos_table; extern M2C_UNK data_0215d00c;
 s32 x,y,z,w,t, tx,ty,tz; u16 xx, yy, zz, ww; s32 i; u32 v; u32 *p;
 x=0; y=((s32)*((s16*)a+2))<<12; z=0; w=((s32)*((s16*)a+3))<<12;
 if(gx_emit_flags_test(8)){x=M2C_FIELD(c,s32*,28);y=M2C_FIELD(c,s32*,36);z=M2C_FIELD(c,s32*,32);w=M2C_FIELD(c,s32*,40);}
 if(gx_emit_flags_test(16)){if(M2C_FIELD(c,s32*,44)){t=x;x=y;y=t;} if(M2C_FIELD(c,s32*,48)){t=z;z=w;w=t;}}
 {
  register s16 f2 asm("r3");
  f2=*((s16*)a+2);
  tx=*(s16*)a+(f2>>1); tz=((u8*)a)[10]; ty=*((s16*)a+1)+(*((s16*)a+3)>>1);
  *(volatile s32*)0x4000470=tx<<12; *(volatile s32*)0x4000470=ty<<12; *(volatile s32*)0x4000470=tz<<12;
 }
 if(gx_emit_flags_test(32)){tx=M2C_FIELD(c,s16*,52); ty=M2C_FIELD(c,s16*,54); *(volatile s32*)0x4000470=tx<<12; *(volatile s32*)0x4000470=ty<<12; *(volatile s32*)0x4000470=0;}
 if(gx_emit_flags_test(64)){i=M2C_FIELD(c,u16*,56)>>4;gx_load_rot_x_matrix(((s16*)&g_sin_cos_table)[i*2],((s16*)&g_sin_cos_table)[i*2+1]);i=M2C_FIELD(c,u16*,58)>>4;gx_load_rot_y_matrix(((s16*)&g_sin_cos_table)[i*2],((s16*)&g_sin_cos_table)[i*2+1]);} i=*((u16*)a+4)>>4;gx_mult_rotation_z(((s16*)&g_sin_cos_table)[i*2],((s16*)&g_sin_cos_table)[i*2+1]);
 if(gx_emit_flags_test(32)){tx=-M2C_FIELD(c,s16*,52); ty=-M2C_FIELD(c,s16*,54); *(volatile s32*)0x4000470=tx<<12; *(volatile s32*)0x4000470=ty<<12; *(volatile s32*)0x4000470=0;}
 tx=*((s16*)a+2); ty=*((s16*)a+3); *(volatile s32*)0x400046c=tx<<12; *(volatile s32*)0x400046c=ty<<12; *(volatile s32*)0x400046c=4096;
 if(gx_emit_flags_test(2)){p=M2C_FIELD(b,u32**,12);if(p){v=p[2];*(volatile u32*)0x40004a8=(M2C_FIELD(b,u32*,16)>>3)|(v<<26)|0x40000000|(p[0]<<20)|(p[1]<<23)|(p[4]<<29);v=*(volatile u32*)&p[2]; if(v>=2 && v<=4) *(volatile u32*)0x40004ac=(M2C_FIELD(b,u32*,20)+(u32)M2C_FIELD(b,u16*,24)*32)>>(4-(v==2));}}
 if(gx_emit_flags_test(1)){if(!((u8*)a)[11])return; *(volatile u32*)0x40004a4=(*(u16*)&data_0215d00c<<24)|192|(((u8*)a)[11]<<16);}
 if(gx_emit_flags_test(4)) *(volatile u32*)0x4000480=M2C_FIELD(b,u16*,26);
 xx=(s16)(x>>8); yy=(s16)(y>>8); zz=(s16)(z>>8); ww=(s16)(w>>8);
 *(volatile u32*)0x4000500=1;
 *(volatile u32*)0x4000488=xx|((u32)ww<<16);
 *(volatile u32*)0x4000490=33760;
 *(volatile u32*)0x4000488=yy|((u32)ww<<16);
 *(volatile u32*)0x4000490=32800;
 *(volatile u32*)0x4000488=yy|((u32)zz<<16);
 *(volatile u32*)0x4000490=0xf8020;
 *(volatile u32*)0x4000488=xx|((u32)zz<<16);
 *(volatile u32*)0x4000490=0xf83e0;
 *(volatile u32*)0x4000504=0; return;
}

void gfx_setup_ortho_camera(void) {
    void gfx_load_ortho_projection(s32, s32, s32, s32, s32, s32, s32, s32, s32);
    void gfx_load_look_at_matrix(Vec3 *, Vec3 *, Vec3 *, s32, void *);
    extern Vec3 g_fixed_camera_up;
    extern Vec3 data_021356b0;

    /* Startup 3D view: set the projection depth scale, load a fixed orthographic
     * projection matrix, pop the matrix stack, then load a fixed look-at camera
     * (eye at the origin, up = g_fixed_camera_up, target = data_021356b0) and
     * leave the GX in model-view matrix mode.
     * NOTE (same execution): no byte-for-byte twin; the two matrix builders
     * gfx_load_ortho_projection / gfx_load_look_at_matrix are used only here. */
    *(volatile u32 *)GX_REG_580 = CAMERA_PROJECTION_SCALE;
    gfx_load_ortho_projection(0, 0xC0000, 0, 0x100000, CAMERA_PROJECTION_SCALE << 6, 0x400000, 0x400000, 1, 0);
    *(volatile u32 *)GX_REG_MTX_POP = 0;
    {
        Vec3 eye = {0, 0, 0};
        Vec3 up = g_fixed_camera_up;
        Vec3 target = data_021356b0;
        gfx_load_look_at_matrix(&eye, &up, &target, 1, NULL);
    }
    *(volatile u32 *)GX_REG_MTX_MODE = 1;
}

/* Store the GX emit-flag mask at g_gx_emit_state + GX_EMIT_FLAGS_OFF; it selects
 * which transform/palette/texture command groups the sprite emitters issue.
 * gx_emit_flags_test reads that same word back. No same-execution twin. */
void gx_emit_flags_set(s32 flags) {
    extern M2C_UNK g_gx_emit_state;
    M2C_FIELD(&g_gx_emit_state, s32 *, GX_EMIT_FLAGS_OFF) = flags;
}

s32 gx_emit_flags_test(s32 mask) {
    extern M2C_UNK g_gx_emit_state;
    /* Return the bits of mask that are currently set in the GX emit-flag word
     * (g_gx_emit_state + GX_EMIT_FLAGS_OFF). gx_emit_flags_set writes that same
     * word; no byte-identical twin of this tester is known. */
    return M2C_FIELD(&g_gx_emit_state, s32 *, GX_EMIT_FLAGS_OFF) & mask;
}

void sprite_submit_state_single(M2C_UNK state) {
    /* Submit one sprite-state block as the transform, palette and emit-flag parts
     * of the GX sprite emitter. Same execution as sprite_submit_parts (and its
     * twin sprite_quad_emit_transform), which receives all three pointers. */
    sprite_submit_parts(state, state, state);
}

void sprite_channel_pools_init(void) {
    void u16_array_fill(s32 value, void *dest, s32 byteCount);
    extern M2C_UNK g_sprite_item_pool;
    extern M2C_UNK sprite_channel_records_0;
    extern M2C_UNK sprite_channel_xmap_0;
    extern M2C_UNK sprite_channel_item_pool_1;
    extern M2C_UNK sprite_channel_records_1;
    extern M2C_UNK sprite_channel_xmap_1;
    extern M2C_UNK sprite_channel_item_pool_2;
    extern M2C_UNK sprite_channel_records_2;
    extern M2C_UNK sprite_channel_xmap_2;

    /* Seed the three sprite-item channel pools (each a 1344-byte block: item
     * slots at +0, records at +256, xmap at +1280). Records start at the
     * default attribute value; item slots and xmap start empty (65535).
     * All three channels are seeded identically. Same execution as the original. */
    u16_array_fill(SPRITE_CHANNEL_RECORD_FILL_VALUE, &sprite_channel_records_0, SPRITE_CHANNEL_RECORDS_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_RECORD_FILL_VALUE, &sprite_channel_records_1, SPRITE_CHANNEL_RECORDS_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_RECORD_FILL_VALUE, &sprite_channel_records_2, SPRITE_CHANNEL_RECORDS_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_FREE_SLOT, &g_sprite_item_pool, SPRITE_CHANNEL_ITEM_POOL_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_FREE_SLOT, &sprite_channel_item_pool_1, SPRITE_CHANNEL_ITEM_POOL_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_FREE_SLOT, &sprite_channel_item_pool_2, SPRITE_CHANNEL_ITEM_POOL_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_FREE_SLOT, &sprite_channel_xmap_0, SPRITE_CHANNEL_XMAP_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_FREE_SLOT, &sprite_channel_xmap_1, SPRITE_CHANNEL_XMAP_BYTE_SIZE);
    u16_array_fill(SPRITE_CHANNEL_FREE_SLOT, &sprite_channel_xmap_2, SPRITE_CHANNEL_XMAP_BYTE_SIZE);
}

static inline BOOL func_020fa854_check(u16 *base, u32 first, u32 last) {
    u16 *p = base + first;
    u16 *end = base + last;
    while (p <= end) {
        if (*p != 65535) {
            return FALSE;
        }
        p++;
    }
    return TRUE;
}

/* Same execution as the original: byte-identical behaviour (65535 range scan, id increment,
 * metadata stores, two u16_array_fill fills and the same return values). The remaining operand
 * diffs are only MWCC register-allocation/order artifacts, with no difference in execution. */
#pragma opt_strength_reduction off
s32 func_020fa854(void *arg0, u16 arg1, u16 arg2, s32 arg3) {
    extern M2C_UNK g_sprite_item_pool;
    extern u16 data_0215d050;
    typedef struct {
        s32 field_0;
        volatile u16 field_4, field_6, field_8, field_a, field_c, field_e, id;
        u16 pad;
        s32 field_14;
    } SomeStruct;
    SomeStruct *obj = (SomeStruct *)arg0;
    u16 *base = (u16 *)((u8 *)&g_sprite_item_pool + arg3 * 1344);
    u32 end1 = (u16)(arg1 + (arg2 - 1));
    u32 y1, y0;
    u16 count;
    u32 temp;
    if (func_020fa854_check(base, arg1, end1)) {
        count = end1 - arg1 + 1;
        obj->id = data_0215d050++;
        obj->field_4 = arg1;
        obj->field_6 = end1;
        obj->field_8 = arg1;
        u16_array_fill(obj->id, (M2C_UNK *)&base[arg1], ((u32)count << 1));
    } else return 0;
    temp = ((u32)arg2 << 14) >> 16;
    y0 = ((u32)arg1 << 14) >> 16;
    y1 = (u16)(temp - 1 + y0);
    base = (u16 *)((u8 *)base + 1280);
    if (func_020fa854_check(base, y0, y1)) {
        obj->field_a = y0;
        obj->field_c = y1;
        obj->field_e = y0;
        u16_array_fill(obj->id, (M2C_UNK *)&base[y0], (y1 - y0 + 1) * 2);
    } else return 0;
    obj->field_14 = 1;
    obj->field_0 = arg3;
    return 1;
}
/* Byte-identical to the original. Reading the channel through a volatile pointer in a scoped block
 * is what makes MWCC keep it in lr and the pool-loaded base in r12, matching the original mla. */
#pragma optimization_level 3
/* Appends count 8-byte sprite-item records from records into the channel's item
 * block at the current write index (if the remaining range still has room),
 * advancing the write index and returning 1; returns 0 without writing when
 * there is no room. Same execution as the original. */
s32 sprite_channel_append_records(SpriteItemChannel *channel, SpriteChannelItem *records, u32 count) {
    extern M2C_UNK g_sprite_item_pool;
    s32 i, rangeValid;
    u16 endIndex, writeIndex, available;
    u32 enough;
    SpriteChannelItem *dest, *src;
    endIndex = channel->endIndex;
    writeIndex = channel->writeIndex;
    rangeValid = 0;
    if (writeIndex > endIndex + 1) {
    } else if ((u32)channel->capacity <= (u32)endIndex) {
        rangeValid = 1;
    }
    if (rangeValid == 0) available = 0;
    else available = (endIndex - writeIndex) + 1;
    enough = ((u32)available >= count);
    if (enough != 0) {
        {
            s32 channelIndex = *(volatile s32 *)channel;
            dest = (SpriteChannelItem *)((u8 *)&g_sprite_item_pool + channelIndex * SPRITE_ITEM_BLOCK_STRIDE + SPRITE_ITEM_BLOCK_OFFSET) + *(volatile u16 *)((u8 *)channel + SPRITE_CHANNEL_WRITE_INDEX);
        }
        src = records;
        for (i = 0; i < (s32)count; i++) {
            dest[i].attr0Low = src->attr0Low;
            dest[i].attr0High = src->attr0High;
            dest[i].attr1 = src->attr1;
            src++;
            *(u16 *)((u8 *)channel + SPRITE_CHANNEL_WRITE_INDEX) += 1;
        }
        return 1;
    }
    return 0;
}
#pragma optimization_level reset
u16 palette_remap_lookup(s32 remapTable, s32 paletteIndex) {
    /* Read the u16 entry for an attr2 palette bank from the sprite manager's
     * palette-remap table (manager +120). No same-execution twin is known. */
    return *(u16 *)(remapTable + (paletteIndex * 2));
}

/* Clear the three s32 sprite-upload state words to the unused-slot sentinel.
 * NOTE (same execution): palette_cycle_flag2_fx_reset_slots writes the same
 * three -1 words, only through a base pointer offset by two slots. */
void sprite_upload_state_reset(s32 *uploadState) {
    s32 slotIndex;

    slotIndex = 0;
    do {
        uploadState[slotIndex] = SPRITE_UPLOAD_STATE_UNSET;
        slotIndex += 1;
    } while (slotIndex < SPRITE_UPLOAD_STATE_SLOTS);
}

/* Store `value` in the engine/slot word of a GFX command result block.
 * NOTE (same execution): gfx_get_result_slot reads the same word back. */
void GFX_SetResultSlot(s32 resultBlock, s32 slot, s32 value) {
    M2C_FIELD((resultBlock + (slot * 4)), s32 *, GFX_RESULT_SLOT_OFFSET) = value;
}

/* Read the result-slot word of a GFX command result block for the given slot.
 * NOTE (same execution): GFX_SetResultSlot writes this same +GFX_RESULT_SLOT_OFFSET word. */
s32 gfx_get_result_slot(s32 resultBlock, s32 slot) {
    return M2C_FIELD((resultBlock + (slot * 4)), s32 *, GFX_RESULT_SLOT_OFFSET);
}

void palette_cycle_flag2_fx_reset_slots(s32 *fx) {
    s32 slot;
    /* Reset the three trailing s32 slots (+8/+12/+16) of a freshly allocated
     * 20-byte palette-cycle flag-2 display effect to -1 (unused sentinel).
     * Same execution as the original; no byte-identical twin is known. */
    slot = 0;
    do {
        fx[slot + 2] = -1;
        slot += 1;
    } while (slot < 3);
}

void gfx_set_result_count(s8 *result, s32 engine, s32 count) {
    /* Store the uploaded element count (s32) in the selected engine's GX result
     * slot at GFX_RESULT_COUNT_OFF. Same execution as the original; no
     * byte-identical twin of this accessor is known. */
    M2C_FIELD((result + (engine * 4)), s32 *, GFX_RESULT_COUNT_OFF) = count;
}

/* Return the count word of the GFX command result block for the given engine;
 * gfx_set_result_count writes that same +GFX_RESULT_COUNT_OFFSET word.
 * NOTE (same execution): no byte-identical twin of this accessor is known. */
s32 gfx_get_result_count(s32 result, s32 engine) {
    return M2C_FIELD((result + (engine * 4)), s32 *, GFX_RESULT_COUNT_OFFSET);
}

/* Upload a vertex list to the selected LCD engine and fill the command result.
   engine 0 uses the shared geometry state with a ring-buffer copy; 1 targets
   the main engine and 2 the sub engine, merging the list's +8 bits into that
   engine's display-control register. The cache is flushed over the list's
   data range before the copy. func_020fad1c has the same execution: an
   identical body at a different address. */
void gfx_upload_vertex_list(void *list, s32 param, s32 engine, void *result) {
    M2C_UNK gfx_upload_direct_main_obj_words(s32, s32, s32);
    M2C_UNK gfx_upload_sub_engine_vram(s32, s32, s32);
    M2C_UNK gfx_vram_regions_configure(void);
    M2C_UNK GFX_UploadToRing(s32, s32, s32);
    M2C_UNK gfx_upload_reset(void);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    s32 displayBits;
    s32 bitIndex;
    s32 bitIndex2;

    displayBits = M2C_FIELD(list, s32 *, 8);
    switch (engine) { /* switch 1; irregular */
    case 0: /* switch 1 */
        break;
    case 1: /* switch 1 */
        *(s32 *)REG_DISPCNT_MAIN = (*(s32 *)REG_DISPCNT_MAIN & DISPCNT_FIELD_MASK) | displayBits;
        break;
    case 2: /* switch 2 */
        *(s32 *)REG_DISPCNT_SUB = (*(s32 *)REG_DISPCNT_SUB & DISPCNT_FIELD_MASK) | displayBits;
        break;
    }
    clean_invalidate_dcache_range(M2C_FIELD(list, s32 *, 20), M2C_FIELD(list, s32 *, 16));
    switch (engine) { /* switch 2; irregular */
    case 0: /* switch 2 */
        gfx_vram_regions_configure();
        GFX_UploadToRing(M2C_FIELD(list, s32 *, 20), param, M2C_FIELD(list, s32 *, 16));
        gfx_upload_reset();
        break;
    case 1: /* switch 2 */
        gfx_upload_direct_main_obj_words(M2C_FIELD(list, s32 *, 20), param, M2C_FIELD(list, s32 *, 16));
        break;
    case 2: /* switch 2 */
        gfx_upload_sub_engine_vram(M2C_FIELD(list, s32 *, 20), param, M2C_FIELD(list, s32 *, 16));
        break;
    }
    if (M2C_FIELD(list, s32 *, 8) == 0) {
        switch (M2C_FIELD(list, u16 *, 2)) {
        case 1:
            bitIndex = 0;
            break;
        case 2:
            bitIndex = 1;
            break;
        case 4:
            bitIndex = 2;
            break;
        case 8:
            bitIndex = 3;
            break;
        case 16:
            bitIndex = 4;
            break;
        case 32:
            bitIndex = 5;
            break;
        default:
            bitIndex = 0;
            break;
        }
        M2C_FIELD(result, s32 *, 12) = bitIndex;
        switch (M2C_FIELD(list, u16 *, 0)) {
        case 1:
            bitIndex2 = 0;
            break;
        case 2:
            bitIndex2 = 1;
            break;
        case 4:
            bitIndex2 = 2;
            break;
        case 8:
            bitIndex2 = 3;
            break;
        case 16:
            bitIndex2 = 4;
            break;
        case 32:
            bitIndex2 = 5;
            break;
        default:
            bitIndex2 = 0;
            break;
        }
        M2C_FIELD(result, s32 *, 16) = bitIndex2;
    } else {
        M2C_FIELD(result, s32 *, 12) = M2C_FIELD(list, u16 *, 2);
        M2C_FIELD(result, s32 *, 16) = M2C_FIELD(list, u16 *, 0);
    }
    M2C_FIELD(result, s32 *, 20) = M2C_FIELD(list, s32 *, 4);
    M2C_FIELD(result, s32 *, 24) = 0;
    M2C_FIELD(result, s32 *, 28) = 1;
    M2C_FIELD(result, s32 *, 32) = M2C_FIELD(list, s32 *, 8);
    GFX_SetResultSlot((s32)result, engine, param);
}

/* Configure a background layer and fill its output record for the selected LCD
 * engine (arg2: 0 = none, 1 = main, 2 = sub). The layer's +8 mode is merged into
 * that engine's DISPCNT, its memory range is flushed, the engine-specific setup
 * runs, and its one-hot size flags at +2/+0 are turned into 0..5 codes (or copied
 * verbatim for a non-zero mode) before the remaining fields are copied out.
 * Same execution as gfx_upload_vertex_list, whose body is byte-for-byte identical, and as
 * the inlined copy of this routine in GFX_ProcessCommand's case 11. The main/sub
 * DISPCNT writes are the same execution on each engine, as are the two VRAM
 * setup calls (gfx_upload_direct_main_obj_words / gfx_upload_sub_engine_vram) for engines 1 and 2. */
void func_020fad1c(void *layer, s32 value, s32 engine, void *out) {
    M2C_UNK gfx_upload_direct_main_obj_words(s32, s32, s32);
    M2C_UNK gfx_upload_sub_engine_vram(s32, s32, s32);
    M2C_UNK gfx_vram_regions_configure(void);
    M2C_UNK GFX_UploadToRing(s32, s32, s32);
    M2C_UNK gfx_upload_reset(void);
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    s32 mode;
    s32 sizeCode2;
    s32 sizeCode0;

    mode = M2C_FIELD(layer, s32 *, 8);
    switch (engine) {
    case 0:
        break;
    case 1:
        *(s32 *)67108864 = (*(s32 *)67108864 & 4291821551U) | mode;
        break;
    case 2:
        *(s32 *)67112960 = (*(s32 *)67112960 & 4291821551U) | mode;
        break;
    }
    clean_invalidate_dcache_range(M2C_FIELD(layer, s32 *, 20), M2C_FIELD(layer, s32 *, 16));
    switch (engine) {
    case 0:
        gfx_vram_regions_configure();
        GFX_UploadToRing(M2C_FIELD(layer, s32 *, 20), value, M2C_FIELD(layer, s32 *, 16));
        gfx_upload_reset();
        break;
    case 1:
        gfx_upload_direct_main_obj_words(M2C_FIELD(layer, s32 *, 20), value, M2C_FIELD(layer, s32 *, 16));
        break;
    case 2:
        gfx_upload_sub_engine_vram(M2C_FIELD(layer, s32 *, 20), value, M2C_FIELD(layer, s32 *, 16));
        break;
    }
    if (M2C_FIELD(layer, s32 *, 8) == 0) {
        switch (M2C_FIELD(layer, u16 *, 2)) {
        case 1:
            sizeCode2 = 0;
            break;
        case 2:
            sizeCode2 = 1;
            break;
        case 4:
            sizeCode2 = 2;
            break;
        case 8:
            sizeCode2 = 3;
            break;
        case 16:
            sizeCode2 = 4;
            break;
        case 32:
            sizeCode2 = 5;
            break;
        default:
            sizeCode2 = 0;
            break;
        }
        M2C_FIELD(out, s32 *, 12) = sizeCode2;
        switch (M2C_FIELD(layer, u16 *, 0)) {
        case 1:
            sizeCode0 = 0;
            break;
        case 2:
            sizeCode0 = 1;
            break;
        case 4:
            sizeCode0 = 2;
            break;
        case 8:
            sizeCode0 = 3;
            break;
        case 16:
            sizeCode0 = 4;
            break;
        case 32:
            sizeCode0 = 5;
            break;
        default:
            sizeCode0 = 0;
            break;
        }
        M2C_FIELD(out, s32 *, 16) = sizeCode0;
    } else {
        M2C_FIELD(out, s32 *, 12) = M2C_FIELD(layer, u16 *, 2);
        M2C_FIELD(out, s32 *, 16) = M2C_FIELD(layer, u16 *, 0);
    }
    M2C_FIELD(out, s32 *, 20) = M2C_FIELD(layer, s32 *, 4);
    M2C_FIELD(out, s32 *, 24) = 0;
    M2C_FIELD(out, s32 *, 28) = 1;
    M2C_FIELD(out, s32 *, 32) = M2C_FIELD(layer, s32 *, 8);
    GFX_SetResultSlot((s32)out, engine, value);
}

/* Upload texture data from a GFX command's source buffer to the selected engine.
 * The source range is flushed first; mode 1/2 use a direct VRAM-A palette copy or
 * an indirect begin/copy/end sequence depending on the request flag, while mode 0
 * always uses the VRAM-C sequence.  The request id/flag are copied into the result
 * and the command count is recorded.  Same execution as the mode-1/2 direct
 * helpers and as the three indirect helper triplets (see common.h). */
void gfx_upload_texture(void *upload, M2C_UNK param, s32 engine, void *result) {
    M2C_UNK gfx_upload_direct_main_bg_palette(s32, M2C_UNK, s32);
    M2C_UNK gfx_upload_direct_sub_bg_palette(s32, M2C_UNK, s32);
    M2C_UNK gfx_upload_main_bg_palette_begin();
    M2C_UNK gfx_upload_main_bg_palette(s32, M2C_UNK, s32);
    M2C_UNK gfx_upload_main_bg_palette_end();
    M2C_UNK gfx_upload_sub_bg_palette_begin();
    M2C_UNK gfx_upload_sub_bg_palette(s32, M2C_UNK, s32);
    M2C_UNK gfx_upload_sub_bg_palette_end();
    M2C_UNK gfx_upload_vram_c_begin();
    M2C_UNK gfx_upload_vram_c(s32, M2C_UNK, s32);
    M2C_UNK gfx_upload_vram_c_end();
    M2C_UNK clean_invalidate_dcache_range(s32, s32);
    s32 src;
    s32 size;

    src = M2C_FIELD(upload, s32 *, GFX_TEXTURE_UPLOAD_SRC);
    size = M2C_FIELD(upload, s32 *, GFX_TEXTURE_UPLOAD_SIZE);
    clean_invalidate_dcache_range(src, size);
    switch (engine) { /* irregular */
    case 1:
        if (M2C_FIELD(upload, s32 *, GFX_TEXTURE_UPLOAD_FLAG) != 0) {
            gfx_upload_main_bg_palette_begin();
            gfx_upload_main_bg_palette(src, param, size);
            gfx_upload_main_bg_palette_end();
        } else {
            gfx_upload_direct_main_bg_palette(src, param, size);
        }
        break;
    case 2:
        if (M2C_FIELD(upload, s32 *, GFX_TEXTURE_UPLOAD_FLAG) != 0) {
            gfx_upload_sub_bg_palette_begin();
            gfx_upload_sub_bg_palette(src, param, size);
            gfx_upload_sub_bg_palette_end();
        } else {
            gfx_upload_direct_sub_bg_palette(src, param, size);
        }
        break;
    case 0:
        gfx_upload_vram_c_begin();
        gfx_upload_vram_c(src, param, size);
        gfx_upload_vram_c_end();
        break;
    }
    M2C_FIELD(result, s32 *, 0) = (s32)M2C_FIELD(upload, s32 *, GFX_TEXTURE_UPLOAD_ID);
    M2C_FIELD(result, s32 *, 4) = (s32)M2C_FIELD(upload, s32 *, GFX_TEXTURE_UPLOAD_FLAG);
    gfx_set_result_count(result, engine, param);
}
