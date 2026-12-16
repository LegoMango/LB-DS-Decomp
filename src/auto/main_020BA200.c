/* 19 functions from 0x020BA200 to 0x020BB1F0 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

#pragma cplusplus on
extern "C" {
s32 GetTextBuffer();
M2C_UNK customize_army_screen_release_menu_entries(void *);
}
extern "C" void customize_army_menu_event_handler(void *, void *);
extern M2C_UNK g_item_objects;
extern u8 g_customize_army_layout[];
extern M2C_UNK g_customize_army_text_data;
extern u8 g_customize_army_flags[];
#pragma cplusplus off

struct FlagStruct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
};

#pragma cplusplus on
struct VtblBa {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual s32 m12(s32 a);
};
#pragma cplusplus off

#pragma thumb on
#pragma cplusplus on
#pragma cplusplus off
/* Same execution as the original: the residual differences are only MWCC
   DS/2.0/sp2p2 codegen tie-breaks (switch jump-table register, shared case-11
   epilogue via b/bne/beq to one return, case-4 call order and the resulting
   4-byte literal-pool shift). Control flow, calls, values and stack slots
   are identical. */
void customize_army_menu_event_handler(void *arg0, void *arg1) {
    M2C_UNK menu_tree_compare_item(s32);
    M2C_UNK get_query_state(void);
    M2C_UNK result_window_set_retry_gate(void);
    M2C_UNK menu_tree_transfer_clear_secondary(void);
    M2C_UNK menu_tree_transfer_clear_primary(void);
    M2C_UNK dialog_init(void *, void *, s32);
    M2C_UNK msg_ui_refresh(void);
    M2C_UNK dialog_add_choice(void *, s32, s32, s32);
    M2C_UNK dialog_set_callback(void *, void *);
    M2C_UNK dialog_set_callback_arg(void *, void *);
    s32 get_or_create_dialog_screen(void *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK customize_army_clear_entry(s32);
    M2C_UNK text_build_message(void *, s32, void *, void *);
    extern void customize_army_dialog_item_callback(void *, void *);
    extern M2C_UNK g_current_menu_node, data_0214cad0, data_0214cad4, data_0214cad8, data_0214cae4;
    u8 sp[264];
    s32 val;
    u32 index;
    u32 sel;
    sel = M2C_FIELD(arg1, u32 *, 12);
    switch (sel) {
    case 0: case 1: case 2: case 3: case 5: case 6: case 8: case 9: case 10:
        goto end;
    case 7:
        customize_army_screen_release_menu_entries(arg0);
        val = M2C_FIELD(arg0, s32 *, 24);
        menu_tree_compare_item(val < 98 ? *(s32 *)((u8 *)&g_item_objects + val * 4) : 0);
        M2C_FIELD(arg0, u8 *, 11) = 1;
        break;
    case 11:
        if (M2C_FIELD(arg0, u8 *, 260)) {
            get_query_state();
            result_window_set_retry_gate();
            if (arg0 != (void *)0) goto case11_end;
        }
        if (M2C_FIELD(arg0, s32 *, 96) != 0) goto case11_end;
        if (g_customize_army_layout[M2C_FIELD(arg1, u8 *, 24) * 44] == 0) goto case11_end;
        {
            dialog_init(sp + 192, *(void **)&g_current_menu_node, 65535);
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            if (!((struct FlagStruct *)g_customize_army_flags)->b1) {
                index = M2C_FIELD(arg1, u8 *, 24);
                *(u16 *)(sp + 216) = 65535;
                text_build_message(sp + 236, 362, &data_0214cad0, g_customize_army_layout + index * 44);
            } else {
                msg_ui_refresh();
                customize_army_screen_release_menu_entries(arg0);
                *(u16 *)(sp + 216) = 363;
            }
            dialog_add_choice(sp + 192, 341, 1, 0);
            dialog_set_callback(sp + 192, (void *)customize_army_dialog_item_callback);
            dialog_set_callback_arg(sp + 192, arg0);
            text_load_from_string((M2C_UNK *)(sp + 108), &data_0214cad4);
            text_load_from_string((M2C_UNK *)(sp + 96), &data_0214cad8);
            text_concat((M2C_UNK *)(sp + 84), (M2C_UNK *)(sp + 108), (M2C_UNK *)(sp + 96));
            text_load_from_string((M2C_UNK *)(sp + 72), &data_0214cae4);
            text_concat((M2C_UNK *)(sp + 60), (M2C_UNK *)(sp + 84), (M2C_UNK *)(sp + 72));
            text_append((M2C_UNK *)(sp + 252), (M2C_UNK *)(sp + 60));
            text_free((M2C_UNK *)(sp + 60));
            text_free((M2C_UNK *)(sp + 72));
            text_free((M2C_UNK *)(sp + 84));
            text_free((M2C_UNK *)(sp + 96));
            text_free((M2C_UNK *)(sp + 108));
            M2C_FIELD(arg0, s32 *, 96) = get_or_create_dialog_screen(sp + 192);
            text_free((M2C_UNK *)(sp + 252));
            text_free((M2C_UNK *)(sp + 236));
            customize_army_clear_entry(M2C_FIELD(arg1, u8 *, 24));
        }
case11_end:
        return;
    case 4:
        customize_army_screen_release_menu_entries(arg0);
        msg_ui_refresh();
        dialog_init(sp + 120, *(void **)&g_current_menu_node, 65535);
        menu_tree_transfer_clear_secondary();
        menu_tree_transfer_clear_primary();
        M2C_FIELD(sp + 120, u16 *, 24) = 363;
        dialog_add_choice(sp + 120, 341, 1, 0);
        dialog_set_callback(sp + 120, (void *)customize_army_dialog_item_callback);
        dialog_set_callback_arg(sp + 120, arg0);
        text_load_from_string((M2C_UNK *)(sp + 48), &data_0214cad4);
        text_load_from_string((M2C_UNK *)(sp + 36), &data_0214cad8);
        text_concat((M2C_UNK *)(sp + 24), (M2C_UNK *)(sp + 48), (M2C_UNK *)(sp + 36));
        text_load_from_string((M2C_UNK *)(sp + 12), &data_0214cae4);
        text_concat((M2C_UNK *)sp, (M2C_UNK *)(sp + 24), (M2C_UNK *)(sp + 12));
        text_append((M2C_UNK *)(sp + 180), (M2C_UNK *)sp);
        text_free((M2C_UNK *)sp);
        text_free((M2C_UNK *)(sp + 12));
        text_free((M2C_UNK *)(sp + 24));
        text_free((M2C_UNK *)(sp + 36));
        text_free((M2C_UNK *)(sp + 48));
        M2C_FIELD(arg0, s32 *, 92) = get_or_create_dialog_screen(sp + 120);
        text_free((M2C_UNK *)(sp + 180));
        text_free((M2C_UNK *)(sp + 164));
        break;
    }
end:
    return;
}
void customize_army_screen_init_menu_entries(void *screen) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    extern M2C_UNK g_customize_army_text_data;
    s32 entryIndex;
    u8 *entry;

    /* Mark the three preview entries active, then lazily register the blueprint-info
     * and item-confirmation menu events handled by customize_army_menu_event_handler. */
    entryIndex = 0;
    entry = (u8 *)screen;
    do {
        *(u8 *)(entry + ARMY_SCREEN_PREVIEW_FLAG) = (u8)1;
        entryIndex += 1;
        entry += 48;
    } while (entryIndex < ARMY_PREVIEW_SLOT_COUNT);
    if (M2C_FIELD(screen, s32 *, ARMY_SCREEN_BLUEPRINT_ENTRY) == 0) {
        M2C_FIELD(screen, s32 *, ARMY_SCREEN_BLUEPRINT_ENTRY) = create_menu_entry(GetTextBuffer(), ARMY_MENU_BLUEPRINT_KIND, (M2C_UNK *)&customize_army_menu_event_handler, screen, &g_customize_army_text_data, ARMY_MENU_BLUEPRINT_LINE);
    }
    if (M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) == 0) {
        M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) = create_menu_entry(GetTextBuffer(), ARMY_MENU_CONFIRM_KIND, (M2C_UNK *)&customize_army_menu_event_handler, screen, &g_customize_army_text_data, ARMY_MENU_CONFIRM_LINE);
    }
}

void host_lobby_init_army_blueprint_list(void *screen, void *list) {
    u16 *get_army_settings_record(u8);
    void customize_army_apply_selected_blueprint(M2C_UNK);
    s32 user_list_add_text_item(void *, s32, M2C_UNK, s32);
    M2C_UNK user_list_clear_deep(void *);
    M2C_UNK user_list_set_selection(void *, s32, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);
    M2C_UNK set_widget_text_id(s32, s32);
    M2C_UNK set_widget_text_object(s32, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_init_copy(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_army_blueprint_menu_entries;
    extern M2C_UNK g_customize_army_text_data;
    u16 recordWords[ARMY_SETTINGS_RECORD_WORDS];
    M2C_UNK nameText[3];
    M2C_UNK labelText[3];
    u32 entryIndex;
    M2C_UNK *entry;
    s32 newItem;
    u16 *recordWord;
    u32 wordCount;
    u16 *recordOut;
    u16 word;
    s32 initialSelection;
    void *screenRef;
    u8 selectedByte;

    /* Rebuild the host/join lobby's army blueprint list from the nine menu-entry
     * records: six plain text-id items followed by three saved settings records
     * whose name is formatted into the item's widget, then restore the previous
     * selection and apply it. client_lobby_init_army_blueprint_list has the same execution (client lobby,
     * +84 instead of +100) with a different text source, message id and flag. */
    screenRef = screen;
    selectedByte = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
    initialSelection = (s32) selectedByte;
    if (selectedByte == USER_LIST_NONE) {
        initialSelection = 0;
    }
    user_list_clear_deep(list);
    entry = &g_army_blueprint_menu_entries;
    entryIndex = 0;
    do {
        if (entryIndex >= ARMY_BLUEPRINT_FIXED_ENTRIES) {
            recordWord = get_army_settings_record((u8) (entryIndex - ARMY_BLUEPRINT_FIXED_ENTRIES));
            recordOut = recordWords;
            wordCount = ARMY_SETTINGS_RECORD_WORDS;
            do {
                word = *recordWord;
                recordWord++;
                *recordOut = word;
                recordOut++;
            } while (--wordCount != 0);
            if (M2C_FIELD(recordWords, u8 *, ARMY_SETTINGS_FLAG_BYTE) != 0) {
                newItem = user_list_add_text_item(list, M2C_FIELD(entry, s32 *, ARMY_BLUEPRINT_ENTRY_DATA), 0, USER_LIST_APPEND);
                text_load_from_string(nameText, &g_customize_army_text_data);
                text_init_copy(labelText, nameText, &g_customize_army_text_data, 330);
                set_widget_text_object(newItem, labelText);
                text_free(labelText);
                text_free(nameText);
            }
        } else {
            set_widget_text_id(user_list_add_text_item(list, M2C_FIELD(entry, s32 *, ARMY_BLUEPRINT_ENTRY_DATA), 0, USER_LIST_APPEND), M2C_FIELD(entry, s32 *, ARMY_BLUEPRINT_ENTRY_TEXT_ID));
        }
        entryIndex += 1;
        entry = (M2C_UNK *) ((u8 *) entry + ARMY_BLUEPRINT_ENTRY_STRIDE);
    } while (entryIndex < ARMY_BLUEPRINT_ENTRY_COUNT);
    user_list_set_selection(list, initialSelection, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, 30) = 1;
    user_list_set_selection_flag(list, 1);
    M2C_FIELD(screenRef, void **, HOST_LOBBY_BLUEPRINT_LIST) = list;
    customize_army_apply_selected_blueprint(screenRef);
}

void host_lobby_init_army_list(void *screen, void *list) {
    void *user_list_add_sprite_item(void *, u32, s32, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);
    void *screenRef;
    u32 index;
    void *sprite;
    void *widget;

    /* Rebuild the host/join-lobby army icon list with six sprite rows: row n stores
     * catalog id n and shows sprite id n + USER_LIST_ICON_SPRITE_FIRST, then select row
     * 0, clear the wrap index, mark the selection dirty and cache the list at
     * HOST_LOBBY_ARMY_LIST. client_lobby_init_icon_list (+88) runs the same execution
     * with a different cached-list slot. */
    index = 0;
    screenRef = screen;
    do {
        sprite = user_list_add_sprite_item(list, index, 0, USER_LIST_APPEND);
        M2C_FIELD(M2C_FIELD(sprite, void **, SPRITE_WIDGET_INFO), s16 *, SPRITE_INFO_SPRITE_ID) = (s16) (index + USER_LIST_ICON_SPRITE_FIRST);
        widget = M2C_FIELD(sprite, void **, SPRITE_WIDGET_INFO);
        if (widget != NULL) {
            M2C_FIELD(widget, u8 *, 0) = (u8) (M2C_FIELD(widget, u8 *, 0) | WIDGET_FLAG_DIRTY);
        }
        index += 1;
    } while (index < USER_LIST_ICON_SPRITE_COUNT);
    user_list_set_selection(list, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 0;
    user_list_set_selection_flag(list, 1);
    M2C_FIELD(screenRef, void **, HOST_LOBBY_ARMY_LIST) = list;
}

/* On battle start, raise the army screen's preview-list state byte and its skip flag so
 * the blueprint-info dialog stays closed, then prepare the message UI for the battle text.
 * NOTE (same execution): no byte-identical whole-function twin; the countdown callers
 * user_customize_army_slot_09 and func_020b9188 share only the decrement, and
 * user_host_lobby_slot_12 clears the skip flag on lobby activation. */
void customize_army_on_battle_start(void *screen) {
    M2C_UNK msg_trigger_setup_from_settings();
    M2C_UNK msg_state_set_notify_mask_and_flag_mode();
    M2C_FIELD(M2C_FIELD(screen, void **, ARMY_SCREEN_PREVIEW_LIST), s8 *, ARMY_PREVIEW_LIST_STATE_FLAG) = 1;
    msg_trigger_setup_from_settings();
    msg_state_set_notify_mask_and_flag_mode();
    M2C_FIELD(screen, s8 *, HOST_LOBBY_SKIP_BLUEPRINT_FLAG) = 1;
}

/* Build the Yes/No confirmation dialog for the selected army-slot item: register the
 * apply/cancel choices and their callback, append the item message text to the dialog's
 * text buffer, cache the created screen on `screen` and switch the HUD effect state.
 * item_detail_open_select_dialog runs the same dialog setup but with a different message id/callback and
 * without the text append; no other function in the build shares this exact execution. */
void customize_army_item_confirm_dialog(void *screen) {
    s32 get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK dialog_init(void *, void *, s32);
    M2C_UNK dialog_add_choice(void *, s32, s32, s32);
    M2C_UNK dialog_set_callback(void *, void *);
    s32 get_or_create_dialog_screen(void *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern void customize_army_dialog_item_callback(void *, void *);
    extern M2C_UNK g_army_item_dialog_message;
    u8 appendedText[12];
    u8 messageText[16];
    u8 dialogBlock[56];

    dialog_init(&dialogBlock[12], screen, DIALOG_MSG_NONE);
    *(u16 *)(&dialogBlock[0] + 36) = ARMY_DIALOG_DEFAULT_APPLY;
    dialog_add_choice(&dialogBlock[12], ARMY_DIALOG_CHOICE_APPLY, 0, 0);
    dialog_add_choice(&dialogBlock[12], ARMY_DIALOG_CHOICE_CANCEL, 1, 0);
    dialog_set_callback(&dialogBlock[12], (void *)customize_army_dialog_item_callback);
    text_load_from_string((M2C_UNK *)&dialogBlock[0], &g_army_item_dialog_message);
    text_append((M2C_UNK *)appendedText, (M2C_UNK *)&dialogBlock[0]);
    text_free((M2C_UNK *)&dialogBlock[0]);
    M2C_FIELD(screen, s32 *, USER_DLG_WIDGET_1) = get_or_create_dialog_screen(&dialogBlock[12]);
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    text_free((M2C_UNK *)appendedText);
    text_free((M2C_UNK *)messageText);
}

/* Validate the two pending army slots against the global selection bitmask, then write
 * their destination indices into the preview widget list and rebuild the customize-army
 * node. The label text is refreshed, one flag bit is mirrored from the selection state,
 * and the default layout is restored while in a live game mode.
 * No other function in the build shares this whole execution: the validation loop and
 * default-copy block also appear in the customize-army slot update, but the preview
 * rebuild and text/dialog work here are unique. */
void customize_army_apply_selection(void *screen) {
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK ref_handle_mark_release(void *);
    s32 get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK customize_army_create_default_node(M2C_UNK, s32, void *);
    s32 customize_army_mode_active(void);
    s32 fs_count_notify_mask_bits(u32, M2C_UNK *, u32);
    extern u8 g_customize_army_default_layout[];
    extern u16 g_customize_army_default_words[];
    extern u16 g_customize_army_words[];
    extern u8 g_customize_army_flags_snapshot[];
    extern u8 g_customize_army_pending_slots[];
    u32 selectedCount = 0;
    u8 *layoutEntry = g_customize_army_layout;
    register u8 *pendingSlot = (u8 *)&g_customize_army_pending_slots;
    u32 slotIndex = 1;
    int unused;
    u32 flag;
    u32 byteCount;
    u8 *dstByte, *srcByte;
check_slot:
    flag = (u32)(pendingSlot[ARMY_RECORD_STATE] << 31) >> 31;
    if (flag != 0) {
        selectedCount += 1;
        if (!(flag = (u32)(pendingSlot[ARMY_RECORD_FLAGS] << 31) >> 31)) return;
    }
    ++slotIndex;
    pendingSlot += ARMY_RECORD_STRIDE;
    if (ARMY_PREVIEW_SLOT_COUNT > slotIndex) goto check_slot;
    if (selectedCount == 0 || selectedCount != fs_count_notify_mask_bits(slotIndex, (M2C_UNK *)pendingSlot, flag)) return;
    if (*(void **)((u8 *)screen + MENU_NODE_STATE_FLAGS) != NULL) *(u8 *)*(void **)((u8 *)screen + MENU_NODE_STATE_FLAGS) &= ~4;
    if (*(s32 *)((u8 *)screen + ARMY_SCREEN_TEXT_HANDLE) != 0) {
        ref_handle_mark_release((u8 *)screen + ARMY_SCREEN_TEXT_HANDLE);
        *(s32 *)((u8 *)screen + ARMY_SCREEN_TEXT_HANDLE) = 0;
    }
    *(s32 *)((u8 *)screen + ARMY_SCREEN_TEXT_HANDLE) = create_menu_entry(GetTextBuffer(), 9, (M2C_UNK *)&customize_army_menu_event_handler, screen, &g_customize_army_text_data, 444);
    {
        s32 i, offset;
        for (i = 0, offset = 0; i < ARMY_PREVIEW_SLOT_COUNT; i++, offset += 4) {
            if ((u32)(layoutEntry[ARMY_RECORD_STATE] << 31) >> 31)
                *(u32 *)(*(u8 **)((u8 *)screen + ARMY_SCREEN_PREVIEW_LIST) + offset + ARMY_PREVIEW_LIST_OFFSET) = (u32)(layoutEntry[ARMY_RECORD_FLAGS] << 27) >> 29;
            layoutEntry += ARMY_RECORD_STRIDE;
        }
    }
    customize_army_create_default_node(1, *(s32 *)((u8 *)screen + ARMY_SCREEN_PREVIEW_LIST), screen);
    g_customize_army_flags[0] = (u8)((g_customize_army_flags[0] & ~2) | ((u32)((((u32)(*(volatile u8 *)&g_customize_army_flags[0] << 30) >> 31) == 0) << 31) >> 30));
    if (customize_army_mode_active() != 0) {
        srcByte = g_customize_army_default_layout;
        dstByte = g_customize_army_layout;
        byteCount = ARMY_DEFAULT_BYTES;
        do { *dstByte = *srcByte++; dstByte++; byteCount--; } while (byteCount != 0);
        {
            u32 m;
            u16 *dstWord, *srcWord;
            srcWord = g_customize_army_default_words;
            dstWord = g_customize_army_words;
            m = ARMY_DEFAULT_WORDS;
            do { *dstWord = *srcWord++; dstWord++; m -= 1; } while (m != 0);
        }
        ((volatile u8 *)&g_customize_army_flags_snapshot)[0] = ((volatile u8 *)g_customize_army_flags)[0];
        ((volatile u8 *)&g_customize_army_flags_snapshot)[1] = ((volatile u8 *)g_customize_army_flags)[1];
        ((volatile u8 *)&g_customize_army_flags_snapshot)[2] = ((volatile u8 *)g_customize_army_flags)[2];
        ((volatile u8 *)&g_customize_army_flags_snapshot)[3] = ((volatile u8 *)g_customize_army_flags)[3];
        ((volatile u8 *)&g_customize_army_flags_snapshot)[4] = ((volatile u8 *)g_customize_army_flags)[4];
        *(s32 *)(g_customize_army_layout + ARMY_RECORD_ITEM_OBJECT) = *(s32 *)(g_customize_army_default_layout + ARMY_RECORD_ITEM_OBJECT);
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
}

#pragma cplusplus on
/* Event handler for the customize-army dialog's item menus.
 * It matches the event's widget against the four dialog widgets cached on the
 * screen, releases that widget's flags/state, and either rebuilds the item
 * chain, opens a text dialog or clears the slot. The shared tail applies the
 * army update when the tracked item object exists.
 * The two arms of the +88 switch have the same execution (both confirm and
 * cancel release the widget), and the flag/state release block is repeated
 * verbatim for all four widgets. */
extern "C" void customize_army_dialog_item_callback(void *arg0, void *arg1) {
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    void item_menu_rebuild_chain(void *);
    void menu_tree_node_activate(void *, s32);
    M2C_UNK msg_ui_refresh();
    void resource_detail_widget_clear_slot(s32);
    extern M2C_UNK g_customize_army_text_data;
    extern M2C_UNK g_item_objects;
    extern u8 g_customize_army_flags[];

    void *yesWidget = *(void **)((u8 *)arg0 + USER_DLG_WIDGET_1);
    void *eventWidget = *(void **)((u8 *)arg1 + MENU_EVT_WIDGET_OFFSET);

    if (eventWidget == yesWidget) {
        switch (*(s32 *)((u8 *)arg1 + MENU_EVT_CODE_OFFSET)) {
            case MENU_EVT_CONFIRM: {
                void *widget;
                struct FlagStruct *p;
                customize_army_screen_release_menu_entries(arg0);
                widget = *(void **)((u8 *)arg0 + USER_DLG_WIDGET_1);
                p = *(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS);
                if (p != NULL) {
                    if (p->b0 != 0 && ((VtblBa *)widget)->m12(0) == 0) {
                        goto skip1;
                    }
                    (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b0 = 0;
                    (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b5 = 1;
                }
                *(u8 *)((u8 *)widget + MENU_NODE_STATE_A) = 0;
                *(u8 *)((u8 *)widget + MENU_NODE_STATE_B) = 0;
skip1:
                *(void **)((u8 *)arg0 + USER_DLG_WIDGET_1) = 0;
                *(s32 *)((u8 *)arg0 + USER_DLG_TEXT_HANDLE) = create_menu_entry(GetTextBuffer(), 7, (M2C_UNK *)&customize_army_menu_event_handler, arg0, &g_customize_army_text_data, 493);
                msg_ui_refresh();
                break;
            }
            case MENU_EVT_CANCEL:
                item_menu_rebuild_chain(yesWidget);
                break;
        }
        return;
    }

    {
        void *widget = *(void **)((u8 *)arg0 + USER_DLG_WIDGET_2);
        if (eventWidget == widget) {
            switch (*(s32 *)((u8 *)arg1 + MENU_EVT_CODE_OFFSET)) {
                case MENU_EVT_CONFIRM: {
                    struct FlagStruct *p = *(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS);
                    if (p != NULL) {
                        if (p->b0 != 0 && ((VtblBa *)widget)->m12(0) == 0) {
                            goto skip2a;
                        }
                        (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b0 = 0;
                        (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b5 = 1;
                    }
                    *(u8 *)((u8 *)widget + MENU_NODE_STATE_A) = 0;
                    *(u8 *)((u8 *)widget + MENU_NODE_STATE_B) = 0;
skip2a:
                    menu_tree_node_activate(arg0, 1);
                    *(void **)((u8 *)arg0 + USER_DLG_WIDGET_2) = 0;
                    break;
                }
                case MENU_EVT_CANCEL: {
                    struct FlagStruct *p = *(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS);
                    if (p != NULL) {
                        if (p->b0 != 0 && ((VtblBa *)widget)->m12(0) == 0) {
                            goto skip2b;
                        }
                        (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b0 = 0;
                        (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b5 = 1;
                    }
                    *(u8 *)((u8 *)widget + MENU_NODE_STATE_A) = 0;
                    *(u8 *)((u8 *)widget + MENU_NODE_STATE_B) = 0;
skip2b:
                    menu_tree_node_activate(arg0, 1);
                    *(void **)((u8 *)arg0 + USER_DLG_WIDGET_2) = 0;
                    break;
                }
            }
            return;
        }
    }

    if (eventWidget == *(void **)((u8 *)arg0 + USER_DLG_WIDGET_3)) {
        void *widget;
        struct FlagStruct *p;
        customize_army_screen_release_menu_entries(arg0);
        widget = *(void **)((u8 *)arg0 + USER_DLG_WIDGET_3);
        p = *(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS);
        if (p != NULL) {
            if (p->b0 != 0 && ((VtblBa *)widget)->m12(0) == 0) {
                goto skip3;
            }
            (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b0 = 0;
            (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b5 = 1;
        }
        *(u8 *)((u8 *)widget + MENU_NODE_STATE_A) = 0;
        *(u8 *)((u8 *)widget + MENU_NODE_STATE_B) = 0;
skip3:
        *(void **)((u8 *)arg0 + USER_DLG_WIDGET_3) = 0;
        *(s32 *)((u8 *)arg0 + USER_DLG_TEXT_HANDLE) = create_menu_entry(GetTextBuffer(), 7, (M2C_UNK *)&customize_army_menu_event_handler, arg0, &g_customize_army_text_data, 537);
        msg_ui_refresh();
        if (*(s32 *)((u8 *)&g_item_objects + USER_DLG_ITEM_OBJ_OFFSET) != 0) {
            resource_detail_widget_clear_slot(*(s32 *)((u8 *)&g_item_objects + USER_DLG_ITEM_OBJ_OFFSET));
        }
        return;
    }

    {
        void *widget = *(void **)((u8 *)arg0 + USER_DLG_WIDGET_4);
        if (eventWidget == widget) {
            if (((struct FlagStruct *)&g_customize_army_flags[0])->b1 == 0) {
                item_menu_rebuild_chain(widget);
                *(void **)((u8 *)arg0 + USER_DLG_WIDGET_4) = 0;
            } else {
                struct FlagStruct *p = *(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS);
                if (p != NULL) {
                    if (p->b0 != 0 && ((VtblBa *)widget)->m12(0) == 0) {
                        goto skip4;
                    }
                    (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b0 = 0;
                    (*(struct FlagStruct **)((u8 *)widget + MENU_NODE_STATE_FLAGS))->b5 = 1;
                }
                *(u8 *)((u8 *)widget + MENU_NODE_STATE_A) = 0;
                *(u8 *)((u8 *)widget + MENU_NODE_STATE_B) = 0;
skip4:
                *(void **)((u8 *)arg0 + USER_DLG_WIDGET_4) = 0;
                customize_army_screen_release_menu_entries(arg0);
                *(s32 *)((u8 *)arg0 + USER_DLG_TEXT_HANDLE) = create_menu_entry(GetTextBuffer(), 7, (M2C_UNK *)&customize_army_menu_event_handler, arg0, &g_customize_army_text_data, 567);
                msg_ui_refresh();
            }
            if (*(s32 *)((u8 *)&g_item_objects + USER_DLG_ITEM_OBJ_OFFSET) != 0) {
                resource_detail_widget_clear_slot(*(s32 *)((u8 *)&g_item_objects + USER_DLG_ITEM_OBJ_OFFSET));
            }
            return;
        }
    }
}
#pragma cplusplus off

