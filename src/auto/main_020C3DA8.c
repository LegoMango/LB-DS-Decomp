/* 23 functions from 0x020C3DA8 to 0x020C4D5C (main), found by ds-decomp. */
#include "common.h"
extern void *g_item_objects[];
#pragma cplusplus on
/* First four slots of the shared menu-tree node vtable; slot 3 (m3) is next(). */
struct VtblC3DA8 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

#pragma thumb on

#pragma cplusplus on
extern "C" void *get_or_create_single_player_menu_screen(void *parent) {
    void *effect_alloc(int, void *, int);
    void *init_single_player_menu_screen(void *);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(void *, void *, int);
    int get_or_create_menu_child(void);
    extern M2C_UNK g_single_player_menu_alloc_tag;
    extern char g_cached_menu_screens[];
    void *parentNext1, *parentNext2, *parentNext3;
    void *screenNext1, *screenNext2, *screenNext3, *screenNext4;
    void *screen;
    /* Get or create the cached single-player menu screen (g_cached_menu_screens+88,
     * single-player callbacks in g_single_player_menu_node_vtable), attach it under parent and
     * compare/graft up to four levels of m3() child chains.
     * Same execution as get_or_create_multiplayer_menu_screen,
     * get_or_create_item19_screen, get_or_create_credits_item_view and the
     * other get_or_create_* screen builders: only the cached slot, effect
     * size/type and initializer differ. */
    screen = *(void **)(g_cached_menu_screens + 88);
    if (!screen) {
        screen = effect_alloc(68, &g_single_player_menu_alloc_tag, 51);
        if (screen)
            screen = init_single_player_menu_screen(screen);
    } else {
        M2C_FIELD(screen, int *, MENU_NODE_CHILD) = ((int (*)(int))get_or_create_menu_child)(0);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblC3DA8 *)screen)->m3()) {
        if (parent) {
            parentNext1 = ((VtblC3DA8 *)parent)->m3();
            screenNext1 = ((VtblC3DA8 *)screen)->m3();
            menu_tree_compare(parentNext1, screenNext1, M2C_FIELD(screenNext1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblC3DA8 *)screenNext1)->m3()) {
                if (parentNext1) {
                    parentNext2 = ((VtblC3DA8 *)parentNext1)->m3();
                    screenNext2 = ((VtblC3DA8 *)screenNext1)->m3();
                    menu_tree_compare(parentNext2, screenNext2, M2C_FIELD(screenNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblC3DA8 *)screenNext2)->m3()) {
                        if (parentNext2) {
                            parentNext3 = ((VtblC3DA8 *)parentNext2)->m3();
                            screenNext3 = ((VtblC3DA8 *)screenNext2)->m3();
                            menu_tree_compare(parentNext3, screenNext3, M2C_FIELD(screenNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblC3DA8 *)screenNext3)->m3()) {
                                if (parentNext3) {
                                    screenNext4 = ((VtblC3DA8 *)screenNext3)->m3();
                                    menu_tree_link_tail(screenNext4, ((VtblC3DA8 *)parentNext3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblC3DA8 *)screenNext3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            screenNext3 = ((VtblC3DA8 *)screenNext2)->m3();
                            menu_tree_compare(0, screenNext3, M2C_FIELD(screenNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblC3DA8 *)screenNext3)->m3()) {
                                menu_tree_link_tail(((VtblC3DA8 *)screenNext3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    screenNext2 = ((VtblC3DA8 *)screenNext1)->m3();
                    menu_tree_compare(0, screenNext2, M2C_FIELD(screenNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblC3DA8 *)screenNext2)->m3()) {
                        screenNext3 = ((VtblC3DA8 *)screenNext2)->m3();
                        menu_tree_compare(0, screenNext3, M2C_FIELD(screenNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblC3DA8 *)screenNext3)->m3()) {
                            menu_tree_link_tail(((VtblC3DA8 *)screenNext3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            screenNext1 = ((VtblC3DA8 *)screen)->m3();
            menu_tree_compare(0, screenNext1, M2C_FIELD(screenNext1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblC3DA8 *)screenNext1)->m3()) {
                screenNext2 = ((VtblC3DA8 *)screenNext1)->m3();
                menu_tree_compare(0, screenNext2, M2C_FIELD(screenNext2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblC3DA8 *)screenNext2)->m3()) {
                    screenNext3 = ((VtblC3DA8 *)screenNext2)->m3();
                    menu_tree_compare(0, screenNext3, M2C_FIELD(screenNext3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblC3DA8 *)screenNext3)->m3()) {
                        menu_tree_link_tail(((VtblC3DA8 *)screenNext3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

/* Handles the single-player menu screen item's activation event: when it is a
 * generic kind-0 menu event with flags A/B/C clear and the BUILD_SCENE command,
 * refresh the owning menu-tree view through refresh_view_menu_tree and report
 * handled (1). NOTE (same execution): the kind/flag/command dispatch skeleton is
 * shared verbatim with func_020d7dbc, cheats_menu_node_action, user_store_mini_figs_input_handler,
 * user_store_maps_node_action and lego_store_screen_link_callback; none is
 * byte-identical because each calls a different chain-rebuild helper. */
s32 single_player_menu_node_action(void *event, M2C_UNK menu) {
    M2C_UNK refresh_view_menu_tree(M2C_UNK);
    s32 handled;
    u8 flagB;

    handled = 0;
    if ((M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) &&
        (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0)) {
        flagB = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
        if ((flagB == 0) && ((flagB != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) &&
            (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == ITEM_VIEW_EVT_BUILD_SCENE)) {
            refresh_view_menu_tree(menu);
            handled = 1;
        }
    }
    return handled;
}

/* Bind the single-player menu's action/showcase elements from its descriptor list. */
void user_single_player_menu_slot_08(void *menu) {
    void user_screen_type_slot_08(void);
    void ui_manager_set_active_widget(void *);
    void start_widget_scaled_transition(void *, s32, s32, s32);
    extern M2C_UNK user_single_player_menu_button_handler;
    u32 index;
    u32 entryOffset;
    u16 descId;
    u32 kind;
    void *element;
    void *desc;

    user_screen_type_slot_08();
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT)) {
        entryOffset = 0;
        do {
            element = M2C_FIELD((M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST) + entryOffset), void **, UI_LIST_ELEMENT_PTR);
            desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
            if (desc != NULL)
                descId = M2C_FIELD(desc, u16 *, UI_DESC_ID);
            else
                descId = SINGLE_PLAYER_MENU_INVALID_ID;
            if (descId != SINGLE_PLAYER_MENU_INVALID_ID) {
                if (descId == SINGLE_PLAYER_MENU_CMD_EQUIPMENT || descId == SINGLE_PLAYER_MENU_CMD_SUBMENU)
                    goto start_transition;
                if (descId != SINGLE_PLAYER_MENU_SHOWCASE_ID)
                    goto after_dispatch;
                M2C_FIELD(menu, void **, SINGLE_PLAYER_MENU_SHOWCASE_ELEMENT) = element;
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
                M2C_FIELD(desc, u8 *, SINGLE_PLAYER_MENU_FORCE_FLAG) = SINGLE_PLAYER_MENU_FORCE_VALUE;
                goto after_dispatch;
            start_transition:
                start_widget_scaled_transition(element, MAIN_MENU_ACTION_WIDGET_ID, 20, 100);
            after_dispatch:
                element = M2C_FIELD((M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST) + entryOffset), void **, UI_LIST_ELEMENT_PTR);
                desc = M2C_FIELD(element, void **, UI_ELEMENT_DESC_PTR);
                if (desc != NULL)
                    kind = (u32)(M2C_FIELD(desc, u8 *, UI_DESC_KIND) << 24) >> 28;
                else
                    kind = UI_WIDGET_KIND_NONE;
                if (kind == UI_WIDGET_KIND_ACTION)
                    M2C_FIELD(element, M2C_UNK **, 8) = &user_single_player_menu_button_handler;
            }
            index++;
            entryOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(menu, void **, UI_SCREEN_ELEMENT_LIST), u8 *, UI_LIST_COUNT));
    }
    ui_manager_set_active_widget(menu);
}

/* Button callback for the single-player menu: on activation, read the clicked item's
 * u16 descriptor id and open the equipment menu, link a submenu, acknowledge id 549,
 * or resync the menu tree on MENU_ITEM_CMD_SYNC.
 * NOTE (same execution): user_multiplayer_menu_button_handler, user_opponent_setup_item_callback
 * and user_skirmish_faction_select_item_callback share this info-block / u16-id
 * switch skeleton; none is byte-identical (the ids and callees differ). */
s32 user_single_player_menu_button_handler(void *node, s32 event, void *screen) {
    s32 equipment_menu_create(void *);
    M2C_UNK refresh_view_menu_tree(M2C_UNK);
    s32 menu_item_create_and_link(s32, s32, void *);
    s32 user_button_widget_handle_input(void);
    s32 handled;
    u16 itemId;
    void *info;

    handled = 0;
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        info = *(void **)((u8 *)node + USER_TAB_ITEM_INFO);
        if (info != NULL) {
            itemId = *(u16 *)((u8 *)info + USER_TAB_ITEM_ID);
        } else {
            itemId = SINGLE_PLAYER_MENU_INVALID_ID;
        }
        if (itemId == SINGLE_PLAYER_MENU_INVALID_ID) {
            return 0;
        }
        switch (itemId) {
        case SINGLE_PLAYER_MENU_CMD_EQUIPMENT:
            equipment_menu_create(screen);
            handled = 1;
            break;
        case SINGLE_PLAYER_MENU_CMD_SUBMENU:
            menu_item_create_and_link(0, 0, screen);
            handled = 1;
            break;
        case SINGLE_PLAYER_MENU_CMD_ACK_ONLY:
            handled = 1;
            break;
        case MENU_ITEM_CMD_SYNC:
            refresh_view_menu_tree((M2C_UNK)screen);
            handled = 1;
            break;
        }
    }
    return handled;
}

#pragma cplusplus on
extern "C" void *get_or_create_main_menu_screen(int);
extern "C" void menu_tree_compare(void *, void *, int, int);
extern "C" void menu_tree_link_reverse(void *, void *, int);
extern "C" int get_hud_context();
extern "C" int hud_set_effect_state_for_ui_state(int, int);
/* Refresh the given view's menu-node tree: look up its screen by index (falling
 * back to a freshly created type-35 screen), emit comparisons for four levels of
 * m3() children and refresh the leaves with menu_tree_link_reverse. menu_tree_refresh and
 * the shop-menu walks use the same four-level tree walk, with a different screen
 * lookup and tail. */
extern "C" int refresh_view_menu_tree(s32 view) {
    void *itemNode;
    void *viewNode;
    s32 expanded;
    s32 itemIndex;

    viewNode = (void *)view;
    itemIndex = *(s32 *)((u8 *)viewNode + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        itemNode = ((void **)g_item_objects)[itemIndex];
    } else {
        itemNode = NULL;
    }
    if (itemNode == NULL || (*(void **)((u8 *)itemNode + ITEM_OBJECT_DESC) ? *(u8 *)(*(u8 **)((u8 *)itemNode + ITEM_OBJECT_DESC) + ITEM_DESC_ITEM_INDEX) : 255) != MAIN_MENU_NODE_CLASS) {
        itemNode = get_or_create_main_menu_screen(0);
    }
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto chain;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b6;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b2;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b1;
    }
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, ((VtblC3DA8 *)itemNode)->m3(), 1);
    goto tail;

b1:
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, NULL, 1);
    goto tail;

b2:
    itemNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC3DA8 *)itemNode)->m3(), NULL, 1);
    goto tail;

b6:
    itemNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC3DA8 *)itemNode)->m3(), NULL, 1);
    goto tail;

chain:
    itemNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + 16) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC3DA8 *)itemNode)->m3(), NULL, 1);

tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off

#pragma thumb on
s32 user_single_player_menu_slot_12(M2C_UNK screen, s32 active) {
    M2C_UNK menu_clear_row_if_visible(s32, M2C_UNK, M2C_UNK);
    extern s32 g_game_state_root;

    /* Slot-12 (enter/leave) handler for the single-player menu: on deactivation
     * clear that menu's row from g_game_state_root and release its effect, then
     * report handled. NOTE (same execution): user_multiplayer_menu_slot_12,
     * user_main_menu_slot_12 and user_red_brick_reward_slot_12 share this
     * active/deactivate skeleton; this one only clears SINGLE_PLAYER_MENU_ROW
     * and has no activation-side refresh. */
    if (active == 0) {
        menu_clear_row_if_visible(g_game_state_root, SINGLE_PLAYER_MENU_ROW, 1);
    }
    return 1;
}
void user_single_player_menu_slot_09(void *screen) {
    s32 menu_tree_get_selected_child(void *);
    void user_achievements_top_screen_slot_09(void *);
    void menu_element_get_screen_point(s32, void *);
    void point2d_init(void *);
    u32 point[2];
    void **previewWidget;

    /* Slot-09 hook for the single-player menu: when a showcase/preview widget is
     * cached at SINGLE_PLAYER_MENU_SHOWCASE_ELEMENT, fill a screen point from the
     * highlighted menu child and move that widget there through its virtual
     * set-position method, then run the shared top-screen tail hook.
     * NOTE (same execution): identical to user_multiplayer_menu_slot_09 and built
     * on the same point/vtable+16/tail skeleton as skirmish_setup_on_selection_changed
     * and user_lego_store_menu_close; only the cached widget slot differs. */
    if (M2C_FIELD(screen, void **, SINGLE_PLAYER_MENU_SHOWCASE_ELEMENT) != NULL) {
        point2d_init(point);
        menu_element_get_screen_point(menu_tree_get_selected_child(screen), point);
        previewWidget = M2C_FIELD(screen, void ***, SINGLE_PLAYER_MENU_SHOWCASE_ELEMENT);
        M2C_FIELD(*previewWidget, void (**)(void *, void *), UI_WIDGET_VT_SET_POSITION)(previewWidget, point);
    }
    user_achievements_top_screen_slot_09(screen);
}

s32 user_single_player_menu_slot_01(s32 item) {
    M2C_UNK item_object_base_cleanup();
    M2C_UNK effect_free(s32);
    /* Deleting destructor (vtable slot 01) for the single-player-menu item object: run the
     * shared non-deleting item-object teardown, free the object's effect and return it.
     * NOTE (same execution): byte-identical to user_main_menu_slot_01,
     * user_multiplayer_menu_slot_01, user_units_tab_slot_01, user_score_tab_slot_01,
     * user_pause_menu_top_screen_slot_01, user_store_movies_slot_01,
     * user_rewards_slideshow_slot_01, user_red_brick_reward_slot_01,
     * user_movie_screen_slot_01, user_lobby_settings_slot_01,
     * user_lego_store_top_slot_01, user_language_select_slot_01,
     * user_campaign_score_slot_01, user_campaign_faction_select_slot_01 and
     * user_campaign_briefing_slot_01. */
    item_object_base_cleanup();
    effect_free(item);
    return item;
}

/* Vtable slot 3 (child-node getter) of the single-player-menu node: returns the
 * child sub-tree handle cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): byte-identical to the other user-screen slot_03
 * child-node getters (user_options_get_child_node, user_campaign_setup_get_child_node
 * and siblings). */
s32 user_single_player_menu_get_child_node(void *node) {
    return M2C_FIELD(node, s32 *, MENU_NODE_CHILD);
}

s32 user_single_player_menu_slot_00(s32 item) {
    M2C_UNK item_object_base_cleanup();

    /* Non-deleting destructor (vtable slot 00) for the single-player-menu item object:
     * run the shared item-object teardown on it and return it unchanged so calls can
     * be chained. NOTE (same execution): byte-identical to user_achievements_top_screen_slot_00,
     * user_campaign_briefing_item_dtor, user_units_tab_slot_00 and user_campaign_score_dtor
     * (single item_object_base_cleanup call plus return-arg body); slot-01 sibling
     * user_single_player_menu_slot_01 is this same teardown plus a trailing effect_free.
     * The no-arg call passes the object through in r0. */
    item_object_base_cleanup();
    return item;
}

/* Initialise the generic menu item (g_item_objects slot 55): run the shared base
 * init, install the menu-item vtable and two embedded text objects, clear the
 * bookkeeping words, link a fresh child menu node and install the activation
 * callback.
 * NOTE (same execution): no byte-identical twin; the base-init + vtable-install
 * + field-clear skeleton is shared with camera_options_screen_item_init, customize_army_menu_item_init and
 * user_dialog_screen_init, but the field set and text objects differ. */
void *menu_item_init(void *self) {
    s32 get_or_create_menu_child(void);
    M2C_UNK item_object_base_init(void *, s32, s32);
    M2C_UNK text_init(void *);
    extern M2C_UNK menu_item_vtable;
    extern M2C_UNK menu_item_event_handler;

    item_object_base_init(self, MENU_ITEM_CLASS, 1);
    M2C_FIELD(self, void **, MENU_ITEM_VTABLE) = &menu_item_vtable;
    text_init((u8 *)self + MENU_ITEM_TEXT_A);
    text_init((u8 *)self + MENU_ITEM_TEXT_B);
    M2C_FIELD(self, s32 *, MENU_ITEM_CHILD) = 0;
    M2C_FIELD(self, s32 *, MENU_ITEM_USER_LIST) = 0;
    M2C_FIELD(self, s32 *, MENU_ITEM_VALUE) = 0;
    M2C_FIELD(self, s8 *, MENU_ITEM_STATE_A) = -1;
    M2C_FIELD(self, s8 *, MENU_ITEM_STATE_A + 1) = 0;
    M2C_FIELD(self, s8 *, MENU_ITEM_STATE_A + 2) = 0;
    M2C_FIELD(self, s8 *, MENU_ITEM_KIND) = 0;
    M2C_FIELD(self, s16 *, MENU_ITEM_STATE_B) = -1;
    M2C_FIELD(self, s32 *, MENU_ITEM_CHILD) = ((s32 (*)(s32))get_or_create_menu_child)(0);
    M2C_FIELD(self, M2C_UNK **, MENU_ITEM_CALLBACK) = &menu_item_event_handler;
    return self;
}

void *user_skirmish_faction_select_slot_00(void *item) {
    M2C_UNK user_list_clear_deep(s32);
    extern M2C_UNK menu_item_vtable;

    /* Tear down a skirmish faction-select menu item without freeing the effect block:
     * restore the menu-item vtable, clear its cached faction list, free the two embedded
     * text objects, then run the shared item-object base cleanup.
     * NOTE (same execution): skirmish_faction_select_item_destroy performs this same
     * teardown plus the final effect_free; user_skirmish_setup_slot_01 and
     * user_ui_pen_objective_slot_01 share the base-cleanup-then-free skeleton. */
    M2C_FIELD(item, void **, MENU_ITEM_VTABLE) = &menu_item_vtable;
    user_list_clear_deep(M2C_FIELD(item, s32 *, FSSEL_LIST_SLOT));
    text_free((u8 *)item + MENU_ITEM_TEXT_B);
    text_free((u8 *)item + MENU_ITEM_TEXT_A);
    item_screen_base_cleanup(item);
    return item;
}

void *skirmish_faction_select_item_destroy(void *item) {
    M2C_UNK effect_free(s32);
    M2C_UNK item_screen_base_cleanup(void *);
    M2C_UNK user_list_clear_deep(s32);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK menu_item_vtable;

    /* Destroy a skirmish faction-select menu item: restore the menu-item vtable,
     * clear its cached faction list, free the two embedded text objects, run the
     * shared item-screen base cleanup, then free the effect block.
     * NOTE (same execution): user_skirmish_faction_select_slot_00 performs the
     * same teardown without the final effect_free; user_skirmish_setup_slot_01
     * and user_ui_pen_objective_slot_01 share the base-cleanup-then-free
     * skeleton with different fields and callees. */
    M2C_FIELD(item, void **, MENU_ITEM_VTABLE) = &menu_item_vtable;
    user_list_clear_deep(M2C_FIELD(item, s32 *, FSSEL_LIST_SLOT));
    text_free((u8 *)item + MENU_ITEM_TEXT_B);
    text_free((u8 *)item + MENU_ITEM_TEXT_A);
    item_screen_base_cleanup(item);
    effect_free((s32)item);
    return item;
}

/* Installs the skirmish faction-select screen's initial UI text: wrap the
 * "UI/FE/MultiplayerFactionSelect.bin" path in a temporary Text, hand it to the
 * item object as a deferred text effect, then free the temporary.  NOTE (same
 * execution): byte-identical to user_profile_select_slot_06,
 * user_cheat_keyboard_screen_slot_06, user_score_screen_slot_06,
 * user_cheat_keyboard_top_screen_slot_06 and user_client_lobby_slot_06. */
void user_skirmish_faction_select_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK s_skirmish_faction_select_ui_path;
    M2C_UNK text[3];

    text_load_from_string(text, &s_skirmish_faction_select_ui_path);
    item_object_install_text(itemObject, text);
    text_free(text);
}

#pragma cplusplus on
/* Create (or reuse) the menu item for slot 55, set its two parameters, insert it
 * into the parent menu tree and splice the parent's child chain onto it.
 * Same create-and-merge execution as get_or_create_single_player_menu_screen, get_or_create_menu_child,
 * get_or_create_item28_screen, build_achievements_menu and get_or_create_item_info_menu. */
extern "C" s32 menu_item_create_and_link(s32 kind, s32 value, void *parent) {
    void *get_item_object(M2C_UNK);
    void item_object_clear(void);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *menu_item_init(void *);
    s32 get_or_create_menu_child(M2C_UNK);
    void menu_item_reset(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_menu_item_alloc_tag;
    void *other1, *other2, *other3, *next1, *next2, *next3, *next4, *item;
    item = get_item_object(MENU_ITEM_CLASS);
    if (item) {
        item_object_clear();
        item = NULL;
    }
    if (!item) {
        item = effect_alloc(172, &g_menu_item_alloc_tag, 130);
        if (item)
            item = menu_item_init(item);
    } else {
        M2C_FIELD(item, s32 *, MENU_ITEM_CHILD) = get_or_create_menu_child(0);
        M2C_FIELD(item, u8 *, MENU_ITEM_KIND) = kind;
        menu_item_reset(item);
    }
    M2C_FIELD(item, u8 *, MENU_ITEM_KIND) = kind;
    M2C_FIELD(item, s32 *, MENU_ITEM_VALUE) = value;
    menu_tree_compare(parent, item, M2C_FIELD(item, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblC3DA8 *)item)->m3()) {
        if (parent) {
            other1 = ((VtblC3DA8 *)parent)->m3();
            next1 = ((VtblC3DA8 *)item)->m3();
            menu_tree_compare(other1, next1, M2C_FIELD(next1, u8 *, 16) == 0, 0);
            if (((VtblC3DA8 *)next1)->m3()) {
                if (other1) {
                    other2 = ((VtblC3DA8 *)other1)->m3();
                    next2 = ((VtblC3DA8 *)next1)->m3();
                    menu_tree_compare(other2, next2, M2C_FIELD(next2, u8 *, 16) == 0, 0);
                    if (((VtblC3DA8 *)next2)->m3()) {
                        if (other2) {
                            other3 = ((VtblC3DA8 *)other2)->m3();
                            next3 = ((VtblC3DA8 *)next2)->m3();
                            menu_tree_compare(other3, next3, M2C_FIELD(next3, u8 *, 16) == 0, 0);
                            if (((VtblC3DA8 *)next3)->m3()) {
                                if (other3) {
                                    next4 = ((VtblC3DA8 *)next3)->m3();
                                    menu_tree_link_tail(next4, ((VtblC3DA8 *)other3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblC3DA8 *)next3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            next3 = ((VtblC3DA8 *)next2)->m3();
                            menu_tree_compare(0, next3, M2C_FIELD(next3, u8 *, 16) == 0, 0);
                            if (((VtblC3DA8 *)next3)->m3()) {
                                menu_tree_link_tail(((VtblC3DA8 *)next3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    next2 = ((VtblC3DA8 *)next1)->m3();
                    menu_tree_compare(0, next2, M2C_FIELD(next2, u8 *, 16) == 0, 0);
                    if (((VtblC3DA8 *)next2)->m3()) {
                        next3 = ((VtblC3DA8 *)next2)->m3();
                        menu_tree_compare(0, next3, M2C_FIELD(next3, u8 *, 16) == 0, 0);
                        if (((VtblC3DA8 *)next3)->m3()) {
                            menu_tree_link_tail(((VtblC3DA8 *)next3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            next1 = ((VtblC3DA8 *)item)->m3();
            menu_tree_compare(0, next1, M2C_FIELD(next1, u8 *, 16) == 0, 0);
            if (((VtblC3DA8 *)next1)->m3()) {
                next2 = ((VtblC3DA8 *)next1)->m3();
                menu_tree_compare(0, next2, M2C_FIELD(next2, u8 *, 16) == 0, 0);
                if (((VtblC3DA8 *)next2)->m3()) {
                    next3 = ((VtblC3DA8 *)next2)->m3();
                    menu_tree_compare(0, next3, M2C_FIELD(next3, u8 *, 16) == 0, 0);
                    if (((VtblC3DA8 *)next3)->m3()) {
                        menu_tree_link_tail(((VtblC3DA8 *)next3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return (s32)item;
}
#pragma cplusplus off
void menu_item_reset(void *menuItem) {
    M2C_UNK user_list_rebuild_from_catalog(void *, s32);

    /* Clears the menu item's two cached text-object bookkeeping pairs, rebuilds
       its user list from the cached catalog id and marks the state byte active.
       NOTE (same execution): no byte-identical whole-function twin is known; the
       rebuild call is shared with the other menu-item refresh helpers. */
    M2C_FIELD(menuItem, s8 *, MENU_ITEM_TEXT_A_CACHE_BYTE) = 0;
    M2C_FIELD(menuItem, s32 *, MENU_ITEM_TEXT_A_CACHE_WORD) = 0;
    M2C_FIELD(menuItem, s8 *, MENU_ITEM_TEXT_B_CACHE_BYTE) = 0;
    M2C_FIELD(menuItem, s32 *, MENU_ITEM_TEXT_B_CACHE_WORD) = 0;
    user_list_rebuild_from_catalog(menuItem, M2C_FIELD(menuItem, s32 *, MENU_ITEM_USER_LIST));
    M2C_FIELD(menuItem, s8 *, MENU_ITEM_STATE_A + 2) = 1;
}

/* Rebuild a menu's blueprint list: clear it, add six text rows whose labels come
 * from g_army_blueprint_menu_entries, select row 0, enable widget index wrap and
 * clear the selection flag.
 * NOTE (same execution): this is byte-identical to func_020c03e0 (the
 * customize-army / opponent-setup menu's copy); both build the same list from the
 * table and only differ in which menu calls them. */
void init_army_blueprint_menu_list(void *menu, void *list) {
    s32 user_list_add_text_item(void *, u32, s32, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag();
    M2C_UNK set_widget_text_id(s32, s32);
    extern s32 g_army_blueprint_menu_entries[];
    u32 entryIndex;
    s32 *entry;

    user_list_clear_deep((s32)list);
    entryIndex = 0;
    entry = g_army_blueprint_menu_entries;
    do {
        if (entryIndex < ARMY_BLUEPRINT_FIXED_ENTRIES) {
            set_widget_text_id(user_list_add_text_item(list, entryIndex, 0, USER_LIST_APPEND), M2C_FIELD(entry, s32 *, ARMY_BLUEPRINT_ENTRY_TEXT_ID));
        }
        entryIndex += 1;
        entry += ARMY_BLUEPRINT_ENTRY_STRIDE / 4;
    } while (entryIndex < ARMY_BLUEPRINT_ENTRY_COUNT);
    user_list_set_selection(list, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
    user_list_set_selection_flag(list, 0);
}

void skirmish_faction_select_init_icon_list(void *menu, void *list) {
    void *user_list_add_sprite_item(void *, u32, s32, M2C_UNK);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *);
    u32 index;
    void *sprite;
    void *widget;

    /* Fill the skirmish faction-select icon list with six sprite rows (row n shows
     * sprite id n + USER_LIST_ICON_SPRITE_FIRST), select row 0, enable widget index
     * wrap and raise the selection flag. The caller already caches the list in the
     * menu at +116, so nothing is stored back here.
     * Same execution as host_lobby_init_army_list, client_lobby_init_icon_list and
     * opponent_setup_init_icon_list; those clear the wrap index and cache the list. */
    index = 0;
    do {
        sprite = user_list_add_sprite_item(list, index, 0, USER_LIST_APPEND);
        M2C_FIELD(M2C_FIELD(sprite, void **, SPRITE_WIDGET_INFO), s16 *, SPRITE_INFO_SPRITE_ID) = (s16)(index + USER_LIST_ICON_SPRITE_FIRST);
        widget = M2C_FIELD(sprite, void **, SPRITE_WIDGET_INFO);
        if (widget != NULL) {
            M2C_FIELD(widget, u8 *, 0) = (u8)(M2C_FIELD(widget, u8 *, 0) | WIDGET_FLAG_DIRTY);
        }
        index += 1;
    } while (index < USER_LIST_ICON_SPRITE_COUNT);
    user_list_set_selection(list, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(list, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
    user_list_set_selection_flag(list);
}

/* Rebuilds a menu item's user list from the available catalog items: clears the
 * list, adds a text item per catalog entry with its message-id text, then restores
 * the old selection by matching the previously selected item's message id. The
 * three repeated selected-entry lookups are kept as in the original; the closing
 * selection/refresh calls are the same finalization used by init_army_blueprint_menu_list and
 * skirmish_faction_select_init_icon_list. */
M2C_UNK user_list_rebuild_from_catalog(void *menuItem, s32 userList) {
    M2C_UNK gfx_list_init(void *, M2C_UNK *, s32, s32);
    M2C_UNK ptr_array_slot_00(void *);
    M2C_UNK user_list_clear(void *);
    M2C_UNK catalog_collect_owned_missions(void *);
    s32 user_list_add_text_item(void *, u32, s32, M2C_UNK);
    M2C_UNK set_widget_text_object(s32, M2C_UNK *);
    M2C_UNK text_init(void *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK message_text_load_id(M2C_UNK *, s32);
    M2C_UNK user_list_set_selection(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_set_selection_flag(void *);
    s32 item_message_id(void *);
    extern M2C_UNK g_menu_item_alloc_tag;
    u8 catalog[36];
    u8 textBuf[12];
    s32 selectedIndex;
    s32 i;
    s32 textEffect;
    void *sourceList;
    u32 selectedSlot;
    void *selectedEntry;
    void *selectedEntry2;
    void *selectedEntry3;
    void *item;
    s32 selectedMessageId;

    gfx_list_init(catalog, &g_menu_item_alloc_tag, 282, 1);
    sourceList = M2C_FIELD(menuItem, void **, MENU_ITEM_USER_LIST);
    selectedMessageId = 0;
    selectedIndex = 0;
    if (sourceList != NULL) {
        selectedSlot = M2C_FIELD(sourceList, u8 *, FSSEL_LIST_SELECTED);
        if ((selectedSlot != USER_LIST_NONE) && (selectedSlot < (M2C_FIELD(sourceList, u32 *, FSSEL_LIST_COUNT) & 255))) {
            selectedEntry = *(void **)(M2C_FIELD(sourceList, s32 *, FSSEL_LIST_ITEMS) + selectedSlot * 4);
        } else {
            selectedEntry = NULL;
        }
        if (selectedEntry != NULL) {
            if ((selectedSlot != USER_LIST_NONE) && (selectedSlot < (M2C_FIELD(sourceList, u32 *, FSSEL_LIST_COUNT) & 255))) {
                selectedEntry2 = *(void **)(M2C_FIELD(sourceList, s32 *, FSSEL_LIST_ITEMS) + selectedSlot * 4);
            } else {
                selectedEntry2 = NULL;
            }
            if (M2C_FIELD(selectedEntry2, s32 *, FSSEL_ITEM_DATA) != 0) {
                if ((selectedSlot != USER_LIST_NONE) && (selectedSlot < (M2C_FIELD(sourceList, u32 *, FSSEL_LIST_COUNT) & 255))) {
                    selectedEntry3 = *(void **)(M2C_FIELD(sourceList, s32 *, FSSEL_LIST_ITEMS) + selectedSlot * 4);
                } else {
                    selectedEntry3 = NULL;
                }
                selectedMessageId = item_message_id(M2C_FIELD(selectedEntry3, s32 *, FSSEL_ITEM_DATA));
            }
        }
    }
    user_list_clear((void *)userList);
    catalog_collect_owned_missions(catalog);
    i = 0;
    if (M2C_FIELD(catalog, s32 *, GFX_LIST_COUNT) > 0) {
        do {
            item = M2C_FIELD(catalog, void ***, GFX_LIST_ENTRIES)[i];
            textEffect = user_list_add_text_item((void *)userList, (u32)item, 0, -1);
            if (selectedMessageId != 0) {
                if (item_message_id(item) == selectedMessageId) {
                    selectedIndex = (u8)M2C_FIELD(userList, u32 *, USER_LIST_HIT_COUNT) - 1;
                }
            }
            text_init(textBuf);
            message_text_load_id((M2C_UNK *)textBuf, M2C_FIELD(item, s32 *, ITEM_INFO_TEXT_ID));
            set_widget_text_object(textEffect, (M2C_UNK *)textBuf);
            text_free((M2C_UNK *)textBuf);
            i++;
        } while (i < M2C_FIELD(catalog, s32 *, 8));
    }
    user_list_set_selection((void *)userList, (u8)selectedIndex, 0, 0);
    M2C_FIELD(M2C_FIELD(userList, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
    ((M2C_UNK (*)(void *, M2C_UNK))user_list_set_selection_flag)((void *)userList, 0);
    M2C_FIELD(menuItem, void **, MENU_ITEM_USER_LIST) = (void *)userList;
    ptr_array_slot_00(catalog);
}

void palette_ref_init_from_root(void *, s32, s32);
void palette_ref_set_template(void *, s32, void *);
void palette_ref_drop(void *);
extern void *g_floor_palette_templates;
extern void *g_alt_palette_table_a;
extern void *g_alt_palette_table_b;
/* Palette-effect callback for the skirmish faction-select preview: build a
 * temporary palette reference for the option at FSSEL_PREVIEW_PALETTE, install
 * 32-byte template SKIRMISH_PREVIEW_TEMPLATE_IDX from the matching table (floor
 * palettes or one of the two alternates), release the reference, then advance
 * FSSEL_PREVIEW_STATE to REVEAL so the preview widget is shown next tick.
 * NOTE (same execution): user_skirmish_setup_top_screen_slot_11 runs the same
 * fill/install/release switch but fills the descriptor with
 * palette_ref_init_from_screen instead of palette_ref_init_from_root. */
void skirmish_faction_select_palette_preview(void *menu) {
    extern s32 g_game_state_root;
    u8 paletteRefFloor[12];
    u8 paletteRefAltA[12];
    u8 paletteRefAltB[12];

    switch (*(s32 *)((u8 *)menu + FSSEL_PREVIEW_PALETTE)) {
    case 0:
        palette_ref_init_from_root(paletteRefFloor, g_game_state_root, FSSEL_PREVIEW_ROOT_ENTRY);
        palette_ref_set_template(*(void **)(paletteRefFloor + 8), SKIRMISH_PREVIEW_TEMPLATE_IDX, &g_floor_palette_templates);
        palette_ref_drop(paletteRefFloor);
        break;
    case 1:
        palette_ref_init_from_root(paletteRefAltA, g_game_state_root, FSSEL_PREVIEW_ROOT_ENTRY);
        palette_ref_set_template(*(void **)(paletteRefAltA + 8), SKIRMISH_PREVIEW_TEMPLATE_IDX, &g_alt_palette_table_a);
        palette_ref_drop(paletteRefAltA);
        break;
    case 2:
        palette_ref_init_from_root(paletteRefAltB, g_game_state_root, FSSEL_PREVIEW_ROOT_ENTRY);
        palette_ref_set_template(*(void **)(paletteRefAltB + 8), SKIRMISH_PREVIEW_TEMPLATE_IDX, &g_alt_palette_table_b);
        palette_ref_drop(paletteRefAltB);
        break;
    }
    *(s32 *)((u8 *)menu + FSSEL_PREVIEW_STATE) = FSSEL_PREVIEW_STATE_REVEAL;
}

#pragma cplusplus on
/* Rebuilds a pause-menu item view's three-level `next()` chain against the
 * selected item node from g_item_objects, then refreshes the sound state and
 * marks the view dirty (byte 11).  NOTE: the chain walk is identical to
 * cheats_menu_rebuild_chain, customize_army_menu_rebuild_chain and achievements_menu_rebuild_chain (and the other twins); only
 * the trailing dirty-flag store differs. */
extern "C" void menu_tree_refresh_view(s32 viewObj) {
    void *itemNode;
    void *viewNode;
    s32 expanded;
    s32 itemIndex;

    viewNode = (void *)viewObj;
    itemIndex = *(s32 *)((u8 *)viewNode + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        itemNode = g_item_objects[itemIndex];
    } else {
        itemNode = NULL;
    }
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto nchain;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b6c;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b2c;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)viewNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblC3DA8 *)viewNode)->m3() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b1a;
    }
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, ((VtblC3DA8 *)itemNode)->m3(), 1);
    goto tail;

b1a:
    viewNode = ((VtblC3DA8 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, NULL, 1);
    goto tail;

b2c:
    itemNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC3DA8 *)itemNode)->m3(), NULL, 1);
    goto tail;

b6c:
    itemNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC3DA8 *)itemNode)->m3(), NULL, 1);
    goto tail;

nchain:
    itemNode = ((VtblC3DA8 *)viewNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    itemNode = ((VtblC3DA8 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblC3DA8 *)itemNode)->m3() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((VtblC3DA8 *)itemNode)->m3(), NULL, 1);

tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    *(u8 *)((u8 *)viewObj + MENU_NODE_DIRTY) = 1;
}
#pragma cplusplus off

/* Skirmish faction-select confirm effect: pass the shared HUD context to
 * hud_set_effect_state_for_ui_state with the HUD_UI_STATE_SCORE_CLOSE state
 * (effect graphic 5). The screen pointer the caller supplies is unused.
 * NOTE (same execution): no byte-identical twin. The two-call wrapper shape is
 * shared with user_customize_army_slot_07, user_splash_screen_slot_05 and
 * user_customize_army_slot_05; the same tail call also appears inside
 * menu_tree_refresh_view and the other menu callbacks. */
void skirmish_faction_select_confirm_effect(void) {
    s32 get_hud_context();
    M2C_UNK hud_set_effect_state_for_ui_state(s32, M2C_UNK);
    hud_set_effect_state_for_ui_state(get_hud_context(), HUD_UI_STATE_SCORE_CLOSE);
}

s32 menu_item_event_handler(void *event, M2C_UNK menu) {
    void menu_tree_refresh_view(M2C_UNK);
    M2C_UNK skirmish_faction_select_apply_item_effect(M2C_UNK);
    s32 handled;
    s32 isRefresh;
    s32 flagsClear;
    s32 flagsABClear;
    s32 flagAClear;
    u8 flagBRead;

    /* Activation callback installed at +56 of the generic menu item object. For a
     * kind-0 event with all three flag fields clear, command 2 refreshes the owning
     * menu-tree view and command 1 applies the highlighted item's effect; returns 1
     * when a command was handled.
     * NOTE (same execution): no byte-identical twin. The kind/flag/command prefix
     * is shared verbatim with user_profile_select_item_event_handler,
     * objectives_item_event_handler, customize_army_faction_item_event_handler,
     * customize_army_item_activation_handler and func_020b711c; each dispatches
     * different command ids to different helpers. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) {
        isRefresh = 0;
        flagsClear = 0;
        flagsABClear = 0;
        if (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_A) == 0) {
            flagAClear = 1;
        } else {
            flagAClear = 0;
        }
        if ((flagAClear != 0) && (M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B) == 0)) {
            flagsABClear = 1;
        }
        if ((flagsABClear != 0) && ((M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B) != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0))) {
            flagsClear = 1;
        }
        if ((flagsClear != 0) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == MENU_ITEM_EVT_REFRESH_VIEW)) {
            isRefresh = 1;
        }
        if (isRefresh != 0) {
            menu_tree_refresh_view(menu);
            handled = 1;
        } else if (flagAClear != 0) {
            flagBRead = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
            if ((flagBRead == 0) && ((flagBRead != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == MENU_ITEM_EVT_APPLY_EFFECT)) {
                skirmish_faction_select_apply_item_effect(menu);
                handled = 1;
            }
        }
    }
    return handled;
}
