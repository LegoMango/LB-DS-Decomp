/* Item archive: opening and table loading, the definition-table lookups, item
 * data reads and handles, and the HUD sound manager built on managed objects. */
#include "common.h"

/* A packed part-descriptor word from the item archive's part table: `id` holds
 * the low 24 bits (ITEM_PART_ID_MASK); `flags` holds the high byte, whose bit 0
 * is ITEM_PART_FLAG_EFFECTS.  The 24/8 bitfield split is deliberate: it makes
 * MWCC isolate the id with lsl #8 / lsr #8 instead of a bic. */
typedef struct {
    unsigned int id : 24;
    unsigned int flags : 8;
} ItemPartDescriptor;

/* Opens the item archive named by `path`: clears the cached table pointers and
 * chunk limit, resolves the file and starts a header read, loads the three tables
 * into `tableStore`, then publishes the object as g_item_archive.  Returns 1 on
 * success, 0 on failure.
 * NOTE (same execution): archive_read_file_by_path resolves a path and starts a
 * read with the same two helpers, but does not open an item archive or cache its tables. */
s32 item_archive_open(void *archiveObj, void *path, s32 tableStore, s32 readOptionalTable) {
    u8 *archive = (u8 *)archiveObj;
    s32 archive_find_file_by_path(void *, void *);
    s32 archive_begin_file_read(void *, ArchiveFileRef);
    extern M2C_UNK g_item_archive;
    *(s32 *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT) = 0;
    *(s32 *)(archive + ITEM_ARCHIVE_TABLE_B_SLOT) = 0;
    *(s32 *)(archive + ITEM_ARCHIVE_TABLE_C_SLOT) = 0;
    *(s32 *)(archive + ITEM_ARCHIVE_CHUNK_LIMIT) = 0;
    if (!archive_find_file_by_path(archive + ITEM_ARCHIVE_FILE_REF_OFF, path)) return 0;
    archive_request_init_idle(archive + ITEM_ARCHIVE_READER_OFF);
    if (!archive_begin_file_read(archive + ITEM_ARCHIVE_READER_OFF, *(ArchiveFileRef *)(archive + ITEM_ARCHIVE_FILE_REF_OFF))) return 0;
    *(s32 *)(archive + ITEM_ARCHIVE_OPEN_FLAG) = 1;
    if (archive_read_tables(archive, tableStore, readOptionalTable) == 0) return 0;
    *(void **)&g_item_archive = archive;
    return 1;
}

/* Read an item archive's three tables into fresh containers: validate the
 * reader, load the 48-byte header, then seek to and read each table in turn,
 * failing if any allocation or read comes up short.  The third table is only
 * loaded when requested and the archive declares it. */
s32 archive_read_tables(void *archive, s32 *tableStore, s32 readOptionalTable) {
    void *managed_object_alloc(s32 *, s32, s32, s32, s32);
    void item_archive_table_a_release();
    void item_archive_table_b_release();
    void item_archive_table_c_release();
    s32 archive_read_sync(void *, void *, s32);
    s32 archive_reader_seek(void *, s32, s32);
    void *newTable;
    s32 bytesRead;

    if (archive_reader_seek((u8 *)archive + ITEM_ARCHIVE_READER_OFF, 0, 0) == 0) {
        return 0;
    }
    if (archive_read_sync((u8 *)archive + ITEM_ARCHIVE_READER_OFF, archive, ITEM_ARCHIVE_HEADER_SIZE) != ITEM_ARCHIVE_HEADER_SIZE) {
        return 0;
    }
    if (tableStore != 0) {
        newTable = managed_object_alloc(tableStore, M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_A_SIZE), (s32)item_archive_table_a_release, (s32)archive, 0);
        M2C_FIELD(archive, void **, ITEM_ARCHIVE_TABLE_A_SLOT) = newTable;
        if (newTable == NULL) {
            return 0;
        }
        if (archive_reader_seek((u8 *)archive + ITEM_ARCHIVE_READER_OFF, M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_A_OFF), 0) == 0) {
            return 0;
        }
        bytesRead = archive_read_sync((u8 *)archive + ITEM_ARCHIVE_READER_OFF, M2C_FIELD(archive, void **, ITEM_ARCHIVE_TABLE_A_SLOT), M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_A_SIZE));
        if (bytesRead != M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_A_SIZE)) {
            return 0;
        }

        newTable = managed_object_alloc(tableStore, M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_B_SIZE), (s32)item_archive_table_b_release, (s32)archive, 0);
        M2C_FIELD(archive, void **, ITEM_ARCHIVE_TABLE_B_SLOT) = newTable;
        if (newTable == NULL) {
            return 0;
        }
        if (archive_reader_seek((u8 *)archive + ITEM_ARCHIVE_READER_OFF, M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_B_OFF), 0) == 0) {
            return 0;
        }
        bytesRead = archive_read_sync((u8 *)archive + ITEM_ARCHIVE_READER_OFF, M2C_FIELD(archive, void **, ITEM_ARCHIVE_TABLE_B_SLOT), M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_B_SIZE));
        if (bytesRead != M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_B_SIZE)) {
            return 0;
        }

        if (readOptionalTable != 0 && M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_C_SIZE) != 0) {
            newTable = managed_object_alloc(tableStore, M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_C_SIZE), (s32)item_archive_table_c_release, (s32)archive, 0);
            M2C_FIELD(archive, void **, ITEM_ARCHIVE_TABLE_C_SLOT) = newTable;
            if (newTable == NULL) {
                return 0;
            }
            if (archive_reader_seek((u8 *)archive + ITEM_ARCHIVE_READER_OFF, M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_C_OFF), 0) == 0) {
                return 0;
            }
            bytesRead = archive_read_sync((u8 *)archive + ITEM_ARCHIVE_READER_OFF, M2C_FIELD(archive, void **, ITEM_ARCHIVE_TABLE_C_SLOT), M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_C_SIZE));
            if (bytesRead != M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_C_SIZE)) {
                return 0;
            }
        }
    }
    return 1;
}

s32 item_archive_swap_context(s32 newContext) {
    extern s32 g_item_archive;
    s32 previousContext;

    /* Exchange the active item-archive context: publish newContext as the current
     * g_item_archive and return the context that was active before, so callers can
     * restore it (item_object_release_clear_handle swaps to a saved context and back).
     * NOTE (same execution): no byte-identical twin; item_archive_get_context reads
     * this same global but does not publish a new context. */
    previousContext = g_item_archive;
    g_item_archive = newContext;
    return previousContext;
}

/* Return the active item-archive context published by item_archive_open and
 * swapped by item_archive_swap_context, so callers can save and later restore it.
 * NOTE (same execution): real_time_timer_slot_04 is byte-identical — the same
 * load-and-return of a 4-byte .bss s32, differing only in the global read. */
s32 item_archive_get_context(void) {
    extern s32 g_item_archive;
    return g_item_archive;
}

/* Look up an item icon's definition record by id.  Table A's header gives the
 * icon sub-table's byte offset; its entries are offsets from the table A base.
 * Returns 0 for a missing table, an out-of-range id or a null entry.
 * NOTE (same execution): byte-identical to item_archive_find_object_def,
 * item_archive_find_part_def, item_archive_find_sound_slot_def,
 * item_archive_find_graphic_def and item_archive_find_graphic_slot_def; only the sub-table header
 * offset differs (+12 here). */
void *item_archive_find_icon_def(s32 iconId) {
    extern M2C_UNK g_item_archive;
    u8 *archive;
    u8 *table;
    u8 *tableA;
    s32 subOffset;
    s32 defCount;
    s32 defOffset;

    archive = *(u8 **)&g_item_archive;
    table = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    subOffset = *(s32 *)(table + ITEM_ARCHIVE_ICON_DEFS_OFF);
    if (subOffset == 0) table = 0;
    else table += subOffset;
    if (table == 0) return 0;
    if (iconId < 0) return 0;
    defCount = *(s32 *)table;
    if ((u32)iconId >= (u32)defCount) return 0;
    defOffset = *(s32 *)(table + (iconId << 2) + ITEM_DEF_TABLE_ENTRIES);
    tableA = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    if (defOffset == 0) return 0;
    return tableA + defOffset;
}

/* Looks up an object-definition record by id in the item archive: resolves table C's
 * object sub-table, bounds-checks the id and returns the record at its byte offset.
 * NOTE (same execution): byte-identical to the other table-C lookups
 * (item_archive_find_icon_def, item_archive_find_part_def,
 * item_archive_find_sound_slot_def, item_archive_find_graphic_slot_def, item_archive_find_graphic_def)
 * apart from which sub-table header offset each one reads. */
void *item_archive_find_object_def(s32 defId) {
    extern M2C_UNK g_item_archive;
    u8 *archive;
    u8 *tableC;
    u8 *tableBase;
    s32 subtableOffset;
    s32 entryCount;
    s32 defOffset;

    archive = *(u8 **)&g_item_archive;
    tableC = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    subtableOffset = *(s32 *)(tableC + ITEM_ARCHIVE_SUBTABLE_OBJECT);
    if (subtableOffset == 0) tableC = 0;
    else tableC += subtableOffset;
    if (tableC == 0) return 0;
    if (defId < 0) return 0;
    entryCount = *(s32 *)(tableC + ITEM_ARCHIVE_SUBTABLE_COUNT);
    if ((u32)defId >= (u32)entryCount) return 0;
    defOffset = *(s32 *)(tableC + (defId << 2) + ITEM_ARCHIVE_SUBTABLE_ENTRIES);
    tableBase = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    if (defOffset == 0) return 0;
    return tableBase + defOffset;
}

void *item_archive_find_part_def(s32 partId) {
    /* Resolve partId through the part-definition sub-table of the open item
     * archive: table A holds the sub-table's relative offset at +20, the
     * sub-table holds an entry count then 4-byte offsets from table A's base.
     * Return the definition record, or 0 for a missing table/id/record.
     * NOTE (same execution): byte-identical to item_archive_find_icon_def,
     * item_archive_find_object_def, item_archive_find_sound_slot_def,
     * item_archive_find_graphic_slot_def and item_archive_find_graphic_def; only the sub-table
     * header offset each one reads differs. */
    extern M2C_UNK g_item_archive;
    u8 *archive;
    u8 *defTable;
    u8 *defBase;
    s32 offset;
    s32 count;
    s32 entry;

    archive = *(u8 **)&g_item_archive;
    defTable = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    offset = *(s32 *)(defTable + ITEM_ARCHIVE_PART_DEFS_OFF);
    if (offset == 0) defTable = 0;
    else defTable += offset;
    if (defTable == 0) return 0;
    if (partId < 0) return 0;
    count = *(s32 *)(defTable + ITEM_DEF_TABLE_COUNT);
    if ((u32)partId >= (u32)count) return 0;
    entry = *(s32 *)(defTable + (partId << 2) + ITEM_DEF_TABLE_ENTRIES);
    defBase = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    if (entry == 0) return 0;
    return defBase + entry;
}

/* Resolve a HUD graphic's definition record by resource id: table A's header
 * gives the graphic sub-table offset, and its entries are byte offsets from the
 * table A base.  Returns 0 for a missing table, an out-of-range id or a null entry.
 * NOTE (same execution): byte-identical to item_archive_find_icon_def,
 * item_archive_find_object_def, item_archive_find_part_def,
 * item_archive_find_sound_slot_def and item_archive_find_graphic_slot_def; only the sub-table header
 * offset differs (+36 here). */
void *item_archive_find_graphic_def(s32 resourceId) {
    extern M2C_UNK g_item_archive;
    u8 *archive;
    u8 *table;
    u8 *tableA;
    s32 subOffset;
    s32 defCount;
    s32 defOffset;

    archive = *(u8 **)&g_item_archive;
    table = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    subOffset = *(s32 *)(table + ITEM_ARCHIVE_GRAPHIC_DEFS_OFF);
    if (subOffset == 0) table = 0;
    else table += subOffset;
    if (table == 0) return 0;
    if (resourceId < 0) return 0;
    defCount = *(s32 *)table;
    if ((u32)resourceId >= (u32)defCount) return 0;
    defOffset = *(s32 *)(table + (resourceId << 2) + ITEM_DEF_TABLE_ENTRIES);
    tableA = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    if (defOffset == 0) return 0;
    return tableA + defOffset;
}

/* Resolve a sound-slot definition by id through the sound sub-table of table A:
 * the sub-table offset is at +24 in table A's header, its count at +0 and its
 * 4-byte record offsets at +4 (relative to the table A base).  Returns the
 * definition record, or 0 for a missing table, out-of-range id or null entry.
 * NOTE (same execution): byte-identical to item_archive_find_icon_def,
 * item_archive_find_object_def, item_archive_find_part_def,
 * item_archive_find_graphic_def and item_archive_find_graphic_slot_def; only the sub-table header
 * offset each one reads differs. */
void *item_archive_find_sound_slot_def(s32 slotId) {
    extern M2C_UNK g_item_archive;
    u8 *archive;
    u8 *defTable;
    u8 *defBase;
    s32 offset;
    s32 count;
    s32 entry;

    archive = *(u8 **)&g_item_archive;
    defTable = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    offset = *(s32 *)(defTable + ITEM_ARCHIVE_SOUND_DEFS_OFF);
    if (offset == 0) defTable = 0;
    else defTable += offset;
    if (defTable == 0) return 0;
    if (slotId < 0) return 0;
    count = *(s32 *)(defTable + ITEM_DEF_TABLE_COUNT);
    if ((u32)slotId >= (u32)count) return 0;
    entry = *(s32 *)(defTable + (slotId << 2) + ITEM_DEF_TABLE_ENTRIES);
    defBase = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    if (entry == 0) return 0;
    return defBase + entry;
}

/* Resolve a HUD graphic slot's definition record by slot index through table A's
 * graphic-slot sub-table (header offset +32): its count at +0 and 4-byte record
 * offsets at +4 are relative to the table A base.  Returns 0 for a missing table,
 * an out-of-range index or a null entry.
 * NOTE (same execution): byte-identical to item_archive_find_icon_def,
 * item_archive_find_object_def, item_archive_find_part_def,
 * item_archive_find_sound_slot_def and item_archive_find_graphic_def; only the
 * sub-table header offset each one reads differs. */
void *item_archive_find_graphic_slot_def(s32 slotIndex) {
    extern M2C_UNK g_item_archive;
    u8 *archive;
    u8 *defTable;
    u8 *defBase;
    s32 offset;
    s32 count;
    s32 entry;

    archive = *(u8 **)&g_item_archive;
    defTable = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    offset = *(s32 *)(defTable + ITEM_ARCHIVE_SUBTABLE_UNKNOWN_32);
    if (offset == 0) defTable = 0;
    else defTable += offset;
    if (defTable == 0) return 0;
    if (slotIndex < 0) return 0;
    count = *(s32 *)(defTable + ITEM_DEF_TABLE_COUNT);
    if ((u32)slotIndex >= (u32)count) return 0;
    entry = *(s32 *)(defTable + (slotIndex << 2) + ITEM_DEF_TABLE_ENTRIES);
    defBase = *(u8 * volatile *)(archive + ITEM_ARCHIVE_TABLE_A_SLOT);
    if (entry == 0) return 0;
    return defBase + entry;
}

/* Return the byte offset of itemId's data within the open item archive's data
 * block, reading it from the 16-byte table-B record; 0 if the id is out of range.
 * NOTE (same execution): item_archive_get_data_size and item_object_get_handle
 * read the +4/+16 and +20 words of this same 16-byte entry. */
s32 item_archive_get_data_offset(u32 itemId) {
    extern M2C_UNK g_item_archive;
    u8 *archive = *(u8 **)&g_item_archive;
    u8 *itemTable = *(u8 **)(archive + ITEM_ARCHIVE_TABLE_B_SLOT);
    if (itemId >= *(u32 *)(itemTable + ITEM_ARCHIVE_TABLE_COUNT)) {
        return 0;
    }
    return *(s32 *)(itemTable + (itemId << 4) + ITEM_ARCHIVE_TABLE_ENTRIES);
}

/* Return itemId's data byte size from its 16-byte table-B record in the open
 * item archive, or 0 if the id is out of range.
 * NOTE (same execution): item_archive_get_data_offset and item_object_get_handle
 * read the +12/+16/+20 words of this same 16-byte entry. */
s32 item_archive_get_data_size(u32 itemId) {
    extern M2C_UNK g_item_archive;
    u8 *archive = *(u8 **)&g_item_archive;
    u8 *itemTable = *(u8 **)(archive + ITEM_ARCHIVE_TABLE_B_SLOT);
    if (itemId >= *(u32 *)(itemTable + ITEM_ARCHIVE_TABLE_COUNT)) {
        return 0;
    }
    return *(s32 *)(itemTable + (itemId << 4) + ITEM_ARCHIVE_TABLE_ENTRIES + ITEM_ARCHIVE_ENTRY_SIZE);
}

/* Read up to `byteCount` bytes of item `itemId`'s data, starting at `dataOffset`
 * within that item's record, into `dst`. Each archive read is capped by the
 * archive's chunk limit, so the loop issues as many reads as needed until the
 * request is filled or the item's data ends, returning the byte count actually
 * read (-1 for a bad item id or failed seek, or a negative read error).
 * NOTE (same execution): no byte-identical twin — the other item-archive
 * readers resolve a single table entry instead of streaming an item's data. */
s32 item_archive_read(u32 itemId, void *dst, s32 byteCount, s32 dataOffset) {
    s32 archive_read_sync(void *, void *, s32);
    s32 archive_reader_seek(void *, s32, s32);
    extern M2C_UNK g_item_archive;
    s32 bytesDone;
    s32 chunkLimit;
    s32 chunk;
    u8 *archive;
    u8 *itemTable;
    u8 *entry;
    u32 remaining;
    s32 bytesRead;

    archive = *(u8 **)&g_item_archive;
    itemTable = *(u8 **)(archive + ITEM_ARCHIVE_TABLE_B_SLOT);
    if (itemId >= *(u32 *)(itemTable + ITEM_ARCHIVE_TABLE_COUNT)) {
        return -1;
    }
    chunkLimit = *(s32 *)(archive + ITEM_ARCHIVE_CHUNK_LIMIT);
    entry = itemTable + ITEM_ARCHIVE_TABLE_ENTRIES + (itemId << 4);
    if (chunkLimit == 0) {
        chunkLimit = byteCount;
    }
    bytesDone = 0;
    if (byteCount > 0) {
        do {
            chunk = byteCount - bytesDone;
            if (chunk > chunkLimit) {
                chunk = chunkLimit;
            }
            remaining = *(u32 *)(entry + ITEM_ARCHIVE_ENTRY_SIZE) - dataOffset;
            if (chunk > remaining) {
                chunk = remaining;
            }
            if (chunk == 0) {
                break;
            }
            if (archive_reader_seek(archive + ITEM_ARCHIVE_READER_OFF, *(s32 *)entry + dataOffset, 0) == 0) {
                return -1;
            }
            bytesRead = archive_read_sync(archive + ITEM_ARCHIVE_READER_OFF, dst, chunk);
            if (bytesRead < 0) {
                return bytesRead;
            }
            bytesDone += bytesRead;
            dataOffset += bytesRead;
            dst = (u8 *)dst + bytesRead;
        } while (bytesDone < byteCount);
    }
    return bytesDone;
}

/* Copy the open item archive's cached ArchiveFileRef — the two words at +124/+128
 * filled in by archive_find_file_by_path — into the caller's output record. */
void item_archive_get_file_ref(ArchiveFileRef *out) {
    extern M2C_UNK g_item_archive;
    u8 *archive = *(u8 **)&g_item_archive;
    s32 archiveHandle = *(volatile s32 *)(archive + ITEM_ARCHIVE_FILE_REF_OFF);
    s32 fileId = *(volatile s32 *)(archive + ITEM_ARCHIVE_FILE_REF_OFF + 4);
    *(volatile s32 *)((u8 *)out + 0) = archiveHandle;
    *(volatile s32 *)((u8 *)out + 4) = fileId;
}

/* Look up the cached managed-object handle for item `itemId` in table B's 16-byte
 * record, or 0 if the id is out of range.  NOTE (same execution): the bounds check
 * and `itemId << 4` entry indexing match item_archive_get_data_offset and
 * item_archive_get_data_size; only the field read differs (+20 here, +12/+16 there). */
s32 item_object_get_handle(u32 itemId) {
    extern M2C_UNK g_item_archive;
    u8 *archive = *(u8 **)&g_item_archive;
    u8 *itemTable = *(u8 **)(archive + ITEM_ARCHIVE_TABLE_B_SLOT);
    if (itemId >= *(u32 *)(itemTable + ITEM_ARCHIVE_TABLE_COUNT)) {
        return 0;
    }
    return *(s32 *)(itemTable + (itemId << 4) + ITEM_ARCHIVE_TABLE_HANDLE);
}

/* Cache an item object's managed-object handle in table B's 16-byte record for
 * `itemId`. NOTE (same execution): item_object_get_handle reads this same
 * ITEM_ARCHIVE_TABLE_HANDLE field with the identical `itemId << 4` entry indexing,
 * but bounds-checks the id first; this setter assumes the caller validated it. */
void item_object_set_handle(s32 itemId, s32 handle) {
    extern M2C_UNK g_item_archive;
    u8 *archive = *(u8 **)&g_item_archive;
    u8 *itemTable = *(u8 **)(archive + ITEM_ARCHIVE_TABLE_B_SLOT);

    *(s32 *)(itemTable + (itemId << 4) + ITEM_ARCHIVE_TABLE_HANDLE) = handle;
}

/* Managed-object destructor for item-archive table A: clears the cached table-A
 * pointer in the archive. NOTE (same execution): item_archive_table_b_release and item_archive_table_c_release
 * clear the table-B and table-C slots the same way; only the slot offset differs. */
void item_archive_table_a_release(M2C_UNK unused0, M2C_UNK unused1, void *archive) {
    M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_A_SLOT) = 0;
}

/* Managed-object release callback installed for an archive's table B: clears the
 * cached table-B pointer in the archive so the freed table is no longer referenced.
 * NOTE (same execution): the sibling table-A/C release callbacks have this exact
 * body, differing only in the cached slot they clear. */
void item_archive_table_b_release(M2C_UNK payload, M2C_UNK size, void *archive) {
    M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_B_SLOT) = 0;
}

void item_archive_table_c_release(s32 tableC, s32 tableSize, void *archive) {
    /* Release callback for the item archive's optional table C: when the managed
     * object holding the table is freed, clear the archive's cached table C pointer
     * at ITEM_ARCHIVE_TABLE_C_SLOT. The sibling callbacks for tables A and B clear
     * their own cached slots the same way. Same execution as the original. */
    M2C_FIELD(archive, s32 *, ITEM_ARCHIVE_TABLE_C_SLOT) = 0;
}

/* Build a HUD sound manager inside the raw `arena` block.
 * Align the arena start to a word, reserve SOUND_MANAGER_PREFIX bytes for the
 * manager, create a frame heap over the rest, and seed the manager from it;
 * destroy the heap again if seeding fails.  Returns the aligned start, or 0.
 * NOTE (same execution): frame_heap_create_aligned is the 48-byte-minimum
 * sibling of exp_heap_create; both check an aligned range before creating a
 * heap, and this function adds the manager seed on top of it. */
u32 hud_sound_manager_build(s32 arena, s32 arenaSize) {
    s32 frame_heap_create_aligned(s32, s32, M2C_UNK);
    s32 sound_manager_init(u32, s32);
    s32 heap;
    u32 arenaEnd;
    u32 available;
    u32 alignedStart;

    arenaEnd = arena + arenaSize;
    alignedStart = (arena + 3) & ~3;
    if (alignedStart > arenaEnd) {
        return 0U;
    }
    available = arenaEnd - alignedStart;
    if (available < SOUND_MANAGER_PREFIX) {
        return 0U;
    }
    heap = frame_heap_create_aligned(alignedStart + SOUND_MANAGER_PREFIX, available - SOUND_MANAGER_PREFIX, 0);
    if (heap == 0) {
        return 0U;
    }
    if (sound_manager_init(alignedStart, heap) != 0) {
        return alignedStart;
    }
    heap_destroy(heap);
    return 0U;
}

/* Flush a HUD sound manager's pending callbacks, then destroy the frame heap
 * at SOUND_MANAGER_HEAP (+0) backing it. NOTE (same execution):
 * hud_sound_entry_release (main_021052D8.c) is the only caller, and no other
 * matched function flushes a manager before destroying its heap. */
void hud_sound_manager_free(s32 *manager) {
    M2C_UNK heap_destroy(s32);
    void sound_env_flush_pending(void *);
    sound_env_flush_pending(manager);
    heap_destroy(M2C_FIELD(manager, s32 *, SOUND_MANAGER_HEAP));
}

void sound_env_flush_pending(void *manager) {
    /* Drain the pending sound-callback lists: invoke each record's callback, unlink
     * the outer nodes, release the backing heap block, submit the sound command
     * queue when a callback ran, and re-arm a fresh list. NOTE (same execution):
     * no other matched function drains this whole manager; the reverse walks
     * share only the sound_list_prev helper. */
    u8 *base = (u8 *)manager;
    u8 *outerNode;
    s32 ranCallback = 0;
    u8 *record;
    void sound_cmd_submit_and_wait(void);

    outerNode = (u8 *)sound_list_prev(base + SOUND_PENDING_LIST, 0);
    if (outerNode != 0) {
        do {
            record = (u8 *)sound_list_prev(outerNode, 0);
            if (record != 0) {
                do {
                    void (*callback)(void *, void *, void *, void *) = *(void (**)(void *, void *, void *, void *))(record + SOUND_PENDING_NODE_CALLBACK);
                    if (callback != 0) {
                        callback(record + SOUND_PENDING_NODE_SCRATCH, *(void **)(record + SOUND_PENDING_NODE_ARG0), *(void **)(record + SOUND_PENDING_NODE_ARG1), *(void **)(record + SOUND_PENDING_NODE_ARG2));
                        ranCallback = 1;
                    }
                    record = (u8 *)sound_list_prev(outerNode, record);
                } while (record != 0);
            }
            sound_list_remove(base + SOUND_PENDING_LIST, outerNode);
            outerNode = (u8 *)sound_list_prev(base + SOUND_PENDING_LIST, 0);
        } while (outerNode != 0);
    }
    frame_heap_reset(*(void **)base, SOUND_PENDING_HEAP_FLAGS);
    if (ranCallback != 0) {
        sound_cmd_submit_and_wait();
    }
    sound_pending_node_alloc(base);
}

/* Allocates a managed object from `manager`'s heap: rounds the payload size up to
 * a 32-byte boundary, adds a 32-byte header (size, release callback and its two
 * arguments), links the block at the tail of the manager's object list and returns
 * a pointer to the payload.  Returns NULL when the heap allocation fails.
 * NOTE (same execution): sound_pending_node_alloc allocates from the same manager heap and
 * appends to the same list, but installs a fixed 20-byte node with no header. */
void *managed_object_alloc(s32 *manager, s32 payloadSize, s32 releaseCallback, s32 callbackContext, s32 ownerId) {
    M2C_UNK sound_list_append(s32, void *);
    s32 sound_list_prev(void *, M2C_UNK);
    void *frame_heap_alloc(s32, s32, M2C_UNK);
    s32 listTail;
    void *block;

    block = frame_heap_alloc(*manager, ((payloadSize + (MANAGED_OBJ_ALIGN - 1)) & ~(MANAGED_OBJ_ALIGN - 1)) + MANAGED_OBJ_HEADER, MANAGED_OBJ_ALIGN);
    if (block == NULL) {
        return NULL;
    }
    listTail = sound_list_prev((void *)((s8 *)manager + MANAGED_LIST), 0);
    M2C_FIELD(block, s32 *, MANAGED_OBJ_SIZE) = payloadSize;
    M2C_FIELD(block, s32 *, MANAGED_OBJ_RELEASE) = releaseCallback;
    M2C_FIELD(block, s32 *, MANAGED_OBJ_CONTEXT) = callbackContext;
    M2C_FIELD(block, s32 *, MANAGED_OBJ_OWNER) = ownerId;
    sound_list_append(listTail, block);
    return block + MANAGED_OBJ_HEADER;
}

/* Return the highest index in the sound manager's pending-object list: the list's
 * u16 node count at SOUND_MANAGER_LIST + SOUND_LIST_COUNT, minus one. Every item
 * archive table allocated through the manager becomes a node here, so this is the
 * highest archive table index cached in HUD_RUNTIME_ARCHIVE_TABLES.
 * NOTE (same execution): no byte-identical twin; the other count-minus-one helpers
 * derive a last index from their own containers. */
s32 hud_archive_highest_table_index(void *manager) {
    return M2C_FIELD(manager, u16 *, SOUND_MANAGER_LIST + SOUND_LIST_COUNT) - 1;
}

/* Return the total span of the frame heap behind a sound manager: the heap
 * context's range-end address minus the context base itself (the manager's first
 * word holds that heap handle). NOTE (same execution): archive_stream_file_size
 * likewise returns a stored end address minus a stored start address, and
 * sound_manager_largest_managed_payload queries this same manager for the
 * largest block it can still hand out. */
s32 frame_heap_arena_size(void **manager) {
    void *heap;
    heap = *manager;
    return (s32) M2C_FIELD(heap, s32 *, HEAP_CTX_RANGE_END) - (s32) heap;
}

s32 sound_manager_largest_managed_payload(s32 *manager) {
    u32 frame_heap_largest_aligned_free_size(void *, s32);
    u32 freeSize;

    /* Largest payload managed_object_alloc can still serve from the sound manager's
     * frame heap: subtract the 32-byte managed-object header from the largest
     * 32-byte-aligned free block and round down. SAME EXECUTION: managed_object_alloc
     * reserves that same header and alignment, but no byte-identical whole-function
     * twin exists. */
    freeSize = frame_heap_largest_aligned_free_size(*manager, MANAGED_OBJ_ALIGN);
    if (freeSize < MANAGED_OBJ_HEADER) {
        return 0;
    }
    return (freeSize - MANAGED_OBJ_HEADER) & ~(MANAGED_OBJ_ALIGN - 1);
}

/* Seed a freshly allocated pending-sound node as an empty sound_list of callback
 * records: no head/tail/count, with each record's link pair at the start of the
 * record (SOUND_LIST_NODE_PREV). sound_pending_node_alloc calls this on every new
 * node before appending it to the manager's pending list.
 * NOTE (same execution): sound_manager_init seeds the manager's own pending list
 * through sound_list_init directly; only the target list and the link-offset
 * argument differ. */
void sound_pending_node_init(M2C_UNK node) {
    M2C_UNK sound_list_init(M2C_UNK, M2C_UNK);
    sound_list_init(node, SOUND_LIST_NODE_PREV);
}

/* Seeds a HUD sound manager at `manager`: initialises its pending-sound list at
 * SOUND_MANAGER_LIST with link offset SOUND_MANAGER_PENDING_LINK_OFF, stores the
 * frame `heap` handle at SOUND_MANAGER_HEAP, then allocates one fresh pending
 * node.  Returns 1 on success, 0 when the heap cannot supply that node.
 * NOTE (same execution): no byte-identical whole-function twin; the list-seed
 * helper is sound_list_init and the node allocation is sound_pending_node_alloc,
 * also used by sound_pending_node_init and sound_env_flush_pending. */
s32 sound_manager_init(u32 manager, s32 heap) {
    M2C_UNK sound_list_init(M2C_UNK, M2C_UNK);
    s32 sound_pending_node_alloc(void *);
    sound_list_init(manager + SOUND_MANAGER_LIST, SOUND_MANAGER_PENDING_LINK_OFF);
    M2C_FIELD((void *)manager, s32 *, SOUND_MANAGER_HEAP) = heap;
    if (sound_pending_node_alloc((void *)manager) != 0) {
        return 1;
    }
    return 0;
}

/* Allocate a fresh 20-byte pending-sound list node from the sound manager's frame
 * heap, initialise it as an empty sound_list node and append it to the manager's
 * pending list.  Returns 1 on success, 0 when the heap is exhausted.
 * NOTE (same execution): managed_object_alloc allocates from the same manager heap
 * and appends to the same list, but builds a 32-byte-header managed object instead
 * of this headerless fixed-size node. */
s32 sound_pending_node_alloc(void *manager) {
    u8 *base = (u8 *)manager;
    void *node;

    node = frame_heap_alloc(*(void **)base, SOUND_PENDING_NODE_SIZE, 4);
    if (node == 0) {
        return 0;
    }
    sound_pending_node_init(node);
    sound_list_append(base + SOUND_PENDING_LIST, node);
    return 1;
}

void sound_cmd_submit_and_wait(void) {
    M2C_UNK sound_cmd_queue_submit(M2C_UNK);
    M2C_UNK sound_wait_for_seq_id(s32);
    s32 sound_cmd_get_seq_id(void);
    s32 seqId;

    /* Snapshot the current sound-command sequence id, submit the queued commands
     * with ring-node reclaim enabled and block until the sound process reaches
     * that id. NOTE (same execution): this is the get-seq-id / submit / wait tail
     * shared with sound_env_cancel_and_flush, hud_sound_env_play,
     * hud_graphic_cancel_and_flush and sound_env_stop. */
    seqId = sound_cmd_get_seq_id();
    sound_cmd_queue_submit(SOUND_CMD_SUBMIT_RECLAIM);
    sound_wait_for_seq_id(seqId);
}

/* Force a full load of icon `iconId`'s object: pass every object-load flag, a
 * context-based `allocator` and no output-object pointer to item_icon_get_handle,
 * then flatten its status to 1 on success (status 0) or 0 on any failure.
 * NOTE (same execution): item_archive_preload_object is the same boolean wrapper shape, but for
 * item_archive_load_object; both discard the object handle and flatten the status. */
s32 item_icon_preload(s32 iconId, s32 allocator) {
    s32 item_icon_get_handle(s32, s32, s32, s32, s32);
    if (item_icon_get_handle(iconId, ITEM_OBJFLAG_ALL, allocator, 1, 0) == 0) {
        return 1;
    }
    return 0;
}

s32 item_archive_preload_object(s32 entryId, s32 flags, s32 allocator) {
    s32 item_archive_load_object(s32, s32, s32, s32, s32);
    /* Force a full load of item-archive object `entryId`: forward `flags` and
     * `allocator` with a context-based load and no output-object pointer, then
     * flatten the status to 1 on success (status 0) or 0 on any failure.
     * NOTE (same execution): byte-identical wrapper shape to item_icon_preload,
     * which does the same for item_icon_get_handle. */
    if (item_archive_load_object(entryId, flags, allocator, 1, 0) == 0) {
        return 1;
    }
    return 0;
}

/* Resolve one HUD icon's managed-object handle: look up the icon definition, then
 * load its main object through item_icon_load when ITEM_OBJFLAG_ICON is set, or
 * reuse the cached handle otherwise. Returns 3 for an unknown icon and 7 if the
 * load fails, writing the handle to *outObject on success when requested.
 * NOTE (same execution): byte-identical handle-lookup/load shape to
 * item_part_get_handle, with ITEM_OBJFLAG_ICON in place of ITEM_OBJFLAG_PARTS. */
s32 item_icon_get_handle(s32 iconId, s32 flags, s32 allocator, s32 useContext, s32 outObject) {
    void *iconDef;
    s32 objectHandle;
    iconDef = item_archive_find_icon_def(iconId);
    if (iconDef == NULL) return 3;
    if (flags & ITEM_OBJFLAG_ICON) {
        objectHandle = item_icon_load(*(s32 *)iconDef, allocator, useContext);
        if (objectHandle == 0) return 7;
    } else {
        objectHandle = item_object_get_handle(*(s32 *)iconDef);
    }
    if ((s32 *)outObject != NULL) *(s32 *)outObject = objectHandle;
    return 0;
}

/* Load an item-archive definition and its up to four parts: look up the composite
 * record by id, resolve/allocate the main object (or reuse its cached handle), then
 * for each present part resolve its handle, optionally apply its unpacked effect
 * commands and attach it to the object's slot. */
s32 item_archive_load_object(s32 entryId, s32 flags, s32 allocator, s32 useContext, s32 outObject) {
    s32 item_object_load(s32, s32, s32);
    s32 item_part_get_handle(s32, s32, s32, s32, s32);
    s32 item_object_apply_part_effects(s32, s32, s32, u32, s32);
    volatile u32 *partDesc;
    u32 *def;
    s32 object;
    s32 part;
    u32 loadParts;
    s32 status;
    s32 partObject;
    def = item_archive_find_object_def(entryId);
    if (!def) return 4;
    if (flags & ITEM_OBJFLAG_LOAD) {
        object = item_object_load(*(s32 *)def, allocator, useContext);
        if (!object) return 8;
    } else object = item_object_get_handle(*(s32 *)def);
    loadParts = flags & ITEM_OBJFLAG_PARTS;
    part = 0;
    do {
        if (((u16 *)def)[part + ITEM_DEF_PART_FIRST] != ITEM_DEF_PART_NONE) {
            partDesc = item_archive_find_part_def(((u16 *)def)[part + ITEM_DEF_PART_FIRST]);
            if (!partDesc) return 5;
            status = item_part_get_handle(((u16 *)def)[part + ITEM_DEF_PART_FIRST], flags, allocator, useContext, (s32)&partObject);
            if (status) return status;
            if (((*partDesc >> 24) & 1) && loadParts) {
                if (!item_object_apply_part_effects(partObject, object, part, (*partDesc << 8) >> 8, allocator)) return 9;
            }
            if (object && partObject) item_object_attach_part(object, part, partObject);
        }
        part++;
    } while (part < ITEM_DEF_PART_COUNT);
    if (outObject) *(s32 *)outObject = object;
    return 0;
}

#pragma peephole off
/* Resolve the managed-object handle for one item part: look up the part's
 * descriptor, then either load the part (relocated path for a descriptor with
 * ITEM_PART_FLAG_EFFECTS, default path otherwise) when the caller's flags ask
 * for parts, or reuse the already-installed handle.  Returns 5 for an unknown
 * part, 9 if a load failed, and 0 on success, writing the handle to *outObject
 * when one is requested.
 * NOTE (same execution): item_icon_get_handle is the same handle-lookup/load shape for
 * the object and sound-slot tables (flag bit 8 instead of ITEM_OBJFLAG_PARTS);
 * only the definition table and the load helpers differ. */
s32 item_part_get_handle(s32 partId, s32 flags, s32 allocator, s32 useContext, s32 outObject) {
    ItemPartDescriptor *partDesc = (ItemPartDescriptor *)item_archive_find_part_def(partId);
    u32 objectHandle;
    if (!partDesc) return 5;
    if (flags & ITEM_OBJFLAG_PARTS) {
        if (partDesc->flags & 1) objectHandle = item_part_load_relocated(partDesc->id, allocator, useContext);
        else objectHandle = item_part_load_default(partDesc->id, allocator, useContext);
        if (!objectHandle) return 9;
    } else {
        objectHandle = item_object_get_handle(partDesc->id);
    }
    if (outObject) *(s32 *)outObject = objectHandle;
    return 0;
}
