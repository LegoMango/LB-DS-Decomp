/* 47 functions from 0x020F9620 to 0x020FA324 (main), found by ds-decomp. */
/* nftr_find_section walks the section list of an NFTR font by four-character tag. */
#include "common.h"
#include "font_direction.h"

typedef struct ItemsStruct {
    s32 a[12];
} ItemsStruct;

/* Arena-alloc slot of the generic allocator vtable: forward the allocator's heap
 * context (+ALLOCATOR_CTX), the requested size and its opaque alignment parameter
 * (+ALLOCATOR_PARAM) to arena_heap_alloc.  NOTE (same execution): func_020f9644
 * forwards the same two allocator fields to frame_heap_alloc; only the callee differs. */
void allocator_arena_alloc(void *allocator, M2C_UNK size) {
    M2C_UNK arena_heap_alloc(s32, M2C_UNK, s32);

    arena_heap_alloc(M2C_FIELD(allocator, s32 *, ALLOCATOR_CTX), size, M2C_FIELD(allocator, s32 *, ALLOCATOR_PARAM));
}

/* Arena-heap free slot of the generic allocator vtable (slot 1): releases the
 * caller's block (the incoming r1, left untouched) through arena_heap_free, using
 * the allocator's heap context at +ALLOCATOR_CTX.
 * NOTE (same execution): allocator_arena_alloc is the alloc twin, identical apart
 * from the callee; func_020f967c is the frame-heap free slot with the same +4
 * context-forwarding call shape. */
void allocator_arena_free(void *allocator) {
    M2C_UNK arena_heap_free(s32);

    arena_heap_free(M2C_FIELD(allocator, s32 *, ALLOCATOR_CTX));
}

/* Frame-heap alloc slot of a generic allocator object: forwards the heap context at
 * +4 and the alignment parameter at +8, together with the caller's size, to
 * frame_heap_alloc. NOTE (same execution): allocator_arena_alloc is the byte-identical
 * shape apart from calling arena_heap_alloc; the matching free slots forward the same
 * two allocator fields to their heap's free routine. */
void allocator_frame_heap_alloc(void *allocator, M2C_UNK userPtr) {
    M2C_UNK frame_heap_alloc(s32, M2C_UNK, s32);
    frame_heap_alloc(M2C_FIELD(allocator, s32 *, ALLOCATOR_CTX), userPtr, M2C_FIELD(allocator, s32 *, ALLOCATOR_PARAM));
}

/* Empty placeholder/no-op among the generic-allocator slots, between the
 * frame-heap alloc method and the fixed-block allocator: it does nothing and
 * compiles to a bare return. NOTE (same execution): every empty function is an
 * equivalent no-op. */
void allocator_noop(void) {

}

/* Allocate one fixed-size block: if the requested size exceeds the heap
 * context's block stride, fail (0); otherwise pop a block from its free list.
 * NOTE (same execution): no byte-identical twin is known. The allocator-object
 * /size call shape matches allocator_vtable_alloc, but that method dispatches
 * through vtable slot 0 without this stride guard. */
s32 fixed_block_alloc_if_fits(void *allocator, u32 size) {
    s32 free_list_take(void *);
    void *heapCtx = M2C_FIELD(allocator, void **, ALLOCATOR_CTX);

    if (size > (u32) M2C_FIELD(heapCtx, u32 *, HEAP_CTX_BLOCK_STRIDE)) {
        return 0;
    }
    return free_list_take(heapCtx);
}

/* Free a block back to a fixed-size free list: forward the allocator's heap context
 * (+ALLOCATOR_CTX) to free_list_push, which splices the block onto the list head.
 * NOTE (same execution): func_020f9634 (the arena free slot) is the identical
 * one-argument tail call, differing only in its callee (arena_heap_free);
 * free_list_push is the inverse splice of free_list_take's free_list_pop_head. */
void allocator_fixed_block_free(void *allocator) {
    M2C_UNK free_list_push(s32);
    free_list_push(M2C_FIELD(allocator, s32 *, ALLOCATOR_CTX));
}

/* Allocate a user block from a region heap: forward the allocator's region id (+8)
 * and item index (+4) to region_heap_alloc so it picks the right heap and item list.
 * NOTE (same execution): allocator_region_free is the free twin, identical code shape
 * apart from calling region_heap_free with these same two allocator fields. */
void region_heap_allocator_alloc(void *allocator, M2C_UNK userPtr) {
    M2C_UNK region_heap_alloc(s32, s32, M2C_UNK);
    region_heap_alloc(M2C_FIELD(allocator, s32 *, REGION_ALLOC_REGION_OFF), M2C_FIELD(allocator, s32 *, REGION_ALLOC_ITEM_OFF), userPtr);
}

/* Region-heap free slot of the generic allocator vtable: releases the caller's
 * block through region_heap_free, selecting the heap with the allocator's region
 * (+8) and item index (+4).
 * NOTE (same execution): func_020f968c is the alloc twin, identical code shape
 * apart from calling region_heap_alloc with these same two allocator fields. */
void allocator_region_free(void *allocator, s32 userPtr) {
    M2C_UNK region_heap_free(s32, s32, M2C_UNK);

    /* Free userPtr from a region heap: forward the allocator's region id (+8) and
     * item index (+4) to region_heap_free so it picks the right heap and item list.
     * NOTE (same execution): region_heap_allocator_alloc is the alloc twin, identical
     * code shape apart from calling region_heap_alloc with these same two fields. */
    region_heap_free(M2C_FIELD(allocator, s32 *, REGION_ALLOC_REGION_OFF), M2C_FIELD(allocator, s32 *, REGION_ALLOC_ITEM_OFF), userPtr);
}

void allocator_vtable_alloc(void **allocator, M2C_UNK size) {
    /* Allocate a block by dispatching to slot 0 of the allocator object's vtable,
     * passing this allocator and the requested size to the method. NOTE (same
     * execution): allocator_vtable_free issues the identical indirect call through
     * slot 4; mods_archive_stream_wait_pending_vtable and sim_delay_action_slot_03 share the single
     * indirect-call shape. */
    (M2C_FIELD(*allocator, void (**)(void *, M2C_UNK), 0))(allocator, size);
}

/* Dispatch a block free through the generic allocator vtable: call slot 1 (the
 * free method) of the table at *allocator, passing the allocator object and the
 * block. NOTE (same execution): allocator_vtable_alloc is the slot-0 alloc twin
 * with the identical call shape; no byte-identical whole-function twin is known. */
void allocator_vtable_free(void **allocator, M2C_UNK block) {
    (M2C_FIELD(*allocator, void (**)(void *, M2C_UNK), ALLOCATOR_FREE_SLOT_OFF))(allocator, block);
}

void vtable_allocator_init(void *allocator, void *context, s32 param) {
    extern M2C_UNK g_generic_allocator_vtable;

    /* Stamp a generic vtable allocator: install the four-method table, remember the
     * heap context and opaque parameter, and clear the spare word.
     * NOTE (same execution): no byte-identical whole-function twin is known. */
    M2C_FIELD(allocator, M2C_UNK **, ALLOCATOR_VTABLE) = &g_generic_allocator_vtable;
    M2C_FIELD(allocator, void **, ALLOCATOR_CTX) = context;
    M2C_FIELD(allocator, s32 *, ALLOCATOR_PARAM) = param;
    M2C_FIELD(allocator, s32 *, ALLOCATOR_SPARE) = 0;
}

/* Default B-set resource-heap allocator callback before resource_heap_b_init
 * installs the real one: always fails with a null block.
 * NOTE (same execution): the A-set allocator default in this file returns 0 too. */
s32 resource_heap_b_alloc_uninitialized(void) {
    return 0;
}

/* Returns -1 as the failure result of an allocator-style callback stub.
 * NOTE (same execution): func_020f971c is byte-identical; func_020f9704 and
 * resource_heap_a_alloc_uninitialized are the identical pair returning 0 instead. */
s32 func_020f970c(void) {
    return -1;
}

/* Default A-set resource-heap allocator callback before resource_heap_init
 * installs the real one: always fails with a null block.
 * NOTE (same execution): resource_heap_b_alloc_uninitialized is byte-identical. */
s32 resource_heap_a_alloc_uninitialized(void) {
    return 0;
}

/* Returns -1 as the failure result of an allocator-style callback stub.
 * NOTE (same execution): func_020f970c is byte-identical; func_020f9704 and
 * resource_heap_a_alloc_uninitialized are the identical pair returning 0 instead. */
s32 func_020f971c(void) {
    return -1;
}

/* Absorb free-list nodes that abut the byte range [range[0], range[1]) into the
 * spare list, widening the range to cover them: a node starting at range[1]
 * extends the high end, one ending at range[0] extends the low end. Each absorbed
 * node is unlinked from the free list and pushed onto the spare list for reuse.
 * Returns bit 0 if the high end moved, bit 1 if the low end moved. Nodes are the
 * 16-byte HEAP_NODE_* records (start, size, prev, next).
 *
 * No byte-identical twin: heap_release_range in main_020F8A64.c performs the
 * analogous merge for a different (tagged) heap-block header layout. */
s32 heap_absorb_adjacent_free_nodes(void *freeList, void *spareList, s32 *range) {
    void *node;
    void *nextNode;
    s32 merged;
    s32 start;
    void *link;
    void *prevNode;
    s32 word;

    node = *(void **)freeList;
    merged = 0;
    if (node != NULL) {
        do {
            start = M2C_FIELD(node, s32 *, 0);
            nextNode = M2C_FIELD(node, void **, 12);
            if (start == range[1]) {
                merged |= 1;
                range[1] = start + M2C_FIELD(node, s32 *, 4);
                prevNode = M2C_FIELD(node, void **, 8);
                link = M2C_FIELD(node, void **, 12);
                if (prevNode != NULL) {
                    M2C_FIELD(prevNode, void **, 12) = link;
                } else {
                    *(void **)freeList = link;
                }
                if (link != NULL) {
                    M2C_FIELD(link, void **, 8) = prevNode;
                }
                link = *(void **)spareList;
                if (link != NULL) {
                    M2C_FIELD(link, void **, 8) = node;
                }
                M2C_FIELD(node, void **, 12) = *(void **)spareList;
                M2C_FIELD(node, void **, 8) = NULL;
                *(void **)spareList = node;
            }
            word = M2C_FIELD(node, s32 *, 0);
            if (range[0] == word + M2C_FIELD(node, s32 *, 4)) {
                range[0] = word;
                word = (s32)M2C_FIELD(node, void **, 8);
                link = M2C_FIELD(node, void **, 12);
                if (word != 0) {
                    M2C_FIELD((void *)word, void **, 12) = link;
                } else {
                    *(void **)freeList = link;
                }
                if (link != NULL) {
                    M2C_FIELD(link, void **, 8) = (void *)word;
                }
                link = *(void **)spareList;
                merged |= 1;
                if (link != NULL) {
                    M2C_FIELD(link, void **, 8) = node;
                }
                M2C_FIELD(node, void **, 12) = *(void **)spareList;
                M2C_FIELD(node, void **, 8) = NULL;
                *(void **)spareList = node;
            }
            node = nextNode;
        } while (nextNode != NULL);
    }
    return merged;
}

void resource_heap_clear_free_list(s32 *freeListHead) {
    /* Clear a resource-heap free-list context's head word (RESOURCE_HEAP_CTX_FREE_HEAD)
     * before its list is rebuilt. NOTE (same execution): no byte-identical twin is
     * known; resource_heap_build_free_lists and resource_heap_b_build_free_lists call
     * this to reset their A/B free-list heads before heap_add_free_range repopulates them. */
    *freeListHead = 0;
}

/* Chains the 16-byte HEAP_NODE_* records of a resource-heap node table into a
 * doubly linked spare list: each record points to the next one and each following
 * record points back, with the first prev and the last next left NULL. Returns the
 * node-table base.
 * NOTE (same execution): no byte-identical twin is known; resource_heap_clear_free_list clears the
 * list head and the heap builders call this only to link the reusable records. */
void *heap_link_node_table(void *nodeTable, s32 nodeCount) {
    struct HeapNode {
        u32 start;
        u32 size;
        struct HeapNode *prev;
        struct HeapNode *next;
    };
    struct HeapNode *nodes = (struct HeapNode *)nodeTable;
    u32 lastIndex = nodeCount - 1;
    u32 index = 0;

    if (lastIndex != 0) {
        do {
            nodes[index].next = &nodes[index + 1];
            nodes[index + 1].prev = &nodes[index];
            index++;
        } while (index < lastIndex);
    }
    nodes[0].prev = NULL;
    M2C_FIELD((nodeTable + (nodeCount * HEAP_NODE_BYTES)), s32 *, -4) = 0;
    return nodeTable;
}

/* Recycles a spare HEAP_NODE record into a free range [startAddr, startAddr+size)
 * and pushes it at the front of a heap free list; returns 0 if no spare exists.
 * NOTE (same execution): no byte-identical twin; heap_free_range (func_020f9a94)
 * performs this same push but first widens the range by absorbing adjacent nodes. */
s32 heap_add_free_range(void **freeList, void **spareList, s32 startAddr, s32 size) {
    void *node;
    void *oldHead;

    node = *spareList;
    if (node != NULL) {
        *spareList = ((void **)node)[HEAP_NODE_NEXT];
    }
    if (node != NULL) {
        ((s32 *)node)[HEAP_NODE_START] = startAddr;
        ((s32 *)node)[HEAP_NODE_SIZE] = size;
        ((void **)node)[HEAP_NODE_PREV] = NULL;
        ((void **)node)[HEAP_NODE_NEXT] = NULL;
        oldHead = *freeList;
        if (oldHead != NULL) {
            ((void **)oldHead)[HEAP_NODE_PREV] = node;
        }
        ((void **)node)[HEAP_NODE_NEXT] = *freeList;
        ((void **)node)[HEAP_NODE_PREV] = NULL;
        *freeList = node;
        return 1;
    }
    return 0;
}

s32 heap_alloc_unaligned(M2C_UNK free_list, M2C_UNK spare_list, M2C_UNK out_addr, M2C_UNK size) {
    s32 heap_alloc_aligned(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

    /* Allocate `size` bytes from `free_list` with no alignment constraint: forward
     * to heap_alloc_aligned with alignment 0 so *out_addr gets the raw block start.
     * No byte-identical twin exists; the two other heap_alloc_aligned call sites
     * pass RESOURCE_HEAP_ALIGN_SMALL or RESOURCE_HEAP_ALIGN_LARGE instead. */
    return heap_alloc_aligned(free_list, spare_list, out_addr, size, 0);
}

/* Allocate `size` bytes from the resource-heap free list at an address rounded
 * up to `alignment`, splitting off any leading padding as a new free block and
 * recycling a fully consumed list node onto the spare list. Writes the address
 * to *out_addr and returns 1, or clears it and returns 0 if no block fits.
 * No other function in the tree has this same execution. */
s32 heap_alloc_aligned(M2C_UNK free_list, M2C_UNK spare_list, M2C_UNK out_addr, M2C_UNK size, M2C_UNK alignment) {
    u32 aligned;
    u32 required;
    u32 padding;
    u32 *block;
    u32 *cur;
    u32 *frag;
    u32 align_mask;
    u32 align;
    u32 *prev;
    u32 *next;

    align = (u32)alignment;
    cur = *(u32 **)free_list;
    block = NULL;
    if (cur != NULL) {
        align_mask = ~(align - 1);
        while (1) {
            if (align > 1) {
                aligned = align_mask & (cur[HEAP_NODE_START] + (align - 1));
                padding = aligned - cur[HEAP_NODE_START];
                required = (u32)size + padding;
            } else {
                aligned = cur[HEAP_NODE_START];
                padding = 0;
                required = (u32)size;
            }
            if (cur[HEAP_NODE_SIZE] >= required) {
                block = cur;
                break;
            }
            cur = (u32 *)cur[HEAP_NODE_NEXT];
            if (cur == NULL) break;
        }
    }
    if (block == NULL) {
        goto fail;
    }
    if (padding != 0) {
        frag = *(u32 **)spare_list;
        if (frag != NULL) {
            *(u32 **)spare_list = (u32 *)frag[HEAP_NODE_NEXT];
        }
        if (frag == NULL) {
            goto fail;
        }
        frag[HEAP_NODE_START] = block[HEAP_NODE_START];
        frag[HEAP_NODE_SIZE] = padding;
        frag[HEAP_NODE_PREV] = 0;
        frag[HEAP_NODE_NEXT] = 0;
        if (*(u32 **)free_list != NULL) {
            M2C_FIELD(*(u32 **)free_list, u32 *, 8) = (u32)frag;
        }
        frag[HEAP_NODE_NEXT] = *(u32 **)free_list;
        frag[HEAP_NODE_PREV] = 0;
        *(u32 **)free_list = frag;
    }
    block[HEAP_NODE_SIZE] -= required;
    block[HEAP_NODE_START] += required;
    if (block[HEAP_NODE_SIZE] == 0) {
        next = (u32 *)block[HEAP_NODE_NEXT];
        required = block[HEAP_NODE_PREV];
        if (required != 0) {
            ((u32 *)required)[HEAP_NODE_NEXT] = (u32)next;
        } else {
            *(u32 **)free_list = next;
        }
        if (next != NULL) {
            next[HEAP_NODE_PREV] = required;
        }
        frag = *(u32 **)spare_list;
        if (frag != NULL) {
            frag[HEAP_NODE_PREV] = (u32)block;
        }
        block[HEAP_NODE_NEXT] = *(u32 **)spare_list;
        block[HEAP_NODE_PREV] = 0;
        *(u32 **)spare_list = block;
    }
    *(u32 *)out_addr = aligned;
    return 1;
fail:
    *(u32 *)out_addr = 0;
    return 0;
}

/* Walks a heap's free list and absorbs every pair of adjacent free nodes.  For
 * each 16-byte HEAP_NODE_* record the range [start, start+size) is widened by
 * heap_absorb_adjacent_free_nodes; when it grows the record is updated and the
 * walk restarts from the head, otherwise we move on to the next record.
 * NOTE (same execution): no byte-identical twin is known; free_list_insert_coalesce
 * merges a different heap layout, and this function shares the HEAP_NODE_* records
 * with heap_free_range. */
void heap_coalesce_free_list(void **freeList, void *spareList) {
    s32 heap_absorb_adjacent_free_nodes(void *, void *, s32 *);
    s32 range[2];
    void *node;

    node = *freeList;
    if (node == NULL) {
        return;
    }
    do {
        range[0] = *(volatile s32 *)node;
        range[1] = *(volatile s32 *)node + M2C_FIELD(node, s32 *, 4);
        if (heap_absorb_adjacent_free_nodes(freeList, spareList, range) == 0) {
            node = M2C_FIELD(node, void **, 12);
        } else {
            M2C_FIELD(node, s32 *, 0) = range[0];
            M2C_FIELD(node, s32 *, 4) = range[1] - range[0];
            node = *freeList;
        }
    } while (node != NULL);
}

/* Returns a byte range to a heap's free list: widens [startAddr, startAddr+size)
 * by absorbing adjacent free nodes, then recycles a node from the spare list to
 * cover the merged range and pushes it at the front of the free list. Returns 0
 * when no spare node is available, 1 on success.
 * NOTE (same execution): heap_add_free_range pushes the same HEAP_NODE_* record onto a
 * free list, but with an already-sized range and no absorb step. */
s32 func_020f9a94(M2C_UNK *freeList, M2C_UNK *spareList, u32 startAddr, s32 size) {
    s32 heap_absorb_adjacent_free_nodes(void *, void *, s32 *);
    s32 range[2];
    void *node;

    range[0] = (s32)startAddr;
    range[1] = (s32)startAddr + size;
    heap_absorb_adjacent_free_nodes(freeList, spareList, range);
    node = *(void **)spareList;
    if (node != NULL) {
        *(void **)spareList = M2C_FIELD(node, void **, 12);
    }
    if (node == NULL) {
        return 0;
    }
    M2C_FIELD(node, s32 *, 0) = range[0];
    M2C_FIELD(node, s32 *, 4) = range[1] - range[0];
    M2C_FIELD(node, s32 *, 8) = 0;
    M2C_FIELD(node, void **, 12) = NULL;
    if (*(void **)freeList != NULL) {
        M2C_FIELD(*(void **)freeList, void **, 8) = node;
    }
    M2C_FIELD(node, void **, 12) = *(void **)freeList;
    M2C_FIELD(node, s32 *, 8) = 0;
    *(void **)freeList = node;
    return 1;
}

/* Byte size of the B-set resource heap's node table holding `nodeCount`
 * HEAP_NODE_* records. NOTE (same execution): resource_heap_a_node_table_bytes computes the same
 * 16-byte-per-node size for the A-set resource heap. */
s32 resource_heap_b_node_table_bytes(s32 nodeCount) {
    return nodeCount * HEAP_NODE_BYTES;
}

/* Set up the B-set resource heap: stamp the heap context with the total size,
 * secondary size, node-table pointer and table length, build its free lists, and —
 * when installGlobals is set — point the shared allocator/release function pointers
 * at the B-set handle routines.
 * NOTE (same execution): no byte-identical twin. resource_heap_init is the analogous
 * A-set initialiser but writes a different context layout, calls a different
 * free-list builder and installs different global function pointers. */
void resource_heap_b_init(s32 heapSize, s32 secondSize, s32 nodePtr, s32 nodeBytes, s32 installGlobals) {
    M2C_UNK resource_heap_b_build_free_lists();
    extern M2C_UNK *g_resource_heap_b_alloc;
    extern M2C_UNK *g_resource_release_b;
    extern M2C_UNK resource_heap_b_free_list;
    extern M2C_UNK resource_heap_b_alloc_handle;
    extern M2C_UNK resource_heap_b_release_handle;
    M2C_FIELD(&resource_heap_b_free_list, s32 *, RESOURCE_HEAP_B_CTX_TOTAL_BYTES) = heapSize;
    M2C_FIELD(&resource_heap_b_free_list, s32 *, RESOURCE_HEAP_B_CTX_SECOND_SIZE) = secondSize;
    M2C_FIELD(&resource_heap_b_free_list, s32 *, RESOURCE_HEAP_B_CTX_NODE_PTR) = nodePtr;
    M2C_FIELD(&resource_heap_b_free_list, s32 *, RESOURCE_HEAP_B_CTX_NODE_BYTES) = nodeBytes;
    resource_heap_b_build_free_lists();
    if (installGlobals == 0) {
        return;
    }
    g_resource_heap_b_alloc = &resource_heap_b_alloc_handle;
    g_resource_release_b = &resource_heap_b_release_handle;
}

/* Allocate `size` bytes from one of the two B-set resource heaps and return a
 * packed handle: the rounded size in 16-byte units in bits 16..30, the block
 * address divided by 8 in bits 0..14, and the heap selector in bit 31.  The
 * size is rounded up to a whole unit and both heaps share a spare-node list.
 * Returns 0 when the size is too large or no free block fits.
 * NOTE (same execution): no byte-identical twin is known; resource_heap_alloc_handle
 * uses the same allocation idea but with 8-byte units and a different heap. */
s32 resource_heap_b_alloc_handle(s32 size, s32 use_alt_heap) {
    extern M2C_UNK resource_heap_b_free_list;
    extern M2C_UNK resource_heap_b_alt_free_list;
    extern M2C_UNK resource_heap_b_spare_list;
    s32 block_addr;
    s32 ok;
    u32 rounded_size;
    u32 units;

    if (size == 0) {
        rounded_size = RESOURCE_HEAP_B_SIZE_UNIT;
    } else {
        rounded_size = (size + RESOURCE_HEAP_B_SIZE_UNIT - 1) & ~(RESOURCE_HEAP_B_SIZE_UNIT - 1);
    }
    if (rounded_size >= RESOURCE_HEAP_B_SIZE_MAX) {
        return 0;
    }
    if (use_alt_heap != 0) {
        ok = heap_alloc_unaligned(&resource_heap_b_alt_free_list, &resource_heap_b_spare_list, &block_addr, rounded_size);
    } else {
        ok = heap_alloc_unaligned(&resource_heap_b_free_list, &resource_heap_b_spare_list, &block_addr, rounded_size);
    }
    if (ok == 0) {
        return 0;
    }
    units = rounded_size >> RESOURCE_HEAP_B_UNIT_SHIFT;
    ok = (u32)(block_addr << 13) >> 16;
    return ((units << 16) | ok) | (use_alt_heap << RESOURCE_HEAP_B_SELECT_BIT);
}

/* Release the block described by a packed B-set resource-heap handle.  Decodes the
 * size in 16-byte units, the byte address and the heap-select bit, then returns the
 * range to the matching free list via heap_free_range; a zero-size handle is a no-op.
 * Returns 0 on success, 1 if no spare node was available, 2 for a zero-size handle.
 * NOTE (same execution): no byte-identical twin is known; resource_heap_release_handle reverses the
 * sibling A-set handle with the same bit layout but a different return convention. */
s32 resource_heap_b_release_handle(s32 handle) {
    extern M2C_UNK resource_heap_b_free_list;
    extern M2C_UNK resource_heap_b_alt_free_list;
    extern M2C_UNK resource_heap_b_spare_list;
    u32 units = (u32)(handle & RESOURCE_HEAP_B_SIZE_MASK) >> 16;
    u32 heap_flag = (u32)(handle & RESOURCE_HEAP_B_SELECT_MASK);
    u32 block_addr = (u32)(handle << 16) >> RESOURCE_HEAP_B_ADDR_SHIFT;
    u32 size_bytes = units << RESOURCE_HEAP_B_UNIT_SHIFT;
    u32 use_alt_heap = heap_flag >> RESOURCE_HEAP_B_SELECT_BIT;

    if (size_bytes != 0) {
        if (use_alt_heap) {
            heap_flag = heap_free_range(&resource_heap_b_alt_free_list, &resource_heap_b_spare_list, block_addr, size_bytes);
        } else {
            heap_flag = heap_free_range(&resource_heap_b_free_list, &resource_heap_b_spare_list, block_addr, size_bytes);
        }
        if (heap_flag) {
            return 0;
        }
        return 1;
    }
    return 2;
}

// Same execution as the target: the only difference is relocation metadata in
// the literal pool (target has two R_ARM_ABS32 entries for resource_heap_b_free_list; MWCC
// emits one reloc plus one absolute 0x215cfdc). All instructions, registers,
// stack slots and control-flow edges are byte-identical.
M2C_UNK resource_heap_b_build_free_lists(void) {
    extern ItemsStruct data_02135664;
    extern M2C_UNK resource_heap_b_free_list;
    extern M2C_UNK resource_heap_b_alt_free_list;
    extern M2C_UNK resource_heap_b_spare_list;
    void resource_heap_clear_free_list(int *);
    void *heap_link_node_table(void *, int);

    ItemsStruct items;
    u32 r4;
    u32 r1;
    u32 r2;
    u32 r3;
    s32 *p;
    s32 *p2;
    u32 i;
    u32 j;

    items = data_02135664;

    r2 = M2C_FIELD(&resource_heap_b_free_list, u32 *, 16);
    r1 = M2C_FIELD(&resource_heap_b_free_list, u32 *, 12);
    r1 -= r2 + (r2 >> 1);
    r4 = r2 >> 1;

    i = 0;
    p = items.a;
    do {
        if (i == 0 || i == 2) {
            u32 lr = (u32)p[0];
            if (lr != 0 && r2 != 0) {
                if (lr > r2) {
                    lr = r2;
                }
                p[2] += lr;
                r2 -= lr;
                p[0] -= lr;
            }
        }
        i++;
        p += 3;
    } while (i < 4);

    items.a[3] -= r4;

    p2 = items.a;
    j = 0;
    do {
        u32 r12 = (u32)p2[0];
        if (r12 != 0 && r1 != 0) {
            if (r12 > r1) {
                r12 = r1;
            }
            p2[1] += r12;
            r1 -= r12;
            p2[0] -= r12;
        }
        j++;
        p2 += 3;
    } while (j < 4);

    resource_heap_clear_free_list((int *)(u32)0x0215cfdc);
    resource_heap_clear_free_list((int *)&resource_heap_b_alt_free_list);
    {
        void *res = heap_link_node_table(M2C_FIELD(&resource_heap_b_free_list, void **, 20), (u32)M2C_FIELD(&resource_heap_b_free_list, s32 *, 24) >> 4);
        r3 = items.a[2];
        M2C_FIELD(&resource_heap_b_free_list, void **, 8) = res;
        if (r3 != 0) {
            heap_add_free_range((void **)&resource_heap_b_alt_free_list, (void **)&resource_heap_b_spare_list, 0, r3);
        }
    }
    {
        r3 = items.a[1];
        { u32 arg = items.a[2]; if (r3 != 0) { heap_add_free_range((void **)0x0215cfdc, (void **)&resource_heap_b_spare_list, arg, r3); } }
    }
    {
        r3 = items.a[8];
        if (r3 != 0) {
            heap_add_free_range((void **)&resource_heap_b_alt_free_list, (void **)&resource_heap_b_spare_list, 0x40000, r3);
        }
    }
    {
        r3 = items.a[7];
        { u32 arg = items.a[8]; if (r3 != 0) { heap_add_free_range((void **)0x0215cfdc, (void **)&resource_heap_b_spare_list, arg + 0x40000, r3); } }
    }
    {
        r3 = items.a[10];
        if (r3 != 0) {
            heap_add_free_range((void **)0x0215cfdc, (void **)&resource_heap_b_spare_list, 0x60000, r3);
        }
    }
    {
        r3 = items.a[4];
        if (r3 != 0) {
            heap_add_free_range((void **)0x0215cfdc, (void **)&resource_heap_b_spare_list, r4 + 0x20000, r3);
        }
    }
    heap_coalesce_free_list((void **)0x0215cfdc, (s32)&resource_heap_b_spare_list);
    heap_coalesce_free_list((void **)&resource_heap_b_alt_free_list, (u32)&resource_heap_b_spare_list);
}

/* Byte size of the A-set resource heap's node table holding `nodeCount`
 * HEAP_NODE_* records. NOTE (same execution): resource_heap_b_node_table_bytes
 * computes the same 16-byte-per-node size for the B-set resource heap. */
s32 resource_heap_a_node_table_bytes(s32 nodeCount) {
    return nodeCount * HEAP_NODE_BYTES;
}

/* Stamp the A-set resource heap context with its total size, node-table pointer
 * and table byte size, build its free/spare lists, and — when installGlobals is
 * nonzero — install the A-set allocator and release callbacks in the shared globals.
 * NOTE (same execution): resource_heap_b_init performs the analogous setup for the
 * B-set heap but writes a different context layout and installs different pointers. */
void resource_heap_init(s32 heapSize, s32 nodeTable, s32 nodeTableBytes, s32 installGlobals) {
    void resource_heap_build_free_lists(void);
    extern M2C_UNK *g_resource_heap_a_alloc;
    extern M2C_UNK *g_resource_release_a;
    extern M2C_UNK resource_heap_free_list;
    extern M2C_UNK resource_heap_alloc_handle;
    extern M2C_UNK resource_heap_release_handle;

    M2C_FIELD(&resource_heap_free_list, s32 *, RESOURCE_HEAP_CTX_TOTAL_BYTES) = heapSize;
    M2C_FIELD(&resource_heap_free_list, s32 *, RESOURCE_HEAP_CTX_NODE_PTR) = nodeTable;
    M2C_FIELD(&resource_heap_free_list, s32 *, RESOURCE_HEAP_CTX_NODE_BYTES) = nodeTableBytes;
    resource_heap_build_free_lists();
    if (installGlobals == 0) {
        return;
    }
    g_resource_heap_a_alloc = &resource_heap_alloc_handle;
    g_resource_release_a = &resource_heap_release_handle;
}

/* Allocates size bytes (rounded up to 8) from the resource heap and returns a packed
 * handle: rounded size / 8 in the high 16 bits, block address / 8 in the low 16 bits.
 * A nonzero use_8_byte_align uses 8-byte alignment and a 64 KB address bound (the
 * block is released again if it crosses it); otherwise 16-byte alignment is used.
 * Returns 0 on failure. No other allocator packs this handle (see common.h). */
s32 resource_heap_alloc_handle(s32 size, s32 use_8_byte_align) {
    s32 heap_alloc_aligned(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK data_0215cff8;
    extern M2C_UNK data_0215cffc;
    s32 block_addr;
    s32 ok;
    u32 rounded_size;

    if (size == 0) {
        rounded_size = RESOURCE_HEAP_SIZE_UNIT;
    } else {
        rounded_size = (size + 7) & ~7;
    }
    if (rounded_size >= RESOURCE_HEAP_SIZE_MAX) {
        return 0;
    }
    if (use_8_byte_align != 0) {
        ok = heap_alloc_aligned(&data_0215cff8, &data_0215cffc, &block_addr, rounded_size, RESOURCE_HEAP_ALIGN_SMALL);
        if ((u32)(block_addr + rounded_size) > RESOURCE_HEAP_ADDR_LIMIT) {
            func_020f9a94(&data_0215cff8, &data_0215cffc, block_addr, rounded_size);
            return 0;
        }
    } else {
        ok = heap_alloc_aligned(&data_0215cff8, &data_0215cffc, &block_addr, rounded_size, RESOURCE_HEAP_ALIGN_LARGE);
    }
    if (ok == 0) {
        return 0;
    }
    return ((rounded_size >> 3) << 16) | ((u32)(block_addr << 13) >> 16);
}

s32 resource_heap_release_handle(s32 handle) {
    s32 heap_free_range(M2C_UNK *, M2C_UNK *, u32, s32);
    extern M2C_UNK resource_heap_free_list;
    extern M2C_UNK resource_heap_spare_list;

    /* Reverses a packed A-set resource-heap handle: the low 16 bits hold the block
     * address in 8-byte units and the high 16 bits the rounded size in 8-byte units.
     * Returns 1 if the range is freed, 0 if no spare node was available.
     * NOTE (same execution): resource_heap_b_release_handle decodes the same bit
     * layout but selects between two heaps and uses a different return convention
     * (0 success / 1 no spare / 2 zero-size); no byte-identical whole-function twin. */
    if (heap_free_range(&resource_heap_free_list, &resource_heap_spare_list, (u32)(handle << 16) >> RESOURCE_HEAP_ADDR_SHIFT, ((u32)(handle & ~65535) >> 16) * RESOURCE_HEAP_SIZE_UNIT) == 0) {
        return 1;
    }
    return 0;
}

/* The offset from g_gfx_mat43 resolves to data_0215cff8 at the linked address;
 * both references access the same object and execute as the original does. */
void resource_heap_build_free_lists(void) {
    extern M2C_UNK data_0215cff8, data_0215cffc, g_gfx_mat43;
    M2C_FIELD((u8 *)&g_gfx_mat43 - 8192, void **, 4) =
        heap_link_node_table(M2C_FIELD((u8 *)&g_gfx_mat43 - 8192, void **, 12),
                      (u32)M2C_FIELD((u8 *)&g_gfx_mat43 - 8192, s32 *, 16) >> 4);
    resource_heap_clear_free_list((s32 *)&data_0215cff8);
    heap_add_free_range((void **)&data_0215cff8, (void **)&data_0215cffc,
                  0, M2C_FIELD((u8 *)&g_gfx_mat43 - 8192, s32 *, 8));
    heap_coalesce_free_list((void **)&data_0215cff8, (M2C_UNK)&data_0215cffc);
}

/* Returns the address just past a variable-stride NFTR section entry table: the
 * entry-array base plus the entry count times 16 bytes when the wide-entry flag
 * is set, otherwise times 8 bytes.
 * NOTE (same execution): sprite_table_get decodes the same +0 count / +2 flags
 * / +4 pointer layout with the same 16-vs-8-byte entry stride. */
s32 nftr_cebk_table_end(void *table) {
    if (M2C_FIELD(table, u16 *, NFTR_SECTION_ENTRY_FLAGS) & NFTR_SECTION_WIDE_ENTRIES) {
        return M2C_FIELD(table, s32 *, NFTR_SECTION_ENTRIES) + (M2C_FIELD(table, u16 *, NFTR_SECTION_ENTRY_COUNT) << 4);
    } else {
        return M2C_FIELD(table, s32 *, NFTR_SECTION_ENTRIES) + (M2C_FIELD(table, u16 *, NFTR_SECTION_ENTRY_COUNT) << 3);
    }
}

/* Relocate the nested offset-table object of a loaded NFTR section: the caller passes
 * the already-rebased subobject address, so skip its 8-byte header and hand the offset
 * table itself to nftr_relocate_offset_table. The readable name is available as the
 * nftr_relocate_offset_table_ptr alias in common.h (the symbol keeps its original name).
 * NOTE (same execution): hud_graphic_archive_teardown, hud_graphic_archive_finish,
 * palette_ref_init_from_field_state, field_query_pos_kind_category_present and
 * sim_unit_magic_command_list_clear share this add-offset-and-tail-call shape, but each
 * uses a different offset and callee, so none is byte-identical to this one. */
void func_020fa06c(s32 nestedObject) {
    void nftr_relocate_offset_table(void *);
    nftr_relocate_offset_table((void *)(nestedObject + 8));
}

/* Locates the "CEBK" section of a loaded font/graphics blob, rebases its stored
 * offsets with nftr_relocate_cebk_section, writes the section pointer to
 * *out_section and returns 1, or returns 0 with *out_section cleared if absent.
 * NOTE (same execution): nftr_find_section supplies the tag match and
 * nftr_relocate_cebk_section the fixups; the sibling installers for CHAR, PLTT
 * and SATE follow the same find-relocate-output shape with different tags. */
s32 nftr_install_cebk_section(M2C_UNK font, s32 *out_section) {
    void nftr_relocate_cebk_section(void *);
    s32 nftr_find_section(M2C_UNK, s32);
    s32 section;

    section = nftr_find_section(font, FONT_SECTION_CEBK);
    if (section == 0) {
        *out_section = 0;
        return 0;
    }
    nftr_relocate_cebk_section((void *)(section + 8));
    *out_section = section + 8;
    return 1;
}

/* Returns the address of one entry in a variable-stride table laid out as
 * +0 u16 entry count, +2 u16 flags (bit 0 selects 16-byte entries, else 8-byte)
 * and +4 a pointer to the entry array; returns 0 when index is out of range.
 * NOTE (same execution): nftr_cebk_table_end computes the end
 * of the same table with the same 16-vs-8-byte entry stride. */
s32 sprite_table_get(void *table, u32 index) {
    s32 entries;

    if (index >= (u32) M2C_FIELD(table, u16 *, NFTR_SECTION_ENTRY_COUNT)) {
        return 0;
    }
    entries = M2C_FIELD(table, s32 *, NFTR_SECTION_ENTRIES);
    if (M2C_FIELD(table, u16 *, NFTR_SECTION_ENTRY_FLAGS) & NFTR_SECTION_WIDE_ENTRIES) {
        return entries + (index * 16);
    }
    return entries + (index * 8);
}

/* Patches a loaded NFTR CEBK section's internal offsets once the blob's final address is known. */
void nftr_relocate_cebk_section(void *section) {
    u16 index;
    s32 table_end;
    u16 next_index;
    s32 entry;
    void *subobject_a;
    void *subobject_b;
    void *nested_a;

    M2C_FIELD(section, s32 *, NFTR_SECTION_ENTRIES) += (s32)section;
    table_end = nftr_cebk_table_end(section);
    index = 0;
    while (index < (u16)M2C_FIELD(section, u16 *, NFTR_SECTION_ENTRY_COUNT)) {
        entry = sprite_table_get(section, index);
        next_index = index + 1;
        M2C_FIELD(entry, s32 *, NFTR_CEBK_ENTRY_OFFSET) = (s32)M2C_FIELD(entry, s32 *, NFTR_CEBK_ENTRY_OFFSET) + table_end;
        index = next_index;
    }
    subobject_a = M2C_FIELD(section, void **, NFTR_SECTION_SUBOBJECT_A);
    if (subobject_a != NULL) {
        nested_a = (u8 *)subobject_a + (s32)section;
        M2C_FIELD(section, void **, NFTR_SECTION_SUBOBJECT_A) = nested_a;
        M2C_FIELD(nested_a, s32 *, NFTR_SUBOBJECT_OFFSET_FIELD) += (s32)nested_a;
        M2C_FIELD(section, void **, NFTR_SECTION_SUBOBJECT_A) = nested_a;
    }
    subobject_b = M2C_FIELD(section, void **, NFTR_SECTION_SUBOBJECT_B);
    if (subobject_b == NULL) {
        return;
    }
    subobject_b = (u8 *)subobject_b + (s32)section;
    M2C_FIELD(section, void **, NFTR_SECTION_SUBOBJECT_B) = subobject_b;
    nftr_relocate_offset_table_ptr((s32)subobject_b);
}

/* Find the CHAR ("RAHC" on disk) character-graphics section of a loaded NCGR blob,
 * rebase its stored data pointer to the blob's final address, and return the section
 * pointer through out_section (or 0 when the tag is absent).
 * NOTE (same execution): nftr_install_char_section runs the same find / rebase / output
 * sequence; nclr_install_pltt_section and nftr_install_cebk_section share the shape with
 * a different section tag and rebase helper. */
s32 ncgr_relocate_char_section(s32 blob, s32 *out_section) {
    void ncgr_rebase_char_section_data(void *);
    s32 section_offset;

    section_offset = nftr_find_section(blob, FONT_SECTION_CHAR);
    if (section_offset == 0) {
        *out_section = 0;
        return 0;
    }
    ncgr_rebase_char_section_data(section_offset + 8);
    *out_section = section_offset + 8;
    return 1;
}

/* Bias the NCGR CHAR body's stored tile-data pointer (NCGR_CHAR_SECTION_DATA_PTR)
 * by the body's final load address, turning the file-relative offset into a pointer
 * into the loaded blob.
 * NOTE (same execution): nftr_relocate_char_section is byte-identical, adding this
 * same body address to the same +20 field; nclr_rebase_pltt_colors and
 * catalog_effect_rebase_handle bias a stored pointer the same way at other offsets. */
void ncgr_rebase_char_section_data(void *charBody) {
    M2C_FIELD(charBody, s32 *, NCGR_CHAR_SECTION_DATA_PTR) += (s32) charBody;
}

/* Locate the CHAR ("RAHC" on disk) character-graphics section of a loaded blob,
 * rebase its stored pointer with nftr_relocate_char_section, and write the section
 * pointer to *out_section (cleared to 0 when the tag is absent).
 * NOTE (same execution): nftr_install_cebk_section and nclr_install_pltt_section run
 * the same find / relocate / output sequence with different section tags and helpers. */
s32 nftr_install_char_section(M2C_UNK font, s32 *out_section) {
    M2C_UNK nftr_relocate_char_section(s32);
    s32 section;

    section = nftr_find_section(font, FONT_SECTION_CHAR);
    if (section == 0) {
        *out_section = 0;
        return 0;
    }
    nftr_relocate_char_section(section + 8);
    *out_section = section + 8;
    return 1;
}

/* Bias the CHAR body's stored character-graphics data pointer (FONT_SECTION_CHAR_DATA)
 * by the body address, turning its file-relative offset into a pointer into the
 * loaded NFTR font / NCGR blob.
 * NOTE (same execution): ncgr_rebase_char_section_data biases its CHAR section's
 * stored pointer field the same way, and nclr_rebase_pltt_colors rebases the
 * PLTT colour-array offset the same way but at a different field offset. */
M2C_UNK nftr_relocate_char_section(M2C_UNK charBody) {
    M2C_FIELD(charBody, s32 *, FONT_SECTION_CHAR_DATA) += (s32) charBody;
}

/* Installs an NCLR palette blob's "PLTT" section: locates it by tag, rebases the
 * palette color offsets in place, writes the section pointer to *out_section and
 * returns 1, or writes 0 and returns 0 when the section is absent.
 * NOTE (same execution): nftr_install_char_section, nftr_install_cebk_section,
 * ncgr_relocate_char_section and nscr_install_scrn_section run the same find / rebase /
 * output sequence with other section tags and rebase helpers. */
s32 nclr_install_pltt_section(M2C_UNK blob, s32 *out_section) {
    M2C_UNK nclr_rebase_pltt_colors(s32);
    s32 section;

    section = nftr_find_section(blob, FONT_SECTION_PLTT);
    if (section == 0) {
        *out_section = 0;
        return 0;
    }
    nclr_rebase_pltt_colors(section + 8);
    *out_section = section + 8;
    return 1;
}

/* Rebase the PLTT body's colour-array offset into a pointer inside the loaded NCLR
 * blob by adding the body address to the field at FONT_SECTION_PLTT_COLORS.
 * NOTE (same execution): nftr_relocate_char_section and ncgr_rebase_char_section_data
 * bias their section's stored pointer field the same way with a different offset. */
M2C_UNK nclr_rebase_pltt_colors(M2C_UNK plttBodyAddr) {
    M2C_FIELD(plttBodyAddr, s32 *, FONT_SECTION_PLTT_COLORS) += (s32) plttBodyAddr;
}

/* Install the "SCRN" body of a loaded NSCR screen blob: find the section by its
 * four-character tag, write its body pointer (past the 8-byte section header) to
 * *out_section and report 1; when the tag is absent, clear *out_section and report 0.
 * NOTE (same execution): nftr_install_char_section, nftr_install_cebk_section and
 * nclr_install_pltt_section share this find / output shape; they rebase a stored
 * pointer first, while the SCRN body needs no fixup. */
s32 nscr_install_scrn_section(M2C_UNK blob, s32 *out_section) {
    s32 nftr_find_section(M2C_UNK, s32);
    s32 section;

    section = nftr_find_section(blob, FONT_SECTION_SCRN);
    if (section != 0) {
        *out_section = section + 8;
        return 1;
    }
    *out_section = 0;
    return 0;
}

/* Find the section of a loaded NFTR font blob whose four-character `tag`
 * matches, walking the header's section list by each section's stored byte
 * size.  Returns the matching section's offset from the blob base, or 0 when
 * no section carries that tag.
 * NOTE (same execution): no byte-identical twin; nftr_relocate_sections walks
 * this same section list but rebases each section's stored pointers instead of
 * matching a tag. */
s32 nftr_find_section(s32 fontBase, s32 tag) {
    u16 sectionsOffset = *(volatile u16 *)(fontBase + FONT_HDR_SECTIONS_OFF);
    u16 sectionCount = *(volatile u16 *)(fontBase + FONT_HDR_SECTION_COUNT);
    u32 nextIndex;
    u32 sectionIndex = 0;
    u32 sectionSize;
    fontBase += sectionsOffset;
    if (sectionCount <= sectionIndex) goto done;
    do {
        if (*(s32 *)fontBase == tag) return fontBase;
        nextIndex = (sectionIndex + 1) << 16;
        sectionSize = *(u32 *)(fontBase + FONT_SECTION_NEXT);
        fontBase += sectionSize;
        sectionIndex = nextIndex >> 16;
    } while (sectionCount > sectionIndex);
done:
    return 0;
}

/* Rebases an NFTR nested offset-table object: biases the stored entry-array
 * pointer (+4) by the object's base address, then adds that same base to every
 * s32 offset in the array (+0 is the entry count).
 * NOTE (same execution): nftr_relocate_cebk_section performs the same
 * bias-then-walk over the identical +0 count / +4 pointer layout; both are
 * reached from a relocated NFTR section subobject. */
void nftr_relocate_offset_table(void *offsetTable) {
    u16 index = 0;
    M2C_FIELD(offsetTable, s32 *, NFTR_SECTION_ENTRIES) += (s32)offsetTable;
    while (index < (u16)M2C_FIELD(offsetTable, u16 *, NFTR_SECTION_ENTRY_COUNT)) {
        s32 *offsets = M2C_FIELD(offsetTable, s32 **, NFTR_SECTION_ENTRIES);
        offsets[index] = (s8 *)offsetTable + offsets[index];
        index++;
    }
}

