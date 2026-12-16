/* 22 functions from 0x021008FC to 0x021018F8 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_02150000;
extern u32 data_02150004[2];
extern u32 data_02150030[16];
extern u32 g_gfx_state[2];
extern u32 data_0215f08c[8];
extern u32 g_gfx_mat33[9];
struct Stack021008fc {
    u32 v3;
    u32 w;
    u32 v2;
    u32 v;
    u32 proj[16];
    u32 mat[11];
    u32 *matrix;
};
struct Packed16 {
    s16 lo;
    s16 hi;
};
#pragma peephole on
/* Builds one step of an alternate render node's GX display list: after the initial matrix
 * setup it runs the callback-selected modes (1: scale, 2: item matrix, 3: projection/matrix
 * flush), appends the queued commands, then advances the node's step counter.
 * NOTE (same execution): the callback gating, resource lookup and halfword packing are the
 * same sequence as GfxNode_BuildStep (main_021005B8.c); only the enqueued GX command ids
 * and payloads differ. */
void GfxNode_BuildStepAlt(void *self, M2C_UNK a1, M2C_UNK a2, M2C_UNK a3) {
 void gx_projection_matrix_readout(s32,s32); void gx_cmd_enqueue(s32,M2C_UNK,s32); void gx_cmd_flush(void);
 s32 gx_matrix_read_44(void *);
 M2C_UNK func_020fdf7c(void);
 u8 *geom, *res, *entry, *item; u8 *node=(u8 *)self;
 struct Stack021008fc s;
 u32 mode, skip, flags;
 s32 scaleX, scaleY;
 if ((*(u32 *)(node+8)&GFX_NODE_SUPPRESS_DRAW) == 0 && (*(u32 *)(node+8)&GFX_NODE_ENABLED) != 0) {
 gx_projection_matrix_readout((s32)(void *)s.mat,0);
 s.v=30; gx_cmd_enqueue(19,(M2C_UNK)&s.v,1);
 geom=*(u8 **)(node+GFX_NODE_GEOM_OFF);
 if ((*(u32 *)(geom+GFX_GEOM_CTRL_BYTE)&0xc0000000)!=0xc0000000) {
  *(u32 *)(geom+GFX_GEOM_CTRL_BYTE)&=~0xc0000000;
  *(u32 *)(*(u8 **)(node+GFX_NODE_GEOM_OFF)+GFX_GEOM_CTRL_BYTE)|=0xc0000000;
  *(&data_02150000+1)=*(u32 *)(*(u8 **)(node+GFX_NODE_GEOM_OFF)+GFX_GEOM_CTRL_BYTE);
  gx_cmd_enqueue(data_02150000,(M2C_UNK)data_02150004,1);
 }
 mode=*(void **)(node+GFX_NODE_ALT_CALLBACK_OFF)?node[GFX_NODE_ALT_MODE_OFF]:0;
 if(mode==1) { *(u32 *)(node+8)&=~GFX_NODE_CALLBACK_DONE; (*(void (**)(void *))(node+GFX_NODE_ALT_CALLBACK_OFF))(self); mode=*(void **)(node+GFX_NODE_ALT_CALLBACK_OFF)?node[GFX_NODE_ALT_MODE_OFF]:0; skip=*(u32 *)(node+8)&GFX_NODE_CALLBACK_DONE; } else skip=0;
 if(!skip) {
  geom=*(u8 **)(node+GFX_NODE_GEOM_OFF); scaleX=*(u16 *)(geom+GFX_GEOM_X_OFF); scaleY=*(u16 *)(geom+GFX_GEOM_Y_OFF);
  *(u32 *)((u8 *)&data_02150000+48)=scaleX<<15; *(u32 *)((u8 *)&data_02150000+68)=-scaleY<<15; *(u32 *)((u8 *)&data_02150000+96)=scaleX<<15; *(u32 *)((u8 *)&data_02150000+100)=scaleY<<15;
  gx_cmd_enqueue(22,(M2C_UNK)data_02150030,16);
 }
 if(mode==2) { *(u32 *)(node+8)&=~GFX_NODE_CALLBACK_DONE; (*(void (**)(void *))(node+GFX_NODE_ALT_CALLBACK_OFF))(self); mode=*(void **)(node+GFX_NODE_ALT_CALLBACK_OFF)?node[GFX_NODE_ALT_MODE_OFF]:0; skip=*(u32 *)(node+8)&GFX_NODE_CALLBACK_DONE; } else skip=0;
 if(!skip) {
  { u32 index=(*(u8 **)node)[1];
  res=*(u8 **)(node+GFX_NODE_RES_OFF);
   if(res) {
    u8 *base=res+4;
    if(base && index<res[GFX_RES_COUNT_OFF]) { u32 off=*(u16 *)(res+GFX_RES_INDEX_OFF); u32 count=*(u16 *)(base+off); entry=base+off+4+count*index; }
    else entry=0;
    if(entry) { item=res+*(u32 *)entry; goto have_item; }
   }
   item=0;
   have_item: ;
  }
  flags=*(u16 *)(item+GFX_ITEM_FLAGS_OFF);
  if(flags&8192) { entry=item+GFX_ITEM_MATRIX_OFF; if(!(flags&2))entry+=8; if(!(flags&4))entry+=4; if(!(flags&8))entry+=8; gx_cmd_enqueue(24,(M2C_UNK)entry,16); }
 }
 if(mode==3) { *(u32 *)(node+8)&=~GFX_NODE_CALLBACK_DONE; (*(void (**)(void *))(node+GFX_NODE_ALT_CALLBACK_OFF))(self); skip=*(u32 *)(node+8)&GFX_NODE_CALLBACK_DONE; } else skip=0;
 if(!skip) {
  flags=*(u32 *)((u8 *)g_gfx_state+TRANSFORM_FLAGS_OFF);
  if(flags&1) { gx_cmd_enqueue(28,(M2C_UNK)data_0215f08c,3); gx_cmd_enqueue(26,(M2C_UNK)g_gfx_mat33,9); gx_cmd_enqueue(25,(M2C_UNK)s.mat,12); }
  else if(flags&2) gx_cmd_enqueue(25,(M2C_UNK)s.mat,12);
  else { gx_cmd_enqueue(25,func_020fdf7c(),12); gx_cmd_enqueue(25,(M2C_UNK)s.mat,12); }
  gx_cmd_flush(); *(volatile u32 *)0x4000440=0; *(volatile u32 *)0x4000444=0; *(volatile u32 *)0x4000454=0;
  while(gx_matrix_read_44((M2C_UNK *)s.proj)!=0) {}
  *(volatile u32 *)0x4000448=1; *(volatile u32 *)0x4000440=3;
  gx_cmd_enqueue(22,(M2C_UNK)s.proj,16);
  { s32 projHi=(s32)s.proj[13]>>4; s32 projLo=(s32)s.proj[12]>>4; s32 hi=(s32)(u16)(s16)(projHi>>8); s32 lo=(s32)(u16)(s16)(projLo>>8); s.v2=lo|((u32)hi<<16); }
  gx_cmd_enqueue(34,(M2C_UNK)&s.v2,1);
 }
 s.w=2; gx_cmd_enqueue(16,(M2C_UNK)&s.w,1); s.v3=30; gx_cmd_enqueue(20,(M2C_UNK)&s.v3,1);
 }
 *(u8 **)node+=3;
}
/* Flush the software GX command queue: wait for any in-flight upload, then send
 * the queued command words to the geometry FIFO and reset the queue count.
 * NOTE (same execution): the direct-send tail is the one gx_cmd_enqueue's
 * overflow path uses for a single command; gx_cmd_wait_idle spins on the same
 * busy flag. */
void gx_cmd_flush(void) {
    M2C_UNK gx_cmd_wait_idle();
    M2C_UNK mi_cpu_send32(void *, s32, s32);
    extern M2C_UNK gGxCmdQueue;
    s32 wordCount;

    if (((GxCmdQueue *)&gGxCmdQueue)->busy != 0) {
        gx_cmd_wait_idle();
    }
    if (((GxCmdQueue *)&gGxCmdQueue)->buffer != NULL) {
        wordCount = *((GxCmdQueue *)&gGxCmdQueue)->buffer;
        if (wordCount != 0) {
            mi_cpu_send32((void *)((s8 *)((GxCmdQueue *)&gGxCmdQueue)->buffer + GX_CMD_QUEUE_HDR), GX_FIFO_ADDR, wordCount * 4);
            *((GxCmdQueue *)&gGxCmdQueue)->buffer = 0;
        }
    }
}

/* Spins until the software GX command queue's busy flag clears (no DMA upload or flush
 * still in flight), then returns the queue pointer.
 * NOTE (same execution): gx_cmd_flush and gx_cmd_enqueue test the same busy flag and
 * call this helper to wait it out before touching the queue. */
M2C_UNK gx_cmd_wait_idle(void) {
    extern M2C_UNK gGxCmdQueue;
    GxCmdQueue *queue;

    queue = (GxCmdQueue *)&gGxCmdQueue;
    while (queue->busy != 0) {
    }
    return (M2C_UNK)queue;
}

/* Completion callback passed to gx_cmd_dma_upload_once / gx_cmd_dma_upload_start:
 * zeroes the GX command upload busy flag it is handed (&g_gx_cmd_upload_busy_flag)
 * once the DMA payload upload finishes. NOTE (same execution): no byte-identical
 * twin of this flag-clearing callback is known in this build. */
void gx_cmd_upload_clear_busy_flag(s32 *busyFlag) {
    *busyFlag = 0;
}

/* Upload a GX command payload: small payloads, or any payload when hardware DMA is
 * disabled, are appended to the software command queue as one command word plus data;
 * larger ones flush the queue and start a DMA to the geometry FIFO, taking the one-shot
 * path when GxCmdQueue.dmaMode is set. The completion callback clears the upload busy flag.
 * NOTE (same execution): no whole-function twin. The enqueue tail is shared with
 * gx_cmd_enqueue, and both DMA submitters share the g_gx_cmd_dma_ctrl setup, so those
 * pieces are byte-identical but this function itself is not. */
void gx_cmd_upload_payload(s32 *payload, u32 byteSize) {
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gGxCmdQueue;
    extern M2C_UNK g_gx_cmd_upload_busy_flag;
    void gx_cmd_enqueue(s32, M2C_UNK, s32);
    void gx_cmd_flush(void);
    void gx_cmd_dma_upload_start(s32, void *, u32, void (*)(s32 *), void *);
    void gx_cmd_dma_upload_once(s32, void *, u32, void (*)(s32 *), void *);

    if (byteSize < GX_CMD_DMA_MIN_BYTES || gfx_upload_dma_channel == -1) {
        gx_cmd_enqueue(*payload, (M2C_UNK)(payload + 1), (byteSize >> 2) - 1);
        return;
    }
    gx_cmd_flush();
    ((GxCmdQueue *)&gGxCmdQueue)->busy = 1;
    if (((GxCmdQueue *)&gGxCmdQueue)->dmaMode != 0) {
        gx_cmd_dma_upload_once(gfx_upload_dma_channel, payload, byteSize, gx_cmd_upload_clear_busy_flag, &g_gx_cmd_upload_busy_flag);
        return;
    }
    gx_cmd_dma_upload_start(gfx_upload_dma_channel, payload, byteSize, gx_cmd_upload_clear_busy_flag, &g_gx_cmd_upload_busy_flag);
}

/* Append a GX command (header word plus payload words) to the software command
 * queue while it fits; otherwise flush the queue and send the command straight
 * to the geometry engine FIFO.  NOTE (same execution): the direct-send tail is
 * the one gx_cmd_flush uses for the whole queue, and MI_CpuCopyFast is the
 * NitroSDK burst copy helper; no whole-function twin is known. */
void gx_cmd_enqueue(s32 command, M2C_UNK payload, s32 payloadWords) {
    M2C_UNK mi_cpu_send32(void *, s32, s32);
    M2C_UNK MI_CpuCopyFast(M2C_UNK, void *, s32);
    extern M2C_UNK gGxCmdQueue;
    s32 temp_r2;
    if (((GxCmdQueue *)&gGxCmdQueue)->buffer != NULL) {
        if (((GxCmdQueue *)&gGxCmdQueue)->busy != 0) {
            temp_r2 = *((GxCmdQueue *)&gGxCmdQueue)->buffer;
            if ((u32)(temp_r2 + 1 + payloadWords) <= GX_CMD_QUEUE_WORDS) {
                *((GxCmdQueue *)&gGxCmdQueue)->buffer = temp_r2 + 1;
                *(s32 *)((u8 *)((GxCmdQueue *)&gGxCmdQueue)->buffer + GX_CMD_QUEUE_HDR + temp_r2 * 4) = command;
                if (payloadWords == 0)
                    return;
                MI_CpuCopyFast(payload, (void *)((u8 *)((GxCmdQueue *)&gGxCmdQueue)->buffer + GX_CMD_QUEUE_HDR + (*((GxCmdQueue *)&gGxCmdQueue)->buffer * 4)),
                               payloadWords * 4);
                *((GxCmdQueue *)&gGxCmdQueue)->buffer += payloadWords;
                return;
            }
        }
        if (*((GxCmdQueue *)&gGxCmdQueue)->buffer != 0)
            gx_cmd_flush();
        else if (((GxCmdQueue *)&gGxCmdQueue)->busy != 0)
            gx_cmd_wait_idle();
    } else if (((GxCmdQueue *)&gGxCmdQueue)->busy != 0)
        gx_cmd_wait_idle();
    *(s32 *)GX_FIFO_ADDR = command;
    mi_cpu_send32(payload, GX_FIFO_ADDR, payloadWords * 4);
}

/* Reads the current projection matrix out of the GX into one or both 12-word
 * output buffers: out44 goes through a 4x4 scratch matrix, out43 comes straight
 * from the GX's 4x3 read port. The FIFO write ports are programmed for the
 * readout first and restored afterwards.
 * NOTE (same execution): no whole-function twin. The 1088/1096/1108 FIFO
 * port sequence is also used by gx_engine_reset and the effect drawers. */
void gx_projection_matrix_readout(s32 out44, s32 out43) {
    u8 matrix44[64];

    gx_cmd_flush();
    M2C_FIELD((void *)GX_FIFO_440, s32 *, 0) = 0;
    M2C_FIELD((void *)GX_FIFO_440, s32 *, 4) = 0;
    M2C_FIELD((void *)GX_FIFO_440, s32 *, 20) = 0;
    if (out44 != 0) {
        while (gx_matrix_read_44((M2C_UNK *)matrix44) != 0) {
        }
        func_02109e54((M2C_UNK *)matrix44, out44);
    }
    if (out43 != 0) {
        while (gx_matrix_read_43(out43) != 0) {
        }
    }
    M2C_FIELD((void *)GX_FIFO_448, s32 *, 0) = 1;
    M2C_FIELD((void *)GX_FIFO_448, s32 *, -8) = 2;
}

s32 func_02100f50(void *arg0) {
    extern s32 (*g_resource_heap_b_alloc)(void *, s32, s32);
    extern s32 (*g_resource_heap_alloc)(void *, s32, s32);
    extern void (*g_resource_release_a)(void *);
    extern void (*g_resource_release_b)(void *);
    void *resource_blob_payload(void *);
    void *resource_blob_object(void *);
    void *resource_vram_region_a_size_bytes(void *);
    void *resource_get_region_b_upload_bytes(void *);
    void *resource_vram_region_c_size_bytes(void *);
    void resource_set_vram_destinations(void *, void *, void *);
    void resource_set_vram_destination_c(void *, void *);
    void resource_upload_vram_regions(void *, s32);
    void resource_upload_vram_region_c(void *, s32);
    void blob_list_apply_keyed_changes(void *, void *);
    void *sp0, *r4, *r11, *r9, *r8, *val;
    s32 r5, r6, r7;
    switch (*(u32 *)arg0) {
    case 809782594:
    case 811095106:
        r5 = 1;
        r6 = 1;
        r7 = 1;
        r4 = resource_blob_object(arg0);
        if (r4) {
            r8 = resource_get_region_b_upload_bytes(r4);
            r9 = resource_vram_region_a_size_bytes(r4);
            sp0 = resource_vram_region_c_size_bytes(r4);
            if (r9) {
                r11 = (void *)g_resource_heap_b_alloc(r9, 0, 0);
                if (!r11)
                    r5 = 0;
            } else
                r11 = 0;
            if (r8) {
                r8 = (void *)g_resource_heap_b_alloc(r8, 1, 0);
                if (!r8)
                    r6 = 0;
            } else
                r8 = 0;
            if (sp0) {
                r9 = (void *)g_resource_heap_alloc(sp0, *(u16 *)((u8 *)r4 + 32) & 32768, 0);
                if (!r9)
                    r7 = 0;
            } else
                r9 = 0;
            if (!r5 || !r6 || !r7) {
                if (r7)
                    g_resource_release_a(r9);
                if (r6)
                    g_resource_release_b(r8);
                if (r5)
                    g_resource_release_b(r11);
                return 0;
            }
            resource_set_vram_destinations(r4, r11, r8);
            resource_set_vram_destination_c(r4, r9);
            resource_upload_vram_regions(r4, 1);
            resource_upload_vram_region_c(r4, 1);
        }
        if (*(u32 *)arg0 == 809782594) {
            val = resource_blob_payload(arg0);
            if (r4)
                blob_list_apply_keyed_changes(val, r4);
        }
        return 1;
    case 809583426:
    case 809585986:
    case 809587778:
    case 809588290:
    case 810570818:
        return 1;
    default:
        return 0;
    }
}

/* Releases the runtime resources owned by a tagged script/effect blob: ignores the
 * tag-only blobs, and for 0DMB/0XTB detaches the named handles and sub-items and
 * hands each non-null one back to the installed release callbacks.
 * NOTE (same execution): find_similar found no whole-function twin. func_02100f50
 * uses the same tag set to acquire rather than release, so its execution differs. */
void resource_blob_release(void *blob) {
    void *resource_blob_payload(void *);
    void *resource_blob_object(void *);
    void blob_list_clear_keyed_changes(void *);
    void *resource_detach_vram_upload_region_c(void *);
    void resource_detach_vram_uploads(void *, void **, void **);
    extern void (*g_resource_release_a)(void *);
    extern void (*g_resource_release_b)(void *);
    void *handleA;
    void *handleB;
    void *payload;
    void *object;
    void *resource;
    switch (*(u32 *)blob) {
    case RES_TAG_0ACB:
    case RES_TAG_0AMB:
    case RES_TAG_0ATB:
    case RES_TAG_0AVB:
    case RES_TAG_0PTB:
        break;
    case RES_TAG_0DMB:
        payload = resource_blob_payload(blob);
        if (resource_blob_object(blob) != 0)
            blob_list_clear_keyed_changes(payload);
    case RES_TAG_0XTB:
        object = resource_blob_object(blob);
        if (object == 0)
            return;
        resource = resource_detach_vram_upload_region_c(object);
        resource_detach_vram_uploads(object, &handleA, &handleB);
        if (resource != 0)
            g_resource_release_a(resource);
        if (handleB != 0)
            g_resource_release_b(handleB);
        if (handleA != 0)
            g_resource_release_b(handleA);
        break;
    }
}

/* Allocate the backing block for a resource-backed message sprite: turn the resource's tag
 * byte and payload into a byte size with resource_sprite_alloc_size, then request that many
 * bytes through the effect allocator's vtable slot-0 alloc.
 * NOTE (same execution): no whole-function twin. The guarded lock/allocate/unlock skeleton
 * around this call in effect_alloc_resource_sprite is shared with effect_alloc,
 * effect_arena_alloc and effect_arena_largest_free_size; the size computation is shared with
 * the 'M'/'J'/'V' sprite paths. */
void effect_vtable_alloc_resource(M2C_UNK allocator, M2C_UNK tag, M2C_UNK resource) {
    M2C_UNK allocator_vtable_alloc(M2C_UNK, s32);
    s32 resource_sprite_alloc_size(M2C_UNK, M2C_UNK);
    allocator_vtable_alloc(allocator, resource_sprite_alloc_size(tag, resource));
}

/* Effect-allocator free entry point: tail-calls allocator_vtable_free with the
 * incoming arguments untouched, so it has the same execution as that vtable slot-1
 * free method. NOTE (same execution): catalog_get_by_gfx_id and catalog_object_by_id
 * use the byte-identical ldr r12 / bx r12 tail-call shape (to get_catalog_object);
 * only the relocated target differs. */
void effect_allocator_free_thunk(void) {
    M2C_UNK allocator_vtable_free();
    allocator_vtable_free();
}
