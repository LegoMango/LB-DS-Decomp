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

/* Ticks a fireball projectile spell's state machine: resolve a target unit from the board ref at
   +80 and apply the impact effects (state 0), wait (1), spawn a timed follow-up effect (2) and
   let it play out (3), then clean up the target effect and expire (4).  The base spell slot is
   ticked afterwards. */

extern u32 gp_field_state[];
/* Compute the clamped target point for a projectile spell: resolve a source tile
 * through the key lookup at spell+44 (or the spell+36 fallback), read the
 * destination tile from spell+24 and the range limit from spell+12, then, when
 * the destination is farther than that limit, place a point that distance along
 * the source-to-destination direction, clamp it to the play-area bounds held in
 * gp_field_state and write it to outPoint.  If the destination is already in range
 * the source is written unchanged.  clamp_thunder_hammer_target_pos computes the same kind of
 * bounds-clamped point directly in its output argument. */

/* Same execution as the original func_020796b8: every instruction, call, stack
 * slot and immediate matches; the only residual objdiff rows are an MWCC
 * DS/2.0/sp2p2 callee-saved register tie-break among counter, &vA4 and &vA4.y
 * (target r8/r7/r5, ours r5/r8/r7) plus the downstream branch-offset shift. */
void func_020796b8(void *arg0, s32 count)
{
  int func_02002af8(int);
  int fx_div_by_whole(int, int, int);
  int fx_vec_init(void *);
  int vector2u8_init(void *);
  int fx_cos(void *, void *);
  int fx_sin(void *, void *);
  int func_020f27d4(int, int *, int *);
  int func_02010320(void *, void *, void *);
  int func_02004344(int, int *);
  void fx_vec_apply_board_aspect(int, int);
  int func_0200dc98(void *, void *, void *);
  int clamp_fx_pos_to_floor(int, int);
  int effect_create_from_factory_at_pos(int, void *, void *);
  void *effect_find_by_id();
  int func_020f27f4(void *, void *);
  int effect_set_step_toward_target(void *, void *);
  int func_0200f2ac(void *, void *, void *);
  extern s32 data_02156cb0[];
  void *pp;
  s32 value;
  V vA4;
  V v98;
  V v8c;
  V v80;
  V v74;
  V v68;
  V v5c;
  s32 s58;
  s32 s54;
  s32 s50;
  P p48;
  s32 e44;
  s32 e40;
  s32 e3c;
  s32 e38;
  s32 e34;
  s32 e30;
  s32 e2c;
  s32 e28;
  s32 e24;
  s32 e20;
  s32 e1c;
  s32 e18;
  s32 e14;
  s32 e10;
  s32 e0c;
  s32 e08;
  s32 e04;
  s32 e00;
  s32 *pA4;
  s32 *py;
  s32 counter;

  pp = (void *) func_02002af8(34);
  s58 = 0;
  e44 = 0x168000;
  fx_div_by_whole((int) (&s54), (int) (&e44), count);
  s50 = ((u8 *) pp)[7] << 12;
  counter = 0;
  if (count > 0)
  {
    pA4 = (s32 *)&vA4;
    do
    {
      fx_vec_init(pA4);
      pp = &e3c;
      vector2u8_init(&p48);
      e40 = s58;
      fx_cos(pp, &e40);
      e38 = s58;
      fx_sin(&e34, &e38);
      func_020f27d4((int) (&v98), (int) pp, &e34);
      func_02010320(&v8c, &v98, &s50);
      e18 = v8c.x;
      func_02004344((int) (&vA4.x), &e18);
      py = &vA4.y;
      e1c = v8c.y;
      func_02004344((int) (py), &e1c);
      fx_vec_apply_board_aspect((int) (&v80), (int) pA4);
      e10 = v80.x;
      func_02004344((int) (&vA4.x), &e10);
      pp = &vA4.x;
      e14 = v80.y;
      func_02004344((int) (py), &e14);
      e00 = *((s32 *) (((u8 *) arg0) + 116));
      func_0200dc98(&e04, pp, &e00);
      e08 = *((s32 *) (((u8 *) arg0) + 120));
      func_0200dc98(&e0c, py, &e08);
      clamp_fx_pos_to_floor(data_02156cb0[0], (int) pA4);
      e30 = 0;
      effect_create_from_factory_at_pos(46, ((u8 *) arg0) + 112, &e30);
      value = (s32) effect_find_by_id();
      if (value != 0)
      {
        func_020f27f4(&v74, pA4);
        effect_set_step_toward_target((void *) value, &v74);
        e2c = s54;
        func_0200dc98(&e28, &s58, &e2c);
      }
      counter = counter + 1;
    }
    while (counter < count);
  }
  e24 = 0x10000;
  e20 = 32768;
  func_020f27d4((int) (&v68), &e24, &e20);
  func_0200f2ac(&v5c, ((u8 *) arg0) + 112, &v68);
  e30 = 0;
  effect_create_from_factory_at_pos(48, &v5c, &e30);
  pp = effect_find_by_id();
  if (pp != 0)
  {
    (*((void (**)(void *)) ((*((s32 *) pp)) + 32)))(pp);
  }
}

void fx_vec_apply_board_aspect(M2C_UNK dst, s32 src) {
    M2C_UNK fx_mul12_scale_whole_to_result_thunk(M2C_UNK *, M2C_UNK *, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    s32 x8;
    s32 x24;
    s32 y8;
    s32 y16;

    /* Convert a circular fixed-point direction vector into the board's elliptical
       24x16 aspect: x is scaled by 24 (src->x * 8 * 3) and y by 16 (src->y * 8 * 2)
       through chained fixed-point multiplies, then stored as a new vector at dst.
       NOTE (same execution): this *8/*3 + *8/*2 scaling chain is also used inline
       by the menu-entry burst spinner (main_02014A48.c). */
    fx_mul12_scale_whole_to_result_thunk(&x8, src + 4, 8);
    fx_mul12_scale_whole_to_result_thunk(&x24, &x8, 3);
    fx_mul12_scale_whole_to_result_thunk(&y8, src + 8, 8);
    fx_mul12_scale_whole_to_result_thunk(&y16, &y8, 2);
    vector2f_init_xy(dst, &x24, &y16);
}

/* Creates the fireball's impact effects: spawn the factory effect on the queried
 * target and cache its id on that unit, then create a follow-up effect on the
 * spell and trigger it through its vtable play method. NOTE (same execution):
 * this is the fireball twin of thunder_hammer_spawn_hit_effects, with the same
 * effect-creation and vtable+32 trigger sequence at the fireball's own offsets. */
void fire_ball_spawn_hit_effects(void *spell, void *target) {
    void *effect_find_by_id(s32);
    s32 effect_create_from_factory(s32, void *, s32 *);
    s32 effect_create(s32, void *);
    s32 factoryParam;
    s32 hitEffectId;
    void *followUpEffect;

    factoryParam = 0;
    hitEffectId = effect_create_from_factory(M2C_FIELD(spell, s32 *, FIRE_BALL_FX_KIND), spell + PROJ_SPELL_QUERY_REF, &factoryParam);
    if (hitEffectId != -1) {
        M2C_FIELD(target, s32 *, SIM_ENT_TARGET_EFFECT) = hitEffectId;
    }
    M2C_FIELD(spell, s32 *, FIRE_BALL_FX_ID) = effect_create(10, spell + SPELL_TARGET_REF);
    followUpEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, FIRE_BALL_FX_ID));
    if (followUpEffect == NULL) {
        return;
    }
    (*(void (**)(void *))(*(s32 *)followUpEffect + FX_VT_PLAY))(followUpEffect);
}

/* Apply a fireball's impact to the unit found on the spell's query tile: queue the
 * hit action on it, destroy its old target-marker effect, then copy its world
 * position into the spell's impact point. Same execution as spell_target_apply_hit
 * (the thunder-hammer twin) apart from the action data/id and impact offsets. */
void fire_ball_apply_hit(s32 spell) {
    M2C_UNK fx_copy(s32, s32 *);
    void *effect_find_by_id(s32);
    M2C_UNK sim_entity_set_queued_action(void *, s32, M2C_UNK *, s32);
    void *get_unit_world_pos(void *, M2C_UNK);
    s32 sim_create_entity_action();
    void *get_entity_at_query_pos_flag1(s32);
    extern M2C_UNK fire_ball_action_args;
    s32 posY;
    s32 posX;
    void *targetEffect;
    void *targetUnit;
    void *worldPos;

    targetUnit = get_entity_at_query_pos_flag1(spell + PROJ_SPELL_QUERY_REF);
    if (targetUnit == NULL) {
        return;
    }
    sim_entity_set_queued_action(targetUnit, sim_create_entity_action(), &fire_ball_action_args, FIRE_BALL_HIT_ACTION_ID);
    targetEffect = effect_find_by_id(M2C_FIELD(targetUnit, s32 *, SIM_ENT_TARGET_EFFECT));
    if (targetEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)targetEffect + EFFECT_VTABLE_DESTROY))(targetEffect);
    }
    worldPos = get_unit_world_pos(targetUnit, 0);
    posX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy(spell + FIRE_BALL_IMPACT_POS_X, &posX);
    posY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy(spell + FIRE_BALL_IMPACT_POS_Y, &posY);
}

void *sim_projectile_spell_lightning_bolt_init(void *effect, M2C_UNK casterRef, M2C_UNK targetPos, s32 spellDef, s32 arcFxKind) {
    M2C_UNK sim_projectile_spell_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK sim_projectile_spell_lightning_bolt_vtable;

    /* Seed a lightning-bolt projectile on top of the shared spell base: install its vtable,
     * zero the countdown/arc-step/state, reset the arc origin and store the arc fx factory kind.
     * NOTE (same execution): fireball and thunder-hammer initializers use the same skeleton. */
    sim_projectile_spell_base_init(effect, casterRef, LIGHTNING_BOLT_SPELL_KIND, targetPos, spellDef);
    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_projectile_spell_lightning_bolt_vtable;
    M2C_FIELD(effect, s32 *, BOLT_TIMER) = 0;
    M2C_FIELD(effect, u8 *, BOLT_ARC_STEP) = 0;
    M2C_FIELD(effect, s32 *, BOLT_STATE) = 0;
    vector2u8_init((u8 *)effect + BOLT_ARC_ORIGIN_POS);
    M2C_FIELD(effect, s32 *, BOLT_ARC_FX_KIND) = arcFxKind;
    return effect;
}

void *sim_projectile_spell_lightning_bolt_slot_00(void *spell) {
    void *effect_find_by_id(s32);
    M2C_UNK **sim_projectile_spell_base_destroy(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant(void);
    extern M2C_UNK sim_projectile_spell_lightning_bolt_vtable;
    void *followUpEffect;

    /* Lightning-bolt spell destructor (vtable slot 00): restore the bolt vtable,
     * clear the target variant, release the visual effect whose id is cached at
     * BOLT_EFFECT_ID through EFFECT_VTABLE_DESTROY, then run the shared projectile
     * destructor. NOTE (same execution): the same skeleton as
     * sim_projectile_spell_lightning_bolt_slot_01 and sim_projectile_spell_fire_ball_slot_00
     * (other vtable / effect-id offset; those two slots and the bolt slot_01 add effect_free). */
    M2C_FIELD(spell, M2C_UNK **, 0) = &sim_projectile_spell_lightning_bolt_vtable;
    damage_spell_target_clear_variant();
    followUpEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, BOLT_EFFECT_ID));
    if (followUpEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)followUpEffect + EFFECT_VTABLE_DESTROY))(followUpEffect);
    }
    sim_projectile_spell_base_destroy(spell);
    return spell;
}

/* Lightning-bolt projectile-spell destructor (vtable slot 01): restore the bolt
 * spell vtable, clear the target variant, destroy the visual effect whose id is
 * held at BOLT_EFFECT_ID via EFFECT_VTABLE_DESTROY, run the shared projectile
 * destructor and finally free the spell block.
 * Same execution as sim_projectile_spell_fire_ball_slot_01 (fireball vtable and
 * FIRE_BALL_FX_ID) and sim_projectile_spell_lightning_bolt_slot_00 (which omits
 * the final effect_free). */
void *sim_projectile_spell_lightning_bolt_slot_01(void *spell) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK **sim_projectile_spell_base_destroy(M2C_UNK **);
    M2C_UNK damage_spell_target_clear_variant(void);
    extern M2C_UNK sim_projectile_spell_lightning_bolt_vtable;
    void *followUpEffect;

    M2C_FIELD(spell, M2C_UNK **, 0) = &sim_projectile_spell_lightning_bolt_vtable;
    damage_spell_target_clear_variant();
    followUpEffect = effect_find_by_id(M2C_FIELD(spell, s32 *, BOLT_EFFECT_ID));
    if (followUpEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)followUpEffect + EFFECT_VTABLE_DESTROY))(followUpEffect);
    }
    sim_projectile_spell_base_destroy(spell);
    effect_free(spell);
    return spell;
}

/* Vtable slot 4 of the lightning-bolt projectile spell: report whether the
 * shared spell substate is frozen (-1); a countdown or a finished spell (0)
 * reports 0.
 * NOTE (same execution): byte-identical to the fire-ball, thunder-hammer and
 * plain projectile spell slot_04 predicates, and to the sim_*_spell_slot_04
 * family that tests the same shared substate. */
s32 sim_projectile_spell_lightning_bolt_slot_04(void *spell) {
    if (M2C_FIELD(spell, s32 *, SPELL_SUBSTATE) == -1) {
        return 1;
    }
    return 0;
}

void sim_projectile_spell_lightning_bolt_slot_05(void *spell, s32 mode, void *unit) {
    void *get_unit_board_pos(void *, s32);
    M2C_UNK sim_spell_base_slot_05(void *, s32, void *);
    void *unitPos;

    /* Mode 0: while the bolt is flagged to follow the unit, refresh its arc-origin
     * board position from that unit's resolved board pos; mode 1 is a no-op.
     * Always forwards to the base slot_05 updater.
     * NOTE (same execution): sim_hot_wire_spell_slot_05 and sim_tracking_spell_slot_05
     * share this switch-and-forward skeleton but refresh a query ref, not an arc origin. */
    switch (mode) {
    case 0:
        if (M2C_FIELD(spell, s32 *, BOLT_FOLLOW_UNIT_FLAG) == 1) {
            unitPos = get_unit_board_pos(unit, 1);
            M2C_FIELD(spell, u8 *, BOLT_ARC_ORIGIN_X) = M2C_FIELD(unitPos, u8 *, BOARD_POS_X);
            M2C_FIELD(spell, u8 *, BOLT_ARC_ORIGIN_Y) = M2C_FIELD(unitPos, u8 *, BOARD_POS_Y);
        }
        break;
    case 1:
        break;
    }
    sim_spell_base_slot_05(spell, mode, unit);
}

/* Five-state machine for the lightning-bolt projectile: spawn the visual,
 * play its impact fx once the animation finishes, trace the arcing segments
 * toward the target unit, count down, then release the effect and finish.
 * Same execution shape as func_02079b94 (identical arc loop, different effect
 * helpers) and the fire_ball / thunder_hammer slot_03 state machines. */
void sim_projectile_spell_lightning_bolt_slot_03(void *arg0) {
    void *effect_find_by_id(s32);
    s32 effect_create(s32, void *);
    void *get_hud_context(void);
    void Hud_SetIconById(void *, Vec2b, s32, s32);
    void *get_entity_at_queried_pos(void *);
    void *get_unit_board_pos(void *, s32);
    int copy_byte_board_pos();
    s32 fx_mul12_scale_whole_to_result_thunk(s32 *, s32 *, s32);
    void compute_bolt_arc_point(u8 *, void *, u8 *, s32 *);
    void lightning_bolt_spawn_arc_segment(void *, void *, s32);
    s32 get_unit_stats_entry(s32);
    void spell_target_register(s32, s32, s32, s32);
    int sim_spell_base_slot_03();
    extern s32 g_spell_target_pool;
    u8 scratch[36];
    void *effect;
    s32 state;
    register u8 *bolt = (u8 *)arg0;
    state = *((s32 *)(bolt + BOLT_STATE));
    switch (state) {
    case 0:
        *((s32 *)(bolt + BOLT_EFFECT_ID)) = effect_create(BOLT_FX_ID, bolt + BOLT_TARGET);
        effect = effect_find_by_id(*((s32 *)(bolt + BOLT_EFFECT_ID)));
        if (effect) {
            (*((void (**)(void *))((*((s32 *)effect)) + FX_VT_PLAY)))(effect);
        }
        *((s32 *)(bolt + BOLT_STATE)) = 1;
        break;
    case 1:
        effect = effect_find_by_id(*((s32 *)(bolt + BOLT_EFFECT_ID)));
        if (effect && (*((u8 *)(((u8 *)effect) + FX_ANIM_DONE)))) {
            u32 fxId = *((u8 *)(*((u8 **)(bolt + BOLT_CASTER))));
            effect = get_hud_context();
            Hud_SetIconById(effect, *(Vec2b *)(bolt + BOLT_TARGET), fxId, 0);
            *((s32 *)(bolt + BOLT_STATE)) = 2;
            *((s32 *)(bolt + BOLT_SEGMENTS)) = 8;
        }
        break;
    case 2:
        effect = get_entity_at_queried_pos(bolt + BOLT_TARGET);
        effect = get_unit_board_pos(effect, 1);
        copy_byte_board_pos(scratch + 28, effect);
        bolt[100] = scratch[32];
        bolt[101] = scratch[33];
        if ((*((s32 *)(bolt + BOLT_SEGMENTS)))--) {
            do {
                *((s32 *)(scratch + 16)) = BOLT_ARC_ANGLE;
                fx_mul12_scale_whole_to_result_thunk((s32 *)(scratch + 12), (s32 *)(scratch + 16), bolt[BOLT_ARC_STEP]);
                compute_bolt_arc_point(scratch + 20, bolt, bolt + 96, (s32 *)(scratch + 12));
                copy_byte_board_pos(scratch + 4, scratch + 20);
                lightning_bolt_spawn_arc_segment(bolt, scratch + 4, bolt[BOLT_ARC_STEP]);
                bolt[BOLT_ARC_STEP] += 2;
            } while ((*((s32 *)(bolt + BOLT_SEGMENTS)))--);
        }
        spell_target_register((s32)scratch, g_spell_target_pool, (s32)(bolt + BOLT_TARGET), get_unit_stats_entry(33));
        *((s32 *)(bolt + BOLT_TIMER)) = 30;
        *((s32 *)(bolt + BOLT_STATE)) = 3;
        break;
    case 3:
        state = (*((s32 *)(bolt + BOLT_TIMER))) - 1;
        *((s32 *)(bolt + BOLT_TIMER)) = state;
        if (state == 0) {
            *((s32 *)(bolt + BOLT_STATE)) = 4;
        }
        break;
    case 4:
        effect = effect_find_by_id(*((s32 *)(bolt + BOLT_EFFECT_ID)));
        if (effect) {
            (*((void (**)(void *))((*((s32 *)effect)) + FX_VT_STOP)))(effect);
            *((s32 *)(bolt + BOLT_EFFECT_ID)) = -1;
        }
        *((s32 *)(bolt + BOLT_DONE_FLAG)) = 0;
    }
    sim_spell_base_slot_03(arg0);
}

/* Compute the next point of a lightning-bolt arc: scale the sine and cosine of
 * the current angle by the caster's range, add that offset to the bolt's byte
 * board position, write the result to outPos and clamp its x/y to the play-area
 * rectangle stored in gp_field_state.  Uses the same field bounds as
 * compute_projectile_target_point and clamp_thunder_hammer_target_pos. */
void compute_bolt_arc_point(u8 *outPos, void *bolt, u8 *origin, s32 *angle) {
    s32 fx_vec_init(void *);
    s32 fx_sin(void *, void *);
    s32 get_unit_range(s32);
    s32 fx_mul12_scale_whole_to_result_thunk(s32 *, s32 *, s32);
    s32 fx_copy(s32, s32 *);
    s32 fx_cos(void *, void *);
    s32 fx_negate(void *, void *);
    s32 vector2f_init_xy(s32, s32 *, s32 *);
    s32 vec2_add(void *, void *, void *);
    s32 vector2u8_init(void *);
    s32 init_byte_board_pos(void *, s32, s32);
    extern u32 gp_field_state[];
    u8 work[88];
    s32 fieldState;
    fx_vec_init(work + BOLT_ARC_WORK_ARC_VEC);
    *(s32 *)(work + BOLT_ARC_WORK_ANGLE_SIN) = *angle;
    fx_sin(work + BOLT_ARC_WORK_SIN, work + BOLT_ARC_WORK_ANGLE_SIN);
    fx_mul12_scale_whole_to_result_thunk((s32 *)(work + BOLT_ARC_WORK_SIN_SCALED), (s32 *)(work + BOLT_ARC_WORK_SIN), get_unit_range(*(s32 *)((u8 *)bolt + BOLT_CASTER)));
    fx_copy((s32)(work + BOLT_ARC_WORK_ARC_VEC + 4), (s32 *)(work + BOLT_ARC_WORK_SIN_SCALED));
    *(s32 *)(work + BOLT_ARC_WORK_ANGLE_COS) = *angle;
    fx_cos(work + BOLT_ARC_WORK_COS, work + BOLT_ARC_WORK_ANGLE_COS);
    fx_negate(work + BOLT_ARC_WORK_COS_RAW, work + BOLT_ARC_WORK_COS);
    fx_mul12_scale_whole_to_result_thunk((s32 *)(work + BOLT_ARC_WORK_COS_SCALED), (s32 *)(work + BOLT_ARC_WORK_COS_RAW), get_unit_range(*(s32 *)((u8 *)bolt + BOLT_CASTER)));
    fx_copy((s32)(work + BOLT_ARC_WORK_ARC_VEC + 8), (s32 *)(work + BOLT_ARC_WORK_COS_SCALED));
    *(s32 *)(work + BOLT_ARC_WORK_ORIGIN_X12) = origin[4] << 12;
    *(s32 *)(work + BOLT_ARC_WORK_ORIGIN_Y12) = origin[5] << 12;
    vector2f_init_xy((s32)(work + BOLT_ARC_WORK_ORIGIN_VEC), (s32 *)(work + BOLT_ARC_WORK_ORIGIN_X12), (s32 *)(work + BOLT_ARC_WORK_ORIGIN_Y12));
    vec2_add(work + BOLT_ARC_WORK_RESULT_VEC, work + BOLT_ARC_WORK_ORIGIN_VEC, work + BOLT_ARC_WORK_ARC_VEC);
    vector2u8_init(work + BOLT_ARC_WORK_LOWER_BOUND);
    vector2u8_init(work + BOLT_ARC_WORK_UPPER_BOUND);
    init_byte_board_pos(outPos, (*(s32 *)(work + BOLT_ARC_WORK_RESULT_VEC + 4) >> 12) & 255, (*(s32 *)(work + BOLT_ARC_WORK_RESULT_VEC + 8) >> 12) & 255);
    fieldState = gp_field_state[0];
    *(u8 *)(work + BOLT_ARC_WORK_LOWER_BOUND + 4) = *((u8 *)fieldState + FIELD_CURSOR_MIN_X);
    *(u8 *)(work + BOLT_ARC_WORK_LOWER_BOUND + 5) = *((u8 *)fieldState + FIELD_CURSOR_MIN_Y);
    *(u8 *)(work + BOLT_ARC_WORK_UPPER_BOUND + 4) = *((u8 *)fieldState + FIELD_CURSOR_MAX_X);
    *(u8 *)(work + BOLT_ARC_WORK_UPPER_BOUND + 5) = *((u8 *)fieldState + FIELD_CURSOR_MAX_Y);
    if (outPos[4] < *(u8 *)(work + BOLT_ARC_WORK_LOWER_BOUND + 4))
        outPos[4] = *(u8 *)(work + BOLT_ARC_WORK_LOWER_BOUND + 4);
    if (outPos[4] > *(u8 *)(work + BOLT_ARC_WORK_UPPER_BOUND + 4))
        outPos[4] = *(u8 *)(work + BOLT_ARC_WORK_UPPER_BOUND + 4);
    if (outPos[5] < *(u8 *)(work + BOLT_ARC_WORK_LOWER_BOUND + 5))
        outPos[5] = *(u8 *)(work + BOLT_ARC_WORK_LOWER_BOUND + 5);
    if (outPos[5] > *(u8 *)(work + BOLT_ARC_WORK_UPPER_BOUND + 5))
        outPos[5] = *(u8 *)(work + BOLT_ARC_WORK_UPPER_BOUND + 5);
}

/* Lightning-bolt projectile-spell vtable slot 06: re-check the caller's unit ref against the
 * current query ref (the query-position lookups are the point; the boolean result is unused),
 * then increment the bolt's BOLT_TIMER field. NOTE (same execution): none - unlike the
 * fire-ball and thunder-hammer slot_06 handlers, which share a full validation/registration
 * flow, this bolt slot is only a ref check followed by a counter bump. */
void sim_projectile_spell_lightning_bolt_slot_06(void *spell, M2C_UNK unitRef) {
    s32 get_current_ref();
    M2C_UNK same_unit_ref(M2C_UNK, s32);
    same_unit_ref(unitRef, get_current_ref());
    M2C_FIELD(spell, s32 *, BOLT_TIMER) = (s32)(M2C_FIELD(spell, s32 *, BOLT_TIMER) + 1);
}
