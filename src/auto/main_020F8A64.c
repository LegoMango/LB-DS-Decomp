/* 47 functions from 0x020F8620 to 0x020F9620 (main), found by ds-decomp. */
#include "common.h"
s32 heap_carve_block(void *, void *, s32, s32, u16);
extern const s8 data_02135580[];
extern const s16 data_02135590[];
/* Half-open [start, end) byte range of one block on the heap's free list. */
typedef struct FreeRange {
    u32 start;
    u32 end;
} FreeRange;

/* Tag written to a block header's first halfword (offset 0). */
#define HEAP_BLOCK_FREE 18002
#define HEAP_BLOCK_USED 21828
typedef struct Data0215cfa8 {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_c;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1c;
    s32 *unk_20;
} Data0215cfa8;

#pragma global_optimizer off

#pragma global_optimizer reset

#pragma global_optimizer off

/* Initializes a heap context at `context`: stamps its tag, stores the managed
 * address range and the caller's flag byte, sets up the context's child list,
 * makes sure the global root context list is initialized once, then links this
 * context into the child list of the context whose range contains it. Shared by
 * exp_heap_create, frame_heap_init_context and the arena heap setup. */
void heap_context_init(void *context, s32 tag, s32 rangeStart, s32 rangeEnd, s32 flags) {
    void sound_list_init(void *, s32);
    void sound_list_append(void *, s32);
    M2C_UNK *heap_context_child_list_for_address(M2C_UNK);
    extern s32 g_heap_root_list_initialized;
    extern M2C_UNK g_heap_context_root_list;
    struct HeapContextFlags {
        unsigned lo : 8;
        unsigned rest : 24;
    };
    u16 flagsLow;

    flagsLow = *(volatile u16 *)&flags;
    *(volatile s32 *)((u8 *)context + 0) = tag;
    *(volatile s32 *)((u8 *)context + HEAP_CTX_RANGE_START) = rangeStart;
    *(volatile s32 *)((u8 *)context + HEAP_CTX_RANGE_END) = (s32)rangeEnd;
    *(s32 *)((u8 *)context + HEAP_CTX_FLAGS) = 0;
    ((struct HeapContextFlags *)((u8 *)context + HEAP_CTX_FLAGS))->lo = flagsLow;
    sound_list_init((u8 *)context + HEAP_CTX_CHILD_LIST, 4);
    if (g_heap_root_list_initialized == 0) {
        sound_list_init(&g_heap_context_root_list, 4);
        g_heap_root_list_initialized = 1;
    }
    sound_list_append(heap_context_child_list_for_address((M2C_UNK)context), (s32)context);
}
#pragma global_optimizer reset
M2C_UNK heap_context_release(context)
M2C_UNK context;
{
    /* Unlink the heap context node at `context` from the child list of the context
     * whose managed range contains its address. NOTE (same execution): free_list_release
     * is a tail-call thunk to this function. */
    sound_list_remove(heap_context_child_list_for_address(context), (void *)context);
}

/* Compute the half-open [start, end) payload range of a heap block into `range`:
 * start backs up from the header by the back-offset packed in its +2 halfword,
 * end is the stored payload size plus the payload address (header + HEAP_HDR_LEN).
 * NOTE (same execution): no byte-identical whole-function twin is known. */
void heap_block_range(void *range, void *block) {
    u8 *header = (u8 *)block;
    u8 *payload = header + HEAP_HDR_LEN;
    s32 end;
    M2C_FIELD(range, s32 *, 0) = (s32)(header - (u16)(((s32) * (u16 *)(header + HEAP_HDR_BACKOFF) >> 8) & 127));
    end = *(s32 *)(header + HEAP_HDR_SIZE);
    end += (s32)payload;
    *(s32 *)((u8 *)range + 4) = end;
}

/* Unlink `node` from the heap's doubly-linked free list: patch its predecessor's
 * next link (or the list head) and its successor's prev link (or the list tail),
 * then return the predecessor so the caller can re-link in its place.
 * NOTE (same execution): no byte-identical whole-function twin is known. It is the
 * inverse splice of heap_link_node_after and has the same unlink shape as
 * thread_remove_held_mutex, which uses different list offsets. */
void *heap_unlink_node(void *list, void *node) {
    void *prev;
    void *next;

    prev = M2C_FIELD(node, void **, HEAP_HDR_PREV);
    next = M2C_FIELD(node, void **, HEAP_HDR_NEXT);
    if (prev != NULL) {
        M2C_FIELD(prev, void **, HEAP_HDR_NEXT) = next;
    } else {
        M2C_FIELD(list, void **, HEAP_FREE_LIST_HEAD) = next;
    }
    if (next != NULL) {
        M2C_FIELD(next, void **, HEAP_HDR_PREV) = prev;
    } else {
        M2C_FIELD(list, void **, HEAP_FREE_LIST_TAIL) = prev;
    }
    return prev;
}

void *heap_link_node_after(void *list, void *node, void *pred) {
    void *succ;

    /* Splice `node` into the heap free list right after `pred` (NULL = at the head),
     * patching both neighbours and the list head/tail. Returns `node`.
     * NOTE (same execution): no byte-identical twin is known; heap_unlink_node is the inverse splice. */
    M2C_FIELD(node, void **, HEAP_HDR_PREV) = pred;
    if (pred != NULL) {
        succ = M2C_FIELD(pred, void **, HEAP_HDR_NEXT);
        M2C_FIELD(pred, void **, HEAP_HDR_NEXT) = node;
    } else {
        succ = M2C_FIELD(list, void **, HEAP_FREE_LIST_HEAD);
        M2C_FIELD(list, void **, HEAP_FREE_LIST_HEAD) = node;
    }
    M2C_FIELD(node, void **, HEAP_HDR_NEXT) = succ;
    if (succ != NULL) {
        M2C_FIELD(succ, void **, HEAP_HDR_PREV) = node;
    } else {
        M2C_FIELD(list, void **, HEAP_FREE_LIST_TAIL) = node;
    }
    return node;
}

/* Turns the half-open byte `range` [start, end) into a heap block header at its start:
 * stamps the tag, clears the back-offset and both list links, and stores the payload size
 * (end minus the 16-byte header). Returns the new header pointer.
 * NOTE (same execution): no byte-identical whole-function twin is known; callers
 * exp_heap_create / heap_carve_block / heap_release_range use this for free and used blocks. */
void *heap_init_block_header(void *range, u16 tag) {
    u8 *block = *(u8 **)range;
    s32 zero = 0;
    u8 *rangeEnd;

    *(u16 *)block = tag;
    *(u16 *)(block + HEAP_HDR_BACKOFF) = zero;
    rangeEnd = *(u8 **)((u8 *)range + 4);
    *(s32 *)(block + HEAP_HDR_SIZE) = (s32)(rangeEnd - (block + HEAP_HDR_LEN));
    *(s32 *)(block + HEAP_HDR_PREV) = zero;
    *(s32 *)(block + HEAP_HDR_NEXT) = zero;
    return block;
}

#pragma global_optimizer off
/* Stamp an expandable-heap context into caller-provided memory: tag it EXPH,
 * cover the bytes from just past the header (+56) to range_end, clear the fit
 * policy, and thread one free block spanning the whole managed range into the
 * initially empty free list. NOTE (same execution): no byte-identical whole-
 * function twin is known; frame_heap_init_context sets up the sibling context instead. */
void *exp_heap_create(void *heap, s32 range_end, s32 flags) {
    void *heap_init_block_header(void *, u16);
    struct Flags {
        unsigned short bit : 1;
        unsigned short rest : 15;
    };
    FreeRange initial_range;
    void *initial_block;

    heap_context_init(heap, HEAP_CTX_TAG_EXP, (s32)((u8 *)heap + 56), (M2C_UNK)range_end, flags);
    *(u16 *)((u8 *)heap + 52) = 0;
    *(u16 *)((u8 *)heap + HEAP_CTX_FIT_POLICY) = 0;
    ((struct Flags *)((u8 *)heap + HEAP_CTX_FIT_POLICY))->bit = 0;
    initial_range.start = *(void **)((u8 *)heap + HEAP_CTX_RANGE_START);
    initial_range.end = *(void **)((u8 *)heap + HEAP_CTX_RANGE_END);
    initial_block = heap_init_block_header(&initial_range, HEAP_BLOCK_FREE);
    *(void **)((u8 *)heap + HEAP_CTX_FREE_HEAD) = initial_block;
    *(void **)((u8 *)heap + HEAP_CTX_BLOCK_STRIDE) = initial_block;
    *(s32 *)((u8 *)heap + 44) = 0;
    *(s32 *)((u8 *)heap + 48) = 0;
    return heap;
}
#pragma global_optimizer reset
s32 heap_carve_block(void *arg0, void *arg1, s32 arg2, s32 arg3, u16 arg4) {
    void heap_block_range(void *, void *);
    void mem_fill_words(s32, u32, s32);
    s32 a[2];
    s32 b[2];
    s32 c[2];
    void *prev;
    s32 old, base;
    void *block;
    s32 start, size;
    u32 value;
    u16 offset;
    u32 flags;
    heap_block_range(a, arg1);
    old = a[1];
    base = arg2 - 16;
    a[1] = base;
    b[1] = old;
    b[0] = arg3 + arg2;
    prev = heap_unlink_node(arg0, arg1);
    if ((u32)(a[1] - a[0]) < 20)
        a[1] = a[0];
    else
        prev = heap_link_node_after(arg0, heap_init_block_header(a, 18002), prev);
    if ((u32)(b[1] - b[0]) < 20)
        b[0] = b[1];
    else
        heap_link_node_after(arg0, heap_init_block_header(b, 18002), prev);
    start = a[1];
    size = b[0] - start;
    if ((u8)M2C_FIELD(arg0, u32 *, -4) & 1)
        mem_fill_words(0, start, size);
    c[0] = base;
    c[1] = b[0];
    block = heap_init_block_header(c, 21828);
    M2C_FIELD(block, u16 *, 2) &= ~32768;
    M2C_FIELD(block, u16 *, 2) |= ((u32)(arg4 << 31) >> 16);
    start = a[1];
    M2C_FIELD(block, u16 *, 2) &= ~32512;
    offset = (s32)block - start;
    M2C_FIELD(block, u16 *, 2) |= ((u32)(offset << 25) >> 17);
    value = M2C_FIELD(block, u16 *, 2);
    flags = M2C_FIELD(arg0, u16 *, 16);
    M2C_FIELD(block, u16 *, 2) = value & ~255;
    value = M2C_FIELD(block, u16 *, 2);
    flags = (flags << 24) >> 24;
    M2C_FIELD(block, u16 *, 2) = flags | value;
    heap_link_node_after((u8 *)arg0 + 8, block, M2C_FIELD(arg0, void **, 12));
    return arg2;
}

/* Finds a free block that can hold `size` bytes at an `alignment`-aligned payload
 * address, then carves the allocation out of it via heap_carve_block; returns 0
 * when no block fits. HEAP_CTX_FIT_POLICY selects first-fit (stop at the first
 * fit) or best-fit (smallest block, an exact-size match wins immediately).
 * Same execution: no whole-function twin; the sibling heap_alloc_fit_block_backward searches the
 * other list with a reversed alignment formula and always uses best fit. */
s32 heap_alloc_fit_block(void *heap, s32 size, s32 alignment) {
    s32 first_fit;
    void *free_block;
    void *best_block;
    u32 best_size;
    u32 best_data;
    s32 align_mask;
    s32 block_data;
    s32 aligned_data;
    u32 block_size;

    first_fit = ((u16)(*(u16 *)((u8 *)heap + HEAP_CTX_FIT_POLICY) & 1) == 0);
    free_block = *(void **)((u8 *)heap + HEAP_CTX_FREE_HEAD);
    best_block = NULL;
    best_data = (u32)best_block;
    best_size = -1U;
    if (free_block != NULL) {
        align_mask = alignment - 1;
search_next_block:
        block_data = (s32)free_block + HEAP_HDR_LEN;
        aligned_data = ~align_mask & (align_mask + block_data);
        block_size = *(u32 *)((u8 *)free_block + HEAP_HDR_SIZE);
        if (((u32)block_size < (u32)(size + (aligned_data - block_data))) || (best_size <= block_size) || ((best_block = free_block, best_size = block_size, best_data = (u32)aligned_data, first_fit == 0) && (block_size != (u32)size))) {
            free_block = *(void **)((u8 *)free_block + HEAP_HDR_NEXT);
            if (free_block != NULL) goto search_next_block;
        }
    }
    if (best_block == NULL) return 0;
    return heap_carve_block((u8 *)heap + HEAP_CTX_FREE_HEAD, best_block, best_data, size, 0);
}

/* Find the last free block able to hold `size` bytes with its payload aligned to
 * `alignment`: walk the reverse free list, keep the best candidate under the
 * context's first/best-fit policy, then carve the allocation there. Returns 0 if
 * no block fits.
 * SAME EXECUTION: structure, control flow, calls and stored values are
 * byte-exact; only MWCC's register homes in the search loop differ from the
 * target (this file's -O4,-O4,p flag choice, not a C-level difference). */
s32 heap_alloc_fit_block_backward(void *heap, s32 size, s32 alignment) {
    s32 first_fit;
    void *block;
    void *best_block;
    u32 best_size;
    u32 best_data;
    s32 align_mask;
    s32 block_data;
    s32 aligned_data;
    u32 block_size;

    first_fit = ((u16)(M2C_FIELD(heap, u16 *, HEAP_CTX_FIT_POLICY) & 1) == 0);
    block = M2C_FIELD(heap, void **, HEAP_CTX_BACK_HEAD);
    best_block = NULL;
    best_data = (u32)best_block;
    best_size = -1U;
    if (block != NULL) {
        align_mask = ~(alignment - 1);
    search_next_block:
        block_data = (s32)block + HEAP_HDR_LEN;
        block_size = M2C_FIELD(block, u32 *, HEAP_HDR_SIZE);
        aligned_data = align_mask & (block_size + block_data - size);
        if (((s32)(aligned_data - block_data) < 0) || (best_size <= block_size) || ((best_block = block, best_size = block_size, best_data = (u32)aligned_data, first_fit == 0) && (block_size != (u32)size))) {
            block = M2C_FIELD(block, void **, HEAP_HDR_PREV);
            if (block != NULL) goto search_next_block;
        }
    }
    if (best_block == NULL) return 0;
    return heap_carve_block((u8 *)heap + HEAP_CTX_FREE_HEAD, best_block, (s32)best_data, size, 1);
}
s32 heap_release_range(void *heap, void **rangePtr) {
    FreeRange range;
    void *prev;
    void *block;
    u32 end;

    /* Return the byte range [start, end) to the heap's free list: unlink a free
     * block ending exactly at the range and one beginning exactly at its start,
     * merge them into a single block and reinsert it after prev; ranges too small
     * for a header are dropped. NOTE (same execution): no whole-function twin;
     * the unlink/link/write helpers are shared with heap_realloc_in_place. */
    range = *(FreeRange *)rangePtr;
    prev = 0;
    block = *(void **)heap;
    while (block) {
        if ((u32)block < (u32)rangePtr[0])
            prev = block;
        else {
            if ((u32)block == (u32)rangePtr[1]) {
                range.end = M2C_FIELD(block, u32 *, HEAP_HDR_SIZE) + (u32)((u8 *)block + HEAP_HDR_LEN);
                heap_unlink_node(heap, block);
            }
            break;
        }
        block = M2C_FIELD(block, void **, HEAP_HDR_NEXT);
    }
    if (prev) {
        end = M2C_FIELD(prev, u32 *, HEAP_HDR_SIZE) + (u32)((u8 *)prev + HEAP_HDR_LEN);
        if (end == (u32)rangePtr[0]) {
            range.start = (u32)prev;
            prev = heap_unlink_node(heap, prev);
        }
    }
    if (range.end - range.start < HEAP_MIN_RANGE)
        return 0;
    heap_link_node_after(heap, heap_init_block_header(&range, HEAP_BLOCK_FREE), prev);
    return 1;
}

void *exp_heap_create_aligned(void *addr, u32 size, s32 flags) {
    /* Create an expandable heap over the word-aligned part of [addr, addr+size).
     * Round the start up and the end down to 4-byte boundaries, reject the request
     * if that leaves an inverted range or fewer than 76 bytes (the smallest exp-heap
     * context), otherwise hand the aligned range to exp_heap_create.
     * NOTE (same execution): frame_heap_create_aligned is the 48-byte-minimum frame
     * heap twin; both align a raw range then create their respective heap. Used by
     * func_0204c578 to build the effect arena's exp heap. */
    void *exp_heap_create(void *, s32, s32);
    u32 end = (size + (u32)addr) & ~3;
    u32 start = ((u32)addr + 3) & ~3;

    if (start > end || end - start < 76U)
        return NULL;
    return exp_heap_create((void *)start, (s32)end, flags);
}

/* Allocate `size` bytes from `heap`, rounding the size up to a word; a nonnegative
 * `alignment` searches for an ascending aligned payload, a negative one searches from
 * a block's end using its absolute value. Returns 0 when no free block fits.
 * SAME EXECUTION: frame_heap_alloc does the same size rounding and direction switch,
 * but bumps a frame heap instead of searching this free-list heap. */
s32 arena_heap_alloc(void *heap, s32 size, s32 alignment) {
    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (alignment >= 0) {
        return heap_alloc_fit_block(heap, size, alignment);
    }
    return heap_alloc_fit_block_backward(heap, size, -alignment);
}

/* Resize the allocated block whose user data starts at `data` to `size` bytes, in place.
 * Grows by taking space from the free block directly after it (returns 0 if there is
 * not room), or shrinks by handing the tail back to the free list; returns the new size.
 * Helpers: heap_block_range captures a free block's range, heap_unlink_node unlinks a
 * node, 020f8b4c reinserts one, 020f8b7c writes a block header, 020f8f00 releases a
 * byte range. No other function has identical execution. */
u32 heap_realloc_in_place(void *heap, u8 *data, u32 size) {
    void mem_fill_words(s32, u32, s32);
    FreeRange grow;
    FreeRange shrink;
    u8 *free_block;
    u8 *old_free_start;
    u32 block_end;
    void *prev;
    u32 fill_size;
    u32 old_size;
    u8 *header = data - 16;
    size = (size + 3) & ~3;
    old_size = M2C_FIELD(header, u32 *, 4);
    if (size == old_size)
        return size;
    if (size > old_size) {
        free_block = M2C_FIELD(heap, u8 **, 36);
        block_end = old_size + (u32)(header + 16);
        if (free_block != NULL) {
            do {
                if ((u32)free_block == block_end)
                    break;
                free_block = M2C_FIELD(free_block, u8 **, 12);
            } while (free_block != NULL);
        }
        if (free_block == NULL || size > old_size + 16 + M2C_FIELD(free_block, u32 *, 4))
            return 0;
        heap_block_range(&grow, free_block);
        prev = heap_unlink_node((u8 *)heap + 36, free_block);
        old_free_start = (u8 *)grow.start;
        grow.start = size + (u32)data;
        if (grow.end - grow.start < 16U)
            grow.start = grow.end;
        M2C_FIELD(header, u32 *, 4) = grow.start - (u32)data;
        if (grow.end - grow.start >= 16U)
            heap_link_node_after((u8 *)heap + 36, heap_init_block_header(&grow, HEAP_BLOCK_FREE), prev);
        fill_size = grow.start - (u32)old_free_start;
        if ((u8)M2C_FIELD(heap, u32 *, 32) & 1)
            mem_fill_words(0, (u32)old_free_start, fill_size);
    } else {
        shrink.start = size + (u32)data;
        shrink.end = M2C_FIELD(header, u32 *, 4) + (u32)(header + 16);
        M2C_FIELD(header, u32 *, 4) = size;
        if (heap_release_range((u8 *)heap + 36, (void **)&shrink) == 0)
            M2C_FIELD(header, u32 *, 4) = old_size;
    }
    return M2C_FIELD(header, u32 *, 4);
}

/* Free an allocated arena-heap block: compute its byte range from the block header,
 * unlink the header from the heap's block list, and hand the range back to the free
 * list. NOTE (same execution): no byte-identical whole-function twin is known. */
void arena_heap_free(void *heap, u8 *data) {
    void *range[2];
    u8 *header = data - HEAP_HDR_LEN;

    heap_block_range(range, header);
    heap_unlink_node((u8 *)heap + HEAP_FIRST_BLOCK_OFF, header);
    heap_release_range((u8 *)heap + HEAP_CTX_FREE_HEAD, range);
}

s32 heap_free_list_total_size(void *heap) {
    void *block = *(void **)((u8 *)heap + HEAP_CTX_FREE_HEAD);
    s32 totalSize = 0;

    /* Sum the payload sizes of every block on the heap's threaded free list: start at
     * the context's free-list head, add each block's HEAP_HDR_SIZE word and follow
     * HEAP_HDR_NEXT until the list ends.
     * NOTE (same execution): no byte-identical whole-function twin is known; the
     * sibling heap_largest_aligned_free_size walks the same list looking for the
     * largest aligned gap instead of totalling the block sizes. */
    while (block != NULL) {
        totalSize += *(s32 *)((u8 *)block + HEAP_HDR_SIZE);
        block = *(void **)((u8 *)block + HEAP_HDR_NEXT);
    }
    return totalSize;
}

/* Return the largest number of bytes available from an `alignment`-aligned start
 * address in any free block on the heap's free list (0 when none fits). An exact
 * tie in remaining size prefers the block needing the least leading padding.
 * Same execution: no byte-identical twin of this whole query is known. */
u32 heap_largest_aligned_free_size(s32 heap, s32 alignment) {
    s32 abs_i32(s32);
    s32 abs_align;
    u32 block_end;
    u32 remaining;
    u32 aligned_data;
    u32 padding;
    s32 block_data;
    u32 best_remaining;
    u32 best_padding;
    void *free_block;
    s32 align_mask;

    abs_align = abs_i32(alignment);
    free_block = *(void **)(heap + HEAP_CTX_FREE_HEAD);
    best_remaining = 0;
    best_padding = -1U;
    if (free_block != NULL) {
        align_mask = abs_align - 1;
        do {
            block_data = (s32)free_block + HEAP_HDR_LEN;
            aligned_data = ~align_mask & (align_mask + block_data);
            block_end = *(s32 *)((u8 *)free_block + HEAP_HDR_SIZE) + block_data;
            if ((aligned_data < block_end) && ((remaining = block_end - aligned_data, padding = aligned_data - block_data, (best_remaining < remaining)) ||
                                               ((best_remaining == remaining) && (best_padding > padding)))) {
                best_remaining = remaining;
                best_padding = padding;
            }
            free_block = *(void **)((u8 *)free_block + HEAP_HDR_NEXT);
        } while (free_block != NULL);
    }
    return best_remaining;
}

/* Return the payload size of the heap block whose user data starts at `data`:
 * the size word sits in the block header, 12 bytes before the payload.
 * NOTE (same execution): no byte-identical whole-function twin is known; the other
 * heap helpers read HEAP_HDR_SIZE from the header pointer instead of from the data. */
s32 heap_block_size(void *data) {
    return M2C_FIELD(data, s32 *, HEAP_HDR_SIZE - HEAP_HDR_LEN);
}

void *frame_heap_init_context(void *ctx, M2C_UNK rangeEnd, s32 flags) {
    /* Stamp a frame (bump) heap context into caller memory: register it with the
     * HMRF tag over [ctx + FRAME_HEAP_HEADER_SIZE, rangeEnd), then set the forward
     * cursor to the range start, the limit to the range end, and clear the first
     * block word.  SAME EXECUTION (different skeleton): exp_heap_create sets up the
     * sibling expandable-heap context with its own tag and header size. */
    heap_context_init(ctx, HEAP_CTX_TAG_HMRF, ctx + FRAME_HEAP_HEADER_SIZE, rangeEnd, flags);
    M2C_FIELD(ctx, s32 *, FRAME_FWD_STATE + FRAME_FWD_CURSOR) = (s32)M2C_FIELD(ctx, s32 *, HEAP_CTX_RANGE_START);
    M2C_FIELD(ctx, s32 *, FRAME_FWD_STATE + FRAME_FWD_LIMIT) = (s32)M2C_FIELD(ctx, s32 *, HEAP_CTX_RANGE_END);
    M2C_FIELD(ctx, s32 *, HEAP_FIRST_BLOCK_OFF) = 0;
    return ctx;
}

/* Bump-allocate `size` bytes from the bottom of a frame heap, rounding the start
 * up to `alignment` and returning that aligned address (0 if it would pass the
 * heap's forward limit); skipped bytes are zero-filled when the fill flag is set.
 * NOTE (same execution): the mirror-image allocator used for negative alignments
 * is not a byte-identical twin (different arithmetic, downward-growing cursor). */
s32 frame_heap_alloc_forward(void *fwdState, s32 size, s32 alignment) {
    void mem_fill_words(s32, u32, s32);
    u32 cursor;
    s32 alignMask;
    s32 scratch;
    s32 allocAddr;
    s32 newCursor;

    cursor = *(u32 *)fwdState;
    alignMask = alignment - 1;
    scratch = ~alignMask;
    allocAddr = scratch & (alignMask + cursor);
    newCursor = size + allocAddr;
    if ((u32)newCursor > *(u32 *)((u8 *)fwdState + FRAME_FWD_LIMIT)) {
        return 0;
    }
    scratch = newCursor - cursor;
    if ((u8) * (u32 *)((u8 *)fwdState + FRAME_FILL_FLAG) & 1) {
        mem_fill_words(0, cursor, scratch);
    }
    *(s32 *)fwdState = newCursor;
    return allocAddr;
}

/* Bump-allocates `size` bytes from the top of a frame heap, rounding the new cursor
 * down to `alignment`, and returns that address (0 if it would pass the heap's lower
 * limit); skipped bytes are zero-filled when the fill flag is set.
 * SAME EXECUTION: mirror image of frame_heap_alloc_forward — the arithmetic and the
 * direction of the cursor differ, so the two are not byte-identical twins. */
s32 frame_heap_alloc_backward(void *backState, s32 size, s32 alignment) {
    void mem_fill_words(s32, u32, s32);
    u32 cursor;
    s32 alignMask;
    s32 scratch;
    s32 newCursor;

    cursor = *(u32 *)((u8 *)backState + FRAME_BACK_CURSOR);
    alignMask = alignment - 1;
    scratch = ~alignMask;
    newCursor = scratch & (cursor - size);
    if ((u32)newCursor < *(u32 *)backState) {
        return 0;
    }
    scratch = cursor - newCursor;
    if ((u8) * (u32 *)((u8 *)backState + FRAME_FILL_FLAG) & 1) {
        mem_fill_words(0, newCursor, scratch);
    }
    *(s32 *)((u8 *)backState + FRAME_BACK_CURSOR) = newCursor;
    return newCursor;
}

/* Rewind a frame heap's forward (bottom-growing) cursor to the managed range start and
 * clear its first-block chain: the flag-bit-0 half of frame_heap_reset. NOTE (same
 * execution): frame_heap_reset_back_chain rewinds the top-growing back chain on the
 * flag-bit-1 path instead; no byte-identical whole-function twin is known. */
void heap_reset_forward_state(void *heap) {
    M2C_FIELD(heap, s32 *, FRAME_FWD_STATE + FRAME_FWD_CURSOR) = (s32)M2C_FIELD(heap, s32 *, HEAP_CTX_RANGE_START);
    M2C_FIELD(heap, s32 *, HEAP_FIRST_BLOCK_OFF) = 0;
}

/* Rewind a frame heap's back chain to the managed range end: stamp the range end into every
 * chained block's bound and into the context's back cursor. NOTE (same execution): no
 * byte-identical whole-function twin is known; the flag-bit-1 reset restores the forward
 * cursor and clears the chain instead. */
void frame_heap_reset_back_chain(void *heap) {
    void *block;

    block = M2C_FIELD(heap, void **, HEAP_FIRST_BLOCK_OFF);
    if (block != NULL) {
        do {
            M2C_FIELD(block, s32 *, HEAP_BACK_BLOCK_LIMIT) = (s32)M2C_FIELD(heap, s32 *, HEAP_CTX_RANGE_END);
            block = M2C_FIELD(block, void **, HEAP_HDR_NEXT);
        } while (block != NULL);
    }
    M2C_FIELD(heap, s32 *, FRAME_FWD_STATE + FRAME_BACK_CURSOR) = (s32)M2C_FIELD(heap, s32 *, HEAP_CTX_RANGE_END);
}

void *frame_heap_create_aligned(void *addr, u32 size, s32 flags) {
    /* Create a frame (bump) heap over the word-aligned part of [addr, addr+size):
     * round the start up and the end down to 4-byte boundaries, reject the request
     * if that leaves an inverted range or fewer than FRAME_HEAP_HEADER_SIZE bytes,
     * otherwise hand the aligned range to frame_heap_init_context.
     * NOTE (same execution): func_020f8ff0 is the 76-byte-minimum expandable-heap
     * twin; both align a raw range then create their respective heap. */
    u32 end = (size + (u32)addr) & ~3;
    u32 start = ((u32)addr + 3) & ~3;

    if (start > end || end - start < FRAME_HEAP_HEADER_SIZE)
        return NULL;
    return frame_heap_init_context((void *)start, end, flags);
}

void heap_destroy(void) {
    M2C_UNK heap_context_release();

    /* Tear down the current heap context by unlinking it from its parent's child
     * list. NOTE (same execution): this is a bare tail-call thunk to
     * heap_context_release, identical in execution to free_list_release. */
    heap_context_release();
}

/* Allocate `size` bytes from a frame (bump) heap, rounding the size up to a word.
 * Nonnegative `alignment` bumps from the bottom of the heap; negative `alignment`
 * bumps from the top using its absolute value.  Returns the address, or 0 on failure.
 * NOTE (same execution): arena_heap_alloc follows the same size rounding and
 * direction switch, but dispatches to the free-list heap instead of the frame heap. */
s32 frame_heap_alloc(void *heap, s32 size, s32 alignment) {
    s32 frame_heap_alloc_forward(void *, s32, s32);
    s32 frame_heap_alloc_backward(void *, s32, s32);

    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    heap = (u8 *)heap + FRAME_FWD_STATE;
    if (alignment >= 0) {
        return frame_heap_alloc_forward(heap, size, alignment);
    }
    return frame_heap_alloc_backward(heap, size, -alignment);
}

/* Reset a frame heap's allocation bookkeeping according to `flags`: bit 0 rewinds
 * the forward cursor and clears the first-block chain, bit 1 rewrites the tracked
 * nodes and stride to the managed range end. sound_env_flush_pending passes flags
 * 3 to reclaim the manager heap after draining all pending sound callbacks.
 * NOTE (same execution): no byte-identical whole-function twin is known. */
void frame_heap_reset(void *heap, s32 flags) {
    if (flags & 1) {
        heap_reset_forward_state(heap);
    }
    if (flags & 2) {
        frame_heap_reset_back_chain(heap);
    }
}

#pragma scheduling off
/* Largest block the bottom-growing side of a frame (bump) heap can still hand
 * out: round its forward cursor up to `alignment` (absolute value, so a negative
 * alignment behaves the same), then return the bytes left up to the forward
 * limit, or 0 once the aligned cursor is past that limit. NOTE (same execution):
 * heap_largest_aligned_free_size does the same align-up-and-subtract for a
 * free-list heap, and frame_heap_alloc_forward applies the same alignment mask
 * to this same forward state. */
u32 frame_heap_largest_aligned_free_size(void *heap, s32 alignment) {
    s32 abs_i32(s32);
    u32 alignMask;
    u32 cursor;
    u32 aligned;
    u32 sum;
    u32 limit;
    alignMask = (u32)abs_i32(alignment) - 1u;
    cursor = *(u32 *)((u8 *)heap + FRAME_FWD_STATE);
    aligned = ~alignMask;
    sum = alignMask + cursor;
    limit = *(u32 *)((u8 *)heap + FRAME_FWD_STATE + FRAME_FWD_LIMIT);
    aligned = aligned & sum;
    if (aligned > limit)
        return 0;
    return limit - aligned;
}
#pragma scheduling reset
/* Pop the head block off the singly threaded free list whose head word is `listHead`:
 * return the old head and advance the list to the block stored in that block's first
 * word. NOTE (same execution): free_list_push is the inverse splice; no byte-identical
 * whole-function twin of this pop is known. */
M2C_UNK *free_list_pop_head(M2C_UNK **listHead) {
    M2C_UNK *block;

    block = *listHead;
    if (block != NULL) {
        *listHead = *block;
    }
    return block;
}

/* Thread the arena [baseAddr, baseAddr+regionSize) into a free list of fixed-size
 * blocks: round both ends to words, align the first block and the stride to
 * `alignment`, stamp an allocator context at the rounded start, then link each
 * block's first word to the next and null-terminate the chain.  Returns NULL when
 * the rounded arena is empty or no aligned block fits.
 * NOTE (same execution): no byte-identical whole-function twin is known. */
void *free_list_init(s32 baseAddr, s32 regionSize, register s32 blockSize, s32 alignment, u16 flags) {
    void *u32_divmod(s32, s32);
    s32 endOrNext;          /* aligned arena end, then the running next-block address */
    u32 limit;              /* blockCount - 1 */
    s32 maskOrNode;         /* alignment-1 mask, then the current free-list node */
    s32 inverseMaskOrIndex; /* ~mask, then the loop index */
    s32 heapStart;
    s32 firstBlock;
    s32 stride;
    s32 blockCount;

    heapStart = (baseAddr + 3) & ~3;
    endOrNext = (regionSize + baseAddr) & ~3;
    if (heapStart - endOrNext > 0)
        return 0;
    maskOrNode = alignment - 1;
    inverseMaskOrIndex = ~maskOrNode;
    firstBlock = (maskOrNode + (heapStart + HEAP_FIRST_BLOCK_OFF)) & inverseMaskOrIndex;
    blockSize = (blockSize + maskOrNode) & inverseMaskOrIndex;
    stride = blockSize;
    if (firstBlock - endOrNext > 0)
        return 0;
    blockCount = (s32)u32_divmod(endOrNext - firstBlock, stride);
    if (blockCount == 0)
        return 0;
    heap_context_init((void *)heapStart, HEAP_CTX_MAGIC, firstBlock, blockCount * stride + firstBlock, flags);
    *(s32 *)(heapStart + HEAP_CTX_FREE_HEAD) = firstBlock;
    *(s32 *)(heapStart + HEAP_CTX_BLOCK_STRIDE) = stride;
    maskOrNode = *(s32 *)(heapStart + HEAP_CTX_FREE_HEAD);
    inverseMaskOrIndex = 0;
    limit = blockCount - 1;
    while ((u32)inverseMaskOrIndex < limit) {
        endOrNext = stride + maskOrNode;
        *(s32 *)maskOrNode = endOrNext;
        maskOrNode = endOrNext;
        inverseMaskOrIndex += 1;
    }
    *(s32 *)maskOrNode = 0;
    return (void *)heapStart;
}

/* Tail-call thunk forwarding to heap_context_release, which unlinks the heap context
 * node at the incoming pointer from its parent's child list. NOTE (same execution):
 * heap_destroy in this file is the identical one-branch tail-call thunk. */
void free_list_release(void) {
    heap_context_release();
}

/* Pop the next block off a fixed-size free list and, when bit 0 of the context flags
 * requests zero-fill, clear one whole block's worth of bytes before returning it.
 * NOTE (same execution): the flag-bit test plus mem_fill_words zeroing is shared with
 * heap_carve_block, heap_realloc_in_place and the frame_heap_alloc_* bump allocators;
 * no byte-identical whole-function twin of free_list_take is known. */
void *free_list_take(void *ctx) {
    M2C_UNK *block;
    u32 blockSize;

    block = free_list_pop_head((M2C_UNK **)((u8 *)ctx + HEAP_CTX_FREE_HEAD));
    if (block != NULL) {
        blockSize = *(u32 *)((u8 *)ctx + HEAP_CTX_BLOCK_STRIDE);
        if ((u8) * (u32 *)((u8 *)ctx + HEAP_CTX_FLAGS) & 1) {
            mem_fill_words(0, (u32)block, blockSize);
        }
    }
    return block;
}

void free_list_push(void *heapCtx, M2C_UNK *block) {
    /* Push a block onto the head of a heap context's singly threaded free list:
     * the block's first word links to the old head, which becomes the block.
     * NOTE (same execution): func_020fb878 pushes onto its own list with the same
     * three-instruction skeleton at different head/link offsets; free_list_pop_head
     * is the inverse operation (no byte-identical whole-function twin is known). */
    *block = M2C_FIELD(heapCtx, M2C_UNK **, HEAP_CTX_FREE_HEAD);
    M2C_FIELD(heapCtx, M2C_UNK **, HEAP_CTX_FREE_HEAD) = block;
}

/* Size the embedded heap of a fixed-capacity node pool: nodeCount nodes of nodeSize
 * rounded up to the given alignment, plus alignment + 40 bytes of bookkeeping.
 * NOTE (same execution): no byte-identical sibling. */
s32 node_pool_region_size(s32 nodeSize, s32 nodeCount, s32 alignment) {
    s32 alignedSize;
    u32 size = ((u32)alignment) - 4U;
    do {
        return (nodeCount * ((nodeSize + (alignment - 1)) & (~(alignment - 1)))) + (((s32)size) + 44);
    } while (0);
}
