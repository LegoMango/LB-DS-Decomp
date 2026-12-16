/* 27 functions from 0x0201684C to 0x02017434 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
/* Base vtable of the live generic-effect objects held in g_live_effects_list. Slots in
 * declaration order: 0/1 destructors (slot 1 frees), 2 scene-off, 3 frame hook,
 * 4 advance (nonzero means the effect has finished and should be destroyed), 5 draw.
 * Slots 6/7, the half-size and offset getters, come from GenericEffectVisibilityVtbl
 * in common.h. */
struct GenericEffectBase {
    virtual void a();
    virtual void destroy();   // slot 1: destructor that frees the effect
    virtual void sceneOff();
    virtual void frameHook();
    virtual s32 advance();
    virtual void draw();
};
#pragma cplusplus off

/* Finds the registered effect factory for `kind`: walks the create-info list
 * anchored at effects_state + EFFECTS_CREATE_INFO_LIST_HEAD and returns the
 * spawn callback stored at EFFECT_CREATE_INFO_SETUP, or 0 when no kind matches.
 * NOTE (same execution): particle_effect_resource_find_by_id (main_020286E0.c)
 * and particle_effect_find_by_id walk different lists with the same id-compare
 * shape; no byte-identical whole-function twin. */
s32 effect_factory_lookup(s32 kind) {
    extern M2C_UNK effects_state;
    void *createInfo;

    createInfo = M2C_FIELD(&effects_state, void **, EFFECTS_CREATE_INFO_LIST_HEAD);
    while (createInfo != NULL) {
        if (kind == M2C_FIELD(createInfo, s32 *, EFFECT_CREATE_INFO_KIND)) {
            return M2C_FIELD(createInfo, s32 *, EFFECT_CREATE_INFO_SETUP);
        }
        createInfo = M2C_FIELD(createInfo, void **, D_LIST_NODE_NEXT);
    }
    return 0;
}

#pragma cplusplus on
extern "C" void generic_effect_destroy(void *effect) {
    void d_list_remove(void *, void *);
    extern M2C_UNK g_live_effects_list;
    GenericEffectBase *obj = (GenericEffectBase *)effect;

    /* Unlinks a generic effect from the live list and calls its virtual
     * destructor (slot 1), which frees it. NOTE (same execution):
     * particle_effect_destroy is the particle twin, with the same
     * unlink-then-destructor shape. */
    d_list_remove(&g_live_effects_list, effect);
    if (obj != NULL) {
        obj->destroy();
    }
}
#pragma cplusplus off
#pragma cplusplus on
/* Steps every live generic effect once and destroys the ones that report done:
 * walks effects_state's live-effect d_list, calls each effect's vtable step slot
 * (nonzero means the effect has finished), unlinks/destroys those, then clears
 * the tick counter. NOTE (same execution): generic twin of particle_effects_frame_update, which
 * walks the particle live list with the same next-pointer/destroy shape. */
extern "C" void generic_effects_frame_update(void) {
    void generic_effect_destroy(void *);
    extern M2C_UNK effects_state;
    void *effect;
    void *nextEffect;

    /* Per-frame pass over the live generic-effect list: advance each effect through its
     * vtable slot 4 and destroy the ones that report themselves finished, then clear the
     * frame counter. Called once at the end of sim_simulation_finalize.
     * NOTE (same execution): no byte-identical twin. generic_effects_task_update walks the
     * same list but draws each effect (slot 5) instead of advancing/expiring it. */
    effect = M2C_FIELD(&effects_state, void **, EFFECTS_LIVE_LIST_HEAD);
    if (effect != NULL) {
        do {
            nextEffect = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
            if (((GenericEffectBase *)effect)->advance() != 0) {
                generic_effect_destroy(effect);
            }
            effect = nextEffect;
        } while (nextEffect != NULL);
    }
    M2C_FIELD(&effects_state, s32 *, EFFECTS_FRAME_COUNTER) = 0;
}

#pragma cplusplus on
extern "C" void generic_effects_task_update(void) {
    s32 generic_effect_is_visible(void *);
    extern M2C_UNK effects_state;
    void *effect;

    /* Generic-effects task callback: walks effects_state's live-effect d_list from the head
     * at EFFECTS_LIVE_LIST_HEAD (+64) and calls vtable slot 5 (draw) on each effect that
     * generic_effect_is_visible reports as visible, following the +4 next link. Same execution
     * as generic_effects_scene_off_all and generic_effects_scene_on_all, which walk the same list with the
     * same next-pointer shape but invoke different virtual slots. */
    effect = M2C_FIELD(&effects_state, void **, EFFECTS_LIVE_LIST_HEAD);
    if (effect == NULL)
        return;
    do {
        if (generic_effect_is_visible(effect) != 0) {
            ((GenericEffectBase *)effect)->draw();
        }
        effect = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
    } while (effect != NULL);
}
#pragma cplusplus on
extern "C" s32 generic_effect_is_visible(void *effect) {
    void effect_tile_footprint(void *, void *, void *, void *);
    s32 effect_tiles_visible(s32, void *);
    void vector2u8_init(void *);
    extern s32 g_field_view;
    u32 pad28[2];
    u32 pad20[2];
    u32 pad18[2];
    u32 footprint[2];

    /* Returns nonzero when this generic effect should be submitted for drawing: effects
     * flagged at +64 skip culling, otherwise their virtual half-size/offset pair is
     * expanded by effect_tile_footprint into four floor tiles checked against g_field_view.
     * Same execution as particle_effect_is_visible and the sim_bridge_slot_03 footprint
     * probe (main_0205FC1C.c); only the source of the size/offset pair differs. */
    vector2u8_init(footprint);
    vector2u8_init(pad18);
    vector2u8_init(pad20);
    vector2u8_init(pad28);
    if (((u32)(*(u8 *)((u32)effect + EFFECT_STATE_OFF) << EFFECT_NO_CULL_FLAG_SHIFT) >> 31) != 0)
        return 1;
    const EffectVec2 &halfSize = ((GenericEffectVisibilityVtbl *)effect)->get_half_size();
    const EffectVec2 &offset = ((GenericEffectVisibilityVtbl *)effect)->get_offset();
    effect_tile_footprint(footprint, (u8 *)effect + 16, (void *)&halfSize, (void *)&offset);
    if (effect_tiles_visible(g_field_view, footprint) != 0)
        return 1;
    return 0;
}
#pragma cplusplus off
/* Returns the live generic effect whose unique id matches `id`, or NULL (also for
 * the sentinel id -1); walks effects_state's live-effect d_list comparing FX_OBJ_ID.
 * NOTE (same execution): particle_effect_find_by_id is the particle twin, walking
 * the particle live list with the same next-pointer/id-compare shape. */
void *effect_find_by_id(s32 id) {
    extern M2C_UNK effects_state;
    void *effect;

    if (id == -1) {
        return NULL;
    }
    effect = M2C_FIELD(&effects_state, void **, EFFECTS_LIVE_LIST_HEAD);
    while (effect != NULL) {
        if (id == M2C_FIELD(effect, s32 *, FX_OBJ_ID)) {
            return effect;
        }
        effect = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
    }
    return NULL;
}

#pragma cplusplus on
/* Creates a generic effect at the given fx position: looks up the factory registered for `kind`,
 * calls it with `pos`, the current board ref and the caller's in/out `param`, tags the instance
 * with its kind and appends it to g_live_effects_list; returns its unique id or -1.
 * Same execution as effect_create_from_factory (the zero-origin variant); the original's null
 * return mvn is predicated (mvneq) by the scheduler, which does not change behaviour. */
extern "C" s32 effect_create_from_factory_at_pos(s32 kind, void *pos, s32 *param) {
    s32 get_current_ref(void);
    void d_list_push_back(void *, void *);
    extern M2C_UNK effects_state;
    extern M2C_UNK g_live_effects_list;
    void *obj; // first the registered factory, then the effect it creates
    s32 factoryParam;
    s32 id;

    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_HANDLE) == 0) {
        return -1;
    }
    obj = (void *)effect_factory_lookup(kind);
    id = -1;
    if (obj == NULL) {
        goto end;
    }
    factoryParam = *param;
    obj = ((void *(*)(void *, s32, s32 *))obj)(pos, get_current_ref(), &factoryParam);
    M2C_FIELD(obj, s32 *, FX_OBJ_KIND) = kind;
    if (M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) == 0) {
        ((GenericEffectBase *)obj)->sceneOff();
    } else {
        ((GenericEffectBase *)obj)->frameHook();
    }
    d_list_push_back(&g_live_effects_list, obj);
    id = M2C_FIELD(obj, s32 *, FX_OBJ_ID);
end:
    return id;
}
// Creates a generic effect by looking up the factory registered for `kind`, calling it with a
// zero origin plus the caller's source pointer and in/out param, tagging the instance with its
// kind and appending it to g_live_effects_list; returns its unique id or -1. `id = -1` stays
// immediately after the lookup so mwcc emits the null return's mvn unconditionally: same
// execution as the original regardless of that predication.
extern "C" s32 effect_create_from_factory(s32 kind, void *source, s32 *param) {
    void d_list_push_back(void *, void *);
    void vector2f_init_xy(void *, s32 *, s32 *);
    extern M2C_UNK effects_state;
    extern M2C_UNK g_live_effects_list;
    void *obj; // first the registered factory, then the effect it creates
    u8 pos[12];
    s32 x;
    s32 y;
    s32 factoryParam;
    s32 id;

    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_HANDLE) == 0) {
        return -1;
    }
    obj = (void *)effect_factory_lookup(kind);
    id = -1;
    if (obj == NULL) {
        goto end;
    }
    x = 0;
    y = 0;
    vector2f_init_xy(pos, &x, &y);
    factoryParam = *param;
    obj = ((void *(*)(void *, void *, void *))obj)(pos, source, &factoryParam);
    M2C_FIELD(obj, s32 *, FX_OBJ_KIND) = kind;
    if (M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) == 0) {
        ((GenericEffectBase *)obj)->sceneOff();
    } else {
        ((GenericEffectBase *)obj)->frameHook();
    }
    d_list_push_back(&g_live_effects_list, obj);
    id = M2C_FIELD(obj, s32 *, FX_OBJ_ID);
end:
    return id;
}
#pragma cplusplus off

/* Create a generic effect of `kind` at a board-cell position: bail out with -1 until
 * the effects tick handler is registered, convert the cell to a fixed-point fx
 * position, copy the caller's create value into a local and hand it, with the kind
 * and converted position, to effect_create_from_factory_at_pos. Returns the new
 * effect id. NOTE (same execution): byte-for-byte twin of
 * particle_effect_spawn_at_board_pos, which gates on the particle state and dispatches to
 * the particle factory spawn instead; the other effect creators share the same
 * setup-gate check. */
s32 spawn_effect_at_pos(s32 kind, void *boardPos, s32 *param) {
    void board_pos_to_fx(void *, void *);
    s32 effect_create_from_factory_at_pos(s32, void *, s32 *);
    extern M2C_UNK effects_state;
    u8 fxPos[12];
    s32 factoryParam;
    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_HANDLE) == 0)
        return -1;
    board_pos_to_fx(fxPos, boardPos);
    factoryParam = *param;
    return effect_create_from_factory_at_pos(kind, fxPos, &factoryParam);
}

#pragma cplusplus on
// Creates a grid-widget effect of the given variant at a zero board position, using `source` as
// the widget's creation data; returns its unique id, or -1 if effects are not set up or the
// widget could not be allocated. The scene-vtable select, live-list push and id return are the
// same execution as the tail of effect_create_from_factory; only the factory and sprite setup
// differ.
extern "C" s32 effect_create(s32 variant, s32 source) {
    void *grid_widget_create(void *, s32, s32 *);
    void grid_widget_setup_sprites(void *, s32);
    void d_list_push_back(void *, void *);
    void vector2f_init_xy(void *, s32 *, s32 *);
    extern M2C_UNK effects_state;
    extern M2C_UNK g_live_effects_list;
    u8 pos[12];
    s32 posX;
    s32 posY;
    s32 createParam;
    void *widget;
    s32 id;

    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_HANDLE) == 0) {
        return -1;
    }
    id = -1;
    posX = 0;
    posY = 0;
    vector2f_init_xy(pos, &posX, &posY);
    createParam = 0;
    widget = grid_widget_create(pos, source, &createParam);
    if (widget != NULL) {
        grid_widget_setup_sprites(widget, variant);
        if (M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) == 0) {
            ((GenericEffectBase *)widget)->sceneOff();
        } else {
            ((GenericEffectBase *)widget)->frameHook();
        }
        id = M2C_FIELD(widget, s32 *, FX_OBJ_ID);
        d_list_push_back(&g_live_effects_list, widget);
    }
    return id;
}
#pragma cplusplus off

#pragma cplusplus on
extern "C" void generic_effects_scene_off_all(void) {
    extern M2C_UNK effects_state;
    void *effect;

    /* Send the scene-off hook to every live generic effect: walk effects_state's
     * live-effect list and call vtable slot 2 (sceneOff) on each entry.
     * NOTE (same execution): generic_effects_task_update (draw slot) and
     * func_02016cf4 (frame-hook slot) walk this same list with the identical
     * next-pointer loop; only the invoked virtual differs. */
    effect = M2C_FIELD(&effects_state, void **, EFFECTS_LIVE_LIST_HEAD);
    if (effect == NULL)
        return;
    do {
        ((GenericEffectBase *)effect)->sceneOff();
        effect = M2C_FIELD(effect, void **, D_LIST_NODE_NEXT);
    } while (effect != NULL);
}
extern "C" void generic_effects_scene_on_all(void) {
    extern M2C_UNK effects_state;
    void *curEffect;

    /* Handles scene-on event 19: set the effects scene flag (done by the caller)
     * and re-arm every live generic effect by calling generic-effect vtable slot 3
     * (frameHook) on each entry of effects_state's live list, following +4 links.
     * NOTE (same execution): generic_effects_scene_off_all (slot 2) and
     * generic_effects_task_update (slot 5) walk the same list with the identical
     * head-test/next-pointer loop; only the invoked virtual slot differs. */
    curEffect = M2C_FIELD(&effects_state, void **, EFFECTS_LIVE_LIST_HEAD);
    if (curEffect == NULL)
        return;
    do {
        ((GenericEffectBase *)curEffect)->frameHook();
        curEffect = M2C_FIELD(curEffect, void **, D_LIST_NODE_NEXT);
    } while (curEffect != NULL);
}
#pragma cplusplus off
void generic_effects_event_handler(void *owner, void *eventInfo) {
    void generic_effects_setup(void *);
    void generic_effects_shutdown(void *);
    void generic_effects_scene_on_all(void);
    extern M2C_UNK effects_state;

    /* Scene-event callback for the generic effects subsystem: on setup/shutdown it
     * builds or releases the effect task and toggles the scene flag, and on tick it
     * advances the frame counter. Same execution as particle_effects_event_handler,
     * but driving effects_state instead of particle_effects_state. */
    switch (M2C_FIELD(eventInfo, s32 *, 12)) {
    case EFFECTS_EVT_SETUP:
        generic_effects_setup(eventInfo);
        M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) = 0;
        M2C_FIELD(&effects_state, s32 *, EFFECTS_FRAME_COUNTER) = 0;
        return;
    case EFFECTS_EVT_19:
        M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) = 1;
        generic_effects_scene_on_all();
        return;
    case EFFECTS_EVT_21:
        if (M2C_FIELD(eventInfo, s32 *, 24) != 8) {
            return;
        }
        M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) = 0;
        return;
    case EFFECTS_EVT_SHUTDOWN:
        M2C_FIELD(&effects_state, u8 *, EFFECTS_SCENE_FLAG) = 1;
        generic_effects_shutdown(eventInfo);
        return;
    case EFFECTS_EVT_TICK:
        /* EFFECTS_FRAME_COUNTER: keep this exact index form for mwcc's register allocation. */
        (&effects_state)[2]++;
        return;
    }
}
void generic_effects_setup(void *setupInfo) {
    void generic_effects_scene_off_all(void);
    M2C_UNK effect_task_create(M2C_UNK *, M2C_UNK *, s32, void *, s32, s32);
    M2C_UNK register_event_listener(s32, void *, s32, M2C_UNK *, s32);
    extern M2C_UNK effects_state;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK g_generic_effects_owner;
    extern void generic_effects_task_update(void);
    extern void generic_effects_event_handler(void *, void *);

    /* Sets up the generic-effects subsystem: phase 3 lazily creates the effect task and
     * registers the tick listener, phase 16 applies the scene-off hook to every live
     * effect. Same execution as particle_effects_setup's event phase, with one tick
     * listener and g_generic_effects_owner in place of that subsystem's owner block. */
    switch (M2C_FIELD(setupInfo, s32 *, EFFECT_SETUP_PHASE)) {
    case GENERIC_SETUP_EVENTS:
        if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_TASK) == 0) {
            M2C_FIELD(&effects_state, M2C_UNK *, EFFECTS_EVT_TASK) = effect_task_create(&g_effect_task_mgr, &g_generic_effects_owner, EFFECTS_TASK_PRIORITY, generic_effects_task_update, 0, 0);
        }
        M2C_FIELD(&effects_state, s32 *, EFFECTS_FRAME_COUNTER) = 0;
        M2C_FIELD(&effects_state, M2C_UNK *, EFFECTS_EVT_HANDLE) = register_event_listener(EFFECTS_EVT_TICK, generic_effects_event_handler, 0, &g_generic_effects_owner, EFFECTS_TICK_REG_ID);
        return;
    case GENERIC_SETUP_SCENE_OFF:
        generic_effects_scene_off_all();
        return;
    }
}

/* Cancel the generic-effects subsystem's registered tick event: if its event
 * registration handle (EFFECTS_EVT_HANDLE at +4) is set, mark the referenced
 * handle for release and clear it.  The non-null handle is left in r0 by the
 * guard, so ref_handle_mark_release_value() needs no explicit argument.
 * NOTE (same execution): text_overlay_effect_destroy uses the identical
 * guard-release-clear skeleton on g_text_overlay (TO_COUNTER at +24, helper
 * effect_free); only the field offset and release helper differ, so it is not
 * a byte-for-byte whole-function twin. */
void generic_effects_event_cancel(void) {
    extern M2C_UNK effects_state;
    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_HANDLE) == 0) {
        return;
    }
    ref_handle_mark_release_value();
    M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_HANDLE) = 0;
}

void generic_effects_shutdown(void *eventInfo) {
    void generic_effects_event_cancel(void);
    void effect_task_release(void);
    void **d_list_pop_front(void *);
    extern M2C_UNK effects_state;
    extern M2C_UNK g_live_effects_list;
    void **effect;
    void (**destroy)(void *);

    /* Tears down the generic-effects subsystem: unless the event block asks to keep it,
     * cancels the tick event handler, stops the effect task and calls each live effect's
     * virtual destructor (vtable slot 1) as it is popped from g_live_effects_list.
     * Same execution as particle_effects_shutdown, which drives particle_effects_state. */
    if (*(s32 *)((u8 *)eventInfo + 24) != 0)
        return;
    generic_effects_event_cancel();
    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_TASK) != 0) {
        effect_task_release();
        M2C_FIELD(&effects_state, s32 *, EFFECTS_EVT_TASK) = 0;
    }
    if (M2C_FIELD(&effects_state, s32 *, EFFECTS_ACTIVE_EFFECT_COUNT) == 0)
        return;
    do {
        effect = d_list_pop_front(&g_live_effects_list);
        if (effect != NULL) {
            destroy = (void (**)(void *))*effect;
            destroy[1](effect);
        }
    } while (M2C_FIELD(&effects_state, s32 *, EFFECTS_ACTIVE_EFFECT_COUNT) != 0);
}

/* Deleting destructor (vtable slot 1) of a registered effect create-info record:
 * recycles the 20-byte record back into the generic-effects create-info node pool
 * held at effects_state+EFFECTS_NODE_POOL, then returns the record itself.
 * NOTE (same execution): do_res_default_setup_slot_01 and event_listener_slot_01
 * share the release-then-return-self tail; only the target pool/callee differs. */
s32 registered_create_info_slot_01(s32 createInfo) {
    M2C_UNK node_pool_release_item(s32, s32);
    extern M2C_UNK effects_state;
    node_pool_release_item(createInfo, M2C_FIELD(&effects_state, s32 *, EFFECTS_NODE_POOL));
    return createInfo;
}

/* Vtable slot 0 (base, non-freeing destructor) of a registered effect create-info
   record: intentionally empty - the derived slot registered_create_info_slot_01 does
   the pool release. NOTE (same execution): every base-object slot_00 in the effect/
   animation/event vtables is this same bare `bx lr` (e.g. flash_effect_slot_00,
   fire_ball_animation_slot_00, do_res_default_setup_slot_00, effect_slot_00). */
void registered_create_info_slot_00(void) {
}

/* Fire-ball effect constructor: clear the shared base-effect fields, set up both
 * fixed-point position vectors, the board position and draw flags, take a unique
 * effect slot id, initialise the child-sprite list and vectors, copy the caller's
 * two parameter bytes and origin coordinates, then allocate the child object.
 * NOTE (same execution): bridge_construction_effect_init, artillery_cleanup_effect_init,
 * freeze_effect_init, lightning_bolt_effect_init, generic_explosion_effect_init, thunder_hammer_effect_init,
 * forrest_spawn_effect_init, space_laser_effect_init and arrow_volley_effect_init build the same shared
 * effect layout with other vtables, payload sizes and spawn kinds. */
s32 fire_ball_effect_init(s32 effect, s32 origin, s32 params, s32 *unusedValue) {
    void vector2f_init_xy(void *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    void d_list_init(void *);
    M2C_UNK fx_vec_init();
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, fire_ball_effect_vtable, fire_ball_effect_pool;
    extern s32 g_effect_slot_id_next;
    s32 *words = (s32 *)effect, pos1Y, pos1X, pos0Y, pos0X, originY, originX;
    u8 *entry = (u8 *)effect;
    s32 scratch;
    *(M2C_UNK **)entry = &vtable_d_list_item;
    words[1] = 0;
    words[2] = 0;
    *(M2C_UNK **)entry = &base_effect_vtable;
    words[3] = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)(entry + FREEZE_EFFECT_POS0), &pos0X, &pos0Y);
    words[7] = 0;
    words[8] = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)(entry + FREEZE_EFFECT_POS1), &pos1X, &pos1Y);
    *(u16 *)(entry + 52) = 0;
    make_board_pos(entry + FREEZE_EFFECT_BOARD_POS, 0, 0);
    entry[FREEZE_EFFECT_FLAGS] &= ~1;
    entry[FREEZE_EFFECT_FLAGS] &= ~2;
    entry[FREEZE_EFFECT_FLAGS] &= ~4;
    entry[FREEZE_EFFECT_FLAGS] &= ~8;
    words[FREEZE_EFFECT_SLOT_ID / 4] = g_effect_slot_id_next++;
    *(M2C_UNK **)entry = &fire_ball_effect_vtable;
    d_list_init(entry + FREEZE_EFFECT_CHILD_LIST);
    fx_vec_init(entry + 92);
    fx_vec_init(entry + 112);
    scratch = ((u8 *)params)[0];
    entry[108] = scratch;
    scratch = ((u8 *)params)[1];
    entry[109] = scratch;
    scratch = *(s32 *)((u8 *)origin + 4);
    originX = scratch;
    fx_copy(effect + FREEZE_EFFECT_VAL0, &originX);
    originY = *(s32 *)((u8 *)origin + 8);
    fx_copy(effect + FREEZE_EFFECT_VAL1, &originY);
    entry[FREEZE_EFFECT_PARAM0] = 0;
    words[104 / 4] = 30;
    words[FREEZE_EFFECT_CHILD_OBJ / 4] = effect_alloc(36, &fire_ball_effect_pool, 253);
    return effect;
}

/* Fire-ball effect teardown, vtable slot 00: reinstall the fire-ball vtable at +0,
 * release the child object at +68, then virtually destroy (vtable slot 1) and drain
 * every node of the child d-list at +72 (node count at +84) before clearing the list.
 * The child handle is left in r0 by the preceding check, so effect_free() is called
 * with no explicit argument.
 * NOTE (same execution): fire_ball_effect_slot_01 is this teardown plus a final
 * effect_free of the effect itself; the freeze, lightning_bolt, forrest_spawn,
 * crab_swarm, generic_explosion, monkey_swarm, upgrade and health_boost_trail_star
 * slot_01 destructors run the same release-and-free skeleton with their own vtables
 * and field offsets. */
void *fire_ball_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK fire_ball_effect_vtable;
    void **child;
    void (**destroy)(void *);

    M2C_FIELD(effect, M2C_UNK **, FIRE_BALL_EFFECT_VTABLE) = &fire_ball_effect_vtable;
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, FIRE_BALL_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_front(effect + FREEZE_EFFECT_CHILD_LIST);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, FIRE_BALL_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor(effect + FREEZE_EFFECT_CHILD_LIST);
    return effect;
}

s32 fire_ball_animation_slot_01(s32 self) {
    M2C_UNK effect_free();
    /* Deleting destructor (vtable slot 01) for a fire-ball animation object:
     * effect_free is declared without parameters, so the incoming `self`
     * pointer still in r0 is handed to it and freed; the same pointer is returned.
     * NOTE (same execution): byte-identical to unit_container_effect_delete (both free
     * through effect_free and return the object); same free-then-return-this slot
     * shape as effect_arena_delete_slot_01, movie_vram_transfer_slot_01,
     * mods_graphics_info_release and the cxxabiv1 deleting destructors, which
     * reach a different free helper. */
    effect_free();
    return self;
}

void *fire_ball_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK fire_ball_effect_vtable;
    void **child;
    void (**destroy)(void *);

    /* Destructor slot 01: reinstalls the fire-ball vtable, releases the child object,
     * virtually destroys and drains every sprite of the child d-list, clears that list
     * and finally frees the effect itself. Same execution as fire_ball_effect_slot_00
     * plus that last free, and as the other *_effect_slot_01 destructors (common.h). */
    M2C_FIELD(effect, M2C_UNK **, FIRE_BALL_EFFECT_VTABLE) = &fire_ball_effect_vtable;
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, FIRE_BALL_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_front(effect + FREEZE_EFFECT_CHILD_LIST);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, FIRE_BALL_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor(effect + FREEZE_EFFECT_CHILD_LIST);
    effect_free(effect);
    return effect;
}

 /* Same execution as the matched siblings spell_icons_heart_effect_spawn/monkey_swarm_effect_spawn/health_boost_trail_star_effect_spawn:
     allocate an effect slot, then forward arg0/arg1 and *arg2 through fire_ball_effect_init.
     Only the -O4,p scheduling of the &fire_ball_effect_pool literal load differs from the target. */
#pragma opt_propagation off
/*
 * Setup handler for effect kind 46: allocates a 128-byte fire-ball effect from
 * fire_ball_effect_pool, then runs fire_ball_effect_init with the caller's
 * origin, parameter bytes and value.
 * Same execution: spell_icons_heart_effect_spawn, monkey_swarm_effect_spawn and func_0201a34c share this
 * allocate-then-construct skeleton with other sizes, tags and constructors.
 */
void fire_ball_effect_create(void *origin, u8 *params, s32 *valuePtr) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK fire_ball_effect_pool;
    M2C_UNK *tab;
    s32 sp0;
    s32 temp_r0;

    tab = &fire_ball_effect_pool;
    temp_r0 = effect_alloc(128, tab, 271);
    if (temp_r0 == 0) {
        return;
    }
    sp0 = *valuePtr;
    fire_ball_effect_init(temp_r0, origin, params, &sp0);
}
#pragma opt_propagation reset
/* Refreshes a fire-ball effect's child sprites each frame: loads its nine widget
 * animations, then walks the child list, picking each child's animation frame and
 * writing its sprite, board position and fixed-point tile/extent coordinates.
 * NOTE (same execution): no other function is byte-identical; the sibling
 * *_effect_slot_02 routines (lightning_bolt, monkey_swarm, roar) share the child-list
 * walk but use different animation counts/ids and lack the index and cell clamps. */
void fire_ball_effect_slot_02(void *effect) {
    void *get_widget_anim(s32, s32);
    void sprite_configure_render(void *, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    s32 animIndex;
    void *child;
    u16 cellY;
    u16 cellX;
    void *frame;
    void *anim;
    u8 boardPos[8];
    for (animIndex = 0; animIndex < FB_EFFECT_ANIM_COUNT; animIndex++) {
        M2C_FIELD(effect, void ***, FB_EFFECT_ANIM_TABLE)[animIndex] = get_widget_anim(FB_EFFECT_ANIM_BASE + animIndex, 0);
    }
    child = M2C_FIELD(effect, void **, FB_EFFECT_CHILD_LIST);
    if (child == NULL)
        return;
    do {
        void *anims = M2C_FIELD(effect, void **, FB_EFFECT_ANIM_TABLE);
        M2C_FIELD(child, void **, FB_CHILD_ANIM_TABLE) = anims;
        if (anims != NULL) {
            s32 frameIndex = M2C_FIELD(child, s32 *, FB_CHILD_FRAME_INDEX);
            void **table = M2C_FIELD(child, void ***, FB_CHILD_ANIM_TABLE);
            if (frameIndex >= 0)
                anim = table[frameIndex];
            else
                anim = table[0];
            sprite_configure_render((u8 *)child + FB_CHILD_SPRITE, anim, 0);
            frame = *(void **)anim;
            cellX = *(u16 *)((u8 *)frame + FB_FRAME_CELL_X);
            cellY = *(u16 *)((u8 *)frame + FB_FRAME_CELL_Y);
            if (cellX > FB_CELL_WRAP)
                cellX--;
            if (cellY > FB_CELL_WRAP)
                cellY--;
            init_byte_board_pos(boardPos, cellX & 255, cellY & 255);
            sprite_set_size_from_byte_pos((u8 *)child + FB_CHILD_SPRITE, boardPos);
            M2C_FIELD(child, s32 *, FB_CHILD_POS_X) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_X)) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_Y) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_Y)) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_X_END) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_X) + cellX) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_Y_END) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_Y) + cellY) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s16 *, FB_CHILD_RENDER_KIND) = *(u8 *)((u8 *)anim + FB_ANIM_RENDER_KIND);
        }
        child = M2C_FIELD(child, void **, FB_CHILD_NEXT);
    } while (child != NULL);
}

/* Clears a fire-ball effect's nine cached widget-animation handles, then clears the
 * animation-table pointer of every child sprite node in its child list.
 * NOTE (same execution): coconut_storm_effect_slot_03, roar_effect_slot_03 and
 * monkey_swarm_effect_slot_03 do the same clear-then-walk over an animation table and
 * a child list; only the animation count, field offsets and node field differ. */
void fire_ball_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    for (i = 0; i < FB_EFFECT_ANIM_COUNT; i++) {
        ((s32 **)(effect))[FB_EFFECT_ANIM_TABLE / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + FB_EFFECT_CHILD_LIST);
    while (child != NULL) {
        *(s32 *)((u8 *)child + FB_CHILD_ANIM_TABLE) = 0;
        child = *(void **)((u8 *)child + FB_CHILD_NEXT);
    }
}

/* Computes an effect's Q12 step toward `target`: subtracts the effect's own +16
 * vec2 from the target, divides the delta by its +104 count converted to Q12,
 * and stores the quotient into its +96/+100 step pair.
 * NOTE (same execution): no byte-identical twin; func_0200fb40 writes the same
 * +96/+100/+104 fields but copies the step directly instead of deriving it. */
void effect_set_step_toward_target(void *effect, int target) {
    void vec2_sub(void *, s32, void *);
    void vec2_div(s32, s32, M2C_UNK);
    M2C_UNK fx_copy(s32, M2C_UNK *);
    s32 delta[3];
    s32 step[3];
    s32 q12Divisor;
    s32 stepY;
    s32 stepX;

    vec2_sub(delta, target, (u8 *)effect + FX_OBJ_POS0);
    q12Divisor = *(s32 *)((u8 *)effect + FX_OBJ_STEP_COUNT) << FX_Q12_SHIFT;
    vec2_div((s32)step, (s32)delta, (s32)&q12Divisor);
    stepX = step[1];
    fx_copy((s32)((u8 *)effect + FX_OBJ_STEP_X), (M2C_UNK *)&stepX);
    stepY = step[2];
    fx_copy((s32)((u8 *)effect + FX_OBJ_STEP_Y), (M2C_UNK *)&stepY);
}

/* Divides the two Q12 components of the vec2 at `src` (+4/+8) by the pre-converted
 * Q12 divisor passed in `divisor`, storing the quotients at `dst` +4/+8.
 * SAME EXECUTION: the divide/copy loop is shared with fx_pair_scale_f32, vec2_scale
 * (multiply instead of divide) and fx_pair_step_init; vec2_div_f32 runs the same
 * loop after rounding a float scalar to Q12 first. */
void vec2_div(s32 dst, s32 src, M2C_UNK divisor) {
    M2C_UNK fx_copy(s32, M2C_UNK *);
    M2C_UNK fx_div(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK fx_vec_init();
    M2C_UNK quotientX;
    M2C_UNK quotientY;

    fx_vec_init();
    fx_div(&quotientX, src + FX_VEC2_X, divisor);
    fx_copy(dst + FX_VEC2_X, &quotientX);
    fx_div(&quotientY, src + FX_VEC2_Y, divisor);
    fx_copy(dst + FX_VEC2_Y, &quotientY);
}
