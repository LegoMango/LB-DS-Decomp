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
void user_skirmish_faction_select_slot_08(void *menu) {
    void init_army_blueprint_menu_list(), skirmish_faction_select_init_icon_list(), user_list_rebuild_from_catalog(), menu_item_reset(void *);
    int ui_manager_set_active_widget(void *);
    void *get_hud_context(void);
    void hud_set_icon_index(void *, int), hud_refresh_unit_icons(void *);
    s32 user_list_set_selection(void *, u8, s32, s32);
    void user_list_install_selection_widget(void *, void *, s32), scroll_widget_set_linked_list(void *, void *);
    extern s32 func_020c5110(void *), skirmish_faction_select_scroll_item_callback(void *, s32, void *), user_skirmish_faction_select_item_callback(void *, s32, void *);
    void *item, *info, *first, *second, *third, *p;
    u32 i, kind;
    s32 id;
    user_screen_type_slot_08();
    first = 0;
    second = 0;
    third = 0;
    M2C_FIELD(M2C_FIELD(menu, void **, 28), u8 *, 3) = 55;
    for (i = 0; i < M2C_FIELD(M2C_FIELD(menu, void **, 28), u8 *, 2); i++) {
        item = ((void **)M2C_FIELD(menu, void **, 28))[i + 3];
        info = M2C_FIELD(item, void **, 4);
        id = info ? M2C_FIELD(info, u16 *, 2) : 65535;
        if (id == 65535)
            continue;
        switch (id) {
        case 251:
            M2C_FIELD(menu, void **, 144) = item;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(menu, void **, 144), void **, 4), u8 *, 0) |= 2;
            break;
        case 522:
            M2C_FIELD(menu, void **, 112) = item;
            init_army_blueprint_menu_list(menu, item);
            user_list_set_selection(M2C_FIELD(menu, void **, 112), 0, 0, 0);
            break;
        case 523:
            first = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 524:
            M2C_FIELD(menu, void **, 116) = item;
            break;
        case 350:
            user_list_rebuild_from_catalog(menu, item);
            M2C_FIELD(((void **)M2C_FIELD(menu, void **, 28))[i + 3], void **, 8) = func_020c5110;
            break;
        case 355:
            third = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            M2C_FIELD(((void **)M2C_FIELD(menu, void **, 28))[i + 3], void **, 8) = skirmish_faction_select_scroll_item_callback;
            break;
        case 525:
            second = item;
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 526:
            M2C_FIELD(menu, void **, 120) = item;
            init_army_blueprint_menu_list(menu);
            user_list_set_selection(M2C_FIELD(menu, void **, 120), 1, 0, 0);
            break;
        case 252:
            M2C_FIELD(menu, void **, 148) = item;
            break;
        case 253:
            M2C_FIELD(menu, void **, 152) = item;
            break;
        case 254:
            M2C_FIELD(menu, void **, 156) = item;
            break;
        case 527:
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 528:
            M2C_FIELD(menu, void **, 128) = item;
            break;
        case 529:
            M2C_FIELD(item, u8 *, 91) = 1;
            break;
        case 272:
            M2C_FIELD(menu, void **, 136) = item;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(menu, void **, 136), void **, 4), u8 *, 0) |= 2;
            break;
        case 273:
            M2C_FIELD(menu, void **, 140) = item;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(menu, void **, 140), void **, 4), u8 *, 0) |= 2;
            break;
        }
        p = ((void **)M2C_FIELD(menu, void **, 28))[i + 3];
        info = M2C_FIELD(p, void **, 4);
        kind = info ? (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28 : 14;
        if (kind == 13)
            M2C_FIELD(p, void **, 8) = func_020c5110;
        p = ((void **)M2C_FIELD(menu, void **, 28))[i + 3];
        info = M2C_FIELD(p, void **, 4);
        kind = info ? (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28 : 14;
        if (kind == 8)
            M2C_FIELD(p, void **, 8) = skirmish_faction_select_scroll_item_callback;
        p = ((void **)M2C_FIELD(menu, void **, 28))[i + 3];
        info = M2C_FIELD(p, void **, 4);
        kind = info ? (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28 : 14;
        if (kind == 1)
            M2C_FIELD(p, void **, 8) = user_skirmish_faction_select_item_callback;
    }
    if (M2C_FIELD(menu, void **, 116)) {
        skirmish_faction_select_init_icon_list(menu, M2C_FIELD(menu, void **, 116));
        if (M2C_FIELD(menu, void **, 136))
            user_list_install_selection_widget(M2C_FIELD(menu, void **, 116), M2C_FIELD(menu, void **, 136), 31);
        user_list_set_selection(M2C_FIELD(menu, void **, 116), 0, 0, 0);
    }
    if (third)
        scroll_widget_set_linked_list(third, M2C_FIELD(menu, void **, 132));
    if (first)
        scroll_widget_set_linked_list(first, M2C_FIELD(menu, void **, 112));
    if (second)
        scroll_widget_set_linked_list(second, M2C_FIELD(menu, void **, 116));
    menu_item_reset(menu);
    hud_set_icon_index(get_hud_context(), 0);
    hud_refresh_unit_icons(get_hud_context());
    ui_manager_set_active_widget(menu);
}

/* Activates or deactivates the skirmish faction-select screen: when active it
   sets sub BG mode 0 and raises the hidden bit in the info byte of five bound
   widgets; when inactive it clears the preview menu row and resets the preview
   state. NOTE (same execution): the toggle/reset shape is shared by the other
   user_*_slot_12 hooks, but this screen's widget set has no byte-identical twin. */
s32 user_skirmish_faction_select_slot_12(void *screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    M2C_UNK gfx_set_sub_bg_mode(M2C_UNK);
    extern s32 g_game_state_root;
    u8 *listFlags;
    u8 *targetFlags;
    u8 *widget252Flags;
    u8 *widget253Flags;
    u8 *widget254Flags;

    if (active != 0) {
        gfx_set_sub_bg_mode(0);
        listFlags = M2C_FIELD(M2C_FIELD(screen, void **, FSSEL_LIST_SLOT), u8 **, FSSEL_WIDGET_INFO);
        *listFlags |= FSSEL_INFO_FLAG_HIDDEN;
        targetFlags = M2C_FIELD(M2C_FIELD(screen, void **, FSSEL_TARGET_SLOT), u8 **, FSSEL_WIDGET_INFO);
        *targetFlags |= FSSEL_INFO_FLAG_HIDDEN;
        widget252Flags = M2C_FIELD(M2C_FIELD(screen, void **, FSSEL_FLAG_WIDGET_252), u8 **, FSSEL_WIDGET_INFO);
        *widget252Flags |= FSSEL_INFO_FLAG_HIDDEN;
        widget253Flags = M2C_FIELD(M2C_FIELD(screen, void **, FSSEL_FLAG_WIDGET_253), u8 **, FSSEL_WIDGET_INFO);
        *widget253Flags |= FSSEL_INFO_FLAG_HIDDEN;
        widget254Flags = M2C_FIELD(M2C_FIELD(screen, void **, FSSEL_FLAG_WIDGET_254), u8 **, FSSEL_WIDGET_INFO);
        *widget254Flags |= FSSEL_INFO_FLAG_HIDDEN;
    } else {
        menu_clear_row_if_visible(g_game_state_root, FSSEL_DEACTIVATE_ROW, 1);
        M2C_FIELD(screen, s16 *, FSSEL_PREVIEW_LAST_INDEX) = -1;
        M2C_FIELD(screen, s8 *, FSSEL_PREVIEW_CHECK_FLAG) = 0;
        M2C_FIELD(screen, s8 *, FSSEL_PREVIEW_DIRTY) = 0;
        M2C_FIELD(screen, s32 *, FSSEL_PREVIEW_HANDLE) = 0;
    }
    return 1;
}

/* Kind-1 activation callback installed by user_skirmish_faction_select_slot_08.
 * Once the user-button widget reports activation, read the item's info id and
 * step the faction value, rebuild the menu tree, refresh the faction preview,
 * or play the confirm effect.
 * NOTE (same execution): user_opponent_setup_item_callback, user_single_player_menu_button_handler and user_multiplayer_menu_button_handler run the
 * same input-test / info-id switch on other menus, differing only in the callees;
 * cases 252 and 254 here also share one body. */
s32 user_skirmish_faction_select_item_callback(void *itemNode, M2C_UNK event, void *screen) {
    s32 menu_tree_refresh_view(void *);
    s32 skirmish_faction_select_confirm_effect(void *);
    void skirmish_faction_select_step_value(void *, s32);
    s32 skirmish_faction_select_apply_item_effect(void *);
    s32 user_button_widget_handle_input(void);
    s32 handled;
    u16 itemId;
    void *info;

    handled = 0;
    if (user_button_widget_handle_input() == 1) {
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
            skirmish_faction_select_step_value(screen, -1);
            handled = 1;
            break;
        case MENU_ITEM_CMD_STEP_UP:
        case MENU_ITEM_CMD_STEP_UP_ALT:
            skirmish_faction_select_step_value(screen, 1);
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            menu_tree_refresh_view(screen);
            handled = 1;
            break;
        case MENU_ITEM_CMD_ACTIVATE:
            skirmish_faction_select_apply_item_effect(screen);
            handled = 1;
            break;
        case 361: /* play the confirm effect */
            skirmish_faction_select_confirm_effect(screen);
            handled = 1;
            break;
        }
    }
    return handled;
}
