/* 49 functions from 0x0210FD48 to 0x02110D3C (main), found by ds-decomp. */
#include "common.h"
#pragma asm_intrinsic(__swp)
typedef struct {
    u32 a, b, c;
} Copy12;

typedef struct {
    u32 a, b, c, d, e, f, g, h, i, j, k, l;
} Copy48;

/* Write a raw mode byte to the HALTCNT register at 0x04000247 to request the
 * ARM9 halt/sleep state; gx_dma_reset_all strobes mode 3 during startup.
 * NOTE (same execution): no byte-identical twin; func_0210b3a8's VRAM bank-map
 * case 11 strobes this same register too, but alongside several bank-control
 * bytes. */
void haltcnt_write(s8 mode) {
    *(s8 *)REG_HALTCNT = mode;
}

void gfx_dma_fill_words_sync(s32 dmaChannel, s32 dest, s32 seedValue, u32 size) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    void gfx_dma_start_fill_transfer(s32, s32, s32, s32);
    volatile u32 *reg;
    s32 cookie;

    /* Fill a block with a repeated 32-bit word on a hardware DMA channel: wait for
     * the channel to go idle, write the seed word to its fill-seed register with
     * interrupts off, arm the word-DMA fill, restore interrupts and wait for
     * completion. A zero size does nothing.
     * NOTE (same execution): gfx_dma_fill_words_async is the callback twin - same
     * fill-seed write and control word, but it registers a completion callback
     * instead of busy-waiting. */
    if (size == 0) {
        return;
    }
    reg = (volatile u32 *)(GX_DMA_BUSY_BASE + (dmaChannel * 3 + 2) * 4);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
    cookie = fs_irq_disable();
    *(volatile s32 *)(GFX_DMA_FILL_SEED_BASE + dmaChannel * 4) = seedValue;
    gfx_dma_start_fill_transfer(dmaChannel, GFX_DMA_FILL_SEED_BASE + dmaChannel * 4, dest, (size >> 2) | GFX_DMA_FILL_CTRL);
    fs_irq_restore(cookie);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
}

/* Busy-wait word-DMA copy on a hardware GX channel: validate the source range,
 * wait for the channel to go idle, submit a 32-bit copy with no completion IRQ,
 * then wait for the transfer to finish. A zero size does nothing.
 * NOTE (same execution): gfx_dma_copy_halfwords is the halfword-copy twin (same
 * wait/submit/wait sequence, different control word), and gfx_dma_copy_words_async
 * shares this range check and copy control word but installs a callback instead. */
void gfx_dma_copy_words(s32 dmaChannel, s32 src, s32 dest, u32 size) {
    void gx_dma_check_range(s32, s32, s32, s32);
    void gfx_dma_start_transfer_flushed(s32, s32, s32, s32);
    volatile u32 *reg;

    gx_dma_check_range(dmaChannel, src, size, 0);
    if (size == 0) {
        return;
    }
    reg = (volatile u32 *)(GX_DMA_BUSY_BASE + (dmaChannel * 3 + 2) * 4);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
    gfx_dma_start_transfer_flushed(dmaChannel, src, dest, (size >> 2) | GFX_DMA_COPY_CTRL);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
}

/* Busy-wait halfword-DMA copy on a hardware GX channel: validate the source
 * range, wait for the channel to go idle, submit a 16-bit copy with no completion
 * IRQ, then wait for the transfer to finish. A zero size does nothing.
 * NOTE (same execution): gfx_dma_copy_words is the word-copy twin (same
 * wait/submit/wait sequence, different control word and word count). */
void gfx_dma_copy_halfwords(s32 dmaChannel, s32 src, s32 dest, u32 size) {
    void gx_dma_check_range(s32, s32, s32, s32);
    void gfx_dma_start_transfer_flushed(s32, s32, s32, s32);
    volatile u32 *reg;

    if (size == 0) {
        return;
    }
    gx_dma_check_range(dmaChannel, src, size, 0);
    reg = (volatile u32 *)(GX_DMA_BUSY_BASE + (dmaChannel * 3 + 2) * 4);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
    gfx_dma_start_transfer_flushed(dmaChannel, src, dest, (size >> 1) | GFX_DMA_COPY_HALFWORD_CTRL);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
}

/* DMA-fill a block of GX registers: write `seedValue` into the channel's fill-seed
 * word and copy it across `dest` for `size` bytes.  A nonzero `callback` is
 * registered as the channel's completion handler and receives `callbackArg`; a
 * zero-size fill just calls it inline.
 * NOTE (same execution): gfx_dma_fill_words_sync is the busy-wait fill twin - identical seed
 * write, DMA register submit and control word, but it spins on the channel busy
 * flag instead of installing a completion callback.  gfx_dma_copy_words_async shares the
 * callback-registration path for word copies. */
void gfx_dma_fill_words_async(s32 dmaChannel, s32 dest, s32 seedValue, u32 size, void (*callback)(void *), void *callbackArg) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    void gfx_dma_register_callback(s32, void (*)(void *), void *);
    void gx_dma_channel_reset(s32);
    void gfx_dma_write_regs(s32, s32, s32, s32);
    s32 cookie;
    s32 seedOffset;
    s32 seedOffsetPlain;
    s32 cookiePlain;

    if (size == 0) {
        if (callback == NULL) {
            return;
        }
        callback(callbackArg);
        return;
    }
    gx_dma_channel_reset(dmaChannel);
    if (callback != NULL) {
        gfx_dma_register_callback(dmaChannel, callback, callbackArg);
        cookie = fs_irq_disable();
        seedOffset = dmaChannel * 4;
        M2C_FIELD((seedOffset + 67108864), s32 *, GFX_DMA_FILL_SEED_OFF) = seedValue;
        gfx_dma_write_regs(dmaChannel, seedOffset + GFX_DMA_FILL_SEED_BASE, dest, (size >> 2) | GFX_DMA_FILL_CTRL_IRQ);
        fs_irq_restore(cookie);
        return;
    }
    cookiePlain = fs_irq_disable();
    seedOffsetPlain = dmaChannel * 4;
    M2C_FIELD((seedOffsetPlain + 67108864), s32 *, GFX_DMA_FILL_SEED_OFF) = seedValue;
    gfx_dma_write_regs(dmaChannel, seedOffsetPlain + GFX_DMA_FILL_SEED_BASE, dest, (size >> 2) | GFX_DMA_FILL_CTRL);
    fs_irq_restore(cookiePlain);
}

/* Complete a hardware word-DMA copy with an optional completion callback: validate
 * the source range, reset the channel, then start the transfer with the IRQ bit set
 * only when a callback was supplied. A zero-size copy just calls the callback inline.
 * NOTE (same execution): gfx_dma_copy_words is the busy-wait twin - identical range
 * check and control words, but it spins on the channel busy flag instead of installing
 * a callback. gfx_dma_fill_words_async shares this callback-registration path for fills. */
void gfx_dma_copy_words_async(s32 dmaChannel, s32 src, s32 dest, u32 size, void (*callback)(void *), void *callbackArg) {
    void gx_dma_check_range(s32, s32, s32, s32);
    void gx_dma_channel_reset(s32);
    void gfx_dma_register_callback(s32, void (*)(void *), void *);
    void gfx_dma_start_transfer(s32, s32, s32, s32);

    gx_dma_check_range(dmaChannel, src, size, 0);
    if (size == 0) {
        if (callback != NULL) {
            callback(callbackArg);
        }
        return;
    }
    gx_dma_channel_reset(dmaChannel);
    if (callback != NULL) {
        gfx_dma_register_callback(dmaChannel, callback, callbackArg);
        gfx_dma_start_transfer(dmaChannel, src, dest, (size >> 2) | GFX_DMA_COPY_CTRL_IRQ);
    } else {
        gfx_dma_start_transfer(dmaChannel, src, dest, (size >> 2) | GFX_DMA_COPY_CTRL);
    }
}

/* Waits for a hardware GX DMA channel to go idle (its control word's enable/busy
 * bit to clear) with interrupts off, and for channel 0 resets its three DMA
 * registers to the idle pattern before restoring interrupts.
 * NOTE (same execution): gx_dma_channel_force_abort is the abort twin - it clears
 * the same channel control word but force-aborts without waiting for idle first. */
void gx_dma_channel_reset(s32 channel) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    s32 cookie;
    volatile u32 *busyWord;

    cookie = fs_irq_disable();
    busyWord = (volatile u32 *)(GX_DMA_BUSY_BASE + (channel * 3 + 2) * 4);
    while (*busyWord & DMA_CONTROL_ENABLE_FLAG) {
    }
    if (channel == 0) {
        volatile u32 *regs = (volatile u32 *)(GX_DMA_BUSY_BASE + channel * 12);
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = GX_DMA_ABORT_IDLE_CONTROL;
    }
    fs_irq_restore(cookie);
}

M2C_UNK gx_dma_channel_force_abort(s32 channel) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    s32 cookie;
    volatile u16 *controlHigh;
    /* Force-aborts a hardware DMA channel: with interrupts off, clear the GX-mode
     * and enable bits in the control word's high halfword, flush with two halfword
     * reads, and reset channel 0's three DMA registers to the idle pattern.
     * Same execution as the other DMA reset helpers: it leaves the channel
     * disabled without waiting for it to go idle first. */
    cookie = fs_irq_disable();
    controlHigh = (volatile u16 *)(GX_DMA_BUSY_BASE + ((channel * 6 + 5) << 1));
    *controlHigh &= ~GX_DMA_ABORT_MODE_MASK;
    *controlHigh &= ~GX_DMA_ABORT_ENABLE_BIT;
    (void)*controlHigh;
    (void)*controlHigh;
    if (channel == 0) {
        volatile u32 *regs = (volatile u32 *)(GX_DMA_BUSY_BASE + channel * 12);
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = GX_DMA_ABORT_IDLE_CONTROL;
    }
    fs_irq_restore(cookie);
}

/* Halts through the IRQ-disabled fatal loop when a DMA channel other than
 * `dmaChannel` is enabled with a GX mode that conflicts with `requiredMode`:
 * modes 1 and 2 tolerate each other, every other mismatch is fatal.
 * NOTE (same execution): no byte-identical twin; gx_dma_check_range is the other
 * precondition check called by the DMA upload helpers. */
void gx_dma_check_mode_conflict(s32 dmaChannel, s32 requiredMode) {
    M2C_UNK fatal_halt();
    s32 channel;
    volatile u32 *control;

    control = (volatile u32 *)GX_DMA_CONTROL_BASE;
    for (channel = 0; channel < GX_DMA_CHANNEL_COUNT; channel++, control += GX_DMA_CONTROL_STRIDE_WORDS) {
        if (channel != dmaChannel) {
            u32 controlWord = *control;
            if (controlWord & DMA_CONTROL_ENABLE_FLAG) {
                u32 mode = controlWord & GXSTAT_MODE_BITS;
                if (mode != (u32)requiredMode) {
                    if (mode == GX_DMA_MODE_1 && requiredMode == GX_DMA_MODE_2) {
                    } else if (mode == GX_DMA_MODE_2 && requiredMode == GX_DMA_MODE_1) {
                    } else if (mode == GX_DMA_MODE_3 || mode == GX_DMA_MODE_4 || mode == GX_DMA_MODE_5 || mode == GX_DMA_MODE_6 || mode == GX_DMA_MODE_7 ||
                               mode == GX_DMA_MODE_1 || mode == GX_DMA_MODE_2) {
                        fatal_halt();
                    }
                }
            }
        }
    }
}

/* Reject a channel-0 GX DMA whose source is not plain memory: both the start address
 * and the far end of the transfer must stay in a bank below GX_DMA_RANGE_BANK_LIMIT
 * and outside the GX_DMA_RANGE_IO_BANK, or the game halts.  `rangeMode` says whether
 * the far end is start + size, start - size, or just start (fixed source).
 * NOTE (same execution): no whole-function twin; this is the address-side companion
 * of gx_dma_check_mode_conflict and is called by every GX/card DMA submission. */
void gx_dma_check_range(s32 dmaChannel, s32 src, s32 size, s32 rangeMode) {
    M2C_UNK fatal_halt();
    s32 farEnd;
    u32 startBank;
    u32 endBank;

    farEnd = src;
    if (dmaChannel != 0) {
        return;
    }
    startBank = farEnd & GX_DMA_RANGE_BANK_MASK;
    switch (rangeMode) { /* irregular */
    case GX_DMA_RANGE_DECREMENT:
        farEnd -= size;
        break;
    case 0:
        farEnd += size;
        break;
    }
    endBank = farEnd & GX_DMA_RANGE_BANK_MASK;
    if ((startBank != GX_DMA_RANGE_IO_BANK) && (startBank < GX_DMA_RANGE_BANK_LIMIT) && (endBank != GX_DMA_RANGE_IO_BANK) && (endBank < GX_DMA_RANGE_BANK_LIMIT)) {
        return;
    }
    fatal_halt();
}

/* Start an asynchronous GX command-DMA upload: wait for any earlier transfer,
 * publish the source/count/callback in the shared control block, validate the
 * address range, save the GXSTAT mode and IRQ handler, install the chunk-stepping
 * IRQ handler and kick the first DMA chunk. A zero-length upload just calls the
 * callback.
 * NOTE (same execution): gx_cmd_dma_upload_once is the near-twin setup for the other GX
 * upload path; both wait on g_gx_cmd_dma_ctrl, fill the same fields and install
 * a DMA IRQ handler. */
void gx_cmd_dma_upload_start(s32 dmaChannel, s32 src, s32 size, void (*callback)(s32), s32 callbackArg) {
    extern s32 g_gx_cmd_dma_ctrl;
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    s32 get_irq_handler(s32);
    void install_irq_handlers(s32, s32);
    void acknowledge_irq_flags(s32);
    void gx_cmd_dma_upload_step(void);
    s32 irqCookie;

    if (size == 0) {
        if (callback)
            callback(callbackArg);
        return;
    }
    while (*(volatile s32 *)&g_gx_cmd_dma_ctrl) {
    }
    while (!(((*(volatile u32 *)REG_GXSTAT & GXSTAT_READY_MASK) >> 24) & GXSTAT_READY_VALUE)) {
    }
    M2C_FIELD(&g_gx_cmd_dma_ctrl, volatile s32 *, GX_DMA_CTRL_BUSY) = 1;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_CHANNEL) = dmaChannel;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_SRC) = src;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_REMAINING) = size;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, void (**)(s32), GX_DMA_CTRL_CALLBACK) = callback;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_CALLBACK_ARG) = callbackArg;
    gx_dma_check_range(dmaChannel, src, size, 0);
    gx_dma_channel_reset(dmaChannel);
    irqCookie = fs_irq_disable();
    M2C_FIELD(&g_gx_cmd_dma_ctrl, u32 *, GX_DMA_CTRL_SAVED_MODE) = (*(volatile u32 *)REG_GXSTAT & GXSTAT_MODE_MASK) >> 30;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_SAVED_HANDLER) = get_irq_handler(GX_DMA_IRQ_MASK);
    *(volatile u32 *)REG_GXSTAT = (*(volatile u32 *)REG_GXSTAT & ~GXSTAT_MODE_MASK) | GXSTAT_MODE_SET;
    install_irq_handlers(GX_DMA_IRQ_MASK, (s32)gx_cmd_dma_upload_step);
    acknowledge_irq_flags(GX_DMA_IRQ_MASK);
    gx_cmd_dma_upload_step();
    fs_irq_restore(irqCookie);
}

/* Step the chunked GX command-DMA upload: program one chunk (at most
 * GX_CMD_DMA_CHUNK_MAX bytes) from the shared control block, advancing its source
 * and remaining count. On the final chunk, register the state-restoring completion
 * handler and arm the completion IRQ; otherwise the next IRQ steps again.
 * NOTE (same execution): func_021102c4 is the twin stepper for the other control
 * block (data_021665e4), with the same chunk-advance logic. */
void gx_cmd_dma_upload_step(void) {
    void func_01ff81e4(s32, s32, s32, s32); /* programs a DMA channel's src/dest/control words */
    void gfx_dma_register_callback(s32, void (*)(void *), void *);
    void clear_irq_flags(s32);
    extern M2C_UNK g_gx_cmd_dma_ctrl;
    extern void gx_cmd_dma_upload_finalize(void);
    s32 chunkSrc;
    u32 remainingAfter;
    u32 chunkBytes;

    chunkBytes = *(volatile u32 *)((char *)&g_gx_cmd_dma_ctrl + GX_DMA_CTRL_REMAINING);
    if (chunkBytes == 0)
        return;
    if (chunkBytes >= GX_CMD_DMA_CHUNK_MAX)
        chunkBytes = GX_CMD_DMA_CHUNK_MAX;
    chunkSrc = M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_SRC);
    remainingAfter = M2C_FIELD(&g_gx_cmd_dma_ctrl, u32 *, GX_DMA_CTRL_REMAINING) - chunkBytes;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, u32 *, GX_DMA_CTRL_REMAINING) = remainingAfter;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_SRC) = chunkSrc + chunkBytes;
    if (remainingAfter == 0) {
        gfx_dma_register_callback(M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_CHANNEL), (void (*)(void *))gx_cmd_dma_upload_finalize, 0);
        func_01ff81e4(M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_CHANNEL), chunkSrc, GX_FIFO_ADDR, GX_CMD_DMA_CTRL_WITH_IRQ | (chunkBytes >> 2));
        clear_irq_flags(GX_DMA_IRQ_MASK);
        return;
    }
    func_01ff81e4(M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_CHANNEL), chunkSrc, GX_FIFO_ADDR, GX_CMD_DMA_CTRL_NO_IRQ | (chunkBytes >> 2));
    clear_irq_flags(GX_DMA_IRQ_MASK);
}

/* Finish a chunked GX command-DMA upload: mask the GX DMA IRQ line, restore the
 * GXSTAT mode saved in the control block and the previous IRQ handler, clear the
 * busy flag, then call the saved completion callback with its argument.
 * NOTE (same execution): gx_cmd_dma_upload_complete is the one-shot twin - it also
 * clears the control block and calls the callback, but restores neither the GXSTAT
 * mode nor the IRQ handler. */
void gx_cmd_dma_upload_finalize(void) {
    void irq_disable_lines(s32);
    void install_irq_handlers(s32, s32);
    extern M2C_UNK g_gx_cmd_dma_ctrl;
    void (*callback)(void *);
    void *callbackArg;

    irq_disable_lines(GX_DMA_IRQ_MASK);
    *(volatile u32 *)REG_GXSTAT = (M2C_FIELD(&g_gx_cmd_dma_ctrl, u32 *, GX_DMA_CTRL_SAVED_MODE) << 30) | (*(volatile u32 *)REG_GXSTAT & GXSTAT_MODE_KEEP);
    install_irq_handlers(GX_DMA_IRQ_MASK, M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_SAVED_HANDLER));
    *(u32 *)&g_gx_cmd_dma_ctrl = 0;
    callback = M2C_FIELD(&g_gx_cmd_dma_ctrl, void (**)(void *), GX_DMA_CTRL_CALLBACK);
    callbackArg = M2C_FIELD(&g_gx_cmd_dma_ctrl, void **, GX_DMA_CTRL_CALLBACK_ARG);
    if (callback != NULL)
        callback(callbackArg);
}

/* Starts a one-shot GX command-DMA upload (the gGxCmdQueue.dmaMode path): a zero-size
 * request just calls `callback` inline; otherwise wait for the shared control block,
 * publish the channel/callback, check GXSTAT modes, reset the channel and kick a single
 * DMA to the geometry FIFO with gx_cmd_dma_upload_complete as the completion handler.
 * NOTE (same execution): gx_cmd_dma_upload_start is the near-twin for the chunked upload
 * path - both wait on g_gx_cmd_dma_ctrl, fill its fields and install a DMA IRQ handler;
 * only chunk-stepping vs. one-shot completion differs. */
void gx_cmd_dma_upload_once(s32 dmaChannel, s32 src, u32 size, void (*callback)(void *), void *callbackArg) {
    void gx_dma_check_range(s32, s32, s32, s32);
    void gx_dma_check_mode_conflict(s32, s32);
    void gx_dma_channel_reset(s32);
    void gfx_dma_register_callback(s32, void (*)(void *), void *);
    void gfx_dma_start_transfer(s32, s32, s32, s32);
    extern M2C_UNK g_gx_cmd_dma_ctrl;
    extern void gx_cmd_dma_upload_complete(void);
    if (!size) {
        if (callback)
            callback(callbackArg);
        return;
    }
    while (*(volatile s32 *)&g_gx_cmd_dma_ctrl != 0) {
    }
    *(volatile u32 *)&g_gx_cmd_dma_ctrl = 1;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, s32 *, GX_DMA_CTRL_CHANNEL) = dmaChannel;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, void (**)(void *), GX_DMA_CTRL_CALLBACK) = callback;
    M2C_FIELD(&g_gx_cmd_dma_ctrl, void **, GX_DMA_CTRL_CALLBACK_ARG) = callbackArg;
    gx_dma_check_mode_conflict(dmaChannel, GXSTAT_MODE_BITS);
    gx_dma_check_range(dmaChannel, src, size, 0);
    gx_dma_channel_reset(dmaChannel);
    gfx_dma_register_callback(dmaChannel, (void (*)(void *))gx_cmd_dma_upload_complete, NULL);
    gfx_dma_start_transfer(dmaChannel, src, GX_FIFO_ADDR, -62914560 | (size >> 2));
}

/* Complete a one-shot GX command-DMA upload: clear the shared control block's
 * busy flag, then call the saved completion callback with its argument if any.
 * NOTE (same execution): gx_cmd_dma_upload_finalize is the chunked-upload twin -
 * it clears the same control block and calls the callback too, but also restores
 * the saved GXSTAT mode and IRQ handler first. */
void gx_cmd_dma_upload_complete(void) {
    extern M2C_UNK g_gx_cmd_dma_ctrl;
    void (*callback)(void *);
    void *callbackArg;

    *(u32 *)&g_gx_cmd_dma_ctrl = 0;
    callback = *(void (**)(void *))((u8 *)&g_gx_cmd_dma_ctrl + GX_DMA_CTRL_CALLBACK);
    callbackArg = *(void **)((u8 *)&g_gx_cmd_dma_ctrl + GX_DMA_CTRL_CALLBACK_ARG);
    if (callback != NULL) {
        callback(callbackArg);
    }
}

#pragma opt_strength_reduction off
void u16_array_fill(u16 arg0, u16 *arg1, s32 arg2) {
    s32 i = 0;
    while (1) {
        if (i < arg2)
            goto body;
        break;
    body:
        *(u16 *)((u8 *)arg1 + i) = arg0;
        i += 2;
    }
}

#pragma scheduling off
void mi_cpu_copy16(u16 *arg0, u16 *arg1, s32 arg2) {
    s32 i = 0;
loop:
    if (i >= arg2)
        return;
    {
        u16 x = *(u16 *)((u8 *)arg0 + i);
        if (i < arg2) {
            *(u16 *)((u8 *)arg1 + i) = x;
        }
    }
    if (i < arg2) {
        i += 2;
        goto loop;
    }
    return;
}
void mem_fill_words(s32 arg0, s32 *arg1, s32 arg2) {
    s32 end;
    end = (s32)arg1 + arg2;
    while ((s32)arg1 < end) {
        *arg1++ = arg0;
    }
}

void CopyWords(const void *src, void *dst, u32 size) {
    s32 end = (s32)dst + size;
    while ((s32)dst < end) {
        *(u32 *)dst = *(const u32 *)src;
        src = (const u8 *)src + 4;
        dst = (u8 *)dst + 4;
    }
}

void mi_cpu_send32(const u32 *src, volatile u32 *dst, u32 size) {
    const u32 *end = (const u32 *)((const u8 *)src + size);
    while (src < end) {
        *dst = *src++;
    }
}

void func_0211057c(unsigned int value, unsigned int *dst, unsigned int size) {
}

void MI_CpuCopyFast(void *dst, const void *src, unsigned int size) {
    volatile int new_var;
    unsigned int *d = (unsigned int *)dst;
    const unsigned int *s = (const unsigned int *)src;
    unsigned int n = (size >> 2) & 255u;
    new_var = n--;
    while (new_var) {
        n = (*(d++) = *(s++));
    }
}

void gx_fifo_send_36b(Copy12 *arg0, Copy12 *arg1) {
    u32 *src;
    u32 *dst;
    s32 i;

    src = (u32 *)arg0;
    dst = (u32 *)arg1;
    for (i = 0; i < 9; i++) {
        *dst++ = *src++;
    }
}

void mtx_copy(Copy12 *src, Copy12 *dst) {
    *dst = *src;
}

void mi_cpu_copy64(u32 *src, u32 *dst) {
    u32 i;
    for (i = 0; i < 13; i++) {
        dst[i & 65535] = src[i];
    }
}

#pragma peephole off
#pragma scheduling off
void mem_fill_bytes(u8 *dst, u32 value, u32 size) {
    u32 count;
    u32 end;
    if (!size)
        return;
    if ((u32)dst & 1) {
        *(u16 *)(dst - 1) = (*(u16 *)(dst - 1) & 255) | (value << 8);
        dst++;
        if (!--size)
            return;
    }
    if (size >= 2) {
        value |= value << 8;
        if ((u32)dst & 2) {
            *(u16 *)dst = value;
            dst += 2;
            size -= 2;
            if (!size)
                return;
        }
        value |= value << 16;
        count = size & ~3;
        if (count) {
            size -= count;
            end = count + (u32)dst;
            do {
                *(u32 *)dst = value;
                dst += 4;
            } while ((u32)dst < end);
        }
        if (size & 2) {
            *(u16 *)dst = value;
            dst += 2;
        }
    }
    if (size & 1)
        *(u16 *)dst = (*(u16 *)dst & 65280) | (value & 255);
}
#pragma peephole off
#pragma scheduling off
void msl_memcpy(u8 *src, u8 *dst, u32 size) {
    register u32 temp;
    int new_var;
    register u32 value;
    register u32 diff;
    register u8 *end;
    u32 new_var2;
    if (size == 0) {
        return;
    }
    if (((u32)dst) & 1) {
        temp = (*((volatile u16 *)(dst - 1))) & 255;
        new_var2 = ((u32)(*((volatile u16 *)(src - 1)))) >> 8;
        if (((u32)src) & 1) {
            value = new_var2;
        } else {
            value = *((volatile u16 *)src);
        }
        *((volatile u16 *)(dst - 1)) = temp | (value << 8);
        src++;
        dst++;
        if ((--size) == 0) {
            return;
        }
    }
    diff = ((u32)dst) ^ ((u32)src);
    if (diff & 1) {
        src = (u8 *)(((u32)src) & (~1));
        temp = *((volatile u16 *)src);
        src += 2;
        value = temp >> 8;
        do {
            temp = *((volatile u16 *)src);
            new_var = 8;
            src += 2;
            temp = value | (temp << new_var);
            *((volatile u16 *)dst) = temp;
            dst += 2;
            value = temp >> 16;
        } while (((s32)(size -= 2)) >= 0);
        if (size & 1) {
            *((volatile u16 *)dst) = ((*((volatile u16 *)dst)) & 65280) | value;
        }
        return;
    }
    if (diff & 2) {
        value = size & (~1);
        if (value) {
            size -= value;
            end = dst + value;
            do {
                value = *((volatile u16 *)src);
                src += 2;
                *((volatile u16 *)dst) = value;
                dst += 2;
            } while (dst < end);
        }
    } else if (size >= 2) {
        if (((u32)dst) & 2) {
            value = *((volatile u16 *)src);
            src += 2;
            *((volatile u16 *)dst) = value;
            dst += 2;
            if ((size -= 2) == 0) {
                return;
            }
        }
        value = size & (~3);
        if (value) {
            size -= value;
            end = dst + value;
            do {
                value = *((u32 *)src);
                src += 4;
                *((u32 *)dst) = value;
                dst += 4;
            } while (dst < end);
        }
        if (size & 2) {
            value = *((volatile u16 *)src);
            src += 2;
            *((volatile u16 *)dst) = value;
            dst += 2;
        }
    }
    if (!(size & 1)) {
        return;
    }
    *((volatile u16 *)dst) = ((*((volatile u16 *)dst)) & 65280) | ((*((volatile u16 *)src)) & 255);
}
#pragma peephole reset
#pragma scheduling reset
void func_021108d8(void *arg0) {
    struct {
        u32 a, b, c;
    } *dst = arg0;
    typeof(*dst) zero = {0, 0, 0};
    *dst++ = zero;
    *dst++ = zero;
    *dst = zero;
}

#pragma thumb off
/* Hand-written ARM SWP: target is `swp r0, r0, [r1]; bx lr` (value in r0,
 * volatile pointer in r1). No C form makes MWCC emit SWP (it always lowers a
 * read/write pair to ldr/str/mov), and __swp stays an external call.
 * SAME EXECUTION as a C word swap `old = *ptr; *ptr = value; return old;`
 * (its only caller is fs_irq_lock_acquire) -- but this is atomic and byte-exact,
 * which the C form is not. */
s32 fs_irq_lock_swap(void) {

}

#pragma asm_intrinsic(__swpb)
void lz_decompress(u8 *src, u8 *dst) {
    u32 header = *(u32 *)src;
    s32 remaining = header >> 8;
    s32 extended = 0;
    s32 bits, flags, len, base, byte, offset;
    u8 *copy;
    src += 4;
    if (header & 15)
        extended = 1;
    while (remaining > 0) {
        flags = *src++;
        bits = 8;
        do {
            if (!(flags & 128)) {
                byte = *src++;
                *dst++ = byte;
                remaining--;
            } else {
                byte = *src;
                base = 3;
                if (extended) {
                    base = 1;
                    if (!(byte & 224)) {
                        src++;
                        base = (byte & 15) << 4;
                        if (byte & 16) {
                            base <<= 8;
                            byte = *src++;
                            base += (byte << 4) + 256;
                        }
                        base += 17;
                        byte = *src;
                    }
                }
                len = base + (byte >> 4);
                src++;
                offset = (byte & 15) << 8;
                byte = *src++;
                offset = (offset | byte) + 1;
                remaining -= len;
                copy = dst - offset;
                do {
                    *dst++ = *copy++;
                } while (--len > 0);
            }
            if (remaining <= 0)
                break;
            flags <<= 1;
        } while (--bits > 0);
    }
}

void card_start_dma_read(s32 dmaChannel, s32 src, s32 dest, u32 size) {
    void gx_dma_check_mode_conflict(s32, s32);
    void gx_dma_check_range(s32, s32, s32, s32);
    void gfx_dma_start_transfer(s32, s32, s32, s32);
    volatile u32 *reg;

    /* Starts a card-sector DMA read: reject channels already running an
     * incompatible GX mode, validate the address window, wait for the channel
     * to go idle, then transfer `size` bytes from the card data port to `dest`.
     * A zero-size transfer does nothing.
     * NOTE (same execution): no byte-identical twin; the wait-for-idle-then-start
     * sequence is shared with gfx_dma_copy_words and gfx_dma_copy_halfwords, which use a
     * plain memory source and wait for completion again afterwards. */
    gx_dma_check_mode_conflict(dmaChannel, -1);
    gx_dma_check_range(dmaChannel, src, size, GX_DMA_RANGE_FIXED_SOURCE);
    if (size == 0) {
        return;
    }
    reg = (volatile u32 *)(GX_DMA_BUSY_BASE + (dmaChannel * 3 + 2) * 4);
    while (*reg & DMA_CONTROL_ENABLE_FLAG) {
    }
    gfx_dma_start_transfer(dmaChannel, src, dest, GFX_DMA_CARD_READ_CTRL);
}

#pragma thumb reset
/* Reset GX DMA state at startup: write mode 3 to the halt-control byte, then
 * force-abort channel 0 to leave its registers idle.
 * NOTE (same execution): no byte-identical twin; the channel-0 abort is also
 * reached from the file-I/O reset paths, but without the halt-control strobe. */
void gx_dma_reset_all(void) {
    M2C_UNK gx_dma_channel_force_abort(M2C_UNK);
    haltcnt_write(3);
    gx_dma_channel_force_abort(0);
}

void sound_cmd_stop_channel(M2C_UNK channel) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Enqueue sound command 1 to stop playback on the named voice channel; the
     * other three command words are zero. NOTE (same execution): this is the
     * one-line sound_cmd_enqueue wrapper shared with sound_cmd_start_voice,
     * sound_cmd_send_voice_param and snd_cancel_voices; only the id differs. */
    sound_cmd_enqueue(SOUND_CMD_STOP_CHANNEL_ID, channel, 0, 0, 0);
}

/* Enqueue sound command 2 (start voice): `channel` selects the voice's hardware
 * channel and the other words are command parameters passed through unchanged.
 * NOTE (same execution): sound_cmd_send_voice_param and the other one-line
 * sound_cmd_enqueue wrappers share this enqueue tail; only the command id differs. */
void sound_cmd_start_voice(M2C_UNK channel, M2C_UNK param1, M2C_UNK param2, s32 param3) {
    sound_cmd_enqueue(SOUND_CMD_START_VOICE, channel, param1, param2, param3);
}

void sound_cmd_clear_channel(M2C_UNK channel) {
    /* Enqueue sound command 3 to clear the voice on one hardware channel: the
     * mixer's sound_voices_update pass sends it when a voice's stop-pending flag
     * is set.  NOTE (same execution): this is the one-line sound_cmd_enqueue
     * wrapper shared with sound_cmd_stop_channel, sound_cmd_start_voice and the
     * other command wrappers here; only the command id differs. */
    sound_cmd_enqueue(SOUND_CMD_CLEAR_CHANNEL, channel, 0, 0, 0);
}

/* Push a channel's summed volume to the mixer: forward the channel index and volume
 * value with sub-mode SOUND_CMD_MIXER_SUBMODE_VOLUME and a two-word payload to
 * sound_cmd_mixer_channel_write (sound command 6).
 * NOTE (same execution): sound_cmd_set_channel_notify runs the identical forwarding
 * body with sub-mode 4 and a one-word payload; both share the one-line enqueue tail
 * used by every other sound_cmd_enqueue wrapper. */
void sound_cmd_push_channel_volume(M2C_UNK channel, M2C_UNK volume) {
    M2C_UNK sound_cmd_mixer_channel_write(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    sound_cmd_mixer_channel_write(channel, SOUND_CMD_MIXER_SUBMODE_VOLUME, volume, SOUND_CMD_MIXER_VOLUME_WORDS);
}

void sound_cmd_set_channel_notify(M2C_UNK channel, M2C_UNK notifyValue) {
    /* Write a voice channel's notify byte to the mixer: enqueue a one-word,
     * mode-4 mixer-channel command carrying the channel index and notify value.
     * NOTE (same execution): sound_cmd_push_channel_volume is the volume twin -
     * the same wrapper around sound_cmd_mixer_channel_write, but with sub-mode 6
     * and two words instead of mode 4 and one. */
    sound_cmd_mixer_channel_write(channel, SOUND_CMD_MIXER_SUBMODE_NOTIFY, notifyValue, SOUND_CMD_MIXER_NOTIFY_WORDS);
}

void sound_cmd_send_voice_param(M2C_UNK channel, M2C_UNK channelSelector, M2C_UNK paramValue) {
    /* Enqueue sound command 9 to send one HUD voice parameter: the voice's channel,
     * a channel selector (SOUND_CMD_ALL_CHANNELS = all channels) and the parameter
     * value read from the owning HUD slot.
     * NOTE (same execution): this is the one-line sound_cmd_enqueue wrapper shared
     * with sound_cmd_start_voice, snd_cancel_voices and sound_cmd_set_channel_volume;
     * only the command id and forwarded arguments differ. */
    sound_cmd_enqueue(SOUND_CMD_SEND_VOICE_PARAM, channel, channelSelector, paramValue, 0);
}

void sound_cmd_stream_start(M2C_UNK channelMask, M2C_UNK unused, M2C_UNK channelBit, s32 reserved) {
    /* Enqueue sound command 12 to (re)arm streamed playback: the stream's channel
     * mask and the bit of the channel to start/flush are forwarded; the other two
     * words are zero.  NOTE (same execution): the enqueue tail is the one-line
     * sound_cmd_enqueue skeleton shared with sound_cmd_start_voice,
     * sound_cmd_send_voice_param, snd_cancel_voices and the other wrappers here;
     * only the command id differs. */
    sound_cmd_enqueue(SOUND_CMD_STREAM_START, channelMask, unused, channelBit, reserved);
}

void snd_cancel_voices(u32 cancelVoiceB, u32 cancelVoiceA, u32 channelMask, s32 extraArg) {
    void sound_voice_callback_invalidate(s32);
    s32 channel;
    u32 pendingChannels;

    /* Cancel the named voices: invalidate the deferred-callback slot of every
     * channel set in channelMask, then enqueue the command-13 cancel node.
     * NOTE (same execution): the enqueue tail is shared with the other one-line
     * sound_cmd_enqueue wrappers (sound_cmd_start_voice, sound_cmd_stream_start, sound_cmd_env_stop),
     * which differ only in the command id; the generation-bump loop is unique. */
    pendingChannels = channelMask;
    for (channel = 0; channel < SOUND_VOICE_CALLBACK_SLOT_COUNT && pendingChannels != 0; channel++, pendingChannels >>= 1) {
        if (pendingChannels & 1) {
            sound_voice_callback_invalidate(channel);
        }
    }
    sound_cmd_enqueue(SOUND_CMD_CANCEL_VOICES, cancelVoiceB, cancelVoiceA, channelMask, extraArg);
}

void snd_set_voice_callback(M2C_UNK voiceSlot, M2C_UNK bufferSize, M2C_UNK callbackSize, M2C_UNK callback, s32 callbackArg) {
    /* Store the callback in its voice slot and arm sound command 18 with the slot's
     * new generation, so dispatch can verify it before running the callback.
     * NOTE (same execution): the enqueue tail is the one-line sound_cmd_enqueue
     * wrapper shared with snd_cancel_voices, sound_cmd_set_channel_volume and the
     * other command wrappers here; only the command id and generation differ. */
    s32 sound_voice_callback_register(M2C_UNK, M2C_UNK, s32);
    sound_cmd_enqueue(SOUND_CMD_SET_VOICE_CALLBACK, voiceSlot, bufferSize, callbackSize,
                      sound_voice_callback_register(voiceSlot, callback, callbackArg));
}

void sound_cmd_reserve_channels(s32 channelMask, s32 unused) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Enqueue sound command 26 to reserve the playback channels named by
     * channelMask; the second word is unused and forwarded as passed by the caller.
     * NOTE (same execution): sound_cmd_release_channels is the release twin,
     * identical apart from using SOUND_CMD_RELEASE_CHANNELS as the command id. */
    sound_cmd_enqueue(SOUND_CMD_RESERVE_CHANNELS, channelMask, unused, 0, 0);
}

void func_02110c28(s32 channelMask, s32 unused) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Enqueue sound command 27 (sound_cmd_release_channels) to release the
     * playback channels named by channelMask; the second word is unused and
     * forwarded as passed by the caller.
     * NOTE (same execution): sound_cmd_reserve_channels is the reserve twin,
     * identical apart from using SOUND_CMD_RESERVE_CHANNELS as the command id. */
    sound_cmd_enqueue(SOUND_CMD_RELEASE_CHANNELS, channelMask, unused, 0, 0);
}

void sound_cmd_set_channel_volume(s32 channelMask, s32 volumeLow, s32 volumeHigh) {
    /* Enqueue command 20 to set the hardware volume of every channel selected by
     * channelMask; the caller splits the packed 16-bit hardware volume into its low
     * and high bytes. NOTE (same execution): this is the same one-line
     * sound_cmd_enqueue wrapper as sound_cmd_set_channel_level and the other
     * sound commands in this file; only the command id differs. */
    sound_cmd_enqueue(SOUND_CMD_SET_CHANNEL_VOLUME, channelMask, volumeLow, volumeHigh, 0);
}

void sound_cmd_set_channel_level(M2C_UNK channelMask, M2C_UNK level) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Enqueue sound command 21 to set the level (0..127) of every channel named by
     * channelMask; the two trailing command words are zero.
     * NOTE (same execution): this is the one-line sound_cmd_enqueue wrapper shared
     * with sound_cmd_set_channel_volume and the other sound commands here; only the
     * command id and forwarded arguments differ. */
    sound_cmd_enqueue(SOUND_CMD_SET_CHANNEL_LEVEL, channelMask, level, 0, 0);
}

void snd_set_voice_params(s32 voiceIndex, s32 mode, M2C_UNK sampleAddress, s32 format,
                          s32 extraFlags, s32 sampleCount, s32 volume, s32 auxFlag,
                          s32 voiceTimer, s32 pan) {
    /* Configure one hardware voice for streamed PCM with sound command 14: pack the
     * voice index/timer, sample address, sample count and volume, and the mode/pan
     * flags into the four command words. NOTE (same execution): this is the same
     * one-line sound_cmd_enqueue wrapper as snd_cancel_voices, snd_set_voice_callback
     * and sound_cmd_set_channel_volume, differing only in the command id. */
    sound_cmd_enqueue(SOUND_CMD_SET_VOICE_PARAMS, voiceIndex | (voiceTimer << 16), sampleAddress,
                      ((volume << 24) | (auxFlag << 22)) | sampleCount,
                      ((format << 26) | (mode << 24) | (pan << 16)) | extraFlags);
}

void func_02110cdc(M2C_UNK objectHandle, M2C_UNK endAddress) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Enqueue sound command 30 to free a HUD icon's managed-object byte range
     * [objectHandle, endAddress): the two words are the object handle and its
     * one-past-the-end address (handle + allocated size).
     * NOTE (same execution): sound_cmd_free_item_object (31) and sound_cmd_free_object
     * (32) are identical one-line sound_cmd_enqueue wrappers, differing only in the
     * command id. */
    sound_cmd_enqueue(SOUND_CMD_FREE_ICON_OBJECT, objectHandle, endAddress, 0, 0);
}

void func_02110cfc(M2C_UNK objectHandle, M2C_UNK rangeEnd) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Defer freeing an item object's managed-object byte range [objectHandle, rangeEnd):
     * enqueue sound command 31 with the handle and the one-past-the-end address.
     * NOTE (same execution): sound_cmd_free_icon_object (id 30) and
     * sound_cmd_free_object (id 32) are identical one-line sound_cmd_enqueue wrappers
     * that differ only in the command id, and this is the same enqueue skeleton shared
     * by every sound command wrapper in this file. */
    sound_cmd_enqueue(SOUND_CMD_FREE_ITEM_OBJECT, objectHandle, rangeEnd, 0, 0);
}

void func_02110d1c(s32 objectHandle, s32 endAddress) {
    M2C_UNK sound_cmd_enqueue(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    /* Enqueue sound command 32 to free the managed-object byte range [objectHandle,
     * endAddress): the two words are the object's handle and its one-past-the-end
     * address (handle + allocated size). NOTE (same execution):
     * sound_cmd_free_item_object (command 31) and sound_cmd_free_icon_object
     * (command 30) are the same one-line sound_cmd_enqueue wrappers, differing
     * only in the command id. */
    sound_cmd_enqueue(SOUND_CMD_FREE_OBJECT, objectHandle, endAddress, 0, 0);
}
