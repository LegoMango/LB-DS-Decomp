/* 42 functions from 0x0204BECC to 0x0204CEB8 (main), found by ds-decomp. */
#include "common.h"

void *fs_region_get_size(s32);
void *fs_region_get_base(s32);
void *fs_region_reserve(s32, u32, s32);
void *exp_heap_create_aligned(void *, u32, s32);
void zero_four_words(void *);
void vtable_allocator_init(void *, void *, s32);
void *effect_alloc(s32, void *, s32);
void effect_free();
void mutex_lock(void *);
void mutex_unlock(void *);

extern M2C_UNK g_effect_arena;
extern M2C_UNK g_effect_arena_mutex;
extern M2C_UNK g_effect_allocator;
extern M2C_UNK data_02148770;

typedef struct {
    u32 unk0;
    u32 unk4;
} Unk021544A0;

#pragma thumb on
/* Switches the active streaming-sound effect. Clears the stream position and the
 * read/write flags in the global stream state, records keepParam in byte +1, then:
 * stops the current stream (saving its parameter to +8 when keepParam is set),
 * opens newStream and restores that parameter, and finally finalizes it. The status
 * code is 0 on success and 1/2/3 on the various failures. If newStream is already
 * current, it finalizes the current stream instead (or returns 0 when both are 0).
 * Intended names (rename_symbol blocked by stale DB entries): this function is
 * the stream switch, and the global 16-byte block holds the cursor, saved
 * parameter and current stream handle. */
s32 sound_stream_switch(s32 newStream, s32 keepParam) {
    s32 sound_stream_verify_writable(s32 stream);
    void card_page_set_checksum(s32 stream, s32 param);
    u32 func_0204bc44(s32 stream);
    s32 card_page_compute_checksum(s32 stream);
    s32 card_page_flush_and_free(s32 stream);
    extern u8 g_sound_stream_state[];
    s32 status;

    *(s32 *)(g_sound_stream_state + 4) = 0;
    g_sound_stream_state[1] = keepParam;
    g_sound_stream_state[2] = 0;
    g_sound_stream_state[0] = 0;
    if (newStream != *(s32 *)(g_sound_stream_state + 12)) {
        if (*(s32 *)(g_sound_stream_state + 12) != 0) {
            if (keepParam != 0)
                *(s32 *)(g_sound_stream_state + 8) = card_page_compute_checksum(*(s32 *)(g_sound_stream_state + 12));
            else
                *(s32 *)(g_sound_stream_state + 8) = 0;
            status = card_page_flush_and_free(*(s32 *)(g_sound_stream_state + 12));
            *(s32 *)(g_sound_stream_state + 12) = 0;
            switch (status) {
            case 0:
                break;
            case 2:
            case 3:
                return status;
            default:
                return 3;
            }
        }
        if (newStream != 0) {
            status = func_0204bc44(newStream);
            switch (status) {
            case 0:
            case 2:
            case 3:
                *(s32 *)(g_sound_stream_state + 12) = newStream;
                card_page_set_checksum(newStream, *(s32 *)(g_sound_stream_state + 8));
                break;
            case 1:
                return status;
            default:
                return 3;
            }
        }
    } else if (*(s32 *)(g_sound_stream_state + 12) == 0)
        return 0;
    if (*(s32 *)(g_sound_stream_state + 12) != 0)
        return sound_stream_verify_writable(*(s32 *)(g_sound_stream_state + 12));
    return 0;
}
/* Feed length bytes from src into the active sound stream's DMA buffer, switching
 * to the stream's successor when the buffer fills. Sets the writing flag and advances
 * the queued-byte cursor; returns 0 on success, 1 when no stream is active and 3 on
 * a switch/write failure.
 * NOTE (same execution): sound_stream_write_raw runs the same copy/switch loop without the
 * readiness check and treats switch error code 3 as success. */
s32 sound_stream_write(s32 src, u32 length) {
    u32 sound_stream_free_bytes(void *);
    s32 sound_stream_can_write(void *);
    void sound_stream_copy_bytes(void *, s32, s32, u32);
    s32 sound_stream_switch(s32, s32);
    extern u8 g_sound_stream_state[];
    u8 *p = g_sound_stream_state;
    u32 n, available, position;
    s32 next, result;

    p[SOUND_STREAM_WRITING] = 1;
    if (*(void **)(p + SOUND_STREAM_ACTIVE) == 0)
        return SOUND_STREAM_NO_ACTIVE;
    if (length != 0) {
        do {
            available = sound_stream_free_bytes(*(void **)(p + SOUND_STREAM_ACTIVE)) - *(u32 *)(p + SOUND_STREAM_CURSOR);
            if (available == 0) {
                next = *(s32 *)(*(u32 *)(p + SOUND_STREAM_ACTIVE) + SOUND_STREAM_NEXT_OFF);
                if (next != 0) {
                    result = sound_stream_switch(next, 1);
                    if (result != 0)
                        return result;
                    *(u32 *)(p + SOUND_STREAM_CURSOR) = 0;
                    available = sound_stream_free_bytes(*(void **)(p + SOUND_STREAM_ACTIVE)) - *(u32 *)(p + SOUND_STREAM_CURSOR);
                } else
                    return SOUND_STREAM_ERROR;
            }
            n = length;
            if (available < length)
                n = available;
            if (sound_stream_can_write(*(void **)(p + SOUND_STREAM_ACTIVE)) != 0) {
                sound_stream_copy_bytes(*(void **)(p + SOUND_STREAM_ACTIVE), *(u32 *)(p + SOUND_STREAM_CURSOR), src, n);
                position = *(u32 *)(p + SOUND_STREAM_CURSOR);
                src += n;
                position += n;
                length -= n;
                *(u32 *)(p + SOUND_STREAM_CURSOR) = position;
            } else
                return SOUND_STREAM_ERROR;
        } while (length != 0);
    }
    return 0;
}
/* Feed length bytes from src into the active sound stream's raw DMA buffer, switching
 * to the stream's successor when the buffer fills. Raw counterpart of sound_stream_write:
 * it skips the readiness check, copies through sound_stream_copy_raw and treats a switch
 * error code of 3 as success.
 * NOTE (same execution): sound_stream_write runs the same copy/switch loop but checks
 * readiness with sound_stream_can_write and propagates switch error 3. */
s32 sound_stream_write_raw(s32 src, u32 length) {
    u32 sound_stream_free_bytes(void *);
    void sound_stream_copy_raw(void *, s32, s32, u32);
    s32 sound_stream_switch(s32, s32);
    extern u8 g_sound_stream_state[];
    u8 *p = g_sound_stream_state;
    u32 remaining = length;
    u32 position;
    u32 available;
    u32 n;
    s32 next;
    s32 result;

    p[SOUND_STREAM_WRITING_RAW] = 1;
    if (*(void **)(p + SOUND_STREAM_ACTIVE) == 0) {
        return SOUND_STREAM_NO_ACTIVE;
    }
    if (remaining != 0) {
        position = *(u32 *)(p + SOUND_STREAM_CURSOR);
        do {
            available = sound_stream_free_bytes(*(void **)(p + SOUND_STREAM_ACTIVE)) - position;
            if (available == 0) {
                next = *(s32 *)(*(u32 *)(p + SOUND_STREAM_ACTIVE) + SOUND_STREAM_NEXT_OFF);
                if (next != 0) {
                    result = sound_stream_switch(next, 1);
                    if (result == SOUND_STREAM_ERROR) {
                        result = 0;
                    }
                    if (result != 0) {
                        return result;
                    }
                    *(u32 *)(p + SOUND_STREAM_CURSOR) = 0;
                    position = 0;
                    available = sound_stream_free_bytes(*(void **)(p + SOUND_STREAM_ACTIVE)) - position;
                } else {
                    return SOUND_STREAM_ERROR;
                }
            }
            n = remaining;
            if (available < remaining) {
                n = available;
            }
            sound_stream_copy_raw(*(void **)(p + SOUND_STREAM_ACTIVE), position, src, n);
            src += n;
            remaining -= n;
            position = *(u32 *)(p + SOUND_STREAM_CURSOR) + n;
            *(u32 *)(p + SOUND_STREAM_CURSOR) = position;
        } while (remaining != 0);
    }
    return 0;
}
#pragma thumb off

s32 comp_header_set(s32 *header) {
    extern void *g_comp_header;
    extern M2C_UNK g_comp_expand_state;

    /* Accepts a freshly read COMP archive header as the active one, resets the
     * expansion progress counters and reports whether the 'COMP' magic matched.
     * NOTE (same execution): no whole-function twin; the adjacent header getters
     * comp_header_get_total_size/comp_header_get_chunk_count/comp_header_get_mode each compile to a single load. */
    g_comp_header = header;
    M2C_FIELD(&g_comp_expand_state, s32 *, COMP_EXPAND_BYTES_WRITTEN) =
        M2C_FIELD(&g_comp_expand_state, s32 *, COMP_EXPAND_CHUNKS_DONE) = 0;
    return *header == COMP_MAGIC;
}

/* Returns the uncompressed total size cached in the active COMP archive header; the
 * stream loader uses it to size the output buffer. NOTE (same execution): the sibling
 * getters comp_header_get_mode and func_0204c0cc are single-load field readers too;
 * only the field offset differs. */
s32 comp_header_get_total_size(void) {
    extern void *g_comp_header;
    return M2C_FIELD(g_comp_header, s32 *, 4);
}

/* Returns the compression-mode field of the active COMP archive header.
 * NOTE (same execution): the sibling header getters comp_header_get_total_size,
 * func_0204c0cc and comp_header_get_chunk_size each compile to a single load
 * from the same g_comp_header block. */
s32 comp_header_get_mode(void) {
    extern void *g_comp_header;
    return M2C_FIELD(g_comp_header, s32 *, COMP_HEADER_MODE);
}

s32 comp_header_get_chunk_count(void) {
    extern void *g_comp_header;

    /* Return the active COMP archive header's chunk count (+8): how many LZ chunks
     * comp_expand_chunk must expand. NOTE (same execution): this is one of the
     * single-load header getters — its siblings (uncompressed size at +4, mode at
     * +12) compile to the same one-load shape from the same g_comp_header pointer. */
    return M2C_FIELD(g_comp_header, s32 *, COMP_HEADER_CHUNK_COUNT);
}

/* Returns the expanded size of the chunk at chunkIndex from the active COMP header's
 * per-chunk size table (u32 entries starting at COMP_HEADER_CHUNK_SIZES).
 * NOTE (same execution): the sibling getters comp_header_get_total_size/comp_header_get_chunk_count/comp_header_get_mode
 * each compile to a single load from the same header; this one adds the index shift. */
s32 comp_header_get_chunk_size(s32 chunkIndex) {
    extern void *g_comp_header;
    return M2C_FIELD((s8 *)g_comp_header + chunkIndex * 4, s32 *, COMP_HEADER_CHUNK_SIZES);
}
