/* 25 functions from 0x02119704 to 0x0211A5CC (main), found by ds-decomp. */
#include "common.h"

extern s32 g_card_access_mode;

/* Flag byte at +5 of the shared-RAM card-ID block (CARD_ID_BLOCK_ADDR);
 * bit 0 is the CARD_ID_FLAG_ENABLED bit read by card_id_enabled_flag_get. */
typedef struct CardIdFlags {
    u8 pad[5];
    u8 enabled : 1;
} CardIdFlags;

s32 stream_pump(s32 stream, s32 sendBuffer, s32 recvBuffer) {
    u16 fs_get_notify_flag(void);
    s32 fs_get_notify_mask(void);
    void stream_send_completion_callback(s32);
    s32 fs_cmd15_submit(s32, s32, s32, u16, u16, u16, u32);
    M2C_UNK mi_cpu_copy16(s32, M2C_UNK *, u32);
    void stream_start_transfer(s32, s32);
    void stream_read_block(s32, u32, M2C_UNK);
    s32 notifyFlag, channelMask, result, slotReady, state, cmdStatus, slot, notifyTransfer;

    /* Advance the four-slot packet stream one step: finish a pending send, hand
     * a completed slot to recvBuffer, and queue sendBuffer for delivery. In the
     * default mode the ring is pumped directly; in notify mode a transfer is
     * prepared instead. NOTE (same execution): the default-mode send path has
     * the same execution as the send loop in msg_comm_open_stream, and mi_cpu_copy16
     * is MI_CpuCopy16, whose C form has the same execution as the SDK's
     * hand-written copy routine. */
    result = fs_check_mode(2, 9, 10);
    if (result)
        return result;
    if (!stream)
        return 6;
    if (!sendBuffer)
        return 6;
    if (!recvBuffer)
        return 6;
    notifyFlag = fs_get_notify_flag();
    if (!notifyFlag)
        channelMask = fs_get_notify_mask();
    state = M2C_FIELD(stream, u16 *, STREAM_STATE_OFF);
    if (state == STREAM_STATE_CLOSED)
        return 1;
    if (state != STREAM_STATE_ACTIVE && state != STREAM_STATE_PENDING)
        return 3;
    result = 5;
    if (!notifyFlag) {
        slotReady = 0;
        notifyTransfer = 0;
        if (state == STREAM_STATE_PENDING) {
            M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = STREAM_STATE_ACTIVE;
            slot = (M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF) + 3) & 3;
            cmdStatus = fs_cmd15_submit((s32)stream_send_completion_callback, stream, stream + (slot << 9), M2C_FIELD(stream, u16 *, STREAM_TOTAL_SIZE_OFF),
                                   (u16)(M2C_FIELD(stream, u16 *, STREAM_CHANNEL_MASK_OFF) & channelMask), M2C_FIELD(stream, u16 *, STREAM_CHANNEL_BIT_OFF), 1);
            if (cmdStatus == 7) {
                ((u16 *)(stream + slot * 2))[1024] = 65535;
                M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) = (M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) + 1) & 3;
            } else if (cmdStatus != 0 && cmdStatus != 2) {
                M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = result;
                return 1;
            }
        }
        if (M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) != M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF)) {
            slot = M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) << 9;
            *(u16 *)(stream + slot) |= 1;
            mi_cpu_copy16(stream + (M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) << 9), (M2C_UNK *)recvBuffer, 512);
            M2C_FIELD(stream, u16 *, STREAM_LAST_SIZE_OFF) = ((u16 *)(stream + M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) * 2))[1024];
            M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) = (M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) + 1) & 3;
            slotReady = 1;
            result = 0;
            if (!M2C_FIELD(stream, u16 *, STREAM_CONTINUOUS_OFF) && channelMask && *(u16 *)(stream + (M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF) << 9)) == 1)
                notifyTransfer = 1;
            else
                notifyTransfer = 0;
        }
        stream_start_transfer(stream, 0);
        if (slotReady) {
            stream_read_block(stream, 0, sendBuffer);
            if (!M2C_FIELD(stream, u16 *, STREAM_CONTINUOUS_OFF))
                stream_start_transfer(stream, notifyTransfer);
        }
    } else {
        slotReady = 0;
        if (state == STREAM_STATE_PENDING) {
            slotReady = 1;
            M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = STREAM_STATE_ACTIVE;
        } else if (M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) != M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF)) {
            slot = M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) << 9;
            if (!(*(u16 *)(stream + slot) & 1))
                *(u16 *)(stream + slot) |= 1;
            else {
                mi_cpu_copy16(stream + slot, (M2C_UNK *)recvBuffer, 512);
                slotReady = 1;
                result = 0;
                M2C_FIELD(stream, u16 *, STREAM_LAST_SIZE_OFF) = ((u16 *)(stream + M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) * 2))[1024];
                M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) = (M2C_FIELD(stream, u16 *, STREAM_SEND_SLOT_OFF) + 1) & 3;
            }
        }
        if (slotReady) {
            slot = stream + (M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) << 9);
            mi_cpu_copy16(sendBuffer, (M2C_UNK *)(slot + 32), M2C_FIELD(stream, u16 *, STREAM_BLOCK_SIZE_OFF));
            cmdStatus = fs_cmd15_submit((s32)stream_send_completion_callback, stream, slot + 32, M2C_FIELD(stream, u16 *, STREAM_BLOCK_SIZE_OFF), M2C_FIELD(stream, u16 *, STREAM_CHANNEL_MASK_OFF),
                                   M2C_FIELD(stream, u16 *, STREAM_CHANNEL_BIT_OFF), 1);
            M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) = (M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) + 1) & 3;
            if (cmdStatus != 2 && cmdStatus != 0) {
                M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = STREAM_STATE_CLOSED;
                result = 1;
            }
        }
    }
    return result;
}

/* FS command-15 completion callback for the default-mode stream send. Only the
 * two stream callbacks whose data word matches the packet are accepted: a
 * successful send records the ack size in the read slot's ack flag and advances
 * that slot, an abort rewinds the read slot and marks the stream pending, and
 * any other completion state closes the stream. No other function has this
 * execution; the ack bookkeeping mirrors stream_recv_slot_callback, which uses
 * the write slot instead of the read slot. */
void stream_send_completion_callback(s32 cmd) {
    void func_02119b24(s32);
    void stream_recv_slot_callback(s32);
    s32 fs_get_work_header(void);
    u16 fs_get_notify_flag(void);
    s32 work;
    s32 callback;
    s32 stream;
    u16 mode;
    u16 completion;
    u16 readSlot;
    u16 *ack;

    work = fs_get_work_header() + M2C_FIELD(cmd, u16 *, FS_CMD_WORK_INDEX_OFF) * 4;
    callback = M2C_FIELD(work, s32 *, FS_WORK_CALLBACK_OFF);
    stream = M2C_FIELD(work, s32 *, FS_WORK_CALLBACK_DATA_OFF);
    if (callback != (s32)func_02119b24 && callback != (s32)stream_recv_slot_callback) {
        return;
    }
    if (stream == 0) {
        return;
    }
    if (stream != M2C_FIELD(cmd, s32 *, FS_CMD_CTX_CHECK_OFF)) {
        return;
    }
    mode = fs_get_notify_flag();
    completion = M2C_FIELD(cmd, u16 *, FS_CMD_STATE_OFF);
    if (completion == FS_CMD_STATE_OK) {
        if (mode != 0) {
            return;
        }
        ack = (u16 *)(stream + M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) * 2);
        ack[1024] = (u16)(M2C_FIELD(cmd, u16 *, FS_CMD_ACK_SIZE_OFF) >> 1);
        M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) = (M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) + 1) & 3;
        return;
    }
    if (completion == FS_CMD_STATE_ABORTED) {
        if (mode != 0) {
            readSlot = M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF);
            readSlot = (readSlot + 3) & 3;
            M2C_FIELD(stream, u16 *, STREAM_READ_SLOT_OFF) = readSlot;
        }
        M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = STREAM_STATE_PENDING;
        return;
    }
    M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = STREAM_STATE_CLOSED;
}

/* Same execution as the target: MWCC DS/2.0/sp2p2 materializes the mask's
 * literal 1 as `add r6,r2,#1` (or rematerializes it after the call as
 * `mov r2,#1`) instead of the target's `mov r6,#1` before the call. */
void func_02119b24(s32 arg0) {
 void stream_read_block(s32,u32,M2C_UNK); void func_02119e10(s32,s32); M2C_UNK func_0210faa8(void); M2C_UNK func_0210fabc(M2C_UNK);
 int p = M2C_FIELD(arg0,s32*,28);
 u16 state2; u16 bit; u32 one; M2C_UNK saved; u16 idx; u32 mask; u32 off;
 if(p == 0) return;
 state2 = M2C_FIELD(arg0,u16*,2);
 if(state2) goto error;
 one = state2 + 1;
 switch(M2C_FIELD(arg0,u16*,4)){
 case 21: stream_read_block(p,M2C_FIELD(arg0,u16*,18),M2C_FIELD(arg0,s32*,12)); func_02119e10(p,0); return;
 case 7: func_02119e10(p,0); return;
 case 9: case 26: break;
 case 25: return;
 default: return;
 }
 bit = M2C_FIELD(arg0,u16*,18);
 saved = func_0210faa8();
 idx = M2C_FIELD(p,u16*,2056);
 mask = ~((u32)one << bit);
 off = (u32)idx << 9;
 *(u16*)(p+off) &= mask;
 if(M2C_FIELD(p,u16*,2072)==1){ idx=(idx+1)&3; off=(u32)idx<<9; *(u16*)(p+off) &= mask; }
 func_0210fabc(saved);
 func_02119e10(p,0);
 if(M2C_FIELD(p,u16*,2072)!=1) return;
 func_02119e10(p,0);
 return;
 error: M2C_FIELD(p,u16*,2076)=5;
}

/* Completion callback registered for the alternate (non-default) mode of a four-slot
 * packet stream. On a successful stream-block completion it copies the received
 * block into the stream's current write slot, stores the word count in that slot's
 * ack flag and advances the write slot; any other completion state closes the stream.
 * The ack-flag bookkeeping mirrors stream_send_completion_callback's success branch, which uses the
 * read slot instead. mi_cpu_copy16 is MI_CpuCopy16 (a hand-written SDK copy loop),
 * so its call here has the same execution as the other MI_CpuCopy16 call sites. */
void stream_recv_slot_callback(s32 cmd) {
    M2C_UNK mi_cpu_copy16(s32, M2C_UNK *, u32);
    u16 fs_get_notify_flag(void);
    s32 stream;
    u16 count;
    u16 blockFlags;
    u16 *src;
    u16 channel;
    u16 kind;
    u16 *ack;

    stream = M2C_FIELD(cmd, s32 *, FS_CMD_STREAM_OFF);
    if (stream == 0) {
        return;
    }
    if (M2C_FIELD(cmd, u16 *, FS_CMD_STATE_OFF) == 0) {
        kind = M2C_FIELD(cmd, u16 *, FS_CMD_KIND_OFF);
        switch (kind) {
        case 21:
            break;
        case 7:
        case 9:
        case 25:
        case 26:
        default:
            return;
        }
        src = M2C_FIELD(cmd, u16 **, FS_CMD_BUFFER_OFF);
        count = M2C_FIELD(cmd, u16 *, FS_CMD_SIZE_OFF);
        blockFlags = *src;
        channel = fs_get_notify_flag();
        if (count != M2C_FIELD(stream, u16 *, STREAM_TOTAL_SIZE_OFF)) {
            if (count > 512) {
                count = 512;
            }
        }
        if (count < 4) {
            return;
        }
        if ((blockFlags & (1 << channel)) == 0) {
            return;
        }
        mi_cpu_copy16((s32)src, (M2C_UNK *)(stream + (M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF) << 9)), count);
        ack = (u16 *)(stream + M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF) * 2);
        ack[1024] = (u16)(M2C_FIELD(cmd, u16 *, FS_CMD_ACK_SIZE_OFF) >> 1);
        M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF) = (M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF) + 1) & 3;
        return;
    }
    M2C_FIELD(stream, u16 *, STREAM_STATE_OFF) = STREAM_STATE_CLOSED;
}

/* Read one completed channel block out of a four-slot packet stream into dst
 * (or zero it when dst is NULL): require an active channel and a slot that has
 * been fully received, falling through to the next slot only in continuous
 * mode, then copy/clear blockSize bytes at the channel's sub-block and mark the
 * block delivered (clear its queued flag, set its delivered mask) under IRQ off.
 * NOTE (same execution): no byte-identical sibling; stream_recv_slot_callback
 * shares the flag/mask bookkeeping but fills the write slot instead of reading it. */
void stream_read_block(s32 stream, u32 channel, M2C_UNK dst) {
    M2C_UNK fs_irq_disable(void);
    M2C_UNK fs_irq_restore(M2C_UNK);
    M2C_UNK u16_array_fill(s32, s32, s32);
    M2C_UNK mi_cpu_copy16(s32, M2C_UNK *, u32);
    StreamSlot *slots = (StreamSlot *)stream;
    u16 mask = 1 << channel;
    u32 idx;
    s32 data;
    M2C_UNK saved;

    if ((M2C_FIELD(stream, u16 *, STREAM_CHANNEL_MASK_OFF) & mask) == 0) {
        return;
    }
    idx = M2C_FIELD(stream, u16 *, STREAM_WRITE_SLOT_OFF);
    if ((slots[idx].flags & mask) == 0) {
        if (M2C_FIELD(stream, u16 *, STREAM_CONTINUOUS_OFF) != 1) {
            return;
        }
        idx = (idx + 1) & 3;
        if ((slots[idx].flags & mask) == 0) {
            return;
        }
    }
    data = stream_channel_data_ptr(stream, M2C_FIELD(stream, u16 *, STREAM_CHANNEL_MASK_OFF), (s32)((u16 *)stream + idx * 256 + 2), channel);
    if (dst != 0) {
        mi_cpu_copy16(dst, (M2C_UNK *)data, M2C_FIELD(stream, u16 *, STREAM_BLOCK_SIZE_OFF));
    } else {
        u16_array_fill(0, data, M2C_FIELD(stream, u16 *, STREAM_BLOCK_SIZE_OFF));
    }
    saved = fs_irq_disable();
    slots[idx].flags &= ~mask;
    slots[idx].mask |= mask;
    fs_irq_restore(saved);
}

/* Start a transfer on the stream's free write slot: clear the next slot,
 * seed the slot flags from the active channel mask, advance the ring and submit
 * the request through the FS queue. If a slot is still pending, only restore
 * the IRQ state. No same-execution siblings were found for this routine. */
void stream_start_transfer(s32 stream, s32 notify) {
    M2C_UNK fs_irq_disable(void);
    M2C_UNK fs_irq_restore(M2C_UNK);
    M2C_UNK fs_get_notify_mask(void);
    M2C_UNK u16_array_fill(s32, s32, s32);
    s32 fs_cmd15_submit(M2C_UNK, s32, s32, u16, u16, u16, u32);
    s32 irqCookie, nextSlot, writeSlot, chanMask, prepSlot, status;
    irqCookie = fs_irq_disable();
    writeSlot = *(u16 *)((u8 *)stream + STREAM_WRITE_SLOT_OFF);
    if (*(u16 *)((u8 *)stream + ((u32)writeSlot << 9)) == 0) {
        chanMask = fs_get_notify_mask();
        writeSlot = *(u16 *)((u8 *)stream + STREAM_WRITE_SLOT_OFF);
        nextSlot = (writeSlot + 1) & 3;
        prepSlot = (*(u16 *)((u8 *)stream + STREAM_CONTINUOUS_OFF) == 1) ? (nextSlot + 1) & 3 : nextSlot;
        u16_array_fill(0, (s32)((u8 *)stream + ((u32)prepSlot << 9)), 512);
        *(u16 *)((u8 *)stream + prepSlot * 512) = *(u16 *)((u8 *)stream + STREAM_CHANNEL_MASK_OFF) & (chanMask | 1);
        *(u16 *)((u8 *)stream + STREAM_WRITE_SLOT_OFF) = nextSlot;
        *(u16 *)((u8 *)stream + writeSlot * 512) = *(u16 *)((u8 *)stream + STREAM_CHANNEL_MASK_OFF);
        if (notify == 1)
            *(u16 *)((u8 *)stream + writeSlot * 512) &= ~1;
        fs_irq_restore(irqCookie);
        status = fs_cmd15_submit((M2C_UNK)stream_send_completion_callback, (s32)stream, (s32)((u8 *)stream + ((u32)writeSlot << 9)), *(u16 *)((u8 *)stream + STREAM_TOTAL_SIZE_OFF),
                            *(u16 *)((u8 *)stream + STREAM_CHANNEL_MASK_OFF) & chanMask, *(u16 *)((u8 *)stream + STREAM_CHANNEL_BIT_OFF), 1);
        if (status == 7) {
            *(u16 *)((u8 *)stream + STREAM_ACK_FLAGS_OFF + ((u32)writeSlot << 1)) = 65535;
            *(u16 *)((u8 *)stream + STREAM_READ_SLOT_OFF) = (*(u16 *)((u8 *)stream + STREAM_READ_SLOT_OFF) + 1) & 3;
        } else if (status != 0 && status != 2)
            *(u16 *)((u8 *)stream + STREAM_STATE_OFF) = STREAM_STATE_CLOSED;
    } else
        fs_irq_restore(irqCookie);
}

/* Return the pointer to one channel's sub-block in a received stream block, or 0
 * when the stream or block is absent or either header word lacks that channel bit.
 * stream_channel_data_ptr places the sub-block after the two-word header using the
 * stream's block size and the number of lower channels set in the flags word.
 * NOTE (same execution): no byte-identical whole-function twin; stream_read_block
 * makes the same channel-bit/slot validation but copies/clears data instead of
 * returning a pointer. */
s32 stream_receive_channel_ptr(PacketStream *stream, u16 *block, s32 channel) {
    u16 flags = M2C_FIELD(block, u16 *, STREAM_BLOCK_FLAGS_OFF);
    u16 delivered = M2C_FIELD(block, u16 *, STREAM_BLOCK_DELIVERED_OFF);
    u32 channelBit = 1 << channel;

    if (stream == 0)
        return 0;
    if (block == NULL)
        return 0;
    if ((flags & channelBit) == 0)
        return 0;
    if ((delivered & channelBit) == 0)
        return 0;

    return stream_channel_data_ptr((s32)stream, flags, (u8 *)block + STREAM_BLOCK_DATA_OFF, channel);
}

/* Return the byte pointer to one channel's sub-block inside a received stream
 * block: advance blockData by blockSize bytes for every lower channel whose bit
 * is set in flags (the sub-blocks are packed in ascending channel order).
 * NOTE (same execution): stream_receive_channel_ptr validates the channel bits
 * and the two-word block header before calling this helper; there is no
 * byte-identical twin, but stream_read_block performs the same channel-bit test
 * with copy/clear bookkeeping instead of computing a data pointer. */
s32 stream_channel_data_ptr(PacketStream *stream, s32 flags, s32 blockData, s32 channel) {
    s32 u32_popcount(s32);
    return (M2C_FIELD(stream, u16 *, STREAM_BLOCK_SIZE_OFF) * u32_popcount(flags & ((1 << channel) - 1))) + blockData;
}

/* Open the message-comm send stream on the given channel with every member's
 * channel bit set, a two-byte per-member block and continuous (two-slot)
 * delivery. No byte-identical sibling; the receive side calls
 * msg_comm_open_stream directly with its own mask, block size and flags. */
void msg_comm_start_send_stream(M2C_UNK stream, M2C_UNK channel) {
    M2C_UNK msg_comm_open_stream(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    msg_comm_open_stream(stream, channel, MSG_COMM_ALL_MEMBERS, MSG_COMM_SEND_BLOCK_SIZE, MSG_COMM_SEND_CONTINUOUS);
}

/* Tail-call thunk: forwards the incoming send-stream pointer (r0) unchanged to
 * msg_comm_close_stream, which tears the stream down (0 = ok, 3 = no slot,
 * 6 = NULL). SAME EXECUTION: the body is a single parameterless tail call, so it
 * runs identically to a direct msg_comm_close_stream call; catalog_object_resolve
 * (main_020016AC.c) and fx_sub (main_0200E500.c) use the same ldr r12 / bx r12
 * thunk shape. */
void msg_comm_close_stream_thunk(M2C_UNK stream) {
    M2C_UNK msg_comm_close_stream();
    msg_comm_close_stream();
}

/* Submit an FS command-20 (wireless message-comm scan request/result) packet:
 * require the message-comm FS mode, a comm type no greater than FS_CMD20_MAX_TYPE
 * and, for nonzero types, a nonempty request buffer; clean that buffer's DCache
 * lines, install the completion callback in op slot 20 and queue the two-word
 * command (comm type, buffer pointer). A zero queue result is reported as 2.
 * NOTE (same execution): the other fs_queue_command-based FS submitters
 * (fs_cmd15_submit, fs_cmd13_submit, fs_cmd24_submit and the ops 0/1/2/7/8/9/11/16/33
 * submitters) share this validate/register/queue skeleton; only the op code,
 * allowed modes, argument checks and word count differ. */
s32 fs_cmd20_submit(M2C_UNK callback, u32 commType, s32 buffer) {
    M2C_UNK clean_dcache_range(s32, M2C_UNK);
    s32 fs_check_msg_comm_mode();
    s32 modeResult;
    s32 result;

    modeResult = fs_check_msg_comm_mode();
    if (modeResult != 0) {
        return modeResult;
    }
    if (commType > FS_CMD20_MAX_TYPE) {
        return 6;
    }
    if (commType != 0) {
        if (buffer == 0) {
            return 6;
        }
        clean_dcache_range(buffer, FS_CMD20_BUFFER_BYTES);
        goto block_8;
    }
block_8:
    fs_register_command_callback(FS_CMD20_OP, callback);
    result = fs_queue_command(FS_CMD20_OP, FS_CMD20_SUBCMD, commType, buffer);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/* Validate the FS mode, stage up to FS_CMD24_MAX_BYTES of the caller's data in
 * s_fs_cmd24_buffer (via mi_cpu_copy16 / MI_CpuCopy16), clean its DCache lines
 * and queue command 24 with the callback, data word, word id and byte parameter;
 * a zero queue result is reported as 2.
 * NOTE (same execution): the other fs_queue_command-based FS submitters
 * (fs_cmd15_submit, fs_cmd13_submit and the ops 0/1/2/7/8/9/11/16/33
 * submitters) share this validate/register/queue skeleton; only the op code,
 * allowed modes, staging buffer and limit checks differ. */
s32 fs_cmd24_submit(M2C_UNK callback, s32 src, u32 byteCount, s32 dataWord, u16 wordId, u8 byteParam) {
    M2C_UNK mi_cpu_copy16(s32, M2C_UNK *, u32);
    extern M2C_UNK s_fs_cmd24_buffer;
    s32 modeResult;
    s32 result;

    modeResult = fs_check_mode(2, 7, 9);
    if (modeResult != 0) {
        return modeResult;
    }
    if (src == 0) {
        return 6;
    }
    if (byteCount > FS_CMD24_MAX_BYTES) {
        return 6;
    }
    mi_cpu_copy16(src, &s_fs_cmd24_buffer, byteCount);
    clean_dcache_range(&s_fs_cmd24_buffer, byteCount);
    fs_register_command_callback(FS_CMD24_OP, callback);
    result = fs_queue_command(FS_CMD24_OP, FS_CMD24_SUBCMD, &s_fs_cmd24_buffer, byteCount, dataWord, (s32)wordId, (s32)byteParam);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/* Submit an FS command-30 (message-comm member probe) packet: require FS mode 2,
 * install the caller's completion callback in op slot 30, then submit the
 * five-word (10-byte) packet whose first word is the opcode and whose remaining
 * words are the caller's parameters. A zero submit result is reported as 2.
 * NOTE (same execution): fs_cmd12_submit, fs_cmd13_submit, fs_cmd15_submit,
 * fs_cmd24_submit and fs_cmd38_submit share this validate/register/build/submit
 * skeleton; only the op code, allowed modes, packet layout and checks differ. */
s32 fs_cmd30_submit(M2C_UNK callback, s16 param1, s16 param2, s16 param3, u16 param4) {
    s32 fs_submit_command(s16 *, M2C_UNK);
    M2C_UNK fs_get_work_header();
    s16 packet[5];
    s32 status;
    s32 result;

    fs_get_work_header();
    status = fs_check_mode(1, 2);
    if (status != 0) {
        return status;
    }
    fs_register_command_callback(FS_CMD30_OP, callback);
    packet[0] = FS_CMD30_OP;
    packet[1] = param1;
    packet[2] = param2;
    packet[3] = param3;
    packet[4] = param4;
    result = fs_submit_command(packet, 10);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/* Require FS mode 7 or FS_MODE_DMA_A, install the caller's completion callback in
 * op slot 33 and queue a one-word command-33 packet carrying the caller's data
 * word; a zero queue result is reported as 2. SetMsgMode uses this to arm the
 * deferred msg_mark_flag_seen callback. NOTE (same execution): the
 * fs_cmd20_submit/fs_cmd24_submit/fs_cmd30_submit validate/register/queue
 * skeleton is byte-identical apart from op code, allowed modes and packet words. */
s32 fs_cmd33_submit(M2C_UNK callback, M2C_UNK dataWord) {
    M2C_UNK fs_register_command_callback(M2C_UNK, M2C_UNK);
    s32 fs_queue_command(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 fs_check_mode(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 modeResult;
    s32 result;

    modeResult = fs_check_mode(2, 7, FS_MODE_DMA_A);
    if (modeResult != 0) {
        return modeResult;
    }
    fs_register_command_callback(FS_CMD33_OP, callback);
    result = fs_queue_command(FS_CMD33_OP, FS_CMD33_SUBCMD, dataWord);
    if (result == 0) {
        result = 2;
    }
    return result;
}

/* Zeroes the first word of the card-lock scratch and stores a freshly allocated
   lock id at +CARD_LOCK_ID_OFF of g_card_access_mode so the card/FS service can
   take the shared lock. NOTE (same execution): the alloc_lock_id assignment is
   shared with the file-I/O and overlay-load lock initializers, and the MI_CpuSet
   word fill has the same execution as the zero_*_words wrappers; no whole-function
   twin is known. */
void init_card_lock_static_globals(void) {
    void CpuSet(const void *, void *, u32);
    s32 alloc_lock_id(void);
    extern u32 g_card_lock_scratch[7];
    u32 zeroWord;

    zeroWord = 0;
    CpuSet(&zeroWord, g_card_lock_scratch, CPU_SET_FILL_WORD_ONE);
    M2C_FIELD(&g_card_access_mode, s16 *, CARD_LOCK_ID_OFF) = alloc_lock_id();
}

/* Return 1 only when the inserted card's identity/firmware block validates
 * against the ROM header and the CARD_ID_FLAG_ENABLED bit is clear; else 0. */
s32 card_firmware_is_valid(void) {
    s32 card_id_enabled_flag_get();
    s32 card_firmware_validate();
    if ((card_firmware_validate() != 0) && (card_id_enabled_flag_get() == 0)) {
        return 1;
    }
    return 0;
}

/* Read CARD_ID_FLAG_ENABLED (bit 0 of byte +5) from the shared-RAM card-ID
 * block; a set flag means the card must not be trusted. The enabled-bit test
 * inlined in card_firmware_validate has the same execution as this read. */
s32 card_id_enabled_flag_get(void) {
    CardIdFlags *flags = (CardIdFlags *)CARD_ID_BLOCK_ADDR;
    return flags->enabled;
}

void exmem_rom_settings_save(void *);
void exmem_rom_settings_restore(void *);
void card_lock_acquire_wait(s32, s32 *);
void card_lock_release(s32, s32 *);
s32 card_firmware_validate(void) {
    /* Check the saved card-identity block in shared RAM against the inserted
     * game card's header. A mismatch latches the sticky failure bit in byte +5
     * and returns 0. The card-lock/EXMEMCNT helpers bracket the header reads;
     * that pairing has the same execution as the calls in func_0211a5cc. */
    s32 lockState[2];
    s32 exmemState[2];
    volatile u16 *fw = (u16 *)CARD_ID_BLOCK_ADDR;
    volatile u8 *rom = (u8 *)CARD_ROM_BASE;
    u8 unitCode;
    s32 ok = 1;
    if (fw[0] == CARD_ID_INVALID)
        return 0;
    if ((((u32) * ((volatile u8 *)fw + 5) << 30) >> 31) == 1)
        return 0;
    card_lock_acquire_wait(*(u16 *)((u8 *)&g_card_access_mode + 6), lockState);
    exmem_rom_settings_save(exmemState);
    unitCode = rom[CARD_ROM_UNIT_OFF];
    if (unitCode == CARD_UNIT_CODE_DSI && *fw != *(u16 *)(rom + CARD_ROM_CHECK_OFF))
        goto bad;
    if (unitCode != CARD_UNIT_CODE_DSI && *fw != *(u16 *)CARD_ROM_ALT_CHECK_ADDR)
        goto bad;
    if (*(u32 *)((u8 *)fw + 8) != *(u32 *)(rom + CARD_ROM_CODE_OFF) && (((u32) * ((volatile u8 *)fw + 5) << 31) >> 31) != 0)
        goto bad;
    goto end;
bad:
    ok = 0;
    *((volatile u8 *)fw + 5) |= CARD_ID_FLAG_FAILED;
end:
    exmem_rom_settings_restore(exmemState);
    card_lock_release(*(u16 *)((u8 *)&g_card_access_mode + 6), lockState);
    return ok;
}

/* Save EXMEMCNT's GBA-slot ROM access timing (bits 2-3) and prefetch-enable bit
 * (bit 4) into state[0]/state[1] as bit-0 values, then force the slowest ROM
 * access and clear prefetch while the game-card header is read.  The paired
 * exmem_rom_settings_restore writes both fields back; no function has the same execution. */
void exmem_rom_settings_save(void *state) {
    M2C_FIELD(state, s32 *, 0) = (s32)((s32)(*(u16 *)REG_EXMEMCNT & EXMEMCNT_ROM_ACCESS_MASK) >> 2);
    M2C_FIELD(state, s32 *, 4) = (s32)((s32)(*(u16 *)REG_EXMEMCNT & EXMEMCNT_ROM_PREFETCH) >> 4);
    *(u16 *)REG_EXMEMCNT = (*(u16 *)REG_EXMEMCNT & ~EXMEMCNT_ROM_ACCESS_MASK) | EXMEMCNT_ROM_ACCESS_MASK;
    *(u16 *)REG_EXMEMCNT &= ~EXMEMCNT_ROM_PREFETCH;
}

/* Restores EXMEMCNT's GBA-slot ROM timing (bits 2-3) and prefetch-enable bit
 * (bit 4) from state[0]/state[1], which exmem_rom_settings_save captured as
 * bit-0 values before forcing the slowest access.  NOTE (same execution): no
 * other function writes these two fields back from a saved state. */
void exmem_rom_settings_restore(void *state) {
    u16 *exmemCnt = (u16 *)REG_EXMEMCNT;
    *exmemCnt = (*(s32 *)((u8 *)state + 0) << 2) | (*exmemCnt & ~EXMEMCNT_ROM_ACCESS_MASK);
    *exmemCnt = (*(s32 *)((u8 *)state + 4) << 4) | (*exmemCnt & ~EXMEMCNT_ROM_PREFETCH);
}

/* Take the shared FS/card lock before the caller reads the game-card header.
 * With IRQs masked, save the IRQ cookie in state[1]; if another FS subsystem
 * already owns the lock (its 16-bit owner word carries an allocated lock id,
 * bit 64), leave state[0] nonzero and return without taking it.  Otherwise
 * try to acquire the lock for this module's lockId, yielding with WaitByLoop
 * and retrying while it is busy; state[0] stays zero once it is ours.  The
 * paired helper card_lock_release uses both words to undo exactly this setup.
 * NOTE (same execution): no byte-identical sibling was found; this is the only
 * FS lock wrapper that spins with WaitByLoop and hands its IRQ/lock state back
 * to the caller. */
void card_lock_acquire_wait(s32 lockId, s32 *lockState) {
    s32 fs_irq_lock_read_owner(void *);
    s32 card_lock_acquire_attempt(s32);
    s32 fs_irq_disable(void);
    M2C_UNK fs_irq_restore(s32);
    M2C_UNK WaitByLoop(M2C_UNK);

    /* Acquire the card-access IRQ lock for lockId before a card/firmware read.
     * Each pass masks IRQs (old state saved in lockState[1]), records whether
     * the lock already has an allocated owner in lockState[0], and tries the
     * atomic acquire; on failure it restores IRQs and yields before retrying.
     * The paired restore call skips the release when lockState[0] is nonzero.
     * NOTE (same execution): card_lock_acquire_attempt has the same execution as
     * card_lock_release_attempt, which calls fs_irq_lock_release in place of fs_irq_lock_acquire. */
    while (1) {
        lockState[1] = fs_irq_disable();
        lockState[0] = fs_irq_lock_read_owner((void *)FS_CARD_LOCK_ADDR) & FS_LOCK_OWNER_ALLOCATED;
        if (lockState[0] != 0) {
            break;
        }
        if (card_lock_acquire_attempt(lockId) == 0) {
            break;
        }
        fs_irq_restore(lockState[1]);
        WaitByLoop(1);
    }
}

void card_lock_release(s32 lockId, s32 *lockState) {
    void card_lock_release_attempt_thunk(s32);
    M2C_UNK fs_irq_restore(s32);

    /* Release the card lock only when this caller actually took it (cookie +0
     * clear), then restore the CPSR saved by fs_irq_disable in cookie +1.
     * NOTE (same execution): card_lock_release_attempt_thunk is a tail-call thunk
     * to card_lock_release_attempt (fs_irq_lock_release), and the same cookie pair brackets
     * the card-header reads in card_firmware_validate and func_0211a5cc. */
    if (lockState[CARD_LOCK_COOKIE_PREOWNED] == 0) {
        card_lock_release_attempt_thunk(lockId);
    }
    fs_irq_restore(lockState[CARD_LOCK_COOKIE_IRQ_STATE]);
}

void card_fs_ipc_send_and_wait(M2C_UNK commandWord) {
    M2C_UNK WaitByLoop(M2C_UNK);
    s32 ipc_fifo_send_message(M2C_UNK, M2C_UNK, M2C_UNK);

    /* Post a command word on the card/FS IPC channel, yielding with WaitByLoop
     * and retrying until the FIFO accepts the send. NOTE (same execution):
     * ipc_send_channel14_wait uses this identical send-and-retry skeleton on channel 14
     * with a configurable delay, and gfx_engine_ipc_send_and_wait uses the same
     * retry skeleton on channel 8. */
    if (ipc_fifo_send_message(IPC_CHANNEL_CARD_FS, commandWord, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(1);
    } while (ipc_fifo_send_message(IPC_CHANNEL_CARD_FS, commandWord, 0) != 0);
}

/* Publish the card access mode and, when the card firmware did not validate
 * cleanly, rewrite the CP15 data-access permission bits for that mode: clear
 * regions 12-15, then select region 12 for a nonzero mode or regions 12 and 14
 * for mode 0. IRQs stay disabled across the store and permission update.
 * No same-execution twin: card_fs_service_init is its only caller. */
M2C_UNK card_access_mode_publish(M2C_UNK mode) {
    M2C_UNK cp15_set_data_access_perms(s32, s32);
    M2C_UNK fs_irq_disable(void);
    M2C_UNK fs_irq_restore(M2C_UNK);
    s32 card_firmware_is_valid(void);
    extern s32 g_card_access_mode;
    M2C_UNK irqState;

    irqState = fs_irq_disable();
    g_card_access_mode = (s32)mode;
    if (card_firmware_is_valid() == 0) {
        cp15_set_data_access_perms(CARD_ACCESS_PERM_CLEAR_MASK,
                                   ((s32)mode != 0) ? CARD_ACCESS_PERM_MODE_SET : CARD_ACCESS_PERM_MODE_CLEAR);
    }
    fs_irq_restore(irqState);
}

/* One-time bring-up of the ARM9 card/FS service: guard the init, reset the card
 * lock scratch and command-done flag, start the IPC FIFO, wait for channel 13 to
 * become enabled, install a temporary handshake callback while the card ID and
 * firmware are validated, swap in the permanent command callback, start the card
 * file-sublist worker, install the channel-17 ack callback and publish the card
 * access mode.
 * NOTE (same execution): this is the same guard -> guard-set -> ipc_fifo_init ->
 * wait-for-channel -> install-handler skeleton as gfx_engine_ipc_init (gfx engine) and
 * date_time_input_init (date-time input); only the channel ids and the extra card setup
 * differ. ipc_fifo_init_thunk has the same execution as ipc_fifo_init - it is a
 * tail-call thunk to it. */
void card_fs_service_init(void) {
    M2C_UNK ipc_fifo_init_thunk();
    M2C_UNK ipc_fifo_set_channel_handler(M2C_UNK, M2C_UNK *);
    s32 ipc_fifo_channel_ready(M2C_UNK, M2C_UNK);
    void card_lock_init(void);
    M2C_UNK card_firmware_setup();
    M2C_UNK card_file_sublist_init(M2C_UNK *);
    M2C_UNK card_lock_configure(M2C_UNK);
    extern CardFsState g_card_fs_state;
    extern M2C_UNK g_card_file_sublist;
    extern M2C_UNK card_fs_handshake_handler;
    extern M2C_UNK card_fs_command_handler;
    extern M2C_UNK card_fs_ack_handler;

    if (M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_INIT_GUARD_OFF) != 0) {
        return;
    }
    M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_INIT_GUARD_OFF) = 1;
    card_lock_init();
    M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_COMMAND_DONE_OFF) = 0;
    ipc_fifo_init_thunk();
    do {

    } while (ipc_fifo_channel_ready(IPC_CHANNEL_CARD_FS, 1) == 0);
    ipc_fifo_set_channel_handler(IPC_CHANNEL_CARD_FS, &card_fs_handshake_handler);
    card_firmware_setup();
    ipc_fifo_set_channel_handler(IPC_CHANNEL_CARD_FS, NULL);
    ipc_fifo_set_channel_handler(IPC_CHANNEL_CARD_FS, &card_fs_command_handler);
    M2C_FIELD(&g_card_fs_state, s32 *, CARD_FS_COMPLETION_CALLBACK_OFF) = 0;
    card_file_sublist_init(&g_card_file_sublist);
    ipc_fifo_set_channel_handler(IPC_CHANNEL_CARD_ACK, &card_fs_ack_handler);
    card_lock_configure(0);
}
