/* 45 functions from 0x020F2AA8 to 0x020F39D0 (main), found by ds-decomp. */
#include "common.h"

void make_board_pos_from_byte_pos(BoardPos *out, const ByteBoardPos *src) {
    extern M2C_UNK g_board_pos_vtable;

    /* Build a tagged s16 board position from a tagged byte board position: install the
     * shared BoardPos vtable and widen the source tile's x/y bytes to s16 coordinates.
     * NOTE (same execution): copy_byte_board_pos (this file) copies the same vtable-first
     * + x/y layout but leaves the coordinates as u8 bytes, and board_pos_copy
     * (main_020F1ABC.c) copies an s16-tagged BoardPos pair verbatim. */
    out->vtable = &g_board_pos_vtable;
    out->x = (s16)src->x;
    out->y = (s16)src->y;
}

/* Returns 1 when both components of a signed s16 board-position delta are zero
 * (x at FX_BOARD_POS_X, y at FX_BOARD_POS_Y), else 0.
 * NOTE (same execution): no byte-identical whole-function twin is known; it shares
 * the BoardPos s16 x/y layout with vec2s16_max_abs and is called on the delta
 * built by board_pos_delta in the segmented-vector plotter. */
s32 vec2_s16_is_zero(const BoardPos *vec) {
    if ((M2C_FIELD(vec, s16 *, FX_BOARD_POS_X) == 0) && (M2C_FIELD(vec, s16 *, FX_BOARD_POS_Y) == 0)) {
        return 1;
    }
    return 0;
}

s32 vec2s16_max_abs(const BoardPos *vec) {
    s16 absX;
    s16 absY;

    /* Chebyshev length of a 2D s16 board vector: take each signed component's
     * absolute value inline and return the larger of the two. NOTE (same execution):
     * fx_vec_max_abs (main_020F1ABC.c) returns the same max(|x|,|y|) for 32-bit
     * fixed-point vectors but negates/compares via fx helpers, so it is not a
     * byte-for-byte twin. */
    absX = M2C_FIELD(vec, s16 *, 4);
    absY = M2C_FIELD(vec, s16 *, 6);
    if ((s32)absX < 0) {
        absX = 0 - absX;
    }
    if ((s32)absY < 0) {
        absY = 0 - absY;
    }
    if ((s32)absX > (s32)absY) {
        absY = absX;
    }
    return (s32)absY;
}

s32 vector2s16_slot_01(s32 effect) {
    M2C_UNK effect_free();

    /* Deleting destructor in slot 01 of the BoardPos / Vector2<s16> vtable: hand
     * the object handle back to the effect arena, then return that same handle.
     * The handle is still in r0, so the argument-less effect_free() call frees it.
     * SAME EXECUTION: vector2s8_slot_01 / vector2u16_slot_01 / vector2u8_slot_01
     * in this file, plus unit_container_effect_delete and
     * movie_vram_transfer_slot_01, compile to this exact stmdb/mov/bl/mov/ldmia
     * body. */
    effect_free();
    return effect;
}

void vector2s8_init(Vector2s8 *vec) {
    extern M2C_UNK g_vector2s8_vtable;

    /* Zero a tagged s8 two-component vector: install g_vector2s8_vtable and clear
     * both component bytes. SAME EXECUTION: vector2u8_init, vector3u8_init and
     * color3_init use this install-vtable-then-zero-components skeleton on their
     * own vtables; vector2s8_init_xy writes the same layout with caller-supplied bytes. */
    vec->vtable = &g_vector2s8_vtable;
    vec->x = 0;
    vec->y = 0;
}

void vector2s8_init_xy(Vector2s8 *vec, s8 x, s8 y) {
    extern M2C_UNK g_vector2s8_vtable;

    /* Construct a tagged s8 vector: install g_vector2s8_vtable and store the two
     * caller-supplied component bytes at +4/+5. NOTE (same execution):
     * init_byte_board_pos writes the same layout with g_byte_board_pos_vtable. */
    vec->vtable = &g_vector2s8_vtable;
    vec->x = x;
    vec->y = y;
}

s32 vector2s8_slot_01(s32 self) {
    /* Deleting destructor (vtable slot 1) for a Vector2s8 effect: free the object
     * with effect_free (called with no explicit argument: the pointer is left in
     * r0) and return the original pointer. NOTE (same execution): byte-identical
     * to vector2s16_slot_01, vector2u16_slot_01 and vector2u8_slot_01 in this
     * file, and to unit_container_effect_delete and movie_vram_transfer_slot_01. */
    effect_free();
    return self;
}

void vector2u16_init(Vector2u16 *vec, s16 x, s16 y) {
    extern M2C_UNK g_vector2u16_vtable;

    /* Initialise a tagged 16-bit 2D vector: install the Vector2u16 vtable at +0
     * and store both signed components. NOTE (same execution): make_board_pos
     * writes the same vtable + two s16 stores with a different vtable, and
     * vector2s8_init / vector2u8_init use the same skeleton with byte components. */
    vec->vtable = &g_vector2u16_vtable;
    vec->x = x;
    vec->y = y;
}

/* Deleting destructor (vtable slot 1) for Vector2u16: release the object through
 * the effect arena's operator delete and return the same `self` pointer, so the
 * slot can act as a destructor returning `this`.
 * NOTE (same execution): vector2s16_slot_01, vector2s8_slot_01, vector2u8_slot_01
 * and vector3u8_slot_01 (this file), rect2u16_slot_01 and rect2u8_slot_01
 * (main_020F0ACC.c) and unit_container_effect_delete all call effect_free and
 * return their argument unchanged. */
s32 vector2u16_slot_01(s32 self) {
    effect_free();
    return self;
}

void vector2u8_init(ByteBoardPos *pos) {
    extern M2C_UNK g_byte_board_pos_vtable;

    /* Zero a tagged 2-byte board vector: install the shared byte-board-pos vtable
     * at +0 and clear both tile bytes. NOTE (same execution): vector2s8_init,
     * vector3u8_init and color3_init use this identical install-vtable-then-zero-
     * components skeleton on their own vtables; init_byte_board_pos and
     * vector2s8_init_xy write the same layout with caller-supplied coordinates. */
    pos->vtable = &g_byte_board_pos_vtable;
    pos->x = 0;
    pos->y = 0;
}

/* Initialise a tagged byte board position: install the shared byte-board-pos vtable
 * at +0 and store the two tile coordinates as bytes at +4/+5.
 * NOTE (same execution): vector2s8_init_xy writes the same vtable/x/y layout with
 * g_vector2s8_vtable, and vector2u8_init / copy_byte_board_pos use the same
 * install-vtable skeleton on this ByteBoardPos layout. */
void init_byte_board_pos(ByteBoardPos *pos, u8 x, u8 y) {
    extern M2C_UNK g_byte_board_pos_vtable;
    pos->vtable = &g_byte_board_pos_vtable;
    pos->x = x;
    pos->y = y;
}

void copy_byte_board_pos(ByteBoardPos *dst, const ByteBoardPos *src) {
    extern M2C_UNK g_byte_board_pos_vtable;

    /* Initialise dst as a tagged ByteBoardPos (shared vector2u8/ByteBoardPos vtable
     * at +0) and copy its two tile bytes from src. NOTE (same execution):
     * init_byte_board_pos installs this same vtable with caller-supplied coordinates,
     * and board_pos_copy / func_020f2a68 run the same install-vtable + copy-two-coords
     * shape on a 16-bit BoardPos using g_board_pos_vtable instead. */
    dst->vtable = &g_byte_board_pos_vtable;
    dst->x = src->x;
    dst->y = src->y;
}

s32 board_pos_adjacent(const ByteBoardPos *posA, const ByteBoardPos *posB) {
    u8 dx;
    u8 dy;

    /* Return 1 when two tagged board tiles are neighbours (Chebyshev distance 1),
     * 0 when they are the same tile or more than one step apart.
     * NOTE (same execution): no byte-identical whole-function twin; the Manhattan-distance
     * helpers in main_0206C7A0.c / main_02076F94.c use the same +4/+5 byte deltas. */
    dx = abs_i32(posA->x - posB->x);
    dy = abs_i32(posA->y - posB->y);
    if ((dx == 0) && (dy == 0)) {
        return 0;
    }
    if (((u32)dx <= 1U) && ((u32)dy <= 1U)) {
        return 1;
    }
    return 0;
}

void board_pos_distance_sq(s32 *out, const ByteBoardPos *posA, const ByteBoardPos *posB) {
    M2C_UNK fx_mul12(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_add(M2C_UNK, M2C_UNK *, M2C_UNK *);
    s32 abs_i32(s32);
    s32 dxFx;
    s32 dyFx;
    M2C_UNK dxSq;
    M2C_UNK dySq;

    /* Write the squared Euclidean distance between two board tiles to *out as a
     * Q12 fixed-point value: (|posA.x-posB.x| << FX_SHIFT)^2 plus the y term.
     * NOTE (same execution): no byte-identical whole-function twin;
     * fx_vec2_length_sq sums the same two squares over an FxVec2's +4/+8 words. */
    dxFx = abs_i32(posA->x - posB->x) << FX_SHIFT;
    dyFx = abs_i32(posA->y - posB->y) << FX_SHIFT;
    fx_mul12(&dxSq, &dxFx, &dxFx);
    fx_mul12(&dySq, &dyFx, &dyFx);
    fx_add((M2C_UNK)out, &dxSq, &dySq);
}

/* Deleting destructor (vtable slot 1) for a tagged vector2u8 / ByteBoardPos
 * effect: release it back to the effect arena with effect_free (no explicit
 * argument, the pointer is still in r0) and return that same pointer.
 * NOTE (same execution): vector2s16_slot_01, vector2s8_slot_01,
 * vector2u16_slot_01 and vector3u8_slot_01 in this file, rect2u8_slot_01
 * (main_020F0ACC.c) and unit_container_effect_delete all free the handle held
 * in r0 with this exact save-in-r4 -> effect_free() -> return-self body. */
s32 vector2u8_delete(s32 self) {
    effect_free();
    return self;
}

void vector3u8_init(void *color) {
    extern M2C_UNK g_color3_vtable;

    /* Zero a colour triple: install the shared g_color3_vtable at +0 and clear the
     * three s8 channels at +4/+5/+6. NOTE (same execution): color3_init writes the
     * same vtable and channels with caller-supplied values, while vector2u8_init and
     * vector2s8_init use this identical zero-init skeleton on their own vtables. */
    M2C_FIELD(color, M2C_UNK **, 0) = &g_color3_vtable;
    M2C_FIELD(color, s8 *, COLOR3_R_OFF) = 0;
    M2C_FIELD(color, s8 *, COLOR3_G_OFF) = 0;
    M2C_FIELD(color, s8 *, COLOR3_B_OFF) = 0;
}

void color3_init(void *color, s8 r, s8 g, s8 b) {
    extern M2C_UNK g_color3_vtable;

    /* Initialise a colour triple: install the shared g_color3_vtable at +0 and write
     * the caller's red/green/blue s8 channels at +4/+5/+6 (COLOR3_R_OFF/G_OFF/B_OFF).
     * NOTE (same execution): color3_init is the same constructor used in every effect's
     * white-colour setup; vector3u8_init writes the same vtable and three channels with zeros. */
    M2C_FIELD(color, M2C_UNK **, 0) = &g_color3_vtable;
    M2C_FIELD(color, s8 *, COLOR3_R_OFF) = r;
    M2C_FIELD(color, s8 *, COLOR3_G_OFF) = g;
    M2C_FIELD(color, s8 *, COLOR3_B_OFF) = b;
}

s32 vector3u8_slot_01(s32 block) {
    /* Deleting destructor (vtable slot 1) for a tagged vector3u8 / Colour3 effect
     * block: release it back to the effect arena with effect_free and return it
     * (the block is still in r0 for the argument-less call). SAME EXECUTION:
     * vector2s16_slot_01, vector2s8_slot_01, vector2u16_slot_01 and vector2u8_slot_01
     * in this file run the identical free-then-return skeleton, as do
     * unit_container_effect_delete and movie_vram_transfer_slot_01. */
    effect_free();
    return block;
}

/* Sets the message-comm action word (MSG_COMM_ACTION, +16 of gMsgCommState)
 * to `action`, moving the state machine into the requested MsgCommAction phase.
 * NOTE (same execution): vblank_callback_set, fs_set_initialized,
 * date_time_input_result_set and gx_emit_flags_set store one s32 field of a
 * global through the same address-load / str / bx-lr skeleton; only the global
 * and its field offset differ. */
void MsgComm_SetAction(s32 action) {
    extern M2C_UNK gMsgCommState;
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION) = action;
}

M2C_UNK MsgComm_RecordErrorIfActive(errorCode)
s32 errorCode;
{
    extern M2C_UNK gMsgCommState;

    /* Record a comm error code, but only while the action has not already reached
     * a terminal failure state (abort = 9, end-session failure = 10); the unsigned
     * range test keeps an earlier error from being overwritten.
     * SAME EXECUTION: no whole-function twin; msg_comm_request_member_scan uses the
     * same unsigned-range test on actions 4..6 for its in-flight guard. */
    if ((u32)(M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION) - MSG_COMM_ACTION_ABORT) > 1U) {
        M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ERROR) = errorCode;
    }
}

s32 MsgComm_SubmitScan(void) {
    s32 fs_cmd7_submit(M2C_UNK *callback, M2C_UNK *request);
    extern M2C_UNK gMsgCommScanRequest;
    extern M2C_UNK msg_comm_scan_submit_callback;

    /* Enter action 3 and queue FS command 7 (the wireless message-record scan) with the
     * scan-request block and its completion callback. Return 1 when the submit is accepted;
     * otherwise record an error, enter the abort action and return 0.
     * NOTE (same execution): shares the action-3 / submit / acceptance-check / error-and-action
     * tail with MsgComm_SubmitSessionStart (different FS command and failure action) and the
     * same success/error boolean shape as MsgComm_StartPendingSend and the other MsgComm_Submit* helpers. */
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd7_submit(&msg_comm_scan_submit_callback, &gMsgCommScanRequest) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    return 0;
}

/* Completion callback for the fs-cmd7 message-record scan submission: a packet error
 * aborts, otherwise a filtered scan is submitted when the optional pre-filter is
 * installed and a member scan is started when it is not, aborting if that fails.
 * NOTE (same execution): no byte-identical twin; it shares the async-completion pattern
 * with msg_comm_transfer_refresh_callback and msg_comm_session_start_callback (session start), which differ
 * in their error tails and in the follow-up request each one makes. */
void msg_comm_scan_submit_callback(void *packet) {
    s32 msg_comm_filter_scan_request(void);
    s32 msg_comm_request_member_scan(void);
    M2C_UNK MsgComm_RecordErrorIfActive();
    extern M2C_UNK gMsgCommState;

    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    if (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_REQUEST_FILTER) != 0) {
        if (msg_comm_filter_scan_request() != 0) {
            return;
        }
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    if (msg_comm_request_member_scan() != 0) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}

/* Run an installed scan-request pre-filter and queue the filtered message-comm scan
 * (fs-cmd20): enter MSG_COMM_ACTION_3, call the s32 (*)(void *, void *) filter installed
 * at MSG_COMM_SCAN_REQUEST_FILTER with the scratch buffer and the scan request, submit
 * its result as the comm type with msg_comm_filter_scan_request_callback as completion,
 * and report 1 on acceptance; on failure record an error, go to MSG_COMM_ACTION_ABORT
 * and report 0.
 * NOTE (same execution): msg_comm_filter_scan_result is the same code with the result
 * filter offset (MSG_COMM_SCAN_RESULT_FILTER) and gMsgCommScanResultBuf. */
s32 msg_comm_filter_scan_request(void) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    s32 fs_cmd20_submit(void *, s32, void *);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK data_02158b40;
    extern M2C_UNK gMsgCommScanRequest;
    extern M2C_UNK msg_comm_filter_scan_request_callback;
    s32 (*filter)(void *, void *);

    MsgComm_SetAction(MSG_COMM_ACTION_3);
    filter = M2C_FIELD(&gMsgCommState, s32(**)(void *, void *), MSG_COMM_SCAN_REQUEST_FILTER);
    if (fs_cmd20_submit(&msg_comm_filter_scan_request_callback, filter(&data_02158b40, &gMsgCommScanRequest), &data_02158b40) == 2) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    return 0;
}

void msg_comm_filter_scan_request_callback(void *packet) {
    s32 msg_comm_request_member_scan();

    /* Completion callback for the fs-cmd20 filtered scan-request submission: a packet
     * error records an error and aborts; a clean packet starts a member scan and aborts
     * only if that submission fails.
     * NOTE (same execution): byte-identical in shape to the filtered scan-result
     * callback (msg_comm_filter_scan_result_callback), which follows up with MsgComm_RequestScanResult instead. */
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    if (msg_comm_request_member_scan() != 0) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}

s32 msg_comm_request_member_scan(void) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    s32 msg_comm_submit_member_scan(void *);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK MsgComm_MemberHandler;

    /* Queue a wireless member scan (fs-cmd8 with MsgComm_MemberHandler) unless the
     * action is already one of the in-flight 4/5/6 states. On acceptance reset the
     * session id and seed the member mask to 1; on rejection flag an error.
     * NOTE (same execution): MsgComm_RequestResult guards on the same actions 4/5/6,
     * but submits a different request, so there is no byte-identical twin. */
    if ((u32)(M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION) - MSG_COMM_ACTION_4) <= 2U) {
        return 1;
    }
    if (msg_comm_submit_member_scan(&MsgComm_MemberHandler) != MSG_COMM_PROBE_ACCEPTED) {
        MsgComm_RecordErrorIfActive();
        return 0;
    }
    M2C_FIELD(&gMsgCommState, s16 *, MSG_COMM_SESSION_ID) = 0;
    M2C_FIELD(&gMsgCommState, s16 *, MSG_COMM_MEMBER_MASK) = 1;
    return 1;
}

/* Handle an fs-command-8 message-UI comm notification: a nonzero event id
 * aborts, kind 0 asks for a fresh result scan, kind 7 adds the member indexed
 * at +16 to the member mask at gMsgCommState+10 and kind 9 removes it (both
 * notify the callback stored at +24), and the remaining kinds are ignored.
 *
 * No function shares this execution: MsgComm_ResultHandler and
 * MsgComm_EventHandler are the sibling packet handlers, but they take a
 * different packet layout and are registered through MsgComm_SubmitCmd14 instead. */
void MsgComm_MemberHandler(void *packet) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    s32 fs_cmd13_submit(s32, u16);
    s32 MsgComm_RequestResult(void);
    extern M2C_UNK gMsgCommState;
    s32 (*callback)(void *);
    u16 eventId, memberMask;
    s32 notifyKind;

    memberMask = 1 << M2C_FIELD(packet, u16 *, 16);
    eventId = M2C_FIELD(packet, u16 *, 2);
    if (eventId) {
        MsgComm_RecordErrorIfActive(eventId);
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    notifyKind = M2C_FIELD(packet, u16 *, 8);
    if (notifyKind > MSG_COMM_MEMBER_ADD) {
        goto gt7;
    }
    if (notifyKind >= MSG_COMM_MEMBER_ADD) {
        goto seven;
    }
    if (notifyKind > 2) {
        return;
    }
    if (notifyKind < 0) {
        return;
    }
    if (notifyKind == MSG_COMM_MEMBER_SCAN) {
        goto zero;
    }
    if (notifyKind <= 2) {
        return;
    }
    return;
gt7:
    if (notifyKind > MSG_COMM_MEMBER_REMOVE) {
        goto gt9;
    }
    if (notifyKind == MSG_COMM_MEMBER_REMOVE) {
        goto nine;
    }
    return;
gt9:
    if (notifyKind <= MSG_COMM_MEMBER_IGNORE) {
        return;
    }
    return;
seven:
    callback = M2C_FIELD(&gMsgCommState, s32(**)(void *), 36);
    if (callback && callback(packet) == 0) {
        if (fs_cmd13_submit(0, M2C_FIELD(packet, u16 *, 16)) != 2) {
            MsgComm_RecordErrorIfActive();
            MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        }
        return;
    }
    M2C_FIELD(&gMsgCommState, u16 *, 10) = M2C_FIELD(&gMsgCommState, u16 *, 10) | memberMask;
    callback = M2C_FIELD(&gMsgCommState, s32(**)(void *), 24);
    if (callback) {
        callback(packet);
    }
    return;
nine:
    M2C_FIELD(&gMsgCommState, u16 *, 10) = M2C_FIELD(&gMsgCommState, u16 *, 10) & ~memberMask;
    callback = M2C_FIELD(&gMsgCommState, s32(**)(void *), 24);
    if (callback) {
        callback(packet);
    }
    return;
zero:
    if (MsgComm_RequestResult() == 0) {
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    }
}

/* Request a fresh comm result scan unless the state machine is already in one
 * of the in-flight actions 4/5/6. A queued submission reports success; a failed
 * one flags an error and reports failure.
 *
 * Same execution: the submission tail (MsgComm_SubmitCmd14 + error handling) matches
 * MsgComm_RequestEventScan, which omits this action-state guard and submits
 * MsgComm_EventHandler instead of MsgComm_ResultHandler. */
s32 MsgComm_RequestResult(void) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    s32 MsgComm_SubmitCmd14(void *, void *, u16, void *, s32, s32);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommCmd14AuxBuf;
    extern M2C_UNK gMsgCommCmd14DataBuf;
    extern M2C_UNK MsgComm_ResultHandler;
    s32 state = M2C_FIELD(&gMsgCommState, s32 *, 16);

    if (state != MSG_COMM_ACTION_4) {
        if (state != MSG_COMM_ACTION_6) {
            if (state != MSG_COMM_ACTION_5) {
                goto proceed;
            }
        }
    }
    return 1;
proceed:
    MsgComm_SetAction(MSG_COMM_ACTION_4);
    if (MsgComm_SubmitCmd14(&MsgComm_ResultHandler, &gMsgCommCmd14DataBuf, (u16)M2C_FIELD(&gMsgCommState, s32 *, 52), &gMsgCommCmd14AuxBuf,
                      (u16)M2C_FIELD(&gMsgCommState, s32 *, 56), 1) == 2)
        return 1;
    MsgComm_RecordErrorIfActive();
    return 0;
}

/* Handle a message-UI wireless comm result packet on the scan/transfer path:
 * a nonzero event id aborts, while result type 10 drives the comm state machine
 * (request action 6, start a peer scan, or invoke the stored callback).
 *
 * Same execution: MsgComm_EventHandler is the near-identical sibling registered
 * through the same fs_cmd14 path; it ignores harmless events and checks comm
 * modes 3/5, where this handler aborts on any event and checks modes 2/4. */
void MsgComm_ResultHandler(void *packet) {
    s32 MsgComm_StartSend(void);
    s32 MsgComm_GetRecordTag(void);
    s32 msg_comm_open_stream(void *, s32, u32, s32, s32);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK data_0214fe44;
    extern M2C_UNK gMsgCommReceiveStream;
    s32 result;
    u32 mask;
    u16 resultType;
    if (M2C_FIELD(packet, u16 *, 2)) {
        MsgComm_RecordErrorIfActive();
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    resultType = M2C_FIELD(packet, u16 *, 4);
    switch (resultType - MSG_COMM_RESULT_DATA) {
    case 0: /* MSG_COMM_RESULT_DATA */
        if (M2C_FIELD(&gMsgCommState, s32 *, 40) == 2) {
            if (M2C_FIELD(&gMsgCommState, s32 *, 16) == MSG_COMM_ACTION_4) {
                result = MsgComm_StartSend();
                if (result)
                    return;
                MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
                return;
            }
            if (M2C_FIELD(&gMsgCommState, s32 *, 16) == MSG_COMM_ACTION_6)
                return;
        } else if (M2C_FIELD(&gMsgCommState, s32 *, 40) == 4) {
            mask = ((1U << (MsgComm_GetRecordTag() + 1)) - 1) & 65535;
            if (msg_comm_open_stream(&gMsgCommReceiveStream, 13, mask, 140, (s32)data_0214fe44)) {
                MsgComm_RecordErrorIfActive();
                MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
                return;
            }
            MsgComm_SetAction(MSG_COMM_ACTION_5);
            result = M2C_FIELD(&gMsgCommState, s32 *, 24);
            if (result)
                ((void (*)(void *))result)(packet);
            return;
        }
        MsgComm_SetAction(MSG_COMM_ACTION_4);
        result = M2C_FIELD(&gMsgCommState, s32 *, 24);
        if (result)
            ((void (*)(void *))result)(packet);
        return;
    case 1: /* MSG_COMM_RESULT_11 */
    case 2: /* MSG_COMM_RESULT_12 */
    case 3: /* MSG_COMM_RESULT_13 */
        return;
    default:
        return;
    }
}

/* Unconditionally start a message-comm send: enter the running action and open the
 * send stream on the message-record channel. A rejected stream start records an
 * error and reports 0; an accepted one reports 1.
 * NOTE (same execution): this is exactly the set-action-6 / start-stream / error
 * tail at the end of MsgComm_StartPendingSend, which only adds a pending-state
 * guard in front of it. */
s32 MsgComm_StartSend(void) {
    void MsgComm_SetAction(s32 action);
    s32 msg_comm_start_send_stream(void *stream, s32 channel);
    extern M2C_UNK gMsgCommSendStream;

    MsgComm_SetAction(MSG_COMM_ACTION_6);
    if (msg_comm_start_send_stream(&gMsgCommSendStream, MSG_COMM_SEND_CHANNEL) == 0) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

/* Mode-2 step of MsgComm_Finalize: close gMsgCommSendStream, then queue the fs-cmd16
 * finalize. A failed stream close records an error and reports 0; an accepted queue
 * reports 1; a rejected queue records an error, runs MsgComm_FinalizeCleanup and reports 0.
 * NOTE (same execution): no byte-identical whole-function twin; the submit step
 * msg_comm_submit_finalize_cmd16 is byte-identical to msg_comm_submit_finalize_cmd16_mode3 and
 * MsgComm_SubmitFinalize (only the completion callback differs). */
s32 msg_comm_finalize_send_stream(void) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    s32 msg_comm_submit_finalize_cmd16(void);
    M2C_UNK MsgComm_FinalizeCleanup();
    s32 msg_comm_close_stream_thunk(void *);
    extern M2C_UNK gMsgCommSendStream;

    if (msg_comm_close_stream_thunk(&gMsgCommSendStream) != 0) {
        MsgComm_RecordErrorIfActive();
        return 0;
    }
    if (msg_comm_submit_finalize_cmd16() != 0) {
        return 1;
    }
    MsgComm_FinalizeCleanup();
    return 0;
}

/* Enters MSG_COMM_ACTION_3 and queues the fs-cmd16 finalize request for the mode-2
 * finalize path, returning 1 when the submit is accepted and 0 (recording an error
 * through MsgComm_RecordErrorIfActive) when it is rejected.
 * NOTE (same execution): byte-identical to func_020f3be4 (mode 3) and
 * MsgComm_SubmitFinalize (fs-cmd1); only the completion callback differs. */
s32 msg_comm_submit_finalize_cmd16(void) {
    s32 fs_cmd16_submit(M2C_UNK *);
    extern M2C_UNK msg_comm_mode2_finalize_cmd16_callback;
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (fs_cmd16_submit(&msg_comm_mode2_finalize_cmd16_callback) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

void msg_comm_mode2_finalize_cmd16_callback(void *packet) {
    s32 msg_comm_submit_finalize_cmd9();
    M2C_UNK MsgComm_FinalizeCleanup();

    /* Completion callback for the mode-2 fs-cmd16 finalize request: a packet error
     * records the error and runs the shared finalize cleanup; a clean packet queues
     * the fs-cmd9 finalize step and runs the same cleanup if that queue is rejected.
     * NOTE (same execution): structural twin of msg_comm_mode3_finalize_cmd16_callback
     * in main_020F39D0.c — same packet-error test, follow-up submit and success tail,
     * differing only in the cleanup call and the follow-up command. */
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        MsgComm_FinalizeCleanup();
        return;
    }
    if (msg_comm_submit_finalize_cmd9() != 0) {
        return;
    }
    MsgComm_FinalizeCleanup();
}

s32 msg_comm_submit_finalize_cmd9(void) {
    s32 fs_cmd9_submit(M2C_UNK *);
    extern M2C_UNK msg_comm_finalize_cmd9_callback;

    /* Queue the fs-cmd9 message-comm finalize command with msg_comm_finalize_cmd9_callback
     * as its completion callback: report 1 on an accepted submit, otherwise record an
     * error and report 0. NOTE (same execution): the submit / acceptance-check / error
     * tail is shared with msg_comm_submit_finalize_cmd16 and the other MsgComm_Submit*
     * helpers; only the FS command number and the completion callback differ. */
    if (fs_cmd9_submit(&msg_comm_finalize_cmd9_callback) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

void msg_comm_finalize_cmd9_callback(void *packet) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    /* Completion callback for the fs-cmd9 message-comm finalize request: a packet
     * event/error records the comm error, a clean packet moves the transfer to
     * action 1. NOTE (same execution): byte-identical to
     * msg_comm_mode3_finalize_callback (main_020F39D0.c) — same u16 packet-event
     * test, error branch and MsgComm_SetAction(1) success tail. */
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_1);
}

/* Start a wireless message-record transfer: enter action 2, install the receive
 * callback and 1-based peer index (0 = auto-select), prime the request's member
 * mask, and copy the caller's 6-byte message key (or default it all to 255).
 * The request is queued through MsgComm_SubmitTransfer: success reports 1,
 * failure sets action 9 and reports 0.
 *
 * Same execution: the submit/abort tail (call MsgComm_SubmitTransfer, report 1
 * on success, else MsgComm_SetAction(MSG_COMM_ACTION_ABORT) and report 0) is the
 * same finalize pattern used by MsgComm_RequestResult, MsgComm_SubmitScan and
 * MsgComm_RequestEventScan; only the request block filled here differs. */
s32 MsgComm_RequestTransfer(void (*callback)(void *), void *key, s16 peerIndex) {
    s32 MsgComm_SubmitTransfer(void);
    M2C_UNK mem_fill_bytes(void *, s32, s32);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommTransferRequest;
    extern M2C_UNK gMsgCommTransferKey;

    MsgComm_SetAction(MSG_COMM_ACTION_2);
    M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_TRANSFER_CALLBACK) = (s32)callback;
    M2C_FIELD(&gMsgCommState, s16 *, MSG_COMM_PEER_INDEX) = peerIndex;
    M2C_FIELD(&gMsgCommTransferRequest, s16 *, MSG_COMM_XFER_MEMBER_MASK) = 1;
    M2C_FIELD(&gMsgCommState, s16 *, MSG_COMM_TRANSFER_PENDING) = 0;
    if (key != NULL) {
        M2C_FIELD(&gMsgCommTransferRequest, u16 *, MSG_COMM_XFER_KEY + 4) = M2C_FIELD(key, u16 *, 4);
        M2C_FIELD(&gMsgCommTransferRequest, u16 *, MSG_COMM_XFER_KEY + 2) = M2C_FIELD(key, u16 *, 2);
        M2C_FIELD(&gMsgCommTransferRequest, u16 *, MSG_COMM_XFER_KEY + 0) = M2C_FIELD(key, u16 *, 0);
    } else {
        mem_fill_bytes(&gMsgCommTransferKey, 255, 6);
    }
    if (MsgComm_SubmitTransfer() != 0) {
        return 1;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    return 0;
}

u32 __clz(u32);
u32 __builtin_clz(u32);
#pragma asm_intrinsic(__builtin_clz)
u32 __builtin_arm_clz(u32);
u32 CLZ(u32);
u32 __cntlzw(u32);
#pragma asm_intrinsic(__clz)
s32 func_020f33bc(void) {
    u16 MsgComm_GetMemberMask(void);
    M2C_UNK mem_fill_bytes(void *, s32, s32);
    u16 MsgComm_ComputeTransferValue(void);
    s32 fs_cmd38_submit(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK func_020f34dc;
    extern M2C_UNK gMsgCommState, gMsgCommTransferRequest, gMsgCommTransferBuf, data_02158bd4;
    u32 shift, bits;
    u32 status = MsgComm_GetMemberMask();
    s32 result;
    if (status == 32768) {
        MsgComm_RecordErrorIfActive(3);
        return 0;
    }
    if (status == 0) {
        MsgComm_RecordErrorIfActive(22);
        return 0;
    }
    if (M2C_FIELD(&gMsgCommState, u16 *, 8) == 0) {
        bits = M2C_FIELD(&gMsgCommTransferRequest, u16 *, 6);
        shift = 32 - __clz(~bits & (bits - 1));
        shift = shift + 1;
        do {
            shift++;
            if (shift > 16) {
                shift = 1;
            }
        } while (!(status & (1 << (shift - 1))));
        M2C_FIELD(&gMsgCommTransferRequest, u16 *, 6) = (u16)(1 << (shift - 1));
    } else {
        shift = M2C_FIELD(&gMsgCommState, u16 *, 8);
        M2C_FIELD(&gMsgCommTransferRequest, u16 *, 6) = (u16)(1 << (shift - 1));
    }
    M2C_FIELD(&gMsgCommTransferRequest, u16 *, MSG_COMM_XFER_VALUE) = MsgComm_ComputeTransferValue();
    M2C_FIELD(&gMsgCommTransferRequest, u32 *, 0) = (u32)&gMsgCommTransferBuf;
    M2C_FIELD(&gMsgCommTransferRequest, u16 *, 4) = 1024;
    M2C_FIELD(&gMsgCommTransferRequest, u16 *, 16) = 1;
    M2C_FIELD(&gMsgCommTransferRequest, u16 *, 18) = 0;
    mem_fill_bytes(&data_02158bd4, 255, 32);
    result = fs_cmd38_submit(&func_020f34dc, &gMsgCommTransferRequest);
    if (result == 2) {
        return 1;
    }
    MsgComm_RecordErrorIfActive(result);
    return 0;
}
void func_020f34dc(void *arg0) {
    M2C_UNK MsgComm_RecordErrorIfActive();
    void MsgComm_SetAction(s32);
    s32 msg_comm_request_transfer_refresh(void);
    void invalidate_dcache_range(void *, s32);
    s32 msg_comm_item_is_message(void *);
    void msl_memcpy(void *, void *, s32);
    s32 func_020f33bc(void);
    extern M2C_UNK gMsgCommState, gMsgCommTransferBuf, gMsgCommScanRequest, gMsgCommScanResultBuf;
    void *item;
    void *i;
    void *yes;
    void *no;
    void *base;
    void *found;
    void (*callback)(void *);

    base = arg0;
    if (*(u16 *)((u8 *)base + 2)) {
        MsgComm_RecordErrorIfActive();
        MsgComm_SetAction(9);
        return;
    }
    if (M2C_FIELD(&gMsgCommState, s32 *, 16) != 2) {
        M2C_FIELD(&gMsgCommState, u16 *, 6) = 0;
        if (msg_comm_request_transfer_refresh())
            return;
        MsgComm_SetAction(9);
        return;
    }
    if (*(u16 *)((u8 *)base + 8) != 4 && *(u16 *)((u8 *)base + 8) == 5) {
        if (*(u16 *)((u8 *)base + 14))
            invalidate_dcache_range(&gMsgCommTransferBuf, 1024);
        item = 0;
        found = 0;
        i = found;
        yes = (void *)1;
        no = found;
        goto check;
    loop:
        item = *(void **)((u8 *)base + ((s32)i << 2) + 16);
        if (M2C_FIELD(&gMsgCommState, u32 *, 28) && msg_comm_item_is_message(item)) {
            callback = M2C_FIELD(&gMsgCommState, void (**)(void *), 72);
            if (callback)
                callback(item);
        } else {
            void *valid = no;
            if (*(u16 *)((u8 *)item + 60) >= 16) {
                if (*(u16 *)((u8 *)item + 64) == 1)
                    valid = yes;
            }
            if (!valid)
                goto next;
            if (*(u32 *)((u8 *)item + 68) != M2C_FIELD(&gMsgCommScanRequest, u32 *, 8) ||
                ((*(volatile u8 *)((u8 *)item + 75)) & 3) != 1)
                goto next;
            msl_memcpy(item, &gMsgCommScanResultBuf, 192);
            found = (void *)1;
            goto done;
        }
    next:
        i = (void *)((s32)i + 1);
    check:
        if ((s32)i < *(u16 *)((u8 *)base + 14))
            goto loop;
    done:
        if (found) {
            callback = M2C_FIELD(&gMsgCommState, void (**)(void *), 72);
            if (callback)
                callback(&gMsgCommScanResultBuf);
            if (M2C_FIELD(&gMsgCommState, u16 *, 6)) {
                if (msg_comm_request_transfer_refresh())
                    return;
                MsgComm_SetAction(9);
                return;
            }
        }
    }
    if (func_020f33bc())
        return;
    MsgComm_SetAction(9);
}
s32 MsgComm_CancelTransfer(void) {
    extern M2C_UNK gMsgCommState;

    /* Abort an in-progress message-record transfer: only in MSG_COMM_ACTION_2,
     * clear MSG_COMM_TRANSFER_PENDING, switch to MSG_COMM_ACTION_3 and report 1;
     * report 0 for any other action.
     * NOTE (same execution): no byte-identical whole-function twin; the action-2
     * branches of MsgComm_Finalize (main_020F39D0.c) and func_020f4490 use this
     * same guard, and msg_comm_transfer_refresh_callback clears the same
     * MSG_COMM_TRANSFER_PENDING flag with an identical halfword store. */
    if (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION) != MSG_COMM_ACTION_2) {
        return 0;
    }
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_TRANSFER_PENDING) = 0;
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    return 1;
}

s32 msg_comm_request_transfer_refresh(void) {
    s32 fs_cmd11_submit(M2C_UNK *);
    extern M2C_UNK msg_comm_transfer_refresh_callback;

    /* Queue an fs-cmd11 transfer refresh with msg_comm_transfer_refresh_callback
     * as the completion callback. Return 1 on MSG_COMM_SUBMIT_ACCEPTED, otherwise
     * record an error and return 0.
     * NOTE (same execution): msg_comm_submit_finalize_cmd9 (this file) and the
     * MsgComm_Submit* helpers share this submit/check/error boolean shape; they
     * differ only in the FS command and callback queued. */
    if (fs_cmd11_submit(&msg_comm_transfer_refresh_callback) == MSG_COMM_SUBMIT_ACCEPTED) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

/* Completion callback for the fs-cmd11 refresh queued after a transfer found no
   usable record: a nonzero packet error aborts; otherwise set action 1, clear
   MSG_COMM_TRANSFER_PENDING, and resubmit the scan-result request (running
   msg_comm_filter_scan_result first when a filter is installed), ending in
   MSG_COMM_ACTION_ABORT.
   NOTE: no byte-identical twin; it shares the async-completion pattern of
   msg_comm_scan_submit_callback and msg_comm_session_start_callback, which differ in their error tails. */
void msg_comm_transfer_refresh_callback(void *packet) {
    s32 msg_comm_filter_scan_result(void);
    s32 MsgComm_RequestScanResult(void);
    M2C_UNK MsgComm_RecordErrorIfActive(void);
    extern M2C_UNK gMsgCommState;

    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_1);
    if (M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_TRANSFER_PENDING) == 0) {
        return;
    }
    M2C_FIELD(&gMsgCommState, u16 *, MSG_COMM_TRANSFER_PENDING) = 0;
    if (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_RESULT_FILTER) != 0) {
        if (msg_comm_filter_scan_result() != 0) {
            return;
        }
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    if (MsgComm_RequestScanResult() != 0) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}

/* Run the installed scan-result filter and queue the filtered message-comm scan
 * result (fs-cmd20): enter MSG_COMM_ACTION_3, call the filter installed at
 * MSG_COMM_SCAN_RESULT_FILTER with the scratch record and gMsgCommScanResultBuf,
 * submit its result as the comm type with msg_comm_filter_scan_result_callback
 * as completion, and report 1 on acceptance; on failure record an error, go to
 * MSG_COMM_ACTION_ABORT and report 0.
 * NOTE (same execution): msg_comm_filter_scan_request in this file is the same
 * code with the request filter offset (MSG_COMM_SCAN_REQUEST_FILTER) and
 * gMsgCommScanRequest. */
s32 msg_comm_filter_scan_result(void) {
    s32 fs_cmd20_submit(void *, s32, void *);
    M2C_UNK MsgComm_RecordErrorIfActive(void);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommFilterScratch;
    extern M2C_UNK gMsgCommScanResultBuf;
    extern M2C_UNK msg_comm_filter_scan_result_callback;
    s32 (*filter)(void *, void *);

    MsgComm_SetAction(MSG_COMM_ACTION_3);
    filter = M2C_FIELD(&gMsgCommState, s32(**)(void *, void *), MSG_COMM_SCAN_RESULT_FILTER);
    if (fs_cmd20_submit(&msg_comm_filter_scan_result_callback, filter(&gMsgCommFilterScratch, &gMsgCommScanResultBuf), &gMsgCommFilterScratch) == 2) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
    return 0;
}

void msg_comm_filter_scan_result_callback(void *packet) {
    s32 MsgComm_RequestScanResult(void);

    /* Completion callback for the fs-cmd20 filtered scan-result submission: a packet
     * error records an error and aborts; a clean packet requests a fresh scan result and
     * aborts only if that submission fails.
     * NOTE (same execution): byte-identical in shape to msg_comm_filter_scan_request_callback
     * in this file, which follows up with a member scan instead of MsgComm_RequestScanResult. */
    if (M2C_FIELD(packet, u16 *, MSG_COMM_PACKET_EVENT) != 0) {
        MsgComm_RecordErrorIfActive();
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    if (MsgComm_RequestScanResult() != 0) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}

/* Requests an fs-cmd12 scan-result registration when no result/scan action is already
 * pending (actions 4/5/6), selecting the custom result path when a scan-result filter
 * is installed; reports 1 when the request is submitted or already in flight, else
 * records an error and reports 0.
 * Same execution: the submit/abort tail matches MsgComm_RequestResult and
 * MsgComm_RequestEventScan; only the submitted FS command differs. */
s32 MsgComm_RequestScanResult(void) {
    s32 fs_cmd12_submit(void *, void *, void *, s32, s32);
    M2C_UNK MsgComm_RecordErrorIfActive(void);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommScanSubmitDesc;
    extern M2C_UNK gMsgCommScanResultBuf;
    extern M2C_UNK MsgComm_ScanResultHandler;
    s32 action;
    u16 customResultPath;

    action = M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_ACTION);
    if (action == MSG_COMM_ACTION_4 || action == MSG_COMM_ACTION_6 || (u32)action == MSG_COMM_ACTION_5) {
        return 1;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_3);
    if (M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_RESULT_FILTER) != 0) {
        customResultPath = 1;
    } else {
        customResultPath = 0;
    }
    if (fs_cmd12_submit(&MsgComm_ScanResultHandler, &gMsgCommScanResultBuf, &gMsgCommScanSubmitDesc, 1, customResultPath) == 2) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}

/* Handle a message-UI scan-result packet (the callback submitted by
 * MsgComm_RequestScanResult on the scan/transfer path). A nonzero event id at +2 is
 * reported as an error and aborts, except event 1 which advances to action 8;
 * the notify kind at +8 starts a fresh event scan on kind 7 (recording the
 * peer's scan code from +10 into gMsgCommState+0), reports error 20 on kind 9,
 * and ignores kinds 6/8/26.
 *
 * No byte-identical twin: this is a sibling of MsgComm_EventHandler,
 * MsgComm_ResultHandler and MsgComm_MemberHandler, but it uses its own packet
 * layout (event id at +2, notify kind at +8, scan code at +10) and is
 * submitted through fs_cmd12_submit rather than fs_cmd14/fs_cmd8. */
void MsgComm_ScanResultHandler(u16 *packet) {
    extern M2C_UNK gMsgCommState;
    u16 value = packet[1];

    if (value != MSG_COMM_EVT_NONE) {
        ((void (*)(s32))MsgComm_RecordErrorIfActive)(value);
        value = packet[1];
        if (value == MSG_COMM_SCAN_EVT_12) {
            MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        } else if (value == MSG_COMM_SCAN_EVT_11) {
            MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        } else if (value == MSG_COMM_SCAN_EVT_ADVANCE) {
            MsgComm_SetAction(MSG_COMM_ACTION_8);
        } else {
            MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        }
        return;
    }
    value = packet[4];
    if (value == MSG_COMM_SCAN_NOTIFY_8) {
        return;
    }
    if (value == MSG_COMM_SCAN_NOTIFY_7) {
        MsgComm_SetAction(MSG_COMM_ACTION_4);
        if (MsgComm_RequestEventScan() == 0) {
            MsgComm_SetAction(MSG_COMM_ACTION_3);
            return;
        }
        M2C_FIELD(&gMsgCommState, u16 *, 0) = packet[5];
        return;
    }
    if (value == MSG_COMM_SCAN_NOTIFY_6) {
        return;
    }
    if (value == MSG_COMM_SCAN_NOTIFY_9) {
        ((void (*)(s32))MsgComm_RecordErrorIfActive)(20);
        MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
        return;
    }
    if (value == MSG_COMM_SCAN_NOTIFY_26) {
        return;
    }
    MsgComm_SetAction(MSG_COMM_ACTION_ABORT);
}

s32 MsgComm_RequestEventScan(void) {
    s32 MsgComm_SubmitCmd14(void *, void *, u16, void *, s32, s32);
    M2C_UNK MsgComm_RecordErrorIfActive(void);
    extern M2C_UNK gMsgCommState;
    extern M2C_UNK gMsgCommCmd14AuxBuf;
    extern M2C_UNK gMsgCommCmd14DataBuf;
    extern M2C_UNK MsgComm_EventHandler;

    /* Queue the event-scan callback through fs cmd 14, taking the transfer and
     * chunk sizes from gMsgCommState; report 1 if submitted, else flag an error.
     * Same execution: the submit/error tail is shared with MsgComm_RequestResult
     * and MsgComm_RequestScanResult (no byte-identical whole-function twin). */
    if (MsgComm_SubmitCmd14(&MsgComm_EventHandler, &gMsgCommCmd14DataBuf, (u16)M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_SIZE_A), &gMsgCommCmd14AuxBuf,
                      (u16)M2C_FIELD(&gMsgCommState, s32 *, MSG_COMM_SCAN_SIZE_B), 1) == 2) {
        return 1;
    }
    MsgComm_RecordErrorIfActive();
    return 0;
}
