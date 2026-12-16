/* 39 functions from 0x0204DEA4 to 0x0204EE94 (main), found by ds-decomp. */
/* Display-list command handlers: vertex-list and background-layer uploads. */
#include "common.h"

void *s_list_pop_front();
M2C_UNK effect_free();

void display_object_manager_cleanup_pass(void *mgr) {
    void display_object_release_resource(void *);
    void display_object_remove_and_destroy(void *, void *);
    void *manager = mgr;
    void *obj = *(void **)((char *)manager + DISPLAY_OBJECT_LIST_MAIN + DISPLAY_OBJECT_NEXT);
    void *next;

    /* Service pass for the display-object manager: walk both intrusive lists and,
     * for each queued object whose upload-status word has fallen to zero, release
     * its attached resource and unlink/destroy it; then run one pass of the twelve
     * deferred gfx functors. NOTE (same execution): display_object_manager_clear
     * walks the same two lists but destroys every object via vtable slot 3 with no
     * status check, and gfx_drain_deferred_functors calls the same twelve functors
     * in a retry loop; neither is a byte-identical twin of this routine. */
    if (obj != NULL) {
        do {
            next = *(void **)((char *)obj + DISPLAY_OBJECT_NEXT);
            if (*(void **)((char *)obj + DISPLAY_OBJECT_UPLOAD_STATE) == NULL) {
                display_object_release_resource(obj);
                display_object_remove_and_destroy(manager, obj);
            }
            obj = next;
        } while (next != NULL);
    }

    next = *(void **)((char *)manager + DISPLAY_OBJECT_LIST_SECOND + DISPLAY_OBJECT_NEXT);
    if (next != NULL) {
        do {
            obj = *(void **)((char *)next + DISPLAY_OBJECT_NEXT);
            if (*(void **)((char *)next + DISPLAY_OBJECT_UPLOAD_STATE) == NULL) {
                display_object_release_resource(next);
                display_object_remove_and_destroy(manager, next);
            }
            next = obj;
        } while (obj != NULL);
    }

    font_fill_data_functor_drain();
    deferred_functor_queue_02_drain();
    font_clear_flagu8_deferred_functor_drain();
    ui_effect_deferred_functor_drain();
    movie_xfer_deferred_functor_drain();
    text_record_deferred_functor_drain();
    display_object_size52_functor_drain();
    palette_cycle_deferred_functor_drain();
    display_object_size60_functor_drain();
    delete_data_when_uploaded_queue_drain();
    func_0204e044();
    embedded_deferred_functor_queue_02_drain();
}

void func_0204e988(void *mgr) {
    void display_object_remove_and_destroy(void *, void *);
    void *manager = mgr;
    void *obj = *(void **)((char *)manager + DISPLAY_OBJECT_LIST_MAIN + DISPLAY_OBJECT_NEXT);
    void *next;

    /* Clears the display-object manager (alias display_object_manager_clear): walks both
     * intrusive queued-object lists and, for every object, destroys its attached resource
     * through vtable slot 3 before unlinking/destroying the object itself, then sets the
     * manager's dirty flag at +50. NOTE (same execution):
     * display_object_manager_cleanup_pass walks the same two lists but checks the upload
     * status and releases via vtable slot 2, while gfx_drain_deferred_functors runs the
     * twelve deferred functors separately. */
    if (obj != NULL) {
        do {
            void *res = *(void **)((char *)obj + DISPLAY_OBJECT_RESOURCE);
            next = *(void **)((char *)obj + DISPLAY_OBJECT_NEXT);
            if (res != NULL) {
                ((void (*)(void *))(*(void ***)res)[DISPLAY_RESOURCE_VT_DESTROY])(res);
            }
            display_object_remove_and_destroy(manager, obj);
            obj = next;
        } while (next != NULL);
    }

    next = *(void **)((char *)manager + DISPLAY_OBJECT_LIST_SECOND + DISPLAY_OBJECT_NEXT);
    if (next != NULL) {
        do {
            void *res = *(void **)((char *)next + DISPLAY_OBJECT_RESOURCE);
            obj = *(void **)((char *)next + DISPLAY_OBJECT_NEXT);
            if (res != NULL) {
                ((void (*)(void *))(*(void ***)res)[DISPLAY_RESOURCE_VT_DESTROY])(res);
            }
            display_object_remove_and_destroy(manager, next);
            next = obj;
        } while (obj != NULL);
    }

    *(u8 *)((char *)manager + DISPLAY_OBJECT_DIRTY) = 1;
}

/* Runs the deferred display-list functor queues to completion: each helper pops
 * and executes one queued functor from its own list, returning nonzero when it
 * did work. All twelve are retried until a whole pass finds every queue empty,
 * so functors queued during the pass also run before returning. The twelve calls
 * share only two helper bodies (gfx_drain_deferred_functor_direct and gfx_drain_deferred_functor_embedded) on different
 * list headers. */
void gfx_drain_deferred_functors(void) {
    s32 font_fill_data_functor_drain(void);
    s32 deferred_functor_queue_02_drain(void);
    s32 font_clear_flagu8_deferred_functor_drain(void);
    s32 ui_effect_deferred_functor_drain(void);
    s32 movie_xfer_deferred_functor_drain(void);
    s32 text_record_deferred_functor_drain(void);
    s32 display_object_size52_functor_drain(void);
    s32 palette_cycle_deferred_functor_drain(void);
    s32 display_object_size60_functor_drain(void);
    s32 delete_data_when_uploaded_queue_drain(void);
    s32 func_0204e044(void);
    s32 embedded_deferred_functor_queue_02_drain(void);
    s32 didWork;

    do {
        didWork = font_fill_data_functor_drain() != 0;
        didWork = (didWork | deferred_functor_queue_02_drain()) != 0;
        didWork = (didWork | font_clear_flagu8_deferred_functor_drain()) != 0;
        didWork = (didWork | ui_effect_deferred_functor_drain()) != 0;
        didWork = (didWork | movie_xfer_deferred_functor_drain()) != 0;
        didWork = (didWork | text_record_deferred_functor_drain()) != 0;
        didWork = (didWork | display_object_size52_functor_drain()) != 0;
        didWork = (didWork | palette_cycle_deferred_functor_drain()) != 0;
        didWork = (didWork | display_object_size60_functor_drain()) != 0;
        didWork = (didWork | delete_data_when_uploaded_queue_drain()) != 0;
        didWork = (didWork | func_0204e044()) != 0;
        didWork = (didWork | embedded_deferred_functor_queue_02_drain()) != 0;
    } while (didWork != 0);
}

/* Gate for deferred display-list and event-script commands: allows work when the
 * context's force byte (ctx+48) is set or the current scanline is inside the
 * vertical-blank window [191, 240); otherwise returns 0 so callers bail out.
 * NOTE (same execution): no byte-identical twin is known; this one gate is shared
 * by GFX_ProcessDeferredCommand and func_0204efbc. */
s32 gfx_deferred_command_allowed(void *ctx) {
    u16 vcount;

    if (M2C_FIELD(ctx, u8 *, GFX_CTX_FORCE_BYTE) != 0) {
        return 1;
    }
    vcount = *(u16 *)REG_VCOUNT;
    if (((s32)vcount >= GFX_VCOUNT_MIN) && ((s32)vcount < GFX_VCOUNT_MAX)) {
        return 1;
    }
    return 0;
}

/* Processes one display-list command and charges its byte count to ctx->+36.
   Type 8 uploads a vertex list through the shared (engine 0) geometry path;
   type 11 configures a background layer by copying its list into the geometry
   ring and filling the output record inline. The one-hot size flags at +2/+0
   become 0..5 codes, or are copied verbatim when the +8 mode is non-zero.
   Note: case 11's record-filling is the same execution as gfx_upload_vertex_list
   (and its byte-identical twin func_020fad1c) with engine 0; case 8 calls that
   routine directly. */
s32 GFX_ProcessCommand(void *ctx, void *cmd) {
    void *GFX_GetCommandData(void *);
    s32 GFX_GetCommandCount(void *);
    void *GFX_GetCommandOut(void *);
    M2C_UNK GFX_SetResultSlot(void *, M2C_UNK, s32);
    M2C_UNK gfx_upload_vertex_list(void *, s32, M2C_UNK, void *);
    M2C_UNK GFX_UploadToRing(s32, s32, s32);
    s32 command;
    s32 vertexCount;
    s32 copyCount;
    s32 outCount;
    s32 sizeCode2;
    s32 sizeCode0;
    void *srcList;
    void *layer;
    void *vertices;
    void *out;

    command = M2C_FIELD(cmd, s32 *, 16);
    switch (command) {
    case 8:
        vertices = GFX_GetCommandData(cmd);
        vertexCount = GFX_GetCommandCount(cmd);
        gfx_upload_vertex_list(vertices, vertexCount, 0, GFX_GetCommandOut(cmd));
        break;
    case 11:
        GFX_GetCommandData(cmd);
        copyCount = GFX_GetCommandCount(cmd);
        srcList = GFX_GetCommandData(cmd);
        GFX_UploadToRing(M2C_FIELD(srcList, s32 *, 20), copyCount, M2C_FIELD(srcList, s32 *, 16));
        out = GFX_GetCommandOut(cmd);
        outCount = GFX_GetCommandCount(cmd);
        layer = GFX_GetCommandData(cmd);
        if (M2C_FIELD(layer, s32 *, 8) == 0) {
            switch ((s32)M2C_FIELD(layer, u16 *, 2)) {
            case 1:
                sizeCode2 = 0;
                break;
            case 2:
                sizeCode2 = 1;
                break;
            case 4:
                sizeCode2 = 2;
                break;
            case 8:
                sizeCode2 = 3;
                break;
            case 16:
                sizeCode2 = 4;
                break;
            case 32:
                sizeCode2 = 5;
                break;
            default:
                sizeCode2 = 0;
                break;
            }
            M2C_FIELD(out, s32 *, 12) = sizeCode2;
            switch ((s32)M2C_FIELD(layer, u16 *, 0)) {
            case 1:
                sizeCode0 = 0;
                break;
            case 2:
                sizeCode0 = 1;
                break;
            case 4:
                sizeCode0 = 2;
                break;
            case 8:
                sizeCode0 = 3;
                break;
            case 16:
                sizeCode0 = 4;
                break;
            case 32:
                sizeCode0 = 5;
                break;
            default:
                sizeCode0 = 0;
                break;
            }
            M2C_FIELD(out, s32 *, 16) = sizeCode0;
        } else {
            M2C_FIELD(out, s32 *, 12) = (s32)M2C_FIELD(layer, u16 *, 2);
            M2C_FIELD(out, s32 *, 16) = (s32)M2C_FIELD(layer, u16 *, 0);
        }
        M2C_FIELD(out, s32 *, 20) = (s32)M2C_FIELD(layer, s32 *, 4);
        M2C_FIELD(out, s32 *, 24) = 0;
        M2C_FIELD(out, s32 *, 28) = 1;
        M2C_FIELD(out, s32 *, 32) = (s32)M2C_FIELD(layer, s32 *, 8);
        GFX_SetResultSlot(out, 0, outCount);
        break;
    }
    M2C_FIELD(ctx, s32 *, 36) = (s32)(M2C_FIELD(ctx, s32 *, 36) + M2C_FIELD(cmd, s32 *, 20));
    return 0;
}

/* Runs a deferred type-2 display-list command from the context's second list.
 * Returns 3 without touching the command when gfx_deferred_command_allowed rejects the context;
 * otherwise opcodes 9/10 upload the list to the main/sub LCD engine via
 * gfx_upload_vertex_list, opcodes 12/13 do so via the byte-identical func_020fad1c,
 * and opcode 11 is ignored. The command's byte count is charged to the context.
 * NOTE (same execution): gfx_upload_vertex_list and func_020fad1c are twins. */
s32 GFX_ProcessDeferredCommand(void *ctx, void *cmd) {
    s32 gfx_deferred_command_allowed(void *);
    void *GFX_GetCommandData(void *);
    s32 GFX_GetCommandCount(void *);
    void *GFX_GetCommandOut(void *);
    M2C_UNK gfx_upload_vertex_list(void *, s32, M2C_UNK, void *);
    M2C_UNK func_020fad1c(void *, s32, M2C_UNK, void *);
    void *srcList, *out;
    s32 count;
    if (gfx_deferred_command_allowed(ctx) == 0)
        return 3;
    GFX_GetCommandOut(cmd);
    switch (M2C_FIELD(cmd, s32 *, GFX_CMD_OPCODE)) {
    case 9:
        srcList = GFX_GetCommandData(cmd);
        count = GFX_GetCommandCount(cmd);
        out = GFX_GetCommandOut(cmd);
        gfx_upload_vertex_list(srcList, count, GFX_ENGINE_MAIN, out);
        break;
    case 10:
        srcList = GFX_GetCommandData(cmd);
        count = GFX_GetCommandCount(cmd);
        out = GFX_GetCommandOut(cmd);
        gfx_upload_vertex_list(srcList, count, GFX_ENGINE_SUB, out);
        break;
    case 11:
        break;
    case 12:
        srcList = GFX_GetCommandData(cmd);
        count = GFX_GetCommandCount(cmd);
        out = GFX_GetCommandOut(cmd);
        func_020fad1c(srcList, count, GFX_ENGINE_MAIN, out);
        break;
    case 13:
        srcList = GFX_GetCommandData(cmd);
        count = GFX_GetCommandCount(cmd);
        out = GFX_GetCommandOut(cmd);
        func_020fad1c(srcList, count, GFX_ENGINE_SUB, out);
        break;
    }
    M2C_FIELD(ctx, s32 *, GFX_CTX_COUNTER) += M2C_FIELD(cmd, s32 *, GFX_CMD_BYTE_COUNT);
    return 0;
}
