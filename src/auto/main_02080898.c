/* 5 functions from 0x02080898 to 0x02080F14 (main), found by ds-decomp. */
#include "common.h"

extern s32 data_0214af20, data_0214aef0, data_0214af0c, data_0214aefc;
extern s32 data_0214aef8, data_0214af04, data_0214af10, data_0214aef4;
extern s32 g_current_floor;
extern s32 g_occ_grid_manager;

/* A grid position packed into one u16: low byte is x, high byte is y.  Path
 * nodes keep one of these at +14 of the 8-byte node. */
typedef struct GridCoord {
    u16 value;
} GridCoord, UnkCoord02080d48;

/* Walks the positions matching the current field query and returns 1 as soon as one
 * holds a selected entity whose kind/filter bytes satisfy the query; otherwise it
 * restores the current ref and tries the next candidate, returning 0 if none qualify.
 * Same-execution family: sum_resources_in_query_box and collect_tiles_for_resource_type share the
 * pos_list_init/find/get_selected_unit/stack_array_entity_ref_slot_00 skeleton (not
 * byte-identical); get_current_ref is a tail-call thunk to current_query_ref_pair_addr. */
s32 occ_grid_nearest_entity_predicate(void *query, M2C_UNK query_src_pos) {
    M2C_UNK make_global_pos_query(M2C_UNK *, M2C_UNK);
    M2C_UNK find_matching_positions(s32, M2C_UNK *, M2C_UNK *, u8 *);
    void *get_selected_unit(void *);
    void *get_current_ref();
    u8 *get_query_param_pair();
    M2C_UNK pos_list_init(M2C_UNK *, M2C_UNK);
    M2C_UNK stack_array_entity_ref_slot_00(M2C_UNK *);
    s32 pos_list_count(M2C_UNK *);
    void *pos_list_get_ref(M2C_UNK *, s32);
    extern s32 g_field_manager;
    u32 matching_positions[16];
    u32 board_pos[3];
    s32 query_kind, field_manager, found, i;
    u8 *query_kind_byte, *pair_kind;
    void *pos_ref, *selected_unit, *current_ref, *current_ref_alt;
    void *out_pos, *out_pos_2, *out_pos_3;
    found = 0;
    pos_list_init(matching_positions, 1);
    make_global_pos_query(board_pos, query_src_pos);
    field_manager = g_field_manager;
    find_matching_positions(field_manager, matching_positions, board_pos, get_query_param_pair());
    i = 0;
    if (pos_list_count(matching_positions) > 0) {
    loop_2:
        pos_ref = pos_list_get_ref(matching_positions, i);
        out_pos = M2C_FIELD(query, void **, 4);
        M2C_FIELD(out_pos, u8 *, 0) = (u8)M2C_FIELD(pos_ref, u8 *, 0);
        M2C_FIELD(out_pos, u8 *, 1) = (u8)M2C_FIELD(pos_ref, u8 *, 1);
        selected_unit = get_selected_unit(M2C_FIELD(query, void **, 4));
        if (selected_unit) {
            query_kind_byte = M2C_FIELD(query, u8 **, 16);
            pair_kind = get_query_param_pair();
            if ((*pair_kind != *query_kind_byte) && (M2C_FIELD(selected_unit, u8 *, 228) != *M2C_FIELD(query, u8 **, 16)) ||
                ((query_kind = M2C_FIELD(query, s32 *, 8), query_kind != 20) &&
                 (query_kind != M2C_FIELD(M2C_FIELD(M2C_FIELD(selected_unit, void **, 352), void **, 8), u8 *, 92)))) {
                current_ref = get_current_ref();
                out_pos_2 = M2C_FIELD(query, void **, 4);
                M2C_FIELD(out_pos_2, u8 *, 0) = (u8)M2C_FIELD(current_ref, u8 *, 0);
                M2C_FIELD(out_pos_2, u8 *, 1) = (u8)M2C_FIELD(current_ref, u8 *, 1);
                goto block_10;
            }
            found = 1;
        } else {
            current_ref_alt = get_current_ref();
            out_pos_3 = M2C_FIELD(query, void **, 4);
            M2C_FIELD(out_pos_3, u8 *, 0) = (u8)M2C_FIELD(current_ref_alt, u8 *, 0);
            M2C_FIELD(out_pos_3, u8 *, 1) = (u8)M2C_FIELD(current_ref_alt, u8 *, 1);
        block_10:
            i++;
            if (i < pos_list_count(matching_positions))
                goto loop_2;
        }
    }
    stack_array_entity_ref_slot_00(matching_positions);
    return found;
}

/* Return the occupancy-grid manager pointer cached at g_occ_grid_manager +0 (the
 * handle created by occ_grid_manager_init and freed by occ_grid_manager_destroy).
 * NOTE (same execution): this is a plain one-load global getter, the same shape as
 * fs_get_work_header, fs_is_initialized and channel14_reset_is_busy; no whole
 * function is byte-identical to those (different global relocation). */
s32 occ_grid_manager_get(void) {
    extern s32 g_occ_grid_manager;
    return g_occ_grid_manager;
}

/* Allocate and initialise the occupancy-grid manager used by pathfinding: a 96-byte
 * manager, an 800-column head table plus 256 hash buckets, two node pools and a
 * cached floor width.  The global header keeps the manager, the two pools and a
 * pointer to the queue embedded in the manager.  Same-execution aliases: the
 * 12-byte clear helper c_list_init is byte-identical to s_list_clear, and
 * free_list_release is a tail-call thunk with the same execution as heap_context_release. */
void occ_grid_manager_init(void) {
    extern s32 g_occ_grid_manager;
    u32 *floor, allocLine, allocScratch;
    u8 floorWidth;
    u32 *manager;
    int allocResult, cell;
    int *queue;
    manager = (u32 *)effect_alloc(OCC_GRID_MANAGER_SIZE, &data_0214af20, 104);
    if (manager) {
        manager[2] = 0;
        c_list_init(manager + 6);
        manager[9] = 0;
        manager[11] = 0;
        manager[12] = 0;
        manager[13] = 0;
        manager[15] = OCC_GRID_ARENA_BYTES;
        manager[16] = OCC_GRID_ARENA_ELEM;
        manager[14] = (u32)effect_alloc(manager[15], &data_0214aef0, 222);
        if ((manager[17] = 0) != 0) {
            free_list_release(manager[17]);
        }
        manager[17] = (u32)free_list_init(manager[14], manager[15], manager[16], 4, 0);
        manager[20] = 0;
        manager[21] = 0;
        *(u8 *)(manager + 22) = 0;
        manager[23] = 0;
        allocResult = node_pool_create(OCC_GRID_NODE_POOL_ELEM, OCC_GRID_COLUMNS, 4, &data_0214af0c, 109, 0);
        ((int *)&g_occ_grid_manager)[1] = allocResult;
        allocResult = node_pool_create(OCC_GRID_ENTRY_POOL_ELEM, OCC_GRID_COLUMNS, 4, &data_0214aefc, 154, 0);
        ((int *)&g_occ_grid_manager)[2] = allocResult;
        ((int *)&g_occ_grid_manager)[3] = (int)(manager + 14);
        floor = (u32 *)&g_current_floor;
        floorWidth = floor_get_width(*floor);
        *(u8 *)(manager + 4) = floorWidth;
        queue = (int *)effect_alloc(OCC_GRID_QUEUE_SIZE, &data_0214aef8, 961);
        if (queue) {
            floorWidth = *(u8 *)(manager + 4);
            queue[2] = -1;
            queue[3] = -1;
            queue[4] = 0;
            queue[5] = -1;
            queue[6] = OCC_GRID_COLUMNS;
            queue[7] = 0;
            allocLine = 366;
            allocScratch = (u32)&data_0214af10;
            *(u8 *)(queue + 8) = floorWidth;
            allocResult = effect_alloc(OCC_GRID_COLUMN_BYTES, allocScratch, allocLine);
            cell = 0;
            *queue = allocResult;
            do {
                ((u32 *)*queue)[cell] = 0;
                cell++;
            } while (cell < OCC_GRID_COLUMNS);
            allocResult = effect_alloc(OCC_GRID_HASH_BYTES, &data_0214af04, 380);
            queue[1] = allocResult;
            mem_fill_bytes(allocResult, 0, OCC_GRID_HASH_BYTES);
        }
        allocScratch = (u32)&data_0214aef4;
        manager[5] = (u32)queue;
        allocScratch = effect_alloc(OCC_GRID_HASH_BYTES, allocScratch, 968);
        *manager = allocScratch;
        mem_fill_bytes(allocScratch, 0, OCC_GRID_HASH_BYTES);
    }
    g_occ_grid_manager = (s32)manager;
}

#pragma scheduling off
/* Destroys the occupancy-grid manager: resets the grid state (returning every column-head
 * node and hash-bucket entry to its pool), then frees the bucket queue, both node pools,
 * the manager's hash table and arena, and the manager itself.
 * NOTE (same execution): the 800-column/256-bucket return-to-pool pass is shared verbatim
 * with occ_grid_manager_reset and pathfind_clear_state; free_list_release is a tail-call
 * thunk to heap_context_release. */
void occ_grid_manager_destroy(void) {
    extern s32 g_occ_grid_manager;
    register s32 zero = 0;
    register s32 bucket;
    register s32 *queue;
    register s32 col;
    register s32 offset;
    register s32 node;
    register s32 popped;
    register s32 *entry;
    register void *manager = (void *)g_occ_grid_manager;

    if (manager) {
        occ_grid_manager_reset(manager);
        queue = (s32 *)M2C_FIELD(manager, void **, 20);
        if (queue) {
            for (col = 0; col < OCC_GRID_COLUMNS; col++) {
                node = ((s32 *)queue[0])[col];
                while (node) {
                    popped = *(s32 *)(node + 4);
                    node_pool_release_item(node, *(s32 *)((u8 *)&g_occ_grid_manager + 4));
                    node = popped;
                }
                ((s32 *)queue[0])[col] = zero;
            }
            queue[3] = -1;
            queue[2] = -1;
            queue[7] = zero;
            queue[5] = -1;
            for (bucket = 0, offset = 0; bucket < OCC_GRID_HASH_BUCKETS; bucket++, offset += OCC_GRID_BUCKET_STRIDE) {
                entry = (s32 *)(queue[1] + offset);
                while (*entry) {
                    popped = c_list_pop_front((s32)entry);
                    if (popped) node_pool_release_item(popped, *(s32 *)((u8 *)&g_occ_grid_manager + 8));
                }
            }
            effect_free(queue[0]);
            effect_free(queue[1]);
            effect_free(queue);
        }
        effect_free(*(s32 *)manager);
        node_pool_destroy(*(s32 *)((u8 *)&g_occ_grid_manager + 4));
        node_pool_destroy(*(s32 *)((u8 *)&g_occ_grid_manager + 8));
        *(s32 *)((u8 *)&g_occ_grid_manager + 8) = zero;
        free_list_release(M2C_FIELD(manager, s32 *, 68));
        effect_free(M2C_FIELD(manager, s32 *, 56));
        fx_child_list_destroy((u8 *)manager + 24);
        effect_free(manager);
    }
    g_occ_grid_manager = zero;
}
#pragma scheduling on
/* ---- Occupancy-grid search state used by pathfind_start ----
 * The manager's +20 (20) points at a 36-byte queue: +0 a 800-entry column-head
 * table, +4 the 256 hash buckets of 12 bytes, +8/+12 the lowest/highest active
 * column, +24 (24) the column count, +28 (28) the node count and +32 (32)
 * the floor width used for hashing.  Manager +44/+48 hold the first two path
 * nodes, +36/+40 are the busy/result flags and +88 a clear flag.  A path node is
 * 8 bytes (+0/+4 links, +8 column, +10 heuristic, +12 flag, +14 position,
 * +16 sentinel); a hash entry is 16 bytes (+8 node, +12 column).
 * NOTE (same execution): no byte-for-byte twin of pathfind_start is known; it
 * seeds the same node/bucket pools that pathfind_search_step later walks. */
#define PATHFIND_MAX_COST 65535
/* Starts an occupancy-grid A* search: clears the previous run, allocates the
 * two end nodes, seeds the column head and hash bucket with the initial node,
 * and records the active column range; no byte-for-byte twin is known. */
void pathfind_start(void *manager, GridCoord *goal_pos, GridCoord *start_pos) {
    extern s32 g_occ_grid_manager;
    extern s32 data_0214af08, data_0214af00;
    void *pathfind_node_acquire(void *);
    u32 pathfind_heuristic_distance(void *, void *);
    void *node_pool_take(u32, void *, u32, s32);
    void c_list_push_back(void *, void *);
    s32 *queue;
    s32 old_head;
    s32 *node;
    void *initial_node;
    s32 column;
    u32 heuristic;
    u8 bucket_key;
    s32 *entry;

    M2C_FIELD(manager, u8 *, 88) = 0;
    pathfind_clear_state(manager);
    occ_grid_manager_reset(manager);
    M2C_FIELD(manager, void **, 44) = pathfind_node_acquire(manager);
    M2C_FIELD(manager, void **, 48) = pathfind_node_acquire(manager);
    M2C_FIELD(M2C_FIELD(manager, void **, 44), GridCoord *, 14) = *goal_pos;
    M2C_FIELD(M2C_FIELD(manager, void **, 48), GridCoord *, 14) = *start_pos;
    M2C_FIELD(manager, s32 *, 36) = 1;
    heuristic = pathfind_heuristic_distance((u8 *)M2C_FIELD(manager, void **, 44) + 14, (u8 *)M2C_FIELD(manager, void **, 48) + 14);
    M2C_FIELD(M2C_FIELD(manager, void **, 44), u16 *, 8) = 0;
    M2C_FIELD(M2C_FIELD(manager, void **, 44), u16 *, 10) = heuristic < 65536 ? (u16)heuristic : PATHFIND_MAX_COST;
    M2C_FIELD(M2C_FIELD(manager, void **, 44), u16 *, 16) = PATHFIND_MAX_COST;
    initial_node = M2C_FIELD(manager, void **, 44);
    queue = M2C_FIELD(manager, s32 **, 20);
    column = M2C_FIELD(initial_node, u16 *, 8) + M2C_FIELD(initial_node, u16 *, 10);
    M2C_FIELD(initial_node, u8 *, 12) = 1;
    if (column >= queue[6])
        column = queue[6] - 1;
    old_head = ((s32 *)queue[0])[column];
    node = node_pool_take(8, &data_0214af08, 436, ((s32 *)&g_occ_grid_manager)[1]);
    if (node) {
        node[0] = (s32)initial_node;
        node[1] = 0;
    }
    bucket_key = M2C_FIELD((void *)node[0], u8 *, 14) + M2C_FIELD((void *)node[0], u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
    entry = node_pool_take(16, &data_0214af00, 771, ((s32 *)&g_occ_grid_manager)[2]);
    if (entry) {
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = (s32)node;
        entry[3] = column;
    }
    c_list_push_back((u8 *)queue[1] + bucket_key * 12, entry);
    queue[7]++;
    if (!old_head)
        ((s32 *)queue[0])[column] = (s32)node;
    else {
        ((s32 *)queue[0])[column] = (s32)node;
        node[1] = old_head;
    }
    if (queue[2] == -1 && queue[3] == -1) {
        queue[2] = column;
        queue[3] = column;
    } else if (column < queue[2])
        queue[2] = column;
    else if (column > queue[3] && column < queue[6])
        queue[3] = column;
    M2C_FIELD(manager, s32 *, 40) = 0;
}
