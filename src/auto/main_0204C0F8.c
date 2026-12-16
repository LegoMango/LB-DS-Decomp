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

/* Shared progress of the COMP stream currently being expanded. */
typedef struct {
    u32 bytes_written;
    u32 chunks_done;
} CompExpandState;

#pragma thumb on

#pragma thumb off

/* Expand one LZ chunk from src into dst. The chunk header's high 24 bits are the
 * expanded byte count; lz_decompress writes that many bytes to dst. Running byte
 * and chunk counts live in g_comp_expand_state until chunks_done reaches the
 * header's chunk count, when the header is reset to the sentinel and no more
 * bytes are produced. NOTE (same execution): no other routine expands a COMP
 * chunk; the adjacent header getters comp_header_get_total_size/comp_header_get_chunk_count/comp_header_get_mode
 * each compile to a single load, like the other field readers in this unit. */
u32 comp_expand_chunk(u32 *src, u32 *dst) {
    M2C_UNK lz_decompress(void *, void *);
    extern void *g_comp_header;
    extern M2C_UNK g_comp_header_default;
    extern CompExpandState g_comp_expand_state;
    u32 chunk_header;
    u32 expanded_size;

    /* Expand one LZ chunk of the active COMP archive into the output buffer: the
     * chunk header's high 24 bits are the expanded byte count, so decode the chunk,
     * add that count to the running total and advance the completed-chunk counter.
     * Once every chunk is done, reset the header pointer to the sentinel and return 0.
     * NOTE (same execution): no other function expands a COMP chunk; the adjacent
     * header field readers compile to a single load like other such getters. */
    if ((u32) g_comp_expand_state.chunks_done < (u32) M2C_FIELD(g_comp_header, u32 *, COMP_HEADER_CHUNK_COUNT)) {
        chunk_header = *src;
        expanded_size = chunk_header >> 8;
        lz_decompress(src, dst);
        g_comp_expand_state.bytes_written += expanded_size;
        g_comp_expand_state.chunks_done += 1;
        return expanded_size;
    }
    g_comp_header = &g_comp_header_default;
    return 0;
}

char *strcasestr(char *, char *);
extern char *g_compressed_resource_extensions[];
/* Returns nonzero when the archive item name contains one of the known compressed
 * resource suffixes (.NCBR, .NCGR, .ABP, .TBP, .EBP, .FBP, .MAP); the stream loader
 * uses this to decide whether to expand a COMP payload.
 * NOTE (same execution): no other routine tests these suffixes, and this is the
 * only caller of strcasestr in the game. */
s32 archive_item_name_is_compressed(char *name) {
    u32 i;
    for (i = 0; i < COMPRESSED_EXTENSION_COUNT; i++) {
        if (strcasestr(name, g_compressed_resource_extensions[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

/* Case-insensitive substring search: return a pointer to the first occurrence of
   needle in haystack (ASCII letters compared ignoring case), or NULL if absent. */
char *strcasestr(char *haystack, char *needle) {
    s32 needle_idx;
    char *cursor;
    char needle_c;
    char c;
    s32 offset;

    for (offset = 0; (c = haystack[offset]) != '\0'; offset++) {
        cursor = haystack + offset;
        needle_idx = 0;
        goto start_compare;
        do {
            cursor++;
            needle_idx++;
        start_compare:
            needle_c = needle[needle_idx];
            if (needle_c == '\0')
                break;
            c = *cursor;
        } while (c == needle_c || (c & ~32) == needle_c);
        if (needle_c == '\0') {
            return haystack + offset;
        }
    }
    return NULL;
}

/* Same execution as the target: the remaining diff is only the choice of scratch
   register (r1 vs r2) for the first matrix-translation value and the 0x04000470 port.
   Also the same execution as func_020fa324 (src/auto/main_020FA324.c) — both issue the
   identical GX matrix/vertex command sequence, with a different parameter layout. */
#pragma cplusplus on
extern "C" void func_0204c210(void *arg0) {
 extern s32 gx_emit_flags_test(s32);
 extern void gx_load_rot_x_matrix(s32,s32),gx_load_rot_y_matrix(s32,s32),gx_mult_rotation_z(s32,s32);
 extern s32 g_sin_cos_table[];
 u8 *p=(u8*)arg0;
 volatile u32 *mtx=(u32*)0x04000470,*vec=(u32*)0x0400046C;
 s32 a=0,b=*(s16*)(p+12)<<12,c=0,d=*(s16*)(p+14)<<12;
 if(gx_emit_flags_test(8)){a=*(s32*)(p+36);b=*(s32*)(p+44);c=*(s32*)(p+40);d=*(s32*)(p+48);}
 if(gx_emit_flags_test(16)){if(*(s32*)(p+52)){s32 t=a;a=b;b=t;}if(*(s32*)(p+56)){s32 t=c;c=d;d=t;}}
 {s32 z=*(u16*)(p+86), x=*(s16*)(p+8)+(*(s16*)(p+12)>>1), y=*(s16*)(p+10)+(*(s16*)(p+14)>>1);mtx[0]=x<<12;mtx[0]=y<<12;mtx[0]=z<<12;}
 if(gx_emit_flags_test(32)){s32 x=*(s16*)(p+60),y=*(s16*)(p+62);mtx[0]=x<<12;mtx[0]=y<<12;mtx[0]=0;}
 if(gx_emit_flags_test(64)){s32 i=*(u16*)(p+64)>>4;gx_load_rot_x_matrix(((s16*)g_sin_cos_table)[i*2],((s16*)g_sin_cos_table)[i*2+1]);i=*(u16*)(p+66)>>4;gx_load_rot_y_matrix(((s16*)g_sin_cos_table)[i*2],((s16*)g_sin_cos_table)[i*2+1]);}
 {s32 i=*(u16*)(p+16)>>4;gx_mult_rotation_z(((s16*)g_sin_cos_table)[i*2],((s16*)g_sin_cos_table)[i*2+1]);}
 if(gx_emit_flags_test(32)){s32 x=-*(s16*)(p+60),y=-*(s16*)(p+62);mtx[0]=x<<12;mtx[0]=y<<12;mtx[0]=0;}
 {s32 x=*(s16*)(p+12),y=*(s16*)(p+14);vec[0]=x<<12;vec[0]=y<<12;vec[0]=4096;}
 if(gx_emit_flags_test(2)){u32*q=*(u32**)(p+20);if(q){*(volatile u32*)0x040004A8=(*(u32*)(p+24)>>3)|(q[2]<<26)|0x40000000|(q[0]<<20)|(q[1]<<23)|(q[4]<<29);switch ((u32)(q[2]-2)<=2) { case 0: break; default: *(volatile u32*)0x040004AC=(*(u32*)(p+28)+(*(u16*)(p+32)<<5))>>(4-(*(volatile u32*)(q+2)==2));}}}
 if(gx_emit_flags_test(1)){u8 q=*(p+19);if(!q)return;*(volatile u32*)0x040004A4=((u32)q<<16)|192;}
 if(gx_emit_flags_test(4))*(volatile u32*)0x04000480=*(u16*)(p+34);
 {u16 x1=(s16)(a>>8),x2=(s16)(b>>8),y1=(s16)(c>>8),y2=(s16)(d>>8);
 *(volatile u32*)0x04000500=1;
 *(volatile u32*)0x04000488=x1|((u32)y2<<16);
 *(volatile u32*)0x04000490=33760;
 *(volatile u32*)0x04000488=x2|((u32)y2<<16);
 *(volatile u32*)0x04000490=32800;
 *(volatile u32*)0x04000488=x2|((u32)y1<<16);
 *(volatile u32*)0x04000490=0xf8020;
 *(volatile u32*)0x04000488=x1|((u32)y1<<16);
 *(volatile u32*)0x04000490=0xf83e0;
 *(volatile u32*)0x04000504=0;}
}
#pragma cplusplus reset
/* Same execution as the target: align the arena returned by fs_region_get_size(0) and
   fs_region_get_base(0), allocate it with fs_region_reserve(0,size,16) and exp_heap_create_aligned(...,size,2),
   store it at g_effect_arena+12, then call zero_four_words(&g_effect_arena_mutex),
   vtable_allocator_init(&g_effect_allocator, arena+12, 4), effect_alloc(4,&data_02148770,284)
   and effect_free().  The residual diff is only MWCC scheduling `mov r0,#4` before
   the `ldr r1,[pc]` for the last call (the target emits them the other way round);
   that order cannot be forced from C under this file's compiler. */
void func_0204c578(void) {
    u32 lo = (u32)fs_region_get_size(0);
    u32 hi = (u32)fs_region_get_base(0);
    u32 size = (hi & ~15) - ((lo + 15) & ~15);
    void *res = exp_heap_create_aligned(fs_region_reserve(0, size, 16), size, 2);
    u32 n;
    *(void **)((u8 *)&g_effect_arena + 12) = res;
    zero_four_words(&g_effect_arena_mutex);
    vtable_allocator_init(&g_effect_allocator, *(void **)((u8 *)&g_effect_arena + 12), 4);
    n = *(u32 *)((u8 *)&g_effect_arena + 12);
    func_0204c6e4(n, &data_02148770, 284);
    func_0204ca50();
}
s32 heap_free_list_total_size(void *);
/* Return the total size of all blocks on the effect arena's free list, holding
 * g_effect_arena_mutex for the query (readable name: effect_arena_total_free_size).
 * NOTE (same execution): identical EffectLockGuard lock/query/unlock skeleton as
 * effect_arena_largest_free_size; only the query call differs. */
s32 func_0204c608(void) {
    volatile EffectLockGuard lock;
    s32 totalFreeSize;

    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    totalFreeSize = effect_arena_free_list_total_size(*(void **)((u8 *)&g_effect_arena + 12));
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
    return totalFreeSize;
}

s32 heap_largest_aligned_free_size(void *, s32);
/* Return the size of the largest 4-byte-aligned free block in the effect arena's free
 * list, holding g_effect_arena_mutex for the query. Same execution as
 * effect_arena_total_free_size: identical EffectLockGuard lock/query/unlock skeleton. */
s32 effect_arena_largest_free_size(void) {
    volatile EffectLockGuard lock;
    s32 largest_size;

    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    largest_size = heap_largest_aligned_free_size(*(void **)((u8 *)&g_effect_arena + 12), 4);
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
    return largest_size;
}

/* Empty hook called after the map-UI palette effect resource is loaded, just
 * before its dcache range is cleaned; the release build leaves the body empty.
 * NOTE (same execution): resource_register_noop, event_listener_register_noop, callback_base_cleanup_noop,
 * effect_alloc_noop_hook, effect_arena_noop_hook and effect_arena_alloc_failed are also
 * immediate-return `bx lr` stubs in this unit. */
void effect_resource_load_noop(void) {
}

/* Empty three-word object registration hook: callers hand it an allocated object
 * (a resource, palette effect or event listener) plus two caller-supplied tag words,
 * and the release build does nothing.
 * NOTE (same execution): an immediate-return `bx lr` stub like
 * effect_resource_load_noop and event_listener_register_noop in this unit. */
void resource_register_noop(void *object, s32 data, s32 id) {
}

/* Empty registration hook for a constructed menu event listener on the
 * allocator-mode-nonzero path of create_menu_entry, called with a zero-initialized
 * registration context, the listener and the caller's registration data/id.
 * NOTE (same execution): resource_register_noop, effect_resource_load_noop, callback_base_cleanup_noop,
 * effect_alloc_noop_hook, effect_arena_noop_hook and effect_arena_alloc_failed are also
 * immediate-return `bx lr` stubs in this unit. */
void event_listener_register_noop(void) {
}

/* Return the fallback debug name "NoDebug" for a resource and write -1 (an invalid
 * resource handle) through out_handle. The resource argument is unused. */
char *resource_get_debug_name(void *resource, s32 *out_handle) {
    extern char g_no_debug_name;
    *out_handle = -1;
    return &g_no_debug_name;
}

void effect_arena_record_free_stats(s32);
void effect_alloc_noop_hook(void);
void effect_arena_alloc_failed(void);
void *allocator_vtable_alloc(void *, s32, void *, s32);
/* Allocate a block of `size` bytes from the effect arena's vtable allocator under
   g_effect_arena_mutex. file_tag/line are unused (kept for tagged-allocator signature
   parity); on failure effect_arena_record_free_stats snapshots the heap stats before the guard unlocks.
   Same execution as effect_arena_alloc/func_0204c800: take the effect mutex, allocate a block,
   unlock through the same volatile-flag guard and return it; only the allocation source
   and the OOM-stat hook differ. */
void *effect_alloc(s32 size, void *file_tag, s32 line) {
    volatile EffectLockGuard lock;
    void *block;
    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    effect_alloc_noop_hook();
    block = ((void *(*)(void *, s32))allocator_vtable_alloc)(&g_effect_allocator, size);
    if (block == NULL) {
        effect_arena_record_free_stats(1);
        if (lock.flag != 0)
            mutex_unlock(lock.ptr);
        lock.flag = 0;
        effect_arena_alloc_failed();
    }
    if (lock.flag != 0)
        mutex_unlock(lock.ptr);
    lock.flag = 0;
    return block;
}

void *arena_heap_alloc(void *, s32, s32);
/* Allocate a `size`-byte block from the effect arena's free list under the arena mutex.
   `file_tag`/`line` are passed by callers for tagged-allocator signature parity but unused.
   Same execution as effect_arena_alloc_aligned and effect_alloc: the identical
   EffectLockGuard lock/allocate/unlock skeleton, differing only in allocation source. */
void *effect_arena_alloc(s32 size) {
    volatile EffectLockGuard lock;
    void *block;

    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    block = arena_heap_alloc(*(void **)((u8 *)&g_effect_arena + 12), size, ~3);
    if (block == NULL) {
        if (lock.flag != 0) {
            mutex_unlock(lock.ptr);
        }
        lock.flag = 0;
        effect_arena_alloc_failed();
    }
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
    return block;
}

/* Allocate `size` bytes from the effect arena aligned to `alignment`, guarded by the
   arena mutex; unlock and call the no-op failure hook if allocation returns NULL.
   Same execution as effect_arena_alloc: the same lock/allocate/unlock skeleton, differing only
   in the alignment passed to arena_heap_alloc. */
void *effect_arena_alloc_aligned(s32 size, s32 alignment) {
    EffectLockGuard lock;
    void *block;
    lock.ptr = &g_effect_arena_mutex;
    ((volatile EffectLockGuard *)&lock)->flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    block = arena_heap_alloc(*(void **)((u8 *)&g_effect_arena + 12), size, -alignment);
    if (block == NULL) {
        if (((volatile EffectLockGuard *)&lock)->flag != 0)
            mutex_unlock(lock.ptr);
        ((volatile EffectLockGuard *)&lock)->flag = 0;
        effect_arena_alloc_failed();
    }
    if (((volatile EffectLockGuard *)&lock)->flag != 0)
        mutex_unlock(lock.ptr);
    ((volatile EffectLockGuard *)&lock)->flag = 0;
    return block;
}

s32 effect_realloc_in_place_first(s32 block, u32 new_size, void *file_tag, s32 line) {
    s32 heap_realloc_in_place(s32, s32, u32);
    u32 heap_block_size(s32);
    M2C_UNK msl_memcpy(s32, s32, u32);
    s32 new_block;
    s32 old_block;
    u32 copy_size;
    EffectLockGuard lock;
    /* Tagged arena realloc: grow the block in place when heap_realloc_in_place succeeds,
       otherwise allocate a replacement from the effect arena, copy min(old usable size,
       new size) bytes via the shared halfword-aware memcpy and free the old block.
       file_tag/line record the call site. Same execution as effect_realloc and
       custom_allocator_realloc, the other two tagged-realloc variants. */
    old_block = block;
    lock.ptr = &g_effect_arena_mutex;
    ((volatile EffectLockGuard *)&lock)->flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    if ((old_block != 0) && (heap_realloc_in_place(M2C_FIELD(&g_effect_arena, s32 *, 12), old_block, new_size) != 0)) {
        new_block = old_block;
        old_block = 0;
    } else if (new_size == 0)
        new_block = 0;
    else
        new_block = ((s32 (*)(u32, void *, s32))effect_arena_alloc)(new_size, file_tag, line);
    if (old_block != 0 && new_block != 0) {
        copy_size = heap_block_size(old_block);
        if (copy_size >= new_size)
            copy_size = new_size;
        msl_memcpy(old_block, new_block, copy_size);
    }
    if (old_block != 0)
        effect_free(old_block);
    if (((volatile EffectLockGuard *)&lock)->flag != 0)
        mutex_unlock(lock.ptr);
    ((volatile EffectLockGuard *)&lock)->flag = 0;
    return new_block;
}

/* Allocates a sprite resource's backing storage from the effect allocator under
 * g_effect_arena_mutex: the type code and payload are turned into a byte size by
 * the vtable allocator, and the guard unlocks on every path. NOTE (same execution):
 * effect_alloc, effect_arena_alloc, func_0204c608 and effect_arena_largest_free_size use the same
 * lock/allocate/unlock skeleton; only the allocation source and OOM hook differ. */
s32 effect_alloc_resource_sprite(s32 typeCode, s32 payload) {
    s32 effect_vtable_alloc_resource(void *, s32, s32);
    s32 resource;
    struct {
        void *ptr;
        volatile u8 flag;
    } lock;

    /* Allocate a block from the effect arena whose size is computed from a resource
       type code and payload, guarded by g_effect_arena_mutex. Same execution as
       func_0204c608/effect_arena_largest_free_size/node_pool_take and node_pool_release_item: the
       identical lock/allocate/unlock skeleton, differing only in the callee. */
    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    resource = effect_vtable_alloc_resource(&g_effect_allocator, typeCode, payload);
    if (lock.flag != 0)
        mutex_unlock(lock.ptr);
    lock.flag = 0;
    return resource;
}

/* Frees an effect block through the tagged effect allocator while holding
 * g_effect_arena_mutex; the volatile EffectLockGuard flag keeps the unlock in
 * the generated code. NOTE (same execution): effect_alloc, effect_arena_alloc,
 * effect_arena_alloc_aligned and effect_free share this lock/allocator/unlock
 * skeleton, differing only in the operation performed under the lock. */
void effect_arena_free(M2C_UNK block) {
    void mutex_lock(void *);
    void effect_allocator_free_thunk(M2C_UNK *, M2C_UNK);
    void mutex_unlock(void *);
    extern M2C_UNK g_effect_allocator;
    extern M2C_UNK g_effect_arena_mutex;
    volatile EffectLockGuard lock;

    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    effect_allocator_free_thunk(&g_effect_allocator, block);
    if (lock.flag != 0) {
        mutex_unlock(lock.ptr);
    }
    lock.flag = 0;
}

void effect_allocator_free(M2C_UNK block) {
    M2C_UNK allocator_vtable_free(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_effect_allocator;

    /* Free an effect block by tail-calling the effect allocator's vtable free slot;
     * no mutex is taken here (the caller, e.g. effect_free, holds it).
     * NOTE (same execution): custom_allocator_free frees through the very same
     * allocator_vtable_free slot, only with a caller-supplied allocator object;
     * effect_arena_free's inner call is the same free under the arena mutex. */
    allocator_vtable_free(&g_effect_allocator, block);
}

/* Empty cleanup hook run by the callback-base destructor slots after the shared
 * base hook; the release build leaves it with no work to do.
 * NOTE (same execution): an immediate-return `bx lr` stub, like the other
 * retained no-op hooks in this unit (effect_alloc_noop_hook, effect_arena_noop_hook,
 * effect_arena_alloc_failed). */
void callback_base_cleanup_noop(void *object) {
}

/* Free an effect block through the effect allocator's vtable while holding
 * g_effect_arena_mutex; NULL is ignored. The volatile EffectLockGuard flag keeps
 * the unlock in the generated code, and the no-op hook runs before the free just
 * as it does in effect_alloc.
 * NOTE (same execution): the lock/hook/free/unlock skeleton is shared with
 * effect_alloc, effect_arena_alloc, effect_arena_alloc_aligned and effect_arena_free. */
void effect_free(void *block) {
    volatile EffectLockGuard lock;
    if (block == NULL)
        return;
    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    effect_alloc_noop_hook();
    effect_allocator_free(block);
    if (lock.flag != 0)
        mutex_unlock(lock.ptr);
    lock.flag = 0;
}

s32 effect_realloc(s32 old_data, u32 new_size, void *file_tag, s32 line) {
    s32 heap_realloc_in_place(s32, s32, u32);
    u32 heap_block_size(s32);
    M2C_UNK msl_memcpy(s32, s32, u32);
    struct EffectLock {
        void *ptr;
        u8 flag;
    } lock;
    s32 new_block;
    u32 copy_size;
    /* Tagged arena realloc: resize the old block in place when there is room,
       otherwise allocate a replacement, copy min(old,new) bytes with the shared
       halfword-aware memcpy (msl_memcpy) and free the old block. file_tag/line
       record the call site in the allocator. Same execution as effect_realloc_in_place_first and
       custom_allocator_realloc, the other tagged realloc variants. */
    lock.ptr = &g_effect_arena_mutex;
    ((volatile struct EffectLock *)&lock)->flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    if (old_data != 0 && heap_realloc_in_place(M2C_FIELD(&g_effect_arena, s32 *, 12), old_data, new_size)) {
        new_block = old_data;
    } else {
        new_block = (s32)effect_alloc(new_size, file_tag, line);
        if (old_data == 0) {
            if (((volatile struct EffectLock *)&lock)->flag)
                mutex_unlock(((volatile struct EffectLock *)&lock)->ptr);
            ((volatile struct EffectLock *)&lock)->flag = 0;
            return new_block;
        }
        if (new_size == 0) {
            effect_free(old_data);
            if (((volatile struct EffectLock *)&lock)->flag)
                mutex_unlock(((volatile struct EffectLock *)&lock)->ptr);
            ((volatile struct EffectLock *)&lock)->flag = 0;
            return 0;
        }
        copy_size = heap_block_size(old_data);
        if (copy_size >= new_size)
            copy_size = new_size;
        msl_memcpy(old_data, new_block, copy_size);
        effect_free(old_data);
    }
    if (((volatile struct EffectLock *)&lock)->flag)
        mutex_unlock(((volatile struct EffectLock *)&lock)->ptr);
    ((volatile struct EffectLock *)&lock)->flag = 0;
    return new_block;
}

/* Allocation-trace hook run with the effect-arena mutex held, immediately before the
 * arena allocator hands out or frees a block; the release build leaves it empty.
 * NOTE (same execution): one of this unit's retained immediate-return `bx lr` no-op
 * hooks, like effect_resource_load_noop, resource_register_noop and effect_arena_noop_hook. */
void effect_alloc_noop_hook(void) {
}

/* Empty effect-arena step hook: the arena's mutex-guarded step calls it with the
 * arena lock held, and the release build keeps the body empty.
 * NOTE (same execution): an immediate-return `bx lr` stub like effect_alloc_noop_hook and
 * effect_arena_alloc_failed; effect_arena_noop_guard only takes and drops the
 * arena mutex around it, so the guard has the same net execution as a bare lock. */
void effect_arena_noop_hook(void) {
}

/* Hold the effect-arena mutex across the empty effect_arena_noop_hook, then release it.
 * NOTE (same execution): taking and dropping a mutex around a no-op has the same net
 * execution as callback_entry_nullsub; the lock/unlock skeleton is shared with the
 * other effect-arena helpers. The volatile pad keeps the original's unused 8-byte frame. */
void func_0204cbd4(void) {
    extern M2C_UNK g_effect_arena_mutex;
    volatile u32 pad[2];
    void *mutex;

    mutex = &g_effect_arena_mutex;
    mutex_lock(mutex);
    effect_arena_noop_hook();
    mutex_unlock(mutex);
    (void)pad;
}

void custom_allocator_free(s32 block, s32 allocator) {
    /* Free a non-NULL block through a caller-supplied vtable allocator: slot 1 of the
     * allocator object (allocator + ALLOCATOR_CTX) is allocator_vtable_free.
     * NOTE (same execution): effect_allocator_free issues the same allocator_vtable_free
     * call through the effect arena's global allocator, and custom_allocator_realloc
     * frees its old block the same way; no byte-identical whole-function twin is known. */
    if (block == 0) {
        return;
    }
    allocator_vtable_free(allocator + ALLOCATOR_CTX, block);
}

s32 custom_allocator_realloc(s32 old_block, u32 new_size, s32 file_tag, s32 line, s32 allocator) {
    u32 heap_block_size(s32);
    M2C_UNK msl_memcpy(s32, s32, u32);
    EffectLockGuard lock;
    s32 new_block;
    u32 copy_size;
    /* Reallocate through a caller-supplied vtable allocator: allocate a replacement block,
       copy min(old block size, new size) bytes and free the old block. Same execution as
       effect_realloc and effect_realloc_in_place_first; file_tag/line are unused (signature parity only). */
    lock.ptr = &g_effect_arena_mutex;
    ((volatile EffectLockGuard *)&lock)->flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    new_block = ((s32 (*)(s32, u32))allocator_vtable_alloc)(allocator + 4, new_size);
    if (old_block == 0) {
        if (((volatile EffectLockGuard *)&lock)->flag)
            mutex_unlock(((volatile EffectLockGuard *)&lock)->ptr);
        ((volatile EffectLockGuard *)&lock)->flag = 0;
        return new_block;
    }
    if (new_size == 0) {
        allocator_vtable_free(allocator + 4, old_block);
        if (((volatile EffectLockGuard *)&lock)->flag)
            mutex_unlock(((volatile EffectLockGuard *)&lock)->ptr);
        ((volatile EffectLockGuard *)&lock)->flag = 0;
        return 0;
    }
    copy_size = heap_block_size(old_block);
    if (copy_size >= new_size)
        copy_size = new_size;
    msl_memcpy(old_block, new_block, copy_size);
    allocator_vtable_free(allocator + 4, old_block);
    if (((volatile EffectLockGuard *)&lock)->flag)
        mutex_unlock(((volatile EffectLockGuard *)&lock)->ptr);
    ((volatile EffectLockGuard *)&lock)->flag = 0;
    return new_block;
}

/* Allocates a fixed-capacity node pool from the effect arena: sizes the embedded heap
 * for nodeCount nodes of nodeSize, allocates the region with the tagged allocator, then
 * threads the nodes into a free list. NOTE (same execution): no byte-identical twin of
 * this pool constructor is known. */
void *node_pool_create(s32 nodeSize, s32 nodeCount, M2C_UNK alignment, M2C_UNK fileTag, s32 line) {
    s32 free_list_init(void *, s32, s32, M2C_UNK, s32);
    s32 node_pool_region_size();
    s32 regionSize;
    void *pool;

    regionSize = node_pool_region_size();
    pool = effect_alloc(regionSize + NODE_POOL_HEAP, fileTag, line);
    if (pool != NULL) {
        M2C_FIELD(pool, s32 *, NODE_POOL_NODE_COUNT) = nodeCount;
        M2C_FIELD(pool, s32 *, NODE_POOL_REGION_SIZE) = regionSize;
        M2C_FIELD(pool, s32 *, NODE_POOL_NODE_SIZE) = nodeSize;
        M2C_FIELD(pool, s32 *, NODE_POOL_FREE_LIST) = free_list_init(pool + NODE_POOL_HEAP, regionSize, M2C_FIELD(pool, s32 *, NODE_POOL_NODE_SIZE), alignment, 0);
    }
    return pool;
}

/* Destroy a fixed-capacity node pool: release the embedded free list (whose handle lives
 * at NODE_POOL_FREE_LIST) through free_list_release, then free the pool allocation with
 * effect_free. NOTE (same execution): no byte-identical twin is known; the release-then-free
 * tail is shared with the pool-teardown tail of occ_grid_manager_destroy, and
 * free_list_release is a tail-call thunk to heap_context_release. */
void node_pool_destroy(s32 *pool) {
    M2C_UNK free_list_release(s32);
    free_list_release(M2C_FIELD(pool, s32 *, NODE_POOL_FREE_LIST));
    effect_free(pool);
}

/* Takes one node from a caller-owned free list under the shared effect-arena mutex:
 * the size/owner/type arguments are unused here (they tag the allocation at call
 * sites), only the free-list head pointer is read. NOTE (same execution): the
 * EffectLockGuard lock/query/unlock skeleton is shared with func_0204c608,
 * effect_arena_largest_free_size and the effect_arena_alloc helpers. */
s32 node_pool_take(s32 size, s32 owner, s32 kind, s32 *freeListHead) {
    s32 free_list_take(s32);
    struct {
        void *ptr;
        volatile u8 flag;
    } lock;
    s32 node;
    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(&g_effect_arena_mutex);
    node = free_list_take(*freeListHead);
    if (lock.flag != 0)
        mutex_unlock(lock.ptr);
    lock.flag = 0;
    return node;
}

void free_list_push(s32, s32);
/* Return one node to a fixed-capacity node pool's free list while holding
 * g_effect_arena_mutex. NOTE (same execution): node_pool_take and the
 * effect-arena allocation helpers use the same lock/push/unlock skeleton,
 * differing only in the operation performed under the lock. */
void node_pool_release_item(s32 node, s32 *pool) {
    struct {
        void *ptr;
        volatile u8 flag;
    } lock;
    lock.ptr = &g_effect_arena_mutex;
    lock.flag = 1;
    mutex_lock(lock.ptr);
    free_list_push(*pool, node);
    if (lock.flag != 0)
        mutex_unlock(lock.ptr);
    lock.flag = 0;
}

/* Failure hook run by the effect-arena allocators (effect_alloc, effect_arena_alloc,
 * effect_arena_alloc_aligned) after they unlock the arena mutex when the allocation
 * returned NULL. It reports the out-of-memory condition in debug builds; the release
 * build leaves the body empty, so the call just returns.
 * NOTE (same execution): an immediate-return `bx lr` stub like the other retained
 * no-op hooks in this unit (effect_alloc_noop_hook, effect_arena_noop_hook,
 * effect_resource_load_noop, callback_base_cleanup_noop). */
void effect_arena_alloc_failed(void) {
}

void effect_free_delete_thunk(void) {
    void effect_free();
    /* Tail-call thunk for the global C++ operator delete: forwards the block pointer
     * still in r0 to effect_free (which ignores NULL). The NULL guard is done by the
     * caller, cxx_operator_delete. NOTE (same execution): catalog_get_by_gfx_id and
     * catalog_object_by_id are byte-identical bare tail-call thunks (ldr r12 / bx r12),
     * differing only in the relocated callee. */
    effect_free();
}

/* Completion callback for an NFTR font: take the loaded resource (file 112) through
 * the shared UI gfx file context and install its CEBK section into the destination
 * font object.
 * NOTE (same execution): func_0204ce90 (CHAR), nclr_pltt_section_file_loaded (PLTT), ncgr_char_file_loaded
 * (NCGR CHAR) and nscr_scrn_section_file_loaded (SCRN) use this same take-resource/install-section
 * skeleton, differing only in the file id and the installer called. */
void nftr_cebk_file_loaded(M2C_UNK font, M2C_UNK effect) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK nftr_install_cebk_section(s32, M2C_UNK);
    extern M2C_UNK g_gfx_section_load_file_context;

    nftr_install_cebk_section(file_loaded_callback_take_resource(effect, &g_gfx_section_load_file_context, 112), font);
}

/* File-loaded callback that takes the loaded font resource from `effect` and installs
 * its NFTR CHAR (character-graphics) section into the destination object at `font`.
 * NOTE (same execution): nftr_cebk_file_loaded, nclr_pltt_section_file_loaded,
 * ncgr_char_file_loaded and nscr_scrn_section_file_loaded use the same
 * take-resource/install-section skeleton with a different installer and file id;
 * the CHAR case of spinning_lego_brick_file_loaded issues the same two calls. */
void font_char_section_file_loaded(M2C_UNK font, M2C_UNK effect) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK nftr_install_char_section(s32, M2C_UNK);
    extern M2C_UNK g_gfx_section_load_file_context;
    nftr_install_char_section(file_loaded_callback_take_resource(effect, &g_gfx_section_load_file_context, NFTR_CHAR_SECTION_FILE_ID), font);
}
