/* 24 functions from 0x020F765C to 0x020F8620 (main), found by ds-decomp. */
#include "common.h"

typedef struct Data0215cfa8 { s32 *unk_0; s32 *unk_4; s32 unk_8; s32 unk_c; s32 unk_10; s32 unk_14; s32 unk_18; s32 unk_1c; s32 *unk_20; } Data0215cfa8;

struct VtblF765C {
    void *m[2];
    s32 (*m2)(void *, s32);
    void (*m3)(void *, s32, s32);
    u32 (*m4)(void *, u32, u32);
    void (*m5)(void *);
};

struct ObjF765C {
    struct VtblF765C *vtbl;
};

typedef struct {
    struct ObjF765C *obj;
    u32 pad4[2];
    u32 max_count;
    u8 pad10[14];
    u16 scale;
    u32 pad20[5];
    void *field_34;
    u32 pad38[9];
    u32 *field_5c;
    u32 *field_60;
    u32 pad64[3];
    u32 field_70[2];
    u32 field_78[2];
    u32 field_80[2];
    u32 field_88[2];
    s32 field_90;
    u32 pad94;
    u32 count;
    u32 pad9c[4];
    u32 field_ac[6];
    u32 field_c4;
    u32 field_c8;
} StateF765C;

/* Same pool-copy execution pattern as mods_pool_get_index_block and mods_pool_get_blank_block, with a different chunk and result field. */

/* Lazily stage the 8448-byte MODS palette table into the shared RAM pool:
 * with no cached block and enough staging budget left, copy the ROM table to
 * the staging cursor, cache that address, advance the cursor and consume the
 * budget; otherwise hand back the ROM table directly.
 * NOTE (same execution): the pool-copy/cache pattern is shared with
 * mods_pool_get_data_block, mods_pool_get_index_block and
 * mods_pool_get_blank_block; only the blob size, pool field and result field
 * differ. */
void *mods_pool_get_palette_block(void) {
    void MI_CpuCopyFast();
    extern s32 g_mods_palette_rom;
    extern Data0215cfa8 g_mods_data_pool;
    s32 *block;

    if (g_mods_data_pool.unk_4 == NULL) {
        if ((u32)g_mods_data_pool.unk_c >= MODS_POOL_PALETTE_BLOCK_SIZE) {
            block = g_mods_data_pool.unk_10;
            g_mods_data_pool.unk_4 = block;
            MI_CpuCopyFast(&g_mods_palette_rom, block, MODS_POOL_PALETTE_BLOCK_SIZE);
            g_mods_data_pool.unk_10 += MODS_POOL_PALETTE_BLOCK_SIZE;
            g_mods_data_pool.unk_c -= MODS_POOL_PALETTE_BLOCK_SIZE;
        } else {
            return &g_mods_palette_rom;
        }
    }
    return g_mods_data_pool.unk_4;
}

/* Lazily stages the 768-byte MODS index/lookup table from ROM into the pool's RAM
 * staging buffer.  With no cached block (pool +0, ModsIndexPool.cachedBlock) and enough
 * of the shared budget (pool +12, .remaining) left, copy the ROM table to the shared
 * staging cursor (pool +16, .cursor), cache that address, advance the cursor and
 * consume the budget; when the budget is exhausted, return the ROM table directly.
 * NOTE (same execution): this is the same pool-copy/cache sequence as
 * mods_pool_get_data_block, mods_pool_get_palette_block and mods_pool_get_blank_block;
 * only the blob size, field offsets and result field differ. */
void *mods_pool_get_index_block(void) {
    void MI_CpuCopyFast();
    extern s32 g_mods_index_rom;
    extern Data0215cfa8 g_mods_data_pool;
    void *block;

    if (g_mods_data_pool.unk_0 == NULL) {
        if ((u32)g_mods_data_pool.unk_c >= MODS_POOL_INDEX_BLOCK_SIZE) {
            block = (void *)g_mods_data_pool.unk_10;
            g_mods_data_pool.unk_0 = block;
            MI_CpuCopyFast(&g_mods_index_rom, block, MODS_POOL_INDEX_BLOCK_SIZE);
            g_mods_data_pool.unk_10 += MODS_POOL_INDEX_BLOCK_SIZE;
            g_mods_data_pool.unk_c -= MODS_POOL_INDEX_BLOCK_SIZE;
        } else {
            return &g_mods_index_rom;
        }
    }
    return g_mods_data_pool.unk_0;
}

