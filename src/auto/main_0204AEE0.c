/* 86 functions from 0x0204AEE0 to 0x0204BECC (main), found by ds-decomp. */
#include "common.h"

#pragma thumb on

void selection_watcher_clear_player(s32 playerIndex) {
    void *get_other_team_state(void *);
    u8 *get_query_param_pair(void);
    M2C_UNK collect_player_item_refs(M2C_UNK *);
    M2C_UNK array_item_ref_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_team_ref_slot_00(M2C_UNK *);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK data_021543e0;
    u32 sp0[6];
    u8 *teamKeys;
    u8 *otherTeamState;

    /* Cancel a script's selection watch for one player: if that player's team
     * key differs from the current query key, clear the cached watched values
     * on the other team's state and in g_watcher_state, and release the kind-44
     * event listener. NOTE (same execution): the mark-and-release tail is the
     * same sequence as the kind-44 branch of selection_watcher_release_handles,
     * and the team-ref query setup is shared with selection_watcher_add/remove. */
    array_item_ref_init(sp0, 1);
    collect_player_item_refs(sp0);
    teamKeys = (u8 *)sp0[1];
    if (teamKeys[playerIndex] != *get_query_param_pair()) {
        otherTeamState = get_other_team_state(teamKeys + playerIndex);
        if (otherTeamState != NULL) {
            *(u32 *)(otherTeamState + SEL_WATCH_TEAM_SCRATCH) = 0;
            *(u32 *)(otherTeamState + SEL_WATCH_TEAM_VALUE) = 0;
            *(u32 *)((u8 *)&g_watcher_state + SEL_WATCH_STATE_SCRATCH) = 0;
            *(u32 *)((u8 *)&g_watcher_state + SEL_WATCH_STATE_VALUE) = 0;
            if (*(u32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND44) != 0) {
                ref_handle_mark_release(&data_021543e0);
                *(u32 *)((u8 *)&g_watcher_state + SEL_WATCH_LISTENER_KIND44) = 0;
            }
        }
    }
    array_team_ref_slot_00(sp0);
}

void selection_watcher_arm_kind61_event(s8 eventId) {
    M2C_UNK selection_watcher_ensure_listener_61();
    extern M2C_UNK g_watcher_state;

    /* Cache the script event id fired by the kind-61 selection watcher, then make sure
     * its notify listener is registered. NOTE (same execution): the set-cached-byte /
     * ensure-listener tail matches selection_watcher_arm_kind62_event (kind 62) and
     * func_0204af74 (kind 38 menu); only the cached offset and listener differ. */
    M2C_FIELD(&g_watcher_state, s8 *, SEL_WATCH_STATE_KIND61_EVENT_ID) = eventId;
    selection_watcher_ensure_listener_61();
}

void selection_watcher_release_kind61_listener(void) {
    M2C_UNK ref_handle_mark_release(void *handleSlot);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK g_watcher_kind61_listener_ref;

    /* Release the selection watcher's cached kind-61 event listener: if the slot in
     * g_watcher_state is live, mark its object for release and clear the slot.
     * NOTE (same execution): the mark-then-zero block is the same one used by
     * selection_watcher_release_menu38_handle (kind 38), func_0204afd0 (kind 62) and
     * the kind-44 branch of selection_watcher_release_handles; only the slot and the
     * ref object differ, so no whole-function byte twin exists. */
    if (M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_LISTENER_KIND61) != 0) {
        ref_handle_mark_release(&g_watcher_kind61_listener_ref);
        M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_LISTENER_KIND61) = 0;
    }
}

void selection_watcher_arm_kind38_event(s8 eventId) {
    M2C_UNK selection_watcher_ensure_menu_38();
    extern M2C_UNK g_watcher_state;

    /* Cache the script event id fired by the kind-38 selection watcher menu, then make
     * sure its notify menu is registered. NOTE (same execution): the set-cached-byte /
     * ensure tail matches selection_watcher_arm_kind61_event (kind 61) and
     * selection_watcher_arm_kind62_event (kind 62); only the cached offset and the
     * ensure helper differ. */
    M2C_FIELD(&g_watcher_state, s8 *, SEL_WATCH_STATE_KIND38_EVENT_ID) = eventId;
    selection_watcher_ensure_menu_38();
}

void selection_watcher_release_menu38_handle(void) {
    M2C_UNK ref_handle_mark_release(void *);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK sel_watch_menu38_handle_ref;

    /* Release the selection watcher's cached kind-38 menu handle if it is still held,
     * then clear its slot in g_watcher_state. NOTE (same execution): the check-then-
     * mark-release-then-zero skeleton is shared with the other watcher-state release
     * helpers (kind 61 / kind 62) and the scripting_macros_release_*_handle pair; only
     * the state field and the ref object differ, so no whole-function byte twin exists. */
    if (M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_MENU_KIND38_HANDLE) != 0) {
        ref_handle_mark_release(&sel_watch_menu38_handle_ref);
        M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_MENU_KIND38_HANDLE) = 0;
    }
}

/* Arms the kind-62 selection watcher for the current query team: cache the script
 * event id to fire on a matching selection, lazily register the kind-62 notify
 * listener, and release the temporary player team-ref query.
 * NOTE (same execution): the set-cached-byte / ensure-listener tail matches
 * selection_watcher_arm_kind61_event (kind 61) and selection_watcher_arm_kind38_event (kind 38 menu); the team-ref query
 * setup is shared with selection_watcher_arm_kind44_value_watch and
 * selection_watcher_add, so none is byte-identical. */
void selection_watcher_arm_kind62_event(s8 eventId) {
    M2C_UNK selection_watcher_ensure_listener_62();
    M2C_UNK collect_player_item_refs(M2C_UNK *);
    M2C_UNK array_item_ref_init(M2C_UNK *, M2C_UNK);
    M2C_UNK array_team_ref_slot_00(M2C_UNK *);
    extern M2C_UNK g_watcher_state;
    u32 teamRefQuery[6];

    array_item_ref_init(teamRefQuery, 1);
    collect_player_item_refs(teamRefQuery);
    M2C_FIELD(&g_watcher_state, s8 *, SEL_WATCH_STATE_KIND62_EVENT_ID) = eventId;
    selection_watcher_ensure_listener_62();
    array_team_ref_slot_00(teamRefQuery);
}

void selection_watcher_release_kind62_listener(void) {
    M2C_UNK ref_handle_mark_release(void *);
    extern M2C_UNK g_watcher_state;
    extern M2C_UNK g_watcher_kind62_listener_ref;

    /* Release the kind-62 selection-watcher listener when its cached event id is set,
     * then clear the listener handle in g_watcher_state.
     * NOTE (same execution): the mark-release-then-zero pattern is shared with
     * func_0204af84 (kind-38 menu), func_0204af54 (kind-61 listener),
     * scripting_macros_release_filter_handle and scripting_macros_release_notify_handle;
     * this one gates on the kind-62 cached id byte and clears a different handle offset. */
    if (M2C_FIELD(&g_watcher_state, u8 *, SEL_WATCH_STATE_KIND62_EVENT_ID) != 0) {
        ref_handle_mark_release(&g_watcher_kind62_listener_ref);
        M2C_FIELD(&g_watcher_state, s32 *, SEL_WATCH_LISTENER_KIND62) = 0;
    }
}

/* No-op campaign-mission setup hook: it is called with a mission slot id (11 when
 * ov000 builds its scripted encounter's main scene) and does nothing.
 * NOTE (same execution): campaign_mission_bases_create_noop, the next function in this file, is another
 * empty stub. */
void campaign_mission_setup_noop(void) {
}

/* No-op single-player campaign mission-base creation hook: called once from the
 * user/mission menu setup right after multiplayer_mission_bases_create();
 * campaign mission bases are not created in this build, so it does nothing.
 * NOTE (same execution): the empty bx lr body is byte-identical to
 * campaign_mission_setup_noop and the other no-op stubs in this file. */
void campaign_mission_bases_create_noop(void) {
}

/* Clears the caller's catalog gfx list, collects the collection-owned mission bases
 * from the global list into a temporary list, then appends each mission whose mode
 * parameter is at most two and whose definition kind byte is at least three; the
 * temporary list is destroyed before returning. NOTE (same execution): the
 * init-collect-iterate-destroy spine is shared with free_all_campaign_mission_groups
 * and mission_set_flag_on_all_bases, which use different collectors, element types and actions. */
void catalog_collect_owned_missions(s32 catalog) {
    void gfx_list_clear(void);
    void gfx_list_init(void *, void *, s32, s32);
    void collect_owned_missions(void *);
    void array_s32_push(s32);
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_mission_list_tag;
    u8 ownedMissions[36];
    s32 index;
    s32 offset;
    u8 *mission;

    gfx_list_clear();
    gfx_list_init(ownedMissions, &g_mission_list_tag, MISSION_CATALOG_LIST_KIND, 1);
    collect_owned_missions(ownedMissions);
    index = 0;
    if (*(s32 *)(ownedMissions + GFX_LIST_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(u8 **)(*(u8 **)(ownedMissions + GFX_LIST_ENTRIES) + offset);
            if (*(u32 *)(mission + MISSION_MODE_PARAM) <= MISSION_COLLECT_MODE_PARAM_MAX && mission[MISSION_KIND_BYTE] >= MISSION_COLLECT_KIND_MIN) {
                array_s32_push(catalog);
            }
            index++;
            offset += 4;
        } while (index < *(s32 *)(ownedMissions + GFX_LIST_COUNT));
    }
    ptr_array_slot_00(ownedMissions);
}

/* Third mission-item registry: a stub that always contributes zero to
 * mission_item_total. NOTE (same execution): campaign_mission_flags_load_stub,
 * campaign_mission_flags_save_stub, mission_base_save_flag and mission_base_load_flag
 * are the same always-return-0 stub, and mission_bases_clear_flags_noop is the
 * empty (void) form of it. */
s32 unused_mission_item_total(void) {
    return 0;
}

/* Placeholder load-side gate for mission-base flags: always succeeds (0) so
 * campaign_mission_flags_load proceeds to mission_bases_load_flags.
 * NOTE (same execution): campaign_mission_flags_save_stub is the save-side twin; both
 * share the always-return-0 body with unused_mission_item_total, mission_base_load_flag
 * and mission_base_save_flag. */
s32 campaign_mission_flags_load_stub(void) {
    return 0;
}

/* Empty placeholder for the snapshotting "clear class flags on every mission base" pass
 * of the settings reset: it has no work, so mission_bases_clear_flags does the real
 * direct walk instead.
 * NOTE (same execution): a bare `bx lr` stub, identical to mission_base_clear_flag and
 * the empty runtime hooks func_02045668, func_0204566c and boot_init_noop. */
void mission_bases_clear_flags_noop(void) {
}

/* Placeholder save-side gate for mission-base flags: always succeeds (0) so
 * campaign_mission_flags_save proceeds to mission_bases_save_flags.
 * NOTE (same execution): campaign_mission_flags_load_stub is the load-side twin; both
 * share the always-return-0 body with unused_mission_item_total,
 * multiplayer_mission_base_get_item_count, mission_base_load_flag and mission_base_save_flag. */
s32 campaign_mission_flags_save_stub(void) {
    return 0;
}

void mission_set_flag_on_all_bases(void) {
    void gfx_list_init(void *, void *, s32, s32);
    void collect_all_mission_bases(void *);
    void mission_set_flag_on_linked_missions(void *);
    void ptr_array_slot_00(void *);
    extern M2C_UNK g_mission_list_tag;
    u8 baseSnapshot[36];
    s32 index;
    s32 offset;
    void *mission;

    /* Snapshot every mission base into a temporary list, then set the class flag on
     * each non-NULL base and its linked missions. NOTE (same execution): mission_set_flag_on_all_bases_direct
     * flags the same bases and linked missions by walking g_mission_base_array directly
     * instead of taking a snapshot first. */
    gfx_list_init(baseSnapshot, &g_mission_list_tag, MISSION_ALL_BASES_LIST_KIND, 1);
    collect_all_mission_bases(baseSnapshot);
    index = 0;
    if (*(s32 *)(baseSnapshot + GFX_LIST_COUNT) > 0) {
        offset = 0;
        do {
            mission = *(void **)(*(u8 **)(baseSnapshot + GFX_LIST_ENTRIES) + offset);
            if (mission != NULL) {
                mission_set_flag_on_linked_missions(mission);
            }
            index++;
            offset += 4;
        } while (index < *(s32 *)(baseSnapshot + GFX_LIST_COUNT));
    }
    ptr_array_slot_00(baseSnapshot);
}

/* Same execution as the target. The remaining object diff is one MWCC -O4,p
 * codegen cluster: the heap literal loads at entry instead of after the 2305
 * check (swapping two pool words), the frame is push{r4-r7,lr}/sub#12 rather
 * than push{r3-r7,lr}/sub#16, and size/i get r7/r6 rather than r6/r7. */
#pragma scheduling on
void func_0204b0a4(void) {
    extern M2C_UNK gSettingsSlotPreviewState, data_021486b8;
    extern u16 g_file_io_lock_id;
    void file_io_lock_acquire(s32);
    void file_io_lock_release(s32);
    s32 func_02117124(s32);
    s32 settings_slot_count(void);
    void *effect_alloc(s32, void *, s32);
    s32 settings_list_item_count(void);
    s32 card_page_checksum_size(void);
    void *card_page_init(void *, s32, s32, s32);
    s32 card_page_total_size(void *);
    void *GetTextBuffer(void);
    void *create_menu_entry(void *, s32, void *, s32, void *, s32);
    void func_0204b190(void *, void *);
    void *p;
    register void *heap = &data_021486b8;
    s32 size, i, off, n, total;
    *(u8 *)&gSettingsSlotPreviewState = 0;
    file_io_lock_acquire(g_file_io_lock_id);
    if (func_02117124(2305) != 0) *(u8 *)&gSettingsSlotPreviewState = 1;
    size = 16;
    *(void ***)((u8 *)&gSettingsSlotPreviewState + 12) = effect_alloc(settings_slot_count() * 4, heap, 129);
    i = 0;
    if (settings_slot_count() > 0) {
        off = i;
        do {
            p = effect_alloc(36, &data_021486b8, 132);
            if (p != 0) {
                n = settings_list_item_count();
                p = card_page_init(p, size, n + card_page_checksum_size(), (s32)&data_021486b8);
            }
            size += card_page_total_size(p);
            i++;
            *(void **)(*(u8 **)((u8 *)&gSettingsSlotPreviewState + 12) + off) = p;
            off += 4;
        } while (i < settings_slot_count());
    }
    *(void **)((u8 *)&gSettingsSlotPreviewState + 8) = create_menu_entry(GetTextBuffer(), 14, func_0204b190, 0, &data_021486b8, 184);
    { s32 j = 0;
    total = j;
    total += 16;
    if (settings_slot_count() > 0) {
        off = j;
        do {
            total += card_page_total_size(*(void **)(*(u8 **)((u8 *)&gSettingsSlotPreviewState + 12) + off));
            off += 4;
            j++;
        } while (j < settings_slot_count());
    }}
    file_io_lock_release(g_file_io_lock_id);
}
void func_0204b190(void *unused, void *event) {
    void settings_slot_preview_stop_stream_on_cmd(void *);
    void settings_slot_preview_stop_stream_on_select(void *);
    s32 eventKind;

    /* Settings slot-preview menu handler: routes the menu event's kind at +12 —
     * kind 13 stops the preview stream through settings_slot_preview_stop_stream_on_cmd, kind 14 through
     * settings_slot_preview_stop_stream_on_select — and ignores every other kind.
     * Intended name: settings_slot_preview_menu_handler (rename_symbol is blocked
     * by a stale DB entry). NOTE (same execution): user_army_squad_window_event_handler,
     * script_info_menu_event_handler and campaign_mission_menu_handler are
     * byte-identical dispatch skeletons with different kinds and callees. */
    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case 13:
        settings_slot_preview_stop_stream_on_cmd(event);
        return;
    case 14:
        settings_slot_preview_stop_stream_on_select(event);
        return;
    }
}

void settings_slot_preview_stop_stream_on_cmd(void *event) {
    void sound_stream_stop();
    /* Stop the settings slot-preview music when a kind-13 menu event carries the
     * stop-stream command (24) at UI_WINDOW_CMD_OFFSET. The argument passed to
     * sound_stream_stop is ignored by the callee but is kept so the call stays
     * byte-exact. NOTE (same execution): the check-then-stop shape is shared with
     * settings_slot_preview_stop_stream_on_select (kind 14) and
     * campaign_mission_menu_free_handler; only the tested field and callee differ. */
    if (M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET) == SETTINGS_PREVIEW_CMD_STOP_STREAM) {
        sound_stream_stop(1);
    }
}

void settings_slot_preview_stop_stream_on_select(void *event) {
    void sound_stream_stop();
    /* Stop the settings slot-preview music when a kind-14 menu event carries a
     * nonzero selection subcode at +24 (MENU_EVT_SELECT_SUBCODE). The zero passed
     * to sound_stream_stop is ignored by the callee but is kept for byte-exact
     * code. NOTE (same execution): the check-then-stop shape is shared with
     * settings_slot_preview_stop_stream_on_cmd (kind 13) and
     * campaign_mission_menu_free_handler; only the tested field and callee differ. */
    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) != 0) {
        sound_stream_stop(0);
    }
}

/* Builds a 16-byte battle-saves signature in sig: stores the three "AFE" prefix
 * bytes (each preceded by the '?' placeholder store) and copies the 13-byte
 * "_BATTLE_SAVES" tag from g_battle_saves_tag into sig+3.
 * NOTE (same execution): battle_saves_signature_write and func_0204b248 call
 * this to build the same bytes before their write and read/verify transfers. */
void battle_saves_signature_init(void *sig) {
    extern u8 g_battle_saves_tag[];

    ((s8 *)sig)[0] = SAVE_SIGNATURE_PREFIX_FILL;
    ((s8 *)sig)[0] = SAVE_SIGNATURE_PREFIX_0;
    ((s8 *)sig)[2] = SAVE_SIGNATURE_PREFIX_FILL;
    ((s8 *)sig)[2] = SAVE_SIGNATURE_PREFIX_2;
    ((s8 *)sig)[1] = SAVE_SIGNATURE_PREFIX_FILL;
    ((s8 *)sig)[1] = SAVE_SIGNATURE_PREFIX_1;
    msl_memcpy(&g_battle_saves_tag, sig + 3, SAVE_SIGNATURE_TAG_SIZE);
}

/* Compares two 16-byte battle-saves signatures ("AFE" followed by the 13-byte
 * "_BATTLE_SAVES" tag) byte for byte: returns 1 when every byte agrees, 0 on the
 * first mismatch. NOTE (same execution): this comparison is unique, but its
 * caller func_0204b248 shares its lock/transfer/unlock skeleton with
 * battle_saves_signature_write and card_page_flush. */
s32 battle_saves_signature_equal(void *sigA, void *sigB) {
    u32 tagIndex;

    if (M2C_FIELD(sigA, u8 *, 0) != M2C_FIELD(sigB, u8 *, 0)) {
        return 0;
    }
    if (M2C_FIELD(sigA, u8 *, 1) != M2C_FIELD(sigB, u8 *, 1)) {
        return 0;
    }
    if (M2C_FIELD(sigA, u8 *, 2) != M2C_FIELD(sigB, u8 *, 2)) {
        return 0;
    }
    tagIndex = 0;
compare_tag:
    if (M2C_FIELD((sigA + tagIndex), u8 *, 3) != M2C_FIELD((sigB + tagIndex), u8 *, 3)) {
        return 0;
    }
    tagIndex += 1;
    if (tagIndex >= SAVE_SIGNATURE_TAG_SIZE) {
        return 1;
    }
    goto compare_tag;
}

s32 func_0204b248(void) {
    void battle_saves_signature_init(void *);
    s32 battle_saves_signature_equal(void *, void *);
    void file_io_lock_acquire(M2C_UNK);
    void file_io_lock_release(M2C_UNK);
    s32 fs_current_device(void);
    s32 fs_transfer_request(s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern u16 g_file_io_lock_id;
    u8 readBuf[20], expected[16];
    s32 medium2, medium1, medium3, mismatch, readOk;
    /* Verify the 16-byte battle-saves signature: build the expected bytes, take
     * the filesystem lock, read the stored signature from the active medium and
     * compare them. Returns 0 on a match, 2 on a failed read or mismatch.
     * NOTE (same execution): all three media branches issue the identical
     * fs_transfer_request call, so their execution is the same; battle_saves_signature_write
     * uses the same lock/transfer/unlock skeleton to write the signature. */
    battle_saves_signature_init(&expected[1]);
    readOk = 0;
    file_io_lock_acquire(g_file_io_lock_id);
    if ((u8)fs_current_device() == 2)
        medium2 = 1;
    else
        medium2 = 0;
    if (medium2) {
        if (fs_transfer_request(0, (s32)&readBuf[1], SAVE_SIGNATURE_SIZE, 0, 0, 0, FS_XFER_MODE_SAVE_READ, 1, 0))
            readOk = 1;
        else
            readOk = 0;
    } else {
        if ((u8)fs_current_device() == 1)
            medium1 = 1;
        else
            medium1 = 0;
        if (medium1) {
            if (fs_transfer_request(0, (s32)&readBuf[1], SAVE_SIGNATURE_SIZE, 0, 0, 0, FS_XFER_MODE_SAVE_READ, 1, 0))
                readOk = 1;
            else
                readOk = 0;
        } else {
            if ((u8)fs_current_device() == 3)
                medium3 = 1;
            else
                medium3 = 0;
            if (medium3) {
                if (fs_transfer_request(0, (s32)&readBuf[1], SAVE_SIGNATURE_SIZE, 0, 0, 0, FS_XFER_MODE_SAVE_READ, 1, 0))
                    readOk = 1;
                else
                    readOk = 0;
            }
        }
    }
    if (!readOk) {
        file_io_lock_release(g_file_io_lock_id);
        return 2;
    }
    if (battle_saves_signature_equal(&readBuf[1], &expected[1]) == 0)
        mismatch = 1;
    else
        mismatch = 0;
    if (mismatch) {
        file_io_lock_release(g_file_io_lock_id);
        return 2;
    }
    file_io_lock_release(g_file_io_lock_id);
    return 0;
}

#pragma thumb on
void settings_format_all_slots(void) {
    void set_video_mode(s32);
    s32 settings_slot_count(void);
    void settings_select_save_slot(u8);
    void settings_reset_to_defaults(void);
    void settings_reload_and_stop_stream(s32);
    void sound_stream_stop();
    s32 battle_saves_signature_write(void);
    void reset_video_mode(void);
    s32 func_0204b248(void);
    extern u8 g_settings_slot_none;
    s32 slot;
    s32 unusedArg;

    /* Formats every save slot unconditionally: switch to a plain video mode, then
     * for each slot select it, reset its settings to defaults and reload them (the
     * argument to settings_reload_and_stop_stream is ignored). Finish by stopping the sound stream,
     * deselecting the slot, writing the battle-saves signature and restoring video
     * mode.  NOTE (same execution): settings_validate_all_slots walks the same slot
     * loop and deselect/signature tail but resets only slots whose save fails. */
    set_video_mode(0);
    slot = 0;
    if (settings_slot_count() > 0) {
        unusedArg = 1;
        do {
            settings_select_save_slot((u8)slot);
            settings_reset_to_defaults();
            settings_reload_and_stop_stream(unusedArg);
            slot++;
        } while (slot < settings_slot_count());
    }
    sound_stream_stop(0);
    settings_select_save_slot(g_settings_slot_none);
    battle_saves_signature_write();
    reset_video_mode();
    func_0204b248();
}

#pragma thumb on
void settings_validate_all_slots(void) {
    s32 settings_slot_count(void);
    void settings_select_save_slot(u8);
    s32 sound_stream_switch(s32, s32);
    s32 settings_save_active_slot(s32);
    void settings_reset_to_defaults(void);
    void settings_reload_and_stop_stream(s32);
    s32 battle_saves_signature_write(void);
    s32 func_0204b248(void);
    extern M2C_UNK gSettingsSlotPreviewState;
    extern u8 g_settings_slot_none;
    s32 slot, stream_off, keep_stream, status;

    /* Preview each save slot's sound stream and save slots that switch cleanly;
     * slots whose switch or save fails are reset to defaults. Deselects the slot
     * and rewrites/verifies the battle-saves signature on the way out.
     * NOTE (same execution): the slot walk and the deselect/signature tail mirror
     * settings_format_all_slots, which instead formats every slot unconditionally. */
    slot = 0;
    if (settings_slot_count() > 0) {
        stream_off = slot;
        keep_stream = slot;
        do {
            settings_select_save_slot((u8)slot);
            status = sound_stream_switch(*(s32 *)((u8 *)M2C_FIELD(&gSettingsSlotPreviewState, void **, SETTINGS_SLOT_STREAM_TABLE) + stream_off), keep_stream);
            if (status == 0) {
                status = settings_save_active_slot(0);
            }
            if (status != 1 && status != 0) {
                settings_reset_to_defaults();
                settings_reload_and_stop_stream(1);
            }
            stream_off += 4;
            slot++;
        } while (slot < settings_slot_count());
    }
    settings_select_save_slot(g_settings_slot_none);
    battle_saves_signature_write();
    func_0204b248();
}

/* Write the 16-byte battle-saves signature to the active save medium: build the
 * "AFE_BATTLE_SAVES" bytes, take the filesystem lock, issue the medium's write
 * transfer (mode 7 for medium 2, mode 8 for media 1 and 3), release the lock
 * and report whether the write succeeded. NOTE (same execution): func_0204b248
 * (the read/verify twin), func_0204bc44 and card_page_flush share this
 * acquire / inspect-medium / transfer / release skeleton, differing only in
 * buffer, transfer mode and return value. */
s32 battle_saves_signature_write(void)
{
    void battle_saves_signature_init(void *);
    void file_io_lock_acquire(M2C_UNK);
    void file_io_lock_release(M2C_UNK);
    s32 fs_current_device(void);
    s32 fs_transfer_request(s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern u16 g_file_io_lock_id;
    u8 signatureBuf[20];
    s32 medium2;
    s32 medium1;
    s32 medium3;
    s32 writeOk;

    battle_saves_signature_init(&signatureBuf[1]);
    writeOk = 0;
    file_io_lock_acquire(g_file_io_lock_id);
    if ((u8)fs_current_device() == FS_SAVE_MEDIUM_MODE7) {
        medium2 = 1;
    } else {
        medium2 = 0;
    }
    if (medium2 != 0) {
        if (fs_transfer_request(&signatureBuf[1], 0, SAVE_SIGNATURE_SIZE, 0, 0, 0,
                                FS_XFER_MODE_SAVE_WRITE7, FS_XFER_WRITE_TARGET, FS_XFER_WRITE_KIND) != 0) {
            writeOk = 1;
        } else {
            writeOk = 0;
        }
    } else {
        if ((u8)fs_current_device() == FS_SAVE_MEDIUM_MODE8_A) {
            medium1 = 1;
        } else {
            medium1 = 0;
        }
        if (medium1 != 0) {
            if (fs_transfer_request(&signatureBuf[1], 0, SAVE_SIGNATURE_SIZE, 0, 0, 0,
                                    FS_XFER_MODE_SAVE_WRITE8, FS_XFER_WRITE_TARGET, FS_XFER_WRITE_KIND) != 0) {
                writeOk = 1;
            } else {
                writeOk = 0;
            }
        } else {
            if ((u8)fs_current_device() == FS_SAVE_MEDIUM_MODE8_B) {
                medium3 = 1;
            } else {
                medium3 = 0;
            }
            if (medium3 != 0) {
                if (fs_transfer_request(&signatureBuf[1], 0, SAVE_SIGNATURE_SIZE, 0, 0, 0,
                                        FS_XFER_MODE_SAVE_WRITE8, FS_XFER_WRITE_TARGET, FS_XFER_WRITE_KIND) != 0) {
                    writeOk = 1;
                } else {
                    writeOk = 0;
                }
            }
        }
    }
    if (writeOk == 0) {
        file_io_lock_release(g_file_io_lock_id);
        return 1;
    }
    file_io_lock_release(g_file_io_lock_id);
    return 0;
}

s32 settings_stream_begin(void) {
    s32 sound_stream_switch(s32 newStream, s32 keepParam);
    extern M2C_UNK gSettingsSlotPreviewState;
    extern M2C_UNK gGameSettingsState;

    /* Begin previewing the active settings save slot's music: clear the preview
     * bitstream's bit count, partial byte and byte count, then switch the sound
     * stream to the id stored for the active slot in the preview state's per-slot
     * stream table.
     * NOTE (same execution): the bit-count / partial-byte zeroing is the same
     * two-store prefix as bitstream_read_reset, and settings_validate_all_slots
     * indexes this same per-slot stream table. */
    M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_BIT_COUNT) = 0;
    M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_PARTIAL_BYTE) = 0;
    M2C_FIELD(&gSettingsSlotPreviewState, u32 *, BITSTREAM_BYTE_COUNT) = 0;
    return sound_stream_switch(M2C_FIELD(M2C_FIELD(&gSettingsSlotPreviewState, u32 **, SETTINGS_SLOT_STREAM_TABLE), u32 *, (u32)M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_ACTIVE_SLOT) << 2), 0);
}

void sound_stream_stop(void) {
    s32 sound_stream_switch(s32 newStream, s32 keepParam);

    /* Stop preview music: tail-call sound_stream_switch with no replacement stream
     * and no saved parameter, so the active page is flushed and freed.
     * NOTE (same execution): this is the keep-param-0 case of the switch that
     * settings_stream_begin also performs (with the active slot's stream id); as a
     * two-constant tail call its instruction shape matches mem_zero_nine_words and
     * ai_count_category_one_units. */
    sound_stream_switch(0, 0);
}

#pragma thumb on
/* Pops a two-byte entity/board ref from the save bitstream: the first byte is
 * staged at pairBytes[1] and the second at pairBytes[0], then both are written
 * through ref_pair_set_bytes to refPair+0/+1. Returns 0 on success, or the
 * nonzero short-read status from the first failing read.
 * NOTE (same execution shape): bitstream_read_optional_ref_u8 uses the same
 * fail-fast staged-u8 reads, and deserialize_read_and_resolve_ref (main_02003F30.c)
 * pops the same byte pair through the same setter; bitstream_write_byte_pair is
 * the write-side inverse. */
s32 bitstream_read_byte_pair(void *refPair) {
    s32 bitstream_read_u8(void *);
    void ref_pair_set_bytes(void *, u8, u8);
    u8 pairBytes[2];
    void *dst;
    s32 status;

    dst = refPair;
    pairBytes[1] = 0;
    status = bitstream_read_u8(&pairBytes[1]);
    if (status != 0) {
        return status;
    }
    pairBytes[0] = 0;
    status = bitstream_read_u8(&pairBytes[0]);
    if (status != 0) {
        return status;
    }
    ref_pair_set_bytes(dst, pairBytes[1], pairBytes[0]);
    return 0;
}
/* Serializes a two-byte entity/board ref pair from refPair into the save bitstream:
 * the byte at +0 is staged at pairBytes[1] and the byte at +1 at pairBytes[0], then
 * both are pushed through bitstream_write_u8. Returns 0 on success, or the nonzero
 * short-write status left in r0 by the first failing write.
 * NOTE (same execution): the nested fail-fast staged-u8 chain is shared with
 * bitstream_write_byte_pair_vec and bitstream_write_list8; bitstream_read_byte_pair
 * pops the same pair back out and is the inverse. */
s32 bitstream_write_byte_pair(u8 *refPair) {
    s32 bitstream_write_u8(u8 *);
    u8 pairBytes[2];
    u8 *src;

    src = refPair;
    pairBytes[1] = src[0];
    if (bitstream_write_u8(&pairBytes[1]) == 0) {
        pairBytes[0] = src[1];
        if (bitstream_write_u8(&pairBytes[0]) == 0) {
            return 0;
        }
    }
}

/* Deserializes a 2-byte pair vector from the save bitstream into pairVec.
 * The two header bytes are the element count (read first, at +1) and the
 * vector's initial growth step (at +0); the header setter clears the vector and
 * stores the growth at +16. Each element is a byte pair read into the scratch
 * buffer and copied into the vector by pair_vec_push. Returns 0 on success,
 * nonzero on a short read.
 * Same execution shape as bitstream_read_list8 (same count/growth header and
 * fail-fast element loop; only the per-element reader differs);
 * bitstream_write_byte_pair_vec is the inverse. */
s32 bitstream_read_byte_pair_vec(void *pairVec) {
    typedef struct {
        u8 growth;
        u8 count;
        u8 pairBytes[2];
    } ReadBuf;
    typedef struct {
        u8 b0;
        u8 b1;
    } BytePair;
    s32 bitstream_read_byte_pair(void *);
    s32 bitstream_read_u8(void *);
    void pair_vec_clear_refs_and_set_growth(void *, u8);
    void pair_vec_push(void *, BytePair);
    ReadBuf buf;
    s32 i;
    s32 res;
    res = bitstream_read_u8(&buf.count);
    if (res != 0) {
        return res;
    }
    res = bitstream_read_u8(&buf.growth);
    if (res != 0) {
        return res;
    }
    pair_vec_clear_refs_and_set_growth(pairVec, buf.growth);
    for (i = 0; i < buf.count; i++) {
        res = bitstream_read_byte_pair(&buf.pairBytes);
        if (res != 0) {
            return res;
        }
        pair_vec_push(pairVec, *(BytePair *)((u8 *)&buf + 2));
    }
    return 0;
}

#pragma thumb on
/* Serializes a pair vector into the save bitstream: writes the element count
 * (PAIR_VEC_COUNT) and the vector's growth step (PAIR_VEC_GROWTH) as two header
 * bytes, then each Vec2b element from PAIR_VEC_LIST with a 2-byte stride.
 * Returns 0 on success, nonzero on a short write.
 * NOTE (same execution): the header/fail-fast element loop is shared with
 * bitstream_write_list8 (which strides 8 bytes and writes two u8s per element);
 * bitstream_read_byte_pair_vec is the inverse. */
s32 bitstream_write_byte_pair_vec(void *pairVec) {
    s32 bitstream_write_u8(u8 *);
    s32 offset;
    s32 bitstream_write_byte_pair(u8 *);
    u8 header[2];
    s32 i;
    void *vec;

    vec = pairVec;
    header[1] = *(s32 *)((u8 *)vec + PAIR_VEC_COUNT);
    if (bitstream_write_u8(&header[1]) == 0) {
        header[0] = *(s32 *)((u8 *)vec + PAIR_VEC_GROWTH);
        if (bitstream_write_u8(&header[0]) == 0) {
            i = 0;
            if (*(s32 *)((u8 *)vec + PAIR_VEC_COUNT) > 0) {
                offset = i;
                do {
                    if (bitstream_write_byte_pair((u8 *)*(void **)((u8 *)vec + PAIR_VEC_LIST) + offset) != 0) {
                        return;
                    }
                    offset += 2;
                    i += 1;
                } while (i < *(s32 *)((u8 *)vec + PAIR_VEC_COUNT));
            }
            return 0;
        }
    }
}

#pragma thumb on
/* Reads a "list8" board-position vector from the bitstream into posVec.
 * The header is two u8s: header[1] is the element count, header[0] is handed
 * to array_vector2u8_clear_and_set_growth as the vector's initial growth. Each element is an 8-byte
 * Vec2b whose two coordinate bytes (offsets 4 and 5) are read by
 * bitstream_read_two_u8, copied to a scratch position and appended to the
 * vector. Returns 0 on success, nonzero on a short read.
 * Same execution shape as bitstream_read_byte_pair_vec and func_0204b65c
 * (identical count/growth header and fail-fast element loop; only the
 * per-element readers differ); bitstream_write_list8 is the inverse. */
s32 bitstream_read_list8(void *posVec) {
    s32 bitstream_read_u8(void *);
    void array_vector2u8_clear_and_set_growth(void *, u8);
    void vector2u8_init(void *);
    s32 bitstream_read_two_u8(s32);
    void copy_byte_board_pos(void *, void *);
    void array_vector2u8_push(void *, void *);
    u8 header[2];
    u32 readPos[2], posCopy[2];
    void *pReadPos, *pPosCopy;
    s32 i, status;

    header[1] = 0;
    status = bitstream_read_u8(&header[1]);
    if (status != 0)
        return status;
    header[0] = 0;
    status = bitstream_read_u8(&header[0]);
    if (status != 0)
        return status;
    array_vector2u8_clear_and_set_growth(posVec, header[0]);
    for (i = 0; i < header[1]; i++) {
        pPosCopy = posCopy;
        pReadPos = readPos;
        vector2u8_init(pReadPos);
        status = bitstream_read_two_u8((s32)pReadPos);
        if (status != 0)
            return status;
        copy_byte_board_pos(pPosCopy, pReadPos);
        array_vector2u8_push(posVec, pPosCopy);
    }
    return 0;
}

#pragma thumb on
s32 bitstream_write_list8(void *posVec) {
    s32 bitstream_write_u8(u8 *);
    s32 bitstream_write_two_u8(s32);
    s32 byteOffset;
    u8 header[2];
    s32 i;
    void *vec;

    /* Serialize an array_vector2u8 of 8-byte board-position entries: write the
     * element count and growth step as u8s, then the x/y pair of every entry;
     * any nonzero writer status aborts. This is the inverse of bitstream_read_list8.
     * NOTE (same execution): bitstream_write_byte_pair_vec has the same count/growth
     * header and fail-fast element loop — only the per-element writer differs. */
    vec = posVec;
    header[1] = M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_COUNT);
    if (bitstream_write_u8(&header[1]) == 0) {
        header[0] = M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_GROWTH);
        if (bitstream_write_u8(&header[0]) == 0) {
            i = 0;
            if (M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_COUNT) > 0) {
                byteOffset = i;
                do {
                    if (bitstream_write_two_u8((s32)((u8 *)M2C_FIELD(vec, void **, ARRAY_VECTOR2U8_LIST) + byteOffset)) != 0) {
                        return;
                    }
                    byteOffset += ARRAY_VECTOR2U8_ENTRY_SIZE;
                    i += 1;
                } while (i < M2C_FIELD(vec, s32 *, ARRAY_VECTOR2U8_COUNT));
            }
            return 0;
        }
    }
}

/* Reads one byte from the save bitstream into *outByte through a zeroed scratch
 * byte, returning the read status (0 on success); the destination is left
 * untouched when the read fails. NOTE (same execution):
 * bitstream_write_u8_into_byte is the write counterpart, and
 * bitstream_read_byte_pair repeats this read-a-byte-then-store pattern for a
 * two-byte reference, but no function runs this exact body. */
s32 bitstream_read_u8_into_byte(u8 *outByte) {
    u8 value;
    s32 status;

    value = 0;
    status = bitstream_read_u8(&value);
    if (status == 0) {
        *outByte = value;
        status = 0;
    }
    return status;
}

/* Writes one byte to the save bitstream by copying *inByte into a scratch byte
 * and passing its address to bitstream_write_u8 (a one-byte write).
 * NOTE (same execution): bitstream_read_u8_into_byte is the read counterpart
 * with the same one-byte scratch pattern, and bitstream_read_byte_pair repeats
 * it for a two-byte reference, but no function runs this exact body. */
void bitstream_write_u8_into_byte(u8 *inByte) {
    u8 scratchByte;

    scratchByte = *inByte;
    bitstream_write_u8(&scratchByte);
}

/* Reads a single byte from the save bitstream: thin wrapper that forwards SRC to
 * bitstream_read_bytes with a length of one. NOTE (same execution):
 * bitstream_read_u8_alt forwards the same one-byte read, while bitstream_write_u8
 * / bitstream_write_u8_alt are the write counterparts (same shape, opposite
 * direction); none emits byte-identical code because the local prototype and
 * return type differ. */
M2C_UNK bitstream_read_u8(M2C_UNK src) {
    M2C_UNK bitstream_read_bytes(M2C_UNK, M2C_UNK);
    return bitstream_read_bytes(src, 1);
}

M2C_UNK bitstream_write_u8(M2C_UNK src) {
    M2C_UNK bitstream_write_bytes(M2C_UNK, M2C_UNK);
    /* Writes a single byte from src to the save bitstream by tail-calling the generic
     * byte writer with length 1. SAME EXECUTION: byte-identical to
     * bitstream_write_u8_alt; bitstream_read_u8 is the same one-byte wrapper with the
     * reader, and bitstream_write_u16/u32 use this shape with 2/4 bytes. */
    return bitstream_write_bytes(src, 1);
}

/* Reads a single byte from the save bitstream via bitstream_read_bytes and returns
 * its status (nonzero on failure). This alternate u8 entry point moves the one-byte
 * presence tags used by bitstream_read_optional_ref.
 * NOTE (same execution): byte-identical to bitstream_read_u8 (same body and call);
 * bitstream_write_u8 / bitstream_write_u8_alt share the one-byte wrapper shape with
 * bitstream_write_bytes, and bitstream_read_u16 differs only in the length argument. */
s32 bitstream_read_u8_alt(M2C_UNK src) {
    return bitstream_read_bytes(src, 1);
}

s32 bitstream_write_u8_alt(M2C_UNK bytePtr) {
    /* Writes one byte from BYTEPTR to the save bitstream through the generic byte writer.
     * NOTE (same execution): bitstream_write_u8 is an identical one-byte writer
     * (bitstream_write_bytes(bytePtr, 1)); the _alt suffix is a separate symbol copy. */
    return bitstream_write_bytes(bytePtr, 1);
}

s32 bitstream_read_u16(M2C_UNK src) {
    /* Read a two-byte value from the save bitstream by forwarding SRC to the generic
     * byte reader with length 2, returning its status (nonzero on failure).
     * NOTE (same execution): bitstream_read_u8 / bitstream_read_u8_alt use this same
     * wrapper with length 1, bitstream_write_u16 is the two-byte write twin and
     * bitstream_read_u32 the four-byte twin; only the callee and length differ. */
    return bitstream_read_bytes(src, 2);
}

/* Writes two bytes from SRC to the save bitstream by tail-calling the generic byte
 * writer with length 2, returning its status (nonzero on failure).
 * SAME EXECUTION: bitstream_read_u16 is the two-byte reader of the same wrapper shape;
 * bitstream_write_u8 / bitstream_write_u8_alt use length 1 and bitstream_write_u32 /
 * bitstream_write_u32_alt use length 4. */
s32 bitstream_write_u16(M2C_UNK src) {
    return bitstream_write_bytes(src, 2);
}

/* Reads four bytes from SRC through the generic save-bitstream byte reader: a
 * length-4 tail call to bitstream_read_bytes. NOTE (same execution):
 * bitstream_read_u32_alt, bitstream_read_destroy_obj_type and bitstream_read_build_count
 * run this exact body (same call and length 4), while bitstream_write_u32 and
 * its twins share the wrapper shape with bitstream_write_bytes. */
void bitstream_read_u32(M2C_UNK src) {
    bitstream_read_bytes(src, 4);
}

/* Writes four bytes from SRC to the save bitstream by tail-calling the generic byte
 * writer with length 4. NOTE (same execution): bitstream_write_u32_multi_construct, bitstream_write_u32_obj_type
 * and bitstream_write_u32_alt run this exact body (same call and length 4), and
 * bitstream_write_u16 / bitstream_write_u8 share the wrapper shape with lengths 2/1. */
void bitstream_write_u32(M2C_UNK src) {
    bitstream_write_bytes(src, 4);
}

void bitstream_read_build_count(M2C_UNK buildCountAddr) {
    /* Reads the construct-multiple command's build-site count (a four-byte field)
     * from the save bitstream by tail-calling bitstream_read_bytes with length 4.
     * NOTE (same execution): byte-identical to bitstream_read_u32,
     * bitstream_read_u32_alt and bitstream_read_destroy_obj_type, which all run
     * the same bitstream_read_bytes(addr, 4) call; the bitstream_write_u32
     * family shares the wrapper shape in the write direction. */
    bitstream_read_bytes(buildCountAddr, 4);
}

void bitstream_write_u32_multi_construct(M2C_UNK src) {
    /* Writes four bytes from src to the save bitstream via the generic byte writer.
     * NOTE (same execution): byte-identical to bitstream_write_u32,
     * bitstream_write_u32_obj_type and bitstream_write_u32_alt; this copy writes the
     * construct-multiple command's u32 field at offset 76. */
    bitstream_write_bytes(src, 4);
}

void bitstream_read_destroy_obj_type(M2C_UNK objTypeAddr) {
    /* Reads the four-byte destroy-object type id into OBJTYPEADDR from the save
     * bitstream. NOTE (same execution): byte-identical to bitstream_read_u32,
     * bitstream_read_u32_alt and bitstream_read_build_count (all bitstream_read_bytes(addr, 4));
     * bitstream_write_u32_obj_type is the four-byte write counterpart. */
    bitstream_read_bytes(objTypeAddr, 4);
}

void bitstream_write_u32_obj_type(M2C_UNK objTypeAddr) {
    /* Writes the 4-byte target unit type at OBJTYPEADDR (the destroy-marked-units
     * objective field) to the save bitstream via a length-4 tail call to
     * bitstream_write_bytes. NOTE (same execution): byte-identical to
     * bitstream_write_u32, bitstream_write_u32_alt and bitstream_write_u32_multi_construct (same call
     * and length); bitstream_read_destroy_obj_type is the read twin. */
    bitstream_write_bytes(objTypeAddr, 4);
}

/* Reads four bytes from SRC through the generic save-bitstream byte reader: a
 * length-4 tail call to bitstream_read_bytes. NOTE (same execution):
 * bitstream_read_u32, bitstream_read_build_count and bitstream_read_destroy_obj_type run this
 * exact body (same call and length 4); bitstream_write_u32_alt is the write twin. */
void bitstream_read_u32_alt(M2C_UNK src) {
    bitstream_read_bytes(src, 4);
}

/* Writes four bytes from SRC through the generic save-bitstream byte writer: a
 * length-4 tail call to bitstream_write_bytes. NOTE (same execution):
 * bitstream_write_u32, bitstream_write_u32_obj_type and bitstream_write_u32_multi_construct run this
 * exact body (same call and length 4), while bitstream_read_u32 and its twins
 * share the wrapper shape with bitstream_read_bytes. */
void bitstream_write_u32_alt(M2C_UNK src) {
    bitstream_write_bytes(src, 4);
}

/* Read the two coordinate bytes of a tagged board position from the bitstream:
 * read into +4 (x) first and +5 (y) second, returning the first read error if any.
 * NOTE (same execution): bitstream_write_two_u8 is the exact inverse with the
 * same fail-fast two-byte skeleton. */
s32 bitstream_read_two_u8(s32 posAddr) {
    s32 status;

    status = bitstream_read_u8(posAddr + 4);
    if (status == 0) {
        status = bitstream_read_u8(posAddr + 5);
        if (status == 0) {
            status = 0;
        }
    }
    return status;
}

s32 bitstream_write_two_u8(s32 pos) {
    s32 status;

    /* Writes the two coordinate bytes (offsets 4 and 5) of an 8-byte board-position
     * Vec2b to the save bitstream, stopping on the first nonzero writer status.
     * NOTE (same execution): bitstream_read_two_u8 is the byte-identical read twin,
     * with the same fail-fast shape and bitstream_read_u8 in place of the writer. */
    status = bitstream_write_u8(pos + 4);
    if (status == 0) {
        status = bitstream_write_u8(pos + 5);
        if (status == 0) {
            status = 0;
        }
    }
    return status;
}

M2C_UNK bitstream_read_bytes(M2C_UNK src, s32 length) {
    s32 bitstream_read_reset(void);
    M2C_UNK sound_stream_write(M2C_UNK, s32);
    extern M2C_UNK gSettingsSlotPreviewState;

    /* Resets the save bitstream reader, advances the running byte count by LENGTH,
     * then writes LENGTH bytes from SRC into the active sound stream. NOTE (same
     * execution): bitstream_write_bytes is the twin — the same count-then-transfer
     * shape, but it flushes the bit writer and calls sound_stream_write_raw; the
     * bitstream_read_u8/u16/u32 wrappers all call this with 1/2/4. */
    if (bitstream_read_reset() == 0) {
        M2C_FIELD(&gSettingsSlotPreviewState, s32 *, BITSTREAM_BYTE_COUNT) = (s32)(M2C_FIELD(&gSettingsSlotPreviewState, s32 *, BITSTREAM_BYTE_COUNT) + length);
        sound_stream_write(src, length);
    }
}

/* Flushes the shared save bitstream, advances its running byte count by LENGTH,
 * then writes LENGTH bytes from SRC into the active sound stream's raw DMA buffer.
 * NOTE (same execution): bitstream_read_bytes is the read twin — the same
 * count-then-transfer shape, but it resets the bitstream reader and calls
 * sound_stream_write; bitstream_write_u8 / bitstream_write_u32 call this with 1/4. */
M2C_UNK bitstream_write_bytes(M2C_UNK src, s32 length) {
    s32 bitstream_flush(void);
    M2C_UNK sound_stream_write_raw(M2C_UNK, s32);
    extern M2C_UNK data_02154468;
    if (bitstream_flush() == 0) {
        M2C_FIELD(&data_02154468, s32 *, BITSTREAM_BYTE_COUNT) = (s32)(M2C_FIELD(&data_02154468, s32 *, BITSTREAM_BYTE_COUNT) + length);
        sound_stream_write_raw(src, length);
    }
}

s32 bitstream_read_blueprint_list_ref(s32 *outList) {
    s32 catalog_get_blueprint_list(u8);
    u8 refBytes[2];
    s32 status;

    /* Reads a tagged blueprint-list reference into *outList: a null tag stores 0,
     * tag BY_ID reads a one-byte blueprint id and resolves it through
     * catalog_get_blueprint_list, tag UNCHANGED leaves *outList alone, and any
     * unknown tag is treated as null. Returns 0 on success, nonzero on a short read.
     * NOTE (same execution): the tag-then-id chain is shared with
     * deserialize_read_optional_blueprint_list; the fail-fast u8 reads are the same
     * as bitstream_read_optional_ref_u8. */
    refBytes[1] = 0;
    status = bitstream_read_u8(&refBytes[1]);
    if (status != 0) {
        return status;
    }
    switch (refBytes[1]) {
    case BITSTREAM_BLUEPRINT_REF_NULL:
        *outList = 0;
        break;
    case BITSTREAM_BLUEPRINT_REF_BY_ID:
        refBytes[0] = 0;
        status = bitstream_read_u8(&refBytes[0]);
        if (status != 0) {
            return status;
        }
        *outList = catalog_get_blueprint_list(refBytes[0]);
        break;
    case BITSTREAM_BLUEPRINT_REF_UNCHANGED:
        break;
    default:
        *outList = 0;
        break;
    }
    return 0;
}

s32 func_0204b8cc(void *group) {
    s32 group_blueprint_id_is_standard(void *);
    extern u8 g_bitstream_blueprint_ref_tag_by_id;
    extern u8 g_bitstream_blueprint_ref_tag_null;
    u8 idByte;
    s32 ret;

    /* Writes the group's blueprint-list id as a tagged byte: BY_ID plus the id
     * when the group has a standard id, NULL when the group is null (a non-null
     * group with a non-standard id writes nothing). Same execution as the
     * tag-then-byte chain of bitstream_write_optional_ref_u8; the inverse reader
     * is bitstream_read_blueprint_list_ref. This is
     * bitstream_write_blueprint_list_ref. */
    if (group != NULL) {
        if (group_blueprint_id_is_standard(group) != 0) {
            ret = bitstream_write_u8(&g_bitstream_blueprint_ref_tag_by_id);
            if (ret != 0) {
                return ret;
            }
            idByte = *(u8 *)(*(u8 **)((u8 *)group + GROUP_BLUEPRINT_INFO) + GROUP_BLUEPRINT_LIST_ID);
            ret = bitstream_write_u8(&idByte);
            if (ret != 0) {
                return ret;
            }
        }
    } else {
        ret = bitstream_write_u8(&g_bitstream_blueprint_ref_tag_null);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

s32 bitstream_read_optional_ref(s32 *outMember) {
    s32 unit_group_find_member_by_id_or_first(s32, u16);
    s32 groupRef;
    u16 memberId;
    u8 hasRef;
    s32 status;

    /* Read an optional unit-group member reference: a zero presence tag stores a null
     * output, while a nonzero tag reads a blueprint-list reference and a u16 member id
     * and resolves the member. Returns 0 on success or a short-read status otherwise.
     * NOTE (same execution): the fail-fast tag/read/resolve chain is shared with
     * bitstream_read_optional_ref_u8 and bitstream_read_blueprint_list_ref. */
    *outMember = BITSTREAM_OPTIONAL_REF_NULL;
    hasRef = BITSTREAM_OPTIONAL_REF_NULL;
    status = bitstream_read_u8_alt(&hasRef);
    if (status != 0) {
        return status;
    }
    if (hasRef != BITSTREAM_OPTIONAL_REF_NULL) {
        groupRef = 0;
        status = bitstream_read_blueprint_list_ref(&groupRef);
        if (status != 0) {
            return status;
        }
        memberId = 0;
        status = bitstream_read_u16(&memberId);
        if (status != 0) {
            return status;
        }
        *outMember = unit_group_find_member_by_id_or_first(groupRef, memberId);
    }
    return 0;
}

/* Write an optional unit-group member reference to the save bitstream: a presence
 * byte (NULL or PRESENT), followed, when present, by the owning group's tagged
 * blueprint-list reference and the member's u16 id. Returns 0 on success or the
 * short-write status otherwise.
 * NOTE (same execution): the fail-fast tag/write chain is shared with
 * bitstream_write_optional_ref_u8, which uses a plain u8 tag and id; the inverse
 * reader is bitstream_read_optional_ref. */
s32 bitstream_write_optional_ref(void *member) {
    u8 tagAndId[4];
    s32 ret;

    tagAndId[0] = (member != NULL) ? BITSTREAM_OPTIONAL_REF_PRESENT : BITSTREAM_OPTIONAL_REF_NULL;
    ret = bitstream_write_u8_alt((M2C_UNK)tagAndId);
    if (ret != 0) {
        return ret;
    }
    if (member != NULL) {
        ret = bitstream_write_blueprint_list_ref(*(void **)((u8 *)member + UNIT_GROUP_MEMBER_OWNER));
        if (ret != 0) {
            return ret;
        }
        *(u16 *)&tagAndId[2] = *(u16 *)(*(u8 **)((u8 *)member + UNIT_GROUP_MEMBER_INFO) + UNIT_GROUP_MEMBER_ID);
        ret = bitstream_write_u16((M2C_UNK)&tagAndId[2]);
        if (ret != 0) {
            return ret;
        }
    }
    return 0;
}

/* Reads an optional upgrade-blueprint ref: a one-byte tag, then, when it is
 * BITSTREAM_UPGRADE_REF_PRESENT, a one-byte descriptor id resolved to the ref
 * handle. A NULL tag stores a null handle. Returns 0 on success, nonzero on a
 * short read. SAME EXECUTION: the fail-fast tag/read/resolve chain is shared
 * with bitstream_read_optional_ref and bitstream_read_blueprint_list_ref. */
s32 bitstream_read_optional_ref_u8(s32 *outRef) {
    s32 upgrade_blueprint_ref_by_id(u8);
    u8 tagAndId[2];
    s32 status;

    tagAndId[1] = BITSTREAM_UPGRADE_REF_NULL;
    status = bitstream_read_u8(&tagAndId[1]);
    if (status != 0) {
        return status;
    }
    if (tagAndId[1] != BITSTREAM_UPGRADE_REF_NULL) {
        tagAndId[0] = 0;
        status = bitstream_read_u8(&tagAndId[0]);
        if (status != 0) {
            return status;
        }
        *outRef = upgrade_blueprint_ref_by_id(tagAndId[0]);
    } else {
        *outRef = 0;
    }
    return 0;
}

/* Writes an optional upgrade-blueprint reference as a tagged byte: tag PRESENT plus
 * the ref's descriptor id when ref is non-null, tag NULL when it is null. Returns 0
 * on success or a write status otherwise.
 * SAME EXECUTION: the fail-fast tag-then-byte chain is shared with
 * bitstream_write_blueprint_list_ref (func_0204b8cc), which writes its own tag bytes;
 * the inverse reader is bitstream_read_optional_ref_u8. */
s32 bitstream_write_optional_ref_u8(void *ref) {
    u8 upgrade_blueprint_ref_get_id(void *);
    extern u8 g_bitstream_optional_ref_u8_tag_present;
    extern u8 g_bitstream_optional_ref_u8_tag_null;
    u8 idByte;
    s32 status;

    if (ref != NULL) {
        status = bitstream_write_u8(&g_bitstream_optional_ref_u8_tag_present);
        if (status != 0) {
            return status;
        }
        idByte = upgrade_blueprint_ref_get_id(ref);
        status = bitstream_write_u8(&idByte);
        if (status != 0) {
            return status;
        }
    } else {
        status = bitstream_write_u8(&g_bitstream_optional_ref_u8_tag_null);
        if (status != 0) {
            return status;
        }
    }
    return 0;
}

/* Section-tag writer for the save bitstream: accepts a section tag id and always
 * reports success. In this build no tag is actually written, so the whole function
 * is a stub.
 * SAME EXECUTION: bitstream_read_section_tag (the read-side counterpart) and
 * bitstream_read_section_tag's callers' checks all collapse to this same
 * always-return-0 body. */
s32 bitstream_write_section_tag(s32 tag) {
    return 0;
}

/* Section-tag reader for the save bitstream: accepts the expected section tag id
 * and always reports success. In this build nothing is checked, so the whole
 * function is a stub.
 * SAME EXECUTION: bitstream_write_section_tag (the write-side counterpart) is the
 * always-return-0 twin of this function. */
s32 bitstream_read_section_tag(s32 tag) {
    return 0;
}

u32 bits_mask_low(s32 value, s32 bitCount) {
    s32 shift;

    /* Keep only the low bitCount bits of value: shift the requested width out to
     * the left and back in, clearing everything above it. Callers use it to clamp
     * save-field values (bits_truncate) and to trim a just-read bitstream field
     * (bitstream_read_bits) to its declared width.
     * NOTE (same execution): no byte-identical whole-function twin is known; the
     * mask is emitted inline at other call sites instead. */
    shift = 32 - bitCount;
    return (u32)(value << shift) >> shift;
}

u32 bits_truncate(u32 value, u32 bitCount) {
    u32 masked;

    /* Clamp a save-field value to the range representable in bitCount bits: keep it
     * when it fits, otherwise return the all-ones maximum for that width.
     * NOTE (same execution): settings_load, save_skirmish_totals and collection_save_flags
     * all clamp their fields with this before bitstream_write_bits at the matching width;
     * no byte-identical whole-function twin is known. */
    masked = bits_mask_low(value, bitCount);
    if (masked != value) {
        masked = bits_mask_low(4294967295U, bitCount);
    }
    return masked;
}

/* Same execution as the original: the pair byte at sp+4 is read as
   `add r6,sp,#4; ldrb r0,[r6]` in the ROM, while we emit
   `add r6,sp,#0; ldrb r0,[r6,#4]` (identical effective address). */
u32 bitstream_read_bits(u32 *arg0, s32 arg1) {
    u32 bitstream_read_bit(u8 *);
    void bitstream_trace_noop(M2C_UNK, M2C_UNK, M2C_UNK);
    struct {
        s32 count;
        u8 buf[4];
    } s;
    s32 i;
    u32 ret;

    s.count = arg1;
    *arg0 = 0;
    for (i = s.count - 1; i >= 0; i--) {
        ret = bitstream_read_bit(s.buf);
        if (ret != 0) {
            return ret;
        }
        *arg0 = (*arg0 << 1) | s.buf[0];
    }
    *arg0 = bits_mask_low(*arg0, s.count);
    bitstream_trace_noop(0x20000, *arg0, s.count);
    return 0;
}

s32 bitstream_write_bits(s32 *value, s32 bitCount) {
    void bitstream_trace_noop(s32, s32, s32);
    s32 bitstream_write_shared_bit(u8 *);
    u8 bit;
    s32 count;
    s32 i;
    s32 status;

    /* Appends the low bitCount bits of *value to the shared save bitstream, most
     * significant bit first, via bitstream_write_shared_bit; returns the first
     * write error, or 0. NOTE (same execution): no byte-identical twin;
     * bitstream_read_bits is the inverse reader and shares the no-op trace tail. */
    count = bitCount;
    i = bitCount - 1;
    if (i >= 0) {
        do {
            bit = (*value & (1 << i)) ? 1 : 0;
            status = bitstream_write_shared_bit(&bit);
            if (status != 0) {
                return status;
            }
            i--;
        } while (i >= 0);
    }
    bitstream_trace_noop(131072, *value, count);
    return 0;
}

/* No-op bitstream trace hook: bitstream_read_bits and bitstream_write_bits both
 * call it with the fixed 0x20000 tag, the transferred value and the bit count
 * after a field has been moved; this build records nothing.
 * NOTE (same execution): the empty bx lr body is byte-identical to the other
 * no-op stubs in this file (such as campaign_mission_setup_noop). */
void bitstream_trace_noop(M2C_UNK tag, M2C_UNK value, M2C_UNK bitCount) {
}

u32 bitstream_read_bit(u8 *outBit) {
    extern M2C_UNK gSettingsSlotPreviewState;
    extern M2C_UNK data_02154469;
    s32 status;

    /* Reads the next bit of the shared save bitstream into *outBit: when no bits are
     * buffered, pull in a fresh byte via bitstream_read_u8 (propagating any error),
     * then take the top pending bit and decrement the bit cursor.
     * NOTE (same execution): no byte-identical twin; bitstream_write_shared_bit is the matching
     * write-one-bit counterpart and shares only the +1/+2 cursor state. */
    *outBit = 0;
    if (M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_BIT_COUNT) == 0) {
        status = bitstream_read_u8((M2C_UNK)&data_02154469);
        if (status != 0) {
            return status;
        }
        M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_BIT_COUNT) = BITSTREAM_FULL_BYTE;
    }
    *outBit = (M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_PARTIAL_BYTE) & (1 << (M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_BIT_COUNT) - 1))) != 0;
    M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_BIT_COUNT) = M2C_FIELD(&gSettingsSlotPreviewState, u8 *, BITSTREAM_BIT_COUNT) - 1;
    return 0;
}

/* Appends the single bit in *bit to the shared save bitstream's partial byte:
 * flush a full buffered byte first if the cursor is full, shift the bit in, then
 * advance the bit cursor. Returns the flush error, or 0.
 * NOTE (same execution): no byte-identical twin; bitstream_read_bit is the inverse
 * reader and bitstream_flush is the full/partial-byte emitter called above. */
s32 bitstream_write_shared_bit(u8 *bit) {
    s32 bitstream_flush(void);
    extern M2C_UNK gSettingsSlotPreviewState;
    s32 status;
    u8 scratch;

    if (*((u8 *)&gSettingsSlotPreviewState + BITSTREAM_BIT_COUNT) == BITSTREAM_FULL_BYTE) {
        status = bitstream_flush();
        if (status != 0)
            return status;
    }
    scratch = *((u8 *)&gSettingsSlotPreviewState + BITSTREAM_PARTIAL_BYTE);
    scratch = (scratch << 1) | *bit;
    *((u8 *)&gSettingsSlotPreviewState + BITSTREAM_PARTIAL_BYTE) = scratch;
    scratch = *((u8 *)&gSettingsSlotPreviewState + BITSTREAM_BIT_COUNT);
    *((u8 *)&gSettingsSlotPreviewState + BITSTREAM_BIT_COUNT) = scratch + 1;
    return 0;
}

s32 bitstream_read_reset(void) {
    extern M2C_UNK gSettingsSlotPreviewState;

    /* Reset the shared save bitstream reader: clear the buffered bit count and
     * the partial byte being assembled, then report success.
     * NOTE (same execution): settings_stream_begin zeroes the same +1/+2 cursor
     * state with the identical two-store prefix. */
    M2C_FIELD(&gSettingsSlotPreviewState, s8 *, BITSTREAM_BIT_COUNT) = 0;
    M2C_FIELD(&gSettingsSlotPreviewState, s8 *, BITSTREAM_PARTIAL_BYTE) = 0;
    return 0;
}

s32 bitstream_flush(void) {
    s32 bitstream_write_bits();
    extern M2C_UNK gSettingsSlotPreviewState;
    extern M2C_UNK data_02154469;
    extern M2C_UNK data_021486cc;
    s32 padValue;
    u32 bufferedBits;
    s32 writeStatus;
    s32 status;

    /* Flush the shared save bitstream: emit a full buffered byte, or zero-pad a
     * partial byte and recursively emit it, then clear the bit cursor. Returns
     * the first byte/bit write error, or 0. NOTE (same execution): no other
     * function has this flush body; bitstream_write_shared_bit (write one bit) and
     * bitstream_read_bit (read one bit) only share the +1/+2 cursor state. */
    bufferedBits = *(u8 *)((u8 *)&gSettingsSlotPreviewState + BITSTREAM_BIT_COUNT);
    if (bufferedBits == BITSTREAM_FULL_BYTE) {
        *(u8 *)((u8 *)&gSettingsSlotPreviewState + BITSTREAM_BIT_COUNT) = 0;
        status = bitstream_write_u8(&data_02154469);
        if (status != 0) {
            return status;
        }
        *(u8 *)((u8 *)&gSettingsSlotPreviewState + BITSTREAM_PARTIAL_BYTE) = 0;
    } else if (bufferedBits != 0) {
        padValue = 0;
        writeStatus = bitstream_write_bits(&padValue, (u8)(BITSTREAM_FULL_BYTE - bufferedBits), &data_021486cc);
        bitstream_flush();
        if (writeStatus != 0) {
            return writeStatus;
        }
    }
    return 0;
}

void *card_page_init(void *page, s32 baseOffset, s32 totalSize, s32 allocTag) {
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_card_page_vtable;

    /* Initialize one settings card page: install the base list-item vtable, then the
     * card-page vtable, and record the allocator tag, byte offset, total/payload
     * sizes and cleared CRC state. NOTE (same execution): the vtable-install prefix
     * is shared with sim_continent_list_item_init and event_listener_construct. */
    M2C_FIELD(page, M2C_UNK **, CARD_PAGE_VTABLE) = &g_list_item_vtable;
    M2C_FIELD(page, s32 *, CARD_PAGE_UNUSED) = 0;
    M2C_FIELD(page, M2C_UNK **, CARD_PAGE_VTABLE) = &g_card_page_vtable;
    M2C_FIELD(page, s32 *, CARD_PAGE_ALLOC_TAG) = allocTag;
    M2C_FIELD(page, s32 *, CARD_PAGE_BASE_OFFSET) = baseOffset;
    M2C_FIELD(page, s32 *, CARD_PAGE_TOTAL_SIZE) = totalSize;
    M2C_FIELD(page, s32 *, CARD_PAGE_DATA_SIZE) = (s32)(totalSize - card_page_checksum_size());
    M2C_FIELD(page, s8 *, CARD_PAGE_DIRTY_FLAG) = 0;
    M2C_FIELD(page, s32 *, CARD_PAGE_BUFFER) = 0;
    return page;
}

/* Size of the CRC word that closes every settings card-page buffer. NOTE (same
 * execution): identical three-instruction `return 4` bodies exist elsewhere; none
 * shares this function's callers. */
s32 card_page_checksum_size(void) {
    return CARD_PAGE_CHECKSUM_SIZE;
}

/* Returns the writable payload capacity of a settings card-page sound stream: the
 * page's total size minus its trailing checksum word. NOTE (same execution): the
 * offset-16 load is the same field read by card_page_total_size, and subtracting
 * card_page_checksum_size here mirrors card_page_init's CARD_PAGE_DATA_SIZE
 * computation; none of them is a whole-function byte twin. */
s32 sound_stream_free_bytes(void *page) {
    return M2C_FIELD(page, s32 *, CARD_PAGE_TOTAL_SIZE) - card_page_checksum_size();
}

/* Total allocated size of a settings card page (payload plus trailing CRC word).
 * NOTE (same execution): a plain offset-16 s32 getter, the same field that
 * sound_stream_free_bytes subtracts the checksum size from; no whole-function twin. */
s32 card_page_total_size(void *page) {
    return M2C_FIELD(page, s32 *, CARD_PAGE_TOTAL_SIZE);
}

s32 sound_stream_verify_writable(void *page) {
    s32 sound_stream_can_write(void *page);

    /* Final check of sound_stream_switch: return 0 when the stream page's cached CRC
     * still matches its recomputed CRC (DMA buffer intact and safe to write), otherwise
     * SOUND_STREAM_ERROR. NOTE (same execution): the call-then-two-constant-return
     * skeleton matches objectives_tab_list_input_callback (which returns 1/0 instead
     * of 0/3), user_join_wifi_game_scroll_callback and campaign_setup_scroll_callback; only the callee
     * and return constants differ. */
    if (sound_stream_can_write(page) != 0) {
        return 0;
    }
    return SOUND_STREAM_ERROR;
}

/* Store a card page's cached checksum word (the value carried across a sound
 * stream switch) in its +CARD_PAGE_CHECKSUM field.
 * NOTE (same execution): a plain +CARD_PAGE_CHECKSUM field setter; card_page_total_size
 * reads a different offset and card_page_write_checksum stores a freshly computed
 * value, so there is no whole-function byte twin. */
void card_page_set_checksum(void *page, s32 checksum) {
    M2C_FIELD(page, s32 *, CARD_PAGE_CHECKSUM) = checksum;
}

#pragma optimization_level 2
/* Same execution pattern as battle_saves_signature_write/func_0204b248: the three
 * fs_current_device state checks with the shared fs_transfer_request fallback. */
s32 func_0204bc44(void *arg0) {
    void *func_0204c6e4(s32, void *, s32);
    void file_io_lock_acquire(s32);
    void file_io_lock_release(s32);
    s32 fs_transfer_request(s32, s32, s32, s32, s32, s32, s32, s32, s32);
    s32 fs_current_device(void);
    extern M2C_UNK data_02148700;
    extern u16 g_file_io_lock_id;
    s32 var_r0, var_r0_2, var_r0_3, var_r4, var_r6, pad;
    pad = 0;
    M2C_FIELD(arg0, s32 *, 32) = func_0204c6e4(M2C_FIELD(arg0, s32 *, 16), &data_02148700, 69);
    var_r4 = 0;
    file_io_lock_acquire(g_file_io_lock_id);
    if ((u8)fs_current_device() == 2) { var_r0 = 1; } else { var_r0 = 0; }
    if (var_r0 != 0) {
        if (fs_transfer_request(M2C_FIELD(arg0, s32 *, 12), M2C_FIELD(arg0, s32 *, 32), M2C_FIELD(arg0, s32 *, 16), 0, 0, 0, 6, 1, pad) != 0) { var_r4 = 1; } else { var_r4 = 0; }
    } else {
        if ((u8)fs_current_device() == 1) { var_r0_2 = 1; } else { var_r0_2 = 0; }
        if (var_r0_2 != 0) {
            if (fs_transfer_request(M2C_FIELD(arg0, s32 *, 12), M2C_FIELD(arg0, s32 *, 32), M2C_FIELD(arg0, s32 *, 16), 0, 0, 0, 6, 1, pad) != 0) { var_r4 = 1; } else { var_r4 = 0; }
        } else {
            if ((u8)fs_current_device() == 3) { var_r0_3 = 1; } else { var_r0_3 = 0; }
            if (var_r0_3 != 0) {
                if (fs_transfer_request(M2C_FIELD(arg0, s32 *, 12), M2C_FIELD(arg0, s32 *, 32), M2C_FIELD(arg0, s32 *, 16), 0, 0, 0, 6, 1, pad) != 0) { var_r4 = 1; } else { var_r4 = 0; }
            }
        }
    }
    var_r6 = 0;
    if (var_r4 == 0) { var_r6 = 1; func_0204ca50(M2C_FIELD(arg0, s32 *, 32)); M2C_FIELD(arg0, s32 *, 32) = 0; }
    file_io_lock_release(g_file_io_lock_id);
    return var_r6;
}
/* Compute the CRC word at the front of a settings card page's DMA buffer: hash the
 * buffer payload after that word (total size minus the 4-byte checksum word) and fold
 * the page's cached checksum word into the same context, then complement the result.
 * NOTE (same execution): no byte-identical twin of this whole function is known;
 * card_page_write_checksum and sound_stream_can_write call it to write/verify that word, while
 * crc32_context_hash_bytes and crc32_update_bytes share the reflected-CRC step with
 * crc32_update_string, which hashes NUL-terminated text for text widgets. */
s32 card_page_compute_checksum(void *page) {
    s32 card_page_total_size(void *);
    void crc32_context_hash_bytes(void *, void *, s32);
    void crc32_update_bytes(void *, void *, s32);
    Crc32Context crcCtx;
    void *buffer;
    s32 payloadLen;

    buffer = *(void **)((u8 *)page + CARD_PAGE_BUFFER);
    payloadLen = card_page_total_size(page) - CARD_PAGE_CHECKSUM_SIZE;
    crc32_context_hash_bytes(&crcCtx, (u8 *)buffer + CARD_PAGE_CHECKSUM_SIZE, payloadLen);
    crc32_update_bytes(&crcCtx, (u8 *)page + CARD_PAGE_CHECKSUM, CARD_PAGE_CHECKSUM_SIZE);
    return ~crcCtx.crc;
}
void card_page_write_checksum(void *page) {
    s32 card_page_compute_checksum(void *);
    s32 *checksumWord;

    /* Recompute a card page's CRC and store it in the first word of its DMA buffer.
     * NOTE (same execution): sound_stream_can_write loads this same +CARD_PAGE_BUFFER
     * pointer and compares that word instead of storing it, so the two share the
     * load/CRC sequence and differ only in the final store versus compare. */
    checksumWord = M2C_FIELD(page, s32 **, CARD_PAGE_BUFFER);
    *checksumWord = card_page_compute_checksum(page);
}

s32 sound_stream_can_write(void *page) {
    s32 card_page_compute_checksum(void *);
    s32 *cachedChecksum;

    /* Return 1 when the sound stream's cached CRC word still equals the CRC freshly
     * recomputed from its card page (so its DMA buffer is intact and safe to write),
     * 0 otherwise. NOTE (same execution): card_page_write_checksum loads this same +32 buffer
     * pointer and writes the freshly computed checksum into its first word; this
     * function loads the identical pointer and compares that word, so the two share
     * the load/CRC sequence and differ only in the final store versus compare. */
    cachedChecksum = M2C_FIELD(page, s32 **, CARD_PAGE_BUFFER);
    if (*cachedChecksum == card_page_compute_checksum(page)) {
        return 1;
    }
    return 0;
}

#pragma optimization_level 2
