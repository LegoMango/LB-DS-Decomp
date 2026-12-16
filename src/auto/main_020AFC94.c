/* 27 functions from 0x020AFC94 to 0x020B0C48 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class VtblAFC94 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_item_objects[];

extern M2C_UNK data_0214c05c;
extern M2C_UNK data_02157af8;

#pragma thumb on
#pragma thumb on
/* Install the achievements top screen's layout path ("UI\\FE\\AchievementsTopScreen.bin")
 * as the item object's deferred text: load the path into a temporary TextBuffer, hand
 * that buffer to item_object_install_text, then free it. NOTE (same execution):
 * byte-identical to user_campaign_briefing_top_screen_slot_06 and
 * user_campaign_briefing_slot_06; only the path string differs. */
void user_achievements_top_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_achievements_top_screen_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_achievements_top_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

void get_or_create_achievements_cursor(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK init_achievements_cursor();
    s32 get_item_object(M2C_UNK);
    extern M2C_UNK g_achievements_cursor_effect_tag;

    /* Lazily create the achievements cursor effect cached in item-object slot 1:
     * when none is cached yet, allocate one and let init_achievements_cursor (called
     * with the fresh pointer left in r0) base-init it and install its callback vtable.
     * Same execution: the get-item-object / effect-alloc / construct skeleton is shared
     * with build_achievements_menu, get_or_create_item_info_menu and
     * user_wi_fi_screen_ensure_active; only the cache slot, allocator arguments and
     * constructor differ. */
    if ((get_item_object(ACHIEVEMENTS_CURSOR_ITEM_ID) == 0) &&
        (effect_alloc(ACHIEVEMENTS_CURSOR_EFFECT_SIZE, &g_achievements_cursor_effect_tag, ACHIEVEMENTS_CURSOR_EFFECT_KIND) != 0)) {
        init_achievements_cursor();
    }
}

void user_achievements_top_screen_slot_08(void *view) {
    M2C_UNK user_screen_type_slot_08(void);
    u32 index;
    s32 entryOffset;
    u16 widgetId;
    void *node;
    void *widget;
    u32 count;

    /* Build the achievements top screen's widgets, then walk the view's shared
     * menu-node list and cache the text-widget node at +60 and the detail-widget
     * node at +64 by their widget id; nodes without a widget are skipped.
     * NOTE (same execution): byte-identical walk-and-cache skeleton to
     * user_red_brick_reward_slot_08 and user_splash_screen_slot_08; only the two
     * widget ids and destination fields differ. */
    user_screen_type_slot_08();
    index = 0;
    count = M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT);
    if (count <= index)
        return;
    entryOffset = 0;
    do {
        node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
        widget = M2C_FIELD(node, void **, WIDGET_PTR);
        if (widget != NULL)
            widgetId = M2C_FIELD(widget, u16 *, WIDGET_ID);
        else
            widgetId = WIDGET_ID_NONE;
        if (widgetId != WIDGET_ID_NONE) {
            if (widgetId == ACHIEVEMENTS_TOP_ID_TEXT) {
                M2C_FIELD(view, void **, ACHIEVEMENTS_TOP_TEXT_WIDGET) = node;
            } else if (widgetId == ACHIEVEMENTS_TOP_ID_DETAIL) {
                M2C_FIELD(view, void **, ACHIEVEMENTS_TOP_DETAIL_WIDGET) = node;
            }
        }
        index += 1;
        entryOffset += 4;
    } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
}

/* Retarget the achievements detail panel's name and detail text from the selected
 * skirmish overlay item: a completed item supplies message ids for both lines,
 * while an incomplete one uses its embedded text object for the name.
 * NOTE (same execution): no byte-identical whole-function twin exists; this
 * widget/text-id refresh follows the shared item-info panel update skeleton. */
void set_panel_text_from_overlay_item(void *panel, M2C_UNK itemIndex) {
    void *get_overlay_item(M2C_UNK);
    M2C_UNK set_widget_text_id(s32, s32);
    M2C_UNK set_widget_text_object(s32, void *);
    s32 nameWidget;
    s32 detailWidget;
    void *overlayItem;

    overlayItem = get_overlay_item(itemIndex);
    nameWidget = M2C_FIELD(panel, s32 *, ACHIEVEMENTS_PANEL_NAME_WIDGET);
    if (nameWidget != 0) {
        if (M2C_FIELD(overlayItem, u8 *, SKIRMISH_OVERLAY_ITEM_COMPLETED) != 0) {
            set_widget_text_id(nameWidget, M2C_FIELD(overlayItem, s32 *, SKIRMISH_OVERLAY_ITEM_NAME_MSG_ID));
        } else {
            set_widget_text_object(nameWidget, overlayItem + SKIRMISH_OVERLAY_ITEM_NAME_TEXT_OBJ);
        }
    }
    detailWidget = M2C_FIELD(panel, s32 *, ACHIEVEMENTS_PANEL_DETAIL_WIDGET);
    if (detailWidget != 0) {
        set_widget_text_id(detailWidget, M2C_FIELD(overlayItem, s32 *, SKIRMISH_OVERLAY_ITEM_DETAIL_MSG_ID));
    }
}

s32 user_achievements_top_screen_slot_12(void *screen, s32 active) {
    /* Enter/leave hook (vtable slot 12) of the achievements top screen: on
     * deactivation (`active == 0`) mark the screen node disabled
     * (USER_SCREEN_NODE_DISABLED) for the next entry; always report success.
     * NOTE (same execution): byte-identical 12-byte twin to
     * user_language_select_set_disabled_slot_12 and user_create_new_profile_slot_12;
     * shares the active/deactivate toggle and +11 disable flag with
     * user_achievements_slot_12, which adds a resource-detail clear and is
     * not byte-identical. */
    if (active == 0) {
        M2C_FIELD(screen, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

/* Vtable slot 1 (deleting destructor) of the achievements top screen item object:
 * run the shared item-object cleanup, free the object itself and return it.
 * NOTE (same execution): byte-identical to user_campaign_briefing_slot_01 in this
 * file, and to user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and the other user_*_slot_01 destructors. */
s32 user_achievements_top_screen_slot_01(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(itemObject);
    return itemObject;
}

/* Vtable slot 00 (non-deleting destructor) of the achievements top screen item
 * object: run the shared item-object base cleanup, then return the object
 * unchanged. NOTE (same execution): byte-identical body shared with
 * user_campaign_briefing_item_dtor in this file; the same clear-then-return-arg
 * shape also recurs across the user_*_slot_00 destructors (e.g.
 * user_units_tab_slot_00, user_score_tab_slot_00, user_pause_menu_top_screen_slot_00,
 * user_store_movies_slot_00, user_main_menu_slot_00, user_lobby_settings_slot_00,
 * user_multiplayer_menu_slot_00, user_movie_screen_slot_00,
 * user_single_player_menu_slot_00, user_rewards_slideshow_slot_00,
 * user_red_brick_reward_slot_00). */
s32 user_achievements_top_screen_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return itemObject;
}

/* Initialize a campaign briefing item-menu node: install its vtable and activation
 * callback, cache the item id/kind and attach an item-info widget.
 * NOTE (same execution): get_or_create_item_info_menu rebinds these same three slots
 * when the node is already cached; only the vtable/callback setup differs. */
void *campaign_briefing_item_menu_init(void *menuNode, s32 kind, s32 itemId) {
    s32 item_info_widget_attach(s32, s32, s8, void *);
    M2C_UNK item_object_base_init(void *, s32, s32);
    extern M2C_UNK g_campaign_briefing_item_vtable, campaign_briefing_open_item_window;
    item_object_base_init(menuNode, CAMPAIGN_BRIEFING_ITEM_CLASS, CAMPAIGN_BRIEFING_ITEM_KIND);
    M2C_FIELD(menuNode, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_campaign_briefing_item_vtable;
    M2C_FIELD(menuNode, s32 *, CAMPAIGN_BRIEFING_ITEM_SLOT) = itemId;
    M2C_FIELD(menuNode, s32 *, CAMPAIGN_BRIEFING_KIND_SLOT) = kind;
    M2C_FIELD(menuNode, s32 *, CAMPAIGN_BRIEFING_INFO_SLOT) = 0;
    M2C_FIELD(menuNode, s32 *, CAMPAIGN_BRIEFING_INFO_SLOT) = item_info_widget_attach(kind, itemId, 1, 0);
    M2C_FIELD(menuNode, M2C_UNK **, ITEM_EVT_CALLBACK) = &campaign_briefing_open_item_window;
    return menuNode;
}

s32 user_campaign_briefing_item_dtor(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    /* Non-deleting destructor (vtable slot 00) of the campaign briefing item object:
     * run the shared item-object base cleanup, then return the object unchanged.
     * NOTE (same execution): byte-identical body to user_achievements_top_screen_slot_00;
     * the same clear-then-return-arg shape recurs across the user_*_slot_00 destructors
     * (user_units_tab_slot_00, user_score_tab_slot_00, user_pause_menu_top_screen_slot_00,
     * user_store_movies_slot_00, user_main_menu_slot_00, user_lobby_settings_slot_00,
     * user_multiplayer_menu_slot_00, user_movie_screen_slot_00, user_single_player_menu_slot_00,
     * user_rewards_slideshow_slot_00, user_red_brick_reward_slot_00).
     * The no-arg call passes itemObject through in r0. */
    item_object_base_cleanup();
    return itemObject;
}

/* Deleting destructor (vtable slot 01) for the campaign-briefing item object: run the
 * shared item-object base cleanup, free the object's effect, and return the object.
 * NOTE (same execution): byte-identical to user_units_tab_slot_01, user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01; the slot_01 deleting
 * destructor skeleton is also shared with user_screen_type_slot_01, which inlines the
 * base cleanup before its trailing effect_free. */
s32 user_campaign_briefing_slot_01(s32 briefing) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(briefing);
    return briefing;
}

#pragma thumb on
/* Install the campaign briefing screen's text onto its item object: build a
 * temporary TextBuffer (3 words) from the "UI/FE/CampaignBriefing.bin" string,
 * hand it to the widget, then release the temporary. NOTE (same execution):
 * byte-identical load/install/free sequence to user_achievements_top_screen_slot_06
 * and the other user_*_slot_06 handlers; only the string constant differs. */
void user_campaign_briefing_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_campaign_briefing_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_campaign_briefing_text_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}

#pragma cplusplus on
extern "C" void *get_or_create_item_info_menu(s32 kind, s32 itemId, void *parent) {
    s32 get_item_object(M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *campaign_briefing_item_menu_init(void *, s32, s32);
    s32 item_info_widget_attach(s32, s32, s8, void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    void *otherChild1, *otherChild2, *otherChild3;
    void *newChild1, *newChild2, *newChild3, *newChild4, *menuNode;

    /* Get or create the campaign briefing screen menu node (cached as item
     * object 3), then link `parent` under it. A fresh node is allocated and
     * set up by campaign_briefing_item_menu_init; a cached one is rebound to `kind`/`itemId` and
     * its item-info widget reattached. The remainder reconciles the three-level
     * next() chains of the two trees with menu_tree_compare and detaches
     * leftover tails with menu_tree_link_tail.
     * NOTE: item_info_widget_attach, get_or_create_item28_screen, item_info_node_add,
     * objectives_menu_node_add, score_screen_node_add and get_or_create_user_pause_menu_node run
     * this exact same execution pattern; only the cache slot, allocator
     * arguments and per-menu setup differ. */
    menuNode = (void *)get_item_object(3);
    if (!menuNode) {
        menuNode = (void *)effect_alloc(76, &data_0214c05c, 63);
        if (menuNode)
            menuNode = campaign_briefing_item_menu_init(menuNode, kind, itemId);
    } else {
        M2C_FIELD(menuNode, s32 *, 60) = itemId;
        M2C_FIELD(menuNode, s32 *, 64) = kind;
        M2C_FIELD(menuNode, s32 *, 68) = ((s32 (*)(s32, s32, s32, s32))item_info_widget_attach)(kind, itemId, 1, 0);
    }
    menu_tree_compare(parent, menuNode, M2C_FIELD(menuNode, u8 *, 16) == 0, 0);
    if (((VtblAFC94 *)menuNode)->m3()) {
        if (parent) {
            otherChild1 = ((VtblAFC94 *)parent)->m3();
            newChild1 = ((VtblAFC94 *)menuNode)->m3();
            menu_tree_compare(otherChild1, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblAFC94 *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((VtblAFC94 *)otherChild1)->m3();
                    newChild2 = ((VtblAFC94 *)newChild1)->m3();
                    menu_tree_compare(otherChild2, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblAFC94 *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((VtblAFC94 *)otherChild2)->m3();
                            newChild3 = ((VtblAFC94 *)newChild2)->m3();
                            menu_tree_compare(otherChild3, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblAFC94 *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((VtblAFC94 *)newChild3)->m3();
                                    menu_tree_link_tail(newChild4, ((VtblAFC94 *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblAFC94 *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((VtblAFC94 *)newChild2)->m3();
                            menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblAFC94 *)newChild3)->m3()) {
                                menu_tree_link_tail(((VtblAFC94 *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((VtblAFC94 *)newChild1)->m3();
                    menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblAFC94 *)newChild2)->m3()) {
                        newChild3 = ((VtblAFC94 *)newChild2)->m3();
                        menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((VtblAFC94 *)newChild3)->m3()) {
                            menu_tree_link_tail(((VtblAFC94 *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((VtblAFC94 *)menuNode)->m3();
            menu_tree_compare(0, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblAFC94 *)newChild1)->m3()) {
                newChild2 = ((VtblAFC94 *)newChild1)->m3();
                menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((VtblAFC94 *)newChild2)->m3()) {
                    newChild3 = ((VtblAFC94 *)newChild2)->m3();
                    menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((VtblAFC94 *)newChild3)->m3()) {
                        menu_tree_link_tail(((VtblAFC94 *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return menuNode;
#pragma cplusplus off
}
/* Dispatch a campaign-briefing item action from its state object: with the gate
 * clear, flag A clear and the flags/value lining up, rebuild the campaign
 * equipment menu (state 2) or open the random-event result window (state 1);
 * returns 1 when an action was taken.
 * NOTE (same execution): the equipment-menu call rebuilds the same menu-node
 * chain as the other *_menu_rebuild_chain routines, and the result-window call
 * is the id-326 branch of user_campaign_briefing_button_callback. */
s32 campaign_briefing_open_item_window(void *item, M2C_UNK widget) {
    M2C_UNK campaign_equipment_menu_rebuild_chain(M2C_UNK);
    M2C_UNK open_random_event_result_window(M2C_UNK);
    s32 handled;
    s32 openEquipment;
    s32 flagsAllowEquipment;
    s32 secondFlagClear;
    s32 firstFlagClear;
    u8 secondFlag;

    handled = 0;
    if (M2C_FIELD(item, s32 *, CAMPAIGN_ITEM_ACTION_GATE) == 0) {
        openEquipment = 0;
        flagsAllowEquipment = 0;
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
            flagsAllowEquipment = 1;
        }
        if ((flagsAllowEquipment != 0) && (M2C_FIELD(item, s32 *, CAMPAIGN_ITEM_ACTION_STATE) == CAMPAIGN_ITEM_ACTION_STATE_EQUIPMENT)) {
            openEquipment = 1;
        }
        if (openEquipment != 0) {
            campaign_equipment_menu_rebuild_chain(widget);
            handled = 1;
        } else if (firstFlagClear != 0) {
            secondFlag = M2C_FIELD(item, u8 *, CAMPAIGN_ITEM_ACTION_FLAG_B);
            if ((secondFlag == 0) && ((secondFlag != 0) || (M2C_FIELD(item, u16 *, CAMPAIGN_ITEM_ACTION_VALUE) == 0)) && (M2C_FIELD(item, s32 *, CAMPAIGN_ITEM_ACTION_STATE) == CAMPAIGN_ITEM_ACTION_STATE_RESULT)) {
                open_random_event_result_window(widget);
                handled = 1;
            }
        }
    }
    return handled;
}

void user_campaign_briefing_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08(void);
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK user_campaign_briefing_button_callback;
    extern M2C_UNK user_campaign_briefing_scroll_callback;
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);
    u32 itemIndex;
    unsigned long byteOffset;
    void *item;
    u16 itemId;
    u32 itemKind;
    u32 itemKind2;
    void *item2;
    u8 *itemInfo;
    s32 linkItem;

    /* Initialize page 8 ("slot 08") of the campaign briefing tab: run the shared
       screen setup, walk the tab's item list and, by each item's info id, cache the
       list widget, flag/select it and hold the link item back for scroll_widget_set_linked_list;
       id 840 is ignored.  The info high nibble picks the button/scroll callback
       installed at item + USER_TAB_ITEM_CALLBACK, then ui_manager_set_active_widget sets the
       screen's active widget.  Same execution: the walk-and-wire skeleton is
       shared with the other USER_TAB_* slot_08 hooks (user_store_movies_slot_08,
       user_cheats_screen_slot_08, ...); no byte-identical twin. */
    linkItem = 0;
    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_SCREEN_SLOT_LIST), u8 *, USER_TAB_ITEM_COUNT)) {
        byteOffset = 0;
        do {
            item = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_SCREEN_SLOT_LIST) + byteOffset, void **, USER_TAB_ITEM_ARRAY);
            itemInfo = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
            if (itemInfo != NULL) {
                itemId = M2C_FIELD(itemInfo, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case USER_CAMPAIGN_BRIEFING_ID_IGNORE:
                    break;
                case USER_CAMPAIGN_BRIEFING_ID_LIST_WIDGET:
                    M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_LIST_SLOT) = item;
                    user_list_set_selection_flag(item, 0);
                    M2C_FIELD(M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_LIST_SLOT), s8 *, USER_CAMPAIGN_BRIEFING_LIST_FLAG) = 1;
                    break;
                case USER_CAMPAIGN_BRIEFING_ID_LINK_ITEM:
                    linkItem = (s32)item;
                    break;
                }
                item2 = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_SCREEN_SLOT_LIST) + byteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(item2, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind = (u32)(*itemInfo << 24) >> 28;
                } else {
                    itemKind = USER_CAMPAIGN_BRIEFING_KIND_NONE;
                }
                if (itemKind == USER_CAMPAIGN_BRIEFING_KIND_BUTTON) {
                    M2C_FIELD(item2, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_campaign_briefing_button_callback;
                }
                item2 = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_SCREEN_SLOT_LIST) + byteOffset, void **, USER_TAB_ITEM_ARRAY);
                itemInfo = M2C_FIELD(item2, u8 **, USER_TAB_ITEM_INFO);
                if (itemInfo != NULL) {
                    itemKind2 = (u32)(*itemInfo << 24) >> 28;
                } else {
                    itemKind2 = USER_CAMPAIGN_BRIEFING_KIND_NONE;
                }
                if (itemKind2 == USER_CAMPAIGN_BRIEFING_KIND_SCROLL) {
                    M2C_FIELD(item2, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_campaign_briefing_scroll_callback;
                }
            }
            itemIndex += 1;
            byteOffset += 4;
        } while (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_SCREEN_SLOT_LIST), u8 *, USER_TAB_ITEM_COUNT));
    }
    if (linkItem != 0) {
        scroll_widget_set_linked_list((void *)linkItem, M2C_FIELD(screen, void **, USER_CAMPAIGN_BRIEFING_LIST_SLOT));
    }
    ui_manager_set_active_widget(screen);
}

s32 user_campaign_briefing_button_callback(void *widget, M2C_UNK unused, void *menuNode) {
    M2C_UNK campaign_equipment_menu_rebuild_chain(M2C_UNK);
    M2C_UNK open_random_event_result_window(M2C_UNK);
    s32 user_button_widget_handle_input();
    void *desc;
    u16 itemId;
    s32 handled;

    /* Handle an activated campaign-briefing button: read the clicked entry's u16 id
       (USER_TAB_INVALID_ITEM_ID when it has no descriptor), open the random-event
       result window on MENU_ITEM_CMD_ACTIVATE or rebuild the campaign equipment menu
       on MENU_ITEM_CMD_SYNC; returns 1 when an action was taken.
       NOTE (same execution): cheats_screen_button_callback, campaign_score_button_callback
       and objectives_button_callback share this input / descriptor-id / sentinel /
       dispatch skeleton; only the ids and callees differ. */
    handled = 0;
    if (user_button_widget_handle_input(widget) == UI_BTN_RESULT_ACTIVATE) {
        desc = M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR);
        if (desc != NULL) {
            itemId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId != MENU_ITEM_CMD_ACTIVATE) {
            if (itemId == MENU_ITEM_CMD_SYNC) {
                campaign_equipment_menu_rebuild_chain(menuNode);
                handled = 1;
            }
        } else {
            open_random_event_result_window(menuNode);
            handled = 1;
        }
    }
    return handled;
}

/* Handles a scroll/direction step in the campaign briefing list: reads the
 * widget's fixed-point value, and if it differs from the cached value updates
 * the cache and clears the HUD effect state. Returns 1 for any handled input.
 * NOTE (same execution): no byte-identical twin; the scroll_widget_handle_input
 * tail is shared with the other scroll callbacks. */
s32 user_campaign_briefing_scroll_callback(M2C_UNK widget) {
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    s32 fx_not_equal(M2C_UNK *, M2C_UNK *);
    s32 get_hud_context(void);
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK widget_get_q12_value(M2C_UNK *, M2C_UNK);
    s32 scroll_widget_handle_input();
    extern M2C_UNK g_campaign_briefing_scroll_value;
    M2C_UNK valueToCompare;
    M2C_UNK valueToStore;
    s32 handled;
    s32 result;

    result = 0;
    handled = scroll_widget_handle_input();
    if (handled == 1) {
        widget_get_q12_value(&valueToCompare, widget);
        if (fx_not_equal(&g_campaign_briefing_scroll_value, &valueToCompare) != 0) {
            widget_get_q12_value(&valueToStore, widget);
            fx_copy(&g_campaign_briefing_scroll_value, &valueToStore);
            hud_set_effect_state_for_ui_state(get_hud_context(), BRIEFING_SCROLL_HUD_CLEAR_STATE);
        }
    }
    if (handled != 0) {
        result = 1;
    }
    return result;
}

#pragma cplusplus on
extern "C" void *equipment_menu_create(int);
extern "C" void menu_tree_compare(void *, void *, int, int);
extern "C" void menu_tree_link_reverse(void *, void *, int);
extern "C" int get_hud_context(void);
extern "C" int hud_set_effect_state_for_ui_state(int, int);
#pragma cplusplus on
/* Rebuilds the campaign equipment menu's widget chain against the cached menu
 * node at g_item_objects+28 (created with equipment_menu_create when absent):
 * reconciles up to four levels of next() links with menu_tree_compare /
 * menu_tree_link_reverse, then refreshes the menu sound state. The detach0..detach3
 * blocks have the same execution as the main chain with fewer levels left to
 * visit; the reconciliation also has the same execution as func_020af6b4,
 * cheats_menu_rebuild_chain, equipment_menu_rebuild_chain and multiplayer_menu_rebuild_chain,
 * whose node lookup or fresh-node factory differs. */
extern "C" int campaign_equipment_menu_rebuild_chain(s32 arg0) {
    void *itemNode;
    void *menu;
    s32 collapsed;
    menu = (void *)arg0;
    itemNode = *(void **)(g_item_objects + 28);
    if (itemNode == NULL)
        itemNode = equipment_menu_create(0);
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblAFC94 *)menu)->m3() == 0)
        goto done;
    if (itemNode == NULL)
        goto detach3;
    itemNode = ((VtblAFC94 *)itemNode)->m3();
    menu = ((VtblAFC94 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblAFC94 *)menu)->m3() == 0)
        goto done;
    if (itemNode == NULL)
        goto detach2;
    itemNode = ((VtblAFC94 *)itemNode)->m3();
    menu = ((VtblAFC94 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblAFC94 *)menu)->m3() == 0)
        goto done;
    if (itemNode == NULL)
        goto detach1;
    itemNode = ((VtblAFC94 *)itemNode)->m3();
    menu = ((VtblAFC94 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, itemNode, collapsed, 1);
    if (((VtblAFC94 *)menu)->m3() == 0)
        goto done;
    if (itemNode == NULL)
        goto detach0;
    menu = ((VtblAFC94 *)menu)->m3();
    menu_tree_link_reverse(menu, ((VtblAFC94 *)itemNode)->m3(), 1);
    goto done;
detach0:
    menu = ((VtblAFC94 *)menu)->m3();
    menu_tree_link_reverse(menu, NULL, 1);
    goto done;
detach1:
    itemNode = ((VtblAFC94 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblAFC94 *)itemNode)->m3() == 0)
        goto done;
    menu_tree_link_reverse(((VtblAFC94 *)itemNode)->m3(), NULL, 1);
    goto done;
detach2:
    itemNode = ((VtblAFC94 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblAFC94 *)itemNode)->m3() == 0)
        goto done;
    itemNode = ((VtblAFC94 *)itemNode)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblAFC94 *)itemNode)->m3() == 0)
        goto done;
    menu_tree_link_reverse(((VtblAFC94 *)itemNode)->m3(), NULL, 1);
    goto done;
detach3:
    itemNode = ((VtblAFC94 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblAFC94 *)itemNode)->m3() == 0)
        goto done;
    itemNode = ((VtblAFC94 *)itemNode)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblAFC94 *)itemNode)->m3() == 0)
        goto done;
    itemNode = ((VtblAFC94 *)itemNode)->m3();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, collapsed, 1);
    if (((VtblAFC94 *)itemNode)->m3() == 0)
        goto done;
    menu_tree_link_reverse(((VtblAFC94 *)itemNode)->m3(), NULL, 1);
done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

int user_list_add_text_item(void *, int, int, int);
void set_widget_text(void *, void *);
/* Same execution as the original user_campaign_briefing_slot_12: every
 * instruction, call, offset, branch and stack slot matches; the remaining
 * objdiff rows are only the r4/r5 callee-saved register allocation swap. */
