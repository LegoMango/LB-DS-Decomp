/* 6 functions from 0x0212050C to 0x0212137C (main), found by ds-decomp. */
#include "common.h"

void exc_unwind_actions(void *arg0, s32 *arg1, s32 arg2);
void exc_resume_at_handler(void *arg0, s32 *arg1, s32 arg2);

/* Same execution as original: scan the MSL C++ exception-handling action-record
   stream. When the current record is missing or marked (bit 7), load the next
   unwind table into the context; otherwise decode the record's operands (the low
   five bits are the opcode) and advance past it. Leading opcode-1 padding records
   are skipped; the resulting opcode is returned, 255 meaning no more unwind info.
   No other function in this project has the same execution. */
u32 exc_fetch_action(u32 *state) {
    u8 *exc_read_varint_signed(u8 *, u32 *);
    u8 *exc_read_varint_unsigned(u8 *, u32 *);
    s32 exc_unwind_regs(void *, void *);
    void exc_setup_unwind_table(s32, void *);
    void exc_setup_action_stream(void *, void *);
    u32 slot[40];
    u8 *rec, *next;
    u32 op;
    for (;;) {
        rec = (u8 *)state[2];
        if (!rec || (*rec & 128)) {
            exc_setup_unwind_table(exc_unwind_regs((u8 *)state + 24, state), state);
            if (!state[1])
                return 255;
            exc_setup_action_stream((u8 *)state + 24, state);
            if (state[2])
                break;
        } else {
            op = *rec & 31;
            switch (op) {
            case 2:
                state[2] = (u32)(exc_read_varint_signed(rec + 1, &slot[39]) + 4);
                break;
            case 3:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[37]), &slot[38]) + 4);
                break;
            case 4:
                state[2] = (u32)(exc_read_varint_signed(rec + 1, &slot[36]) + 4);
                break;
            case 5:
                state[2] = (u32)(exc_read_varint_unsigned(exc_read_varint_unsigned(exc_read_varint_signed(rec + 1, &slot[33]), &slot[34]), &slot[35]) + 4);
                break;
            case 6:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[31]), &slot[32]) + 4);
                break;
            case 7:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[29]), &slot[30]) + 4);
                break;
            case 8:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[26]), &slot[27]), &slot[28]) + 4);
                break;
            case 9:
                state[2] = (u32)(exc_read_varint_unsigned(exc_read_varint_unsigned(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[22]), &slot[23]), &slot[24]), &slot[25]) + 4);
                break;
            case 10:
                state[2] = (u32)(exc_read_varint_signed(rec + 1, &slot[21]) + 4);
                break;
            case 11:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[19]), &slot[20]) + 4);
                break;
            case 12:
                state[2] = (u32)exc_read_varint_signed(exc_read_varint_unsigned(rec + 5, &slot[17]), &slot[18]);
                break;
            case 13:
                state[2] = (u32)exc_read_varint_signed(rec + 1, &slot[16]);
                break;
            case 15:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_unsigned(exc_read_varint_unsigned(rec + 1, &slot[13]), &slot[14]), &slot[15]) + slot[13] * 4);
                break;
            case 16:
                next = exc_read_varint_signed(rec + 1, &slot[9]);
                next = exc_read_varint_signed(next, &slot[10]);
                slot[12] = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
                state[2] = (u32)(exc_read_varint_signed(next + 4, &slot[11]) + 4);
                break;
            case 17:
                state[2] = (u32)(exc_read_varint_signed(exc_read_varint_signed(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[5]), &slot[7]) + 1, &slot[6]), &slot[8]) + 4);
                break;
            case 18:
                state[2] = (u32)(exc_read_varint_unsigned(exc_read_varint_signed(exc_read_varint_signed(rec + 1, &slot[2]) + 1, &slot[3]), &slot[4]) + 4);
                break;
            case 19:
                state[2] = (u32)exc_read_varint_signed(rec + 1, &slot[1]);
                break;
            default:
                return 255;
            }
            break;
        }
    }
    if ((*(u8 *)state[2] & 31) != 1)
        return *(u8 *)state[2] & 31;
    do {
        rec = (u8 *)state[2];
        exc_read_varint_signed(rec + 1, &slot[0]);
        state[2] += slot[0];
    } while ((*(u8 *)state[2] & 31) == 1);
    return *(u8 *)state[2] & 31;
}

/* Same execution as the original: same command stream, call sequence and slots.
   Register allocation and scheduling still differ from the target.
   `opt_propagation off` keeps flags materialised instead of folded to `tst`;
   reset it after the function. */
#pragma opt_propagation off
void exc_unwind_actions(void *ctx, s32 *state, s32 limit) {
    u8 *exc_read_varint_signed(u8 *, u32 *);
    u8 *exc_read_varint_unsigned(u8 *, u32 *);
    s32 exc_unwind_regs(void *, void *);
    void exc_setup_unwind_table(s32, void *);
    void exc_terminate(void);
    void exc_setup_action_stream(void *, void *);
    s32 u32_divmod(s32, s32);
    u32 slot[40];
    u8 *p, *next, *end;
    u32 fn, x, y, n, n2, n3, base, flag, yf, fn2, base2, fn3;
    register u32 op;
    register u32 temp;
    for (;;) {
        p = (u8 *)state[2];
        if (p == 0) {
            exc_setup_unwind_table(exc_unwind_regs(ctx, state), state);
            if (state[1] == 0) exc_terminate();
            exc_setup_action_stream(ctx, state);
            p = (u8 *)state[2];
            if (p == 0) continue;
        }
        op = *p;
        switch (op & 31) {
        case 1:
            exc_read_varint_signed(p + 1, &slot[39]);
            state[2] += slot[39];
            break;
        case 2:
            next = exc_read_varint_signed(p + 1, &slot[38]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            ((void (*)(u32, s32))fn)(M2C_FIELD(ctx, u32 *, 24) + slot[38], -1);
            state[2] = (s32)(next + 4);
            break;
        case 3: {
            flag = op & 64;
            next = exc_read_varint_signed(p + 1, &slot[36]);
            next = exc_read_varint_signed(next, &slot[37]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            x = (flag) ? (M2C_FIELD((u8 *)ctx + slot[36] * 4, u32 *, 28) & 255) : ((u8 *)M2C_FIELD(ctx, u32 *, 24))[slot[36]];
            if (x) ((void (*)(u32, s32))fn)(M2C_FIELD(ctx, u32 *, 24) + slot[37], -1);
            state[2] = (s32)end;
            break;
        }
        case 4:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[35]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            x = (flag) ? M2C_FIELD((u8 *)ctx + slot[35] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[35]);
            ((void (*)(u32, s32))fn)(x, -1);
            state[2] = (s32)end;
            break;
        case 5:
            next = exc_read_varint_signed(p + 1, &slot[32]);
            next = exc_read_varint_unsigned(next, &slot[33]);
            next = exc_read_varint_unsigned(next, &slot[34]);
            temp = next[0] | (next[1] << 8) | (next[2] << 16);
            fn2 = temp | (next[3] << 24);
            end = next + 4;
            base2 = M2C_FIELD(ctx, u32 *, 24) + slot[32] + slot[33] * slot[34];
            n = slot[33];
            while (n != 0) { base2 -= slot[34]; ((void (*)(u32, s32))fn2)(base2, -1); --n; }
            state[2] = (s32)end;
            break;
        case 6:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[30]);
            next = exc_read_varint_signed(next, &slot[31]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            base = ((flag) ? M2C_FIELD((u8 *)ctx + slot[30] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[30])) + slot[31];
            ((void (*)(u32, s32))fn)(base, 0);
            state[2] = (s32)end;
            break;
        case 7:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[28]);
            next = exc_read_varint_signed(next, &slot[29]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            base = ((flag) ? M2C_FIELD((u8 *)ctx + slot[28] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[28])) + slot[29];
            ((void (*)(u32, s32))fn)(base, -1);
            state[2] = (s32)end;
            break;
        case 8:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[25]);
            next = exc_read_varint_signed(next, &slot[26]);
            next = exc_read_varint_signed(next, &slot[27]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            x = (op & 64) ? (s16)M2C_FIELD((u8 *)ctx + slot[25] * 4, u32 *, 28) : *(s16 *)(M2C_FIELD(ctx, u32 *, 24) + slot[25]);
            if (x) {
                base = ((flag) ? M2C_FIELD((u8 *)ctx + slot[26] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[26])) + slot[27];
                ((void (*)(u32, s32))fn)(base, -1);
            }
            state[2] = (s32)end;
            break;
        case 9:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[21]);
            next = exc_read_varint_signed(next, &slot[22]);
            next = exc_read_varint_unsigned(next, &slot[23]);
            next = exc_read_varint_unsigned(next, &slot[24]);
            fn3 = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            if (flag) { base = M2C_FIELD((u8 *)ctx + slot[21] * 4, u32 *, 28) + slot[22]; } else { base = *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[21]) + slot[22]; }
            base += slot[23] * slot[24];
            n2 = slot[23];
            while (n2 != 0) { base -= slot[24]; ((void (*)(u32, s32))fn3)(base, -1); --n2; }
            state[2] = (s32)end;
            break;
        case 10:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[20]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            x = (flag) ? M2C_FIELD((u8 *)ctx + slot[20] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[20]);
            ((void (*)(u32))fn)(x);
            state[2] = (s32)end;
            break;
        case 11:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[18]);
            next = exc_read_varint_signed(next, &slot[19]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            x = (op & 64) ? (M2C_FIELD((u8 *)ctx + slot[18] * 4, u32 *, 28) & 255) : ((u8 *)M2C_FIELD(ctx, u32 *, 24))[slot[18]];
            if (x) ((void (*)(u32))fn)(((flag) ? M2C_FIELD((u8 *)ctx + slot[19] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[19])));
            state[2] = (s32)end;
            break;
        case 12:
            if (limit == (s32)p) return;
            next = exc_read_varint_unsigned(p + 5, &slot[16]);
            state[2] = (s32)exc_read_varint_signed(next, &slot[17]);
            break;
        case 13:
            next = exc_read_varint_signed(p + 1, &slot[15]);
            x = M2C_FIELD(ctx, u32 *, 24) + slot[15];
            fn = *(u32 *)(x + 8);
            if (fn) { y = *(u32 *)x; if (M2C_FIELD(ctx, u32 *, 4) == y) M2C_FIELD(ctx, u32 *, 8) = fn; else ((void (*)(u32, s32))fn)(y, -1); }
            state[2] = (s32)next;
            break;
        case 15:
            if (limit == (s32)p) return;
            next = exc_read_varint_unsigned(p + 1, &slot[12]);
            next = exc_read_varint_unsigned(next, &slot[13]);
            next = exc_read_varint_signed(next, &slot[14]);
            state[2] = (s32)(next + slot[12] * 4);
            break;
        case 16:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[8]);
            next = exc_read_varint_signed(next, &slot[9]);
            slot[11] = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            next = exc_read_varint_signed(next + 4, &slot[10]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            ((void (*)(u32, u32))fn)(((flag) ? M2C_FIELD((u8 *)ctx + slot[8] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[8])) + slot[9], slot[11] + slot[10]);
            state[2] = (s32)end;
            break;
        case 17:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[4]);
            next = exc_read_varint_signed(next, &slot[6]);
            y = *next++;
            yf = y & 32;
            next = exc_read_varint_signed(next, &slot[5]);
            next = exc_read_varint_signed(next, &slot[7]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            x = ((flag) ? M2C_FIELD((u8 *)ctx + slot[4] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[4])) + slot[6];
            base = ((yf) ? M2C_FIELD((u8 *)ctx + slot[5] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[5])) + slot[7];
            ((void (*)(u32, u32))fn)(x, base);
            state[2] = (s32)end;
            break;
        case 18:
            flag = op & 32;
            next = exc_read_varint_signed(p + 1, &slot[1]);
            y = *next++;
            yf = y & 32;
            next = exc_read_varint_signed(next, &slot[2]);
            next = exc_read_varint_unsigned(next, &slot[3]);
            fn = next[0] | (next[1] << 8) | (next[2] << 16) | (next[3] << 24);
            end = next + 4;
            base = (flag) ? M2C_FIELD((u8 *)ctx + slot[1] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[1]);
            x = (yf) ? M2C_FIELD((u8 *)ctx + slot[2] * 4, u32 *, 28) : *(u32 *)((u8 *)M2C_FIELD(ctx, u32 *, 24) + slot[2]);
            base += x;
            n3 = u32_divmod(x, slot[3]);
            while (n3 != 0) { base -= slot[3]; ((void (*)(u32, s32))fn)(base, -1); --n3; }
            state[2] = (s32)end;
            break;
        case 19:
            state[2] = (s32)exc_read_varint_signed(p + 1, &slot[0]);
            break;
        default:
        case 0:
        case 14:
            exc_terminate();
            break;
        }
        if (op & 128) state[2] = 0;
    }
}
void func_0212113c(void) {
}

/* MSL C++ EH: walk the current frame's action stream until a catch clause (opcode 13)
   is found, skipping all other records with exc_fetch_action. The fatal/terminate
   opcodes (1, 14) and unknown records mean no handler, so return 0. On a catch,
   decode the clause's handler offset, install the catch info into the exception
   context and return the handler address.
   NOTE (same execution): no other function has this execution. Its sibling
   exc_process_actions reads the same records but dispatches type matching and
   exception-spec checks and takes the fatal exc_terminate path instead. */
void *exc_find_catch_handler(u32 *excContext, u32 *actionCtx) {
    typedef struct {
        u32 w[21];
    } WordBlock;
    u8 *exc_read_varint_signed(u8 *, u32 *);
    u32 exc_peek_action_opcode(u32 *);
    u32 exc_fetch_action(u32 *);
    u32 state[34];
    u32 catchOffset;
    u32 action;
    u8 *handler;

    state[0] = actionCtx[0];
    state[1] = actionCtx[1];
    state[2] = actionCtx[2];
    state[3] = actionCtx[3];
    state[4] = actionCtx[4];
    state[5] = actionCtx[5];

    state[6] = excContext[0];
    state[7] = excContext[1];
    state[8] = excContext[2];
    state[9] = excContext[3];
    state[10] = excContext[4];
    state[11] = excContext[5];
    state[12] = excContext[6];

    *(WordBlock *)&state[13] = *(WordBlock *)&excContext[7];

    action = exc_peek_action_opcode(state);
    for (;;) {
        switch (action) {
        default:
        case EH_OP_TERMINATE_1:
        case EH_OP_TERMINATE_14:
            return 0;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case EH_OP_EXCEPTION_SPEC:
        case 16:
        case 17:
        case 18:
            action = exc_fetch_action(state);
            break;
        case EH_OP_CATCH:
            exc_read_varint_signed((u8 *)(state[2] + 1), &catchOffset);
            handler = (u8 *)state[12] + catchOffset;
            excContext[0] = *(u32 *)(handler + 4);
            excContext[1] = *(u32 *)handler;
            excContext[2] = 0;
            excContext[3] = (u32)handler;
            return handler;
        }
    }
}

/* MSL C++ EH: opcode-15 exception-spec check. Test the thrown mangled name against
   every allowed type in the spec block and return 1 at the first match (the spec is
   satisfied), 0 if none match. No same-execution twin: the catch-type walkers read
   different records and the same_unit_ref loops use different field offsets. */
s32 exc_check_exception_spec(u8 *thrownName, void *spec) {
    s32 exc_match_type_name(u8 *, u8 *, s32 *);
    s32 match[2];
    u8 *namePtr;
    u32 i;

    namePtr = M2C_FIELD(spec, u8 **, EH_SPEC_TYPE_NAMES);
    for (i = 0; i < (u32)M2C_FIELD(spec, u32 *, EH_SPEC_TYPE_COUNT); i++) {
        match[1] = namePtr[0] | (namePtr[1] << 8) | (namePtr[2] << 16) | (namePtr[3] << 24);
        if (exc_match_type_name(thrownName, match[1], match) != 0) {
            return 1;
        }
        namePtr += 4;
    }
    return 0;
}

/* Same execution as the original: the two independent prologue moves
   (mov r2,r4 and mov r7,r0) are emitted in the opposite order here, but every
   register holds the same value at the call. No other function in this project
   has the same execution. */
void exc_setup_catch(void *arg0, s32 *arg1, void *arg2, s32 arg3) {
    void exc_unwind_actions(void *, s32 *, s32);
    void exc_resume_at_handler(void *, s32 *, s32);
    s32 a3 = arg3;
    void *a0 = arg0;
    s32 *a1 = arg1;
    s32 *tmp;

    exc_unwind_actions(a0, a1, a3);
    tmp = (s32 *)(M2C_FIELD(a0, s32 *, 24) + M2C_FIELD(arg2, s32 *, 8));
    tmp[0] = M2C_FIELD(a0, s32 *, 4);
    tmp[1] = M2C_FIELD(a0, s32 *, 0);
    tmp[2] = M2C_FIELD(a0, s32 *, 8);
    tmp[5] = a3;
    exc_resume_at_handler(a0, a1, a1[0] + M2C_FIELD(arg2, s32 *, 4));
}
