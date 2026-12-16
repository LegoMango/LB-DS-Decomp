/* 25 functions from 0x02024BD8 to 0x02025B44 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u32 attr;
    u16 tile;
    u16 pad;
} SpriteInit;
extern SpriteInit data_02151484[128];
extern u8 data_02151344;

/* Video-mode 4 display setup: fill the shadow OAM with a 3x4 grid of sprites,
 * flush d-cache, upload it, release the VRAM locks, reprogram the VRAM banks
 * and sub-screen BG mode, then finish the sub-screen BG2 control word.
 * No other game function shares this execution. */
void gfx_setup_display_mode_4(void) {
    void clean_invalidate_dcache_range(void *, s32);
    void gfx_upload_direct_sub_oam(void *, s32, s32);
    void take_pending_vram_bank_mask(void);
    void take_pending_vram_bank_mask_2(void);
    void setVramBanksDAndI(s32);
    void func_0210b7bc(s32);
    void gfx_set_sub_bg_mode(s32);
    s32 entry, x, y, sprite, tileY, tileX;

    *(volatile u32 *)REG_DISPCNT_SUB = (*(volatile u32 *)REG_DISPCNT_SUB & ~DISPCNT_OBJ_MAP_MASK) | DISPCNT_OBJ_MAP_1D;
    for (entry = 0; entry < OAM_SHADOW_ENTRIES; entry++) {
        ((u32(*)[2])data_02151484)[entry][0] = 0;
        ((u32(*)[2])data_02151484)[entry][1] = 0;
    }
    sprite = 0;
    y = 0;
    tileY = 0;
    for (; y < OAM_GRID_HEIGHT; y += OAM_GRID_STEP) {
        x = 0;
        tileX = 0;
        for (; x < OAM_GRID_WIDTH; x += OAM_GRID_STEP) {
            data_02151484[sprite].attr = (y & OAM_COORD_Y_MASK) | OAM_ATTR_TEMPLATE | ((x & OAM_COORD_X_MASK) << 16);
            data_02151484[sprite].tile = (tileX + ((u32)tileY << 5)) | OAM_TILE_TEMPLATE;
            tileX += 8;
            sprite++;
        }
        tileY += 8;
    }
    clean_invalidate_dcache_range(data_02151484, OAM_SHADOW_BYTES);
    gfx_upload_direct_sub_oam(data_02151484, 0, OAM_SHADOW_BYTES);
    take_pending_vram_bank_mask();
    take_pending_vram_bank_mask_2();
    setVramBanksDAndI(8);
    func_0210b7bc(4);
    gfx_set_sub_bg_mode(5);
    *(volatile u16 *)REG_BG2CNT_SUB = (*(volatile u16 *)REG_BG2CNT_SUB & BG2CNT_SUB_KEEP_BITS) | BG2CNT_SUB_SET_BITS;
    *(volatile u16 *)REG_BG2CNT_SUB &= ~3;
    *(volatile u16 *)REG_BG2CNT_SUB &= ~64;
    *(volatile u32 *)REG_DISPCNT_SUB = (*(volatile u32 *)REG_DISPCNT_SUB & ~DISPCNT_BG_MODE_MASK) | DISPCNT_BG_MODE4;
}

/* Same execution as the original. The only residual diff is MWCC's register
 * coloring in the XOR block: the target puts +12 in r2 and the XOR result in
 * r3, the build swaps r2/r3. Operations, stores, flags, control flow and the
 * IRQ update are all identical. */
void func_02024d08(void) {
    M2C_UNK func_020315e8(s32);
    extern s32 data_02151dd8;
    u32 a, b, x, t;
    volatile u32 *irq;
    func_020315e8(data_02151dd8);
    *(volatile u32 *)0x4000540 = 0;
    if (data_02151344 == 0) *(volatile u16 *)0x4000304 &= ~32768;
    else *(volatile u16 *)0x4000304 |= 32768;
    a = M2C_FIELD(&data_02151344, u32 *, 12);
    b = M2C_FIELD(&data_02151344, u32 *, 16);
    x = a ^ b;
    t = x & a;
    b = x & b;
    M2C_FIELD(&data_02151344, u32 *, 16) = b;
    M2C_FIELD(&data_02151344, u32 *, 12) = t;
    if (t == 0 && b == 0) return;
    irq = (volatile u32 *)0x4001000;
    a = *irq;
    x = a & 7936;
    b = M2C_FIELD(&data_02151344, u32 *, 16);
    x = b | (x >> 8);
    t = ~t;
    x &= t;
    a = *irq;
    a &= ~7936;
    a |= x << 8;
    *irq = a;
    M2C_FIELD(&data_02151344, u32 *, 12) = 0;
    M2C_FIELD(&data_02151344, u32 *, 16) = 0;
}

void func_02024dc8(s32 forceOff) {
    extern u8 g_input_flip_phase;

    /* Toggle the stored input flip-phase byte: with forceOff clear it flips 0 to 1
     * or 1 to 0, returning immediately after setting 1; a nonzero forceOff clears
     * it to 0. Consumers compare this phase against FieldInputFlags.bit1 and
     * WidgetInputFlags.togglePhase to detect a phase change. NOTE (same execution):
     * no byte-identical twin is known, but the phase-reading helpers in
     * main_02009b30.c and main_020D8E94.c operate on this same state byte. */
    if (forceOff != 0 || g_input_flip_phase != 0) {
        g_input_flip_phase = 0;
    } else {
        g_input_flip_phase = 1;
        return;
    }
}

#pragma optimization_level 2
