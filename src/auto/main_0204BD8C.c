/* 86 functions from 0x0204AEE0 to 0x0204BECC (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

/* Same execution as the target. The remaining object diff is one MWCC -O4,p
 * codegen cluster: the heap literal loads at entry instead of after the 2305
 * check (swapping two pool words), the frame is push{r4-r7,lr}/sub#12 rather
 * than push{r3-r7,lr}/sub#16, and size/i get r7/r6 rather than r6/r7. */

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

/* Same execution as the original: the pair byte at sp+4 is read as
   `add r6,sp,#4; ldrb r0,[r6]` in the ROM, while we emit
   `add r6,sp,#0; ldrb r0,[r6,#4]` (identical effective address). */

#pragma optimization_level 2
/* Same execution pattern as battle_saves_signature_write/func_0204b248: the three
 * fs_current_device state checks with the shared fs_transfer_request fallback. */

#pragma optimization_level 2

#pragma thumb on
#pragma optimization_level 2
/* Same execution as the target and as battle_saves_signature_write / func_0204b248 /
 * func_0204bc44: the three-way fs_current_device state machine with the shared
 * fs_transfer_request fallback. The remaining diff is only the MWCC frame padding
 * (an extra saved r3 instead of four unused stack bytes). */
s32 card_page_flush(void *arg0) {
    void file_io_lock_acquire(M2C_UNK);
    void file_io_lock_release(M2C_UNK);
    s32 fs_current_device(void);
    s32 fs_transfer_request(s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern u16 g_file_io_lock_id;
    register void *r5 asm("r5");
    register s32 var_r4 asm("r4");
    register s32 var_r6 asm("r6");
    s32 state;

    r5 = arg0;
    var_r6 = 0;
    if (M2C_FIELD(r5, u8 *, 24) != 0) {
        card_page_write_checksum(r5);
        var_r4 = 0;
        file_io_lock_acquire(g_file_io_lock_id);
        state = ((u8)fs_current_device() == 2);
        if (state != 0) {
            var_r4 = (fs_transfer_request(M2C_FIELD(r5, s32 *, 32), M2C_FIELD(r5, s32 *, 12), M2C_FIELD(r5, s32 *, 16), 0, 0, 0, 7, 10, 2) != 0);
        } else {
            state = ((u8)fs_current_device() == 1);
            if (state != 0) {
                var_r4 = (fs_transfer_request(M2C_FIELD(r5, s32 *, 32), M2C_FIELD(r5, s32 *, 12), M2C_FIELD(r5, s32 *, 16), 0, 0, 0, 8, 10, 2) != 0);
            } else {
                state = ((u8)fs_current_device() == 3);
                if (state != 0) {
                    var_r4 = (fs_transfer_request(M2C_FIELD(r5, s32 *, 32), M2C_FIELD(r5, s32 *, 12), M2C_FIELD(r5, s32 *, 16), 0, 0, 0, 8, 10, 2) != 0);
                }
            }
        }
        M2C_FIELD(r5, u8 *, 24) = 0U;
        if (var_r4 == 0) {
            var_r6 = 1;
        }
        file_io_lock_release(g_file_io_lock_id);
    }
    return var_r6;
}
/* Flush a settings card page to the current save device, free its DMA buffer and
 * clear the pointer at CARD_PAGE_BUFFER. NOTE (same execution): the release-and-clear
 * tail matches release_cached_query_listener, and card_page_flush shares the
 * device-check/transfer path with battle_saves_signature_write. */
void card_page_flush_and_free(void *page) {
    M2C_UNK card_page_flush();
    M2C_UNK effect_free(s32);
    card_page_flush();
    effect_free(M2C_FIELD(page, s32 *, CARD_PAGE_BUFFER));
    M2C_FIELD(page, s32 *, CARD_PAGE_BUFFER) = 0;
}

/* Copy `length` bytes from a settings card page's DMA buffer at `position` (just
 * past its leading checksum word) into the caller's `dst`; unlike
 * sound_stream_copy_raw this does not set the page's dirty flag.
 * NOTE (same execution): sound_stream_copy_raw is the opposite-direction twin,
 * sharing the buffer/checksum/position addressing and the msl_memcpy tail call. */
void sound_stream_copy_bytes(void *page, s32 position, void *dst, u32 length) {
    M2C_UNK msl_memcpy(s32, M2C_UNK, M2C_UNK);
    msl_memcpy(M2C_FIELD(page, s32 *, CARD_PAGE_BUFFER) + CARD_PAGE_CHECKSUM_SIZE + position, dst, length);
}

/* Copy length bytes from src into a settings card page's DMA buffer at the given
 * position (just past its leading checksum word), then mark the page dirty so the
 * cached CRC is refreshed before the next transfer.
 * NOTE (same execution): sound_stream_copy_bytes copies the other way, from that
 * same buffer into the caller, and does not set the dirty flag. */
void sound_stream_copy_raw(void *page, s32 position, void *src, u32 length) {
    msl_memcpy(src, *(u8 **)((u8 *)page + CARD_PAGE_BUFFER) + CARD_PAGE_CHECKSUM_SIZE + position, length);
    *(s8 *)((u8 *)page + CARD_PAGE_DIRTY_FLAG) = 1;
}

s32 card_page_slot_01(s32 page) {
    M2C_UNK effect_free();

    /* Deleting destructor (card-page vtable slot 01): free the page effect (self is
     * still in r0 for the bare effect_free call) and return the original pointer.
     * NOTE (same execution): byte-identical to entity_blueprint_slot_01,
     * d_list_item_slot_01, unit_container_effect_delete, movie_vram_transfer_slot_01
     * and cxxabiv1_type_info_non_deleting_destructor; card_page_slot_00 is the
     * matching no-op non-deleting slot. */
    effect_free();
    return page;
}

/* Vtable slot 00 of a settings card page: the non-deleting destructor. A page
 * owns no resources that this slot must release, so it is an empty no-op.
 * NOTE (same execution): every empty `bx lr` no-op destructor, e.g.
 * noop_destructor, vector2f_slot_00 and the other trivial vtable-slot-0
 * teardowns in this build; card_page_slot_01 is the deleting twin that frees
 * the page through effect_free and returns the original pointer. */
void card_page_slot_00(void) {
}
