/* 12 functions from 0x020ACCFC to 0x020ADCAC (main), found by ds-decomp. */
/*
 * Pause-menu item selector (radial/list). g_item_objects is the table of item
 * objects, g_ui_state the UI/cursor state, g_game_mode the current mode
 * and g_item_objects[..]+352/+8/+92 the object type. The menu_tree_link_tail /
 * menu_tree_refresh / menu_tree_link_reverse group walks the three-level tree of menu nodes
 * (vtable slot m3) emitting comparison events to menu_tree_compare; the remaining
 * functions set up the item view (item_view_configure), update it (item_view_update),
 * handle the selection callback (item_view_choice_callback) and build the scene
 * (item_view_setup_items / item_view_set_transform).
 */
#include "common.h"

#pragma cplusplus on
struct VtblD1744 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
extern "C" int menu_tree_compare(void *, void *, int, int);
#pragma cplusplus off

/*
 * Likely name: MenuTree_CompareForward
 * Recursively walks the three-level node tree starting at self, emitting a
 * comparison event through menu_tree_compare for each pair (the second argument is
 * "not collapsed" bit 16 of the node). Descends along vtable slot m3 and
 * recurses on the remaining siblings; shared hole/full flag is arg2.
 */
#pragma thumb on
#pragma cplusplus on
/*
 * Walks the three-level menu-node tree from self, pairing each node with the
 * corresponding node of a second chain (vtable slot m3) and emitting a
 * comparison through menu_tree_compare with the node's "not collapsed" bit 16.
 * Once the second chain runs out, the remaining nodes are compared against
 * null; recurses into the leftover subtrees. sharedFlag is the comparison mode.
 * menu_tree_link_reverse has the same execution apart from the order of the two nodes
 * passed to menu_tree_compare.
 */
extern "C" void menu_tree_link_tail(void *self, void **sibling, M2C_UNK sharedFlag) {
    void *cur = self, *other = sibling;
    int notCollapsed;
    notCollapsed = (*(u8 *)((u8 *)cur + 16) == 0);
    menu_tree_compare(other, cur, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto three_left;
    other = ((VtblD1744 *)other)->m3();
    cur = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)cur + 16) == 0);
    menu_tree_compare(other, cur, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto two_left;
    other = ((VtblD1744 *)other)->m3();
    cur = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)cur + 16) == 0);
    menu_tree_compare(other, cur, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto one_left;
    other = ((VtblD1744 *)other)->m3();
    cur = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)cur + 16) == 0);
    menu_tree_compare(other, cur, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto none_left;
    cur = ((VtblD1744 *)cur)->m3();
    menu_tree_link_tail(cur, (void **)((VtblD1744 *)other)->m3(), sharedFlag);
    return;
none_left:
    cur = ((VtblD1744 *)cur)->m3();
    menu_tree_link_tail(cur, 0, sharedFlag);
    return;
one_left:
    other = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + 16) == 0);
    menu_tree_compare(0, other, notCollapsed, sharedFlag);
    if (((VtblD1744 *)other)->m3())
        menu_tree_link_tail(((VtblD1744 *)other)->m3(), 0, sharedFlag);
    return;
two_left:
    other = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + 16) == 0);
    menu_tree_compare(0, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)other)->m3())
        return;
    other = ((VtblD1744 *)other)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + 16) == 0);
    menu_tree_compare(0, other, notCollapsed, sharedFlag);
    if (((VtblD1744 *)other)->m3())
        menu_tree_link_tail(((VtblD1744 *)other)->m3(), 0, sharedFlag);
    return;
three_left:
    other = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + 16) == 0);
    menu_tree_compare(0, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)other)->m3())
        return;
    other = ((VtblD1744 *)other)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + 16) == 0);
    menu_tree_compare(0, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)other)->m3())
        return;
    other = ((VtblD1744 *)other)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + 16) == 0);
    menu_tree_compare(0, other, notCollapsed, sharedFlag);
    if (((VtblD1744 *)other)->m3())
        menu_tree_link_tail(((VtblD1744 *)other)->m3(), 0, sharedFlag);
}

#pragma thumb on
#pragma cplusplus on
extern "C" void menu_tree_link_reverse(void *, void **, M2C_UNK);
#pragma thumb on
#pragma cplusplus on
/*
 * Records in self+133 whether the selected item id differs from the global
 * target id, then walks the three-level menu-node tree in both directions
 * (child via vtable slot m3), emitting menu_tree_compare comparison events for each
 * pair and descending with menu_tree_link_reverse / menu_tree_link_tail.  When the selection
 * changed it finally walks the selected item's remaining children backwards.
 * The same three-level walk appears in menu_tree_link_tail, menu_tree_link_reverse and the
 * shop-menu family (user_store_concept_art_link_menu_chain, user_store_mini_figs_link_menu_chain, ...), but their tails differ,
 * so none of those has identical execution to this function.
 */
extern "C" void menu_tree_refresh(void *self, s32 selectedId) {
    void *node, *selfNode, *itemNode, *selfChild, *selfLeaf;
    s32 expanded, itemIndex;
    extern s32 g_selected_language;
    extern void *g_item_objects[];
    extern u8 g_ui_state[];
    *(u8 *)((u8 *)self + ITEM_VIEW_SELECTION_CHANGED) = selectedId != g_selected_language;
    if (*(void **)(g_ui_state + UI_STATE_ACTIVE_OBJ) && *(u8 *)(*(u8 **)(g_ui_state + UI_STATE_ACTIVE_OBJ) + UI_STATE_SUPPRESS_FLAG))
        return;
    itemIndex = *(s32 *)((u8 *)self + ITEM_VIEW_INDEX);
    node = itemIndex < ITEM_VIEW_ITEM_COUNT ? g_item_objects[itemIndex] : 0;
    expanded = (*(u8 *)((u8 *)self + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(self, node, expanded, 1);
    if (!((VtblD1744 *)self)->m3())
        goto tail;
    if (!node)
        goto chain;
    itemNode = ((VtblD1744 *)node)->m3();
    selfNode = ((VtblD1744 *)self)->m3();
    expanded = (*(u8 *)((u8 *)selfNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(selfNode, itemNode, expanded, 1);
    if (!((VtblD1744 *)selfNode)->m3())
        goto tail;
    if (!itemNode)
        goto b6;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    selfChild = ((VtblD1744 *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)selfChild + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(selfChild, itemNode, expanded, 1);
    if (!((VtblD1744 *)selfChild)->m3())
        goto tail;
    if (!itemNode)
        goto b2;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    selfLeaf = ((VtblD1744 *)selfChild)->m3();
    expanded = (*(u8 *)((u8 *)selfLeaf + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(selfLeaf, itemNode, expanded, 1);
    if (!((VtblD1744 *)selfLeaf)->m3())
        goto tail;
    if (!itemNode)
        goto b1;
    selfLeaf = ((VtblD1744 *)selfLeaf)->m3();
    menu_tree_link_reverse(selfLeaf, (void **)((VtblD1744 *)itemNode)->m3(), 1);
    goto tail;
b1:
    selfNode = ((VtblD1744 *)selfLeaf)->m3();
    menu_tree_link_reverse(selfNode, 0, 1);
    goto tail;
b2:
    itemNode = ((VtblD1744 *)selfChild)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3())
        menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
    goto tail;
b6:
    itemNode = ((VtblD1744 *)selfNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (!((VtblD1744 *)itemNode)->m3())
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3())
        menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
    goto tail;
chain:
    itemNode = ((VtblD1744 *)self)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (!((VtblD1744 *)itemNode)->m3())
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (!((VtblD1744 *)itemNode)->m3())
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3())
        menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
tail:
    if (!*(u8 *)((u8 *)self + ITEM_VIEW_SELECTION_CHANGED))
        return;
    if (!((VtblD1744 *)node)->m3())
        return;
    node = ((VtblD1744 *)node)->m3();
    expanded = (*(u8 *)((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(0, node, expanded, 0);
    if (!((VtblD1744 *)node)->m3())
        return;
    node = ((VtblD1744 *)node)->m3();
    expanded = (*(u8 *)((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(0, node, expanded, 0);
    if (!((VtblD1744 *)node)->m3())
        return;
    node = ((VtblD1744 *)node)->m3();
    expanded = (*(u8 *)((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(0, node, expanded, 0);
    if (!((VtblD1744 *)node)->m3())
        return;
    node = ((VtblD1744 *)node)->m3();
    expanded = (*(u8 *)((u8 *)node + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(0, node, expanded, 0);
    if (((VtblD1744 *)node)->m3())
        menu_tree_link_tail(((VtblD1744 *)node)->m3(), 0, 0);
}
#pragma cplusplus off

#pragma cplusplus off
#pragma cplusplus on
int menu_tree_compare(void *, void *, int, int);
#pragma cplusplus on
extern "C" int menu_tree_compare(void *, void *, int, int);
/*
 * Mirrors menu_tree_link_tail: the same three-level next() (vtable slot m3)
 * tree walk, emitting a menu_tree_compare event for each pair from the node's
 * expanded flag and recursing into the leftover subtrees. sharedFlag is the
 * compare mode. Both walks have the same execution; the only difference is the
 * order of the two node arguments passed to menu_tree_compare (self first here,
 * sibling first in menu_tree_link_tail).
 */
extern "C" void menu_tree_link_reverse(void *self, void **sibling, M2C_UNK sharedFlag) {
    void *cur = self, *other = sibling;
    int notCollapsed;
    notCollapsed = (*(u8 *)((u8 *)cur + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(cur, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto three_left;
    other = ((VtblD1744 *)other)->m3();
    cur = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)cur + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(cur, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto two_left;
    other = ((VtblD1744 *)other)->m3();
    cur = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)cur + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(cur, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto one_left;
    other = ((VtblD1744 *)other)->m3();
    cur = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)cur + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(cur, other, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)cur)->m3())
        return;
    if (!other)
        goto none_left;
    cur = ((VtblD1744 *)cur)->m3();
    menu_tree_link_reverse(cur, (void **)((VtblD1744 *)other)->m3(), sharedFlag);
    return;
none_left:
    cur = ((VtblD1744 *)cur)->m3();
    menu_tree_link_reverse(cur, 0, sharedFlag);
    return;
one_left:
    other = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(other, 0, notCollapsed, sharedFlag);
    if (((VtblD1744 *)other)->m3())
        menu_tree_link_reverse(((VtblD1744 *)other)->m3(), 0, sharedFlag);
    return;
two_left:
    other = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(other, 0, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)other)->m3())
        return;
    other = ((VtblD1744 *)other)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(other, 0, notCollapsed, sharedFlag);
    if (((VtblD1744 *)other)->m3())
        menu_tree_link_reverse(((VtblD1744 *)other)->m3(), 0, sharedFlag);
    return;
three_left:
    other = ((VtblD1744 *)cur)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(other, 0, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)other)->m3())
        return;
    other = ((VtblD1744 *)other)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(other, 0, notCollapsed, sharedFlag);
    if (!((VtblD1744 *)other)->m3())
        return;
    other = ((VtblD1744 *)other)->m3();
    notCollapsed = (*(u8 *)((u8 *)other + MENU_NODE_COLLAPSED_FLAG) == 0);
    menu_tree_compare(other, 0, notCollapsed, sharedFlag);
    if (((VtblD1744 *)other)->m3())
        menu_tree_link_reverse(((VtblD1744 *)other)->m3(), 0, sharedFlag);
}
#pragma cplusplus off
/*
 * Applies the current g_game_mode to a pause-menu item view: clears the pending
 * redraw, then in mode 2 enables the embedded sub-list and sets the cursor
 * item's mode flag; in every other mode it disables the list and clears the bit.
 * NOTE (same execution): no byte-identical twin; the highlight-state helpers
 * toggle the same info-flag bit on their own objects but neither read the mode
 * global nor enable a sub-list.
 */
void item_view_set_mode(void *itemView) {
    M2C_UNK user_list_set_enabled(void *);
    M2C_UNK user_list_set_disabled(void *);
    extern s32 g_game_mode;
    u8 *cursorFlags;

    M2C_FIELD(itemView, s8 *, ITEM_VIEW_PENDING_REDRAW) = 0;
    if (g_game_mode == ITEM_VIEW_MODE_ACTIVE) {
        user_list_set_enabled((u8 *)itemView + ITEM_VIEW_SUB_LIST);
        cursorFlags = M2C_FIELD(M2C_FIELD(itemView, void **, SCREEN_ITEM_CURSOR), u8 **, USER_TAB_ITEM_INFO);
        *cursorFlags |= ITEM_VIEW_MODE_CURSOR_FLAG;
    } else {
        user_list_set_disabled((u8 *)itemView + ITEM_VIEW_SUB_LIST);
        cursorFlags = M2C_FIELD(M2C_FIELD(itemView, void **, SCREEN_ITEM_CURSOR), u8 **, USER_TAB_ITEM_INFO);
        *cursorFlags &= ~ITEM_VIEW_MODE_CURSOR_FLAG;
    }
}

/*
 * Likely name: ItemView_Configure
 * Sets up the item view passed in arg1: creates the six icon sub-elements
 * (arguments 2..7 of user_list_add_text_item with text ids 165..171), enables the view's
 * sub-object flag at +4/+30, resets the selection and stores the view at +64.
 */
#pragma thumb on
/* Configures a pause-menu item view's detail list: adds six text rows in
 * descriptor-slot order (with their game message ids), selects the first row,
 * enables index wrapping on the embedded widget, clears the selection flag and
 * stores the list on the item view at +64.  NOTE (same execution): opponent_setup_init_army_blueprint_list
 * and init_army_blueprint_menu_list build the same kind of user list (add rows, select 0, set the
 * wrap byte, clear the selection flag), but they read labels from
 * g_army_blueprint_menu_entries and call user_list_clear_deep first, so their
 * execution differs from this one. */
void item_view_configure(void *itemView, void *item) {
    M2C_UNK user_list_add_text_item(void *, s32, s32, s32);
    M2C_UNK user_list_set_selection(void *, s32, s32, s32);
    M2C_UNK user_list_set_selection_flag(void *, s32);
    M2C_UNK set_widget_text_id(M2C_UNK, s32);

    set_widget_text_id(user_list_add_text_item(item, 2, 0, -1), 165);
    set_widget_text_id(user_list_add_text_item(item, 3, 0, -1), 166);
    set_widget_text_id(user_list_add_text_item(item, 4, 0, -1), 170);
    set_widget_text_id(user_list_add_text_item(item, 6, 0, -1), 167);
    set_widget_text_id(user_list_add_text_item(item, 7, 0, -1), 171);
    set_widget_text_id(user_list_add_text_item(item, 5, 0, -1), 169);
    user_list_set_selection(item, 0, 0, 0);
    M2C_FIELD(M2C_FIELD(item, void **, USER_LIST_HIT_INFO), s8 *, USER_LIST_WIDGET_WRAP_INDEX) = 1;
    user_list_set_selection_flag(item, 0);
    M2C_FIELD(itemView, void **, ITEM_VIEW_ACTIVE_LIST) = item;
}

/*
 * ItemView_Update: per-frame update. On a selection change it records the pending
 * redraw, looks up the selected entry of the active user list, applies that item's
 * language, tears down the old text overlay and queues item_view_redraw_complete. It returns
 * 0 until the redraw clears, then delegates to user_screen_messages_free.
 * NOTE (same execution): no byte-identical twin. user_profile_select_slot_05 has
 * the same redraw/defer skeleton (it also tears down the overlay and defers to
 * user_screen_messages_free), but it reads the language from the settings record
 * and queues a different redraw callback, so its execution differs.
 */
#pragma thumb on
s32 item_view_update(void *itemView) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK text_overlay_effect_destroy(void);
    M2C_UNK set_game_language(s32);
    s32 user_screen_messages_free(void *);
    M2C_UNK text_overlay_set_icons(s32, s32);
    extern M2C_UNK item_view_redraw_complete;
    void *list;
    u8 selectedIndex;
    void *entry;

    /* Applies the newly selected item's language, tears down the old text overlay
       and queues item_view_redraw_complete, then waits for that redraw before delegating
       the rest of the per-frame update. */
    if (M2C_FIELD(itemView, u8 *, ITEM_VIEW_SELECTION_CHANGED) != 0) {
        M2C_FIELD(itemView, u8 *, ITEM_VIEW_PENDING_REDRAW) = 1;
        list = M2C_FIELD(itemView, void **, ITEM_VIEW_ACTIVE_LIST);
        selectedIndex = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
        if ((selectedIndex != USER_LIST_NONE) && ((u32)selectedIndex < (u8)M2C_FIELD(list, u32 *, USER_LIST_HIT_COUNT))) {
            entry = ((void **)M2C_FIELD(list, void **, USER_LIST_ITEMS))[selectedIndex];
        } else {
            entry = NULL;
        }
        set_game_language(M2C_FIELD(entry, s32 *, USER_LIST_ENTRY_DATA));
        text_overlay_effect_destroy();
        text_overlay_set_icons(1, callback_entry_create(&item_view_redraw_complete, itemView, 0));
        M2C_FIELD(itemView, u8 *, ITEM_VIEW_SELECTION_CHANGED) = 0;
    }
    if (M2C_FIELD(itemView, u8 *, ITEM_VIEW_PENDING_REDRAW) != 0) {
        return 0;
    }
    return user_screen_messages_free(itemView);
}

/*
 * Likely name: ItemView_BuildScene
 * Rebuilds the item selector scene. If the "special" flag at +132 is set it
 * builds a modal choice (text 350, options 342/343, callback item_view_choice_callback)
 * and stores it at +128. Otherwise it resolves the item object from
 * g_item_objects at index +24, sets the cursor position from get_game_settings_record and
 * compares/refreshes the three-level node tree through menu_tree_compare and
 * menu_tree_link_reverse.
 */
#pragma cplusplus on
extern "C" void item_view_build_scene(void *view) {
    void *viewNode, *itemNode;
    s32 itemIndex, expanded;
    void *item;
    u8 unused[12], titleText[16], choice[44];
    void dialog_init(void *, void *, s32);
    void message_text_load_id(void *, s32);
    void dialog_add_choice(void *, s32, s32, s32);
    void dialog_set_callback(void *, void *);
    void *get_or_create_dialog_screen(void *);
    void text_free(void *);
    s32 get_hud_context(void);
    void hud_set_value(s32);
    u8 *get_game_settings_record(void);
    void hud_set_channel_value(s32);
    void hud_set_slot_value(s32);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void item_view_choice_callback(void *, void *);
    extern void *g_item_objects[];

    /* ItemView_BuildScene.  In "special" mode (+132) it builds the modal choice
     * shown at +128; otherwise it resolves the selected item from the table at
     * g_item_objects and emits three-level menu-tree comparison events, walking
     * down the view's nodes (viewNode) against the item's nodes (itemNode).
     * The walk resembles menu_tree_refresh but omits its trailing
     * selection-changed pass, so the two do not have identical execution. */
    item = 0;
    *(u8 *)((u8 *)view + 133) = 0;
    if (*(u8 *)((u8 *)view + 132)) {
        dialog_init(choice, view, 65535);
        *(u16 *)(choice + 24) = 65535;
        message_text_load_id(titleText, 350);
        dialog_add_choice(choice, 342, 0, 0);
        dialog_add_choice(choice, 343, 1, 2);
        dialog_set_callback(choice, (void *)item_view_choice_callback);
        *(void **)((u8 *)view + 128) = get_or_create_dialog_screen(choice);
        text_free(unused);
        text_free(titleText);
        return;
    }
    itemIndex = *(s32 *)((u8 *)view + 24);
    if (itemIndex < 98)
        item = g_item_objects[itemIndex];
    itemNode = item;
    if (!itemNode)
        return;
    get_hud_context();
    hud_set_value(127);
    expanded = *get_game_settings_record();
    get_hud_context();
    hud_set_channel_value(expanded);
    expanded = get_game_settings_record()[1];
    get_hud_context();
    hud_set_slot_value(expanded);
    viewNode = view;
    expanded = *(u8 *)((u8 *)viewNode + 16) == 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (!itemNode)
        goto nchain;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    viewNode = ((VtblD1744 *)viewNode)->m3();
    expanded = *(u8 *)((u8 *)viewNode + 16) == 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (!itemNode)
        goto cda;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    viewNode = ((VtblD1744 *)viewNode)->m3();
    expanded = *(u8 *)((u8 *)viewNode + 16) == 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (!itemNode)
        goto c9a;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    viewNode = ((VtblD1744 *)viewNode)->m3();
    expanded = *(u8 *)((u8 *)viewNode + 16) == 0;
    menu_tree_compare(viewNode, itemNode, expanded, 1);
    if (((VtblD1744 *)viewNode)->m3() == 0)
        goto tail;
    if (!itemNode)
        goto c88;
    viewNode = ((VtblD1744 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, (void **)((VtblD1744 *)itemNode)->m3(), 1);
    goto tail;
c88:
    viewNode = ((VtblD1744 *)viewNode)->m3();
    menu_tree_link_reverse(viewNode, 0, 1);
    goto tail;
c9a:
    itemNode = ((VtblD1744 *)viewNode)->m3();
    expanded = *(u8 *)((u8 *)itemNode + 16) == 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3())
        menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
    goto tail;
cda:
    itemNode = ((VtblD1744 *)viewNode)->m3();
    expanded = *(u8 *)((u8 *)itemNode + 16) == 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (!((VtblD1744 *)itemNode)->m3())
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = *(u8 *)((u8 *)itemNode + 16) == 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3())
        menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
    goto tail;
nchain:
    itemNode = ((VtblD1744 *)viewNode)->m3();
    expanded = *(u8 *)((u8 *)itemNode + 16) == 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (!((VtblD1744 *)itemNode)->m3())
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = *(u8 *)((u8 *)itemNode + 16) == 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (!((VtblD1744 *)itemNode)->m3())
        goto tail;
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = *(u8 *)((u8 *)itemNode + 16) == 0;
    menu_tree_compare(itemNode, 0, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3())
        menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), 0, 1);
tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off
/* Commits the pause-menu item view's selection: stores the chosen entry's id,
 * copies the selection header into the game settings, resumes from settings_reload_and_stop_stream
 * and - unless a default-bg dialog takes over - refreshes the item tree and sets
 * the HUD UI effect state to 2.
 * NOTE (same execution): no byte-identical twin; item_view_update shares the
 * selected-entry lookup, and skirmish_faction_select_apply_item_effect shares
 * the id-storing prefix, but their follow-up work differs. */
void item_view_commit_selection(void *view) {
    s32 settings_reload_and_stop_stream(s32);
    void game_settings_store_item_view_header(void *);
    s32 get_hud_context(void);
    void hud_set_effect_state_for_ui_state(s32, s32);
    void menu_tree_refresh(void *, s32);
    s32 show_default_bg_dialog(void *);
    s32 mode;
    u8 selectedIndex;
    u8 selectedIndexAfter;
    void *list;
    void *listAfter;
    void *entry;
    void *entryAfter;

    M2C_FIELD(view, u8 *, ITEM_VIEW_SPECIAL_MODE) = 0;
    list = M2C_FIELD(view, void **, ITEM_VIEW_ACTIVE_LIST);
    selectedIndex = M2C_FIELD(list, u8 *, USER_LIST_SELECTED_INDEX);
    if ((selectedIndex != USER_LIST_NONE) && ((u32)selectedIndex < (u8)M2C_FIELD(list, u32 *, USER_LIST_HIT_COUNT))) {
        entry = ((void **)M2C_FIELD(list, void **, USER_LIST_ITEMS))[selectedIndex];
    } else {
        entry = NULL;
    }
    M2C_FIELD(view, s32 *, ITEM_VIEW_SELECTED_ID) = M2C_FIELD(entry, s32 *, USER_LIST_ENTRY_DATA);
    game_settings_store_item_view_header((u8 *)view + ITEM_VIEW_SETTINGS_HEADER);
    mode = settings_reload_and_stop_stream(0);
    M2C_FIELD(view, u8 *, ITEM_VIEW_SELECTION_CHANGED) = 0;
    switch (mode) {
    case 0:
        break;
    case 1:
    default:
        if (show_default_bg_dialog(view) != 0) {
            return;
        }
        break;
    }
    listAfter = M2C_FIELD(view, void **, ITEM_VIEW_ACTIVE_LIST);
    if (listAfter != NULL) {
        selectedIndexAfter = M2C_FIELD(listAfter, u8 *, USER_LIST_SELECTED_INDEX);
        if ((selectedIndexAfter != USER_LIST_NONE) && ((u32)selectedIndexAfter < (u8)M2C_FIELD(listAfter, u32 *, USER_LIST_HIT_COUNT))) {
            entryAfter = ((void **)M2C_FIELD(listAfter, void **, USER_LIST_ITEMS))[selectedIndexAfter];
        } else {
            entryAfter = NULL;
        }
        menu_tree_refresh(view, M2C_FIELD(entryAfter, s32 *, USER_LIST_ENTRY_DATA));
    }
    hud_set_effect_state_for_ui_state(get_hud_context(), 2);
}
#pragma thumb on
/*
 * Handle the result of the modal choice dialog built by item_view_build_scene.
 * Only when the dialog's owner matches the handle cached at ITEM_VIEW_SPECIAL_DIALOG
 * does it act: apply (choice 0) rebuilds the item menu chain, clears the cached
 * handle and the special-mode flag, then rebuilds the scene; cancel (choice 1)
 * just rebuilds the chain and clears the handle.
 * NOTE (same execution): user_pause_menu_retry_result_confirm_result, customize_army_confirm_result and
 * user_pause_menu_score_screen_confirm_result share the same owner-check /
 * selection-switch skeleton with different actions and offsets.
 */
void item_view_choice_callback(void *itemView, void *dialogScreen) {
    void item_view_build_scene(void *);
    void item_menu_rebuild_chain(s32);
    s32 dialogOwner;

    dialogOwner = *(s32 *)((u8 *)itemView + ITEM_VIEW_SPECIAL_DIALOG);
    if (*(s32 *)((u8 *)dialogScreen + DIALOG_OWNER) != dialogOwner) {
        return;
    }
    switch (*(s32 *)((u8 *)dialogScreen + DIALOG_SELECTION)) {
    case 0:
        item_menu_rebuild_chain(dialogOwner);
        *(s32 *)((u8 *)itemView + ITEM_VIEW_SPECIAL_DIALOG) = 0;
        *(u8 *)((u8 *)itemView + ITEM_VIEW_SPECIAL_MODE) = 0;
        item_view_build_scene(itemView);
        break;
    case 1:
        item_menu_rebuild_chain(dialogOwner);
        *(s32 *)((u8 *)itemView + ITEM_VIEW_SPECIAL_DIALOG) = 0;
        break;
    }
}
/*
 * Finish the deferred item-view redraw: clear the pending-redraw byte, reset both
 * menu-tree focus transfers, clear the UI manager's deferred widgets and gfx list,
 * switch the sub-screen to BG mode 7, recreate the main-menu screen and switch the
 * UI-state effect off.
 * NOTE (same execution): user_profile_select_redraw runs the same transfer reset,
 * UI clear, mode-7 reprogramming and main-menu recreate chain; it clears a different
 * flag and skips the final ui_state_effect_set_active call, so this function has no
 * byte-identical twin.
 */
void item_view_redraw_complete(void *itemView) {
    void *get_or_create_main_menu_screen(void *parent);
    void menu_tree_transfer_clear_primary(void);
    void menu_tree_transfer_clear_secondary(void);
    void ui_manager_clear_deferred_widgets(void);
    void ui_state_effect_set_active(s32 slotId);

    M2C_FIELD(itemView, u8 *, ITEM_VIEW_PENDING_REDRAW) = 0;
    menu_tree_transfer_clear_secondary();
    menu_tree_transfer_clear_primary();
    ui_manager_clear_deferred_widgets();
    *(s32 *)REG_DISPCNT_SUB = (*(s32 *)REG_DISPCNT_SUB & DISPCNT_BG_MODE_CLEAR_MASK) | (7 << 10);
    get_or_create_main_menu_screen(0);
    ui_state_effect_set_active(1);
}

/*
 * Sets up the pause-menu item view from the descriptor list at itemView+28.
 * Calls user_screen_type_slot_08 first, then walks the descriptors (count at
 * +2, first at +3): each one's info block carries an id at +2, used here to
 * place position widgets (343..345), configure/select/animate the view
 * (346..348), or record the cursor and extra objects (25, 329, 330).  The
 * handler-kind nibble at info+0 selects a per-type callback (kinds 8, 1, 9);
 * the first selected item is linked to the configured view, and the view mode
 * and scene are finalized.
 * No other function has identical execution: user_opponent_setup_slot_08 and
 * user_skirmish_faction_select_slot_08 share the item-list walk but use
 * different item ids and callbacks.
 */
void item_view_setup_items(void *itemView, s32 itemList) {
    void user_screen_type_slot_08(void *, s32), item_view_set_mode(void *), item_view_configure(void *, void *), ui_manager_set_active_widget(void *);
    void item_view_set_transform(void *, s32 *, s32 *, s32 *, u16), widget_attach_effect(void *, void *, s32, s32), scroll_widget_set_linked_list(void *, void *);
    extern M2C_UNK item_view_configure_item_callback, func_020ade80, credits_item_button_callback, user_options_flag_toggle_callback;
    void *item, *info, *entry, *firstItem = 0;
    u32 itemIndex, handlerKind;
    s32 itemId;
    s32 placeX1, placeY1, placeZ1, placeX2, placeY2, placeZ2, placeX3, placeY3, placeZ3;
    user_screen_type_slot_08(itemView, itemList);
    for (itemIndex = 0; itemIndex < M2C_FIELD(M2C_FIELD(itemView, void **, 28), u8 *, 2); itemIndex++) {
        item = ((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3];
        info = M2C_FIELD(item, void **, 4);
        itemId = info ? M2C_FIELD(info, u16 *, 2) : ITEM_VIEW_ITEM_INVALID;
        if (itemId == ITEM_VIEW_ITEM_INVALID)
            continue;
        switch (itemId) {
        case ITEM_VIEW_ITEM_PLACE_1:
            placeX1 = 0;
            placeY1 = 520192;
            placeZ1 = 0;
            item_view_set_transform(item, &placeX1, &placeY1, &placeZ1, 11);
            break;
        case ITEM_VIEW_ITEM_PLACE_2:
            placeX2 = 0;
            placeY2 = 520192;
            placeZ2 = 0;
            item_view_set_transform(item, &placeX2, &placeY2, &placeZ2, 11);
            break;
        case ITEM_VIEW_ITEM_PLACE_3:
            placeX3 = 0;
            placeY3 = 520192;
            placeZ3 = 0;
            item_view_set_transform(item, &placeX3, &placeY3, &placeZ3, 11);
            break;
        case ITEM_VIEW_ITEM_ANIMATE:
            widget_attach_effect((u8 *)itemView + 72, item, 0, 0);
            break;
        case ITEM_VIEW_ITEM_CONFIGURE:
            item_view_configure(itemView, item);
            M2C_FIELD(((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3], void **, 8) = &item_view_configure_item_callback;
            widget_attach_effect((u8 *)itemView + 72, M2C_FIELD(itemView, void **, 64), 0, 0);
            break;
        case ITEM_VIEW_ITEM_FIRST:
            M2C_FIELD(item, u8 *, 91) = 1;
            firstItem = item;
            M2C_FIELD(((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3], void **, 8) = &func_020ade80;
            widget_attach_effect((u8 *)itemView + 72, item, 0, 0);
            break;
        case ITEM_VIEW_ITEM_CURSOR:
            M2C_FIELD(itemView, void **, 68) = item;
            break;
        case ITEM_VIEW_ITEM_EXTRA_A:
            M2C_FIELD(itemView, void **, 124) = item;
            break;
        case ITEM_VIEW_ITEM_EXTRA_B:
            M2C_FIELD(itemView, void **, 120) = item;
            break;
        }
        entry = ((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3];
        info = M2C_FIELD(entry, void **, 4);
        handlerKind = info ? (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 8)
            M2C_FIELD(entry, void **, 8) = &func_020ade80;
        entry = ((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3];
        info = M2C_FIELD(entry, void **, 4);
        handlerKind = info ? (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 1)
            M2C_FIELD(entry, void **, 8) = &credits_item_button_callback;
        entry = ((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3];
        info = M2C_FIELD(entry, void **, 4);
        handlerKind = info ? (u32)(M2C_FIELD(info, u8 *, 0) << 24) >> 28 : 14;
        if (handlerKind == 9) {
            M2C_FIELD(entry, u8 *, 145) = 0;
            M2C_FIELD(((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3], u8 *, 144) = 0;
            M2C_FIELD(((void **)M2C_FIELD(itemView, void **, 28))[itemIndex + 3], void **, 8) = &user_options_flag_toggle_callback;
        }
    }
    if (firstItem)
        scroll_widget_set_linked_list(firstItem, M2C_FIELD(itemView, void **, 64));
    item_view_set_mode(itemView);
    ui_manager_set_active_widget(itemView);
}

#pragma thumb on
/*
 * Sets an item-view widget's 3D transform: copies the fixed-point (x, y, z)
 * position from the three pointers into the widget, writes 1 and the angle
 * into the u16 pair at ITEM_VIEW_OBJ_ANGLE_VALID / ITEM_VIEW_OBJ_ANGLE, and
 * marks the widget transformed in its info flag byte.
 * NOTE (same execution): scroll_widget_set_slider_params (main_020E8088.c) is the same body with
 * both u16 values supplied as arguments instead of fixed 1 / rotation.
 */
void item_view_set_transform(void *self, s32 *posXPtr, s32 *posYPtr, s32 *posZPtr, u16 rotation) {
    void fx_copy(void *, s32 *);
    s32 x;
    s32 y;
    s32 z;
    u8 *infoFlags;

    x = *posXPtr;
    fx_copy((u8 *)self + ITEM_VIEW_OBJ_POS_X, &x);
    y = *posYPtr;
    fx_copy((u8 *)self + ITEM_VIEW_OBJ_POS_Y, &y);
    z = *posZPtr;
    fx_copy((u8 *)self + ITEM_VIEW_OBJ_POS_Z, &z);
    *(u16 *)((u8 *)self + ITEM_VIEW_OBJ_ANGLE_VALID) = 1;
    *(u16 *)((u8 *)self + ITEM_VIEW_OBJ_ANGLE) = rotation;
    infoFlags = *(u8 **)((u8 *)self + USER_TAB_ITEM_INFO);
    *infoFlags |= ITEM_VIEW_TRANSFORM_FLAG;
}
