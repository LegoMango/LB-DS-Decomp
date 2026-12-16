/* 70 functions from 0x020EDB50 to 0x020EEB1C (main), found by ds-decomp. */
/* Generic container templates: 32-bit, byte and 8-byte-pair dynamic vectors
 * plus bitset/flag-array variants, sharing growth/insert/remove helpers. */
#include "common.h"

/* Likely name: IntVector_Dtor
 * Installs the int-vector vtable g_int_vector_vtable and destroys its storage. */
M2C_UNK **array_u32_slot_00(M2C_UNK **vector) {
    M2C_UNK int_vector_free_storage();
    extern M2C_UNK g_int_vector_vtable;

    /* Non-deleting destructor for a 4-byte-entry int vector (GrowableArray):
     * install the int-vector vtable, release the owned item buffer through
     * int_vector_free_storage and return the vector object.
     * NOTE (same execution): bit_array2_d_slot_00, array_vector2u8_slot_00 and
     * s_list_dtor share this install-vtable / release-storage / return-self
     * skeleton; int_vector_delete is the same sequence plus effect_free(self). */
    *vector = &g_int_vector_vtable;
    int_vector_free_storage();
    return vector;
}

/* Deleting destructor for a 4-byte-entry int vector (a GrowableArray): installs
 * the int-vector vtable, destroys the owned item buffer and frees the vector
 * object itself.
 * NOTE (same execution): bit_array_delete, array_u8_slot_01 and
 * array_vector2u8_slot_01 install a vtable, release owned storage and free the
 * object with this same sequence; only the vtable and release helper differ. */
M2C_UNK **int_vector_delete(M2C_UNK **self) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK int_vector_free_storage();
    extern M2C_UNK g_int_vector_vtable;
    *self = &g_int_vector_vtable;
    int_vector_free_storage();
    effect_free(self);
    return self;
}

/* Copies every element from `source` into `self`: zeroes the destination count,
 * copies the source count, reserves room for that many 4-byte elements, memcpy's
 * the element array, then trims the backing store down to the live count.
 * NOTE (same execution): func_020ee50c (8-byte pair vector), array_u8_copy_assign
 * (byte vector) and array_rect2u8_assign (20-byte records) run this same
 * reset-count / copy-count / reserve / memcpy / trim sequence; only the entry
 * size and the per-family helpers differ. */
void *int_vector_copy_assign(void *self, void *source) {
    void int_vector_reset_count(void *);
    void int_vector_reserve(void *, u32);
    void int_vector_trim_capacity(void *);
    M2C_UNK msl_memcpy(s32, s32, s32);
    u32 length;
    int_vector_reset_count(self);
    length = M2C_FIELD(source, u32 *, GROW_ARRAY_COUNT);
    M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) = length;
    int_vector_reserve(self, length);
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * INT_VECTOR_ENTRY_SIZE);
    int_vector_trim_capacity(self);
    return self;
}

/* Clears an int vector's live count and releases its owned buffer. */
void int_vector_clear(void *vector) {
    void int_vector_reset_count(void *);
    M2C_UNK int_vector_free_storage(void *);
    /* Clear an int vector: zero its live element count, then free the owned item
     * buffer and reset the storage fields when the vector is growable and has a
     * nonzero element stride.
     * NOTE (same execution): array_u8_clear, array_vector2u8_clear and
     * gfx_list_clear run this same reset-count-then-conditional-free sequence. */
    int_vector_reset_count(vector);
    if ((M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) && (M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        int_vector_free_storage(vector);
    }
}

/* Resets an int vector's live element count to zero without touching its item
 * buffer or capacity (the reset-count helper used by copy-assignment).
 * NOTE (same execution): array_reset_count, array_u8_reset_count,
 * byte_vector_reset_count, array_rect2u8_reset_count, int_vector_reset_count's
 * siblings magic_ref_list_reset_count, array_vector2u8_reset_count and
 * entity_ref_list_reset_count zero this same GrowableArray.count field; only the
 * family name differs. */
void int_vector_reset_count(void *self) {
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
}

/* Frees an int vector's owned item buffer when GROW_ARRAY_CAN_GROW is set, then
 * clears its items pointer, byte capacity and live count.
 * NOTE (same execution): array_u8_free_items, pair_vector_free_storage and
 * array_vector2u8_free_items (func_020ee584) free and clear the same three
 * GrowableArray fields with this exact body. */
M2C_UNK int_vector_free_storage(void *vector) {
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

/* Linear membership search over a 4-byte int vector: returns 1 when value is
 * present in the vector's array, else 0.
 * NOTE (same execution): array_s32_contains runs this identical linear search;
 * only the parameter/local names differ. */
s32 int_vector_contains(void *vector, s32 value) {
    u32 i = 0;
    while (i < *(volatile u32 *)((u8 *)vector + GROW_ARRAY_COUNT)) {
        s32 element = (*(s32 **)((u8 *)vector + GROW_ARRAY_ITEMS))[i];
        if (value == element) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

/* Returns 1 when the int vector's live element count (GROW_ARRAY_COUNT) is zero,
 * else 0.
 * NOTE (same execution): array_u8_is_empty, array_vector2u8_is_empty,
 * c_list_is_empty, pair_vec_is_empty and d_list_is_empty test the same count-at-+8
 * field with this identical body. */
s32 int_vector_is_empty(void *vector) {
    if (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) == 0) {
        return 1;
    }
    return 0;
}

/* Appends `value` to a 4-byte int vector: bumps the live count at
 * GROW_ARRAY_COUNT, reserves capacity for the new count through
 * int_vector_reserve, then writes `value` into the new tail slot at
 * GROW_ARRAY_ITEMS + (count - 1) * INT_VECTOR_ENTRY_SIZE.
 * NOTE (same execution): array_s32_push in main_020EEB1C.c is the byte-identical
 * generic-array twin; only the reserve helper's name differs. */
void int_vector_push(void *self, s32 value) {
    void int_vector_reserve(void *, u32);
    u32 count = M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) + 1;
    M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) = count;
    int_vector_reserve(self, count);
    *(s32 *)(M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) + (M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) - 1) * INT_VECTOR_ENTRY_SIZE) = value;
}

s32 int_vector_erase_at(void *vec, s32 index) {
    void int_vector_trim_capacity(void *);
    void int_vector_move_range(void *, s32, s32, s32);
    s32 lastIndex;
    s32 value;

    /* Removes and returns the 4-byte element at `index` from an int vector: reads
     * the value, shifts the tail down one slot with int_vector_move_range when the
     * element is not the last, drops the live count, and trims the backing store
     * when the vector owns it (GROW_ARRAY_CAN_FREE).
     * NOTE (same execution): array_s32_erase_at / array_u8_erase_at /
     * array_vector2u8_erase_at use the same shift-then-drop removal on their own
     * element arrays; only the move and trim helpers differ. */
    lastIndex = M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) - 1;
    value = *(s32 *)(M2C_FIELD(vec, s32 *, GROW_ARRAY_ITEMS) + index * INT_VECTOR_ENTRY_SIZE);
    if (index != lastIndex) {
        int_vector_move_range(vec, index + 1, lastIndex, -1);
    }
    M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) = M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) - 1;
    if (M2C_FIELD(vec, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        int_vector_trim_capacity(vec);
    }
    return value;
}

/* Returns the byte size of one growth block of a 4-byte int vector: the stride
 * at GROW_ARRAY_STRIDE_UNITS (elements per growth unit) times
 * INT_VECTOR_ENTRY_SIZE.  SAME EXECUTION: array_element_size (main_020EEB1C.c)
 * is byte-identical, computing the same stride * 4 product for the generic
 * 4-byte growable array. */
s32 int_vector_growth_bytes(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) * INT_VECTOR_ENTRY_SIZE;
}

/* Integer-vector reserve: grows the backing array so it can hold at least count
 * 4-byte elements, rounding the byte capacity up to a whole growth block and
 * reallocating through g_int_vector_alloc_tag.  NOTE (same execution): the same
 * growth/rounding skeleton as array_u8_reserve, byte_vector_reserve and
 * array_vector2u8_reserve; they differ only in the element-size shift of the
 * initial capacity check and in the realloc tag/line. */
void int_vector_reserve(void *vector, u32 count) {
    s32 effect_realloc(s32, s32, M2C_UNK *, M2C_UNK);
    s64 s32_divmod(s32, s32);
    extern M2C_UNK g_int_vector_alloc_tag;
    s32 roundUp;
    s32 elementSize;
    s32 elementBytes;
    s32 newSize;
    s32 chunks;

    if (count <= ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >> 2)) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    elementSize = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    roundUp = ((s32)(s32_divmod(count, elementSize) >> 32)) != 0;
    elementBytes = int_vector_growth_bytes(vector);
    chunks = (s32)s32_divmod(count, elementSize);
    chunks = roundUp + chunks;
    newSize = chunks * elementBytes;
    if (newSize <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newSize, &g_int_vector_alloc_tag, 212);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newSize;
}

/* Shrinks an int vector's backing store to fit its live count after a removal:
 * do nothing when growth is disabled or the excess is under one stride block,
 * otherwise reallocate to count * 4 bytes; an empty vector has its buffer freed.
 * NOTE (same execution): pair_vec_shrink_capacity (2-byte), pair_vector_shrink /
 * func_020ecf34 (2-byte), func_020ed58c (2-byte) and func_020ee7a8 (8-byte) run
 * the same trim-or-free sequence; only the entry size and realloc tag differ. */
void int_vector_trim_capacity(void *self) {
    s32 func_020edc10(void *);
    s32 effect_realloc(s32, s32, M2C_UNK *, s32);
    extern M2C_UNK g_int_vector_alloc_tag;
    s32 count;
    s32 growth;
    u32 bytes;

    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        growth = M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS);
        if (growth != 0) {
            count = M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT);
            if (count > 0) {
                if ((u32) M2C_FIELD(self, u32 *, GROW_ARRAY_CAPACITY) <= (u32) ((count + growth) * INT_VECTOR_ENTRY_SIZE)) {
                    return;
                }
                bytes = count * INT_VECTOR_ENTRY_SIZE;
                M2C_FIELD(self, u32 *, GROW_ARRAY_CAPACITY) = bytes;
                M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), bytes, &g_int_vector_alloc_tag, GROW_ARRAY_REALLOC_LINE);
                return;
            }
            func_020edc10(self);
        }
    }
}

/* In-place memmove-style shifter for an int (4-byte) vector: slides the inclusive
 * index range [from, to] by `delta` slots, copying back-to-front for a non-negative
 * delta and front-to-back for a negative one so overlapping ranges are safe.
 * NOTE (same execution): byte-for-byte identical to array_s32_move_range; the same
 * range-shift algorithm with a different element stride/copied fields also appears
 * in array_u8_move_range, array_vector2u8_move_range and func_020ecb54. */
void int_vector_move_range(void *vec, s32 from, s32 to, s32 delta) {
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

/* Initializes an empty byte vector: installs g_byte_vector_vtable at +0, zeroes
 * the item pointer/count/capacity, sets the stride/growth to 16 and writes the
 * growth and auto-shrink flags.
 * NOTE (same execution): array_u32_init, array_vector2u8_init and array_spell_ref_init
 * run this same init skeleton; only the vtable pointer differs. */
void array_u8_init(void *self, s8 autoShrink) {
    extern M2C_UNK g_byte_vector_vtable;
    M2C_FIELD(self, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_byte_vector_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Initialise an empty byte vector with an explicit growth value: install the
 * byte-vector vtable, zero the item pointer/count/capacity, store `growth` as the
 * stride in 4-byte words, enable growth and record `autoShrink` as the flag.
 * NOTE (same execution): array_u8_init, array_vector2u8_init, array_u32_init,
 * entity_ref_list_init and func_020edae0 run this same install-and-zero skeleton;
 * only the vtable, the default/explicit stride and the flag bytes differ. */
void array_u8_init_growth(GrowableArray *vector, s32 growth, s8 autoShrink) {
    extern M2C_UNK g_byte_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_byte_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = growth;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Wraps an external byte buffer in a non-owning byte vector: installs the byte-vector
 * vtable, points the items array at `buffer`, sets count and byte capacity to `count`,
 * clears the stride/growth flag and copies autoShrink into the free-on-clear flag.
 * NOTE (same execution): array_u8_init_growth (explicit growth) and array_u8_init install
 * the same byte-vector vtable and flag layout. */
void array_u8_init_from_buffer(GrowableArray *vector, s32 buffer, s32 count, s8 autoShrink) {
    extern M2C_UNK g_byte_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_byte_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = count;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = 0;
    M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) = 0;
    M2C_FIELD(vector, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = buffer;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = count;
}

/* Initialize a byte vector with `count` copies of fillByte[0]: clear any old
 * contents, allocate and own a byte buffer through the array_u8 alloc tag, set
 * its capacity/count/growth, then fill the buffer byte by byte.
 * NOTE (same execution): no byte-identical twin; the setup and fill loop are
 * shared with pair_vec_init_filled (main_020EBB70.c), which stores 2-byte pairs. */
void array_u8_init_filled(void *vector, s32 count, u8 *fillByte, s32 growth) {
    s32 effect_alloc(s32, void *, s32);
    void array_u8_clear(void *);
    extern M2C_UNK g_array_u8_alloc_tag;
    s32 i;
    s32 buffer;

    array_u8_clear(vector);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = count;
    if (count == 0) {
        buffer = 0;
    } else {
        buffer = effect_alloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY), &g_array_u8_alloc_tag, 72);
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = buffer;
    M2C_FIELD(vector, volatile s32 *, GROW_ARRAY_COUNT) = count;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = growth;
    M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    i = 0;
    if (count <= 0) {
        return;
    }
    do {
        *(u8 *)(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + i) = fillByte[0];
        i += 1;
    } while (i < count);
}

/* Copy-constructs the byte vector at `vector` from `source`: installs g_byte_vector_vtable,
 * clears the item pointer/count/capacity, inherits the source's element-size stride, claims
 * ownership of the buffer, then copies the bytes through array_u8_copy_assign.
 * NOTE (same execution): int_vector_copy_assign and array_vector2u8_copy_ctor run this same
 * install-then-copy construction skeleton with a different vtable, stride and copy helper. */
void *array_u8_copy_ctor(void *vector, void *source) {
    M2C_UNK array_u8_copy_assign(void *, void *);
    extern M2C_UNK g_byte_vector_vtable;
    M2C_FIELD(vector, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_byte_vector_vtable;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = M2C_FIELD(source, s32 *, GROW_ARRAY_STRIDE_UNITS);
    M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    array_u8_copy_assign(vector, source);
    return vector;
}

/* Assigns another byte vector's contents to this one: copies the source's live
 * count, reserves room and copies the item bytes with msl_memcpy, then trims the
 * backing store (public alias array_u8_assign).  Like array_u8_copy_assign but
 * without its initial count reset, and returns void.
 * NOTE (same execution): array_u8_copy_assign / byte_vector_assign run this same
 * copy-count / reserve / memcpy / trim sequence with an extra reset step; the
 * int, 8-byte-pair and record vectors use the same skeleton with other helpers. */
void array_u8_assign(void *vector, void *source) {
    void array_u8_reserve();
    void array_u8_shrink(void *);

    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = (s32) M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    array_u8_reserve();
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT));
    array_u8_shrink(vector);
}

/* Byte-vector non-deleting destructor: restores the byte-vector vtable at offset 0,
 * releases the owned item buffer through array_u8_free_items and returns the vector
 * pointer, leaving the object itself alive for array_u8_slot_01 to free.
 * NOTE (same execution): array_u32_slot_00, array_vector2u8_slot_00,
 * bit_array2_d_slot_00 and s_list_dtor reinstall a vtable, release owned
 * storage and return self with this same sequence; only the vtable and the
 * release helper differ. */
M2C_UNK **byte_vector_dtor(M2C_UNK **vector) {
    M2C_UNK array_u8_free_items();
    extern M2C_UNK g_byte_vector_vtable;
    *vector = &g_byte_vector_vtable;
    array_u8_free_items();
    return vector;
}

/* Byte-vector deleting destructor (vtable slot 1): installs g_byte_vector_vtable
 * at offset 0, releases the owned item buffer through array_u8_free_items, then
 * frees the vector object itself with effect_free and returns the freed pointer.
 * NOTE (same execution): int_vector_delete, array_vector2u8_delete,
 * bit_array2_d_slot_01 and s_list_slot_01 run this same install-vtable /
 * free-items / effect_free deleting-destructor sequence. */
M2C_UNK **array_u8_slot_01(M2C_UNK **vector) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK array_u8_free_items();
    extern M2C_UNK g_byte_vector_vtable;
    *vector = &g_byte_vector_vtable;
    array_u8_free_items();
    effect_free(vector);
    return vector;
}

/* Byte-vector copy assignment: replaces this vector's contents with `source`'s.
 * Resets the live count, copies the source count, reserves capacity, copies the
 * item bytes with msl_memcpy and trims the backing store, then returns self.
 * NOTE (same execution): byte_vector_assign (byte-for-byte identical body),
 * int_vector_copy_assign, array_vector2u8_copy_assign, array_rect2u8_assign and
 * pair_vec_copy_assign all run the same reset-count / copy-count / reserve /
 * memcpy / trim sequence with different entry sizes and per-family helpers. */
M2C_UNK array_u8_copy_assign(void *vector, void *source) {
    void array_u8_reset_count(void *);
    void array_u8_reserve();
    void array_u8_shrink(void *);
    M2C_UNK msl_memcpy(s32, s32, s32);

    array_u8_reset_count(vector);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    array_u8_reserve(vector);
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT));
    array_u8_shrink(vector);
    return (M2C_UNK)vector;
}

/* Clears a byte GrowableArray: zero the live count, then free its item buffer
 * when the array is growable and has a nonzero element stride (i.e. was built).
 * NOTE (same execution): gfx_list_clear, array_vector2u8_clear and func_020edbd8
 * (the int-vector clear) run this same reset-count / conditional-free body;
 * only the family's reset-count and free-items helpers differ. */
void array_u8_clear(void *vector) {
    void array_u8_reset_count(void *);
    M2C_UNK array_u8_free_items(void *);
    array_u8_reset_count(vector);
    if ((M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) && (M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        array_u8_free_items(vector);
    }
}

/* Resets a byte vector's live element count to zero without touching its item
 * buffer or capacity (the reset-count helper used by copy-assignment).
 * NOTE (same execution): array_reset_count, int_vector_reset_count,
 * byte_vector_reset_count, array_rect2u8_reset_count, array_vector2u8_reset_count,
 * magic_ref_list_reset_count and entity_ref_list_reset_count zero this same
 * GrowableArray.count field; only the family name differs. */
void array_u8_reset_count(void *self) {
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
}

/* Frees a byte vector's owned item buffer when GROW_ARRAY_CAN_GROW is set, then
 * clears its items pointer, byte capacity and live count to zero.
 * NOTE (same execution): int_vector_free_storage (func_020edc10),
 * pair_vector_free_storage and array_vector2u8_free_items run this identical
 * free-and-clear skeleton on their own item pointers. */
M2C_UNK array_u8_free_items(void *self) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Returns 1 when value occurs in the byte growable array, 0 otherwise.
 * NOTE (same execution): array_u8_index_of walks the same array with the same
 * loop and casts, differing only in returning the index (or -1) instead of a
 * boolean. */
s32 array_u8_contains(void *vec, s32 value) {
    u32 i;

    i = 0;
    while (i < M2C_FIELD(vec, volatile u32 *, GROW_ARRAY_COUNT)) {
        if (value == M2C_FIELD(vec, u8 **, GROW_ARRAY_ITEMS)[i]) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

s32 array_u8_index_of(void *vec, s32 value) {
    /* Linear search of a byte vector: return the index of the first byte equal
     * to value, or -1 when the vector is empty or no byte matches.
     * NOTE (same execution): array_u8_contains walks the same array with the
     * same loop and casts, returning 1/0 instead of the index/-1;
     * array_u16_index_of, array_s32_search and byte_vector_index_of use the
     * same scan with wider elements or a variadic byte argument. */
    u32 i;

    i = 0;
    while (i < M2C_FIELD(vec, volatile u32 *, GROW_ARRAY_COUNT)) {
        if (value == M2C_FIELD(vec, u8 **, GROW_ARRAY_ITEMS)[i]) {
            return i;
        }
        i += 1;
    }
    return -1;
}

/* Returns 1 when the byte vector has no live elements (its count is zero), else 0.
 * NOTE (same execution): int_vector_is_empty, array_vector2u8_is_empty,
 * c_list_is_empty, d_list_is_empty and pair_vec_is_empty test the same count field
 * with this identical 1/0 return shape. */
s32 array_u8_is_empty(GrowableArray *array) {
    if (array->count == 0) {
        return 1;
    }
    return 0;
}

/* Append one byte to a growable u8 array: bump GROW_ARRAY_COUNT, reserve room for
 * the new count through array_u8_reserve, then write `value` into the new last
 * slot of the GROW_ARRAY_ITEMS buffer.
 * NOTE (same execution): array_s32_push, array_rect2u8_push, func_020edc90
 * (IntVector_PushBack) and array_vector2u8_push run the same count-bump / reserve
 * / store-tail sequence with their own entry sizes and reserve helpers. */
void array_u8_push(void *self, s8 value) {
    void array_u8_reserve();
    u32 count = M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) + 1;
    u32 index;
    u8 *bytes;

    M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) = count;
    array_u8_reserve(self, count);
    index = M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) - 1;
    bytes = (u8 *)M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS);
    bytes[index] = value;
}

/* Appends every byte of `source` onto the end of `array`. Returns immediately
 * when the source is empty; otherwise grows the live count, reserves capacity
 * for the new total through array_u8_reserve and copies the source bytes to
 * just past the old end of the destination's item array.
 * NOTE (same execution): pair_vec_append (main_020EBB70.c) runs the same
 * bail-if-empty / count-bump / reserve-then-copy sequence for 2-byte entries. */
void array_u8_append(GrowableArray *array, GrowableArray *source) {
    void array_u8_reserve();
    M2C_UNK msl_memcpy(s32, s32, s32);
    s32 oldCount;
    s32 count;

    count = source->count;
    if (count <= 0) {
        return;
    }
    oldCount = array->count;
    array->count = oldCount + count;
    array_u8_reserve(array, oldCount + count);
    msl_memcpy(source->items, (u8 *)array->items + oldCount, source->count);
}

/* Likely name: ByteVector_RemoveAt
 * Removes and returns the byte at `index` from a growable byte array: read the old
 * byte, slide the tail down one slot, decrement the live count and trim the
 * backing store when GROW_ARRAY_CAN_FREE is set.
 * NOTE (same execution): int_vector_erase_at / array_s32_erase_at and
 * array_vector2u8_erase_at run the identical read / move-range / count-decrement /
 * optional-shrink sequence with wider entries; no byte-identical whole-function
 * twin is known. */
u8 array_u8_erase_at(void *vector, s32 index) {
    void array_u8_shrink(void *);
    void array_u8_move_range(void *, s32, s32, s32);
    s32 lastIndex;
    u8 value;

    lastIndex = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    value = *(u8 *)(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + index);
    if (index != lastIndex) {
        array_u8_move_range(vector, index + 1, lastIndex, -1);
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        array_u8_shrink(vector);
    }
    return value;
}

/* Returns the byte size of one growth block of a byte vector: a byte vector's
 * entries are one byte wide, so the stride at GROW_ARRAY_STRIDE_UNITS is already
 * the block size in bytes.
 * NOTE (same execution): byte_vector_element_bytes (main_020ECB54.c) has an
 * identical body; int_vector_growth_bytes, array_vector2u8_element_bytes,
 * array_rect2u8_element_bytes and array_element_size read this same stride field
 * with their own entry size. */
s32 array_u8_element_bytes(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
}

/* Byte-vector (array_u8) reserve: grows the backing byte array so it can hold at
 * least count bytes, rounding the byte capacity up to a whole growth block and
 * reallocating through g_array_u8_alloc_tag.  NOTE (same execution): identical to
 * byte_vector_reserve (same body; only the realloc line tag and alloc tag differ);
 * int_vector_reserve and func_020ee718 share the same growth/rounding skeleton with a
 * different element-size shift in the initial capacity check. */
void array_u8_reserve(void *vector, u32 count) {
    s32 effect_realloc(s32, s32, M2C_UNK *, s32);
    s64 s32_divmod(s32, s32);
    s32 array_u8_element_bytes(void *);
    extern M2C_UNK g_array_u8_alloc_tag;
    s32 roundUp;
    s32 elementSize;
    s32 elementBytes;
    s32 newSize;
    s32 chunks;

    if ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >= count) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    elementSize = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    roundUp = ((s32)(s32_divmod(count, elementSize) >> 32)) != 0;
    elementBytes = array_u8_element_bytes(vector);
    chunks = (s32)s32_divmod(count, elementSize);
    chunks = roundUp + chunks;
    newSize = chunks * elementBytes;
    if (newSize <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newSize, &g_array_u8_alloc_tag, 252);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newSize;
}

/* Trims an array_u8 (byte-vector) backing buffer to its live byte count after a
 * removal, reallocating through g_array_u8_alloc_tag; frees the buffer entirely
 * when the vector is empty and does nothing when growth is disabled, the growth
 * step is zero, or the excess capacity is under one growth block.
 * NOTE (same execution): byte_vector_shrink (main_020ECB54.c) has the same body,
 * differing only in its alloc tag and realloc line; array_vector2u8_shrink_storage,
 * pair_vec_shrink_capacity, pair_vector_shrink_storage, pair_vector_b_shrink and
 * func_020eddb0 (int vectors) run the same trim-or-free sequence with different
 * element sizes and tags. */
void array_u8_shrink(void *vector) {
    s32 effect_realloc(s32, s32, M2C_UNK *, s32);
    M2C_UNK array_u8_free_items(void *);
    extern M2C_UNK g_array_u8_alloc_tag;
    s32 count;
    s32 growthStep;

    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        growthStep = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
        if (growthStep != 0) {
            count = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT);
            if (count > 0) {
                if ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) <= (u32)(count + growthStep)) {
                    return;
                }
                M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)count;
                M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), count, &g_array_u8_alloc_tag, ARRAY_U8_REALLOC_LINE);
                return;
            }
            array_u8_free_items(vector);
        }
    }
}

/* Replace a byte vector's contents with `byteCount` bytes copied from `source`.
 * Reserve room using the source's stored count, copy the bytes, record the new
 * live count and trim any excess capacity.
 * NOTE (same execution): array_u8_copy_assign / byte_vector_assign and the
 * int_vector / array_vector2u8 assign helpers run the same reserve / memcpy /
 * set-count / shrink skeleton; this variant takes an explicit byte count and
 * leaves the destination's vtable and stride untouched. */
void array_u8_copy_from(void *vector, void *source, s32 byteCount) {
    array_u8_reserve(vector, M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT));
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), byteCount);
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = byteCount;
    array_u8_shrink(vector);
}

/* Erases the first `numToErase` bytes of a growable byte array: slides the
 * remaining bytes down, lowers the live count, and shrinks the backing store
 * when GROW_ARRAY_CAN_FREE is set.  NOTE (same execution): shares the
 * move-range / count-adjust / shrink skeleton with array_u8_erase_at and
 * array_vector2u8_erase_at; those remove one element at an index (and use a
 * wider element) rather than trimming the front. */
void array_u8_erase_front(void *vector, s32 numToErase) {
    void array_u8_move_range(void *, s32, s32, s32);
    s32 newCount;
    s32 oldCount;

    oldCount = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT);
    if (oldCount > numToErase) {
        if (numToErase > 0) {
            array_u8_move_range(vector, numToErase, oldCount - 1, 0 - numToErase);
            M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = (s32) (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - numToErase);
        }
    } else if (oldCount == numToErase) {
        newCount = oldCount - numToErase;
        M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = newCount;
        if (newCount < 0) {
            M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = 0;
        }
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_FREE) == 0) {
        return;
    }
    array_u8_shrink(vector);
}

/* Shifts the inclusive byte range [from, to] of `self` by `delta` positions
 * (memmove-style): back-to-front when shifting up so overlapping ranges are
 * safe, front-to-back when shifting down.  Same execution as
 * byte_vector_move_range in main_020ECB54.c (byte-for-byte identical body). */
void array_u8_move_range(void *self, s32 from, s32 to, s32 delta) {
    u8 *src;
    u8 *dst;
    s32 n;
    s32 base;
    if (M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) <= 1)
        return;
    base = M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = (u8 *)(base + to);
        dst = (u8 *)(base + (to + delta));
        for (n = to - from; n >= 0; n--) {
            *dst-- = *src--;
        }
    } else {
        src = (u8 *)(base + from);
        dst = (u8 *)(base + (from + delta));
        for (n = to - from; n >= 0; n--) {
            *dst++ = *src++;
        }
    }
}

/* Initializes an empty 8-byte pair (vector2u8) growable vector: installs the
 * pair-vector vtable at +0, zeroes the item pointer/count/capacity, sets the
 * stride/growth to 16 and writes the growth and auto-shrink flags.
 * NOTE (same execution): array_u8_init, array_u32_init, array_spell_ref_init and
 * array_u8_init_growth run this same init skeleton; only the vtable/growth differs. */
void array_vector2u8_init(void *self, s8 autoShrink) {
    extern M2C_UNK g_pair_vector_vtable;
    M2C_FIELD(self, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_pair_vector_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Clears an 8-byte-pair (array_vector2u8) growable vector, then stores `growth`
 * as its stride/growth unit in 4-byte words at GROW_ARRAY_STRIDE_UNITS.
 * NOTE (same execution): the entity-ref pair-vector helper in main_020EBB70.c
 * runs this same clear-then-store sequence on an entity-ref list. */
void array_vector2u8_clear_and_set_growth(void *vector, s32 growth) {
    void array_vector2u8_clear();
    array_vector2u8_clear();
    M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) = growth;
}

/* Copy-constructs an 8-byte pair vector: installs the pair-vector vtable, clears
 * its item pointer, count and capacity, inherits the source's growth unit, enables
 * growth and copies the source's items via array_vector2u8_copy_assign.
 * NOTE (same execution): byte_vector_copy_ctor and int_vector_copy_assign run the
 * same install-then-assign sequence; only the vtable, entry size and assign
 * helper differ. */
void *array_vector2u8_copy_ctor(void *self, void *source) {
    M2C_UNK array_vector2u8_copy_assign(void *, void *);
    extern M2C_UNK g_pair_vector_vtable;
    M2C_FIELD(self, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_pair_vector_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = M2C_FIELD(source, s32 *, GROW_ARRAY_STRIDE_UNITS);
    M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) = 1;
    array_vector2u8_copy_assign(self, source);
    return self;
}

/* Non-deleting destructor (vtable slot 00) for an 8-byte-pair (board-position)
 * vector: restore the pair-vector vtable and release the owned item buffer without
 * freeing the vector object. NOTE (same execution): array_u32_slot_00,
 * array_u8_slot_00, bit_array_dtor and bit_array2_d_slot_00 share this
 * install-vtable / release-storage / clear-pointer / return-self skeleton; only
 * the vtable and release helper differ. array_vector2u8_delete runs the same
 * chain plus a closing effect_free of the vector itself. */
M2C_UNK **array_vector2u8_slot_00(M2C_UNK **self) {
    M2C_UNK array_vector2u8_free_items();
    extern M2C_UNK g_pair_vector_vtable;
    *self = &g_pair_vector_vtable;
    array_vector2u8_free_items();
    return self;
}

/* Deleting destructor for an 8-byte-pair (board-position) vector: installs the
 * pair-vector vtable, destroys the owned item buffer and frees the vector object.
 * NOTE (same execution): int_vector_delete, array_u8_slot_01, bit_array_delete and
 * s_list_slot_01 install a vtable, release owned storage and free the object with
 * this same sequence; only the vtable and the free-items helper differ. */
M2C_UNK **array_vector2u8_delete(M2C_UNK **vector) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK array_vector2u8_free_items();
    extern M2C_UNK g_pair_vector_vtable;
    *vector = &g_pair_vector_vtable;
    array_vector2u8_free_items();
    effect_free(vector);
    return vector;
}

/* Copies every 8-byte board-position entry from `source` into `self`: resets the
 * destination count, copies the source count, reserves that many entries, copies
 * count*8 bytes with msl_memcpy and trims the backing store through
 * array_vector2u8_shrink_storage.  NOTE (same execution): int_vector_copy_assign
 * (4-byte entries), byte_vector_assign (1-byte) and pair_vec_copy_assign (2-byte)
 * run the same reset/count/reserve/memcpy/trim sequence with different entry sizes
 * and per-family reset/reserve/shrink helpers. */
M2C_UNK array_vector2u8_copy_assign(void *self, void *source) {
    void array_vector2u8_reset_count(void *);
    void array_vector2u8_reserve(void *, u32);
    void array_vector2u8_shrink_storage(void *);
    M2C_UNK msl_memcpy(s32, s32, s32);
    u32 length;
    array_vector2u8_reset_count(self);
    length = M2C_FIELD(source, u32 *, ARRAY_VECTOR2U8_COUNT);
    M2C_FIELD(self, u32 *, ARRAY_VECTOR2U8_COUNT) = length;
    array_vector2u8_reserve(self, length);
    msl_memcpy(M2C_FIELD(source, s32 *, ARRAY_VECTOR2U8_LIST), M2C_FIELD(self, s32 *, ARRAY_VECTOR2U8_LIST), M2C_FIELD(source, s32 *, ARRAY_VECTOR2U8_COUNT) * ARRAY_VECTOR2U8_ENTRY_SIZE);
    array_vector2u8_shrink_storage(self);
    return self;
}

/* Clears an array_vector2u8 board-position vector: reset the live count, then
 * release the owned item buffer when the vector owns storage and has a non-zero
 * element stride. NOTE (same execution): byte_vector_clear_if_owned,
 * magic_ref_list_clear, gfx_list_clear, func_020ee07c and func_020edbd8 run this
 * same clear-if-owned skeleton with different reset/free helpers. */
void array_vector2u8_clear(void *self) {
    void array_vector2u8_reset_count(void *);
    M2C_UNK array_vector2u8_free_items(void *);
    array_vector2u8_reset_count(self);
    if ((M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) && (M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        array_vector2u8_free_items(self);
    }
}

/* Reset an array_vector2u8 board-position vector's live element count to zero,
 * leaving its item buffer and capacity untouched (the vtable's clear-count op).
 * NOTE (same execution): magic_ref_list_reset_count, entity_ref_list_reset_count,
 * array_reset_count, array_u8_reset_count, byte_vector_reset_count,
 * array_rect2u8_reset_count and int_vector_reset_count zero this same
 * GrowableArray.count field; only the family name differs. */
void array_vector2u8_reset_count(void *list) {
    ((GrowableArray *)list)->count = 0;
}

/* Releases an array_vector2u8's owned backing buffer when GROW_ARRAY_CAN_GROW is
 * set, then clears its item pointer, byte capacity and live count and returns 0.
 * NOTE (same execution): pair_vector_free_storage, byte_vector_free_items,
 * array_u8_free_items, array_u16_free_items and func_020edc10 release and clear
 * the same GrowableArray fields with this identical body. */
s32 array_vector2u8_free_items(void *self) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Returns 1 when the board pair (x/y at BOARD_POS_X/BOARD_POS_Y) is present in
 * the array_vector2u8, scanning its 8-byte entries.
 * NOTE (same execution): array_vector2u8_index_of walks the same entries and
 * compares the same two bytes but returns the index instead of a boolean. */
s32 array_vector2u8_contains(void *vector, void *pair) {
    u32 i = 0;
    u8 *elements;
    u8 *other;

    if (i < *(volatile u32 *)((u8 *)vector + ARRAY_VECTOR2U8_COUNT)) {
        elements = *(u8 **)((u8 *)vector + ARRAY_VECTOR2U8_LIST);
        other = (u8 *)pair;
        do {
            if (elements[BOARD_POS_X] == other[BOARD_POS_X] && elements[BOARD_POS_Y] == other[BOARD_POS_Y]) {
                return 1;
            }
            i++;
            elements += ARRAY_VECTOR2U8_ENTRY_SIZE;
        } while (i < *(volatile u32 *)((u8 *)vector + ARRAY_VECTOR2U8_COUNT));
    }
    return 0;
}

/* Return the index of the first board-position entry whose x/y bytes (4/5)
 * match `pair`, or -1 when none does.  NOTE (same execution): func_020ee5b4
 * (PairVector_Contains) runs this exact search loop and only returns 1/0 instead
 * of the index/-1; array_u8_index_of and stack_pos_list_contains use the same
 * index-of loop with other entry sizes. */
s32 array_vector2u8_index_of(void *vector, void *pair) {
    u32 index = 0;
    u8 *entry;
    u8 *target;

    if (index < *(volatile u32 *)((u8 *)vector + ARRAY_VECTOR2U8_COUNT)) {
        entry = *(u8 **)((u8 *)vector + ARRAY_VECTOR2U8_LIST);
        target = (u8 *)pair;
        do {
            if (entry[BOARD_POS_X] == target[BOARD_POS_X] && entry[BOARD_POS_Y] == target[BOARD_POS_Y]) {
                return index;
            }
            index++;
            entry += ARRAY_VECTOR2U8_ENTRY_SIZE;
        } while (index < *(volatile u32 *)((u8 *)vector + ARRAY_VECTOR2U8_COUNT));
    }
    return -1;
}

/* Returns 1 when the board-position vector has no live elements (its element
 * count at ARRAY_VECTOR2U8_COUNT is zero), otherwise 0.
 * NOTE (same execution): array_u8_is_empty, int_vector_is_empty (IntVector_IsEmpty),
 * c_list_is_empty, d_list_is_empty and pair_vec_is_empty test the same count field
 * with this identical 1/0 return shape. */
s32 array_vector2u8_is_empty(void *vector) {
    if (M2C_FIELD(vector, s32 *, ARRAY_VECTOR2U8_COUNT) == 0) {
        return 1;
    }
    return 0;
}

/* Appends a board-position (Vec2b) entry to an array_vector2u8 vector: bumps the
 * live count, grows the backing store for the new count, then copies the x/y
 * bytes into the new last 8-byte slot.
 * NOTE (same execution): array_u8_push, array_s32_push, array_rect2u8_push and
 * func_020edc90 (IntVector_PushBack) run the same count-bump / reserve / store
 * sequence with their own entry sizes and reserve helpers. */
void array_vector2u8_push(void *vec, void *pos) {
    void array_vector2u8_reserve(void *, u32);
    u32 count;
    s32 lastIndex;
    u8 *entry;

    count = M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_COUNT) + 1;
    M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_COUNT) = count;
    array_vector2u8_reserve(vec, count);
    lastIndex = M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_COUNT) - 1;
    entry = (u8 *)M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_LIST) + lastIndex * ARRAY_VECTOR2U8_ENTRY_SIZE;
    entry[BOARD_POS_X] = ((u8 *)pos)[BOARD_POS_X];
    entry[BOARD_POS_Y] = ((u8 *)pos)[BOARD_POS_Y];
}

/* Removes the entry at `index` from a board-position (array_vector2u8) vector:
 * copies the 8-byte entry into `out`, slides later entries down one slot, lowers
 * the live count and trims the backing store when GROW_ARRAY_CAN_FREE is set.
 * NOTE (same execution): array_u8_erase_at, array_s32_erase_at and
 * int_vector_erase_at (IntVector_RemoveAt) run the identical
 * copy / move-range / count-decrement / optional-shrink sequence with 1-, 4- and
 * 4-byte entries; this one uses ARRAY_VECTOR2U8_ENTRY_SIZE (8). */
void array_vector2u8_erase_at(M2C_UNK out, void *vector, s32 index) {
    void array_vector2u8_shrink_storage(void *);
    void array_vector2u8_move_range(void *, s32, s32, s32);
    M2C_UNK copy_byte_board_pos(M2C_UNK out, s32 entry);
    s32 lastIndex;

    copy_byte_board_pos(out, M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) + (index * ARRAY_VECTOR2U8_ENTRY_SIZE));
    lastIndex = M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index != lastIndex) {
        array_vector2u8_move_range(vector, index + 1, lastIndex, -1);
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) = (s32) (M2C_FIELD(vector, s32 *, GROW_ARRAY_COUNT) - 1);
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_FREE) == 0) {
        return;
    }
    array_vector2u8_shrink_storage(vector);
}

/* Returns the byte size of one growth block for a board-position (2-byte-pair)
 * vector: the stride at GROW_ARRAY_STRIDE_UNITS times the 8-byte entry size.
 * NOTE (same execution): int_vector_element_bytes, array_u8_element_bytes,
 * array_rect2u8_element_bytes, pair_vec_element_bytes,
 * pair_vector_b_element_bytes, byte_vector_element_bytes and array_element_size
 * read the same stride field and multiply it by their own entry size. */
s32 array_vector2u8_element_bytes(void *self) {
    return M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) * ARRAY_VECTOR2U8_ENTRY_SIZE;
}

/* Grow a 2-byte-pair vector's backing store to hold at least count pairs, rounding
 * the byte capacity up to a whole growth block and reallocating through
 * g_array_vector2u8_alloc_tag; an already-large or non-growable vector is untouched.
 * NOTE (same execution): this is the same reserve algorithm as array_u8_reserve,
 * byte_vector_reserve, func_020edd20, func_020ee718, array_rect2u8_reserve and
 * pair_vector_b_reserve; only the element-size shift (>>3 here) and entry size differ. */
void array_vector2u8_reserve(void *vector, u32 count) {
    s32 effect_realloc(s32, s32, M2C_UNK *, M2C_UNK);
    s64 s32_divmod(s32, s32);
    extern M2C_UNK g_array_vector2u8_alloc_tag;
    s32 roundUp;
    s32 growth;
    s32 elementBytes;
    s32 newSize;
    s32 chunks;

    if (count <= ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >> 3)) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    roundUp = ((s32)(s32_divmod(count, growth) >> 32)) != 0;
    elementBytes = array_vector2u8_element_bytes(vector);
    chunks = (s32)s32_divmod(count, growth);
    chunks = roundUp + chunks;
    newSize = chunks * elementBytes;
    if (newSize <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newSize, &g_array_vector2u8_alloc_tag, 212);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newSize;
}

/* array_vector2u8_shrink_storage: shrinks an 8-byte board-position vector's
 * backing store to its live element count (see the alias in common.h). */
void array_vector2u8_shrink_storage(void *self) {
    s32 array_vector2u8_free_items(void *);
    s32 effect_realloc(s32, s32, M2C_UNK *, s32);
    extern M2C_UNK g_array_vector2u8_alloc_tag;
    /* Shrinks an array_vector2u8's backing store to the live element count: when
     * the spare capacity exceeds one growth block (8 bytes per board-position
     * entry) the buffer is reallocated down, and an empty vector has its buffer
     * freed entirely.  Non-growable vectors and a zero growth step are untouched.
     * NOTE (same execution): func_020eddb0 (IntVector_Shrink) runs the identical
     * canGrow / growth / count / capacity test and realloc tail with a 4-byte
     * entry size; this helper uses ARRAY_VECTOR2U8_ENTRY_SIZE (8) and its own tag. */
    s32 count;
    s32 growth;
    u32 bytes;

    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        growth = M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS);
        if (growth != 0) {
            count = M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT);
            if (count > 0) {
                if ((u32) M2C_FIELD(self, u32 *, GROW_ARRAY_CAPACITY) <= (u32) ((count + growth) * ARRAY_VECTOR2U8_ENTRY_SIZE)) {
                    return;
                }
                bytes = count * ARRAY_VECTOR2U8_ENTRY_SIZE;
                M2C_FIELD(self, u32 *, GROW_ARRAY_CAPACITY) = bytes;
                M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), bytes, &g_array_vector2u8_alloc_tag, GROW_ARRAY_REALLOC_LINE);
                return;
            }
            array_vector2u8_free_items(self);
        }
    }
}

/* Shifts a run of 8-byte board-position entries inside an array_vector2u8
 * vector, copying backwards for a non-negative delta and forwards for a
 * negative one so overlapping ranges are safe (memmove semantics). Only bytes
 * [4] and [5] of each entry (the x/y coordinates) are copied. array_vector2u8_erase_at
 * passes delta -1 to slide the tail down after a removal.
 *
 * NOTE (same execution): func_020ecb54, func_020ecf98 and pair_vector_b_move_range
 * run the same range-shift algorithm, only with a 2-byte element stride and
 * copying bytes [0]/[1] instead of [4]/[5]. */
void array_vector2u8_move_range(void *self, s32 from, s32 to, s32 delta) {
    u8 *src;
    u8 *dst;
    s32 n;
    s32 base;
    if (M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) <= 1) return;
    base = M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = (u8 *)(base + to * ARRAY_VECTOR2U8_ENTRY_SIZE);
        dst = (u8 *)(base + (to + delta) * ARRAY_VECTOR2U8_ENTRY_SIZE);
        for (n = to - from; n >= 0; n--) {
            dst[4] = src[4];
            dst[5] = src[5];
            src -= ARRAY_VECTOR2U8_ENTRY_SIZE;
            dst -= ARRAY_VECTOR2U8_ENTRY_SIZE;
        }
    } else {
        src = (u8 *)(base + from * ARRAY_VECTOR2U8_ENTRY_SIZE);
        dst = (u8 *)(base + (from + delta) * ARRAY_VECTOR2U8_ENTRY_SIZE);
        for (n = to - from; n >= 0; n--) {
            dst[4] = src[4];
            dst[5] = src[5];
            src += ARRAY_VECTOR2U8_ENTRY_SIZE;
            dst += ARRAY_VECTOR2U8_ENTRY_SIZE;
        }
    }
}

/* Initializes an empty one-dimensional bit array: installs the bitset vtable at +0 and
 * zeroes the bit count at +4, byte size at +8 and storage pointer at +12.
 * NOTE (same execution): bit_array_init_sized runs this same install-vtable /
 * zero-fields prefix and then allocates packed storage for its bitCount argument;
 * the cleanup slots bit_array_dtor and bit_array_delete reinstall the same vtable. */
void bit_array_init(void *bitset) {
    extern M2C_UNK g_bit_array_vtable;
    M2C_FIELD(bitset, M2C_UNK **, BIT_ARRAY_VTABLE) = &g_bit_array_vtable;
    M2C_FIELD(bitset, s32 *, BIT_ARRAY_BIT_COUNT) = 0;
    M2C_FIELD(bitset, s32 *, BIT_ARRAY_BYTE_SIZE) = 0;
    M2C_FIELD(bitset, s32 *, BIT_ARRAY_STORAGE) = 0;
}

/* Constructs a one-dimensional bit array at `self`: installs the bitset vtable,
 * zeroes the bit-count, byte-size and storage-pointer fields, allocates packed
 * storage for `bitCount` bits via bit_array_alloc_storage, and returns self.
 * NOTE (same execution): bit_array2_d_init (the row-based 2D variant) runs this
 * same install-vtable / zero-fields / alloc-storage constructor skeleton; only
 * the field offsets, alloc helper and extra dimension argument differ. */
void *bit_array_init_sized(void *self, s32 bitCount) {
    void bit_array_alloc_storage(void *, s32);
    extern M2C_UNK g_bit_array_vtable;

    M2C_FIELD(self, M2C_UNK **, BIT_ARRAY_VTABLE) = &g_bit_array_vtable;
    M2C_FIELD(self, s32 *, BIT_ARRAY_BIT_COUNT) = 0;
    M2C_FIELD(self, s32 *, BIT_ARRAY_BYTE_SIZE) = 0;
    M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) = 0;
    bit_array_alloc_storage(self, bitCount);
    return self;
}

/* BitSet destructor: reinstalls the bitset vtable g_bit_array_vtable, frees the
 * packed bit storage held at BIT_ARRAY_STORAGE and clears its pointer, leaving
 * the bitset object itself alive for bit_array_delete.
 * NOTE (same execution): array_u32_slot_00, byte_vector_dtor,
 * array_vector2u8_slot_00 and bit_array2_d_slot_00 share this install-vtable /
 * release-owned-storage / clear-pointer / return-self skeleton; only the vtable
 * and the release helper differ. bit_array_delete runs the same sequence with an
 * extra effect_free(self). */
M2C_UNK **bit_array_dtor(M2C_UNK **bitset) {
    M2C_UNK effect_free(M2C_UNK **);
    extern M2C_UNK g_bit_array_vtable;
    *bitset = &g_bit_array_vtable;
    effect_free((M2C_UNK **) M2C_FIELD(bitset, s32 *, BIT_ARRAY_STORAGE));
    M2C_FIELD(bitset, s32 *, BIT_ARRAY_STORAGE) = 0;
    return bitset;
}

/* BitSet_Delete: reinstalls the bitset vtable, frees the packed bit storage,
 * clears its pointer and frees the bitset object itself.
 * NOTE (same execution): int_vector_delete, sim_magic_influence_pool_slot_01,
 * sim_tracking_spell_slot_01 and sim_spell_pool_slot_01 also install a vtable,
 * release owned storage and free the object; only the release helper differs. */
M2C_UNK **bit_array_delete(M2C_UNK **self) {
    M2C_UNK effect_free(M2C_UNK **);
    extern M2C_UNK g_bit_array_vtable;
    *self = &g_bit_array_vtable;
    effect_free((M2C_UNK **) M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE));
    M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) = 0;
    effect_free(self);
    return self;
}

/* Copy-constructs a bit array: allocate self's packed storage for source's bit
 * count, then copy source's storage bytes into it. NOTE (same execution): no
 * byte-identical twin is known; array_u8_copy_from and the vector copy-assign
 * family share the allocate/copy/return-self skeleton with different helpers. */
void *bit_array_copy_ctor(void *self, void *source) {
    void bit_array_alloc_storage(void *, s32);
    M2C_UNK msl_memcpy(s32, s32, s32);
    bit_array_alloc_storage(self, M2C_FIELD(source, s32 *, BIT_ARRAY_BIT_COUNT));
    msl_memcpy(M2C_FIELD(source, s32 *, BIT_ARRAY_STORAGE), M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE), M2C_FIELD(source, s32 *, BIT_ARRAY_BYTE_SIZE));
    return self;
}

/* Fills every bit of a bit array: zeroes the packed storage when `clearBits` is
 * nonzero (clearing all bits), otherwise fills it with 255 (setting all bits). */
void bit_array_fill(void *self, s32 clearBits) {
    M2C_UNK mem_fill_bytes(s32, s32, s32);
    if (clearBits != 0) {
        mem_fill_bytes(M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE), 0, M2C_FIELD(self, s32 *, BIT_ARRAY_BYTE_SIZE));
    } else {
        mem_fill_bytes(M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE), 255, M2C_FIELD(self, s32 *, BIT_ARRAY_BYTE_SIZE));
    }
}

/* Returns 1 when bit `bitIndex` is set in a 1D bit array's packed byte storage.
 * NOTE (same execution): field_tile_is_visible shares the load-byte / mask /
 * test / clear-on-zero tail; only the storage lookup differs (a 2D row-pointer
 * table there versus the flat BIT_ARRAY_STORAGE buffer here). */
s32 flag_array_get_bit(void *self, u32 bitIndex) {
    return (*(u8 *) ((s32) M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) + (bitIndex >> BIT_GRID_BYTE_SHIFT)) & (1 << (bitIndex & BIT_GRID_BIT_MASK))) != 0;
}

/* Allocates and clears a bit array's backing storage for `bitCount` bits: frees
 * any old buffer, records the bit count and byte size (count rounded up to whole
 * 32-bit words, times four), then allocates the byte buffer and zeroes every bit.
 * A zero bit count leaves the buffer null.
 * NOTE (same execution): shares the free / round-up / allocate / clear skeleton
 * with bit_array2_d_alloc_storage (the row-based 2D variant, different layout). */
void bit_array_alloc_storage(void *self, s32 bitCount) {
    s32 effect_alloc(s32, void *, s32);
    M2C_UNK effect_free(M2C_UNK **);
    void bit_array_fill(void *, s32);
    extern M2C_UNK g_bit_array_alloc_tag;

    if (M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) != 0) {
        effect_free((M2C_UNK **) M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE));
        M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) = 0;
    }
    M2C_FIELD(self, s32 *, BIT_ARRAY_BIT_COUNT) = bitCount;
    M2C_FIELD(self, s32 *, BIT_ARRAY_BYTE_SIZE) = (s32) (((u32) (bitCount + 31) >> 5) * 4);
    if (bitCount == 0) {
        return;
    }
    M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) = effect_alloc(M2C_FIELD(self, s32 *, BIT_ARRAY_BYTE_SIZE), &g_bit_array_alloc_tag, 101);
    bit_array_fill(self, 1);
}

/* Sets or clears one bit in a bit array's packed byte storage: ORs the bit mask
 * into the byte at bitIndex/8 when value is nonzero, else ANDs its complement.
 * NOTE (same execution): bit_array2_d_set_bit applies the same mask OR/AND
 * set-or-clear skeleton to the row-based 2D flag-array layout. */
void flag_array_set_bit(void *self, u32 bitIndex, s32 value) {
    u8 *bytePtr = (u8 *) ((s32) M2C_FIELD(self, s32 *, BIT_ARRAY_STORAGE) + (bitIndex >> BIT_GRID_BYTE_SHIFT));
    if (value != 0) {
        *bytePtr |= 1 << (bitIndex & BIT_GRID_BIT_MASK);
    } else {
        *bytePtr &= ~(1 << (bitIndex & BIT_GRID_BIT_MASK));
    }
}

/* Constructs an empty 2D flag array: installs g_bit_array2_d_vtable at +0 and
 * clears both owned storage pointers (row bitmaps and row pointers) without
 * allocating any rows.
 * NOTE (same execution): bit_array2_d_init runs the same install-vtable /
 * zero-fields prefix, then additionally allocates and clears the row storage. */
void bit_array2_d_init_empty(void *self) {
    extern M2C_UNK g_bit_array2_d_vtable;
    M2C_FIELD(self, M2C_UNK **, BIT_ARRAY2D_VTABLE) = &g_bit_array2_d_vtable;
    M2C_FIELD(self, s32 *, FIELD_MAP_ROW_BITMAPS) = 0;
    M2C_FIELD(self, s32 *, FIELD_MAP_ROW_POINTERS) = 0;
}

/* Constructs a 2D bit grid (FieldMap): installs the flag-array vtable, zeroes the
 * owned row-bitmap and row-pointer fields, allocates and clears storage for `width`
 * tiles by `height` rows, then returns `self`.
 * NOTE (same execution): bit_array_init_sized runs the same install-vtable /
 * zero-fields / alloc-storage constructor skeleton for the 1D bit array. */
void *bit_array2_d_init(void *self, s32 width, u32 height) {
    void bit_array2_d_alloc_storage(void *, s32, u32);
    extern M2C_UNK g_bit_array2_d_vtable;

    M2C_FIELD(self, M2C_UNK **, BIT_ARRAY2D_VTABLE) = &g_bit_array2_d_vtable;
    M2C_FIELD(self, s32 *, FIELD_MAP_ROW_BITMAPS) = 0;
    M2C_FIELD(self, s32 *, FIELD_MAP_ROW_POINTERS) = 0;
    bit_array2_d_alloc_storage(self, width, height);
    return self;
}

/* Likely name: FlagArray_Dtor
 * Installs the flag-array vtable g_bit_array2_d_vtable and destroys it. */
M2C_UNK **bit_array2_d_slot_00(M2C_UNK **grid) {
    M2C_UNK bit_array2_d_release_storage();
    extern M2C_UNK g_bit_array2_d_vtable;

    /* Non-deleting destructor (vtable slot 00) of a 2D flag array: reinstall the
     * flag-array vtable at +0 and free the owned row bitmaps/pointers
     * (bit_array2_d_release_storage is called with r0 still holding the grid).
     * NOTE (same execution): bit_array2_d_slot_01 runs the same restore /
     * release-storage prefix but then also effect_free's the array;
     * array_entity_ref_slot_00, array_u8_slot_00 and array_vector2u8_slot_00
     * share this install-vtable / release-storage skeleton for other kinds. */
    *grid = &g_bit_array2_d_vtable;
    bit_array2_d_release_storage();
    return grid;
}

/* Deleting destructor (vtable slot 01) for a 2D flag array: restore the vtable,
 * release the owned row bitmaps/pointers and free the array itself.
 * NOTE (same execution): bit_array2_d_slot_00 runs the same restore-vtable /
 * release-storage sequence without the closing effect_free, and
 * array_vector2u8_slot_01 shares the same restore-vtable / release-storage /
 * effect-free deleting-destructor skeleton. */
M2C_UNK **bit_array2_d_slot_01(M2C_UNK **self) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK bit_array2_d_release_storage();
    extern M2C_UNK g_bit_array2_d_vtable;
    *self = &g_bit_array2_d_vtable;
    bit_array2_d_release_storage();
    effect_free(self);
    return self;
}

/* Zeroes a 2D bit array's packed row-bitmap buffer: rowBytes * rowCount bytes.
 * NOTE (same execution): the clearing arm of bit_array_fill performs the same
 * mem_fill_bytes(buffer, 0, size) zero-fill for the 1D bitset layout; this is its
 * row-based counterpart, called at the end of bit_array2_d_alloc_storage. */
void bit_array2_d_clear(void *self) {
    M2C_UNK mem_fill_bytes(s32, M2C_UNK, s32);
    s32 rowBitmaps;

    rowBitmaps = M2C_FIELD(self, s32 *, FIELD_MAP_ROW_BITMAPS);
    if (rowBitmaps == 0) {
        return;
    }
    mem_fill_bytes(rowBitmaps, 0, M2C_FIELD(self, s32 *, FIELD_MAP_ROW_BYTES) * M2C_FIELD(self, s32 *, FIELD_MAP_HEIGHT));
}

