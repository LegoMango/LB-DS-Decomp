/* 8 functions from 0x0205F124 to 0x0205FC1C (main), found by ds-decomp. */
#include "common.h"

/* Same execution as the original. Remaining objdiff rows are a systematic
   CodeWarrior register-allocation permutation (no C form found to reproduce it). */
void func_0205f124(void *arg0) {
     void sim_unit_set_current_magic(void *, s32);
     void func_0205e7f4(void *, s32);
     void sim_unit_refresh_magic_stats(void *);
     s32 same_magic_influence_unit(void *, void *);
     void *current_query_ref_pair(void);
     void func_020ece1c(void *, void *, s32);
     void func_020edaac(void *, s32);
     void func_020edb50(void *);
     void func_020edc90(void *, void *);
     void *func_020092a8(void);
     void func_020a186c(void);
     void *func_020a2230(void);
     void *func_0202953c(s32);
    void *func_02016a00(s32);
    void *int_vector_erase_at(void *, s32);
    s32 func_02029214(s32, void *, s32 *);
    void *func_02001170(s32);
    void func_020f2bd4(void *, void *);
    void *func_0208330c(void);
    s32 func_020833e4(void *, void *, s32, s32);
    s32 particle_effect_keyframe_count(void *);
    void func_020f27d4(void *, s32 *, s32 *);
    void func_02029e88(void *, s32, s32);
    void func_020517a8(void *, void *);
    extern s32 data_02149748;
    void *func_0204c6e4(s32, void *, s32);
    void *int_vector_copy_ctor(void *, void *);
     u8 work[60];
    long offset;
     u16 value;
    s32 kind;
    s32 n;
     s32 increment;
     void *info;
    s32 i = 0;
     if (M2C_FIELD(arg0, s32 *, 492) > 0) {
         do {
             u8 *list = M2C_FIELD(arg0, u8 **, 488);
             u8 *p = list + i * 2;
             u8 b0 = p[0];
             register u8 b1 = p[1];
             work[3] = b1;
             work[2] = b0;
             if (same_magic_influence_unit(work + 2, current_query_ref_pair())) {
                 M2C_FIELD(arg0, u8 *, 550) = 1;
                 func_020ece1c(work, (u8 *)arg0 + 484, i);
                 i--;
             }
             i += 1;
         } while (i < M2C_FIELD(arg0, s32 *, 492));
     }
     info = M2C_FIELD(M2C_FIELD(arg0, void **, 352), void **, 8);
     if (!M2C_FIELD(info, u8 *, 92)) {
         value = M2C_FIELD(arg0, u16 *, 418);
         if (value < M2C_FIELD(info, u16 *, 100) && M2C_FIELD(arg0, u8 *, 551)) {
             increment = 1;
             if (M2C_FIELD(func_020092a8(), u8 *, 3)) {
                 func_020a186c();
                 if (M2C_FIELD(arg0, u8 *, 228) == M2C_FIELD(func_020a2230(), u8 *, 0)) increment = 4;
             }
             value += increment;
             info = M2C_FIELD(M2C_FIELD(arg0, void **, 352), void **, 8);
             if (value > M2C_FIELD(info, u16 *, 100)) value = M2C_FIELD(info, u16 *, 100);
             sim_unit_set_current_magic(arg0, value);
         }
     }
     if (M2C_FIELD(arg0, void **, 404)) {
         func_020edaac(work + 36, 1);
            n = M2C_FIELD(M2C_FIELD(arg0, void **, 404), s32 *, 8);
            i = 0;
            if (i < n) {
                offset = 0;
                do {
                    s32 item = *(s32 *)((u8 *)M2C_FIELD(M2C_FIELD(arg0, void **, 404), s32 **, 4) + offset);
                    if (func_0202953c(item)) func_020edc90(work + 36, (void *)item);
                    i++;
                    offset += 4;
                } while (i < n);
            }
         if (*(s32 *)(work + 44)) {
            void *old = M2C_FIELD(arg0, void **, 404);
            void *obj;
            if (old) (*(void (**)(void *))(*(u8 **)old + 4))(old);
            obj = func_0204c6e4(24, &data_02149748, 1333);
            if (obj) obj = int_vector_copy_ctor(obj, work + 36);
            M2C_FIELD(arg0, void **, 404) = obj;
        }
        func_020edb50(work + 36);
     }
     if (M2C_FIELD(arg0, void **, 408)) {
        n = M2C_FIELD(M2C_FIELD(arg0, void **, 408), s32 *, 8);
        i = 0;
        if (i < n) {
            offset = 0;
            do {
                u8 *base = M2C_FIELD(M2C_FIELD(arg0, void **, 408), s32 **, 4);
                uInt cur = *(s32 *)(base + offset);
                if (!func_02016a00(cur)) {
                    if (i != n - 1) {
                        void *v = int_vector_erase_at(M2C_FIELD(arg0, void **, 408), M2C_FIELD(M2C_FIELD(arg0, void **, 408), s32 *, 8) - 1);
                        M2C_FIELD(M2C_FIELD(arg0, void **, 408), void ***, 4)[i] = v;
                    } else {
                        int_vector_erase_at(M2C_FIELD(arg0, void **, 408), M2C_FIELD(M2C_FIELD(arg0, void **, 408), s32 *, 8) - 1);
                    }
                    break;
                }
                i++;
                offset += 4;
            } while (i < n);
        }
    }
    if (M2C_FIELD(func_020092a8(), u8 *, 7)) {
        func_020a186c();
        if (M2C_FIELD(arg0, u8 *, 228) == M2C_FIELD(func_020a2230(), u8 *, 0) && M2C_FIELD(arg0, u8 *, 551)) {
            info = M2C_FIELD(M2C_FIELD(arg0, void **, 352), void **, 8);
            switch (M2C_FIELD(info, u8 *, 92)) {
            case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: kind = 1; break;
            default: kind = 0; break;
            }
            if (!kind) {
                value = M2C_FIELD(arg0, u16 *, 416) + 1;
                if (value <= M2C_FIELD(info, u16 *, 98)) func_0205e7f4(arg0, value);
            }
        }
    }
     info = M2C_FIELD(M2C_FIELD(arg0, void **, 352), void **, 8);
    switch (M2C_FIELD(info, u8 *, 92)) {
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: kind = 1; break;
    default: kind = 0; break;
    }
    if (kind &&
        M2C_FIELD(arg0, u8 *, 558) >= 100 && M2C_FIELD(arg0, s32 *, 544)-- < 0 &&
        M2C_FIELD(M2C_FIELD(arg0, void **, 244), s32 *, 4) != 7) {
        info = M2C_FIELD(M2C_FIELD(arg0, void **, 352), void **, 8);
        if (M2C_FIELD(arg0, u16 *, 416) < (((u32)M2C_FIELD(info, u16 *, 98) << 14) >> 16)) {
        void *node;
        s32 a, b, c;
        s32 p1, p2;
        void *rc;
        *(s32 *)(work + 12) = 0;
        node = func_0202953c(func_02029214(1, (u8 *)arg0 + 220, (s32 *)(work + 12)));
        if (node) {
            func_020f2bd4(work + 16, func_02001170(M2C_FIELD(arg0, s32 *, 224)));
            p2 = (work[20] * 24) << 16;
            p1 = work[21] << 20;
            b = func_020833e4(func_0208330c(), &data_02149748, 1414, 40) - 20;
            a = func_020833e4(func_0208330c(), &data_02149748, 1413, 40) - 20;
            rc = func_0208330c();
            c = func_020833e4((unsigned)rc, &data_02149748, 1417, particle_effect_keyframe_count(node) >> 1);
            *(s32 *)(work + 8) = (a + (p2 >> 17)) << 12;
            *(s32 *)(work + 4) = (b + (p1 >> 17)) << 12;
            func_020f27d4(work + 24, (s32 *)(work + 8), (s32 *)(work + 4));
            func_020517a8(node, work + 24);
            M2C_FIELD(node, u16 *, 80) = 40;
            func_02029e88(node, 33, c);
        }
        M2C_FIELD(arg0, s32 *, 544) = func_020833e4(func_0208330c(), &data_02149748, 1425, 30) + 60;
        }
    }
    sim_unit_refresh_magic_stats(arg0);
    if (M2C_FIELD(arg0, u8 *, 556)) M2C_FIELD(arg0, u8 *, 556)--;
    if (M2C_FIELD(arg0, u8 *, 557)) M2C_FIELD(arg0, u8 *, 557)--;
 }

void sim_unit_start_status_timer_a(void *unit) {
    /* Restart this unit's status-gauge visibility countdown A at 60 ticks, so the
     * gauges stay visible after construction progress is written. SAME EXECUTION:
     * sim_entity_seed_status_timer_b is byte-identical apart from using counter B (+557/557)
     * instead of counter A (+556/556). */
    M2C_FIELD(unit, s8 *, SIM_ENT_STATUS_TIMER_A) = SIM_ENT_STATUS_TIMER_START;
}

/* Seeds the entity's SIM_ENT_STATUS_TIMER_B (+557) gauge-visibility countdown with
 * SIM_ENT_STATUS_TIMER_FRAMES (60) frames. func_0205f660 is the +556 sibling that
 * seeds TIMER_A with the same count; no other function shares this byte-identical
 * execution. */
void sim_entity_seed_status_timer_b(void *entity) {
    M2C_FIELD(entity, s8 *, SIM_ENT_STATUS_TIMER_B) = SIM_ENT_STATUS_TIMER_FRAMES;
}

/* Recalculates a sim unit's magic-influenced stats when SIM_UNIT_STATS_DIRTY is set,
 * clearing the flag; once all three sim-effect events have fired, also refreshes
 * the unit's board-position visual effects. */
void sim_unit_refresh_magic_stats(void *unit) {
    M2C_UNK recalc_unit_stats(void *, void *);
    void sim_unit_refresh_pos_change_effects(void *);
    extern s32 g_particle_effect_event_count;
    if (M2C_FIELD(unit, u8 *, SIM_UNIT_STATS_DIRTY) == 0) {
        return;
    }
    recalc_unit_stats(unit + SIM_UNIT_MAGIC_STATS, unit + SIM_UNIT_INFLUENCE_REFS);
    M2C_FIELD(unit, u8 *, SIM_UNIT_STATS_DIRTY) = 0U;
    if (g_particle_effect_event_count != PARTICLE_SIM_EVT_COUNT_COMPLETE) {
        return;
    }
    sim_unit_refresh_pos_change_effects(unit);
}

/* Refresh a unit's visual effects after its cached board positions change.  Read the
 * stage weather tile, scale it to a fixed-point offset, ask sim_unit_pos_change_flags
 * which of the five position slots advanced, re-anchor the two matching particle
 * effects, then ensure or remove one visual effect per slot.
 * NOTE (same execution): func_02029214 (xy-byte particle spawn) is shared with the
 * other particle spawn helpers (only the event id and init differ); the ensure/remove
 * calls are shared with the other direction-effect refresh paths. */
void sim_unit_refresh_pos_change_effects(void *unit) {
    void init_byte_board_pos(void *, s32, s32);
    void byte_board_pos_scale_8(void *, void *);
    void mem_fill_bytes(void *, s32, s32);
    void sim_unit_pos_change_flags(void *, s32, u8 *, u8 *, u8 *);
    s32 func_02029214(s32, void *, s32 *);
    void *particle_effect_find_by_id(s32);
    void particle_effect_set_param(void *, s32, s32);
    void vector2f_init_xy(void *, s32 *, s32 *);
    void effect_set_position_fx(void *, void *);
    void sim_unit_ensure_visual_effect(void *, s32, void *, s32);
    void sim_unit_remove_visual_effect(void *, s32);

    u8 *bytes = unit;
    u16 changeCounts[5];
    u8 particle2Pos[12];
    u8 particle3Pos[12];
    u8 fx0Pos[12];
    u8 fx0AltPos[12];
    u8 fx1Pos[12];
    u8 fx2Pos[12];
    u8 fx3Pos[12];
    u8 fx4Pos[12];
    u8 scaledWeatherPos[8];
    u8 weatherPos[8];
    s32 spawnParam;
    s32 particle2X;
    s32 particle2Y;
    s32 particle3X;
    s32 particle3Y;
    s32 fx0X;
    s32 fx0Y;
    s32 fx0AltX;
    s32 fx0AltY;
    s32 fx1X;
    s32 fx1Y;
    s32 fx2X;
    s32 fx2Y;
    s32 fx3X;
    s32 fx3Y;
    s32 fx4X;
    s32 fx4Y;
    u8 changeFlags[5];
    s32 slot;
    s32 flag;
    void *particleFx;
    u8 *stage;
    u8 stageX;
    u8 stageY;

    stage = *(u8 **)(*(u8 **)(bytes + 224) + 4);
    stageX = stage[30];
    stageY = stage[31];
    changeFlags[3] = stageX;
    changeFlags[4] = stageY;
    init_byte_board_pos(weatherPos, stageX, stageY);
    byte_board_pos_scale_8(scaledWeatherPos, weatherPos);
    mem_fill_bytes(changeCounts, 0, 10);
    for (slot = 0; slot < 5; slot++) {
        sim_unit_pos_change_flags(bytes + 356, slot, &changeFlags[2], &changeFlags[1], &changeFlags[0]);
        changeCounts[slot] += (changeFlags[0] != 0);
        if (changeFlags[2] != 0) {
            spawnParam = 0;
            particleFx = particle_effect_find_by_id(func_02029214(2, bytes + 220, &spawnParam));
            if (particleFx != 0) {
                particle_effect_set_param(particleFx, 33, -1);
                particle2X = (scaledWeatherPos[4] >> 1) << 12;
                particle2Y = ((-scaledWeatherPos[5]) >> 2) << 12;
                vector2f_init_xy(particle2Pos, &particle2X, &particle2Y);
                effect_set_position_fx(particleFx, particle2Pos);
            }
        }
        if (changeFlags[1] != 0) {
            spawnParam = 0;
            particleFx = particle_effect_find_by_id(func_02029214(3, bytes + 220, &spawnParam));
            if (particleFx != 0) {
                particle_effect_set_param(particleFx, 33, -1);
                particle3X = (scaledWeatherPos[4] >> 1) << 12;
                particle3Y = ((-scaledWeatherPos[5]) >> 2) << 12;
                vector2f_init_xy(particle3Pos, &particle3X, &particle3Y);
                effect_set_position_fx(particleFx, particle3Pos);
            }
        }
    }
    for (flag = 0; flag < 5; flag++) {
        if (changeCounts[flag] != 0) {
            switch (flag) {
            case 0:
                if ((*(u8 *)(*(u8 **)(*(u8 **)(bytes + 352) + 8) + SIM_POS_FX_STAGE_BYTE) != SIM_POS_FX_STAGE_ALT_B)
                    && (*(u8 *)(*(u8 **)(*(u8 **)(bytes + 352) + 8) + SIM_POS_FX_STAGE_BYTE) != SIM_POS_FX_STAGE_ALT_A)) {
                    fx0X = 0;
                    fx0Y = (-8 - scaledWeatherPos[5]) << 12;
                    vector2f_init_xy(fx0Pos, &fx0X, &fx0Y);
                    sim_unit_ensure_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_0, fx0Pos, 100);
                } else {
                    fx0AltX = 0;
                    fx0AltY = 0;
                    vector2f_init_xy(fx0AltPos, &fx0AltX, &fx0AltY);
                    sim_unit_ensure_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_0_ALT, fx0AltPos, 100);
                }
                break;
            case 1:
                fx1X = 0;
                fx1Y = (-8 - scaledWeatherPos[5]) << 12;
                vector2f_init_xy(fx1Pos, &fx1X, &fx1Y);
                sim_unit_ensure_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_1, fx1Pos, 100);
                break;
            case 2:
                fx2X = 0;
                fx2Y = (-8 - scaledWeatherPos[5]) << 12;
                vector2f_init_xy(fx2Pos, &fx2X, &fx2Y);
                sim_unit_ensure_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_2, fx2Pos, 100);
                break;
            case 3:
                fx3X = 0;
                fx3Y = (-8 - scaledWeatherPos[5]) << 12;
                vector2f_init_xy(fx3Pos, &fx3X, &fx3Y);
                sim_unit_ensure_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_3, fx3Pos, 100);
                break;
            case 4:
                fx4X = 0;
                fx4Y = (-8 - scaledWeatherPos[5]) << 12;
                vector2f_init_xy(fx4Pos, &fx4X, &fx4Y);
                sim_unit_ensure_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_4, fx4Pos, 100);
                break;
            }
        } else {
            switch (flag) {
            case 0:
                if ((*(u8 *)(*(u8 **)(*(u8 **)(bytes + 352) + 8) + SIM_POS_FX_STAGE_BYTE) != SIM_POS_FX_STAGE_ALT_B)
                    && (*(u8 *)(*(u8 **)(*(u8 **)(bytes + 352) + 8) + SIM_POS_FX_STAGE_BYTE) != SIM_POS_FX_STAGE_ALT_A)) {
                    sim_unit_remove_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_0);
                } else {
                    sim_unit_remove_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_0_ALT);
                }
                break;
            case 1:
                sim_unit_remove_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_1);
                break;
            case 2:
                sim_unit_remove_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_2);
                break;
            case 3:
                sim_unit_remove_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_3);
                break;
            case 4:
                sim_unit_remove_visual_effect(bytes, SIM_POS_CHANGE_FX_SLOT_4);
                break;
            }
        }
    }
}

/* Ensures the sim unit carries a visual effect of the requested kind: returns early
 * if its effect-id list already holds one of that kind, otherwise creates the effect
 * from its factory and registers the new id on the unit. arg2/arg3 are unused here.
 * NOTE (same execution): the effect-kind search loop is shared with
 * sim_unit_remove_visual_effect, but no whole-function twin exists. */
void sim_unit_ensure_visual_effect(void *entity, s32 kind, void *unusedPos, s32 unusedParam) {
    void *entity_get_effect_list(void); /* r0 still holds entity at this call */
    void *effect_find_by_id(s32);
    s32 effect_create_from_factory(s32, void *, void *, s32);
    void entity_track_effect(void *, s32);

    s32 effectId = 0;
    void *effectIds = entity_get_effect_list();
    s32 factoryParam;
    s32 i;

    if (effectIds != 0) {
        i = 0;
        while (i < M2C_FIELD(effectIds, s32 *, EFFECT_ID_LIST_COUNT)) {
            void *fx = effect_find_by_id(((s32 *)M2C_FIELD(effectIds, void **, EFFECT_ID_LIST_ITEMS))[i]);
            if (fx != 0 && kind == M2C_FIELD(fx, s32 *, FX_OBJ_KIND)) {
                effectId = 1;
                break;
            }
            i++;
        }
    }

    if (effectId != 0) {
        return;
    }

    factoryParam = 0;
    effectId = effect_create_from_factory(kind, (u8 *)entity + 220, &factoryParam, 0);
    if (effect_find_by_id(effectId) == 0) {
        return;
    }

    entity_track_effect(entity, effectId);
}

/* Remove the first visual effect of the requested kind from a sim unit: scan
 * the unit's effect-id list and destroy the matching effect by id.
 * NOTE (same execution): the effect-kind search loop is shared with
 * sim_unit_ensure_visual_effect, but no whole-function twin exists. */
void sim_unit_remove_visual_effect(void *entity, s32 kind) {
    void *entity_get_effect_list(void);
    void *effect_find_by_id(s32);
    void effect_destroy_by_id(void *, s32);
    void *effectIds;
    s32 i;
    s32 effectId;
    void *effect;

    effectIds = entity_get_effect_list();
    if (effectIds == 0) return;
    i = 0;
    if (M2C_FIELD(effectIds, s32 *, EFFECT_ID_LIST_COUNT) <= 0) return;
    do {
        effectId = ((s32 *)M2C_FIELD(effectIds, void **, EFFECT_ID_LIST_ITEMS))[i];
        effect = effect_find_by_id(effectId);
        if (effect != 0 && kind == M2C_FIELD(effect, s32 *, FX_OBJ_KIND)) {
            effect_destroy_by_id(entity, effectId);
            return;
        }
        i++;
    } while (i < M2C_FIELD(effectIds, s32 *, EFFECT_ID_LIST_COUNT));
}

/* Whether a unit's category is one of the direction/team marker categories (5, 6).
 * NOTE (same execution): byte-identical to unit_should_draw_direction_overlay in
 * main_0203638C.c; unit_should_draw_icon_overlay tests the complementary set. */
s32 unit_is_marker_category(void *unit) {
    s32 isMarker;
    u8 category;

    isMarker = 1;
    category = M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    if ((category != UNIT_OVERLAY_CAT_MARKER_HI) && (category != UNIT_OVERLAY_CAT_MARKER_LO)) {
        isMarker = 0;
    }
    return isMarker;
}

