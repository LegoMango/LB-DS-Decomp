/* 3 functions from 0x020987AC to 0x02099754 (main), found by ds-decomp. */
#include "common.h"

typedef struct Unit Unit;
typedef struct VObj VObj;

typedef struct {
    u8 pad00[4];
    Unit **items;
    s32 count;
} UnitList;

typedef struct VObj {
    void **funcs;
    u8 pad04[4];
    s32 field08;
    u8 pad0c[12];
    s32 field18;
    u8 pad1c[8];
    s32 field24;
} VObj;

struct Unit {
    u8 pad00[12];
    u16 timer;
    u8 flagE;
    u8 pad0f;
    s32 state;
    s32 prev;
    s32 field18;
    u8 flag1c;
    u8 pad1d[3];
    u8 *sub20;
    u8 pad24[8];
    u8 flag2c;
    u8 pad2d[3];
    s32 field30;
    u8 pad34[4];
    VObj *vt;
    u8 pad3c[8];
    s32 field44;
    u8 pad48[5];
    u8 flag4d;
    u8 pad4e[2];
    s32 field50;
    u8 pad54[4];
    s32 field58;
    u8 flag5c;
    u8 flag5d;
    u8 pad5e[2];
    s32 field60;
    u8 pad64[44];
    u16 counter90;
};

typedef struct {
    void *pad00;
    UnitList *list;
    u8 pad08[4];
    void *field0c;
    u8 pad10[12];
    s32 counter;
} Arg;

typedef struct {
    s32 save0;
    s32 save4;
    u8 *p;
    s32 save0c;
    s32 save10;
    s32 result;
    s32 save18;
    s32 i;
    u8 *arg8;
    u8 buf[28];
    u8 t40[8];
    u8 t48[8];
    u8 t50[8];
    u8 t58[8];
    u8 t60[8];
    u8 t68[8];
    u8 t70[8];
    u8 t78[8];
    Unit *obj;
} Frame;

void unit_process_query_targets(void *a, void *b, s32 c);
void scan_query_positions_spawn_orders(void *a, s32 b);

extern s32 g_current_floor;
extern u8 empty_action_desc[];
extern u8 data_0214b838[];
extern u8 data_0214b830[];
extern u8 data_0214b82c[];

void unit_process_query_targets(void *a, void *b, s32 c);
void scan_query_positions_spawn_orders(void *a, s32 b);
s32 submit_order_move_command(void *a, void *b, s32 c);
void unit_refresh_all_query_targets(void *a, s32 b);
s32 squad_refs_within_action_range(void *);
s32 func_0209cf68(void *);
void sim_issue_stop_order_to_selected_units(void *);
void func_0209b97c(void *);
void action_pick_target_pos_from_queried_unit(void *, void *);
s32 get_other_team_state(void *);
void entity_ref_list_copy_ctor(void *, void *);
void array_entity_ref_slot_00(void *);
s32 action_has_valid_target(void *);
s32 unit_cancel_targets(void *);
void unit_cancel_target_and_tracking(void);
void unit_update_target_tracking(void *, s32);
void unit_target_tracker_set(void *);
void unit_refresh_tracking_marker(void *);
void func_0209c774(void *, s32);
Unit *unit_find_tracking_effect(Unit *, s32);
s32 resolve_unit_target(void *);
s32 action_unit_target_distance(void *, s32);
s32 unit_refresh_target_value(void *);
s32 action_resolve_target_tile(void *, void *);
s32 pick_action_target_pos_from_query(void *, void *);
void func_0209be0c(void *);
s32 ai_group_count_army_units(void *);
void ai_controller_periodic_tick_noop(void *);
s32 func_0209bcb8(void);
void squad_refresh_special_tile_flag(void *);
s32 func_0209dcd4(void *, void *, s32);
void submit_command(void *, void *, s32, s32);
void sim_scatter_move_entity_command(void *, s32, void *);
void order_transfer_targets_to_command(void *, s32, s32);
void finalize_unit_order_by_id(void *, s32);
void unit_refresh_pending_command_targets(void *, s32);
s32 board_pos_registry_get(void);
void *board_pos_registry_lookup(s32, void *);
s32 unit_cache_selected_target_pos(void *);
void user_army_squad_act_on_queried_unit(void *);
void squad_copy_refreshed_ref_pos(void *, void *);
void copy_board_pos_from_state(void *, void *);
void dir_effect_board_pos(void *, s32, void *);
s32 rng_below(s32);
u64 s32_divmod(s32, s32);
u64 u32_divmod(s32, s32);
void *get_selected_unit(void *);
s32 sim_team_get_id(s32);
void *make_move_order(s32, void *, void *, void *);
void pair_vec_take(void *, void *, s32);
s32 inventory_count_free_in_category(s32, s32);
s32 user_job_effects_ready(void);
void user_job_prune_target_tiles(VObj *);
s32 copy_byte_board_pos(void *, void *);
void vector2u8_init(void *);
Unit *array_s32_erase_at(UnitList *, s32);
s32 entity_has_action_id(void *, s32);

#pragma thumb on
void func_020987ac(register Arg *arg0 asm("r7")) {
    Frame sp;
    Unit *n;
    s32 prev;
    s32 x;
    s32 y;
    s32 t;

    arg0->counter = arg0->counter + 1;
    scan_query_positions_spawn_orders(arg0, arg0->counter);
    if ((u32)(u32_divmod(arg0->counter, 5) >> 32) == 0) {
        unit_refresh_all_query_targets(arg0, 1);
        ai_controller_periodic_tick_noop(arg0);
        return;
    }
    unit_refresh_pending_command_targets(arg0, 0);
    {
        UnitList *list = arg0->list;
        sp.i = 1;
        if (list->count <= 1)
            return;
        sp.p = (u8 *)list->items + 4;
    }
    sp.arg8 = (u8 *)arg0 + 8;
loop:
    sp.obj = *(Unit **)sp.p;
    if (sp.obj->flag4d != 0) {
        unit_process_query_targets(arg0, &sp.obj, 1);
    }
    if (sp.obj->state != 1 && sp.obj->vt != NULL) {
        ((void (*)(VObj *))sp.obj->vt->funcs[1])(sp.obj->vt);
    }
    unit_refresh_tracking_marker(sp.obj);
    if (sp.obj->state == 3 || sp.obj->state == 4 || sp.obj->state == 11) {
        sp.obj->counter90 = sp.obj->counter90 + 1;
    }
    sp.obj->timer = sp.obj->timer + 1;
    switch (sp.obj->state) {
    case 1:
        x = 0;
        unit_cancel_targets(sp.obj);
        if (sp.obj->flag5d != 0) {
            unit_update_target_tracking(sp.obj, 0);
        }
        if (sp.obj->timer > 5) {
            n = board_pos_registry_lookup(board_pos_registry_get(), sp.arg8);
            if (n != NULL && n->prev > 0) {
                if (sp.obj->flag5d == 0) {
                    x = 1;
                } else {
                    x = 0;
                }
            } else {
                x = 1;
            }
        }
        if (x == 0)
            break;
        n = array_s32_erase_at(arg0->list, sp.i);
        if (n == NULL)
            return;
        ((void (*)(VObj *))n->vt->funcs[1])(n->vt);
        return;

    case 4:
        t = sp.obj->timer;
        if (t % 8 == 0) {
            user_army_squad_act_on_queried_unit(sp.obj);
            break;
        }
        if ((t + 1) % 4 == 0) {
            copy_board_pos_from_state(&sp.t50, arg0->field0c);
            sim_scatter_move_entity_command(sp.obj, 0, &sp.t50);
            break;
        }
        if ((u32)(s32_divmod(t, 5) >> 32) != 0)
            break;
        prev = 1;
        get_other_team_state(sp.arg8);
        dir_effect_board_pos(&sp.t78, g_current_floor, sp.arg8);
        if (unit_cache_selected_target_pos(sp.obj) != 0) {
            squad_copy_refreshed_ref_pos(&sp.buf[22], sp.obj);
            n = get_selected_unit(&sp.buf[22]);
            if (n != NULL && *(u16 *)((u8 *)n + 416) < 700) {
                squad_copy_refreshed_ref_pos(&sp.buf[20], sp.obj);
                sp.buf[24] = sp.buf[20];
                sp.buf[25] = sp.buf[21];
                func_0209be0c(sp.obj);
                break;
            }
        }
        if (unit_cache_selected_target_pos(sp.obj) != 0) {
            if ((u8)((u32 *)sp.obj->sub20)[2] == 1) {
                prev = 0;
            }
        }
        copy_byte_board_pos(&sp.t48, &sp.t78);
        sim_scatter_move_entity_command(sp.obj, prev, &sp.t48);
        break;

    case 5:
        sp.save0c = sp.obj->timer;
        sp.obj->flag1c = 1;
        if (sp.save0c % 4 == 0) {
            user_army_squad_act_on_queried_unit(sp.obj);
        }
        if (func_0209cf68(sp.obj) != 0) {
            sp.obj->timer = 0;
            break;
        }
        sp.obj->counter90 = sp.obj->counter90 + 1;
        if ((u32)sp.save0c <= 20)
            break;
        sp.obj->flag1c = 0;
        prev = sp.obj->prev;
        if (prev == 12 || prev == 0) {
            unit_cancel_targets(sp.obj);
            order_transfer_targets_to_command(arg0, 0, sp.obj->field30);
            break;
        }
        if (prev != sp.obj->state && sp.obj->state != 1) {
            if (sp.obj->vt != NULL) {
                sp.buf[19] = prev;
                if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[19]) != 0) {
                    switch (prev) {
                    case 2:
                    case 3:
                    case 5:
                    case 7:
                    case 8:
                    case 10:
                    case 11:
                        sp.obj->prev = sp.obj->state;
                        break;
                    }
                    sp.obj->state = sp.buf[19];
                    if (prev != 10) {
                        sp.obj->timer = 0;
                    }
                }
            } else {
                switch (prev) {
                case 1:
                    unit_cancel_targets(sp.obj);
                    break;
                case 5:
                case 8:
                case 10:
                    sp.obj->prev = sp.obj->state;
                    break;
                }
                sp.obj->state = prev;
                if (prev != 10) {
                    sp.obj->timer = 0;
                }
            }
        }
        sp.obj->timer = sp.save0c;
        sp.obj->prev = 0;
        break;

    case 2:
        sp.save18 = sp.obj->timer;
        y = sp.obj->field58;
        sp.obj->counter90 = sp.obj->counter90 + 1;
        if (action_has_valid_target(sp.obj) == 0 && sp.obj->vt == NULL && (u8)((u32 *)sp.obj->sub20)[2] != 0) {
            if (sp.obj->state != 3 && sp.obj->state != 1) {
                if (sp.obj->vt != NULL) {
                    sp.buf[18] = 3;
                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[18]) != 0) {
                        sp.obj->prev = sp.obj->state;
                        sp.obj->state = sp.buf[18];
                        sp.obj->timer = 0;
                    }
                } else {
                    sp.obj->state = 3;
                    sp.obj->timer = 0;
                }
            }
            order_transfer_targets_to_command(arg0, 0, sp.obj->field30);
            break;
        }
        x = inventory_count_free_in_category(get_other_team_state(sp.arg8), 1);
        if (sp.obj->timer == 1) {
            sp.obj->flagE = 0;
            y = unit_refresh_target_value(sp.obj);
        }
        if (sp.obj->timer % 4 == 0) {
            y = unit_refresh_target_value(sp.obj);
        }
        if ((sp.obj->timer + 4) % 16 == 0) {
            if (sp.obj->flag1c == 0 && sp.obj->flagE == 0) {
                if (submit_order_move_command(arg0, sp.obj, 0) != 0)
                    break;
            }
            if (sp.save18 > 15) {
                copy_byte_board_pos(&sp.t40, empty_action_desc);
                sim_scatter_move_entity_command(sp.obj, 0, &sp.t40);
            }
        }
        if (sp.save18 <= sp.obj->field50 && x > 1) {
            if ((u32)y < (u32)sp.obj->field18)
                break;
            if (resolve_unit_target(sp.obj) == 0)
                break;
        }
        if (sp.obj->field18 != 0 && (u32)y < (u32)sp.obj->field18) {
            if ((u8)((u32 *)sp.obj->sub20)[2] < 1) {
                if (sp.obj->vt == NULL || sp.obj->vt->field18 != 0)
                    unit_cancel_targets(sp.obj);
                goto case2_tail;
            }
            if ((u32)x <= 2 && sp.obj->timer > sp.obj->field50 && ai_group_count_army_units(arg0) > 10 && sp.obj->vt != NULL) {
                prev = sp.obj->vt->field24;
                if (prev == 5) {
                    if (func_0209dcd4(arg0, sp.obj, 6) == 0) {
                        func_0209dcd4(arg0, sp.obj, 0);
                    }
                    if (sp.obj->state != 7 && sp.obj->state != 1) {
                        if (sp.obj->vt != NULL) {
                            sp.buf[17] = 7;
                            if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[17]) != 0) {
                                sp.obj->prev = sp.obj->state;
                                sp.obj->state = sp.buf[17];
                                sp.obj->timer = 0;
                            }
                        } else {
                            sp.obj->state = 7;
                            sp.obj->timer = 0;
                        }
                    }
                    func_0209c774(sp.obj, 1);
                    unit_cache_selected_target_pos(sp.obj);
                    unit_refresh_target_value(sp.obj);
                    goto case2_tail;
                }
                if (prev == 4) {
                    if (rng_below(10) > 4) {
                        if (func_0209dcd4(arg0, sp.obj, 6) == 0) {
                            if (sp.obj->state != 7 && sp.obj->state != 1) {
                                if (sp.obj->vt != NULL) {
                                    sp.buf[16] = 7;
                                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[16]) != 0) {
                                        sp.obj->prev = sp.obj->state;
                                        sp.obj->state = sp.buf[16];
                                        sp.obj->timer = 0;
                                    }
                                } else {
                                    sp.obj->state = 7;
                                    sp.obj->timer = 0;
                                }
                            }
                            func_0209c774(sp.obj, 1);
                        }
                    } else {
                        if (func_0209dcd4(arg0, sp.obj, 5) == 0) {
                            if (sp.obj->state != 7 && sp.obj->state != 1) {
                                if (sp.obj->vt != NULL) {
                                    sp.buf[15] = 7;
                                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[15]) != 0) {
                                        sp.obj->prev = sp.obj->state;
                                        sp.obj->state = sp.buf[15];
                                        sp.obj->timer = 0;
                                    }
                                } else {
                                    sp.obj->state = 7;
                                    sp.obj->timer = 0;
                                }
                            }
                            func_0209c774(sp.obj, 1);
                        }
                    }
                    user_job_prune_target_tiles(sp.obj->vt);
                    squad_refresh_special_tile_flag(sp.obj);
                    unit_cache_selected_target_pos(sp.obj);
                    unit_refresh_target_value(sp.obj);
                    goto case2_tail;
                }
            }
            goto case2_tail;
        }
        if (sp.obj->field18 == 0) {
            resolve_unit_target(sp.obj);
        } else {
            if (sp.obj->state != 7 && sp.obj->state != 1) {
                if (sp.obj->vt != NULL) {
                    sp.buf[14] = 7;
                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[14]) != 0) {
                        sp.obj->prev = sp.obj->state;
                        sp.obj->state = sp.buf[14];
                        sp.obj->timer = 0;
                    }
                } else {
                    sp.obj->state = 7;
                    sp.obj->timer = 0;
                }
            }
            func_0209c774(sp.obj, 1);
        }
    case2_tail:
        if ((u32)sp.save18 > 150) {
            if (sp.obj->vt != NULL && user_job_effects_ready() != 0) {
                if (sp.obj->state != 7 && sp.obj->state != 1) {
                    if (sp.obj->vt != NULL) {
                        sp.buf[13] = 7;
                        if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[13]) != 0) {
                            sp.obj->prev = sp.obj->state;
                            sp.obj->state = sp.buf[13];
                            sp.obj->timer = 0;
                        }
                    } else {
                        sp.obj->state = 7;
                        sp.obj->timer = 0;
                    }
                }
            } else {
                finalize_unit_order_by_id(arg0, sp.obj->field30);
            }
        }
        break;

    case 3:
        if ((u8)((u32 *)sp.obj->sub20)[2] == 0) {
            if (sp.obj->vt == NULL || sp.obj->vt->field18 != 4)
                break;
            if (sp.obj->state != 1) {
                if (sp.obj->vt != NULL) {
                    sp.buf[12] = 1;
                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[12]) != 0) {
                        sp.obj->state = sp.buf[12];
                        sp.obj->timer = 0;
                    }
                } else {
                    unit_cancel_targets(sp.obj);
                    sp.obj->state = 1;
                    sp.obj->timer = 0;
                }
            }
            break;
        }
        vector2u8_init(&sp.t70);
        if (action_resolve_target_tile(sp.obj, &sp.t70) == 0) {
            if (sp.obj->vt == NULL || sp.obj->vt->field18 != 4)
                break;
            if (sp.obj->state != 1) {
                if (sp.obj->vt != NULL) {
                    sp.buf[9] = 1;
                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[9]) != 0) {
                        sp.obj->state = sp.buf[9];
                        sp.obj->timer = 0;
                    }
                } else {
                    sp.obj->state = 1;
                    sp.obj->timer = 0;
                }
            }
            break;
        }
        if (sp.obj->flag1c == 0 && sp.obj->flagE == 0 && squad_refs_within_action_range(sp.obj) == 0) {
            if (sp.obj->flag1c == 0) {
                if (sp.obj->timer > 35) {
                    x = sim_team_get_id(get_other_team_state(sp.arg8));
                    sp.obj->flagE = 1;
                    submit_command(sp.obj, make_move_order(x, sp.obj->sub20, &sp.t70, data_0214b830), 1, 20);
                    if (sp.obj->state != 7 && sp.obj->state != 1) {
                        if (sp.obj->vt != NULL) {
                            sp.buf[10] = 7;
                            if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[10]) != 0) {
                                sp.obj->prev = sp.obj->state;
                                sp.obj->state = sp.buf[10];
                                sp.obj->timer = 0;
                            }
                        } else {
                            sp.obj->state = 7;
                            sp.obj->timer = 0;
                        }
                    }
                    break;
                }
                if (sp.obj->field44 == 23)
                    break;
                action_pick_target_pos_from_queried_unit(&sp.t68, sp.obj);
                if (sp.t68[4] == empty_action_desc[4] && sp.t68[5] == empty_action_desc[5] && pick_action_target_pos_from_query(sp.obj, &sp.t68) == 0 &&
                    sp.obj->flag4d != 0) {
                    finalize_unit_order_by_id(arg0, sp.obj->field30);
                    break;
                }
                x = sim_team_get_id(get_other_team_state(sp.arg8));
                submit_command(sp.obj, make_move_order(x, sp.obj->sub20, &sp.t68, data_0214b838), 1, 20);
                break;
            }
        }
        x = sim_team_get_id(get_other_team_state(sp.arg8));
        submit_command(sp.obj, make_move_order(x, sp.obj->sub20, &sp.t70, data_0214b838), 1, 20);
        if (sp.obj->state != 7 && sp.obj->state != 1) {
            if (sp.obj->vt != NULL) {
                sp.buf[11] = 7;
                if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[11]) != 0) {
                    sp.obj->prev = sp.obj->state;
                    sp.obj->state = sp.buf[11];
                    sp.obj->timer = 0;
                }
            } else {
                sp.obj->state = 7;
                sp.obj->timer = 0;
            }
        }
        break;

    case 7:
        if (sp.obj->vt != NULL && sp.obj->vt->field18 == 3 && sp.obj->state != 3 && sp.obj->state != 1) {
            if (sp.obj->vt != NULL) {
                sp.buf[8] = 3;
                if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[8]) != 0) {
                    sp.obj->prev = sp.obj->state;
                    sp.obj->state = sp.buf[8];
                    sp.obj->timer = 0;
                }
            } else {
                sp.obj->state = 3;
                sp.obj->timer = 0;
            }
            break;
        }
        if (sp.obj->flag5c != 0 && sp.obj->flag5d == 0) {
            unit_target_tracker_set(sp.obj);
        }
        if (sp.obj->flag2c == 0) {
            sp.obj->flag2c = 1;
        }
        x = resolve_unit_target(sp.obj);
        if (sp.obj->timer % 2 == 0) {
            func_0209b97c(sp.obj);
            func_0209c774(sp.obj, 0);
        }
        sp.result = 0;
        y = action_unit_target_distance(sp.obj, 0);
        sp.save0 = (s32)sp.obj;
        if ((u32)(s32_divmod(sp.obj->timer + 3, 5) >> 32) == 0) {
            if ((x != 0 && y < ((Unit *)x)->flag2c) || (x == 0 && y < 6)) {
                if (sp.obj->state != 11 && sp.obj->state != 1) {
                    if (sp.obj->vt != NULL) {
                        sp.buf[7] = 11;
                        if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[7]) != 0) {
                            sp.obj->prev = sp.obj->state;
                            sp.obj->state = sp.buf[7];
                            sp.obj->timer = 0;
                        }
                    } else {
                        sp.obj->state = 11;
                        sp.obj->timer = 0;
                    }
                }
                break;
            }
            sp.result = submit_order_move_command(arg0, (Unit *)sp.save0, 0);
        }
        if (sp.result == 0 && (u32)(s32_divmod(sp.obj->timer + 2, 10) >> 32) == 0) {
            copy_byte_board_pos(&sp.t60, empty_action_desc);
            if (action_resolve_target_tile(sp.obj, &sp.t60) == 0) {
                if (sp.obj->state != 3 && sp.obj->state != 1) {
                    if (sp.obj->vt != NULL) {
                        sp.buf[6] = 3;
                        if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[6]) != 0) {
                            sp.obj->prev = sp.obj->state;
                            sp.obj->state = sp.buf[6];
                            sp.obj->timer = 0;
                        }
                    } else {
                        sp.obj->state = 3;
                        sp.obj->timer = 0;
                    }
                }
                break;
            }
            if ((x != 0 && y < ((Unit *)x)->flag2c) || (x == 0 && y < 6)) {
                if (sp.obj->state != 11 && sp.obj->state != 1) {
                    if (sp.obj->vt != NULL) {
                        sp.buf[5] = 11;
                        if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[5]) != 0) {
                            sp.obj->prev = sp.obj->state;
                            sp.obj->state = sp.buf[5];
                            sp.obj->timer = 0;
                        }
                    } else {
                        sp.obj->state = 11;
                        sp.obj->timer = 0;
                    }
                }
                goto case7_tail;
            } else if (x != 0 && y < ((Unit *)x)->flag2c + 17 && sp.obj->timer > 35 && sp.obj->flag1c == 0 && sp.obj->flagE == 0) {
                submit_order_move_command(arg0, sp.obj, 0);
            }
        }
    case7_tail:
        if (sp.obj->timer > 20 && sp.obj->vt != NULL && sp.obj->vt->field24 != 6 && func_0209bcb8() != 0) {
            sp.obj->timer = 10;
        }
        if (sp.obj->state == 7 && sp.obj->flag5d != 0 && sp.obj->flag5c != 0 && sp.obj->state != 9 && sp.obj->state != 1) {
            if (sp.obj->vt != NULL) {
                sp.buf[4] = 9;
                if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[4]) != 0) {
                    sp.obj->state = sp.buf[4];
                    sp.obj->timer = 0;
                }
            } else {
                sp.obj->state = 9;
                sp.obj->timer = 0;
            }
        }
        break;

    case 8:
        if (sp.obj->timer <= 5)
            break;
        if (func_0209cf68(sp.obj) != 0)
            break;
        sp.save10 = sp.obj->timer;
        prev = sp.obj->prev;
        if (prev == 12 || prev == 0) {
            if (sp.obj->vt != NULL) {
                if (sp.obj->state != 3 && sp.obj->state != 1) {
                    if (sp.obj->vt != NULL) {
                        sp.buf[3] = 3;
                        if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[3]) != 0) {
                            sp.obj->prev = sp.obj->state;
                            sp.obj->state = sp.buf[3];
                            sp.obj->timer = 0;
                        }
                    } else {
                        sp.obj->state = 3;
                        sp.obj->timer = 0;
                    }
                }
            } else {
                order_transfer_targets_to_command(arg0, 0, sp.obj->field30);
            }
            goto case8_done;
        }
        if (prev != sp.obj->state && sp.obj->state != 1) {
            if (sp.obj->vt != NULL) {
                sp.buf[2] = prev;
                if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[2]) != 0) {
                    switch (prev) {
                    case 2:
                    case 3:
                    case 5:
                    case 7:
                    case 8:
                    case 10:
                    case 11:
                        sp.obj->prev = sp.obj->state;
                        break;
                    }
                    sp.obj->state = sp.buf[2];
                    if (prev != 10) {
                        sp.obj->timer = 0;
                    }
                }
            } else {
                switch (prev) {
                case 1:
                    unit_cancel_targets(sp.obj);
                    break;
                case 5:
                case 8:
                case 10:
                    sp.obj->prev = sp.obj->state;
                    break;
                }
                sp.obj->state = prev;
                if (prev != 10) {
                    sp.obj->timer = 0;
                }
            }
        }
        sp.obj->timer = sp.save10;
    case8_done:
        sp.obj->prev = 8;
        break;

    case 9:
        n = unit_find_tracking_effect(sp.obj, sp.obj->field60);
        x = 0;
        if (n != NULL) {
            if (n->vt->field08 > 0) {
                x = 1;
            } else {
                x = 0;
            }
        }
        if (x != 0 && (u32)(s32_divmod(sp.obj->timer, 15) >> 32) == 0) {
            func_0209c774(sp.obj, 0);
        }
        break;

    case 10:
        if (sp.obj->prev == 0) {
            sp.obj->prev = 3;
        }
        sp.save4 = sp.obj->timer;
        if ((u32)sp.save4 > 70) {
            sp.obj->flagE = 1;
            prev = sp.obj->prev;
            if (prev == 0)
                goto case10_ea;
            if (prev != sp.obj->state && sp.obj->state != 1) {
                if (sp.obj->vt != NULL) {
                    sp.buf[1] = prev;
                    if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[1]) != 0) {
                        switch (prev) {
                        case 2:
                        case 3:
                        case 5:
                        case 7:
                        case 8:
                        case 10:
                        case 11:
                            sp.obj->prev = sp.obj->state;
                            break;
                        }
                        sp.obj->state = sp.buf[1];
                        if (prev != 10) {
                            sp.obj->timer = 0;
                        }
                    }
                } else {
                    switch (prev) {
                    case 1:
                        unit_cancel_targets(sp.obj);
                        break;
                    case 5:
                    case 8:
                    case 10:
                        sp.obj->state = prev;
                        sp.obj->timer = 0;
                    }
                    if (prev != 10) {
                        sp.obj->timer = 0;
                    }
                }
            }
            sp.obj->timer = sp.save4;
            sp.obj->flag1c = 1;
            break;
        }
        if ((u32)sp.save4 > 35 && sp.obj->vt != NULL && sp.obj->vt->field24 != 6 && func_0209bcb8() != 0) {
            sp.obj->timer = 5;
            break;
        }
    case10_ea:
        if (sp.obj->timer + 1 == 0) {
            func_0209b97c(sp.obj);
        }
        if (sp.obj->timer % 8 == 0) {
            func_0209c774(sp.obj, 0);
        }
        y = get_other_team_state(sp.arg8);
        if ((u32)(s32_divmod(sp.obj->timer, 10) >> 32) != 0)
            break;
        if (squad_refs_within_action_range(sp.obj) != 0)
            break;
        func_0209b97c(sp.obj);
        action_pick_target_pos_from_queried_unit(&sp.t58, sp.obj);
        x = sim_team_get_id(y);
        submit_command(sp.obj, make_move_order(x, sp.obj->sub20, &sp.t58, data_0214b82c), 1, 20);
        break;

    case 11:
        if ((u32)(s32_divmod(sp.obj->timer, 10) >> 32) == 0) {
            func_0209c774(sp.obj, 0);
        }
        if (func_0209cf68(sp.obj) != 0) {
            sp.obj->timer = 0;
        }
        if (sp.obj->timer > 18) {
            copy_byte_board_pos(&sp.t40, empty_action_desc);
            sim_scatter_move_entity_command(sp.obj, 1, &sp.t40);
            if (sp.obj->vt != NULL) {
                if (sp.obj->vt->field24 != 6 && sp.obj->vt->field24 != 0 && sp.obj->timer > 36) {
                    unit_cancel_target_and_tracking();
                    finalize_unit_order_by_id(arg0, sp.obj->field30);
                }
            }
        }
        break;

    case 0:
    case 6:
    default:
        if (unit_cache_selected_target_pos(sp.obj) == 0)
            break;
        if (sp.obj->state == 4 || sp.obj->state == 1)
            break;
        if (sp.obj->vt != NULL) {
            sp.buf[0] = 4;
            if (((s32 (*)(VObj *, void *))sp.obj->vt->funcs[0])(sp.obj->vt, &sp.buf[0]) != 0) {
                sp.obj->state = sp.buf[0];
                sp.obj->timer = 0;
            }
        } else {
            sp.obj->state = 4;
            sp.obj->timer = 0;
        }
        break;
    }

    sp.p = sp.p + 4;
    sp.i = sp.i + 1;
    if (sp.i >= arg0->list->count)
        return;
    goto loop;
}
/* Command the selected units: trim the unit's reachable-tile vector down to tiles
 * holding a selectable, still-active unit, submit a move order for the survivors and
 * switch the unit into UNIT_STATE_ENGAGE. stopFirst stops selected units in state 16
 * beforehand. NOTE (same execution): no byte-for-byte twin of this whole routine is
 * known; its pair_vec init/release tail is shared with three sibling helpers in
 * main_020EBB70.c. */
s32 submit_order_move_command(void *ctx, void *unit, s32 stopFirst) {
    MoveOrderScratch order;
    u8 work[8];
    volatile s32 issued;
    s32 teamState, oldState, kept, srcOffset;
    void *selectedUnit;
    u8 *pos;
    u8 *stateArg;

    issued = 0;
    stateArg = work;
    if (*(u8 *)((u8 *)unit + UNIT_FLAG_E) == 0 && squad_refs_within_action_range(unit) == 0) {
        if (stopFirst)
            sim_issue_stop_order_to_selected_units(unit);
        func_0209b97c(unit);
        action_pick_target_pos_from_queried_unit(order.targetPos, unit);
        teamState = get_other_team_state((u8 *)ctx + 8);
        entity_ref_list_copy_ctor(order.targetPos + 8, *(void **)((u8 *)unit + UNIT_GRID_OFF));
        kept = 0;
        if (order.positionCount > 0) {
            srcOffset = kept;
            pos = work;
            do {
                u8 *candidate = order.positions + srcOffset;
                pos[3] = candidate[0];
                pos[4] = candidate[1];
                selectedUnit = get_selected_unit(&work[3]);
                if (selectedUnit == NULL || entity_has_action_id(selectedUnit, 0) != 0)
                    pair_vec_take(work + 1, order.targetPos + 8, kept);
                else {
                    srcOffset += 2;
                    kept++;
                }
            } while (kept < order.positionCount);
        }
        if (*(volatile s32 *)&order.positionCount > 0) {
            submit_command(unit, make_move_order(sim_team_get_id(teamState), order.targetPos + 8, order.targetPos, &data_0214b838), 1, 20);
            issued = 1;
            oldState = *(volatile s32 *)((u8 *)unit + UNIT_STATE_OFF);
            if (oldState != UNIT_STATE_ENGAGE && oldState != 1) {
                if (*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF) != NULL) {
                    stateArg[0] = UNIT_STATE_ENGAGE;
                    if (((s32 (*)(void *, void *))(**(void ***)(*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF))))(*(void **)((u8 *)unit + UNIT_STATE_VTABLE_OFF), work)) {
                        *(s32 *)((u8 *)unit + UNIT_PREV_STATE_OFF) = *(s32 *)((u8 *)unit + UNIT_STATE_OFF);
                        *(s32 *)((u8 *)unit + UNIT_STATE_OFF) = stateArg[0];
                    }
                } else {
                    *(s32 *)((u8 *)unit + UNIT_PREV_STATE_OFF) = oldState;
                    *(s32 *)((u8 *)unit + UNIT_STATE_OFF) = UNIT_STATE_ENGAGE;
                }
            }
        }
        array_entity_ref_slot_00(order.targetPos + 8);
    }
    return issued;
}

void unit_refresh_all_query_targets(void *arg0, s32 checkPositions) {
    s32 off;
    s32 i = 1;

    /* Re-run query-target processing for every unit in the controller's list,
     * skipping entry 0. NOTE (same execution): func_020987ac walks this same list
     * inline but only processes units whose stale-ref flag is set; this routine
     * is the periodic full-list refresh. */
    if (((Arg *)arg0)->list->count <= 1)
        return;
    off = 4;
    do {
        s32 unitRef;
        unitRef = *(s32 *)((u8 *)((Arg *)arg0)->list->items + off);
        unit_process_query_targets(arg0, &unitRef, checkPositions);
        off += 4;
        i++;
    } while (i < ((Arg *)arg0)->list->count);
}
