/* 11 functions from 0x020910F4 to 0x02091F5C (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    u8 x, y;
} Coord910F4;

void copy_board_pos_from_state(M2C_UNK arg0, s32 arg1);
extern u32 empty_action_desc;
void pair_vec_push(void *, int);

#pragma thumb on
#pragma opt_common_subs off
#pragma scheduling off

#pragma opt_common_subs off

#pragma opt_common_subs reset

#pragma opt_common_subs off
#pragma scheduling off
/* func_02091ccc: same execution as the target. First in the file so MWCC
 * accepts the local register pins that reproduce the target's r4/r6 choice. */
#pragma opt_common_subs off
#pragma scheduling off
s32 func_02091ccc(void *arg0, void *arg1, s32 arg2) {
    typedef struct { u8 x, y; } Pair;
    register void *reg_r4 asm("r4") = arg1;
    M2C_UNK func_0205bf34(M2C_UNK *, void *);
    s32 func_0207f1b4(s32, void *, s32, M2C_UNK *, s32, M2C_UNK *, s32, s32, s32);
    s32 func_0207ff10(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    void *func_0208727c(void *);
    void *func_020873c4();
    s32 func_02087404(void *, void *);
    s32 rng_below(s32);
    M2C_UNK user_job_action_resolve_target_tile(void *, M2C_UNK *);
    M2C_UNK action_pick_target_pos_from_queried_unit();
    s32 func_020a4524(s32);
    s32 func_020a4530(s32);
    M2C_UNK func_020f2a50(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_default_pos_pair;
    extern s32 data_02155224;
    extern s32 data_02156cb0;
    extern u32 empty_action_desc;
    u8 sp4C[8];
    u8 sp44[8];
    u8 sp3C[8];
    u8 sp34[8];
    u8 sp2C[8];
    u8 sp24[8];
    M2C_UNK sp20;
    s32 sp1C;
    s32 sp18;
    s32 var_r0;
    s32 var_r6;
    void *temp_r1;
    void *var_r7;
    s32 temp_r6;
    M2C_FIELD(arg0, u8 *, 68) = (u8) M2C_FIELD(&empty_action_desc, u8 *, 4);
    M2C_FIELD(arg0, u8 *, 69) = (u8) M2C_FIELD(&empty_action_desc, u8 *, 5);
    func_020f2bd4((M2C_UNK)sp4C, &empty_action_desc);
    user_job_action_resolve_target_tile(arg0, sp4C);
    sp1C = func_020a4530(data_02156cb0);
    temp_r6 = func_020a4524(data_02156cb0);
    func_020f2bd4((M2C_UNK)sp44, &empty_action_desc);
    func_020f2a50(sp3C, 0, 0);
    func_020f2a50(sp34, 0, 0);
    if ((u8) M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 32), s32 *, 8) == 0) {
        return 0;
    }
    action_pick_target_pos_from_queried_unit(sp2C, M2C_FIELD(arg0, void **, 4));
    temp_r1 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 32);
    if ((s32) (u8) M2C_FIELD(temp_r1, s32 *, 8) <= 0) {
        *(Pair *)&sp20 = *(Pair *)func_020873c4();
        temp_r1 = &sp20;
    } else {
        *(Pair *)&sp20 = *(Pair *)M2C_FIELD(temp_r1, void **, 4);
        temp_r1 = &sp20;
    }
    var_r7 = NULL;
    *(Pair *)((u8 *)&sp20 + 2) = *(Pair *)temp_r1;
    if (func_02087404((u8 *)&sp20 + 2, func_020873c4()) == 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 != 0) {
        var_r7 = func_0208727c((u8 *)&sp20 + 2);
    }
    if ((u32) M2C_FIELD(arg0, u8 *, 60) > (u32) M2C_FIELD(&sp20, u8 *, 16)) {
        M2C_FIELD(&sp20, s16 *, 24) = -3;
    } else {
        M2C_FIELD(&sp20, s16 *, 24) = 3;
    }
    if ((u32) M2C_FIELD(arg0, u8 *, 61) > (u32) M2C_FIELD(&sp20, u8 *, 17)) {
        M2C_FIELD(&sp20, s16 *, 26) = -3;
    } else {
        M2C_FIELD(&sp20, s16 *, 26) = 3;
    }
    M2C_FIELD(&sp20, s16 *, 32) = (s16) (rng_below(M2C_FIELD(arg0, u8 *, 72) * 2) - M2C_FIELD(arg0, u8 *, 72));
    M2C_FIELD(&sp20, s16 *, 34) = (s16) (rng_below(M2C_FIELD(arg0, u8 *, 72) * 2) - M2C_FIELD(arg0, u8 *, 72));
    if (M2C_FIELD(&sp20, s16 *, 32) < 0) {
        M2C_FIELD(&sp20, s16 *, 32) = M2C_FIELD(&sp20, s16 *, 32) - M2C_FIELD(arg0, u8 *, 73);
    } else {
        M2C_FIELD(&sp20, s16 *, 32) = M2C_FIELD(arg0, u8 *, 73) + M2C_FIELD(&sp20, s16 *, 32);
    }
    if (M2C_FIELD(&sp20, s16 *, 34) < 0) {
        M2C_FIELD(&sp20, s16 *, 34) = M2C_FIELD(&sp20, s16 *, 34) - M2C_FIELD(arg0, u8 *, 73);
    } else {
        M2C_FIELD(&sp20, s16 *, 34) = M2C_FIELD(arg0, u8 *, 73) + M2C_FIELD(&sp20, s16 *, 34);
    }
    M2C_FIELD(&sp20, s16 *, 32) = (s16) (M2C_FIELD(&sp20, s16 *, 32) + M2C_FIELD(&sp20, s16 *, 24));
    M2C_FIELD(&sp20, s16 *, 34) = (s16) (M2C_FIELD(&sp20, s16 *, 34) + M2C_FIELD(&sp20, s16 *, 26));
    M2C_FIELD(&sp20, s16 *, 32) = (s16) (M2C_FIELD(&sp20, s16 *, 32) + M2C_FIELD(&sp20, u8 *, 16));
    M2C_FIELD(&sp20, s16 *, 34) = (s16) (M2C_FIELD(&sp20, s16 *, 34) + M2C_FIELD(&sp20, u8 *, 17));
    if ((s32) M2C_FIELD(&sp20, s16 *, 32) < 3) {
        M2C_FIELD(&sp20, s16 *, 32) = 3;
    }
    if ((u32) M2C_FIELD(&sp20, s16 *, 32) > (u32) (sp1C - 3)) {
        M2C_FIELD(&sp20, s16 *, 32) = 1;
    }
    if ((s32) M2C_FIELD(&sp20, s16 *, 34) < 3) {
        M2C_FIELD(&sp20, s16 *, 34) = 3;
    }
    if ((u32) M2C_FIELD(&sp20, s16 *, 34) > (u32) (temp_r6 - 3)) {
        M2C_FIELD(&sp20, s16 *, 34) = (s16) (temp_r6 - 3);
    }
    M2C_FIELD(sp44, u8 *, 4) = (u8) M2C_FIELD(&sp20, s16 *, 32);
    M2C_FIELD(sp44, u8 *, 5) = (u8) M2C_FIELD(&sp20, s16 *, 34);
    var_r6 = 0;
    if (var_r7 != NULL) {
        sp18 = data_02155224;
        func_0205bf34(sp24, var_r7);
        if (func_0207f1b4(sp18, var_r7, M2C_FIELD(var_r7, s32 *, 224), sp44, 7, sp24, 1, 0, 0) != 0) {
            var_r6 = 1;
            M2C_FIELD(reg_r4, u8 *, 4) = (u8) M2C_FIELD(sp44, u8 *, 4);
            M2C_FIELD(reg_r4, u8 *, 5) = (u8) M2C_FIELD(sp44, u8 *, 5);
            M2C_FIELD(arg0, u8 *, 60) = (u8) M2C_FIELD(sp44, u8 *, 4);
            M2C_FIELD(arg0, u8 *, 61) = (u8) M2C_FIELD(sp44, u8 *, 5);
            M2C_FIELD(arg0, s16 *, 48) = 1;
        }
    } else if (func_0207ff10(sp44, 0, 7, &g_default_pos_pair) != 0) {
        var_r6 = 1;
        M2C_FIELD(reg_r4, u8 *, 4) = (u8) M2C_FIELD(sp44, u8 *, 4);
        M2C_FIELD(reg_r4, u8 *, 5) = (u8) M2C_FIELD(sp44, u8 *, 5);
        M2C_FIELD(arg0, u8 *, 60) = (u8) M2C_FIELD(sp44, u8 *, 4);
        M2C_FIELD(arg0, u8 *, 61) = (u8) M2C_FIELD(sp44, u8 *, 5);
        M2C_FIELD(arg0, s16 *, 48) = 1;
    }
    if ((var_r6 == 0) && (arg2 < 4)) {
        func_02091ccc(arg0, reg_r4, arg2 + 1);
    }
    return var_r6;
}
void func_020916d8(u8 *a) {
    s32 func_0208fdf4(a);
    s32 user_job_effects_ready(void *);
    s32 func_02091ccc(void *, void *, s32);
    s32 func_0209b6f4(void *);
    void user_job_scout_select_target(void *);
    void user_job_plan_move_order(void *, void *, s32, s32);
    extern u32 empty_action_desc;
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void pair_vec_init(void *, int);
    void array_entity_ref_slot_00(void *);
    void pair_vec_push(void *, int);
    void *get_other_team_state(void *);
    void *sim_team_get_id(void *);
    void *func_02005600(void *, void *, void *);
    void submit_command(void *, void *, int, int);
    s32 func_0209c39c(void *, void *, int);
    void func_0209c774(void *, int);
    void unit_cancel_targets(void *);
    u8 *p, *q;
    int same;
    u32 state;
    u8 list[24];
    u32 x0[2], x1[2], x2[2], x3[2], x4[2], y0[2], y1[2], y2[2], y4[2];
    u8 pos[2];
    u8 v0, v1, v3, v2, v4, v5, v6, v7, v8, v9;
    ++*(u16 *)(a + 48);
    state = *(u32 *)(a + 24);
    switch (state) {
    case 0:
        if (*(u16 *)(a + 48) == 1 || *(u16 *)(a + 48) % 10 == 0)
            func_0208fdf4(a);
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) != 2 && *(s32 *)(p + 16) != 1) {
            q = *(u8 **)(p + 56);
            if (q) {
                v0 = 2;
                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v0)) {
                    *(s32 *)(p + 20) = *(s32 *)(p + 16);
                    *(s32 *)(p + 16) = v0;
                    *(u16 *)(p + 12) = 0;
                }
            } else {
                *(s32 *)(p + 16) = 2;
                *(u16 *)(p + 12) = 0;
            }
        }
        if (user_job_effects_ready(a)) {
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v1 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v1)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v1;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
            if (*(s32 *)(a + 24) != 1)
                *(u16 *)(a + 48) = 0;
            *(s32 *)(a + 24) = 1;
            copy_byte_board_pos((M2C_UNK)x0, (M2C_UNK)&empty_action_desc);
            if (func_02091ccc(a, x0, 0)) {
                copy_byte_board_pos((M2C_UNK)y0, (M2C_UNK)x0);
                user_job_plan_move_order(a, y0, 0, 0);
            }
        }
        return;
    case 1:
        if (*(u16 *)(a + 48) % 2 == 0)
            user_job_scout_select_target(a);
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) == 11)
            goto state11;
        if (*(s32 *)(p + 16) == 3) {
            if (!(u8) * (s32 *)(*(u8 **)(p + 32) + 8))
                return;
            goto state_ready;
        state11:
            if (!func_0209b6f4(p))
                goto late;
        state_ready:
            {
                copy_byte_board_pos((M2C_UNK)x1, (M2C_UNK)&empty_action_desc);
                if (func_02091ccc(a, x1, 0)) {
                    copy_byte_board_pos((M2C_UNK)y1, (M2C_UNK)x1);
                    user_job_plan_move_order(a, y1, 1, 0);
                    p = *(u8 **)(a + 4);
                    if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                        q = *(u8 **)(p + 56);
                        if (q) {
                            v3 = 7;
                            if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v3)) {
                                *(s32 *)(p + 20) = *(s32 *)(p + 16);
                                *(s32 *)(p + 16) = v3;
                                *(u16 *)(p + 12) = 0;
                            }
                        } else {
                            *(s32 *)(p + 16) = 7;
                            *(u16 *)(p + 12) = 0;
                        }
                    }
                }
                user_job_scout_select_target(a);
            }
        } else if (*(u16 *)(p + 12) > 40) {
            if (func_0209b6f4(p)) {
                if (*(u16 *)(a + 48) > 40) {
                    copy_byte_board_pos((M2C_UNK)x2, (M2C_UNK)&empty_action_desc);
                    if (func_02091ccc(a, x2, 0)) {
                        copy_byte_board_pos((M2C_UNK)y2, (M2C_UNK)x2);
                        user_job_plan_move_order(a, y2, 1, 0);
                        p = *(u8 **)(a + 4);
                        if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                            q = *(u8 **)(p + 56);
                            if (q) {
                                v2 = 7;
                                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v2)) {
                                    *(s32 *)(p + 20) = *(s32 *)(p + 16);
                                    *(s32 *)(p + 16) = v2;
                                    *(u16 *)(p + 12) = 0;
                                }
                            } else {
                                *(s32 *)(p + 16) = 7;
                                *(u16 *)(p + 12) = 0;
                            }
                        }
                    }
                } else {
                    p = *(u8 **)(a + 4);
                    if (*(s32 *)(p + 16) != 4 && *(s32 *)(p + 16) != 1) {
                        q = *(u8 **)(p + 56);
                        if (q) {
                            v4 = 4;
                            if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v4)) {
                                *(s32 *)(p + 16) = v4;
                                *(u16 *)(p + 12) = 0;
                            }
                        } else {
                            *(s32 *)(p + 16) = 4;
                            *(u16 *)(p + 12) = 0;
                        }
                    }
                }
            }
        } else if (*(s32 *)(p + 16) == 2) {
            if ((*(u16 *)(a + 48) + 1) % 10 == 0 && func_0208fdf4(a)) {
                p = *(u8 **)(a + 4);
                if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                    q = *(u8 **)(p + 56);
                    if (q) {
                        v5 = 7;
                        if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v5)) {
                            *(s32 *)(p + 20) = *(s32 *)(p + 16);
                            *(s32 *)(p + 16) = v5;
                            *(u16 *)(p + 12) = 0;
                        }
                    } else {
                        *(s32 *)(p + 16) = 7;
                        *(u16 *)(p + 12) = 0;
                    }
                }
            }
        } else if (*(s32 *)(p + 16) == 3) {
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v6 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v6)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v6;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
        } else if (*(s32 *)(p + 16) == 4) {
            copy_byte_board_pos((M2C_UNK)x3, (M2C_UNK)&empty_action_desc);
            func_02091ccc(a, x3, 0);
            p = *(u8 **)(a + 4);
            if (*(s32 *)(p + 16) != 7 && *(s32 *)(p + 16) != 1) {
                q = *(u8 **)(p + 56);
                if (q) {
                    v7 = 7;
                    if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v7)) {
                        *(s32 *)(p + 20) = *(s32 *)(p + 16);
                        *(s32 *)(p + 16) = v7;
                        *(u16 *)(p + 12) = 0;
                    }
                } else {
                    *(s32 *)(p + 16) = 7;
                    *(u16 *)(p + 12) = 0;
                }
            }
        }
    late:
        p = *(u8 **)(a + 4);
        if (*(u16 *)(p + 12) <= 8 || func_0209b6f4(p)) {
            q = (u8 *)&empty_action_desc;
            same = 0;
            if (a[68] == q[4] && a[69] == q[5])
                same = 1;
            if (!same) {
                pair_vec_init(list, 1);
                p = *(u8 **)(a + 4);
                pos[0] = p[52];
                pos[1] = p[53];
                if (same_unit_ref(pos, get_current_ref()) == 0 ? 1 : 0) {
                    ((void (*)(void *, Coord910F4))pair_vec_push)(list, *(Coord910F4 *)pos);
                    submit_command(*(void **)(a + 4), func_02005600(sim_team_get_id(get_other_team_state(a + 8)), list, a + 64), 0, 20);
                }
                array_entity_ref_slot_00(list);
            } else if (a[68] == q[4] && a[69] == q[5]) {
                copy_byte_board_pos((M2C_UNK)x4, (M2C_UNK)q);
                if (func_0209c39c(*(void **)(a + 4), x4, 10)) {
                    a[68] = ((u8 *)x4)[4];
                    a[69] = ((u8 *)x4)[5];
                    copy_byte_board_pos((M2C_UNK)y4, (M2C_UNK)x4);
                    user_job_plan_move_order(a, y4, 1, 0);
                }
            }
            *(u16 *)(*(u8 **)(a + 4) + 12) = 0;
            func_0209c774(*(void **)(a + 4), 0);
        }
        break;
    case 2:
    case 3:
        if (*(u16 *)(a + 48) > 5) {
            if (state != 4)
                *(u16 *)(a + 48) = 0;
            *(s32 *)(a + 24) = 4;
        }
        break;
    case 4:
        p = *(u8 **)(a + 4);
        if (*(s32 *)(p + 16) != 1) {
            q = *(u8 **)(p + 56);
            if (q) {
                v8 = 1;
                if ((*(s32(**)(void *, u8 *))(**(u8 ***)(p + 56)))(*(void **)(p + 56), &v8)) {
                    *(s32 *)(p + 16) = v8;
                    *(u16 *)(p + 12) = 0;
                }
            } else {
                unit_cancel_targets(p);
                *(s32 *)(p + 16) = 1;
                *(u16 *)(p + 12) = 0;
            }
        }
        break;
    }
}
#pragma scheduling reset
#pragma opt_common_subs reset


