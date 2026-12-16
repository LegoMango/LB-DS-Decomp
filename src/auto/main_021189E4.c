/* 21 functions from 0x021189E4 to 0x02119704 (main), found by ds-decomp. */
#include "common.h"

void *fs_get_work_header(void);
s32 fs_queue_command();

extern s32 g_msg_word_id;
/* Compute the console-derived u16 stored at +8 of the wireless message transfer
 * request: sum of the six MAC address bytes plus the hardware tick word, times 13,
 * reduced to the range 30..39. NOTE (same execution): MsgComm_ComputeScanValue
 * mixes the same MAC sum and hardware seed with different scale/modulus/base
 * constants to form the per-console scan code. */
u16 MsgComm_ComputeTransferValue(void) {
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
    } while (i < MSG_COMM_TRANSFER_MAC_BYTES);
    value = sum + *(s32 *)MSG_COMM_HW_SEED_ADDR;
    value = value * MSG_COMM_TRANSFER_MULT;
    return (u16)(value % MSG_COMM_TRANSFER_MOD + MSG_COMM_TRANSFER_BASE);
}

/* Returns the next dialogue word id: on the first call it brings up the date-time
 * input, reads the RTC time into (seconds, minutes, hours) and seeds the counter
 * with (minutes << 8) + hours; every call then increments and returns it.
 * NOTE (same execution): compute_clock_seed also reads the clock through
 * date_time_input_read_time and repacks the same time words (its seed uses shifts
 * 12/6/0 instead of 8/0). */
u16 GetNextMsgWordId(void) {
    u32 timeWords[3];
    u32 nextId;

    if (g_msg_word_id == MSG_WORD_ID_UNSEEDED) {
        date_time_input_init();
        if (date_time_input_read_time(timeWords) == 0) {
            g_msg_word_id = (u16)(timeWords[2] + (timeWords[1] << MSG_WORD_ID_MINUTE_SHIFT));
        }
    }
    nextId = (u16)(g_msg_word_id + 1);
    g_msg_word_id = nextId;
    return (u16)nextId;
}

/* Forward a message-comm session-start request to fs_cmd0_submit, passing its work
 * buffer, completion callback and device through with a zero data word.
 * NOTE (same execution): no byte-identical twin; MsgComm_SubmitSessionStart is the
 * only caller, while the other fs_cmdN submitters here build their packets inline
 * instead of forwarding through a fixed-data-word wrapper. */
void fs_cmd0_submit_session_start(M2C_UNK workBuffer, M2C_UNK callback, M2C_UNK device) {
    M2C_UNK fs_cmd0_submit(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    fs_cmd0_submit(workBuffer, callback, device, 0);
}

/* Bring up the filesystem over a work buffer and queue a four-word command-0 packet
 * carrying the work header's scratch pointers, current packet pointer and data word.
 * NOTE (same execution): the register-callback / queue-command tail matches the other
 * op-coded FS submitters in this file (ops 1/2/7/8/9/11/13/15/16). */
s32 fs_cmd0_submit(M2C_UNK workBuffer, M2C_UNK callback, M2C_UNK device, s32 dataWord) {
    s32 initResult;
    s32 queueResult;
    u32 *workHeader;

    initResult = fs_init_default(workBuffer, device);
    if (initResult != 0) {
        return initResult;
    }
    fs_register_command_callback(FS_CMD0_OP, callback);
    workHeader = (u32 *)fs_get_work_header();
    queueResult = fs_queue_command(FS_CMD0_OP, 4, workHeader[0], workHeader[1], workHeader[4], dataWord);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

/* Require a message-comm FS mode, install the caller's completion callback for
 * op 1 and queue a zero-word command-1 (finalize) packet, mapping a zero queue
 * result to 2. MsgComm_SubmitFinalize uses this to submit the finalize request.
 * NOTE (same execution): shares the check/register/queue skeleton with
 * fs_cmd2_submit, fs_cmd9_submit, fs_cmd11_submit, func_02118efc and
 * func_02118d6c; only the prelude check and op code differ. */
s32 fs_cmd1_submit(M2C_UNK callback) {
    M2C_UNK fs_register_command_callback(M2C_UNK, M2C_UNK);
    s32 fs_check_msg_comm_mode();
    s32 modeStatus;
    s32 queueResult;

    modeStatus = fs_check_msg_comm_mode();
    if (modeStatus != 0) {
        return modeStatus;
    }
    fs_register_command_callback(FS_CMD1_OP, callback);
    queueResult = fs_queue_command(FS_CMD1_OP, 0);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

/* Require FS modes 1/2, install the caller's completion callback for op 2 and
 * queue a zero-word command-2 packet, mapping a zero queue result to 2; used by
 * MsgComm_EndSession to close a message-comm session.
 * NOTE (same execution): fs_cmd9_submit, func_02118efc, func_02118d6c and
 * fs_cmd1_submit share this check/register/queue skeleton; only the allowed
 * modes and op code differ. */
s32 fs_cmd2_submit(M2C_UNK callback) {
    s32 fs_check_mode(M2C_UNK, M2C_UNK);
    s32 modeResult;
    s32 queueResult;

    modeResult = fs_check_mode(1, 2);
    if (modeResult != 0) {
        return modeResult;
    }
    fs_register_command_callback(FS_CMD2_OP, callback);
    queueResult = fs_queue_command(FS_CMD2_OP, 0);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

/* Validates the FS mode and the 64-byte message-comm scan request, registers
 * the op-7 completion callback, cleans the descriptor (and its buffer when the
 * byte count is nonzero) and queues a one-word command-7 packet carrying the
 * descriptor pointer. Returns 6 for bad input and maps a zero queue result to 2.
 * NOTE (same execution): fs_cmd13_submit, fs_cmd14_submit, fs_cmd15_submit and
 * the other fs_queue_command-based submitters in this file share this
 * validate/register/queue skeleton; only the op code, allowed modes and limit
 * checks differ. */
s32 fs_cmd7_submit(s32 callback, void *desc) {
    s32 result;
    u16 modeFlag;

    result = fs_check_mode(1, 2);
    if (result != 0) {
        return result;
    }
    if (desc == NULL) {
        return 6;
    }
    if (*(u16 *)((u8 *)desc + MSG_COMM_SCAN_BUFFER_BYTES) != 0 && *(void **)desc == NULL) {
        return 6;
    }
    modeFlag = *(u16 *)((u8 *)desc + MSG_COMM_SCAN_MODE_FLAG);
    if ((*(u16 *)((u8 *)desc + MSG_COMM_SCAN_DATA_OFFSET) + (modeFlag != 0 ? MSG_COMM_SCAN_MODE2_OFFSET_ADJ : 0)) > MSG_COMM_SCAN_TRANSFER_LIMIT
     || (*(u16 *)((u8 *)desc + MSG_COMM_SCAN_DATA_SIZE) + (modeFlag != 0 ? MSG_COMM_SCAN_MODE2_SIZE_ADJ : 0)) > MSG_COMM_SCAN_TRANSFER_LIMIT) {
        return 6;
    }
    fs_cmd7_validate_desc(desc);
    fs_register_command_callback(7, callback);
    clean_dcache_range((s32)desc, 64);
    if (*(u16 *)((u8 *)desc + MSG_COMM_SCAN_BUFFER_BYTES) != 0) {
        clean_dcache_range(*(s32 *)desc, *(u16 *)((u8 *)desc + MSG_COMM_SCAN_BUFFER_BYTES));
    }
    result = fs_queue_command(7, 1, desc);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/* Validate the 64-byte message-comm scan-request descriptor queued by fs_cmd7:
 * the request buffer's byte count, the per-console scan code and the caller's extra
 * scan value must each lie within range. Returns 1 when every field passes, 0 otherwise.
 * NOTE (same execution): fs_cmd7_submit is the sole caller and applies the same limits
 * to the same descriptor built by MsgComm_RequestScan (+4/+24/+50 are
 * MSG_COMM_SCAN_BUFFER_BYTES/CODE/VALUE). */
s32 fs_cmd7_validate_desc(void *desc) {
    u16 scanValue;
    u16 scanCode;

    if ((u32)M2C_FIELD(desc, u16 *, MSG_COMM_SCAN_BUFFER_BYTES) > MSG_COMM_SCAN_BUFFER_BYTES_MAX) {
        return 0;
    }
    scanCode = M2C_FIELD(desc, u16 *, MSG_COMM_SCAN_CODE);
    if (((u32)scanCode < MSG_COMM_SCAN_CODE_MIN) || ((u32)scanCode > MSG_COMM_SCAN_CODE_MAX)) {
        return 0;
    }
    scanValue = M2C_FIELD(desc, u16 *, MSG_COMM_SCAN_VALUE);
    if (((u32)scanValue < MSG_COMM_SCAN_VALUE_MIN) || ((u32)scanValue > MSG_COMM_SCAN_VALUE_MAX)) {
        return 0;
    }
    return 1;
}

/* Queues FS command 8 (message-comm member notification): require modes 1/2,
 * clear the work header's notify mask and flag, install the completion callback
 * and send a one-word packet whose word selects the notification request. A zero
 * queue result is mapped to 2. NOTE (same execution): fs_cmd12_submit clears the
 * same notify words and shares this register/queue skeleton; fs_cmd13_submit and
 * fs_cmd15_submit share the register/queue tail. */
s32 fs_cmd8_submit(M2C_UNK callback, M2C_UNK notifyWord) {
    s32 modeStatus;
    s32 queueResult;
    void *work;

    modeStatus = fs_check_mode(1, 2);
    if (modeStatus != 0) {
        return modeStatus;
    }
    work = fs_get_work_header();
    M2C_FIELD(work, u16 *, FS_WORK_NOTIFY_FLAG_OFF) = 0;
    M2C_FIELD(work, s32 *, FS_WORK_NOTIFY_MASK_OFF) = 0;
    fs_register_command_callback(FS_CMD8_OP, callback);
    queueResult = fs_queue_command(FS_CMD8_OP, 1, notifyWord);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

/* Queue an FS command-8 member scan with the given completion callback: a thin
 * wrapper that submits the fixed member-notification word to fs_cmd8_submit and
 * discards the result. NOTE (same execution): array_vector2u8_pop_front,
 * file_io_lock_acquire, damage_spell_target_clear_variant and
 * mods_graphics_select_first_frame are the same argument-forwarding tail-call
 * thunk with a different callee. */
void msg_comm_submit_member_scan(M2C_UNK callback) {
    M2C_UNK fs_cmd8_submit(M2C_UNK, M2C_UNK);
    fs_cmd8_submit(callback, FS_CMD8_MEMBER_SCAN_NOTIFY_WORD);
}

s32 fs_cmd9_submit(M2C_UNK callback) {
    s32 modeStatus;
    s32 queueResult;

    /* Queues FS command 9 (message-comm finalize): require FS modes 1/7, install
     * the completion callback in op slot 9 and submit an empty command. A zero
     * queue result is mapped to 2. NOTE (same execution): fs_cmd2_submit and
     * func_02118efc (op 11) share this check/register/queue skeleton; only the
     * op code and allowed modes differ. */
    modeStatus = fs_check_mode(1, 7);
    if (modeStatus != 0) {
        return modeStatus;
    }
    fs_register_command_callback(9, callback);
    queueResult = fs_queue_command(9, 0);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

void msl_memcpy(void *, void *, int);
/* Validates the FS mode and the wireless-comm descriptor, registers the
 * completion callback, then builds and submits a 60-byte command-38 packet
 * carrying the request buffer, channel, byte count, word id and two copied
 * payload blocks.
 * NOTE (same execution): the other FS command submitters in this file share
 * this validate/register/build/submit skeleton; only the op code, packet
 * layout and limit checks differ. */
s32 fs_cmd38_submit(M2C_UNK callback, void *desc) {
    u8 packet[FSC38_PACKET_SIZE];
    s32 result;
    u16 commType;
    result = fs_check_mode(3, 2, 3, 5);
    if (result) return result;
    if (!desc) return 6;
    if (!M2C_FIELD(desc, s32 *, FSC38_DESC_BUFFER)) return 6;
    if (M2C_FIELD(desc, u16 *, FSC38_DESC_COUNT) > 1024U) return 6;
    if (M2C_FIELD(desc, u16 *, FSC38_DESC_PAYLOAD) > 32U) return 6;
    commType = M2C_FIELD(desc, u16 *, FSC38_DESC_TYPE);
    if (commType != 0 && commType != 1 && commType != 2 && commType != 3) return 6;
    if ((u16)(commType + 65534) <= 1U && M2C_FIELD(desc, u16 *, FSC38_DESC_EXTRA) > 32U) return 6;
    fs_register_command_callback(38, callback);
    *(u16 *)(packet) = 38;
    *(u16 *)(packet + 2) = M2C_FIELD(desc, u16 *, FSC38_DESC_CHAN);
    *(s32 *)(packet + 4) = M2C_FIELD(desc, s32 *, FSC38_DESC_BUFFER);
    *(u16 *)(packet + 8) = M2C_FIELD(desc, u16 *, FSC38_DESC_COUNT);
    *(u16 *)(packet + 10) = M2C_FIELD(desc, u16 *, FSC38_DESC_WORDID);
    msl_memcpy((u8 *)desc + 10, packet + 12, 6);
    *(u16 *)(packet + 18) = M2C_FIELD(desc, u16 *, FSC38_DESC_TYPE);
    *(u16 *)(packet + 54) = M2C_FIELD(desc, u16 *, FSC38_DESC_EXTRA);
    *(u16 *)(packet + 20) = M2C_FIELD(desc, u16 *, FSC38_DESC_PAYLOAD);
    msl_memcpy((u8 *)desc + 20, packet + 22, 32);
    result = fs_submit_command(packet, FSC38_PACKET_SIZE);
    if (!result) result = 2;
    return result;
}

/* Requires FS mode 5, registers the caller's op-11 completion callback and queues
 * a zero-word command-11 request, mapping a zero queue result to 2.
 * NOTE (same execution): fs_cmd2_submit, fs_cmd9_submit and the other
 * fs_queue_command-based submitters in this file share this mode-check / register /
 * queue skeleton; only the allowed mode and the op code differ. */
s32 fs_cmd11_submit(M2C_UNK callback) {
    s32 modeStatus;
    s32 queueResult;

    modeStatus = fs_check_mode(1, FS_MODE_CMD11_REQ);
    if (modeStatus != 0) {
        return modeStatus;
    }
    fs_register_command_callback(FS_CMD11_OP, callback);
    queueResult = fs_queue_command(FS_CMD11_OP, 0);
    if (queueResult == 0) {
        queueResult = MSG_COMM_SUBMIT_ACCEPTED;
    }
    return queueResult;
}

/* Validate the FS mode, clean the receive buffer, clear the work-header notify
 * words, register op 12's callback and submit a 40-byte scan-result packet.
 * NOTE (same execution): fs_cmd7_submit, fs_cmd13_submit, fs_cmd14_submit,
 * fs_cmd15_submit and fs_cmd38_submit share this validate/register/build/submit
 * skeleton; only the op code, allowed modes, packet layout and limit checks differ. */
s32 fs_cmd12_submit(s32 callback, u16 *buffer, void *desc, s32 dataWord, u16 flag) {
    void mem_fill_bytes(void *, s32, s32);
    void msl_memcpy(void *, void *, s32);
    s32 fs_submit_command(void *, s32);

    u8 packet[FSC12_PACKET_SIZE];
    s32 result;
    void *work;

    result = fs_check_mode(1, 2);
    if (result != 0) {
        return result;
    }
    if (buffer == NULL) {
        return 6;
    }
    clean_dcache_range((s32)buffer, (u32)(*buffer << 1));
    work = fs_get_work_header();
    *(u16 *)((u8 *)work + FS_WORK_NOTIFY_FLAG_OFF) = 0;
    *(s32 *)((u8 *)work + FS_WORK_NOTIFY_MASK_OFF) = 0;
    fs_register_command_callback(FS_CMD12_OP, callback);
    *(u16 *)&packet[FSC12_PKT_OP] = FS_CMD12_OP;
    *(u16 **)&packet[FSC12_PKT_BUFFER] = buffer;
    if (desc != NULL) {
        msl_memcpy(desc, &packet[FSC12_PKT_PAYLOAD], FSC12_PAYLOAD_SIZE);
    } else {
        mem_fill_bytes(&packet[FSC12_PKT_PAYLOAD], 0, FSC12_PAYLOAD_SIZE);
    }
    *(s32 *)&packet[FSC12_PKT_DATA] = dataWord;
    *(u16 *)&packet[FSC12_PKT_FLAG] = flag;
    result = fs_submit_command(&packet[0], FSC12_PACKET_SIZE);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/* Validate the FS mode and channel bit, register the completion callback in
 * op 13's table slot, and queue a one-word command-13 packet carrying
 * 1 << channelBit. Channel-based modes need a bit index that is enabled in the
 * work state; the other allowed modes require index 0.
 * NOTE (same execution): fs_cmd14_submit, fs_cmd15_submit and the other
 * fs_queue_command-based submitters in this file share this validate/register/
 * queue skeleton; only the op code, allowed modes and limit checks differ. */
s32 fs_cmd13_submit(s32 callback, u32 channelBit) {
    void *work;
    u32 bit;
    s32 cb;
    s32 result;
    u16 workMode;
    void *state;

    cb = callback;
    bit = channelBit;
    work = fs_get_work_header();
    result = fs_check_mode(5, 7, 9, 8, 10, 11);
    if (result != 0) {
        return result;
    }
    state = *(void **)((u8 *)work + 4);
    workMode = *(u16 *)state;
    if (workMode == 7 || workMode == 9) {
        if (bit < 1 || bit > 15) {
            return 6;
        }
        invalidate_dcache_range((u8 *)state + FS_STATE_XFER_ENABLE, 2);
        if (!(*(u16 *)((u8 *)*(void **)((u8 *)work + 4) + FS_STATE_XFER_ENABLE) & (1 << bit))) {
            return 7;
        }
    } else {
        if (bit != 0) {
            return 6;
        }
    }
    fs_register_command_callback(FS_CMD13_OP, cb);
    result = fs_queue_command(FS_CMD13_OP, 1, 1 << bit);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/*
 * Validates the current FS mode, alignment and size limits, then builds a
 * 64-byte command-14 packet (op code, user data, byte count, aux word, chunk
 * size and a 16-word payload) and queues it through the FS packet submitter.
 * Same execution as the other FS command submitters in this file: only the op
 * code, packet layout and limit checks differ. fs_cmd14_min_transfer_bytes/fs_cmd14_min_chunk_bytes
 * supply the minimum transfer and chunk sizes.
 */
s32 fs_cmd14_submit(M2C_UNK callback, s32 dataWord, s32 byteCount, s32 auxWord, u16 size, void *payload) {
    u8 packet[64];
    s32 result;
    void *state;
    u16 chunkBytes;

    state = M2C_FIELD(fs_get_work_header(), void **, 4);
    result = fs_check_mode(2, 7, 8);
    if (result) return result;
    invalidate_dcache_range(state + 392, 2);
    invalidate_dcache_range(state + 198, 2);
    if (M2C_FIELD(state, u16 *, 392) != 0 && M2C_FIELD(state, u16 *, 198) != 1) return 3;
    invalidate_dcache_range(state + 12, 4);
    if (M2C_FIELD(state, s32 *, 12) == 1) return 3;
    if (byteCount & 63) return 6;
    chunkBytes = size;
    if (chunkBytes & 31) return 6;
    invalidate_dcache_range(state + 156, 2);
    if (M2C_FIELD(state, u16 *, 156) == 0) {
        if (byteCount < fs_cmd14_min_transfer_bytes()) return 6;
        if ((s32)chunkBytes < fs_cmd14_min_chunk_bytes()) return 6;
    }
    fs_register_command_callback(14, callback);
    mem_fill_words(0, packet, 64);
    *(u16 *)packet = 14;
    *(s32 *)(packet + 4) = dataWord;
    *(u32 *)(packet + 8) = (u32)byteCount >> 1;
    *(s32 *)(packet + 12) = auxWord;
    *(s32 *)(packet + 16) = *(volatile u16 *)&size;
    mem_fill_words(0, packet + 20, 28);
    CopyWords(payload, packet + 48, 16);
    result = fs_submit_command(packet, 64);
    if (!result) result = 2;
    return result;
}

/* Build the 16-byte message-comm command-14 payload (sub-command 3, a repeated
 * u16 code in its two halfwords, zeros elsewhere) and submit it through
 * fs_cmd14_submit with the caller's callback, work buffers and transfer sizes.
 * NOTE (same execution): no byte-identical twin is known; the other FS submitters
 * in this file share the validate/build/queue tail but build different packets. */
void MsgComm_SubmitCmd14(M2C_UNK callback, M2C_UNK dataWord, M2C_UNK byteCount, M2C_UNK auxWord, u16 size, u16 code) {
    u32 payload[4];

    mem_fill_words(0, payload, 16);
    payload[0] = MSG_COMM_CMD14_SUBCOMMAND;
    *(u16 *)((u8 *)payload + 4) = code;
    *(u16 *)((u8 *)payload + 6) = code;
    fs_cmd14_submit(callback, dataWord, byteCount, auxWord, (s32)size, payload);
}

/* Validates the FS mode and the shared transfer state, then queues a 7-word
 * command-15 packet that starts a block transfer of byteCount bytes from buffer
 * and carries the caller's completion callback and data word.
 * NOTE (same execution): the other fs_queue_command-based FS submitters in this
 * file share this validate/build/queue skeleton; only the op code, allowed
 * modes and limit checks differ.
 */
s32 fs_cmd15_submit(s32 callback, s32 callbackData, s32 buffer, u32 byteCount, u16 flags, u16 channel, u16 enable) {
    M2C_UNK clean_dcache_range(s32, u32);
    s32 result;
    s32 queueResult;
    u16 canTransfer;
    void *state;

    canTransfer = 1;
    state = M2C_FIELD(fs_get_work_header(), void **, 4);
    result = fs_check_mode(2, FS_MODE_DMA_A, FS_MODE_DMA_B);
    if (result != 0) {
        return result;
    }
    invalidate_dcache_range(state + FS_STATE_XFER_FLAG, 2);
    if (M2C_FIELD(state, u16 *, FS_STATE_XFER_FLAG) == 0) {
        invalidate_dcache_range(state + FS_STATE_XFER_ENABLE, 2);
        canTransfer = M2C_FIELD(state, u16 *, FS_STATE_XFER_ENABLE);
        invalidate_dcache_range(state + FS_STATE_INVARIANT, 2);
    }
    if (buffer == 0) {
        return 6;
    }
    if (canTransfer == 0) {
        return 7;
    }
    invalidate_dcache_range(state + FS_STATE_LAST_BUFFER, 2);
    if (buffer == M2C_FIELD(state, s32 *, FS_STATE_LAST_BUFFER)) {
        return 6;
    }
    if (byteCount > FS_CMD15_MAX_BYTES) {
        return 6;
    }
    if (byteCount == 0) {
        return 6;
    }
    clean_dcache_range(buffer, byteCount);
    queueResult = fs_queue_command(FS_CMD15_OP, 7, buffer, byteCount, (s32) flags, (s32) channel, (s32) enable, callback, callbackData);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

/* Submit an FS command-16 transfer-status probe: require modes 2/DMA_A/DMA_B,
 * invalidate and check the shared transfer-status word (a zero status means no
 * transfer is pending), then install the completion callback and queue a
 * zero-word command-16 request, mapping a zero queue result to 2.
 * NOTE (same execution): the mode-check / status-word prelude is shared with
 * fs_cmd14_min_chunk_bytes and fs_cmd14_min_transfer_bytes; the register/queue
 * tail is shared with the other fs_queue_command-based FS submitters. */
s32 fs_cmd16_submit(M2C_UNK callback) {
    M2C_UNK invalidate_dcache_range(s32, M2C_UNK);
    s32 result;
    s32 queueResult;
    void *workHeader;

    workHeader = fs_get_work_header();
    result = fs_check_mode(2, FS_MODE_DMA_A, FS_MODE_DMA_B);
    if (result != 0) {
        return result;
    }
    invalidate_dcache_range(M2C_FIELD(workHeader, void **, FS_STATE_WORK_HEADER_OFF) + FS_STATE_TRANSFER_STATUS_OFF, 4);
    if (M2C_FIELD(M2C_FIELD(workHeader, void **, FS_STATE_WORK_HEADER_OFF), s32 *, FS_STATE_TRANSFER_STATUS_OFF) == 0) {
        return 3;
    }
    fs_register_command_callback(FS_CMD16_OP, callback);
    queueResult = fs_queue_command(FS_CMD16_OP, 0);
    if (queueResult == 0) {
        queueResult = 2;
    }
    return queueResult;
}

s32 msg_comm_open_stream(s32 arg0, u16 arg1, s32 arg2, u16 arg3, s32 arg4)
{
    M2C_UNK fs_register_slot_callback(u16, M2C_UNK, M2C_UNK);
    void func_02119b24(void);
    void stream_send_completion_callback(void);
    void stream_recv_slot_callback(void);
    u16 *state;
    s32 mode, ptr, result, status;
    s32 i;
    s32 initialized;
    s32 cb;
    initialized = 1;
    result=fs_check_mode(2,9,10);
    if(result)return result;
    if(arg0==0)return 6;
    if(arg1>=16)return 6;
    if(arg2==0)return 6;
    status=fs_get_notify_flag();
    if (!status) {
        initialized=fs_get_notify_mask();
        func_0211057c(0,arg0,2080);
        M2C_FIELD(arg0,u16 *,2056)=0;
        M2C_FIELD(arg0,u16 *,2058)=0;
        M2C_FIELD(arg0,u16 *,2060)=0;
        M2C_FIELD(arg0,u16 *,2064)=arg3;
        M2C_FIELD(arg0,u16 *,2070)=arg1;
        M2C_FIELD(arg0,u16 *,2062)=0;
        M2C_FIELD(arg0,u16 *,2072)=arg4!=0;
        M2C_FIELD(arg0,u16 *,2062)=(u16)(arg2|(1<<status));
        result=u32_popcount();
        M2C_FIELD(arg0,u16 *,2066)=result;
        M2C_FIELD(arg0,u16 *,2068)=arg3*result;
        if(M2C_FIELD(arg0,u16 *,2068)>508){
            M2C_FIELD(arg0,u16 *,2062)=0;
            return 6;
        }
        M2C_FIELD(arg0,u16 *,2068)+=4;
        M2C_FIELD(arg0,u16 *,2076)=1;
    }
    state=(u16 *)(arg0+2048);
    if (!status) {
        result=initialized|1;
        i=0;
        do {
            *(u16 *)(arg0+(i<<9))=state[7]&result;
            i++;
        } while(i<4);
        fs_register_slot_callback(arg1,(s32)func_02119b24,arg0);
        ptr=arg0;
        mode=0;
        cb=(s32)stream_send_completion_callback;
        while(mode<(state[12]==1?2:1)) {
            state[4]=(state[4]+1)&3;
            result=fs_cmd15_submit(cb,arg0,ptr,state[10],(u16)(state[7]&initialized),state[11],1);
            if(result==7){
                *(u16 *)(arg0+2048+(mode<<1))=65535;
                state[5]=(state[5]+1)&3;
            } else if(result!=0 && result!=2) {
                state[14]=5;
                return 1;
            }
            ptr+=512;
            mode++;
        }
    } else {
        state[5]=3;
        fs_register_slot_callback(arg1,(s32)stream_recv_slot_callback,arg0);
    }
    return 0;
}

/* Tear down a four-slot message-comm PacketStream: unregister its slot callback,
 * clear the channel mask and reset the stream state, returning 6 for a NULL stream
 * and 3 when no channel is active. NOTE (same execution): no byte-identical twin;
 * msg_comm_open_stream opens the same stream and writes these same +2062/+2070/+2076
 * control fields (channelMask/channelBit/state). */
s32 msg_comm_close_stream(void *stream) {
    M2C_UNK fs_register_slot_callback(u16, M2C_UNK, M2C_UNK);
    if (stream == NULL) {
        return 6;
    }
    if (M2C_FIELD(stream, u16 *, STREAM_CHANNEL_MASK_OFF) == 0) {
        return 3;
    }
    fs_register_slot_callback(M2C_FIELD(stream, u16 *, STREAM_CHANNEL_BIT_OFF), 0, 0);
    M2C_FIELD(stream, u16 *, STREAM_CHANNEL_MASK_OFF) = 0U;
    M2C_FIELD(stream, s16 *, STREAM_STATE_OFF) = 0;
    return 0;
}

