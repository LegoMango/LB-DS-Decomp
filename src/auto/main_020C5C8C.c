/* 17 functions from 0x020C5C8C to 0x020C6B10 (main), found by ds-decomp. */
#include "common.h"

/* Readable aliases: build_skirmish_result_label formats one of the string pairs
 * below into a result UI object. The first member of each pair is the victory
 * label (win flag set), the second the defeat label. */
#define build_skirmish_result_label func_020c63e8
#define g_match_result_state  g_skirmish_session_state
#define g_stage_flags         data_0215720c
#define g_result_label_root   data_0214da10
#define g_result_label_0_win  data_0214d6f4
#define g_result_label_0_lose data_0214d700
#define g_result_label_1_win  data_0214d70c
#define g_result_label_1_lose data_0214d718
#define g_result_label_20_win  data_0214d724
#define g_result_label_20_lose data_0214d730
#define g_result_label_21_win  data_0214d73c
#define g_result_label_21_lose data_0214d748
#define g_result_label_40_win  data_0214d754
#define g_result_label_40_lose data_0214d760
#define g_result_label_41_win  data_0214d76c
#define g_result_label_41_lose data_0214d778
#define g_result_label_60_win  data_0214d784
#define g_result_label_60_lose data_0214d790
#define g_result_label_61_win  data_0214d79c
#define g_result_label_61_lose data_0214d7a8
#define g_result_label_81_win  data_0214d7b4
#define g_result_label_81_lose data_0214d7c0
#define g_result_label_80_win  data_0214d7cc
#define g_result_label_80_lose data_0214d7d8
#define g_result_label_100_win  data_0214d7e4
#define g_result_label_100_lose data_0214d7f0
#define g_result_label_101_win  data_0214d7fc
#define g_result_label_101_lose data_0214d808
#define g_result_label_149_win  data_0214d814
#define g_result_label_149_lose data_0214d828
#define g_result_label_179_win  data_0214d83c
#define g_result_label_179_lose data_0214d84c
#define g_result_label_180_win  data_0214d85c
#define g_result_label_180_lose data_0214d874
#define g_result_label_178_win  data_0214d888
#define g_result_label_178_lose data_0214d8a0
#define g_result_label_161_win  data_0214d8b4
#define g_result_label_161_lose data_0214d8c8
#define g_result_label_175_win  data_0214d8dc
#define g_result_label_175_lose data_0214d8f0
#define g_result_label_176_win  data_0214d904
#define g_result_label_176_lose data_0214d914
#define g_result_label_145_win  data_0214d924
#define g_result_label_145_lose data_0214d93c
#define g_result_label_177_win  data_0214d950
#define g_result_label_177_lose data_0214d960
#define g_result_label_133_win  data_0214d970
#define g_result_label_133_lose data_0214d988
#define g_result_label_129_win  data_0214d9a0
#define g_result_label_129_lose data_0214d9b4
#define g_result_label_165_win  data_0214d9c8
#define g_result_label_165_lose data_0214d9dc
#define g_result_label_181_win  data_0214d9f0
#define g_result_label_181_lose data_0214da00

#pragma cplusplus on
struct Func020c5f40Node {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual Func020c5f40Node *next();
};
#pragma cplusplus off
/* Readable alias for the file-local score-menu-tree node interface: vtable slot 3
 * (the next() method) walks the linked chain of screen nodes. */
#define ScoreMenuTreeNode Func020c5f40Node

#pragma thumb on
s32 user_skirmish_score_slot_12(void *arg0, s32 arg1) {
    s32 func_02088454();
    M2C_UNK func_02088974();
    M2C_UNK func_0208898c(s32, M2C_UNK);
    M2C_UNK func_020ae174(M2C_UNK *, void *, s32);
    M2C_UNK func_020ae208(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_020ae22c(M2C_UNK *, M2C_UNK *);
    s32 func_020ae304(M2C_UNK *);
    M2C_UNK func_020e0a4c();
    M2C_UNK func_020f19f8(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    M2C_UNK func_020f1ba0(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK data_0214d640;
    extern M2C_UNK data_0214d644;
    extern M2C_UNK data_0214d650;
    extern s32 data_021571a4;
    extern M2C_UNK data_02157484;
    extern M2C_UNK func_020c5e1c;
    M2C_UNK spFC[3];
    M2C_UNK spEC[4];
    M2C_UNK spC0[11];
    M2C_UNK spB4[3];
    M2C_UNK spA4[4];
    M2C_UNK sp78[11];
    M2C_UNK sp6C[3];
    M2C_UNK sp60[3];
    M2C_UNK sp54[3];
    M2C_UNK sp48[3];
    M2C_UNK sp3C[3];
    M2C_UNK sp30[3];
    M2C_UNK sp24[3];
    M2C_UNK sp18[3];
    M2C_UNK spC[3];
    M2C_UNK sp0[3];

    /* Execution is the same as the target for both skirmish-score UI init paths. */
    /* NOTE (same execution): both dialog-setup branches run identical steps; only constants (363/341 vs 359/341) and stack slots differ. */
    if (arg1 != 0) {
        func_0208898c(func_02088454(), 0);
        func_02088454();
        func_02088974();
    }

    {
        register u8 flag asm("r1") = M2C_FIELD(arg0, u8 *, 280);
        if (flag == 0) {
            if (M2C_FIELD(&data_02157484, u8 *, 8) != 0) {
                M2C_FIELD(arg0, u8 *, 280) = 1U;
                func_020e0a4c();
                func_020ae174((M2C_UNK *)spC0, arg0, 65535);
                M2C_FIELD((M2C_UNK *)spC0, s16 *, 24) = 363;
                func_020ae208((M2C_UNK *)spC0, 341, 1, 0);
                func_020ae22c((M2C_UNK *)spC0, &func_020c5e1c);
                func_020f1710((M2C_UNK *)sp6C, &data_0214d640);
                func_020f1710((M2C_UNK *)sp60, &data_0214d644);
                func_020f19f8((M2C_UNK *)sp54, (M2C_UNK *)sp6C, (M2C_UNK *)sp60);
                func_020f1710((M2C_UNK *)sp48, &data_0214d650);
                func_020f19f8((M2C_UNK *)sp3C, (M2C_UNK *)sp54, (M2C_UNK *)sp48);
                func_020f1ba0((M2C_UNK *)spFC, (M2C_UNK *)sp3C);
                func_020f187c((M2C_UNK *)sp3C);
                func_020f187c((M2C_UNK *)sp48);
                func_020f187c((M2C_UNK *)sp54);
                func_020f187c((M2C_UNK *)sp60);
                func_020f187c((M2C_UNK *)sp6C);
                M2C_FIELD(arg0, s32 *, 276) = func_020ae304((M2C_UNK *)spC0);
                func_020f187c((M2C_UNK *)spFC);
                func_020f187c((M2C_UNK *)spEC);
            } else if ((u32)(data_021571a4 - 5) <= 2U) {
                M2C_FIELD(arg0, u8 *, 280) = 1U;
                func_020e0a4c();
                func_020ae174((M2C_UNK *)sp78, arg0, 65535);
                M2C_FIELD((M2C_UNK *)sp78, s16 *, 24) = 359;
                func_020ae208((M2C_UNK *)sp78, 341, 1, 0);
                func_020ae22c((M2C_UNK *)sp78, &func_020c5e1c);
                func_020f1710((M2C_UNK *)sp30, &data_0214d640);
                func_020f1710((M2C_UNK *)sp24, &data_0214d644);
                func_020f19f8((M2C_UNK *)sp18, (M2C_UNK *)sp30, (M2C_UNK *)sp24);
                func_020f1710((M2C_UNK *)spC, &data_0214d650);
                func_020f19f8((M2C_UNK *)sp0, (M2C_UNK *)sp18, (M2C_UNK *)spC);
                func_020f1ba0((M2C_UNK *)spB4, (M2C_UNK *)sp0);
                func_020f187c((M2C_UNK *)sp0);
                func_020f187c((M2C_UNK *)spC);
                func_020f187c((M2C_UNK *)sp18);
                func_020f187c((M2C_UNK *)sp24);
                func_020f187c((M2C_UNK *)sp30);
                M2C_FIELD(arg0, s32 *, 276) = func_020ae304((M2C_UNK *)sp78);
                func_020f187c((M2C_UNK *)spB4);
                func_020f187c((M2C_UNK *)spA4);
            }
        } else {
            goto end;
        }
    }

end:
    return 1;
}
/* NOTE (same execution): the two dialog-setup branches above run identical
 * steps (dialog_init, choice, callback, text concat chain, cleanup); only the
 * constants (363/341 vs 359/341, order strings) and stack slots differ.
 * The byte-level residual vs target is Thumb branch lowering (beq;b + pad). */
#pragma opt_common_subs reset
/* Rebuilds the skirmish-score item menu when the dialog being torn down is the one
 * cached on the score screen, then clears that cached handle.
 * NOTE (same execution): main_menu_dialog_rebuild_items does the same owner/handle
 * comparison and chain rebuild, differing only in the score screen's field offset. */
void skirmish_score_dialog_rebuild_items(void *itemView, void *dialog) {
    M2C_UNK item_menu_rebuild_chain(s32);
    if (M2C_FIELD(dialog, s32 *, DIALOG_OWNER) == M2C_FIELD(itemView, s32 *, SKIRMISH_SCORE_DIALOG_HANDLE)) {
        item_menu_rebuild_chain(M2C_FIELD(itemView, s32 *, SKIRMISH_SCORE_DIALOG_HANDLE));
        M2C_FIELD(itemView, s32 *, SKIRMISH_SCORE_DIALOG_HANDLE) = 0;
    }
}

#pragma thumb on
s32 skirmish_score_action_callback(void *widget, s32 event, void *screen) {
    s32 user_button_widget_handle_input(void);
    M2C_UNK user_skirmish_score_show_rewards(void *);
    M2C_UNK skirmish_score_close_screen(void *);
    s32 handled = 0;

    /* Button-widget click handler for the skirmish score screen: on activation it
     * reads the clicked item's info id, then opens the rewards view (552) or leaves
     * the screen (810), passing the screen through as the owner. Returns 1 when a
     * button was handled, 0 otherwise.
     * NOTE (same execution, not byte-identical): maps_purchase_callback,
     * user_store_hints_purchase_callback, concept_art_purchase_callback,
     * campaign_score_button_callback (campaign score), score_screen_rebuild_button_callback and
     * rewards_slideshow_button_handler share this button-input / info-id / sentinel
     * / dispatch skeleton; only the ids and callees differ. */
    if (user_button_widget_handle_input() == UI_BTN_RESULT_ACTIVATE) {
        void *info = M2C_FIELD(widget, void **, USER_TAB_ITEM_INFO);
        u32 id = (info != NULL) ? M2C_FIELD(info, u16 *, USER_TAB_ITEM_ID) : USER_TAB_INVALID_ITEM_ID;
        if (id == USER_TAB_INVALID_ITEM_ID) {
            return 0;
        }
        switch (id) {
        case SKIRMISH_SCORE_WID_REWARDS:
            user_skirmish_score_show_rewards(screen);
            handled = 1;
            break;
        case SKIRMISH_SCORE_WID_CLOSE:
            skirmish_score_close_screen(screen);
            handled = 1;
            break;
        }
    }
    return handled;
}

#pragma thumb on
/* Slot 9 (update) handler for the skirmish-score result screen: forward-update the
 * screen's visible per-unit score rows while the score tree's refresh bit is set,
 * run the shared achievements-top-screen update, then clear that refresh bit.
 * NOTE (same execution): the row walk and the final refresh-bit clear are the same
 * as user_score_screen_slot_09; the trailing clear also repeats the one already
 * performed inside user_achievements_top_screen_slot_09. */
void user_skirmish_score_slot_09(void *screen) {
    M2C_UNK user_achievements_top_screen_slot_09(void *);
    M2C_UNK user_list_items_forward_update(void *, u32, void *);
    unsigned int rowIndex;
    register void *row;
    u8 *treeFlags;

    rowIndex = 0;
    if (rowIndex < *(u8 *)((u8 *)screen + SKIRMISH_SCORE_ROW_CURSOR)) {
        row = (u8 *)screen + SKIRMISH_SCORE_ROW_BASE;
        do {
            user_list_items_forward_update(row, (u32)(**(u8 **)((u8 *)screen + SCORE_TREE_SLOT) << 26) >> 31, screen);
            row = (u8 *)row + SCORE_ROW_STRIDE;
            ++rowIndex;
        } while (rowIndex < *(u8 *)((u8 *)screen + SKIRMISH_SCORE_ROW_CURSOR));
    }
    user_achievements_top_screen_slot_09(screen);
    treeFlags = *(u8 **)((u8 *)screen + SCORE_TREE_SLOT);
    *treeFlags &= ~SCORE_TREE_REFRESH_FLAG;
}
/* Vtable slot 3 (child-node getter) of the skirmish score screen: returns the
 * child sub-tree handle cached at MENU_NODE_CHILD (+60).
 * NOTE (same execution): byte-identical to the other user-screen slot_03
 * child-node getters (user_options_get_child_node,
 * user_campaign_score_get_child_node, user_single_player_menu_get_child_node
 * and siblings). */
s32 user_skirmish_score_get_child_node(void *screen) {
    return M2C_FIELD(screen, s32 *, MENU_NODE_CHILD);
}
#pragma thumb off

/* Initialise a freshly allocated score menu tree node: base-initialise it as item
 * object SCORE_MENU_TREE_ITEM_OBJECT, install the score-tree slot vtable at +0 and
 * clear its linked child at SKIRMISH_SCORE_CHILD, then return the node.
 * NOTE (same execution): the base-init / vtable-install / clear-child prefix is
 * shared with init_skirmish_score_tree (which then builds the tree and its rows);
 * there is no byte-identical whole-function twin. */
void *init_score_menu_tree(void *node) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_score_menu_tree_vtable;
    item_object_base_init(node, SCORE_MENU_TREE_ITEM_OBJECT, 0);
    M2C_FIELD(node, M2C_UNK **, SCORE_MENU_TREE_VTABLE) = &g_score_menu_tree_vtable;
    M2C_FIELD(node, s32 *, SKIRMISH_SCORE_CHILD) = 0;
    return node;
}

void user_skirmish_score_top_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_skirmish_score_top_screen_text;
    M2C_UNK text[3];

    /* Load the skirmish score top-screen text from its bundled .bin path,
     * install it on the item object, then free the temporary text handle.
     * NOTE (same execution): user_stats_screen_slot_06 has the identical
     * load/install/free body (different path global); the other UI slot_06
     * handlers use this same three-call pattern for their own text path. */
    text_load_from_string(text, &g_skirmish_score_top_screen_text);
    item_object_install_text(itemObject, text);
    text_free(text);
}

#pragma cplusplus on
extern "C" void *build_score_menu_tree(void *parent, void *arg1, void *arg2, void *arg3) {
    /* Fetch cached item object 57 or allocate and initialize a fresh score menu
     * tree node, refresh its result label when reusing it, then compare parent's
     * chain against the node's chain and link the remaining tail on four levels
     * deep. NOTE (same execution): this four-level menu-tree link walk is shared
     * with build_skirmish_score_menu and get_or_create_user_stats_screen_node; only the cached item
     * object and the per-object setup before the walk differ. */
    void *get_item_object(M2C_UNK);
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_score_menu_tree(void *);
    M2C_UNK build_skirmish_result_label(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_score_tree_alloc_tag;
    void *src1, *src2, *src3, *dst1, *dst2, *dst3, *dst4, *newNode;
    newNode = get_item_object(SCORE_MENU_TREE_ITEM_OBJECT);
    if (!newNode) {
        newNode = effect_alloc(SCORE_MENU_TREE_NODE_SIZE, &g_score_tree_alloc_tag, 32);
        if (newNode)
            newNode = init_score_menu_tree(newNode);
    } else {
        build_skirmish_result_label(newNode);
    }
    menu_tree_compare(parent, newNode, M2C_FIELD(newNode, u8 *, 16) == 0, 0);
    if (((ScoreMenuTreeNode *)newNode)->next()) {
        if (parent) {
            src1 = ((ScoreMenuTreeNode *)parent)->next();
            dst1 = ((ScoreMenuTreeNode *)newNode)->next();
            menu_tree_compare(src1, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((ScoreMenuTreeNode *)dst1)->next()) {
                if (src1) {
                    src2 = ((ScoreMenuTreeNode *)src1)->next();
                    dst2 = ((ScoreMenuTreeNode *)dst1)->next();
                    menu_tree_compare(src2, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((ScoreMenuTreeNode *)dst2)->next()) {
                        if (src2) {
                            src3 = ((ScoreMenuTreeNode *)src2)->next();
                            dst3 = ((ScoreMenuTreeNode *)dst2)->next();
                            menu_tree_compare(src3, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((ScoreMenuTreeNode *)dst3)->next()) {
                                if (src3) {
                                    dst4 = ((ScoreMenuTreeNode *)dst3)->next();
                                    menu_tree_link_tail(dst4, ((ScoreMenuTreeNode *)src3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((ScoreMenuTreeNode *)dst3)->next(), 0, 0);
                                }
                            }
                        } else {
                            dst3 = ((ScoreMenuTreeNode *)dst2)->next();
                            menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                            if (((ScoreMenuTreeNode *)dst3)->next()) {
                                menu_tree_link_tail(((ScoreMenuTreeNode *)dst3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    dst2 = ((ScoreMenuTreeNode *)dst1)->next();
                    menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                    if (((ScoreMenuTreeNode *)dst2)->next()) {
                        dst3 = ((ScoreMenuTreeNode *)dst2)->next();
                        menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                        if (((ScoreMenuTreeNode *)dst3)->next()) {
                            menu_tree_link_tail(((ScoreMenuTreeNode *)dst3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            dst1 = ((ScoreMenuTreeNode *)newNode)->next();
            menu_tree_compare(0, dst1, M2C_FIELD(dst1, u8 *, 16) == 0, 0);
            if (((ScoreMenuTreeNode *)dst1)->next()) {
                dst2 = ((ScoreMenuTreeNode *)dst1)->next();
                menu_tree_compare(0, dst2, M2C_FIELD(dst2, u8 *, 16) == 0, 0);
                if (((ScoreMenuTreeNode *)dst2)->next()) {
                    dst3 = ((ScoreMenuTreeNode *)dst2)->next();
                    menu_tree_compare(0, dst3, M2C_FIELD(dst3, u8 *, 16) == 0, 0);
                    if (((ScoreMenuTreeNode *)dst3)->next()) {
                        menu_tree_link_tail(((ScoreMenuTreeNode *)dst3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return newNode;
}
#pragma cplusplus off
/* Enter handler for the skirmish-score result screen (vtable slot 8): refresh the
 * screen from its menu-node descriptor, cache the text-panel widget found in the
 * node list as the result panel, then build the result label into it.
 * NOTE (same execution): the menu-node walk is the same one used by the other
 * user-screen *_slot_08 handlers (user_splash_screen_slot_08,
 * user_default_top_screen_slot_08, user_achievements_top_screen_slot_08, ...);
 * only the widget id looked up and the field that caches it differ. */
void user_skirmish_score_top_screen_slot_08(void *screen) {
    M2C_UNK build_skirmish_result_label(void *);
    M2C_UNK user_screen_type_slot_08(void);
    u32 childIndex;
    u8 *menuList;

    user_screen_type_slot_08();
    menuList = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    childIndex = 0;
    if (childIndex < menuList[MENU_LIST_COUNT]) {
        do {
            void *childNode = ((void **)(menuList + MENU_LIST_ENTRIES))[childIndex];
            void *widget = M2C_FIELD(childNode, void **, WIDGET_PTR);
            u32 widgetId = (widget != NULL) ? M2C_FIELD(widget, u16 *, WIDGET_ID) : WIDGET_ID_NONE;
            if (widgetId != WIDGET_ID_NONE && widgetId == TEXT_PANEL_WIDGET_ID) {
                M2C_FIELD(screen, void **, MENU_NODE_CHILD) = childNode;
            }
            menuList = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
            childIndex++;
        } while (childIndex < menuList[MENU_LIST_COUNT]);
    }
    build_skirmish_result_label(screen);
}

/* Builds a skirmish result-label string and attaches it to a result UI object
 * (also aliased as build_skirmish_result_label). The state's result id selects a
 * pair of labels and the win flag selects one of the pair. Every case below has
 * the same execution: one format call with a different label string. */
s32 func_020c63e8(void *resultObj) {
    M2C_UNK set_widget_panel_text(s32, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_append_bytes(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_format(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK g_result_label_0_win, g_result_label_0_lose, g_result_label_1_win, g_result_label_1_lose;
    extern M2C_UNK g_result_label_20_win, g_result_label_20_lose, g_result_label_21_win, g_result_label_21_lose;
    extern M2C_UNK g_result_label_40_win, g_result_label_40_lose, g_result_label_41_win, g_result_label_41_lose;
    extern M2C_UNK g_result_label_60_win, g_result_label_60_lose, g_result_label_61_win, g_result_label_61_lose;
    extern M2C_UNK g_result_label_81_win, g_result_label_81_lose, g_result_label_80_win, g_result_label_80_lose;
    extern M2C_UNK g_result_label_100_win, g_result_label_100_lose, g_result_label_101_win, g_result_label_101_lose;
    extern M2C_UNK g_result_label_149_win, g_result_label_149_lose, g_result_label_179_win, g_result_label_179_lose;
    extern M2C_UNK g_result_label_180_win, g_result_label_180_lose, g_result_label_178_win, g_result_label_178_lose;
    extern M2C_UNK g_result_label_161_win, g_result_label_161_lose, g_result_label_175_win, g_result_label_175_lose;
    extern M2C_UNK g_result_label_176_win, g_result_label_176_lose, g_result_label_145_win, g_result_label_145_lose;
    extern M2C_UNK g_result_label_177_win, g_result_label_177_lose, g_result_label_133_win, g_result_label_133_lose;
    extern M2C_UNK g_result_label_129_win, g_result_label_129_lose, g_result_label_165_win, g_result_label_165_lose;
    extern M2C_UNK g_result_label_181_win, g_result_label_181_lose, g_result_label_root;
    extern s32 g_match_result_state;
    extern u8 g_stage_flags[];
    M2C_UNK labelParts[16];
    s32 resultId;
    s32 victory;

    resultId = *(s32 *)((u8 *)&g_match_result_state + 76);
    victory = 0;
    if ((((u8 *)&g_stage_flags)[((u8 *)&g_match_result_state)[20] * 164] == 1) && (((u8 *)&g_match_result_state)[756] != 0))
        victory = 1;
    switch (resultId) {
    case 0:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_0_win);
        else
            text_format(labelParts + 6, &g_result_label_0_lose);
        break;
    case 1:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_1_win);
        else
            text_format(labelParts + 6, &g_result_label_1_lose);
        break;
    case 20:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_20_win);
        else
            text_format(labelParts + 6, &g_result_label_20_lose);
        break;
    case 21:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_21_win);
        else
            text_format(labelParts + 6, &g_result_label_21_lose);
        break;
    case 40:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_40_win);
        else
            text_format(labelParts + 6, &g_result_label_40_lose);
        break;
    case 41:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_41_win);
        else
            text_format(labelParts + 6, &g_result_label_41_lose);
        break;
    case 60:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_60_win);
        else
            text_format(labelParts + 6, &g_result_label_60_lose);
        break;
    case 61:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_61_win);
        else
            text_format(labelParts + 6, &g_result_label_61_lose);
        break;
    case 81:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_81_win);
        else
            text_format(labelParts + 6, &g_result_label_81_lose);
        break;
    case 80:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_80_win);
        else
            text_format(labelParts + 6, &g_result_label_80_lose);
        break;
    case 100:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_100_win);
        else
            text_format(labelParts + 6, &g_result_label_100_lose);
        break;
    case 101:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_101_win);
        else
            text_format(labelParts + 6, &g_result_label_101_lose);
        break;
    case 149:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_149_win);
        else
            text_format(labelParts + 6, &g_result_label_149_lose);
        break;
    case 179:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_179_win);
        else
            text_format(labelParts + 6, &g_result_label_179_lose);
        break;
    case 180:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_180_win);
        else
            text_format(labelParts + 6, &g_result_label_180_lose);
        break;
    case 178:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_178_win);
        else
            text_format(labelParts + 6, &g_result_label_178_lose);
        break;
    case 161:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_161_win);
        else
            text_format(labelParts + 6, &g_result_label_161_lose);
        break;
    case 175:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_175_win);
        else
            text_format(labelParts + 6, &g_result_label_175_lose);
        break;
    case 176:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_176_win);
        else
            text_format(labelParts + 6, &g_result_label_176_lose);
        break;
    case 145:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_145_win);
        else
            text_format(labelParts + 6, &g_result_label_145_lose);
        break;
    case 177:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_177_win);
        else
            text_format(labelParts + 6, &g_result_label_177_lose);
        break;
    case 133:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_133_win);
        else
            text_format(labelParts + 6, &g_result_label_133_lose);
        break;
    case 129:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_129_win);
        else
            text_format(labelParts + 6, &g_result_label_129_lose);
        break;
    case 165:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_165_win);
        else
            text_format(labelParts + 6, &g_result_label_165_lose);
        break;
    case 181:
        if (victory == 1)
            text_format(labelParts + 6, &g_result_label_181_win);
        else
            text_format(labelParts + 6, &g_result_label_181_lose);
        break;
    }
    text_load_from_string(labelParts + 3, &g_result_label_root);
    text_load_from_string(labelParts, labelParts + 6);
    text_append_bytes(labelParts + 3, labelParts);
    text_free(labelParts);
    set_widget_panel_text(M2C_FIELD(resultObj, s32 *, 60), labelParts + 3);
    return text_free(labelParts + 3);
}

/* Enter/leave hook (slot_12) for the skirmish-score top screen: refresh the text
 * overlay for the current scene mode whether the screen is being activated or
 * deactivated, and on deactivation also set the screen node's disabled flag
 * (USER_SCREEN_NODE_DISABLED). Always reports success.
 * NOTE (same execution): the "refresh ...; if (!active) node->disabled = 1;
 * return 1" skeleton is shared with user_movie_screen_slot_12 and
 * user_achievements_top_screen_slot_12 (which add their own display/cleanup work
 * in each branch); no byte-identical twin. */
s32 user_skirmish_score_top_screen_slot_12(void *screen, s32 active) {
    M2C_UNK text_overlay_refresh_for_scene_mode();
    if (active != 0) {
        text_overlay_refresh_for_scene_mode();
    } else {
        text_overlay_refresh_for_scene_mode();
        M2C_FIELD(screen, s8 *, USER_SCREEN_NODE_DISABLED) = 1;
    }
    return 1;
}

/* Deleting destructor (vtable slot 01) for the skirmish-score top screen: run the
 * shared item-object base cleanup, free the screen effect, and return it.
 * NOTE (same execution): byte-identical to user_achievements_top_screen_slot_01 and
 * user_pause_menu_top_screen_slot_01; user_skirmish_score_top_screen_slot_00 runs the
 * same cleanup without the trailing effect_free. */
s32 user_skirmish_score_top_screen_slot_01(s32 self) {
    M2C_UNK effect_free(s32);
    item_object_base_cleanup();
    effect_free(self);
    return self;
}

s32 user_skirmish_score_top_screen_slot_00(s32 self) {
    M2C_UNK item_object_base_cleanup();

    /* Plain (non-deleting) destructor (vtable slot 00) for the skirmish-score top
     * screen: run the shared item-object base cleanup and return the object without
     * freeing it. NOTE (same execution): user_achievements_top_screen_slot_00 and
     * the other screen *_slot_00 destructors use this identical item_object_base_cleanup /
     * return-argument body; user_skirmish_score_top_screen_slot_01 adds a trailing effect_free. */
    item_object_base_cleanup();
    return self;
}

#pragma thumb on
/* Initializes the skirmish-setup menu node: base item init for class 58, install
 * the skirmish setup vtable, clear the cached widget words, link the item-59
 * screen at +60 and install the node's action callback.  NOTE (same execution):
 * main_menu_node_init and the other item-object constructors share this base-init,
 * vtable-install and field-clear outline; only the class id, vtable, cached
 * screen and callback differ. */
void *func_020c6a50(void *node) {
    s32 get_or_create_item59_screen(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_skirmish_setup_node_vtable;
    extern M2C_UNK skirmish_setup_node_action;

    item_object_base_init(node, SKIRMISH_SETUP_NODE_CLASS, SKIRMISH_SETUP_NODE_KIND);
    M2C_FIELD(node, M2C_UNK **, MENU_ITEM_VTABLE) = &g_skirmish_setup_node_vtable;
    M2C_FIELD(node, s32 *, SKIRMISH_SETUP_NODE_SCREEN) = 0;
    M2C_FIELD(node, s32 *, 64) = 0;
    M2C_FIELD(node, s32 *, 68) = 0;
    M2C_FIELD(node, s32 *, 72) = 0;
    M2C_FIELD(node, s32 *, 76) = 0;
    M2C_FIELD(node, s32 *, 80) = 0;
    M2C_FIELD(node, s32 *, 84) = 0;
    M2C_FIELD(node, s32 *, 88) = 0;
    M2C_FIELD(node, s32 *, 92) = 0;
    M2C_FIELD(node, s32 *, 100) = 0;
    M2C_FIELD(node, s8 *, SKIRMISH_SETUP_NODE_FLAG) = 0;
    M2C_FIELD(node, s32 *, SKIRMISH_SETUP_NODE_SCREEN) = get_or_create_item59_screen(0);
    M2C_FIELD(node, M2C_UNK **, MENU_ITEM_CALLBACK) = &skirmish_setup_node_action;
    return node;
}
void *user_skirmish_setup_slot_00(void *node) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK item_screen_base_cleanup(void *);
    extern M2C_UNK g_skirmish_setup_node_vtable;

    /* Base destructor (vtable slot 0) for the skirmish-setup menu node: restore
     * the setup-node vtable, release and clear the cached refcounted handle at
     * SKIRMISH_SETUP_NODE_HANDLE, then run the shared item-screen cleanup.
     * NOTE (same execution): user_skirmish_setup_slot_01 is this exact teardown
     * followed by effect_free; the slot-00/slot-01 split is reused by other screens. */
    M2C_FIELD(node, M2C_UNK **, MENU_ITEM_VTABLE) = &g_skirmish_setup_node_vtable;
    if (M2C_FIELD(node, s32 *, SKIRMISH_SETUP_NODE_HANDLE) != 0) {
        ref_handle_mark_release((u8 *)node + SKIRMISH_SETUP_NODE_HANDLE);
        M2C_FIELD(node, s32 *, SKIRMISH_SETUP_NODE_HANDLE) = 0;
    }
    item_screen_base_cleanup(node);
    return node;
}

#pragma thumb on
void *user_skirmish_setup_slot_01(void *node) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK item_screen_base_cleanup(void *);
    M2C_UNK effect_free(s32);
    extern M2C_UNK g_skirmish_setup_node_vtable;

    /* Deleting destructor for the skirmish-setup menu node: restore the class
     * vtable, release and clear the cached refcounted handle at +64, run the
     * shared item-screen base cleanup, then free the node itself.
     * NOTE (same execution): user_skirmish_setup_slot_00 is this exact teardown
     * without the final effect_free. */
    M2C_FIELD(node, M2C_UNK **, 0) = &g_skirmish_setup_node_vtable;
    if (M2C_FIELD(node, s32 *, SKIRMISH_SETUP_NODE_HANDLE) != 0) {
        ref_handle_mark_release((u8 *)node + SKIRMISH_SETUP_NODE_HANDLE);
        M2C_FIELD(node, s32 *, SKIRMISH_SETUP_NODE_HANDLE) = 0;
    }
    item_screen_base_cleanup(node);
    effect_free((s32)node);
    return node;
}

#pragma thumb on
void user_skirmish_setup_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_skirmish_setup_text_path;
    TextBuffer titleText;

    /* Load the "UI/FE/SkirmishSetup.bin" title into a temporary TextBuffer,
     * install it on the item object as its text effect and free the temporary.
     * NOTE (same execution): byte-identical load/install/free sequence to
     * user_profile_select_slot_06, user_cheat_keyboard_screen_slot_06,
     * user_score_screen_slot_06 and user_rewards_slideshow_slot_06; only the
     * path string differs. */
    text_load_from_string((M2C_UNK *)&titleText, &g_skirmish_setup_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}
