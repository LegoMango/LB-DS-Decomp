/* 5 functions from 0x020DBD0C to 0x020DC298 (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
void setup_world_view_build_unit();
int is_flag_set(int);
#pragma thumb on
void func_020de1d0(void *, void *, int, ...);
#pragma thumb on
#pragma thumb on
#pragma thumb on
/* World-view top-screen setup dispatched for a selected unit of kind 16: builds the unit,
 * then reveals/hides widget group +32 (global flag 21) and group +24 (global flag 29) and
 * binds the unit into two top-screen rows. Same execution as func_020dbe54 (kind 12) -
 * the two targets are byte-identical. */
void setup_world_view_unit_kind16(void *screen, void *unit) {
    void setup_world_view_build_unit();
    s32 is_flag_set(s32);
    void func_020de1d0(void *, void *, int, ...);
    volatile u8 *state;
    void *group;
    s32 flag;

    setup_world_view_build_unit();
    flag = is_flag_set(WV_FLAG_SHOW_GROUP_32);
    group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_32), void **, 0);
    if (flag) {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    flag = is_flag_set(WV_FLAG_SHOW_GROUP_24);
    group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_24), void **, 0);
    if (flag) {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state &= ~WIDGET_STATE_HIDDEN;
    } else {
        state = M2C_FIELD(group, volatile u8 **, WV_WIDGET_STATE);
        *state |= WIDGET_STATE_HIDDEN;
    }
    func_020de1d0(screen, unit, 6, 16, 16, 10, 0);
    func_020de1d0(screen, unit, 5, 19, 19, 16, 0);
}
u32 GetTextBuffer(void);
u32 create_menu_entry(u32, u32, void *, void *, void *, u32);
void *get_game_settings_record(void);
void *get_query_state(void);
void query_cursor_prepare(void);
void menu_tree_node_activate(u32, u32);
void selection_panel_cancel(u32);
extern u32 data_0214f19c;
extern u8 data_0214f448;
extern u32 func_020d99a4;
/* Opens or closes the world-view screen's query overlay. A zero mode destroys the
 * query effect manager and dispatches dialog event 0; any other mode lazily creates
 * the two query menu handles, resets the objectives-menu flag, activates the widget
 * at +136, marks the screen dirty and mirrors the options cursor byte.
 * Same execution as user_options_reload_settings's options-byte copy into its own screen. */
s32 user_world_view_screen_slot_12(void *screen, s32 mode) {
    u8 *dirtyFlag;

    if (mode == 0) {
        query_cursor_prepare();
        selection_panel_cancel(0);
    } else {
        if (*(u32 *)((u8 *)screen + WORLD_VIEW_QUERY_HANDLE_0) == 0 && *(u8 *)((u8 *)get_query_state() + QUERY_STATE_ACTIVE) != 0) {
            *(u32 *)((u8 *)screen + WORLD_VIEW_QUERY_HANDLE_0) = create_menu_entry(GetTextBuffer(), 4, &func_020d99a4, screen, &g_world_view_effect_owner, 2996);
        }
        if (*(u32 *)((u8 *)screen + WORLD_VIEW_QUERY_HANDLE_1) == 0 && *(u8 *)((u8 *)get_query_state() + QUERY_STATE_ACTIVE) != 0) {
            *(u32 *)((u8 *)screen + WORLD_VIEW_QUERY_HANDLE_1) = create_menu_entry(GetTextBuffer(), 11, &func_020d99a4, screen, &g_world_view_effect_owner, 3007);
        }
        *(u8 *)((u8 *)screen + WORLD_VIEW_OBJECTIVES_FLAG) = 0;
        menu_tree_node_activate(*(u32 *)((u8 *)screen + WORLD_VIEW_QUERY_WIDGET), 1);
        dirtyFlag = *(u8 **)((u8 *)screen + WV_SEL_FLAG_OBJ);
        *dirtyFlag |= WV_SEL_DIRTY;
        g_world_view_cursor_gate = *(u8 *)((u8 *)get_game_settings_record() + 2);
    }
    return 1;
}

/* World-view top-screen setup for a selected unit of kind 12: builds the shared unit
 * view, shows widget group +32 or +24 according to global flags 21/29, then binds the
 * unit into two screen rows.  NOTE (same execution): byte-identical twin of
 * func_020dbd0c (the kind-16 setup) - both run this exact flag-gated group toggle and
 * func_020de1d0 pair. */
void setup_world_view_unit_kind12(void *screen, void *unit) {
    void setup_world_view_build_unit();
    s32 is_flag_set(s32);
    void func_020de1d0(void *, void *, int, ...);
    void *widget;
    volatile u8 *widgetState;
    int flagSet;

    setup_world_view_build_unit();
    flagSet = is_flag_set(WV_FLAG_SHOW_GROUP_32);
    widget = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_32), void **, 0);
    if (flagSet) {
        widgetState = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *widgetState &= ~WIDGET_STATE_HIDDEN;
    } else {
        widgetState = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *widgetState |= WIDGET_STATE_HIDDEN;
    }
    flagSet = is_flag_set(WV_FLAG_SHOW_GROUP_24);
    widget = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_24), void **, 0);
    if (flagSet) {
        widgetState = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *widgetState &= ~WIDGET_STATE_HIDDEN;
    } else {
        widgetState = M2C_FIELD(widget, volatile u8 **, WV_WIDGET_STATE);
        *widgetState |= WIDGET_STATE_HIDDEN;
    }
    func_020de1d0(screen, unit, 6, 16, 16, 10, 0);
    func_020de1d0(screen, unit, 5, 19, 19, 16, 0);
}

/* Reveals every world-view widget, then hides the groups whose global flags are clear;
 * for build-capable unit kinds (13..15) it also fills one or two screen rows from the
 * selected unit. Same execution as the other per-kind world-view setups that share the
 * flag-gated widget-toggle tail (setup_world_view_unit_kind16, setup_world_view_unit_kind12, setup_world_view_unit_kind7,
 * func_020dc004); unlike them it leaves the build-panel visible for finished units. */
void setup_world_view_build_unit(void *screen, void *unit) {
    u32 unit_info_build_kind_index(void *);
    s32 unit_has_action_type(void *, s32);
    void show_all_world_view_widgets();
    s32 screen_mode;
    void *group;
    volatile u8 *widget_flags;
    s32 flag_set;
    u8 unit_kind;
    show_all_world_view_widgets();
    if (unit && M2C_FIELD(unit, u8 *, SIM_ENT_BUILD_PROGRESS) != SIM_ENT_BUILD_PROGRESS_FULL) {
        flag_set = is_flag_set(21);
        group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_32), void **, 0);
        if (flag_set) {
            widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
            *widget_flags &= ~WIDGET_STATE_HIDDEN;
        } else {
            widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
            *widget_flags |= WIDGET_STATE_HIDDEN;
        }
    }
    flag_set = is_flag_set(22);
    group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_28), void **, 0);
    if (flag_set) {
        widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
        *widget_flags &= ~WIDGET_STATE_HIDDEN;
    } else {
        widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
        *widget_flags |= WIDGET_STATE_HIDDEN;
    }

    unit_kind = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    switch (unit_kind) {
    case 13:
    case 14:
    case 15:
        flag_set = is_flag_set(21);
        group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_32), void **, 0);
        if (flag_set) {
            widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
            *widget_flags &= ~WIDGET_STATE_HIDDEN;
        } else {
            widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
            *widget_flags |= WIDGET_STATE_HIDDEN;
        }

        if (M2C_FIELD(unit, u8 *, SIM_ENT_BUILD_PROGRESS) == SIM_ENT_BUILD_PROGRESS_FULL && unit_has_action_type(unit, 23) == 0) {
            flag_set = is_flag_set(24);
            group = M2C_FIELD(M2C_FIELD(M2C_FIELD(screen, void **, WV_WIDGET_GROUPS), void **, WV_GROUP_0), void **, 0);
            if (flag_set) {
                widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
                *widget_flags &= ~WIDGET_STATE_HIDDEN;
            } else {
                widget_flags = M2C_FIELD(group, volatile u8 **, WIDGET_PTR);
                *widget_flags |= WIDGET_STATE_HIDDEN;
            }
        }
        if (unit_info_build_kind_index(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO)) < 2U) {
            screen_mode = 13;
            if (unit_info_build_kind_index(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO)) == 1)
                screen_mode = 14;
            func_020de1d0(screen, unit, screen_mode, 4, 20, 18, 0);
        }
        break;
    }
}

void show_all_world_view_widgets(void);
void *unit_info_is_plain_nonusable(void *);
void *get_unit_stats_entry(int);
void array_u8_init(void *, int);
void unit_info_collect_kinds(void *, void *);
void *getInputFlags(void);
void byte_vector_dtor(void *);
extern u8 data_0214eecc[];
extern u32 g_debug_spell_name_and_idx[];
extern u32 data_0214f120[];
/* Same execution as the original. getInputFlags and func_020092a8 are the same
 * function (identical execution), as are byte_vector_dtor and func_020edff8;
 * the original's alias names are used here so the game links. */
void func_020dc004(void *arg0, void *arg1) {
    u8 slot; s32 cond; void *c; volatile u8 *p; void *obj; u8 local[20]; s32 flag; s32 m1; s32 m2; s32 m3; s32 m4; volatile void *entry; s32 kind; s32 idx; u8 wrapidx; u8 i; s32 *counter;
    func_020dbb58();
    cond = func_020e3d3c(24);
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 0), void **, 0);
    if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    cond = func_020e3d3c(30);
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 8), void **, 0);
    if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    obj = M2C_FIELD(arg1, void **, 352);
    if (unit_info_is_plain_nonusable(obj)) {
        cond = func_020e3d3c(26);
        c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 16), void **, 0);
        if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    } else if (M2C_FIELD(arg1, s32 *, 260) > 0) {
        cond = func_020e3d3c(26);
        c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 20), void **, 0);
        if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    }
    cond = func_020e3d3c(20);
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 12), void **, 0);
    if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    cond = func_020e3d3c(21);
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 32), void **, 0);
    if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    obj = M2C_FIELD(arg1, void **, 352);
    if (M2C_FIELD(M2C_FIELD(obj, void **, 8), u8 *, 92)) goto cleanup;
    func_020ede7c(local, 1);
    unit_info_collect_kinds(obj, local);
    flag = 0;
    i = 0;
    if (M2C_FIELD(local, s32 *, 8) <= 0) goto afterloop;
    counter = (s32 *)data_0214eecc;
    m1 = 2; m2 = 2; m3 = 2; m4 = 2;
loop:
    kind = ((u8 *)M2C_FIELD(local, void **, 4))[i];
    if (kind == 3) goto inc;
    entry = func_02002af8(kind < 35 ? kind : 34);
    slot = M2C_FIELD((void *)entry, u8 *, 1);
    if (!func_020e3d3c(28)) goto inc;
    if (M2C_FIELD(func_020092a8(), u8 *, 28) && !flag) {
        if (counter[1] >= 35) counter[1] = 34;
        idx = counter[1];
        wrapidx = (u8)(idx - 1);
        c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 300), void **, wrapidx * 4), void **, 0);
        p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~m1;
        c = M2C_FIELD(M2C_FIELD(arg0, void **, 300), void **, wrapidx * 4);
        M2C_FIELD(c, s32 *, 4) = idx;
        c = M2C_FIELD(c, void **, 0);
        p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~m2;
        g_debug_spell_name_and_idx[1] = idx;
        g_debug_spell_name_and_idx[0] = data_0214f120[idx - 1];
        idx++;
        counter[1] = idx;
        if (idx == 35) { counter[1] = 2; flag = 1; goto inc; }
    }
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 300), void **, slot * 4), void **, 0);
    p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~m3;
    c = M2C_FIELD(M2C_FIELD(arg0, void **, 300), void **, slot * 4);
    M2C_FIELD(c, void **, 4) = entry;
    c = M2C_FIELD(c, void **, 0);
    p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~m4;
inc:
    i++;
    if (i < M2C_FIELD(local, s32 *, 8)) goto loop;
afterloop:
    cond = func_020e3d3c(27);
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 4), void **, 0);
    if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 28), void **, 0);
    p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2;
    func_020edff8(local);
    return;
cleanup:
    cond = func_020e3d3c(22);
    c = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 204), void **, 28), void **, 0);
    if (cond) { p = M2C_FIELD(c, volatile u8 **, 4); *p &= ~2; } else { p = M2C_FIELD(c, volatile u8 **, 4); *p |= 2; }
}
