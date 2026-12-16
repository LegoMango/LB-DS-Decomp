/* 18 functions from 0x020C0094 to 0x020C1088 (main), found by ds-decomp. */
#include "common.h"

/* Typed view of the byte at offset 80 of the menu-item state. */
struct ByteAt0x50Item {
    u8 pad[80];
    u8 byte;
};

#pragma cplusplus on
/* Vtable of a menu-tree node: slot m3 returns the node's next child/sibling. */
struct VtblAeca4 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

s32 get_hud_context(void);
void hud_set_effect_state_for_ui_state(s32, s32);
void menu_tree_link_reverse(void *, void *, s32);
void menu_tree_compare(void *, void *, s32, s32);
extern void *g_item_objects[];
extern void *data_0214d20c;

#pragma thumb on

void *user_opponent_setup_slot_01(void *node) {
    M2C_UNK effect_free(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK g_opponent_setup_menu_node_vtable;
    /* Deleting destructor (vtable slot 1) of the opponent-setup menu node: reinstall its
       vtable, deep-clear the icon list widget at OPP_SETUP_WIDGET_524, run the shared
       item-object teardown, then free the node. SAME EXECUTION: byte-identical with
       user_store_maps_slot_01, user_store_hints_slot_01 and user_store_concept_art_slot_01
       (same statement sequence with different vtables and list offsets); slot_00 is the
       same teardown without the final effect_free. */
    M2C_FIELD(node, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_opponent_setup_menu_node_vtable;
    user_list_clear_deep(M2C_FIELD(node, s32 *, OPP_SETUP_WIDGET_524));
    item_object_base_cleanup(node);
    effect_free(node);
    return node;
}

void user_opponent_setup_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_opponent_setup_text_path;
    TextBuffer titleText;

    /* Install the opponent-setup screen's title text on an item object: load the
     * string at g_opponent_setup_text_path into a temporary TextBuffer, hand it to
     * the object's deferred text widget, then free the temporary.  Same execution
     * as user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06 and
     * install_default_ui_text_on_widget (load text / install / free). */
    text_load_from_string((M2C_UNK *)&titleText, &g_opponent_setup_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
extern "C" void *customize_army_menu_item_create(void *itemDef, void *parent) {
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, s32);
    void *customize_army_menu_item_init(void *);
    void *get_or_create_item59_screen(s32);
    void install_default_ui_text_on_widget(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    void ui_screen_stage_pending_name(void *, void *, s32);
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *newNode, *itemDefSaved;
    /* Create a customize-army menu item node and link it under `parent`.
       itemDef carries the item's text (+28) and callback value (+352) and is stored on the node (+112).
       The unrolled 3-level tree walk below has the same execution as get_or_create_item28_screen, menu_clone_node_chain,
       equipment_menu_create, get_or_create_item59_screen, menu_tree_link_tail, menu_tree_link_reverse, build_achievements_menu and func_020e1fa0. */
    itemDefSaved = itemDef;
    newNode = get_item_object(45);
    if (!newNode) {
        newNode = effect_alloc(124, &data_0214d20c, 79);
        if (newNode)
            newNode = customize_army_menu_item_init(newNode);
    } else {
        M2C_FIELD(newNode, void **, 60) = get_or_create_item59_screen(0);
        install_default_ui_text_on_widget(newNode);
    }
    M2C_FIELD(newNode, void **, 112) = itemDefSaved;
    menu_tree_compare(parent, newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((VtblAeca4 *)newNode)->m3()) {
        if (parent) {
            src1 = ((VtblAeca4 *)parent)->m3();
            dst1 = ((VtblAeca4 *)newNode)->m3();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((VtblAeca4 *)dst1)->m3()) {
                if (src1) {
                    src2 = ((VtblAeca4 *)src1)->m3();
                    dst2 = ((VtblAeca4 *)dst1)->m3();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((VtblAeca4 *)dst2)->m3()) {
                        if (src2) {
                            src3 = ((VtblAeca4 *)src2)->m3();
                            dst3 = ((VtblAeca4 *)dst2)->m3();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((VtblAeca4 *)dst3)->m3()) {
                                if (src3) {
                                    dst4 = ((VtblAeca4 *)dst3)->m3();
                                    menu_tree_link_tail(dst4, ((VtblAeca4 *)src3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblAeca4 *)dst3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((VtblAeca4 *)dst2)->m3();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((VtblAeca4 *)dst3)->m3()) {
                                menu_tree_link_tail(((VtblAeca4 *)dst3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((VtblAeca4 *)dst1)->m3();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((VtblAeca4 *)dst2)->m3()) {
                        dst3 = ((VtblAeca4 *)dst2)->m3();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((VtblAeca4 *)dst3)->m3()) {
                            menu_tree_link_tail(((VtblAeca4 *)dst3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((VtblAeca4 *)newNode)->m3();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((VtblAeca4 *)dst1)->m3()) {
                dst2 = ((VtblAeca4 *)dst1)->m3();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((VtblAeca4 *)dst2)->m3()) {
                    dst3 = ((VtblAeca4 *)dst2)->m3();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((VtblAeca4 *)dst3)->m3()) {
                        menu_tree_link_tail(((VtblAeca4 *)dst3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    if (itemDefSaved) {
        ui_screen_stage_pending_name(M2C_FIELD(newNode, void **, 60), (u8 *)itemDefSaved + 28, M2C_FIELD(itemDefSaved, s32 *, 352));
    }
    return newNode;
#pragma cplusplus off
}
/*
 * Resolve the opponent-setup screen's selected faction preset index (the 56-based,
 * modulo-6 value in the info block of the widget at OPP_SETUP_WIDGET_252) to the
 * matching faction blueprint-list id 124..129, defaulting to the first group for
 * any other index. NOTE (distinct execution): get_profile_game_group_id yields the
 * same six ids but classifies a full profile-card game id, not the preset index;
 * no byte-identical twin of this direct six-way lookup is known.
 */
u32 opponent_setup_faction_blueprint_id(void *screen) {
    void *info;

    info = *(void **)((u8 *)screen + OPP_SETUP_WIDGET_252);
    info = *(void **)((u8 *)info + OPP_SETUP_WIDGET_INFO);
    switch (*(u16 *)((u8 *)info + OPP_SETUP_INFO_PRESET_INDEX)) {
    case OPP_SETUP_PRESET_INDEX_FIRST:
        return PROFILE_GAME_GROUP_CASTLE_A;
    case OPP_SETUP_PRESET_INDEX_FIRST + 1:
        return PROFILE_GAME_GROUP_CASTLE_B;
    case OPP_SETUP_PRESET_INDEX_FIRST + 2:
        return PROFILE_GAME_GROUP_PIRATE_A;
    case OPP_SETUP_PRESET_INDEX_FIRST + 3:
        return PROFILE_GAME_GROUP_PIRATE_B;
    case OPP_SETUP_PRESET_INDEX_FIRST + 4:
        return PROFILE_GAME_GROUP_MARS_A;
    case OPP_SETUP_PRESET_INDEX_FIRST + 5:
        return PROFILE_GAME_GROUP_MARS_B;
    default:
        return PROFILE_GAME_GROUP_CASTLE_A;
    }
}

void install_default_ui_text_on_widget(void *owner) {
    u8 *get_default_ui_text(void);
    M2C_UNK set_widget_text_object(s32 widget, M2C_UNK *text);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    TextBuffer defaultText;

    /* Load the shared default UI text into a temporary TextBuffer, install it on the
     * owner's cached text widget (+108) and mark it ready (+118).  The temporary
     * load/install/free sequence has the same execution as user_opponent_setup_slot_06
     * and init_user_wi_fi_screen; no byte-identical twin of the whole function is known. */
    text_load_from_string((M2C_UNK *)&defaultText, (M2C_UNK *)get_default_ui_text());
    set_widget_text_object(M2C_FIELD(owner, s32 *, CUSTOMIZE_ARMY_ITEM_TEXT_WIDGET), (M2C_UNK *)&defaultText);
    text_free((M2C_UNK *)&defaultText);
    M2C_FIELD(owner, s8 *, CUSTOMIZE_ARMY_ITEM_READY) = 1;
}

void opponent_setup_init_army_blueprint_list(void *screen, void *list) {
    s32 user_list_add_text_item(void *, u32, s32, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag();
    M2C_UNK set_widget_text_id(s32, s32);
    extern s32 g_army_blueprint_menu_entries[];
    u32 entryIndex;
    s32 *entry;

    /* Clear an opponent-setup menu list, add the six fixed army-blueprint rows with
     * their labels from g_army_blueprint_menu_entries, select row 0, enable index
     * wrapping on the embedded widget and clear the selection flag. SAME EXECUTION:
     * byte-identical with func_020c4814 (user_skirmish_faction_select_slot_08). */
    user_list_clear_deep((s32)list);
    entryIndex = 0;
    entry = g_army_blueprint_menu_entries;
    do {
        if (entryIndex < ARMY_BLUEPRINT_FIXED_ENTRIES) {
            set_widget_text_id(user_list_add_text_item(list, entryIndex, 0, -1), *entry);
        }
        entryIndex += 1;
        entry += ARMY_BLUEPRINT_ENTRY_STRIDE / 4;
    } while (entryIndex < ARMY_BLUEPRINT_ENTRY_COUNT);
    user_list_set_selection(list, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
    user_list_set_selection_flag(list, 0);
}

/* Fill an opponent-setup faction icon list with six sprite rows (sprite ids 98..103),
 * marking each row's widget dirty, then select row 0, enable index wrap on the
 * embedded widget and raise the selection flag. `screen` is passed by the caller
 * but unused here. The six-sprite fill has the same execution as
 * client_lobby_init_icon_list and func_020c4864; only the wrap-index value differs. */
void opponent_setup_init_icon_list(void *screen, void *list) {
    void *user_list_add_sprite_item(void *, u32, s32, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *);
    u32 index;
    void *sprite;
    void *widget;

    index = 0;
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
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
    user_list_set_selection_flag(list);
}

#pragma cplusplus on
extern "C" s32 customize_army_menu_rebuild_chain(s32 menuObj) {
    /* Rebuild a customize-army menu node's widget chain from the cached item
       object in g_item_objects at this view's item index, reconciling up to four
       levels of next() links (menu_tree_compare / menu_tree_link_reverse) before updating
       the menu sound state. The three-level reconciliation has the same execution
       as achievements_menu_rebuild_chain, menu_tree_refresh_view,
       item_menu_rebuild_chain, score_menu_rebuild_chain, cheats_menu_rebuild_chain,
       user_create_new_profile_menu_rebuild_chain, multiplayer_menu_rebuild_chain, equipment_menu_rebuild_chain,
       menu_tree_link_chain and user_store_link_menu_chain. */
    void *itemNode;
    void *menuNode;
    s32 expanded;
    s32 itemIndex;

    menuNode = (void *)menuObj;
    itemIndex = *(s32 *)((u8 *)menuNode + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        itemNode = g_item_objects[itemIndex];
    } else {
        itemNode = NULL;
    }
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblAeca4 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach3;
    }
    itemNode = ((VtblAeca4 *)itemNode)->m3();
    menuNode = ((VtblAeca4 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblAeca4 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach2;
    }
    itemNode = ((VtblAeca4 *)itemNode)->m3();
    menuNode = ((VtblAeca4 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblAeca4 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach1;
    }
    itemNode = ((VtblAeca4 *)itemNode)->m3();
    menuNode = ((VtblAeca4 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblAeca4 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach0;
    }
    menuNode = ((VtblAeca4 *)menuNode)->m3();
    menu_tree_link_reverse(menuNode, ((VtblAeca4 *)itemNode)->m3(), 1);
    goto done;

detach0:
    menuNode = ((VtblAeca4 *)menuNode)->m3();
    menu_tree_link_reverse(menuNode, NULL, 1);
    goto done;

detach1:
    itemNode = ((VtblAeca4 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblAeca4 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);
    goto done;

detach2:
    itemNode = ((VtblAeca4 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblAeca4 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblAeca4 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblAeca4 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);
    goto done;

detach3:
    itemNode = ((VtblAeca4 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblAeca4 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblAeca4 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblAeca4 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblAeca4 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblAeca4 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblAeca4 *)itemNode)->m3(), NULL, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

s32 customize_army_faction_item_event_handler(void *event, M2C_UNK menu) {
    M2C_UNK customize_army_menu_rebuild_chain(M2C_UNK);
    M2C_UNK customize_army_show_faction_blueprint(M2C_UNK);
    s32 handled;
    s32 relinkChain;
    s32 flagsClear;
    s32 flagsABClear;
    s32 flagAClear;
    u8 flagBRead;

    /* Handle activation of the customize-army faction item: for a plain input event with
       all three flag bytes clear, rebuild the menu node chain on a relink press or load the
       saved custom faction blueprint and open its info window on a confirm press.
       NOTE (same execution): this gating is byte-for-byte identical to menu_item_event_handler,
       customize_army_item_activation_handler and user_create_new_profile_node_action_dispatch;
       only the action helpers differ. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, USER_EVENT_STATE) == 0) {
        relinkChain = 0;
        flagsClear = 0;
        flagsABClear = 0;
        if (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) {
            flagAClear = 1;
        } else {
            flagAClear = 0;
        }
        if ((flagAClear != 0) && (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) == 0)) {
            flagsABClear = 1;
        }
        if ((flagsABClear != 0) && ((M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0))) {
            flagsClear = 1;
        }
        if ((flagsClear != 0) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_RELINK)) {
            relinkChain = 1;
        }
        if (relinkChain != 0) {
            customize_army_menu_rebuild_chain(menu);
            handled = 1;
        } else if (flagAClear != 0) {
            flagBRead = M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B);
            if ((flagBRead == 0) && ((flagBRead != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_CONFIRM)) {
                customize_army_show_faction_blueprint(menu);
                handled = 1;
            }
        }
    }
    return handled;
}

/* Populate the opponent-setup menu screen (slot 8) from the shared menu-item
 * list: dispatch each item by id into the screen's action slots, install a
 * per-item activation handler by kind, then wire up the final action rows.
 * Same menu walk as user_host_lobby_slot_08, user_campaign_setup_slot_08 and
 * user_client_lobby_slot_08 (identical loop/structure; only the handled ids,
 * screen offsets and handler functions differ). */
void user_opponent_setup_slot_08(void *screen) {
    void user_screen_type_slot_08(void), install_default_ui_text_on_widget(void *), ui_manager_set_active_widget(void *);
    s32 user_list_set_selection(void *, s32, s32, s32);
    void user_list_install_selection_widget(void *, void *, s32), scroll_widget_set_linked_list(void *, void *);
    extern s32 func_020c0a5c(void *), opponent_setup_scroll_item_callback(void *, s32, void *), user_opponent_setup_item_callback(void *, s32, void *);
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
        case 282:
            M2C_FIELD(screen, void **, 108) = item;
            break;
        case 522:
            M2C_FIELD(screen, void **, 64) = item;
            opponent_setup_init_army_blueprint_list(screen, item);
            user_list_set_selection(M2C_FIELD(screen, void **, 64), 0, 0, 0);
            break;
        case 523:
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 524:
            M2C_FIELD(screen, void **, 68) = item;
            break;
        case 525:
            firstItem = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 526:
            M2C_FIELD(screen, void **, 72) = item;
            opponent_setup_init_army_blueprint_list(screen, item);
            user_list_set_selection(M2C_FIELD(screen, void **, 72), 1, 0, 0);
            break;
        case 252:
            M2C_FIELD(screen, void **, 96) = item;
            break;
        case 253:
            M2C_FIELD(screen, void **, 100) = item;
            break;
        case 254:
            M2C_FIELD(screen, void **, 104) = item;
            break;
        case 527:
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 528:
            M2C_FIELD(screen, void **, 80) = item;
            break;
        case 529:
            secondItem = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 272:
            M2C_FIELD(screen, void **, 84) = item;
            break;
        case 273:
            M2C_FIELD(screen, void **, 88) = item;
            break;
        }
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 13)
            M2C_FIELD(entry, void **, 8) = func_020c0a5c;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 8)
            M2C_FIELD(entry, void **, 8) = opponent_setup_scroll_item_callback;
        entry = ((void **)M2C_FIELD(screen, void **, 28))[itemIndex + 3];
        itemInfo = M2C_FIELD(entry, void **, 4);
        handlerKind = itemInfo ? (u32)(M2C_FIELD(itemInfo, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 1)
            M2C_FIELD(entry, void **, 8) = user_opponent_setup_item_callback;
    }
    if (M2C_FIELD(screen, void **, 68)) {
        opponent_setup_init_icon_list(screen, M2C_FIELD(screen, void **, 68));
        if (M2C_FIELD(screen, void **, 84))
            user_list_install_selection_widget(M2C_FIELD(screen, void **, 68), M2C_FIELD(screen, void **, 84), 31);
        user_list_set_selection(M2C_FIELD(screen, void **, 68), 0, 0, 0);
    }
    if (M2C_FIELD(screen, void **, 80)) {
        opponent_setup_init_icon_list(screen, M2C_FIELD(screen, void **, 80));
        if (M2C_FIELD(screen, void **, 88))
            user_list_install_selection_widget(M2C_FIELD(screen, void **, 80), M2C_FIELD(screen, void **, 88), 31);
        user_list_set_selection(M2C_FIELD(screen, void **, 80), 1, 0, 0);
    }
    if (firstItem)
        scroll_widget_set_linked_list(firstItem, M2C_FIELD(screen, void **, 68));
    if (secondItem)
        scroll_widget_set_linked_list(secondItem, M2C_FIELD(screen, void **, 80));
    install_default_ui_text_on_widget(screen);
    ui_manager_set_active_widget(screen);
}

s32 user_opponent_setup_slot_12(void *screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    M2C_UNK user_skirmish_screen_reset();
    extern s32 g_game_state_root;
    u8 *widget524Flags;
    u8 *widget528Flags;
    u8 *widget272Flags;
    u8 *widget273Flags;
    u8 *widget252Flags;
    u8 *widget253Flags;
    u8 *widget254Flags;

    /* Activate/deactivate the opponent-setup screen: on activation reveal the seven
       widgets bound by user_opponent_setup_slot_08 by clearing their info hidden bit;
       on deactivation reset the skirmish preview, clear the teardown menu row and
       mark the screen dirty. SAME EXECUTION: the enter/leave toggle shape matches
       the other user_*_slot_12 hooks, and the info-flag write mirrors
       user_skirmish_faction_select_slot_12 (which sets the same bit instead). */
    if (active != 0) {
        widget524Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_524), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget524Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
        widget528Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_528), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget528Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
        widget272Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_272), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget272Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
        widget273Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_273), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget273Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
        widget252Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_252), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget252Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
        widget253Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_253), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget253Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
        widget254Flags = M2C_FIELD(M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_254), u8 **, OPP_SETUP_WIDGET_INFO);
        *widget254Flags &= ~OPP_SETUP_INFO_FLAG_HIDDEN;
    } else {
        if (M2C_FIELD(screen, s32 *, OPP_SETUP_PREVIEW_HANDLE) != 0) {
            user_skirmish_screen_reset();
        }
        menu_clear_row_if_visible(g_game_state_root, OPP_SETUP_DEACTIVATE_ROW, 1);
        M2C_FIELD(screen, s8 *, OPP_SETUP_DIRTY_FLAG) = 1;
    }
    return 1;
}

s32 user_opponent_setup_item_callback(void *itemNode, s32 event, void *screen) {
    s32 customize_army_menu_rebuild_chain();
    /* The step and activate helpers are named through aliases in common.h;
     * the original's three callback arguments stay in r0-r2 for the input handler. */
    void opponent_setup_step_value();
    s32 opponent_setup_apply_item_effect();
    s32 user_button_widget_handle_input();
    s32 handled;
    u16 itemId;
    void *info;

    /* Opponent-setup item callback: once the user-button widget reports an
     * activation, dispatch the item's info id to step the preset value, rebuild
     * the menu chain, or apply the custom faction and show its result window.
     * SAME EXECUTION (input-test / u16-info-id switch, other callees):
     * user_skirmish_faction_select_item_callback,
     * user_single_player_menu_button_handler and user_multiplayer_menu_button_handler. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(itemNode, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (itemId) {
        case MENU_ITEM_CMD_STEP_DOWN:
            opponent_setup_step_value(screen, -1);
            handled = 1;
            break;
        case MENU_ITEM_CMD_STEP_UP:
        case MENU_ITEM_CMD_STEP_UP_ALT:
            opponent_setup_step_value(screen, 1);
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            customize_army_menu_rebuild_chain(screen);
            handled = 1;
            break;
        case MENU_ITEM_CMD_ACTIVATE:
            opponent_setup_apply_item_effect(screen);
            handled = 1;
            break;
        }
    }
    return handled;
}

/* NOTE: execution-equivalent to the original at 97.3%: the only difference is
 * the prologue's register allocation (target keeps the byte from [arg0+80] in
 * r5 and the return flag in r6; MWCC here uses r6 for the byte and r5 for the
 * flag), which shifts the literal-pool offset and adds a trailing Thumb nop.
 * All calls, stores, values and control flow are identical, so this has the
 * same execution as the original.
 */
#pragma scheduling off
s32 func_020c0a5c(void *arg0) {
    s32 user_list_widget_handle_input(void);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    M2C_UNK scroll_thumb_step_back(void *, M2C_UNK, M2C_UNK);
    M2C_UNK scroll_thumb_step_forward(void *, M2C_UNK, M2C_UNK);
    void *temp_r0;
    s32 var_r1;
    u8 var_r2;
    u16 var_r3;
    u8 var_r5;
    s32 var_r6;

    var_r6 = 0;
    var_r5 = ((struct ByteAt0x50Item *)arg0)->byte;
    var_r1 = user_list_widget_handle_input();
    var_r2 = M2C_FIELD(arg0, u8 *, 80);
    if (var_r1 != 0) {
        temp_r0 = M2C_FIELD(arg0, void **, 4);
        if (temp_r0 != NULL) {
            var_r3 = M2C_FIELD(temp_r0, u16 *, 2);
        } else {
            var_r3 = 65535;
        }
        if (var_r3 == 65535) {
            return 0;
        }
        if ((var_r2 != 255) && ((u32) var_r2 < (u8) M2C_FIELD(arg0, s32 *, 36))) {
            temp_r0 = M2C_FIELD(M2C_FIELD(arg0, void **, 32), void **, var_r2 * 4);
        } else {
            temp_r0 = NULL;
        }
        temp_r0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r0, void **, 16), void **, 0), void **, 0);
        if (((u32) (M2C_FIELD(M2C_FIELD(temp_r0, void **, 4), u8 *, 0) << 31) >> 31) != 0) {
            switch (var_r1) {
            case 1:
                user_list_set_selection(arg0, var_r5, 0, 0);
                hud_set_effect_state_for_ui_state(get_hud_context(), 6);
                var_r6 = 1;
                break;
            case 4:
                user_list_set_selection(arg0, var_r5, 0, 0);
                var_r6 = 1;
                break;
            case 5:
                scroll_thumb_step_back(arg0, 1, 0);
                var_r6 = 1;
                break;
            case 6:
                scroll_thumb_step_forward(arg0, 1, 0);
                var_r6 = 1;
                break;
            }
        } else if (var_r1 == 1) {
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
        }
    }
    return var_r6;
}
s32 opponent_setup_scroll_item_callback(void *itemNode, s32 event, void *screen) {
    s32 scroll_widget_handle_input(void);
    void menu_tree_set_selected_child(void *, u8);
    s32 handled;
    s32 inputResult;
    u16 itemId;

    /* Opponent-setup scroll-list item callback: when an accept-like input arrives
     * for an item whose info id is 523/527, select the matching child of the menu
     * tree. SAME EXECUTION: skirmish_faction_select_scroll_item_callback, minus its
     * HUD effect refresh. */
    handled = 0;
    inputResult = scroll_widget_handle_input();
    if (inputResult != 0) {
        if (*(void **)((u8 *)itemNode + USER_TAB_ITEM_INFO) != NULL) {
            itemId = *(u16 *)((u8 *)*(void **)((u8 *)itemNode + USER_TAB_ITEM_INFO) + USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if ((itemId == FSSEL_SCROLL_LIST_ID_523 || itemId == FSSEL_SCROLL_LIST_ID_527) &&
            (inputResult == UI_BTN_RESULT_ACTIVATE || inputResult == LIST_INPUT_RESULT_SELECT)) {
            menu_tree_set_selected_child(screen, *(u8 *)((u8 *)*(void *volatile *)((u8 *)itemNode + USER_TAB_ITEM_INFO) + MENU_TREE_SELECTED_CHILD));
            handled = 1;
        }
    }
    return handled;
}

void user_opponent_setup_slot_09(void *arg0) {
    void user_achievements_top_screen_slot_09(void *);
    u8 *menu = arg0;
    u32 slot;
    /* Refresh selection flags and slot ids in the two team lists (menu+68 / menu+80)
     * when the cached cursors (menu+116/117) differ from the lists' current cursor.
     * NOTE: the two loops below have the same execution, with the two lists and the
     * 104/110 id bases swapped (98 is the default id). On exit the shared finalize
     * routine runs and the busy flag in the menu's list is cleared. */
    if (!menu[118])
        goto done;
    if ((s8)menu[116] == (*(u8 **)(menu + 68))[80] && (s8)menu[117] == (*(u8 **)(menu + 80))[80])
        goto done;
    slot = 0;
    if ((u8) * (volatile u32 *)((*(u8 **)(menu + 80)) + 36) != 0)
        do {
            u8 *entry;
            u8 *obj;
            u8 *list;
            if (slot == (*(u8 **)(menu + 68))[80]) {
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 80)) + 36))
                        ? *(u8 **)(*(volatile u32 *)((*(u8 **)(menu + 80)) + 32) + slot * 4)
                        : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                **(u8 **)(obj + 4) = (**(u8 **)(obj + 4) & ~1) | 1;
                list = *(u8 * *volatile)(menu + 80);
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)(list + 36)) ? *(u8 **)(*(u32 *)(list + 32) + slot * 4) : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                *(s16 *)(*(u32 *)(obj + 4) + 24) = slot + 104;
                if (*(u32 *)(obj + 4))
                    **(u8 **)(obj + 4) |= 4;
            } else if (slot == (*(u8 **)(menu + 80))[80]) {
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 80)) + 36))
                        ? *(u8 **)(*(volatile u32 *)((*(u8 **)(menu + 80)) + 32) + slot * 4)
                        : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                **(u8 **)(obj + 4) &= ~1;
                list = *(u8 * *volatile)(menu + 80);
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)(list + 36)) ? *(u8 **)(*(u32 *)(list + 32) + slot * 4) : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                *(s16 *)(*(u32 *)(obj + 4) + 24) = slot + 110;
                if (*(u32 *)(obj + 4))
                    **(u8 **)(obj + 4) |= 4;
            } else {
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 80)) + 36))
                        ? *(u8 **)(*(volatile u32 *)((*(u8 **)(menu + 80)) + 32) + slot * 4)
                        : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                **(u8 **)(obj + 4) &= ~1;
                list = *(u8 * *volatile)(menu + 80);
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)(list + 36)) ? *(u8 **)(*(u32 *)(list + 32) + slot * 4) : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                *(s16 *)(*(u32 *)(obj + 4) + 24) = slot + 98;
                if (*(u32 *)(obj + 4))
                    **(u8 **)(obj + 4) |= 4;
            }
            slot = (u8)(slot + 1);
        } while (slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 80)) + 36));
    menu[116] = (*(u8 **)(menu + 68))[80];
    slot = 0;
    if ((u8) * (volatile u32 *)((*(u8 **)(menu + 68)) + 36) != 0)
        do {
            u8 *entry;
            u8 *obj;
            u8 *list;
            if (slot == (*(u8 **)(menu + 80))[80]) {
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 68)) + 36))
                        ? *(u8 **)(*(volatile u32 *)((*(u8 **)(menu + 68)) + 32) + slot * 4)
                        : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                **(u8 **)(obj + 4) = (**(u8 **)(obj + 4) & ~1) | 1;
                list = *(u8 * *volatile)(menu + 68);
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)(list + 36)) ? *(u8 **)(*(u32 *)(list + 32) + slot * 4) : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                *(s16 *)(*(u32 *)(obj + 4) + 24) = slot + 110;
                if (*(u32 *)(obj + 4))
                    **(u8 **)(obj + 4) |= 4;
            } else if (slot == (*(u8 **)(menu + 68))[80]) {
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 68)) + 36))
                        ? *(u8 **)(*(volatile u32 *)((*(u8 **)(menu + 68)) + 32) + slot * 4)
                        : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                **(u8 **)(obj + 4) &= ~1;
                list = *(u8 * *volatile)(menu + 68);
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)(list + 36)) ? *(u8 **)(*(u32 *)(list + 32) + slot * 4) : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                *(s16 *)(*(u32 *)(obj + 4) + 24) = slot + 104;
                if (*(u32 *)(obj + 4))
                    **(u8 **)(obj + 4) |= 4;
            } else {
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 68)) + 36))
                        ? *(u8 **)(*(volatile u32 *)((*(u8 **)(menu + 68)) + 32) + slot * 4)
                        : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                **(u8 **)(obj + 4) &= ~1;
                list = *(u8 * *volatile)(menu + 68);
                entry = (slot != 255 && slot < (u8) * (volatile u32 *)(list + 36)) ? *(u8 **)(*(u32 *)(list + 32) + slot * 4) : 0;
                obj = *(u8 **)(entry + 16);
                obj = *(u8 **)obj;
                obj = *(u8 **)obj;
                *(s16 *)(*(u32 *)(obj + 4) + 24) = slot + 98;
                if (*(u32 *)(obj + 4))
                    **(u8 **)(obj + 4) |= 4;
            }
            slot = (u8)(slot + 1);
        } while (slot < (u8) * (volatile u32 *)((*(u8 **)(menu + 68)) + 36));
    menu[117] = (*(u8 **)(menu + 80))[80];
done:
    user_achievements_top_screen_slot_09(arg0);
    *(u8 *)*(u32 *)(menu + 28) &= ~32;
}

void func_020c0e7c(void *screen, s32 delta) {
    void *flagWidget = M2C_FIELD(screen, void **, OPP_SETUP_WIDGET_252);
    void *info = M2C_FIELD(flagWidget, void **, OPP_SETUP_WIDGET_INFO);
    void *changedInfo;
    s32 nextIndex = (s32)M2C_FIELD(info, u16 *, OPP_SETUP_INFO_PRESET_INDEX) - OPP_SETUP_PRESET_INDEX_FIRST + delta;
    s32 wrappedIndex;

    /* Step the opponent-setup faction preset index by delta, wrapping it back into
     * the 56-based modulo-6 range, then flag the widget info as changed. NOTE (same
     * execution): skirmish_faction_select_step_value is byte-identical apart from the
     * widget offset (FSSEL_FLAG_WIDGET_252); it shares this wrap and flag-update code. */
    if (nextIndex < 0)
        wrappedIndex = (nextIndex % FSSEL_PRESET_INDEX_COUNT) + FSSEL_PRESET_INDEX_COUNT;
    else
        wrappedIndex = nextIndex % FSSEL_PRESET_INDEX_COUNT;
    M2C_FIELD(info, u16 *, OPP_SETUP_INFO_PRESET_INDEX) = (u16)(wrappedIndex + OPP_SETUP_PRESET_INDEX_FIRST);
    changedInfo = M2C_FIELD(flagWidget, void **, OPP_SETUP_WIDGET_INFO);
    if (changedInfo != NULL)
        M2C_FIELD(changedInfo, u8 *, 0) = (u8)(FSSEL_INFO_FLAG_VALUE_CHANGED | M2C_FIELD(changedInfo, u8 *, 0));
}

/* Same execution as the original: all calls, control flow, stack frame, field accesses,
 * data references and literal-pool contents match. The remaining diff is only MWCC's
 * prologue constant propagation of r4=132 (and the resulting literal-pool offsets/padding). */
s32 customize_army_show_faction_blueprint(s32 arg0) {
    void *catalog_get_blueprint_list(u32);
    s32 func_0200239c(void *);
    void *get_army_settings_record(u32);
    void custom_faction_blueprint_init(void *, u16 *);
    void *mission_set_blueprint_id(void *, u32);
    void func_02045670(void *, void *, u32);
    void func_0204586c(void *, u32);
    void func_02045870(void *, u32);
    void mission_set_army_name_flag(void *, u32, u32);
    void text_init_copy(void *, void *, void *, u32);
    void mission_base_append_army_name(void *, u32, void *);
    u32 opponent_setup_faction_blueprint_id(void *);
    void func_020f177c(void *);
    void message_text_load_id(void *, u16);
    void text_window_init(void *);
    void text_window_copy(void *, void *);
    void script_info_menu_set_active(void *);
    void *get_query_state(void);
    void random_event_result_window_init(void *, void *);
    void hud_request_graphic(s32, s32);
    void cxx_destroy_array(void *, u32, u32, M2C_UNK (*)(M2C_UNK *));
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);

    extern void *data_0214d20c;
    extern void *data_0213b728;

    u8 sp4C[240];
    u16 sp38[10];
    u8 sp2C[12];
    u16 sp18[10];
    u8 spC[12];
    u8 sp0[12];

    u32 r4;
    void *r6;
    u16 *src;
    u16 *dst;
    register unsigned long i;
    void *res728;
    void *r1;
    u8 r2;
    void *entry;
    void *sub;
    u8 *r2_ptr;
    void *r4_ptr;
    u16 *dst2;
    register unsigned long j;

    r4 = 132;
    r6 = catalog_get_blueprint_list(r4);
    if (func_0200239c(r6) != 0) {
        register r4 = (u8)(r4 - 132);
        src = (u16 *)get_army_settings_record(r4);
        dst = sp38;
        for (i = 10; i != 0; --i) {
            *dst++ = *src++;
        }
        custom_faction_blueprint_init(r6, sp38);
    }
    res728 = mission_set_blueprint_id(*(void **)((u8 *)arg0 + 112), 0);
    func_02045670(*(void **)((u8 *)arg0 + 112), res728, 132);
    func_0204586c(*(void **)((u8 *)arg0 + 112), 0);
    func_02045870(*(void **)((u8 *)arg0 + 112), 132);
    mission_set_army_name_flag(*(void **)((u8 *)arg0 + 112), 0, 0);

    text_load_from_string(spC, (M2C_UNK *)get_default_ui_text());
    text_init_copy(sp0, spC, &data_0214d20c, 710);
    mission_base_append_army_name(*(void **)((u8 *)arg0 + 112), 0, sp0);
    text_free(sp0);
    text_free(spC);

    r1 = *(void **)((u8 *)arg0 + 68);
    r2 = *(u8 *)((u8 *)r1 + 80);
    entry = (r2 != 255 && r2 < (u8)*(u32 *)((u8 *)r1 + 36)) ? *(void **)((u8 *)*(void **)((u8 *)r1 + 32) + r2 * 4) : NULL;
    *(void **)((u8 *)*(void **)((u8 *)arg0 + 112) + 220) = *(void **)((u8 *)entry + 52);

    r6 = (void *)opponent_setup_faction_blueprint_id(arg0);
    func_020f177c(sp2C);
    r4 = catalog_get_blueprint_list((u32)r6);
    if (func_0200239c(r4) != 0) {
        src = (u16 *)get_army_settings_record((u8)((u32)r6 - 132));
        dst2 = sp18;
        for (j = 10; j != 0; --j) {
            *dst2++ = *src++;
        }
        custom_faction_blueprint_init(r4, sp18);
        sub = catalog_get_blueprint_list(*(u8 *)((u8 *)r4 + 49));
        message_text_load_id(sp2C, *(u16 *)((u8 *)*(void **)((u8 *)sub + 40) + 6));
    } else {
        message_text_load_id(sp2C, *(u16 *)((u8 *)*(void **)((u8 *)r4 + 40) + 6));
    }

    res728 = mission_set_blueprint_id(*(void **)((u8 *)arg0 + 112), 1);
    func_02045670(*(void **)((u8 *)arg0 + 112), res728, (u32)r6);
    mission_base_append_army_name(*(void **)((u8 *)arg0 + 112), 1, sp2C);

    r1 = *(void **)((u8 *)arg0 + 80);
    r2 = *(u8 *)((u8 *)r1 + 80);
    entry = (r2 != 255 && r2 < (u8)*(u32 *)((u8 *)r1 + 36)) ? *(void **)((u8 *)*(void **)((u8 *)r1 + 32) + r2 * 4) : NULL;
    *(void **)((u8 *)*(void **)((u8 *)arg0 + 112) + 224) = *(void **)((u8 *)entry + 52);

    r4_ptr = *(void **)((u8 *)arg0 + 112);
    text_window_init(sp4C);
    *(void **)sp4C = &data_0213b728;
    *(u8 *)(sp4C + 234) = 1;
    *(u32 *)(sp4C + 236) = 0;
    text_window_copy(sp4C, (u8 *)r4_ptr + 4);
    script_info_menu_set_active(*(void **)((u8 *)arg0 + 112));
    random_event_result_window_init(get_query_state(), sp4C);

    r2_ptr = *(u8 **)((u8 *)arg0 + 28);
    if (r2_ptr != NULL) {
        *r2_ptr &= ~4;
    }
    hud_request_graphic(get_hud_context(), 0);
    cxx_destroy_array(sp4C + 168, 4, 12, text_free);
    text_free(sp4C + 24);
    text_free(sp2C);
}
/* Vtable slot 3 (child-node getter) of the opponent-setup screen: returns the
 * child sub-tree handle cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): byte-identical to the other user-screen slot_03
 * child-node getters (user_options_get_child_node, user_campaign_setup_get_child_node
 * and siblings). */
s32 user_opponent_setup_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}
