/* 71 functions from 0x020EEB1C to 0x020EFB00 (main), found by ds-decomp. */
#include "common.h"

#define RET_020EEDD4 void
RET_020EEDD4 array_free_items(void *);

void array_reserve_capacity();

/* Same execution as board_pos_list_push below: append the pair and bump the inline
 * count while count < 16, otherwise hand the pair to the overflow vector.
 * Here the inline array holds 2-byte pairs at +4 with the count at +36 and
 * the overflow vector at +40 (board_pos_list_push uses 8-byte pairs at +4,
 * count at +132 and the vector at +136). */
void pos_list_push(void *arg0, u8 *arg1) {
    struct Pair { u8 a; u8 b; };
    void pair_vec_push(void *, struct Pair);
    u32 count;
    struct Pair *arr;
    u8 a;

    count = *(u32 *)((u8 *)arg0 + 36);
    a = arg1[0];
    if (count < 16) {
        arr = (struct Pair *)((u8 *)arg0 + 4);
        arr[count].a = a;
        arr[count].b = arg1[1];
        *(u32 *)((u8 *)arg0 + 36) = *(u32 *)((u8 *)arg0 + 36) + 1;
    } else {
        pair_vec_push((u8 *)arg0 + 40, *(struct Pair *)arg1);
    }
}

/* Erases the pair at `index` from the hybrid pos_list: shift every later pair
 * down one slot with pos_list_shift, then drop the now-duplicated last pair
 * from the overflow pair_vec, or decrement the inline count when nothing
 * spilled. NOTE (same execution): array_u16_erase_at and array_s32_erase_at
 * use the same shift-then-drop removal on 2-/4-byte element arrays, and the
 * board_pos_list_* family is the 8-byte tagged-position variant. */
void pos_list_erase_at(void *list, s32 index) {
    s32 pos_list_count(void *);
    void pos_list_shift(M2C_UNK, s32, s32, s32);
    void pair_vec_take(void *, void *, s32);
    s32 removedPair;

    /* Remove the Vec2b pair at `index` from a pos_list: shift every later pair down one
     * slot, then drop the duplicated last pair from the overflow vector (or just
     * decrement the inline count when nothing spilled).  NOTE (same execution):
     * array_u16_erase_at and array_s32_erase_at erase an element with the same
     * shift-then-drop sequence on their 2-/4-byte element arrays. */
    pos_list_shift(list, index + 1, pos_list_count(list) - 1, -1);
    if (*(volatile s32 *)((u8 *)list + POS_LIST_OVERFLOW_COUNT)) {
        pair_vec_take(&removedPair, (u8 *)list + POS_LIST_OVERFLOW_VEC, *(s32 *)((u8 *)list + POS_LIST_OVERFLOW_COUNT) - 1);
    } else {
        *(s32 *)((u8 *)list + POS_LIST_INLINE_COUNT) -= 1;
    }
}

void pos_list_shift(M2C_UNK list, s32 from, s32 to, s32 delta) {
    s32 fromIdx;
    s32 toIdx;
    Vec2b *fwdSrc;
    Vec2b *fwdDst;
    Vec2b *backSrc;
    Vec2b *backDst;

    /* In-place shift of the Vec2b entries [from, to] by delta positions. The
     * traversal direction follows the shift so entries are never overwritten
     * before they are read; a negative delta walks forward, a non-negative one
     * walks backward. Used with delta -1 to erase an entry (see the caller,
     * pos_list_erase_at). Same algorithm as the s32-array shift int_vector_move_range,
     * which copies 4-byte words instead of these 2-byte pairs. */
    fromIdx = from;
    toIdx = to;
    if (delta < 0) {
        if (fromIdx > toIdx) {
            return;
        }
        do {
            fwdSrc = pos_list_get_ref(list, fromIdx);
            fwdDst = pos_list_get_ref(list, fromIdx + delta);
            fromIdx += 1;
            fwdDst->x = fwdSrc->x;
            fwdDst->y = fwdSrc->y;
        } while (fromIdx <= toIdx);
        return;
    }
    if (toIdx < fromIdx) {
        return;
    }
    do {
        backSrc = pos_list_get_ref(list, toIdx);
        backDst = pos_list_get_ref(list, toIdx + delta);
        toIdx -= 1;
        backDst->x = backSrc->x;
        backDst->y = backSrc->y;
    } while (toIdx >= fromIdx);
}

/* Constructs a stack board-position list: installs the vtable, default-constructs
 * the 16 inline 8-byte ByteBoardPos slots (vector2u8 ctor/dtor) at +4, zeroes the
 * inline count, and initialises the overflow array_vector2u8 with `autoShrink`.
 * NOTE (same execution): skirmish_selection_window_copy_construct builds the same
 * cxx_construct_array layout, and the matching destructors are
 * stack_pos_list_destructor/_01. */
void *stack_pos_list_init(void *list, s32 autoShrink) {
    void array_vector2u8_init(void *, s32, s32);
    s32 cxx_construct_array(void *, s32, s32, M2C_UNK *, M2C_UNK *);
    extern M2C_UNK stack_pos_list_vtable;
    extern M2C_UNK vector2u8_slot_00;
    extern M2C_UNK vector2u8_init;

    M2C_FIELD(list, M2C_UNK *, 0) = &stack_pos_list_vtable;
    cxx_construct_array(list + STACK_POS_LIST_INLINE_BASE, STACK_POS_LIST_INLINE_CAP, ARRAY_VECTOR2U8_ENTRY_SIZE, &vector2u8_init, &vector2u8_slot_00);
    M2C_FIELD(list, s32 *, STACK_POS_LIST_COUNT) = 0;
    array_vector2u8_init(list + STACK_POS_LIST_OVERFLOW_VEC, autoShrink, 0);
    return list;
}

s32 stack_pos_list_destructor(s32 list) {
    M2C_UNK array_vector2u8_slot_00(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK vector2u8_slot_00;

    /* Ordinary destructor (vtable slot 0 of stack_pos_list_vtable): destroy the
     * overflow vector at STACK_POS_LIST_OVERFLOW_VEC and the
     * STACK_POS_LIST_INLINE_CAP inline ARRAY_VECTOR2U8_ENTRY_SIZE-byte entries at
     * STACK_POS_LIST_INLINE_BASE, then return the object. NOTE (same execution):
     * stack_pos_list_deleting_destructor (slot 1) runs the identical teardown plus
     * a trailing effect_free; no other byte-identical twin is known. */
    array_vector2u8_slot_00(list + STACK_POS_LIST_OVERFLOW_VEC);
    cxx_destroy_array(list + STACK_POS_LIST_INLINE_BASE, STACK_POS_LIST_INLINE_CAP, ARRAY_VECTOR2U8_ENTRY_SIZE, &vector2u8_slot_00);
    return list;
}

s32 stack_pos_list_deleting_destructor(s32 effect) {
    M2C_UNK array_vector2u8_slot_00(s32);
    M2C_UNK cxx_destroy_array(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    M2C_UNK effect_free(s32);
    extern M2C_UNK vector2u8_slot_00;

    /* Deleting destructor (vtable slot 1 of stack_pos_list_vtable): destroy the
     * overflow vector at +136 and the 16 inline 8-byte ByteBoardPos entries at
     * +4, then free the effect block itself. NOTE (same execution): vtable slot 0,
     * stack_pos_list_destructor, runs the identical teardown without the
     * trailing effect_free. */
    array_vector2u8_slot_00(effect + STACK_POS_LIST_OVERFLOW_VEC);
    cxx_destroy_array(effect + STACK_POS_LIST_INLINE_BASE, STACK_POS_LIST_INLINE_CAP, ARRAY_VECTOR2U8_ENTRY_SIZE, &vector2u8_slot_00);
    effect_free(effect);
    return effect;
}

/* Return 1 when the tagged board position `pos` (tile x/y at +4/+5) matches one of
 * the 16 inline 8-byte entries of a stack_pos_list_init `list`; 0 otherwise. Only
 * the inline run (count at +132) is searched, never the overflow vector.
 * NOTE (same execution): array_vector2u8_contains and array_vector2u8_index_of scan
 * an 8-byte board-position vector with the same +4/+5 x/y byte comparison. */
s32 stack_pos_list_contains(void *list, void *pos) {
    u32 i = 0;

    #pragma opt_strength_reduction off
    if (i < *(volatile u32 *)((u8 *)list + STACK_POS_LIST_COUNT)) {
        do {
            u8 *entry = (u8 *)list + i * ARRAY_VECTOR2U8_ENTRY_SIZE;
            if (entry[STACK_POS_LIST_INLINE_BASE + BOARD_POS_X] == ((u8 *)pos)[BOARD_POS_X] &&
                entry[STACK_POS_LIST_INLINE_BASE + BOARD_POS_Y] == ((u8 *)pos)[BOARD_POS_Y]) {
                return 1;
            }
            i++;
        } while (i < *(volatile u32 *)((u8 *)list + STACK_POS_LIST_COUNT));
    }
    return 0;
}

/* Return the total number of tagged board positions in a stack board-position list:
 * the live inline count plus the count of spilled entries in the overflow vector.
 * NOTE (same execution): pos_list_count adds its own inline and overflow counts
 * with the same two-load-then-add shape. */
s32 board_pos_list_count(void *list) {
    return M2C_FIELD(list, s32 *, STACK_POS_LIST_COUNT) + M2C_FIELD(list, s32 *, STACK_POS_LIST_OVERFLOW_VEC + ARRAY_VECTOR2U8_COUNT);
}

/* Return a writable reference to the 8-byte ByteBoardPos entry at `index` in a
 * stack board-position list (alias stack_pos_list_get_ref): entries below the
 * inline count live in the fixed array at STACK_POS_LIST_INLINE_BASE, the rest
 * in the overflow vector's data array. NOTE (same execution):
 * board_pos_list_get_ref and pos_list_get_ref map an index across the same
 * inline/spilled runs with the same 8-byte elements. */
void *func_020ef4b4(void *list, s32 index) {
    s32 inlineCount;

    inlineCount = M2C_FIELD(list, s32 *, STACK_POS_LIST_COUNT);
    if (index < inlineCount) {
        return list + STACK_POS_LIST_INLINE_BASE + (index * ARRAY_VECTOR2U8_ENTRY_SIZE);
    }
    return M2C_FIELD(list, s32 *, STACK_POS_LIST_OVERFLOW_VEC + ARRAY_VECTOR2U8_LIST) + ((index - inlineCount) * ARRAY_VECTOR2U8_ENTRY_SIZE);
}

void *board_pos_list_get_ref(void *list, s32 index) {
    s32 inlineCount;

    /* Return a pointer to the 8-byte board-position entry at `index` in the hybrid
     * stack board-position list: inline slots start at +4 while index < inline count
     * (+132), otherwise it indexes the overflow array_vector2u8's data pointer (+140).
     * NOTE (same execution): pos_list_get_ref and func_020ef4b4
     * (stack_pos_list_get_ref) have this exact body. */
    inlineCount = M2C_FIELD(list, s32 *, STACK_POS_LIST_COUNT);
    if (index < inlineCount) {
        return list + STACK_POS_LIST_INLINE_BASE + (index * ARRAY_VECTOR2U8_ENTRY_SIZE);
    }
    return M2C_FIELD(list, s32 *, STACK_POS_LIST_OVERFLOW_VEC + ARRAY_VECTOR2U8_LIST) + ((index - inlineCount) * ARRAY_VECTOR2U8_ENTRY_SIZE);
}

/* Zero a stack board-position list's inline count and clear its overflow vector
 * only when spilled entries exist (the vector's count at +144 is nonzero).
 * NOTE (same execution): pos_list_clear (src/auto/main_020EEB1C.c) is this same
 * guarded clear on the entity-ref pair list (count +36, overflow count +48,
 * vector +40), and board_pos_list_clear below is the unguarded twin that always
 * resets the vector without freeing its items. */
void board_pos_list_clear_guarded(void *list) {
    void array_vector2u8_clear(void *);

    M2C_FIELD(list, s32 *, STACK_POS_LIST_COUNT) = 0;
    if (M2C_FIELD(list, s32 *, STACK_POS_LIST_OVERFLOW_VEC + ARRAY_VECTOR2U8_COUNT) == 0) {
        return;
    }
    array_vector2u8_clear(list + STACK_POS_LIST_OVERFLOW_VEC);
}

/* Clear a stack board-position list without freeing its spilled entries: zero
 * the inline count and reset the overflow vector's count. NOTE (same execution):
 * board_pos_list_clear_guarded zeroes the same inline count but clears the
 * overflow vector only when entries actually spilled. */
void board_pos_list_clear(void *list) {
    M2C_UNK array_vector2u8_reset_count(void *);
    M2C_FIELD(list, s32 *, STACK_POS_LIST_COUNT) = 0;
    array_vector2u8_reset_count(list + STACK_POS_LIST_OVERFLOW_VEC);
}

/* Append a tagged board position to a stack board-position list. While the 16
 * inline entries have room, copy the x/y bytes into the next slot and bump the
 * inline count; otherwise copy the position into a scratch entry and push it
 * into the overflow array_vector2u8. NOTE (same execution): pos_list_push above
 * appends-or-forwards 2-byte pairs with the same body (count +36, vector +40). */
void board_pos_list_push(void *list, void *pos) {
    void array_vector2u8_push_board_pos(void *, void *);
    void copy_byte_board_pos(void *);
    u8 posCopy[ARRAY_VECTOR2U8_ENTRY_SIZE];
    u32 inlineCount;
    u8 *slot;

    inlineCount = *(u32 *)((u8 *)list + STACK_POS_LIST_COUNT);
    if (inlineCount < STACK_POS_LIST_INLINE_CAP) {
        slot = (u8 *)list + STACK_POS_LIST_INLINE_BASE + inlineCount * ARRAY_VECTOR2U8_ENTRY_SIZE;
        slot[BOARD_POS_X] = *(u8 *)((u8 *)pos + BOARD_POS_X);
        slot[BOARD_POS_Y] = *(u8 *)((u8 *)pos + BOARD_POS_Y);
        *(u32 *)((u8 *)list + STACK_POS_LIST_COUNT) = *(u32 *)((u8 *)list + STACK_POS_LIST_COUNT) + 1;
        return;
    }
    copy_byte_board_pos(posCopy);
    array_vector2u8_push_board_pos((u8 *)list + STACK_POS_LIST_OVERFLOW_VEC, posCopy);
}

s32 crc32_context_hash_bytes(s32 ctxAddr, M2C_UNK buf, M2C_UNK len) {
    M2C_UNK crc32_update_bytes(s32, M2C_UNK, M2C_UNK);

    /* Seed the caller's Crc32Context, fold len bytes of buf into it with
     * crc32_update_bytes, and return the context address. NOTE (same execution):
     * message_effect_list_init and text_crc32_hash seed the same context and
     * return it too, but fold NUL-terminated text with crc32_update_string
     * instead of a fixed-length buffer. */
    crc32_context_init();
    crc32_update_bytes(ctxAddr, buf, len);
    return ctxAddr;
}

s32 message_effect_list_init(s32 ctxAddr, M2C_UNK text) {
    M2C_UNK crc32_update_string(s32, M2C_UNK);

    /* Seed the Crc32Context at ctxAddr from the NUL-terminated message-effect text
     * and return the context address.  NOTE (same execution): crc32_context_hash_bytes
     * and text_crc32_hash run the same seed-context-then-fold-then-return skeleton,
     * folding a fixed-length buffer / a text handle instead of a raw string. */
    crc32_context_init();
    crc32_update_string(ctxAddr, text);
    return ctxAddr;
}

/* Seeds the CRC-32 context at `ctxAddr`, folds the NUL-terminated data of text
 * handle `text` into it, and returns `ctxAddr`.  Menu row setters call this and
 * cache the complement of the resulting crc in g_menu_row_text_hashes.
 * NOTE (same execution): message_effect_list_init runs the same
 * seed-context-then-fold-string-then-return-ctx skeleton, skipping only the
 * text_get_data lookup that turns this function's text handle into a string. */
s32 text_crc32_hash(s32 ctxAddr, M2C_UNK text) {
    s32 text_get_data(M2C_UNK);
    crc32_context_init();
    crc32_update_string(ctxAddr, text_get_data(text));
    return ctxAddr;
}

/* Seeds the Crc32Context at ctxAddr (count 0, crc ~0) and returns ctxAddr, so a
 * caller can build a temporary hash before folding text into it.
 * NOTE (same execution): crc32_context_hash_bytes, message_effect_list_init and
 * text_crc32_hash seed the same context and return the same address; they only
 * add a crc32_update_bytes / crc32_update_string fold between the two steps. */
s32 crc32_context_begin(s32 ctxAddr) {
    M2C_UNK crc32_context_init();
    crc32_context_init();
    return ctxAddr;
}

M2C_UNK crc32_context_init(Crc32Context *ctx) {
    /* Seed a CRC-32 context: zero the folded byte count and set the running crc
     * to the standard 0xFFFFFFFF initial value. NOTE (same execution):
     * crc32_context_begin only calls this seed step and returns the context,
     * while crc32_context_hash_bytes, message_effect_list_init and
     * text_crc32_hash seed with it before folding data into the context. */
    ctx->count = 0;
    ctx->crc = -1;
}

/* Build the reflected CRC-32 lookup table once at startup: g_crc32_table holds
 * 256 u32 entries, entry i being the CRC-32 of the single byte i under the
 * standard 0xEDB88320 polynomial. The incremental checksum helpers consume it.
 * NOTE (same execution): crc32_update_bytes and crc32_update_string fold data with this
 * table using the same reflected step `(crc >> 8) ^ table[(crc & 255) ^ byte]`;
 * each table entry is the 8-step polynomial fold spelled out in the inner loop. */
void crc32_table_init(void) {
    void *effect_alloc(u32, M2C_UNK *, s32);
    extern u32 *g_crc32_table;
    extern M2C_UNK g_crc32_table_alloc_tag;
    u32 entry;
    u32 index;
    s32 bit;

    if (g_crc32_table != 0) {
        return;
    }
    g_crc32_table = (u32 *) effect_alloc(CRC32_TABLE_BYTES, &g_crc32_table_alloc_tag, CRC32_TABLE_ALLOC_SITE);
    index = 0;
    do {
        entry = index;
        bit = CRC32_TABLE_BITS;
        do {
            if ((entry & 1) == 1) {
                entry = CRC32_POLYNOMIAL ^ (entry >> 1);
            } else {
                entry >>= 1;
            }
            bit--;
        } while (0 < bit);
        g_crc32_table[index] = entry;
        index++;
    } while (index < CRC32_TABLE_ENTRIES);
}

s32 crc32_update_bytes(s32 ctxAddr, M2C_UNK buf, M2C_UNK len) {
    extern u32 *g_crc32_table;
    s32 i = 0;
    u8 byte;
    u32 crc;
    u32 newCrc;
    u32 tableIndex;

    /* Fold len bytes of buf into the reflected CRC-32 state at ctxAddr (byte count
     * at +0, running crc at +4), one byte at a time through g_crc32_table, then
     * return the final complement. NOTE (same execution): crc32_update_string folds
     * NUL-terminated text with the identical reflected step, stopping at the first
     * zero byte instead of after a fixed byte count. */
    if ((s32)len > 0) {
        do {
            crc = *(u32 *)(ctxAddr + 4);
            byte = ((u8 *)buf)[i];
            tableIndex = (crc & 255) ^ byte;
            newCrc = (crc >> 8) ^ g_crc32_table[(u8)tableIndex];
            i++;
            *(u32 *)(ctxAddr + 4) = newCrc;
            *(u32 *)ctxAddr = *(u32 *)ctxAddr + 1;
        } while (i < (s32)len);
    }

    return ~*(u32 *)(ctxAddr + 4);
}

s32 crc32_update_string(s32 ctxAddr, M2C_UNK text) {
    extern u32 *g_crc32_table;
    Crc32Context *ctx = (Crc32Context *)ctxAddr;
    s8 *p = (s8 *)text;
    s8 ch;
    u32 crc;

    /* Fold NUL-terminated text into the reflected CRC-32 state at ctxAddr (byte count
     * at +0, running crc at +4), one byte at a time through g_crc32_table, then
     * return the final complement. NOTE (same execution): crc32_update_bytes folds
     * a fixed-length buffer with the identical reflected step, stopping after len
     * bytes instead of at the first NUL. */
    if (p != 0 && (ch = *p) != 0) {
        do {
            crc = ctx->crc;
            ctx->crc = (crc >> 8) ^ g_crc32_table[(u8)((crc & 255) ^ ch)];
            ctx->count = ctx->count + 1;
            ch = *++p;
        } while (ch != 0);
    }
    return ~ctx->crc;
}

/* Copies one CRC-32 context's state into another: the folded byte count at +0 and
 * the running crc at +4. NOTE (same execution): crc32_context_init seeds the same
 * two fields and crc32_context_equal compares them; no byte-identical twin of this
 * two-word copy is known. */
void crc32_context_copy(Crc32Context *dst, Crc32Context *src) {
    dst->count = src->count;
    dst->crc = src->crc;
}

s32 crc32_context_equal(Crc32Context *a, Crc32Context *b) {
    /* Return 1 when both CRC-32 contexts hold the same state (byte count at +0,
     * running crc at +4), else 0. NOTE (same execution): fx_angle_equal compares
     * its two cells with the same &&-guarded return-1/return-0 shape. */
    if ((a->count == b->count) && (a->crc == b->crc)) {
        return 1;
    }
    return 0;
}

/* Return 1 when the two CRC-32 text hashes differ, else 0: negate crc32_context_equal
 * so text widgets can skip redraw when the cached hash at TEXT_WIDGET_TEXT_HASH still
 * matches. NOTE (same execution): fx_not_equal has the same negate-an-equality-test
 * purpose and return-1/return-0 convention, but compares its cells inline instead of
 * calling a shared predicate. */
s32 crc32_context_not_equal(Crc32Context *a, Crc32Context *b) {
    s32 crc32_context_equal(Crc32Context *, Crc32Context *);
    if (crc32_context_equal(a, b) == 0) {
        return 1;
    }
    return 0;
}

void d_list_init(void *list) {
    /* Initialise an intrusive doubly-linked d_list head: install g_d_list_vtable
     * at +0, then clear the first (+4), last (+8) and count (+12) fields.
     * NOTE (same execution): s_list_init installs g_s_list_vtable and zeroes the
     * same +4/+8/+12 links and count on a singly-linked s_list head. */
    extern M2C_UNK data_0214fb68;
    M2C_FIELD(list, M2C_UNK **, 0) = &g_d_list_vtable;
    M2C_FIELD(list, s32 *, D_LIST_FIRST) = 0;
    M2C_FIELD(list, s32 *, D_LIST_LAST) = 0;
    M2C_FIELD(list, s32 *, D_LIST_COUNT) = 0;
}

/* No-op vtable slot 00 for a d_list head: the ordinary (non-deleting) destructor
 * releases nothing, because the list head owns only its own link fields. The
 * matching d_list_effect_delete (slot 01) frees the head block itself.
 * NOTE (same execution): byte-identical to every other empty vtable slot_00
 * no-op; only the deleting destructor beside it does work. */
void d_list_destructor(void) {
}

/* Deleting destructor (vtable slot 01) for an intrusive doubly-linked d_list head:
 * free the list block through effect_free (still left in r0) and return that same
 * pointer in r0 (C++ deleting-dtor convention); slot_00 is the matching no-op.
 * NOTE (same execution): byte-identical to unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and the other free-then-return slot_01 handlers. */
s32 d_list_effect_delete(s32 list) {
    M2C_UNK effect_free();
    effect_free();
    return list;
}

/* Return 1 when the intrusive doubly-linked list `list` contains the exact node
 * pointer `node` in its next-link chain (list head at D_LIST_FIRST, node links at
 * D_LIST_NODE_NEXT); 0 otherwise. NOTE: command_has_action_id walks the same
 * next-link chain but compares a node field instead of the pointer itself. */
s32 d_list_contains(void *list, void *node) {
    s32 result = 0;
    void *cur = M2C_FIELD(list, void **, D_LIST_FIRST);

    while (cur != NULL) {
        if (cur == node) {
            result = 1;
            break;
        }
        cur = M2C_FIELD(cur, void **, D_LIST_NODE_NEXT);
    }
    return result;
}

M2C_UNK d_list_push_back(void *list, void *node) {
    /* Append node to the tail of an intrusive doubly-linked d_list: initialise its
     * next/prev links, link it after the old tail (or make it head and tail when the
     * list is empty), then bump the element count. Same execution as func_020efa30,
     * the +0/+4/+8 compact-list push-back twin. */
    if (M2C_FIELD(list, void **, D_LIST_FIRST) == NULL) {
        M2C_FIELD(node, void **, D_LIST_NODE_NEXT) = NULL;
        M2C_FIELD(node, void **, D_LIST_NODE_PREV) = NULL;
        M2C_FIELD(list, void **, D_LIST_LAST) = node;
        M2C_FIELD(list, void **, D_LIST_FIRST) = node;
    } else {
        M2C_FIELD(M2C_FIELD(list, void **, D_LIST_LAST), void **, D_LIST_NODE_NEXT) = node;
        M2C_FIELD(node, void **, D_LIST_NODE_NEXT) = NULL;
        M2C_FIELD(node, void **, D_LIST_NODE_PREV) = M2C_FIELD(list, void **, D_LIST_LAST);
        M2C_FIELD(list, void **, D_LIST_LAST) = node;
    }
    M2C_FIELD(list, s32 *, D_LIST_COUNT) += 1;
}

/* Prepends node to an intrusive doubly-linked d_list: clear the node's links,
 * point the old first node back at it (or make it the tail when the list is
 * empty), install it as the new head and bump the element count.
 * NOTE (same execution): d_list_push_back uses the same empty/nonempty split
 * and count bump at the tail; only the links written differ. */
void d_list_push_front(void *list, void *node) {
    void *oldFirst;

    oldFirst = M2C_FIELD(list, void **, D_LIST_FIRST);
    if (oldFirst == NULL) {
        M2C_FIELD(node, void **, D_LIST_NODE_NEXT) = NULL;
        M2C_FIELD(node, s32 *, D_LIST_NODE_PREV) = 0;
        M2C_FIELD(list, void **, D_LIST_LAST) = node;
    } else {
        M2C_FIELD(oldFirst, void **, D_LIST_NODE_PREV) = node;
        M2C_FIELD(node, s32 *, D_LIST_NODE_PREV) = 0;
        M2C_FIELD(node, void **, D_LIST_NODE_NEXT) = (void *) M2C_FIELD(list, void **, D_LIST_FIRST);
    }
    M2C_FIELD(list, void **, D_LIST_FIRST) = node;
    M2C_FIELD(list, s32 *, D_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, D_LIST_COUNT) + 1);
}

void *d_list_pop_back(void *list) {
    /* Unlink and return the last node of an intrusive doubly-linked d_list: when the
     * list holds a single node clear both head and tail, otherwise walk back to the
     * removed node's prev link and clear that predecessor's next link; then clear the
     * removed node's own links, decrement the element count and return the node.
     * NOTE (same execution): d_list_pop_front, c_list_pop_front and s_list_pop_front /
     * func_020f16c4 pop the opposite end with the same unlink / fix-end / decrement
     * sequence; fx_child_list_pop_back is the +0/+4 link twin. */
    void *first = M2C_FIELD(list, void **, D_LIST_FIRST);
    void *last = M2C_FIELD(list, void **, D_LIST_LAST);

    if (first == last) {
        M2C_FIELD(list, void **, D_LIST_LAST) = 0;
        M2C_FIELD(list, void **, D_LIST_FIRST) = 0;
    } else {
        void *prev = M2C_FIELD(last, void **, D_LIST_NODE_PREV);
        M2C_FIELD(list, void **, D_LIST_LAST) = prev;
        M2C_FIELD(prev, void **, D_LIST_NODE_NEXT) = 0;
    }
    M2C_FIELD(last, void **, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(last, void **, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(list, s32 *, D_LIST_COUNT) = M2C_FIELD(list, s32 *, D_LIST_COUNT) - 1;
    return last;
}

void *d_list_pop_front(void *list) {
    /* Unlink and return the first node of an intrusive doubly-linked d_list: when the
     * list holds a single node clear both head and tail, otherwise advance the head to
     * the removed node's next link and clear that successor's prev link; then clear the
     * removed node's own links, decrement the element count and return the node.
     * NOTE (same execution): c_list_pop_front (the compact +0/+4/+8 list) and
     * s_list_pop_front / func_020f16c4 (the singly-linked +4/+8/+12 list) pop the head
     * with the same unlink / fix-tail / decrement sequence; d_list_pop_back is the
     * tail-popping sibling. */
    void *first = M2C_FIELD(list, void **, D_LIST_FIRST);
    void *last = M2C_FIELD(list, void **, D_LIST_LAST);

    if (first == last) {
        M2C_FIELD(list, void **, D_LIST_LAST) = 0;
        M2C_FIELD(list, void **, D_LIST_FIRST) = 0;
    } else {
        void *next = M2C_FIELD(first, void **, D_LIST_NODE_NEXT);
        M2C_FIELD(list, void **, D_LIST_FIRST) = next;
        M2C_FIELD(next, void **, D_LIST_NODE_PREV) = 0;
    }
    M2C_FIELD(first, void **, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(first, void **, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(list, s32 *, D_LIST_COUNT) = M2C_FIELD(list, s32 *, D_LIST_COUNT) - 1;
    return first;
}

void d_list_insert_after(void *list, void *node, void *after) {
    /* Insert `node` immediately after `after` in the intrusive doubly-linked d_list
     * (list first +4, last +8, count +12; node next +4, prev +8). If `after` has no
     * successor it is the tail, so appending reduces to d_list_push_back; otherwise
     * splice node between after and its former next, then bump the element count.
     * NOTE (same execution): d_list_push_back handles the tail/empty case, and the
     * timer_insert_by_time caller uses this splice to keep timers time-ordered. */
    M2C_UNK d_list_push_back(void *, void *);
    void *next;

    next = M2C_FIELD(after, void **, D_LIST_NODE_NEXT);
    if (next == NULL) {
        d_list_push_back(list, node);
        return;
    }
    M2C_FIELD(node, void **, D_LIST_NODE_NEXT) = next;
    M2C_FIELD(after, void **, D_LIST_NODE_NEXT) = node;
    M2C_FIELD(node, void **, D_LIST_NODE_PREV) = after;
    M2C_FIELD(next, void **, D_LIST_NODE_PREV) = node;
    M2C_FIELD(list, s32 *, D_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, D_LIST_COUNT) + 1);
}

/* Unlink the intrusive node `node` from the doubly-linked list `list`
 * (head: first +4, last +8, count +12; node: next +4, prev +8), repairing the
 * neighbouring links or the list ends, then clear the node's links, decrement
 * the count and return the removed node.
 * NOTE (same execution): func_020efb00 unlinks a node with the identical algorithm
 * (its links live at +0/+4 instead of +4/+8); d_list_pop_front, c_list_pop_front,
 * fx_child_list_pop_back and d_list_pop_back are the fixed-end pop variants of the same
 * unlink-and-decrement sequence. */
void *d_list_remove(void *list, void *node) {
    void *prev;
    void *next;

    prev = M2C_FIELD(node, void **, D_LIST_NODE_PREV);
    next = M2C_FIELD(node, void **, D_LIST_NODE_NEXT);
    if (prev == 0) {
        if (next == 0) {
            M2C_FIELD(list, void **, D_LIST_LAST) = 0;
            M2C_FIELD(list, void **, D_LIST_FIRST) = 0;
        } else {
            void *newFirst = M2C_FIELD(list, void **, D_LIST_FIRST);
            newFirst = M2C_FIELD(newFirst, void **, D_LIST_NODE_NEXT);
            M2C_FIELD(list, void **, D_LIST_FIRST) = newFirst;
            M2C_FIELD(newFirst, void **, D_LIST_NODE_PREV) = 0;
        }
    } else if (next == 0) {
        if (prev == 0) {
            M2C_FIELD(list, void **, D_LIST_LAST) = 0;
            M2C_FIELD(list, void **, D_LIST_FIRST) = 0;
        } else {
            void *newLast = M2C_FIELD(M2C_FIELD(list, void **, D_LIST_LAST), void **, D_LIST_NODE_PREV);
            M2C_FIELD(list, void **, D_LIST_LAST) = newLast;
            M2C_FIELD(newLast, void **, D_LIST_NODE_NEXT) = 0;
        }
    } else {
        M2C_FIELD(prev, void **, D_LIST_NODE_NEXT) = next;
        M2C_FIELD(next, void **, D_LIST_NODE_PREV) = prev;
    }
    M2C_FIELD(node, void **, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(node, void **, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(list, s32 *, D_LIST_COUNT) = M2C_FIELD(list, s32 *, D_LIST_COUNT) - 1;
    return node;
}

s32 d_list_is_empty(void *list) {
    /* Return 1 when the intrusive d_list `list` has no nodes: its element count
     * at D_LIST_COUNT (+12) is zero. NOTE (same execution): c_list_is_empty,
     * pair_vec_is_empty and int_vector_is_empty run this same count==0 test on
     * other container layouts, compiling to the same instruction shape. */
    if (M2C_FIELD(list, s32 *, D_LIST_COUNT) == 0) {
        return 1;
    }
    return 0;
}

void c_list_init(void *list) {
    /* Initialise an empty compact intrusive list: NULL head/tail and a zero count
     * in the 12-byte c_list header at +0/+4/+8. NOTE (same execution):
     * s_list_clear zeroes the same three words on its list layout and compiles to
     * byte-identical code. */
    M2C_FIELD(list, s32 *, C_LIST_HEAD) = 0;
    M2C_FIELD(list, s32 *, C_LIST_TAIL) = 0;
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = 0;
}

void fx_child_list_destroy(void) {
    /* Deliberate no-op destructor used as a cleanup callback (register_cleanup)
     * for child lists whose nodes are owned and freed elsewhere; callers still
     * pass the list address, which this function ignores.
     * SAME EXECUTION as an empty function: just `bx lr`, like noop_destructor. */
}

void c_list_push_back(void *list, void *node) {
    /* Append `node` at the tail of the compact intrusive doubly-linked list
     * `list`.  An empty list gets `node` as both head and tail with both of its
     * links cleared; otherwise the old tail's next pointer is set to `node`,
     * `node->prev` is set to that old tail, and the tail advances to `node`.
     * The element count at +8 is then incremented.
     * NOTE (same execution): d_list_push_back wires the same links on the
     * +4/+8 d_list layout; c_list_pop_front and fx_child_list_pop_back are the
     * matching removals on this +0/+4/+8 c_list layout. */
    if (M2C_FIELD(list, void **, C_LIST_HEAD) == NULL) {
        M2C_FIELD(node, void **, C_LIST_NODE_NEXT) = NULL;
        M2C_FIELD(node, void **, C_LIST_NODE_PREV) = NULL;
        M2C_FIELD(list, void **, C_LIST_TAIL) = node;
        M2C_FIELD(list, void **, C_LIST_HEAD) = node;
    } else {
        *M2C_FIELD(list, void ***, C_LIST_TAIL) = node;
        M2C_FIELD(node, void **, C_LIST_NODE_NEXT) = NULL;
        M2C_FIELD(node, void **, C_LIST_NODE_PREV) = (void *) M2C_FIELD(list, void **, C_LIST_TAIL);
        M2C_FIELD(list, void **, C_LIST_TAIL) = node;
    }
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = (s32) (M2C_FIELD(list, s32 *, C_LIST_COUNT) + 1);
}

/* Pop and return the tail node of a compact intrusive doubly-linked child-effect
 * list (head +0, tail +4, count +8; node next +0, prev +4). When the tail is the
 * only node the list becomes empty; otherwise the tail retreats to its previous
 * node and that node's next link is cleared. The removed node's links are cleared
 * and the element count is decremented.
 * NOTE (same execution): c_list_pop_front, d_list_pop_front and d_list_pop_back
 * run the same unlink / fix-end / clear-links / decrement sequence on their
 * respective intrusive-list layouts. */
void *fx_child_list_pop_back(void *list) {
    void *head = M2C_FIELD(list, void **, C_LIST_HEAD);
    void *tail = M2C_FIELD(list, void **, C_LIST_TAIL);

    if (head == tail) {
        M2C_FIELD(list, void **, C_LIST_TAIL) = NULL;
        M2C_FIELD(list, void **, C_LIST_HEAD) = NULL;
    } else {
        void *prev = M2C_FIELD(tail, void **, C_LIST_NODE_PREV);
        M2C_FIELD(list, void **, C_LIST_TAIL) = prev;
        M2C_FIELD(prev, void **, C_LIST_NODE_NEXT) = NULL;
    }
    M2C_FIELD(tail, void **, C_LIST_NODE_NEXT) = NULL;
    M2C_FIELD(tail, void **, C_LIST_NODE_PREV) = NULL;
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = M2C_FIELD(list, s32 *, C_LIST_COUNT) - 1;
    return tail;
}

void *c_list_pop_front(void *list) {
    /* Pop and return the front node of a compact intrusive doubly-linked c_list
     * (head +0, tail +4, count +8; node next +0, prev +4). If the head is also the
     * tail the list becomes empty; otherwise the head advances to its next node and
     * that new head's prev link is cleared. The removed node's links are cleared and
     * the element count is decremented.
     * NOTE (same execution): d_list_pop_front runs the identical unlink/fix-tail/
     * decrement sequence on the +4/+8 d_list layout, and fx_child_list_pop_back and
     * d_list_pop_back are the corresponding pop-back variants. */
    void *head = M2C_FIELD(list, void **, C_LIST_HEAD);
    void *tail = M2C_FIELD(list, void **, C_LIST_TAIL);

    if (head == tail) {
        M2C_FIELD(list, void **, C_LIST_TAIL) = NULL;
        M2C_FIELD(list, void **, C_LIST_HEAD) = NULL;
    } else {
        void *next = M2C_FIELD(head, void **, C_LIST_NODE_NEXT);
        M2C_FIELD(list, void **, C_LIST_HEAD) = next;
        M2C_FIELD(next, void **, C_LIST_NODE_PREV) = NULL;
    }
    M2C_FIELD(head, void **, C_LIST_NODE_NEXT) = NULL;
    M2C_FIELD(head, void **, C_LIST_NODE_PREV) = NULL;
    M2C_FIELD(list, s32 *, C_LIST_COUNT) = M2C_FIELD(list, s32 *, C_LIST_COUNT) - 1;
    return head;
}

