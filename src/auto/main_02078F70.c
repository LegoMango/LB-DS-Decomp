/* 26 functions from 0x02078F70 to 0x02079F3C (main), found by ds-decomp. */
#include "common.h"

typedef struct P {
    u32 pad;
    u8 x;
    u8 y;
} P;
typedef struct V {
    s32 pad;
    s32 x;
    s32 y;
} V;

M2C_UNK **sim_projectile_spell_slot_00(M2C_UNK **spell) {
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK sim_projectile_spell_vtable;

    /* Projectile-spell vtable slot 00 destructor: reinstall the projectile-spell vtable,
     * clear the spell's target variant and run the shared spell-base release, then return
     * the object. NOTE (same execution): sim_projectile_spell_base_destroy is the same
     * three-step teardown; slot_01 repeats it with a trailing effect_free. */
    *spell = &sim_projectile_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    return spell;
}

/* Base projectile-spell destructor (vtable slot 01): restores the base vtable, clears the
 * target variant and releases the spell base, then frees the spell block.
 * NOTE (same execution): sim_projectile_spell_slot_00 and sim_projectile_spell_base_destroy
 * run the same three-step teardown without the trailing effect_free; every subclass slot_01
 * destructor follows this skeleton with its own vtable and follow-up-effect id. */
M2C_UNK **sim_projectile_spell_slot_01(M2C_UNK **spell) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant(void);
    extern M2C_UNK sim_projectile_spell_vtable;

    *spell = &sim_projectile_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    effect_free(spell);
    return spell;
}

/* Shared base destructor for projectile spells: reinstall the projectile-spell
 * vtable, clear the spell's target variant and run the shared spell-base release,
 * then return the object. NOTE (same execution): sim_projectile_spell_slot_00 is a
 * byte-identical three-step teardown; slot_01 and the fire-ball / lightning-bolt
 * slot_01 destructors run the same steps plus a trailing effect_free. */
M2C_UNK **sim_projectile_spell_base_destroy(M2C_UNK **spell) {
    M2C_UNK sim_spell_base_release(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK sim_projectile_spell_vtable;
    *spell = &sim_projectile_spell_vtable;
    damage_spell_target_clear_variant();
    sim_spell_base_release(spell);
    return spell;
}

/* Projectile-spell vtable slot 04: report 1 while the shared substate is
 * SPELL_SUBSTATE_FROZEN (-1, the spell is held rather than counting down or
 * finishing), else 0. NOTE (same execution): byte-identical to
 * sim_tracking_spell_is_frozen, sim_teleport_spell_is_frozen and
 * sim_projectile_spell_thunder_hammer_slot_04. */
s32 sim_projectile_spell_slot_04(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == SPELL_SUBSTATE_FROZEN) {
        return 1;
    }
    return 0;
}

void sim_spell_base_slot_05(void);
/* Projectile-spell vtable slot 05 (update hook): no per-spell work; forward to
 * the empty shared spell-base slot_05 handler via tail call.
 * NOTE (same execution): byte-identical no-op twin of sim_teleport_spell_slot_05_forward_to_base,
 * sim_e_attack_spell_slot_05, sim_forrest_spell_slot_05,
 * sim_projectile_spell_fire_ball_slot_05, sim_projectile_spell_thunder_hammer_slot_05,
 * and sim_spell_base_slot_05 itself (which is empty); the rest of the spell
 * slot_05 family shares this tail-call. */
void sim_projectile_spell_slot_05(void) {
    sim_spell_base_slot_05();
}

/* Projectile-spell vtable slot 03 (per-tick update hook): no projectile-specific work; forward to
 * the shared spell-base slot-03 handler with the same spell object (pure tail-call forward).
 * NOTE (same execution): executes identically to calling sim_spell_base_slot_03 directly on the
 * spell; find_similar finds no byte-identical twin, and no other slot-03 variant
 * (sim_damage_spell_slot_03, sim_heal_spell_slot_03, sim_e_attack_spell_slot_03,
 * sim_forrest_spell_slot_03, sim_tracking_spell_slot_03, sim_teleport_spell_slot_03,
 * sim_hot_wire_spell_slot_03) reduces to this bare forward. */
void sim_projectile_spell_slot_03(void *spell) {
    M2C_UNK sim_spell_base_slot_03();
    sim_spell_base_slot_03(spell);
}

/* Fireball projectile spell initializer (aliased as sim_projectile_spell_fire_ball_init
 * in common.h): build on the shared projectile base, install the fireball vtable,
 * start the state machine at 0, seed the follow-up countdown and lifetime, store
 * the impact effect-factory kind and zero the fx position.
 * NOTE (same execution): sim_projectile_spell_thunder_hammer_init runs the same
 * base-init / vtable-install / field-seed skeleton, only the kind, vtable and
 * field values differ. */
void *func_02079020(void *spell, void *sourceRef, void *targetPos, s32 spellDef, s32 fxKind) {
    M2C_UNK fx_vec_init(void *);
    extern M2C_UNK g_sim_projectile_spell_fire_ball_vtable;

    sim_projectile_spell_base_init(spell, sourceRef, FIRE_BALL_SPELL_KIND, targetPos, spellDef);
    M2C_FIELD(spell, M2C_UNK **, 0) = &g_sim_projectile_spell_fire_ball_vtable;
    M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 0;
    M2C_FIELD(spell, s32 *, FIRE_BALL_FOLLOWUP_COUNT) = FIRE_BALL_FOLLOWUP_START;
    M2C_FIELD(spell, s32 *, FIRE_BALL_LIFETIME) = FIRE_BALL_LIFETIME_START;
    M2C_FIELD(spell, s32 *, FIRE_BALL_FX_KIND) = fxKind;
    fx_vec_init((u8 *)spell + FIRE_BALL_FX_POS);
    return spell;
}

/* Fireball projectile-spell destructor (vtable slot 00): restore the fireball
 * vtable, destroy the follow-up effect whose id is held at FIRE_BALL_FX_ID via
 * EFFECT_VTABLE_DESTROY, clear the spell's target variant and run the shared
 * projectile-spell base destructor.
 * NOTE (same execution): sim_projectile_spell_fire_ball_slot_01 runs the same
 * sequence plus a final effect_free, and sim_projectile_spell_lightning_bolt_slot_00
 * follows the same skeleton with the bolt vtable and BOLT_EFFECT_ID. */
void *sim_projectile_spell_fire_ball_slot_00(void *spell) {
    void *effect_find_by_id(s32);
    M2C_UNK **sim_projectile_spell_base_destroy(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK g_sim_projectile_spell_fire_ball_vtable;
    void *followUpEffect;

    M2C_FIELD(spell, M2C_UNK **, FIRE_BALL_EFFECT_VTABLE) = &g_sim_projectile_spell_fire_ball_vtable;
    followUpEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, FIRE_BALL_FX_ID));
    if (followUpEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)followUpEffect + EFFECT_VTABLE_DESTROY))(followUpEffect);
    }
    damage_spell_target_clear_variant(spell);
    sim_projectile_spell_base_destroy(spell);
    return spell;
}

/*
 * Fireball projectile-spell destructor (vtable slot 01): restore the fireball
 * vtable, destroy the follow-up effect whose id is held at FIRE_BALL_FX_ID via
 * EFFECT_VTABLE_DESTROY, clear the spell's target variant, run the shared
 * projectile-spell base destructor and finally free the spell block.
 * Same execution as sim_projectile_spell_fire_ball_slot_00 (which omits the
 * final effect_free) and sim_projectile_spell_lightning_bolt_slot_01 and the
 * other projectile-spell slot_01 destructors (same skeleton, different vtable
 * and follow-up-effect id offset).
 */
void *sim_projectile_spell_fire_ball_slot_01(void *spell) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK **sim_projectile_spell_base_destroy(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant();
    extern M2C_UNK g_sim_projectile_spell_fire_ball_vtable;
    void *followUpEffect;

    M2C_FIELD(spell, M2C_UNK **, FIRE_BALL_EFFECT_VTABLE) = &g_sim_projectile_spell_fire_ball_vtable;
    followUpEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, FIRE_BALL_FX_ID));
    if (followUpEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)followUpEffect + EFFECT_VTABLE_DESTROY))(followUpEffect);
    }
    damage_spell_target_clear_variant(spell);
    sim_projectile_spell_base_destroy(spell);
    effect_free(spell);
    return spell;
}

/* Fire-ball projectile-spell vtable slot 4 (m4), the query-flag getter: the
 * simulation calls this to decide whether to register the spell's board query tile
 * for target lookup. It returns 1 while the shared substate is -1 (no countdown
 * running, the spell is still active) and 0 once the substate leaves -1.
 * NOTE (same execution): this exact body is shared by sim_e_attack_spell_slot_04,
 * sim_forrest_spell_slot_04, sim_hot_wire_spell_slot_04,
 * sim_projectile_spell_slot_04, sim_projectile_spell_lightning_bolt_slot_04,
 * sim_projectile_spell_thunder_hammer_slot_04, sim_teleport_spell_is_frozen and
 * sim_tracking_spell_is_frozen. */
s32 sim_projectile_spell_fire_ball_slot_04(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == -1) {
        return 1;
    }
    return 0;
}

/* Vtable slot 05 of the fire-ball projectile spell: no per-spell work; forward
 * to the shared spell-base slot_05 hook, which is currently empty, so execution
 * is a no-op. NOTE (same execution): byte-identical 3-instruction body
 * (`stmdb sp!, {lr}; bl sim_spell_base_slot_05; ldmia sp!, {pc}`) shared with
 * sim_e_attack_spell_slot_05, sim_forrest_spell_slot_05 and
 * sim_teleport_spell_slot_05_forward_to_base; sim_spell_base_slot_05 itself is empty. */
void sim_projectile_spell_fire_ball_slot_05(void) {
    sim_spell_base_slot_05();
}

/* Ticks a fireball projectile spell's state machine: resolve a target unit from the board ref at
   +80 and apply the impact effects (state 0), wait (1), spawn a timed follow-up effect (2) and
   let it play out (3), then clean up the target effect and expire (4).  The base spell slot is
   ticked afterwards. */
void sim_projectile_spell_fire_ball_slot_03(void *spell) {
    extern void *g_spell_source_tracker;
    extern M2C_UNK fire_ball_action_args;
    void *catalog_object_resolve(s32);
    void resolve_spell_source_ref(void *, void *, void *, void *);
    M2C_UNK get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    void *get_entity_at_query_pos_flag1(s32);
    void *get_entity_at_queried_pos(void *);
    void *get_unit_world_pos(void *, s32);
    void sim_entity_set_position_fx(void *, void *, void *, s32, s32);
    void sim_unit_update_hint(void *);
    void compute_projectile_target_point(void *, void *);
    void *sim_projectile_spell_entity_command_create(void *, void *, void *);
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    void fire_ball_spawn_hit_effects(void *, void *);
    void func_020796b8(void *, s32);
    void *get_hud_context(void);
    void Hud_SetIconById(void *, Vec2b, s32, s32);
    void *sim_mark_for_destruction_entity_command_create(void);
    void *effect_find_by_id(s32);
    int sim_spell_base_slot_03();

    u8 target_point[8];
    u8 source_ref[4];
    void *r5;
    void *r6;
    void *ret;
    s32 count;
    u8 ch;

    switch (*(s32 *)((u8 *)spell + 84)) {
    case 0: {
        void *ref_obj = *(void **)&g_spell_source_tracker;
        ret = catalog_object_resolve(202);
        resolve_spell_source_ref(source_ref, ref_obj, ret, (u8 *)spell + 24);
        *(u8 *)((u8 *)spell + 80) = source_ref[0];
        *(u8 *)((u8 *)spell + 81) = source_ref[1];
        if (same_unit_ref((s32)((u8 *)spell + 80), (s32)get_current_ref()) == 0) {
            r6 = get_entity_at_query_pos_flag1((s32)((u8 *)spell + 80));
            if (r6 != NULL) {
                ret = get_entity_at_queried_pos((u8 *)spell + 24);
                ret = get_unit_world_pos(ret, 0);
                sim_entity_set_position_fx(r6, ret, &fire_ball_action_args, 125, 0);
                sim_unit_update_hint((u8 *)r6 + 4);
                compute_projectile_target_point(target_point, spell);
                ret = sim_projectile_spell_entity_command_create(r6, (u8 *)spell + 4, target_point);
                sim_entity_set_queued_action(r6, (s32)ret, &fire_ball_action_args, 138);
                fire_ball_spawn_hit_effects(spell, r6);
                *(s32 *)((u8 *)spell + 84) = 1;
            }
        }
        break;
    }
    case 1:
        break;
    case 2:
        count = *(s32 *)((u8 *)spell + 92);
        *(s32 *)((u8 *)spell + 92) = count - 1;
        if (count <= 0) {
            func_020796b8(spell, 6);
            ch = *(u8 *)(*(void **)((u8 *)spell + 12));
            ret = get_hud_context();
            Hud_SetIconById(ret, *(Vec2b *)((u8 *)spell + 24), ch, 0);
            *(s32 *)((u8 *)spell + 84) = 3;
        }
        break;
    case 3:
        count = *(s32 *)((u8 *)spell + 100) - 1;
        *(s32 *)((u8 *)spell + 100) = count;
        if (count == 0) {
            *(s32 *)((u8 *)spell + 84) = 4;
        }
        break;
    case 4:
        r5 = get_entity_at_query_pos_flag1((s32)((u8 *)spell + 80));
        if (r5 != NULL) {
            ret = sim_mark_for_destruction_entity_command_create();
            sim_entity_set_queued_action(r5, (s32)ret, &fire_ball_action_args, 191);
        }
        ret = effect_find_by_id(*(s32 *)((u8 *)spell + 96));
        if (ret != NULL) {
            void *obj = ret;
            void (**vtable)(void *) = *(void (***)(void *))obj;
            vtable[9](obj);
            *(s32 *)((u8 *)spell + 96) = -1;
        }
        *(s32 *)((u8 *)spell + 20) = 2;
        *(s32 *)((u8 *)spell + 84) = 5;
        break;
    }
    sim_spell_base_slot_03(spell);
}

extern u32 gp_field_state[];
/* Compute the clamped target point for a projectile spell: resolve a source tile
 * through the key lookup at spell+44 (or the spell+36 fallback), read the
 * destination tile from spell+24 and the range limit from spell+12, then, when
 * the destination is farther than that limit, place a point that distance along
 * the source-to-destination direction, clamp it to the play-area bounds held in
 * gp_field_state and write it to outPoint.  If the destination is already in range
 * the source is written unchanged.  clamp_thunder_hammer_target_pos computes the same kind of
 * bounds-clamped point directly in its output argument. */
void compute_projectile_target_point(void *outPoint, void *spell)
{
  void *get_unit_board_pos(void *, s32);
  void *get_entity_at_queried_pos(void *);
  s32 dx;
  s32 dy;
  u32 maxDist;
  s32 keyFound;
  V delta;
  V result;
  V fromVec;
  V toVec;
  V sourceVec;
  P source;
  P dest;
  P lowerBound;
  P upperBound;
  P clamped;
  V *toVecRef;
  P fallbackA;
  P fallbackB;
  u32 *boundsPtr;
  s32 srcX12;
  s32 srcY12;
  s32 dstX12;
  s32 dstY12;
  s32 dist12;
  s32 addX12;
  s32 addY12;
  Vec2b targetKey;
  vector2u8_init(&source);
  targetKey = *(Vec2b *)(((u8 *) spell) + 44);
  keyFound = same_unit_ref((s32) &targetKey, get_current_ref()) == 0;
  if (keyFound)
  {
    void *entity = (void *) get_entity_at_query_pos(&targetKey);
    if (entity)
    {
      P *point = (P *) get_unit_board_pos(entity, 1);
      source.x = point->x;
      source.y = point->y;
    }
    else
    {
      copy_spell_target_pos(&fallbackA, spell);
      source.x = fallbackA.x;
      source.y = fallbackA.y;
    }
  }
  else
  {
    copy_spell_target_pos(&fallbackB, spell);
    source.x = fallbackB.x;
    source.y = fallbackB.y;
  }
  copy_byte_board_pos(&dest, get_unit_board_pos(get_entity_at_queried_pos(((u8 *) spell) + 24), 1));
  maxDist = get_unit_range(*((s32 *) (((u8 *) spell) + 12)));
  dx = abs_i32(dest.x - source.x);
  dy = abs_i32(dest.y - source.y);
  if (maxDist > ((u16) (dx + dy)))
  {
    copy_byte_board_pos(outPoint, &source);
    return;
  }
  srcX12 = source.x << 12;
  srcY12 = source.y << 12;
  toVecRef = &toVec;
  vector2f_init_xy((s32) (&fromVec), &srcX12, &srcY12);
  dstX12 = dest.x << 12;
  dstY12 = dest.y << 12;
  vector2f_init_xy((s32) toVecRef, &dstX12, &dstY12);
  vec2_sub(&delta, &fromVec, toVecRef);
  vec2_normalize(&delta);
  dist12 = maxDist << 12;
  fx_vec2_scale(&delta, &dist12);
  addX12 = source.x << 12;
  addY12 = source.y << 12;
  vector2f_init_xy((s32) (&sourceVec), &addX12, &addY12);
  vec2_add(&result, &sourceVec, &delta);
  vector2u8_init(&lowerBound);
  vector2u8_init(&upperBound);
  init_byte_board_pos(&clamped, (result.x >> 12) & 255, (result.y >> 12) & 255);
  lowerBound.x = *((u8 *) ((*((u32 *) gp_field_state)) + 340));
  lowerBound.y = *((u8 *) ((*((u32 *) gp_field_state)) + 341));
  boundsPtr = (u32 *) gp_field_state;
  upperBound.x = *((u8 *) ((*boundsPtr) + 348));
  upperBound.y = *((u8 *) ((*boundsPtr) + 349));
  if (clamped.x < lowerBound.x)
  {
    clamped.x = lowerBound.x;
  }
  if (clamped.x > upperBound.x)
  {
    clamped.x = upperBound.x;
  }
  if (clamped.y < lowerBound.y)
  {
    clamped.y = lowerBound.y;
  }
  if (clamped.y > upperBound.y)
  {
    clamped.y = upperBound.y;
  }
  copy_byte_board_pos(outPoint, &clamped);
}

/* Projectile-spell slot 06 for the fire ball: while the spell is tracking (state 1),
 * reject a caller-supplied unit ref that is not the spell's current query target or
 * that belongs to the same/friendly side (state 4). Otherwise register the query ref
 * in the shared target pool, copy the returned two-byte ref into the spell, apply the
 * fire-ball hit effect and enter follow-up state 2.
 * NOTE (same execution): the thunder-hammer twin
 * sim_projectile_spell_thunder_hammer_slot_06 uses the identical validation and
 * registration flow; only the stats id, hit-effect helper and final state differ. */
void sim_projectile_spell_fire_ball_slot_06(void *spell, void *unitRef) {
    M2C_UNK get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_selected_unit(void *);
    void *get_other_team_state(void *);
    void *get_selected_unit_resource(void *);
    s32 team_state_contains_kind(void *, void *);
    void *get_unit_stats_entry(s32);
    void spell_target_register(void *, s32, void *, void *);
    void fire_ball_apply_hit(void *);
    extern s32 g_spell_target_pool;
    void *selectedUnit;
    void *teamState;
    void *queryTeam;
    void *statsEntry;
    s32 isDifferent;
    u8 pickedRef[2];
    if (M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) != 1)
        return;
    isDifferent = (same_unit_ref(unitRef, get_current_ref()) == 0);
    if (isDifferent) {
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
        queryTeam = get_selected_unit((u8 *)spell + SPELL_TARGET_REF);
        if (!queryTeam) {
            M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 4;
            return;
        }
        queryTeam = get_other_team_state(get_selected_unit_resource((u8 *)spell + SPELL_TARGET_REF));
        if (teamState == queryTeam || team_state_contains_kind(queryTeam, get_selected_unit_resource(unitRef))) {
            M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 4;
            return;
        }
    }
    statsEntry = get_unit_stats_entry(34);
    spell_target_register(pickedRef, g_spell_target_pool, (u8 *)spell + PROJ_SPELL_QUERY_REF, statsEntry);
    M2C_FIELD(spell, u8 *, PROJ_SPELL_PICKED_ID) = pickedRef[0];
    M2C_FIELD(spell, u8 *, PROJ_SPELL_PICKED_TEAM) = pickedRef[1];
    fire_ball_apply_hit(spell);
    M2C_FIELD(spell, s32 *, PROJ_SPELL_STATE) = 2;
}
