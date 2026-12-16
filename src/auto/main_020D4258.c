/* 17 functions from 0x020D4258 to 0x020D5208 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class VtblD4E74 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
extern u8 g_ui_state[128];
extern int data_0214eacc;
#pragma thumb on
#pragma thumb on
/* Rebuild the user tab's selected-unit strip after a selection change: for each
 * selected unit, fetch its icon animation, draw it with draw_tilemap_anim into the
 * next strip row, copy over the animation's byte at +15 and set the strip labels,
 * then force-highlight every widget group and mark the strip/text/icon items dirty.
 * The label-variant calculation and user_tab_set_strip_labels call have the same
 * execution as the strip loop in user_info_tab_slot_09. */
void func_020d4258(void *screen) {
    M2C_UNK draw_tilemap_anim(s32, s16, s16, s32, s32, s32, s32, s32);
    s32 get_anim_width(void *, M2C_UNK, M2C_UNK);
    s32 get_anim_height(void *, M2C_UNK, M2C_UNK);
    s32 get_anim_y(void *, M2C_UNK, s32);
    s32 get_anim_x(void *, M2C_UNK, s32);
    void *get_selected_unit(s32);
    void user_tab_set_strip_labels(void *, u16, u16);
    s32 get_unit_icon_anim_id(u16, M2C_UNK, M2C_UNK);
    void *get_widget_anim(s32, M2C_UNK);
    M2C_UNK user_list_set_enabled(void *);
    M2C_UNK user_list_set_disabled(void *);
    M2C_UNK user_list_clear_deep(void *);
    s32 s32_divmod(s32, u16);
    extern u8 g_ui_state[];
    s32 iconX;
    s32 slotHeight;
    s32 slotWidth;
    register s32 stripY;
    u32 stripX;
    void *iconAnimSaved;
    register void *unit;
    void *unitInfo;
    s32 index;
    void *stripAnim;
    s32 drawLayer;
    unsigned long drawParam;
    s32 layerSaved;
    u8 *stripItemInfo;
    u8 *widgetInfo900;
    u8 *widgetInfo76;
    u8 *widgetInfo72;
    void *selected;
    void *iconAnim;
    s32 refOffset;
    void *uiAnimState;

    user_list_clear_deep(M2C_FIELD(screen, void **, 904));
    index = 0;
    stripItemInfo = M2C_FIELD(M2C_FIELD(screen, void **, 904), u8 **, 4);
    *stripItemInfo |= 2;
    if ((s32)M2C_FIELD(screen, s32 *, USER_TAB_SELECTED_COUNT) > 0) {
        refOffset = 0;
        do {
            selected = get_selected_unit(M2C_FIELD(screen, s32 *, USER_TAB_QUERIED_POS) + refOffset);
            unit = selected;
            unitInfo = M2C_FIELD(selected, void **, USER_TAB_UNIT_INFO);
            if (unit != (s32)NULL) {
                uiAnimState = M2C_FIELD(&g_ui_state, void **, 116);
                drawLayer = M2C_FIELD(uiAnimState, s32 *, 108);
                layerSaved = drawLayer;
                stripAnim = get_widget_anim(index + 328, 0);
                iconAnim = get_widget_anim(get_unit_icon_anim_id(M2C_FIELD(M2C_FIELD(unitInfo, void **, 4), u16 *, 4), 1, 0), 0);
                iconAnimSaved = iconAnim;
                drawParam = M2C_FIELD(uiAnimState, s32 *, 200);
                stripX = get_anim_x(stripAnim, 0, 0);
                stripY = get_anim_y(stripAnim, 0, 0);
                slotWidth = get_anim_width(stripAnim, 0, 0);
                slotHeight = get_anim_height(stripAnim, 0, 0);
                iconX = get_anim_x(iconAnim, 0, drawParam);
                draw_tilemap_anim(drawLayer, (s16)stripX, (s16)stripY, slotWidth, slotHeight, drawParam, (s32)(s16)iconX,
                              (s32)(s16)get_anim_y(iconAnim, 0, drawParam));
                M2C_FIELD(stripAnim, u8 *, 15) = M2C_FIELD(iconAnim, u8 *, 15);
                user_tab_set_strip_labels(screen, index,
                              s32_divmod(7 * M2C_FIELD(unit, u16 *, USER_TAB_UNIT_ID),
                                            M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, USER_TAB_UNIT_INFO), void **, 8), u16 *, USER_TAB_INFO_COLOR)));
            }
            refOffset += 2;
            ++index;
        } while (index < M2C_FIELD(screen, s32 *, USER_TAB_SELECTED_COUNT));
    }
    M2C_FIELD(screen, s8 *, USER_TAB_STRIP_FORCE) = 1;
    user_list_set_disabled(screen + USER_TAB_STRIP_FORCE);
    user_list_set_enabled(screen + USER_TAB_GROUP3_FORCE);
    user_list_set_enabled(screen + USER_TAB_GROUP1_FORCE);
    user_list_set_enabled(screen + 708);
    user_list_set_enabled(screen + USER_TAB_GROUP2_FORCE);
    widgetInfo900 = M2C_FIELD(M2C_FIELD(screen, void **, 900), u8 **, 4);
    *widgetInfo900 |= 2;
    widgetInfo76 = M2C_FIELD(M2C_FIELD(screen, void **, 76), u8 **, 4);
    *widgetInfo76 |= 2;
    widgetInfo72 = M2C_FIELD(M2C_FIELD(screen, void **, USER_TAB_TEXT_WIDGET), u8 **, 4);
    *widgetInfo72 |= 2;
    M2C_FIELD(screen, s32 *, 912) = 2;
}

/* Initialize page 8 ("slot 08") of the user-info tab: run the shared screen
 * setup, then walk the tab's item list and route each item's widget into the
 * group chosen by its item id. Kind-1 items get func_020d471c as their action
 * callback, and the tab is marked for a refresh before being finalized.
 * Same execution as user_build_tab_slot_08, user_customize_army_slot_08 and
 * user_store_mini_figs_slot_08, which walk the same item list with different
 * item ids and widget offsets. */
void user_info_tab_slot_08(void *screen) {
    M2C_UNK user_screen_type_slot_08();
    M2C_UNK ui_manager_set_active_widget(void *);
    M2C_UNK user_info_tab_build_strip_icons(void *);
    void widget_group_set_entry(void *, u8, void *, int, int);
    void widget_attach_effect(void *, void *, int, int);
    extern M2C_UNK func_020d471c;
    u32 itemIndex;
    s32 byteOffset;
    u16 itemId;
    u32 itemKind;
    void *item;
    void *itemInfo;
    u8 *base = (u8 *)screen;
    void *group713;
    user_screen_type_slot_08();
    itemIndex = 0;
    if (itemIndex < *(u8 *)(*(s32 *)(base + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT)) {
        byteOffset = 0;
        do {
            group713 = base + 180;
            item = *(void **)(*(s32 *)(base + USER_TAB_FLAGS_OBJ) + byteOffset + USER_TAB_ITEM_ARRAY);
            itemInfo = *(void **)((u8 *)item + USER_TAB_ITEM_INFO);
            if (itemInfo)
                itemId = *(u16 *)((u8 *)itemInfo + USER_TAB_ITEM_ID);
            else
                itemId = USER_TAB_INVALID_ITEM_ID;
            if (itemId != USER_TAB_INVALID_ITEM_ID) {
                switch (itemId) {
                case 753:
                    *(void **)(base + 76) = item;
                    break;
                case 751:
                    *(void **)(base + 72) = item;
                    *(u8 *)(*(void **)((u8 *)item + USER_TAB_ITEM_INFO)) |= 2;
                    break;
                case 712:
                    *(void **)(base + 900) = item;
                    *(u8 *)(*(void **)((u8 *)*(void **)(base + 900) + USER_TAB_ITEM_INFO)) |= 2;
                    *(u8 *)((u8 *)*(void **)(base + 900) + USER_TAB_WIDGET_FLAG) = 2;
                    break;
                case 806:
                    *(void **)(base + 904) = item;
                    break;
                case 725:
                case 726:
                    widget_group_set_entry(base + 708, (u8)(itemId - 725), item, 0, 0);
                    break;
                case 727:
                case 728:
                case 729:
                    *(u8 *)((u8 *)item + USER_TAB_WIDGET_FLAG) = 1;
                    widget_group_set_entry(base + 756, (u8)(itemId - 727), *(void **)(*(s32 *)(base + USER_TAB_FLAGS_OBJ) + byteOffset + USER_TAB_ITEM_ARRAY), 0, 0);
                    break;
                case 713:
                case 714:
                case 715:
                case 716:
                case 717:
                case 718:
                case 719:
                case 720:
                case 721:
                    widget_group_set_entry(group713, (u8)(itemId - 713), item, 0, 0);
                    break;
                case 730:
                case 731:
                case 732:
                case 733:
                case 734:
                case 735:
                    widget_group_set_entry(base + 804, (u8)(itemId - 730), item, 0, 0);
                    break;
                case 736:
                case 737:
                case 738:
                    widget_group_set_entry(base + 852, (u8)(itemId - 736), item, 0, 0);
                    break;
                case 761:
                case 762:
                case 763:
                case 764:
                case 765:
                case 766:
                case 767:
                case 768:
                case 769:
                case 770:
                case 771:
                case 772:
                case 773:
                case 774:
                case 775:
                case 776:
                    widget_attach_effect(base + 660, item, 0, 0);
                    break;
                }
                item = *(void **)(*(s32 *)(base + USER_TAB_FLAGS_OBJ) + byteOffset + USER_TAB_ITEM_ARRAY);
                itemInfo = *(void **)((u8 *)item + USER_TAB_ITEM_INFO);
                if (itemInfo)
                    itemKind = (u32)(*(u8 *)itemInfo << 24) >> 28;
                else
                    itemKind = 14;
                if (itemKind == 1)
                    *(void **)((u8 *)item + USER_TAB_ITEM_CALLBACK) = &func_020d471c;
            }
            itemIndex++;
            byteOffset += 4;
        } while (itemIndex < *(u8 *)(*(s32 *)(base + USER_TAB_FLAGS_OBJ) + USER_TAB_ITEM_COUNT));
    }
    user_info_tab_build_strip_icons(screen);
    ui_manager_set_active_widget(screen);
}

/* Deferred user-info catalog-card row refresh, run as a callback_entry_create effect
 * after the highlighted catalog item changes. Each pass decrements the refresh
 * counter on the shared UI-animation state; once it hits zero the query widget's
 * info byte is re-flagged (dirty bit cleared, active bit set) and the function
 * returns. Otherwise it looks up the category-0 catalog object at the state's
 * held index and installs a player-card text row, re-arming itself while the tab
 * is selected or handing off to the store-tab variant, then resets the counter
 * (1 on success, 0 when no object is available).
 * NOTE (same execution): this is the same refresh body as
 * user_store_catalog_row_refresh; that variant only drops the mode==1 guard and
 * reads its query widget at CATALOG_PREVIEW_QUERY_WIDGET_STORE instead. */
void user_info_catalog_row_refresh(void *screen) {
    s32 catalog_unit_by_id(s32);
    s32 callback_entry_create(M2C_UNK *, void *, s32);
    void menu_add_category_text_row(void *, void *, s32, void *);
    void user_store_catalog_row_refresh(void *);
    extern M2C_UNK *g_game_state_root;
    extern u8 g_ui_state[];
    void *animState;
    void *menuRootForInfo;
    void *menuRootForStore;
    void *catalogItem;
    u8 *widgetFlags;
    u8 *widgetFlagsCheck;

    animState = *(void **)&g_ui_state[UI_STATE_ANIM_OBJ];
    M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) -= 1;
    if (M2C_FIELD(screen, s32 *, CATALOG_PREVIEW_MODE) == 1) {
        if (M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) == 0) {
            widgetFlags = *(u8 **)(*(u8 **)((u8 *)screen + CATALOG_PREVIEW_QUERY_WIDGET) + 4);
            *widgetFlags &= ~CATALOG_PREVIEW_INFO_DIRTY;
            widgetFlagsCheck = *(u8 **)(*(u8 **)((u8 *)screen + CATALOG_PREVIEW_QUERY_WIDGET) + 4);
            if (widgetFlagsCheck != NULL) {
                *widgetFlagsCheck |= CATALOG_PREVIEW_INFO_ACTIVE;
            }
            return;
        }
        catalogItem = (void *)catalog_unit_by_id(M2C_FIELD(animState, s32 *, UI_ANIM_CATALOG_INDEX));
        if (catalogItem != NULL) {
            if ((M2C_FIELD(screen, void **, USER_TAB_FLAGS_OBJ) != NULL) && (M2C_FIELD(*(void *volatile *)((u8 *)screen + USER_TAB_FLAGS_OBJ), CatalogRowFlags *, 0).selected != 0)) {
                menuRootForInfo = g_game_state_root;
                menu_add_category_text_row(menuRootForInfo, catalogItem, 0, (void *)callback_entry_create((M2C_UNK *)user_info_catalog_row_refresh, screen, 0));
            } else {
                menuRootForStore = g_game_state_root;
                menu_add_category_text_row(menuRootForStore, catalogItem, 0, (void *)callback_entry_create((M2C_UNK *)user_store_catalog_row_refresh, *(void **)&g_ui_state[UI_STATE_BUILDTAB_SCREEN], 0));
            }
            M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) = 1;
        } else {
            M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) = 0;
        }
        return;
    }
    M2C_FIELD(animState, u8 *, UI_ANIM_REFRESH_COUNT) = 0;
}

/* User-info tab vtable hook: with `enable` set, reseed the six default word
 * fields at +USER_TAB_DEFAULT_FIRST with USER_TAB_DEFAULT_WORD; otherwise drop
 * the palette reference at +USER_INFO_TAB_PALETTE when its dirty flag is set and
 * clear the tab's preview mode (+CATALOG_PREVIEW_MODE).
 * Same execution as the six-word seed loop in init_slot_64_screen /
 * init_slot_72_screen, and the palette release shared with user_info_tab_slot_00
 * / user_info_tab_slot_01 (main_020D2500.c). */
s32 user_info_tab_slot_12(void *screen, s32 enable) {
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    s32 i;
    void *cursor;

    cursor = screen;
    if (enable != 0) {
        for (i = 0; i < USER_TAB_DEFAULT_COUNT; i++) {
            M2C_FIELD(cursor, s32 *, USER_TAB_DEFAULT_FIRST) = USER_TAB_DEFAULT_WORD;
            cursor = (char *)cursor + 4;
        }
    } else {
        if (M2C_FIELD(cursor, s32 *, USER_INFO_TAB_PALETTE_DIRTY) != 0) {
            palette_cycle_release((char *)cursor + USER_INFO_TAB_PALETTE);
            palette_ref_set((char *)cursor + USER_INFO_TAB_PALETTE, 0);
        }
        M2C_FIELD(cursor, s32 *, CATALOG_PREVIEW_MODE) = 0;
    }
    return 1;
}

#pragma push
#pragma opt_propagation off
s32 func_020d471c(void *arg0, void *arg1, void *arg2) {
    struct Pair {
        u8 x;
        u8 y;
    };
    struct {
        s32 off;
        s32 result;
        u8 stack[24];
    } s;

    s32 user_button_widget_handle_input(void);
    void *func_0208727c(s32);
    void *func_020872dc(s32);
    void selection_remove_unit(s32);
    void *func_020a186c(void);
    void create_build_category_order(void *, s32, s32);
    void query_enqueue_pending_effect(void);
    void func_020ec5a8(void *, s32);
    void func_020ec7b0(void *);
    void func_020ec8dc(void *, struct Pair);
    void make_ungarrison_order(void *, void *);
    void func_020ec728(void *);

    void *r4;
    void *r5;
    void *r6;
    void *r7;
    u32 id;
    u32 index;
    void *obj;
    void *mgr;
    s32 objField;

    /* NOTE: same execution as target. */
    r4 = 0;
    r5 = arg0;
    r7 = arg2;
    s.result = (s32)r4;

    if (user_button_widget_handle_input() == 1) {
        obj = M2C_FIELD(r5, void **, 4);
        id = obj ? M2C_FIELD(obj, u16 *, 2) : 65535;
        if (id == 65535) {
            return 0;
        }
        index = id - 713;
        switch (index) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            if (M2C_FIELD(r7, s32 *, 912) == 2) {
                obj = func_0208727c(M2C_FIELD(r7, s32 *, 84) + ((u8)index << 1));
                if (obj != NULL) {
                    selection_remove_unit((s32)obj + 220);
                }
            }
            goto done;
        case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
            goto done;
        case 17: case 18: case 19:
            if (M2C_FIELD(r7, s32 *, 912) == 1 && M2C_FIELD(r7, s32 *, 916) == 2) {
                if (M2C_FIELD(r7, u8 *, 853) == 0) {
                    r4 = (void *)(id - 730);
                    if ((s32)r4 < M2C_FIELD(r7, s32 *, 128) && M2C_FIELD(r7, s32 *, 88) == 1) {
                        obj = func_0208727c(M2C_FIELD(r7, s32 *, 84));
                        if (obj != NULL) {
                            r5 = obj;
                            mgr = func_020a186c();
                            create_build_category_order(M2C_FIELD(mgr, void **, 100), (s32)r5 + 220, (s32)r4);
                            query_enqueue_pending_effect();
                            s.result = 1;
                        }
                    }
                }
                goto done;
            }
            /* fallthrough */
        case 20: case 21: case 22:
            if (M2C_FIELD(r7, s32 *, 912) == 1 && M2C_FIELD(r7, s32 *, 916) == 1) {
                s.off = (id - 730) * 4;
                if (M2C_FIELD((u8 *)r7 + s.off, s32 *, 104) != 551 && M2C_FIELD(r7, s32 *, 88) == 1) {
                    r6 = func_0208727c(M2C_FIELD(r7, s32 *, 84));
                    if (r6 != NULL) {
                        r4 = 0;
                        if (M2C_FIELD(r6, s32 *, 260) > 0) {
                            r5 = r4;
                            r7 = (u8 *)r7 + s.off;
                            do {
                                obj = func_020872dc((s32)M2C_FIELD(r6, void **, 256) + (s32)r5);
                                if (obj != NULL) {
                                    obj = M2C_FIELD(M2C_FIELD(obj, void **, 224), void **, 4);
                                    objField = M2C_FIELD(obj, u16 *, 4);
                                    if (M2C_FIELD(r7, s32 *, 104) == objField) {
                                        func_020ec5a8(s.stack, 1);
                                        func_020ec7b0(s.stack);
                                        func_020ec8dc(s.stack, *(struct Pair *)((u8 *)M2C_FIELD(r6, void **, 256) + (s32)r4 * 2));
                                        mgr = func_020a186c();
                                        make_ungarrison_order(M2C_FIELD(mgr, void **, 100), s.stack);
                                        query_enqueue_pending_effect();
                                        func_020ec728(s.stack);
                                        break;
                                    }
                                }
                                r4 = (char *)r4 + 1;
                                r5 = (char *)r5 + 2;
                            } while ((s32)r4 < M2C_FIELD(r6, s32 *, 260));
                        }
                    }
                }
            }
            break;
        }
    }

done:
    return s.result;
}
#pragma pop
/* Draw page 9 ("slot 09") of the user-info tab.
 * Builds the "%d/%d" counter, walks the selected-unit strip and three icon
 * groups, drawing each widget through its vtable method 3 with a highlight
 * flag, then runs the shared top-screen pass and clears the global refresh bit.
 * user_build_tab_slot_09 (and the other user_*_tab_slot_09 routines) execute the
 * same draw -> top-screen -> clear-bit sequence over a different set of fields. */
void user_info_tab_slot_09(void *arg0) {
    void *get_entity_at_queried_pos(s32);   /* entity at the queried map position */
    void *get_selected_unit(s32);           /* unit held at a selected-unit list slot */
    void text_format(void *, void *, u16, u16); /* format the counter into a text buffer */
    void set_widget_text(void *, void *);     /* set a widget's text from the buffer */
    void func_020d3acc(void *, void *);     /* refresh the unit-icon widgets */
    s32 s32_divmod(s32, u16);            /* derive the strip icon id */
    void user_tab_set_strip_labels(void *, u16, u16);   /* assign graphics to the strip icons */
    void user_list_items_forward_update(void *, s32, void *);/* draw one 48-byte strip row */
    void user_achievements_top_screen_slot_09(void *);
    extern u8 data_0214ea50[];              /* "%d/%d" format string */
    u8 *tab = (u8 *)arg0;
    int index;
    int refOffset;
    u8 *row;
    void *unit;
    void *entry;
    void *widget;
    s32 highlighted;
    u8 textBuf[16];
    if (*(s32 *)(tab + USER_TAB_SELECTED_COUNT) == 1) {
        unit = get_entity_at_queried_pos(*(s32 *)(tab + USER_TAB_QUERIED_POS));
        if (unit) {
            text_format(textBuf, data_0214ea50, *(u16 *)((u8 *)unit + USER_TAB_UNIT_ID),
                          *(u16 *)((u8 *)(*(u8 **)((u8 *)(*(u8 **)((u8 *)unit + USER_TAB_UNIT_INFO)) + 8)) + USER_TAB_INFO_COLOR));
            set_widget_text(*(void **)(tab + USER_TAB_TEXT_WIDGET), textBuf);
            func_020d3acc(tab, unit);
        }
    }
    if (*(u8 *)(tab + USER_TAB_STRIP_GATE) == 0) {
        index = 0;
        if (*(s32 *)(tab + USER_TAB_SELECTED_COUNT) > 0) {
            refOffset = 0;
            row = tab + USER_TAB_STRIP_ROWS;
            do {
                highlighted = (((u32) * (u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(tab + USER_TAB_STRIP_FORCE);
                entry = (*(void ***)(tab + USER_TAB_STRIP_LIST))[(u8)index];
                widget = *(void **)entry;
                (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, tab);
                unit = get_selected_unit(*(s32 *)(tab + USER_TAB_QUERIED_POS) + refOffset);
                if (unit)
                    user_tab_set_strip_labels(tab, index,
                                  s32_divmod(7 * *(u16 *)((u8 *)unit + USER_TAB_UNIT_ID),
                                                *(u16 *)((u8 *)(*(u8 **)((u8 *)(*(u8 **)((u8 *)unit + USER_TAB_UNIT_INFO)) + 8)) + USER_TAB_INFO_COLOR)));
                highlighted = (((u32) * (u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(tab + USER_TAB_STRIP_FORCE);
                user_list_items_forward_update(row, highlighted, tab);
                index++;
                refOffset += 2;
                row += USER_TAB_STRIP_STRIDE;
            } while (index < *(s32 *)(tab + USER_TAB_SELECTED_COUNT));
        }
    }
    if (*(u8 *)(tab + USER_TAB_GROUP1_GATE) == 0) {
        for (index = 0; index < *(s32 *)(tab + USER_TAB_GROUP1_COUNT); index++) {
            highlighted = (((u32) * (u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(tab + USER_TAB_GROUP1_FORCE);
            widget = *(void **)((*(void ***)(tab + USER_TAB_GROUP1_LIST))[(u8)index]);
            (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, tab);
            if (index < 3 && *(u8 *)(tab + USER_TAB_GROUP1_SUB_GATE) == 0) {
                highlighted = (((u32) * (u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(tab + USER_TAB_GROUP1_FORCE);
                widget = *(void **)((*(void ***)(tab + USER_TAB_GROUP1_SUB_LIST))[(u8)index]);
                (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, tab);
            }
        }
    }
    if (*(u8 *)(tab + USER_TAB_GROUP2_GATE) == 0) {
        for (index = 0; index < *(s32 *)(tab + USER_TAB_GROUP2_COUNT); index++) {
            highlighted = (((u32) * (u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(tab + USER_TAB_GROUP2_FORCE);
            widget = *(void **)((*(void ***)(tab + USER_TAB_GROUP2_LIST))[(u8)index]);
            (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, tab);
        }
    }
    if (*(u8 *)(tab + USER_TAB_GROUP3_GATE) == 0) {
        for (index = 0; index < (s32)(*(u32 *)(tab + USER_TAB_GROUP3_COUNT) & 255); index++) {
            highlighted = (((u32) * (u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) << 26) >> 31) || *(u8 *)(tab + USER_TAB_GROUP3_FORCE);
            widget = *(void **)((*(void ***)(tab + USER_TAB_GROUP3_LIST))[(u8)index]);
            (*(void (**)(void *, s32, void *))(*(u32 *)widget + USER_TAB_VT_DRAW))(widget, highlighted, tab);
        }
    }
    user_achievements_top_screen_slot_09(tab);
    *(u8 *)(*(u32 *)(tab + USER_TAB_FLAGS_OBJ)) &= ~USER_TAB_UI_REFRESH_BIT;
}

/* Set the three colour-coded text labels of one unit row in the user-tab strip.
 * The variant (0..7, derived from the unit id and its info colour) selects which
 * string each label shows. The repeated "write text id, mark the window dirty"
 * blocks all have the same execution; cases 0/1 and 6/7 are grouped on purpose. */
void user_tab_set_strip_labels(void *screen, u16 row, u16 variant) {
    void *primaryLabel;
    void *secondaryLabel;
    void *tertiaryLabel;
    void *textObj;
    void *labels;
    labels = M2C_FIELD(screen + USER_TAB_STRIP_STRIDE * row, void **, USER_TAB_STRIP_LABELS);
    primaryLabel = M2C_FIELD(labels, void **, 0);
    secondaryLabel = M2C_FIELD(labels, void **, 4);
    tertiaryLabel = M2C_FIELD(labels, void **, 8);
    primaryLabel = *(void **)primaryLabel;
    secondaryLabel = *(void **)secondaryLabel;
    tertiaryLabel = *(void **)tertiaryLabel;
    switch (variant) {
    case 0:
    case 1:
    case 2:
        if (variant == 2) {
            M2C_FIELD(M2C_FIELD(primaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_A1;
            textObj = M2C_FIELD(primaryLabel, void **, 4);
            if (textObj != NULL)
                M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        } else {
            M2C_FIELD(M2C_FIELD(primaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_A0;
            textObj = M2C_FIELD(primaryLabel, void **, 4);
            if (textObj != NULL)
                M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        }
        M2C_FIELD(M2C_FIELD(secondaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_B0;
        textObj = M2C_FIELD(secondaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(tertiaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_C0;
        textObj = M2C_FIELD(tertiaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        break;
    case 3:
        M2C_FIELD(M2C_FIELD(primaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_A2;
        textObj = M2C_FIELD(primaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(secondaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_B1;
        textObj = M2C_FIELD(secondaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(tertiaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_C0;
        textObj = M2C_FIELD(tertiaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        break;
    case 4:
        M2C_FIELD(M2C_FIELD(primaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_A2;
        textObj = M2C_FIELD(primaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(secondaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_B2;
        textObj = M2C_FIELD(secondaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(tertiaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_C0;
        textObj = M2C_FIELD(tertiaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        break;
    case 5:
        M2C_FIELD(M2C_FIELD(primaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_A3;
        textObj = M2C_FIELD(primaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(secondaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_B3;
        textObj = M2C_FIELD(secondaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(tertiaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_C0;
        textObj = M2C_FIELD(tertiaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        break;
    case 6:
    case 7:
        M2C_FIELD(M2C_FIELD(primaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_A3;
        textObj = M2C_FIELD(primaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        M2C_FIELD(M2C_FIELD(secondaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_B3;
        textObj = M2C_FIELD(secondaryLabel, void **, 4);
        if (textObj != NULL)
            M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;

        if (variant == 6) {
            M2C_FIELD(M2C_FIELD(tertiaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_C1;
            textObj = M2C_FIELD(tertiaryLabel, void **, 4);
            if (textObj != NULL)
                M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        } else {
            M2C_FIELD(M2C_FIELD(tertiaryLabel, void **, 4), s16 *, WINDOW_TEXT_ID) = LABEL_TEXT_C2;
            textObj = M2C_FIELD(tertiaryLabel, void **, 4);
            if (textObj != NULL)
                M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
        }
        break;
    }
    textObj = M2C_FIELD(primaryLabel, void **, 4);
    if (textObj)
        M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
    textObj = M2C_FIELD(secondaryLabel, void **, 4);
    if (textObj)
        M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
    textObj = M2C_FIELD(tertiaryLabel, void **, 4);
    if (textObj)
        M2C_FIELD(textObj, u8 *, 0) |= WINDOW_FLAG_REFRESH;
}

#pragma thumb on
void *user_map_tab_screen_init(void *arg0) {
    M2C_UNK GetTextBuffer();
    M2C_UNK create_menu_entry(M2C_UNK, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, M2C_UNK);
    M2C_UNK palette_ref_block_init(void *, s32);
    M2C_UNK hud_build_item_message(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(void *, void *);
    M2C_UNK text_load_from_string(void *, M2C_UNK *);
    M2C_UNK text_free(void *);
    extern M2C_UNK user_map_tab_screen_vtable, user_map_tab_text_path, data_0214eacc;
    extern M2C_UNK *g_game_state_root;
    extern M2C_UNK user_map_tab_screen_menu_dispatch;
    M2C_UNK sp8[3];
    item_object_base_init(arg0, 83, 0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &user_map_tab_screen_vtable;
    M2C_FIELD(arg0, s32 *, 60) = 0;
    M2C_FIELD(arg0, s32 *, 64) = 0;
    M2C_FIELD(arg0, s32 *, 68) = 0;
    palette_ref_block_init((char *)arg0 + 72, 0);
    hud_build_item_message(g_game_state_root, 46, 0);
    text_load_from_string(sp8, &user_map_tab_text_path);
    item_object_install_text(arg0, sp8);
    text_free(sp8);
    M2C_FIELD(arg0, s32 *, 84) = (s32)create_menu_entry(GetTextBuffer(), 19, &user_map_tab_screen_menu_dispatch, arg0, &data_0214eacc, 45);
    M2C_FIELD(arg0, s32 *, 88) = (s32)create_menu_entry(GetTextBuffer(), 21, &user_map_tab_screen_menu_dispatch, arg0, &data_0214eacc, 53);
    return arg0;
}
/* Vtable slot 00 (plain destructor) for the user map-tab screen: re-install the
 * vtable, drop the palette cycle/reference, release the cached user-list ref and
 * the close/reload menu entries, then run the shared item-object teardown.
 * NOTE (same execution): user_map_tab_slot_01 does exactly this and additionally
 * calls effect_free; the base teardown through item_object_base_cleanup is also the same as
 * user_screen_type_slot_00. */
void *user_map_tab_slot_00(void *screen) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    M2C_UNK item_object_base_cleanup(void *);
    extern M2C_UNK user_map_tab_screen_vtable;
    void **listRef;

    M2C_FIELD(screen, M2C_UNK **, MAP_TAB_SCREEN_VTABLE) = &user_map_tab_screen_vtable;
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_PALETTE_CYCLE_FLAG) != 0) {
        palette_cycle_release((char *)screen + MAP_TAB_SCREEN_PALETTE_REF);
        palette_ref_set((char *)screen + MAP_TAB_SCREEN_PALETTE_REF, 0);
    }
    listRef = M2C_FIELD(screen, void ***, MAP_TAB_SCREEN_LIST_REF);
    if (listRef != NULL) {
        if (listRef != NULL) {
            M2C_FIELD(*listRef, void (**)(void *), 4)(listRef);
        }
        M2C_FIELD(screen, void ***, MAP_TAB_SCREEN_LIST_REF) = NULL;
    }
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_CLOSE_ENTRY) != 0) {
        ref_handle_mark_release((char *)screen + MAP_TAB_SCREEN_CLOSE_ENTRY);
        M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_CLOSE_ENTRY) = 0;
    }
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_RELOAD_ENTRY) != 0) {
        ref_handle_mark_release((char *)screen + MAP_TAB_SCREEN_RELOAD_ENTRY);
        M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_RELOAD_ENTRY) = 0;
    }
    palette_ref_drop((char *)screen + MAP_TAB_SCREEN_PALETTE_REF);
    item_object_base_cleanup(screen);
    return screen;
}

/* Deleting destructor (vtable slot 01) for the user map-tab screen: re-install the
 * vtable, drop the palette cycle/reference, release the cached list ref and the
 * close/reload menu entries, run the base screen teardown, then free the screen
 * effect itself.  Identical to user_map_tab_slot_00 apart from the trailing
 * effect_free; mirrors the slot-00/slot-01 destructor pair of
 * user_list_widget_slot_00/user_list_widget_slot_01. */
void *user_map_tab_slot_01(void *screen) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    M2C_UNK effect_free(void *);
    M2C_UNK item_object_base_cleanup(void *);
    extern M2C_UNK user_map_tab_screen_vtable;
    void **listRef;

    M2C_FIELD(screen, M2C_UNK **, MAP_TAB_SCREEN_VTABLE) = &user_map_tab_screen_vtable;
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_PALETTE_CYCLE_FLAG) != 0) {
        palette_cycle_release((char *)screen + MAP_TAB_SCREEN_PALETTE_REF);
        palette_ref_set((char *)screen + MAP_TAB_SCREEN_PALETTE_REF, 0);
    }
    listRef = M2C_FIELD(screen, void ***, MAP_TAB_SCREEN_LIST_REF);
    if (listRef != NULL) {
        if (listRef != NULL) {
            M2C_FIELD(*listRef, void (**)(void *), 4)(listRef);
        }
        M2C_FIELD(screen, void ***, MAP_TAB_SCREEN_LIST_REF) = NULL;
    }
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_CLOSE_ENTRY) != 0) {
        ref_handle_mark_release((char *)screen + MAP_TAB_SCREEN_CLOSE_ENTRY);
        M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_CLOSE_ENTRY) = 0;
    }
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_RELOAD_ENTRY) != 0) {
        ref_handle_mark_release((char *)screen + MAP_TAB_SCREEN_RELOAD_ENTRY);
        M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_RELOAD_ENTRY) = 0;
    }
    palette_ref_drop((char *)screen + MAP_TAB_SCREEN_PALETTE_REF);
    item_object_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma cplusplus on
#pragma thumb on
extern "C" void *get_or_create_slot_76_screen(void *parent) {
    /* Get or create the menu screen cached in the UI state block at slot +76:
     * allocate and set it up with user_map_tab_screen_init when absent, then reconcile
     * parent's m3()/next() chain with the screen's down to four levels,
     * emitting menu-tree comparisons and detaching leftover tails. Same
     * execution as get_or_create_slot_64_screen,
     * get_or_create_world_view_top_screen, get_or_create_item10_screen,
     * get_or_create_multiplayer_menu_screen, get_or_create_item19_screen,
     * get_or_create_slot_72_screen, get_or_create_units_tab_screen, get_or_create_score_tab_screen and get_or_create_single_player_menu_screen; only
     * the cached slot, effect type and initializer differ. */
    void *effect_alloc(int, void *, int);
    void *user_map_tab_screen_init(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    extern int data_0214eacc;
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(void **)(g_ui_state + 76);
    if (!screen) {
        screen = effect_alloc(92, &data_0214eacc, 91);
        if (screen)
            screen = user_map_tab_screen_init(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblD4E74 *)screen)->m3()) {
        if (parent) {
            src_child = ((VtblD4E74 *)parent)->m3();
            child = ((VtblD4E74 *)screen)->m3();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblD4E74 *)child)->m3()) {
                if (src_child) {
                    src_grandchild = ((VtblD4E74 *)src_child)->m3();
                    grandchild = ((VtblD4E74 *)child)->m3();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblD4E74 *)grandchild)->m3()) {
                        if (src_grandchild) {
                            src_leaf = ((VtblD4E74 *)src_grandchild)->m3();
                            leaf = ((VtblD4E74 *)grandchild)->m3();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblD4E74 *)leaf)->m3()) {
                                if (src_leaf) {
                                    leaf_child = ((VtblD4E74 *)leaf)->m3();
                                    menu_tree_link_tail(leaf_child, ((VtblD4E74 *)src_leaf)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblD4E74 *)leaf)->m3(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((VtblD4E74 *)grandchild)->m3();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblD4E74 *)leaf)->m3()) {
                                menu_tree_link_tail(((VtblD4E74 *)leaf)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((VtblD4E74 *)child)->m3();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblD4E74 *)grandchild)->m3()) {
                        leaf = ((VtblD4E74 *)grandchild)->m3();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblD4E74 *)leaf)->m3()) {
                            menu_tree_link_tail(((VtblD4E74 *)leaf)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((VtblD4E74 *)screen)->m3();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblD4E74 *)child)->m3()) {
                grandchild = ((VtblD4E74 *)child)->m3();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblD4E74 *)grandchild)->m3()) {
                    leaf = ((VtblD4E74 *)grandchild)->m3();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblD4E74 *)leaf)->m3()) {
                        menu_tree_link_tail(((VtblD4E74 *)leaf)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off
void user_map_tab_screen_menu_dispatch(void *screen, void *event) {
    void user_map_tab_screen_menu_close_handler(void *, void *);
    void user_map_tab_screen_menu_reload_handler(M2C_UNK, void *);

    /* Route a user map-tab screen menu event to the action for its kind: the
     * close entry runs the screen teardown and the reload entry re-activates the
     * screen widget, with all other kinds ignored. NOTE (same execution):
     * field_map_ui_menu_dispatch, field_scene_menu_dispatch and
     * user_pause_menu_entry_handler switch on MENU_EVT_KIND_OFFSET in the same
     * kind-dispatch shape, with their own kinds and handlers. */
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case MAP_TAB_MENU_KIND_CLOSE:
        user_map_tab_screen_menu_close_handler(screen, event);
        return;
    case MAP_TAB_MENU_KIND_RELOAD:
        user_map_tab_screen_menu_reload_handler(screen, event);
        return;
    }
}

void user_map_tab_screen_menu_close_handler(void *screen, void *event) {
    void user_map_tab_screen_close(void *);

    /* Close the user map-tab screen when its close menu event carries the
     * MAP_TAB_MENU_CMD_CLOSE command at MENU_EVT_COMMAND.
     * NOTE (same execution): user_map_tab_screen_menu_reload_handler is the same
     * command-test-and-act shape with a different command and action; the
     * dispatch shape is shared with field_map_ui_menu_dispatch and
     * field_scene_menu_dispatch. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == MAP_TAB_MENU_CMD_CLOSE) {
        user_map_tab_screen_close(screen);
    }
}

void user_map_tab_screen_menu_reload_handler(M2C_UNK screen, void *event) {
    M2C_UNK ui_widget_set_state(M2C_UNK, M2C_UNK);

    /* Reactivate the map-tab screen widget when its reload menu event carries the
     * reload command: test MENU_EVT_COMMAND, then set the widget state ACTIVE.
     * NOTE (same execution): user_map_tab_screen_menu_close_handler is the same
     * command-test-and-act shape with a different command/action; the dispatch
     * shape is shared with field_map_ui_menu_dispatch and field_scene_menu_dispatch. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_COMMAND) == MAP_TAB_MENU_CMD_RELOAD) {
        ui_widget_set_state(screen, MENU_NODE_STATE_VAL_ACTIVE);
    }
}

s32 user_map_tab_slot_04(void *screen) {
    s32 user_achievements_top_screen_slot_04(void *);
    /* Vtable slot 04 of the user map-tab screen: only once the screen's cached
     * user-list ref (MAP_TAB_SCREEN_LIST_REF) has been installed, defer to the
     * shared achievements top-screen resource/message readiness gate; before
     * that the screen is unprepared and this frame fails with 0.
     * NOTE (same execution): user_start_screen_slot_04 has the identical
     * one-flag-then-forward shape on its cached child node, and the other
     * user_*_slot_04 hooks share this forward-or-veto gate on
     * user_achievements_top_screen_slot_04 with their own flag offsets. */
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_LIST_REF) != 0) {
        return user_achievements_top_screen_slot_04(screen);
    }
    return 0;
}

/* Menu close handler for the user map-tab screen (kind 19, phase 2): release the
 * cached user-list ref at MAP_TAB_SCREEN_LIST_REF through its vtable and clear the
 * slot; when MAP_TAB_SCREEN_PALETTE_CYCLE_FLAG is set, drop the palette cycle and
 * reference at MAP_TAB_SCREEN_PALETTE_REF; then release the field map effect's palette
 * task handle at gp_field_state+FIELD_SCENE_MAP_EFFECT. NOTE (same execution): the
 * palette release pair and the vtable release-then-null of the list ref are the same
 * walk as user_map_tab_slot_00 and user_map_tab_slot_01. */
void user_map_tab_screen_close(void *screen) {
    M2C_UNK release_effect_task_handle(s32);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    M2C_UNK palette_cycle_release(void *);
    extern void *gp_field_state;
    void **listRef;

    listRef = M2C_FIELD(screen, void ***, MAP_TAB_SCREEN_LIST_REF);
    if (listRef != NULL) {
        if (listRef != NULL) {
            M2C_FIELD(*listRef, void (**)(void *), 4)(listRef);
        }
        M2C_FIELD(screen, void ***, MAP_TAB_SCREEN_LIST_REF) = NULL;
    }
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_PALETTE_CYCLE_FLAG) != 0) {
        palette_cycle_release((char *)screen + MAP_TAB_SCREEN_PALETTE_REF);
        palette_ref_set((char *)screen + MAP_TAB_SCREEN_PALETTE_REF, 0);
    }
    release_effect_task_handle(M2C_FIELD(gp_field_state, s32 *, FIELD_SCENE_MAP_EFFECT));
}

void user_map_tab_slot_07(void *screen) {
    s32 callback_entry_create(M2C_UNK *, void *, s32);
    M2C_UNK hud_build_item_message(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 floor_get_detail_name(s32);
    M2C_UNK user_achievements_top_screen_slot_07(void *);
    M2C_UNK file_info_text_effect_create(void *, s32, M2C_UNK *, M2C_UNK, s32);
    M2C_UNK text_load_from_string(void *, M2C_UNK *);
    M2C_UNK text_free(void *);
    M2C_UNK text_concat(void *, s32, void *);
    extern M2C_UNK g_user_screen_gfx_kind, g_minimap_charset_path_nt;
    extern M2C_UNK *g_game_state_root;
    extern s32 g_current_floor;
    extern M2C_UNK font_char_section_file_loaded, user_map_tab_bg_screen_setup;
    M2C_UNK charsetPath[3], charsetSuffix[3];
    M2C_UNK *gfxKind;
    s32 setupEffect, chainedEffect;

    /* Build the floor-specific minimap charset path and, on first use, post the
     * chained background/text effects, then refresh the HUD and achievements. */
    if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_STATE) != MAP_TAB_SCREEN_STATE_SETUP) {
        text_load_from_string(charsetSuffix, &g_minimap_charset_path_nt);
        text_concat(charsetPath, floor_get_detail_name(g_current_floor), charsetSuffix);
        text_free(charsetSuffix);
        if (M2C_FIELD(screen, s32 *, MAP_TAB_SCREEN_LIST_REF) == 0 && (gfxKind = &g_user_screen_gfx_kind)) {
            setupEffect = callback_entry_create(&user_map_tab_bg_screen_setup, screen, 0);
            chainedEffect = callback_entry_create(&font_char_section_file_loaded, (char *)screen + MAP_TAB_SCREEN_WIDGET_A, setupEffect);
            file_info_text_effect_create(charsetPath, chainedEffect, gfxKind, MAP_TAB_MINIMAP_TEXT_EFFECT_KIND, 0);
        }
        hud_build_item_message(g_game_state_root, MAP_TAB_HUD_ITEM_MSG, 0);
        user_achievements_top_screen_slot_07(screen);
        text_free(charsetPath);
    }
}
