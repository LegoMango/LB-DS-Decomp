/* 21 functions from 0x02111CD4 to 0x02112CC0 (main), found by ds-decomp. */
#include "common.h"
extern void (*data_02168168[32])(u32, u32, u32);
extern const char data_021501fc[];
static inline BOOL FSi_IsDirectory(const void *f) {
    return (*(const u32 *)((const u8 *)f + 12) & 32) != 0;
}
typedef union {
    u32 raw;
    struct {
        u32 channel : 5;
        u32 flag : 1;
        u32 payload : 26;
    } bits;
} FIFOMessage;
typedef struct {
    u32 words[3];
} FSDirPos;

typedef struct {
    u32 words[2];
} FSFileID;
typedef struct {
    FSDirPos dir_id;
    u32 is_directory;
    u32 name_len;
    char name[128];
} FSDirEntry;

/* Sends one 32-bit IPC FIFO message: packs the channel, ack flag and payload,
 * refuses on a FIFO error or when TX is busy, and masks IRQs while writing the
 * send register.  Returns 0 on success, -1 on FIFO error, -2 when TX is full.
 * NOTE (same execution): the FIFO IRQ handler's ack tail repeats this send
 * sequence, but no other function has byte-identical execution to this one. */
s32 func_02111cd4(u32 channel, u32 payload, BOOL isAck) {
    s32 fs_irq_disable(void);
    s32 fs_irq_restore(void);
    FIFOMessage message;
    s32 irqState;

    message.bits.channel = channel;
    message.bits.flag = isAck;
    message.bits.payload = payload;

    if (*(volatile u16 *)REG_IPC_FIFO_CNT & IPC_FIFO_CNT_ERROR) {
        *(volatile u16 *)REG_IPC_FIFO_CNT |= IPC_FIFO_CNT_ERROR_ACK;
        return -1;
    }

    irqState = fs_irq_disable();
    if (*(volatile u16 *)REG_IPC_FIFO_CNT & IPC_FIFO_CNT_SEND_FULL) {
        ((void (*)(s32))fs_irq_restore)(irqState);
        return -2;
    }

    *(volatile u32 *)REG_IPC_FIFO_TX = message.raw;
    ((void (*)(s32))fs_irq_restore)(irqState);
    return 0;
}

/* IPC FIFO IRQ handler: drain the receive mailbox and dispatch each message to the
 * callback registered for its channel; an unhandled query (no callback and flag 0)
 * is echoed back with the flag set as an acknowledgement.  Returns once the RX
 * register is empty, or retries after clearing a FIFO error.
 * NOTE (same execution): the FIFO-send/ack tail repeats the send sequence of
 * func_02111cd4, but no other function has byte-identical execution to this one. */
void ipc_fifo_irq_handler(void) {
    s32 fs_irq_disable(void);
    s32 fs_irq_restore(void);
    FIFOMessage message;
    s32 status;
    s32 irqState;
    u32 channel;
    void (*callback)(u32, u32, u32);
    for (;;) {
        if (*(volatile u16 *)REG_IPC_FIFO_CNT & IPC_FIFO_CNT_ERROR) {
            status = -3;
            *(volatile u16 *)REG_IPC_FIFO_CNT |= IPC_FIFO_CNT_ERROR_ACK;
        } else {
            irqState = fs_irq_disable();
            if (*(volatile u16 *)REG_IPC_FIFO_CNT & IPC_FIFO_CNT_RECV_EMPTY) {
                ((s32 (*)(s32))fs_irq_restore)(irqState);
                status = -4;
            } else {
                message.raw = *(volatile u32 *)REG_IPC_FIFO_RX;
                ((s32 (*)(s32))fs_irq_restore)(irqState);
                status = 0;
            }
        }
        if (status == -4)
            return;
        if (status == -3)
            continue;
        channel = message.bits.channel;
        if (channel == IPC_FIFO_CHANNEL_SYSTEM)
            continue;
        callback = g_ipc_fifo_channel_callbacks[channel];
        if (callback) {
            callback(channel, message.bits.payload, message.bits.flag);
            continue;
        }
        if (message.bits.flag)
            continue;
        message.bits.flag = IPC_FIFO_FLAG_ACK;
        if (*(volatile u16 *)REG_IPC_FIFO_CNT & IPC_FIFO_CNT_ERROR) {
            *(volatile u16 *)REG_IPC_FIFO_CNT |= IPC_FIFO_CNT_ERROR_ACK;
        } else {
            irqState = fs_irq_disable();
            if (*(volatile u16 *)REG_IPC_FIFO_CNT & IPC_FIFO_CNT_SEND_FULL)
                ((s32 (*)(s32))fs_irq_restore)(irqState);
            else {
                *(volatile u32 *)REG_IPC_FIFO_TX = message.raw;
                ((s32 (*)(s32))fs_irq_restore)(irqState);
            }
        }
    }
}

/* Unlink a finished request node from its owning list with IRQs off, clear its
 * live/close state flags, store the completion result and wake its wait queue.
 * NOTE (same execution): the unlink / link-clear / flag-clear tail is the same
 * one archive_close_request (func_02112d54) uses before servicing the next file. */
void archive_close_file(void *arg0, s32 arg1) {
    M2C_UNK fs_wait_queue_wake_all(void *);
    s32 fs_irq_disable(void);
    s32 fs_irq_restore(void);
    s32 irqState;
    void *file = arg0;
    s32 result = arg1;
    void **next;
    void *prev;

    irqState = fs_irq_disable();
    prev = M2C_FIELD(file, void **, ARCHIVE_FILE_PREV_OFF);
    next = M2C_FIELD(file, void ***, ARCHIVE_FILE_NEXT_OFF);
    if (prev != NULL)
        M2C_FIELD(prev, void ***, ARCHIVE_FILE_NEXT_OFF) = next;
    if (next != NULL)
        *next = prev;
    M2C_FIELD(file, void **, ARCHIVE_FILE_PREV_OFF) = NULL;
    M2C_FIELD(file, void ***, ARCHIVE_FILE_NEXT_OFF) = NULL;
    M2C_FIELD(file, s32 *, ARCHIVE_FILE_STATE_OFF) &= ~ARCHIVE_FILE_CLOSED_STATE_MASK;
    M2C_FIELD(file, s32 *, ARCHIVE_FILE_RESULT_OFF) = result;
    fs_wait_queue_wake_all((u8 *)file + ARCHIVE_FILE_WAIT_OFF);
    ((void (*)(s32))fs_irq_restore)(irqState);
}

extern const u32 archive_op_handlers[9];
s32 archive_request(void *request, s32 op) {
    /*
     * Dispatch an archive operation on a request node: mark the archive with the
     * immediate-pending flag for a NOW request or the deferred-pending flag for a
     * normal one, call the archive's notify callback when this op's mask bit is
     * set (mapping results 0/1/4 to the stored result and 8 to "no handler"), then
     * fall back to the op handler table. Result 6 waits with IRQs off for the
     * immediate-pending flag to clear and takes the stored result; any other
     * result closes the file or stores the result according to the NOW flag.
     * NOTE (same execution): the IRQ-off wait loop over the immediate-pending flag
     * is the same pattern as archive_reader_read and the notify/NOW service path is
     * shared with archive_submit_request, but their dispatch differs, so no
     * function has identical execution to this one.
     */
    void fs_thread_wait(void *);
    s32 fs_irq_disable(void);
    s32 fs_irq_restore(void);
    s32 result;
    void *archive = M2C_FIELD(request, void **, 8);
    u32 opMask;
    s32 closeNow = 1;
    s32 irqState;
    s32 pending;
    s32 (*callback)(void *, s32);
    opMask = 1 << op;
    if (!(M2C_FIELD(request, u32 *, 12) & ARCHIVE_FILE_FLAG_NOW))
        closeNow = 0;
    if (closeNow)
        M2C_FIELD(archive, u32 *, 28) |= ARCHIVE_FLAG_IMMEDIATE_PENDING;
    else
        M2C_FIELD(archive, u32 *, 28) |= ARCHIVE_FLAG_DEFERRED_PENDING;
    if (!(M2C_FIELD(archive, u32 *, 88) & opMask))
        goto no_mask;
    callback = M2C_FIELD(archive, s32(**)(void *, s32), 84);
    result = callback(request, op);
    switch (result) {
    case 0:
    case 1:
    case 4:
        M2C_FIELD(request, s32 *, 20) = result;
        break;
    case 8:
        M2C_FIELD(archive, u32 *, 88) &= ~opMask;
        result = 7;
        break;
    }
    goto after_mask;
no_mask:
    result = 7;
after_mask:
    if (result == 7)
        result = ((s32 (*)(void *))archive_op_handlers[op])(request);
    if (result == 6) {
        closeNow = !!(M2C_FIELD(request, volatile u32 *, 12) & ARCHIVE_FILE_FLAG_NOW);
        if (closeNow == 0)
            goto done;
        irqState = fs_irq_disable();
        pending = !!(M2C_FIELD(archive, u32 *, 28) & ARCHIVE_FLAG_IMMEDIATE_PENDING);
        while (pending != 0) {
            fs_thread_wait((u8 *)archive + 12);
            pending = !!(M2C_FIELD(archive, u32 *, 28) & ARCHIVE_FLAG_IMMEDIATE_PENDING);
        }
        result = M2C_FIELD(request, s32 *, 20);
        ((void (*)(s32))fs_irq_restore)(irqState);
        goto done;
    }
other_result:
    closeNow = !!(M2C_FIELD(request, volatile u32 *, 12) & ARCHIVE_FILE_FLAG_NOW);
    if (closeNow == 0) {
        M2C_FIELD(archive, u32 *, 28) &= ~ARCHIVE_FLAG_DEFERRED_PENDING;
        archive_close_file(request, result);
    } else {
        M2C_FIELD(archive, u32 *, 28) &= ~ARCHIVE_FLAG_IMMEDIATE_PENDING;
        M2C_FIELD(request, s32 *, 20) = result;
    }
done:
    return result;
}

/* Case-insensitive compare of the first nameLen bytes of two archive name
 * components: 'A'..'Z' are folded down to 'a'..'z' (the same fold as in
 * archive_name_hash) before each byte is compared.  Returns the difference of
 * the first mismatching folded byte, or 0 when the names match.  No other
 * function in this file has the same execution. */
s32 archive_name_compare(const char *nameA, const char *nameB, u32 nameLen) {
    u32 i;
    u32 cA;
    u32 cB;
    for (i = 0; i < nameLen; i++) {
        cA = (u8)nameA[i] - ARCHIVE_NAME_UPPER_A;
        cB = (u8)nameB[i] - ARCHIVE_NAME_UPPER_A;
        if (cA <= ARCHIVE_NAME_UPPER_SPAN)
            cA += ARCHIVE_NAME_LOWER_A - ARCHIVE_NAME_UPPER_A;
        if (cB <= ARCHIVE_NAME_UPPER_SPAN)
            cB += ARCHIVE_NAME_LOWER_A - ARCHIVE_NAME_UPPER_A;
        if (cA != cB)
            return cA - cB;
    }
    return 0;
}

/* Issue a byte read through the archive's read callback and advance the reader's
 * running offset; a deferred result (6) is waited out with IRQs off and the
 * stored file-node result is returned.  NOTE (same execution): the IRQ-off wait
 * on ARCHIVE_FLAG_IMMEDIATE_PENDING is the same pattern as archive_request, and
 * the reader/offset read is shared with its callers func_021121fc/archive_begin_file_read_by_id,
 * but no other function has byte-identical execution to this one. */
s32 archive_reader_read(void *reader, void *dst, s32 size) {
    s32 fs_irq_disable(void);
    void fs_thread_wait(void *);
    s32 fs_irq_restore(void);
    void *archive;
    s32 (*callback)(void *, void *, s32, s32);
    s32 result;
    s32 irq;
    s32 waiting;

    archive = M2C_FIELD(reader, void **, 0);
    M2C_FIELD(archive, u32 *, 28) |= ARCHIVE_FLAG_IMMEDIATE_PENDING;
    callback = M2C_FIELD(archive, s32(**)(void *, void *, s32, s32), 80);
    result = callback(archive, dst, M2C_FIELD(reader, s32 *, 4), size);
    switch (result) {
    case 0:
    case 1:
        M2C_FIELD(archive, u32 *, 28) &= ~ARCHIVE_FLAG_IMMEDIATE_PENDING;
        break;
    case 6:
        irq = fs_irq_disable();
        waiting = !!(M2C_FIELD(archive, u32 *, 28) & ARCHIVE_FLAG_IMMEDIATE_PENDING);
        while (waiting != 0) {
            fs_thread_wait((u8 *)archive + 12);
            waiting = !!(M2C_FIELD(archive, u32 *, 28) & ARCHIVE_FLAG_IMMEDIATE_PENDING);
        }
        ((void (*)(s32))fs_irq_restore)(irq);
        result = M2C_FIELD(M2C_FIELD(archive, void **, 36), s32 *, 20);
        break;
    }
    M2C_FIELD(reader, s32 *, 4) += size;
    return result;
}

/* Queue a NOW set-directory op: mark the request immediate, seed its +48
 * ArchiveDirPos with the owning archive, the requested directory id and a zero
 * byte offset, then dispatch FS_ARCHIVE_OP_SET_DIR through archive_request.
 * NOTE (same execution): no other matched function stages an ArchiveDirPos and
 * dispatches the same op with the same flag writes, so there is no twin. */
void archive_set_dir(void *request, s16 dirId) {
    s32 archive_request(void *, s32);
    M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) = (s32)(M2C_FIELD(request, s32 *, ARCHIVE_FILE_STATE_OFF) | ARCHIVE_FILE_FLAG_NOW);
    M2C_FIELD(request, s32 *, FS_SEARCH_DIR_POS_OFF) = (s32)M2C_FIELD(request, s32 *, FS_SEARCH_ARCHIVE_OFF);
    M2C_FIELD(request, s32 *, ARCHIVE_SET_DIR_POS_OFFSET_OFF) = 0;
    M2C_FIELD(request, s16 *, ARCHIVE_SET_DIR_POS_PAD_OFF) = 0;
    M2C_FIELD(request, s16 *, ARCHIVE_SET_DIR_POS_ID_OFF) = dirId;
    archive_request(request, FS_ARCHIVE_OP_SET_DIR);
}

/* Archive dispatcher op 0: advance the request's running position (+44) by the
 * staged delta (+56), then call the archive's +72 callback with the archive,
 * the staged value (+48), the old position and the delta.
 * NOTE (same execution): archive_copy_out_advance has the identical body with the
 * callback taken from +76 instead. */
void archive_op0_advance_and_dispatch(void *request) {
    s32 position = M2C_FIELD(request, s32 *, 44);
    s32 delta = M2C_FIELD(request, s32 *, 56);
    void *archive = M2C_FIELD(request, void **, 8);
    s32 value = M2C_FIELD(request, s32 *, 48);
    M2C_FIELD(request, s32 *, 44) = position + delta;
    ((void (*)(void *, s32, s32, s32))M2C_FIELD(archive, void **, 72))(archive, value, position, delta);
}

/* Copy `count` bytes out of the archive at the descriptor's running byte offset into
 * its caller buffer through the archive's byte-copy-out callback, then advance the
 * offset by the count.  NOTE (same execution): func_021121a4 has the identical body
 * except that it dispatches the byte-copy-in callback at ARCHIVE_READ_CB_OFF; no other
 * function has byte-identical execution to this one. */
void archive_copy_out_advance(void *desc) {
    s32 offset = M2C_FIELD(desc, s32 *, ARCHIVE_COPY_DESC_OFFSET_OFF);
    s32 count = M2C_FIELD(desc, s32 *, ARCHIVE_COPY_DESC_COUNT_OFF);
    void *archive = M2C_FIELD(desc, void **, ARCHIVE_COPY_DESC_ARCHIVE_OFF);
    s32 buffer = M2C_FIELD(desc, s32 *, ARCHIVE_COPY_DESC_BUFFER_OFF);
    M2C_FIELD(desc, s32 *, ARCHIVE_COPY_DESC_OFFSET_OFF) = offset + count;
    ((void (*)(void *, s32, s32, s32))M2C_FIELD(archive, void **, ARCHIVE_WRITE_CB_OFF))(archive, buffer, offset, count);
}

/* FS directory read (op 5): same execution as the other helpers in this file.
   Best compiled form; the target's late 4095 literal is not reproducible here. */
#pragma peephole on
s32 func_021121fc(void *arg0) {
    struct M16 { u16 low : 12; u16 high : 4; };
    s32 archive_reader_read(void *, void *, s32);
    u32 sp[4];
    void *arc = *(void **)((u8 *)arg0 + 8);
    u8 *pos = (u8 *)arg0 + 48;
    s32 result;
    sp[0] = (u32)arc;
    sp[1] = *(u32 *)((u8 *)arc + 52) + (*(u16 *)(pos + 4) << 3);
    result = archive_reader_read(sp, &sp[2], 8);
    if (result == 0) {
        *(FSDirPos *)((u8 *)arg0 + 32) = *(FSDirPos *)pos;
        if (*(u16 *)(pos + 6) == 0 && *(u32 *)(pos + 8) == 0) {
            *(u16 *)((u8 *)arg0 + 38) = *(u16 *)((u8 *)sp + 12);
            *(u32 *)((u8 *)arg0 + 40) = *(u32 *)((u8 *)arc + 52) + sp[2];
            *(u32 *)((u8 *)arg0 + 44) = ((struct M16 *)((u8 *)sp + 14))->low;
        }
    }
    return result;
}
s32 archive_read_dir_entry(void *search) {
    /*
     * Op 3 of the archive dispatcher: read the next built-in directory entry into
     * the FSDirEntry scratch at search +48.  A packed header gives the name length
     * and directory flag; the name (when requested), then a directory id or a
     * running file id, are read through the shared archive reader.  The reader's
     * advanced offset is written back to search +40.
     * NOTE (same execution): no other function has identical execution; the
     * reader/offset pattern is shared with func_021121fc and archive_begin_file_read_by_id.
     */
    ArchiveReader reader;
    u16 id;
    u8 header;
    FSDirEntry *entry;
    s32 result;

    entry = M2C_FIELD(search, FSDirEntry **, FS_SEARCH_DIR_POS_OFF);
    reader.arc = M2C_FIELD(search, void **, FS_SEARCH_ARCHIVE_OFF);
    reader.offset = M2C_FIELD(search, u32 *, FS_SEARCH_DIR_OFFSET_OFF);
    result = archive_reader_read(&reader, &header, 1);
    if (result)
        return result;
    entry->name_len = header & FS_DIR_ENTRY_NAME_LEN_MASK;
    entry->is_directory = (header >> FS_DIR_ENTRY_IS_DIR_SHIFT) & 1;
    if (!entry->name_len)
        return 1;
    if (!M2C_FIELD(search, u32 *, FS_SEARCH_READ_NAME_OFF)) {
        result = archive_reader_read(&reader, (u8 *)entry + FS_DIR_ENTRY_NAME_OFF, entry->name_len);
        if (result)
            return result;
        *((u8 *)entry + FS_DIR_ENTRY_NAME_OFF + entry->name_len) = 0;
    } else
        reader.offset += entry->name_len;
    if (entry->is_directory) {
        result = archive_reader_read(&reader, &id, 2);
        if (result)
            return result;
        M2C_FIELD(entry, u32 *, FS_DIR_ENTRY_DIR_ID_OFF) = M2C_FIELD(search, u32 *, FS_SEARCH_ARCHIVE_OFF);
        M2C_FIELD(entry, u16 *, FS_DIR_ENTRY_ID_WORD_OFF) = id & FS_DIR_ENTRY_DIR_ID_MASK;
        M2C_FIELD(entry, u16 *, FS_DIR_ENTRY_DIR_ID_HIGH_OFF) = 0;
        M2C_FIELD(entry, u32 *, 8) = 0;
    } else {
        M2C_FIELD(entry, u32 *, FS_DIR_ENTRY_DIR_ID_OFF) = M2C_FIELD(search, u32 *, FS_SEARCH_ARCHIVE_OFF);
        M2C_FIELD(entry, u32 *, FS_DIR_ENTRY_ID_WORD_OFF) = M2C_FIELD(search, u16 *, FS_SEARCH_FILE_ID_OFF);
        M2C_FIELD(search, u16 *, FS_SEARCH_FILE_ID_OFF)++;
    }
    M2C_FIELD(search, u32 *, FS_SEARCH_DIR_OFFSET_OFF) = reader.offset;
    return result;
}

/* Walk a path component by component for the built-in archive: skip "." and
 * "..", match each remaining component against directory entries with a
 * case-insensitive name compare, and store the final FSFileID (or FSDirPos
 * when a directory was requested) into the request's output.  Returns 0 on
 * success and 1 on a missing component or bad path.  This is op 4 of the
 * archive request table; no other function has the same execution. */
s32 archive_resolve_path(void *search) {
    s32 archive_request(void *, s32);
    s32 archive_name_compare(const char *, const char *, u32);
    void archive_set_dir(void *, s16);
    FSDirEntry entry;
    const u8 *path = *(const u8 **)((u8 *)search + FS_SEARCH_PATH_OFF);
    s32 wantDir = *(s32 *)((u8 *)search + FS_SEARCH_WANT_DIR_OFF);
    u32 isDir;
    u32 scanning;
    s32 nameLen;
    archive_request(search, FS_ARCHIVE_OP_SET_DIR);
    if (*path) {
        do {
            nameLen = 0;
            while (scanning = ((isDir = path[nameLen]) != 0 && (isDir != '/' && isDir != '\\'))) {
                nameLen++;
            }
            if (isDir || wantDir)
                isDir = 1;
            if (!nameLen)
                return 1;
            if (*path == '.') {
                if (nameLen == 1)
                    path++;
                else if ((nameLen == 2) & (path[1] == '.')) {
                    if (*(u16 *)((u8 *)search + FS_SEARCH_DIR_VALID_OFF))
                        ((void (*)(void *, s32))archive_set_dir)(search, *(s32 *)((u8 *)search + FS_SEARCH_DIR_ID_OFF));
                    path += 2;
                } else
                    goto normal;
            } else {
            normal:
                if (nameLen > 127)
                    return 1;
                *(void **)((u8 *)search + FS_SEARCH_DIR_POS_OFF) = &entry;
                *(u32 *)((u8 *)search + FS_SEARCH_READ_NAME_OFF) = 0;
                do {
                    if (archive_request(search, FS_ARCHIVE_OP_READ_DIR) != 0)
                        return 1;
                } while (isDir != entry.is_directory || nameLen != entry.name_len || archive_name_compare((const char *)path, entry.name, nameLen) != 0);
                if (isDir) {
                    *(FSDirPos *)((u8 *)search + FS_SEARCH_DIR_POS_OFF) = entry.dir_id;
                    path += nameLen;
                    archive_request(search, FS_ARCHIVE_OP_SET_DIR);
                } else {
                    if (wantDir)
                        return 1;
                    *(FSFileID *)(*(void **)((u8 *)search + FS_SEARCH_RESULT_OFF)) = *(FSFileID *)&entry;
                    return 0;
                }
            }
        } while (*(path += (*path != 0)) != 0);
    }
    if (!wantDir)
        return 1;
    *(FSDirPos *)(*(void **)((u8 *)search + FS_SEARCH_RESULT_OFF)) = *(FSDirPos *)((u8 *)search + FS_SEARCH_ROOT_POS_OFF);
    return 0;
}

s32 func_021125a4(void *arg0) {
    void *arc;
    FSDirEntry entry;
    u8 file[72];
    u32 file_id, dir_id, i, curr_dir, len, name_pack, path_len, copy_len, path_off;
    char *buf;
    void archive_request_init_idle(void *);
    void archive_set_dir(void *, s16);
    s32 archive_request(void *, s32);
    M2C_UNK msl_memcpy(s32, M2C_UNK, M2C_UNK);
    arc=*(void **)((u8*)arg0+8);
    archive_request_init_idle(file);
    *(void **)(file+8)=*(void **)((u8*)arg0+8);
    if (((*(u32*)((u8*)arg0+12)&32) ? 1 : 0) != 0) {
      dir_id=*(u16*)((u8*)arg0+36); file_id=0x10000;
    } else {
      file_id=*(u32*)((u8*)arg0+32);
      if (*(u16*)((u8*)arg0+56)!=0) dir_id=*(u16*)((u8*)arg0+58);
      else {
        curr_dir=0; len=curr_dir; dir_id=0x10000;
        do {
          ((void (*)(void*,s32))archive_set_dir)(file,curr_dir);
          if(curr_dir==0) len=*(u32*)(file+44);
          *(void**)(file+48)=&entry; *(u32*)(file+52)=1;
          while(archive_request(file,3)==0)
            if(!entry.is_directory && *(u32*)&entry.dir_id.words[1]==file_id) {dir_id=*(u16*)(file+36);break;}
        } while(dir_id==0x10000 && ++curr_dir<len);
        if(dir_id==0x10000) {*(u16*)((u8*)arg0+56)=0;return 1;}
      }
    }
    if(*(u16*)((u8*)arg0+56)==0) {
      len=0; name_pack=*(u32*)arc;
      if(name_pack<=255) len+=1; else if(name_pack<=65280) len+=2; else len+=3;
      len+=2; if(file_id!=0x10000) len+=entry.name_len;
      curr_dir=dir_id;
      if(dir_id!=0) {
        ((void (*)(void*,s32))archive_set_dir)(file,dir_id);
        do {
          ((void (*)(void*,s32))archive_set_dir)(file,*(s32*)(file+44));
          *(void**)(file+48)=&entry; *(u32*)(file+52)=1;
          while(archive_request(file,3)==0)
            if(entry.is_directory && *(u16*)&entry.dir_id.words[1]==curr_dir){len+=entry.name_len+1;break;}
          curr_dir=*(u16*)(file+36);
        } while(curr_dir!=0);
      }
      *(u16*)((u8*)arg0+56)=len+1; *(u16*)((u8*)arg0+58)=dir_id;
    }
    buf=*(char**)((u8*)arg0+48); if(buf==0)return 0;
    path_len=*(u16*)((u8*)arg0+56); if(*(u32*)((u8*)arg0+52)<path_len)return 1;
    curr_dir=0; name_pack=*(u32*)arc;
    if(name_pack<=255)len=1; else if(name_pack<=65280)len=2; else len=3;
    msl_memcpy((s32)arc,(M2C_UNK)buf,len);
    path_off=curr_dir+len;
    msl_memcpy((s32)data_021501fc,(M2C_UNK)(buf+path_off),2);
    ((void (*)(void*,s32))archive_set_dir)(file,dir_id);
    if(file_id!=0x10000) {
      *(void**)(file+48)=&entry; *(u32*)(file+52)=0;
      while(archive_request(file,3)==0)
        if(!entry.is_directory && *(u32*)&entry.dir_id.words[1]==file_id)break;
      copy_len=entry.name_len+1;
      msl_memcpy((s32)entry.name,(M2C_UNK)(buf+path_len-copy_len),copy_len); path_len-=copy_len;
    } else {(buf+path_len)[-1]='\0';path_len-=1;}
    if(dir_id!=0) do {
      ((void (*)(void*,s32))archive_set_dir)(file,*(s32*)(file+44));
      *(void**)(file+48)=&entry; *(u32*)(file+52)=0; (buf+path_len)[-1]='/';path_len-=1;
      while(archive_request(file,3)==0)
        if(entry.is_directory && *(u16*)&entry.dir_id.words[1]==dir_id) {
          dir_id=entry.name_len;
          msl_memcpy((s32)entry.name,(M2C_UNK)((buf+path_len)-dir_id),dir_id);path_len-=dir_id;break;
        }
      dir_id=*(u16*)(file+36);
    } while(dir_id!=0);
    return 0;
}

#pragma optimization_level 3
#pragma peephole off
/* Op 6 of the archive dispatcher: begin reading a file by id.  Bounds-check the id
 * against the archive's 8-byte file table, read the (start offset, byte count) record
 * at that index into a local reader, stage the pair in the request at +48/+52 and
 * the id at +56, then chain op 7 (archive_read_range_apply) to install the range.
 * NOTE (same execution): the reader setup/offset pattern is shared with func_021121fc
 * and archive_read_dir_entry, but no other function has byte-identical execution. */
s32 archive_begin_file_read_by_id(void *request) {
    s32 archive_reader_read(void *, void *, s32);
    s32 archive_request(void *, s32);
    u32 sp[4];
    void *archive;
    u32 fileId;
    s32 result;
    u32 off;

    archive = M2C_FIELD(request, void **, ARCHIVE_REQUEST_ARCHIVE_OFF);
    fileId = M2C_FIELD(request, u32 *, ARCHIVE_READ_COUNT_OFF);
    off = fileId << 3;
    if (M2C_FIELD(archive, u32 *, ARCHIVE_FILE_TABLE_COUNT_OFF) <= (u32)(u64)(fileId << 3)) {
        return 1;
    }
    sp[0] = (u32)archive;
    sp[1] = M2C_FIELD(archive, u32 *, ARCHIVE_FILE_TABLE_BASE_OFF) + off;
    result = archive_reader_read(sp, &sp[2], ARCHIVE_FILE_TABLE_STRIDE);
    if (result != 0) {
        return result;
    }
    M2C_FIELD(request, u32 *, ARCHIVE_READ_START_OFF) = sp[2];
    M2C_FIELD(request, u32 *, ARCHIVE_READ_COUNT_OFF) = sp[3];
    M2C_FIELD(request, u32 *, ARCHIVE_READ_FILE_ID_OFF) = fileId;
    return archive_request(request, ARCHIVE_OP_SET_READ_RANGE);
}
#pragma peephole on
/* Archive dispatcher op 7: install the staged read range by copying the file id,
 * start and end prepared by archive_read_range_begin into the request's active
 * reader fields, resetting the running position to the start.  Always succeeds.
 * NOTE (same execution): no byte-identical twin; archive_read_range_begin stages
 * the very values installed here. */
s32 archive_read_range_apply(void *request) {
    M2C_FIELD(request, s32 *, ARCHIVE_READER_START_OFF) = (s32)M2C_FIELD(request, s32 *, ARCHIVE_READ_START_OFF);
    M2C_FIELD(request, s32 *, ARCHIVE_READER_POS_OFF) = (s32)M2C_FIELD(request, s32 *, ARCHIVE_READ_START_OFF);
    M2C_FIELD(request, s32 *, ARCHIVE_READER_END_OFF) = (s32)M2C_FIELD(request, s32 *, ARCHIVE_READ_END_OFF);
    M2C_FIELD(request, s32 *, ARCHIVE_READER_FILE_ID_OFF) = (s32)M2C_FIELD(request, s32 *, ARCHIVE_READ_FILE_ID_OFF);
    return 0;
}

/* Archive dispatcher op 8 handler: finishing a file read needs no archive work,
 * so the handler only reports success.  NOTE (same execution): the no-op
 * animation_instance2_d_slot_07, entity_command_save_finish and
 * entity_command_load_finish have the identical "mov r0,#0; bx lr" body. */
s32 archive_read_finish_handler(void) {
    return 0;
}

/* Pack up to ARCHIVE_NAME_MAX_LEN bytes of an archive name into a 32-bit key,
 * folding ASCII uppercase to lowercase and stopping at NUL.  The key indexes
 * the global archive registry (ARCHIVE_NAME_HASH_OFF).
 * NOTE (same execution): no other function has byte-identical execution to this one. */
s32 archive_name_hash(s32 name, s32 nameLen) {
    s32 hash;
    s32 i;
    s32 shift;
    s32 packed;
    u32 alphaIndex;
    u8 ch;

    hash = 0;
    if (nameLen <= ARCHIVE_NAME_MAX_LEN) {
        i = 0;
        if (nameLen > 0) {
            shift = 0;
        loop_3:
            ch = *(u8 *)(name + i);
            if (ch != 0) {
                alphaIndex = ch - ARCHIVE_NAME_UPPER_A;
                if (alphaIndex <= ARCHIVE_NAME_UPPER_SPAN) {
                    packed = alphaIndex + ARCHIVE_NAME_LOWER_A;
                } else {
                    packed = alphaIndex + ARCHIVE_NAME_UPPER_A;
                }
                i += 1;
                hash |= packed << shift;
                shift += 8;
                if (i < nameLen) {
                    goto loop_3;
                }
            }
        }
    }
    return hash;
}

s32 archive_default_read_cb(void *archive, void *buffer, s32 offset, u32 count) {
    M2C_UNK msl_memcpy(s32, M2C_UNK, M2C_UNK);
    /* Default archive read callback installed at ARCHIVE_READ_CB_OFF: copy `count`
     * bytes from the archive's data area at copyBase + offset into `buffer`, then
     * report success. NOTE (same execution): archive_default_write_cb is this
     * same single msl_memcpy with source and destination swapped; no other
     * function matches. */
    msl_memcpy(M2C_FIELD(archive, s32 *, ARCHIVE_COPY_BASE_OFF) + offset, buffer, count);
    return 0;
}

/* Default archive write callback installed at ARCHIVE_WRITE_CB_OFF: copy `count`
 * bytes from `buffer` into the archive's data area at copyBase + offset, then
 * report success. NOTE (same execution): archive_default_read_cb is this same single
 * msl_memcpy with source and destination swapped; no other function matches. */
s32 archive_default_write_cb(void *archive, void *buffer, s32 offset, u32 count) {
    msl_memcpy(buffer, M2C_FIELD(archive, s32 *, ARCHIVE_COPY_BASE_OFF) + offset, count);
    return 0;
}

/* Active copy callback installed on the virtual overlay archive: ignore the archive
 * handle and copy `count` bytes from `src` into `dst`, then report success.
 * NOTE (same execution): archive_default_write_cb is the same single msl_memcpy plus
 * `return 0`, with its source computed from the archive's copy base. */
s32 fs_overlay_copy_complete(M2C_UNK archive, M2C_UNK src, M2C_UNK dst, M2C_UNK count) {
    M2C_UNK msl_memcpy(M2C_UNK, M2C_UNK, M2C_UNK);
    msl_memcpy(dst, src, count);
    return 0;
}

/* Service the archive's open-file list: force-close nodes flagged for deletion, hand the
 * next open file to the caller (marking it active and firing the start notify), then finish
 * shutdown with the end notify. Same execution pattern as archive_submit_request. */
M2C_UNK *archive_service_next_file(void *archive) {
    s32 fs_wait_queue_wake_all(void *);
    s32 fs_irq_disable(void);
    s32 fs_irq_restore(void);
    void archive_request_init_idle(void *);
    u8 request[72];
    register s32 irqState;
    register M2C_UNK *file;
    M2C_UNK *node;
    M2C_UNK *nextNode;
    s32 irqState2;
    s32 forceClose;
    s32 shuttingDown;
    s32 waiting;
    s32 busy;
    s32 closeNow;
    s32 wasBusy;
    s32 shutdown2;
    s32 shouldClose;
    s32 beginService;
    irqState = fs_irq_disable();
    if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_LIST_DIRTY)
        forceClose = 1;
    else
        forceClose = 0;
    if (forceClose != 0) {
        M2C_FIELD(archive, s32 *, 28) &= ~ARCHIVE_FLAG_LIST_DIRTY;
        node = M2C_FIELD(archive, M2C_UNK **, 36);
        if (node != NULL)
            do {
                nextNode = M2C_FIELD(node, M2C_UNK **, 4);
                if (M2C_FIELD(node, s32 *, 12) & ARCHIVE_FILE_FLAG_CLOSE)
                    shouldClose = 1;
                else
                    shouldClose = 0;
                if (shouldClose != 0) {
                    if (M2C_FIELD(archive, M2C_UNK **, 36) == node)
                        M2C_FIELD(archive, M2C_UNK **, 36) = nextNode;
                    archive_close_file(node, 3);
                    if (nextNode == NULL)
                        nextNode = M2C_FIELD(archive, M2C_UNK **, 36);
                }
                node = nextNode;
            } while (nextNode != NULL);
    }
    if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_SHUTDOWN)
        shuttingDown = 1;
    else
        shuttingDown = 0;
    if (shuttingDown == 0) {
        if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_WAITING)
            waiting = 1;
        else
            waiting = 0;
        if (waiting == 0) {
            file = M2C_FIELD(archive, M2C_UNK **, 36);
            if (file != NULL) {
                if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_BUSY)
                    busy = 1;
                else
                    busy = 0;
                if (busy == 0)
                    beginService = 1;
                else
                    beginService = 0;
                if (beginService != 0)
                    M2C_FIELD(archive, s32 *, 28) |= ARCHIVE_FLAG_BUSY;
                ((void (*)(s32))fs_irq_restore)(irqState);
                if ((beginService != 0) && (M2C_FIELD(archive, s32 *, 88) & ARCHIVE_NOTIFY_MASK_START))
                    M2C_FIELD(archive, M2C_UNK(**)(M2C_UNK *, M2C_UNK), 84)(file, ARCHIVE_NOTIFY_START);
                irqState2 = fs_irq_disable();
                M2C_FIELD(file, s32 *, 12) |= ARCHIVE_FILE_FLAG_ACTIVE;
                if (M2C_FIELD(file, volatile s32 *, 12) & ARCHIVE_FILE_FLAG_NOW)
                    closeNow = 1;
                else
                    closeNow = 0;
                if (closeNow != 0) {
                    fs_wait_queue_wake_all((u8 *)file + 24);
                    ((void (*)(s32))fs_irq_restore)(irqState2);
                    return NULL;
                }
                ((void (*)(s32))fs_irq_restore)(irqState2);
                return file;
            }
        }
    }
    if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_BUSY)
        wasBusy = 1;
    else
        wasBusy = 0;
    if (wasBusy != 0) {
        M2C_FIELD(archive, s32 *, 28) &= ~ARCHIVE_FLAG_BUSY;
        if (M2C_FIELD(archive, s32 *, 88) & ARCHIVE_NOTIFY_MASK_END) {
            archive_request_init_idle((M2C_UNK *)request);
            *(void **)(request + 8) = archive;
            M2C_FIELD(archive, M2C_UNK(**)(M2C_UNK *, M2C_UNK), 84)(request, ARCHIVE_NOTIFY_END);
        }
    }
    if (M2C_FIELD(archive, volatile s32 *, 28) & ARCHIVE_FLAG_SHUTDOWN)
        shutdown2 = 1;
    else
        shutdown2 = 0;
    if (shutdown2 != 0) {
        M2C_FIELD(archive, s32 *, 28) = (M2C_FIELD(archive, s32 *, 28) & ~ARCHIVE_FLAG_SHUTDOWN) | ARCHIVE_FLAG_WAITING;
        fs_wait_queue_wake_all((u8 *)archive + 20);
    }
    ((void (*)(s32))fs_irq_restore)(irqState);
    return NULL;
}
