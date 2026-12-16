/* 20 functions from 0x02076F94 to 0x02077F90 (main), found by ds-decomp. */
#include "common.h"

struct Func779ecPair {
    s32 a;
    s32 b;
};
static inline struct Func779ecPair func_020779ec_pair(void *arg0) {
    struct Func779ecPair p;
    p.a = 0;
    p.b = M2C_FIELD(arg0, s32 *, 80);
    return p;
}

static inline void func_020779ec_helper(void *arg0, s32 state) {
    void spell_impact_tile_from_range(void);
    void board_line_rasterize_tiles(void *, void *, void *);
    void sim_forrest_spell_spawn_effects(void *);
    void add_byte_board_pos(void *, void *, void *);
    s32 sim_forrest_spell_validate_target(void *, void *);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    void forrest_spell_tile_sim_event_post(M2C_UNK, M2C_UNK);
    s32 ms_to_frames(s32);
    void array_vector2u8_pop_front(M2C_UNK, M2C_UNK);
    void *effect_find_by_id(s32);
    s32 collect_positions_of_tile_type_near_pos(void *, s32, void *, u8);
    void sim_forrest_spell_prune_targets(void *);
    extern u8 data_0214a860[];

    u8 sp40[8];
    u8 sp38[8];
    u8 sp30[8];
    u8 sp28[8];
    u8 sp20[8];
    u8 sp18[8];
    u8 sp10[8];
    u8 sp8[8];
    u8 sp0[8];
    void *obj;
    s32 idx;
    void *entry;
    void *src;

    switch (state) {
    case 0:
        spell_impact_tile_from_range();
        board_line_rasterize_tiles((u8 *)arg0 + 100, (u8 *)arg0 + 84, (u8 *)arg0 + 92);
        sim_forrest_spell_spawn_effects(arg0);
        M2C_FIELD(arg0, s32 *, 80) = 1;
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        break;

    case 1:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    add_byte_board_pos(sp40, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp40) == 0) {
                        M2C_FIELD(arg0, s32 *, 128) = 1;
                    } else {
                        copy_byte_board_pos(sp28, (M2C_UNK)sp40);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp28);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp20, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 140) = -1;
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;

    case 2:
        spell_impact_tile_from_range();
        sim_forrest_spell_spawn_effects(arg0);
        collect_positions_of_tile_type_near_pos((u8 *)arg0 + 100, 0, (u8 *)arg0 + 92, *(u8 *)(*(s32 *)((u8 *)arg0 + 12) + 7));
        sim_forrest_spell_prune_targets(arg0);
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        M2C_FIELD(arg0, s32 *, 80) = 3;
        break;

    case 3:
        obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 136));
        if (obj != NULL && *(u8 *)((u8 *)obj + 123) != 0) {
            M2C_FIELD(arg0, s32 *, 80) = 4;
        }
        break;

    case 4:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    add_byte_board_pos(sp38, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp38) == 0) {
                        M2C_FIELD(arg0, s32 *, 128) = 1;
                    } else {
                        copy_byte_board_pos(sp18, (M2C_UNK)sp38);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp18);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp10, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;

    case 5:
        spell_impact_tile_from_range();
        sim_forrest_spell_spawn_effects(arg0);
        if (collect_positions_of_tile_type_near_pos((u8 *)arg0 + 100, 0, (u8 *)arg0 + 92, *(u8 *)(*(s32 *)((u8 *)arg0 + 12) + 7)) != 0) {
            sim_forrest_spell_prune_targets(arg0);
        }
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        M2C_FIELD(arg0, s32 *, 80) = 6;
        break;

    case 6:
        obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 136));
        if (obj != NULL && *(u8 *)((u8 *)obj + 123) != 0) {
            M2C_FIELD(arg0, s32 *, 80) = 7;
        }
        break;

    case 7:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    add_byte_board_pos(sp30, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp30) != 0) {
                        copy_byte_board_pos(sp8, (M2C_UNK)sp30);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp8);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp0, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = effect_find_by_id(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;
    }
}

static inline BOOL func_020775f0_compare(void *a, void *b) {
    s32 same_unit_ref(void *, void *);
    return same_unit_ref(a, b) == 0;
}

#pragma peephole off

/* Execution should be same as target (switch-dispatch register only). */
void sim_forrest_spell_slot_03(register void *arg0 asm("r0")) {
    void func_02078000(void);
    void board_line_rasterize_tiles(void *, void *, void *);
    void sim_forrest_spell_spawn_effects(void *);
    void func_020514f4(void *, void *, void *);
    s32 sim_forrest_spell_validate_target(void *, void *);
    M2C_UNK func_020f2bd4(void *, M2C_UNK);
    void forrest_spell_tile_sim_event_post(M2C_UNK, M2C_UNK);
    s32 ms_to_frames(s32);
    void array_vector2u8_pop_front(M2C_UNK, M2C_UNK);
    void *func_02016a00(s32);
    s32 collect_positions_of_tile_type_near_pos(void *, s32, void *, u8);
    void sim_forrest_spell_prune_targets(void *);
    void sim_spell_base_slot_03(void *);
    extern u8 data_0214a860[];

    s32 state;
    u8 sp40[8];
    u8 sp38[8];
    u8 sp30[8];
    u8 sp28[8];
    u8 sp20[8];
    u8 sp18[8];
    u8 sp10[8];
    u8 sp8[8];
    u8 sp0[8];
    void *obj;
    s32 idx;
    void *entry;
    void *src;

/* Execution should be same as target. */
#pragma peephole off
    state = M2C_FIELD(arg0, s32 *, 80);
    switch (state) {
    case 0:
        func_02078000();
        board_line_rasterize_tiles((u8 *)arg0 + 100, (u8 *)arg0 + 84, (u8 *)arg0 + 92);
        sim_forrest_spell_spawn_effects(arg0);
        M2C_FIELD(arg0, s32 *, 80) = 1;
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        break;

    case 1:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    func_020514f4(sp40, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp40) == 0) {
                        M2C_FIELD(arg0, s32 *, 128) = 1;
                    } else {
                        func_020f2bd4(sp28, (M2C_UNK)sp40);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp28);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp20, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = func_02016a00(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
                M2C_FIELD(arg0, s32 *, 140) = -1;
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;

    case 2:
        func_02078000();
        sim_forrest_spell_spawn_effects(arg0);
        collect_positions_of_tile_type_near_pos((u8 *)arg0 + 100, 0, (u8 *)arg0 + 92, *(u8 *)(*(s32 *)((u8 *)arg0 + 12) + 7));
        sim_forrest_spell_prune_targets(arg0);
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        M2C_FIELD(arg0, s32 *, 80) = 3;
        break;

    case 3:
        obj = func_02016a00(M2C_FIELD(arg0, s32 *, 136));
        if (obj != NULL && *(u8 *)((u8 *)obj + 123) != 0) {
            M2C_FIELD(arg0, s32 *, 80) = 4;
        }
        break;

    case 4:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    func_020514f4(sp38, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp38) == 0) {
                        M2C_FIELD(arg0, s32 *, 128) = 1;
                    } else {
                        func_020f2bd4(sp18, (M2C_UNK)sp38);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp18);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp10, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = func_02016a00(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;

    case 5:
        func_02078000();
        sim_forrest_spell_spawn_effects(arg0);
        if (collect_positions_of_tile_type_near_pos((u8 *)arg0 + 100, 0, (u8 *)arg0 + 92, *(u8 *)(*(s32 *)((u8 *)arg0 + 12) + 7)) != 0) {
            sim_forrest_spell_prune_targets(arg0);
        }
        M2C_FIELD(arg0, s32 *, 132) = 0;
        M2C_FIELD(arg0, s32 *, 128) = 1;
        M2C_FIELD(arg0, s32 *, 80) = 6;
        break;

    case 6:
        obj = func_02016a00(M2C_FIELD(arg0, s32 *, 136));
        if (obj != NULL && *(u8 *)((u8 *)obj + 123) != 0) {
            M2C_FIELD(arg0, s32 *, 80) = 7;
        }
        break;

    case 7:
        if (M2C_FIELD(arg0, s32 *, 108) != 0) {
            M2C_FIELD(arg0, s32 *, 128)--;
            if (M2C_FIELD(arg0, s32 *, 128) == 0) {
                if ((u32)M2C_FIELD(arg0, u32 *, 132) < 4) {
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    idx = M2C_FIELD(arg0, s32 *, 132);
                    entry = data_0214a860 + idx * 8;
                    src = M2C_FIELD(arg0, void **, 104);
                    M2C_FIELD(arg0, s32 *, 132) = idx + 1;
                    func_020514f4(sp30, src, entry);
                    if (sim_forrest_spell_validate_target(arg0, sp30) != 0) {
                        func_020f2bd4(sp8, (M2C_UNK)sp30);
                        forrest_spell_tile_sim_event_post((M2C_UNK)arg0, (M2C_UNK)sp8);
                        M2C_FIELD(arg0, s32 *, 128) = ms_to_frames(50);
                    }
                } else {
                    M2C_FIELD(arg0, s32 *, 132) = 0;
                    M2C_FIELD(arg0, s32 *, 128) = 1;
                    array_vector2u8_pop_front((M2C_UNK)sp0, (M2C_UNK)((u8 *)arg0 + 100));
                }
            }
        } else {
            obj = func_02016a00(M2C_FIELD(arg0, s32 *, 140));
            if (obj != NULL) {
                (*(void (**)(void *))(*(s32 *)obj + 36))(obj);
            }
            M2C_FIELD(arg0, s32 *, 20) = 0;
        }
        break;
    }

    sim_spell_base_slot_03(arg0);
}
/* Pop the front element of a vector2u8 grow-array into `out` by erasing index 0.
 * The sim-forrest spell slots call this to consume the next target tile.
 * NOTE (same execution): no byte-identical twin; sim_forrest_spell_prune_targets
 * (main_02077F90.c) erases the front of the same kind of array inline. */
void array_vector2u8_pop_front(M2C_UNK out, M2C_UNK vector) {
    M2C_UNK array_vector2u8_erase_at(M2C_UNK, M2C_UNK, M2C_UNK);
    array_vector2u8_erase_at(out, vector, 0);
}

/* Validate a Forrest spell target tile and mark a selected unit with a particle
 * effect: 0 = keep tracking, 1 = cast. NOTE (same execution): the marker spawn
 * is shared with the other spell-marker paths; execution should match the target. */
s32 sim_forrest_spell_validate_target(void *spell, void *candidatePos) {
    M2C_UNK particle_effect_spawn_at_board_pos(M2C_UNK, void *, s32 *);
    void *particle_effect_find_by_id();
    M2C_UNK particle_effect_set_param(void *, M2C_UNK, M2C_UNK);
    M2C_UNK make_global_pos_query(M2C_UNK *, void *);
    s32 get_pos_tile_type(M2C_UNK *);
    M2C_UNK find_matching_board_positions(M2C_UNK *, M2C_UNK *);
    void *get_selected_unit();
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    s32 pos_list_count(M2C_UNK *);
    M2C_UNK pos_list_get_ref(M2C_UNK *, s32);
    M2C_UNK vector2u8_init(void *);
    extern void *gp_field_state;
    u8 queryPos[12];
    u8 matchingPositions[64];
    ByteBoardPos minPos;
    ByteBoardPos maxPos;
    s32 effectParam;
    s32 i;
    void *p;

    vector2u8_init(&minPos);
    vector2u8_init(&maxPos);
    p = *(void **)&gp_field_state;
    minPos.x = ((u8 *)p)[FIELD_CURSOR_MIN_X];
    minPos.y = ((u8 *)p)[FIELD_CURSOR_MIN_Y];
    maxPos.x = ((u8 *)p)[FIELD_CURSOR_MAX_X];
    maxPos.y = ((u8 *)p)[FIELD_CURSOR_MAX_Y];
    if (((u8 *)candidatePos)[4] < minPos.x)
        return 0;
    if (((u8 *)candidatePos)[4] > maxPos.x)
        return 0;
    if (((u8 *)candidatePos)[5] < minPos.y)
        return 0;
    if (((u8 *)candidatePos)[5] > maxPos.y)
        return 0;
    make_global_pos_query(queryPos, candidatePos);
    if (get_pos_tile_type(queryPos) != 0)
        return 0;
    pos_list_init(matchingPositions, 1);
    find_matching_board_positions(queryPos, matchingPositions);
    i = 0;
    if (pos_list_count(matchingPositions) > 0) {
        do {
            pos_list_get_ref(matchingPositions, i);
            if (get_selected_unit() != NULL) {
                effectParam = 0;
                particle_effect_spawn_at_board_pos(1, candidatePos, &effectParam);
                p = particle_effect_find_by_id();
                if (p != NULL) {
                    *(s16 *)((u8 *)p + 80) = 40;
                    particle_effect_set_param(p, 33, -1);
                }
                stack_array_entity_ref_slot_00(matchingPositions);
                return 0;
            }
            i++;
        } while (i < pos_list_count(matchingPositions));
    }
    stack_array_entity_ref_slot_00(matchingPositions);
    return 1;
}

void forrest_spell_tile_sim_event_post(M2C_UNK spell, M2C_UNK boardPos) {
    M2C_UNK AddText(s32, s32);
    M2C_UNK clamp_byte_board_pos_to_floor(M2C_UNK);
    s32 rng_get_context();
    s32 forrest_spell_tile_sim_event_create(M2C_UNK);
    s32 sim;

    /* Clamp the target tile to the floor (boardPos reaches the clamp as its
     * second argument in r1), then post a forrest-spell tile sim event as a
     * text message on the active simulation's event manager. */
    clamp_byte_board_pos_to_floor(spell);
    sim = rng_get_context();
    AddText(sim + SIM_OBJ_EVENT_MGR, forrest_spell_tile_sim_event_create(boardPos));
}
