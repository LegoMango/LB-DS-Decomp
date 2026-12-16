/* 37 functions from 0x0205C374 to 0x0205D290 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    u8 b0;
    u8 b1;
} Pair;

typedef struct {
    void *vtable;
    void (*f4)(void *);
} Obj;

struct Global_02155028 {
    s32 f0;
    s32 scale;
};
extern struct Global_02155028 g_entity_manager;

#pragma cplusplus on
struct C434V {
    virtual void m0();
    virtual void m1();
};
#pragma cplusplus off

M2C_UNK **sim_entity_pool_slot_01(M2C_UNK **self) {
    M2C_UNK sim_pool_destroy_embedded_arrays(M2C_UNK **);
    M2C_UNK gfx_list_container_release_items(M2C_UNK **);
    M2C_UNK effect_task_release();
    extern M2C_UNK g_entity_manager_vtable;
    extern s32 g_entity_manager_task;

    /* Entity-manager pool vtable slot 1 (the destructor): reinstall the pool
     * vtable, release the manager's reaper task if one is active, drop the
     * gfx-list container's items and clear its index/instance arrays, then free
     * the manager block. NOTE (same execution): entity_manager_clear runs the
     * identical reset sequence minus the effect_free call; sim_collectable_item_slot_00/_01
     * and sim_gate_slot_00/_01 use the same slot-0/slot-1 reset-or-destroy pattern
     * with different helpers. None is byte-identical to this function. */
    *self = &g_entity_manager_vtable;
    if (g_entity_manager_task != 0) {
        effect_task_release();
        g_entity_manager_task = 0;
    }
    gfx_list_container_release_items(self);
    sim_pool_destroy_embedded_arrays(self);
    effect_free(self);
    return self;
}

void sim_entity_pool_slot_02(void *, void *);
/* Per-frame entity-manager task callback: walk the manager's entity list and
 * invoke the virtual destructor of every entity already marked released, freeing
 * it. NOTE (same execution): magic_influence_pool_reap_released runs the identical reap loop but over
 * g_magic_influence_pool, testing its release flag at +12 instead of
 * SIM_ENT_RELEASED_FLAG. */
void sim_entity_reap_released(void) {
    extern s32 g_entity_manager_task;
    s32 *taskSlot;
    s32 index;
    void *manager;
    s32 count;
    s32 byteOffset;
    void *entity;

    taskSlot = &g_entity_manager_task;
    index = 0;
    manager = (void *)taskSlot[1];
    count = M2C_FIELD(manager, s32 *, ENTITY_LIST_COUNT);
    if (count <= 0) {
        return;
    }
    byteOffset = index;
    do {
        entity = *(void **)(M2C_FIELD(manager, s32 *, ENTITY_LIST_ARRAY) + byteOffset);
        if (entity != NULL && M2C_FIELD(entity, u8 *, SIM_ENT_RELEASED_FLAG) != 0 && entity != NULL) {
            (*(void (**)(void *))(*(s32 *)entity + ENTITY_VT_DESTRUCTOR))(entity);
        }
        manager = (void *)taskSlot[1];
        index += 1;
        count = M2C_FIELD(manager, s32 *, ENTITY_LIST_COUNT);
        byteOffset += ENTITY_LIST_STRIDE;
    } while (index < count);
}

#pragma cplusplus on
extern "C" void sim_entity_pool_slot_02(void *pool, void *entity) {
    struct C434V *obj = (struct C434V *)entity;

    /* Entity-pool vtable slot 2: destroy one pooled entity through its virtual
     * destructor (vtable slot 1) when the pointer is non-null; the pool `this`
     * argument is unused.
     * NOTE (same execution): spell_pool_release_target and
     * sim_magic_influence_pool_slot_02 are byte-identical to this function. */
    if (obj != NULL) {
        obj->m1();
    }
}
#pragma cplusplus off
/* Entity-pool vtable slot 3: address of a pooled entity's two-byte board
 * reference pair (SIM_ENT_UNIT_REF, +220), the same pair pool_release_ref
 * takes; the pool argument is unused.
 * Same execution: sim_spell_pool_slot_03 and sim_magic_influence_pool_slot_03
 * are this same ref-pair accessor, returning their items' pair at +4 instead. */
s32 sim_entity_pool_slot_03(s32 pool, s32 entity) {
    return entity + SIM_ENT_UNIT_REF;
}

#pragma opt_peephole on
/* Execution-equivalent to the target: the only remaining diff is that MWCC
 * emits `add r7, sp, #0` (the &pair address for get_selectable_unit_at_queried_pos) before the
 * loop's `cmp`/early-return instead of just after `sub r6, sp, #4`.
 * All registers, control flow, calls and data accesses now match. */
void func_0205c45c(void *arg0, void *arg1, s32 arg2, void *arg3) {
    void func_020ec7b0(void *);
    s32 func_020875d4(void *);
    s32 func_02087308(s32);
    void func_020ec8dc(void *, Pair);
    extern s32 g_entity_manager_task;

    Pair pair;
    s32 pairAddr;
    void *obj;
    s32 i;
    s32 count;

    (void)arg0;
    func_020ec7b0(arg3);
    obj = (void *)func_020875d4(arg1);
    if (obj != 0) {
        pairAddr = (s32)&pair;
        for (i = 0; i < *(s32 *)((u8 *)obj + 252); i++) {
            pair = ((Pair *)(*(u8 **)((u8 *)obj + 248)))[i];
            count = func_02087308(pairAddr);
            if (count != 0 && (arg2 == 20 || arg2 == *(u8 *)(*(s32 *)(*(s32 *)(count + 352) + 8) + 92))) {
                func_020ec8dc(arg3, *(Pair *)(count + 220));
            }
        }
    } else {
        s32 offset;
        void *manager;
        offset = 0;
        if (offset < *(s32 *)(*(s32 *)((u8 *)&g_entity_manager_task + 4) + 12)) {
            i = 0;
            do {
                manager = (void *)*(s32 *)((u8 *)&g_entity_manager_task + 4);
                obj = (void *)*(s32 *)(*(s32 *)((u8 *)manager + 8) + i);
                if (obj != 0 && *(u8 *)(*(s32 *)(*(s32 *)((u8 *)obj + 224) + 4) + 8) == 0 &&
                    (arg2 == 20 || arg2 == *(u8 *)(*(s32 *)(*(s32 *)((u8 *)obj + 352) + 8) + 92))) {
                    func_020ec8dc(arg3, *(Pair *)((u8 *)obj + 220));
                }
                offset++;
                i += 4;
            } while (offset < *(s32 *)(*(s32 *)((u8 *)&g_entity_manager_task + 4) + 12));
        }
    }
}
/* Reserve a ref from the entity-manager pool, spawn a sim entity on it, and
 * write the reserved ref back to out_ref even when spawning fails.
 * SAME EXECUTION: magic_influence_pair_reserve, spawn_temporary_source_unit and
 * spawn_collect_menu_effect share this reserve/spawn/write-back skeleton with
 * different spawn helpers; none is byte-identical. */
void sim_entity_pair_reserve(Pair *out_ref, s32 entity_manager, s32 actor, s32 faction) {
    s32 pool_reserve_ref(void *, Pair *);
    void spawn_sim_entity(s32, Pair *, s32, s32);
    extern s32 g_entity_manager_task;
    Pair reserved_ref;

    if (pool_reserve_ref(*((void ***)&g_entity_manager_task + 1), &reserved_ref) != 0) {
        spawn_sim_entity(entity_manager, &reserved_ref, actor, faction);
    }
    *out_ref = reserved_ref;
}

/* Spawn a temporary source unit at a freshly reserved board ref: create the
 * catalog-driven sim effect, assign the source unit's team, copy the source
 * ref bytes onto the entity and stamp its spawn frame from the RNG clock. The
 * reserved ref is returned through out_ref. NOTE (same execution): this shares
 * the reserve/spawn/write-back-ref skeleton with sim_entity_pair_reserve and
 * spawn_collect_menu_effect; those call a different spawn helper and do different
 * post-spawn setup, so there is no byte-identical twin. */
void spawn_temporary_source_unit(Pair *out_ref, s32 entity_manager, s32 catalog_obj, Pair *source_ref) {
    s32 pool_reserve_ref(void *, Pair *);
    void spawn_sim_effect_entity(s32, Pair *, s32);
    void *get_entity_at_query_pos_flag1(Pair *);
    s32 get_selected_unit_resource(Pair *);
    void unit_set_faction(void *, s32);
    void *rng_get_context(void);
    extern s32 g_entity_manager_task;
    Pair reserved_ref;
    void *entity;

    if (pool_reserve_ref(*((void ***)&g_entity_manager_task + 1), &reserved_ref) != 0) {
        spawn_sim_effect_entity(entity_manager, &reserved_ref, catalog_obj);
        entity = get_entity_at_query_pos_flag1(&reserved_ref);
        unit_set_faction(entity, get_selected_unit_resource(source_ref));
        M2C_FIELD(entity, u8 *, SIM_PROJECTILE_UNIT_REF) = source_ref->b0;
        M2C_FIELD(entity, u8 *, SIM_PROJECTILE_UNIT_REF + 1) = source_ref->b1;
        M2C_FIELD(entity, s32 *, SIM_ENT_SPAWN_FRAME) = M2C_FIELD(rng_get_context(), s32 *, RNG_FRAME_COUNTER);
    }
    *out_ref = reserved_ref;
}

/* Spawns a collectable-item menu effect at a freshly reserved board ref: creates the
 * catalog-driven entity, stamps its action mode and unit-category filter, and writes
 * the reserved ref through out_ref.
 * SAME EXECUTION (not a byte-identical twin): sim_entity_pair_reserve and
 * spawn_temporary_source_unit use the same reserve/spawn/write-back skeleton with
 * different spawn helpers and post-spawn setup. */
void spawn_collect_menu_effect(Pair *out_ref, s32 entity_manager, s32 catalog_obj, s32 mode, s32 category) {
    s32 pool_reserve_ref(void *, Pair *);
    void spawn_sim_effect_entity(s32, Pair *, s32);
    void *get_selectable_unit_at_query_pos(Pair *);
    void collect_menu_set_mode(void *, s32);
    void collect_menu_set_category(void *, s32);
    extern s32 g_entity_manager_task;
    Pair reserved_ref;
    void *menu_entity;

    /* Reserve a board ref, spawn the catalog-driven collectable-item menu effect on
     * it, then stamp that menu entity's action mode and unit-category filter.  The
     * reserved ref is written back to out_ref whether or not spawning succeeded.
     * NOTE (same execution): no byte-identical twin; spawn_temporary_source_unit and
     * sim_entity_pair_reserve share the reserve/spawn/write-back-ref skeleton but call other
     * spawn helpers and do different post-spawn setup. */
    if (pool_reserve_ref(*((void ***)&g_entity_manager_task + 1), &reserved_ref) != 0) {
        spawn_sim_effect_entity(entity_manager, &reserved_ref, catalog_obj);
        menu_entity = get_selectable_unit_at_query_pos(&reserved_ref);
        collect_menu_set_mode(menu_entity, mode);
        collect_menu_set_category(menu_entity, category);
    }
    *out_ref = reserved_ref;
}

/* Spawn a sim effect entity for a catalog object: CATALOG_CATEGORY 2 builds a
 * collectable-item menu entity, 1 a sim projectile, 0 nothing; the resulting
 * entity is registered in the entity manager's list at the board ref's slot.
 * NOTE (same execution): no byte-identical twin; spawn_sim_entity and spawn_magic_influence_effect
 * run the same allocate/init/register skeleton with different switches and sizes. */
void spawn_sim_effect_entity(s32 unused, Pair *ref, s32 catalog_obj) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 collectable_item_menu_entity_init(s32, Pair *, s32);
    s32 sim_projectile_entity_init(s32, Pair *, s32);
    extern M2C_UNK data_02149650;
    extern s32 g_entity_manager_task;
    s32 entity;

    entity = 0;
    switch (M2C_FIELD(M2C_FIELD((void *)catalog_obj, void **, CATALOG_INFO), u8 *, CATALOG_CATEGORY)) {
    case CATALOG_CATEGORY_NONE:
        break;
    case CATALOG_CATEGORY_STORE_ITEM:
        entity = effect_alloc(SIM_EFFECT_COLLECT_ALLOC_SIZE, &data_02149650, SIM_EFFECT_COLLECT_EFFECT_ID);
        if (entity != 0) {
            entity = collectable_item_menu_entity_init(entity, ref, catalog_obj);
        }
        break;
    case CATALOG_CATEGORY_PROJECTILE:
        entity = effect_alloc(SIM_EFFECT_PROJECTILE_SIZE, &data_02149650, SIM_EFFECT_PROJECTILE_EFFECT_ID);
        if (entity != 0) {
            entity = sim_projectile_entity_init(entity, ref, catalog_obj);
        }
        break;
    }
    M2C_FIELD(M2C_FIELD(*((void ***)&g_entity_manager_task + 1), void **, ENTITY_LIST_ARRAY), s32 *, (s32)(ref->b0) * ENTITY_LIST_STRIDE) = entity;
}

/* Spawn a sim entity from an actor's category: allocate a 564-byte entity,
 * install the gate/bridge/unit initializer selected by EntityCategory.type,
 * register it in the entity manager at the reference's slot, set its faction
 * and copy the team's ref-list index byte into SIM_ENT_UNIT_INDEX.
 * NOTE (same execution): no byte-identical twin of this dispatcher exists;
 * spawn_sim_effect_entity is a sibling spawner with the same allocate/init/register
 * skeleton but a different category switch and sizes. */
void spawn_sim_entity(s32 unused, Pair *ref, s32 actor, s32 faction) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK **sim_gate_entity_init(M2C_UNK **);
    s32 sim_bridge_entity_init(s32, Pair *, s32);
    s32 sim_unit_entity_init(s32, Pair *, s32);
    void unit_set_faction(void *, s32);
    s32 sim_dir_effect_get(void *);
    extern M2C_UNK data_02149650;
    extern s32 g_entity_manager_task;
    s32 category, entity, teamEntry;

    category = M2C_FIELD(M2C_FIELD((void *)actor, void **, 8), u8 *, SIM_ENT_UNIT_CATEGORY);
    entity = 0;
    switch (category) {
    case ENTITY_CAT_GATE:
        entity = effect_alloc(ENTITY_SPAWN_ALLOC_SIZE, &data_02149650, ENTITY_SPAWN_GATE_EFFECT);
        if (entity)
            entity = ((s32 (*)(s32, Pair *, s32))sim_gate_entity_init)(entity, ref, actor);
        break;
    case ENTITY_CAT_LARGE:
        entity = effect_alloc(ENTITY_SPAWN_ALLOC_SIZE, &data_02149650, ENTITY_SPAWN_BRIDGE_EFFECT);
        if (entity)
            entity = sim_bridge_entity_init(entity, ref, actor);
        break;
    default:
        entity = effect_alloc(ENTITY_SPAWN_ALLOC_SIZE, &data_02149650, ENTITY_SPAWN_UNIT_EFFECT);
        if (entity)
            entity = sim_unit_entity_init(entity, ref, actor);
        break;
    }
    M2C_FIELD(M2C_FIELD(*((void ***)&g_entity_manager_task + 1), void **, ENTITY_LIST_ARRAY), s32 *, (s32)ref->b0 * ENTITY_LIST_STRIDE) = entity;
    unit_set_faction((void *)entity, faction);
    teamEntry = sim_dir_effect_get((void *)faction);
    if (teamEntry)
        M2C_FIELD((void *)entity, u8 *, SIM_ENT_UNIT_INDEX) = M2C_FIELD((void *)teamEntry, u8 *, TEAM_REF_LIST_INDEX_BYTE);
}

/* Per-frame tick of the entity manager: when the +88 refresh flag is set, rebuild
 * world-space fx markers on the entities named by the query result's ByteBoardPos
 * list (+248/+252), clear the flag, then step the active action of every entity in
 * the manager's list (+8/+12). NOTE (same execution): no other function in this
 * build performs this combined marker-refresh + entity-step pass. */
void sim_entity_manager_frame_update(void *mgr) {
    void get_query_state(void);
    void get_query_team_ref(void);
    void *get_other_team_state(void);
    void *get_entity_at_query_pos(void *);
    void *get_unit_world_pos(void *, s32);
    void fx_add_whole(void *, void *, s32);
    void vector2f_init_xy(void *, void *, void *);
    void sim_entity_set_position_fx(void *, void *, void *, s32, s32);
    void sim_entity_action_step(void);
    extern M2C_UNK data_02149650;
    extern s32 g_entity_manager_task;
    register void *queryResult;
    register s32 tileIndex;
    register s32 tileOffset;
    register void *taskSlot;
    register s32 entityIndex;
    register s32 entityOffset;
    s32 entityCount;
    void *entity, *p;
    u8 tileFx[4];
    u8 worldVec[12];
    if (M2C_FIELD(mgr, u8 *, SIM_MGR_QUERY_REFRESH_FLAG)) {
        get_query_state();
        get_query_team_ref();
        queryResult = get_other_team_state();
        if (queryResult && M2C_FIELD(queryResult, s32 *, QUERY_RESULT_POS_COUNT) > (tileIndex = 0)) {
            tileOffset = 0;
            do {
                entity = get_entity_at_query_pos((u8 *)M2C_FIELD(queryResult, void **, QUERY_RESULT_POS_LIST) + tileOffset);
                if (entity) {
                    p = get_unit_world_pos(entity, 0);
                    fx_add_whole(tileFx, (u8 *)p + 4, 1);
                    p = get_unit_world_pos(entity, 0);
                    vector2f_init_xy(worldVec, tileFx, (u8 *)p + 8);
                    sim_entity_set_position_fx(entity, worldVec, &data_02149650, 356, 0);
                }
                tileIndex++;
                tileOffset += 2;
            } while (tileIndex < M2C_FIELD(queryResult, s32 *, QUERY_RESULT_POS_COUNT));
        }
        M2C_FIELD(mgr, u8 *, SIM_MGR_QUERY_REFRESH_FLAG) = 0;
    }
    taskSlot = &g_entity_manager_task;
    entityIndex = 0;
    p = M2C_FIELD(taskSlot, void **, 4);
    entityCount = M2C_FIELD(p, s32 *, ENTITY_LIST_COUNT);
    if (entityCount > 0) {
        entityOffset = 0;
        do {
            if (M2C_FIELD(M2C_FIELD(p, void **, ENTITY_LIST_ARRAY), s32 *, entityOffset))
                sim_entity_action_step();
            p = M2C_FIELD(taskSlot, void **, 4);
            entityIndex++;
            entityOffset += 4;
            entityCount = M2C_FIELD(p, s32 *, ENTITY_LIST_COUNT);
        } while (entityIndex < entityCount);
    }
}

void *func_0205c9b4(void *unusedManager, u8 *boardPos) {
    extern s32 g_entity_manager_task;
    void *manager;
    void *entity;
    u8 slot;

    /* Finds the entity at a queried board position: boardPos[0] indexes the
     * manager's entity list and boardPos[1] must match the entity's cursor y byte;
     * returns NULL for an out-of-range slot, an empty slot or a y mismatch. The
     * manager argument is ignored in favour of the global task's pool. This is
     * sim_entity_pool_find. NOTE (same execution): magic_influence_pool_find and
     * spell_target_pool_find run the same indexed pool find with other pools and tag bytes. */
    slot = boardPos[0];
    manager = *((void ***)&g_entity_manager_task + 1);
    if ((s32)slot >= M2C_FIELD(manager, s32 *, ENTITY_LIST_COUNT)) {
        return NULL;
    }
    entity = M2C_FIELD(M2C_FIELD(manager, void **, ENTITY_LIST_ARRAY), void **, (s32)slot * ENTITY_LIST_STRIDE);
    if (entity != NULL) {
        if (M2C_FIELD(entity, u8 *, SIM_ENT_CURSOR_PAIR_Y) == boardPos[1]) {
            return entity;
        }
    }
    return NULL;
}

/* Base-construct a freshly allocated sim entity as a gate and install the gate
 * vtable at offset 0. NOTE (same execution): sim_bridge_entity_init runs the same
 * base-init/vtable-install skeleton with g_sim_bridge_vtable plus two extra flag
 * clears, and sim_waiting_to_die_entity_command_construct follows the same
 * init/vtable/byte-clear pattern for another entity kind; none is a byte-identical
 * whole-function twin. */
M2C_UNK **sim_gate_entity_init(M2C_UNK **gate) {
    M2C_UNK sim_unit_entity_init_alt();
    extern M2C_UNK g_sim_gate_vtable;
    sim_unit_entity_init_alt();
    *gate = &g_sim_gate_vtable;
    return gate;
}

/* Gate vtable slot 0 (release without free): run the shared sim-entity child
 * cleanup, then hand the gate handle back to the caller. NOTE (same execution):
 * sim_gate_slot_01 runs this identical cleanup sequence with a trailing
 * effect_free, and sim_bridge_slot_00 / sim_collectable_item_slot_00 use the
 * same cleanup-then-return-handle skeleton with their own helpers. */
s32 sim_gate_slot_00(s32 gate) {
    M2C_UNK sim_entity_cleanup_children();
    sim_entity_cleanup_children();
    return gate;
}

s32 sim_gate_slot_01(s32 gate) {
    /* Gate vtable slot 1 (destroy + free): release the gate's child entities and
     * effects, then free the gate block itself.  NOTE (same execution):
     * sim_gate_slot_00 runs the identical child-cleanup sequence without the
     * trailing effect_free; sim_bridge_slot_00/_01 and
     * sim_collectable_item_slot_00/_01 follow the same slot-0/slot-1 pattern
     * with different cleanup helpers. */
    sim_entity_cleanup_children();
    effect_free(gate);
    return gate;
}

/* Gate vtable slot 04: hand the gate straight to sim_gate_walk_footprint_tiles,
 * which walks the gate's catalog part shape and computes (but discards) every
 * covered board tile.  The compiler emits a bare `ldr r12, [pc]; bx r12` tail
 * branch, so the incoming gate handle is forwarded untouched.
 * SAME EXECUTION: field_floor_palette_init_thunk and window_effect_clear_link_thunk
 * are the same parameterless one-call tail-call thunks (identical ldr/bx shape);
 * the footprint walk itself shares its tile walk with sim_bridge_unmark_footprint
 * and sim_bridge_slot_05's refresh, which unmark each computed tile. */
void sim_gate_slot_04(void) {
    void sim_gate_walk_footprint_tiles();
    sim_gate_walk_footprint_tiles();
}

/* Gate vtable slot 5 (post map change): runs the gate's empty pre-notify hook and
 * then shows the "map changed" text effect for the gate unit.
 * NOTE (same execution): sim_bridge_slot_05 ends with this same
 * sim_unit_notify_post_map_changed_text call but first runs a deploy scan and
 * footprint-tile refresh; other sim-entity *_slot_05 handlers share the
 * "run a pre-notify hook, then notify the text" skeleton. */
void sim_gate_slot_05(void *gate) {
    M2C_UNK sim_unit_notify_post_map_changed_text(void *);
    void sim_gate_post_map_changed_noop(void);
    sim_gate_post_map_changed_noop();
    sim_unit_notify_post_map_changed_text(gate);
}

/* sim_gate_slot_04's helper: walks the width/height of the gate's catalog part
 * footprint, forming each covered tile's board position (gate tile + offset).
 * The computed position is not used. Same execution as sim_bridge_unmark_footprint
 * and sim_bridge_slot_05's tile-refresh walk, which hand each position to
 * sim_entity_unmark_footprint_tile instead of discarding it. */
void sim_gate_walk_footprint_tiles(void *gate) {
    void *catalog_get_part_offset(s32);
    void vector2u8_init(void *);
    s32 get_unit_board_pos(void *, s32);
    void add_byte_board_pos(void *, s32, void *);
    ByteBoardPos offset;
    M2C_UNK boardPos[2];
    s32 unitPos;
    void *partShape;

    partShape = catalog_get_part_offset(M2C_FIELD(gate, s32 *, SIM_ENT_INFO_PTR));
    vector2u8_init(&offset);
    unitPos = get_unit_board_pos(gate, 0);
    for (offset.y = 0; (u32)offset.y < (u32)M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT); offset.y++) {
        for (offset.x = 0; (u32)offset.x < (u32)M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH); offset.x++) {
            add_byte_board_pos(boardPos, unitPos, &offset);
        }
    }
}

/* Gate vtable slot 6 (post map change): the gate's empty pre-notify hook, called
 * before sim_gate_slot_05 shows the "map changed" text effect. The gate keeps no
 * per-map-change state, so the hook deliberately does nothing (a bare `bx lr`).
 * SAME EXECUTION: sim_gate_slot_07 and sim_magic_influenced_unit_stats_destructor_noop
 * are also empty parameterless no-ops with the identical body. */
void sim_gate_post_map_changed_noop(void) {
}

/* Gate vtable slot 7: the gate's final no-op hook; the gate keeps no per-slot
 * state, so it just returns (a bare `bx lr`). SAME EXECUTION: the empty
 * parameterless no-ops sim_gate_post_map_changed_noop (slot 6),
 * sim_magic_influenced_unit_stats_destructor_noop and noop_destructor are byte-identical. */
void sim_gate_slot_07(void) {
}

void *sim_magic_influenced_unit_stats_init(void *stats, s32 catalog) {
    void unit_stats_seed_from_catalog(void *);
    void mem_fill_bytes(void *, s32, s32);
    extern u8 sim_magic_influenced_unit_stats_vtable[8];

    /* Construct a unit's magic-influenced stats sub-block: install the vtable
     * and catalog object, seed the five base stats, and zero both sets of
     * effect counters. SAME EXECUTION: recalc_unit_stats re-seeds and rescales
     * the same stat slots, but installs no vtable and clears no counters. */
    M2C_FIELD(stats, void **, UNIT_STATS_VTABLE) = sim_magic_influenced_unit_stats_vtable;
    M2C_FIELD(stats, s32 *, UNIT_STATS_CATALOG) = catalog;
    M2C_FIELD(stats, s16 *, UNIT_STATS_STAT_24) = 1;
    unit_stats_seed_from_catalog(stats);
    mem_fill_bytes((u8 *)stats + UNIT_STATS_COUNTER_CUR, 0, 10);
    mem_fill_bytes((u8 *)stats + UNIT_STATS_COUNTER_PREV, 0, 10);
    return stats;
}

/* Magic-influenced unit-stats vtable slot 0: the base destructor. A stats block
 * owns nothing of its own (its counters and stats are plain fields), so this
 * hook has nothing to release and deliberately does nothing (a bare `bx lr`).
 * SAME EXECUTION: the other empty no-op destructors, e.g. noop_destructor,
 * sim_gate_post_map_changed_noop and sim_gate_slot_07. */
void sim_magic_influenced_unit_stats_destructor_noop(void) {
}

/* Deleting destructor (vtable slot 01) for a magic-influenced unit stats block:
 * free the stats block with effect_free and return the same block pointer.
 * NOTE (same execution): byte-identical to sim_unload_action_slot_01,
 * sim_direct_vector_seeker_slot_01, sim_seeker_base_slot_01 and
 * unit_container_effect_delete, which all free their block and return it. */
s32 sim_magic_influenced_unit_stats_slot_01(s32 stats) {
    M2C_UNK effect_free();
    effect_free();
    return stats;
}

/* Return a pointer to the Q12 copy of the field at +8 of a sim sub-record, scaled by
 * the entity manager's global scale. When INPUT_FLAG_DOUBLE_SIM_SCALE is set and the
 * scale is under ENTITY_SCALE_DOUBLE_THRESHOLD (2.0), the scale is doubled in place
 * first. NOTE (same execution): no byte-identical twin is known; the sibling slot
 * handlers on the same sub-record read different fields and do not scale them. */
void *get_scaled_sim_offset(void *subRecord) {
    void *getInputFlags(void);
    void fx_mul12_scale_in_place(void *, s32 *, s32);
    void fx_mul12(void *, void *, s32 *);
    extern s32 g_sim_world_scale;
    s32 doubledScale;
    s32 scaledOffset;

    if (M2C_FIELD(getInputFlags(), u8 *, INPUT_FLAG_DOUBLE_SIM_SCALE) != 0 &&
        g_sim_world_scale < ENTITY_SCALE_DOUBLE_THRESHOLD) {
        fx_mul12_scale_in_place(&doubledScale, &g_entity_manager.scale, 2);
    }
    fx_mul12(&scaledOffset, (u8 *)subRecord + 8, &g_entity_manager.scale);
    return &scaledOffset;
}
#pragma cplusplus off
/* Returns the address of a unit stats record's +16 "one" field (Q12 1.0,
 * seeded by unit_stats_seed_from_catalog).
 * NOTE (same execution): byte-identical to sim_action_get_referenced_entity,
 * which also returns arg + 16. */
s32 unit_stats_stat_16_addr(s32 stats) {
    return stats + UNIT_STATS_STAT_16;
}

/* Read a unit's body radius: the catalog-seeded u8 stat at UNIT_STATS_STAT_20,
 * which combat callers consume as a fixed-point radius.
 * NOTE (same execution): no byte-identical twin; the sibling stat getters read
 * other UNIT_STATS slots at another width. */
u8 unit_stats_get_body_radius(void *stats) {
    return M2C_FIELD(stats, u8 *, UNIT_STATS_STAT_20);
}

/* Read a unit stats block's signed 16-bit stat at UNIT_STATS_STAT_22, the
 * catalog-seeded value the idle-mine command credits to the team's direction
 * effect (doubled for the owning team when the double-score input flag is set).
 * NOTE (same execution): unit_stats_yield_count_get reads the neighbouring +24
 * stat; no other matched function is byte-identical to this getter. */
u16 unit_stats_get_stat_22(void *stats) {
    return M2C_FIELD(stats, u16 *, UNIT_STATS_STAT_22);
}

/* Read a unit's yield count: the u16 stat at +24, used as the harvest bonus
 * multiplier. */
u16 unit_stats_yield_count_get(void *stats) {
    return M2C_FIELD(stats, u16 *, UNIT_STATS_STAT_24);
}

/* Seed a unit's five catalog-derived base stats before effects are applied:
 * copy the catalog info block's s32 stat into the stats block's +8 slot, read the
 * u16/u8/u8 stats from the catalog's item-info block into +12/+20/+22, and set
 * the +16 stat to 1.0 (4096 in 12.12 fixed point).
 * NOTE (same execution): recalc_unit_stats writes these same five stat slots back
 * after scaling and sim_magic_influenced_unit_stats_init builds the surrounding stats block (vtable,
 * counters) before calling this seed; no byte-identical whole-function twin exists. */
void unit_stats_seed_from_catalog(void *stats) {
    M2C_UNK fx_copy(void *, s32 *);
    s32 baseStat;
    s32 one;

    baseStat = M2C_FIELD(M2C_FIELD(M2C_FIELD(stats, void **, UNIT_STATS_CATALOG), void **, CATALOG_INFO), s32 *, CATALOG_INFO_BASE_STAT);
    fx_copy(stats + UNIT_STATS_STAT_8, &baseStat);
    M2C_FIELD(stats, u16 *, UNIT_STATS_STAT_12) = (u16)M2C_FIELD(M2C_FIELD(M2C_FIELD(stats, void **, UNIT_STATS_CATALOG), void **, CATALOG_ITEM_INFO), u16 *, CATALOG_ITEM_STAT_104);
    one = 4096;
    fx_copy(stats + UNIT_STATS_STAT_16, &one);
    M2C_FIELD(stats, u8 *, UNIT_STATS_STAT_20) = (u8)M2C_FIELD(M2C_FIELD(M2C_FIELD(stats, void **, UNIT_STATS_CATALOG), void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_STAT_109);
    M2C_FIELD(stats, s16 *, UNIT_STATS_STAT_22) = (s16)M2C_FIELD(M2C_FIELD(M2C_FIELD(stats, void **, UNIT_STATS_CATALOG), void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_STAT_108);
}

u16 unit_pair_stat_with_catalog_modifier(void *stats, void *otherCatalog) {
    s32 catalog_pair_grid_lookup(u16, u16);
    s32 result;

    /* Unit's +12 stat plus the signed pair-grid modifier between its own catalog
     * id and otherCatalog's id, floored at 1 and returned as u16.
     * SAME EXECUTION: no byte-identical twin. catalog_pair_grid_lookup supplies
     * the modifier from the two catalog ids; unit_stats_seed_from_catalog seeds
     * the +12 stat adjusted here. */
    result = M2C_FIELD(stats, u16 *, UNIT_STATS_STAT_12) + catalog_pair_grid_lookup(M2C_FIELD(M2C_FIELD(M2C_FIELD(stats, void **, UNIT_STATS_CATALOG), void **, CATALOG_INFO), u16 *, CATALOG_ID),
                                                        M2C_FIELD(M2C_FIELD(otherCatalog, void **, CATALOG_INFO), u16 *, CATALOG_ID));
    if (result < 1) {
        result = 1;
    }
    return (u16)result;
}

/* Recompute the six fixed-point (12.12) stats in `stats` from their base values
 * and the active effect list `effects`.
 *  - unit_stats_seed_from_catalog seeds the base stats from the unit's data source.
 *  - Effects of kind 1 (field 8 == 1) multiply four of the stats.
 *  - The five up/down counter pairs at stats+26..+43 are rolled over (current
 *    copied to previous by msl_memcpy/memcpy, then cleared with
 *    mem_fill_bytes/memset) and updated from kind-0 effects; each attribute's
 *    net delta scales one stat up or down.
 *  - All six values are written back in their original widths.
 * Execution-equivalent helpers: fx_mul12_scale_q12_in_place_and_out and fx_mul12_scale_in_place_and_out both compute
 * (*value * factor + 2048) >> 12 into `value` and a second output, and
 * fx_copy is a plain s32 copy (*dst = *src). */
void recalc_unit_stats(void *stats, void *effects) {
    void unit_stats_seed_from_catalog(void *);
    s32 find_upgrade_magic_influence(void *);
    s32 upgrade_influence_stat0_scale(s32);
    s32 upgrade_influence_stat1_scale(s32);
    s32 upgrade_influence_stat3_scale(s32);
    s32 upgrade_influence_get_info_field_28(s32);
    void fx_mul12_scale_q12_in_place_and_out(s32 *, s32 *, s32);
    void msl_memcpy(void *, void *, s32);
    void mem_fill_bytes(void *, s32, s32);
    s32 find_stat_buf_magic_influence(void *);
    M2C_UNK fx_copy(void *, s32 *);
    void fx_mul12_scale_in_place_and_out(void *, void *, void *);

    s32 scaled[6];
    s8 netDelta[5];

    s32 scale0;
    s32 scale1;
    s32 scale2;
    s32 scale3;
    s32 scale4;
    s32 mulOut0;
    s32 mulOut1;
    s32 mulOut2;
    s32 mulOut3;
    s32 scaleConst0;
    s32 scaleCopy0;
    s32 scaleOut0;
    s32 scaleConst1;
    s32 scaleCopy1;
    s32 scaleOut1;
    s32 scaleConst2;
    s32 scaleCopy2;
    s32 scaleOut2;
    s32 scaleConst3;
    s32 scaleCopy3;
    s32 scaleOut3;
    s32 scaleConst4;
    s32 scaleCopy4;
    s32 scaleOut4;
    s32 statCopy0;
    s32 statCopy1;

    s32 k;
    s32 mulEffect;
    s32 m;
    s32 effectCount;
    s32 addEffect;
    s32 attr;
    s8 amount;
    s8 *counter;

    unit_stats_seed_from_catalog(stats);

    scaled[5] = *(s32 *)((u8 *)stats + 8);
    k = 0;
    scaled[4] = (s32) * (u16 *)((u8 *)stats + 12) << 12;
    scaled[3] = *(s32 *)((u8 *)stats + 16);
    scaled[2] = (s32) * (u8 *)((u8 *)stats + 20) << 12;
    scaled[1] = (s32) * (u16 *)((u8 *)stats + 22) << 12;
    scaled[0] = 4096;

    for (; k < *(s32 *)((u8 *)effects + 8); k++) {
        mulEffect = find_upgrade_magic_influence((u8 *)*(void **)((u8 *)effects + 4) + k * 2);
        if (mulEffect != 0) {
            fx_mul12_scale_q12_in_place_and_out(&mulOut0, &scaled[5], upgrade_influence_stat0_scale(mulEffect));
            fx_mul12_scale_q12_in_place_and_out(&mulOut1, &scaled[4], upgrade_influence_stat1_scale(mulEffect));
            fx_mul12_scale_q12_in_place_and_out(&mulOut2, &scaled[3], upgrade_influence_stat3_scale(mulEffect));
            fx_mul12_scale_q12_in_place_and_out(&mulOut3, &scaled[2], upgrade_influence_get_info_field_28(mulEffect));
        }
    }

    msl_memcpy((u8 *)stats + 26, (u8 *)stats + 36, 10);
    mem_fill_bytes((u8 *)stats + 26, 0, 10);
    mem_fill_bytes(netDelta, 0, 5);

    effectCount = *(s32 *)((u8 *)effects + 8);
    for (m = 0; m < effectCount; m++) {
        addEffect = find_stat_buf_magic_influence((u8 *)*(void **)((u8 *)effects + 4) + m * 2);
        if (addEffect != 0) {
            attr = *(s32 *)(addEffect + 20);
            amount = (s8) * (s32 *)(addEffect + 24);
            netDelta[attr] += amount;
            if (amount > 0) {
                counter = (s8 *)stats + attr * 2;
                counter[26]++;
            } else if (amount < 0) {
                counter = (s8 *)stats + attr * 2;
                counter[27]++;
            }
        }
    }

    if (effectCount == 0) {
        mem_fill_bytes((u8 *)stats + 36, 0, 10);
    }

    if (netDelta[0] != 0) {
        scale0 = 0;
        if (netDelta[0] > 0) {
            scale0 = 6144;
        } else {
            scaleConst0 = 2731;
            fx_copy(&scale0, &scaleConst0);
        }
        scaleCopy0 = scale0;
        fx_mul12_scale_in_place_and_out(&scaleOut0, &scaled[5], &scaleCopy0);
    }

    if (netDelta[1] != 0) {
        scale1 = 0;
        if (netDelta[1] > 0) {
            scale1 = 8192;
        } else {
            scaleConst1 = 2048;
            fx_copy(&scale1, &scaleConst1);
        }
        scaleCopy1 = scale1;
        fx_mul12_scale_in_place_and_out(&scaleOut1, &scaled[4], &scaleCopy1);
    }

    if (netDelta[2] != 0) {
        scale2 = 0;
        if (netDelta[2] <= 0) {
            scale2 = 8192;
        } else {
            scaleConst2 = 2048;
            fx_copy(&scale2, &scaleConst2);
        }
        scaleCopy2 = scale2;
        fx_mul12_scale_in_place_and_out(&scaleOut2, &scaled[3], &scaleCopy2);
    }

    if (netDelta[3] != 0) {
        scale3 = 0;
        if (netDelta[3] > 0) {
            scale3 = 8192;
        } else {
            scaleConst3 = 2048;
            fx_copy(&scale3, &scaleConst3);
        }
        scaleCopy3 = scale3;
        fx_mul12_scale_in_place_and_out(&scaleOut3, &scaled[0], &scaleCopy3);
    }

    if (netDelta[4] != 0) {
        scale4 = 0;
        if (netDelta[4] > 0) {
            scale4 = 8192;
        } else {
            scaleConst4 = 2048;
            fx_copy(&scale4, &scaleConst4);
        }
        scaleCopy4 = scale4;
        fx_mul12_scale_in_place_and_out(&scaleOut4, &scaled[1], &scaleCopy4);
    }

    statCopy0 = scaled[5];
    fx_copy((s32 *)((u8 *)stats + 8), &statCopy0);
    statCopy1 = scaled[3];
    fx_copy((s32 *)((u8 *)stats + 16), &statCopy1);

    *(u16 *)((u8 *)stats + 22) = (u16)(scaled[1] >> 12);
    *(u8 *)((u8 *)stats + 20) = (u8)(scaled[2] >> 12);
    *(u16 *)((u8 *)stats + 12) = (u16)(scaled[4] >> 12);
    *(u16 *)((u8 *)stats + 24) = (u16)(scaled[0] >> 12);
}

void fx_mul12_scale_q12_in_place_and_out(s32 *resultOut, s32 *valueInOut, s32 q12Factor) {
    /* Multiply the Q12 value by the Q12 factor passed by value, round to nearest with
     * FX_Q12_ROUND_BIAS and shift down by FX_Q12_SHIFT, then store the result both in
     * place and through resultOut. NOTE (same execution): fx_mul12_scale_in_place_and_out
     * and fx_mul12_scale_whole_in_place compute the same rounded product; they differ
     * only in taking the factor by pointer or as a whole number. */
    s64 product = (s64)*valueInOut * (s64)q12Factor;
    s32 scaled = (s32)((product + FX_Q12_ROUND_BIAS) >> FX_Q12_SHIFT);
    *valueInOut = scaled;
    *resultOut = scaled;
}

#pragma opt_common_subs off
/* For unit slot `slot`, report in outXAdvanced/outYAdvanced whether the current packed
 * board x/y advanced past the compared values, and in outActive whether either current
 * coordinate is nonzero.  NOTE (same execution): no byte-identical twin. */
void sim_unit_pos_change_flags(s8 *posTable, s32 slot, s8 *outXAdvanced, s8 *outYAdvanced, s8 *outActive) {
    s8 *unitPos;
    *outXAdvanced = 0;
    unitPos = posTable + slot * 2;
    if (unitPos[UNIT_POS_TABLE_CUR_X] - unitPos[UNIT_POS_TABLE_PREV_X] > 0) {
        *outXAdvanced = 1;
    }
    *outYAdvanced = 0;
    unitPos = posTable + slot * 2;
    if (unitPos[UNIT_POS_TABLE_CUR_Y] - unitPos[UNIT_POS_TABLE_PREV_Y] > 0) {
        *outYAdvanced = 1;
    }
    unitPos = posTable + slot * 2;
    *outActive = (unitPos[UNIT_POS_TABLE_CUR_X] != 0) || (unitPos[UNIT_POS_TABLE_CUR_Y] != 0);
}
#pragma opt_common_subs reset
s32 sim_projectile_entity_init(s32 entity, Pair *spawnPos, s32 catalogObj) {
    void *sim_entity_construct(void *, u8 *, s32);
    M2C_UNK get_current_ref();
    void pair_vec_init(void *, s32);
    void entity_ref_list_reset_count(void *);
    void pair_vec_push(void *, Pair);
    extern M2C_UNK g_sim_projectile_vtable;
    extern M2C_UNK g_sim_effect_entity_refs;
    Vec2b *ref;

    /* Base-construct the sim entity, install the projectile vtable and catalog record,
       copy the two current board refs into the unit/target fields, register the spawn
       tile in the global effect-ref vector and clear the entity's own ref vector.
       NOTE (same execution): no byte-identical whole twin; the sim_entity_construct
       prefix and current-ref copies are shared with collectable_item_menu_entity_init
       and the other derived sim entity constructors. */
    sim_entity_construct((void *)entity, (u8 *)spawnPos, catalogObj);
    M2C_FIELD(entity, void **, 0) = &g_sim_projectile_vtable;
    M2C_FIELD(entity, s32 *, SIM_ENT_UNIT_INFO) = catalogObj;
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)entity + SIM_PROJECTILE_UNIT_REF) = *ref;
    ref = (Vec2b *)get_current_ref();
    *(Vec2b *)((u8 *)entity + UNIT_ARC_TARGET_TILE) = *ref;
    pair_vec_init((u8 *)entity + SIM_PROJECTILE_ENTITY_REFS, 1);
    M2C_FIELD(entity, s32 *, 384) = 0;
    M2C_FIELD(entity, u8 *, 388) = 0;
    pair_vec_push(&g_sim_effect_entity_refs, *spawnPos);
    entity_ref_list_reset_count((u8 *)entity + SIM_PROJECTILE_ENTITY_REFS);
    return entity;
}

/* Projectile-effect vtable slot 00 destructor: clear the selected-unit refs whose
 * active action no longer targets the projectile's query tiles, then release the
 * entity-ref pair_vec and hand the entity back to the generic sim-entity cleanup.
 * Same execution as sim_projectile_slot_01 (identical cleanup walk); this slot
 * omits the trailing effect_free. The cleanup tail sim_entity_cleanup_common is itself
 * byte-identical to sim_entity_destroy. */
void *sim_projectile_slot_00(void *arg0) {
    M2C_UNK sim_entity_cleanup_common(void *);
    M2C_UNK sim_projectile_remove_global_ref(void *);
    M2C_UNK unit_pos_list_remove_ref(s32, void *);
    void *get_selected_unit(s32);
    s32 get_selectable_unit_at_queried_pos(s32);
    s32 same_unit_ref(s32, s32);
    M2C_UNK array_entity_ref_slot_00(void *);
    extern M2C_UNK g_sim_projectile_vtable;
    register void *selectedUnit;
    s32 queryFirst;
    s32 noSelectedUnit;
    long i;
    s32 unitAtQuery;
    s32 clearRef;
    void **selectedAction;
    long queryOff;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &g_sim_projectile_vtable;
    selectedUnit = get_selected_unit(arg0 + SIM_PROJECTILE_UNIT_REF);
    if (selectedUnit == NULL) {
        noSelectedUnit = 1;
    } else {
        noSelectedUnit = 0;
    }
    i = 0;
    if ((s32)M2C_FIELD(arg0, s32 *, SIM_PROJECTILE_QUERY_COUNT) > 0) {
        queryOff = 0;
        do {
            queryFirst = M2C_FIELD(arg0, s32 *, SIM_PROJECTILE_QUERY_FIRST);
            unitAtQuery = get_selectable_unit_at_queried_pos(queryFirst + queryOff);
            if (unitAtQuery != 0) {
                clearRef = 1;
                if ((selectedUnit != NULL) && (selectedAction = M2C_FIELD(selectedUnit, void ***, SIM_ENT_ACTION), (selectedAction != NULL))) {
                    if (((*(s32(**)(void *))(*(s32 *)selectedAction + 8))(selectedAction) != 0) &&
                        (same_unit_ref(
                             (*(s32(**)(void *))(*(s32 *)M2C_FIELD(selectedUnit, void ***, SIM_ENT_ACTION) + 16))(M2C_FIELD(selectedUnit, void ***, SIM_ENT_ACTION)),
                             queryFirst + queryOff) != 0)) {
                        clearRef = 0;
                    }
                }
                if ((clearRef == 0) && (noSelectedUnit == 0)) {

                } else {
                    unit_pos_list_remove_ref(unitAtQuery, arg0 + SIM_PROJECTILE_UNIT_REF);
                }
            }
            ++i;
            queryOff += 2;
        } while (i < M2C_FIELD(arg0, s32 *, SIM_PROJECTILE_QUERY_COUNT));
    }
    sim_projectile_remove_global_ref(arg0 + SIM_PROJECTILE_QUERY_REF);
    array_entity_ref_slot_00(arg0 + SIM_PROJECTILE_ENTITY_REFS);
    sim_entity_cleanup_common(arg0);
    return arg0;
}

/* Vtable slot 02 of the assist-structure (shop-menu) entity command: a constant
 * query answer of 0 (false), alongside slot 03/04's empty/no-op hooks, because the
 * shop menu never enters a combat state.
 * NOTE (same execution): sim_assist_structure_entity_command_slot_03
 * (src/auto/main_0203A8BC.c) is byte-identical; the attack, combat and patrol
 * command slot_02 hooks are the same one-line getter but answer 1 (enabled). */
s32 sim_assist_structure_entity_command_slot_02(void) {
    return 0;
}

void sim_assist_structure_entity_command_slot_04(void) {
    /* Assist-structure (shop-menu) command vtable slot 04: a bare tail-call alias
     * of get_current_ref, which resolves the current two-byte query ref pair; the
     * result is discarded. NOTE (same execution): get_current_ref,
     * current_query_ref_pair and get_current_query_pair all tail-call
     * current_query_ref_pair_addr and execute identically; this slot forwards
     * straight to get_current_ref. */
    M2C_UNK get_current_ref();
    get_current_ref();
}
