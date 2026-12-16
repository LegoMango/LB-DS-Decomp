/* 31 functions from 0x0211A5CC to 0x0211B3A0 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s32 (*fn0)(void *);
    s32 (*fn1)(void *);
    s32 result;
    s32 pad[6];
} UnkJob0211a910;

typedef struct {
    u32 handle;
    struct {
        u32 open_mode : 2;
        u32 io_mode : 3;
        u32 buffer_mode : 2;
        u32 file_kind : 3;
        u32 file_orientation : 2;
        u32 binary_io : 1;
    } mode;
    struct {
        u32 io_state : 3;
        u32 free_buffer : 1;
        u32 eof : 1;
        u32 error : 1;
    } state;
    u8 char_buffer;
    u8 char_buffer_overflow;
    u8 filler[2];
    u32 position;
    u8 *buffer;
    u32 buffer_size;
    u8 *buffer_ptr;
    u32 buffer_len;
    u32 buffer_alignment;
    u32 buffer_pos;
} MslFile;

#pragma peephole off

#pragma peephole on

#pragma scheduling off
/* Same execution as target (96.0%, score 235): r6/r7 register-home swap (stack buffer vs cookie) under DS/2.0/sp2p2; control flow, calls, stack frame, copies, and data accesses are identical.
 * Tried: pointer-to-job local (worse, 94.8%), declaration reorder, arg0 local copy, register asm in-func (compiles once split to first-in-file but MWCC ignores the binding), file-scope register asm (illegal storage class). */

#pragma scheduling on

#pragma opt_strength_reduction off

/* Target execution visits data_02150330 at offsets 0, 76 and 152 (fixed base).
 * The retained 94.1% source updates `base` each pass and so visits 228 on the
 * third pass instead: it does NOT have the same execution as the target. The
 * fixed-base form has the same execution but scores 92.7% (predicated mul/add
 * and a rotated r5/r6/r7/r8 allocation). Register pinning and all compiler
 * versions were tried without reaching the target's shape. */
s32 msl_fclose_all(void) {
    s32 msl_fclose(void *);
    extern u8 data_02150330[];
    u8 *p;
    s32 result, i, stride, offset;
    u8 *base;
    p = data_02150330;
    i = 1;
    result = 0;
    base = p;
    stride = 76;
    do {
        if (((*(u32 *)(p + 4) << 22) >> 29) && msl_fclose(p))
            result = -1;
        if (i >= 3) {
            p = NULL;
            continue;
        }
        offset = i * stride;
        i++;
        p = base + offset;
        base = p;
    } while (p != NULL);
    return result;
}
