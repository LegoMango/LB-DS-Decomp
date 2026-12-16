/* 17 functions from 0x0211CBDC to 0x0211DACC (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_stdout_file;
extern M2C_UNK g_printf_mutex;
extern M2C_UNK g_msl_thread_state;
extern M2C_UNK g_mutex_owners;
extern M2C_UNK g_mutex_recursion_counts;

s32 msl_printf_put(s32 fileAddr, M2C_UNK src, s32 count) {
    s32 msl_fwrite(M2C_UNK, M2C_UNK, s32, s32);
    s32 result;

    /* Formatter put callback for printf: write `count` bytes from `src` to the stream
       at `fileAddr` (one byte per item) and return the stream address only if all of
       them were written, otherwise 0. NOTE (same execution): msl_buffer_put is the
       other put callback passed to msl_formatter; both take the same (state, src,
       count) arguments and differ only in the sink they write to. */
    result = fileAddr;
    if (count != msl_fwrite(src, 1, count, result)) {
        result = 0;
    }
    return result;
}

/* Formatter write callback that appends formatted bytes into a growable buffer.
 * `state` is the 12-byte block (base at +0, capacity at +4, written at +8) set
 * up by msl_vsnprintf: copy at most `count` bytes from `src`, clamped to the
 * space left in the buffer, then advance the written count.
 * NOTE (same execution): msl_printf_put is the stdout/fwrite sibling -- both
 * are put callbacks handed to the same msl_formatter, differing only in the
 * sink they write to. */
s32 msl_buffer_put(void *state, M2C_UNK src, s32 count) {
    M2C_UNK msl_memcpy_bounded(s32, M2C_UNK, s32);
    s32 written;
    s32 toWrite;
    u32 limit;

    written = M2C_FIELD(state, s32 *, MSL_BUFFER_STATE_WRITTEN_OFF);
    toWrite = count;
    limit = M2C_FIELD(state, u32 *, MSL_BUFFER_STATE_LIMIT_OFF);
    if ((u32)(written + toWrite) > limit) {
        toWrite = limit - written;
    }
    msl_memcpy_bounded(M2C_FIELD(state, s32 *, MSL_BUFFER_STATE_BASE_OFF) + written, src, toWrite);
    M2C_FIELD(state, s32 *, MSL_BUFFER_STATE_WRITTEN_OFF) = (s32)(M2C_FIELD(state, s32 *, MSL_BUFFER_STATE_WRITTEN_OFF) + toWrite);
    return 1;
}

/* printf entry point: reject a wide-oriented stdout, then format to stdout under
 * the recursive stdout mutex (acquire, record the owning thread id, initialise or
 * bump the recursion count), run the formatter with the fwrite callback, and drop
 * the mutex when the count returns to zero.  The format string arrives in `format`
 * and the variadic list is taken from the word just above it on the stack.
 * NOTE (same execution): the acquire/owner/reentrancy/release skeleton is shared
 * with msl_raise and msl_exit (near-identical siblings, not byte-identical twins). */
u32 msl_printf(volatile s32 format, s32 arg1, s32 arg2, s32 arg3) {
    s32 mutex_trylock(void *);
    void mutex_lock(void *);
    void mutex_unlock(void *);
    u32 msl_formatter();
    u32 result;
    s32 newCount;
    s32 recursionCount;
    if (msl_fwide((u32 *)&g_stdout_file, -1) >= 0)
        return -1;
    if (mutex_trylock(&g_printf_mutex) == 0) {
        M2C_FIELD(&g_mutex_owners, s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) = M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, MSL_THREAD_ID_OFF);
        M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) = 1;
    } else if (M2C_FIELD(&g_mutex_owners, s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) == M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, MSL_THREAD_ID_OFF)) {
        recursionCount = M2C_FIELD(&g_mutex_recursion_counts, volatile s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) + 1;
        M2C_FIELD(&g_mutex_recursion_counts, volatile s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) = recursionCount;
    } else {
        mutex_lock(&g_printf_mutex);
        M2C_FIELD(&g_mutex_owners, s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) = M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, MSL_THREAD_ID_OFF);
        M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_PRINTF_MUTEX_STATE_SLOT) = 1;
    }
    result = msl_formatter(msl_printf_put, &g_stdout_file, (void *)format, (void *)(((u32)&format & ~3) + 4));
    newCount = --M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_PRINTF_MUTEX_STATE_SLOT);
    if (newCount == 0)
        mutex_unlock(&g_printf_mutex);
    return result;
}

/* Format into `buffer` (at most `capacity` bytes) through the shared MSL
 * formatter, then NUL-terminate at index min(result, capacity-1); a NULL
 * buffer only measures the required length.  NOTE (same execution):
 * msl_vsprintf and text_format (sprintf) call this with capacity -1, differing
 * only in how they package their arguments. */
u32 msl_vsnprintf(void *buffer, u32 capacity, void *format, void *argList) {
    u32 msl_formatter();
    s32 msl_buffer_put();
    struct {
        void *base;
        u32 limit;
        s32 written;
    } putState;
    u32 result;

    putState.base = buffer;
    putState.limit = capacity;
    putState.written = 0;
    result = msl_formatter(msl_buffer_put, &putState, format, argList);
    if (buffer == NULL) {
        return result;
    }
    if (result < capacity) {
        ((u8 *)buffer)[result] = 0;
    } else if (capacity != 0) {
        *((u8 *)buffer + capacity - 1) = 0;
    }
    return result;
}

/* MSL vsprintf: format `format` using the explicit `args` va_list into `buffer`
 * with unbounded capacity (msl_vsnprintf with capacity -1).  NOTE (same
 * execution): text_format (sprintf) takes its variadic list from the stack and
 * tail-calls msl_vsnprintf with the same -1 capacity, so it runs this identical
 * formatting path; only the argument packaging differs. */
void msl_vsprintf(void *buffer, void *format, void *args) {
    msl_vsnprintf((void *)buffer, -1, (void *)format, (void *)args);
}

/* Format `format` and its variadic arguments into `dst` with unbounded capacity:
 * take the argument list from the word just above the format string on the stack
 * and forward it to msl_vsnprintf.  NOTE (same execution): msl_vsprintf tail-calls
 * the same msl_vsnprintf with capacity -1 from an explicit argument list, so it
 * runs this identical formatting path and differs only in argument packaging. */
void text_format(void *dst, void *format, ...) {
    u32 *args;
    args = (u32 *)(((u32)&format & ~3) + 4);
    msl_vsnprintf(dst, -1, format, args);
}

/* Raise a signal (1..7): snapshot and clear its one-shot disposition under the
 * recursive signal mutex, release the mutex, then invoke a registered handler
 * (or route the default disposition through msl_signal_exit).  Same execution
 * skeleton as msl_exit and msl_printf, which guard their payload with
 * the same acquire/owner/reentrancy/release sequence. */
s32 msl_raise(s32 signal) {
    void mutex_lock(void *);
    void mutex_unlock(void *);
    s32 mutex_trylock(void *);
    void msl_signal_exit(M2C_UNK);
    extern M2C_UNK g_msl_thread_state, g_mutex_owners, g_mutex_recursion_counts, g_signal_mutex;
    extern u32 g_signal_handlers[MSL_SIGNAL_COUNT];
    u32 handler;
    s32 count, prevCount, index;

    if (signal < MSL_SIG_MIN || signal > MSL_SIGNAL_COUNT)
        return -1;
    if (mutex_trylock(&g_signal_mutex) == 0) {
        M2C_FIELD(&g_mutex_owners, s32 *, MSL_MUTEX_STATE_SLOT) = M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, 108);
        M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_MUTEX_STATE_SLOT) = 1;
    } else if (M2C_FIELD(&g_mutex_owners, s32 *, MSL_MUTEX_STATE_SLOT) == M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, 108)) {
        count = M2C_FIELD(&g_mutex_recursion_counts, volatile s32 *, MSL_MUTEX_STATE_SLOT) + 1;
        M2C_FIELD(&g_mutex_recursion_counts, volatile s32 *, MSL_MUTEX_STATE_SLOT) = count;
    } else {
        mutex_lock(&g_signal_mutex);
        M2C_FIELD(&g_mutex_owners, s32 *, MSL_MUTEX_STATE_SLOT) = M2C_FIELD(M2C_FIELD(&g_msl_thread_state, void **, 4), s32 *, 108);
        M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_MUTEX_STATE_SLOT) = 1;
    }
    index = signal - MSL_SIG_MIN;
    handler = g_signal_handlers[index];
    if (handler != MSL_SIG_IGN)
        g_signal_handlers[index] = MSL_SIG_DFL;
    prevCount = M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_MUTEX_STATE_SLOT) - 1;
    M2C_FIELD(&g_mutex_recursion_counts, s32 *, MSL_MUTEX_STATE_SLOT) = prevCount;
    if (prevCount == 0)
        mutex_unlock(&g_signal_mutex);
    if (handler == MSL_SIG_IGN || (handler == MSL_SIG_DFL && signal == MSL_SIG_ABORT))
        return 0;
    if (handler == MSL_SIG_DFL)
        msl_signal_exit(0);
    ((void (*)(s32))handler)(signal);
    return 0;
}

/* MSL strlen: return the number of bytes before the NUL terminator of `str`.
 * NOTE (same execution): the post-increment/NUL-test byte scan is the one
 * msl_strchr also uses; that one compares each byte against a target character
 * before advancing. */
s32 msl_strlen(s8 *str) {
    s32 length;
    s8 *cursor;
    s8 ch;

    cursor = str;
    length = -1;
    do {
        ch = *cursor;
        cursor += 1;
        length += 1;
    } while (ch != 0);
    return length;
}

/* MSL strncpy: copy at most n bytes from src into dst; as soon as a NUL byte is
 * copied, zero-fill the remaining bytes up to n. Returns no useful value.
 * NOTE (same execution): msl_memcpy_bounded is the plain bounded byte-copy (memcpy)
 * sibling and msl_strncmp the bounded compare (strncmp) sibling in this file;
 * they share the same byte-at-a-time loop skeleton but do not zero-pad. */
s32 msl_strncpy(s8 *dst, s8 *src, s32 n) {
    s8 *out = dst;
    if (n != 0) {
        do {
            s8 ch = *src++;
            s8 *copied = out;
            *out++ = ch;
            if (*copied == 0) {
                n--;
                if (n == 0) {
                    return;
                }
                do {
                    *out++ = 0;
                    n--;
                } while (n != 0);
                return;
            }
            n--;
        } while (n != 0);
    }
}

/* Compare two NUL-terminated mangled type-name strings for the C++ EH runtime:
 * after aligning both cursors to a word boundary, compare whole 32-bit words
 * (using the haszero bit trick to spot a terminator), then a byte-at-a-time
 * tail.  Returns str1[c] - str2[c] at the first differing byte, or 0 if equal.
 * NOTE (same execution): the byte-tail also appears in msl_strncmp; this
 * name-string identity test is shared by exc_type_info_equal and exc_search_catch_types. */
s32 exc_strcmp(u8 *str1, u8 *str2) {
    u8 *p1;
    u8 *p2;
    u32 c1;
    s32 diff;
    s32 align;
    u32 c2;
    p1 = str1;
    p2 = str2;
    c1 = *p1;
    diff = c1 - *p2;
    if (diff != 0)
        return diff;
    align = (s32)p1 & 3;
    if (((s32)p2 & 3) == align) {
        if (align != 0) {
            if (c1 == 0)
                return 0;
            align = 3 - align;
            if (align != 0) {
            loop_7:
                p1 += 1;
                c1 = *p1;
                p2 += 1;
                diff = c1 - *p2;
                if (diff != 0)
                    return diff;
                if (c1 == 0)
                    return 0;
                align -= 1;
                if (align == 0)
                    goto block_12;
                goto loop_7;
            }
        block_12:
            p1 += 1;
            p2 += 1;
        }
        c1 = *(u32 *)p1;
        c2 = *(u32 *)p2;
        if (!((c1 + STRCMP_HASZERO_BIAS) & ~c1 & STRCMP_HASZERO_MASK)) {
            if (c1 == c2) {
            loop_15:
                p1 += 4;
                p2 += 4;
                c1 = *(u32 *)p1;
                c2 = *(u32 *)p2;
                if (!((c1 + STRCMP_HASZERO_BIAS) & STRCMP_HASZERO_MASK)) {
                    if (c1 != c2)
                        goto block_17;
                    goto loop_15;
                }
                goto block_18;
            }
        block_17:
            p1 -= 1;
            p2 -= 1;
            goto check;
        }
    block_18:
        c1 = *p1;
        diff = c1 - *p2;
        if (diff != 0)
            return diff;
    check:
        if (c1 == 0)
            return 0;
    } else
        goto check;
loop_22:
    p1 += 1;
    c1 = *p1;
    p2 += 1;
    diff = c1 - *p2;
    if (diff != 0)
        return diff;
    if (c1 == 0)
        return 0;
    goto loop_22;
}

/* MSL strncmp: compare at most maxBytes bytes of s1 and s2; return the signed
 * difference of the first differing byte, or 0 if they match up to that limit
 * or a NUL byte ends the strings.  Same execution as exc_strcmp's byte tail
 * (its word-at-a-time sibling) and msl_strncpy's bounded byte loop; callers use
 * this to match short fixed-length tags such as world-load chunk ids. */
s32 msl_strncmp(const u8 *s1, const u8 *s2, s32 maxBytes) {
    if (maxBytes != 0) {
        do {
            u8 s2Char = *s2++;
            u8 s1Char = *s1++;
            if (s1Char != s2Char) {
                return s1Char - s2Char;
            }
            if (s1Char == 0) {
                break;
            }
        } while (--maxBytes != 0);
    }
    return 0;
}

/* MSL strchr: return a pointer to the first occurrence of ch in the
 * NUL-terminated string str, or NULL if absent; searching for '\0' returns the
 * terminator itself.  Used by the formatter to find '%' in a format string.
 * NOTE (same execution): the post-increment/NUL-test byte scan is the one
 * msl_strlen also uses; this one compares each byte against ch before advancing. */
s8 *msl_strchr(const s8 *str, s32 ch) {
    s8 c = (s8)ch;
    s8 cur;
    while ((cur = *str++) != 0) {
        if (cur == c) {
            return (s8 *)(str - 1);
        }
    }
    if (c != 0) {
        return NULL;
    }
    return (s8 *)(str - 1);
}
