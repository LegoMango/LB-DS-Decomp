/* 32 functions from 0x021071E8 to 0x021081DC (main), found by ds-decomp. */
#include "common.h"
extern M2C_UNK g_hud_graphic_system, g_hud_sound_list, g_hud_sound_entries, g_hud_graphic_mix_state, g_hud_graphic_data_table, g_hud_graphic_slots, g_hud_item_sublist;
extern s16 g_sound_volume_table[];

/* Loads one item's raw archive data into a fresh managed object: sizes the data from
   archive table B, allocates an object (32-byte prefix) with the supplied release
   callback/context/owner, reads the whole item into it, cleans the cache and returns
   the handle, or 0 on any failure.
   NOTE (same execution): no byte-identical twin; item_effect_payload_load, fs_overlay_load_data
   and hud_sound_entry_load share the alloc/read/cache-clean sequence but size the buffer
   differently. The wrappers item_icon_load, item_object_load and item_part_load_default are
   byte-identical to each other apart from the release callback they pass. */
s32 item_archive_load_data(M2C_UNK itemId, M2C_UNK releaseCallback, M2C_UNK context, s32 ownerId, s32 allocator) {
    s32 item_archive_get_data_size(u32);
    s32 item_archive_read(M2C_UNK, s32, s32, M2C_UNK);
    s32 managed_object_alloc(s32, s32, M2C_UNK, M2C_UNK, s32);
    M2C_UNK clean_dcache_range(s32, s32);
    s32 object;
    s32 dataSize;

    dataSize = item_archive_get_data_size(itemId);
    if (dataSize == 0) {
        return 0;
    }
    if (allocator == 0) {
        return 0;
    }
    object = managed_object_alloc(allocator, dataSize + ITEM_PART_OBJECT_PREFIX, releaseCallback, context, ownerId);
    if (object == 0) {
        return 0;
    }
    if (dataSize != item_archive_read(itemId, object, dataSize, 0)) {
        return 0;
    }
    clean_dcache_range(object, dataSize);
    return object;
}

s32 item_icon_load(s32 itemId, s32 allocator, s32 useContext) {
    s32 item_archive_get_context(void);
    s32 item_object_get_handle(s32);
    void item_object_set_handle(s32, s32);
    s32 item_archive_load_data(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    void item_icon_release(s32, s32, M2C_UNK, M2C_UNK);
    s32 context;
    s32 object;

    /* Load one HUD icon group's item-archive data into a managed object, reusing an
     * already-installed handle. When useContext is set, the archive context is handed
     * to the loader and the new handle is installed in the item table.
     * NOTE (same execution): byte-identical to item_object_load and item_part_load_default
     * apart from the release callback passed to the loader. */
    object = item_object_get_handle(itemId);
    if (object == 0) {
        if (useContext == 0) {
            context = 0;
        } else {
            context = item_archive_get_context();
        }
        object = item_archive_load_data(itemId, &item_icon_release, context, itemId, allocator);
        if (useContext != 0 && object != 0) {
            item_object_set_handle(itemId, object);
        }
    }
    return object;
}

/* Return the handle of a loaded item object, loading it on first use: an already cached
 * handle is reused; otherwise the item's archive data is read into a managed object whose
 * release callback is item_object_release, and the new handle is cached when useContext
 * is set (the archive context is passed to the callback then as well).
 * NOTE (same execution): item_icon_load and item_part_load_default are byte-identical to
 * this function; only the release callback passed to item_archive_load_data differs. */
s32 item_object_load(s32 itemId, s32 allocator, s32 useContext) {
    s32 item_archive_get_context(void);
    s32 item_object_get_handle(s32);
    void item_object_set_handle(s32, s32);
    s32 item_archive_load_data(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    void item_object_release(s32, s32, M2C_UNK, M2C_UNK);
    s32 context;
    s32 object;

    object = item_object_get_handle(itemId);
    if (object == 0) {
        if (useContext == 0) {
            context = 0;
        } else {
            context = item_archive_get_context();
        }
        object = item_archive_load_data(itemId, &item_object_release, context, itemId, allocator);
        if (useContext != 0 && object != 0) {
            item_object_set_handle(itemId, object);
        }
    }
    return object;
}

s32 item_part_load_default(s32 partId, s32 allocator, s32 useContext) {
    s32 item_archive_get_context(void);
    s32 item_object_get_handle(s32);
    void item_object_set_handle(s32, s32);
    s32 item_archive_load_data(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    void item_part_default_release(s32, s32, M2C_UNK, M2C_UNK);
    s32 context;
    s32 object;

    /* Return an already-loaded part's handle, otherwise load its raw archive data
       into a managed object using the default part release callback and, when the
       caller asks for context tracking, install the handle in the archive table.
       NOTE (same execution): byte-identical to item_icon_load and item_object_load
       apart from the release callback passed to item_archive_load_data. */
    object = item_object_get_handle(partId);
    if (object == 0) {
        if (useContext == 0) {
            context = 0;
        } else {
            context = item_archive_get_context();
        }
        object = item_archive_load_data(partId, &item_part_default_release, context, partId, allocator);
        if (useContext != 0 && object != 0) {
            item_object_set_handle(partId, object);
        }
    }
    return object;
}

#pragma pool_constants on
#pragma pool_data on
/* Same execution as original: load a relocated/effect item part. Reads the 60-byte
   part header from the item archive into the scratch buffer, allocates a managed
   object big enough for header plus two payload copies, reads header and payload
   into it, duplicates the payload into the second half, zeroes the first half and
   installs the handle. item_part_load_default shares the read/alloc/cache-clean/install
   steps but does not duplicate or clear the payload. No other function in this
   project has the same execution. */
s32 item_part_load_relocated(s32 partId, s32 allocator, s32 useContext) {
    s32 item_object_get_handle(s32);
    s32 item_archive_get_context(void);
    void item_object_set_handle(s32, s32);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, s32);
    M2C_UNK msl_memcpy(void *, void *, s32);
    extern M2C_UNK data_021652d4;
    extern char g_item_archive[];
    void item_part_relocated_release(s32, s32, s32, s32);
    s32 payloadBytes2, object, payloadBytes, context, readSize;
    void *payload;
    object = item_object_get_handle(partId);
    if (object == 0) {
        if (item_archive_read(partId, (s32)(g_item_archive + 4), ITEM_PART_HEADER_SIZE, 0) != ITEM_PART_HEADER_SIZE)
            return 0;
        payloadBytes = *(s32 *)((u8 *)&data_021652d4 + ITEM_PART_WORD_COUNT_OFF) * ITEM_PART_BYTES_PER_WORD;
        payloadBytes2 = payloadBytes * 2;
        if (allocator == 0)
            return 0;
        if (useContext == 0)
            context = 0;
        else
            context = item_archive_get_context();
        object = managed_object_alloc(allocator, payloadBytes2 + ITEM_PART_ALLOC_OVERHEAD, &item_part_relocated_release, context, partId);
        if (object == 0)
            return 0;
        readSize = item_archive_read(partId, object, payloadBytes + ITEM_PART_HEADER_SIZE, 0);
        if (readSize != (u32)(payloadBytes + ITEM_PART_HEADER_SIZE))
            return 0;
        payload = (void *)(object + ITEM_PART_HEADER_SIZE);
        msl_memcpy(payload, payload + M2C_FIELD((void *)object, s32 *, ITEM_PART_WORD_COUNT_OFF) * ITEM_PART_BYTES_PER_WORD, payloadBytes);
        mem_fill_bytes((void *)(object + ITEM_PART_HEADER_SIZE), 0, payloadBytes);
        clean_dcache_range(object, payloadBytes2 + ITEM_PART_HEADER_SIZE);
        if (useContext != 0)
            item_object_set_handle(partId, object);
    }
    return object;
}
/* Release helper shared by the item-object release callbacks: with interrupts masked,
 * temporarily switch g_item_archive to the context the object was loaded under, clear
 * the item's cached handle if it still points at the object being released, then put
 * the previous archive and interrupt state back. Does nothing when no context was saved.
 * NOTE (same execution): item_part_effect_release clears a handle the same way (get,
 * compare, set 0) but for sound items and without swapping the archive; item_icon_release,
 * item_object_release and item_part_default_release are its callers, identical apart from
 * their follow-up cleanup. */
M2C_UNK item_object_release_clear_handle(s32 objectHandle, s32 archiveContext, s32 itemId) {
    s32 item_archive_swap_context(s32);
    s32 item_object_get_handle(s32);
    void item_object_set_handle(s32, s32);
    s32 fs_irq_disable(void);
    void fs_irq_restore(s32);
    s32 previousContext;
    s32 irqState;

    if (archiveContext == 0) {
        return;
    }
    irqState = fs_irq_disable();
    previousContext = item_archive_swap_context(archiveContext);
    if (objectHandle == item_object_get_handle(itemId)) {
        item_object_set_handle(itemId, 0);
    }
    item_archive_swap_context(previousContext);
    fs_irq_restore(irqState);
}

void item_icon_release(s32 objectHandle, s32 objectSize, M2C_UNK archiveContext, M2C_UNK itemId) {
    M2C_UNK item_object_release_clear_handle(s32, M2C_UNK, M2C_UNK);
    M2C_UNK sound_cmd_free_icon_object(s32, s32);

    /* Release callback for a loaded HUD icon group's archive object: clear the item's
     * cached handle through its archive context, then enqueue sound command 30 to free
     * the managed-object byte range [objectHandle, objectHandle + objectSize).
     * NOTE (same execution): item_object_release and item_part_default_release share this
     * clear-handle + free skeleton; they enqueue commands 31/32, and the part variant
     * additionally unlinks its part chain. */
    item_object_release_clear_handle(objectHandle, archiveContext, itemId);
    sound_cmd_free_icon_object(objectHandle, objectHandle + objectSize);
}

/* Release callback for a loaded item object: clear the cached archive handle when it
 * still points at this object, enqueue sound command 31 to free the managed-object byte
 * range [objectHandle, objectHandle + objectSize), then unlink all four embedded part
 * chains.  NOTE (same execution): item_icon_release and item_part_default_release share
 * this skeleton; the icon variant uses command 30 and stops after the free, the part
 * variant uses command 32 and clears the part chain. */
void item_object_release(s32 objectHandle, s32 objectSize, M2C_UNK archiveContext, M2C_UNK itemId) {
    M2C_UNK sound_cmd_free_item_object(s32, s32);
    M2C_UNK item_object_detach_all_parts(s32);

    item_object_release_clear_handle(objectHandle, archiveContext, itemId);
    sound_cmd_free_item_object(objectHandle, objectHandle + objectSize);
    item_object_detach_all_parts(objectHandle);
}

void item_part_default_release(s32 objectHandle, s32 objectSize, M2C_UNK archiveContext, M2C_UNK itemId) {
    M2C_UNK sound_cmd_free_object(s32, s32);
    M2C_UNK item_object_clear_part_chain(s32);

    /* Default release callback for a loaded item part: clear the item's cached handle
     * through its archive context, enqueue sound command 32 to free the managed-object
     * range [handle, handle+size), then unlink the object's part chain.
     * NOTE (same execution): no byte-identical twin; item_icon_release and item_object_release
     * share the clear-handle + free tail, and item_part_effect_release ends with the same
     * free enqueue. */
    item_object_release_clear_handle(objectHandle, archiveContext, itemId);
    sound_cmd_free_object(objectHandle, objectHandle + objectSize);
    item_object_clear_part_chain(objectHandle);
}

/* Release callback for a relocated/effect item part (see item_part_load_relocated):
 * clear the item's cached archive handle when it still points at this object, then
 * unlink the object's part chain.  objectSize is unused; unlike the other part
 * releases no sound-command free is enqueued.
 * NOTE (same execution): no byte-identical twin. item_part_default_release shares the
 * clear-handle + clear-part-chain tail but also enqueues sound command 32 to free the object. */
void item_part_relocated_release(s32 objectHandle, s32 objectSize, s32 archiveContext, s32 itemId) {
    M2C_UNK item_object_release_clear_handle(s32 objectHandle, s32 archiveContext, s32 itemId);
    M2C_UNK item_object_clear_part_chain(s32 objectHandle);
    item_object_release_clear_handle(objectHandle, archiveContext, itemId);
    item_object_clear_part_chain(objectHandle);
}

void item_part_effect_release(s32 objectHandle, s32 objectSize, M2C_UNK partObject, M2C_UNK effectId) {
    M2C_UNK sound_item_handle_set(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 sound_item_handle_get(M2C_UNK, M2C_UNK);
    /* Release callback for a loaded sound-item effect payload: if the effect slot's
     * installed handle still points at this object, clear it, then enqueue sound
     * command 32 to free the managed-object range [objectHandle, objectHandle+objectSize).
     * NOTE (same execution): no byte-identical twin. item_part_default_release ends with
     * the same free enqueue but clears through the archive context instead; item_icon_release
     * and item_object_release clear a handle the same get/compare/set-0 way for item objects. */
    if (objectHandle == sound_item_handle_get(partObject, effectId)) {
        sound_item_handle_set(partObject, effectId, 0);
    }
    sound_cmd_free_object(objectHandle, objectHandle + objectSize);
}

/* Loads the archived payload for effect slot effectId of partObject into a
 * managed object and installs its handle; an already-installed handle is a
 * no-op success.  NOTE (same execution): the archive-read / allocate /
 * cache-clean / handle-install tail is shared with item_archive_load_data and
 * item_part_load_relocated, which take their size from a part header instead. */
s32 item_effect_payload_load(void *partObject, u32 effectId, M2C_UNK archiveId, s32 allocator) {
    s32 sound_item_slot_count(void *);
    s32 sound_item_handle_get(M2C_UNK, M2C_UNK);
    s32 item_archive_read(M2C_UNK, s32, s32, M2C_UNK);
    s32 managed_object_alloc(s32, s32, M2C_UNK, M2C_UNK, s32);
    M2C_UNK clean_dcache_range(s32, s32);
    M2C_UNK sound_item_handle_set(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 dataOffset;
    s32 dataSize;
    void *slot;
    s32 slotCount;
    s32 effectObject;

    if (sound_item_handle_get(partObject, effectId) != 0) {
        return 1;
    }
    slotCount = sound_item_slot_count(partObject);
    slot = partObject + ((M2C_FIELD(partObject, s32 *, SOUND_ITEM_SLOT_COUNT_OFF) + effectId) * 4);
    dataOffset = M2C_FIELD(slot, s32 *, SOUND_ITEM_HANDLE_BASE);
    if (effectId < (u32)(slotCount - 1)) {
        dataSize = M2C_FIELD(slot, s32 *, SOUND_ITEM_NEXT_OFFSET) - dataOffset;
    } else {
        dataSize = M2C_FIELD(partObject, s32 *, SOUND_ITEM_DATA_END_OFF) - dataOffset;
    }
    if (allocator == 0) {
        return 0;
    }
    effectObject = managed_object_alloc(allocator, dataSize + ITEM_PART_OBJECT_PREFIX, &item_part_effect_release, partObject, effectId);
    if (effectObject == 0) {
        return 0;
    }
    if (item_archive_read(archiveId, effectObject, dataSize, dataOffset) != dataSize) {
        return 0;
    }
    clean_dcache_range(effectObject, dataSize);
    sound_item_handle_set((M2C_UNK)partObject, effectId, effectObject);
    return 1;
}

s32 item_object_apply_part_effects(void *partObject, s32 tableObject, s32 partIndex, s32 archiveId, s32 allocator) {
    typedef struct {
        s32 entryIndex, subIndex;
    } TableCursor;
    TableCursor item_table_cursor_init(void);
    s32 item_table_unpack_next(s32, void *, void *);
    u8 effectRecord[12];
    TableCursor cursor;
    TableCursor initialCursor;

    /* Walk tableObject's packed effect table and load the payload of every tag-1
     * record whose part index matches partIndex into partObject's effect handle
     * slot; return 0 on the first failed load, 1 once the table is exhausted.
     * NOTE (same execution): no byte-for-byte twin; item_table_unpack_next is
     * the only user of the shared tagged-record iterator. */
    initialCursor = item_table_cursor_init();
    cursor = initialCursor;
    if (tableObject == 0) {
        return 0;
    }
    if (item_table_unpack_next(tableObject, effectRecord, &cursor) != 0) {
        do {
            if (effectRecord[0] == ITEM_EFFECT_REC_TAG && partIndex == *(u16 *)&effectRecord[ITEM_EFFECT_REC_PART_OFF]) {
                if (item_effect_payload_load(partObject, *(u16 *)&effectRecord[ITEM_EFFECT_REC_ID_OFF], archiveId, allocator) == 0) {
                    return 0;
                }
            }
        } while (item_table_unpack_next(tableObject, effectRecord, &cursor) != 0);
    }
    return 1;
}

/* Reload the 32 HUD sound slots from the item archive's sound sub-table: for each
 * definition cache its entry count and sound id in the parallel per-slot arrays,
 * then load that many payloads into the slot's sound list through the allocator.
 * NOTE (same execution): no byte-identical twin; the table-C lookup is shared with
 * the object/part definition lookups and the per-entry load tail with the other
 * archive loaders, but this 32-definition pass is unique. */
s32 hud_sound_slots_load(s32 archiveContext) {
    M2C_UNK hud_sound_slot_set_count(s32, u8);
    M2C_UNK hud_sound_slot_set_sound_id(s32, u16);
    s32 hud_sound_entry_load(s32, s32, s32);
    M2C_UNK item_archive_get_context(void);
    void *item_archive_find_sound_slot_def(s32);
    s32 slotIndex;
    void *soundDef;
    s32 firstEntry;
    s32 allocator;
    s32 entryIndex;

    allocator = archiveContext;
    item_archive_get_context();
    slotIndex = 0;
    firstEntry = 0;
    do {
        soundDef = item_archive_find_sound_slot_def(slotIndex);
        if (soundDef != NULL) {
            hud_sound_slot_set_count(slotIndex, M2C_FIELD(soundDef, u8 *, ITEM_SOUND_DEF_COUNT));
            hud_sound_slot_set_sound_id(slotIndex, M2C_FIELD(soundDef, u16 *, ITEM_SOUND_DEF_ID));
            if (M2C_FIELD(soundDef, s32 *, ITEM_SOUND_DEF_DATA_SIZE) != 0 && allocator != 0) {
                entryIndex = firstEntry;
                if ((s32)M2C_FIELD(soundDef, u8 *, ITEM_SOUND_DEF_COUNT) > 0) {
                    do {
                        if (hud_sound_entry_load(slotIndex, allocator, M2C_FIELD(soundDef, s32 *, ITEM_SOUND_DEF_DATA_SIZE)) == 0) {
                            return 0;
                        }
                        entryIndex++;
                    } while (entryIndex < (s32)M2C_FIELD(soundDef, u8 *, ITEM_SOUND_DEF_COUNT));
                }
            }
        }
        slotIndex++;
    } while (slotIndex < SOUND_HUD_SLOT_COUNT);
    return 1;
}

s32 hud_icon_sound_play(M2C_UNK voiceHandle, s32 iconGroup, s32 iconIndex) {
    s32 *item_archive_find_icon_def(s32);
    s32 item_object_get_handle(s32);
    s32 hud_sound_item_play(M2C_UNK, u8, u16, u8, void *, s32, s32, s32);
    void *hud_sound_item_record_get(s32, s32);
    s32 *iconDef;
    s32 itemObject;
    void *record;

    /* Play the sound effect attached to one HUD icon: resolve the icon group's
     * archive definition and its item object, fetch the icon's 12-byte
     * sound-item record, then start playback with the record's entry index,
     * archive id and priority.
     * NOTE (same execution): no byte-identical twin; voice allocation is shared with
     * other HUD sound callers, but this lookup-to-playback chain is unique. */
    iconDef = item_archive_find_icon_def(iconGroup);
    if (iconDef == NULL) {
        return 0;
    }
    itemObject = item_object_get_handle(*iconDef);
    if (itemObject == 0) {
        return 0;
    }
    record = hud_sound_item_record_get(itemObject, iconIndex);
    if (record == NULL) {
        return 0;
    }
    return hud_sound_item_play(voiceHandle, M2C_FIELD(record, u8 *, HUD_SOUND_ITEM_ENTRY_INDEX), M2C_FIELD(record, u16 *, HUD_SOUND_ITEM_ARCHIVE_ID), M2C_FIELD(record, u8 *, HUD_SOUND_ITEM_PRIORITY), record, itemObject,
                         iconGroup, iconIndex);
}

s32 hud_sound_item_play(M2C_UNK slot, u8 soundIndex, u16 archiveId, u8 priority,
                        void *soundItemData, s32 itemObject, s32 ownerId, s32 ownerSubId) {
    void *hud_sound_voice_alloc(void **, s32, s32);
    s32 hud_sound_voice_attach_entry(s32, void *);
    s32 item_archive_load_object(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    void sound_voice_release_thunk(void *);
    void hud_sound_voice_start(void *, void *, s32, s32);
    void hud_sound_voice_set_volume_idx_b(void **, u8);
    void hud_sound_voice_set_notify(void **, u8);
    void hud_sound_voice_set_owner(void **, s32, s32);
    void *voice;
    s32 attachResult;
    s32 effectObject;
    u8 *record;

    /* Start one HUD sound effect from an item's sound-item record: allocate a
       voice for the sound entry, load the effect object from the item archive,
       configure the voice and store the effect's parameters in the slot.
       No other function in this project has the same execution. */
    record = (u8 *)soundItemData;
    voice = hud_sound_voice_alloc((void **)slot, soundIndex, priority);
    if (voice == 0) {
        return 0;
    }
    attachResult = hud_sound_voice_attach_entry(soundIndex, voice);
    if (item_archive_load_object(archiveId, 6, attachResult, 0, (s32)&effectObject) != 0) {
        sound_voice_release_thunk(voice);
        return 0;
    }
    hud_sound_voice_start(voice, (u8 *)itemObject + M2C_FIELD(itemObject, s32 *, ITEM_OBJ_PART_SLOT_HEAD), M2C_FIELD(record, s32 *, HUD_SOUND_ITEM_ALLOC_ID), effectObject);
    hud_sound_voice_set_volume_idx_b((void **)slot, record[HUD_SOUND_ITEM_EFFECT_BYTE]);
    hud_sound_voice_set_notify((void **)slot, record[HUD_SOUND_ITEM_NOTIFY_BYTE]);
    hud_sound_voice_set_owner((void **)slot, ownerId, ownerSubId);
    return 1;
}

#pragma opt_strength_reduction off
void hud_graphic_system_init(s32 sublistId, s32 archiveContext) {
    s32 hud_graphic_slots_load(void *);
    void sound_list_init(void *, s32);
    void sound_list_append(void *, void *);
    void zero_four_words(void *);
    void archive_request_init_idle(void *);
    void hud_graphic_slot_init(void *);
    void item_file_sublist_init(void *, s32);
    s32 soundIndex;
    s32 slotIndex;
    u8 *slot;

    /* One-time setup of the HUD graphic subsystem: build the eight-entry sound
       list, clear the mixer state, point the system record at the data table,
       reset the four reusable slots for archive reload and start the item
       sublist. Later calls only reload the slots. Same execution as no other
       function here; the four-word mixer clear shares its zeroing with
       sound_env_zero. */
    if (M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_INIT_FLAG) != 0) {
        hud_graphic_slots_load((void *)archiveContext);
        return;
    }
    M2C_FIELD(&g_hud_graphic_system, s32 *, HUD_SYS_INIT_FLAG) = 1;
    sound_list_init(&g_hud_sound_list, 0);
    soundIndex = 0;
    goto test1;
loop1:
    {
        sound_list_append(&g_hud_sound_list, (u8 *)&g_hud_sound_entries + soundIndex * HUD_SOUND_ENTRY_STRIDE);
        soundIndex++;
    }
test1:
    if (soundIndex < HUD_SOUND_ENTRY_COUNT)
        goto loop1;
    zero_four_words(&g_hud_graphic_mix_state);
    M2C_FIELD(&g_hud_graphic_system, void **, HUD_SYS_DATA_TABLE) = &g_hud_graphic_data_table;
    slotIndex = 0;
    goto test2;
loop2:
    {
        slot = (u8 *)&g_hud_graphic_slots + slotIndex * HUD_GRAPHIC_SLOT_STRIDE;
        M2C_FIELD(slot, u32 *, HUD_GRAPHIC_FLAGS) &= ~HUD_GRAPHIC_FLAG_ACTIVE;
        archive_request_init_idle(slot + HUD_GRAPHIC_NOTIFY);
        hud_graphic_slot_init(slot);
        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_SLOT_INDEX) = slotIndex;
        slot[HUD_GRAPHIC_COUNT] = 0;
        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_OBJECT) = 0;
        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_SIZE) = 0;
        M2C_FIELD(slot, s32 *, HUD_GRAPHIC_REFCOUNT) = 0;
        slotIndex++;
    }
test2:
    if (slotIndex < HUD_GRAPHIC_SLOT_COUNT)
        goto loop2;
    hud_graphic_slots_load((void *)archiveContext);
    item_file_sublist_init(&g_hud_item_sublist, sublistId);
}
#pragma opt_strength_reduction reset
