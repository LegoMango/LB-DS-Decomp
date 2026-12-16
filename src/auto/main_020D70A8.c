/* 19 functions from 0x020D70A8 to 0x020D7FBC (main), found by ds-decomp. */
#include "common.h"

extern u8 g_skirmish_session_state[];
extern u8 g_dir_effect_rank_state[];
extern u8 g_unit_skirmish_stats[];
extern char data_0214edb4[];
extern char data_0214edc4[];

#pragma thumb on

s32 get_hud_context();
s32 hud_set_effect_state_for_ui_state(s32, s32);
M2C_UNK menu_tree_link_reverse(s32, s32, M2C_UNK);
M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
extern M2C_UNK g_item_objects;

#pragma cplusplus on
struct VtblD70a8 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

/* Refresh the pause-menu item-info panel from the selected item instance.
 * Derives the count/variant availability flags, applies their grey-out and
 * availability-label states to the corresponding widgets, then formats the
 * count, colour and icon-background texts before committing the menu state.
 * NOTE: pause_item_info_refresh_alt, item_info_widget_refresh and
 * equipment_item_info_refresh run this same refresh execution; only their
 * widget-slot offsets and format literals differ. */
void user_pause_item_info_refresh(void *menu) {
    void item_info_character_item_flags(void *, void *, s32, s32, u8, s32);
    void item_info_variant_flags(void *, void *, s32, s32, u8, s32);
    void text_format(void *, void *, ...);
    void set_widget_text(void *, void *);
    void set_widget_text_id(void *, s32);
    void set_widget_panel_text(void *, void *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    void menu_tree_node_activate(void *, s32);
    extern u8 data_02157218[];
    extern char fmt_pause_item_count[], fmt_pause_item_icon_bg[];
    s32 itemKind;
    u32 variant;
    u32 count;
    s32 itemId;
    void *itemObj;
    void *widget;
    u32 color;
    u32 target;
    u32 labelId;
    u8 iconPath[40];
    M2C_UNK iconText[3];
    u8 countText[8];
    u8 altCountText[6];
    u8 colorText[6];
    u8 flags[4];

    if (M2C_FIELD(menu, void **, PAUSE_INFO_KIND_SLOT) && M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT)) {
        itemKind = M2C_FIELD(M2C_FIELD(menu, void **, PAUSE_INFO_KIND_SLOT), s8 *, 8);
        itemObj = M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT);
        itemId = (*(s32 (**)(void *))((u8 *)*(void **)itemObj + 32))(itemObj);
        itemObj = M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT);
        count = (u8)((*(u8 (**)(void *))((u8 *)*(void **)itemObj + 36))(itemObj) - 1);
        if (M2C_FIELD(menu, void **, PAUSE_INFO_ID_TEXT_SLOT) && M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT))
            set_widget_text_id(M2C_FIELD(menu, void **, PAUSE_INFO_ID_TEXT_SLOT), M2C_FIELD(M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT), s32 *, 240));
        variant = count + 1;
        item_info_character_item_flags((void *)(flags + 3), (void *)(flags + 2), itemKind, itemId, (u8)variant, 1);
        item_info_variant_flags((void *)(flags + 1), (void *)flags, itemKind, itemId, (u8)variant, 1);
        color = *(u16 *)(data_02157218 + g_skirmish_session_state[20] * 164);
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_COUNT_GREY_SLOT);
        if (flags[2]) {
            itemObj = *(void **)((u8 *)target + 4);
            *(u8 *)itemObj &= ~ITEM_INFO_GREY_FLAG;
        } else {
            itemObj = *(void **)((u8 *)target + 4);
            *(u8 *)itemObj |= ITEM_INFO_GREY_FLAG;
        }
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_COUNT_LABEL_SLOT);
        if (target) {
            if (flags[2]) {
                itemObj = *(void **)((u8 *)target + 4);
                *(u8 *)itemObj &= ~ITEM_INFO_GREY_FLAG;
            } else {
                itemObj = *(void **)((u8 *)target + 4);
                *(u8 *)itemObj |= ITEM_INFO_GREY_FLAG;
            }
            labelId = flags[3] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_LABEL_SLOT);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = labelId;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                *(u8 *)itemObj |= 4;
        }
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_VARIANT_GREY_SLOT);
        if (flags[0]) {
            itemObj = *(void **)((u8 *)target + 4);
            *(u8 *)itemObj &= ~ITEM_INFO_GREY_FLAG;
        } else {
            itemObj = *(void **)((u8 *)target + 4);
            *(u8 *)itemObj |= ITEM_INFO_GREY_FLAG;
        }
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_VARIANT_LABEL_SLOT);
        if (target) {
            if (flags[0]) {
                itemObj = *(void **)((u8 *)target + 4);
                *(u8 *)itemObj &= ~ITEM_INFO_GREY_FLAG;
            } else {
                itemObj = *(void **)((u8 *)target + 4);
                *(u8 *)itemObj |= ITEM_INFO_GREY_FLAG;
            }
            labelId = flags[1] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(menu, void **, PAUSE_INFO_VARIANT_LABEL_SLOT);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = labelId;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                *(u8 *)itemObj |= 4;
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_TEXT_SLOT)) {
            text_format(countText, fmt_pause_item_count, flags[3], flags[2]);
            set_widget_text(M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_TEXT_SLOT), countText);
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_ALT_COUNT_SLOT)) {
            text_format(altCountText, fmt_pause_item_count, flags[1], flags[0]);
            set_widget_text(M2C_FIELD(menu, void **, PAUSE_INFO_ALT_COUNT_SLOT), altCountText);
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_COLOR_TEXT_SLOT)) {
            text_format(colorText, fmt_pause_item_count, color, 20);
            set_widget_text(M2C_FIELD(menu, void **, PAUSE_INFO_COLOR_TEXT_SLOT), colorText);
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_NAME_SLOT)) {
            text_format(iconPath, fmt_pause_item_icon_bg, itemKind, itemId, variant);
            text_load_from_string(iconText, (M2C_UNK *)iconPath);
            set_widget_panel_text(M2C_FIELD(menu, void **, PAUSE_INFO_NAME_SLOT), iconText);
            text_free(iconText);
        }
    }
    menu_tree_node_activate(menu, 0);
}

/* Pause-menu top screen's vtable slot 08: walks the screen's element list and
 * caches the item-info widgets by their descriptor id, then refreshes the
 * item-info panel.  No byte-identical twin: the same loop is used by
 * user_campaign_briefing_top_screen_slot_08 and user_lego_store_top_slot_08
 * with different ids and destination fields. */
void user_pause_menu_top_bind_item_info_widgets(void *menu) {
    void user_pause_item_info_refresh(void *);
    M2C_UNK user_screen_type_slot_08();
    u32 index;
    u32 offset;
    u16 widgetId;
    void *widget;
    void *node;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
            node = M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR);
            if (node != NULL) {
                widgetId = M2C_FIELD(node, u16 *, UI_DESC_ID);
            } else {
                widgetId = PAUSE_TOP_INVALID_ID;
            }
            if (widgetId != PAUSE_TOP_INVALID_ID) {
                switch (widgetId) {
                case PAUSE_TOP_ID_NAME_PANEL:
                    M2C_FIELD(menu, void **, PAUSE_INFO_NAME_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_ID_TEXT:
                    M2C_FIELD(menu, void **, PAUSE_INFO_ID_TEXT_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_COUNT_LABEL:
                    M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_LABEL_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_VARIANT_LABEL:
                    M2C_FIELD(menu, void **, PAUSE_INFO_VARIANT_LABEL_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_COLOR_TEXT:
                    M2C_FIELD(menu, void **, PAUSE_INFO_COLOR_TEXT_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_COUNT_GREY:
                    M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_GREY_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_VARIANT_GREY:
                    M2C_FIELD(menu, void **, PAUSE_INFO_VARIANT_GREY_SLOT) = widget;
                    break;
                case PAUSE_TOP_ID_UNUSED_SLOT:
                    M2C_FIELD(menu, void **, PAUSE_INFO_UNUSED_SLOT) = widget;
                    break;
                }
            }
            index += 1;
            offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    user_pause_item_info_refresh(menu);
}
/* Enter or leave the pause menu's top screen slot: on enter save the sub-screen
 * display control, switch its BG mode to 7 and refresh the pause item-info panel;
 * on leave clear the overlay menu row and restore the saved display control.
 * NOTE (same execution): user_campaign_briefing_top_screen_slot_12 runs the same
 * slot lifecycle with an extra message-window clear and a different info refresh;
 * user_skirmish_setup_top_screen_slot_12 shares the enter/leave shape. */
s32 user_pause_menu_top_screen_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    void pause_item_info_refresh_alt(M2C_UNK);
    M2C_UNK splash_restore_dispcnt(M2C_UNK);
    M2C_UNK splash_save_dispcnt();
    extern s32 g_game_state_root;
    if (active != 0) {
        splash_save_dispcnt();
        *(s32 *)REG_DISPCNT_SUB = DISPCNT_BG_MODE_7 | (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK);
        pause_item_info_refresh_alt(screen);
    } else {
        menu_clear_row_if_visible(g_game_state_root, TOP_SCREEN_OVERLAY_MENU_ROW, 0);
        splash_restore_dispcnt(screen);
    }
    return 1;
}

/* Refresh the pause menu's compact item-info panel from the selected item instance.
 * Derive the count/variant availability flags, apply their grey-out and availability-label
 * states to the bound widgets, then format the count, colour and id texts.
 * Same execution as user_pause_item_info_refresh, item_info_widget_refresh and
 * equipment_item_info_refresh; only the widget-slot offsets and format strings differ. */
void pause_item_info_refresh_alt(M2C_UNK menu) {
    void item_info_character_item_flags(void *, void *, s32, s32, u8, s32);
    void item_info_variant_flags(void *, void *, s32, s32, u8, s32);
    void text_format(void *, void *, ...);
    void set_widget_text(void *, void *);
    void set_widget_text_id(void *, s32);
    extern u8 data_02157218[];
    extern char fmt_pause_item_count[], data_0214ed2c[];
    s32 itemKind;
    u32 code;
    s32 itemId;
    u32 flag;
    void *itemObj;
    void *widget;
    u16 color;
    u32 target;
    volatile u8 *widgetFlags;
    u8 countText[8];
    u8 altCountText[6];
    u8 colorText[6];
    volatile u8 itemFlags[4];

    if (M2C_FIELD(menu, void **, PAUSE_INFO_KIND_SLOT) && M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT)) {
        itemKind = M2C_FIELD(M2C_FIELD(menu, void **, PAUSE_INFO_KIND_SLOT), s8 *, 8);
        itemObj = M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT);
        itemId = (*(s32(**)(void *))((u8 *)*(void **)itemObj + 32))(itemObj);
        itemObj = M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT);
        code = (u8)((*(u8(**)(void *))((u8 *)*(void **)itemObj + 36))(itemObj) - 1) + 1;
        item_info_character_item_flags((void *)(itemFlags + 3), (void *)(itemFlags + 2), itemKind, itemId, (u8)code, 1);
        item_info_variant_flags((void *)(itemFlags + 1), (void *)itemFlags, itemKind, itemId, (u8)code, 1);
        color = *(u16 *)(data_02157218 + g_skirmish_session_state[20] * 164);
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_COUNT_GREY_SLOT);
        flag = itemFlags[2];
        if (flag) {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
        } else {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags |= ITEM_INFO_GREY_FLAG;
        }
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_COUNT_LABEL_SLOT);
        if (target) {
            flag = itemFlags[2];
            if (flag) {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
            } else {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags |= ITEM_INFO_GREY_FLAG;
            }
            code = itemFlags[3] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_LABEL_SLOT);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = code;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                M2C_FIELD(itemObj, volatile u8 *, 0) |= ITEM_INFO_WINDOW_REFRESH;
        }
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_VARIANT_GREY_SLOT);
        flag = itemFlags[0];
        if (flag) {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
        } else {
            widgetFlags = *(volatile u8 **)((u8 *)target + 4);
            *widgetFlags |= ITEM_INFO_GREY_FLAG;
        }
        target = M2C_FIELD(menu, u32 *, PAUSE_INFO_VARIANT_LABEL_SLOT);
        if (target) {
            flag = itemFlags[0];
            if (flag) {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags &= ~ITEM_INFO_GREY_FLAG;
            } else {
                widgetFlags = *(volatile u8 **)((u8 *)target + 4);
                *widgetFlags |= ITEM_INFO_GREY_FLAG;
            }
            code = itemFlags[1] ? ITEM_INFO_AVAILABLE_TEXT : ITEM_INFO_UNAVAILABLE_TEXT;
            widget = M2C_FIELD(menu, void **, PAUSE_INFO_VARIANT_LABEL_SLOT);
            M2C_FIELD(M2C_FIELD(widget, void **, 4), u16 *, 24) = code;
            itemObj = M2C_FIELD(widget, void **, 4);
            if (itemObj)
                M2C_FIELD(itemObj, volatile u8 *, 0) |= ITEM_INFO_WINDOW_REFRESH;
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_TEXT_SLOT)) {
            text_format(countText, fmt_pause_item_count, itemFlags[3], itemFlags[2]);
            set_widget_text(M2C_FIELD(menu, void **, PAUSE_INFO_COUNT_TEXT_SLOT), countText);
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_ALT_COUNT_SLOT)) {
            text_format(altCountText, fmt_pause_item_count, itemFlags[1], itemFlags[0]);
            set_widget_text(M2C_FIELD(menu, void **, PAUSE_INFO_ALT_COUNT_SLOT), altCountText);
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_COLOR_TEXT_SLOT)) {
            text_format(colorText, data_0214ed2c, color);
            set_widget_text(M2C_FIELD(menu, void **, PAUSE_INFO_COLOR_TEXT_SLOT), colorText);
        }
        if (M2C_FIELD(menu, void **, PAUSE_INFO_ID_TEXT_SLOT) && M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT))
            set_widget_text_id(M2C_FIELD(menu, void **, PAUSE_INFO_ID_TEXT_SLOT), M2C_FIELD(M2C_FIELD(menu, void **, PAUSE_INFO_ITEM_SLOT), s32 *, ITEM_INFO_TEXT_ID));
    }
}

/* Vtable slot 01 of the pause-menu top-screen item object: the deleting destructor runs the
 * shared non-deleting item-object teardown, frees the associated UI effect and returns the
 * object pointer. NOTE (same execution): byte-identical to user_main_menu_slot_01,
 * user_units_tab_slot_01, user_score_tab_slot_01, user_store_movies_slot_01,
 * user_single_player_menu_slot_01, user_rewards_slideshow_slot_01, user_red_brick_reward_slot_01,
 * user_multiplayer_menu_slot_01, user_movie_screen_slot_01, user_lobby_settings_slot_01,
 * user_lego_store_top_slot_01 and user_language_select_slot_01; user_pause_menu_top_screen_slot_00
 * runs the same teardown without the trailing effect_free. */
s32 user_pause_menu_top_screen_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free();
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

#pragma thumb on
/* Vtable slot 00 (non-deleting destructor) of the pause-menu top-screen item
 * object: run the shared item-object base cleanup, then return the object
 * unchanged.
 * NOTE (same execution): the clear-then-return-arg body is byte-identical to
 * user_units_tab_slot_00, user_score_tab_slot_00, user_store_movies_slot_00,
 * user_main_menu_slot_00, user_lobby_settings_slot_00,
 * user_multiplayer_menu_slot_00, user_movie_screen_slot_00,
 * user_single_player_menu_slot_00, user_rewards_slideshow_slot_00,
 * user_red_brick_reward_slot_00 and user_achievements_top_screen_slot_00. */
s32 user_pause_menu_top_screen_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return itemObject;
}

#pragma thumb on
/* Initialise a freshly allocated score/achievements screen node in place: run the
 * shared item-object base init, install the 13-slot score-screen vtable, record
 * `owner` as the result-state owner, construct the three 48-byte per-unit rows as
 * user-list entries, clear the trailing text-widget slots and install the node
 * action callback.
 * NOTE (same execution): init_skirmish_score_tree and init_item_screen use the
 * same base-init / vtable / user-list-entry construction skeleton, but this
 * function has no byte-identical whole-function twin. */
void *init_score_screen_node(void *screen, s32 owner) {
    M2C_UNK cxx_construct_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    extern M2C_UNK g_score_screen_vtable;
    extern M2C_UNK score_screen_node_action;
    extern M2C_UNK user_list_entry_init;
    extern M2C_UNK user_list_entry_destroy;

    item_object_base_init((M2C_UNK **)screen, SCORE_ITEM_CLASS, 0);
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_score_screen_vtable;
    M2C_FIELD(screen, s32 *, SCORE_STATE_OWNER_SLOT) = owner;
    cxx_construct_array((u8 *)screen + SCORE_ROW_BASE, SCORE_ROW_COUNT, SCORE_ROW_STRIDE, &user_list_entry_init, &user_list_entry_destroy);
    M2C_FIELD(screen, s32 *, SCORE_TIME_TEXT_SLOT) = 0;
    M2C_FIELD(screen, s32 *, SCORE_STATE_A_TEXT_SLOT) = 0;
    M2C_FIELD(screen, s32 *, SCORE_STATE_B_TEXT_SLOT) = 0;
    M2C_FIELD(screen, M2C_UNK **, ITEM_EVT_CALLBACK) = &score_screen_node_action;
    return screen;
}

void user_score_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_score_screen_text_path;
    TextBuffer titleText;

    /* Load the score screen's "UI\\Game\\ScoreScreen.bin" title into a stack
     * TextBuffer, install it on the item object, then free the buffer.
     * NOTE (same execution): user_profile_select_slot_06,
     * user_cheat_keyboard_screen_slot_06 and user_pause_menu_top_screen_slot_06
     * run this identical body with their own title paths. */
    text_load_from_string((M2C_UNK *)&titleText, &g_score_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
extern "C" void *score_screen_node_add(s32 owner, void *parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK menu_tree_link_tail(s32, s32, M2C_UNK);
    void *init_score_screen_node(void *, s32);
    void user_score_screen_refresh(void *);
    extern M2C_UNK data_0214edb0;
    extern M2C_UNK g_ui_state;
    void *otherChild1, *otherChild2, *otherChild3;
    void *newChild1, *newChild2, *newChild3, *newChild4, *menuNode;
    s32 i;
    void *row;

    /* Get or create the score/achievements screen menu node cached in the UI
     * state block, then link `parent` under it. A fresh node is allocated and
     * set up by init_score_screen_node; a cached one is rebound to `owner` and
     * refreshed by user_score_screen_refresh. The remainder reconciles the
     * three-level next() chains of the two trees with menu_tree_compare and
     * detaches leftover tails with menu_tree_link_tail.
     * NOTE: get_or_create_user_pause_menu_node, item_info_node_add, get_or_create_objectives_tab_screen, weapon_menu_create and
     * objectives_menu_node_add run this exact same execution pattern; they
     * differ only in the cache slot, allocator arguments and per-menu setup. */
    menuNode = M2C_FIELD(&g_ui_state, void **, 96);
    if (!menuNode) {
        menuNode = effect_alloc(224, &data_0214edb0, 48);
        if (menuNode)
            menuNode = init_score_screen_node(menuNode, owner);
    } else {
        M2C_FIELD(menuNode, s32 *, 60) = owner;
        user_score_screen_refresh(menuNode);
    }
    menu_tree_compare(parent, (void **)menuNode, M2C_FIELD(menuNode, u8 *, 16) == 0, 0);
    if (((VtblD70a8 *)menuNode)->m3()) {
        if (parent) {
            otherChild1 = ((VtblD70a8 *)parent)->m3();
            newChild1 = ((VtblD70a8 *)menuNode)->m3();
            menu_tree_compare(otherChild1, (void **)newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblD70a8 *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((VtblD70a8 *)otherChild1)->m3();
                    newChild2 = ((VtblD70a8 *)newChild1)->m3();
                    menu_tree_compare(otherChild2, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblD70a8 *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((VtblD70a8 *)otherChild2)->m3();
                            newChild3 = ((VtblD70a8 *)newChild2)->m3();
                            menu_tree_compare(otherChild3, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblD70a8 *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((VtblD70a8 *)newChild3)->m3();
                                    menu_tree_link_tail((s32)newChild4, (s32)((VtblD70a8 *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((VtblD70a8 *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((VtblD70a8 *)newChild2)->m3();
                            menu_tree_compare(0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((VtblD70a8 *)newChild3)->m3()) {
                                menu_tree_link_tail((s32)((VtblD70a8 *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((VtblD70a8 *)newChild1)->m3();
                    menu_tree_compare(0, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((VtblD70a8 *)newChild2)->m3()) {
                        newChild3 = ((VtblD70a8 *)newChild2)->m3();
                        menu_tree_compare(0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((VtblD70a8 *)newChild3)->m3()) {
                            menu_tree_link_tail((s32)((VtblD70a8 *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((VtblD70a8 *)menuNode)->m3();
            menu_tree_compare(0, (void **)newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((VtblD70a8 *)newChild1)->m3()) {
                newChild2 = ((VtblD70a8 *)newChild1)->m3();
                menu_tree_compare(0, (void **)newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((VtblD70a8 *)newChild2)->m3()) {
                    newChild3 = ((VtblD70a8 *)newChild2)->m3();
                    menu_tree_compare(0, (void **)newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((VtblD70a8 *)newChild3)->m3()) {
                        menu_tree_link_tail((s32)((VtblD70a8 *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    i = 0;
    row = menuNode;
    do {
        M2C_FIELD(row, u8 *, 66) = 1;
        row = (u8 *)row + 48;
        i++;
    } while (i < 3);
    return menuNode;
}
#pragma cplusplus off
/* Refresh the user score screen: format the elapsed match time from the global
 * millisecond tick counter (message 236, "%02d%02d%02d"), choose the two state
 * labels, then for each unit format its skirmish stats and unit number into the
 * per-unit score row and clear that row's dirty flag.
 * NOTE (same execution): setup_skirmish_score_text runs this same refresh on the
 * skirmish-results node; only its widget slots and text ids differ. */
void user_score_screen_refresh(void *screen) {
    void text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    void text_build_message(void *, s32, void *, ...);
    void set_widget_text_object(void *, void *);
    void set_widget_text_id(void *, s32);
    void text_format(void *, void *, ...);
    void set_widget_text(void *, void *);
    void user_list_set_disabled(void *);
    u32 unitIndex;
    u32 statOffset;
    void *p;
    s32 minute;
    long long elapsedMs;
    s32 hour;
    long long totalMinutes;
    M2C_UNK timeText[3];
    u8 numberText[8];

    if (M2C_FIELD(screen, void **, SCORE_TIME_TEXT_SLOT)) {
        text_init(timeText);
        elapsedMs = M2C_FIELD(g_skirmish_session_state, long long *, SKIRMISH_ELAPSED_MS);
        totalMinutes = elapsedMs / 60000;
        minute = totalMinutes % 60;
        hour = (totalMinutes - minute) / 60;
        text_build_message(timeText, 236, data_0214edb4, hour, minute, (s32)((elapsedMs / 1000) % 60));
        set_widget_text_object(M2C_FIELD(screen, void **, SCORE_TIME_TEXT_SLOT), timeText);
        text_free(timeText);
    }
    p = M2C_FIELD(screen, void **, SCORE_STATE_A_TEXT_SLOT);
    if (p) {
        switch (M2C_FIELD(M2C_FIELD(screen, void **, SCORE_STATE_OWNER_SLOT), s32 *, SCORE_STATE_KIND)) {
        case 0:
            set_widget_text_id(p, 154);
            break;
        case 1:
            set_widget_text_id(p, 153);
            break;
        case 2:
            set_widget_text_id(p, 152);
            break;
        }
    }
    p = M2C_FIELD(screen, void **, SCORE_STATE_B_TEXT_SLOT);
    if (p) {
        switch (M2C_FIELD(M2C_FIELD(screen, void **, SCORE_STATE_OWNER_SLOT), s32 *, SCORE_STATE_KIND)) {
        case 0:
            set_widget_text_id(p, 106);
            break;
        case 1:
            set_widget_text_id(p, 104);
            break;
        case 2:
            set_widget_text_id(p, 105);
            break;
        }
    }
    unitIndex = 0;
    M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR) = 0;
    if (g_dir_effect_rank_state[SKIRMISH_UNIT_COUNT] > unitIndex) {
        do {
            statOffset = (u8)unitIndex * SKIRMISH_UNIT_STAT_STRIDE;
            p = M2C_FIELD(M2C_FIELD((u8 *)screen + M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR) * SCORE_ROW_STRIDE, void **, SCORE_ROW_WIDGETS), void **, SCORE_STAT_WIDGET);
            if (p && M2C_FIELD(p, void **, SCORE_NUM_WIDGET))
                set_widget_text_object(M2C_FIELD(p, void **, SCORE_NUM_WIDGET), g_unit_skirmish_stats + statOffset);
            p = M2C_FIELD(M2C_FIELD((u8 *)screen + M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR) * SCORE_ROW_STRIDE, void **, SCORE_ROW_WIDGETS), void **, SCORE_NUM_WIDGET);
            if (p && M2C_FIELD(p, void **, SCORE_NUM_WIDGET)) {
                text_format(numberText, data_0214edc4, M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR) + 1);
                set_widget_text(M2C_FIELD(p, void **, SCORE_NUM_WIDGET), numberText);
            }
            user_list_set_disabled((u8 *)screen + SCORE_ROW_BASE + M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR) * SCORE_ROW_STRIDE);
            unitIndex++;
            M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR)++;
        } while (unitIndex < g_dir_effect_rank_state[SKIRMISH_UNIT_COUNT]);
    }
}

#pragma cplusplus on
extern "C" void score_menu_rebuild_chain(void *scoreMenu) {
    /* Rebuild the score menu's widget chain from the cached node in g_item_objects
     * at this menu's item index, reconciling up to four levels of next() links
     * with menu_tree_compare/menu_tree_link_reverse, then refresh the menu sound state.
     * The same three-level reconciliation executes in item_menu_rebuild_chain,
     * weapon_menu_rebuild_chain, user_create_new_profile_menu_rebuild_chain, multiplayer_menu_rebuild_chain,
     * equipment_menu_rebuild_chain, score_screen_node_add and
     * get_or_create_objectives_tab_screen; only the menu object, g_item_objects
     * lookup and trailing state update differ. */
    void *other;
    void *menu;
    s32 collapsed;
    s32 itemIndex;

    menu = scoreMenu;
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        other = ((void **)&g_item_objects)[itemIndex];
    } else {
        other = NULL;
    }
    if (other == NULL) {
        return;
    }
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblD70a8 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach3;
    }
    other = ((VtblD70a8 *)other)->m3();
    menu = ((VtblD70a8 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblD70a8 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach2;
    }
    other = ((VtblD70a8 *)other)->m3();
    menu = ((VtblD70a8 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblD70a8 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach1;
    }
    other = ((VtblD70a8 *)other)->m3();
    menu = ((VtblD70a8 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, (void **)other, collapsed, 1);
    if (((VtblD70a8 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach0;
    }
    menu = ((VtblD70a8 *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, (M2C_UNK)((VtblD70a8 *)other)->m3(), 1);
    goto done;

detach0:
    menu = ((VtblD70a8 *)menu)->m3();
    menu_tree_link_reverse((M2C_UNK)menu, 0, 1);
    goto done;

detach1:
    other = ((VtblD70a8 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblD70a8 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblD70a8 *)other)->m3(), 0, 1);
    goto done;

detach2:
    other = ((VtblD70a8 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblD70a8 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblD70a8 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblD70a8 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblD70a8 *)other)->m3(), 0, 1);
    goto done;

detach3:
    other = ((VtblD70a8 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblD70a8 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblD70a8 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblD70a8 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblD70a8 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, (void **)NULL, collapsed, 1);
    if (((VtblD70a8 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse((M2C_UNK)((VtblD70a8 *)other)->m3(), 0, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}

#pragma cplusplus off
void ui_manager_set_active_widget(void *);
void widget_group_set_entry(void *, s32, void *, s32, s32);
/* Wire the score screen's menu-tree widgets into the screen node: bind the time
 * and result-state labels, build each per-unit stat/number row and install a
 * click handler on button widgets, then refresh the score screen and activate
 * it.  NOTE: user_skirmish_score_slot_08 runs this same scan-and-wire execution
 * with the skirmish node layout; user_campaign_score_slot_08 follows the same
 * widget-scan pattern with a different set of widget ids. */
void user_score_screen_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    extern M2C_UNK score_screen_rebuild_button_callback;  /* button handler: rebuild the score menu chain on widget id 628 */
    u32 i;
    u32 offset, kind, zero;
    s32 id, rowIndex;
    void *widget, *data, *rowBase;
    u8 *ptr;
    user_screen_type_slot_08();
    zero = 0;
    i = zero;
    if (zero < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2)) {
        offset = i;
        rowBase = (u8 *)screen + SCORE_ROW_BASE;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, 28) + offset, void **, 12);
            data = M2C_FIELD(widget, void **, 4);
            if (data)
                id = M2C_FIELD(data, u16 *, 2);
            else
                id = 65535;
            if (id != 65535) {
                switch (id) {
                case SCORE_WID_TIME_TEXT:
                    M2C_FIELD(screen, void **, SCORE_TIME_TEXT_SLOT) = widget;
                    break;
                case SCORE_WID_STATE_A:
                    M2C_FIELD(screen, void **, SCORE_STATE_A_TEXT_SLOT) = widget;
                    break;
                case SCORE_WID_STATE_B:
                    M2C_FIELD(screen, void **, SCORE_STATE_B_TEXT_SLOT) = widget;
                    break;
                case SCORE_WID_STAT_ROW_FIRST:
                case SCORE_WID_STAT_ROW_FIRST + 1:
                case SCORE_WID_STAT_ROW_FIRST + 2:
                    rowIndex = (id - SCORE_WID_STAT_ROW_FIRST) * SCORE_ROW_STRIDE;
                    widget_group_set_entry((u8 *)rowBase + rowIndex, 1, widget, 0, 0);
                    user_list_set_disabled((u8 *)rowBase + rowIndex);
                    break;
                case SCORE_WID_NUM_ROW_FIRST:
                case SCORE_WID_NUM_ROW_FIRST + 1:
                case SCORE_WID_NUM_ROW_FIRST + 2:
                    rowIndex = (id - SCORE_WID_NUM_ROW_FIRST) * SCORE_ROW_STRIDE;
                    widget_group_set_entry((u8 *)rowBase + rowIndex, 0, widget, 0, 0);
                    user_list_set_disabled((u8 *)rowBase + rowIndex);
                    break;
                }
                data = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, 28) + offset, void **, 12);
                ptr = M2C_FIELD(data, u8 **, 4);
                if (ptr)
                    kind = (u32)(*ptr << 24) >> 28;
                else
                    kind = 14;
                if (kind == 1)
                    M2C_FIELD(data, void **, 8) = &score_screen_rebuild_button_callback;
            }
            offset += 4;
            i++;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2));
    }
    user_score_screen_refresh(screen);
    ui_manager_set_active_widget(screen);
}
s32 func_020d7dbc(void *node, M2C_UNK scoreMenu) {
    void score_menu_rebuild_chain(void *);
    s32 handled;
    u8 flag29;

    /* Rebuild the score menu's widget chain when this node's action gate and modal
     * flags are clear and its action code is SCORE_ACT_REBUILD.  Also known as
     * score_screen_node_action.  Same execution as user_store_hints_submenu_handler,
     * func_020cf1fc, func_020d2a84 and user_store_maps_node_action; only the rebuild
     * helper differs. */
    handled = 0;
    if ((M2C_FIELD(node, s32 *, SCORE_NODE_GATE) == 0) && (M2C_FIELD(node, u8 *, SCORE_NODE_FLAG28) == 0)) {
        flag29 = M2C_FIELD(node, u8 *, SCORE_NODE_FLAG29);
        if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, SCORE_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, SCORE_NODE_ACTION) == SCORE_ACT_REBUILD)) {
            score_menu_rebuild_chain(scoreMenu);
            handled = 1;
        }
    }
    return handled;
}

s32 user_score_screen_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK splash_restore_dispcnt(M2C_UNK);
    M2C_UNK splash_save_dispcnt();
    /* Score-screen vtable slot 12: on activation save the splash DISPCNT and
     * switch the sub engine to BG mode 7; on deactivation restore the saved
     * DISPCNT. Always reports success (1).
     * NOTE (same execution): user_pause_menu_top_screen_slot_12 runs this same
     * save / BG-mode-7 / restore lifecycle (with an extra item-info refresh and
     * overlay-row clear); user_campaign_briefing_top_screen_slot_12 and
     * user_skirmish_setup_top_screen_slot_12 share the activate/deactivate
     * skeleton but call screen-specific helpers. */
    if (active != 0) {
        splash_save_dispcnt();
        *(s32 *)REG_DISPCNT_SUB = DISPCNT_BG_MODE_7 | (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK);
    } else {
        splash_restore_dispcnt(screen);
    }
    return 1;
}

s32 score_screen_rebuild_button_callback(void *widget, M2C_UNK unusedKind, void *scoreMenu) {
    s32 user_button_widget_handle_input(void);
    void score_menu_rebuild_chain(void *);
    s32 handled = 0;
    /* Score-screen button-widget click handler: after the shared user-button input pass,
     * read the clicked widget's descriptor id (USER_TAB_INVALID_ITEM_ID when absent) and
     * rebuild the score menu chain on SCORE_WID_REBUILD_CHAIN.  Same execution as
     * campaign_score_button_callback, maps_purchase_callback, rewards_slideshow_button_handler
     * and cheats_screen_button_callback; only the ids and callees differ. */
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        void *desc = M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR);
        u32 widgetId;
        if (desc != NULL) {
            widgetId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }
        if (widgetId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        if (widgetId == SCORE_WID_REBUILD_CHAIN) {
            score_menu_rebuild_chain(scoreMenu);
            handled = 1;
        }
    }
    return handled;
}

#pragma thumb on
/*
 * Score-screen vtable slot 9: forward-updates every visible list row, then
 * formats the session's elapsed time into the time text widget while the query
 * state's active flag is set, hands the screen to the achievements-screen update
 * and clears the menu-tree refresh flag. The elapsed-time formatting block is
 * the same one used by func_020d786c and func_020c58b4 with other text widgets.
 */
void user_score_screen_slot_09(void *screen) {
    void user_list_items_forward_update(void *, int, void *);
    void *get_query_state(void);
    void get_time_ms(void);
    void skirmish_session_add_elapsed(void);
    void text_init(void *);
    void text_build_message(void *, int, void *, ...);
    void set_widget_text_object(void *, void *);
    int text_free(int *);
    void user_achievements_top_screen_slot_09(void *);
    u32 rowIndex;
    u8 *row;
    s64 elapsedMs, totalMinutes;
    int minute, hour, second;
    int timeText[3];
    rowIndex = 0;
    if (rowIndex < M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR)) {
        row = (u8 *)screen + SCORE_ROW_BASE;
        do {
            user_list_items_forward_update(row, ((u32)M2C_FIELD(M2C_FIELD(screen, void **, SCORE_TREE_SLOT), u8 *, 0) << 26) >> 31, screen);
            rowIndex++;
            row += SCORE_ROW_STRIDE;
        } while (rowIndex < M2C_FIELD(screen, u8 *, SCORE_ROW_CURSOR));
    }
    if (M2C_FIELD(screen, void **, SCORE_TIME_TEXT_SLOT) && M2C_FIELD(get_query_state(), u8 *, QUERY_STATE_ACTIVE)) {
        get_time_ms();
        skirmish_session_add_elapsed();
        text_init(timeText);
        elapsedMs = *(s64 *)(g_skirmish_session_state + SKIRMISH_ELAPSED_MS);
        totalMinutes = elapsedMs / 60000;
        minute = totalMinutes % 60;
        hour = (totalMinutes - minute) / 60;
        second = (elapsedMs / 1000) % 60;
        text_build_message(timeText, 236, data_0214edb4, hour, minute, second);
        set_widget_text_object(M2C_FIELD(screen, void **, SCORE_TIME_TEXT_SLOT), timeText);
        text_free(timeText);
    }
    user_achievements_top_screen_slot_09(screen);
    M2C_FIELD(M2C_FIELD(screen, void **, SCORE_TREE_SLOT), u8 *, 0) &= ~SCORE_TREE_REFRESH_FLAG;
}
/* Deleting destructor for the campaign score screen: destroy the three 48-byte
 * per-unit user-list rows starting at SCORE_ROW_BASE, run the item-object base
 * teardown, then free the screen block and return it (C++ deleting-dtor return).
 * NOTE (same execution): user_skirmish_score_slot_01 is the same
 * destroy-array / base-cleanup / effect_free / return skeleton with a different
 * row array and count; user_score_screen_slot_00 and
 * user_skirmish_score_slot_00 omit the final effect_free. */
s32 score_screen_destroy(s32 screen) {
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK user_list_entry_destroy;

    cxx_destroy_array(screen + SCORE_ROW_BASE, SCORE_ROW_COUNT, SCORE_ROW_STRIDE, &user_list_entry_destroy);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

s32 user_score_screen_slot_00(s32 screen) {
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK user_list_entry_destroy;

    /* Plain (non-deleting) destructor for the user score screen: destroy the three
     * 48-byte per-unit user-list rows at SCORE_ROW_BASE, run the item-object base
     * teardown and return the screen block. NOTE (same execution):
     * user_skirmish_score_slot_00 is the identical destroy-array / base-cleanup /
     * return skeleton with four rows at +68 instead of three at +64;
     * score_screen_destroy and user_skirmish_score_slot_01 run these same steps
     * plus a trailing effect_free. */
    cxx_destroy_array(screen + SCORE_ROW_BASE, SCORE_ROW_COUNT, SCORE_ROW_STRIDE, &user_list_entry_destroy);
    item_object_base_cleanup(screen);
    return screen;
}

M2C_UNK **init_score_tab_screen(M2C_UNK **screen) {
    M2C_UNK item_object_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK score_tab_screen_vtable;
    extern M2C_UNK score_tab_label_path;
    M2C_UNK label[3];

    /* Build the score-tab screen: seed the base item object (class 90, kind 0),
     * install its vtable, load the ScoreTab.bin path as deferred label text,
     * attach that text and release the temporary buffer.
     * NOTE (same execution): init_units_tab_screen and init_objectives_tab_screen
     * run this same base-init / vtable / load-text / install-text / free / return
     * sequence; only the class id, vtable and label path differ. */
    item_object_base_init(screen, SCORE_TAB_ITEM_CLASS, 0);
    *screen = &score_tab_screen_vtable;
    text_load_from_string(label, &score_tab_label_path);
    item_object_install_text(screen, label);
    text_free(label);
    return screen;
}
