/* 31 functions from 0x02081DD0 to 0x02082DCC (main), found by ds-decomp. */
#include "common.h"
/* Readable aliases: stale matched-list entries still refer to the old helper names, so the
 * symbols themselves cannot be renamed yet. The emitted code and relocations are unchanged. */
#define pathfind_advance func_02082878
#define occ_grid_current_query occ_grid_manager_get
#define query_begin pathfind_query_begin
#define query_next_pos pathfind_query_next_pos
#define query_mark_done path_query_mark_done
 #define query_result_array_prepare array_vector2u8_clear_and_set_growth
 #define pathfind_context_alloc_tile_map func_020825ac
 #define pathfind_context_event_dispatch func_0208248c
#define pathfind_context_menu_cleanup func_02082534
#define pathfind_context_clear_preview_state func_020825a0
 #define pathfind_context_destroy func_020823a0
 #define pathfind_context_release_ref func_02082510

extern void *g_current_floor[2];
extern void *g_field_manager;
extern M2C_UNK g_pathfind_effect_owner;

s32 pathfind_enqueue_passable_neighbor(void *arg0, s32 map, s32 self, s16 x, s16 y, s32 ex, s32 ey);
extern s32 g_pathfind_context;

extern u32 g_occ_grid_manager[4];
void c_list_clear(void *);
void pathfind_node_release(void *, M2C_UNK);
void node_pool_release_item(M2C_UNK, M2C_UNK);
M2C_UNK c_list_pop_front(void *);
void *occ_grid_queue_pop_first(void *);
void *occ_grid_queue_pop_next(void *);
#pragma cplusplus on
/* A pending pathfinding request stored in the context's request d_list: vtable slot 0
 * is the d_list item hook, slot 1 (method) is the cancel/destroy hook invoked when a
 * request is removed by id or the context is torn down. SAME EXECUTION: no
 * byte-identical twin; the two-slot d_list-backed vtable layout is shared with the
 * other request/effect items in this file. */
struct Obj02082a8c {
    virtual void dummy();
    virtual void method();
};
#pragma cplusplus off
/* Clears a pathfinding context's scratch state so a new search can start: drains the working list
 * at +24, walks the open-set queue releasing nodes that have no parent cell, returns every node in
 * the 800-column head table and every entry in the 256 hash buckets to their pools, then resets the
 * queue indices. NOTE (same execution): the 800-column + 256-bucket cleanup block below is the same
 * code used verbatim in occ_grid_manager_reset and occ_grid_manager_destroy. */
void pathfind_clear_state(void *path) {
    s32 col;
    s32 *queueState;
    s32 *queue;
    s32 zero;
    s32 node;
    s32 next;
    s32 bucket;
    s32 offset;
    s32 result;
    s32 *entry;

    c_list_clear((s32)path + 24);
    queue = (s32 *)*(s32 *)((u8 *)path + 20);
    node = queue[2];
    queue[5] = node;
    if (node == -1) {
        node = 0;
        queue[4] = 0;
    } else {
        queue[5] = node + 1;
        queue[4] = ((s32 *)queue[0])[node];
        node = *(s32 *)queue[4];
    }

    while (node != 0) {
        if (*(u16 *)(node + 18) == 65535) {
            result = 0;
        } else {
            result = *(u16 *)(node + 18) * 20 + *(s32 *)(*(s32 *)g_occ_grid_manager[3] + 24);
        }
        if (result == 0) {
            pathfind_node_release(path, (M2C_UNK)node);
        }
        {
            register s32 *p2 asm("r2") = (s32 *)*(s32 *)((u8 *)path + 20);
            entry = (s32 *)p2[4];
            if (entry != 0 && (entry = (s32 *)entry[1]) != 0) {
                p2[4] = (s32)entry;
                node = *entry;
            } else {
                node = 0;
                if (p2[5] <= p2[3]) {
                    do {
                        p2[4] = ((s32 *)p2[0])[p2[5]++];
                        if (p2[4] != 0) {
                            node = *(s32 *)p2[4];
                            break;
                        }
                    } while (p2[5] <= p2[3]);
                }
            }
        }
    }

    queueState = (s32 *)*(s32 *)((u8 *)path + 20);
    zero = 0;
    for (col = 0; col < 800; col++) {
        node = ((s32 *)queueState[0])[col];
        while (node != 0) {
            next = *(s32 *)(node + 4);
            node_pool_release_item((M2C_UNK)node, (M2C_UNK)g_occ_grid_manager[1]);
            node = next;
        }
        ((s32 *)queueState[0])[col] = zero;
    }

    queueState[3] = -1;
    queueState[2] = -1;
    queueState[7] = 0;
    queueState[5] = -1;

    for (bucket = 0, offset = 0; bucket < 256; bucket++, offset += 12) {
        entry = (s32 *)(queueState[1] + offset);
        while (*entry != 0) {
            result = c_list_pop_front(entry);
            if (result != 0) {
                node_pool_release_item((M2C_UNK)result, (M2C_UNK)g_occ_grid_manager[2]);
            }
        }
    }

    queueState = (s32 *)occ_grid_queue_pop_first(path);
    if (queueState == 0) {
        return;
    }
    do {
        entry = (s32 *)occ_grid_queue_pop_next(path);
        pathfind_node_release(path, (M2C_UNK)queueState);
        queueState = entry;
    } while (entry != 0);
}

/* Take a reusable path node off the manager's free list, count it as live and
 * reset its links, column/heuristic, flag, tile position and id fields before
 * handing it back. The release side pushes it back and decrements the count.
 * SAME EXECUTION: no byte-identical twin of this acquire path is known. */
void *pathfind_node_acquire(void *manager) {
    void *free_list_take(s32);
    void *node;
    u16 noId;

    node = free_list_take(M2C_FIELD(manager, s32 *, PATH_NODE_FREE_LIST));
    if (node == NULL) {
        return NULL;
    }
    M2C_FIELD(manager, s32 *, PATH_NODE_LIVE_COUNT) = M2C_FIELD(manager, s32 *, PATH_NODE_LIVE_COUNT) + 1;
    if (node == NULL) {
        return node;
    }
    M2C_FIELD(node, s32 *, PATH_NODE_LINKS) = 0;
    M2C_FIELD(node, s32 *, PATH_NODE_LINKS + 4) = 0;
    M2C_FIELD(node, s16 *, PATH_NODE_COLUMN) = 0;
    M2C_FIELD(node, s16 *, PATH_NODE_HEURISTIC) = 0;
    M2C_FIELD(node, s8 *, PATH_NODE_FLAG) = 0;
    M2C_FIELD(node, s8 *, PATH_NODE_POS + 1) = 0;
    noId = PATH_NODE_NO_ID;
    M2C_FIELD(node, s8 *, PATH_NODE_POS) = 0;
    M2C_FIELD(node, u16 *, PATH_NODE_PARENT_ID) = noId;
    M2C_FIELD(node, u16 *, PATH_NODE_CHILD_ID) = noId;
    return node;
}

/* Return a checked-out path node to the manager's free list and decrement the live-node count.
 * SAME EXECUTION: release counterpart of the acquire path that pops this list and bumps the same count;
 * no byte-identical whole-function twin is known. */
void pathfind_node_release(void *manager, M2C_UNK node) {
    M2C_UNK free_list_push(s32, M2C_UNK);
    M2C_FIELD(manager, s32 *, PATH_NODE_LIVE_COUNT) = (s32) (M2C_FIELD(manager, s32 *, PATH_NODE_LIVE_COUNT) - 1);
    free_list_push(M2C_FIELD(manager, s32 *, PATH_NODE_FREE_LIST), node);
}

/* Compare two path nodes' packed tile positions (x in the low byte, y in the high byte at
 * PATH_NODE_POS): return 1 when they name the same board tile, 0 otherwise. SAME EXECUTION:
 * byte-identical to path_node_reached_goal; both are used to scan hashed bucket chains and A* lists. */
s32 path_node_pos_equal(u16 *posA, u16 *posB) {
    if (*posA == *posB) {
        return 1;
    }
    return 0;
}

s32 pathfind_heuristic_distance(u8 *from_pos, u8 *to_pos) {
    /* A* heuristic: Chebyshev distance between the two packed tile positions
     * (low byte x, high byte y). NOTE (same execution): pathfind_start and the
     * search step both call this on a pair of PATH_NODE_POS coords and store the
     * result in PATH_NODE_HEURISTIC; no byte-identical twin of the helper exists. */
    u32 fromX;
    u32 toX = to_pos[0];
    fromX = from_pos[0];
    {
        u32 fromY = from_pos[1];
        u32 toY = to_pos[1];
        s32 dx = fromX - toX;
        s32 dy = fromY - toY;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        if (dx <= dy) {
            dx = dy;
        }
        return dx;
    }
}

s32 path_node_reached_goal(u16 *nodePos, u16 *goalPos) {
    /* Return 1 when a path node's packed tile position equals the goal's (both u16
     * PATH_NODE_POS coords), else 0; used in the goal-reached check during A* extraction.
     * SAME EXECUTION: byte-identical to path_node_pos_equal. */
    if (*nodePos == *goalPos) {
        return 1;
    }
    return 0;
}

/* Tests one neighbour tile of a pathfinding origin: if the region scores it as passable
 * (below TILE_COST_BLOCKED) and it is not the goal tile, pack its board position into a
 * u16 and append a query for it to the context's query list. Returns 1 to keep scanning,
 * or 0 if the query could not be enqueued. SAME EXECUTION: the passability scoring core is
 * shared with pathfind_score_part_shape and driven over all 8 neighbours by func_02082114. */
s32 pathfind_enqueue_passable_neighbor(void *originPos, s32 region, s32 queryContext, s16 tileX, s16 tileY, s32 endX, s32 endY) {
    s32 pathfind_score_part_shape(s32,u8,u8);
    s32 pathfind_query_enqueue(s32,u16 *);
    u8 posPair[2], posBytes[2];
    posPair[1]=0;posPair[0]=0;
    if(((u32 (*)(s32,s16,s16))pathfind_score_part_shape)(region,tileX,tileY)<TILE_COST_BLOCKED) {
        if(endX!=tileX || endY!=tileY) {
            posBytes[0]=tileX;posBytes[1]=tileY;
            *(u16*)posPair=*(u16*)posBytes;
            if(!pathfind_query_enqueue(queryContext,(u16*)posPair))return 0;
        }
    }
    return 1;
}

s32 func_02082114(void *arg0, s32 arg1, void *arg2) {
    u8 x;
    s32 xm;
    s32 ym;
    s32 ex;
    s32 ey;
    s32 map;
    u8 y;
    x = ((u8 *)arg0)[0];
    y = ((u8 *)arg0)[1];
    ex = -1;
    ey = -1;
    map = g_pathfind_context;
    if (arg2) {
        ey = ((u8 *)arg2)[1];
        ex = ((u8 *)arg2)[0];
    }
    xm = x - 1;
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, xm, ym, ex, ey) == 0) {
        ym = y - 1;
        return 0;
    }
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, x, ym, ex, ey) == 0) {
        return 0;
    }
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, x + 1, ym, ex, ey) == 0) {
        return 0;
    }
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, xm, y, ex, ey) == 0) {
        return 0;
    }
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, x + 1, y, ex, ey) == 0) {
        return 0;
    }
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, xm, y + 1, ex, ey) == 0) {
        return 0;
    }
    if (pathfind_enqueue_passable_neighbor(arg0, map, arg1, x, y + 1, ex, ey) == 0) {
        return 0;
    }
    return pathfind_enqueue_passable_neighbor(arg0, map, arg1, x + 1, y + 1, ex, ey);
}

/* Scores the pathfinding region's owner part shape at a board position (Vec2b: x at +0, y at
 * +1), forwarding the tile through the global pathfinding context to pathfind_score_part_shape.
 * NOTE (same execution): no byte-identical twin; the load-global / read-two-bytes / tail-call
 * wrapper shape is shared with other thin scoring forwarders such as pos_signature_set_floor_tile. */
s32 pathfind_score_part_shape_at_pos(Vec2b *pos) {
    s32 pathfind_score_part_shape(s32, u8, u8);
    extern s32 g_pathfind_context;
    return pathfind_score_part_shape(g_pathfind_context, pos->x, pos->y);
}

/* Initialises a pathfinding-context effect: zero the listener handle and request id, set up the
 * pending-request list and cursor vector, allocate the floor-sized tile preview map, register the
 * kind-46 event listener that resets the context, and start the occupancy grid manager.
 * NOTE (same execution): no byte-identical twin is known; the listener-registration/effect-setup
 * shape is shared with the other menu-driven effects in this file. */
s32 pathfind_context_init(void *ctx) {
    s32 occ_grid_manager_init(void);
    void pathfind_context_alloc_tile_map(void *);
    s32 register_event_listener(s32, void *, void *, void *, s32);
    M2C_UNK d_list_init(void *);
    M2C_UNK vector2u8_init(void *);
    extern M2C_UNK g_pathfind_effect_owner;
    extern M2C_UNK pathfind_context_event_dispatch;

    M2C_FIELD(ctx, s32 *, PATHCTX_LISTENER) = 0;
    d_list_init((u8 *)ctx + PATHCTX_REQUEST_LIST);
    M2C_FIELD(ctx, s32 *, PATHCTX_NEXT_REQUEST_ID) = 0;
    M2C_FIELD(ctx, s32 *, PATHCTX_TILE_MAP) = 0;
    vector2u8_init((u8 *)ctx + PATHCTX_CURSOR_VEC);
    M2C_FIELD(ctx, s32 *, PATHCTX_PREVIEW_STATE) = 0;
    pathfind_context_alloc_tile_map(ctx);
    M2C_FIELD(ctx, s32 *, PATHCTX_LISTENER) =
        register_event_listener(PATHCTX_LISTENER_KIND, &pathfind_context_event_dispatch, ctx, &g_pathfind_effect_owner, PATHCTX_LISTENER_ID);
    occ_grid_manager_init();
    return (s32)ctx;
}

/* Tears down a pathfinding context: drops its ref handle, drains the pending-request list calling
 * each request's vtable destroy method, frees the tile preview map, shuts down the occupancy grid
 * manager and clears the list. Returns the same context pointer.
 * NOTE (same execution): the drain-the-d_list-and-call-each-item's-vtable-destroy loop is the same
 * teardown used by menu_entry_destroy, space_laser_effect_slot_00 and roar_effect_slot_00
 * (not byte-identical twins). */
void *func_020823a0(void *ctx) {
    M2C_UNK effect_free();
    void occ_grid_manager_destroy();
    void pathfind_context_release_ref();
    void d_list_destructor(void *);
    void *d_list_pop_front(void *);
    void *request;
    pathfind_context_release_ref();
    if (M2C_FIELD(ctx, s32 *, PATHCTX_REQUEST_LIST + D_LIST_FIRST) != 0) {
        do {
            request = d_list_pop_front((u8 *)ctx + PATHCTX_REQUEST_LIST);
            if (request != 0) {
                (*(void (**)(void *))(*(s32 *)request + 4))(request);
            }
        } while (M2C_FIELD(ctx, s32 *, PATHCTX_REQUEST_LIST + D_LIST_FIRST) != 0);
    }
    if (M2C_FIELD(ctx, s32 *, PATHCTX_TILE_MAP) != 0) {
        effect_free();
    }
    occ_grid_manager_destroy();
    d_list_destructor((u8 *)ctx + PATHCTX_REQUEST_LIST);
    return ctx;
}

/* Deleting-destructor vtable slot 1 of the sim path-finding queue-info object: free the
 * effect block handed in and pass the same pointer straight back (the `this` value).
 * SAME EXECUTION: byte-identical in shape to unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_vmi_class_type_info_slot_00 — destructor slots
 * that call a release/free helper and then return the `this` argument unchanged. */
s32 sim_path_finding_queue_info_slot_01(s32 queueInfo) {
    M2C_UNK effect_free();
    effect_free();
    return queueInfo;
}

/* Registers the two pathfinding-screen menu entries: kind 13 starts/allocates the
 * pathfinding context and kind 15 releases it.  Both route events through the shared
 * context dispatcher and cache their handles in g_pathfind_menu_manager.
 * SAME EXECUTION (not a byte-identical twin): func_02088024 registers the same pair
 * of menu kinds with its own callback, manager and registration ids. */
void pathfind_context_register_menus(void) {
    extern M2C_UNK g_pathfind_effect_owner;
    extern M2C_UNK g_pathfind_menu_manager;
    extern M2C_UNK pathfind_context_event_dispatch;

    M2C_FIELD(&g_pathfind_menu_manager, s32 *, PATHCTX_MENU_START_ENTRY) =
        create_menu_entry(GetTextBuffer(), PATHCTX_MENU_EVT_START, &pathfind_context_event_dispatch, 0,
                          &g_pathfind_effect_owner, PATHCTX_MENU_REG_START);
    M2C_FIELD(&g_pathfind_menu_manager, s32 *, PATHCTX_MENU_CLEANUP_ENTRY) =
        create_menu_entry(GetTextBuffer(), PATHCTX_MENU_EVT_CLEANUP, &pathfind_context_event_dispatch, 0,
                          &g_pathfind_effect_owner, PATHCTX_MENU_REG_CLEANUP);
}

void pathfind_context_menu_start(void *);
void func_02082534(void *);
void func_020825a0(void *);
void func_0208248c(void *ctx, void *event) {
    /* Route a pathfinding-screen menu event or the kind-46 listener to its handler:
     * kind 13 allocates the context, kind 15 releases it, and kind 46 clears the
     * context's transient preview state. SAME EXECUTION: team_sim_event_menu_handler,
     * catalog_blueprint_menu_handler and key_config_ui_event_dispatch use the same
     * +12 kind-switch/callback skeleton, with different handlers. */
    switch (M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET)) {
    case PATHCTX_MENU_EVT_START:
        pathfind_context_menu_start(event);
        return;
    case PATHCTX_MENU_EVT_CLEANUP:
        pathfind_context_menu_cleanup(event);
        return;
    case PATHCTX_LISTENER_KIND:
        pathfind_context_clear_preview_state(ctx);
        return;
    }
}

void pathfind_context_menu_start(void *event) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 pathfind_context_init();
    extern M2C_UNK g_pathfind_effect_owner;
    extern M2C_UNK g_pathfind_menu_manager;
    s32 context;

    /* Start the pathfinding screen: for a menu event whose UI_WINDOW_CMD_OFFSET (+260)
     * command id is PATHCTX_MENU_CMD_START, allocate the context effect, initialise it
     * and cache its handle at +8 of g_pathfind_menu_manager. NOTE (same execution):
     * spell_source_tracker_get_or_init, display_object_manager_get and query_cursor_prepare
     * use the same get-or-init skeleton with their own singleton, size and init routine. */
    if (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET) != PATHCTX_MENU_CMD_START) {
        return;
    }
    context = effect_alloc(PATHCTX_EFFECT_SIZE, &g_pathfind_effect_owner, PATHCTX_EFFECT_LINE);
    if (context != 0) {
        context = pathfind_context_init();
    }
    M2C_FIELD(&g_pathfind_menu_manager, s32 *, PATHCTX_MANAGER_CONTEXT) = context;
}

/* Release the refcounted handle stored at *handlePtr: if non-null, flag it for
 * release with ref_handle_mark_release_value and zero the slot. Used by the
 * pathfind context cleanup menu to drop the cached context handle (the file
 * aliases this routine as pathfind_context_release_ref).
 * NOTE (same execution): sim_combat_stand_ground_release_timer,
 * sim_combat_hold_position_release_timer, shop_menu_release_timer and
 * event_handler_cancel are byte-identical — same null-test/bail-and-clear
 * shape and the same ref_handle_mark_release_value callee. */
void func_02082510(s32 *handlePtr) {
    M2C_UNK ref_handle_mark_release_value();
    if (*handlePtr == 0) {
        return;
    }
    ref_handle_mark_release_value();
    *handlePtr = 0;
}

/* Handle the pathfinding context's kind-15 cleanup menu: phase 0 only releases the cached
 * context's ref handle; phase 2 tears down its listeners/occ grid, frees it and clears the
 * manager's handle.  Other phases are ignored.
 * NOTE (same execution): field_scene_menu_cleanup handles the same menu kind through the
 * same +24 phase selector but a different teardown, so it is not a byte-identical twin. */
void func_02082534(void *menu) {
    M2C_UNK effect_free();
    void pathfind_context_release_ref();
    void *pathfind_context_destroy(void *);
    extern M2C_UNK g_pathfind_menu_manager;
    s32 phase;
    s32 context;

    phase = M2C_FIELD(menu, s32 *, FIELD_MENU_ACTION_PHASE);
    switch (phase) {
    case PATHCTX_CLEANUP_RELEASE:
        if (M2C_FIELD(&g_pathfind_menu_manager, s32 *, PATHCTX_MANAGER_CONTEXT) == 0) {
            return;
        }
        pathfind_context_release_ref();
        return;
    case PATHCTX_CLEANUP_DESTROY:
        context = M2C_FIELD(&g_pathfind_menu_manager, s32 *, PATHCTX_MANAGER_CONTEXT);
        if (context == 0) {
            return;
        }
        if (context != 0) {
            pathfind_context_destroy((void *)context);
            effect_free(context);
        }
        M2C_FIELD(&g_pathfind_menu_manager, s32 *, PATHCTX_MANAGER_CONTEXT) = 0;
        return;
    }
}

/* Clear the pathfinding context's transient preview state (PATHCTX_PREVIEW_STATE):
 * the kind-46 listener in pathfind_context_event_dispatch calls this to reset the
 * scratch state so a fresh path preview can begin. SAME EXECUTION: no byte-identical
 * twin is known; other context helpers share this single-field clear shape. */
void func_020825a0(void *ctx) {
    M2C_FIELD(ctx, s32 *, PATHCTX_PREVIEW_STATE) = 0;
}

void func_020825ac(void *ctx) {
    s32 floor_get_width(void *);
    s32 floor_get_height(void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);

    /* Allocate the path-preview tile map for the current floor: cache its width and
       height in the context and reserve one 16-bit entry per tile. This is the
       pathfind_context_alloc_tile_map helper. SAME EXECUTION: no byte-identical
       whole-function twin is known; the effect allocation is shared with the other
       pathfinding effects in this file. */
    M2C_FIELD(ctx, s32 *, PATHCTX_FLOOR_WIDTH) = floor_get_width(g_current_floor[0]);
    M2C_FIELD(ctx, s32 *, PATHCTX_TILE_MAP) = effect_alloc(M2C_FIELD(ctx, s32 *, PATHCTX_FLOOR_WIDTH) * (M2C_FIELD(ctx, s32 *, PATHCTX_FLOOR_HEIGHT) = floor_get_height(g_current_floor[0])) * 2, &g_pathfind_effect_owner, PATHCTX_TILE_MAP_LINE);
}

s32 pathfind_next_request_id(void *pathCtx) {
    s32 nextId;

    /* Hand out the next unique path-request id: increment the context counter at
     * PATHCTX_NEXT_REQUEST_ID and wrap the signed-overflow value -1 back to 0.
     * NOTE (same execution): no byte-identical twin is known; the sim_*_spell_slot_04
     * readers only test a -1 sentinel on a +20 counter in their own objects. */
    nextId = M2C_FIELD(pathCtx, s32 *, PATHCTX_NEXT_REQUEST_ID) + 1;
    M2C_FIELD(pathCtx, s32 *, PATHCTX_NEXT_REQUEST_ID) = nextId;
    if (nextId == -1) {
        M2C_FIELD(pathCtx, s32 *, PATHCTX_NEXT_REQUEST_ID) = 0;
    }
    return M2C_FIELD(pathCtx, s32 *, PATHCTX_NEXT_REQUEST_ID);
}

/* Creates a pathfinding request for the selected unit at `unitCursor` heading toward
 * `goalPos`, assigns it the context's next request id and appends it to the context's
 * pending-request list. Returns the id, or -1 if no unit is selected or the request
 * effect cannot be allocated.
 * NOTE (same execution): no byte-identical twin of this enqueue is known. */
s32 pathfind_request_enqueue(void *pathCtx, u8 *unitCursor, u8 *goalPos) {
    void *get_selected_unit(void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK vector2u8_init(void *);
    s32 pathfind_next_request_id(void *);
    void *get_unit_board_pos(void *, s32);
    void d_list_push_back(void *, void *);
    extern M2C_UNK g_pathfind_effect_owner, vtable_d_list_item, pathfinding_request_vtable;
    s32 requestId = -1;
    void *unit;
    u8 *boardPos, *request;
    unit = get_selected_unit(unitCursor);
    if (unit != NULL) {
        request = (u8 *)effect_alloc(PATH_REQUEST_SIZE, &g_pathfind_effect_owner, FX_KIND_PATH_REQUEST);
        if (request != NULL) {
            *(void **)request = &vtable_d_list_item;
            *(u32 *)(request + 4) = 0;
            *(u32 *)(request + 8) = 0;
            *(void **)request = &pathfinding_request_vtable;
            vector2u8_init(request + PATH_REQUEST_START_VEC);
            vector2u8_init(request + PATH_REQUEST_GOAL_VEC);
        }
        if (request != NULL) {
            requestId = pathfind_next_request_id(pathCtx);
            request[PATH_REQUEST_CURSOR] = unitCursor[0]; request[PATH_REQUEST_CURSOR + 1] = unitCursor[1];
            boardPos = (u8 *)get_unit_board_pos(unit, 0);
            request[PATH_REQUEST_UNIT_POS] = boardPos[4]; request[PATH_REQUEST_UNIT_POS + 1] = boardPos[5];
            request[PATH_REQUEST_GOAL_POS] = goalPos[4]; request[PATH_REQUEST_GOAL_POS + 1] = goalPos[5];
            *(u32 *)(request + PATH_REQUEST_TAIL) = 0;
            *(s32 *)(request + PATH_REQUEST_ID) = requestId;
            d_list_push_back((u8 *)pathCtx + PATHCTX_REQUEST_LIST, request);
        }
    }
    return requestId;
}

/*
 * Advance an actor's A* path search by up to six units of progress: 0 = failed,
 * 1 = still searching, 2 = path ready, 3 = blocked by another unit.  On status 2
 * the query result tile is expanded into the surrounding cells and the function
 * returns 3 if any of them holds a different unit.
 * NOTE (same execution): the query-iterator preamble and the position-copy/compare
 * loop are the same sequence used by query_collect_positions; same_unit_ref itself is
 * byte-identical to same_query_unit and same_magic_influence_unit.
 */
u32 sim_astar_search_step(void *path, void *actor, M2C_UNK goal) {
    void collect_query_area_positions(void *, void *, s32, void *, void *);
    s32 occ_grid_current_query(void);
    M2C_UNK query_begin(void);
    void *query_next_pos(void);
    void query_mark_done(void);
    s32 pathfind_advance(void *, s32, s32);
    s32 same_unit_ref(void *, void *);
    void *get_query_param_pair(void);
    void pos_list_init(void *, s32);
    void stack_array_entity_ref_slot_00(void *);
    s32 pos_list_count(void *);
    void pos_list_get_ref(void *, s32);
    void init_byte_board_pos(void *, u8, u8);
    u8 positions[64], queryTile[8]; GridPos testPos[2];
    s32 map;
    void *world;
    u32 status;
    s32 i;
    u8 *posPtr;
    s32 isOtherUnit;

    while (M2C_FIELD(path, s32 *, PATH_SEARCH_COUNTER) < PATH_MAX_PROGRESS) {
        i = 0;
        status = pathfind_advance(path, (s32)actor, goal);
        M2C_FIELD(path, s32 *, PATH_CURRENT_STEP) = i;
        switch (status) {
        default: case 1: break;
        case 2:
            occ_grid_current_query(); query_begin(); occ_grid_current_query();
            posPtr = query_next_pos();
            if (posPtr) {
                pos_list_init(positions, 1);
                map = M2C_FIELD(actor, s32 *, SIM_ACTOR_BOARD_POS);
                init_byte_board_pos(queryTile, posPtr[0], posPtr[1]);
                world = g_field_manager;
                collect_query_area_positions(world, positions, map, queryTile, get_query_param_pair());
                for (i = 0; i < pos_list_count(positions); i++) {
                    posPtr = ((u8 *(*)(void *, s32))pos_list_get_ref)(positions, i);
                    testPos[0] = *(GridPos *)posPtr;
                    if (same_unit_ref(testPos, (u8 *)actor + SIM_ACTOR_TILE_REF) == 0) isOtherUnit = 1; else isOtherUnit = 0;
                    if (isOtherUnit) {
                        occ_grid_current_query(); query_mark_done(); stack_array_entity_ref_slot_00(positions);
                        return 3;
                    }
                }
                stack_array_entity_ref_slot_00(positions);
            }
        case 0: case 3: return status;
        }
    }
    return 1;
}

s32 func_02082878(void *arg0, s32 arg1, s32 arg2) {
    s32 floor_get_width(void *);
    void func_0211069c(void *, s32, s32);
    s32 occ_grid_manager_get(void);
    void func_02080d48(void *, void *, void *);
    s32 pathfind_search_step(void *);
    void *d_list_pop_front(void *);
    extern void *g_current_floor[];
    void *node;
    s32 result;
    s32 state;
    s32 width;
    u8 end[2];
    u8 start[2];
    void *obj;

    if (M2C_FIELD(arg0, s32 *, 16) == 0) goto fail;
    node = M2C_FIELD(arg0, void **, 8);
    if (M2C_FIELD(node, s32 *, 32) != arg2) goto fail;
    M2C_FIELD(arg0, s32 *, 48) = arg1;
    switch (M2C_FIELD(node, s32 *, 36)) {
    case 0:
        width = floor_get_width(g_current_floor[0]);
        M2C_FIELD(arg0, u8 *, 32) = 0;
        M2C_FIELD(arg0, u8 *, 33) = width - 1;
        func_0211069c(M2C_FIELD(arg0, void **, 24), 0,
                      M2C_FIELD(arg0, s32 *, 40) * M2C_FIELD(arg0, s32 *, 44) * 2);
        end[1] = 0; end[0] = 0;
        end[0] = M2C_FIELD(node, u8 *, 20);
        end[1] = M2C_FIELD(node, u8 *, 21);
        start[1] = 0; start[0] = 0;
        start[0] = M2C_FIELD(node, u8 *, 28);
        start[1] = M2C_FIELD(node, u8 *, 29);
        M2C_FIELD(arg0, u16 **, 24)[start[1] * M2C_FIELD(arg0, s32 *, 40) + start[0]] = 1;
        func_02080d48((void *)occ_grid_manager_get(), end, start);
        M2C_FIELD(node, s32 *, 36) = 1;
        break;
    case 1: break;
    default: goto fail;
    }
    state = 3;
    result = pathfind_search_step((void *)occ_grid_manager_get());
    obj = (void *)occ_grid_manager_get();
    M2C_FIELD(arg0, s32 *, 36) += M2C_FIELD(obj, s32 *, 92);
    if (result == 1) return 1;
    if (result == 2) state = 2;
    else if (result != 4) state = 3;
    obj = d_list_pop_front((u8 *)arg0 + 4);
    if (obj) M2C_FIELD(M2C_FIELD(obj, void **, 0), void (**)(void *), 4)(obj);
    return state;
fail:
    return 0;
}

/* Runs a fresh occupancy-grid position query, counts its tiles and stamps the count onto the
 * result array, then re-runs the query and appends every yielded ByteBoardPos to that array.
 * NOTE (same execution): the query preamble and the find-a-position loop are the same sequence
 * used by pathfind_advance (func_02082878); both drive occ_grid_current_query/query_begin/
 * query_next_pos. */
void query_collect_positions(M2C_UNK grid, M2C_UNK positions) {
    M2C_UNK array_vector2u8_push_board_pos(M2C_UNK, void *);
    s32 occ_grid_current_query(void);
    M2C_UNK query_begin(void);
    void *query_next_pos(void);
    M2C_UNK query_result_array_prepare(M2C_UNK, s32);
    M2C_UNK vector2u8_init(void *);
    M2C_UNK copy_byte_board_pos(void *, void *);
    u32 posStorage[4];
    s32 count;
    u8 *pos;
    u8 y;
    u8 x;

    occ_grid_current_query();
    query_begin();
    count = 0;
    occ_grid_current_query();
    if (query_next_pos() != NULL) {
        do {
            count++;
            occ_grid_current_query();
        } while (query_next_pos() != NULL);
    }
    if (count == 0) {
        return;
    }
    query_result_array_prepare(positions, count);
    vector2u8_init(&posStorage[2]);
    occ_grid_current_query();
    query_begin();
    occ_grid_current_query();
    pos = (u8 *)query_next_pos();
    if (pos == NULL) {
        return;
    }
    do {
        y = pos[1];
        x = pos[0];
        ((u8 *)&posStorage[3])[0] = x;
        ((u8 *)&posStorage[3])[1] = y;
        copy_byte_board_pos(&posStorage[0], &posStorage[2]);
        array_vector2u8_push_board_pos(positions, &posStorage[0]);
        occ_grid_current_query();
        pos = (u8 *)query_next_pos();
    } while (pos != NULL);
}

#pragma cplusplus on
extern "C" void pathfind_request_remove_by_id(void *pathCtx, s32 requestId) {
    void d_list_remove(void *, void *);
    void *next;
    void *request;

    /* Removes the pending pathfinding request with the given id from the context's
     * request d_list and invokes its virtual cancel/destroy hook (vtable slot 1),
     * leaving the other queued requests untouched. Does nothing when the list is
     * empty or no request carries that id.
     * NOTE (same execution): no byte-identical twin. sim_scan_manager_remove_entity_commands
     * runs the same find-by-id / unlink / virtual-destroy skeleton over a grow array
     * instead of a d_list, and sim_unit_remove_visual_effect shares the list walk. */
    if (M2C_FIELD(pathCtx, s32 *, PATHCTX_REQUEST_LIST + D_LIST_COUNT) != 0) {
        request = M2C_FIELD(pathCtx, void **, PATHCTX_REQUEST_LIST + D_LIST_FIRST);
        if (request != NULL) {
loop_4:
            next = M2C_FIELD(request, void **, D_LIST_NODE_NEXT);
            if (M2C_FIELD(request, s32 *, PATH_REQUEST_ID) == requestId) {
                d_list_remove((u8 *)pathCtx + PATHCTX_REQUEST_LIST, request);
                if (request == NULL) {
                    return;
                }
                ((Obj02082a8c *)request)->method();
                return;
            }
            request = next;
            if (next == NULL) {
                return;
            }
            goto loop_4;
        }
    }
}
#pragma cplusplus off
/* Fills the region's u16 cost map at (x, y) with the worst tile cost covered by the owner's
 * catalog part-shape rectangle: an unset cell triggers a fresh walk of every shape cell via
 * pathfind_score_tile_cost, keeping the highest cost; a blocked cell (200) is cached and
 * returned early, as are positions outside the region.
 * NOTE (same execution): this shape-wide scan calls the same pathfind_score_tile_cost walk
 * used by the 8-neighbour passability check func_02082114. */
s32 pathfind_score_part_shape(s32 region, u8 x, u8 y) {
s32 pathfind_score_tile_cost(s32,s32,s32); void *catalog_get_part_offset(void *);
s32 originX = x;
s32 originY = y;
register s32 offset;
register u16 *costMap;
register u8 *shape;
register s32 tileX;
register s32 tileY;
s32 width, cost;
void *shapeObj;
if (!(originX >= 0 && originY >= 0 && originX < M2C_FIELD((void *)region, s32 *, NAV_REGION_WIDTH) && originY < M2C_FIELD((void *)region, s32 *, NAV_REGION_HEIGHT)))
    return TILE_COST_BLOCKED;
width = M2C_FIELD((void *)region, s32 *, NAV_REGION_WIDTH);
offset = (originY * width + originX) * 2;
costMap = M2C_FIELD((void *)region, u16 **, NAV_REGION_COST_MAP);
if (*(u16 *)((u8 *)costMap + offset) == 0) {
 shapeObj = catalog_get_part_offset(M2C_FIELD(M2C_FIELD((void *)region, void **, NAV_REGION_OWNER), void **, NAV_OWNER_BOARD));
 shape = shapeObj;
 tileY = originY;
 while (tileY < originY + shape[CATALOG_PART_SHAPE_HEIGHT]) {
  tileX = originX;
  while (tileX < originX + shape[CATALOG_PART_SHAPE_WIDTH]) {
   cost = pathfind_score_tile_cost(region, tileX, tileY);
   if ((u32)cost > *(u16 *)((u8 *)costMap + offset)) {
    *(u16 *)((u8 *)costMap + offset) = (u16)cost;
    if (*(u16 *)((u8 *)costMap + offset) == TILE_COST_BLOCKED) return TILE_COST_BLOCKED;
   }
   tileX = (s16)(tileX + 1);
  }
  tileY = (s16)(tileY + 1);
 }
}
return *(u16 *)((u8 *)costMap + offset);
}

/* Scores one tile for the region's owner as a pathfinding cost: 1 when empty, 3
 * when an ally stands there, 150 for an enemy (the scan stops early), and 200 when
 * the tile lies outside the region or has no valid unit info. The position query
 * gathers every occupant and keeps the highest cost; pathfind_score_part_shape folds these
 * over the owner's part shape.
 * NOTE (same execution): init_byte_board_pos and vector2s8_init_xy write the same
 * tagged ByteBoardPos layout that seeds the query here. */
s32 pathfind_score_tile_cost(s32 region, s32 x, s32 y) {
    void init_byte_board_pos(void *, u8, u8);
    void part_info_direction_mask(void *, void *);
    void set_pos_query_filter(void *, void *, void *);
    s32 catalog_part_tile_stat(void *, void *);
    void pos_list_init(void *, s32);
    void *get_query_param_pair(void);
    void find_matching_positions(void *, void *, void *, void *);
    s32 pos_list_count(void *);
    void pos_list_get_ref(void *, s32);
    void *get_entity_at_query_pos(void);
    s32 entity_has_timer_action(void *);
    void stack_array_entity_ref_slot_00(void *);
    void *map;
    u32 cost;
    s32 i;
    u8 query[12];
    u8 tile[8];
    u32 filter;
    u32 positions[16];
    void *entity;
    map = *(void **)((u8 *)*(void **)((u8 *)region + NAV_REGION_OWNER) + NAV_OWNER_BOARD);
    init_byte_board_pos(tile, x, y);
    part_info_direction_mask(&filter, *(void **)((u8 *)*(void **)((u8 *)region + NAV_REGION_OWNER) + NAV_OWNER_BOARD));
    set_pos_query_filter(query, tile, &filter);
    if (query[4] >= *(s32 *)((u8 *)region + NAV_REGION_WIDTH) || query[5] >= *(s32 *)((u8 *)region + NAV_REGION_HEIGHT))
        return TILE_COST_BLOCKED;
    if (catalog_part_tile_stat(map, query)) {
        cost = TILE_COST_EMPTY;
        pos_list_init(positions, 1);
        map = g_field_manager;
        find_matching_positions(map, positions, query, get_query_param_pair());
        i = 0;
        if (pos_list_count(positions) > 0) {
            do {
                pos_list_get_ref(positions, i);
                entity = get_entity_at_query_pos();
                if (entity && entity != *(void **)((u8 *)region + NAV_REGION_OWNER)) {
                    if (entity_has_timer_action(entity)) {
                        if (cost < TILE_COST_FRIENDLY)
                            cost = TILE_COST_FRIENDLY;
                    } else if (cost < TILE_COST_HOSTILE) {
                        cost = TILE_COST_HOSTILE;
                        break;
                    }
                }
                i++;
            } while (i < pos_list_count(positions));
        }
        stack_array_entity_ref_slot_00(positions);
    } else
        cost = TILE_COST_BLOCKED;
    return cost;
}

/* Vtable slot 00 (non-deleting destructor) of the sim path-finding queue-info
 * object: the object owns no resources that this hook must release, so it does
 * nothing and returns. SAME EXECUTION: byte-identical to every empty non-deleting
 * destructor slot in this build (e.g. sim_scan_command_slot_00, vector2u8_slot_00,
 * noop_destructor); sim_path_finding_queue_info_slot_01 is its deleting twin at
 * slot 01. */
void sim_path_finding_queue_info_slot_00(void) {
}

/* Initialise a gfx-list container used by the sim pool managers: install the pool-slot
 * vtable at +0, set up the gfx list at +4 with capacity 14, and zero the two embedded
 * u8 key arrays at +40/+64. NOTE (same execution): no byte-identical twin; the sibling
 * inventory_collection_init shares this skeleton but uses a different vtable, capacity (21) and
 * arrays, so it is NOT the same execution. */
M2C_UNK **func_02082d28(M2C_UNK **container) {
    M2C_UNK array_u8_init(void *, M2C_UNK);
    M2C_UNK gfx_list_init(void *, void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_gfx_list_container_vtable;
    extern M2C_UNK g_gfx_list_container_kind;
    *container = &g_gfx_list_container_vtable;
    gfx_list_init((void *)((s8 *)container + GFX_LIST_CONTAINER_GFX_LIST), &g_gfx_list_container_kind, 14, 1);
    array_u8_init((void *)((s8 *)container + GFX_LIST_CONTAINER_KEYS_A), 1);
    array_u8_init((void *)((s8 *)container + GFX_LIST_CONTAINER_KEYS_B), 1);
    return container;
}

/* Vtable slot 0 of the gfx-list container shared by the sim index/instance pool managers:
 * reset the container in place for reuse by tearing down its two embedded u8 key arrays
 * and its gfx list, but leave the container block allocated.
 * SAME EXECUTION: sim_index_and_instance_pool_slot_01 is this exact teardown plus a final
 * effect_free (the deleting destructor), and sim_pool_destroy_embedded_arrays is byte-identical,
 * clearing the same three arrays through their REF_POOL_* aliases. */
s32 sim_index_and_instance_pool_slot_00(s32 container) {
    M2C_UNK byte_vector_dtor(s32);
    M2C_UNK ptr_array_slot_00(s32);
    byte_vector_dtor(container + GFX_LIST_CONTAINER_KEYS_B);
    byte_vector_dtor(container + GFX_LIST_CONTAINER_KEYS_A);
    ptr_array_slot_00(container + GFX_LIST_CONTAINER_GFX_LIST);
    return container;
}

/* Deleting-destructor vtable slot 1 of the gfx-list container shared by the sim
 * index/instance pool managers: tear down both embedded u8 key arrays and the gfx
 * list, then free the container block itself.
 * NOTE (same execution): sim_index_and_instance_pool_slot_00 (just above) is this
 * exact teardown without the final effect_free. */
s32 sim_index_and_instance_pool_slot_01(s32 container) {
    byte_vector_dtor(container + GFX_LIST_CONTAINER_KEYS_B);
    byte_vector_dtor(container + GFX_LIST_CONTAINER_KEYS_A);
    ptr_array_slot_00(container + GFX_LIST_CONTAINER_GFX_LIST);
    effect_free(container);
    return container;
}

