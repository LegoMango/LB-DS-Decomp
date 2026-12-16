/* 39 functions from 0x020AECA4 to 0x020AFC94 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct AedVirtual {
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
    virtual s32 m12(s32);
};
/* Interface of a linked menu-tree node. m3() is the child/"next" accessor:
 * it returns the following node in the sibling chain, or NULL at the end. */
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
extern void *achievements_menu_layout;

#pragma thumb on
/* Destructor (vtable slot 01) of the quick-dialog screen: free the two TextBuffers
 * embedded in its DialogChoices block, tear down the item-object base and release
 * the effect allocation holding the screen. NOTE (same execution): the free-both-
 * texts / base-cleanup / effect-free skeleton is shared with the other *_slot_01
 * destructors (user_text_widget_slot_01, user_legal_slot_01,
 * user_format_dialog_slot_01, ...); no byte-identical whole-function twin. */
s32 user_quick_dialog_destroy(s32 dialog) {
    text_free(dialog + USER_DLG_CHOICES_TEXT2);
    text_free(dialog + USER_DLG_CHOICES_TEXT);
    item_object_base_cleanup(dialog);
    effect_free(dialog);
    return dialog;
}

/* Vtable slot 00 destructor of the quick-dialog screen: frees the two TextBuffers embedded
 * in its DialogChoices block, tears down the item-object base and returns the screen pointer
 * (slot 01 does the same and additionally releases the effect allocation). NOTE (same execution):
 * byte-identical with the other *_slot_00 screen destructors, which free their own two texts
 * at different field offsets. */
s32 user_quick_dialog_destructor(s32 dialog) {
    M2C_UNK text_free(s32);
    text_free(dialog + USER_DLG_CHOICES_TEXT2);
    text_free(dialog + USER_DLG_CHOICES_TEXT);
    item_object_base_cleanup(dialog);
    return dialog;
}

/* Constructs the user Wi-Fi screen: base-inits it as USER_WI_FI_SCREEN_ITEM_CLASS,
 * installs its vtable, clears both widget slots and the selection, then loads
 * "UI/Common/WiFiScreen.bin" into a temporary TextBuffer, installs it and frees it.
 * NOTE (same execution): the load/install/free sequence is byte-identical to the
 * *_slot_06 text installers; the constructor skeleton is shared with other screen
 * initializers (class id, vtable and fields differ); no byte-identical twin. */
M2C_UNK init_user_wi_fi_screen(M2C_UNK screen) {
    M2C_UNK item_object_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(s32);
    extern M2C_UNK g_user_wi_fi_screen_vtable;
    extern M2C_UNK g_wi_fi_screen_text_path;
    M2C_UNK text[3];

    item_object_base_init((M2C_UNK **)screen, USER_WI_FI_SCREEN_ITEM_CLASS, 1);
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_wi_fi_screen_vtable;
    M2C_FIELD(screen, s8 *, 60) = 1;
    M2C_FIELD(screen, s32 *, 64) = -1;
    M2C_FIELD(screen, s32 *, USER_WI_FI_SCREEN_LIST_WIDGET) = 0;
    M2C_FIELD(screen, s32 *, USER_WI_FI_SCREEN_OTHER_WIDGET) = 0;
    text_load_from_string(text, &g_wi_fi_screen_text_path);
    item_object_install_text(screen, text);
    text_free((s32)text);
    return screen;
}

/* Non-deleting destructor (vtable slot 00) of the user Wi-Fi screen: run the shared
 * item-object base cleanup (restore the item vtable, drop any deferred-refresh tree,
 * clear the item object) on `screen` and return it unchanged.
 * NOTE (same execution): byte-identical to user_units_tab_slot_00, user_score_tab_slot_00,
 * user_main_menu_slot_00, user_achievements_top_screen_slot_00 and user_campaign_briefing_item_dtor;
 * the same clear-then-return-arg body recurs across the user_*_slot_00 non-deleting
 * destructors; user_wi_fi_screen_slot_01 runs the same teardown plus a trailing effect_free. */
s32 user_wi_fi_screen_slot_00(s32 screen) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup(screen);
    return screen;
}

/* Deleting destructor (vtable slot 01) of the user Wi-Fi screen: runs the plain item-object
 * base teardown, then frees the effect allocation holding the screen and returns its handle.
 * NOTE (same execution): byte-identical to the other slot_01 cleanup-then-effect_free
 * destructors (user_units_tab_slot_01, user_score_tab_slot_01, user_pause_menu_top_screen_slot_01);
 * user_wi_fi_screen_slot_00 is the same base teardown without the trailing effect_free. */
s32 user_wi_fi_screen_slot_01(s32 screen) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(screen);
    return screen;
}

/* Returns the user Wi-Fi screen effect cached in g_ui_state, creating and
 * constructing it on first use, and sets its effect-active mode (1 active,
 * 0 inactive). NOTE (same execution): the screen-construction skeleton is shared
 * with the other item-object screen initializers; no byte-identical whole-function
 * twin of this lazy-create wrapper is known. */
s32 user_wi_fi_screen_ensure_active(M2C_UNK unused, s32 active) {
    M2C_UNK effect_alloc(s32, M2C_UNK *, s32);
    M2C_UNK init_user_wi_fi_screen(M2C_UNK);
    void user_wi_fi_screen_set_effect_active(void *, s32);
    extern M2C_UNK g_user_wi_fi_screen_effect_tag;
    extern M2C_UNK g_ui_state;
    M2C_UNK *screen;

    screen = (M2C_UNK *)M2C_FIELD(&g_ui_state, s32 *, UI_STATE_WI_FI_SCREEN);
    if (screen == NULL) {
        screen = (M2C_UNK *)effect_alloc(USER_WI_FI_SCREEN_EFFECT_SIZE, &g_user_wi_fi_screen_effect_tag, USER_WI_FI_SCREEN_EFFECT_KIND);
        if (screen != NULL) {
            screen = (M2C_UNK *)init_user_wi_fi_screen(screen);
        }
        user_wi_fi_screen_set_effect_active(screen, active);
    }
    return (s32)screen;
}

/* Return the active UI menu context cached in g_ui_state (zero when no UI screen is
 * active). NOTE (same execution): this bare global-field read is byte-identical to
 * script_info_menu_get_active, which reads +8 of g_script_info_menu_state; only the
 * global and offset differ. */
s32 ui_get_active_context(void) {
    extern M2C_UNK g_ui_state;
    return M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_CONTEXT);
}

#pragma cplusplus on
/* Sets the selected item on a menu widget and updates its two icon sub-widgets.
 * itemId -1 clears the selection: after m12(0) approves it, the child list's
 * bit 0 is cleared and bit 5 set, and state bytes +9/+10 are zeroed. Otherwise
 * the icon's gfx id is looked up from one of two ranges chosen by g_scene_mode
 * and widget byte +60. The active sub-widget (+68 or +72) is positioned and
 * given that gfx id, its flag bit 4 is set and bit 2 cleared, while the other
 * sub-widget has bit 2 set. The menu is then refreshed via menu_tree_node_activate.
 * gfxId starts as a 0/1 mode flag and is reused as the icon id in the first
 * branch.
 *
 * Same execution: no byte-identical twin was found. */
extern "C" void menu_set_selected_item(void *menu, s32 itemId) {
    s32 entity_icon_board_pos(void *, s32 *);
    s32 menu_tree_node_activate(void *, s32);
    s32 get_widget_gfx_id(s32);
    s32 point2d_init(s32 *);
    s32 make_board_pos(s32 *, u8, u8);
    extern s32 g_scene_mode;
    s32 itemPos[2], primaryPos[2], modePos[2], fallbackPos[2];
    s32 gfxId, itemGfxId, gfxIdOffset;
    void *subWidget;
    u8 *flags;
    M2C_FIELD(menu, s32 *, 64) = itemId;
    if (itemId == -1) {
        subWidget = M2C_FIELD(menu, void **, 28);
        if (subWidget) {
            if (((u32)(M2C_FIELD(subWidget, u8 *, 0) << 31) >> 31) != 0) {
                if (((AedVirtual *)menu)->m12(0) == 0)
                    return;
            }
            M2C_FIELD(M2C_FIELD(menu, void **, 28), u8 *, 0) &= ~1;
            M2C_FIELD(M2C_FIELD(menu, void **, 28), u8 *, 0) |= 32;
        }
        M2C_FIELD(menu, u8 *, 9) = 0;
        M2C_FIELD(menu, u8 *, 10) = 0;
        return;
    }
    if (g_scene_mode == 2)
        gfxId = 1;
    else
        gfxId = 0;
    if (M2C_FIELD(menu, u8 *, 60)) {
        if (gfxId)
            gfxId = itemId + 207;
        else
            gfxId = itemId + 41;
        if (get_widget_gfx_id(gfxId) == 65535)
            return;
        if (M2C_FIELD(menu, void **, 68)) {
            make_board_pos(primaryPos, 232, 8);
            subWidget = M2C_FIELD(menu, void **, 68);
            M2C_FIELD(M2C_FIELD(subWidget, void **, 0), s32(**)(void *, s32 *), 16)(subWidget, primaryPos);
            subWidget = M2C_FIELD(menu, void **, 68);
            M2C_FIELD(M2C_FIELD(subWidget, void **, 4), u16 *, 24) = gfxId;
            flags = M2C_FIELD(subWidget, u8 **, 4);
            if (flags)
                *flags |= 4;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(menu, void **, 68), void **, 4), u8 *, 0) &= ~2;
        }
        subWidget = M2C_FIELD(menu, void **, 72);
        if (subWidget)
            M2C_FIELD(M2C_FIELD(subWidget, void **, 4), u8 *, 0) |= 2;
    } else {
        if (gfxId)
            gfxIdOffset = 1047;
        else
            gfxIdOffset = 1043;
        itemGfxId = itemId + gfxIdOffset;
        if (get_widget_gfx_id(itemGfxId) == 65535)
            return;
        if (M2C_FIELD(menu, void **, 72)) {
            if (gfxId) {
                make_board_pos(modePos, 228, 8);
                subWidget = M2C_FIELD(menu, void **, 72);
                M2C_FIELD(M2C_FIELD(subWidget, void **, 0), s32(**)(void *, s32 *), 16)(subWidget, modePos);
            } else if (g_item_objects[16] && M2C_FIELD(g_item_objects[16], void *volatile *, 28) &&
                       ((u32)(M2C_FIELD(M2C_FIELD(g_item_objects[16], void **, 28), u8 *, 0) << 31) >> 31)) {
                point2d_init(itemPos);
                entity_icon_board_pos(g_item_objects[16], itemPos);
                subWidget = M2C_FIELD(menu, void **, 72);
                M2C_FIELD(M2C_FIELD(subWidget, void **, 0), s32(**)(void *, s32 *), 16)(subWidget, itemPos);
            } else {
                make_board_pos(fallbackPos, 236, 4);
                subWidget = M2C_FIELD(menu, void **, 72);
                M2C_FIELD(M2C_FIELD(subWidget, void **, 0), s32(**)(void *, s32 *), 16)(subWidget, fallbackPos);
            }
            subWidget = M2C_FIELD(menu, void **, 72);
            M2C_FIELD(M2C_FIELD(subWidget, void **, 4), u16 *, 24) = itemGfxId;
            flags = M2C_FIELD(subWidget, u8 **, 4);
            if (flags)
                *flags |= 4;
            M2C_FIELD(M2C_FIELD(M2C_FIELD(menu, void **, 72), void **, 4), u8 *, 0) &= ~2;
        }
        subWidget = M2C_FIELD(menu, void **, 68);
        if (subWidget)
            M2C_FIELD(M2C_FIELD(subWidget, void **, 4), u8 *, 0) |= 2;
    }
    menu_tree_node_activate(menu, 0);
}
#pragma cplusplus off
/* Vtable slot 12 (enter/leave lifecycle hook) of the generic user screen: this
 * screen class has no activation work of its own, so the hook does nothing and
 * reports success. NOTE (same execution): byte-identical to the other no-op
 * slot-12 hooks (user_profile_select_slot_12, user_cheats_screen_slot_12,
 * user_pause_menu_slot_12, user_score_tab_slot_12, user_units_tab_slot_12 and
 * user_stats_screen_slot_12, all `return 1;`); it is the do-nothing form of the
 * activate/deactivate hooks such as user_map_tab_slot_12. */
s32 user_screen_type_slot_12(void) {
    return 1;
}

#pragma cplusplus on
extern "C" void user_wi_fi_screen_slot_08(struct AedVirtual *arg0);
void user_wi_fi_screen_slot_08(struct AedVirtual *screen) {
    M2C_UNK user_screen_type_slot_08();
    u32 itemIndex, itemId, byteOffset;
    void *item;

    /* Initialise page 8 ("slot 08") of the user Wi-Fi screen: run the shared
       screen setup, clear both widget slots, then walk the USER_TAB_* item list
       and cache each item in the slot chosen by its info id (324 -> list, 325 ->
       other; a missing info block is skipped).  Unless an approval query rejects
       a selected flags byte, clear the selected bit, raise the UI refresh bit and
       zero the two state bytes.  Same execution pattern as the other *_slot_08
       hooks (user_achievements_slot_08, user_pause_menu_slot_08, ...); no
       byte-identical twin. */
    user_screen_type_slot_08();
    itemIndex = 0;
    *(u32 *)((u8 *)screen + USER_WI_FI_SCREEN_LIST_WIDGET) = itemIndex;
    *(u32 *)((u8 *)screen + USER_WI_FI_SCREEN_OTHER_WIDGET) = itemIndex;
    if (itemIndex < (u32)*(u8 *)((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) + USER_TAB_ITEM_COUNT)) {
        byteOffset = itemIndex;
        do {
            item = *(void **)((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) + byteOffset + USER_TAB_ITEM_ARRAY);
            if (*(void **)((u8 *)item + USER_TAB_ITEM_INFO) != NULL)
                itemId = *(u16 *)((u8 *)(*(void **)((u8 *)item + USER_TAB_ITEM_INFO)) + USER_TAB_ITEM_ID);
            else
                itemId = USER_TAB_INVALID_ITEM_ID;
            if (itemId != USER_TAB_INVALID_ITEM_ID)
                switch (itemId) {
                case USER_WI_FI_ID_LIST_WIDGET:
                    *(void **)((u8 *)screen + USER_WI_FI_SCREEN_LIST_WIDGET) = item;
                    break;
                case USER_WI_FI_ID_OTHER_WIDGET:
                    *(void **)((u8 *)screen + USER_WI_FI_SCREEN_OTHER_WIDGET) = item;
                    break;
                }
            itemIndex++;
            byteOffset += 4;
        } while (itemIndex < (u32)*(u8 *)((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) + USER_TAB_ITEM_COUNT));
    }
    if ((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) != NULL) {
        if (((u32)(*(u8 *)((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) + 0) << 31) >> 31) != 0) {
            if (screen->m12(0) == 0)
                return;
        }
        *(u8 *)((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) + 0) &= ~1;
        *(u8 *)((u8 *)(*(void **)((u8 *)screen + USER_TAB_FLAGS_OBJ)) + 0) |= USER_TAB_UI_REFRESH_BIT;
    }
    *(s8 *)((u8 *)screen + USER_TAB_STATE_A) = 0;
    *(s8 *)((u8 *)screen + USER_TAB_STATE_B) = 0;
}
#pragma cplusplus reset
/* Set the Wi-Fi screen's effect-active mode: mode 1 selects the list widget and
 * hides the "other" widget, mode 0 selects the other widget and hides the list one.
 * The hidden widget's flag byte gets WIDGET_FLAG_HIDDEN.
 * NOTE (same execution): the hide-one-widget tail is shared with
 * user_create_new_profile_apply_highlight_state, weapon_menu_update_highlight_visibility
 * and rewards_detail_apply_highlight_state (different offsets, no mode write);
 * no byte-identical twin. */
void user_wi_fi_screen_set_effect_active(void *screen, s32 active) {
    if (active == 1) {
        *(u8 *)((u8 *)screen + USER_WI_FI_SCREEN_MODE) = 1;
        if (*(void **)((u8 *)screen + USER_WI_FI_SCREEN_OTHER_WIDGET) != NULL) {
            u8 *flags = *(u8 **)(*(u8 **)((u8 *)screen + USER_WI_FI_SCREEN_OTHER_WIDGET) + USER_WI_FI_WIDGET_FLAGS);
            *flags |= WIDGET_FLAG_HIDDEN;
        }
    } else {
        *(u8 *)((u8 *)screen + USER_WI_FI_SCREEN_MODE) = 0;
        if (*(void **)((u8 *)screen + USER_WI_FI_SCREEN_LIST_WIDGET) != NULL) {
            u8 *flags = *(u8 **)(*(u8 **)((u8 *)screen + USER_WI_FI_SCREEN_LIST_WIDGET) + USER_WI_FI_WIDGET_FLAGS);
            *flags |= WIDGET_FLAG_HIDDEN;
        }
    }
}

void user_wi_fi_screen_slot_09(void *screen) {
    extern u8 g_skirmish_setup_customize_active;

    /* Per-frame refresh for the user Wi-Fi screen: unless the skirmish customize
     * dialog is open (g_skirmish_setup_customize_active != 0), run the shared
     * top-screen element tick and clear the menu node's dirty flag.
     * SAME EXECUTION: the user_achievements_top_screen_slot_09 +
     * MENU_NODE_STATE_DIRTY-clear tail is shared by every slot_09 screen handler
     * (e.g. user_lobby_settings_slot_09). */
    if (g_skirmish_setup_customize_active == 0) {
        user_achievements_top_screen_slot_09(screen);
        M2C_FIELD(M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) &= ~MENU_NODE_STATE_DIRTY;
    }
}

/* Vtable slot 06 of the build-tab screen: this screen has no per-slot work of
 * its own (its title text is installed by init_slot_64_screen), so the hook is
 * empty. NOTE (same execution): byte-identical to the other empty void hooks,
 * e.g. the campaign mission classes' unused slot_06 methods and
 * user_drag_manager_slot_00. */
void user_build_tab_slot_06(void) {
}

/* Initialise a freshly allocated world-view query/drag cursor effect: install its
 * vtable at QUERY_CURSOR_VTABLE and clear the active-query and dragged flags.
 * NOTE (same execution): vector2s8_init_xy and init_byte_board_pos install their
 * own vtable and write the same +4/+5 byte layout. */
void drag_manager_init(void *cursor) {
    extern M2C_UNK g_query_cursor_vtable;
    M2C_FIELD(cursor, M2C_UNK **, QUERY_CURSOR_VTABLE) = &g_query_cursor_vtable;
    M2C_FIELD(cursor, s8 *, QUERY_CURSOR_FLAG_ACTIVE) = 0;
    M2C_FIELD(cursor, s8 *, QUERY_CURSOR_FLAG_DRAGGED) = 0;
}

/* Vtable slot 0 (non-deleting destructor) of the world-view query/drag cursor:
 * a deliberate no-op, since the cursor holds no resources of its own.
 * NOTE (same execution): the other empty vtable slot-0 no-ops in the game
 * (sim_rng_slot_00_noop, objective_base_destructor_noop) and the empty
 * user_build_tab_slot_06 in this file are the same bare return. */
void query_cursor_slot_00_noop(void) {
}

s32 user_drag_manager_slot_01(s32 arg0) {
    M2C_UNK effect_free();
    effect_free();
    return arg0;
}

/* Clear the world-view query cursor's active-query and dragged flags when a query is
 * in progress; an idle cursor (+4 already 0) is left untouched. `cursor` is the
 * g_drag_manager effect; the flag offsets are defined as QUERY_CURSOR_FLAG_* in common.h.
 * NOTE (same execution): no byte-identical whole-function twin is known;
 * drag_manager_init installs the vtable and clears the same +4/+5 bytes unconditionally. */
void query_cursor_reset_state(void *cursor) {
    if (M2C_FIELD(cursor, u8 *, QUERY_CURSOR_FLAG_ACTIVE) != 0) {
        M2C_FIELD(cursor, u8 *, QUERY_CURSOR_FLAG_ACTIVE) = 0U;
        M2C_FIELD(cursor, s8 *, QUERY_CURSOR_FLAG_DRAGGED) = 0;
    }
}

#pragma peephole off
// NOTE: this has the same execution as the original: the only remaining diff is a
// MWCC DS/2.0/sp2p2 scheduler reorder (mov r4,#1 / str r4,[sp] / ldrh r1,[r6,#28])
// with no semantic or behavioural difference.
s32 func_020af040(void *arg0, void *arg1, void *arg2) {
    s32 menu_input_is_accept(void *);
    s32 menu_input_is_cancel_code_4(void *);
    M2C_UNK user_action_query_reset(void *);
    s32 user_action_retarget_on_tile_change(void *, void *);
    s32 user_action_select_initial_target(void *, void *);
    s32 user_action_resolve_board_target(void *, void *, s32);
    s32 user_action_target_query_mode3(void *, void *);
    s32 func_0211acdc(s32);
    extern s32 *data_02152034;
    s32 sp0;
    register s32 var_r4;
    s32 *data;

    sp0 = 0;
    user_action_query_reset(arg1);
    if (M2C_FIELD(arg2, s32 *, 12) == 1) {
        if (M2C_FIELD(arg0, u8 *, 4) == 0) {
            if (menu_input_is_accept(arg2) != 0) {
                M2C_FIELD(arg0, u8 *, 6) = (u8) M2C_FIELD(arg2, u16 *, 28);
                M2C_FIELD(arg0, u8 *, 7) = (u8) M2C_FIELD(arg2, u16 *, 30);
                M2C_FIELD(arg0, u8 *, 8) = (u8) M2C_FIELD(arg0, u8 *, 6);
                M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg0, u8 *, 7);
                data = data_02152034;
                if (data != NULL) {
                    M2C_FIELD(arg0, s16 *, 10) = (s16) M2C_FIELD(data, s16 *, 94);
                    M2C_FIELD(arg0, s16 *, 12) = (s16) M2C_FIELD(data, s16 *, 96);
                }
                M2C_FIELD(arg0, u8 *, 4) = 1U;
                sp0 = user_action_select_initial_target(arg0, arg1);
            }
        } else if (menu_input_is_accept(arg2) != 0) {
            sp0 = 1;
            var_r4 = sp0;
            if ((M2C_FIELD(arg0, u8 *, 8) == (u8) M2C_FIELD(arg2, u16 *, 28)) && (M2C_FIELD(arg0, u8 *, 9) == (u8) M2C_FIELD(arg2, u16 *, 30))) {
                var_r4 = 0;
            }
            M2C_FIELD(arg0, u8 *, 8) = (u8) M2C_FIELD(arg2, u16 *, 28);
            M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg2, u16 *, 30);
            if (M2C_FIELD(arg0, u8 *, 5) == 0) {
                if ((func_0211acdc(M2C_FIELD(arg0, u8 *, 8) - M2C_FIELD(arg0, u8 *, 6)) > 12) || (func_0211acdc(M2C_FIELD(arg0, u8 *, 9) - M2C_FIELD(arg0, u8 *, 7)) > 12)) {
                    M2C_FIELD(arg0, u8 *, 5) = 1U;
                    if (var_r4 != 0) {
                        sp0 = user_action_retarget_on_tile_change(arg0, arg1);
                    }
                } else if (M2C_FIELD(arg2, s32 *, 24) == 3) {
                    sp0 = user_action_target_query_mode3(arg0, arg1);
                } else if (var_r4 != 0) {
                    sp0 = user_action_retarget_on_tile_change(arg0, arg1);
                }
            } else if (var_r4 != 0) {
                sp0 = user_action_retarget_on_tile_change(arg0, arg1);
            }
        } else {
            M2C_FIELD(arg0, u8 *, 8) = (u8) M2C_FIELD(arg2, u16 *, 28);
            M2C_FIELD(arg0, u8 *, 9) = (u8) M2C_FIELD(arg2, u16 *, 30);
            sp0 = user_action_resolve_board_target(arg0, arg1, menu_input_is_cancel_code_4(arg2));
            M2C_FIELD(arg0, u8 *, 4) = 0U;
            M2C_FIELD(arg0, u8 *, 5) = 0U;
        }
    }
    return sp0;
}
/* Retarget a unit action after the targeting cursor moves to a new board tile:
 * pick a unit with the selection-mode/action-state filter (bits 3 and 5), then set
 * the action's target rectangle at the gesture-start tile shifted by the cursor's
 * world position minus the field-view origin, and write back the chosen tile.
 * NOTE (same execution): user_action_select_initial_target, user_action_target_query_mode3 and
 * user_action_resolve_board_target share this select-then-write tail with different
 * filter seeds; none is a byte-identical twin. */
s32 user_action_retarget_on_tile_change(void *cursor, void *action) {
    M2C_UNK add_selection_mode_filter_bits(M2C_UNK *);
    M2C_UNK add_action_state_filter_bits(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_set_bit(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_clear(M2C_UNK *);
    s32 unit_action_select_matching(void *, M2C_UNK *);
    M2C_UNK unit_action_set_target_rect(void *, s16, s16, u8, s32);
    extern M2C_UNK *gp_field_state;
    M2C_UNK filter[5];
    M2C_UNK *fieldState;
    s32 selected;
    s16 dx;
    s16 dy;
    u8 tileY;
    u8 tileX;

    filter_clear(filter);
    add_selection_mode_filter_bits(filter);
    add_action_state_filter_bits(filter, 0);
    filter_set_bit(filter, 3);
    filter_set_bit(filter, 5);
    selected = unit_action_select_matching(action, filter);
    if (selected != 0) {
        dx = 0;
        dy = 0;
        fieldState = gp_field_state;
        if (fieldState != NULL) {
            dx = M2C_FIELD(cursor, s16 *, USER_ACTION_WORLD_X) - M2C_FIELD(fieldState, s16 *, FIELD_VIEW_ORIGIN_X);
            dy = M2C_FIELD(cursor, s16 *, USER_ACTION_WORLD_Y) - M2C_FIELD(fieldState, s16 *, FIELD_VIEW_ORIGIN_Y);
        }
        unit_action_set_target_rect(action, (s16)(M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_X) + dx), (s16)(M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_Y) + dy), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X),
                      (s32)M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
        tileY = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y);
        tileX = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X);
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_X) = tileX;
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_Y) = tileY;
    }
    return selected;
}

s32 user_action_select_initial_target(void *cursor, void *action) {
    M2C_UNK add_selection_mode_filter_bits(M2C_UNK *);
    M2C_UNK add_action_state_filter_bits(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_set_bit(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_clear(M2C_UNK *);
    s32 unit_action_select_matching(void *, M2C_UNK *);
    M2C_UNK unit_action_set_target_rect(void *, s16, s16, u8, s32);
    M2C_UNK filter[5];
    s32 selected;
    u8 tileY;
    u8 tileX;

    /* Called when the board-target gesture is first accepted: build the
     * selection-mode/action-state filter with bit 5, pick a matching unit action,
     * then set its target rectangle from the gesture-start tile and record the
     * chosen tile. Same execution as user_action_retarget_on_tile_change and
     * user_action_target_query_mode3 (identical select-then-write tail, only the
     * filter seed differs); no byte-identical twin. */
    filter_clear(filter);
    add_selection_mode_filter_bits(filter);
    add_action_state_filter_bits(filter, 0);
    filter_set_bit(filter, 5);
    selected = unit_action_select_matching(action, filter);
    if (selected != 0) {
        unit_action_set_target_rect(action, M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_X), M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_Y), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X), (s32)M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
        tileY = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y);
        tileX = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X);
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_X) = (s16)tileX;
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_Y) = (s16)tileY;
    }
    return selected;
}

#pragma thumb on
/*
 * Fallback user-action targeting when no unit sits directly under the cursor:
 * a long drag uses a simple drag filter, otherwise the current tile is converted
 * to a board position and built into a full unit-action filter (widened for
 * kind-4 spell targets).  A matching unit is copied into the action and the
 * target rectangle plus chosen tile are written back.
 * NOTE (same execution): user_action_retarget_on_tile_change, user_action_select_initial_target and user_action_target_query_mode3 share
 * this select-then-write tail with different filter seeds; no byte-identical
 * twin of the fallback itself is known.
 */
s32 user_action_resolve_board_target(void *cursor, void *action, s32 isKind4) {
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK *, s32, u8, u8);
    M2C_UNK build_unit_action_filter(M2C_UNK *, M2C_UNK *);
    M2C_UNK unit_action_filter_by_query_kind(M2C_UNK *);
    M2C_UNK add_action_state_filter_bits(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_set_bit(M2C_UNK *, M2C_UNK);
    M2C_UNK add_selected_position_filter_bits(M2C_UNK *);
    M2C_UNK filter_clear(M2C_UNK *);
    s32 unit_action_select_matching(void *, M2C_UNK *);
    M2C_UNK unit_action_set_target_rect(void *, s16, s16, u8, s32);
    M2C_UNK make_board_pos(M2C_UNK *, u8, u8);
    extern M2C_UNK *gp_field_state;
    M2C_UNK dragFilter[5], boardFilter[5], queryBoardPos[2], boardPos[2];
    M2C_UNK *fieldState;
    u8 tileX, tileY;
    s16 dx, dy;
    s32 selected;
    if (M2C_FIELD(cursor, u8 *, USER_ACTION_FLAG_DRAGGED)) {
        filter_clear(dragFilter);
        unit_action_filter_by_query_kind(dragFilter);
        add_action_state_filter_bits(dragFilter, 0);
        filter_set_bit(dragFilter, 2);
        filter_set_bit(dragFilter, 4);
        selected = unit_action_select_matching(action, dragFilter);
    } else {
        field_pixel_offset_to_board_pos(queryBoardPos, (s32)gp_field_state, M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
        filter_clear(boardFilter);
        unit_action_filter_by_query_kind(boardFilter);
        add_selected_position_filter_bits(boardFilter);
        make_board_pos(boardPos, M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
        build_unit_action_filter(boardFilter, boardPos);
        add_action_state_filter_bits(boardFilter, 0);
        filter_set_bit(boardFilter, 0);
        filter_set_bit(boardFilter, 4);
        if (isKind4)
            filter_set_bit(boardFilter, 6);
        selected = unit_action_select_matching(action, boardFilter);
        M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_X) = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X);
        M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_Y) = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y);
    }
    if (selected) {
        dx = 0;
        dy = 0;
        fieldState = gp_field_state;
        if (fieldState) {
            dx = M2C_FIELD(cursor, s16 *, USER_ACTION_WORLD_X) - M2C_FIELD(fieldState, s16 *, FIELD_VIEW_ORIGIN_X);
            dy = M2C_FIELD(cursor, s16 *, USER_ACTION_WORLD_Y) - M2C_FIELD(fieldState, s16 *, FIELD_VIEW_ORIGIN_Y);
        }
        unit_action_set_target_rect(action, (s16)(M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_X) + dx), (s16)(M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_Y) + dy), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X),
                      M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
        tileY = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y);
        tileX = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X);
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_X) = tileX;
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_Y) = tileY;
    }
    return selected;
}
#pragma thumb off

#pragma thumb on
/* Mode-3 (query kind 3) user-action targeting: build a unit-action filter from
 * the cursor's current board tile (selection mode, selected positions and a
 * board query), pick a matching unit action, and on success copy the current
 * tile into the previous tile and write the target rectangle plus chosen tile
 * back into the query. Called from func_020af040 for query kind 3.
 * NOTE (same execution): user_action_select_initial_target, user_action_retarget_on_tile_change and
 * user_action_resolve_board_target share this select-then-write tail with
 * different filter seeds; none is a byte-identical twin. */
s32 user_action_target_query_mode3(void *cursor, void *action) {
    M2C_UNK field_pixel_offset_to_board_pos(M2C_UNK *, s32, u8, u8);
    M2C_UNK build_unit_action_filter(M2C_UNK *, M2C_UNK *);
    M2C_UNK add_selection_mode_filter_bits(M2C_UNK *);
    M2C_UNK add_action_state_filter_bits(M2C_UNK *, M2C_UNK);
    M2C_UNK filter_set_bit(M2C_UNK *, M2C_UNK);
    M2C_UNK add_selected_position_filter_bits(M2C_UNK *);
    M2C_UNK filter_clear(M2C_UNK *);
    s32 unit_action_select_matching(void *, M2C_UNK *);
    M2C_UNK unit_action_set_target_rect(void *, s16, s16, u8, s32);
    M2C_UNK make_board_pos(M2C_UNK *, u8, u8);
    extern M2C_UNK *gp_field_state;
    M2C_UNK filter[5], queryBoardPos[2], boardPos[2];
    u8 tileX, tileY;
    s32 selected;

    field_pixel_offset_to_board_pos(queryBoardPos, (s32)gp_field_state, M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
    filter_clear(filter);
    add_selection_mode_filter_bits(filter);
    add_selected_position_filter_bits(filter);
    make_board_pos(boardPos, M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
    build_unit_action_filter(filter, boardPos);
    add_action_state_filter_bits(filter, 0);
    filter_set_bit(filter, 1);
    filter_set_bit(filter, 5);
    selected = unit_action_select_matching(action, filter);
    if (selected) {
        M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_X) = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X);
        M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_Y) = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y);
        unit_action_set_target_rect(action, M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_X), M2C_FIELD(cursor, u8 *, USER_ACTION_PREV_TILE_Y), M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X), (s32)M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y));
        tileY = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_Y);
        tileX = M2C_FIELD(cursor, u8 *, USER_ACTION_TILE_X);
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_X) = tileX;
        M2C_FIELD(action, s16 *, UNIT_ACTION_TILE_Y) = tileY;
    }
    return selected;
}
void *init_achievements_menu(void *menu) {
    s32 get_or_create_achievements_cursor(s32);
    void clear_menu_node_state(void *);
    M2C_UNK item_object_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern void *g_achievements_menu_vtable;
    s32 achievements_menu_input_handler(void *, s32);

    /* Base-init the achievements screen effect, install its 13-slot callback table
     * and input handler, clear the child state, detail panel and deferred-update
     * flag, then seed both selection indices and create the cursor.
     * Same execution: the constructor skeleton is shared with lego_store_screen_init and the
     * other user-screen initializers; only the ids, vtable and fields differ. */
    item_object_base_init((M2C_UNK **)menu, ACHIEVEMENTS_MENU_ITEM_CLASS, 1);
    *(void **)menu = &g_achievements_menu_vtable;
    clear_menu_node_state((u8 *)menu + SCREEN_ITEM_CHILD);
    *(s32 *)((u8 *)menu + ACHIEVEMENTS_SCREEN_PANEL) = 0;
    M2C_FIELD(menu, s8 *, ACHIEVEMENTS_SCREEN_REFRESH_FLAG) = 0;
    M2C_FIELD(menu, s32 *, ACHIEVEMENTS_SCREEN_SELECTED_WORD * 4) = -1;
    M2C_FIELD(menu, s32 *, ACHIEVEMENTS_SCREEN_CONFIRMED_WORD * 4) = -1;
    *(s32 *)((u8 *)menu + ACHIEVEMENTS_SCREEN_PANEL) = get_or_create_achievements_cursor(0);
    *(void **)((u8 *)menu + SCREEN_ITEM_CALLBACK) = (void *)achievements_menu_input_handler;
    return menu;
}
/* Load the achievements-screen title text from "UI\\FE\\Achievements.bin" into a
 * temporary TextBuffer, install it on the item object as its deferred text effect
 * and free the temporary buffer.
 * NOTE (same execution): this load/install/free sequence is byte-identical to
 * user_stats_screen_slot_06, user_options_slot_06 and user_campaign_briefing_slot_06;
 * only the path differs. */
void user_achievements_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_achievements_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_achievements_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/* Creates or reuses the achievements menu effect (item-object slot 0) and splices its
 * child chain into the parent menu tree: each sibling level is compared with
 * menu_tree_compare, then the remaining tail is handed to menu_tree_link_tail.
 * Same execution (only object slot, vtable and ids differ): get_or_create_item_info_menu,
 * get_or_create_item28_screen, menu_clone_node_chain, equipment_menu_create, get_or_create_user_store_hints_top_screen, get_or_create_user_store_concept_art_top_screen. */
extern "C" void *build_achievements_menu(void *parent) {
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, s32);
    void *init_achievements_menu(void *);
    s32 get_or_create_achievements_cursor(s32);
    void achievements_menu_update(void *, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern void *achievements_menu_layout;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *menu;
    menu = get_item_object(0);
    if (!menu) {
        menu = effect_alloc(308, &achievements_menu_layout, 107);
        if (menu)
            menu = init_achievements_menu(menu);
    } else {
        M2C_FIELD(menu, s32 *, 92) = get_or_create_achievements_cursor(0);
        achievements_menu_update(menu, 1);
    }
    menu_tree_compare(parent, menu, M2C_FIELD(menu, u8 *, 16) == 0, 0);
    if (((VtblAeca4 *)menu)->m3()) {
        if (parent) {
            src1 = ((VtblAeca4 *)parent)->m3();
            dst1 = ((VtblAeca4 *)menu)->m3();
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
            dst1 = ((VtblAeca4 *)menu)->m3();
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
    return menu;
}
#pragma cplusplus off

#pragma cplusplus on
/* Rebuilds the achievements item view's widget chain from the cached node in
 * g_item_objects at this view's item index, reconciling up to four levels of
 * next() links with menu_tree_compare/menu_tree_link_reverse and then refreshing the
 * menu sound state. The chain walk has the same execution as
 * item_menu_rebuild_chain, score_menu_rebuild_chain, weapon_menu_rebuild_chain,
 * user_create_new_profile_menu_rebuild_chain, customize_army_menu_rebuild_chain, cheats_menu_rebuild_chain, menu_tree_refresh_view and the
 * other twins; only the early-out checks and the trailing update differ. */
extern "C" void achievements_menu_rebuild_chain(s32 itemMenu) {
    void *other;
    void *menu;
    s32 collapsed;
    s32 itemIndex;

    menu = (void *)itemMenu;
    itemIndex = *(s32 *)((u8 *)menu + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        other = g_item_objects[itemIndex];
    } else {
        other = NULL;
    }
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblAeca4 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach3;
    }
    other = ((VtblAeca4 *)other)->m3();
    menu = ((VtblAeca4 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblAeca4 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach2;
    }
    other = ((VtblAeca4 *)other)->m3();
    menu = ((VtblAeca4 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblAeca4 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach1;
    }
    other = ((VtblAeca4 *)other)->m3();
    menu = ((VtblAeca4 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)menu + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menu, other, collapsed, 1);
    if (((VtblAeca4 *)menu)->m3() == 0) {
        goto done;
    }
    if (other == NULL) {
        goto detach0;
    }
    menu = ((VtblAeca4 *)menu)->m3();
    menu_tree_link_reverse(menu, ((VtblAeca4 *)other)->m3(), 1);
    goto done;

detach0:
    menu = ((VtblAeca4 *)menu)->m3();
    menu_tree_link_reverse(menu, NULL, 1);
    goto done;

detach1:
    other = ((VtblAeca4 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblAeca4 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblAeca4 *)other)->m3(), NULL, 1);
    goto done;

detach2:
    other = ((VtblAeca4 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblAeca4 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblAeca4 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblAeca4 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblAeca4 *)other)->m3(), NULL, 1);
    goto done;

detach3:
    other = ((VtblAeca4 *)menu)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblAeca4 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblAeca4 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblAeca4 *)other)->m3() == 0) {
        goto done;
    }
    other = ((VtblAeca4 *)other)->m3();
    collapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(other, NULL, collapsed, 1);
    if (((VtblAeca4 *)other)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblAeca4 *)other)->m3(), NULL, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off
/* Refreshes the achievements menu: refreshes the skirmish overlay items and their
 * icons, clears a stale selection, dims every item widget except the highlighted
 * one, and retargets the detail text panel; a nonzero deferUpdate just marks the
 * screen for a later refresh.  Same execution: no byte-identical twin was found. */
void achievements_menu_update(void *screen, s32 deferUpdate) {
    M2C_UNK skirmish_overlay_items_refresh();
    M2C_UNK set_panel_text_from_overlay_item(s32, s32);
    M2C_UNK achievement_icons_refresh(void *, void *);
    s32 itemIndex;
    u8 *flags;
    void *item;
    void *itemWidget;

    if (deferUpdate != 0) {
        M2C_FIELD(screen, s8 *, ACHIEVEMENTS_SCREEN_REFRESH_FLAG) = 1;
        return;
    }
    skirmish_overlay_items_refresh();
    achievement_icons_refresh(screen + ACHIEVEMENTS_SCREEN_ICON_CTX, screen + ACHIEVEMENTS_SCREEN_HIGH_WIDGETS);
    if (M2C_FIELD(screen, s32 *, 300) == -1) {
        M2C_FIELD(screen, s32 *, 300) = 0;
        M2C_FIELD(screen, s32 *, 304) = 0;
    }
    itemIndex = 0;
    itemWidget = screen;
    do {
        if (M2C_FIELD(screen, s32 *, 300) == itemIndex) {
            item = M2C_FIELD(itemWidget, void **, ACHIEVEMENTS_SCREEN_ITEM_LIST);
            flags = M2C_FIELD(item, u8 **, 4);
            *flags &= ~ACHIEVEMENTS_ITEM_DIM_FLAG;
        } else {
            item = M2C_FIELD(itemWidget, void **, ACHIEVEMENTS_SCREEN_ITEM_LIST);
            flags = M2C_FIELD(item, u8 **, 4);
            *flags |= ACHIEVEMENTS_ITEM_DIM_FLAG;
        }
        itemIndex += 1;
        itemWidget += 4;
    } while (itemIndex < ACHIEVEMENTS_LIST_COUNT);
    set_panel_text_from_overlay_item(M2C_FIELD(screen, s32 *, ACHIEVEMENTS_SCREEN_PANEL), M2C_FIELD(screen, s32 *, 300));
}

s32 user_achievements_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    /* Vtable slot 04 of the achievements cursor: while a menu rebuild is pending
       (ACHIEVEMENTS_SCREEN_REFRESH_FLAG) skip the base handler and fail this frame;
       otherwise run the shared top-screen slot_04 handler. NOTE (same execution):
       byte-identical in shape with user_store_maps_slot_04, user_store_mini_figs_slot_04,
       user_store_hints_slot_04 and user_store_concept_art_slot_04, which test the same
       deferred-refresh byte at a different offset for their own tab. */
    if (M2C_FIELD(screen, u8 *, ACHIEVEMENTS_SCREEN_REFRESH_FLAG) != 0) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

void user_achievements_slot_07(void *screen) {
    s32 callback_entry_create(void *, void *, M2C_UNK);
    M2C_UNK resource_detail_rows_build(s32, M2C_UNK, s32);
    M2C_UNK resource_detail_widget_clear(s32);
    M2C_UNK user_achievements_top_screen_slot_07(void *);
    extern M2C_UNK g_achievements_detail_item_ids;
    extern void user_achievements_rows_refresh_callback(M2C_UNK);

    /* When the deferred-update flag is set, clear the detail widget, rebuild its
     * rows with a menu-refresh callback, seed the icon count, id table and animation
     * base, clear the flag, then run the shared top-screen slot_07 handler.
     * Same execution as the store tabs' slot_07 builders (user_store_maps_slot_07,
     * user_store_mini_figs_slot_07, user_store_concept_art_slot_07,
     * user_store_hints_slot_07): the same clear / rows-build / seed / clear-flag
     * sequence with different counts, tables and bases. */
    if (M2C_FIELD(screen, u8 *, 296) != 0) {
        resource_detail_widget_clear((s32)screen + 60);
        resource_detail_rows_build((s32)((u8 *)screen + 60), 68, callback_entry_create(user_achievements_rows_refresh_callback, screen, 0));
        M2C_FIELD(screen, s16 *, 72) = 42;
        M2C_FIELD(screen, M2C_UNK **, 80) = &g_achievements_detail_item_ids;
        M2C_FIELD(screen, s32 *, 76) = 530;
        M2C_FIELD(screen, u8 *, 296) = 0U;
    }
    user_achievements_top_screen_slot_07(screen);
}

/* Refresh the achievements menu when a detail-row callback fires: forward the
 * screen handed to us as callback user data to achievements_menu_update with the
 * deferred-update flag cleared. NOTE (same execution):
 * user_store_mini_figs_rows_refresh_callback and user_store_hints_rows_refresh_callback
 * forward (screen, 0) to their own tab refresh functions. */
void user_achievements_rows_refresh_callback(M2C_UNK screen) {
    void achievements_menu_update(void *, s32);
    achievements_menu_update(screen, 0);
}

void user_achievements_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08(void);
    void ui_manager_set_active_widget(void *);
    void achievements_menu_update(void *, s32);
    s32 user_achievements_item_action(void *, s32, void *);
    u32 itemIndex, itemId, itemKind;
    unsigned long byteOffset;
    void *item, *itemInfo;

    /* Initialize page 8 ("slot 08") of the achievements tab: run the shared
       screen setup, walk the tab's item list and cache each item's widget in the
       slot picked by its info id; kind-1 items get user_achievements_item_action
       as their action callback, then the achievements menu is refreshed and the
       screen activated.  Same execution as the other USER_TAB_* slot_08 hooks
       (user_pause_menu_slot_08, user_store_mini_figs_slot_08, ...) which walk the
       same list with different ids; inside this function the two id ranges are
       the same cache-the-item store with a different base subtraction. */
    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < (u32)*(u8 *)(*(void **)((u8 *)screen + 28) + 2)) {
        byteOffset = 0;
        do {
            item = *(void **)((u8 *)(*(void **)((u8 *)screen + 28)) + byteOffset + 12);
            itemInfo = *(void **)((u8 *)item + 4);
            if (itemInfo != NULL)
                itemId = *(u16 *)((u8 *)itemInfo + 2);
            else
                itemId = USER_TAB_INVALID_ITEM_ID;
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case USER_ACHIEVEMENTS_ITEM_HIGH_FIRST:
                case 87:
                case 88:
                case 89:
                case 90:
                case 91:
                case 92:
                case 93:
                case 94:
                case 95:
                case 96:
                case 97:
                case 98:
                case 99:
                case 100:
                case 101:
                case 102:
                case 103:
                case 104:
                case 105:
                case 106:
                case 107:
                case 108:
                case 109:
                case USER_ACHIEVEMENTS_ITEM_HIGH_LAST:
                    *(void **)((u8 *)screen + itemId * 4 - ACHIEVEMENTS_HIGH_SLOT_SUB) = item;
                    break;
                case USER_ACHIEVEMENTS_ITEM_LIST_FIRST:
                case 112:
                case 113:
                case 114:
                case 115:
                case 116:
                case 117:
                case 118:
                case 119:
                case 120:
                case 121:
                case 122:
                case 123:
                case 124:
                case 125:
                case 126:
                case 127:
                case 128:
                case 129:
                case 130:
                case 131:
                case 132:
                case 133:
                case 134:
                case USER_ACHIEVEMENTS_ITEM_LIST_LAST:
                    *(void **)((u8 *)screen + itemId * 4 - ACHIEVEMENTS_LIST_SUB) = item;
                    break;
                }
                item = *(void **)((u8 *)(*(void **)((u8 *)screen + 28)) + byteOffset + 12);
                itemInfo = *(void **)((u8 *)item + 4);
                if (itemInfo != NULL)
                    itemKind = (u32)(*(u8 *)itemInfo << 24) >> 28;
                else
                    itemKind = USER_ACHIEVEMENTS_KIND_NONE;
                if (itemKind == USER_ACHIEVEMENTS_KIND_ACTION)
                    *(void **)((u8 *)item + 8) = &user_achievements_item_action;
            }
            byteOffset += 4;
            itemIndex++;
        } while (itemIndex < (u32)*(u8 *)(*(void **)((u8 *)screen + 28) + 2));
    }
    achievements_menu_update(screen, 1);
    ui_manager_set_active_widget(screen);
}

s32 achievements_menu_input_handler(void *event, s32 screen) {
    void achievements_menu_rebuild_chain(s32 screen);
    s32 handled;

    /* Input-event callback installed on the achievements screen effect at SCREEN_ITEM_CALLBACK.
     * Runs only when the event's generic state and its three flag fields are clear and the
     * button bitmask is STORE_ACTION_RELINK: rebuilds the achievements menu tree from
     * `screen` and returns 1. NOTE (same execution): the state/flag/button gating is
     * byte-identical to func_020d7dbc (score menu), cheats_menu_node_action (cheats menu),
     * user_store_mini_figs_input_handler (mini-figs store) and user_store_maps_node_action; only the
     * rebuild callback called at the end differs. */
    handled = 0;
    if ((M2C_FIELD(event, s32 *, USER_EVENT_STATE) == 0) && (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_A) == 0) && (M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) == 0) &&
        ((M2C_FIELD(event, u8 *, USER_EVENT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, USER_EVENT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, USER_EVENT_ACTION) == STORE_ACTION_RELINK)) {
        achievements_menu_rebuild_chain(screen);
        handled = 1;
    }
    return handled;
}

s32 user_achievements_slot_12(void *screen, s32 active) {
    M2C_UNK resource_detail_widget_clear(s32);
    /* Deactivation hook of the achievements menu: when the node is disabled, clear its
     * resource-detail widget and mark the screen node disabled for the next entry.
     * SAME EXECUTION: the active/deactivate toggle and the +11 disable flag are shared
     * with user_achievements_top_screen_slot_12 and the other user_*_slot_12 hooks;
     * no byte-identical whole-function twin. */
    if (active == 0) {
        resource_detail_widget_clear(screen + ACHIEVEMENTS_DETAIL_WIDGET);
        M2C_FIELD(screen, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

s32 user_achievements_item_action(void *item, s32 unusedArg, void *screen) {
    s32 user_button_widget_handle_input();
    void achievements_menu_rebuild_chain(s32);
    M2C_UNK set_panel_text_from_overlay_item(s32, s32);
    extern void *get_overlay_item(M2C_UNK);
    s32 result;
    s32 itemId;
    void *itemInfo;
    u32 *fields;
    void *entry;
    u8 *flags;
    void *overlayItem;
    s32 index;

    /* Handle a confirmed selection on an achievements-menu item: id 327 rebuilds the
       menu tree, while ids 86..110 highlight one of the 25 achievement rows (dimming the
       previously confirmed row, retargeting the detail panel and playing a sound).
       Same execution: no byte-identical twin; the menu-input / id-switch skeleton is
       shared with user_store_mini_figs_item_action (different ids and panel update). */
    result = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        itemInfo = M2C_FIELD(item, void **, 4);
        if (itemInfo != NULL) {
            itemId = M2C_FIELD(itemInfo, u16 *, 2);
        } else {
            itemId = ITEM_VIEW_ITEM_INVALID;
        }
        if (itemId == ITEM_VIEW_ITEM_INVALID) {
            return 0;
        }
        switch (itemId) {
        case MENU_ITEM_CMD_SYNC:
            achievements_menu_rebuild_chain(screen);
            result = 1;
            break;
        case USER_ACHIEVEMENTS_ITEM_HIGH_FIRST:
        case 87:
        case 88:
        case 89:
        case 90:
        case 91:
        case 92:
        case 93:
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
        case 99:
        case 100:
        case 101:
        case 102:
        case 103:
        case 104:
        case 105:
        case 106:
        case 107:
        case 108:
        case 109:
        case USER_ACHIEVEMENTS_ITEM_HIGH_LAST:
            index = itemId - USER_ACHIEVEMENTS_ITEM_HIGH_FIRST;
            fields = (u32 *)screen;
            fields[ACHIEVEMENTS_SCREEN_SELECTED_WORD] = index;
            if (fields[ACHIEVEMENTS_SCREEN_CONFIRMED_WORD] != fields[ACHIEVEMENTS_SCREEN_SELECTED_WORD]) {
                entry = *(void **)((u8 *)screen + fields[ACHIEVEMENTS_SCREEN_CONFIRMED_WORD] * 4 + ACHIEVEMENTS_SCREEN_ITEM_LIST);
                flags = *(u8 **)((u8 *)entry + 4);
                *flags |= ACHIEVEMENTS_ITEM_DIM_FLAG;
                entry = *(void **)((u8 *)screen + fields[ACHIEVEMENTS_SCREEN_SELECTED_WORD] * 4 + ACHIEVEMENTS_SCREEN_ITEM_LIST);
                flags = *(u8 **)((u8 *)entry + 4);
                *flags &= ~ACHIEVEMENTS_ITEM_DIM_FLAG;
                fields[ACHIEVEMENTS_SCREEN_CONFIRMED_WORD] = fields[ACHIEVEMENTS_SCREEN_SELECTED_WORD];
                overlayItem = get_overlay_item(fields[ACHIEVEMENTS_SCREEN_SELECTED_WORD]);
                set_panel_text_from_overlay_item(*(void **)((u8 *)screen + ACHIEVEMENTS_SCREEN_PANEL), *(void **)((u8 *)overlayItem + 4));
                hud_set_effect_state_for_ui_state(get_hud_context(), 0);
            }
            result = 1;
            break;
        }
    }
    return result;
}

/* Per-frame refresh (vtable slot 09) of the achievements screen: run the shared
 * top-screen element tick, then clear the menu node's dirty flag so the tree is
 * not rebuilt next frame.  NOTE (same execution): user_rewards_slideshow_slot_09,
 * user_credits_slot_09 and user_campaign_score_slot_09 are byte-identical; other
 * user_*_slot_09 handlers share the top-screen-tick / MENU_NODE_STATE_DIRTY-clear
 * tail behind an extra gate (e.g. user_wi_fi_screen_slot_09). */
void user_achievements_slot_09(void *screen) {
    M2C_UNK user_achievements_top_screen_slot_09();
    u8 *flags;

    user_achievements_top_screen_slot_09();
    flags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    *flags &= ~MENU_NODE_STATE_DIRTY;
}

/* Deleting destructor (vtable slot 01) of the achievements screen: clear the
 * resource-detail widget at ACHIEVEMENTS_DETAIL_WIDGET, tear down the item-object
 * base, then release the effect allocation holding the screen and return it.
 * NOTE (same execution): user_achievements_slot_00 is this exact teardown without
 * the trailing effect_free; the other screen slot-01 destructors (e.g.
 * user_quick_dialog_destroy, user_cheat_keyboard_screen_slot_01) share the same
 * clear-widget / base-cleanup / effect-free skeleton. */
s32 user_achievements_destroy(s32 screen) {
    M2C_UNK effect_free(s32);
    M2C_UNK resource_detail_widget_clear_thunk(s32);
    M2C_UNK item_object_base_cleanup(s32);
    resource_detail_widget_clear_thunk(screen + ACHIEVEMENTS_DETAIL_WIDGET);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

/* Vtable slot 03 of the achievements screen: return the detail text panel
 * widget stored at ACHIEVEMENTS_SCREEN_PANEL (+92).
 * NOTE (same execution): every other user_*_slot_03 getter (e.g.
 * user_lego_store_get_node_value) is the same single panel load at its own screen's
 * offset. */
void *user_achievements_slot_03(void *screen) {
    return *(void **)((u8 *)screen + ACHIEVEMENTS_SCREEN_PANEL);
}

s32 user_achievements_slot_00(s32 screen) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK resource_detail_widget_clear_thunk(s32);
    /* Plain (non-deleting) vtable-slot-00 destructor of the achievements screen: clear
     * the resource-detail widget at ACHIEVEMENTS_DETAIL_WIDGET, tear down the item-object
     * base, and return the screen without freeing it.
     * NOTE (same execution): user_achievements_destroy (slot 01) is this exact teardown
     * plus a trailing effect_free; the other screen slot-00 destructors share the same
     * clear-widget / base-cleanup skeleton. */
    resource_detail_widget_clear_thunk(screen + ACHIEVEMENTS_DETAIL_WIDGET);
    item_object_base_cleanup(screen);
    return screen;
}

/* Construct the achievements cursor effect: base-init the item object in slot
 * ACHIEVEMENTS_CURSOR_ITEM_CLASS with no callback kind, then install its vtable.
 * NOTE (same execution): manual_completion_objective_construct and the other
 * item-object constructors share this base-init-then-vtable skeleton. */
M2C_UNK **init_achievements_cursor(M2C_UNK **cursor) {
    M2C_UNK item_object_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_achievements_cursor_vtable;
    item_object_base_init(cursor, ACHIEVEMENTS_CURSOR_ITEM_CLASS, ACHIEVEMENTS_CURSOR_ITEM_KIND);
    *cursor = &g_achievements_cursor_vtable;
    return cursor;
}
