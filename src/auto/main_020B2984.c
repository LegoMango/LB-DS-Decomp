/* 14 functions from 0x020B2984 to 0x020B38D0 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 data[152];
} Group152;
struct FlagBit {
    u8 b0 : 1;
};
#pragma cplusplus on
/* Menu-node interface used by the campaign result chain.  Its vtable slot 3
 * (`next`) has the same execution as VtblD1744::m3 and VtblAFC94::m3 in the
 * other menu screens: it simply returns the next child node. */
struct Func020b2fd0Node {
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual Func020b2fd0Node *next();
};
class UnitVirtual {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual void method3();
    virtual void method4();
    virtual void method5();
    virtual void method6();
    virtual void method7();
    virtual int method8();
    virtual int method9();
};
class UnitVirtual2 {
public:
    virtual int m0();
    virtual int m1();
    virtual int m2();
};
#pragma cplusplus off

#pragma thumb on
/* Construct the user-campaign result screen (item object 7) for `screen`: install
 * its vtable and info widget, seed the item/row/lerp/flag fields, clear the 3x9
 * unit grid, and bind the per-item activation callback.
 * NOTE (same execution): the inline grid clear is duplicated by
 * user_campaign_result_rebuild_unit_grid; item_object_base_init, lerp_object_init
 * and item_info_widget_attach are shared verbatim with other object constructors. */
void *user_campaign_result_init(void *screen) {
    M2C_UNK lerp_object_init(void *);
    s32 item_info_widget_attach(s32, s32, s32, s32);
    M2C_UNK item_object_base_init(void *, s32, s32);
    extern M2C_UNK g_user_campaign_result_vtable;
    extern M2C_UNK user_campaign_result_node_action;
    s32 level;
    u32 unit;
    void *levelGroup;
    void *cell;

    item_object_base_init(screen, 7, 1);
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_campaign_result_vtable;
    M2C_FIELD(screen, s32 *, USER_RESULT_WIDGET) = 0;
    M2C_FIELD(screen, u8 *, USER_RESULT_ITEM_SENTINEL) = 255;
    M2C_FIELD(screen, s32 *, USER_RESULT_ROW_HANDLE) = 0;
    M2C_FIELD(screen, s8 *, USER_RESULT_FLAG_A) = 0;
    M2C_FIELD(screen, s8 *, USER_RESULT_FLAG_B) = 0;
    M2C_FIELD(screen, s8 *, USER_RESULT_FLAG_C) = 1;
    lerp_object_init(screen + USER_RESULT_LERP);
    M2C_FIELD(screen, s32 *, USER_RESULT_GRID_WORD) = 0;
    M2C_FIELD(screen, s32 *, USER_RESULT_WIDGET) = item_info_widget_attach(0, 0, 0, 0);
    levelGroup = screen;
    level = 0;
    do {
        M2C_FIELD(levelGroup, s32 *, USER_RESULT_LEVEL_PICK) = 0;
        M2C_FIELD(levelGroup, s32 *, USER_RESULT_LEVEL_WIDGET) = 0;
        unit = 0;
        cell = levelGroup;
        do {
            M2C_FIELD(cell, s32 *, USER_RESULT_CELL_D) = 0;
            M2C_FIELD(cell, s32 *, USER_RESULT_CELL_A) = 0;
            M2C_FIELD(cell, s32 *, USER_RESULT_CELL_B) = 0;
            M2C_FIELD(cell, s32 *, USER_RESULT_CELL_C) = 0;
            unit++;
            cell += USER_RESULT_CELL_STRIDE;
        } while (unit < USER_RESULT_UNITS_PER_LEVEL);
        level++;
        levelGroup += USER_RESULT_LEVEL_STRIDE;
    } while (level < USER_RESULT_LEVEL_COUNT);
    M2C_FIELD(screen, M2C_UNK **, USER_RESULT_ACTIVATE_CB) = &user_campaign_result_node_action;
    return screen;
}
/* Campaign-setup item object slot 6: load the "UI/FE/CampaignSetup.bin" path
 * string into a temporary TextBuffer, install it as the item's text and free the
 * buffer. NOTE (same execution): user_profile_select_slot_06,
 * user_cheat_keyboard_screen_slot_06 and user_score_screen_slot_06 run the same
 * load/install/free slot, differing only in the text path they load. */
void user_campaign_setup_slot_06(M2C_UNK screen) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_campaign_setup_text_path;
    M2C_UNK titleText[3];

    text_load_from_string(titleText, &g_campaign_setup_text_path);
    item_object_install_text(screen, titleText);
    text_free(titleText);
}

#pragma thumb on
/* Destructor (slot 00) of the user-campaign result screen: reinstall its vtable,
 * clear the embedded 3x9 unit grid, run the shared item-object teardown and return
 * the screen. NOTE (same execution): user_campaign_setup_slot_01 is the same
 * sequence with an extra effect_free; user_join_wifi_game_slot_01 and
 * credits_item_view_destroy_and_free are the slot-01 destructors of other screens. */
void *user_campaign_setup_slot_00(void *screen) {
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_campaign_result_vtable;

    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_campaign_result_vtable;
    mem_fill_bytes(screen + USER_RESULT_LEVEL_WIDGET, 0, USER_RESULT_LEVEL_COUNT * USER_RESULT_LEVEL_STRIDE);
    item_object_base_cleanup(screen);
    return screen;
}

#pragma thumb on
/* Destructor (slot 01) of the user-campaign result screen: reinstall its vtable,
 * clear the embedded 3x9 unit grid, run the shared item-object teardown and free
 * the effect. NOTE (same execution): user_campaign_setup_slot_00 is the same
 * sequence without effect_free; user_join_wifi_game_slot_01 and credits_item_view_destroy_and_free
 * are the slot-01 destructors of other screens with extra screen-specific cleanup. */
void *user_campaign_setup_slot_01(void *screen) {
    M2C_UNK effect_free(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_user_campaign_result_vtable;

    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_campaign_result_vtable;
    mem_fill_bytes(screen + USER_RESULT_LEVEL_WIDGET, 0, USER_RESULT_LEVEL_COUNT * USER_RESULT_LEVEL_STRIDE);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma thumb on
void func_020b2a7c(void *arg0, u8 arg1) {
    void *find_item_by_level_and_rank(void *, u8, int);
    int is_item_selectable(void *);
    int set_widget_text_id(void *, void *);
    u8 *p = arg0, *row, *unit;
    volatile u8 *w;
    int i, j, j2, j3;
    int active;
    u8 *group;
    u8 *w2, *w3;
    s8 ch;
    u32 b;
    p[537] = 0;
    if (p[64] != arg1) {
        /* The low-bit test has the same behavior as the signed shift form. */
        b = ((struct { unsigned char flag : 1; } *)*(u8 **)(*(u8 **)(p + (arg1 - 1) * 152 + 72) + 4))->flag;
        if (b)
            return;
        p[64] = arg1;
        ch = *(s8 *)(*(u8 **)(p + 692) + 8);
        if (ch > 'K')
            goto high;
        if (ch < 'I')
            goto low;
        if (ch == 'I')
            goto aiw;
        switch (ch) {
        case 'K':
            goto kpe;
        default:
            goto def;
        }
    low:
        if (ch > 'E')
            goto def;
        if (ch < 'A')
            goto def;
        if (ch == 'A')
            goto aiw;
        switch (ch) {
        case 'E':
            goto kpe;
        default:
            goto def;
        }
    high:
        if (ch > 'P')
            goto high2;
        switch (ch) {
        case 'P':
            goto kpe;
        default:
            goto def;
        }
    high2:
        switch (ch) {
        case 'W':
            goto aiw;
        default:
            goto def;
        }
    kpe:
        switch (p[64]) {
        case 1: {
            u8 *w = *(u8 **)(p + 68);
            *(u16 *)(*(u8 **)(w + 4) + 24) = 1029;
            w = *(u8 **)(w + 4);
            if (w)
                *w |= 4;
        } break;
        case 2: {
            u8 *w = *(u8 **)(p + 68);
            *(u16 *)(*(u8 **)(w + 4) + 24) = 1030;
            w = *(u8 **)(w + 4);
            if (w)
                *w |= 4;
        } break;
        case 3: {
            u8 *w = *(u8 **)(p + 68);
            *(u16 *)(*(u8 **)(w + 4) + 24) = 1031;
            w = *(u8 **)(w + 4);
            if (w)
                *w |= 4;
        } break;
        }
        goto done;
    aiw:
        switch (p[64]) {
        case 1: {
            u8 *w = *(u8 **)(p + 68);
            *(u16 *)(*(u8 **)(w + 4) + 24) = 1032;
            w = *(u8 **)(w + 4);
            if (w)
                *w |= 4;
        } break;
        case 2: {
            u8 *w = *(u8 **)(p + 68);
            *(u16 *)(*(u8 **)(w + 4) + 24) = 1033;
            w = *(u8 **)(w + 4);
            if (w)
                *w |= 4;
        } break;
        case 3: {
            u8 *w = *(u8 **)(p + 68);
            *(u16 *)(*(u8 **)(w + 4) + 24) = 1034;
            w = *(u8 **)(w + 4);
            if (w)
                *w |= 4;
        } break;
        }
        goto done;
    def:
    done:
        i = 0;
        group = p;
        do {
            unit = find_item_by_level_and_rank(*(void **)(p + 692), (u8)(i + 1), 1);
            active = unit && is_item_selectable(unit);
            w = *(u8 **)(*(u8 **)(group + 72) + 4);
            if (active)
                *w &= ~2;
            else
                *w |= 2;
            if (i == p[64] - 1) {
                (*(u8 **)(group + 72))[144] = 1;
                for (j = 0, w = p; j < 9; j++, w += 4)
                    **(u8 **)(*(u8 **)(w + 580) + 4) |= 2;
                for (j2 = 0, w2 = p; j2 < 9; j2++, w2 += 4)
                    **(u8 **)(*(u8 **)(w2 + 616) + 4) |= 2;
                for (j3 = 0, w3 = p; j3 < 9; j3++, w3 += 4)
                    **(u8 **)(*(u8 **)(w3 + 652) + 4) |= 2;
                row = group;
                for (j = 0; j < 9; j++, row += 16) {
                    unit = *(u8 **)(row + 92);
                    if (!unit)
                        continue;
                    if (j == *(int *)(group + 76)) {
                        set_widget_text_id(*(void **)(p + 688), *(void **)(unit + 244));
                        p[536] = 0;
                        {
                            u8 *w = *(u8 **)(row + 88);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1042;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        }
                        **(u8 **)(*(u8 **)(row + 88) + 4) &= ~2;
                    } else if (is_item_selectable(unit)) {
                        {
                            u8 *w = *(u8 **)(row + 88);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1041;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        }
                        **(u8 **)(*(u8 **)(row + 88) + 4) &= ~2;
                    }
#pragma cplusplus on
                    if (((UnitVirtual2 *)unit)->m2()) {
#pragma cplusplus off
                        **(u8 **)(*(u8 **)(row + 80) + 4) &= ~1;
                        if (*(s8 *)(*(u8 **)(p + 692) + 8) == 'K' || *(s8 *)(*(u8 **)(p + 692) + 8) == 'P' ||
                            *(s8 *)(*(u8 **)(p + 692) + 8) == 'E') {
                            u8 *w = *(u8 **)(row + 84);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1038;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        } else {
                            u8 *w = *(u8 **)(row + 84);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1039;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        }
                        **(u8 **)(*(u8 **)(row + 84) + 4) &= ~2;
                    } else if (is_item_selectable(unit)) {
                        **(u8 **)(*(u8 **)(row + 80) + 4) &= ~1;
                        {
                            u8 *w = *(u8 **)(row + 84);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1040;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        }
                        **(u8 **)(*(u8 **)(row + 84) + 4) &= ~2;
                    } else {
                        w = *(u8 **)(*(u8 **)(row + 80) + 4);
                        *w = (*w & ~1) | 1;
                        if (*(s8 *)(*(u8 **)(p + 692) + 8) == 'K' || *(s8 *)(*(u8 **)(p + 692) + 8) == 'P' ||
                            *(s8 *)(*(u8 **)(p + 692) + 8) == 'E') {
                            u8 *w = *(u8 **)(row + 84);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1039;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        } else {
                            u8 *w = *(u8 **)(row + 84);
                            *(u16 *)(*(u8 **)(w + 4) + 24) = 1038;
                            w = *(u8 **)(w + 4);
                            if (w)
                                *w |= 4;
                        }
                        **(u8 **)(*(u8 **)(row + 84) + 4) &= ~2;
                    }
                    **(u8 **)(*(u8 **)(row + 80) + 4) &= ~2;
                }
            } else
                (*(u8 **)(group + 72))[144] = 0;
            group += 152;
            i++;
        } while (i < 3);
    }
}
/* Resolve a picked campaign-setup unit item (id 391..399, CAMP_ITEM_UNIT_1..9)
 * to its slot in the screen's 3x9 unit grid: store the slot index, show the
 * unit's name, sync the menu-tree highlight and refresh flags, and label the
 * slot as selected (CAMP_UNIT_TEXT_SELECTED) while branding the remaining
 * slots available (CAMP_UNIT_TEXT_AVAILABLE).  No other function has the same
 * execution: func_020b2a7c and campaign_setup_item_activate only share the
 * set_widget_text_id / menu_tree_set_selected_child calls. */
void campaign_setup_select_unit_slot(void *screen, s32 menuItem) {
    M2C_UNK set_widget_text_id(void *, void *);
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    void *itemInfo;
    u16 itemId;
    s32 unitIndex;
    void *unitElem;
    u8 *flags;

    itemInfo = *(void **)(menuItem + 4);
    if (itemInfo != NULL) {
        itemId = *(u16 *)((u8 *)itemInfo + 2);
    } else {
        itemId = USER_TAB_INVALID_ITEM_ID;
    }
    if (itemId == USER_TAB_INVALID_ITEM_ID) {
        return;
    }
    switch (itemId - CAMP_ITEM_UNIT_1) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        unitIndex = 0;
        do {
            if (M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152 + unitIndex * 16, void **, -72) ==
                M2C_FIELD(screen + (itemId - CAMP_ITEM_UNIT_1) * 4, void **, 580)) {
                M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152, s32 *, -76) = unitIndex;
                set_widget_text_id(M2C_FIELD(screen, void **, 688),
                              M2C_FIELD(M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152 +
                                                      M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152, s32 *, -76) * 16,
                                                  void **, -60),
                                        void **, 244));
                flags = M2C_FIELD(M2C_FIELD(screen, void **, 688), u8 **, 4);
                if (flags != NULL) {
                    *flags |= 4;
                }
                menu_tree_set_selected_child(
                    screen,
                    M2C_FIELD(M2C_FIELD(M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152 + unitIndex * 16, void **, -72), void **, 4), u8 *, 1));
                M2C_FIELD(screen, u8 *, 537) = 1;
                unitElem = M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152 + unitIndex * 16, void **, -64);
                M2C_FIELD(M2C_FIELD(unitElem, void **, 4), u16 *, 24) = CAMP_UNIT_TEXT_SELECTED;
                flags = M2C_FIELD(unitElem, u8 **, 4);
                if (flags != NULL) {
                    *flags |= 4;
                }
                M2C_FIELD(screen, u8 *, 536) = 0;
            } else if (M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152 + unitIndex * 16, s32 *, -60) != 0) {
                unitElem = M2C_FIELD(screen + M2C_FIELD(screen, u8 *, 64) * 152 + unitIndex * 16, void **, -64);
                M2C_FIELD(M2C_FIELD(unitElem, void **, 4), u16 *, 24) = CAMP_UNIT_TEXT_AVAILABLE;
                flags = M2C_FIELD(unitElem, u8 **, 4);
                if (flags != NULL) {
                    *flags |= 4;
                }
            }
            unitIndex++;
        } while (unitIndex < 9);
        return;
    default:
        M2C_FIELD(screen, u8 *, 537) = 0;
        return;
    }
}

/* Zeroes the campaign-result screen's 3x9 unit grid: each level's pick word and
 * the four state words of each cell, then USER_RESULT_FLAG_B.
 * NOTE (same execution): this is the grid clear inlined in user_campaign_result_init
 * and invoked again by user_campaign_result_rebuild_unit_grid; no byte-identical
 * whole-function twin exists. */
void user_campaign_result_clear_unit_grid(void *screen) {
    s32 level;
    u32 unit;
    void *levelGroup;
    void *cell;

    level = 0;
    levelGroup = screen;
    do {
        M2C_FIELD(levelGroup, s32 *, USER_RESULT_LEVEL_PICK) = 0;
        unit = 0;
        cell = levelGroup;
    next_cell:
        M2C_FIELD(cell, s32 *, USER_RESULT_CELL_D) = 0;
        M2C_FIELD(cell, s32 *, USER_RESULT_CELL_A) = 0;
        M2C_FIELD(cell, s32 *, USER_RESULT_CELL_B) = 0;
        M2C_FIELD(cell, s32 *, USER_RESULT_CELL_C) = 0;
        unit += 1;
        cell += USER_RESULT_CELL_STRIDE;
        if (unit < USER_RESULT_UNITS_PER_LEVEL) {
            goto next_cell;
        }
        level += 1;
        levelGroup += USER_RESULT_LEVEL_STRIDE;
    } while (level < USER_RESULT_LEVEL_COUNT);
    M2C_FIELD(screen, s8 *, USER_RESULT_FLAG_B) = 0;
}

#pragma cplusplus on
/* Get or create the user-campaign result object for a group, store the group
 * index, level and best rank on it, then refresh the three-level menu node
 * chain against the parent chain.  Note: this walk has the same execution as
 * item_info_widget_attach's (identical calls/offsets, different object type), and
 * menu_tree_link_tail is execution-equivalent to menu_tree_link_reverse. */
extern "C" void *user_campaign_set_group_result(s32 groupIndex, void *level, void *bestRank, void *parentNode) {
    void *get_item_object(s32);
    void *effect_alloc(s32, void *, void *);
    void *user_campaign_result_init(void *);
    void *gfx_list_init(void *, void *, s32, s32);
    void *list_populate_from_global(void *);
    void *ptr_array_slot_00(void *);
    s32 item_info_widget_attach(s32, s32, s32, s32);
    s32 user_campaign_result_rebuild_unit_grid(s32);
    void menu_tree_compare(void *, void *, s32, s32);
    void menu_tree_link_tail(void *, void *, s32);
    extern void *gCampaignObjectDb;
    void *input1, *input2, *input3, *node1, *node2, *node3, *node4, *result;
    u32 listNew[9], listExisting[9];

    result = get_item_object(7);
    if (!result) {
        result = effect_alloc(696, &gCampaignObjectDb, (void *)313);
        if (result)
            result = user_campaign_result_init(result);
        {
            gfx_list_init(listNew, &gCampaignObjectDb, 316, 1);
            list_populate_from_global(listNew);
            M2C_FIELD(result, void **, 692) = ((void **)listNew[1])[groupIndex];
            M2C_FIELD(result, void **, 528) = level;
            M2C_FIELD(result, void **, 532) = bestRank;
            ptr_array_slot_00(listNew);
        }
    } else {
        gfx_list_init(listExisting, &gCampaignObjectDb, 329, 1);
        list_populate_from_global(listExisting);
        M2C_FIELD(result, void **, 692) = ((void **)listExisting[1])[groupIndex];
        M2C_FIELD(result, void **, 528) = level;
        M2C_FIELD(result, void **, 532) = bestRank;
        M2C_FIELD(result, u8 *, 64) = 255;
        M2C_FIELD(result, s32 *, 60) = item_info_widget_attach(0, 0, 0, 0);
        user_campaign_result_rebuild_unit_grid((s32)result);
        ptr_array_slot_00(listExisting);
    }
    menu_tree_compare(parentNode, result, M2C_FIELD(result, u8 *, 16) == 0, 0);
    if (((Func020b2fd0Node *)result)->next()) {
        if (parentNode) {
            input1 = ((Func020b2fd0Node *)parentNode)->next();
            node1 = ((Func020b2fd0Node *)result)->next();
            menu_tree_compare(input1, node1, M2C_FIELD(node1, u8 *, 16) == 0, 0);
            if (((Func020b2fd0Node *)node1)->next()) {
                if (input1) {
                    input2 = ((Func020b2fd0Node *)input1)->next();
                    node2 = ((Func020b2fd0Node *)node1)->next();
                    menu_tree_compare(input2, node2, M2C_FIELD(node2, u8 *, 16) == 0, 0);
                    if (((Func020b2fd0Node *)node2)->next()) {
                        if (input2) {
                            input3 = ((Func020b2fd0Node *)input2)->next();
                            node3 = ((Func020b2fd0Node *)node2)->next();
                            menu_tree_compare(input3, node3, M2C_FIELD(node3, u8 *, 16) == 0, 0);
                            if (((Func020b2fd0Node *)node3)->next()) {
                                if (input3) {
                                    node4 = ((Func020b2fd0Node *)node3)->next();
                                    menu_tree_link_tail(node4, ((Func020b2fd0Node *)input3)->next(), 0);
                                } else {
                                    menu_tree_link_tail(((Func020b2fd0Node *)node3)->next(), 0, 0);
                                }
                            }
                        } else {
                            node3 = ((Func020b2fd0Node *)node2)->next();
                            menu_tree_compare(0, node3, M2C_FIELD(node3, u8 *, 16) == 0, 0);
                            if (((Func020b2fd0Node *)node3)->next()) {
                                menu_tree_link_tail(((Func020b2fd0Node *)node3)->next(), 0, 0);
                            }
                        }
                    }
                } else {
                    node2 = ((Func020b2fd0Node *)node1)->next();
                    menu_tree_compare(0, node2, M2C_FIELD(node2, u8 *, 16) == 0, 0);
                    if (((Func020b2fd0Node *)node2)->next()) {
                        node3 = ((Func020b2fd0Node *)node2)->next();
                        menu_tree_compare(0, node3, M2C_FIELD(node3, u8 *, 16) == 0, 0);
                        if (((Func020b2fd0Node *)node3)->next()) {
                            menu_tree_link_tail(((Func020b2fd0Node *)node3)->next(), 0, 0);
                        }
                    }
                }
            }
        } else {
            node1 = ((Func020b2fd0Node *)result)->next();
            menu_tree_compare(0, node1, M2C_FIELD(node1, u8 *, 16) == 0, 0);
            if (((Func020b2fd0Node *)node1)->next()) {
                node2 = ((Func020b2fd0Node *)node1)->next();
                menu_tree_compare(0, node2, M2C_FIELD(node2, u8 *, 16) == 0, 0);
                if (((Func020b2fd0Node *)node2)->next()) {
                    node3 = ((Func020b2fd0Node *)node2)->next();
                    menu_tree_compare(0, node3, M2C_FIELD(node3, u8 *, 16) == 0, 0);
                    if (((Func020b2fd0Node *)node3)->next()) {
                        menu_tree_link_tail(((Func020b2fd0Node *)node3)->next(), 0, 0);
                    }
                }
            }
        }
    }
    return result;
}
#pragma cplusplus off
/* Runs the campaign-result node action at +24 -- 2 applies/equips the selected
 * item, 1 removes it -- only while the node is ungated and its modal flags are
 * clear; returns 1 when an action ran. This gate/flag/action walk has the same
 * execution as user_stats_node_action_dispatch and the other item-node
 * dispatchers, which differ only in action ids and callees. */
s32 user_campaign_result_node_action(void *node, M2C_UNK screen) {
    M2C_UNK campaign_setup_apply_item(M2C_UNK);
    M2C_UNK campaign_setup_remove_item(M2C_UNK);
    s32 handled;
    u8 flag29;
    u8 flag29_2;

    handled = 0;
    if (M2C_FIELD(node, s32 *, USER_RESULT_NODE_GATE) == 0) {
        if (M2C_FIELD(node, u8 *, USER_RESULT_NODE_FLAG28) == 0) {
            flag29 = M2C_FIELD(node, u8 *, USER_RESULT_NODE_FLAG29);
            if ((flag29 == 0) && ((flag29 != 0) || (M2C_FIELD(node, u16 *, USER_RESULT_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, USER_RESULT_NODE_ACTION) == USER_RESULT_ACT_APPLY)) {
                campaign_setup_apply_item(screen);
                handled = 1;
            }
        }
        if (M2C_FIELD(node, u8 *, USER_RESULT_NODE_FLAG28) == 0) {
            flag29_2 = M2C_FIELD(node, u8 *, USER_RESULT_NODE_FLAG29);
            if ((flag29_2 == 0) && ((flag29_2 != 0) || (M2C_FIELD(node, u16 *, USER_RESULT_NODE_FLAG30) == 0)) && (M2C_FIELD(node, s32 *, USER_RESULT_NODE_ACTION) == USER_RESULT_ACT_REMOVE)) {
                campaign_setup_remove_item(screen);
                handled = 1;
            }
        }
    }
    return handled;
}

#pragma cplusplus on
/* Rebuilds the user-campaign result screen's 3x9 unit grid from the campaign
 * item list at +692: clears every cell, places each unit item at its level
 * (vtable method8) and rank (method9) position, marks selectable/selected
 * flags, then refreshes the widget rows and the menu-tree highlight. The grid
 * clear duplicates the inline loop in user_campaign_result_init. NOTE (same
 * execution): no byte-for-byte twin of this routine is known. */
extern "C" s32 user_campaign_result_rebuild_unit_grid(s32 screen) {
    void user_campaign_result_clear_unit_grid(void *);
    void *gfx_list_init(void *, void *, s32, s32);
    void *build_item_group_list(void *, void *);
    void *campaign_setup_fill_layers(void *);
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    void *ptr_array_slot_00(void *);
    s32 is_item_selectable(void *);
    extern void *gCampaignObjectDb;
    typedef s32 (*VCall)(void *);
    M2C_UNK itemList[9];
    s32 i;
    u32 levelSlot;
    s32 unitIndex;
    void *flags, *item, *group;

    user_campaign_result_clear_unit_grid((void *)screen);
    gfx_list_init(itemList, &gCampaignObjectDb, 384, 1);
    build_item_group_list(*(void **)(screen + 692), itemList);
    i = 0;
    if (M2C_FIELD(itemList, s32 *, 8) > 0) {
        do {
            item = ((void **)M2C_FIELD(itemList, void **, 4))[i];
            unitIndex = (((UnitVirtual *)item)->method9() - 1) & 255;
            levelSlot = ((UnitVirtual *)item)->method8() - 1;
            group = (void *)(screen + levelSlot * 152);
            M2C_FIELD((u8 *)group + unitIndex * 16, void **, 92) = item;
            if (M2C_FIELD(item, u8 *, 348) != 0) {
                levelSlot = ((UnitVirtual *)item)->method8() - 1;
                if (levelSlot < 3) {
                    if (is_item_selectable(item) != 0) {
                        flags = M2C_FIELD((void *)(screen + levelSlot * 152), void **, 72);
                        flags = M2C_FIELD(flags, void **, 4);
                        M2C_FIELD(flags, u8 *, 0) &= ~1;
                    } else {
                        flags = M2C_FIELD((void *)(screen + levelSlot * 152), void **, 72);
                        flags = M2C_FIELD(flags, void **, 4);
                        M2C_FIELD(flags, u8 *, 0) = (M2C_FIELD(flags, u8 *, 0) & ~1) | 1;
                    }
                }
            }
            levelSlot = ((UnitVirtual *)item)->method8();
            if (M2C_FIELD((void *)screen, s32 *, 528) == levelSlot && M2C_FIELD((void *)screen, s32 *, 532) == ((UnitVirtual *)item)->method9())
                M2C_FIELD(group, s32 *, 76) = unitIndex;
            i++;
        } while (i < M2C_FIELD(itemList, s32 *, 8));
    }
    campaign_setup_fill_layers((void *)screen);
    func_020b2a7c((void *)screen, (u8)M2C_FIELD((void *)screen, s32 *, 528));
    levelSlot = M2C_FIELD((void *)screen, s32 *, 528) - 1;
    menu_tree_set_selected_child((void *)screen, M2C_FIELD(M2C_FIELD(M2C_FIELD((void *)(screen + levelSlot * 152), void **, 72), void **, 4), u8 *, 1));
    flags = M2C_FIELD((void *)screen, void **, 28);
    M2C_FIELD(flags, u8 *, 0) |= 32;
    ptr_array_slot_00(itemList);
}
#pragma cplusplus off
/* Populate the campaign-setup menu screen (slot 8) from the shared menu-item list
 * held at +28: dispatch each item by its id into the screen's action slots, install
 * a per-item activation callback by handler kind (low nibble of itemInfo->+0), then
 * finish the widget rows and notify the sound manager. Same execution as
 * user_host_lobby_slot_08, user_client_lobby_slot_08 and user_opponent_setup_slot_08
 * (identical loop/structure; only the handled ids, screen offsets and callbacks differ). */
void user_campaign_setup_slot_08(void *screen) {
    s32 get_hud_context();
    M2C_UNK hud_refresh_unit_icons();
    M2C_UNK hud_set_icon_index(s32, s32);
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK user_campaign_result_rebuild_unit_grid(s32);
    M2C_UNK ui_manager_set_active_widget(s32);
    s32 func_020b3608(void *, M2C_UNK, void *);
    extern M2C_UNK campaign_setup_item_activate;
    s32 campaign_setup_scroll_callback(void);
    int itemIndex;
    long itemOffset;
    s32 itemId;
    long handlerKind;
    void *item;
    void *itemInfo;

    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2)) {
        itemOffset = 0;
        do {
            item = M2C_FIELD((M2C_FIELD(screen, void **, 28) + itemOffset), void **, 12);
            itemInfo = M2C_FIELD(item, void **, 4);
            itemId = itemInfo ? M2C_FIELD(itemInfo, u16 *, 2) : 65535;
            if (itemId != 65535) {
                switch (itemId) {
                case 380:
                    M2C_FIELD(screen, void **, 72) = item;
                    break;
                case 381:
                    M2C_FIELD(screen, void **, 224) = item;
                    break;
                case 382:
                    M2C_FIELD(screen, void **, 376) = item;
                    break;
                case 390:
                    M2C_FIELD(screen, void **, 68) = item;
                    break;
                case 391:
                case 392:
                case 393:
                case 394:
                case 395:
                case 396:
                case 397:
                case 398:
                case 399:
                    M2C_FIELD(screen + itemId * 4 - 984, void **, 0) = item;
                    M2C_FIELD(M2C_FIELD(screen + itemId * 4 - 984, void **, 0), u8 *, 40) = 2;
                    M2C_FIELD(M2C_FIELD(screen + itemId * 4 - 984, void **, 0), u8 *, 16) = 1;
                    break;
                case 400:
                case 401:
                case 402:
                case 403:
                case 404:
                case 405:
                case 406:
                case 407:
                case 408:
                    M2C_FIELD(screen + itemId * 4 - 984, void **, 0) = item;
                    break;
                case 409:
                case 410:
                case 411:
                case 412:
                case 413:
                case 414:
                case 415:
                case 416:
                case 417:
                    M2C_FIELD(screen + itemId * 4 - 984, void **, 0) = item;
                    break;
                case 840:
                    M2C_FIELD(screen, void **, 688) = item;
                    break;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, 28) + itemOffset), void **, 12);
                itemInfo = M2C_FIELD(item, void **, 4);
                handlerKind = itemInfo ? ((u32)(*(u8 *)itemInfo << 24) >> 28) : 14;
                if (handlerKind == 1) {
                    M2C_FIELD(item, void **, 8) = &campaign_setup_item_activate;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, 28) + itemOffset), void **, 12);
                itemInfo = M2C_FIELD(item, void **, 4);
                handlerKind = itemInfo ? ((u32)(*(u8 *)itemInfo << 24) >> 28) : 14;
                if ((unsigned)handlerKind == 9) {
                    M2C_FIELD(item, u8 *, 145) = 0;
                    M2C_FIELD(M2C_FIELD((M2C_FIELD(screen, void **, 28) + itemOffset), void **, 12), u8 *, 144) = 0;
                    item = M2C_FIELD((M2C_FIELD(screen, void **, 28) + itemOffset), void **, 12);
                    M2C_FIELD(item, void **, 8) = &func_020b3608;
                }
                item = M2C_FIELD((M2C_FIELD(screen, void **, 28) + itemOffset), void **, 12);
                itemInfo = M2C_FIELD(item, void **, 4);
                handlerKind = itemInfo ? ((u32)(*(u8 *)itemInfo << 24) >> 28) : 14;
                if ((unsigned)handlerKind == 8) {
                    M2C_FIELD(item, void **, 8) = &campaign_setup_scroll_callback;
                }
            }
            itemIndex++;
            itemOffset += 4;
        } while (itemIndex < (u32)M2C_FIELD(M2C_FIELD(screen, void **, 28), u8 *, 2));
    }
    hud_set_icon_index(get_hud_context(), 0);
    get_hud_context();
    hud_refresh_unit_icons();
    user_campaign_result_rebuild_unit_grid((s32)screen);
    ui_manager_set_active_widget((s32)screen);
}

/* Same execution as the original: only the register holding the 152-byte
   group offset differs (mul r0,r1 here vs mov r2,r1; mul r2,r0 in the ROM). */
s32 func_020b3608(void *arg0, M2C_UNK arg1, void *arg2) {
    void func_020b2a7c(void *, u8);
    void campaign_setup_select_unit_slot(void *, s32);
    void *menu_tree_get_selected_child(void *);
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    s32 user_radio_button_widget_slot_02(void);
    register s32 result = 0;
    s32 temp = user_radio_button_widget_slot_02();
    u16 id;
    void *q;
    u8 *p;
    s32 kind;
    u8 *obj;
    u32 idx;

    q = M2C_FIELD(arg0, void **, 4);
    if (q != NULL) id = M2C_FIELD(q, u16 *, 2); else id = 65535;
    if (temp == 1) {
        if (id == 380) goto first;
        if (id == 381) goto first;
        if (id == 382) goto first;
    }
    goto second;
first:
    func_020b2a7c(arg2, (u8)(id - 379));
    menu_tree_set_selected_child(arg2, M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 1));
    result = 0;
second:
    if ((u32)(temp - 7) <= 1U) {
        q = M2C_FIELD(menu_tree_get_selected_child(arg2), void **, 4);
        if (q != NULL) id = M2C_FIELD(q, u16 *, 2); else id = 65535;
        if (id == 380) goto third;
        if (id == 381) goto third;
        if (id == 382) goto third;
        goto fourth;
    third:
        func_020b2a7c(arg2, (u8)(id - 379));
        result = 0;
    fourth:;
    }
    if ((u32)(temp - 5) <= 1U) {
        p = M2C_FIELD(menu_tree_get_selected_child(arg2), u8 **, 4);
        if (p != NULL) kind = (u32)(*p << 24) >> 28; else kind = 14;
        if (kind == 1) {
            idx = M2C_FIELD(arg2, u8 *, 64) - 1;
            obj = (u8 *)arg2 + idx * 152U;
            campaign_setup_select_unit_slot(arg2, M2C_FIELD(obj + M2C_FIELD(obj, s32 *, 76) * 16, s32 *, 80));
            result = 0;
        } else {
            p = M2C_FIELD(menu_tree_get_selected_child(arg2), u8 **, 4);
            if (p != NULL) kind = (u32)(*p << 24) >> 28; else kind = 14;
            if (kind == 9) {
                idx = M2C_FIELD(arg2, u8 *, 64) - 1;
                obj = (u8 *)arg2 + idx * 152U;
                campaign_setup_select_unit_slot(arg2, M2C_FIELD(obj + M2C_FIELD(obj, s32 *, 76) * 16, s32 *, 80));
                result = 0;
            }
        }
    }
    return result;
}
/* Kind-1 activation callback installed for each campaign-setup menu item by
 * user_campaign_setup_slot_08. Reads the item's id (itemInfo->+2) and, by menu
 * mode, either applies/removes an item, opens one of the three unit/slot panels,
 * clears the selection, or resolves a unit pick. The kind-9 and kind-8 callbacks
 * installed beside it (func_020b3608, campaign_setup_scroll_callback) share the call site but do
 * not have the same execution. */
s32 campaign_setup_item_activate(void *item, void *context, void *screen) {
    M2C_UNK campaign_setup_apply_item(s32);
    M2C_UNK campaign_setup_remove_item(s32);
    void *menu_tree_get_selected_child(void *);
    M2C_UNK menu_tree_set_selected_child(void *, u8);
    s32 user_button_widget_handle_input(void);
    M2C_UNK get_hud_context();
    void hud_set_effect_state_for_ui_state(s32, s32);
    s32 mode, result;
    u16 itemId;
    void *itemInfo, *selectedItem;
    result = 0;
    mode = user_button_widget_handle_input();
    itemInfo = M2C_FIELD(item, void **, 4);
    if (itemInfo)
        itemId = M2C_FIELD(itemInfo, u16 *, 2);
    else
        itemId = USER_TAB_INVALID_ITEM_ID;
    if (mode == 1) {
        switch (itemId) {
        case CAMP_ITEM_APPLY:
            campaign_setup_apply_item((s32)screen);
            result = 1;
            break;
        case CAMP_ITEM_REMOVE:
            campaign_setup_remove_item((s32)screen);
            result = 1;
            break;
        case CAMP_ITEM_PANEL_1:
        case CAMP_ITEM_PANEL_2:
        case CAMP_ITEM_PANEL_3:
            func_020b2a7c(screen, (u8)(itemId - CAMP_ITEM_PANEL_1 + 1));
            menu_tree_set_selected_child(screen, M2C_FIELD(M2C_FIELD(item, void **, 4), u8 *, 1));
            result = 1;
            break;
        case CAMP_ITEM_UNIT_1:
        case CAMP_ITEM_UNIT_2:
        case CAMP_ITEM_UNIT_3:
        case CAMP_ITEM_UNIT_4:
        case CAMP_ITEM_UNIT_5:
        case CAMP_ITEM_UNIT_6:
        case CAMP_ITEM_UNIT_7:
        case CAMP_ITEM_UNIT_8:
        case CAMP_ITEM_UNIT_9:
            if (M2C_FIELD(context, s32 *, 12) == 0 && M2C_FIELD(context, u8 *, 28) == 0 && M2C_FIELD(context, u8 *, 29) == 0 &&
                (M2C_FIELD(context, u8 *, 29) != 0 || M2C_FIELD(context, u16 *, 30) == 0) && M2C_FIELD(context, s32 *, 24) == 1) {
                result = 0;
            } else {
                if (((struct FlagBit *)itemInfo)->b0) {
                    hud_set_effect_state_for_ui_state(get_hud_context(), 14);
                } else {
                    campaign_setup_select_unit_slot(screen, (s32)item);
                }
                result = 1;
            }
            break;
        case CAMP_ITEM_CLEAR:
            hud_set_effect_state_for_ui_state(get_hud_context(), 6);
            M2C_FIELD(screen, u16 *, 34) = 255;
            result = 1;
            break;
        }
    }
    if ((u32)(mode - 5) <= 3) {
        item = menu_tree_get_selected_child(screen);
        itemInfo = M2C_FIELD(item, void **, 4);
        if (itemInfo)
            itemId = M2C_FIELD(itemInfo, u16 *, 2);
        else
            itemId = USER_TAB_INVALID_ITEM_ID;
        switch (itemId) {
        case CAMP_ITEM_PANEL_1:
        case CAMP_ITEM_PANEL_2:
        case CAMP_ITEM_PANEL_3:
            menu_tree_set_selected_child(screen,
                          M2C_FIELD(M2C_FIELD(M2C_FIELD(screen + 152 * (M2C_FIELD(screen, u8 *, 64) - 1), void **, 72), void **, 4), u8 *, 1));
            M2C_FIELD(screen, u8 *, 537) = 0;
            result = 1;
            break;
        case CAMP_ITEM_UNIT_1:
        case CAMP_ITEM_UNIT_2:
        case CAMP_ITEM_UNIT_3:
        case CAMP_ITEM_UNIT_4:
        case CAMP_ITEM_UNIT_5:
        case CAMP_ITEM_UNIT_6:
        case CAMP_ITEM_UNIT_7:
        case CAMP_ITEM_UNIT_8:
        case CAMP_ITEM_UNIT_9:
            campaign_setup_select_unit_slot(screen, (s32)item);
            result = 0;
            break;
        }
    }
    return result;
}
s32 campaign_setup_scroll_callback(void) {
    s32 scroll_widget_handle_input();
    s32 handled;

    /* Kind-8 callback installed on campaign-setup menu items: turns the scroll
       widget's input result into a 0/1 "handled" flag for the menu tree.
       NOTE (same execution): user_join_wifi_game_scroll_callback is a byte-identical
       twin of this wrapper (same callee and 0/1 return). */
    handled = 0;
    if (scroll_widget_handle_input() != 0) {
        handled = 1;
    }
    return handled;
}
