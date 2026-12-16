/* 33 functions from 0x020D5208 to 0x020D6184 (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"

#pragma thumb on

void objectives_item_selection_handler(void *arg0, void *arg1);


/* Bind the user map tab's widgets: after building the screen, walk the
 * USER_TAB_FLAGS_OBJ item list, place the map widget (id 777) at a fixed
 * transform, install the button/scroll callbacks by handler kind, and activate
 * the screen.
 * NOTE (same execution): no byte-for-byte twin of the whole binder; its list
 * walk and kind dispatch are the USER_TAB_* slot_08 skeleton shared with
 * user_objectives_screen_slot_08 and the other tab hooks, and its button
 * callback is byte-identical to func_020d85c8 / user_score_tab_button_callback / objectives_tab_button_callback
 * at other addresses. */
void user_map_tab_slot_08(void *menu) {
    M2C_UNK item_view_set_transform(void *, s32 *, s32 *, s32 *, s32);
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK user_map_tab_button_callback;
    extern M2C_UNK user_map_tab_scroll_callback;
    s32 posX;
    s32 posY;
    s32 posZ;
    u32 index;
    u32 offset;
    s32 zero;
    u16 widgetId;
    u32 buttonKind;
    u32 scrollKind;
    void *widget;
    void *buttonWidget;
    void *scrollWidget;
    u8 *node;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        zero = 0;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
            node = M2C_FIELD(widget, u8 **, USER_TAB_ITEM_INFO);
            if (node != NULL) {
                widgetId = M2C_FIELD(node, u16 *, USER_TAB_ITEM_ID);
            } else {
                widgetId = USER_TAB_INVALID_ITEM_ID;
            }
            if (widgetId != USER_TAB_INVALID_ITEM_ID) {
                if (widgetId == MAP_TAB_WIDGET_MAP) {
                    posX = 0;
                    posZ = 0;
                    posY = MAP_TAB_MAP_POS_Y;
                    item_view_set_transform(widget, &posX, &posY, &posZ, 11);
                }
                buttonWidget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                node = M2C_FIELD(buttonWidget, u8 **, USER_TAB_ITEM_INFO);
                if (node != NULL) {
                    buttonKind = (u32)(*node << 24) >> 28;
                } else {
                    buttonKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (buttonKind == USER_TAB_ITEM_KIND_CALLBACK) {
                    M2C_FIELD(buttonWidget, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_map_tab_button_callback;
                }
                scrollWidget = M2C_FIELD((u8 *)M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ) + offset, void **, USER_TAB_ITEM_ARRAY);
                node = M2C_FIELD(scrollWidget, u8 **, USER_TAB_ITEM_INFO);
                if (node != NULL) {
                    scrollKind = (u32)(*node << 24) >> 28;
                } else {
                    scrollKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (scrollKind == USER_TAB_ITEM_KIND_SCROLL) {
                    M2C_FIELD(scrollWidget, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &user_map_tab_scroll_callback;
                }
            }
            index += 1;
            offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(menu);
}

void user_map_tab_bg_screen_setup(void *screen, void *dependency) {
    s32 file_loaded_callback_take_resource(void *, M2C_UNK *, M2C_UNK);
    M2C_UNK field_map_effect_start_palette_task(s32);
    M2C_UNK func_02026084(s32, s32);
    void *window_effect_init(void *, M2C_UNK);
    M2C_UNK screen_slot_init(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK window_effect_clear_link0(void *);
    void bg_set_priority(void *, s32);
    M2C_UNK bg_set_scroll(void *, M2C_UNK, M2C_UNK);
    M2C_UNK field_mark_bg0_dirty(void *);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK effect_free();
    extern M2C_UNK g_user_screen_gfx_kind;
    extern void *gp_field_state;
    void *window;

    /* Deferred setup callback for the user map tab: register a file-load callback when
       the dependency has not produced one, lazily allocate and initialize the tab's
       window effect and screen slot, set the background priority/scroll and refresh the
       field view pieces, then release the load callback. NOTE (same execution): no
       byte-identical twin is known. */
    if (M2C_FIELD(dependency, s32 *, 36) == 0) {
        M2C_FIELD(screen, s32 *, 68) = file_loaded_callback_take_resource(dependency, &g_user_screen_gfx_kind, 241);
    }
    if (M2C_FIELD(screen, void **, 60) == NULL) {
        window = effect_alloc(88, &g_user_screen_gfx_kind, 246);
        if (window != NULL) {
            window = window_effect_init(window, 0);
        }
        M2C_FIELD(screen, void **, 60) = window;
    }
    screen_slot_init(M2C_FIELD(screen, void **, 60), 7, 0, 12, 1);
    M2C_FIELD(M2C_FIELD(screen, void **, 60), s32 *, 20) = 0;
    *(u16 *)67112974 = 3076 | (*(u16 *)67112974 & 67);
    bg_set_priority(M2C_FIELD(screen, void **, 60), 0);
    bg_set_scroll(M2C_FIELD(screen, void **, 60), 136, 40);
    field_mark_bg0_dirty(gp_field_state);
    func_02026084(M2C_FIELD(gp_field_state, s32 *, 52), M2C_FIELD(screen, s32 *, 64));
    window_effect_clear_link0(M2C_FIELD(screen, void **, 60));
    field_map_effect_start_palette_task(M2C_FIELD(gp_field_state, s32 *, 52));
    if (M2C_FIELD(screen, s32 *, 68) != 0) {
        effect_free();
        M2C_FIELD(screen, s32 *, 68) = 0;
        M2C_FIELD(screen, s32 *, 64) = 0;
    }
}

/* User map-tab vtable slot 12 (activate/deactivate hook): OR bit 3 into the active
 * flag word when the screen is activated, or into the inactive flag word when it is
 * deactivated; always reports success.
 * NOTE (same execution): the active/inactive branch shape is shared with
 * user_customize_army_slot_12 and the other *_slot_12 lifecycle hooks; no
 * byte-identical whole-function twin is known. */
s32 user_map_tab_slot_12(M2C_UNK screen, s32 active) {
    extern s32 g_map_tab_inactive_flags;
    extern s32 g_map_tab_active_flags;
    s32 flags;
    if (active != 0) {
        flags = g_map_tab_active_flags;
        g_map_tab_active_flags = flags | MAP_TAB_FLAG_UPDATE;
    } else {
        flags = g_map_tab_inactive_flags;
        g_map_tab_inactive_flags = flags | MAP_TAB_FLAG_UPDATE;
    }
    return 1;
}

/* User map-tab button callback: forward the click to the shared button-widget
 * input pass and always report 0 (handled).
 * NOTE (same execution): byte-identical to objectives_tab_button_callback,
 * user_score_tab_button_callback and func_020d85c8 (all forward to
 * user_button_widget_handle_input). */
s32 user_map_tab_button_callback(void) {
    user_button_widget_handle_input();
    return 0;
}

s32 user_map_tab_scroll_callback(void *widget) {
    M2C_UNK widget_get_q12_value(M2C_UNK *, void *);
    s32 scroll_widget_handle_input();
    M2C_UNK value;
    s32 result;
    u16 widgetId;
    void *info;

    /* Scroll callback installed on the user map tab's scroll widgets: when the
     * scroll input reports an activation, read the clicked item's info id
     * (USER_TAB_INVALID_ITEM_ID when it has no info block) and, for the map
     * widget, read its current value and report the input as handled.
     * NOTE (same execution): credits_widget_cancel_handler,
     * user_start_screen_button_handler and rewards_slideshow_button_handler share
     * this input-result / info-id / sentinel / dispatch skeleton; only the id
     * and the callee differ. */
    result = 0;
    if (scroll_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(widget, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            widgetId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            widgetId = USER_TAB_INVALID_ITEM_ID;
        }
        if (widgetId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        if (widgetId == MAP_TAB_WIDGET_MAP) {
            widget_get_q12_value(&value, widget);
            result = 1;
        }
    }
    return result;
}

void *objectives_menu_node_init(void *node, void *owner, s8 slot) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    s32 item_info_node_add(s32, void *, void *);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK objectives_node_vtable, g_objectives_node_gfx_kind, objectives_menu_entry_dispatch, objectives_item_event_handler;

    /* Initialize one objectives menu node for `owner`/`slot`: install the fixed
     * vtable, cache the owner and the item-info child built from the owner's
     * OBJECTIVES_NODE_OWNER_INFO record, install the item-event handler and
     * register the menu entry that dispatches selection events.
     * NOTE (same execution): the base-init / zero-fields / create_menu_entry
     * skeleton is shared with user_pause_menu_node_init, init_item_screen and
     * item_detail_view_init, but the field set and owner-type branch differ. */
    item_object_base_init(node, OBJECTIVES_NODE_ITEM_CLASS, 1);
    M2C_FIELD(node, M2C_UNK **, 0) = &objectives_node_vtable;
    M2C_FIELD(node, s32 *, 60) = 0;
    M2C_FIELD(node, void **, 64) = owner;
    M2C_FIELD(node, s32 *, 68) = 0;
    M2C_FIELD(node, s32 *, 72) = 0;
    M2C_FIELD(node, s32 *, 76) = 0;
    M2C_FIELD(node, s32 *, 80) = 0;
    M2C_FIELD(node, s8 *, 88) = slot;
    M2C_FIELD(node, s32 *, 60) = item_info_node_add(M2C_FIELD(owner, s32 *, OBJECTIVES_NODE_OWNER_INFO), owner, NULL);
    M2C_FIELD(node, M2C_UNK **, 56) = &objectives_item_event_handler;
    M2C_FIELD(node, s32 *, 84) = create_menu_entry(GetTextBuffer(), OBJECTIVES_NODE_MENU_KIND, &objectives_menu_entry_dispatch, node, &g_objectives_node_gfx_kind, OBJECTIVES_NODE_MENU_PARAM);
    return node;
}

void user_objectives_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_objectives_screen_text_path;
    TextBuffer titleText;

    /* Load the "UI\\Game\\ObjectivesScreen.bin" title into a stack text buffer,
     * install it on the item object, then free the buffer. NOTE (same execution):
     * the title-install slot_06 hooks of the other user screens (user_profile_select_slot_06,
     * user_cheat_keyboard_screen_slot_06, user_score_screen_slot_06) run the identical
     * body with their own path strings. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_objectives_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

void *user_objectives_screen_slot_00(void *node) {
    M2C_UNK ref_handle_mark_release(void *);
    extern M2C_UNK objectives_node_vtable;

    /* Objectives-menu node destructor (vtable slot 0): restore the base vtable,
     * release the cached menu-entry ref handle at +84, deep-clear the objectives
     * user list at +68, then run the base item-screen cleanup.
     * NOTE (same execution): user_objectives_screen_slot_01 is this teardown plus
     * a final effect_free(node); other menu nodes share the same skeleton with
     * different cached-handle offsets. */
    M2C_FIELD(node, M2C_UNK **, 0) = &objectives_node_vtable;
    if (M2C_FIELD(node, s32 *, 84) != 0) {
        ref_handle_mark_release(node + 84);
    }
    if (M2C_FIELD(node, s32 *, OBJECTIVES_WIDGET_68) != 0) {
        user_list_clear_deep();
    }
    item_screen_base_cleanup(node);
    return node;
}

void *user_objectives_screen_slot_01(void *node) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK effect_free(void *);
    M2C_UNK user_list_clear_deep();
    extern M2C_UNK objectives_node_vtable;

    /* Objectives-menu node destructor (vtable slot 1): restore the base vtable,
     * release the cached menu-entry ref handle at +84, deep-clear the objectives
     * user list at +68, run the base item-screen cleanup, then free the node
     * itself. NOTE (same execution): user_objectives_screen_slot_00 is the same
     * teardown without the final effect_free(node); the slot-1 destructors of
     * the other menu nodes (skirmish setup, UI-pen objective) share this
     * "clean up, then free self" skeleton with different cached-handle offsets. */
    M2C_FIELD(node, M2C_UNK **, 0) = &objectives_node_vtable;
    if (M2C_FIELD(node, s32 *, 84) != 0) {
        ref_handle_mark_release(node + 84);
    }
    if (M2C_FIELD(node, s32 *, OBJECTIVES_WIDGET_68) != 0) {
        user_list_clear_deep();
    }
    item_screen_base_cleanup(node);
    effect_free(node);
    return node;
}

#pragma cplusplus on
extern "C" void *objectives_menu_node_add(void *owner, s8 slot, void *parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *get_or_create_user_pause_menu_node(s32, void *);
    s32 item_info_node_add(s32, void *, void *);
    void menu_tree_transfer_clear_secondary();
    void menu_tree_transfer_clear_primary();
    M2C_UNK menu_tree_compare(void **, void *, int, int);
    M2C_UNK menu_tree_link_tail(s32, s32, s32);
    extern M2C_UNK g_objectives_node_gfx_kind, g_ui_state;
    void *otherChild1, *otherChild2, *otherChild3, *newChild1, *newChild2, *newChild3, *newChild4, *newNode, *firstNode;

    /* Create (or reuse) the objectives menu node for `owner`, cache it in the
     * global node table and link it under `parent`. Then walk the new node's
     * and the old tree's next() chains four levels down, reconciling each pair
     * with menu_tree_compare and detaching leftover tails with menu_tree_link_tail.
     * NOTE: get_or_create_user_pause_menu_node, item_info_node_add and get_or_create_objectives_tab_screen share this exact
     * execution pattern; they differ only in the cache slot and the allocator
     * arguments used for the node. */
    firstNode = get_or_create_user_pause_menu_node((s32)owner, 0);
    if (!M2C_FIELD(firstNode, s32 *, 28))
        ((MenuNodeVtbl *)firstNode)->m6();
    menu_tree_transfer_clear_secondary();
    menu_tree_transfer_clear_primary();
    newNode = M2C_FIELD(&g_ui_state, void **, 92);
    if (!newNode) {
        newNode = effect_alloc(92, &g_objectives_node_gfx_kind, 87);
        if (newNode)
            newNode = objectives_menu_node_init(newNode, owner, slot);
    } else {
        M2C_FIELD(newNode, void **, 64) = owner;
        M2C_FIELD(newNode, s8 *, 88) = slot;
        M2C_FIELD(newNode, s32 *, 60) = item_info_node_add(M2C_FIELD(owner, s32 *, 344), owner, 0);
    }
    menu_tree_compare((void **)parent, newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((MenuNodeVtbl *)newNode)->next()) {
        if (parent) {
            otherChild1 = ((MenuNodeVtbl *)parent)->next();
            newChild1 = ((MenuNodeVtbl *)newNode)->next();
            menu_tree_compare((void **)otherChild1, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((MenuNodeVtbl *)newChild1)->next()) {
                if (otherChild1) {
                    otherChild2 = ((MenuNodeVtbl *)otherChild1)->next();
                    newChild2 = ((MenuNodeVtbl *)newChild1)->next();
                    menu_tree_compare((void **)otherChild2, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((MenuNodeVtbl *)newChild2)->next()) {
                        if (otherChild2) {
                            otherChild3 = ((MenuNodeVtbl *)otherChild2)->next();
                            newChild3 = ((MenuNodeVtbl *)newChild2)->next();
                            menu_tree_compare((void **)otherChild3, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((MenuNodeVtbl *)newChild3)->next()) {
                                if (otherChild3) {
                                    newChild4 = ((MenuNodeVtbl *)newChild3)->next();
                                    menu_tree_link_tail((s32)newChild4, (s32)((MenuNodeVtbl *)otherChild3)->next(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((MenuNodeVtbl *)newChild3)->next(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((MenuNodeVtbl *)newChild2)->next();
                            menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                            if (((MenuNodeVtbl *)newChild3)->next())
                                menu_tree_link_tail((s32)((MenuNodeVtbl *)newChild3)->next(), 0, 0);
                        }
                    }
                } else {
                    newChild2 = ((MenuNodeVtbl *)newChild1)->next();
                    menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                    if (((MenuNodeVtbl *)newChild2)->next()) {
                        newChild3 = ((MenuNodeVtbl *)newChild2)->next();
                        menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                        if (((MenuNodeVtbl *)newChild3)->next())
                            menu_tree_link_tail((s32)((MenuNodeVtbl *)newChild3)->next(), 0, 0);
                    }
                }
            }
        } else {
            newChild1 = ((MenuNodeVtbl *)newNode)->next();
            menu_tree_compare(0, newChild1, M2C_FIELD(newChild1, u8 *, 16) == 0, 0);
            if (((MenuNodeVtbl *)newChild1)->next()) {
                newChild2 = ((MenuNodeVtbl *)newChild1)->next();
                menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, 16) == 0, 0);
                if (((MenuNodeVtbl *)newChild2)->next()) {
                    newChild3 = ((MenuNodeVtbl *)newChild2)->next();
                    menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, 16) == 0, 0);
                    if (((MenuNodeVtbl *)newChild3)->next())
                        menu_tree_link_tail((s32)((MenuNodeVtbl *)newChild3)->next(), 0, 0);
                }
            }
        }
    }
    return newNode;
}
#pragma cplusplus off

/* Menu-entry dispatch callback installed by objectives_menu_node_init: when an
 * incoming menu event is the objectives node's kind (21), forward it (with the
 * node) to objectives_item_selection_handler; ignore all other event kinds.
 * SAME EXECUTION as user_ui_pen_objective_event_callback - both are a single
 * kind-at-MENU_EVT_KIND_OFFSET check followed by a one-handler tail call. */
void objectives_menu_entry_dispatch(void *node, void *event) {
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == OBJECTIVES_NODE_MENU_KIND) {
        objectives_item_selection_handler(node, event);
    }
}

#pragma cplusplus on
/* Reset an objectives item node after one of its entries is selected. When the
 * event's +24 subcode is 1, clear busy and set dirty on the node's state flags
 * and zero its two state bytes (+9/+10) unless the busy bit is set and the
 * vtable's m12(0) vetoes the reset; repeat on the child item-info node at +60.
 * NOTE (same execution): user_pause_menu_selection_handler does the same gated
 * reset on a node and its child, but reads the child at +76, also clears bit 2
 * of the flags and releases the cached menu entries. */
extern "C" void objectives_item_selection_handler(void *itemNode, void *event) {
    void *childNode;

    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) == MENU_EVT_SUBCODE_SELECT) {
        if (M2C_FIELD(itemNode, u8 **, MENU_NODE_STATE_FLAGS) != NULL) {
            if (((u32)(M2C_FIELD(M2C_FIELD(itemNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) << 31) >> 31) != 0) {
                if (((MenuNodeVtbl *)itemNode)->m12(0) == 0) {
                    goto block_1;
                }
            }
            M2C_FIELD(M2C_FIELD(itemNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) &= ~MENU_NODE_STATE_FLAG_0;
            M2C_FIELD(M2C_FIELD(itemNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) |= MENU_NODE_STATE_FLAG_5;
        }
        M2C_FIELD(itemNode, s8 *, MENU_NODE_STATE_A) = 0;
        M2C_FIELD(itemNode, s8 *, MENU_NODE_STATE_B) = 0;
    block_1:
        childNode = M2C_FIELD(itemNode, void **, MENU_NODE_CHILD);
        if (childNode != NULL) {
            if (M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS) != NULL) {
                if (((u32)(M2C_FIELD(M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) << 31) >> 31) != 0) {
                    if (((MenuNodeVtbl *)childNode)->m12(0) == 0) {
                        goto block_2;
                    }
                }
                M2C_FIELD(M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) &= ~MENU_NODE_STATE_FLAG_0;
                M2C_FIELD(M2C_FIELD(childNode, u8 **, MENU_NODE_STATE_FLAGS), u8 *, 0) |= MENU_NODE_STATE_FLAG_5;
            }
            M2C_FIELD(childNode, s8 *, MENU_NODE_STATE_A) = 0;
            M2C_FIELD(childNode, s8 *, MENU_NODE_STATE_B) = 0;
        block_2:;
        }
    }
}
#pragma cplusplus off
/* Handle a select command on an objectives-list item: rebind the cached user
 * pause-menu node to this item's owner handle, clear the returned screen node's
 * selection word to 255 (no selection) and switch the HUD to the objectives
 * effect graphic.
 * NOTE (same execution): the objectives counterpart of skirmish_score_close_screen —
 * both clear the returned screen node's +24 word to 255 and then set a HUD
 * UI-state effect, differing only in the get-or-create helper and UI-state id. */
void objectives_item_select(void *menuNode) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    void *get_or_create_user_pause_menu_node(s32, void *);
    void *pauseMenuNode = get_or_create_user_pause_menu_node(M2C_FIELD(menuNode, s32 *, MENU_NODE_CACHED_HANDLE), menuNode);
    M2C_FIELD(pauseMenuNode, s32 *, 24) = 255;
    hud_set_effect_state_for_ui_state(get_hud_context(), HUD_UI_STATE_OBJECTIVES_SELECT);
}

/* Back command for an objectives-list item: clear the node's pending state flag,
 * refresh the query state and its random-event confirm menu, and switch the HUD
 * to the back-command event graphic.
 * NOTE (same execution): identical to user_pause_menu_retry_back_action except for
 * the menu-init callee (random_event_result_query_confirm_menu_init vs
 * retry_result_menu_init), and shares the clear-flags + query-state + HUD-event
 * tail with user_pause_menu_back_action. */
void objectives_item_back(void *menuNode) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_event(s32, M2C_UNK);
    M2C_UNK get_query_state();
    M2C_UNK random_event_result_query_confirm_menu_init();
    u8 *stateFlags;

    stateFlags = M2C_FIELD(menuNode, u8 **, MENU_NODE_STATE_FLAGS);
    if (stateFlags != NULL) {
        *stateFlags &= ~MENU_NODE_STATE_FLAG_2;
    }
    get_query_state();
    random_event_result_query_confirm_menu_init();
    hud_set_effect_state_for_event(get_hud_context(), USER_PAUSE_BACK_HUD_EVT);
}

#pragma thumb on
/* Rebuilds the objectives screen's sprite-list widget from the two sprite lists
 * held by g_script_sprite_manager (+52 and +12): for every visible node it
 * adds a gfx group and an effect with sprite id 201 or 202, then fixes up the
 * selection/flag state on the list widget and its companion widgets.
 * NOTE (same execution): the two node loops share one body (the second also
 * sets the current selection); this same clear-rect-add-201/202 pattern is
 * used by the sibling populate routines func_020d27bc, func_020d1244 and
 * user_info_tab_refresh, though none is byte-identical to this one. */
void objectives_widget_populate(void *screen) {
    void *user_list_add_sprite_item(void *, void *, void *, s32);
    M2C_UNK user_list_add_message_lines(void *, M2C_UNK, M2C_UNK, void *, s32);
    M2C_UNK user_list_clear_deep();
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK g_script_sprite_manager;
    u8 rect[8];
    u32 itemIndex;
    void *node;

    if (M2C_FIELD(screen, void **, 68) != NULL) {
        user_list_clear_deep();
        point2d_init(rect);
        itemIndex = 0;
        node = M2C_FIELD(g_script_sprite_manager, void **, 52);
        if (node != NULL) {
            do {
                if (M2C_FIELD(node, u8 *, 17) == 0) {
                    void *sprite;
                    M2C_FIELD(rect, s16 *, 4) = 20;
                    M2C_FIELD(rect, s16 *, 6) = 0;
                    user_list_add_message_lines(M2C_FIELD(screen, void **, 68), M2C_FIELD(node, s32 *, 20), node, rect, itemIndex);
                    M2C_FIELD(rect, s16 *, 4) = 0;
                    M2C_FIELD(rect, s16 *, 6) = 2;
                    sprite = user_list_add_sprite_item(M2C_FIELD(screen, void **, 68), node, rect, itemIndex);
                    if (M2C_FIELD(node, u8 *, 16) != 0) {
                        M2C_FIELD(M2C_FIELD(sprite, void **, 4), s16 *, 24) = 202;
                        if (M2C_FIELD(sprite, void **, 4) != NULL) {
                            M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) |= 4;
                        }
                    } else {
                        M2C_FIELD(M2C_FIELD(sprite, void **, 4), s16 *, 24) = 201;
                        if (M2C_FIELD(sprite, void **, 4) != NULL) {
                            M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) |= 4;
                        }
                    }
                    itemIndex = (u8)M2C_FIELD(M2C_FIELD(screen, void **, 68), s32 *, 36);
                }
                node = M2C_FIELD(node, void **, 4);
            } while (node != NULL);
        }
        node = M2C_FIELD(g_script_sprite_manager, void **, 12);
        if (node != NULL) {
            do {
                if (M2C_FIELD(node, u8 *, 17) == 0) {
                    void *sprite;
                    M2C_FIELD(rect, s16 *, 4) = 20;
                    M2C_FIELD(rect, s16 *, 6) = 0;
                    user_list_add_message_lines(M2C_FIELD(screen, void **, 68), M2C_FIELD(node, s32 *, 20), node, rect, itemIndex);
                    M2C_FIELD(rect, s16 *, 4) = 0;
                    M2C_FIELD(rect, s16 *, 6) = 2;
                    sprite = user_list_add_sprite_item(M2C_FIELD(screen, void **, 68), node, rect, itemIndex);
                    if (M2C_FIELD(node, u8 *, 16) != 0) {
                        M2C_FIELD(M2C_FIELD(sprite, void **, 4), s16 *, 24) = 202;
                        if (M2C_FIELD(sprite, void **, 4) != NULL) {
                            M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) |= 4;
                        }
                    } else {
                        M2C_FIELD(M2C_FIELD(sprite, void **, 4), s16 *, 24) = 201;
                        if (M2C_FIELD(sprite, void **, 4) != NULL) {
                            M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) |= 4;
                        }
                    }
                    user_list_set_selection(M2C_FIELD(screen, void **, 68), itemIndex, 0, 1);
                    itemIndex = (u8)M2C_FIELD(M2C_FIELD(screen, void **, 68), s32 *, 36);
                }
                node = M2C_FIELD(node, void **, 4);
            } while (node != NULL);
        }
        if ((u8)M2C_FIELD(M2C_FIELD(screen, void **, 68), s32 *, 36) >
            M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 68), void **, 4), u8 *, 24)) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 72), void **, 4), u8 *, 0) &= ~2;
        } else {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 72), void **, 4), u8 *, 0) |= 2;
        }
        M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 68), void **, 4), s8 *, 30) = 0;
        user_list_set_selection_flag(M2C_FIELD(screen, void **, 68), 0);
        M2C_FIELD(M2C_FIELD(screen, void **, 68), s8 *, 26) = 1;
    }
    if (M2C_FIELD(screen, void **, 76) != NULL) {
        if (M2C_FIELD(screen, u8 *, 88) != 0) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 76), void **, 4), u8 *, 0) &= ~2;
        } else {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 76), void **, 4), u8 *, 0) |= 2;
        }
    }
    if (M2C_FIELD(screen, void **, 80) != NULL) {
        if (M2C_FIELD(screen, u8 *, 88) != 0) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 80), void **, 4), u8 *, 0) |= 2;
            return;
        }
        M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, 80), void **, 4), u8 *, 0) &= ~2;
    }
}
/* Objectives tab slot_08: run the shared screen setup, walk the USER_TAB_FLAGS_OBJ item
 * list, cache each item in a screen widget slot selected by its info id, and install the
 * input callback selected by the info kind; then link the two cached list widgets and
 * populate the objectives list.  NOTE (same execution): this is the shared USER_TAB_*
 * list-walk / id-switch / kind-callback pattern also used by user_map_tab_slot_08,
 * user_pause_menu_slot_08 and the other *_slot_08 hooks; only the id table and the
 * destination widget fields differ. */
void user_objectives_screen_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK objectives_button_callback;
    extern M2C_UNK objectives_list_input_callback;
    extern M2C_UNK objectives_scroll_callback;
    int i;
    long offset;
    u16 itemId;
    u32 buttonKind;
    u32 scrollKind;
    u32 listKind;
    void *item;
    u8 *info;

    user_screen_type_slot_08();
    i = 0;
    if (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
            info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
            if (info != NULL) {
                itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case OBJECTIVES_ITEM_LIST:
                    M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_68) = item;
                    break;
                case OBJECTIVES_ITEM_SELECT:
                    M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_72) = item;
                    break;
                case OBJECTIVES_ITEM_327:
                    M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_76) = item;
                    break;
                case OBJECTIVES_ITEM_551:
                    M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_80) = item;
                    break;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    buttonKind = (u32)(*info << 24) >> 28;
                } else {
                    buttonKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (buttonKind == OBJECTIVES_ITEM_KIND_BUTTON) {
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &objectives_button_callback;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    scrollKind = (u32)(*info << 24) >> 28;
                } else {
                    scrollKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (scrollKind == OBJECTIVES_ITEM_KIND_SCROLL) {
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &objectives_scroll_callback;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, u8 **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    listKind = (u32)(*info << 24) >> 28;
                } else {
                    listKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (listKind == OBJECTIVES_ITEM_KIND_LIST) {
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &objectives_list_input_callback;
                }
            }
            i++;
            offset += 4;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    if ((M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_72) != NULL) && (M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_68) != NULL)) {
        scroll_widget_set_linked_list(M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_72), M2C_FIELD(screen, void **, OBJECTIVES_WIDGET_68));
    }
    objectives_widget_populate(screen);
    ui_manager_set_active_widget(screen);
}

/* Handle an item-object event on the objectives screen: for a kind-0 event whose flag
 * bytes are all clear, arm the select action (command 2) or the back/cancel action
 * (commands 8/4) and report 1; ignore every other event.  NOTE (same execution): no
 * byte-identical twin; the dispatch skeleton is shared with menu_item_event_handler,
 * customize_army_faction_item_event_handler and the other item-object activation callbacks. */
s32 objectives_item_event_handler(void *event, void *menu) {
    s32 handled;
    s32 isSelect;
    s32 flagsClear;
    s32 flagsABClear;
    s32 flagAClear;
    u8 *stateFlags;
    u8 flagBRead;
    u8 flagBRead2;

    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == OBJECTIVES_ITEM_EVT_KIND) {
        isSelect = 0;
        flagsClear = 0;
        flagsABClear = 0;
        if (M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_A) == 0) {
            flagAClear = 1;
        } else {
            flagAClear = 0;
        }
        if ((flagAClear != 0) && (M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_B) == 0)) {
            flagsABClear = 1;
        }
        if ((flagsABClear != 0) && ((M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, OBJECTIVES_ITEM_EVT_FLAG_C) == 0))) {
            flagsClear = 1;
        }
        if ((flagsClear != 0) && (M2C_FIELD(event, s32 *, OBJECTIVES_ITEM_EVT_CMD) == OBJECTIVES_ITEM_EVT_SELECT)) {
            isSelect = 1;
        }
        if (isSelect != 0) {
            objectives_item_select(menu);
            handled = 1;
        } else if (((flagAClear != 0) && (flagBRead = M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_B), (flagBRead == 0)) &&
                    ((flagBRead != 0) || (M2C_FIELD(event, u16 *, OBJECTIVES_ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, OBJECTIVES_ITEM_EVT_CMD) == OBJECTIVES_ITEM_EVT_CANCEL)) ||
                   ((flagAClear != 0) && (flagBRead2 = M2C_FIELD(event, u8 *, OBJECTIVES_ITEM_EVT_FLAG_B), (flagBRead2 == 0)) &&
                    ((flagBRead2 != 0) || (M2C_FIELD(event, u16 *, OBJECTIVES_ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, OBJECTIVES_ITEM_EVT_CMD) == OBJECTIVES_ITEM_EVT_BACK))) {
            stateFlags = M2C_FIELD(menu, u8 **, MENU_NODE_STATE_FLAGS);
            if (stateFlags != NULL) {
                *stateFlags &= ~MENU_NODE_STATE_FLAG_2;
            }
            objectives_item_back(menu);
            handled = 1;
        }
    }
    return handled;
}

s32 user_objectives_screen_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK world_view_widget_blink_show(s32);
    extern M2C_UNK g_ui_state;

    /* Slot-12 (enter/leave) handler for the objectives screen: on activation
     * rebuild its objectives widget and pin the active world-view widget's blink
     * to the shown (ON_B) state; always reports handled. NOTE (same execution):
     * the active/deactivate skeleton is shared with user_objectives_tab_slot_12,
     * user_red_brick_reward_slot_12 and the other user_*_slot_12 handlers; only
     * the refresh work differs. */
    if (active != 0) {
        objectives_widget_populate((void *)screen);
        world_view_widget_blink_show(M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ) + 60);
    }
    return 1;
}

s32 objectives_button_callback(void *widget, M2C_UNK unusedArg, void *menuNode) {
    s32 user_button_widget_handle_input(void);
    void objectives_item_select(void *);
    void objectives_item_back(void *);
    s32 handled;
    s32 widgetId;

    /* Button callback installed on the objectives screen's button widgets.  On activation
     * it reads the clicked descriptor's widget id at +4->+2: id 327 selects the objective
     * and id 551 backs out of it; an absent descriptor (id 65535) is ignored.
     * NOTE (same execution): the input-mode / u16-id switch skeleton is shared with
     * credits_item_button_callback and the *_purchase_callback family, which dispatch
     * different widgets. */
    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        u8 *info = M2C_FIELD(widget, u8 **, 4);
        widgetId = (info != NULL) ? M2C_FIELD(info, u16 *, 2) : WIDGET_ID_NONE;
        if (widgetId == WIDGET_ID_NONE) {
            return 0;
        }
        switch (widgetId) {
        case OBJECTIVES_ITEM_327:
            objectives_item_select(menuNode);
            handled = 1;
            break;
        case OBJECTIVES_ITEM_551:
            objectives_item_back(menuNode);
            handled = 1;
            break;
        }
    }
    return handled;
}

s32 objectives_list_input_callback(void *widget) {
    s32 inputResult;
    u16 widgetId;
    void *info;

    /* List-widget input callback installed on the objectives screen's list items: on an
     * activation (UI_BTN_RESULT_ACTIVATE) read the clicked descriptor's widget id at
     * +4->+2 and ignore it when the descriptor is absent (WIDGET_ID_NONE); any other
     * non-zero input result is still reported as handled.
     * NOTE (same execution): this callback's body is identical to
     * objectives_scroll_callback and cheats_screen_scroll_callback; the only difference
     * is the input handler called (user_list_widget_handle_input here,
     * scroll_widget_handle_input there). */
    inputResult = user_list_widget_handle_input();
    if (inputResult == UI_BTN_RESULT_ACTIVATE) {
        info = M2C_FIELD(widget, void **, 4);
        if (info != NULL) {
            widgetId = M2C_FIELD(info, u16 *, 2);
        } else {
            widgetId = WIDGET_ID_NONE;
        }
        if (widgetId == WIDGET_ID_NONE) {
            return 0;
        }
        goto block_6;
    }
block_6:
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

s32 objectives_scroll_callback(void *widget) {
    s32 scroll_widget_handle_input();
    s32 inputResult;
    u16 itemId;
    void *info;

    /* Scroll callback installed on the objectives screen's scroll widgets. On an
     * activation (scroll_widget_handle_input == 1) it reads the clicked item's
     * info-block id at USER_TAB_ITEM_INFO->USER_TAB_ITEM_ID (USER_TAB_INVALID_ITEM_ID
     * when the item has no info block) and ignores the input when no item is
     * identified. NOTE (same execution): objectives_list_input_callback and
     * cheats_screen_scroll_callback share this exact skeleton, differing only in
     * the input helper called; user_start_screen_button_handler is an 86%-matching
     * variant with a different helper. */
    inputResult = scroll_widget_handle_input();
    if (inputResult == 1) {
        info = M2C_FIELD(widget, void **, USER_TAB_ITEM_INFO);
        if (info != NULL) {
            itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
        } else {
            itemId = USER_TAB_INVALID_ITEM_ID;
        }
        if (itemId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        goto check_result;
    }
check_result:
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

/* Vtable slot 03 (the node's next()/child accessor) of the user objectives
 * screen's menu node: return the item-info child cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): the other menu-node slot_03 getters, e.g.
 * user_campaign_faction_select_slot_03, are the same single node load and differ
 * only in the class's child offset. */
void *user_objectives_screen_slot_03(void *self) {
    return M2C_FIELD(self, void **, MENU_NODE_CHILD);
}

void *init_objectives_tab_screen(void *screen) {
    M2C_UNK item_object_base_init(void *, s32, s32);
    M2C_UNK item_object_install_text(s32, s32 *);
    M2C_UNK text_load_from_string(s32 *, s32 *);
    M2C_UNK text_free(s32 *);
    extern M2C_UNK g_objectives_tab_screen_vtable;
    extern M2C_UNK objectives_tab_label_path;
    s32 label[3];

    /* Initialize the objectives-tab screen as a base item object (class 84, kind 0):
     * install the tab vtable, clear the cached list widget, mark no id shown, then
     * load the path-style label string and install it as the item's text.
     * NOTE (same execution): init_units_tab_screen and init_score_tab_screen run the
     * same base-init / vtable / load-text / install-text / free / return sequence;
     * this one additionally clears the list slot and sets TEXT_ID_NONE. */
    item_object_base_init(screen, OBJECTIVES_TAB_ITEM_CLASS, 0);
    M2C_FIELD(screen, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_objectives_tab_screen_vtable;
    M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST) = 0;
    M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) = TEXT_ID_NONE;
    text_load_from_string(label, (s32 *)&objectives_tab_label_path);
    item_object_install_text((s32)screen, label);
    text_free(label);
    return screen;
}

void *user_objectives_tab_slot_00(void *screen) {
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_clear_deep();
    extern M2C_UNK g_objectives_tab_screen_vtable;

    /* Non-deleting destructor (vtable slot 0) of the objectives-tab screen: reinstall
     * the objectives-tab vtable, deep-clear the cached user-list widget when present,
     * then run the shared item-object cleanup without freeing the screen block.
     * NOTE (same execution): byte-identical to user_cheats_screen_slot_00 and
     * scripting_macros_timer_time_node_slot_01; user_objectives_tab_slot_01 runs the
     * same teardown plus a trailing effect_free. */
    M2C_FIELD(screen, void **, ITEM_OBJECT_VTABLE) = &g_objectives_tab_screen_vtable;
    if (M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST) != 0) {
        user_list_clear_deep();
    }
    item_object_base_cleanup(screen);
    return screen;
}

/* Deleting destructor (vtable slot 1) of the objectives-tab screen: restore the
 * objectives-tab vtable, deep-clear the cached user-list widget when present, run the
 * shared base item-object reset (item_object_base_cleanup), then free the screen block.
 * SAME EXECUTION: user_objectives_tab_slot_00 is this teardown without the final
 * effect_free, and user_cheats_screen_slot_01 / user_screen_type_slot_01 / the
 * user_store_*_slot_01 family run the same sequence with a different class vtable
 * and cached-list offset. */
void *user_objectives_tab_slot_01(void *screen) {
    M2C_UNK effect_free(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK user_list_clear_deep();
    extern M2C_UNK g_objectives_tab_screen_vtable;
    M2C_FIELD(screen, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_objectives_tab_screen_vtable;
    if (M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST) != 0) {
        user_list_clear_deep(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST));
    }
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma cplusplus on
extern "C" void *get_or_create_objectives_tab_screen(void *parent) {
    /* Get or create the objectives-tab screen cached in the UI state block at
     * slot +80: allocate and set it up with init_objectives_tab_screen when
     * absent, then reconcile parent's next() chain with the screen's down to
     * four levels, emitting menu-tree comparisons and detaching leftover tails.
     * Same execution as get_or_create_slot_76_screen,
     * get_or_create_slot_64_screen, get_or_create_world_view_top_screen,
     * get_or_create_item10_screen, get_or_create_multiplayer_menu_screen,
     * get_or_create_item19_screen, get_or_create_slot_72_screen, get_or_create_units_tab_screen, get_or_create_score_tab_screen
     * and get_or_create_single_player_menu_screen; only the cached slot, effect type and initializer
     * differ. */
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_objectives_tab_screen(void *);
    M2C_UNK menu_tree_compare(void **, void *, M2C_UNK, M2C_UNK);
    M2C_UNK menu_tree_link_tail(void *, void *, M2C_UNK);
    extern M2C_UNK g_objectives_tab_gfx_kind;
    extern M2C_UNK g_ui_state;
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = M2C_FIELD(&g_ui_state, void **, 80);
    if (!screen) {
        screen = effect_alloc(68, &g_objectives_tab_gfx_kind, 44);
        if (screen)
            screen = init_objectives_tab_screen(screen);
    }
    menu_tree_compare((void **)parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((TreeNode *)screen)->next()) {
        if (parent) {
            src_child = ((TreeNode *)parent)->next();
            child = ((TreeNode *)screen)->next();
            menu_tree_compare((void **)src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((TreeNode *)child)->next()) {
                if (src_child) {
                    src_grandchild = ((TreeNode *)src_child)->next();
                    grandchild = ((TreeNode *)child)->next();
                    menu_tree_compare((void **)src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((TreeNode *)grandchild)->next()) {
                        if (src_grandchild) {
                            src_leaf = ((TreeNode *)src_grandchild)->next();
                            leaf = ((TreeNode *)grandchild)->next();
                            menu_tree_compare((void **)src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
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
void objectives_tab_reset_list(void *screen) {
    void *script_info_menu_get_active();
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *, M2C_UNK);

    /* Resets the objectives-tab user list when the tab is closed: with the list
     * present and no user action subcode active, enable index wrap, clear the
     * selection flag, select row 0 and set the shown id to TEXT_ID_NONE so the
     * list is rebuilt the next time the tab opens.
     * NOTE (same execution): the list-present / user-action-subcode-clear guard
     * is shared with user_objectives_tab_slot_09 (same file); the wrap/selection/
     * shown-id reset tail is the standard user-list close reset. No byte-identical
     * whole-function twin is known. */
    if ((M2C_FIELD(screen, void **, OBJECTIVES_TAB_LIST) != NULL) && (M2C_FIELD(script_info_menu_get_active(), s32 *, USER_ACTION_SUBCODE) == 0)) {
        M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, OBJECTIVES_TAB_LIST), void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
        user_list_set_selection_flag(M2C_FIELD(screen, void **, OBJECTIVES_TAB_LIST), 0);
        user_list_set_selection(M2C_FIELD(screen, void **, OBJECTIVES_TAB_LIST), 0, 0, 0);
        M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) = TEXT_ID_NONE;
    }
}

/* Refreshes the objectives tab's user list from the script sprite manager's node
 * list: a skirmish session shows one placeholder item, otherwise each visible node
 * gets a message/sprite pair.  The id cached at +64 avoids rebuilding an unchanged
 * entry.
 * NOTE (same execution): the placeholder and node paths clear and refill the list
 * with the same sequence (only the ids differ); this populate shape is shared with
 * objectives_widget_populate, func_020d27bc, func_020d1244 and user_info_tab_refresh. */
void user_objectives_tab_refresh_list(void *screen) {
    M2C_UNK get_query_state();
    s32 skirmish_result_is_valid();
    void *user_list_add_sprite_item(void *, void *, void *, s32);
    M2C_UNK user_list_add_message_lines(void *, M2C_UNK, M2C_UNK, void *, s32);
    M2C_UNK user_list_clear_deep(s32);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_script_sprite_manager;
    u8 placeholderPos[8];
    u8 nodePos[8];
    s32 appendIndex;
    void *node;
    void *sprite;

    node = M2C_FIELD(&g_script_sprite_manager, void **, 0) + 8;
    get_query_state();
    if (skirmish_result_is_valid() != 0) {
        if (M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) != OBJECTIVES_PLACEHOLDER_ID) {
            user_list_clear_deep(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST));
            make_board_pos(placeholderPos, 8, 0);
            appendIndex = USER_LIST_APPEND;
            user_list_add_message_lines(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST), OBJECTIVES_PLACEHOLDER_ID, 0, placeholderPos, appendIndex);
            M2C_FIELD(placeholderPos, u16 *, FX_BOARD_POS_X) = 0;
            M2C_FIELD(placeholderPos, u16 *, FX_BOARD_POS_Y) = 0;
            sprite = user_list_add_sprite_item(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST), 0, placeholderPos, 0);
            M2C_FIELD(M2C_FIELD(sprite, void **, 4), s16 *, 24) = OBJECTIVES_SPRITE_ID;
            if (M2C_FIELD(sprite, void **, 4) != NULL) {
                M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) = (u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) | 4);
            }
            M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) = OBJECTIVES_PLACEHOLDER_ID;
        }
        return;
    }
    node = M2C_FIELD(node, void **, SCRIPT_SPRITE_NODE_NEXT);
    goto list_test;
list_body:
    if (M2C_FIELD(node, u8 *, SCRIPT_SPRITE_NODE_HIDDEN) == 0) {
        if (M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) == (s32)(M2C_FIELD(node, s32 *, SCRIPT_SPRITE_NODE_ID) + 1)) {
            return;
        }
        user_list_clear_deep(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST));
        make_board_pos(nodePos, 8, 0);
        M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) = (s32)(M2C_FIELD(node, s32 *, SCRIPT_SPRITE_NODE_ID) + 1);
        appendIndex = USER_LIST_APPEND;
        user_list_add_message_lines(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST), M2C_FIELD(node, s32 *, SCRIPT_SPRITE_NODE_ID) + 1, 0, nodePos, appendIndex);
        M2C_FIELD(nodePos, u16 *, FX_BOARD_POS_X) = 0;
        M2C_FIELD(nodePos, u16 *, FX_BOARD_POS_Y) = 0;
        sprite = user_list_add_sprite_item(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST), node, nodePos, 0);
        M2C_FIELD(M2C_FIELD(sprite, void **, 4), s16 *, 24) = OBJECTIVES_SPRITE_ID;
        if (M2C_FIELD(sprite, void **, 4) == NULL) {
            return;
        }
        M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) = (u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 4), u8 *, 0) | 4);
        return;
    }
list_step:
    node = M2C_FIELD(node, void **, SCRIPT_SPRITE_NODE_NEXT);
list_test:
    if (node != NULL) {
        goto list_body;
    }
}

/* Bind the objectives tab's widgets: build the screen, walk its USER_TAB_FLAGS_OBJ
 * item list, cache the objectives list item (id 559) at +60 and install the button
 * or list-input callback selected by the info high nibble, then activate the screen.
 * NOTE (same execution): user_map_tab_slot_08, user_objectives_screen_slot_08,
 * user_store_movies_slot_08 and the other *_slot_08 hooks share this walk-and-wire
 * skeleton; only the ids, destination slots and callbacks differ. */
void user_objectives_tab_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    extern M2C_UNK objectives_tab_button_callback;
    int i;
    extern M2C_UNK objectives_tab_list_input_callback;
    long offset;
    u16 itemId;
    long itemKind;
    void *item;
    void *info;

    user_screen_type_slot_08();
    i = 0;
    if (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT)) {
        offset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
            info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
            if (info != NULL) {
                itemId = M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID);
            } else {
                itemId = USER_TAB_INVALID_ITEM_ID;
            }
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                if (itemId == OBJECTIVES_ITEM_LIST) {
                    M2C_FIELD(screen, void **, OBJECTIVES_TAB_LIST_SLOT) = item;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    itemKind = (u32)(M2C_FIELD(info, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    itemKind = USER_TAB_ITEM_KIND_NONE;
                }
                if (itemKind == OBJECTIVES_ITEM_KIND_BUTTON) {
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &objectives_tab_button_callback;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + offset), void **, USER_TAB_ITEM_ARRAY);
                info = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
                if (info != NULL) {
                    itemKind = (u32)(M2C_FIELD(info, u8 *, USER_TAB_ITEM_FLAGS) << 24) >> 28;
                } else {
                    itemKind = USER_TAB_ITEM_KIND_NONE;
                }
                if ((unsigned)itemKind == OBJECTIVES_ITEM_KIND_LIST) {
                    M2C_FIELD(item, M2C_UNK **, USER_TAB_ITEM_CALLBACK) = &objectives_tab_list_input_callback;
                }
            }
            i++;
            offset += 4;
        } while (i < (u32)M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
    }
    ui_manager_set_active_widget(screen);
}

/* Enter/leave hook (vtable slot 12) of the objectives-tab screen: when `active`
 * is nonzero, reset the objectives list via objectives_tab_reset_list; always
 * report success (1).
 * NOTE (same execution): no byte-identical whole-function twin; shares the
 * enter/leave-hook-returns-1 shape with the other user_*_slot_12 hooks but the
 * callee differs. */
s32 user_objectives_tab_slot_12(s32 screen, s32 active) {
    if (active != 0) {
        objectives_tab_reset_list((void *)screen);
    }
    return 1;
}

/* Per-frame refresh hook for the objectives tab screen: while its user-list
 * widget exists and no user action subcode is active, rebuild the objectives
 * list from the script sprite manager unless that widget is flagged, in which
 * case its shown id falls back to TEXT_ID_NONE.  Then run the shared top-screen
 * pass and clear the global refresh bit. NOTE (same execution): the list/widget
 * guard is shared with objectives_tab_reset_list (same file), and the trailing
 * user_achievements_top_screen_slot_09 call plus refresh-bit clear is shared by
 * every user_*_slot_09 hook (closest: user_lobby_settings_slot_09); no
 * byte-identical whole-function twin is known. */
void user_objectives_tab_slot_09(void *screen) {
    void user_objectives_tab_refresh_list(void *);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    s32 entity_is_flagged(s32);
    u8 *flags;

    if ((M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST) != 0) && (M2C_FIELD(script_info_menu_get_active(), s32 *, USER_ACTION_SUBCODE) == 0)) {
        if (entity_is_flagged(M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_LIST)) == 0) {
            user_objectives_tab_refresh_list(screen);
        } else {
            M2C_FIELD(screen, s32 *, OBJECTIVES_TAB_SHOWN_ID) = TEXT_ID_NONE;
        }
    }
    user_achievements_top_screen_slot_09(screen);
    flags = M2C_FIELD(screen, u8 **, USER_TAB_FLAGS_OBJ);
    *flags &= ~USER_TAB_UI_REFRESH_BIT;
}

/* Objectives tab button callback: forward the click to the shared button-widget
 * input pass and always report 0 (handled).
 * NOTE (same execution): byte-identical to user_map_tab_button_callback,
 * user_score_tab_button_callback and func_020d85c8 (all forward to
 * user_button_widget_handle_input). */
s32 objectives_tab_button_callback(void) {
    s32 user_button_widget_handle_input(void);
    user_button_widget_handle_input();
    return 0;
}

s32 objectives_tab_list_input_callback(void) {
    s32 user_list_widget_handle_input(void);
    s32 inputResult;

    /* Objectives tab list-input callback: relay the shared list-widget input pass and
     * report 1 when it consumed an event, 0 otherwise.
     * NOTE (same execution): the call-then-two-constant-return skeleton matches
     * sound_stream_verify_writable (0/3 instead of 1/0), func_020b38bc,
     * user_join_wifi_game_scroll_callback and campaign_setup_scroll_callback; only
     * the callee and return constants differ. */
    inputResult = user_list_widget_handle_input();
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}
