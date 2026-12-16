/* 56 functions from 0x0207CBD8 to 0x0207DB24 (main), found by ds-decomp. */
#include "common.h"

typedef Vec2b Pair;  /* board reference pair (x/y) */

#pragma cplusplus on
/* Minimal interface for an item held by the magic-influence pool: the pool's
 * slot-2 callback null-checks the item and calls virtual slot 1 to release it. */
struct MagicInfluencePoolItem {
    virtual void m0();
    virtual void m1();  /* vtable slot 1: release this pooled item */
};
#pragma cplusplus off

/* Base of every magic-influence effect (stat-buff and upgrade marker). Derived
 * initialisers call magic_influence_base_init, then replace the vtable at +0 and
 * fill their own fields from +20 on. */
typedef struct {
    void *vtable;         /* +0: effect vtable */
    Pair refPair;         /* +4: board ref this effect was created for */
    u8 unk6[2];           /* +6: padding */
    s32 kind;             /* +8: MAGIC_INFLUENCE_FX_STAT_BUF / FX_UPGRADE */
    u8 releasedFlag;      /* +12: MAGIC_INFLUENCE_RELEASED_FLAG */
    u8 unkD[3];           /* +13: padding */
    s32 particleFxId;     /* +16: attached particle effect id, -1 when none */
} MagicInfluenceBase;

M2C_UNK effect_free(s32);
void sim_magic_influence_clear_particle_param(void *);
void pool_release_ref(s32, void *);
M2C_UNK **sim_magic_influence_fx_release(void *);
s32 field_dir_grid_construct(s32);
s32 field_dir_grid_destroy(s32);
void field_direction_grid_init(void *, s32, s32, s32, s32);
s32 field_direction_grid_at(s32, s32);
extern s32 g_field_query_params;
s32 board_pos_within_floor(void *);

/* Per-frame state machine for the tracking spell: tick 0 finds the queried unit,
 * marks its hint and spawns the tracking-cursor effect, tick 1 counts the timer
 * down then destroys the cursor and clears the unit hint, tick 2 is idle.
 * NOTE (same execution): sim_hot_wire_spell_slot_03 runs the same three-state
 * skeleton (both call sim_spell_base_slot_03) and the tracking/hot-wire
 * set-query-pair helpers are byte-identical. */
void sim_tracking_spell_slot_03(void *spell) {
    void *effect_find_by_id();
    s32 effect_create_from_factory(M2C_UNK, void *, s32 *);
    M2C_UNK set_unit_hint_and_update(s32, s32);
    M2C_UNK sim_spell_base_slot_03(void *);
    s32 get_entity_at_queried_pos(void *);
    M2C_UNK tracking_effect_set_query_pair(void *, void *);
    s32 fxParam;
    s32 targetUnit;
    void **fx;

    M2C_FIELD(spell, s32 *, TRACKING_SPELL_TIMER) -= 1;
    switch (M2C_FIELD(spell, s32 *, TRACKING_SPELL_STATE)) {
    case 0:
        targetUnit = get_entity_at_queried_pos((u8 *)spell + TRACKING_SPELL_QUERY_POS);
        if (targetUnit != 0) {
            set_unit_hint_and_update(targetUnit, 1);
            fxParam = 0;
            M2C_FIELD(spell, s32 *, TRACKING_SPELL_FX_ID) = effect_create_from_factory(TRACKING_SPELL_FX_KIND, (u8 *)spell + TRACKING_SPELL_TARGET_POS, &fxParam);
            fx = effect_find_by_id();
            if (fx != NULL) {
                tracking_effect_set_query_pair(fx, (u8 *)spell + TRACKING_SPELL_QUERY_POS);
            }
            M2C_FIELD(spell, s32 *, TRACKING_SPELL_STATE) = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(spell, s32 *, TRACKING_SPELL_TIMER) <= 0) {
            fx = effect_find_by_id(M2C_FIELD(spell, s32 *, TRACKING_SPELL_FX_ID));
            if (fx != NULL) {
                (*(void (**)(void *))(*(s32 *)fx + EFFECT_VTABLE_DESTROY))(fx);
            }
            targetUnit = get_entity_at_queried_pos((u8 *)spell + TRACKING_SPELL_QUERY_POS);
            if (targetUnit != 0) {
                set_unit_hint_and_update(targetUnit, 0);
            }
            M2C_FIELD(spell, s32 *, TRACKING_SPELL_SUBSTATE) = 0;
            M2C_FIELD(spell, s32 *, TRACKING_SPELL_STATE) = 2;
        }
        break;
    case 2:
        break;
    }
    sim_spell_base_slot_03(spell);
}

/* Construct the shared base of a magic-influence effect: install the base vtable,
 * copy the board ref pair, record the effect kind, leave the released flag clear and
 * start with no particle effect attached. NOTE (same execution):
 * stat_buf_magic_influence_init and upgrade_magic_influence_init both call this first
 * with kind 0 or 1, then install their own vtable and derived fields. */
void magic_influence_base_init(MagicInfluenceBase *self, Pair *refPair, s32 kind) {
    extern M2C_UNK sim_magic_influence_base_vtable;
    self->vtable = &sim_magic_influence_base_vtable;
    self->refPair = *refPair;
    self->kind = kind;
    self->releasedFlag = 0;
    self->particleFxId = -1;
}

/* Vtable slot 0 of the magic-influence base: reinstall the base vtable, hand this
 * effect's captured ref pair back to the global influence pool and clear the
 * particle target param. NOTE (same execution): sim_magic_influence_fx_release runs
 * this exact sequence; sim_magic_influence_base_slot_01 adds effect_free on top. */
M2C_UNK **sim_magic_influence_base_slot_00(M2C_UNK **self) {
    extern M2C_UNK sim_magic_influence_base_vtable;
    extern s32 g_magic_influence_pool;

    *self = &sim_magic_influence_base_vtable;
    pool_release_ref(g_magic_influence_pool, (void *)((s8 *)self + MAGIC_INFLUENCE_FX_REF_PAIR));
    sim_magic_influence_clear_particle_param(self);
    return self;
}

M2C_UNK **sim_magic_influence_base_slot_01(M2C_UNK **self) {
    extern M2C_UNK sim_magic_influence_base_vtable;
    extern s32 g_magic_influence_pool;
    /* Vtable slot 1 of the magic-influence base: reinstall the base vtable, hand this
     * effect's captured ref pair back to the global influence pool, clear its particle
     * target param, then free the effect. NOTE (same execution):
     * sim_magic_influence_base_slot_00 and sim_magic_influence_fx_release run the same prefix without
     * effect_free; sim_spell_base_slot_01 shares the skeleton with a different vtable
     * and target-ref teardown. */
    *self = &sim_magic_influence_base_vtable;
    pool_release_ref(g_magic_influence_pool, (void *)((s8 *)self + MAGIC_INFLUENCE_FX_REF_PAIR));
    sim_magic_influence_clear_particle_param(self);
    effect_free((s32)self);
    return self;
}

/* Tears down a derived magic-influence effect (stat buff or upgrade marker):
 * reinstall the base vtable, return the captured board-ref pair to the global
 * influence pool, and clear the particle param the effect was targeting. The
 * derived slot_00/slot_01 handlers call this first and the latter then frees.
 * NOTE (same execution): sim_magic_influence_base_slot_00 is this exact sequence
 * with a differently spelled parameter; the derived slot_01 handlers add
 * effect_free on top of this same prefix. */
M2C_UNK **sim_magic_influence_fx_release(void *fx) {
    extern M2C_UNK sim_magic_influence_base_vtable;
    extern s32 g_magic_influence_pool;

    *(M2C_UNK **)fx = &sim_magic_influence_base_vtable;
    pool_release_ref(g_magic_influence_pool, (void *)((s8 *)fx + MAGIC_INFLUENCE_FX_REF_PAIR));
    sim_magic_influence_clear_particle_param(fx);
    return (M2C_UNK **)fx;
}

/* Clear the particle param of the particle effect attached to this magic-influence
 * component: look the effect up by its cached id and set its status-32 pass-through
 * flag to -1; an unknown id is ignored. NOTE (same execution):
 * particle_effect_finish_by_id (main_0205D290.c) runs the same find-then-set-param
 * shape (it passes value 0 instead of -1). */
void sim_magic_influence_clear_particle_param(void *fx) {
    s32 particle_effect_find_by_id(s32);
    M2C_UNK particle_effect_set_param(s32, M2C_UNK, M2C_UNK);
    s32 effect;

    effect = particle_effect_find_by_id(M2C_FIELD(fx, s32 *, MAGIC_INFLUENCE_FX_PARTICLE_ID));
    if (effect == 0) {
        return;
    }
    particle_effect_set_param(effect, PEP_STATUS_32, -1);
}

M2C_UNK **magic_influence_pool_init(M2C_UNK **);
/* Allocate and construct the magic-influence reference pool and cache its handle in
 * g_magic_influence_pool; a failed allocation leaves a null pool. NOTE (same execution):
 * entity_manager_create, field_manager_create and spell_target_pool_create build their
 * own singletons with this same allocate/construct/store skeleton. */
void magic_influence_pool_create(void) {
    s32 effect_alloc(s32, void *, s32);
    extern M2C_UNK g_magic_influence_effect_tag;
    extern s32 g_magic_influence_pool;
    s32 pool;

    pool = effect_alloc(MAGIC_INFLUENCE_POOL_ALLOC_SIZE, &g_magic_influence_effect_tag, MAGIC_INFLUENCE_POOL_EFFECT_ID);
    if (pool != 0) {
        pool = (s32)magic_influence_pool_init((M2C_UNK **)pool);
    }
    g_magic_influence_pool = pool;
}

void magic_influence_pool_destroy(void) {
    /* Simulation teardown: destroy the global magic-influence pool through its
     * vtable slot 1 if it is live, then clear the global slot.
     * NOTE (same execution): spell_source_tracker_release, func_0207b4b8 and
     * sim_active_simulation_destroy destroy-and-clear their own singleton with this same body. */
    extern s32 g_magic_influence_pool;

    if (g_magic_influence_pool != 0) {
        ((void (*)(s32))(*(s32 **)g_magic_influence_pool)[MAGIC_INFLUENCE_POOL_VT_DESTROY])(g_magic_influence_pool);
    }
    g_magic_influence_pool = 0;
}

/* Initialise the magic-influence pool effect: set up its embedded gfx-list container,
 * then install the pool vtable so its slots manage the container and effect array.
 * NOTE (same execution): movie_xfer_functor_init and sim_event_base_init install a fresh vtable
 * after an allocator/container setup with this exact three-statement sequence. */
M2C_UNK **magic_influence_pool_init(M2C_UNK **pool) {
    M2C_UNK gfx_list_container_init();
    extern M2C_UNK sim_magic_influence_pool_vtable;

    gfx_list_container_init();
    *pool = &sim_magic_influence_pool_vtable;
    return pool;
}

M2C_UNK **sim_magic_influence_pool_slot_00(M2C_UNK **pool) {
    M2C_UNK sim_pool_destroy_embedded_arrays(M2C_UNK **);
    M2C_UNK gfx_list_container_release_items();
    extern M2C_UNK sim_magic_influence_pool_vtable;

    /* Vtable slot 00 (non-deleting destructor) of the magic-influence pool effect:
     * restore the pool vtable, release the items of its embedded gfx-list container and
     * destroy its embedded u8/pointer arrays, then return the pool. NOTE (same execution):
     * sim_magic_influence_pool_slot_01 runs this same restore/release/destroy sequence and
     * then frees the effect, while bit_array2_d_slot_01 and array_vector2u8_delete share
     * the same restore-vtable / release-storage / effect-free skeleton with other kinds. */
    *pool = &sim_magic_influence_pool_vtable;
    gfx_list_container_release_items();
    sim_pool_destroy_embedded_arrays(pool);
    return pool;
}

M2C_UNK **sim_magic_influence_pool_slot_01(M2C_UNK **pool) {
    M2C_UNK sim_pool_destroy_embedded_arrays(M2C_UNK **);
    M2C_UNK gfx_list_container_release_items();
    extern M2C_UNK sim_magic_influence_pool_vtable;

    /* Deleting destructor (vtable slot 01) for the magic-influence pool effect:
     * restore the pool vtable, release every item held by its embedded gfx-list
     * container, destroy its embedded u8/pointer arrays and finally free the
     * effect. NOTE (same execution): sim_magic_influence_pool_slot_00 runs the
     * same restore/release/destroy sequence without the closing effect_free, and
     * the sim_*_slot_01 deleting-destructor family (sim_tracking_spell_slot_01,
     * sim_teleport_spell_slot_01, sim_spell_pool_slot_01, ...) shares the same
     * restore/teardown/free skeleton with a different vtable and helper. */
    *pool = &sim_magic_influence_pool_vtable;
    gfx_list_container_release_items();
    sim_pool_destroy_embedded_arrays(pool);
    effect_free((s32)pool);
    return pool;
}

#pragma cplusplus on
/* Vtable slot 2 of the magic-influence pool: release one pooled item by calling
 * its virtual slot-1 destructor when the item pointer is non-null; the pool
 * argument itself is unused.
 * NOTE (same execution): spell_pool_release_target (main_0207AD74.c) and
 * sim_entity_pool_slot_02 (main_0205C374.c) do the same null-check and
 * virtual-slot-1 call on their own pool item types. */
extern "C" void sim_magic_influence_pool_slot_02(void *unused, void *item) {
    struct MagicInfluencePoolItem *obj = (struct MagicInfluencePoolItem *)item;
    if (obj != NULL) {
        obj->m1();
    }
}
#pragma cplusplus off
/* Magic-influence pool vtable slot 3: address of a pooled effect's two-byte board
 * reference pair (MAGIC_INFLUENCE_FX_REF_PAIR, +4), the same pair pool_release_ref
 * takes; the pool argument is unused.
 * NOTE (same execution): sim_spell_pool_slot_03 and sim_entity_pool_slot_03 are
 * this same ref-pair accessor (the entity pool returns its pair at SIM_ENT_UNIT_REF). */
s32 sim_magic_influence_pool_slot_03(void *pool, s32 effect) {
    (void)pool;
    return effect + MAGIC_INFLUENCE_FX_REF_PAIR;
}

/* Reserves a magic-influence pool ref for a board tile, spawns the requested effect
 * kind into it and writes the resulting ref to out_ref. NOTE (same execution):
 * sim_entity_pair_reserve uses the same reserve/spawn/write-back skeleton with the
 * entity-manager pool. */
void magic_influence_pair_reserve(Pair *out_ref, s32 influence_pool, s32 kind) {
    s32 pool_reserve_ref(s32, Pair *);
    void spawn_magic_influence_effect(s32, Pair *, s32);
    extern s32 g_magic_influence_pool;
    Pair reserved_ref;

    if (pool_reserve_ref(g_magic_influence_pool, &reserved_ref) != 0) {
        spawn_magic_influence_effect(influence_pool, &reserved_ref, kind);
    }
    *out_ref = reserved_ref;
}

void stat_buff_resolve_target_tile(Pair *targetTile, s32 influencePool, s32 tileKind, s32 tileFlag, s32 spellDef) {
    void magic_influence_pair_reserve(Pair *, s32, s32);
    s32 find_stat_buf_magic_influence(Pair *);
    void stat_buf_magic_influence_set_params(void *, s32, s32, s32);
    Pair resolvedPair;
    Pair reservedPair;
    s32 influence;

    /* Resolve the tile a stat-buff spell acts on: reserve a magic-influence slot for
     * the current query, find the stat-buff influence there and write its tile kind,
     * special flag and spell id into it, then return the resolved pair. NOTE (same
     * execution): magic_influence_tag_tile runs the identical reserve/look-up/write-back
     * skeleton with kind 1 (upgrade marker) and a setter that writes only the first param. */
    magic_influence_pair_reserve(&reservedPair, influencePool, 0);
    resolvedPair = reservedPair;
    influence = find_stat_buf_magic_influence(&resolvedPair);
    if (influence != 0) {
        stat_buf_magic_influence_set_params((void *)influence, tileKind, tileFlag, spellDef);
    }
    *targetTile = resolvedPair;
}

void magic_influence_tag_tile(Pair *outTile, s32 influencePool, s32 tileKind) {
    void magic_influence_pair_reserve(Pair *, s32, s32);
    s32 find_upgrade_magic_influence(Pair *);
    void set_upgrade_magic_influence_tag(void *, s32);
    Pair resolvedPair;
    Pair reservedPair;
    s32 influence;

    /* Resolve the board tile an applied-upgrade marker acts on: reserve a kind-1
     * magic-influence slot for the current query, find that upgrade influence and
     * stamp its +20 tag with the tile kind, then return the resolved pair.
     * NOTE (same execution): stat_buff_resolve_target_tile runs the identical
     * reserve/look-up/write-back skeleton with kind 0 and a setter that writes all
     * three params. */
    magic_influence_pair_reserve(&reservedPair, influencePool, MAGIC_INFLUENCE_FX_UPGRADE);
    resolvedPair = reservedPair;
    influence = find_upgrade_magic_influence(&resolvedPair);
    if (influence != 0) {
        set_upgrade_magic_influence_tag((void *)influence, tileKind);
    }
    *outTile = resolvedPair;
}

/* Allocate the floating effect for a board tile and register its handle in the
 * magic-influence pool's slot for that tile: kind 0 is a stat-buff effect,
 * kind 1 an applied-upgrade marker, and a failed allocation stores a null slot.
 * NOTE (same execution): spawn_sim_effect_entity and spawn_sim_entity run the
 * same allocate/init/register skeleton with different switches and sizes. */
void spawn_magic_influence_effect(s32 unused, Pair *ref, s32 kind) {
    s32 effect_alloc(s32, void *, s32);
    void *stat_buf_magic_influence_init(void *, M2C_UNK);
    void *upgrade_magic_influence_init(void *, M2C_UNK);
    extern M2C_UNK g_magic_influence_effect_tag;
    extern s32 g_magic_influence_pool;
    s32 effect;

    effect = 0;
    switch (kind) {
    case MAGIC_INFLUENCE_FX_STAT_BUF:
        effect = effect_alloc(MAGIC_INFLUENCE_STAT_BUF_ALLOC_SIZE, &g_magic_influence_effect_tag, MAGIC_INFLUENCE_STAT_BUF_EFFECT_ID);
        if (effect != 0) {
            effect = (s32)stat_buf_magic_influence_init((void *)effect, (M2C_UNK)ref);
        }
        break;
    case MAGIC_INFLUENCE_FX_UPGRADE:
        effect = effect_alloc(MAGIC_INFLUENCE_UPGRADE_ALLOC_SIZE, &g_magic_influence_effect_tag, MAGIC_INFLUENCE_UPGRADE_EFFECT_ID);
        if (effect != 0) {
            effect = (s32)upgrade_magic_influence_init((void *)effect, (M2C_UNK)ref);
        }
        break;
    }
    *(s32 *)(*(s32 *)(g_magic_influence_pool + MAGIC_INFLUENCE_POOL_ENTRIES) + (s32)ref->x * MAGIC_INFLUENCE_POOL_ENTRY_STRIDE) = effect;
}

/* Per-frame reap pass over the magic-influence pool: calls the virtual destructor
 * of each marked-released effect still held in the pool's slot array.
 * NOTE (same execution): whole-function twin of sim_entity_reap_released, which
 * walks the entity-manager task pool and tests SIM_ENT_RELEASED_FLAG instead. */
void magic_influence_pool_reap_released(void) {
    extern s32 g_magic_influence_pool;
    s32 *poolSlot;
    s32 index;
    void *pool;
    s32 count;
    s32 byteOffset;
    void *effect;

    poolSlot = &g_magic_influence_pool;
    index = 0;
    pool = (void *)poolSlot[0];
    count = M2C_FIELD(pool, s32 *, MAGIC_INFLUENCE_POOL_COUNT);
    if (count <= 0) {
        return;
    }
    byteOffset = index;
    do {
        effect = *(void **)(M2C_FIELD(pool, s32 *, MAGIC_INFLUENCE_POOL_ENTRIES) + byteOffset);
        if (effect != NULL && M2C_FIELD(effect, u8 *, MAGIC_INFLUENCE_RELEASED_FLAG) != 0 && effect != NULL) {
            (*(void (**)(void *))(*(s32 *)effect + MAGIC_INFLUENCE_VT_DESTROY))(effect);
        }
        pool = (void *)poolSlot[0];
        index += 1;
        count = M2C_FIELD(pool, s32 *, MAGIC_INFLUENCE_POOL_COUNT);
        byteOffset += MAGIC_INFLUENCE_POOL_ENTRY_STRIDE;
    } while (index < count);
}

/* Look up the magic-influence effect registered in g_magic_influence_pool for the
 * two-byte board ref in ref: x indexes the pool's effect slot array and y must
 * still match the generation byte stored in that effect, otherwise the ref is
 * stale and NULL is returned. The explicit pool argument is ignored.
 * NOTE (same execution): spell_target_pool_find runs the same indexed find body
 * with its own pool. */
void *magic_influence_pool_find(void *unusedPool, Pair *ref) {
    extern s32 g_magic_influence_pool;
    void *pool;
    void *effect;
    u8 slot;

    slot = ref->x;
    pool = (void *)g_magic_influence_pool;
    if ((s32)slot >= M2C_FIELD(pool, s32 *, MAGIC_INFLUENCE_POOL_COUNT)) {
        return NULL;
    }
    effect = M2C_FIELD(M2C_FIELD(pool, void **, MAGIC_INFLUENCE_POOL_ENTRIES), void **, (s32)slot * MAGIC_INFLUENCE_POOL_ENTRY_STRIDE);
    if (effect != NULL) {
        if (M2C_FIELD(effect, u8 *, MAGIC_INFLUENCE_FX_REF_GENERATION) == ref->y) {
            return effect;
        }
    }
    return NULL;
}

void *stat_buf_magic_influence_init(void *effect, M2C_UNK ref) {
    extern M2C_UNK sim_stat_buf_magic_influence_vtable;
    /* Initialise a stat-buff magic-influence effect for a board ref: run the shared
     * base init with influence kind 0, install the stat-buff vtable, and default its
     * three tag params to the fallback tile kind with no special flag or spell id.
     * NOTE (same execution): no byte-identical twin; upgrade_magic_influence_init
     * shares only the base-init prefix and writes just the tile-kind tag. */
    magic_influence_base_init(effect, ref, MAGIC_INFLUENCE_FX_STAT_BUF);
    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_stat_buf_magic_influence_vtable;
    M2C_FIELD(effect, s32 *, STAT_BUF_INFLUENCE_TILE_KIND) = STAT_BUFF_TILE_KIND_FALLBACK;
    M2C_FIELD(effect, s32 *, STAT_BUF_INFLUENCE_TILE_FLAG) = 0;
    M2C_FIELD(effect, s32 *, STAT_BUF_INFLUENCE_SPELL_ID) = 0;
    return effect;
}

s32 sim_stat_buf_magic_influence_slot_00(s32 effect) {
    /* Vtable slot 00 (non-deleting destructor) of the stat-buff magic-influence
     * effect: release the shared influence resources (base vtable, captured board
     * ref and particle param) via sim_magic_influence_fx_release, then return the
     * effect handle unchanged. NOTE (same execution): byte-for-byte identical to
     * sim_upgrade_magic_influence_slot_00; slot_01 adds effect_free to this same
     * release prefix. */
    sim_magic_influence_fx_release(effect);
    return effect;
}

s32 sim_stat_buf_magic_influence_slot_01(s32 effect) {
    /* Vtable slot 1 of the stat-buff magic-influence effect: release the shared
     * influence resources (base vtable, captured board ref and particle param)
     * through sim_magic_influence_fx_release, then free the effect and return it.
     * NOTE (same execution): sim_magic_influence_base_slot_01 performs the same
     * release-then-free sequence inline, and sim_stat_buf_magic_influence_slot_00
     * runs the same release prefix without the effect_free call. */
    sim_magic_influence_fx_release(effect);
    effect_free(effect);
    return effect;
}

void stat_buf_magic_influence_set_params(void *influence, s32 tileKind, s32 tileFlag, s32 spellDef) {
    /* Stamp a stat-buff magic-influence effect with the resolved buff tile's kind, its
     * special flag and the id of the spell that placed it. NOTE (same execution):
     * set_upgrade_magic_influence_tag writes just the +20 tile-kind tag for the
     * upgrade-marker effect; no byte-identical whole-function twin exists here. */
    M2C_FIELD(influence, s32 *, STAT_BUF_INFLUENCE_TILE_KIND) = tileKind;
    M2C_FIELD(influence, s32 *, STAT_BUF_INFLUENCE_TILE_FLAG) = tileFlag;
    M2C_FIELD(influence, s32 *, STAT_BUF_INFLUENCE_SPELL_ID) = spellDef;
}

void *upgrade_magic_influence_init(void *effect, M2C_UNK ref) {
    extern M2C_UNK sim_upgrade_magic_influence_vtable;
    /* Construct an applied-upgrade marker in caller-owned storage: base-init it with
     * kind 1, install the upgrade vtable at +0 and clear the tile-kind tag at +20.
     * NOTE (same execution): stat_buf_magic_influence_init runs the same
     * base-init/vtable-install/field-store tail with kind 0, its own vtable and three
     * tag fields; only the number of stores differs. */
    magic_influence_base_init(effect, ref, MAGIC_INFLUENCE_FX_UPGRADE);
    M2C_FIELD(effect, M2C_UNK **, 0) = &sim_upgrade_magic_influence_vtable;
    M2C_FIELD(effect, s32 *, UPGRADE_INFLUENCE_TILE_KIND) = 0;
    return effect;
}

/* Vtable slot 0 of the applied-upgrade magic-influence effect: release the effect's
 * shared resources (base vtable, captured board ref and particle param) through
 * sim_magic_influence_fx_release, then return this. NOTE (same execution):
 * sim_stat_buf_magic_influence_slot_00 runs this exact release-and-return body;
 * sim_upgrade_magic_influence_slot_01 and sim_stat_buf_magic_influence_slot_01 run
 * the same release prefix with effect_free added. */
s32 sim_upgrade_magic_influence_slot_00(s32 effect) {
    sim_magic_influence_fx_release(effect);
    return effect;
}

/* Vtable slot 1 (deleting destructor) of the applied-upgrade magic-influence effect:
 * release the effect back to the influence pool and clear its particle param, then
 * free the effect storage and return this. NOTE (same execution):
 * sim_stat_buf_magic_influence_slot_01 runs this exact release-then-effect_free body;
 * sim_upgrade_magic_influence_slot_00 and sim_stat_buf_magic_influence_slot_00 run
 * the same release prefix without effect_free. */
s32 sim_upgrade_magic_influence_slot_01(s32 effect) {
    sim_magic_influence_fx_release(effect);
    effect_free(effect);
    return effect;
}

/* Tail-call the descriptor-field getter for the applied-upgrade influence's +16
 * stat multiplier: read the upgrade ref from the influence's tag at
 * UPGRADE_INFLUENCE_TILE_KIND and forward it to upgrade_def_stat0_scale, whose
 * result recalc_unit_stats applies to stats[5]. SAME EXECUTION: func_0207d200,
 * upgrade_influence_stat3_scale and upgrade_influence_get_info_field_28 are
 * sibling thunks that read the same tag and tail-call a different getter. */
void upgrade_influence_stat0_scale(void *arg0) {
    M2C_UNK upgrade_def_stat0_scale(s32);
    upgrade_def_stat0_scale(M2C_FIELD(arg0, s32 *, UPGRADE_INFLUENCE_TILE_KIND));
}

/* Tail-call the +20 descriptor stat-multiplier getter with this upgrade influence's
 * stored tag: read the upgrade blueprint ref pointer at MAGIC_INFLUENCE_ENTRY_TAG
 * (+20) and forward it unchanged; recalc_unit_stats applies the returned Q12 scale
 * to the stat at +12. SAME EXECUTION: upgrade_influence_stat0_scale,
 * upgrade_influence_stat3_scale and upgrade_influence_get_info_field_28 are sibling
 * thunks with this read-tag-then-forward shape, differing only in the getter called. */
void upgrade_influence_stat1_scale(void *influence) {
    M2C_UNK upgrade_blueprint_ref_get_stat_multiplier_20(s32);
    upgrade_blueprint_ref_get_stat_multiplier_20(M2C_FIELD(influence, s32 *, MAGIC_INFLUENCE_ENTRY_TAG));
}

/* Tail-call the +24 descriptor stat-multiplier getter with this upgrade influence's
 * stored tag: load the upgrade blueprint ref pointer at MAGIC_INFLUENCE_ENTRY_TAG
 * (+20) and forward it unchanged. SAME EXECUTION: upgrade_influence_stat0_scale,
 * func_0207d200 and func_0207d220 are sibling thunks forwarding the same tag to
 * other descriptor-field getters (+16/+20/+28). */
void upgrade_influence_stat3_scale(void *influence) {
    M2C_UNK upgrade_blueprint_ref_get_stat_multiplier_24(s32);
    upgrade_blueprint_ref_get_stat_multiplier_24(M2C_FIELD(influence, s32 *, MAGIC_INFLUENCE_ENTRY_TAG));
}

/* Fetch one field of the unit info behind the upgrade blueprint ref stamped on
 * this influence effect: read the effect's +20 tag and forward it to the getter,
 * which reads +28 from the ref's +4 unit-info pointer. NOTE (same execution):
 * upgrade_influence_stat0_scale, upgrade_influence_stat3_scale and the sibling
 * wrappers run the identical read-tag-then-forward shape. */
void upgrade_influence_get_info_field_28(void *influence) {
    M2C_UNK upgrade_blueprint_ref_get_stat_multiplier_28(s32);
    upgrade_blueprint_ref_get_stat_multiplier_28(M2C_FIELD(influence, s32 *, MAGIC_INFLUENCE_ENTRY_TAG));
}

/* Stamp an applied-upgrade magic-influence effect with the board tile kind it
 * was resolved for: write the tile-kind tag at +20. Called by
 * magic_influence_tag_tile after its upgrade-influence lookup succeeds. NOTE
 * (same execution): stat_buf_magic_influence_set_params writes this same +20
 * field first and then adds the special flag and spell id at +24/+28. */
void set_upgrade_magic_influence_tag(void *influence, s32 tileKind) {
    M2C_FIELD(influence, s32 *, UPGRADE_INFLUENCE_TILE_KIND) = tileKind;
}

/* Fill a board position query from a board position and a direction mask: the
 * position is copied in by copy_byte_board_pos (which consumes the incoming
 * query/board-position arguments), then the mask byte is stored at
 * POS_QUERY_FILTER_BYTE.
 * NOTE (same execution): make_global_pos_query and make_unit_pos_query in this
 * file share this copy-board-pos-then-write-filter-byte skeleton; they read the
 * mask from the global query params and from a unit's part info instead. */
void *set_pos_query_filter(void *query, M2C_UNK boardPos, u8 *dirMask) {
    M2C_UNK copy_byte_board_pos();
    copy_byte_board_pos();
    M2C_FIELD(query, u8 *, POS_QUERY_FILTER_BYTE) = (u8)*dirMask;
    return query;
}

/* Fill a position query from the global field query params: copy the tagged board
 * position (the caller's board-pos argument, carried through copy_byte_board_pos) into
 * the query, then store the global direction-filter byte at POS_QUERY_FILTER_BYTE.
 * NOTE (same execution): set_pos_query_filter in this file uses the same
 * copy-board-pos-then-write-filter-byte skeleton but takes the filter as an argument. */
void *make_global_pos_query(void *query) {
    M2C_UNK copy_byte_board_pos();

    copy_byte_board_pos();
    M2C_FIELD(query, u8 *, POS_QUERY_FILTER_BYTE) = (u8)M2C_FIELD(&g_field_query_params, u8 *, FIELD_QUERY_PARAM_FILTER);
    return query;
}

/* Fills outQuery (a 12-byte position query: tagged ByteBoardPos at +0/+4/+5 and
 * a kind-filter byte at +8) from a unit entity. It copies the unit's resolved
 * board position into the query, then stores the direction mask derived from
 * the unit's catalog part info as the query filter. NOTE (same execution):
 * set_pos_query_filter and make_global_pos_query in this file share the same
 * copy-board-pos-then-write-filter-byte skeleton; no byte-identical twin of
 * this body is known. */
void *make_unit_pos_query(void *outQuery, void *unit) {
    M2C_UNK part_info_direction_mask(u8 *outMask, s32 info);
    s32 get_unit_board_pos(void *entity, M2C_UNK resolveParent);
    u8 dirMask;

    copy_byte_board_pos(outQuery, get_unit_board_pos(unit, 0));
    part_info_direction_mask(&dirMask, M2C_FIELD(unit, s32 *, SIM_ENT_INFO_PTR));
    M2C_FIELD(outQuery, u8 *, POS_QUERY_FILTER_BYTE) = dirMask;
    return outQuery;
}

/* Returns the tile type at boardPos on the current floor by tail-calling the
 * world tile lookup with g_current_floor as the world handle (1 = open tile,
 * see MapTileType / WORLD_TILE_OPEN). NOTE (same execution):
 * get_item_team_ref_color, collect_player_item_refs and get_item_team_ref_color_unfiltered are this
 * same global-plus-argument tail-call forwarder with only the callee changed. */
s32 get_pos_tile_type(void *boardPos) {
    s32 world_get_tile_type(s32, void *);
    extern s32 g_current_floor;
    return world_get_tile_type(g_current_floor, boardPos);
}

/* Writes a flag value (1 or 0 from the query-tile refresh events) to the current
 * floor's tile at the queried board position.
 * NOTE (same execution): get_pos_tile_type is the same one-line forward-to-the-
 * current-floor wrapper around a different world helper; the map/build loops call
 * the underlying tile writer directly with their own world and flag value. */
void floor_set_tile_flag_at_query_pos(M2C_UNK queryPos, M2C_UNK tileFlag) {
    M2C_UNK world_set_tile_type(M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_current_floor;
    world_set_tile_type(g_current_floor, queryPos, tileFlag);
}

/* Checks that a catalog part shape can be placed at a board position: the
 * origin and far corner must lie inside the current floor, and every covered
 * tile must report a nonzero stat for that part. NOTE (same execution):
 * vector2u8_init/vector2s8_init and init_byte_board_pos/vector2s8_init_xy are the
 * same tagged-position initializers with different vtables. */
s32 part_shape_placement_valid(void *pos, s32 partIndex) {
    void *catalog_get_part_offset(s32);
    s32 catalog_part_tile_stat(s32, void *);
    void add_byte_board_pos(void *, void *, void *);
    s32 board_pos_within_floor(void *);
    void vector2u8_init(void *);
    void init_byte_board_pos(void *, u8, u8);
    union {
        u8 bytes[24];
        struct {
            u8 tile[8];       /* computed tile position */
            u8 farCorner[8];  /* origin + part size - 1 */
            u8 offset[4];     /* tagged offset vector's vtable */
            u8 col;           /* offset.x: inner loop counter */
            u8 row;           /* offset.y: outer loop counter */
        } locals;
    } frame;
    void *shape;
    u8 *dims;

    vector2u8_init(frame.locals.offset);
    shape = catalog_get_part_offset(partIndex);
    if (board_pos_within_floor(pos) == 0)
        return 0;
    init_byte_board_pos(frame.locals.farCorner, (u8)(((u8 *)pos)[4] + ((u8 *)shape)[4] - 1), (u8)(((u8 *)pos)[5] + ((u8 *)shape)[5] - 1));
    if (board_pos_within_floor(frame.locals.farCorner) == 0)
        return 0;
    dims = (u8 *)shape;
    frame.locals.row = 0;
    for (; (u32)frame.locals.row < (u32)dims[5]; frame.locals.row++) {
        frame.locals.col = 0;
        for (; (u32)frame.locals.col < (u32)dims[4]; frame.locals.col++) {
            add_byte_board_pos(frame.locals.tile, pos, frame.locals.offset);
            if (catalog_part_tile_stat(partIndex, frame.locals.tile) == 0)
                return 0;
        }
    }
    return 1;
}

/* Collects every board position matching a query filter into an output list: loads
 * the global field manager and forwards it with the caller's filter, result list and
 * the current query-parameter pair to find_matching_positions. NOTE (same execution):
 * no byte-identical twin of this two-argument forwarding shim is known. */
void find_matching_board_positions(M2C_UNK queryFilter, M2C_UNK outPositions) {
    M2C_UNK find_matching_positions(s32, M2C_UNK, M2C_UNK, s32);
    s32 get_query_param_pair();
    extern s32 g_field_manager;
    s32 fieldManager;

    fieldManager = g_field_manager;
    find_matching_positions(fieldManager, outPositions, queryFilter, get_query_param_pair());
}

/* Allocates the field manager as one tagged effect, initializes it with
 * field_manager_init and publishes the result in g_field_manager (or NULL when
 * the allocation failed).
 * NOTE (same execution): input_flags_init and func_02086be8 use the same
 * allocate/init/publish skeleton for other managers with different sizes, tags
 * and constructors; field_manager_destroy_and_free is this function's inverse. */
void field_manager_create(void) {
    s32 effect_alloc(s32, void *, s32);
    s32 field_manager_init();
    extern M2C_UNK g_field_manager_alloc_tag;
    extern s32 g_field_manager;
    s32 manager;

    manager = effect_alloc(FIELD_MGR_EFFECT_SIZE, &g_field_manager_alloc_tag, FIELD_MGR_EFFECT_KIND);
    if (manager != 0) {
        manager = field_manager_init();
    }
    g_field_manager = manager;
}

/* Destroy and free the field-manager effect held in g_field_manager, then clear
 * the slot: the destructor releases the u8 cell array and the three direction
 * grids before the effect block itself is freed. NOTE (same execution):
 * field_scene_actor_destroy_and_free runs the same destroy/free/clear sequence
 * on the actor cached in g_field_holder+4 instead of g_field_manager. */
void field_manager_destroy_and_free(void) {
    M2C_UNK field_manager_destroy(s32);
    extern s32 g_field_manager;
    s32 manager;

    manager = g_field_manager;
    if (manager != 0) {
        field_manager_destroy(manager);
        effect_free(manager);
    }
    g_field_manager = 0;
}

/* Constructs the field manager: builds three 36-byte direction grids with
 * ctor/dtor callbacks, initializes the tile cell byte array and the 128-entry
 * u16 table, sizes each grid's occupancy array from the current floor's width
 * and height, seeds the floor row-offset table, and resets the global direction
 * order tables. NOTE (same execution): no byte-for-byte twin is known. */
s32 field_manager_init(s32 mgr) {
    s32 cxx_construct_array(s32, s32, s32, s32, s32);
    void array_u8_init(s32, s32);
    s32 floor_get_height(s32);
    s32 floor_get_width(s32);
    void array_u8_init_filled(s32, s32, s32, s32);
    void direction_tables_reset(void);
    extern s32 g_current_floor;
    extern s16 g_floor_row_offsets[FLOOR_ROW_OFFSETS_MAX];
    extern u16 g_zero_fill_byte;
    s32 i, height, width;

    cxx_construct_array(mgr, FIELD_MGR_DIR_GRID_COUNT, FIELD_MGR_DIR_GRID_SIZE, (s32)field_dir_grid_construct, (s32)field_dir_grid_destroy);
    array_u8_init(mgr + FIELD_MGR_CELL_ARRAY, 1);
    i = 0;
    do {
        ((u16 *)mgr)[i + FIELD_MGR_U16_TABLE / 2] = 0;
        i++;
    } while (i < 128u);
    i = 0;
    if (floor_get_height(g_current_floor) > 0) {
        do {
            g_floor_row_offsets[i] = i * floor_get_width(g_current_floor);
            i++;
        } while (i < floor_get_height(g_current_floor));
    }
    i = 0;
    do {
        height = floor_get_height(g_current_floor);
        width = floor_get_width(g_current_floor);
        field_direction_grid_init(field_direction_grid_at(mgr, i), i, width, height, mgr + FIELD_MGR_CELL_ARRAY);
        i++;
    } while (i < FIELD_MGR_DIR_GRID_COUNT);
    height = floor_get_height(g_current_floor);
    width = floor_get_width(g_current_floor);
    array_u8_init_filled(mgr + FIELD_MGR_CELL_ARRAY, width * height, (s32)&g_zero_fill_byte, 0);
    direction_tables_reset();
    return mgr;
}

/* Constructor callback run once per field-manager direction grid by
 * cxx_construct_array: initializes the grid's tile-ref pair_vec at
 * FIELD_DIR_GRID_TILE_REFS (+12) and returns the grid pointer. It is the ctor half
 * of the pair registered with field_dir_grid_destroy, which releases that same
 * vector. NOTE (same execution): no byte-for-byte twin is known; the +12 vector is
 * the one field_direction_grid_init later fills with per-tile refs. */
s32 field_dir_grid_construct(s32 grid) {
    M2C_UNK pair_vec_init(s32, M2C_UNK);
    pair_vec_init(grid + FIELD_DIR_GRID_TILE_REFS, 1);
    return grid;
}

/* Destructor run once per field-manager direction grid by cxx_destroy_array:
 * dispose of this grid's tile-ref pair_vec at FIELD_DIR_GRID_TILE_REFS (+12) via
 * its non-deleting slot-00 destructor, then return the grid pointer. NOTE (same
 * execution): field_dir_grid_construct is the ctor half (inits the same +12 vector),
 * and file_info_release / stack_array_entity_ref_slot_00 share this
 * slot_00(ptr + offset); return ptr; destructor-callback skeleton. */
s32 field_dir_grid_destroy(s32 grid) {
    M2C_UNK array_entity_ref_slot_00(s32);
    array_entity_ref_slot_00(grid + FIELD_DIR_GRID_TILE_REFS);
    return grid;
}

/* Sets up one 36-byte direction grid for a scan direction: stores the tile
 * cell-array pointer, the mask-table index (1 << dir) and the per-cell state
 * shift (dir * 2), then fills the grid's tile-ref pair_vec with one current
 * ref per floor tile. NOTE (same execution): no byte-identical twin is known. */
void field_direction_grid_init(void *grid, s32 dir, s32 width, s32 height, s32 cellArray) {
    s32 get_current_ref();
    M2C_UNK pair_vec_init_filled(void *, s32, s32, M2C_UNK);
    M2C_FIELD(grid, s32 *, FIELD_DIR_GRID_CELL_ARRAY) = cellArray;
    M2C_FIELD(grid, s8 *, FIELD_DIR_GRID_MASK_INDEX) = (s8)(1 << dir);
    M2C_FIELD(grid, s8 *, FIELD_DIR_GRID_STATE_SHIFT) = (s8)(dir * 2);
    pair_vec_init_filled((s8 *)grid + FIELD_DIR_GRID_TILE_REFS, width * height, get_current_ref(), 0);
}

/* Return a pointer to this direction grid's stored Vec2b ref for one floor tile:
 * the refs live in a pair_vec at FIELD_DIR_GRID_TILE_REFS, so its item array starts
 * at +PAIR_VEC_LIST and tile N's 2-byte ref sits at items + N*2.
 * NOTE (same execution): field_dir_grid_tile_ref_alias is byte-identical (same expression, only the
 * parameter names differ); field_direction_grid_at is the grid-selection sibling. */
s32 field_dir_grid_tile_ref(void *grid, s32 tileIndex) {
    return M2C_FIELD(grid, s32 *, FIELD_DIR_GRID_TILE_REFS + PAIR_VEC_LIST) + (tileIndex * 2);
}

/* Return the stored Vec2b tile ref for tileIndex from this direction grid's tile-ref
 * pair_vec, i.e. the board position adjacent to the queried tile in this direction.
 * NOTE (same execution): byte-identical to field_dir_grid_tile_ref; the two are
 * separate compiled copies of the same pair_vec element accessor. */
s32 field_dir_grid_tile_ref_alias(void *grid, s32 tileIndex) {
    return M2C_FIELD(grid, s32 *, FIELD_DIR_GRID_TILE_REF_ITEMS) + (tileIndex * FIELD_DIR_GRID_TILE_REF_STRIDE);
}

/* Sets one tile's 2-bit state in this direction grid's cell byte array: clear
 * this direction's state bits with the grid's mask, then OR in the new state
 * shifted into place. NOTE (same execution): field_dir_grid_cell_state reads the
 * same cell byte with the same pointer walk and mask lookup; the mask lookup
 * field_dir_grid_state_mask is byte-identical to func_0207e408, which reads the
 * same table for query filters. */
void field_dir_grid_set_cell_state(void *grid, s32 tileIndex, s32 state) {
    M2C_UNK field_dir_grid_state_mask();
    s32 cellBytes;

    cellBytes = M2C_FIELD(M2C_FIELD(grid, void **, FIELD_DIR_GRID_CELL_ARRAY), s32 *, FIELD_CELL_ARRAY_BYTES);
    *(u8 *)(cellBytes + tileIndex) = (*(u8 *)(cellBytes + tileIndex) & ~field_dir_grid_state_mask(grid)) | (state << M2C_FIELD(grid, u8 *, FIELD_DIR_GRID_STATE_SHIFT));
}

s32 field_dir_grid_cell_state(void *grid, s32 tileIndex) {
    s32 field_dir_grid_state_mask();
    s32 cellBytes;

    /* Read this direction grid's packed 2-bit state for a tile: walk grid->cell_array->bytes,
     * mask out this direction's bits and shift them down. NOTE (same execution):
     * field_dir_grid_set_cell_state walks the same pointer/mask path to write the field,
     * and the mask lookup shares the byte-identical twin func_0207e408. */
    cellBytes = M2C_FIELD(M2C_FIELD(grid, void **, FIELD_DIR_GRID_CELL_ARRAY), s32 *, FIELD_CELL_ARRAY_BYTES);
    return (*(u8 *)(cellBytes + tileIndex) & field_dir_grid_state_mask(grid)) >> M2C_FIELD(grid, u8 *, FIELD_DIR_GRID_STATE_SHIFT);
}

/* Destroy a field manager's contents before the effect block is freed: release
 * its growable tile cell byte array, then run the direction-grid destructor over
 * the three 36-byte grids. NOTE (same execution):
 * stack_pos_list_deleting_destructor runs the same array-release +
 * cxx_destroy_array skeleton with different offsets/counts, and
 * field_manager_destroy_and_free calls this before effect_free. No byte-identical twin. */
s32 field_manager_destroy(s32 manager) {
    void byte_vector_dtor(s32);
    void cxx_destroy_array(s32, s32, s32, s32 (*)(s32));

    byte_vector_dtor(manager + FIELD_MGR_CELL_ARRAY);
    cxx_destroy_array(manager, FIELD_MGR_DIR_GRID_COUNT, FIELD_MGR_DIR_GRID_SIZE, field_dir_grid_destroy);
    return manager;
}

/* Builds a position signature into outSig from the mode-selected source: modes 0
 * and 2 derive the signature byte from the board tile at boardPos via
 * make_tile_pos_signature (with the continent manager as the map), while mode 1
 * and any unrecognised mode copy the default position's vtable and signature byte.
 * NOTE (same execution): no byte-identical twin is known. */
void make_pos_signature(void *outSig, M2C_UNK boardPos, s32 kind) {
    M2C_UNK make_tile_pos_signature(void *, s32, M2C_UNK);
    extern M2C_UNK g_default_pos_vtable;
    extern M2C_UNK g_default_pos_pair;
    extern s32 g_sim_continent_manager;
    switch (kind) { /* irregular */
    case POS_SIG_MODE_TILE:
    case POS_SIG_MODE_TILE_ALT:
        make_tile_pos_signature(outSig, g_sim_continent_manager, boardPos);
        return;
    case POS_SIG_MODE_DEFAULT:
        M2C_FIELD(outSig, M2C_UNK **, POS_SIGNATURE_VTABLE) = &g_default_pos_vtable;
        M2C_FIELD(outSig, u8 *, POS_SIGNATURE_BYTE) = (u8)M2C_FIELD(&g_default_pos_pair, u8 *, POS_SIGNATURE_BYTE);
        return;
    default:
        M2C_FIELD(outSig, M2C_UNK **, POS_SIGNATURE_VTABLE) = &g_default_pos_vtable;
        M2C_FIELD(outSig, u8 *, POS_SIGNATURE_BYTE) = (u8)M2C_FIELD(&g_default_pos_pair, u8 *, POS_SIGNATURE_BYTE);
        return;
    }
}

/* Return the address of scan-direction grid `dir` (0..FIELD_MGR_DIR_GRID_COUNT-1)
 * inside the field manager `mgr`; the grids are packed back-to-back at
 * FIELD_MGR_DIR_GRID_SIZE bytes each. NOTE (same execution): field_manager_dir_grid_ptr
 * computes this identical (dir * 36) + mgr address. */
s32 field_direction_grid_at(s32 mgr, s32 dir) {
    return (dir * FIELD_MGR_DIR_GRID_SIZE) + mgr;
}

s32 field_manager_dir_grid_ptr(s32 fieldManager, s32 dir) {
    /* Return the address of the dir-th 36-byte direction grid inside the field
     * manager. SAME EXECUTION: byte-identical to field_direction_grid_at. */
    return (dir * FIELD_MGR_DIR_GRID_SIZE) + fieldManager;
}

/* Resolve into outPos a Vec2b tile adjacent to queryPos that holds a category-B
 * (SIM_UNIT_CATEGORY_QUERY_B, 19) unit, seeded with the current ref. Same execution
 * as field_query_adjacent_unit_tile_cat17: both share the whole query skeleton and
 * differ only in the category test (queried_unit_has_category_b here). */
void field_query_adjacent_unit_tile_cat19(M2C_UNK field, u8 *outPos, M2C_UNK queryPos, M2C_UNK unused) {
    u8 queryKind;
    M2C_UNK tileIndex;
    u32 gridIndex;
    M2C_UNK grid;
    u8 *resultPos;

    resultPos = (u8 *)get_current_ref();
    outPos[0] = resultPos[0];
    outPos[1] = resultPos[1];
    if (((s32 (*)(M2C_UNK))board_pos_within_floor)(queryPos) == 0)
        return;
    if (catalog_part_count(field, *((u8 *)queryPos + BOARD_POS_TILE_Y)) == 0)
        return;
    queryKind = *(volatile u8 *)&g_field_query_params;
    if (field_query_tile_kind_category_present(field, queryPos, &queryKind) == 0)
        return;
    tileIndex = board_pos_to_tile_index(queryPos);
    for (gridIndex = 0; gridIndex < FIELD_QUERY_DIR_GRID_COUNT; gridIndex++) {
        grid = field_manager_dir_grid_ptr(field, gridIndex);
        switch (field_dir_grid_cell_state(grid, tileIndex)) {
        case 0:
            break;
        case 1:
            resultPos = (u8 *)field_dir_grid_tile_ref_alias((void *)grid, tileIndex);
            if (queried_unit_has_category_b() != 0) {
                outPos[0] = resultPos[0];
                outPos[1] = resultPos[1];
                return;
            }
            break;
        case 2:
            break;
        }
    }
    (void)unused;
}

/* Resolves into outPos a Vec2b tile adjacent to queryPos that holds a
 * category-17 unit, seeded with the current ref. Same execution as
 * field_query_adjacent_unit_tile_cat19 (category 19); field_manager_dir_grid_ptr/field_dir_grid_tile_ref_alias alias
 * field_direction_grid_at/field_dir_grid_tile_ref. */
void field_query_adjacent_unit_tile_cat17(M2C_UNK field, u8 *outPos, M2C_UNK queryPos, M2C_UNK unused) {
    u8 queryKind;
    s32 tileIndex;
    u32 gridIndex;
    s32 grid;
    s32 entity;
    u8 *resultPos;

    resultPos = (u8 *)get_current_ref();
    outPos[0] = resultPos[0];
    outPos[1] = resultPos[1];
    if (((s32 (*)(M2C_UNK))board_pos_within_floor)(queryPos) == 0)
        return;
    if (catalog_part_count(field, *((u8 *)queryPos + BOARD_POS_TILE_Y)) == 0)
        return;
    queryKind = *(volatile u8 *)&g_field_query_params;
    if (field_query_tile_kind_category_present(field, queryPos, &queryKind) == 0)
        return;
    tileIndex = board_pos_to_tile_index(queryPos);
    for (gridIndex = 0; gridIndex < FIELD_QUERY_DIR_GRID_COUNT; gridIndex++) {
        grid = field_manager_dir_grid_ptr(field, gridIndex);
        switch (field_dir_grid_cell_state(grid, tileIndex)) {
        case 0:
            break;
        case 1:
            resultPos = (u8 *)field_dir_grid_tile_ref_alias((void *)grid, tileIndex);
            entity = get_entity_at_queried_pos();
            if (entity != 0 && M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, s32 *, SIM_ENT_UNIT_INFO), s32 *, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == SIM_UNIT_CATEGORY_QUERY_A) {
                outPos[0] = resultPos[0];
                outPos[1] = resultPos[1];
                return;
            }
            break;
        case 2:
            break;
        }
    }
    (void)unused;
}

/* Returns 1 when the tagged ByteBoardPos tile at pos lies inside the current
 * floor (x < width and y < height), 0 otherwise. NOTE (same execution):
 * clamp_byte_board_pos_to_floor and spell_impact_tile_from_range apply the same
 * two tile-bound tests as clamps, and clamp_fx_pos_to_floor does the equivalent
 * for fixed-point positions. */
s32 board_pos_within_floor(void *pos) {
    extern s32 g_current_floor;
    if ((u32)M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) >= floor_get_width(g_current_floor)) {
        return 0;
    }
    if ((u32)M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y) < floor_get_height(g_current_floor)) {
        return 1;
    }
    return 0;
}

s32 sim_entity_try_mark_footprint(M2C_UNK fieldManager, M2C_UNK boardPos, void *entity) {
    void *catalog_get_part_offset(s32);
    s32 part_info_direction_mask(u8 *, s32);
    void add_byte_board_pos(void *, void *, void *);
    s32 sim_entity_mark_footprint_tile(M2C_UNK, void *, s32, void *);
    void sim_entity_unmark_footprint(M2C_UNK, M2C_UNK, void *);
    void vector2u8_init(void *);
    /* Try to mark every tile of a sim entity's footprint at boardPos: for each
     * placement direction allowed by the entity's part bitmask, walk the part
     * shape rectangle and mark each tile in the field direction grid via
     * sim_entity_mark_footprint_tile. If a tile is blocked by a different unit,
     * roll back by unmarking via sim_entity_unmark_footprint and return 0;
     * return 1 when all tiles were marked. NOTE (same execution):
     * unit_try_place_footprint and the twin that marks the other cached
     * footprint position (func_0207ddb4) run this same mark-and-roll-back walk. */
    struct {
        M2C_UNK vtable;
        u8 x;
        u8 y;
    } tileOffset;
    M2C_UNK tilePos[2];
    u8 placementFlags;
    s32 partRef;
    void *partShape;
    s32 dir;

    partRef = M2C_FIELD(entity, s32 *, 224);
    vector2u8_init(&tileOffset);
    partShape = catalog_get_part_offset(partRef);
    for (dir = 0; dir < 3; dir++) {
        part_info_direction_mask(&placementFlags, partRef);
        if (placementFlags & (1 << dir)) {
            for (tileOffset.y = 0; (u32)tileOffset.y < (u32)M2C_FIELD(partShape, u8 *, 5); tileOffset.y++) {
                for (tileOffset.x = 0; (u32)tileOffset.x < (u32)M2C_FIELD(partShape, u8 *, 4); tileOffset.x++) {
                    add_byte_board_pos(tilePos, &tileOffset, boardPos);
                    if (sim_entity_mark_footprint_tile(fieldManager, tilePos, dir, entity) == 0) {
                        sim_entity_unmark_footprint(fieldManager, (M2C_UNK)tilePos, entity);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
