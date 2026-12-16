/* 18 functions from 0x02092E9C to 0x02093E8C (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on
/* SAME EXECUTION: the 13-key and 7-key passes both select units, collect their
 * areas, and retain the nearest valid board position. The kept C is 99.7%; only
 * MWCC's stack-slot assignment and postpass choice of stack base remain. */
s32 func_02092e9c(void *arg0, void *arg1, void *arg2, void *arg3) {
    s32 pair_vec_init(void *, s8);
    void init_byte_board_pos(void *, s8, s8);
    s32 dir_effect_board_pos(M2C_UNK *, s32, void *);
    s32 collect_units_by_category(void *, void *, s32);
    void *get_selected_unit(void *);
    void *get_unit_board_pos(void *, s32);
    s32 copy_byte_board_pos(void *, void *);
    s32 func_02092644(void *, void *, s32, void *, s32, s32);
    s32 compute_selected_units_center(void *, void *, void *);
    s32 abs_i32(s32);
    s32 pair_vec_copy_assign(void *, s32);
    s32 array_entity_ref_slot_00(void *);
    extern volatile s32 g_current_floor;
    struct Pt { u8 x, y; };
    u8 list[24], group1[24], group2[24], pos[8], result[8], origin[8], p1[8], p2[8], area1[8], area2[8];
    s32 found, i, i2, t1a, t2a, j2, j;
    volatile s32 best;
    struct Pt coords[2];
    register void *x0 = arg0;
    register void *x2 = arg2;
    void *e, *p;
    u8 *b;
    u16 d;
    s32 dx, dy, score;
    found = 0;
    pair_vec_init(list, 1);
    init_byte_board_pos(pos, 0, 0);
    init_byte_board_pos(result, 0, 0);
    best = 0;
    dir_effect_board_pos((M2C_UNK *)origin, g_current_floor, x0);
    if (collect_units_by_category(x0, list, 13)) {
        i = 0;
        if (*(s32 *)(list + 8) > 0) {
            j = 0;
            do {
                b = (u8 *)(*(u32 *)(list + 4) + j);
                coords[1] = *(struct Pt *)b;
                e = get_selected_unit(&coords[1]);
                pair_vec_init(group1, 1);
                if (e) {
                    pos[4] = 3;
                    p = get_unit_board_pos(e, 0);
                    t1a = ((u8 *)p)[5];
                    p = get_unit_board_pos(e, 0);
                    pos[4] = ((u8 *)p)[4];
                    pos[5] = t1a;
                    copy_byte_board_pos(area1, pos);
                    score = func_02092644(x0, group1, 20, area1, 11, 1);
                    if (score <= *((u8 *)x0 + 111)) {
                        init_byte_board_pos(p1, 0, 0);
                        if (compute_selected_units_center(x0, group1, p1)) {
                            dx = abs_i32(p1[4] - origin[4]);
                            dy = abs_i32(p1[5] - origin[5]);
                            d = dx + dy;
                            if ((u32)best < d) {
                                best = d;
                                result[4] = p1[4];
                                result[5] = p1[5];
                                found = 1;
                                ((u8 *)x2)[4] = result[4];
                                ((u8 *)x2)[5] = result[5];
                                pair_vec_copy_assign(arg1, (s32)group1);
                                array_entity_ref_slot_00(group1);
                            }
                        }
                    }
                }
                j += 2;
                i++;
            } while (i < *(s32 *)(list + 8));
        }
    }
    /* SAME EXECUTION as the category-13 pass above, using category 7. */
    if (found == 0 && collect_units_by_category(x0, list, 7)) {
        i2 = 0;
        if (*(s32 *)(list + 8) > 0) {
            j2 = 0;
            do {
                b = (u8 *)(*(u32 *)(list + 4) + j2);
                coords[0] = *(struct Pt *)b;
                e = get_selected_unit(&coords[0]);
                pair_vec_init(group2, 1);
                if (e) {
                    pos[4] = 3;
                    p = get_unit_board_pos(e, 0);
                    t2a = ((u8 *)p)[5];
                    p = get_unit_board_pos(e, 0);
                    pos[4] = ((u8 *)p)[4];
                    pos[5] = t2a;
                    copy_byte_board_pos(area2, pos);
                    score = func_02092644(x0, group2, 20, area2, 11, 1);
                    if (score <= *((u8 *)x0 + 111)) {
                        init_byte_board_pos(p2, 0, 0);
                        if (compute_selected_units_center(x0, group2, p2)) {
                            dx = abs_i32(p2[4] - origin[4]);
                            dy = abs_i32(p2[5] - origin[5]);
                            d = dx + dy;
                            if (best < d) {
                                best = d & 65535;
                                result[4] = p2[4];
                                result[5] = p2[5];
                                found = 1;
                                ((u8 *)x2)[4] = result[4];
                                ((u8 *)x2)[5] = result[5];
                                pair_vec_copy_assign(arg1, (s32)group2);
                                array_entity_ref_slot_00(group2);
                            }
                        }
                    }
                }
                j2 += 2;
                i2++;
            } while (i2 < *(s32 *)(list + 8));
        }
    }
    if (found) {
        ((u8 *)x2)[4] = result[4];
        ((u8 *)x2)[5] = result[5];
        array_entity_ref_slot_00(list);
        return 1;
    }
    array_entity_ref_slot_00(list);
    return 0;
}
#pragma thumb off
