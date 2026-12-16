/* 13 functions from 0x020F485C to 0x020F57C4 (main), found by ds-decomp. */
#include "common.h"

struct Item_0215b814 {
    u8 pad[32];
    struct {
        u8 pad_b : 2;
        u8 b : 3;
        u8 c : 3;
    } unk20;
    struct {
        u8 b0 : 1;
    } unk21;
    u8 pad2[44 - 34];
};
extern struct Item_0215b814 g_customize_army_layout[3];

struct MsgBits_0215b7a0 {
    u8 pad[100];
    u8 pad_b : 2;
    u8 b : 3;
    u8 c : 3;
};

struct MsgBits_020f5168 {
    u8 pad[20];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b56 : 2;
};

struct EntryBits_020f5168 {
    u8 pad[21];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b56 : 2;
};

/* Same execution as the original: bitfield updates on the message state, the
   two copy loops, the volatile tail copy, the seen-flag scan and the conditional
   restore are all preserved byte for byte; remaining differences are MWCC
   register-allocation/scheduling only. */
#pragma opt_common_subs off
void func_020f485c(u8 arg0) {
    extern u8 gMsgState[];
    extern u8 g_customize_army_default_layout[];
    extern u8 g_customize_army_default_words[];
    extern u8 g_customize_army_words[];
    s32 customize_army_mode_active(void);
    u32 v = gMsgState[100];
    u32 sh = (u32)arg0 << 29;
    u32 tmp = (v & ~224u) | (sh >> 24);
    v = (u8)tmp;
    v = (v & ~28u) | (sh >> 27);
    gMsgState[100] = v;
    if (!customize_army_mode_active()) {
        return;
    }
    {
        u8 *r5_p = (u8 *)g_customize_army_layout;
        u8 *r12_p = g_customize_army_default_layout;
        u8 *r0_p = gMsgState;
        u32 r1_shift = arg0 << 29;
        u32 r2_v = r0_p[100];
        u32 r0_b;
        u32 r1_b;
        u32 i;
        u16 *r12_16;
        u16 *lr_p;

        *(volatile u8 *)(r0_p + 100) = (u8)((r2_v & ~28u) | (r1_shift >> 27));
        r1_b = ((volatile struct Item_0215b814 *)r5_p)->unk20.b;
        r0_b = 0;
        i = 5;

        do {
            u8 b0 = r12_p[0];
            u8 b1 = r12_p[1];
            r12_p += 2;
            r5_p[0] = b0;
            r5_p[1] = b1;
            r5_p += 2;
        } while (--i);
        r5_p[0] = r12_p[0];

        lr_p = (u16 *)g_customize_army_default_words;
        r12_16 = (u16 *)g_customize_army_words;
        i = 5;
        do {
            u16 h0 = lr_p[0];
            u16 h1 = lr_p[1];
            lr_p += 2;
            r12_16[0] = h0;
            r12_16[1] = h1;
            r12_16 += 2;
        } while (--i);

        {
            u8 x, y;
            x = *(volatile u8 *)(gMsgState + 100);
            y = *(volatile u8 *)(gMsgState + 101);
            *(volatile u8 *)((u8 *)g_customize_army_layout + 32) = x;
            *(volatile u8 *)((u8 *)g_customize_army_layout + 33) = y;
            x = *(volatile u8 *)(gMsgState + 102);
            y = *(volatile u8 *)(gMsgState + 103);
            *(volatile u8 *)((u8 *)g_customize_army_layout + 34) = x;
            *(volatile u8 *)((u8 *)g_customize_army_layout + 35) = y;
            x = *(volatile u8 *)(gMsgState + 104);
            *(volatile u8 *)((u8 *)g_customize_army_layout + 36) = x;
            *(volatile u32 *)((u8 *)g_customize_army_layout + 40) = *(volatile u32 *)(gMsgState + 108);
        }

        {
            u32 r5_bits = (((u32)((u8 *)g_customize_army_layout)[32]) << 27) >> 29;
            u32 r2_cnt = 0;
            do {
                u8 *lr_elem = ((u8 *)g_customize_army_layout) + (r2_cnt * 44);
                u32 r4_cond = ((struct Item_0215b814 *)lr_elem)->unk21.b0;
                if (r4_cond != 0 && r2_cnt != 0) {
                    if (r5_bits == ((struct Item_0215b814 *)lr_elem)->unk20.b) {
                        r0_b = 1;
                        break;
                    }
                }
                r2_cnt = (u8)(r2_cnt + 1);
            } while (r2_cnt < 3);
        }

        if (r0_b != 0) {
            u32 r3_sh = r1_b << 29;
            u8 *r2_out = (u8 *)g_customize_army_layout;
            u8 *r0_out = gMsgState;
            u32 b20 = r2_out[32];
            u32 b64;
            b20 &= ~28u;
            *(volatile u8 *)(r2_out + 32) = b20 | (r3_sh >> 27);
            b64 = *(volatile u8 *)(r0_out + 100);
            b64 &= ~28u;
            *(volatile u8 *)(r0_out + 100) = b64 | (r3_sh >> 27);
        }
    }
}

#pragma opt_common_subs reset
/* Apply a saved 20-byte army settings record to the army loadout: mirror the
 * record's tag byte into the message state, patch the default words with its
 * nine halfwords, then, while the customize-army mode guard is true, reset the
 * live layout/words from the defaults and snapshot the message-state selection
 * into the layout. Same execution as customize_army_reset_layout_and_start_comm's copy sequence and the
 * guarded snapshot in customize_army_toggle_preview_pane; no whole-function twin is known. */
void customize_army_apply_settings_record(u8 record_tag, u16 *record_tail, u16 *record_head) {
    extern u8 gMsgState[];
    extern u8 g_customize_army_default_layout[];
    extern u8 g_customize_army_default_words[];
    extern u8 g_customize_army_words[];
    s32 i;
    u32 count, count2;
    s32 customize_army_mode_active(void);
    u8 *default_bytes;
    u16 *layout_word;
    u16 *default_word;
    u8 *layout_bytes;
    u8 flag0, flag1;

    gMsgState[MSG_STATE_ARMY_RECORD_TAG] = record_tag;
    for (i = 0; i < ARMY_SETTINGS_WORDS_TAIL; i++)
        ((u16 *)g_customize_army_default_layout)[10 + i] = record_tail[i];
    for (i = 0; i < ARMY_SETTINGS_WORDS_HEAD; i++)
        ((u16 *)g_customize_army_default_layout)[6 + i] = record_head[i];

    if (!customize_army_mode_active())
        return;
    default_bytes = g_customize_army_default_layout;
    layout_bytes = (u8 *)g_customize_army_layout;
    count = ARMY_COPY_BYTE_PAIRS;
    do {
        *layout_bytes++ = *default_bytes++;
        *layout_bytes++ = *default_bytes++;
    } while (--count);
    *layout_bytes = *default_bytes;

    default_word = (u16 *)g_customize_army_default_words;
    layout_word = (u16 *)g_customize_army_words;
    count2 = ARMY_COPY_WORD_PAIRS;
    do {
        u16 word0 = default_word[0];
        u16 word1 = default_word[1];
        default_word += 2;
        layout_word[0] = word0;
        layout_word[1] = word1;
        layout_word += 2;
    } while (--count2);

    flag0 = *(volatile u8 *)(gMsgState + MSG_STATE_BIT_FLAGS);
    flag1 = *(volatile u8 *)(gMsgState + MSG_STATE_BIT_FLAGS + 1);
    *(volatile u8 *)((u8 *)g_customize_army_layout + ARMY_RECORD_FLAGS) = flag0;
    *(volatile u8 *)((u8 *)g_customize_army_layout + ARMY_RECORD_FLAGS + 1) = flag1;
    flag0 = *(volatile u8 *)(gMsgState + MSG_STATE_BIT_FLAGS + 2);
    flag1 = *(volatile u8 *)(gMsgState + MSG_STATE_BIT_FLAGS + 3);
    *(volatile u8 *)((u8 *)g_customize_army_layout + ARMY_RECORD_FLAGS + 2) = flag0;
    *(volatile u8 *)((u8 *)g_customize_army_layout + ARMY_RECORD_FLAGS + 3) = flag1;
    flag0 = *(volatile u8 *)(gMsgState + MSG_STATE_BIT_FLAGS + 4);
    *(volatile u8 *)((u8 *)g_customize_army_layout + ARMY_RECORD_FLAGS + 4) = flag0;
    *(volatile u32 *)((u8 *)g_customize_army_layout + ARMY_RECORD_ITEM_OBJECT) = *(volatile u32 *)(gMsgState + MSG_STATE_SAVED_VALUE);
}

/* Advance the message/script UI: read the current action, then handle the
 * active MsgMode by loading text, emitting per-entry events, spawning effects
 * and syncing the 16 seen flags.  Note: msg_comm_trace_packet_noop is an empty stub with
 * the same execution as msg_comm_trace_packet, and sim_active_simulation_set_running_thunk merely tail-calls
 * sim_active_simulation_set_running. */
void MsgState_ProcessAction(void) {
    extern u8 gMsgState[], gMsgEntries[], gMsgRecordTag[], data_0214fe54[], data_021286a4[];
    extern u8 gMsgTriggers;
    s32 GetMsgAction(void), MsgComm_PickAndCacheMemberIndex(void), GetNextMsgWordId(void), fs_get_notify_mask(void), MsgComm_EndSession(void), IsMsgModeActive(void), GetTextBuffer(void), MsgComm_GetError(void), wi_fi_error_event_create(), wi_fi_scan_for_parents_event_create(), registration_text_effect_create(void), default_ui_text_effect_create(void), msg_param_scan_text_effect_create(void), wi_fi_client_dropped_event_create(), get_msg_trigger_record();
    void SetMsgMode(), AddText(), MsgComm_RequestScan(), MsgComm_RequestRegistration(), MsgComm_RequestTransfer(), func_020f616c(), MsgComm_StartScanFromParam(), array_u8_init_growth(), query_collect_into_array(), msg_comm_trace_packet_noop(), sim_script_slot_process(), byte_vector_dtor(void *), sim_active_simulation_set_running_thunk(), msg_trigger_prefetch_active_records(), ProcessMsgEntry(), fs_msg_comm_get_selected_member(), ui_set_active_menu_selected_item();
    s32 action, value, i, flags;
    u8 buf[24];

    action = GetMsgAction();
    if (action == 7) goto seven;
    if (action == 9 && *(s32 *)(gMsgState + 28) != -1) {
        SetMsgMode(-1);
        value = GetTextBuffer();
        AddText(value, wi_fi_error_event_create(MsgComm_GetError()));
    }
    goto done_action;
seven:
    value = MsgComm_PickAndCacheMemberIndex();
    *(u16 *)(gMsgState + 8) = GetNextMsgWordId();
    MsgComm_RequestScan(4, *(u16 *)(gMsgState + 8), value);
done_action:
    switch (*(u32 *)(gMsgState + 28)) {
    case MSG_MODE_ENTRIES:
    {
        s32 event;
        u8 *entry = gMsgEntries;
        for (i = 0; (u32)i < 20; i++, entry += 196) {
            event = 3;
            if (entry[192]) {
                event = 0;
                entry[192] = 0;
            } else if (entry[193] == 180) {
                event = 1;
            } else if (entry[193] < 2) {
                if (entry[193] == 1) {
                    event = 2;
                    entry[193] = 0;
                }
            }
            if (event != 3) {
                /* here `flags` is the text buffer handle */
                flags = GetTextBuffer();
                AddText(flags, wi_fi_scan_for_parents_event_create(event, entry));
            }
            if (entry[193]) entry[193]--;
        }
        break;
    }
    case MSG_MODE_ACTION:
        if (action == 1)
            MsgComm_RequestRegistration(5, *(u32 *)(gMsgRecordTag + 4));
        else if ((u32)(action - 4) <= 1 && *(u32 *)(gMsgRecordTag + 4)) {
            *(u32 *)(gMsgRecordTag + 4) = 0;
            SetMsgMode(MSG_MODE_TRIGGER_5);
            value = GetTextBuffer();
            AddText(value, registration_text_effect_create());
        } else if (action == 8 && *(u32 *)(gMsgRecordTag + 4)) {
            *(u32 *)(gMsgRecordTag + 4) = 0;
            value = GetTextBuffer();
            AddText(value, wi_fi_error_event_create(MsgComm_GetError()));
        }
        break;
    case MSG_MODE_COMPLETE:
        if (action == 1) {
            if (MsgComm_EndSession())
                SetMsgMode(0);
            else
                SetMsgMode(-1);
            value = GetTextBuffer();
            AddText(value, default_ui_text_effect_create());
        }
        break;
    case MSG_MODE_MENU:
        if (action == 1) {
            MsgComm_RequestTransfer(func_020f616c, data_021286a4, 0);
            SetMsgMode(MSG_MODE_ENTRIES);
        }
        break;
    case MSG_MODE_PARAM:
        if (action == 1) {
            MsgComm_StartScanFromParam(*(u32 *)(gMsgState + 20));
            SetMsgMode(MSG_MODE_TRIGGER_2);
            value = GetTextBuffer();
            AddText(value, msg_param_scan_text_effect_create());
        }
        break;
    case MSG_MODE_IDLE:
        for (i = 0; i < 4; i++) {
            array_u8_init_growth(buf, 128, 1);
            query_collect_into_array(i, buf, 128);
            msg_comm_trace_packet_noop(data_0214fe54, buf);
            sim_script_slot_process(i, buf);
            byte_vector_dtor(buf);
        }
        sim_active_simulation_set_running_thunk();
        break;
    case MSG_MODE_FLAG_SET:
        if (gMsgState[1]) {
            fs_get_notify_mask();
            gMsgState[3] = 1;
            SetMsgMode(MSG_MODE_TRIGGER_4);
        }
        break;
    case MSG_MODE_TRIGGER_2:
    case MSG_MODE_TRIGGER_4:
    case MSG_MODE_TRIGGER_5:
    case MSG_MODE_TRIGGER_11:
    case MSG_MODE_TRIGGER_12:
    {
        s32 j;
        u8 *q;
        msg_trigger_prefetch_active_records();
        flags = 0;
        q = &gMsgTriggers;
        for (j = 0; j < 3; j++, q++)
            if (*q) {
                ProcessMsgEntry(j, get_msg_trigger_record(j));
                flags = 1;
            }
        if (flags) sim_active_simulation_set_running_thunk();
        break;
    }
    }
    if (*(u32 *)(gMsgState + 28) != 0) {
        fs_msg_comm_get_selected_member();
        ui_set_active_menu_selected_item();
    }
    if (!IsMsgModeActive()) return;
    flags = fs_get_notify_mask();
    if (*(u16 *)(gMsgState + 6) != flags) {
        for (i = 0; i < 16; i++)
            if ((*(u16 *)(gMsgState + 6) & (1 << i)) && !(flags & (1 << i))) {
                value = GetTextBuffer();
                AddText(value, wi_fi_client_dropped_event_create((u8)i));
            }
    }
    *(u16 *)(gMsgState + 6) = flags;
}

void msg_trigger_prefetch_active_records(void) {
    M2C_UNK get_msg_trigger_record(s32);
    extern u8 gMsgTriggers;
    s32 triggerIndex;
    u8 *triggerFlag;

    /* Warm the trigger-record lookup for every active selectable trigger: walk
     * the one-byte-per-entry gMsgTriggers flags and call get_msg_trigger_record on each set
     * flag (it yields that trigger's 140-byte record address), discarding it.
     * NOTE (same execution): MsgState_ProcessAction runs this same nonzero-flag
     * scan over gMsgTriggers and then processes each active entry with
     * ProcessMsgEntry instead of just prefetching it; no byte-identical twin. */
    triggerFlag = &gMsgTriggers;
    triggerIndex = 0;
    do {
        if (*triggerFlag != 0) {
            get_msg_trigger_record(triggerIndex);
        }
        triggerIndex += 1;
        triggerFlag += 1;
    } while (triggerIndex < MSG_TRIGGER_COUNT);
}

/* Is destination slot `slot` free for layout entry `entryIndex`?  Walk the army
 * layout records, skipping the entry itself and inactive entries; return 0 as soon
 * as another active entry uses the slot, otherwise 1.  unk20.b is the destination
 * slot (bits 2..4 of +32) and unk21.b0 is the active flag.
 * NOTE (same execution): this is the single-slot form of
 * customize_army_find_free_slot's active/destination scan, and
 * customize_army_assign_slot calls it before adopting a slot. */
s32 customize_army_slot_is_free(s32 slot, s32 entryIndex) {
    u8 otherIndex;

    for (otherIndex = 0; otherIndex < ARMY_LAYOUT_ENTRY_COUNT; otherIndex++) {
        if (g_customize_army_layout[otherIndex].unk21.b0 && otherIndex != entryIndex) {
            if (slot == g_customize_army_layout[otherIndex].unk20.b) {
                return 0;
            }
        }
    }
    return 1;
}

/* Find the first destination slot (0..ARMY_DEST_SLOT_COUNT-1) not already used
 * by an active army-layout entry's destination (unk20.b, bits 2..4 of +32),
 * returning 0 when all are taken.  Same execution as customize_army_slot_is_free,
 * which scans the same active/destination fields for one specific slot. */
u8 customize_army_find_free_slot(void) {
    u8 slot;
    s32 slotTaken;
    u8 entryIndex;

    for (slot = 0; slot < ARMY_DEST_SLOT_COUNT; slot++) {
        slotTaken = 0;
        for (entryIndex = 0; entryIndex < ARMY_LAYOUT_ENTRY_COUNT; entryIndex++) {
            if (g_customize_army_layout[entryIndex].unk21.b0) {
                if (slot == g_customize_army_layout[entryIndex].unk20.b) {
                    slotTaken = 1;
                    break;
                }
            }
        }
        if (slotTaken == 0) {
            return slot;
        }
    }
    return 0;
}

/* Load one army-customization entry from a comm message into a live layout
 * record: mirror the message tag, copy the short (11-byte) or long (20-byte,
 * placed at +12) payload according to its form byte, and record which form was
 * stored in the layout's format bits.
 * NOTE: customize_army_store_entry_to_msg performs the inverse copy and toggles the message's form
 * byte; no other function has the same execution as this one. */
void customize_army_load_entry_from_msg(void *layout, void *msgEntry) {
    M2C_UNK msl_memcpy(void *, void *, M2C_UNK);

    M2C_FIELD(layout, u8 *, ARMY_RECORD_TAG_OFFSET) = (u8)M2C_FIELD(msgEntry, u8 *, ARMY_MSG_TAG_OFFSET);
    M2C_FIELD(layout, u8 *, ARMY_RECORD_TAG_OFFSET + 1) = (u8)M2C_FIELD(msgEntry, u8 *, ARMY_MSG_TAG_OFFSET + 1);
    M2C_FIELD(layout, u8 *, ARMY_RECORD_TAG_OFFSET + 2) = (u8)M2C_FIELD(msgEntry, u8 *, ARMY_MSG_TAG_OFFSET + 2);
    M2C_FIELD(layout, u8 *, ARMY_RECORD_TAG_OFFSET + 3) = (u8)M2C_FIELD(msgEntry, u8 *, ARMY_MSG_TAG_OFFSET + 3);
    if (M2C_FIELD(msgEntry, u8 *, ARMY_MSG_FORM) == 0) {
        msl_memcpy(msgEntry, layout, ARMY_MSG_SHORT_SIZE);
        M2C_FIELD(layout, u8 *, ARMY_RECORD_FORMAT) = (u8)((M2C_FIELD(layout, u8 *, ARMY_RECORD_FORMAT) & ~ARMY_RECORD_FORMAT_SHORT) | ARMY_RECORD_FORMAT_SHORT);
        return;
    }
    msl_memcpy(msgEntry, layout + ARMY_MSG_LONG_DST, ARMY_MSG_LONG_SIZE);
    M2C_FIELD(layout, u8 *, ARMY_RECORD_FORMAT) = (u8)(M2C_FIELD(layout, u8 *, ARMY_RECORD_FORMAT) | ARMY_RECORD_FORMAT_LONG);
}

/* Store one army-customization entry from a live layout record into a 24-byte
 * comm message: mirror the record's tag into the message tag, copy the short
 * (11-byte) or long (20-byte, at +12) payload into the message, then flip the
 * record's form byte for the next transfer. This is the inverse of
 * customize_army_load_entry_from_msg; no other function has the same execution. */
void customize_army_store_entry_to_msg(void *msg, void *record) {
    M2C_UNK mem_copy_bytes(void *, void *, M2C_UNK);

    M2C_FIELD(msg, u8 *, ARMY_MSG_TAG_OFFSET) = (u8)M2C_FIELD(record, u8 *, ARMY_RECORD_TAG_OFFSET);
    M2C_FIELD(msg, u8 *, ARMY_MSG_TAG_OFFSET + 1) = (u8)M2C_FIELD(record, u8 *, ARMY_RECORD_TAG_OFFSET + 1);
    M2C_FIELD(msg, u8 *, ARMY_MSG_TAG_OFFSET + 2) = (u8)M2C_FIELD(record, u8 *, ARMY_RECORD_TAG_OFFSET + 2);
    M2C_FIELD(msg, u8 *, ARMY_MSG_TAG_OFFSET + 3) = (u8)M2C_FIELD(record, u8 *, ARMY_RECORD_TAG_OFFSET + 3);
    if (M2C_FIELD(record, u8 *, ARMY_RECORD_FORM) == 0) {
        mem_copy_bytes(record, msg, ARMY_MSG_SHORT_SIZE);
    } else {
        mem_copy_bytes((u8 *)record + ARMY_MSG_LONG_DST, msg, ARMY_MSG_LONG_SIZE);
    }
    M2C_FIELD(record, u8 *, ARMY_RECORD_FORM) = (M2C_FIELD(record, u8 *, ARMY_RECORD_FORM) + 1) % 2;
}

/* Return the bit position of the n-th set bit (n counted from zero) in `mask`.
 * Companion to u32_popcount: callers count active bits with u32_popcount and then
 * walk the same mask with this routine to map each active entry to its index.
 * NOTE (same execution): no byte-identical twin of this bit scan is known; the
 * scan loop is kept statement for statement so the result stays identical. */
s32 u32_nth_set_bit(s32 mask, s32 n) {
    s32 bitPos = 0;
    while (n >= 0) {
        while (!(mask & (1 << bitPos))) {
            bitPos++;
        }
        n--;
        bitPos++;
    }
    return bitPos - 1;
}

 /* The switch and calls follow the original's execution; register allocation
    and some instruction scheduling still differ from the original. */
void ProcessMsgEntry(u32 arg0, u8 *arg1) {
 extern u8 gMsgRecordTag[], data_0214fe50[]; extern u8 gMsgState[], g_customize_army_default_layout[], g_customize_army_default_words[], g_customize_army_words[], data_0215b920[], data_0215b923[], data_0214fe5c[];
 s32 customize_army_mode_active(void), fs_get_notify_mask(void), customize_army_count_active_entries(void), GetTextBuffer(void), customize_army_count_changed_event_create(void);
 void AddText(), customize_army_assign_slot(), array_u8_init_from_buffer(), msg_comm_trace_packet(), sim_script_slot_process(), byte_vector_dtor(void *);
 s32 msg_comm_get_session_id(void), get_item_message_id(void); void func_020eec98(), collect_all_mission_bases(), ptr_array_slot_00(void *), customize_army_clear_entry(); extern u8 data_0213b728[], g_item_objects[]; s32 u32_popcount(), catalog_get_blueprint_list(), func_0200239c(), mission_set_blueprint_id(), get_query_state(); void mission_store_packed_id(), func_0204573c(), mission_reset_params(), func_02000e78(), text_init_from_utf8(), mission_base_append_army_name(), text_free(), func_02045670(), func_0204586c(), text_window_init(), text_window_copy(), script_info_menu_set_active(), random_event_result_window_init(), item_detail_view_close(), SetMsgMode(), cxx_destroy_array(); u32 cnt; s32 old,i,count,j,k,idx,typ; unsigned t; u8 n,x,y; u16 *h,*o; u8 *state,*entry,*s,*d; u8 large[240], list[36], item[20], buf[24], temp[12];
 switch(arg1[0]) {
 case 2:
 if(!customize_army_mode_active()) {
 gMsgRecordTag[1]=((u32)arg1[20]<<30)>>31;
 if(*(u32*)(arg1+12) && !gMsgState[2]) {
 func_020eec98(list,data_0214fe50,690,1);collect_all_mission_bases(list);
 for(i=0;i<*(s32*)(list+8);i++){
 *(u32*)(gMsgState+24)=(*(u32**)(list+4))[i];
 if(*(u32*)(arg1+12)==get_item_message_id()) break;
 *(u32*)(gMsgState+24)=0;
 }
 (*(u8* volatile *)(gMsgState+24))[8]=1;(*(u8* volatile *)(gMsgState+24))[237]=((u32)arg1[20]<<28)>>31;(*(u8* volatile *)(gMsgState+24))[236]=((u32)arg1[20]<<29)>>31;(*(u8* volatile *)(gMsgState+24))[20]=((u32)arg1[20]<<27)>>31;*(u32*)(*(u8* volatile *)(gMsgState+24)+24)=((u32)arg1[20]<<25)>>30;*(u32*)(*(u8* volatile *)(gMsgState+24)+16)=*(u32*)(arg1+16);
 ptr_array_slot_00(list);
 }
 old=customize_army_count_active_entries();
 for(n=0;n<3;n++) {s=arg1+22+n*24;if(((struct EntryBits_020f5168*)s)->b0) customize_army_load_entry_from_msg((u8*)g_customize_army_layout+n*44,s);else if(n!=(u8)msg_comm_get_session_id())customize_army_clear_entry(n);}
 if(old!=customize_army_count_active_entries()){t=GetTextBuffer();AddText(t,customize_army_count_changed_event_create());}
 }
 if (((struct MsgBits_020f5168*)arg1)->b0==0) return;
 count=u32_popcount(*(u32*)(arg1+8)); state=*(u8**)(gMsgState+24);
 mission_store_packed_id(state,*(u32*)(arg1+4));func_0204573c(state);mission_reset_params(state);
 entry=(u8*)g_customize_army_layout; for(i=0;i<count;i++) {
 idx=u32_nth_set_bit(*(u32*)(arg1+8),i);typ=entry[35];
 catalog_get_blueprint_list(typ);
 if(func_0200239c()){
 typ=i+132; k=catalog_get_blueprint_list(typ);item[19]=((u8*)g_customize_army_layout)[idx*44+30];item[18]=1;
 for(j=0;j<5;j++) ((s16*)item)[j+4]=((s16*)(entry+20))[j];
 for(j=0;j<4;j++) ((s16*)item)[j]=((s16*)(entry+12))[j];
 func_02000e78(k,item);
 }
 k=mission_set_blueprint_id(state,idx);text_init_from_utf8(temp,entry,data_0214fe50,790);
 mission_base_append_army_name(state,i,temp);text_free(temp);
 ((u32*)state)[55+i]=((u32)entry[32]<<27)>>29;
 func_02045670(state,k,typ);
 entry+=44;
 }
 func_0204586c(state,msg_comm_get_session_id());
 text_window_init(large);*(u32*)large=(u32)data_0213b728;large[234]=1;*(u32*)(large+236)=0;
 text_window_copy(large,state+4);script_info_menu_set_active(state);t=get_query_state();random_event_result_window_init(t,large);
 if(*(u32*)(gMsgState+28)==5){item_detail_view_close(*(u32*)(g_item_objects+44));SetMsgMode(12);}
 else if(*(u32*)(gMsgState+28)==4)SetMsgMode(11);
 cxx_destroy_array(large+168,4,12,text_free);text_free(large+24);break;
 case 1:
 if (!customize_army_mode_active()) return;
 if (!(fs_get_notify_mask() & (1 << arg0))) return;
 old=customize_army_count_active_entries();
 s=g_customize_army_default_layout; d=(u8*)g_customize_army_layout; cnt=5;
 do { u8 a=s[0], b=s[1]; s+=2; *d++=a; *d++=b; } while (--cnt);
 *d=*s;
 h=(u16*)g_customize_army_default_words; o=(u16*)g_customize_army_words;cnt=5;
 do { u16 a=h[0], b=h[1]; h+=2; o[0]=a; o[1]=b; o+=2; } while (--cnt);
 s=gMsgState; d=(u8*)g_customize_army_layout+arg0*44;
 x=*(volatile u8 *)(s+100); y=*(volatile u8 *)(s+101); *(volatile u8 *)((u8*)g_customize_army_layout+32)=x; *(volatile u8 *)((u8*)g_customize_army_layout+33)=y;
 x=*(volatile u8 *)(s+102); y=*(volatile u8 *)(s+103); *(volatile u8 *)((u8*)g_customize_army_layout+34)=x; *(volatile u8 *)((u8*)g_customize_army_layout+35)=y;
 x=*(volatile u8 *)(s+104); *(volatile u8 *)((u8*)g_customize_army_layout+36)=x; *(volatile u32 *)((u8*)g_customize_army_layout+40)=*(volatile u32 *)(s+108);
 customize_army_load_entry_from_msg(d,arg1+4);customize_army_assign_slot(arg0);
 if(old!=customize_army_count_active_entries()){t=GetTextBuffer();AddText(t,customize_army_count_changed_event_create());} break;
 case 3:
 t=(arg0==0); if (!(t^customize_army_mode_active())) return;
 *(u16*)data_0215b920=*(s16*)(arg1+4); data_0215b920[2]=arg1[6];
 s=arg1+7;d=data_0215b923;cnt=66;
 do { u8 a=s[0], b=s[1]; s+=2; *d++=a; *d++=b; } while (--cnt); break;
 case 4:
 array_u8_init_from_buffer(buf,arg1+6,*(u16*)(arg1+4),0);
 msg_comm_trace_packet(data_0214fe5c,arg1);sim_script_slot_process(arg0,buf);byte_vector_dtor(buf);break;
 }
}

/* Choose the destination slot for army-layout entry `entryIndex` (0..2): adopt
 * the freshly requested slot (unk20.c, bits 5..7 of the flag byte) if no other
 * active entry uses it, otherwise keep the current destination (unk20.b, bits
 * 2..4) if still free, else take a newly allocated unused slot.
 * NOTE (same execution): the per-entry slot reconciliation in msg_state_build_outgoing_packet
 * (main_020F57C4.c) runs the same check-and-reallocate step when an active
 * entry's destination slot is already taken. */
void customize_army_assign_slot(s32 entryIndex) {
    struct Item_0215b814 *entry = &g_customize_army_layout[entryIndex];
    if (customize_army_slot_is_free(entry->unk20.c, entryIndex) != 0) {
        entry->unk20.b = entry->unk20.c;
        return;
    }
    if (customize_army_slot_is_free(entry->unk20.b, entryIndex) != 0) {
        return;
    }
    entry->unk20.b = customize_army_find_free_slot();
}

/* Message-comm packet trace hook: logs one assembled or received packet under
 * its direction tag ("RX" or "TX"), but is empty in this build.
 * NOTE (same execution): func_020f57c0 is the identical empty stub used to trace
 * the polled query buffer. */
void msg_comm_trace_packet(u8 *tag, u8 *packet) {
}

/* Retained comm-trace hook: callers pass a direction tag ("TX/RX", "TX", "RX")
 * and a packet buffer, but this build compiles the tracing out, so it does
 * nothing and returns immediately.  Same execution as the empty stub
 * msg_comm_trace_packet; only the call-site direction tag differs. */
void msg_comm_trace_packet_noop(void) {
}
