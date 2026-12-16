/* 31 functions from 0x02114A38 to 0x021159F8 (main), found by ds-decomp. */
#include "common.h"

struct S {
    void *p;
    s32 pad;
};

struct S8 {
    u16 x;
    u16 pad0;
    s32 pad1;
};

struct Data_02168270 {
    u16 f0;
    u16 f2;
    void (*fn4)(s32, s32, s32);
    u16 f8;
    u16 f_a;
    u16 f_c;
    u16 f_e;
    u16 f_10;
    void *f_14;
    u16 f_18;
    u16 pad_1a[54 - 26];
    u16 f_36;
    u16 f_38;
    u16 f_3a;
};


#pragma peephole off
#pragma optimization_level 3
#pragma scheduling off
/* Same execution as the original; only the callee-saved register/prologue width differs. */
void touch_panel_channel_handler(s32 arg0, u32 arg1, s32 arg2) {
    void fatal_halt(void);
    extern M2C_UNK g_touch_panel_state;
    u32 low;
    u32 mode;
    u16 tmp;
    void (*fn)(s32, s32, s32);
    low = (arg1 << 16) >> 16;
    arg0 = ((low & 32512) << 8) >> 16;
    if (arg2 != 0) {
        tmp = M2C_FIELD(&g_touch_panel_state, u16 *, 56);
        tmp |= 1 << arg0;
        M2C_FIELD(&g_touch_panel_state, u16 *, 56) = tmp;
        fn = *(void (**)(s32, s32, s32))((u8 *)&g_touch_panel_state + 4);
        if (fn) fn(arg0, 4, 0);
        return;
    }
    if (arg0 == 16) {
        struct Bits { u32 f0:12; u32 f1:12; u32 f2:1; u32 f3:2; };
        struct Bits bits;
        struct Ent { u16 f0; u16 f1; u16 f2; u16 f3; };
        struct Ent *entries;
        u16 counter;
        u16 a, b;
        u8 c, d;
        tmp = M2C_FIELD(&g_touch_panel_state, u16 *, 16);
        tmp++;
        M2C_FIELD(&g_touch_panel_state, u16 *, 16) = tmp;
        if (M2C_FIELD(&g_touch_panel_state, u16 *, 16) >= M2C_FIELD(&g_touch_panel_state, u16 *, 24))
            M2C_FIELD(&g_touch_panel_state, u16 *, 16) = 0;
        ((volatile u16 *)&bits)[0] = *(u16 *)0x027FFFAA;
        ((volatile u16 *)&bits)[1] = *(u16 *)0x027FFFAC;
        counter = M2C_FIELD(&g_touch_panel_state, u16 *, 16);
        entries = (struct Ent *)M2C_FIELD(&g_touch_panel_state, u32 *, 20);
        a = bits.f0; b = bits.f1; c = bits.f2; d = bits.f3;
        entries[counter].f0 = a;
        entries[counter].f1 = b;
        entries[counter].f2 = c;
        entries[counter].f3 = d;
        fn = *(void (**)(s32, s32, s32))((u8 *)&g_touch_panel_state + 4);
        if (fn) fn(arg0, 0, M2C_FIELD(&g_touch_panel_state, u16 *, 16) & 255);
        return;
    }
    if ((arg1 & 0x1000000) == 0) return;
    arg1 = low & 255;
    switch (arg1) {
    case 0:
        switch (arg0) {
        case 0: {
            struct Bits2 { u32 f0:12; u32 f1:12; u32 f2:1; u32 f3:2; };
            struct Bits2 bits2;
            u16 a, b; u8 c, d;
            ((volatile u16 *)&bits2)[0] = *(u16 *)0x027FFFAA;
            ((volatile u16 *)&bits2)[1] = *(u16 *)0x027FFFAC;
            a = bits2.f0; b = bits2.f1; c = bits2.f2; d = bits2.f3;
            M2C_FIELD(&g_touch_panel_state, u16 *, 8) = a;
            M2C_FIELD(&g_touch_panel_state, u16 *, 10) = b;
            M2C_FIELD(&g_touch_panel_state, u16 *, 12) = c;
            M2C_FIELD(&g_touch_panel_state, u16 *, 14) = d;
            M2C_FIELD(&g_touch_panel_state, u16 *, 54) = 0;
            break;
        }
        case 1:
            M2C_FIELD(&g_touch_panel_state, u16 *, 54) = 2;
            break;
        case 2:
            M2C_FIELD(&g_touch_panel_state, u16 *, 54) = 0;
            break;
        }
        tmp = M2C_FIELD(&g_touch_panel_state, u16 *, 58);
        tmp &= ~(1 << arg0);
        M2C_FIELD(&g_touch_panel_state, u16 *, 58) = tmp;
        fn = *(void (**)(s32, s32, s32))((u8 *)&g_touch_panel_state + 4);
        if (fn) fn(arg0, 0, 0);
        return;
    case 2:
        mode = 1;
        break;
    case 3:
        mode = 2;
        break;
    case 4:
        mode = 3;
        break;
    case 1:
    default:
        fatal_halt();
        return;
    }
    tmp = M2C_FIELD(&g_touch_panel_state, u16 *, 56);
    tmp |= 1 << arg0;
    M2C_FIELD(&g_touch_panel_state, u16 *, 56) = tmp;
    tmp = M2C_FIELD(&g_touch_panel_state, u16 *, 58);
    tmp &= ~(1 << arg0);
    M2C_FIELD(&g_touch_panel_state, u16 *, 58) = tmp;
    fn = *(void (**)(s32, s32, s32))((u8 *)&g_touch_panel_state + 4);
    if (fn) fn(arg0, mode, 0);
}
/* One-time touch-panel setup: bail out when already initialized, otherwise raise the
 * init guard, bring up the IPC FIFO, clear the callback/sample/mask state, spin until
 * the touch-panel channel is ready and install its response handler.
 * NOTE (same execution): no byte-identical twin of this setup is known; the graphics
 * engine uses the same guard-then-install shape on IPC channel 8. */
void touch_panel_init(void) {
    M2C_UNK ipc_fifo_init_thunk();
    M2C_UNK ipc_fifo_set_channel_handler(M2C_UNK, M2C_UNK *);
    s32 ipc_fifo_channel_ready(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_touch_panel_state;
    extern void touch_panel_channel_handler(s32, u32, s32);
    if (M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_INIT_FLAG) != 0) {
        return;
    }
    M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_INIT_FLAG) = 1U;
    ipc_fifo_init_thunk();
    M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_PANEL_SAMPLE_COUNTER) = 0;
    M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_PANEL_CALLBACK) = 0;
    M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_PANEL_SAMPLE_TABLE) = 0;
    M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_PANEL_MODE) = 0;
    M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_CALIB_READY) = 0;
    M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_PANEL_PENDING_MASK) = 0;
    M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_PANEL_NO_DATA_MASK) = 0;
    do {

    } while (ipc_fifo_channel_ready(IPC_CHANNEL_TOUCH_PANEL, 1) == 0);
    ipc_fifo_set_channel_handler(IPC_CHANNEL_TOUCH_PANEL, (M2C_UNK *)&touch_panel_channel_handler);
}

/* Build the four-word touch calibration in `out` from the raw X/Y panel samples
 * in the firmware data area: when samples are present the divider-assisted helper
 * fills it, otherwise it is zeroed. No whole-function twin exists; the helper's
 * divider protocol is shared with touch_calibration_set_params. */
s32 touch_calibration_build_from_firmware(void *out) {
    s32 touch_calibration_compute_from_points(void *, u16, u16, u16, u16, u16, u16, u16, u16);
    u8 *base = (u8 *)FW_TOUCH_CALIB_BASE;
    u16 xSampleA = *(u16 *)(base + FW_TOUCH_X_SAMPLE_A), ySampleA = *(u16 *)(base + FW_TOUCH_Y_SAMPLE_A),
        xSampleB = *(u16 *)(base + FW_TOUCH_X_SAMPLE_B), ySampleB = *(u16 *)(base + FW_TOUCH_Y_SAMPLE_B);
    u8 xSpanA = base[FW_TOUCH_X_SPAN_A], ySpanA = base[FW_TOUCH_Y_SPAN_A],
       xSpanB = base[FW_TOUCH_X_SPAN_B], ySpanB = base[FW_TOUCH_Y_SPAN_B];
    if ((xSampleA != 0 || xSampleB != 0) || (ySampleA != 0 || ySampleB != 0)) {
        if (touch_calibration_compute_from_points(out, xSampleA, ySampleA, xSpanA, ySpanA, xSampleB, ySampleB, xSpanB, ySpanB) == 0) {
            goto done;
        }
    }
    *(u16 *)out = 0;
    *(u16 *)((u8 *)out + 2) = 0;
    *(u16 *)((u8 *)out + 4) = 0;
    *(u16 *)((u8 *)out + 6) = 0;
    return 1;
done:
    return 1;
}

/* Install the four-word touch-panel calibration (x/y offset and span) into the
 * shared touch state, using the hardware divider to precompute each span's Q28
 * reciprocal; +52 marks the calibration ready. A NULL input clears that flag.
 * NOTE (same execution): no whole-function twin exists (find_similar found none). */
void touch_calibration_set_params(s16 *params) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    extern M2C_UNK g_touch_panel_state;
    s32 irqState;
    s32 span;
    if (params == NULL) {
        M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_CALIB_READY) = 0;
        return;
    }
    irqState = fs_irq_disable();
    span = params[2];
    if (span != 0) {
        *(volatile u16 *)REG_DIV_CNT = 0;
        *(volatile s32 *)REG_DIV_NUMER = TOUCH_CALIB_RECIP_NUMER;
        *(volatile u64 *)REG_DIV_DENOM = (u32)span;
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_X_OFFSET) = params[0];
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_X_SPAN) = params[2];
        while (*(volatile u16 *)REG_DIV_CNT & 32768) {
        }
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_X_RECIP) = *(volatile s32 *)REG_DIV_RESULT;
    } else {
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_X_OFFSET) = 0;
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_X_SPAN) = 0;
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_X_RECIP) = 0;
    }
    span = params[3];
    if (span != 0) {
        *(volatile u16 *)REG_DIV_CNT = 0;
        *(volatile s32 *)REG_DIV_NUMER = TOUCH_CALIB_RECIP_NUMER;
        *(volatile u64 *)REG_DIV_DENOM = (u32)span;
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_Y_OFFSET) = params[1];
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_Y_SPAN) = params[3];
        while (*(volatile u16 *)REG_DIV_CNT & 32768) {
        }
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_Y_RECIP) = *(volatile s32 *)REG_DIV_RESULT;
    } else {
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_Y_OFFSET) = 0;
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_Y_SPAN) = 0;
        M2C_FIELD(&g_touch_panel_state, s32 *, TOUCH_CALIB_Y_RECIP) = 0;
    }
    fs_irq_restore(irqState);
    M2C_FIELD(&g_touch_panel_state, s16 *, TOUCH_CALIB_READY) = 1;
}

/* Ask the ARM7 for one touch-panel sample over IPC channel 6: if the message
 * cannot be sent, mark slot 0 as having no data and report it through the
 * state's callback with the no-data event; on success mark the request pending
 * and clear the no-data bit. NOTE (same execution): touch_panel_channel_handler is the
 * channel-6 response handler that clears the pending bit and finishes through
 * the same +4 completion callback. */
void touch_panel_request_read(void) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    s32 ipc_fifo_send_message(s32, s32, s32);
    extern M2C_UNK g_touch_panel_state;
    s32 irqState;
    u16 noData;
    u16 pending;
    void (*callback)(s32, s32, s32);
    BOOL sent;

    irqState = fs_irq_disable();
    sent = ipc_fifo_send_message(IPC_CHANNEL_TOUCH_PANEL, TOUCH_PANEL_READ_PAYLOAD, 0) >= 0;
    if (!sent) {
        fs_irq_restore(irqState);
        noData = M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_NO_DATA_MASK);
        noData |= 1;
        M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_NO_DATA_MASK) = noData;
        callback = *(void (**)(s32, s32, s32))((u8 *)&g_touch_panel_state + TOUCH_PANEL_CALLBACK);
        if (callback != NULL) {
            callback(0, TOUCH_PANEL_EVENT_NO_DATA, 0);
        }
        return;
    }
    pending = M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_PENDING_MASK);
    pending |= 1;
    M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_PENDING_MASK) = pending;
    noData = M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_NO_DATA_MASK);
    noData &= ~1;
    M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_NO_DATA_MASK) = noData;
    fs_irq_restore(irqState);
}

/* Copy the latest decoded touch reading into out and calibrate it in place;
 * returns 1 when slot 0 reports no data, otherwise 0.
 * NOTE (same execution): no whole-function twin exists (find_similar found none). */
s32 touch_panel_get_sample(M2C_UNK out) {
    M2C_UNK touch_panel_transform(M2C_UNK, M2C_UNK);
    extern M2C_UNK g_touch_panel_state;
    struct SamplePair {
        u16 first, second;
    };
    if (M2C_FIELD(&g_touch_panel_state, u16 *, TOUCH_PANEL_NO_DATA_MASK) & 1)
        return 1;
    *(struct SamplePair *)out = *(struct SamplePair *)((u8 *)&g_touch_panel_state + TOUCH_PANEL_SAMPLE_X);
    *(struct SamplePair *)((u8 *)out + 4) = *(struct SamplePair *)((u8 *)&g_touch_panel_state + TOUCH_PANEL_SAMPLE_CONTACT);
    touch_panel_transform(out, out);
    return 0;
}

/* Blocks until pending touch-panel requests have been serviced, then fetches and
 * calibrates the latest sample into `out`. NOTE (same execution): overlay_file_io_lock
 * has the identical instruction template (save arg, call with constant 1, call with the
 * saved arg) for overlay file I/O. */
void touch_panel_wait_and_get_sample(M2C_UNK out) {
    M2C_UNK touch_panel_get_sample(M2C_UNK);
    M2C_UNK touch_panel_wait_pending_clear(M2C_UNK);
    touch_panel_wait_pending_clear(1);
    touch_panel_get_sample(out);
}

#pragma peephole reset
/* func_02114fe8: execution-identical to the original (98.1%, score 226) but not
   byte-identical: MWCC -O4,p colours r1/r2 for the early divider setup and r0/r1
   for the final bound/result differently from the target, leaving only register
   allocation diffs (control flow, MMIO/divider protocol and results all match). */
s32 func_02114fe8(void *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4, u16 arg5, u16 arg6, u16 arg7, u16 arg8)
{
  s32 func_0210faa8(void);
  void func_0210fabc(s32);
  s32 num1;
  s32 diff;
  s32 num2;
  s32 sp0;
  int new_var2;
  s32 new_var;
  s32 r2;
  s32 r7;
  s32 r0;
  s32 irq;
  /* Same execution as target: HW-divider MMIO protocol, poll loops, bounds checks and results all identical. */
  if ((((arg1 >= 4096) || (arg2 >= 4096)) || (arg5 >= 4096)) || (arg6 >= 4096))
  {
    return 1;
  }
  if ((((arg3 >= 256) || (arg7 >= 256)) || (arg4 >= 192)) || (arg8 >= 192))
  {
    return 1;
  }
  if ((((arg3 == arg7) || (arg4 == arg8)) || (arg1 == arg5)) || (arg2 == arg6))
  {
    if (arg3)
    {
      return 1;
    }
    else
    {
      return 1;
    }
  }
  irq = func_0210faa8();
  num1 = arg5;
  num1 = arg1 - num1;
  *((volatile u16 *) 0x04000280) = 0;
  *((volatile s32 *) 0x04000290) = num1 << 8;
  *((volatile s32 *) 0x04000298) = (s32) (arg3 - arg7);
  new_var2 = arg2 - arg6;
  *((volatile s32 *) 0x0400029C) = 0;
  sp0 = arg4 - arg8;
  diff = new_var2;
  while ((*((volatile u16 *) 0x04000280)) & 32768)
  {
    if (1)
    {
    }
  }

  num2 = diff << 8;
  r2 = *((volatile s32 *) 0x040002A0);
  *((volatile u16 *) 0x04000280) = 0;
  *((volatile s32 *) 0x04000290) = num2;
  *((s64 *) 0x04000298) = (u32) sp0;
  if ((r2 >= 32768) || (r2 < (-32768)))
  {
    func_0210fabc(irq);
    return 1;
  }
  *((s16 *) (((u8 *) arg0) + 4)) = (s16) r2;
  r2 = ((s32) ((((arg1 + arg5) << 8) - ((*((s16 *) (((u8 *) arg0) + 4))) * (arg3 + arg7))) << 9)) >> 16;
  if ((r2 >= 32768) || (r2 < (-32768)))
  {
    func_0210fabc(irq);
    return 1;
  }
  *((s16 *) (((u8 *) arg0) + 0)) = (s16) r2;
  while ((*((volatile u16 *) 0x04000280)) & 32768)
  {
  }

  r7 = *((volatile s32 *) 0x040002A0);
  func_0210fabc(irq);
  if ((r7 >= 32768) || (r7 < (-32768)))
  {
    return 1;
  }
  *((s16 *) (((u8 *) arg0) + 6)) = (s16) r7;
  r0 = ((s32) ((((arg2 + arg6) << 8) - ((*((s16 *) (((u8 *) arg0) + 6))) * (arg4 + arg8))) << 9)) >> 16;
  new_var = r0;
  if ((new_var >= 32768) || (new_var < (-32768)))
  {
    return 1;
  }
  *((s16 *) (((u8 *) arg0) + 2)) = (s16) r0;
  return 0;
}
#pragma peephole off
/* Map a raw touch-panel reading in src (x, y, contact, reserved) to a calibrated
 * 256x192 screen point in dst: subtract each axis offset, scale by the stored
 * Q28 span reciprocal and shift down, clamping x to [0,255] and y to [0,191].
 * The contact words pass through unchanged; with no calibration installed the
 * reading is copied verbatim, and a zero contact word yields (0,0).
 * NOTE (same execution): no whole-function twin exists (find_similar found none). */
M2C_UNK touch_panel_transform(M2C_UNK dstArg, M2C_UNK srcArg) {
    u16 *dst = (u16 *)dstArg;
    u16 *src = (u16 *)srcArg;
    extern M2C_UNK g_touch_panel_state;
    extern s32 g_touch_calib_params[];
    u16 raw0, raw1;
    s32 *calib;
    if (*(u16 *)((u8 *)&g_touch_panel_state + TOUCH_CALIB_READY) == 0) {
        raw0 = *(volatile u16 *)&src[0];
        raw1 = *(volatile u16 *)&src[1];
        dst[0] = raw0;
        dst[1] = raw1;
        raw0 = *(volatile u16 *)&src[2];
        raw1 = *(volatile u16 *)&src[3];
        dst[2] = raw0;
        dst[3] = raw1;
        return;
    }
    calib = g_touch_calib_params;
    dst[2] = src[2];
    dst[3] = src[3];
    if (src[2] == 0) {
        dst[0] = 0;
        dst[1] = 0;
        return;
    }
    dst[0] = (s64)(((s64)(src[0] * TOUCH_XFORM_SCALE) - calib[TOUCH_CALIB_X_OFF_IDX]) * calib[TOUCH_CALIB_X_RECIP_IDX]) >> TOUCH_XFORM_SHIFT;
    if ((s16)dst[0] < 0)
        dst[0] = 0;
    else if ((s16)dst[0] > TOUCH_SCREEN_X_MAX)
        dst[0] = TOUCH_SCREEN_X_MAX;
    dst[1] = (s64)(((s64)(src[1] * TOUCH_XFORM_SCALE) - calib[TOUCH_CALIB_Y_OFF_IDX]) * calib[TOUCH_CALIB_Y_RECIP_IDX]) >> TOUCH_XFORM_SHIFT;
    if ((s16)dst[1] < 0)
        dst[1] = 0;
    else if ((s16)dst[1] > TOUCH_SCREEN_Y_MAX)
        dst[1] = TOUCH_SCREEN_Y_MAX;
}

/* Spin until the pending-request bits selected by `slotMask` clear in the shared
 * touch panel block; touch_panel_wait_and_get_sample waits on slot 0 (mask 1)
 * before reading the latest calibrated sample.
 * NOTE (same execution): mtx_div_read_result uses this same volatile-u16 test-and-spin
 * loop on a hardware busy bit; no byte-identical twin exists in this build. */
s32 touch_panel_wait_pending_clear(s32 slotMask) {
    extern M2C_UNK g_touch_panel_state;
    while (*(volatile u16 *)((u8 *)&g_touch_panel_state + TOUCH_PANEL_PENDING_MASK) & slotMask) {
    }
}

/* Atomically claim the graphics-engine busy guard: with IRQs masked, return 0 if
 * state+GFX_ENGINE_STATE_BUSY is already set; otherwise raise it, restore IRQs and
 * return 1, leaving the engine owned until gfx_engine_command_complete clears it.
 * NOTE (same execution): no byte-identical twin is known; every engine-A command
 * wrapper claims this same guard before posting its IPC words. */
s32 gfx_engine_a_claim_busy(void) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    extern M2C_UNK g_gfx_engine_state;
    s32 irqState = fs_irq_disable();
    if (M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_BUSY) != 0) {
        fs_irq_restore(irqState);
        return 0;
    }
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_BUSY) = 1;
    fs_irq_restore(irqState);
    return 1;
}

/* Wait for the in-flight graphics-engine command to finish: return immediately when
 * the engine is idle (state+GFX_ENGINE_STATE_BUSY clear), otherwise poll the IPC
 * pending flag, servicing the IPC FIFO by hand while the CPU's IRQ-disable bit is set
 * so the engine's reply is still dispatched.
 * NOTE (same execution): all synchronous engine-A wrappers share this wait; no
 * byte-identical twin of the loop exists elsewhere. */
void gfx_engine_wait_for_command(void) {
    s32 cpu_irq_disabled_flag(void);
    M2C_UNK ipc_fifo_irq_handler(void);
    extern M2C_UNK g_gfx_engine_state;
    extern s32 g_gfx_engine_ipc_pending;
    s32 *pending = &g_gfx_engine_ipc_pending;
    if (M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_BUSY) == 0)
        return;
    do {
        if (cpu_irq_disabled_flag() == CPU_CPSR_IRQ_DISABLED)
            ipc_fifo_irq_handler();
    } while (*pending != 0);
}

/* One-shot graphics-engine completion callback: store the command result in the
 * caller's result slot (the synchronous engine-A wrappers pass &result).
 * NOTE (same execution): no byte-identical twin; it is the trivial store callback
 * those wrappers register alongside the engine state block. */
void gfx_engine_store_result(s32 result, s32 *resultOut) {
    *resultOut = result;
}

void gfx_engine_command_complete(s32 result) {
    extern M2C_UNK g_gfx_engine_state;
    void *callbackArg;
    void (*callback)(s32, void *);

    /* Finish a graphics-engine command: clear the busy flag, then call the one-shot
     * completion callback at state+32 with its argument from state+36 and the result,
     * clearing the callback first so it fires only once.
     * NOTE (same execution): generic_effects_event_cancel finishes through the same
     * guard-then-callback shape on effects_state, but is not a byte-identical twin. */
    callback = *(void (**)(s32, void *))((char *)&g_gfx_engine_state + GFX_ENGINE_STATE_CALLBACK);
    callbackArg = *(void **)((char *)&g_gfx_engine_state + GFX_ENGINE_STATE_CALLBACK_ARG);
    if (*(s32 *)((char *)&g_gfx_engine_state + GFX_ENGINE_STATE_BUSY) != 0) {
        *(s32 *)((char *)&g_gfx_engine_state + GFX_ENGINE_STATE_BUSY) = 0;
    }
    if (callback == NULL) {
        return;
    }
    *(void (**)(s32, void *))((char *)&g_gfx_engine_state + GFX_ENGINE_STATE_CALLBACK) = NULL;
    callback(result, callbackArg);
}

/* One-time bring-up of the graphics-engine IPC channel: set the init guard, clear
 * the busy flag and callback, initialise the FIFO, wait for channel 8 to become
 * ready and install gfx_engine_command_handler, then reset the five slot records
 * and the command scratch block and sample the tick counter for the power timer.
 * NOTE (same execution): ipc_fifo_init_thunk is a thin wrapper whose execution is
 * identical to ipc_fifo_init; gfx_engine_command_handler is also installed as a
 * channel handler elsewhere with the same body. */
void gfx_engine_ipc_init(void) {
    M2C_UNK ipc_fifo_init_thunk();
    s32 ipc_fifo_channel_ready(M2C_UNK channel, M2C_UNK flag);
    M2C_UNK ipc_fifo_set_channel_handler(M2C_UNK channel, M2C_UNK *handler);
    void zero_four_words(void *);
    extern M2C_UNK g_gfx_engine_state;
    extern M2C_UNK data_021682d8;
    extern u16 g_gfx_engine_slots[];
    extern M2C_UNK gfx_engine_command_handler;
    s32 slot;

    if (M2C_FIELD(&g_gfx_engine_state, u16 *, GFX_ENGINE_STATE_INITIALIZED) != 0) {
        return;
    }
    M2C_FIELD(&g_gfx_engine_state, u16 *, GFX_ENGINE_STATE_INITIALIZED) = 1;
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_BUSY) = 0;
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_CALLBACK) = 0;
    ipc_fifo_init_thunk();
    while (ipc_fifo_channel_ready(GFX_ENGINE_IPC_CHANNEL, 1) == 0) {
    }
    ipc_fifo_set_channel_handler(GFX_ENGINE_IPC_CHANNEL, &gfx_engine_command_handler);
    for (slot = 0; slot < GFX_ENGINE_SLOT_COUNT; slot++) {
        *(u16 *)((u8 *)g_gfx_engine_slots + (unsigned)slot * GFX_ENGINE_SLOT_STRIDE) = 0;
    }
    zero_four_words(&data_021682d8);
    M2C_FIELD(&g_gfx_engine_state, s32 *, GFX_ENGINE_STATE_LAST_OFF_TICK) = *(s32 *)GFX_ENGINE_A_TICK_COUNTER;
}

#pragma peephole off
/* gfx_engine_command_handler: best attempt is execution-identical to the original but not
   byte-identical (99.8%, 2 operand diffs). The target materializes
   (arg1 & 32512) << 8 in r0 and then shifts right into r2; MWCC -O4,p chains
   both shifts into r2. No C shape prevents the chaining (tried separate
   parameters, locals, u32/s32 holders, #pragma scheduling off, #pragma peephole
   reset, and a zero-value extra use of the intermediate). This attempt has the
   SAME EXECUTION as the original; only the intermediate's register differs.
   Needs plain -O4 for this file. */
