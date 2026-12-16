/* 6 functions from 0x020FEB98 to 0x020FF9AC (main), found by ds-decomp. */
#include "common.h"
extern u8 data_0213579c[1];
extern u8 data_0213579d[1];
extern u8 data_0213579e[1];
extern u8 data_0213579f[33];
extern u8 g_gfx_state[];
extern u8 g_gfx_mat43[];
extern s32 gModelTransformSingleParam[];
extern s32 gModelTransformPairParam[];
extern s32 gModelTransformDirs[];
extern s32 gModelTransformTranslate[];
extern s32 gModelTransformLengths[];

static inline void *func_020ff_helper(u8 *r12, u8 r3) {
    u8 *r2 = NULL;
    if (r12 != NULL) {
        if (r3 < r12[1]) {
            u16 r2_h = *(u16 *)(r12 + 6);
            u16 r0_h = *(u16 *)(r12 + r2_h);
            r2 = (r12 + r2_h + 4) + r0_h * r3;
        } else {
            r2 = NULL;
        }
        if (r2 != NULL) {
            r2 = r12 + *(u32 *)r2;
        } else {
            r2 = NULL;
        }
    }
    return r2;
}


extern u8 data_0213577c[32];
extern u8 data_0215f214[3584];
#pragma peephole off
void func_020feb98(void *ctx, u8 *dstIn, void *srcIn, u32 indexArg) {
    u8 *obj = ctx;
    register u32 index = indexArg;
    u8 *src = srcIn;
    u8 *dst = dstIn;
    u8 phase;
    u32 busy;
    volatile u32 cmdPacket[7];
    /* Runs one record-emission command from the interpreter's command stream (obj+0): picks a
       56-byte destination slot - a shared array, this context's scratch area, or a "skip" sentinel
       - blends/copies the source record into it using per-channel colour masks, then enqueues the
       finished record as a command packet via gx_cmd_enqueue. The phase callbacks through obj+28
       bracket the operation at phases 1/2/3. No other function shares this exact execution; the
       phase-callback pattern is also used by gfx_upload_step_driver and func_020ff244, but their slot
       selection and payloads differ. */
    obj[173] = index;
    *(u32 *)(obj + 8) |= 8;
    *(void **)(obj + 176) = obj + 244;
    if (*(u32 *)(obj + 28))
        phase = obj[144];
    else
        phase = 0;
    if (phase == 1) {
        *(u32 *)(obj + 8) &= ~64;
        ((void (*)(void *)) * (u32 *)(obj + 28))(obj);
        if (*(u32 *)(obj + 28))
            phase = obj[144];
        else
            phase = 0;
        busy = *(u32 *)(obj + 8) & 64;
    } else
        busy = 0;
    if (!busy) {
        u32 *slotTable = *(u32 **)(obj + 4);
        u32 recordArray = slotTable[14];
        if (recordArray && !(*(u32 *)(obj + 8) & 128)) {
            dst = (u8 *)recordArray + index * 56;
            goto done;
        }
        if ((dst == (u8 *)32 || dst == (u8 *)64) && (((u32 *)(obj + 188))[index >> 5] & (1u << (index & 31)))) {
            if (recordArray)
                dst = (u8 *)recordArray + index * 56;
            else
                dst = (u8 *)data_0215f214 + index * 56;
            goto done;
        }
        if (recordArray) {
            ((u32 *)(obj + 188))[index >> 5] |= 1u << (index & 31);
            dst = (u8 *)(*(u32 **)(obj + 4))[14] + index * 56;
        } else if (dst == (u8 *)64) {
            ((u32 *)(obj + 188))[index >> 5] |= 1u << (index & 31);
            dst = (u8 *)data_0215f214 + index * 56;
        } else
            dst = obj + 244;
        goto fill;
    } else
        goto after_select;
fill:
    *(u32 *)dst = 0;
    {
        u8 *entryTable = *(u8 **)(obj + 216);
        u8 *entryDef;
        u8 *entryHeader;
        if (!entryTable)
            goto null_entry;
        entryHeader = entryTable + 4;
        if (entryHeader && index < entryTable[5]) {
            s32 entryOff = *(u16 *)(entryTable + 10);
            s32 entryStride = *(u16 *)(entryHeader + entryOff);
            entryDef = entryHeader + entryOff + 4 + entryStride * index;
        } else
            entryDef = 0;
        if (entryDef) {
            entryDef = entryTable + *(u32 *)entryDef;
            goto use_entry;
        }
    null_entry:
        entryDef = 0;
    use_entry:
        if (*(u16 *)(entryDef + 30) & 32)
            *(u32 *)dst |= 32;
    }
    if (0)
        *(u32 *)dst |= 32;
    {
        u32 *defaults = (u32 *)g_gfx_state;
        u32 colorMaskA = ((u32 *)data_0213577c)[(*(u16 *)(src + 30) >> 6) & 7];
        u32 colorMaskB;
        *(u32 *)(dst + 4) = (defaults[37] & ~colorMaskA) | (*(u32 *)(src + 4) & colorMaskA);
        colorMaskB = ((u32 *)data_0213577c)[(*(u16 *)(src + 30) >> 9) & 7];
        *(u32 *)(dst + 8) = (defaults[38] & ~colorMaskB) | (*(u32 *)(src + 8) & colorMaskB);
        *(u32 *)(dst + 12) = (defaults[39] & ~*(u32 *)(src + 16)) | (*(u32 *)(src + 12) & *(u32 *)(src + 16));
    }
    *(u32 *)(dst + 16) = *(u32 *)(src + 20);
    *(u32 *)(dst + 20) = *(u16 *)(src + 28);
    if (*(u16 *)(src + 30) & 1) {
        u8 *extra = src + 44;
        if (!(*(u16 *)(src + 30) & 2)) {
            *(u32 *)(dst + 24) = *(u32 *)(extra + 0);
            *(u32 *)(dst + 28) = *(u32 *)(extra + 4);
            extra += 8;
        } else
            *(u32 *)dst |= 1;
        if (!(*(u16 *)(src + 30) & 4)) {
            *(s16 *)(dst + 32) = *(s16 *)(extra + 0);
            *(s16 *)(dst + 34) = *(s16 *)(extra + 2);
            extra += 4;
        } else
            *(u32 *)dst |= 2;
        if (!(*(u16 *)(src + 30) & 8)) {
            *(u32 *)(dst + 36) = *(u32 *)(extra + 0);
            *(u32 *)(dst + 40) = *(u32 *)(extra + 4);
        } else
            *(u32 *)dst |= 4;
        *(u32 *)dst |= 8;
    }
    {
        u32 *slotTable = *(u32 **)(obj + 4);
        if (slotTable[2] && (*(u32 *)((u8 *)slotTable + 60 + (index >> 5) * 4) & (1u << (index & 31)))) {
            ((void (*)(void *, u32, u32))slotTable[3])(dst, slotTable[2], index);
        }
        if (*(u32 *)dst & 24) {
            *(u16 *)(dst + 44) = *(u16 *)(src + 32);
            *(u16 *)(dst + 46) = *(u16 *)(src + 34);
            *(u32 *)(dst + 48) = *(u32 *)(src + 36);
            *(u32 *)(dst + 52) = *(u32 *)(src + 40);
        }
    }
done:
    *(void **)(obj + 176) = dst;
after_select:
    if (phase == 2) {
        *(u32 *)(obj + 8) &= ~64;
        ((void (*)(void *)) * (u32 *)(obj + 28))(obj);
        if (*(u32 *)(obj + 28))
            phase = obj[144];
        else
            phase = 0;
        busy = *(u32 *)(obj + 8) & 64;
    } else
        busy = 0;
    if (!busy) {
        u32 *result = *(u32 **)(obj + 176);
        if (result[3] & 2031616) {
            if (result[0] & 32)
                result[3] &= ~2031616;
            *(u32 *)(obj + 8) &= ~2;
            if (!(*(u32 *)(obj + 8) & 256)) {
                cmdPacket[0] = 2699568;
                cmdPacket[1] = result[1];
                cmdPacket[2] = result[2];
                cmdPacket[3] = result[3];
                cmdPacket[4] = 11050;
                cmdPacket[5] = result[4];
                cmdPacket[6] = result[5];
                gx_cmd_enqueue(2699568, &cmdPacket[1], 6);
                if (result[0] & 24)
                    ((void (*)(void *)) * (u32 *)(obj + 240))(result);
            }
        } else
            *(u32 *)(obj + 8) |= 2;
    }
    if (phase == 3) {
        *(u32 *)(obj + 8) &= ~64;
        ((void (*)(void *)) * (u32 *)(obj + 28))(obj);
    }
}
#pragma peephole off
void gfx_record_command_dispatch(void *ctx, int handlerArg) {
    extern void (*g_gfx_record_cmd_handlers[])(void *, int, void *, int);
    u32 flags = M2C_FIELD(ctx, u32 *, MODEL_FLAGS_OFF);
    u8 *stream, *entryTable, *handlerEntry;
    u8 recordIndex;
    u16 entryOffset, entryStride;

    /* Dispatch one two-byte record command through its entry table, then
     * advance the stream pointer. The upload dispatcher has the same body. */
    if (flags & MODEL_FLAG_SKIP_SETUP)
        goto advance;
    stream = M2C_FIELD(ctx, u8 **, MODEL_STREAM_OFF);
    recordIndex = stream[1];
    if (!(flags & GFX_RECORD_FLAG_ALLOW_REPEAT) && (flags & GFX_RECORD_FLAG_REPEAT_GUARD)) {
        if (recordIndex == M2C_FIELD(ctx, u8 *, GFX_RECORD_LAST_INDEX))
            goto advance;
    }
    entryTable = M2C_FIELD(ctx, u8 **, GFX_RECORD_ENTRY_TABLE);
    if (entryTable != 0) {
        u8 *entryHeader = entryTable + 4;
        if (entryHeader != 0 && recordIndex < entryTable[5]) {
            entryOffset = *(u16 *)(entryTable + 10);
            entryStride = *(u16 *)(entryHeader + entryOffset);
            handlerEntry = entryHeader + entryOffset + 4 + entryStride * recordIndex;
        } else
            handlerEntry = 0;
        if (handlerEntry != 0) {
            handlerEntry = entryTable + *(u32 *)handlerEntry;
            goto use;
        }
    }
    handlerEntry = 0;
use:
    g_gfx_record_cmd_handlers[*(u16 *)handlerEntry](ctx, handlerArg, handlerEntry, recordIndex);
advance:
    M2C_FIELD(ctx, u8 **, MODEL_STREAM_OFF) += 2;
}
#pragma peephole reset
/* Drive the three phases of the GX record uploader: before phases 1/2/3 clear the
 * busy flag and call the phase callback; once phase 1 leaves the builder idle,
 * upload the descriptor's payload unless uploads are suppressed.
 * NOTE (same execution): func_020feb98 (callback +28, phase +144) and func_020ff244
 * (+36/+146) share this clear/call/reread phase pattern but select slots and
 * payloads differently; this is the +32/+145 variant. */
void gfx_upload_step_driver(void *ctx, M2C_UNK arg1, void *payload) {
    M2C_UNK gx_cmd_upload_payload(void *, s32);
    s32 busy;
    u8 phase;
    (void)arg1;
    if (M2C_FIELD(ctx, M2C_UNK(**)(void *), GFX_UPLOAD_PHASE_CB_OFF) != NULL) {
        phase = M2C_FIELD(ctx, u8 *, GFX_UPLOAD_PHASE_OFF);
    } else {
        phase = 0;
    }
    if (phase == 1) {
        M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) = (s32)(M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) & ~GFX_UPLOAD_FLAG_BUSY);
        M2C_FIELD(ctx, M2C_UNK(**)(void *), GFX_UPLOAD_PHASE_CB_OFF)(ctx);
        if (M2C_FIELD(ctx, M2C_UNK(**)(void *), GFX_UPLOAD_PHASE_CB_OFF) != NULL) {
            phase = M2C_FIELD(ctx, u8 *, GFX_UPLOAD_PHASE_OFF);
        } else {
            phase = 0;
        }
        busy = M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) & GFX_UPLOAD_FLAG_BUSY;
    } else {
        busy = 0;
    }
    if ((busy == 0) && !(M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) & GFX_UPLOAD_FLAG_SUPPRESS)) {
        gx_cmd_upload_payload(payload + M2C_FIELD(payload, s32 *, GFX_PAYLOAD_PTR_OFF), M2C_FIELD(payload, s32 *, GFX_PAYLOAD_SIZE_OFF));
    }
    if (phase == 2) {
        M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) = (s32)(M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) & ~GFX_UPLOAD_FLAG_BUSY);
        M2C_FIELD(ctx, M2C_UNK(**)(void *), GFX_UPLOAD_PHASE_CB_OFF)(ctx);
        if (M2C_FIELD(ctx, M2C_UNK(**)(void *), GFX_UPLOAD_PHASE_CB_OFF) != NULL) {
            phase = M2C_FIELD(ctx, u8 *, GFX_UPLOAD_PHASE_OFF);
        } else {
            phase = 0;
        }
    }
    if (phase != 3) {
        return;
    }
    M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) = (s32)(M2C_FIELD(ctx, s32 *, GFX_UPLOAD_FLAGS_OFF) & ~GFX_UPLOAD_FLAG_BUSY);
    M2C_FIELD(ctx, M2C_UNK(**)(void *), GFX_UPLOAD_PHASE_CB_OFF)(ctx);
}

#pragma peephole off
/*
 * Upload-side record dispatcher: when the model flags allow it, resolves the
 * operand byte of the current command through the +220 entry table (the entry's
 * u16 id selects g_gfx_upload_cmd_handlers), calls that handler with
 * (ctx, forwarded arg, entry, record index) and then advances the command stream
 * by two bytes. NOTE: close twin of gfx_record_command_dispatch — the
 * resolve/call/advance body is shared, but the flag guards (1 set, 2 clear, no
 * last-index repeat guard) and the handler table differ, so not same execution.
 */
void gfx_upload_command_dispatch(void *ctx, int handlerArg) {
    extern void (*g_gfx_upload_cmd_handlers[])(void *, int, void *, int);
    u32 flags;
    u8 *stream;
    u8 *entryTable;
    u8 recordIndex;
    u8 *handlerEntry;
    u16 entryOffset;
    u16 entryStride;

    flags = M2C_FIELD(ctx, u32 *, MODEL_FLAGS_OFF);
    if (flags & MODEL_FLAG_SKIP_SETUP)
        goto advance;
    if (!(flags & GFX_UPLOAD_DISPATCH_FLAG_ENABLE))
        goto advance;
    if (flags & GFX_UPLOAD_DISPATCH_FLAG_DISABLED)
        goto advance;
    stream = M2C_FIELD(ctx, u8 **, MODEL_STREAM_OFF);
    recordIndex = M2C_FIELD(stream, u8 *, 1);
    entryTable = M2C_FIELD(ctx, u8 **, GFX_UPLOAD_ENTRY_TABLE);
    if (entryTable == NULL)
        goto use_null;
    if (entryTable == NULL)
        goto zero_entry;
    if (recordIndex >= entryTable[1])
        goto zero_entry;
    entryOffset = M2C_FIELD(entryTable, u16 *, 6);
    entryStride = M2C_FIELD(entryTable + entryOffset, u16 *, 0);
    handlerEntry = entryTable + entryOffset + 4 + entryStride * recordIndex;
    goto check_entry;
zero_entry:
    handlerEntry = NULL;
check_entry:
    if (handlerEntry != NULL) {
        handlerEntry = entryTable + M2C_FIELD(handlerEntry, u32 *, 0);
        goto use_entry;
    }
use_null:
    handlerEntry = NULL;
use_entry:
    g_gfx_upload_cmd_handlers[M2C_FIELD(handlerEntry, u16 *, 0)](ctx, handlerArg, handlerEntry, recordIndex);
advance:
    M2C_FIELD(ctx, u8 **, MODEL_STREAM_OFF) += 2;
}
#pragma peephole reset
extern u8 data_0213579c[1];
extern u8 data_0213579d[1];
extern u8 data_0213579e[1];
extern u8 data_0213579f[33];
extern u8 g_gfx_state[];
extern u8 g_gfx_mat43[];
extern s32 gModelTransformSingleParam[];
extern s32 gModelTransformPairParam[];
extern s32 gModelTransformDirs[];
extern s32 gModelTransformTranslate[];
extern s32 gModelTransformLengths[];

void func_020ff244(void *arg0, s32 arg1) {
    u8 *obj = arg0;
    s32 v400;
    s32 v734;
    s32 v13;
    register s32 step = 4;
    register u32 *slot;
    register unsigned idx;
    register u8 *dp;
    register u8 *entry;
    register s32 st;
    uLong cond;

    idx = *(u8 *)(*(u32 *)obj + 1);
    *(u8 *)((u8 *)obj + 174) = idx;
    *(u32 *)((s32)obj + 8) |= 16;
    if (*(u32 *)(obj + 8) & 1024) {
        if (arg1 == 64 || arg1 == 96) {
            step += 1;
        }
        if (arg1 == 32 || arg1 == 96) {
            step++;
            if (!(*(u32 *)(obj + 8) & 256)) {
                v400 = *(u8 *)(*(u32 *)obj + 4);
                gx_cmd_enqueue(20, &v400, 1);
            }
        }
        *(u32 *)obj += step;
        return;
    }
    if (arg1 == 64 || arg1 == 96) {
        step++;
        if (arg1 == 64) {
            v734 = *(u8 *)(*(u32 *)obj + 4);
        } else {
            v734 = *(u8 *)(*(u32 *)obj + 5);
        }
        if (!(*(u32 *)(obj + 8) & 256)) {
            gx_cmd_enqueue(20, &v734, 1);
        }
    }
    *(u32 *)(obj + 180) = (u32)obj + 300;
    if (*(u32 *)(obj + 36) != 0) {
        st = obj[146];
    } else {
        st = 0;
    }
    if (st == 1) {
        *(u32 *)(obj + 8) &= ~64;
        ((void (*)(void *))*(u32 *)(obj + 36))(obj);
        if (*(u32 *)(obj + 36) != 0) {
            st = obj[146];
        } else {
            st = 0;
        }
        cond = *(u32 *)(obj + 8) & 64;
    } else {
        cond = 0;
    }
    if (cond == 0) {
        if (*(u32 *)((u8 *)*(u32 **)(obj + 4) + 52) != 0) {
            slot = (u32 *)((u8 *)*(u32 *)((u8 *)*(u32 **)(obj + 4) + 52) + idx * 88);
            cond = !(*(u32 *)(obj + 8) & 128);
        } else {
            slot = (u32 *)(obj + 300);
            cond = 0;
        }
        if (cond == 0) {
            *slot = 0;
            if (*(u32 *)((u8 *)*(u32 **)(obj + 4) + 16) != 0) {
                if (((s32 (*)(u32 *, u32, u32))*(u32 *)((u8 *)*(u32 **)(obj + 4) + 20))(
                        slot, *(u32 *)((u8 *)*(u32 **)(obj + 4) + 16), idx) != 0) {
                    goto tail;
                }
            }
        }
        {
            u8 *tab = *(u8 **)(obj + 212);
            u8 *rec;
            u16 off, stride;
            if (!tab) goto null_entry;
            if (!tab) goto zero_entry;
            if ((u32)idx >= tab[1]) goto zero_entry;
            off = *(u16 *)(tab + 6);
            stride = *(u16 *)(tab + off);
            rec = tab + off + 4 + stride * idx;
            goto check_entry;
        zero_entry:
            rec = 0;
        check_entry:
            if (rec) {
                entry = tab + *(u32 *)rec;
                goto use_entry;
            }
        null_entry:
            entry = 0;
        use_entry:;
        }
        dp = entry + 4;
        if (*(u16 *)entry & 1) {
            *slot |= 4;
        } else {
            *(u32 *)((u8 *)slot + 76) = *(u32 *)dp;
            *(u32 *)((u8 *)slot + 80) = *(u32 *)(dp + 4);
            *(u32 *)((u8 *)slot + 84) = *(u32 *)(dp + 8);
            dp += 12;
        }
        if (*(u16 *)entry & 2) {
            *slot |= 2;
        } else if (*(u16 *)entry & 8) {
            s32 ch = (*(u16 *)entry & 240) >> 4;
            unsigned v2;
            s32 v1;
            u8 j, k;
            register s32 sign;
            u16 flags;
            v1 = *(s16 *)dp;
            v2 = *(s16 *)(dp + 2);
            func_021108d8((u8 *)slot + 40);
            flags = *(volatile u16 *)entry;
            j = data_0213579c[ch * 4];
            k = data_0213579d[ch * 4];
            sign = (flags & 256) ? -4096 : 4096;
            *(s32 *)((u8 *)(slot + ch) + 40) = sign;
            *(s32 *)((u8 *)(slot + k) + 40) = v2;
            *(s32 *)((u8 *)(slot + j) + 40) = v1;
            if (*(volatile u16 *)entry & 512) {
                v2 = -v2;
                *(s32 *)((u8 *)(slot + data_0213579e[ch * 4]) + 40) = v2;
            }
            if (*(volatile u16 *)entry & 1024) {
                v1 = -v1;
                *(s32 *)((u8 *)(slot + data_0213579f[ch * 4]) + 40) = v1;
            }
            dp += 4;
        } else {
            *(s32 *)((u8 *)slot + 40) = *(s16 *)(entry + 2);
            *(s32 *)((u8 *)slot + 44) = *(s16 *)dp;
            *(s32 *)((u8 *)slot + 48) = *(s16 *)(dp + 2);
            *(s32 *)((u8 *)slot + 52) = *(s16 *)(dp + 4);
            *(s32 *)((u8 *)slot + 56) = *(s16 *)(dp + 6);
            *(s32 *)((u8 *)slot + 60) = *(s16 *)(dp + 8);
            *(s32 *)((u8 *)slot + 64) = *(s16 *)(dp + 10);
            *(s32 *)((u8 *)slot + 68) = *(s16 *)(dp + 12);
            *(s32 *)((u8 *)slot + 72) = *(s16 *)(dp + 14);
            dp += 16;
        }
        ((void (*)(void *, void *, u32, u32))*(u32 *)(obj + 232))(slot, dp, *(u32 *)obj, *(u16 *)entry);
        *(u32 *)(obj + 180) = slot;
    }
tail:
    if (st == 2) {
        *(u32 *)(obj + 8) &= ~64;
        ((void (*)(void *))*(u32 *)(obj + 36))(obj);
        if (*(u32 *)(obj + 36) != 0) {
            st = obj[146];
        } else {
            st = 0;
        }
        cond = *(u32 *)(obj + 8) & 64;
    } else {
        cond = 0;
    }
    if (!cond) {
        if (!(*(u32 *)(obj + 8) & 256)) {
            ((void (*)(u32))*(u32 *)(obj + 236))(*(u32 *)(obj + 180));
            *(u32 *)(obj + 180) = 0;
        }
    }
    if (st == 3) {
        *(u32 *)(obj + 8) &= ~64;
        ((void (*)(void *))*(u32 *)(obj + 36))(obj);
        cond = *(u32 *)(obj + 8) & 64;
    } else {
        register cond = 0;
    }
    if (arg1 == 32 || arg1 == 96) {
        ++step;
        if (cond == 0 && !(*(u32 *)(obj + 8) & 256)) {
            v13 = *(u8 *)(*(u32 *)obj + 4);
            gx_cmd_enqueue(19, &v13, 1);
        }
    }
    *(u32 *)obj += step;
}

/* Near-identical to model_cmd_build_transform: emits the pre/post parameter
 * commands, loads and optionally composes the model matrix, publishes the
 * translation and axis lengths, and streams the cached transform to the GX FIFO.
 * It differs by using its own callback/state slot (40/147) and by streaming
 * cached direction data instead of deriving direction vectors from the matrix.
 * The stage-1/3 callback watcher has the same execution as the other model
 * command handlers; the two matrixFlags branches differ only in which cached
 * matrix is streamed. */
void model_cmd_build_transform_no_dirs(void *arg0, s32 arg1) {
    M2C_UNK gx_cmd_enqueue(s32, s32 *, s32);
    void gx_cmd_flush(void);
    s32 gx_matrix_read_44(void *);
    void *gfx_state_get_transform(void);
    void mtx_copy43_to44(void *, void *);
    void mtx_multiply_44(void *, void *, void *);
    s32 vec3_magnitude(void *);
    void *gfx_state_get_inverse_transform(void);
    void *func_020fdf7c(void);
    void mi_cpu_send32(void *, u32, s32);

    s32 paramPre;
    s32 paramPost;
    s32 mtx[16];
    s32 viewMtx[16];
    s32 altMtx[16];

    register s32 advance = 2;
    register s32 *translateOut = gModelTransformTranslate;
    register s32 *lengthOut = gModelTransformLengths;
    register u8 watchState;
    register s32 stageFlags = arg1;
    register void *obj = arg0;
    s32 changedEarly;
    s32 changedLate;
    u32 matrixFlags;

    if (M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_SKIP_SETUP) {
        if (stageFlags == MODEL_STAGE_PRE || stageFlags == MODEL_STAGE_BOTH) {
            advance++;
        }
        if (stageFlags == MODEL_STAGE_POST || stageFlags == MODEL_STAGE_BOTH) {
            advance++;
        }
        M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) += advance;
        return;
    }

    if (stageFlags == MODEL_STAGE_PRE || stageFlags == MODEL_STAGE_BOTH) {
        advance++;
        if (!(M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP)) {
            if (stageFlags == MODEL_STAGE_PRE) {
                paramPre = *(u8 *)(M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) + 2);
            } else {
                paramPre = *(u8 *)(M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) + 3);
            }
            gx_cmd_enqueue(20, &paramPre, 1);
        }
    }

    if (M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_NO_DIRS_CALLBACK_OFF) != NULL) {
        watchState = M2C_FIELD(obj, u8 *, MODEL_NO_DIRS_STATE_OFF);
    } else {
        watchState = 0;
    }
    if (watchState == 1) {
        M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) &= ~MODEL_FLAG_CHANGED;
        M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_NO_DIRS_CALLBACK_OFF)(obj);
        if (M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_NO_DIRS_CALLBACK_OFF) != NULL) {
            watchState = M2C_FIELD(obj, u8 *, MODEL_NO_DIRS_STATE_OFF);
        } else {
            watchState = 0;
        }
        changedEarly = M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_CHANGED;
    } else {
        changedEarly = 0;
    }

    if (!(M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP) && (changedEarly == 0)) {
        gx_cmd_flush();
        *(volatile s32 *)GX_FIFO_ADDR = 1380624;
        *(volatile s32 *)GX_FIFO_ADDR = 0;
        *(volatile s32 *)GX_FIFO_ADDR = 0;

        do {
        } while (gx_matrix_read_44(mtx) != 0);

        matrixFlags = *(u32 *)(g_gfx_state + TRANSFORM_FLAGS_OFF);
        if (matrixFlags & 1) {
            mtx_copy43_to44(gfx_state_get_transform(), viewMtx);
            mtx_multiply_44(mtx, viewMtx, mtx);
        } else if (matrixFlags & 2) {
            mtx_copy43_to44(g_gfx_mat43, altMtx);
            mtx_multiply_44(mtx, altMtx, mtx);
        }

        translateOut[0] = mtx[12];
        translateOut[1] = mtx[13];
        translateOut[2] = mtx[14];
        lengthOut[0] = vec3_magnitude(&mtx[0]);
        lengthOut[1] = vec3_magnitude(&mtx[4]);
        lengthOut[2] = vec3_magnitude(&mtx[8]);

        matrixFlags = *(u32 *)(g_gfx_state + TRANSFORM_FLAGS_OFF);
        if (matrixFlags & 1) {
            *(volatile s32 *)GX_FIFO_ADDR = 1511442;
            mi_cpu_send32(gModelTransformPairParam, GX_FIFO_ADDR, 8);
            mi_cpu_send32(gfx_state_get_inverse_transform(), GX_FIFO_ADDR, 48);
            *(volatile s32 *)GX_FIFO_ADDR = 6937;
            mi_cpu_send32(gModelTransformDirs, GX_FIFO_ADDR, 60);
        } else if (matrixFlags & 2) {
            *(volatile s32 *)GX_FIFO_ADDR = 1511442;
            mi_cpu_send32(gModelTransformPairParam, GX_FIFO_ADDR, 8);
            mi_cpu_send32(func_020fdf7c(), GX_FIFO_ADDR, 48);
            *(volatile s32 *)GX_FIFO_ADDR = 6937;
            mi_cpu_send32(gModelTransformDirs, GX_FIFO_ADDR, 60);
        } else {
            mi_cpu_send32(gModelTransformSingleParam, GX_FIFO_ADDR, 72);
        }
    }

    if (watchState == 3) {
        M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) &= ~MODEL_FLAG_CHANGED;
        M2C_FIELD(obj, M2C_UNK(**)(void *), MODEL_NO_DIRS_CALLBACK_OFF)(obj);
        changedLate = M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_CHANGED;
    } else {
        changedLate = 0;
    }

    if (stageFlags == MODEL_STAGE_POST || stageFlags == MODEL_STAGE_BOTH) {
        advance++;
        if (changedLate == 0 && !(M2C_FIELD(obj, s32 *, MODEL_FLAGS_OFF) & MODEL_FLAG_NO_SETUP)) {
            paramPost = *(u8 *)(M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) + 2);
            gx_cmd_enqueue(19, &paramPost, 1);
        }
    }

    M2C_FIELD(obj, s32 *, MODEL_STREAM_OFF) += advance;
}
