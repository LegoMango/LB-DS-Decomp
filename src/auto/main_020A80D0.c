/* 30 functions from 0x020A80D0 to 0x020A90C4 (main), found by ds-decomp. */
/*
 * Pause/dialog UI overlay: reads and writes the overlay's saved state (struct
 * at g_skirmish_totals and the 25-entry table at g_skirmish_overlay_items) through the bit
 * stream helpers, drives the overlay state machine (g_dialog_overlay_state, state at
 * +28) and registers/executes the dialog event handlers (g_selected_board_pos). The
 * large overlay_dispatch_dialog_event is the state/event dispatcher, overlay_create_text_panel builds a
 * dialog panel and the dialog_overlay_use_item..dialog_overlay_garrison_item group are individual event
 * callbacks.
 */
#include "common.h"
void overlay_dispatch_dialog_event(s32);

#pragma thumb on
/*
 * Loads the pause/dialog overlay's saved state from the save-data bit stream:
 * one 32-bit and 22 16-bit fields into g_skirmish_totals, then 35 14-bit values into
 * the 2-byte array following it, then 25 single-bit flags into byte 39 of each
 * 40-byte entry of g_skirmish_overlay_items. Returns 0 on success or the first stream error
 * code. This is the read counterpart of overlay_save_state; the two read/write
 * the same layout in opposite directions. This rewrite compiles byte-for-byte
 * identically, so it has the same execution as the original.
 */
s32 overlay_load_state(void) {
    s32 bitstream_read_bits(s32 *, M2C_UNK, M2C_UNK *), bitstream_read_reset(void);
    extern M2C_UNK data_0214baf0, g_skirmish_totals, g_skirmish_overlay_items;
    s32 field00, field04, field06, field08, field0A, field0C, field0E, field10;
    s32 field12, field14, field16, field18, field1A, field20, field22, field1C;
    s32 field1E, field24, field26, field28, field2A, field2C, field2E, field30;
    s32 packed14, flagBit;
    s32 status, index;
    u32 entryIndex;
    u8 *bytes;
    status = bitstream_read_reset();
    if (status)
        return status;
    status = bitstream_read_bits(&field00, 32, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, s32 *, 0) = field00;
    status = bitstream_read_bits(&field04, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 4) = field04;
    status = bitstream_read_bits(&field06, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 6) = field06;
    status = bitstream_read_bits(&field08, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 8) = field08;
    status = bitstream_read_bits(&field0A, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 10) = field0A;
    status = bitstream_read_bits(&field0C, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 12) = field0C;
    status = bitstream_read_bits(&field0E, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 14) = field0E;
    status = bitstream_read_bits(&field10, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 16) = field10;
    status = bitstream_read_bits(&field12, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 18) = field12;
    status = bitstream_read_bits(&field14, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 20) = field14;
    status = bitstream_read_bits(&field16, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 22) = field16;
    status = bitstream_read_bits(&field18, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 24) = field18;
    status = bitstream_read_bits(&field1A, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 26) = field1A;
    status = bitstream_read_bits(&field20, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 32) = field20;
    status = bitstream_read_bits(&field22, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 34) = field22;
    status = bitstream_read_bits(&field1C, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 28) = field1C;
    status = bitstream_read_bits(&field1E, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 30) = field1E;
    status = bitstream_read_bits(&field24, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 36) = field24;
    status = bitstream_read_bits(&field26, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 38) = field26;
    status = bitstream_read_bits(&field28, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 40) = field28;
    status = bitstream_read_bits(&field2A, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 42) = field2A;
    status = bitstream_read_bits(&field2C, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 44) = field2C;
    status = bitstream_read_bits(&field2E, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 46) = field2E;
    status = bitstream_read_bits(&field30, 16, &data_0214baf0);
    if (status)
        return status;
    M2C_FIELD(&g_skirmish_totals, u16 *, 48) = field30;
    bytes = (u8 *)&g_skirmish_totals;
    for (index = 0; index < 35; index++, bytes += 2) {
        status = bitstream_read_bits(&packed14, 14, &data_0214baf0);
        if (status)
            return status;
        M2C_FIELD(bytes, u16 *, 50) = packed14;
    }
    bytes = (u8 *)&g_skirmish_overlay_items;
    for (entryIndex = 0; entryIndex < 25; entryIndex++, bytes += 40) {
        status = bitstream_read_bits(&flagBit, 1, &data_0214baf0);
        if (status)
            return status;
        bytes[39] = flagBit != 0;
    }
    status = bitstream_read_reset();
    if (status)
        return status;
    return 0;
}

/* Clears the pause/dialog overlay's saved skirmish state: zero the accumulating
 * tallies in g_skirmish_totals, then clear the saved flag on every overlay item.
 * Called by settings_reset_to_defaults to restore a fresh save state.
 * NOTE (same execution): that caller invokes the paired mission_class_flags_clear_all reset helper
 * immediately before this one; both are plain, unconditionally sequenced subsystem
 * reset calls, and the two callees here are the same zero-and-clear helpers used by
 * the overlay state load/save path. */
void skirmish_overlay_reset_saved_state(void) {
    extern M2C_UNK g_skirmish_totals;
    void skirmish_totals_reset(M2C_UNK *);
    void skirmish_overlay_items_clear_save_flags(void);

    skirmish_totals_reset(&g_skirmish_totals);
    skirmish_overlay_items_clear_save_flags();
}

#pragma thumb on
/* Write the pause/dialog overlay's saved state to the save-data bit stream,
 * mirroring overlay_load_state (the load side): one 32-bit and 22 16-bit fields from
 * g_skirmish_totals, then 35 14-bit values and 25 single-bit flags from
 * g_skirmish_overlay_items. Returns 0 on success or the first stream error code.
 * Byte-for-byte identical to the original, so this has the same execution as
 * the target; bits_truncate/bitstream_write_bits/bitstream_flush are the write
 * counterparts of the read helpers used by overlay_load_state. */
u32 overlay_save_state(void) {
    extern M2C_UNK g_skirmish_totals;
    extern M2C_UNK data_0214baf0;
    extern M2C_UNK g_skirmish_overlay_items;
    u32 bitstream_flush(void);
    u32 bits_truncate(u32, u32);
    u32 bitstream_write_bits(u32 *, u32, M2C_UNK *);
    u32 field00, field04, field06, field08, field0A, field0C, field0E, field10;
    u32 field12, field14, field16, field18, field1A, field20, field22, field1C;
    u32 field1E, field24, field26, field28, field2A, field2C, field2E, field30;
    u32 packed14, flagBit;
    u32 status;
    s32 index;
    u32 entryIndex;
    u16 *stateWord;
    u8 *entry;

    status = bitstream_flush();
    if (status != 0) {
        return status;
    }

    field00 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u32 *, 0), 32);
    status = bitstream_write_bits(&field00, 32, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field04 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 4), 16);
    status = bitstream_write_bits(&field04, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field06 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 6), 16);
    status = bitstream_write_bits(&field06, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field08 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 8), 16);
    status = bitstream_write_bits(&field08, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field0A = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 10), 16);
    status = bitstream_write_bits(&field0A, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field0C = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 12), 16);
    status = bitstream_write_bits(&field0C, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field0E = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 14), 16);
    status = bitstream_write_bits(&field0E, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field10 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 16), 16);
    status = bitstream_write_bits(&field10, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field12 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 18), 16);
    status = bitstream_write_bits(&field12, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field14 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 20), 16);
    status = bitstream_write_bits(&field14, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field16 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 22), 16);
    status = bitstream_write_bits(&field16, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field18 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 24), 16);
    status = bitstream_write_bits(&field18, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field1A = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 26), 16);
    status = bitstream_write_bits(&field1A, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field20 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 32), 16);
    status = bitstream_write_bits(&field20, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field22 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 34), 16);
    status = bitstream_write_bits(&field22, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field1C = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 28), 16);
    status = bitstream_write_bits(&field1C, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field1E = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 30), 16);
    status = bitstream_write_bits(&field1E, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field24 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 36), 16);
    status = bitstream_write_bits(&field24, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field26 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 38), 16);
    status = bitstream_write_bits(&field26, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field28 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 40), 16);
    status = bitstream_write_bits(&field28, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field2A = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 42), 16);
    status = bitstream_write_bits(&field2A, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field2C = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 44), 16);
    status = bitstream_write_bits(&field2C, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field2E = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 46), 16);
    status = bitstream_write_bits(&field2E, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    field30 = bits_truncate(M2C_FIELD(&g_skirmish_totals, u16 *, 48), 16);
    status = bitstream_write_bits(&field30, 16, &data_0214baf0);
    if (status != 0) {
        return status;
    }
    stateWord = (u16 *)&g_skirmish_totals;
    for (index = 0; index < 35; index++) {
        packed14 = bits_truncate(stateWord[25], 14);
        status = bitstream_write_bits(&packed14, 14, &data_0214baf0);
        if (status != 0) {
            return status;
        }
        stateWord++;
    }

    entry = (u8 *)&g_skirmish_overlay_items;
    for (entryIndex = 0; entryIndex < 25; entryIndex++) {
        flagBit = bits_truncate(*(u8 *)(entry + 39), 1);
        status = bitstream_write_bits(&flagBit, 1, &data_0214baf0);
        if (status != 0) {
            return status;
        }
        entry += 40;
    }

    status = bitstream_flush();
    if (status != 0) {
        return status;
    }
    return 0;
}

/*
 * Finalizes the skirmish result. When the current team's stage flag is cleared
 * and the result flag is set, registers the active sim units in the collection
 * and commits the live flag arrays to their saved copies; otherwise restores
 * the saved copies into the live arrays. Reloads settings and stops the sound
 * stream, leaving the settings status in r0 for the caller's default-bg dialog.
 * This rewrite is byte-for-byte identical to the original, so it has the same
 * execution.
 */
void skirmish_overlay_finalize_collection(void) {
    s32 settings_reload_and_stop_stream(M2C_UNK);
    void register_sim_unit_catalog_entries(void);
    void collection_commit_flags(s32);
    void collection_backup_flags(s32);
    extern u8 g_skirmish_session_state[];
    extern u8 g_stage_flags[];
    extern u8 g_skirmish_flags[];
    extern s32 g_collection_manager;
    if (g_stage_flags[M2C_FIELD(&g_skirmish_session_state, u8 *, SKIRMISH_SESSION_FLAG) * SKIRMISH_UNIT_STAT_STRIDE] == SKIRMISH_STAGE_FLAG_CLEARED && M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_RESULT_FLAG) != 0) {
        register_sim_unit_catalog_entries();
        collection_commit_flags(M2C_FIELD(&g_collection_manager, s32 *, 0));
        settings_reload_and_stop_stream(1);
        return;
    }
    collection_backup_flags(M2C_FIELD(&g_collection_manager, s32 *, 0));
    settings_reload_and_stop_stream(1);
}

/* In-place constructor for the overlay's TextBuffer: initialise `object` with
 * text_init and return the same pointer. Registered as a constructor callback
 * beside the overlay_text_object_free destructor.
 * NOTE (same execution): shares the save-arg / call / return-arg thunk shape with
 * widget_owner_reset_state_thunk and the other 3-instruction slot thunks, but it calls
 * text_init, so there is no byte-identical twin. */
s32 overlay_text_object_init(s32 object) {
    M2C_UNK text_init();
    text_init((TextBuffer *)object);
    return object;
}

/*
 * Destructor callback for the skirmish session's item-view records (installed
 * by skirmish_session_destroy via cxx_destroy_array): frees the text buffer
 * whose address is still in r0 (the passed-in object) with text_free, then
 * returns that same object. This rewrite is byte-for-byte identical, so it has
 * the same execution as the original.
 * NOTE (same execution): the pass-through thunk body is byte-identical to the
 * other 3-instruction destructor thunks widget_owner_reset_state_thunk,
 * user_radio_button_widget_slot_00, selection_changed_event_slot_01,
 * resource_detail_widget_clear_thunk, user_units_tab_slot_00,
 * user_score_tab_slot_00, user_pause_menu_top_screen_slot_00 and
 * user_store_movies_slot_00 (only the called callee differs), and to the paired
 * initializer overlay_text_object_init in this file (text_init in place of
 * text_free).
 */
s32 overlay_text_object_free(s32 object) {
    M2C_UNK text_free();
    text_free();
    return object;
}

/*
 * Destroys the skirmish session state (the object passed in, g_skirmish_session_state
 * at runtime) in reverse construction order: the four text buffers of the embedded
 * text window, its main text buffer, the four item-view records and the two gfx lists.
 * This is the register_cleanup destructor installed for g_skirmish_session_state.
 * NOTE (same execution): no byte-identical whole-function twin exists -- the closest,
 * query_state_destroy, frees a different field layout; the helper array_u32_slot_00
 * is byte-identical to s_list_dtor,
 * bit_array2_d_slot_00 and array_vector2u8_slot_00.
 */
s32 skirmish_session_destroy(s32 session) {
    M2C_UNK array_u32_slot_00(s32);
    M2C_UNK text_free();
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    cxx_destroy_array((M2C_UNK *)(session + SKIRMISH_TEXT_WINDOW + TW_TEXT_LIST), TW_TEXT_LIST_COUNT, TW_TEXT_LIST_STRIDE, (M2C_UNK *)&text_free);
    text_free(session + SKIRMISH_TEXT_WINDOW + TW_MAIN_TEXT);
    cxx_destroy_array((M2C_UNK *)(session + SKIRMISH_ITEM_RECORDS), SKIRMISH_RECORD_COUNT, ITEM_VIEW_RECORD_STRIDE, (M2C_UNK *)&overlay_text_object_free);
    array_u32_slot_00(session + SKIRMISH_GFX_LIST_B);
    array_u32_slot_00(session + SKIRMISH_GFX_LIST_A);
    return session;
}

s32 overlay_item_text_init(s32 item) {
    M2C_UNK text_init(s32);

    /* Clears the TextBuffer at +24 of a skirmish overlay item record and returns the
     * record. NOTE (same execution): overlay_free_text24 shares this
     * call-helper-then-return-self body with text_free, as do widget_owner_finish_lerp
     * and dialog_panel_desc_slot_00 with their own helpers. */
    text_init(item + SKIRMISH_OVERLAY_RECORD_TEXT);
    return item;
}

/*
 * Free the TextBuffer embedded at +24 of a skirmish overlay item record and
 * return the record pointer; this is the element destructor installed for
 * g_skirmish_overlay_items.
 * NOTE (same execution): overlay_item_text_init has the same
 * call-on-field-then-return-self shape with text_init instead of text_free;
 * dialog_panel_desc_slot_00 and widget_owner_finish_lerp use that identical
 * wrapper with different field offsets and callees.
 */
s32 overlay_free_text24(s32 record) {
    M2C_UNK text_free(s32);
    text_free(record + SKIRMISH_OVERLAY_RECORD_TEXT);
    return record;
}

/*
 * Destroys the g_skirmish_overlay_items table: runs overlay_free_text24
 * (which frees the text object at +24) on each of its SKIRMISH_OVERLAY_ITEM_COUNT
 * SKIRMISH_OVERLAY_ITEM_STRIDE-byte records.
 * NOTE (same execution): this is the cxx_destroy_array skeleton shared byte-for-byte
 * with destroy_query_result_buffers, destroy_query_pending_lists,
 * world_view_selection_buckets_destroy and destroy_hud_byte_tables; only the table,
 * count, stride and element destructor differ.
 */
void skirmish_overlay_items_destroy(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_skirmish_overlay_items;
    cxx_destroy_array(&g_skirmish_overlay_items, SKIRMISH_OVERLAY_ITEM_COUNT, SKIRMISH_OVERLAY_ITEM_STRIDE, (M2C_UNK *)&overlay_free_text24);
}

void overlay_begin_query_for_state(void) {
    M2C_UNK map_follow_query_begin(M2C_UNK, M2C_UNK);
    M2C_UNK create_map_action_follow_query(M2C_UNK, M2C_UNK);
    M2C_UNK create_direction_query(M2C_UNK, M2C_UNK);
    extern s8 g_dialog_overlay_state;
    /* Arm the query creator for whichever overlay sub-screen is currently open:
     * map follow (7), map-action follow (9) or direction (10); other states do nothing.
     * NOTE (same execution): the three query creators share the collect-tiles /
     * build-order / enqueue-effect / close-cursor skeleton; they differ only in the
     * state/flags they gate on and the target/positions they pass to the order builder. */
    switch (M2C_FIELD(&g_dialog_overlay_state, s32 *, OVERLAY_STATE)) {
    case OVERLAY_STATE_MAP_FOLLOW:
        map_follow_query_begin(0, 0);
        return;
    case OVERLAY_STATE_MAP_ACTION_FOLLOW:
        create_map_action_follow_query(0, 0);
        return;
    case OVERLAY_STATE_DIRECTION_QUERY:
        create_direction_query(0, 0);
        return;
    }
}

/* Dispatch OVERLAY_EVENT_RESET (0) to the dialog overlay: clear the saved overlay
 * state and hide the panel window.  NOTE (same execution): the event-0 dispatch
 * tail is the same one used by query_cursor_prepare and
 * dialog_overlay_queue_stand_ground; no whole-function byte twin is known. */
void overlay_dispatch_cancel_event(void) {
    overlay_dispatch_dialog_event(OVERLAY_EVENT_RESET);
}

/*
 * Ensure the world-view query cursor exists, reset its state and reset the dialog
 * overlay event: if g_drag_manager is NULL, allocate a 16-byte effect (allocator
 * record g_query_cursor_alloc_tag, id QUERY_CURSOR_EFFECT_ID) and initialise it via
 * drag_manager_init; clear the cursor's active/dragged flags with
 * query_cursor_reset_state; then dispatch dialog event 0.
 * NOTE (same execution): the lazy-create prefix matches unit_query_is_active and
 * world_view_begin_query_selection; no whole function is byte-identical to either.
 */
void query_cursor_prepare(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 drag_manager_init();
    M2C_UNK query_cursor_reset_state(s32);
    extern M2C_UNK g_query_cursor_alloc_tag;
    extern s32 g_drag_manager;
    s32 cursor;

    if (g_drag_manager == 0) {
        cursor = effect_alloc(QUERY_CURSOR_EFFECT_SIZE, &g_query_cursor_alloc_tag, QUERY_CURSOR_EFFECT_ID);
        if (cursor != 0) {
            cursor = drag_manager_init();
        }
        g_drag_manager = cursor;
    }
    query_cursor_reset_state(g_drag_manager);
    overlay_dispatch_dialog_event(0);
}

/*
 * Ensures the dialog/unit-action selection manager exists, forwards the incoming
 * user action to it, and — when the action is idle (subcode 0, byte 29 clear) —
 * builds a unit-action filter from the active selection mode, the selected board
 * positions and the action's query kind/input state, centres the target rectangle
 * on the dialog's saved board position (g_dialog_saved_board_x/y), writes that tile into
 * `query` (UNIT_ACTION_TILE_X/Y) and selects the first matching unit action into
 * it. Returns the manager result, or the selected action id when one matched.
 * `query` is the query/filter object being filled; `action` is the user action
 * being resolved. NOTE: no byte-identical twin — func_020a8794 has the same
 * structure but calls different filter-seed/select helpers, so execution differs.
 */
s32 unit_action_select_from_query(void *query, void *action) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK add_selection_mode_filter_bits(M2C_UNK *);
    M2C_UNK add_action_state_filter_bits(M2C_UNK *, void *);
    M2C_UNK add_selected_position_filter_bits(M2C_UNK *);
    M2C_UNK filter_clear(M2C_UNK *);
    s32 unit_action_select_matching(void *, M2C_UNK *);
    M2C_UNK user_action_query_reset(void);
    void unit_action_set_target_rect(void *, s16, s16, s16, s16);
    s32 drag_manager_init(void);
    s32 func_020af040(s32, void *, void *);
    extern M2C_UNK g_query_cursor_alloc_tag;
    extern s16 g_dialog_saved_board_x;
    extern s16 g_dialog_saved_board_y;
    extern s32 g_drag_manager;
    struct {
        u32 a[5];
    } filter;
    s32 result;
    s16 centerY, centerX;
    u16 tileY, tileX;

    user_action_query_reset();
    if (g_drag_manager == 0) {
        result = effect_alloc(QUERY_CURSOR_EFFECT_SIZE, &g_query_cursor_alloc_tag, QUERY_CURSOR_EFFECT_ID);
        if (result != 0) {
            result = drag_manager_init();
        }
        g_drag_manager = result;
    }
    result = func_020af040(g_drag_manager, query, action);
    if (result == 0) {
        if (M2C_FIELD(action, s32 *, USER_ACTION_SUBCODE) == 0 && action != NULL && M2C_FIELD(action, u8 *, USER_ACTION_STATE_29) == 0) {
            filter_clear((M2C_UNK *)&filter);
            add_selection_mode_filter_bits((M2C_UNK *)&filter);
            add_selected_position_filter_bits((M2C_UNK *)&filter);
            add_action_state_filter_bits((M2C_UNK *)&filter, action);
            centerY = g_dialog_saved_board_y;
            centerX = g_dialog_saved_board_x;
            unit_action_set_target_rect(query, centerX, centerY, centerX, centerY);
            tileY = *(u16 *)&g_dialog_saved_board_y;
            tileX = *(u16 *)&g_dialog_saved_board_x;
            M2C_FIELD(query, u16 *, UNIT_ACTION_TILE_X) = tileX;
            M2C_FIELD(query, u16 *, UNIT_ACTION_TILE_Y) = tileY;
            return unit_action_select_matching(query, (M2C_UNK *)&filter);
        }
    }
    return result;
}

/*
 * Rebuilds the dialog's text panel when it is open: re-creates it from the cached
 * text/widget id in g_dialog_gfx_state using the panel descriptor.  No other
 * function has the same execution.
 */
void dialog_overlay_rebuild_panel(void) {
    M2C_UNK overlay_create_text_panel(M2C_UNK *, s32, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_dialog_panel_desc;
    extern M2C_UNK g_dialog_gfx_state;
    extern M2C_UNK g_dialog_panel_state;
    extern M2C_UNK data_021576b8;
    if (M2C_FIELD(&g_dialog_panel_state, u8 *, DIALOG_PANEL_STATE_OPEN) != 0) {
        overlay_create_text_panel(&g_dialog_panel_desc, M2C_FIELD(&g_dialog_gfx_state, s32 *, DIALOG_GFX_TEXT_ID), &data_021576b8, 0);
    }
}

s32 unit_query_is_active(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 drag_manager_init();
    extern M2C_UNK g_query_cursor_alloc_tag;
    extern s32 g_drag_manager;
    s32 manager;

    /* Return non-zero while a unit query is in progress: lazily create the query
     * cursor effect when needed, then read its active-query flag at +4.
     * NOTE (same execution): the lazy-create prefix is shared with
     * world_view_begin_query_selection and query_cursor_prepare (query_cursor_ensure);
     * no whole function is byte-identical to either. */
    if (g_drag_manager == 0) {
        manager = effect_alloc(QUERY_CURSOR_EFFECT_SIZE, &g_query_cursor_alloc_tag, QUERY_CURSOR_EFFECT_ID);
        if (manager != 0)
            manager = drag_manager_init();
        g_drag_manager = manager;
    }
    return M2C_FIELD(g_drag_manager, u8 *, QUERY_CURSOR_FLAG_ACTIVE) != 0;
}

#pragma thumb on
/* Initialises the pause/dialog overlay manager (active flag set, state cleared)
 * and registers its 23 dialog event callbacks through event_handler_register.
 * The ids cover confirm/cancel, item use and the 36..50 menu actions.
 * NOTE (same execution): func_020e2b68 is the sibling world-view registrar that
 * fills the same callback table with a different id/callback set; no other
 * function registers this exact group of dialog handlers.
 */
void overlay_register_event_handlers(void) {
    extern s8 g_dialog_overlay_state;
    void event_handler_register(s32, void *, s32);
    void dialog_overlay_confirm_move_order();
    void dialog_overlay_cancel();
    void dialog_overlay_use_item();
    void dialog_overlay_item_text();
    void dialog_overlay_garrison_item();
    void dialog_overlay_play_unit_order();
    void dialog_overlay_submit_unit_order();
    void dialog_overlay_show_reject_text();
    void close_map_follow_query();
    void func_020aa9f8();
    M2C_UNK map_follow_query_begin(M2C_UNK, M2C_UNK);
    void close_map_action_follow();
    void func_020aae64();
    M2C_UNK create_map_action_follow_query(M2C_UNK, M2C_UNK);
    void resolve_direction_query_target();
    void direction_query_drag_handler();
    M2C_UNK create_direction_query(M2C_UNK, M2C_UNK);
    void resolve_select_query_target();
    void resolve_select_query_target_thunk();
    void create_select_query();
    void unit_info_overlay_begin_selection();
    void unit_info_overlay_event_handler();
    void unit_info_overlay_copy_board_pos();
    g_dialog_overlay_state = 1;
    M2C_FIELD(&g_dialog_overlay_state, s32 *, OVERLAY_STATE) = 0;
    event_handler_register(11, &dialog_overlay_confirm_move_order, 0);
    event_handler_register(12, &dialog_overlay_cancel, 0);
    event_handler_register(18, &dialog_overlay_use_item, 0);
    event_handler_register(19, &dialog_overlay_item_text, 0);
    event_handler_register(20, &dialog_overlay_garrison_item, 0);
    event_handler_register(21, &dialog_overlay_play_unit_order, 0);
    event_handler_register(22, &dialog_overlay_submit_unit_order, 0);
    event_handler_register(24, &dialog_overlay_show_reject_text, 0);
    event_handler_register(36, &close_map_follow_query, 0);
    event_handler_register(37, &func_020aa9f8, 0);
    event_handler_register(38, &map_follow_query_begin, 0);
    event_handler_register(45, &close_map_action_follow, 0);
    event_handler_register(46, &func_020aae64, 0);
    event_handler_register(47, &create_map_action_follow_query, 0);
    event_handler_register(48, &resolve_direction_query_target, 0);
    event_handler_register(49, &direction_query_drag_handler, 0);
    event_handler_register(50, &create_direction_query, 0);
    event_handler_register(42, &resolve_select_query_target, 0);
    event_handler_register(43, &resolve_select_query_target_thunk, 0);
    event_handler_register(44, &create_select_query, 0);
    event_handler_register(39, &unit_info_overlay_begin_selection, 0);
    event_handler_register(40, &unit_info_overlay_event_handler, 0);
    event_handler_register(41, &unit_info_overlay_copy_board_pos, 0);
}

/* Deactivates the pause/dialog overlay manager by clearing its active byte (the
 * counterpart of overlay_register_event_handlers, which sets it to 1).
 * NOTE (same execution): camera_ctrl_disable clears its own manager's byte with
 * the same ldr/mov/strb sequence, and dialog_overlay_clear_phase_flag clears this manager's phase
 * byte at +2 with the same single byte store; only the global/offset differs. */
void overlay_shutdown(void) {
    extern s8 g_dialog_overlay_state;
    M2C_FIELD(&g_dialog_overlay_state, s8 *, OVERLAY_ACTIVE_FLAG) = 0;
}

/* Close the open dialog panel: advance the window's fade lerp and tick the dialog's
 * sprite UI engine through vtable slot 2. NOTE (same execution): no byte-identical twin;
 * dialog_overlay_rebuild_panel shares only the panel-open flag test. */
void dialog_overlay_close_panel(void) {
    M2C_UNK lerp_update(M2C_UNK *);
    extern M2C_UNK g_dialog_panel_state;
    extern M2C_UNK g_dialog_window_lerp;
    extern void *g_dialog_sprite_engine;
    if (M2C_FIELD(&g_dialog_panel_state, u8 *, DIALOG_PANEL_STATE_OPEN) != 0) {
        lerp_update(&g_dialog_window_lerp);
        M2C_FIELD(g_dialog_sprite_engine, void (**)(void *), SPRITE_UI_VTABLE_SLOT_02)(&g_dialog_sprite_engine);
    }
}

/*
 * Main overlay event dispatcher. It first closes any sub-screen matching the
 * current state at g_dialog_overlay_state+28 (7/9/10/8), then switches on the event id:
 * ids 1..10/15 set the panel's text index (174..184) through
 * g_dialog_overlay_state+24, ids 7..10 also run the corresponding selection action, ids
 * 11..13 run window scripts, 16/17 store the state, and 15 picks the item text
 * from g_unit_stats_catalog. Finally the panel's hidden bit (bit 1 at +4) is cleared or
 * set from the event id and the state at +28 is updated.
 */
#pragma thumb on
void overlay_dispatch_dialog_event(s32 eventId) {
    extern s8 g_dialog_overlay_state;
    extern M2C_UNK g_dialog_overlay_move_order_param, g_selected_board_pos, g_dialog_window_lerp, g_unit_stats_catalog;
    void map_follow_reset(void), close_map_action_follow_query(void), dialog_close_direction_query(void), close_select_query(void), dialog_overlay_clear_phase_flag(void), dialog_overlay_queue_stand_ground(void);
    s32 query_enqueue_pending_effect();
    void map_follow_init_from_selected_pos(void *, void *), map_action_follow_init_from_selected_pos(void *, void *), direction_query_init_from_selected_pos(void *, void *), select_query_init_from_selected_pos(void *, void *);
    void lerp_finish(void *), unit_info_select_entry(void *, u32), make_produce_entity_order(void *, void *, void *), make_research_upgrade_order(void *, void *);
    void *get_query_state(void);
    u8 *panel;
    switch (M2C_FIELD(&g_dialog_overlay_state, u32 *, OVERLAY_STATE)) {
    case 7:
        map_follow_reset();
        break;
    case 9:
        close_map_action_follow_query();
        break;
    case 10:
        dialog_close_direction_query();
        break;
    case 8:
        close_select_query();
        break;
    }
    switch (eventId) {
    case 1:
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 174;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 2:
        dialog_overlay_clear_phase_flag();
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 178;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 3:
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 181;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 4:
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 180;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 5:
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 182;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 6:
        dialog_overlay_queue_stand_ground();
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 183;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        return;
    case 7:
        map_follow_init_from_selected_pos(&g_selected_board_pos, M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 4));
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 179;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 9:
        map_action_follow_init_from_selected_pos(&g_selected_board_pos, M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 4));
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 179;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 10:
        direction_query_init_from_selected_pos(&g_selected_board_pos, M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 4));
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 179;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 8:
        select_query_init_from_selected_pos(&g_selected_board_pos, M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 4));
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 179;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        break;
    case 16:
        M2C_FIELD(&g_dialog_overlay_state, u32 *, OVERLAY_STATE) = eventId;
        return;
    case 17:
        lerp_finish(&g_dialog_window_lerp);
        M2C_FIELD(&g_dialog_overlay_state, u32 *, OVERLAY_STATE) = eventId;
        return;
    case 11:
        make_produce_entity_order(M2C_FIELD(get_query_state(), void **, QUERY_STATE_ID), &g_selected_board_pos, M2C_FIELD(&g_dialog_overlay_move_order_param, void **, 4));
        query_enqueue_pending_effect();
        return;
    case 12:
        make_research_upgrade_order(M2C_FIELD(get_query_state(), void **, QUERY_STATE_ID), &g_selected_board_pos);
        query_enqueue_pending_effect();
        return;
    case 13:
        make_research_upgrade_order(M2C_FIELD(get_query_state(), void **, QUERY_STATE_ID), &g_selected_board_pos);
        query_enqueue_pending_effect();
        return;
    case 15:
        unit_info_select_entry(&g_selected_board_pos, M2C_FIELD(&g_dialog_overlay_state, u32 *, OVERLAY_ITEM_INDEX));
        panel = M2C_FIELD(&g_dialog_overlay_state, u8 **, OVERLAY_PANEL_PTR);
        M2C_FIELD(M2C_FIELD(panel, void **, PANEL_WINDOW_PTR), u16 *, WINDOW_TEXT_ID) = 184;
        if (M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR))
            *M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR) |= WINDOW_FLAG_REFRESH;
        if (M2C_FIELD((u8 *)&g_unit_stats_catalog + M2C_FIELD(&g_dialog_overlay_state, u32 *, OVERLAY_ITEM_INDEX) * 20, u32 *, 8) & 64)
            return;
        break;
    }
    if (eventId) {
        panel = M2C_FIELD(M2C_FIELD(&g_dialog_overlay_state, void **, OVERLAY_PANEL_PTR), u8 **, PANEL_WINDOW_PTR);
        *panel &= ~WINDOW_FLAG_HIDDEN;
    } else {
        panel = M2C_FIELD(M2C_FIELD(&g_dialog_overlay_state, void **, OVERLAY_PANEL_PTR), u8 **, PANEL_WINDOW_PTR);
        *panel |= WINDOW_FLAG_HIDDEN;
    }
    M2C_FIELD(&g_dialog_overlay_state, u32 *, OVERLAY_STATE) = eventId;
}
void overlay_set_panel(void *panel) {
    extern s8 g_dialog_overlay_state;
    u8 *windowFlags;

    /* Registers a panel descriptor with the dialog overlay and hides its window:
     * stores the descriptor at g_dialog_overlay_state+OVERLAY_PANEL_PTR, then ORs
     * WINDOW_FLAG_HIDDEN into the flag byte of the window hung off that panel.
     * NOTE (same execution): world_view_blink_attach_element, msg_set_icon_index,
     * selection_panel_attach_cursor_widget and cases 609-613 of
     * user_world_view_screen_slot_08 run this same store-then-raise-flag-2 body;
     * the hide-panel tail of overlay_dispatch_dialog_event raises the same window flag. */
    M2C_FIELD(&g_dialog_overlay_state, void **, OVERLAY_PANEL_PTR) = panel;
    windowFlags = M2C_FIELD(panel, u8 **, PANEL_WINDOW_PTR);
    *windowFlags |= WINDOW_FLAG_HIDDEN;
}

/* Dialog event 24: show the "rejected" text cue at the board tile of the acted-on
 * item ref. Builds a scratch board position from the ref, displays the rejection
 * panel with text id DIALOG_TEXT_ITEM_REJECTED, then resets the overlay to event 0.
 * NOTE (same execution): the rejected branch of dialog_overlay_use_item (event 18)
 * builds the same panel from the item ref with the same text id. */
void dialog_overlay_show_reject_text(M2C_UNK item) {
    M2C_UNK overlay_create_text_panel(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos_from_ref_current(M2C_UNK *, M2C_UNK);
    M2C_UNK cueBoardPos[2];

    /* Dialog event 24: raise the item-rejected text cue at the acted-on item's
     * board position, then reset the overlay to state 0.
     * NOTE (same execution): the make-cue / show-panel / reset skeleton is shared
     * with dialog_overlay_use_item and dialog_overlay_confirm_move_order; this
     * handler is the bare form with no query or order work. */
    make_board_pos_from_ref_current(cueBoardPos, item);
    overlay_create_text_panel(cueBoardPos, DIALOG_TEXT_ITEM_REJECTED, 0, 1);
    overlay_dispatch_dialog_event(OVERLAY_EVENT_RESET);
}

/* Builds/refreshes the dialog text panel: projects the board position into screen
 * space, rejects off-screen positions, puts the 16x16 icon and the widget's
 * animation/resource on the sprite UI engine, caches the input bytes and text id,
 * and starts the window-open lerp when forced or when the panel was closed. */
M2C_UNK overlay_create_text_panel(M2C_UNK *board_pos, s32 textId, M2C_UNK *position, s32 force) {
    void sprite_ui_engine_set_anim(void *, void *, s32, s32);
    void sprite_ui_engine_set_shade(void *, s32);
    void lerp_start(void *, s32 *, s32 *, s32, s32);
    void lerp_finish(void *);
    u8 *get_current_ref(void);
    s32 project_board_pos_to_screen(void *, void *, M2C_UNK, s32);
    s32 get_widget_anim(s32, s32);
    s32 get_widget_gfx_id(s32);
    void point2d_init(void *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    extern s32 g_game_state_root, gp_field_state;
    extern M2C_UNK g_dialog_panel_desc, g_dialog_gfx_state, g_dialog_window_lerp, g_dialog_panel_state;
    extern void *g_dialog_sprite_engine;
    s16 screen_pos[4], icon_rect[4], pos_bytes[4];
    s32 lerp_from, lerp_to;
    s32 screen_x, screen_y, anim_id, gfx_id;
    u8 *input_ref;
    M2C_FIELD(&g_dialog_panel_desc, u8 *, DIALOG_PANEL_DESC_X) = M2C_FIELD(board_pos, u8 *, DIALOG_PANEL_DESC_X);
    M2C_FIELD(&g_dialog_panel_desc, u8 *, DIALOG_PANEL_DESC_Y) = M2C_FIELD(board_pos, u8 *, DIALOG_PANEL_DESC_Y);
    point2d_init(screen_pos);
    copy_byte_board_pos((M2C_UNK *)pos_bytes, board_pos);
    project_board_pos_to_screen((void *)gp_field_state, screen_pos, (M2C_UNK)pos_bytes, 1);
    screen_pos[2] += 4;
    screen_x = screen_pos[2];
    if (screen_x < -24 || (screen_y = screen_pos[3]) < -16 || screen_x > DIALOG_SCREEN_MAX_X || screen_y > DIALOG_SCREEN_MAX_Y) {
        lerp_finish(&g_dialog_window_lerp);
        return;
    }
    icon_rect[0] = screen_x;
    icon_rect[1] = screen_y;
    icon_rect[2] = DIALOG_ICON_SIZE;
    icon_rect[3] = DIALOG_ICON_SIZE;
    input_ref = get_current_ref();
    M2C_FIELD(&g_dialog_panel_state, u8 *, DIALOG_INPUT_A) = input_ref[0];
    M2C_FIELD(&g_dialog_panel_state, u8 *, DIALOG_INPUT_B) = input_ref[1];
    M2C_FIELD(&g_dialog_gfx_state, s32 *, DIALOG_GFX_TEXT_ID) = textId;
    anim_id = get_widget_anim(textId, 0);
    if (anim_id) {
        gfx_id = get_widget_gfx_id(textId);
        sprite_ui_engine_set_anim(&g_dialog_sprite_engine, icon_rect, anim_id,
                      M2C_FIELD(g_game_state_root + M2C_FIELD(g_game_state_root + gfx_id * GFX_RESOURCE_STRIDE, u8 *, GFX_RESOURCE_ID_OFFSET) * 4, s32 *, 4));
        sprite_ui_engine_set_shade(&g_dialog_sprite_engine, 0);
        if (force || !(screen_x = M2C_FIELD(&g_dialog_panel_state, u8 *, DIALOG_PANEL_STATE_OPEN))) {
            lerp_from = DIALOG_LERP_ALPHA_FULL;
            lerp_to = 0;
            lerp_start(&g_dialog_window_lerp, &lerp_from, &lerp_to, DIALOG_LERP_DURATION, 1);
        } else
            return screen_x;
    }
}

/*
 * Projects a board position into field-scene screen space: board_pos_to_fx makes a Q12
 * pixel vector, fx_sub_q12_ptr subtracts the field scene origin (x at 94, y at 96), and
 * the Q12 differences go out as s16 pixels at +4/+6 of the output point.  When
 * allowOffscreen is 0 a position outside the screen bounds is rejected with 0.
 * Same execution as the original: only identifier names and named constants changed.
 */
s32 project_board_pos_to_screen(void *scene, void *screenPos, M2C_UNK boardPos, s32 allowOffscreen) {
    M2C_UNK fx_sub_q12_ptr(M2C_UNK *, s32 *, s32 *);
    M2C_UNK board_pos_to_fx(M2C_UNK *, M2C_UNK);
    s32 screenYQ12;
    s32 screenXQ12;
    M2C_UNK boardVec;
    s32 originXQ12;
    M2C_UNK xDiffOut;
    s32 originYQ12;
    M2C_UNK yDiffOut;
    s16 outY;

    board_pos_to_fx(&boardVec, boardPos);
    originXQ12 = M2C_FIELD(scene, s16 *, FIELD_SCENE_ORIGIN_X) << 12;
    fx_sub_q12_ptr(&xDiffOut, &screenXQ12, &originXQ12);
    originYQ12 = M2C_FIELD(scene, s16 *, FIELD_SCENE_ORIGIN_Y) << 12;
    fx_sub_q12_ptr(&yDiffOut, &screenYQ12, &originYQ12);
    if ((allowOffscreen == 0) && ((screenXQ12 < 0) || (screenXQ12 > PROJ_SCREEN_X_Q12_MAX) || (screenYQ12 < 0) || (screenYQ12 > PROJ_SCREEN_Y_Q12_MAX))) {
        return 0;
    }
    outY = screenYQ12 >> 12;
    M2C_FIELD(screenPos, s16 *, PROJ_SCREEN_POS_X) = (s16)(screenXQ12 >> 12);
    M2C_FIELD(screenPos, s16 *, PROJ_SCREEN_POS_Y) = outY;
    return 1;
}

/* Dialog-overlay event 18: tests the acted-on item's +36 filter word for the "use" bit and submits
 * it at its board tile through make_attack_order; otherwise it retries with the alternate filter
 * (gated by flag 31), dispatches a second order descriptor, then raises a used (174) or rejected
 * (193) text cue at the item's position. Same execution as dialog_overlay_play_unit_order (event 21),
 * dialog_overlay_garrison_item (event 20) and dialog_overlay_submit_unit_order (event 22), which run the same entity-ref vector /
 * filter / order / text-cue sequence for units. */
void dialog_overlay_use_item(void *item) {
    M2C_UNK make_attack_order();
    M2C_UNK func_02005600(s32 window, M2C_UNK *targets, M2C_UNK *order_desc);
    void *get_query_state();
    M2C_UNK filter_set_bit(M2C_UNK *filter, M2C_UNK bit);
    M2C_UNK filter_clear(M2C_UNK *filter);
    s32 filter_matches(M2C_UNK *filter, void *bits);
    M2C_UNK make_board_pos_from_ref_current(M2C_UNK *cue_pos, M2C_UNK item_ref);
    M2C_UNK make_query_max_corner_from_params();
    M2C_UNK overlay_create_text_panel(M2C_UNK *cue_pos, M2C_UNK text_id, M2C_UNK *unused, M2C_UNK mode);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *targets);
    s32 is_flag_set(M2C_UNK flag);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *vec, M2C_UNK count);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *vec);
    struct Pair {
        u8 x;
        u8 y;
    };
    M2C_UNK order_targets[6];
    M2C_UNK use_filter[5];
    M2C_UNK alt_filter[5];
    M2C_UNK order_desc[2];
    M2C_UNK used_cue[2];
    M2C_UNK rejected_cue[2];
    struct Pair item_tile;
    s32 world_window;
    s32 show_text;

    pair_vec_init(order_targets, 1);
    collect_team_compatible_selected_tiles(order_targets);
    filter_clear(use_filter);
    filter_set_bit(use_filter, DIALOG_ITEM_FILTER_USE);
    show_text = 1;
    if (filter_matches(use_filter, (u8 *)item + 36) != 0) {
        item_tile.x = (u8)M2C_FIELD(item, u8 *, DIALOG_ITEM_TILE_X);
        item_tile.y = (u8)M2C_FIELD(item, u8 *, DIALOG_ITEM_TILE_Y);
        world_window = M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID);
        make_attack_order(world_window, order_targets, item_tile);
        query_enqueue_pending_effect();
    } else {
        filter_clear(alt_filter);
        filter_set_bit(use_filter, DIALOG_ITEM_FILTER_ALT);
        if (filter_matches(alt_filter, (u8 *)item + 36) != 0) {
            show_text = is_flag_set(31);
        }
        if (show_text != 0) {
            make_query_max_corner_from_params(order_desc, item);
            func_02005600(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), order_targets, order_desc);
            query_enqueue_pending_effect();
        }
    }
    overlay_dispatch_dialog_event(0);
    if (show_text != 0) {
        make_board_pos_from_ref_current(used_cue, (M2C_UNK)item);
        overlay_create_text_panel(used_cue, DIALOG_TEXT_ITEM_USED, 0, 1);
    } else {
        make_board_pos_from_ref_current(rejected_cue, (M2C_UNK)item);
        overlay_create_text_panel(rejected_cue, DIALOG_TEXT_ITEM_REJECTED, 0, 1);
    }
    array_entity_ref_slot_00(order_targets);
}

/*
 * Dialog-overlay event 11 (confirm): builds the target board position from the acted-on
 * item, collects the compatible selected tiles and submits a move order with the overlay's
 * move-order parameter block, advances the overlay to the "order done" state and raises the
 * confirmation text cue. Same execution as world_view_move_order (event 10), which runs the
 * same query/collect/order/cue/cleanup skeleton with a different parameter block, event and
 * text id.
 */
void dialog_overlay_confirm_move_order(M2C_UNK item) {
    M2C_UNK make_move_order(s32, void *, void *, void *);
    void *get_query_state();
    M2C_UNK overlay_create_text_panel(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos_from_ref_current(M2C_UNK *, M2C_UNK);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect();
    M2C_UNK pair_vec_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    extern M2C_UNK g_dialog_overlay_move_order_param;
    u32 selected_tiles[6];
    u32 board_pos[2];

    /* Dialog event 11: submit a move order for the compatible selected tiles at
     * the acted-on item's board position, advance the overlay to state 16 and
     * show the confirmation cue. SAME EXECUTION as world_view_move_order in
     * main_020E2408.c - they share the query/order/cue/cleanup pipeline and
     * differ only in the state dispatch (event 16) and text id (175 vs 176). */
    make_board_pos_from_ref_current(board_pos, item);
    pair_vec_init(selected_tiles, 1);
    collect_team_compatible_selected_tiles(selected_tiles);
    make_move_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), selected_tiles, board_pos, &g_dialog_overlay_move_order_param);
    query_enqueue_pending_effect();
    overlay_dispatch_dialog_event(OVERLAY_EVENT_MOVE_ORDER_DONE);
    overlay_create_text_panel(board_pos, DIALOG_TEXT_MOVE_ORDER_CONFIRM, 0, 1);
    array_entity_ref_slot_00(selected_tiles);
}

/* Dialog event 12 (cancel): dismiss the pause/dialog overlay by resetting it to
 * the idle state (OVERLAY_EVENT_RESET) and return the world view's active group to
 * none (WORLD_VIEW_GROUP_COUNT) on the UI state's active object. NOTE (same
 * execution): no other function has this exact reset-and-deactivate body; the
 * reset-then-return-to-no-group tail is shared with the world-view order handlers
 * in main_020E2408.c, which do their order work before it. */
void dialog_overlay_cancel(void) {
    M2C_UNK world_view_switch_group(s32, M2C_UNK);
    extern M2C_UNK g_ui_state;
    overlay_dispatch_dialog_event(OVERLAY_EVENT_RESET);
    world_view_switch_group(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ), WORLD_VIEW_GROUP_COUNT);
}

/* Dialog event handler 2: clears the overlay manager's phase/clearable flag at
 * g_dialog_overlay_state+OVERLAY_PHASE_FLAG before the dispatcher shows this
 * event's text. This rewrite compiles byte-for-byte identically, so it has the
 * same execution as the original.
 * NOTE (same execution): func_020a89f0 clears this manager's active byte and
 * camera_ctrl_disable clears its own manager's byte with the same
 * ldr/mov/strb sequence, and msg_mark_flag_seen has the same single byte-store
 * shape (it stores 1 instead of 0); only the global, offset or value differs,
 * so none is a byte-identical twin. */
void dialog_overlay_clear_phase_flag(void) {
    extern s8 g_dialog_overlay_state;
    M2C_FIELD(&g_dialog_overlay_state, s8 *, OVERLAY_PHASE_FLAG) = 0;
}

/* Dialog event handler 19: builds the item-description panel in two phases.  The
 * first call caches the acted-on item's board position and sets the phase flag;
 * the second collects the units matching the current simulation query, submits
 * the description text panel and releases the temporary collections.
 * NOTE (same execution): the "cache board position, then build panel" shape is
 * also used by resolve_select_query_target, while the second phase shares the entity-ref/
 * text-panel sequence with dialog_overlay_use_item, dialog_overlay_play_unit_order,
 * dialog_overlay_garrison_item and dialog_overlay_submit_unit_order (all run the same collection/cue flow). */
void dialog_overlay_item_text(void *item) {
    M2C_UNK make_patrol_order(s32, M2C_UNK *, M2C_UNK *);
    void *get_query_state(void);
    M2C_UNK overlay_create_text_panel(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK make_query_max_corner_from_params(M2C_UNK *, void *);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK pair_vec_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    M2C_UNK array_vector2u8_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_vector2u8_slot_00(M2C_UNK *);
    M2C_UNK array_vector2u8_push(M2C_UNK *, M2C_UNK *);
    M2C_UNK copy_byte_board_pos(M2C_UNK *, M2C_UNK *);
    extern s8 g_dialog_overlay_state;
    extern M2C_UNK g_cursor_widget, g_dialog_board_pos_a, g_dialog_board_pos_b;
    u8 scratch[80];

    if (M2C_FIELD(&g_dialog_overlay_state, u8 *, OVERLAY_PHASE_FLAG) == 0) {
        make_query_max_corner_from_params((M2C_UNK *)&scratch[24], item);
        M2C_FIELD(&g_cursor_widget, u8 *, 28) = scratch[28];
        M2C_FIELD(&g_cursor_widget, u8 *, 29) = scratch[29];
        M2C_FIELD(&g_dialog_overlay_state, u8 *, OVERLAY_PHASE_FLAG) = 1;
        overlay_create_text_panel(&g_dialog_board_pos_a, DIALOG_TEXT_ITEM_DESC, 0, 1);
        return;
    }
    make_query_max_corner_from_params((M2C_UNK *)&scratch[16], item);
    M2C_FIELD(&g_cursor_widget, u8 *, 12) = scratch[20];
    M2C_FIELD(&g_cursor_widget, u8 *, 13) = scratch[21];
    pair_vec_init((M2C_UNK *)&scratch[56], 1);
    collect_team_compatible_selected_tiles((M2C_UNK *)&scratch[56]);
    array_vector2u8_init((M2C_UNK *)&scratch[32], 1);
    copy_byte_board_pos((M2C_UNK *)&scratch[8], &g_dialog_board_pos_a);
    array_vector2u8_push((M2C_UNK *)&scratch[32], (M2C_UNK *)&scratch[8]);
    copy_byte_board_pos((M2C_UNK *)&scratch[0], &g_dialog_board_pos_b);
    array_vector2u8_push((M2C_UNK *)&scratch[32], (M2C_UNK *)&scratch[0]);
    make_patrol_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), (M2C_UNK *)&scratch[56], (M2C_UNK *)&scratch[32]);
    query_enqueue_pending_effect();
    overlay_dispatch_dialog_event(0);
    overlay_create_text_panel(&g_dialog_board_pos_b, DIALOG_TEXT_ITEM_DESC, 0, 1);
    array_vector2u8_slot_00((M2C_UNK *)&scratch[32]);
    array_entity_ref_slot_00((M2C_UNK *)&scratch[56]);
}

/*
 * Dialog-overlay event 20: submits a garrison order for the team-compatible
 * selected tiles at the acted-on item's board position, enqueues the pending
 * effect and resets the overlay to event 0 when its state is 3.  Raises the
 * garrison-item text cue (181) at the item's position and releases the entity
 * refs.  Same execution as the other entity-ref / order / text-cue handlers
 * dialog_overlay_use_item and dialog_overlay_submit_unit_order.
 */
void dialog_overlay_garrison_item(void *item) {
    M2C_UNK make_garrison_order(s32, M2C_UNK *, M2C_UNK *);
    void *get_query_state(void);
    M2C_UNK overlay_create_text_panel(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK make_board_pos_from_ref_current(M2C_UNK *, M2C_UNK);
    M2C_UNK collect_team_compatible_selected_tiles(M2C_UNK *);
    M2C_UNK query_enqueue_pending_effect(void);
    M2C_UNK pair_vec_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_entity_ref_slot_00(M2C_UNK *);
    extern s8 g_dialog_overlay_state;
    u32 order_targets[6], text_cue[2];
    u8 item_tile[4];
    pair_vec_init((M2C_UNK *)order_targets, 1);
    collect_team_compatible_selected_tiles((M2C_UNK *)order_targets);
    item_tile[0] = ((u8 *)item)[DIALOG_ITEM_TILE_X];
    item_tile[1] = ((u8 *)item)[DIALOG_ITEM_TILE_Y];
    make_garrison_order(M2C_FIELD(get_query_state(), s32 *, QUERY_STATE_ID), (M2C_UNK *)order_targets, (M2C_UNK *)item_tile);
    query_enqueue_pending_effect();
    if (M2C_FIELD(&g_dialog_overlay_state, s32 *, OVERLAY_STATE) == OVERLAY_STATE_GARRISON_ITEM) {
        overlay_dispatch_dialog_event(0);
    }
    make_board_pos_from_ref_current((M2C_UNK *)text_cue, (M2C_UNK *)item);
    overlay_create_text_panel((M2C_UNK *)text_cue, DIALOG_TEXT_GARRISON_ITEM, 0, 1);
    array_entity_ref_slot_00((M2C_UNK *)order_targets);
}
