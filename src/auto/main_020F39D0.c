/* 42 functions from 0x020F39D0 to 0x020F485C (main), found by ds-decomp. */
#include "common.h"

struct Item_0215b814 {
    u8 pad[32];
    struct {
        u8 pad_b : 2;
        u8 b : 3;
    } unk20;
    struct {
        u8 b0 : 1;
    } unk21;
    u8 pad2[44 - 34];
};

typedef struct {
    u16 unk0;
    u16 mask;
    u16 unk4[4];
    u16 min;
} ScanData_02158ae0;

typedef struct {
    u16 unk0;
    u16 errcode;
    u16 unk4[2];
    u16 channel;
    u16 ratio;
} ScanCallback;

void MsgComm_Finalize(void);

/* Handles a message-UI wireless comm callback packet: harmless events are
 * ignored, a fatal event aborts the transfer, and result type 10 drives the
 * comm state machine (finalize, start a scan, or invoke the stored callback).
 * NOTE (same execution shape): MsgComm_ResultHandler is a near-identical sibling
 * registered through the same fs_cmd14 path; it differs only in which events
 * it ignores and which comm-mode states it checks. */
void MsgComm_EventHandler(void *packet) {
    void MsgComm_RecordErrorIfActive(void);
    void MsgComm_SetAction(s32);
    s32 MsgComm_StartPendingSend(void);
    s32 MsgComm_GetRecordTag(void);
    s32 msg_comm_open_stream(void *, s32, u32, s32, s32);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK data_0214fe44;
    extern M2C_UNK gMsgCommReceiveStream;
    s32 eventId;
    s32 state;
    void (*callback)(void *);
    u32 mask;

    eventId = M2C_FIELD(packet, u16 *, 2);
    if (eventId != MSG_COMM_EVT_NONE) {
        if (eventId == MSG_COMM_EVT_NOOP || eventId == MSG_COMM_EVT_ACK || eventId == MSG_COMM_EVT_DONE) return;
        MsgComm_RecordErrorIfActive();
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    switch (M2C_FIELD(packet, u16 *, 4)) {
    case MSG_COMM_RESULT_DATA:
        state = M2C_FIELD(&gMsgCommState, s32 *, 40);
        if (state == 3) {
            state = M2C_FIELD(&gMsgCommState, s32 *, 16);
            if (state == MSG_COMM_ACTION_6) return;
            if (state == MSG_COMM_ACTION_4) {
                if (MsgComm_StartPendingSend() != 0) return;
                MsgComm_Finalize();
                return;
            }
        } else if (state == 5) {
            mask = (1U << (MsgComm_GetRecordTag() + 1)) - 1;
            if (msg_comm_open_stream(&gMsgCommReceiveStream, 13, (u16)mask, 140, (s32)data_0214fe44) != 0) {
                MsgComm_RecordErrorIfActive();
                MsgComm_Finalize();
                return;
            }
            MsgComm_SetAction(MSG_COMM_ACTION_5);
            callback = M2C_FIELD(&gMsgCommState, void (**)(void *), 24);
            if (callback != 0) callback(packet);
            return;
        }
        MsgComm_SetAction(MSG_COMM_ACTION_4);
        callback = M2C_FIELD(&gMsgCommState, void (**)(void *), 24);
        if (callback != 0) callback(packet);
        return;
    case MSG_COMM_RESULT_11:
    case MSG_COMM_RESULT_12:
    case MSG_COMM_RESULT_13:
        break;
    }
}

/* If a message-comm send is pending (action 4), advance the action to 6 and start the
 * wireless send stream; action 6 already means the send is running, and any other
 * action has nothing to do.  Returns 1 on success/already-running, 0 on failure.
 * NOTE (same execution): the set-action-6 / start-stream / error tail here is the
 * whole body of MsgComm_StartSend. */
s32 MsgComm_StartPendingSend(void) {
    void MsgComm_SetAction(s32);
    void MsgComm_RecordErrorIfActive(void);
    s32 msg_comm_start_send_stream(void *, s32);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommSendStream;
    s32 action;

    action = M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION);
    if (action == MSG_COMM_ACTION_6) {
        return 1;
    }
    if (action != MSG_COMM_ACTION_4) {
        return 0;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_6);
    if (msg_comm_start_send_stream(&gMsgCommSendStream, MSG_COMM_SEND_CHANNEL) == 0) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

s32 func_020f3b8c(void) {
    void func_020f2d2c(s32);
    void func_020f2d3c(void);
    s32 msg_comm_close_stream_thunk(void *);
    s32 msg_comm_submit_finalize_cmd16_mode3(void);
    extern M2C_UNK data_02158ae0;
    extern M2C_UNK gMsgCommSendStream;

    if (M2C_FIELD(&data_02158ae0, s32 *, 16) != 6) {
        return 0;
    }
    func_020f2d2c(3);
    if (msg_comm_close_stream_thunk(&gMsgCommSendStream) != 0) {
        func_020f2d3c();
        return 0;
    }
    return msg_comm_submit_finalize_cmd16_mode3() == 0;
}
s32 msg_comm_submit_finalize_cmd16_mode3(void) {
    s32 fs_cmd16_submit(M2C_UNK *);
    extern M2C_UNK msg_comm_mode3_finalize_cmd16_callback;

    /* Queue the mode-3 message-comm finalization: enter the busy action and submit
     * FS command 16 with the mode-3 completion callback. Returns 1 when the queue
     * accepts the command, otherwise raises the comm error and reports 0.
     * NOTE (same execution): byte-identical in shape to msg_comm_submit_finalize_cmd16
     * (mode 2), MsgComm_SubmitFinalize and msg_comm_submit_finalize_cmd13 — only the
     * FS command and the completion callback differ. */
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd16_submit(&msg_comm_mode3_finalize_cmd16_callback) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

void msg_comm_mode3_finalize_cmd16_callback(void *packet) {
    s32 msg_comm_submit_finalize_cmd13();

    /* Completion callback for the mode-3 fs-cmd16 finalize request: a packet error
     * records the error and finalizes the comm session; a clean packet submits the
     * fs-cmd13 finalize step and, once queued, moves the action to ABORT.
     * NOTE (same execution): structural twin of msg_comm_mode2_finalize_cmd16_callback in main_020F2AA8.c,
     * the mode-2 cmd16 finalize callback — same packet-error test, follow-up submit
     * and success tail, differing only in the cleanup call and follow-up command. */
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        MsgComm_Finalize();
        return;
    }
    if (msg_comm_submit_finalize_cmd13() != 0) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}

s32 msg_comm_submit_finalize_cmd13(void) {
    s32 fs_cmd13_submit(void *, s32);
    void MsgComm_FinalizeCleanup(void);
    extern M2C_UNK msg_comm_mode3_finalize_callback;

    /* Mode-3 comm finalize step: enter the busy action, queue FS command 13
     * (select message-comm channel 0) with the mode-3 completion callback.
     * A rejected queue flags an error and runs the shared finalize cleanup;
     * an accepted queue reports 1.
     * NOTE (same execution): no byte-identical twin. This shares the
     * set-action-3 / submit / acceptance-check / error tail with msg_comm_submit_finalize_cmd16_mode3,
     * MsgComm_SubmitFinalize and msg_comm_submit_finalize_cmd16; only the FS
     * command, the completion callback and the extra cleanup call differ. */
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd13_submit(&msg_comm_mode3_finalize_callback, 0) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    MsgComm_FinalizeCleanup();
    return 0;
}

void msg_comm_mode3_finalize_callback(void *packet) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    /* Completion callback for the mode-3 fs-cmd13 finalize: a packet error raises
     * the comm error, otherwise the comm action returns to idle (state 1).
     * NOTE (same execution): msg_comm_finalize_callback and
     * msg_comm_session_start_callback share this packet+2 error test and the
     * set-action tail, differing only in what they do on the success path. */
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_1);
}

/* Queues the fs-cmd1 message-comm finalize request: enter the busy action, submit
 * the command with msg_comm_finalize_callback, and report 1 only when the queue
 * accepts it; a rejected queue flags an error and reports 0.
 * NOTE (same execution): func_020f3be4, msg_comm_submit_finalize_cmd16 and
 * msg_comm_submit_finalize_cmd13 use this same set-action-3 / submit / accept-check
 * / error-tail skeleton; only the FS command and completion callback differ. */
s32 MsgComm_SubmitFinalize(void) {
    s32 fs_cmd1_submit(M2C_UNK *);
    extern M2C_UNK msg_comm_finalize_callback;
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd1_submit(&msg_comm_finalize_callback) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

void msg_comm_finalize_callback(void *packet) {
    extern M2C_UNK gMsgCommState;

    /* Completion callback for the finalize command submitted by MsgComm_SubmitFinalize:
     * a nonzero packet error is recorded and the action aborted, otherwise the
     * result callback stored in gMsgCommState is invoked with the packet and the
     * action returns to idle. NOTE (same execution): msg_comm_mode3_finalize_callback and
     * msg_comm_session_start_callback share this packet+2 error test and the
     * set-action tail, differing only in what they do on the success path. */
    if (*(u16 *)((u8 *)packet + MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        MsgComm_RecordErrorIfActive(*(u16 *)((u8 *)packet + MSG_COMM_PACKET_EVENT));
    } else {
        void (*callback)(void *) = *(void (**)(void *))((u8 *)&gMsgCommState + MSG_COMM_CALLBACK);
        if (callback != 0) {
            callback(packet);
        }
        MsgComm_SetAction(MSG_COMM_ACTION_1);
    }
}

/* Completion callback for the fs-cmd2 end-session request submitted by MsgComm_EndSession:
 * a nonzero packet event leaves the comm state in the action-10 failure state, while a
 * clean packet resets it to no action.
 * NOTE (same execution): shares the packet-event test and set-action tail with
 * msg_comm_mode3_finalize_callback and msg_comm_session_start_callback; those differ
 * only in the actions they set and what they do on the error path. */
void msg_comm_end_session_callback(void *packet) {
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_SetAction(MSG_COMM_ACTION_10);
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_NONE);
}

/* Stores the scan id in the message-comm scan request; transferred records whose
 * own scan id (+MSG_COMM_ITEM_SCAN_ID_OFF) differs are not accepted as results.
 * NOTE (same execution): vblank_callback_set, fs_set_initialized,
 * date_time_input_result_set and gx_emit_flags_set are the same single-store
 * setter shape, differing only in the global and field offset written. */
void MsgComm_SetScanId(s32 scanId) {
    extern M2C_UNK gMsgCommScanRequest;
    M2C_FIELD(&gMsgCommScanRequest, s32 *, MSG_COMM_SCAN_ID) = scanId;
}

void MsgComm_SetStateCallback(s32 callback) {
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    extern M2C_UNK gMsgCommState;
    s32 irqState;

    /* Install a callback pointer in the message-comm state word at +20 with IRQs
     * masked, so the store cannot race the wireless comm handler.
     * NOTE (same execution): the disable/store/restore critical section is shared
     * with fs_sched_swap_state and fs_sched_disable_switch; those guard a scheduler
     * word instead of this comm callback word. */
    irqState = fs_irq_disable();
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_STATE_CALLBACK) = callback;
    fs_irq_restore(irqState);
}

/* Return the u16 member-index bitmask cached at MSG_COMM_MEMBER_MASK in the message-UI
 * wireless comm state (seeded to 1 at session start); callers popcount it or snapshot it
 * into their own state word. NOTE (same execution): msg_comm_get_session_id is the same
 * load-and-return shape on offset 0 of the same state block; no byte-identical twin. */
u16 MsgComm_GetStateMemberMask(void) {
    extern M2C_UNK gMsgCommState;
    return M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_MEMBER_MASK);
}

/* Returns the current message-comm action word from the gMsgCommState block
 * (MSG_COMM_ACTION). NOTE (same execution): MsgComm_GetStateMemberMask and func_020f3d98 in
 * this file and fs_get_work_header are the same load-global/load-field/getter
 * shape on other state words; no byte-identical whole-function twin. */
s32 GetMsgAction(void) {
    extern M2C_UNK gMsgCommState;
    return M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION);
}

/* Returns the last message-comm error code kept at MSG_COMM_ERROR on gMsgCommState.
 * NOTE (same execution): byte-identical in shape to the neighbouring GetMsgAction and
 * func_020f3d78 getters (other gMsgCommState words) and to fs_get_work_header /
 * fs_is_initialized, which load a single global field the same way. */
s32 MsgComm_GetError(void) {
    extern M2C_UNK gMsgCommState;
    return M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ERROR);
}

/* No-op hook in the message-UI wireless comm path: the menu-tree case 6 path calls
 * the tail-call thunk func_020f6624 while the comm-state word at +24 is zero, and
 * this routine has no work to do.
 * SAME EXECUTION: every empty void function compiles to this single `bx lr`;
 * byte-identical twins include fs_cmd24_complete_noop, boot_init_noop_020f22e4 and
 * text_flush_noop_impl. */
void msg_comm_noop_020f3da8(void) {

}

s32 MsgComm_InitMemberScan(void) {
    u16 macWords[4];
    u32 mac0, mac1, mac2, hwSeed;
    u32 probeResult;
    u32 MsgComm_RequestMemberProbe(u32);
    extern M2C_UNK gMsgCommState;
    volatile u32 *hwSeedPtr;

    /* Seed the wireless-comm member-selection LCG from console-unique data (the
     * three first MAC halfwords plus a hardware word), clear the picked member
     * index, seed the running member count, and kick off an asynchronous probe of
     * members starting at index 1.  Returns 1 when the probe is accepted, 0 on an
     * error (timeout 24 is reported as error 24 before aborting).  Same execution
     * as the LCG advance in MsgComm_PickRandomIndex, which consumes the state seeded
     * here with the same state*69069+12345 step; it has no byte-identical twin. */
    copy_console_mac_address(macWords);
    mac0 = macWords[0];
    mac1 = macWords[1];
    mac2 = macWords[2];
    hwSeedPtr = (volatile u32 *)MSG_COMM_HW_SEED_ADDR;
    hwSeed = *hwSeedPtr;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_RNG_STATE) = ((mac0 + hwSeed) + mac1 + mac2) * MSG_COMM_RNG_MULT + MSG_COMM_RNG_INC;
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_PICKED_INDEX) = 0;
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_MEMBER_COUNT) = MSG_COMM_MEMBER_COUNT_INIT;
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    probeResult = MsgComm_RequestMemberProbe(1);
    if (probeResult == MSG_COMM_PROBE_TIMEOUT) {
        MsgComm_RecordErrorIfActive(MSG_COMM_PROBE_TIMEOUT);
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return 0;
    }
    if (probeResult == MSG_COMM_PROBE_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive(probeResult);
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    return 0;
}

u32 MsgComm_RequestMemberProbe(u32 startIndex) {
    u32 memberMask;
    extern M2C_UNK MsgComm_MemberProbeCallback;

    /* Probe the next connected wireless member at or after `startIndex` (1-based):
     * read the member bitmask, walk upward to its first set bit, and dispatch
     * msg_comm_submit_member_probe with MsgComm_MemberProbeCallback for that index.  A filesystem
     * failure or an empty mask aborts with an error; exhausting the 16 indices
     * reports MSG_COMM_PROBE_TIMEOUT.  NOTE (same execution): no byte-identical
     * twin, though the ascending bitmask walk mirrors MsgComm_PickRandomIndex. */
    memberMask = MsgComm_GetMemberMask();
    if (memberMask == MSG_COMM_MEMBER_MASK_FS_ERROR) {
        MsgComm_RecordErrorIfActive(MSG_COMM_ERR_FS_NOT_READY);
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return MSG_COMM_ERR_FS_NOT_READY;
    }
    if (memberMask == 0) {
        MsgComm_RecordErrorIfActive(MSG_COMM_ERR_NO_MEMBERS);
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return MSG_COMM_PROBE_TIMEOUT;
    }
    while (!(memberMask & (1 << (startIndex - 1)))) {
        startIndex = (u16)(startIndex + 1);
        if (startIndex > MSG_COMM_INDEX_BITS) {
            return MSG_COMM_PROBE_TIMEOUT;
        }
    }
    return (u16)msg_comm_submit_member_probe(&MsgComm_MemberProbeCallback, startIndex);
}

#pragma opt_schedule off
void MsgComm_MemberProbeCallback(void *packet) {
    MsgCommProbeResult *result = (MsgCommProbeResult *)packet;
    u16 errcode, count, limit, memberIndex;
    u32 res;
    extern M2C_UNK gMsgCommState;

    errcode = result->errcode;
    if (errcode != 0) {
        MsgComm_RecordErrorIfActive(errcode);
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    limit = result->limit;
    count = M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_MEMBER_COUNT);
    memberIndex = result->memberIndex;
    if (count > limit) {
        M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_MEMBER_COUNT) = limit;
        M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_INDEX_MASK) = 1 << (memberIndex - 1);
    } else if (count == limit) {
        M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_INDEX_MASK) = M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_INDEX_MASK) | (1 << (memberIndex - 1));
    }
    res = MsgComm_RequestMemberProbe((u16)(memberIndex + 1));
    if (res == MSG_COMM_PROBE_TIMEOUT) { MsgComm_SetAction(MSG_COMM_ACTION_7); return; }
    if (res == MSG_COMM_PROBE_ACCEPTED) return;
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}
s32 msg_comm_submit_member_probe(M2C_UNK callback, M2C_UNK memberIndex) {
    M2C_UNK fs_cmd30_submit(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);

    /* Submit an FS command-30 wireless member probe for the 1-based memberIndex,
     * installing callback as its completion handler. NOTE (same execution): this
     * thin forwarder with fixed packet parameters has the same instruction shape as
     * the sound_cmd_* enqueue wrappers (e.g. sound_cmd_set_hud_value). */
    return fs_cmd30_submit(callback, 3, 17, memberIndex, 30);
}

/* Enter comm action 1, pick a random 1-based member index from the candidate
 * mask, cache it at MSG_COMM_PICKED_INDEX and return that index. Called from
 * MsgState_ProcessAction on action 7 to finish a member scan. NOTE (same
 * execution): no byte-identical twin; MsgComm_InitMemberScan seeds the same LCG
 * that MsgComm_PickRandomIndex advances here. */
s32 MsgComm_PickAndCacheMemberIndex(void) {
    s32 MsgComm_PickRandomIndex(u16);
    extern M2C_UNK gMsgCommState;

    MsgComm_SetAction(MSG_COMM_ACTION_1);
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_PICKED_INDEX) = MsgComm_PickRandomIndex(M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_INDEX_MASK));
    return M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_PICKED_INDEX);
}

s32 MsgComm_PickRandomIndex(u16 candidates) {
    extern M2C_UNK gMsgCommState;
    s16 lastIndex;
    u16 count;
    s16 bitIndex;
    u32 nextRandom;

    /* Picks a 1-based member index from the 16-bit candidate mask: with a single
     * candidate it returns that index directly; otherwise it advances the comm
     * LCG and scales the candidate count by the RNG's low byte to choose which
     * set bit to return.  Returns 0 if the scale lands past the last candidate.
     * NOTE (same execution): MsgComm_InitMemberScan seeds this same LCG
     * (state*69069+12345) from console-unique data. */
    lastIndex = 0;
    count = 0;
    bitIndex = 0;
    do {
        if (candidates & (1 << bitIndex)) {
            lastIndex = bitIndex + 1;
            count++;
        }
        bitIndex++;
    } while (bitIndex < MSG_COMM_INDEX_BITS);
    if (count <= 1)
        return lastIndex;
    bitIndex = 0;
    nextRandom = M2C_FIELD(&gMsgCommState, u32 *, MSG_COMM_RNG_STATE) * MSG_COMM_RNG_MULT + MSG_COMM_RNG_INC;
    M2C_FIELD(&gMsgCommState, u32 *, MSG_COMM_RNG_STATE) = nextRandom;
    count = (count * (nextRandom & MSG_COMM_RNG_BYTE)) >> 8;
    do {
        if (candidates & 1) {
            if (count == 0)
                return (s16)(bitIndex + 1);
            count--;
        }
        candidates = (u16)(candidates >> 1);
        bitIndex++;
    } while (bitIndex < MSG_COMM_INDEX_BITS);
    return 0;
}

/* Start a message-UI wireless comm session: refuse a second start, install the
 * default completion callback only when none is set, clear the scan geometry,
 * session/member state and the three scratch buffers, then submit the async
 * start request and mark the session started only on success.
 * NOTE (same execution): the submit/callback/error handling matches the other
 * MsgComm_Submit* helpers; this initializer itself has no byte-identical twin. */
s32 MsgComm_StartSession(void) {
    void mem_fill_bytes(void *, s32, s32);
    s32 MsgComm_SubmitSessionStart(void);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommScanRequest;
    extern M2C_UNK gMsgCommTransferBuf;
    extern M2C_UNK gMsgCommScanResultBuf;
    extern M2C_UNK gMsgCommScanSubmitDesc;
    extern M2C_UNK MsgComm_DefaultSessionCallback;

    if (M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_STARTED) != 0) {
        return 0;
    }
    if (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_DEFAULT_CALLBACK) == 0) {
        M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_DEFAULT_CALLBACK) = (s32) &MsgComm_DefaultSessionCallback;
    }
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_SIZE_A) = 0;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_SIZE_B) = 0;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_UNK_48) = 0;
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_SESSION_ID) = 0;
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_MEMBER_MASK) = 1;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ERROR) = 0;
    M2C_FIELD(&gMsgCommScanRequest, s32 *, MSG_COMM_SCAN_BUFFER_PTR) = 0;
    M2C_FIELD(&gMsgCommScanRequest, u16 *, MSG_COMM_SCAN_BUFFER_BYTES) = 0;
    mem_fill_bytes(&gMsgCommTransferBuf, 0, 1024);
    mem_fill_bytes(&gMsgCommScanResultBuf, 0, 192);
    mem_fill_bytes(&gMsgCommScanSubmitDesc, 0, 24);
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_MEMBER_CALLBACK) = 0;
    if (MsgComm_SubmitSessionStart() == 0) {
        return 0;
    }
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_STARTED) = 1;
    return 1;
}

/* Default completion callback installed into the FS work header by
 * MsgComm_StartSession: only a fatal packet event aborts the comm action and
 * halts the game; every other event is ignored.
 * NOTE (same execution): no byte-identical twin; msg_comm_end_session_callback
 * shares the packet-event test and set-action tail but sets a different action
 * and does not halt. */
void MsgComm_DefaultSessionCallback(void *packet) {
    M2C_UNK MsgComm_SetAction(M2C_UNK);
    M2C_UNK fatal_halt();
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != MSG_COMM_EVT_FATAL) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    fatal_halt();
}

/* Queue the async FS command that starts a message-comm session: enter action 3,
 * bring the filesystem up over the session work buffer with the session-start
 * completion callback, and report 1 only when the command is accepted.  A failed
 * submission records an error and falls back to action 10.
 * NOTE (same execution): no byte-identical twin; MsgComm_SubmitScan has the same
 * action-3 / submit / acceptance-check / error-and-action shape but queues fs-cmd7
 * and ends in MSG_COMM_ACTION_ABORT instead of MSG_COMM_ACTION_10. */
s32 MsgComm_SubmitSessionStart(void) {
    s32 fs_cmd0_submit_session_start(M2C_UNK *workBuffer, M2C_UNK *callback, M2C_UNK device);
    extern M2C_UNK gMsgCommSessionStartWorkBuf;
    extern M2C_UNK msg_comm_session_start_callback;

    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd0_submit_session_start(&gMsgCommSessionStartWorkBuf, &msg_comm_session_start_callback, MSG_COMM_SESSION_START_FS_DEVICE) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    MsgComm_SetAction(MSG_COMM_ACTION_10);
    return 0;
}

/* Completion callback for the async session-start request submitted by
 * MsgComm_SubmitSessionStart: a nonzero packet event reports that error and aborts;
 * otherwise it installs the stored default completion callback into the FS work
 * header (aborting if the filesystem is not ready) and advances the action to 1.
 * NOTE (same execution): msg_comm_scan_submit_callback and the other fs-cmd
 * completion callbacks share the "packet error -> SetError + abort action" tail;
 * only the clean-path follow-up differs. */
void msg_comm_session_start_callback(void *packet) {
    u16 errorCode;
    s32 result;
    extern M2C_UNK gMsgCommState;

    errorCode = M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT);
    if (errorCode != 0) {
        MsgComm_RecordErrorIfActive(errorCode);
        MsgComm_SetAction(MSG_COMM_ACTION_10);
        return;
    }
    result = fs_msg_comm_callback_install(M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_DEFAULT_CALLBACK));
    if (result != 0) {
        MsgComm_RecordErrorIfActive(result);
        MsgComm_SetAction(MSG_COMM_ACTION_10);
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_1);
}

/* Sets up a wireless message-record scan request and submits it for scan modes 0/2/4.
 * Fills gMsgCommState's transfer geometry from the local record tag, stores the message word id,
 * caller value, record tag and per-console scan code in gMsgCommScanRequest, then hands it to
 * MsgComm_SubmitScan; any other mode does nothing and returns 0.
 * NOTE (same execution): MsgComm_RequestRegistration fills the same two gMsgCommState geometry words for the
 * complementary registration modes (1/3/5) before submitting by a different path, and
 * MsgComm_SubmitScan shares its action/error handling with the other MsgComm_Submit* helpers. */
s32 MsgComm_RequestScan(s32 mode, u16 wordId, u16 scanValue) {
 s32 MsgComm_GetRecordTag(void);
 s32 MsgComm_ComputeScanValue(void);
 s32 MsgComm_SubmitScan(void);
 extern M2C_UNK gMsgCommState;
 extern M2C_UNK gMsgCommScanRequest;
 M2C_FIELD(&gMsgCommState,u32 *,MSG_COMM_SCAN_SIZE_A)=((MsgComm_GetRecordTag()*154+41)&~31)<<1;
 M2C_FIELD(&gMsgCommState,u32 *,MSG_COMM_SCAN_SIZE_B)=((MsgComm_GetRecordTag()+1)*140+39)&~31;
 M2C_FIELD(&gMsgCommState,s32 *,MSG_COMM_MODE)=mode;
 MsgComm_SetAction(MSG_COMM_ACTION_3);
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_WORD_ID)=wordId;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_VALUE)=scanValue;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_CODE)=MsgComm_ComputeScanValue();
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_DATA_OFFSET)=(MsgComm_GetRecordTag()+1)*140+4;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_DATA_SIZE)=140;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_RECORD_TAG)=MsgComm_GetRecordTag();
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_FLAG_C)=0;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_FLAG_B)=0;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_FLAG_A)=1;
 M2C_FIELD(&gMsgCommScanRequest,u16 *,MSG_COMM_SCAN_MODE_FLAG)=mode==MSG_COMM_MODE_2;
 switch(mode) {case MSG_COMM_MODE_0: case MSG_COMM_MODE_2: case MSG_COMM_MODE_4: return MsgComm_SubmitScan(); default: return 0;}
}

s32 MsgComm_RequestRegistration(s32 mode, void *scanData) {
    u32 bufferBytes;
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommScanResultBuf;

    /* Set up a wireless message-record request for the registration modes (1/3/5):
     * derive gMsgCommState's two transfer geometry words from the local record tag,
     * store the mode, then copy the caller's 192-byte scan result into
     * gMsgCommScanResultBuf and submit through the registered callback, or through
     * the plain scan path when none is set. Other modes do nothing.
     * NOTE (same execution): MsgComm_RequestScan sets the same geometry words for
     * modes 0/2/4 but submits via MsgComm_SubmitScan. msl_memcpy is the
     * hand-written MSL memcpy used for the 192-byte copy. */
    bufferBytes = (MsgComm_GetRecordTag() + 1) * 140;
    bufferBytes = ((bufferBytes + 89) & ~31) << 1;
    M2C_FIELD(&gMsgCommState, u32 *, MSG_COMM_SCAN_SIZE_A) = bufferBytes;
    M2C_FIELD(&gMsgCommState, u32 *, MSG_COMM_SCAN_SIZE_B) = 160;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_MODE) = mode;
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (mode == MSG_COMM_MODE_1 || mode == MSG_COMM_MODE_3 || mode == MSG_COMM_MODE_5) {
        msl_memcpy(scanData, &gMsgCommScanResultBuf, 192);
        if (M2C_FIELD(&gMsgCommState, s32 *, 44) != 0) {
            return msg_comm_filter_scan_result();
        }
        return MsgComm_RequestScanResult();
    }
    return 0;
}

/* Return a pointer to the received trigger data for one channel of the message-comm
 * receive stream (NULL when that channel has no queued/delivered data). Thin tail-call
 * wrapper around stream_receive_channel_ptr; no byte-identical sibling. */
M2C_UNK msg_comm_get_received_trigger(M2C_UNK channel) {
    M2C_UNK stream_receive_channel_ptr(M2C_UNK *, M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMsgCommReceiveBuffer;
    extern M2C_UNK gMsgCommReceiveStream;
    return stream_receive_channel_ptr(&gMsgCommReceiveStream, &gMsgCommReceiveBuffer, channel);
}

/* Advance the message-comm receive stream one step with a trigger query, returning 1
 * when the pump reports no transfer or an idle tick, and 0 after flagging a comm error.
 * NOTE (same execution): MsgComm_SubmitScan and MsgComm_StartPendingSend wrap a comm
 * operation in the same success/error boolean shape. */
s32 MsgComm_PollTriggerTransfer(void *query) {
    s32 result;
    extern M2C_UNK gMsgCommReceiveStream;
    extern M2C_UNK gMsgCommReceiveBuffer;

    result = stream_pump(&gMsgCommReceiveStream, query, &gMsgCommReceiveBuffer);
    if (result == STREAM_PUMP_NO_XFER) {
        return 1;
    }
    if (result == STREAM_PUMP_ERROR) {
        MsgComm_RecordErrorIfActive();
        return 0;
    }
    if (result == STREAM_PUMP_IDLE) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

#pragma push
#pragma optimization_level 2
/* Shared finalize tail for the message-UI wireless comm state machine: when a
 * scan-result action (MSG_COMM_ACTION_5) is current, close the receive stream
 * and report an error on failure; then submit the finalize command and, if that
 * submission fails, fall back to MSG_COMM_ACTION_10.
 * NOTE (same execution): MsgComm_Finalize runs this same close-then-finalize
 * tail (see common.h); MsgComm_SubmitFinalize has the matching action-3 /
 * submit / error shape with a different fs command. */
void MsgComm_FinalizeCleanup(void) {
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommReceiveStream;

    if (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION) == MSG_COMM_ACTION_5 && msg_comm_close_stream(&gMsgCommReceiveStream) != 0) {
        MsgComm_RecordErrorIfActive();
    }
    if (MsgComm_SubmitFinalize() == 0) {
        MsgComm_SetAction(MSG_COMM_ACTION_10);
    }
}

#pragma optimization_level 4
void MsgComm_Finalize(void) {
    /* Finish the in-flight message-UI comm request: idle/action-1 requests end
     * immediately, while the current mode word (+40) selects which pending
     * operation must be drained before the shared cleanup runs. NOTE: no other
     * function shares this exact execution — MsgComm_EventHandler and
     * MsgComm_ResultHandler are near-identical packet handlers, not finalizers. */
    s32 MsgComm_CancelTransfer(void);
    s32 func_020f3b8c(void);
    s32 msg_comm_submit_finalize_cmd16_mode3(void);
    s32 msg_comm_finalize_send_stream(void);
    s32 msg_comm_submit_finalize_cmd16(void);
    s32 msg_comm_close_stream(void *);
    void MsgComm_FinalizeCleanup(void);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommReceiveStream;

    s32 action = M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION);
    if (action == MSG_COMM_ACTION_1) return;
    if (action == MSG_COMM_ACTION_2) {
        if (MsgComm_CancelTransfer() != 0) return;
        MsgComm_FinalizeCleanup();
        return;
    }
    if (action != MSG_COMM_ACTION_6 && action != MSG_COMM_ACTION_5 && action != MSG_COMM_ACTION_4) {
        MsgComm_SetAction(MSG_COMM_ACTION_3);
        MsgComm_FinalizeCleanup();
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    switch (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_MODE)) {
    case MSG_COMM_MODE_3:
        if (func_020f3b8c() != 0) return;
        MsgComm_FinalizeCleanup();
        return;
    case MSG_COMM_MODE_5:
        if (msg_comm_close_stream(&gMsgCommReceiveStream) != 0) {
            MsgComm_FinalizeCleanup();
            return;
        }
    case MSG_COMM_MODE_1:
        if (msg_comm_submit_finalize_cmd16_mode3() != 0) return;
        MsgComm_FinalizeCleanup();
        return;
    case MSG_COMM_MODE_2:
        if (msg_comm_finalize_send_stream() != 0) return;
        MsgComm_FinalizeCleanup();
        return;
    case MSG_COMM_MODE_4:
        if (msg_comm_close_stream(&gMsgCommReceiveStream) != 0) {
            MsgComm_FinalizeCleanup();
            return;
        }
    case MSG_COMM_MODE_0:
        if (msg_comm_submit_finalize_cmd16() != 0) return;
        MsgComm_FinalizeCleanup();
        return;
    }
}
/* Ends the message-comm session: switch to action 3, submit the op-2 FS command
 * with msg_comm_end_session_callback, abort (action 9) when the queue fails, and
 * otherwise clear the "session started" flag. Returns 1 on success, 0 on failure.
 * NOTE (same execution): no byte-identical twin; MsgComm_StartSession is the
 * complementary path that sets MSG_COMM_STARTED instead of clearing it. */
s32 MsgComm_EndSession(void) {
    extern M2C_UNK gMsgCommState;

    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd2_submit(msg_comm_end_session_callback) != 2) {
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return 0;
    }
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_STARTED) = 0;
    return 1;
}

#pragma pop
/* Return the session tag cached at MSG_COMM_SESSION_ID in gMsgCommState from the
 * last message-comm scan result; callers use it to recognise their own session.
 * NOTE (same execution): func_020f3d78 returns the member mask at +10 of the same
 * state block, and timer0_is_initialized returns a u16 global, with this same load-and-return shape. */
u16 msg_comm_get_session_id(void) {
    extern M2C_UNK gMsgCommState;
    return (u16)M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_SESSION_ID);
}

/* Install the default completion callback word on gMsgCommState: MsgComm_StartSession
 * reads it back and only fills in MsgComm_DefaultSessionCallback when it is unset.
 * NOTE (same execution): vblank_callback_set, fs_set_initialized and
 * date_time_input_result_set are the same single global-store idiom on other words. */
void MsgComm_SetDefaultCallback(s32 callback) {
    extern M2C_UNK gMsgCommState;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_DEFAULT_CALLBACK) = callback;
}

/* Set up the dialogue/message UI at game start: reset the state word, clear the
 * item/trigger/word buffers, load the default word text and register the two
 * priority-sorted effect callbacks.  NOTE (same execution): the two no-op
 * callbacks installed here (MsgComm_NullDefaultCallback and MsgComm_NullStateCallback) both return
 * immediately, so they have identical execution. */
void MsgState_Init(void) {
    u16 GetNextMsgWordId(void);
    void mem_fill_bytes(void *, s32, s32);
    void text_init(void *);
    void text_set_from_firmware_nickname(void *);
    void func_020f2168(void *, void *, s32);
    void text_free(void *);
    s32 effect_task_create(void *, void *, s32, void *, s32, s32);
    extern M2C_UNK gMsgState;
    extern M2C_UNK gMsgRecordTag;
    extern M2C_UNK g_customize_army_layout;
    extern M2C_UNK g_customize_army_default_layout;
    extern M2C_UNK data_0215b898;
    extern M2C_UNK data_0215b920;
    extern M2C_UNK gMsgTriggerRecords;
    extern M2C_UNK gMsgTriggerQuery;
    extern M2C_UNK gMsgCommTextBuffer;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK data_0214fe50;
    extern M2C_UNK MsgState_ProcessAction;
    extern M2C_UNK msg_state_render_update;
    extern M2C_UNK MsgComm_NullDefaultCallback;
    extern M2C_UNK MsgComm_NullStateCallback;
    M2C_UNK textBuf[3];

    ((MsgState *)&gMsgState)->wordId = GetNextMsgWordId();
    ((MsgState *)&gMsgState)->mode = 0;
    ((MsgState *)&gMsgState)->_00[4] = 1;
    M2C_FIELD(&gMsgRecordTag, s32 *, 4) = 0;
    ((MsgState *)&gMsgState)->_00[2] = 0;
    ((MsgState *)&gMsgState)->_00[0] = 0;
    ((MsgState *)&gMsgState)->seenFlags = 0;
    mem_fill_bytes(&g_customize_army_layout, 0, 132);
    mem_fill_bytes(&g_customize_army_default_layout, 0, 44);
    ((MsgState *)&gMsgState)->bitFlags[1] = (((MsgState *)&gMsgState)->bitFlags[1] & ~1) | 1;
    mem_fill_bytes(&data_0215b898, 0, 136);
    mem_fill_bytes(&data_0215b920, 0, 136);
    M2C_FIELD(&data_0215b898, s16 *, 0) = -1;
    M2C_FIELD(&data_0215b898, u8 *, 2) = (M2C_FIELD(&data_0215b898, u8 *, 2) | 2) & ~1;
    mem_fill_bytes(&gMsgTriggerRecords, 0, 512);
    mem_fill_bytes(&gMsgTriggerQuery, 0, 512);
    text_init(&textBuf);
    text_set_from_firmware_nickname(&textBuf);
    func_020f2168(&textBuf, &gMsgCommTextBuffer, 11);
    text_free(&textBuf);
    ((MsgState *)&gMsgState)->processHandle = effect_task_create(&g_effect_task_mgr, &data_0214fe50, 5, &MsgState_ProcessAction, 0, 0);
    ((MsgState *)&gMsgState)->renderHandle = effect_task_create(&g_effect_task_mgr, &data_0214fe50, 2, &msg_state_render_update, 0, 0);
    MsgComm_SetDefaultCallback(&MsgComm_NullDefaultCallback);
    MsgComm_SetScanId(8389408);
    MsgComm_SetStateCallback(&MsgComm_NullStateCallback);
}

void MsgComm_NullStateCallback(M2C_UNK event, ...) {
    /* No-op message-comm state callback installed at init: it ignores every
     * event and returns immediately. NOTE (same execution): MsgComm_NullDefaultCallback is
     * another no-op callback (installed as the default callback) with the same
     * empty-body execution. */
}

/* No-op default message-comm callback: installed by MsgState_Init as the
 * session's completion callback, it ignores the call and returns immediately.
 * SAME EXECUTION: empty body, so it compiles to the single `bx lr` shared by every
 * empty void function; the state callback installed beside it has the same
 * empty-body execution. */
void MsgComm_NullDefaultCallback(void) {
}

s32 IsMsgModeActive(void) {
    extern M2C_UNK gMsgState;

    /* Report whether the message UI is running a mode: MSG_MODE_IDLE means no
     * message is in progress, any other MsgMode counts as active. */
    switch (M2C_FIELD(&gMsgState, s32 *, MSG_STATE_MODE)) {
    case MSG_MODE_IDLE: return 0;
    default: return 1;
    }
}

/* Count the active army-customization records: for each entry of
 * g_customize_army_layout, test its +33 active bit (unk21.b0) and tally it.
 * Callers snapshot this count to detect that the roster changed.
 * NOTE (same execution): no byte-identical twin exists; customize_army_slot_is_free
 * and customize_army_find_free_slot scan the same active/destination fields for a
 * different purpose. */
u8 customize_army_count_active_entries(void) {
    extern M2C_UNK g_customize_army_layout;
    struct Item_0215b814 *entries = (struct Item_0215b814 *)&g_customize_army_layout;
    u8 count = 0;
    u8 entryIndex;

    for (entryIndex = 0; entryIndex < ARMY_LAYOUT_ENTRY_COUNT; entryIndex++) {
        if (entries[entryIndex].unk21.b0) {
            count++;
        }
    }
    return count;
}

/* Deactivate the saved army-customization record `entryIndex` (0..2): clear its
 * active flag (bit 0 of ARMY_RECORD_STATE) and blank the record's leading byte
 * at +0 so the slot reads as empty.
 * NOTE (same execution): no byte-identical twin; customize_army_count_active_entries,
 * customize_army_slot_is_free and customize_army_find_free_slot read the same active
 * flag for different purposes. */
void customize_army_clear_entry(s32 entryIndex) {
    extern M2C_UNK g_customize_army_layout;
    u8 *entry = (u8 *)&g_customize_army_layout + entryIndex * ARMY_RECORD_STRIDE;

    entry[ARMY_RECORD_STATE] &= ~1;
    *(u8 *)((u8 *)&g_customize_army_layout + entryIndex * ARMY_RECORD_STRIDE) = 0;
}

/* Store the client-lobby icon index in the message state: the low 3 bits of
 * iconIndex go into bits 5-7 of MsgState.bitFlags[0], preserving bits 0-4.
 * NOTE (same execution): func_020f485c packs the same 3-bit value with the
 * identical `(x << 29) >> 24` / `& ~224` idiom before copying the army layout. */
void msg_set_icon_index(u32 iconIndex) {
    extern M2C_UNK gMsgState;

    ((MsgState *)&gMsgState)->bitFlags[0] =
        (((MsgState *)&gMsgState)->bitFlags[0] & ~MSG_ICON_INDEX_FLAGS_MASK) | ((iconIndex << 29) >> 24);
}

