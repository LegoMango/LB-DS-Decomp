/* 29 functions from 0x021169F4 to 0x021179EC (main), found by ds-decomp. */
#include "common.h"

struct Data02168a20 {
    u32 pad;
    u32 field;
};

/* Sets the file-I/O boot flag read by fs_is_initialized and checked by
 * fs_require_initialized. NOTE (same execution): vblank_callback_set,
 * date_time_input_result_set and gx_emit_flags_set are this same single-store
 * ldr/str/bx body, differing only in the global they write. */
void fs_set_initialized(s32 arg0) {
    extern s32 g_file_io_initialized;
    g_file_io_initialized = arg0;
}

/* With IRQs disabled, block while the current FS transfer is flagged busy
 * (FS_FLAG_BUSY on g_file_io_state), then restore IRQs and report whether the
 * status buffer's result word is FS_XFER_RESULT_OK.
 * NOTE (same execution): the IRQ-off flag-wait loop shares its pattern with
 * fs_file_io_worker and archive_request, but no function has byte-identical
 * execution to this one. */
s32 fs_wait_transfer_idle(void) {
    s32 fs_irq_disable(void);
    void fs_thread_wait(void *);
    void fs_irq_restore(s32);
    extern void *g_file_io_state;
    u8 *state = (u8 *)&g_file_io_state;
    s32 irq = fs_irq_disable();

    goto check;
loop:
    fs_thread_wait(state + FS_STATE_SUBLIST_OFF);
check:
    if (*(s32 *)(state + FS_STATE_FLAGS_OFF) & FS_FLAG_BUSY) {
        goto loop;
    }
    fs_irq_restore(irq);
    return **(s32 **)state == FS_XFER_RESULT_OK;
}

s32 fs_transfer_is_idle(void) {
    /* Reports whether no file/card transfer is being serviced: tests FS_FLAG_BUSY
     * in the file-I/O state's flags word, returning 1 while no request is in
     * flight and 0 while one is active.  file_io_transfer_is_idle tail-calls it
     * so file_io_lock_release can wait before releasing the lock.
     * NOTE (same execution): no byte-identical twin was found (find_similar);
     * camera_mode_is_settled, func_02115d50 and entity_info_has_no_target share
     * the same test-and-normalise shape but read different flags. */
    extern void *g_file_io_state;
    if (!(M2C_FIELD(&g_file_io_state, s32 *, FS_STATE_FLAGS_OFF) & FS_FLAG_BUSY)) {
        return 1;
    }
    return 0;
}

/* Take the two locks needed for an overlay file load: acquire the FS_MUTEX_TYPE_OVERLAY
 * file-I/O mutex for lockId, then the auxiliary FS lock with the same lock id.
 * NOTE (same execution): no byte-identical twin; overlay_file_io_unlock releases these
 * same two locks in reverse order, while file_io_lock_acquire takes the other mutex
 * type (FS_MUTEX_TYPE_FILE_IO) without the auxiliary lock. */
void overlay_file_io_lock(M2C_UNK lockId) {
    M2C_UNK aux_lock_acquire_wait(M2C_UNK);
    file_io_mutex_acquire(lockId, FS_MUTEX_TYPE_OVERLAY);
    aux_lock_acquire_wait(lockId);
}

/* Release the overlay file-I/O lock held by lockId: give up the auxiliary
 * (EXMEM) IRQ lock first, then release the overlay mutex class (type 1).  This is
 * the mirror of overlay_file_io_lock, which acquires in the opposite order.
 * NOTE (same execution): no byte-identical twin — the paired BEGIN/END archive
 * events call overlay_file_io_lock / overlay_file_io_unlock with the same
 * truncated lock id; wait_for_vblank shares the two-call shape only. */
void overlay_file_io_unlock(M2C_UNK lockId) {
    M2C_UNK aux_lock_release_attempt();
    M2C_UNK file_io_mutex_release(M2C_UNK, M2C_UNK);
    aux_lock_release_attempt();
    file_io_mutex_release(lockId, FS_MUTEX_TYPE_OVERLAY);
}

/* Take the file-I/O lock for lockId by acquiring the file-I/O class mutex.
 * NOTE (same execution): overlay_file_io_lock is the sibling that takes the
 * FS_MUTEX_TYPE_OVERLAY mutex plus the auxiliary lock; file_io_lock_release is
 * the release-side mirror (idle-wait then release the same mutex type). */
void file_io_lock_acquire(M2C_UNK lockId) {
    M2C_UNK file_io_mutex_acquire(M2C_UNK, M2C_UNK);
    file_io_mutex_acquire(lockId, FS_MUTEX_TYPE_FILE_IO);
}

/* Releases the file-I/O lock held by lockId: if a card transfer is still busy,
 * waits for it to go idle first, then releases mutex slot 2.
 * NOTE (same execution): no byte-identical twin — other file-I/O wrappers share
 * the wait idiom, but this idle-wait-then-release body is unique here. */
void file_io_lock_release(M2C_UNK lockId) {
    M2C_UNK file_io_mutex_release(M2C_UNK, M2C_UNK);
    s32 file_io_transfer_is_idle(void);
    void file_io_wait_transfer_idle(void);

    if (file_io_transfer_is_idle() == 0) {
        file_io_wait_transfer_idle();
    }
    file_io_mutex_release(lockId, 2);
}

#pragma optimization_level 3
void func_02116adc(s32 arg0) {
    void mem_fill_bytes(void *, s32, s32);
    extern void *g_file_io_state;
    u32 *ctx = g_file_io_state;
    u32 mask, type, mode;
    mem_fill_bytes(ctx + 6, 0, 72);
    ctx[1] = arg0;
    ctx[22] = 8255;
    if (arg0 == 0)
        return;
    mask = 1 << ((arg0 >> 8) & 255);
    type = arg0 & 255;
    mode = (arg0 >> 16) & 255;
    ctx[6] = mask;
    ((u8 *)ctx)[84] = 255;
    if (type == 1) {
        switch (mask) {
        case 512:
            ctx[9] = 16;
            ctx[10] = 1;
            ctx[11] = 5;
            ((u8 *)ctx)[84] = 240;
            break;
        case 8192:
            ctx[9] = 32;
            ctx[10] = 2;
            ctx[11] = 5;
            ((u8 *)ctx)[84] = 0;
            break;
        case 65536:
            ctx[9] = 128;
            ctx[10] = 2;
            ctx[11] = 10;
            ((u8 *)ctx)[84] = 0;
            break;
        default:
            goto invalid;
        }
        ctx[7] = ctx[9];
        ctx[22] |= 64;
        ctx[22] |= 17152;
        return;
    }
    if (type == 2) {
        switch (mask) {
        case 262144:
        case 524288:
        case 1048576:
            ctx[12] = 25;
            ctx[13] = 300;
            ctx[20] = 300;
            ctx[16] = 5000;
            ctx[22] |= 1152;
            break;
        case 2097152:
            ctx[12] = 23;
            ctx[13] = 300;
            ctx[16] = 500;
            ctx[17] = 5000;
            ctx[14] = 10000;
            ctx[15] = 60000;
            ((u8 *)ctx)[84] = 0;
            ctx[22] |= 128;
            ctx[22] |= 21504;
            break;
        case 4194304:
            ctx[16] = 600;
            ctx[17] = 3000;
            ctx[18] = 70;
            ctx[19] = 150;
            ctx[14] = 23000;
            ctx[15] = 800000;
            ((u8 *)ctx)[84] = 0;
            ctx[8] = 4096;
            ctx[22] |= 53248;
            break;
        case 8388608:
            if (mode == 0) {
                ctx[16] = 1000;
                ctx[17] = 3000;
                ctx[14] = 68000;
                ctx[15] = 160000;
                ((u8 *)ctx)[84] = 0;
                ctx[22] |= 20480;
            } else if (mode == 1) {
                ctx[16] = 1000;
                ctx[17] = 3000;
                ctx[14] = 68000;
                ctx[15] = 160000;
                ((u8 *)ctx)[84] = 132;
                ctx[22] |= 20480;
            }
            break;
        default:
            goto invalid;
        }
        ctx[7] = 65536;
        ctx[9] = 256;
        ctx[10] = 3;
        ctx[11] = 5;
        ctx[22] |= 2880;
        return;
    }
    if (type == 3 && (mask == 8192 || mask == 32768)) {
        ctx[9] = mask;
        ctx[7] = mask;
        ctx[10] = 2;
        ((u8 *)ctx)[84] = 0;
        ctx[22] |= 64;
        ctx[22] |= 17152;
        return;
    }
invalid:
    ctx[1] = 0;
    ctx[6] = 0;
    *(u32 *)g_file_io_state = 3;
}
#pragma optimization_level 4
/* Runs one queued file-read request in bounded chunks: prepare the staging
 * window, issue the card transfer, advance the source/destination cursors and
 * finally clear the control flags and invoke the completion callback.
 * NOTE (same execution): the flag-clear/callback tail is shared with
 * func_02117124 and fs_card_transfer_finish. */
void fs_read_request_worker(void *arg0) {
    M2C_UNK assert_site_hook(s32);
    void invalidate_dcache_range(void *, s32);         /* invalidate DCache lines */
    void msl_memcpy(void *, void *, u32); /* memcpy */
    void clean_invalidate_dcache_range(void *, s32);         /* clean + invalidate DCache lines */
    void drain_write_buffer(void);                /* drain write buffer */
    s32 fs_issue_transfer(void *, s32, s32);
    s32 fs_irq_disable(void);
    void fs_wait_queue_wake_all(void *);
    void wake_file_sublist(void *);
    void fs_irq_restore(s32);
    extern void *g_file_io_state;
    u8 *state;
    s32 copy_kind;
    u32 chunk_limit;
    u8 *scratch;
    s32 mode;
    u32 chunk_size;
    s32 retry_param;
    s32 retry_mode;
    s32 irq_cookie;
    s32 callback_arg;
    void (*callback)(s32);
    state = (u8 *)arg0;
    mode = *(s32 *)(state + FS_STATE_MODE_OFF);
    copy_kind = *(s32 *)(state + FS_STATE_KIND_OFF);
    retry_param = *(s32 *)(state + FS_STATE_RETRY_OFF);
    chunk_limit = FS_DEFAULT_CHUNK_LIMIT;
    assert_site_hook(FS_ASSERT_SITE);
    if (mode == FS_TRANSFER_MODE_CARD)
        chunk_limit = (u32)fs_card_chunk_limit();
    else if (mode == FS_TRANSFER_MODE_ALT)
        chunk_limit = *(u32 *)((u8 *)g_file_io_state + FS_STATUS_LIMIT_OFF);
    scratch = state + FS_STATE_SCRATCH_OFF;
    retry_mode = FS_RETRY_MODE;
    for (;;) {
        chunk_size = *(u32 *)(state + FS_STATE_REMAINING_OFF);
        if (chunk_limit < chunk_size)
            chunk_size = chunk_limit;
        *(u32 *)(*(u32 *)state + FS_STATUS_SIZE_OFF) = chunk_size;
        if (*(volatile s32 *)(state + FS_STATE_FLAGS_OFF) & FS_FLAG_CANCEL) {
            *(volatile s32 *)(state + FS_STATE_FLAGS_OFF) &= ~FS_FLAG_CANCEL;
            *(s32 *)*(void **)state = FS_CANCEL_RESULT;
            break;
        }
        switch (copy_kind) {
        case FS_COPY_DIRECT:
            invalidate_dcache_range(scratch, chunk_size);
            *(s32 *)(*(u32 *)state + FS_STATUS_SRC_OFF) = *(s32 *)(state + FS_STATE_SOURCE_OFF);
            *(void **)(*(u32 *)state + FS_STATUS_DATA_OFF) = scratch;
            break;
        case FS_COPY_BUFFERED:
        case FS_COPY_BUFFERED_TWICE:
            msl_memcpy(*(void **)(state + FS_STATE_SOURCE_OFF), scratch, chunk_size);
            clean_invalidate_dcache_range(scratch, chunk_size);
            drain_write_buffer();
            *(void **)(*(u32 *)state + FS_STATUS_SRC_OFF) = scratch;
            *(s32 *)(*(u32 *)state + FS_STATUS_DATA_OFF) = *(s32 *)(state + FS_STATE_DEST_OFF);
            break;
        case FS_COPY_SETUP_ONLY:
            *(s32 *)(*(u32 *)state + FS_STATUS_SRC_OFF) = *(s32 *)(state + FS_STATE_SOURCE_OFF);
            *(s32 *)(*(u32 *)state + FS_STATUS_DATA_OFF) = *(s32 *)(state + FS_STATE_DEST_OFF);
            break;
        }
        if (fs_issue_transfer(state, mode, retry_param) != 0) {
            if (copy_kind == FS_COPY_BUFFERED_TWICE) {
                if (fs_issue_transfer(state, retry_mode, 1) != 0)
                    goto advance;
            } else if (copy_kind == FS_COPY_DIRECT) {
                msl_memcpy(scratch, *(void **)(state + FS_STATE_DEST_OFF), chunk_size);
                goto advance;
            } else
                goto advance;
        }
        break;
    advance:
        *(s32 *)(state + FS_STATE_SOURCE_OFF) += chunk_size;
        *(s32 *)(state + FS_STATE_DEST_OFF) += chunk_size;
        if ((*(u32 *)(state + FS_STATE_REMAINING_OFF) -= chunk_size) == 0)
            break;
    }
    callback = *(void (**)(s32))(state + FS_STATE_CALLBACK_OFF);
    callback_arg = *(s32 *)(state + FS_STATE_CALLBACK_ARG_OFF);
    irq_cookie = fs_irq_disable();
    *(s32 *)(state + FS_STATE_FLAGS_OFF) &= ~FS_CLEANUP_FLAGS;
    fs_wait_queue_wake_all(state + FS_STATE_SUBLIST_OFF);
    if (*(s32 *)(state + FS_STATE_FLAGS_OFF) & FS_FLAG_NOTIFY)
        wake_file_sublist(state + FS_STATE_NOTIFY_OBJ_OFF);
    fs_irq_restore(irq_cookie);
    if (callback != NULL)
        callback(callback_arg);
}

/* Same execution as the target: the logic, calls, stores and return value are exact. The only
 * residual differences are MWCC DS/2.0/sp2p2 postpass scheduling (placement of `mov r0,r5` and
 * the grouping of the stack-argument loads before the field stores). */
#pragma peephole off
#pragma scheduling off
s32 fs_transfer_request(s32 arg0, s32 arg1, s32 arg2, void (*arg3)(s32), s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    M2C_UNK assert_site_hook(s32);
    void func_02116e24(void *);
    s32 fs_irq_disable(void);
    void fs_thread_wait(void *);
    void fs_irq_restore(s32);
    void func_02116770(void *);
    extern void *g_file_io_state;
    extern void *g_msl_thread_state;
    void *obj = &g_file_io_state;
    volatile s32 *flag_ptr = (volatile s32 *)((u8 *)obj + 276);
    s32 key;
    s32 flags;

    assert_site_hook(0x02000bec);
    key = fs_irq_disable();
    while (*flag_ptr & 4) {
        fs_thread_wait((u8 *)obj + 268);
    }
    flags = *flag_ptr | 4;
    *flag_ptr = flags;
    *(void (**)(s32))((u8 *)obj + 56) = arg3;
    *(s32 *)((u8 *)obj + 60) = arg4;
    ((void (*)(s32, s32, s32))fs_irq_restore)(key, arg4, flags);
    *(s32 *)((u8 *)obj + 44) = arg6;
    *(s32 *)((u8 *)obj + 48) = arg7;
    *(s32 *)((u8 *)obj + 52) = arg8;
    *(s32 *)((u8 *)obj + 28) = arg0;
    *(s32 *)((u8 *)obj + 32) = arg1;
    *(s32 *)((u8 *)obj + 36) = arg2;
    if (arg5 != 0) {
        func_02116770((void *)func_02116e24);
        return 1;
    }
    *(u32 *)((u8 *)&g_file_io_state + 260) = *(u32 *)((u8 *)&g_msl_thread_state + 4);
    func_02116e24(obj);
    return *(*(u32 **)obj) == 0;
}
/* Report the active save medium (1, 2 or 3) from the status buffer's +4 word.
 * NOTE (same execution): func_02117110 is the same single-field getter shape,
 * reading a different status word. */
s32 fs_current_device(void) {
    extern void *g_file_io_state;
    return M2C_FIELD(g_file_io_state, s32 *, FS_STATUS_MEDIUM_OFF);
}

/* Returns the CARD-mode chunk limit from the file-I/O status buffer's +28
 * word; fs_read_request_worker uses it to cap each sector-sized transfer.
 * NOTE (same execution): no byte-identical twin exists — fs_current_device and
 * the comp_header_* getters share this single-word getter shape but read other
 * fields. */
s32 fs_card_chunk_limit(void) {
    extern void *g_file_io_state;
    return M2C_FIELD(g_file_io_state, s32 *, FS_STATUS_CARD_LIMIT_OFF);
}

/* Same execution as the target: only the postpass placement of `mov r0,r5` differs. */
#pragma optimization_level 4
s32 func_02117124(s32 arg0) {
    void fatal_halt(void); void fs_require_initialized(void);
    s32 fs_irq_disable(void); void fs_thread_wait(void *);
    void fs_irq_restore(s32); void func_02116adc(s32);
    s32 fs_issue_transfer(void *, s32, s32);
    void fs_wait_queue_wake_all(void *); void wake_file_sublist(void *);
    extern void *g_file_io_state; extern void *g_msl_thread_state;
    u8 *self = (u8 *)&g_file_io_state;
    volatile s32 *flag_ptr = (volatile s32 *)(self + 276);
    s32 *cb_ptr = (s32 *)(self + 56);
    s32 flags;
    s32 key;
    s32 key2;
    s32 cb_arg;
    void (*cbfn)(s32);
    assert_site_hook(0x02000bec);
    if (arg0 == 0) fatal_halt();
    fs_require_initialized();
    key = fs_irq_disable();
    while (*flag_ptr & 4) fs_thread_wait(self + 268);
    flags = *flag_ptr | 4;
    *flag_ptr = flags;
    cb_ptr[0] = 0;
    cb_ptr[1] = 0;
    ((void (*)(s32, s32, s32))fs_irq_restore)(key, 0, flags);
    func_02116adc(arg0);
    *(s32 *)((u8 *)&g_file_io_state + 260) = *(s32 *)((u8 *)&g_msl_thread_state + 4);
    fs_issue_transfer(self, 2, 1);
    *(s32 *)(*(s32 *)self + 12) = 0;
    *(void **)(*(s32 *)self + 16) = self + 288;
    *(s32 *)(*(s32 *)self + 20) = 1;
    fs_issue_transfer(self, 6, 1);
    cbfn = *(void (**)(s32))(self + 56);
    cb_arg = *(s32 *)(self + 60);
    key2 = fs_irq_disable();
    *(s32 *)(self + 276) &= ~76;
    fs_wait_queue_wake_all(self + 268);
    if (*(s32 *)(self + 276) & 16) wake_file_sublist(self + 68);
    fs_irq_restore(key2);
    if (cbfn != NULL) cbfn(cb_arg);
    return **(s32 **)self == 0;
}
/* Wait for an in-flight file/card transfer to finish by tail-calling fs_wait_transfer_idle;
 * file_io_lock_release uses this before giving up its file-I/O mutex.
 * NOTE (same execution): no byte-identical twin — file_io_transfer_is_idle just below is the
 * same one-line tail-call forwarder, but returns fs_transfer_is_idle's result instead. */
void file_io_wait_transfer_idle(void) {
    M2C_UNK fs_wait_transfer_idle();
    fs_wait_transfer_idle();
}

/* Tail-call fs_transfer_is_idle, reporting 1 when no file/card transfer is in
 * flight and 0 while one is busy.  NOTE (same execution): file_io_wait_transfer_idle
 * is the same one-line tail-call forwarder, but waits for completion rather than
 * returning this status. */
s32 file_io_transfer_is_idle(void) {
    s32 fs_transfer_is_idle();
    return fs_transfer_is_idle();
}

#pragma scheduling off
/* Same execution as the target (93.3%, score 232): post-call window update reads the
 * same three fields, applies the same +/- delta and stores them in the same order.
 * Under DS/2.0/sp2p2 the target's register homes (r2=[28], r1=[32], r0=[36])
 * and its three-stores-after-three-computes grouping cannot be expressed in C. */
s32 card_flush_staged_block(void *arg0) {
    void msl_memcpy(void *, void *, u32);
    extern void *data_021683e0;
    u8 *p = (u8 *)&data_021683e0;
    s32 r3;
    u32 r5;
    s32 v1c, v20, v24;
    s32 n1c, n20, n24;

    r3 = *(volatile s32 *)(p + 28);
    r3 &= -512;
    if (r3 == *(s32 *)((u8 *)arg0 + 8)) {
        v1c = *(s32 *)(p + 28);
        v24 = *(s32 *)(p + 36);
        v20 = *(s32 *)(p + 32);

        r3 = v1c - r3;
        r5 = 512 - r3;
        if (r5 > (u32)v24) r5 = v24;
        msl_memcpy((u8 *)arg0 + 32 + r3, *(void **)(p + 32), r5);

        v24 = *(volatile s32 *)(p + 36);
        v20 = *(volatile s32 *)(p + 32);
        v1c = *(volatile s32 *)(p + 28);
        n24 = v24 - r5;
        n20 = v20 + r5;
        n1c = v1c + r5;
        *(s32 *)(p + 28) = n1c;
        *(s32 *)(p + 32) = n20;
        *(s32 *)(p + 36) = n24;
    }
    return *(s32 *)(p + 36) != 0;
}
#pragma scheduling on
/* Issues a game-card command: spin until the card controller is idle, write the
 * 192 start byte to the AUX control register, then store the two 32-bit command
 * words as eight big-endian bytes in the card command-parameter area (424..431).
 * NOTE (same execution): no other function writes this exact byte sequence; the
 * DMA and PIO read paths (card_issue_transfer / card_pio_read_worker) only share
 * the call sites, not the body. */
void card_write_command_params(u32 commandWord, u32 commandArg) {
    while (*(volatile s32 *)REG_CARD_CMD & CARD_STATUS_BUSY) {
    }
    *(u8 *)REG_CARD_AUX = CARD_AUX_CMD_VALUE;
    *(u8 *)(REG_CARD_AUX + 7) = (u8)(commandWord >> 24);
    *(u8 *)(REG_CARD_AUX + 8) = (u8)(commandWord >> 16);
    *(u8 *)(REG_CARD_AUX + 9) = (u8)(commandWord >> 8);
    *(u8 *)(REG_CARD_AUX + 10) = (u8)commandWord;
    *(u8 *)(REG_CARD_AUX + 11) = (u8)(commandArg >> 24);
    *(u8 *)(REG_CARD_AUX + 12) = (u8)(commandArg >> 16);
    *(u8 *)(REG_CARD_AUX + 13) = (u8)(commandArg >> 8);
    *(u8 *)(REG_CARD_AUX + 14) = (u8)commandArg;
}

#pragma optimization_level 1
/* Issues one 512-byte game-card sector DMA read for the active filesystem
 * request: DMA the card data port into the IO state's destination on the
 * request's category channel, program the READ_DATA command for the sector,
 * and latch the transfer block's command word into the card control register.
 * NOTE (same execution): no byte-identical twin; func_02117360 shares the
 * command setup and card_pio_read_worker is the CPU-polling counterpart. */
void card_issue_transfer(void) {
    void card_start_dma_read(s32 dmaChannel, s32 src, s32 dest, u32 size);
    extern void *g_file_io_state;
    extern void *g_card_transfer_block;
    u8 *state = (u8 *)&g_file_io_state;
    u32 dataPort = REG_CARD_DATA_RD;
    s32 dmaChannel = *(s32 *)(state + FS_STATE_CATEGORY_OFF);
    void *dest = *(void **)(state + FS_STATE_DEST_OFF);
    u32 size = CARD_SECTOR_SIZE;
    u8 *transfer = (u8 *)&g_card_transfer_block;
    u32 sector;

    card_start_dma_read(dmaChannel, dataPort, (s32)dest, size);
    sector = *(u32 *)(state + FS_STATE_SOURCE_OFF);
    card_write_command_params((sector >> 8) | CARD_CMD_READ_DATA, sector << 24);
    *(s32 *)REG_CARD_CMD = *(s32 *)(transfer + CARD_XFER_CMD_OFF);
}
#pragma optimization_level 2
/* Same execution as the original: identical control flow, calls and memory
 * updates; the only byte diffs are MWCC DS/2.0/sp2p2 scheduling/allocation in
 * the counter block (target keeps the bool in r0 and adds in place on r2/r1,
 * the build puts the bool in r4 and uses r0 as an add scratch). */
void card_irq_handler(void) {
    void gx_dma_channel_force_abort(s32); void irq_disable_lines(s32); void clear_irq_flags(s32);
    void fs_wait_queue_wake_all(void *); void wake_file_sublist(void *);
    s32 fs_irq_disable(void); void fs_irq_restore(s32);
    void card_data_mismatch_halt(void); void card_issue_transfer(void);
    extern void *g_file_io_state;
    s32 r0, r1, r2; u8 *p; u8 *r4; void (*r5)(s32); s32 r6, r7;
    gx_dma_channel_force_abort(M2C_FIELD(&g_file_io_state, s32 *, 40));
    p = (u8 *)&g_file_io_state;
    r0 = *(s32 *)(p + 36);
    r2 = *(s32 *)(p + 28);
    r1 = *(s32 *)(p + 32);
    r0 -= 512;
    *(s32 *)(p + 36) = r0;
    r0 = r0 != 0;
    r2 += 512;
    r1 += 512;
    *(s32 *)(p + 28) = r2;
    *(s32 *)(p + 32) = r1;
    if (r0) goto cleanup;
    irq_disable_lines(0x80000); clear_irq_flags(0x80000);
    r4 = (u8 *)&g_file_io_state;
    card_read_id_word(); card_data_mismatch_halt(); **(s32 **)r4 = 0;
    r5 = *(void (**)(s32))(r4 + 56); r6 = *(s32 *)(r4 + 60); r7 = fs_irq_disable();
    *(s32 *)(r4 + 276) &= ~76; fs_wait_queue_wake_all(r4 + 268);
    if (*(s32 *)(r4 + 276) & 16) wake_file_sublist(r4 + 68);
    fs_irq_restore(r7);
    if (r5 != NULL) r5(r6);
    return;
cleanup:
    card_issue_transfer();
}
#pragma optimization_level 3
/* Prepares a card/ROM read: checks whether the destination lies in TCM (no cache
 * work needed) or needs cache maintenance, writes the transfer command word into
 * the request, and when source, destination and size are 512-byte aligned starts
 * the transfer through the card IRQ handler. Returns non-zero once that
 * IRQ-driven transfer has been started. NOTE (same execution): the flag-clear /
 * callback tail installed here via card_irq_handler is shared with fs_card_transfer_finish
 * and fs_read_request_worker; the install/acknowledge IRQ sequence also mirrors
 * the setup in main_02110D3C.c with a different IRQ line. */
s32 fs_begin_card_transfer(void *arg0) {
    s32 get_dtcm_base(void);
    void OS_IrqHandler(void);
    s32 fs_irq_disable(void);
    void invalidate_icache_range(void *, s32);
    void invalidate_icache_all(void);
    void clean_dcache_range(void *, s32);
    void invalidate_dcache_range(void *, s32);
    void drain_write_buffer(void);
    void clean_invalidate_dcache_all(void);
    void card_irq_handler(void);
    void install_irq_handlers(s32, void (*)(void));
    void clear_irq_flags(s32);
    void acknowledge_irq_flags(s32);
    void fs_irq_restore(s32);
    void card_issue_transfer(void);
    extern void *g_file_io_state;
    extern void *g_card_cmd_params;

    u8 *state;
    u32 size;
    u32 irq_started;
    u32 flag;                 /* 512-align flag here, reused as the IRQ cookie below */
    u32 needs_cache_work;
    u32 dest;
    u32 dest_misalign;
    void *request;
    u32 check_regions;

    state = (u8 *)&g_file_io_state;
    irq_started = 0;
    dest = *(u32 *)(state + FS_STATE_DEST_OFF);
    request = arg0;
    flag = irq_started;
    needs_cache_work = irq_started;
    check_regions = irq_started;
    dest_misalign = dest & FS_CACHE_LINE_MASK;
    size = *(u32 *)(state + FS_STATE_REMAINING_OFF);

    if (dest_misalign == 0) {
        if (*(u32 *)(state + FS_STATE_CATEGORY_OFF) <= FS_SIMPLE_CATEGORY_MAX) {
            check_regions = 1;
        }
    }
    if (check_regions != 0) {
        u32 dtcm_base = get_dtcm_base();
        u32 cache_ok = 1;
        u32 in_itcm = 0;
        u32 end_addr = dest + size;
        if (end_addr > (u32)OS_IrqHandler) {
            if (dest < FS_MAIN_RAM_BASE) {
                in_itcm = cache_ok;
            }
        }
        if (in_itcm == 0) {
            if (dtcm_base >= end_addr || dtcm_base + FS_DTCM_SIZE <= dest) {
                cache_ok = 0;
            }
        }
        if (cache_ok == 0) {
            needs_cache_work = 1;
        }
    }
    if (needs_cache_work != 0) {
        if (!((*(u32 *)(state + FS_STATE_SOURCE_OFF) | size) & FS_TRANSFER_ALIGN_MASK)) {
            flag = 1;
        }
    }
    if (flag != 0 && size != 0) {
        irq_started = 1;
    }
    {
        u32 cmd_word = *(u32 *)(*(u8 **)&g_card_cmd_params + CARD_CMD_WORD_OFF);
        cmd_word = (cmd_word & ~CARD_CMD_MODE_MASK) | CARD_CMD_MODE_VALUE;
        *(u32 *)((u8 *)request + 4) = cmd_word;
    }
    if (irq_started != 0) {
        flag = fs_irq_disable();
        if (size < *(u32 *)(state + FS_STATE_THRESHOLD_A_OFF)) {
            invalidate_icache_range((void *)dest, size);
        } else {
            invalidate_icache_all();
        }
        if (size < *(u32 *)(state + FS_STATE_THRESHOLD_B_OFF)) {
            if (dest_misalign != 0) {
                dest -= dest_misalign;
                clean_dcache_range((void *)dest, 32);
                clean_dcache_range((void *)(dest + size), 32);
                size += 32;
            }
            invalidate_dcache_range((void *)dest, size);
            drain_write_buffer();
        } else {
            clean_invalidate_dcache_all();
        }
        install_irq_handlers(FS_CARD_IRQ_BIT, card_irq_handler);
        clear_irq_flags(FS_CARD_IRQ_BIT);
        acknowledge_irq_flags(FS_CARD_IRQ_BIT);
        fs_irq_restore(flag);
        card_issue_transfer();
    }
    return irq_started;
}

/* Reads one or more 512-byte sectors from the game card into the IO-state
 * destination via the PIO data port (CPU polling), advancing the
 * source/destination/remaining window between sectors or flushing the staging
 * buffer through card_flush_staged_block, until the request is complete. The
 * DMA counterpart is card_issue_transfer; no same-execution sibling exists. */
void card_pio_read_worker(void *transfer) {
    extern void *g_file_io_state;
    u8 *state;
    u32 *buf;
    u32 source, sector, status, i, copied, word;
    state = (u8 *)&g_file_io_state;
again:
    {
        source = *(u32 *)(state + FS_STATE_SOURCE_OFF);
        sector = source & -CARD_SECTOR_SIZE;
        if (sector != source || ((buf = (u32 *)*(volatile u32 *)(state + FS_STATE_DEST_OFF)), (u32)buf & 3) || *(u32 *)(state + FS_STATE_REMAINING_OFF) < CARD_SECTOR_SIZE) {
            *(u32 *)((u8 *)transfer + CARD_XFER_SECTOR_OFF) = sector;
            buf = (u32 *)((u8 *)transfer + CARD_XFER_BUFFER_OFF);
        }
        card_write_command_params((sector >> 8) | CARD_CMD_READ_DATA, sector << 24);
        copied = i = 0;
        *(volatile u32 *)REG_CARD_CMD = *(u32 *)((u8 *)transfer + CARD_XFER_CMD_OFF);
        do {
            status = *(volatile u32 *)REG_CARD_CMD;
            if (status & CARD_STATUS_DATA_READY) {
                word = *(volatile u32 *)REG_CARD_DATA_RD;
                if (copied < CARD_SECTOR_SIZE) {
                    buf[i] = word;
                    copied += 4;
                    i++;
                }
            }
        } while (status & CARD_STATUS_BUSY);
        if ((u32)buf == *(u32 *)(state + FS_STATE_DEST_OFF)) {
            source = *(u32 *)((u8 *)&g_file_io_state + FS_STATE_SOURCE_OFF);
            source += CARD_SECTOR_SIZE;
            *(u32 *)((u8 *)&g_file_io_state + FS_STATE_SOURCE_OFF) = source;
            source = *(u32 *)((u8 *)&g_file_io_state + FS_STATE_DEST_OFF);
            source += CARD_SECTOR_SIZE;
            *(u32 *)((u8 *)&g_file_io_state + FS_STATE_DEST_OFF) = source;
            source = *(u32 *)((u8 *)&g_file_io_state + FS_STATE_REMAINING_OFF);
            source -= CARD_SECTOR_SIZE;
            *(u32 *)((u8 *)&g_file_io_state + FS_STATE_REMAINING_OFF) = source;
            if (source)
                goto again;
        } else {
            if (card_flush_staged_block(transfer) != 0)
                goto again;
        }
    }
}

/* Reads the game-card ID word to detect a card swap after a transfer: issue the
 * READ_ID command with the ID-mode command word held in g_card_cmd_params, spin
 * until the controller reports data ready, and return the PIO data word (the
 * callers rely on it still being in r0 when they call card_data_mismatch_halt).
 * NOTE (same execution): the command-register data-ready poll mirrors
 * card_pio_read_worker's polling loop; no other function issues the READ_ID
 * command sequence itself. */
s32 card_read_id_word(void) {
    extern void *g_card_cmd_params;
    u8 *params;
    s32 commandWord;

    card_write_command_params(CARD_CMD_READ_ID, 0);
    params = *(u8 **)&g_card_cmd_params;
    commandWord = *(s32 *)(params + CARD_CMD_WORD_OFF);
    commandWord = (commandWord & ~CARD_CMD_MODE_MASK) | CARD_CMD_ID_MODE_VALUE;
    *(s32 *)REG_CARD_CMD = commandWord & CARD_CMD_ID_LOW_MASK;
    while (!(*(volatile s32 *)REG_CARD_CMD & CARD_STATUS_DATA_READY)) {
    }
    return *(s32 *)REG_CARD_DATA_RD;
}

/* Finishes a card-backed filesystem read: if the staged PIO block still holds
 * buffered bytes, re-enter its worker to flush them; then quiesce the card and
 * run the shared completion tail - clear the IO-state flags with interrupts off,
 * free and wake the sublists, restore interrupts, and call the saved callback.
 * NOTE (same execution): the flag-clear / sublist / callback tail is shared
 * verbatim with fs_read_request_worker, func_02117124 and card_irq_handler. */
void fs_card_transfer_finish(void) {
    void fs_wait_queue_wake_all(void *);
    void wake_file_sublist(void *);
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    void card_data_mismatch_halt(void);
    extern void *g_card_transfer_block;
    extern void *g_file_io_state;
    void (*callback)(s32);
    s32 callbackArg;
    s32 irqCookie;
    u8 *state;

    state = (u8 *)&g_card_transfer_block;
    if (card_flush_staged_block(state) != 0) {
        ((void (*)(void *)) * (void **)state)(state);
    }
    state = (u8 *)&g_file_io_state;
    card_read_id_word();
    card_data_mismatch_halt();
    **(s32 **)state = 0;
    callback = *(void (**)(s32))(state + FS_STATE_CALLBACK_OFF);
    callbackArg = *(s32 *)(state + FS_STATE_CALLBACK_ARG_OFF);
    irqCookie = fs_irq_disable();
    *(s32 *)(state + FS_STATE_FLAGS_OFF) &= ~FS_CLEANUP_FLAGS;
    fs_wait_queue_wake_all(state + FS_STATE_SUBLIST_OFF);
    if (*(s32 *)(state + FS_STATE_FLAGS_OFF) & FS_FLAG_NOTIFY) {
        wake_file_sublist(state + FS_STATE_NOTIFY_OBJ_OFF);
    }
    fs_irq_restore(irqCookie);
    if (callback != NULL) {
        callback(callbackArg);
    }
}

/* Same execution as the original: only MWCC's scheduling of the flag-update
 * orr/mov pair and the hoisted `cmp r10,#3` differ; all logic, calls, stores
 * and control flow are exact. No same-execution sibling has been identified. */
#pragma optimization_level 3
void func_021177f4(u32 a, s32 b, s32 c, s32 d, volatile s32 e, volatile s32 f, s32 g) {
 void fs_require_initialized(void); s32 func_0210faa8(void); void fs_thread_wait(void *); void fs_irq_restore(s32); void gx_dma_channel_force_abort(s32); s32 func_02117484(void *); void card_transfer_wait_idle(void); void func_02116770(void *);
 extern void *g_card_transfer_block; extern void *g_file_io_state; extern void *data_02168a00; extern void *data_02166264;
 void *ptr=&g_card_transfer_block; void *obj=&g_file_io_state; register s32 key; volatile s32 *flags=(volatile s32 *)((u8 *)obj+276);
 s32 v, w, x, y;
 fs_require_initialized(); key=func_0210faa8(); goto check;
wait: fs_thread_wait((u8 *)obj+268);
check: if (*flags&4) goto wait;
 v=*flags; w=v|4; x=e; y=f;
 *flags=w; *(s32 *)((u8 *)obj+56)=x; *(s32 *)((u8 *)obj+60)=y;
 ((void (*)(s32,s32,s32,s32))fs_irq_restore)(key, y, x, w);
 *(s32 *)((u8 *)obj+40)=a;
 { s32 data=*(s32 *)&data_02168a00; *(s32 *)((u8 *)obj+28)=b+data; }
 *(s32 *)((u8 *)obj+32)=c;
 *(s32 *)((u8 *)obj+36)=d;
 if(a<=3) gx_dma_channel_force_abort(a);
 if(func_02117484(ptr)) { if(g==0) card_transfer_wait_idle(); return; }
 if(g!=0) { func_02116770(fs_card_transfer_finish); return; }
 *(s32 *)((u8 *)obj+260)=*(s32 *)((u8 *)&data_02166264+4);
 ((void (*)(void *))fs_card_transfer_finish)(obj);
}
/* Same execution as the original: the guard returns when +276 is already set;
 * otherwise +276/+36/+32/+28/+56/+60 and data_02168a00[0] are zeroed,
 * +40 becomes -1, then func_021168bc, the get_card_pio_read_worker() result store and
 * channel14_reset_init run in order. Level 1 gives the target's register allocation. */
#pragma optimization_level 1
void file_io_state_init(void)
{
  void func_021168bc(void);
  s32 *get_card_pio_read_worker(void);
  void channel14_reset_init(void);
  extern void *data_021683e0;
  extern void *data_02168a00;
  s32 one;
  s32 zero;
  u8 *p2;
  u8 *base;
  unsigned long minus_one;
  base = (u8 *)&data_021683e0;
  if (*(s32 *)(base + 276) != 0) return;
  zero = 0;
  p2 = (u8 *)&data_02168a00;
  minus_one = zero - 1;
  one = 1;
  *(s32 *)(base + 36) = zero;
  *(s32 *)(base + 276) = one;
  *(s32 *)(base + 32) = (uLong)zero;
  *(s32 *)(base + 28) = zero;
  *(s32 *)(base + 40) = minus_one;
  *(s32 *)(base + 56) = zero;
  *(s32 *)(base + 60) = zero;
  *(s32 *)p2 = zero;
  func_021168bc();
  *(void **)((u8 *)&data_02168a00 + 32) = get_card_pio_read_worker();
  channel14_reset_init();
}
#pragma optimization_level 3
void card_transfer_wait_idle(void) {
    /* Card-transfer path's idle wait: tail-call fs_wait_transfer_idle so any
     * in-flight file/card transfer finishes before the caller proceeds.
     * NOTE (same execution): this one-line forwarder compiles identically to
     * file_io_wait_transfer_idle, the file-I/O lock path's forwarder. */
    fs_wait_transfer_idle();
}

M2C_UNK *get_card_pio_read_worker(void) {
    /* Returns the address of the card PIO read worker so file_io_state_init can
     * install it as the filesystem service/worker callback. NOTE (same execution):
     * no byte-identical twin exists; this is the only getter that takes the
     * address of card_pio_read_worker. */
    void card_pio_read_worker(void *);
    return (M2C_UNK *)&card_pio_read_worker;
}

void fs_ack_ipc_handler(s32 channel, s32 payload, s32 flag) {
    void wake_file_sublist(void *);
    extern void *g_file_io_state;
    u8 *state;
    s32 flags;
    void *sublist;

    /* IPC FIFO callback for filesystem transfer acknowledgements: on a flagged
     * reply over the FS ack channel, clear FS_FLAG_ACK in the FS state and wake
     * the pending-callback sublist so the waiting transfer submitter resumes.
     * NOTE (same execution): fs_queue_command sets and waits on this flag; no
     * other matched function clears FS_FLAG_ACK and wakes this same sublist. */
    if (channel != IPC_CHANNEL_FS_ACK) {
        return;
    }
    if (flag == 0) {
        return;
    }
    state = (u8 *)&g_file_io_state;
    flags = *(s32 *)(state + FS_STATE_FLAGS_OFF);
    sublist = *(void **)(state + FS_STATE_PENDING_CB_OFF);
    *(s32 *)(state + FS_STATE_FLAGS_OFF) = flags & ~FS_FLAG_ACK;
    wake_file_sublist(sublist);
}

/* FS file-I/O worker: with IRQs off, park until another request sets FS_FLAG_PENDING on
 * g_file_io_state, then restore IRQs and run the queued service callback at
 * FS_STATE_SERVICE_CALLBACK_OFF with the state's address.  Repeats forever.
 * NOTE (same execution): the IRQ-off flag wait matches the pattern in fs_wait_transfer_idle and
 * archive_request; no other function in the game has byte-identical execution to this one. */
void fs_file_io_worker(void) {
    s32 fs_irq_disable(void);
    void fs_thread_wait(void *);
    void fs_irq_restore(s32);
    extern void *g_file_io_state;
    u8 *state = (u8 *)&g_file_io_state;
    void *waitObj = NULL;
    s32 irq;

    while (1) {
        irq = fs_irq_disable();
        while (!(*(s32 *)(state + FS_STATE_FLAGS_OFF) & FS_FLAG_PENDING)) {
            fs_thread_wait(waitObj);
        }
        fs_irq_restore(irq);
        (*(void (**)(void *))(state + FS_STATE_SERVICE_CALLBACK_OFF))(state);
    }
}
