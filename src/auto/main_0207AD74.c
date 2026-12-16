/* 29 functions from 0x0207AD74 to 0x0207BC0C (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
/* C++ view of the damage-spell effect vtable: m1 is the virtual release hook
 * (DAMAGE_SPELL_SLOT_RELEASE), m3 the frame tick and m4 the query-flag getter. */
struct C434V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual s32 m4();
};
struct Vtbl5 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5(s32, void *);
};
#pragma cplusplus off

s32 spell_target_check_range(M2C_UNK arg0, s32 arg1, M2C_UNK arg2, M2C_UNK *arg3);

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

#pragma opt_schedule off
#pragma peephole off
/* Same execution as the original routine: sets up a byte-board position from the
   field/entity query, clamps it to floor bounds, and links the resulting entities.
   Emitted form is byte-exact-equivalent; only MWCC's -O4,p loop-prologue scheduling
   of two independent instructions differs from the target. */
void spell_query_rebuild(s32 *arg0) {
    extern s32 func_020f2bbc(void *, s32, s32);
    extern s32 func_02087350(s32);
    extern s32 func_0205be04(s32, s32);
    extern s32 func_02001170(s32);
    extern void func_020f2bd4(void *, void *);
    extern void func_0207b010(s32, s32, s32);
    extern void func_020ef118(void *, s32);
    extern s32 func_020a4524(s32);
    extern s32 func_020a4530(s32);
    extern void field_tile_rect_init_bounds(void *, s32, s32, s32, s32);
    extern s32 func_02087634(void);
    extern void collect_positions_in_query_box(s32, void *, void *, void *, s32);
    extern s32 func_020ef1d0(void *);
    extern s32 func_020ef1e0(void *, s32);
    extern void func_020ef144(void *);
    extern void query_pos_vec_remove_current_unit(void *);
    extern void spell_query_pos_register(s32, void *);
    extern s32 data_02156cb0;
    extern u8 data_0214ad09;
    extern s32 data_02155224;
    extern s32 data_02155168;
    u8 sp54[64]; u8 sp18[20]; u8 sp10[8]; u8 sp8[8]; u8 sp4[4];
    s32 flag, o, x, y, w, h, lim, d;
    s32 var_r4;
    s32 var_r6;
    s32 var_r7;
    func_020f2bbc(sp10, 0, 0);
    flag = 0;
    switch (arg0[7]) {
    case 0:
    case 1:
        break;
    case 2:
        o = func_02087350((s32)(arg0 + 11));
        if (o != 0) {
            o = func_0205be04(o, 1);
            sp10[4] = *(u8 *)(o + 4);
            flag = 1;
            sp10[5] = *(u8 *)(o + 5);
        }
        break;
    case 3:
        sp10[4] = *(u8 *)(arg0 + 10);
        flag = 1;
        sp10[5] = *((u8 *)arg0 + 41);
        break;
    }
    if (flag) {
        o = func_02087350((s32)(arg0 + 6));
        if (o != 0) {
            s32 r = func_02001170(*(s32 *)(o + 224));
            func_020f2bd4(sp8, (void *)r);
            sp10[4] = sp10[4] + ((u32)sp8[4] >> 1);
            sp10[5] = sp10[5] + ((u32)sp8[5] >> 1);
        }
        func_020ef118(sp54, 1);
        lim = func_020a4524(data_02156cb0);
        if (sp10[4] < lim - (arg0[12] >> 12)) {
            x = sp10[4] + (arg0[12] >> 12);
        } else {
            x = func_020a4524(data_02156cb0) - 1;
        }
        lim = func_020a4530(data_02156cb0);
        if (sp10[5] < lim - (arg0[12] >> 12)) {
            y = sp10[5] + (arg0[12] >> 12);
        } else {
            y = func_020a4530(data_02156cb0) - 1;
        }
        w = (sp10[4] > (arg0[12] >> 12)) ? sp10[4] - (arg0[12] >> 12) : 0;
        h = (sp10[5] > (arg0[12] >> 12)) ? sp10[5] - (arg0[12] >> 12) : 0;
        field_tile_rect_init_bounds(sp18, h & 255, w & 255, y & 255, x & 255);
        sp4[0] = data_0214ad09;
        d = data_02155224;
        collect_positions_in_query_box(d, sp54, sp18, sp4, func_02087634());
        var_r6 = 0;
        if (var_r6 < arg0[16]) {
            var_r4 = (s32)sp10;
            var_r7 = var_r6;
            do {
                func_0207b010((s32)arg0, var_r4, arg0[15] + var_r7);
                var_r6++;
                var_r7 += 2;
            } while (var_r6 < arg0[16]);
        }
        var_r7 = 0;
        if (var_r7 < func_020ef1d0(sp54)) {
            var_r4 = (s32)sp54;
            var_r6 = (s32)sp10;
            do {
                func_0207b010((s32)arg0, var_r6, func_020ef1e0(var_r4, var_r7));
                var_r7++;
            } while (var_r7 < func_020ef1d0(var_r4));
        }
        func_020ef144(sp54);
    }
    query_pos_vec_remove_current_unit(arg0 + 14);
#pragma cplusplus on
    s32 tmp = ((struct C434V *)arg0)->m4();
#pragma cplusplus reset
    if (tmp != 0) {
        spell_query_pos_register(data_02155168, arg0 + 1);
    }
}
/* Shared spell-effect base vtable slot 04: answers the query-flag getter with 0,
 * so spell_query_rebuild does not register an extra query position for a spell
 * that has no override.
 * NOTE (same execution): multiplayer_mission_base_get_item_count (main_0204503C.c) has
 * the identical constant-zero body.
 */
s32 sim_spell_base_slot_04(void) {
    return 0;
}

/*
 * Checks a candidate entity at a query position against a spell's target-side
 * filter (mode at +32, relative to the source unit at +24) and, when it has no
 * distinct parent, its distance from the cast position. Matching units are
 * recorded as targets. No other function has identical execution (no
 * look-alikes found).
 */
void spell_target_try_add(s32 arg0, s32 arg1, s32 arg2) {
 s32 same_unit_ref(s32,s32); s32 has_distinct_parent_ref(s32); s32 get_unit_board_pos(s32,s32); s32 abs_i32(s32); void spell_target_remove_unit_ref(void*,s32); void spell_target_add_unit_ref(void*,u8*);
 s32 candidate,matched,value,source,value2;
 candidate=get_entity_at_query_pos(arg2); if(!candidate)return;
 matched=0; source=get_entity_at_query_pos(arg0+24);
 if(source) {
  value2=*(s32*)(arg0+32);
  switch(value2) {
  case 0: if (*(u8*)(candidate+228)==*(u8*)(source+228)) matched=1; break;
  case 1:
   if(*(u8*)(candidate+228)==*(u8*)(source+228)) {
    value=same_unit_ref(candidate+220,arg0+24);
    value=(value==0) ? 1 : matched;
    if((u32)value > 0) matched=1;
   }
   break;
  case 2: if (*(u8*)(candidate+228)!=*(u8*)(source+228)) matched=1; break;
  }
 }
 if(!matched)return;
 if(has_distinct_parent_ref(candidate)) goto do_action;
 matched=get_unit_board_pos(candidate,0);
 value=abs_i32(*(u8*)(arg1+4)-*(u8*)(matched+4));
 value2=abs_i32(*(u8*)(arg1+5)-*(u8*)(matched+5));
 if((value+value2&65535)<=*(s32*)(arg0+48)>>12) {
  spell_target_add_unit_ref((void*)arg0,(u8*)candidate);
 } else {
  spell_target_remove_unit_ref((void*)arg0,candidate);
 }
 return;
 do_action: spell_target_remove_unit_ref((void*)arg0,candidate);
}

/*
 * Adds a unit's 2-byte selected-unit ref to a spell's target list. A unit already in
 * the list is ignored; otherwise the first slot whose selected unit has gone is reused,
 * or the embedded pair_vec is grown when no slot is free, then the post-add vtable hook
 * fires. NOTE (same execution): no byte-identical twin; spell_target_remove_unit_ref scans the same
 * vector but replaces a matched ref and calls spell_target_notify_unit_removed instead.
 */
void spell_target_add_unit_ref(void *spell, u8 *unit) {
    s32 get_selected_unit(s32);
    s32 same_unit_ref(s32, s32);
    void pair_vec_push(void *, Pair);
    void spell_target_notify_unit_added(void *, void *);
    s32 reusableSlot;
    s16 refIndex;
    s32 byteOffset;
    u8 *dst;

    reusableSlot = -1;
    refIndex = 0;
    if ((s32)M2C_FIELD(spell, s32 *, SPELL_TARGET_REF_COUNT) > 0) {
        byteOffset = refIndex;
        do {
            if (same_unit_ref((s32)(unit + SIM_ENT_UNIT_REF), M2C_FIELD(spell, s32 *, SPELL_TARGET_REFS) + byteOffset) != 0) {
                return;
            }
            if (reusableSlot == -1) {
                if (get_selected_unit(M2C_FIELD(spell, s32 *, SPELL_TARGET_REFS) + byteOffset) == 0) {
                    reusableSlot = refIndex;
                }
            }
            byteOffset += 2;
            refIndex = (s16)(refIndex + 1);
        } while ((s32)M2C_FIELD(spell, s32 *, SPELL_TARGET_REF_COUNT) > refIndex);
    }
    if (reusableSlot == -1) {
        pair_vec_push((u8 *)spell + SPELL_TARGET_PAIR_VEC, *(Pair *)(unit + SIM_ENT_UNIT_REF));
    } else {
        dst = (u8 *)(M2C_FIELD(spell, s32 *, SPELL_TARGET_REFS) + reusableSlot * 2);
        dst[0] = unit[SIM_ENT_UNIT_REF];
        dst[1] = unit[SIM_ENT_UNIT_REF + 1];
    }
    spell_target_notify_unit_added(spell, unit);
}

void spell_target_remove_unit_ref(void *spell, s32 unit) {
    void spell_target_notify_unit_removed(void *, s32);
    void *get_current_ref(void);
    s32 same_unit_ref(s32, s32);
    s32 refIndex = 0;
    s32 byteOffset;
    u8 *dst;
    u8 *currentRef;

    /*
     * Removes a unit from a spell's target list: scan the pair_vec at SPELL_TARGET_REFS,
     * and on the slot whose selected-unit ref matches the unit, overwrite that slot with
     * the current-ref placeholder and fire the post-remove hook via
     * spell_target_notify_unit_removed. NOTE (same execution): spell_target_add_unit_ref
     * walks this same vector but registers a unit (reusing a free slot or growing the
     * vector) and calls spell_target_notify_unit_added instead.
     */
    if ((s32)M2C_FIELD(spell, s32 *, SPELL_TARGET_REF_COUNT) <= 0) {
        return;
    }
    byteOffset = refIndex;
    while (1) {
        if (same_unit_ref(unit + SIM_ENT_UNIT_REF, M2C_FIELD(spell, s32 *, SPELL_TARGET_REFS) + byteOffset) != 0) {
            currentRef = get_current_ref();
            dst = (u8 *)(M2C_FIELD(spell, s32 *, SPELL_TARGET_REFS) + refIndex * 2);
            dst[0] = currentRef[0];
            dst[1] = currentRef[1];
            spell_target_notify_unit_removed(spell, unit);
            return;
        }
        refIndex++;
        byteOffset += 2;
        if (refIndex >= (s32)M2C_FIELD(spell, s32 *, SPELL_TARGET_REF_COUNT)) {
            return;
        }
    }
}

/*
 * Post-add notification for a spell's target list: ignores units whose SIM_ENT_INFO gate is
 * set, resolves the caster at SPELL_TARGET_REF, and fires vtable slot 5 with action 0 for
 * whitelisted kinds immediately, or for other kinds only when the caster's opposing team
 * does not claim the unit's team ref. NOTE (same execution): spell_target_notify_unit_removed runs the same
 * gate/team checks in one nested branch and fires slot 5 with action 1 instead of 0.
 */
void spell_target_notify_unit_added(void *spell, void *unit) {
    s32 spell_target_kind_allows_notify(void *, u8); /* kind whitelist */
    s32 team_state_contains_kind(s32, void *);
    s32 get_entity_at_query_pos(void *);
    s32 get_other_team_state(s32);
    s32 otherTeamState;
    s32 sourceUnit;

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) != 0) {
        return;
    }
    sourceUnit = get_entity_at_query_pos((u8 *)spell + SPELL_TARGET_REF);
    if (sourceUnit == 0) {
        return;
    }
    otherTeamState = get_other_team_state(sourceUnit + SIM_ENT_TEAM_REF);
    if (spell_target_kind_allows_notify(spell, *M2C_FIELD(spell, u8 **, SPELL_TARGET_KIND_PTR)) != 0) {
        #pragma cplusplus on
        ((struct Vtbl5 *)spell)->m5(0, unit);
        #pragma cplusplus reset
        return;
    }
    if (otherTeamState == 0) {
        return;
    }
    if (team_state_contains_kind(otherTeamState, (u8 *)unit + SIM_ENT_TEAM_REF) != 0) {
        return;
    }
    #pragma cplusplus on
    ((struct Vtbl5 *)spell)->m5(0, unit);
    #pragma cplusplus reset
}

/*
 * Post-replace notification for a spell's target list: the twin of
 * spell_target_notify_unit_added. Rejects units whose SIM_ENT_INFO gate byte is set,
 * resolves the caster at SPELL_TARGET_REF, and fires vtable slot 5 with action 1
 * (unit removed/replaced). Kinds accepted by the whitelist helper skip the opposing-
 * team check; other kinds fire only when the caster's opposing team does not claim
 * the unit's team ref (SIM_ENT_TEAM_REF). NOTE (same execution):
 * spell_target_notify_unit_added runs the same gate/team checks but uses early
 * returns and fires slot 5 with action 0 instead of 1.
 */
void spell_target_notify_unit_removed(void *spell, s32 unit) {
    s32 spell_target_kind_allows_notify(void *, u8); /* kind whitelist */
    s32 team_state_contains_kind(s32, void *);
    s32 get_entity_at_query_pos(void *);
    s32 get_other_team_state(s32);
    s32 otherTeamState;
    s32 sourceUnit;

    if (M2C_FIELD(M2C_FIELD(M2C_FIELD((void *)unit, void **, SIM_ENT_INFO_PTR), void **, SIM_ENT_INFO_GATE_PTR), u8 *, SIM_ENT_INFO_GATE_BYTE) != 0) {
        return;
    }
    sourceUnit = get_entity_at_query_pos((u8 *)spell + SPELL_TARGET_REF);
    if (sourceUnit == 0) {
        return;
    }
    otherTeamState = get_other_team_state(sourceUnit + SIM_ENT_TEAM_REF);
    if (spell_target_kind_allows_notify(spell, *M2C_FIELD(spell, u8 **, SPELL_TARGET_KIND_PTR)) == 0) {
        if (otherTeamState == 0) {
            return;
        }
        if (team_state_contains_kind(otherTeamState, (u8 *)unit + SIM_ENT_TEAM_REF) != 0) {
            return;
        }
    }
    #pragma cplusplus on
    ((struct Vtbl5 *)spell)->m5(1, (void *)unit);
    #pragma cplusplus reset
}

/* Returns 1 when a spell target kind is whitelisted for the post-add/remove notification
 * hook (kinds 0..9, 17, 19 and 24), 0 otherwise. NOTE (same execution): no byte-identical
 * twin; display_object_uses_secondary_list is a different bitmask/range check. */
s32 spell_target_kind_allows_notify(void *spell, u8 kind) {
    s32 allowed = 1;
    s32 whitelisted;
    u32 bit;
    if ((s32)kind <= SPELL_TARGET_KIND_ALLOW_LOW_MAX) return allowed;
    bit = (u32)kind - SPELL_TARGET_KIND_ALLOW_HIGH_BASE;
    whitelisted = 0;
    if (bit <= SPELL_TARGET_KIND_ALLOW_HIGH_SPAN) {
        bit = (u32)allowed << bit;
        if (bit & SPELL_TARGET_KIND_ALLOW_HIGH_MASK) whitelisted = allowed;
    }
    if (whitelisted == 0) allowed = 0;
    return allowed;
}

/*
 * Returns 1 when the target board tile lies within the range of the entity at
 * the spell's target tile: the entity ref at spell+24 must be nonzero, its board
 * position is compared to the target with Manhattan distance (abs dx + abs dy,
 * truncated to u16) against the range read from the spell's unit definition.
 * NOTE (same execution): no byte-identical twin is known; spell_target_within_range
 * is a separate fixed-point squared-distance check, not this gate.
 */
s32 spell_target_in_range(void *spell, ByteBoardPos *targetPos) {
    u32 get_unit_range(s32);
    s32 get_unit_board_pos(s32, s32);
    s32 get_entity_at_query_pos(void *);
    void copy_byte_board_pos(void *, void *);
    s32 abs_i32(s32);
    ByteBoardPos entityPos;
    s32 entity;
    s32 dx;
    u32 range;

    entity = get_entity_at_query_pos((u8 *)spell + SPELL_TARGET_POS);
    if (entity != 0) {
        range = get_unit_range(*(s32 *)((u8 *)spell + SPELL_RANGE_UNIT_DEF));
        copy_byte_board_pos(&entityPos, (void *)get_unit_board_pos(entity, 0));
        dx = abs_i32((s32)entityPos.x - (s32)targetPos->x);
        if (range >= (u32)(u16)(dx + abs_i32((s32)entityPos.y - (s32)targetPos->y))) {
            return 1;
        }
    }
    return 0;
}

void spell_target_pool_create(void) {
    /* Allocate the spell-target pool effect, install its vtable through
     * spell_target_pool_init when the allocation succeeds, then cache the
     * handle in the global singleton. NOTE (same execution):
     * magic_influence_pool_create, field_manager_create and func_02086be8
     * allocate-and-init their singleton with this same sequence (different
     * object sizes and task ids). */
    s32 effect_alloc(s32, void *, s32);
    M2C_UNK **spell_target_pool_init(M2C_UNK **);
    extern M2C_UNK g_spell_effect_alloc_tag;
    extern s32 g_spell_target_pool;
    s32 pool;

    pool = effect_alloc(SPELL_TARGET_POOL_ALLOC_SIZE, &g_spell_effect_alloc_tag, SPELL_TARGET_POOL_ALLOC_ID);
    if (pool != 0) {
        pool = (s32)spell_target_pool_init((M2C_UNK **)pool);
    }
    g_spell_target_pool = pool;
}

void spell_target_pool_destroy(void) {
    extern s32 g_spell_target_pool;
    /* Calls the pool object's virtual destructor (vtable slot 1, sim_spell_pool_slot_01),
     * which frees its arrays and effect block, then clears the global singleton handle.
     * NOTE (same execution): entity_manager_destroy, spell_source_tracker_release,
     * func_0207ce00 (magic-influence pool), func_02075ed0 and sim_active_simulation_destroy destroy
     * and clear their own singleton the same way. */
    if (g_spell_target_pool != 0) {
        ((void (*)(s32))(*(s32 **)g_spell_target_pool)[SPELL_POOL_VTABLE_DESTROY])(g_spell_target_pool);
    }
    g_spell_target_pool = 0;
}

/* Initialise the spell-target pool effect: set up its embedded gfx-list container,
 * then install the spell-pool vtable so its slots manage the container and effects.
 * NOTE (same execution): magic_influence_pool_init (main_0207CBD8.c) runs this exact
 * base-then-replace-vtable sequence, only with its own vtable. */
M2C_UNK **spell_target_pool_init(M2C_UNK **pool) {
    M2C_UNK gfx_list_container_init();
    extern M2C_UNK sim_spell_pool_vtable;

    gfx_list_container_init();
    *pool = &sim_spell_pool_vtable;
    return pool;
}

/* Spell-target pool vtable slot 0 (reset in place, no free): reinstall the
 * spell-pool vtable, release the items held by the pool's embedded gfx-list
 * container (the no-argument call leaves the pool pointer in r0), then clear
 * its effect/queue/generation arrays. NOTE (same execution):
 * sim_magic_influence_pool_slot_00 (main_0207CBD8.c) runs this exact
 * restore/release/destroy sequence with a different vtable; slot 01
 * (sim_spell_pool_slot_01) is the same teardown plus the closing effect_free. */
M2C_UNK **sim_spell_pool_slot_00(M2C_UNK **pool) {
    M2C_UNK sim_pool_destroy_embedded_arrays(M2C_UNK **);
    M2C_UNK gfx_list_container_release_items();
    extern M2C_UNK sim_spell_pool_vtable;
    *pool = &sim_spell_pool_vtable;
    gfx_list_container_release_items();
    sim_pool_destroy_embedded_arrays(pool);
    return pool;
}

/* Deleting destructor for the spell-target pool (vtable slot 01): restore the
 * spell-pool vtable, release the gfx lists in the pool's embedded container (the
 * no-argument call leaves the pool pointer in r0), destroy its index/queue/generation
 * arrays, then free the pool block. NOTE (same execution): sim_spell_pool_slot_00
 * runs the same teardown without the final effect_free; sim_magic_influence_pool_slot_01,
 * sim_tracking_spell_slot_01 and sim_teleport_spell_slot_01 share this exact sequence. */
M2C_UNK **sim_spell_pool_slot_01(M2C_UNK **pool) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK sim_pool_destroy_embedded_arrays(M2C_UNK **);
    M2C_UNK gfx_list_container_release_items();
    extern M2C_UNK sim_spell_pool_vtable;

    *pool = &sim_spell_pool_vtable;
    gfx_list_container_release_items();
    sim_pool_destroy_embedded_arrays(pool);
    effect_free(pool);
    return pool;
}

#pragma cplusplus on
/* Spell-target pool vtable slot 2: release the damage-spell effect passed as the
 * second argument through its virtual release hook (slot 1), ignoring the pool
 * pointer; a null effect is left alone. NOTE (same execution):
 * sim_entity_pool_slot_02 and sim_magic_influence_pool_slot_02 guard their object
 * argument and invoke its slot-1 virtual destructor with the same body. */
extern "C" void spell_pool_release_target(void *pool, void *target) {
    struct C434V *obj = (struct C434V *)target;
    if (obj != NULL) {
        obj->m1();
    }
}
#pragma cplusplus off

/* Spell-target pool vtable slot 3: return the address of a pooled damage-spell
 * effect's two-byte (slot, generation) board ref at +4; the pool pointer is unused.
 * NOTE (same execution): sim_magic_influence_pool_slot_03 (main_0207CBD8.c) and
 * sim_entity_pool_slot_03 (main_0205C374.c, ref at +220) are the same accessor
 * for their own pools. */
s32 sim_spell_pool_slot_03(s32 pool, s32 item) {
    return item + SPELL_TARGET_FX_REF_PAIR;
}

/* Per-frame walk of the spell-target pool: vtable slot 3 (sim_damage_spell_slot_03)
 * ticks every non-null target, then slot 1 (sim_damage_spell_slot_01) releases those
 * whose finished flag at +16 was raised by spell_mark_finished. No byte-identical twin
 * exists: magic_influence_pool_reap_released walks the magic-influence pool with only the release pass. */
void spell_target_pool_frame_update(void) {
    extern s32 g_spell_target_pool;
    s32 i;
    s32 byteOffset;
    void *pool;
    s32 count;

    i = 0;
    pool = (void *)g_spell_target_pool;
    count = *(s32 *)((u8 *)pool + SPELL_TARGET_POOL_COUNT);
    if (count > 0) {
        byteOffset = 0;
        do {
            void *target = *(void **)((u8 *)(*(void **)((u8 *)pool + SPELL_TARGET_POOL_ENTRIES)) + byteOffset);
            if (target != NULL) {
                ((void (*)(void *))*(void **)(*(void ***)target + DAMAGE_SPELL_SLOT_TICK))(target);
            }
            pool = (void *)g_spell_target_pool;
            i++;
            count = *(s32 *)((u8 *)pool + SPELL_TARGET_POOL_COUNT);
            byteOffset += 4;
        } while (i < count);
    }

    pool = (void *)g_spell_target_pool;
    count = *(s32 *)((u8 *)pool + SPELL_TARGET_POOL_COUNT);
    i = 0;
    if (count <= 0) return;
    {
        void *poolAddr = &g_spell_target_pool;
        byteOffset = 0;
        do {
            void *target = *(void **)((u8 *)(*(void **)((u8 *)pool + SPELL_TARGET_POOL_ENTRIES)) + byteOffset);
            if (target != NULL && *(u8 *)((u8 *)target + SPELL_FINISHED_FLAG) != 0 && target != NULL) {
                ((void (*)(void *))*(void **)(*(void ***)target + DAMAGE_SPELL_SLOT_RELEASE))(target);
            }
            pool = *(void **)poolAddr;
            i++;
            count = *(s32 *)((u8 *)pool + SPELL_TARGET_POOL_COUNT);
            byteOffset += 4;
        } while (i < count);
    }
}

/* Resolves a two-byte (slot, generation) ref to its damage-spell effect: rejects an
 * out-of-range slot or a stale generation byte (+5), otherwise returns the effect.
 * The `pool` argument is vestigial — the global is used directly. Same execution:
 * magic_influence_pool_find is the identical lookup against g_magic_influence_pool. */
void *spell_target_pool_find(void *pool, u8 *ref) {
    extern s32 g_spell_target_pool;
    void *arr;
    void *effect;
    u8 idx;

    idx = ref[0];
    arr = (void *)g_spell_target_pool;
    if ((s32) idx >= M2C_FIELD(arr, s32 *, SPELL_TARGET_POOL_COUNT)) {
        return NULL;
    }
    effect = M2C_FIELD(M2C_FIELD(arr, void **, SPELL_TARGET_POOL_ENTRIES), void **, (s32) idx * 4);
    if (effect != NULL) {
        if (M2C_FIELD(effect, u8 *, SPELL_TARGET_FX_REF_GENERATION) == ref[1]) {
            return effect;
        }
    }
    return NULL;
}

s32 spell_target_check_self_cast(M2C_UNK casterRef, M2C_UNK queryPos, M2C_UNK spell) {
    s32 spell_target_check_range(M2C_UNK, s32, M2C_UNK, M2C_UNK *);
    s32 get_selectable_unit_at_queried_pos(M2C_UNK);
    s32 sentinelDistSq;
    s32 unit;
    s32 result;

    /* Validates a self-cast spell target: resolve the selectable unit at the query
       position and run the spell's range/cost gate with a fixed -4096 sentinel
       distance, so the range check always passes (the caster targets itself).
       Returns 0 when no selectable unit is at the query pos or the gate rejects.
       NOTE (same execution): no byte-identical twin; siblings
       spell_target_check_board_pos and spell_target_check_unit call the same gate
       but resolve the target differently (squared board distance, or two query
       positions plus the category-capacity rule). */
    result = 0;
    unit = get_selectable_unit_at_queried_pos(queryPos);
    if (unit != 0) {
        sentinelDistSq = -4096;
        result = spell_target_check_range(casterRef, unit, spell, &sentinelDistSq);
    }
    return result;
}

s32 spell_target_check_board_pos(M2C_UNK casterRef, M2C_UNK unitQueryPos, M2C_UNK spell, M2C_UNK targetBoardPos) {
    s32 spell_target_check_range(M2C_UNK, s32, M2C_UNK, M2C_UNK *);
    s32 get_unit_board_pos(s32, M2C_UNK);
    M2C_UNK board_pos_distance_sq(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK distanceSq;
    s32 unitAtQueryPos;
    s32 result;

    /* Validates a spell target given as a raw board position: resolve the unit at
       the queried position, square the distance from its board tile to that target
       board position, then run the spell's range/cost gate. Returns 0 when no unit
       is at the query pos or the gate rejects the target. NOTE (same execution):
       no byte-identical twin; spell_target_check_self_cast and spell_target_check_unit
       call the same gate but resolve the target differently (fixed -4096 distance,
       or two query positions plus the category-capacity rule). */
    result = 0;
    unitAtQueryPos = get_selectable_unit_at_queried_pos(unitQueryPos);
    if (unitAtQueryPos != 0) {
        board_pos_distance_sq(&distanceSq, get_unit_board_pos(unitAtQueryPos, 1), targetBoardPos);
        result = spell_target_check_range(casterRef, unitAtQueryPos, spell, &distanceSq);
    }
    return result;
}

/*
 * Validates a spell cast from the unit at sourceQueryPos against the unit at
 * targetQueryPos: resolve both units, apply the mode-32 / category-6 capacity
 * rule on buildable maps, then check the squared board distance against the
 * caster's range. No other function has byte-identical execution (the sibling
 * validators spell_target_check_board_pos and spell_target_check_self_cast resolve the target differently).
 */
s32 spell_target_check_unit(M2C_UNK casterRef, M2C_UNK sourceQueryPos, u8 *spell, M2C_UNK targetQueryPos) {
    s32 spell_target_check_range(M2C_UNK, s32, M2C_UNK, M2C_UNK *);
    s32 get_selectable_unit_at_queried_pos(M2C_UNK);
    s32 get_unit_board_pos(s32, M2C_UNK);
    M2C_UNK board_pos_distance_sq(M2C_UNK *, s32, M2C_UNK);
    void *script_info_menu_get_active();
    s32 ai_team_count_units_in_category(s32, M2C_UNK, M2C_UNK);
    s32 inventory_count_unlocked(s32);
    s32 sim_dir_effect_get(void *);
    M2C_UNK distanceSq;
    s32 sourceUnit;
    s32 targetUnit;
    s32 result;
    s32 targetBoardPos;
    s32 teamState;

    result = 0;
    sourceUnit = get_selectable_unit_at_queried_pos(sourceQueryPos);
    if (sourceUnit == 0) {
        goto fail;
    }
    targetUnit = get_selectable_unit_at_queried_pos(targetQueryPos);
    if (targetUnit == 0) {
        goto fail;
    }
    result = get_unit_board_pos(sourceUnit, 1);
    targetBoardPos = get_unit_board_pos(targetUnit, 1);
    if (spell[0] == SPELL_TARGET_MODE_CAT6 && M2C_FIELD(M2C_FIELD(M2C_FIELD(targetUnit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == SPELL_TARGET_CAT_ALT && M2C_FIELD(script_info_menu_get_active(), s32 *, 12) != 0) {
        teamState = sim_dir_effect_get((u8 *)sourceUnit + SIM_ENT_TEAM_REF);
        if (teamState != 0) {
            targetUnit = ai_team_count_units_in_category(teamState, SPELL_TARGET_CAT_ALT, 0);
            if (inventory_count_unlocked(teamState) <= targetUnit) {
                return 0;
            }
        }
    }
    board_pos_distance_sq(&distanceSq, result, targetBoardPos);
    result = spell_target_check_range(casterRef, sourceUnit, spell, &distanceSq);
fail:
    return result;
}

/* Range/cost gate for a spell target: zero-cost spells and casters with an
 * uncapped magic resource always pass; otherwise reject units with a nonzero
 * category, targets beyond the spell's range, or casters that cannot afford the
 * cost, and spend that cost from the caster's current magic resource on success.
 * NOTE (same execution): spell_target_check_self_cast and
 * spell_target_check_board_pos call this same gate but resolve their target
 * differently; no byte-identical twin of the whole routine exists. */
s32 spell_target_check_range(M2C_UNK casterRef, s32 casterUnit, M2C_UNK spell, M2C_UNK *distanceSq) {
    void sim_unit_set_current_magic(s32, u16);
    s32 spell_target_within_range(M2C_UNK, M2C_UNK, M2C_UNK);
    void *infoDetail;
    u16 currentMagic;
    s32 magicCost;

    if (M2C_FIELD(spell, s32 *, SPELL_MAGIC_COST) == 0 || (infoDetail = *(void **)(*(s32 *)((s8 *)casterUnit + SIM_ENT_UNIT_INFO) + SIM_ENT_UNIT_INFO_DETAIL), M2C_FIELD(infoDetail, u16 *, UNIT_INFO_MAX_MAGIC) == UNIT_INFO_MAGIC_UNLIMITED)) {
        return 1;
    }
    if (M2C_FIELD(infoDetail, u8 *, SIM_ENT_UNIT_CATEGORY) != 0) {
        goto fail;
    }
    if (spell_target_within_range(casterRef, spell, (M2C_UNK)distanceSq) == 0) {
        goto fail;
    }
    currentMagic = M2C_FIELD(casterUnit, u16 *, SIM_ENT_CUR_MAGIC);
    magicCost = M2C_FIELD(spell, s32 *, SPELL_MAGIC_COST);
    if (currentMagic <= (u16)magicCost) {
        goto fail;
    }
    sim_unit_set_current_magic(casterUnit, currentMagic - (u16)magicCost);
    return 1;
fail:
    return 0;
}

/* Squared-distance range gate for a spell target: squares the range read from the
 * spell, converts it to Q12 with FX_SHIFT and lets fx_less_equal compare that
 * squared range against the Q12 squared distance at distanceSqPtr (its comparison
 * result is the routine's return value). The caster reference is unused.
 * NOTE (same execution): no byte-identical twin; spell_target_in_range checks
 * Manhattan distance instead. */
s32 spell_target_within_range(M2C_UNK casterRef, M2C_UNK spell, M2C_UNK distanceSqPtr) {
    u32 get_unit_range(M2C_UNK);
    void fx_less_equal(M2C_UNK, u32 *);
    u32 rangeSqFx[2];
    u32 range;

    range = get_unit_range(spell);
    rangeSqFx[0] = (range * get_unit_range(spell)) << FX_SHIFT;
    fx_less_equal(distanceSqPtr, rangeSqFx);
}

void spell_target_try_add_at_board_pos(Pair *outTarget, s32 casterRef, s32 targetPos, u8 *spell, s32 finderParam) {
    void *get_current_query_pair(void);
    s32 pool_reserve_ref(s32, Pair *);
    void spell_target_create_effect(s32, Pair *, s32, u8 *);
    s32 spell_target_pool_find_or_current(Pair *);
    void damage_spell_target_init_board_pos(s32, s32, u8, s32);
    extern s32 g_spell_target_pool;
    u8 damageKind;
    Pair target;
    s32 effectRef;

    /* Register a spell target given as a raw board position: validate it, reserve a
     * slot in g_spell_target_pool, build the spell effect and configure its damage
     * target (finderParam plus the spell's damage-kind byte), then write the target
     * pair to outTarget. get_current_query_pair supplies the default pair, pool_reserve_ref
     * reserves the pool slot, spell_target_create_effect creates the type-specific effect and
     * spell_target_pool_find_or_current resolves its ref. NOTE (same execution): no byte-identical twin;
     * siblings spell_target_try_add_unit (two-unit validation) and spell_target_try_add_self_cast (self-cast) share
     * this skeleton but use different validators and damage-effect initialisers. */
    damageKind = spell[7];
    target = *(Pair *)get_current_query_pair();
    if (spell_target_check_board_pos(casterRef, targetPos, (s32)spell, finderParam) != 0 && pool_reserve_ref(g_spell_target_pool, &target) != 0) {
        spell_target_create_effect(casterRef, &target, targetPos, spell);
        effectRef = spell_target_pool_find_or_current(&target);
        if (effectRef != 0) {
            damage_spell_target_init_board_pos(effectRef, finderParam, damageKind, 255);
        }
    }
    *outTarget = target;
}

void spell_target_try_add_unit(Pair *outTarget, s32 casterRef, s32 sourceQueryPos, u8 *spell, s32 targetQueryPos) {
    void *get_current_query_pair(void);
    s32 spell_target_check_unit(s32, s32, u8 *, s32);
    s32 pool_reserve_ref(s32, Pair *);
    void spell_target_create_effect(s32, Pair *, s32, u8 *);
    s32 spell_target_pool_find_or_current(Pair *);
    void damage_spell_target_init_single(s32, s32);
    extern s32 g_spell_target_pool;
    Pair target;
    s32 effectRef;

    /* Register a single-unit spell target from a source and a target query position:
     * validate both units with spell_target_check_unit, reserve a slot in
     * g_spell_target_pool, build the type-specific effect and configure its damage
     * target as DMG_TARGET_SINGLE at the target query position, then write the target
     * pair to outTarget. get_current_query_pair supplies the default pair, pool_reserve_ref
     * reserves the pool slot, spell_target_create_effect creates the effect and spell_target_pool_find_or_current
     * resolves its ref. NOTE (same execution): no byte-identical twin; siblings
     * spell_target_try_add_at_board_pos and spell_target_try_add_self_cast share this
     * skeleton but use different validators and damage-effect initialisers. */
    target = *(Pair *)get_current_query_pair();
    if (spell_target_check_unit(casterRef, sourceQueryPos, spell, targetQueryPos) != 0 && pool_reserve_ref(g_spell_target_pool, &target) != 0) {
        spell_target_create_effect(casterRef, &target, sourceQueryPos, spell);
        effectRef = spell_target_pool_find_or_current(&target);
        if (effectRef != 0) {
            damage_spell_target_init_single(effectRef, targetQueryPos);
        }
    }
    *outTarget = target;
}

/* Register a spell target in self-cast mode (no finder parameter): check that a
 * selectable unit sits at the query position, reserve a slot in g_spell_target_pool,
 * build the type-specific effect and configure its damage target, then write the
 * target pair to outTarget. get_current_query_pair supplies the default pair, pool_reserve_ref
 * reserves the pool slot, spell_target_create_effect creates the type-specific effect and
 * spell_target_pool_find_or_current resolves its ref. NOTE (same execution): no byte-identical twin;
 * siblings spell_target_try_add_at_board_pos and spell_target_try_add_unit share this skeleton
 * but use different validators and damage-effect initialisers. */
void spell_target_try_add_self_cast(Pair *outTarget, s32 casterRef, s32 queryPos, u8 *spell) {
    void *get_current_query_pair(void);
    s32 pool_reserve_ref(s32, Pair *);
    void spell_target_create_effect(s32, Pair *, s32, u8 *);
    s32 spell_target_pool_find_or_current(Pair *);
    void damage_spell_target_init_query_pos(s32, s32, u8, s32);
    extern s32 g_spell_target_pool;
    u8 damageKind;
    Pair target;
    s32 effectRef;

    damageKind = spell[7];
    target = *(Pair *)get_current_query_pair();
    if (spell_target_check_self_cast(casterRef, queryPos, (s32)spell) != 0 && pool_reserve_ref(g_spell_target_pool, &target) != 0) {
        spell_target_create_effect(casterRef, &target, queryPos, spell);
        effectRef = spell_target_pool_find_or_current(&target);
        if (effectRef != 0) {
            damage_spell_target_init_query_pos(effectRef, queryPos, damageKind, 255);
        }
    }
    *outTarget = target;
}

/* Register a spell target from the current query ref: reserve a two-byte ref in
 * g_spell_target_pool, create a damage-spell target effect at the ref's slot and
 * configure it as a query-position target with the spell's damage kind, then write
 * the ref to outTarget. The passed-in pool argument is unused (the global is read
 * directly). NOTE (same execution): no byte-identical twin; the spell_target_try_add_*
 * siblings run the same ref/create/configure skeleton with a validator step. */
void spell_target_register(Pair *outTarget, s32 pool, s32 queryPos, u8 *spell) {
    void *get_current_query_pair(void);
    s32 pool_reserve_ref(s32, Pair *);
    s32 damage_spell_target_create(Pair *, s32, u8 *);
    s32 spell_target_pool_find_or_current(Pair *);
    void damage_spell_target_init_query_pos(s32, s32, u8, s32);
    extern s32 g_spell_target_pool;
    u8 damageKind;
    Pair target;
    s32 effectRef;

    damageKind = spell[SPELL_STAT_DAMAGE_KIND];
    target = *(Pair *)get_current_query_pair();
    if (pool_reserve_ref(g_spell_target_pool, &target) != 0) {
        *(s32 *)(*(s32 *)(g_spell_target_pool + SPELL_TARGET_POOL_ENTRIES) + (target.b0 << 2)) = damage_spell_target_create(&target, queryPos, spell);
    }
    effectRef = spell_target_pool_find_or_current(&target);
    if (effectRef != 0) {
        damage_spell_target_init_query_pos(effectRef, queryPos, damageKind, SPELL_STAT_RANGE_UNSET);
    }
    *outTarget = target;
}

/* Thunk for unit-kind message index 2: registers a self-cast spell target using
 * unit-stats entry 2 (the "msg2" spell-stat descriptor) by forwarding the three
 * arguments to spell_target_try_add_self_cast. NOTE (same execution): the sibling
 * spell_target_try_add_self_cast_msg1 is the same thunk with stats entry 1; neither
 * has a byte-identical twin. */
void spell_target_try_add_self_cast_msg2(M2C_UNK outTarget, M2C_UNK casterRef, M2C_UNK queryPos) {
    s32 get_unit_stats_entry(M2C_UNK);
    void spell_target_try_add_self_cast(Pair *, s32, s32, u8 *);
    spell_target_try_add_self_cast((Pair *)outTarget, (s32)casterRef, (s32)queryPos, (u8 *)get_unit_stats_entry(2));
}

void spell_target_try_add_self_cast_msg1(void *outTarget, s32 casterRef, s32 queryPos) {
    s32 get_unit_stats_entry(M2C_UNK);
    void spell_target_try_add_self_cast(Pair *, s32, s32, u8 *);

    /* Register a self-cast spell target using unit-stats entry 1 (the "msg1"
     * spell-stat descriptor) by forwarding the three arguments to
     * spell_target_try_add_self_cast. NOTE (same execution): the sibling
     * spell_target_try_add_self_cast_msg2 is the same thunk with stats entry 2;
     * neither has a byte-identical twin. */
    spell_target_try_add_self_cast((Pair *)outTarget, (s32)casterRef, (s32)queryPos, (u8 *)get_unit_stats_entry(SPELL_STAT_MSG1_ENTRY));
}

