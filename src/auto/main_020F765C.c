/* 24 functions from 0x020F765C to 0x020F8620 (main), found by ds-decomp. */
#include "common.h"

typedef struct Data0215cfa8 { s32 *unk_0; s32 unk_4; s32 unk_8; s32 unk_c; s32 unk_10; s32 unk_14; s32 unk_18; s32 unk_1c; s32 *unk_20; } Data0215cfa8;

/* MODS graphics frame state (same layout as ModsGraphicsInfo in main_020F6730.c):
 * a stream object at +0 whose vtable method 5 begins a frame and method 4 reads
 * size+4 bytes into a frame buffer; double-buffered frame descriptors at
 * +112..+136 and a 15-word renderer output block at +52. */
typedef struct ModsStreamVtbl {
    void *unused[2];
    s32 (*m2)(void *, s32);
    void (*m3)(void *, s32, s32);
    u32 (*readData)(void *, u32, u32);
    void (*beginFrame)(void *);
} ModsStreamVtbl;

typedef struct {
    ModsStreamVtbl *vtbl;
} ModsStream;

typedef struct {
    ModsStream *stream;                 /* 0 stream/decoder object */
    u32 pad4[2];
    u32 maxFrames;                      /* 12 frame limit */
    u8 pad10[14];
    u16 frameScale;                     /* 30 multiplier for frameOffset */
    u32 pad20[5];
    void *frameInfo;                    /* 52 15-word renderer output block */
    u32 pad38[9];
    u32 *spriteBuffers;                 /* 92 per-slot sprite buffers */
    u32 *paletteBuffers;                /* 96 per-slot palette buffers */
    u32 pad64[3];
    u32 frameData[2];                   /* 112 double-buffered stream buffers */
    u32 frameWords[2];                  /* 120 data size high 14 bits (words) */
    u32 readCursor[2];                  /* 128 cursor advanced by readData */
    u32 frameOffset[2];                 /* 136 data size low 14 bits */
    s32 currentBuffer;                  /* 144 active buffer index (0/1) */
    u32 pad94;
    u32 frameCount;                     /* 152 frames processed */
    u32 pad9c[4];
    u32 slotIndices[6];                 /* 172 slots copied into frameInfo */
    u32 field_c4;                       /* 196 */
    u32 scaledOffset;                   /* 200 frameScale * frameOffset */
} ModsFrameState;

/* Advances the MODS graphics stream one frame: toggles the double buffer, splits
 * the next packed (words << 14 | offset) descriptor, refills the previous buffer
 * through the stream's read method, copies the six slot sprite/palette pointers
 * into the renderer block and scales the frame offset.  Returns 0 at the frame
 * limit, else 1.  NOTE (same execution): no whole-function twin; the frame-limit
 * check is shared with mods_graphics_info_advance, mods_graphics_advance_stream and mods_frame_prepare. */
s32 mods_frame_advance(ModsFrameState *p) {
    s32 i;
    u32 val;
    void **vt;
    if (p->frameCount == p->maxFrames) return 0;
    p->frameCount++;
    i = p->currentBuffer;
    p->currentBuffer = (i + 1) % 2;
    ((void (*)(void *))(*(void ***)p->stream)[5])(p->stream);
    val = *(u32 *)(p->readCursor[p->currentBuffer] + p->frameWords[p->currentBuffer] + p->frameData[p->currentBuffer]);
    p->frameWords[i] = val >> 14;
    p->frameOffset[i] = val & 16383;
    *(u32 *)p->frameInfo = p->frameData[p->currentBuffer] + p->readCursor[p->currentBuffer];
    if (p->frameCount < p->maxFrames) {
        void *stream = p->stream;
        u32 words = p->frameWords[i];
        vt = (void **)stream;
        vt = (void **)*vt;
        p->readCursor[i] = ((u32 (*)(void *, u32, u32))vt[4])(stream, p->frameData[i], words + 4);
    }
    for (i = 0; i < 6; i++) {
        ((u32 *)p->frameInfo)[i + 3] = p->spriteBuffers[p->slotIndices[i]];
        ((u32 *)p->frameInfo)[i + 9] = p->paletteBuffers[p->slotIndices[i]];
    }
    p->scaledOffset = p->frameScale * p->frameOffset[p->currentBuffer];
    return 1;
}

s32 mods_graphics_select_frame(void *state, s32 frameIndex) {
    void *stream;
    void **vtbl;
    s32 (*seekFn)(void *, s32);
    s32 header;

    /* Selects a MODS graphics frame by index: validate the index against the
     * frame-record count, seek the stream to the chosen record's byte offset,
     * publish the record's frame word, begin a frame, read a 4-byte packed header
     * (words<<14 | byteOffset), store its split halves, then read the frame body
     * into the destination buffer.  Returns 0 on a bad index or a failed seek,
     * else 1.  NOTE (same execution): no whole-function twin; the >>14 / &16383
     * header split is the same as mods_frame_advance's descriptor split, and the
     * index-vs-count guard mirrors the frame-limit guards in
     * mods_graphics_advance_stream and mods_frame_advance. */
    if (frameIndex < 0) goto fail;
    if ((u32) frameIndex < M2C_FIELD(state, u32 *, MODS_SELECT_FRAME_LIMIT)) goto body;
fail:
    return 0;
body:
    stream = M2C_FIELD(state, void **, 0);
    vtbl = (void **) stream;
    vtbl = (void **) *vtbl;
    seekFn = (s32 (*)(void *, s32)) vtbl[2];
    if (seekFn(stream, M2C_FIELD(state, s32 *, MODS_SELECT_SEEK_BASE) + M2C_FIELD((u8 *) M2C_FIELD(state, void **, MODS_SELECT_RECORDS) + frameIndex * 8, s32 *, 4)) == 0) return 0;
    M2C_FIELD(state, s32 *, MODS_SELECT_FRAME_WORD_OUT) = M2C_FIELD((u8 *) M2C_FIELD(state, void **, MODS_SELECT_RECORDS) + frameIndex * 8, s32 *, 0);
    stream = M2C_FIELD(state, void **, 0);
    ((void (*)(void *))(((void **) * (void **) stream)[5]))(stream);
    M2C_FIELD(state, s32 *, MODS_SELECT_ACTIVE_FLAG) = 1;
    stream = M2C_FIELD(state, void **, 0);
    ((void (*)(void *, s32 *, s32))(((void **) * (void **) stream)[3]))(stream, &header, 4);
    M2C_FIELD(state, u32 *, MODS_SELECT_WORDS) = (u32) header >> 14;
    M2C_FIELD(state, u32 *, MODS_SELECT_BYTE_OFFSET) = (u32) header & 16383;
    M2C_FIELD(state, s32 *, MODS_SELECT_CURSOR) = 0;
    stream = M2C_FIELD(state, void **, 0);
    vtbl = (void **) stream;
    vtbl = (void **) *vtbl;
    ((void (*)(void *, s32, s32)) vtbl[3])(stream, M2C_FIELD(state, s32 *, MODS_SELECT_BODY_DEST), M2C_FIELD(state, s32 *, MODS_SELECT_WORDS) + 4);
    return 1;
}

s32 mods_graphics_select_first_frame(void *state) {
    /* Rewinds a MODS graphics stream to its first frame: tail-calls the frame
     * selector with frame index 0 and returns its success flag.  NOTE (same
     * execution): array_vector2u8_pop_front and msg_comm_submit_member_scan are
     * the same zero-argument tail-call wrapper; the caller
     * mods_graphics_rewind_to_first_frame normalises this result to 0/1 exactly
     * like its other guard-and-delegate wrappers. */
    return mods_graphics_select_frame(state, 0);
}

s32 mods_graphics_advance_stream(ModsGraphicsState *info) {
    s32 extra;
    u32 next;
    s32 i;

    /* Decodes the next MODS graphics stream chunk and publishes its frame
     * pointer: checks the ADPCM flag bit, advances the decoder cursor (plus
     * four bytes for the MODSN3 variant), stores decoder+948 into this
     * slot's pointer-table entry, clears the slot write count/index, wraps
     * all six slot cursors at the slot count and bumps the processed-frame
     * counter.  Returns 0 at the frame limit, else 1.  NOTE (same execution):
     * the +156/+160 frame-limit guard is shared with mods_graphics_info_advance,
     * mods_frame_prepare and mods_frame_advance; the six-cursor wrap is the same
     * counter pattern as their +196/+168 single-cursor wrap. */
    if (info->frameLimit > info->framesProcessed) {
        return 0;
    }
    if ((*(u16 *)info->decoder->dataCursor & 32768) != 0) {
        info->adpcmFlag = 1;
        extra = 4;
    } else {
        info->adpcmFlag = 0;
        extra = 0;
    }
    *(u32 *)info->decoder += info->readChunk(info->decoder);
    if ((info->formatCode[0] == 'N') && (info->formatCode[1] == '3')) {
        *(u32 *)info->decoder += extra;
    }
    info->slotPointers[info->slotCursors[0]] = info->decoder->framePointer;
    info->writeCount = 0;
    info->slotIndex = 0;
    for (i = 0; i < 6; i++) {
        next = info->slotCursors[i];
        next++;
        info->slotCursors[i] = next;
        if (info->slotCount == next) {
            info->slotCursors[i] = 0;
        }
    }
    info->framesProcessed++;
    return 1;
}

s32 mods_frame_prepare(void *state, s32 dstAddr, s32 span, s32 mode) {
    M2C_UNK movie_xfer_alloc_tracked();
    s32 mods_pool_get_blank_block(void);
    void func_02134bb4_unk(void *);
    void func_020f7eb0(void *);

    /* Prepares and runs one MODS animation frame: picks the current slot's
       index/palette buffers, or (mode != 0) lazily allocates per-call buffers
       and fills a 9-word block for the helper, then points the pixel converter
       at them, stores the output base/stride and advances the counters.
       The +156/+196/+168 counter advance has the same execution as
       mods_graphics_info_advance; the frame-limit check is shared with mods_graphics_advance_stream. */
    void *ctx;
    s32 dst;
    s32 spanTiles;
    s32 useMode;
    void *buf;
    u32 args[9];

    ctx = state;
    dst = dstAddr;
    spanTiles = span;
    useMode = mode;

    if (*(u32 *)((u8 *)ctx + 156) >= *(u32 *)((u8 *)ctx + 160)) {
        return 0;
    }

    if (useMode != 0) {
        if (*(void **)((u8 *)ctx + 104) == NULL) {
            buf = (void *)movie_xfer_alloc_tracked(*(u32 *)((u8 *)ctx + 20) << 8);
            *(void **)((u8 *)ctx + 104) = buf;
            if (buf == NULL) {
                return 0;
            }
        }
        if (*(void **)((u8 *)ctx + 108) == NULL) {
            buf = (void *)movie_xfer_alloc_tracked((*(u32 *)((u8 *)ctx + 20) >> 1) << 8);
            *(void **)((u8 *)ctx + 108) = buf;
            if (buf == NULL) {
                return 0;
            }
        }

        args[0] = ((u32 *)*(void **)((u8 *)ctx + 92))[*(u32 *)((u8 *)ctx + 196)];
        args[1] = ((u32 *)*(void **)((u8 *)ctx + 96))[*(u32 *)((u8 *)ctx + 196)];
        args[2] = *(u32 *)((u8 *)ctx + 104);
        args[3] = *(u32 *)((u8 *)ctx + 108);
        args[4] = *(u32 *)((u8 *)ctx + 16);
        args[5] = *(u32 *)((u8 *)ctx + 20);
        args[6] = ((u32 *)*(void **)((u8 *)ctx + 100))[*(u32 *)((u8 *)ctx + 196)];
        args[7] = mods_pool_get_blank_block();
        if (useMode == 2) {
            args[8] = 0;
        } else {
            args[8] = 1;
        }
        func_02134bb4_unk(args);
        *(void **)((u8 *)ctx + 60) = *(void **)((u8 *)ctx + 104);
        *(void **)((u8 *)ctx + 64) = *(void **)((u8 *)ctx + 108);
    } else {
        *(u32 *)((u8 *)ctx + 60) = ((u32 *)*(void **)((u8 *)ctx + 92))[*(u32 *)((u8 *)ctx + 196)];
        *(u32 *)((u8 *)ctx + 64) = ((u32 *)*(void **)((u8 *)ctx + 96))[*(u32 *)((u8 *)ctx + 196)];
    }

    *(s32 *)((u8 *)ctx + 68) = dst;
    *(s32 *)((u8 *)ctx + 72) = spanTiles << 1;
    func_020f7eb0((u8 *)ctx + 60);
    *(u32 *)((u8 *)ctx + 156) += 1;
    *(u32 *)((u8 *)ctx + 196) += 1;
    if (*(u32 *)((u8 *)ctx + 196) == *(u32 *)((u8 *)ctx + 168)) {
        *(u32 *)((u8 *)ctx + 196) = 0;
    }
    return 1;
}

/* Advances the MODS graphics info one animation step: returns 0 once the frame
 * index reaches its limit, otherwise bumps the frame index and the current slot
 * index (wrapping it at the slot count).  NOTE (same execution): the frame-index
 * and slot-index bump is shared with mods_frame_prepare, and the +156/+160
 * frame-limit guard is shared with mods_graphics_advance_stream and
 * mods_frame_advance. */
s32 mods_graphics_info_advance(void *info) {
    s32 nextSlot;
    u32 frameIndex;

    frameIndex = M2C_FIELD(info, u32 *, MODS_GFX_FRAME_INDEX);
    if (frameIndex >= (u32) M2C_FIELD(info, u32 *, MODS_GFX_FRAME_LIMIT)) {
        return 0;
    }
    M2C_FIELD(info, u32 *, MODS_GFX_FRAME_INDEX) = (u32) (frameIndex + 1);
    nextSlot = M2C_FIELD(info, s32 *, MODS_GFX_SLOT_INDEX) + 1;
    M2C_FIELD(info, s32 *, MODS_GFX_SLOT_INDEX) = nextSlot;
    if (nextSlot == M2C_FIELD(info, s32 *, MODS_GFX_SLOT_COUNT)) {
        M2C_FIELD(info, s32 *, MODS_GFX_SLOT_INDEX) = 0;
    }
    return 1;
}

s32 mods_graphics_info_get_frame_offset(ModsFrameState *state) {
    /* Returns the active frame's byte offset: the low 14 bits of the packed stream
     * header, held in the double-buffered frameOffset array and selected by
     * currentBuffer. No byte-identical twin; the guarded getter forwards here. */
    return (s32) state->frameOffset[state->currentBuffer];
}

/* Appends one typed item to the current slot of a stream buffer via the slot's write
   cursor (+52), then advances the slot index (+208) and written count (+204).
   Selector (+28): 0 = none, 1/2 = pointer entry, 3 = IMA-ADPCM block, else raw copy.
   Slot stride is 5368 bytes. */
s32 slot_buffer_write_item(void *state, void *data) {
    s32 func_021286ac_unk(void *);
    void func_0212906c_unk(void *);
    void mods_adpcm_state_init(ModsAdpcmState *, ModsAdpcmStreamHeader *);
    void func_020f86a4(void *, void *, s32, void *);
    void mi_cpu_copy16(void *, void *, s32);

    u8 *ctx = (u8 *)state;
    void *payload = data;
    u32 tmp;

    if (*(u32 *)(ctx + 204) == *(u32 *)(ctx + 200)) {
        return 0;
    }
    tmp = *(u16 *)(ctx + 28);
    if (tmp == 0) {
        return 0;
    }

    if (tmp == 1) {
        u32 index = *(u32 *)(ctx + 208);
        u32 entrySize = 5368;
        u32 cursor = **(u32 **)(ctx + 52);
        u32 offset = index * entrySize;
        *(u32 *)(*(u32 *)(ctx + 88) + offset) = cursor;
        *(void **)(*(u32 *)(ctx + 88) + *(u32 *)(ctx + 208) * entrySize + 4) = payload;
        tmp = func_021286ac_unk((void *)(*(u32 *)(ctx + 88) + *(u32 *)(ctx + 208) * entrySize));
        **(u32 **)(ctx + 52) = **(u32 **)(ctx + 52) + tmp;
    } else if (tmp == 2) {
        u32 index = *(u32 *)(ctx + 208);
        u32 entrySize = 5368;
        u32 cursor = **(u32 **)(ctx + 52);
        u32 offset = index * entrySize;
        *(u32 *)(*(u32 *)(ctx + 88) + offset) = cursor;
        *(void **)(*(u32 *)(ctx + 88) + *(u32 *)(ctx + 208) * entrySize + 4) = payload;
        func_0212906c_unk((void *)(*(u32 *)(ctx + 88) + *(u32 *)(ctx + 208) * entrySize));
        **(u32 **)(ctx + 52) = **(u32 **)(ctx + 52) + 40;
    } else if (tmp == 3) {
        if (*(u32 *)(ctx + 164) == 1) {
            mods_adpcm_state_init((void *)(*(u32 *)(ctx + 88) + *(u32 *)(ctx + 208) * 5368), **(void ***)(ctx + 52));
            **(u32 **)(ctx + 52) = **(u32 **)(ctx + 52) + 4;
        }
        func_020f86a4((void *)(*(u32 *)(ctx + 88) + *(u32 *)(ctx + 208) * 5368), **(void ***)(ctx + 52), 128, payload);
        **(u32 **)(ctx + 52) = **(u32 **)(ctx + 52) + 128;
    } else {
        mi_cpu_copy16(**(void ***)(ctx + 52), payload, 512);
        **(u32 **)(ctx + 52) = **(u32 **)(ctx + 52) + 512;
    }

    tmp = *(u32 *)(ctx + 208);
    tmp++;
    *(u32 *)(ctx + 208) = tmp;
    if (tmp == *(u16 *)(ctx + 30)) {
        *(u32 *)(ctx + 208) = 0;
        *(u32 *)(ctx + 164) = 0;
    }
    *(u32 *)(ctx + 204) = *(u32 *)(ctx + 204) + 1;
    return 1;
}

/* Allocate a MODS archive stream from the tracked movie-transfer effect arena.
 * This is a bare tail-call thunk: it forwards `size` to movie_xfer_alloc_tracked
 * and returns the allocated block unchanged (the C++ operator-new slot).
 * NOTE (same execution): mods_graphics_info_alloc runs the identical tail call
 * to movie_xfer_alloc_tracked; the two differ only in the class being allocated. */
void *mods_archive_stream_alloc(u32 size) {
    M2C_UNK movie_xfer_alloc_tracked();

    return (void *)movie_xfer_alloc_tracked(size);
}

/* Frees a tracked MODS archive stream block (slot 0 of mods_archive_stream_vtable):
 * forwards the stream pointer — the implicit vtable `this` in r0 — to
 * heap_free_tracked, which subtracts the block's size from the movie-transfer
 * allocation byte total and releases it through effect_free. Pairs with
 * mods_archive_stream_alloc (movie_xfer_alloc_tracked).
 * NOTE (same execution): mods_graphics_info_free (main_020F6730.c) forwards its
 * argument to heap_free_tracked with this same tail-call skeleton; the other
 * one-line vtable free slots forward `this` to their own tracked free helper. */
void mods_archive_stream_free(void *stream) {
    void heap_free_tracked(void *block);
    heap_free_tracked(stream);
}

s32 mods_archive_stream_construct(void *stream, void *archive) {
    void *reader;

    /* Wraps an ArchiveReader in a 20-byte MODS archive stream: cache the reader,
     * derive the stream length (reader end - start) and current logical position
     * (reader position - start), and clear the pending-read flag. Returns 1.
     * NOTE (same execution): no byte-identical twin; the reader's start/end/position
     * triple is also read by archive_reader_seek. */
    M2C_FIELD(stream, void **, MODS_ARCHIVE_STREAM_ARCHIVE) = archive;
    M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_LENGTH) = (s32) (M2C_FIELD(archive, s32 *, ARCHIVE_READER_END_OFF) - M2C_FIELD(archive, s32 *, ARCHIVE_READER_START_OFF));
    reader = M2C_FIELD(stream, void **, MODS_ARCHIVE_STREAM_ARCHIVE);
    M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_POS) = (s32) (M2C_FIELD(reader, s32 *, ARCHIVE_READER_POS_OFF) - M2C_FIELD(reader, s32 *, ARCHIVE_READER_START_OFF));
    M2C_FIELD(stream, s8 *, MODS_ARCHIVE_STREAM_PENDING) = 0;
    return 1;
}

s32 mods_archive_stream_seek(void *stream, s32 offset) {
    s32 archive_reader_seek(s32, s32, M2C_UNK);

    /* Seek a MODS archive stream to an absolute logical position: finish any
     * outstanding async read first, then seek the underlying reader from the
     * archive start and publish the new position. Returns 0 if the reader
     * rejects the seek, else 1. No byte-identical twin; the pending-request
     * wait/clear sequence is shared with mods_archive_stream_read_sync and
     * mods_archive_stream_wait_pending. */
    if (M2C_FIELD(stream, u8 *, MODS_ARCHIVE_STREAM_PENDING) == 1) {
        archive_wait_request(M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_ARCHIVE));
        M2C_FIELD(stream, u8 *, MODS_ARCHIVE_STREAM_PENDING) = 0U;
    }
    if (archive_reader_seek(M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_ARCHIVE), offset, ARCHIVE_SEEK_SET) == 0) {
        return 0;
    }
    M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_POS) = offset;
    return 1;
}

s32 mods_archive_stream_read_sync(void *stream, M2C_UNK dst, s32 size) {
    s32 archive_read_sync(s32, M2C_UNK, s32);
    /* Synchronously reads `size` bytes from the MODS archive stream into `dst`: if an
     * async request is outstanding, wait for it and seek back to the stream's current
     * position first, then issue the blocking read and advance the position on success.
     * Returns 1 on success, 0 on a failed request. NOTE (same execution): no
     * byte-identical twin; mods_archive_stream_read_async is the sector-aligned
     * asynchronous sibling and the -1 failure test/position advance are shared with it. */

    if (M2C_FIELD(stream, u8 *, MODS_ARCHIVE_STREAM_PENDING) == 1) {
        archive_wait_request(M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_ARCHIVE));
        archive_reader_seek(M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_ARCHIVE), M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_POS), 0);
        M2C_FIELD(stream, u8 *, MODS_ARCHIVE_STREAM_PENDING) = 0U;
    }
    if (archive_read_sync(M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_ARCHIVE), dst, size) == MODS_ARCHIVE_STREAM_READ_FAIL) {
        return 0;
    }
    M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_POS) = (s32) (M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_POS) + size);
    return 1;
}

s32 mods_archive_stream_read_async(void *stream, M2C_UNK dst, s32 size) {
    s32 archive_read_data_async(s32, M2C_UNK, s32);
    s32 pos;
    s32 sectorBase;
    s32 offsetInSector;
    s32 readSize;

    /* Issues one asynchronous, 512-byte-sector-aligned read from the 20-byte MODS
     * archive stream into `dst`: align the current position down to a sector,
     * seek there, then read enough whole sectors to cover `size` bytes from the
     * in-sector offset.  Advances the logical position by `size`, marks a read
     * pending, and returns the in-sector offset where the data actually begins
     * (0 if the request failed).  NOTE (same execution): no whole-function twin;
     * the -1 failure test and position advance are shared with the synchronous
     * sibling mods_archive_stream_read_sync, which omits the sector alignment. */
    pos = M2C_FIELD(stream, s32 *, 8);
    sectorBase = pos & ~511;
    offsetInSector = pos - sectorBase;
    readSize = size + offsetInSector;
    if (readSize & (-512U >> 23)) {
        readSize = (readSize & ~511) + 512;
    }
    archive_reader_seek(M2C_FIELD(stream, s32 *, 12), sectorBase, 0);
    if (archive_read_data_async(M2C_FIELD(stream, s32 *, 12), dst, readSize) == -1) {
        return 0;
    }
    M2C_FIELD(stream, s32 *, 8) = (s32) (M2C_FIELD(stream, s32 *, 8) + size);
    M2C_FIELD(stream, s8 *, 16) = 1;
    return offsetInSector;
}

void mods_archive_stream_wait_pending(void *stream) {
    M2C_UNK archive_wait_request(s32);

    /* Waits for a MODS archive stream's outstanding async read to finish, then
     * clears the pending flag.  NOTE (same execution): the pending wait/clear
     * sequence is shared with mods_archive_stream_seek and
     * mods_archive_stream_read_sync. */
    if (M2C_FIELD(stream, u8 *, MODS_ARCHIVE_STREAM_PENDING) == 1) {
        archive_wait_request(M2C_FIELD(stream, s32 *, MODS_ARCHIVE_STREAM_ARCHIVE));
    }
    M2C_FIELD(stream, u8 *, MODS_ARCHIVE_STREAM_PENDING) = 0U;
}

/* Vtable slot 6 of mods_archive_stream_vtable: forwards the virtual wait to
 * slot 5, mods_archive_stream_wait_pending, so an outstanding async read finishes.
 * NOTE (same execution): calling this through the vtable has the same effect as
 * calling mods_archive_stream_wait_pending(stream) directly. */
void mods_archive_stream_wait_pending_vtable(void **stream) {
    (M2C_FIELD(*stream, void (**)(void *), 20))(stream);
}

/* Empty placeholder/no-op between the archive-stream vtable wait wrapper and
 * the MODS pixel converter: it does nothing and compiles to a bare return.
 * NOTE (same execution): every empty function is an equivalent no-op. */
void mods_noop(void) {

}

void func_020f7eb0(void *param)
{

}

s32 mods_data_block_size(void) {
    /* Returns the byte size of the MODS animation data block (26012), used as
     * the staging budget for g_mods_data_block_rom. NOTE (same execution): no
     * whole-function twin; this same size is spelled MODS_POOL_ANIM_BLOCK_SIZE
     * in mods_pool_get_data_block and is the budget checked by the movie-xfer
     * setup before staging the block. */
    return MODS_POOL_ANIM_BLOCK_SIZE;
}

void mods_pool_init_anim_stream(s32 cursor, s32 budget) {
    extern M2C_UNK g_mods_data_pool;
    ModsDataPool *pool = (ModsDataPool *)&g_mods_data_pool;

    /* Sets up the animation stream's own slice of the MODS staging pool: publish
     * its RAM staging cursor (+24) and budget (+20, rounded down to a word),
     * and clear its cached block (+8) so the 26012-byte blob is staged again.
     * NOTE (same execution): mods_pool_init_shared_streams runs the same
     * cursor/budget/cache reset on the three shared streams; only the fields differ. */
    pool->animCursor = cursor;
    pool->animRemaining = (s32) (budget & ~3);
    pool->cachedAnim = NULL;
}

void mods_pool_init_shared_streams(s32 cursor, s32 budget) {
    extern M2C_UNK g_mods_data_pool;
    ModsDataPool *pool = (ModsDataPool *)&g_mods_data_pool;

    /* Publishes the shared RAM staging cursor/budget (budget rounded down to a
     * word) and invalidates the index, palette and blank cached blocks so those
     * streams stage their ROM blobs again on next use.  NOTE (same execution):
     * mods_pool_init_anim_stream runs the same cursor/budget/cache reset on the
     * animation-only slice; only the field offsets differ. */
    pool->cursor = cursor;
    pool->remaining = (s32) (budget & ~3);
    pool->cachedPalette = NULL;
    pool->cachedIndex = NULL;
    pool->cachedBlank = NULL;
}

/* Lazily stages the 26012-byte MODS data block into the pool's RAM buffer: when this
 * stream has no cached block and enough staging budget remains, copy the ROM block to
 * the staging cursor, cache it there, advance the cursor and consume the budget; when
 * the budget is exhausted, hand back the ROM block directly.  Returns the cached block.
 * NOTE (same execution): the pool-copy/cache sequence is identical to mods_pool_get_palette_block,
 * mods_pool_get_index_block and mods_pool_get_blank_block; only the block size, field offsets and result field
 * differ (here 26012 bytes at pool +8/+20/+24). */
void *mods_pool_get_data_block(void) {
    void MI_CpuCopyFast();
    extern M2C_UNK g_mods_data_pool;
    extern M2C_UNK g_mods_data_block_rom;

    if (((ModsAnimPool *)&g_mods_data_pool)->cachedBlock == NULL) {
        if (((ModsAnimPool *)&g_mods_data_pool)->remaining >= MODS_POOL_ANIM_BLOCK_SIZE) {
            MI_CpuCopyFast(&g_mods_data_block_rom, ((ModsAnimPool *)&g_mods_data_pool)->cachedBlock = (void *)((ModsAnimPool *)&g_mods_data_pool)->cursor, MODS_POOL_ANIM_BLOCK_SIZE);
            ((ModsAnimPool *)&g_mods_data_pool)->cursor += MODS_POOL_ANIM_BLOCK_SIZE;
            ((ModsAnimPool *)&g_mods_data_pool)->remaining -= MODS_POOL_ANIM_BLOCK_SIZE;
        } else {
            return &g_mods_data_block_rom;
        }
    }
    return ((ModsAnimPool *)&g_mods_data_pool)->cachedBlock;
}

/* Same pool-copy execution pattern as mods_pool_get_index_block and mods_pool_get_blank_block, with a different chunk and result field. */
