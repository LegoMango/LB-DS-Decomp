/* 26 functions from 0x02082DCC to 0x02083CBC (main), found by ds-decomp. */
#include "common.h"

void func_0208382c(void *arg0, void *arg1);
void scripting_macro_case0_update_other_team_kind(M2C_UNK arg0, void *arg1);

#pragma cplusplus on
/* Owner vtable of a gfx-list container: release_item disposes of one item. */
struct GfxListContainerVtbl {
    virtual void m0();
    virtual void m1();
    virtual void release_item(void *item);
};
#pragma cplusplus reset

extern M2C_UNK g_sim_rng_context;
extern void *g_item_ref_list;
extern void *g_entity_manager;
extern void *g_spell_target_pool;
extern void *g_magic_influence_pool;
extern void *data_02155168;
extern void *g_sim_scan_manager;
extern void *data_02155164;
extern void *g_spell_source_tracker;
extern M2C_UNK g_sim_simulation_vtable;
extern M2C_UNK g_sim_rng_vtable;
extern M2C_UNK g_effect_task_mgr;
extern M2C_UNK g_script_macro_action_owner;

s32 sim_pool_destroy_embedded_arrays(s32 pool) {
    extern M2C_UNK byte_vector_dtor;
    M2C_UNK ptr_array_slot_00(s32);

    /* Destroy a reference pool's three embedded arrays through their slot-00
     * destructors: per-slot generations (+64), free-slot queue (+40) and effect
     * pointers (+4). NOTE (same execution): sim_index_and_instance_pool_slot_00
     * (main_02081DD0.c) is byte-identical and tears down the same REF_POOL_* layout. */
    ((M2C_UNK (*)(s32))&byte_vector_dtor)(pool + REF_POOL_GENERATIONS_ARRAY);
    ((M2C_UNK (*)(s32))&byte_vector_dtor)(pool + REF_POOL_QUEUE_ARRAY);
    ptr_array_slot_00(pool + REF_POOL_EFFECTS_ARRAY);
    return pool;
}

/* Acquire a two-byte (slot, generation) target ref from a ref pool: refill the
 * free-slot and generation arrays when the queue is empty, then pop a slot,
 * bump its generation and write the pair to outRef. Returns 0 (with the shared
 * default ref copied out) when the pool is exhausted. Intended name:
 * target_ref_pool_acquire. NOTE (same execution): no byte-identical twin is
 * known; sibling reserve helpers share only the refill-then-pop skeleton. */
s32 pool_reserve_ref(void *pool, void *outRef) {
    M2C_UNK array_s32_push(void *, s32);
    void array_u8_push(void *, u8);
    s32 array_u8_erase_at(void *, s32);
    void ref_pair_set_bytes(void *, s32, u8);
    void *current_query_ref_pair_addr();
    void *defaultRef;
    u8 *generations;
    s32 slot;

    if (M2C_FIELD(pool, s32 *, REF_POOL_QUEUE_COUNT) == 0) {
        if (M2C_FIELD(pool, s32 *, REF_POOL_EFFECT_COUNT) != REF_POOL_MAX_SLOTS) {
            array_s32_push((u8 *)pool + REF_POOL_EFFECTS_ARRAY, 0);
            array_u8_push((u8 *)pool + REF_POOL_GENERATIONS_ARRAY, 0);
            array_u8_push((u8 *)pool + REF_POOL_QUEUE_ARRAY, (M2C_FIELD(pool, s32 *, REF_POOL_EFFECT_COUNT) - 1) & REF_POOL_MAX_SLOTS);
        } else {
            defaultRef = current_query_ref_pair_addr();
            M2C_FIELD(outRef, u8 *, 0) = M2C_FIELD(defaultRef, u8 *, 0);
            M2C_FIELD(outRef, u8 *, 1) = M2C_FIELD(defaultRef, u8 *, 1);
            return 0;
        }
    }
    slot = array_u8_erase_at((u8 *)pool + REF_POOL_QUEUE_ARRAY, M2C_FIELD(pool, s32 *, REF_POOL_QUEUE_COUNT) - 1);
    generations = (u8 *)M2C_FIELD(pool, s32 *, REF_POOL_GENERATIONS_DATA);
    ref_pair_set_bytes(outRef, slot, generations[slot]++);
    return 1;
}

/*
 * Releases a two-byte (slot, generation) ref back to a reference pool: clears the
 * effect pointer at the ref's slot, queues that slot as free again, then overwrites
 * the ref with the current default query ref pair. NOTE (same execution): no
 * byte-identical twin. The copy-default-ref tail matches pool_reserve_ref's
 * exhausted-pool exit.
 */
void pool_release_ref(void *pool, void *ref) {
    void array_u8_push(void *, u8);
    void *current_query_ref_pair_addr();
    void *defaultRef;

    M2C_FIELD(pool, M2C_UNK **, REF_POOL_EFFECTS_DATA)[M2C_FIELD(ref, u8 *, 0)] = 0;
    array_u8_push((u8 *)pool + REF_POOL_QUEUE_ARRAY, M2C_FIELD(ref, u8 *, 0));
    defaultRef = current_query_ref_pair_addr();
    M2C_FIELD(ref, u8 *, 0) = M2C_FIELD(defaultRef, u8 *, 0);
    M2C_FIELD(ref, u8 *, 1) = M2C_FIELD(defaultRef, u8 *, 1);
}

#pragma cplusplus on
extern "C" void gfx_list_container_release_items(void *container) {
    M2C_UNK gfx_list_clear(void *);
    void array_u8_clear(void *);
    s32 itemIndex;
    void **items;
    void *item;

    /* Release every item owned by a gfx-list container through the owner's
     * virtual hook, then clear the gfx list and both embedded u8 arrays.
     * NOTE (same execution): sim_continent_manager_clear_gfx_and_groups walks the
     * same release-each-item / clear-containers skeleton, but it releases lists
     * directly and clears only one u8 array, so it is not byte-identical. */
    itemIndex = 0;
    if (M2C_FIELD(container, s32 *, GFX_LIST_CONTAINER_ITEM_COUNT) > 0) {
        do {
            items = M2C_FIELD(container, void ***, GFX_LIST_CONTAINER_ITEMS);
            item = items[itemIndex];
            if (item != NULL) {
                ((struct GfxListContainerVtbl *)container)->release_item(item);
            }
            itemIndex++;
        } while (itemIndex < M2C_FIELD(container, s32 *, GFX_LIST_CONTAINER_ITEM_COUNT));
    }
    gfx_list_clear((u8 *)container + GFX_LIST_CONTAINER_GFX_LIST);
    array_u8_clear((u8 *)container + GFX_LIST_CONTAINER_KEYS_A);
    array_u8_clear((u8 *)container + GFX_LIST_CONTAINER_KEYS_B);
}
#pragma cplusplus reset
/* Feed a buffer of scripting bytes to one slot: append it to the slot's byte queue,
 * then drive that slot's effect until the queue empties. A missing effect is created
 * from the queue's leading kind byte; a finished effect is moved to the slot's
 * pending-step list and its slot cleared. The offset local is reused as the NULL
 * value when clearing a slot. NOTE (same execution): no byte-identical twin exists. */
void sim_script_slot_process(s32 slot, void *bytes) {
    void array_u8_append(void *, void *);
    s32 script_effect_create(u8, s32);
    s32 script_effect_advance(s32, void *);
    void sim_script_slot_finish_effect(s32, void *);
    extern M2C_UNK g_script_slot_effects;
    extern M2C_UNK g_script_slot_queues;
    extern M2C_UNK g_script_slot_queue_counts;
    void *volatile *effects;
    s32 offset;
    void *queue;
    void *effect;

    offset = slot * SCRIPT_QUEUE_STRIDE;
    array_u8_append((u8 *)&g_script_slot_queues + offset, bytes);
    if (M2C_FIELD((u8 *)&g_script_slot_queue_counts + offset, s32 *, 0) <= 0) {
        return;
    }
    effects = (void *volatile *)&g_script_slot_effects;
    queue = (char *)((u8 *)&g_script_slot_queues);
    queue += (s32)(offset);
    offset = 0;
    do {
        if (effects[slot] == NULL) {
            effects[slot] = (void *)script_effect_create(M2C_FIELD(M2C_FIELD(queue, u8 **, SCRIPT_QUEUE_DATA), u8 *, 0), slot);
        }
        effect = effects[slot];
        if (effect != NULL) {
            if (script_effect_advance((s32)effect, queue) == 0) {
                return;
            }
            sim_script_slot_finish_effect(slot, effects[slot]);
            effects[slot] = (void *)offset;
        }
    } while (M2C_FIELD(queue, s32 *, SCRIPT_QUEUE_COUNT) > 0);
}

/* Append a finished script effect to its lane's pending-step list: push `step`
 * onto the per-slot s_list at g_script_slot_pending_steps[slot] (16-byte stride).
 * NOTE (same execution): sim_process_pending_script_steps drains this same list,
 * and destroy_script_slot_pending_steps runs s_list_dtor over the same array;
 * s_list_push_back shares its append skeleton with particle_list_push_back. */
void sim_script_slot_finish_effect(s32 slot, void *step) {
    M2C_UNK s_list_push_back(void *, void *);
    extern M2C_UNK g_script_slot_pending_steps;
    s_list_push_back((u8 *)&g_script_slot_pending_steps + (slot << 4), step);
}

// Same execution as the original: drains the list through each object's
// vtable slot 1, calls the vtable of any set slot, clears it, calls
// func_020ee07c, and advances list/other four times. Only the compiler's
// callee-saved register homes differ from the target.
void func_02082ff4(void) {
    /* Same execution as the target: four times drain a 16-byte list through
       vtable slot 1, destroy and clear its parallel slot, then release the
       corresponding 24-byte resource. */
    M2C_UNK *func_020f151c(void *);
    void func_020ee07c(void *);
    extern M2C_UNK data_02155324, data_02155334, data_02155374;
    M2C_UNK *other;
    M2C_UNK **slots;
    M2C_UNK *list;
    M2C_UNK *item;
    u32 i = 0;

    list = &data_02155334;
    other = &data_02155374;
    slots = (M2C_UNK **)&data_02155324;
    do {
        item = func_020f151c(list);
        if (item) {
            do {
                if (item) {
                    ((void (*)(M2C_UNK *))(*(M2C_UNK **)item)[1])(item);
                }
                item = func_020f151c(list);
            } while (item);
        }
        item = slots[i];
        if (item) {
            ((void (*)(M2C_UNK *))(*(M2C_UNK **)item)[1])(item);
        }
        slots[i] = 0;
        func_020ee07c(other);
        i++;
        list += 4;
        other += 6;
    } while (i < 4);
}
#pragma cplusplus reset
/* Drain each script lane's pending-step list, dispatching steps whose category
 * is known and silently dropping unknown categories.
 * NOTE (same execution): the empty then-branch keeps the target's branch
 * polarity; no byte-identical twin of this routine is known. */
void sim_process_pending_script_steps(void) {
    extern M2C_UNK g_script_slot_pending_steps;
    u32 slot;
    s32 category;
    s32 step;
    u8 *pending_list;

    pending_list = (u8 *)&g_script_slot_pending_steps;
    slot = 0;
    do {
        step = s_list_pop_front(pending_list);
        if (step != 0) {
            do {
                category = scripting_macro_step_classify_category(step);
                if ((category != 0) && (category != 1)) {

                } else {
                    scripting_macro_step_dispatch(rng_get_context(), step);
                }
                step = s_list_pop_front(pending_list);
            } while (step != 0);
        }
        slot += 1;
        pending_list += SCRIPT_PENDING_STEP_STRIDE;
    } while (slot < SCRIPT_SLOT_COUNT);
}

/* Destroy the four per-script-lane pending-step lists: run s_list_dtor on each
 * 16-byte list to free its nodes, leaving the array of list heads in place.
 * NOTE (same execution): destroy_script_slot_queues makes the same cxx_destroy_array
 * call over the four 24-byte script byte queues with byte_vector_dtor. */
void destroy_script_slot_pending_steps(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK data_02155334;
    extern M2C_UNK s_list_dtor;
    cxx_destroy_array(&g_script_slot_pending_steps, SCRIPT_SLOT_COUNT, SCRIPT_PENDING_STEP_STRIDE, &s_list_dtor);
}

void func_02083110(void *array) {
    void array_u8_init(void *, s8);

    /* Shared default constructor callback for byte-vector (array_u8) queues:
     * construct an empty vector in place with auto-shrink enabled. It is handed
     * to cxx_construct_array for the script byte queues, HUD byte tables and
     * query result buffers, paired with byte_vector_dtor as the destructor.
     * NOTE (same execution): no byte-identical twin; other 4-instruction wrappers
     * tail-call a different function with a constant argument. */
    array_u8_init(array, 1);
}

void destroy_script_slot_queues(void) {
    M2C_UNK cxx_destroy_array(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK g_script_slot_queues;
    extern M2C_UNK byte_vector_dtor;

    /* Tear down the four per-slot scripting byte queues: run the array_u8
     * destructor on each 24-byte lane, freeing its byte buffer.
     * NOTE (same execution): destroy_script_slot_pending_steps runs the same
     * cxx_destroy_array walk over four slots with a 16-byte s_list stride and
     * s_list_dtor; func_02082ff4 drains these queues alongside those lists. */
    cxx_destroy_array(&g_script_slot_queues, SCRIPT_SLOT_COUNT, SCRIPT_QUEUE_STRIDE, &byte_vector_dtor);
}

#pragma cplusplus on
/* Team-sim event type 2: set up the skirmish simulation for the event's active
 * directions, shuffle the direction-order tables, spawn the screen effects and
 * append each direction's message to the skirmish stats text. */
extern "C" void team_sim_event_skirmish_init(void *event) {
    s32 event_dir_mask(void *, s32);
    s32 effect_alloc(M2C_UNK, void *, s32);
    s32 simulation_init(void *, s32, s32);
    void direction_tables_shuffle(void);
    void game_rule_manager_create(s32);
    void sim_continent_manager_create(void);
    s32 event_dir_index(void *, s32);
    s32 sim_dir_effect_spawn(void *, s32, s32, s32);
    void *sim_dir_effect_get(void *);
    s32 team_sim_event_starting_funds(void *);
    void sim_dir_effect_set_value(void *, s32);
    s32 event_message_build(void *, void *, s32);
    void text_append(void *, void *);
    void text_free(void *);
    s32 event_slot_actor(void *, s32);
    s32 catalog_event_slot_blueprint_ref(void *, s32);
    void inventory_add_id(void *, s32);

    extern M2C_UNK g_skirmish_session_state;
    extern M2C_UNK g_unit_skirmish_stats;

    u8 effectIdBuf[4];
    u8 message[12];
    s32 dirBits;
    s32 dir;
    s32 actor;
    void *sim;
    s32 extraValue;
    s32 dirIndex;
    void *pool;

    dirBits = 0;
    for (dir = 0; dir < 4; dir++) {
        dirBits |= event_dir_mask(event, dir);
    }

    sim = &g_script_macro_action_owner;
    sim = (void *)effect_alloc(2232, sim, 122);
    if (sim != 0) {
        sim = (void *)simulation_init(sim, dirBits, *(s32 *)((u8 *)event + 60));
    }
    *(s32 *)((u8 *)&g_sim_rng_context + 4) = (s32)sim;
    *(u8 *)&g_sim_rng_context = 1;
    direction_tables_shuffle();
    *(u8 *)&g_sim_rng_context = 0;
    game_rule_manager_create(*(s32 *)((u8 *)event + 36));
    sim_continent_manager_create();

    *(u8 *)((u8 *)&g_skirmish_session_state + 20) = *(u32 *)((u8 *)event + 100);

    for (dirBits = 0; dirBits < 4; dirBits++) {
        if (event_dir_mask(event, dirBits) != 0) {
            dirIndex = event_dir_index(event, dirBits);
            pool = g_item_ref_list;
            sim_dir_effect_spawn(effectIdBuf, (s32)pool, event_dir_index(event, dirBits), *(s32 *)((u8 *)event + dirIndex * 4 + 240));
            effectIdBuf[1] = effectIdBuf[0];
            sim = sim_dir_effect_get(&effectIdBuf[1]);
            sim_dir_effect_set_value(sim, team_sim_event_starting_funds(event));
            event_message_build(message, event, event_dir_index(event, dirBits));
            dirIndex = (u8)event_dir_index(event, dirBits);
            text_append((u8 *)&g_unit_skirmish_stats + dirIndex * 164, message);
            text_free(message);
            for (actor = 0; actor < 4; actor++) {
                if (dirBits == event_slot_actor(event, actor)) {
                    extraValue = catalog_event_slot_blueprint_ref(event, actor);
                    if (extraValue != 0) {
                        inventory_add_id(sim_dir_effect_get(&effectIdBuf[1]), extraValue);
                    }
                }
            }
        }
    }
}
#pragma cplusplus reset
/*
 * Returns the active skirmish simulation object held in the global holder at
 * g_sim_rng_context[SIM_CTX_SIM], used as the RNG context by the script-step draws.
 * NOTE (same execution): fs_get_work_header, fs_is_initialized and
 * channel14_reset_is_busy load the same +4 word from their own global the same way.
 */
s32 rng_get_context(void) {
    extern M2C_UNK g_sim_rng_context;
    return M2C_FIELD(&g_sim_rng_context, s32 *, SIM_CTX_SIM);
}

/* Mark the active skirmish simulation as running through the global holder: set
 * SIM_OBJ_RUNNING when a simulation is installed, otherwise do nothing.
 * SAME EXECUTION: touch_cursor_suppress_if_active uses the same NULL-guarded
 * flag-store shape on a different object and flag. */
void sim_active_simulation_set_running(void) {
    extern M2C_UNK g_sim_rng_context;
    void *sim = M2C_FIELD(&g_sim_rng_context, void **, SIM_CTX_SIM);
    if (sim != NULL) {
        M2C_FIELD(sim, s8 *, SIM_OBJ_RUNNING) = 1;
    }
}

void sim_active_simulation_destroy(void) {
    extern M2C_UNK g_sim_rng_context;
    M2C_UNK sim;

    /* Destroy the active skirmish simulation held in the global holder through
     * its vtable slot 1 (sim_simulation_slot_01), then clear the global handle.
     * NOTE (same execution): magic_influence_pool_destroy,
     * spell_target_pool_destroy, spell_query_pos_list_release and func_0207b4b8
     * destroy-and-clear their own singleton with this same body. */
    sim = M2C_FIELD(&g_sim_rng_context, M2C_UNK *, SIM_CTX_SIM);
    if (sim != 0) {
        ((void (*)(M2C_UNK))(*(M2C_UNK **)sim)[SIM_VTABLE_DESTROY])(sim);
    }
    M2C_FIELD(&g_sim_rng_context, M2C_UNK *, SIM_CTX_SIM) = 0;
}

/* Return 1 when no active direction of the live simulation is still uncleared:
 * each of the four directions with an active bit must have its clear flag set,
 * otherwise the scan fails. With no simulation active it returns 0.
 * NOTE (same execution): the identical active/clear direction scan runs in
 * sim_simulation_frame_task before it finalises a finished simulation. */
s32 sim_all_active_dirs_clear(void) {
    extern M2C_UNK g_sim_rng_context;
    u32 dir;
    u8 *sim;

    sim = M2C_FIELD(&g_sim_rng_context, u8 **, SIM_CTX_SIM);
    if (sim == NULL) {
        return 0;
    }
    for (dir = 0; dir < SIM_ADJACENT_DIR_COUNT; dir++, sim++) {
        if (sim[SIM_OBJ_DIR_ACTIVE] != 0 && sim[SIM_OBJ_DIR_CLEAR] == 0) {
            return 0;
        }
    }
    return 1;
}

void rng_next_scaled(s32, M2C_UNK *, s32, M2C_UNK);
s32 rng_next_scaled_with_busy_flag(s32 context, s32 allocator, s32 kind, s32 limit) {
    u8 prevBusy = M2C_FIELD(&g_sim_rng_context, u8 *, SIM_CTX_BUSY);
    s32 result;

    /* Draw a scaled random value while the simulation is marked busy: save the
     * holder's busy byte, set it for the rng_next_scaled call, then restore it.
     * NOTE (same execution): rng_next_scaled is itself a thin rng_next_below
     * wrapper; this helper only brackets it with the busy flag. */
    M2C_FIELD(&g_sim_rng_context, u8 *, SIM_CTX_BUSY) = 1;
    result = ((s32 (*)(s32, s32, s32, s32))rng_next_scaled)(context, allocator, kind, limit);
    M2C_FIELD(&g_sim_rng_context, u8 *, SIM_CTX_BUSY) = prevBusy;
    return result;
}

/* Draws a scaled random value from the live simulation's embedded RNG: forwards to
 * rng_next_below with the RNG context at sim + SIM_OBJ_RNG_VTABLE and the caller's
 * bound, discarding the returned draw. NOTE (same execution): rng_next_scaled_with_busy_flag
 * makes this same draw but brackets it with SIM_CTX_BUSY; the underlying draw is rng_next_below. */
void rng_next_scaled(s32 sim, M2C_UNK *rngState, s32 selector, M2C_UNK bound) {
    M2C_UNK rng_next_below(s32, M2C_UNK);
    rng_next_below(sim + SIM_OBJ_RNG_VTABLE, bound);
}

/* Vtable slot 0 (non-freeing cleanup) of the standalone simulation RNG state
 * object g_sim_rng_state: a no-op that leaves the state alive; slot 1
 * (random_slot_01) frees it. NOTE (same execution): byte-identical to every
 * empty cleanup/destructor stub, e.g. vector2u8_slot_00, hud_context_noop_dtor
 * and noop_destructor. */
void sim_rng_slot_00_noop(void) {
}

s32 simulation_init(void *sim, s32 dirBits, s32 seed) {
    void event_listener_mgr_init(void *, s32);
    void spell_source_tracker_get_or_init(void);
    void func_02082ff4(void);
    void entity_manager_create(void);
    void spell_target_pool_create(void);
    void magic_influence_pool_create(void);
    void area_of_influence_manager_create(void);
    void sim_scan_manager_create(void);
    void inventory_collection_create(void);
    void *effect_task_create(void *, void *, s32, void *, void *, s32);
    void sim_simulation_frame_task(void *);
    u8 *simBytes = sim;
    u32 dir;

    /* Initialise a freshly allocated skirmish simulation object: install the
       sim/RNG vtables, seed the 3x u64 RNG state from the event seed, bring up
       the event manager and every subsystem, then register a type-10 per-frame
       effect task. The four bits of dirBits become the per-direction flags.
       SAME EXECUTION: no other function fills this 2232-byte object with this
       exact field sequence; the sibling subsystem allocators (inventory_collection_create,
       magic_influence_pool_create, spell_target_pool_create) differ in object size and task type. */
    M2C_FIELD(simBytes, void **, SIM_OBJ_VTABLE) = &g_sim_simulation_vtable;
    M2C_FIELD(simBytes, s32 *, SIM_OBJ_EFFECT_TASK) = 0;
    M2C_FIELD(simBytes, void **, SIM_OBJ_RNG_VTABLE) = &g_sim_rng_vtable;
    M2C_FIELD(simBytes, s32 *, 16) = 0;
    M2C_FIELD(simBytes, s32 *, 20) = 0;
    M2C_FIELD(simBytes, void **, 24) = (void *)1812433253;
    M2C_FIELD(simBytes, void **, 28) = (void *)1566083941;
    M2C_FIELD(simBytes, void **, 32) = (void *)2531011;
    M2C_FIELD(simBytes, s32 *, 36) = 0;
    event_listener_mgr_init(simBytes + SIM_OBJ_EVENT_MGR, 1);
    M2C_FIELD(simBytes, s32 *, SIM_OBJ_STATE) = 0;
    spell_source_tracker_get_or_init();
    func_02082ff4();
    entity_manager_create();
    spell_target_pool_create();
    magic_influence_pool_create();
    area_of_influence_manager_create();
    sim_scan_manager_create();
    inventory_collection_create();
    M2C_FIELD(simBytes, s32 *, SIM_OBJ_EFFECT_TASK) = effect_task_create(&g_effect_task_mgr, &g_script_macro_action_owner, 10, &sim_simulation_frame_task, sim, 0);
    *(u64 *)(simBytes + SIM_OBJ_RNG_STATE) = (u32)seed;
    *(u64 *)(simBytes + 24) = 6726279311198226789ULL;
    *(u64 *)(simBytes + 32) = 2531011ULL;
    for (dir = 0; dir < 4; dir++) {
        u8 *flagByte = simBytes + dir;
        flagByte[SIM_OBJ_DIR_CLEAR] = 0;
        flagByte[SIM_OBJ_DIR_ACTIVE] = (dirBits & (1 << dir)) != 0;
    }
    return (s32)sim;
}

void *sim_simulation_slot_00(void *sim) {
    M2C_UNK event_listener_mgr_clear_buckets(void *);
    M2C_UNK sim_continent_manager_destroy();
    M2C_UNK entity_manager_destroy();
    M2C_UNK spell_source_tracker_release();
    M2C_UNK sim_scan_manager_destroy();
    M2C_UNK game_rule_manager_destroy();
    M2C_UNK spell_query_pos_list_release();
    M2C_UNK spell_target_pool_destroy();
    M2C_UNK magic_influence_pool_destroy();
    M2C_UNK field_manager_destroy_and_free();
    void func_02082ff4();
    M2C_UNK inventory_collection_singleton_release();
    M2C_UNK effect_task_release(s32);
    extern M2C_UNK g_sim_simulation_vtable;

    /* Destroy the simulation without freeing the object itself: reinstall its
     * vtable, release the per-frame effect task, run each subsystem teardown hook,
     * then clear the event-listener buckets.
     * NOTE (same execution): sim_simulation_slot_01 runs this identical teardown
     * walk in the identical order; slot_01 only adds the final effect_free call. */
    M2C_FIELD(sim, void **, SIM_OBJ_VTABLE) = &g_sim_simulation_vtable;
    effect_task_release(M2C_FIELD(sim, s32 *, SIM_OBJ_EFFECT_TASK));
    M2C_FIELD(sim, s32 *, SIM_OBJ_EFFECT_TASK) = 0;
    func_02082ff4();
    spell_target_pool_destroy();
    entity_manager_destroy();
    magic_influence_pool_destroy();
    spell_query_pos_list_release();
    sim_scan_manager_destroy();
    game_rule_manager_destroy();
    sim_continent_manager_destroy();
    inventory_collection_singleton_release();
    spell_source_tracker_release();
    field_manager_destroy_and_free();
    event_listener_mgr_clear_buckets(sim + SIM_OBJ_EVENT_MGR);
    return sim;
}

void *sim_simulation_slot_01(void *sim) {
    extern M2C_UNK g_sim_simulation_vtable;

    /* Destroy vtable slot: reinstall the simulation vtable, release the per-frame
     * effect task, run each subsystem teardown hook, clear the event-listener
     * buckets, then free the simulation effect block itself.
     * NOTE (same execution): sim_simulation_slot_00 runs this identical teardown
     * walk in the identical order; slot_01 only adds the final effect_free call. */
    M2C_FIELD(sim, void **, SIM_OBJ_VTABLE) = &g_sim_simulation_vtable;
    effect_task_release(M2C_FIELD(sim, s32 *, SIM_OBJ_EFFECT_TASK));
    M2C_FIELD(sim, s32 *, SIM_OBJ_EFFECT_TASK) = 0;
    func_02082ff4();
    spell_target_pool_destroy();
    entity_manager_destroy();
    magic_influence_pool_destroy();
    spell_query_pos_list_release();
    sim_scan_manager_destroy();
    game_rule_manager_destroy();
    sim_continent_manager_destroy();
    inventory_collection_singleton_release();
    spell_source_tracker_release();
    field_manager_destroy_and_free();
    event_listener_mgr_clear_buckets(sim + SIM_OBJ_EVENT_MGR);
    effect_free(sim);
    return sim;
}

void sim_simulation_frame_task(void *sim) {
    void sim_process_pending_script_steps(void);
    void sim_simulation_finalize(void *);
    s32 sim_status_message_create(void);
    void AddText(void *, s32);
    extern M2C_UNK g_sim_rng_context;
    s32 allDirsClear;
    u32 dir;
    s32 countdown;

    /* While the sim runs: drain queued script steps, then either finalise it
     * (every active direction is cleared) or tick the status-message countdown.
     * SAME EXECUTION: the active/clear direction scan is the check also used by
     * sim_all_active_dirs_clear and by the direction-clear cases of the script-step
     * dispatcher; no other function runs this whole drain/scan/finalize/tick
     * sequence. */
    if (M2C_FIELD(sim, u8 *, SIM_OBJ_RUNNING) == 0) {
        return;
    }
    M2C_FIELD(&g_sim_rng_context, u8 *, SIM_CTX_BUSY) = 1;
    sim_process_pending_script_steps();
    M2C_FIELD(&g_sim_rng_context, u8 *, SIM_CTX_BUSY) = 0;
    allDirsClear = 1;
    for (dir = 0; dir < 4; dir++) {
        if (M2C_FIELD(sim + dir, u8 *, SIM_OBJ_DIR_ACTIVE) != 0 && M2C_FIELD(sim + dir, u8 *, SIM_OBJ_DIR_CLEAR) == 0) {
            allDirsClear = 0;
        }
    }
    if (allDirsClear != 0) {
        M2C_FIELD(sim, u8 *, SIM_OBJ_RUNNING) = 0;
        sim_simulation_finalize(sim);
        return;
    }
    countdown = M2C_FIELD(sim, u8 *, SIM_OBJ_COUNTDOWN);
    if (countdown == 0) {
        return;
    }
    countdown--;
    M2C_FIELD(sim, u8 *, SIM_OBJ_COUNTDOWN) = countdown;
    if (countdown & 255) {
        return;
    }
    AddText((u8 *)sim + 48, sim_status_message_create());
}

#pragma scheduling off
