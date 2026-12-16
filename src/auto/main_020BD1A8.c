/* 28 functions from 0x020BD1A8 to 0x020BE184 (main), found by ds-decomp. */
/* Menu node helpers: build, link and update the four-entry linked UI menus and their callbacks. */
#include "common.h"
#pragma cplusplus on
class BdfNode {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual BdfNode *next();
};
#pragma cplusplus off

#pragma thumb on

#pragma thumb on
/* Rebuild the six category-label rows of the lego-store menu: clear the list, add one
 * text item per slot with its label message id, reset the selection, then push a zero
 * value to the cached node. No other function in the build shares this whole execution;
 * the other menu label refreshers use different row counts and label ids. */
void lego_store_refresh_entry_labels(void *menu) {
    void menu_set_node_value(void *, M2C_UNK);
    s32 user_list_add_text_item(void *, s32, s32, s32);
    void user_list_clear(void);
    void user_list_set_selection(void *, s32, s32, s32);
    void set_widget_text_id(s32, s32);
    s32 slot;

    if (*(void **)((u8 *)menu + LEGO_STORE_TEXT_LIST_ELEMENT) != NULL) {
        user_list_clear();
        slot = 0;
        do {
            s32 labelWidget = user_list_add_text_item(*(void **)((u8 *)menu + LEGO_STORE_TEXT_LIST_ELEMENT), slot, 0, -1);
            switch (slot) {
            case 5:
                set_widget_text_id(labelWidget, LEGO_STORE_LABEL_SLOT_5);
                break;
            case 4:
                set_widget_text_id(labelWidget, LEGO_STORE_LABEL_SLOT_4);
                break;
            case 1:
                set_widget_text_id(labelWidget, LEGO_STORE_LABEL_SLOT_1);
                break;
            case 0:
                set_widget_text_id(labelWidget, LEGO_STORE_LABEL_SLOT_0);
                break;
            case 2:
                set_widget_text_id(labelWidget, LEGO_STORE_LABEL_SLOT_2);
                break;
            case 3:
                set_widget_text_id(labelWidget, LEGO_STORE_LABEL_SLOT_3);
                break;
            }
            slot++;
        } while (slot < 6);
        user_list_set_selection(*(void **)((u8 *)menu + LEGO_STORE_TEXT_LIST_ELEMENT), 0, 0, 0);
    }
    menu_set_node_value(menu, 0);
}
/* Set the pending value on the menu node cached at self+MENU_NODE_TARGET, when one is
 * present; the node's slot_09 hook later copies the pending value into its current value.
 * NOTE (same execution): no byte-identical twin; the null-check-then-call wrappers
 * settings_slot_preview_stop_stream_on_select and magic_menu_set_list share the shape
 * but test a different field and call a different helper. */
void menu_set_node_value(void *self, M2C_UNK value) {
    void menu_node_set_pending_value(void *, M2C_UNK);
    void *node;
    node = M2C_FIELD(self, void **, MENU_NODE_TARGET);
    if (node != NULL) {
        menu_node_set_pending_value(node, value);
    }
}

#pragma cplusplus on
/* Links up to four cached menu nodes from g_item_objects into the item-view
 * chain rooted at the view, emitting a comparison event for each node pair and
 * linking the surviving tail with menu_tree_link_reverse, then marks the view and its
 * linked child dirty. The same three-level m3() tree walk is shared with
 * user_store_concept_art_top_refresh_menu_tree, refresh_skirmish_setup_menu_tree and the equipment/weapon/
 * rewards chain builders, but their node lookups and tails differ, so none of
 * those has identical execution to this function. */
extern "C" void menu_tree_link_chain(M2C_UNK viewArg) {
    void *view = (void *)viewArg;
    void *itemNode;
    void *viewNode;
    s32 collapsed;
    s32 itemIndex;
    void menu_tree_compare(void **, void *, s32, s32);
    void menu_tree_link_reverse(void *, void *, s32);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    extern M2C_UNK g_item_objects;

    viewNode = view;
    itemIndex = *(s32 *)((u8 *)viewNode + ITEM_VIEW_INDEX);
    itemNode = itemIndex < ITEM_VIEW_ITEM_COUNT ? *(void **)((u8 *)&g_item_objects + itemIndex * 4) : NULL;
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, collapsed, 1);
    if (((BdfNode *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto nchain;
    itemNode = ((BdfNode *)itemNode)->next();
    viewNode = ((BdfNode *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, collapsed, 1);
    if (((BdfNode *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b6c;
    itemNode = ((BdfNode *)itemNode)->next();
    viewNode = ((BdfNode *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, collapsed, 1);
    if (((BdfNode *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b2c;
    itemNode = ((BdfNode *)itemNode)->next();
    viewNode = ((BdfNode *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)viewNode, itemNode, collapsed, 1);
    if (((BdfNode *)viewNode)->next() == 0)
        goto tail;
    if (itemNode == NULL)
        goto b1a;
    viewNode = ((BdfNode *)viewNode)->next();
    menu_tree_link_reverse(viewNode, ((BdfNode *)itemNode)->next(), 1);
    goto tail;
b1a:
    viewNode = ((BdfNode *)viewNode)->next();
    menu_tree_link_reverse(viewNode, NULL, 1);
    goto tail;
b2c:
    itemNode = ((BdfNode *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, collapsed, 1);
    if (((BdfNode *)itemNode)->next() != 0)
        menu_tree_link_reverse(((BdfNode *)itemNode)->next(), NULL, 1);
    goto tail;
b6c:
    itemNode = ((BdfNode *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, collapsed, 1);
    if (((BdfNode *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((BdfNode *)itemNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, collapsed, 1);
    if (((BdfNode *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((BdfNode *)itemNode)->next(), NULL, 1);
    goto tail;
nchain:
    itemNode = ((BdfNode *)viewNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, collapsed, 1);
    if (((BdfNode *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((BdfNode *)itemNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, collapsed, 1);
    if (((BdfNode *)itemNode)->next() == 0)
        goto tail;
    itemNode = ((BdfNode *)itemNode)->next();
    collapsed = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare((void **)itemNode, NULL, collapsed, 1);
    if (((BdfNode *)itemNode)->next() == 0)
        goto tail;
    menu_tree_link_reverse(((BdfNode *)itemNode)->next(), NULL, 1);
tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)view + MENU_NODE_DIRTY) = 1;
    itemNode = *(void **)((u8 *)view + 92);
    if (itemNode != NULL)
        *(u8 *)((u8 *)itemNode + MENU_NODE_DIRTY) = 1;
}
#pragma cplusplus off

/* Bind the lego-store screen's UI elements: scan its element list, cache the
 * showcase item and six-row text list, style the category buttons, remember the
 * scroll widget, and install the action/select/scroll callbacks by widget kind.
 * Then link the scroll widget to the text list, refresh the entry labels and set
 * this screen as the active menu node.  The entry-scan shape matches
 * user_campaign_score_slot_08 and equipment_menu_bind_widgets_second_pass, but their
 * ids and callbacks differ, so none has identical execution to this one. */
void user_lego_store_bind_entries(void *screen) {
    void lego_store_refresh_entry_labels(void *);
    s32 user_screen_type_slot_08();
    s32 ui_manager_set_active_widget(void *);
    void start_widget_scaled_transition(void *, s32, s32, s32);
    void scroll_widget_set_linked_list(void *, void *);
    s32 lego_store_action_callback(void *, s32, u16);
    s32 lego_store_select_callback(void *, s32, void *);
    s32 lego_store_scroll_callback(void *, s32, void *);
    s32 byteOffset;
    u32 entryIndex;
    void *scrollElement;
    void *list;
    void *element;
    void *desc;
    u16 descId;
    u32 widgetKind;

    user_screen_type_slot_08();
    list = M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST);
    scrollElement = 0;
    entryIndex = 0;
    if (entryIndex < (u32)M2C_FIELD(list, u8 *, UI_LIST_COUNT)) {
        byteOffset = 0;
        do {
            element = M2C_FIELD((u8 *)list + byteOffset, void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC);
            if (desc)
                descId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            else
                descId = 65535;
            if (descId != 65535) {
                switch (descId) {
                case LEGO_STORE_SHOWCASE_ID:
                    M2C_FIELD(screen, void **, LEGO_STORE_SHOWCASE_ELEMENT) = element;
                    M2C_FIELD(M2C_FIELD(element, void **, UI_ELEMENT_DESC), u8 *, LEGO_STORE_SHOWCASE_FLAG) = 2;
                    break;
                case 26:
                case 48:
                case 49:
                case 50:
                case 51:
                case 52:
                    start_widget_scaled_transition(element, 450, 20, 100);
                    break;
                case LEGO_STORE_TEXT_LIST_ID:
                    M2C_FIELD(screen, void **, LEGO_STORE_TEXT_LIST_ELEMENT) = element;
                    break;
                case LEGO_STORE_SCROLL_ID:
                    scrollElement = element;
                    break;
                }

                element = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST) + byteOffset, void **, UI_LIST_ELEMENT_PTR);
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC);
                if (desc)
                    widgetKind = (u32)(M2C_FIELD(desc, u8 *, 0) << 24) >> 28;
                else
                    widgetKind = UI_WIDGET_KIND_NONE;
                if (widgetKind == UI_WIDGET_KIND_ACTION)
                    M2C_FIELD(element, void **, UI_ELEMENT_STATE) = (void *)&lego_store_action_callback;

                element = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST) + byteOffset, void **, UI_LIST_ELEMENT_PTR);
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC);
                if (desc)
                    widgetKind = (u32)(M2C_FIELD(desc, u8 *, 0) << 24) >> 28;
                else
                    widgetKind = UI_WIDGET_KIND_NONE;
                if (widgetKind == UI_WIDGET_KIND_SELECT)
                    M2C_FIELD(element, void **, UI_ELEMENT_STATE) = (void *)&lego_store_select_callback;

                element = M2C_FIELD((u8 *)M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST) + byteOffset, void **, UI_LIST_ELEMENT_PTR);
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC);
                if (desc)
                    widgetKind = (u32)(M2C_FIELD(desc, u8 *, 0) << 24) >> 28;
                else
                    widgetKind = UI_WIDGET_KIND_NONE;
                if (widgetKind == UI_WIDGET_KIND_SCROLL)
                    M2C_FIELD(element, void **, UI_ELEMENT_STATE) = (void *)&lego_store_scroll_callback;
            }
            list = M2C_FIELD(screen, void **, UI_SCREEN_ELEMENT_LIST);
            entryIndex++;
            byteOffset += 4;
        } while (entryIndex < (u32)M2C_FIELD(list, u8 *, UI_LIST_COUNT));
    }
    if (scrollElement)
        scroll_widget_set_linked_list(scrollElement, M2C_FIELD(screen, void **, LEGO_STORE_TEXT_LIST_ELEMENT));
    lego_store_refresh_entry_labels(screen);
    ui_manager_set_active_widget(screen);
}

/* Handles the lego-store screen item's activation event: when it is a generic
 * kind-0 menu event with flags A/B/C clear and the BUILD_SCENE command, relink the
 * item tree through menu_tree_link_chain and report handled (1). NOTE (same
 * execution): the kind/flag/command dispatch skeleton is shared verbatim with
 * func_020d7dbc, cheats_menu_node_action, user_store_mini_figs_input_handler and user_store_maps_node_action;
 * none is byte-identical because each calls a different chain-rebuild helper. */
s32 lego_store_screen_link_callback(void *event, M2C_UNK menu) {
    void menu_tree_link_chain(M2C_UNK);
    s32 handled;
    u8 flagB;

    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) &&
        (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) &&
            (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == ITEM_VIEW_EVT_BUILD_SCENE)) {
            menu_tree_link_chain(menu);
            handled = 1;
        }
    }
    return handled;
}

/* Likely name: Menu_ResetSelection. Clears the selection field at self+100 when the flag is zero; always returns 1. */
s32 user_lego_store_slot_12(void *self, s32 flag) {
    if (flag == 0) {
        M2C_FIELD(self, s32 *, 100) = 0;
    }
    return 1;
}

#pragma thumb on
/* Handles a lego-store category button click: on activation, read the button's
 * descriptor id and open the matching submenu (weapons, mini-figs, hints,
 * concept art, movies) or relink the menu tree; a missing id returns 0.  It
 * shares the button-info / u16-id switch skeleton with
 * equipment_menu_on_widget_click and user_main_menu_button_handler, but none
 * has identical execution: the dispatched ids and handlers differ. */
s32 lego_store_action_callback(void *button, s32 event, u16 menu) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void weapon_menu_create(s32);                 /* weapon menu */
    void menu_tree_link_chain(M2C_UNK);
    void user_store_build_concept_art_submenu(s32);
    void user_store_build_submenu_49(s32);   /* hints submenu */
    void user_store_maps_build_submenu(s32);                 /* item-59 submenu */
    void user_store_build_mini_figs_submenu(s32);
    void user_store_build_movies_submenu(s32);                 /* movies submenu */
    /* Declared without parameters so the callback's three arguments stay in
     * r0-r2 and the input-mode query can be made without clobbering them. */
    s32 user_button_widget_handle_input(void);
    s32 handled;
    u16 buttonId;
    void *info;

    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((u8 *)button + 4);
        if (info != NULL) {
            buttonId = *(u16 *)((u8 *)info + 2);
        } else {
            buttonId = USER_TAB_INVALID_ITEM_ID;
        }
        if (buttonId == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (buttonId) {
        case LEGO_STORE_BTN_WEAPONS:
            weapon_menu_create((s32)menu);
            hud_set_effect_state_for_ui_state(get_hud_context(), 2);
            break;
        case LEGO_STORE_BTN_MOVIES:
            user_store_build_movies_submenu((s32)menu);
            handled = 1;
            break;
        case LEGO_STORE_BTN_SUBMENU_51:
            user_store_maps_build_submenu((s32)menu);
            handled = 1;
            break;
        case LEGO_STORE_BTN_MINI_FIGS:
            user_store_build_mini_figs_submenu((s32)menu);
            handled = 1;
            break;
        case LEGO_STORE_BTN_CONCEPT_ART:
            user_store_build_concept_art_submenu((s32)menu);
            handled = 1;
            break;
        case LEGO_STORE_BTN_HINTS:
            user_store_build_submenu_49((s32)menu);
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            menu_tree_link_chain(menu);
            handled = 1;
            break;
        }
    }
    return handled;
}
/* Selection callback installed on the lego-store list widget: reads the list widget's
 * input, resolves the highlighted catalogue entry from the cached page and applies its
 * item to the menu node. Returns whether the input was handled. NOTE (same execution):
 * lego_store_scroll_callback resolves the page entry and applies it the same way, but
 * reads scroll-widget input and also clears the HUD effect on accept. */
s32 lego_store_select_callback(void *sourceWidget, s32 eventKind, void *menu) {
    void menu_set_node_value(void *, M2C_UNK);
    s32 user_list_widget_handle_input(void);
    s32 inputResult;
    u8 selectedIndex;
    void *page;
    void *selectedEntry;

    inputResult = user_list_widget_handle_input();
    page = *(void **)((u8 *)menu + LEGO_STORE_TEXT_LIST_ELEMENT);
    selectedIndex = *(u8 *)((u8 *)page + STORE_PAGE_SELECTED_INDEX);
    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && ((u32)selectedIndex < (u8) * (s32 *)((u8 *)page + STORE_PAGE_ENTRY_COUNT))) {
        selectedEntry = *(void **)(*(u8 **)((u8 *)page + STORE_PAGE_ENTRIES) + (selectedIndex * 4));
    } else {
        selectedEntry = NULL;
    }
    menu_set_node_value(menu, *(M2C_UNK *)((u8 *)selectedEntry + STORE_ENTRY_ITEM));
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb on
/* Likely name: Menu_SelectionCallbackB. Alternate selection callback: resolves the
 * selected child node, applies its callback field and resets the sound state.
 * Shares its node-resolution/apply execution with lego_store_select_callback but
 * reads scroll-widget input instead of the generic menu input helper. */
s32 lego_store_scroll_callback(void *sourceWidget, s32 eventKind, void *menu) {
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void menu_set_node_value(void *, M2C_UNK);
    s32 scroll_widget_handle_input(void);
    s32 inputResult;
    u8 selectedIndex;
    void *page;
    void *selectedEntry;

    /* Scroll-widget callback installed on the lego-store category list: reads the
     * scroll widget's input, applies the highlighted catalogue item to the menu
     * node and clears the HUD effect on accept. Returns whether the event was handled.
     * NOTE (same execution): lego_store_select_callback runs the same page-entry
     * resolution and menu_set_node_value apply; it reads the list widget's input
     * helper instead of the scroll widget's and does not reset the HUD effect. */
    inputResult = scroll_widget_handle_input();
    page = *(void **)((u8 *)menu + LEGO_STORE_TEXT_LIST_ELEMENT);
    selectedIndex = *(u8 *)((u8 *)page + STORE_PAGE_SELECTED_INDEX);
    if ((selectedIndex != STORE_PAGE_NO_SELECTION) && ((u32)selectedIndex < (u8) * (s32 *)((u8 *)page + STORE_PAGE_ENTRY_COUNT))) {
        selectedEntry = *(void **)(*(u8 **)((u8 *)page + STORE_PAGE_ENTRIES) + (selectedIndex * 4));
    } else {
        selectedEntry = NULL;
    }
    menu_set_node_value(menu, *(M2C_UNK *)((u8 *)selectedEntry + STORE_ENTRY_ITEM));
    if (inputResult == UI_BTN_RESULT_ACTIVATE) {
        hud_set_effect_state_for_ui_state(get_hud_context(), 0);
    }
    if (inputResult != 0) {
        return 1;
    }
    return 0;
}

/* Vtable slot 09 (menu close) of the lego-store screen: look up the selected
 * menu child twice (the first result is discarded but kept for byte matching),
 * build its screen point and hand it to the set-position method of the showcase
 * panel cached at LEGO_STORE_SHOWCASE_ELEMENT, then run the shared top-screen
 * close handler and clear MENU_NODE_STATE_DIRTY. NOTE (same execution): no
 * byte-identical whole-function twin; the leading discarded child lookup and the
 * trailing state-flag clear are skipped by the other user_*_slot_09 close hooks
 * (user_single_player_menu_slot_09, user_multiplayer_menu_slot_09), while the
 * point2d -> vtable+16 notify pattern itself is shared by all of them. */
void user_lego_store_menu_close(void *screen) {
    s32 menu_tree_get_selected_child(void *);
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    void menu_element_get_screen_point(s32, void *);
    void point2d_init(void *);
    u8 screenPoint[8];
    void **showcaseWidget;

    menu_tree_get_selected_child(screen);
    if (M2C_FIELD(screen, void ***, LEGO_STORE_SHOWCASE_ELEMENT) != NULL) {
        point2d_init(screenPoint);
        menu_element_get_screen_point(menu_tree_get_selected_child(screen), screenPoint);
        showcaseWidget = M2C_FIELD(screen, void ***, LEGO_STORE_SHOWCASE_ELEMENT);
        M2C_FIELD(*showcaseWidget, void (**)(void **, void *), UI_WIDGET_VT_SET_POSITION)(showcaseWidget, screenPoint);
    }
    user_achievements_top_screen_slot_09(screen);
    *M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS) &= ~MENU_NODE_STATE_DIRTY;
}

/* vtable slot_01 (deleting) destructor for the lego-store menu node: clear the
 * resource-detail widget at +60, run the shared item-object teardown, then free
 * the effect-allocated object itself.
 * NOTE (same execution): byte-identical to user_achievements_slot_01; each type's
 * slot_00 runs the same two teardown calls without the trailing effect_free. */
s32 user_lego_store_slot_01(s32 self) {
    M2C_UNK effect_free(s32);
    M2C_UNK resource_detail_widget_clear_thunk(s32);
    M2C_UNK item_object_base_cleanup(s32);
    resource_detail_widget_clear_thunk(self + 60);
    item_object_base_cleanup(self);
    effect_free(self);
    return self;
}

/* Likely name: Menu_GetNodeValue. Returns the node value at self+92. */
s32 user_lego_store_get_node_value(void *self) {
    /* Vtable slot 03 (next()/node-value accessor) of the lego-store top menu node:
     * return the live menu node value at LEGO_STORE_TOP_NODE_VALUE (+92).
     * NOTE (same execution): the other menu-node slot_03 getters are the same single
     * load, differing only in the class's node offset and value type. */
    return M2C_FIELD(self, s32 *, LEGO_STORE_TOP_NODE_VALUE);
}

/* Likely name: Menu_Destructor. Destroys the menu object (resource_detail_widget_clear_thunk/item_object_base_cleanup) without freeing it. */
s32 user_lego_store_slot_00(s32 self) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK resource_detail_widget_clear_thunk(s32);
    /* Plain (non-deleting) vtable slot_00 destructor of the lego-store menu item object:
     * clear the resource-detail widget at +60, run the shared item-object teardown,
     * and return the object without freeing the effect allocation holding it.
     * NOTE (same execution): byte-identical to user_achievements_slot_00;
     * user_lego_store_slot_01 is the same teardown plus a trailing effect_free. */
    resource_detail_widget_clear_thunk(self + 60);
    item_object_base_cleanup(self);
    return self;
}

/* Constructs the class-29 lego-store top menu node: base-inits the item object,
 * installs g_lego_store_top_node_vtable, clears the child and widget slots and
 * seeds the node value and pending value to 6.
 * NOTE (same execution): user_join_wifi_game_node_init, main_menu_node_init and
 * item_info_node_init share the install-vtable / clear-fields / return-self
 * skeleton; only the class id, vtable and cleared fields differ. */
void *user_lego_store_top_node_init(void *node) {
    extern M2C_UNK g_lego_store_top_node_vtable;

    item_object_base_init(node, LEGO_STORE_TOP_NODE_CLASS, 0);
    M2C_FIELD(node, M2C_UNK **, MENU_ITEM_VTABLE) = &g_lego_store_top_node_vtable;
    M2C_FIELD(node, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_TIME_WIDGET) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_COMPLETION_WIDGET) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_POINTS_WIDGET) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_TOP_SLOT_B) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_COUNT_A_WIDGET) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_COUNT_B_WIDGET) = 0;
    M2C_FIELD(node, s32 *, LEGO_STORE_TOP_NODE_VALUE) = 6;
    M2C_FIELD(node, s32 *, LEGO_STORE_TOP_PENDING_VALUE) = 6;
    return node;
}

/* Loads the "UI\\FE\\LegoStoreTop.bin" title into a temporary text buffer,
 * installs it on the menu item object and frees the buffer. Same execution as
 * user_create_new_profile_slot_06 and user_profile_select_slot_06. */
void user_lego_store_top_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_lego_store_top_text_path;
    M2C_UNK titleText[3];

    text_load_from_string(titleText, &g_lego_store_top_text_path);
    item_object_install_text(itemObject, titleText);
    text_free(titleText);
}

#pragma thumb on
#pragma cplusplus on
/* Creates a fresh four-level menu node chain and links it after the parent chain.
 * Reuses pooled item object 29 when free (calling f1() on it), otherwise allocates
 * a 100-byte node via effect_alloc and initialises it with user_lego_store_top_node_init (installs
 * the menu-node vtable and clears the +60..+96 fields).
 * Same execution as splash_effect_create, get_or_create_item28_screen, get_or_create_main_menu_screen,
 * get_or_create_multiplayer_menu_screen, menu_clone_node_chain, menu_item_create_and_link,
 * get_or_create_item10_screen, get_or_create_user_pause_menu_node, score_screen_node_add,
 * legal_splash_effect_create, hellbent_splash_effect_create and splash_wb_effect_create:
 * the four-level {next, menu_tree_compare, next} walk is identical; only the
 * pooled slot id, allocation size/type, node initializer and +92/+120 setup differ. */
extern "C" void *func_020bd814(void *parent) {
    void *get_item_object(int);
    void *effect_alloc(int, void *, int);
    void *user_lego_store_top_node_init(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    extern M2C_UNK data_0214ce2c;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *newNode;

    newNode = get_item_object(29);
    if (newNode) {
        if (newNode) {
            ((BdfNode *)newNode)->f1();
        }
        newNode = 0;
    }
    if (!newNode) {
        newNode = effect_alloc(100, &data_0214ce2c, 70);
        if (newNode)
            newNode = user_lego_store_top_node_init(newNode);
    }
    menu_tree_compare(parent, newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((BdfNode *)newNode)->next()) {
        if (parent) {
            src1 = ((BdfNode *)parent)->next();
            dst1 = ((BdfNode *)newNode)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((BdfNode *)dst1)->next()) {
                if (src1) {
                    src2 = ((BdfNode *)src1)->next();
                    dst2 = ((BdfNode *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((BdfNode *)dst2)->next()) {
                        if (src2) {
                            src3 = ((BdfNode *)src2)->next();
                            dst3 = ((BdfNode *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((BdfNode *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((BdfNode *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((BdfNode *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((BdfNode *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((BdfNode *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((BdfNode *)dst3)->next()) {
                                menu_tree_link_tail(((BdfNode *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((BdfNode *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((BdfNode *)dst2)->next()) {
                        dst3 = ((BdfNode *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((BdfNode *)dst3)->next()) {
                            menu_tree_link_tail(((BdfNode *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((BdfNode *)newNode)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((BdfNode *)dst1)->next()) {
                dst2 = ((BdfNode *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((BdfNode *)dst2)->next()) {
                    dst3 = ((BdfNode *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((BdfNode *)dst3)->next()) {
                        menu_tree_link_tail(((BdfNode *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return newNode;
}
#pragma cplusplus off
/* Vtable slot-01 destructor for the lego-store top menu item: run the shared
 * item-object teardown, then free the item's effect block and return it.
 * NOTE (same execution): user_units_tab_slot_01, user_score_tab_slot_01 and
 * user_pause_menu_top_screen_slot_01 are byte-identical to this function. */
s32 user_lego_store_top_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

/* Likely name: Menu_BindFields. Scans the entry list at self+28 and stores the entries with ids 27/836/833/40/36/42/41/44 in the corresponding self fields. */
void user_lego_store_top_slot_08(void *self) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    u32 index;
    u32 offset;
    u16 widgetId;
    void *widget;
    void *node;

    /* Cache the eight top-screen elements by descriptor id: ids 36/42/41/833/836
       fill the points, time, completion and counter text widgets read by
       lego_store_top_update_text, ids 27/40/44 fill the remaining menu fields.
       Then activate the screen through ui_manager_set_active_widget. NOTE (same execution):
       user_campaign_briefing_top_screen_slot_08 and
       user_pause_menu_top_bind_item_info_widgets use the same walk-and-cache skeleton,
       but their ids, fields and callbacks differ, so neither is a byte-identical twin. */
    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(self, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        offset = 0;
        do {
            widget = M2C_FIELD((u8 *)M2C_FIELD(self, void **, UI_SCREEN_ELEMENT_LIST) + offset, void **, UI_LIST_ELEMENT_PTR);
            node = M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR);
            if (node != NULL) {
                widgetId = M2C_FIELD(node, u16 *, UI_DESC_ID);
            } else {
                widgetId = LEGO_STORE_TOP_INVALID_ID;
            }
            if (widgetId != LEGO_STORE_TOP_INVALID_ID) {
                switch (widgetId) {
                case LEGO_STORE_TOP_ID_SLOT_B:
                    M2C_FIELD(self, void **, LEGO_STORE_TOP_SLOT_B) = widget;
                    break;
                case LEGO_STORE_TOP_ID_COUNT_B:
                    M2C_FIELD(self, void **, LEGO_STORE_COUNT_B_WIDGET) = widget;
                    break;
                case LEGO_STORE_TOP_ID_COUNT_A:
                    M2C_FIELD(self, void **, LEGO_STORE_COUNT_A_WIDGET) = widget;
                    break;
                case LEGO_STORE_TOP_ID_SLOT_A:
                    M2C_FIELD(self, void **, LEGO_STORE_TOP_SLOT_A) = widget;
                    break;
                case LEGO_STORE_TOP_ID_POINTS:
                    M2C_FIELD(self, void **, LEGO_STORE_POINTS_WIDGET) = widget;
                    break;
                case LEGO_STORE_TOP_ID_TIME:
                    M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET) = widget;
                    break;
                case LEGO_STORE_TOP_ID_COMPLETION:
                    M2C_FIELD(self, void **, LEGO_STORE_COMPLETION_WIDGET) = widget;
                    break;
                case LEGO_STORE_TOP_ID_SLOT_C:
                    M2C_FIELD(self, void **, LEGO_STORE_TOP_SLOT_C) = widget;
                    break;
                }
            }
            index += 1;
            offset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(self, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    ui_manager_set_active_widget(self);
}

/* Store value in a lego-store top menu node's pending-value word (+96); the
 * node's slot_09 hook later copies it into the current value (+92).
 * menu_set_node_value is the screen-side wrapper that calls this. NOTE (same
 * execution): this is a bare field store with no byte-identical twin. */
void menu_node_set_pending_value(void *node, s32 value) {
    M2C_FIELD(node, s32 *, LEGO_STORE_TOP_PENDING_VALUE) = value;
}

/* Computes the overall collection completion percentage: counts owned catalog
 * entries (from the category/item lists and the four catalog-object classes)
 * plus completed skirmish scenarios, then returns completed*100/total. */
s32 get_completion_percent(void) {
    void gfx_list_init(void *, void *, s32, s32);
    void gfx_list_clear(void *);
    void list_populate_from_global(void *);
    void build_item_group_list(void *, void *);
    void ptr_array_slot_00(void *);
    void *get_catalog_object(s32);
    void *get_item_catalog_object(void *);
    s32 collection_game_is_featured(u16);
    s32 catalog_id_is_collectible_map(u16);
    s32 collection_contains_item(s32, void *, s32);
    s32 is_object_registered(s32, void *);
    s32 skirmish_item_excluded_from_collection(s32);
    void *get_overlay_item(s32);
    extern s32 data_0214ce2c;
    extern s32 g_collection_manager;
    extern s32 data_02156d04[];
    u32 categoryList[9], itemList[9];
    s32 completed = 0, total = 0, i, j, skirmishCount;
    void *entry, *item;
    gfx_list_init(categoryList, &data_0214ce2c, 219, 1);
    gfx_list_init(itemList, &data_0214ce2c, 220, 1);
    gfx_list_clear(categoryList);
    list_populate_from_global(categoryList);
    for (i = 0; i < (s32)categoryList[2]; i++) {
        entry = ((void **)categoryList[1])[i];
        gfx_list_clear(itemList);
        build_item_group_list(entry, itemList);
        for (j = 0; j < (s32)itemList[2]; j++) {
            item = ((void **)itemList[1])[j];
            total++;
            if ((*(s32(**)(void *))(*(u32 *)item + 8))(item))
                completed++;
        }
    }
    for (i = 0; i < 551; i++) {
        entry = get_catalog_object(i);
        if (M2C_FIELD(M2C_FIELD(entry, void **, 4), u8 *, 8) == 2 && M2C_FIELD(M2C_FIELD(entry, void **, 8), u8 *, 92) == 11 &&
            collection_game_is_featured(M2C_FIELD(M2C_FIELD(get_item_catalog_object(entry), void **, 4), u16 *, 4))) {
            total++;
            if (collection_contains_item(g_collection_manager, entry, 0) && is_object_registered(g_collection_manager, entry))
                completed++;
        }
    }
    for (i = 0; i < 551; i++) {
        entry = get_catalog_object(i);
        if (M2C_FIELD(M2C_FIELD(entry, void **, 4), u8 *, 8) == 2 &&
            (item = M2C_FIELD(entry, void **, 8), M2C_FIELD(item, u8 *, 92) == 2) && M2C_FIELD(item, u8 *, 107)) {
            total++;
            if (collection_contains_item(g_collection_manager, entry, 0))
                completed++;
        }
    }
    for (i = 0; i < 551; i++) {
        entry = get_catalog_object(i);
        if (M2C_FIELD(M2C_FIELD(entry, void **, 4), u8 *, 8) == 2 && M2C_FIELD(M2C_FIELD(entry, void **, 8), u8 *, 92) == 4) {
            total++;
            if (collection_contains_item(g_collection_manager, entry, 0))
                completed++;
        }
    }
    for (i = 0; i < 551; i++) {
        entry = get_catalog_object(i);
        item = M2C_FIELD(entry, void **, 4);
        if (M2C_FIELD(item, u8 *, 8) == 2 && M2C_FIELD(M2C_FIELD(entry, void **, 8), u8 *, 92) == 5 &&
            catalog_id_is_collectible_map(M2C_FIELD(item, u16 *, 4))) {
            total++;
            if (collection_contains_item(g_collection_manager, entry, 0))
                completed++;
        }
    }
    skirmishCount = data_02156d04[0];
    for (i = 0; i < skirmishCount; i++) {
        if (!skirmish_item_excluded_from_collection(i)) {
            total++;
            if (M2C_FIELD(get_overlay_item(i), u8 *, 39))
                completed++;
        }
    }
    ptr_array_slot_00(itemList);
    ptr_array_slot_00(categoryList);
    return completed * 100 / total;
}

#pragma thumb on
/* Refreshes the lego-store top menu's text widgets: when refresh is set it formats
 * spendable points, a completion percentage, an elapsed mm:ss time (written twice)
 * and two collected/total collection counters into the cached widgets. No other
 * function updates this exact set of fields; the other menu "update text" slots
 * (user_store_maps_refresh_tab / user_store_concept_art_rebuild_item_list) only fill a single message-233 widget. */
s32 lego_store_top_update_text(void *self, s32 refresh) {
    void text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    s32 get_spendable_points(void *), get_total_play_seconds(void *), get_completion_percent();
    void text_build_message(void *, s32, void *, ...);
    void set_widget_text_object(void *, void *), set_widget_text(void *, void *);
    void count_all_playable_character_items(u8 *, u8 *), count_reward_items(u8 *, u8 *);
    s32 text_format(char *, const char *, ...);
    extern M2C_UNK lego_store_fmt_int, lego_store_fmt_time, lego_store_fmt_ratio;
    u8 text[12];
    char countAText[6], countBText[6];
    u8 countANum, countADen, countBNum, countBDen;
    u32 rawValue;
    s32 seconds;
    if (refresh) {
        text_init(text);
        if (M2C_FIELD(self, void **, LEGO_STORE_POINTS_WIDGET)) {
            rawValue = get_spendable_points(M2C_FIELD(self, void **, LEGO_STORE_POINTS_WIDGET));
            text_build_message(text, 233, &lego_store_fmt_int, rawValue);
            set_widget_text_object(M2C_FIELD(self, void **, LEGO_STORE_POINTS_WIDGET), text);
        }
        if (M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET)) {
            rawValue = get_total_play_seconds(M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET));
            seconds = (s64)(u32)rawValue % 60;
            text_build_message(text, 235, &lego_store_fmt_time, (s32)(((s64)(u32)rawValue - seconds) / 60), seconds);
            set_widget_text_object(M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET), text);
        }
        if (M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET)) {
            rawValue = get_total_play_seconds(M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET));
            seconds = (s64)(u32)rawValue % 60;
            text_build_message(text, 235, &lego_store_fmt_time, (s32)(((s64)(u32)rawValue - seconds) / 60), seconds);
            set_widget_text_object(M2C_FIELD(self, void **, LEGO_STORE_TIME_WIDGET), text);
        }
        if (M2C_FIELD(self, void **, LEGO_STORE_COMPLETION_WIDGET)) {
            rawValue = get_completion_percent(self);
            text_build_message(text, 234, &lego_store_fmt_int, rawValue);
            set_widget_text_object(M2C_FIELD(self, void **, LEGO_STORE_COMPLETION_WIDGET), text);
        }
        count_all_playable_character_items(&countANum, &countADen);
        count_reward_items(&countBNum, &countBDen);
        if (M2C_FIELD(self, void **, LEGO_STORE_COUNT_A_WIDGET)) {
            text_format(countAText, (char *)&lego_store_fmt_ratio, countANum, countADen);
            set_widget_text(M2C_FIELD(self, void **, LEGO_STORE_COUNT_A_WIDGET), countAText);
        }
        if (M2C_FIELD(self, void **, LEGO_STORE_COUNT_B_WIDGET)) {
            text_format(countBText, (char *)&lego_store_fmt_ratio, countBNum, countBDen);
            set_widget_text(M2C_FIELD(self, void **, LEGO_STORE_COUNT_B_WIDGET), countBText);
        }
        text_free((M2C_UNK *)text);
    }
    return 1;
}
/* Vtable slot 09 of the lego-store top menu node: publish a staged menu value into
 * the live one when it changed, forward the refresh to the shared achievements
 * top-screen hook, then clear the element-list refresh flag raised by slot_08.
 * NOTE (same execution): user_rewards_slideshow_slot_09, user_credits_slot_09,
 * user_campaign_score_slot_09 and user_achievements_slot_09 share the trailing
 * user_achievements_top_screen_slot_09 -> clear-list-flag sequence; this one adds
 * the pending-value publish at the front. */
void user_lego_store_top_slot_09(void *topNode) {
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    s32 pendingValue;
    u8 *listFlags;

    pendingValue = M2C_FIELD(topNode, s32 *, LEGO_STORE_TOP_PENDING_VALUE);
    if (pendingValue != M2C_FIELD(topNode, s32 *, LEGO_STORE_TOP_NODE_VALUE)) {
        M2C_FIELD(topNode, s32 *, LEGO_STORE_TOP_NODE_VALUE) = pendingValue;
    }
    user_achievements_top_screen_slot_09(topNode);
    listFlags = M2C_FIELD(topNode, u8 **, UI_SCREEN_ELEMENT_LIST);
    *listFlags &= ~UI_LIST_FLAG_REFRESH_PENDING;
}

/* Likely name: Menu_Destructor2. Destroys the second menu variant through item_object_base_cleanup. */
s32 user_lego_store_top_slot_00(s32 self) {
    M2C_UNK item_object_base_cleanup();
    item_object_base_cleanup();
    return self;
}

/* Base-initialize an 88-byte menu-item tree node as item-object class 30 / kind 0,
 * install its 13-slot user-screen callback vtable, clear the cached widget and
 * handle words, and return the node.
 * NOTE (same execution): init_achievements_cursor and the other item-object
 * constructors share the base-init / vtable-install / clear outline, but no
 * byte-identical twin clears exactly this field set. */
void *menu_item_node_init(void *node) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_menu_item_node_vtable;

    item_object_base_init(node, MENU_ITEM_NODE_CLASS, MENU_ITEM_NODE_KIND);
    M2C_FIELD(node, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_menu_item_node_vtable;
    M2C_FIELD(node, s32 *, MENU_ITEM_NODE_WIDGET) = 0;
    M2C_FIELD(node, s32 *, MENU_ITEM_NODE_HANDLE) = 0;
    return node;
}

/* Load the lobby-settings screen title ("UI\FE\LobbySettings.bin") into a temporary
 * TextBuffer, install it on the item object as its deferred text effect and free the
 * temporary buffer.
 * NOTE (same execution): byte-identical to user_options_slot_06,
 * user_stats_screen_slot_06, user_campaign_briefing_slot_06 and
 * user_customize_army_slot_06; only the path differs. */
void user_lobby_settings_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_lobby_settings_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_lobby_settings_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

s32 user_lobby_settings_slot_00(s32 itemObject) {
    M2C_UNK item_object_base_cleanup();
    /* Vtable slot 00 (non-deleting destructor) of the lobby-settings item object:
     * run the shared item-object base teardown (item_object_base_cleanup) and
     * return the object unchanged; does not free the object block. The no-argument
     * item_object_base_cleanup() call relies on the caller's value still being in
     * r0; it still receives `itemObject`.
     * NOTE (same execution): byte-identical to user_units_tab_slot_00,
     * user_achievements_top_screen_slot_00, user_screen_type_slot_00,
     * user_score_tab_slot_00 and the other user_*_slot_00 / item-screen
     * non-deleting destructors that call item_object_base_cleanup; the deleting
     * slot-01 variants add a trailing effect_free. */
    item_object_base_cleanup();
    return itemObject;
}

/* Deleting vtable slot 1 of the lobby-settings item object: run the base
 * item-object teardown (slot 0) to release owned children, free the object block
 * with effect_free, then return the same pointer.
 * NOTE (same execution): byte-identical to user_units_tab_slot_01,
 * user_score_tab_slot_01, user_pause_menu_top_screen_slot_01 and the other
 * user_*_slot_01 destructors; user_lobby_settings_slot_00 runs the same base
 * teardown without the effect_free. */
s32 user_lobby_settings_slot_01(s32 self) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(self);
    return self;
}

#pragma thumb on
#pragma cplusplus on
/* Creates a four-level node chain rooted at pooled item object 30 (g_item_objects+120),
 * reusing it when free or allocating an 88-byte node via menu_item_node_init, then links
 * the new chain after the parent chain with menu_tree_link_tail.
 * Same execution as func_020bd814 and the rest of the menu-node chain-builder family
 * (splash_effect_create, get_or_create_item28_screen, get_or_create_multiplayer_menu_screen, ...):
 * the four-level {next, menu_tree_compare, next} walk is identical; only the pooled
 * slot id, allocation size/type and node initializer differ. */
extern "C" void *menu_create_item_node_chain(void *parent) {
    void *effect_alloc(int, void *, int);
    void *menu_item_node_init(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    extern M2C_UNK data_0214cec8;
    extern M2C_UNK g_item_objects;
    void *parentNext1, *parentNext2, *parentNext3, *chainNext1, *chainNext2, *chainNext3, *chainNext4, *itemNode;

    itemNode = M2C_FIELD(&g_item_objects, void **, 120);
    if (!itemNode) {
        itemNode = effect_alloc(88, &data_0214cec8, 43);
        if (itemNode)
            itemNode = menu_item_node_init(itemNode);
    }
    menu_tree_compare(parent, itemNode, M2C_FIELD(itemNode, u8 *, 16) == 0, 0);
    if (((BdfNode *)itemNode)->next()) {
        if (parent) {
            parentNext1 = ((BdfNode *)parent)->next();
            chainNext1 = ((BdfNode *)itemNode)->next();
            menu_tree_compare(parentNext1, chainNext1, M2C_FIELD(chainNext1, u8 *, 16) == 0, 0);
            if (((BdfNode *)chainNext1)->next()) {
                if (parentNext1) {
                    parentNext2 = ((BdfNode *)parentNext1)->next();
                    chainNext2 = ((BdfNode *)chainNext1)->next();
                    menu_tree_compare(parentNext2, chainNext2, M2C_FIELD(chainNext2, u8 *, 16) == 0, 0);
                    if (((BdfNode *)chainNext2)->next()) {
                        if (parentNext2) {
                            parentNext3 = ((BdfNode *)parentNext2)->next();
                            chainNext3 = ((BdfNode *)chainNext2)->next();
                            menu_tree_compare(parentNext3, chainNext3, M2C_FIELD(chainNext3, u8 *, 16) == 0, 0);
                            if (((BdfNode *)chainNext3)->next()) {
                                if (parentNext3) {
                                    chainNext4 = ((BdfNode *)chainNext3)->next();
                                    menu_tree_link_tail(chainNext4, ((BdfNode *)parentNext3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((BdfNode *)chainNext3)->next(), 0, 0);
                                }
                            }
                        } else {
                            chainNext3 = ((BdfNode *)chainNext2)->next();
                            menu_tree_compare(0, chainNext3, M2C_FIELD(chainNext3, u8 *, 16) == 0, 0);
                            if (((BdfNode *)chainNext3)->next()) {
                                menu_tree_link_tail(((BdfNode *)chainNext3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    chainNext2 = ((BdfNode *)chainNext1)->next();
                    menu_tree_compare(0, chainNext2, M2C_FIELD(chainNext2, u8 *, 16) == 0, 0);
                    if (((BdfNode *)chainNext2)->next()) {
                        chainNext3 = ((BdfNode *)chainNext2)->next();
                        menu_tree_compare(0, chainNext3, M2C_FIELD(chainNext3, u8 *, 16) == 0, 0);
                        if (((BdfNode *)chainNext3)->next()) {
                            menu_tree_link_tail(((BdfNode *)chainNext3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            chainNext1 = ((BdfNode *)itemNode)->next();
            menu_tree_compare(0, chainNext1, M2C_FIELD(chainNext1, u8 *, 16) == 0, 0);
            if (((BdfNode *)chainNext1)->next()) {
                chainNext2 = ((BdfNode *)chainNext1)->next();
                menu_tree_compare(0, chainNext2, M2C_FIELD(chainNext2, u8 *, 16) == 0, 0);
                if (((BdfNode *)chainNext2)->next()) {
                    chainNext3 = ((BdfNode *)chainNext2)->next();
                    menu_tree_compare(0, chainNext3, M2C_FIELD(chainNext3, u8 *, 16) == 0, 0);
                    if (((BdfNode *)chainNext3)->next()) {
                        menu_tree_link_tail(((BdfNode *)chainNext3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return itemNode;
}
#pragma cplusplus off
