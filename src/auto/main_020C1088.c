/* 20 functions from 0x020C1088 to 0x020C1F68 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct VtblC1088 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual struct VtblC1088 *m3();
};
struct ObjC1088 {
    unsigned char pad[124];
    int unk7C;
};
#pragma cplusplus off

#pragma thumb on

/* NOTE: user_profile_card_slot_07 and the other user_profile_card_slot_*
 * handlers in this unit share the same execution pattern (they all set/clear
 * the card slot's flag bits at offsets 64..144 and bump the counter at
 * 128), differing only in which card-slot instance they are called on. */

/* Constructs the shared user-profile-card item object (item object 47): installs
 * the card vtable and no-op callback, clears the menu-node child, the four title
 * widgets and the refresh flags, initializes the text field, and seeds both game
 * ids to PROFILE_GAME_ID_NONE.  NOTE (same execution): the item_object_base_init
 * skeleton and the trailing vtable/callback/child setup are shared with the other
 * item-object constructors (e.g. main_menu_node_init); only the vtable, id and flags differ. */
void *user_profile_card_init(void *card) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK data_0214d244;
    extern M2C_UNK profile_card_noop_callback;
    item_object_base_init(card, 47, 0);
    M2C_FIELD(card, M2C_UNK **, PROFILE_CARD_VTABLE) = &g_user_profile_card_vtable;
    M2C_FIELD(card, s32 *, PROFILE_CARD_CHILD) = 0;
    M2C_FIELD(card, s16 *, PROFILE_CARD_GATE) = 0;
    M2C_FIELD(card, s32 *, PROFILE_CARD_PANEL) = 0;
    text_init((s8 *)card + PROFILE_CARD_TEXT);
    M2C_FIELD(card, s8 *, PROFILE_CARD_SEL_CHANGED) = 0;
    M2C_FIELD(card, s8 *, PROFILE_CARD_DIRTY) = 0;
    M2C_FIELD(card, s8 *, PROFILE_CARD_UPDATED) = 0;
    M2C_FIELD(card, s8 *, PROFILE_CARD_SHOW_WIDGETS) = 0;
    mem_fill_bytes((s8 *)card + PROFILE_CARD_WIDGETS, 0, PROFILE_CARD_WIDGET_BYTES);
    M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_TEXT_ID) = PROFILE_GAME_ID_NONE;
    M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) = PROFILE_GAME_ID_NONE;
    M2C_FIELD(card, s8 *, PROFILE_CARD_EMPTY) = 1;
    M2C_FIELD(card, M2C_UNK **, PROFILE_CARD_CALLBACK) = &profile_card_noop_callback;
    return card;
}

void user_profile_card_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_user_profile_card_text_path;
    TextBuffer titleText;

    /* Load "UI\\FE\\ProfileCard.bin" into a temporary TextBuffer, install it as
     * itemObject's deferred text, then free the temporary. NOTE (same execution):
     * user_profile_select_slot_06, user_score_screen_slot_06,
     * user_cheat_keyboard_screen_slot_06 and user_pause_menu_top_screen_slot_06
     * run this identical body with a different path string. */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_profile_card_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

/* Show "UI/AllInOne/PlayerCardCompare" on the profile card and cache both compared
 * items' ids. The two item-resolution arms have the same execution: collectible
 * store items resolve their id through get_item_catalog_object, other items use
 * their own info block. The load/concat/free text block shares its execution with
 * profile_card_set_background, as does the menu_tree_transfer_request_checked refresh tail. */
void profile_card_set_compare_items(void *card, void *itemA, void *itemB) {
    void *get_item_catalog_object(void *);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK set_widget_panel_text(s32, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    extern M2C_UNK str_ui_dir;
    extern M2C_UNK str_all_in_one;
    extern M2C_UNK str_playercard_compare;
    M2C_UNK compare_path[3];
    M2C_UNK ui_prefix[3];
    M2C_UNK all_in_one[3];
    M2C_UNK prefix[3];
    M2C_UNK suffix[3];
    register u16 game_text_id;
    M2C_UNK refresh;
    u16 game_id;
    void *infoA;
    void *infoB;

    if ((itemA != NULL) && (M2C_FIELD(M2C_FIELD(itemA, void **, CATALOG_INFO), u16 *, CATALOG_ID) != PROFILE_GAME_ID_NONE) &&
        (itemB != NULL) && (M2C_FIELD(M2C_FIELD(itemB, void **, CATALOG_INFO), u16 *, CATALOG_ID) != PROFILE_GAME_ID_NONE)) {
        text_load_from_string(ui_prefix, &str_ui_dir);
        text_load_from_string(all_in_one, &str_all_in_one);
        text_concat(prefix, ui_prefix, all_in_one);
        text_load_from_string(suffix, &str_playercard_compare);
        text_concat(compare_path, prefix, suffix);
        text_free(suffix);
        text_free(prefix);
        text_free(all_in_one);
        text_free(ui_prefix);
        set_widget_panel_text(M2C_FIELD(card, s32 *, PROFILE_CARD_PANEL), compare_path);
        M2C_FIELD(card, s8 *, PROFILE_CARD_SEL_CHANGED) = 1;
        M2C_FIELD(card, s8 *, PROFILE_CARD_DIRTY) = 1;
        infoA = M2C_FIELD(itemA, void **, CATALOG_INFO);
        if (M2C_FIELD(infoA, u8 *, CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM) {
            game_text_id = M2C_FIELD(M2C_FIELD(get_item_catalog_object(itemA), void **, CATALOG_INFO), u16 *, CATALOG_ID);
        } else {
            game_text_id = M2C_FIELD(infoA, u16 *, CATALOG_ID);
        }
        M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_TEXT_ID) = game_text_id;
        infoB = M2C_FIELD(itemB, void **, CATALOG_INFO);
        if (M2C_FIELD(infoB, u8 *, CATALOG_CATEGORY) == CATALOG_CATEGORY_STORE_ITEM) {
            game_id = M2C_FIELD(M2C_FIELD(get_item_catalog_object(itemB), void **, CATALOG_INFO), u16 *, CATALOG_ID);
        } else {
            game_id = M2C_FIELD(infoB, u16 *, CATALOG_ID);
        }
        M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) = game_id;
        if (M2C_FIELD(card, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) {
            refresh = 1;
        } else {
            refresh = 0;
        }
        menu_tree_transfer_request_checked(card, refresh);
        text_free(compare_path);
    }
}

void *get_or_create_user_store_profile_card(void *parent) {
    /* Get or create the shared menu node cached as item object 47, constructing
     * it with user_profile_card_init when absent, then graft parent's next() chain under
     * it and detach any leftover tails. The three-level reconciliation below
     * executes identically to get_or_create_user_store_hints_top_screen, get_or_create_user_store_concept_art_top_screen and
     * weapon_menu_create_sub; only the cache slot, allocation size/type and
     * constructor differ. */
    void *get_item_object(s32);
    s32 effect_alloc(s32, void *, s32);
    void *user_profile_card_init(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK data_0214d2b4;
    void *otherChild1, *otherChild2, *otherChild3, *newChild1, *newChild2, *newChild3, *newChild4, *menuNode;

    menuNode = get_item_object(47);
    if (!menuNode) {
        menuNode = (void *)effect_alloc(168, &data_0214d2b4, 122);
        if (menuNode)
            menuNode = user_profile_card_init(menuNode);
    }
    menu_tree_compare(parent, menuNode, M2C_FIELD(menuNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((struct VtblC1088 *)menuNode)->m3()) {
        if (parent) {
            otherChild1 = ((struct VtblC1088 *)parent)->m3();
            newChild1 = ((struct VtblC1088 *)menuNode)->m3();
            menu_tree_compare(otherChild1, newChild1, M2C_FIELD(newChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((struct VtblC1088 *)newChild1)->m3()) {
                if (otherChild1) {
                    otherChild2 = ((struct VtblC1088 *)otherChild1)->m3();
                    newChild2 = ((struct VtblC1088 *)newChild1)->m3();
                    menu_tree_compare(otherChild2, newChild2, M2C_FIELD(newChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((struct VtblC1088 *)newChild2)->m3()) {
                        if (otherChild2) {
                            otherChild3 = ((struct VtblC1088 *)otherChild2)->m3();
                            newChild3 = ((struct VtblC1088 *)newChild2)->m3();
                            menu_tree_compare(otherChild3, newChild3, M2C_FIELD(newChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((struct VtblC1088 *)newChild3)->m3()) {
                                if (otherChild3) {
                                    newChild4 = ((struct VtblC1088 *)newChild3)->m3();
                                    menu_tree_link_tail(newChild4, ((struct VtblC1088 *)otherChild3)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((struct VtblC1088 *)newChild3)->m3(), 0, 0);
                                }
                            }
                        } else {
                            newChild3 = ((struct VtblC1088 *)newChild2)->m3();
                            menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((struct VtblC1088 *)newChild3)->m3()) {
                                menu_tree_link_tail(((struct VtblC1088 *)newChild3)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    newChild2 = ((struct VtblC1088 *)newChild1)->m3();
                    menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((struct VtblC1088 *)newChild2)->m3()) {
                        newChild3 = ((struct VtblC1088 *)newChild2)->m3();
                        menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((struct VtblC1088 *)newChild3)->m3()) {
                            menu_tree_link_tail(((struct VtblC1088 *)newChild3)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            newChild1 = ((struct VtblC1088 *)menuNode)->m3();
            menu_tree_compare(0, newChild1, M2C_FIELD(newChild1, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((struct VtblC1088 *)newChild1)->m3()) {
                newChild2 = ((struct VtblC1088 *)newChild1)->m3();
                menu_tree_compare(0, newChild2, M2C_FIELD(newChild2, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((struct VtblC1088 *)newChild2)->m3()) {
                    newChild3 = ((struct VtblC1088 *)newChild2)->m3();
                    menu_tree_compare(0, newChild3, M2C_FIELD(newChild3, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((struct VtblC1088 *)newChild3)->m3()) {
                        menu_tree_link_tail(((struct VtblC1088 *)newChild3)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return menuNode;
}

/* NOTE (same execution): the two threshold arms have the same execution — both
 * clamp an item count to 1..5 and build the same pair/warning text, one reading
 * fields 112/114 of the object returned by catalog_object_resolve and the other fields
 * 104/106 of the context. This is the profile-card refresh counterpart of the
 * other user_profile_card_slot_* helpers in this unit. The switch case order
 * (1,2,4,3,0,6,5) has the SAME execution as cases 0..6 written in order — it only
 * controls the order the identical `code=0xfX; break;` handlers are emitted, which
 * is what the original's jump-table halfwords encode. The remaining objdiff rows
 * are MWCC regalloc/scheduling only (first loop n=r4/j=r5 vs n=r5/j=r4, the 551
 * literal's load slot, the extra mov r1,r4 before ms_to_frames shifting the pool);
 * effective addresses, calls, values and execution are identical. */
s32 func_020c146c(void *arg0, void *arg1) {
void *catalog_unit_by_id(void *); M2C_UNK func_020e97b4(void *,u16); M2C_UNK func_020f177c(void *); M2C_UNK func_020f1710(M2C_UNK *,M2C_UNK *); M2C_UNK func_020f187c(M2C_UNK *); M2C_UNK text_append_bytes(M2C_UNK *,M2C_UNK *); M2C_UNK func_020f19f8(M2C_UNK *,M2C_UNK *,M2C_UNK *); M2C_UNK func_020f1ba0(M2C_UNK *,M2C_UNK *); M2C_UNK set_widget_text_object(void *,M2C_UNK *); M2C_UNK func_0211d608(M2C_UNK *,M2C_UNK *,u16); M2C_UNK func_020e9864(void *,M2C_UNK *); M2C_UNK ms_to_frames(u32,void *); M2C_UNK fx_mul12_scale_whole_to_result_thunk(M2C_UNK *,void *,void *); M2C_UNK text_set_utf8(M2C_UNK *,M2C_UNK *); M2C_UNK s32_divmod(u32,u8); M2C_UNK func_0203e1d4(M2C_UNK *,u16); extern M2C_UNK data_0214d2b4,data_0214d2b8,data_0214d2bc;
u16 code; s32 i,n,m,value; s32 j; void *ctx,*p,*r,*r4; M2C_UNK sp4c[8],sp40[3],sp34[3],sp28[3],sp1c[3],sp10[3],sp4[3],sp0[1];
ctx=catalog_unit_by_id(M2C_FIELD(arg1,void**,28)); func_020e97b4(M2C_FIELD(arg1,void**,0),M2C_FIELD(M2C_FIELD(ctx,void**,4),u16*,6)); *(u8*)M2C_FIELD(M2C_FIELD(arg1,void**,0),u8**,4)&=~2;
switch(M2C_FIELD(M2C_FIELD(ctx,void**,8),u8*,92)){case 1:code=246;break;case 2:code=242;break;case 4:code=244;break;case 3:code=243;break;case 0:code=245;break;case 6:code=247;break;case 5:code=251;break;}
func_020e97b4(M2C_FIELD(arg1,void**,4),code); *(u8*)M2C_FIELD(M2C_FIELD(arg1,void**,4),u8**,4)&=~2;func_020f177c(sp40);func_020f1710(sp34,&data_0214d2b4);func_0203e1d4(sp40,231);
if(551>M2C_FIELD(M2C_FIELD(ctx,void**,8),u16*,102)){p=catalog_object_resolve();value=((s32)(M2C_FIELD(M2C_FIELD(p,void**,8),u16*,112)+M2C_FIELD(M2C_FIELD(p,void**,8),u16*,114))>>1)*30;n=s32_divmod(value,M2C_FIELD(M2C_FIELD(ctx,void**,8),u8*,109));n=s32_divmod(n,20)+1;if(n>5)n=5;if(n<1)n=1;}else{value=M2C_FIELD(M2C_FIELD(ctx,void**,8),u16*,104)+((s32)M2C_FIELD(M2C_FIELD(ctx,void**,8),u16*,106)>>1);n=s32_divmod(value*30,M2C_FIELD(M2C_FIELD(ctx,void**,8),u8*,109));n=s32_divmod(n,20)+1;if(n>5)n=5;if(n<1)n=1;}
for(j=0;j<n;j++)text_append_bytes(sp34,sp40);func_020f1710(sp28,&data_0214d2b8);func_020f19f8(sp1c,sp28,sp34);func_020f1ba0(sp34,sp1c);func_020f187c(sp1c);func_020f187c(sp28);set_widget_text_object(M2C_FIELD(arg1,void**,8),sp34);*(u8*)M2C_FIELD(M2C_FIELD(arg1,void**,8),u8**,4)&=~2;func_0211d608(sp4c,&data_0214d2bc,M2C_FIELD(M2C_FIELD(ctx,void**,8),u16*,98));func_020e9864(M2C_FIELD(arg1,void**,12),sp4c);*(u8*)M2C_FIELD(M2C_FIELD(arg1,void**,12),u8**,4)&=~2;func_0211d608(sp4c,&data_0214d2bc,M2C_FIELD(M2C_FIELD(ctx,void**,8),u16*,94));func_020e9864(M2C_FIELD(arg1,void**,16),sp4c);*(u8*)M2C_FIELD(M2C_FIELD(arg1,void**,16),u8**,4)&=~2;p=M2C_FIELD(ctx,void**,4);r4=(u8*)p+12;r=ms_to_frames(1000,r4);fx_mul12_scale_whole_to_result_thunk(sp0,r4,r);value=*(s32*)sp0;m=5;if(*(volatile s32*)sp0<= (5<<11))m=1;else if(value<= (14<<10))m=2;else if(value<= (18<<10))m=3;else if(value<= (22<<10))m=4;text_set_utf8(sp34,&data_0214d2b4);for(i=0;i<m;i++)text_append_bytes(sp34,sp40);func_020f1710(sp10,&data_0214d2b8);func_020f19f8(sp4,sp10,sp34);func_020f1ba0(sp34,sp4);func_020f187c(sp4);func_020f187c(sp10);set_widget_text_object(M2C_FIELD(arg1,void**,24),sp34);*(u8*)M2C_FIELD(M2C_FIELD(arg1,void**,24),u8**,4)&=~2;func_020f187c(sp34);func_020f187c(sp40);
}

/* Vtable slot 04 of the user profile card: forward to the achievements top-screen
 * slot-04 handler only when the card is neither updated (PROFILE_CARD_UPDATED) nor
 * empty (PROFILE_CARD_EMPTY) and its refresh gate (PROFILE_CARD_GATE) is clear;
 * otherwise veto with 0.
 * NOTE (same execution): user_customize_army_slot_04 runs this same two-flag-then-
 * forward shape with different flag offsets, and user_profile_card_slot_05 shares
 * the gate-check-then-forward tail. */
s32 user_profile_card_slot_04(void *card) {
    s32 user_achievements_top_screen_slot_04(void *);
    if (M2C_FIELD(card, u8 *, PROFILE_CARD_UPDATED) != 0 || M2C_FIELD(card, u8 *, PROFILE_CARD_EMPTY) != 0) {
        return 0;
    }
    if (M2C_FIELD(card, u16 *, PROFILE_CARD_GATE) != 0) {
        return 0;
    }
    return user_achievements_top_screen_slot_04(card);
}

s32 user_profile_card_slot_05(void *card) {
    s32 user_screen_messages_free(void *);
    /* Vtable slot 05 of the user profile card: veto with 0 while its refresh gate
     * (PROFILE_CARD_GATE) is still pending, otherwise defer to
     * user_screen_messages_free, which reports whether neither of the screen's
     * message windows is busy.
     * NOTE (same execution): no byte-identical whole-function twin. The gate-check-
     * then-forward skeleton is shared with user_profile_card_slot_04 and the
     * user_store_*_slot_04 handlers, but they read other flags and forward to other
     * callees; item_view_update and user_profile_select_slot_05 share the
     * hold-off-then-user_screen_messages_free tail behind a redraw block. */
    if (M2C_FIELD(card, u16 *, PROFILE_CARD_GATE) != 0) {
        return 0;
    }
    return user_screen_messages_free(card);
}

void user_profile_card_slot_07(void *arg0) {
    void *get_catalog_object();
    void *catalog_unit_by_id();
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK menu_add_item_text_row(s32, void *, M2C_UNK, M2C_UNK, s32);
    M2C_UNK func_020c146c(void *, void *);
    M2C_UNK user_achievements_top_screen_slot_07(void *);
    M2C_UNK set_widget_text_id(void *, u16);
    u16 get_profile_game_name_text_id(s32);
    M2C_UNK get_profile_game_group_id(s32);
    extern s32 g_game_state_root;
    extern M2C_UNK profile_card_refresh_complete;
    s32 temp_r5, temp_r5_3, temp_r6_6, var_r1;
    u16 temp_r6_7;
    u8 *temp_r2, *temp_r2_10, *temp_r2_11, *temp_r2_12, *temp_r2_13, *temp_r2_14, *temp_r2_2, *temp_r2_3, *temp_r2_4, *temp_r2_5,
        *temp_r2_6, *temp_r2_7, *temp_r2_8, *temp_r2_9, *temp_r3, *temp_r3_3, *temp_r6, *temp_r6_2, *temp_r6_3, *temp_r6_4;
    void *temp_r3_2, *temp_r5_2, *temp_r6_5, *var_r2;
    if (M2C_FIELD(arg0, u8 *, 162) == 0 && M2C_FIELD(arg0, u8 *, 164) == 0) {
    } else {
        var_r1 = 0;
        var_r2 = arg0;
        do {
            var_r1++;
            temp_r6 = M2C_FIELD(M2C_FIELD(var_r2, void **, 64), u8 **, 4);
            *temp_r6 |= 2;
            temp_r6_2 = M2C_FIELD(M2C_FIELD(var_r2, void **, 68), u8 **, 4);
            *temp_r6_2 |= 2;
            temp_r6_3 = M2C_FIELD(M2C_FIELD(var_r2, void **, 72), u8 **, 4);
            *temp_r6_3 |= 2;
            temp_r6_4 = M2C_FIELD(M2C_FIELD(var_r2, void **, 76), u8 **, 4);
            *temp_r6_4 |= 2;
            temp_r3 = M2C_FIELD(M2C_FIELD(var_r2, void **, 80), u8 **, 4);
            *temp_r3 |= 2;
            temp_r3_2 = M2C_FIELD(var_r2, void **, 88);
            var_r2 += 32;
            temp_r3_3 = M2C_FIELD(temp_r3_2, u8 **, 4);
            *temp_r3_3 |= 2;
        } while (var_r1 < 2);
        temp_r2 = M2C_FIELD(M2C_FIELD(arg0, void **, 60), u8 **, 4);
        *temp_r2 |= 2;
        temp_r2_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 136), u8 **, 4);
        *temp_r2_2 |= 2;
        temp_r2_3 = M2C_FIELD(M2C_FIELD(arg0, void **, 140), u8 **, 4);
        *temp_r2_3 |= 2;
        temp_r2_4 = M2C_FIELD(M2C_FIELD(arg0, void **, 144), u8 **, 4);
        *temp_r2_4 |= 2;
        if (M2C_FIELD(arg0, u8 *, 163) != 0)
            goto second_arm;
        if (551 == M2C_FIELD(arg0, s32 *, 124))
            goto second_arm;
        temp_r6_5 = get_catalog_object();
        temp_r5 = g_game_state_root;
        menu_add_item_text_row(temp_r5, temp_r6_5, 0, 0, callback_entry_create(&profile_card_refresh_complete, arg0, 0));
        func_020c146c(arg0, arg0 + 96);
        temp_r2_5 = M2C_FIELD(M2C_FIELD(arg0, void **, 96), u8 **, 4);
        *temp_r2_5 &= ~2;
        temp_r2_6 = M2C_FIELD(M2C_FIELD(arg0, void **, 100), u8 **, 4);
        *temp_r2_6 &= ~2;
        temp_r2_7 = M2C_FIELD(M2C_FIELD(arg0, void **, 104), u8 **, 4);
        *temp_r2_7 &= ~2;
        temp_r2_8 = M2C_FIELD(M2C_FIELD(arg0, void **, 108), u8 **, 4);
        *temp_r2_8 &= ~2;
        temp_r2_9 = M2C_FIELD(M2C_FIELD(arg0, void **, 112), u8 **, 4);
        *temp_r2_9 &= ~2;
        temp_r2_10 = M2C_FIELD(M2C_FIELD(arg0, void **, 120), u8 **, 4);
        *temp_r2_10 &= ~2;
        goto arm_done;
    second_arm:
        if (551 == M2C_FIELD(arg0, s32 *, 124))
            goto third_arm;
        temp_r5_2 = catalog_unit_by_id();
        temp_r6_6 = g_game_state_root;
        menu_add_item_text_row(temp_r6_6, temp_r5_2, 0, 1, callback_entry_create(&profile_card_refresh_complete, arg0, 0));
        get_profile_game_group_id(M2C_FIELD(arg0, s32 *, 124));
        temp_r6_7 = get_profile_game_name_text_id(M2C_FIELD(arg0, s32 *, 124));
        set_widget_text_id(M2C_FIELD(arg0, void **, 136), M2C_FIELD(M2C_FIELD(temp_r5_2, void **, 4), u16 *, 6));
        temp_r2_11 = M2C_FIELD(M2C_FIELD(arg0, void **, 136), u8 **, 4);
        *temp_r2_11 &= ~2;
        set_widget_text_id(M2C_FIELD(arg0, void **, 140), 227U);
        temp_r2_12 = M2C_FIELD(M2C_FIELD(arg0, void **, 140), u8 **, 4);
        *temp_r2_12 &= ~2;
        set_widget_text_id(M2C_FIELD(arg0, void **, 144), temp_r6_7);
        temp_r2_13 = M2C_FIELD(M2C_FIELD(arg0, void **, 144), u8 **, 4);
        *temp_r2_13 &= ~2;
        goto arm_done;
    third_arm:
        temp_r5_3 = g_game_state_root;
        menu_add_item_text_row(temp_r5_3, NULL, 0, 1, callback_entry_create(&profile_card_refresh_complete, arg0, 0));
        set_widget_text_id(M2C_FIELD(arg0, void **, 140), 227U);
        temp_r2_14 = M2C_FIELD(M2C_FIELD(arg0, void **, 140), u8 **, 4);
        *temp_r2_14 &= ~2;
    arm_done:
        M2C_FIELD(arg0, u8 *, 162) = 0;
        M2C_FIELD(arg0, u8 *, 164) = 0;
        M2C_FIELD(arg0, u16 *, 128) = (u16)(M2C_FIELD(arg0, u16 *, 128) + 1);
    }
    user_achievements_top_screen_slot_07(arg0);
}
/* Profiles the user card's widget slots from its descriptor list: each entry's
 * catalog id picks the slot to fill at offsets 64..144 / 136..144 and marks
 * the widget visible; then the main text panel is refreshed. Same execution
 * pattern as the sibling user_profile_card_slot_* handlers in this unit (see the
 * note at the top of the file) - they differ only in which card instance they run on. */
void user_profile_card_slot_08(void *card) {
    void user_screen_type_slot_08(void *);
    M2C_UNK set_widget_panel_text(s32, M2C_UNK *);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    extern M2C_UNK user_profile_card_button_callback;
    int index;
    long elemOffset;
    s32 widgetId;
    void *entry;
    void *info;
    void **slot;
    register s32 panel;

    user_screen_type_slot_08(card);
    index = 0;
    if (index < (u32)M2C_FIELD(M2C_FIELD(card, void **, 28), u8 *, 2)) {
        elemOffset = 0;
        do {
            entry = M2C_FIELD((M2C_FIELD(card, void **, 28) + elemOffset), void **, 12);
            info = M2C_FIELD(entry, void **, 4);
            widgetId = info != NULL ? M2C_FIELD(info, u16 *, 2) : 65535;
            if (widgetId != 65535) {
                switch (widgetId) {
                case 142:
                    M2C_FIELD(card, void **, 132) = entry;
                    break;
                case 712:
                    M2C_FIELD(card, void **, 60) = entry;
                    *(u8 *)M2C_FIELD(entry, void **, 4) |= 2;
                    break;
                case 143:
                case 144:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4512);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 145:
                case 146:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4572);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 147:
                case 148:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4632);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 149:
                case 150:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4692);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 151:
                case 152:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4752);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 153:
                case 154:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4812);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 155:
                case 156:
                    slot = (void **)((u8 *)card + widgetId * 32 - 4872);
                    *slot = entry;
                    *(u8 *)M2C_FIELD(*slot, void **, 4) |= 2;
                    break;
                case 157:
                    M2C_FIELD(card, void **, 136) = entry;
                    *(u8 *)M2C_FIELD(M2C_FIELD(card, void **, 136), void **, 4) |= 2;
                    break;
                case 158:
                    M2C_FIELD(card, void **, 140) = entry;
                    *(u8 *)M2C_FIELD(M2C_FIELD(card, void **, 140), void **, 4) |= 2;
                    break;
                case 159:
                    M2C_FIELD(card, void **, 144) = entry;
                    *(u8 *)M2C_FIELD(M2C_FIELD(card, void **, 144), void **, 4) |= 2;
                    break;
                }
                entry = M2C_FIELD((M2C_FIELD(card, void **, 28) + elemOffset), void **, 12);
                info = M2C_FIELD(entry, void **, 4);
                if ((info != NULL ? ((u32) * (u8 *)info << 24) >> 28 : 14) == 1)
                    M2C_FIELD(entry, M2C_UNK **, 8) = &user_profile_card_button_callback;
            }
            index++;
            elemOffset += 4;
        } while (index < (u32)M2C_FIELD(M2C_FIELD(card, void **, 28), u8 *, 2));
    }
    panel = M2C_FIELD(card, s32 *, 132);
    if (panel != 0 && M2C_FIELD(card, u8 *, 165) != 0) {
        set_widget_panel_text(panel, (M2C_UNK *)((u8 *)card + 148));
        menu_tree_transfer_request_checked(card, M2C_FIELD(card, u8 *, 16) == 0 ? 1 : 0);
    }
}

/* Callback invoked when one of the card's async refreshes finishes: decrement the
 * pending-refresh gate at PROFILE_CARD_GATE and, on the last completion, clear
 * PROFILE_CARD_EMPTY and reveal the child widget (clear WIDGET_FLAG_HIDDEN, raise
 * WIDGET_FLAG_DIRTY on its +4 info flag byte). NOTE (same execution): the
 * achievement-screen refresh handlers (func_020c1708 and siblings) register this
 * very same callback, so the gate-release path is shared with those screens; the
 * HIDDEN-clear/DIRTY-set sequence also matches the other user_profile_card_slot_*
 * handlers in this unit. */
void profile_card_refresh_complete(void *card) {
    u8 *widgetFlags;
    u8 *childFlags;

    M2C_FIELD(card, u16 *, PROFILE_CARD_GATE) = (u16)(M2C_FIELD(card, u16 *, PROFILE_CARD_GATE) - 1);
    if (M2C_FIELD(card, u16 *, PROFILE_CARD_GATE) == 0) {
        M2C_FIELD(card, s8 *, PROFILE_CARD_EMPTY) = 0;
        childFlags = M2C_FIELD(M2C_FIELD(card, void **, PROFILE_CARD_CHILD), u8 **, 4);
        *childFlags &= ~WIDGET_FLAG_HIDDEN;
        widgetFlags = M2C_FIELD(M2C_FIELD(card, void **, PROFILE_CARD_CHILD), u8 **, 4);
        if (widgetFlags != NULL) {
            *widgetFlags |= WIDGET_FLAG_DIRTY;
        }
    }
}

/* No-op callback installed in a user-profile card's callback slot at construction.
 * NOTE (same execution): a bare "return 0" with no byte-identical twin. */
s32 profile_card_noop_callback(void) {
    return 0;
}

/* Show or hide the user profile card. `show` != 0 saves the sub-screen display
 * control, enables the card's BG layers, then adjusts which widget slots are
 * visible and refreshes their text (full or light mode, depending on the card's
 * flags); `show` == 0 restores the display control and clears the selected game.
 * Same execution pattern as the other user_profile_card_* slot handlers in this
 * unit (see the note at the top of the file); only the card instance differs.
 * No other function has byte-identical execution. */
s32 user_profile_card_show(void *card, s32 show) {
    M2C_UNK text_overlay_refresh_for_scene_mode();
    M2C_UNK func_020c146c(void *, void *);
    M2C_UNK splash_restore_dispcnt(void *);
    M2C_UNK splash_save_dispcnt();
    s32 hideMask2, hideMask1, groupIndex;
    u8 *flags;
    void *slotGroup;
    if (show == 0)
        goto off;
    splash_save_dispcnt();
    *(s32 *)67112960 = 7168 | (*(s32 *)67112960 & 4294959359U);
    if (M2C_FIELD(card, u8 *, PROFILE_CARD_DIRTY) == 0)
        goto finish;
    if (M2C_FIELD(card, u8 *, PROFILE_CARD_SEL_CHANGED) == 0)
        goto light;
    groupIndex = 0;
    slotGroup = card;
    hideMask1 = 2;
    hideMask2 = 2;
    do {
        groupIndex++;
        flags = M2C_FIELD(M2C_FIELD(slotGroup, void **, 64), u8 **, 4);
        *flags &= ~2;
        flags = M2C_FIELD(M2C_FIELD(slotGroup, void **, 68), u8 **, 4);
        *flags |= 2;
        flags = M2C_FIELD(M2C_FIELD(slotGroup, void **, 72), u8 **, 4);
        *flags &= ~hideMask1;
        flags = M2C_FIELD(M2C_FIELD(slotGroup, void **, 76), u8 **, 4);
        *flags &= ~hideMask2;
        flags = M2C_FIELD(M2C_FIELD(slotGroup, void **, 80), u8 **, 4);
        *flags &= ~2;
        flags = M2C_FIELD(M2C_FIELD(slotGroup, void **, 88), u8 **, 4);
        *flags &= ~2;
        slotGroup += 32;
    } while (groupIndex < 2);
    flags = M2C_FIELD(M2C_FIELD(card, void **, 60), u8 **, 4);
    *flags |= 2;
    flags = M2C_FIELD(M2C_FIELD(card, void **, 136), u8 **, 4);
    *flags |= 2;
    flags = M2C_FIELD(M2C_FIELD(card, void **, 140), u8 **, 4);
    *flags |= 2;
    flags = M2C_FIELD(M2C_FIELD(card, void **, 144), u8 **, 4);
    *flags |= 2;
    func_020c146c(card, card + 64);
    func_020c146c(card, card + 96);
    goto finish;
light:
    if (M2C_FIELD(card, u8 *, PROFILE_CARD_SHOW_WIDGETS)) {
        flags = M2C_FIELD(M2C_FIELD(card, void **, 60), u8 **, 4);
        *flags |= 2;
        flags = M2C_FIELD(M2C_FIELD(card, void **, 136), u8 **, 4);
        *flags |= 2;
        flags = M2C_FIELD(M2C_FIELD(card, void **, 140), u8 **, 4);
        *flags |= 2;
        flags = M2C_FIELD(M2C_FIELD(card, void **, 144), u8 **, 4);
        *flags |= 2;
        M2C_FIELD(card, u8 *, PROFILE_CARD_SHOW_WIDGETS) = 0;
    }
finish:
    M2C_FIELD(card, u8 *, PROFILE_CARD_DIRTY) = 0;
    goto ret;
off:
    text_overlay_refresh_for_scene_mode();
    if (M2C_FIELD(card, u8 *, PROFILE_CARD_DIRTY) == 0) {
        M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_TEXT_ID) = PROFILE_GAME_ID_NONE;
        M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) = PROFILE_GAME_ID_NONE;
        M2C_FIELD(card, u8 *, PROFILE_CARD_EMPTY) = 1;
    }
    splash_restore_dispcnt(card);
ret:
    return 1;
}

/* Profile-card button callback: forwards the widget's input event to the shared
 * button input handler and reports no result change.
 * NOTE (same execution): byte-identical to user_lobby_settings_button_callback,
 * user_map_tab_button_callback, objectives_tab_button_callback, func_020d85c8
 * and user_score_tab_button_callback. */
s32 user_profile_card_button_callback(void) {
    M2C_UNK user_button_widget_handle_input();
    user_button_widget_handle_input();
    return 0;
}

u8 profile_card_set_background(void *card, void *item, s32 unused0, s32 unused1, u8 force) {
    void *get_item_catalog_object(void *);
    M2C_UNK menu_tree_transfer_request_checked(void *, M2C_UNK);
    M2C_UNK set_widget_panel_text(s32, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    s32 collection_contains_item(s32, void *, M2C_UNK);
    M2C_UNK text_concat(M2C_UNK *, M2C_UNK *, M2C_UNK *);
    extern M2C_UNK str_ui_dir, str_all_in_one, str_playercard_bg, str_black_bg;
    extern s32 g_collection_manager;
    M2C_UNK bg_path[3], black_bg[3], clear_text[3], ui_text[3], name_text[3], prefix_text[3], suffix_text[3];
    M2C_UNK refresh_item, refresh_clear;
    u16 game_id;
    u8 unused;
    void *resolved = NULL, *wrapper = NULL;
    /* Set the card's displayed game id and swap its panel between the
     * "UI/AllInOne/Playercard_BG" art (item owned, or force set) and the
     * "UI/BlackBG" placeholder, then refresh the card's tree node. NOTE (same
     * execution): the load/concat/free text block is shared with profile_card_set_compare_items
     * and the dirty/refresh tail is the same execution as the other
     * user_profile_card_slot_* handlers in this unit; only the card instance and
     * the path strings differ. */
    if (item != NULL) {
        switch (M2C_FIELD(M2C_FIELD(item, void **, 4), u8 *, 8)) {
        case 0:
            resolved = item;
            break;
        case 2:
            wrapper = (void *)((u32)item + 0);
            goto do_call;
        }
    }
    goto after_switch;
do_call:
    resolved = get_item_catalog_object(wrapper);
after_switch:
    if (resolved != NULL) {
        game_id = M2C_FIELD(M2C_FIELD(resolved, void **, 4), u16 *, 4);
        if ((M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) == game_id) && (M2C_FIELD(card, u8 *, PROFILE_CARD_SEL_CHANGED) == 0))
            goto done;
        M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) = game_id;
        if (((wrapper != NULL) && (collection_contains_item(g_collection_manager, wrapper, 0) != 0)) || (force != 0)) {
            M2C_FIELD(card, s8 *, PROFILE_CARD_BG_PLACEHOLDER) = 0;
            text_load_from_string(ui_text, &str_ui_dir);
            text_load_from_string(name_text, &str_all_in_one);
            text_concat(prefix_text, ui_text, name_text);
            text_load_from_string(suffix_text, &str_playercard_bg);
            text_concat(bg_path, prefix_text, suffix_text);
            text_free(suffix_text);
            text_free(prefix_text);
            text_free(name_text);
            text_free(ui_text);
            set_widget_panel_text(M2C_FIELD(card, s32 *, PROFILE_CARD_PANEL), bg_path);
            text_free(bg_path);
        } else {
            M2C_FIELD(card, s8 *, PROFILE_CARD_BG_PLACEHOLDER) = 1;
            text_load_from_string(black_bg, &str_black_bg);
            set_widget_panel_text(M2C_FIELD(card, s32 *, PROFILE_CARD_PANEL), black_bg);
            text_free(black_bg);
        }
        refresh_item = 1;
        M2C_FIELD(card, s8 *, PROFILE_CARD_DIRTY) = 1;
        if (M2C_FIELD(card, u8 *, MENU_NODE_COLLAPSED_FLAG) != 0)
            refresh_item = 0;
        menu_tree_transfer_request_checked(card, refresh_item);
        M2C_FIELD(card, u8 *, PROFILE_CARD_SEL_CHANGED) = 0;
        M2C_FIELD(card, s8 *, PROFILE_CARD_UPDATED) = 1;
        return 1;
    }
    if ((M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) != PROFILE_GAME_ID_NONE) || (M2C_FIELD(card, u8 *, PROFILE_CARD_EMPTY) != 0)) {
        M2C_FIELD(card, s8 *, PROFILE_CARD_BG_PLACEHOLDER) = 1;
        M2C_FIELD(card, s32 *, PROFILE_CARD_GAME_ID) = PROFILE_GAME_ID_NONE;
        text_load_from_string(clear_text, &str_black_bg);
        set_widget_panel_text(M2C_FIELD(card, s32 *, PROFILE_CARD_PANEL), clear_text);
        refresh_clear = 1;
        M2C_FIELD(card, s8 *, PROFILE_CARD_DIRTY) = 1;
        M2C_FIELD(card, s8 *, PROFILE_CARD_UPDATED) = 1;
        if (M2C_FIELD(card, u8 *, MENU_NODE_COLLAPSED_FLAG) != 0)
            refresh_clear = 0;
        menu_tree_transfer_request_checked(card, refresh_clear);
        text_free(clear_text);
    }
done:
    M2C_FIELD(card, u8 *, PROFILE_CARD_SEL_CHANGED) = 0;
    return 0;
}

s32 user_profile_card_slot_01(s32 profileCard) {
    M2C_UNK effect_free(s32);
    /* Deleting vtable destructor (slot 1) for a user-profile-card item: free its title
     * text buffer, run the shared non-deleting item-object teardown, then free the item
     * itself.  NOTE (same execution): user_profile_card_slot_00 performs the same
     * teardown but omits the trailing effect_free; the other *_slot_01 item destructors
     * (e.g. user_options_slot_01, user_screen_type_slot_01) share this skeleton. */
    text_free(profileCard + PROFILE_CARD_TEXT);
    item_object_base_cleanup(profileCard);
    effect_free(profileCard);
    return profileCard;
}

s32 user_profile_card_slot_00(s32 profileCard) {
    M2C_UNK item_object_base_cleanup(s32);
    M2C_UNK text_free(s32);
    /* Non-deleting vtable destructor (slot 0) of the user-profile-card item: free
       its title TextBuffer at PROFILE_CARD_TEXT, run the shared item-object teardown,
       and return the card. NOTE (same execution): user_profile_card_slot_01 runs this
       same teardown then additionally effect_free(profileCard); the other *_slot_00
       item destructors (user_cheat_keyboard_screen_slot_00, user_background_widget_slot_00,
       user_store_hints_top_slot_00) share this body with a different text offset. */
    text_free(profileCard + PROFILE_CARD_TEXT);
    item_object_base_cleanup(profileCard);
    return profileCard;
}
