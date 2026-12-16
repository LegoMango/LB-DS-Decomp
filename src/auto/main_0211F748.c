/* 18 functions from 0x0211F748 to 0x0212050C (main), found by ds-decomp. */
#include "common.h"

u32 CLZ(u32 val);
s32 fx_softfloat_mul_bits(u32 arg0, u32 arg1) {
}

u32 func_0211f934(u32 a, u32 b) {
}

u64 func_0211fbac(u32 a, u32 b, u32 c, u32 d) {
}

s32 msl_ll_div(s32 arg0, volatile unsigned short arg1, s32 arg2, s32 arg3) {
    s32 func_0211ffc8(s32, s32);
    s32 result;
    if ((arg3 | arg2) != 0) {
        result = 0;
    } else {
        result = 1;
        if ((arg1 | (arg3 & 255)) == 0) {
            func_0211ffc8(arg0, arg2);
            ;
        }
    }
    return arg2 != 0;
}

s64 s32_divmod(s32 a, s32 b) {
}

u64 u32_divmod(u32 dividend, u32 divisor) {
}

/* MSL console initialisation hook (console_init): this build's semihosting
 * console needs no setup, so the hook is empty and compiles to a bare return.
 * SAME EXECUTION: byte-identical to every other empty void function in the game
 * (msl_init_user, assert_site_hook, callback_entry_nullsub). */
void func_021201a4(void) {
}

s32 func_021201a8(M2C_UNK arg0) {
    return 3;
}

u32 func_021201bc(void) {
    return 7;
}

s32 func_021201d0(void) {
    return 24;
}

/* Read up to *capacity bytes from the semihosting console into `buffer`, stopping at
   CR or LF and replacing *capacity with the number of bytes stored (including the
    terminator). NOTE (same execution): console_write_bytes walks the same buffer with
 the same capacity word but writes each byte out instead, so it is not a twin. */
s32 console_read_line(void *unused, u8 *buffer, u32 *capacity) {
    u32 console_read_char(void);
    u32 i;
    u32 limit = *capacity;
    for (i = 0; i < limit; i++) {
        u32 byte = console_read_char();
        u32 ch = byte & 255;
        buffer[i] = (u8)byte;
        if (ch == CONSOLE_CR || ch == CONSOLE_LF) {
            *capacity = i + 1;
            break;
        }
    }
    return 0;
}

/* Write the first *capacity bytes of `buffer` to the semihosting console through
   console_write_char (SYS_WRITEC), ignoring the unused first argument. NOTE (same
   execution): console_read_line walks the same buffer with the same capacity word
   but reads a line into it instead of writing each byte, so it is not a twin. */
s32 console_write_bytes(void *unused, u8 *buffer, u32 *capacity) {
    M2C_UNK console_write_char(s32);
    u32 i = 0;
    u32 limit = *capacity;
    while (i < limit) {
        console_write_char((s32)(buffer + i));
        i++;
    }
    return 0;
}

/* Close procedure of an MSL console FILE stream (stored at +68 of the FILE,
   after the console_read_line / console_write_bytes read and write procs at
   +60 / +64). The semihosting console has no device to close, so it ignores
   the stream and reports success. No other function has this body. */
s32 func_02120264(void *file) {
    return 0;
}

#pragma scheduling off
/* Decode a signed 1..4 byte LEB128-style varint from the byte stream `stream`,
   write it to *out and return a pointer just past the bytes consumed. The low
   bits of the leading byte are continuation flags; its remaining bits (and the
   following bytes) hold the value's magnitude, sign-extended on the right.
   NOTE (same execution): exc_read_varint_unsigned decodes the same varint with
   u8 loads / logical shifts; this one uses an s8 load / arithmetic shifts. */
void *exc_read_varint_signed(void *stream, s32 *out) {
    s8 lead;
    u8 byte1;
    u8 byte2;

    lead = M2C_FIELD(stream, s8 *, 0);
    if ((lead & 1) == 0) {
        *out = lead >> 1;
        return stream + 1;
    }
    byte1 = M2C_FIELD(stream, u8 *, 1);
    if ((lead & 2) == 0) {
        *out = ((lead >> 2) << 8) | byte1;
        return stream + 2;
    }
    byte2 = M2C_FIELD(stream, u8 *, 2);
    if ((lead & 4) == 0) {
        *out = ((lead >> 3) << 16) | ((u32)byte1 << 8) | byte2;
        return stream + 3;
    }
    *out = ((lead >> 3) << 24) | ((u32)byte1 << 16) | ((u32)byte2 << 8) | M2C_FIELD(stream, u8 *, 3);
    return stream + 4;
}
#pragma scheduling reset
/* Decode an unsigned 1..4 byte LEB128-style varint from the byte stream `stream`,
   write it to *out and return a pointer just past the bytes consumed. The low bits
   of the leading byte are continuation flags; its remaining bits (and the following
   bytes) hold the value, assembled with logical shifts.
   NOTE (same execution): exc_read_varint_signed decodes the same varint with an s8
   load / arithmetic shifts; this is the u8 / logical-shift twin and has no
   byte-identical sibling. */
void *exc_read_varint_unsigned(void *stream, u32 *out) {
    u32 lead;
    u8 byte1;
    u8 byte2;

    lead = M2C_FIELD(stream, u8 *, 0);
    if ((lead & 1) == 0) {
        *out = lead >> 1;
        return stream + 1;
    }
    byte1 = M2C_FIELD(stream, u8 *, 1);
    if ((lead & 2) == 0) {
        *out = ((lead >> 2) << 8) | byte1;
        return stream + 2;
    }
    byte2 = M2C_FIELD(stream, u8 *, 2);
    if ((lead & 4) == 0) {
        *out = ((lead >> 3) << 16) | ((u32)byte1 << 8) | byte2;
        return stream + 3;
    }
    *out = ((lead >> 3) << 24) | ((u32)byte1 << 16) | ((u32)byte2 << 8) | M2C_FIELD(stream, u8 *, 3);
    return stream + 4;
}

/* Binary-search the ARM exception-region table for the entry whose range covers `pc`:
 * each EHRegionEntry spans EH_REGION_ENTRY_SIZE bytes and is a hit when pc lies in
 * [functionStart, functionStart + length). Returns that entry or NULL. The table
 * locator exc_find_exception_table has no same-execution twin. */
void *exc_find_eh_region(void *regionTable, s32 regionCount, u32 pc) {
    s32 mid;
    s32 lo = 0;
    s32 hi = regionCount - 1;
    u8 *region;
    u32 regionStart;

    if (hi >= 0) {
        do {
            mid = (lo + hi) >> 1;
            region = (u8 *)regionTable + mid * EH_REGION_ENTRY_SIZE;
            regionStart = *(u32 *)region;
            if (pc < regionStart) {
                hi = mid - 1;
            } else if (pc > regionStart + (*(u32 *)(region + EH_REGION_LENGTH_OFFSET) & ~EH_REGION_INLINE_FLAG)) {
                lo = mid + 1;
            } else {
                return region;
            }
        } while (lo <= hi);
    }
    return NULL;
}

/* Locate the ARM EH region covering the resume PC and point the unwind control
   block at its action stream and the first action record whose call-site range
   contains the PC. Same execution as the region lookup in exc_fetch_action:
   exc_skip_action_stream_header shares its header reads with
   exc_setup_action_stream, and exc_read_varint_unsigned/signed decode the same
   varint. */
void exc_setup_unwind_table(s32 pc, void *arg1) {
    s32 exc_find_exception_table(void *, s32);
    void *exc_skip_action_stream_header(void *);
    EHUnwindControl *ucb = (EHUnwindControl *)arg1;
    EHRegionEntry *region;
    s32 actionsLen;
    s32 siteLen;
    s32 actionOff;
    s32 tableStart;
    s32 tableEnd;
    void *afterLen;
    void *p;
    u32 rangeEnd;
    u32 pcOffset;
    u32 rangeStart;
    void *stream;

    ucb->actionStream = NULL;
    ucb->actionRecord = NULL;
    if (exc_find_exception_table(ucb, pc) == 0) {
        return;
    }
    tableStart = M2C_FIELD(ucb, s32 *, EH_UCB_TABLE_START);
    tableEnd = M2C_FIELD(ucb, s32 *, EH_UCB_TABLE_END);
    region = (EHRegionEntry *)exc_find_eh_region((void *)tableStart, (tableEnd - tableStart) / EH_REGION_ENTRY_SIZE, pc);
    if (region == NULL) {
        return;
    }
    if (region->lengthFlags & EH_REGION_INLINE_FLAG) {
        stream = &region->actionStream;
    } else {
        stream = region->actionStream;
    }
    ucb->actionStream = stream;
    ucb->regionStart = (s32)region->functionStart;
    pcOffset = (u32)pc - (u32)region->functionStart;
    p = exc_skip_action_stream_header(ucb->actionStream);
    rangeStart = 0;
loop_8:
    afterLen = exc_read_varint_unsigned(p, (u32 *)&actionsLen);
    if (actionsLen == 0) {
        return;
    }
    p = exc_read_varint_unsigned(exc_read_varint_unsigned(afterLen, (u32 *)&siteLen), (u32 *)&actionOff);
    rangeEnd = rangeStart + actionsLen;
    if (pcOffset < rangeEnd) {
        return;
    }
    rangeStart = rangeEnd + siteLen;
    if (pcOffset <= rangeStart) {
        ucb->actionRecord = (void *)(ucb->actionStream + actionOff);
        return;
    }
    goto loop_8;
}

s32 exc_peek_action_opcode(void *arg0) {
    EHUnwindControl *ucb = (EHUnwindControl *)arg0;
    u8 *actionRecord;
    s32 opcode;

    actionRecord = ucb->actionRecord;
    if (actionRecord != NULL) {
        opcode = *actionRecord & EH_ACTION_OPCODE_MASK;
    } else {
        opcode = 0;
    }
    return opcode & 255;
}
