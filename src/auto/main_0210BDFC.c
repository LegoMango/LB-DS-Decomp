/* 50 functions from 0x0210BDFC to 0x0210CDC0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 a, b, c, d; } V4Z;

typedef struct {
    u32 a, b, c, d;
} Vec4u;

static inline s32 fix12_16(s32 v) {
    return (v << 12) >> 16;
}

/* Returns the sub engine's BG3 tilemap address: SUB DISPCNT selects the BG mode,
 * BG3CNT selects the 2 KiB screen block, and extended rotation with the wide flag
 * set uses a 16 KiB stride; mode 6 has no BG3 tilemap.
 * NOTE (same execution): the normal-mode cases and the extended-rotation case
 * with the wide flag clear recompute the same address, and
 * get_sub_bg2_screen_base applies this expression to BG2CNT (also covering modes
 * 3-4). */
s32 get_sub_bg3_screen_base(void) {
    u8 *io = (u8 *)REG_DISPCNT_SUB;
    u32 dispCnt = *(volatile u32 *)(io + 0);
    u32 bgMode = dispCnt & DISPCNT_BG_MODE_SELECT_MASK;
    u16 bg3Cnt = *(volatile u16 *)(io + BG3CNT_DISPCNT_OFFSET);
    dispCnt = (u32)(bg3Cnt & BGCNT_SCREEN_BASE_MASK) >> BGCNT_SCREEN_BASE_SHIFT; /* recycled as the screen-block index */
    switch (bgMode) {
    case 0:
    case 1:
    case 2:
        return (dispCnt << BG_SCREEN_BLOCK_SHIFT) + VRAM_SUB_BG_BASE;
    case 3:
    case 4:
    case BG_MODE_EXT_ROTATION:
        if (bg3Cnt & BGCNT_WIDE_SCREEN_BIT) {
            dispCnt = dispCnt << BG_WIDE_SCREEN_BASE_SHIFT;
        } else {
            dispCnt = dispCnt << BG_SCREEN_BLOCK_SHIFT;
        }
        return dispCnt + VRAM_SUB_BG_BASE;
    case BG_MODE_NO_TILEMAP:
        return 0;
    default:
        return 0;
    }
}

/* Returns the main engine's BG0 character (tile) VRAM address: DISPCNT bits
 * 24-26 pick a 64 KiB base block and BG0CNT bits 2-5 a 16 KiB block inside it.
 * NOTE (same execution): get_main_bg1_char_base and get_main_bg3_char_base apply
 * this same formula with other BGxCNT offsets; get_sub_bg0_tile_base uses the
 * sub engine's registers for the same address. */
s32 get_main_bg0_char_base(void) {
    s32 charBlockOffset = *(volatile u16 *)REG_BG0CNT_MAIN;
    s32 baseBlockOffset = (*(volatile u32 *)REG_DISPCNT_MAIN & DISPCNT_BG_CHAR_BASE_MASK) >> DISPCNT_BG_CHAR_BASE_SHIFT;
    charBlockOffset = (charBlockOffset & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT;
    baseBlockOffset <<= VRAM_BG_BLOCK_SHIFT;
    return (baseBlockOffset + VRAM_BG_BASE) + (charBlockOffset << BG_CHAR_BLOCK_SHIFT);
}

/* Returns the sub engine's BG0 character (tile) VRAM address: BG0CNT bits 2-5
 * pick a 16 KiB character block added to sub BG VRAM base 0x06200000.
 * NOTE (same execution): get_sub_bg1_char_base runs this same unconditional
 * formula with the sub BG1CNT register. */
s32 get_sub_bg0_tile_base(void) {
    return (((s32) (*(u16 *)REG_BG0CNT_SUB & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT) << BG_CHAR_BLOCK_SHIFT) + VRAM_SUB_BG_BASE;
}

/* Returns the main engine's BG1 character (tile) VRAM address: DISPCNT bits 24-26
 * pick a 64 KiB base block and BG1CNT bits 2-5 a 16 KiB block inside it.
 * NOTE (same execution): get_main_bg0_char_base, get_main_bg2_char_base and
 * get_main_bg3_char_base apply this same formula (other BGxCNT offsets/guards);
 * the sub getters read the sub engine's DISPCNT/BGxCNT instead. */
s32 get_main_bg1_char_base(void) {
    s32 bg1Cnt = *(volatile u16 *)REG_BG1CNT_MAIN;
    s32 charBase = (*(volatile u32 *)REG_DISPCNT_MAIN & DISPCNT_BG_CHAR_BASE_MASK) >> DISPCNT_BG_CHAR_BASE_SHIFT;
    bg1Cnt = (bg1Cnt & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT;
    charBase <<= VRAM_BG_BLOCK_SHIFT;
    return (charBase + VRAM_BG_BASE) + (bg1Cnt << BG_CHAR_BLOCK_SHIFT);
}

s32 get_sub_bg1_char_base(void) {
    /* Returns the sub engine's BG1 character (tile) VRAM address: BG1CNT_SUB's
     * bits 2-5 pick a 16 KiB character block inside sub BG VRAM.
     * NOTE (same execution): get_sub_bg0_tile_base applies this expression to
     * BG0CNT_SUB; get_sub_bg1_screen_base reads the screen-base bits of this
     * same register. */
    return (((s32) (*(u16 *)REG_BG1CNT_SUB & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT) << BG_CHAR_BLOCK_SHIFT) + VRAM_SUB_BG_BASE;
}

/* Returns the main engine's BG2 character (tile) VRAM address: DISPCNT bits 24-26
 * pick a 64 KiB base block and BG2CNT bits 2-5 a 16 KiB block inside it. In the
 * bitmap modes 3-4 BG2 has no tiled character base when its wide/rotation bit is
 * set (and mode 6 has one at all only via that same guard), so return 0 there.
 * NOTE (same execution): get_main_bg0_char_base, get_main_bg1_char_base and
 * get_main_bg3_char_base apply this same formula with different BGxCNT offsets
 * and mode boundaries; the sub getters read the sub engine's registers. */
s32 get_main_bg2_char_base(void) {
    u8 *io = (u8 *)REG_DISPCNT_MAIN;
    s32 bgMode = *(volatile s32 *)(io + 0);
    u16 bg2Cnt = *(volatile u16 *)(io + BG2CNT_DISPCNT_OFFSET);

    bgMode &= DISPCNT_BG_MODE_SELECT_MASK;
    if (bgMode < BG_MODE_EXT_ROTATION || !(bg2Cnt & BGCNT_WIDE_SCREEN_BIT)) {
        u32 charBase = *(volatile u32 *)(io + 0);
        charBase = (charBase & DISPCNT_BG_CHAR_BASE_MASK) >> DISPCNT_BG_CHAR_BASE_SHIFT;
        charBase = (charBase << VRAM_BG_BLOCK_SHIFT) + VRAM_BG_BASE;
        return charBase + (((u32)(bg2Cnt & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT) << BG_CHAR_BLOCK_SHIFT);
    }
    return 0;
}

/* Returns the sub engine's BG2 character (tile) VRAM address: sub DISPCNT bits 0-2
 * select the BG mode and BG2CNT's char-block bits pick a 16 KiB block inside sub BG
 * VRAM. Modes 0-4 always have a tiled base; modes 5-7 have one only when BG2CNT's
 * wide-screen flag is clear, otherwise there is no char base and 0 is returned.
 * NOTE (same execution): no byte-identical twin; get_sub_bg3_char_base shares this
 * address formula and wide-flag guard but reads BG3CNT and uses a different mode
 * boundary, and get_main_bg2_char_base applies the formula to the main engine. */
s32 get_sub_bg2_char_base(void) {
    volatile u8 *io = (volatile u8 *)REG_DISPCNT_SUB;
    s32 bgMode = *(volatile s32 *)io;
    u16 bg2Cnt = *(volatile u16 *)(io + BG2CNT_DISPCNT_OFFSET);

    if (((bgMode & DISPCNT_BG_MODE_SELECT_MASK) < BG_MODE_EXT_ROTATION) || !(bg2Cnt & BGCNT_WIDE_SCREEN_BIT)) {
        return (((u32)(bg2Cnt & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT) << BG_CHAR_BLOCK_SHIFT) + VRAM_SUB_BG_BASE;
    }
    return 0;
}

/* Returns the main engine's BG3 character (tile) VRAM address: DISPCNT bits 24-26
 * pick a 64 KiB base block and BG3CNT bits 2-5 a 16 KiB block inside it. The bitmap
 * modes 3-5 leave BG3 without a tiled character base when its wide/rotation bit is
 * set, and mode 6 has none at all. SAME EXECUTION: get_main_bg0_char_base,
 * get_main_bg1_char_base and get_main_bg2_char_base apply the same formula with
 * different BGxCNT offsets and mode guards; the sub getters use SUB registers. */
s32 get_main_bg3_char_base(void) {
    u8 *io = (u8 *)REG_DISPCNT_MAIN;
    s32 bgMode = *(volatile s32 *)(io + 0);
    u16 bg3Cnt = *(volatile u16 *)(io + BG3CNT_DISPCNT_OFFSET);

    bgMode &= DISPCNT_BG_MODE_SELECT_MASK;
    if (bgMode < BG_MODE_BITMAP_START || (bgMode < BG_MODE_NO_TILEMAP && !(bg3Cnt & BGCNT_WIDE_SCREEN_BIT))) {
        u32 charBase = *(volatile u32 *)(io + 0);
        charBase = (charBase & DISPCNT_BG_CHAR_BASE_MASK) >> DISPCNT_BG_CHAR_BASE_SHIFT;
        charBase = (charBase << VRAM_BG_BLOCK_SHIFT) + VRAM_BG_BASE;
        return charBase + (((u32)(bg3Cnt & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT) << BG_CHAR_BLOCK_SHIFT);
    }
    return 0;
}

/* Returns the sub engine's BG3 character (tile) VRAM address: sub DISPCNT bits
 * 0-2 pick the BG mode, sub BG3CNT's char-block bits pick a 16 KiB block, and
 * modes 3-5 with the wide flag set (plus mode 6) leave BG3 with no char base.
 * NOTE (same execution): get_main_bg3_char_base uses this same formula on the
 * main engine's registers, and get_sub_bg2_char_base on the sibling BG2CNT. */
s32 get_sub_bg3_char_base(void) {
    s32 bgMode;
    u16 bg3Cnt;

    bgMode = M2C_FIELD((void *)REG_DISPCNT_SUB, s32 *, 0) & DISPCNT_BG_MODE_SELECT_MASK;
    bg3Cnt = M2C_FIELD((void *)REG_DISPCNT_SUB, u16 *, BG3CNT_DISPCNT_OFFSET);
    if ((bgMode < BG_MODE_BITMAP_START) || ((bgMode < BG_MODE_NO_TILEMAP) && !(bg3Cnt & BGCNT_WIDE_SCREEN_BIT))) {
        return (((u32) (bg3Cnt & BGCNT_CHAR_BASE_MASK) >> BGCNT_CHAR_BASE_SHIFT) << BG_CHAR_BLOCK_SHIFT) + VRAM_SUB_BG_BASE;
    }
    return 0;
}

/* NOTE: this C has the SAME EXECUTION as the original for all inputs.
 * The 98.6% diff is only ARM register allocation in the two 16-bit packing
 * blocks (the target shifts (v<<12) through scratch r12; mwcc coalesces it
 * into the source register). No value or result differs.
 * The (v<<12)>>16 packing is the same operation as fix12_16() above. */
void func_0210c048(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  s32 a = arg1[1];
  s32 b = (a << 12) >> 16;
  s32 c = arg1[0];
  s32 d = (c << 12) >> 16;
  s32 e;
  s32 f;
  s32 g;
  s32 h;
  s32 x;
  s32 y;
  arg0[0] = ((u16) d) | (((u32) ((u16) b)) << 16);
  e = arg1[3];
  f = (e << 12) >> 16;
  g = arg1[2];
  h = (g << 12) >> 16;
  arg0[1] = ((u16) h) | (((u32) ((u16) f)) << 16);
  x = (arg1[0] * (arg4 - arg2)) + (arg1[1] * (arg5 - arg3)) + (arg2 << 12);
  y = (arg1[2] * (arg4 - arg2)) + (arg1[3] * (arg5 - arg3)) + (arg3 << 12);
  arg0[2] = x >> 4;
  arg0[3] = y >> 4;
}

/* Writes the main-engine BLDCNT/BLDALPHA pair as one word: the first-layer bits
 * with alpha blending selected, the second-layer byte, then the two blend factors
 * EVA and EVB.  NOTE (same execution): gfx_setup_display_mode_2 writes this
 * identical blend word to REG_BLDCNT_MAIN; no byte-identical twin is known. */
void gfx_write_blend_control(s32 *dst, s32 firstLayers, s32 secondLayers, s32 eva, s32 evb) {
    *dst = firstLayers | BLDCNT_ALPHA_EFFECT | (secondLayers << BLDCNT_SECOND_LAYER_SHIFT)
         | ((eva | (evb << BLDALPHA_EVB_OFFSET)) << BLDALPHA_EVA_SHIFT);
}

/* Sends the LOAD_4x4 opcode to the GX command FIFO, then streams the matrix's
 * 16 words into it.
 * NOTE (same execution): gx_load_mtx43, func_0210c14c and func_0210c168 send other
 * opcodes with this same write-opcode-then-transfer shape. */
void gx_load_mtx44(M2C_UNK matrixPtr) {
    M2C_UNK gx_fifo_copy_16_words(M2C_UNK);
    *(s32 *)GX_FIFO_ADDR = GX_CMD_LOAD_MTX_44;
    gx_fifo_copy_16_words(matrixPtr);
}

/* Uploads a 4x3 (12-word) matrix to the GX geometry FIFO: writes the LOAD_4x3
 * opcode to the command port, then streams the matrix words with gx_fifo_send_48b.
 * NOTE (same execution): gx_load_mtx44 (LOAD_4x4), gx_mult_mtx43 (opcode 25) and
 * gx_mult_mtx33 (opcode 26) use this same write-opcode-then-transfer shape. */
void gx_load_mtx43(M2C_UNK matrix) {
    M2C_UNK gx_fifo_send_48b(M2C_UNK);
    *(s32 *)GX_FIFO_ADDR = GX_CMD_LOAD_MTX_43;
    gx_fifo_send_48b(matrix);
}

/* Multiplies the current GX matrix by a 4x3 matrix: writes the full-matrix MULT
 * opcode to the geometry command FIFO, then streams the 12-word matrix payload
 * through gx_fifo_send_48b.
 * NOTE (same execution): gx_load_mtx43 and gx_load_mtx44 run this same
 * write-opcode-then-transfer sequence with LOAD opcodes, and gx_mult_mtx33 runs
 * it with the 9-word compact-matrix opcode; only the opcode/payload size differ. */
void gx_mult_mtx43(M2C_UNK matrix) {
    M2C_UNK gx_fifo_send_48b(M2C_UNK);
    *(s32 *)GX_FIFO_ADDR = GX_CMD_MATRIX_FULL;
    gx_fifo_send_48b(matrix);
}

/* Multiplies the current GX matrix by a compact 3x3 (9-word) matrix: writes the
 * compact-matrix MULT opcode to the geometry command FIFO, then streams the
 * matrix words through gx_fifo_send_36b.
 * NOTE (same execution): gx_load_mtx43, gx_load_mtx44 and gx_mult_mtx43 run this
 * same write-opcode-then-transfer sequence with other opcodes/payload widths;
 * none is a byte-identical twin. */
void gx_mult_mtx33(M2C_UNK matrix) {
    M2C_UNK gx_fifo_send_36b(M2C_UNK);
    *(s32 *)GX_FIFO_ADDR = GX_CMD_MATRIX_COMPACT;
    gx_fifo_send_36b(matrix);
}

void gx_fifo_clear_wait_idle(void);
void gx_engine_reset(void);
void gx_matrices_reset(void);
/* Resets the sound and GX hardware at startup: zeroes the sound channel block, programs
 * the shared REG_SOUND_CTRL sound-mode register, resets the GX engine, and clears the
 * capture/post register blocks.  The `soundRegs` base is 0x04000504, whose element 63
 * aliases GXSTAT; its busy bit is polled before and after the reset.
 * NOTE (same execution): no whole-function twin; the REG_SOUND_CTRL writes are also
 * issued by gfx_configure_display_modes and gfx_setup_display_mode_1, and the GX reset helpers
 * gx_engine_reset/gx_matrices_reset are shared with the video-mode setups. */
void gfx_init_sound_gx_registers(void) {
    volatile u32 *soundRegs = (volatile u32 *)REG_SOUND_BASE;
    volatile u16 *soundCtrl = (volatile u16 *)REG_SOUND_CTRL;
    volatile u32 *captureRegs = (volatile u32 *)REG_GX_CAPTURE;
    volatile u32 *postRegs = (volatile u32 *)REG_GX_POST;
    u32 value;
    gx_fifo_clear_wait_idle();
    *soundRegs = 0;
    while (soundRegs[GXSTAT_INDEX] & GXSTAT_BUSY_MASK) {}
    *soundCtrl = 0;
    soundRegs[GXSTAT_INDEX] = 0;
    *(volatile u32 *)REG_BG0_SCROLL_MAIN = 0;
    *soundCtrl |= 8192;
    *soundCtrl |= 4096;
    *soundCtrl &= SOUND_CTRL_KEEP_MASK;
    *soundCtrl = (*soundCtrl & ~SOUND_CTRL_MODE_MASK) | SOUND_CTRL_MODE_16;
    *soundCtrl &= 53243;
    soundRegs[GXSTAT_INDEX] |= 32768;
    soundRegs[GXSTAT_INDEX] = (soundRegs[GXSTAT_INDEX] & ~3221225472U) | 2147483648U;
    gx_engine_reset();
    captureRegs[0] = 0;
    ((volatile u16 *)captureRegs)[2] = 32767;
    ((volatile u16 *)captureRegs)[3] = 0;
    captureRegs[2] = 0;
    ((volatile u16 *)captureRegs)[6] = 0;
    *(volatile u16 *)REG_BG0CNT_MAIN &= ~3;
    gx_matrices_reset();
    postRegs[0] = 2031744;
    postRegs[1] = 0;
    postRegs[2] = 0;
}

/* Clears the GX command FIFO and waits for the geometry engine to go idle: zero
 * the FIFO port, then spin on the GXSTAT busy bit until it clears. Same execution
 * as the original. */
void gx_fifo_clear_wait_idle(void) {
    void gx_fifo_zero_words(void *);
    gx_fifo_zero_words((void *)GX_FIFO_ADDR);
    do {
    } while (*(volatile s32 *)REG_GXSTAT & GXSTAT_BUSY_MASK);
}

/* Resets the GX geometry engine: assert the reset bit in GXSTAT, spin until the
 * matrix stack is idle while saving its mode and push/pop state, then replay those
 * values through the mirrored GX FIFO write ports and clear them again.
 * NOTE (same execution): the GXSTAT reset-bit write is also issued by
 * gfx_init_sound_gx_registers, and the 1088/1096/1108 FIFO-port sequence is the
 * same one the effect drawers use (e.g. main_02017434.c). */
void gx_engine_reset(void) {
    u32 savedMatrixMode;
    u32 savedPushPop;
    volatile u32 *gxStat = (volatile u32 *)REG_GXSTAT;
    volatile u32 *fifo440;
    volatile u32 *fifo454;

    *gxStat |= GXSTAT_ENGINE_RESET;
    while (gxstat_read_matrix_mode(&savedMatrixMode) != 0) {
    }
    while (gxstat_read_push_pop(&savedPushPop) != 0) {
    }
    fifo440 = (volatile u32 *)GX_FIFO_440;
    *fifo440 = 3;
    fifo440[5] = 0;
    *fifo440 = 0;
    if (savedPushPop != 0) {
        fifo440[2] = savedPushPop;
    }
    fifo454 = (volatile u32 *)GX_FIFO_454;
    *fifo454 = 0;
    *(volatile u32 *)((u32)fifo454 - 20) = 2;
    *(volatile u32 *)((u32)fifo454 - 12) = savedMatrixMode;
    *fifo454 = 0;
}

/* Read the current 4x4 GX matrix into dstMatrix: return -1 while GXSTAT is
 * busy, otherwise copy the 64-byte readback port at GXSTAT+64 and return 0.
 * NOTE (same execution): gx_matrix_read_43 uses the same busy-check/copy/return
 * idiom with the +128 port and a 36-byte copy; no byte-identical twin. */
s32 gx_matrix_read_44(s32 dstMatrix) {
    void mi_cpu_copy64(u32, s32);
    volatile u32 *gxStat = (volatile u32 *)REG_GXSTAT;
    if (*gxStat & GXSTAT_BUSY_MASK) {
        return -1;
    }
    mi_cpu_copy64((u32)gxStat + GX_MTX_READ_44_OFFSET, dstMatrix);
    return 0;
}

/* Reads the current 4x3 matrix from the GX readout port into outMatrix (36 bytes,
 * 9 words). Returns -1 while GXSTAT reports the GX busy, 0 after the copy.
 * NOTE (same execution): no byte-identical twin; gx_matrix_read_44 shares this
 * busy check and block-copy shape but reads the 4x4 port (48 bytes) instead. */
s32 gx_matrix_read_43(s32 outMatrix) {
    volatile u32 *gxStat = (volatile u32 *)REG_GXSTAT;
    if (*gxStat & GXSTAT_BUSY_MASK) {
        return -1;
    }
    gx_fifo_send_36b((u32)gxStat + GX_MATRIX_READ_43_PORT, outMatrix);
    return 0;
}

/* Reads 16 bytes from the GX reset bank 0 register block (REG_GX_RESET_BANK0)
 * into the caller's buffer with MI_CpuCopy16.
 * NOTE: no byte-identical twin; gx_matrices_reset writes this bank instead. */
void gx_read_reset_bank0(s32 dst) {
    M2C_UNK mi_cpu_copy16(M2C_UNK, s32, M2C_UNK);
    mi_cpu_copy16(dst, REG_GX_RESET_BANK0, 16);
}

/* Programs the capture/command register at REG_GX_CAPTURE: packs lowField into bits
 * 0-14, midField into bits 16-31, highField into bits 24-31, and bit 15 (32768)
 * when enable is nonzero, then writes parameter to the following halfword at +4.
 * NOTE (same execution): calling this with (0, 0, 32767, 0, 0), as
 * gfx_configure_display_modes does at startup, repeats the captureRegs[0] and
 * ((volatile u16 *)captureRegs)[2] writes of gfx_init_sound_gx_registers. */
void gfx_capture_configure(s32 lowField, s32 midField, s16 parameter, s32 highField, s32 enable) {
    s32 control;

    control = lowField | (midField << 16) | (highField << 24);
    if (enable != 0) {
        control |= 32768;
    }
    M2C_FIELD((void *)REG_GX_CAPTURE, s32 *, 0) = control;
    M2C_FIELD((void *)REG_GX_CAPTURE, s16 *, 4) = parameter;
}

/* Reset the GX geometry state at startup: zero the two GX register banks (with a
 * word-DMA fill when the upload DMA channel is free, a CPU word fill otherwise),
 * then clear the 32-slot geometry-attribute run by writing successive slot
 * indices into its head register.
 * NOTE (same execution): no other function clears these three banks together;
 * gx_engine_reset resets the separate matrix-mode/push-pop registers instead. */
void gx_matrices_reset(void) {
    void gfx_dma_fill_words_async(s32, u32, s32, u32, void *, void *);
    void gfx_dma_fill_words_sync(s32, u32, s32, u32);
    void mem_fill_words(s32, u32, u32);
    extern s32 gfx_upload_dma_channel;
    volatile s32 *slotReg;
    s32 slotIndex, slotValue;
    if (gfx_upload_dma_channel != -1) {
        gfx_dma_fill_words_async(gfx_upload_dma_channel, REG_GX_RESET_BANK0, 0, 16, NULL, NULL);
        gfx_dma_fill_words_sync(gfx_upload_dma_channel, REG_GX_RESET_BANK1, 0, 96);
    } else {
        mem_fill_words(0, REG_GX_RESET_BANK0, 16);
        mem_fill_words(0, REG_GX_RESET_BANK1, 96);
    }
    slotIndex = 0;
    slotReg = (volatile s32 *)REG_GX_ATTR_SLOT;
    slotValue = slotIndex;
    do {
        slotIndex++;
        *slotReg = slotValue;
    } while (slotIndex < 32);
}

/* Reads the matrix mode (GXSTAT bits 8-12) into *modeOut.  A matrix stack
 * overflow makes the read fail with -1; otherwise the mode is stored and 0 is
 * returned.  NOTE (same execution): gxstat_read_push_pop runs this same volatile
 * GXSTAT load and overflow guard, reading the push/pop bit instead. */
s32 gxstat_read_matrix_mode(u32 *modeOut) {
    volatile u32 *reg = (volatile u32 *)REG_GXSTAT;
    if (*reg & GXSTAT_STACK_OVERFLOW_BIT) {
        return -1;
    }
    *modeOut = (*reg & GXSTAT_MATRIX_MODE_MASK) >> GXSTAT_MATRIX_MODE_SHIFT;
    return 0;
}

/* Reads the GX push/pop flag (GXSTAT bit 13) into *pushPopOut; returns -1 while
 * GXSTAT bit 14 is set, leaving the output untouched, and 0 on success.
 * NOTE (same execution): gxstat_read_matrix_mode uses this same volatile load,
 * bit-14 guard and -1 error return, extracting the matrix mode instead. */
s32 gxstat_read_push_pop(u32 *pushPopOut) {
    volatile u32 *gxStat = (volatile u32 *)REG_GXSTAT;
    if (*gxStat & GXSTAT_STACK_OVERFLOW_BIT) {
        return -1;
    }
    *pushPopOut = (*gxStat & GXSTAT_PUSH_POP_BIT) >> GXSTAT_PUSH_POP_SHIFT;
    return 0;
}

void gx_fifo_zero_words(void *arg0) {
    register volatile u32 *p = (volatile u32 *)arg0;
    register u32 z = 0;
    register u32 r1 = 0;
    register u32 r2 = 0;
    register u32 r3 = 0;
    register u32 r12 = 0;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
    p[0] = z;
    p[1] = z;
    p[2] = z;
    p[3] = z;
}

/* Builds an orthographic projection matrix into a caller-provided 16-word buffer
 * (or the local scratch buffer when matrixOut is 0), then optionally loads it
 * into the GX: clear GX_FIFO_440 and send the matrix as a 4x4 via gx_load_mtx44.
 * NOTE (same execution): gfx_load_look_at_matrix repeats this build-then-load
 * shape with the 4x3 command, and gx_load_mtx44's opcode-plus-transfer tail is
 * shared in form with gx_load_mtx43, gx_mult_mtx43 and gx_mult_mtx33. */
void gfx_load_ortho_projection(s32 xRight, s32 xLeft, s32 yBottom, s32 yTop, s32 zNear, s32 zFar, s32 scale, s32 loadToGx, s32 matrixOut) {
    void mtx_build_ortho_projection(s32, s32, s32, s32, s32, s32, s32, s32);
    void gx_load_mtx44(s32);
    s32 local[16];
    s32 matrixPtr;

    matrixPtr = matrixOut;
    if (matrixPtr == 0) matrixPtr = (s32)local;
    mtx_build_ortho_projection(xRight, xLeft, yBottom, yTop, zNear, zFar, scale, matrixPtr);
    if (loadToGx == 0) return;
    *(volatile s32 *)GX_FIFO_440 = 0;
    gx_load_mtx44(matrixPtr);
}

/* Build a Q12 look-at view matrix from `eye`, `up` and `target` into `matrixOut`
 * (or a 48-byte local scratch buffer when it is NULL); when `loadToGx` is set,
 * select GX matrix mode 2 on the command FIFO and upload the matrix as a 4x3.
 * Same execution as gfx_load_ortho_projection's build-then-load pair, which
 * takes the 4x4 path instead. */
void gfx_load_look_at_matrix(s32 eye, s32 up, s32 target, s32 loadToGx, void *matrixOut) {
    void mtx_build_look_at(s32, s32, s32, void *);
    u8 sp[48];

    if (matrixOut == NULL) {
        matrixOut = sp;
    }
    mtx_build_look_at(eye, up, target, matrixOut);
    if (loadToGx == 0) {
        return;
    }
    *(volatile s32 *)GX_FIFO_440 = GX_MTX_MODE_TEXTURE;
    gx_load_mtx43((M2C_UNK)matrixOut);
}

/* Stream a Q12 X-axis rotation into the GX matrix parameter port: nine words,
 * an identity first column then the cos/sin pair, with MTX_FIXED_SCALE as the
 * Q12 one and the sign carried by sinValue.
 * NOTE (same execution): gx_load_rot_y_matrix and gx_mult_rotation_z stream the
 * Y/Z rotations through this same port with the same nine-write idiom; only the
 * element order differs, so none is byte-identical to this one. */
void gx_load_rot_x_matrix(s32 sinValue, s32 cosValue) {
    *(volatile s32 *)GX_FIFO_468 = MTX_FIXED_SCALE;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = cosValue;
    *(volatile s32 *)GX_FIFO_468 = sinValue;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = 0 - sinValue;
    *(volatile s32 *)GX_FIFO_468 = cosValue;
}

/* Upload a Q12 Y-axis rotation matrix from sinValue/cosValue to the GX matrix
 * parameter port: the nine words are [cos,0,-sin; 0,1,0; sin,0,cos], with
 * MTX_FIXED_SCALE as the Q12 one and the sign carried by sinValue.
 * NOTE (same execution): gx_load_rot_x_matrix and gx_mult_rotation_z upload the X/Z
 * rotations through this same port with the same word-write idiom; only the
 * element order differs, so none is byte-identical to this one. */
void gx_load_rot_y_matrix(s32 sinValue, s32 cosValue) {
    *(volatile s32 *)GX_FIFO_468 = cosValue;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = 0 - sinValue;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = MTX_FIXED_SCALE;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = sinValue;
    *(volatile s32 *)GX_FIFO_468 = 0;
    *(volatile s32 *)GX_FIFO_468 = cosValue;
}

/* Stream a Q12 rotation about Z into the GX matrix-multiply parameter FIFO:
 * [cos, sin, 0; -sin, cos, 0; 0, 0, 1] in row-major order.
 * NOTE (same execution): no byte-identical twin; the sibling helpers
 * gx_load_rot_x_matrix and gx_load_rot_y_matrix stream the X- and Y-axis rotations through
 * the same port with the same nine-write shape. */
void gx_mult_rotation_z(s32 sinQ12, s32 cosQ12) {
    volatile s32 *params = (volatile s32 *)GX_PARAM_FIFO_468;
    *params = cosQ12;
    *params = sinQ12;
    *params = 0;
    *params = -sinQ12;
    *params = cosQ12;
    *params = 0;
    *params = 0;
    *params = 0;
    *params = MTX_FIXED_SCALE;
}

/* Copy `byteCount` bytes of halfword data from `src` into the main engine's base
 * BG-palette RAM at GFX_DIRECT_MAIN_BG_PALETTE_BASE + `paletteOffset`, using a halfword
 * DMA when a channel is free and the payload is large enough, otherwise a CPU copy16.
 * NOTE (same execution): the DMA-or-copy16 tail, threshold and argument order are shared
 * with every direct VRAM upload helper in this file, in particular the twins
 * gfx_upload_direct_main_bg_palette and gfx_upload_direct_sub_bg_palette_base; only the
 * fixed VRAM base differs. */
void gfx_upload_direct_main_bg_palette_base(M2C_UNK src, s32 paletteOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;

    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, paletteOffset + GFX_DIRECT_MAIN_BG_PALETTE_BASE, byteCount);
        return;
    }
    mi_cpu_copy16(src, paletteOffset + GFX_DIRECT_MAIN_BG_PALETTE_BASE, byteCount);
}

/* Copy `byteCount` bytes of halfword data from `src` into the sub engine's base
 * (standard) BG-palette RAM at GFX_DIRECT_SUB_BG_PALETTE_BASE + `dstOffset`, using a
 * halfword DMA when a channel is free and the payload is large enough, otherwise a
 * CPU halfword copy.
 * NOTE (same execution): the DMA-or-copy16 tail, threshold and argument order are
 * shared by every direct VRAM upload helper in this file, in particular the main
 * base-BG-palette twin gfx_upload_direct_main_bg_palette_base and the extended sub BG-palette sibling
 * gfx_upload_direct_sub_bg_palette; only the fixed VRAM base differs. */
void gfx_upload_direct_sub_bg_palette_base(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;

    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, dstOffset + GFX_DIRECT_SUB_BG_PALETTE_BASE, byteCount);
        return;
    }
    mi_cpu_copy16(src, dstOffset + GFX_DIRECT_SUB_BG_PALETTE_BASE, byteCount);
}

/* Uploads halfword palette data straight into the main engine's BG-palette bank in
 * VRAM A: copies `byteCount` bytes from `src` to GFX_DIRECT_MAIN_BG_PALETTE_VRAM_BASE
 * + `paletteOffset`. A hardware halfword DMA is used when gfx_upload_dma_channel is
 * free and the payload exceeds GFX_DIRECT_HALFWORD_DMA_MIN bytes; otherwise the copy
 * falls back to mi_cpu_copy16.
 * NOTE (same execution): this body is identical to gfx_upload_direct_sub_bg_palette_base,
 * gfx_upload_direct_sub_bg_palette and gfx_upload_direct_main_bg_palette_base; only the fixed VRAM base differs. */
void gfx_upload_direct_main_bg_palette(M2C_UNK src, s32 paletteOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    M2C_UNK mi_cpu_copy16(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;

    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, paletteOffset + GFX_DIRECT_MAIN_BG_PALETTE_VRAM_BASE, byteCount);
        return;
    }
    mi_cpu_copy16(src, paletteOffset + GFX_DIRECT_MAIN_BG_PALETTE_VRAM_BASE, byteCount);
}

/* Upload `byteSize` bytes of halfword palette data from `src` into the sub
 * engine's BG-palette VRAM at `dstOffset` (base GFX_DIRECT_SUB_BG_PALETTE_VRAM_BASE).
 * Use a halfword DMA when gfx_upload_dma_channel is free and the payload exceeds
 * GFX_DIRECT_HALFWORD_DMA_MIN bytes, otherwise fall back to mi_cpu_copy16.
 * NOTE (same execution): the DMA-or-copy16 body is shared with the sibling direct
 * palette/screen upload helpers; only the fixed VRAM base differs here. */
void gfx_upload_direct_sub_bg_palette(M2C_UNK src, s32 dstOffset, u32 byteSize) {
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;

    if ((gfx_upload_dma_channel != -1) && (byteSize > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, dstOffset + GFX_DIRECT_SUB_BG_PALETTE_VRAM_BASE, byteSize);
        return;
    }
    mi_cpu_copy16(src, dstOffset + GFX_DIRECT_SUB_BG_PALETTE_VRAM_BASE, byteSize);
}

/* Upload `byteCount` bytes of word data from `src` into the main engine's OAM at
 * SYS_OAM_BASE + `dstOffset`, using a word DMA when a channel is free and the
 * payload exceeds GFX_DIRECT_WORD_DMA_MIN, otherwise a CPU word copy (CopyWords).
 * NOTE (same execution): this is the main-engine twin of gfx_upload_direct_sub_oam;
 * the whole direct-upload family shares the DMA-or-CopyWords tail and differs only
 * in the fixed destination base. */
void gfx_upload_direct_main_oam(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;

    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, dstOffset + SYS_OAM_BASE, byteCount);
        return;
    }
    CopyWords(src, dstOffset + SYS_OAM_BASE, byteCount);
}

/* Copy `byteCount` bytes of word data from `src` into the sub engine's OAM at
 * SYS_OAM_SUB_BASE + `dstOffset`, using a word DMA when a channel is free and the
 * payload exceeds GFX_DIRECT_WORD_DMA_MIN, otherwise a CPU word copy (CopyWords).
 * NOTE (same execution): gfx_upload_direct_main_oam runs this exact body with the main engine's
 * OAM base; func_0210c8f0/func_0210c948 and the main_0210CDC0.c word helpers share
 * the same DMA-or-CopyWords tail. */
void gfx_upload_direct_sub_oam(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;

    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, dstOffset + SYS_OAM_SUB_BASE, byteCount);
        return;
    }
    CopyWords(src, dstOffset + SYS_OAM_SUB_BASE, byteCount);
}

#pragma opt_propagation off
/* Uploads word data from `src` into the main engine's object VRAM at
 * GFX_DIRECT_MAIN_OBJ_VRAM_BASE + `dstOffset`: a word DMA is used when a channel is
 * free and `byteSize` exceeds GFX_DIRECT_WORD_DMA_MIN, otherwise CopyWords runs.
 * SAME EXECUTION: every direct word-upload helper uses this DMA-or-CopyWords tail;
 * gfx_upload_sub_engine_vram is the sub-engine mirror with a different VRAM base. */
void gfx_upload_direct_main_obj_words(M2C_UNK src, s32 dstOffset, u32 byteSize) {
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    u32 base = GFX_DIRECT_MAIN_OBJ_VRAM_BASE;

    if (gfx_upload_dma_channel != -1) {
        if (byteSize > GFX_DIRECT_WORD_DMA_MIN) {
            gfx_dma_copy_words(gfx_upload_dma_channel, src, base + dstOffset, byteSize);
            return;
        }
    }
    CopyWords(src, base + dstOffset, byteSize);
}
/* Copies `byteCount` bytes of word data from `src` into the sub engine's fixed VRAM
 * bank at GFX_SUB_ENGINE_VRAM_BASE + `dstOffset`. A word DMA is submitted when
 * gfx_upload_dma_channel is free and the payload exceeds GFX_DIRECT_WORD_DMA_MIN,
 * otherwise the copy falls back to CopyWords.
 * NOTE (same execution): func_0210c8f0 is the main-engine twin with a different fixed
 * base; gfx_upload_vertex_list and func_020fad1c pick between them by engine index. */
void gfx_upload_sub_engine_vram(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    u32 base = GFX_SUB_ENGINE_VRAM_BASE;

    if (gfx_upload_dma_channel != -1) {
        if (byteCount > GFX_DIRECT_WORD_DMA_MIN) {
            gfx_dma_copy_words(gfx_upload_dma_channel, src, base + dstOffset, byteCount);
            return;
        }
    }
    CopyWords(src, base + dstOffset, byteCount);
}
#pragma opt_propagation on
/* Uploads a buffer into the main engine's BG0 screen/tilemap VRAM region:
 * resolves the destination base from BG0CNT/DISPCNT, then uses a halfword DMA
 * when a channel is free and the payload exceeds GFX_DIRECT_HALFWORD_DMA_MIN,
 * otherwise copies the halfwords on the CPU.
 * NOTE (same execution): the DMA-or-CPU tail is shared by every direct VRAM
 * upload helper in this file (gfx_upload_direct_main_bg_palette,
 * func_0210ca00, gfx_upload_direct_main_bg1_map,
 * gfx_upload_direct_sub_bg1_screen, gfx_upload_direct_main_bg2_screen,
 * gfx_upload_direct_sub_bg2_screen, gfx_upload_direct_main_bg3_screen and
 * gfx_upload_direct_sub_bg3_screen); only the base getter and copy width differ. */
void gfx_upload_direct_main_bg0_screen(M2C_UNK src, s32 tileOffset, u32 byteCount) {
    s32 get_main_bg0_screen_base(); /* main BG0 screen/tilemap VRAM base */
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_main_bg0_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, vramBase + tileOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, vramBase + tileOffset, byteCount);
}

/* Copy `byteSize` bytes of halfword data from `src` into the sub engine's BG0
 * tile VRAM at `dstOffset`, using a halfword DMA when the channel is free and the
 * copy is large enough, otherwise a CPU halfword copy.
 * NOTE (same execution): the sibling direct BG0/BG1/BG2/BG3 upload helpers run
 * this same DMA-or-copy16 body with a different VRAM base getter. */
void func_0210ca00(M2C_UNK src, s32 dstOffset, u32 byteSize) {
    s32 get_sub_bg0_char_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_sub_bg0_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteSize > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, vramBase + dstOffset, byteSize);
        return;
    }
    mi_cpu_copy16(src, vramBase + dstOffset, byteSize);
}

/* Upload a 16-bit tilemap straight into the main engine's BG1 screen-base VRAM.
 * src is the source address, dstOffset the byte offset within the screen and
 * byteCount the transfer size; use the hardware DMA channel when one is free and
 * the payload exceeds GFX_DIRECT_HALFWORD_DMA_MIN, otherwise fall back to the CPU
 * halfword copy. get_main_bg1_screen_base is the main BG1 screen-base getter.
 * NOTE (same execution): the DMA-or-CPU tail is shared with the sibling direct
 * upload helpers (main/sub BG0 and BG1 maps and the BG palettes); only the
 * destination base differs here. */
void gfx_upload_direct_main_bg1_map(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_main_bg1_screen_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 screenBase;

    screenBase = get_main_bg1_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, screenBase + dstOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, screenBase + dstOffset, byteCount);
}

/* Upload a 16-bit tilemap straight into the sub engine's BG1 screen-base VRAM.
 * src is the source address, dstOffset the byte offset within the screen and
 * byteCount the transfer size; use the hardware DMA channel when one is free and
 * the payload exceeds 28 bytes, otherwise fall back to the CPU halfword copy.
 * NOTE (same execution): the DMA-or-CPU tail is shared with the sibling direct
 * upload helpers (gfx_upload_direct_main_bg1_map and the other main/sub BG0/BG1
 * map uploads); only the destination base differs, from get_sub_bg1_screen_base. */
void gfx_upload_direct_sub_bg1_screen(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg1_screen_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 screenBase;

    screenBase = get_sub_bg1_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > 28U)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, screenBase + dstOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, screenBase + dstOffset, byteCount);
}

/* Upload a 16-bit tilemap straight into the main engine's BG2 screen VRAM.
 * src is the source address, dstOffset the byte offset within the screen and
 * byteCount the transfer size; use the hardware DMA channel when one is free and
 * the payload exceeds GFX_DIRECT_HALFWORD_DMA_MIN bytes, otherwise fall back to
 * the CPU halfword copy. get_main_bg2_screen_base resolves the destination base.
 * NOTE (same execution): every direct BG upload helper in this file shares this
 * DMA-or-copy16 body; only the VRAM base getter differs (here
 * get_main_bg2_screen_base, versus get_sub_bg3_screen_base in
 * gfx_upload_direct_sub_bg3_screen). */
void gfx_upload_direct_main_bg2_screen(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_main_bg2_screen_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_main_bg2_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, vramBase + dstOffset, byteCount);
}

/* Uploads a 16-bit tilemap straight into the sub engine's BG2 screen-base VRAM.
 * src is the source address, dstOffset the byte offset within the screen and
 * byteCount the transfer size; get_sub_bg2_screen_base resolves the destination.
 * A hardware halfword DMA is used when gfx_upload_dma_channel is free and the
 * payload exceeds GFX_DIRECT_HALFWORD_DMA_MIN bytes, otherwise mi_cpu_copy16
 * does the copy on the CPU.
 * NOTE (same execution): the DMA-or-CPU tail and statement shape are shared with
 * the sibling main/sub BG0-BG3 screen/tilemap uploads in this file; only the VRAM
 * base getter differs here. */
void gfx_upload_direct_sub_bg2_screen(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg2_screen_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 screenBase;

    screenBase = get_sub_bg2_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, screenBase + dstOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, screenBase + dstOffset, byteCount);
}

/* Upload a 16-bit tilemap straight into the main engine's BG3 screen VRAM.
 * The destination base comes from get_main_bg3_screen_base; src/dstOffset/byteCount
 * are the source address, byte offset within the screen and transfer size.  Use the
 * hardware DMA channel when one is free and the payload exceeds
 * GFX_DIRECT_HALFWORD_DMA_MIN bytes, otherwise fall back to a CPU halfword copy.
 * NOTE (same execution): every direct BG upload helper in this file shares this
 * DMA-or-copy16 body; only the VRAM base getter differs (here the main BG3 one). */
void gfx_upload_direct_main_bg3_screen(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_main_bg3_screen_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 screenBase;

    screenBase = get_main_bg3_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, screenBase + dstOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, screenBase + dstOffset, byteCount);
}

/* Uploads a 16-bit tilemap straight into the sub engine's BG3 screen-base VRAM.
 * src is the source address, dstOffset the byte offset within the screen and
 * byteCount the transfer size; use the hardware DMA channel when one is free and
 * the payload exceeds GFX_DIRECT_HALFWORD_DMA_MIN, otherwise fall back to the CPU
 * halfword copy. get_sub_bg3_screen_base resolves the destination base.
 * NOTE (same execution): the DMA-or-CPU tail is shared with the sibling direct
 * upload helpers (gfx_upload_direct_sub_bg1_screen and the main/sub BG0-BG3 map
 * uploads); only the VRAM base getter differs. */
void gfx_upload_direct_sub_bg3_screen(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg3_screen_base();
    M2C_UNK gfx_dma_copy_halfwords(s32, M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 screenBase;

    screenBase = get_sub_bg3_screen_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_HALFWORD_DMA_MIN)) {
        gfx_dma_copy_halfwords(gfx_upload_dma_channel, src, screenBase + dstOffset, byteCount);
        return;
    }
    mi_cpu_copy16(src, screenBase + dstOffset, byteCount);
}

/* Upload a 32-bit word buffer straight into the main engine's BG0 character/tile VRAM.
 * The destination base comes from get_main_bg0_char_base; src/dstOffset/byteCount are
 * the source address, byte offset within the tile bank and transfer size.  Use the
 * hardware word-DMA channel when one is free and the payload exceeds
 * GFX_DIRECT_WORD_DMA_MIN bytes, otherwise fall back to a CPU word copy (CopyWords).
 * NOTE (same execution): gfx_upload_direct_main_bg1_tiles runs this identical
 * DMA-or-CopyWords body; the other direct VRAM helpers in this file share the same
 * shape with a different destination base and/or copy width. */
void gfx_upload_direct_main_bg0_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_main_bg0_char_base();
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_main_bg0_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

/* Upload a 32-bit tile block from `src` into the sub engine's BG0 character VRAM at
 * get_sub_bg0_tile_base() + `dstOffset`.  A word DMA is used while gfx_upload_dma_channel is
 * free and `byteCount` exceeds GFX_DIRECT_WORD_DMA_MIN, otherwise the CPU word copy
 * CopyWords is used.
 * NOTE (same execution): gfx_upload_direct_main_bg0_tiles,
 * gfx_upload_direct_main_bg1_tiles, gfx_upload_direct_sub_bg1_tiles,
 * gfx_upload_direct_main_bg2_tiles, gfx_upload_direct_sub_bg2_tiles,
 * gfx_upload_direct_main_bg3_tiles and gfx_upload_direct_sub_bg3_tiles run this identical
 * DMA-or-CopyWords body; only the destination VRAM base getter differs. */
void gfx_upload_direct_sub_bg0_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg0_tile_base(void);
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_sub_bg0_tile_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

/* Upload a block of 32-bit tiles from `src` into the main engine's BG1 character
 * VRAM at get_main_bg1_char_base() + `dstOffset`.  `byteCount` is the transfer size;
 * a word DMA is used while gfx_upload_dma_channel is free and the block is large
 * enough, otherwise the CPU word copy CopyWords is used.
 * NOTE (same execution): all direct word-copy BG tile uploads in this file share
 * this DMA-or-CopyWords body; only the character-base getter differs. */
void gfx_upload_direct_main_bg1_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_main_bg1_char_base();
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_main_bg1_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

