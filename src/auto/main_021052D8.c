/* 48 functions from 0x021052D8 to 0x02106278 (main), found by ds-decomp. */
#include "common.h"
extern s16 g_sound_volume_table[];

/* Builds an 18-word GX "load composed transform" packet from a transform object
 * and enqueues it. See XFORM_FLAG_*: bit 3 picks the packed command word, bit 0
 * forces unit scale, bit 1 clears the u16 secondary shear fields and bit 2
 * disables shear. A table of eight builders fills cmd[2..17]; non-unit extra
 * x/y scales (Q12, 4096 = 1.0) then rescale three columns each.
 * NOTE (same execution): gx_build_matrix_cmd_18_raw and gx_build_matrix_cmd_18_alt have the identical
 * structure and only dispatch through a different builder table. */
void gx_build_matrix_cmd_18(void *xform) {
    void gx_cmd_enqueue(s32, void *, s32);
    extern void (*g_matrix_cmd_builders[])(void *, void *);
    s32 cmd[19];
    void *ptr;

    if (*(s32 *)xform & XFORM_FLAG_ALT_CMD) {
        cmd[0] = GX_CMD_MATRIX_A;
    } else {
        cmd[0] = GX_CMD_MATRIX_B;
    }
    cmd[1] = 3;
    cmd[18] = 2;
    cmd[17] = MTX_FIXED_SCALE;
    cmd[16] = 0;
    cmd[13] = 0;
    cmd[12] = 0;
    cmd[11] = 0;
    cmd[10] = 0;
    cmd[9] = 0;
    cmd[8] = 0;
    cmd[5] = 0;
    cmd[4] = 0;
    if (*(s32 *)xform & XFORM_FLAG_IDENTITY) {
        *(s32 *)((u8 *)xform + XFORM_SCALE_Y) = MTX_FIXED_SCALE;
        *(s32 *)((u8 *)xform + XFORM_SCALE_X) = MTX_FIXED_SCALE;
    }
    if (*(s32 *)xform & XFORM_FLAG_NO_SCALE) {
        *(u16 *)((u8 *)xform + XFORM_SHEAR_Y_16) = MTX_FIXED_SCALE;
        *(u16 *)((u8 *)xform + XFORM_SHEAR_X_16) = 0;
    }
    if (*(s32 *)xform & XFORM_FLAG_NO_SHEAR) {
        *(s32 *)((u8 *)xform + XFORM_SHEAR_Y) = 0;
        *(s32 *)((u8 *)xform + XFORM_SHEAR_X) = 0;
    }
    g_matrix_cmd_builders[*(s32 *)xform & 7](&cmd[2], xform);
    if (*(s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) != MTX_FIXED_SCALE) {
        cmd[2] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[2]) >> 12);
        cmd[3] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[3]) >> 12);
        cmd[14] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_X) * cmd[14]) >> 12);
    }
    if (*(s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) != MTX_FIXED_SCALE) {
        cmd[6] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[6]) >> 12);
        cmd[7] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[7]) >> 12);
        cmd[15] = (s32)(((s64) * (s32 *)((u8 *)xform + XFORM_EXTRA_SCALE_Y) * cmd[15]) >> 12);
    }
    ptr = cmd;
    gx_cmd_enqueue(cmd[0], (u8 *)ptr + 4, 18);
}

/* One-time setup of the HUD/ambient sound system: returns immediately if the
 * init guard is already set, otherwise installs the environment play/stop
 * callbacks, registers the state node and work buffer with the sound trackers,
 * resets the allocation/environment state and initialises the voice pools.
 * NOTE (same execution): sound_cmd_system_init uses the identical one-time-init
 * guard; sound_link_push_front and sound_link_push_back register a node with the
 * same intrusive-list scheme, differing only in front vs. back insertion. */
void hud_sound_system_init(void) {
    void sound_cmd_system_init(void);
    void hud_sound_env_play(void);
    void hud_sound_env_clear(void);
    M2C_UNK sound_link_push_front(void *);
    M2C_UNK sound_link_push_back(void *);
    void sound_alloc_tracker_reset(void);
    void sound_env_state_reset(void);
    void sound_voice_pools_init(void);
    extern M2C_UNK g_hud_sound_state;
    extern M2C_UNK g_hud_sound_env_state_node;
    extern M2C_UNK g_hud_sound_env_work_buffer;

    if (M2C_FIELD(&g_hud_sound_state, s32 *, HUD_SOUND_STATE_INITIALIZED) != 0) {
        return;
    }
    M2C_FIELD(&g_hud_sound_state, s32 *, HUD_SOUND_STATE_INITIALIZED) = 1;
    sound_cmd_system_init();
    M2C_FIELD(&g_hud_sound_state, void **, HUD_SOUND_STATE_PLAY_CB) = (void *)hud_sound_env_play;
    M2C_FIELD(&g_hud_sound_state, s32 *, HUD_SOUND_STATE_PLAY_ARG) = 0;
    M2C_FIELD(&g_hud_sound_state, void **, HUD_SOUND_STATE_STOP_CB) = (void *)hud_sound_env_clear;
    M2C_FIELD(&g_hud_sound_state, s32 *, HUD_SOUND_STATE_STOP_ARG) = 0;
    sound_link_push_front(&g_hud_sound_env_state_node);
    sound_link_push_back(&g_hud_sound_env_work_buffer);
    sound_alloc_tracker_reset();
    sound_env_state_reset();
    sound_voice_pools_init();
    M2C_FIELD(&g_hud_sound_state, s8 *, HUD_SOUND_STATE_SELECTION) = -1;
    M2C_FIELD(&g_hud_sound_state, s32 *, HUD_SOUND_STATE_COUNT) = 1;
}

void hud_flush_frame(void) {
    void sound_voices_update(void);
    M2C_UNK sound_env_update();
    M2C_UNK hud_graphic_slots_update();
    s32 sound_cmd_ring_reclaim(M2C_UNK);
    M2C_UNK sound_cmd_queue_submit(M2C_UNK);

    /* Flush one HUD/audio frame: drain completed sound command nodes from the ring,
     * advance the voices, the sound environment and the HUD graphic slots, then submit
     * the queued sound commands without waiting for the queue to drain.
     * NOTE (same execution): sound_cmd_node_alloc (main_02110D3C.c) drains this same
     * ring with the identical reclaim-until-empty loop before it pops a free node. */
    do {

    } while (sound_cmd_ring_reclaim(SOUND_CMD_RECLAIM_NOWAIT) != 0);
    sound_voices_update();
    sound_env_update();
    hud_graphic_slots_update();
    sound_cmd_queue_submit(SOUND_CMD_SUBMIT_NOWAIT);
}

/* Parameterless tail-call thunk: jump straight to sound_cmd_set_hud_value, leaving
 * the clamped HUD readout in r0 as its argument. SAME EXECUTION: catalog_object_resolve
 * and catalog_get_by_gfx_id are the same one-call parameterless forwarder. */
void hud_set_value_thunk(void) {
    M2C_UNK sound_cmd_set_hud_value();
    sound_cmd_set_hud_value();
}

void hud_sound_env_play(void) {
    M2C_UNK sound_env_cancel_and_flush();
    M2C_UNK snd_cancel_voices(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK sound_wait_for_seq_id(s32);
    s32 sound_cmd_get_seq_id();
    s32 seq_id;

    /* HUD play callback: clear whatever is sounding before a new environment starts.
     * Cancel the active environment, cancel every voice with an all-zero selector,
     * snapshot the command queue's sequence id, submit the queue with the blocking
     * flag and wait until the sound process reaches that id.
     * NOTE (same execution): sound_env_cancel_and_flush ends with the same
     * get-seq-id / submit / wait tail, and sound_env_stop opens with the same cancel
     * prefix; this routine additionally zeroes all voices with snd_cancel_voices. */
    sound_env_cancel_and_flush();
    snd_cancel_voices(0, 0, 0, 0);
    seq_id = sound_cmd_get_seq_id();
    sound_cmd_queue_submit(1);
    sound_wait_for_seq_id(seq_id);
}

void hud_sound_env_clear(void) {
    M2C_UNK func_021065d4();
    /* HUD sound stop callback installed by hud_sound_system_init: clears the
     * environment by tail-calling the stream-stop routine. NOTE (same
     * execution): a zero-argument tail-call forwarder like hud_set_value_thunk;
     * calling func_021065d4 directly has the same effect. */
    func_021065d4();
}

s32 sound_reserve_channels(s32 channelMask) {
    void sound_cmd_reserve_channels(s32, s32);
    extern s32 g_sound_alloc_tracker;

    /* Reserve the given playback-channel mask: an empty mask succeeds, a mask that
     * overlaps an existing reservation fails; otherwise enqueue sound command 26
     * and mark the bits reserved.
     * NOTE (same execution): sound_release_channels clears the same word-2 bits with
     * sound_cmd_release_channels but performs no overlap test. */
    if (channelMask == 0) {
        return 1;
    }
    if (channelMask & (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_RESERVED]) {
        return 0;
    }
    sound_cmd_reserve_channels(channelMask, 0);
    (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_RESERVED] |= channelMask;
    return 1;
}

void sound_release_channels(s32 channelMask) {
    void sound_cmd_release_channels(s32, s32);
    extern s32 g_sound_alloc_tracker;

    /* Release the given playback-channel mask: an empty mask is a no-op; otherwise
     * enqueue sound command 27 and clear those bits from the tracker's reserved word.
     * NOTE (same execution): sound_reserve_channels toggles the same word-2 bits via
     * sound_cmd_reserve_channels but first tests for an already-reserved overlap. */
    if (channelMask == 0) {
        return;
    }
    sound_cmd_release_channels(channelMask, 0);
    (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_RESERVED] &= ~channelMask;
}

/* Clear the given playback-channel bits from the sound allocator's channel mask
 * (word 0 of the tracker). NOTE (same execution): this is the same one-line
 * `&= ~mask` bit-clear used by sound_release_channels and hud_graphic_channel_release,
 * but on the mask word and with no sound command enqueued. */
void sound_clear_channel_mask(s32 channelMask) {
    extern s32 g_sound_alloc_tracker;
    (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_MASK] &= ~channelMask;
}

/* Reserve the lowest free HUD graphic stream channel (0-7): scan the taken-channel
 * mask for the first clear bit, set it and return its index, or -1 when all eight
 * channels are taken. NOTE (same execution): no other matched function allocates
 * a channel with this lowest-free-bit scan; hud_graphic_channel_release frees a single bit of
 * the same mask word. */
s32 hud_graphic_channel_acquire(void) {
    extern s32 g_sound_alloc_tracker;
    s32 channel;
    s32 bit = 1;

    for (channel = 0; channel < SOUND_GRAPHIC_CHANNEL_COUNT; channel++, bit <<= 1) {
        if (!((&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_TAKEN] & bit)) {
            (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_TAKEN] |= bit;
            return channel;
        }
    }
    return -1;
}

/* Release one HUD graphic stream channel: clear bit `channel` in the taken-channel
 * mask and return the new mask. NOTE (same execution): hud_graphic_channel_acquire
 * sets a bit in this same SOUND_ALLOC_WORD_TAKEN word. */
s32 hud_graphic_channel_release(s32 channel) {
    extern s32 g_sound_alloc_tracker;
    s32 takenMask;

    takenMask = (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_TAKEN] & ~(1 << channel);
    (&g_sound_alloc_tracker)[SOUND_ALLOC_WORD_TAKEN] = takenMask;
    return takenMask;
}

/* Zero the three words of the HUD sound allocator's channel tracker: the reserved
 * channel mask, the channel mask and the taken-channel mask.
 * NOTE (same execution): language_state_reset (main_0203DC24.c) has the same
 * zero-three-s32-fields shape but clears different offsets. */
void sound_alloc_tracker_reset(void) {
    extern s32 g_sound_alloc_tracker;

    M2C_FIELD(&g_sound_alloc_tracker, s32 *, SOUND_ALLOC_WORD_RESERVED * 4) = 0;
    M2C_FIELD(&g_sound_alloc_tracker, s32 *, SOUND_ALLOC_WORD_MASK * 4) = 0;
    M2C_FIELD(&g_sound_alloc_tracker, s32 *, SOUND_ALLOC_WORD_TAKEN * 4) = 0;
}

/* Store the playback channel byte for one HUD sound slot in the parallel per-slot
 * channel array. NOTE (same execution): hud_sound_slot_set_sound_id writes the adjacent
 * s32 id field of the same slot record with this identical SOUND_HUD_SLOT_SIZE stride. */
void hud_sound_slot_set_channel(s32 slotIndex, s8 channel) {
    extern M2C_UNK g_hud_sound_slot_channels;
    *((u8 *)&g_hud_sound_slot_channels + (slotIndex * SOUND_HUD_SLOT_SIZE)) = channel;
}

/* Cache the number of archive sound entries for one HUD sound slot: zero-extend
 * the count to 16 bits and store it in that slot's u32 word of the parallel
 * per-slot count array, using the SOUND_HUD_SLOT_SIZE stride.
 * NOTE (same execution): hud_sound_slot_set_sound_id writes the adjacent per-slot
 * array with the identical slot-stride indexing, but stores its argument as a
 * raw s32 instead of a zero-extended u16. */
void hud_sound_slot_set_count(s32 slotIndex, s32 entryCount) {
    extern M2C_UNK g_hud_sound_slot_counts;
    *(u32 *)((u8 *)&g_hud_sound_slot_counts + (slotIndex * SOUND_HUD_SLOT_SIZE)) = (u16)entryCount;
}

/* Cache the archive sound id for one HUD sound slot in that slot's word of the
 * parallel g_hud_sound_slot_ids array, indexed with the SOUND_HUD_SLOT_SIZE stride.
 * NOTE (same execution): hud_sound_slot_set_count and hud_sound_slot_set_channel use
 * the identical stride-indexed store, but write a zero-extended u16 count to the
 * count array and a u8 channel to the channel array. */
void hud_sound_slot_set_sound_id(s32 slotIndex, s32 soundId) {
    extern M2C_UNK g_hud_sound_slot_ids;
    *(s32 *)((u8 *)&g_hud_sound_slot_ids + (slotIndex * SOUND_HUD_SLOT_SIZE)) = soundId;
}

/* Loads one archive sound payload into a managed HUD sound entry: allocates an
 * entry with a SOUND_HUD_ENTRY_PREFIX prefix from the given archive allocator,
 * builds the sound manager over the payload with hud_sound_manager_build, caches
 * the manager and owning slot index in the prefix, and appends the entry to that
 * slot's free-voice list. Returns 0 if either allocation fails. NOTE (same
 * execution): item_archive_load_data, item_effect_payload_load and fs_overlay_load_data
 * share the allocate-then-load skeleton but use a different prefix size;
 * hud_sound_entry_release is the matching release callback. */
s32 hud_sound_entry_load(s32 slotIndex, void *allocator, s32 payloadSize) {
    void *managed_object_alloc(void *, s32, void *, s32, s32);
    s32 hud_sound_manager_build(void *, s32);
    void sound_list_append(void *, void *);
    extern void hud_sound_entry_release(void *);
    extern M2C_UNK g_hud_sound_slots;
    void *entry;
    s32 manager;

    entry = managed_object_alloc(allocator, payloadSize + SOUND_HUD_ENTRY_PREFIX, (void *)hud_sound_entry_release, 0, 0);
    if (entry == NULL) {
        return 0;
    }

    M2C_FIELD(entry, s32 *, SOUND_HUD_ENTRY_ENV) = 0;
    M2C_FIELD(entry, s32 *, SOUND_HUD_ENTRY_SLOT) = slotIndex;
    M2C_FIELD(entry, s32 *, SOUND_HUD_ENTRY_MANAGER) = 0;

    manager = hud_sound_manager_build((u8 *)entry + SOUND_HUD_ENTRY_PREFIX, payloadSize);
    if (manager == 0) {
        return 0;
    }

    M2C_FIELD(entry, s32 *, SOUND_HUD_ENTRY_MANAGER) = manager;
    sound_list_append((slotIndex * SOUND_HUD_SLOT_SIZE) + (u8 *)&g_hud_sound_slots + SOUND_HUD_SLOT_FREE, entry);
    return 1;
}

/* Clear one HUD icon sound-voice handle: store zero into the single handle word so
 * the icon no longer references its voice (done for both icon handle records when a
 * load session begins). NOTE (same execution): hud_graphic_slot_handle_reset (main_02107A88.c) clears
 * a HUD graphic-slot handle with the same 3-instruction zero-word store; the two
 * differ only in which handle record their callers pass. */
void hud_icon_voice_handle_clear(void **voiceHandle) {
    *voiceHandle = 0;
}

/* Clear a HUD sound voice handle: an empty handle is left alone; otherwise the
 * voice's back-pointer to the handle (SOUND_VOICE_HANDLE) and the handle slot
 * itself are both zeroed, breaking the link from either side.
 * NOTE (same execution): hud_graphic_slot_handle_clear does the same
 * null-check-then-clear-handle-link for graphic slots; ref_handle_mark_release
 * empties a handle slot but sets a release flag on the object. */
void hud_sound_voice_handle_clear(void **voiceHandle) {
    if (voiceHandle[0] == 0) {
        return;
    }
    *(s32 *)(*(void * volatile *)voiceHandle) = 0;
    voiceHandle[0] = 0;
}

u16 hud_sound_slot_get_active_voices(s32 slotIndex) {
    extern M2C_UNK g_hud_sound_slot_active_voices;
    /* Return how many voices are currently playing in one HUD sound slot: the u16
     * count lives at +8 of that slot's 36-byte record.
     * NOTE (same execution): no byte-identical twin; hud_icon_sound_request reads
     * slots 0 and 1 through this getter, and the sibling per-slot setters write the
     * other fields at the same SOUND_HUD_SLOT_SIZE stride. */
    return *(u16 *)((u8 *)&g_hud_sound_slot_active_voices + (slotIndex * SOUND_HUD_SLOT_SIZE));
}

void hud_sound_voice_set_volume_idx_b(void **voiceHandle, s8 volumeIndex) {
    /* Set the voice's secondary volume-table index (+64) when the handle is live;
     * a null handle is ignored. NOTE (same execution): hud_sound_voice_set_notify
     * and hud_sound_voice_set_owner share this null-handle guard. */
    if (voiceHandle[0] != 0) {
        ((char *)(*(void * volatile *)voiceHandle))[SOUND_VOICE_VOLUME_IDX_B] = volumeIndex;
    }
}

/* Forward a sound item's notify byte to the mixer channel of its HUD voice: a null
 * handle is ignored, otherwise the voice's channel index (SOUND_VOICE_CHANNEL) and
 * the notify value are written as a mode-4, one-word mixer command.
 * NOTE (same execution): no byte-identical twin; hud_sound_voice_set_owner and the
 * other voice-handle setters/getters share only the same null-handle guard. */
void hud_sound_voice_set_notify(void **voiceHandle, u8 notifyValue) {
    void sound_cmd_set_channel_notify(u8, u8);

    if (voiceHandle[0] != NULL) {
        sound_cmd_set_channel_notify(((u8 *)(*(void * volatile *)voiceHandle))[SOUND_VOICE_CHANNEL], notifyValue);
    }
}

/* Stamp a HUD sound voice handle with its owner: tag the owner words valid (2 at
 * +52) and store the owner id/sub-id at +56/+58. NOTE (same execution): no
 * byte-identical twin; hud_sound_voice_get_owner_id / hud_sound_voice_get_owner_sub_id read these same words back
 * and hud_sound_voice_handle_clear shares the null-handle guard. */
void hud_sound_voice_set_owner(void **voiceHandle, s16 ownerId, s16 ownerSubId) {
    if (voiceHandle[0] == NULL) {
        return;
    }
    ((s16 *)(*(void * volatile *)voiceHandle))[SOUND_VOICE_OWNER_TAG / 2] = SOUND_VOICE_OWNER_TAG_VALUE;
    ((s16 *)(*(void * volatile *)voiceHandle))[SOUND_VOICE_OWNER_ID / 2] = ownerId;
    ((s16 *)(*(void * volatile *)voiceHandle))[SOUND_VOICE_OWNER_SUB_ID / 2] = ownerSubId;
}

/* Reads back the owner id stamped on a HUD sound voice handle: returns -1 for a
 * null handle or an invalid owner tag, otherwise the owner id at +56.
 * NOTE (same execution): hud_sound_voice_get_owner_sub_id is the same guard and
 * read for the adjacent owner sub-id; hud_sound_voice_handle_clear shares the
 * null-handle guard. */
s32 hud_sound_voice_get_owner_id(void **handle) {
    u16 *words;
    if (handle[0] == NULL) {
        return -1;
    }
    words = (u16 *)(*(void * volatile *)handle);
    if (words[SOUND_VOICE_OWNER_TAG / 2] != SOUND_VOICE_OWNER_TAG_VALUE) {
        return -1;
    }
    return words[SOUND_VOICE_OWNER_ID / 2];
}

/* Return the owner sub-id stamped on a HUD sound voice handle, or -1 when the
 * handle is null or its owner tag is not valid.
 * NOTE (same execution): hud_sound_voice_get_owner_id is the same null/tag guard
 * reading the owner id at +56; hud_sound_voice_handle_clear shares the null guard. */
s32 hud_sound_voice_get_owner_sub_id(void **voiceHandle) {
    u16 *ptr;
    if (voiceHandle[0] == NULL) {
        return -1;
    }
    ptr = (u16 *)(*(void * volatile *)voiceHandle);
    if (ptr[SOUND_VOICE_OWNER_TAG / 2] != SOUND_VOICE_OWNER_TAG_VALUE) {
        return -1;
    }
    return ptr[SOUND_VOICE_OWNER_SUB_ID / 2];
}

/* Seeds the one-time sound subsystem pools: empties the active and free voice
 * lists, fills the free list with the 16 reusable voice objects, and initializes
 * the 32 per-HUD sound slots with empty voice/free lists and default limits.
 * NOTE (same execution): no other matched function performs this seeding pass. */
void sound_voice_pools_init(void) {
    void sound_list_init(void *, s32);
    void sound_list_append(void *, void *);
    extern M2C_UNK g_sound_voice_list, g_sound_voice_free_list, g_sound_voice_pool, g_hud_sound_slots;
    s32 i; u8 *voice; u8 *slot;

    sound_list_init(&g_sound_voice_list, SOUND_VOICE_STRIDE);
    sound_list_init(&g_sound_voice_free_list, SOUND_VOICE_STRIDE);
    voice = (u8 *)&g_sound_voice_pool;
    for(i = 0; i < SOUND_VOICE_POOL_COUNT; i++) {
        voice[SOUND_VOICE_STATE] = 0;
        voice[SOUND_VOICE_CHANNEL] = (u8)i;
        sound_list_append(&g_sound_voice_free_list, voice);
        voice += SOUND_VOICE_OBJ_SIZE;
    }
    slot = (u8 *)&g_hud_sound_slots;
    for(i = 0; i < SOUND_HUD_SLOT_COUNT; i++) {
        sound_list_init(slot + SOUND_HUD_SLOT_VOICES, SOUND_HUD_VOICE_NEXT);
        sound_list_init(slot + SOUND_HUD_SLOT_FREE, SOUND_HUD_FREE_NEXT);
        slot[SOUND_HUD_SLOT_VOLUME] = 127;
        *(s32 *)(slot + SOUND_HUD_SLOT_MAX_VOICES) = 1;
        *(s32 *)(slot + SOUND_HUD_SLOT_FIELD_28) = 0;
        slot += SOUND_HUD_SLOT_SIZE;
    }
}

/* Advances every active sound voice: releases voices whose sequence id has been
 * reached on an unmasked channel, otherwise advances the envelope, sums four
 * volume-table entries, clamps and writes the channel volume, then handles the
 * stop-after-envelope and stop-pending flags.  No other function has the same
 * execution.  Of its helpers, the envelope-finished check sound_env_finished is
 * identical to fx_greater_equal; sound_env_advance advances the same envelope step
 * counter used by the other envelope users. */
void sound_voices_update(void) {
    void sound_voice_release(void *);
    void sound_voice_stop(void *);
    M2C_UNK sound_cmd_push_channel_volume(u8, s32);
    M2C_UNK sound_list_next();
    u32 sound_channel_mask(void);
    s32 sound_seq_id_reached(s32);
    void sound_env_advance(void *);
    s32 sound_env_interpolate(void *);
    s32 sound_env_finished(void *);
    void sound_cmd_clear_channel(u8);
    extern M2C_UNK g_sound_voice_list;
    s32 vol_min;
    s16 *volume_table;
    u8 *voice;
    u8 *next_voice;
    s32 volume;
    s32 vol_b;
    s32 vol_a;
    s32 env_volume;
    u32 channel_mask;

    channel_mask = sound_channel_mask();
    voice = (void *)sound_list_next(&g_sound_voice_list, 0);
    if (voice == NULL) return;
    vol_min = SOUND_VOLUME_MIN;
    volume_table = g_sound_volume_table;
    do {
        next_voice = (void *)sound_list_next(&g_sound_voice_list, (s32)voice);
        if (voice[SOUND_VOICE_REACHED] == 0 && sound_seq_id_reached(*(s32 *)(voice + SOUND_VOICE_SEQ_ID)) != 0)
            voice[SOUND_VOICE_REACHED] = 1;
        if (voice[SOUND_VOICE_REACHED] != 0 && !(channel_mask & (1 << voice[SOUND_VOICE_CHANNEL]))) {
            sound_voice_release(voice);
        } else {
            sound_env_advance(voice + SOUND_VOICE_ENVELOPE);
            volume = volume_table[voice[SOUND_VOICE_VOLUME_IDX_A]];
            vol_b = volume_table[voice[SOUND_VOICE_VOLUME_IDX_B]];
            vol_a = volume_table[(*(u8 **)(voice + SOUND_VOICE_INFO))[SOUND_VOICE_INFO_VOL_IDX]];
            env_volume = volume_table[sound_env_interpolate(voice + SOUND_VOICE_ENVELOPE) >> 8];
            volume = env_volume + (vol_a + (vol_b + volume));
            if (volume < vol_min) volume = vol_min;
            else if (volume > SOUND_VOLUME_MAX) volume = SOUND_VOLUME_MAX;
            if (volume != *(s16 *)(voice + SOUND_VOICE_VOLUME)) {
                sound_cmd_push_channel_volume(voice[SOUND_VOICE_CHANNEL], volume);
                *(s16 *)(voice + SOUND_VOICE_VOLUME) = volume;
            }
            if (voice[SOUND_VOICE_STATE] == 2 && sound_env_finished(voice + SOUND_VOICE_ENVELOPE) != 0)
                sound_voice_stop(voice);
            if (voice[SOUND_VOICE_STOP_PENDING] != 0) {
                sound_cmd_clear_channel(voice[SOUND_VOICE_CHANNEL]);
                voice[SOUND_VOICE_STOP_PENDING] = 0;
            }
        }
        voice = next_voice;
    } while (next_voice != NULL);
}

/* Allocates a sound voice for one HUD sound slot: detaches any voice already on the
 * handle, and if the slot is full steals its lowest-priority voice when the new
 * priority is high enough, then acquires a free voice and links it to the handle.
 * NOTE (same execution): no byte-identical twin; acquire_hud_graphic_slot follows a
 * similar handle-acquire skeleton for graphic slots, while the priority-steal
 * allocator sound_voice_acquire is shared with the voice mixer helpers. */
void *hud_sound_voice_alloc(void **voiceHandle, s32 slotIndex, s32 priority) {
    void hud_sound_voice_handle_clear(void **);
    void *sound_voice_acquire(s32);
    void hud_sound_slot_insert_voice(s32, void *);
    void sound_voice_stop(void *);
    M2C_UNK sound_list_next(void *, s32);
    extern M2C_UNK g_hud_sound_slots;
    void *slot;
    void *lowestVoice;
    void *voice;

    slot = (u8 *)&g_hud_sound_slots + (slotIndex * SOUND_HUD_SLOT_SIZE);
    if (*voiceHandle != NULL) {
        hud_sound_voice_handle_clear(voiceHandle);
    }
    if (*(u16 *)((u8 *)slot + SOUND_HUD_SLOT_ACTIVE_VOICES) >= *(u32 *)((u8 *)slot + SOUND_HUD_SLOT_MAX_VOICES)) {
        lowestVoice = (void *)sound_list_next(slot, 0);
        if (lowestVoice == NULL) {
            return NULL;
        }
        if (priority < (s32)*(u8 *)((u8 *)lowestVoice + SOUND_VOICE_PRIORITY)) {
            return NULL;
        }
        sound_voice_stop(lowestVoice);
    }
    voice = sound_voice_acquire(priority);
    if (voice == NULL) {
        return NULL;
    }
    hud_sound_slot_insert_voice((s32)slot, voice);
    *(void ***)voice = voiceHandle;
    *voiceHandle = voice;
    return voice;
}

/* Tail-call thunk forwarding a HUD sound voice to sound_voice_release; used to roll
 * back a just-allocated voice when its effect object fails to load.
 * NOTE (same execution): a one-line forwarder like hud_set_value_thunk and the
 * release tail in sound_voice_stop. */
void sound_voice_release_thunk(void *voice) {
    void sound_voice_release(void *);
    sound_voice_release(voice);
}

/* Switches a voice's channel on with sound command 2, sends command 9 to all channels
 * when the owning HUD slot's field-28 word is nonzero, resets the voice's playback
 * flags and envelope, then stamps its sequence id and raises its state flags.
 * NOTE (same execution): sound_cmd_start_voice and sound_cmd_send_voice_param share
 * the sound_cmd_enqueue tail with the other one-line wrappers (only the command id
 * differs); the envelope clear in hud_sound_voice_reset_playback has the same
 * execution as sound_env_zero / zero_four_words. */
void hud_sound_voice_start(void *voice) {
    void sound_cmd_start_voice(u8);
    void sound_cmd_send_voice_param(u8, s32, s32);
    void hud_sound_voice_reset_playback(void *);
    s32 sound_cmd_get_seq_id(void);
    void *slot;
    s32 slotParam;

    slot = *(void **)((u8 *)voice + SOUND_VOICE_SLOT);
    sound_cmd_start_voice(*(u8 *)((u8 *)voice + SOUND_VOICE_CHANNEL));
    slotParam = *(s32 *)((u8 *)slot + SOUND_HUD_SLOT_FIELD_28);
    if (slotParam != 0) {
        sound_cmd_send_voice_param(*(u8 *)((u8 *)voice + SOUND_VOICE_CHANNEL), SOUND_CMD_ALL_CHANNELS, slotParam);
    }
    hud_sound_voice_reset_playback(voice);
    *(s32 *)((u8 *)voice + SOUND_VOICE_SEQ_ID) = sound_cmd_get_seq_id();
    *(u8 *)((u8 *)voice + SOUND_VOICE_STOP_PENDING) = 1;
    *(u8 *)((u8 *)voice + SOUND_VOICE_STATE) = 1;
}

/* Take the first free managed sound entry from HUD slot `slotIndex`, attach it to
 * `voice` (each records a pointer to the other), flush the entry manager's pending
 * callbacks and return that manager, or 0 when the slot has no free entry.
 * NOTE (same execution): no other function moves a slot's free entry onto a voice;
 * sound_voice_release performs the reverse unlink back into SOUND_HUD_SLOT_FREE. */
/* Attaches a free managed sound entry from one HUD slot to a voice: pops the
 * first entry off the slot's free list, stores the voice as its owner and a
 * back-pointer to the entry on the voice, flushes the entry's pending manager
 * callbacks and returns that manager (0 when the slot has no free entry).
 * NOTE (same execution): no other matched function binds a free entry this way;
 * item_sublist_stream_pop/hud_sound_list_pop pop the first node of other lists without the
 * entry/voice binding. */
s32 hud_sound_voice_attach_entry(s32 slotIndex, void *voice) {
    M2C_UNK sound_list_next(void *, s32);
    void sound_list_remove(void *, void *);
    void sound_env_flush_pending(s32);
    extern M2C_UNK g_hud_sound_slots;
    void *slot;
    void *entry;

    slot = (u8 *)&g_hud_sound_slots + (slotIndex * SOUND_HUD_SLOT_SIZE);
    entry = (void *)sound_list_next((u8 *)slot + SOUND_HUD_SLOT_FREE, 0);
    if (entry == NULL) {
        return 0;
    }
    sound_list_remove((u8 *)slot + SOUND_HUD_SLOT_FREE, entry);
    *(void **)((u8 *)entry + SOUND_HUD_ENTRY_ENV) = voice;
    *(void **)((u8 *)voice + SOUND_VOICE_ENTRY) = entry;
    sound_env_flush_pending(*(s32 *)((u8 *)entry + SOUND_HUD_ENTRY_MANAGER));
    return *(s32 *)((u8 *)entry + SOUND_HUD_ENTRY_MANAGER);
}

/* Clear a voice's playback flags and cached volumes, then zero its envelope and
 * snap it to full volume in one step, readying the voice for a new note.
 * NOTE (same execution): sound_env_clear (sound_env_zero) zeroes the same four
 * envelope words as zero_four_words, and hud_graphic_setup calls this same
 * clear-then-reset pair on a graphic slot's envelope. */
void hud_sound_voice_reset_playback(void *voice) {
    void sound_env_clear(void *);
    void sound_env_reset(void *, s32, s32);

    M2C_FIELD(voice, s8 *, SOUND_VOICE_FLAG_B) = 0;
    M2C_FIELD(voice, s8 *, SOUND_VOICE_REACHED) = 0;
    M2C_FIELD(voice, s8 *, SOUND_VOICE_STOP_PENDING) = 0;
    M2C_FIELD(voice, s16 *, SOUND_VOICE_PLAY_PARAM) = 0;
    M2C_FIELD(voice, s16 *, SOUND_VOICE_VOLUME) = 0;
    M2C_FIELD(voice, s8 *, SOUND_VOICE_VOLUME_IDX_B) = 127;
    M2C_FIELD(voice, s8 *, SOUND_VOICE_VOLUME_IDX_A) = 127;
    sound_env_clear((u8 *)voice + SOUND_VOICE_ENVELOPE);
    sound_env_reset((u8 *)voice + SOUND_VOICE_ENVELOPE, SOUND_ENV_VOLUME_FULL, 1);
}

/* Insert `voice` into a HUD slot's allocated-voice sound list, keeping that list
 * ordered from highest to lowest SOUND_VOICE_PRIORITY: walk past every voice whose
 * priority is at least as high, insert ahead of the first lower-priority voice, and
 * record the slot as the voice's SOUND_VOICE_SLOT back-pointer.
 * NOTE (same execution): sound_voice_insert_by_priority runs the identical priority
 * walk on the global g_sound_voice_list; this one targets a HUD slot list and also
 * stores the slot back-pointer on the voice. */
void hud_sound_slot_insert_voice(s32 slot, void *voice) {
    void *nextVoice;

    nextVoice = sound_list_next(slot, 0);
    if (nextVoice != NULL) {
find_insert_point:
        if ((u32) M2C_FIELD(voice, u8 *, SOUND_VOICE_PRIORITY) >= (u32) M2C_FIELD(nextVoice, u8 *, SOUND_VOICE_PRIORITY)) {
            nextVoice = sound_list_next(slot);
            if (nextVoice != NULL) {
                goto find_insert_point;
            }
        }
    }
    sound_list_insert_before(slot, nextVoice, voice);
    M2C_FIELD(voice, s32 *, SOUND_VOICE_SLOT) = slot;
}

/* Insert an active voice into g_sound_voice_list ahead of the first voice with a
 * strictly higher SOUND_VOICE_PRIORITY, keeping the global list ordered from
 * highest to lowest priority for the mixer pass.  NOTE: no byte-identical twin;
 * hud_sound_slot_insert_voice runs the same priority walk on a HUD slot's own
 * voice list and additionally stores the slot back-pointer on the voice. */
void sound_voice_insert_by_priority(void *voice) {
    M2C_UNK sound_list_insert_before(M2C_UNK *, void *, void *);
    extern M2C_UNK g_sound_voice_list;
    void *nextVoice;

    nextVoice = sound_list_next(&g_sound_voice_list, 0);
    if (nextVoice != NULL) {
find_insert_point:
        if ((u32) M2C_FIELD(voice, u8 *, SOUND_VOICE_PRIORITY) >= (u32) M2C_FIELD(nextVoice, u8 *, SOUND_VOICE_PRIORITY)) {
            nextVoice = sound_list_next(&g_sound_voice_list);
            if (nextVoice != NULL) {
                goto find_insert_point;
            }
        }
    }
    sound_list_insert_before(&g_sound_voice_list, nextVoice, voice);
}

void sound_voice_release(void *);

void sound_voice_stop(void *voice) {
    M2C_UNK sound_cmd_stop_channel(u8);
    M2C_UNK sound_cmd_push_channel_volume(u8, s32);

    /* Stop a finished voice: when it was in the "stop after envelope" state, fade
     * its hardware channel down to the minimum dB volume, then stop the channel and
     * hand the voice back to the free list.
     * NOTE (same execution): the trailing sound_voice_release is the same teardown
     * used by sound_voice_release_thunk (the one-line release wrapper) and the mixer's release
     * branch; the two commands are the shared one-line sound_cmd_enqueue wrappers
     * (stop-channel and push-volume) that differ from the others only in their id. */
    if (M2C_FIELD(voice, u8 *, SOUND_VOICE_STATE) == 2) {
        sound_cmd_push_channel_volume(M2C_FIELD(voice, u8 *, SOUND_VOICE_CHANNEL), SOUND_HW_VOLUME_MIN_DB);
    }
    sound_cmd_stop_channel(M2C_FIELD(voice, u8 *, SOUND_VOICE_CHANNEL));
    sound_voice_release(voice);
}

/* Acquire a reusable sound voice at the requested priority: take one from the
 * free list, or steal the lowest-priority active voice when the pool is empty
 * (refusing when it outranks the request), then set the priority and insert the
 * voice back into the active list ordered by priority.
 * NOTE (same execution): the free-first/priority-steal fallback mirrors the
 * check hud_sound_voice_alloc runs on the HUD slot's own voice list just before
 * calling this allocator; both reject a request below the lowest voice's
 * priority and otherwise stop that voice.
 */
void *sound_voice_acquire(s32 priority) {
    M2C_UNK sound_list_next(void *, s32);
    void sound_list_remove(void *, void *);
    void sound_voice_stop(void *);
    void sound_voice_insert_by_priority(void *);
    extern M2C_UNK g_sound_voice_free_list;
    extern M2C_UNK g_sound_voice_list;
    void *voice;

    voice = (void *)sound_list_next(&g_sound_voice_free_list, 0);
    if (voice == NULL) {
        voice = (void *)sound_list_next(&g_sound_voice_list, 0);
        if (priority < (s32)*(u8 *)((u8 *)voice + SOUND_VOICE_PRIORITY)) {
            return NULL;
        }
        sound_voice_stop(voice);
    }
    sound_list_remove(&g_sound_voice_free_list, voice);
    *(u8 *)((u8 *)voice + SOUND_VOICE_PRIORITY) = (u8)priority;
    sound_voice_insert_by_priority(voice);
    return voice;
}

/* Release a sound voice: clear its owner handle, unlink it from the HUD slot's
 * allocated-voice list, return the managed sound entry it was using to that slot's
 * free list, then move the voice from the global active list to the free list and
 * reset its state.  NOTE (same execution): the one-line voice-stop wrapper in this
 * file only tail-calls this helper, and sound_voice_stop performs the same release
 * after its channel-stop commands; no other matched function has this teardown. */
void sound_voice_release(void *voiceArg) {
    void sound_list_remove(void *, void *);
    void sound_list_append(void *, void *);
    extern M2C_UNK g_sound_voice_list;
    extern M2C_UNK g_sound_voice_free_list;
    void *voice = voiceArg;
    void **handle;
    void *slotVoices;
    void *entry;

    handle = *(void ***)voice;
    if (handle != NULL) {
        *handle = NULL;
        *(void **)voice = NULL;
    }
    slotVoices = *(void **)((u8 *)voice + SOUND_VOICE_SLOT);
    sound_list_remove(slotVoices, voice);
    *(void **)((u8 *)voice + SOUND_VOICE_SLOT) = NULL;
    entry = *(void **)((u8 *)voice + SOUND_VOICE_ENTRY);
    if (entry != NULL) {
        sound_list_append((u8 *)slotVoices + SOUND_HUD_SLOT_FREE, entry);
        *(void **)(*(u8 **)((u8 *)voice + SOUND_VOICE_ENTRY) + SOUND_HUD_ENTRY_ENV) = NULL;
        *(void **)((u8 *)voice + SOUND_VOICE_ENTRY) = NULL;
    }
    sound_list_remove(&g_sound_voice_list, voice);
    sound_list_append(&g_sound_voice_free_list, voice);
    *(u8 *)((u8 *)voice + SOUND_VOICE_STATE) = 0;
}

/* Release a managed HUD sound entry (hud_sound_entry_release): flush and destroy
 * its sound manager, then clear the attached voice's entry back-pointer when the
 * entry is still owned by a voice, or unlink a detached entry from its HUD slot's
 * free list. No-op when no manager was built. NOTE (same execution):
 * sound_voice_release performs the mirror-image unlink and back-pointer clear for
 * the voice side; no other matched function frees the manager this way. */
void func_02105dc8(void *entry) {
    M2C_UNK hud_sound_manager_free();
    extern M2C_UNK g_hud_sound_slots;
    void *voice;

    if (M2C_FIELD(entry, s32 *, SOUND_HUD_ENTRY_MANAGER) == 0) {
        return;
    }
    hud_sound_manager_free();
    voice = M2C_FIELD(entry, void **, SOUND_HUD_ENTRY_ENV);
    if (voice != NULL) {
        M2C_FIELD(voice, s32 *, SOUND_VOICE_ENTRY) = 0;
        return;
    }
    sound_list_remove((M2C_FIELD(entry, s32 *, SOUND_HUD_ENTRY_SLOT) * SOUND_HUD_SLOT_SIZE) + (s32)&g_hud_sound_slots + SOUND_HUD_SLOT_FREE, entry);
}

/* Prepare one reusable HUD graphic slot for armed playback: on the first call
 * initialise the list of armed objects, then install the slot's two intrusive
 * sound-link callbacks (environment install on the front node, buffer flush on
 * the back node) with the slot as their argument, clear its channel mask and
 * part count, and clear the active/running bits of its playback state word.
 * NOTE (same execution): the one-time guard is the same init-once pattern used
 * by hud_sound_system_init and hud_graphic_system_init; the two link nodes use
 * the same intrusive layout as every sound_link_push_front/back node. */
void hud_graphic_slot_init(void *slot) {
    void sound_list_init(void *, s32);
    extern void hud_graphic_cancel_and_flush(void);
    extern void hud_graphic_flush_and_release_channel(void);
    extern s32 g_hud_graphic_list_initialized;
    extern M2C_UNK g_hud_graphic_list;

    if (g_hud_graphic_list_initialized == 0) {
        sound_list_init(&g_hud_graphic_list, 0);
        g_hud_graphic_list_initialized = 1;
    }
    *(void **)((u8 *)slot + HUD_GRAPHIC_PLAY_CB) = (void *)hud_graphic_cancel_and_flush;
    *(void **)((u8 *)slot + HUD_GRAPHIC_PLAY_ARG) = slot;
    *(void **)((u8 *)slot + HUD_GRAPHIC_STOP_CB) = (void *)hud_graphic_flush_and_release_channel;
    *(void **)((u8 *)slot + HUD_GRAPHIC_STOP_ARG) = slot;
    *(s32 *)((u8 *)slot + HUD_GRAPHIC_CHANNEL_MASK) = 0;
    *(s32 *)((u8 *)slot + HUD_GRAPHIC_PART_COUNT) = 0;
    *(s32 *)((u8 *)slot + HUD_GRAPHIC_STATE) &= ~HUD_GRAPHIC_STATE_ACTIVE;
    *(s32 *)((u8 *)slot + HUD_GRAPHIC_STATE) &= ~HUD_GRAPHIC_STATE_RUNNING;
}

/* Copy a streamed graphic's part ids into its playback object, build the channel
 * bitmask they need, reserve those channels and store the count and mask.
 * NOTE (same execution): no byte-identical whole-function twin;
 * hud_graphic_start_playback walks the same +HUD_GRAPHIC_PART_IDS array and
 * hud_graphic_set_part_level issues the same 1<<partId command for a single part;
 * sound_reserve_channels is the acquire counterpart of hud_graphic_stop_playback. */
s32 hud_graphic_set_parts(void *graphic, s32 partCount, u8 *partIds) {
    s32 sound_reserve_channels(s32);
    register s32 count = partCount;
    register s32 channelMask = 0;
    register void *slot = graphic;
    register s32 i = 0;
    register u8 *dst = (u8 *)slot;
    if (count > 0) {
        do {
            register u8 partId = partIds[i];
            dst[i + HUD_GRAPHIC_PART_IDS] = partId;
            partId = partIds[i];
            channelMask |= 1 << partId;
            i++;
        } while (i < count);
    }
    if (sound_reserve_channels(channelMask) == 0) return 0;
    *(s32 *)((u8 *)slot + HUD_GRAPHIC_PART_COUNT) = count;
    *(s32 *)((u8 *)slot + HUD_GRAPHIC_CHANNEL_MASK) = channelMask;
    return 1;
}

void hud_graphic_stop_playback(void *graphic) {
    void sound_release_channels(s32);

    /* Stop a HUD graphic's streamed playback: if any channels are still reserved,
     * release them together and clear the slot's channel mask and part count.
     * NOTE (same execution): hud_graphic_slot_init clears this same pair of fields
     * during setup, and sound_reserve_channels is the matching acquire counterpart. */
    if (M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_CHANNEL_MASK) == 0) {
        return;
    }
    sound_release_channels(M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_CHANNEL_MASK));
    M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_CHANNEL_MASK) = 0;
    M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_PART_COUNT) = 0;
}

#pragma push
#pragma optimization_level 3
s32 hud_graphic_start_playback(s32 graphic, s32 mode, s32 basePosition, s32 streamSize, u32 bufferScale, s32 channelCount, s32 refillCallback, s32 callbackArg) {
    void hud_graphic_stop_playback_if_active(void *);
    s32 u32_divmod(s32, s32);
    s32 hud_graphic_channel_acquire(void);
    void snd_set_voice_params(s32, s32, s32, s32, s32, u32, s32, s32, s32, s32);
    void snd_set_voice_callback(s32, s32, s32, s32, s32);
    void sound_list_append(void *, void *);
    void *fs_irq_disable(void);
    void hud_graphic_buffer_done(M2C_UNK);
    M2C_UNK hud_graphic_advance_buffers(M2C_UNK, M2C_UNK);
    void fs_irq_restore(void *);
    extern M2C_UNK g_hud_graphic_part_table;
    extern M2C_UNK g_hud_graphic_list;
    u32 bufferSize;
    s32 playbackScale, partIndex, zero, irqState;

    /* Arm one HUD graphic for streamed playback: derive its fixed-point step from
     * the stream size and channel count, reserve a sound channel, seed each part's
     * base position and register the refill callback. Same execution note: no other
     * routine arms playback this way; hud_graphic_buffer_done merely forwards to
     * hud_graphic_advance_buffers with its stop flag set. */
    if ((((*(s32 *)(graphic + HUD_GRAPHIC_STATE)) << 31) >> 31) != 0) hud_graphic_stop_playback_if_active((void *)graphic);
    playbackScale = u32_divmod(streamSize, *(s32 *)(graphic + HUD_GRAPHIC_PART_COUNT) * (channelCount << HUD_GRAPHIC_STEP_SHIFT));
    playbackScale *= channelCount;
    *(s32 *)(graphic + HUD_GRAPHIC_STEP) = playbackScale << HUD_GRAPHIC_STEP_SHIFT;
    bufferSize = *(s32 *)(graphic + HUD_GRAPHIC_STEP);
    if (mode == HUD_GRAPHIC_MODE_MULTI) bufferSize >>= 1;
    bufferSize = u32_divmod(bufferScale * bufferSize, channelCount);
    *(s32 *)(graphic + HUD_GRAPHIC_CHANNEL) = hud_graphic_channel_acquire();
    if (*(s32 *)(graphic + HUD_GRAPHIC_CHANNEL) < 0) return 0;
    partIndex = 0;
    if (*(s32 *)(graphic + HUD_GRAPHIC_PART_COUNT) > 0) {
        playbackScale = bufferScale << HUD_GRAPHIC_STEP_SHIFT;
        zero = partIndex;
        do {
            s32 partId = *(u8 *)(graphic + partIndex + HUD_GRAPHIC_PART_IDS);
            *(s32 *)((u8 *)&g_hud_graphic_part_table + partId * HUD_GRAPHIC_PART_STRIDE) = *(s32 *)(graphic + HUD_GRAPHIC_STEP) * partIndex + basePosition;
            *(s32 *)((u8 *)&g_hud_graphic_part_table + partId * HUD_GRAPHIC_PART_STRIDE + HUD_GRAPHIC_PART_VOLUME_OFFSET) = zero;
            snd_set_voice_params(partId, mode, *(s32 *)((u8 *)&g_hud_graphic_part_table + partId * HUD_GRAPHIC_PART_STRIDE), 1, zero,
                          *(u32 *)(graphic + HUD_GRAPHIC_STEP) >> 2, 127, zero, playbackScale, 64);
            partIndex++;
        } while (partIndex < *(s32 *)(graphic + HUD_GRAPHIC_PART_COUNT));
    }
    snd_set_voice_callback(*(s32 *)(graphic + HUD_GRAPHIC_CHANNEL), bufferSize, bufferSize, (s32)hud_graphic_buffer_done, (void *)graphic);
    sound_list_append(&g_hud_graphic_list, (void *)graphic);
    *(s32 *)(graphic + HUD_GRAPHIC_MODE) = mode;
    *(s32 *)(graphic + HUD_GRAPHIC_CHANNEL_COUNT) = channelCount;
    *(s32 *)(graphic + HUD_GRAPHIC_REFILL_CB) = refillCallback;
    *(s32 *)(graphic + HUD_GRAPHIC_REFILL_ARG) = callbackArg;
    *(s32 *)(graphic + HUD_GRAPHIC_STEP_COUNTER) = 0;
    *(s32 *)(graphic + HUD_GRAPHIC_VOLUME_DB) = 0;
    *(s32 *)(graphic + HUD_GRAPHIC_STATE) = (*(s32 *)(graphic + HUD_GRAPHIC_STATE) & ~HUD_GRAPHIC_STATE_ACTIVE) | HUD_GRAPHIC_STATE_ACTIVE;
    irqState = (s32)fs_irq_disable();
    *(s32 *)(graphic + HUD_GRAPHIC_CHANNEL_COUNT) = 1;
    hud_graphic_advance_buffers((void *)graphic, 0);
    *(s32 *)(graphic + HUD_GRAPHIC_CHANNEL_COUNT) = channelCount;
    fs_irq_restore((void *)irqState);
    return 1;
}
#pragma pop
/* Re-arm streamed playback for a HUD graphic slot: issue the voice command for its
 * reserved channels, then — only when the playback state word isn't already marked
 * RUNNING — install the front/back sound link nodes and set RUNNING.  The early
 * return leaves an already-running graphic's nodes and state untouched.
 * NOTE (same execution): hud_graphic_cancel_and_flush and hud_graphic_flush_and_release_channel
 * use the same bit-1 RUNNING guard and channel-mask/channel operands (routed to
 * snd_cancel_voices and this function's command-12 wrapper respectively);
 * hud_graphic_stop_playback_if_active extracts bit 0 of that same state word. */
s32 hud_graphic_playback_restart(void *graphic) {
    M2C_UNK sound_cmd_stream_start(s32, M2C_UNK, s32, M2C_UNK);
    M2C_UNK sound_link_push_front(void *);
    M2C_UNK sound_link_push_back(void *);
    s32 state;
    s32 running;

    sound_cmd_stream_start(M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_CHANNEL_MASK), 0,
                  1 << M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_CHANNEL), 0);
    running = (s32)(M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_STATE) << 30) >> 31;
    if (running != 0) {
        return running;
    }
    sound_link_push_front(graphic + HUD_GRAPHIC_PLAY_CB);
    sound_link_push_back(graphic + HUD_GRAPHIC_STOP_CB);
    state = M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_STATE) | HUD_GRAPHIC_STATE_RUNNING;
    M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_STATE) = state;
    return state;
}

/* Stops streamed playback for a HUD graphic whose state word still has the
 * ACTIVE bit set; the sign-extended state<<31 tests that bit.
 * NOTE (same execution): hud_graphic_playback_restart tests RUNNING (bit 1) of
 * this same state word with the identical shift-and-sign-extend and installs the
 * playback link nodes; hud_graphic_cancel_and_flush shares that RUNNING guard. */
void hud_graphic_stop_playback_if_active(void *graphic) {
    void hud_graphic_playback_teardown(void *);
    if (((s32) (M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_STATE) << 31) >> 31) != 0) {
        hud_graphic_playback_teardown(graphic);
    }
}

void hud_graphic_apply_volume(void *graphicPtr, s32 volumeDb) {
    void sound_cmd_set_channel_volume(s32, s32, s32);
    s32 sound_volume_db_to_hw(s32);
    extern M2C_UNK g_hud_graphic_part_table;
    register u8 *graphic = (u8 *)graphicPtr;
    register u32 partId;
    register s32 partIndex;
    s32 hwVolume;

    /* Store a new streamed-playback volume, then for every part add its per-part
     * dB offset from the part table, convert to a packed hardware volume and
     * issue a channel-volume command. NOTE (same execution):
     * hud_graphic_advance_buffers walks this same count/+stride part-id loop
     * with the identical index increment, but advances buffer positions
     * instead of applying a volume. */
    *(s32 *)(graphic + HUD_GRAPHIC_VOLUME_DB) = volumeDb;
    partIndex = 0;
    if (*(s32 *)(graphic + HUD_GRAPHIC_PART_COUNT) > 0) {
        do {
            partId = graphic[partIndex + HUD_GRAPHIC_PART_IDS];
            hwVolume = sound_volume_db_to_hw(*(s32 *)(graphic + HUD_GRAPHIC_VOLUME_DB) + *(s32 *)((u8 *)&g_hud_graphic_part_table + (partId * HUD_GRAPHIC_PART_STRIDE) + HUD_GRAPHIC_PART_VOLUME_OFFSET));
            sound_cmd_set_channel_volume(1 << partId, hwVolume & 255, hwVolume >> 8);
            partIndex++;
        } while (partIndex < *(s32 *)(graphic + HUD_GRAPHIC_PART_COUNT));
    }
}

void hud_graphic_set_part_level(void *graphic, s32 partIndex, s32 level) {
    M2C_UNK sound_cmd_set_channel_level(s32, M2C_UNK);

    /* Set one HUD graphic part's sound-channel level: ignore part indices past the
     * graphic's part count, otherwise look up that part's id at +76 and enqueue
     * sound command 21 for its channel bit (1 << partId) with the supplied level.
     * NOTE (same execution): hud_graphic_apply_volume sends the related command 20
     * (a 16-bit volume) for every part at once; this targets a single indexed part. */
    if (partIndex > (s32) (M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_PART_COUNT) - 1)) {
        return;
    }
    sound_cmd_set_channel_level(1 << M2C_FIELD((graphic + partIndex), u8 *, HUD_GRAPHIC_PART_IDS), level);
}

/* Tear down a playing HUD graphic: while its environment is installed, drop the
 * reserved voice channels, unlink the play/stop sound-link nodes, clear the
 * running flag and wait for the submitted command queue to drain; then release
 * the channel, remove it from the armed list and clear the active flag.
 * NOTE (same execution): no byte-identical whole-function twin; hud_graphic_cancel_and_flush
 * shares only the channel-release / queue-submit / wait sequence. */
void hud_graphic_playback_teardown(void *graphic) {
    M2C_UNK snd_cancel_voices(s32, s32, s32, s32);
    void sound_link_remove_front(void *);
    void sound_link_remove_back(void *);
    s32 sound_cmd_get_seq_id(void);
    M2C_UNK sound_cmd_queue_submit(s32);
    M2C_UNK sound_wait_for_seq_id(s32);
    void hud_graphic_playback_release(void *);
    s32 queued_seq;
    void *self = graphic;

    if (((s32)(*(s32 *)((u8 *)self + HUD_GRAPHIC_STATE) << 30) >> 31) != 0) {
        snd_cancel_voices(*(s32 *)((u8 *)self + HUD_GRAPHIC_CHANNEL_MASK), 0,
                      1 << *(s32 *)((u8 *)self + HUD_GRAPHIC_CHANNEL), 0);
        sound_link_remove_front((u8 *)self + HUD_GRAPHIC_PLAY_CB);
        sound_link_remove_back((u8 *)self + HUD_GRAPHIC_STOP_CB);
        *(s32 *)((u8 *)self + HUD_GRAPHIC_STATE) &= ~HUD_GRAPHIC_STATE_RUNNING;
        queued_seq = sound_cmd_get_seq_id();
        sound_cmd_queue_submit(1);
        sound_wait_for_seq_id(queued_seq);
    }
    hud_graphic_playback_release(self);
}
/* Disarm one armed HUD graphic: free the sound channel it reserved, unlink it from
 * the armed g_hud_graphic_list, and clear bit 0 (ACTIVE) of its playback state word.
 * NOTE (same execution): no byte-identical whole-function twin is known;
 * hud_graphic_playback_teardown and func_021061c4 call this after their shared
 * sound-link/channel teardown. */
void hud_graphic_playback_release(void *graphic) {
    M2C_UNK sound_list_remove(M2C_UNK *, void *);
    M2C_UNK hud_graphic_channel_release(s32);
    extern M2C_UNK g_hud_graphic_list;

    hud_graphic_channel_release(M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_CHANNEL));
    sound_list_remove(&g_hud_graphic_list, graphic);
    M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_STATE) = (s32)(M2C_FIELD(graphic, s32 *, HUD_GRAPHIC_STATE) & ~HUD_GRAPHIC_STATE_ACTIVE);
}

void hud_graphic_buffer_done(M2C_UNK graphic) {
    M2C_UNK hud_graphic_advance_buffers(M2C_UNK, M2C_UNK);

    /* Sound-voice callback fired when an armed HUD graphic's buffer is played:
     * tail-calls the buffer advancer with the final-refill flag so the remaining
     * buffer steps are drained and the refill callback sees a buffer-done refill.
     * NOTE (same execution): hud_graphic_flush_and_release_channel passes this
     * same final-refill flag while draining; as a constant-argument tail-call
     * wrapper it has the same shape as mods_graphics_select_first_frame and
     * array_vector2u8_pop_front. */
    hud_graphic_advance_buffers(graphic, HUD_GRAPHIC_REFILL_FINAL);
}

