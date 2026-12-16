/* 30 functions from 0x021179EC to 0x021189E4 (main), found by ds-decomp. */
#include "common.h"

s32 fs_check_mode(s32, ...);

/* Header carved out of the work buffer passed to fs_init: four scratch-region
 * pointers (+0, +4, +12 and +16, the last being the current command packet),
 * then the device id (+20), flags (+22), a base word (+24), two 16-entry
 * tables of per-command handler functions (+204) and their data (+268), a
 * notify mask (+332) and a notify flag (+336). */
struct FsWorkHeader {
    void *scratch0;
    void *scratch4;
    u8 pad8[4];
    void *scratchC;
    void *commandPacket;
    u16 deviceId;
    u16 flags;
    u32 baseWord;
    u8 pad1c[204 - 28];
    u32 commandHandlers[16];
    u32 commandHandlerData[16];
    u32 notifyMask;
    u16 notifyFlag;
};

/* One of the ten reusable 256-byte command packets queued at g_fs_msg_queue;
 * +0 is the 32768 status word seeded by fs_init and cleared while in flight. */
struct FsCommandPacket {
    u16 status;
    u8 pad2[256 - 2];
};

extern M2C_UNK g_fs_msg_queue_buf;
extern struct FsCommandPacket g_fs_command_bufs[10];

void channel14_reset_handler(s32 channel, s32 commandWord);
/* Issue one card-transfer command on the FS channel (11): on first use wait for
 * the card interface and send a dummy NULL command, then clean the 96-byte
 * status buffer, post the command to the FIFO, wait for the ACK handshake and
 * report the status word (retrying while it says BUSY). NOTE (same execution):
 * no other function in this build issues this channel-11 transfer the same way. */
s32 fs_issue_transfer(void *state, s32 *command, s32 retryCount) {
    M2C_UNK fs_thread_wait(s32);
    M2C_UNK clean_invalidate_dcache_range(s32 *, s32);
    M2C_UNK drain_write_buffer();
    void busy_wait_cycles(s32);
    s32 ipc_fifo_channel_ready(s32, s32);
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    M2C_UNK invalidate_dcache_range(u16 *, s32);
    s32 triesLeft;
    s32 *statusBuf;
    s32 nextTries, result, irqCookie;
    triesLeft = retryCount;
    if (!(M2C_FIELD(state, s32 *, FS_STATE_FLAGS_OFF) & FS_FLAG_CARD_READY)) {
        M2C_FIELD(state, s32 *, FS_STATE_FLAGS_OFF) = (*(volatile s32 *)((u8 *)state + FS_STATE_FLAGS_OFF)) | FS_FLAG_CARD_READY;
        if (ipc_fifo_channel_ready(11, 1) == 0) {
            do {
                busy_wait_cycles(100);
            } while (ipc_fifo_channel_ready(11, 1) == 0);
        }
        fs_issue_transfer(state, NULL, 1);
    }
    clean_invalidate_dcache_range(M2C_FIELD(state, s32 **, FS_STATE_STATUS_PTR_OFF), 96);
    drain_write_buffer();
loop_6:
    M2C_FIELD(state, s32 **, 4) = command;
    M2C_FIELD(state, s32 *, FS_STATE_FLAGS_OFF) |= FS_FLAG_ACK;
    do {
    } while (ipc_fifo_send_message(11, command, 1) < 0);
    if (command == NULL) {
        statusBuf = M2C_FIELD(state, s32 **, FS_STATE_STATUS_PTR_OFF);
        do {
        } while (ipc_fifo_send_message(11, statusBuf, 1) < 0);
    }
    irqCookie = fs_irq_disable();
    if (M2C_FIELD(state, s32 *, FS_STATE_FLAGS_OFF) & FS_FLAG_ACK) {
        do {
            fs_thread_wait(0);
        } while (M2C_FIELD(state, s32 *, FS_STATE_FLAGS_OFF) & FS_FLAG_ACK);
    }
    fs_irq_restore(irqCookie);
    invalidate_dcache_range(M2C_FIELD(state, u16 **, FS_STATE_STATUS_PTR_OFF), 96);
    result = *M2C_FIELD(state, s32 **, FS_STATE_STATUS_PTR_OFF);
    if (result == FS_XFER_RESULT_BUSY) {
        nextTries = triesLeft - 1;
        triesLeft = nextTries;
        if (nextTries > 0)
            goto loop_6;
    }
    return result == FS_XFER_RESULT_OK;
}

/* Initialise the graphics-reset IPC channel: bring up the FIFO, register
 * channel14_reset_handler on channel 14 and clear the reset completion callback.
 * NOTE (same execution): ipc_channel_handshake_init runs the same
 * ipc_fifo_init_thunk + ipc_fifo_set_channel_handler setup on channel 12 (with an
 * extra one-time guard and ready-wait); fs_init brings up the FIFO and registers
 * Script_HandleCommand on channel 10 in the same way. */
void channel14_reset_init(void) {
    void ipc_fifo_init_thunk(void);
    void ipc_fifo_set_channel_handler(s32, void (*)(s32, s32));
    extern M2C_UNK g_channel14_reset_state;

    ipc_fifo_init_thunk();
    ipc_fifo_set_channel_handler(IPC_CHANNEL_GFX_RESET, channel14_reset_handler);
    M2C_FIELD(&g_channel14_reset_state, s32 *, CHANNEL14_RESET_CALLBACK_OFF) = 0;
}

/* Handles the IPC channel-14 (graphics reset) command word: only the reset
 * command is accepted, anything else halts. A reset sets a busy guard at +0,
 * runs the optional completion callback stored at +4 and, when it returns
 * nonzero, resets the graphics engine and halts. NOTE (no same execution):
 * card_fs_command_handler decodes the same reset command id on the card/FS
 * channel but runs its callback before marking the command done, while this
 * handler sets its guard first, so the two do not run the same sequence. */
void channel14_reset_handler(s32 channel, s32 commandWord) {
    void fatal_halt(void);
    void gfx_engine_reset_and_halt(void);
    extern s32 g_channel14_reset_state;
    typedef s32 (*CompletionCallback)(void);
    CompletionCallback completionCallback;
    s32 *state;
    s32 callbackResult;

    if ((commandWord & IPC_COMMAND_ID_MASK) == IPC_COMMAND_RESET) {
        state = &g_channel14_reset_state;
        if (state[0] != 0) {
            return;
        }
        callbackResult = state[0] = 1;
        completionCallback = (CompletionCallback)state[1];
        if (completionCallback != NULL) {
            callbackResult = completionCallback();
        }
        if (callbackResult != 0) {
            gfx_engine_reset_and_halt();
        }
        return;
    }
    fatal_halt();
}

/* Install the optional completion callback invoked by channel14_reset_handler
 * when a graphics-reset command arrives on IPC channel 14; the power manager
 * swaps this between its error-text halt hook and a no-op. NOTE (same execution):
 * fs_set_initialized, date_time_input_result_set, gx_emit_flags_set,
 * MsgComm_SetAction and MsgComm_SetScanId store one s32 field of a global through
 * the same address-load / str / bx-lr skeleton; only the global and offset differ. */
void vblank_callback_set(s32 callback) {
    extern M2C_UNK g_channel14_reset_state;
    M2C_FIELD(&g_channel14_reset_state, s32 *, CHANNEL14_RESET_CALLBACK_OFF) = callback;
}

/* Returns the graphics-reset channel's busy guard (+0 of g_channel14_reset_state):
 * 1 while channel14_reset_handler is processing a reset, 0 when idle.
 * NOTE (same execution): fs_is_initialized, fs_get_work_header and
 * item_archive_get_context return one word of their own global the same way. */
s32 channel14_reset_is_busy(void) {
    extern s32 g_channel14_reset_state;
    return g_channel14_reset_state;
}

void ipc_send_channel14_wait(s32, s32);
/* Abort all four GX DMA channels, synchronously reinitialize graphics engine A
 * (retrying while it reports BUSY) when the firmware status flag is set, notify
 * IPC channel 14 if that path fails, then halt with IRQs disabled. NOTE (same
 * execution): find_similar found no byte-identical twin of this routine. */
void gfx_engine_reset_and_halt(void) {
    void busy_wait_cycles(s32);
    void fatal_halt(void);
    void gx_dma_channel_abort(s32);
    s32 gfx_engine_a_initialize_sync(void);
    s32 notifyIpc;
    s32 initResult;

    notifyIpc = 1;
    gx_dma_channel_abort(0);
    gx_dma_channel_abort(1);
    gx_dma_channel_abort(2);
    gx_dma_channel_abort(3);
    if ((s32)(*(u16 *)SYS_STATUS_HALFWORD_ADDR & SYS_STATUS_FLAG_15) >> 15 != 0) {
        initResult = gfx_engine_a_initialize_sync();
        if (initResult == GFX_ENGINE_INIT_BUSY) {
            do {
                busy_wait_cycles(GFX_ENGINE_INIT_RETRY_DELAY);
                initResult = gfx_engine_a_initialize_sync();
            } while (initResult == GFX_ENGINE_INIT_BUSY);
        }
        if (initResult == 0) {
            notifyIpc = 0;
        }
    }
    if (notifyIpc != 0) {
        ipc_send_channel14_wait(1, 1);
    }
    fatal_halt();
}

/* Compare a value from the card data register against the firmware's expected
 * system word; on mismatch, disable IRQs and inject the channel-14 command-17
 * handler, which resets graphics and halts. NOTE (same execution): no other
 * function in this build performs this boot-kind-selectable check. */
void card_data_mismatch_halt(s32 cardValue) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 expectedWord;
    s32 *expectedWordPtr;
    s32 irqCookie;

    if (*(u16 *)SYS_BOOT_KIND_ADDR == 0) {
        expectedWordPtr = (s32 *)SYS_WORD_ALT_ADDR;
    } else {
        expectedWordPtr = (s32 *)IPC_FIFO_SYS_BASE;
    }
    *(volatile s32 *)&expectedWord = *expectedWordPtr;
    if (cardValue == *(volatile s32 *)&expectedWord) {
        return;
    }
    irqCookie = fs_irq_disable();
    ((void (*)(s32, s32, s32))channel14_reset_handler)(IPC_CHANNEL_GFX_RESET, IPC_CHANNEL_CARD_ACK, 0);
    fs_irq_restore(irqCookie);
}

/* Post a channel-14 IPC command and retry with a WaitByLoop delay while the FIFO
 * refuses the send.  command is the payload posted with the channel-14 message;
 * waitCycles is the delay between retries.
 * NOTE (same execution): card_fs_ipc_send_and_wait runs the same send-and-retry
 * skeleton on IPC channel 13 with a fixed one-cycle wait; gfx_engine_reset_and_halt
 * is the only caller of this channel-14 variant here. */
void ipc_send_channel14_wait(M2C_UNK command, M2C_UNK waitCycles) {
    M2C_UNK WaitByLoop(M2C_UNK);
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);
    if (ipc_fifo_send_message(14, command, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(waitCycles);
    } while (ipc_fifo_send_message(14, command, 0) != 0);
}

/* Bring up the filesystem over the caller's work buffer with the default buffer
 * size: run fs_init on the buffer/device, then clear the work-header flags word.
 * NOTE (no same execution): no other function runs this exact default-size init
 * and flags-clear sequence; this is fs_init's only default-size caller. */
s32 fs_init_default(s32 workBuffer, s32 device) {
    s32 fs_init(s32, s32, s32);
    extern M2C_UNK g_fs_state;
    s32 initResult;

    initResult = fs_init(workBuffer, device, FS_INIT_DEFAULT_BUFFER_SIZE);
    if (initResult != 0) {
        return initResult;
    }
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, FS_STATE_WORK_HEADER_OFF), u16 *, FS_WORK_FLAGS_OFF) = 0;
    return initResult;
}

#pragma opt_strength_reduction off
/* Initialize the filesystem over a caller-supplied work buffer.  Validate the
 * arguments, load the FS image from the card, carve the buffer into control
 * regions and clear the per-command handler tables, prepare ten reusable
 * command packets on the message queue, register Script_HandleCommand for op
 * 10, and finally mark the filesystem ready.  Same execution as the other FS
 * init/reset paths that clear the same tables with interrupts disabled. */
s32 fs_init(s32 work, s32 device, s32 size) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void ipc_fifo_init_thunk(void);
    s32 ipc_fifo_channel_ready(s32, s32);
    M2C_UNK invalidate_dcache_range(u16 *, s32);
    void gfx_dma_fill_words_sync(s32, void *, s32, s32);
    void fs_clear_shared_command_flag(void);
    void fs_msg_queue_init(void *, void *, s32);
    void clean_dcache_range(void *, s32);
    void fs_msg_queue_push_back(void *, void *, s32);
    void ipc_fifo_set_channel_handler(s32, void (*)(s32, s32));
    void Script_HandleCommand();
    extern M2C_UNK g_fs_state;
    extern M2C_UNK g_fs_msg_queue;
    s32 irqCookie;
    s32 i;

    irqCookie = fs_irq_disable();
    if (*(u16 *)&g_fs_state != 0) {
        fs_irq_restore(irqCookie);
        return 3;
    }
    if ((void *)work == NULL) {
        fs_irq_restore(irqCookie);
        return 6;
    }
    if ((u32)device > 3) {
        fs_irq_restore(irqCookie);
        return 6;
    }
    if ((u32)work & 31) {
        fs_irq_restore(irqCookie);
        return 6;
    }
    ipc_fifo_init_thunk();
    if (ipc_fifo_channel_ready(10, 1) == 0) {
        fs_irq_restore(irqCookie);
        return 4;
    }
    invalidate_dcache_range((u16 *)work, size);
    gfx_dma_fill_words_sync(device, (void *)work, 0, size);

    M2C_FIELD(&g_fs_state, void **, 4) = (void *)work;
    *(void **)work = (u8 *)work + 512;
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), void **, 4) = (u8 *)M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), void **, 0) + 768;
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), void **, 12) =
        (u8 *)M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), void **, 4) + 2048;
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), void **, 16) =
        (u8 *)M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), void **, 12) + 256;
    fs_clear_shared_command_flag();

    i = 0;
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), u16 *, 20) = (u16)device;
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), u32 *, 332) = 0;
    M2C_FIELD(M2C_FIELD(&g_fs_state, void **, 4), u16 *, 336) = 0;
    goto loop1_check;
loop1_body:
    ((struct FsWorkHeader *)M2C_FIELD(&g_fs_state, void **, 4))->commandHandlers[i] = 0;
    ((struct FsWorkHeader *)M2C_FIELD(&g_fs_state, void **, 4))->commandHandlerData[i] = 0;
    i++;
loop1_check:
    if (i < 16)
        goto loop1_body;

    fs_msg_queue_init(&g_fs_msg_queue, &g_fs_msg_queue_buf, 10);
    i = 0;
    goto loop2_check;
loop2_body:
    g_fs_command_bufs[i].status = 32768;
    clean_dcache_range(&g_fs_command_bufs[i], 2);
    fs_msg_queue_push_back(&g_fs_msg_queue, &g_fs_command_bufs[i], 1);
    i++;
loop2_check:
    if (i < 10)
        goto loop2_body;

    ipc_fifo_set_channel_handler(10, Script_HandleCommand);
    *(u16 *)&g_fs_state = 1;
    fs_irq_restore(irqCookie);
    return 0;
}
#pragma opt_strength_reduction reset
/* Tear the filesystem down: with IRQs disabled, refuse unless FS is up and in
 * the idle mode, clear the IPC channel-10 handler, drop the work-buffer pointer
 * and initialized flag from g_fs_state, then restore IRQs.  The FS script handler
 * calls it for opcode-2 requests.
 * NOTE (same execution): the not-initialized/IRQ early-out is shared with
 * fs_init and fs_check_mode; the teardown itself has no byte-identical twin. */
s32 fs_shutdown(void) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    void ipc_fifo_set_channel_handler(s32, void (*)(s32, s32));
    s32 fs_check_init(void);
    void fs_clear_shared_command_flag(void);
    extern M2C_UNK g_fs_state;
    s32 irqCookie;
    s32 modeStatus;

    irqCookie = fs_irq_disable();
    if (fs_check_init() != 0) {
        fs_irq_restore(irqCookie);
        return FS_ERR_NOT_INIT;
    }
    modeStatus = fs_check_mode(1, FS_MODE_IDLE);
    if (modeStatus != 0) {
        return modeStatus;
    }
    fs_clear_shared_command_flag();
    ipc_fifo_set_channel_handler(IPC_CHANNEL_FS_COMMAND, NULL);
    M2C_FIELD(&g_fs_state, s32 *, 4) = 0;
    *(u16 *)&g_fs_state = 0;
    fs_irq_restore(irqCookie);
    return 0;
}

/* Install `callback` as the completion callback for FS command opcode `commandOpcode`
 * in the work header's per-opcode table (workHeader + opcode*4 + 24);
 * Script_HandleCommand invokes it when that command completes.
 * NOTE (no same execution): no byte-identical twin; the load/add/store shape is
 * shared only with unrelated small accessors. */
void fs_register_command_callback(s32 commandOpcode, s32 callback) {
    extern M2C_UNK g_fs_state;
    s32 *workHeader = M2C_FIELD(&g_fs_state, s32 **, FS_STATE_WORK_HEADER_OFF);
    M2C_FIELD(workHeader + commandOpcode, s32 *, FS_WORK_OPCODE_CALLBACK_OFF) = callback;
}

/* Pull a reusable command packet off g_fs_msg_queue for the caller to fill and
 * hand to fs_queue_command / fs_submit_command.  Only a packet whose +0 status
 * word still has the READY bit is free; one still outstanding at the ARM7 is
 * jammed back onto the head of the queue and reported as no packet.
 * NOTE (same execution): no byte-identical twin -- the two submitters call this
 * instead of repeating the acquire/validate tail. */
u16 *fs_acquire_command_packet(void) {
    s32 msg_queue_pop_front(M2C_UNK *, u16 **, M2C_UNK);
    M2C_UNK OS_JamMessage(M2C_UNK *, u16 *, M2C_UNK);
    M2C_UNK invalidate_dcache_range(u16 *, M2C_UNK);
    extern M2C_UNK g_fs_msg_queue;
    u16 *packet;

    if (msg_queue_pop_front(&g_fs_msg_queue, &packet, 0) == 0) {
        return NULL;
    }
    invalidate_dcache_range(packet, 2);
    if (*packet & FS_CMD_PACKET_READY_FLAG) {
        return packet;
    }
    OS_JamMessage(&g_fs_msg_queue, packet, 1);
    return NULL;
}

/* Grab a reusable 256-byte command packet from g_fs_msg_queue, write its u16
 * opcode and the caller's u32 words, clean the packet, then post it to the ARM7
 * FS worker on IPC channel 10 and append it to the queue; 8 on failure, 2 on
 * success.  NOTE (same execution): fs_submit_command shares this
 * acquire/clean/FIFO/post/return tail byte for byte; only the packet fill differs
 * (varargs here versus a straight source copy). */
s32 fs_queue_command(u16 opcode, u16 wordCount, ...) {
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);
    void fs_msg_queue_push_back(void *, void *, s32);
    void clean_dcache_range(void *, s32);
    u16 *fs_acquire_command_packet(void);
    extern M2C_UNK g_fs_msg_queue;
    va_list vl;
    s32 i;
    u16 *packet;
    s32 fifoResult;

    packet = fs_acquire_command_packet();
    if (packet == NULL) {
        return 8;
    }
    *packet = opcode;

    // Instead of va_start(vl, wordCount), which adds sizeof(u16) == 2:
    vl = (va_list)(((u32)&wordCount & ~3) + 4);

    for (i = 0; i < (s32)wordCount; i++) {
        ((u32 *)packet)[i + 1] = va_arg(vl, u32);
    }
    va_end(vl);
    clean_dcache_range(packet, 256);
    fifoResult = ipc_fifo_send_message(IPC_CHANNEL_FS_COMMAND, packet, 0);
    fs_msg_queue_push_back(&g_fs_msg_queue, packet, 1);
    if (fifoResult < 0) {
        return 8;
    }
    return 2;
}

/* Grab a reusable command packet from g_fs_msg_queue, copy size bytes of the
 * caller's data into it, clean the packet, then post it to the ARM7 FS worker on
 * IPC channel 10 and append it to the queue; 8 on failure, 2 on success.
 * NOTE (same execution): shares the acquire/clean/FIFO/post/return tail byte for
 * byte with fs_queue_command; only the packet fill differs (straight source copy
 * here versus varargs there). */
s32 fs_submit_command(void *source, s32 size) {
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);
    void fs_msg_queue_push_back(void *, void *, s32);
    void clean_dcache_range(void *, s32);
    void msl_memcpy(void *, void *, s32);
    u16 *fs_acquire_command_packet(void);
    extern M2C_UNK g_fs_msg_queue;
    void *packet;
    s32 fifoResult;

    packet = fs_acquire_command_packet();
    if (packet == NULL) {
        return 8;
    }
    msl_memcpy(source, packet, size);
    clean_dcache_range(packet, size);
    fifoResult = ipc_fifo_send_message(IPC_CHANNEL_FS_COMMAND, packet, 0);
    fs_msg_queue_push_back(&g_fs_msg_queue, packet, 1);
    if (fifoResult < 0) {
        return 8;
    }
    return 2;
}

/* Return the FS work-buffer header pointer published at g_fs_state +4 by fs_init:
 * the header holds scratch pointers, per-command handler tables and notify words.
 * NOTE (same execution): this one-load getter has the same four-instruction shape
 * as fs_is_initialized, channel14_reset_is_busy, item_archive_get_context and
 * real_time_timer_slot_04; only the global and field offset read differ. */
s32 fs_get_work_header(void) {
    extern M2C_UNK g_fs_state;
    return M2C_FIELD(&g_fs_state, s32 *, FS_STATE_WORK_HEADER_OFF);
}

/* Guard every filesystem operation: g_fs_state's initialized flag lives at +0,
 * so return the not-initialized error once the FS has not been brought up.
 * NOTE (same execution): this is the same early-out used by fs_shutdown and
 * fs_check_mode; neither performs the additional mode check this one skips. */
s32 fs_check_init(void) {
    extern M2C_UNK g_fs_state;
    if (*(u16 *)&g_fs_state != 0) {
        return 0;
    }
    return FS_ERR_NOT_INIT;
}

/* Require an initialized filesystem in a message-comm mode: after fs_check_init,
 * invalidate the cached mode word and return FS_ERR_NOT_INIT for modes <= 1.
 * NOTE (same execution): fs_check_mode shares the init-check/invalidate/mode-read
 * prelude but tests a variadic allow-list instead of this single cutoff. */
s32 fs_check_msg_comm_mode(void) {
    s32 invalidate_dcache_range(u16 *, s32);
    s32 fs_check_init(void);
    extern M2C_UNK g_fs_state;
    s32 initStatus;

    initStatus = fs_check_init();
    if (initStatus != 0) {
        return initStatus;
    }
    invalidate_dcache_range(*(u16 **)((s8 *)*(void **)((s8 *)&g_fs_state + FS_STATE_WORK_HEADER_OFF) + FS_WORK_MODE_PTR_OFF), 2);
    if (**(u16 **)((s8 *)*(void **)((s8 *)&g_fs_state + FS_STATE_WORK_HEADER_OFF) + FS_WORK_MODE_PTR_OFF) <= FS_MODE_NON_MSG_COMM_MAX) {
        return FS_ERR_NOT_INIT;
    }
    return 0;
}

/* Require an initialized filesystem whose current mode (read through g_fs_state's
 * work header, with a cache invalidate first) is one of the modeCount values in
 * the variadic allow-list: return 0 on a match, FS_ERR_NOT_INIT otherwise.
 * NOTE (same execution): fs_check_msg_comm_mode repeats this same init-check/invalidate/
 * mode-read prelude but only tests whether the mode is <= 1. */
s32 fs_check_mode(s32 modeCount, ...) {
    s32 invalidate_dcache_range(u16 *, s32);
    s32 fs_check_init(void);
    extern M2C_UNK g_fs_state;
    va_list ap;
    s32 initStatus;
    u16 currentMode;
    s32 result;

    initStatus = fs_check_init();
    if (initStatus != 0) {
        return initStatus;
    }
    invalidate_dcache_range(*(u16 **)((s8 *)*(void **)((s8 *)&g_fs_state + FS_STATE_WORK_HEADER_OFF) + FS_WORK_MODE_PTR_OFF), 2);
    currentMode = **(u16 **)((s8 *)*(void **)((s8 *)&g_fs_state + FS_STATE_WORK_HEADER_OFF) + FS_WORK_MODE_PTR_OFF);
    va_start(ap, modeCount);
    result = FS_ERR_NOT_INIT;
    if (modeCount == 0) {
        return result;
    }
    do {
        if (va_arg(ap, s32) == currentMode) {
            result = 0;
        }
        modeCount--;
    } while (modeCount != 0);
    return result;
}

/* Event-10 script handler: dispatch the command packet at `cmd` by its opcode,
 * calling the per-opcode handler table in the script context; opcodes 8/12 also
 * build a work packet in the global buffers and fan it out to the 16 registered
 * slot callbacks. `skipFlag` aborts processing when nonzero.
 * NOTE (same execution): find_similar found no look-alike; the opcode dispatch
 * and the kind-7/9/26 fan-out are unique to this channel-10 handler. */
void Script_HandleCommand(s32 unusedArg, s32 cmd, s32 skipFlag) {
    extern s32 g_fs_state;
    extern s32 fs_notify_packet;
    extern s32 fs_notify_packet_mac;
    extern s32 fs_notify_packet_payload;
    s32 invalidate_dcache_range(u16 *, s32);
    void clean_dcache_range(void *, s32);
    void fatal_halt(void);
    s32 fs_shutdown(void);
    void fs_clear_shared_command_flag(void);
    s32 mem_fill_bytes(void *, s32, s32);
    void msl_memcpy(void *, void *, s32);
    void mi_cpu_copy16(void *, void *, s32);
    void u16_array_fill(s32, void *, s32);
    s32 ctx = *((s32 *)(((s8 *)(&g_fs_state)) + 4));
    u16 dataLen;
    u16 opcode;
    u16 kind;
    u16 bitIndex;
    u16 flag;
    void *extraData;
    u16 valueA;
    u16 valueB;
    void *workBuf;
    u16 slot;
    void *srcData;
    if (skipFlag != 0)
        return;
    invalidate_dcache_range(*((u16 **)(ctx + 16)), 256);
    if ((*((u16 *)(ctx + 22))) == 0)
        invalidate_dcache_range(*((u16 **)(ctx + 4)), 2048);
    if (cmd != (*((s32 *)(ctx + 16))))
        invalidate_dcache_range((u16 *)cmd, 256);
    opcode = *((u16 *)cmd);
    if (opcode >= 44) {
        if (opcode == 128) {
            if (*((u16 *)(cmd + 2)) == 19)
                fatal_halt();
            if (*((s32 *)(ctx + 200)))
                ((void (*)(s32))(*((s32 *)(ctx + 200))))(cmd);
        } else if (opcode == 130) {
            if (*((s32 *)((ctx + ((*((u16 *)(cmd + 6))) << 2)) + 204))) {
                *((s32 *)(cmd + 28)) = *((s32 *)((ctx + (((*((u16 *)(cmd + 6))) << 1) << 1)) + 268));
                *((u16 *)(cmd + 34)) = *((u32 *)(ctx + 332));
                invalidate_dcache_range(*((u16 **)(cmd + 8)), *((u16 *)((*((s32 *)(ctx + 4))) + 114)));
                ((void (*)(s32))(*((s32 *)((ctx + ((*((u16 *)(cmd + 6))) << 2)) + 204))))(cmd);
            }
        } else if (opcode == 129) {
            *((u16 *)cmd) = 15;
            if (*((s32 *)(cmd + 28)))
                ((void (*)(s32))(*((s32 *)(cmd + 28))))(cmd);
        }
    } else {
        if (((opcode == 14) && (((u16)((*((u16 *)(cmd + 4))) + 65525)) <= 1)) && ((*((u16 *)(cmd + 2))) == 0))
            invalidate_dcache_range(*((u16 **)(cmd + 8)), *((u16 *)((*((s32 *)(ctx + 4))) + 114)));
        opcode = *((u16 *)cmd);
        if ((opcode == 2) && ((*((u16 *)(cmd + 2))) == 0)) {
            s32 handler = *((s32 *)((ctx + (opcode << 2)) + 24));
            fs_shutdown();
            if (handler)
                ((void (*)(s32))handler)(cmd);
            return;
        }
        if (*((s32 *)((ctx + (opcode << 2)) + 24))) {
            ((void (*)(s32))(*((s32 *)((ctx + (opcode << 2)) + 24))))(cmd);
            if ((*((u16 *)(&g_fs_state))) == 0)
                return;
        }
        opcode = *((u16 *)cmd);
        if ((opcode == 8) || (opcode == 12)) {
            if (opcode == 8) {
                kind = *((u16 *)(cmd + 8));
                srcData = (void *)(cmd + 10);
                bitIndex = *((u16 *)(cmd + 16));
                dataLen = *((u16 *)(cmd + 18));
                extraData = (void *)(cmd + 20);
                flag = 0;
                valueA = *((u16 *)(cmd + 44));
                valueB = *((u16 *)(cmd + 46));
            } else if (opcode == 12) {
                kind = *((u16 *)(cmd + 8));
                flag = *((u16 *)(cmd + 10));
                dataLen = *((u16 *)(cmd + 12));
                bitIndex = 0;
                extraData = 0;
                srcData = (void *)(cmd + 16);
                valueA = *((u16 *)(cmd + 22));
                valueB = *((u16 *)(cmd + 24));
            }
            if (kind == 7 || kind == 9 || kind == 26) {
                if (kind == 7)
                    *((u32 *)(ctx + 332)) |= 1 << bitIndex;
                else
                    *((u32 *)(ctx + 332)) &= ~(1 << bitIndex);
                *((u16 *)(ctx + 336)) = flag;
                mem_fill_bytes(&fs_notify_packet, 0, 68);
                *((u16 *)(((u8 *)(&g_fs_state)) + 80)) = 130;
                *((u16 *)(((u8 *)(&g_fs_state)) + 82)) = 0;
                *((u16 *)(((u8 *)(&g_fs_state)) + 84)) = kind;
                *((u32 *)(((u8 *)(&g_fs_state)) + 88)) = 0;
                *((u32 *)(((u8 *)(&g_fs_state)) + 92)) = 0;
                *((u16 *)(((u8 *)(&g_fs_state)) + 96)) = 0;
                *((u16 *)(((u8 *)(&g_fs_state)) + 98)) = bitIndex;
                *((u16 *)(((u8 *)(&g_fs_state)) + 112)) = flag;
                *((u16 *)(((u8 *)(&g_fs_state)) + 114)) = *((u32 *)(ctx + 332));
                *((u16 *)(((u8 *)(&g_fs_state)) + 106)) = 65535;
                *((u16 *)(((u8 *)(&g_fs_state)) + 140)) = dataLen;
                msl_memcpy(srcData, &fs_notify_packet_mac, 6);
                if (extraData)
                    mi_cpu_copy16(extraData, &fs_notify_packet_payload, 24);
                else
                    u16_array_fill(0, &fs_notify_packet_payload, 24);
                *((u16 *)(((u8 *)(&g_fs_state)) + 144)) = (flag == 0) ? (valueA) : (valueB);
                workBuf = &fs_notify_packet;
                slot = 0;
                *((u16 *)(((u8 *)(&g_fs_state)) + 146)) = (flag == 0) ? (valueB) : (valueA);
                do {
                    *((u16 *)(((u8 *)(&g_fs_state)) + 86)) = slot;
                    if (*((s32 *)(ctx + (slot << 2) + 204))) {
                        *((s32 *)(((u8 *)(&g_fs_state)) + 108)) = *((s32 *)(ctx + (slot << 2) + 268));
                        ((void (*)(void *)) * ((s32 *)(ctx + (slot << 2) + 204)))(workBuf);
                    }
                    slot++;
                } while (slot < 16);
            }
        }
    }
    invalidate_dcache_range(*((u16 **)(ctx + 16)), 256);
    fs_clear_shared_command_flag();
    if (cmd != *(s32 *)(ctx + 16)) {
        *(u16 *)cmd |= 32768;
        clean_dcache_range((u16 *)cmd, 256);
    }
}

/* Clear the pending bit of the firmware-maintained shared-RAM filesystem flag
 * once an FS command is finished (also called from fs_init and fs_shutdown).
 * NOTE (no same execution): no byte-identical twin exists; the closest routine,
 * touch_panel_wait_pending_clear, only polls a different shared flag. */
void fs_clear_shared_command_flag(void) {
    u16 commandFlag;

    commandFlag = *(u16 *)FS_SHARED_COMMAND_FLAG_ADDR;
    if (commandFlag & FS_SHARED_COMMAND_FLAG_PENDING) {
        *(u16 *)FS_SHARED_COMMAND_FLAG_ADDR = commandFlag & ~FS_SHARED_COMMAND_FLAG_PENDING;
    }
}

/* Return the FS notification flag (the u16 at work-header +336) with interrupts
 * briefly disabled; zero while FS is not set up. NOTE (same execution):
 * fs_get_notify_mask has the same disable/read/restore body, differing only in
 * reading the u32 mask at +332 instead of this flag. */
u16 fs_get_notify_flag(void) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_fs_state;
    u16 flag;
    s32 irqCookie;

    irqCookie = fs_irq_disable();
    if (M2C_FIELD(&g_fs_state, u8 **, FS_STATE_WORK_HEADER_OFF) != NULL) {
        flag = *(u16 *)((u8 *)M2C_FIELD(&g_fs_state, u8 **, FS_STATE_WORK_HEADER_OFF) + FS_WORK_NOTIFY_FLAG_OFF);
    } else {
        flag = 0;
    }
    fs_irq_restore(irqCookie);
    return flag;
}

/* Return the FS notification channel mask (the low 16 bits of the work header's
 * notify word) with interrupts briefly disabled; zero while FS is not set up.
 * NOTE (same execution): fs_get_notify_flag has the same disable/read/restore
 * body, differing only in reading the u16 flag at +336 instead of the mask. */
u16 fs_get_notify_mask(void) {
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    extern M2C_UNK g_fs_state;
    s32 mask;
    s32 irqCookie;

    irqCookie = fs_irq_disable();
    if (M2C_FIELD(&g_fs_state, u8 **, FS_STATE_WORK_HEADER_OFF) != NULL) {
        mask = *(s32 *)((u8 *)M2C_FIELD(&g_fs_state, u8 **, FS_STATE_WORK_HEADER_OFF) + FS_WORK_NOTIFY_MASK_OFF);
    } else {
        mask = 0;
    }
    fs_irq_restore(irqCookie);
    return (u16)mask;
}

/* Install the global FS message-comm completion callback at work-header +200.
 * Leaves the slot untouched and returns fs_check_init()'s error when FS is not
 * initialized; otherwise stores callback and returns 0, with IRQs held off across
 * the check and the store. NOTE (no same execution): fs_get_notify_mask and
 * fs_get_notify_flag share the disable/check/restore skeleton but read a notify
 * word instead of writing the message-comm callback. */
s32 fs_msg_comm_callback_install(s32 callback) {
    s32 fs_irq_disable();
    M2C_UNK fs_irq_restore(s32);
    s32 initStatus;
    s32 irqCookie;

    irqCookie = fs_irq_disable();
    initStatus = fs_check_init();
    if (initStatus != 0) {
        fs_irq_restore(irqCookie);
        return initStatus;
    }
    M2C_FIELD(fs_get_work_header(), s32 *, FS_WORK_MSG_COMM_CALLBACK_OFF) = callback;
    fs_irq_restore(irqCookie);
    return 0;
}

/* Install (or clear) the callback for one of the 16 FS notification slots.
 * With a callback, a 68-byte "register" packet (opcode 130, kind 25) is primed
 * with the slot index, the caller's data word, the console id and the current
 * notify flag/mask, then handed to the callback once. The handler and its data
 * are stored in the work header's +204/+268 slot tables with interrupts off.
 * NOTE (same execution): no byte-identical twin of this installer exists;
 * Script_HandleCommand's opcode-130 branch and its kind-7/9/26 fan-out read the
 * same two tables and invoke the slot callback in the same way. */
s32 fs_register_slot_callback(s16 slot, M2C_UNK (*callback)(s16 *), s32 callbackData) {
    M2C_UNK copy_console_mac_address(void *);
    M2C_UNK mem_fill_bytes(void *, s32, s32);
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    u16 packet[34];
    s32 status, irqCookie;
    void *slotEntry;
    if (callback) {
        mem_fill_bytes(packet, 0, 68);
        packet[0] = FS_CMD_OPCODE_REGISTER;
        packet[1] = 0;
        packet[2] = FS_CMD_KIND_REGISTER;
        packet[3] = slot;
        *(s32 *)&packet[4] = 0;
        *(s32 *)&packet[6] = 0;
        packet[8] = 0;
        packet[13] = 65535;
        *(s32 *)&packet[14] = callbackData;
        packet[9] = 0;
        copy_console_mac_address(&packet[10]);
    }
    irqCookie = fs_irq_disable();
    status = fs_check_init();
    if (status) {
        fs_irq_restore(irqCookie);
        return status;
    }
    slotEntry = (void *)(fs_get_work_header() + slot * 4);
    M2C_FIELD(slotEntry, M2C_UNK(**)(s16 *), FS_WORK_SLOT_HANDLER_OFF) = callback;
    M2C_FIELD(slotEntry, s32 *, FS_WORK_SLOT_DATA_OFF) = callbackData;
    if (callback) {
        packet[17] = fs_get_notify_mask();
        packet[16] = fs_get_notify_flag();
        callback((s16 *)packet);
    }
    fs_irq_restore(irqCookie);
    return 0;
}

/* Return the smallest chunk size fs_cmd14_submit accepts: the configured chunk
 * size rounded up to a 32-byte boundary, or 0 if FS is not in a command-14 mode
 * or a transfer is already pending. NOTE (same execution): fs_cmd14_min_transfer_bytes
 * shares this mode/status-check prelude but computes a different minimum. */
s32 fs_cmd14_min_chunk_bytes(void) {
    void *state;
    void *workHeader;

    workHeader = fs_get_work_header();
    if (fs_check_mode(2, 7, 8) != 0) {
        return 0;
    }
    invalidate_dcache_range(M2C_FIELD(workHeader, void **, FS_STATE_WORK_HEADER_OFF) + FS_STATE_TRANSFER_STATUS_OFF, 4);
    state = M2C_FIELD(workHeader, void **, FS_STATE_WORK_HEADER_OFF);
    if (M2C_FIELD(state, s32 *, FS_STATE_TRANSFER_STATUS_OFF) == 1) {
        return 0;
    }
    invalidate_dcache_range(state + FS_STATE_CHUNK_SIZE_OFF, 4);
    return (M2C_FIELD(M2C_FIELD(workHeader, void **, FS_STATE_WORK_HEADER_OFF), u16 *, FS_STATE_CHUNK_SIZE_OFF) + FS_CACHE_LINE_MASK) & ~FS_CACHE_LINE_MASK;
}

/* Return the smallest byte count fs_cmd14_submit accepts: in compact mode
 * it comes from the unit count times the state's size factor, otherwise
 * from the unit count alone, both rounded up to a 64-byte boundary.
 * NOTE (same execution): fs_cmd14_min_chunk_bytes shares the mode/status
 * check prelude but computes the chunk size from a different field. */
s32 fs_cmd14_min_transfer_bytes(void) {
    void *stateForCount;
    u16 unitCount;
    void *state2;
    void *state;
    void *workHeader;
    s32 useCompact;

    workHeader = (void *)fs_get_work_header();
    if (fs_check_mode(2, 7, 8) != 0) {
        return 0;
    }
    invalidate_dcache_range(M2C_FIELD(workHeader, void **, 4) + FS_STATE_TRANSFER_STATUS_OFF, 4);
    state = M2C_FIELD(workHeader, void **, 4);
    if (M2C_FIELD(state, s32 *, FS_STATE_TRANSFER_STATUS_OFF) == 1) {
        return 0;
    }
    invalidate_dcache_range(state + FS_STATE_XFER_FLAG, 2);
    state2 = M2C_FIELD(workHeader, void **, 4);
    if (M2C_FIELD(state2, u16 *, FS_STATE_XFER_FLAG) == 0) {
        useCompact = 1;
    } else {
        useCompact = 0;
    }
    invalidate_dcache_range(state2 + FS_STATE_TRANSFER_COUNT_OFF, 2);
    stateForCount = M2C_FIELD(workHeader, void **, 4);
    unitCount = M2C_FIELD(stateForCount, u16 *, FS_STATE_TRANSFER_COUNT_OFF);
    if (useCompact == 1) {
        invalidate_dcache_range(stateForCount + FS_STATE_TRANSFER_FACTOR_OFF, 2);
        return ((((unitCount + 12) * M2C_FIELD(M2C_FIELD(workHeader, void **, 4), u16 *, FS_STATE_TRANSFER_FACTOR_OFF)) + 41) & ~31) * 2;
    }
    return ((unitCount + 81) & ~31) * 2;
}

/* Return the wireless member bitmask published in shared RAM, or the 32768
 * MSG_COMM_MEMBER_MASK_FS_ERROR sentinel when the filesystem is not initialized.
 * NOTE (same execution): no byte-identical twin; fs_msg_comm_get_selected_member
 * also guards on fs_check_init but reads a different field. */
u16 MsgComm_GetMemberMask(void) {
    s32 fs_check_init();
    if (fs_check_init() != 0) {
        return MSG_COMM_MEMBER_MASK_FS_ERROR;
    }
    return *(u16 *)MSG_COMM_MEMBER_MASK_ADDR;
}

/* Return the message-comm member index cached in the FS work state (u16 at +188)
 * while the filesystem is in a DMA mode, or 0 when FS is uninitialized or the
 * +386 enable word is clear; MsgState_ProcessAction uses it to select a menu row.
 * NOTE (same execution): the init-check / mode-line invalidate / mode-read prelude
 * is the one shared with fs_check_mode and fs_check_msg_comm_mode; only the switch and the
 * returned field differ. */
u16 fs_msg_comm_get_selected_member(void) {
    u16 mode;
    void *state;
    void *workHeader;

    workHeader = fs_get_work_header();
    if (fs_check_init() != 0) {
        return 0U;
    }
    invalidate_dcache_range(M2C_FIELD(workHeader, void **, FS_WORK_MODE_PTR_OFF), 2);
    state = M2C_FIELD(workHeader, void **, FS_WORK_MODE_PTR_OFF);
    mode = M2C_FIELD(state, u16 *, 0);
    switch (mode) {
    case FS_MODE_DMA_A:
        invalidate_dcache_range(state + FS_STATE_XFER_ENABLE, 2);
        state = M2C_FIELD(workHeader, void **, FS_WORK_MODE_PTR_OFF);
        if (M2C_FIELD(state, u16 *, FS_STATE_XFER_ENABLE) == 0) {
            return 0U;
        }
        /* fall through */
    case FS_MODE_DMA_B:
    case FS_MODE_MSG_COMM:
        invalidate_dcache_range(state + FS_WORK_MSG_COMM_MEMBER_INDEX_OFF, 2);
        return M2C_FIELD(M2C_FIELD(workHeader, void **, FS_WORK_MODE_PTR_OFF), u16 *, FS_WORK_MSG_COMM_MEMBER_INDEX_OFF);
    default:
        return 0U;
    }
}

/* Compute the per-console u16 scan code: sum of the six MAC address bytes plus the
 * hardware tick word, times 7, reduced to the range 200..219. NOTE (same execution):
 * MsgComm_ComputeTransferValue mixes the same MAC sum and hardware seed with different
 * scale/modulus/base constants for the wireless transfer value. */
u16 MsgComm_ComputeScanValue(void) {
    u8 macBytes[8];
    u16 sum;
    s32 i;
    u16 value;

    copy_console_mac_address(macBytes);
    i = 0;
    sum = 0;
    do {
        sum += macBytes[i];
        i++;
    } while (i < MSG_COMM_SCAN_MAC_BYTES);
    value = sum + *(s32 *)MSG_COMM_HW_SEED_ADDR;
    value = value * MSG_COMM_SCAN_MULT;
    return (u16)(value % MSG_COMM_SCAN_MOD + MSG_COMM_SCAN_BASE);
}
