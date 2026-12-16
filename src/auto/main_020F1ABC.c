/* 60 functions from 0x020F1ABC to 0x020F2AA8 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct TimerObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual s32 v4(); };
#pragma cplusplus reset

void text_flush_noop_impl(void);
void text_reserve_bytes(void *, s32);

/* Append a NUL-terminated UTF-8 string to a TextBuffer: flush, build a temporary
 * TextBuffer from the string, append that temporary to the destination, then free
 * the temporary.  Returns the destination text pointer.
 * NOTE (same execution): no byte-identical twin; text_append_bytes appends an
 * already-built TextBuffer, while text_set_utf8 replaces rather than appends. */
s32 text_append_string(TextBuffer *text, const u8 *string) {
    void text_init_from_utf8(TextBuffer *, const u8 *, void *, s32);
    s32 text_append_bytes(TextBuffer *, TextBuffer *);
    void text_free(TextBuffer *);
    extern M2C_UNK data_0214fc94;
    TextBuffer temp;
    s32 result;

    text_flush_noop();
    text_init_from_utf8(&temp, string, &data_0214fc94, -1);
    result = text_append_bytes(text, &temp);
    text_free(&temp);
    return result;
}

/* Append one UTF-8 character to a TextBuffer: flush, measure the character and the
 * current contents, grow the buffer to hold both, then copy the character bytes to
 * the end of the data.  NOTE (same execution): text_append_bytes runs the same
 * flush/measure/reserve/copy sequence, using a source text's cached byte length in
 * place of a freshly measured character length. */
void text_append_char(void *text, void *char_bytes) {
    s32 text_data_length(void *);
    void text_reserve_bytes(void *, s32);
    void msl_memcpy(void *, s32, s32);
    s32 current_length;
    s32 char_len;
    s32 append_offset;

    text_flush_noop();
    current_length = text_data_length(text);
    char_len = utf8_char_len((u8 *)char_bytes);
    append_offset = text_data_length(text);
    text_reserve_bytes(text, current_length + char_len);
    msl_memcpy(char_bytes, M2C_FIELD(text, s32 *, 8) + append_offset, utf8_char_len((u8 *)char_bytes));
}

void text_clear(TextBuffer *text) {
    void effect_free(void);

    /* Flush a text buffer, release its owned UTF-8 data if present, then arm it
     * empty: capacity 0, data NULL, cached length 1 (zero characters plus one).
     * NOTE (same execution): no byte-identical twin; text_free also releases
     * the data but does not leave the buffer usable. */
    text_flush_noop();
    if (text->data != NULL) {
        effect_free();
    }
    text->data = NULL;
    text->capacity = 0;
    text->length = 1;
}

void *text_append(void *dstText, void *srcText) {
    void text_copy_data(void *, void *);
    void *source = srcText;

    /* Flush dstText and srcText, copy srcText's contents into dstText, and return
     * dstText.  NOTE (same execution): text_copy_data already performs both flushes
     * and the same copy; text_flush_noop is an empty function, so this wrapper has
     * the same effect as text_copy_data followed by returning the destination. */
    text_flush_noop();
    ((void (*)(void *))text_flush_noop)(source);
    text_copy_data(dstText, source);
    return dstText;
}

/* Set a text object's contents from a NUL-terminated UTF-8/ASCII string.  A NULL or
 * empty source clears the object; otherwise the string is measured, the object's +8
 * character buffer is grown to fit, and the bytes are copied in.
 * NOTE (same execution): text_set_utf16 performs the same flush/measure/reserve/fill
 * sequence, differing only in the measure/convert step used for its encoding. */
void *text_set_utf8(void *text, void *src) {
    s32 msl_strlen(M2C_UNK);
    void text_reserve_bytes(void *, s32);
    void msl_memcpy(void *, s32, s32);
    s32 byte_length;

    text_flush_noop();
    if (src == NULL) {
        text_clear(text);
        return text;
    }
    byte_length = msl_strlen((M2C_UNK)src);
    if (byte_length == 0) {
        text_clear(text);
        return text;
    }
    text_reserve_bytes(text, byte_length);
    msl_memcpy(src, M2C_FIELD(text, s32 *, 8), byte_length);
    return text;
}

/* Replace a text object's contents with a NUL-terminated UTF-8 string. An empty
 * source clears the object; otherwise the string is measured, the object's data
 * buffer is grown, and the bytes are copied in. Returns the text object.
 * NOTE (same execution): text_set_utf8 and text_set_utf16 run the same
 * flush / measure / reserve / copy sequence, differing only in how the source is
 * measured and converted. */
void *text_set_tail(TextBuffer *text, u8 *src) {
    s32 text_measure_utf8(void *, void *);
    void text_reserve_bytes(void *, s32);
    void msl_memcpy(void *, s32, s32);
    s32 byteLength;

    text_flush_noop();
    byteLength = text_measure_utf8(text, src);
    if (byteLength == 0) {
        text_clear(text);
        return text;
    }
    text_reserve_bytes(text, byteLength);
    msl_memcpy(src, M2C_FIELD(text, s32 *, TEXT_DATA), byteLength);
    return text;
}

/* Replace a text object's character data with a NUL-terminated UTF-8/ASCII string:
 * flush the text, measure the source with strlen, reserve that many bytes and copy
 * them into the object's data buffer; an empty string leaves the buffer empty.
 * NOTE (same execution): no byte-identical twin. text_copy_data shares the
 * flush / measure / reserve / copy tail but takes the length from the source text's
 * cache (and flushes it too); text_set_utf8 clears the object on a NULL or empty source. */
void text_set_str(TextBuffer *text, M2C_UNK src) {
    s32 msl_strlen(M2C_UNK);
    s32 byteLength;

    text_flush_noop();
    byteLength = msl_strlen(src);
    text_reserve_bytes(text, byteLength);
    if (byteLength <= 0) {
        return;
    }
    msl_memcpy(src, text->data, byteLength);
}

void text_copy_data(void *dstText, void *srcText) {
    s32 srcLength;

    /* Replace dstText's contents with srcText's data: flush both texts, take the
     * source's cached byte length, grow the destination's buffer to fit and copy
     * the source data in.  SAME EXECUTION as text_append_bytes, which runs the
     * same flush/measure/reserve/copy sequence but writes at the destination's
     * current length instead of at offset zero. */
    text_flush_noop();
    ((void (*)(void *))text_flush_noop)(srcText);
    srcLength = text_data_length(srcText);
    text_reserve_bytes(dstText, srcLength);
    if (srcLength <= 0) {
        return;
    }
    msl_memcpy(M2C_FIELD(srcText, void **, TEXT_DATA), M2C_FIELD(dstText, void **, TEXT_DATA), srcLength);
}

/* Set a text object's contents from a NUL-terminated UTF-16 string.  Measures the
 * source (code-unit count and required UTF-8 byte size), reserves that many bytes
 * in the object, then converts the range in place into its character data; the
 * trailing 1 selects lenient surrogate handling.
 * NOTE (same execution): this is the UTF-16 counterpart of the UTF-8 setter
 * text_set_utf8 - both flush, measure the source, reserve the object's +8 buffer
 * and fill it, differing only in the measure/convert step used for the encoding. */
void text_set_utf16(void *text, u16 *src, ...) {
    void text_measure_utf16(void *, u16 *, s32 *, s32 *);
    s32 utf16_to_utf8(s32, s32 *, s32, s32, s32);
    s32 unit_count;
    s32 utf8_bytes;

    text_flush_noop();
    utf8_bytes = 0;
    unit_count = 0;
    text_measure_utf16(text, src, &unit_count, &utf8_bytes);
    text_reserve_bytes(text, utf8_bytes);
    utf16_to_utf8((s32)text, (s32 *)&src, (s32)(src + unit_count), (s32)text + 8, 1);
}

/* Return a TextBuffer's cached UTF-8 data byte length (aliased as text_data_length):
 * TEXT_CACHED_LENGTH holds the length plus one, with -1 meaning unknown, so flush the
 * text, measure TEXT_DATA and cache the result when needed, then subtract one.
 * NOTE (same execution): text_get_length walks the same data but counts characters,
 * while text_measure_utf8 measures a fresh string without caching the result. */
s32 func_020f1d8c(void *text) {
    text_flush_noop();
    if (M2C_FIELD(text, s32 *, TEXT_CACHED_LENGTH) == -1) {
        M2C_FIELD(text, s32 *, TEXT_CACHED_LENGTH) = (s32) (text_measure_utf8(text, M2C_FIELD(text, s32 *, TEXT_DATA)) + 1);
    }
    return M2C_FIELD(text, s32 *, TEXT_CACHED_LENGTH) - 1;
}

/* Measures a NUL-terminated UTF-8 string's byte length: flush the text, walk the
 * string one utf8_char_len step at a time and return the distance from its start
 * (0 for a NULL or empty string).
 * NOTE (same execution): the character walk is shared with text_get_length (which
 * counts characters) and text_remove_last_char (which truncates); text_measure_utf16
 * is the UTF-16 counterpart. */
s32 text_measure_utf8(TextBuffer *text, u8 *bytes) {
    u8 *cursor;

    text_flush_noop();
    if (bytes != NULL) {
        cursor = bytes;
        if (*bytes != 0) {
            do {
                cursor = &cursor[utf8_char_len(cursor)];
            } while (*cursor != 0);
        }
        return cursor - bytes;
    }
    return 0;
}

s32 utf8_char_len(u8 *bytes) {
    u8 lead;

    /* Returns the byte length of the UTF-8 character at bytes, read from its lead byte:
     * ASCII is one byte, C2..DF two, E0..EF three and F0..F4 four; anything else (a
     * continuation byte or an invalid lead) defaults to three bytes.
     * NOTE (same execution): these are the encoded-length thresholds utf16_to_utf8 and
     * text_measure_utf16 use; text_get_length, func_020f1dc8 and text_remove_last_char
     * walk strings with this length. */
    lead = *bytes;
    if ((u32) lead < UTF8_LEN1_LIMIT) {
        return 1;
    }
    if (((u32) lead >= UTF8_LEAD_2_MIN) && ((u32) lead <= UTF8_LEAD_2_MAX)) {
        return 2;
    }
    if (((u32) lead >= UTF8_LEAD_3_MIN) && ((u32) lead <= UTF8_LEAD_3_MAX)) {
        return 3;
    }
    if (((u32) lead >= UTF8_LEAD_4_MIN) && ((u32) lead <= UTF8_LEAD_4_MAX)) {
        return 4;
    }
    return 3;
}

/* Counts the UTF-8 characters in a TextBuffer's data: flushes the text, walks the
 * NUL-terminated string at TEXT_DATA one utf8_char_len step at a time and returns the
 * character count (0 when the buffer holds no data).
 * NOTE (same execution): this character-by-character walk is shared with
 * text_measure_utf8 (which returns a byte count) and text_remove_last_char (which
 * truncates at the same steps). */
s32 text_get_length(TextBuffer *text) {
    s32 charCount;
    u8 *cursor;

    text_flush_noop();
    cursor = M2C_FIELD(text, u8 **, TEXT_DATA);
    if (cursor == NULL) {
        return 0;
    }
    charCount = 0;
    if (*cursor != 0) {
        do {
            cursor = &cursor[utf8_char_len(cursor)];
            charCount += 1;
        } while (*cursor != 0);
    }
    return charCount;
}

/* Backspace a text object: walk its UTF-8 data to the final character, NUL it out
 * to drop that character, then invalidate the cached length. NOTE (same execution):
 * the NUL-then-invalidate tail is text_split_at's body; the character walk matches
 * text_get_length and text_measure_utf8, which count/measure instead of truncating. */
void text_remove_last_char(void *text) {
    void text_invalidate_length(void *);
    s32 char_len;
    u8 *cursor;

    text_flush_noop();
    cursor = M2C_FIELD(text, u8 **, TEXT_DATA);
    if (cursor != NULL && *cursor != 0) {
        do {
            char_len = utf8_char_len(cursor);
            if (cursor[char_len] == 0) {
                *cursor = 0;
                text_invalidate_length(text);
                return;
            }
            cursor += char_len;
        } while (*cursor != 0);
    }
}

/* Measure a NUL-terminated UTF-16 string for a text object: *out_units receives the
 * number of code units (used as the converter's source end) and *out_utf8_bytes the
 * UTF-8 storage needed. Ignored text is the destination object; each code unit is
 * budgeted on its own, so a surrogate pair is counted as two three-byte units.
 * NOTE (same execution): the 1/2/3/4-byte thresholds are the ones utf16_to_utf8
 * uses to encode and utf8_char_len uses to decode a lead byte. */
void text_measure_utf16(void *text, u16 *src, s32 *out_units, s32 *out_utf8_bytes) {
    s32 utf8_len;
    u16 *cursor;
    u16 unit;

    cursor = src;
    text_flush_noop_impl();
    *out_units = 0;
    *out_utf8_bytes = 0;
    unit = *cursor;
    if (unit == 0) {
        return;
    }
    do {
        utf8_len = 0;
        if ((u32) unit < UTF8_LEN1_LIMIT) {
            utf8_len = 1;
        } else if ((u32) unit < UTF8_LEN2_LIMIT) {
            utf8_len = 2;
        } else if ((u32) unit < UTF8_LEN3_LIMIT) {
            utf8_len = 3;
        } else if ((u32) unit < UTF8_LEN4_LIMIT) {
            utf8_len = 4;
        }
        *out_utf8_bytes += utf8_len;
        *out_units += 1;
        cursor++;
        unit = *cursor;
    } while (unit != 0);
}

s32 text_get_data(void *text) {
    /* Return a TextBuffer's owned UTF-8 data pointer: flush the text (a no-op)
     * and read its +TEXT_DATA field. NOTE (same execution): text_get_cursor is a
     * byte-identical alias of this function; no other function shares its body. */
    text_flush_noop();
    return M2C_FIELD(text, s32 *, TEXT_DATA);
}

/* Return a TextBuffer's owned UTF-8 data pointer, used by callers as a cursor for
 * scanning its characters: flush the text (a no-op) and read its +TEXT_DATA field.
 * NOTE (same execution): byte-identical alias of text_get_data; both flush and
 * return the same +TEXT_DATA pointer, differing only in the name used at call sites. */
s32 text_get_cursor(void *text) {
    text_flush_noop();
    return M2C_FIELD(text, s32 *, TEXT_DATA);
}

/* Convert the UTF-16 range [src_cursor, src_end) into UTF-8 at dst_cursor, combining
 * surrogate pairs and reporting malformed input through the return status. */
s32 utf16_to_utf8(s32 text, s32 *src_cursor, s32 src_end, s32 dst_cursor, s32 lenient) {
    u32 next_unit;
    u16 *src;
    u32 byte_count;
    u8 *dst;
    u32 cp;
    u32 utf8_len;
    s32 status;
    extern u8 utf8_lead_mask[];

    text_flush_noop_impl();
    src = (u16 *)*src_cursor;
    dst = (u8 *)*(s32 *)dst_cursor;
    byte_count = 0;
    status = UTF8_CONV_OK;
    if ((u32)src < (u32)src_end) {
        do {
            cp = *src++;
            if (cp >= UTF16_HIGH_SURROGATE_FIRST && cp <= UTF16_HIGH_SURROGATE_LAST) {
                if ((u32)src < (u32)src_end) {
                    next_unit = *src;
                    if (next_unit >= UTF16_LOW_SURROGATE_FIRST && next_unit <= UTF16_LOW_SURROGATE_LAST) {
                        cp = next_unit + UTF16_SURROGATE_BIAS + ((cp - UTF16_HIGH_SURROGATE_FIRST) << 10);
                        src++;
                    } else if (lenient == 0) {
                        src--;
                        status = UTF8_CONV_BAD_SURROGATE;
                        goto done;
                    }
                } else {
                    src--;
                    status = UTF8_CONV_TRUNCATED;
                    goto done;
                }
            } else if (lenient == 0 && cp >= UTF16_LOW_SURROGATE_FIRST && cp <= UTF16_LOW_SURROGATE_LAST) {
                src--;
                status = UTF8_CONV_BAD_SURROGATE;
                goto done;
            }
            if (cp < 128) utf8_len = 1;
            else if (cp < 2048) utf8_len = 2;
            else if (cp < 65536) utf8_len = 3;
            else if (cp < 1114112) utf8_len = 4;
            else { utf8_len = 3; cp = UTF8_REPLACEMENT_CP; }
            byte_count += utf8_len;
            dst += utf8_len;
            switch (utf8_len) {
            case 4: *--dst = (cp | 128) & 191; cp >>= 6;
            case 3: *--dst = (cp | 128) & 191; cp >>= 6;
            case 2: *--dst = (cp | 128) & 191; cp >>= 6;
            case 1: *--dst = cp | utf8_lead_mask[utf8_len];
            }
            dst += utf8_len;
        } while ((u32)src < (u32)src_end);
    }
done:
    *src_cursor = (s32)src;
    *(s32 *)dst_cursor = (s32)(dst - byte_count);
    (void)text;
    return status;
}

/* Execution-equivalent to target; current 98.6% differs only by r6/r7/r8 register permutation. */
void func_020f2168(void *arg0, u8 *arg1, s32 arg2) {
    void func_0211069c(u8 *, s32, s32);
    s32 func_020f1fa0(void *);
    u8 *var_r6;
    s32 var_r7;
    void *var_r4;
    s32 var_r5;
    s32 var_r2;
    s32 temp_r0;
    u8 temp_r1;
    s32 temp_r8;

    var_r6 = arg1;
    var_r4 = arg0;
    text_flush_noop_impl();
    func_0211069c(var_r6, 0, arg2);
    var_r4 = (void *)func_020f1fa0(var_r4);
    var_r5 = 0;
    if (*(u8 *)var_r4 == 0) return;
    temp_r8 = arg2 - 1;
    var_r7 = var_r5;
loop_3:
    temp_r0 = func_020f1e10(var_r4);
    if ((u32)(var_r5 + temp_r0) > (u32)temp_r8) return;
    var_r2 = var_r7;
    if (temp_r0 > 0) {
        do {
            temp_r1 = *(u8 *)var_r4;
            var_r4 = (u8 *)var_r4 + 1;
            var_r2++;
            *var_r6 = temp_r1;
            var_r6++;
            var_r5++;
        } while (var_r2 < temp_r0);
    }
    if (*(u8 *)var_r4 == 0) return;
    goto loop_3;
}
/* No-op text flush: called before reading or copying a TextBuffer's owned UTF-8
 * data, but the release build has no work to do here, so the body is empty.
 * SAME EXECUTION: every empty void function compiles to this single `bx lr`;
 * byte-identical twins include boot_init_noop_0204df78, boot_subsystem_init_noop,
 * boot_subsystem_init_noop_2 and boot_init_noop_020f170c. */
void text_flush_noop_impl(void) {
}

/* Invalidate a TextBuffer's cached UTF-8 byte length: set TEXT_CACHED_LENGTH to
 * -1 so the next length query re-measures the data instead of using a stale cache.
 * NOTE (same execution): no byte-identical twin; text_init / text_clear also set
 * this field to -1 but reset the capacity and data fields alongside it. */
void text_invalidate_length(void *text) {
    M2C_FIELD(text, s32 *, TEXT_CACHED_LENGTH) = -1;
}

/* Terminate a TextBuffer's UTF-8 data at split_byte and clear its cached byte
 * length so the next length query re-measures the shortened text; used by word
 * wrapping to cut a line at a space or at the wrap width.
 * NOTE (same execution): text_remove_last_char ends with the same NUL-then-
 * invalidate pair, and its character walk is shared with text_get_length. */
void text_split_at(void *text, s8 *split_byte) {
    void text_invalidate_length(void *);
    *split_byte = 0;
    text_invalidate_length(text);
}

void text_reserve_bytes(void *text, s32 byteLength) {
    u32 text_round_capacity(void *, s32);
    void *effect_realloc_in_place_first(void *, u32, void *, s32);
    void callback_base_cleanup_noop(void *);
    extern M2C_UNK g_text_alloc_tag;
    s32 newLength;
    u32 capacity;

    /* Reserve at least byteLength + 1 bytes in a text object's character buffer, growing
     * the capacity in 64-byte steps and reallocating with the tagged arena allocator when
     * the current buffer is too small; then NUL-terminate at byteLength and refresh the
     * cached length (plus one) at +4. NOTE (same execution): the reserve-then-copy path is
     * shared with text_append_bytes and text_append_char, both of which call this routine
     * before writing source bytes into the buffer. */
    text_flush_noop();
    newLength = byteLength + 1;
    capacity = text_round_capacity(text, newLength);
    if ((u32)*(s32 *)text < capacity) {
        *(void **)((u8 *)text + 8) = effect_realloc_in_place_first(*(void **)((u8 *)text + 8), capacity, &g_text_alloc_tag, -1);
        *(u32 *)text = capacity;
        callback_base_cleanup_noop(*(void **)((u8 *)text + 8));
    }
    if (byteLength + 1 >= 1) {
        *(*(u8 **)((u8 *)text + 8) + byteLength) = 0;
    }
    *(s32 *)((u8 *)text + 4) = newLength;
}

/* Intentionally empty function at the boundary between the text helpers and the
 * real-time timer code: the release build performs no work here. There are no
 * direct callers in the decompiled sources.
 * SAME EXECUTION as every empty void function: a single `bx lr`. */
void timer_noop_020f2290(void) {

}

/* Initialize a real-time timer object: run the shared timer/list base initializer,
 * then install the real_time_timer vtable in its first word and return the object.
 * NOTE (same execution): movie_xfer_functor_init, sim_event_base_init and
 * notice_event_base_init are byte-identical base-init-plus-vtable installers. */
M2C_UNK **real_time_timer_init(M2C_UNK **timer) {
    void timer_base_init(void *);
    extern M2C_UNK vtable_real_time_timer;

    timer_base_init(timer);
    *timer = &vtable_real_time_timer;
    return timer;
}

/* Deleting-destructor slot for real_time_timer: destroy the timer object passed
 * in and return that same pointer.  NOTE (same execution): timer_base_slot_00
 * and unit_container_effect_delete run the identical destroy-then-return
 * sequence on their respective object types. */
s32 real_time_timer_slot_00(s32 timer) {
    M2C_UNK real_time_timer_destroy(void *);
    real_time_timer_destroy((void *)timer);
    return timer;
}

/* Real-time-timer vtable slot 01 (deleting destructor): tear `timer` down to its
 * base state (real_time_timer_destroy receives it implicitly in r0, resetting the
 * vtable and unlinking it from the scheduler), free the enclosing effect block,
 * then return the timer pointer.
 * NOTE (same execution): user_stats_screen_slot_01 and timer_base_slot_01 run the
 * same cleanup-then-effect_free-and-return skeleton with a different base cleanup;
 * text_free and the cxxabiv1_*_slot_01 destructors are byte-identical in shape. */
s32 real_time_timer_slot_01(s32 timer) {
    real_time_timer_destroy();
    effect_free(timer);
    return timer;
}

/* Boot-time initialization stub: called during the boot sequence, right after
 * timer_message_task_init, but the release build needs no work here so the body is
 * empty (a single `bx lr`).
 * SAME EXECUTION: every empty void function compiles to this same instruction;
 * byte-identical twins include boot_init_noop_020f2330, text_flush_noop_impl and
 * AutoloadCallback. */
void boot_init_noop_020f22e4(void) {

}

/* Advance the global frame tick counter by one; callers measure elapsed frames
 * against it (e.g. FPS = 60 / delta). NOTE (same execution): particle_effects_increment_frame_counter
 * bumps its own frame counter field the same way. */
void frame_tick_increment(void) {
    extern s32 g_frame_tick_counter;
    g_frame_tick_counter += 1;
}

/* Vtable slot 04 of the real-time timer: return the current global frame tick
 * counter, the value frame_tick_increment advances and callers use to measure
 * elapsed frames. NOTE (same execution): this one-load global getter has the
 * same instruction shape as fs_is_initialized, channel14_reset_is_busy,
 * item_archive_get_context, getInputFlags and GetTextBuffer; only the global
 * read differs. */
s32 real_time_timer_slot_04(void) {
    extern s32 g_frame_tick_counter;
    return g_frame_tick_counter;
}

/* Vtable slot 02 of real_time_timer: tail-call thunk forwarding to
 * timer_base_save_state, preserving all incoming argument registers and
 * returning its result.  NOTE (same execution): calling this slot has exactly
 * the same effect as calling timer_base_save_state directly with the same
 * arguments; slot_03 is the identical thunk shape forwarding to
 * timer_base_load_state instead. */
void real_time_timer_slot_02(void) {
    M2C_UNK timer_base_save_state();
    timer_base_save_state();
}

/* Vtable slot 03 of real_time_timer: tail-call thunk forwarding to
 * timer_base_load_state, preserving all incoming argument registers and
 * returning its result.  NOTE (same execution): calling this slot has exactly
 * the same effect as calling timer_base_load_state directly with the same
 * arguments; slot_02 is the identical thunk shape forwarding to
 * timer_base_save_state instead. */
void real_time_timer_slot_03(void) {
    M2C_UNK timer_base_load_state();
    timer_base_load_state();
}

/* Vtable slot 05 of real_time_timer: the duration-to-tick divisor.  timer_message_arm
 * divides a timer's duration by this value to get its period in ticks, so every
 * real-time timer fires once per TIMER_DURATION_TICK_DIVISOR duration units.
 * NOTE (same execution): this constant getter has the same two-instruction shape as
 * the other vtable slot getters; real_time_timer_slot_04 only reads a global. */
s32 real_time_timer_get_tick_divisor(void) {
    return TIMER_DURATION_TICK_DIVISOR;
}

/* Intentionally empty boot initialiser: the startup sequence keeps its call slot
 * (game_main_loop calls it right after timer_message_task_init) but the release
 * build performs no setup here.
 * SAME EXECUTION: every empty void function compiles to this single `bx lr`;
 * byte-identical twins include boot_init_noop_020f170c, boot_init_noop_0204df78,
 * boot_subsystem_init_noop and boot_subsystem_init_noop_2. */
void boot_init_noop_020f2330(void) {
}

/* Register the per-frame timer-message effect task at startup and store its handle
 * at TIMER_MESSAGE_TASK_HANDLE of the scheduler state.
 * NOTE (same execution): camera_task_init uses the same effect_task_create /
 * state-store skeleton, but also clears the camera's offset bytes. */
void timer_message_task_init(void) {
    s32 effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, s32, s32);
    extern M2C_UNK g_timer_message_task_owner;
    extern M2C_UNK g_timer_message_state;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK timer_message_update;

    M2C_FIELD(&g_timer_message_state, s32 *, TIMER_MESSAGE_TASK_HANDLE) = effect_task_create(&g_effect_task_mgr, &g_timer_message_task_owner, TIMER_MESSAGE_TASK_PRIORITY, &timer_message_update, 0, 0);
}

/* Construct a timer-base node: install the d_list item vtable, clear its next/prev
 * links, then install the timer-base vtable and clear the message id (+12) and the
 * repeat byte (+16).  NOTE (same execution): no byte-identical twin;
 * animation_instance_base_init builds a similar node with a different vtable and u8 writes at
 * +8/+16, while fx_vec_init only sets the vtable and clears the two links. */
void timer_base_init(void *timer) {
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK vtable_timer_base;

    *(void **)timer = &vtable_d_list_item;
    *(s32 *)((u8 *)timer + TIMER_MESSAGE_NEXT) = 0;
    *(s32 *)((u8 *)timer + TIMER_MESSAGE_PREV) = 0;
    *(void **)timer = &vtable_timer_base;
    *(s32 *)((u8 *)timer + TIMER_MESSAGE_ID) = 0;
    *(u8 *)((u8 *)timer + TIMER_MESSAGE_REPEAT) = 0;
}

static void timer_base_release(void *arg0);
/* Timer-base vtable slot 00 (destroy): restore the base vtable on `timer`,
 * release its message/field state, unlink it from the scheduler list if still
 * linked, and return the pointer.
 * NOTE (same execution): real_time_timer_destroy has a byte-identical body
 * (restore vtable, timer_base_release, conditional d_list_remove); only
 * timer_base_slot_01 differs, adding effect_free of the timer. */
void *timer_base_slot_00(void *timer) {
    s32 d_list_contains(void *, void *);
    void d_list_remove(void *, void *);
    extern M2C_UNK vtable_timer_base;
    extern M2C_UNK g_timer_message_list;

    *(void **)timer = &vtable_timer_base;
    timer_base_release(timer);
    if (d_list_contains(&g_timer_message_list, timer) != 0) {
        d_list_remove(&g_timer_message_list, timer);
    }
    return timer;
}

/* Timer-base vtable slot 01 (destroy): restore the base vtable on `timer`, release
 * its message/field state, unlink it from the scheduler list if still linked, then
 * free the effect allocation and return the pointer.
 * NOTE (same execution): no byte-identical twin; timer_base_slot_00 and
 * real_time_timer_destroy run the same vtable/resolve/unlink sequence but skip effect_free. */
void *timer_base_slot_01(void *timer) {
    void timer_base_release(void *);
    s32 d_list_contains(void *, void *);
    void d_list_remove(void *, void *);
    M2C_UNK effect_free();
    extern M2C_UNK vtable_timer_base;
    extern M2C_UNK g_timer_message_list;

    *(void **)timer = &vtable_timer_base;
    timer_base_release(timer);
    if (d_list_contains(&g_timer_message_list, timer) != 0) {
        d_list_remove(&g_timer_message_list, timer);
    }
    effect_free(timer);
    return timer;
}

/* Restore the base vtable on a real-time timer, release its message state, and
 * unlink it from the scheduler list if it is still linked; return the timer.
 * NOTE (same execution): byte-identical in body to timer_base_slot_00, which
 * restores the same vtable, calls timer_base_release and conditionally
 * d_list_remove; both omit the effect_free done by timer_base_slot_01. */
M2C_UNK real_time_timer_destroy(void *timer) {
    s32 d_list_contains(void *, void *);
    void d_list_remove(void *, void *);
    extern M2C_UNK vtable_timer_base;
    extern M2C_UNK g_timer_message_list;

    *(void **)timer = &vtable_timer_base;
    timer_base_release(timer);
    if (d_list_contains(&g_timer_message_list, timer) != 0) {
        d_list_remove(&g_timer_message_list, timer);
    }
    return (M2C_UNK) timer;
}

/* Walks the scheduled timer list each task tick and enqueues a message event for
 * every active timer whose period has elapsed; repeating timers restart, one-shot
 * timers are cleared and unlinked.  NOTE (same execution): the GetTextBuffer /
 * create_timer_message_event / AddText enqueue tail is shared with the other
 * message-queue constructors (field_view_menu_add_text_entry, catalog_entities_file_loaded,
 * catalog_blueprints_file_loaded); only the message-id factory differs. */
void timer_message_update(void) {
    s32 GetTextBuffer(void);
    void AddText(s32, s32);
    s32 create_timer_message_event(s32);
    void d_list_remove(void *, void *);
    extern M2C_UNK g_timer_message_state;
    extern M2C_UNK g_timer_message_list;
    void *timer;
    s32 now;
    void *next_timer;
    s32 msg_id;
    s32 text_buffer;

    timer = *(void **)((u8 *)&g_timer_message_state + TIMER_MESSAGE_LIST_HEAD_OFFSET);
    if (timer == NULL) return;
    do {
        next_timer = *(void **)((u8 *)timer + TIMER_MESSAGE_NEXT);
        now = ((struct TimerObj *)timer)->v4();
        msg_id = *(s32 *)((u8 *)timer + TIMER_MESSAGE_ID);
        if (msg_id != 0 && (u32)(now - *(s32 *)((u8 *)timer + TIMER_MESSAGE_START)) >= *(u32 *)((u8 *)timer + TIMER_MESSAGE_PERIOD)) {
            text_buffer = GetTextBuffer();
            AddText(text_buffer, create_timer_message_event(msg_id));
            if (*(u8 *)((u8 *)timer + TIMER_MESSAGE_REPEAT) != 0) *(s32 *)((u8 *)timer + TIMER_MESSAGE_START) = now;
            else {
                *(s32 *)((u8 *)timer + TIMER_MESSAGE_ID) = 0;
                d_list_remove(&g_timer_message_list, timer);
            }
        }
        timer = next_timer;
    } while (next_timer != NULL);
}

#pragma cplusplus on
extern "C" {
M2C_UNK callback_entry_set_preserved(s32, s8);
s32 d_list_contains(void *, void *);
M2C_UNK d_list_push_back(void *, void *);
s32 u32_divmod(M2C_UNK, s32);
extern M2C_UNK g_timer_message_list;

#pragma cplusplus on
/* Arm a timer node: record its message id and repeat flag, seed the start tick
 * from the timer's v4() clock and turn the duration into a tick period via v5(),
 * then link it onto the scheduler list unless it is already present. */
void timer_message_arm(void *timer, M2C_UNK duration, s32 messageId, s8 repeat) {
    TimerMessage *msg = (TimerMessage *)timer;
    msg->messageId = messageId;
    msg->repeat = repeat;
    if (msg->messageId != 0) {
        callback_entry_set_preserved(msg->messageId, repeat);
    }
    msg->startTick = msg->v4();
    msg->period = u32_divmod(duration, msg->v5());
    if (d_list_contains(&g_timer_message_list, msg) != 0) {
        return;
    }
    d_list_push_back(&g_timer_message_list, msg);
}
#pragma cplusplus reset
}
#pragma cplusplus reset

/* Releases a timer's pending message state: when its message id (TIMER_MESSAGE_ID)
 * is armed, run the callback-entry chain release hook, then clear the repeat byte
 * (TIMER_MESSAGE_REPEAT) and the message id so the timer is inactive.  The hook is
 * called with no explicit argument on purpose - the original leaves the loaded
 * message id in r0 - so that call shape must be kept for the byte match.
 * NOTE (same execution): no byte-identical twin. sim_combat_hold_position_release_timer,
 * shop_menu_release_timer and func_02082510 share the check-handle / call-release-hook /
 * clear-handle skeleton, but clear one field via an early return; this one clears both
 * the repeat byte and the message id. */
void timer_base_release(void *timer) {
    M2C_UNK callback_entry_chain_release();
    if (M2C_FIELD(timer, s32 *, TIMER_MESSAGE_ID) != 0) {
        callback_entry_chain_release();
    }
    M2C_FIELD(timer, s8 *, TIMER_MESSAGE_REPEAT) = 0;
    M2C_FIELD(timer, s32 *, TIMER_MESSAGE_ID) = 0;
}

/* Converts a frame count into a Q12 millisecond step: scales `frames` by the
 * ms-per-frame constant FX_MS_PER_FRAME via the fx_mul12_scale_whole_to_result_thunk -> fx_mul12_scale_whole_to_result
 * -> fx_mul12_to_result Q12 multiply chain, then returns the step.  Callers add
 * it to an fx accumulator to time animations.
 * NOTE (same execution): that multiply chain is reused by the cos/sin scaling in
 * main_02014A48.c and the bolt-arc scaling in main_020796B8.c. */
s32 frames_to_fx_ms(s32 frames) {
    M2C_UNK fx_mul12_scale_whole_to_result_thunk(s32 *, s32 *, M2C_UNK);
    s32 msPerFrame;
    s32 step;

    msPerFrame = FX_MS_PER_FRAME;
    fx_mul12_scale_whole_to_result_thunk(&step, &msPerFrame, frames);
    return step;
}

s32 ms_to_frames(s32 ms) {
    /* Convert a millisecond duration into game ticks: scale by the GAME_FPS tick
     * rate and divide by MS_PER_SECOND.  NOTE (same execution): no byte-identical
     * twin; seconds_to_frames applies the same GAME_FPS scale to a whole-second
     * count without the millisecond divisor. */
    return (ms * GAME_FPS) / MS_PER_SECOND;
}

/* Converts a 64-bit millisecond duration (low and high words in msLow/msHigh)
 * to whole minutes by tail-calling the MSL 64-bit divider with MS_PER_MINUTE;
 * the quotient's low word comes back in r0. NOTE (same execution): get_time_ms
 * reaches the same msl_ll_div helper with a scaled tick count and a different
 * divisor; only the arguments passed to the helper differ. */
s32 ms64_to_minutes(s32 msLow, s32 msHigh) {
    M2C_UNK msl_ll_div(M2C_UNK, M2C_UNK, s32, M2C_UNK);
    return msl_ll_div(msLow, msHigh, MS_PER_MINUTE, 0);
}

s32 seconds_to_frames(s32 seconds) {
    /* Convert a whole-second duration into game ticks by scaling with GAME_FPS.
     * NOTE (same execution): ms_to_frames applies the same GAME_FPS scale to a
     * millisecond count and then divides by MS_PER_SECOND; no byte-identical twin. */
    return seconds * GAME_FPS;
}

/* Returns the current timer-0 count in milliseconds: the 64-bit raw tick count is
 * scaled by FS_TICKS_PER_MS_SHIFT and divided by FS_TICKS_PER_MS_FP, with the
 * quotient left in the return registers by the MSL divide helper.
 * NOTE (same execution): ms64_to_minutes calls that same helper with an unscaled
 * argument and a divisor of 60000. */
void get_time_ms(void) {
    u64 timer_get_time(void);
    M2C_UNK msl_ll_div(M2C_UNK, M2C_UNK, s32, M2C_UNK);
    u64 scaledTicks = timer_get_time() << FS_TICKS_PER_MS_SHIFT;

    msl_ll_div((M2C_UNK)scaledTicks, (M2C_UNK)(scaledTicks >> 32), FS_TICKS_PER_MS_FP, 0);
}

/* Serializes a timer-base node's message fields into the save bitstream: writes
 * the 'TMRS' start tag, a "message active" u8 derived from the message id, the
 * repeat flag / start tick / period, then the 'TMRE' end tag, aborting on the
 * first nonzero bitstream-write result. NOTE (same execution): this tag-bracketed
 * fail-fast write chain is the same skeleton used by the other entity-command
 * SaveState slots (e.g. sim_teleport_entity_command_save_state and
 * sim_move_projectile_base_entity_command_save_state); only the field set differs.
 */
s32 timer_base_save_state(void *timer) {
    s32 bitstream_write_u8_alt(s8 *);
    s32 bitstream_write_u32(void *);
    s32 bitstream_write_section_tag(s32);
    s8 active;
    s32 period_result;
    s32 start_result;
    s32 repeat_result;
    s32 active_result;
    s32 tag_result;
    s32 end_tag_result;
    s8 has_message;

    tag_result = bitstream_write_section_tag(TIMER_SAVE_TAG_START);
    if (tag_result != 0) {
        return tag_result;
    }
    if (M2C_FIELD(timer, s32 *, TIMER_MESSAGE_ID) != 0) {
        has_message = 1;
    } else {
        has_message = 0;
    }
    active = has_message;
    active_result = bitstream_write_u8_alt(&active);
    if (active_result != 0) {
        return active_result;
    }
    repeat_result = bitstream_write_u8_alt(timer + TIMER_MESSAGE_REPEAT);
    if (repeat_result != 0) {
        return repeat_result;
    }
    start_result = bitstream_write_u32(timer + TIMER_MESSAGE_START);
    if (start_result != 0) {
        return start_result;
    }
    period_result = bitstream_write_u32(timer + TIMER_MESSAGE_PERIOD);
    if (period_result != 0) {
        return period_result;
    }
    end_tag_result = bitstream_write_section_tag(TIMER_SAVE_TAG_END);
    if (end_tag_result == 0) {
        end_tag_result = 0;
    }
    return end_tag_result;
}

/* LoadState (vtable slot 03) for a timer node: restore its message-presence byte,
 * repeat flag, start tick and period from the save bitstream in fail-fast order,
 * bracketed by the 'TMRS'/'TMRE' section tags; a zero presence byte releases the
 * timer first. NOTE (same execution): this is the read twin of timer_base_save_state
 * and runs the same tag-bracketed chain as the other slot_13 loaders; in this
 * build the tag checkers always return 0. */
s32 timer_base_load_state(s32 timer) {
    s32 bitstream_read_u8_alt(u8 *);
    s32 bitstream_read_u32(s32);
    s32 bitstream_read_section_tag(s32);
    u8 messagePresent;
    s32 periodStatus;
    s32 startStatus;
    s32 repeatStatus;
    s32 presenceStatus;
    s32 startTagStatus;
    s32 endTagStatus;

    startTagStatus = bitstream_read_section_tag(TIMER_BASE_SAVE_TAG_START);
    if (startTagStatus != 0) {
        return startTagStatus;
    }
    presenceStatus = bitstream_read_u8_alt(&messagePresent);
    if (presenceStatus != 0) {
        return presenceStatus;
    }
    if (messagePresent == 0) {
        timer_base_release(timer);
    }
    repeatStatus = bitstream_read_u8_alt(timer + TIMER_MESSAGE_REPEAT);
    if (repeatStatus != 0) {
        return repeatStatus;
    }
    startStatus = bitstream_read_u32(timer + TIMER_MESSAGE_START);
    if (startStatus != 0) {
        return startStatus;
    }
    periodStatus = bitstream_read_u32(timer + TIMER_MESSAGE_PERIOD);
    if (periodStatus != 0) {
        return periodStatus;
    }
    endTagStatus = bitstream_read_section_tag(TIMER_BASE_SAVE_TAG_END);
    if (endTagStatus == 0) {
        endTagStatus = 0;
    }
    return endTagStatus;
}

/* Initialise a 2D fixed-point effect vector to zero: install the vector2f vtable
 * at +0 and zero the Q12 x/y components at +4/+8.
 * NOTE (same execution): vector2f_init_xy and fx_pos_init_from_entity install this
 * same vtable but copy x/y from their arguments instead of zeroing them. */
void fx_vec_init(FxVec2 *vec) {
    extern M2C_UNK g_fx_vec2_vtable;
    vec->vtable = &g_fx_vec2_vtable;
    vec->x = 0;
    vec->y = 0;
}

/* Initialise a vector2f (FxVec2) from two signed fixed-point components: install
 * the two-slot FxVec2 vtable at +0 and copy x/y into +4/+8.  NOTE (same execution):
 * fx_pos_init_from_entity fills the same three words from an fx-position buffer,
 * and fx_vec_init installs the same vtable with both components zeroed. */
void vector2f_init_xy(FxVec2 *out, s32 *x, s32 *y) {
    extern M2C_UNK g_fx_vec2_vtable;
    out->vtable = &g_fx_vec2_vtable;
    out->x = *x;
    out->y = *y;
}

/* Initialise a 2D fixed-point position vector from an entity/source position: install the
 * vector2f vtable at +0 and copy the Q12 x/y components from the source's +4/+8 fields.
 * NOTE (same execution): vector2f_init_xy builds the same vector from two separate x/y
 * arguments, and fx_vec_init installs the same vtable but zeroes both components. */
void fx_pos_init_from_entity(FxVec2 *dstVec, const FxVec2 *srcPos) {
    extern M2C_UNK g_fx_vec2_vtable;

    dstVec->vtable = &g_fx_vec2_vtable;
    dstVec->x = srcPos->x;
    dstVec->y = srcPos->y;
}

void fx_vec_max_abs(s32 *out, void *vec) {
    M2C_UNK fx_copy(s32 *, M2C_UNK *);
    s32 fx_greater(s32 *, s32 *);
    M2C_UNK fx_negate(M2C_UNK *, s32 *);
    s32 absX;
    s32 absY;
    s32 negSrcX;
    M2C_UNK negFxX;
    s32 negSrcY;
    M2C_UNK negFxY;
    s32 cmpY;
    s32 componentX;
    s32 componentY;
    s32 maxAbs;
    /* Largest absolute component of a 2D fixed-point vector: abs() the signed
     * Q12 x/y components with fx_negate when negative, then pick the larger with
     * fx_greater.  The negate-if-negative step is the same execution as fx_abs;
     * vec2_max_abs (vec2s16_max_abs) computes the same maximum on s16 board vectors
     * but negates inline, so it is not a byte-for-byte twin of this routine. */
    componentX = M2C_FIELD(vec, s32 *, FX_VEC_X);
    absX = componentX;
    if (componentX < 0) {
        negSrcX = componentX;
        fx_negate(&negFxX, &negSrcX);
        fx_copy(&absX, &negFxX);
    }
    componentY = M2C_FIELD(vec, s32 *, FX_VEC_Y);
    absY = componentY;
    if (componentY < 0) {
        negSrcY = componentY;
        fx_negate(&negFxY, &negSrcY);
        fx_copy(&absY, &negFxY);
    }
    cmpY = absY;
    if (fx_greater(&absX, &cmpY) != 0) {
        maxAbs = absX;
    } else {
        maxAbs = absY;
    }
    *out = maxAbs;
}

#pragma opt_common_subs off
/* Same execution as target (97.3%, score 167): squared magnitude of the 2D vector at arg0+4/+8 via the DS
 * div/sqrt MMIO unit, then each component normalized by the fixed-point magnitude (>>45). Structure, calls,
 * MMIO accesses and arithmetic are correct; remaining diffs are MWCC scheduling/register-allocation choices
 * (which register takes the first component load, placement of the IO literal ldr and of the sq<<2 high-word
 * shift). A cleaner sibling-style form reaches 96.8% with only the single `mov r1,r4,lsl#2` hoisted before the
 * first strh instead of between the 24/28 stores; no C form or compiler version moves it (try_compiler all
 * identical, opt_schedule off breaks matched vec2_magnitude). */
void vec2_normalize(void *arg0) {
    s32 y;
    register s32 x;
    s32 sqrt_res;
    s64 div_res;
    register s64 sq;
    volatile u8 *io;

    if (*(volatile s32 *)((u8 *)arg0 + 4) == 0) {
        if (*(volatile s32 *)((u8 *)arg0 + 8) == 0) return;
    }
    y = *(volatile s32 *)((u8 *)arg0 + 8);
    x = *(volatile s32 *)((u8 *)arg0 + 4);
    sq = (s64)x * x + (s64)y * y;
    io = (volatile u8 *)0x04000280;
    *(volatile u16 *)(io + 0) = 2;
    *(volatile s32 *)(io + 16) = 0;
    *(volatile s32 *)(io + 20) = 0x01000000;
    *(volatile s32 *)(io + 24) = sq;
    *(volatile s32 *)(io + 28) = (s32)((uInt)sq >> 32);
    *(volatile u16 *)(io + 48) = 1;
    *(volatile s32 *)(io + 56) = (s32)(sq << 2);
    *(volatile s32 *)(io + 60) = (s32)((sq << 2) >> 32);
    while (*(volatile u16 *)(io + 48) & 32768) {}
    sqrt_res = *(volatile s32 *)0x040002b4;
    while (*(volatile u16 *)0x04000280 & 32768) {}
    div_res = *(volatile s64 *)0x040002a0;
    div_res = div_res * sqrt_res;
    *(s32 *)((u8 *)arg0 + 4) = (s32)((div_res * *(s32 *)((u8 *)arg0 + 4) + 0x100000000000LL) >> 45);
    *(s32 *)((u8 *)arg0 + 8) = (s32)((div_res * *(s32 *)((u8 *)arg0 + 8) + 0x100000000000LL) >> 45);
}
#pragma opt_common_subs off
/* Compute the rounded integer magnitude of the 2D vector at vec+4/+8 with the
 * DS square-root unit: 4*(x*x + y*y) is written as a 64-bit parameter and the
 * returned root is halved with round-to-nearest. A zero vector yields zero.
 * NOTE (same execution): vec3_magnitude shares this sqrt/rounding tail but sums
 * three components and returns its result; no byte-identical twin is known.
 */
void vec2_magnitude(s32 *out, s32 *vec) {
    s64 sq;
    s32 x, y;
    if (vec[1] == 0 && vec[2] == 0) { *out = 0; return; }
    x = vec[1];
    y = ((volatile s32 *)vec)[2];
    sq = (s64)x * x;
    sq += (s64)y * y;
    *(volatile u16 *)REG_SQRT_CNT = SQRT_START;
    *(volatile s32 *)REG_SQRT_PARAM_LO = (s32)(sq << 2);
    *(volatile s32 *)REG_SQRT_PARAM_HI = (s32)((sq << 2) >> 32);
    while (*(volatile u16 *)REG_SQRT_CNT & SQRT_BUSY) {}
    *out = (*(volatile s32 *)REG_SQRT_RESULT + 1) >> 1;
}
#pragma opt_common_subs on
/* Vector2f vtable slot 1: the deleting destructor. Releases the effect-arena
 * block holding the vector and returns the object pointer unchanged.
 * NOTE (same execution): unit_container_effect_delete runs the same
 * effect_free-then-return-object skeleton for its own container object. */
s32 vector2f_slot_01(s32 vec) {
    M2C_UNK effect_free();
    effect_free();
    return vec;
}

/* Zero-initialise a board position: install the shared g_board_pos_vtable, then
 * set both s16 coordinates to 0.
 * NOTE (same execution): make_board_pos(this, 0, 0) performs these same three
 * stores, and vector2u16_init uses the same vtable/x/y store shape with a
 * different vtable and caller-supplied coordinates. */
void point2d_init(BoardPos *point) {
    extern M2C_UNK g_board_pos_vtable;
    point->vtable = &g_board_pos_vtable;
    point->x = 0;
    point->y = 0;
}

/* Construct a world-view board-position cursor: install the shared BoardPos vtable,
 * then store the s16 x/y tile coordinates. NOTE (same execution): vector2u16_init is
 * byte-identical apart from its vtable, and point2d_init installs this same vtable
 * but zeroes the coordinates. */
void make_board_pos(BoardPos *pos, s16 x, s16 y) {
    extern M2C_UNK g_board_pos_vtable;
    pos->vtable = &g_board_pos_vtable;
    pos->x = x;
    pos->y = y;
}

/* Install the shared vtable and copy the s16 x/y of one BoardPos into another.
 * NOTE (same execution): byte-identical to board_pos_copy, which performs the
 * same vtable/x/y copy on the same BoardPos layout. */
void board_pos_assign(BoardPos *dst, const BoardPos *src) {
    extern M2C_UNK g_board_pos_vtable;
    dst->vtable = &g_board_pos_vtable;
    dst->x = src->x;
    dst->y = src->y;
}

void board_pos_copy(BoardPos *dst, const BoardPos *src) {
    /* Copy a board position into dst: install the shared BoardPos vtable and copy
     * the two s16 tile coordinates. NOTE (same execution): func_020f2a68 is a
     * byte-identical twin of this function. */
    extern M2C_UNK g_board_pos_vtable;
    dst->vtable = &g_board_pos_vtable;
    dst->x = src->x;
    dst->y = src->y;
}

