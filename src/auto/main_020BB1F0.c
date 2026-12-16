/* 21 functions from 0x020BB1F0 to 0x020BC1DC (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Func020bbe88Node {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual Func020bbe88Node *next();
};
#pragma cplusplus off

#pragma thumb on

void *user_join_wifi_game_slot_00(void *node) {
    void user_join_wifi_game_clear_entry_list(void *);
    void user_join_wifi_game_release_menu_entries(void *);
    M2C_UNK item_object_base_cleanup(void *);
    extern M2C_UNK g_join_wifi_game_node_vtable;

    /* Plain (non-deleting) destructor for a join-wifi-game node (vtable slot 00):
     * reinstall the node's vtable, free every list-entry data effect, release the four
     * cached menu handles, then run the item-object base dispose without freeing the
     * node itself. NOTE (same execution): user_join_wifi_game_slot_01 adds a trailing
     * effect_free (the deleting destructor), and user_credits_slot_01 /
     * user_screen_type_slot_00 are the same slot-01/slot-00 pair over other classes. */
    M2C_FIELD(node, M2C_UNK **, 0) = &g_join_wifi_game_node_vtable;
    user_join_wifi_game_clear_entry_list(node);
    user_join_wifi_game_release_menu_entries(node);
    item_object_base_cleanup(node);
    return node;
}

void *user_join_wifi_game_slot_01(void *node) {
    M2C_UNK effect_free(void *);
    void user_join_wifi_game_clear_entry_list(void *);
    void user_join_wifi_game_release_menu_entries(void *);
    M2C_UNK item_object_base_cleanup(void *);
    extern M2C_UNK g_join_wifi_game_node_vtable;

    /* Deleting destructor (join-wifi-game node vtable slot 01): reinstall the node's
     * vtable, free every list-entry data effect, release the four cached menu handles,
     * run the item-object base dispose, then free the node itself. NOTE (same execution):
     * user_join_wifi_game_slot_00 is the identical teardown without effect_free (the
     * complete-object destructor), and user_credits_slot_01 / user_screen_type_slot_00
     * are the same slot-01/slot-00 pair over different classes. */
    M2C_FIELD(node, M2C_UNK **, 0) = &g_join_wifi_game_node_vtable;
    user_join_wifi_game_clear_entry_list(node);
    user_join_wifi_game_release_menu_entries(node);
    item_object_base_cleanup(node);
    effect_free(node);
    return node;
}

void user_join_wifi_game_clear_entry_list(void *screen) {
    M2C_UNK effect_free(void *);
    M2C_UNK user_list_clear_deep(void *);
    u8 *list;
    u8 index;
    u8 *entry;

    /* Free each join-wifi-game list entry's data effect, clear its data pointer,
     * then deep-clear the list. No byte-identical twin is known; the entry lookup
     * shares its bounds check with func_020b685c and user_list_attach_effect. */
    list = *(u8 **)((u8 *)screen + JOIN_WIFI_SCREEN_LIST_WIDGET);
    if (list != NULL) {
        index = 0;
        if ((u8) * (volatile s32 *)(list + USER_LIST_HIT_COUNT) != 0) {
            do {
                if (index != USER_LIST_NONE && index < (u8) * (volatile s32 *)(list + USER_LIST_HIT_COUNT)) {
                    entry = *(u8 **)(*(u8 **)(list + USER_LIST_ITEMS) + (index << 2));
                } else {
                    entry = NULL;
                }
                effect_free(*(void **)(entry + USER_LIST_ENTRY_DATA));
                *(u32 *)(entry + USER_LIST_ENTRY_DATA) = 0;
                index = (u8)(index + 1);
                list = *(u8 **)((u8 *)screen + JOIN_WIFI_SCREEN_LIST_WIDGET);
            } while (index < (u8) * (volatile s32 *)(list + USER_LIST_HIT_COUNT));
        }
        user_list_clear_deep(list);
    }
}

#pragma cplusplus on
/* Get (or build) the item-25 "join wifi game" menu and merge it into the parent
 * menu tree, comparing up to three levels of child nodes and merging the deepest
 * pair through menu_tree_link_tail. Same execution as menu_clone_node_chain, equipment_menu_create,
 * get_or_create_item28_screen and the other item-menu builders of this family. */
extern "C" void *user_join_wifi_game_build_menu(void *parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *user_join_wifi_game_node_init(void *);
    void *get_item_object(M2C_UNK);
    void *get_or_create_menu_child(void *);
    M2C_UNK menu_tree_compare(void *, void **, M2C_UNK, M2C_UNK);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_join_wifi_game_text_data;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *newNode;
    newNode = get_item_object(25);
    if (!newNode) {
        newNode = effect_alloc(96, &g_join_wifi_game_text_data, 83);
        if (newNode)
            newNode = user_join_wifi_game_node_init(newNode);
    } else {
        M2C_FIELD(newNode, void **, 92) = get_or_create_menu_child(NULL);
        *M2C_FIELD(M2C_FIELD(newNode, void **, 88), u8 **, 4) &= ~2;
    }
    menu_tree_compare(parent, (void **)newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((Func020bbe88Node *)newNode)->next()) {
        if (parent) {
            src1 = ((Func020bbe88Node *)parent)->next();
            dst1 = ((Func020bbe88Node *)newNode)->next();
            menu_tree_compare(src1, (void **)dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020bbe88Node *)dst1)->next()) {
                if (src1) {
                    src2 = ((Func020bbe88Node *)src1)->next();
                    dst2 = ((Func020bbe88Node *)dst1)->next();
                    menu_tree_compare(src2, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020bbe88Node *)dst2)->next()) {
                        if (src2) {
                            src3 = ((Func020bbe88Node *)src2)->next();
                            dst3 = ((Func020bbe88Node *)dst2)->next();
                            menu_tree_compare(src3, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020bbe88Node *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((Func020bbe88Node *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((Func020bbe88Node *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((Func020bbe88Node *)dst2)->next();
                            menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((Func020bbe88Node *)dst3)->next()) {
                                menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((Func020bbe88Node *)dst1)->next();
                    menu_tree_compare(0, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((Func020bbe88Node *)dst2)->next()) {
                        dst3 = ((Func020bbe88Node *)dst2)->next();
                        menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((Func020bbe88Node *)dst3)->next()) {
                            menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((Func020bbe88Node *)newNode)->next();
            menu_tree_compare(0, (void **)dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((Func020bbe88Node *)dst1)->next()) {
                dst2 = ((Func020bbe88Node *)dst1)->next();
                menu_tree_compare(0, (void **)dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((Func020bbe88Node *)dst2)->next()) {
                    dst3 = ((Func020bbe88Node *)dst2)->next();
                    menu_tree_compare(0, (void **)dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((Func020bbe88Node *)dst3)->next()) {
                        menu_tree_link_tail(((Func020bbe88Node *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return newNode;
}
#pragma cplusplus off

/* Marks the join-wifi-game screen's four owned menu-event handles for release and
 * clears each slot: dialog, list, kind-7 and detail. NOTE (same execution):
 * func_020ba134 releases the very same four handles in a different order, and
 * user_pause_menu_entries_release runs the same teardown over different fields. */
void user_join_wifi_game_release_menu_entries(void *screen) {
    M2C_UNK ref_handle_mark_release(void *);
    if (M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DIALOG_ENTRY) != 0) {
        ref_handle_mark_release(screen + JOIN_WIFI_SCREEN_DIALOG_ENTRY);
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DIALOG_ENTRY) = 0;
    }
    if (M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_MENU_ENTRY) != 0) {
        ref_handle_mark_release(screen + JOIN_WIFI_SCREEN_MENU_ENTRY);
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_MENU_ENTRY) = 0;
    }
    if (M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_KIND7_ENTRY) != 0) {
        ref_handle_mark_release(screen + JOIN_WIFI_SCREEN_KIND7_ENTRY);
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_KIND7_ENTRY) = 0;
    }
    if (M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DETAIL_ENTRY) != 0) {
        ref_handle_mark_release(screen + JOIN_WIFI_SCREEN_DETAIL_ENTRY);
        M2C_FIELD(screen, s32 *, JOIN_WIFI_SCREEN_DETAIL_ENTRY) = 0;
    }
}

s32 join_wifi_game_node_action(void *node, M2C_UNK screen) {
    s32 handled;
    u8 flag29;

    /* Join-wifi-game node activation callback: with the gate and modal flags clear and
     * the action code set to JOIN_WIFI_GAME_NODE_ACT_SYNC, resync the screen's menu and
     * report whether an action ran. NOTE (same execution): func_020d7dbc, cheats_menu_node_action,
     * user_store_mini_figs_input_handler and user_store_maps_node_action are byte-identical apart from the
     * callee. */
    handled = 0;
    if ((M2C_FIELD(node, s32 *, JOIN_WIFI_GAME_NODE_GATE) == 0) && (M2C_FIELD(node, u8 *, JOIN_WIFI_GAME_NODE_FLAG28) == 0)) {
        flag29 = M2C_FIELD(node, u8 *, JOIN_WIFI_GAME_NODE_FLAG29);
        if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, JOIN_WIFI_GAME_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, JOIN_WIFI_GAME_NODE_ACTION) == JOIN_WIFI_GAME_NODE_ACT_SYNC)) {
            user_join_wifi_game_sync_menu(screen);
            handled = 1;
        }
    }
    return handled;
}
