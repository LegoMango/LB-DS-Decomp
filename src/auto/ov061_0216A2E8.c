/* 3 functions from 0x0216A2E0 to 0x0216A718 (ov061), found by ds-decomp. */
/* Overlay 061 scene setup and event dispatcher: a scripted UI/event sequence with hidden panels and timed text cues. */
#include "common.h"

/* Source alias: the game's symbol keeps its original name for byte-exact linking;
 * this name makes the registration below readable. */
#define ov061_overlay_entry func_ov061_0216a2e0

#pragma thumb on

void func_ov061_0216a2e0(void);
#pragma thumb on

#pragma cplusplus on
struct Ov061Class {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(s32);
};
#pragma cplusplus reset
#pragma cplusplus on
/* Likely name: overlay_event_dispatch
 * Overlay 061 event dispatcher: a linear scripted UI/cutscene sequence.  Like
 * every overlay dispatcher (ov000_event_dispatch .. func_ov0xx_0216a2e8) it
 * switches on eventId to drive sprites/messages through g_script_sprite_manager
 * and cues through g_script_event_queue, then passes the event to the shared
 * default handler user_map_apply_floor_events.
 *
 *  0                 initial setup: arm timer 2500, set team flag, hide panels
 *                    10/16/19/11/22.
 *  1                 create sprite 133 with animation 1080, place text 1080,
 *                    jump to event 140.
 *  140/147           if the step is not done: text 1094/1169 + sound, else
 *                    schedule event 135/143.
 *  136/144           if not done: restore panels, then text 1094/1169 + sound.
 *  135/137/138/139   opening chain: text 1106/1133/1166 and panel changes,
 *                    scheduling 136/138/139.
 *  133               restore panels, create sprite 134 with animation 1083,
 *                    jump to event 147.
 *  143/145/148       closing chain: text 1106/1136 and panel changes,
 *                    scheduling 144.
 *  134               restore panels, call the overlay's virtual v7(2), create
 *                    sprite 132 with animation 1854.
 *  132               finish the sequence.  150 hide the final overlay.
 *
 * Same execution: several cases share one body with only ids/animations
 * differing - 1 and 133 (spawn sprite + text + jump), 140 and 147 (conditional
 * text), 136 and 144 (conditional panel restore + text), 135 and 143, 137 and
 * 145.  The five-line panel-restore block
 * (snap_active_ui_widget_slot/scripting_macros_clear_select_notify/scripting_macros_clear_step_records/selection_clear_for_category) recurs verbatim in
 * cases 136/139/133/144/148/134, and every animBufN is the same scratch
 * message-position buffer, duplicated once per case. */
extern "C" void func_ov061_0216a2e8(void *self, s32 eventId) {
    void *user_map_apply_floor_events(void *, s32);
    s32 create_units_objective_descriptor(s32, s32, s32, s32, s32, s32);
    s32 destroy_marked_units_objective_descriptor(s32, s32, s32, s32);
    void script_show_team_won_message(void);
    void script_set_team_state_flag_a(s32, s32);
    void script_sprite_add(s32, s32, s32);
    void scripting_macros_set_team_dir_effect_value(s32, s32);
    void clear_game_flag_thunk(s32);
    void selection_watcher_arm_kind38_event(s32);
    void selection_panel_set_result_cursor(void);
    void show_message(s32, void *, s32);
    void make_board_pos(void *, s32, s32);
    s32 count_selected_units_on_team_by_category(s32, s32);
    void func_02049550(s32, s32, s32, s32);
    void schedule_script_event(s32, s32, s32, s32, s32, s32);
    void snap_active_ui_widget_slot(s32);
    void scripting_macros_clear_select_notify(void);
    void scripting_macros_clear_step_records(void);
    void selection_clear_for_category(s32, s32);
    void set_flag_and_refresh_selection_thunk(s32);
    void animate_active_ui_widget_slot(s32);
    void scripting_macros_step_create_value4(s32, s32);
    void scripting_macros_set_select_notify(s32);
    void scripting_macros_step_create_value12(s32, s32);
    void selection_watcher_add(s32, s32, s32);
    void script_sprite_set_hidden_by_category(s32, s32, s32);
    void selection_panel_cancel(s32);
    void selection_watcher_release_menu38_handle(void);
    extern s32 g_script_sprite_manager, g_script_event_queue;
    s32 animBuf0[2], animBuf1[2], animBuf2[2], animBuf3[2], animBuf4[2], animBuf5[2], animBuf6[2], animBuf7[2], animBuf8[2], animBuf9[2],
        animBuf10[2], animBuf11[2];
    s32 spriteMgr;
    switch (eventId) {
    case 0:
        scripting_macros_set_team_dir_effect_value(0, 2500);
        script_set_team_state_flag_a(1, 1);
        clear_game_flag_thunk(10);
        clear_game_flag_thunk(16);
        clear_game_flag_thunk(19);
        clear_game_flag_thunk(11);
        clear_game_flag_thunk(22);
        break;
    case 1:
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, create_units_objective_descriptor(133, 1080, 0, 16, 1, 0), 0);
        make_board_pos(animBuf0, 0, 0);
        show_message(1080, animBuf0, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(140);
        break;
    case 140:
        if (!count_selected_units_on_team_by_category(0, 1)) {
            make_board_pos(animBuf1, 0, 0);
            show_message(1094, animBuf1, 9999000);
            func_02049550(135, 0, 1, 1);
        } else
            schedule_script_event(g_script_event_queue, 135, 100, 0, 0, 0);
        break;
    case 136:
        if (!count_selected_units_on_team_by_category(0, 1)) {
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(9);
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            selection_clear_for_category(0, 1);
            make_board_pos(animBuf2, 0, 0);
            show_message(1094, animBuf2, 9999000);
            func_02049550(135, 0, 1, 1);
        }
        break;
    case 135:
        make_board_pos(animBuf3, 0, 0);
        show_message(1106, animBuf3, 9999000);
        set_flag_and_refresh_selection_thunk(10);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(9);
        set_flag_and_refresh_selection_thunk(10);
        scripting_macros_step_create_value4(137, 3);
        scripting_macros_set_select_notify(136);
        break;
    case 137:
        make_board_pos(animBuf4, 0, 0);
        show_message(1133, animBuf4, 9999000);
        scripting_macros_step_create_value12(138, 6);
        break;
    case 138:
        make_board_pos(animBuf5, 0, 0);
        show_message(1166, animBuf5, 9999000);
        selection_watcher_add(139, 0, 20);
        script_sprite_set_hidden_by_category(g_script_sprite_manager, 139, 1);
        break;
    case 139:
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(9);
        scripting_macros_clear_select_notify();
        scripting_macros_clear_step_records();
        selection_clear_for_category(0, 1);
        selection_panel_cancel(1);
        break;
    case 133:
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(9);
        scripting_macros_clear_select_notify();
        scripting_macros_clear_step_records();
        selection_clear_for_category(0, 1);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, create_units_objective_descriptor(134, 1083, 0, 20, 1, 0), 0);
        make_board_pos(animBuf6, 0, 0);
        show_message(1083, animBuf6, 9999000);
        selection_panel_set_result_cursor();
        selection_watcher_arm_kind38_event(147);
        break;
    case 147:
        if (!count_selected_units_on_team_by_category(0, 16)) {
            make_board_pos(animBuf7, 0, 0);
            show_message(1169, animBuf7, 9999000);
            func_02049550(143, 0, 16, 1);
        } else
            schedule_script_event(g_script_event_queue, 143, 100, 0, 0, 0);
        break;
    case 144:
        if (!count_selected_units_on_team_by_category(0, 16)) {
            snap_active_ui_widget_slot(0);
            snap_active_ui_widget_slot(19);
            scripting_macros_clear_select_notify();
            scripting_macros_clear_step_records();
            selection_clear_for_category(0, 16);
            make_board_pos(animBuf8, 0, 0);
            show_message(1169, animBuf8, 9999000);
            func_02049550(143, 0, 16, 1);
        }
        break;
    case 143:
        set_flag_and_refresh_selection_thunk(16);
        make_board_pos(animBuf9, 0, 0);
        show_message(1106, animBuf9, 9999000);
        scripting_macros_step_create_value4(145, 3);
        animate_active_ui_widget_slot(0);
        animate_active_ui_widget_slot(19);
        scripting_macros_set_select_notify(144);
        break;
    case 145:
        make_board_pos(animBuf10, 0, 0);
        show_message(1136, animBuf10, 9999000);
        scripting_macros_step_create_value12(148, 16);
        break;
    case 148:
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(19);
        scripting_macros_clear_select_notify();
        scripting_macros_clear_step_records();
        selection_panel_cancel(1);
        selection_clear_for_category(0, 16);
        break;
    case 134:
        snap_active_ui_widget_slot(0);
        snap_active_ui_widget_slot(19);
        scripting_macros_clear_select_notify();
        scripting_macros_clear_step_records();
        selection_clear_for_category(0, 16);
        set_flag_and_refresh_selection_thunk(22);
        ((Ov061Class *)self)->v7(2);
        set_flag_and_refresh_selection_thunk(19);
        set_flag_and_refresh_selection_thunk(11);
        spriteMgr = g_script_sprite_manager;
        script_sprite_add(spriteMgr, destroy_marked_units_objective_descriptor(132, 1854, 9, 20), 0);
        make_board_pos(animBuf11, 0, 0);
        show_message(1854, animBuf11, 4000);
        break;
    case 132:
        script_show_team_won_message();
        break;
    default:
        break;
    case 150:
        selection_panel_cancel(1);
        selection_watcher_release_menu38_handle();
        break;
    }
    user_map_apply_floor_events(self, eventId);
}
#pragma cplusplus reset

/* Install overlay 061's event entry thunk as the active overlay handler through
 * overlay_entry_point_set. The intended name of this thunk is ov061_overlay_register.
 * NOTE (same execution): every ovNNN_overlay_register veneer (e.g.
 * ov000_overlay_register, ov047_overlay_register) runs this same one-call
 * sequence, each passing its own overlay's entry thunk. */
void func_ov061_0216a708(void) {
    overlay_entry_point_set(&ov061_overlay_entry);
}
