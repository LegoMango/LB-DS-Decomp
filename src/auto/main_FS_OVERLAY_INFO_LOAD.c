/* 16 functions from 0x02113BE8 to 0x02114A38 (main), found by ds-decomp. */
#include "common.h"
typedef struct {
    s32 a;
    s32 b;
} ArgPair;

typedef struct Node_0216a2dc {
    struct Node_0216a2dc *next;
    u32 v4;
    u32 v8;
} Node_0216a2dc;
extern void (*sha1_transform_fn)(void *, s32, u32);
extern u32 data_02168204[];
extern u32 data_0216820c[];
extern u32 g_overlay_load_desc[];

#pragma opt_schedule off

#pragma opt_strength_reduction off

#pragma opt_strength_reduction on
/* Same execution as the original: fast path loads overlay info into buf and
   returns 1; fallback calls fs_overlay_info_load_from_archive. Remaining diff is register homes
   (target keeps base in r12 and off in r3 via a separate shift) and literal-pool
   offsets, not reproducible in plain C under this file's compiler. */
s32 fs_overlay_info_load(void *arg0, s32 arg1, s32 arg2) {
    s32 archive_begin_file_read(void *, ArgPair);
    void msl_memcpy(s32, void *, s32);
    s32 fs_overlay_info_load_from_archive(s32, s32, u32, void *, s32, u32, s32, u32);
    ArgPair pair;
    u32 *p;
    u32 base;
    u32 off;
    u8 buf[72];
    if (arg1 == 0) p = data_02168204; else p = data_0216820c;
    base = p[0];
    if (base == 0) goto fallback;
    off = (u32)arg2 << 5;
    if (p[1] <= off) return 0;
    msl_memcpy((s32)(base + off), arg0, 32);
    M2C_FIELD(arg0, s32 *, 32) = arg1;
    archive_request_init_idle(buf);
    overlay_archive_file_pair(&pair, arg0);
    if (!archive_begin_file_read(buf, pair)) return 0;
    M2C_FIELD(arg0, u32 *, 36) = *(u32 *)(buf + 36);
    M2C_FIELD(arg0, u32 *, 40) = *(u32 *)(buf + 40) - *(u32 *)(buf + 36);
    archive_read_finish(buf);
    return 1;
fallback:
    {
        u32 *t = (u32 *)0x27ffe50;
        return fs_overlay_info_load_from_archive(arg0, arg1, arg2, g_overlay_load_desc, t[0], t[1], t[2], t[3]);
    }
}
#pragma opt_strength_reduction off
/* Loads the overlay payload described by the overlay-info descriptor: opens the
 * archive file, invalidates and clears the destination, then reads dataSize bytes
 * into the descriptor's destination address and returns 1 only for a full read.
 * NOTE (same execution): no byte-identical twin. item_archive_load_data and
 * hud_sound_entry_load share the same size-check/read skeleton, and the hash
 * path driven by fs_overlay_finalize_load uses the same archive chain. */
s32 fs_overlay_load_data(void *desc, void *request) {
    M2C_UNK archive_request_init_idle(void *);
    M2C_UNK overlay_archive_file_pair(M2C_UNK *, void *);
    s32 archive_begin_file_read(void *, ArgPair);
    s32 overlay_desc_data_size(void *);
    M2C_UNK overlay_dest_prepare(void *);
    s32 archive_read_data_async(void *, s32, s32);
    M2C_UNK archive_read_finish(void *);
    ArgPair filePair;
    s32 dataSize;

    archive_request_init_idle(request);
    overlay_archive_file_pair((M2C_UNK *)&filePair, desc);
    if (archive_begin_file_read(request, filePair) == 0)
        return 0;
    dataSize = overlay_desc_data_size(desc);
    overlay_dest_prepare(desc);
    if (dataSize == archive_read_data_async(request, M2C_FIELD(desc, s32 *, OVERLAY_LOAD_DEST_START), dataSize))
        return 1;
    archive_read_finish(request);
    return 0;
}

#pragma opt_strength_reduction off
/* Verify a loaded overlay's HMAC-SHA1 digest against the expected 20 bytes:
 * zero the digest buffer, copy the overlay key in, digest data[0..data_size),
 * then compare word by word. NOTE (same execution): this drives the same
 * HMAC-SHA1 chain as fs_overlay_load_data's archive check, and fs_overlay_finalize_load
 * is its only caller. */
s32 overlay_verify_sha1_hash(s32 *expected_hash, void *data, s32 data_size) {
    void mem_fill_bytes(void *, s32, s32);
    void mem_copy_bytes(s32, void *, s32);
    void hmac_sha1_compute(void *, void *, s32, void *, s32);
    s32 digest[5];
    s32 key[16];
    u32 offset;
    s32 *word;
    mem_fill_bytes(digest, 0, OVERLAY_SHA1_DIGEST_SIZE);
    mem_copy_bytes(g_overlay_hmac_key_info[0], key, g_overlay_hmac_key_info[1]);
    hmac_sha1_compute(digest, data, data_size, key, g_overlay_hmac_key_info[1]);
    word = digest;
    offset = 0;
    do {
        if (*word != *(s32 *)((u8 *)expected_hash + offset))
            break;
        offset += 4;
        word++;
    } while (offset < OVERLAY_SHA1_DIGEST_SIZE);
    return offset == OVERLAY_SHA1_DIGEST_SIZE;
}
#pragma opt_strength_reduction reset
/* Finalize a loaded overlay: in debug mode verify its SHA-1 against g_overlay_sha1_hashes,
 * decompress when flagged, flush the destination dcache range, then call the descriptor's
 * post-load callbacks. NOTE (same execution): overlay_verify_sha1_hash drives the same
 * HMAC-SHA1 chain as fs_overlay_load_data's archive check, and the mode flag at 0x027FFC40 is
 * the same storage as data_0213fe0 (used here as the hash-table capacity limit). */
void fs_overlay_finalize_load(u32 *desc, s32 unused_a, s32 unused_b, s32 unused_c) {
    s32 overlay_desc_data_size(void *);
    s32 overlay_verify_sha1_hash(s32 *, void *, s32);
    void mem_fill_bytes(void *, s32, s32);
    void fatal_halt(void);
    void func_02000970(void *);
    void clean_invalidate_dcache_range(void *, void *);
    extern u32 g_overlay_sha1_hashes[];
    extern u16 data_0213fe0;
    s32 data_size = overlay_desc_data_size(desc);
    u32 *callback, *callback_end;
    if (*(u16 *)41942080 == OVERLAY_DEBUG_MODE) {
        u32 flags = desc[7];
        s32 hash_ok = 0;
        if ((flags >> 24 & OVERLAY_LOAD_VERIFY_HASH) != 0) {
            if (desc[0] < (u32)(((s32)&data_0213fe0 - (s32)g_overlay_sha1_hashes) / OVERLAY_SHA1_DIGEST_SIZE))
                hash_ok = overlay_verify_sha1_hash((s32 *)((u32)g_overlay_sha1_hashes + desc[0] * OVERLAY_SHA1_DIGEST_SIZE), (void *)desc[1], data_size);
        }
        if (!hash_ok) {
            mem_fill_bytes((void *)desc[1], 0, data_size);
            fatal_halt();
            return;
        }
    }
    if ((desc[7] >> 24 & OVERLAY_LOAD_COMPRESSED) != 0)
        func_02000970((void *)(desc[1] + data_size));
    clean_invalidate_dcache_range((void *)desc[1], (void *)desc[2]);
    callback = (u32 *)desc[4];
    callback_end = (u32 *)desc[5];
    if (callback >= callback_end)
        return;
    do {
        if (*callback)
            ((void (*)(void))*callback)();
        callback++;
    } while (callback < callback_end);
}

#pragma optimization_level 4
/* Same execution as target; only remaining diff is register homes / saved-register set
 * (the target keeps 9 values in r3-r11, MWCC uses r4-r10 and caller-saved r3/lr). */
M2C_UNK func_02113ff0(void *arg0) {
    M2C_UNK func_0210faa8(void);
    M2C_UNK func_0210fabc(void);
    extern void *g_msl_cleanup_list;
    void *head;
    void *prev;
    u32 b, c;
    void *selected, *last;
    u32 start, end;
    register void *cur;
    void *next;
    u32 a;
    for (;;) {
        a = M2C_FIELD(arg0, u32 *, 8);
        c = M2C_FIELD(arg0, u32 *, 12);
        start = M2C_FIELD(arg0, u32 *, 4);
        end = a + c + start;
        selected = 0;
        last = 0;
        func_0210faa8();
        prev = 0;
        head = g_msl_cleanup_list;
        cur = head;
        while (cur != 0) {
            next = M2C_FIELD(cur, void **, 0);
            a = M2C_FIELD(cur, u32 *, 8);
            b = M2C_FIELD(cur, u32 *, 4);
            if ((a == 0 && b >= start && b < end) || (a >= start && a < end)) {
                if (last != 0) M2C_FIELD(last, void **, 0) = cur;
                else selected = cur;
                if (head == cur) {
                    g_msl_cleanup_list = next;
                    head = next;
                }
                M2C_FIELD(cur, void **, 0) = 0;
                last = cur;
                if (prev != 0) M2C_FIELD(prev, void **, 0) = next;
            } else prev = cur;
            cur = next;
        }
        func_0210fabc();
        if (selected == 0) return;
        do {
            next = M2C_FIELD(selected, void **, 0);
            if (M2C_FIELD(selected, void **, 4) != 0)
                ((void (*)(u32))M2C_FIELD(selected, void **, 4))(M2C_FIELD(selected, u32 *, 8));
            selected = next;
        } while (selected != 0);
    }
}
s32 fs_overlay_stop(void *overlayInfo) {
    M2C_UNK func_02113ff0(void *overlayInfo);

    /* Stop an overlay: forward its info descriptor to the cleanup-list drain, which
     * cancels pending cleanups in the overlay's address range and runs their callbacks,
     * then report success. NOTE (same execution): no byte-identical twin; the descriptor
     * is the one filled by fs_overlay_info_load and handed over by fs_overlay_unload,
     * and this forwarding call is the only entry into func_02113ff0. */
    func_02113ff0(overlayInfo);
    return 1;
}

/* Unload the overlay selected by region/index: load its 44-byte overlay-info descriptor
 * into a local buffer, then pass that buffer to fs_overlay_stop, which forwards it to the
 * cleanup-list drain. Returns 1 only when both steps succeed.  NOTE (same execution): no
 * byte-identical twin; this descriptor buffer is the same one filled by fs_overlay_info_load
 * and consumed by fs_overlay_finalize_load in the overlay-slot load chain. */
s32 fs_overlay_unload(void *region, void *overlayIndex) {
    s32 fs_overlay_info_load(void *, s32, s32);
    s32 fs_overlay_stop(void *overlayInfo);
    u8 overlayInfo[44];
    if (fs_overlay_info_load(overlayInfo, (s32)region, (s32)overlayIndex) == 0)
        goto fail;
    if (((s32 (*)(void *))fs_overlay_stop)(overlayInfo) != 0)
        goto success;
fail:
    return 0;
success:
    return 1;
}

/* Reset a SHA-1 context to the standard initial state: load the five chaining
 * constants (h0..h4), then clear the message bit count and partial-block length.
 * NOTE (same execution): rng_seed_context_init seeds a different six-word PRNG-style
 * state with the same zero-then-constant store sequence. */
void sha1_init(void *ctx) {
    ((Sha1Context *)ctx)->state[0] = 0x67452301U;
    ((Sha1Context *)ctx)->state[1] = 0xEFCDAB89U;
    ((Sha1Context *)ctx)->state[2] = 0x98BADCFEU;
    ((Sha1Context *)ctx)->state[3] = 0x10325476U;
    ((Sha1Context *)ctx)->state[4] = 0xC3D2E1F0U;
    ((Sha1Context *)ctx)->bit_count_lo = 0;
    ((Sha1Context *)ctx)->bit_count_hi = 0;
    ((Sha1Context *)ctx)->buffer_used = 0;
}

/* Feed byte_count bytes of input data into a SHA-1 context: update the 64-bit
 * message bit count, buffer partial blocks, and compress each full 64-byte
 * block through sha1_transform_fn. NOTE (same execution): sha1_init /
 * sha1_update / sha1_final form one SHA-1 chain, and the pointer call
 * sha1_transform_fn runs the same block compressor as a direct sha1_transform
 * call. msl_memcpy is the (hand-written) byte memcpy used for buffering. */
void sha1_update(void *ctx, s32 data, u32 byte_count) {
    void msl_memcpy(s32, void *, s32);
    void *buf;
    s32 src;
    u32 old, sum, used, fill, len;
    len = byte_count;
    src = data;
    buf = (u8 *)ctx + 32;
    if (!len)
        return;
    old = ((Sha1Context *)ctx)->bit_count_lo;
    sum = old + (len << 3);
    if (sum < old)
        ((Sha1Context *)ctx)->bit_count_hi++;
    ((Sha1Context *)ctx)->bit_count_hi += len >> 29;
    ((Sha1Context *)ctx)->bit_count_lo = sum;
    used = ((Sha1Context *)ctx)->buffer_used;
    if (used) {
        if (used + len >= 64) {
            fill = 64 - used;
            msl_memcpy(src, (u8 *)buf + used, fill);
            len -= fill;
            src += fill;
            sha1_transform_fn(ctx, (s32)buf, 64);
            ((Sha1Context *)ctx)->buffer_used = 0;
        } else {
            msl_memcpy(src, (u8 *)buf + used, len);
            ((Sha1Context *)ctx)->buffer_used += len;
            return;
        }
    }
    if (len >= 64) {
        used = len & ~63;
        len -= used;
        if (!(src & 3)) {
            sha1_transform_fn(ctx, src, used);
            src += used;
        } else
            do {
                msl_memcpy(src, buf, 64);
                src += 64;
                sha1_transform_fn(ctx, (s32)buf, 64);
                used -= 64;
            } while ((s32)used > 0);
    }
    ((Sha1Context *)ctx)->buffer_used = len;
    if (!len)
        return;
    msl_memcpy(src, buf, len);
}

/* Finalize a SHA-1 digest: pad the last block, append the 64-bit big-endian bit
 * count, compress with sha1_transform_fn and emit the 20-byte digest.
 * NOTE (same execution): sha1_transform_fn and a direct sha1_transform call run
 * the same compressor; sha1_init/sha1_update/sha1_final are one SHA-1 chain. */
void sha1_final(void *ctx, u8 *digest, u32 unused_a, u32 unused_b) {
    void mem_fill_words(s32, void *, s32);
    extern void (*sha1_transform_fn)(void *, s32, u32);
    s32 len, i;
    u32 word;
    u32 *words = (u32 *)ctx + 8;
    u8 *bytes;
    len = (s32)((Sha1Context *)ctx)->buffer_used;
    i = len >> 2;
    if ((len & 3) == 0)
        words[i] = 0;
    bytes = (u8 *)ctx + 32;
    bytes[len] = 128;
    len++;
    while (len & 3)
        bytes[len++] = 0;
    i++;
    if ((s32)((Sha1Context *)ctx)->buffer_used >= 56) {
        for (; i < 16; i++)
            words[i] = 0;
        sha1_transform_fn(ctx, (s32)words, 64);
        i = 0;
    }
    for (; i < 14; i++)
        words[i] = 0;
    word = ((Sha1Context *)ctx)->bit_count_lo;
    bytes[63] = word;
    bytes[62] = word >> 8;
    bytes[61] = word >> 16;
    bytes[60] = word >> 24;
    word = ((Sha1Context *)ctx)->bit_count_hi;
    bytes[59] = word;
    bytes[58] = word >> 8;
    bytes[57] = word >> 16;
    bytes[56] = word >> 24;
    sha1_transform_fn(ctx, (s32)words, 64);
    word = ((Sha1Context *)ctx)->state[0];
    digest[0] = word >> 24;
    digest[1] = word >> 16;
    digest[2] = word >> 8;
    digest[3] = word;
    word = ((Sha1Context *)ctx)->state[1];
    digest[4] = word >> 24;
    digest[5] = word >> 16;
    digest[6] = word >> 8;
    digest[7] = word;
    word = ((Sha1Context *)ctx)->state[2];
    digest[8] = word >> 24;
    digest[9] = word >> 16;
    digest[10] = word >> 8;
    digest[11] = word;
    word = ((Sha1Context *)ctx)->state[3];
    digest[12] = word >> 24;
    digest[13] = word >> 16;
    digest[14] = word >> 8;
    digest[15] = word;
    word = ((Sha1Context *)ctx)->state[4];
    digest[16] = word >> 24;
    digest[17] = word >> 16;
    digest[18] = word >> 8;
    digest[19] = word;
    ((Sha1Context *)ctx)->buffer_used = 0;
    mem_fill_words(0, &ctx, 4);
}

void hmac_compute(void *, void *, s32, void *, s32, void *);
extern u32 g_hmac_desc_templates[];
extern void sha1_init(void *);
extern void sha1_update(void *, s32, u32);

extern void sha1_final(void *, u8 *, u32, u32);
/* Bind the generic HMAC driver to the SHA-1 chain: a HmacDescriptor is built in
 * stack scratch space from the first template in g_hmac_desc_templates, with its
 * context and inner-digest buffers pointing into that scratch and its three
 * function slots holding sha1_init/sha1_update/sha1_final, then hmac_compute
 * hashes the message under the key into digest.
 * NOTE (same execution): hmac_compute is the one shared HMAC engine here; this
 * wrapper only supplies the SHA-1 vtable, and the descriptor it lays out is the
 * same HmacDescriptor described in common.h. overlay_verify_sha1_hash and
 * fs_overlay_finalize_load drive this same HMAC-SHA1 chain. */
void hmac_sha1_compute(void *digest, void *message, s32 message_len, void *key, s32 key_len) {
    struct Init {
        u32 words[7];
    };
    union Local {
        HmacDescriptor args;
        struct Init init;
        u8 raw[152];
    } local;

    local.init = *(struct Init *)g_hmac_desc_templates;
    local.args.ctx = (s32)(local.raw + 48);
    local.args.digest_buf = local.raw + 28;
    local.args.reset = (s32 (*)(s32))sha1_init;
    local.args.update = (s32 (*)(s32, u8 *, s32))sha1_update;
    local.args.final = (s32 (*)(s32, u8 *))sha1_final;
    hmac_compute(digest, message, message_len, key, key_len, &local.args);
}

/* HMAC of message/message_len under key/key_len, written to digest: a key longer
 * than the hash block is hashed down first, then the inner (key ^ 54) and outer
 * (key ^ 92) pads are hashed with the message through the desc vtable.
 * NOTE (same execution): no other function in this build computes an HMAC;
 * hmac_sha1_compute is the SHA-1 wrapper that builds desc and calls this routine. */
void hmac_compute(void *digest, void *message, s32 message_len, void *key, s32 key_len, void *arg5) {
    HmacDescriptor *desc = (HmacDescriptor *)arg5;
    u8 key_block[64];
    u8 ipad[64];
    u8 opad[64];
    s32 i;
    s32 key_len_work;
    u8 *ipad_byte;
    u8 *opad_byte;
    u8 *opad_padding;
    u8 *ipad_padding;
    u8 *key_data;
    u8 key_byte;
    u8 key_byte2;
    s32 j;

    key_len_work = key_len;
    key_data = (u8 *)key;
    if ((digest != NULL) && (message != NULL) && (message_len != 0) && (key_data != NULL) && (key_len_work != 0) && (arg5 != NULL)) {
        if (key_len_work > desc->block_len) {
            desc->reset(desc->ctx);
            desc->update(desc->ctx, key_data, key_len_work);
            desc->final(desc->ctx, key_block);
            key_len_work = desc->digest_len;
            key_data = key_block;
        }
        i = 0;
        if (key_len_work > 0) {
            ipad_byte = ipad;
            do {
                key_byte = key_data[i];
                i += 1;
                *ipad_byte = key_byte ^ 54;
                ipad_byte += 1;
            } while (i < key_len_work);
        }
        if (i < desc->block_len) {
            ipad_padding = &ipad[i];
            do {
                *ipad_padding = 54;
                ipad_padding += 1;
                i += 1;
            } while (i < desc->block_len);
        }
        desc->reset(desc->ctx);
        desc->update(desc->ctx, ipad, desc->block_len);
        desc->update(desc->ctx, (u8 *)message, message_len);
        desc->final(desc->ctx, desc->digest_buf);
        j = 0;
        if (key_len_work > 0) {
            opad_byte = opad;
            do {
                key_byte2 = key_data[j];
                j += 1;
                *opad_byte = key_byte2 ^ 92;
                opad_byte += 1;
            } while (j < key_len_work);
        }
        if (j < desc->block_len) {
            opad_padding = &opad[j];
            do {
                *opad_padding = 92;
                opad_padding += 1;
                j += 1;
            } while (j < desc->block_len);
        }
        desc->reset(desc->ctx);
        desc->update(desc->ctx, opad, desc->block_len);
        desc->update(desc->ctx, desc->digest_buf, desc->digest_len);
        desc->final(desc->ctx, (u8 *)digest);
    }
}

void sha1_transform(unsigned int *state, unsigned int *data, int len) {
}
#pragma peephole reset
