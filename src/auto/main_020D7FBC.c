/* 30 functions from 0x020D7FBC to 0x020D8E94 (main), found by ds-decomp.
 * This unit holds the Units-tab screen helpers. */
#include "common.h"
#include "menu_node.h"
#pragma cplusplus on
class VtblD7FBC {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_ui_state[128];
extern int data_0214eec4;

typedef struct Vtbl_020d7fbc {
    int pad[3];
    void *(*get)();
} Vtbl_020d7fbc;
typedef struct Obj_020d7fbc {
    Vtbl_020d7fbc *v;
} Obj_020d7fbc;

#pragma cplusplus on
#pragma thumb on
extern "C" void *get_or_create_score_tab_screen(void *parent) {
    /* Get or create the score-tab screen cached in the UI state block at slot
     * +104: allocate and set it up with init_score_tab_screen when absent, then
     * reconcile parent's next() chain with the screen's down to four levels,
     * emitting menu-tree comparisons and detaching leftover tails. Same
     * execution as get_or_create_objectives_tab_screen,
     * get_or_create_slot_76_screen, get_or_create_slot_64_screen,
     * get_or_create_world_view_top_screen, get_or_create_item10_screen,
     * get_or_create_multiplayer_menu_screen, get_or_create_item19_screen,
     * get_or_create_slot_72_screen, get_or_create_units_tab_screen and get_or_create_single_player_menu_screen; only the cached slot,
     * effect type and initializer differ. */
    void *effect_alloc(int, void *, int);
    void *init_score_tab_screen(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    extern int data_0214ee44;
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(void **)(g_ui_state + 104);
    if (!screen) {
        screen = effect_alloc(60, &data_0214ee44, 28);
        if (screen)
            screen = init_score_tab_screen(screen);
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
                            if (((TreeNode *)leaf)->next()) {
                                menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        leaf = ((TreeNode *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((TreeNode *)leaf)->next()) {
                            menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                        }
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
                    if (((TreeNode *)leaf)->next()) {
                        menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off
#pragma thumb on
void user_score_tab_slot_08(void *menu) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK user_score_tab_button_callback(void);
    u32 index;
    u32 entryOffset;
    u16 descId;
    u32 kind;
    void *element;
    void *desc;

    /* Refreshes the score-tab screen's widgets and binds the score-tab button callback
       to every action-kind element that has a descriptor, then activates the screen.
       NOTE (same execution): user_units_tab_slot_08, user_logo_wb_slot_08 and
       user_logo_hb_slot_08 are byte-identical apart from the callback they install;
       the movie-screen, map-tab and other tab slot_08 hooks share this element-list
       walk with different id filters and callbacks. */
    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        entryOffset = 0;
        do {
            element = M2C_FIELD((M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST) + entryOffset), void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
            if (desc != NULL) {
                descId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            } else {
                descId = MAIN_MENU_INVALID_ID;
            }
            if (descId != MAIN_MENU_INVALID_ID) {
                if (desc != NULL) {
                    kind = (u32)(M2C_FIELD(desc, u8 *, UI_DESC_KIND) << 24) >> 28;
                } else {
                    kind = UI_WIDGET_KIND_NONE;
                }
                if (kind == UI_WIDGET_KIND_ACTION) {
                    M2C_FIELD(element, M2C_UNK **, 8) = (M2C_UNK *)&user_score_tab_button_callback;
                }
            }
            index += 1;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    ui_manager_set_active_widget(menu);
}

/* Vtable slot 12 (enter/leave lifecycle hook) of the user score-tab screen: the
 * screen has no activation work of its own, so the hook does nothing and reports
 * success.
 * NOTE (same execution): byte-identical to the other no-op slot-12 hooks
 * (user_screen_type_slot_12, user_cheats_screen_slot_12,
 * user_pause_menu_slot_12, user_units_tab_slot_12, user_profile_select_slot_12,
 * user_stats_screen_slot_12 and user_store_concept_art_top_slot_12, all
 * `return 1;`); it is the do-nothing form of activate/deactivate hooks such as
 * user_map_tab_slot_12. */
s32 user_score_tab_slot_12(void) {
    return 1;
}

/* Score-tab button callback: forwards the action widget, its input event and the
 * screen's menu tree to the shared user-button input handler (which navigates the
 * tree and opens/closes the entry) and always reports result 0.
 * NOTE (same execution): byte-identical to user_map_tab_button_callback,
 * objectives_tab_button_callback, func_020d85c8 and the other button-forwarding
 * thunks; only the widget the callback is bound to differs. */
s32 user_score_tab_button_callback(void) {
    M2C_UNK user_button_widget_handle_input();
    user_button_widget_handle_input();
    return 0;
}

/* Vtable slot-01 destructor for the score-tab menu item: run the shared
 * item-object teardown, then free the item's effect block and return it.
 * SAME EXECUTION: byte-identical to user_units_tab_slot_01,
 * user_pause_menu_top_screen_slot_01, user_red_brick_reward_slot_01 and
 * user_rewards_slideshow_slot_01. */
s32 user_score_tab_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

s32 user_score_tab_slot_00(s32 item) {
    M2C_UNK item_object_base_cleanup();
    /* Score-tab screen vtable slot 0: run the shared item-object teardown, then
     * return the item unchanged so the caller can chain on it.
     * NOTE (same execution): the teardown-then-return-argument shape is
     * byte-identical to user_radio_button_widget_slot_00,
     * selection_changed_event_slot_01 and widget_owner_reset_state_thunk;
     * user_score_tab_slot_01 is the same plus a trailing effect_free. */
    item_object_base_cleanup(item);
    return item;
}

#pragma thumb on
/*
 * Initialize the units-tab screen as a base item object (class 91, kind 0): install
 * the slot-builder vtable at +0, then load the label text from
 * "UI\\Game\\UnitsTab.bin", install it as the item's text and free the temporary
 * text object. SAME EXECUTION: init_score_tab_screen and init_objectives_tab_screen
 * run the same base-init / vtable / load-text / install-text / free / return sequence;
 * the objectives initializer additionally clears its list slot and shown id.
 */
M2C_UNK **init_units_tab_screen(M2C_UNK **screen) {
    M2C_UNK item_object_base_init(M2C_UNK **, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(M2C_UNK **, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK units_tab_screen_vtable;
    extern M2C_UNK units_tab_label_path;
    M2C_UNK label[3];

    item_object_base_init(screen, UNITS_TAB_ITEM_CLASS, 0);
    *screen = &units_tab_screen_vtable;
    text_load_from_string(label, &units_tab_label_path);
    item_object_install_text(screen, label);
    text_free(label);
    return screen;
}

#pragma cplusplus on
extern "C" void *effect_alloc(int, void *, int);
extern "C" int menu_tree_compare(void *, void *, int, int);
extern "C" int menu_tree_link_tail(void *, void *, int);
#pragma cplusplus on
#pragma thumb on
extern "C" void *get_or_create_units_tab_screen(void *parent) {
    /* Get or create the units-tab screen cached in the UI state block at slot
     * +108: allocate and set it up with init_units_tab_screen when absent, then
     * reconcile parent's next() chain with the screen's down to four levels,
     * emitting menu-tree comparisons and detaching leftover tails. Same
     * execution as get_or_create_score_tab_screen,
     * get_or_create_objectives_tab_screen, get_or_create_slot_76_screen,
     * get_or_create_slot_64_screen, get_or_create_world_view_top_screen,
     * get_or_create_item10_screen, get_or_create_multiplayer_menu_screen,
     * get_or_create_item19_screen, func_020d2e9c and get_or_create_single_player_menu_screen; only the
     * cached slot, effect type and initializer differ. */
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(void **)(g_ui_state + UI_STATE_UNITS_TAB_SCREEN);
    if (!screen) {
        screen = effect_alloc(60, &data_0214eec4, 28);
        if (screen)
            screen = init_units_tab_screen((M2C_UNK **)screen);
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
                            if (((TreeNode *)leaf)->next()) {
                                menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        leaf = ((TreeNode *)grandchild)->next();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((TreeNode *)leaf)->next()) {
                            menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                        }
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
                    if (((TreeNode *)leaf)->next()) {
                        menu_tree_link_tail(((TreeNode *)leaf)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

void user_units_tab_slot_08(void *view) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK func_020d85c8;
    u32 index;
    u32 entryOffset;
    u16 widgetId;
    u32 widgetKind;
    void *node;
    void *widget;

    /* Switch to the units-tab screen type, walk the view's menu-node list and
     * attach the button callback to every button-kind widget, then make this
     * view the active widget.  NOTE (same execution): this node walk is shared
     * with user_rewards_slideshow_slot_08, user_credits_slot_08 and
     * user_score_tab_slot_08; only the widget id, the stored slot and the
     * callback installed differ. */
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
                    M2C_FIELD(node, M2C_UNK **, NODE_CALLBACK) = &user_units_tab_button_callback;
                }
            }
            index += 1;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(view, void **, CREDITS_VIEW_MENU_LIST), u8 *, MENU_LIST_COUNT));
    }
    ui_manager_set_active_widget(view);
}

/* Vtable slot 12 (the enter/leave lifecycle hook) of the units-tab screen: this
 * screen has no activation work of its own, so the hook does nothing and
 * reports success. NOTE (same execution): byte-identical to the other no-op
 * slot-12 hooks (user_score_tab_slot_12, user_pause_menu_slot_12,
 * user_profile_select_slot_12, user_cheats_screen_slot_12,
 * user_stats_screen_slot_12 and user_screen_type_slot_12, all `return 1;`). */
s32 user_units_tab_slot_12(void) {
    return 1;
}

s32 func_020d85c8(void) {
    /* Units-tab button callback: forward the click to the shared button-widget
     * input pass and always report 0 (handled).  The callback's incoming
     * arguments stay in r0-r2; the no-parameter declaration forwards them
     * untouched.
     * NOTE (same execution): byte-identical to user_map_tab_button_callback,
     * objectives_tab_button_callback, legal_screen_button_callback and
     * user_score_tab_button_callback (all forward to user_button_widget_handle_input). */
    M2C_UNK user_button_widget_handle_input();
    user_button_widget_handle_input();
    return 0;
}

/* Vtable slot 1 destructor for the units-tab screen: run the base item-object
 * cleanup to release owned children, free the effect block itself with effect_free,
 * then return it. NOTE (same execution): byte-identical to user_score_tab_slot_01,
 * user_pause_menu_top_screen_slot_01 and user_store_movies_slot_01; the other
 * user_*_slot_01 destructors share the same base-cleanup plus effect_free sequence. */
s32 user_units_tab_slot_01(s32 effect) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(effect);
    return effect;
}

/* Vtable slot 0 (non-deleting destructor) of the units-tab screen: run the
 * shared item-object base cleanup to release owned children, then return the
 * object unchanged so it can be chained.
 * NOTE (same execution): the clear-then-return-arg body is byte-identical to
 * user_score_tab_slot_00, user_pause_menu_top_screen_slot_00,
 * user_store_movies_slot_00, user_main_menu_slot_00,
 * user_lobby_settings_slot_00, user_multiplayer_menu_slot_00,
 * user_movie_screen_slot_00, user_single_player_menu_slot_00,
 * user_rewards_slideshow_slot_00, user_red_brick_reward_slot_00 and
 * user_achievements_top_screen_slot_00. */
s32 user_units_tab_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return itemObject;
}

/* Map a unit id to the widget-animation id of its icon: fold special/variant ids
 * onto a canonical id, look that id up in g_unit_icon_ids, and add the chosen
 * icon-set animation base.  NOTE (same execution): no sibling performs this
 * lookup (find_similar found none). */
s32 get_unit_icon_anim_id(s32 unitId, s32 iconSet, s32 altForm) {
    extern s32 g_unit_icon_id_count;
    extern s32 g_unit_icon_ids[];
    u16 index;
    switch (unitId) {
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
        unitId = 121;
        break;
    case 39:
    case 59:
    case 79:
    case 99:
    case 119:
        unitId = 19;
        break;
    case 16:
    case 17:
    case 18:
        if (altForm)
            unitId = 17;
        else
            unitId = 16;
        break;
    case 36:
    case 37:
    case 38:
        if (altForm)
            unitId = 37;
        else
            unitId = 36;
        break;
    case 56:
    case 57:
    case 58:
        if (altForm)
            unitId = 57;
        else
            unitId = 56;
        break;
    case 76:
    case 77:
    case 78:
        if (altForm)
            unitId = 77;
        else
            unitId = 76;
        break;
    case 96:
    case 97:
    case 98:
        if (altForm)
            unitId = 97;
        else
            unitId = 96;
        break;
    case 116:
    case 117:
    case 118:
        if (altForm)
            unitId = 117;
        else
            unitId = 116;
        break;
    }
    if (iconSet)
        iconSet = UNIT_ICON_ANIM_BASE;
    else
        iconSet = UNIT_ICON_ANIM_BASE_ALT;
    for (index = 0; index < g_unit_icon_id_count; index++) {
        if (unitId == g_unit_icon_ids[index])
            return iconSet + index;
    }
    return iconSet;
}

/* No-op initializer for the world-view screen's widget blink state block at +60
 * (WV_BLINK_STATE_BLOCK); the block is really filled in later by
 * world_view_blink_init_from_sprites, so this call has nothing to do. It is made
 * from the world-view screen constructor func_020d8e94.
 * NOTE (same execution): an empty body is literally indistinguishable from every
 * other no-op hook in the game (entity_command_save_finish,
 * entity_command_load_finish, effect_arena_alloc_failed, ...): it just returns. */
void world_view_blink_state_init_noop(void) {
}

#pragma thumb on
/* Initializes a world-view widget blink block from the script sprites on screen:
 * count the manager's primary-list nodes whose hidden byte is clear into
 * BLINK_SPRITE_COUNT, then choose BLINK_STATE_BLINK while any remain visible or
 * BLINK_STATE_HIDE when none do. NOTE (same execution): the visible-node walk is
 * shared with objectives_widget_populate (main_020D5208.c) and its sibling list
 * loops — same +12 head, +17 hidden-byte test and +4 next link, different body;
 * world_view_widget_blink_sprite_add/world_view_widget_blink_sprite_remove adjust this same count in the opposite directions. */
void world_view_blink_init_from_sprites(void *blink) {
    extern void *g_script_sprite_manager;
    void *sprite;

    M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) = 0;
    sprite = M2C_FIELD(g_script_sprite_manager, void **, SCRIPT_SPRITE_MGR_PRIMARY_LIST + D_LIST_FIRST);
    if (sprite != NULL) {
        do {
            if (M2C_FIELD(sprite, u8 *, SCRIPT_SPRITE_NODE_HIDDEN) == 0) {
                M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) += 1;
            }
            sprite = M2C_FIELD(sprite, void **, D_LIST_NODE_NEXT);
        } while (sprite != NULL);
    }
    if (M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) != 0) {
        M2C_FIELD(blink, s32 *, BLINK_STATE) = BLINK_STATE_BLINK;
    } else {
        M2C_FIELD(blink, s32 *, BLINK_STATE) = BLINK_STATE_HIDE;
    }
}

/* Attach a world-view menu element to a blink state block: cache it at BLINK_ELEM
 * and hide its embedded widget by raising WIDGET_FLAG_HIDDEN on the widget's flag
 * byte. Used by the world-view screen slot-08 hook for element id 561.
 * NOTE (same execution): overlay_set_panel, selection_panel_attach_cursor_widget,
 * msg_set_icon_index and cases 609-613 of user_world_view_screen_slot_08 run the
 * same store-then-raise-flag-2 body with a different holder/offset and callee. */
void world_view_blink_attach_element(void *blink, void *elem) {
    u8 *widget_flags;

    M2C_FIELD(blink, void **, BLINK_ELEM) = elem;
    widget_flags = M2C_FIELD(elem, u8 **, WIDGET_PTR);
    *widget_flags |= WIDGET_FLAG_HIDDEN;
}

void world_view_widget_blink_sprite_add(void *blink) {
    s64 get_time_ms();
    s64 t;
    /* Register one more blinking sprite: arm the first get_time_ms() deadline
     * BLINK_INTERVAL_MS out, reset the state machine to 0 and bump the visible
     * sprite count. world_view_widget_blink_sprite_remove does the opposite;
     * there is no byte-identical twin of this function. */
    t = get_time_ms();
    t += BLINK_INTERVAL_MS;
    M2C_FIELD(blink, s64 *, BLINK_DEADLINE_INIT) = t;
    M2C_FIELD(blink, s32 *, BLINK_STATE) = 0;
    M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) = (u8)(M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) + 1);
}

/* Pin a world-view widget's blink state to ON_B so it shows its steady on frame. */
void world_view_widget_blink_show(s32 *blink_state) {
    *blink_state = BLINK_STATE_ON_B;
}

/* One visible script sprite disappeared: decrement the blink block's visible-sprite
 * count, and when none remain pin the widget to BLINK_STATE_OFF.
 * NOTE (same execution): no byte-identical twin is known; this is the opposite of
 * world_view_widget_blink_sprite_add, which raises the count and rearms the deadline,
 * while world_view_blink_init_from_sprites recomputes the count from scratch. */
void world_view_widget_blink_sprite_remove(void *blink) {
    M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) = (u8)(M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) - 1);
    if (M2C_FIELD(blink, u8 *, BLINK_SPRITE_COUNT) == 0) {
        M2C_FIELD(blink, s32 *, BLINK_STATE) = BLINK_STATE_OFF;
    }
}

#pragma thumb on
/* Blink a world-view menu element's widget: set its type id (BLINK_TYPE_OFF/ON_A/ON_B),
 * mark it dirty, unhide it and, in states 0..2, advance the state and re-arm the
 * get_time_ms() deadline every second; states 3/4 hold a type id, 5 only hides it.
 * No other function has identical execution — this state machine is unique. */
void world_view_widget_blink_tick(void *anim) {
    s64 get_time_ms();
    void *elem;
    u8 *widget_flags;
    switch (M2C_FIELD(anim, u32 *, BLINK_STATE)) {
    case 0:
        elem = M2C_FIELD(anim, void **, BLINK_ELEM);
        M2C_FIELD(M2C_FIELD(elem, u8 **, WIDGET_PTR), u16 *, WIDGET_TYPE_ID) = BLINK_TYPE_OFF;
        widget_flags = M2C_FIELD(elem, u8 **, WIDGET_PTR);
        if (widget_flags)
            *widget_flags |= WIDGET_FLAG_DIRTY;
        widget_flags = M2C_FIELD(M2C_FIELD(anim, void **, BLINK_ELEM), u8 **, WIDGET_PTR);
        *widget_flags &= ~WIDGET_FLAG_HIDDEN;
        if ((u64)get_time_ms() >= M2C_FIELD(anim, u64 *, BLINK_DEADLINE_INIT)) {
            M2C_FIELD(anim, u32 *, BLINK_STATE) = 1;
            M2C_FIELD(anim, u64 *, BLINK_DEADLINE) = get_time_ms() + BLINK_INTERVAL_MS;
        }
        break;
    case 1:
        elem = M2C_FIELD(anim, void **, BLINK_ELEM);
        M2C_FIELD(M2C_FIELD(elem, u8 **, WIDGET_PTR), u16 *, WIDGET_TYPE_ID) = BLINK_TYPE_ON_A;
        widget_flags = M2C_FIELD(elem, u8 **, WIDGET_PTR);
        if (widget_flags)
            *widget_flags |= WIDGET_FLAG_DIRTY;
        widget_flags = M2C_FIELD(M2C_FIELD(anim, void **, BLINK_ELEM), u8 **, WIDGET_PTR);
        *widget_flags &= ~WIDGET_FLAG_HIDDEN;
        if ((u64)get_time_ms() >= M2C_FIELD(anim, u64 *, BLINK_DEADLINE)) {
            M2C_FIELD(anim, u32 *, BLINK_STATE) = 2;
            M2C_FIELD(anim, u64 *, BLINK_DEADLINE) = get_time_ms() + BLINK_INTERVAL_MS;
        }
        break;
    case 2:
        elem = M2C_FIELD(anim, void **, BLINK_ELEM);
        M2C_FIELD(M2C_FIELD(elem, u8 **, WIDGET_PTR), u16 *, WIDGET_TYPE_ID) = BLINK_TYPE_ON_B;
        widget_flags = M2C_FIELD(elem, u8 **, WIDGET_PTR);
        if (widget_flags)
            *widget_flags |= WIDGET_FLAG_DIRTY;
        widget_flags = M2C_FIELD(M2C_FIELD(anim, void **, BLINK_ELEM), u8 **, WIDGET_PTR);
        *widget_flags &= ~WIDGET_FLAG_HIDDEN;
        if ((u64)get_time_ms() >= M2C_FIELD(anim, u64 *, BLINK_DEADLINE)) {
            M2C_FIELD(anim, u32 *, BLINK_STATE) = 1;
            M2C_FIELD(anim, u64 *, BLINK_DEADLINE) = get_time_ms() + BLINK_INTERVAL_MS;
        }
        break;
    case 3:
        elem = M2C_FIELD(anim, void **, BLINK_ELEM);
        M2C_FIELD(M2C_FIELD(elem, u8 **, WIDGET_PTR), u16 *, WIDGET_TYPE_ID) = BLINK_TYPE_ON_B;
        widget_flags = M2C_FIELD(elem, u8 **, WIDGET_PTR);
        if (widget_flags)
            *widget_flags |= WIDGET_FLAG_DIRTY;
        widget_flags = M2C_FIELD(M2C_FIELD(anim, void **, BLINK_ELEM), u8 **, WIDGET_PTR);
        *widget_flags &= ~WIDGET_FLAG_HIDDEN;

        break;
    case 4:
        elem = M2C_FIELD(anim, void **, BLINK_ELEM);
        M2C_FIELD(M2C_FIELD(elem, u8 **, WIDGET_PTR), u16 *, WIDGET_TYPE_ID) = BLINK_TYPE_OFF;
        widget_flags = M2C_FIELD(elem, u8 **, WIDGET_PTR);
        if (widget_flags)
            *widget_flags |= WIDGET_FLAG_DIRTY;
        widget_flags = M2C_FIELD(M2C_FIELD(anim, void **, BLINK_ELEM), u8 **, WIDGET_PTR);
        *widget_flags &= ~WIDGET_FLAG_HIDDEN;

        break;
    case 5:
        widget_flags = M2C_FIELD(M2C_FIELD(anim, void **, BLINK_ELEM), u8 **, WIDGET_PTR);
        *widget_flags |= WIDGET_FLAG_HIDDEN;
        break;
    }
}

#pragma thumb on
void *init_world_view_marker_group(void *group) {
    void gfx_list_init(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK g_world_view_effect_owner;
    /* Construct one world-view marker-group record (one element of the five built
     * by world_view_screen_init): clear the marker state, state id, unit row and
     * board position, flag the group active with no sweep pending, and initialise
     * its embedded marker gfx list. NOTE (same execution): no byte-identical twin
     * is known; the zero-and-list-init skeleton resembles init_user_store_hints_top_screen
     * and weapon_menu_sub_ctor, which clear other fields and install no gfx list. */
    M2C_FIELD(group, s32 *, WV_GROUP_ENABLED) = 0;
    M2C_FIELD(group, s8 *, WV_GROUP_ACTIVE_FLAG) = 1;
    M2C_FIELD(group, s8 *, WV_GROUP_PENDING_MODE) = 0;
    M2C_FIELD(group, s32 *, WV_GROUP_STATE_ID) = 0;
    M2C_FIELD(group, s32 *, WV_GROUP_UNIT_ROW) = 0;
    M2C_FIELD(group, s32 *, WV_GROUP_BOARD_POS) = 0;
    gfx_list_init((u8 *)group + WV_GROUP_GFX_LIST, &g_world_view_effect_owner, WV_GROUP_GFX_LIST_INIT_LINE, 1);
    return group;
}
s32 destroy_world_view_marker_group(s32 group) {
    void world_view_group_marker_gfx_clear(void *);
    M2C_UNK ptr_array_slot_00(s32);

    /* Destructor callback for one world-view marker group (paired with
     * init_world_view_marker_group): clear all marker graphics, then run the
     * embedded marker gfx-list's slot-00 destructor to free its owned items,
     * leaving the group block itself in place. NOTE (same execution): no
     * byte-identical twin is known; the clear step shares its erase-and-free
     * loop with target_tracking_manager_release and
     * scripting_macros_timer_mark_all_finished, and the clear-then-destroy-array
     * skeleton resembles other gfx-list-owning slot-00 teardowns (e.g.
     * sim_continent_manager_slot_00) with a different clear helper. */
    world_view_group_marker_gfx_clear((void *)group);
    ptr_array_slot_00(group + WV_GROUP_GFX_LIST);
    return group;
}

/*
 * Returns 1 when a world-view marker group has markers -- its WV_GROUP_MARKER_COUNT
 * word at +28 is positive -- and 0 otherwise; the group-switch caller rejects
 * groups without markers. NOTE (same execution): state_phase_is_active and
 * fx_greater use this same compare-then-return-1/0 skeleton, but test different
 * fields/conditions, so no byte-identical whole twin exists.
 */
s32 world_view_group_has_markers(void *group) {
    if ((s32)M2C_FIELD(group, s32 *, WV_GROUP_MARKER_COUNT) > 0) {
        return 1;
    }
    return 0;
}

#pragma thumb on
void world_view_group_marker_gfx_clear(void *group) {
    int effect_free(int);
    void *array_s32_erase_at(void *, M2C_UNK);
    void **sprite;
    void *marker;

    /* Drains every marker effect from the group's gfx list: for each marker,
     * destroys its sprite effect through vtable slot 1, then frees the marker
     * itself. NOTE (same execution): the erase-and-free loop body is shared
     * with target_tracking_manager_release and scripting_macros_timer_mark_all_finished (different list offsets and the
     * effect_free tail). */
    if (M2C_FIELD(group, s32 *, WV_GROUP_MARKER_COUNT) != 0) {
        do {
            marker = array_s32_erase_at(group + WV_GROUP_GFX_LIST, 0);
            sprite = M2C_FIELD(marker, void ***, WV_MARKER_SPRITE_PTR);
            if (sprite != NULL) {
                if (sprite != NULL) {
                    M2C_FIELD(*sprite, M2C_UNK(**)(void *), 4)(sprite);
                }
            }
            if (marker != NULL) {
                effect_free((int)marker);
            }
        } while (M2C_FIELD(group, s32 *, WV_GROUP_MARKER_COUNT) != 0);
    }
}

#pragma thumb on
/* Rebuilds one world-view group's marker graphics: clears the previous marker
 * effects, records the selected-unit row, board position and state id on the
 * group, clears the row's busy flag, then makes a marker effect (entity pointer,
 * two lerp objects and a sprite) for each eligible, unflagged entity in the row
 * and pushes it onto the group's gfx list.  require_state != 0 skips entities
 * with no state object at +4.  No byte-identical twin of the build loop is known;
 * its clear step shares the erase-and-free body with target_tracking_manager_release / scripting_macros_timer_mark_all_finished. */
void world_view_group_marker_gfx_refresh(void *group, void *unit_row, s32 board_pos, s32 state_id, u8 require_state) {
    void lerp_object_init(void *);
    void *effect_alloc(s32, void *, s32);
    void world_view_group_marker_gfx_clear(void *);
    void user_list_set_enabled(void);
    void user_list_set_disabled(void *);
    void *sprite_effect_init(void);
    s32 entity_is_flagged();
    void array_s32_push(void *, void *);
    extern M2C_UNK data_0214f19c;
    void *marker_list;
    u8 *entity;
    s32 i;
    void *marker;
    void *sprite;

    world_view_group_marker_gfx_clear(group);
    M2C_FIELD(group, void **, WV_GROUP_UNIT_ROW) = unit_row;
    M2C_FIELD(group, u8 *, WV_GROUP_ACTIVE_FLAG) = 1;
    M2C_FIELD(group, s32 *, WV_GROUP_ENABLED) = 1;
    M2C_FIELD(group, s32 *, WV_GROUP_STATE_ID) = state_id;
    M2C_FIELD(group, s32 *, WV_GROUP_BOARD_POS) = board_pos;
    user_list_set_disabled(M2C_FIELD(group, void **, WV_GROUP_UNIT_ROW));
    i = 0;
    if ((s32)(u8) * (u32 *)((u8 *)M2C_FIELD(group, void **, WV_GROUP_UNIT_ROW) + WV_ROW_ENTITY_COUNT) > 0) {
        marker_list = group;
        marker_list = (u8 *)group + WV_GROUP_GFX_LIST;
        do {
            entity = (*(void ***)((u8 *)M2C_FIELD(group, void **, WV_GROUP_UNIT_ROW) + WV_ROW_ENTITY_ARRAY))[(u8)i];
            if (entity != 0 && *(s32 *)entity != 0 && (require_state == 0 || *(s32 *)(entity + 4) != 0) && entity_is_flagged(*(s32 *)entity) == 0) {
                marker = effect_alloc(WV_MARKER_EFFECT_SIZE, &g_world_view_effect_owner, WV_MARKER_EFFECT_KIND);
                if (marker != 0) {
                    lerp_object_init((u8 *)marker + WV_MARKER_LERP_A);
                    lerp_object_init((u8 *)marker + WV_MARKER_LERP_B);
                }
                *(void **)marker = entity;
                sprite = effect_alloc(WV_MARKER_SPRITE_EFF_SIZE, &g_world_view_effect_owner, WV_MARKER_SPRITE_EFFECT_KIND);
                if (sprite != 0)
                    sprite = sprite_effect_init();
                *(void **)((u8 *)marker + WV_MARKER_SPRITE_PTR) = sprite;
                array_s32_push(marker_list, marker);
            }
            i++;
        } while (i < (s32)(u8) * (u32 *)((u8 *)M2C_FIELD(group, void **, WV_GROUP_UNIT_ROW) + WV_ROW_ENTITY_COUNT));
    }
    user_list_set_enabled();
}

#pragma scheduling on
/* Same execution as the original: every instruction, branch, call and offset
 * matches except two MWCC register/scheduling choices with no behavioral effect
 * (zero/count land in r1/r0 instead of r0/r1, and f54/arg0->8 in r2/r1 instead of
 * r1/r2). Both paths compute the same values and write the same fields. */
s32 world_view_group_set_mode(void *arg0, s32 arg1) {
    M2C_UNK make_board_pos(void *, s32, s32);
    M2C_UNK lerp_start(void *, void *, void *, s32, s32);
    void user_list_set_disabled(void *);
    s32 k;
    s32 count;
    struct {
        s32 y;
        volatile s32 x;
        s32 base;
        s32 b[4];
        M2C_UNK buf[2];
        s32 a[4];
    } s;
    s32 w;
    s32 z;
    s32 i;
    void *f54;
    s32 x_arg;
    s32 zero;
    void *obj;
    void *temp;

    if (arg1 == M2C_FIELD(arg0, s32 *, 0)) {
        return arg1;
    }

    switch (arg1) {
    case 2:
        i = 0;
        z = i;
        if (i < M2C_FIELD(arg0, s32 *, 28)) {
            do {
                obj = M2C_FIELD(M2C_FIELD(arg0, void **, 24), void **, (i & 255) * 4);
                M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 0), void **, 4), u8 *, 0) |= 4;
                s.a[3] = 4096;
                s.a[2] = z;
                lerp_start((u8 *)obj + 44, &s.a[3], &s.a[2], z, 1);
                s.a[1] = (M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 0), void **, 4), s16 *, 6) >> 3) << 12;
                s.a[0] = ((M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 0), void **, 4), s16 *, 6) >> 3) - 32) << 12;
                lerp_start((u8 *)obj + 4, &s.a[1], &s.a[0], 500, 0);
                M2C_FIELD((u8 *)obj, u8 *, 42) = 0;
                ++i;
            } while (i < M2C_FIELD(arg0, s32 *, 28));
        }
        break;
    case 3:
        user_list_set_disabled(M2C_FIELD(arg0, void **, 12));
        count = M2C_FIELD(arg0, s32 *, 28);
        s.x = 0;
        s.y = 100 - (count << 3);
        w = 100;
        z = 1;
        k = s.x;
        if (count > 0) {
            w += 156;
            s.base = w;
            do {
                obj = M2C_FIELD(M2C_FIELD(arg0, void **, 24), void **, (k & 255) * 4);
                make_board_pos(s.buf, s.base, 0);
                temp = M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 0);
                ((void (*)(void *, void *))M2C_FIELD(M2C_FIELD(temp, void **, 0), void **, 16))(temp, s.buf);
                M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 0), void **, 4),
                    *(u8 *)M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 0), void **, 0), void **, 4) |= 4;
                M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 84), void **, 4), s16 *, 6) = w;
                M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 84), void **, 4), s16 *, 4) = 0;
                f54 = M2C_FIELD(obj, void **, 84);
                x_arg = M2C_FIELD(arg0, s32 *, 8);
                M2C_FIELD(M2C_FIELD(f54, void **, 4), s16 *, 24) = x_arg;
                temp = M2C_FIELD(f54, void **, 4);
                if (temp != NULL) {
                    M2C_FIELD(temp, u8 *, 0) |= 4;
                }
                x_arg = s.x;
                M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 84), void **, 4), u8 *, 13) = 0;
                s.b[3] = 4096;
                s.b[2] = 0;
                lerp_start((u8 *)obj + 44, &s.b[3], &s.b[2], x_arg, 1);
                s.x += s.y;
                s.b[1] = 131072;
                s.b[0] = z << 12;
                lerp_start((u8 *)obj + 4, &s.b[1], &s.b[0], 200, 0);
                M2C_FIELD((u8 *)obj, u8 *, 42) = 1;
                z = (u8)(z + 3);
                w += 8;
                k = k + 1;
            } while (k < M2C_FIELD(arg0, s32 *, 28));
        }
        break;
    }
    return M2C_FIELD(arg0, s32 *, 0) = arg1;
}
/* Requests a mode change for one 56-byte world-view group record.  While the group
 * is settled (mode 1) the new mode is applied immediately through
 * world_view_group_set_mode; otherwise it is latched into the pending-mode byte
 * (+5) for the marker sweep to apply once it settles.  deactivate != 0 requests
 * WV_GROUP_MODE_LEAVING, 0 requests WV_GROUP_MODE_ENTERING.
 * NOTE (same execution): world_view_group_marker_sweep consumes this pending byte
 * when a sweep settles; no byte-identical whole-function twin exists. */
void world_view_group_request_active(void *group, s32 deactivate) {
    M2C_UNK world_view_group_set_mode(void *, M2C_UNK);
    s32 targetMode;
    s32 mode;
    s32 requestedMode;
    s8 pending;

    mode = M2C_FIELD(group, s32 *, 0);
    if (mode == WV_GROUP_MODE_SETTLED) {
        if (deactivate != 0) {
            targetMode = WV_GROUP_MODE_LEAVING;
        } else {
            targetMode = WV_GROUP_MODE_ENTERING;
        }
        world_view_group_set_mode(group, targetMode);
        return;
    }
    if (deactivate != 0) {
        requestedMode = WV_GROUP_MODE_LEAVING;
    } else {
        requestedMode = WV_GROUP_MODE_ENTERING;
    }
    if (mode != requestedMode) {
        pending = 1;
    } else {
        pending = 0;
    }
    M2C_FIELD(group, s8 *, WV_GROUP_PENDING_MODE) = pending;
}

#pragma thumb on
#pragma opt_strength_reduction off
/* Forward a refresh through one 56-byte world-view group record: for every
 * marker in the +24 array (count at +28), call the virtual forward method of
 * its +84 sprite effect when the sprite exists and the marker is not flagged;
 * then forward the same refresh/context to the group's +12 user-list entry.
 * NOTE (same execution): the vtable-slot-3 forward pass mirrors
 * user_list_items_forward_update, which walks a user-list child array instead
 * of a marker array; no byte-identical whole-function twin exists. */
void world_view_group_forward_update(void *group, s32 refreshFlag, s32 context) {
    void user_list_items_forward_update(void *, s32, s32);
    s32 entity_is_flagged(void);
    u32 i;
    void *marker;
    void *sprite;
    i = 0;
    if (i < *(u32 *)((u8 *)group + WV_GROUP_MARKER_COUNT)) {
        do {
            marker = (*(void ***)((u8 *)group + WV_GROUP_MARKER_ARRAY))[i];
            if (*(void **)((u8 *)marker + WV_MARKER_SPRITE_PTR) != 0 && entity_is_flagged() == 0) {
                sprite = *(void **)((u8 *)marker + WV_MARKER_SPRITE_PTR);
                ((void (*)(void *, s32, s32))(*(void ***)sprite)[3])(sprite, refreshFlag, context);
            }
            i++;
        } while (i < *(u32 *)((u8 *)group + WV_GROUP_MARKER_COUNT));
    }
    user_list_items_forward_update(*(void **)((u8 *)group + WV_GROUP_UNIT_ROW), refreshFlag, context);
}
#pragma opt_strength_reduction reset
void world_view_group_marker_sweep(void *arg0) {
    M2C_UNK func_0203e934(void *);
    M2C_UNK lerp_arm_sweep(void *, s32);
    M2C_UNK lerp_read_output(void *, void *);
    M2C_UNK func_020f2a50(void *, s32, s32);
    M2C_UNK world_view_group_set_mode(void *, s32);
    M2C_UNK get_hud_context();
    void hud_set_effect_state_for_event(s32, s32);
    s32 active3;
    s32 active;
    s32 mode = *(s32 *)arg0;
    s32 val;
    s32 buf[2];
    s32 val3;
    s32 buf3[2];
    if (mode == 2) goto mode2;
    if (mode != 3) return;
    goto mode3;
mode2:
    {
        s32 i;
        s32 n = *(s32 *)((u8 *)arg0 + 28);
        void *item;
        void *t;
        active = 1;
        for (i = n - 1; i >= 0; --i) {
            item = *(void **)(*(u32 *)((u8 *)arg0 + 24) + i * 4);
            if (*(u8 *)((u8 *)item + 81) == 0) {
                func_0203e934((u8 *)item + 44);
                if (*(u8 *)((u8 *)item + 81)) {
                    lerp_arm_sweep((u8 *)item + 4, 0);
                    if (i <= 0) {
                        *(u8 *)*(u32 *)(*(u32 *)((u8 *)arg0 + 16) + 4) &= ~mode;
                        active = 0;
                    }
                }
            } else {
                if (*(u8 *)((u8 *)item + 41)) continue;
                func_0203e934((u8 *)item + 4);
                if (*(u8 *)((u8 *)item + 41) == 0) active = 0;
                {
                    lerp_read_output(&val, (u8 *)item + 4);
                    func_020f2a50(&buf[0], (s16)((val >> 12) * 8 + 4), 0);
                    t = *(void **)*(void **)item;
                    (*(void (**)(void *, void *))(*(void ***)t + 4))(t, &buf[0]);
                    *(u8 *)*(u32 *)(*(u32 *)*(u32 *)item + 4) |= 4;
                    *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 6) = *(s16 *)(*(u32 *)(*(u32 *)*(u32 *)item + 4) + 6) + 24;
                    *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 4) = *(s16 *)(*(u32 *)((u8 *)arg0 + 12) + 10);
                    *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 10) = *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 6) + 16;
                    *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 8) = *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 4) + 16;
                }
            }
        }
        if (active) {
            user_list_set_enabled(*(void **)((u8 *)arg0 + 12));
            world_view_group_set_mode(arg0, 1);
            if (*(u8 *)((u8 *)arg0 + 5)) world_view_group_set_mode(arg0, 3);
            *(u8 *)((u8 *)arg0 + 5) = 0;
        }
        return;
    }
mode3:
    {
        s32 i;
        void *item;
        void *prev;
        void *p;
        void *t;
        active3 = 1;
        for (i = 0; i < *(s32 *)((u8 *)arg0 + 28); ++i) {
            item = *(void **)(*(u32 *)((u8 *)arg0 + 24) + i * 4);
            if (*(u8 *)((u8 *)item + 81) == 0) {
                func_0203e934((u8 *)item + 44);
                if (*(u8 *)((u8 *)item + 81)) {
                    lerp_arm_sweep((u8 *)item + 4, 0);
                    active3 = 0;
                }
                continue;
            }
            if (*(u8 *)((u8 *)item + 41)) continue;
            func_0203e934((u8 *)item + 4);
            if (*(u8 *)((u8 *)item + 41) == 0) {
                active3 = 0;
            } else {
                if (i > 0) {
                    prev = *(void **)(*(u32 *)((u8 *)arg0 + 24) + i * 4 - 4);
                    p = *(void **)((u8 *)prev + 84);
                } else {
                    p = *(void **)((u8 *)arg0 + 16);
                }
                *(u8 *)*(u32 *)((u8 *)p + 4) |= 2;
                hud_set_effect_state_for_event(get_hud_context(), 18);
            }
            lerp_read_output(&val3, (u8 *)item + 4);
            func_020f2a50(&buf3[0], (s16)((val3 >> 12) * 8 + 4), 0);
            t = *(void **)*(void **)item;
            (*(void (**)(void *, void *))(*(void ***)t + 4))(t, &buf3[0]);
            *(u8 *)*(u32 *)(*(u32 *)*(u32 *)item + 4) |= 4;
            *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 6) = *(s16 *)(*(u32 *)(*(u32 *)*(u32 *)item + 4) + 6) + 24;
            *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 4) = *(s16 *)(*(u32 *)((u8 *)arg0 + 12) + 10);
            *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 10) = *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 6) + 16;
            *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 8) = *(s16 *)(*(u32 *)(*(u32 *)((u8 *)item + 84) + 4) + 4) + 16;
        }
        if (active3) {
            world_view_group_set_mode(arg0, 1);
            if (*(u8 *)((u8 *)arg0 + 5)) world_view_group_set_mode(arg0, 2);
            *(u8 *)((u8 *)arg0 + 5) = 0;
        }
    }
}
