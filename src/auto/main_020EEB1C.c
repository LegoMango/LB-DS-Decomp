/* 71 functions from 0x020EEB1C to 0x020EFB00 (main), found by ds-decomp. */
#include "common.h"

void array_free_items(void *);

/* Allocate a bit-array-2d's row storage for `width` bits by `height` rows: free
 * any old buffers, round the row stride up to whole bytes, allocate the packed
 * bitmaps and the per-row pointer table, point each row at its slice, then clear
 * the bitmaps. The wrapper bit_array2_d_init installs the vtable around this;
 * the paired release helper frees the buffers. No byte-identical twin of this
 * allocator is known. */
void bit_array2_d_alloc_storage(void *self, s32 width, u32 height) {
    void *effect_alloc(u32, M2C_UNK *, s32);
    void bit_array2_d_clear(void *);
    void bit_array2_d_release_storage(void *);
    extern M2C_UNK g_bit_array2_d_alloc_tag;
    u32 row;

    bit_array2_d_release_storage(self);
    M2C_FIELD(self, s32 *, FIELD_MAP_WIDTH) = width;
    M2C_FIELD(self, u32 *, FIELD_MAP_HEIGHT) = height;
    M2C_FIELD(self, u32 *, FIELD_MAP_ROW_BYTES) = (u32)(width + 7) >> 3;
    M2C_FIELD(self, void **, FIELD_MAP_ROW_BITMAPS) = effect_alloc(M2C_FIELD(self, u32 *, FIELD_MAP_ROW_BYTES) * M2C_FIELD(self, u32 *, FIELD_MAP_HEIGHT), &g_bit_array2_d_alloc_tag, 46);
    M2C_FIELD(self, void **, FIELD_MAP_ROW_POINTERS) = effect_alloc(M2C_FIELD(self, u32 *, FIELD_MAP_HEIGHT) * 4, &g_bit_array2_d_alloc_tag, 49);
    row = 0;
    while (row < M2C_FIELD(self, u32 *, FIELD_MAP_HEIGHT)) {
        M2C_FIELD(self, u8 ***, FIELD_MAP_ROW_POINTERS)[row] = (u8 *)M2C_FIELD(self, void **, FIELD_MAP_ROW_BITMAPS) + M2C_FIELD(self, u32 *, FIELD_MAP_ROW_BYTES) * row;
        row += 1;
    }
    bit_array2_d_clear(self);
}

/* Frees a 2D bit array's two backing buffers: releases the packed row-bitmap
 * buffer (FIELD_MAP_ROW_BITMAPS) and the per-row pointer table
 * (FIELD_MAP_ROW_POINTERS), zeroing both fields.  The paired allocator is
 * bit_array2_d_alloc_storage.
 * NOTE (same execution): release_two_ref_handles,
 * sim_patrol_entity_command_release_ref_handles and sim_team_release_event_listeners
 * free-and-clear two owned pointer fields with the same shape. */
void bit_array2_d_release_storage(void *self) {
    if (M2C_FIELD(self, s32 *, FIELD_MAP_ROW_BITMAPS) != 0) {
        effect_free();
    }
    M2C_FIELD(self, s32 *, FIELD_MAP_ROW_BITMAPS) = 0;
    if (M2C_FIELD(self, s32 *, FIELD_MAP_ROW_POINTERS) != 0) {
        effect_free();
    }
    M2C_FIELD(self, s32 *, FIELD_MAP_ROW_POINTERS) = 0;
}

/* Returns 1 when tile (tileX, tileY) is marked visible in a fog-of-war FieldMap:
 * pick row tileY's packed bitmap out of the row-pointer table
 * (FIELD_MAP_ROW_POINTERS), then test bit tileX inside that byte.
 * NOTE (same execution): the load-byte / mask / test / clear-on-zero tail is
 * shared with flag_array_get_bit; only the storage lookup differs (a 2D row
 * table here versus a 1D byte array there). */
s32 field_tile_is_visible(void *fieldMap, u32 tileX, s32 tileY) {
    s32 visible = 1;
    u8 *rowBits = M2C_FIELD(fieldMap, u8 ***, FIELD_MAP_ROW_POINTERS)[tileY];
    if (!(rowBits[tileX >> BIT_GRID_BYTE_SHIFT] & (1 << (tileX & BIT_GRID_BIT_MASK)))) {
        visible = 0;
    }
    return visible;
}

/* Returns whether the tile at board position `pos` passes the field's fog-of-war
 * visibility test: forwards `pos`'s x/y bytes (BOARD_POS_TILE_X / BOARD_POS_TILE_Y)
 * to field_tile_is_visible as a tail call. NOTE (same execution): no byte-identical
 * twin is known; field_pos_in_bounds is the sibling FieldMap/ByteBoardPos probe used
 * beside this one in field_get_fow_tile_mask. */
s32 field_pos_is_visible(void *field, void *pos) {
    s32 field_tile_is_visible(void *, u32, s32);
    return field_tile_is_visible(field, M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X), M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y));
}

/* Sets or clears one bit in a 2D bit grid: fetch the packed bitmap for `row`
 * from the grid's row-pointer table, then set or clear the bit at `bitIndex`
 * inside it. NOTE (same execution): flag_array_set_bit applies the same
 * set/clear bit mask to a 1D byte array; only the storage lookup differs. */
void bit_array2_d_set_bit(void *self, u32 bitIndex, s32 row, s32 value) {
    u8 *rowBits = M2C_FIELD(self, u8 ***, FIELD_MAP_ROW_POINTERS)[row];
    if (value != 0) {
        rowBits[bitIndex >> BIT_GRID_BYTE_SHIFT] |= 1 << (bitIndex & BIT_GRID_BIT_MASK);
    } else {
        rowBits[bitIndex >> BIT_GRID_BYTE_SHIFT] &= ~(1 << (bitIndex & BIT_GRID_BIT_MASK));
    }
}

/* Returns 1 when a ByteBoardPos tile lies inside a FieldMap grid: its x byte
 * (BOARD_POS_TILE_X) must be below FIELD_MAP_WIDTH and its y byte
 * (BOARD_POS_TILE_Y) below FIELD_MAP_HEIGHT.
 * NOTE (same execution): no byte-identical twin exists; is_pos_in_field_cursor_bounds
 * and is_step_in_field_cursor_bounds test a min/max cursor rectangle instead. */
s32 field_pos_in_bounds(void *field, void *pos) {
    if ((u32) M2C_FIELD(pos, u8 *, BOARD_POS_TILE_X) >= (u32) M2C_FIELD(field, u32 *, FIELD_MAP_WIDTH)) {
        return 0;
    }
    if ((u32) M2C_FIELD(pos, u8 *, BOARD_POS_TILE_Y) < (u32) M2C_FIELD(field, u32 *, FIELD_MAP_HEIGHT)) {
        return 1;
    }
    return 0;
}

/* Initialises a 9-word gfx/pointer growable array: installs the g_ptr_array_tag
 * data tag, clears the item buffer, live count and byte capacity, sets a 16-word
 * growth stride plus the auto-grow/free-on-clear flags, no custom allocator, and
 * records the caller's allocation tag/line for later effect_realloc calls.
 * NOTE (same execution): no byte-identical twin is known; the other
 * GrowableArray constructors share the field layout but write different tags. */
void gfx_list_init(GrowableArray *list, M2C_UNK allocTag, s32 allocLine, s8 canFree) {
    extern M2C_UNK g_ptr_array_tag;
    M2C_FIELD(list, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_ptr_array_tag;
    M2C_FIELD(list, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(list, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(list, s8 *, GROW_ARRAY_CAN_FREE) = canFree;
    M2C_FIELD(list, s32 *, GROW_ARRAY_CUSTOM_ALLOC) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_ALLOC_TAG) = allocTag;
    M2C_FIELD(list, s32 *, GROW_ARRAY_ALLOC_LINE) = allocLine;
}

void gfx_list_copy_assign(void *self, void *source) {
    /* Copy-assign a gfx list: take the source's live count, grow the destination,
     * memcpy the source's 4-byte effect/pointer entries into it, then trim the
     * destination's backing store.
     * NOTE (same execution): pair_vec_copy_contents (main_020EBB70.c) is the
     * byte-identical 2-byte-entry twin, with different reserve/shrink helpers;
     * array_s32_copy_assign and int_vector_copy_assign run the same sequence. */
    void array_reserve_capacity();
    void array_trim_capacity(void *);
    M2C_UNK msl_memcpy(s32, s32, s32);
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = (s32) M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    array_reserve_capacity();
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * GFX_LIST_ENTRY_SIZE);
    array_trim_capacity(self);
}

void *ptr_array_slot_00(void *array) {
    extern M2C_UNK g_ptr_array_tag;

    /* Complete-object destructor (vtable slot 00) for a growable pointer array:
     * restore the g_ptr_array_tag two-slot vtable, set the free-on-clear flag at
     * +21 so the owned item buffer is released, then free the items. NOTE (same
     * execution): ptr_array_slot_01 is this teardown plus a final effect_free;
     * other growable-array slot_00 destructors share the same restore/clear
     * skeleton with a different tag. */
    *(void **)array = &g_ptr_array_tag;
    *(u8 *)((u8 *)array + GROW_ARRAY_CAN_FREE) = 1;
    array_free_items(array);
    return array;
}

void *ptr_array_slot_01(void *array) {
    extern M2C_UNK g_ptr_array_tag;

    /* Deleting destructor (vtable slot 01) for a growable pointer array: restore
     * the g_ptr_array_tag two-slot vtable, set the free-on-clear flag at +21 so
     * the owned item buffer is released, free the items, then free the array.
     * NOTE (same execution): ptr_array_slot_00 is this teardown without the final
     * effect_free; other *_slot_01 deleting destructors share the same
     * restore/teardown/free skeleton with a different tag. */
    *(void **)array = &g_ptr_array_tag;
    *(u8 *)((u8 *)array + GROW_ARRAY_CAN_FREE) = 1;
    array_free_items(array);
    effect_free(array);
    return array;
}

void array_reserve_capacity();
/* Copy-assign a 4-byte-entry (s32) growable array: set the destination's live
 * count from the source, grow the destination through array_reserve_capacity,
 * memcpy the source's entries into it, then trim its backing store. Returns
 * `self`. NOTE (same execution): int_vector_copy_assign,
 * array_vector2u8_copy_assign, pair_vec_copy_assign and gfx_list_copy_assign run the
 * same assign sequence with other entry sizes and per-family reserve/shrink
 * helpers. */
void *array_s32_copy_assign(void *self, void *source) {
    void array_trim_capacity(void *);
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = (s32) M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    array_reserve_capacity();
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * ARRAY_S32_ENTRY_SIZE);
    array_trim_capacity(self);
    return self;
}

/* Clears a gfx/pointer growable list: zeroes its live element count, then frees
 * the owned item buffer when growth is enabled and the element stride is nonzero.
 * NOTE (same execution): magic_ref_list_clear, entity_ref_list_clear, func_020ee07c,
 * array_vector2u8_clear and int_vector_clear run the same reset-count-then-free-if-owned
 * skeleton with different reset/free helpers. */
void gfx_list_clear(GrowableArray *list) {
    void array_reset_count(void *);
    array_reset_count(list);
    if ((M2C_FIELD(list, u8 *, GROW_ARRAY_CAN_GROW) != 0) && (M2C_FIELD(list, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        array_free_items(list);
    }
}

/* Resets a generic s32/pointer `array_*` growable array's live element count to
 * zero, leaving the item buffer and capacity untouched (the reset-count helper
 * used by the array_* clear and copy-assign paths).
 * NOTE (same execution): magic_ref_list_reset_count, array_u8_reset_count,
 * byte_vector_reset_count, array_rect2u8_reset_count, int_vector_reset_count,
 * array_vector2u8_reset_count and entity_ref_list_reset_count zero this same
 * GrowableArray.count field; only the family name differs. */
void array_reset_count(void *array) {
    ((GrowableArray *)array)->count = 0;
}

/* Free a GrowableArray's owned item buffer.  When both the inline-storage and
 * owned-item flags are set, release the items through the array's custom
 * allocator vtable (or effect_free when none is set), then clear the item and
 * capacity fields; the live count is cleared on every call.
 * NOTE (same execution): array_u8_free_items, pair_vector_free_storage,
 * byte_vector_free_items, func_020ee584 and func_020edc10 free and clear the
 * same fields, but without this function's custom-allocator branch. */
void array_free_items(void *arrayPtr) {
    GrowableArray *array = arrayPtr;
    if (array->canGrow != 0 && array->canFree != 0) {
        void *allocator = array->customAlloc;
        void *items = array->items;
        if (allocator == NULL) {
            effect_free(items);
        } else {
            custom_allocator_free(items, allocator);
        }
        array->items = NULL;
        array->capacity = 0;
    }
    array->count = 0;
}

/* Linear search of a GrowableArray of 4-byte entries: returns 1 as soon as
 * `value` is found, 0 after the last live entry. NOTE (same execution):
 * int_vector_contains runs this same search for the int_vector family,
 * func_020eee60 returns the matching index instead of a boolean and
 * array_u8_contains scans 1-byte entries. */
s32 array_s32_contains(void *array, s32 value) {
    u32 i = 0;
    while (i < M2C_FIELD(array, volatile u32 *, GROW_ARRAY_COUNT)) {
        s32 element = M2C_FIELD(array, s32 **, GROW_ARRAY_ITEMS)[i];
        if (element == value) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

/* Linear scan of the GrowableArray `array`: return the index of the first
 * element equal to `value`, or -1 if the array is empty or no element matches.
 * NOTE (same execution): array_s32_contains walks the same array with the same
 * loop but returns a boolean; array_u8_index_of and byte_vector_index_of run
 * this same index-returning scan over 1-byte elements. */
s32 array_s32_index_of(GrowableArray *array, s32 value) {
    u32 index = 0;
    while (index < M2C_FIELD(array, volatile u32 *, GROW_ARRAY_COUNT)) {
        s32 element = M2C_FIELD(array, s32 **, GROW_ARRAY_ITEMS)[index];
        if (element == value) {
            return index;
        }
        index += 1;
    }
    return -1;
}

/* Returns 1 when a growable pair vector holds no live pairs: tests its live
 * element count (GROW_ARRAY_COUNT) for zero. NOTE (same execution):
 * c_list_is_empty, array_vector2u8_is_empty, int_vector_is_empty and
 * d_list_is_empty perform this identical count==0 test on other container layouts. */
s32 pair_vec_is_empty(void *vec) {
    if (M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) == 0) {
        return 1;
    }
    return 0;
}

/* Append `value` to a growable s32 array: bump the live count, grow the backing
 * storage if needed, then store the value in the newly last 4-byte slot.
 * NOTE (same execution): func_020edc90 (int_vector), array_u8_push and
 * array_vector2u8_push append to other growable-array families the same way. */
void array_s32_push(void *array, s32 value) {
    void array_reserve_capacity(void *, u32);
    u32 count = M2C_FIELD(array, u32 *, GROW_ARRAY_COUNT) + 1;
    M2C_FIELD(array, u32 *, GROW_ARRAY_COUNT) = count;
    array_reserve_capacity(array, count);
    *(s32 *)(M2C_FIELD(array, s32 *, GROW_ARRAY_ITEMS) + (M2C_FIELD(array, u32 *, GROW_ARRAY_COUNT) - 1) * ARRAY_S32_ENTRY_SIZE) = value;
}

/* Remove the s32 at `index` from a growable array: read the value, shift the
 * tail left when needed, decrement the live count and shrink the backing store
 * if the array owns it. Returns the removed value.
 * NOTE (same execution): int_vector_erase_at, array_u8_erase_at and
 * array_vector2u8_erase_at run this same erase-at skeleton with a different
 * element size (the vector2u8 twin writes the removed pair to an out param). */
s32 array_s32_erase_at(GrowableArray *array, s32 index) {
    void array_trim_capacity(void *);
    void array_s32_move_range(void *, s32, s32, s32);
    s32 lastIndex;
    s32 value;

    lastIndex = array->count - 1;
    value = ((s32 *)array->items)[index];
    if (index != lastIndex) {
        array_s32_move_range(array, index + 1, lastIndex, -1);
    }
    array->count = array->count - 1;
    if (array->canFree != 0) {
        array_trim_capacity(array);
    }
    return value;
}

/* Return the byte size of one growth block of a 4-byte-entry growable array:
 * the stride stored at GROW_ARRAY_STRIDE_UNITS times ARRAY_S32_ENTRY_SIZE.
 * NOTE (same execution): int_vector_element_bytes, pair_vec_entry_bytes,
 * array_vector2u8_element_bytes and array_rect2u8_element_bytes read the same
 * stride field and multiply it by their own entry size. */
s32 array_element_size(void *array) {
    return M2C_FIELD(array, s32 *, GROW_ARRAY_STRIDE_UNITS) * ARRAY_S32_ENTRY_SIZE;
}

/* Grow a growable array's backing item buffer so it can hold `count` 4-byte
 * elements: round the request up to a whole strideUnits block, reallocate the
 * item array through the array's custom allocator or effect_realloc, and store
 * the new capacity in bytes.
 * NOTE (same execution): the 2-byte element pair_vec_reserve_capacity and the 8-byte
 * element array_vector2u8_reserve run this same reserve algorithm with a different
 * element size. */
void array_reserve_capacity(void *array, u32 count) {
    void *effect_realloc(void *, s32, s32, s32);
    void *custom_allocator_realloc(void *, s32, s32, s32, void *);
    s32 array_element_size(void *);
    s64 s32_divmod(s32, s32);
    s32 hasRemainder;
    s32 strideUnits;
    s32 elementBytes;
    s32 newCapacity;
    s32 blocks;
    void *allocator;

    if (count <= ((u32)M2C_FIELD(array, u32 *, GROW_ARRAY_CAPACITY) >> 2)) {
        return;
    }
    if (M2C_FIELD(array, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    strideUnits = M2C_FIELD(array, s32 *, GROW_ARRAY_STRIDE_UNITS);
    hasRemainder = ((s32)(s32_divmod(count, strideUnits) >> 32)) != 0;
    elementBytes = array_element_size(array);
    blocks = (s32)s32_divmod(count, strideUnits);
    blocks = hasRemainder + blocks;
    newCapacity = blocks * elementBytes;
    if (newCapacity <= M2C_FIELD(array, s32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    allocator = M2C_FIELD(array, void **, GROW_ARRAY_CUSTOM_ALLOC);
    if (allocator == NULL) {
        M2C_FIELD(array, void **, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(array, void **, GROW_ARRAY_ITEMS), newCapacity, M2C_FIELD(array, s32 *, GROW_ARRAY_ALLOC_TAG), M2C_FIELD(array, s32 *, GROW_ARRAY_ALLOC_LINE));
    } else {
        M2C_FIELD(array, void **, GROW_ARRAY_ITEMS) = custom_allocator_realloc(M2C_FIELD(array, void **, GROW_ARRAY_ITEMS), newCapacity, M2C_FIELD(array, s32 *, GROW_ARRAY_ALLOC_TAG), M2C_FIELD(array, s32 *, GROW_ARRAY_ALLOC_LINE), allocator);
    }
    M2C_FIELD(array, s32 *, GROW_ARRAY_CAPACITY) = newCapacity;
}

/* Shrink a growable array's backing item buffer back to `count * 4` bytes when
 * capacity has more than one stride block of slack, freeing the buffer when
 * count is zero; uses the array's custom allocator when one is set.
 * NOTE (same execution): pair_vec_shrink_capacity (2-byte elements), array_rect2u8_shrink
 * (20-byte elements) and func_020ee7a8 (8-byte elements) run this same trim
 * algorithm with a different element size and a fixed realloc tag. */
void array_trim_capacity(void *arrayPtr) {
    void *effect_realloc(void *, s32, s32, s32);
    void *custom_allocator_realloc(void *, s32, s32, s32, void *);
    GrowableArray *array = arrayPtr;
    s32 strideUnits;
    s32 count;
    void *allocator;

    if (array->canGrow != 0 && (strideUnits = array->strideUnits) != 0) {
        count = array->count;
        if (count > 0) {
            if ((u32)array->capacity <= (u32)((count + strideUnits) << 2)) {
                return;
            }
            array->capacity = count << 2;
            allocator = array->customAlloc;
            if (allocator == NULL) {
                array->items = effect_realloc(array->items, array->capacity, array->allocTag, array->allocLine);
            } else {
                array->items = custom_allocator_realloc(array->items, array->capacity, array->allocTag, array->allocLine, allocator);
            }
        } else {
            array_free_items(arrayPtr);
        }
    }
}

/* memmove-style shifter for an s32 growable array: shifts the inclusive element
 * range [from, to] of `vec` by `delta` slots, copying back-to-front for a
 * non-negative delta and front-to-back for a negative one so overlapping ranges
 * are safe.  array_s32_erase_at calls it with delta -1 to close the gap left by
 * a removal.  Same execution as int_vector_move_range (byte-for-byte identical
 * bodies, also over 4-byte elements); byte_vector_move_range and
 * array_u8_move_range run the same algorithm over 1-byte elements. */
void array_s32_move_range(void *vec, s32 from, s32 to, s32 delta) {
    s32 *src;
    s32 *dst;
    s32 i;
    s32 *items;

    if ((s32)M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) <= 1) {
        return;
    }
    items = M2C_FIELD(vec, s32 **, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = items + to;
        dst = items + (to + delta);
        for (i = to - from; i >= 0; i--) {
            *dst-- = *src--;
        }
    } else {
        src = items + from;
        dst = items + (from + delta);
        for (i = to - from; i >= 0; i--) {
            *dst++ = *src++;
        }
    }
}

/* Construct a hybrid position/entity-ref list: install the pos_list vtable at
 * +0, clear the inline pair count and initialise the overflow pair_vec with
 * `autoShrink`; returns the list. NOTE (same execution): stack_pos_list_init
 * builds the same inline-plus-overflow list with a different vtable and an
 * array_vector2u8 overflow vector; entity_command_base_init installs a vtable
 * and inline list the same way. */
void *pos_list_init(void *list, s32 autoShrink) {
    void pair_vec_init(void *, s32);
    extern M2C_UNK pos_list_vtable;
    M2C_FIELD(list, M2C_UNK **, 0) = &pos_list_vtable;
    M2C_FIELD(list, s32 *, POS_LIST_INLINE_COUNT) = 0;
    pair_vec_init((u8 *)list + POS_LIST_OVERFLOW_VEC, autoShrink);
    return list;
}

/* Non-deleting destructor (vtable slot 00) for a stack-allocated entity-ref
 * (pos_list) array: release only the embedded overflow pair_vec at
 * POS_LIST_OVERFLOW_VEC, leaving the caller-owned stack block alone, and return
 * the block pointer. NOTE (same execution): byte-identical to
 * file_info_type_slot_00, field_dir_grid_destroy and
 * area_of_influence_manager_release, which tear down one owned member without
 * freeing self; stack_array_entity_ref_slot_01 is this teardown plus effect_free. */
s32 stack_array_entity_ref_slot_00(s32 array) {
    M2C_UNK array_entity_ref_slot_00(s32);
    array_entity_ref_slot_00(array + POS_LIST_OVERFLOW_VEC);
    return array;
}

s32 stack_array_entity_ref_slot_01(s32 array) {
    /* Deleting destructor (vtable slot 01) for a stack array of entity refs:
     * destroy the embedded entity-ref vector at +40, then release the array
     * block itself to the effect arena and return the block pointer.
     * NOTE (same execution): stack_array_entity_ref_slot_00 is this teardown
     * without the trailing effect_free; destroy_effect_task_manager,
     * file_info_type_slot_01 and area_of_influence_manager_destroy run the same
     * destroy-member-then-free-self shape with different members/helpers. */
    array_entity_ref_slot_00(array + 40);
    effect_free(array);
    return array;
}

/* Tests only the inline run of the hybrid position list `list` (the pairs at
 * +4, up to POS_LIST_INLINE_CAP of them, counted at +36): returns 1 when any
 * inline pair resolves to the same unit as `ref`, 0 otherwise.  The overflow
 * pairs held in the spill vector are not examined here.
 * NOTE (same execution): pos_list_contains scans the spill pair_vec run, while
 * query_pos_vec_contains and magic_ref_list_contains run this same scan with a
 * different comparator; only the list base/count and comparator differ. */
s32 pos_list_inline_contains(void *list, M2C_UNK ref) {
    s32 same_unit_ref(void *, M2C_UNK);
    u32 index = 0;
    u8 *pair;

    if (index < M2C_FIELD(list, u32 *, POS_LIST_INLINE_COUNT)) {
        pair = (u8 *)list + POS_LIST_INLINE_BASE;
        do {
            if (same_unit_ref(pair, ref) != 0) {
                return 1;
            }
            index++;
            pair += PAIR_VECTOR_ENTRY_SIZE;
        } while (index < M2C_FIELD(list, u32 *, POS_LIST_INLINE_COUNT));
    }
    return 0;
}

/* Returns the total number of Vec2b position pairs in a pos_list: the live
 * inline pairs counted at POS_LIST_INLINE_COUNT plus the pairs spilled into the
 * overflow pair_vec counted at POS_LIST_OVERFLOW_COUNT. NOTE (same execution):
 * board_pos_list_count has the same count-summing shape on the 8-byte
 * ByteBoardPos variant, but with different field offsets; no byte-identical twin. */
s32 pos_list_count(void *list) {
    return M2C_FIELD(list, s32 *, POS_LIST_INLINE_COUNT) + M2C_FIELD(list, s32 *, POS_LIST_OVERFLOW_COUNT);
}

void *pos_list_get_ref(void *list, s32 index) {
    s32 inlineCount;

    /* Return a pointer to the 2-byte Vec2b pair at logical `index` in a hybrid pos_list:
     * inline pairs live at POS_LIST_INLINE_BASE while index is below POS_LIST_INLINE_COUNT,
     * otherwise they spill into the overflow pair_vec's item buffer at POS_LIST_OVERFLOW_ITEMS.
     * NOTE (same execution): pos_list_get_ref_at (aliased pos_list_ref_at) is a byte-identical twin. */
    inlineCount = M2C_FIELD(list, s32 *, POS_LIST_INLINE_COUNT);
    if (index < inlineCount) {
        return list + POS_LIST_INLINE_BASE + (index * PAIR_VECTOR_ENTRY_SIZE);
    }
    return M2C_FIELD(list, s32 *, POS_LIST_OVERFLOW_ITEMS) + ((index - inlineCount) * PAIR_VECTOR_ENTRY_SIZE);
}

/* Return a pointer to the 2-byte Vec2b pair at logical `index` in a hybrid pos_list:
 * inline pairs live at POS_LIST_INLINE_BASE while index is below POS_LIST_INLINE_COUNT,
 * otherwise they spill into the overflow pair_vec's item buffer at POS_LIST_OVERFLOW_ITEMS.
 * NOTE (same execution): pos_list_get_ref in this file has this exact body; the header also
 * aliases this symbol as pos_list_ref_at. */
void *pos_list_get_ref_at(void *list, s32 index) {
    s32 inlineCount;

    inlineCount = M2C_FIELD(list, s32 *, POS_LIST_INLINE_COUNT);
    if (index < inlineCount) {
        return list + POS_LIST_INLINE_BASE + (index * PAIR_VECTOR_ENTRY_SIZE);
    }
    return M2C_FIELD(list, s32 *, POS_LIST_OVERFLOW_ITEMS) + ((index - inlineCount) * PAIR_VECTOR_ENTRY_SIZE);
}

void pos_list_clear(void *list) {
    M2C_UNK entity_ref_list_clear(void *);
    /* Clear a hybrid position list: zero the inline pair count and, when pairs
     * have spilled into the overflow pair_vec, clear that vector too.
     * NOTE (same execution): board_pos_list_clear_guarded runs the same
     * zero-count-then-clear-if-nonempty sequence on a tagged-position list. */
    M2C_FIELD(list, s32 *, POS_LIST_INLINE_COUNT) = 0;
    if (M2C_FIELD(list, s32 *, POS_LIST_OVERFLOW_COUNT) == 0) {
        return;
    }
    entity_ref_list_clear(list + POS_LIST_OVERFLOW_VEC);
}
