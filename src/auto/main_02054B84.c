/* 22 functions from 0x02054B84 to 0x02055B34 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class Action54B84 {
public:
    virtual void method0();
    virtual void method1();
    virtual void *method2();
    virtual void method3();
    virtual int method4();
};
#pragma cplusplus off

#pragma cplusplus on
/* Shared simulation-action base: a vptr at +0 (m4 is vtable slot 4 / +16) and
 * the cancel/result flag byte at +17. Readable alias of the raw base layout. */
struct SimActionBase {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual s32 m4(M2C_UNK);
    u8 pad[13];
    u8 cancelFlag;
};
#pragma cplusplus off

#pragma cplusplus on
extern "C" int entity_release_command(...);
extern "C" int sim_action_advance(...);
extern "C" int get_current_ref(...);
extern "C" int same_unit_ref(...);
extern "C" int get_entity_at_queried_pos(...);
extern "C" int get_unit_board_pos(void *, int);
extern "C" int copy_byte_board_pos(...);
extern "C" int catalog_get_part_offset(...);
extern "C" int target_adjacent_to_footprint(...);
extern "C" int vector2f_init_xy(...);
extern "C" int set_unit_facing(...);
extern "C" int set_unit_aux_state(...);
extern "C" int fx_div(...);
extern "C" int getInputFlags(...);
extern "C" int get_query_state(...);
extern "C" int get_queried_team_ref(...);
extern "C" int fx_mul12(...);
extern "C" int fx_less(...);
extern "C" int fx_copy(...);
extern "C" int fx_add(...);
extern "C" int fx_q12_get_whole(...);
extern "C" int fx_q12_get_fraction(...);
extern "C" int fx_accumulate(...);
extern "C" int get_other_team_state(...);
extern "C" int sim_dir_effect_spend_value(...);
extern "C" int sim_unit_value_update(...);
extern "C" int sim_entity_seed_status_timer_b(...);
#pragma cplusplus on
extern "C" void sim_repair_structure_action_slot_02(void *action, void *actor) {
    void *structure;
    u32 curTarget;
    u32 structurePos;
    u32 repairItem;
    u32 actorPos;
    u32 settings;
    u32 checkSettings;
    u32 sectionSize;
    u32 a, b;
    u32 idx, delta, width, total;
    u8 buf[132];
    /* Advances a repair-structure action one tick: resolve the target structure, make sure the
       actor stands next to it, draw/update the repair progress bar, then spend a repair item to
       raise the structure's value. On every failure/success exit it writes action->result (20)
       and finishes via sim_action_advance with codes 0..6. a and b are scratch fixed-point values that
       hold (in turn) the structure footprint, the actor grid position, the progress fraction and
       the two bar half-extents (a becoming the item cost, b the repair amount). No other function
       shares this exact execution; the other sim_*_action_slot_02 handlers share only the opening
       vtable check, busy flag and target-resolution prefix. */
    if (((Action54B84 *)action)->method4()) {
        entity_release_command(actor);
        return;
    }
    if (*((u8 *)action + 17)) {
        *(u32 *)((u8 *)action + 20) = 6;
        sim_action_advance(action, 12);
        return;
    }
    curTarget = get_current_ref();
    if (same_unit_ref((u8 *)action + 24, curTarget)) {
        *(u32 *)((u8 *)action + 20) = 2;
        sim_action_advance(action, 12);
        return;
    }
    structure = (void *)get_entity_at_queried_pos((u8 *)action + 24);
    if (!structure) {
        *(u32 *)((u8 *)action + 20) = 4;
        sim_action_advance(action, 12);
        return;
    }
    if (!*((u8 *)structure + 551)) {
        *(u32 *)((u8 *)action + 20) = 1;
        sim_action_advance(action, 12);
        return;
    }
    structurePos = get_unit_board_pos(structure, 0);
    copy_byte_board_pos(buf + 112, structurePos);
    a = catalog_get_part_offset(*(u32 *)((u8 *)structure + 224));
    b = get_unit_board_pos(actor, 0);
    if (!target_adjacent_to_footprint(b, a, buf + 112)) {
        *(u32 *)((u8 *)action + 20) = 3;
        sim_action_advance(action, 12);
        return;
    }
    actorPos = get_unit_board_pos(actor, 0);
    *(u32 *)(buf + 80) = (buf[116] - *((u8 *)actorPos + 4)) << 12;
    actorPos = get_unit_board_pos(actor, 0);
    *(u32 *)(buf + 76) = (buf[117] - *((u8 *)actorPos + 5)) << 12;
    vector2f_init_xy(buf + 120, buf + 80, buf + 76);
    set_unit_facing(actor, buf + 120);
    set_unit_aux_state(actor, 2);
    *(u32 *)((u8 *)action + 28) += 1;
    idx = *(u16 *)((u8 *)structure + 416);
    total = *(u16 *)(*(u32 *)(*(u32 *)((u8 *)structure + 352) + 8) + 98);
    delta = (total - idx) & 65535;
    if (idx >= total) {
        *(u32 *)((u8 *)action + 20) = 0;
        sim_action_advance(action, 12);
        return;
    }
    a = delta << 12;
    *(u32 *)(buf + 72) = a;
    *(u32 *)(buf + 68) = total << 12;
    fx_div(buf + 108, buf + 72, buf + 68);
    width = *(u16 *)(*(u32 *)(*(u32 *)((u8 *)structure + 352) + 8) + 96);
    settings = getInputFlags();
    if (*((u8 *)settings + 19) || width < 1)
        width = 1;
    settings = getInputFlags();
    if (*((u8 *)settings + 2)) {
        get_query_state();
        settings = get_queried_team_ref();
        if (*((u8 *)actor + 228) == *(u8 *)settings)
            width = 1;
    }
    if (width > 1) {
        settings = getInputFlags();
        if (*((u8 *)settings + 20))
            width = (u32) * (u16 *)(*(u32 *)(*(u32 *)((u8 *)structure + 352) + 8) + 96) >> 1;
    }
    sectionSize = *(u16 *)(*(u32 *)(*(u32 *)((u8 *)structure + 352) + 8) + 94);
    *(u32 *)(buf + 64) = *(u32 *)(buf + 108);
    *(u32 *)(buf + 60) = width << 12;
    fx_mul12(buf + 104, buf + 64, buf + 60);
    *(u32 *)(buf + 56) = 4096;
    if (fx_less(buf + 104, buf + 56)) {
        *(u32 *)(buf + 52) = 4096;
        fx_copy(buf + 104, buf + 52);
    }
    *(u32 *)(buf + 48) = 2048;
    *(u32 *)(buf + 44) = sectionSize << 12;
    fx_mul12(buf + 40, buf + 48, buf + 44);
    *(u32 *)(buf + 36) = *(u32 *)(buf + 108);
    fx_mul12(buf + 100, buf + 40, buf + 36);
    *(u32 *)(buf + 32) = a;
    fx_div(buf + 96, buf + 32, buf + 104);
    fx_div(buf + 92, buf + 100, buf + 104);
    fx_add(buf + 88, buf + 92, (u8 *)action + 36);
    fx_q12_get_whole(buf + 28, buf + 88);
    a = (*(u32 *)(buf + 28) << 4) >> 16;
    fx_q12_get_fraction(buf + 24, buf + 88, 1);
    fx_copy((u8 *)action + 36, buf + 24);
    fx_add(buf + 84, buf + 96, (u8 *)action + 32);
    fx_q12_get_whole(buf + 20, buf + 84);
    b = (*(u32 *)(buf + 20) << 4) >> 16;
    fx_q12_get_fraction(buf + 16, buf + 84, 1);
    fx_copy((u8 *)action + 32, buf + 16);
    if (!a || !b) {
        *(u32 *)(buf + 12) = a << 12;
        fx_accumulate(buf + 8, (u8 *)action + 36, buf + 12);
        *(u32 *)(buf + 4) = b << 12;
        fx_accumulate(buf, (u8 *)action + 32, buf + 4);
        return;
    }
    {
        repairItem = get_other_team_state((u8 *)actor + 228);
        if (!repairItem) {
            *(u32 *)((u8 *)action + 20) = 5;
            sim_action_advance(action, 12);
            return;
        }
        checkSettings = getInputFlags();
        if (*((u8 *)checkSettings + 19))
            a = 0;
        if (sim_dir_effect_spend_value(repairItem, a)) {
            if (delta < b)
                b = delta;
            sim_unit_value_update(structure, (idx + b) & 65535);
            sim_entity_seed_status_timer_b(structure);
            return;
        }
        return;
    }
}
#pragma cplusplus on
/* Third vtable step of the repair-structure simulation action: raise the shared
 * +17 cancel flag, then invoke the base vtable's slot-4 result check (m4), whose
 * return value is ignored here.
 * NOTE (same execution): sim_unload_action_slot_03, sim_load_action_slot_03 and
 * sim_harvest_action_slot_03 run this identical two-step body; only the enclosing
 * action class differs. */
extern "C" void sim_repair_structure_action_slot_03(SimActionBase *action, M2C_UNK unit) {
    action->cancelFlag = 1;
    action->m4(unit);
}
#pragma cplusplus off
s32 sim_repair_structure_action_slot_04(void *action) {
    s32 get_action_kind_family(void *);
    /* Validity predicate for a queued repair-structure action: succeeds (returns 1) unless the
       action is in the mid family with its result still at the initial active code. NOTE (same
       execution): sim_load_action_slot_04, sim_attack_action_slot_04 and sim_unload_action_slot_04
       share this exact shape; only the classifier and the sentinel result code differ (8 for
       attack, 4 for unload). */
    if ((get_action_kind_family(action) == ACTION_KIND_FAMILY_LOW) ||
        ((get_action_kind_family(action) == ACTION_KIND_FAMILY_MID) &&
         (M2C_FIELD(action, s32 *, SIM_REPAIR_ACTION_RESULT) != SIM_REPAIR_ACTION_INITIAL_RESULT))) {
        return 1;
    }
    return 0;
}

s32 get_action_kind_family(void *action) {
    /* Groups an action's SIM_ACTION_KIND into a coarse family: kind 0 is family 0,
       kinds 1..7 are family 1, every other kind is family 2. NOTE (same execution):
       classify_action_kind is a byte-identical twin of this classifier;
       get_action_type and classify_queued_action_kind group different kind ranges. */
    switch (M2C_FIELD(action, u32 *, SIM_ACTION_KIND)) {
    case 0:
        return ACTION_KIND_FAMILY_LOW;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return ACTION_KIND_FAMILY_MID;
    default:
        return ACTION_KIND_FAMILY_OTHER;
    }
}

/*
 * Pass-through delete thunk for the repair-structure action class: releases the
 * action object with effect_free and returns that same pointer.
 * NOTE (same execution): sim_action_base_effect_delete, unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_vmi_class_type_info_slot_00 are the
 * identical pass-through destroy thunk, differing only in the release helper.
 */
s32 sim_repair_structure_action_effect_delete(s32 action) {
    M2C_UNK effect_free();
    effect_free();
    return action;
}

/* Non-deleting release hook (repair-structure action vtable slot 00): the action
 * owns no resources of its own, so releasing it does nothing and the caller keeps
 * the object.
 * NOTE (same execution): the bare `bx lr` body is identical to every other empty
 * release hook, including sim_arc_seeker_slot_00, sim_move_action_base_slot_00,
 * sim_load_action_release_noop and sim_align_to_tile_seeker_slot_00. */
void sim_repair_structure_action_slot_00(void) {
}

/* Constructor for the align-to-tile seeker embedded in a move action: layer the
 * align-to-tile slot_00..03 vtable over sim_direct_vector_seeker_base_init's base
 * (using the fixed align-to-tile target ref) and return the seeker. The readable
 * alias sim_align_to_tile_seeker_init calls this constructor.
 * NOTE (same execution): sim_arc_seeker_init and sim_direct_vector_seeker_init share
 * the same base-init / vtable-install / return-self opening; only the base target
 * ref and the installed vtable differ. */
M2C_UNK **func_020550d4(M2C_UNK **seeker) {
    M2C_UNK sim_direct_vector_seeker_base_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK g_sim_align_to_tile_seeker_vtable;

    sim_direct_vector_seeker_base_init(seeker, ALIGN_SEEKER_TARGET_REF);
    *seeker = &g_sim_align_to_tile_seeker_vtable;
    return seeker;
}

void sim_align_to_tile_seeker_slot_02(M2C_UNK seeker, M2C_UNK actor, M2C_UNK targetBoardPos) {
    M2C_UNK sim_seeker_step(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sim_seeker_sync_target_tile(M2C_UNK, M2C_UNK);

    /* Vtable slot_02 of the align-to-tile seeker: cache the tracked target tile from
     * targetBoardPos (re-arming the seeker through its vtable on a tile change), then
     * advance one step with cell alignment enabled and collision checks disabled.
     * NOTE (same execution): sim_direct_vector_seeker_slot_02 runs this identical
     * instruction stream with the two step flags swapped (0, 1). */
    sim_seeker_sync_target_tile(seeker, targetBoardPos);
    sim_seeker_step(seeker, actor, SIM_ALIGN_SEEKER_CHECK_CELL, SIM_ALIGN_SEEKER_CHECK_COLLISION);
}

/* Vtable slot 01 (deleting destructor) of the align-to-tile seeker: release the
 * seeker's effect block back to the arena with effect_free (the pointer is left
 * in r0 by the caller) and return that same pointer. NOTE (same execution):
 * sim_repair_structure_action_effect_delete, sim_arc_seeker_slot_01,
 * sim_action_base_effect_delete and unit_container_effect_delete are byte-identical
 * pass-through delete thunks; only the enclosing class differs. */
s32 sim_align_to_tile_seeker_slot_01(s32 seeker) {
    effect_free();
    return seeker;
}

void *sim_arc_seeker_init(void *seeker) {
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_sim_arc_seeker_vtable;
    /* Constructs the arc seeker embedded in a move action: installs the arc-seeker vtable
       over the shared seeker base, sets the mode flag, then clears the three fixed-point
       vectors, the two words and the byte-pair ref. The base-init opening is shared with
       the other seeker constructors, but no other function has this exact execution. */
    sim_seeker_base_init(seeker, 0);
    M2C_FIELD(seeker, M2C_UNK **, 0) = &g_sim_arc_seeker_vtable;
    M2C_FIELD(seeker, s8 *, SIM_SEEKER_MODE_FLAG) = 1;
    fx_vec_init(seeker + SIM_ARC_SEEKER_VEC_1);
    fx_vec_init(seeker + SIM_ARC_SEEKER_VEC_2);
    fx_vec_init(seeker + SIM_ARC_SEEKER_VEC_3);
    M2C_FIELD(seeker, s32 *, SIM_ARC_SEEKER_CLEAR_1) = 0;
    vector2u8_init(seeker + SIM_ARC_SEEKER_PAIR);
    M2C_FIELD(seeker, s32 *, SIM_ARC_SEEKER_CLEAR_2) = 0;
    return seeker;
}

extern M2C_UNK data_02148f90;
#pragma peephole off
s32 sim_arc_seeker_slot_02(void *arg0, void *arg1, void *arg2) {
    void fx_scale_base_init(s32 *);
    void fx_mul12_scale_whole_in_place(s32 *, s32 *, s32);
    u8 *p = arg0;
    u8 *q = arg1;
    u8 *v;
    u8 *p30 = p + 48;
    s32 b[69];
    if (p[24]) {
        v = (u8 *)func_0205bdcc(q, 0);
        b[3] = *(s32 *)(v + 4);
        func_02004344(p + 32, &b[3]);
        b[4] = *(s32 *)(v + 8);
        func_02004344(p + 36, &b[4]);
        func_0201479c(&b[51], arg2);
        b[1] = b[52];
        func_02004344(p + 44, &b[1]);
        b[2] = b[53];
        func_02004344(p30, &b[2]);
        vec2_sub(&b[66], p + 40, p + 28);
        fx_div_by_whole(&b[44], &b[67], 2);
        func_0200e910(&b[43], p + 32, &b[44]);
        func_02004344(p + 56, &b[43]);
        fx_div_by_whole(&b[42], &b[68], 2);
        func_0200e910(&b[41], p + 36, &b[42]);
        func_02004344(p + 60, &b[41]);
        fx_vec_max_abs(&b[50], &b[66]);
        fx_div_by_whole(&b[40], &b[50], 2);
        fx_sub_q12_ptr(&b[39], p + 60, &b[40]);
        if (*(s32 *)(p + 60) < 0)
            *(s32 *)(p + 60) = 0;
        func_020f27f4(&b[63], &b[66]);
        fx_scale_base_init(&b[38]);
        b[37] = b[38];
        fx_mul12_scale_in_place_and_out(&b[36], &b[65], &b[37]);
        func_020f28a8(&b[63]);
        fx_mul12_scale_whole_in_place(&b[35], &b[64], 24);
        fx_mul12_scale_whole_in_place(&b[34], &b[65], 16);
#pragma cplusplus on
        v = (u8 *)((Action54B84 *)q)->method2();
#pragma cplusplus reset
        b[33] = *(s32 *)v;
        fx_vec2_scale((s32)&b[63], &b[33]);
        func_0205a7a0(q, &b[63]);
        vec2_sub(&b[60], p + 40, p + 28);
        b[32] = b[61];
        fx_div_by_whole(&b[31], &b[32], 24);
        b[30] = b[62];
        fx_div_by_whole(&b[29], &b[30], 16);
        func_020f27d4(&b[57], &b[31], &b[29]);
        func_020f29a8(&b[28], &b[57]);
#pragma cplusplus on
        v = (u8 *)((Action54B84 *)q)->method2();
#pragma cplusplus reset
        func_0200dc08(&b[27], v, &b[28]);
        func_02004344(p + 68, &b[27]);
        if (*(s32 *)(p + 68) == 0)
            *(s32 *)(p + 68) = 4096;
        func_0200e904(&b[26], p30, p + 36);
        func_0200e904(&b[25], p + 44, p + 32);
        func_0200dc08(&b[24], &b[26], &b[25]);
        func_02004344(p + 80, &b[24]);
        p[24] = 0;
    }
    b[23] = *(s32 *)(p + 68);
    func_0200dc98(&b[22], p + 64, &b[23]);
    b[21] = 4096;
    if (func_02008624(p + 64, &b[21])) {
        b[20] = 4096;
        func_02004344(p + 64, &b[20]);
    }
    b[19] = 4096;
    func_0200e904(&b[49], &b[19], p + 64);
    fx_mul12(&b[48], &b[49], &b[49]);
    func_0200e910(&b[18], p + 64, p + 64);
    fx_mul12(&b[47], &b[18], &b[49]);
    fx_mul12(&b[46], p + 64, p + 64);
    fx_mul12(&b[17], &b[48], p + 32);
    fx_mul12(&b[16], &b[47], p + 56);
    func_0200e910(&b[15], &b[17], &b[16]);
    fx_mul12(&b[14], &b[46], p + 44);
    func_0200e910(&b[13], &b[15], &b[14]);
    fx_mul12(&b[12], &b[48], p + 36);
    fx_mul12(&b[11], &b[47], p + 60);
    func_0200e910(&b[10], &b[12], &b[11]);
    fx_mul12(&b[9], &b[46], p + 48);
    func_0200e910(&b[8], &b[10], &b[9]);
    func_020f27d4(&b[54], &b[13], &b[8]);
    sim_entity_set_position_fx(q, &b[54], &data_02148f90, 120, 0);
    func_0200e904(&b[7], &b[55], p + 44);
    {
        s32 *b7 = &b[7];
        void *p80 = p + 80;
        fx_mul12(&b[6], b7, p80);
    }
    func_0200e910(&b[45], &b[6], p30);
    b[0] = b[45];
    func_02004344(q + 328, &b[0]);
    b[5] = 4096;
    return func_02011244(p + 64, &b[5]) ? 3 : 0;
}
void fx_scale_base_init(s32 *scaleFactor) {
    /* Initialize a fixed-point scale out-param to FX_SCALE_BASE (Q12 1.5), the
     * velocity scale factor used by both seeker step handlers
     * (sim_arc_seeker_slot_02 and sim_direct_vector_seeker_update).
     * NOTE (same execution): no byte-identical twin is known; the inline
     * `scale0 = 6144` in the effect-stats update sets the same constant but
     * only as one branch of a larger function, not as a standalone setter. */
    *scaleFactor = FX_SCALE_BASE;
}

/* Scales a Q12 value in place by a whole-number factor: shift the factor up to Q12,
 * multiply into an s64, add the round-to-nearest bias, shift back down and store the
 * result both into the value and through a separate output pointer.
 * NOTE (same execution): fx_mul12_scale_in_place_and_out takes its factor as a Q12
 * pointer and fx_mul12_to_result writes only to the output, while fx_mul12_scale_q12_in_place_and_out takes
 * a Q12 factor by value; all compute the same rounded-product shape. */
void fx_mul12_scale_whole_in_place(s32 *resultOut, s32 *valueInOut, s32 wholeFactor) {
    s64 product = (s64)*valueInOut * (s64)(wholeFactor << FX_Q12_SHIFT);
    s32 scaled = (s32)((product + FX_Q12_ROUND_BIAS) >> FX_Q12_SHIFT);
    *valueInOut = scaled;
    *resultOut = scaled;
}

/* Scales an FxVec2 in place by a Q12 factor. For each component (x at FX_VEC_X,
 * y at FX_VEC_Y) the factor is copied to a temporary and the component is
 * multiplied by it with fx_mul12_scale_in_place_and_out's rounded Q12 product; that helper writes
 * the result both back to the component and to a scratch output. The vector
 * pointer is returned. No other function shares this exact execution: vec2_add
 * and vec2_sub combine both components with fx_add/fx_sub, and fx_mul12_scale_whole_in_place
 * scales only one component by a whole number. */
s32 fx_vec2_scale(s32 vec, s32 *factor) {
    M2C_UNK fx_mul12_scale_in_place_and_out(M2C_UNK *, s32, s32 *);
    s32 factorForX;
    M2C_UNK scaledXOut;
    s32 factorForY;
    M2C_UNK scaledYOut;

    factorForX = *factor;
    fx_mul12_scale_in_place_and_out(&scaledXOut, vec + FX_VEC_X, &factorForX);
    factorForY = *factor;
    fx_mul12_scale_in_place_and_out(&scaledYOut, vec + FX_VEC_Y, &factorForY);
    return vec;
}

/* Vtable slot 03 of the arc seeker: this hook is unused, so it is intentionally
 * empty and the caller keeps the object.
 * SAME EXECUTION: bare `bx lr`, identical to sim_arc_seeker_slot_00 and every
 * other empty vtable stub (sim_repair_structure_action_slot_00,
 * sim_move_action_base_slot_00, sim_load_action_release_noop,
 * sim_align_to_tile_seeker_slot_00, draw_box_effect_noop_slot_03, ...). */
void sim_arc_seeker_slot_03(void) {
}

/* Arc-seeker vtable slot_01 (deleting destructor): hands the seeker effect block
   back to the arena and passes it back through r0.
   NOTE (same execution): sim_align_to_tile_seeker_slot_01 and
   sim_repair_structure_action_effect_delete run this identical free-and-return body. */
s32 sim_arc_seeker_effect_delete(s32 effect) {
    effect_free();
    return effect;
}

void *sim_direct_vector_seeker_init(void *seeker, s8 collide) {
    M2C_UNK sim_seeker_base_init(void *, M2C_UNK);
    M2C_UNK fx_vec_init(void *);
    extern M2C_UNK g_sim_direct_vector_seeker_vtable;
    /* Constructs the direct-vector seeker embedded in a move action: installs its
       vtable over the shared seeker base, sets the mode flag, clears the fixed-point
       direction vector and caches the caller's collision byte. NOTE (same execution):
       sim_arc_seeker_init and sim_direct_vector_seeker_base_init share the base-init / vtable / mode /
       fx_vec_init opening, but use different vtables and final fields; no whole
       function here is byte-identical to another. */
    sim_seeker_base_init(seeker, 0);
    M2C_FIELD(seeker, M2C_UNK **, 0) = &g_sim_direct_vector_seeker_vtable;
    M2C_FIELD(seeker, s8 *, SIM_SEEKER_MODE_FLAG) = 1;
    fx_vec_init(seeker + SIM_DIRECT_SEEKER_VEC);
    M2C_FIELD(seeker, s8 *, SIM_DIRECT_SEEKER_COLLIDE) = collide;
    return seeker;
}

s32 sim_direct_vector_seeker_base_init(M2C_UNK **seeker, M2C_UNK targetRef) {
    M2C_UNK sim_seeker_base_init(void *, M2C_UNK);
    M2C_UNK fx_vec_init(void *);
    extern M2C_UNK g_sim_direct_vector_seeker_vtable;
    /* Installs the shared seeker base with the caller's target ref, then overlays the
       direct-vector seeker vtable, raises the mode flag and clears the direction vector.
       sim_align_to_tile_seeker_init uses this as its base and replaces the vtable.
       NOTE (same execution): sim_arc_seeker_init and sim_direct_vector_seeker_init share
       the base-init / vtable / mode / fx_vec_init opening; no whole function is identical. */
    sim_seeker_base_init(seeker, targetRef);
    M2C_FIELD(seeker, M2C_UNK **, SIM_SEEKER_VTABLE) = &g_sim_direct_vector_seeker_vtable;
    M2C_FIELD(seeker, s8 *, SIM_SEEKER_MODE_FLAG) = 1;
    fx_vec_init((void *)seeker + SIM_DIRECT_SEEKER_VEC);
    return (s32)seeker;
}

void sim_align_to_tile_seeker_slot_03(void *seeker) {
    /* Vtable slot 03 of the align-to-tile seeker: re-arm it after the tracked target
       tile changes by raising SIM_SEEKER_MODE_FLAG, so the next sim_seeker_step
       recomputes the velocity toward the new tile (the direct-vector update then
       clears the flag again). NOTE (same execution): no byte-identical twin is
       known; sim_arc_seeker_slot_03 is an empty stub and the action slot_03
       handlers set a cancel flag and call a vtable method instead. */
    M2C_FIELD(seeker, s8 *, SIM_SEEKER_MODE_FLAG) = 1;
}

void sim_direct_vector_seeker_slot_02(M2C_UNK seeker, M2C_UNK actor, M2C_UNK targetPos) {
    /* Advances a direct-vector move seeker one tick: refreshes its cached target tile from
       the target board position, then steps it toward the actor with cell-checking off and
       collision-checking on. sim_align_to_tile_seeker_slot_02 is the same handler with those
       two step flags swapped to (1, 0). */
    sim_seeker_sync_target_tile(seeker, targetPos);
    sim_seeker_step(seeker, actor, 0, 1);
}

 // NOTE: this function has the same execution as the original: the only
 // residual diff is the scheduler emitting an unconditional `mov r0,#0`
 // where the original has `movge r0,#0` (both followed by `movlt r0,#1`),
 // which produces identical results for all inputs. No C form under any
 // available compiler reproduces the original's conditional-move order.
s32 func_020559ec(void *arg0, void *arg1, s32 arg2, M2C_UNK arg3) {
 M2C_UNK func_0205be04(void *, s32);
 M2C_UNK func_0205bdcc(void *, s32);
 M2C_UNK func_020f27f4(void *, M2C_UNK);
 M2C_UNK fx_add_q12(void *, void *, s32);
 M2C_UNK func_020085a0(void *, void *);
 u8 *p;
 s32 b[7];
 s32 q;
 s32 res;
 p = func_0205be04(arg1, 0);
 if (p[4] != ((u8 *) arg0)[12] || p[5] != ((u8 *) arg0)[13]) goto no1;
 if (!arg2) goto yes;
 func_020f27f4(&b[4], func_0205bdcc(arg1, 0));
 fx_add_q12(&b[1], &b[5], 12);
 fx_add_q12(&b[0], &b[6], 8);
 func_020085a0(&b[2], &b[4]);
 if (((u8 *) &b[3])[0] != ((u8 *) arg0)[12] || ((u8 *) &b[3])[1] != ((u8 *) arg0)[13]) goto no2;
 q = (b[5] >> 12) % 24;
 if (q < 6) return 0;
 if (q >= 18) return 0;
 q = (b[6] >> 12) % 16;
 if (q < 6) return 0;
 res = 0;
 if (q < 10) res = 1;
 return res;
 no2: return 0;
 yes: return 1;
 no1: return 0;
}

/* Advances a simulation seeker one step toward its target cell: verifies the seeker
 * still occupies a valid cell, snaps to the target when within range, and emits the
 * arrival/blocked/turn effects through the shared seeker effect table. Returns a
 * status code (0 moving, 1 blocked, 2 turned, 3 done). Both seeker slot_02 handlers,
 * sim_align_to_tile_seeker_slot_02 and sim_direct_vector_seeker_slot_02, run this
 * same body, differing only in the checkCell/checkCollision flag arguments. */
M2C_UNK sim_seeker_step(u8 *seeker, void *actor, M2C_UNK checkCell, s32 checkCollision) {
    extern M2C_UNK data_02148fac;
    s32 status = 0, dx, dy;
    u8 targetWorld[12], desiredWorld[12], targetCell[12], forwardOffset[12], stepWorld[12], stepCell[8];
    s32 offX, offY, newY, newX;
    void *actorCell;
    if (func_020559ec(seeker, actor, checkCell, checkCollision) == 0) {
        board_pos_to_fx(targetCell, seeker + 8);
        vec2_sub(targetWorld, targetCell, get_unit_world_pos(actor, 0));
        if (seeker[24])
            sim_direct_vector_seeker_update(seeker, actor, targetWorld);
        if ((u32)((*(s32 *)(seeker + 32) >> 12) * (*(s32 *)(seeker + 32) >> 12) + (*(s32 *)(seeker + 36) >> 12) * (*(s32 *)(seeker + 36) >> 12)) >=
            (u32)((*(s32 *)(targetWorld + 4) >> 12) * (*(s32 *)(targetWorld + 4) >> 12) + (*(s32 *)(targetWorld + 8) >> 12) * (*(s32 *)(targetWorld + 8) >> 12))) {
            newX = *(s32 *)(targetWorld + 4);
            fx_copy((s32 *)(seeker + 32), &newX);
            newY = *(s32 *)(targetWorld + 8);
            fx_copy((s32 *)(seeker + 36), &newY);
            status = 3;
        }
        vec2_add(desiredWorld, get_unit_world_pos(actor, 0), seeker + 28);
        actorCell = get_unit_board_pos(actor, 0);
        offX = -49152;
        offY = -32768;
        vector2f_init_xy(forwardOffset, &offX, &offY);
        vec2_sub(stepWorld, desiredWorld, forwardOffset);
        world_fx_to_byte_board_pos(stepCell, stepWorld);
        if (stepCell[4] == *((u8 *)actorCell + 4) && stepCell[5] == *((u8 *)actorCell + 5)) {
            sim_entity_set_position_fx(actor, desiredWorld, &data_02148fac, 91, 0);
        } else {
            if (seeker[40] == 0)
                checkCollision = 0;
            if (checkCollision == 0 || sim_entity_try_place(actor, stepCell, 0, 0) != 0) {
                sim_entity_set_position_fx(actor, desiredWorld, &data_02148fac, 110, 0);
                if (checkCollision != 0 && status == 0)
                    status = 1;
            } else {
                actorCell = get_unit_board_pos(actor, 0);
                dx = (s8)(((u8 *)actorCell)[4] - seeker[12]);
                actorCell = get_unit_board_pos(actor, 0);
                dy = (s8)(((u8 *)actorCell)[5] - seeker[13]);
                if ((dx == 1 || dx == -1) && (dy == 1 || dy == -1)) {
                    if (sim_entity_try_place(actor, seeker + 8, 0, 0) != 0) {
                        sim_entity_set_position_fx(actor, desiredWorld, &data_02148fac, 144, 0);
                        goto done;
                    } else {
                        status = 2;
                        seeker[20] = stepCell[4];
                        seeker[21] = stepCell[5];
                        goto done;
                    }
                }
                status = 2;
                seeker[20] = stepCell[4];
                seeker[21] = stepCell[5];
            }
        }
    } else
        status = 3;
done:
    return status;
}
