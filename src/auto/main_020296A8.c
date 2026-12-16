/* 21 functions from 0x020296A8 to 0x0202A3EC (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    unsigned char active : 1, flag1 : 1, flag2 : 1, flag3 : 1;
} AnimFlags;

/* Lazily initialise the particle-effects subsystem for one of two setup phases:
 * phase 2 builds the particle/effect node pools and installs the effect callbacks,
 * phase 3 creates the effect task and registers the subsystem's three event ids.
 * NOTE (same execution): no other function runs this exact setup; the generic-effects
 * generic_effects_setup performs the same lazy-task-then-register sequence with different
 * pools, ids and callbacks. */
void particle_effects_setup(void *setupInfo) {
    s32 particle_effects_register_handler(M2C_UNK, M2C_UNK *, s32);
    void particle_effects_init_pool(void);
    s32 node_pool_create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *, s32, s32);
    M2C_UNK particle_effects_install_callbacks();
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    extern M2C_UNK data_02144004;
    extern M2C_UNK data_02144008;
    extern M2C_UNK g_particle_effect_context;
    extern M2C_UNK particle_effects_state;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK particle_effects_task_update;
    s32 phase;

    phase = M2C_FIELD(setupInfo, s32 *, 260);
    switch (phase) { /* irregular */
    case PARTICLE_SETUP_POOLS:
        if (M2C_FIELD(&particle_effects_state, s32 *, PES_PARTICLE_POOL) == 0) {
            M2C_FIELD(&particle_effects_state, s32 *, PES_PARTICLE_POOL) = node_pool_create(28, 16, 4, &data_02144008, 90, 0);
        }
        if (M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_POOL) == 0) {
            M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_POOL) = node_pool_create(12, 36, 4, &data_02144004, 149, 0);
        }
        particle_effects_init_pool();
        particle_effects_install_callbacks();
        return;
    case PARTICLE_SETUP_EVENTS:
        if (M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_TASK) == 0) {
            M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_TASK) = effect_task_create(&g_effect_task_mgr, &g_particle_effect_context, 31, &particle_effects_task_update, 0, 0);
        }
        M2C_FIELD(&particle_effects_state, s32 *, PES_FRAME_COUNTER) = 0;
        M2C_FIELD(&particle_effects_state, s32 *, PES_HANDLE_46) = particle_effects_register_handler(46, &g_particle_effect_context, 625);
        M2C_FIELD(&particle_effects_state, s32 *, PES_HANDLE_40) = particle_effects_register_handler(40, &g_particle_effect_context, 626);
        M2C_FIELD(&particle_effects_state, s32 *, PES_HANDLE_41) = particle_effects_register_handler(41, &g_particle_effect_context, 627);
        return;
    }
}

/* Cancel a registered particle-event handler: if the stored handle at
 * *eventHandlePtr is non-null, mark its refcounted handle for release and zero
 * the slot. particle_effects_shutdown uses this on the three event handles.
 * NOTE (same execution): pathfind_context_release_ref (func_02082510) is
 * byte-identical — same shape and same callee — while
 * sim_combat_stand_ground_release_timer, sim_combat_hold_position_release_timer
 * and shop_menu_release_timer share the shape with a different callee. */
void event_handler_cancel(s32 *eventHandlePtr) {
    M2C_UNK ref_handle_mark_release_value();
    if (*eventHandlePtr == 0) {
        return;
    }
    ref_handle_mark_release_value();
    *eventHandlePtr = 0;
}

/* Event-15 handler: tear down the particle-effects subsystem.  Unless the event
 * block asks to keep it, cancel the three event handles, stop the effect task,
 * call each active effect's virtual destructor, return all queued nodes to their
 * pools, unregister the eight events, destroy both node pools and free the
 * particle-effect pool state.
 * NOTE (same execution): no byte-for-byte twin is known; the setup path is
 * particle_effects_setup and the pool-only teardown is
 * particle_effects_pools_shutdown, neither of which drains these lists. */
void particle_effects_shutdown(void *event_info) {
    void particle_effects_pools_shutdown(void);
    M2C_UNK node_pool_destroy();
    M2C_UNK node_pool_release_item(s32, s32);
    M2C_UNK particle_effects_unregister_events();
    M2C_UNK effect_task_release();
    void **d_list_pop_front(M2C_UNK *);
    s32 c_list_pop_front_checked(M2C_UNK *);
    extern M2C_UNK particle_effects_state, data_02151d18, data_02151d24, data_02151d30, g_particle_effect_free_list, g_live_particle_effects;
    s32 node;
    void **effect;
    void (*destroy)(void *);

    if (M2C_FIELD(event_info, s32 *, 24))
        return;
    event_handler_cancel(&data_02151d30);
    event_handler_cancel(&data_02151d18);
    event_handler_cancel(&data_02151d24);
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_TASK)) {
        effect_task_release();
        M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_TASK) = 0;
    }
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_ACTIVE_EFFECT_COUNT)) {
        do {
            effect = d_list_pop_front(&g_live_particle_effects);
            if (effect) {
                destroy = ((void (**)(void *))(*effect))[1];
                destroy(effect);
            }
        } while (M2C_FIELD(&particle_effects_state, s32 *, PES_ACTIVE_EFFECT_COUNT));
    }
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_NODE_RELEASE_COUNT)) {
        do {
            node = c_list_pop_front_checked(&g_particle_effect_free_list);
            if (node) {
                node_pool_release_item(node, M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_POOL));
            }
        } while (M2C_FIELD(&particle_effects_state, s32 *, PES_NODE_RELEASE_COUNT));
    }
    particle_effects_unregister_events();
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_PARTICLE_POOL)) {
        node_pool_destroy();
        M2C_FIELD(&particle_effects_state, s32 *, PES_PARTICLE_POOL) = 0;
    }
    if (M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_POOL)) {
        node_pool_destroy();
        M2C_FIELD(&particle_effects_state, s32 *, PES_EFFECT_POOL) = 0;
    }
    particle_effects_pools_shutdown();
}

/* Non-deleting destructor (vtable slot 0) of a registered particle-effect handler node:
 * reinstall the particle_data_effect vtable and free the cached text-effect handle at
 * PEN_TEXT_EFFECT_HANDLE when present, then return the node.
 * NOTE (same execution): particle_data_effect_slot_01 is the same routine plus a
 * node_pool_release_item call; spell_icons_effect_slot_00 and draw_box_effect_slot_00
 * share the install-vtable / free-owned-effect / return-self skeleton with other
 * vtables and offsets. */
void *particle_data_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    extern M2C_UNK particle_data_effect_vtable;
    M2C_FIELD(effect, M2C_UNK **, PARTICLE_DATA_EFFECT_VTABLE) = &particle_data_effect_vtable;
    if (M2C_FIELD(effect, s32 *, PEN_TEXT_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    return effect;
}

void particle_effects_init_pool(void) {
    s32 node_pool_create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *, s32, s32);
    void *effect_alloc(s32, void *, s32);
    void *s_list_clear(void *);
    void particle_list_push_front(void *, void *);
    extern M2C_UNK particle_sprite_pool;
    extern M2C_UNK data_02144084;
    void *sprite;
    s32 i;
    s32 index;

    /* Lazily build the particle sprite pools: a node pool for particle records, a
     * singly linked free-sprite list header, and the 7200-byte block split into
     * 150 x 48-byte sprite records that are all linked onto that free list.
     * Same execution as the target; no byte-for-byte twin is known
     * (particle_effects_pools_shutdown is the matching teardown). */
    if (M2C_FIELD(&particle_sprite_pool, s32 *, PSP_NODE_POOL) == 0) {
        M2C_FIELD(&particle_sprite_pool, s32 *, PSP_NODE_POOL) = node_pool_create(PSP_NODE_SIZE, PSP_NODE_COUNT, 4, &data_02144084, 330, 0);
    }
    if (M2C_FIELD(&particle_sprite_pool, void **, PSP_FREE_LIST) == NULL) {
        sprite = effect_alloc(12, &data_02144084, 335);
        if (sprite != NULL) {
            sprite = s_list_clear(sprite);
        }
        M2C_FIELD(&particle_sprite_pool, void **, PSP_FREE_LIST) = sprite;
    }
    if (M2C_FIELD(&particle_sprite_pool, void **, PSP_SPRITE_BLOCK) != NULL) {
        return;
    }
    sprite = effect_alloc(7200, &data_02144084, 345);
    M2C_FIELD(&particle_sprite_pool, void **, PSP_SPRITE_BLOCK) = sprite;
    index = 0;
    i = 0;
    do {
        if (sprite != NULL) {
            *(s32 *)sprite = index;
        }
        particle_list_push_front(M2C_FIELD(&particle_sprite_pool, void **, PSP_FREE_LIST), sprite);
        i++;
        sprite = (void *)((u8 *)sprite + PSP_SPRITE_STRIDE);
    } while (i < PSP_SPRITE_COUNT);
}

/* Tear down the three particle sprite pools built by particle_effects_init_pool:
   drain and free the sprite free list, release the 7200-byte sprite block, then
   destroy the node pool, clearing each pool field as it goes.
   Same exection as the pool-teardown tail of particle_effects_shutdown (which
   drains the live-effect and queued-node lists before calling this); no
   byte-for-byte twin is known. */
void particle_effects_pools_shutdown(void) {
    M2C_UNK effect_free(s32);
    M2C_UNK node_pool_destroy(void);
    M2C_UNK particle_free_list_destroy(void *);
    extern M2C_UNK particle_sprite_pool;
    s32 freeList;

    freeList = M2C_FIELD(&particle_sprite_pool, s32 *, PSP_FREE_LIST);
    if (freeList != 0) {
        if (freeList != 0) {
            particle_free_list_destroy((void *)freeList);
            effect_free(freeList);
        }
        M2C_FIELD(&particle_sprite_pool, s32 *, PSP_FREE_LIST) = 0;
    }
    if (M2C_FIELD(&particle_sprite_pool, s32 *, PSP_SPRITE_BLOCK) != 0) {
        effect_free(M2C_FIELD(&particle_sprite_pool, s32 *, PSP_SPRITE_BLOCK));
        M2C_FIELD(&particle_sprite_pool, s32 *, PSP_SPRITE_BLOCK) = 0;
    }
    if (M2C_FIELD(&particle_sprite_pool, s32 *, PSP_NODE_POOL) == 0) {
        return;
    }
    node_pool_destroy();
    M2C_FIELD(&particle_sprite_pool, s32 *, PSP_NODE_POOL) = 0;
}

void *particle_effect_init_from_current_ref(void *arg0, void *arg1, u8 *arg2, s32 *arg3)
{
 void *get_current_ref(void); void fx_pos_init_from_entity(void *, void *); void vector2f_init_xy(void *, s32 *, s32 *); void *s_list_clear(void *); void make_board_pos(void *, s32, s32); void particle_effect_bind_source_keyframes(void *);
 extern M2C_UNK vtable_d_list_item; extern M2C_UNK particle_system_vtable; extern M2C_UNK particle_sprite_pool;
 struct ParticleTail { u8 pad[100]; u32 spriteIndex; };
 void *self=arg0; s32 a,b; volatile u8 *p; u8 x,y;
 /* Same execution as particle_effect_init: same vtable/pool init, position init and counter tail. */
 *(void **)self=&vtable_d_list_item; M2C_FIELD(self,s32 *,4)=0; M2C_FIELD(self,s32 *,8)=0; *(void **)self=&particle_system_vtable; M2C_FIELD(self,s32 *,12)=0; M2C_FIELD(self,s32 *,16)=0;
 p=get_current_ref(); x=p[0]; y=p[1]; M2C_FIELD(self,u8 *,20)=x; M2C_FIELD(self,u8 *,21)=y;
 fx_pos_init_from_entity((u8 *)self+24,arg2); M2C_FIELD(self,s32 *,36)=0; M2C_FIELD(self,s32 *,40)=0; M2C_FIELD(self,s32 *,44)=*arg3; M2C_FIELD(self,s32 *,48)=0; M2C_FIELD(self,s32 *,52)=0; M2C_FIELD(self,s32 *,56)=-1;
 M2C_FIELD(self,u8 *,64)&=~1; M2C_FIELD(self,u8 *,64)&=~2; M2C_FIELD(self,u8 *,64)&=~4; M2C_FIELD(self,u8 *,64)&=~8;
 a=0;b=0; vector2f_init_xy((u8 *)self+68,&a,&b); M2C_FIELD(self,u16 *,80)=0; M2C_FIELD(self,void **,84)=arg1;
 s_list_clear((u8 *)self+88); make_board_pos((u8 *)self+104,0,0); particle_effect_bind_source_keyframes(self);
 ((struct ParticleTail *)self)->spriteIndex = (*(u32 *)&particle_sprite_pool)++;
 return arg0;
}

/* Constructs a particle-system node in `node`: installs the d_list vtable then
 * particle_system_vtable, seeds the board position from the x/y bytes at
 * `posBytes`, zeroes both fixed-point position vectors, stores `*param`, clears
 * the status flags and binds `sourceRef` (via particle_effect_bind_source_keyframes), then assigns the
 * next sprite-pool index.  Returns the node.
 * NOTE (same execution): particle_effect_init_from_current_ref builds the identical object; it differs
 * only in taking x/y from get_current_ref and seeding +24 with
 * fx_pos_init_from_entity instead of vector2f_init_xy. */
void *particle_effect_init(void *effect, void *sourceRef, u8 *boardBytes, s32 *valuePtr) {
    void vector2f_init_xy(void *, s32 *, s32 *);
    void *s_list_clear(void *);
    void make_board_pos(void *, s32, s32);
    void particle_effect_bind_source_keyframes(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK particle_system_vtable;
    extern M2C_UNK particle_sprite_pool;
    register void *self = effect;
    s32 pos0X, pos0Y, pos1X, pos1Y;
    volatile u8 *src = boardBytes;
    u8 x, y;
    /* Construct a particle-system effect: install the list vtable, copy the two
     * board-position bytes, zero both coordinate vectors and the board cursor,
     * bind the source entity ref, then assign the next sprite-pool index.
     * NOTE (same execution): particle_effect_init_from_current_ref runs the same construction sequence;
     * it only takes the x/y bytes from get_current_ref and seeds the first vector
     * from the entity instead. */
    *(volatile void **)self = &vtable_d_list_item;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 8) = 0;
    *(void **)self = &particle_system_vtable;
    M2C_FIELD(self, s32 *, 12) = 0;
    M2C_FIELD(self, s32 *, 16) = 0;
    x = src[0];
    y = src[1];
    M2C_FIELD(self, u8 *, PSYS_BOARD_X) = x;
    M2C_FIELD(self, u8 *, PSYS_BOARD_Y) = y;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)self + PSYS_POS_VEC, &pos0X, &pos0Y);
    M2C_FIELD(self, s32 *, 36) = 0;
    M2C_FIELD(self, s32 *, 40) = 0;
    M2C_FIELD(self, s32 *, PSYS_PARAM) = *valuePtr;
    M2C_FIELD(self, s32 *, 48) = 0;
    M2C_FIELD(self, s32 *, 52) = 0;
    M2C_FIELD(self, s32 *, 56) = -1;
    M2C_FIELD(self, u8 *, PSYS_FLAGS) &= ~1;
    M2C_FIELD(self, u8 *, PSYS_FLAGS) &= ~2;
    M2C_FIELD(self, u8 *, PSYS_FLAGS) &= ~4;
    M2C_FIELD(self, u8 *, PSYS_FLAGS) &= ~8;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)self + PSYS_VEC2, &pos1X, &pos1Y);
    M2C_FIELD(self, u16 *, 80) = 0;
    M2C_FIELD(self, void **, PSYS_SOURCE_REF) = sourceRef;
    s_list_clear((u8 *)self + PSYS_BLOCK);
    make_board_pos((u8 *)self + PSYS_BOARD_POS, 0, 0);
    particle_effect_bind_source_keyframes(self);
    {
        u32 n = M2C_FIELD(&particle_sprite_pool, u32 *, 0);
        M2C_FIELD(&particle_sprite_pool, u32 *, 0) = n + 1;
        M2C_FIELD(self, u32 *, PSYS_SPRITE_INDEX) = n;
    }
    return self;
}

M2C_UNK **particle_system_slot_00(M2C_UNK **particleSystem) {
    void effect_release_particles(void *);
    M2C_UNK particle_free_list_destroy(void *);
    extern M2C_UNK particle_system_vtable;
    /* Non-deleting destructor (particle_system_vtable slot 00): reinstall the
     * vtable, drain the live sprites and destroy the sprite list at PSYS_BLOCK.
     * NOTE (same execution): particle_system_slot_01 runs this same teardown plus
     * a trailing particle_system_node_release; file_loader_slot_00 and the other
     * slot_00 destructors share the install-vtable / free-owned-list skeleton. */
    *particleSystem = &particle_system_vtable;
    effect_release_particles(particleSystem);
    particle_free_list_destroy((void *)((s8 *)particleSystem + PSYS_BLOCK));
    return particleSystem;
}

M2C_UNK **particle_system_slot_01(M2C_UNK **particleSystem) {
    M2C_UNK particle_system_node_release(M2C_UNK **);
    void effect_release_particles(void *);
    M2C_UNK particle_free_list_destroy(void *);
    extern M2C_UNK particle_system_vtable;
    /* Deleting destructor (particle_system_vtable slot 1): reinstall the vtable,
     * drain the live sprites, destroy the sprite list at PSYS_BLOCK, then release
     * the particle-system node back into the sprite node pool.
     * NOTE (same execution): particle_system_slot_00 runs the same teardown but
     * omits the final particle_system_node_release; file_loader_destroy and the
     * other slot_01 deleting destructors share the install/free/release skeleton. */
    *particleSystem = &particle_system_vtable;
    effect_release_particles(particleSystem);
    particle_free_list_destroy((void *)((s8 *)particleSystem + PSYS_BLOCK));
    particle_system_node_release(particleSystem);
    return particleSystem;
}

/* Take one particle-sprite node from the sprite pool's node pool, using the caller's
 * node size, owner tag and allocation kind. NOTE (same execution):
 * particle_system_node_release is the matching one-call release wrapper on the same
 * PSP_NODE_POOL (no byte-for-byte whole-function twin is known). */
void particle_sprite_alloc(s32 nodeSize, s32 owner, s32 kind) {
    M2C_UNK node_pool_take(M2C_UNK, M2C_UNK, M2C_UNK, s32);
    extern M2C_UNK particle_sprite_pool;
    node_pool_take(nodeSize, owner, kind, M2C_FIELD(&particle_sprite_pool, s32 *, PSP_NODE_POOL));
}

/* Return a particle-system node to the sprite node pool: release it through
 * node_pool_release_item using the pool handle stored in particle_sprite_pool at
 * PSP_NODE_POOL. NOTE (same execution): particle_sprite_alloc is the matching
 * one-call acquire wrapper (node_pool_take on the same pool), and
 * particle_system_slot_01 is the deleting destructor that calls this release. */
M2C_UNK particle_system_node_release(M2C_UNK **node) {
    extern M2C_UNK node_pool_release_item(M2C_UNK, s32);
    extern M2C_UNK particle_sprite_pool;
    return node_pool_release_item((M2C_UNK)node, M2C_FIELD(&particle_sprite_pool, s32 *, PSP_NODE_POOL));
}

/* Resolve the effect's source ref to its registered handler's text-effect keyframe
 * block: point PEF_KEYFRAMES/PEF_KEYFRAME_DATA at the block and raise PSYS_FLAG_ACTIVE
 * so the next update ticks it. An unregistered source leaves the effect inactive.
 * NOTE (same execution): particle_effect_update re-arms an inactive effect through
 * this helper; no byte-identical whole-function twin exists. */
void particle_effect_bind_source_keyframes(void *effect) {
    s32 particle_effect_handler_get_text_handle(s32);
    s32 textHandle;

    textHandle = particle_effect_handler_get_text_handle(M2C_FIELD(effect, s32 *, PSYS_SOURCE_REF));
    if (textHandle == 0) {
        return;
    }
    M2C_FIELD(effect, s32 *, PEF_KEYFRAMES) = textHandle;
    M2C_FIELD(effect, s32 *, PEF_KEYFRAME_DATA) = (s32)(textHandle + 8);
    M2C_FIELD(effect, u8 *, PSYS_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, PSYS_FLAGS) & ~PSYS_FLAG_ACTIVE) | PSYS_FLAG_ACTIVE);
}

void effect_release_particles(void *effect) {
    M2C_UNK particle_list_push_back(s32, s32);
    s32 c_list_pop_front_checked(M2C_UNK *);
    extern M2C_UNK particle_sprite_pool;

    /* Drain the effect's live-sprite list (head at PSYS_BLOCK, count at
     * PSYS_PARTICLE_COUNT), returning each sprite to the pool's free list.
     * NOTE (same execution): c_list_drain / particle_free_list_destroy drain a
     * compact list with this same guard-then-do/while loop but discard the nodes
     * instead of recycling them; particle_effect_update calls this on every tick
     * to clear the previous frame's sprites. */
    if (M2C_FIELD(effect, s32 *, PSYS_PARTICLE_COUNT) == 0) {
        return;
    }
    do {
        particle_list_push_back(M2C_FIELD(&particle_sprite_pool, s32 *, PSP_FREE_LIST), c_list_pop_front_checked((M2C_UNK *)((s8 *)effect + PSYS_BLOCK)));
    } while (M2C_FIELD(effect, s32 *, PSYS_PARTICLE_COUNT) != 0);
}

void particle_system_set_position_fx(s32 particleSystem, void *pos) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 posY;
    s32 posX;

    /* Copy the fixed-point x/y of an FxVec2 into a particle system's position vector.
     * NOTE (same execution): effect_set_position_fx and spell_icons_effect_set_position
     * run the identical two-fx_copy sequence into their own object's position fields,
     * and effect_set_step_direct shares the shape with an extra step-count store. */
    posX = M2C_FIELD(pos, s32 *, FX_VEC_X);
    fx_copy(particleSystem + PSYS_POS_VEC_X, &posX);
    posY = M2C_FIELD(pos, s32 *, FX_VEC_Y);
    fx_copy(particleSystem + PSYS_POS_VEC_Y, &posY);
}

/* Copy the fixed-point word at *valuePtr into a particle system's playback/parameter
 * word (PSYS_PARAM), staging the source in a stack temporary for fx_copy.
 * NOTE (same execution): fx_negate stages a source word the same way but calls a
 * three-argument helper, and particle_system_set_position_fx copies two fixed-point
 * words into the position vectors with this same fx_copy pattern; no byte-for-byte
 * twin of this single-word write is known. */
void particle_system_set_param_fx(s32 particleSystem, s32 *valuePtr) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 param;

    param = *valuePtr;
    fx_copy(particleSystem + PSYS_PARAM, &param);
}

/* Return a particle effect's current keyframe index (PEF_FRAME, the field
 * particle_effect_update advances by PEF_STEP each tick). */
s32 particle_effect_get_frame(void *effect) {
    return M2C_FIELD(effect, s32 *, 12);
}

/* Program a particle effect's playback from a flag mask: set the frame step/direction
 * and starting frame, optional repeat count, loop/end frame and status bits, and store
 * the mask in the effect's flag word. effect_seek_start is used when the direction is
 * changed. NOTE (same execution): no other function applies this exact parameter set;
 * particle_effect_update is the sole consumer of the fields written here. */
void particle_effect_set_param(void *effect, unsigned int paramFlags, int value) {
    void effect_seek_start(void *);
    register int *fields = (int *)effect;
    register unsigned int flags = paramFlags;
    register int val = value;
    fields[PEF_FLAGS] = 0;
    fields[PEF_VALUE] = val;
    if (flags & PEP_FORWARD) {
        effect_seek_start(fields);
        fields[PEF_STEP] = 1;
        if (val != -1)
            fields[PEF_FRAME] = val;
        else
            fields[PEF_FRAME] = 0;
        fields[PEF_FLAGS] |= PEP_FORWARD;
    } else if (flags & PEP_BACKWARD) {
        effect_seek_start(fields);
        fields[PEF_STEP] = -1;
        if (val != -1)
            fields[PEF_FRAME] = val;
        else
            fields[PEF_FRAME] = *(int *)*(int *)((char *)fields + PEF_KEYFRAMES) - 1;
        fields[PEF_FLAGS] |= PEP_BACKWARD;
    }
    if (flags & PEP_DOUBLE_STEP) {
        fields[PEF_STEP] <<= 1;
        fields[PEF_FLAGS] |= PEP_DOUBLE_STEP;
    }
    if (flags & PEP_REPEAT) {
        fields[PEF_FLAGS] |= PEP_REPEAT;
        fields[PEF_REPEAT] = val;
    } else if (flags & PEP_END_LAST) {
        fields[PEF_FLAGS] |= PEP_END_LAST;
        fields[PEF_END_FRAME] = *(int *)*(int *)((char *)fields + PEF_KEYFRAMES) - 1;
        fields[PEF_REPEAT] = -1;
    } else if (flags & PEP_LOOP) {
        fields[PEF_FLAGS] |= PEP_LOOP;
        fields[PEF_END_FRAME] = val;
    }
    if (flags & PEP_STATUS_8)
        fields[PEF_FLAGS] |= PEP_STATUS_8;
    if (flags & PEP_STATUS_16)
        fields[PEF_FLAGS] |= PEP_STATUS_16;
    if (flags & PEP_STATUS_32)
        fields[PEF_FLAGS] |= PEP_STATUS_32;
    if (flags & PEP_FINISHED)
        fields[PEF_FLAGS] |= PEP_FINISHED;
}

/* Rewind a particle effect to its first keyframe: point the keyframe cursor at the
 * first record (PEF_KEYFRAMES + 8, past the frame-count word) and reset the current
 * frame index to 0. particle_effect_set_param calls this when playback direction
 * changes, before setting the new step/frame. NOTE (same execution): no byte-for-byte
 * twin exists; effect_seek_frame(effect, 0) lands on the same first record but leaves
 * the frame counter for its caller to set. */
void effect_seek_start(void *effect) {
    M2C_FIELD(effect, s32 *, PEF_KEYFRAME_DATA) = (s32)(M2C_FIELD(effect, s32 *, PEF_KEYFRAMES) + 8);
    M2C_FIELD(effect, s32 *, 12) = 0;
}

/* Position a particle effect's keyframe cursor on `frame`.  The keyframe block's
 * first word is the frame count; each earlier frame record is a 4-byte particle
 * count plus 16 bytes per particle, so the loop skips whole records.  Returns 1
 * when the frame is valid, 0 when it is out of range.  No other function walks
 * these records; effect_seek_start only resets the cursor to the first frame. */
s32 effect_seek_frame(void *effect, s32 frame) {
    u8 *keyframes;
    u8 *cursor;
    s32 i;
    s32 particleCount;

    keyframes = M2C_FIELD(effect, u8 **, PEF_KEYFRAMES);
    if (frame >= *(s32 *)keyframes) {
        return 0;
    }
    if (frame < 0) {
        return 0;
    }
    cursor = keyframes + 8;
    M2C_FIELD(effect, u8 **, PEF_KEYFRAME_DATA) = cursor;
    i = 0;
    while (i < frame) {
        cursor = M2C_FIELD(effect, u8 **, PEF_KEYFRAME_DATA);
        i++;
        particleCount = *(s32 *)cursor;
        if (particleCount != 0) {
            cursor = cursor + 4 + (particleCount << 4);
        } else {
            cursor = cursor + 4;
        }
        M2C_FIELD(effect, u8 **, PEF_KEYFRAME_DATA) = cursor;
    }
    return 1;
}

/*
 * Advances a 2D particle effect by one step: releases the previous frame's
 * particles, honours the playback flags, applies the camera-relative offset
 * (and optional model-space position), culls the effect when it is off screen,
 * then emits each particle described by the current keyframe into the effect's
 * render list. Same execution as the game's original (byte-for-byte match).
 */
BOOL particle_effect_update(void *effect) {
    void effect_release_particles(void *);
    void particle_effect_bind_source_keyframes(void *);
    s32 effect_seek_frame(void *, s32);
    void particle_effect_set_param(void *, u32, s32);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    void *get_unit_world_pos(void *, s32);
    s32 fx_copy(s32, s32 *);
    void point2d_init(void *);
    void effect_cull_box_size_for_kind(void *, void *);
    s32 is_world_box_visible(void *, void *, void *);
    s32 c_list_pop_front_checked(s32 *);
    void world_minus_scroll_q12(void *, void *, s16);
    void *particle_effect_resource_find_by_id(void);
    s32 particle_list_push_back(s32, s32);
    extern M2C_UNK particle_sprite_pool;
    extern M2C_UNK gp_field_state;
    register void *src;
    register s32 i;
    register void *sprite;
    register u32 flag1, flag2;
    s16 x;
    register s32 count;
    void *cam;
    s16 depth, camx;
    s32 camy;
    s32 camHit;
    s32 bounds[2], size[2], val2, val, depthAdj[1];
    volatile s16 camera[2];
    s32 tmp[1];
    effect_release_particles(effect);
    if (((AnimFlags *)((u8 *)effect + 64))->active == 0) {
        particle_effect_bind_source_keyframes(effect);
        return FALSE;
    }
    if (!M2C_FIELD(effect, s32 *, 52))
        return FALSE;
    if (M2C_FIELD(effect, s32 *, 52) & 64)
        return TRUE;
    if (M2C_FIELD(effect, s32 *, 52) & 8)
        return FALSE;
    if (!effect_seek_frame(effect, M2C_FIELD(effect, s32 *, 12))) {
        if (M2C_FIELD(effect, u32 *, 52) & 4)
            particle_effect_set_param(effect, M2C_FIELD(effect, u32 *, 52), M2C_FIELD(effect, s32 *, 60));
        if ((M2C_FIELD(effect, u32 *, 52) & 256) && M2C_FIELD(effect, s32 *, 16)) {
            M2C_FIELD(effect, s32 *, 16)--;
            particle_effect_set_param(effect, M2C_FIELD(effect, u32 *, 52), M2C_FIELD(effect, s32 *, 60));
        }
        return (M2C_FIELD(effect, u32 *, 52) & 32) != 0;
    }
    if ((M2C_FIELD(effect, u32 *, 52) & 128) && M2C_FIELD(effect, s32 *, 12) == M2C_FIELD(effect, s32 *, 56)) {
        M2C_FIELD(effect, s32 *, 12) = 0;
        effect_seek_frame(effect, 0);
    }
    M2C_FIELD(effect, s32 *, 12) += M2C_FIELD(effect, s32 *, 48);
    count = *M2C_FIELD(effect, s32 **, 40);
    if (count) {
        cam = get_current_ref();
        camHit = (same_unit_ref((u8 *)effect + 20, cam) == 0);
        if (camHit) {
            cam = get_entity_at_query_pos((u8 *)effect + 20);
            if (cam && !has_distinct_parent_ref()) {
                cam = get_unit_world_pos(cam, 0);
                val = M2C_FIELD(cam, s32 *, 4);
                fx_copy((s32)((u8 *)effect + 28), &val);
                val2 = M2C_FIELD(cam, s32 *, 8);
                fx_copy((s32)((u8 *)effect + 32), &val2);
            }
        }
        if (!((AnimFlags *)((u8 *)effect + 64))->flag3) {
            point2d_init(bounds);
            point2d_init(size);
            effect_cull_box_size_for_kind(effect, size);
            if (!is_world_box_visible((u8 *)effect + 24, size, bounds))
                return FALSE;
        }
        i = 0;
        for (src = (u8 *)M2C_FIELD(effect, void **, 40) + 4; i < count; i++, src = (u8 *)src + 16) {
            sprite = (void *)c_list_pop_front_checked(M2C_FIELD(&particle_sprite_pool, s32 **, 4));
            if (!sprite)
                continue;
            x = M2C_FIELD(effect, s16 *, 80);
            flag2 = ((AnimFlags *)((u8 *)effect + 64))->flag2;
            flag1 = ((AnimFlags *)((u8 *)effect + 64))->flag1;
            point2d_init(tmp);
            camx = M2C_FIELD(M2C_FIELD(&gp_field_state, void **, 0), s16 *, 94);
            camera[0] = camx;
            camy = M2C_FIELD(M2C_FIELD(&gp_field_state, void **, 0), volatile s16 *, 96);
            camera[1] = camy;
            world_minus_scroll_q12(depthAdj, (u8 *)effect + 32, camy);
            depth = M2C_FIELD(src, u8 *, 11) + ((s32)(depthAdj[0] << 4) >> 16) + x;
            if (depth > 244)
                depth = 244;
            M2C_FIELD(sprite, u16 *, 4) = M2C_FIELD(src, u8 *, 8) | (M2C_FIELD(src, u8 *, 9) << 5) | (M2C_FIELD(src, u8 *, 10) << 10);
            M2C_FIELD(sprite, s16 *, 6) = M2C_FIELD(src, s16 *, 4);
            M2C_FIELD(sprite, s16 *, 8) = M2C_FIELD(src, s16 *, 4);
            M2C_FIELD(sprite, u8 *, 10) = depth;
            M2C_FIELD(sprite, u8 *, 11) = M2C_FIELD(src, u8 *, 11);
            M2C_FIELD(sprite, u16 *, 12) = M2C_FIELD(src, u16 *, 6);
            M2C_FIELD(sprite, s32 *, 20) = M2C_FIELD(src, s32 *, 12);
            M2C_FIELD(sprite, void **, 16) = particle_effect_resource_find_by_id();
            if (M2C_FIELD(sprite, void **, 16) != NULL) {
                camy = *(s32 *)M2C_FIELD(sprite, void **, 16);
                {
                    u16 h = *(u16 *)(camy + 6), w = *(u16 *)(camy + 4);
                    M2C_FIELD(sprite, s32 *, 24) = *(s16 *)camy << 12;
                    M2C_FIELD(sprite, s32 *, 28) = *(s16 *)(camy + 2) << 12;
                    if (w > 8)
                        w--;
                    if (h > 8)
                        h--;
                    M2C_FIELD(sprite, s32 *, 32) = (*(s16 *)camy + w) << 12;
                    M2C_FIELD(sprite, s32 *, 36) = (*(s16 *)(camy + 2) + h) << 12;
                }
                M2C_FIELD(sprite, u8 *, 40) = *(u8 *)((u8 *)M2C_FIELD(sprite, void **, 16) + 15);
            }
            M2C_FIELD(sprite, u8 *, 41) = flag1;
            M2C_FIELD(sprite, u8 *, 42) = flag2;
            M2C_FIELD(sprite, s16 *, 44) = M2C_FIELD(src, s16 *, 0) - (M2C_FIELD(src, s16 *, 4) >> 1);
            M2C_FIELD(sprite, s16 *, 46) = M2C_FIELD(src, s16 *, 2) - (M2C_FIELD(src, s16 *, 4) >> 1);
            particle_list_push_back((s32)((u8 *)effect + 88), (s32)sprite);
        }
    }
    return FALSE;
}
