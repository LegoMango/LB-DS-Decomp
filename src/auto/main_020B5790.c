/* 18 functions from 0x020B5790 to 0x020B64B4 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 bytes[11];
} Copy11;
typedef struct {
    u16 words[10];
} Copy20;
#pragma cplusplus on
struct VtblB5790 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();  /* next child/sibling in the three-level menu tree */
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

/* func_020b5790 (item_view_create), menu_create_item_node_chain, equipment_menu_create and
 * get_or_create_main_menu_screen share the same three-level menu-tree walk; they only differ in
 * the effect allocated up front and which side of the tree they unlink.
 * menu_tree_link_reverse and menu_tree_link_tail are byte-identical tree-walk variants. */

#pragma thumb on
/* Create the item detail-view effect attached to parentMenu: reuse the shared
 * slot or allocate a fresh one, link its node tree against the parent's tree,
 * then initialise its three selectable rows and install the detail callback. */
void *func_020b5790(void *parentMenu) {
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, s32);
    void *item_detail_view_init(void *);
    void *menu_create_item_node_chain(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    void item_detail_view_action(void *, void *);
    extern void *g_client_lobby_text_data;
    void *parentNext1, *parentNext2, *parentNext3;
    void *viewNext1, *viewNext2, *viewNext3, *viewNext4;
    void *detailView;
    s32 row;
    u8 *rowPtr;

    detailView = get_item_object(ITEM_VIEW_DETAIL_SLOT);
    if (!detailView) {
        detailView = effect_alloc(ITEM_VIEW_DETAIL_SIZE, &g_client_lobby_text_data, ITEM_VIEW_DETAIL_TYPE);
        if (detailView)
            detailView = item_detail_view_init(detailView);
    } else {
        M2C_FIELD(detailView, void **, ITEM_VIEW_DETAIL_CURSOR) = menu_create_item_node_chain(0);
    }
    menu_tree_compare(parentMenu, detailView, M2C_FIELD(detailView, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
#pragma cplusplus on
    if (((VtblB5790 *)detailView)->m3()) {
        if (parentMenu) {
            parentNext1 = ((VtblB5790 *)parentMenu)->m3();
            viewNext1 = ((VtblB5790 *)detailView)->m3();
            menu_tree_compare(parentNext1, viewNext1, M2C_FIELD(viewNext1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblB5790 *)viewNext1)->m3()) {
                if (parentNext1) {
                    parentNext2 = ((VtblB5790 *)parentNext1)->m3();
                    viewNext2 = ((VtblB5790 *)viewNext1)->m3();
                    menu_tree_compare(parentNext2, viewNext2, M2C_FIELD(viewNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblB5790 *)viewNext2)->m3()) {
                        if (parentNext2) {
                            parentNext3 = ((VtblB5790 *)parentNext2)->m3();
                            viewNext3 = ((VtblB5790 *)viewNext2)->m3();
                            menu_tree_compare(parentNext3, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblB5790 *)viewNext3)->m3()) {
                                if (parentNext3) {
                                    viewNext4 = ((VtblB5790 *)viewNext3)->m3();
                                    menu_tree_link_tail(viewNext4, ((VtblB5790 *)parentNext3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblB5790 *)viewNext3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            viewNext3 = ((VtblB5790 *)viewNext2)->m3();
                            menu_tree_compare(0, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblB5790 *)viewNext3)->m3()) {
                                menu_tree_link_tail(((VtblB5790 *)viewNext3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    viewNext2 = ((VtblB5790 *)viewNext1)->m3();
                    menu_tree_compare(0, viewNext2, M2C_FIELD(viewNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblB5790 *)viewNext2)->m3()) {
                        viewNext3 = ((VtblB5790 *)viewNext2)->m3();
                        menu_tree_compare(0, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblB5790 *)viewNext3)->m3()) {
                            menu_tree_link_tail(((VtblB5790 *)viewNext3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            viewNext1 = ((VtblB5790 *)detailView)->m3();
            menu_tree_compare(0, viewNext1, M2C_FIELD(viewNext1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblB5790 *)viewNext1)->m3()) {
                viewNext2 = ((VtblB5790 *)viewNext1)->m3();
                menu_tree_compare(0, viewNext2, M2C_FIELD(viewNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblB5790 *)viewNext2)->m3()) {
                    viewNext3 = ((VtblB5790 *)viewNext2)->m3();
                    menu_tree_compare(0, viewNext3, M2C_FIELD(viewNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblB5790 *)viewNext3)->m3()) {
                        menu_tree_link_tail(((VtblB5790 *)viewNext3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
#pragma cplusplus reset
    row = 0;
    rowPtr = (u8 *)detailView;
    do {
        rowPtr[ITEM_VIEW_DETAIL_ROW_FLAG] = 1;
        row++;
        rowPtr += ITEM_VIEW_DETAIL_ROW_STRIDE;
    } while (row < ITEM_VIEW_DETAIL_ROWS);
    M2C_FIELD(detailView, u8 *, ITEM_VIEW_DETAIL_DIRTY) = 1;
    if (M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TEXT) == 0)
        M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TEXT) = create_menu_entry(GetTextBuffer(), 4, (void *)item_detail_view_action, detailView, &g_client_lobby_text_data, 95);
    return detailView;
}
/* Release the two cached widget handles of an item detail view: for each non-null
 * slot, mark its ref handle for release and then clear the slot.  The detail text
 * handle (+68) is released first, then the timer widget handle (+64).
 * NOTE (same execution): hud_release_cached_listeners,
 * release_cached_event_listeners and world_view_release_query_handles run this
 * identical mark-then-zero skeleton with different field offsets. */
void item_detail_view_clear_widgets(void *detailView) {
    void ref_handle_mark_release(void *);
    if (M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TEXT) != 0) {
        ref_handle_mark_release((u8 *)detailView + ITEM_VIEW_DETAIL_TEXT);
        M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TEXT) = 0;
    }
    if (M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TIMER) != 0) {
        ref_handle_mark_release((u8 *)detailView + ITEM_VIEW_DETAIL_TIMER);
        M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TIMER) = 0;
    }
}

/* Item-detail-view item-action callback. With the state object's gate clear,
 * flag A clear and the flags/value lining up, open the detail confirmation
 * dialog (state 2) or toggle the army preview pane (state 1); returns 1 when an
 * action was taken.
 * NOTE (same execution): the whole condition tree is byte-for-byte identical to
 * campaign_briefing_open_item_window; only the two branch calls differ. */
s32 item_detail_view_item_action(void *item, M2C_UNK widget) {
    void item_detail_open_select_dialog(void *);
    void customize_army_toggle_preview_pane(void *);
    s32 handled;
    s32 openDialog;
    s32 flagsAllowDialog;
    s32 secondFlagClear;
    s32 firstFlagClear;
    u8 secondFlag;

    handled = 0;
    if (M2C_FIELD(item, s32 *, CAMPAIGN_ITEM_ACTION_GATE) == 0) {
        openDialog = 0;
        flagsAllowDialog = 0;
        secondFlagClear = 0;
        if (M2C_FIELD(item, u8 *, CAMPAIGN_ITEM_ACTION_FLAG_A) == 0) {
            firstFlagClear = 1;
        } else {
            firstFlagClear = 0;
        }
        if ((firstFlagClear != 0) && (M2C_FIELD(item, u8 *, CAMPAIGN_ITEM_ACTION_FLAG_B) == 0)) {
            secondFlagClear = 1;
        }
        if ((secondFlagClear != 0) && ((M2C_FIELD(item, u8 *, CAMPAIGN_ITEM_ACTION_FLAG_B) != 0) || (M2C_FIELD(item, u16 *, CAMPAIGN_ITEM_ACTION_VALUE) == 0))) {
            flagsAllowDialog = 1;
        }
        if ((flagsAllowDialog != 0) && (M2C_FIELD(item, s32 *, CAMPAIGN_ITEM_ACTION_STATE) == CAMPAIGN_ITEM_ACTION_STATE_EQUIPMENT)) {
            openDialog = 1;
        }
        if (openDialog != 0) {
            item_detail_open_select_dialog(widget);
            handled = 1;
        } else if (firstFlagClear != 0) {
            secondFlag = M2C_FIELD(item, u8 *, CAMPAIGN_ITEM_ACTION_FLAG_B);
            if ((secondFlag == 0) && ((secondFlag != 0) || (M2C_FIELD(item, u16 *, CAMPAIGN_ITEM_ACTION_VALUE) == 0)) && (M2C_FIELD(item, s32 *, CAMPAIGN_ITEM_ACTION_STATE) == CAMPAIGN_ITEM_ACTION_STATE_RESULT)) {
                customize_army_toggle_preview_pane(widget);
                handled = 1;
            }
        }
    }
    return handled;
}

/* Dispatch an action raised on an item detail view.  CANCEL re-highlights the
 * selected item in the menu tree; CONFIRM builds the discard/place confirmation
 * dialog and joins the three strings into its "UI/AllInOne/DefaultBG" background
 * path.  SAME EXECUTION: the dialog/path-building tail is shared verbatim with
 * show_default_bg_dialog and the user-store buy-item dialogs; only the message source and
 * the trailing bookkeeping differ. */
void item_detail_view_action(detailView, action)
void *detailView;
void *action;
{
    void dialog_init(void *, void *, s32);
    void dialog_add_choice(void *, s32, s32, s32);
    void dialog_set_callback(void *, void *);
    M2C_UNK dialog_set_callback_arg(M2C_UNK *, void *);
    s32 get_or_create_dialog_screen(void *);
    M2C_UNK menu_tree_transfer_clear_primary();
    M2C_UNK menu_tree_transfer_clear_secondary();
    M2C_UNK menu_tree_compare_item(s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    void text_free(void *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK text_append(M2C_UNK *, M2C_UNK *);
    void msg_ui_refresh(void);
    extern M2C_UNK g_item_detail_bg_prefix;
    extern M2C_UNK g_item_detail_bg_archive;
    extern M2C_UNK g_item_detail_bg_suffix;
    extern M2C_UNK g_item_objects;
    extern s32 g_current_menu_node;
    extern void item_detail_dialog_callback(void *, void *);
    M2C_UNK bgPathText[3];
    M2C_UNK unusedText[4];
    M2C_UNK dialogChoices[11];
    M2C_UNK pathPrefix[3];
    M2C_UNK pathArchive[3];
    M2C_UNK pathHead[3];
    M2C_UNK pathSuffix[3];
    M2C_UNK bgPath[3];
    s32 selectedIndex;
    s32 code;
    s32 itemObject;

    code = M2C_FIELD(action, s32 *, 12);
    switch (code) {
    case MENU_ACTION_NONE:
        break;
    case MENU_ACTION_CANCEL:
        item_detail_view_clear_widgets(detailView);
        selectedIndex = M2C_FIELD(detailView, s32 *, ITEM_VIEW_INDEX);
        if (selectedIndex < ITEM_VIEW_ITEM_COUNT) {
            itemObject = *(s32 *)((u8 *)&g_item_objects + (selectedIndex * 4));
        } else {
            itemObject = 0;
        }
        menu_tree_compare_item(itemObject);
        M2C_FIELD(detailView, s8 *, MENU_NODE_DIRTY) = 1;
        return;
    case MENU_ACTION_CONFIRM:
        item_detail_view_clear_widgets(detailView);
        msg_ui_refresh();
        menu_tree_transfer_clear_secondary();
        menu_tree_transfer_clear_primary();
        dialog_init(dialogChoices, (void *)g_current_menu_node, 65535);
        code = ITEM_VIEW_CONFIRM_MSG_ID; /* the action-code slot is reused as the dialog message id */
        M2C_FIELD(dialogChoices, s16 *, 24) = code;
        dialog_add_choice(dialogChoices, code - ITEM_VIEW_CONFIRM_CHOICE_OFFSET, 1, 0);
        dialog_set_callback(dialogChoices, (void *)item_detail_dialog_callback);
        dialog_set_callback_arg(dialogChoices, detailView);
        text_load_from_string(pathPrefix, (M2C_UNK *)&g_item_detail_bg_prefix);
        text_load_from_string(pathArchive, (M2C_UNK *)&g_item_detail_bg_archive);
        text_concat(pathHead, pathPrefix, pathArchive);
        text_load_from_string(pathSuffix, (M2C_UNK *)&g_item_detail_bg_suffix);
        text_concat(bgPath, pathHead, pathSuffix);
        text_append(bgPathText, bgPath);
        text_free(bgPath);
        text_free(pathSuffix);
        text_free(pathHead);
        text_free(pathArchive);
        text_free(pathPrefix);
        M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_DIALOG) = get_or_create_dialog_screen(dialogChoices);
        text_free(bgPathText);
        text_free(unusedText);
        return;
    }
}

void client_lobby_init_army_blueprint_list(void *screen, void *list) {
    u16 *get_army_settings_record(u8);
    void client_lobby_apply_selected_settings(M2C_UNK);
    s32 user_list_add_text_item(void *, s32, M2C_UNK, s32);
    M2C_UNK user_list_clear_deep(void *);
    M2C_UNK user_list_set_selection(void *, s32, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);
    M2C_UNK set_widget_text_id(s32, s32);
    M2C_UNK set_widget_text_object(s32, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_init_copy(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32);
    void text_free(void *);
    extern M2C_UNK g_army_blueprint_menu_entries;
    extern void *g_client_lobby_text_data;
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

    /* Rebuild the client lobby's army blueprint list from the nine menu-entry
     * records: six plain text-id items then three saved settings records whose
     * names are formatted from g_client_lobby_text_data, then restore the saved
     * selection and apply it. host_lobby_init_army_blueprint_list has the same
     * execution with a different text source, message id, list slot and apply
     * callee (host flags the selection instead of clearing the flag). */
    screenRef = screen;
    selectedByte = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
    initialSelection = (s32)selectedByte;
    if (selectedByte == USER_LIST_NONE) {
        initialSelection = 0;
    }
    user_list_clear_deep(list);
    entry = &g_army_blueprint_menu_entries;
    entryIndex = 0;
    do {
        if (entryIndex >= ARMY_BLUEPRINT_FIXED_ENTRIES) {
            recordWord = get_army_settings_record((u8)(entryIndex - ARMY_BLUEPRINT_FIXED_ENTRIES));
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
                text_load_from_string(nameText, (M2C_UNK *)&g_client_lobby_text_data);
                text_init_copy(labelText, nameText, (M2C_UNK *)&g_client_lobby_text_data, CLIENT_LOBBY_BLUEPRINT_MSG_ID);
                set_widget_text_object(newItem, labelText);
                text_free(labelText);
                text_free(nameText);
            }
        } else {
            set_widget_text_id(user_list_add_text_item(list, M2C_FIELD(entry, s32 *, ARMY_BLUEPRINT_ENTRY_DATA), 0, USER_LIST_APPEND), M2C_FIELD(entry, s32 *, ARMY_BLUEPRINT_ENTRY_TEXT_ID));
        }
        entryIndex += 1;
        entry = (M2C_UNK *)((u8 *)entry + ARMY_BLUEPRINT_ENTRY_STRIDE);
    } while (entryIndex < ARMY_BLUEPRINT_ENTRY_COUNT);
    user_list_set_selection(list, initialSelection, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, 30) = 1;
    user_list_set_selection_flag(list, 0);
    M2C_FIELD(screenRef, void **, CLIENT_LOBBY_BLUEPRINT_LIST) = list;
    client_lobby_apply_selected_settings(screenRef);
}

#pragma thumb on
/* Fill the client-lobby icon list with six sprite items (sprite ids 98..103),
 * mark each item's widget dirty, clear the selection and wrap index, raise the
 * selection flag and cache the list at CLIENT_LOBBY_ICON_LIST. The six-item
 * sprite fill has the same execution as func_020ba568, opponent_setup_init_icon_list and
 * skirmish_faction_select_init_icon_list; only the cached slot and selection reset differ. */
void client_lobby_init_icon_list(void *screen, void *list) {
    void *user_list_add_sprite_item(void *, u32, s32, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);
    void *screenRef;
    u32 index;
    void *sprite;
    void *widget;

    index = 0;
    screenRef = screen;
    do {
        sprite = user_list_add_sprite_item(list, index, 0, -1);
        M2C_FIELD(M2C_FIELD(sprite, void **, SPRITE_WIDGET_INFO), s16 *, SPRITE_INFO_SPRITE_ID) = (s16)(index + USER_LIST_ICON_SPRITE_FIRST);
        widget = M2C_FIELD(sprite, void **, SPRITE_WIDGET_INFO);
        if (widget != NULL) {
            M2C_FIELD(widget, u8 *, 0) = (u8)(M2C_FIELD(widget, u8 *, 0) | WIDGET_FLAG_DIRTY);
        }
        index += 1;
    } while (index < USER_LIST_ICON_SPRITE_COUNT);
    user_list_set_selection(list, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, 4), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 0;
    user_list_set_selection_flag(list, 1);
    M2C_FIELD(screenRef, void **, CLIENT_LOBBY_ICON_LIST) = list;
}

#pragma thumb on
/* Open the item detail view's Yes/No select dialog: register the apply/cancel
 * choices and their callback, cache the built menu widget at
 * ITEM_VIEW_SELECT_DIALOG and refresh the HUD effect state.  The two scratch
 * text buffers are freed without being filled, as in the original.
 * NOTE (same execution): this dialog set-up is shared verbatim with
 * customize_army_item_confirm_dialog and the case-328 branch of
 * user_profile_select_item_callback; only the message id, choice flag and
 * callback differ. */
void item_detail_open_select_dialog(void *detailView) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void dialog_init(void *, void *, s32);
    void dialog_add_choice(void *, s32, s32, s32);
    void dialog_set_callback(void *, void *);
    s32 get_or_create_dialog_screen(void *);
    void text_free(void *);
    extern void item_detail_dialog_callback(void *, void *);
    u8 unusedText[12];
    u8 messageText[16];
    u8 dialog[44];

    dialog_init(dialog, detailView, DIALOG_MSG_NONE);
    *(u16 *)(dialog + 24) = ARMY_DIALOG_DEFAULT_CANCEL;
    dialog_add_choice(dialog, ARMY_DIALOG_CHOICE_APPLY, 0, 0);
    dialog_add_choice(dialog, ARMY_DIALOG_CHOICE_CANCEL, 1, 0);
    dialog_set_callback(dialog, (void *)item_detail_dialog_callback);
    M2C_FIELD(detailView, s32 *, ITEM_VIEW_SELECT_DIALOG) = get_or_create_dialog_screen(dialog);
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    text_free(unusedText);
    text_free(messageText);
}

#pragma cplusplus on
/* Handle menu events from the item detail view's select dialog (+76) and its
 * discard/place confirm dialog (+80): rebuild the menu or recreate the detail
 * text entry and clear the widget's busy/dirty flags.  The flag-clear /
 * vtable-can-close / state-byte-reset block has the same execution as the one
 * in customize_army_dialog_item_callback. */
extern "C" void item_detail_dialog_callback(void *dialog, void *event) {
    void item_menu_rebuild_chain(void *);
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    void msg_ui_refresh(void);
    void resource_detail_widget_clear_slot(void);
    void item_detail_view_clear_widgets(void *);
    extern M2C_UNK g_item_objects;
    extern void *g_client_lobby_text_data;
    struct Flags {
        u8 b0 : 1;
        u8 unk1 : 4;
        u8 b5 : 1;
        u8 unk6 : 2;
    };
    void *confirm_dialog;
    void *detail_view;

    detail_view = M2C_FIELD(&g_item_objects, void **, 44);
    if (M2C_FIELD(event, void **, MENU_EVT_WIDGET_OFFSET) == M2C_FIELD(detail_view, void **, ITEM_VIEW_SELECT_DIALOG)) {
        switch (M2C_FIELD(event, s32 *, MENU_EVT_CODE_OFFSET)) {
        case MENU_EVT_CONFIRM:
            item_detail_view_clear_widgets(detail_view);
            M2C_FIELD(detail_view, s32 *, ITEM_VIEW_SELECT_DIALOG) = 0;
            M2C_FIELD(detail_view, s32 *, ITEM_VIEW_DETAIL_TIMER) = create_menu_entry(GetTextBuffer(), 7, (void *)item_detail_view_action, detail_view, (void *)&g_client_lobby_text_data, 308);
            msg_ui_refresh();
            break;
        case MENU_EVT_CANCEL:
            item_menu_rebuild_chain(M2C_FIELD(detail_view, void **, ITEM_VIEW_SELECT_DIALOG));
            break;
        }
        return;
    }
    if (M2C_FIELD(event, void **, MENU_EVT_WIDGET_OFFSET) != M2C_FIELD(detail_view, void **, ITEM_VIEW_DETAIL_DIALOG)) {
        return;
    }
    item_detail_view_clear_widgets(detail_view);
    confirm_dialog = M2C_FIELD(detail_view, void **, ITEM_VIEW_DETAIL_DIALOG);
    if (M2C_FIELD(confirm_dialog, void **, MENU_NODE_STATE_FLAGS) != NULL) {
        if ((*(struct Flags *)M2C_FIELD(confirm_dialog, void **, MENU_NODE_STATE_FLAGS)).b0) {
            if (((struct VtblB5790 *)confirm_dialog)->m12(0) == 0) {
                goto after;
            }
        }
        (*(struct Flags *)M2C_FIELD(confirm_dialog, void **, MENU_NODE_STATE_FLAGS)).b0 = 0;
        (*(struct Flags *)M2C_FIELD(confirm_dialog, void **, MENU_NODE_STATE_FLAGS)).b5 = 1;
    }
    M2C_FIELD(confirm_dialog, u8 *, MENU_NODE_STATE_A) = 0;
    M2C_FIELD(confirm_dialog, u8 *, MENU_NODE_STATE_B) = 0;
after:
    M2C_FIELD(detail_view, s32 *, ITEM_VIEW_DETAIL_DIALOG) = 0;
    M2C_FIELD(detail_view, s32 *, ITEM_VIEW_DETAIL_TIMER) = create_menu_entry(GetTextBuffer(), 7, (void *)item_detail_view_action, detail_view, (void *)&g_client_lobby_text_data, 329);
    msg_ui_refresh();
    if (M2C_FIELD(&g_item_objects, s32 *, USER_DLG_ITEM_OBJ_OFFSET) != 0) {
        resource_detail_widget_clear_slot();
    }
}
#pragma cplusplus reset
/* Populate the client-lobby menu screen (slot 8) from the shared menu-item list:
 * dispatch each item by id into the screen's action slots, install a per-item
 * activation handler by kind, then wire up the final action rows. This is the
 * same menu walk as user_host_lobby_slot_08, user_campaign_setup_slot_08 and
 * user_opponent_setup_slot_08 (identical loop/structure; only the handled ids,
 * screen offsets and handler functions differ). */
void user_client_lobby_slot_08(void *screen) {
    void user_screen_type_slot_08(void), ui_manager_set_active_widget(void *);
    void widget_group_set_entry(void *, int, void *, int, int), user_list_set_disabled(void *);
    void client_lobby_init_icon_list(void *, void *), client_lobby_init_army_blueprint_list(void *, void *);
    void scroll_widget_set_linked_list(void *, void *), user_list_install_selection_widget(void *, void *, int);
    int get_hud_context(void);
    void hud_set_icon_index(int, int), hud_refresh_unit_icons(int);
    extern int func_020b62f8(), func_020b63c4(), client_lobby_list_click(), client_lobby_apply_settings_action();
    void *item, *itemInfo, *firstItem, *secondItem, *entry;
    u32 itemIndex, handlerKind;
    s32 itemId;
    user_screen_type_slot_08();
    firstItem = 0;
    secondItem = 0;
    for (itemIndex = 0; itemIndex < M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2); itemIndex++) {
        item = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(item, void **, 4);
        itemId = itemInfo ? M2C_FIELD(itemInfo, u16 *, 2) : 65535;
        if (itemId == 65535)
            continue;
        switch (itemId) {
        case 286:
        case 287:
        case 288:
            entry = (u8 *)screen + 112 + (itemId - 286) * 48;
            widget_group_set_entry(entry, 1, item, 0, 0);
            user_list_set_disabled(entry);
            break;
        case 290:
        case 291:
        case 292:
            widget_group_set_entry((u8 *)screen + 112 + (itemId - 290) * 48, 2, item, 0, 0);
            if (itemId == 290)
                M2C_FIELD(((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3], u8 *, 144) = 1;
            break;
        case 293:
        case 294:
        case 295:
            widget_group_set_entry((u8 *)screen + 112 + (itemId - 293) * 48, 0, item, 0, 0);
            break;
        case 278:
            M2C_FIELD(screen, void **, 92) = item;
            break;
        case 280:
            M2C_FIELD(screen, void **, 96) = item;
            break;
        case 279:
            M2C_FIELD(screen, void **, 100) = item;
            break;
        case 271:
            client_lobby_init_icon_list(screen, item);
            break;
        case 277:
            M2C_FIELD(screen, void **, 104) = item;
            break;
        case 284:
            client_lobby_init_army_blueprint_list(screen, item);
            break;
        case 285:
            firstItem = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 525:
            secondItem = item;
            break;
        case 272:
            M2C_FIELD(screen, void **, 108) = item;
            M2C_FIELD(M2C_FIELD(item, void **, 4), u8 *, 0) |= 2;
            break;
        }
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 1)
            M2C_FIELD(entry, void **, 8) = func_020b62f8;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 9)
            M2C_FIELD(entry, void **, 8) = func_020b63c4;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 13)
            M2C_FIELD(entry, void **, 8) = client_lobby_list_click;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 8)
            M2C_FIELD(entry, void **, 8) = client_lobby_apply_settings_action;
    }
    if (firstItem)
        scroll_widget_set_linked_list(firstItem, M2C_FIELD(screen, void **, 84));
    if (secondItem)
        scroll_widget_set_linked_list(secondItem, M2C_FIELD(screen, void **, 88));
    if (M2C_FIELD(screen, void **, 108))
        user_list_install_selection_widget(M2C_FIELD(screen, void **, 88), M2C_FIELD(screen, void **, 108), 31);
    hud_set_icon_index(get_hud_context(), 0);
    hud_refresh_unit_icons(get_hud_context());
    ui_manager_set_active_widget(screen);
}
#pragma cplusplus on
struct Bits {
    bool b0 : 1;
    bool rest : 7;
};
#pragma cplusplus reset
extern struct Bits g_customize_army_flags;
#pragma cplusplus on
/* Toggle the army preview-pane flag.  While customize-army mode is active, reset the live
 * layout/words from their defaults and snapshot the flags, then refresh the pane highlight.
 * NOTE (same execution): the default-reset / flag-snapshot block is shared verbatim with
 * client_lobby_apply_selected_settings, customize_army_reset_layout_and_start_comm,
 * customize_army_apply_settings_record, user_client_lobby_slot_12 and
 * customize_army_apply_selection; no whole-function twin is known. */
extern "C" void customize_army_toggle_preview_pane(void *menu) {
    void customize_army_refresh_preview_highlight(void *);
    s32 customize_army_mode_active(void);
    extern u8 g_customize_army_default_layout[];
    extern u16 g_customize_army_default_words[];
    extern u8 g_customize_army_layout[];
    extern u16 g_customize_army_words[];
    extern u8 g_customize_army_flags_snapshot[];

    g_customize_army_flags.b0 = !g_customize_army_flags.b0;
    if (customize_army_mode_active() != 0) {
        *(Copy11 *)g_customize_army_layout = *(Copy11 *)g_customize_army_default_layout;
        *(Copy20 *)g_customize_army_words = *(Copy20 *)g_customize_army_default_words;

        g_customize_army_flags_snapshot[0] = ((u8 *)&g_customize_army_flags)[0];
        g_customize_army_flags_snapshot[1] = ((u8 *)&g_customize_army_flags)[1];
        g_customize_army_flags_snapshot[2] = ((u8 *)&g_customize_army_flags)[2];
        g_customize_army_flags_snapshot[3] = ((u8 *)&g_customize_army_flags)[3];
        g_customize_army_flags_snapshot[4] = ((u8 *)&g_customize_army_flags)[4];

        *(s32 *)&g_customize_army_layout[ARMY_RECORD_ITEM_OBJECT] = *(s32 *)&g_customize_army_default_layout[ARMY_RECORD_ITEM_OBJECT];
    }
    customize_army_refresh_preview_highlight(menu);
}
#pragma cplusplus reset
/* Switch the client-lobby object's child screen: when its node's kind byte asks
 * for the item detail view, build and bind the item-59 screen; otherwise
 * reinstate the item node chain. The four cached screens are left untouched.
 * NOTE (same execution): the node-kind read and the ui_screen_stage_pending_name text/value
 * binding also appear in user_client_lobby_slot_09, which instead checks for an
 * already-built detail screen (kind 59) rather than swapping the child. */
void client_lobby_switch_detail_screen(void *lobby) {
    void *menu_create_item_node_chain(void *);
    void *get_or_create_item59_screen(void *);
    void ui_screen_stage_pending_name(void *, void *, void *);
    extern void *data_02157e20, *data_02157e28, *data_02157e30, *data_02157e34, *g_lobby_settings_record;
    u8 kind;
    void *child, *node, *widget, *newChild;
    child = M2C_FIELD(lobby, void **, 72);
    if ((child == NULL) ||
        ((child != data_02157e28) && (child != data_02157e20) && (child != data_02157e30) && (child != data_02157e34))) {
        node = M2C_FIELD(child, void **, 28);
        if (node != NULL)
            kind = M2C_FIELD(node, u8 *, 3);
        else
            kind = 255;
        if (kind == CLIENT_LOBBY_ITEM_DETAIL_KIND) {
            newChild = get_or_create_item59_screen(child);
            ui_screen_stage_pending_name(newChild, (u8 *)g_lobby_settings_record + 28, M2C_FIELD(g_lobby_settings_record, void **, 352));
            M2C_FIELD(lobby, void **, 72) = newChild;
            widget = M2C_FIELD(lobby, void **, 96);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 36) = CLIENT_LOBBY_DETAIL_GFX;
            if (M2C_FIELD(widget, void **, 4) != NULL)
                M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 0) |= WIDGET_FLAG_DIRTY;
        } else {
            M2C_FIELD(lobby, void **, 72) = menu_create_item_node_chain(child);
            widget = M2C_FIELD(lobby, void **, 96);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 36) = CLIENT_LOBBY_ITEM_CHAIN_GFX;
            if (M2C_FIELD(widget, void **, 4) != NULL)
                M2C_FIELD(M2C_FIELD(widget, void **, 4), u8 *, 0) |= WIDGET_FLAG_DIRTY;
        }
    }
}

#pragma thumb on
s32 user_client_lobby_slot_12(void *self, s32 active) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    void customize_army_refresh_preview_highlight(void *);
    void menu_tree_node_activate(s32, s32);
    s32 customize_army_mode_active(void);
    void ref_handle_mark_release(void *);
    extern void *g_client_lobby_text_data;
    extern u8 g_customize_army_default_layout[], g_customize_army_layout[], g_customize_army_flags_snapshot[];
    extern u16 g_customize_army_default_words[], g_customize_army_words[];

    /* Activate: set the menu kind, (re)build the label and confirmation text
     * entries and refresh the highlighted rows.  Deactivate: drop the highlight
     * refresh and release the label entry.  The layout-snapshot copy guarded by
     * customize_army_mode_active is byte-identical to the one in customize_army_toggle_preview_pane; no other
     * function shares this whole execution. */
    if (active) {
        M2C_FIELD(self, s16 *, CLIENT_LOBBY_MENU_KIND) = 8;
        M2C_FIELD(self, s32 *, 76) = 0;
        M2C_FIELD(self, s32 *, 80) = 0;
        if (!M2C_FIELD(self, s32 *, CLIENT_LOBBY_TEXT_DIALOG))
            M2C_FIELD(self, s32 *, CLIENT_LOBBY_TEXT_DIALOG) = create_menu_entry(GetTextBuffer(), 4, (void *)item_detail_view_action, self, &g_client_lobby_text_data, 496);
        M2C_FIELD(self, s32 *, CLIENT_LOBBY_TEXT_LABEL) = create_menu_entry(GetTextBuffer(), 9, (void *)item_detail_view_action, self, &g_client_lobby_text_data, 505);
        menu_tree_node_activate(M2C_FIELD(self, s32 *, CLIENT_LOBBY_SELECT_STATE), 0);
        g_customize_army_flags.b0 = 0;
        if (customize_army_mode_active()) {
            *(Copy11 *)g_customize_army_layout = *(Copy11 *)g_customize_army_default_layout;
            *(Copy20 *)g_customize_army_words = *(Copy20 *)g_customize_army_default_words;
            g_customize_army_flags_snapshot[0] = ((u8 *)&g_customize_army_flags)[0];
            g_customize_army_flags_snapshot[1] = ((u8 *)&g_customize_army_flags)[1];
            g_customize_army_flags_snapshot[2] = ((u8 *)&g_customize_army_flags)[2];
            g_customize_army_flags_snapshot[3] = ((u8 *)&g_customize_army_flags)[3];
            g_customize_army_flags_snapshot[4] = ((u8 *)&g_customize_army_flags)[4];
            *(s32 *)&g_customize_army_layout[40] = *(s32 *)&g_customize_army_default_layout[40];
        }
        customize_army_refresh_preview_highlight(self);
    } else {
        g_customize_army_flags.b0 = 0;
        if (customize_army_mode_active()) {
            *(Copy11 *)g_customize_army_layout = *(Copy11 *)g_customize_army_default_layout;
            *(Copy20 *)g_customize_army_words = *(Copy20 *)g_customize_army_default_words;
            g_customize_army_flags_snapshot[0] = ((u8 *)&g_customize_army_flags)[0];
            g_customize_army_flags_snapshot[1] = ((u8 *)&g_customize_army_flags)[1];
            g_customize_army_flags_snapshot[2] = ((u8 *)&g_customize_army_flags)[2];
            g_customize_army_flags_snapshot[3] = ((u8 *)&g_customize_army_flags)[3];
            g_customize_army_flags_snapshot[4] = ((u8 *)&g_customize_army_flags)[4];
            *(s32 *)&g_customize_army_layout[40] = *(s32 *)&g_customize_army_default_layout[40];
        }
        customize_army_refresh_preview_highlight(self);
        if (M2C_FIELD(self, s32 *, CLIENT_LOBBY_TEXT_LABEL)) {
            ref_handle_mark_release((u8 *)self + CLIENT_LOBBY_TEXT_LABEL);
            M2C_FIELD(self, s32 *, CLIENT_LOBBY_TEXT_LABEL) = 0;
        }
    }
    return 1;
}
#pragma thumb off

s32 func_020b62f8(void *arg0, s32 arg1, void *arg2) {
    s32 user_button_widget_handle_input(void);
    void item_detail_open_select_dialog(void *);
    void customize_army_toggle_preview_pane(void *);
    void client_lobby_switch_detail_screen(void *);
    s32 ret = 0;

    if (user_button_widget_handle_input() == 1) {
        void *p = M2C_FIELD(arg0, void **, 4);
        s32 v = (p != NULL) ? M2C_FIELD(p, u16 *, 2) : 65535;
        if (v == 65535) {
            return 0;
        }
        switch (v) {
        case 279:
            ret = 1;
            break;
        case 277:
            customize_army_toggle_preview_pane(arg2);
            ret = 1;
            break;
        case 278:
            client_lobby_switch_detail_screen(arg2);
            ret = 1;
            break;
        case 280:
        case 327:
            item_detail_open_select_dialog(arg2);
            ret = 1;
            break;
        }
    }
    return ret;
}

#pragma thumb on
/* Handle a click on one of the two user lists cached on the client-lobby screen:
 * the blueprint list applies the selected settings, the icon list applies the
 * selected icon; accept-like input also refreshes the menu tree's selected child
 * and, for a plain activation, the HUD UI effect state.
 * NOTE (same execution): no byte-identical whole-function twin; the click
 * skeleton and the accept / menu-tree / HUD tail are shared with
 * customize_army_lobby_list_click, which uses the host-lobby list offsets and
 * different apply callees. */
s32 client_lobby_list_click(void *widget, s32 event, void *screen) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void client_lobby_apply_selected_icon(void *, u8);
    void client_lobby_apply_selected_settings(M2C_UNK);
    void menu_tree_set_selected_child(M2C_UNK, u8);
    s32 user_list_widget_handle_input(void);
    s32 inputResult;
    void *iconList;

    inputResult = user_list_widget_handle_input();
    if (widget == M2C_FIELD(screen, void **, CLIENT_LOBBY_BLUEPRINT_LIST)) {
        client_lobby_apply_selected_settings(screen);
    } else {
        iconList = M2C_FIELD(screen, void **, CLIENT_LOBBY_ICON_LIST);
        if (widget == iconList) {
            client_lobby_apply_selected_icon(screen, M2C_FIELD(iconList, u8 *, USER_LIST_SELECTED_INDEX));
            if (inputResult == UI_BTN_RESULT_ACTIVATE || inputResult == LIST_INPUT_RESULT_SELECT) {
                menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(widget, void **, WIDGET_HIT_INFO), u8 *, MENU_TREE_SELECTED_CHILD));
                if (inputResult == UI_BTN_RESULT_ACTIVATE) {
                    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
                }
            }
        }
    }
    return 0;
}
s32 func_020b63c4(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    void customize_army_toggle_preview_pane(void *);
    s32 user_radio_button_widget_slot_02(void *, s32, void *, s32);
    s32 msg_comm_get_session_id(void);
    s32 sp4 = arg3;
    void *temp_r0 = M2C_FIELD(arg0, void **, 4);
    s32 sp0 = arg1;
    void *r7 = arg2;
    s32 var_r6 = 0;
    u16 var_r4;
    u8 r1;

    if (temp_r0 != NULL) {
        var_r4 = M2C_FIELD(temp_r0, u16 *, 2);
    } else {
        var_r4 = 65535;
    }
    switch (var_r4) {
    case 291:
    case 292:
        r1 = msg_comm_get_session_id();
        if ((var_r4 - 290) == r1) {
            if (user_radio_button_widget_slot_02(arg0, sp0, r7, sp4) == 1) {
                customize_army_toggle_preview_pane(r7);
                var_r6 = 1;
            }
        }
        break;
    }
    return var_r6;
}
s32 client_lobby_apply_settings_action(void *widget, M2C_UNK event, M2C_UNK screen) {
    void client_lobby_apply_selected_settings(M2C_UNK);
    void menu_tree_set_selected_child(M2C_UNK, u8);
    s32 scroll_widget_handle_input(void);
    s32 inputResult;
    u32 itemId;
    void *hitInfo;

    /* Kind-8 action handler bound to the client-lobby blueprint-settings item: when
     * that item is activated, apply the selected army settings and, on an accept-like
     * input, follow it by reselecting the item's child in the menu tree.
     * NOTE (same execution): no byte-identical twin (client_lobby_list_click is ~74%
     * similar); that handler identifies its list by pointer instead of descriptor id
     * and also drives the icon list and the HUD state. */
    inputResult = scroll_widget_handle_input();
    hitInfo = M2C_FIELD(widget, void **, WIDGET_HIT_INFO);
    if (hitInfo != NULL) {
        itemId = M2C_FIELD(hitInfo, u16 *, UI_DESC_ID);
    } else {
        itemId = WIDGET_ID_NONE;
    }
    if (itemId == CLIENT_LOBBY_APPLY_SETTINGS_ITEM_ID) {
        client_lobby_apply_selected_settings(screen);
        if (inputResult == UI_BTN_RESULT_ACTIVATE || inputResult == LIST_INPUT_RESULT_SELECT) {
            menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(widget, void **, WIDGET_HIT_INFO), u8 *, MENU_TREE_SELECTED_CHILD));
        }
    }
    return 0;
}

#pragma thumb on
/* Tear down the item detail view `detailView`: clear the MENU_NODE_STATE_FLAG_2
 * bit on its state-flags byte (when present), then release its cached widget
 * handles. NOTE (same execution): func_020aea94 clears that same flag on an
 * item's +28 state flags and item_detail_view_clear_widgets does the handle
 * release; no byte-identical whole-function twin exists. */
void item_detail_view_close(void *detailView) {
    u8 *stateFlags;
    stateFlags = M2C_FIELD(detailView, u8 **, MENU_NODE_STATE_FLAGS);
    if (stateFlags != NULL) {
        *stateFlags &= ~MENU_NODE_STATE_FLAG_2;
    }
    item_detail_view_clear_widgets(detailView);
}

#pragma thumb on
/* Rebuild the item detail-view's menu after a confirm choice: release its two
 * cached widget handles, register a fresh kind-7 sync menu entry at
 * ITEM_VIEW_DETAIL_TIMER with the client-lobby text data, then refresh the
 * message UI.
 * NOTE (same execution): customize_army_install_menu runs the identical
 * release/register/refresh skeleton, and item_detail_dialog_callback uses the
 * same clear-widgets/create-menu-entry/refresh tail with other line tags; no
 * byte-identical whole-function twin exists. */
void item_detail_view_install_menu(void *detailView) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    void item_detail_view_clear_widgets(void *);
    void msg_ui_refresh(void);
    extern void *g_client_lobby_text_data;
    extern void item_detail_view_action(void);

    item_detail_view_clear_widgets(detailView);
    M2C_FIELD(detailView, s32 *, ITEM_VIEW_DETAIL_TIMER) = create_menu_entry(GetTextBuffer(), 7, (void *)item_detail_view_action, detailView, (void *)&g_client_lobby_text_data, 712);
    msg_ui_refresh();
}
