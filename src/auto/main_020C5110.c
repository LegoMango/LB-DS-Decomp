/* 22 functions from 0x020C4D5C to 0x020C5C8C (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
/* Vtable of a linked menu-tree node: slot 3 returns the next child/sibling. */
struct SkirmishScoreNode {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual SkirmishScoreNode *next();
};
#pragma cplusplus off

#pragma thumb on

extern u32 data_0214d628;

typedef struct {
    M2C_UNK *vtable; /* 0 */
    u8 pad4[52];
    M2C_UNK *f38; /* 56 */
    s32 f3c; /* 60 */
    u8 pad40[200];
    s32 f108, f10c, f110, f114;
    u8 f118; /* 280 */
} ObjC554c;

typedef struct {
    u8 _[164];
} ElemA4;
extern ElemA4 data_021571fc_e[];

/* Slot-08 (init) hook for the skirmish faction-select menu. Like the other
 * *_slot_08 hooks (user_single_player_menu_slot_08, user_multiplayer_menu_slot_08,
 * user_skirmish_score_slot_08, user_score_screen_slot_08, user_main_menu_slot_08,
 * equipment_menu_bind_widgets_second_pass, user_credits_slot_08,
 * user_rewards_slideshow_slot_08) it runs user_screen_type_slot_08, walks the
 * menu's descriptor list (offset 28: count at +2, items from +12), dispatches on
 * each item's info ID (u16 at +2 of the info pointer at +4), and finishes with
 * ui_manager_set_active_widget. Here the IDs bind faction/pointer widgets into fixed menu
 * fields, and three remembered items are linked to their display slots after
 * the loop. Cases 251/272/273 share one execution (store the item, OR 2 into
 * its info byte 0); the three kind==13/8/1 blocks also share a descriptor-lookup
 * execution, differing only in the kind constant and the installed handler. */

s32 func_020c5110(void *arg0) {
    s32 user_list_widget_handle_input(void);
    M2C_UNK user_list_set_selection(void *, u8, s32, s32);
    M2C_UNK scroll_thumb_step_back(void *, s32, s32);
    M2C_UNK scroll_thumb_step_forward(void *, s32, s32);
    struct FlagBits { u8 b0:1; u8 b1:1; u8 b2:1; u8 b3:1; u8 b4:1; u8 b5:1; u8 b6:1; u8 b7:1; };
    s32 result = 0;
    u8 a = *(u8 *)((u8 *)arg0 + 80);
    s32 kind = user_list_widget_handle_input();
    u8 index = *(u8 *)((u8 *)arg0 + 80);
    void *p;
    u16 id;
    /* Same execution: cases 1 and 4 both call user_list_set_selection(arg0, a, 0, 0);
     * cases 5 and 6 both set result = 1 after their distinct scroll step. */
    if (kind != 0) {
        p = M2C_FIELD(arg0, void **, 4);
        if (p != NULL) id = M2C_FIELD(p, u16 *, 2);
        else id = 65535;
        if (id == 65535) return 0;
        if (index != 255 && index < (u8)M2C_FIELD(arg0, u32 *, 36))
            p = M2C_FIELD(M2C_FIELD(arg0, void **, 32), void **, index * 4);
        else p = NULL;
        p = M2C_FIELD(p, void **, 16);
        p = M2C_FIELD(p, void **, 0);
        p = M2C_FIELD(p, void **, 0);
        p = M2C_FIELD(p, void **, 4);
        if (((struct FlagBits *)p)->b0) {
            switch (kind) {
            case 1: user_list_set_selection(arg0, a, 0, 0); result = 1; break;
            case 4: user_list_set_selection(arg0, a, 0, 0); result = 1; break;
            case 5: scroll_thumb_step_back(arg0, 1, 0); result = 1; break;
            case 6: scroll_thumb_step_forward(arg0, 1, 0); result = 1; break;
            }
        }
    }
    return result;
}

s32 skirmish_faction_select_scroll_item_callback(void *itemNode, M2C_UNK event, void *screen) {
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    s32 scroll_widget_handle_input(void);
    register void *info;
    register s32 handled;
    s32 inputResult;
    u16 itemId;

    /* Scroll-widget click handler installed on faction-select items. An accept
     * (result 1) refreshes the HUD UI effect; when the clicked scroll list has
     * id 523/527 and the input was accept-like (1 or 4), the matching child of
     * the menu tree is selected. NOTE (same execution): the input-test / info-id
     * / selected-child shape is shared with opponent_setup_scroll_item_callback and
     * customize_army_lobby_list_click; no byte-identical whole-function twin. */
    handled = 0;
    inputResult = scroll_widget_handle_input();
    if (inputResult == UI_BTN_RESULT_ACTIVATE)
        hud_set_effect_state_for_ui_state(get_hud_context(), handled);
    if (inputResult != 0) {
        info = *(void **)((u8 *)itemNode + USER_TAB_ITEM_INFO);
        if (info != NULL)
            itemId = *(u16 *)((u8 *)info + USER_TAB_ITEM_ID);
        else
            itemId = USER_TAB_INVALID_ITEM_ID;
        if ((itemId == FSSEL_SCROLL_LIST_ID_523 || itemId == FSSEL_SCROLL_LIST_ID_527) &&
            (inputResult == UI_BTN_RESULT_ACTIVATE || inputResult == LIST_INPUT_RESULT_SELECT)) {
            info = *(void *volatile *)((u8 *)itemNode + USER_TAB_ITEM_INFO);
            menu_tree_set_selected_child(screen, *(u8 *)((u8 *)info + MENU_TREE_SELECTED_CHILD));
            handled = 1;
        }
    }
    return handled;
}

#pragma thumb on
/* Per-frame ("slot 09") hook for the skirmish faction-select screen: refresh
 * the selected faction's preview text via skirmish_faction_select_refresh_preview, and when the selected
 * list index changed repaint every item (clear info bit 0, write 104+i for the
 * selected item else 98+i into info+24, set info bit 4). Then toggle info bit 2
 * of the widget at +136 from the selected child's widget id and clear bit 5 of
 * the menu-tree root.
 * NOTE (same execution): cases 524/525 share a body that clears bit 2, and
 * cases 528/529 plus default share a body that sets it. The trailing
 * user_achievements_top_screen_slot_09 + bit-5 clear is shared by every
 * user_*_slot_09 hook (e.g. equipment_menu_on_selection_changed in
 * main_020B0C48.c); only this highlight pass and id test are screen-specific. */
void user_skirmish_faction_select_slot_09(void *menu) {
    void skirmish_faction_select_refresh_preview();
    void *menu_tree_get_selected_child(void *);
    void user_achievements_top_screen_slot_09(void *);
    void *list, *item, *widget, *info;
    u8 *flags;
    u8 i;
    u16 id;
    skirmish_faction_select_refresh_preview(menu);
    if (((u8 *)menu)[FSSEL_REFRESH_FLAG] && ((s8 *)menu)[FSSEL_LAST_INDEX] != ((u8 *)*(void **)((u8 *)menu + FSSEL_LIST_SLOT))[FSSEL_LIST_SELECTED]) {
        ((u8 *)menu)[FSSEL_LAST_INDEX] = ((u8 *)*(void **)((u8 *)menu + FSSEL_LIST_SLOT))[FSSEL_LIST_SELECTED];
        list = *(void **)((u8 *)menu + FSSEL_LIST_SLOT);
        i = 0;
        if ((u8) * (volatile u32 *)((u8 *)list + FSSEL_LIST_COUNT))
            do {
                if (i == ((u8 *)list)[FSSEL_LIST_SELECTED]) {
                    if (i != 255 && i < (u8) * (volatile u32 *)((u8 *)list + FSSEL_LIST_COUNT))
                        item = ((void **)*(void **)((u8 *)list + FSSEL_LIST_ITEMS))[i];
                    else
                        item = 0;
                    widget = ***(void ****)((u8 *)item + FSSEL_ITEM_WIDGET);
                    flags = *(u8 **)((u8 *)widget + FSSEL_WIDGET_INFO);
                    *flags &= ~1;
                    list = *(void **)((u8 *)menu + FSSEL_LIST_SLOT);
                    if (i != 255 && i < (u8) * (volatile u32 *)((u8 *)list + FSSEL_LIST_COUNT))
                        item = ((void **)*(void **)((u8 *)list + FSSEL_LIST_ITEMS))[i];
                    else
                        item = 0;
                    widget = ***(void ****)((u8 *)item + FSSEL_ITEM_WIDGET);
                    *(u16 *)(*(u8 **)((u8 *)widget + FSSEL_WIDGET_INFO) + FSSEL_INFO_VALUE) = i + 104;
                    flags = *(u8 **)((u8 *)widget + FSSEL_WIDGET_INFO);
                    if (flags)
                        *flags |= 4;
                } else {
                    if (i != 255 && i < (u8) * (volatile u32 *)((u8 *)list + FSSEL_LIST_COUNT))
                        item = ((void **)*(void **)((u8 *)list + FSSEL_LIST_ITEMS))[i];
                    else
                        item = 0;
                    widget = ***(void ****)((u8 *)item + FSSEL_ITEM_WIDGET);
                    flags = *(u8 **)((u8 *)widget + FSSEL_WIDGET_INFO);
                    *flags &= ~1;
                    list = *(void **)((u8 *)menu + FSSEL_LIST_SLOT);
                    if (i != 255 && i < (u8) * (volatile u32 *)((u8 *)list + FSSEL_LIST_COUNT))
                        item = ((void **)*(void **)((u8 *)list + FSSEL_LIST_ITEMS))[i];
                    else
                        item = 0;
                    widget = ***(void ****)((u8 *)item + FSSEL_ITEM_WIDGET);
                    *(u16 *)(*(u8 **)((u8 *)widget + FSSEL_WIDGET_INFO) + FSSEL_INFO_VALUE) = i + 98;
                    flags = *(u8 **)((u8 *)widget + FSSEL_WIDGET_INFO);
                    if (flags)
                        *flags |= 4;
                }
                list = *(void **)((u8 *)menu + FSSEL_LIST_SLOT);
                i++;
            } while (i < (u8) * (volatile u32 *)((u8 *)list + FSSEL_LIST_COUNT));
    }
    info = *(void **)((u8 *)menu_tree_get_selected_child(menu) + FSSEL_WIDGET_INFO);
    if (info)
        id = *(u16 *)((u8 *)info + FSSEL_INFO_ID);
    else
        id = 65535;
    switch (id) {
    case 524:
    case 525:
        flags = *(u8 **)(*(u8 **)((u8 *)menu + FSSEL_TARGET_SLOT) + FSSEL_WIDGET_INFO);
        *flags &= ~2;
        break;
    case 528:
    case 529:
        flags = *(u8 **)(*(u8 **)((u8 *)menu + FSSEL_TARGET_SLOT) + FSSEL_WIDGET_INFO);
        *flags |= 2;
        break;
    default:
        flags = *(u8 **)(*(u8 **)((u8 *)menu + FSSEL_TARGET_SLOT) + FSSEL_WIDGET_INFO);
        *flags |= 2;
        break;
    }
    user_achievements_top_screen_slot_09(menu);
    flags = *(u8 **)((u8 *)menu + FSSEL_TREE_SLOT);
    *flags &= ~32;
}
/* Steps the faction-select preset index by delta, wrapping it into the 56-based
 * modulo-6 range, then marks the widget info's value-changed bit (skipped when the
 * info pointer is NULL). Also known as skirmish_faction_select_step_value.
 * NOTE (same execution): opponent_setup_step_value in main_020C0094.c has the same
 * body, stepping the same 56-based modulo-6 preset index on its widget-252 info
 * block with a different screen offset; there is no byte-identical whole-function
 * twin. */
void func_020c53b0(void *screen, s32 delta) {
    void *flagWidget = M2C_FIELD(screen, void **, FSSEL_FLAG_WIDGET_252);
    void *info = M2C_FIELD(flagWidget, void **, FSSEL_WIDGET_INFO);
    void *changedInfo;
    s32 nextIndex = (s32)M2C_FIELD(info, u16 *, FSSEL_INFO_PRESET_INDEX) - FSSEL_PRESET_INDEX_FIRST + delta;
    s32 wrappedIndex;
    if (nextIndex < 0)
        wrappedIndex = (nextIndex % FSSEL_PRESET_INDEX_COUNT) + FSSEL_PRESET_INDEX_COUNT;
    else
        wrappedIndex = nextIndex % FSSEL_PRESET_INDEX_COUNT;
    M2C_FIELD(info, u16 *, FSSEL_INFO_PRESET_INDEX) = (u16)(wrappedIndex + FSSEL_PRESET_INDEX_FIRST);
    changedInfo = M2C_FIELD(flagWidget, void **, FSSEL_WIDGET_INFO);
    if (changedInfo != NULL)
        M2C_FIELD(changedInfo, u8 *, 0) = (u8)(FSSEL_INFO_FLAG_VALUE_CHANGED | M2C_FIELD(changedInfo, u8 *, 0));
}

/* On the faction-select screen's ACTIVATE command, cache the highlighted faction
 * item's data object on the screen (menu-item value), reseed and reinitialise that
 * object, then build and link its preview menu node from the screen's menu-item
 * kind/value fields.
 * NOTE (same execution): no byte-identical twin; item_view_commit_selection
 * (main_020ACCFC.c) shares the selected-entry lookup / id-storing prefix, but the
 * follow-up work differs. */
s32 skirmish_faction_select_apply_item_effect(void *screen) {
    s32 mission_set_packed_id_from_clock(s32);
    s32 mission_clear_blueprint_ids(s32);
    s32 mission_init_param_slots(s32);
    s32 faction_select_create_effect_item(u8, s32, void *);
    void *faction_list = M2C_FIELD(screen, void **, FSSEL_PREVIEW_LIST_SLOT);
    void *selected_item;
    u8 selected_index = M2C_FIELD(faction_list, u8 *, FSSEL_LIST_SELECTED);
    if ((selected_index != 255) && ((u32)selected_index < (u8)M2C_FIELD(faction_list, u32 *, FSSEL_LIST_COUNT)))
        selected_item = ((void **)M2C_FIELD(faction_list, void **, FSSEL_LIST_ITEMS))[selected_index];
    else
        selected_item = NULL;
    M2C_FIELD(screen, s32 *, MENU_ITEM_VALUE) = M2C_FIELD(selected_item, s32 *, FSSEL_ITEM_DATA);
    mission_set_packed_id_from_clock(M2C_FIELD(screen, s32 *, MENU_ITEM_VALUE));
    mission_clear_blueprint_ids(M2C_FIELD(screen, s32 *, MENU_ITEM_VALUE));
    mission_init_param_slots(M2C_FIELD(screen, s32 *, MENU_ITEM_VALUE));
    faction_select_create_effect_item(M2C_FIELD(screen, u8 *, MENU_ITEM_KIND), M2C_FIELD(screen, s32 *, MENU_ITEM_VALUE), screen);
}

/* Drives the skirmish faction-select preview: rebuilds the selected faction's
 * name/palette when the list selection changes, then advances a small state
 * machine that copies the name into the preview row, plays a palette effect
 * and finally reveals the preview widget. */
void skirmish_faction_select_refresh_preview(void *menu) {
    void text_append(void *, void *);
    s32 text_equals(void *, void *);
    void *callback_entry_create(void *, void *, s32);
    void menu_add_faction_preview_row(s32, void *, void *);
    extern s32 g_game_state_root;
    extern void skirmish_faction_select_palette_preview(void);

    void *faction_list;
    u8 selected_index;
    s16 last_index;
    void *sel;
    s32 can_apply;
    u8 *info_flags;
    s32 texts_differ;
    s32 root_menu;
    void *effect;

    faction_list = M2C_FIELD(menu, void **, FSSEL_PREVIEW_LIST_SLOT);
    selected_index = M2C_FIELD(faction_list, u8 *, FSSEL_LIST_SELECTED);
    last_index = M2C_FIELD(menu, s16 *, FSSEL_PREVIEW_LAST_INDEX);

    if (last_index != selected_index) {
        if (selected_index == 255)
            goto no_selection;
        if (selected_index >= (u8)M2C_FIELD(faction_list, u32 *, FSSEL_LIST_COUNT))
            goto no_selection;
        sel = ((void **)M2C_FIELD(faction_list, void **, FSSEL_LIST_ITEMS))[selected_index];
        goto got_selection;
    no_selection:
        sel = 0;
    got_selection:
        sel = M2C_FIELD(sel, void **, FSSEL_ITEM_DATA);
        M2C_FIELD(menu, u8 *, FSSEL_PREVIEW_DIRTY) = 1;
        text_append((u8 *)menu + FSSEL_PREVIEW_SRC_TEXT, (u8 *)sel + FSSEL_ITEM_NAME);
        M2C_FIELD(menu, s32 *, FSSEL_PREVIEW_VALUE) = M2C_FIELD(sel, s32 *, FSSEL_DATA_PALETTE);
        M2C_FIELD(menu, s16 *, FSSEL_PREVIEW_LAST_INDEX) = M2C_FIELD(M2C_FIELD(menu, void **, FSSEL_PREVIEW_LIST_SLOT), u8 *, FSSEL_LIST_SELECTED);
    }

    if (M2C_FIELD(menu, u8 *, FSSEL_PREVIEW_DIRTY) == 0)
        return;

    can_apply = 0;
    if (M2C_FIELD(menu, u8 *, FSSEL_PREVIEW_CHECK_FLAG) != 0) {
        texts_differ = text_equals((u8 *)menu + FSSEL_PREVIEW_SRC_TEXT, (u8 *)menu + FSSEL_PREVIEW_TEXT) == 0;
        if (!texts_differ)
            goto done_flag;
    }
    can_apply = 1;
done_flag:

    switch (M2C_FIELD(menu, s32 *, FSSEL_PREVIEW_STATE)) {
    case FSSEL_PREVIEW_STATE_REVEAL:
        info_flags = M2C_FIELD(M2C_FIELD(menu, void **, FSSEL_PREVIEW_WIDGET_SLOT), u8 **, FSSEL_WIDGET_INFO);
        *info_flags &= ~FSSEL_INFO_FLAG_HIDDEN;
        /* fallthrough */
    case FSSEL_PREVIEW_STATE_INITIAL:
        if (can_apply == 0) {
            break;
        }
        info_flags = M2C_FIELD(M2C_FIELD(menu, void **, FSSEL_PREVIEW_WIDGET_SLOT), u8 **, FSSEL_WIDGET_INFO);
        *info_flags |= FSSEL_INFO_FLAG_HIDDEN;
        text_append((u8 *)menu + FSSEL_PREVIEW_TEXT, (u8 *)menu + FSSEL_PREVIEW_SRC_TEXT);
        M2C_FIELD(menu, s32 *, FSSEL_PREVIEW_PALETTE) = M2C_FIELD(menu, s32 *, FSSEL_PREVIEW_VALUE);
        M2C_FIELD(menu, u8 *, FSSEL_PREVIEW_CHECK_FLAG) = 1;
        M2C_FIELD(menu, s32 *, FSSEL_PREVIEW_STATE) = FSSEL_PREVIEW_STATE_START;
        break;
    case FSSEL_PREVIEW_STATE_START:
        root_menu = g_game_state_root;
        effect = callback_entry_create(&skirmish_faction_select_palette_preview, menu, 0);
        menu_add_faction_preview_row(root_menu, (u8 *)menu + FSSEL_PREVIEW_TEXT, effect);
        M2C_FIELD(menu, s32 *, FSSEL_PREVIEW_STATE) = FSSEL_PREVIEW_STATE_IDLE;
        break;
    }
}

/* Vtable slot 03 (the node's next()/child accessor) of a skirmish faction-select
 * menu item: return the child menu-tree node stored at MENU_ITEM_CHILD (+108).
 * NOTE (same execution): the other menu-item/menu-node slot_03 getters
 * (user_campaign_faction_select_slot_03, user_skirmish_score_slot_03) are the same
 * single node load, differing only in the class's child offset. */
s32 user_skirmish_faction_select_slot_03(void *item) {
    return M2C_FIELD(item, s32 *, MENU_ITEM_CHILD);
}

/* Build the cached skirmish score-tree item object in place: install its
 * 13-slot score-tree vtable, construct four user-list-entry widgets, link in a
 * fresh score menu tree and install the node-action callback, then return it.
 * NOTE (same execution): the base-init / vtable / user-list-entry construction
 * skeleton is shared with init_score_screen_node and init_item_screen; this
 * body has no byte-identical twin, but its action callback has three. */
void *init_skirmish_score_tree(void *scoreTree) {
    s32 build_score_menu_tree(s32);
    void item_object_base_init(void *, s32, s32);
    void cxx_construct_array(void *, s32, s32, void *, void *);
    extern M2C_UNK g_skirmish_score_tree_vtable;
    extern M2C_UNK skirmish_score_tree_item_action;
    extern M2C_UNK user_list_entry_init;
    extern M2C_UNK user_list_entry_destroy;

    item_object_base_init(scoreTree, SKIRMISH_SCORE_ITEM_OBJECT, 1);
    M2C_FIELD(scoreTree, M2C_UNK **, 0) = &g_skirmish_score_tree_vtable;
    M2C_FIELD(scoreTree, s32 *, SKIRMISH_SCORE_CHILD) = 0;
    cxx_construct_array((u8 *)scoreTree + SKIRMISH_SCORE_LIST, SKIRMISH_SCORE_LIST_COUNT, SKIRMISH_SCORE_LIST_STRIDE, &user_list_entry_init, &user_list_entry_destroy);
    M2C_FIELD(scoreTree, s32 *, SKIRMISH_SCORE_TAIL_A) = 0;
    M2C_FIELD(scoreTree, s32 *, SKIRMISH_SCORE_TAIL_B) = 0;
    M2C_FIELD(scoreTree, s32 *, SKIRMISH_SCORE_TAIL_C) = 0;
    M2C_FIELD(scoreTree, s32 *, SKIRMISH_SCORE_TAIL_D) = 0;
    M2C_FIELD(scoreTree, s8 *, SKIRMISH_SCORE_TAIL_E) = 0;
    M2C_FIELD(scoreTree, s32 *, SKIRMISH_SCORE_CHILD) = build_score_menu_tree(0);
    M2C_FIELD(scoreTree, M2C_UNK **, ITEM_EVT_CALLBACK) = &skirmish_score_tree_item_action;
    return scoreTree;
}

/* Slot-00 destructor for the skirmish score screen: destroy the four embedded
 * user-list-entry widgets, run the shared item-object teardown and return it.
 * NOTE (same execution): user_skirmish_score_slot_01 is this teardown plus an
 * effect_free, and score_screen_destroy does the same sequence for a 3-entry
 * list at +64. */
s32 user_skirmish_score_slot_00(s32 scoreTree) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK user_list_entry_destroy;
    cxx_destroy_array(scoreTree + SKIRMISH_SCORE_LIST, SKIRMISH_SCORE_LIST_COUNT, SKIRMISH_SCORE_LIST_STRIDE, &user_list_entry_destroy);
    item_object_base_cleanup(scoreTree);
    return scoreTree;
}

/* Slot-01 destructor for the skirmish score screen: destroy the four embedded
 * user-list-entry widgets, run the shared item-object teardown, free the
 * screen's effect and return it. NOTE (same execution):
 * user_skirmish_score_slot_00 is this teardown without effect_free, while
 * score_screen_destroy is the same sequence for a 3-entry list at +64. */
s32 user_skirmish_score_slot_01(s32 scoreTree) {
    M2C_UNK effect_free(s32);
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK user_list_entry_destroy;
    cxx_destroy_array(scoreTree + SKIRMISH_SCORE_LIST, SKIRMISH_SCORE_LIST_COUNT, SKIRMISH_SCORE_LIST_STRIDE, &user_list_entry_destroy);
    item_object_base_cleanup(scoreTree);
    effect_free(scoreTree);
    return scoreTree;
}

void user_skirmish_score_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_skirmish_score_text_path;
    TextBuffer titleText;

    /* Vtable slot 06 of the skirmish-score screen: load its "UI\\FE\\SkirmishScore.bin"
     * title into a temporary TextBuffer, install it on the item object and free the
     * temporary. NOTE (same execution): the load/install/free sequence is identical
     * to the other *_slot_06 text installers (e.g. user_cheat_keyboard_screen_slot_06);
     * only the path differs. */
    text_load_from_string((M2C_UNK *)&titleText, &g_skirmish_score_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/* Build the skirmish score screen's linked menu tree: reuse item object 56 or
 * allocate/init a fresh tree, then link `parent`'s chain into it four levels deep.
 * Same menu-tree linking execution as build_score_menu_tree and get_or_create_user_stats_screen_node. */
extern "C" void *build_skirmish_score_menu(void *parent) {
    void *effect_alloc(M2C_UNK, u32 *, M2C_UNK);
    void *init_skirmish_score_tree(void *);
    s32 build_score_menu_tree();
    void setup_skirmish_score_text(void *);
    s32 skirmish_get_selected_mission();
    void *get_item_object(M2C_UNK);

    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    int i;
    u8 *node;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *menu;
    menu = get_item_object(56);
    if (!menu) {
        menu = effect_alloc(284, &data_0214d628, 57);
        if (menu)
            menu = init_skirmish_score_tree(menu);
    } else {
        M2C_FIELD(menu, s32 *, 60) = ((s32 (*)(int))build_score_menu_tree)(0);
        setup_skirmish_score_text(menu);
    }
    M2C_FIELD(menu, s32 *, 64) = skirmish_get_selected_mission();
    menu_tree_compare(parent, menu, M2C_FIELD(menu, u8 *, 16) == 0, 0);
    if (((SkirmishScoreNode *)menu)->next()) {
        if (parent) {
            src1 = ((SkirmishScoreNode *)parent)->next();
            dst1 = ((SkirmishScoreNode *)menu)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((SkirmishScoreNode *)dst1)->next()) {
                if (src1) {
                    src2 = ((SkirmishScoreNode *)src1)->next();
                    dst2 = ((SkirmishScoreNode *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((SkirmishScoreNode *)dst2)->next()) {
                        if (src2) {
                            src3 = ((SkirmishScoreNode *)src2)->next();
                            dst3 = ((SkirmishScoreNode *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((SkirmishScoreNode *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((SkirmishScoreNode *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((SkirmishScoreNode *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((SkirmishScoreNode *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((SkirmishScoreNode *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((SkirmishScoreNode *)dst3)->next()) {
                                menu_tree_link_tail(((SkirmishScoreNode *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((SkirmishScoreNode *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((SkirmishScoreNode *)dst2)->next()) {
                        dst3 = ((SkirmishScoreNode *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((SkirmishScoreNode *)dst3)->next()) {
                            menu_tree_link_tail(((SkirmishScoreNode *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((SkirmishScoreNode *)menu)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((SkirmishScoreNode *)dst1)->next()) {
                dst2 = ((SkirmishScoreNode *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((SkirmishScoreNode *)dst2)->next()) {
                    dst3 = ((SkirmishScoreNode *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((SkirmishScoreNode *)dst3)->next()) {
                        menu_tree_link_tail(((SkirmishScoreNode *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    i = 0;
    node = (u8 *)menu;
    do {
        node[70] = 1;
        i++;
        node += 48;
    } while (i < 4);
    return menu;
}
#pragma cplusplus off

#pragma opt_strength_reduction off
/* Refresh the skirmish results screen: choose the result label, format the
 * elapsed match time as "%02d%02d%02d", then for each unit fill its stats and
 * number into the row addressed by its id and clear that row's dirty flag.
 * NOTE (same execution): user_score_screen_refresh (main_020D70A8.c) does this
 * same refresh on the user score node; only the widget slots, how rows are
 * indexed (unit id here, row cursor there) and the text ids differ. */
void setup_skirmish_score_text(void *menuNode) {
    void set_widget_text_id(void *, s32);
    void *get_query_state(void);
    void text_init(void *);
    void text_build_message(void *, s32, void *, s32, s32, s32);
    void set_widget_text_object(void *, void *);
    M2C_UNK text_free(M2C_UNK *);
    void text_format(void *, void *, s32);
    void set_widget_text(void *, void *);
    M2C_UNK user_list_set_disabled(void *);
    extern u32 g_skirmish_session_state[]; extern u32 data_0215720c[]; extern u32 g_skirmish_flags[]; extern u32 time_hms_format[]; extern u32 g_dir_effect_rank_state[]; extern u32 g_unit_skirmish_stats[]; extern u32 unit_number_format[];
    u8 timeText[12]; u8 numberText[8]; s64 ms; s64 val; s32 minute; s32 hour; s32 second; u32 unitCount; u32 unitIndex; void *node = menuNode; s32 unitSlot; void *row; void *widget;
    *(u8 *)((u8 *)node+SKIRMISH_ROW_CURSOR)=0;
    if(*(void **)((u8 *)node+SKIRMISH_STATE_TEXT_SLOT)!=NULL){u8 sessionFlag=*(u8 *)((u8 *)g_skirmish_session_state+SKIRMISH_SESSION_FLAG);if(*(u8 *)((u8 *)data_0215720c+sessionFlag*SKIRMISH_UNIT_STAT_STRIDE)==1&&*(u8 *)((u8 *)g_skirmish_flags+SKIRMISH_RESULT_FLAG)!=0)set_widget_text_id(*(void **)((u8 *)node+SKIRMISH_STATE_TEXT_SLOT),13);else set_widget_text_id(*(void **)((u8 *)node+SKIRMISH_STATE_TEXT_SLOT),14);if(*(u8 *)((u8 *)get_query_state()+112)!=0&&*(u8 *)((u8 *)g_skirmish_flags+SKIRMISH_BONUS_FLAG)!=0)set_widget_text_id(*(void **)((u8 *)node+SKIRMISH_STATE_TEXT_SLOT),15);}
    if(*(void **)((u8 *)node+SKIRMISH_TIME_TEXT_SLOT)!=NULL){text_init(timeText);ms=*(s64 *)((u8 *)g_skirmish_session_state+SKIRMISH_ELAPSED_MS);val=ms/60000;minute=val%60;hour=(val-minute)/60;second=(ms/1000)%60;text_build_message(timeText,236,time_hms_format,hour,minute,second);set_widget_text_object(*(void **)((u8 *)node+SKIRMISH_TIME_TEXT_SLOT),timeText);text_free((M2C_UNK *)timeText);}
    unitIndex=0;unitCount=*(u8 *)((u8 *)g_dir_effect_rank_state+SKIRMISH_UNIT_COUNT);if(unitIndex<unitCount){do{u8 indexByte=(u8)unitIndex;u32 sessionOffset=unitIndex*SKIRMISH_UNIT_STAT_STRIDE;u32 statsOffset=indexByte*SKIRMISH_UNIT_STAT_STRIDE;unitSlot=*(u8 *)((u8 *)g_skirmish_session_state+sessionOffset+SKIRMISH_UNIT_ID)-1;row=(u8 *)node+unitSlot*SKIRMISH_ROW_STRIDE;widget=(*(void ***)((u8 *)row+SKIRMISH_ROW_WIDGETS))[1];if(widget && *(void **)widget)set_widget_text_object(*(void **)widget,(u8 *)g_unit_skirmish_stats+statsOffset);widget=**(void ***)((u8 *)row+SKIRMISH_ROW_WIDGETS);if(widget && *(void **)widget){text_format(numberText,unit_number_format,unitSlot+1);set_widget_text(*(void **)widget,numberText);}user_list_set_disabled((u8 *)node+SKIRMISH_ROW_BASE+*(u8 *)((u8 *)node+SKIRMISH_ROW_CURSOR)*SKIRMISH_ROW_STRIDE);*(u8 *)((u8 *)node+SKIRMISH_ROW_CURSOR)+=1;unitIndex++;}while(unitIndex<unitCount);}

}
#pragma opt_strength_reduction reset
void user_skirmish_score_show_rewards(void *screen) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, s32, void *, void *, void *, s32);
    s32 get_active_sim_unit_count();
    void rewards_slideshow_setup(s32, void *);
    s32 idle_line_text_effect_create();
    void AddText(s32, s32);
    extern u32 data_0214d628; /* vtable of the skirmish result/reward list */
    extern u32 g_skirmish_session_state[];
    extern void user_skirmish_score_rewards_callback();
    u8 *flags;
    s32 rewardItemCount, achievementCount, unitCount;

    /* Show the skirmish score rewards: clear the suppression bit on the menu node,
     * cache the kind-15 list callback's event handle, and open the rewards slideshow
     * when earned achievements/reward items or live sim units exist, else append the
     * plain "nothing earned" text.
     * NOTE (same execution, not byte-identical): this is the same button setup as
     * user_stats_show_rewards and the campaign result setups
     * (user_campaign_credits_result_setup / user_campaign_group_result_setup); only
     * the cached entry offset (+272), vtable and registration id differ. */
    flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    if (flags != NULL)
        *flags &= ~4;
    M2C_FIELD(screen, s32 *, SKIRMISH_SCORE_REWARDS_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), 15, user_skirmish_score_rewards_callback, screen, &data_0214d628, 151);
    rewardItemCount = *(s32 *)((u8 *)g_skirmish_session_state + SKIRMISH_SESSION_REWARD_ITEM_COUNT);
    achievementCount = *(s32 *)((u8 *)g_skirmish_session_state + SKIRMISH_SESSION_ACHIEVEMENT_COUNT);
    unitCount = get_active_sim_unit_count();
    if ((achievementCount + rewardItemCount + unitCount) != 0)
        rewards_slideshow_setup(1, screen);
    else {
        rewardItemCount = GetTextBuffer();
        AddText(rewardItemCount, idle_line_text_effect_create());
    }
}

/* Menu listener installed by user_skirmish_score_show_rewards: forward only the
 * kind-15 rewards event to user_skirmish_score_rewards_close_handler, which checks
 * the close command.
 * NOTE (same execution): user_stats_rewards_menu_callback (main_020C9FC8.c) filters
 * the same kind-15 event then forwards to its own close handler with the same
 * statement shape; no byte-identical whole-function twin. */
void user_skirmish_score_rewards_callback(void *screen, void *event) {
    void user_skirmish_score_rewards_close_handler(void *, void *);
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == USER_STATS_REWARDS_MENU_KIND) {
        user_skirmish_score_rewards_close_handler(screen, event);
    }
}

/* Handles the skirmish-score rewards entry closing: releases and clears the cached
 * +272 menu-event handle, repaints the HUD, resets the main-menu screen's active
 * command and raises the screen's rewards-done flag.  Same execution as
 * user_stats_rewards_closed_handler and user_campaign_credits_select_callback,
 * only the cached handle offset and the HUD-effect-state call differ. */
void user_skirmish_score_rewards_close_handler(void *screen, void *event) {
    M2C_UNK ref_handle_mark_release(s32);
    M2C_UNK hud_request_graphic(s32, M2C_UNK);
    void *get_or_create_main_menu_screen(s32);
    extern s32 g_current_menu_node;
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == REWARDS_EVT_CLOSED) {
        ref_handle_mark_release(screen + SKIRMISH_SCORE_REWARDS_MENU_ENTRY);
        M2C_FIELD(screen, s32 *, SKIRMISH_SCORE_REWARDS_MENU_ENTRY) = 0;
        hud_request_graphic(get_hud_context(), 0);
        M2C_FIELD(get_or_create_main_menu_screen(g_current_menu_node), s32 *, MAIN_MENU_ACTIVE_CMD) = 255;
        hud_set_effect_state_for_ui_state(get_hud_context(), 1);
        M2C_FIELD(screen, s8 *, REWARDS_ENTRY_DONE_FLAG) = 1;
    }
}

/* Close the skirmish score screen: clear the user-stats screen node's pending
 * action (255 = none) and switch the HUD to the score-close UI effect.
 * NOTE (same execution): objectives_item_select (main_020D5208.c) clears the
 * returned node's +24 action word to 255 and then sets a HUD UI-state effect
 * with the same statement shape; only the get-or-create helper and ui-state id differ. */
void skirmish_score_close_screen(void) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    void *get_or_create_user_stats_screen_node();
    M2C_FIELD(get_or_create_user_stats_screen_node(), s32 *, USER_STATS_NODE_ACTION) = USER_STATS_ACT_NONE;
    hud_set_effect_state_for_ui_state(get_hud_context(), HUD_UI_STATE_SCORE_CLOSE);
}

/* Slot-08 (init) hook for the skirmish results screen: walk the menu-tree entry
 * list and bind each widget by descriptor id — stat/number widgets into 48-byte
 * per-unit rows, the result-label widget into SKIRMISH_STATE_TEXT_SLOT, and the
 * action callback onto action-kind widgets — then refresh the score text and
 * finish menu binding. Same execution as user_score_screen_slot_08
 * (src/auto/main_020D70A8.c), for the skirmish score screen. */
void user_skirmish_score_slot_08(void *screen) {
    void setup_skirmish_score_text(void *);
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK widget_group_set_entry(void *, M2C_UNK, void *, M2C_UNK, s32);
    M2C_UNK user_list_set_disabled(void *);
    extern M2C_UNK skirmish_score_action_callback;
    u32 zero;
    u32 offset;
    u16 id;
    u32 kind;
    u8 *rowBase;
    u8 *ptr;
    void *widget;
    void *data;
    s32 slot;
    u32 i;
    user_screen_type_slot_08();
    zero = 0;
    i = zero;
    if ((u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2) > zero) {
        rowBase = (u8 *)screen + SKIRMISH_ROW_BASE;
        offset = i;
        do {
            widget = M2C_FIELD(M2C_FIELD(screen, void **, 28) + offset, void **, 12);
            data = M2C_FIELD(widget, void **, 4);
            if (data)
                id = M2C_FIELD(data, u16 *, 2);
            else
                id = 65535;
            if (id != 65535) {
                switch (id) {
                case SCORE_WID_STAT_ROW_FIRST:
                case SCORE_WID_STAT_ROW_FIRST + 1:
                case SCORE_WID_STAT_ROW_FIRST + 2:
                case SCORE_WID_STAT_ROW_FIRST + 3:
                    slot = (id - SCORE_WID_STAT_ROW_FIRST) * SKIRMISH_ROW_STRIDE;
                    widget_group_set_entry(rowBase + slot, 1, widget, 0, 0);
                    user_list_set_disabled(rowBase + slot);
                    break;
                case SCORE_WID_NUM_ROW_FIRST:
                case SCORE_WID_NUM_ROW_FIRST + 1:
                case SCORE_WID_NUM_ROW_FIRST + 2:
                case SCORE_WID_NUM_ROW_FIRST + 3:
                    slot = (id - SCORE_WID_NUM_ROW_FIRST) * SKIRMISH_ROW_STRIDE;
                    widget_group_set_entry(rowBase + slot, 0, widget, 0, 0);
                    user_list_set_disabled(rowBase + slot);
                    break;
                case SKIRMISH_WID_STATE_LABEL:
                    M2C_FIELD(screen, void **, SKIRMISH_STATE_TEXT_SLOT) = widget;
                    break;
                }
                widget = M2C_FIELD(M2C_FIELD(screen, void **, 28) + offset, void **, 12);
                ptr = M2C_FIELD(widget, u8 **, 4);
                if (ptr)
                    kind = (u32)(*ptr << 24) >> 28;
                else
                    kind = UI_WIDGET_KIND_NONE;
                if (kind == UI_WIDGET_KIND_ACTION)
                    M2C_FIELD(widget, M2C_UNK **, 8) = &skirmish_score_action_callback;
            }
            offset += 4;
            i++;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2));
    }
    setup_skirmish_score_text(screen);
    ui_manager_set_active_widget(screen);
}

s32 func_020c5c38(void *event, M2C_UNK screen) {
    void user_skirmish_score_show_rewards();
    void skirmish_score_close_screen();
    s32 handled;
    u8 flagB;
    u8 flagB2;

    /* Per-node callback on the skirmish score tree: with the menu event's gate and
     * three modal flags clear, command 2 opens the rewards view and command 1 leaves
     * the score screen; returns 1 when an action ran, 0 otherwise.
     * NOTE (same execution): byte-identical with func_020c3c90,
     * user_campaign_result_node_action and campaign_score_node_action; only the
     * event field names and the two callees differ. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) {
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == SKIRMISH_SCORE_EVT_REWARDS)) {
                user_skirmish_score_show_rewards(screen);
                handled = 1;
            }
        }
        if (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0) {
            flagB2 = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
            if ((flagB2 == 0) && ((flagB2 != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == SKIRMISH_SCORE_EVT_CLOSE)) {
                skirmish_score_close_screen(screen);
                handled = 1;
            }
        }
    }
    return handled;
}
