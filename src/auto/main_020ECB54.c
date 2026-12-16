/* 59 functions from 0x020ECB54 to 0x020EDB50 (main), found by ds-decomp. */
/* Dynamic array/vector classes: 2-byte pair vectors, 20-byte record vectors and byte vectors with insert, remove, find and growth logic. */
#include "common.h"

/* memmove-style shifter for a 2-byte pair vector: shifts the inclusive pair
 * range [start, end] of `vec` by `delta` slots, copying back-to-front for a
 * non-negative delta and front-to-back for a negative one so that overlapping
 * ranges are safe.  Same execution as func_020ecf98 and pair_vector_b_move_range. */
void func_020ecb54(GrowableArray *vec, s32 start, s32 end, s32 delta) {
    u8 *src;
    u8 *dst;
    s32 n;
    s32 base;
    if (M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) <= 1)
        return;
    base = M2C_FIELD(vec, s32 *, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = (u8 *)(base + end * PAIR_VECTOR_ENTRY_SIZE);
        dst = (u8 *)(base + (end + delta) * PAIR_VECTOR_ENTRY_SIZE);
        for (n = end - start; n >= 0; n--) {
            dst[0] = src[0];
            dst[1] = src[1];
            src -= PAIR_VECTOR_ENTRY_SIZE;
            dst -= PAIR_VECTOR_ENTRY_SIZE;
        }
    } else {
        src = (u8 *)(base + start * PAIR_VECTOR_ENTRY_SIZE);
        dst = (u8 *)(base + (start + delta) * PAIR_VECTOR_ENTRY_SIZE);
        for (n = end - start; n >= 0; n--) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += PAIR_VECTOR_ENTRY_SIZE;
            dst += PAIR_VECTOR_ENTRY_SIZE;
        }
    }
}

/* Walks a spell query's vector of 2-byte query positions backwards and removes
 * every entry whose position resolves to the same unit as the current ref, so the
 * caster and duplicate units are dropped from the target list. */
void query_pos_vec_remove_current_unit(GrowableArray *vector) {
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    M2C_UNK pair_vec_take(M2C_UNK *, void *, s32);
    M2C_UNK removed;
    s32 items;
    s32 index;
    s32 byteOffset;

    index = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index < 0) {
        return;
    }
    byteOffset = index * PAIR_VECTOR_ENTRY_SIZE;
    do {
        items = M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS);
        if (same_unit_ref(items + byteOffset, get_current_ref()) != 0) {
            pair_vec_take(&removed, vector, index);
        }
        byteOffset -= PAIR_VECTOR_ENTRY_SIZE;
        index -= 1;
    } while (index >= 0);
}

/* Likely name: PairVectorCtor
 * Constructs an empty pair vector: installs the g_magic_ref_list_vtable vtable, zeroes the storage/count, sets the default element size (16) and ownership flags.
 */
void magic_ref_list_init(void *list, s8 autoShrink) {
    extern M2C_UNK g_magic_ref_list_vtable;

    /* Constructs an empty magic-influence ref list: installs the family vtable,
     * clears the item pointer/count/capacity, sets the stride to 16 and writes the
     * growth and auto-shrink flags.
     * NOTE (same execution): array_u8_init, array_u32_init, array_vector2u8_init
     * and array_spell_ref_init run this same init skeleton; only the installed
     * vtable differs. */
    M2C_FIELD(list, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_magic_ref_list_vtable;
    M2C_FIELD(list, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(list, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(list, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Non-deleting destructor (vtable slot 00) for a magic-influence ref list: install
 * the list's class vtable, release its owned backing storage and return the list.
 * NOTE (same execution): s_list_dtor, array_team_ref_slot_00,
 * array_spell_ref_slot_00, array_rect2u8_slot_00, bit_array2_d_slot_00,
 * array_vector2u8_slot_00, array_u8_slot_00 and array_u32_slot_00 run this same
 * install-vtable-then-free teardown; they differ only in the vtable installed and
 * the storage-free helper called. */
M2C_UNK **magic_ref_list_destroy(M2C_UNK **list) {
    M2C_UNK pair_vector_free_storage();
    extern M2C_UNK g_magic_ref_list_vtable;
    *list = &g_magic_ref_list_vtable;
    pair_vector_free_storage();
    return list;
}

/* Likely name: PairVectorDtorDelete
 * Deleting destructor: installs the vtable, frees the owned storage and releases the vector itself.
 */
M2C_UNK **array_magic_influence_ref_slot_01(M2C_UNK **list) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK pair_vector_free_storage();
    extern M2C_UNK g_magic_ref_list_vtable;

    /* Deleting destructor (vtable slot 01) for a magic-influence ref list: install its
     * class vtable, release the owned backing storage, then free the list block itself.
     * NOTE (same execution): magic_ref_list_destroy runs the same vtable /
     * storage-free teardown without the final effect_free; this skeleton also matches
     * array_vector2u8_slot_01, bit_array2_d_slot_01 and s_list_slot_01, which differ
     * only in the vtable installed. */
    *list = &g_magic_ref_list_vtable;
    pair_vector_free_storage();
    effect_free(list);
    return list;
}

/* Clears a magic-influence ref list: zeroes its live element count, then frees
 * the owned item buffer when growth is enabled and the element stride is nonzero.
 * NOTE (same execution): gfx_list_clear, func_020ee07c, func_020edbd8 and
 * array_vector2u8_clear run the same reset-count-then-free-if-owned skeleton,
 * differing only in the reset/free helpers. */
void magic_ref_list_clear(GrowableArray *vector) {
    void magic_ref_list_reset_count(void *);
    M2C_UNK pair_vector_free_storage(void *);
    magic_ref_list_reset_count(vector);
    if ((M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) && (M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        pair_vector_free_storage(vector);
    }
}

/* Resets a magic-influence ref list's live element count to zero, leaving the
 * item buffer and capacity untouched (the vtable's clear-count operation).
 * NOTE (same execution): array_reset_count, array_u8_reset_count,
 * byte_vector_reset_count, array_rect2u8_reset_count, int_vector_reset_count,
 * array_vector2u8_reset_count and entity_ref_list_reset_count zero this same
 * GrowableArray.count field; only the family name differs. */
void magic_ref_list_reset_count(void *list) {
    ((GrowableArray *)list)->count = 0;
}

/* Frees a pair vector's owned backing buffer when GROW_ARRAY_CAN_GROW is set,
 * then clears its item pointer, byte capacity and live count and returns 0.
 * NOTE (same execution): byte_vector_free_items, array_u8_free_items,
 * array_u16_free_items, func_020edc10 and func_020ee584 release and clear the
 * same GrowableArray fields; only array_free_items adds the custom-allocator
 * branch. */
s32 pair_vector_free_storage(void *vector) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Returns 1 when the magic-influence ref list `list` holds an entry that resolves
 * to the same unit as `ref`, 0 otherwise (same_magic_influence_unit compares two query
 * positions through the magic-influence pool). The count is reloaded each pass
 * because the comparator may re-file entities between query positions.
 * NOTE (same execution): pos_list_contains and func_020ed37c run this same scan
 * with different comparators, and func_020ecd7c/func_020ed3d4 share the loop but
 * return the matching index. */
s32 magic_ref_list_contains(void *list, M2C_UNK ref) {
    s32 same_magic_influence_unit(s32, M2C_UNK);
    u32 index;
    u32 count = M2C_FIELD(list, u32 *, GROW_ARRAY_COUNT);
    for (index = 0; index < count; index++) {
        if (same_magic_influence_unit(M2C_FIELD(list, s32 *, GROW_ARRAY_ITEMS) + index * PAIR_VECTOR_ENTRY_SIZE, ref) != 0) {
            return 1;
        }
        count = M2C_FIELD(list, u32 *, GROW_ARRAY_COUNT);
    }
    return 0;
}

/* Returns the index of the first entry in the magic-influence ref list `list`
 * that resolves to the same unit as `ref`, or -1U when none matches.  The count
 * is reloaded each pass because the comparator may re-file entities between
 * query positions. NOTE (same execution): pair_vec_index_of and
 * pair_vector_b_index_of run this same index-returning scan with other
 * comparators, while magic_ref_list_contains uses this comparator but returns
 * a boolean. */
u32 magic_ref_list_index_of(void *vector, M2C_UNK value) {
    /* Return the index of the first query-position pair in `vector` that
     * resolves to the same magic-influence unit as `value`, or -1 if absent.
     * The count is reloaded each pass because the comparator can move units
     * between query positions. NOTE (same execution): pair_vec_index_of and
     * pair_vector_b_index_of run this same scan with other comparators. */
    s32 same_magic_influence_unit(s32, M2C_UNK);
    u32 index;
    u32 count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    for (index = 0; index < count; index++) {
        if (same_magic_influence_unit(M2C_FIELD(vector, s32 *, PAIR_VEC_LIST) + index * PAIR_VECTOR_ENTRY_SIZE, value) != 0) {
            return index;
        }
        count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    }
    return -1U;
}

/* Appends `pair` to the end of the pair vector `vector`, growing the backing
 * storage first when needed. Same execution as pair_vec_push and
 * pair_vector_b_push_back (func_020ed42c). */
void pair_vector_push_back(void *vector, Vec2b pair, ...) {
    void pair_vector_reserve(void *, u32);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) += 1;
    pair_vector_reserve(vector, M2C_FIELD(vector, u32 *, GROW_ARRAY_COUNT));
    ((Vec2b *)M2C_FIELD(vector, u16 **, GROW_ARRAY_ITEMS))[M2C_FIELD(vector, u32 *, GROW_ARRAY_COUNT) - 1] = pair;
}

/* Removes the pair at `index` from a pair vector, sliding the tail down and
 * shrinking the backing storage when the vector is free-on-empty, and returns
 * the removed pair through `outPair`.  Same execution as pair_vec_take and
 * pair_vector_b_take (the pair_vector_b family's take): identical bodies, differing
 * only in the shifter and shrinker each family calls. */
void pair_vector_take(u8 *outPair, void *vector, s32 index) {
    void pair_vector_move_range(void *, s32, s32, s32);
    void pair_vector_shrink(void *);
    Vec2b pair;
    s32 lastIndex;

    pair = ((Vec2b *)M2C_FIELD(vector, void **, GROW_ARRAY_ITEMS))[index];
    lastIndex = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index != lastIndex) {
        pair_vector_move_range(vector, index + 1, lastIndex, -1);
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) -= 1;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        pair_vector_shrink(vector);
    }
    *(Vec2b *)outPair = pair;
}

/* Returns the byte size of one growth block of a 2-byte-pair vector: the stride
 * at GROW_ARRAY_STRIDE_UNITS times the pair entry size.
 * NOTE (same execution): byte-identical to pair_vec_element_size (main_020EBB70.c),
 * which computes the same stride * entry-size product; array_rect2u8_element_bytes,
 * array_element_size, int_vector_growth_bytes and array_vector2u8_element_bytes
 * read the same stride field with their own entry size. */
s32 pair_vec_element_bytes(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) * PAIR_VECTOR_ENTRY_SIZE;
}

/* Grows a 2-byte pair vector's backing storage to hold at least count elements,
 * rounding the byte capacity up to whole growth blocks. A vector already big
 * enough or with growth disabled is left untouched. Same reserve algorithm as
 * pair_vector_b_reserve, byte_vector_reserve and array_rect2u8_reserve, which
 * differ only in entry size, allocation tag and call-site line number. */
void pair_vector_reserve(void *vector, u32 count) {
    s64 s32_divmod(s32, s32);
    extern char g_pair_vector_alloc_tag[];
    s32 overflow;
    s32 growth;
    s32 entryBytes;
    s32 newCapacity;
    s32 blocks;
    if (count <= ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >> 1)) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    overflow = ((s32)(s32_divmod(count, growth) >> 32)) != 0;
    entryBytes = pair_vec_element_bytes(vector);
    blocks = (s32)s32_divmod(count, growth);
    blocks = overflow + blocks;
    newCapacity = blocks * entryBytes;
    if (newCapacity <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newCapacity, g_pair_vector_alloc_tag, 213);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newCapacity;
}

/* Shrinks a pair vector's backing buffer after a removal: do nothing when
 * growth is disabled, the excess is under one growth block, or the vector is
 * empty; otherwise reallocate to count*2 bytes, freeing the buffer entirely
 * when the vector is empty.
 * NOTE (same execution): pair_vec_shrink_capacity, pair_vector_b_shrink,
 * func_020eddb0 and func_020ee7a8 run the same shrink sequence with different
 * element sizes and allocation tags. */
void pair_vector_shrink_storage(void *vector) {
    s32 effect_realloc(s32, s32, void *, s32);
    s32 count;
    s32 growth;

    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0)
        return;
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    if (growth == 0)
        return;
    count = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT);
    if (count > 0) {
        if (M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) <= (u32)((count + growth) * PAIR_VECTOR_ENTRY_SIZE))
            return;
        M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = count * PAIR_VECTOR_ENTRY_SIZE;
        M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), count * PAIR_VECTOR_ENTRY_SIZE, g_pair_vector_alloc_tag, PAIR_VECTOR_REALLOC_LINE);
    } else {
        pair_vector_free_storage(vector);
    }
}

/* Shifts a run of 2-byte pairs inside a pair vector, copying backwards for a
 * non-negative delta and forwards for a negative one so overlapping ranges are
 * safe (memmove semantics). Callers such as pair_vector_take (PairVectorRemoveAt)
 * pass delta -1 to slide the tail down after a removal.
 *
 * Same execution as func_020ecb54 (pair_vec family), pair_vector_b_move_range (pair vector
 * b family) and the 8-byte-record array_vector2u8_move_range: they differ only in element
 * size and which byte offsets get copied. */
void func_020ecf98(void *vector, s32 first, s32 last, s32 delta) {
    u8 *src;
    u8 *dst;
    s32 i;
    s32 base;
    if (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) <= 1)
        return;
    base = M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = (u8 *)(base + last * PAIR_VECTOR_ENTRY_SIZE);
        dst = (u8 *)(base + (last + delta) * PAIR_VECTOR_ENTRY_SIZE);
        for (i = last - first; i >= 0; i--) {
            dst[0] = src[0];
            dst[1] = src[1];
            src -= PAIR_VECTOR_ENTRY_SIZE;
            dst -= PAIR_VECTOR_ENTRY_SIZE;
        }
    } else {
        src = (u8 *)(base + first * PAIR_VECTOR_ENTRY_SIZE);
        dst = (u8 *)(base + (first + delta) * PAIR_VECTOR_ENTRY_SIZE);
        for (i = last - first; i >= 0; i--) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += PAIR_VECTOR_ENTRY_SIZE;
            dst += PAIR_VECTOR_ENTRY_SIZE;
        }
    }
}

/* Construct an empty 20-byte rect2u8 record vector: install its vtable, zero the
 * storage/count/capacity, then set the element stride and ownership flags.
 * NOTE (same execution): array_vector2u8_init, array_u8_init, array_u32_init and
 * func_020ed2d0 run this same install-then-zero skeleton with other vtables. */
void array_rect2u8_init(void *self, s8 autoShrink) {
    extern M2C_UNK g_array_rect2u8_vtable;
    M2C_FIELD(self, M2C_UNK **, RECORD_VECTOR_VTABLE) = &g_array_rect2u8_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Copy-constructs a 20-byte rect2u8 record vector: installs the record-vector
 * vtable, clears the storage/count/capacity fields, inherits the source's stride
 * and ownership flag, then deep-copies its records through array_rect2u8_assign.
 * NOTE (same execution): array_vector2u8_copy_ctor, entity_ref_list_copy_ctor,
 * func_020ed6dc and func_020edb10 run this identical sequence with their own
 * vtables and assign helpers; func_020edf88 is the same copy-ctor body too. */
void *array_rect2u8_copy(GrowableArray *vector, GrowableArray *source) {
    M2C_UNK array_rect2u8_assign(void *, void *);
    extern M2C_UNK g_array_rect2u8_vtable;
    M2C_FIELD(vector, M2C_UNK **, RECORD_VECTOR_VTABLE) = &g_array_rect2u8_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = M2C_FIELD(source, s32 *, GROW_ARRAY_STRIDE_UNITS);
    M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    array_rect2u8_assign(vector, source);
    return vector;
}

/* Likely name: RecordVectorDtor
 * Non-deleting destructor: installs the vtable and frees the owned storage.
 */
M2C_UNK **array_rect2u8_slot_00(M2C_UNK **vector) {
    M2C_UNK array_rect2u8_free_storage();
    extern M2C_UNK g_array_rect2u8_vtable;
    /* Non-deleting destructor (vtable slot 0) for a 20-byte rect2u8 record vector:
     * install the record-vector vtable at +0 and free its owned backing storage
     * through array_rect2u8_free_storage (called with no explicit argument
     * because r0 still holds the vector), leaving the vector object itself alive.
     * NOTE (same execution): array_rect2u8_slot_01 is this teardown with a trailing
     * effect_free; s_list_dtor, bit_array2_d_slot_00 and array_vector2u8_slot_00
     * share the install-vtable / free-storage skeleton with their own vtables and
     * storage helpers. */
    *vector = &g_array_rect2u8_vtable;
    array_rect2u8_free_storage();
    return vector;
}

/* Likely name: RecordVectorDtorDelete
 * Deleting destructor: installs the vtable, frees the owned storage and releases the vector.
 */
M2C_UNK **array_rect2u8_slot_01(M2C_UNK **vector) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK array_rect2u8_free_storage();
    extern M2C_UNK g_array_rect2u8_vtable;

    /* Deleting destructor (vtable slot 1) for a 20-byte rect2u8 record vector:
     * install the record-vector vtable, free its owned backing storage, then free
     * the vector object itself.
     * NOTE (same execution): array_rect2u8_slot_00 is this teardown without the
     * final effect_free; s_list_slot_01, bit_array2_d_slot_01 and
     * array_vector2u8_slot_01 share the install-vtable / free-storage /
     * effect_free skeleton with their own vtables and storage helpers. */
    *vector = &g_array_rect2u8_vtable;
    array_rect2u8_free_storage();
    effect_free(vector);
    return vector;
}

/* Copies every record from `source` into `vector`: resets the destination count,
 * copies the source count, reserves capacity, memcpy's the 20-byte records, then
 * trims the storage. NOTE (same execution): byte_vector_assign (ByteVectorAssign), pair_vec_copy_assign,
 * int_vector_copy_assign, array_vector2u8_copy_assign and array_s32_copy_assign run this same assign sequence
 * with different entry sizes and per-family reset/reserve/shrink helpers. */
M2C_UNK array_rect2u8_assign(void *vector, void *source) {
    void array_rect2u8_reset_count(void *);
    void array_rect2u8_reserve(void *, u32);
    void array_rect2u8_shrink(void *);
    void msl_memcpy(s32, s32, s32);

    array_rect2u8_reset_count(vector);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    array_rect2u8_reserve(vector, M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT));
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * RECORD_VECTOR_ENTRY_SIZE);
    array_rect2u8_shrink(vector);
    return (M2C_UNK)vector;
}

/* Zero a rect2u8 record vector's live element count, leaving its item buffer and
 * capacity untouched (the vtable clear-count operation).
 * NOTE (same execution): magic_ref_list_reset_count, array_reset_count,
 * array_u8_reset_count, byte_vector_reset_count, int_vector_reset_count,
 * array_vector2u8_reset_count and entity_ref_list_reset_count zero the same
 * GrowableArray.count field; only the family name differs. */
void array_rect2u8_reset_count(void *vector) {
    ((GrowableArray *)vector)->count = 0;
}

/* Frees the rect2u8 vector's owned item storage (when it owns any) and zeroes
 * the items pointer, capacity and count fields, returning 0.
 * NOTE (same execution): pair_vector_free_items, array_u8_free_items,
 * func_020edc10 and func_020ee584 free owned storage with this same body. */
M2C_UNK array_rect2u8_free_storage(GrowableArray *vector) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Appends one 20-byte rect2u8 record to the growable record vector `vector`:
 * increments the count, grows the backing store if needed, then writes the
 * record's two meaningful coordinate pairs (bytes 8..9 and 16..17) into the
 * new tail slot.  NOTE (same execution): the reserve-then-write-at-tail shape
 * is shared with array_vector2u8_push, pair_vec_push and byte_vector_push_back;
 * only the entry size and copied byte offsets differ. */
void array_rect2u8_push(GrowableArray *vector, void *record) {
    void array_rect2u8_reserve(void *, u32);
    u8 *slot;

    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT)++;
    array_rect2u8_reserve(vector, M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT));
    slot = (u8 *)(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1) * RECORD_VECTOR_ENTRY_SIZE);
    slot[RECT2U8_POINT_A] = ((u8 *)record)[RECT2U8_POINT_A];
    slot[RECT2U8_POINT_A + 1] = ((u8 *)record)[RECT2U8_POINT_A + 1];
    slot[RECT2U8_POINT_B] = ((u8 *)record)[RECT2U8_POINT_B];
    slot[RECT2U8_POINT_B + 1] = ((u8 *)record)[RECT2U8_POINT_B + 1];
}

/* Returns the byte size of one rect2u8 record: the array's stride (entries per
 * growth block, at +GROW_ARRAY_STRIDE_UNITS) times the 20-byte record size.
 * NOTE (same execution): array_element_size, int_vector_growth_bytes and
 * array_vector2u8_element_bytes read the same stride field and multiply it by
 * their own entry size. */
s32 array_rect2u8_element_bytes(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) * RECORD_VECTOR_ENTRY_SIZE;
}

/* Grows a 20-byte-record vector's backing storage to hold at least count
 * records, rounding the byte capacity up to whole growth blocks; a vector
 * already big enough or not allowed to grow is left untouched. Same reserve
 * algorithm as the pair/word/byte vector variants (pair_vector_reserve,
 * pair_vector_b_reserve, array_vector2u8_reserve), differing only in entry size. */
void array_rect2u8_reserve(void *vector, u32 count) {
    s64 s32_divmod(s32, s32);
    s32 effect_realloc(s32, s32, void *, s32);
    s32 array_rect2u8_element_bytes(void *);
    extern M2C_UNK g_array_rect2u8_alloc_tag;
    s32 overflow;
    s32 growth;
    s32 elementSize;
    s32 newCapacity;
    s32 blocks;
    {
        u32 capacityBytes = M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY);
        u32 capacityRecords = capacityBytes / RECORD_VECTOR_ENTRY_SIZE;

        if (capacityRecords >= count) {
            return;
        }
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    overflow = ((s32)(s32_divmod(count, growth) >> 32)) != 0;
    elementSize = array_rect2u8_element_bytes(vector);
    blocks = (s32)s32_divmod(count, growth);
    blocks = overflow + blocks;
    newCapacity = blocks * elementSize;
    if (newCapacity <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newCapacity, &g_array_rect2u8_alloc_tag, 212);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newCapacity;
}

/* Shrinks a 20-byte record vector's backing storage after removals: with a
 * positive live count it reallocates down to count * 20 bytes when capacity has
 * more than one stride block of slack, and frees the storage when it is empty.
 * NOTE (same execution): array_trim_capacity (4-byte), pair_vec_shrink_capacity
 * (2-byte), func_020ed58c and func_020ee7a8 (8-byte) run the same trim algorithm;
 * only the element size and realloc tag differ. */
void array_rect2u8_shrink(void *vector) {
    s32 effect_realloc(s32, s32, void *, s32);
    extern M2C_UNK g_array_rect2u8_alloc_tag;
    s32 elementSize;
    s32 count;
    if ((u8)M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0 && (elementSize = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS)) != 0) {
        count = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT);
        if (count > 0) {
            if (M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) <= (u32)((count + elementSize) * RECORD_VECTOR_ENTRY_SIZE))
                return;
            M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = count * RECORD_VECTOR_ENTRY_SIZE;
            M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), count * RECORD_VECTOR_ENTRY_SIZE, &g_array_rect2u8_alloc_tag, GROW_ARRAY_REALLOC_LINE);
        } else {
            array_rect2u8_free_storage(vector);
        }
    }
}

/* Initializes an empty spell-ref growable vector: installs the spell-ref vtable at
 * +0, zeroes the item pointer/count/capacity, sets the stride to 16 and writes the
 * growth and auto-shrink flags.
 * NOTE (same execution): array_u8_init, array_u32_init, array_vector2u8_init and
 * magic_ref_list_init run this same init skeleton; only the vtable differs. */
void array_spell_ref_init(void *vector, s8 autoShrink) {
    extern M2C_UNK g_spell_ref_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_spell_ref_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Likely name: PairVectorBDtor
 * Non-deleting destructor: installs the vtable and frees the owned storage.
 */
M2C_UNK **array_spell_ref_slot_00(M2C_UNK **vector) {
    M2C_UNK spell_ref_vector_free_items();
    extern M2C_UNK g_spell_ref_vector_vtable;

    /* Non-deleting destructor (vtable slot 0) for the spell-ref vector: reinstall
     * g_spell_ref_vector_vtable at +0, free the owned item buffer through
     * spell_ref_vector_free_items (called with no explicit argument because r0
     * still holds the vector), and leave the vector object itself alive.
     * NOTE (same execution): array_spell_ref_slot_01 is this teardown with a
     * trailing effect_free; array_magic_influence_ref_slot_00,
     * array_rect2u8_slot_00, array_team_ref_slot_00, s_list_dtor,
     * bit_array2_d_slot_00 and array_vector2u8_slot_00 share this
     * install-vtable / free-storage skeleton with their own vtables/helpers. */
    *vector = &g_spell_ref_vector_vtable;
    spell_ref_vector_free_items();
    return vector;
}

/* Likely name: PairVectorBDtorDelete
 * Deleting destructor: installs the vtable, frees the owned storage and releases the vector.
 */
M2C_UNK **array_spell_ref_slot_01(M2C_UNK **vector) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK spell_ref_vector_free_items();
    extern M2C_UNK g_spell_ref_vector_vtable;

    /* Deleting destructor (vtable slot 1) for the spell-ref vector: reinstall the
     * spell-ref vtable, free the vector's owned items and then free the vector
     * itself, returning the object. NOTE (same execution): array_spell_ref_slot_00
     * is the same teardown without the trailing effect_free;
     * array_magic_influence_ref_slot_01 (and s_list_slot_01 / array_vector2u8_slot_01)
     * share this skeleton with a different vtable and item-free helper. */
    *vector = &g_spell_ref_vector_vtable;
    spell_ref_vector_free_items();
    effect_free(vector);
    return vector;
}

/* Frees the spell-ref / pair-vector-B array's owned item buffer when the
 * ownership flag is set, then clears the items pointer, capacity and count.
 * NOTE (same execution): pair_vector_free_items, pair_vec_free_storage,
 * byte_vector_free_items, array_rect2u8_free_storage, array_u8_free_items,
 * func_020edc10 and func_020ee584 run this same free-and-zero skeleton. */
M2C_UNK spell_ref_vector_free_items(void *vector) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Returns 1 when the spell query-position pair vector already holds a pair that
 * resolves to the same unit as queryPair (same_query_unit), otherwise 0.
 * Same execution as magic_ref_list_contains and pos_list_contains (each uses a
 * different unit-comparison callee). */
s32 query_pos_vec_contains(void *vector, M2C_UNK queryPair) {
    s32 same_query_unit(s32, M2C_UNK);
    u32 index;
    u32 count = M2C_FIELD(vector, u32 *, GROW_ARRAY_COUNT);
    for (index = 0; index < count; index++) {
        if (same_query_unit(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + index * PAIR_VECTOR_ENTRY_SIZE, queryPair) != 0) {
            return 1;
        }
        count = M2C_FIELD(vector, u32 *, GROW_ARRAY_COUNT);
    }
    return 0;
}

/* Returns the index of the first entry in the pair_vector_b of spell query positions
 * at `vector` that resolves to the same unit as `ref`, or -1 when none matches. The
 * count is reloaded each pass because the comparator may move units between query
 * positions. NOTE (same execution): pair_vec_index_of runs this same scan with the
 * same_unit_ref comparator; func_020ed37c (pair_vector_b_contains) uses the same
 * comparator but returns a boolean instead of the index. */
u32 pair_vector_b_index_of(void *vector, M2C_UNK ref) {
    s32 same_query_unit(s32, M2C_UNK);
    u32 index;
    u32 count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    for (index = 0; index < count; index++) {
        if (same_query_unit(M2C_FIELD(vector, s32 *, PAIR_VEC_LIST) + index * PAIR_VECTOR_ENTRY_SIZE, ref) != 0) {
            return index;
        }
        count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    }
    return -1U;
}

/* Appends a 2-byte coordinate `pair` to the end of a pair_vector_b `vector`,
 * growing the backing store first when needed.  NOTE (same execution): this is
 * the pair_vector_b family's push-back, byte-for-byte the same shape as
 * func_020ecdd4 (pair_vector family), pair_vec_push (pair_vec family) and
 * byte_vector_push_back (byte-vector family); only the reserve callee and the
 * entry size differ. */
void pair_vector_b_push_back(GrowableArray *vector, Vec2b pair, ...) {
    void pair_vector_b_reserve(void *, u32);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) += 1;
    pair_vector_b_reserve(vector, M2C_FIELD(vector, u32 *, GROW_ARRAY_COUNT));
    ((Vec2b *)M2C_FIELD(vector, u16 **, GROW_ARRAY_ITEMS))[M2C_FIELD(vector, u32 *, GROW_ARRAY_COUNT) - 1] = pair;
}

/* Removes the pair at `index` from a pair-vector-b vector, sliding the tail
 * down and shrinking the backing storage when free-on-empty is set, and returns
 * the removed pair through `outPair`.  Same execution as pair_vector_take and
 * pair_vec_take: identical bodies, differing only in the shifter and shrinker
 * each family calls. */
void pair_vector_b_take(u8 *outPair, void *vector, s32 index) {
    void pair_vector_b_move_range(void *, s32, s32, s32);
    void pair_vector_b_shrink(void *);
    Vec2b pair;
    s32 lastIndex;

    pair = ((Vec2b *)M2C_FIELD(vector, void **, GROW_ARRAY_ITEMS))[index];
    lastIndex = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index != lastIndex) {
        pair_vector_b_move_range(vector, index + 1, lastIndex, -1);
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) -= 1;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        pair_vector_b_shrink(vector);
    }
    *(Vec2b *)outPair = pair;
}

s32 pair_vector_b_element_bytes(void *vector) {
    /* Returns the byte size of one 2-byte pair element: the vector's growth-block
     * stride times the pair entry size. SAME EXECUTION: array_rect2u8_element_bytes,
     * array_element_size, int_vector_growth_bytes and array_vector2u8_element_bytes
     * read this same stride field and multiply by their own entry size; only the
     * multiplier differs, so none is a byte-identical twin. */
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) * PAIR_VECTOR_ENTRY_SIZE;
}

/* Grows a 2-byte pair vector's backing storage to hold at least count pairs,
 * rounding the byte capacity up to whole growth blocks; a vector already big
 * enough or not allowed to grow is left untouched. Same reserve algorithm as
 * the pair/record/byte vector variants (pair_vector_reserve,
 * array_rect2u8_reserve, byte_vector_reserve, array_vector2u8_reserve), differing only
 * in entry size. */
void pair_vector_b_reserve(void *vector, u32 count) {
    s64 s32_divmod(s32, s32);
    extern M2C_UNK g_pair_vector_b_alloc_tag;
    s32 overflow;
    s32 growth;
    s32 elementSize;
    s32 newCapacity;
    s32 blocks;
    if (count <= ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >> 1)) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    overflow = ((s32)(s32_divmod(count, growth) >> 32)) != 0;
    elementSize = pair_vector_b_element_bytes(vector);
    blocks = (s32)s32_divmod(count, growth);
    blocks = overflow + blocks;
    newCapacity = blocks * elementSize;
    if (newCapacity <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newCapacity, &g_pair_vector_b_alloc_tag, 212);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newCapacity;
}

/* Shrinks the backing storage of a PairVectorB after removals: with a positive
 * live count it reallocates down to count * 2 bytes when the capacity has more
 * than one stride block of slack, and frees the storage when the vector is empty.
 * NOTE (same execution): pair_vec_shrink_capacity (2-byte), pair_vector_shrink /
 * func_020ecf34 (2-byte), func_020eddb0 and func_020ee7a8 (8-byte) run the same
 * trim-or-free sequence; only the entry size and realloc tag differ. */
void func_020ed58c(void *vector) {
    s32 effect_realloc(s32, s32, void *, s32);
    extern M2C_UNK g_pair_vector_b_alloc_tag;
    s32 elementSize;
    s32 count;
    if ((u8)M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0 || (elementSize = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS)) == 0) {
        return;
    }
    count = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT);
    if (count > 0) {
        if (M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) <= (u32)((count + elementSize) * PAIR_VECTOR_ENTRY_SIZE))
            return;
        M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = count * PAIR_VECTOR_ENTRY_SIZE;
        M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), count * PAIR_VECTOR_ENTRY_SIZE, &g_pair_vector_b_alloc_tag, GROW_ARRAY_REALLOC_LINE);
    } else {
        spell_ref_vector_free_items(vector);
    }
}

/* memmove-style shifter for the PairVectorB 2-byte pair vector: shifts the
 * inclusive pair range [start, end] of `vec` by `delta` slots, copying
 * back-to-front for a non-negative delta and front-to-back for a negative one
 * so overlapping ranges are safe.  Same execution as func_020ecb54 and
 * func_020ecf98 (identical 2-byte memmove). */
void pair_vector_b_move_range(void *vec, s32 start, s32 end, s32 delta) {
    u8 *src;
    u8 *dst;
    s32 n;
    s32 base;
    if (M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) <= 1)
        return;
    base = M2C_FIELD(vec, s32 *, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = (u8 *)(base + end * PAIR_VECTOR_ENTRY_SIZE);
        dst = (u8 *)(base + (end + delta) * PAIR_VECTOR_ENTRY_SIZE);
        for (n = end - start; n >= 0; n--) {
            dst[0] = src[0];
            dst[1] = src[1];
            src -= PAIR_VECTOR_ENTRY_SIZE;
            dst -= PAIR_VECTOR_ENTRY_SIZE;
        }
    } else {
        src = (u8 *)(base + start * PAIR_VECTOR_ENTRY_SIZE);
        dst = (u8 *)(base + (start + delta) * PAIR_VECTOR_ENTRY_SIZE);
        for (n = end - start; n >= 0; n--) {
            dst[0] = src[0];
            dst[1] = src[1];
            src += PAIR_VECTOR_ENTRY_SIZE;
            dst += PAIR_VECTOR_ENTRY_SIZE;
        }
    }
}

/* Initializes an empty team-ref/item-ref byte vector: installs g_team_ref_vector_vtable
 * at +0, zeroes the item pointer/count/capacity, sets the stride/growth to 16 and writes
 * the growth and auto-shrink flags.
 * NOTE (same execution): array_u8_init, array_vector2u8_init, array_u32_init and
 * func_020ed2d0 run this same init skeleton; only the vtable pointer differs. */
void array_item_ref_init(void *self, s8 autoShrink) {
    extern M2C_UNK g_team_ref_vector_vtable;
    M2C_FIELD(self, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_team_ref_vector_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Construct an empty team-ref vector (embedded at +76 of the sim-team effect):
 * install g_team_ref_vector_vtable, clear the item pointer/count/capacity, set the
 * element size (in 4-byte words) and write the growth/auto-shrink flags.
 * NOTE (same execution): func_020edeb0 (byte vector), func_020edae0 (int vector)
 * and entity_ref_list_init run this identical init skeleton; only the installed
 * vtable differs. */
void team_ref_vector_init(GrowableArray *vector, s32 elementSize, s8 autoShrink) {
    extern M2C_UNK g_team_ref_vector_vtable;
    vector->tag = &g_team_ref_vector_vtable;
    vector->items = NULL;
    vector->count = 0;
    vector->capacity = 0;
    vector->strideUnits = elementSize;
    vector->canGrow = 1;
    vector->canFree = autoShrink;
}

/* Constructs a byte/ref vector as a copy of `source`: installs the
 * g_team_ref_vector_vtable, clears storage/count/capacity, inherits the source's
 * element size, marks the buffer growable, then delegates the element copy to
 * byte_vector_assign. NOTE (same execution): int_vector_copy_ctor,
 * array_u8_copy_ctor, array_vector2u8_copy_ctor, array_rect2u8_copy and
 * entity_ref_list_copy_ctor build their vectors with this same install-then-assign
 * body, differing only in vtable and assign helper. */
void *byte_vector_copy_ctor(void *vector, void *source) {
    M2C_UNK byte_vector_assign(void *, void *);
    extern M2C_UNK g_team_ref_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, TEAM_REF_VECTOR_VTABLE) = &g_team_ref_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = M2C_FIELD(source, s32 *, GROW_ARRAY_STRIDE_UNITS);
    M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    byte_vector_assign(vector, source);
    return vector;
}

/* Non-deleting destructor (vtable slot 0) of a team-ref byte vector: reinstall
 * g_team_ref_vector_vtable at +0 and free the owned item buffer. r0 still holds the
 * vector from the store above, so byte_vector_free_items() is called with no explicit
 * argument. NOTE (same execution): array_vector2u8_slot_00, bit_array2_d_slot_00 and
 * s_list_dtor run the same install-vtable -> free-items skeleton, differing only
 * in the vtable/helper used. */
M2C_UNK **array_team_ref_slot_00(GrowableArray *vector) {
    M2C_UNK byte_vector_free_items();
    extern M2C_UNK g_team_ref_vector_vtable;
    vector->tag = &g_team_ref_vector_vtable;
    byte_vector_free_items();
    return (M2C_UNK **)vector;
}

/* Likely name: ByteVectorDtorDelete
 * Deleting destructor: installs the vtable, frees the owned storage and releases the vector.
 */
M2C_UNK **array_team_ref_slot_01(M2C_UNK **vector) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK byte_vector_free_items();
    extern M2C_UNK g_team_ref_vector_vtable;

    /* Deleting destructor (vtable slot 1) of a team-ref byte vector: reinstalls
     * g_team_ref_vector_vtable at +0, frees the owned item buffer, then returns the
     * vector itself to the effect arena.  byte_vector_free_items() has no explicit
     * argument because r0 still holds the vector from the store above.
     * NOTE (same execution): array_magic_influence_ref_slot_01, array_spell_ref_slot_01
     * and array_rect2u8_slot_01 run this same install-vtable -> free-items -> effect_free
     * skeleton with other vtables/helpers; array_team_ref_slot_00 is the same body
     * without the trailing effect_free. */
    *vector = &g_team_ref_vector_vtable;
    byte_vector_free_items();
    effect_free(vector);
    return vector;
}

/* Copy all elements of `source` into `vector`: reset the destination count,
 * adopt the source count, grow the buffer, copy the bytes and trim the slack.
 * NOTE (same execution): array_u8_copy_assign, int_vector_copy_assign and
 * array_vector2u8_copy_assign run this same reset -> reserve -> memcpy -> shrink
 * sequence with their own element sizes and alloc tags. */
M2C_UNK byte_vector_assign(void *vector, void *source) {
    void byte_vector_reset_count(void *);
    void byte_vector_reserve();
    void byte_vector_shrink(void *);
    void msl_memcpy(s32, s32, s32);

    byte_vector_reset_count(vector);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    byte_vector_reserve(vector);
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT));
    byte_vector_shrink(vector);
    return (M2C_UNK)vector;
}

/* Clears a byte/team-ref vector: reset the live count, then release the owned item
 * buffer when the vector owns storage and has a non-zero element stride.
 * NOTE (same execution): magic_ref_list_clear, gfx_list_clear, array_vector2u8_clear,
 * func_020ee07c and int_vector_clear run this same clear-if-owned skeleton with different
 * reset/free helpers. */
void byte_vector_clear_if_owned(void *vector) {
    void byte_vector_reset_count(void *);
    M2C_UNK byte_vector_free_items(void *);
    byte_vector_reset_count(vector);
    if ((M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) && (M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        byte_vector_free_items(vector);
    }
}

/* Zero a byte/team-ref vector's live element count, leaving the item buffer and
 * capacity untouched (the vector's clear-count operation).
 * NOTE (same execution): magic_ref_list_reset_count (main_020ECB54.c),
 * array_reset_count, array_u8_reset_count, array_rect2u8_reset_count,
 * int_vector_reset_count, array_vector2u8_reset_count and
 * entity_ref_list_reset_count zero the same GrowableArray.count field; only the
 * family name differs. */
void byte_vector_reset_count(void *vector) {
    ((GrowableArray *)vector)->count = 0;
}

/* Clear a byte vector: when the free-on-clear flag at +20 is set, release the
 * owned item buffer through effect_free, then zero the items, capacity and count
 * fields. NOTE (same execution): array_u16_free_items, array_u8_free_items,
 * func_020edc10 and func_020ee584 run this identical clear skeleton; only the
 * parameter type and the field-offset spelling differ. */
M2C_UNK byte_vector_free_items(void *vector) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Byte-vector membership test: see the function comment for the scan and its twins. */
s32 byte_vector_contains(GrowableArray *vector, u8 value, ...) {
    u8 needle;
    u32 index;
    u8 *cursor;

    /* Linear membership test on a byte vector: return 1 when one of its bytes
       equals value, 0 when the vector is empty or no byte matches.
       NOTE (same execution): byte_vector_index_of runs this same variadic byte
       scan but returns the match index; array_u8_contains and array_u8_index_of
       use the same membership scan with a plain s32 value. */
    if (M2C_FIELD(vector, volatile u32 *, GROW_ARRAY_COUNT) <= (index = 0)) {
        goto fail;
    }
    needle = *(u8 *)&value;
    cursor = M2C_FIELD(vector, u8 **, GROW_ARRAY_ITEMS);
    do {
        if (*cursor == needle) {
            return 1;
        }
        index += 1;
        cursor += 1;
    } while (index < M2C_FIELD(vector, volatile u32 *, GROW_ARRAY_COUNT));
fail:
    return 0;
}

/* Linear search over a byte vector: returns the index of the first byte that
   equals value, or -1U when the vector is empty or no byte matches.  NOTE (same
   execution): byte_vector_contains runs this same variadic byte scan but returns
   a boolean; array_u8_index_of and array_u8_contains do the index/boolean search
   over a plain s32 value. */
u32 byte_vector_index_of(GrowableArray *vector, u8 value, ...) {
    u8 needle;
    u32 index;
    u8 *cursor;
    if (M2C_FIELD(vector, volatile u32 *, GROW_ARRAY_COUNT) <= (index = 0)) {
        goto fail;
    }
    needle = *(u8 *)&value;
    cursor = M2C_FIELD(vector, u8 **, GROW_ARRAY_ITEMS);
    do {
        if (*cursor == needle) {
            return index;
        }
        index += 1;
        cursor += 1;
    } while (index < M2C_FIELD(vector, volatile u32 *, GROW_ARRAY_COUNT));
fail:
    return -1U;
}

/* Appends one byte `value` to the end of the byte vector `vector`, growing the
 * backing storage first when needed.  NOTE (same execution): pair_vec_push,
 * pair_vector_push_back, pair_vector_b_push_back and array_rect2u8_push run the
 * same bump-count / reserve / write-at-tail shape, differing only in entry size
 * and reserve callee. */
void byte_vector_push_back(GrowableArray *vector, u8 value, ...) {
    void byte_vector_reserve();
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) += 1;
    byte_vector_reserve(vector);
    *(u8 *)(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1)) = *(u8 *)&value;
}

/* Removes the byte at `index` from a byte vector, sliding the tail down and
 * shrinking the backing storage when the vector is free-on-empty, and returns
 * the removed byte through `outByte`.  Same execution as pair_vector_take,
 * pair_vector_b_take and pair_vec_take: the same remove-and-shift body, differing
 * only in element size and which shifter and shrinker each family calls. */
void byte_vector_take(u8 *outByte, void *vector, s32 index) {
    void byte_vector_shrink(void *);
    void byte_vector_move_range(void *, s32, s32, s32);
    volatile u8 removedByte;
    s32 lastIndex;

    removedByte = *(u8 *)(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + index);
    lastIndex = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index != lastIndex) {
        byte_vector_move_range(vector, index + 1, lastIndex, -1);
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        byte_vector_shrink(vector);
    }
    *outByte = removedByte;
}

/* Returns the byte size of one growth block of a byte vector: a byte vector's
 * entries are one byte wide, so the stride stored at GROW_ARRAY_STRIDE_UNITS
 * is already the block size in bytes.
 * NOTE (same execution): array_u8_element_bytes has an identical body, and
 * pair_vec_element_bytes / array_element_size / array_vector2u8_element_bytes
 * read this same stride field with their own entry size. */
s32 byte_vector_element_bytes(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
}

/* Grows a byte vector's backing storage to hold at least count bytes, rounding
 * the byte capacity up to whole growth blocks; a vector already big enough or
 * not allowed to grow is left untouched. Same reserve algorithm as the
 * pair/record vector variants (pair_vector_reserve, pair_vector_b_reserve,
 * array_rect2u8_reserve), differing only in entry size, allocation tag and
 * call-site line number. */
void byte_vector_reserve(void *vector, u32 count) {
    s32 effect_realloc(s32, s32, void *, s32);
    s64 s32_divmod(s32, s32);
    s32 byte_vector_element_bytes(void *);
    extern M2C_UNK g_byte_vector_alloc_tag;
    s32 overflow;
    s32 growth;
    s32 elementSize;
    s32 newCapacity;
    s32 blocks;

    if ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >= count) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    overflow = ((s32)(s32_divmod(count, growth) >> 32)) != 0;
    elementSize = byte_vector_element_bytes(vector);
    blocks = (s32)s32_divmod(count, growth);
    blocks = overflow + blocks;
    newCapacity = blocks * elementSize;
    if (newCapacity <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newCapacity, &g_byte_vector_alloc_tag, 212);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newCapacity;
}

/* Likely name: ByteVectorShrink
 * Shrinks the byte vector storage after removals, or frees it when the vector becomes empty.
 */
void byte_vector_shrink(void *vector) {
    s32 effect_realloc(s32, s32, void *, s32);
    M2C_UNK byte_vector_free_items(void *);
    extern M2C_UNK g_byte_vector_alloc_tag;
    s32 count;
    s32 elementBytes;

    /* Trim a byte vector's backing buffer to its live count after a removal, or
     * free it entirely when the vector becomes empty; do nothing when growth is
     * disabled, the element size is zero, or the slack is under one growth unit.
     * Same execution as array_u8_shrink (the array_u8 shrinker): only the alloc tag
     * differs.  pair_vec_shrink_capacity and pair_vector_b_shrink run the same
     * shrink sequence with different element sizes and tags. */
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        elementBytes = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
        if (elementBytes != 0) {
            count = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT);
            if (count > 0) {
                if ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) <= (u32)(count + elementBytes)) {
                    return;
                }
                M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)count;
                M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), count, &g_byte_vector_alloc_tag, GROW_ARRAY_REALLOC_LINE);
                return;
            }
            byte_vector_free_items(vector);
        }
    }
}

/* Shifts the inclusive byte range [startIndex, endIndex] of `vector` by `shift`
 * positions (memmove-style): back-to-front when shifting up so overlapping
 * ranges are safe, front-to-back when shifting down.  Same execution as
 * array_u8_move_range in main_020EDB50.c (byte-for-byte identical body). */
void byte_vector_move_range(void *vector, s32 startIndex, s32 endIndex, s32 shift) {
    u8 *src;
    u8 *dst;
    s32 count;
    s32 baseAddr;
    if (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) <= 1)
        return;
    baseAddr = M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS);
    if (shift >= 0) {
        src = (u8 *)(baseAddr + endIndex);
        dst = (u8 *)(baseAddr + (endIndex + shift));
        for (count = endIndex - startIndex; count >= 0; count--) {
            *dst-- = *src--;
        }
    } else {
        src = (u8 *)(baseAddr + startIndex);
        dst = (u8 *)(baseAddr + (startIndex + shift));
        for (count = endIndex - startIndex; count >= 0; count--) {
            *dst++ = *src++;
        }
    }
}

/* Constructs an empty 4-byte-entry int vector at `self`: installs g_int_vector_vtable,
 * clears the items pointer, count and capacity, sets the default 16-word stride and
 * claims ownership (canGrow, then `autoShrink` as canFree).
 * NOTE (same execution): array_u8_init, array_vector2u8_init and func_020ed2d0
 * run this same install-then-zero skeleton with different vtables. */
void array_u32_init(void *self, s8 autoShrink) {
    extern M2C_UNK g_int_vector_vtable;
    M2C_FIELD(self, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_int_vector_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Constructs a g_int_vector_vtable vector with an explicit element size and ownership
 * flag: installs the vtable, clears the items pointer/count/capacity, writes the given
 * element size, then sets canGrow to 1 and canFree to autoShrink.
 * NOTE (same execution): func_020edeb0, func_020ed6ac, entity_ref_list_init and
 * array_u32_init run this same init skeleton with different vtables and strides. */
void func_020edae0(GrowableArray *vector, s32 elementSize, s8 autoShrink) {
    extern M2C_UNK g_int_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_int_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = elementSize;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Copy-constructs an int vector: installs g_int_vector_vtable, clears the storage,
 * count and capacity, inherits the source's element size and ownership flag, then
 * copies the elements through int_vector_copy_assign.  NOTE (same execution):
 * func_020ed6dc (byte vector) and array_vector2u8_copy_ctor (8-byte board-position
 * vector) run the same install-then-assign construction with different vtables and
 * assign helpers; the byte variant copies one byte per element. */
void *int_vector_copy_ctor(void *vector, void *source) {
    M2C_UNK int_vector_copy_assign(void *, void *);
    extern M2C_UNK g_int_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_int_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = M2C_FIELD(source, s32 *, GROW_ARRAY_STRIDE_UNITS);
    M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    int_vector_copy_assign(vector, source);
    return vector;
}
