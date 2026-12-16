/* 13 functions from 0x02080F14 to 0x02081DD0 (main), found by ds-decomp. */
#include "common.h"

/* One A* step over the occupancy grid: pop the current queue entry, release its
 * bucket node, test for the goal, then skip or relax each neighbour and reinsert
 * the updated queue entry. NOTE (same execution): the bucket-entry insertion and
 * queue head/tail update in the tail are the same sequence as pathfind_start
 * (src/auto/main_02080898.c); the reset/clear paths shared with
 * occ_grid_manager_reset and pathfind_clear_state are identical. */
void pathfind_search_step(void *arg0) {
    void assertion_failure(M2C_UNK, M2C_UNK, M2C_UNK, s32);
    extern char data_0214af24[], data_0214af74[], data_0214af14[];
    void pathfind_clear_state(void *);
    void occ_grid_manager_reset(void *);
    void c_list_remove(void *, void *);
    M2C_UNK node_pool_release_item(s32, s32);
    extern void *data_021552f0;
    s32 path_node_reached_goal(void *, void *);
    void pathfind_node_release(void *, void *);
    M2C_UNK c_list_clear(s32);
    s32 func_02082114(void *, void *, void *);
    s32 pathfind_score_part_shape_at_pos(void *, void *);
    s32 path_node_pos_equal(void *, void *);
    u32 pathfind_heuristic_distance(void *, void *);
    void *occ_grid_queue_find_node(void *, void *);
    void occ_grid_bucket_remove(void *, void *);
    void occ_grid_bucket_push_node(void *, M2C_UNK *);
    s32 state = M2C_FIELD(arg0, s32 *, 36);
    void *queue;
    void *node = 0;
    void **entries;
    void *entry, *item, *next, *link, *base;
    s32 index, i;
    u8 bucket;
    void *goal, *parent, *current, *tmp;
    u16 id;
    u32 cost, estimate;
    void *found, *foundentry, *scan, *candidate, *following;
    s32 count;
    s32 found_col;
    if (!(state > 0 && state < 5))
        assertion_failure((M2C_UNK)data_0214af24, (M2C_UNK)data_0214af74, (M2C_UNK)data_0214af14, 198);
    state = M2C_FIELD(arg0, s32 *, 36);
    if (state == 2 || state == 3) return;
    M2C_FIELD(arg0, s32 *, 92) = 0;
    if (M2C_FIELD(arg0, u8 *, 88)) {
        pathfind_clear_state(arg0);
        M2C_FIELD(arg0, s32 *, 36) = 3;
        return;
    }
    M2C_FIELD(arg0, s32 *, 40)++;
    queue = M2C_FIELD(arg0, void **, 20);
    index = M2C_FIELD(queue, s32 *, 8);
    if (index > -1) node = *(void **)M2C_FIELD(queue, void ***, 0)[index];
    entries = M2C_FIELD(queue, void ***, 0);
    if (node == 0) {
        occ_grid_manager_reset(arg0);
        M2C_FIELD(arg0, s32 *, 36) = 3;
        return;
    }
    if (index != -1) {
        entry = entries[index];
        item = *(void **)entry;
        next = M2C_FIELD(entry, void **, 4);
        if (next == 0) {
        bucket = M2C_FIELD(item, u8 *, 14) + M2C_FIELD(item, u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
        base = (u8 *)M2C_FIELD(queue, void **, 4) + bucket * 12;
        link = *(void **)base;
        while (link) {
            if (M2C_FIELD(link, void **, 8) == entry) {
                c_list_remove(base, link);
                if (link) node_pool_release_item((s32)link, M2C_FIELD(&data_021552f0, s32 *, 8));
                break;
            }
            link = *(void **)link;
        }
        node_pool_release_item((s32)entries[index], M2C_FIELD(&data_021552f0, s32 *, 4));
        entries[index] = 0;
        {
            if (index == M2C_FIELD(queue, s32 *, 12)) {
                M2C_FIELD(queue, s32 *, 8) = -1;
                M2C_FIELD(queue, s32 *, 12) = -1;
            } else {
                for (i = index + 1; i <= M2C_FIELD(queue, s32 *, 12); i++) {
                    if (entries[i]) {
                        M2C_FIELD(queue, s32 *, 8) = i;
                        break;
                    }
                }
            }
        }
        } else {
        bucket = M2C_FIELD(item, u8 *, 14) + M2C_FIELD(item, u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
        base = (u8 *)M2C_FIELD(queue, void **, 4) + bucket * 12;
        link = *(void **)base;
        while (link) {
            if (M2C_FIELD(link, void **, 8) == entry) {
                c_list_remove(base, link);
                if (link) node_pool_release_item((s32)link, M2C_FIELD(&data_021552f0, s32 *, 8));
                break;
            }
            link = *(void **)link;
        }
        node_pool_release_item((s32)entries[index], M2C_FIELD(&data_021552f0, s32 *, 4));
        entries[index] = next;
        }
        M2C_FIELD(item, u8 *, 12) = 0;
        M2C_FIELD(queue, s32 *, 28)--;
    }
    goal = M2C_FIELD(arg0, void **, 48);
    if (path_node_reached_goal((u8 *)node + 14, (u8 *)goal + 14)) {
        id = M2C_FIELD(node, u16 *, 16);
        if (id == 65535) parent = 0;
        else parent = (void *)(id * 20 + M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), s32 *, 24));
        if (parent) id = (u32)((u8 *)parent - (u8 *)M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), void **, 24)) / 20;
        else id = 65535;
        M2C_FIELD(goal, u16 *, 16) = id;
        if (node != M2C_FIELD(arg0, void **, 44)) pathfind_node_release(arg0, node);
        current = goal;
        id = M2C_FIELD(current, u16 *, 16);
        if (id == 65535) parent = 0;
        else parent = (void *)(id * 20 + M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), s32 *, 24));
        do {
            if (current) id = (u32)((u8 *)current - (u8 *)M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), void **, 24)) / 20;
            else id = 65535;
            M2C_FIELD(parent, u16 *, 18) = id;
            id = M2C_FIELD(parent, u16 *, 16);
            current = parent;
            if (id == 65535) parent = 0;
            else parent = (void *)(id * 20 + M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), s32 *, 24));
        } while (current != M2C_FIELD(arg0, void **, 44));
        pathfind_clear_state(arg0);
        M2C_FIELD(arg0, s32 *, 36) = 2;
        return;
    }
    c_list_clear((s32)arg0 + 24);
    id = M2C_FIELD(node, u16 *, 16);
    if (id == 65535) parent = 0;
    else parent = (void *)(id * 20 + M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), s32 *, 24));
    if (parent) parent = (u8 *)parent + 14;
    if (!func_02082114((u8 *)node + 14, arg0, parent)) {
        current = M2C_FIELD(arg0, void **, 24);
        while (current) {
            tmp = *(void **)current;
            if (M2C_FIELD(current, u8 *, 12)) {
                queue = M2C_FIELD(arg0, void **, 20);
                bucket = M2C_FIELD(current, u8 *, 14) + M2C_FIELD(current, u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
                base = (u8 *)M2C_FIELD(queue, void **, 4) + bucket * 12;
                scan = base ? *(void **)base : 0;
                count = 0;
                while (scan) {
                    candidate = M2C_FIELD(scan, void **, 8);
                    if (path_node_pos_equal((u8 *)*(void **)candidate + 14, (u8 *)current + 14)) break;
                    scan = *(void **)scan;
                    count++;
                }
                M2C_FIELD(arg0, s32 *, 92) += count;
            }
            c_list_remove((u8 *)arg0 + 24, current);
            pathfind_node_release(arg0, current);
            current = tmp;
        }
        c_list_clear((s32)arg0 + 24);
        occ_grid_manager_reset(arg0);
        M2C_FIELD(arg0, s32 *, 36) = 4;
        return;
    }
    current = M2C_FIELD(arg0, void **, 24);
    while (current) {
        following = *(void **)current;
        cost = M2C_FIELD(node, u16 *, 8) + pathfind_score_part_shape_at_pos((u8 *)node + 14, (u8 *)current + 14);
        cost = cost < 65535 ? cost : 65534;
        queue = M2C_FIELD(arg0, void **, 20);
        bucket = M2C_FIELD(current, u8 *, 14) + M2C_FIELD(current, u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
        base = (u8 *)M2C_FIELD(queue, void **, 4) + bucket * 12;
        foundentry = 0;
        found = 0;
        count = 0;
        scan = base ? *(void **)base : 0;
        while (scan) {
            candidate = M2C_FIELD(scan, void **, 8);
            if (path_node_pos_equal((u8 *)*(void **)candidate + 14, (u8 *)current + 14)) {
                foundentry = candidate;
                break;
            }
            scan = *(void **)scan;
            count++;
        }
        M2C_FIELD(arg0, s32 *, 92) += count;
        if (foundentry) found = *(void **)foundentry;
        if (found && M2C_FIELD(found, u16 *, 8) <= cost) {
            if (M2C_FIELD(current, u8 *, 12)) {
                queue = M2C_FIELD(arg0, void **, 20);
                bucket = M2C_FIELD(current, u8 *, 14) + M2C_FIELD(current, u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
                base = (u8 *)M2C_FIELD(queue, void **, 4) + bucket * 12;
                scan = base ? *(void **)base : 0;
                count = 0;
                while (scan) {
                    candidate = M2C_FIELD(scan, void **, 8);
                    if (path_node_pos_equal((u8 *)*(void **)candidate + 14, (u8 *)current + 14)) break;
                    scan = *(void **)scan;
                    count++;
                }
                M2C_FIELD(arg0, s32 *, 92) += count;
            }
            c_list_remove((u8 *)arg0 + 24, current);
            pathfind_node_release(arg0, current);
            current = following;
            continue;
        }
        candidate = occ_grid_queue_find_node(arg0, current);
        if (candidate && path_node_pos_equal((u8 *)candidate + 14, (u8 *)current + 14)) {
            if (M2C_FIELD(candidate, u16 *, 8) <= cost) {
                if (M2C_FIELD(current, u8 *, 12)) {
                queue = M2C_FIELD(arg0, void **, 20);
                bucket = M2C_FIELD(current, u8 *, 14) + M2C_FIELD(current, u8 *, 15) * M2C_FIELD(queue, u8 *, 32);
                base = (u8 *)M2C_FIELD(queue, void **, 4) + bucket * 12;
                scan = base ? *(void **)base : 0;
                count = 0;
                while (scan) {
                    candidate = M2C_FIELD(scan, void **, 8);
                    if (path_node_pos_equal((u8 *)*(void **)candidate + 14, (u8 *)current + 14)) break;
                    scan = *(void **)scan;
                    count++;
                }
                M2C_FIELD(arg0, s32 *, 92) += count;
            }
            c_list_remove((u8 *)arg0 + 24, current);
                pathfind_node_release(arg0, current);
                current = following;
                continue;
            }
        } else candidate = 0;
        estimate = pathfind_heuristic_distance((u8 *)current + 14, (u8 *)goal + 14);
        if (node) id = (u32)((u8 *)node - (u8 *)M2C_FIELD(*M2C_FIELD(&data_021552f0, void ***, 12), void **, 24)) / 20;
        else id = 65535;
        M2C_FIELD(current, u16 *, 16) = id;
        M2C_FIELD(current, u16 *, 8) = cost;
        M2C_FIELD(current, u16 *, 10) = estimate < 65535 ? estimate : 65534;
        if (candidate) {
            occ_grid_bucket_remove(arg0, candidate);
            pathfind_node_release(arg0, candidate);
        }
        current = following;
    }
    if (found && foundentry) {
        queue = M2C_FIELD(arg0, void **, 20);
        found_col = M2C_FIELD(foundentry, s32 *, 12);
        M2C_FIELD(queue, s32 *, 16) = (s32)foundentry;
        M2C_FIELD(queue, s32 *, 20) = found_col;
        occ_grid_bucket_remove(queue, foundentry);
        pathfind_node_release(arg0, foundentry);
        if (found_col == M2C_FIELD(queue, s32 *, 12)) {
            M2C_FIELD(queue, s32 *, 8) = -1;
            M2C_FIELD(queue, s32 *, 12) = -1;
        } else {
            for (i = found_col + 1; i <= M2C_FIELD(queue, s32 *, 12); i++) {
                if (((void **)M2C_FIELD(queue, void **, 0))[i]) {
                    M2C_FIELD(queue, s32 *, 8) = i;
                    break;
                }
            }
        }
        M2C_FIELD(queue, s32 *, 28)--;
    }
    occ_grid_bucket_push_node(arg0, node);
    c_list_clear((s32)arg0 + 24);
    M2C_FIELD(arg0, s32 *, 36) = 1;
}

/* Take a free path node, stamp it with a tile coordinate pair and append it to the
 * path manager's pending-node list; 0 means the free list was empty, 1 on success.
 * NOTE (same execution): no byte-identical whole-function twin is known; the acquire
 * path is the same free-list pop used by pathfind_node_acquire (main_02081DD0.c) and
 * the list append has the same c_list_push_back shape as occ_grid_bucket_push_node. */
s32 pathfind_query_enqueue(void *manager, u16 *pos) {
    void *pathfind_node_acquire(void *manager);
    void c_list_push_back(void *, M2C_UNK *);
    void *node;
    u16 tilePair;

    node = pathfind_node_acquire(manager);
    if (node == NULL)
        return 0;
    tilePair = *pos;
    M2C_FIELD(node, u16 *, PATH_NODE_POS) = tilePair;
    c_list_push_back((void *)((u8 *)manager + PATH_WORK_LIST), node);
    return 1;
}

/* Begin an occupancy-grid position query: copy the query's start node (at +44) into the
 * current-node field (PATH_QUERY_NODE at +52), then return a pointer to that node's x/y
 * tile coordinates (PATH_NODE_POS at +14), or 0 when the query has no start node.
 * NOTE (same execution): pathfind_query_next_pos continues this same walk by advancing
 * the current node to its child; both resolve a node's tile coordinates as node pointer
 * + PATH_NODE_POS. */
s32 pathfind_query_begin(void *query) {
    s32 startNode;

    M2C_FIELD(query, s32 *, PATH_QUERY_NODE) = (s32)M2C_FIELD(query, s32 *, PATH_QUERY_START_NODE);
    startNode = M2C_FIELD(query, s32 *, PATH_QUERY_START_NODE);
    if (startNode != 0) {
        return startNode + PATH_NODE_POS;
    }
    return 0;
}

/* Advances a pathfinding query along its path: the current node at +52
 * (PATH_QUERY_NODE) is replaced by its child, and a pointer to the child's x/y tile
 * coordinates is returned (0 when there is no next node).
 * NOTE (same execution): the id * PATH_NODE_STRIDE + node-array-base resolution below is
 * the same expression used in pathfind_search_step and pathfind_clear_state; only the
 * field read differs. */
s32 pathfind_query_next_pos(void *query) {
    extern void *g_occ_grid_manager;
    u16 *node;
    u16 child_id;
    s32 child_check;
    s32 child_ret;
    s32 child_store;

    node = M2C_FIELD(query, u16 **, PATH_QUERY_NODE);
    if (node != NULL) {
        child_id = node[PATH_NODE_CHILD_INDEX];
        if (child_id == PATH_NODE_NO_ID) {
            child_check = 0;
        } else {
            child_check = (child_id * PATH_NODE_STRIDE) + M2C_FIELD(*M2C_FIELD(&g_occ_grid_manager, void ***, 12), s32 *, 24);
        }
        if (child_check != 0) {
            if (child_id == PATH_NODE_NO_ID) {
                child_ret = 0;
            } else {
                child_ret = (child_id * PATH_NODE_STRIDE) + M2C_FIELD(*M2C_FIELD(&g_occ_grid_manager, void ***, 12), s32 *, 24);
            }
            if (child_id == PATH_NODE_NO_ID) {
                child_store = 0;
            } else {
                child_store = (child_id * PATH_NODE_STRIDE) + M2C_FIELD(*M2C_FIELD(&g_occ_grid_manager, void ***, 12), s32 *, 24);
            }
            M2C_FIELD(query, s32 *, PATH_QUERY_NODE) = child_store;
            return child_ret + PATH_NODE_POS;
        }
    }
    return 0;
}

/* Flag a pathfinding query as done: set its abort byte so the next
 * pathfind_search_step clears the search's scratch state and finishes it.
 * NOTE (same execution): no byte-identical twin is known. */
void path_query_mark_done(void *query) {
    M2C_FIELD(query, s8 *, PATH_QUERY_ABORT_FLAG) = 1;
}

/* Hashes a path node's tile position into an occupancy-grid bucket index:
 * y (PATH_NODE_POS_Y) times the grid/queue's cached modulus at +16, plus x,
 * truncated to u8 (256 buckets).
 * NOTE (same execution): no byte-identical twin; this bucket calculation is shared
 * by occ_grid_bucket_push_node, occ_grid_bucket_remove and occ_grid_queue_find_node. */
u8 occ_grid_bucket_index(void *grid, void *node) {
    return (u8)((M2C_FIELD(node, u8 *, PATH_NODE_POS_Y) * M2C_FIELD(grid, u8 *, OCC_QUEUE_HASH_MODULUS)) + M2C_FIELD(node, u8 *, PATH_NODE_POS));
}

/* Appends a queued path node to an occupancy-grid manager's hash-bucket chain: pick
 * the bucket from the node's tile position, append it to that bucket's list via
 * c_list_push_back, then increment the manager's queued-node count. NOTE (same
 * execution): no byte-identical twin; func_02081c04 shares this bucket lookup but
 * removes the node and decrements the count instead. */
void occ_grid_bucket_push_node(void *manager, M2C_UNK *node) {
    void c_list_push_back(void *, M2C_UNK *);
    u8 bucket = occ_grid_bucket_index(manager, node);
    void *buckets = M2C_FIELD(manager, void **, OCC_MGR_BUCKETS_PTR);
    void *bucketHead = (void *)((s8 *)buckets + bucket * OCC_GRID_BUCKET_STRIDE);

    c_list_push_back(bucketHead, node);
    M2C_FIELD(manager, s32 *, OCC_MGR_BUCKET_COUNT) = M2C_FIELD(manager, s32 *, OCC_MGR_BUCKET_COUNT) + 1;
}

s32 occ_grid_queue_pop_first(void *queue) {
    s32 bucket;
    s32 byteOffset;
    s32 nodeRef;
    s32 *buckets;
    s32 c_list_pop_front(s32);

    /* Restart the hash-bucket scan at bucket 0 and pop the front node of the first
     * non-empty bucket, caching its ref at +8; 0 means all 256 buckets were empty.
     * NOTE (same execution): occ_grid_queue_pop_next shares this bucket walk but
     * resumes at the cached index instead of restarting at zero - not byte-identical. */
    bucket = 0;
    byteOffset = 0;
    M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX) = 0;
    M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE) = 0;
    do {
        M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX) = bucket;
        buckets = M2C_FIELD(queue, s32 **, OCC_QUEUE_BUCKETS_PTR);
        nodeRef = *(s32 *)((u8 *)buckets + byteOffset);
        M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE) = nodeRef;
        if (nodeRef != 0) {
            buckets = M2C_FIELD(queue, s32 **, OCC_QUEUE_BUCKETS_PTR);
            c_list_pop_front((s32)((u8 *)buckets + bucket * OCC_GRID_BUCKET_STRIDE));
            break;
        }
        bucket++;
        byteOffset += OCC_GRID_BUCKET_STRIDE;
    } while (bucket < OCC_GRID_HASH_BUCKETS);
    return M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE);
}

s32 occ_grid_queue_pop_next(void *queue) {
    s32 bucket;
    s32 byteOffset;
    s32 nodeRef;
    s32 *buckets;
    s32 stride = OCC_GRID_BUCKET_STRIDE;
    s32 c_list_pop_front(s32);

    /* Pop the front node of the next non-empty hash bucket, resuming the scan at
     * the iterator's cached bucket index; 0 means all 256 buckets were empty.
     * NOTE (same execution): no byte-identical twin. occ_grid_queue_pop_first
     * shares the bucket walk but restarts the index at zero. */
    bucket = M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX);
    byteOffset = bucket * stride;
    buckets = M2C_FIELD(queue, s32 **, OCC_QUEUE_BUCKETS_PTR);
    nodeRef = *(s32 *)((u8 *)buckets + byteOffset);
    M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE) = nodeRef;
    if (nodeRef != 0) {
        buckets = M2C_FIELD(queue, s32 **, OCC_QUEUE_BUCKETS_PTR);
        c_list_pop_front((s32)((u8 *)buckets + M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX) * stride));
        return M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE);
    }
    bucket = M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX) + 1;
    M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX) = bucket;
    if (bucket < OCC_GRID_HASH_BUCKETS) {
        byteOffset = bucket * stride;
        do {
            M2C_FIELD(queue, s32 *, OCC_QUEUE_NEXT_INDEX) = bucket;
            buckets = M2C_FIELD(queue, s32 **, OCC_QUEUE_BUCKETS_PTR);
            nodeRef = *(s32 *)((u8 *)buckets + byteOffset);
            M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE) = nodeRef;
            if (nodeRef != 0) {
                buckets = M2C_FIELD(queue, s32 **, OCC_QUEUE_BUCKETS_PTR);
                c_list_pop_front((s32)((u8 *)buckets + bucket * OCC_GRID_BUCKET_STRIDE));
                break;
            }
            bucket++;
            byteOffset += OCC_GRID_BUCKET_STRIDE;
        } while (bucket < OCC_GRID_HASH_BUCKETS);
    }
    return M2C_FIELD(queue, s32 *, OCC_QUEUE_POPPED_VALUE);
}

void occ_grid_bucket_remove(void *manager, void *node) {
    void c_list_remove(void *, void *);
    u8 bucket = occ_grid_bucket_index(manager, node);
    void *buckets = M2C_FIELD(manager, void **, OCC_MGR_BUCKETS_PTR);
    void *chain = (void *)((s8 *)buckets + bucket * OCC_GRID_BUCKET_STRIDE);
    /* Unlink a queued path node from its hashed bucket chain and keep the
     * manager's queued-node count in sync. NOTE (same execution): func_02081ad8
     * is the insert mirror (c_list_push_back with +1); no byte-identical twin. */
    c_list_remove(chain, node);
    M2C_FIELD(manager, s32 *, OCC_MGR_BUCKET_COUNT) = M2C_FIELD(manager, s32 *, OCC_MGR_BUCKET_COUNT) - 1;
}

/* Returns the queued path node at the same board position as queryNode, or NULL.
 * The queue's 256 hash buckets are 12-byte chains: the bucket is chosen by
 * occ_grid_bucket_index and each chain is scanned with path_node_pos_equal.
 * Same bucket-chain walk as the scans in pathfind_search_step (not byte-identical). */
void *occ_grid_queue_find_node(void *queue, void *queryNode) {
    u8 bucket = occ_grid_bucket_index(queue, queryNode);
    void *buckets = M2C_FIELD(queue, void **, OCC_QUEUE_BUCKETS_PTR);
    void *node = *(void **)((u8 *)buckets + bucket * OCC_GRID_BUCKET_STRIDE);

    while (node != NULL) {
        void *next = *(void **)node;
        if (path_node_pos_equal((u16 *)((u8 *)node + PATH_NODE_POS), (u16 *)((u8 *)queryNode + PATH_NODE_POS)) != 0) {
            return node;
        }
        node = next;
    }
    return NULL;
}

/* Drain the occupancy-grid manager's 256 hash buckets and reset the queued-node
 * count; resets call this after clearing the bucket queue itself.
 * NOTE (same execution): the 256 x 12-byte bucket drain mirrors the inline pass in
 * occ_grid_manager_reset and occ_grid_manager_destroy, and c_list_clear is the
 * same front-pop drain those passes use on their own bucket chains. */
void occ_grid_manager_clear_buckets(void *manager) {
    M2C_UNK c_list_clear(s32);
    s32 bucket;
    s32 offset;

    bucket = 0;
    offset = 0;
    do {
        c_list_clear(M2C_FIELD(manager, s32 *, OCC_MGR_BUCKETS_PTR) + offset);
        bucket += 1;
        offset += OCC_GRID_BUCKET_STRIDE;
    } while (bucket < OCC_GRID_HASH_BUCKETS);
    M2C_FIELD(manager, s32 *, OCC_MGR_BUCKET_COUNT) = 0;
}

/* Return an occupancy-grid manager's column heads and hash-bucket nodes to their
 * pools, clear the queue state and rebuild the arena free list so the grid can be
 * reused. Same execution as occ_grid_manager_destroy and pathfind_clear_state:
 * the 800-column/256-bucket return-to-pool pass is shared verbatim. */
void occ_grid_manager_reset(void *manager) {
    M2C_UNK c_list_clear(s32);
    M2C_UNK node_pool_release_item(s32, s32);
    s32 c_list_pop_front(s32);
    void occ_grid_manager_clear_buckets(void *);
    M2C_UNK free_list_release(void);
    s32 free_list_init(s32, s32, s32, s32, s32);
    extern void *g_occ_grid_manager;
    s32 col;
    s32 *queue;
    s32 zero;
    s32 node;
    s32 next;
    s32 bucket;
    s32 offset;
    s32 popped;
    s32 *entry;

    c_list_clear((s32)manager + 24);
    queue = (s32 *)*(s32 *)((u8 *)manager + 20);
    zero = 0;
    for (col = 0; col < OCC_GRID_COLUMNS; col++) {
        node = ((s32 *)queue[0])[col];
        while (node) {
            next = *(s32 *)(node + 4);
            node_pool_release_item(node, *(s32 *)((u8 *)&g_occ_grid_manager + 4));
            node = next;
        }
        ((s32 *)queue[0])[col] = zero;
    }
    queue[3] = -1;
    queue[2] = -1;
    queue[7] = 0;
    queue[5] = -1;
    for (bucket = 0, offset = 0; bucket < OCC_GRID_HASH_BUCKETS; bucket++, offset += OCC_GRID_BUCKET_STRIDE) {
        entry = (s32 *)(queue[1] + offset);
        while (*entry) {
            popped = c_list_pop_front((s32)entry);
            if (popped)
                node_pool_release_item(popped, *(s32 *)((u8 *)&g_occ_grid_manager + 8));
        }
    }
    occ_grid_manager_clear_buckets(manager);
    *(s32 *)((u8 *)manager + 80) = 0;
    *(s32 *)((u8 *)manager + 84) = 0;
    if (*(s32 *)((u8 *)manager + 68))
        free_list_release();
    *(s32 *)((u8 *)manager + 68) = free_list_init(*(s32 *)((u8 *)manager + 56), *(s32 *)((u8 *)manager + 60), *(s32 *)((u8 *)manager + 64), 4, 0);
}
