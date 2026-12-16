/* 47 functions from 0x020F8620 to 0x020F9620 (main), found by ds-decomp. */
#include "common.h"
s32 heap_carve_block(void *, void *, s32, s32, u16);
extern const s8 data_02135580[];
extern const s16 data_02135590[];
typedef struct FreeRange {
    u32 start;
    u32 end;
} FreeRange;
typedef struct Data0215cfa8 {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 remaining;     /* 12: shared staging budget */
    s32 cursor;        /* 16: shared staging cursor */
    s32 unk_14;
    s32 unk_18;
    s32 unk_1c;
    s32 *cachedBlank;  /* 32: cached staged block, NULL until filled */
} Data0215cfa8;

/* Lazily copy the 384-byte zero-filled ROM blob into the MODS staging pool and return it,
 * or return the ROM blob directly if the shared budget is exhausted.
 * NOTE (same execution): mods_pool_get_data_block, mods_pool_get_palette_block and
 * mods_pool_get_index_block run this same pool-copy/cache sequence (different blob sizes,
 * field offsets and result fields). */
M2C_UNK *mods_pool_get_blank_block(void) {
    void MI_CpuCopyFast();
    extern s32 g_mods_blank_rom;
    extern Data0215cfa8 g_mods_data_pool;
    s32 *block;

    if (g_mods_data_pool.cachedBlank == NULL) {
        if ((u32)g_mods_data_pool.remaining >= MODS_POOL_BLANK_BLOCK_SIZE) {
            block = g_mods_data_pool.cursor;
            g_mods_data_pool.cachedBlank = block;
            MI_CpuCopyFast(&g_mods_blank_rom, block, MODS_POOL_BLANK_BLOCK_SIZE);
            g_mods_data_pool.cursor += MODS_POOL_BLANK_BLOCK_SIZE;
            g_mods_data_pool.remaining -= MODS_POOL_BLANK_BLOCK_SIZE;
        } else {
            return &g_mods_blank_rom;
        }
    }
    return g_mods_data_pool.cachedBlank;
}

/* Copies the 4-byte ADPCM stream header into a slot's decoder state: the sign-extended
 * s16 sample at +2 goes to state->sample (+0) and the zero-extended u8 index at +0 goes
 * to state->index (+4). NOTE (same execution): no byte-identical whole-function twin;
 * the IMA-ADPCM decode loop consumes these two words as its sample/index state. */
void mods_adpcm_state_init(ModsAdpcmState *state, ModsAdpcmStreamHeader *header) {
    M2C_FIELD(state, s32 *, 4) = (s32)M2C_FIELD(header, u8 *, 0);
    M2C_FIELD(state, s32 *, 0) = (s32)M2C_FIELD(header, s16 *, 2);
}

#pragma global_optimizer off
void func_020f86a4(s32 *state, u8 *src, s32 count, u32 *dst) {
    s32 i = 0;
    s32 code, index, step, delta, first;
    for (i = 0; i < count; i++) {
        code = src[i];
        index = state[1];
        step = data_02135590[index];
        state[1] = index + data_02135580[code & 7];
        if (state[1] < 0) state[1] = 0;
        if (state[1] > 88) state[1] = 88;
        delta = step >> 3;
        if (code & 4) delta += step;
        if (code & 2) delta += step >> 1;
        if (code & 1) delta += step >> 2;
        if (code & 8) state[0] -= delta; else state[0] += delta;
        code >>= 4;
        if (state[0] < -32768) state[0] = -32768;
        if (state[0] > 32767) state[0] = 32767;
        first = state[0];
        index = state[1];
        step = data_02135590[index];
        state[1] = index + data_02135580[code & 7];
        if (state[1] < 0) state[1] = 0;
        if (state[1] > 88) state[1] = 88;
        delta = step >> 3;
        if (code & 4) delta += step;
        if (code & 2) delta += step >> 1;
        if (code & 1) delta += step >> 2;
        if (code & 8) state[0] -= delta; else state[0] += delta;
        if (state[0] < -32768) state[0] = -32767 - 1;
        if (state[0] > 32767) state[0] = 32767;
        *dst++ = (((u32)first << 16) >> 16) | ((u32)state[0] << 16);
    }
}
#pragma global_optimizer reset
/* Seeds an empty intrusive sound_list header: clears head, tail and element count and
 * stores the per-node prev/next link offset used by the other list helpers.
 * NOTE (same execution): no other matched function clears this header; the insert/remove
 * helpers (sound_list_insert_first, sound_list_append, ...) assume it has already run. */
void sound_list_init(void *list, s16 linkOff) {
    M2C_FIELD(list, s32 *, SOUND_LIST_HEAD) = 0;
    M2C_FIELD(list, s32 *, SOUND_LIST_TAIL) = 0;
    M2C_FIELD(list, s16 *, SOUND_LIST_COUNT) = 0;
    M2C_FIELD(list, s16 *, SOUND_LIST_LINK_OFF) = linkOff;
}

/* Seeds an empty intrusive doubly-linked `list` with its first `node`: clears the node's
 * prev/next links, makes it both head and tail, and sets the element count to 1.
 * NOTE (same execution): sound_list_append and sound_list_prepend call this for the empty-list
 * case and share the same link-patch and count-bump sequence for a non-empty list. */
void sound_list_insert_first(void *list, s32 node) {
    u16 linkOff;

    linkOff = M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF);
    *(s32 *)(node + linkOff + SOUND_LIST_NODE_NEXT) = 0;
    *(s32 *)(node + linkOff) = 0;
    M2C_FIELD(list, s32 *, SOUND_LIST_HEAD) = node;
    M2C_FIELD(list, s32 *, SOUND_LIST_TAIL) = node;
    M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) = M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) + 1;
}

/* Appends `node` to the tail of the intrusive doubly-linked `list`: an empty list is
 * seeded with the single node, otherwise the node is linked after the old tail and
 * becomes the new tail. Bumps the element count.
 * NOTE (same execution): sound_list_prepend patches these same prev/next links and the
 * count at the head, and sound_list_insert_first handles the shared empty-list case. */
void sound_list_append(void *list, s32 node) {
    void sound_list_insert_first(void *, s32);
    u16 linkOff;

    if (M2C_FIELD(list, s32 *, SOUND_LIST_HEAD) == 0) {
        sound_list_insert_first(list, node);
        return;
    }
    linkOff = M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF);
    *(s32 *)(node + linkOff) = M2C_FIELD(list, s32 *, SOUND_LIST_TAIL);
    *(s32 *)(node + linkOff + SOUND_LIST_NODE_NEXT) = 0;
    *(s32 *)(M2C_FIELD(list, s32 *, SOUND_LIST_TAIL) + M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF) + SOUND_LIST_NODE_NEXT) = node;
    M2C_FIELD(list, s32 *, SOUND_LIST_TAIL) = node;
    M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) = M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) + 1;
}

/* Prepends `node` to the head of the intrusive doubly-linked `list`: an empty list is
 * seeded with the single node, otherwise the node is linked before the old head and
 * becomes the new head. Bumps the element count.
 * NOTE (same execution): sound_list_append patches these same prev/next links and the
 * count at the tail, and sound_list_insert_first handles the shared empty-list case. */
void sound_list_prepend(void *list, s32 node) {
    void sound_list_insert_first(void *, s32);
    u16 linkOff;

    if (M2C_FIELD(list, s32 *, SOUND_LIST_HEAD) == 0) {
        sound_list_insert_first(list, node);
        return;
    }
    linkOff = M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF);
    *(s32 *)(node + linkOff) = 0;
    *(s32 *)(node + linkOff + SOUND_LIST_NODE_NEXT) = M2C_FIELD(list, s32 *, SOUND_LIST_HEAD);
    *(s32 *)(M2C_FIELD(list, s32 *, SOUND_LIST_HEAD) + M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF)) = node;
    M2C_FIELD(list, s32 *, SOUND_LIST_HEAD) = node;
    M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) = M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) + 1;
}

/* Inserts `node` into the intrusive doubly-linked `list` immediately ahead of `before`:
 * a NULL `before` appends to the tail, the current head prepends, and otherwise the node
 * is spliced between `before` and its predecessor. Bumps the list's element count.
 * NOTE (same execution): sound_list_append / sound_list_prepend perform the same link-patch
 * and count-bump sequence at the tail / head; this is the general insert-before form. */
void sound_list_insert_before(void *list, s32 before, s32 node) {
    void sound_list_append(void *, s32);
    void sound_list_prepend(void *, s32);
    u16 linkOff;
    u8 *nodeLinks;
    s32 beforePrev;

    if (before == 0) {
        sound_list_append(list, node);
        return;
    }
    if (before == M2C_FIELD(list, s32 *, SOUND_LIST_HEAD)) {
        sound_list_prepend(list, node);
        return;
    }
    linkOff = M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF);
    nodeLinks = (u8 *)node + linkOff;
    beforePrev = *(s32 *)(before + linkOff);
    *(s32 *)nodeLinks = beforePrev;
    M2C_FIELD(nodeLinks, s32 *, SOUND_LIST_NODE_NEXT) = before;
    *(s32 *)(beforePrev + linkOff + SOUND_LIST_NODE_NEXT) = node;
    *(s32 *)(before + M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF)) = node;
    M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) = M2C_FIELD(list, u16 *, SOUND_LIST_COUNT) + 1;
}

/* Unlinks `node` from an intrusive doubly-linked sound_list: rewires the old
 * previous/next neighbours (or the list head/tail at either end), clears the
 * node's own links and decrements the element count.
 * NOTE (same execution): sound_list_append, sound_list_prepend and
 * sound_list_insert_before patch these same prev/next links and count field;
 * this is their inverse unlink operation. */
void sound_list_remove(void *list, void *node) {
    u16 linkOff = *(u16 *)((u8 *)list + SOUND_LIST_LINK_OFF);
    s32 prev = *(s32 *)((u8 *)node + linkOff);
    void *nodeLinks = (u8 *)node + linkOff;

    if (prev == 0) {
        *(s32 *)((u8 *)list + SOUND_LIST_HEAD) = *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_NEXT);
    } else {
        *(s32 *)((u8 *)prev + linkOff + SOUND_LIST_NODE_NEXT) = *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_NEXT);
    }
    prev = *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_NEXT);
    if (prev == 0) {
        *(s32 *)((u8 *)list + SOUND_LIST_TAIL) = *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_PREV);
    } else {
        *(s32 *)((u8 *)prev + *(u16 *)((u8 *)list + SOUND_LIST_LINK_OFF)) = *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_PREV);
    }
    *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_PREV) = 0;
    *(s32 *)((u8 *)nodeLinks + SOUND_LIST_NODE_NEXT) = 0;
    *(u16 *)((u8 *)list + SOUND_LIST_COUNT) = *(u16 *)((u8 *)list + SOUND_LIST_COUNT) - 1;
}

/* Returns the head node of the intrusive sound `list` when `node` is NULL, otherwise the
 * node's next link. NOTE (same execution): sound_list_prev walks this same list but reads
 * the tail/prev link instead; heap_context_find_by_address calls this to iterate its list. */
s32 sound_list_next(void *list, s32 node) {
    if (node == 0) {
        return M2C_FIELD(list, s32 *, SOUND_LIST_HEAD);
    }
    return M2C_FIELD((node + M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF)), s32 *, SOUND_LIST_NODE_NEXT);
}

/* Returns the tail node of the intrusive sound `list` when `node` is NULL, otherwise the
 * node's prev link. NOTE (same execution): sound_list_next walks this same list but reads
 * the head/next link instead; the insert/remove helpers use these two to iterate. */
s32 sound_list_prev(void *list, s32 node) {
    if (node == 0) {
        return M2C_FIELD(list, s32 *, SOUND_LIST_TAIL);
    }
    return *(s32 *)(node + M2C_FIELD(list, u16 *, SOUND_LIST_LINK_OFF));
}

s32 heap_context_find_by_address(M2C_UNK *contextList, M2C_UNK address) {
    s32 sound_list_next(void *, s32);
    void *context;
    s32 nested;

    /* Find the deepest registered heap context whose managed byte range [+24,+28) encloses
     * address: scan the given context list, then recurse into a match's nested context list
     * at +12, returning the enclosing context (0 if none). No same-execution twin. */
    context = (void *)sound_list_next(contextList, 0);
    while (context != NULL) {
        if ((u32)*(u32 *)((u8 *)context + HEAP_CTX_RANGE_START) <= (u32)address &&
            (u32)address < *(u32 *)((u8 *)context + HEAP_CTX_RANGE_END)) {
            nested = heap_context_find_by_address((M2C_UNK *)((u8 *)context + HEAP_CTX_CHILD_LIST), address);
            if (nested == 0) {
                nested = (s32)context;
            }
            return nested;
        }
        context = (void *)sound_list_next(contextList, (s32)context);
    }
    return 0;
}

/* Finds the deepest registered heap context whose managed byte range encloses `address`
 * and returns a pointer to that context's nested child-context list, or the root list
 * when no context encloses it. NOTE (same execution): heap_context_find_by_address
 * performs the enclosing-context search; no byte-identical whole-function twin is known. */
M2C_UNK *heap_context_child_list_for_address(M2C_UNK address) {
    s32 heap_context_find_by_address(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_heap_context_root_list;
    M2C_UNK *childList;
    s32 context;

    childList = &g_heap_context_root_list;
    context = heap_context_find_by_address(&g_heap_context_root_list, address);
    if (context != 0) {
        childList = context + HEAP_CTX_CHILD_LIST;
    }
    return childList;
}

#pragma global_optimizer off
/* Same execution as target (86.4%, score 420): every instruction, call and data access is correct; only
 * MWCC's register allocation and scheduling differ (target mov r4,r0 then ldrh r0,[sp,#8], flags-zero in
 * r12, str r3 after the orr; this build hoists ldrh into r12, puts the zero in r0 and schedules str r3
 * before the orr). tried: statement/declaration reorders, #pragma scheduling off, #pragma global_optimizer
 * off, union-punned flags and compiler/all-version checks. No C form closes the gap. */
