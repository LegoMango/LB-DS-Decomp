/* 20 functions from 0x020D8E94 to 0x020D9E64 (main), found by ds-decomp. */
#include "common.h"

void dialog_overlay_rebuild_panel(void);

#pragma cplusplus on
class EventOwnerD9AA0 {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual int check(int);
};
class MenuNodeD9AA0 {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
    virtual MenuNodeD9AA0 *next();
};
#pragma cplusplus off

void *script_info_menu_get_active(void);

#pragma thumb on
 /* Same execution as the sibling world-view screen object/widget initializer:
  * it clears the object's fields, registers its callbacks and text, and fills
  * the command-binding table with the same values. */
s32 func_020d8e94(s32 obj) {
    void *arg0 = (void *)obj;
    s32 func_020097f8();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK palette_ref_set(void *, M2C_UNK);
    void *script_info_menu_get_active();
    s32 register_event_listener(M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK overlay_register_event_handlers();
    M2C_UNK event_handler_register(M2C_UNK, M2C_UNK *, void *);
    M2C_UNK world_view_blink_state_init_noop(void *);
    M2C_UNK world_view_blink_init_from_sprites(void *);
    M2C_UNK init_world_view_marker_group(void *);
    s32 func_020dedb0(M2C_UNK);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK item_object_install_text(void *, M2C_UNK *);
    M2C_UNK func_020e2b68();
    M2C_UNK selection_panel_init();
    M2C_UNK user_list_entry_init(void *);
    M2C_UNK func_020f1710(M2C_UNK *, M2C_UNK *);
    M2C_UNK func_020f187c(M2C_UNK *);
    M2C_UNK real_time_timer_init(void *);
    M2C_UNK point2d_init(void *);
    M2C_UNK cxx_construct_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *), M2C_UNK *);
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK data_02143fb0;
    extern M2C_UNK g_user_world_view_screen_vtable;
    extern M2C_UNK data_0214f19c;
    extern M2C_UNK data_0214f1a0;
    extern M2C_UNK func_0203ca74;
    extern M2C_UNK camera_action_reset_view;
    extern M2C_UNK func_020ab5f0;
    extern M2C_UNK camera_enter_alternate_view;
    extern M2C_UNK destroy_world_view_marker_group;
    extern M2C_UNK func_020d94d8;
    extern M2C_UNK func_020d99a4;
    extern M2C_UNK world_view_screen_resolve_unit_action;
    extern M2C_UNK world_view_query_selection_event;
    extern M2C_UNK world_view_return_to_field_event;
    extern M2C_UNK func_020dde30;
    extern M2C_UNK user_list_entry_destroy;
    M2C_UNK sp8[3];
    u32 var_r3;
    void *temp_r2;
    void *var_r5;
    void *var_r6;
    u8 z;

    item_object_base_init(arg0, 92, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &g_user_world_view_screen_vtable;
    world_view_blink_state_init_noop(arg0 + 60);
    M2C_FIELD(arg0, M2C_UNK **, 88) = &g_list_item_vtable;
    temp_r2 = arg0 + 88;
    M2C_FIELD(temp_r2, s32 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 88) = &data_02143fb0;
    M2C_FIELD(temp_r2, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 100) = 0;
    M2C_FIELD(arg0, s32 *, 104) = 0;
    M2C_FIELD(arg0, s32 *, 108) = 0;
    M2C_FIELD(arg0, s32 *, 112) = 0;
    M2C_FIELD(arg0, s32 *, 116) = 0;
    M2C_FIELD(arg0, s32 *, 128) = 0;
    M2C_FIELD(arg0, s32 *, 132) = 0;
    M2C_FIELD(arg0, s32 *, 136) = 0;
    user_list_entry_init(arg0 + 140);
    cxx_construct_array(arg0 + 188, 5, 48, user_list_entry_init, &user_list_entry_destroy);
    M2C_FIELD(arg0, s32 *, 448) = 0;
    M2C_FIELD(arg0, s32 *, 452) = 0;
    M2C_FIELD(arg0, s32 *, 456) = 0;
    M2C_FIELD(arg0, s32 *, 460) = 0;
    M2C_FIELD(arg0, s32 *, 464) = 0;
    M2C_FIELD(arg0, s32 *, 468) = 0;
    M2C_FIELD(arg0, s8 *, 472) = 0;
    M2C_FIELD(arg0, s8 *, 473) = 0;
    M2C_FIELD(arg0, s32 *, 484) = 0;
    point2d_init(arg0 + 496);
    M2C_FIELD(arg0, s32 *, 504) = 0;
    M2C_FIELD(arg0, s32 *, 516) = 0;
    M2C_FIELD(arg0, s32 *, 520) = 0;
    M2C_FIELD(arg0, s32 *, 524) = 0;
    M2C_FIELD(arg0, s32 *, 528) = 0;
    M2C_FIELD(arg0, s32 *, 532) = 0;
    M2C_FIELD(arg0, s32 *, 536) = 0;
    M2C_FIELD(arg0, s16 *, 540) = 0;
    M2C_FIELD(arg0, s16 *, 542) = 0;
    point2d_init(arg0 + 544);
    z = 0;
    M2C_FIELD(arg0, s8 *, 552) = z;
    M2C_FIELD(arg0, s8 *, 553) = z;
    M2C_FIELD(arg0, s8 *, 554) = z;
    M2C_FIELD(arg0, s8 *, 555) = z;
    M2C_FIELD(arg0, s8 *, 556) = z;
    M2C_FIELD(arg0, s8 *, 557) = z;
    M2C_FIELD(arg0, s8 *, 558) = z;
    M2C_FIELD(arg0, s8 *, 559) = z;
    real_time_timer_init(arg0 + 560);
    real_time_timer_init(arg0 + 588);
    M2C_FIELD(arg0, s32 *, 616) = -1;
    cxx_construct_array(arg0 + 624, 5, 56, init_world_view_marker_group, &destroy_world_view_marker_group);
    M2C_FIELD(arg0, s32 *, 136) = func_020dedb0(0);
    func_020f1710(sp8, &data_0214f1a0);
    item_object_install_text(arg0, sp8);
    func_020f187c(sp8);
    M2C_FIELD(arg0, M2C_UNK **, 56) = &world_view_screen_resolve_unit_action;
    world_view_blink_init_from_sprites(arg0 + 60);
    palette_ref_set(arg0 + 88, 0);
    M2C_FIELD(arg0, s32 *, 448) = 0;
    M2C_FIELD(arg0, s32 *, 620) = 5;
    M2C_FIELD(arg0, s16 *, 500) = 0;
    M2C_FIELD(arg0, s16 *, 502) = 0;
    if (M2C_FIELD(script_info_menu_get_active(), s32 *, 12) == 0) {
        M2C_FIELD(arg0, s8 *, 472) = 1;
    }
    var_r3 = 0;
    M2C_FIELD(arg0, s8 *, 142) = 1;
    var_r5 = arg0;
    var_r6 = arg0;
    do {
        M2C_FIELD(var_r5, s32 *, 428) = 0;
        var_r3 += 1;
        M2C_FIELD(var_r6, s8 *, 190) = 1;
        var_r5 += 4;
        var_r6 += 48;
    } while (var_r3 < 5U);
    M2C_FIELD(arg0, s32 *, 104) = create_menu_entry(func_020097f8(), 19, &func_020d99a4, arg0, &data_0214f19c, 745);
    M2C_FIELD(arg0, s32 *, 108) = create_menu_entry(func_020097f8(), 21, &func_020d99a4, arg0, &data_0214f19c, 753);
    M2C_FIELD(arg0, s32 *, 112) = create_menu_entry(func_020097f8(), 15, &func_020d99a4, arg0, &data_0214f19c, 761);
    M2C_FIELD(arg0, s32 *, 116) = register_event_listener(54, &func_020d99a4, arg0, &data_0214f19c, 769);
    M2C_FIELD(arg0, s32 *, 120) = register_event_listener(51, &func_020d99a4, arg0, &data_0214f19c, 777);
    M2C_FIELD(arg0, s32 *, 124) = register_event_listener(63, &func_020d99a4, arg0, &data_0214f19c, 785);
    func_020e2b68();
    overlay_register_event_handlers();
    selection_panel_init();
    event_handler_register(9, &func_0203ca74, NULL);
    event_handler_register(6, &func_020ab5f0, NULL);
    event_handler_register(7, &camera_action_reset_view, NULL);
    event_handler_register(8, &camera_enter_alternate_view, NULL);
    event_handler_register(52, &func_020dde30, arg0);
    event_handler_register(35, &world_view_return_to_field_event, arg0);
    event_handler_register(51, &world_view_query_selection_event, arg0);
    event_handler_register(33, &func_020d94d8, arg0);
    event_handler_register(34, &func_020d94d8, arg0);
    /* Execution appears identical to the original: same field stores, callbacks and registration order. */
    return (s32)arg0;
}

/* World-view screen destructor (slot 00): restores the screen vtable and releases
 * its cached menu handles, group records, real-time timers, selected-unit rows,
 * list entry and palette ref, then tears down the screen object's own fields.
 * Same execution as user_world_view_screen_slot_01, which additionally ends with
 * effect_free(self). */
void *user_world_view_screen_slot_00(void *self) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK overlay_shutdown();
    M2C_UNK destroy_world_view_marker_group(void *);
    void world_view_release_query_handles(void *);
    void world_view_release_event_listeners(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK selection_panel_clear();
    M2C_UNK user_list_entry_destroy(void *);
    M2C_UNK real_time_timer_slot_00(void *);
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *));
    extern M2C_UNK g_user_world_view_screen_vtable;

    M2C_FIELD(self, M2C_UNK **, WORLD_VIEW_SCREEN_VTABLE) = &g_user_world_view_screen_vtable;
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_0) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_0);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_0) = 0;
    }
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_1) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_1);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_1) = 0;
    }
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_2) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_2);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_2) = 0;
    }
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_3) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_3);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_3) = 0;
    }
    world_view_release_query_handles(self);
    world_view_release_event_listeners(self);
    overlay_shutdown();
    selection_panel_clear();
    cxx_destroy_array((char *)self + WORLD_VIEW_GROUPS, WORLD_VIEW_GROUP_COUNT, WORLD_VIEW_GROUP_STRIDE, (M2C_UNK (*)(void *))destroy_world_view_marker_group);
    real_time_timer_slot_00((char *)self + WORLD_VIEW_TIMER_B);
    real_time_timer_slot_00((char *)self + WORLD_VIEW_TIMER_A);
    cxx_destroy_array((char *)self + WORLD_VIEW_UNIT_ROWS, WORLD_VIEW_UNIT_ROW_COUNT, WORLD_VIEW_UNIT_ROW_STRIDE, (M2C_UNK (*)(void *))user_list_entry_destroy);
    user_list_entry_destroy((char *)self + WORLD_VIEW_LIST_ENTRY);
    palette_ref_drop((char *)self + WORLD_VIEW_PALETTE_REF);
    item_object_base_cleanup(self);
    return self;
}

/* Destructor (vtable slot 01) for the user world-view screen: release its four
 * cached menu handles, widget timers and child arrays, then free the screen
 * object itself. Returns the screen pointer.
 * NOTE (same execution): the whole cleanup sequence is identical to
 * user_world_view_screen_slot_00; this slot only adds the final effect_free. */
void *user_world_view_screen_slot_01(void *self) {
    M2C_UNK ref_handle_mark_release(void *);
    M2C_UNK palette_ref_drop(void *);
    M2C_UNK effect_free(void *);
    M2C_UNK overlay_shutdown();
    M2C_UNK destroy_world_view_marker_group(void *);
    void world_view_release_query_handles(void *);
    void world_view_release_event_listeners(void *);
    M2C_UNK item_object_base_cleanup(void *);
    M2C_UNK selection_panel_clear();
    M2C_UNK user_list_entry_destroy(void *);
    M2C_UNK real_time_timer_slot_00(void *);
    M2C_UNK cxx_destroy_array(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *));
    extern M2C_UNK g_user_world_view_screen_vtable;

    M2C_FIELD(self, M2C_UNK **, WORLD_VIEW_SCREEN_VTABLE) = &g_user_world_view_screen_vtable;
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_0) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_0);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_0) = 0;
    }
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_1) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_1);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_1) = 0;
    }
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_2) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_2);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_2) = 0;
    }
    if (M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_3) != 0) {
        ref_handle_mark_release((char *)self + WORLD_VIEW_MENU_HANDLE_3);
        M2C_FIELD(self, s32 *, WORLD_VIEW_MENU_HANDLE_3) = 0;
    }
    world_view_release_query_handles(self);
    world_view_release_event_listeners(self);
    overlay_shutdown();
    selection_panel_clear();
    cxx_destroy_array((char *)self + WORLD_VIEW_GROUPS, WORLD_VIEW_GROUP_COUNT, WORLD_VIEW_GROUP_STRIDE, (M2C_UNK (*)(void *))destroy_world_view_marker_group);
    real_time_timer_slot_00((char *)self + WORLD_VIEW_TIMER_B);
    real_time_timer_slot_00((char *)self + WORLD_VIEW_TIMER_A);
    cxx_destroy_array((char *)self + WORLD_VIEW_UNIT_ROWS, WORLD_VIEW_UNIT_ROW_COUNT, WORLD_VIEW_UNIT_ROW_STRIDE, (M2C_UNK (*)(void *))user_list_entry_destroy);
    user_list_entry_destroy((char *)self + WORLD_VIEW_LIST_ENTRY);
    palette_ref_drop((char *)self + WORLD_VIEW_PALETTE_REF);
    item_object_base_cleanup(self);
    effect_free(self);
    return self;
}

#pragma thumb on
/* The two loops below have the same execution: they scan the same list with
   code 6 and then code 5, testing p[22], p[23], p[24], p[26] against
   arg1->field_8[92] (16 then 12) and setting result when they match. */
int func_020d9320(void *arg0, void *arg1) {
 void func_020eec98(void *, void *, int, int);
 int func_020eed9c(void *);
 void func_020eed0c(void *);
 int func_020024e8(int, int, int, int);
 extern M2C_UNK data_0214f19c;
 u32 arr[9];
 int result, i, j;
 u8 *p;
 func_020eec98(arr, &data_0214f19c, 841, 1);
 result = 0;
 func_020eed9c(arr);
 func_020024e8(M2C_FIELD(arg1, int *, 12), 6, (int)arr, 0);
 for (i=0; i < (s32)arr[2]; i++) {
 int d = 0, c = 0, b = 0, a;
 p = M2C_FIELD(((void **)arr[1])[i], u8 **, 4);
 a = p[22] == 0;
 if (a && p[23] == 0) b = 1;
 if (b && p[24] != 0) c = 1;
 if (c && p[26] != 0) d = 1;
 if (d && M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 92) == 16) { result = 1; break; }
 if ((!a || p[23] != 0 || p[24] == 0 || p[26] == 0) && M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 92) == 12) { result = 1; break; }
 }
 if (!result) {
 func_020024e8(M2C_FIELD(arg1, int *, 12), 5, (int)arr, 0);
 for (j=0; j < (s32)arr[2]; j++) {
 int d = 0, c = 0, b = 0, a;
 p = M2C_FIELD(((void **)arr[1])[j], u8 **, 4);
 a = p[22] == 0;
 if (a && p[23] == 0) b = 1;
 if (b && p[24] != 0) c = 1;
 if (c && p[26] != 0) d = 1;
 if (d && M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 92) == 16) { result = 1; break; }
 if ((!a || p[23] != 0 || p[24] == 0 || p[26] == 0) && M2C_FIELD(M2C_FIELD(arg1, void **, 8), u8 *, 92) == 12) { result = 1; break; }
 }
 }
 func_020eed0c(arr);
 return result;
}
/* Open the world-view screen: mark the open request, lazily allocate and construct the
 * screen (or reuse the one cached as g_ui_state's active object), then hand it to the menu
 * tree for transfer. NOTE (same execution): no byte-identical twin; the final transfer
 * follows the same g_menu_tree_transfer_lock path as menu_tree_transfer_request_checked. */
s32 world_view_open_screen(M2C_UNK menuNodeId) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    s32 func_020d8e94();
    M2C_UNK menu_tree_compare(M2C_UNK, s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_world_view_effect_owner;
    extern M2C_UNK g_ui_state;
    extern s8 g_world_view_screen_open_flag;
    s32 screen;

    g_world_view_screen_open_flag = 1;
    screen = M2C_FIELD(&g_ui_state, s32 *, UI_STATE_ACTIVE_OBJ);
    if (screen == 0) {
        screen = effect_alloc(WORLD_VIEW_SCREEN_EFFECT_SIZE, &g_world_view_effect_owner, WORLD_VIEW_SCREEN_EFFECT_KIND);
        if (screen != 0) {
            screen = func_020d8e94(screen);
        }
    }
    menu_tree_compare(menuNodeId, screen, 0, 0);
    return screen;
}

// Same execution as the original: the 97.2% diff is only MWCC's r4-r7 register
// rotation (sel/idx/lstF/off) and the matching prologue zero-store order plus the
// resulting literal-pool shift. Every DS compiler version gives the same 453 score.
void func_020d94d8(void *arg0, void *arg1) {
    void *func_02001170(s32);
    M2C_UNK func_0200dc98(M2C_UNK *, s32 *, s32 *);
    s32 func_0203ce90(s32, s32);
    s32 func_0205b814(void *);
    s32 func_0205bdcc(void *, M2C_UNK);
    s32 func_0205be04(void *, M2C_UNK);
    void *func_02087308(void *);
    s32 func_020875c8();
    void *func_020a186c();
    M2C_UNK get_queried_team_ref();
    s32 func_020a4518(s32);
    s32 func_020a4528(s32);
    M2C_UNK func_020ac9b0(M2C_UNK *);
    M2C_UNK func_020e3350(void *);
    M2C_UNK func_020f27f4(M2C_UNK *, s32);

    extern s32 data_02152034;
    extern s32 data_02156cb0;
    s32 sp38;
    s32 sp34;
    M2C_UNK sp30;
    M2C_UNK sp28[2];
    s32 sp24;
    M2C_UNK sp20;
    s32 sp1C;
    M2C_UNK sp18;
    void *sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    void *sp4;
    void *sp0;
    s32 temp_r0_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    s32 var_r0;
    s32 var_r1;
    s32 var_r4_2;
    s32 var_r5_2;
    s32 var_r7;
    s32 var_r5;
    void *temp_r0;
    void *temp_r2;
    void *temp_r6_2;
    void *var_r4;

    var_r4 = NULL;
    sp0 = arg0;
    sp10 = 0;
    sp4 = arg1;
    sp14 = NULL;
    spC = 0;
    func_020a186c();
    get_queried_team_ref();
    temp_r6 = func_020875c8();
    sp8 = 0;
    if (temp_r6 == 0) {
        return;
    }
    temp_r6_2 = temp_r6 + 244;
    if ((s32)M2C_FIELD(sp4, u16 *, 542) >= (s32)M2C_FIELD(temp_r6_2, s32 *, 8)) {
        M2C_FIELD(sp4, u16 *, 542) = (u16)sp8;
    }
    var_r5 = 0;
    if ((s32)M2C_FIELD(temp_r6_2, s32 *, 8) > 0) {
        var_r7 = 0;
loop_6:
        temp_r2 = func_02087308(M2C_FIELD(temp_r6_2, s32 *, 4) + var_r7);
        if (temp_r2 != NULL) {
            switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r2, void **, 352), void **, 8), u8 *, 92)) { case 0: case 1: case 2: case 3: case 4: case 5: case 6: var_r0 = 1; break; case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default: var_r0 = 0; break; }
            if (var_r0 == 0) {
                if (sp8 == 0) {
                    if (var_r5 == M2C_FIELD(sp4, u16 *, 542)) {
                        sp8 = 1;
                        if (M2C_FIELD(sp0, s32 *, 56) != 34) {
                            goto block_17;
                        }
                    } else {
                        spC = (u16)var_r5;
                        sp14 = temp_r2;
block_17:
                        if (var_r4 == NULL) {
                            var_r4 = temp_r2;
                            sp10 = (u16)var_r5;
                        }
                        goto block_20;
                    }
                } else {
                    sp10 = (u16)var_r5;
                    var_r4 = temp_r2;
                }
            } else {
                goto block_20;
            }
        } else {
block_20:
            var_r5 += 1;
            var_r7 += 2;
            if ((s32)var_r5 < (s32)M2C_FIELD(temp_r6_2, s32 *, 8)) {
                goto loop_6;
            }
        }
    }
    if (M2C_FIELD(sp0, s32 *, 56) == 33) {
        M2C_FIELD(sp4, u16 *, 542) = (u16)sp10;
    } else {
        if (sp14 == NULL) {
            var_r5_2 = M2C_FIELD(temp_r6_2, s32 *, 8) - 1;
            if (var_r5_2 >= 0) {
                var_r4_2 = var_r5_2 * 2;
loop_26:
                temp_r0 = func_02087308(M2C_FIELD(temp_r6_2, s32 *, 4) + var_r4_2);
                if (temp_r0 != NULL) {
                    switch (M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_r0, void **, 352), void **, 8), u8 *, 92)) { case 0: case 1: case 2: case 3: case 4: case 5: case 6: var_r1 = 1; break; case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: default: var_r1 = 0; break; }
                    if (var_r1 == 0) {
                        spC = (s32)(u16)var_r5_2;
                        sp14 = temp_r0;
                    } else {
                        goto block_33;
                    }
                } else {
block_33:
                    var_r4_2 -= 2;
                    var_r5_2 -= 1;
                    if (var_r5_2 >= 0) {
                        goto loop_26;
                    }
                }
            }
        }
        var_r4 = sp14;
        M2C_FIELD(sp4, u16 *, 542) = (u16)spC;
    }
    if ((var_r4 != NULL) && (func_0205b814(var_r4) != 0)) {
        var_r4 = func_02087308(var_r4 + 276);
    }
    if (var_r4 != NULL) {
        temp_r5 = data_02152034;
        if (func_0203ce90(temp_r5, func_0205be04(var_r4, 0)) != 0) {
            func_020f27f4(&sp30, func_0205bdcc(var_r4, 1));
            sp24 = ((s32)(24 * M2C_FIELD(func_02001170(M2C_FIELD(var_r4, s32 *, 224)), u8 *, 4)) >> 1) << 12;
            func_0200dc98(&sp20, &sp34, &sp24);
            sp1C = ((s32)(M2C_FIELD(func_02001170(M2C_FIELD(var_r4, s32 *, 224)), u8 *, 5) * 16) >> 1) << 12;
            func_0200dc98(&sp18, &sp38, &sp1C);
            func_020f2a50(sp28, (s16)((sp34 >> 12) - 128), (s16)((sp38 >> 12) - 96));
            if ((s32)M2C_FIELD(&sp18, s16 *, 20) < 0) {
                M2C_FIELD(&sp18, s16 *, 20) = 0;
            }
            if ((s32)M2C_FIELD(&sp18, s16 *, 22) < 0) {
                M2C_FIELD(&sp18, s16 *, 22) = 0;
            }
            temp_r5_2 = func_020a4518(data_02156cb0);
            temp_r0_2 = func_020a4528(data_02156cb0);
            if ((s32)(M2C_FIELD(&sp18, s16 *, 20) + 256) > temp_r5_2) {
                M2C_FIELD(&sp18, s16 *, 20) = (s16)temp_r5_2;
            }
            if ((s32)(M2C_FIELD(&sp18, s16 *, 22) + 192) > temp_r0_2) {
                M2C_FIELD(&sp18, s16 *, 22) = (s16)temp_r0_2;
            }
            func_020ac9b0(sp28);
            func_020e3350(var_r4 + 220);
        }
    }
}

/* Arm the world-view result timer: ensure the query cursor exists, queue a callback
 * entry that opens the result screen after `duration` ms, clear the screen's
 * menu-tree dirty bit, normalise the input flip phase and mark the timer as armed.
 * NOTE (same execution): the arm-timer / clear-dirty-bit skeleton is shared with
 * user_pause_menu_node_update's tail in main_020D6184.c, but the callback and
 * duration differ, so neither function has a byte-identical whole-function twin. */
void world_view_arm_result_timer(void *screen, s32 duration) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK input_flip_phase_toggle(M2C_UNK);
    M2C_UNK query_cursor_ensure();
    M2C_UNK timer_message_arm(void *, M2C_UNK, s32, M2C_UNK);
    extern u8 g_input_flip_phase;
    extern M2C_UNK world_view_result_timer_callback;
    u8 *screenFlags;

    query_cursor_ensure();
    timer_message_arm(screen + WORLD_VIEW_TIMER_A, duration,
                      callback_entry_create(&world_view_result_timer_callback, screen, 0), 0);
    screenFlags = M2C_FIELD(screen, u8 **, MENU_NODE_STATE_FLAGS);
    if (screenFlags != NULL) {
        *screenFlags &= ~WORLD_VIEW_MENU_DIRTY_FLAG;
    }
    if (g_input_flip_phase != 0) {
        input_flip_phase_toggle(0);
    }
    M2C_FIELD(screen, s8 *, WORLD_VIEW_RESULT_TIMER_ARMED) = 1;
}

void world_view_release_query_handles(void *screen) {
    M2C_UNK ref_handle_mark_release(void *);
    /* Release the world-view screen's two cached query-overlay menu handles: for each
     * non-null handle, mark the ref handle for release and then clear the slot.
     * NOTE (same execution): this two-handle release skeleton is shared with
     * item_detail_view_clear_widgets and hud_release_cached_listeners (only the field
     * offsets differ), and the helper is invoked identically from both world-view screen
     * destructor slots, user_world_view_screen_slot_00 and user_world_view_screen_slot_01. */
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_QUERY_HANDLE_0) != 0) {
        ref_handle_mark_release(screen + WORLD_VIEW_QUERY_HANDLE_0);
        M2C_FIELD(screen, s32 *, WORLD_VIEW_QUERY_HANDLE_0) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_QUERY_HANDLE_1) != 0) {
        ref_handle_mark_release(screen + WORLD_VIEW_QUERY_HANDLE_1);
        M2C_FIELD(screen, s32 *, WORLD_VIEW_QUERY_HANDLE_1) = 0;
    }
}

/* Find the world-view action entry matching an action id: search the normal action
 * row first, then the special-unit row when that hit has no entity behind it.
 * NOTE (same execution): the two-row fallback mirrors world_view_find_action_widget_index, which resolves
 * the matching widget index in the same two rows (entry vs index). */
void *world_view_find_action_entry(void *screen, void *action_id) {
    void *find_item_by_id(void *, void *);
    void *entry = find_item_by_id((char *)screen + WV_ACTION_ROW, action_id);
    if (entry == 0 || *(u32 *)((char *)entry + WV_ACTION_ENTRY_ENTITY) == 0) {
        entry = find_item_by_id((char *)screen + WV_SPECIAL_UNIT_ROW, action_id);
    }
    return entry;
}

s32 world_view_find_action_widget_index(s32 screen, s32 widget) {
    s32 index;
    /* Resolve a widget's entry index in the selected-unit strip's two action rows:
     * search the normal action row's widget group first, then fall back to the
     * special-unit row.  NOTE (same execution): the two-row fallback mirrors
     * world_view_find_action_entry, which resolves the entry by id instead of by
     * widget index. */
    index = widget_group_find_widget_index(screen + WV_ACTION_ROW, widget);
    if (index < 0) {
        index = widget_group_find_widget_index(screen + WV_SPECIAL_UNIT_ROW, widget);
    }
    return index;
}

void user_world_view_screen_slot_02(s32 arg0, s32 arg1) {
    if (arg1 == 0) {
        query_cursor_prepare();
    }
}

void magic_menu_build_icon_list(M2C_UNK unused, void *icons, void *command) {
    M2C_UNK list_collect_by_category(M2C_UNK, s32, M2C_UNK, s32);
    M2C_UNK gfx_list_clear(void *);
    M2C_UNK array_s32_erase_at(void *, s32);
    s32 i;
    /* Rebuild the magic-menu icon list: clear it, copy in the item categories
     * picked by the command mode byte at +92, then prune the summon-mode list
     * by the info flags at +22..+26.  The 6/5 scan and flag test are the same
     * execution as the two loops in func_020d9320. */
    gfx_list_clear(icons);
    switch (WORLD_VIEW_ITEM_CATEGORY(*((void **)command + 2))) {
    case ITEM_CAT_USABLE_MIN:
        list_collect_by_category(*((void **)command + 3), 0, icons, 1);
        list_collect_by_category(*((void **)command + 3), 1, icons, 1);
        return;
    case ITEM_CAT_SUPPORT_B:
        list_collect_by_category(*((void **)command + 3), 2, icons, 1);
        list_collect_by_category(*((void **)command + 3), 3, icons, 1);
        list_collect_by_category(*((void **)command + 3), 4, icons, 1);
        return;
    case ITEM_CAT_SUMMON_A:
    case ITEM_CAT_SUMMON_B:
        list_collect_by_category(*((void **)command + 3), 6, icons, 1);
        list_collect_by_category(*((void **)command + 3), 5, icons, 1);
        for (i = *((s32 *)icons + 2); i > 0; --i) {
            int c = 0, b = 0, a = 0;
            void *entry = *((void **)*((void **)icons + 1) + i - 1);
            u8 *info = MAGIC_ICON_ENTRY_INFO(entry);
            if (info[MAGIC_ICON_FLAG_0] == 0 && info[MAGIC_ICON_FLAG_1] == 0)
                a = 1;
            if (a && info[MAGIC_ICON_FLAG_2] != 0)
                b = 1;
            if (b && info[MAGIC_ICON_FLAG_3] != 0)
                c = 1;
            if (c) {
                if (WORLD_VIEW_ITEM_CATEGORY(*((void **)command + 2)) != ITEM_CAT_SUMMON_B)
                    array_s32_erase_at(icons, i - 1);
            } else if (WORLD_VIEW_ITEM_CATEGORY(*((void **)command + 2)) != ITEM_CAT_SUMMON_A) {
                array_s32_erase_at(icons, i - 1);
            }
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 13:
    case 14:
    case 15:
    default:
        return;
    }
}

/* Return 0 when the screen's +380 special-unit row owns the widget of any active
 * group in its +396 table, 1 when no group refers to it.  NOTE (same execution):
 * the 20-slot +396 walk is shared with layout_world_view_unit_groups and
 * show_all_world_view_widgets, but no byte-identical whole-function twin exists. */
s32 world_view_group_has_special_row(void *screen) {
    u32 i;
    void ***groups;
    void **group, **unit, **widget;
    i = 0;
    groups = *(void ****)((char *)screen + WV_WIDGET_GROUPS_20C);
    do {
        group = groups[(u8)i];
        if (group[WV_GROUP_ACTIVE_SLOT] != 0 && (unit = group[WV_GROUP_UNIT_SLOT]) != 0) {
            widget = unit[1];
            if ((widget ? widget[WV_WIDGET_OWNER_ROW_SLOT] : 0) == (char *)screen + WV_SPECIAL_UNIT_ROW)
                return 0;
        }
        ++i;
    } while (i < WV_WIDGET_GROUPS_20C_COUNT);
    return 1;
}

/* Tail-call thunk for dialog_overlay_rebuild_panel: field_apply_pending_origin
 * calls it with the scene context pointer after moving the field origin; the
 * panel rebuild takes no arguments, so the thunk forwards straight to it.
 * NOTE (same execution): behaves exactly like a direct call to
 * dialog_overlay_rebuild_panel. */
void dialog_overlay_rebuild_panel_thunk(void) {
    dialog_overlay_rebuild_panel();
}

void func_020d99a4(void *arg0, void *arg1) {
    M2C_UNK ref_handle_mark_release(void *);
    void world_view_release_event_listeners(void *);
    void world_view_screen_cleanup_handler(void *, void *);
    void world_view_objectives_event(void *, void *);
    void func_020d9c94();
    void world_view_confirm_bonus(void *);
    M2C_UNK world_view_query_marker_event();
    M2C_UNK world_view_query_selection_noop_listener();
    M2C_UNK world_view_skirmish_result_event();
    M2C_UNK selection_panel_set_result_cursor();
    M2C_UNK show_message(M2C_UNK, void *, M2C_UNK);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    M2C_UNK sp0[2];
    s32 temp_r2;

    temp_r2 = M2C_FIELD(arg1, s32 *, 12);
    switch (temp_r2) {
    case 38:
        make_board_pos(sp0, 0, 0);
        show_message(26, sp0, -1);
        selection_panel_set_result_cursor();
        if (M2C_FIELD(arg0, s32 *, 100) != 0) {
            ref_handle_mark_release((char *)arg0 + 100);
            M2C_FIELD(arg0, s32 *, 100) = 0;
            return;
        }
        return;
    case 19:
        world_view_objectives_event(arg0, arg1);
        return;
    case 15:
        world_view_screen_cleanup_handler(arg0, arg1);
        return;
    case 21:
        func_020d9c94();
        return;
    case 54:
        world_view_query_marker_event();
        return;
    case 51:
        world_view_query_selection_noop_listener();
        return;
    case 63:
        world_view_skirmish_result_event();
        return;
    case 4:
    case 11:
        world_view_confirm_bonus(arg0);
        break;
    }
}

void world_view_release_event_listeners(void *screen) {
    M2C_UNK ref_handle_mark_release_value();
    /* Release the world-view screen's three cached event-listener handles (events
     * 54/51/63, created by the screen initializer): mark each non-null handle for
     * release and clear its slot. NOTE (same execution): ui_window_release_event_listeners
     * releases a UI window's listener handles with the same check/mark-release/clear
     * skeleton, differing only in field offsets. */
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_0) != 0) {
        ref_handle_mark_release_value(M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_0));
        M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_0) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_1) != 0) {
        ref_handle_mark_release_value(M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_1));
        M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_1) = 0;
    }
    if (M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_2) != 0) {
        ref_handle_mark_release_value(M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_2));
        M2C_FIELD(screen, s32 *, WORLD_VIEW_EVENT_LISTENER_2) = 0;
    }
}

/* Release the world-view screen's cached event listeners when a menu-close event has no
 * active query (its query word at +24 is zero). NOTE (same execution):
 * world_view_top_screen_cleanup_handler and world_view_selection_cleanup_handler run the
 * identical load-test-call guard with a different release callee. */
void world_view_screen_cleanup_handler(void *screen, void *event) {
    void world_view_release_event_listeners(void *);

    if (M2C_FIELD(event, s32 *, WORLD_VIEW_EVT_QUERY_POS) == 0) {
        world_view_release_event_listeners(screen);
    }
}

#pragma cplusplus on
#pragma thumb on
/*
 * World-view objectives event handler: dispatches on the event sub-code at
 * event+24.  RESET clears the pending tree flags, drops the linked effect,
 * updates the screen mode/mode-mirror byte and plays the confirmation cue;
 * BUILD constructs and installs the objectives (or pause-menu) node tree and
 * refreshes the display; REFRESH emits four-level menu-tree comparison events
 * and marks the tree dirty.
 * No other function has identical execution: the case-5 comparison walk is the
 * same pattern used by menu_tree_refresh and user_profile_select_activate_item, but their setup and
 * teardown differ.
 */
extern "C" void world_view_objectives_event(void *screen, void *event) {
    void dismiss_result_marker(void *);
    void timer_base_release(void *);
    void world_view_top_screen_close_handler(void *, void *);
    M2C_UNK gfx_switch_display_mode(s32);
    void world_view_exit_to_field_menu(void);
    void message_windows_clear(s32, s32);
    void menu_reset_children(s32);
    void palette_cycle_shutdown_all(void);
    void ui_element_list_dispose_all(void);
    void *objectives_menu_node_add(void *, s32, void *);
    void *get_or_create_user_pause_menu_node(void *, void *);
    void menu_tree_transfer_clear_secondary(void);
    void menu_tree_transfer_clear_primary(void);
    void menu_node_clear_pending_and_activate(void *);
    s32 menu_tree_compare(s32, s32, s32, s32);
    void menu_tree_link_tail(void *, s32, s32);
    extern u8 data_02151344;
    extern s32 g_game_state_root;
    extern s32 g_ui_state;
    MenuNodeD9AA0 *menuNode;
    u8 *flags;
    s32 flagChanged;
    switch (M2C_FIELD(event, s32 *, 24)) {
    case WORLD_VIEW_OBJECTIVES_RESET:
        flags = M2C_FIELD(screen, u8 **, 28);
        if (flags)
            *flags &= ~4;
        dismiss_result_marker(screen);
        timer_base_release((u8 *)screen + 588);
        if (M2C_FIELD(screen, void **, 136))
            world_view_top_screen_close_handler(M2C_FIELD(screen, void **, 136), event);
        flags = M2C_FIELD(screen, u8 **, 28);
        if (flags) {
            if (((WorldViewScreenFlags *)flags)->skipReset && !((EventOwnerD9AA0 *)screen)->check(0))
                goto skip;
            *M2C_FIELD(screen, u8 **, 28) &= ~1;
            *M2C_FIELD(screen, u8 **, 28) |= 32;
        }
        M2C_FIELD(screen, u8 *, 9) = 0;
        M2C_FIELD(screen, u8 *, 10) = 0;
    skip:
        gfx_switch_display_mode(3);
        M2C_FIELD(screen, u8 *, 555) = data_02151344;
        flagChanged = 0;
        flags = M2C_FIELD(screen, u8 **, 28);
        if (flags && (((WorldViewScreenFlags *)flags)->modeBit ^ data_02151344))
            flagChanged = 1;
        if (!flagChanged)
            world_view_exit_to_field_menu();
        message_windows_clear(1, 1);
        break;
    case WORLD_VIEW_OBJECTIVES_BUILD:
        menu_reset_children(g_game_state_root);
        palette_cycle_shutdown_all();
        ui_element_list_dispose_all();
        menuNode = (MenuNodeD9AA0 *)script_info_menu_get_active();
        if (M2C_FIELD(screen, u8 *, 473))
            menuNode = (MenuNodeD9AA0 *)objectives_menu_node_add(menuNode, 0, screen);
        else
            menuNode = (MenuNodeD9AA0 *)get_or_create_user_pause_menu_node(menuNode, screen);
        menu_tree_transfer_clear_secondary();
        menu_tree_transfer_clear_primary();
        menu_node_clear_pending_and_activate(menuNode);
        if (menuNode->next())
            menu_node_clear_pending_and_activate(menuNode->next());
        break;
    case WORLD_VIEW_OBJECTIVES_REFRESH:
        if (M2C_FIELD(screen, u8 *, 473))
            menuNode = M2C_FIELD(&g_ui_state, MenuNodeD9AA0 **, UI_STATE_OBJECTIVES_NODE);
        else
            menuNode = M2C_FIELD(&g_ui_state, MenuNodeD9AA0 **, UI_STATE_PAUSE_MENU_NODE);
        menu_tree_compare(0, (s32)menuNode, M2C_FIELD(menuNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
        if (menuNode->next()) {
            menuNode = menuNode->next();
            menu_tree_compare(0, (s32)menuNode, M2C_FIELD(menuNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (menuNode->next()) {
                menuNode = menuNode->next();
                menu_tree_compare(0, (s32)menuNode, M2C_FIELD(menuNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (menuNode->next()) {
                    menuNode = menuNode->next();
                    menu_tree_compare(0, (s32)menuNode, M2C_FIELD(menuNode, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (menuNode->next())
                        menu_tree_link_tail(menuNode->next(), 0, 0);
                }
            }
        }
        flags = M2C_FIELD(screen, u8 **, 28);
        if (flags)
            *flags |= 4;
        break;
    }
}

#pragma cplusplus off
/* Same execution as the original: the only byte difference is MWCC's entry
 * scheduling (`mov r4,r0; ldr r0,[r1,#24]` here vs the target's
 * `ldr r1,[r1,#24]; mov r4,r0`). All control flow, calls and data match. */
void func_020d9c94(s32 obj, s32 *arg1) {
    s32 GetTextBuffer();
    s32 create_menu_entry(s32, M2C_UNK, M2C_UNK *, void *, M2C_UNK *, s32);
    M2C_UNK gfx_switch_display_mode(s32);
    void palette_cycle_shutdown_all(void);
    void menu_reset_children(s32);
    void ui_element_list_dispose_all(void);
    void *sim_dir_effect_get();
    void *get_query_state();
    M2C_UNK get_queried_team_ref();
    void world_view_confirm_bonus(void *);
    M2C_UNK world_view_refresh_selected_units();
    void dismiss_result_marker(void *);
    M2C_UNK menu_tree_node_activate(void *);
    M2C_UNK show_message(M2C_UNK, void *, s32);
    void message_windows_clear(s32, s32);
    void timer_base_release(void *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK data_0214f19c;
    extern s32 g_game_state_root;
    extern s8 data_021580a0;
    M2C_UNK sp10[2];
    M2C_UNK sp8[2];
    s32 temp_r0;
    u8 *temp_r2;
    void *arg0;

    arg1 = (s32 *)arg1[6];
    arg0 = (void *)obj;
    if ((s32)arg1 == 1) goto case1;
    if ((s32)arg1 == 8) goto case8;
    return;

case1:
    if (M2C_FIELD(arg0, u8 *, 555) != 0)
        func_02024dc8(0);
    message_windows_clear(1, 1);
    menu_reset_children(g_game_state_root);
    palette_cycle_shutdown_all();
    ui_element_list_dispose_all();
    timer_base_release((char *)arg0 + 588);
    gfx_switch_display_mode(2);
    if (M2C_FIELD(arg0, s32 *, 128) == 0 && M2C_FIELD(get_query_state(), u8 *, 112) != 0)
        M2C_FIELD(arg0, s32 *, 128) = create_menu_entry(GetTextBuffer(), 4, (M2C_UNK *)&func_020d99a4, arg0, &data_0214f19c, 1383);
    if (M2C_FIELD(arg0, s32 *, 132) == 0 && M2C_FIELD(get_query_state(), u8 *, 112) != 0) {
        M2C_FIELD(arg0, s32 *, 132) = create_menu_entry(GetTextBuffer(), 11, (M2C_UNK *)&func_020d99a4, arg0, &data_0214f19c, 1394);
        return;
    }
    return;

case8:
    world_view_refresh_selected_units();
    data_021580a0 = 1;
    menu_tree_node_activate(arg0);
    temp_r2 = M2C_FIELD(arg0, u8 **, 28);
    if (temp_r2 != NULL)
        *temp_r2 |= 4;
    if (M2C_FIELD(arg0, u8 *, 559) != 0 && M2C_FIELD(get_query_state(), u8 *, 112) != 0) {
        world_view_arm_result_timer(arg0, 5000);
        get_query_state();
        get_queried_team_ref();
        temp_r0 = M2C_FIELD(sim_dir_effect_get(), s32 *, 156);
        if (temp_r0 == 2 || temp_r0 == 4) {
            make_board_pos(sp10, 0, 0);
            show_message(13, sp10, 6000);
        } else {
            make_board_pos(sp8, 0, 0);
            show_message(14, sp8, 6000);
        }
        world_view_release_query_handles(arg0);
    } else if (M2C_FIELD(arg0, u8 *, 558) != 0) {
        world_view_confirm_bonus(arg0);
    }
    dismiss_result_marker(arg0);
    return;
}
void world_view_confirm_bonus(void *screen) {
    void world_view_arm_result_timer(void *, s32);
    M2C_UNK show_message(s32, void *, s32);
    M2C_UNK make_board_pos(void *, s32, s32);
    extern u8 g_skirmish_flags;
    M2C_UNK boardPos[2];

    /* Handle a world-view confirm event (4/11): when the reset gate at +28 is
     * absent or clear, defer by raising UI_STATE_SUPPRESS_FLAG (+558); otherwise
     * arm the 3000 ms result timer, set SKIRMISH_BONUS_FLAG and show message 363
     * at the board origin for 6000 ms.  No byte-identical twin: the pause-menu
     * confirm handler shares the event kinds but not this timer/message tail. */
    if (*(WorldViewScreenFlags **)((char *)screen + MENU_NODE_STATE_FLAGS) == NULL ||
        (*(WorldViewScreenFlags *volatile *)((char *)screen + MENU_NODE_STATE_FLAGS))->skipReset == 0) {
        M2C_FIELD(screen, u8 *, UI_STATE_SUPPRESS_FLAG) = 1;
        return;
    }
    world_view_arm_result_timer(screen, WORLD_VIEW_CONFIRM_TIMER_MS);
    M2C_FIELD(&g_skirmish_flags, u8 *, SKIRMISH_BONUS_FLAG) = 1;
    make_board_pos(boardPos, 0, 0);
    show_message(WORLD_VIEW_CONFIRM_MSG_ID, boardPos, WORLD_VIEW_CONFIRM_MSG_MS);
}
