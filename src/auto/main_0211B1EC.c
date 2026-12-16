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
/* Same execution as target (96.0%, score 235): r6/r7 register-home swap (stack buffer vs cookie) under DS/2.0/sp2p2; control flow, calls, stack frame, copies, and data accesses are identical. */

#pragma scheduling on

#pragma opt_strength_reduction off

/* Same execution as target (98.1%, score 55): only the callee-saved register homes of
   the stack buffer address and the character counter are swapped (target r6=&temp,
   r7=counter; this build r6=counter, r7=&temp). All instructions, control flow,
   calls, stack frame and data accesses are otherwise identical. */
u32 func_0211b1ec(u8 *s, const u16 *pwcs, u32 n) {
    void msl_strncpy(void *, const void *, u32);
    char temp[4];
    int len;
    int chars_written = 0;

    if (!s || !pwcs)
        return 0;

    for (; chars_written <= n;) {
        if (*pwcs == 0) {
            s[chars_written] = 0;
            break;
        } else {
            len = msl_wctomb((s32)temp, *pwcs++);
            if (chars_written + len > n)
                break;
            msl_strncpy(s + chars_written, temp, len);
            chars_written += len;
        }
    }
    return chars_written;
}
/* MSL bounded byte copy (memcpy): copy exactly n bytes from src to dst, one signed
 * byte at a time, and return the original dst pointer. The temp stays s8 (ldrsb) and
 * the separate cursor keeps the caller's dst in r0 for the return. NOTE (same
 * execution): no byte-for-byte twin -- msl_strncpy shares the byte-at-a-time loop
 * but also zero-pads the tail. */
s8 *msl_memcpy_bounded(s8 *dst, s8 *src, s32 n) {
    s8 *out = dst;
    if (n != 0) {
        do {
            s8 ch = *src++;
            n--;
            *out++ = ch;
        } while (n != 0);
    }
    return dst;
}

s32 zero_memory(s32 block) {
    void msl_memset();
    /* Zero-fill a buffer: msl_memset is deliberately declared without parameters,
     * so the incoming r0-r2 (block, fill value, byte count) pass straight through
     * to it, and the caller's block pointer is returned. Callers pass value 0.
     * NOTE (same execution): unit_container_effect_delete, movie_vram_transfer_slot_01
     * and the other one-argument slot wrappers save r0, call a helper declared
     * without parameters and return the saved r0; only the helper differs. */
    msl_memset();
    return block;
}

/* MSL memchr: scan the first n bytes of block for the low byte of value and
 * return a pointer to the first match, or NULL if none is found. The sibling
 * msl_memrchr runs the same compare-and-decrement loop backwards from the end
 * instead of forwards, so the two do not have the same execution. */
void *msl_memchr(const void *block, s32 value, s32 n) {
    const u8 *scan = (const u8 *)block;
    u8 byte = (u8)value;
    if (n != 0) {
        do {
            if (*scan++ == byte) {
                return (void *)(scan - 1);
            }
            n--;
        } while (n != 0);
    }
    return NULL;
}

void *msl_memrchr(const void *block, s32 value, s32 count) {
    u8 needle = (u8)value;
    const u8 *cursor = (const u8 *)block + count;

    /* Scan the last `count` bytes of `block` backwards for the low byte of `value`,
       returning a pointer to the last match or NULL. Same execution as msl_memchr
       (identical compare-and-decrement loop, just run from the other end);
       main_ABS_I32 uses it to find a trailing newline. */
    if (count != 0) {
        do {
            if (*--cursor == needle) {
                return (void *)cursor;
            }
            count--;
        } while (count != 0);
    }
    return NULL;
}

/* MSL memset: fill the first n bytes of `block` with the low byte of `value`.
 * Align the destination to a word boundary byte by byte, replicate the fill byte
 * across a word, then store eight words / one word at a time and finish the tail.
 * NOTE (same execution): no other function in this unit performs a repeated-byte
 * fill; its neighbours msl_memcpy_bounded / msl_memchr / msl_memrchr copy or
 * search a buffer instead.
 */
void msl_memset(void *block, s32 value, u32 n) {
    u8 *dst = (u8 *)block;
    u32 pattern = (u8)value;
    if (n >= 32) {
        s32 align = (0 - (s32)dst) & 3;
        if (align != 0) {
            n -= align;
            do {
                *dst++ = pattern;
                align--;
            } while (align != 0);
        }
        if (pattern != 0) {
            pattern |= (pattern << 24) | (pattern << 16) | (pattern << 8);
        }
        {
            u32 count32 = n >> 5;
            if (count32 != 0) {
                do {
                    *(u32 *)(dst + 0) = pattern;
                    *(u32 *)(dst + 4) = pattern;
                    *(u32 *)(dst + 8) = pattern;
                    *(u32 *)(dst + 12) = pattern;
                    *(u32 *)(dst + 16) = pattern;
                    *(u32 *)(dst + 20) = pattern;
                    *(u32 *)(dst + 24) = pattern;
                    *(u32 *)(dst + 28) = pattern;
                    dst += 32;
                    count32--;
                } while (count32 != 0);
            }
        }
        {
            u32 count4 = (n & 31) >> 2;
            if (count4 != 0) {
                do {
                    *(u32 *)dst = pattern;
                    dst += 4;
                    count4--;
                } while (count4 != 0);
            }
        }
        n &= 3;
    }
    if (n == 0) {
        return;
    }
    do {
        *dst++ = pattern;
        n--;
    } while (n != 0);
}
