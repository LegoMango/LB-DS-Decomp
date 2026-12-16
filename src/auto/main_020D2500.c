/* 16 functions from 0x020D2500 to 0x020D33D8 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u32 words[4];
} Key16;

void copy_key_binding_input_flags(u8 *);

#pragma thumb on
#pragma cplusplus on
struct TreeNode {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void *next();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual s32 v12(s32);
};
extern "C" u8 g_ui_state[];
extern "C" M2C_UNK g_user_ui_effect_data;
#pragma cplusplus reset

#pragma thumb on
#pragma cplusplus on
#pragma opt_strength_reduction off
/* Syncs the menu's 155 key-binding flags from g_key_bindings (setting or
 * clearing each input flag via setKeyFlag / clearKeyFlag), then walks the
 * menu tree alongside the selected item, comparing and attaching child nodes.
 * The tree-walk half has the same execution as cheats_menu_rebuild_chain and its twins
 * customize_army_menu_rebuild_chain / achievements_menu_rebuild_chain / menu_tree_refresh_view; this one only adds the
 * flag-sync loop up front. Naming only. */
extern "C" void cheats_menu_sync_key_flags_and_rebuild_chain(s32 arg0) {
    s32 get_ui_manager(void);
    void clearKeyFlag(s32, void *);
    void setKeyFlag(s32, void *);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    int menu_tree_compare(void *, void *, int, int);
    extern Key16 g_key_bindings[];
    extern void *g_item_objects[];
    Key16 key;
    Key16 *keyTable;
    s32 i;
    void *node;
    void *obj;
    s32 cond;
    s32 idx;

    obj = (void *)arg0;
    keyTable = g_key_bindings;
    i = 0;
    do {
        if (((u8 *)obj)[i + 68] != ((u8 *)obj)[i + 223]) {
            key = *keyTable;
            if (((u8 *)obj)[i + 223] != 0)
                setKeyFlag(get_ui_manager(), &key);
            else
                clearKeyFlag(get_ui_manager(), &key);
        }
        i++;
        keyTable++;
    } while (i < 155);
    idx = *(s32 *)((u8 *)obj + 24);
    if (idx < 98) {
        node = g_item_objects[idx];
    } else {
        node = NULL;
    }
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((TreeNode *)obj)->next() == 0) {
        goto tail;
    }
    if (node == NULL) {
        goto nchain;
    }
    node = ((TreeNode *)node)->next();
    obj = ((TreeNode *)obj)->next();
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((TreeNode *)obj)->next() == 0) {
        goto tail;
    }
    if (node == NULL) {
        goto b6c;
    }
    node = ((TreeNode *)node)->next();
    obj = ((TreeNode *)obj)->next();
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((TreeNode *)obj)->next() == 0) {
        goto tail;
    }
    if (node == NULL) {
        goto b2c;
    }
    node = ((TreeNode *)node)->next();
    obj = ((TreeNode *)obj)->next();
    cond = (*(u8 *)((u8 *)obj + 16) == 0) ? 1 : 0;
    menu_tree_compare(obj, node, cond, 1);
    if (((TreeNode *)obj)->next() == 0) {
        goto tail;
    }
    if (node == NULL) {
        goto b1a;
    }
    obj = ((TreeNode *)obj)->next();
    menu_tree_link_reverse(obj, ((TreeNode *)node)->next(), 1);
    goto tail;

b1a:
    obj = ((TreeNode *)obj)->next();
    menu_tree_link_reverse(obj, NULL, 1);
    goto tail;

b2c:
    node = ((TreeNode *)obj)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((TreeNode *)node)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((TreeNode *)node)->next(), NULL, 1);
    goto tail;

b6c:
    node = ((TreeNode *)obj)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((TreeNode *)node)->next() == 0) {
        goto tail;
    }
    node = ((TreeNode *)node)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((TreeNode *)node)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((TreeNode *)node)->next(), NULL, 1);
    goto tail;

nchain:
    node = ((TreeNode *)obj)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((TreeNode *)node)->next() == 0) {
        goto tail;
    }
    node = ((TreeNode *)node)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((TreeNode *)node)->next() == 0) {
        goto tail;
    }
    node = ((TreeNode *)node)->next();
    cond = (*(u8 *)((u8 *)node + 16) == 0) ? 1 : 0;
    menu_tree_compare(node, NULL, cond, 1);
    if (((TreeNode *)node)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((TreeNode *)node)->next(), NULL, 1);

tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma opt_strength_reduction reset
#pragma cplusplus reset
/* Same execution as the original: only mwcc's register allocation differs in
   the loop condition (r0 here where the target uses r1 for the field loads). */
void func_020d27bc(void *arg0) {
    void *get_item_key_binding(); void *get_catalog_object(s32);
    void *user_list_add_sprite_item(s32, void *, M2C_UNK *, s16); s32 user_list_add_text_item(s32, void *, M2C_UNK *, s16);
    M2C_UNK user_list_clear_deep(s32); M2C_UNK user_list_set_selection(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK set_widget_text_id(s32, s32); s32 collection_contains_item(void *, s32, s32); M2C_UNK point2d_init(M2C_UNK *);
    extern void *g_collection_manager; u32 sp4[2]; void *sp0; s16 var_r6; s32 var_r7;
    u8 *temp_r2_2; u8 *temp_r2_3; u8 *temp_r2_4; void *temp_r0; void *temp_r0_2; void *temp_r2;
    copy_key_binding_input_flags(arg0); user_list_clear_deep(M2C_FIELD(arg0, s32 *, 64)); var_r6 = 0; point2d_init(sp4); var_r7 = 0;
    do {
        temp_r0 = get_catalog_object(var_r7);
        if ((*(u8 *)((u8 *)M2C_FIELD(temp_r0, u8 **, 4) + 8) == 2) &&
            (*(u8 *)((u8 *)M2C_FIELD(temp_r0, u8 **, 8) + 92) == 7)) {
            sp0 = get_item_key_binding();
            if (collection_contains_item(g_collection_manager, (s32)temp_r0, 0) == 0) {
                M2C_FIELD(sp4, s16 *, 4) = 16; M2C_FIELD(sp4, s16 *, 6) = 0;
                set_widget_text_id(user_list_add_text_item(M2C_FIELD(arg0, s32 *, 64), temp_r0, sp4, var_r6), M2C_FIELD(M2C_FIELD(temp_r0, void **, 4), u16 *, 6));
            } else {
                M2C_FIELD(sp4, s16 *, 4) = 16; M2C_FIELD(sp4, s16 *, 6) = 0;
                set_widget_text_id(user_list_add_text_item(M2C_FIELD(arg0, s32 *, 64), temp_r0, sp4, var_r6), M2C_FIELD(sp0, u32 *, 8));
                M2C_FIELD(sp4, s16 *, 4) = 0; M2C_FIELD(sp4, s16 *, 6) = 4;
                temp_r0_2 = user_list_add_sprite_item(M2C_FIELD(arg0, s32 *, 64), temp_r0, sp4, var_r6);
                if (M2C_FIELD((arg0 + M2C_FIELD(sp0, u8 *, 0)), u8 *, 223) != 0) {
                    temp_r2 = M2C_FIELD(temp_r0_2, void **, 4);
                    M2C_FIELD(temp_r2, s16 *, 24) = 202; temp_r2_2 = M2C_FIELD(temp_r0_2, u8 **, 4); if (temp_r2_2 != NULL) *temp_r2_2 |= 4;
                } else {
                    temp_r2 = M2C_FIELD(temp_r0_2, void **, 4);
                    M2C_FIELD(temp_r2, s16 *, 24) = 201; temp_r2_3 = M2C_FIELD(temp_r0_2, u8 **, 4); if (temp_r2_3 != NULL) *temp_r2_3 |= 4;
                }
            }
            var_r6++;
        }
        var_r7++;
    } while (var_r7 < 551);
    user_list_set_selection(M2C_FIELD(arg0, s32 *, 64), 0, 0, 0);
    temp_r2_4 = M2C_FIELD(arg0, u8 **, 28); if (temp_r2_4 != NULL) *temp_r2_4 |= 4;
}

void copy_key_binding_input_flags(u8 *screen) {
    u8 get_key_binding_input_flag(s32, s32);
    s32 slot;
    u8 flag;
    /* Seeds both 155-byte key-flag arrays on a key-config/cheats screen from the
     * live input flags: for each binding slot, store the flag at +68 (current)
     * and mirror it to +223 (applied), so the later current-vs-previous check in
     * cheats_menu_sync_key_flags_and_rebuild_chain sees no change on the first pass.
     * NOTE (same execution): no byte-for-byte twin is known; the sync routine's
     * front half compares these arrays but also walks the menu tree. */
    slot = 0;
    do {
        flag = get_key_binding_input_flag((s32)screen, slot);
        screen[slot + CHEATS_KEY_FLAGS_CURRENT] = flag;
        flag = screen[slot + CHEATS_KEY_FLAGS_CURRENT];
        screen[slot + CHEATS_KEY_FLAGS] = flag;
        slot++;
    } while (slot < KEY_BINDING_COUNT);
}

/* Maps a key-config binding slot to the live input-flag byte returned by
 * getInputFlags (gInputFlags).  Slots 0..10 read flags 0..10, slots 13..17 read
 * flags 11..15 and slots 11..12 read flags 16..17; any other slot yields 0.
 * screen is the key-config screen pointer, which this lookup does not use.
 * NOTE (same execution): no byte-for-byte twin is known; this slot->flag remap
 * appears only here. */
u8 get_key_binding_input_flag(s32 menu, s32 slot) {
    u8 *getInputFlags();
    u8 flag;

    /* Live input flag for a key-config binding slot. Slots 0..10 read flags
     * 0..10, slots 13..17 read flags 11..15, slots 11..12 read flags 16..17;
     * every other slot reads 0. copy_key_binding_input_flags stores the result
     * in the screen's current/previous key-flag arrays.
     * NOTE (same execution): no byte-for-byte twin is known; this slot->flag
     * remap only appears here. */
    flag = 0;
    switch (slot) {
    case 0:
        flag = getInputFlags()[0];
        break;
    case 1:
        flag = getInputFlags()[1];
        break;
    case 2:
        flag = getInputFlags()[2];
        break;
    case 3:
        flag = getInputFlags()[3];
        break;
    case 4:
        flag = getInputFlags()[4];
        break;
    case 5:
        flag = getInputFlags()[5];
        break;
    case 6:
        flag = getInputFlags()[6];
        break;
    case 7:
        flag = getInputFlags()[7];
        break;
    case 8:
        flag = getInputFlags()[8];
        break;
    case 9:
        flag = getInputFlags()[9];
        break;
    case 10:
        flag = getInputFlags()[10];
        break;
    case KEY_BINDING_MIDDLE_SLOT_BASE:
        flag = getInputFlags()[INPUT_FLAG_MIDDLE_BASE];
        break;
    case KEY_BINDING_MIDDLE_SLOT_BASE + 1:
        flag = getInputFlags()[INPUT_FLAG_MIDDLE_BASE + 1];
        break;
    case KEY_BINDING_MIDDLE_SLOT_BASE + 2:
        flag = getInputFlags()[INPUT_FLAG_MIDDLE_BASE + 2];
        break;
    case KEY_BINDING_MIDDLE_SLOT_BASE + 3:
        flag = getInputFlags()[INPUT_FLAG_MIDDLE_BASE + 3];
        break;
    case KEY_BINDING_MIDDLE_SLOT_BASE + 4:
        flag = getInputFlags()[INPUT_FLAG_MIDDLE_BASE + 4];
        break;
    case KEY_BINDING_LAST_SLOT_BASE + 1:
        flag = getInputFlags()[INPUT_FLAG_LAST_BASE + 1];
        break;
    case KEY_BINDING_LAST_SLOT_BASE:
        flag = getInputFlags()[INPUT_FLAG_LAST_BASE];
        break;
    }
    return flag;
}

void user_cheats_screen_slot_08(void *screen) {
    /* Set up the cheats screen: run the common hook, walk the screen's USER_TAB_*
     * item list caching the list-widget item (id 566) at +64 and holding the
     * id-567 item for the trailing link, install the button/scroll/toggle-bound
     * callbacks by the info high-nibble kind, then rebuild the cheats item list
     * and activate the widgets. Same execution as user_store_movies_slot_08,
     * user_campaign_briefing_slot_08 and the other *_slot_08 hooks (same
     * walk-and-wire skeleton; ids, destination slots and callbacks differ). */
    void func_020d27bc(void *);
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK cheats_screen_button_callback;
    extern M2C_UNK cheats_screen_toggle_bound_cheat;
    extern M2C_UNK cheats_screen_scroll_callback;
    void *linkItem;
    u32 slotIndex;
    long slotByteOffset;
    u16 itemId;
    u32 itemKind;
    void *slot;
    u8 *itemInfo;

    user_screen_type_slot_08();
    linkItem = NULL;
    slotIndex = 0;
    if (slotIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, CHEATS_SCREEN_SLOT_LIST), u8 *, USER_TAB_ITEM_COUNT)) {
        slotByteOffset = 0;
        do {
            slot = M2C_FIELD(M2C_FIELD(screen, void **, CHEATS_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
            itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                itemId = M2C_FIELD(itemInfo, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                if (itemId == USER_CHEATS_ITEM_LIST_WIDGET) {
                    M2C_FIELD(screen, void **, CHEATS_LIST_WIDGET) = slot;
                } else if (itemId == USER_CHEATS_ITEM_LINK) {
                    linkItem = slot;
                }
                slot = M2C_FIELD(M2C_FIELD(screen, void **, CHEATS_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(M2C_FIELD(itemInfo, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    itemKind = USER_CHEATS_KIND_NONE;
                }
                if (itemKind == USER_CHEATS_KIND_BUTTON) {
                    M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &cheats_screen_button_callback;
                }
                slot = M2C_FIELD(M2C_FIELD(screen, void **, CHEATS_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(M2C_FIELD(itemInfo, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    itemKind = USER_CHEATS_KIND_NONE;
                }
                if (itemKind == USER_CHEATS_KIND_SCROLL) {
                    M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &cheats_screen_scroll_callback;
                }
                slot = M2C_FIELD(M2C_FIELD(screen, void **, CHEATS_SCREEN_SLOT_LIST) + slotByteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(slot, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(M2C_FIELD(itemInfo, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    itemKind = USER_CHEATS_KIND_NONE;
                }
                if (itemKind == USER_CHEATS_KIND_TOGGLE) {
                    M2C_FIELD(slot, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &cheats_screen_toggle_bound_cheat;
                }
            }
            slotIndex++;
            slotByteOffset += 4;
        } while (slotIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, CHEATS_SCREEN_SLOT_LIST), u8 *, USER_TAB_ITEM_COUNT));
    }
    if (linkItem != NULL) {
        scroll_widget_set_linked_list(linkItem, M2C_FIELD(screen, void **, CHEATS_LIST_WIDGET));
    }
    func_020d27bc(screen);
    ui_manager_set_active_widget(screen);
}

/* Node-action callback installed at +56 of the cheats-menu item object: with the
 * gate and modal flags clear, a relink action rebuilds the cheats menu widget chain
 * and reports that it ran.  NOTE (same execution): this gate/flag/action skeleton is
 * byte-identical apart from the relink helper in user_store_maps_node_action,
 * func_020cf1fc, func_020d7dbc and user_store_hints_submenu_handler. */
s32 cheats_menu_node_action(void *node, M2C_UNK menuObj) {
    M2C_UNK cheats_menu_rebuild_chain(M2C_UNK);
    s32 handled;
    u8 flag29;

    handled = 0;
    if ((M2C_FIELD(node, s32 *, STORE_HINTS_NODE_GATE) == 0) && (M2C_FIELD(node, u8 *, STORE_HINTS_NODE_FLAG28) == 0)) {
        flag29 = M2C_FIELD(node, u8 *, STORE_HINTS_NODE_FLAG29);
        if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, STORE_HINTS_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, STORE_HINTS_NODE_ACTION) == STORE_HINTS_ACT_RELINK)) {
            cheats_menu_rebuild_chain(menuObj);
            handled = 1;
        }
    }
    return handled;
}

/* Vtable slot 12 (enter/leave lifecycle hook) of the user-cheats screen: this
 * screen has no activation work of its own, so the hook does nothing and
 * reports success.
 * NOTE (same execution): byte-identical to the other no-op slot-12 stubs
 * user_screen_type_slot_12, user_profile_select_slot_12,
 * user_pause_menu_slot_12, user_score_tab_slot_12, user_units_tab_slot_12,
 * user_stats_screen_slot_12 and user_store_concept_art_top_slot_12 (all
 * `return 1;`); it is the do-nothing form of the activate/deactivate hooks
 * such as user_map_tab_slot_12. */
s32 user_cheats_screen_slot_12(void) {
    return 1;
}

s32 cheats_screen_button_callback(void *widget, M2C_UNK unusedArg, void *menuNode) {
    s32 user_button_widget_handle_input(void);
    s32 cheats_menu_rebuild_chain(s32);
    void cheats_menu_sync_key_flags_and_rebuild_chain(s32);
    s32 handled;
    s32 widgetId;

    /* Handle an activated cheats-screen button: read the clicked item's u16 id
       (+4 -> +2, CHEATS_ID_NONE when there is no info block) and resync the menu
       tree on MENU_ITEM_CMD_SYNC or apply the pending key bindings and rebuild the
       chain on MENU_ITEM_CMD_ACTIVATE. Returns 1 when an action was taken.
       NOTE (same execution): campaign_score_button_callback, skirmish_score_action_callback
       and objectives_button_callback share this button-input / descriptor-id /
       sentinel / dispatch skeleton; only the ids and callees differ. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *desc = M2C_FIELD(widget, u8 **, CHEATS_ENTRY_INFO);
        widgetId = (desc != NULL) ? M2C_FIELD(desc, u16 *, CHEATS_INFO_ID) : CHEATS_ID_NONE;
        if (widgetId == CHEATS_ID_NONE) {
            return 0;
        }
        switch (widgetId) {
        case MENU_ITEM_CMD_SYNC:
            cheats_menu_rebuild_chain((s32)menuNode);
            handled = 1;
            break;
        case MENU_ITEM_CMD_ACTIVATE:
            cheats_menu_sync_key_flags_and_rebuild_chain((s32)menuNode);
            handled = 1;
            break;
        }
    }
    return handled;
}

/* Toggle the cheat bound to the selected cheats-screen entry: read the entry's
 * key binding, flip the matching screen flag, then write the enable/disable tag
 * and dirty bit onto the selected list entry. Same execution as func_020d27bc
 * and func_020d5844, which write the same tags from a catalog scan instead. */
s32 cheats_screen_toggle_bound_cheat(void *menuEntry, M2C_UNK arg1, void *screen) {
    s32 status;
    u32 id, selected;
    void *item, *listWidget, *entries;
    s32 object;
    Key16 key;
    Key16 *binding;
    u8 *flags;
    s32 user_list_widget_handle_input(void);
    s32 collection_contains_item(void *, s32, s32);
    void *get_item_key_binding(s32);
    extern void *g_collection_manager;
    status = user_list_widget_handle_input();
    if (status == 1) {
        item = M2C_FIELD(menuEntry, void **, CHEATS_ENTRY_INFO);
        if (item != 0)
            id = M2C_FIELD(item, u16 *, CHEATS_INFO_ID);
        else
            id = CHEATS_ID_NONE;
        if (id == CHEATS_ID_NONE)
            return 0;
        listWidget = M2C_FIELD(screen, void **, CHEATS_LIST_WIDGET);
        selected = M2C_FIELD(listWidget, u8 *, CHEATS_LIST_SELECTED);
        if (selected == CHEATS_SELECTION_NONE)
            goto noSelection1;
        if (selected >= (u8)M2C_FIELD(listWidget, u32 *, CHEATS_LIST_COUNT))
            goto noSelection1;
        entries = M2C_FIELD(listWidget, void **, CHEATS_LIST_ITEMS);
        item = ((void **)entries)[selected];
        goto haveSelection1;
    noSelection1:
        item = 0;
    haveSelection1:
        object = M2C_FIELD(item, s32 *, ITEM_ENTRY_OBJECT);
        if (collection_contains_item(g_collection_manager, object, 0) != 0) {
            binding = get_item_key_binding(object);
            key = *binding;
            id = *(u8 *)&key;
            flags = (u8 *)screen + CHEATS_KEY_FLAGS;
            flags[id] = flags[id] == 0;
            if (flags[id] != 0) {
                listWidget = M2C_FIELD(screen, void **, CHEATS_LIST_WIDGET);
                selected = M2C_FIELD(listWidget, u8 *, CHEATS_LIST_SELECTED);
                if (selected == CHEATS_SELECTION_NONE)
                    goto noSelection2;
                if (selected >= (u8)M2C_FIELD(listWidget, u32 *, CHEATS_LIST_COUNT))
                    goto noSelection2;
                entries = M2C_FIELD(listWidget, void **, CHEATS_LIST_ITEMS);
                item = ((void **)entries)[selected];
                goto haveSelection2;
            noSelection2:
                item = 0;
            haveSelection2:
                item = M2C_FIELD(M2C_FIELD(item, void **, 16), void **, 4);
                item = M2C_FIELD(item, void **, 0);
                M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, ITEM_SLOT_WIDGET_TAG) = CHEATS_TAG_ENABLE;
                item = M2C_FIELD(item, void **, 4);
                if (item != 0)
                    M2C_FIELD(item, u8 *, 0) |= ENTRY_INFO_DIRTY;
            } else {
                listWidget = M2C_FIELD(screen, void **, CHEATS_LIST_WIDGET);
                selected = M2C_FIELD(listWidget, u8 *, CHEATS_LIST_SELECTED);
                if (selected == CHEATS_SELECTION_NONE)
                    goto noSelection3;
                if (selected >= (u8)M2C_FIELD(listWidget, u32 *, CHEATS_LIST_COUNT))
                    goto noSelection3;
                entries = M2C_FIELD(listWidget, void **, CHEATS_LIST_ITEMS);
                item = ((void **)entries)[selected];
                goto haveSelection3;
            noSelection3:
                item = 0;
            haveSelection3:
                item = M2C_FIELD(M2C_FIELD(item, void **, 16), void **, 4);
                item = M2C_FIELD(item, void **, 0);
                M2C_FIELD(M2C_FIELD(item, void **, 4), u16 *, ITEM_SLOT_WIDGET_TAG) = CHEATS_TAG_DISABLE;
                item = M2C_FIELD(item, void **, 4);
                if (item != 0)
                    M2C_FIELD(item, u8 *, 0) |= ENTRY_INFO_DIRTY;
            }
        }
    }
    return status != 0;
}

/* Cheats-screen scroll-item callback: forward the event to the scroll widget and
 * report it handled for any non-zero input result, except an activation on an
 * item whose info descriptor is missing or carries the invalid id.
 * NOTE (same execution): objectives_scroll_callback and
 * objectives_list_input_callback share this input-result / info-id / sentinel
 * skeleton; only the input helper they call differs. */
s32 cheats_screen_scroll_callback(void *slot) {
    s32 scroll_widget_handle_input();
    s32 inputResult;
    u16 itemId;
    void *itemInfo;

    inputResult = scroll_widget_handle_input();
    if (inputResult == UI_BTN_RESULT_ACTIVATE) {
        itemInfo = M2C_FIELD(slot, void **, USER_TAB_ITEM_INFO);
        if (itemInfo != NULL) {
            itemId = M2C_FIELD(itemInfo, u16 *, USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

/* Construct the user-store tab screen cached at g_ui_state +72: register the menu
 * node, install the slot-builder table and dynamic widgets/lists, seed six default
 * word fields and the user-list entries, then load the title text.  Same execution
 * (identical init skeleton) as init_slot_64_screen, which differs only in slot id,
 * tables, widget offsets and title path. */
void *init_slot_72_screen(void *screen) {
    M2C_UNK palette_ref_block_init(void *, M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(void *, M2C_UNK *);
    M2C_UNK user_list_entry_init(void *);
    void pair_vec_init(void *, M2C_UNK);
    M2C_UNK magic_ref_list_init(void *, M2C_UNK);
    void text_load_from_string(void *, void *);
    void text_free(void *);
    M2C_UNK cxx_construct_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *), M2C_UNK *);
    extern M2C_UNK g_slot_72_tab_slots, data_0214ea38, user_list_entry_destroy;
    M2C_UNK titleText[3];
    s32 i;
    void *slotPtr;
    item_object_base_init(screen, 82, 0);
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_slot_72_tab_slots;
    palette_ref_block_init(screen + 60, 0);
    M2C_FIELD(screen, s32 *, 72) = 0;
    M2C_FIELD(screen, s32 *, 76) = 0;
    pair_vec_init(screen + 80, 1);
    M2C_FIELD(screen, s32 *, 128) = 0;
    magic_ref_list_init(screen + 132, 1);
    magic_ref_list_init(screen + 156, 1);
    user_list_entry_init(screen + 180);
    cxx_construct_array(screen + 228, 9, 48, user_list_entry_init, &user_list_entry_destroy);
    user_list_entry_init(screen + 660);
    user_list_entry_init(screen + 708);
    user_list_entry_init(screen + 756);
    user_list_entry_init(screen + 804);
    user_list_entry_init(screen + 852);
    M2C_FIELD(screen, s8 *, 908) = 1;
    M2C_FIELD(screen, s32 *, 912) = 0;
    M2C_FIELD(screen, s32 *, 916) = 0;
    i = 0;
    slotPtr = screen;
    do {
        M2C_FIELD(slotPtr, s32 *, 104) = USER_TAB_DEFAULT_WORD;
        i++;
        slotPtr += 4;
    } while (i < USER_TAB_DEFAULT_COUNT);
    M2C_FIELD(screen, s8 *, 182) = 1;
    M2C_FIELD(screen, s8 *, 806) = 1;
    M2C_FIELD(screen, s8 *, 854) = 1;
    M2C_FIELD(screen, s8 *, 710) = 1;
    M2C_FIELD(screen, s8 *, 758) = 1;
    M2C_FIELD(screen, s8 *, 662) = 1;
    text_load_from_string(titleText, &data_0214ea38);
    item_object_install_text(screen, titleText);
    text_free(titleText);
    return screen;
}

/* Destroy vtable slot 00 of the user-info tab screen: restore the tab slot table,
 * release the palette and destroy all owned widgets, lists and vectors, then reset
 * the item-object base. NOTE (same execution): the teardown walk is shared with
 * user_info_tab_slot_01 -- slot_00 is the same destroy path without its final
 * effect_free; user_build_tab_slot_00/_01 use the same split at their own offsets. */
void *user_info_tab_slot_00(void *screen) {
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_entry_destroy(void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    M2C_UNK magic_ref_list_destroy(void *);
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *));
    extern M2C_UNK g_slot_72_tab_slots;
    M2C_FIELD(screen, M2C_UNK **, USER_INFO_TAB_VTABLE) = &g_slot_72_tab_slots;
    if (M2C_FIELD(screen, s32 *, USER_INFO_TAB_PALETTE_DIRTY) != 0) {
        palette_cycle_release((u8 *)screen + USER_INFO_TAB_PALETTE);
        palette_ref_set((u8 *)screen + USER_INFO_TAB_PALETTE, 0);
    }
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_E);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_D);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_C);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_B);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_A);
    cxx_destroy_array((u8 *)screen + USER_TAB_STRIP_ROWS, USER_TAB_STRIP_ICON_COUNT, USER_TAB_STRIP_STRIDE, user_list_entry_destroy);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_STRIP_WIDGET);
    magic_ref_list_destroy((u8 *)screen + USER_TAB_MAGIC_LIST_B);
    magic_ref_list_destroy((u8 *)screen + USER_TAB_MAGIC_LIST_A);
    array_entity_ref_slot_00((u8 *)screen + USER_TAB_ENTITY_LIST);
    palette_ref_drop((u8 *)screen + USER_INFO_TAB_PALETTE);
    item_object_base_cleanup(screen);
    return screen;
}

/* Destroy-and-free vtable slot 01 of the user-info tab screen: restore the tab
 * slot table, release the palette and all owned widgets, lists and vectors, then
 * free the screen object.  NOTE (same execution): every teardown call is shared
 * with user_info_tab_slot_00 -- slot_01 differs only by the final effect_free;
 * user_build_tab_slot_00/_01 use the same slot split at their own offsets. */
void *user_info_tab_slot_01(void *screen) {
    s32 palette_ref_drop(void *);
    s32 palette_ref_set(void *, s32);
    s32 palette_cycle_release(void *);
    void effect_free(void *);
    s32 item_object_base_cleanup(void *);
    s32 user_list_entry_destroy(void *);
    s32 array_entity_ref_slot_00(void *);
    s32 magic_ref_list_destroy(void *);
    s32 cxx_destroy_array(void *, s32, s32, s32 (*)(void *));
    extern M2C_UNK g_slot_72_tab_slots;
    M2C_FIELD(screen, M2C_UNK **, USER_INFO_TAB_VTABLE) = &g_slot_72_tab_slots;
    if (M2C_FIELD(screen, s32 *, USER_INFO_TAB_PALETTE_DIRTY) != 0) {
        palette_cycle_release((u8 *)screen + USER_INFO_TAB_PALETTE);
        palette_ref_set((u8 *)screen + USER_INFO_TAB_PALETTE, 0);
    }
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_E);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_D);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_C);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_B);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_LIST_A);
    cxx_destroy_array((u8 *)screen + USER_TAB_STRIP_ROWS, USER_TAB_STRIP_ICON_COUNT, USER_TAB_STRIP_STRIDE, user_list_entry_destroy);
    user_list_entry_destroy((u8 *)screen + USER_INFO_TAB_STRIP_WIDGET);
    magic_ref_list_destroy((u8 *)screen + USER_TAB_MAGIC_LIST_B);
    magic_ref_list_destroy((u8 *)screen + USER_TAB_MAGIC_LIST_A);
    array_entity_ref_slot_00((u8 *)screen + USER_TAB_ENTITY_LIST);
    palette_ref_drop((u8 *)screen + USER_INFO_TAB_PALETTE);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma cplusplus on
extern "C" void *get_or_create_slot_72_screen(void *parent) {
    /* Get or create the menu screen cached in the UI state block at slot +72:
     * allocate and set it up with init_slot_72_screen when absent, then reconcile
     * parent's next() chain with the screen's down to three levels, emitting
     * menu-tree comparisons and detaching leftover tails. Same execution as
     * get_or_create_slot_64_screen, get_or_create_slot_76_screen,
     * get_or_create_world_view_top_screen, get_or_create_item10_screen,
     * get_or_create_multiplayer_menu_screen, get_or_create_item19_screen,
     * get_or_create_units_tab_screen, func_020d7fbc and get_or_create_single_player_menu_screen; only the cached slot,
     * effect type and initializer differ. */
    void *effect_alloc(int, void *, int);
    void *init_slot_72_screen(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(void **)(g_ui_state + 72);
    if (!screen) {
        screen = effect_alloc(920, &g_user_ui_effect_data, 81);
        if (screen)
            screen = init_slot_72_screen(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((TreeNode *)screen)->next()) {
        if (parent) {
            src_child = ((TreeNode *)parent)->next();
            child = ((TreeNode *)screen)->next();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((TreeNode *)child)->next()) {
                if (src_child) {
                    src_grandchild = ((TreeNode *)src_child)->next();
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        if (src_grandchild) {
                            src_leaf = ((TreeNode *)src_grandchild)->next();
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((TreeNode *)leaf)->next()) {
                                if (src_leaf) {
                                    leaf_child = ((TreeNode *)leaf)->next();
                                    menu_tree_link_tail(leaf_child, ((TreeNode *)src_leaf)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((TreeNode *)leaf)->next())
                                menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                        }
                    }
                } else {
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        leaf = ((TreeNode *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((TreeNode *)leaf)->next())
                            menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                    }
                }
            }
        } else {
            child = ((TreeNode *)screen)->next();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((TreeNode *)child)->next()) {
                grandchild = ((TreeNode *)child)->next();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((TreeNode *)grandchild)->next()) {
                    leaf = ((TreeNode *)grandchild)->next();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)leaf)->next())
                        menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus reset

/* Fills the user-info tab's nine 48-byte strip rows with three 8x8 sprite
 * effects each. Each icon is allocated and placed on the row's embedded list
 * widget with its x stepping by 8; then the row widget's highlight-end position
 * is set from its USER_TAB_STRIP_LIST entry (y shifted by 24) and the widget is
 * refreshed. NOTE (same execution): no other function builds this strip layout;
 * the inner allocate/place/link block follows the same pattern as
 * user_list_add_text_item / user_list_add_sprite_item / user_list_attach_effect, which also
 * attach an effect with widget_attach_effect. */
void user_info_tab_build_strip_icons(s32 screen) {
    void init_byte_board_pos(void *, s32, s32);
    void make_board_pos(void *, s32, s32);
    void *effect_alloc(s32, void *, s32);
    void *sprite_effect_init(void *);
    s32 widget_attach_effect(void *rowWidget, void *effect, s32 value, s32 flag);
    void user_list_widget_set_highlight_end(void *widget, void *position);
    void user_list_set_disabled(void *widget);
    extern M2C_UNK g_user_ui_effect_data;
    s32 row;
    s32 rowBase;
    s32 iconIndex;
    void *rowWidget;
    void *iconEffect;
    void *newEffect;
    struct {
        struct {
            M2C_UNK *vptr;
            s16 x;
            s16 y;
        } highlightPos;
        struct {
            M2C_UNK *vptr;
            u8 x;
            u8 y;
        } iconOffset;
    } scratch;

    row = 0;
    rowBase = screen;
    rowWidget = rowBase + USER_TAB_STRIP_ROWS;
    for (; row < USER_TAB_STRIP_ICON_COUNT; row++) {
        M2C_FIELD(rowBase, u8 *, USER_TAB_STRIP_ICON_FLAG) = 1;
        init_byte_board_pos(&scratch.iconOffset, 0, 0);
        for (iconIndex = 0; iconIndex < USER_TAB_STRIP_ICONS_PER_ROW; iconIndex++) {
            newEffect = effect_alloc(USER_LIST_SPRITE_EFFECT_SIZE, &g_user_ui_effect_data, 99);
            iconEffect = newEffect;
            if (iconEffect != 0) {
                iconEffect = sprite_effect_init(newEffect);
            }
            M2C_FIELD(M2C_FIELD(iconEffect, void **, 4), s16 *, USER_LIST_WIDGET_LEFT) = M2C_FIELD(&scratch, u8 *, 12);
            M2C_FIELD(M2C_FIELD(iconEffect, void **, 4), s16 *, USER_LIST_WIDGET_TOP) = M2C_FIELD(&scratch, u8 *, 13);
            M2C_FIELD(M2C_FIELD(iconEffect, void **, 4), s16 *, USER_LIST_WIDGET_RIGHT) = (u8)(M2C_FIELD(M2C_FIELD(iconEffect, void **, 4), s16 *, USER_LIST_WIDGET_LEFT) + USER_TAB_STRIP_ICON_STEP);
            M2C_FIELD(M2C_FIELD(iconEffect, void **, 4), s16 *, USER_LIST_WIDGET_BOTTOM) = (u8)(M2C_FIELD(M2C_FIELD(iconEffect, void **, 4), s16 *, USER_LIST_WIDGET_TOP) + USER_TAB_STRIP_ICON_STEP);
            widget_attach_effect(rowWidget, iconEffect, 0, 1);
            M2C_FIELD(&scratch, u8 *, 12) = M2C_FIELD(&scratch, u8 *, 12) + USER_TAB_STRIP_ICON_STEP;
        }
        {
            void *anchor = M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_STRIP_LIST), void **, (u8)row * 4), void **, 0), void **, 4);
            make_board_pos(&scratch.highlightPos, M2C_FIELD(anchor, s16 *, 6), M2C_FIELD(anchor, s16 *, 4));
        }
        M2C_FIELD(&scratch, s16 *, 6) = M2C_FIELD(&scratch, s16 *, 6) + USER_TAB_STRIP_HIGHLIGHT_Y;
        user_list_widget_set_highlight_end(rowWidget, &scratch.highlightPos);
        user_list_set_disabled(rowWidget);
        rowWidget += USER_TAB_STRIP_STRIDE;
        rowBase += USER_TAB_STRIP_STRIDE;
    }
}

typedef struct {
    u8 b0 : 1;
    u8 pad1 : 4;
    u8 b5 : 1;
    u8 pad2 : 2;
} FlagObj;

extern u8 selected_positions[24];
#pragma cplusplus on
extern "C" {
s32 get_selected_unit(void *);
void user_info_tab_refresh(void *, s32);
void func_020d4258(void *);
void pair_vec_init(void *, s32);
void entity_ref_list_clear(void *);
s32 pair_vec_index_of(void *, void *);
void pair_vec_push(void *, Vec2b);
void pair_vec_take(void *, void *, s32);
void magic_ref_list_clear(void *);
s32 array_entity_ref_slot_00(void *);
void user_tab_refresh_selection(void *);
}
/* Refresh the user tab's selected-unit display from the global board selection.
 * Builds a pair vector of the selected map tiles, then takes one of three paths:
 * none -> clear the tab's highlight flags; one -> show that unit's detail;
 * many -> rebuild the tab's unit/position list up to nine entries and redraw
 * the group. The set_zero and outer_set_zero flag-clear blocks have the same
 * execution, and the vector build / 0-1-many dispatch mirrors the front half of
 * world_view_top_apply_selection_dir_effect (main_020DFA34.c). */
extern "C" void user_tab_refresh_selection(void *screen) {
    struct {
        Vec2b fillPos;
        Vec2b removedPos;
        Vec2b matchedPos;
        u16 pad;
        u8 pairs[24];
    } stack;
    int i;
    int vecIndex;

    if (*(s32 *)((u8 *)&selected_positions + SELECTED_POS_COUNT) > 0) {
        pair_vec_init(stack.pairs, 1);
        for (i = 0; i < *(s32 *)((u8 *)&selected_positions + SELECTED_POS_COUNT); i++) {
            if (get_selected_unit(*(u8 **)((u8 *)&selected_positions + SELECTED_POS_LIST) + i * 2)) {
                pair_vec_push(stack.pairs, *(Vec2b *)(*(u8 **)((u8 *)&selected_positions + SELECTED_POS_LIST) + i * 2));
            }
        }
        if (*(s32 *)(stack.pairs + PAIR_VEC_COUNT) == 0) {
            magic_ref_list_clear((u8 *)screen + USER_TAB_MAGIC_LIST_A);
            magic_ref_list_clear((u8 *)screen + USER_TAB_MAGIC_LIST_B);
            *(s32 *)((u8 *)screen + USER_TAB_GROUP1_COUNT) = 0;
            if (*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ) == NULL)
                goto set_zero;
            if ((*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ))->b0 == 0 || ((TreeNode *)screen)->v12(0) != 0) {
                (*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ))->b0 = 0;
                (*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ))->b5 = 1;
            set_zero:
                *(u8 *)((u8 *)screen + USER_TAB_STATE_A) = 0;
                *(u8 *)((u8 *)screen + USER_TAB_STATE_B) = 0;
            }
        } else if (*(s32 *)(stack.pairs + PAIR_VEC_COUNT) == 1) {
            entity_ref_list_clear((u8 *)screen + USER_TAB_ENTITY_LIST);
            magic_ref_list_clear((u8 *)screen + USER_TAB_MAGIC_LIST_A);
            magic_ref_list_clear((u8 *)screen + USER_TAB_MAGIC_LIST_B);
            *(s32 *)((u8 *)screen + USER_TAB_GROUP1_COUNT) = 0;
            pair_vec_push((u8 *)screen + USER_TAB_ENTITY_LIST, **(Vec2b **)(stack.pairs + PAIR_VEC_LIST));
            user_info_tab_refresh(screen, get_selected_unit(*(void **)(stack.pairs + PAIR_VEC_LIST)));
        } else {
            magic_ref_list_clear((u8 *)screen + USER_TAB_MAGIC_LIST_A);
            magic_ref_list_clear((u8 *)screen + USER_TAB_MAGIC_LIST_B);
            *(s32 *)((u8 *)screen + USER_TAB_GROUP1_COUNT) = 0;
            if (*(u8 *)((u8 *)screen + USER_TAB_BUILT_FLAG) != 0) {
                entity_ref_list_clear((u8 *)screen + USER_TAB_ENTITY_LIST);
                *(u8 *)((u8 *)screen + USER_TAB_BUILT_FLAG) = 0;
            }
            for (i = 0; i < *(s32 *)((u8 *)screen + USER_TAB_SELECTED_COUNT); i++) {
                int hasUnit = get_selected_unit(*(u8 **)((u8 *)screen + USER_TAB_QUERIED_POS) + (i << 1));
                vecIndex = -1;
                if (hasUnit) {
                    vecIndex = pair_vec_index_of(stack.pairs, *(u8 **)((u8 *)screen + USER_TAB_QUERIED_POS) + (i << 1));
                }
                if (vecIndex != -1) {
                    pair_vec_take(&stack.matchedPos, stack.pairs, vecIndex);
                } else {
                    pair_vec_take(&stack.removedPos, (u8 *)screen + USER_TAB_ENTITY_LIST, i);
                    i--;
                }
            }
            while (*(s32 *)((u8 *)screen + USER_TAB_SELECTED_COUNT) < 9 && *(s32 *)(stack.pairs + PAIR_VEC_COUNT) > 0) {
                pair_vec_take(&stack.fillPos, stack.pairs, 0);
                pair_vec_push((u8 *)screen + USER_TAB_ENTITY_LIST, stack.fillPos);
            }
            func_020d4258(screen);
        }
        array_entity_ref_slot_00(stack.pairs);
    } else {
        if (*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ) == NULL)
            goto outer_set_zero;
        if ((*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ))->b0 == 0 || ((TreeNode *)screen)->v12(0) != 0) {
            (*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ))->b0 = 0;
            (*(FlagObj **)((u8 *)screen + USER_TAB_FLAGS_OBJ))->b5 = 1;
        outer_set_zero:
            *(u8 *)((u8 *)screen + USER_TAB_STATE_A) = 0;
            *(u8 *)((u8 *)screen + USER_TAB_STATE_B) = 0;
        }
    }
}
