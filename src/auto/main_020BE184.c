/* 43 functions from 0x020BE184 to 0x020BF0A0 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
/* Vtable of a linked menu-tree node: slot 3 returns the next child/sibling. */
struct LogoMenuNode {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual LogoMenuNode *next();
};
#define Vtbl020BE184 LogoMenuNode
#define m3 next
#pragma cplusplus off

#pragma thumb on

void hellbent_splash_rebuild_chain();

#pragma thumb on
void user_lobby_settings_slot_08(void *arg0) {
    M2C_UNK user_screen_type_slot_08();
    extern M2C_UNK user_lobby_settings_button_callback;
    u32 i, kind;
    void *entry, *off;
    u16 id;
    void *obj;

    user_screen_type_slot_08();
    i = 0;
    if (i < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2)) {
        off = (void *)0;
        do {
            entry = M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 28) + (u32)off, void **, 12);
            obj = M2C_FIELD(entry, void **, 4);
            if (obj != NULL)
                id = M2C_FIELD(obj, u16 *, 2);
            else
                id = 65535;
            if (id != 65535) {
                switch (id) {
                case 264:
                    M2C_FIELD(arg0, void **, 60) = entry;
                    break;
                case 265:
                    M2C_FIELD(arg0, void **, 64) = entry;
                    break;
                case 266:
                    M2C_FIELD(arg0, void **, 76) = entry;
                    break;
                case 267:
                    M2C_FIELD(arg0, void **, 72) = entry;
                    break;
                case 268:
                    M2C_FIELD(arg0, void **, 80) = entry;
                    break;
                case 269:
                    M2C_FIELD(arg0, void **, 68) = entry;
                    break;
                }
                entry = M2C_FIELD((u8 *)M2C_FIELD(arg0, void **, 28) + (u32)off, void **, 12);
                obj = M2C_FIELD(entry, void **, 4);
                if (obj != NULL)
                    kind = (u32)(M2C_FIELD(obj, u8 *, 0) << 24) >> 28;
                else
                    kind = 14;
                if (kind == 1)
                    M2C_FIELD(entry, M2C_UNK **, 8) = &user_lobby_settings_button_callback;
            }
            i++;
            off = (void *)((u32)off + 4);
        } while (i < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2));
    }
}
#pragma thumb reset
/* Lobby-settings button callback: forwards the widget's input event to the
 * shared button input handler and reports no result change.
 * NOTE (same execution): byte-identical to user_map_tab_button_callback,
 * objectives_tab_button_callback, func_020d85c8 and user_score_tab_button_callback. */
s32 user_lobby_settings_button_callback(void) {
    user_button_widget_handle_input();
    return 0;
}

/* Per-frame refresh for the lobby-settings screen: rebind the cached widget labels
 * when a settings change is pending or no record has been cached yet, run the shared
 * top-screen element tick, then clear the menu node's dirty flag.  NOTE (same
 * execution): user_wi_fi_screen_slot_09 shares the
 * user_achievements_top_screen_slot_09 + MENU_NODE_STATE_DIRTY-clear tail; no other
 * slot_09 handler runs the lobby-settings label rebind. */
void user_lobby_settings_slot_09(void *screen) {
    M2C_UNK user_lobby_settings_set_widget_text_ids(void *, s32);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    extern u8 g_lobby_settings_refresh_pending;
    extern s32 g_lobby_settings_record;
    u8 *nodeFlags;

    if ((g_lobby_settings_refresh_pending != 0) || (M2C_FIELD(screen, s32 *, USER_LOBBY_SETTINGS_HANDLE) == 0)) {
        user_lobby_settings_set_widget_text_ids(screen, g_lobby_settings_record);
    }
    user_achievements_top_screen_slot_09(screen);
    nodeFlags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    *nodeFlags &= ~MENU_NODE_STATE_DIRTY;
}

/* Screen slot-12 activation hook for the lobby-settings menu node: when
 * `enabled` is nonzero, clear the cached selected settings record
 * (USER_LOBBY_SETTINGS_HANDLE at +84); always report success.
 * Same-execution note: no byte-identical twin; shares the slot-12
 * activation/return-1 skeleton with user_lego_store_slot_12 (inverted flag
 * test, different field) and with user_achievements_top_screen_slot_12 /
 * user_create_new_profile_slot_12 / user_language_select_set_disabled_slot_12
 * (those set USER_SCREEN_NODE_DISABLED on deactivation instead). */
s32 user_lobby_settings_slot_12(void *screen, s32 enabled) {
    if (enabled != 0) {
        M2C_FIELD(screen, s32 *, USER_LOBBY_SETTINGS_HANDLE) = 0;
    }
    return 1;
}

#pragma thumb on
/* Refreshes the lobby-settings screen's cached widgets from the selected record:
 * its name, state and confirm labels plus two yes/no flag labels.
 * NOTE (same execution): the state-label switch is the one used by
 * user_score_screen_refresh / setup_skirmish_score_text, and 342/343 are the
 * yes/no ids shared with the store and army dialogs; no whole-function twin
 * of this refresh is known. */
s32 user_lobby_settings_set_widget_text_ids(void *screen, s32 record) {
    M2C_UNK set_widget_text_id(s32, s32);
    s32 option;
    s32 yesNoText;

    M2C_FIELD(screen, s32 *, USER_LOBBY_SETTINGS_HANDLE) = record;
    if (record != 0) {
        set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_NAME), M2C_FIELD((s8 *)record + USER_LOBBY_RECORD_NAME_TEXT, s32 *, 0));
        option = M2C_FIELD((s8 *)record, s32 *, USER_LOBBY_RECORD_STATE);
        switch (option) {
        case 1:
            set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_STATE), USER_LOBBY_TEXT_STATE_1);
            break;
        case 0:
            set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_STATE), USER_LOBBY_TEXT_STATE_0);
            break;
        case 2:
            set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_STATE), USER_LOBBY_TEXT_STATE_2);
            break;
        }
        option = M2C_FIELD((s8 *)record, s32 *, USER_LOBBY_RECORD_CONFIRM);
        switch (option) {
        case 0:
            set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_CONFIRM), USER_LOBBY_TEXT_CONFIRM_0);
            break;
        case 1:
            set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_CONFIRM), USER_LOBBY_TEXT_CONFIRM_1);
            break;
        case 2:
            set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_CONFIRM), USER_LOBBY_TEXT_CONFIRM_2);
            break;
        }
        if (((u8 *)((u32)record + USER_LOBBY_RECORD_FLAG_BASE))[USER_LOBBY_RECORD_FLAG_A] != 0) {
            yesNoText = USER_LOBBY_TEXT_YES;
        } else {
            yesNoText = USER_LOBBY_TEXT_NO;
        }
        set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_FLAG_A), yesNoText);
        if (((u8 *)((u32)record + USER_LOBBY_RECORD_FLAG_BASE))[USER_LOBBY_RECORD_FLAG_B] != 0) {
            yesNoText = USER_LOBBY_TEXT_YES;
        } else {
            yesNoText = USER_LOBBY_TEXT_NO;
        }
        set_widget_text_id(M2C_FIELD(screen, s32 *, USER_LOBBY_WIDGET_FLAG_B), yesNoText);
    }
}
/* Constructs the class-31 Hellbent splash item object: installs its vtable, starts
 * the real-time timer, clears the cached screen ref, attaches the item-19 text panel
 * and installs the node-action callback, then returns item.
 * NOTE (same execution): init_splash_wb is the same constructor with class 33 and
 * its own vtable/callback; init_splash_effect shares the install/timer/state/screen
 * skeleton but arms a second timer. */
void *init_hellbent_splash(void *item) {
    s32 get_or_create_item19_screen();
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK real_time_timer_init(void *);
    extern M2C_UNK g_hellbent_splash_item_vtable;
    extern M2C_UNK hellbent_splash_node_action;
    item_object_base_init(item, HELLBENT_SPLASH_ITEM_CLASS, 1);
    M2C_FIELD(item, M2C_UNK **, 0) = &g_hellbent_splash_item_vtable;
    real_time_timer_init(item + HELLBENT_SPLASH_TIMER);
    M2C_FIELD(item, s32 *, HELLBENT_SPLASH_REF) = 0;
    M2C_FIELD(item, s32 *, HELLBENT_SPLASH_SCREEN) = get_or_create_item19_screen();
    M2C_FIELD(item, M2C_UNK **, ITEM_EVT_CALLBACK) = &hellbent_splash_node_action;
    return item;
}

/* Hellbent-logo screen's slot_06 hook: load its title text from
 * g_logo_hb_text_path ("UI\FE\LogoHB.bin") into a temporary TextBuffer, install
 * that text on the menu item object, then release the temporary buffer.
 * NOTE (same execution): the title-install slot_06 hooks (user_logo_wb_slot_06,
 * user_credits_slot_06, user_profile_select_slot_06, user_score_screen_slot_06)
 * run this same load/install/free sequence with their own .bin path strings. */
void user_logo_hb_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_logo_hb_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_logo_hb_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

/* Create (or reuse item object 31) the "UI/SplashHellbent" menu effect, assign
 * its text and link its menu nodes under parent with mode-0 compare events.
 * The four-level {next, menu_tree_compare, next} walk has the same execution as
 * splash_effect_create, get_or_create_item28_screen, splash_wb_effect_create, legal_splash_effect_create and
 * build_skirmish_score_menu. */
void *hellbent_splash_effect_create(void **parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_hellbent_splash(void *);
    s32 get_or_create_item19_screen(M2C_UNK);
    M2C_UNK ui_effect_set_panel_text(s32, M2C_UNK *);
    void *get_item_object(M2C_UNK);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_hellbent_splash_vtable;
    extern M2C_UNK g_hellbent_splash_text;
    M2C_UNK sp0[3];
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *menu;
    menu = get_item_object(31);
    if (!menu) {
        menu = effect_alloc(96, &g_hellbent_splash_vtable, 42);
        if (menu)
            menu = init_hellbent_splash(menu);
    } else {
        M2C_FIELD(menu, s32 *, 92) = get_or_create_item19_screen(0);
    }
    text_load_from_string(sp0, &g_hellbent_splash_text);
    ui_effect_set_panel_text(M2C_FIELD(menu, s32 *, 92), sp0);
    menu_tree_compare(parent, (void **)menu, M2C_FIELD(menu, u8 *, 16) == 0, 0);
#pragma cplusplus on
    if (((LogoMenuNode *)menu)->next()) {
        if (parent) {
            src1 = ((LogoMenuNode *)parent)->next();
            dst1 = ((LogoMenuNode *)menu)->next();
            menu_tree_compare(src1, (void **)dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((LogoMenuNode *)dst1)->next()) {
                if (src1) {
                    src2 = ((LogoMenuNode *)src1)->next();
                    dst2 = ((LogoMenuNode *)dst1)->next();
                    menu_tree_compare(src2, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)dst2)->next()) {
                        if (src2) {
                            src3 = ((LogoMenuNode *)src2)->next();
                            dst3 = ((LogoMenuNode *)dst2)->next();
                            menu_tree_compare(src3, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((LogoMenuNode *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((LogoMenuNode *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((LogoMenuNode *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((LogoMenuNode *)dst2)->next();
                            menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((LogoMenuNode *)dst3)->next()) {
                                menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((LogoMenuNode *)dst1)->next();
                    menu_tree_compare(0, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)dst2)->next()) {
                        dst3 = ((LogoMenuNode *)dst2)->next();
                        menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((LogoMenuNode *)dst3)->next()) {
                            menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((LogoMenuNode *)menu)->next();
            menu_tree_compare(0, (void **)dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((LogoMenuNode *)dst1)->next()) {
                dst2 = ((LogoMenuNode *)dst1)->next();
                menu_tree_compare(0, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((LogoMenuNode *)dst2)->next()) {
                    dst3 = ((LogoMenuNode *)dst2)->next();
                    menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)dst3)->next()) {
                        menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
#pragma cplusplus reset
    text_free(sp0);
    return menu;
}

s32 user_logo_hb_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    void **childPanel;

    /* Gate the hellbent-logo screen on its cached item-19 child panel: run the
     * shared user-screen slot-04 readiness check on the panel first and return 0
     * while it is not ready, then apply the same gate to this screen.
     * NOTE (same execution): user_language_select_slot_04, user_logo_wb_slot_04
     * and user_legal_slot_04 run this identical body with a different panel field. */
    childPanel = M2C_FIELD(screen, void ***, LOGO_HB_CHILD_PANEL);
    if ((childPanel != NULL) && (M2C_FIELD(*childPanel, s32(**)(void *), USER_SCREEN_READY_OFF)(childPanel) == 0)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

#pragma thumb on
/* Hellbent-logo screen's menu slot-07 hook: a pure tail-call thunk that
 * forwards straight to the shared achievements top-screen slot-07 handler.
 * NOTE (same execution): byte-identical to user_logo_wb_slot_07 (same target). */
void user_logo_hb_slot_07(void) {
    M2C_UNK user_achievements_top_screen_slot_07(void);
    user_achievements_top_screen_slot_07();
}

void hellbent_splash_rebuild_chain(void *item) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK menu_clone_node_chain(void *);
    M2C_UNK timer_base_release(void *);

    /* Tears down the Hellbent-splash item's cached screen ref handle and real-time timer,
     * then rebuilds and relinks its menu chain from item.
     * NOTE (same execution): the release-ref / release-timer / rebuild-chain tail is the
     * same as legal_screen_rebuild_splash, func_020bea6c and retrieve_marked_units_objective_release_handles; only the
     * ref-handle offset and the chain-rebuild callee differ. */
    if (M2C_FIELD(item, s32 *, HELLBENT_SPLASH_REF) != 0) {
        ref_handle_mark_release(item + HELLBENT_SPLASH_REF);
        M2C_FIELD(item, s32 *, HELLBENT_SPLASH_REF) = 0;
    }
    timer_base_release(item + HELLBENT_SPLASH_TIMER);
    menu_clone_node_chain(item);
}

/* Rebuilds the hellbent-logo screen's child widgets, installs the button-input
 * callback on every kind-1 item and then makes the screen active.
 * NOTE (same execution): this walk-and-wire skeleton is shared with
 * user_logo_wb_slot_08, user_units_tab_slot_08 and user_score_tab_slot_08
 * (only the installed button callback differs). */
void user_logo_hb_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK user_logo_hb_button_callback;
    u32 index;
    u32 offset;
    u16 widgetId;
    u32 kind;
    void *widget;
    void *info;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            widget = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
            info = M2C_FIELD(widget, void **, USER_TAB_ITEM_INFO);
            if (info != NULL) {
                widgetId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                if (info != NULL) {
                    kind = (u32)(M2C_FIELD(info, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    kind = USER_TAB_ITEM_KIND_NONE;
                }
                if (kind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD(widget, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_logo_hb_button_callback;
                }
            }
            index += 1;
            offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

s32 hellbent_splash_node_action(void *event, M2C_UNK parent) {
    s32 handled;
    u8 flagB;

    /* Handles the Hellbent-splash item's generic activation event: when the menu is idle
     * (kind 0, flags A/B/C clear) and the rebuild command arrives, drop the item's cached
     * ref handle and timer, relink its menu chain and report 1 when handled.
     * NOTE (same execution): the kind-0 / three-clear-flags activation gate with a
     * rebuild callee is shared with splash_wb_rebuild_check, func_020d7dbc,
     * cheats_menu_node_action and user_store_mini_figs_input_handler; only the command word and callee differ. */
    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) && (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == HELLBENT_SPLASH_EVT_REBUILD)) {
            hellbent_splash_rebuild_chain(parent);
            handled = 1;
        }
    }
    return handled;
}

/* Activation slot for the Hellbent logo screen: when enabled, arm its embedded
 * real-time timer to rebuild the splash menu chain after USER_LOGO_REFRESH_DELAY
 * via user_logo_hb_rebuild_timer_callback; otherwise flag the node disabled.
 * NOTE (same execution): user_logo_wb_slot_12 arms the same +60 timer with its own
 * rebuild callback and sets +11 on disable; user_legal_slot_12 and
 * user_start_screen_slot_12 share the arm-or-disable shape but run different setup. */
s32 user_logo_hb_slot_12(void *node, s32 enable) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK timer_message_arm(void *, M2C_UNK, s32, M2C_UNK);
    extern M2C_UNK user_logo_hb_rebuild_timer_callback;
    if (enable != 0) {
        timer_message_arm((u8 *)node + USER_SCREEN_NODE_TIMER, USER_LOGO_REFRESH_DELAY,
            callback_entry_create(&user_logo_hb_rebuild_timer_callback, node, 0), 0);
    } else {
        M2C_FIELD(node, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

#pragma thumb on
/* Timer callback armed by the HB-logo screen's activation hook: forwards the
 * timer's context to hellbent_splash_rebuild_chain, which tears down the cached
 * splash ref/timer and relinks the Hellbent splash menu chain.
 * NOTE (same execution): splash_wb_rebuild_timeout_callback is the white-boss
 * logo's equivalent thunk, forwarding to splash_wb_rebuild_chain. */
void user_logo_hb_rebuild_timer_callback(void *context) {
    hellbent_splash_rebuild_chain(context);
}
/* Button callback installed on the Hellbent-logo screen's kind-1 items:
 * forwards the widget's input event to the shared button input handler and
 * reports no result change.
 * NOTE (same execution): byte-identical to user_lobby_settings_button_callback,
 * user_map_tab_button_callback, objectives_tab_button_callback, func_020d85c8
 * and user_score_tab_button_callback. */
s32 user_logo_hb_button_callback(void) {
    user_button_widget_handle_input();
    return 0;
}

/* Slot_01 destructor for the hand-held (HB) logo screen: destroy the real-time timer
 * at offset 60, run the shared item-object teardown, then free the effect object.
 * NOTE (same execution): user_logo_wb_slot_01 is byte-identical to this function. */
s32 user_logo_hb_slot_01(s32 item) {
    M2C_UNK effect_free(s32);
    M2C_UNK real_time_timer_slot_00(s32);
    M2C_UNK item_object_base_cleanup(s32);
    real_time_timer_slot_00(item + 60);
    item_object_base_cleanup(item);
    effect_free(item);
    return item;
}

/* Vtable slot 03 (child-node getter) for the hellbent-logo screen: return the cached
 * item-19 child panel stored at LOGO_HB_CHILD_PANEL (+92).
 * NOTE (same execution): user_logo_wb_slot_03 is byte-identical; the other user-screen
 * slot_03 getters (user_cheat_keyboard_screen_slot_03, user_lego_store_slot_03,
 * user_campaign_faction_select_slot_03) are the same single-load getter over their own
 * cached child-panel field. */
void *user_logo_hb_slot_03(void *self) {
    return M2C_FIELD(self, void **, LOGO_HB_CHILD_PANEL);
}

s32 user_logo_hb_slot_00(s32 item) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK real_time_timer_slot_00(s32);

    /* Vtable slot 00 (non-deleting destructor) of the hand-held (HB) logo screen:
     * destroy the embedded real-time timer at HELLBENT_SPLASH_TIMER, run the shared
     * item-object teardown, and return the object. NOTE (same execution):
     * byte-identical to user_logo_wb_slot_00; user_logo_hb_slot_01 adds a trailing
     * effect_free and is byte-identical to user_logo_wb_slot_01. */
    real_time_timer_slot_00(item + HELLBENT_SPLASH_TIMER);
    item_object_base_cleanup(item);
    return item;
}

/* Initialize a freshly allocated WB splash menu effect: install its vtable, arm
 * its timer, clear the state, attach the item-19 text-panel screen and install
 * the rebuild-check callback.  NOTE (same execution): init_hellbent_splash runs
 * the same skeleton with a different class/vtable/callback, and init_splash_effect
 * shares the install/timer/state/screen tail but arms a second timer. */
void *init_splash_wb(void *effect) {
    s32 get_or_create_item19_screen();
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK real_time_timer_init(void *);
    extern M2C_UNK splash_wb_vtable;
    extern M2C_UNK splash_wb_rebuild_check;
    item_object_base_init(effect, SPLASH_WB_ITEM_CLASS, 1);
    M2C_FIELD(effect, M2C_UNK **, 0) = &splash_wb_vtable;
    real_time_timer_init(effect + SPLASH_WB_TIMER);
    M2C_FIELD(effect, s32 *, SPLASH_WB_STATE) = 0;
    M2C_FIELD(effect, s32 *, SPLASH_WB_SCREEN) = get_or_create_item19_screen();
    M2C_FIELD(effect, M2C_UNK **, ITEM_EVT_CALLBACK) = &splash_wb_rebuild_check;
    return effect;
}

/* Vtable slot 06 of the WB logo screen: loads the "UI\\FE\\LogoWB.bin" title into a
 * temporary TextBuffer, installs it on the item object as its text effect and frees
 * the temporary buffer.
 * NOTE (same execution): this load/install/free sequence is byte-identical to
 * user_options_slot_06, user_stats_screen_slot_06 and the other *_slot_06 text
 * installers; only the path differs. */
void user_logo_wb_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_logo_wb_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_logo_wb_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/*
 * Reuses cached item object 33 or allocates a 96-byte "UI/SplashWB" splash menu
 * effect (running init_splash_wb on allocation), assigns its text and links it
 * under parent with mode-0 menu_tree_compare events, then reparents up to three
 * levels of its child chain. Same execution as hellbent_splash_effect_create,
 * splash_effect_create, get_or_create_item28_screen, menu_item_create_and_link and the other
 * create-and-link helpers: the four-level {next, menu_tree_compare, next} walk
 * is identical; only the cached slot, effect size/type, text and initializer
 * differ, so none has fully identical execution to this one.
 */
extern "C" void *splash_wb_effect_create(void *parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_splash_wb(void *);
    s32 get_or_create_item19_screen(M2C_UNK);
    M2C_UNK ui_effect_set_panel_text(s32, M2C_UNK *);
    void *get_item_object(M2C_UNK);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK splash_wb_effect_info;
    extern M2C_UNK splash_wb_effect_text;
    M2C_UNK textBuf[3];
    void *parentNext1, *parentNext2, *parentNext3, *effectNext1, *effectNext2, *effectNext3, *effectNext4, *effect;

    effect = get_item_object(33);
    if (!effect) {
        effect = effect_alloc(96, &splash_wb_effect_info, 41);
        if (effect)
            effect = init_splash_wb(effect);
    } else {
        M2C_FIELD(effect, s32 *, 92) = get_or_create_item19_screen(0);
    }
    text_load_from_string(textBuf, &splash_wb_effect_text);
    ui_effect_set_panel_text(M2C_FIELD(effect, s32 *, 92), textBuf);
    menu_tree_compare(parent, (void **)effect, M2C_FIELD(effect, u8 *, 16) == 0, 0);
    if (((LogoMenuNode *)effect)->next()) {
        if (parent) {
            parentNext1 = ((LogoMenuNode *)parent)->next();
            effectNext1 = ((LogoMenuNode *)effect)->next();
            menu_tree_compare(parentNext1, (void **)effectNext1, M2C_FIELD(effectNext1, u8 *, 16) == 0, 0);
            if (((LogoMenuNode *)effectNext1)->next()) {
                if (parentNext1) {
                    parentNext2 = ((LogoMenuNode *)parentNext1)->next();
                    effectNext2 = ((LogoMenuNode *)effectNext1)->next();
                    menu_tree_compare(parentNext2, (void **)effectNext2, M2C_FIELD(effectNext2, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)effectNext2)->next()) {
                        if (parentNext2) {
                            parentNext3 = ((LogoMenuNode *)parentNext2)->next();
                            effectNext3 = ((LogoMenuNode *)effectNext2)->next();
                            menu_tree_compare(parentNext3, (void **)effectNext3, M2C_FIELD(effectNext3, u8 *, 16) == 0, 0);
                            if (((LogoMenuNode *)effectNext3)->next()) {
                                if (parentNext3) {
                                    effectNext4 = ((LogoMenuNode *)effectNext3)->next();
                                    menu_tree_link_tail(effectNext4, ((LogoMenuNode *)parentNext3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((LogoMenuNode *)effectNext3)->next(), 0, 0);
                                }
                            }
                        } else {
                            effectNext3 = ((LogoMenuNode *)effectNext2)->next();
                            menu_tree_compare(0, (void **)effectNext3, M2C_FIELD(effectNext3, u8 *, 16) == 0, 0);
                            if (((LogoMenuNode *)effectNext3)->next()) {
                                menu_tree_link_tail(((LogoMenuNode *)effectNext3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    effectNext2 = ((LogoMenuNode *)effectNext1)->next();
                    menu_tree_compare(0, (void **)effectNext2, M2C_FIELD(effectNext2, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)effectNext2)->next()) {
                        effectNext3 = ((LogoMenuNode *)effectNext2)->next();
                        menu_tree_compare(0, (void **)effectNext3, M2C_FIELD(effectNext3, u8 *, 16) == 0, 0);
                        if (((LogoMenuNode *)effectNext3)->next()) {
                            menu_tree_link_tail(((LogoMenuNode *)effectNext3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            effectNext1 = ((LogoMenuNode *)effect)->next();
            menu_tree_compare(0, (void **)effectNext1, M2C_FIELD(effectNext1, u8 *, 16) == 0, 0);
            if (((LogoMenuNode *)effectNext1)->next()) {
                effectNext2 = ((LogoMenuNode *)effectNext1)->next();
                menu_tree_compare(0, (void **)effectNext2, M2C_FIELD(effectNext2, u8 *, 16) == 0, 0);
                if (((LogoMenuNode *)effectNext2)->next()) {
                    effectNext3 = ((LogoMenuNode *)effectNext2)->next();
                    menu_tree_compare(0, (void **)effectNext3, M2C_FIELD(effectNext3, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)effectNext3)->next()) {
                        menu_tree_link_tail(((LogoMenuNode *)effectNext3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    text_free(textBuf);
    return effect;
}
#pragma cplusplus off
s32 user_logo_wb_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    void **childPanel;

    /* Readiness gate (vtable slot 04) for the white-boss logo screen: if its cached
     * item-19 child panel exists but reports itself not ready through vtable slot 4,
     * return 0; otherwise defer to the shared top-screen readiness walk.
     * NOTE (same execution): byte-identical to user_logo_hb_slot_04; user_legal_slot_04
     * and user_language_select_slot_04 run the same gate over a different cached field. */
    childPanel = M2C_FIELD(screen, void ***, LOGO_WB_CHILD_PANEL);
    if ((childPanel != NULL) && (M2C_FIELD(*childPanel, MenuNodeIdleCheck *, MENU_NODE_IDLE_METHOD)(childPanel) == 0)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

#pragma thumb on
/* White-boss logo screen's slot-07 hook: this screen has no per-frame work of
 * its own, so it defers entirely to the shared top-screen slot-07 refresh
 * handler. NOTE (same execution): byte-identical to user_logo_hb_slot_07
 * (main_020BE184.c) and user_language_select_slot_07 (main_020BC1DC.c). */
void user_logo_wb_slot_07(void) {
    M2C_UNK user_achievements_top_screen_slot_07(void);
    user_achievements_top_screen_slot_07();
}

void splash_wb_rebuild_chain(void *parent) {
    M2C_UNK ref_handle_mark_release(void *);
    void *hellbent_splash_effect_create(void **);
    M2C_UNK timer_base_release(void *);

    /* Drop the parent's cached splash screen ref and real-time timer, then relink
     * the splash menu chain from the same parent. NOTE (same execution):
     * hellbent_splash_rebuild_chain, legal_screen_rebuild_splash and retrieve_marked_units_objective_release_handles
     * share this release-ref / release-timer / rebuild tail; only the field offsets
     * and the chain-rebuild callee differ. */
    if (M2C_FIELD(parent, s32 *, SPLASH_WB_REF) != 0) {
        ref_handle_mark_release(parent + SPLASH_WB_REF);
        M2C_FIELD(parent, s32 *, SPLASH_WB_REF) = 0;
    }
    timer_base_release(parent + SPLASH_WB_TIMER);
    hellbent_splash_effect_create(parent);
}

/* Set up the white-box logo screen: mark its screen type, install the logo button
 * handler on every action-kind element of the descriptor list, then activate the
 * screen.  Elements with no descriptor or the invalid id are skipped.
 * NOTE (same execution): user_units_tab_slot_08, user_score_tab_slot_08 and
 * user_movie_screen_slot_08 walk this same element list with the same high-nibble
 * widget-kind check and install a different callback; user_logo_wb_button_handler
 * itself is byte-identical to user_map_tab_button_callback. */
void user_logo_wb_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK user_logo_wb_button_handler;
    u32 index;
    u32 entry_offset;
    u16 desc_id;
    u32 kind;
    void *element;
    void *desc;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        entry_offset = 0;
        do {
            element = M2C_FIELD((M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST) + entry_offset), void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
            if (desc != NULL) {
                desc_id = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            } else {
                desc_id = MAIN_MENU_INVALID_ID;
            }
            if (desc_id != MAIN_MENU_INVALID_ID) {
                if (desc != NULL) {
                    kind = (u32)(M2C_FIELD(desc, u8 *, UI_DESC_KIND) << 24) >> 28;
                } else {
                    kind = UI_WIDGET_KIND_NONE;
                }
                if (kind == UI_WIDGET_KIND_ACTION) {
                    M2C_FIELD(element, M2C_UNK **, 8) = &user_logo_wb_button_handler;
                }
            }
            index += 1;
            entry_offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

void splash_wb_rebuild_chain();

/* Handles the WB splash item's generic activation event: when the gate and all three
 * modal flags are clear and the rebuild action is requested, drop the cached ref and
 * timer and recreate the splash, reporting 1 when handled.
 * NOTE (same execution): splash_effect_rebuild_check and the splash/score/store
 * node-action family share this gate/flag/action prefix; only the action code and
 * the callee differ. */
s32 splash_wb_rebuild_check(void *effect, M2C_UNK parent) {
    s32 ran;
    u8 modalFlag;

    ran = 0;
    if ((M2C_FIELD(effect, s32 *, SPLASH_NODE_GATE) == 0) && (M2C_FIELD(effect, u8 *, SPLASH_NODE_FLAG28) == 0)) {
        modalFlag = M2C_FIELD(effect, u8 *, SPLASH_NODE_FLAG29);
        if ((modalFlag == 0) && ((modalFlag != 0) || (M2C_FIELD(effect, u16 *, SPLASH_NODE_FLAG30) == 0)) && (M2C_FIELD(effect, s32 *, SPLASH_NODE_ACTION) == SPLASH_ACT_REBUILD)) {
            splash_wb_rebuild_chain(parent);
            ran = 1;
        }
    }
    return ran;
}

/* Activation slot for the WB-logo screen node: when enabled, create a callback
 * entry for splash_wb_rebuild_timeout_callback (the splash_wb_rebuild_chain thunk)
 * and arm the node's embedded timer for USER_LOGO_SPLASH_REBUILD_DELAY frames;
 * when disabled, set the node's disabled flag.
 * NOTE (same execution): user_logo_hb_slot_12 uses the same slot_12 skeleton
 * (+60 timer, 2000-frame delay, +11 disabled flag) with its own rebuild thunk;
 * user_legal_slot_12 and user_start_screen_slot_12 share the arm/disable shape. */
s32 user_logo_wb_slot_12(void *node, s32 enabled) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK timer_message_arm(void *, M2C_UNK, s32, M2C_UNK);
    extern M2C_UNK splash_wb_rebuild_timeout_callback;
    if (enabled != 0) {
        timer_message_arm(node + USER_SCREEN_NODE_TIMER, USER_LOGO_SPLASH_REBUILD_DELAY,
            callback_entry_create(&splash_wb_rebuild_timeout_callback, node, 0), 0);
    } else {
        M2C_FIELD(node, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

#pragma thumb on
/* Timer callback armed by the WB-logo screen's activation hook: forwards the
 * timer's context to splash_wb_rebuild_chain, which tears down the cached splash
 * ref/timer and recreates the white-boss splash menu chain.
 * NOTE (same execution): user_logo_hb_rebuild_timer_callback is the Hellbent
 * logo's equivalent thunk, forwarding to hellbent_splash_rebuild_chain. */
void splash_wb_rebuild_timeout_callback(void *context) {
    splash_wb_rebuild_chain(context);
}
/* WB-logo screen button callback: forwards the widget's input event to the
 * shared button input handler and reports no result change.
 * NOTE (same execution): byte-identical to user_map_tab_button_callback,
 * objectives_tab_button_callback, func_020d85c8 and user_score_tab_button_callback. */
s32 user_logo_wb_button_handler(void) {
    user_button_widget_handle_input();
    return 0;
}

s32 user_logo_wb_slot_01(s32 itemObject) {
    M2C_UNK effect_free(s32);
    M2C_UNK real_time_timer_slot_00(s32);
    M2C_UNK item_object_base_cleanup(s32);
    /* Vtable slot 01 of the WB splash/logo screen: its deleting destructor. Destroys the
     * embedded real-time timer at SPLASH_WB_TIMER, runs the shared item-object teardown
     * (reinstall the base vtable, drop the deferred-refresh tree) without deleting the
     * object, then returns the object itself to the effect arena with effect_free.
     * NOTE (same execution): byte-identical to user_logo_hb_slot_01; the slot-00 twin
     * user_logo_wb_release is the same teardown minus the trailing effect_free. */
    real_time_timer_slot_00(itemObject + SPLASH_WB_TIMER);
    item_object_base_cleanup(itemObject);
    effect_free(itemObject);
    return itemObject;
}

/* Vtable slot 03 (child-node getter) for the white-boss logo screen: return the
 * cached item-19 child panel stored at LOGO_WB_CHILD_PANEL (+92).
 * NOTE (same execution): byte-identical to user_logo_hb_slot_03; the other
 * user-screen slot_03 getters return their own cached child-panel field. */
void *user_logo_wb_slot_03(void *self) {
    return M2C_FIELD(self, void **, LOGO_WB_CHILD_PANEL);
}

/* Vtable slot 00 (release) of the WB splash/logo screen: destroy the embedded
 * real-time timer at SPLASH_WB_TIMER and run the shared item-object teardown,
 * without freeing the object. NOTE (same execution): byte-identical to
 * user_logo_hb_slot_00; the slot-01 twin user_logo_wb_slot_01 runs the same
 * teardown plus effect_free. */
s32 user_logo_wb_release(s32 item) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK real_time_timer_slot_00(s32);
    real_time_timer_slot_00(item + SPLASH_WB_TIMER);
    item_object_base_cleanup(item);
    return item;
}

/* Constructs the main-menu node: base-init as item-object class 35 / kind 1,
 * install the user_main_menu vtable, clear the cached menu fields, link the
 * child node and install main_menu_node_action as the activation callback.
 * NOTE (same execution): the base-init / vtable-install / field-clear outline
 * is shared with user_skirmish_setup_node_init, objectives_menu_node_init,
 * user_pause_menu_node_init and the other item-object constructors; only the
 * class id, vtable, cached fields and callback differ. */
void *main_menu_node_init(void *menu) {
    s32 get_or_create_menu_child(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_main_menu_node_vtable;
    extern M2C_UNK main_menu_node_action;
    item_object_base_init(menu, MAIN_MENU_NODE_CLASS, MAIN_MENU_NODE_KIND);
    M2C_FIELD(menu, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_main_menu_node_vtable;
    M2C_FIELD(menu, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(menu, s32 *, MAIN_MENU_DIALOG_HANDLE) = 0;
    M2C_FIELD(menu, s32 *, MAIN_MENU_TABLE_INDEX) = 0;
    M2C_FIELD(menu, s8 *, MAIN_MENU_FLAG_A) = 0;
    M2C_FIELD(menu, s8 *, MAIN_MENU_FLAG_B) = 0;
    M2C_FIELD(menu, s32 *, MAIN_MENU_SLOT_A) = 0;
    M2C_FIELD(menu, s32 *, MAIN_MENU_SLOT_B) = 0;
    M2C_FIELD(menu, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child(0);
    M2C_FIELD(menu, M2C_UNK **, ITEM_EVT_CALLBACK) = &main_menu_node_action;
    return menu;
}

/* Main-menu item-object vtable slot 6: load the title text from the
 * "UI\FE\MainMenu.bin" path into a temporary TextBuffer, install it on the
 * item object and free the buffer.  Same execution as the other
 * user_*_slot_06 text installers (user_logo_hb_slot_06, user_logo_wb_slot_06,
 * user_options_slot_06), which differ only in the path installed. */
void user_main_menu_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_main_menu_text_path;
    M2C_UNK titleText[3];

    text_load_from_string(titleText, &g_main_menu_text_path);
    item_object_install_text(itemObject, titleText);
    text_free(titleText);
}

#pragma cplusplus on
extern "C" void *get_or_create_main_menu_screen(void *arg0) {
    /*
     * Create (or reuse the cached slot at data_02157ebc+12) the 108-byte main-menu
     * effect, run main_menu_node_init on allocation, and link its child chain under
     * parent with mode-0 menu_tree_compare events.
     * The four-level {next, menu_tree_compare, next} walk has the same execution
     * as hellbent_splash_effect_create, splash_wb_effect_create,
     * splash_effect_create, get_or_create_item28_screen, legal_splash_effect_create and
     * build_skirmish_score_menu; only the cached slot, effect size/type and
     * initializer differ, so none is fully identical to this one.
     */
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *main_menu_node_init(void *);
    void set_game_language(int);
    extern s32 g_selected_language;
    extern M2C_UNK data_02157ebc;
    void *get_item_object(M2C_UNK);
    s32 get_or_create_menu_child(s32);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214d054;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *menu;

    if (!g_selected_language)
        set_game_language(1);
    menu = M2C_FIELD(&data_02157ebc, void **, 12);
    if (!menu) {
        menu = effect_alloc(108, &data_0214d054, 71);
        if (menu)
            menu = main_menu_node_init(menu);
    } else {
        M2C_FIELD(menu, s32 *, 60) = get_or_create_menu_child(0);
        M2C_FIELD(menu, s32 *, 92) = 0;
    }
    menu_tree_compare(arg0, (void **)menu, M2C_FIELD(menu, u8 *, 16) == 0, 0);
    if (((LogoMenuNode *)menu)->next()) {
        if (arg0) {
            src1 = ((LogoMenuNode *)arg0)->next();
            dst1 = ((LogoMenuNode *)menu)->next();
            menu_tree_compare(src1, (void **)dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((LogoMenuNode *)dst1)->next()) {
                if (src1) {
                    src2 = ((LogoMenuNode *)src1)->next();
                    dst2 = ((LogoMenuNode *)dst1)->next();
                    menu_tree_compare(src2, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)dst2)->next()) {
                        if (src2) {
                            src3 = ((LogoMenuNode *)src2)->next();
                            dst3 = ((LogoMenuNode *)dst2)->next();
                            menu_tree_compare(src3, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((LogoMenuNode *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((LogoMenuNode *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((LogoMenuNode *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((LogoMenuNode *)dst2)->next();
                            menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((LogoMenuNode *)dst3)->next()) {
                                menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((LogoMenuNode *)dst1)->next();
                    menu_tree_compare(0, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)dst2)->next()) {
                        dst3 = ((LogoMenuNode *)dst2)->next();
                        menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((LogoMenuNode *)dst3)->next()) {
                            menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((LogoMenuNode *)menu)->next();
            menu_tree_compare(0, (void **)dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((LogoMenuNode *)dst1)->next()) {
                dst2 = ((LogoMenuNode *)dst1)->next();
                menu_tree_compare(0, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((LogoMenuNode *)dst2)->next()) {
                    dst3 = ((LogoMenuNode *)dst2)->next();
                    menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((LogoMenuNode *)dst3)->next()) {
                        menu_tree_link_tail(((LogoMenuNode *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return menu;
}
#pragma cplusplus off

/* Walks the shared UI descriptor list and binds main-menu child widgets: ids 543/544
 * cache the two preview widgets and flag their descriptors, ids 17..24 build an
 * action widget (id 22 is ignored), and kind-1 items get user_main_menu_button_handler
 * installed and are collected in the +64 element table.  The menu is then activated
 * through ui_manager_set_active_widget.
 * NOTE (same execution): the other *_slot_08 hooks share this list-walk/dispatch/bind
 * skeleton; within this switch the command ids 17..24 share one action-widget call
 * and the 543/544 cases share the descriptor-flag store. */
void user_main_menu_slot_08(void *arg0) {
    M2C_UNK user_screen_type_slot_08(void);
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK start_widget_scaled_transition(void *, s32, s32, s32);
    extern M2C_UNK user_main_menu_button_handler;
    u32 idx;
    u32 off;
    u16 id;
    u32 kind;
    void *elem;
    void *desc;

    user_screen_type_slot_08();
    idx = 0;
    if (idx < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        off = 0;
        do {
            elem = M2C_FIELD((M2C_FIELD(arg0, void **, UI_SCREEN_ELEMENT_LIST) + off), void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(elem, void **, UI_ELEMENT_DESC);
            if (desc != NULL) {
                id = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            } else {
                id = 65535;
            }
            if (id != 65535) {
                switch (id) {
                case MAIN_MENU_PREVIEW_A:
                    M2C_FIELD(arg0, void **, MAIN_MENU_SLOT_A) = elem;
                    desc = M2C_FIELD(elem, void **, UI_ELEMENT_DESC);
                    M2C_FIELD(desc, u8 *, MAIN_MENU_FORCE_FLAG) = MAIN_MENU_FORCE_VALUE;
                    break;
                case MAIN_MENU_PREVIEW_B:
                    M2C_FIELD(arg0, void **, MAIN_MENU_SLOT_B) = elem;
                    desc = M2C_FIELD(elem, void **, UI_ELEMENT_DESC);
                    M2C_FIELD(desc, u8 *, MAIN_MENU_FORCE_FLAG) = MAIN_MENU_FORCE_VALUE;
                    break;
                case MAIN_MENU_CMD_22:
                    break;
                case MAIN_MENU_CMD_17:
                case MAIN_MENU_CMD_18:
                case MAIN_MENU_CMD_19:
                case MAIN_MENU_CMD_20:
                case MAIN_MENU_CMD_21:
                case MAIN_MENU_CMD_23:
                case MAIN_MENU_CMD_24:
                    id = MAIN_MENU_ACTION_WIDGET_ID;
                    start_widget_scaled_transition(elem, id, 20, 100);
                    break;
                default:
                    goto skip;
                }
            skip:
                elem = M2C_FIELD((M2C_FIELD(arg0, void **, UI_SCREEN_ELEMENT_LIST) + off), void **, UI_LIST_ELEMENT_PTR);
                desc = M2C_FIELD(elem, void **, UI_ELEMENT_DESC);
                if (desc != NULL) {
                    kind = (u32)(M2C_FIELD(desc, u8 *, UI_DESC_KIND) << 24) >> 28;
                } else {
                    kind = USER_TAB_ITEM_KIND_NONE;
                }
                if (kind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, MAIN_MENU_TABLE_INDEX) * 4)), void **, MAIN_MENU_TABLE_BASE) = elem;
                    M2C_FIELD(arg0, s32 *, MAIN_MENU_TABLE_INDEX) = M2C_FIELD(arg0, s32 *, MAIN_MENU_TABLE_INDEX) + 1;
                    elem = M2C_FIELD((M2C_FIELD(arg0, void **, UI_SCREEN_ELEMENT_LIST) + off), void **, UI_LIST_ELEMENT_PTR);
                    M2C_FIELD(elem, M2C_UNK **, 8) = &user_main_menu_button_handler;
                }
            }
            off += 4;
            ++idx;
        } while (idx < (u32)M2C_FIELD(M2C_FIELD(arg0, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    M2C_FIELD(arg0, s32 *, MAIN_MENU_TABLE_INDEX) = 0;
    ui_manager_set_active_widget(arg0);
}

/* Main-menu button callback: on an activation event, reads the clicked widget's
 * info-block id (widget +4 -> +2) and opens the matching submenu - single-player,
 * multiplayer, camera options, achievements, item 28 or profile select; ids 19
 * and 21 are accepted without an action and a missing info block returns 0.
 * NOTE (same execution): lego_store_action_callback, equipment_menu_on_widget_click,
 * language_select_option_click and func_020e0174 share the button-info / u16-id switch skeleton,
 * but act on different widget ids, so none is a byte-identical twin. */
s32 user_main_menu_button_handler(void *widget, s32 unused, void *menu_tree) {
    s32 user_button_widget_handle_input(void);
    void get_or_create_single_player_menu_screen(void *);
    void get_or_create_multiplayer_menu_screen(void *);
    void build_achievements_menu(void *);
    void get_or_create_item28_screen(void *);
    void camera_options_screen_create(void *);
    s32 get_or_create_user_profile_select_screen(s32);
    s32 get_hud_context(void);
    s32 hud_set_effect_state_for_ui_state(s32, s32);
    s32 handled;
    u16 button_id;
    void *info;
    (void)unused;
    handled = UI_BTN_RESULT_NONE;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((u8 *)widget + UI_ELEMENT_DESC_PTR);
        if (info != NULL)
            button_id = *(u16 *)((u8 *)info + UI_DESC_ID);
        else
            button_id = MAIN_MENU_INVALID_ID;
        if (button_id == MAIN_MENU_INVALID_ID)
            return UI_BTN_RESULT_NONE;
        switch (button_id) {
        case MAIN_MENU_CMD_17:
            get_or_create_single_player_menu_screen(menu_tree);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MAIN_MENU_CMD_18:
            get_or_create_multiplayer_menu_screen(menu_tree);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MAIN_MENU_CMD_23:
            build_achievements_menu(menu_tree);
            handled = UI_BTN_RESULT_ACTIVATE;
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            break;
        case MAIN_MENU_CMD_24:
            get_or_create_item28_screen(menu_tree);
            handled = UI_BTN_RESULT_ACTIVATE;
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            break;
        case MAIN_MENU_CMD_19:
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MAIN_MENU_CMD_21:
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MAIN_MENU_CMD_20:
            camera_options_screen_create(menu_tree);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        case MAIN_MENU_CMD_22:
            get_or_create_user_profile_select_screen((s32)menu_tree);
            handled = UI_BTN_RESULT_ACTIVATE;
            break;
        }
    }
    return handled;
}

s32 main_menu_node_action(void *event, M2C_UNK parent) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    M2C_UNK get_or_create_user_profile_select_screen(M2C_UNK);
    s32 handled;
    u8 flagB;

    /* Handles the main-menu item's generic activation event: when the menu is idle
     * (kind 0, flags A/B/C clear) and command 2 is issued, switch the HUD effect to
     * UI state 1 and open the user-profile select screen, reporting 1 when handled.
     * NOTE (same execution): the generic-event activation gate (kind 0, three flags
     * clear, command 2) has the same execution as equipment_menu_node_action,
     * achievements_menu_input_handler, lego_store_screen_link_callback and multiplayer_menu_input_handler; only the
     * command value and the two callees differ. */
    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == MENU_EVT_GENERIC_KIND) && (M2C_FIELD(event, u8 *, MENU_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, MENU_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, MENU_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == MAIN_MENU_EVT_OPEN_PROFILES)) {
            hud_set_effect_state_for_ui_state(get_hud_context(), 1);
            get_or_create_user_profile_select_screen(parent);
            handled = 1;
        }
    }
    return handled;
}

/* Raises the main-menu node's "declined" result flag (MAIN_MENU_FLAG_A).  The
 * query-result event handler calls it before activating the main menu when the
 * random-event result window was closed through its decline entry. */
void main_menu_mark_result_declined(void *menu) {
    M2C_FIELD(menu, s8 *, MAIN_MENU_FLAG_A) = 1;
}

/* Raises the main-menu node's "query result" flag (MAIN_MENU_FLAG_B).  The
 * query-result event handler calls it before activating the main menu when the
 * random-event result window was closed with a nonzero result code.
 * NOTE (same execution): main_menu_mark_result_declined raises MAIN_MENU_FLAG_A
 * the same way. */
void main_menu_mark_result_query(void *menu) {
    M2C_FIELD(menu, s8 *, MAIN_MENU_FLAG_B) = 1;
}

void main_menu_dialog_rebuild_items(void *itemView, void *dialog) {
    M2C_UNK item_menu_rebuild_chain(s32);

    /* When the closing dialog is the one cached on the main-menu item, rebuild
     * that item's widget chain and clear the cached handle.
     * NOTE (same execution): skirmish_score_dialog_rebuild_items does the same
     * owner/handle comparison and chain rebuild, differing only in the score
     * screen's cached-handle field offset. */
    if (M2C_FIELD(dialog, s32 *, DIALOG_OWNER) == M2C_FIELD(itemView, s32 *, MAIN_MENU_DIALOG_HANDLE)) {
        item_menu_rebuild_chain(M2C_FIELD(itemView, s32 *, MAIN_MENU_DIALOG_HANDLE));
        M2C_FIELD(itemView, s32 *, MAIN_MENU_DIALOG_HANDLE) = 0;
    }
}

void main_menu_message_dialog_callback(void *itemView, void *dialogScreen) {
    M2C_UNK set_video_mode(M2C_UNK);
    M2C_UNK reset_video_mode();
    s32 get_hud_context();
    M2C_UNK hud_request_graphic(s32, M2C_UNK);
    M2C_UNK hud_refresh_unit_icons();
    M2C_UNK item_menu_rebuild_chain(s32);

    /* After a main-menu message dialog closes, rebuild the item chain from the
     * dialog's owner, redraw the HUD under video mode 4 and then restore the mode.
     * NOTE (same execution): no byte-identical whole-function twin;
     * message_dialog_default_callback runs the same rebuild/video-mode/HUD tail
     * but additionally validates all settings slots. */
    item_menu_rebuild_chain(*(void **)((char *)dialogScreen + DIALOG_OWNER));
    set_video_mode(4);
    hud_request_graphic(get_hud_context(), 0);
    get_hud_context();
    hud_refresh_unit_icons();
    reset_video_mode();
}
