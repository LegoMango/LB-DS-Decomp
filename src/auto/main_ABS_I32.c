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

s32 abs_i32(s32 value) {
    s32 result;

    /* Return the absolute value of a signed integer. Same execution as abs_s32. */
    result = value;
    if (result < 0) {
        result = 0 - result;
    }
    return result;
}

/* Return the absolute value of a signed 32-bit integer. NOTE (same execution):
 * abs_i32 in this file is byte-identical; both negate a negative input and return
 * a non-negative input unchanged. */
s32 abs_s32(s32 value) {
    s32 result;

    result = value;
    if (result < 0) {
        result = 0 - result;
    }
    return result;
}

void assertion_failure(M2C_UNK assertion, M2C_UNK file, M2C_UNK function, s32 line) {
    M2C_UNK msl_abort();
    M2C_UNK msl_printf(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    extern M2C_UNK assertion_failure_format;

    /* Report a failed assertion with its expression, source file, function and line,
     * then abort the process. NOTE (same execution): msl_abort is the same fatal-exit
     * tail used by exc_default_terminate_handler (abort without a preceding message), and msl_printf
     * shares the guarded printf-lock skeleton with msl_raise and msl_exit. */
    msl_printf(&assertion_failure_format, assertion, file, function, line);
    msl_abort();
}

/* MSL text-mode stream hook: flush a stream's pending character buffer.
 * The library's default (C-locale) hook has nothing to flush, so this is a no-op.
 * NOTE (same execution): any other empty void function compiles to the same `bx lr`. */
void msl_flush_char_buffer(void) {
}

void msl_reset_buffer(void *file) {
    s32 buffer_size;

    /* Empty a stream's buffered-write window and restore its free capacity,
     * minus the portion already consumed by the current byte count; the byte
     * count is also saved for the next write. NOTE (same execution): no
     * byte-identical twin; msl_flush_buffer shares these buffer fields but
     * performs the actual low-level write itself. */
    M2C_FIELD(file, s32 *, MSL_FILE_BUF_END) = (s32)M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR);
    buffer_size = M2C_FIELD(file, s32 *, MSL_FILE_BUF_SIZE);
    M2C_FIELD(file, s32 *, MSL_FILE_BUF_AVAIL) = buffer_size;
    M2C_FIELD(file, s32 *, MSL_FILE_BUF_AVAIL) = (s32)(buffer_size - (M2C_FIELD(file, s32 *, MSL_FILE_POSITION) & M2C_FIELD(file, s32 *, MSL_FILE_POS_MASK)));
    M2C_FIELD(file, s32 *, MSL_FILE_SAVED_POS) = (s32)M2C_FIELD(file, s32 *, MSL_FILE_POSITION);
}

s32 msl_flush_buffer(void *file, s32 *bytes_written) {
    void msl_flush_char_buffer();
    void msl_reset_buffer(void *);
    s32 write_result;
    s32 pending_count;

    /* Flush a stdio stream's buffered bytes through its low-level writer, report the
     * number actually written via *bytes_written, advance the stream's byte count and
     * reset the buffer. Text-mode streams run the character-buffer hook first.
     * No other function is known to share this execution. */
    pending_count = M2C_FIELD(file, s32 *, MSL_FILE_BUF_END) - M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR);
    if (pending_count != 0) {
        M2C_FIELD(file, s32 *, MSL_FILE_BUF_AVAIL) = pending_count;
        if (((u32)(M2C_FIELD(file, s32 *, MSL_FILE_MODE) << MSL_MODE_BINARY_IO_SHIFT) >> 31) == 0) {
            ((void (*)(s32, void *))msl_flush_char_buffer)(M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR), file + MSL_FILE_BUF_AVAIL);
        }
        write_result = ((s32 (*)(void *, s32, void *, s32))M2C_FIELD(file, void **, MSL_FILE_IO_PROC))(M2C_FIELD(file, void **, MSL_FILE_HANDLE), M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR),
                                                                                    file + MSL_FILE_BUF_AVAIL, M2C_FIELD(file, s32 *, MSL_FILE_IO_PROC_ARG));
        if (bytes_written != NULL) {
            *bytes_written = M2C_FIELD(file, s32 *, MSL_FILE_BUF_AVAIL);
        }
        if (write_result != 0) {
            return write_result;
        }
        M2C_FIELD(file, s32 *, MSL_FILE_POSITION) = M2C_FIELD(file, s32 *, MSL_FILE_POSITION) + M2C_FIELD(file, s32 *, MSL_FILE_BUF_AVAIL);
    }
    msl_reset_buffer(file);
    return 0;
}

s32 msl_fwrite(s32 src, s32 itemSize, s32 count, void *file) {
    s32 msl_flush_buffer(void *, s32 *);
    s8 *msl_memcpy_bounded(s8 *, s8 *, s32);
    void *msl_memrchr(const void *, s32, s32);
    s32 func_0211d954(void *, s32);
    s32 u32_divmod(s32, s32);
    u32 chunkLen;
    s32 size = itemSize;
    s32 bufPtr, state, bufEnd, savedBufPtr;
    s32 cursor = src, useBuffer, bufferedMode;
    u32 remaining;
    s32 bytesWritten, newlinePtr;
    MslFile *stream = (MslFile *)file;
    u32 spaceLeft, savedBufLen;

    /* MSL fwrite: write `count` items of `itemSize` bytes from `src` to `file`.
     * Bytes are copied through the stream's buffer, flushing it when it fills
     * (or when a line-buffered stream sees a newline), and the number of whole
     * items actually written is returned. No other function is known to share
     * this execution. */
    if (func_0211d954(file, 0) == 0)
        func_0211d954(file, -1);
    remaining = size * count;
    if ((remaining == 0) || (M2C_FIELD(file, u8 *, MSL_FILE_ERROR) != 0) || stream->mode.file_kind == 0)
        return 0;
    bufferedMode = !stream->mode.binary_io || stream->mode.buffer_mode == 2 || stream->mode.buffer_mode == 1;
    state = M2C_FIELD(file, s32 *, MSL_FILE_STATE);
    useBuffer = bufferedMode;
    if ((((u32)(state << 29) >> 29) == 0) && (stream->mode.io_mode & 2)) {
        M2C_FIELD(file, s32 *, MSL_FILE_STATE) = (state & ~7) | 1;
        msl_reset_buffer(file);
    }
    if (((u32)(M2C_FIELD(file, s32 *, MSL_FILE_STATE) << 29) >> 29) != 1) {
        M2C_FIELD(file, u8 *, MSL_FILE_ERROR) = 1;
        M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = 0;
        return 0;
    }
    bytesWritten = 0;
    if (remaining != 0) {
        bufPtr = M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR);
        bufEnd = M2C_FIELD(file, s32 *, MSL_FILE_BUF_END);
        if ((bufEnd != bufPtr) || (useBuffer != 0)) {
            M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = M2C_FIELD(file, u32 *, MSL_FILE_BUF_SIZE) - (bufEnd - bufPtr);
            do {
                spaceLeft = M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL);
                newlinePtr = 0;
                chunkLen = spaceLeft;
                if (spaceLeft > remaining)
                    chunkLen = remaining;
                if ((stream->mode.buffer_mode == 1) && chunkLen != 0) {
                    newlinePtr = (s32)msl_memrchr((void *)cursor, 10, chunkLen);
                    if (newlinePtr != 0)
                        chunkLen = (newlinePtr + 1) - cursor;
                }
                if (chunkLen != 0) {
                    msl_memcpy_bounded((s8 *)M2C_FIELD(file, s32 *, MSL_FILE_BUF_END), (s8 *)cursor, chunkLen);
                    spaceLeft = chunkLen;
                    cursor += spaceLeft;
                    M2C_FIELD(file, s32 *, MSL_FILE_BUF_END) += spaceLeft;
                    bufPtr = M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL);
                    remaining -= spaceLeft;
                    M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = bufPtr - chunkLen;
                }
                if (((M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) == 0) || (newlinePtr != 0) || (stream->mode.buffer_mode == 0)) &&
                    msl_flush_buffer(file, 0) != 0) {
                    M2C_FIELD(file, u8 *, MSL_FILE_ERROR) = 1;
                    remaining = 0;
                    M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = 0;
                    break;
                }
                bytesWritten += chunkLen;
                if (remaining == 0 || useBuffer == 0)
                    break;
            } while (1);
        }
    }
    if (remaining != 0 && useBuffer == 0) {
        savedBufPtr = M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR);
        savedBufLen = M2C_FIELD(file, u32 *, MSL_FILE_BUF_SIZE);
        M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR) = cursor;
        M2C_FIELD(file, u32 *, MSL_FILE_BUF_SIZE) = remaining;
        M2C_FIELD(file, s32 *, MSL_FILE_BUF_END) = cursor + remaining;
        if (msl_flush_buffer(file, (s32 *)&chunkLen) == 0)
            bytesWritten += chunkLen;
        else {
            M2C_FIELD(file, u8 *, MSL_FILE_ERROR) = 1;
            M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = 0;
        }
        M2C_FIELD(file, s32 *, MSL_FILE_BUF_PTR) = savedBufPtr;
        M2C_FIELD(file, u32 *, MSL_FILE_BUF_SIZE) = savedBufLen;
        msl_reset_buffer(file);
        M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = 0;
    }
    if (stream->mode.buffer_mode != 2)
        M2C_FIELD(file, u32 *, MSL_FILE_BUF_AVAIL) = 0;
    return u32_divmod(bytesWritten, size);
}

s32 msl_fclose(void *file) {
    s32 msl_fclose_all(void);
    s32 msl_flush_buffer(void *, s32 *);
    MslFile *stream = (MslFile *)file;

    /* Close a stdio stream: an update stream is folded back to read mode, read
     * pushback is discarded, and a write stream is flushed and marked closed.
     * A NULL file closes every stream instead. No other function shares this
     * execution. */
    if (stream == NULL) {
        return msl_fclose_all();
    }
    if (stream->char_buffer_overflow != 0 || stream->mode.file_kind == 0) {
        return -1;
    }
    if (stream->mode.io_mode == MSL_IO_MODE_READ) {
        return 0;
    }
    if (stream->state.io_state >= MSL_IO_UPDATE) {
        stream->state.io_state = MSL_IO_READ;
    }
    if (stream->state.io_state == MSL_IO_READ) {
        stream->buffer_pos = 0;
    }
    if (stream->state.io_state != MSL_IO_WRITE) {
        stream->state.io_state = MSL_IO_CLOSED;
        return 0;
    }
    if (msl_flush_buffer(stream, NULL) != 0) {
        stream->char_buffer_overflow = 1;
        stream->buffer_pos = 0;
        return -1;
    }
    stream->state.io_state = MSL_IO_CLOSED;
    stream->buffer_size = 0;
    stream->buffer_pos = 0;
    return 0;
}

s32 msl_mbtowc_single_byte(s16 *wide, u8 *src, s32 maxBytes) {
    /* MSL C-locale mbtowc entry: decode the multibyte character at `src` (with room
     * for at most `maxBytes` bytes) into the s16 wide char at `wide`. A NULL source
     * yields 0, a zero byte budget yields -1, a NUL byte yields 0, and any other
     * byte is sign-extended into *wide and reported as one byte consumed.
     * NOTE (same execution): no byte-identical twin; the paired single-byte wctomb
     * entry msl_wctomb_single_byte shares the write-then-return-1 shape but encodes a wide
     * char instead of decoding a byte. */
    if (src == NULL) {
        return 0;
    }
    if (maxBytes == 0) {
        return -1;
    }
    if (wide != NULL) {
        *wide = (s16)*src;
    }
    if ((s8)*src == 0) {
        return 0;
    }
    return 1;
}

s32 msl_wctomb_single_byte(s8 *mbchar, s8 wchar) {
    /* MSL C-locale wctomb hook: with no destination buffer, just report the state
       (0 bytes needed); otherwise store the single-byte wide char into *mbchar and
       return the byte count (1).
       NOTE (same execution): no byte-identical twin; the paired msl_mbtowc_single_byte
       shares the write-then-return-1 shape but decodes a multibyte byte into a wide
       char instead of encoding one. */
    if (mbchar == NULL) {
        return 0;
    }
    *mbchar = wchar;
    return 1;
}

/* Forward wctomb to the current MSL locale's converter: the C-locale record is
 * entry 2 of g_msl_locale_converter_table and holds its wctomb hook at +4.
 * NOTE (same execution): no byte-identical twin; msl_mbtowc_single_byte is the
 * paired decoder reached through the same record's +0 hook. */
s32 msl_wctomb(M2C_UNK mbchar, M2C_UNK wchar) {
    extern M2C_UNK g_msl_locale_converter_table;

    /* Encode a wide character into a multibyte buffer through the wctomb entry
     * (+4) of the active locale's conversion vector (conversion state +8).
     * NOTE (same execution): msl_wctomb_single_byte is the C-locale entry the
     * default vector uses; no other dispatcher shares this execution. */
    return ((s32 (*)(M2C_UNK, M2C_UNK))M2C_FIELD(M2C_FIELD(&g_msl_locale_converter_table, MslCvtVector **, 8), M2C_UNK(**)(M2C_UNK, M2C_UNK), 4))(mbchar, wchar);
}
