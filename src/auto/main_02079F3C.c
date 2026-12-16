/* 26 functions from 0x02079F3C to 0x0207AD74 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
class Object0207ab70 {
public:
    virtual void method0();
    virtual void method1();
    virtual void method2();
};
class Class02016a00 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
};
#pragma cplusplus off

static inline s32 func_0207a470_isDifferent(void *a, void *b) {
    s32 same_unit_ref(void *, void *);
    return !same_unit_ref(a, b);
}

void damage_spell_target_clear_variant(M2C_UNK);
void spell_mark_finished(void *);
extern s32 data_02155168;
M2C_UNK sim_projectile_spell_base_destroy(void *);
M2C_UNK fx_div(M2C_UNK *, s32 *, s32 *);
extern M2C_UNK g_sim_projectile_spell_thunder_hammer_vtable;
extern void *g_spell_source_tracker;
extern unsigned char thunder_hammer_action_args[];
/* Spawns one arc segment of a lightning-bolt spell: creates the segment effect
 * from the factory kind on the bolt at its origin tile, looks it up by the id
 * left in r0 by the spawn call, copies the segment's board position and attaches
 * a bolt sprite aimed at that cell in the given direction.
 * NOTE (same execution): no byte-identical twin; the spawn-then-lookup-by-r0
 * idiom is shared with lightning_bolt_effect_slot_04 and func_0207a594. */
void lightning_bolt_spawn_arc_segment(void *bolt, void *arcPos, s32 dir) {
    s32 effect_find_by_id(void); /* unprototyped id: the spawn leaves it in r0 */
    void spawn_effect_at_pos(s32, void *, s32 *);
    void lightning_bolt_effect_spawn_sprite(s32, void *, s32);
    void copy_byte_board_pos(void *, void *);
    s32 spawnParam;
    u8 segmentPos[8];
    s32 segmentEffect;

    spawnParam = 0;
    spawn_effect_at_pos(*(s32 *)((char *)bolt + BOLT_ARC_FX_KIND), (char *)bolt + BOLT_ARC_ORIGIN_POS, &spawnParam);
    segmentEffect = effect_find_by_id();
    if (segmentEffect == 0) {
        return;
    }
    copy_byte_board_pos(segmentPos, arcPos);
    lightning_bolt_effect_spawn_sprite(segmentEffect, segmentPos, dir);
}

/* Initialises a thunder-hammer projectile spell object on the shared projectile
 * base: install its vtable, cache the current team ref as the query ref, start the
 * state machine at 0, seed the impact fx position from g_fx_origin_pos, set the
 * follow-up countdown and lifetime, and store the effect-factory kind.
 * NOTE (same execution): the fireball initializer func_02079020 runs the same
 * base-init / vtable-install / field-seed skeleton with its own kind and vtable. */
void *sim_projectile_spell_thunder_hammer_init(void *spell, void *sourceRef, void *targetPos, s32 spellDef, s32 fxKind) {
    void sim_projectile_spell_base_init(void *, void *, s32, void *, s32);
    u8 *get_current_ref(void);
    void fx_pos_init_from_entity(void *, void *);
    extern M2C_UNK g_sim_projectile_spell_thunder_hammer_vtable;
    extern M2C_UNK g_fx_origin_pos;
    struct P {
        u8 a;
        u8 b;
    };
    u8 *currentRef;

    sim_projectile_spell_base_init(spell, sourceRef, THUNDER_HAMMER_SPELL_KIND, targetPos, spellDef);
    *(void **)spell = &g_sim_projectile_spell_thunder_hammer_vtable;
    currentRef = get_current_ref();
    *(struct P *)((u8 *)spell + PROJ_SPELL_QUERY_REF) = *(struct P *)currentRef;
    *(s32 *)((char *)spell + PROJ_SPELL_STATE) = 0;
    fx_pos_init_from_entity((char *)spell + THUNDER_HAMMER_FX_POS, &g_fx_origin_pos);
    *(s32 *)((char *)spell + THUNDER_HAMMER_FOLLOWUP_COUNT) = 5;
    *(s32 *)((char *)spell + THUNDER_HAMMER_FX_KIND) = fxKind;
    *(s32 *)((char *)spell + THUNDER_HAMMER_LIFETIME) = 30;
    return spell;
}

/* Destroys a thunder-hammer projectile spell (vtable slot 00): reinstalls the
 * thunder-hammer vtable, clears the damage-target variant and tears down the
 * shared projectile base, returning the same spell pointer.
 * NOTE (same execution): this is the thunder-hammer twin of
 * sim_projectile_spell_fire_ball_slot_00 without its follow-up effect teardown,
 * and shares the clear-variant / base-destroy tail with every projectile-spell
 * slot_00 destructor; the sibling slot_01 repeats it with a trailing effect_free. */
void *sim_projectile_spell_thunder_hammer_slot_00(void *spell) {
    *(void **)spell = &g_sim_projectile_spell_thunder_hammer_vtable;
    damage_spell_target_clear_variant((M2C_UNK)spell);
    sim_projectile_spell_base_destroy(spell);
    return spell;
}

/* Destroys a thunder-hammer projectile spell: reinstalls the thunder-hammer
 * vtable, clears the damage-target variant, destroys the shared projectile base
 * and frees the effect block, returning the same spell pointer.
 * NOTE (same execution): this is the thunder-hammer twin of
 * sim_projectile_spell_fire_ball_slot_01 (main_02078F70.c) and shares the
 * clear-variant / base-destroy / effect-free tail with every projectile-spell
 * slot_01 destructor; the sibling slot_00 is identical minus effect_free. */
void *sim_projectile_spell_thunder_hammer_slot_01(void *spell) {
    M2C_UNK effect_free(M2C_UNK **);
    *(void **)spell = &g_sim_projectile_spell_thunder_hammer_vtable;
    damage_spell_target_clear_variant((M2C_UNK)spell);
    sim_projectile_spell_base_destroy(spell);
    effect_free((M2C_UNK **)spell);
    return spell;
}

/* Slot 04 (frozen predicate) of the thunder-hammer projectile spell: report 1 when
 * the shared spell substate is SPELL_SUBSTATE_FROZEN (a held/idle spell that must not
 * count down), else 0. NOTE (same execution): byte-identical to
 * sim_tracking_spell_is_frozen, sim_teleport_spell_slot_04 and
 * sim_projectile_spell_lightning_bolt_slot_04, which run the same substate test. */
s32 sim_projectile_spell_thunder_hammer_slot_04(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == SPELL_SUBSTATE_FROZEN) {
        return 1;
    }
    return 0;
}

void sim_spell_base_slot_05(void);
/* Vtable slot 05 of the thunder-hammer projectile spell: no per-spell work;
 * forward to the shared spell-base slot_05 hook, which is empty
 * (sim_spell_base_slot_05's body is a no-op), so a call has no effect.
 * NOTE (same execution): no byte-identical twin; shares the no-op
 * forward-to-empty-base execution with the slot_05 siblings
 * sim_projectile_spell_fire_ball_slot_05, sim_projectile_spell_slot_05,
 * sim_e_attack_spell_slot_05, sim_forrest_spell_slot_05 and
 * sim_teleport_spell_slot_05, and is itself a no-op like sim_spell_base_slot_05. */
void sim_projectile_spell_thunder_hammer_slot_05(void) {
    sim_spell_base_slot_05();
}

/* Ticks the thunder-hammer projectile spell's state machine: resolve a target unit from the
 * board query and apply the hit effect at the clamped target point (state 0), wait (1), decay a
 * countdown and spawn a follow-up effect (3), count down a timer (2), then clean up the target
 * effect and expire (4). The base spell slot is ticked afterwards. NOTE (same execution): this
 * mirrors sim_projectile_spell_fire_ball_slot_03 (main_02078F70) with the thunder-hammer effect
 * table and clamp_thunder_hammer_target_pos in place of the fireball's target-point helper. */
void sim_projectile_spell_thunder_hammer_slot_03(void *spell) {
    void *catalog_object_resolve(s32);
    void resolve_spell_source_ref(void *, void *, void *, void *);
    u8 *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos_flag1(void *);
    void *get_entity_at_queried_pos(void *);
    void *get_unit_world_pos(void *, s32);
    void sim_entity_set_position_fx(void *, void *, void *, s32, s32);
    void sim_unit_update_hint(void *);
    void clamp_thunder_hammer_target_pos(void *, void *);
    void *sim_projectile_spell_entity_command_create(void *, void *, void *);
    void sim_entity_set_queued_action(void *, void *, void *, s32);
    void thunder_hammer_spawn_hit_effects(void *, void *);
    void func_0207a594(void *, s32);
    void *get_hud_context(void);
    void Hud_SetIconById(void *, Vec2b, s32, s32);
    void *sim_mark_for_destruction_entity_command_create(void);
    s32 effect_find_by_id();
    void sim_spell_base_slot_03(void *);

    u8 target_pos[8];
    u8 source_ref[4];
    s32 result;
    void *ref_obj;
    u8 ch;
    s32 count;

    switch (M2C_FIELD(spell, s32 *, 84)) {
    case 0:
        ref_obj = g_spell_source_tracker;
        resolve_spell_source_ref(source_ref, ref_obj, catalog_object_resolve(202), (u8 *)spell + 24);
        M2C_FIELD(spell, u8 *, 80) = source_ref[0];
        M2C_FIELD(spell, u8 *, 81) = source_ref[1];
        result = same_unit_ref((u8 *)spell + 80, get_current_ref());
        if (result == 0 && (result = (s32)get_entity_at_query_pos_flag1((u8 *)spell + 80)) != 0) {
            sim_entity_set_position_fx((void *)result, get_unit_world_pos(get_entity_at_queried_pos((u8 *)spell + 24), 0), thunder_hammer_action_args, 120, 0);
            sim_unit_update_hint((u8 *)result + 4);
            clamp_thunder_hammer_target_pos(target_pos, spell);
            sim_entity_set_queued_action((void *)result, sim_projectile_spell_entity_command_create((void *)result, (u8 *)spell + 4, target_pos), thunder_hammer_action_args, 133);
            thunder_hammer_spawn_hit_effects(spell, (void *)result);
            M2C_FIELD(spell, s32 *, 84) = 1;
        }
        break;
    case 1:
        break;
    case 3:
        count = M2C_FIELD(spell, s32 *, 104);
        M2C_FIELD(spell, s32 *, 104) = count - 1;
        if (count <= 0) {
            func_0207a594(spell, 6);
            ch = *(u8 *)M2C_FIELD(spell, void **, 12);
            result = (s32)get_hud_context();
            Hud_SetIconById((void *)result, *(Vec2b *)((u8 *)spell + 24), ch, 0);
            M2C_FIELD(spell, s32 *, 84) = 2;
        }
        break;
    case 2:
        if (--M2C_FIELD(spell, s32 *, 116) == 0) {
            M2C_FIELD(spell, s32 *, 84) = 4;
        }
        break;
    case 4:
        result = (s32)get_entity_at_query_pos_flag1((u8 *)spell + 80);
        if (result) {
            sim_entity_set_queued_action((void *)result, sim_mark_for_destruction_entity_command_create(), thunder_hammer_action_args, 187);
        }
        result = effect_find_by_id(M2C_FIELD(spell, void **, 108));
        if (result) {
            (*(void (**)(void *))(*(void **)result + 36))((void *)result);
        }
        M2C_FIELD(spell, s32 *, 20) = 2;
        M2C_FIELD(spell, s32 *, 84) = 5;
        break;
    }
    sim_spell_base_slot_03(spell);
}

/* Steps the thunder-hammer target toward the caster by the unit's range and
 * clamps the resulting board position to the field rectangle. NOTE (same
 * execution): the fixed-point vector math and final clamp mirror
 * compute_projectile_target_point (main_02078F70). */
void clamp_thunder_hammer_target_pos(void *out_pos, void *spell) {
    void copy_spell_target_pos(void *);
    s32 get_entity_at_query_pos(void *);
    void *get_unit_stats_entry(s32);
    void *get_unit_board_pos(void *, s32);
    void copy_byte_board_pos(void *, void *);
    s32 get_unit_range(void *);
    s32 abs_i32(s32);
    void vector2f_init_xy(void *, void *, void *);
    void fx_vec_init(void *);
    M2C_UNK fx_div(M2C_UNK *, s32 *, s32 *);
    void vec2_sub(void *, void *, void *);
    void vec2_scale(void *, void *, void *);
    void vec2_add(void *, void *, void *);
    void fx_copy(void *, void *);
    void vector2u8_init(void *);
    extern u8 *gp_field_state;
    union U {
        u8 b[132];
        struct {
            volatile s32 t0, t1;
        } out;
    } work;
    u8 *ptr;
    u32 max_dist, dist;
    s32 dx, dy;
    void *stats;
    s32 x, y;
    u8 min_x;

    copy_spell_target_pos(out_pos);
    ptr = (u8 *)get_entity_at_query_pos((u8 *)spell + SPELL_TARGET_REF);
    if (!ptr)
        return;
    stats = get_unit_stats_entry(16);
    copy_byte_board_pos(work.b + 52, get_unit_board_pos(ptr, 1));
    max_dist = get_unit_range(stats);
    dx = abs_i32((s32)((u8 *)out_pos)[4] - work.b[56]);
    dy = abs_i32((s32)((u8 *)out_pos)[5] - work.b[57]);
    dist = (dx + dy) & 65535;
    if (max_dist >= dist)
        return;
    *(s32 *)(work.b + 28) = ((u8 *)out_pos)[4] << 12;
    *(s32 *)(work.b + 24) = ((u8 *)out_pos)[5] << 12;
    vector2f_init_xy(work.b + 120, work.b + 28, work.b + 24);
    *(s32 *)(work.b + 20) = work.b[56] << 12;
    *(s32 *)(work.b + 16) = work.b[57] << 12;
    vector2f_init_xy(work.b + 108, work.b + 20, work.b + 16);
    fx_vec_init(work.b + 96);
    *(s32 *)(work.b + 12) = max_dist << 12;
    *(s32 *)(work.b + 8) = dist << 12;
    fx_div((M2C_UNK *)(work.b + 48), (s32 *)(work.b + 12), (s32 *)(work.b + 8));
    vec2_sub(work.b + 84, work.b + 120, work.b + 108);
    vec2_scale(work.b + 72, work.b + 84, work.b + 48);
    vec2_add(work.b + 60, work.b + 108, work.b + 72);
    work.out.t0 = *(s32 *)(work.b + 64);
    fx_copy(work.b + 100, (void *)&work.out.t0);
    work.out.t1 = *(s32 *)(work.b + 68);
    fx_copy(work.b + 104, (void *)&work.out.t1);
    x = *(s32 *)(work.b + 100) >> 12;
    y = *(s32 *)(work.b + 104) >> 12;
    ((u8 *)out_pos)[4] = x;
    ((u8 *)out_pos)[5] = y;
    vector2u8_init(work.b + 40);
    vector2u8_init(work.b + 32);
    ptr = gp_field_state;
    min_x = ptr[FIELD_CURSOR_MIN_X];
    work.b[44] = min_x;
    work.b[45] = ptr[FIELD_CURSOR_MIN_Y];
    work.b[36] = ptr[FIELD_CURSOR_MAX_X];
    work.b[37] = ptr[FIELD_CURSOR_MAX_Y];
    if (((u8 *)out_pos)[4] < min_x)
        ((u8 *)out_pos)[4] = min_x;
    if (((u8 *)out_pos)[4] > work.b[36])
        ((u8 *)out_pos)[4] = work.b[36];
    if (((u8 *)out_pos)[5] < work.b[45])
        ((u8 *)out_pos)[5] = work.b[45];
    if (((u8 *)out_pos)[5] > work.b[37])
        ((u8 *)out_pos)[5] = work.b[37];
}

/* Projectile-spell slot 06: while the spell is tracking (state 1), reject a
 * caller-supplied unit ref that is not the spell's current query target, or that
 * belongs to the same/friendly side (state 4). Otherwise register the query ref
 * in the shared target pool, copy the returned two-byte ref into the spell and
 * apply the hit effect, then enter the follow-up state (3).
 * NOTE (same execution): this is the thunder-hammer twin of
 * sim_projectile_spell_fire_ball_slot_06 (main_02078F70.c) - the validation and
 * registration flow is identical; only the stats id, hit-effect helper and final
 * state differ. */
void sim_projectile_spell_thunder_hammer_slot_06(void *spell, void *unitRef) {
    u8 *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_selected_unit(void *);
    void *get_other_team_state(void *);
    void *get_selected_unit_resource(void *);
    s32 team_state_contains_kind(void *, void *);
    void *get_unit_stats_entry(s32);
    void spell_target_register(void *, s32, void *, void *);
    void spell_target_apply_hit(void *);
    extern s32 g_spell_target_pool;
    u8 pickedRef[2];
    void *selectedUnit;
    void *teamState;
    if (M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) != 1)
        return;
    if (func_0207a470_isDifferent(unitRef, get_current_ref())) {
        selectedUnit = get_selected_unit(unitRef);
        if (!selectedUnit) {
            M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 4;
            return;
        }
        teamState = get_other_team_state((u8 *)selectedUnit + SIM_ENT_TEAM_REF);
        if (!teamState) {
            M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 4;
            return;
        }
        if (!get_selected_unit((u8 *)spell + SPELL_TARGET_REF)) {
            M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 4;
            return;
        }
        if (teamState == get_other_team_state(get_selected_unit_resource((u8 *)spell + SPELL_TARGET_REF)) || team_state_contains_kind(teamState, get_selected_unit_resource(unitRef))) {
            M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 4;
            return;
        }
    }
    spell_target_register(pickedRef, g_spell_target_pool, (u8 *)spell + PROJ_SPELL_QUERY_REF, get_unit_stats_entry(16));
    M2C_FIELD(spell, u8 *, PROJ_SPELL_PICKED_ID) = pickedRef[0];
    M2C_FIELD(spell, u8 *, PROJ_SPELL_PICKED_TEAM) = pickedRef[1];
    spell_target_apply_hit(spell);
    M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 3;
}

/* NOTE: same execution as the target: the retained best attempt differs only in
   MWCC's register allocation/scheduling of the store of arg0+100 to frame+8
   before the second fx_accumulate call. */
void func_0207a594(void *arg0, s32 count) {
    u8 frame[172];
    s32 i;
    s32 p;
    void *sp8p;
    struct SrcFields {
        s32 f60;
        s32 f64;
    };
    struct SrcFields *src = (struct SrcFields *)((u8 *)arg0 + 96);

    *(s32 *)(frame + 84) = 0;
    *(s32 *)(frame + 56) = 0x168000;
    fx_div_by_whole(frame + 80, frame + 56, count);
    p = get_unit_stats_entry(16);
    i = 0;
    *(s32 *)(frame + 76) = ((u8 *)p)[7] << 12;
    if (count <= 0) {
        return;
    }
    do {
        *(s32 *)(frame + 52) = *(s32 *)(frame + 84);
        fx_cos(frame + 72, frame + 52);
        *(s32 *)(frame + 48) = *(s32 *)(frame + 84);
        fx_sin(frame + 68, frame + 48);
        vector2f_init_xy(frame + 136, frame + 72, frame + 68);
        *(s32 *)(frame + 44) = 40960;
        vec2_scale(frame + 160, frame + 136, frame + 44);
        fx_vec_init(frame + 148);
        vector2u8_init(frame + 60);
        vector2f_init_xy(frame + 124, frame + 72, frame + 68);
        vec2_scale(frame + 112, frame + 124, frame + 76);
        *(s32 *)(frame + 24) = *(s32 *)(frame + 116);
        fx_copy(frame + 152, frame + 24);
        *(s32 *)(frame + 28) = *(s32 *)(frame + 120);
        fx_copy(frame + 156, frame + 28);
        fx_vec_apply_board_aspect(frame + 100, frame + 148);
        *(s32 *)(frame + 16) = *(s32 *)(frame + 104);
        fx_copy(frame + 152, frame + 16);
        *(s32 *)(frame + 20) = *(s32 *)(frame + 108);
        fx_copy(frame + 156, frame + 20);
        *(s32 *)(frame + 0) = src->f60;
        fx_accumulate(frame + 4, frame + 152, frame + 0);
        sp8p = frame + 8;
        *(s32 *)sp8p = src->f64;
        fx_accumulate(frame + 12, frame + 156, sp8p);
        vec2_add(frame + 88, (u8 *)arg0 + 92, frame + 160);
        *(s32 *)(frame + 40) = 0;
        effect_create_from_factory_at_pos(*(s32 *)((u8 *)arg0 + 112), frame + 88, frame + 40);
        p = effect_find_by_id();
        if (p != 0) {
            thunder_hammer_spawn_sprite(p, frame + 148);
        }
        *(s32 *)(frame + 36) = *(s32 *)(frame + 80);
        fx_accumulate(frame + 32, frame + 84, frame + 36);
        i++;
    } while (i < count);
}

#pragma cplusplus on
/* Creates the thunder-hammer impact effects: spawn the factory effect on the
 * queried target (with a sprite at the origin) and cache its id on that target,
 * then create a follow-up effect on the spell and trigger it via its vtable.
 * NOTE (same execution): this is the thunder-hammer twin of fire_ball_spawn_hit_effects (the
 * fireball impact-effect helper), which does the same effect creation and
 * vtable+32 trigger; only the extra sprite spawn differs. */
extern "C" void thunder_hammer_spawn_hit_effects(void *spell, void *target) {
    s32 effect_create_from_factory(...);
    s32 effect_create(...);
    u8 originPos[12];
    s32 factoryParam, originX, originY;
    s32 hitEffectId;
    void *hitEffect;
    Class02016a00 *followUpEffect;

    factoryParam = 0;
    hitEffectId = effect_create_from_factory(*(s32 *)((char *)spell + THUNDER_HAMMER_FX_KIND), (char *)spell + PROJ_SPELL_QUERY_REF, &factoryParam);
    if (hitEffectId != -1) {
        hitEffect = (void *)effect_find_by_id(hitEffectId);
        if (hitEffect != NULL) {
            originX = 0;
            originY = 0;
            vector2f_init_xy((void *)originPos, (void *)&originX, (void *)&originY);
            thunder_hammer_spawn_sprite(hitEffect, (void *)originPos);
        }
        *(s32 *)((char *)target + SIM_ENT_MARKER_EFFECT_ID) = hitEffectId;
    }
    *(s32 *)((char *)spell + THUNDER_HAMMER_FX_ID) = effect_create(12, (char *)spell + SPELL_TARGET_REF);
    followUpEffect = (Class02016a00 *)effect_find_by_id(*(s32 *)((char *)spell + THUNDER_HAMMER_FX_ID));
    if (followUpEffect == NULL)
        return;
    followUpEffect->m8();
}
#pragma cplusplus off
/* Apply a thunder-hammer's impact to the unit found on the spell's query tile:
 * queue the hit action on it, destroy its old target-marker effect, then copy its
 * world position into the spell's impact point. NOTE (same execution): this is
 * the thunder-hammer twin of fire_ball_apply_hit (main_020796B8), which runs the
 * identical call/branch sequence with a different action id and impact offsets. */
void spell_target_apply_hit(void *spell) {
    s32 effect_find_by_id();
    s32 posY;
    s32 posX;
    void *unit;
    void *fx;

    unit = get_entity_at_query_pos_flag1((u8 *)spell + PROJ_SPELL_QUERY_REF);
    if (!unit)
        return;
    sim_entity_set_queued_action(unit, (void *)sim_create_entity_action(), thunder_hammer_action_args, THUNDER_HAMMER_HIT_ACTION_ID);
    fx = (void *)effect_find_by_id(*(s32 *)((u8 *)unit + SIM_ENT_TARGET_EFFECT));
    if (fx)
        (*(void (**)(void *))(*(void **)fx + EFFECT_VTABLE_DESTROY))(fx);
    unit = get_unit_world_pos(unit, 0);
    posX = *(s32 *)((u8 *)unit + 4);
    fx_copy((u8 *)spell + THUNDER_HAMMER_IMPACT_POS_X, &posX);
    posY = *(s32 *)((u8 *)unit + 8);
    fx_copy((u8 *)spell + THUNDER_HAMMER_IMPACT_POS_Y, &posY);
}

/* Initialises the shared spell-effect base object: installs the base vtable, copies the
 * source and target tile pairs, stores the spell kind/definition and config values,
 * seeds an empty action descriptor and the caster ref, zeroes the visual position
 * accumulator/rate, and embeds an empty target-ref vector. NOTE (same execution):
 * the common base constructor used by every sim_*_spell effect factory; sibling
 * factories run this identical store skeleton with only the vtable, ids and values
 * changed. */
void *spell_effect_base_init(void *self, Vec2b *source_ref, s32 kind, Vec2b *target_pos, s32 spell_def, s32 flags, s32 substate) {
    u8 *get_current_ref(void);
    void pair_vec_init(void *, s8);
    void copy_byte_board_pos(void *, void *);
    extern M2C_UNK sim_spell_base_vtable;
    extern M2C_UNK empty_action_desc;
    u8 *temp_r0;

    *(void **)self = &sim_spell_base_vtable;
    *(Vec2b *)((u8 *)self + SPELL_BASE_QUERY_TILE) = *source_ref;
    *(s32 *)((u8 *)self + SPELL_BASE_KIND) = kind;
    *(s32 *)((u8 *)self + SPELL_BASE_DEF) = spell_def;
    *(u8 *)((u8 *)self + SPELL_FINISHED_FLAG) = 0;
    *(s32 *)((u8 *)self + SPELL_SUBSTATE) = substate;
    *(Vec2b *)((u8 *)self + SPELL_TARGET_POS) = *target_pos;
    *(s32 *)((u8 *)self + DMG_SPELL_TARGET_MODE) = 0;
    *(s32 *)((u8 *)self + SPELL_BASE_FLAGS) = flags;
    copy_byte_board_pos((u8 *)self + SPELL_BASE_ACTION_DESC, &empty_action_desc);
    temp_r0 = get_current_ref();
    *(Vec2b *)((u8 *)self + SPELL_BASE_SOURCE_TILE) = *(Vec2b *)temp_r0;
    *(s32 *)((u8 *)self + SPELL_POS_ACCUM) = 0;
    *(s32 *)((u8 *)self + SPELL_POS_RATE) = 0;
    pair_vec_init((u8 *)self + SPELL_TARGET_PAIR_VEC, 1);
    return self;
}

M2C_UNK **sim_spell_base_slot_00(M2C_UNK **spell) {
    M2C_UNK pool_release_ref(s32, void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK sim_spell_base_vtable;
    extern s32 g_spell_target_pool;
    /* Base spell destructor (vtable slot 0): reinstall the base vtable, hand this spell's
     * query-tile ref back to the global target pool, tear down its embedded target-ref
     * pair_vec, and return the object. NOTE (same execution): this is a byte-identical twin
     * of sim_spell_base_release; sim_spell_base_slot_01 runs the same prefix plus effect_free. */
    *spell = &sim_spell_base_vtable;
    pool_release_ref(g_spell_target_pool, (void *)((s8 *)spell + SPELL_BASE_QUERY_TILE));
    array_entity_ref_slot_00((void *)((s8 *)spell + SPELL_TARGET_PAIR_VEC));
    return spell;
}

M2C_UNK **sim_spell_base_slot_01(M2C_UNK **spell) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK pool_release_ref(s32, void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK sim_spell_base_vtable;
    extern s32 g_spell_target_pool;
    /* Vtable slot 1 of the base spell: reinstall the base vtable, hand this spell's query ref
       back to the global target pool, tear down the embedded target-ref pair_vec, then free the
       effect. NOTE (same execution): sim_spell_base_slot_00 and sim_spell_base_release run the
       same prefix without effect_free; sim_magic_influence_base_slot_01 shares the skeleton with
       a different vtable and ref-list teardown. */
    *spell = &sim_spell_base_vtable;
    pool_release_ref(g_spell_target_pool, (void *)((s8 *)spell + SPELL_BASE_QUERY_TILE));
    array_entity_ref_slot_00((void *)((s8 *)spell + SPELL_TARGET_PAIR_VEC));
    effect_free(spell);
    return spell;
}

M2C_UNK **sim_spell_base_release(M2C_UNK **spell) {
    M2C_UNK pool_release_ref(s32, void *);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK sim_spell_base_vtable;
    extern s32 g_spell_target_pool;
    /* Base spell destructor: reinstall the base vtable, hand this spell's query-tile
     * ref back to the global target pool, tear down its embedded target-ref list,
     * and return the object. NOTE (same execution): this is a byte-identical twin of
     * sim_spell_base_slot_00; sim_spell_base_slot_01 runs the same prefix plus effect_free. */
    *spell = &sim_spell_base_vtable;
    pool_release_ref(g_spell_target_pool, (void *)((s8 *)spell + SPELL_BASE_QUERY_TILE));
    array_entity_ref_slot_00((void *)((s8 *)spell + SPELL_TARGET_PAIR_VEC));
    return spell;
}

/* Shared per-frame tail of every spell: advance the visual position accumulator and
 * register this spell's query tile in the global list, invalidate the shared substate
 * when the queried tile no longer holds a selectable unit, then either mark the spell
 * finished (substate 0) or count the substate down one tick (-1 freezes it).
 * NOTE (same execution): this is the common tail called by all sim_*_spell_slot_03
 * routines, not a byte-identical twin of any of them. */
void sim_spell_base_slot_03(void *spell) {
    s32 stepCopy;
    M2C_UNK accumOut;
    s32 value;
    void *queriedEntity;
    void *entityResource;

    value = *(s32 *)((u8 *)spell + SPELL_POS_RATE);
    if (value) {
        stepCopy = value;
        fx_accumulate(&accumOut, (u8 *)spell + SPELL_POS_ACCUM, &stepCopy);
        spell_query_pos_register(g_spell_query_pos_list, (u8 *)spell + SPELL_BASE_QUERY_TILE);
    }
    queriedEntity = get_entity_at_query_pos((u8 *)spell + SPELL_TARGET_POS);
    if (!queriedEntity)
        *(s32 *)((u8 *)spell + SPELL_SUBSTATE) = 0;
    else {
        entityResource = *(void **)((u8 *)queriedEntity + 224);
        entityResource = *(void **)((u8 *)entityResource + 4);
        if (*(u8 *)((u8 *)entityResource + 8) == 0 && get_selectable_unit_at_queried_pos((u8 *)spell + SPELL_TARGET_POS) == 0)
            *(s32 *)((u8 *)spell + SPELL_SUBSTATE) = 0;
    }
    value = *(s32 *)((u8 *)spell + SPELL_SUBSTATE);
    if (value == 0) {
        spell_mark_finished(spell);
        return;
    }
    if (value != -1)
        *(s32 *)((u8 *)spell + SPELL_SUBSTATE) = value - 1;
}

/* Spell base vtable slot 05: an intentional no-op (a bare `bx lr` body); spells
 * only override the hooks they need.
 * SAME EXECUTION (byte-identical): the slot_05 sibling that forwards here,
 * sim_projectile_spell_thunder_hammer_slot_05, has no effect either. */
void sim_spell_base_slot_05(void) {
}

void spell_mark_finished(void *spell) {
    /* Raise the spell effect's finished flag at SPELL_FINISHED_FLAG (+16) so the
     * frame-update walk releases it. NOTE (same execution): no byte-identical twin;
     * spell_effect_base_init clears this same byte, and a separate pending flag at
     * the same offset is set by the MODS archive stream read. */
    M2C_FIELD(spell, s8 *, SPELL_FINISHED_FLAG) = 1;
}

s32 entity_has_visual_effect(void *unused, s32 entity, s32 kind) {
    s32 entity_get_effect_list();
    s32 effect_find_by_id(s32);
    s32 effectIds;
    s32 found;
    s32 index;
    s32 effect;

    /* Returns 1 when the entity's visual-effect-id list already holds an effect
     * of `kind`, 0 otherwise. The first argument is unused by the original.
     * NOTE (same execution): the effect-kind search loop is shared with
     * sim_unit_ensure_visual_effect and sim_unit_remove_visual_effect, but they
     * create or destroy the effect, so there is no byte-identical whole-function
     * twin. */
    effectIds = entity_get_effect_list(entity);
    found = 0;
    if (effectIds == 0)
        goto done;
    index = 0;
    if (M2C_FIELD((void *)effectIds, s32 *, EFFECT_ID_LIST_COUNT) <= 0)
        goto done;
    do {
        effect = effect_find_by_id(((s32 *)M2C_FIELD((void *)effectIds, void **, EFFECT_ID_LIST_ITEMS))[index]);
        if (effect != 0 && kind == M2C_FIELD((void *)effect, s32 *, FX_OBJ_KIND)) {
            found = 1;
            goto done;
        }
        index++;
    } while (index < M2C_FIELD((void *)effectIds, s32 *, EFFECT_ID_LIST_COUNT));
done:
    return found;
}

/* Sets the target-selection mode on a damage-spell target effect. Mode 0 clears
 * the effect's tracked unit refs; switching away from an existing non-zero mode
 * also clears them before the new mode is stored in DMG_SPELL_TARGET_MODE.
 * NOTE (same execution): no byte-identical twin; damage_spell_target_clear_variant
 * reaches the mode-0 path through this function, and timer_base_release shares the
 * clear-then-store skeleton without matching byte for byte. */
M2C_UNK damage_spell_target_set_variant(M2C_UNK target, M2C_UNK mode) {
    void spell_target_clear_all_refs(void *);
    if (mode == 0) {
        spell_target_clear_all_refs((void *)target);
    } else if (M2C_FIELD((void *)target, s32 *, DMG_SPELL_TARGET_MODE) != 0) {
        damage_spell_target_set_variant(target, 0);
    }
    M2C_FIELD((void *)target, M2C_UNK *, DMG_SPELL_TARGET_MODE) = mode;
}

void damage_spell_target_clear_variant(M2C_UNK target) {
    M2C_UNK damage_spell_target_set_variant(M2C_UNK, M2C_UNK);

    /* Clear a damage-spell target effect's tracked refs by setting its target-selection
     * mode to 0. NOTE (same execution): this is a plain forward-to-helper thunk, the
     * same instruction shape as array_vector2u8_pop_front, msg_comm_submit_member_scan
     * and file_io_lock_acquire (different callee, so no byte-identical whole-function twin). */
    damage_spell_target_set_variant(target, 0);
}

M2C_UNK spell_target_add_unit_ref(void *, s32);
s32 get_entity_at_query_pos(void *);
#pragma cplusplus on
/* Configure a freshly created damage-spell target effect for a single-unit target:
 * select DMG_TARGET_SINGLE, resolve the unit at the target query tile and register it
 * in the effect's target refs, copy that tile into the effect's query x/y bytes, then
 * call the shared finalise method. NOTE (same execution): damage_spell_target_init_query_pos
 * and damage_spell_target_init_board_pos end with the same finalise call and tile-copy
 * pattern, differing only in mode and tile source. */
extern "C" void damage_spell_target_init_single(void *effect, void *targetQueryPos) {
    s32 unit;
    damage_spell_target_set_variant((M2C_UNK)effect, DMG_TARGET_SINGLE);
    unit = get_entity_at_query_pos(targetQueryPos);
    if (unit != 0) {
        spell_target_add_unit_ref(effect, unit);
        M2C_FIELD(effect, u8 *, DMG_SPELL_TARGET_QUERY_X) = M2C_FIELD(targetQueryPos, u8 *, 0);
        M2C_FIELD(effect, u8 *, DMG_SPELL_TARGET_QUERY_Y) = M2C_FIELD(targetQueryPos, u8 *, 1);
    }
    ((Object0207ab70 *)effect)->method2();
}
#pragma cplusplus on
/* Configure a freshly built damage-spell target effect for a query-position target:
 * switch its source variant to 2, copy the target tile, seed the Q12 visual
 * accumulator and derive its Q12 step from the span up to the 255 "unset" end
 * value divided by the shared substate, then register its query tile for this
 * frame and refresh the visual.
 * NOTE (same execution): damage_spell_target_init_board_pos has the same body with source variant 3 and
 * copies the other half of the position pair; only the constants differ. */
extern "C" void damage_spell_target_init_query_pos(void *effect, void *targetPos, s32 accumStart, s32 accumEnd) {
    s32 deltaQ12;
    s32 divisor;
    M2C_UNK quotient;

    damage_spell_target_set_variant((M2C_UNK)effect, (M2C_UNK)2);
    M2C_FIELD(effect, u8 *, SPELL_BASE_SOURCE_TILE) = (u8)M2C_FIELD(targetPos, u8 *, 0);
    M2C_FIELD(effect, u8 *, SPELL_BASE_SOURCE_TILE + 1) = (u8)M2C_FIELD(targetPos, u8 *, 1);
    M2C_FIELD(effect, s32 *, SPELL_POS_ACCUM) = (s32)(accumStart << 12);
    if (accumEnd == 255) {
        M2C_FIELD(effect, s32 *, SPELL_POS_RATE) = 0;
    } else {
        deltaQ12 = (accumEnd - accumStart) << 12;
        divisor = M2C_FIELD(effect, s32 *, SPELL_SUBSTATE);
        fx_div(&quotient, &deltaQ12, &divisor);
        fx_copy((void *)((u8 *)effect + SPELL_POS_RATE), (void *)&quotient);
    }
    spell_query_pos_register(g_spell_query_pos_list, (u8 *)effect + SPELL_BASE_QUERY_TILE);
    ((Object0207ab70 *)effect)->method2();
}
#pragma cplusplus off
void spell_target_clear_all_refs(void *);
#pragma cplusplus on
/* Configures a freshly created spell effect as a board-position damage target:
 * select query-area mode, copy the tile bytes out of the board-position argument,
 * seed the Q12 values at +48/+52 (skipping the latter when 255 is passed), register
 * the effect's query tile, then call the shared finalise method. NOTE (same
 * execution): the +48/+52 computation, query registration and method2 tail are the
 * same as damage_spell_target_init_query_pos; only the mode and tile source differ. */
extern "C" void damage_spell_target_init_board_pos(void *target, void *boardPos, s32 damageKind, s32 spreadCode) {
    s32 scaledDelta;
    s32 divisor;
    M2C_UNK quotient;

    damage_spell_target_set_variant((M2C_UNK)target, (M2C_UNK)DMG_TARGET_QUERY_AREA);
    M2C_FIELD(target, u8 *, DMG_SPELL_TARGET_BOARD_X) = (u8)M2C_FIELD(boardPos, u8 *, 4);
    M2C_FIELD(target, u8 *, DMG_SPELL_TARGET_BOARD_Y) = (u8)M2C_FIELD(boardPos, u8 *, 5);
    M2C_FIELD(target, s32 *, 48) = (s32)(damageKind << 12);
    if (spreadCode == SPELL_STAT_RANGE_UNSET) {
        M2C_FIELD(target, s32 *, 52) = 0;
    } else {
        scaledDelta = (spreadCode - damageKind) << 12;
        divisor = M2C_FIELD(target, s32 *, SPELL_SUBSTATE);
        fx_div(&quotient, &scaledDelta, &divisor);
        fx_copy((u8 *)target + 52, &quotient);
    }
    spell_query_pos_register(g_spell_query_pos_list, (u8 *)target + SPELL_BASE_QUERY_TILE);
    ((Object0207ab70 *)target)->method2();
}
#pragma cplusplus reset
/* Notify every tracked unit that the spell is releasing it, clear the spell's embedded
 * target pair_vec, then refresh this spell's slot in the global query-position list
 * (the helper uses its second argument to find the slot holding this query tile).
 * NOTE (same execution): no byte-identical twin; spell_target_remove_unit_ref walks the
 * same pair_vec but removes only the one matching unit ref. */
void spell_target_clear_all_refs(void *target) {
    extern s32 data_02155168;
    s32 refIndex = 0;
    s32 byteOffset;
    if (*(s32 *)((u8 *)target + SPELL_TARGET_REF_COUNT) > 0) {
        byteOffset = 0;
        do {
            s32 unit = get_entity_at_query_pos(*(s32 *)((u8 *)target + SPELL_TARGET_REFS) + byteOffset);
            if (unit) {
                spell_target_notify_unit_removed(target, unit);
            }
            refIndex += 1;
            byteOffset += 2;
        } while (refIndex < *(s32 *)((u8 *)target + SPELL_TARGET_REF_COUNT));
    }
    entity_ref_list_clear((u8 *)target + SPELL_TARGET_PAIR_VEC);
    spell_query_pos_update_current(g_spell_query_pos_list, (u8 *)target + SPELL_BASE_QUERY_TILE);
}
extern void *g_spell_source_tracker;
extern unsigned char thunder_hammer_action_args[];
