/* 22 functions from 0x020D6184 to 0x020D70A8 (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"

#pragma thumb on

#pragma cplusplus on
/* Menu-node vtable shared by the pause-menu node builders in this unit.
 * m3() is `next()`: it walks the three-level menu-node tree that the
 * *_node_add helpers reconcile with menu_tree_compare. */
struct VtblD6184 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

void user_pause_menu_back_action(void *);
void **item_info_node_add(s32, s32, void **);

#pragma thumb on
/* Turn a freshly allocated effect into the user pause-menu node: install the slot
 * table, clear the cached entry/menu handles, start the real-time timer, then link
 * an item-info child (owner type 0) or a score-screen child and register the menu entry.
 * NOTE (same execution): the slot-table + zero-field + create_menu_entry skeleton is
 * shared with objectives_menu_node_init, init_item_screen and item_detail_view_init, but the owner-type
 * branch and exact field set differ, so there is no byte-identical twin. */
void *user_pause_menu_node_init(void *menuNode, void *owner) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    void **item_info_node_add(s32, s32, void **);
    s32 score_screen_node_add(void *, M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK real_time_timer_init(void *);
    extern M2C_UNK user_pause_menu_slot_table;
    extern M2C_UNK data_0214ec58;
    extern M2C_UNK user_pause_menu_entry_handler;
    extern M2C_UNK user_pause_menu_node_back_predicate;
    s8 isTypeZero;
    s32 zero;

    item_object_base_init(menuNode, 85, 1);
    M2C_FIELD(menuNode, M2C_UNK **, 0) = &user_pause_menu_slot_table;
    M2C_FIELD(menuNode, s32 *, 64) = 0;
    M2C_FIELD(menuNode, s32 *, 68) = 0;
    M2C_FIELD(menuNode, s32 *, 72) = 0;
    M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CHILD) = 0;
    M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_OWNER) = owner;
    M2C_FIELD(menuNode, s32 *, 84) = 0;
    M2C_FIELD(menuNode, s32 *, 88) = 0;
    M2C_FIELD(menuNode, s32 *, 92) = 0;
    M2C_FIELD(menuNode, s32 *, 96) = 0;
    M2C_FIELD(menuNode, s32 *, 100) = 0;
    M2C_FIELD(menuNode, s32 *, 104) = 0;
    M2C_FIELD(menuNode, s32 *, 108) = 0;
    M2C_FIELD(menuNode, s32 *, 112) = 0;
    real_time_timer_init(menuNode + USER_PAUSE_NODE_TIMER);
    *(s32 *)((u8 *)menuNode + USER_PAUSE_NODE_INIT_COUNT) = zero = 0;
    if (M2C_FIELD(owner, s32 *, USER_PAUSE_OWNER_TYPE) == 0) {
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CHILD) =
            (s32)item_info_node_add(M2C_FIELD(M2C_FIELD(menuNode, void **, USER_PAUSE_NODE_OWNER), s32 *, 344), (s32)M2C_FIELD(menuNode, void **, USER_PAUSE_NODE_OWNER), zero);
        isTypeZero = 1;
    } else {
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CHILD) = score_screen_node_add(owner, zero);
        isTypeZero = 0;
    }
    M2C_FIELD(menuNode, s8 *, USER_PAUSE_NODE_TYPE_FLAG) = isTypeZero;
    M2C_FIELD(menuNode, M2C_UNK **, USER_PAUSE_NODE_CALLBACK) = &user_pause_menu_node_back_predicate;
    M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_MENU_ENTRY) = create_menu_entry(GetTextBuffer(), 21, &user_pause_menu_entry_handler, menuNode, &data_0214ec58, 83);
    return menuNode;
}
void user_pause_menu_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_pause_menu_text_path;
    TextBuffer titleText;

    /* Vtable slot 06 of the pause menu: load its "UI/Game/PauseMenu.bin" title into
     * a temporary TextBuffer, install it on the item object and free the temporary.
     * NOTE (same execution): byte-identical to the other *_slot_06 text installers
     * (e.g. user_cheat_keyboard_screen_slot_06); only the path differs. */
    text_load_from_string((M2C_UNK *)&titleText, &g_pause_menu_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

/* Vtable slot 0 of the user pause-menu node: reinstall its slot table, release the cached
 * menu entries, clear the menu-entry handle and init counter, stop the real-time timer and
 * clear the generic item fields, leaving the node itself allocated.
 * SAME EXECUTION: user_pause_menu_slot_01 runs this exact cleanup plus effect_free(menuNode). */
void *user_pause_menu_slot_00(void *menuNode) {
    extern void user_pause_menu_entries_release(void *);
    extern M2C_UNK user_pause_menu_slot_table;
    M2C_FIELD(menuNode, M2C_UNK **, 0) = &user_pause_menu_slot_table;
    user_pause_menu_entries_release(menuNode);
    if (M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)menuNode + USER_PAUSE_NODE_MENU_ENTRY);
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_MENU_ENTRY) = 0;
    }
    if (M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT) != 0)
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT) = 0;
    real_time_timer_slot_00((u8 *)menuNode + USER_PAUSE_NODE_TIMER);
    item_object_base_cleanup(menuNode);
    return menuNode;
}

extern void user_pause_menu_entries_release(void *);
void *user_pause_menu_slot_01(void *menuNode) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK effect_free(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK real_time_timer_slot_00(void *);
    extern M2C_UNK user_pause_menu_slot_table;

    /* Destructor (vtable slot 1) of the user pause-menu node: reinstall its slot table,
     * release the cached entries and menu-entry handle, clear the init counter, stop the
     * real-time timer and clear the generic item fields, then free the node.
     * SAME EXECUTION: user_pause_menu_slot_00 runs this exact cleanup except for effect_free;
     * the slot-table / ref-release / effect_free tail also appears in the other user_*_slot_01
     * destructors (e.g. user_map_trigger_data_slot_01). */
    M2C_FIELD(menuNode, M2C_UNK **, 0) = &user_pause_menu_slot_table;
    user_pause_menu_entries_release(menuNode);
    if (*(s32 *)((u8 *)menuNode + USER_PAUSE_NODE_MENU_ENTRY) != 0) {
        ref_handle_mark_release((u8 *)menuNode + USER_PAUSE_NODE_MENU_ENTRY);
        *(s32 *)((u8 *)menuNode + USER_PAUSE_NODE_MENU_ENTRY) = 0;
    }
    if (*(s32 *)((u8 *)menuNode + USER_PAUSE_NODE_INIT_COUNT) != 0) {
        *(s32 *)((u8 *)menuNode + USER_PAUSE_NODE_INIT_COUNT) = 0;
    }
    real_time_timer_slot_00((u8 *)menuNode + USER_PAUSE_NODE_TIMER);
    item_object_base_cleanup(menuNode);
    effect_free(menuNode);
    return menuNode;
}

#pragma cplusplus on
/* Get or create the user pause menu node for `owner`, then link `parent` under it.
 * The node is cached at g_ui_state+84: a fresh one is allocated and set up by
 * user_pause_menu_node_init, while a cached one is rebound to `owner` and refreshed by
 * user_pause_menu_node_refresh. The rest reconciles the three-level `next()` tree of the node
 * with that of `parent` through menu_tree_compare, detaching leftover tails with
 * menu_tree_link_tail.
 * NOTE: item_info_node_add, score_screen_node_add and get_or_create_objectives_tab_screen run this exact same
 * execution pattern; they differ only in the cache slot and allocator arguments. */
extern "C" void *get_or_create_user_pause_menu_node(void *owner, void *parent) {
    void **effect_alloc(int, M2C_UNK *, int);
    void *user_pause_menu_node_init(void *, void *); /* initialise a fresh user pause menu node */
    void user_pause_menu_node_refresh(void *);         /* refresh the rebound user pause menu node */

    s32 score_screen_node_add(void *, M2C_UNK);
    M2C_UNK menu_tree_compare(void **, void **, int, int);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    extern M2C_UNK data_0214ec58;
    extern M2C_UNK g_ui_state;
    void *otherChild1, *otherChild2, *otherChild3;
    void *newChild1, *newChild2, *newChild3, *newChild4;
    void *menuNode;
    menuNode = M2C_FIELD(&g_ui_state, void **, 84);
    if (!menuNode) {
        menuNode = effect_alloc(156, &data_0214ec58, 116);
        if (menuNode)
            menuNode = user_pause_menu_node_init(menuNode, owner);
    } else {
        s8 isTypeZero;
        M2C_FIELD(menuNode, void **, 80) = owner;
        if (M2C_FIELD(owner, s32 *, 12) == 0) {
            M2C_FIELD(menuNode, s32 *, 76) =
                (s32)item_info_node_add(M2C_FIELD(M2C_FIELD(menuNode, void **, 80), s32 *, 344), (s32)M2C_FIELD(menuNode, void **, 80), 0);
            isTypeZero = 1;
        } else {
            M2C_FIELD(menuNode, s32 *, 76) = score_screen_node_add(owner, 0);
            isTypeZero = 0;
        }
        M2C_FIELD(menuNode, s8 *, 152) = isTypeZero;
        user_pause_menu_node_refresh(menuNode);
    }
    menu_tree_compare((void **)parent, (void **)menuNode, M2C_FIELD(menuNode, u8 *, 16) == 0, 0);
    if (((VtblD6184 *)menuNode)->m3()) {
        if (parent) {
            otherChild1 = ((VtblD6184 *)parent)->m3();
            newChild1 = ((VtblD6184 *)menuNode)->m3();
            menu_tree_compare((void **)otherChild1, (void **)newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblD6184 *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((VtblD6184 *)otherChild1)->m3();
                    newChild2 = ((VtblD6184 *)newChild1)->m3();
                    menu_tree_compare((void **)otherChild2, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblD6184 *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((VtblD6184 *)otherChild2)->m3();
                            newChild3 = ((VtblD6184 *)newChild2)->m3();
                            menu_tree_compare((void **)otherChild3, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblD6184 *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((VtblD6184 *)newChild3)->m3();
                                    menu_tree_link_tail((s32)newChild4, (s32)((VtblD6184 *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((VtblD6184 *)newChild2)->m3();
                            menu_tree_compare((void **)0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblD6184 *)newChild3)->m3()) {
                                menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((VtblD6184 *)newChild1)->m3();
                    menu_tree_compare((void **)0, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblD6184 *)newChild2)->m3()) {
                        newChild3 = ((VtblD6184 *)newChild2)->m3();
                        menu_tree_compare((void **)0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((VtblD6184 *)newChild3)->m3()) {
                            menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((VtblD6184 *)menuNode)->m3();
            menu_tree_compare((void **)0, (void **)newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblD6184 *)newChild1)->m3()) {
                newChild2 = ((VtblD6184 *)newChild1)->m3();
                menu_tree_compare((void **)0, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((VtblD6184 *)newChild2)->m3()) {
                    newChild3 = ((VtblD6184 *)newChild2)->m3();
                    menu_tree_compare((void **)0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((VtblD6184 *)newChild3)->m3()) {
                        menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return menuNode;
}
#pragma cplusplus off

void user_pause_menu_entries_release(void *menuNode) {
    M2C_UNK ref_handle_mark_release(void *);
    /* Mark each cached pause-menu confirm/back handle for release and clear its slot.
       Same execution as user_join_wifi_game_release_menu_entries and
       customize_army_screen_release_menu_entries, which release different handle sets. */
    if (M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CONFIRM_A_ENTRY) != 0) {
        ref_handle_mark_release(menuNode + USER_PAUSE_NODE_CONFIRM_A_ENTRY);
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CONFIRM_A_ENTRY) = 0;
    }
    if (M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CONFIRM_B_ENTRY) != 0) {
        ref_handle_mark_release(menuNode + USER_PAUSE_NODE_CONFIRM_B_ENTRY);
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CONFIRM_B_ENTRY) = 0;
    }
    if (M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_BACK_LISTENER) != 0) {
        ref_handle_mark_release(menuNode + USER_PAUSE_NODE_BACK_LISTENER);
        M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_BACK_LISTENER) = 0;
    }
}

void user_pause_menu_selection_handler(void *, void *);
void user_pause_menu_query_refresh_callback(void);
/* Handle a menu event for the user pause-menu node `menu`. The event kind (+12)
 * selects: 21 delegates selection to user_pause_menu_selection_handler, 63 backs out
 * (clear the node's flags and arm a one-second query-state refresh via user_pause_menu_query_refresh_callback),
 * and 4/11 confirm the entry (set the skirmish bonus flag, clear menu-tree transfers
 * and suppress the next tree refresh).
 * NOTE (same execution): the clear-flags + user_pause_menu_entries_release tail is
 * shared with user_pause_menu_selection_handler and user_pause_menu_back_action. */
void user_pause_menu_entry_handler(void *menu, void *event) {
    s32 callback_entry_create(void *, void *, s32);
    void *get_query_state();
    M2C_UNK score_screen_menu_init();
    M2C_UNK menu_tree_transfer_clear_primary();
    M2C_UNK menu_tree_transfer_clear_secondary();
    M2C_UNK timer_message_arm(void *, s32, s32, s32);
    extern M2C_UNK g_skirmish_flags;
    extern M2C_UNK g_ui_state;
    extern u8 g_menu_tree_transfer_lock;
    extern void *g_current_menu_node;
    u8 *flags;
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case USER_PAUSE_EVT_SELECT:
        user_pause_menu_selection_handler(menu, event);
        return;
    case USER_PAUSE_EVT_BACK:
        flags = M2C_FIELD(menu, u8 **, MENU_NODE_STATE_FLAGS);
        if (flags)
            *flags &= ~MENU_NODE_STATE_FLAG_2;
        if (g_current_menu_node) {
            flags = M2C_FIELD(g_current_menu_node, u8 **, MENU_NODE_STATE_FLAGS);
            if (flags)
                *flags &= ~MENU_NODE_STATE_FLAG_2;
        }
        user_pause_menu_entries_release(menu);
        if (M2C_FIELD(get_query_state(), u8 *, USER_PAUSE_QUERY_STATE_FLAG))
            timer_message_arm(menu + 120, 1000, callback_entry_create(user_pause_menu_query_refresh_callback, menu, 0), 0);
        return;
    case USER_PAUSE_EVT_CONFIRM_B:
    case USER_PAUSE_EVT_CONFIRM_A:
        flags = M2C_FIELD(menu, u8 **, MENU_NODE_STATE_FLAGS);
        if (flags)
            *flags &= ~MENU_NODE_STATE_FLAG_2;
        if (g_current_menu_node) {
            flags = M2C_FIELD(g_current_menu_node, u8 **, MENU_NODE_STATE_FLAGS);
            if (flags)
                *flags &= ~MENU_NODE_STATE_FLAG_2;
        }
        M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_BONUS_FLAG) = 1;
        if (!g_menu_tree_transfer_lock) {
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            get_query_state();
            score_screen_menu_init();
        }
        user_pause_menu_entries_release(menu);
        M2C_FIELD(M2C_FIELD(&g_ui_state, void **, UI_STATE_ACTIVE_OBJ), u8 *, UI_STATE_SUPPRESS_FLAG) = 1;
        break;
    }
}

/* Reset a user pause-menu node after an entry is selected.  When the event's +24
 * subcode is 1: drop the selection-pending flag (+28 b2) on the node, clear busy
 * and set dirty on its state flags and zero the two state bytes (+9/+10) unless
 * the gate bit (+28 b7) is set and m12(0) vetoes the reset; repeat on the child node
 * at +76, then release the cached menu entries.
 * NOTE (same execution): objectives_item_selection_handler runs the same gated busy/dirty + state-byte
 * reset on a node and its secondary node, but reads that node at +60 and omits the
 * +28 b2 clear and the entries release. */
void user_pause_menu_selection_handler(void *menuNode, void *event) {
    void *stateFlags;
    void *childNode;
    u8 *flags;
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == MENU_EVT_SUBCODE_SELECT) {
        flags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
        if (flags != NULL)
            *flags &= ~MENU_NODE_STATE_FLAG_2;
        stateFlags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
        if (stateFlags != NULL) {
            if ((((u32)(M2C_FIELD(M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) << 31)) >> 31) != 0) {
                if (((struct C020d5788V *)menuNode)->m12(0) == 0)
                    goto block_1;
            }
            flags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
            *flags &= ~MENU_NODE_STATE_FLAG_0;
            flags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
            *flags |= MENU_NODE_STATE_FLAG_5;
        }
        M2C_FIELD(menuNode, s8 *, MENU_NODE_STATE_A) = 0;
        M2C_FIELD(menuNode, s8 *, MENU_NODE_STATE_B) = 0;
    block_1:
        childNode = M2C_FIELD(menuNode, void **, USER_PAUSE_NODE_CHILD);
        if (childNode != NULL) {
            stateFlags = M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS);
            if (stateFlags != NULL) {
                if ((((u32)(M2C_FIELD(M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) << 31)) >> 31) != 0) {
                    if (((struct C020d5788V *)childNode)->m12(0) == 0)
                        goto block_2;
                }
                flags = M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS);
                *flags &= ~MENU_NODE_STATE_FLAG_0;
                flags = M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS);
                *flags |= MENU_NODE_STATE_FLAG_5;
            }
            M2C_FIELD(childNode, s8 *, MENU_NODE_STATE_A) = 0;
            M2C_FIELD(childNode, s8 *, MENU_NODE_STATE_B) = 0;
        block_2:;
        }
        user_pause_menu_entries_release(menuNode);
    }
}

/* One-second timer callback of the user pause menu: refresh the message UI while the
 * query-state flag is active, then re-initialise the score-screen menu. The second
 * get_query_state() call is a result-unused no-op kept for byte-exact codegen.
 * NOTE (same execution): world_view_result_timer_callback is this same tail preceded
 * by dismiss_result_marker(). */
void user_pause_menu_query_refresh_callback(void) {
    void *get_query_state();
    M2C_UNK score_screen_menu_init();
    M2C_UNK msg_ui_refresh();
    if (M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE) != 0) {
        msg_ui_refresh();
    }
    get_query_state();
    score_screen_menu_init();
}

/* Init hook for the user pause menu: walks the menu's descriptor list, caches each
 * child widget in a fixed slot by its info id, installs a short label and the item
 * activation callback, positions a few widgets for the query state, then refreshes
 * the node. NOTE (same execution): every *_slot_08 hook shares this list walk, id
 * switch and kind-callback pattern; only the id table and cached widget slots differ. */
void user_pause_menu_slot_08(void *menu) {
    void user_pause_menu_node_refresh(void *);
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK menu_element_get_screen_point(void *, M2C_UNK *);
    M2C_UNK point2d_init(M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK set_widget_text_object(void *, void *);
    void *get_query_state();
    extern M2C_UNK g_user_pause_menu_info_text_1, g_user_pause_menu_info_text_2, user_pause_menu_item_activated;
    M2C_UNK label_text_1[3], label_text_2[3], point[2];
    int i;
    long offset;
    u16 item_id;
    u32 item_kind;
    void *item;
    u8 *info;
    void **widget_ptr;
    user_screen_type_slot_08();
    i = 0;
    if (i < (u32)M2C_FIELD(M2C_FIELD(menu, void **, 28), u8 *, 2)) {
        offset = 0;
        do {
            item = M2C_FIELD(M2C_FIELD(menu, void **, 28) + offset, void **, 12);
            info = M2C_FIELD(item, u8 **, 4);
            if (info)
                item_id = M2C_FIELD(info, u16 *, 2);
            else
                item_id = USER_TAB_INVALID_ITEM_ID;
            if (item_id != USER_TAB_INVALID_ITEM_ID) {
                switch (item_id) {
                case USER_PAUSE_ITEM_BUTTON_10:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_116) = item;
                    break;
                case USER_PAUSE_ITEM_555:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_92) = item;
                    break;
                case USER_PAUSE_ITEM_550:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_96) = item;
                    break;
                case USER_PAUSE_ITEM_549:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_100) = item;
                    break;
                case USER_PAUSE_ITEM_551:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_112) = item;
                    break;
                case USER_PAUSE_ITEM_TEXT_553:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_84) = item;
                    text_load_from_string(label_text_1, &g_user_pause_menu_info_text_1);
                    if (M2C_FIELD(M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_84), void **, 20))
                        set_widget_text_object(M2C_FIELD(M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_84), void **, 20), label_text_1);
                    text_free(label_text_1);
                    break;
                case USER_PAUSE_ITEM_BUTTON_20:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_104) = item;
                    break;
                case USER_PAUSE_ITEM_552:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_108) = item;
                    break;
                case USER_PAUSE_ITEM_TEXT_554:
                    M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_88) = item;
                    text_load_from_string(label_text_2, &g_user_pause_menu_info_text_2);
                    if (M2C_FIELD(M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_88), void **, 20))
                        set_widget_text_object(M2C_FIELD(M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_88), void **, 20), label_text_2);
                    text_free(label_text_2);
                    break;
                }
                item = M2C_FIELD(M2C_FIELD(menu, void **, 28) + offset, void **, 12);
                info = M2C_FIELD(item, u8 **, 4);
                if (info)
                    item_kind = (u32)(*info << 24) >> 28;
                else
                    item_kind = USER_PAUSE_ITEM_KIND_NONE;
                if (item_kind == USER_PAUSE_ITEM_KIND_BUTTON)
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_pause_menu_item_activated;
            }
            i++;
            offset += 4;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(menu, void **, 28), u8 *, 2));
    }
    if (M2C_FIELD(get_query_state(), u8 *, USER_PAUSE_QUERY_STATE_FLAG)) {
        point2d_init(point);
        menu_element_get_screen_point(M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_104), point);
        widget_ptr = M2C_FIELD(menu, void ***, USER_PAUSE_WIDGET_108);
        M2C_FIELD(*widget_ptr, void (**)(void **, void *), 16)(widget_ptr, point);
        menu_element_get_screen_point(M2C_FIELD(menu, void **, USER_PAUSE_WIDGET_92), point);
        widget_ptr = M2C_FIELD(menu, void ***, USER_PAUSE_WIDGET_104);
        M2C_FIELD(*widget_ptr, void (**)(void **, void *), 16)(widget_ptr, point);
    }
    user_pause_menu_node_refresh(menu);
    ui_manager_set_active_widget(menu);
}

/* Vtable slot 12 (enter/leave lifecycle hook) of the user pause menu: this menu
 * has no activation work of its own, so the hook does nothing and reports
 * success. Same execution as the other no-op slot-12 hooks (user_screen_type_slot_12,
 * user_profile_select_slot_12, user_cheats_screen_slot_12, user_score_tab_slot_12,
 * user_units_tab_slot_12 and user_stats_screen_slot_12, all `return 1;`). */
s32 user_pause_menu_slot_12(void) {
    return 1;
}

/* Refresh a rebound user pause-menu node: when the item-info state is active,
 * copy each child widget's text/position data into the node, then toggle the
 * grey-out bit of the child widgets from the UI state, lazily create the three
 * info widgets and arm the 1-second refresh timer.
 * Same execution as the original: MWCC swaps the 88 flag/root register pair
 * (target flag r0/root r1, ours flag r1/root r0); all instructions, stores and
 * control flow are otherwise byte-identical. */
void user_pause_menu_node_refresh(void *menuNode) {
    s32 callback_entry_create(void *, void *, s32);
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 register_event_listener(M2C_UNK, void (*)(void *, void *), void *, M2C_UNK *, s32);
    void *get_query_state(void);
    s32 skirmish_result_is_valid(void);
    M2C_UNK set_widget_text_id(s32, M2C_UNK);
    M2C_UNK menu_element_get_screen_point(void *, M2C_UNK *);
    s32 entity_is_flagged(void *);
    M2C_UNK timer_message_arm(void *, M2C_UNK, s32, M2C_UNK);
    M2C_UNK point2d_init(M2C_UNK *);
    extern M2C_UNK data_0214ec58;
    extern M2C_UNK g_ui_state;
    M2C_UNK textScratch[2];
    s32 widget70Child, widget6CChild, clearBit68, clearBit5C;
    u8 clearBit54;
    volatile u8 *flags68, *flags58, *flags54, *flags1C;
    register volatile u8 *flags5C;
    void *widgetPtr, *widget70, *widget58, *uiRoot;
    s32 rootFlag;

    get_query_state();
    if (skirmish_result_is_valid() != 0 && entity_is_flagged(M2C_FIELD(menuNode, void **, 92)) == 0) {
        point2d_init(textScratch);
        menu_element_get_screen_point(M2C_FIELD(menuNode, void **, 104), textScratch);
        widgetPtr = M2C_FIELD(menuNode, void **, 108);
        M2C_FIELD(M2C_FIELD(widgetPtr, void **, 0), M2C_UNK (**)(void *, M2C_UNK *), 16)(widgetPtr, textScratch);
        menu_element_get_screen_point(M2C_FIELD(menuNode, void **, 92), textScratch);
        widget70 = M2C_FIELD(menuNode, void **, 112);
        M2C_FIELD(M2C_FIELD(widget70, void **, 0), M2C_UNK (**)(void *, M2C_UNK *), 16)(widget70, textScratch);
        set_widget_text_id(M2C_FIELD(menuNode, s32 *, 116), 23);
        widget70Child = M2C_FIELD(M2C_FIELD(menuNode, void **, 112), s32 *, 20);
        if (widget70Child)
            set_widget_text_id(widget70Child, 21);
        widget6CChild = M2C_FIELD(M2C_FIELD(menuNode, void **, 108), s32 *, 20);
        if (widget6CChild)
            set_widget_text_id(widget6CChild, 22);
    }
    get_query_state();
    if (skirmish_result_is_valid() == 0)
        clearBit68 = 1;
    else
        clearBit68 = 0;
    flags68 = M2C_FIELD(M2C_FIELD(menuNode, void **, 104), u8 **, 4);
    if (clearBit68 != 0)
        *flags68 &= ~2;
    else
        *flags68 |= 2;
    clearBit5C = 0;
    if (M2C_FIELD(get_query_state(), u8 *, 112) == 0) {
        get_query_state();
        if (skirmish_result_is_valid() == 0)
            clearBit5C = 1;
    }
    widgetPtr = M2C_FIELD(menuNode, void **, 92);
    if (clearBit5C != 0) {
        flags5C = M2C_FIELD(widgetPtr, u8 **, 4);
        *flags5C &= ~2;
    } else {
        flags5C = M2C_FIELD(widgetPtr, u8 **, 4);
        *flags5C |= 2;
    }
    uiRoot = get_query_state();
    rootFlag = M2C_FIELD(uiRoot, u8 *, 112);
    widget58 = M2C_FIELD(menuNode, void **, 88);
    if (rootFlag == 0) {
        flags58 = M2C_FIELD(widget58, u8 **, 4);
        *flags58 &= ~2;
    } else {
        flags58 = M2C_FIELD(widget58, u8 **, 4);
        *flags58 |= 2;
    }
    if (M2C_FIELD(menuNode, u8 *, 152) != 0 && (get_query_state(), skirmish_result_is_valid() == 0))
        clearBit54 = 1;
    else
        clearBit54 = 0;
    flags54 = M2C_FIELD(M2C_FIELD(menuNode, void **, 84), u8 **, 4);
    if (clearBit54 != 0)
        *flags54 &= ~2;
    else
        *flags54 |= 2;
    if (M2C_FIELD(M2C_FIELD(&g_ui_state, void **, 112), u8 *, 557) == 0) {
        if (M2C_FIELD(menuNode, s32 *, 64) == 0 && M2C_FIELD(get_query_state(), u8 *, 112) != 0)
            M2C_FIELD(menuNode, s32 *, 64) = create_menu_entry(GetTextBuffer(), 4, (M2C_UNK *)&user_pause_menu_entry_handler, menuNode, &data_0214ec58, 378);
        if (M2C_FIELD(menuNode, s32 *, 68) == 0 && M2C_FIELD(get_query_state(), u8 *, 112) != 0)
            M2C_FIELD(menuNode, s32 *, 68) = create_menu_entry(GetTextBuffer(), 11, (M2C_UNK *)&user_pause_menu_entry_handler, menuNode, &data_0214ec58, 389);
        if (M2C_FIELD(menuNode, s32 *, 72) == 0 && M2C_FIELD(get_query_state(), u8 *, 112) != 0)
            M2C_FIELD(menuNode, s32 *, 72) = register_event_listener(63, user_pause_menu_entry_handler, menuNode, &data_0214ec58, 400);
    }
    if (M2C_FIELD(get_query_state(), u8 *, 112) != 0 && M2C_FIELD(M2C_FIELD(&g_ui_state, void **, 112), u8 *, 559) != 0) {
        timer_message_arm(menuNode + 120, 1000, callback_entry_create(user_pause_menu_query_refresh_callback, menuNode, 0), 0);
        flags1C = M2C_FIELD(menuNode, u8 **, 28);
        if (flags1C)
            *flags1C &= ~4;
    }
}

s32 user_pause_menu_node_back_predicate(void *event, void *node) {
    extern M2C_UNK g_ui_state;
    s32 handled;
    s32 backOnStart;
    s32 noModifiers;
    s32 clearAB;
    s32 noFlagA;
    u8 *nodeStateFlags;
    u8 flagB;
    /* Installed as USER_PAUSE_NODE_CALLBACK: returns 1 (and runs the leave action)
     * when START or B is pressed with no modifier keys.  A busy active object
     * (its +557 countdown) first clears the node's dirty bit and ignores the input.
     * NOTE (same execution): no byte-identical twin; the flag-gating back-predicate
     * skeleton is shared with credits_item_view_cancel_input, menu_item_event_handler and customize_army_faction_item_event_handler,
     * which differ only in the action code and action they call. */
    handled = 0;
    if (M2C_FIELD(M2C_FIELD(&g_ui_state, void **, UI_STATE_ACTIVE_OBJ), u8 *, UI_STATE_BUSY_TIMER) != 0) {
        nodeStateFlags = M2C_FIELD(node, u8 **, MENU_NODE_STATE_FLAGS);
        if (nodeStateFlags != NULL)
            *nodeStateFlags &= ~MENU_NODE_STATE_FLAG_2;
        return 0;
    }
    if (M2C_FIELD(event, s32 *, USER_EVENT_STATE) == 0) {
        backOnStart = 0;
        noModifiers = 0;
        clearAB = 0;
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0)
            noFlagA = 1;
        else
            noFlagA = 0;
        if (noFlagA && M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) == 0)
            clearAB = 1;
        if (clearAB && (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) != 0 || M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0))
            noModifiers = 1;
        if (noModifiers && M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_START)
            backOnStart = 1;
        if (backOnStart || (noFlagA && (flagB = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B), flagB == 0) && (flagB != 0 || M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0) &&
                            M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == PAD_BUTTON_B)) {
            user_pause_menu_back_action(node);
            handled = 1;
        }
    }
    return handled;
}

/* NOTE: execution-identical to the original at 99.9% (score 3): the sole diff is
 * `bne 2836` (target) vs `bne 2840` (ours), an mwcc DS/2.0/sp2p2 global-CSE
 * branch-threading choice across the case 553 -> 554 fallthrough edge.
 * Both binaries emit the same `ldr r0, [r4, #80]` reload at 2836; ours just
 * branches past it, reusing the already-loaded r0 (same value, no call between).
 * Control flow, calls and side effects are byte-for-byte equivalent; no C form
 * (volatile reloads, fallthrough/goto rewrites, condition swaps) or compiler
 * version changes the branch target without breaking the jump table. */
s32 user_pause_menu_item_activated(void *arg0, void *arg1, void *arg2) {
    s32 user_button_widget_handle_input(void);
    void user_pause_menu_back_action(void *);
    void func_020ae174(void *, void *, s32);
    void func_020ae208(void *, s32, s32, s32);
    void func_020ae22c(void *, void *);
    void *get_or_create_dialog_screen(void *);
    M2C_UNK func_020f187c(M2C_UNK *);
    void *get_query_state();
    s32 skirmish_result_is_valid(void);
    void user_pause_menu_entries_release(void *);
    M2C_UNK score_screen_menu_init();
    void func_020d54c8(void *, s32, void *);
    void func_020d2010(void *, void *);
    void func_020aca70(void *);
    extern M2C_UNK data_02157f3c;
    void user_pause_menu_retry_result_confirm_result(void *arg0, void *arg1);
    void user_pause_menu_score_screen_confirm_result(void *arg0, void *arg1);

    u8 sp48[72];
    u8 sp0[72];
    void *r6;
    void *r4;
    s32 r5;
    s32 r0;
    u8 *r2_byte;
    u16 r1;
    void *temp;

    r6 = arg0;
    r4 = arg2;
    r5 = 0;
    r0 = user_button_widget_handle_input();

    if (M2C_FIELD(M2C_FIELD(&data_02157f3c, void **, 112), u8 *, 557) != 0) {
        r2_byte = *(u8 **)((u8 *)r4 + 28);
        if (r2_byte != NULL) {
            *r2_byte &= ~4;
        }
        return 0;
    }

    if (r0 == 1) {
        temp = *(void **)((u8 *)r6 + 4);
        if (temp != NULL) {
            r1 = *(u16 *)((u8 *)temp + 2);
        } else {
            r1 = 65535;
        }
        if (r1 == 65535) {
            return 0;
        }

        switch (r1) {
            case 20:
                goto case_14;
            case 551:
                user_pause_menu_back_action(r4);
                r5 = 1;
                break;
            case 555:
                func_020ae174(sp48, r4, 65535);
                *(u16 *)(sp48 + 24) = 353;
                func_020ae208(sp48, 353 - 11, 0, 0);
                func_020ae208(sp48, 343, 1, 2);
                func_020ae22c(sp48, (void *)user_pause_menu_retry_result_confirm_result);
                *(void **)((u8 *)r4 + 148) = get_or_create_dialog_screen(sp48);
                r5 = 1;
                func_020f187c((M2C_UNK *)(sp48 + 60));
                func_020f187c((M2C_UNK *)(sp48 + 44));
                break;
            case 550:
                r5 = 1;
                break;
            case 549:
                r5 = 1;
                break;
            case_14:
                func_020aca70(r4);
                r5 = 1;
                break;
            case 552:
                get_query_state();
                if (skirmish_result_is_valid() != 0) {
                    r2_byte = *(u8 **)((u8 *)r4 + 28);
                    if (r2_byte != NULL) {
                        *r2_byte &= ~4;
                    }
                    user_pause_menu_entries_release(r4);
                    get_query_state();
                    score_screen_menu_init();
                } else {
                    func_020ae174(sp0, r4, 65535);
                    *(u16 *)(sp0 + 24) = 22 << 4;
                    func_020ae208(sp0, (22 << 4) - 10, 0, 0);
                    func_020ae208(sp0, 343, 1, 2);
                    func_020ae22c(sp0, (void *)user_pause_menu_score_screen_confirm_result);
                    *(void **)((u8 *)r4 + 148) = get_or_create_dialog_screen(sp0);
                    func_020f187c((M2C_UNK *)(sp0 + 60));
                    func_020f187c((M2C_UNK *)(sp0 + 44));
                }
                break;
            case 553:
                if (*(s32 *)((u8 *)*(void **)((u8 *)r4 + 80) + 12) == 0) {
                    func_020d54c8(*(void **)((u8 *)r4 + 80), 1, r4);
                    r5 = 1;
                } else {
            case 554:
                    func_020d2010((void *)(u32)M2C_FIELD(r4, void **, 80), r4);
                    r5 = 1;
                }
                break;
            default:
                break;
        }
    }

    return r5;
}

/* Back command for the user pause menu: clear bit 2 of the node's +28 state flags, release
 * its cached menu entries, refresh the query state, open the random-event result confirm
 * menu and restore the gameplay-event HUD graphic.
 * NOTE (same execution): the clear-flags + user_pause_menu_entries_release tail is shared
 * with user_pause_menu_selection_handler and user_pause_menu_entry_handler; the whole
 * query-state + menu-init + HUD-event skeleton matches user_pause_menu_retry_back_action,
 * which differs only by opening the retry-result menu instead. */
void user_pause_menu_back_action(void *menuNode) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_event(s32, M2C_UNK);
    M2C_UNK random_event_result_query_confirm_menu_init();
    u8 *stateFlags;

    stateFlags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
    if (stateFlags != NULL) {
        *stateFlags &= ~MENU_NODE_STATE_FLAG_2;
    }
    user_pause_menu_entries_release(menuNode);
    get_query_state();
    random_event_result_query_confirm_menu_init();
    hud_set_effect_state_for_event(get_hud_context(), USER_PAUSE_BACK_HUD_EVT);
}

/* Back command for the pause menu's retry-result dialog: clear bit 2 of the node's +28
 * state flags, refresh the query state, open the retry-result menu and restore the
 * gameplay-event HUD graphic. NOTE (same execution): this shares the clear-flags +
 * query-state + menu-init + HUD-event skeleton with user_pause_menu_back_action and
 * objectives_item_back; those open the random-event result confirm menu (and back_action
 * also releases cached menu entries), so none of the three is byte-identical. */
void user_pause_menu_retry_back_action(void *menuNode) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_event(s32, M2C_UNK);
    M2C_UNK retry_result_menu_init();
    u8 *stateFlags;

    stateFlags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
    if (stateFlags != NULL) {
        *stateFlags &= ~MENU_NODE_STATE_FLAG_2;
    }
    get_query_state();
    retry_result_menu_init();
    hud_set_effect_state_for_event(get_hud_context(), USER_PAUSE_BACK_HUD_EVT);
}

/* Dialog-result callback for the pause menu's exit-to-score-screen confirmation.
 * When the dialog's owner id (+32) matches the cached action token (+148), OK releases
 * the pause-menu entries, clears the skirmish result flag under the query-state gate,
 * marks the result to be skipped when this session has no valid result, and opens the
 * score screen; Cancel instead rebuilds the item menu chain. NOTE (same execution):
 * user_pause_menu_retry_result_confirm_result runs the same dialog-result skeleton (token at +148, id at +32, choice
 * at +36) but opens the retry-result menu, so it is not byte-identical. */
void user_pause_menu_score_screen_confirm_result(void *menuNode, void *dialogResult) {
    s32 skirmish_result_is_valid(void);
    M2C_UNK score_screen_menu_init();
    M2C_UNK item_menu_rebuild_chain(s32);
    void user_pause_menu_entries_release(void *);
    extern M2C_UNK g_skirmish_flags;
    s32 actionId;

    actionId = M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT);
    if (M2C_FIELD(dialogResult, s32 *, DIALOG_OWNER) == actionId) {
        switch (M2C_FIELD(dialogResult, s32 *, DIALOG_SELECTION)) {
        case 0:
            user_pause_menu_entries_release(menuNode);
            if (M2C_FIELD(get_query_state(), u8 *, USER_PAUSE_QUERY_STATE_FLAG) != 0) {
                M2C_FIELD(&g_skirmish_flags, s8 *, SKIRMISH_RESULT_FLAG) = 0;
            }
            get_query_state();
            if (skirmish_result_is_valid() == 0) {
                M2C_FIELD(&g_skirmish_flags, s8 *, SKIRMISH_SKIP_RESULT_FLAG) = 1;
            }
            get_query_state();
            score_screen_menu_init();
            M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT) = 0;
            return;
        case 1:
        default:
            item_menu_rebuild_chain(actionId);
            M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT) = 0;
            return;
        }
    }
}

void user_pause_menu_retry_result_confirm_result(void *menuNode, void *dialogResult) {
    M2C_UNK item_menu_rebuild_chain(s32);
    void user_pause_menu_retry_back_action(void *);
    s32 actionId;
    s32 selection;

    /* Handle the pause menu's retry-result confirmation: only when the dialog's owner
     * id (+32) matches the action token cached at +148 does Cancel (choice 0) clear the
     * token and run the retry back action, while OK (choice 1) rebuilds the item menu
     * chain and clears the token. NOTE (same execution):
     * user_pause_menu_score_screen_confirm_result runs this same owner-check /
     * selection-switch skeleton with the score-screen actions instead. */
    actionId = M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT);
    if (M2C_FIELD(dialogResult, s32 *, DIALOG_OWNER) == actionId) {
        selection = M2C_FIELD(dialogResult, s32 *, DIALOG_SELECTION);
        switch (selection) {
        case 0:
            M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT) = 0;
            user_pause_menu_retry_back_action(menuNode);
            return;
        case 1:
            item_menu_rebuild_chain(actionId);
            M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_INIT_COUNT) = 0;
            return;
        }
    }
}

/* Vtable slot 03 (next-child accessor) of the user pause menu: returns the
 * item-info or score-screen child node linked at USER_PAUSE_NODE_CHILD (+76).
 * Same accessor shape as the other vtable slot-03 child getters. */
s32 user_pause_menu_slot_03(void *menuNode) {
    return M2C_FIELD(menuNode, s32 *, USER_PAUSE_NODE_CHILD);
}

void *item_info_node_init(void *node, s32 item, s32 owner) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_item_info_node_vtable;

    /* Set up a fresh item-info menu node: base-init it, install the item-info node
     * vtable, clear the cached handles at +60..+96, then store the displayed item
     * and its owner. SAME EXECUTION: user_pause_menu_node_init shares the base-init /
     * vtable / zero-fields skeleton but uses a different class, vtable and field set. */
    item_object_base_init(node, ITEM_INFO_NODE_CLASS, ITEM_INFO_NODE_KIND);
    M2C_FIELD(node, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_item_info_node_vtable;
    M2C_FIELD(node, s32 *, 60) = 0;
    M2C_FIELD(node, s32 *, 64) = 0;
    M2C_FIELD(node, s32 *, 68) = 0;
    M2C_FIELD(node, s32 *, 72) = 0;
    M2C_FIELD(node, s32 *, 76) = 0;
    M2C_FIELD(node, s32 *, 80) = 0;
    M2C_FIELD(node, s32 *, 84) = 0;
    M2C_FIELD(node, s32 *, 88) = 0;
    M2C_FIELD(node, s32 *, 92) = 0;
    M2C_FIELD(node, s32 *, 96) = 0;
    M2C_FIELD(node, s32 *, ITEM_INFO_NODE_ITEM) = item;
    M2C_FIELD(node, s32 *, ITEM_INFO_NODE_OWNER) = owner;
    return node;
}

void user_pause_menu_top_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_pause_menu_top_screen_text_path;
    TextBuffer titleText;

    /* Load "UI\\Game\\PauseMenuTopScreen.bin" into a temporary TextBuffer, install it
     * as itemObject's deferred text, then free the temporary. NOTE (same execution):
     * user_pause_menu_slot_06, user_profile_card_slot_06,
     * user_cheat_keyboard_screen_slot_06 and user_score_screen_slot_06 run the
     * identical load/install/free body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_pause_menu_top_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/* Get or create the cached top-screen/achievements menu node for `owner` and link
 * it under `parent`. The node is cached at g_ui_state+88: a fresh one is set
 * up by item_info_node_init (which stores `item`/`owner` into fields 100/104), while a
 * cached one is rebound to those fields and refreshed by user_pause_item_info_refresh + m7().
 * The rest reconciles the three-level next() tree of the node with that of
 * `parent` via menu_tree_compare, detaching leftover tails with menu_tree_link_tail.
 * NOTE: this has the exact same execution as get_or_create_user_pause_menu_node, func_020d75d8 and
 * objectives_menu_node_add (get_or_create_objectives_tab_screen); they differ only in cache slot,
 * allocator arguments and the init/refresh helpers they call. */
extern "C" void **item_info_node_add(s32 item, s32 owner, void **parent) {
    void **effect_alloc(int, M2C_UNK *, int);
    void *item_info_node_init(void *, s32, s32);
    M2C_UNK user_pause_item_info_refresh(void **);
    M2C_UNK menu_tree_compare(void **, void **, int, int);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    extern M2C_UNK data_0214ed08;
    extern M2C_UNK g_ui_state;
    void *otherChild1, *otherChild2, *otherChild3;
    void *newChild1, *newChild2, *newChild3, *newChild4;
    void *menuNode;
    menuNode = M2C_FIELD(&g_ui_state, void **, 88);
    if (!menuNode) {
        menuNode = effect_alloc(108, &data_0214ed08, 53);
        if (menuNode)
            menuNode = item_info_node_init(menuNode, item, owner);
    } else {
        M2C_FIELD(menuNode, s32 *, 104) = owner;
        M2C_FIELD(menuNode, s32 *, 100) = item;
        if (M2C_FIELD(menuNode, s32 *, 28) != 0) {
            user_pause_item_info_refresh((void **)menuNode);
            ((struct C020d5788V *)menuNode)->m7();
        }
    }
    menu_tree_compare(parent, (void **)menuNode, M2C_FIELD(menuNode, u8 *, 16) == 0, 0);
    if (((VtblD6184 *)menuNode)->m3()) {
        if (parent) {
            otherChild1 = ((VtblD6184 *)parent)->m3();
            newChild1 = ((VtblD6184 *)menuNode)->m3();
            menu_tree_compare((void **)otherChild1, (void **)newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblD6184 *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((VtblD6184 *)otherChild1)->m3();
                    newChild2 = ((VtblD6184 *)newChild1)->m3();
                    menu_tree_compare((void **)otherChild2, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblD6184 *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((VtblD6184 *)otherChild2)->m3();
                            newChild3 = ((VtblD6184 *)newChild2)->m3();
                            menu_tree_compare((void **)otherChild3, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblD6184 *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((VtblD6184 *)newChild3)->m3();
                                    menu_tree_link_tail((s32)newChild4, (s32)((VtblD6184 *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((VtblD6184 *)newChild2)->m3();
                            menu_tree_compare((void **)0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblD6184 *)newChild3)->m3()) {
                                menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((VtblD6184 *)newChild1)->m3();
                    menu_tree_compare((void **)0, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblD6184 *)newChild2)->m3()) {
                        newChild3 = ((VtblD6184 *)newChild2)->m3();
                        menu_tree_compare((void **)0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((VtblD6184 *)newChild3)->m3()) {
                            menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((VtblD6184 *)menuNode)->m3();
            menu_tree_compare((void **)0, (void **)newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblD6184 *)newChild1)->m3()) {
                newChild2 = ((VtblD6184 *)newChild1)->m3();
                menu_tree_compare((void **)0, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((VtblD6184 *)newChild2)->m3()) {
                    newChild3 = ((VtblD6184 *)newChild2)->m3();
                    menu_tree_compare((void **)0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((VtblD6184 *)newChild3)->m3()) {
                        menu_tree_link_tail((s32)((VtblD6184 *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return (void **)menuNode;
}
