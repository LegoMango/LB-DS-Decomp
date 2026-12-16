/* 9 functions from 0x020DCD34 to 0x020DDC78 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Class_020dd414 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4(void *);
};

static inline void call_m4(void *obj, void *sp) {
    ((Class_020dd414 *)obj)->m4(sp);
}
#pragma cplusplus reset

void *get_query_state(void);
s32 skirmish_result_is_valid(void);
void random_event_result_query_submenu_init(void);
s32 get_hud_context(void);
void hud_set_effect_state_for_event(s32, s32);
void field_refresh_query_window(void);
void *effect_alloc(s32, void *, s32);
void *drag_manager_init(void);
void query_cursor_reset_state(void *);
extern void *data_02144c2c;
extern s32 gp_field_state;
extern void *g_drag_manager;
extern u8 data_02151344[12];
extern void *data_021580b8;
extern u8 g_selected_board_pos[3];
#pragma thumb on

int get_selected_unit(void *);
void *catalog_unit_by_id(int);
extern int data_0214f1bc[];
int text_get_data(void *);
void board_pos_copy(void *, void *);
void text_build_message(void *, int, void *, int, int);
void selection_panel_show_target_text_object(void *, void *, int, int, int, int);
extern unsigned int data_021283d0;
extern unsigned int data_021283d4[];
void point2d_init(void *);
void make_board_pos(void *, s32, s32);
s32 ai_team_count_units_in_category(void *, void *, int);
s32 world_view_active_group_matches(void *, s32);
void ui_anim_reset_selection_mode();
void menu_element_get_screen_point(void *, void *);
void text_init(void *);
void message_text_load_id(void *, s32);
void text_free(void *);
extern u32 data_0214f1c4;

void selection_panel_show_target_message(s32, void *, s32, s32, s32, s32);
void func_020dcd34(void *arg0, void *arg1) {
    void func_020f2a34(void *);
    void make_board_pos(void *, s32, s32);
    s32 ai_team_count_units_in_category(void *, void *, int);
    void *func_020a186c(void);
    void *get_queried_team_ref(void);
    void *func_020875c8(void);
    void menu_element_get_screen_point(void *, void *);
    void text_init(void *);
    void message_text_load_id(void *, s32);
    void board_pos_copy(void *, void *);
    void selection_panel_show_target_text_object(void *, void *, s32, s32, s32, s32);
    void text_free(void *);
    extern u32 data_0214f1c4;
    extern u8 g_selected_board_pos[3];
    extern u32 data_021283d0;
    extern u32 data_021283d4[];

    u8 stack9[156];
    int found;
    u32 original_type, type9;
    void *value1c;
    s32 value18, value14, value10;
    u32 id, i;
    void *selected, *p, *obj, *entry;
    void **entries;
    u32 (*table)[2];
    u32 replacement;

    value1c = 0;
    p = M2C_FIELD(arg1, void **, 4);
    if (p)
        type9 = M2C_FIELD(p, u16 *, 2);
    else
        type9 = 65535;
    if (type9 == 65535)
        return;

    func_020f2a34(stack9 + 52);
    make_board_pos(stack9 + 44, 0, 0);
    found = 0;
    value14 = 0;
    value18 = 0;

    original_type = type9;
    table = (u32 (*)[2])data_021283d4;
    switch (original_type - 561) {
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
        entries = M2C_FIELD(arg0, void ***, 348);
        for (i = 0; i < 20; i++) {
            entry = entries[(u8)i];
            obj = *(void **)entry;
            if (obj) {
                p = M2C_FIELD(obj, void **, 4);
                id = p ? M2C_FIELD(p, u16 *, 2) : 65535;
                if (type9 == id) {
                    value1c = M2C_FIELD(entry, void **, 4);
                    break;
                }
            }
        }
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
        func_020a186c();
        get_queried_team_ref();
        obj = func_020875c8();
        replacement = 65535;
        if (original_type == 639 || original_type == 647) {
            if ((u32)ai_team_count_units_in_category(obj, (void *)10, 0) < 1)
                replacement = 644;
            else if ((u32)ai_team_count_units_in_category(obj, (void *)11, 0) < 1)
                replacement = 637;
        }
        if (replacement != 65535)
            type9 = replacement;
        entries = M2C_FIELD(arg0, void ***, 348);
        found = 1;
        for (i = 0; i < 20; i++) {
            entry = entries[(u8)i];
            obj = *(void **)entry;
            if (obj) {
                p = M2C_FIELD(obj, void **, 4);
                id = p ? M2C_FIELD(p, u16 *, 2) : 65535;
                if (type9 == id) {
                    selected = M2C_FIELD(entry, void **, 4);
                    menu_element_get_screen_point(arg1, stack9 + 52);
                    if (*(s16 *)(stack9 + 56) < 16)
                        *(s16 *)(stack9 + 56) = 16;
                    value18 = 2;
                    value10 = M2C_FIELD(M2C_FIELD(selected, void **, 4), u16 *, 6);
                    if (replacement != 65535) {
                        found = 0;
                        break;
                    }
            text_init(stack9 + 144);
            text_init(stack9 + 132);
            message_text_load_id(stack9 + 132, value10);
            func_0203e43c(stack9 + 144, 130, data_0214f1bc, text_get_data(stack9 + 132),
                          M2C_FIELD(M2C_FIELD(selected, void **, 8), u16 *, 94));
            board_pos_copy(stack9 + 36, stack9 + 52);
            selection_panel_show_target_text_object(stack9 + 144, stack9 + 36, 2, *(s16 *)(stack9 + 48), *(s16 *)(stack9 + 50), 6000);
            found = 1;
            text_free(stack9 + 132);
            text_free(stack9 + 144);
                    break;
                }
            }
        }
        if (!found && replacement != 65535) {
            text_init(stack9 + 120);
            text_init(stack9 + 108);
            message_text_load_id(stack9 + 108, value10);
            func_0203e43c(stack9 + 120, 110, &data_0214f1c4, text_get_data(stack9 + 108), 0);
            board_pos_copy(stack9 + 28, stack9 + 52);
            selection_panel_show_target_text_object(stack9 + 120, stack9 + 28, value18, *(s16 *)(stack9 + 48), *(s16 *)(stack9 + 50), 6000);
            found = 1;
            text_free(stack9 + 108);
            text_free(stack9 + 120);
        }
        break;

    case 114:
        func_020a186c();
        get_queried_team_ref();
        func_020875c8();
        found = 1;
        stack9[0] = g_selected_board_pos[0];
        stack9[1] = g_selected_board_pos[1];
        obj = (void *)get_selected_unit(stack9);
        if (obj) {
            menu_element_get_screen_point(arg1, stack9 + 52);
            if (*(s16 *)(stack9 + 56) < 16)
                *(s16 *)(stack9 + 56) = 16;
            value18 = 2;
            id = 352;
            if (M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 352), void **, 8), u8 *, 92) == 13)
                id -= 34;
            else
                id -= 33;
            selected = catalog_unit_by_id(M2C_FIELD(M2C_FIELD(M2C_FIELD(obj, void **, 224), void **, 4), u16 *, 4) + 1);
            text_init(stack9 + 96);
            text_init(stack9 + 84);
            message_text_load_id(stack9 + 84, id);
            func_0203e43c(stack9 + 96, 130, data_0214f1bc, text_get_data(stack9 + 84),
                          M2C_FIELD(M2C_FIELD(selected, void **, 8), u16 *, 94));
            board_pos_copy(stack9 + 20, stack9 + 52);
            selection_panel_show_target_text_object(stack9 + 96, stack9 + 20, 2, *(s16 *)(stack9 + 48), *(s16 *)(stack9 + 50), 6000);
            text_free(stack9 + 84);
            text_free(stack9 + 96);
        }
        break;

    case 116: case 117: case 118: case 119: case 120: case 121: case 122: case 123: case 124: case 125:
    case 126: case 127: case 128: case 129: case 130: case 131: case 132: case 133: case 134: case 135:
    case 136: case 137: case 138: case 139: case 140: case 141: case 142: case 143: case 144: case 145:
    case 146:
        found = 1;
        for (i = 0; i < data_021283d0; i++) {
            if (original_type == table[i][0]) {
                value10 = table[i][1];
                found = 0;
                break;
            }
        }
        if (!found) {
            entries = M2C_FIELD(arg0, void ***, 300);
            for (i = 0; i < 31; i++) {
                entry = entries[(u8)i];
                obj = *(void **)entry;
                if (obj) {
                    p = M2C_FIELD(obj, void **, 4);
                    id = p ? M2C_FIELD(p, u16 *, 2) : 65535;
                    if (type9 == id) {
                        selected = M2C_FIELD(entry, void **, 4);
                        menu_element_get_screen_point(arg1, stack9 + 52);
                        if (*(s16 *)(stack9 + 56) < 16)
                            *(s16 *)(stack9 + 56) = 16;
                        value18 = 2;
                        text_init(stack9 + 72);
                        text_init(stack9 + 60);
                        message_text_load_id(stack9 + 60, value10);
                        func_0203e43c(stack9 + 72, 130, data_0214f1bc, text_get_data(stack9 + 60),
                                      M2C_FIELD(selected, s32 *, 12));
                        board_pos_copy(stack9 + 12, stack9 + 52);
                        selection_panel_show_target_text_object(stack9 + 72, stack9 + 12, 2, *(s16 *)(stack9 + 48), *(s16 *)(stack9 + 50), 6000);
                        found = 1;
                        text_free(stack9 + 60);
                        text_free(stack9 + 72);
                        break;
                    }
                }
            }
        }
        break;

    case 0:
        switch (M2C_FIELD(arg0, s32 *, 60)) {
        case 0:
        case 1:
        case 2:
            value10 = 296;
            break;
        case 3:
        case 4:
            value10 = 297;
            break;
        }
        found = 1;
        menu_element_get_screen_point(arg1, stack9 + 52);
        value18 = 1;
        break;

    case 43:
    case 66:
        value18 = 1;
        menu_element_get_screen_point(arg1, stack9 + 52);
        value14 = 1;
        break;

    case 67:
        menu_element_get_screen_point(arg1, stack9 + 52);
        *(s16 *)(stack9 + 56) = 24;
        value14 = 1;
        break;

    case 44: case 48:
        if (func_020da3e0(arg0, 0)) return;
        menu_element_get_screen_point(arg1, stack9 + 52);
        *(s16 *)(stack9 + 56) = 16;
        value14 = 1;
        break;
    case 45: case 49: case 50:
        if (func_020da3e0(arg0, 3)) return;
        menu_element_get_screen_point(arg1, stack9 + 52);
        *(s16 *)(stack9 + 56) = 16;
        value14 = 1;
        break;
    case 46: case 51:
        if (func_020da3e0(arg0, 1)) return;
        menu_element_get_screen_point(arg1, stack9 + 52);
        *(s16 *)(stack9 + 56) = 16;
        value14 = 1;
        break;
    case 47: case 52:
        if (func_020da3e0(arg0, 2)) return;
        menu_element_get_screen_point(arg1, stack9 + 52);
        *(s16 *)(stack9 + 56) = 16;
        value14 = 1;
        break;
    default:
        found = 1;
        for (i = 0; i < data_021283d0; i++) {
            if (original_type == table[i][0]) {
                menu_element_get_screen_point(arg1, stack9 + 52);
                if (*(s16 *)(stack9 + 56) < 16)
                    *(s16 *)(stack9 + 56) = 16;
                value18 = 2;
                value10 = table[i][1];
                found = 0;
                break;
            }
        }
        break;
    }

    if (value14) {
        found = 1;
        for (i = 0; i < data_021283d0; i++) {
            if (original_type == table[i][0]) {
                value10 = table[i][1];
                found = 0;
                break;
            }
        }
    }
    ui_anim_reset_selection_mode(M2C_FIELD(arg0, s32 *, 136), value1c);
    if (found == 0) {
        board_pos_copy(stack9 + 4, stack9 + 52);
        selection_panel_show_target_message(value10, stack9 + 4, value18, *(s16 *)(stack9 + 48), *(s16 *)(stack9 + 50), 6000);
    }
}

void world_view_query_selection_event(M2C_UNK queryParams, void *screen) {
    M2C_UNK world_view_switch_group(void *, M2C_UNK);
    M2C_UNK world_view_select_units_in_query_box(M2C_UNK, M2C_UNK);
    /* Event 51: select the units inside the current query box and activate the
     * query unit group unless that group is already active. SAME EXECUTION: the
     * callee world_view_select_units_in_query_box shares its refresh/clear/fill/
     * finalize tail with world_view_select_unit and world_view_clear_all_selection_lists;
     * no whole-function twin is known. */
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_ACTIVE_GROUP) != WV_QUERY_GROUP) {
        world_view_select_units_in_query_box(queryParams, 0);
        world_view_switch_group(screen, WV_QUERY_GROUP);
    }
}

void world_view_open_result_query_submenu(void *view) {
    u8 *widgetFlags = *(u8 **)((u8 *)view + 28);
    if (widgetFlags != NULL) {
        *widgetFlags &= ~WIDGET_FLAG_DIRTY;
    }
    get_query_state();
    if (skirmish_result_is_valid() == 0) {
        *(u8 *)((u8 *)view + WORLD_VIEW_OBJECTIVES_FLAG) = 1;
    } else {
        *(u8 *)((u8 *)view + WORLD_VIEW_OBJECTIVES_FLAG) = 0;
    }
    get_query_state();
    random_event_result_query_submenu_init();
    /* Opens the random-event result query submenu and picks the objectives flag
       from the skirmish result. NOTE (same execution): the clear-query branch of
       world_view_screen_resolve_unit_action runs the same flag-clear, query-submenu
       init and HUD-event sequence, without the objectives-flag update. */
    hud_set_effect_state_for_event(get_hud_context(), WORLD_VIEW_ACTION_SOUND_ID);
}

// Lays out all five world-view unit groups on the board: each active unit is
// placed at the running cursor by its vtable method, then the cursor's x is
// advanced by the unit's catalog width. NOTE (same execution): the five passes
// below are one loop body with only the list, count and done-flag changed.
void layout_world_view_unit_groups(void *view) {
    BoardPos cursor;
    void *unit;
    u32 i;
    void *entry;
    void *def;
    s32 width;
    make_board_pos(&cursor, 0, 0);
    cursor.x = 4;
    i = 0;
    cursor.y = 0;
    do {
        entry = *(void **)((u8 *)M2C_FIELD(view, void **, 204) + (u8)i * 4);
        unit = *(void **)entry;
        if (unit && ((u32)(M2C_FIELD(M2C_FIELD(unit, void **, 4), u8 *, 0) << 30) >> 31) == 0) {
            call_m4(unit, &cursor);
            def = M2C_FIELD(unit, void **, 4);
            if (def)
                width = M2C_FIELD(def, s16 *, 10) - M2C_FIELD(def, s16 *, 6);
            else
                width = 0;
            cursor.x += (u16)width;
        }
        i++;
    } while (i < 9);
    M2C_FIELD(view, u8 *, 188) = 1;
    cursor.x = 4;
    i = 0;
    cursor.y = 0;
    do {
        entry = *(void **)((u8 *)M2C_FIELD(view, void **, 348) + (u8)i * 4);
        unit = *(void **)entry;
        if (M2C_FIELD(entry, s32 *, 4) != 0 && unit && ((u32)(M2C_FIELD(M2C_FIELD(unit, void **, 4), u8 *, 0) << 30) >> 31) == 0) {
            call_m4(unit, &cursor);
            def = M2C_FIELD(unit, void **, 4);
            if (def)
                width = M2C_FIELD(def, s16 *, 10) - M2C_FIELD(def, s16 *, 6);
            else
                width = 0;
            cursor.x += (u16)width;
        }
        i++;
    } while (i < 20);
    M2C_FIELD(view, u8 *, 332) = 1;
    cursor.x = 4;
    i = 0;
    cursor.y = 0;
    do {
        entry = *(void **)((u8 *)M2C_FIELD(view, void **, 396) + (u8)i * 4);
        unit = *(void **)entry;
        if (M2C_FIELD(entry, s32 *, 4) != 0 && unit && ((u32)(M2C_FIELD(M2C_FIELD(unit, void **, 4), u8 *, 0) << 30) >> 31) == 0) {
            call_m4(unit, &cursor);
            def = M2C_FIELD(unit, void **, 4);
            if (def)
                width = M2C_FIELD(def, s16 *, 10) - M2C_FIELD(def, s16 *, 6);
            else
                width = 0;
            cursor.x += (u16)width;
        }
        i++;
    } while (i < 20);
    M2C_FIELD(view, u8 *, 380) = 1;
    cursor.x = 4;
    i = 0;
    cursor.y = 0;
    do {
        entry = *(void **)((u8 *)M2C_FIELD(view, void **, 252) + (u8)i * 4);
        unit = *(void **)entry;
        if (unit && ((u32)(M2C_FIELD(M2C_FIELD(unit, void **, 4), u8 *, 0) << 30) >> 31) == 0) {
            call_m4(unit, &cursor);
            def = M2C_FIELD(unit, void **, 4);
            if (def)
                width = M2C_FIELD(def, s16 *, 10) - M2C_FIELD(def, s16 *, 6);
            else
                width = 0;
            cursor.x += (u16)width;
        }
        i++;
    } while (i < 20);
    M2C_FIELD(view, u8 *, 236) = 1;
    cursor.x = 4;
    i = 0;
    cursor.y = 0;
    do {
        entry = *(void **)((u8 *)M2C_FIELD(view, void **, 300) + (u8)i * 4);
        unit = *(void **)entry;
        if (unit && ((u32)(M2C_FIELD(M2C_FIELD(unit, void **, 4), u8 *, 0) << 30) >> 31) == 0) {
            call_m4(unit, &cursor);
            def = M2C_FIELD(unit, void **, 4);
            if (def)
                width = M2C_FIELD(def, s16 *, 10) - M2C_FIELD(def, s16 *, 6);
            else
                width = 0;
            cursor.x += (u16)width;
        }
        i++;
    } while (i < 31);
    M2C_FIELD(view, u8 *, 284) = 1;
}

void make_board_pos(void *, s32, s32);
void board_pos_copy(void *, void *);
void user_list_widget_set_highlight_end(void *, void *);
/* Arrange the active units of the world-view screen into a vertical column.
 * Each unit is placed by its vtable slot-4 method at a cursor starting at (4,16),
 * its group container and paired widget are positioned in the left/next columns,
 * and the cursor's y advances by the unit's catalog width; index 3 also gets a
 * second row.  Sets the "laid out" flag at +140 when done.
 * SAME EXECUTION as layout_world_view_unit_groups: the place-unit/advance-cursor
 * body is shared; this variant starts at (4,16) and also positions widgets. */
void layout_world_view_screen_units(void *screen) {
    BoardPos cursor;
    BoardPos pos;
    u8 *group;
    u8 *widgetPtr;
    u32 i;
    void *unit;

    make_board_pos(&cursor, 4, 16);
    i = 0;
    group = (u8 *)screen + 188;
    widgetPtr = (u8 *)screen;
    for (; i < 5; i++, group += 48, widgetPtr += 4) {
        if (i != 4) {
            unit = *(void **)(*(void ***)((u8 *)screen + 156))[(u8)i];
            if (unit != 0 && (((u32) * (u8 *)(*(u8 **)((u8 *)unit + 4)) << 30) >> 31) == 0) {
                board_pos_copy(&pos, &cursor);
                pos.x = 0;
                user_list_widget_set_highlight_end(group, &pos);
                call_m4(unit, &cursor);
                pos.x = cursor.x;
                pos.y = cursor.y;
                pos.x += 8;
                {
                    void *widget = *(void **)(widgetPtr + 428);
                    call_m4(widget, &pos);
                }
                if (i == 3) {
                    pos.x = cursor.x;
                    pos.y = cursor.y;
                    pos.x = 0;
                    pos.y += 24;
                    user_list_widget_set_highlight_end((u8 *)screen + 380, &pos);
                    pos.x += 8;
                    {
                        void *widget = *(void **)((u8 *)screen + 444);
                        call_m4(widget, &pos);
                    }
                }
                {
                    void *def = *(void **)((u8 *)unit + 4);
                    s32 width = def ? (s32) * (s16 *)((u8 *)def + 8) - (s32) * (s16 *)((u8 *)def + 4) : 0;
                    cursor.y += (u16)width;
                }
            }
        }
    }
    *(u8 *)((u8 *)screen + 140) = 1;
}
#pragma optimization_level 4
/* Same execution as the original: world view screen slot 09 per-frame update / visibility handling.
 * The only remaining diff under MWCC DS/2.0/sp2p2 is an anonymous spill-slot swap between q and the
 * truncated loop index; every instruction, call and literal is otherwise byte-exact. */
void user_world_view_screen_slot_09(void *arg0) {
    s32 camera_mode_is_settled(void);
    s32 func_020e37a0(void);
    s32 entity_is_flagged(void *);
    void world_view_sweep_stalled_marker_groups(void *);
    void world_view_widget_blink_tick(void *);
    u64 get_time_ms(void);
    void world_view_advance_query_marker(void *);
    void layout_world_view_screen_units(void *);
    void user_list_items_forward_update(void *, s32, void *);
    s32 world_view_can_cast_spell(void *, s32);
    s32 world_view_can_use_item(void *, s32, s32);
    s32 world_view_entry_marker_id(void *, s32, s32);
    s32 is_secondary_flag_set(void);
    s32 func_0208727c(void *);
    void world_view_group_forward_update(void *, s32, void *);
    void dialog_overlay_close_panel(void);
    void user_achievements_top_screen_slot_09(void *);
    struct Pair {
        u8 a, b;
    };
    struct Bits {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 pad : 3;
        u8 b5 : 1;
    };
    u8 *base = (u8 *)arg0, *state;
    s32 flag = 1;
    u32 idx;
    u8 *q;
    u8 *p;
    u32 i, j;
    void **entry;
    void *obj;
    u64 now;
    if (camera_mode_is_settled() != 0 && base[556] == 0) {
        state = *(u8 **)(base + 28);
        {
            s32 mismatch = 0;
            if (state != 0) {
                mismatch = (((struct Bits *)state)->b1 ^ data_02151344[0]) ? flag : 0;
            }
            switch (mismatch) {
            case 0:
                break;
            default:
                flag = 0;
                break;
            }
        }
    }
    if (flag != 0) {
        if (camera_mode_is_settled() != 0 && base[556] == 0) {
            func_020e37a0();
            if (entity_is_flagged(data_021580b8) == 0) {
                obj = data_021580b8;
                ((void (*)(void *, s32, void *))(*(void ***)obj)[3])(obj, ((u32)(*(u8 **)(base + 28))[0] << 26) >> 31, arg0);
                return;
            }
        }
    } else {
        world_view_sweep_stalled_marker_groups(arg0);
        world_view_widget_blink_tick(base + 60);
        now = get_time_ms();
        if (now - *(u64 *)(base + 508) < 7500)
            world_view_advance_query_marker(arg0);
        else if (entity_is_flagged(*(void **)(base + 504)) == 0) {
            obj = *(void **)(base + 504);
            **(u8 **)((u8 *)obj + 4) |= 2;
            base[472]--;
        }
        if (entity_is_flagged(*(void **)(base + 484)) == 0) {
            now = get_time_ms();
            if (*(u64 *)(base + 488) < now) {
                obj = *(void **)(base + 484);
                **(u8 **)((u8 *)obj + 4) |= 2;
            }
        }
        state = *(u8 **)(base + 28);
        if (((struct Bits *)state)->b5)
            layout_world_view_screen_units(arg0);
        if (base[141] == 0) {
            user_list_items_forward_update(base + 140, ((struct Bits *)*(u8 **)(base + 28))->b5, arg0);
            for (i = 0, p = base, q = base + 624; i < 5; i++, p += 48, q = ((u8 *)q) + 56) {
                if (p[189] == 0) {
                    if ((u32)(i - 1) <= 3) {
                        for (j = 0; j < (u8) * (u32 *)(p + 208); j++) {
                            entry = *(void ***)(p + 204);
                            obj = entry[(u8)j];
                            if (obj != 0 && *(void **)((u8 *)obj + 4) != 0 && *(void **)obj != 0 && entity_is_flagged(*(void **)obj) == 0) {
                                if (i == 2) {
                                    s32 res = world_view_can_cast_spell(arg0, (s32) * (void **)((u8 *)obj + 4));
                                    if (res != 0)
                                        ((struct Bits *)*(void **)((u8 *)*(void **)obj + 4))->b0 = 0;
                                    else
                                        ((struct Bits *)*(void **)((u8 *)*(void **)obj + 4))->b0 = 1;
                                } else {
                                    s32 res = world_view_can_use_item(arg0, (s32) * (void **)((u8 *)obj + 4), i == 1);
                                    if (res != 0) {
                                        idx = (u8)i;
                                        res = world_view_entry_marker_id(arg0, idx, (u8)j);
                                        if (res != 37 && is_secondary_flag_set() != 0)
                                            ((struct Bits *)*(void **)((u8 *)*(void **)obj + 4))->b0 = 0;
                                        else
                                            ((struct Bits *)*(void **)((u8 *)*(void **)obj + 4))->b0 = 1;
                                    } else {
                                        ((struct Bits *)*(void **)((u8 *)*(void **)obj + 4))->b0 = 1;
                                    }
                                }
                            }
                        }
                    } else if (i == 0) {
                        obj = **(void ***)(*(void **)(base + 204) + 28);
                        if (obj != 0 && entity_is_flagged(obj) == 0) {
                            struct Pair pair = *(struct Pair *)g_selected_board_pos;
                            u8 *res = (u8 *)func_0208727c(&pair);
                            if (res != 0 && res[558] != 100)
                                ((struct Bits *)*(void **)((u8 *)obj + 4))->b0 = 1;
                            else
                                ((struct Bits *)*(void **)((u8 *)obj + 4))->b0 = 0;
                        }
                        obj = **(void ***)(*(void **)(base + 204));
                        if (obj != 0 && entity_is_flagged(obj) == 0) {
                            struct Pair pair = *(struct Pair *)g_selected_board_pos;
                            u8 *res = (u8 *)func_0208727c(&pair);
                            if (res != 0 && res[558] != 100)
                                ((struct Bits *)*(void **)((u8 *)obj + 4))->b0 = 1;
                            else
                                ((struct Bits *)*(void **)((u8 *)obj + 4))->b0 = 0;
                        }
                    }
                    world_view_group_forward_update(q, ((struct Bits *)*(u8 **)(base + 28))->b5, arg0);
                }
            }
        }
        dialog_overlay_close_panel();
        func_020e37a0();
        user_achievements_top_screen_slot_09(arg0);
        **(u8 **)(base + 28) &= ~32;
    }
}
void world_view_begin_query_selection(void *screen) {
    u8 *flags = M2C_FIELD(screen, u8 **, WV_SEL_FLAG_OBJ);
    void *cursor;

    /* Enter world-view query/drag selection: drop the screen's selection dirty flag,
     * set its query-mode byte, lazily allocate and reset the query cursor, then
     * refresh the field highlight window when a field scene is active. SAME EXECUTION:
     * the lazy-create prefix matches unit_query_is_active and query_cursor_prepare, and the
     * paired leave half is world_view_end_query_selection; no whole-function twin. */
    if (flags != NULL) {
        *flags &= ~WIDGET_FLAG_DIRTY;
    }
    M2C_FIELD(screen, u8 *, WORLD_VIEW_QUERY_MODE_FLAG) = 1;
    if (g_drag_manager == NULL) {
        cursor = effect_alloc(QUERY_CURSOR_EFFECT_SIZE, &g_query_cursor_alloc_tag, QUERY_CURSOR_EFFECT_ID);
        if (cursor != NULL) {
            cursor = drag_manager_init();
        }
        g_drag_manager = cursor;
    }
    query_cursor_reset_state(g_drag_manager);
    if (gp_field_state != 0) {
        field_refresh_query_window();
    }
}

void world_view_end_query_selection(void *screen) {
    u8 *flags;

    /* Leave world-view query/drag selection: raise the screen's repaint flag, clear its
     * query-mode byte and refresh the field highlight window when a field scene is active.
     * SAME EXECUTION: the enter half is world_view_begin_query_selection (same offsets and
     * field-refresh tail with the inverse flag changes); no byte-identical whole-function twin. */
    flags = M2C_FIELD(screen, u8 **, WV_SEL_FLAG_OBJ);
    if (flags != NULL) {
        *flags |= WIDGET_FLAG_DIRTY;
    }
    M2C_FIELD(screen, s8 *, WORLD_VIEW_QUERY_MODE_FLAG) = 0;
    if (gp_field_state != 0) {
        field_refresh_query_window();
    }
}

/*
 * Run a widget action (start_ui_widget) on the UI widget bound to `slot`.
 * Slots 0-2 are three widgets hung off one container; 3-22, 23-31 and 33-63
 * index the widget tables at UI-state offsets 348, 204 and 300; 32 is a
 * single widget at 252+72; slots >= 64 fall through to animate_world_view_widgets
 * (the world-view widget dispatcher).
 *
 * Same-execution siblings: snap_ui_widget_slot uses this exact slot->widget switch
 * but calls finish_ui_widget / finish_world_view_widgets instead of start_ui_widget /
 * animate_world_view_widgets; the leaf pairs (start_ui_widget <-> finish_ui_widget and
 * animate_world_view_widgets <-> finish_world_view_widgets) are the same actions for the two variants.
 */
void activate_ui_widget_slot(void *uiState, int slot, int mode, int duration) {
    void start_ui_widget(int, int, int, int, int);
    void animate_world_view_widgets(int, int, int, int);
    int *entry;
    int widget;
    switch (slot) {
    case 0:
        start_ui_widget(**(int **)((char *)*(int *)((char *)uiState + 156) + 12), 5, mode, duration, 50);
        start_ui_widget(*(int *)((char *)uiState + 440), 5, mode, duration, 50);
        return;
    case 1:
        start_ui_widget(**(int **)*(int **)((char *)uiState + 156), 5, mode, duration, 50);
        start_ui_widget(*(int *)((char *)uiState + 428), 5, mode, duration, 50);
        return;
    case 2:
        start_ui_widget(**(int **)((char *)*(int *)((char *)uiState + 156) + 8), 5, mode, duration, 50);
        start_ui_widget(*(int *)((char *)uiState + 436), 5, mode, duration, 50);
        return;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        entry = *(int **)((char *)*(int *)((char *)uiState + 348) + ((unsigned char)(slot - 3) * 4));
        if (entry && (widget = *entry))
            start_ui_widget(widget, 5, mode, duration, 50);
        return;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
        entry = *(int **)((char *)*(int *)((char *)uiState + 204) + ((unsigned char)(slot - 23) * 4));
        if (entry && (widget = *entry))
            start_ui_widget(widget, 5, mode, duration, 50);
        return;
    case 32:
        entry = *(int **)((char *)*(int *)((char *)uiState + 252) + 72);
        if (entry && (widget = *entry))
            start_ui_widget(widget, 5, mode, duration, 50);
        return;
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
        entry = *(int **)((char *)*(int *)((char *)uiState + 300) + ((unsigned char)(slot - 33) * 4));
        if (entry && (widget = *entry))
            start_ui_widget(widget, 5, mode, duration, 50);
        return;
    default:
        animate_world_view_widgets(*(int *)((char *)uiState + 136), slot, mode, duration);
    }
}

void func_020dd708(void *arg0) {
s32 camera_mode_is_settled(void); s32 update_target_cursor(void); s32 entity_is_flagged(void*); void world_view_sweep_stalled_marker_groups(void*); void world_view_widget_blink_tick(void*); u64 get_time_ms(void); void world_view_advance_query_marker(void*); void layout_world_view_screen_units(void*); void user_list_items_forward_update(void*,s32,void*); s32 world_view_can_cast_spell(void*,s32); s32 world_view_can_use_item(void*,s32,s32); s32 world_view_entry_marker_id(void*,s32,s32); s32 is_secondary_flag_set(void); s32 get_selected_unit(void*); void world_view_group_forward_update(void*,s32,void*); void dialog_overlay_close_panel(void); void func_020e1bf4(void*);
struct Pair { u8 a,b; }; struct Bits { u8 b0:1; u8 b1:1; u8 pad:3; u8 b5:1; }; u8 *base=(u8*)arg0,*state; s32 flag=1; u32 i,j; u8 *q, *p; void **entry; void *obj; u64 now;
if(camera_mode_is_settled()!=0&&base[556]==0){state=*(u8**)(base+28);{ s32 mismatch=0; if(state!=0){ mismatch = (((struct Bits*)state)->b1 ^ data_02151344[0]) ? flag : 0; } switch(mismatch) { case 0: break; default: flag=0; break; } }}
if(flag!=0){if(camera_mode_is_settled()!=0&&base[556]==0){update_target_cursor();if(entity_is_flagged(data_021580b8)==0){obj=data_021580b8;((void(*)(void*,s32,void*))(*(void***)obj)[3])(obj,((u32)(*(u8**)(base+28))[0]<<26)>>31,arg0);return;}}}
else {world_view_sweep_stalled_marker_groups(arg0);world_view_widget_blink_tick(base+60);now=get_time_ms();
if(now-*(u64*)(base+508)<7500)world_view_advance_query_marker(arg0);else if(entity_is_flagged(*(void**)(base+504))==0){obj=*(void**)(base+504);**(u8**)((u8*)obj+4)|=2;base[472]--;}
if(entity_is_flagged(*(void**)(base+484))==0){now=get_time_ms();if(*(u64*)(base+488)<now){obj=*(void**)(base+484);**(u8**)((u8*)obj+4)|=2;}}
state=*(u8**)(base+28);if(((struct Bits*)state)->b5)layout_world_view_screen_units(arg0);
if(base[141]==0){user_list_items_forward_update(base+140,((struct Bits*)*(u8**)(base+28))->b5,arg0);for(i=0,p=base,q=base+624;i<5;i++,p+=48,q+=56){if(p[189]==0){
if((u32)(i-1)<=3){for(j=0;j<(u8)*(u32*)(p+208);j++){entry=*(void***)(p+204);obj=entry[(u8)j];if(obj!=0&&*(void**)((u8*)obj+4)!=0&&*(void**)obj!=0&&entity_is_flagged(*(void**)obj)==0){
if(i==2){s32 res=world_view_can_cast_spell(arg0,(s32)*(void**)((u8*)obj+4));if(res!=0)((struct Bits*)*(void**)((u8*)*(void**)obj+4))->b0=0;else ((struct Bits*)*(void**)((u8*)*(void**)obj+4))->b0=1;}
else {s32 res=world_view_can_use_item(arg0,(s32)*(void**)((u8*)obj+4),i==1);if(res!=0){res=world_view_entry_marker_id(arg0,(u8)i,(u8)j);if(res!=37&&is_secondary_flag_set()!=0)((struct Bits*)*(void**)((u8*)*(void**)obj+4))->b0=0;else ((struct Bits*)*(void**)((u8*)*(void**)obj+4))->b0=1;}else {((struct Bits*)*(void**)((u8*)*(void**)obj+4))->b0=1;}}}}}
else if(i==0){obj=**(void***)(*(void**)(base+204)+28);if(obj!=0&&entity_is_flagged(obj)==0){struct Pair pair=*(struct Pair*)g_selected_board_pos; u8 *res=(u8*)get_selected_unit(&pair);if(res!=0&&res[558]!=100)((struct Bits*)*(void**)((u8*)obj+4))->b0=1;else ((struct Bits*)*(void**)((u8*)obj+4))->b0=0;}
obj=**(void***)(*(void**)(base+204));if(obj!=0&&entity_is_flagged(obj)==0){struct Pair pair=*(struct Pair*)g_selected_board_pos; u8 *res=(u8*)get_selected_unit(&pair);if(res!=0&&res[558]!=100)((struct Bits*)*(void**)((u8*)obj+4))->b0=1;else ((struct Bits*)*(void**)((u8*)obj+4))->b0=0;}}
world_view_group_forward_update(q,((struct Bits*)*(u8**)(base+28))->b5,arg0);}}}
dialog_overlay_close_panel();update_target_cursor();func_020e1bf4(arg0);**(u8**)(base+28)&=~32;}
}
