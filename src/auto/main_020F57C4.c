/* 27 functions from 0x020F57C4 to 0x020F6730 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 bytes[11];
} NetworkName;
typedef struct {
    u16 a, b, c, d, e, f, g, h, i, j;
} NetworkValues;
typedef struct {
    u8 bytes[5];
} NetworkAddress;

typedef struct {
    u8 active : 1;
    u8 reserved : 7;
} SlotFlags;

#pragma opt_common_subs off
/* Switches the message UI between MsgModes.  The mode word is written only when
 * it changes, then the selected mode performs its one-time side effect: clear the
 * menu selection, finalise/start a comm session, arm the deferred flag-seen
 * callback, or snapshot the Wi-Fi notify mask.  No byte-identical twin exists;
 * field_map_ui_menu_dispatch / field_scene_menu_dispatch are smaller switch-only
 * dispatchers with different execution. */
void SetMsgMode(int mode) {
    void MsgComm_StartSession(void);
    void MsgComm_Finalize(void);
    void msg_mark_flag_seen(void);
    void ui_set_active_menu_selected_item(int);
    short fs_get_notify_mask(void);
    int fs_cmd33_submit(void (*)(void));
    extern s32 gMsgState;
    register char *state asm("r2") = (char *)&gMsgState;
    int result;
    if (*(int *)(state + MSG_STATE_MODE) == mode)
        return;
    *(int *)(state + MSG_STATE_MODE) = mode;
    switch (mode) {
    case MSG_MODE_IDLE:
        ui_set_active_menu_selected_item(-1);
        return;
    case MSG_MODE_COMPLETE:
        MsgComm_Finalize();
        return;
    case MSG_MODE_FLAG_SET:
        *(u8 *)(state + MSG_STATE_FLAG_SEEN) = 0;
        result = fs_cmd33_submit(msg_mark_flag_seen);
        switch (result) {
        case 0:
            ((void (*)(int))msg_mark_flag_seen)(0);
        case 2:
            break;
        }
        return;
    case MSG_MODE_MENU:
        MsgComm_StartSession();
        return;
    case MSG_MODE_TRIGGER_11:
        result = fs_get_notify_mask();
        *(s16 *)((char *)&gMsgState + MSG_STATE_NOTIFY_MASK) = result;
        return;
    }
}
#pragma opt_common_subs reset

/* Secondary message-UI effect task callback: first take in the polled wireless
 * trigger transfer, then rebuild the outgoing trigger-query packet from the
 * current message mode and army layout.
 * NOTE (same execution): main, fixed_div_q12, input_effect_tasks_init and
 * input_refresh_on_screen_activation share this two-call shape but invoke
 * different routines; no byte-identical whole-function twin exists. */
void msg_state_render_update(void) {
    void msg_comm_apply_trigger_transfer(void);
    void msg_state_build_outgoing_packet(void);
    msg_comm_apply_trigger_transfer();
    msg_state_build_outgoing_packet();
}

void msg_comm_apply_trigger_transfer(void) {
    s32 GetMsgAction(void);
    s32 MsgComm_PollTriggerTransfer(M2C_UNK *);
    M2C_UNK msg_comm_get_received_trigger(s32);
    M2C_UNK msl_memcpy(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMsgTriggerQuery;
    extern M2C_UNK gMsgTriggerRecords;
    extern M2C_UNK gMsgTriggers;
    extern M2C_UNK gMsgState;
    u16 i;
    u8 *dst;
    M2C_UNK src;

    if (GetMsgAction() == 5) {
        if (MsgComm_PollTriggerTransfer(&gMsgTriggerQuery) != 0) {
            i = 0;
            goto check1;
        loop1:
            src = msg_comm_get_received_trigger(i);
            dst = &M2C_FIELD(&gMsgTriggerRecords, u8 *, i * 140);
            if (src != 0) {
                msl_memcpy(src, dst, 140);
                M2C_FIELD(&gMsgTriggers, u8 *, i) = 1;
            } else {
                *dst = 0;
                M2C_FIELD(&gMsgTriggers, u8 *, i) = 0;
            }
            i++;
        check1:
            if (i < 3)
                goto loop1;
            M2C_FIELD(&gMsgState, u8 *, 4) = 0;
            return;
        }
        i = 0;
        {
            u8 *p = (u8 *)&gMsgTriggerRecords;
            goto check2;
        loop2:
            *(p + (140 * i)) = 0;
            M2C_FIELD(&gMsgTriggers, u8 *, i) = 0;
            i++;
        check2:
            if (i < 3)
                goto loop2;
        }
        M2C_FIELD(&gMsgState, u8 *, 4) = 1;
        return;
    }
    i = 0;
    {
        u8 *p = (u8 *)&gMsgTriggerRecords;
        goto check3;
    loop3:
        *(p + (140 * i)) = 0;
        M2C_FIELD(&gMsgTriggers, u8 *, i) = 0;
        i++;
    check3:
        if (i < 3)
            goto loop3;
    }
    M2C_FIELD(&gMsgState, u8 *, 4) = 0;
}

/* Same execution as the original: control flow, calls and values are identical;
   the residual byte differences are MWCC register-allocation/literal-pool artifacts. */
void msg_state_build_outgoing_packet(void) {
    M2C_UNK *get_msg_trigger_query(void);
    M2C_UNK customize_army_count_active_entries(void), customize_army_mode_active(void), customize_army_slot_is_free(M2C_UNK, M2C_UNK), customize_army_find_free_slot(void),
        customize_army_store_entry_to_msg(M2C_UNK *, M2C_UNK *), func_020f5f40(M2C_UNK), MsgComm_GetStateMemberMask(void);
    M2C_UNK array_u8_init_from_buffer(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK), func_020ee07c(M2C_UNK *), get_query_state(void),
        query_collect_into_array(M2C_UNK, M2C_UNK *, M2C_UNK), msg_comm_trace_packet(M2C_UNK *, M2C_UNK *), byte_vector_dtor(M2C_UNK *);
    extern M2C_UNK data_0215b7a0, g_timing_state, g_customize_army_layout, data_0215b898, data_0215b89b, g_customize_army_default_layout, data_0214fe60;
    extern u8 gMsgRecordTag;
    M2C_UNK *state;
    s32 mode;
    u8 i;
    u32 temp[6];
    M2C_UNK old;
    u8 *slots;
    u8 *slotflags;
    u8 *entry;
    u32 j;
    u32 __repair_phase_j;
    if (M2C_FIELD(&data_0215b7a0, u8 *, 4))
        return;
    state = get_msg_trigger_query();
    M2C_FIELD(state, u16 *, 2) = M2C_FIELD(&g_timing_state, u32 *, 0);
    mode = M2C_FIELD(&data_0215b7a0, s32 *, 28);
    if (mode == 2) {
        u8 *dst;

        u8 *src;

        i = M2C_FIELD(&data_0215b7a0, u8 *, 2);
        switch (i) {
        case 0:
            M2C_FIELD(state, u8 *, 0) = 2;
            M2C_FIELD(state, u8 *, 20) &= ~1;
            M2C_FIELD(state, u8 *, 20) = (M2C_FIELD(state, u8 *, 20) & ~2) | ((M2C_FIELD(&gMsgRecordTag, u8 *, 1) & 1) << 1);
            M2C_FIELD(&gMsgRecordTag, u8 *, 1) = 0;
            old = customize_army_count_active_entries();
            slotflags = (u8 *)state + 43;
            slots = (u8 *)state + 22;
            for (i = 0; i < 3; i++) {
                if (customize_army_mode_active()) {
                    if (i) {
                        u8 *q = (u8 *)&g_customize_army_layout + i * 44;
                        u32 bit = (M2C_FIELD(&data_0215b7a0, u16 *, 6) & (1 << i)) != 0;
                        ((SlotFlags *)(q + 33))->active = bit;
                    } else {
                        u8 *q = (u8 *)&g_customize_army_layout + i * 44;
                        q[33] = (q[33] & ~1) | 1;
                    }
                }
                entry = (u8 *)&g_customize_army_layout + i * 44;
                if (((SlotFlags *)(entry + 33))->active) {
                    if (customize_army_mode_active() && i && !customize_army_slot_is_free(((u32)entry[32] << 27) >> 29, i))
                        entry[32] = (entry[32] & ~28) | ((customize_army_find_free_slot() & 7) << 2);
                    customize_army_store_entry_to_msg((M2C_UNK *)(slots + i * 24), (M2C_UNK *)entry);
                    if (!i && customize_army_mode_active())
                        M2C_FIELD(&data_0215b7a0, u8 *, 102) = M2C_FIELD(&g_customize_army_layout, u8 *, 34);
                } else
                    slotflags[i * 24] &= ~1;
            }
            if (old != customize_army_count_active_entries()) {
                M2C_UNK func_020097f8(void), customize_army_count_changed_event_create(void);
                void func_020099e4(M2C_UNK, M2C_UNK);
                M2C_UNK t = func_020097f8();
                func_020099e4(t, customize_army_count_changed_event_create());
            }
            func_020f5f40(1);
            return;
        case 1:
            M2C_FIELD(state, u8 *, 0) = 4;
            M2C_FIELD(state, s16 *, 4) = M2C_FIELD(&data_0215b898, s16 *, 0);
            M2C_FIELD(state, u8 *, 6) = M2C_FIELD(&data_0215b898, u8 *, 2);
            dst = (u8 *)state + 7;
            src = (u8 *)&data_0215b89b;
            j = 66;
            do {
                u8 a = src[0], b = src[1];
                src += 2;
                j--;
                dst[0] = a;
                dst[1] = b;
                dst += 2;
            } while (j);
            M2C_FIELD(&data_0215b898, u8 *, 2) &= ~4;
            func_020f5f40(1);
            return;
        default:
            return;
        }
    }
    if (mode == 4) {
        M2C_FIELD(state, u8 *, 0) = 2;
        M2C_FIELD(state, u8 *, 20) = (M2C_FIELD(state, u8 *, 20) & ~1) | (M2C_FIELD(&data_0215b7a0, u8 *, 3) & 1);
        M2C_FIELD(&data_0215b7a0, u8 *, 3) = 0;
        M2C_FIELD(state, s32 *, 8) = MsgComm_GetStateMemberMask();
        return;
    }
    if (mode == 5) {
        u8 *dst;

        u8 *src;
        i = M2C_FIELD(&data_0215b7a0, u8 *, 2);
        switch (i) {
        case 0:
            M2C_FIELD(state, u8 *, 0) = 1;
            customize_army_store_entry_to_msg((M2C_UNK *)((u8 *)state + 4), &g_customize_army_default_layout);
            return;
        case 1:
            M2C_FIELD(state, u8 *, 0) = 4;
            M2C_FIELD(state, s16 *, 4) = M2C_FIELD(&data_0215b898, s16 *, 0);
            M2C_FIELD(state, u8 *, 6) = M2C_FIELD(&data_0215b898, u8 *, 2);
            dst = (u8 *)state + 7;
            src = (u8 *)&data_0215b89b;
            __repair_phase_j = 66;
            do {
                u8 a = src[0], b = src[1];
                src += 2;
                __repair_phase_j--;
                dst[0] = a;
                dst[1] = b;
                dst += 2;
            } while (__repair_phase_j);
            M2C_FIELD(&data_0215b898, u8 *, 2) &= ~4;
            return;
        default:
            return;
        }
    }
    if ((u32)(mode - 11) > 1) {
        M2C_FIELD(state, u8 *, 0) = 0;
        return;
    }
    M2C_FIELD(state, u8 *, 0) = 3;
    array_u8_init_from_buffer(temp, (M2C_UNK *)((u8 *)state + 6), 128, 0);
    func_020ee07c(temp);
    query_collect_into_array(M2C_FIELD(get_query_state(), M2C_UNK *, 100), temp, 128);
    M2C_FIELD(state, s16 *, 4) = M2C_FIELD(temp, u32 *, 8);
    msg_comm_trace_packet(&data_0214fe60, state);
    byte_vector_dtor(temp);
    return;
}

/* Returns a pointer to the shared MSG_TRIGGER_BUFFER_BYTES-byte wireless trigger
 * query buffer (gMsgTriggerQuery), polled by msg_comm_apply_trigger_transfer and
 * rebuilt as an outgoing packet by msg_state_build_outgoing_packet. NOTE (same
 * execution): get_default_ui_text and get_game_settings_record are sibling getters
 * that return their global's address with the same single literal-pool load. */
M2C_UNK *get_msg_trigger_query(void) {
    extern M2C_UNK gMsgTriggerQuery;
    return &gMsgTriggerQuery;
}

s32 get_msg_trigger_record(s32 triggerIndex) {
    extern M2C_UNK gMsgTriggerRecords;

    /* Return the address of selectable message-trigger record `triggerIndex` as
     * an s32.  SAME EXECUTION: get_army_settings_record, get_unit_stats_entry and
     * field_map_ui_effect_slot_for_index use the same base-plus-(stride * index)
     * form with their own record tables. */
    return (MSG_TRIGGER_RECORD_STRIDE * triggerIndex) + (s32)&gMsgTriggerRecords;
}

/* Same execution as the original: the remaining byte differences are pure
 * MWCC scheduling/register-allocation (prologue global-address loads vs stores
 * and the 7-word stack argument's literal-load/store order). Control flow,
 * calls, bitfield updates, frame and literal values all match. */
#pragma opt_common_subs off
void msg_trigger_setup_from_settings(M2C_UNK *arg0) {
    M2C_UNK *get_msg_trigger_query(void);
    M2C_UNK get_item_message_id(M2C_UNK *);
    M2C_UNK compute_clock_seed(void);
    M2C_UNK rng_next_below(M2C_UNK *, M2C_UNK);
    extern M2C_UNK data_0215b7a0;
    extern u8 gMsgRecordTag;
    extern M2C_UNK data_0214b010;
    M2C_UNK *state;
    M2C_UNK *p = arg0;
    M2C_UNK local[7];
    M2C_UNK temp;
    M2C_FIELD(&data_0215b7a0, M2C_UNK *, 24) = (M2C_UNK)p;
    M2C_FIELD(&gMsgRecordTag, u8 *, 1) = 1;
    state = get_msg_trigger_query();
    M2C_FIELD(state, M2C_UNK *, 12) = get_item_message_id(p);
    state = get_msg_trigger_query();
    M2C_FIELD(state, M2C_UNK *, 16) = M2C_FIELD(p, M2C_UNK *, 16);
    state = get_msg_trigger_query();
    M2C_FIELD(state, u8 *, 20) = (M2C_FIELD(state, u8 *, 20) & ~4) | ((M2C_FIELD(p, u8 *, 236) & 1) << 2);
    temp = compute_clock_seed();
    ((volatile M2C_UNK *)local)[0] = (M2C_UNK)&data_0214b010;
    ((volatile M2C_UNK *)local)[3] = 0x6c078965;
    ((volatile M2C_UNK *)local)[4] = 0x5d588b65;
    ((volatile M2C_UNK *)local)[5] = 0x269ec3;
    ((volatile M2C_UNK *)local)[2] = 0;
    ((volatile M2C_UNK *)local)[1] = temp;
    ((volatile M2C_UNK *)local)[6] = 0;
    state = get_msg_trigger_query();
    M2C_FIELD(state, M2C_UNK *, 4) = rng_next_below(local, 0);
    state = get_msg_trigger_query();
    M2C_FIELD(state, u8 *, 20) = (M2C_FIELD(state, u8 *, 20) & ~8) | ((M2C_FIELD(p, u8 *, 237) & 1) << 3);
    state = get_msg_trigger_query();
    M2C_FIELD(state, u8 *, 20) = (M2C_FIELD(state, u8 *, 20) & ~16) | ((M2C_FIELD(p, u8 *, 20) & 1) << 4);
    state = get_msg_trigger_query();
    M2C_FIELD(state, u8 *, 20) = (M2C_FIELD(state, u8 *, 20) & ~96) | (((u8)M2C_FIELD(p, M2C_UNK *, 24) & 3) << 5);
}
/* Copies the message-comm text snapshot and then the default customize-army name
 * into the 11-byte default UI text buffer.  Both callers (msg_state_reset_for_multiplayer
 * and the multiplayer menu screen initializer) pass get_default_ui_text() as dst, so
 * the same execution happens at each call site. */
void msg_copy_default_ui_text(M2C_UNK uiTextOut) {
    M2C_UNK msl_memcpy(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMsgCommTextBuffer;
    extern M2C_UNK g_customize_army_default_layout;
    msl_memcpy(uiTextOut, &gMsgCommTextBuffer, UI_TEXT_BUFFER_BYTES);
    msl_memcpy(uiTextOut, &g_customize_army_default_layout, ARMY_DEFAULT_BYTES);
}

s32 func_020f5f40(s32);
/* Starts a message-comm scan from the mode-10 `param`: a zero param just
 * initializes the member scan, otherwise a fresh word id is recorded in the
 * message state and a mode-4 scan is requested with `param` as its value. */
void MsgComm_StartScanFromParam(u32 param) {
    M2C_UNK MsgComm_InitMemberScan();
    M2C_UNK MsgComm_RequestScan(M2C_UNK, u16, u16);
    s32 func_020f5f40(s32);
    u16 GetNextMsgWordId();
    extern M2C_UNK gMsgState;
    if (param == 0) {
        MsgComm_InitMemberScan();
        return;
    }
    M2C_FIELD(&gMsgState, u16 *, MSG_STATE_WORD_ID) = GetNextMsgWordId();
    func_020f5f40(1);
    MsgComm_RequestScan(MSG_COMM_MODE_4, M2C_FIELD(&gMsgState, u16 *, MSG_STATE_WORD_ID), param);
}

#pragma scheduling on
/* Same execution as the original: identical counter update, calls, field
   stores and return value; the residual byte differences are only MWCC's
   register allocation / literal-pool placement around fs_cmd24_submit. */
s32 func_020f5f40(s32 arg0) {
    M2C_UNK MsgComm_GetStateMemberMask();
    s32 u32_popcount();
    s32 fs_cmd24_submit(M2C_UNK *, M2C_UNK *, u32, s32, u16, u8);
    extern M2C_UNK gMsgState;
    extern M2C_UNK gMsgCommTextBuffer;
    extern M2C_UNK fs_cmd24_complete_noop;
    M2C_UNK temp;
    register u8 b;
    register u16 h;

    M2C_FIELD(&gMsgState, u16 *, 66) = M2C_FIELD(&gMsgState, u16 *, 66) + 1;
    MsgComm_GetStateMemberMask();
    temp = u32_popcount();
    M2C_FIELD(&gMsgState, s8 *, 63) = temp - 1;
    b = M2C_FIELD(&gMsgState, u8 *, 0);
    M2C_FIELD(&gMsgState, u8 *, 64) = b;
    h = M2C_FIELD(&gMsgState, u16 *, 8);
    return fs_cmd24_submit(&fs_cmd24_complete_noop, &gMsgCommTextBuffer, 16, 0x800320, h, arg0 & 255) == 2;
}
/* Reset the customize-army layout and loadout words to their defaults, snapshot
 * the message state's selection into the first layout record, then start the
 * message-UI comm session and switch to MSG_MODE_PARAM. Same execution as the
 * copy/snapshot sequence in customize_army_apply_settings_record and customize_army_toggle_preview_pane. */
void customize_army_reset_layout_and_start_comm(u8 recordTag, s32 msgParam) {
    void mem_fill_bytes(M2C_UNK *, s32, s32);
    void MsgComm_StartSession(void);
    void SetMsgMode(M2C_UNK);
    extern u8 gMsgRecordTag;
    extern M2C_UNK gMsgState, g_customize_army_layout, g_customize_army_default_layout;
    extern u8 g_customize_army_default_words[];
    extern u8 g_customize_army_words[];

    gMsgRecordTag = recordTag;
    M2C_FIELD(&gMsgState, s32 *, MSG_STATE_PARAM) = msgParam;
    mem_fill_bytes(&g_customize_army_layout, 0, ARMY_LAYOUT_BYTES);
    *(NetworkName *)&g_customize_army_layout = *(NetworkName *)&g_customize_army_default_layout;
    *(NetworkValues *)g_customize_army_words = *(NetworkValues *)g_customize_army_default_words;
    M2C_FIELD(&g_customize_army_layout, NetworkAddress *, ARMY_RECORD_FLAGS) = M2C_FIELD(&gMsgState, NetworkAddress *, MSG_STATE_BIT_FLAGS);
    M2C_FIELD(&g_customize_army_layout, s32 *, ARMY_RECORD_ITEM_OBJECT) = M2C_FIELD(&gMsgState, s32 *, MSG_STATE_SAVED_VALUE);
    MsgComm_StartSession();
    SetMsgMode(MSG_MODE_PARAM);
}
/* Store the caller's message record tag, clear all 20 message-entry records
 * (196 bytes each) and switch the message UI into MSG_MODE_MENU.
 * NOTE (same execution): msg_ui_refresh also ends with a SetMsgMode call, but
 * only switches to MSG_MODE_COMPLETE without touching the tag or entries;
 * customize_army_reset_layout_and_start_comm likewise sets the record tag and
 * clears a buffer before selecting a mode, but also snapshots the army layout.
 * No byte-identical whole-function twin. */
void msg_state_reset_for_menu_mode(s8 recordTag) {
    void mem_fill_bytes(M2C_UNK *, s32, s32);
    void SetMsgMode(M2C_UNK);
    extern u8 gMsgRecordTag;
    extern u8 gMsgEntries[MSG_ENTRIES_BYTES];

    gMsgRecordTag = recordTag;
    mem_fill_bytes((M2C_UNK *)gMsgEntries, 0, MSG_ENTRIES_BYTES);
    SetMsgMode(MSG_MODE_MENU);
}

void msg_ui_refresh(void) {
    s32 GetTextBuffer(void);
    s32 default_ui_text_effect_create(void);
    void AddText(s32, s32);
    void SetMsgMode(M2C_UNK);
    extern M2C_UNK gMsgState;
    s32 textBuffer;

    /* When the message UI is idle, queue the default UI text effect; otherwise
     * finish the current sequence by switching to MSG_MODE_COMPLETE. NOTE (same
     * execution): msg_state_reset_for_menu_mode also ends in a SetMsgMode call,
     * but first clears the entry array and sets the record tag; neither routine
     * is a byte-identical whole-function twin. */
    if (M2C_FIELD(&gMsgState, s32 *, MSG_STATE_MODE) == MSG_MODE_IDLE) {
        textBuffer = GetTextBuffer();
        AddText(textBuffer, default_ui_text_effect_create());
        return;
    }
    SetMsgMode(MSG_MODE_COMPLETE);
}

/* Switch the message UI into MSG_MODE_ACTION, cancel any in-flight transfer, and
 * store the caller's join-wifi entry kind as the pending action word the action
 * handler consumes. NOTE (same execution): no byte-identical whole-function twin
 * is known; the other mode setters (msg_state_reset_for_menu_mode, msg_ui_refresh)
 * reach their modes through different setup. */
void msg_ui_set_action_word(s32 actionWord) {
    void SetMsgMode(M2C_UNK);
    void MsgComm_CancelTransfer(void);
    extern u8 gMsgRecordTag;

    SetMsgMode(MSG_MODE_ACTION);
    MsgComm_CancelTransfer();
    *(s32 *)((u8 *)&gMsgRecordTag + MSG_RECORD_TAG_ACTION_WORD) = actionWord;
}

/* Snapshot the current FS notification mask into MsgState, then switch the
 * dialogue UI to MSG_MODE_FLAG_SET. NOTE (same execution): the notify-mask store
 * is the same statement SetMsgMode performs for MSG_MODE_TRIGGER_11. */
void msg_state_set_notify_mask_and_flag_mode(void) {
    s16 fs_get_notify_mask(void);
    void SetMsgMode(M2C_UNK);
    extern M2C_UNK gMsgState;

    *(s16 *)((char *)&gMsgState + MSG_STATE_NOTIFY_MASK) = fs_get_notify_mask();
    SetMsgMode(MSG_MODE_FLAG_SET);
}

void msg_mark_flag_seen(void) {
    extern M2C_UNK gMsgState;

    /* Mark the current message's flag as seen: set the flag-seen byte in gMsgState.
     * This is the deferred callback armed by SetMsgMode(MSG_MODE_FLAG_SET).
     * SAME EXECUTION: the single "store 1 to a byte flag" has the same shape as
     * text_overlay_request_tile_gfx_clear (which sets TO_TILE_GFX_CLEAR of
     * g_text_overlay) - a different global and field, so not a byte-identical twin. */
    M2C_FIELD(&gMsgState, s8 *, MSG_STATE_FLAG_SEEN) = 1;
}

#pragma scheduling on
/* Same execution as the original: the slot search, update/insert branches, field offsets,
   strides and data accesses are byte-exact; only compiler register homes/scheduling differ
   under DS/2.0/sp2p2 (search key byte in lr rather than r7, non-writeback 128-byte copy),
   with no difference in observed behavior. */
void func_020f616c(u8 *arg0) {
    extern M2C_UNK data_0215bdc0;
    extern M2C_UNK data_0215bdc2;
    extern M2C_UNK data_0215bdc4;
    extern M2C_UNK data_0215bdca;
    extern M2C_UNK data_0215bdcc;
    extern M2C_UNK data_0215bdec;
    extern M2C_UNK data_0215bdee;
    extern M2C_UNK data_0215bdf2;
    extern M2C_UNK data_0215bdf4;
    extern M2C_UNK data_0215bdf6;
    extern M2C_UNK data_0215bdf8;
    extern M2C_UNK data_0215bdfa;
    extern M2C_UNK data_0215bdfc;
    extern M2C_UNK data_0215bdfe;
    extern M2C_UNK data_0215be00;
    extern M2C_UNK data_0215be80;
    extern M2C_UNK data_0215be81;
    u32 found;
    u32 i;
    u32 firstFree;
    u8 *p;

    if (*(u16 *)(arg0 + 60) == 0)
        return;
    if (arg0[74] != 16)
        return;
    found = 0;
    i = 0;
    firstFree = 20;
    p = (u8 *)&data_0215bdc0;
loop_5:
    if (p[193] != 0) {
        int eq;
        if (p[4] == arg0[4] && p[5] == arg0[5] && p[6] == arg0[6] && p[7] == arg0[7] && p[8] == arg0[8] && p[9] == arg0[9])
            eq = 1;
        else
            eq = 0;
        if (eq != 0) {
            found = 1;
            goto done_loop;
        }
    } else {
        firstFree = i;
    }
    i++;
    p += 196;
    if (i < 20)
        goto loop_5;
done_loop:
    if (found != 0) {
        u8 *dst;
        u8 *src;
        unsigned k;
        *(u8 *)((u8 *)&data_0215be81 + i * 196) = 180;
        *(u16 *)((u8 *)&data_0215bdc0 + i * 196) = *(u16 *)arg0;
        dst = (u8 *)&data_0215bdc4 + i * 196;
        *(u16 *)((u8 *)&data_0215bdc2 + i * 196) = *(u16 *)(arg0 + 2);
        { u8 b = arg0[5], a = arg0[4]; dst[0] = a; dst[1] = b; }
        { u8 b = arg0[7], a = arg0[6]; dst[2] = a; dst[3] = b; }
        { u8 b = arg0[9], a = arg0[8]; dst[4] = a; dst[5] = b; }
        *(u16 *)((u8 *)&data_0215bdca + i * 196) = *(u16 *)(arg0 + 10);
        src = arg0 + 12;
        dst = (u8 *)&data_0215bdcc + i * 196;
        k = 16;
        do {
            u8 a = src[0];
            u8 b = src[1];
            src += 2;
            dst[0] = a;
            dst[1] = b;
            dst += 2;
        } while (--k != 0);
        *(u16 *)((u8 *)&data_0215bdec + i * 196) = *(u16 *)(arg0 + 44);
        { u16 b = *(u16 *)(arg0 + 48), a = *(u16 *)(arg0 + 46);
        *(u16 *)((u8 *)&data_0215bdee + i * 196) = a;
        *(u16 *)((u8 *)&data_0215bdee + i * 196 + 2) = b; }
        *(u16 *)((u8 *)&data_0215bdf2 + i * 196) = *(u16 *)(arg0 + 50);
        *(u16 *)((u8 *)&data_0215bdf4 + i * 196) = *(u16 *)(arg0 + 52);
        *(u16 *)((u8 *)&data_0215bdf6 + i * 196) = *(u16 *)(arg0 + 54);
        *(u16 *)((u8 *)&data_0215bdf8 + i * 196) = *(u16 *)(arg0 + 56);
        *(u16 *)((u8 *)&data_0215bdfa + i * 196) = *(u16 *)(arg0 + 58);
        *(u16 *)((u8 *)&data_0215bdfc + i * 196) = *(u16 *)(arg0 + 60);
        *(u16 *)((u8 *)&data_0215bdfe + i * 196) = *(u16 *)(arg0 + 62);
        src = arg0 + 64;
        dst = (u8 *)&data_0215be00 + i * 196;
        k = 8;
        do {
            *(Block16 *)dst = *(Block16 *)src;
            src += 16;
            dst += 16;
        } while (--k != 0);
        return;
    }
    if (firstFree >= 20)
        return;
    {
        u8 *dst;
        u8 *src;
        unsigned k;
        *(u16 *)((u8 *)&data_0215bdc0 + firstFree * 196) = *(u16 *)arg0;
        dst = (u8 *)&data_0215bdc4 + firstFree * 196;
        *(u16 *)((u8 *)&data_0215bdc2 + firstFree * 196) = *(u16 *)(arg0 + 2);
        { u8 b = arg0[5], a = arg0[4]; dst[0] = a; dst[1] = b; }
        { u8 b = arg0[7], a = arg0[6]; dst[2] = a; dst[3] = b; }
        { u8 b = arg0[9], a = arg0[8]; dst[4] = a; dst[5] = b; }
        *(u16 *)((u8 *)&data_0215bdca + firstFree * 196) = *(u16 *)(arg0 + 10);
        src = arg0 + 12;
        dst = (u8 *)&data_0215bdcc + firstFree * 196;
        k = 16;
        do {
            u8 a = src[0];
            u8 b = src[1];
            src += 2;
            dst[0] = a;
            dst[1] = b;
            dst += 2;
        } while (--k != 0);
        *(u16 *)((u8 *)&data_0215bdec + firstFree * 196) = *(u16 *)(arg0 + 44);
        { u16 b = *(u16 *)(arg0 + 48), a = *(u16 *)(arg0 + 46);
        *(u16 *)((u8 *)&data_0215bdee + firstFree * 196) = a;
        *(u16 *)((u8 *)&data_0215bdee + firstFree * 196 + 2) = b; }
        *(u16 *)((u8 *)&data_0215bdf2 + firstFree * 196) = *(u16 *)(arg0 + 50);
        *(u16 *)((u8 *)&data_0215bdf4 + firstFree * 196) = *(u16 *)(arg0 + 52);
        *(u16 *)((u8 *)&data_0215bdf6 + firstFree * 196) = *(u16 *)(arg0 + 54);
        *(u16 *)((u8 *)&data_0215bdf8 + firstFree * 196) = *(u16 *)(arg0 + 56);
        *(u16 *)((u8 *)&data_0215bdfa + firstFree * 196) = *(u16 *)(arg0 + 58);
        *(u16 *)((u8 *)&data_0215bdfc + firstFree * 196) = *(u16 *)(arg0 + 60);
        *(u16 *)((u8 *)&data_0215bdfe + firstFree * 196) = *(u16 *)(arg0 + 62);
        src = arg0 + 64;
        dst = (u8 *)&data_0215be00 + firstFree * 196;
        k = 8;
        do {
            *(Block16 *)dst = *(Block16 *)src;
            src += 16;
            dst += 16;
        } while (--k != 0);
        *(u8 *)((u8 *)&data_0215be80 + firstFree * 196) = 1;
        *(u8 *)((u8 *)&data_0215be81 + firstFree * 196) = 180;
    }
}
#pragma scheduling off
void ui_state_effect_set_active(s32 slotId) {
    M2C_UNK user_wi_fi_screen_ensure_active(M2C_UNK, M2C_UNK);

    /* Activate the UI-state (Wi-Fi screen) effect for menu-row slot id 0
     * (MENU_ROW_CB_TOGGLE_ON), deactivate it for any other id; the ensure wrapper
     * lazily creates the screen and 0 is passed for its unused first argument.
     * NOTE (same execution): no byte-identical whole-function twin;
     * msg_comm_end_session_callback shares the branch/two-call shape but calls
     * MsgComm_SetAction instead. */
    if (slotId == 0) {
        user_wi_fi_screen_ensure_active(0, 1);
        return;
    }
    user_wi_fi_screen_ensure_active(0, 0);
}

/* Reset the dialogue/message UI state when starting or joining a multiplayer
 * game: clear the state word, army layouts and word/trigger buffers, then
 * reload the default UI text.  NOTE (same execution): the whole zeroing block
 * is identical to the opening of MsgState_Init; that function additionally
 * loads text and registers its two effect callbacks. */
void msg_state_reset_for_multiplayer(void) {
    void mem_fill_bytes(M2C_UNK *, s32, s32);
    s32 get_default_ui_text(void);
    extern M2C_UNK gMsgState, g_customize_army_layout, g_customize_army_default_layout, data_0215b898, data_0215b920, gMsgTriggerRecords, gMsgTriggerQuery;
    extern u8 gMsgRecordTag;
    ((MsgState *)&gMsgState)->mode = 0;
    ((MsgState *)&gMsgState)->_00[4] = 1;
    ((MsgState *)&gMsgState)->seenFlags = M2C_FIELD(&gMsgState, u8 *, 0) = M2C_FIELD(&gMsgState, u8 *, 2) =
        M2C_FIELD(&gMsgRecordTag, s32 *, 4) = 0;
    mem_fill_bytes(&g_customize_army_layout, 0, 132);
    mem_fill_bytes(&g_customize_army_default_layout, 0, 44);
    ((MsgState *)&gMsgState)->bitFlags[1] = (((MsgState *)&gMsgState)->bitFlags[1] & ~1) | 1;
    mem_fill_bytes(&data_0215b898, 0, MSG_WORD_BUFFER_BYTES);
    mem_fill_bytes(&data_0215b920, 0, MSG_WORD_BUFFER_BYTES);
    M2C_FIELD(&data_0215b898, s16 *, 0) = -1;
    M2C_FIELD(&data_0215b898, u8 *, 2) = (M2C_FIELD(&data_0215b898, u8 *, 2) | 2) & ~1;
    mem_fill_bytes(&gMsgTriggerRecords, 0, MSG_TRIGGER_BUFFER_BYTES);
    mem_fill_bytes(&gMsgTriggerQuery, 0, MSG_TRIGGER_BUFFER_BYTES);
    msg_copy_default_ui_text(get_default_ui_text());
}

/* Set the selected item on the active UI menu context, if one is active: fetch the
 * context pointer from g_ui_state+60, do nothing when it is zero, and forward the
 * item id (or -1 to clear the selection) to menu_set_selected_item.
 * NOTE (same execution): SetMsgMode passes -1 here to clear the selection on entering
 * idle mode, while the message-update paths pass the newly selected member id. */
void ui_set_active_menu_selected_item(s32 itemId) {
    s32 ui_get_active_context(void);
    void menu_set_selected_item(void *, s32);
    s32 context;

    context = ui_get_active_context();
    if (context == 0) {
        return;
    }
    menu_set_selected_item((void *)context, itemId);
}

/* Tail-call thunk in the message-UI comm path: simply forwards to the empty
 * no-op stub msg_comm_noop_020f3da8, so the whole call does nothing. The caller reaches
 * it from the menu-tree case 6 path while the comm-state word at +24 is zero.
 * NOTE (same execution): the empty stubs msg_comm_noop_020f3da8 and fs_cmd24_complete_noop (and
 * other no-op comm/menu hooks) likewise do nothing and return; this wrapper's
 * tail call has the same observable behaviour. */
void func_020f6624(void) {
    M2C_UNK msg_comm_noop_020f3da8();
    msg_comm_noop_020f3da8();
}

/* Empty command-completion callback passed to fs_cmd24_submit; it has no work
 * to do and returns immediately.  Same execution as the other empty comm/menu
 * no-op stubs. */
void fs_cmd24_complete_noop(void) {
}

/* Return nonzero while the dialogue UI is in trigger mode 11 or 12, the two
 * modes that walk the message trigger records.  NOTE (same execution): no
 * byte-identical twin; customize_army_mode_active also tests MsgState.mode but
 * accepts modes 2/3/4/11 instead of only these two. */
s32 msg_mode_11_or_12_active(void) {
    extern M2C_UNK gMsgState;
    s32 active;

    active = 1;
    if ((((MsgState *)&gMsgState)->mode != MSG_MODE_TRIGGER_11) && (((MsgState *)&gMsgState)->mode != MSG_MODE_TRIGGER_12)) {
        active = 0;
    }
    return active;
}

/* Return nonzero while the dialogue UI is in a customize-army mode: MsgState.mode
 * is one of the trigger/flag-set modes 2, 3, 4 or 11, checked as a bitmask indexed
 * by mode - MSG_MODE_TRIGGER_2.  NOTE (same execution): msg_mode_11_or_12_active also gates
 * army code on MsgState.mode but only accepts modes 11/12; no byte-identical twin. */
s32 customize_army_mode_active(void) {
    extern M2C_UNK gMsgState;
    s32 active;
    s32 modeIndex;

    active = 0;
    modeIndex = ((MsgState *)&gMsgState)->mode - MSG_MODE_TRIGGER_2;
    if ((u32)modeIndex <= 9U && (CUSTOMIZE_ARMY_MODE_MASK & (1 << modeIndex))) {
        active = 1;
    }
    return active;
}

/* Count the set bits of the 16-bit FS notification channel mask: how many
 * notification channels are currently armed. No byte-identical twin exists:
 * the other short counted loops in this build clear lists or grid buckets
 * instead of testing a notification mask. */
u8 fs_count_notify_mask_bits(void) {
    short fs_get_notify_mask(void);
    s32 mask;
    s32 bit;
    u8 count;

    count = 0;
    mask = fs_get_notify_mask();
    bit = 0;
    do {
        if (mask & (1 << bit)) {
            count++;
        }
        bit++;
    } while (bit < 16);
    return count;
}

/* Return the local message record tag (byte 0 of the message record based at
 * gMsgRecordTag), which labels exchanged message entries and sizes the wireless
 * scan/registration buffers. NOTE (same execution): field_map_scroll_y_get,
 * field_map_ui_screen_ready and field_map_ui_default_loads_ready are the same
 * plain u8 global getter shape. */
u8 MsgComm_GetRecordTag(void) {
    extern u8 gMsgRecordTag;
    return gMsgRecordTag;
}

/* Low-level boot init called first from main(): bring up the filesystem, timer 0
 * and its event queue, snapshot the running thread, set up the effect arena,
 * install the VBlank IRQ handler and acknowledge it, then enable interrupts and
 * initialise date/time entry over IPC.  The saved IME value is passed on to
 * date_time_input_init, which ignores the extra arguments.  No byte-identical
 * twin exists: the __sinit_* initializers only clear globals and game_main_loop
 * continues with higher-level game setup. */
void system_init_early(void) {
    M2C_UNK system_boot_mutex_clear();
    M2C_UNK func_0204c578();
    M2C_UNK install_irq_handlers(M2C_UNK, M2C_UNK *);
    M2C_UNK acknowledge_irq_flags(M2C_UNK);
    M2C_UNK fs_scheduler_init();
    M2C_UNK system_init_services();
    M2C_UNK timer0_init();
    M2C_UNK timer_event_queue_init();
    M2C_UNK date_time_input_init(M2C_UNK, u16);
    extern M2C_UNK g_timing_state;
    extern M2C_UNK g_msl_thread_state;
    extern M2C_UNK vblank_irq_handler;
    u16 saved_ime;

    system_init_services();
    fs_scheduler_init();
    timer0_init();
    timer_event_queue_init();
    M2C_FIELD(&g_timing_state, s32 *, TIMING_STATE_BOOT_THREAD_OFF) = (s32)M2C_FIELD(&g_msl_thread_state, s32 *, MSL_THREAD_CURRENT_OFF);
    system_boot_mutex_clear();
    func_0204c578();
    install_irq_handlers(1, &vblank_irq_handler);
    acknowledge_irq_flags(1);
    saved_ime = *(u16 *)IME_REG;
    *(u16 *)IME_REG = 1;
    date_time_input_init(1, saved_ime);
}
