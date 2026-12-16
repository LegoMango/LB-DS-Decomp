/* 31 functions from 0x020E4370 to 0x020E52C4 (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
class E484cObject {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8(s32);
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual s32 slot12(s32);
};
#pragma cplusplus off

void set_widget_panel_text(void *arg0);
void ui_manager_data_load_callback(M2C_UNK arg0, M2C_UNK arg1);
void text_overlay_set_icons(s32 arg0, s32 arg1);
s32 callback_entry_create(M2C_UNK *arg0, M2C_UNK arg1, M2C_UNK arg2);
M2C_UNK file_info_text_effect_create(M2C_UNK arg0, s32 arg1, M2C_UNK *arg2, s32 arg3, s32 arg4);
M2C_UNK text_load_from_string(M2C_UNK *arg0, M2C_UNK *arg1);
s32 text_free(void *arg0);
extern M2C_UNK g_widget_manager;

#pragma thumb on

void ui_manager_clear_deferred_widgets(void) {
    M2C_UNK gfx_list_clear(M2C_UNK *);
    extern M2C_UNK g_widget_manager;
    extern M2C_UNK g_ui_gfx_list;
    void **deferred = M2C_FIELD(&g_widget_manager, void ***, UI_MANAGER_DEFERRED_LIST);
    /* Drain the manager's deferred widget-functor list by calling vtable slot 1 on
     * each node until empty, then clear the UI gfx list.
     * SAME EXECUTION: ui_manager_reset drains this same +80 list and clears the
     * same gfx list; ui_element_list_dispose_all uses the same vtable[1] idiom. */
    if (deferred != NULL) {
        do {
            if (deferred != NULL) {
                M2C_FIELD(*deferred, void (**)(void *), 4)(deferred);
            }
            deferred = M2C_FIELD(&g_widget_manager, void ***, UI_MANAGER_DEFERRED_LIST);
        } while (deferred != NULL);
    }
    gfx_list_clear(&g_ui_gfx_list);
}

/* Resets message effects, loads the front-end or in-game UI manager data set and records the active mode. */
s32 ui_manager_set_mode(s32 mode) {
    extern M2C_UNK data_0214f454;
    extern M2C_UNK ui_manager_data_path_front_end;
    extern M2C_UNK ui_manager_data_path_game;
    extern M2C_UNK g_widget_manager;
    M2C_UNK fe_text[3];
    M2C_UNK game_text[3];

    func_020e9504();
    if (mode == UI_MANAGER_MODE_FRONT_END) {
        text_load_from_string(fe_text, &ui_manager_data_path_front_end);
        file_info_text_effect_create((M2C_UNK)fe_text, callback_entry_create((M2C_UNK *)&ui_manager_data_load_callback, mode, 0), &data_0214f454, UI_MANAGER_TEXT_ID_FRONT_END, 0);
        text_free(fe_text);
        text_overlay_set_icons(UI_MANAGER_ICONS_FRONT_END, 0);
    } else if (mode == UI_MANAGER_MODE_GAME) {
        text_load_from_string(game_text, &ui_manager_data_path_game);
        file_info_text_effect_create((M2C_UNK)game_text, callback_entry_create((M2C_UNK *)&ui_manager_data_load_callback, mode, 0), &data_0214f454, UI_MANAGER_TEXT_ID_GAME, 0);
        text_free(game_text);
        text_overlay_set_icons(UI_MANAGER_ICONS_GAME, 0);
    }
    M2C_FIELD(&g_widget_manager, s32 *, UI_MANAGER_MODE_OFFSET) = mode;
    return 1;
}

void ui_widget_install_deferred_text_effect(M2C_UNK widget, M2C_UNK textBuf) {
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK file_info_text_effect_create(M2C_UNK, s32, M2C_UNK *, s32, s32);
    M2C_UNK s_list_push_front_at4(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_ui_deferred_functor_list;
    extern M2C_UNK g_ui_effect_file_context;
    extern M2C_UNK ui_widget_text_effect_load_callback;

    /* Queue the widget for a deferred text load: register it in the pending list,
     * then start a file-info text effect whose completion callback installs the
     * loaded text on the widget. SAME EXECUTION: scroll_init_primary and
     * scroll_init_secondary run the same callback_entry_create ->
     * file_info_text_effect_create chain with a different callback/id. */
    s_list_push_front_at4(&g_ui_deferred_functor_list, widget);
    file_info_text_effect_create(textBuf, callback_entry_create(&ui_widget_text_effect_load_callback, widget, 0), &g_ui_effect_file_context, UI_WIDGET_DEFERRED_TEXT_ID, 0);
}

#pragma cplusplus on
/* Game-event callback registered (via create_menu_entry) for event types 31, 13,
 * 14, 19, 21 and 15.  It switches on the event type (event+12) and a sub-key
 * (event+24, or event+260 for type 13) to toggle the flag bytes of the global
 * state at g_widget_manager, start/stop dialogue text through the shared handle
 * from GetTextBuffer, and reset UI/effects state.
 * Execution-equivalent helpers: brightness_fade_to_black_init and brightness_fade_restore_init are the same
 * flag-array setup with different constants, and menu_tree_transfer_clear_secondary/menu_tree_transfer_clear_primary
 * are always called together to reset the same subsystem.  The local V table
 * used for the virtual calls below has the layout of E484cObject. */
extern "C" void handle_game_event(void *unused, void *event) {
#pragma cplusplus on
    s32 GetTextBuffer(void);
    s32 text_line_effect_create(s32);
    s32 pause_game_result_event_create(s32);
    s32 unpause_game_result_event_create(s32);
    void AddText(s32, s32);
    void ui_manager_reset(void);
    void ui_manager_teardown_all(void);
    void ui_manager_input_enable(void);
    void ui_manager_disable_input(void);
    void game_flags_clear(void);
    void menu_tree_transfer_clear_secondary(void);
    void menu_tree_transfer_clear_primary(void);
    void ui_manager_frame_task(void);
    void menu_node_clear_pending_and_activate(void);
    void world_view_open_screen(s32);
    void text_overlay_set_icons(s32, s32);
    void brightness_fade_to_black_init(void *, s32);
    void brightness_fade_restore_init(void *, s32);
    extern u8 data_021510d0[24], data_021510e8[24];
    s32 handle, eventKey;
    (void)unused;
    switch (M2C_FIELD(event, s32 *, 12)) {
    case 31:
        if (M2C_FIELD(event, s32 *, 24) != 0)
            goto done;
        {
            if (M2C_FIELD(&g_widget_manager, u8 *, 2)) {
                ui_manager_reset();
                ui_manager_teardown_all();
                handle = GetTextBuffer();
                AddText(handle, text_line_effect_create(0));
                M2C_FIELD(&g_widget_manager, u8 *, 2) = 0;
                return;
            }
            if (M2C_FIELD(&g_widget_manager, u8 *, 0)) {
                handle = GetTextBuffer();
                AddText(handle, pause_game_result_event_create(1));
                M2C_FIELD(&g_widget_manager, u8 *, 0) = 0;
                return;
            }
            if (M2C_FIELD(&g_widget_manager, u8 *, 4)) {
                handle = GetTextBuffer();
                AddText(handle, unpause_game_result_event_create(1));
                M2C_FIELD(&g_widget_manager, u8 *, 4) = 0;
                return;
            }
        }
        goto done;
    case 13:
        eventKey = M2C_FIELD(event, s32 *, 260);
        switch (eventKey) {
        case 1:
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            ui_manager_input_enable();
            game_flags_clear();
            brightness_fade_to_black_init(data_021510d0, 8);
            brightness_fade_to_black_init(data_021510e8, 8);
            M2C_FIELD(&g_widget_manager, u8 *, 2) = 1;
            break;
        case 2: {
            void display_object_manager_get(void);
            void gfx_drain_deferred_functors(void);
            display_object_manager_get();
            gfx_drain_deferred_functors();
            break;
        }
        case 7: {
            void gfx_switch_display_mode(s32);
            void set_video_mode(s32);
            gfx_switch_display_mode(2);
            set_video_mode(3);
            ui_manager_set_mode(2);
            world_view_open_screen(0);
            menu_node_clear_pending_and_activate();
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            handle = GetTextBuffer();
            AddText(handle, text_line_effect_create(0));
            break;
        }
        case 8: {
            extern u8 g_ui_state[];
            void *player = M2C_FIELD(g_ui_state, void **, 112);
            if (!player)
                goto done;
            {
                if (M2C_FIELD(player, u8 *, 554)) {
                    handle = GetTextBuffer();
                    AddText(handle, text_line_effect_create(0));
                } else
                    M2C_FIELD(player, u8 *, 552) = 1;
            }
            break;
        }
        case 23: {
            extern u8 g_ui_state[];
            void menu_tree_node_activate(void *, s32);
            void *player = M2C_FIELD(g_ui_state, void **, 112);
            void *target;
            if (player)
                menu_tree_node_activate(player, 1);
            target = M2C_FIELD(g_ui_state, void **, 124);
            if (target != 0) {
                void *flags = M2C_FIELD(target, void **, 28);
                struct F {
                    u8 b0 : 1;
                };
                if (!flags)
                    goto zeros;
                if (!((struct F *)flags)->b0)
                    goto bic;
                if (((E484cObject *)target)->slot12(0) == 0)
                    goto slot1;
            bic:
                M2C_FIELD(M2C_FIELD(target, void **, 28), u8 *, 0) &= ~1;
                M2C_FIELD(M2C_FIELD(target, void **, 28), u8 *, 0) |= 32;
            zeros:
                M2C_FIELD(target, u8 *, 9) = 0;
                M2C_FIELD(target, u8 *, 10) = 0;
            slot1:
                if (target)
                    ((E484cObject *)target)->slot1();
            }
            M2C_FIELD(&g_widget_manager, u8 *, 5) = 1;
            break;
        }
        case 24:
            ui_manager_disable_input();
            break;
        }
        goto done;
    case 14:
        if (M2C_FIELD(event, s32 *, 24) && M2C_FIELD(&g_widget_manager, u8 *, 1))
            ui_manager_disable_input();
    case 19:
        switch (M2C_FIELD(event, s32 *, 24)) {
        case 0:
        case 3:
            goto done;
        case 1:
            brightness_fade_to_black_init(data_021510d0, 8);
            brightness_fade_to_black_init(data_021510e8, 8);
            M2C_FIELD(&g_widget_manager, u8 *, 0) = 1;
            return;
        case 2:
            handle = GetTextBuffer();
            AddText(handle, pause_game_result_event_create(1));
            return;
        case 4:
            text_overlay_set_icons(1, 0);
            handle = GetTextBuffer();
            AddText(handle, pause_game_result_event_create(1));
            return;
        case 5:
            brightness_fade_restore_init(data_021510d0, 8);
            brightness_fade_restore_init(data_021510e8, 8);
            M2C_FIELD(&g_widget_manager, u8 *, 5) = 1;
            handle = GetTextBuffer();
            AddText(handle, pause_game_result_event_create(1));
            return;
        default:
            goto done;
        }
    case 21:
        switch (M2C_FIELD(event, s32 *, 24)) {
        case 0:
            brightness_fade_to_black_init(data_021510d0, 8);
            brightness_fade_to_black_init(data_021510e8, 8);
            M2C_FIELD(&g_widget_manager, u8 *, 4) = 1;
            return;
        case 1: {
            void message_windows_clear(s32, s32);
            M2C_FIELD(&g_widget_manager, u8 *, 5) = 0;
            message_windows_clear(1, 1);
            handle = GetTextBuffer();
            AddText(handle, unpause_game_result_event_create(1));
            return;
        }
        case 3:
            world_view_open_screen(0);
            menu_node_clear_pending_and_activate();
            menu_tree_transfer_clear_secondary();
            menu_tree_transfer_clear_primary();
            text_overlay_set_icons(0, 0);
            handle = GetTextBuffer();
            AddText(handle, unpause_game_result_event_create(1));
            return;
        case 4: {
            extern u8 g_ui_state[];
            void *player = M2C_FIELD(g_ui_state, void **, 112);
            if (!player)
                goto done;
            if (M2C_FIELD(player, u8 *, 554)) {
                handle = GetTextBuffer();
                AddText(handle, unpause_game_result_event_create(1));
                return;
            } else
                M2C_FIELD(player, u8 *, 553) = 1;
            return;
        }
        case 8:
            brightness_fade_restore_init(data_021510d0, 8);
            brightness_fade_restore_init(data_021510e8, 8);
            M2C_FIELD(&g_widget_manager, u8 *, 5) = 1;
            return;
        }
        goto done;
    case 15:
        switch (M2C_FIELD(event, s32 *, 24)) {
        case 1: {
            s32 idle_line_text_effect_create(void);
            ui_manager_reset();
            M2C_FIELD(&g_widget_manager, u8 *, 5) = 1;
            handle = GetTextBuffer();
            AddText(handle, idle_line_text_effect_create());
            return;
        }
        case 9:
            ui_manager_teardown_all();
            return;
        }
        goto done;
    }
done:
    return;
#pragma cplusplus off
}
#pragma cplusplus off
/* Completion callback for the deferred UI-manager text load: installs the loaded
 * widget-data handle (file id 738) at g_widget_manager+28, relocates the pointers
 * in its 28-byte records, then marks the manager state loaded (+20 = 2) when a
 * handle was returned. Same execution as ui_widget_text_effect_load_callback,
 * which installs text 761 on one widget instead of the manager's data table. */
void ui_manager_data_load_callback(M2C_UNK callbackObj, M2C_UNK loader) {
    s32 file_loaded_callback_install(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK ui_manager_widget_data_relocate();
    extern M2C_UNK g_ui_effect_file_context;
    extern M2C_UNK g_widget_manager;
    M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_DATA) = file_loaded_callback_install(loader, &g_ui_effect_file_context, UI_MANAGER_DATA_FILE_ID);
    ui_manager_widget_data_relocate();
    if (M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_DATA) != 0) {
        M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_STATE) = WIDGET_MANAGER_STATE_LOADED;
    }
}

#pragma cplusplus on
extern "C" s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, s32);
extern "C" M2C_UNK effect_free(s32);
extern "C" M2C_UNK ui_widget_set_state(void **, M2C_UNK);
extern "C" s32 ui_deferred_functor_list_contains(M2C_UNK *, void **);
extern "C" M2C_UNK data_0214f454, data_021581f0;
/* Completion callback for a widget's deferred UI text effect (registered alongside
 * the widget in the pending-load list by ui_widget_install_deferred_text_effect).  If the widget is still on
 * that list, load its text effect (id 761), hand the effect to the widget's virtual
 * setter (slot 8) and advance its state to 2; otherwise discard the stale effect
 * (id 768) by freeing it.
 * NOTE (same execution): ui_manager_data_load_callback is the companion completion callback that loads
 * text 738 into the UI-manager handle; ui_manager_reset drains the same pending list. */
extern "C" void ui_widget_text_effect_load_callback(void **targetWidget, M2C_UNK loader) {
#pragma cplusplus on
    if (ui_deferred_functor_list_contains(&g_ui_deferred_functor_list, targetWidget) != 0) {
        s32 textEffect = file_loaded_callback_take_resource(loader, &g_ui_effect_file_context, 761);
        ((E484cObject *)targetWidget)->slot8(textEffect);
        ui_widget_set_state(targetWidget, 2);
        return;
    }
    effect_free(file_loaded_callback_take_resource(loader, &g_ui_effect_file_context, 768));
#pragma cplusplus off
}
#pragma cplusplus off
/* Same execution as the original: the only remaining diff is MWCC's addressing
   mode for the halfword slot at sp+12 (`add r0,sp,#4; strh [r0,#8]` here vs
   `add r0,sp,#12; strh [r0,#0]` in the target) - the effective address, value,
   control flow, calls and all other stack slots are identical. */
void func_020e489c(u8 arg0, void *arg1) {
    s32 func_0200aa70(void *); s32 menu_input_is_cancel_thunk(void *); void *func_020e137c(void *); void selection_panel_cancel(M2C_UNK); s32 widget_find_input_consumer(u8, u8, u16 *, void **, s32 *);
    extern M2C_UNK g_widget_manager; extern u16 data_02153724; extern u8 data_02153761, data_0215809f, data_02151344; extern s32 g_scene_mode;
    struct BCFlags {
        u8 bit0 : 1;
        u8 bit1 : 1;
        u8 bit2 : 1;
    };
    void *sp14, *node, *obj;
    s32 sp10, spC32, sp8, sp4, pass, temp, a, b, c, result;
    struct BCFlags *flags0, *flags2, *p;
    s32 (*fn)(void *, void *, void *, s32);
    s32 (*fn1)(void *, void *);
    s32 (*fn2)(void *, void *);
    s32 (*fn3)(void *, void *, s32, u16);

    if (M2C_FIELD(&g_widget_manager, u8 *, 1) == 0) {
        result = 0;
        *(volatile s32 *)&sp8 = 0;
        *(volatile s32 *)&sp4 = 0;
        switch (*(volatile s32 *)((s8 *)arg1 + 12)) {
        case 0:
            if ((data_02153724 & 512) && M2C_FIELD(arg1, s32 *, 24) != 512) goto finish;
            if (data_02153761 != 0) goto finish;
            if (M2C_FIELD(&g_widget_manager, s32 *, 16) == 2 && g_scene_mode == 2) goto dispatch;
            if ((g_scene_mode != 3 || (M2C_FIELD(arg1, s32 *, 24) != 8 && M2C_FIELD(arg1, s32 *, 24) != 4))) goto finish;
        dispatch:
            {
                void *r3_active = M2C_FIELD(&g_widget_manager, void **, 12);
                if (r3_active == 0) break;
                flags0 = M2C_FIELD(r3_active, struct BCFlags **, 28);
                pass = 0;
                if (flags0 == 0) goto check_pass_0;
                flags2 = *(struct BCFlags * volatile *)((s8 *)r3_active + 28);
                if (!flags2->bit2) goto check_pass_0;
                if (!flags2->bit0) goto check_pass_0;
                temp = pass;
                if (flags0 == 0) goto check_temp_0;
                if (flags0->bit1 ^ data_02151344) temp = 1;
            check_temp_0:
                if (!temp) goto check_pass_0;
                pass = 1;
            check_pass_0:
                if (!pass) break;
                obj = func_020e137c(r3_active);
                if (obj != 0) {
                    void *active_arg = M2C_FIELD(&g_widget_manager, void **, 12);
                    fn = (s32 (*)(void *, void *, void *, s32))M2C_FIELD(obj, s32 (**)(void *, void *, void *, s32), 8);
                    result = (fn != 0) ? fn(obj, arg1, active_arg, 0) : 0;
                }
            }
            break;
        case 1:
            *(volatile u16 *)&spC32 = 0;
            sp14 = 0;
            sp10 = 0;
            if (func_0200aa70(arg1)) sp8 = 1;
            else if (menu_input_is_cancel_thunk(arg1)) sp4 = 1;
            if (M2C_FIELD(&g_widget_manager, s32 *, 8) != 2 && widget_find_input_consumer((u8)M2C_FIELD(arg1, u16 *, 28), (u8)M2C_FIELD(arg1, u16 *, 30), (u16 *)&spC32, &sp14, &sp10)) {
                flags0 = (struct BCFlags *)M2C_FIELD(sp14, void **, 4);
                if (!flags0->bit0 || M2C_FIELD(sp14, u8 *, 16) != 0) {
                    u16 arg_spC = *(volatile u16 *)&spC32;
                    void *arg_sp14 = sp14;
                    s32 arg_sp10 = sp10;
                    fn3 = (s32 (*)(void *, void *, s32, u16))M2C_FIELD(arg_sp14, s32 (**)(void *, void *, s32, u16), 8);
                    result = (fn3 != 0) ? fn3(arg_sp14, arg1, arg_sp10, arg_spC) : 0;
                } else {
                    result = 1;
                }
                if (sp8) M2C_FIELD(&g_widget_manager, s32 *, 8) = 1;
            }
            break;
        }
        if (result == 0 && (M2C_FIELD(arg1, s32 *, 12) != 1 || M2C_FIELD(&g_widget_manager, s32 *, 8) != 1)) {
            void *r2_active = *(void * volatile *)((s8 *)&g_widget_manager + 12);
            if (r2_active != 0) {
                flags0 = M2C_FIELD(r2_active, struct BCFlags **, 28);
                pass = 0;
                if (flags0 == 0) goto check_pass_1;
                flags2 = *(struct BCFlags * volatile *)((s8 *)r2_active + 28);
                if (!flags2->bit2) goto check_pass_1;
                if (!flags2->bit0) goto check_pass_1;
                temp = pass;
                if (flags0 == 0) goto check_temp_1;
                if (flags0->bit1 ^ data_02151344) temp = 1;
            check_temp_1:
                if (!temp) goto check_pass_1;
                pass = 1;
            check_pass_1:
                if (pass) {
                    void *active = M2C_FIELD(&g_widget_manager, void **, 12);
                    fn1 = (s32 (*)(void *, void *))M2C_FIELD(active, s32 (**)(void *, void *), 56);
                    result = (fn1 != 0) ? fn1(arg1, active) : 0;
                }
            }
            for (node = M2C_FIELD(&g_widget_manager, void **, 80); node != 0 && result == 0; node = M2C_FIELD(node, void **, 4)) {
                if (node != M2C_FIELD(&g_widget_manager, void **, 12)) {
                    p = M2C_FIELD(node, struct BCFlags **, 28);
                    a = 0; b = 0; c = 0;
                    if (p == 0) goto first;
                    if (!p->bit2) goto first;
                    c = 1;
                first:
                    if (!c) goto second;
                    if (!p->bit0) goto second;
                    b = 1;
                second:
                    if (!b) goto third;
                    if (p == 0) goto third;
                    if (!(p->bit1 ^ data_02151344)) goto third;
                    a = 1;
                third:
                    if (a) {
                        fn2 = (s32 (*)(void *, void *))M2C_FIELD(node, s32 (**)(void *, void *), 56);
                        result = (fn2 != 0) ? fn2(arg1, node) : 0;
                    }
                }
            }
            if (result != 0 && sp8) M2C_FIELD(&g_widget_manager, s32 *, 8) = 2;
        } else if (data_0215809f && result == 0 && M2C_FIELD(arg1, s32 *, 12) == 1 && M2C_FIELD(&g_widget_manager, s32 *, 8) == 1) selection_panel_cancel(0);
        if (sp4) M2C_FIELD(&g_widget_manager, s32 *, 8) = 0;
    }
finish: (void)arg0;
}
#pragma cplusplus on
#pragma cplusplus off
#pragma cplusplus on
#pragma cplusplus off
/* Per-frame message/dialogue task (registered with effect_task_create at
 * priority 28).  It refreshes the sub-screen BG mode control, waits until the
 * active screen or the message-state flag allows processing, sets the current
 * screen's text, then walks the UI node list at the message state block +80: advancing
 * active nodes through E484cObject::slot9 or invoking their +4 callback, and
 * finally dispatching pending message selections.  It drives the same state
 * machine as handle_game_event; no other function has the same execution. */
void message_system_task(void) {
    M2C_UNK palette_ref_block_init(M2C_UNK *, M2C_UNK);
    M2C_UNK palette_ref_drop(M2C_UNK *);
    s32 palette_cycle_claim(void *);
    M2C_UNK hud_build_item_message(void *, M2C_UNK, M2C_UNK);
    M2C_UNK ui_effect_widget_set_sprite_upload_palette(s32, M2C_UNK *);
    M2C_UNK field_visibility_and_palette_reset(void);
    M2C_UNK preset_gfx_display_objects_refresh(void);
    M2C_UNK message_effect_process_pending(void);
    extern s32 g_game_state_root;
    extern M2C_UNK g_widget_manager;
    extern M2C_UNK *data_02157e20, *data_02157e28, *data_02157e30, *data_02157e34;
    M2C_UNK textBuf[3];
    M2C_UNK *node;
    void *tmpObj, *activeScreen, *root;
    int shouldProcess, screenReady;
    volatile u32 *dispCntSub = (volatile u32 *)REG_DISPCNT_SUB;
    u32 bgMode = (*dispCntSub & DISPCNT_BG_MODE_MASK) >> 8;
    *dispCntSub = (*dispCntSub & DISPCNT_BG_MODE_CLEAR_MASK) | (bgMode << 8);
    activeScreen = M2C_FIELD(M2C_FIELD(&g_game_state_root, void **, 0), void **, 144);
    if (activeScreen) {
        shouldProcess = 0;
        if (M2C_FIELD(activeScreen, u8 *, 8)) {
            tmpObj = M2C_FIELD(activeScreen, void **, 84);
            screenReady = 1;
            if (tmpObj && (M2C_FIELD(tmpObj, u8 *, 1) != 0 || M2C_FIELD(tmpObj, s32 *, 52) == 0 || palette_cycle_claim(tmpObj) == 0))
                screenReady = 0;
            if (screenReady)
                shouldProcess = 1;
        }
        if (shouldProcess)
            goto process;
    }
    if (!M2C_FIELD(&g_widget_manager, u8 *, 3))
        return;
    tmpObj = M2C_FIELD(&g_game_state_root, void **, 0);
    if (M2C_FIELD(tmpObj, void **, 144) == 0)
        hud_build_item_message(tmpObj, 0, 0);
process:
    preset_gfx_display_objects_refresh();
    if (!M2C_FIELD(&g_widget_manager, s32 *, 16) || M2C_FIELD(&g_widget_manager, s32 *, 20) != 2 || !M2C_FIELD(&g_widget_manager, u8 *, 5))
        return;
    if (M2C_FIELD(&g_widget_manager, s32 *, 16) == 2)
        field_visibility_and_palette_reset();
    root = M2C_FIELD(&g_game_state_root, void **, 0);
    palette_ref_block_init(textBuf, 0);
    ui_effect_widget_set_sprite_upload_palette(M2C_FIELD(root, s32 *, 144), textBuf);
    palette_ref_drop(textBuf);
    node = M2C_FIELD(&g_widget_manager, M2C_UNK **, 80);
    while (node) {
        int isActiveNode = 0;
        if (M2C_FIELD(node, u8 **, 28) && ((u32)(*M2C_FIELD(node, u8 **, 28) << 31) >> 31))
            isActiveNode = 1;
        if (isActiveNode) {
#pragma cplusplus on
            ((E484cObject *)node)->slot9();
#pragma cplusplus off
            node = M2C_FIELD(node, M2C_UNK **, 4);
        } else if (M2C_FIELD(node, u8 *, 11) && node != data_02157e28 && node != data_02157e20 && node != data_02157e30 &&
                   node != data_02157e34) {
            tmpObj = node;
            node = M2C_FIELD(node, void **, 4);
            if (tmpObj)
                ((void (*)(void *))M2C_FIELD(M2C_FIELD(tmpObj, void **, 0), void **, 4))(tmpObj);
        } else
            node = M2C_FIELD(node, M2C_UNK **, 4);
    }
    message_effect_process_pending();
}

#pragma cplusplus on
extern "C" void ui_manager_set_active_widget(void **widget) {
#pragma cplusplus on
    extern M2C_UNK g_widget_manager;

    /* Hand over the manager's active-widget slot: notify the outgoing widget that
     * it is no longer active, store the new widget, then activate it.
     * SAME EXECUTION: ui_manager_reset deactivates this same slot by calling
     * set_active_widget(0), and widget_manager_remove_item_object clears +12
     * without the virtual notification. */
    UiActivationWidget *previous = *(UiActivationWidget **)((u8 *)&g_widget_manager + UI_MANAGER_ACTIVE_WIDGET);
    if (previous != NULL) {
        previous->set_active(0);
    }
    *(void ***)((u8 *)&g_widget_manager + UI_MANAGER_ACTIVE_WIDGET) = widget;
    if (widget != NULL) {
        ((UiActivationWidget *)widget)->set_active(1);
    }
#pragma cplusplus off
}
#pragma cplusplus off
void ui_manager_reset(void) {
    M2C_UNK menu_reset_children(s32);
    M2C_UNK ui_element_list_dispose_all();
    M2C_UNK effect_free();
    void ui_manager_set_active_widget(void **);
    void message_windows_clear(M2C_UNK, M2C_UNK);
    M2C_UNK gfx_list_clear(M2C_UNK *);
    extern s32 g_game_state_root;
    extern M2C_UNK g_widget_manager;
    extern M2C_UNK g_ui_gfx_list;
    void **effectNode;

    /* Tear down the whole UI: drop the active widget and all message windows,
     * free the loaded widget data, destroy every queued UI effect, reset the
     * manager's mode/state/flags, then clear the menu tree, element list and
     * graphics list.
     * NOTE (same execution): the effect-list loop calling vtable slot 1 on each
     * node until empty is the same execution as in ui_element_list_dispose_all;
     * no byte-identical whole-function twin exists. */
    ui_manager_set_active_widget(0);
    message_windows_clear(1, 1);
    if (M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_STATE) >= 2 && M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_DATA)) {
        effect_free();
        M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_DATA) = 0;
    }
    effectNode = M2C_FIELD(&g_widget_manager, void ***, WIDGET_MANAGER_EFFECT_LIST);
    if (effectNode != NULL)
        do {
            if (effectNode != NULL)
                ((M2C_UNK(**)(void **))(*effectNode))[1](effectNode);
            effectNode = M2C_FIELD(&g_widget_manager, void ***, WIDGET_MANAGER_EFFECT_LIST);
        } while (effectNode != NULL);
    M2C_FIELD(&g_widget_manager, s32 *, UI_MANAGER_MODE_OFFSET) = 0;
    M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_STATE) = 1;
    M2C_FIELD(&g_widget_manager, s8 *, 6) = 0;
    M2C_FIELD(&g_widget_manager, s8 *, 5) = 0;
    menu_reset_children(g_game_state_root);
    ui_element_list_dispose_all();
    gfx_list_clear(&g_ui_gfx_list);
}

/* Unlink an item object from the UI manager's deferred-text functor list and, if it
 * was the active widget, clear the manager's active-widget slot at +12 without the
 * virtual deactivate notification. NOTE (same execution): ui_manager_reset reaches
 * that same slot by handing a null widget to ui_manager_set_active_widget, which
 * clears it with a virtual call; this helper clears +12 directly, so there is no
 * byte-identical whole-function twin. */
void widget_manager_remove_item_object(s32 itemObject) {
    M2C_UNK s_list_erase(M2C_UNK *, s32);
    extern M2C_UNK g_widget_manager;
    extern M2C_UNK g_ui_deferred_functor_list;
    s_list_erase(&g_ui_deferred_functor_list, itemObject);
    if (M2C_FIELD(&g_widget_manager, s32 *, UI_MANAGER_ACTIVE_WIDGET) == itemObject) {
        M2C_FIELD(&g_widget_manager, s32 *, UI_MANAGER_ACTIVE_WIDGET) = 0;
    }
}

/* Secondary UI teardown after ui_manager_reset: releases the menu tree's child
 * effects, disposes every widget in the global UI element list, then shuts down
 * all palette cycles. Called from handle_game_event's "reset UI" event.
 * NOTE (same execution): ui_manager_reset also calls menu_reset_children and
 * ui_element_list_dispose_all before its own manager/effect/gfx teardown; this
 * helper adds only the palette-cycle shutdown on top of those two calls. */
void ui_manager_teardown_all(void) {
    M2C_UNK palette_cycle_shutdown_all();
    M2C_UNK menu_reset_children(s32);
    M2C_UNK ui_element_list_dispose_all();
    extern s32 g_game_state_root;
    menu_reset_children(g_game_state_root);
    ui_element_list_dispose_all();
    palette_cycle_shutdown_all();
}

/* Enable UI widget input: set the manager's input-enabled flag byte. Called on
 * front-end transitions after clearing the menu trees, before the fade-out.
 * NOTE (same execution): ui_manager_disable_input (the disable helper) is the mirror image -
 * the same byte set to 0 on the opposite transition; the generic "store 1 to a
 * byte flag" shape also matches msg_mark_flag_seen.
 */
void ui_manager_input_enable(void) {
    extern M2C_UNK g_widget_manager;
    M2C_FIELD(&g_widget_manager, s8 *, UI_MANAGER_INPUT_ENABLED) = 1;
}

void ui_manager_disable_input(void) {
    extern M2C_UNK g_widget_manager;

    /* Clear the widget-manager input-enable byte so UI input stops being routed to
     * widgets (done by game events 24 and 14). SAME EXECUTION: the companion setter
     * that stores 1 to this same byte has the identical three-instruction shape;
     * only the stored value differs, so they are not byte-identical twins. */
    M2C_FIELD(&g_widget_manager, s8 *, UI_MANAGER_INPUT_ENABLED) = 0;
}

#pragma cplusplus on
extern "C" void ui_manager_frame_task(void) {
#pragma cplusplus on
    void brightness_fades_advance(void);
    void menu_tree_transfers_frame_update(void);
    void palette_cycle_tick_all(s32);
    struct UiWidget {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual void slot3();
        virtual void slot4();
        virtual void slot5();
        virtual void slot6();
        virtual void slot7();
        virtual void slot8();
        virtual void slot9();
        virtual void update();
    };
    extern M2C_UNK g_widget_manager;
    s32 widgetIndex, byteOffset;
    UiWidget *widget;

    /* Priority-17 per-frame UI effect task: advance the master brightness fades,
     * settle the menu-tree transfers and tick every palette cycle with the
     * manager's frame counter (then increment it), then call the update virtual
     * on each entry of the manager's live-widget array (+96, count +100).
     * SAME EXECUTION: no byte-identical whole-function twin; the widget-array walk
     * uses the same update-slot call as the other widget-pool update loops, but
     * this is the only task that drives all three UI subsystems together. */
    brightness_fades_advance();
    menu_tree_transfers_frame_update();
    palette_cycle_tick_all(M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_FRAME_COUNT));
    widgetIndex = 0;
    M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_FRAME_COUNT) += 1;
    if (M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_COUNT) > 0) {
        byteOffset = 0;
        do {
            widget = *(UiWidget **)((u8 *)M2C_FIELD(&g_widget_manager, void ***, WIDGET_MANAGER_WIDGET_ARRAY) + byteOffset);
            widget->update();
            widgetIndex += 1;
            byteOffset += 4;
        } while (widgetIndex < M2C_FIELD(&g_widget_manager, s32 *, WIDGET_MANAGER_WIDGET_COUNT));
    }
#pragma cplusplus off
}
#pragma cplusplus off
/* Per-frame effect task: flush every palette cycle queued for effect creation.
 * SAME EXECUTION: palette_cycle_apply_pending (this task is a plain tail-call alias). */
void palette_cycle_apply_task(void) {
    void palette_cycle_apply_pending(void);
    palette_cycle_apply_pending();
}
void *user_background_widget_init(void *widget) {
    M2C_UNK user_widget_init();
    M2C_UNK text_init(void *);
    extern M2C_UNK g_user_background_widget_vtable;

    /* Construct a 32-byte user background/info widget in place: run the shared base
     * initializer, install the background vtable, reset the text-mode byte and init the
     * embedded text buffer. NOTE (same execution): user_sliding_sprite_widget_init and
     * unit_order_init share this base-construct / override-vtable / return-object skeleton;
     * only the base constructor, vtable and extra fields differ. */
    user_widget_init();
    M2C_FIELD(widget, M2C_UNK **, USER_WIDGET_VTABLE) = &g_user_background_widget_vtable;
    M2C_FIELD(widget, s8 *, USER_BG_WIDGET_TEXT_MODE) = 0;
    text_init((u8 *)widget + MESSAGE_WIDGET_TEXT);
    return widget;
}

/* Vtable slot 00 of a user background/info widget effect: the plain (non-deleting)
 * destructor. Frees the embedded text buffer at MESSAGE_WIDGET_TEXT, tears down the
 * user widget and returns the effect block without releasing it.
 * NOTE (same execution): user_background_widget_slot_01 adds a trailing effect_free;
 * user_cheat_keyboard_screen_slot_00, user_store_hints_top_slot_00 and
 * user_store_concept_art_top_slot_00 run the same free/cleanup/return chain with
 * item_object_base_cleanup in place of user_widget_teardown. */
s32 user_background_widget_slot_00(s32 widget) {
    M2C_UNK user_widget_teardown(s32);
    M2C_UNK text_free(void *);
    text_free((void *)(widget + MESSAGE_WIDGET_TEXT));
    user_widget_teardown(widget);
    return widget;
}

/* Deleting destructor (vtable slot 01) for a user background/info widget effect:
 * free the embedded text buffer at MESSAGE_WIDGET_TEXT, tear down the user widget,
 * then release the effect block itself. NOTE (same execution):
 * user_background_widget_slot_00 runs the identical text / teardown chain but leaves
 * the effect allocated; user_text_widget_slot_01 and user_widget_destroy_free share
 * this slot-01 deleting-destructor skeleton with different embedded helpers. */
s32 user_background_widget_slot_01(s32 widget) {
    M2C_UNK effect_free(s32);
    M2C_UNK text_free(void *);
    text_free((void *)(widget + MESSAGE_WIDGET_TEXT));
    user_widget_teardown(widget);
    effect_free(widget);
    return widget;
}

/* Releases and clears the live message effect of each requested dialogue window.
 * clearPrimary frees gMessageWindows.primary, clearSecondary frees .secondary;
 * each effect is torn down through its slot-1 virtual before its handle is nulled. */
void message_windows_clear(s32 clearPrimary, s32 clearSecondary) {
    extern s16 gMessageWindows;
    if (clearPrimary) {
        void *primary = ((MessageWindowState *)&gMessageWindows)->primary;
        if (primary) {
            if (primary)
                ((void (**)(void *)) * (void **)primary)[1](primary);
            ((MessageWindowState *)&gMessageWindows)->primary = NULL;
        }
    }
    if (clearSecondary) {
        void *secondary = ((MessageWindowState *)&gMessageWindows)->secondary;
        if (secondary) {
            if (secondary)
                ((void (**)(void *)) * (void **)secondary)[1](secondary);
            ((MessageWindowState *)&gMessageWindows)->secondary = NULL;
        }
    }
}

/* Clear a user background/info widget's text-mode byte so its text is reset on
 * the next load, and mark its cached info block dirty so the widget repaints.
 * SAME EXECUTION: set_widget_panel_text runs the same info-block dirty-flag tail
 * but switches the mode to append and appends the embedded text buffer. */
void reset_widget_panel_text(void *widget) {
    u8 *widgetFlags;

    M2C_FIELD(widget, s8 *, USER_BG_WIDGET_TEXT_MODE) = 0;
    widgetFlags = M2C_FIELD(widget, u8 **, USER_BG_WIDGET_INFO);
    if (widgetFlags != NULL) {
        *widgetFlags |= WIDGET_FLAG_DIRTY;
    }
}

void load_text_from_id(M2C_UNK, s32);
/* Returns 1 when the message's text is already displayed in the window it would
 * use: build the text (literal at +20 or the localized id from the descriptor),
 * pick the primary window unless the screen's request-block bit or the descriptor
 * flag selects the secondary one, then compare with that window's live text.
 * NOTE (same execution): is_message_window_busy and show_message_window repeat
 * this exact window-choice test; they only inspect or replace the window state. */
s32 can_show_message(void *message, void *ui) {
    extern s16 gMessageWindows;
    extern int gPrimaryWindowText[3], gSecondaryWindowText[3];
    M2C_UNK text_init(void *);
    s32 text_equals(void *, void *);
    M2C_UNK candidateText[3], localizedText[3];

    text_init(candidateText);
    if (M2C_FIELD(message, u8 *, MSG_LITERAL_FLAG)) {
        text_append(candidateText, (u8 *)message + MSG_LITERAL_TEXT);
    } else {
        load_text_from_id((M2C_UNK)localizedText, M2C_FIELD(M2C_FIELD(message, void **, MSG_DESC_PTR), u16 *, MSG_DESC_TEXT_ID));
        text_append(candidateText, localizedText);
        text_free(localizedText);
    }
    if (((u32)M2C_FIELD(M2C_FIELD(ui, void **, GFX_REQUEST_BLOCK), u8 *, 0) << 30 >> 31) == 0 || M2C_FIELD(M2C_FIELD(message, void **, MSG_DESC_PTR), u8 *, MSG_DESC_FORCE_PRIMARY)) {
        if (M2C_FIELD(&gMessageWindows, void **, 4) && text_equals(candidateText, gPrimaryWindowText) && M2C_FIELD(&gMessageWindows, s16 *, 2) == 0) {
            text_free(candidateText);
            return 1;
        }
    } else {
        if (M2C_FIELD(&gMessageWindows, void **, 12) && text_equals(candidateText, gSecondaryWindowText) && gMessageWindows == 0) {
            text_free(candidateText);
            return 1;
        }
    }
    text_free(candidateText);
    return 0;
}

void load_text_from_id(M2C_UNK text, s32 textId) {
    M2C_UNK text_init_from_utf8(M2C_UNK, s32, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_message_text_archive;
    extern void *g_localized_text_table;

    /* Initialise a TextBuffer with the localized message string indexed by textId:
     * the string-table base is the s32 at +4 of g_localized_text_table and the
     * wanted string starts 4 bytes into that base.  The archive argument is unused
     * by the initialiser.  SAME EXECUTION: can_show_message and show_message_window
     * both call this to resolve a message descriptor's id, and the callee
     * text_init_from_utf8 shares its clear-reserve-copy path with
     * text_init_from_bytes and text_load_from_string. */
    text_init_from_utf8(text, M2C_FIELD(g_localized_text_table, s32 *, 4) + 4 + textId, &g_message_text_archive, 114);
}

/*
 * Reports whether a message is still outstanding in the window that the given
 * message would use: the primary window unless the UI block selects the
 * secondary one and the descriptor does not force primary, in which case the
 * secondary window is checked. Same execution as can_show_message and
 * show_message_window's window-choice test; this one only inspects the counters.
 */
s32 is_message_window_busy(void *message, void *ui) {
    extern s16 gMessageWindows;
    if (((u32)M2C_FIELD(M2C_FIELD(ui, void **, GFX_REQUEST_BLOCK), u8 *, 0) << 30 >> 31) == 0 || M2C_FIELD(M2C_FIELD(message, void **, MSG_DESC_PTR), u8 *, MSG_DESC_FORCE_PRIMARY) != 0) {
        if (M2C_FIELD(&gMessageWindows, s16 *, MSG_WINDOW_PRIMARY_COUNT) != 0)
            return 1;
    } else {
        if (M2C_FIELD(&gMessageWindows, s16 *, MSG_WINDOW_SECONDARY_COUNT) != 0)
            return 1;
    }
    return 0;
}

/* Shows one localized message in either the primary or the secondary dialogue
 * window, chosen by a flag in the UI object.  The text build and window choice
 * are the same execution as can_show_message and is_message_window_busy: those
 * two only inspect the window state (gMessageWindows, a MessageWindowState),
 * this one replaces it and registers the close callbacks.  The .NCBR/.NCLR tags
 * colour the name text concatenated onto the message body. */
void show_message_window(void *text, void *ui) {
    extern s16 gMessageWindows;
    extern int gPrimaryWindowText[3], gSecondaryWindowText[3];
    extern M2C_UNK gNameColorStartTag, gNameColorEndTag, gMessageEffectData;
    extern u8 gMessageEffectPending;
    extern s32 g_scene_mode;
    void on_primary_window_close(void);
    void on_secondary_window_close(void);
    s32 callback_entry_create(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    s32 text_free(void *);
    M2C_UNK text_init(void *);
    s32 text_equals(void *, void *);
    void text_concat(void *, void *, void *);
    void *effect_alloc(s32, void *, s32);
    void *message_window_effect_init(void *, s32, s32, s32, s32);
    void message_window_setup(void *, void *, void *, void *, void *, s32, s32, s32);
    void message_window_setup_set_unset0(void *, void *, void *, void *, void *, s32, s32, s32, s32);
    void bg_set_priority(void *, s32);
    void text_overlay_refresh_for_scene_mode(void);
    u8 work[180];
    void *p;
    s32 callback;
    text_init(work + 168);
    if (((u8 *)text)[17] != 0) {
        text_append(work + 168, (u8 *)text + 20);
    } else {
        load_text_from_id(work + 108, *(u16 *)(*(u8 **)((u8 *)text + 4) + 26));
        text_append(work + 168, work + 108);
        text_free(work + 108);
    }
    if (((u32)M2C_FIELD(M2C_FIELD(ui, void **, 28), u8 *, 0) << 30 >> 31) == 0 || M2C_FIELD(M2C_FIELD(text, void **, 4), u8 *, 24)) {
        if (M2C_FIELD(&gMessageWindows, void **, 4) && text_equals(work + 168, gPrimaryWindowText)) {
            text_free(work + 168);
            return;
        }
    } else {
        if (M2C_FIELD(&gMessageWindows, void **, 12) && text_equals(work + 168, gSecondaryWindowText)) {
            text_free(work + 168);
            return;
        }
    }
    if (((u32)M2C_FIELD(M2C_FIELD(ui, void **, 28), u8 *, 0) << 30 >> 31) == 0 || M2C_FIELD(M2C_FIELD(text, void **, 4), u8 *, 24)) {
        p = M2C_FIELD(&gMessageWindows, void **, 4);
        if (p) {
            if (p)
                ((void (**)(void *)) * (void **)p)[1](p);
        }
        p = M2C_FIELD(&gMessageWindows, void **, 8);
        if (p) {
            if (p)
                ((void (**)(void *)) * (void **)p)[1](p);
            M2C_FIELD(&gMessageWindows, void **, 8) = 0;
        }
        text_append(gPrimaryWindowText, work + 168);
        text_load_from_string(work + 96, &gNameColorStartTag);
        text_concat(work + 156, work + 168, work + 96);
        text_free(work + 96);
        text_load_from_string(work + 84, &gNameColorEndTag);
        text_concat(work + 144, work + 168, work + 84);
        text_free(work + 84);
        p = effect_alloc(88, &gMessageEffectData, 155);
        if (p)
            p = message_window_effect_init(p, 7, 3, 0, 4);
        M2C_FIELD(&gMessageWindows, void **, 4) = p;
        M2C_FIELD(&gMessageWindows, s16 *, 2)++;
        callback = callback_entry_create((M2C_UNK *)&on_primary_window_close, (M2C_UNK)text, 0);
        text_load_from_string(work + 72, (M2C_UNK *)0);
        message_window_setup(M2C_FIELD(&gMessageWindows, void **, 4), work + 144, work + 156, work + 72, &gMessageEffectData, 170, callback, 0);
        text_free(work + 72);
        bg_set_priority(M2C_FIELD(&gMessageWindows, void **, 4), 1);
        if (!M2C_FIELD(&gMessageWindows, void **, 8)) {
            p = effect_alloc(88, &gMessageEffectData, 177);
            if (p)
                p = message_window_effect_init(p, 6, 0, 0, 1);
            M2C_FIELD(&gMessageWindows, void **, 8) = p;
            text_load_from_string(work + 60, (M2C_UNK *)0);
            text_load_from_string(work + 48, (M2C_UNK *)0);
            text_load_from_string(work + 36, (M2C_UNK *)0);
            message_window_setup_set_unset0(M2C_FIELD(&gMessageWindows, void **, 8), work + 60, work + 48, work + 36, &gMessageEffectData, 182, 0, 0, 0);
            text_free(work + 36);
            text_free(work + 48);
            text_free(work + 60);
            text_overlay_refresh_for_scene_mode();
            gMessageEffectPending = 1;
        }
        bg_set_priority(M2C_FIELD(&gMessageWindows, void **, 8), 0);
        text_free(work + 144);
        text_free(work + 156);
    } else {
        p = M2C_FIELD(&gMessageWindows, void **, 12);
        if (p) {
            if (p)
                ((void (**)(void *)) * (void **)p)[1](p);
        }
        text_append(gSecondaryWindowText, work + 168);
        text_load_from_string(work + 24, &gNameColorStartTag);
        text_concat(work + 132, work + 168, work + 24);
        text_free(work + 24);
        text_load_from_string(work + 12, &gNameColorEndTag);
        text_concat(work + 120, work + 168, work + 12);
        text_free(work + 12);
        if (g_scene_mode == 3) {
            p = effect_alloc(88, &gMessageEffectData, 202);
            if (p)
                p = message_window_effect_init(p, 3, 3, 0, 0);
            M2C_FIELD(&gMessageWindows, void **, 12) = p;
        } else {
            p = effect_alloc(88, &gMessageEffectData, 204);
            if (p)
                p = message_window_effect_init(p, 3, 3, 0, 3);
            M2C_FIELD(&gMessageWindows, void **, 12) = p;
        }
        gMessageWindows++;
        callback = callback_entry_create((M2C_UNK *)&on_secondary_window_close, (M2C_UNK)text, 0);
        text_load_from_string(work + 0, (M2C_UNK *)0);
        message_window_setup(M2C_FIELD(&gMessageWindows, void **, 12), work + 120, work + 132, work + 0, &gMessageEffectData, 209, callback, 0);
        text_free(work + 0);
        text_free(work + 120);
        text_free(work + 132);
    }
    text_free(work + 168);
}

/* Install one of the two static message-window texts into a panel: bit 1 of the
 * screen's gfx request block selects the secondary text, otherwise the primary
 * text is used.
 * NOTE (same execution): the primary/secondary choice mirrors the window-choice
 * test in can_show_message, is_message_window_busy and show_message_window; the
 * two set_widget_panel_text tails differ only in the static text they pass. */
void set_message_window_panel_text(void *panel, void *screen) {
    extern int gPrimaryWindowText[3];
    extern int gSecondaryWindowText[3];

    if (!(*(GfxRequestFlags **)((u8 *)screen + GFX_REQUEST_BLOCK))->secondaryWindow) {
        ((void (*)(void *, void *))set_widget_panel_text)(panel, gPrimaryWindowText);
        return;
    }
    ((void (*)(void *, void *))set_widget_panel_text)(panel, gSecondaryWindowText);
}

void on_secondary_window_close(void) {
    extern s16 gMessageWindows;

    /* Callback for the secondary dialogue window effect: drop one from the
     * outstanding secondary-window count when that window closes. SAME EXECUTION:
     * on_primary_window_close is the identical s16 decrement on the other counter
     * (MSG_WINDOW_PRIMARY_COUNT); no whole-function is byte-identical. */
    M2C_FIELD(&gMessageWindows, s16 *, MSG_WINDOW_SECONDARY_COUNT) -= 1;
}

/* Close callback registered with the primary dialogue window's effect: decrement
 * that window's outstanding count in gMessageWindows. SAME EXECUTION as
 * on_secondary_window_close, which decrements the secondary count instead. */
void on_primary_window_close(void) {
    extern s16 gMessageWindows;
    M2C_FIELD(&gMessageWindows, s16 *, MSG_WINDOW_PRIMARY_COUNT) -= 1;
}

/* Switch a user background/info widget to append mode, append its text buffer
 * and mark its cached info block dirty so the widget gets repainted. The text
 * mode byte at +USER_BG_WIDGET_TEXT_MODE selects append (1) versus reset (0),
 * the buffer is at +MESSAGE_WIDGET_TEXT, and the info block at
 * +USER_BG_WIDGET_INFO carries WIDGET_FLAG_DIRTY in its +0 flag byte.
 * NOTE (same execution): reset_widget_panel_text runs the same info-block dirty-flag tail
 * but clears the text mode byte and skips text_append; the two calls in
 * set_message_window_panel_text are this helper with different static texts. */
void set_widget_panel_text(void *widget) {
    M2C_UNK text_append(void *);
    u8 *widgetFlags;

    M2C_FIELD(widget, s8 *, USER_BG_WIDGET_TEXT_MODE) = 1;
    text_append((u8 *)widget + MESSAGE_WIDGET_TEXT);
    widgetFlags = M2C_FIELD(widget, u8 **, USER_BG_WIDGET_INFO);
    if (widgetFlags != NULL) {
        *widgetFlags |= WIDGET_FLAG_DIRTY;
    }
}

/* Vtable slot 02 of the user background/info widget: a constant-zero query -- this
 * widget exposes no value at this slot, so callers always see 0.
 * SAME EXECUTION: user_job_base_slot_02 (main_0208F47C.c) and
 * user_job_contract_build_slot_02 / user_job_defend_slot_02 (main_02090250.c) are the
 * same constant-zero query. */
s32 user_background_widget_slot_02(void) {
    return 0;
}

/* Create the fixed pool that backs general user widgets once at startup: 150 nodes
 * of 144 bytes, 4-byte aligned, tagged with the shared UI-widget effect tag.
 * NOTE (same execution): user_palette_button_widget_pool_init and
 * user_radio_button_widget_pool_init run the same single-call initializer with
 * 148-byte nodes, fewer nodes and a line tag of 24. */
void user_widget_node_pool_init(void) {
    s32 node_pool_create(M2C_UNK nodeSize, M2C_UNK nodeCount, M2C_UNK alignment, M2C_UNK *fileTag, s32 line, s32 unused);
    extern M2C_UNK g_ui_widget_effect_tag;
    extern s32 g_user_widget_node_pool;

    g_user_widget_node_pool = node_pool_create(USER_WIDGET_NODE_SIZE, USER_WIDGET_NODE_COUNT, USER_WIDGET_NODE_ALIGN, &g_ui_widget_effect_tag, USER_WIDGET_POOL_LINE, 0);
}
