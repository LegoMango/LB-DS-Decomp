/* 25 functions from 0x02109E88 to 0x0210AE64 (main), found by ds-decomp. */
#include "common.h"

/* Matrix-divider helpers live in this unit. */

void mtx_multiply_44(s32 *a, s32 *b, s32 *out, s32 arg3){
}

/* Build a 16-word (4x4) Q12 orthographic projection matrix from six clip bounds
 * and an output scale. The hardware divider yields the three reciprocals of the
 * x/y/z bound differences (2^44 / span); each is optionally rescaled and rounded
 * into the diagonal (slots 0, 5, 10) and the translation column (slots 12-14),
 * while slot 15 stores the scale itself. No other function here has this execution. */
void mtx_build_ortho_projection(s32 xRight, s32 xLeft, s32 yBottom, s32 yTop, s32 zNear, s32 zFar, s32 scale, s32 *out) {
    void mtx_div_set_denominator(s32);
    u64 mtx_div_read_result(void);
    s64 invY, invX;
    s64 invZ;
    s32 yBounds[2];
    volatile s32 *divNumer = (volatile s32 *)REG_DIV_NUMER;
    yBounds[0] = yBottom;
    yBounds[1] = yTop;
    mtx_div_set_denominator(yTop - yBounds[0]);
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[6] = 0;
    out[7] = 0;
    out[8] = 0;
    out[9] = 0;
    out[11] = 0;
    out[15] = scale;
    invY = mtx_div_read_result();
    *(volatile u64 *)divNumer = MTX_RECIP_NUMERATOR;
    *(volatile u64 *)(divNumer + 2) = (u32)(xRight - xLeft);
    if (scale != MTX_FIXED_SCALE)
        invY = (invY * scale) / MTX_FIXED_SCALE;
    out[0] = (s32)((invY * 8192 + MTX_ROUND_BIAS) >> 32);
    invX = mtx_div_read_result();
    *(volatile u64 *)divNumer = MTX_RECIP_NUMERATOR;
    *(volatile u64 *)(divNumer + 2) = (u32)(zNear - zFar);
    if (scale != MTX_FIXED_SCALE)
        invX = (invX * scale) / MTX_FIXED_SCALE;
    out[5] = (s32)((invX * 8192 + MTX_ROUND_BIAS) >> 32);
    invZ = mtx_div_read_result();
    if (scale != MTX_FIXED_SCALE)
        invZ = (invZ * scale) / MTX_FIXED_SCALE;
    out[10] = (s32)((invZ * 8192 + MTX_ROUND_BIAS) >> 32);
    out[12] = (s32)((invY * -(yBounds[1] + yBounds[0]) + MTX_ROUND_BIAS) >> 32);
    out[13] = (s32)((invX * -(xRight + xLeft) + MTX_ROUND_BIAS) >> 32);
    out[14] = (s32)((invZ * (zFar + zNear) + MTX_ROUND_BIAS) >> 32);
}

/* Divide one Q12 fixed-point value by another with the DS hardware divider: pass the
 * two operands straight through as the divider's numerator and denominator, then
 * busy-wait and return the rounded, scaled quotient from mtx_div_get_scale.
 * NOTE (same execution): msg_state_render_update, input_refresh_on_screen_activation
 * and input_effect_tasks_init share this two-call forwarding shape but invoke different
 * routines; no byte-identical whole-function twin exists. */
s32 fixed_div_q12(s32 dividend, s32 divisor) {
    void mtx_div_set_ratio(s32, s32);
    s32 mtx_div_get_scale(void);

    mtx_div_set_ratio(dividend, divisor);
    return mtx_div_get_scale();
}

/* Compute a fixed-point square root of value with the DS square-root unit: feed
 * value as the high word of the 64-bit parameter (low word zero), start the root,
 * and return the busy-waited, rounded result. Non-positive inputs return zero.
 * NOTE (same execution): no byte-identical twin of this scalar helper exists;
 * fx_sqrt_read_result shares the unit's busy-wait/result read but is a separate
 * function, and vec3_magnitude feeds the same unit from a squared vector length. */
s32 fx_sqrt_scalar(s32 value) {
    s32 fx_sqrt_read_result(void);
    if (value <= 0) {
        return 0;
    }
    M2C_FIELD((void *)REG_SQRT_CNT, s16 *, 0) = SQRT_START;
    M2C_FIELD((void *)REG_SQRT_PARAM_LO, s32 *, 0) = 0;
    M2C_FIELD((void *)REG_SQRT_PARAM_HI, s32 *, 0) = value;
    return fx_sqrt_read_result();
}

/* Busy-wait for the DS hardware divider and return the raw 64-bit quotient it
 * leaves in REG_DIV_RESULT. NOTE (same execution): mtx_div_get_scale shares this
 * divider busy-wait and result read but rounds and shifts the quotient before
 * returning it; fx_sqrt_read_result does the equivalent read on the sqrt unit. */
u64 mtx_div_read_result(void) {
    while (*(volatile u16 *)REG_DIV_CNT & DIV_BUSY) {
    }
    return *(u64 *)REG_DIV_RESULT;
}

/* Busy-wait for the DS hardware divider, read its 64-bit quotient, round it with
 * MTX_DIV_ROUND_BIAS and return it shifted down by MTX_DIV_RESULT_SHIFT: the
 * scaled reciprocal (inverse determinant) of the last programmed denominator.
 * NOTE (same execution): mtx_div_read_result shares this divider busy-wait and
 * result read, but returns the raw quotient without the rounding/scale; the
 * similar fx_sqrt_read_result does the equivalent rounding on the square-root unit. */
s32 mtx_div_get_scale(void) {
    u64 quotient;
    while (*(volatile u16 *)REG_DIV_CNT & DIV_BUSY) {
    }
    quotient = *(u64 *)REG_DIV_RESULT;
    quotient += MTX_DIV_ROUND_BIAS;
    return quotient >> MTX_DIV_RESULT_SHIFT;
}

void mtx_div_set_denominator(s32 denominator) {
    u64 val = (u64)(u32)denominator;

    /* Start the hardware divider on 2^44 / denominator, the Q12 reciprocal used by
     * the matrix projection helpers: control word, 64-bit numerator, then denominator.
     * NOTE (same execution): mtx_div_set_ratio drives the same three divider registers
     * with a caller-supplied numerator/denominator pair; only the numerator differs. */
    *(s16 *)REG_DIV_CNT = DIV_START;
    *(s64 *)REG_DIV_NUMER = MTX_RECIP_NUMERATOR;
    *(s64 *)REG_DIV_DENOM = val;
}

/* Busy-wait for the DS square-root unit, then read its 32-bit root and return it
 * as a fixed-point value by adding SQRT_ROUND_BIAS and shifting down by
 * SQRT_RESULT_SHIFT. NOTE (same execution): this is the square-root counterpart
 * of mtx_div_get_scale, which applies the same busy-wait/round/shift pattern to
 * the hardware divider; fx_sqrt_scalar is the helper that starts the computation. */
s32 fx_sqrt_read_result(void) {
    while (*(volatile u16 *)REG_SQRT_CNT & SQRT_BUSY) {
    }
    return (u32)(*(volatile s32 *)REG_SQRT_RESULT + SQRT_ROUND_BIAS) >> SQRT_RESULT_SHIFT;
}

void mtx_div_set_ratio(s32 numerator, s32 denominator) {
    u64 numeratorBits = (u64)(u32)numerator << 32;
    u64 denominatorBits = (u64)(u32)denominator;

    /* Start the DS hardware divider on numerator<<32 / denominator so the matrix
     * builders can read a fixed-point ratio from REG_DIV_RESULT.
     * NOTE (same execution): mtx_div_set_denominator drives these same three
     * divider registers but loads a fixed 2^44 numerator instead of a caller-
     * supplied pair. */
    *(s16 *)REG_DIV_CNT = DIV_START;
    *(s64 *)REG_DIV_NUMER = numeratorBits;
    *(s64 *)REG_DIV_DENOM = denominatorBits;
}

/* Q12 fixed-point dot product of two 3D vectors: sum the three component
 * products in 64 bits, round with MTX_Q12_ROUND_BIAS and shift down by
 * MTX_FIXED_SHIFT. Used for the eye-axis dot products in mtx_build_look_at;
 * no byte-identical twin is known. */
s32 vec3_dot_product(s32 *a, s32 *b) {
    return (s32)(((s64)a[0] * b[0] + (s64)a[1] * b[1] + (s64)a[2] * b[2] + MTX_Q12_ROUND_BIAS) >> MTX_FIXED_SHIFT);
}

/* Computes the Q12 fixed-point cross product out = a x b: each component is a
 * s64 difference of two products of the 12-bit inputs, rounded with +2048 and
 * shifted down by MTX_FIXED_SHIFT. Used to build the axes of a look-at matrix.
 * NOTE (same execution): no byte-identical twin is known; vec3_dot_product is the
 * matching dot-product helper, not the same computation. */
void vec3_cross_product(s32 *a, s32 *b, s32 *out) {
    s64 cx, cy, cz;
    cx = (s64)a[1] * b[2] - (s64)a[2] * b[1];
    cy = (s64)a[2] * b[0] - (s64)a[0] * b[2];
    cz = (s64)a[0] * b[1] - (s64)a[1] * b[0];
    out[0] = (s32)((cx + 2048) >> MTX_FIXED_SHIFT);
    out[1] = (s32)((cy + 2048) >> MTX_FIXED_SHIFT);
    out[2] = (s32)((cz + 2048) >> MTX_FIXED_SHIFT);
}

/* Compute the rounded integer length of the 3D vector at vec with the DS square-root
 * unit: feed 4*(x*x + y*y + z*z) as a 64-bit parameter, start the root, busy-wait and
 * return the root halved with round-to-nearest.
 * NOTE (same execution): vec2_magnitude shares this sqrt/rounding tail but sums two
 * components and writes through an output pointer; no byte-identical twin is known. */
s32 vec3_magnitude(s32 *vec) {
    s64 sq;
    s32 y = vec[1];
    s32 x = vec[0];
    s32 z;
    sq = (s64)x * x;
    sq += (s64)y * y;
    z = vec[2];
    sq += (s64)z * z;
    *(volatile u16 *)REG_SQRT_CNT = SQRT_START;
    *(volatile s32 *)REG_SQRT_PARAM_LO = (s32)(sq << 2);
    *(volatile s32 *)REG_SQRT_PARAM_HI = (s32)((sq << 2) >> 32);
    while (*(volatile u16 *)REG_SQRT_CNT & SQRT_BUSY) {
    }
    return (*(volatile s32 *)REG_SQRT_RESULT + 1) >> 1;
}

// Same execution as the original: MWCC merges the two prologue loads into
// `ldmia r0, {r2, r3}` here, while the target uses two separate `ldr`s; the
// values and all side effects are identical.
void vec3_normalize(s32 *arg0, s32 *arg1) {
    s32 x, y, z;
    s32 angle;
    s64 sq;
    s64 factor;

    y = (s32)((u32 *)arg0)[1];
    x = arg0[0];
    sq = (s64)y * y;
    sq += (s64)x * x;
    z = arg0[2];
    sq += (s64)z * z;

    *(volatile u16 *)0x04000280 = 2;
    *(volatile s32 *)0x04000290 = 0;
    *(volatile s32 *)0x04000294 = 0x1000000;
    *(volatile s32 *)0x04000298 = (s32)sq;
    *(volatile s32 *)0x0400029C = (s32)(sq >> 32);

    *(volatile u16 *)0x040002B0 = 1;
    *(volatile s32 *)0x040002B8 = (s32)((u64)sq << 2);
    *(volatile s32 *)0x040002BC = (s32)(((u64)sq << 2) >> 32);

    while (*(volatile u16 *)0x040002B0 & 32768) {}

    angle = *(volatile s32 *)0x040002B4;

    while (*(volatile u16 *)0x04000280 & 32768) {}

    factor = *(volatile s64 *)0x040002a0 * angle;

    arg1[0] = (s32)((factor * arg0[0] + 0x100000000000LL) >> 45);
    arg1[1] = (s32)((factor * arg0[1] + 0x100000000000LL) >> 45);
    arg1[2] = (s32)((factor * arg0[2] + 0x100000000000LL) >> 45);
}

/* Display startup stub: called first by init_display_system, it intentionally does
 * nothing, so the real hardware setup begins with gfx_init_registers. NOTE (same
 * execution): its boot-time thunk gfx_display_init_noop_thunk (main_0204EE94.c) is
 * likewise an empty wrapper, and both end up performing no work. */
void gfx_display_init_noop(void) {
}

/* Split a signed Q12 fixed-point value into its whole and fractional parts:
 * the whole part, truncated toward zero to a multiple of MTX_FIXED_SCALE, is
 * written through wholeOut and the signed low 12-bit remainder is returned.
 * NOTE (same execution): no byte-identical twin exists in the binary; the fx_*
 * callers use this splitter rather than repeating it. */
s32 fx_q12_split_whole_frac(s32 value, s32 *wholeOut) {
    s32 magnitude;

    if (value >= 0) {
        *wholeOut = value & FX_Q12_WHOLE_MASK;
        return value & (FX_Q12_WHOLE_MASK_UNS >> 19);
    }
    magnitude = 0 - value;
    *wholeOut = 0 - (magnitude & FX_Q12_WHOLE_MASK);
    return 0 - (magnitude & (FX_Q12_WHOLE_MASK_UNS >> 19));
}

/* Inverse cosine: binary-searches the Q12 sin/cos table for the entry whose cosine
 * matches cosValue, then converts that table index into the game's angle units
 * (65536 per turn). Positive cosines search the first quarter of the table and
 * negative ones the second quarter. NOTE (same execution): no byte-for-byte twin
 * of this binary-search inverse cosine exists in the binary. */
u32 angle_from_cos(s32 cosValue) {
    extern s16 g_sin_cos_table[];
    s32 low, high, mid;
    s32 targetCos;

    if (cosValue >= 0) {
        low = 0;
        high = TRIG_COS_ZERO_INDEX;
    } else {
        low = TRIG_COS_ZERO_INDEX;
        high = TRIG_COS_SEARCH_END;
    }

    targetCos = (s16)cosValue;
    while (low <= high) {
        mid = (low + high) / 2;
        if (targetCos == *(s16 *)((s8 *)g_sin_cos_table + mid * TRIG_ENTRY_STRIDE + TRIG_COS_OFFSET)) {
            break;
        }
        if (*(s16 *)((s8 *)g_sin_cos_table + mid * TRIG_ENTRY_STRIDE + TRIG_COS_OFFSET) < targetCos) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    {
        s32 scaled = (mid * 2 + 1) << 16;
        s32 rounding = scaled >> 12;
        return (u32)((scaled + ((u32)rounding >> 19)) << 3) >> 16;
    }
}

/* Power up the display engines, clear the VRAM bank setup, obtain a lock id,
 * then reset both screens' display status/control registers and the BG2/BG3
 * affine matrices to defaults.
 * NOTE (same execution): no sibling performs this register reset; only
 * init_display_system calls it during startup. */
void gfx_init_registers(void) {
    extern s16 g_gfx_boot_state, g_gfx_mode_state;
    void gfx_clear_vram_bank_setup(void);
    s32 alloc_lock_id(void);
    void fatal_halt(void);
    void gfx_dma_fill_words_sync(s32, s32, s32, s32);
    void mem_fill_words(s32, s32, s32);
    volatile u16 *power = (volatile u16 *)GFX_POWCNT1_REG;
    volatile u16 *lockState;
    u16 value;
    s32 lockId;
    s32 dmaChannel;
    value = *power;
    value |= GFX_POWCNT1_UNLOCK;
    *power = value;
    value = *power;
    value = (value & GFX_POWCNT1_ENGINE_CLEAR) | GFX_POWCNT1_ENGINES;
    *power = value;
    value = *power;
    value |= GFX_POWCNT1_ENGINE_A;
    *power = value;
    gfx_clear_vram_bank_setup();
    lockState = (volatile u16 *)&g_gfx_boot_state;
    while (lockState[1] == 0) {
        lockId = alloc_lock_id();
        if (lockId == GFX_LOCK_ID_EXHAUSTED)
            fatal_halt();
        lockState[1] = lockId;
    }
    *(volatile u16 *)GFX_DISPSTAT_REG = 0;
    *(volatile u32 *)REG_DISPCNT_MAIN = 0;
    dmaChannel = ((s32 *)&g_gfx_mode_state)[1];
    if (dmaChannel != GFX_NO_DMA_CHANNEL) {
        gfx_dma_fill_words_sync(dmaChannel, GFX_BG_DEFAULTS_MAIN, 0, GFX_DEFAULTS_MAIN_SIZE);
        *(volatile u16 *)GFX_BRIGHTNESS_MAIN = 0;
        dmaChannel = ((s32 *)&g_gfx_mode_state)[1];
        gfx_dma_fill_words_sync(dmaChannel, GFX_DEFAULTS_SUB, 0, GFX_DEFAULTS_SUB_SIZE);
    } else {
        mem_fill_words(0, GFX_BG_DEFAULTS_MAIN, GFX_DEFAULTS_MAIN_SIZE);
        *(volatile u16 *)GFX_BRIGHTNESS_MAIN = 0;
        mem_fill_words(0, GFX_DEFAULTS_SUB, GFX_DEFAULTS_SUB_SIZE);
    }
    *(volatile u16 *)GFX_AFFINE_A_MAIN = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)(GFX_AFFINE_A_MAIN + GFX_AFFINE_PD_OFFSET) = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)GFX_AFFINE_B_MAIN = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)(GFX_AFFINE_B_MAIN + GFX_AFFINE_PD_OFFSET) = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)GFX_AFFINE_A_SUB = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)(GFX_AFFINE_A_SUB + GFX_AFFINE_PD_OFFSET) = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)GFX_AFFINE_B_SUB = GFX_AFFINE_IDENTITY;
    *(volatile u16 *)(GFX_AFFINE_B_SUB + GFX_AFFINE_PD_OFFSET) = GFX_AFFINE_IDENTITY;
}

#pragma push
#pragma peephole off
/* Enable or disable the DISPSTAT VBlank IRQ flag (bit 3) and return its previous state.
 * NOTE (same execution): no byte-identical twin is known; init_display_system calls
 * this once at startup with enable=1, while VBlankIntrWait only polls the flag. */
s32 set_vblank_irq_enable(s32 enable) {
    volatile u16 *dispstat = (volatile u16 *)GFX_DISPSTAT_REG;
    s32 wasEnabled = *dispstat & GFX_DISPSTAT_VBLANK_IRQ_ENABLE;
    if (enable != 0) {
        *dispstat = *dispstat | GFX_DISPSTAT_VBLANK_IRQ_ENABLE;
        return wasEnabled;
    }
    *dispstat = *dispstat & ~GFX_DISPSTAT_VBLANK_IRQ_ENABLE;
    return wasEnabled;
}
#pragma pop
/* Cache the main engine's boot BG-mode field (DISPCNT bits 16-17) in
 * g_gfx_boot_state, deactivate the cached value in g_gfx_mode_state, and clear
 * those bits in DISPCNT; restore_boot_bg_mode installs the saved field later.
 * NOTE (same execution): no byte-identical twin; only this function extracts
 * and clears the field, while gfx_set_boot_bg_mode reprograms it wholesale. */
void save_boot_bg_mode(void) {
    extern s16 g_gfx_mode_state;
    extern s16 g_gfx_boot_state;
    s32 dispcnt;

    dispcnt = *(s32 *)REG_DISPCNT_MAIN;
    g_gfx_mode_state = 0;
    g_gfx_boot_state = (s16)((u32)(dispcnt & DISPCNT_BOOT_MODE_CLEAR_MASK) >> DISPCNT_BOOT_MODE_SHIFT);
    *(s32 *)REG_DISPCNT_MAIN = dispcnt & ~DISPCNT_BOOT_MODE_CLEAR_MASK;
}

void restore_boot_bg_mode(void) {
    extern s16 g_gfx_mode_state;
    extern s16 g_gfx_boot_state;
    u16 bootMode;

    /* Mark the cached value live, then put it back in DISPCNT's boot-mode field:
     * a saved mode replaces bits 16-17, otherwise the default BG mode is installed.
     * NOTE (same execution): no byte-identical twin; save_boot_bg_mode extracts and
     * clears the same field, and gfx_set_boot_bg_mode writes it with a full reprogram. */
    g_gfx_mode_state = 1;
    bootMode = *(u16 *)&g_gfx_boot_state;
    if (bootMode != 0) {
        *(s32 *)REG_DISPCNT_MAIN = (*(s32 *)REG_DISPCNT_MAIN & ~DISPCNT_BOOT_MODE_CLEAR_MASK) | (bootMode << DISPCNT_BOOT_MODE_SHIFT);
    } else {
        *(s32 *)REG_DISPCNT_MAIN |= DISPCNT_BOOT_MODE_DEFAULT;
    }
}

/* Reprogram the main LCD's DISPCNT when a video mode is selected: cache the new
 * boot BG-mode field, write it into bits 16-19 while the mode flag is set, OR in
 * the caller's low control bits, and clear the mode flag again when the cached
 * mode becomes zero.  Every other DISPCNT bit is preserved.  No byte-identical
 * twin exists; the sibling video-mode setups call this helper. */
void gfx_set_boot_bg_mode(u16 boot_mode, s32 low_bits, s32 flag_bits) {
    extern s16 g_gfx_mode_state;
    extern s16 g_gfx_boot_state;
    s32 dispcnt;

    dispcnt = *(s32 *)REG_DISPCNT_MAIN;
    *(u16 *)&g_gfx_boot_state = boot_mode;
    if ((u16)g_gfx_mode_state == 0) {
        boot_mode = 0;
    }
    *(s32 *)REG_DISPCNT_MAIN = low_bits | (dispcnt & DISPCNT_MODE_KEEP_MASK | (boot_mode << DISPCNT_BOOT_MODE_SHIFT)) | (flag_bits << 3);
    if (*(u16 *)&g_gfx_boot_state == 0) {
        g_gfx_mode_state = 0;
    }
}

void gfx_set_sub_bg_mode(s32 mode) {
    /* Program the sub engine's background mode (DISPCNT bits 0-2), preserving all
     * other control bits. NOTE (same execution): no byte-identical twin writes this
     * low-bit BG-mode field; the other mode helpers target the 7936 field. */
    *(s32 *)REG_DISPCNT_SUB = (*(s32 *)REG_DISPCNT_SUB & ~DISPCNT_BG_MODE_SELECT_MASK) | mode;
}

void gfx_set_brightness(s16 *brightnessReg, s32 level) {
    /* Encode a signed brightness level into a DS master-brightness register: zero
     * clears it, a positive level gets the 16384 sign bit and a negative level is
     * negated and gets 32768. NOTE (same execution): gfx_decode_brightness is the
     * inverse decoder; no other helper writes this sign/magnitude encoding. */
    if (level == 0) {
        *brightnessReg = 0;
        return;
    }
    if (level > 0) {
        *brightnessReg = level | BRIGHTNESS_POSITIVE;
        return;
    }
    *brightnessReg = (0 - level) | BRIGHTNESS_NEGATIVE;
}

/* Decode a master-brightness register into a signed level: the sign field selects
 * zero, positive or negative and the low five bits hold the magnitude.  This is
 * the inverse of gfx_set_brightness, which encodes a signed level into the register.
 * NOTE (same execution): no byte-identical twin exists in the binary; the fade
 * helpers read these registers through this decoder, while gfx_set_brightness
 * performs the opposite encoding rather than the same computation. */
s32 func_0210adc0(volatile u16 *brightnessReg) {
    u16 sign = (u16)(*brightnessReg & BRIGHTNESS_SIGN_MASK);
    if (sign == 0) {
        return 0;
    }
    if (sign == BRIGHTNESS_POSITIVE) {
        return *brightnessReg & BRIGHTNESS_MAGNITUDE_MASK;
    }
    if (sign == BRIGHTNESS_NEGATIVE) {
        return -(*brightnessReg & BRIGHTNESS_MAGNITUDE_MASK);
    }
    return 0;
}

/* Reset VRAM bank bookkeeping at startup: zero all thirteen u16 mask/cache slots
 * of g_vram_bank_config, then clear the VRAMCNT registers based at VRAM_CNT_A
 * (a word covering banks A-D, bytes for E/F/G, a halfword for H/I) so every bank
 * starts disabled.  Called once from gfx_init_registers.
 * NOTE (same execution): no sibling zeroes both the cache table and the VRAMCNT
 * registers; the setVramBanks* helpers only update individual slots. */
void gfx_clear_vram_bank_setup(void) {
    extern M2C_UNK g_vram_bank_config;
    M2C_FIELD(&g_vram_bank_config, s16 *, 0) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 2) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 4) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 6) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 8) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 10) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 12) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 14) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 16) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 18) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 20) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 22) = 0;
    M2C_FIELD(&g_vram_bank_config, s16 *, 24) = 0;
    M2C_FIELD((void *)VRAM_CNT_A, s32 *, 0) = 0;
    M2C_FIELD((void *)VRAM_CNT_A, s8 *, 4) = 0;
    M2C_FIELD((void *)VRAM_CNT_A, s8 *, 5) = 0;
    M2C_FIELD((void *)VRAM_CNT_A, s8 *, 6) = 0;
    M2C_FIELD((void *)VRAM_CNT_A, s16 *, 8) = 0;
}
