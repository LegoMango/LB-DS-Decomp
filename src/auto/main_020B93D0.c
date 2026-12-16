/* 21 functions from 0x020B93D0 to 0x020BA200 (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
struct VtblB93D0 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_item_objects[];
extern u32 data_0214ca50;

s32 menu_create_item_node_chain();
void item_object_base_cleanup(void *);
void effect_free(void *);

#pragma thumb on
void func_020b93d0(void *arg0, void *arg1, void *arg2, void *arg3) {
    /* Execution matches target; register allocation/scheduling differs in places. */
    M2C_UNK func_020b84ac(void *, void **, void **);
    M2C_UNK func_020eb5b4(M2C_UNK);
    M2C_UNK func_020e137c(void *);
    M2C_UNK func_020e1d14(void *, u8);
    M2C_UNK func_02000d30(void *);
    M2C_UNK func_020e06fc(void *, u16, s16);
    M2C_UNK func_02088454(void);
    M2C_UNK func_020892b0(M2C_UNK, s32);
    extern M2C_UNK data_021585a8;
    void *sp4, *sp0, *p;
    s32 r;
    u16 i;
    s32 idx;
    u8 *a = arg0;
    (void)arg1; (void)arg2; (void)arg3;
    func_020b84ac(arg0, &sp4, &sp0);
    if (sp4 == 0) goto fail;
    if (sp0 == 0) goto fail;
    if (!func_020eb5b4(*(void **)&data_021585a8)) goto fail;
    r = func_020e137c(arg0);
    *(void **)((u8 *)(*(void ***)((u8 *)arg0 + 156))[a[272]] + 4) = sp0;
    *(void **)((u8 *)(*(void ***)((u8 *)arg0 + 204))[a[273]] + 4) = sp4;
    if (a[275] && r == **(u32 **)((u8 *)*(void **)(a + 156) + a[272] * 4)) {
        p = (*(void ***)(a + 204))[a[273]];
        func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)p + 4) + 1));
        a[275] = !a[275];
    } else if (!a[275] && r == **(u32 **)((u8 *)*(void **)(a + 204) + a[273] * 4)) {
        p = (*(void ***)(a + 156))[a[272]];
        func_020e1d14(arg0, *(u8 *)((u8 *)*(void **)((u8 *)*(void **)p + 4) + 1));
        a[275] = !a[275];
    }
    i = *(u16 *)((u8 *)*(void **)((u8 *)func_02000d30(sp0) + 4) + 4);
    func_020e06fc(a + 68, i, (s8)a[272]);
    i = *(u16 *)((u8 *)*(void **)((u8 *)func_02000d30(sp4) + 4) + 4);
    ((M2C_UNK (*)(void *, u16, u16))func_020e06fc)(a + 68, i, (u16)((s8)a[273] + 9));
    i = *(u16 *)((u8 *)*(void **)((u8 *)func_02000d30(sp0) + 4) + 4);
    idx = (s8)a[272];
    if ((u32)idx < 5) {
        *(u16 *)((a + idx * 2) + 128) = i;
    } else {
        *(u16 *)((a + idx * 2) + 110) = i;
    }
    a[277] = 1;
    func_020892b0(func_02088454(), 2);
    return;
fail:
    func_020892b0(func_02088454(), 6);
}
/* Refreshes the customize-army item screen after the active list/tab changes: repositions the
 * highlight and cursor sprites for the selected child, updates the menu-tree selection and,
 * when the screen's info-panel flag is set, refreshes the selected item's collection panel. */
void item_screen_refresh_selection(void *arg0) {
    M2C_UNK point2d_init(void *);
    M2C_UNK make_board_pos(void *, s32, s32);
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    void item_screen_update_focus_position(void *);
    void *menu_element_get_screen_point(void *, void *);
    void profile_card_set_background(void *, void *, s32, s32, s32);

    u8 *screen;
    void *selectedObj;
    u8 boardPos[8];
    u8 cursorPos[8];
    u8 auxPos[8];
    u8 pad[4];

    screen = (u8 *)arg0;
    point2d_init(boardPos);

    if (screen[275] != 0) {
        selectedObj = *(void **)(*(void **)(*(u8 **)(screen + 156) + (screen[272] << 2)));
        menu_tree_set_selected_child(screen, *(u8 *)((u8 *)*(void **)((u8 *)selectedObj + 4) + 1));
        *(u8 *)((u8 *)*(void **)(*(u8 **)(screen + 268) + 4) + 12) = 31;

        {
            void *v = *(void **)((u8 *)selectedObj + 4);
            s32 r1 = *(s16 *)((u8 *)v + 6) - 2;
            s32 r2 = *(s16 *)((u8 *)v + 4) - 2;
            make_board_pos(cursorPos, (s16)r1, (s16)r2);
        }

        {
            void *obj = *(void **)(screen + 268);
            (*(void (**)(void *, void *))(*(u32 *)obj + 16))(obj, cursorPos);
        }

        item_screen_update_focus_position(screen);

        {
            u32 r2 = 10;
            void *r0 = *(void **)(*(u8 **)(screen + 204) + (*(u8 *)(screen + 273) << 2));
            u32 r1_off = r2 + 254;
            void *r1 = *(void **)(screen + r1_off);
            r0 = *(void **)r0;
            *(u8 *)((u8 *)*(void **)((u8 *)r1 + 4) + 12) = r2;
            menu_element_get_screen_point(r0, boardPos);
        }

        {
            u8 *r1 = auxPos;
            s32 r0 = 20;
            *(s16 *)(r1 + r0) = *(s16 *)(r1 + r0) - 2;
            r0 = 22;
            *(s16 *)(r1 + r0) = *(s16 *)(r1 + r0) - 2;
            {
                void *obj = *(void **)(screen + (r0 + 242));
                (*(void (**)(void *, void *))(*(u32 *)obj + 16))(obj, boardPos);
            }
        }
    } else {
        void *r3 = *(void **)(*(void **)(*(u8 **)(screen + 156) + (screen[272] << 2)));
        u32 r2 = 10;
        void *r0 = *(void **)(screen + 268);
        *(u8 *)((u8 *)*(void **)((u8 *)r0 + 4) + 12) = r2;

        {
            void *v = *(void **)((u8 *)r3 + 4);
            s32 r1 = *(s16 *)((u8 *)v + 6) - 2;
            s32 r2_val = *(s16 *)((u8 *)v + 4) - 2;
            make_board_pos(auxPos, (s16)r1, (s16)r2_val);
        }

        {
            void *obj = *(void **)(screen + 268);
            (*(void (**)(void *, void *))(*(u32 *)obj + 16))(obj, auxPos);
        }

        item_screen_update_focus_position(screen);

        {
            selectedObj = *(void **)(*(void **)(*(u8 **)(screen + 204) + (*(u8 *)(screen + 273) << 2)));
            *(u8 *)((u8 *)*(void **)(*(u8 **)(screen + 264) + 4) + 12) = 31;
            menu_element_get_screen_point(selectedObj, boardPos);
            menu_tree_set_selected_child(screen, *(u8 *)((u8 *)*(void **)((u8 *)selectedObj + 4) + 1));
        }

        {
            u8 *r1 = auxPos;
            s32 r0 = 20;
            *(s16 *)(r1 + r0) = *(s16 *)(r1 + r0) - 2;
            r0 = 22;
            *(s16 *)(r1 + r0) = *(s16 *)(r1 + r0) - 2;
            {
                void *obj = *(void **)(screen + (r0 + 242));
                (*(void (**)(void *, void *))(*(u32 *)obj + 16))(obj, boardPos);
            }
        }
    }

    {
        u8 *r1 = auxPos;
        *(s16 *)(r1 + 20) = *(s16 *)((u8 *)*(void **)(*(u8 **)(screen + 240) + 4) + 6);
        *(s16 *)(r1 + 22) = *(s16 *)((u8 *)*(void **)(*(u8 **)(screen + 268) + 4) + 4) + 3;
    }

    {
        void *obj = *(void **)(screen + 240);
        (*(void (**)(void *, void *))(*(u32 *)obj + 16))(obj, boardPos);
    }

    {
        u32 r1 = 69 << 2;
        if (screen[r1] != 0) {
            void *r0;
            void *r2;
            if (screen[r1 - 1] != 0) {
                r0 = screen;
                r2 = *(void **)(r0 + 156);
                r0 = (void *)(r1 - 4);
            } else {
                r0 = screen;
                r2 = *(void **)(r0 + 204);
                r0 = (void *)(r1 - 3);
            }
            r0 = *(void **)((u8 *)r2 + (screen[(u32)r0] << 2));
            {
                void *r1_obj = *(void **)((u8 *)r0 + 4);
                void *r0_check = *(void **)(screen + 96);
                if (r0_check != 0) {
                    u32 r2_zero = 0;
                    u32 r3_zero = r2_zero;
                    profile_card_set_background(r0_check, r1_obj, r2_zero, r3_zero, 0);
                }
            }
            screen[r1] = 0;
        }
    }
}

/* Rebuilds the customize-army screen's item list: clears the 25 slot records,
 * scans catalog objects of kind 2 for items in the active category/group (other
 * than the one already selected), fills each matching slot with the item's id
 * and state plus its icon, then clamps the cursor and marks the list ready.
 * No sibling function runs the same body. */
void item_screen_rebuild_item_list(void *screen) {
    void *get_store_item_by_index(s32);
    s32 get_item_catalog_object(void *);
    s32 profile_game_is_featured(u16);
    s32 item_anim_id_to_group_index(u16);
    s32 collection_contains_item(void *, void *, s32);
    s32 is_object_registered(s32);
    u16 item_slot_tag_for_game_id(u16);
    M2C_UNK catalog_icon_draw_at_slot(void *, u16, s16);
    extern M2C_UNK g_collection_manager;

    s32 clearFlag;
    void *iconArea;
    s32 foundCount;
    s32 groupIndex;
    s32 catalogIndex;

    void *screenRef;
    u32 slotIndex;
    s32 nullRef;
    s32 hiddenState;
    s32 visibleFlag;
    void *itemObj;
    void *itemDef;
    void *slotSub;
    s32 itemMatches;

    screenRef = screen;
    slotIndex = 0;
    foundCount = slotIndex;
    nullRef = slotIndex;
    hiddenState = 31;
    visibleFlag = 2;

    do {
        void *slot = *(void **)(*(u8 **)((u8 *)screenRef + ITEM_SCREEN_SLOT_ARRAY) + ((slotIndex & 255) << 2));
        slotIndex++;
        slotSub = *(void **)slot;
        *((void **)slot + 1) = (void *)nullRef;
        *(u8 *)*(void **)((u8 *)slotSub + 4) |= visibleFlag;
        *(u8 *)((u8 *)*(void **)((u8 *)slotSub + 4) + 12) = hiddenState;
    } while ((s32)slotIndex < ITEM_SCREEN_SLOT_COUNT);

    if (*(s8 *)((u8 *)screenRef + ITEM_SCREEN_ACTIVE_CAT) >= 5) {
        groupIndex = *(s8 *)((u8 *)screenRef + ITEM_SCREEN_ACTIVE_CAT) - 4;
    }

    catalogIndex = 0;
    iconArea = (u8 *)screenRef + ITEM_SCREEN_ICON_AREA;
    clearFlag = 2;

    while (TRUE) {
        itemObj = get_store_item_by_index(catalogIndex);
        if (itemObj == NULL || *(u8 *)((u8 *)*(void **)((u8 *)itemObj + 8) + 92) != ITEM_SCREEN_REQUIRED_KIND) {
            goto next_item;
        }

        itemDef = (void *)get_item_catalog_object(itemObj);
        itemMatches = 0;

        if (*(s8 *)((u8 *)screenRef + ITEM_SCREEN_ACTIVE_CAT) < 5) {
            if (*(s8 *)((u8 *)screenRef + ITEM_SCREEN_ACTIVE_CAT) == *(u8 *)((u8 *)*(void **)((u8 *)itemDef + 8) + 92)) {
                if (profile_game_is_featured(*(u16 *)((u8 *)*(void **)((u8 *)itemDef + 4) + 4)) != 0) {
                    itemMatches = 1;
                }
            }
        }

        if (*(s8 *)((u8 *)screenRef + ITEM_SCREEN_ACTIVE_CAT) >= 5) {
            u8 itemKind = *(u8 *)((u8 *)*(void **)((u8 *)itemDef + 8) + 92);
            if (itemKind == 5) {
                goto check_group;
            }
            if (itemKind == 6) {
            check_group:
                if (groupIndex == item_anim_id_to_group_index(*(u16 *)((u8 *)*(void **)((u8 *)itemDef + 4) + 4))) {
                    itemMatches = 1;
                }
            }
        }

        if (itemMatches == 0) {
            goto next_item;
        }

        if (itemObj == *(void **)((u8 *)*(void **)(*(void **)((u8 *)screenRef + ITEM_SCREEN_SELECTED_ARRAY) + (u8)*(s8 *)((u8 *)screenRef + ITEM_SCREEN_ACTIVE_CAT) * 4) + 4)) {
            goto next_item;
        }

        {
            void *slot = *(void **)(*(u8 **)((u8 *)screenRef + ITEM_SCREEN_SLOT_ARRAY) + ((foundCount & 255) << 2));
            slotSub = *(void **)slot;
            *((void **)slot + 1) = itemObj;
            *(u8 *)*(void **)((u8 *)slotSub + 4) &= ~clearFlag;

            if (collection_contains_item(*(void **)&g_collection_manager, itemObj, 0) != 0) {
                *(u16 *)((u8 *)*(void **)((u8 *)slotSub + 4) + 36) = foundCount + 949;
                if (*(void **)((u8 *)slotSub + 4) != NULL) {
                    *(u8 *)*(void **)((u8 *)slotSub + 4) |= 4;
                }
                if (((s32 (*)(void *, void *))is_object_registered)(*(void **)&g_collection_manager, itemObj) == 0) {
                    *(u8 *)((u8 *)*(void **)((u8 *)slotSub + 4) + 12) = 10;
                }
            } else {
                void *defObj = (void *)get_item_catalog_object(itemObj);
                *(u16 *)((u8 *)*(void **)((u8 *)slotSub + 4) + 36) = item_slot_tag_for_game_id(*(u16 *)((u8 *)*(void **)((u8 *)defObj + 4) + 4));
                if (*(void **)((u8 *)slotSub + 4) != NULL) {
                    *(u8 *)*(void **)((u8 *)slotSub + 4) |= 4;
                }
            }

            ((void (*)(void *, u16, u16))catalog_icon_draw_at_slot)(iconArea, *(u16 *)((u8 *)*(void **)((u8 *)itemDef + 4) + 4), foundCount + 9);
            foundCount++;
        }

    next_item:
        catalogIndex++;
        if (catalogIndex >= CATALOG_OBJECT_COUNT) {
            break;
        }
    }

    if (*(s8 *)((u8 *)screenRef + ITEM_SCREEN_CURSOR_INDEX) >= foundCount) {
        *(u8 *)((u8 *)screenRef + ITEM_SCREEN_CURSOR_INDEX) = 0;
    }
    *(u8 *)((u8 *)screenRef + ITEM_SCREEN_READY_FLAG) = 1;
}

/* Positions the customize-army item screen's highlight and info-panel cursor from
 * the active category's selected item. Categories 0-5/7-8 use that item's icon
 * position; category 6 (the "back" child) uses the fourth selected-array slot.
 * NOTE (same execution): no byte-identical twin is known;
 * item_screen_refresh_selection repeats this panel setup inline in both arms. */
void item_screen_update_focus_position(void *screen) {
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    M2C_UNK user_list_widget_set_highlight_end(void *, void *);
    void *menu_element_get_screen_point(void *, void *);
    M2C_UNK point2d_init(void *);
    M2C_UNK make_board_pos(void *, s32, s32);
    u8 cursorPos[8];
    u8 boardPos[8];
    s8 activeCategory;
    void *selectedItem;

    point2d_init(cursorPos);
    activeCategory = M2C_FIELD(screen, s8 *, ITEM_SCREEN_ACTIVE_CAT);
    switch (activeCategory) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        selectedItem = M2C_FIELD(M2C_FIELD(screen, void **, ITEM_SCREEN_SELECTED_ARRAY), void **, (u32)(u8)activeCategory * 4);
        selectedItem = M2C_FIELD(selectedItem, void **, 0);
        menu_element_get_screen_point(selectedItem, cursorPos);
        menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(selectedItem, void **, 4), u8 *, 1));
        M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, ITEM_SCREEN_INFO_PANEL), void **, 4), u8 *, 12) = ITEM_SCREEN_PANEL_COLOR;
        make_board_pos(boardPos, (s16)(M2C_FIELD(M2C_FIELD(selectedItem, void **, 4), s16 *, 6) - 2), (s16)(M2C_FIELD(M2C_FIELD(selectedItem, void **, 4), s16 *, 4) - 2));
        (*(M2C_UNK (**)(void *, void *))((*(u32 *)M2C_FIELD(screen, void **, ITEM_SCREEN_INFO_PANEL)) + 16))(M2C_FIELD(screen, void **, ITEM_SCREEN_INFO_PANEL), boardPos);
        M2C_FIELD(&boardPos, s16 *, 12) = (s16)M2C_FIELD(screen, s16 *, ITEM_SCREEN_FOCUS_Y);
        M2C_FIELD(&boardPos, s16 *, 14) = (s16)(M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, ITEM_SCREEN_INFO_PANEL), void **, 4), s16 *, 4) - 9);
        user_list_widget_set_highlight_end(screen + ITEM_SCREEN_FOCUS_WIDGET, cursorPos);
        return;
    case ITEM_SCREEN_BACK_CATEGORY:
        menu_element_get_screen_point(M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, ITEM_SCREEN_SELECTED_ARRAY), void **, 16), void **, 0), cursorPos);
        M2C_FIELD(&boardPos, s16 *, 12) = (s16)M2C_FIELD(screen, s16 *, ITEM_SCREEN_FOCUS_Y);
        M2C_FIELD(&boardPos, s16 *, 14) = (s16)(M2C_FIELD(&boardPos, s16 *, 14) - 7);
        user_list_widget_set_highlight_end(screen + ITEM_SCREEN_FOCUS_WIDGET, cursorPos);
        return;
    }
}
/* Advance the customize-army screen's state machine: initial/disabled states confirm
 * the category when it changed, otherwise refresh the populated selection list; state
 * 1 moves on to confirmation. NOTE (same execution): no byte-identical twin; the shape
 * is shared with user_store_mini_figs_update_state (different offsets). */
void customize_army_update_state(void *screen) {
    M2C_UNK set_customize_army_state(void *, M2C_UNK);
    void item_screen_refresh_selection(void *);
    u8 readyFlag;
    s8 confirmedCat;
    switch (M2C_FIELD(screen, s32 *, ARMY_SLOT_STATE)) {
    case ARMY_SLOT_STATE_INITIAL:
    case ARMY_SLOT_STATE_DISABLE_LIST:
        confirmedCat = M2C_FIELD(screen, s8 *, ARMY_SLOT_CONFIRMED_CAT);
        if ((M2C_FIELD(screen, s8 *, ITEM_SCREEN_ACTIVE_CAT) != confirmedCat) || (confirmedCat == -1)) {
            set_customize_army_state(screen, ARMY_SLOT_STATE_ENABLE_LIST);
            break;
        }
        readyFlag = M2C_FIELD(screen, u8 *, ITEM_SCREEN_READY_FLAG);
        if (readyFlag != 0) {
            item_screen_refresh_selection(screen);
        }
        break;
    case ARMY_SLOT_STATE_ENABLE_LIST:
        set_customize_army_state(screen, ARMY_SLOT_STATE_CONFIRM);
        break;
    case ARMY_SLOT_STATE_CONFIRM:
        break;
    }
}

/* Vtable slot 3 (child-node getter) of the customize-army screen: return the
 * shared child object cached at ARMY_SLOT_CHILD_OBJ (+96).
 * NOTE (same execution): the user-screen slot_03 getters (user_credits_get_child_node,
 * user_stats_screen_get_child_node and their siblings) return their own child field
 * the same way. */
s32 user_customize_army_get_child_obj(void *screen) {
    return M2C_FIELD(screen, s32 *, ARMY_SLOT_CHILD_OBJ);
}

/* Initialise a freshly allocated item object as the item-19 screen: run the shared
 * base init, install the 13-entry slot vtable, clear the child handle and set up the
 * embedded text. NOTE (same execution): no byte-identical twin; the outline is shared
 * with init_user_store_concept_art_top_screen and weapon_menu_sub_ctor, which differ
 * in class id, vtable and text count. */
void *init_item19_screen(void *screen) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK text_init(void *);
    M2C_UNK text_clear(void *);
    extern M2C_UNK item19_screen_vtable;
    item_object_base_init(screen, ITEM19_SCREEN_ITEM_CLASS, 0);
    M2C_FIELD(screen, M2C_UNK **, SCREEN_ITEM_VTABLE) = &item19_screen_vtable;
    M2C_FIELD(screen, s32 *, SCREEN_ITEM_CHILD) = 0;
    text_init(screen + ITEM19_SCREEN_TEXT);
    text_clear(screen + ITEM19_SCREEN_TEXT);
    return screen;
}

void user_default_top_screen_slot_06(M2C_UNK item) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_default_top_screen_text_path;
    M2C_UNK text[3];

    /* Load the default-top-screen title from "UI\\FE\\DefaultTopScreen.bin" into a
     * temporary text buffer, install it on the item object and free the temporary.
     * NOTE (same execution): byte-identical to the other *_slot_06 text installers
     * (user_host_lobby_slot_06, user_profile_select_slot_06,
     * user_achievements_top_screen_slot_06, user_language_select_slot_06,
     * user_score_screen_slot_06, user_cheat_keyboard_screen_slot_06) and to the
     * load/install/free tail of init_user_wi_fi_screen. */
    text_load_from_string(text, &g_default_top_screen_text_path);
    item_object_install_text(item, text);
    text_free(text);
}

#pragma cplusplus on
extern "C" void *get_or_create_item19_screen(VtblB93D0 *parent) {
    /* Get or create the item-19 screen singleton (vtable data_0214ca00),
     * refreshing it when it already exists, then compare and merge up to four
     * levels of m3() children of the parent and the screen.
     * get_or_create_item_screen and camera_options_screen_create have the same
     * execution shape with a different screen class; get_or_create_single_player_menu_screen,
     * get_or_create_score_tab_screen and get_or_create_units_tab_screen run this same walk on other classes. */
    void *effect_alloc(s32, void *, s32);
    void *init_item19_screen(void *);
    M2C_UNK text_clear(void *);
    void reset_widget_panel_text(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    VtblB93D0 *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(VtblB93D0 **)(g_item_objects + 76);
    if (screen == NULL) {
        screen = (VtblB93D0 *)effect_alloc(76, &data_0214ca50, 32);
        if (screen != NULL) screen = (VtblB93D0 *)init_item19_screen(screen);
    } else {
        text_clear((u8 *)screen + 64);
        reset_widget_panel_text(*(void **)((u8 *)screen + 60));
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (screen->m3() != NULL) {
        if (parent != NULL) {
            src_child = (VtblB93D0 *)parent->m3();
            child = (VtblB93D0 *)screen->m3();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (child->m3() != NULL) {
                if (src_child != NULL) {
                    src_grandchild = (VtblB93D0 *)src_child->m3();
                    grandchild = (VtblB93D0 *)child->m3();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (grandchild->m3() != NULL) {
                        if (src_grandchild != NULL) {
                            src_leaf = (VtblB93D0 *)src_grandchild->m3();
                            leaf = (VtblB93D0 *)grandchild->m3();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (leaf->m3() != NULL) {
                                if (src_leaf != NULL) {
                                    leaf_child = (VtblB93D0 *)leaf->m3();
                                    menu_tree_link_tail(leaf_child, src_leaf->m3(), 0);
                                } else {
                                    menu_tree_link_tail(leaf->m3(), NULL, 0);
                                }
                            }
                        } else {
                            leaf = (VtblB93D0 *)grandchild->m3();
                            menu_tree_compare(NULL, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (leaf->m3() != NULL) menu_tree_link_tail(leaf->m3(), NULL, 0);
                        }
                    }
                } else {
                    grandchild = (VtblB93D0 *)child->m3();
                    menu_tree_compare(NULL, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (grandchild->m3() != NULL) {
                        leaf = (VtblB93D0 *)grandchild->m3();
                        menu_tree_compare(NULL, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (leaf->m3() != NULL) menu_tree_link_tail(leaf->m3(), NULL, 0);
                    }
                }
            }
        } else {
            child = (VtblB93D0 *)screen->m3();
            menu_tree_compare(NULL, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (child->m3() != NULL) {
                grandchild = (VtblB93D0 *)child->m3();
                menu_tree_compare(NULL, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (grandchild->m3() != NULL) {
                    leaf = (VtblB93D0 *)grandchild->m3();
                    menu_tree_compare(NULL, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (leaf->m3() != NULL) menu_tree_link_tail(leaf->m3(), NULL, 0);
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

void user_default_top_screen_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK set_widget_panel_text(void *, void *);
    s32 text_is_empty(void *);
    s32 byteOffset;
    u16 widgetId;
    unsigned index;
    void *temp_r0;
    void *descriptorList;
    void *textBuffer;
    void *item;
    u32 count;

    /* Walk the shared USER_TAB_FLAGS_OBJ item list: bind the id-11 item as the
     * screen's panel widget and, when the text at +64 is non-empty, copy it into
     * that panel and flag the list for a UI refresh.
     * NOTE (same execution): user_store_concept_art_top_slot_08 runs this identical
     * walk with a different bound id; no byte-identical twin is known. */
    user_screen_type_slot_08();
    index = 0;
    count = M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT);
    if (count <= index) return;
    byteOffset = 0;
    textBuffer = screen + DEFAULT_TOP_TEXT;
    do {
        item = M2C_FIELD((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) + byteOffset), void **, USER_TAB_ITEM_ARRAY);
        temp_r0 = M2C_FIELD(item, void **, USER_TAB_ITEM_INFO);
        if (temp_r0 != NULL) widgetId = M2C_FIELD(temp_r0, u16 *, USER_TAB_ITEM_ID);
        else widgetId = USER_TAB_INVALID_ITEM_ID;
        if ((widgetId != USER_TAB_INVALID_ITEM_ID) && (widgetId == DEFAULT_TOP_BIND_TEXT_ID)) {
            M2C_FIELD(screen, void **, DEFAULT_TOP_TEXT_WIDGET) = item;
            if (text_is_empty(textBuffer) == 0) {
                set_widget_panel_text(M2C_FIELD(screen, void **, DEFAULT_TOP_TEXT_WIDGET), textBuffer);
                descriptorList = M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ);
                if (descriptorList != NULL) {
                    M2C_FIELD(descriptorList, u8 *, 0) = (u8)(USER_TAB_UI_REFRESH_BIT | M2C_FIELD(descriptorList, u8 *, 0));
                }
            }
        }
        byteOffset += 4;
        index += 1;
    } while (index < (u32) M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ), u8 *, USER_TAB_ITEM_COUNT));
}

/* Enter/leave hook (vtable slot 12) of the default top-screen item object:
 * refresh the scene-mode text overlay and report success. Both the screen and the
 * activate/deactivate flag are ignored.
 * NOTE (same execution): byte-identical to user_store_concept_art_top_slot_12; the
 * other user_*_top_screen_slot_12 hooks share the enter/leave skeleton but do
 * screen-specific work around the same text_overlay_refresh_for_scene_mode call. */
s32 user_default_top_screen_slot_12(void *screen, s32 active) {
    M2C_UNK text_overlay_refresh_for_scene_mode();
    (void)screen;
    (void)active;
    text_overlay_refresh_for_scene_mode();
    return 1;
}

s32 ui_effect_set_panel_text(void *effect, M2C_UNK text) {
    M2C_UNK menu_tree_refresh_node(void *, M2C_UNK);
    s32 text_equals(void *, M2C_UNK);
    M2C_UNK text_append(void *, M2C_UNK);
    M2C_UNK set_widget_panel_text();
    s32 text_changed;
    u8 *flags;

    /* Set an effect's panel text: always raise the dirty bit and append the text to
     * the effect's text block; when a panel is attached and the text actually changed,
     * also update the panel and refresh the menu tree, returning 1. When there is no
     * panel or the text already matches, only append and return 0.
     * NOTE (same execution): no whole-function twin; the dirty-flag set and menu-tree
     * refresh tail is shared with the other UI-effect panel handlers. */
    flags = M2C_FIELD(effect, u8 **, MENU_NODE_STATE_FLAGS);
    if (flags != NULL) {
        *flags |= MENU_NODE_STATE_DIRTY;
    }
    if (M2C_FIELD(effect, s32 *, UI_EFFECT_TEXT_PANEL) != 0) {
        if (text_equals(effect + UI_EFFECT_TEXT_BLOCK, text) == 0) {
            text_changed = 1;
        } else {
            text_changed = 0;
        }
        if (text_changed != 0) {
            text_append(effect + UI_EFFECT_TEXT_BLOCK, text);
            set_widget_panel_text(M2C_FIELD(effect, s32 *, UI_EFFECT_TEXT_PANEL), text);
            menu_tree_refresh_node(effect, (M2C_FIELD(effect, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0);
            return 1;
        }
    }
    text_append(effect + UI_EFFECT_TEXT_BLOCK, text);
    return 0;
}

/* vtable slot_01 (deleting) destructor for the default top-screen item object: free
 * its embedded text buffer at +64 (DEFAULT_TOP_TEXT), run the shared item-object
 * teardown, then free the effect-allocated object itself.
 * NOTE (same execution): byte-identical to user_campaign_briefing_top_screen_slot_01
 * and user_store_concept_art_top_slot_01; user_default_top_screen_slot_00 runs the
 * same teardown but without the trailing effect_free. */
s32 user_default_top_screen_slot_01(s32 item) {
    text_free(item + DEFAULT_TOP_TEXT);
    item_object_base_cleanup(item);
    effect_free(item);
    return item;
}

/* Deleting destructor (vtable slot_00) for the default top-screen item object: free
 * its embedded text buffer at +64 (DEFAULT_TOP_TEXT), then run the shared item-object
 * base teardown. NOTE (same execution): byte-identical to
 * user_store_concept_art_top_slot_00; user_default_top_screen_slot_01 runs the same
 * teardown plus a trailing effect_free(item). */
s32 user_default_top_screen_slot_00(s32 item) {
    M2C_UNK text_free(s32);
    text_free(item + DEFAULT_TOP_TEXT);
    item_object_base_cleanup(item);
    return item;
}

/* Turn a freshly allocated effect into the customize-army item-23 screen: run the
 * shared item-object base init, install the slot-table vtable and the activation
 * callback, clear the cached menu/bookkeeping fields, construct the three preview
 * user-list entries and cache the item node chain.
 * NOTE (same execution): func_020b5660 runs the same base-init / vtable /
 * zero-fields / preview-array / node-chain / callback skeleton with a different
 * class, vtable, callback and field set; objectives_menu_node_init and
 * user_pause_menu_node_init share the outer shape, but none is a byte-identical
 * twin of this function. */
void *init_item_screen(void *screen) {
    s32 menu_create_item_node_chain(s32);
    M2C_UNK cxx_construct_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    extern M2C_UNK g_item_screen_slots_vtable;
    extern M2C_UNK customize_army_item_activation_handler;
    extern M2C_UNK user_list_entry_init;
    extern M2C_UNK user_list_entry_destroy;
    item_object_base_init(screen, ITEM_SCREEN_ITEM_CLASS, 1);
    M2C_FIELD(screen, M2C_UNK **, ITEM_SCREEN_VTABLE) = &g_item_screen_slots_vtable;
    M2C_FIELD(screen, s32 *, ARMY_SCREEN_TEXT_HANDLE) = 0;
    M2C_FIELD(screen, s32 *, ARMY_SCREEN_BLUEPRINT_ENTRY) = 0;
    M2C_FIELD(screen, s32 *, ITEM_SCREEN_ICON_AREA) = 0;
    M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) = 0;
    M2C_FIELD(screen, s32 *, ARMY_SCREEN_PREVIEW_LIST) = 0;
    M2C_FIELD(screen, s32 *, ITEM_SCREEN_NODE_CHAIN) = 0;
    M2C_FIELD(screen, s32 *, 84) = 0;
    M2C_FIELD(screen, s32 *, 88) = 0;
    M2C_FIELD(screen, s32 *, 92) = 0;
    M2C_FIELD(screen, s32 *, 96) = 0;
    M2C_FIELD(screen, s32 *, 104) = 0;
    M2C_FIELD(screen, s32 *, 108) = 0;
    cxx_construct_array(screen + ITEM_SCREEN_PREVIEW_ARRAY, ITEM_SCREEN_PREVIEW_COUNT, ITEM_SCREEN_PREVIEW_SIZE, &user_list_entry_init, &user_list_entry_destroy);
    M2C_FIELD(screen, s8 *, ITEM_SCREEN_FLAG_BYTE) = 0;
    M2C_FIELD(screen, s32 *, ARMY_SCREEN_TEXT_HANDLE) = 0;
    M2C_FIELD(screen, s32 *, ITEM_SCREEN_NODE_CHAIN) = menu_create_item_node_chain(0);
    M2C_FIELD(screen, M2C_UNK **, ITEM_SCREEN_CALLBACK) = &customize_army_item_activation_handler;
    return screen;
}

#pragma thumb on
/* Slot 06 (Init) of the customize-army host-lobby item screen: build a temporary
 * TextBuffer from the "UI\FE\HostLobby.bin" path, install it on the item object as
 * its deferred text effect, then release the temporary.
 * NOTE (same execution): byte-identical to user_default_top_screen_slot_06 and the
 * other *_slot_06 text installers; only the .bin path global differs. */
void user_host_lobby_slot_06(M2C_UNK item) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free();
    extern M2C_UNK g_host_lobby_text_path;
    M2C_UNK text[3];

    text_load_from_string(text, &g_host_lobby_text_path);
    item_object_install_text(item, text);
    text_free(text);
}

/* Deleting destructor (vtable slot 0) of the customize-army host-lobby item screen:
 * reinstall the item-screen vtable, release the cached menu entries, deep-free the
 * army list, destroy the three embedded user-list preview rows and reset the shared
 * item-screen base. NOTE (same execution): item_screen_destroy runs this exact
 * teardown plus a trailing effect_free(self). */
void *user_host_lobby_slot_00(void *screen) {
    void customize_army_screen_release_menu_entries(void *);
    M2C_UNK user_list_clear_deep();
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_item_screen_slots_vtable;
    extern M2C_UNK user_list_entry_destroy;
    M2C_FIELD(screen, M2C_UNK **, ITEM_SCREEN_VTABLE) = &g_item_screen_slots_vtable;
    customize_army_screen_release_menu_entries(screen);
    if (M2C_FIELD(screen, s32 *, HOST_LOBBY_ARMY_LIST) != 0) {
        user_list_clear_deep();
    }
    cxx_destroy_array(screen + ITEM_SCREEN_PREVIEW_ARRAY, ITEM_SCREEN_PREVIEW_COUNT, ITEM_SCREEN_PREVIEW_SIZE, &user_list_entry_destroy);
    item_screen_base_cleanup(screen);
    return screen;
}

/* Deleting destructor (vtable slot 1) of the customize-army host-lobby item screen:
 * reinstall the item-screen vtable, release the cached menu entries, deep-free the
 * army list, destroy the three embedded user-list preview rows, reset the shared
 * item-screen base and return the effect block to the arena.
 * NOTE (same execution): user_host_lobby_slot_00 runs this exact teardown without
 * the trailing effect_free. */
void *item_screen_destroy(void *self) {
    void customize_army_screen_release_menu_entries(void *);
    M2C_UNK user_list_clear_deep();
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_item_screen_slots_vtable;
    extern M2C_UNK user_list_entry_destroy;
    M2C_FIELD(self, M2C_UNK **, ITEM_SCREEN_VTABLE) = &g_item_screen_slots_vtable;
    customize_army_screen_release_menu_entries(self);
    if (M2C_FIELD(self, s32 *, HOST_LOBBY_ARMY_LIST) != 0) {
        user_list_clear_deep();
    }
    cxx_destroy_array(self + ITEM_SCREEN_PREVIEW_ARRAY, ITEM_SCREEN_PREVIEW_COUNT, ITEM_SCREEN_PREVIEW_SIZE, &user_list_entry_destroy);
    item_screen_base_cleanup(self);
    effect_free(self);
    return self;
}

#pragma cplusplus on
/* Get or create the item-23 screen singleton, attach it to parent, then walk
 * up to four levels of m3() children of both trees emitting comparisons.
 * camera_options_screen_create and get_or_create_item19_screen have the same execution shape
 * with a different screen class. */
extern "C" void *get_or_create_item_screen(s32 value, void *parent) {
    void *effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *init_item_screen(void *);
    void *get_item_object(M2C_UNK);
    void customize_army_screen_init_menu_entries(void *);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern M2C_UNK g_customize_army_text_data;
    void *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = get_item_object(23);
    if (!screen) {
        screen = effect_alloc(264, &g_customize_army_text_data, 84);
        if (screen) screen = init_item_screen(screen);
    } else {
        M2C_FIELD(screen, s32 *, 80) = menu_create_item_node_chain(0);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, 16) == 0, 0);
    if (((VtblB93D0 *)screen)->m3()) {
        if (parent) {
            src_child = ((VtblB93D0 *)parent)->m3();
            child = ((VtblB93D0 *)screen)->m3();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, 16) == 0, 0);
            if (((VtblB93D0 *)child)->m3()) {
                if (src_child) {
                    src_grandchild = ((VtblB93D0 *)src_child)->m3();
                    grandchild = ((VtblB93D0 *)child)->m3();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, 16) == 0, 0);
                    if (((VtblB93D0 *)grandchild)->m3()) {
                        if (src_grandchild) {
                            src_leaf = ((VtblB93D0 *)src_grandchild)->m3();
                            leaf = ((VtblB93D0 *)grandchild)->m3();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                            if (((VtblB93D0 *)leaf)->m3()) {
                                if (src_leaf) {
                                    leaf_child = ((VtblB93D0 *)leaf)->m3();
                                    menu_tree_link_tail(leaf_child, ((VtblB93D0 *)src_leaf)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblB93D0 *)leaf)->m3(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((VtblB93D0 *)grandchild)->m3();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                            if (((VtblB93D0 *)leaf)->m3()) {
                                menu_tree_link_tail(((VtblB93D0 *)leaf)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((VtblB93D0 *)child)->m3();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, 16) == 0, 0);
                    if (((VtblB93D0 *)grandchild)->m3()) {
                        leaf = ((VtblB93D0 *)grandchild)->m3();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                        if (((VtblB93D0 *)leaf)->m3()) {
                            menu_tree_link_tail(((VtblB93D0 *)leaf)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((VtblB93D0 *)screen)->m3();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, 16) == 0, 0);
            if (((VtblB93D0 *)child)->m3()) {
                grandchild = ((VtblB93D0 *)child)->m3();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, 16) == 0, 0);
                if (((VtblB93D0 *)grandchild)->m3()) {
                    leaf = ((VtblB93D0 *)grandchild)->m3();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                    if (((VtblB93D0 *)leaf)->m3()) {
                        menu_tree_link_tail(((VtblB93D0 *)leaf)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    M2C_FIELD(screen, s32 *, 76) = value;
    customize_army_screen_init_menu_entries(screen);
    return screen;
}
#pragma cplusplus off

void customize_army_screen_release_menu_entries(void *screen) {
    M2C_UNK ref_handle_mark_release(void *);
    /* Mark each non-null cached handle of the customize-army screen for release and
     * clear its slot. Same execution as user_join_wifi_game_release_menu_entries,
     * which frees the same four handles in a different order. */
    if (M2C_FIELD(screen, s32 *, ARMY_SCREEN_TEXT_HANDLE) != 0) {
        ref_handle_mark_release(screen + ARMY_SCREEN_TEXT_HANDLE);
        M2C_FIELD(screen, s32 *, ARMY_SCREEN_TEXT_HANDLE) = 0;
    }
    if (M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) != 0) {
        ref_handle_mark_release(screen + ARMY_SCREEN_CONFIRM_ENTRY);
        M2C_FIELD(screen, s32 *, ARMY_SCREEN_CONFIRM_ENTRY) = 0;
    }
    if (M2C_FIELD(screen, s32 *, ITEM_SCREEN_ICON_AREA) != 0) {
        ref_handle_mark_release(screen + ITEM_SCREEN_ICON_AREA);
        M2C_FIELD(screen, s32 *, ITEM_SCREEN_ICON_AREA) = 0;
    }
    if (M2C_FIELD(screen, s32 *, ARMY_SCREEN_BLUEPRINT_ENTRY) != 0) {
        ref_handle_mark_release(screen + ARMY_SCREEN_BLUEPRINT_ENTRY);
        M2C_FIELD(screen, s32 *, ARMY_SCREEN_BLUEPRINT_ENTRY) = 0;
    }
}

s32 customize_army_item_activation_handler(void *event, M2C_UNK screen) {
    M2C_UNK customize_army_item_confirm_dialog(M2C_UNK);
    M2C_UNK customize_army_apply_selection(M2C_UNK);
    s32 handled;
    s32 confirmRequested;
    s32 flagsClear;
    s32 flagsABClear;
    s32 flagAClear;
    u8 flagBRead;

    /* Dispatches a kind-0 item-object menu event on the customize-army screen:
     * with the flag fields clear, command 2 opens the confirmation dialog and
     * command 1 applies the highlighted item.  NOTE (same execution): the
     * kind/flag/command prefix is shared with user_profile_select_item_event_handler
     * and the other activation callbacks; this one's commands and helpers differ. */
    handled = 0;
    if (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET) == ITEM_EVT_KIND) {
        confirmRequested = 0;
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
        if ((flagsClear != 0) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == CUSTOMIZE_ARMY_ITEM_EVT_CONFIRM)) {
            confirmRequested = 1;
        }
        if (confirmRequested != 0) {
            customize_army_item_confirm_dialog(screen);
            handled = 1;
        } else if (flagAClear != 0) {
            flagBRead = M2C_FIELD(event, u8 *, ITEM_EVT_FLAG_B);
            if ((flagBRead == 0) && ((flagBRead != 0) || (M2C_FIELD(event, u16 *, ITEM_EVT_FLAG_C) == 0)) && (M2C_FIELD(event, s32 *, ITEM_EVT_CMD) == CUSTOMIZE_ARMY_ITEM_EVT_APPLY)) {
                customize_army_apply_selection(screen);
                handled = 1;
            }
        }
    }
    return handled;
}
