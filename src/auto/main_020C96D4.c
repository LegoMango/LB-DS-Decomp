/* 14 functions from 0x020C96D4 to 0x020C9FC8 (main), found by ds-decomp. */
/* Node/object duplication and lifetime helpers for a linked render/entity hierarchy, plus the related vtable callbacks. */
#include "common.h"

s32 skirmish_get_selected_mission();

#pragma cplusplus on
struct Func020c9b68Node {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual Func020c9b68Node *next();
};
/* Vtable of a linked menu-tree/score node: slot 3 returns the next child/sibling. */
typedef struct Func020c9b68Node UserStatsScreenNode;
#pragma cplusplus off

#pragma thumb on
#pragma cplusplus on
/* Likely name: CopyNodeChain
 * Duplicates a chain of up to four linked nodes from the parent argument and attaches the copies through menu_tree_compare and menu_tree_link_tail; reuses a pooled node of type 61 when available.
 */
extern "C" void *menu_clone_node_chain(void *parent) {
    /* Creates or reuses a node and attaches a copy of parent's up-to-four-level
     * chain of linked nodes under it via menu_tree_compare/menu_tree_link_tail.
     * Reuses a pooled node of type 61 when one is free (installing
     * get_or_create_menu_child(0) at +88); otherwise allocates a 92-byte node
     * with data_0214de40 and runs init_user_start_screen on it. The four-level
     * {next, menu_tree_compare, next} walk has the same execution as
     * get_or_create_item28_screen, func_020bd814, splash_effect_create, legal_splash_effect_create,
     * get_or_create_main_menu_screen, get_or_create_multiplayer_menu_screen,
     * menu_item_create_and_link, get_or_create_item10_screen, get_or_create_user_pause_menu_node,
     * score_screen_node_add, hellbent_splash_effect_create and
     * splash_wb_effect_create; only the pool type/size and the +88/+92
     * initializer differ. */
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_user_start_screen(void *);
    s32 get_or_create_menu_child(M2C_UNK);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214de40;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *newNode;
    newNode = get_item_object(61);
    if (!newNode) {
        newNode = effect_alloc(92, &data_0214de40, 38);
        if (newNode) newNode = init_user_start_screen(newNode);
    } else {
        M2C_FIELD(newNode, s32 *, 88) = get_or_create_menu_child(0);
    }
    menu_tree_compare(parent, newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((Func020c9b68Node *)newNode)->next()) {
        if (parent) {
            src1 = ((Func020c9b68Node *)parent)->next();
            dst1 = ((Func020c9b68Node *)newNode)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020c9b68Node *)dst1)->next()) {
                if (src1) {
                    src2 = ((Func020c9b68Node *)src1)->next();
                    dst2 = ((Func020c9b68Node *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020c9b68Node *)dst2)->next()) {
                        if (src2) {
                            src3 = ((Func020c9b68Node *)src2)->next();
                            dst3 = ((Func020c9b68Node *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020c9b68Node *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((Func020c9b68Node *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((Func020c9b68Node *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Func020c9b68Node *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((Func020c9b68Node *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020c9b68Node *)dst3)->next()) {
                                menu_tree_link_tail(((Func020c9b68Node *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((Func020c9b68Node *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020c9b68Node *)dst2)->next()) {
                        dst3 = ((Func020c9b68Node *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((Func020c9b68Node *)dst3)->next()) {
                            menu_tree_link_tail(((Func020c9b68Node *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((Func020c9b68Node *)newNode)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020c9b68Node *)dst1)->next()) {
                dst2 = ((Func020c9b68Node *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((Func020c9b68Node *)dst2)->next()) {
                    dst3 = ((Func020c9b68Node *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((Func020c9b68Node *)dst3)->next()) {
                        menu_tree_link_tail(((Func020c9b68Node *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return newNode;
#pragma cplusplus off
}
/* Start-screen enter hook (vtable slot 08): installs the profile-select button
 * callback and refreshes the HUD; see the in-function note for same-execution peers. */
void user_start_screen_slot_08(void *view) {
    M2C_UNK user_screen_type_slot_08();
    void ui_manager_set_active_widget(void);
    s32 get_hud_context(void);
    void hud_set_icon_index(s32, s32);
    void hud_refresh_unit_icons(void);
    extern M2C_UNK user_start_screen_button_handler;
    u32 index;
    u32 entryOffset;
    u16 widgetId;
    u32 widgetKind;
    void *node;
    void *widget;

    /* Switch to the start screen, install the profile-select button callback on
     * button-kind widgets of the view's menu-node list, make this view active and
     * refresh the HUD unit icons.  NOTE (same execution): the menu-node walk is
     * shared with user_credits_slot_08, user_rewards_slideshow_slot_08,
     * user_units_tab_slot_08 and user_score_tab_slot_08; only the callback
     * installed and the trailing HUD refresh differ. */
    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT)) {
        entryOffset = 0;
        do {
            node = M2C_FIELD((M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST) + entryOffset), void **, MENU_LIST_ENTRIES);
            widget = M2C_FIELD(node, void **, WIDGET_PTR);
            if (widget != NULL) {
                widgetId = M2C_FIELD(widget, u16 *, WIDGET_ID);
            } else {
                widgetId = WIDGET_ID_NONE;
            }
            if (widgetId != WIDGET_ID_NONE) {
                if (widget != NULL) {
                    widgetKind = (u32)(M2C_FIELD(widget, u8 *, 0) << 24) >> WIDGET_KIND_SHIFT;
                } else {
                    widgetKind = WIDGET_KIND_NONE;
                }
                if (widgetKind == WIDGET_KIND_BUTTON) {
                    M2C_FIELD(node, M2C_UNK **, NODE_CALLBACK) = &user_start_screen_button_handler;
                }
            }
            index += 1;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
    }
    ((void (*)(void *))ui_manager_set_active_widget)(view);
    hud_set_icon_index(get_hud_context(), 0);
    get_hud_context();
    hud_refresh_unit_icons();
}

/* Likely name: DestroyIfReady
 * Calls virtual method 4 of the child object at +88 and destroys the owner through user_achievements_top_screen_slot_04 when it reports ready.
 */
s32 user_start_screen_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    void *childNode;
    void **vtable;
    MenuNodeIdleCheck method;

    /* Readiness gate (vtable slot 04) for the start screen: ask its cached child
     * menu node (at USER_START_SCREEN_CHILD) through vtable slot 4 whether it is
     * ready, deferring to the shared top-screen readiness walk only when it
     * reports ready; otherwise return 0.
     * NOTE (same execution): user_legal_slot_04, user_language_select_slot_04,
     * user_logo_hb_slot_04 and user_logo_wb_slot_04 run the same gate over a
     * different cached child field. */
    childNode = M2C_FIELD(screen, void **, USER_START_SCREEN_CHILD);
    vtable = M2C_FIELD(childNode, void **, USER_SCREEN_SLOT_VTABLE);
    method = M2C_FIELD(vtable, MenuNodeIdleCheck *, USER_SCREEN_READY_OFF);
    if (method(childNode) != 0) {
        return user_achievements_top_screen_slot_04(screen);
    }
    return 0;
}

/* Enable or disable the start-screen node: on enable, make it the active widget,
 * clear its menu row and arm a 1500-frame refresh timer; on disable, release that
 * timer and set the node's disabled flag.  Always returns 1.
 * NOTE (same execution): user_legal_slot_12, user_logo_hb_slot_12 and
 * user_logo_wb_slot_12 arm the same +60 timer and set the same +11 disabled flag;
 * their setup, callback and delay differ, and no whole-function twin is byte-identical. */
s32 user_start_screen_slot_12(void *node, s32 enable) {
    s32 callback_entry_create(void *, void *, s32);
    s32 menu_clear_row_if_visible(s32, s32, s32);
    void ui_manager_set_active_widget(void);
    s32 timer_message_arm(void *, s32, s32, s32);
    void timer_base_release(void *);
    extern s32 g_game_state_root;
    extern s32 user_start_screen_timeout_noop;
    if (enable != 0) {
        ui_manager_set_active_widget();
        menu_clear_row_if_visible(g_game_state_root, USER_START_SCREEN_MENU_ROW, 1);
        timer_message_arm((u8 *)node + USER_SCREEN_NODE_TIMER, USER_START_SCREEN_REFRESH_DELAY,
            callback_entry_create(&user_start_screen_timeout_noop, node, 0), 0);
    } else {
        timer_base_release((u8 *)node + USER_SCREEN_NODE_TIMER);
        M2C_FIELD(node, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

/* Timeout callback for the start screen's 1500-frame refresh timer
 * (USER_START_SCREEN_REFRESH_DELAY): intentionally does nothing, the timer's
 * only purpose is to fire after the delay.
 * SAME EXECUTION: every empty void function in the game compiles to this exact
 * body (e.g. callback_entry_nullsub, msl_init_user, boot_init_noop). */
void user_start_screen_timeout_noop(void) {
}

/* Start-screen button callback: when the widget reports an activation, read the clicked
 * item's info id (USER_TAB_INVALID_ITEM_ID when there is no info block) and, for the
 * profile-select button, open the user-profile-select screen. Returns whether the event
 * was handled. NOTE (same execution): credits_widget_cancel_handler and
 * rewards_slideshow_button_handler share this button-input / info-id / sentinel /
 * dispatch skeleton; only the id and the callee differ. */
s32 user_start_screen_button_handler(void *button, M2C_UNK event, M2C_UNK view) {
    s32 user_button_widget_handle_input(void);
    s32 get_or_create_user_profile_select_screen(M2C_UNK);
    s32 result = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        void *info = M2C_FIELD(button, void **, USER_TAB_ITEM_INFO);
        u32 id;
        if (info != NULL) {
            id = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            id = USER_TAB_INVALID_ITEM_ID;
        }
        if (id == USER_TAB_INVALID_ITEM_ID) return 0;
        if (id == USER_START_SCREEN_BTN_PROFILE_SELECT) {
            get_or_create_user_profile_select_screen(view);
            result = 1;
        }
    }
    return result;
}

/* Deleting destructor (vtable slot 01) for the start-screen item object: destroy the
 * embedded real-time timer at USER_SCREEN_NODE_TIMER (+60), run the item-object base
 * cleanup, then free the screen effect itself and return it.
 * NOTE (same execution): user_start_screen_slot_00 is this teardown without the
 * trailing effect_free; legal_screen_destroy shares the timer-destroy / base-cleanup /
 * effect_free skeleton but also tears down a second timer at +88. */
s32 user_start_screen_slot_01(s32 screen) {
    M2C_UNK effect_free(s32);
    M2C_UNK real_time_timer_slot_00(s32);
    M2C_UNK item_object_base_cleanup(s32);
    real_time_timer_slot_00(screen + USER_SCREEN_NODE_TIMER);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

/* Vtable slot 03 (child-node getter) of the start-screen item object: return the
 * cached child menu node stored at USER_START_SCREEN_CHILD (+88) that
 * user_start_screen_slot_04 probes for readiness.
 * NOTE (same execution): the other user-screen slot_03 getters (user_legal_slot_03,
 * user_logo_hb_slot_03, user_logo_wb_slot_03, user_campaign_faction_select_slot_03)
 * are the same single-load getter over their own cached child-node field; only the
 * offset differs. */
void *user_start_screen_slot_03(void *self) {
    return M2C_FIELD(self, void **, USER_START_SCREEN_CHILD);
}

/* Non-deleting destructor (vtable slot 00) of the start-screen item object: cancel
 * the embedded real-time timer at USER_SCREEN_NODE_TIMER (+60), run the item-object
 * base cleanup and return the object.
 * NOTE (same execution): user_start_screen_slot_01 is this teardown plus a trailing
 * effect_free; user_stats_screen_slot_00 is the base-cleanup tail without the timer. */
s32 user_start_screen_slot_00(s32 self) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK real_time_timer_slot_00(s32);
    real_time_timer_slot_00(self + USER_SCREEN_NODE_TIMER);
    item_object_base_cleanup(self);
    return self;
}

#pragma thumb off

/* Constructs a type-62 user-stats screen node: base-initializes the item object,
 * installs the thirteen-entry screen vtable, clears the state words, then stores
 * the active item-message object, the linked child sub-tree handle and the
 * action-dispatch handler.  No other function has the same execution: sibling
 * screen-node constructors differ in item type, vtable, child factory and handler. */
void *init_user_stats_screen_node(void *node) {
    s32 skirmish_get_selected_mission();
    s32 build_score_menu_tree(M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK data_0214de78;
    extern M2C_UNK user_stats_node_action_dispatch;
    item_object_base_init(node, USER_STATS_SCREEN_ITEM_TYPE, 1);
    M2C_FIELD(node, M2C_UNK **, USER_STATS_SCREEN_VTABLE) = &data_0214de78;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_CHILD) = 0;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_ACTIVE_OBJ) = 0;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_STATE72) = 0;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_STATE76) = 0;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_PAGE) = 0;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_STATE84) = 0;
    M2C_FIELD(node, s32 *, USER_STATS_NODE_ACTIVE_OBJ) = skirmish_get_selected_mission();
    M2C_FIELD(node, s32 *, USER_STATS_NODE_CHILD) = build_score_menu_tree(0);
    M2C_FIELD(node, M2C_UNK **, USER_STATS_NODE_HANDLER) = &user_stats_node_action_dispatch;
    return node;
}

/* Non-deleting destructor (vtable slot 00) of the user-stats screen node: run the
 * shared item-object base cleanup and return the node without freeing its effect.
 * NOTE (same execution): byte-identical to user_skirmish_score_top_screen_slot_00;
 * user_stats_screen_slot_01 runs the same cleanup plus a trailing effect_free. */
s32 user_stats_screen_slot_00(s32 screen) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return screen;
}

/* Deleting destructor for a user-stats screen node (vtable slot 01): run the base
 * item-object cleanup on this node, then free its memory. NOTE (same execution):
 * the base-cleanup-then-effect_free tail is shared with user_start_screen_slot_01,
 * which cancels its timer first; user_stats_screen_slot_00 is the matching
 * non-deleting variant (cleanup only, no effect_free). */
s32 user_stats_screen_slot_01(s32 self) {
    M2C_UNK effect_free(s32);
    item_object_base_cleanup(self);
    effect_free(self);
    return self;
}

/* Vtable slot 06 of the user stats screen: loads the "UI\\FE\\StatsScreen.bin"
 * title into a temporary TextBuffer, installs it on the item object as its text
 * effect and frees the temporary buffer.
 * NOTE (same execution): this load/install/free sequence is byte-identical to
 * user_options_slot_06 and user_campaign_briefing_slot_06; only the path differs. */
void user_stats_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_stats_screen_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_user_stats_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/* Get or create the type-62 user-stats screen node: reuse pooled item object 62,
 * or allocate one from the user-stats resource bank and initialise it. Refresh a
 * reused node's page, active object and score child, then compare/link its
 * up-to-four-deep child chain onto the parent's chain.
 * NOTE (same execution): menu_clone_node_chain in this file (and the other screen-node
 * get-or-create helpers) run the same {next, menu_tree_compare, next} chain walk;
 * only the pool type/size, initialiser and node field offsets differ. */
extern "C" void *get_or_create_user_stats_screen_node(void *parent, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3, M2C_UNK arg4) {
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_user_stats_screen_node(void *);
    s32 build_score_menu_tree(M2C_UNK);
    void user_stats_rebuild_screen(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_user_stats_resource_bank;
    extern u8 g_skirmish_session_state[];
    void *parentChild1, *parentChild2, *parentChild3, *nodeChild1, *nodeChild2, *nodeChild3, *nodeChild4, *statsNode;
    statsNode = get_item_object(USER_STATS_SCREEN_ITEM_TYPE);
    if (!statsNode) {
        statsNode = effect_alloc(88, &g_user_stats_resource_bank, 60);
        if (statsNode) statsNode = init_user_stats_screen_node(statsNode);
    } else {
        M2C_FIELD(statsNode, s32 *, USER_STATS_NODE_PAGE) = M2C_FIELD(g_skirmish_session_state, u8 *, SKIRMISH_SESSION_FLAG);
        M2C_FIELD(statsNode, s32 *, USER_STATS_NODE_ACTIVE_OBJ) = skirmish_get_selected_mission();
        M2C_FIELD(statsNode, s32 *, USER_STATS_NODE_CHILD) = build_score_menu_tree(0);
        user_stats_rebuild_screen(statsNode);
    }
    menu_tree_compare(parent, statsNode, M2C_FIELD(statsNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((UserStatsScreenNode *)statsNode)->next()) {
        if (parent) {
            parentChild1 = ((UserStatsScreenNode *)parent)->next();
            nodeChild1 = ((UserStatsScreenNode *)statsNode)->next();
            menu_tree_compare(parentChild1, nodeChild1, M2C_FIELD(nodeChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((UserStatsScreenNode *)nodeChild1)->next()) {
                if (parentChild1) {
                    parentChild2 = ((UserStatsScreenNode *)parentChild1)->next();
                    nodeChild2 = ((UserStatsScreenNode *)nodeChild1)->next();
                    menu_tree_compare(parentChild2, nodeChild2, M2C_FIELD(nodeChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((UserStatsScreenNode *)nodeChild2)->next()) {
                        if (parentChild2) {
                            parentChild3 = ((UserStatsScreenNode *)parentChild2)->next();
                            nodeChild3 = ((UserStatsScreenNode *)nodeChild2)->next();
                            menu_tree_compare(parentChild3, nodeChild3, M2C_FIELD(nodeChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((UserStatsScreenNode *)nodeChild3)->next()) {
                                if (parentChild3) {
                                    nodeChild4 = ((UserStatsScreenNode *)nodeChild3)->next();
                                    menu_tree_link_tail(nodeChild4, ((UserStatsScreenNode *)parentChild3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((UserStatsScreenNode *)nodeChild3)->next(), 0, 0);
                                }
                            }
                        } else {
                            nodeChild3 = ((UserStatsScreenNode *)nodeChild2)->next();
                            menu_tree_compare(0, nodeChild3, M2C_FIELD(nodeChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((UserStatsScreenNode *)nodeChild3)->next()) {
                                menu_tree_link_tail(((UserStatsScreenNode *)nodeChild3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    nodeChild2 = ((UserStatsScreenNode *)nodeChild1)->next();
                    menu_tree_compare(0, nodeChild2, M2C_FIELD(nodeChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((UserStatsScreenNode *)nodeChild2)->next()) {
                        nodeChild3 = ((UserStatsScreenNode *)nodeChild2)->next();
                        menu_tree_compare(0, nodeChild3, M2C_FIELD(nodeChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((UserStatsScreenNode *)nodeChild3)->next()) {
                            menu_tree_link_tail(((UserStatsScreenNode *)nodeChild3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            nodeChild1 = ((UserStatsScreenNode *)statsNode)->next();
            menu_tree_compare(0, nodeChild1, M2C_FIELD(nodeChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((UserStatsScreenNode *)nodeChild1)->next()) {
                nodeChild2 = ((UserStatsScreenNode *)nodeChild1)->next();
                menu_tree_compare(0, nodeChild2, M2C_FIELD(nodeChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((UserStatsScreenNode *)nodeChild2)->next()) {
                    nodeChild3 = ((UserStatsScreenNode *)nodeChild2)->next();
                    menu_tree_compare(0, nodeChild3, M2C_FIELD(nodeChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((UserStatsScreenNode *)nodeChild3)->next()) {
                        menu_tree_link_tail(((UserStatsScreenNode *)nodeChild3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return statsNode;
}
#pragma cplusplus off
