/* 15 functions from 0x020DEC40 to 0x020DFA34 (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"
/* Shared menu-node state bitfield kept at MENU_NODE_STATE_FLAGS (+28) of item
 * objects: b0 is the busy flag (cleared on teardown) and b5 the dirty flag
 * (set to request a tree refresh). Identical layout to struct Flags elsewhere. */
struct FlagDF {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
};
#pragma cplusplus on
/* Vtable of the world-view sub-screens: m12(0) is the teardown-veto gate used
 * before clearing a child's menu-node flags. */
class VtblDF {
public:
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
    virtual int m12(int);
};
extern "C" int world_view_top_apply_selection_dir_effect(void *);
extern "C" int gfx_widget_display_objects_register();
extern "C" int menu_tree_node_activate(int, int);

static inline int vtbl_m12(void *obj, int id) {
    return ((VtblDF *)obj)->m12(id);
}
#pragma cplusplus off

void world_view_top_screen_cleanup_handler(M2C_UNK arg0, void *arg1);

extern u8 g_selected_board_pos[3];

#pragma thumb on
void *user_world_view_top_screen_slot_00(void *self) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    void world_view_top_screen_release_menu_handles(void *);
    M2C_UNK destroy_world_view_top_screen(void);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK text_free(void *);
    extern M2C_UNK g_user_screen_slots_vtable;
    void *screen = self;
    void **widget;
    void *slot_vtable = &g_user_screen_slots_vtable;

    /* Destructor slot 00 for the world-view top screen: restore the shared slot
     * vtable, run the common teardown, release the three extra menu handles and
     * the palette/text resources, then reinstall the item-object vtable. NOTE
     * (same execution): identical teardown walk to
     * user_world_view_top_screen_slot_01, which only adds a trailing effect_free;
     * user_world_view_screen_slot_00/_01 use the same split on different fields. */
    *(void **)screen = slot_vtable;
    ((void (*)(void *))destroy_world_view_top_screen)(screen);
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_2)) {
        ref_handle_mark_release(screen + WVTS_MENU_HANDLE_2);
        M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_2) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_3)) {
        ref_handle_mark_release(screen + WVTS_MENU_HANDLE_3);
        M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_3) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_4)) {
        ref_handle_mark_release(screen + WVTS_MENU_HANDLE_4);
        M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_4) = 0;
    }
    world_view_top_screen_release_menu_handles(screen);
    if (M2C_FIELD(screen, s32 *, WVTS_PALETTE_A_FLAG)) {
        palette_cycle_release(screen + WVTS_PALETTE_A);
        palette_ref_set(screen + WVTS_PALETTE_A, 0);
    }
    widget = M2C_FIELD(screen, void ***, WVTS_WIDGET_A);
    if (widget) {
        if (widget) {
            void (**widget_vtable)(void *) = (void (**)(void *))*widget;
            void (*destroy_cb)(void *) = widget_vtable[1];
            destroy_cb(widget);
        }
        M2C_FIELD(screen, void ***, WVTS_WIDGET_A) = NULL;
    }
    palette_ref_drop(screen + WVTS_PALETTE_B);
    text_free(screen + WVTS_TEXT);
    palette_ref_drop(screen + WVTS_PALETTE_A);
    item_object_base_cleanup(screen);
    return screen;
}

/* Destructor slot 01 for the world-view top screen: restore the shared slot
 * vtable, run the common teardown, release the three extra menu handles and the
 * palette/text resources, then free the screen object itself.
 * NOTE (same execution): user_world_view_top_screen_slot_00 runs this exact
 * teardown without the trailing effect_free; user_world_view_screen_slot_00/_01
 * use the same slot-00/slot-01 split on a different field set. */
void *user_world_view_top_screen_slot_01(void *self) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    void world_view_top_screen_release_menu_handles(void *);
    M2C_UNK destroy_world_view_top_screen(void);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK text_free(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK g_user_screen_slots_vtable;
    void *screen = self;
    void **widget;
    void *slot_vtable = &g_user_screen_slots_vtable;

    *(void **)screen = slot_vtable;
    ((void (*)(void *))destroy_world_view_top_screen)(screen);
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_2)) {
        ref_handle_mark_release(screen + WVTS_MENU_HANDLE_2);
        M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_2) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_3)) {
        ref_handle_mark_release(screen + WVTS_MENU_HANDLE_3);
        M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_3) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_4)) {
        ref_handle_mark_release(screen + WVTS_MENU_HANDLE_4);
        M2C_FIELD(screen, s32 *, WVTS_MENU_HANDLE_4) = 0;
    }
    world_view_top_screen_release_menu_handles(screen);
    if (M2C_FIELD(screen, s32 *, WVTS_PALETTE_A_FLAG)) {
        palette_cycle_release(screen + WVTS_PALETTE_A);
        palette_ref_set(screen + WVTS_PALETTE_A, 0);
    }
    widget = M2C_FIELD(screen, void ***, WVTS_WIDGET_A);
    if (widget) {
        if (widget) {
            void (**widget_vtable)(void *) = (void (**)(void *))*widget;
            void (*destroy_cb)(void *) = widget_vtable[1];
            destroy_cb(widget);
        }
        M2C_FIELD(screen, void ***, WVTS_WIDGET_A) = NULL;
    }
    palette_ref_drop(screen + WVTS_PALETTE_B);
    text_free(screen + WVTS_TEXT);
    palette_ref_drop(screen + WVTS_PALETTE_A);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma cplusplus on
extern "C" void *get_or_create_world_view_top_screen(void *parent) {
    /* Get or create the world-view top screen cached at g_ui_state+116:
     * allocate and set it up with init_world_view_top_screen when absent,
     * otherwise refresh it with refresh_world_view_top_screen, then compare
     * its m3()/next() child chain with parent's down to four levels, emitting
     * menu-tree comparisons. Same execution as get_or_create_item10_screen,
     * get_or_create_multiplayer_menu_screen, get_or_create_item19_screen,
     * get_or_create_slot_72_screen, get_or_create_slot_64_screen, get_or_create_units_tab_screen, get_or_create_score_tab_screen and
     * get_or_create_single_player_menu_screen; only the cached slot, effect type and initializer differ. */
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_world_view_top_screen(void *);
    void refresh_world_view_top_screen(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    void *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *screen;
    extern M2C_UNK data_0214f254;
    extern M2C_UNK g_ui_state;
    screen = M2C_FIELD(&g_ui_state, void **, 116);
    if (!screen) {
        screen = effect_alloc(372, &data_0214f254, 182);
        if (screen)
            screen = init_world_view_top_screen(screen);
    } else {
        refresh_world_view_top_screen(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
    if (((TreeNode *)screen)->next()) {
        if (parent) {
            src_child = ((TreeNode *)parent)->next();
            child = ((TreeNode *)screen)->next();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
            if (((TreeNode *)child)->next()) {
                if (src_child) {
                    src_grandchild = ((TreeNode *)src_child)->next();
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                    if (((TreeNode *)grandchild)->next()) {
                        if (src_grandchild) {
                            src_leaf = ((TreeNode *)src_grandchild)->next();
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                            if (((TreeNode *)leaf)->next()) {
                                if (src_leaf) {
                                    leaf_child = ((TreeNode *)leaf)->next();
                                    menu_tree_link_tail(leaf_child, ((TreeNode *)src_leaf)->next(), 1);
                                } else {
                                    menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 1);
                                }
                            }
                        } else {
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                            if (((TreeNode *)leaf)->next())
                                menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 1);
                        }
                    }
                } else {
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                    if (((TreeNode *)grandchild)->next()) {
                        leaf = ((TreeNode *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                        if (((TreeNode *)leaf)->next())
                            menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 1);
                    }
                }
            }
        } else {
            child = ((TreeNode *)screen)->next();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
            if (((TreeNode *)child)->next()) {
                grandchild = ((TreeNode *)child)->next();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                if (((TreeNode *)grandchild)->next()) {
                    leaf = ((TreeNode *)grandchild)->next();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 1);
                    if (((TreeNode *)leaf)->next())
                        menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 1);
                }
            }
        }
    }
    return screen;
}
/* Refresh the world-view top screen: lazily (re)create its two header widgets and
 * re-attach the cached sub-screens (slots 76/72/64/108 plus either the objectives
 * or the score tab) into the top screen's child pointers, clearing each child's
 * transient flags. The get-or-create + flag-reset block is the same execution for
 * every slot (and matches the reset in world_view_top_screen_close_handler); the create counterpart
 * get_or_create_world_view_top_screen has the same execution as the other
 * get_or_create_*_screen handlers listed above it. */
extern "C" void refresh_world_view_top_screen(void *screen) {
    void *register_event_listener(s32, void *, void *, void *, s32);
    void get_or_create_slot_76_screen(s32);
    void get_or_create_slot_72_screen(s32);
    void get_or_create_slot_64_screen(s32);
    void get_or_create_units_tab_screen(s32);
    void get_or_create_objectives_tab_screen(s32);
    void get_or_create_score_tab_screen(s32);
    extern M2C_UNK data_0214f254;
    extern M2C_UNK g_ui_state;
    extern M2C_UNK world_view_top_screen_event_handler;
    int ui_widget_set_state(int, int);
    int get_query_state();
    void *child;
    struct FlagDF *flags;
    if (!M2C_FIELD(screen, void **, 120))
        M2C_FIELD(screen, void **, 120) = register_event_listener(57, &world_view_top_screen_event_handler, screen, &data_0214f254, 216);
    if (!M2C_FIELD(screen, void **, 124))
        M2C_FIELD(screen, void **, 124) = register_event_listener(63, &world_view_top_screen_event_handler, screen, &data_0214f254, 227);
    ui_widget_set_state((int)screen, 2);
    if (!M2C_FIELD(&g_ui_state, void **, 76))
        get_or_create_slot_76_screen(0);
    child = M2C_FIELD(&g_ui_state, void **, 76);
    M2C_FIELD(screen, void **, 64) = child;
    flags = M2C_FIELD(child, struct FlagDF **, 28);
    if (flags != NULL) {
        if (flags->b0 != 0 && ((VtblDF *)child)->m12(0) == 0)
            goto skip0;
        M2C_FIELD(child, struct FlagDF **, 28)->b0 = 0;
        M2C_FIELD(child, struct FlagDF **, 28)->b5 = 1;
    }
    M2C_FIELD(child, u8 *, 9) = 0;
    M2C_FIELD(child, u8 *, 10) = 0;
skip0:;
    if (!M2C_FIELD(&g_ui_state, void **, 72))
        get_or_create_slot_72_screen(0);
    child = M2C_FIELD(&g_ui_state, void **, 72);
    M2C_FIELD(screen, void **, 88) = child;
    flags = M2C_FIELD(child, struct FlagDF **, 28);
    if (flags != NULL) {
        if (flags->b0 != 0 && ((VtblDF *)child)->m12(0) == 0)
            goto skip1;
        M2C_FIELD(child, struct FlagDF **, 28)->b0 = 0;
        M2C_FIELD(child, struct FlagDF **, 28)->b5 = 1;
    }
    M2C_FIELD(child, u8 *, 9) = 0;
    M2C_FIELD(child, u8 *, 10) = 0;
skip1:;
    if (!M2C_FIELD(&g_ui_state, void **, 64))
        get_or_create_slot_64_screen(0);
    child = M2C_FIELD(&g_ui_state, void **, 64);
    M2C_FIELD(screen, void **, 96) = child;
    flags = M2C_FIELD(child, struct FlagDF **, 28);
    if (flags != NULL) {
        if (flags->b0 != 0 && ((VtblDF *)child)->m12(0) == 0)
            goto skip2;
        M2C_FIELD(child, struct FlagDF **, 28)->b0 = 0;
        M2C_FIELD(child, struct FlagDF **, 28)->b5 = 1;
    }
    M2C_FIELD(child, u8 *, 9) = 0;
    M2C_FIELD(child, u8 *, 10) = 0;
skip2:;
    if (!M2C_FIELD(&g_ui_state, void **, 108))
        get_or_create_units_tab_screen(0);
    child = M2C_FIELD(&g_ui_state, void **, 108);
    M2C_FIELD(screen, void **, 80) = child;
    flags = M2C_FIELD(child, struct FlagDF **, 28);
    if (flags != NULL) {
        if (flags->b0 != 0 && ((VtblDF *)child)->m12(0) == 0)
            goto skip3;
        M2C_FIELD(child, struct FlagDF **, 28)->b0 = 0;
        M2C_FIELD(child, struct FlagDF **, 28)->b5 = 1;
    }
    M2C_FIELD(child, u8 *, 9) = 0;
    M2C_FIELD(child, u8 *, 10) = 0;
skip3:;
    if (M2C_FIELD((void *)get_query_state(), void **, 116) == NULL) {
        if (!M2C_FIELD(&g_ui_state, void **, 80))
            get_or_create_objectives_tab_screen(0);
        child = M2C_FIELD(&g_ui_state, void **, 80);
        M2C_FIELD(screen, void **, 72) = child;
        flags = M2C_FIELD(child, struct FlagDF **, 28);
        if (flags != NULL) {
            if (flags->b0 != 0 && ((VtblDF *)child)->m12(0) == 0)
                goto skip4;
            M2C_FIELD(child, struct FlagDF **, 28)->b0 = 0;
            M2C_FIELD(child, struct FlagDF **, 28)->b5 = 1;
        }
        M2C_FIELD(child, u8 *, 9) = 0;
        M2C_FIELD(child, u8 *, 10) = 0;
    skip4:;
    } else {
        if (!M2C_FIELD(&g_ui_state, void **, 104))
            get_or_create_score_tab_screen(0);
        child = M2C_FIELD(&g_ui_state, void **, 104);
        M2C_FIELD(screen, void **, 72) = child;
        flags = M2C_FIELD(child, struct FlagDF **, 28);
        if (flags != NULL) {
            if (flags->b0 != 0 && ((VtblDF *)child)->m12(0) == 0)
                goto skip5;
            M2C_FIELD(child, struct FlagDF **, 28)->b0 = 0;
            M2C_FIELD(child, struct FlagDF **, 28)->b5 = 1;
        }
        M2C_FIELD(child, u8 *, 9) = 0;
        M2C_FIELD(child, u8 *, 10) = 0;
    skip5:;
    }
    return;
}
#pragma cplusplus off
#pragma thumb on
/* Dispatches a world-view top-screen event by its kind at MENU_EVT_KIND_OFFSET:
 * records a direction-effect result, ignores the empty listener, closes/resets
 * the screen, sets the widget state or activates a menu-tree node, or releases
 * the cached menu handles.
 * NOTE (same execution): the switch-on-kind shape is shared with
 * selection_watcher_event_handler, hud_context_event_handler and
 * scripting_macros_menu_event_handler; their kinds and callees differ. */
void world_view_top_screen_event_handler(M2C_UNK screen, void *event) {
    void world_view_top_screen_cleanup_handler(M2C_UNK, void *);
    void world_view_top_screen_close_handler(M2C_UNK, void *);
    void world_view_top_screen_activate_handler(M2C_UNK, void *);
    void world_view_top_screen_noop_listener(M2C_UNK, void *);
    void user_world_view_record_dir_effect_result(M2C_UNK, void *);
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case WVTS_EVT_RECORD_DIR_EFFECT:
        user_world_view_record_dir_effect_result(screen, event);
        return;
    case WVTS_EVT_NOOP_LISTENER:
        world_view_top_screen_noop_listener(screen, event);
        return;
    case WVTS_EVT_CLOSE:
        world_view_top_screen_close_handler(screen, event);
        return;
    case WVTS_EVT_ACTIVATE:
        world_view_top_screen_activate_handler(screen, event);
        return;
    case WVTS_EVT_CLEANUP:
        world_view_top_screen_cleanup_handler(screen, event);
        return;
    }
}

void world_view_top_screen_release_menu_handles(void *screen) {
    M2C_UNK ref_handle_mark_release_value();
    /* World-view top-screen cleanup helper: mark the two cached event-listener
     * handles (WORLD_VIEW_EVENT_LISTENER_1/2) for release and clear their slots.
     * NOTE (same execution): byte-identical gate shape to
     * create_units_objective_release_listeners and release_cached_event_listeners,
     * only the field offsets differ. */
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_1) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_1) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_2) != 0) {
        ref_handle_mark_release_value();
        M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_2) = 0;
    }
}

/* Cleanup callback for the world-view top screen: when the menu event carries no
 * queried entity (WORLD_VIEW_EVT_QUERY_POS == 0), release the screen's cached
 * event-listener handles. NOTE (same execution): this load-test-call guard is
 * shared verbatim with world_view_selection_cleanup_handler; only the release
 * callee differs. */
void world_view_top_screen_cleanup_handler(M2C_UNK screen, void *event) {
    void world_view_top_screen_release_menu_handles(void *);

    if (M2C_FIELD(event, s32 *, WORLD_VIEW_EVT_QUERY_POS) == 0) {
        world_view_top_screen_release_menu_handles(screen);
    }
}

#pragma cplusplus on
extern "C" void destroy_world_view_top_screen(void *);
#pragma cplusplus on
extern "C" void world_view_top_screen_close_handler(M2C_UNK screen, void *event) {
    struct FlagDF *state_flags;

    /* On a RESET subcode, clear the shared menu-node busy/dirty flags unless the
     * screen's m12(0) gate vetoes, clear its +9/+10 state bytes, then destroy the
     * cached world-view top screen.  NOTE (same execution): the flag-reset tail is
     * shared verbatim with world_view_refresh_item_widgets and the
     * user_skirmish_setup_top_screen slot_00/_01 destructors; only the event gate
     * and the cleanup that follow differ. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == WORLD_VIEW_OBJECTIVES_RESET) {
        state_flags = M2C_FIELD(screen, struct FlagDF **, MENU_NODE_STATE_FLAGS);
        if (state_flags != NULL) {
            if (state_flags->b0 && ((VtblDF *)screen)->m12(0) == 0)
                goto after;
            M2C_FIELD(screen, struct FlagDF **, MENU_NODE_STATE_FLAGS)->b0 = 0;
            M2C_FIELD(screen, struct FlagDF **, MENU_NODE_STATE_FLAGS)->b5 = 1;
        }
        M2C_FIELD(screen, s8 *, MENU_NODE_STATE_A) = 0;
        M2C_FIELD(screen, s8 *, MENU_NODE_STATE_B) = 0;
    after:
        destroy_world_view_top_screen((void *)screen);
    }
}
#pragma cplusplus off
void world_view_top_screen_activate_handler(M2C_UNK screen, void *event) {
    M2C_UNK world_view_top_apply_selection_dir_effect();
    M2C_UNK ui_widget_set_state(M2C_UNK, M2C_UNK);
    M2C_UNK menu_tree_node_activate(M2C_UNK, M2C_UNK);
    s32 subcode;

    /* Handle a WVTS_EVT_ACTIVATE event by its +24 subcode: SET_STATE puts the
     * top-screen widget straight into ACTIVE state, APPLY_ACTION reapplies the
     * board selection's direction effect and then activates the top-screen menu
     * node. NOTE (same execution): no byte-identical whole-function twin;
     * user_army_squad_window_event_handler and script_info_menu_event_handler share only the shape. */
    subcode = M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE);
    switch (subcode) { /* irregular */
    case WVTS_ACTIVATE_SUBCODE_SET_STATE:
        ui_widget_set_state(screen, MENU_NODE_STATE_VAL_ACTIVE);
        return;
    case WVTS_ACTIVATE_SUBCODE_APPLY_ACTION:
        world_view_top_apply_selection_dir_effect();
        menu_tree_node_activate(screen, 1);
        return;
    }
}

s32 user_world_view_top_screen_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    /* Vtable slot 04 of the world-view top screen: veto with 0 until both cached
     * widgets (WVTS_WIDGET_A and WVTS_WIDGET_B) are installed, then forward to the
     * shared achievements-screen slot-04 readiness gate.
     * NOTE (same execution): no byte-identical whole-function twin; the gate-then-
     * forward shape is shared with user_profile_card_slot_04,
     * user_customize_army_slot_04 and user_logo_hb_slot_04 (different fields). */
    if ((M2C_FIELD(screen, s32 *, WVTS_WIDGET_A) == 0) ||
        (M2C_FIELD(screen, s32 *, WVTS_WIDGET_B) == 0)) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(screen);
}

#pragma thumb on
/* Free every resource cached by a world-view top screen before it is destroyed:
 * two refcounted palette handles, three widgets with virtual destructors, six
 * effects (and their paired slot pointers), two menu rows and the text buffer.
 * Called by the screen's destructor slots and by world_view_top_screen_close_handler.
 * NOTE (same execution): no other function frees this exact set of fields. */
void destroy_world_view_top_screen(void *screen) {
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_ref_release(void *);
    M2C_UNK menu_clear_row_if_visible(void *, M2C_UNK, M2C_UNK);
    M2C_UNK preset_gfx_widget_set(void);
    M2C_UNK effect_free(void *);
    M2C_UNK text_clear(void *);
    extern void *g_game_state_root;
    void **widget;

    if (M2C_FIELD(screen, s32 *, WVTS_PALETTE_A_FLAG)) {
        palette_ref_release(screen + WVTS_PALETTE_A);
        palette_ref_set(screen + WVTS_PALETTE_A, 0);
    }
    if (M2C_FIELD(screen, s32 *, WVTS_PALETTE_B_FLAG)) {
        palette_ref_release(screen + WVTS_PALETTE_B);
        palette_ref_set(screen + WVTS_PALETTE_B, 0);
    }
    widget = M2C_FIELD(screen, void ***, WVTS_WIDGET_A);
    if (widget) {
        if (widget)
            (*(void (**)(void *))((u8 *)*widget + 4))(widget);
        M2C_FIELD(screen, void ***, WVTS_WIDGET_A) = 0;
    }
    widget = M2C_FIELD(screen, void ***, WVTS_WIDGET_B);
    if (widget) {
        if (widget)
            (*(void (**)(void *))((u8 *)*widget + 4))(widget);
        M2C_FIELD(screen, void ***, WVTS_WIDGET_B) = 0;
        preset_gfx_widget_set();
    }
    widget = M2C_FIELD(screen, void ***, WVTS_WIDGET_C);
    if (widget) {
        if (widget)
            (*(void (**)(void *))((u8 *)*widget + 4))(widget);
        M2C_FIELD(screen, void ***, WVTS_WIDGET_C) = 0;
    }
    if (M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST)) {
        effect_free(M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST));
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST) = 0;
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST - WVTS_EFFECT_SLOT_OFFSET) = 0;
    }
    if (M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + WVTS_EFFECT_STRIDE)) {
        effect_free(M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + WVTS_EFFECT_STRIDE));
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + WVTS_EFFECT_STRIDE) = 0;
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + WVTS_EFFECT_STRIDE - WVTS_EFFECT_SLOT_OFFSET) = 0;
    }
    if (M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 2 * WVTS_EFFECT_STRIDE)) {
        effect_free(M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 2 * WVTS_EFFECT_STRIDE));
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 2 * WVTS_EFFECT_STRIDE) = 0;
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 2 * WVTS_EFFECT_STRIDE - WVTS_EFFECT_SLOT_OFFSET) = 0;
    }
    if (M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 3 * WVTS_EFFECT_STRIDE)) {
        effect_free(M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 3 * WVTS_EFFECT_STRIDE));
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 3 * WVTS_EFFECT_STRIDE) = 0;
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 3 * WVTS_EFFECT_STRIDE - WVTS_EFFECT_SLOT_OFFSET) = 0;
    }
    if (M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 4 * WVTS_EFFECT_STRIDE)) {
        effect_free(M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 4 * WVTS_EFFECT_STRIDE));
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 4 * WVTS_EFFECT_STRIDE) = 0;
        M2C_FIELD(screen, void **, WVTS_EFFECT_FIRST + 4 * WVTS_EFFECT_STRIDE - WVTS_EFFECT_SLOT_OFFSET) = 0;
    }
    if (M2C_FIELD(screen, void **, WVTS_EFFECT_LAST)) {
        effect_free(M2C_FIELD(screen, void **, WVTS_EFFECT_LAST));
        M2C_FIELD(screen, void **, WVTS_EFFECT_LAST) = 0;
        M2C_FIELD(screen, void **, WVTS_EFFECT_LAST - WVTS_EFFECT_SLOT_OFFSET) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_ROW_A_FLAG)) {
        menu_clear_row_if_visible(g_game_state_root, WVTS_MENU_ROW_A, 1);
        M2C_FIELD(screen, s32 *, WVTS_MENU_ROW_A_FLAG) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WVTS_MENU_ROW_B_FLAG)) {
        menu_clear_row_if_visible(g_game_state_root, WVTS_MENU_ROW_B, 1);
        M2C_FIELD(screen, s32 *, WVTS_MENU_ROW_B_FLAG) = 0;
    }
    text_clear(screen + WVTS_TEXT);
}
