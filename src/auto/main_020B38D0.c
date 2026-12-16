/* 17 functions from 0x020B38D0 to 0x020B486C (main), found by ds-decomp. */
#include "common.h"
#include "menu_node.h"
extern void *g_item_objects[];
#pragma cplusplus on
#pragma cplusplus off


#pragma thumb on
#pragma cplusplus on
struct Slot3d7c {
    s32 a;
    void *b;
    s32 c;
    s32 d;
};
struct Block3d7c {
    struct Slot3d7c slots[9];
    u32 tail[2];
};
struct Host3d7c {
    u8 pad0[80];
    struct Block3d7c blocks[2];
    u8 pad1[196];
    s32 srcA[9];
    void *srcB[9];
    s32 srcC[9];
};
extern "C" void *equipment_menu_create(int);
extern "C" void menu_tree_compare(void *, void *, int, int);
extern "C" void menu_tree_link_reverse(void *, void *, int);
extern "C" int get_hud_context();
extern "C" void hud_set_effect_state_for_ui_state(int, int);
extern "C" void hud_set_mode(int, int);
extern "C" void hud_request_graphic(int, int);
#pragma cplusplus on
/*
 * Applies the selected item on the campaign/customize-army setup screen: if the
 * item has no detail view (or its detail kind still asks for the menu view) a
 * menu detail effect is created, then the three-level menu tree is walked with
 * mode-1 comparison events and the slot is marked as selected.
 * The b1a / b2c / b6c / nchain blocks have the same execution as the primary
 * chain, each with one fewer tree level to visit. menu_tree_refresh,
 * menu_tree_link_reverse and customize_army_apply_item share the same tree walk but
 * differ in setup and tail, so none has identical execution to this function.
 */
extern "C" void campaign_setup_apply_item(s32 slot) {
    void *itemNode;
    void *slotNode;
    s32 expanded;
    s32 itemIndex;

    slotNode = (void *)slot;
    itemIndex = *(s32 *)((u8 *)slotNode + ARMY_SLOT_ITEM_INDEX);
    if (itemIndex < ARMY_ITEM_COUNT) {
        itemNode = ((void **)g_item_objects)[itemIndex];
    } else {
        itemNode = NULL;
    }
    if (itemNode == NULL || (*(void **)((u8 *)itemNode + ITEM_VIEW_NODE_DETAIL) ? *(u8 *)(*(u8 **)((u8 *)itemNode + ITEM_VIEW_NODE_DETAIL) + ITEM_VIEW_DETAIL_KIND) : 255) == ITEM_VIEW_DETAIL_REBUILD_MENU) {
        itemNode = equipment_menu_create(0);
    }
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto nchain;
    }
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b6c;
    }
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b2c;
    }
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)slotNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(slotNode, itemNode, expanded, 1);
    if (((MenuNodeVtbl *)slotNode)->next() == 0) {
        goto tail;
    }
    if (itemNode == NULL) {
        goto b1a;
    }
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    menu_tree_link_reverse(slotNode, ((MenuNodeVtbl *)itemNode)->next(), 1);
    goto tail;

b1a:
    slotNode = ((MenuNodeVtbl *)slotNode)->next();
    menu_tree_link_reverse(slotNode, NULL, 1);
    goto tail;

b2c:
    itemNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), NULL, 1);
    goto tail;

b6c:
    itemNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) {
        goto tail;
    }
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), NULL, 1);
    goto tail;

nchain:
    itemNode = ((MenuNodeVtbl *)slotNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) {
        goto tail;
    }
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) {
        goto tail;
    }
    itemNode = ((MenuNodeVtbl *)itemNode)->next();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((MenuNodeVtbl *)itemNode)->next() == 0) {
        goto tail;
    }
    menu_tree_link_reverse(((MenuNodeVtbl *)itemNode)->next(), NULL, 1);

tail:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
    hud_set_mode(get_hud_context(), 6);
    hud_request_graphic(get_hud_context(), 15);
    *(u8 *)((u8 *)slot + ARMY_SLOT_SELECTED_FLAG) = 1;
}
#pragma cplusplus off

static inline u8 *campaign_setup_slot_base(u8 *p, s32 index) {
    return p + index * 152;
}

#pragma opt_schedule off
/* Same execution as the target: item setup, animation state, and slot flag updates. */
