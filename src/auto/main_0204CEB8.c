/* 95 functions from 0x0204CEB8 to 0x0204DEA4 (main), found by ds-decomp. */
#include "common.h"
#pragma cplusplus on
/* Vtable of a ref-counted effect object: slot 1 (m1) destroys the object when
 * its refcount (object +8) reaches zero. */
struct EffectRefVtable {
    virtual void m0();
    virtual void m1();
};
/* Interface of the campaign-mission overlay handle passed to the slot constructor:
 * virtual slot 11 (m11, +44) reports the archive overlay index to load. */
struct CampaignMissionOverlaySource {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual s32 m11();
};
#pragma cplusplus off

void nclr_pltt_section_file_loaded(M2C_UNK plttSection, M2C_UNK loader) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK nclr_install_pltt_section(s32, M2C_UNK);
    extern M2C_UNK g_gfx_section_load_file_context;

    /* Completion callback for the palette-cycle NCLR load: take the loaded palette
     * blob (file 200) through the shared UI gfx file context and install its PLTT
     * section into the destination slot.
     * NOTE (same execution): nftr_cebk_file_loaded, font_char_section_file_loaded,
     * ncgr_char_file_loaded and nscr_scrn_section_file_loaded run this same
     * take-resource/install-section skeleton with a different file id and installer. */
    nclr_install_pltt_section(file_loaded_callback_take_resource(loader, &g_gfx_section_load_file_context, NCLR_PLTT_SECTION_FILE_ID), plttSection);
}

void ncgr_char_file_loaded(M2C_UNK out_section, M2C_UNK callback) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK ncgr_relocate_char_section(s32, M2C_UNK);
    extern M2C_UNK g_gfx_section_load_file_context;

    /* File-loaded callback: take the NCGR CHAR resource from the shared gfx section
     * load context and relocate its CHAR section into the destination slot.
     * NOTE (same execution): nftr_cebk_file_loaded, font_char_section_file_loaded,
     * nclr_pltt_section_file_loaded and nscr_scrn_section_file_loaded run the same
     * take-resource/install-section sequence with different file ids and installers. */
    ncgr_relocate_char_section(file_loaded_callback_take_resource(callback, &g_gfx_section_load_file_context, NCGR_CHAR_SECTION_FILE_ID), out_section);
}

/* Completion callback for an NSCR screen layout: take the loaded resource (file
 * id 236) through the shared UI gfx file context and install its SCRN section
 * into the destination nscr object.
 * NOTE (same execution): nftr_cebk_file_loaded, font_char_section_file_loaded,
 * nclr_pltt_section_file_loaded and ncgr_char_file_loaded share this
 * take-resource/install-section skeleton, differing only in file id and installer. */
void nscr_scrn_section_file_loaded(M2C_UNK nscr, M2C_UNK effect) {
    s32 file_loaded_callback_take_resource(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK nscr_install_scrn_section(s32, M2C_UNK);
    extern M2C_UNK g_gfx_section_load_file_context;

    nscr_install_scrn_section(file_loaded_callback_take_resource(effect, &g_gfx_section_load_file_context, NSCR_SCRN_SECTION_FILE_ID), nscr);
}

#pragma cplusplus on
#pragma thumb on
/* Constructor for a campaign-mission managed overlay slot: ask the handle for its
 * archive overlay index, initialise the base slot with a zero load-state index,
 * install this class's vtable, cache the handle at +16 and return the slot.
 * NOTE (same execution): the base-init / install-vtable / store-field / return-self
 * shape is shared with the other slot constructors (e.g. timer_objective_init); only the
 * vtable and cached field differ. */
extern "C" void *campaign_mission_overlay_slot_init(void *slot, void **handle) {
    M2C_UNK overlay_slot_init(void *, s32, M2C_UNK);
    extern M2C_UNK g_campaign_mission_overlay_slot_vtable;
    overlay_slot_init(slot, ((CampaignMissionOverlaySource *)handle)->m11(), 0);
    M2C_FIELD(slot, M2C_UNK **, OVERLAY_SLOT_VTABLE) = &g_campaign_mission_overlay_slot_vtable;
    M2C_FIELD(slot, void ***, OVERLAY_SLOT_HANDLE) = handle;
    return slot;
}
#pragma cplusplus off
#pragma thumb on
/* Non-deleting destructor (vtable slot 00) for the campaign-mission managed overlay
 * slot: run the shared overlay-slot cleanup with no explicit argument (the instance
 * is still in r0) and return the instance pointer unchanged so the destructor chain
 * can go on; slot 01 is the one that frees the object.
 * NOTE (same execution): byte-identical to the other *_slot_00 non-deleting
 * destructors such as campaign_mission1_no_bones_about_it_act1_slot_00 and
 * campaign_mission4_towering_achievement_act2_slot_00, each calling a destroy thunk
 * with no argument and returning its input. */
s32 campaign_mission_overlay_slot_00(s32 self) {
    M2C_UNK campaign_mission_overlay_slot_destroy();
    campaign_mission_overlay_slot_destroy();
    return self;
}

/* Slot 01 (destructor) of the campaign-mission managed overlay slot vtable:
 * tear down the overlay slot, free the effect object `self`, then return it.
 * SAME EXECUTION as the other slot_01 destructors, e.g.
 * campaign_mission4_towering_achievement_act2_slot_01 and
 * campaign_mission1_no_bones_about_it_act1_slot_01: a base-cleanup call,
 * effect_free(self), then return self. */
s32 campaign_mission_overlay_slot_01(s32 self) {
    M2C_UNK campaign_mission_overlay_slot_destroy();
    M2C_UNK effect_free(s32);
    campaign_mission_overlay_slot_destroy();
    effect_free(self);
    return self;
}

#pragma thumb on
/* Dispatch an event id into the active overlay: call the entry point each overlay
 * installs through overlay_entry_point_set (g_overlay_entry_point), passing the
 * campaign-mission handle cached at OVERLAY_SLOT_HANDLE (+16) in the slot.
 * NOTE (same execution): no byte-identical twin; user_screen_deactivate_callback and user_job_action_bind_unit_and_commit
 * make the same kind of indirect call but through a vtable slot of the object
 * rather than through the global overlay entry-point pointer. */
void overlay_entry_dispatch(void **slot, M2C_UNK eventId) {
    extern M2C_UNK g_overlay_entry_point;
    ((void (*)(void *, M2C_UNK))g_overlay_entry_point)(M2C_FIELD(slot, void **, OVERLAY_SLOT_HANDLE), eventId);
}
/* Installs ENTRYPOINT as the active overlay entry point by storing it into the
 * shared g_overlay_entry_point global that overlay_entry_dispatch calls through.
 * NOTE (same execution): every ovNNN overlay register veneer (ov000, ov001, ov002,
 * ...) runs the same one-call overlay_entry_point_set(&entryThunk), differing only
 * in the entry-thunk address passed in. */
void overlay_entry_point_set(s32 entryPoint) {
    extern s32 g_overlay_entry_point;
    g_overlay_entry_point = entryPoint;
}

#pragma optimization_level 2
/* Startup init: zero the first per-index overlay load-state entry (owner, loaded flag,
 * staged index) in the shared array at g_overlay_load_states, returning the value written (0).
 * NOTE (same execution): the single-trip clear-loop skeleton matches skirmish_overlay_items_clear_save_flags and
 * sound_voice_callback_slots_init; get_overlay_load_state indexes this same array by
 * OVERLAY_LOAD_STATE_SIZE. The loop needs optimization level 2 or MWCC deletes it. */
u32 overlay_load_state_clear_first_entry(void) {
    extern M2C_UNK g_overlay_load_states;
    u32 clearValue;
    u32 i;
    u8 *entry;

    i = 0;
    clearValue = i;
    entry = (u8 *)&g_overlay_load_states;
    do {
        M2C_FIELD(entry, s32 *, OVERLAY_LOAD_STATE_OWNER) = clearValue;
        M2C_FIELD(entry, u8 *, OVERLAY_LOAD_STATE_LOADED) = clearValue;
        M2C_FIELD(entry, s32 *, OVERLAY_LOAD_STATE_INDEX) = clearValue;
        i++;
        entry += OVERLAY_LOAD_STATE_SIZE;
    } while (i < 1);
    return clearValue;
}
#pragma optimization_level reset

#pragma thumb on
/* Constructor for a managed overlay slot: install the base destructor vtable, cache
 * the archive overlay index (+8), bind the slot to the shared per-index load-state
 * entry (+12), capture that entry's current owner as the previous slot (+4), then
 * load/activate the overlay through overlay_slot_load and return the slot.
 * NOTE (same execution): campaign_mission_overlay_slot_init calls this base
 * constructor before installing its derived vtable, and the other derived-slot
 * constructors share the same base-init / return-self shape. */
M2C_UNK overlay_slot_init(void *slot, s32 overlayIndex, M2C_UNK stateIndex) {
    void overlay_slot_load(void *);
    s32 *get_overlay_load_state(M2C_UNK);
    extern M2C_UNK g_overlay_slot_vtable;
    s32 *loadState;

    M2C_FIELD(slot, M2C_UNK **, OVERLAY_SLOT_VTABLE) = &g_overlay_slot_vtable;
    M2C_FIELD(slot, s32 *, OVERLAY_SLOT_INDEX) = overlayIndex;
    loadState = get_overlay_load_state(stateIndex);
    M2C_FIELD(slot, s32 **, OVERLAY_SLOT_STATE) = loadState;
    M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS) = (s32)*loadState;
    overlay_slot_load(slot);
    return (M2C_UNK)slot;
}

#pragma thumb on
/* Non-deleting destructor for a managed overlay slot: reinstall g_overlay_slot_vtable,
 * then restore the previous overlay through the shared load method (or clear this
 * slot's ownership of the load-state entry if there is none).  NOTE (same execution):
 * the restore-or-clear prefix is byte-for-byte identical to overlay_slot_delete and
 * campaign_mission_overlay_slot_destroy; only the trailing free/vtable differs. */
void *overlay_slot_00(void *slot) {
    void overlay_slot_load(void *);
    extern M2C_UNK g_overlay_slot_vtable;
    void **stateEntry;

    M2C_FIELD(slot, M2C_UNK **, OVERLAY_SLOT_VTABLE) = &g_overlay_slot_vtable;
    if (M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS) != 0) {
        overlay_slot_load((void *)M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS));
    } else {
        stateEntry = M2C_FIELD(slot, void ***, OVERLAY_SLOT_STATE);
        if (*stateEntry == slot) {
            *stateEntry = 0;
        }
    }
    return slot;
}
/* Deleting destructor for a managed overlay slot: reinstall g_overlay_slot_vtable,
 * restore the previous overlay (or clear this slot's ownership of the shared
 * load-state entry), then free the slot object.  NOTE (same execution): the
 * restore-or-clear prefix is byte-for-byte the same as overlay_slot_00 and
 * campaign_mission_overlay_slot_destroy; only this variant ends with effect_free(slot). */
void *overlay_slot_delete(void *slot) {
    void overlay_slot_load(void *);
    extern M2C_UNK g_overlay_slot_vtable;
    void **stateEntry;

    M2C_FIELD(slot, M2C_UNK **, OVERLAY_SLOT_VTABLE) = &g_overlay_slot_vtable;
    if (M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS) != 0) {
        overlay_slot_load((void *)M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS));
    } else {
        stateEntry = M2C_FIELD(slot, void ***, OVERLAY_SLOT_STATE);
        if (*stateEntry == slot)
            *stateEntry = 0;
    }
    effect_free((s32)slot);
    return slot;
}

#pragma thumb on
/* Non-deleting destructor for a campaign-mission managed overlay slot: reinstall
 * g_overlay_slot_vtable, then restore the previous overlay through the shared load
 * method (or clear this slot's ownership of the load-state entry if there is none).
 * NOTE (same execution): the restore-or-clear prefix is byte-for-byte identical to
 * overlay_slot_00 and to the head of overlay_slot_delete; only the wrapper slot
 * destructors that call this body differ. */
M2C_UNK campaign_mission_overlay_slot_destroy(void *slot) {
    void overlay_slot_load(void *);
    extern M2C_UNK g_overlay_slot_vtable;
    void **stateEntry;

    M2C_FIELD(slot, M2C_UNK **, OVERLAY_SLOT_VTABLE) = &g_overlay_slot_vtable;
    if (M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS) != 0) {
        overlay_slot_load((void *)M2C_FIELD(slot, s32 *, OVERLAY_SLOT_PREVIOUS));
    } else {
        stateEntry = M2C_FIELD(slot, void ***, OVERLAY_SLOT_STATE);
        if (*stateEntry == slot) {
            *stateEntry = 0;
        }
    }
    return (M2C_UNK)slot;
}

#pragma thumb on
/* Ensures the archive overlay named by this slot is current: unload the entry's
 * previous overlay if it differs, stage the new one through the FS loader and mark
 * it loaded, then record the slot as the entry's owner.  NOTE (same execution): the
 * stage/finalize chain is shared with the other overlay loaders, and the slot
 * destructors call this same method to restore the previous overlay. */
void overlay_slot_load(void *slot) {
    M2C_UNK archive_request_init_idle(void *);
    M2C_UNK archive_read_finish(void *);
    M2C_UNK archive_wait_request(void *);
    M2C_UNK overlay_set_load_mode(M2C_UNK);
    M2C_UNK fs_overlay_info_load(void *, M2C_UNK, s32);
    M2C_UNK fs_overlay_load_data(void *, void *);
    M2C_UNK fs_overlay_finalize_load(void *);
    M2C_UNK fs_overlay_unload(M2C_UNK);
    u8 request[72];
    u8 overlayInfo[44];
    void *loadState;

    loadState = M2C_FIELD(slot, void **, OVERLAY_SLOT_STATE);
    if ((M2C_FIELD(loadState, u8 *, OVERLAY_LOAD_STATE_LOADED) != 0) &&
        (M2C_FIELD(loadState, s32 *, OVERLAY_LOAD_STATE_INDEX) != M2C_FIELD(slot, s32 *, OVERLAY_SLOT_INDEX))) {
        fs_overlay_unload(0);
        M2C_FIELD(M2C_FIELD(slot, void **, OVERLAY_SLOT_STATE), u8 *, OVERLAY_LOAD_STATE_LOADED) = 0;
    }
    if (M2C_FIELD(M2C_FIELD(slot, void **, OVERLAY_SLOT_STATE), u8 *, OVERLAY_LOAD_STATE_LOADED) == 0) {
        overlay_set_load_mode(3);
        fs_overlay_info_load(overlayInfo, 0, M2C_FIELD(slot, s32 *, OVERLAY_SLOT_INDEX));
        archive_request_init_idle(request);
        fs_overlay_load_data(overlayInfo, request);
        archive_wait_request(request);
        archive_read_finish(request);
        M2C_FIELD(M2C_FIELD(slot, void **, OVERLAY_SLOT_STATE), s32 *, OVERLAY_LOAD_STATE_INDEX) = M2C_FIELD(slot, s32 *, OVERLAY_SLOT_INDEX);
        M2C_FIELD(M2C_FIELD(slot, void **, OVERLAY_SLOT_STATE), u8 *, OVERLAY_LOAD_STATE_LOADED) = 1;
        fs_overlay_finalize_load(overlayInfo);
    }
    M2C_FIELD(M2C_FIELD(slot, void **, OVERLAY_SLOT_STATE), void **, OVERLAY_LOAD_STATE_OWNER) = slot;
}

#pragma thumb on
/* Return a pointer to the 12-byte per-index load-state entry (owner slot at +0,
 * u8 loaded flag at +4, staged overlay index at +8) at `index` in the shared
 * g_overlay_load_states array.  NOTE (same execution): get_overlay_item indexes
 * the skirmish overlay-item array by its entry size in exactly the same way, and
 * overlay_load_state_clear_first_entry addresses this same load-state array. */
s32 *get_overlay_load_state(s32 index) {
    extern M2C_UNK g_overlay_load_states;
    return (s32 *)((u8 *)&g_overlay_load_states + OVERLAY_LOAD_STATE_SIZE * index);
}

#pragma thumb off
/* Set a text object to the firmware owner's nickname: read the 84-byte runtime
 * user-settings block and convert its UTF-16 name at +4 into the text's UTF-8 data.
 * NOTE (same execution): game_language_from_firmware reads this same settings block
 * through the same firmware_user_settings_read call; only the use of the block
 * differs. */
void text_set_from_firmware_nickname(void *text) {
    void firmware_user_settings_read(void *);
    void text_set_utf16(void *, void *);
    u8 settings[FW_SETTINGS_BLOCK_BYTES];

    firmware_user_settings_read(settings);
    text_set_utf16(text, &settings[FW_SETTINGS_NICKNAME]);
}
/* Translates the 3-bit firmware language code from the saved user settings into
 * this game's language index (firmware English selects UK English), falling back
 * to LANGUAGE_NONE for unknown codes.  No execution-identical twin is known;
 * only the firmware-settings read is shared with other settings readers. */
s32 game_language_from_firmware(void) {
    void firmware_user_settings_read(void *);
    u8 settings[84];

    firmware_user_settings_read(settings);
    switch (settings[0]) {
    case FW_LANG_ENGLISH:
        return LANGUAGE_UK_ENGLISH;
    case FW_LANG_FRENCH:
        return LANGUAGE_FRENCH;
    case FW_LANG_GERMAN:
        return LANGUAGE_GERMAN;
    case FW_LANG_ITALIAN:
        return LANGUAGE_ITALIAN;
    case FW_LANG_SPANISH:
        return LANGUAGE_SPANISH;
    default:
        return LANGUAGE_NONE;
    }
}

#pragma thumb on
/* Boots the error-text subsystem: allocates the 48-byte menu/display effect from
 * g_error_text_arena, initialises it, caches it at g_error_text_state+8, and
 * registers the kind-7 menu entry whose callback shows the error text.
 * NOTE (same execution): no byte-identical twin; the alloc/init/register chain
 * is shared with other boot-time menu setups but with different kinds, sizes
 * and callbacks. */
void error_text_init(void) {
    s32 GetTextBuffer(void);
    s32 create_menu_entry(s32, s32, void *, s32, void *, s32);
    void *effect_alloc(s32, void *, s32);
    void *error_text_state_init(void *);
    void error_text_menu_event_handler(void *, void *);
    extern M2C_UNK g_error_text_arena;
    extern M2C_UNK g_error_text_state;
    void *obj;

    obj = effect_alloc(ERROR_TEXT_STATE_SIZE, &g_error_text_arena, 44);
    if (obj != NULL) {
        obj = error_text_state_init(obj);
    }
    M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU) = obj;
    M2C_FIELD(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU), s32 *, ERROR_TEXT_STATE_MENU_HANDLE) = create_menu_entry(GetTextBuffer(), ERROR_TEXT_MENU_KIND, error_text_menu_event_handler, 0, &g_error_text_arena, ERROR_TEXT_MENU_REG);
    M2C_FIELD(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU), u8 *, ERROR_TEXT_STATE_SHOWING) = 0;
}

void *error_text_state_init(void *obj) {
    s32 card_firmware_validate();
    extern M2C_UNK g_power_manager_vtable;
    extern M2C_UNK g_error_text_state;
    extern M2C_UNK error_text_play;
    extern M2C_UNK error_text_stop;
    extern M2C_UNK error_text_fatal_halt;
    s8 firmware_ok;
    extern M2C_UNK sound_link_append_front(void *);
    extern M2C_UNK sound_link_push_back(void *);

    /* Initialise the caller-allocated error-text menu/display object: install its
     * power-manager slot vtable, the two intrusive sound-link callbacks (each with
     * the object itself as its argument), the vblank callback that drives the
     * display/shutdown phase, and the firmware-validation flag; also clear the
     * cached graphics block.  NOTE (same execution): the two-node installation is
     * shared with hud_graphic_slot_init (front play / back stop), and the overall
     * vtable-plus-callbacks setup matches user_skirmish_setup_top_screen_init. */
    M2C_FIELD(obj, M2C_UNK **, ERROR_TEXT_STATE_VTABLE) = &g_power_manager_vtable;
    M2C_FIELD(obj, s32 *, ERROR_TEXT_STATE_PHASE) = 0;
    M2C_FIELD(obj, s8 *, ERROR_TEXT_STATE_ENABLED) = 1;
    M2C_FIELD(obj, M2C_UNK **, ERROR_TEXT_STATE_PLAY_CB) = &error_text_play;
    M2C_FIELD(obj, void **, ERROR_TEXT_STATE_PLAY_ARG) = obj;
    M2C_FIELD(obj, M2C_UNK **, ERROR_TEXT_STATE_STOP_CB) = &error_text_stop;
    M2C_FIELD(obj, void **, ERROR_TEXT_STATE_STOP_ARG) = obj;
    sound_link_append_front(obj + ERROR_TEXT_STATE_PLAY_CB);
    sound_link_push_back(obj + ERROR_TEXT_STATE_STOP_CB);
    vblank_callback_set((s32 *)&error_text_fatal_halt);
    firmware_ok = card_firmware_validate() != 0;
    M2C_FIELD(obj, s8 *, ERROR_TEXT_STATE_FIRMWARE) = firmware_ok;
    M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK) = 0;
    return obj;
}

#pragma thumb on

/* Non-deleting destructor (vtable slot 0) of the error-text power-manager object:
 * reinstall g_power_manager_vtable, release the cached graphics block held at
 * g_error_text_state+ERROR_TEXT_GFX_BLOCK if one is present, clear that slot and
 * return the object.  NOTE (same execution): the reinstall/free-block/clear prefix
 * is byte-for-byte the same as power_manager_delete; only the trailing
 * effect_free(self) there differs. */
M2C_UNK **power_manager_slot_00(M2C_UNK **self) {
    extern M2C_UNK g_power_manager_vtable;
    extern M2C_UNK g_error_text_state;

    *self = &g_power_manager_vtable;
    if (M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK) != 0) {
        effect_free();
    }
    M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK) = 0;
    return self;
}

/* Deleting destructor for the error-text power-manager object: reinstall
 * g_power_manager_vtable, free the cached graphics block at
 * g_error_text_state+ERROR_TEXT_GFX_BLOCK if one is present, clear that slot, then
 * free the object itself. NOTE (same execution): the free-block-and-clear prefix is
 * byte-for-byte the same as power_manager_slot_00; only the trailing effect_free(self)
 * differs. */
M2C_UNK **power_manager_delete(M2C_UNK **self) {
    extern M2C_UNK g_power_manager_vtable;
    extern M2C_UNK g_error_text_state;
    *self = &g_power_manager_vtable;
    if (M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK) != 0) {
        effect_free();
    }
    M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK) = 0;
    effect_free(self);
    return self;
}

#pragma thumb on
void error_text_poll_power_phase(void *powerState) {
    s32 state_phase_is_active(void *);
    void apply_power_phase(void *);
    void msg_ui_refresh(void);
    extern M2C_UNK g_error_text_state;

    /* Once a frame: arm and show the error text when firmware status bit 15 is set and
     * the power state is enabled, then apply the power state's phase if the error-text
     * effect has entered one. NOTE (same execution): the firmware bit-15 test is shared
     * with the graphics-reset and input paths, and the phase dispatch with the other
     * power-manager slots; no byte-identical whole-function twin exists. */
    if (((s32)(*(volatile u16 *)SYS_STATUS_HALFWORD_ADDR & SYS_STATUS_FLAG_15) >> 15) &&
        M2C_FIELD(powerState, u8 *, POWER_STATE_ENABLED) &&
        !M2C_FIELD(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU), u8 *, ERROR_TEXT_STATE_DISPLAY_ACTIVE)) {
        M2C_FIELD(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU), u8 *, ERROR_TEXT_STATE_DISPLAY_ACTIVE) = 1;
        msg_ui_refresh();
    }
    if (state_phase_is_active(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU)))
        apply_power_phase(powerState);
}
void error_text_menu_event_handler(void *owner, void *eventInfo) {
    s32 GetTextBuffer(void);
    s32 wi_fi_error_event_create(s32);
    s32 AddText(s32, s32);
    extern M2C_UNK g_error_text_state;
    s32 textBuffer;
    void error_text_power_transition(void *);

    /* Menu callback for the error-text subsystem: on a kind-7 event while the error
     * text is showing, append a freshly created wi-fi error text effect to the global
     * text buffer and drive the shared power transition that finishes displaying it.
     * NOTE (same execution): the GetTextBuffer/AddText tail and showing-flag test are
     * shared with the other UI text handlers, and the guarded callback shape matches
     * grid_overlay_destroy_on_phase and the power-manager slots. */
    if (M2C_FIELD(eventInfo, s32 *, MENU_EVT_KIND_OFFSET) == ERROR_TEXT_MENU_KIND) {
        if (M2C_FIELD(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU), u8 *, ERROR_TEXT_STATE_SHOWING) != 0) {
            textBuffer = GetTextBuffer();
            AddText(textBuffer, wi_fi_error_event_create(0));
            error_text_power_transition(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU));
        }
    }
}

/* Tail-call wrapper for the error-text menu: request the shared graphics-engine
 * power cycle with flags 12 once a timed error message has been displayed.  The
 * menu object handed in by the caller is unused.  NOTE (same execution): no
 * byte-identical twin exists (find_similar found none); the other 16-byte
 * tail-call wrappers, e.g. menu_node_clear_pending_and_activate, call different functions. */
void error_text_power_transition(void *menuEffect) {
    M2C_UNK gfx_engine_power_cycle(M2C_UNK, M2C_UNK, M2C_UNK);

    /* Error-text power transition: ignore the menu-effect pointer handed in by the
     * event handler and tail-call the shared engine-A power cycle with flags 12 and
     * zero status/post values, refreshing the display after a wi-fi error text is
     * appended. NOTE (same execution): the tail-call wrapper shape is shared with
     * other one-line callbacks, but no function runs this cycle with these flags. */
    gfx_engine_power_cycle(12, 0, 0);
}

#pragma thumb reset

#pragma thumb on
void error_text_play(void) {
    void input_refresh_on_screen_activation(void);

    /* Play callback of the error-text power-manager object: just refresh the global
     * input state for the newly activated screen; its stop counterpart clears the
     * error-text display flag and refreshes the held-key mask.
     * NOTE (same execution): this is a bare tail-call veneer to
     * input_refresh_on_screen_activation and has no byte-identical twin. */
    input_refresh_on_screen_activation();
}

void error_text_stop(void) {
    void input_mark_active_keys_held(void);
    extern M2C_UNK g_error_text_state;

    /* Stop callback of the error-text power-manager object: disarm the error-text
     * display by clearing the armed flag on the +8 menu effect, then refresh the
     * held-key mask. Its counterpart error_text_play (via input_refresh_on_screen_activation) performs
     * the complementary play setup. No byte-identical twin. */
    M2C_FIELD(M2C_FIELD(&g_error_text_state, void **, ERROR_TEXT_GFX_MENU), s8 *, ERROR_TEXT_STATE_DISPLAY_ACTIVE) = 0;
    input_mark_active_keys_held();
}

void error_text_fatal_halt(void) {
    void power_manager_init_gfx(void);
    void fs_sleep_ms(s32);
    extern M2C_UNK g_error_text_state;
    s32 sleep_ms = 1;

    /* Fatal-error vblank callback: enter error-text phase 2 by setting the menu
     * effect's power phase to the gfx-init value, redraw the warning screen through
     * power_manager_init_gfx, then halt the console by sleeping 1 ms forever.
     * NOTE (same execution): no byte-identical twin; apply_power_phase dispatches the
     * same phase-2 gfx init but returns instead of hanging. */
    M2C_FIELD(M2C_FIELD(&g_error_text_state, M2C_UNK **, ERROR_TEXT_GFX_MENU), s32 *, ERROR_TEXT_STATE_PHASE) = ERROR_TEXT_STATE_PHASE_GFX_INIT;
    power_manager_init_gfx();
    while (1) {
        fs_sleep_ms(sleep_ms);
    }
}

/* No-op VBlank callback installed while the power manager resets the card FS and
 * halts, and again during the phase-2 gfx setup, so no work runs across the transition.
 * NOTE (same execution): the same immediate-return stub is shared by
 * power_manager_reset_and_halt (phase 1) and power_manager_init_gfx (phase 2). */
s32 power_manager_noop_cb(void) {
    return 0;
}

#pragma thumb on
void power_manager_reset_and_halt(void) {
    M2C_UNK power_manager_noop_cb();
    M2C_UNK vblank_callback_set(void *);
    M2C_UNK card_fs_reset_and_halt(void);

    /* Power-manager phase 1: install the no-op VBlank callback, then reset the
     * card FS and halt the console. NOTE (same execution): power_manager_init_gfx
     * installs the same power_manager_noop_cb through vblank_callback_set before
     * its phase-2 display setup. */
    vblank_callback_set((void *)power_manager_noop_cb);
    card_fs_reset_and_halt();
}

#pragma optimization_level 2
/*
 * Power-manager phase-2 display setup: resets the four geometry FIFO channels,
 * installs a no-op VBlank callback, fades both screens to black, programs the
 * display-control registers, uploads the loaded graphics asset and the 32-byte
 * ramp LUT to VRAM, then ten times generates a 4x16 u16 gradient in a 2-KiB
 * buffer and flushes/DMA-copies it to VRAM before restoring main brightness.
 * NOTE (same execution): find_similar found no sibling for the whole setup;
 * only the no-op callback stub is shared with power-manager phase 1.
 */
void power_manager_init_gfx(void) {
    M2C_UNK gfx_set_brightness(void *, s32);
    M2C_UNK gfx_set_boot_bg_mode(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK gfx_upload_direct_main_bg_palette_base(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK gfx_upload_direct_main_bg1_map(M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK gfx_upload_direct_main_bg1_tiles(s32, M2C_UNK, s32);
    M2C_UNK clean_invalidate_dcache_range(M2C_UNK *, M2C_UNK);
    M2C_UNK gx_dma_channel_reset(M2C_UNK);
    M2C_UNK func_0211057c(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK vblank_callback_set(void *);
    M2C_UNK gfx_engine_reset_and_halt();
    extern M2C_UNK g_power_manager_gfx_lut;
    extern M2C_UNK g_error_text_state;
    extern M2C_UNK g_power_manager_tile_buffer;

    s32 batch, tile_row, tile_col, block;
    u16 *dst;
    u16 value;
    gx_dma_channel_reset(0);
    gx_dma_channel_reset(1);
    gx_dma_channel_reset(2);
    gx_dma_channel_reset(3);
    vblank_callback_set((void *)power_manager_noop_cb);
    gfx_set_brightness((void *)GFX_BRIGHTNESS_MAIN, -16);
    *(volatile u32 *)GFX_DEFAULTS_SUB &= GFX_SUB_CONTROL_CLEAR;
    gfx_set_brightness((void *)GFX_BRIGHTNESS_SUB, -16);
    gfx_set_boot_bg_mode(1, 0, 0);
    *(volatile u16 *)GFX_DISP_MODE_FIELD_REG = GFX_DISP_MODE_FIELD_SET | (*(volatile u16 *)GFX_DISP_MODE_FIELD_REG & GFX_DISP_MODE_FIELD_KEEP);
    *(volatile u16 *)GFX_DISP_MODE_FIELD_REG &= ~GFX_DISP_MODE_CLEAR_A;
    *(volatile u16 *)GFX_DISP_MODE_FIELD_REG &= ~GFX_DISP_MODE_CLEAR_B;
    *(volatile u32 *)67108864 = GFX_DISP_CR_SET | (GFX_SUB_CONTROL_CLEAR & *(volatile u32 *)67108864);
    gfx_upload_direct_main_bg1_tiles(M2C_FIELD(*(void **)&g_error_text_state, s32 *, 20), 0, M2C_FIELD(*(void **)&g_error_text_state, s32 *, 16));
    clean_invalidate_dcache_range(&g_power_manager_gfx_lut, PM_GFX_LUT_SIZE);
    gfx_upload_direct_main_bg_palette_base(&g_power_manager_gfx_lut, 0, PM_GFX_LUT_SIZE);
    batch = 0;
    do {
        func_0211057c(0, &g_power_manager_tile_buffer, PM_TILE_BUFFER_SIZE);
        block = 0;
        value = 0;
        tile_row = PM_TILE_FIRST_ROW;
        do {
            dst = (u16 *)((u8 *)&g_power_manager_tile_buffer + (((block << 5) + PM_TILE_BASE_OFFSET) * 2));
            block++;
            tile_col = PM_TILE_FIRST_COL;
            do {
                *dst++ = value++;
                tile_col++;
            } while (tile_col < PM_TILE_LAST_COL);
            tile_row++;
        } while (tile_row < PM_TILE_LAST_ROW);
        clean_invalidate_dcache_range(&g_power_manager_tile_buffer, PM_TILE_BUFFER_SIZE);
        gfx_upload_direct_main_bg1_map(&g_power_manager_tile_buffer, 0, PM_TILE_BUFFER_SIZE);
        batch++;
    } while (batch < PM_TILE_BATCHES);
    gfx_set_brightness((void *)GFX_BRIGHTNESS_MAIN, 0);
    gfx_engine_reset_and_halt();
}
#pragma optimization_level reset
s32 state_phase_is_active(void *state) {
    /* Returns 1 when STATE's power/error-text phase word (+40) is nonzero, 0
     * otherwise, telling the per-frame poll whether the state has entered a
     * display/shutdown phase. NOTE (same execution): world_view_group_has_markers and
     * fx_greater use the same compare-then-return-1/0 skeleton but test a
     * different field or comparison, so no byte-identical whole twin exists. */
    if (M2C_FIELD(state, s32 *, POWER_STATE_PHASE) != 0) {
        return 1;
    }
    return 0;
}

void apply_power_phase(void *powerState) {
    void power_manager_reset_and_halt();
    void power_manager_init_gfx();
    s32 phase;

    /* Dispatch the error-text power state's phase: 1 installs a no-op VBlank
     * callback and resets/halts card FS, 2 reinitialises the power-manager
     * graphics; other phases do nothing. NOTE (same execution):
     * error_text_fatal_halt runs the same phase-2 gfx init and then sleeps
     * forever, so no byte-identical whole-function twin is known. */
    phase = M2C_FIELD(powerState, s32 *, POWER_STATE_PHASE);
    switch (phase) {
    case 1:
        ((void (*)(void *))power_manager_reset_and_halt)(powerState);
        return;
    case 2:
        ((void (*)(void *))power_manager_init_gfx)(powerState);
        return;
    }
}

#pragma thumb on
/* Language-change wrapper: tail-calls the error-text graphics loader while the
 * incoming r0 (the selected language index) is still live, so the loader reads
 * and installs that language's ErrorText*.NCGR character graphics. The empty
 * parameter list is what makes the compiler forward the incoming r0 unchanged.
 * NOTE (same execution): no byte-identical whole-function twin; the loader it
 * forwards to is shared with the boot path's direct call. */
void error_text_gfx_load_thunk(void) {
    M2C_UNK error_text_gfx_load();
    error_text_gfx_load();
}

/*
 * Loads the language-specific ErrorText*.NCGR character graphics: starts an
 * archive request, allocates the file's size from g_error_text_arena, reads it
 * in, relocates its RAHC ("CHAR") section and flushes that section's data from
 * the data cache, then caches the section and its backing block in
 * g_error_text_state (+0/+4), freeing any previously loaded block first.
 * Failed reads free the new block instead.
 * NOTE (same execution): find_similar found no byte-identical twin of this
 * loader; only the generic archive read/notify helpers are shared with other
 * loaders.
 */
M2C_UNK error_text_gfx_load(s32 language) {
    M2C_UNK effect_arena_alloc(s32, M2C_UNK *, M2C_UNK);
    M2C_UNK effect_free(s32);
    M2C_UNK nftr_install_char_section(s32, void **);
    M2C_UNK archive_request_init_idle(void *);
    M2C_UNK archive_read_file_by_path(void *, M2C_UNK);
    M2C_UNK archive_read_finish(void *);
    M2C_UNK archive_read_sync(void *, s32, s32);
    extern M2C_UNK clean_invalidate_dcache_range(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_error_text_gfx_paths;
    extern M2C_UNK g_error_text_arena;
    extern M2C_UNK g_error_text_state;
    u8 request[72];
    void *section;
    void **state;
    s32 bytes_read;
    s32 file_size;
    s32 block;
    s32 loaded;

    archive_request_init_idle(request);
    loaded = 0;
    section = NULL;
    if (archive_read_file_by_path(request, M2C_FIELD(&g_error_text_gfx_paths, M2C_UNK *, language * 4)) != 0) {
        file_size = M2C_FIELD(request, s32 *, ARCHIVE_REQ_DATA_END) - M2C_FIELD(request, s32 *, ARCHIVE_REQ_DATA_BEGIN);
        block = effect_arena_alloc(file_size, &g_error_text_arena, 321);
        bytes_read = archive_read_sync(request, block, file_size);
        if (bytes_read == file_size && nftr_install_char_section(block, &section) != 0) {
            clean_invalidate_dcache_range(M2C_FIELD(section, M2C_UNK *, ERROR_TEXT_SECTION_DATA), M2C_FIELD(section, M2C_UNK *, ERROR_TEXT_SECTION_SIZE));
            loaded = 1;
        }
        archive_read_finish(request);
        if (loaded != 0) {
            if (M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK) != 0) {
                effect_free(M2C_FIELD(&g_error_text_state, s32 *, ERROR_TEXT_GFX_BLOCK));
            }
            state = (void **)&g_error_text_state;
            state[1] = (void *)block;
            state[0] = section;
            return (M2C_UNK)state;
        } else if (block != 0) {
            return effect_free(block);
        }
    }
}

#pragma thumb off
/* Classifies sprite dimensions (width/height in 8-pixel units) into a size class 0-3
 * by scanning the format-0 threshold table; class 3 is the fallback when no entry fits.
 * NOTE (same execution): byte-identical to sprite_size_class_for_fmt_1_2 and the
 * format-3 helper; only the threshold/result tables differ. */
u16 sprite_size_class_for_fmt_0(u16 width, u16 height) {
    s32 classIdx;
    u16 *threshold;
    extern u16 sprite_size_thresholds_fmt_0[];
    extern u16 sprite_size_classes_fmt_0[];

    classIdx = 0;
    threshold = sprite_size_thresholds_fmt_0;
    for (; classIdx < 4; classIdx++) {
        if (width <= threshold[0] && height <= threshold[1]) {
            return *(u16 *)((u8 *)sprite_size_classes_fmt_0 + classIdx * 6);
        }
        threshold = (u16 *)((u8 *)threshold + 6);
    }
    return 3;
}

/* Classify sprite dimensions (width/height in 8-pixel units) into a size class 0-3 using the
 * format-1/2 thresholds; class 3 is the fallback for sprites larger than every threshold.
 * NOTE (same execution): byte-identical to func_0204d554 (format 0) and sprite_size_class_for_fmt_3
 * (format 3) apart from the threshold/result tables selected for the graphics format. */
u16 sprite_size_class_for_fmt_1_2(u16 width, u16 height) {
    s32 classIdx;
    u16 *threshold;
    extern u16 sprite_size_thresholds_fmt_1_2[];
    extern u16 sprite_size_classes_fmt_1_2[];

    classIdx = 0;
    threshold = sprite_size_thresholds_fmt_1_2;
    for (; classIdx < 4; classIdx++) {
        if (width <= threshold[0] && height <= threshold[1]) {
            return *(u16 *)((u8 *)sprite_size_classes_fmt_1_2 + classIdx * 6);
        }
        threshold = (u16 *)((u8 *)threshold + 6);
    }
    return 3;
}

/* Classify sprite dimensions (width/height in 8-pixel units) into a size class 0-3 using the
 * format-3 thresholds; class 3 is the fallback for sprites larger than every threshold.
 * NOTE (same execution): byte-identical to sprite_size_class_for_fmt_0 and
 * sprite_size_class_for_fmt_1_2 (format 0 / 1-2) apart from the threshold/result tables. */
u16 sprite_size_class_for_fmt_3(u16 width, u16 height) {
    s32 classIdx;
    u16 *threshold;
    extern u16 sprite_size_thresholds_fmt_3[];
    extern u16 sprite_size_classes_fmt_3[];

    classIdx = 0;
    threshold = sprite_size_thresholds_fmt_3;
    for (; classIdx < 4; classIdx++) {
        if (width <= threshold[0] && height <= threshold[1]) {
            return *(u16 *)((u8 *)sprite_size_classes_fmt_3 + classIdx * 6);
        }
        threshold = (u16 *)((u8 *)threshold + 6);
    }
    return 3;
}

s32 sprite_mgr_slot_in_first_bank(s32 slot) {
    /* Return 1 for slots in the first sprite-manager bank (0..SPRITE_MGR_SLOTS_PER_BANK-1), else 0.
     * SAME EXECUTION: no byte-identical twin; sprite_mgr_set_tile_base, sprite_mgr_set_screen_base,
     * sprite_mgr_set_tile_raw, sprite_mgr_set_screen_raw and the clear-slot helpers use this test
     * for their first/upper-bank dispatch, and fx_less shares the compare-and-return-0-or-1 shape. */
    if (slot < SPRITE_MGR_SLOTS_PER_BANK) {
        return 1;
    }
    return 0;
}

/* Convert a sprite manager's screen-base block index to its byte offset in VRAM
 * (one block = 2 KiB).
 * NOTE (same execution): none byte-identical; sprite_mgr_tile_base_bytes shares the
 * single-shift shape but scales tile bases by 16 KiB (<<14). */
s32 sprite_mgr_screen_base_bytes(s32 block) {
    return block << 11;
}

/* Convert a sprite tile-block index into its byte offset in the tile VRAM region
 * (each 16 KiB block is addressed by its block number).
 * NOTE (same execution): sprite_mgr_screen_base_bytes performs the identical
 * block-to-byte conversion for the screen banks with a <<11 (2 KiB) scale. */
s32 sprite_mgr_tile_base_bytes(s32 tileBlock) {
    return tileBlock << 14;
}

/* Mark every slot of all four sprite-manager banks unused by writing the -1 sentinel
 * to both its VRAM-base and raw words. NOTE (same execution): no byte-identical twin;
 * fs_msg_queue_init clears a smaller fixed-point record but shares only the fill shape. */
void sprite_mgr_slots_reset(s32 slots[SPRITE_MGR_SLOTS_PER_BANK][SPRITE_MGR_SLOTS_PER_BANK][2]) {
    s32 slot = 0;
    do {
        slots[0][slot][0] = SPRITE_MGR_SLOT_UNSET;
        slots[0][slot][1] = SPRITE_MGR_SLOT_UNSET;
        slots[1][slot][0] = SPRITE_MGR_SLOT_UNSET;
        slots[1][slot][1] = SPRITE_MGR_SLOT_UNSET;
        slots[2][slot][0] = SPRITE_MGR_SLOT_UNSET;
        slots[2][slot][1] = SPRITE_MGR_SLOT_UNSET;
        slots[3][slot][0] = SPRITE_MGR_SLOT_UNSET;
        slots[3][slot][1] = SPRITE_MGR_SLOT_UNSET;
        slot++;
    } while (slot < SPRITE_MGR_SLOTS_PER_BANK);
}

void sprite_mgr_set_tile_base(void *mgr, s32 slot, s32 tileBlock) {
    s32 sprite_mgr_slot_in_first_bank(s32);
    s32 sprite_mgr_tile_base_bytes(s32);
    s32 tileBaseBytes;
    u8 index;

    /* Store the caller's tile-base block, scaled to a 16 KiB byte offset, in slot +0
     * of the shared sprite manager: bank 0 for slots 0..3, bank 2 for slots 4..7.
     * NOTE (same execution): sprite_mgr_set_screen_base has the identical first/second-bank
     * dispatch for banks 1/3, using a <<11 screen-base scale instead of <<14. */
    if (sprite_mgr_slot_in_first_bank(slot) != 0) {
        tileBaseBytes = sprite_mgr_tile_base_bytes(tileBlock);
        index = slot;
        *(s32 *)((u8 *)mgr + ((u32)index << 3) + SPRITE_MGR_BANK0_BASE_OFF) = tileBaseBytes;
    } else {
        tileBaseBytes = sprite_mgr_tile_base_bytes(tileBlock);
        index = slot;
        *(s32 *)((u8 *)mgr + (((u32)index - SPRITE_MGR_SLOTS_PER_BANK) << 3) + SPRITE_MGR_BANK2_BASE_OFF) = tileBaseBytes;
    }
}

void sprite_mgr_set_screen_base(void *mgr, s32 slot, s32 block) {
    s32 sprite_mgr_slot_in_first_bank(s32);
    s32 sprite_mgr_screen_base_bytes(s32);
    s32 baseBytes;
    u8 index;

    /* Store the caller's screen-base block index, scaled to a 2 KiB byte offset, in
     * slot +0 of the shared sprite manager: bank 1 for slots 0..3, bank 3 for 4..7.
     * NOTE (same execution): sprite_mgr_set_tile_base has the identical first/second-bank
     * dispatch for banks 0/2, using a <<14 tile-base scale instead of <<11. */
    if (sprite_mgr_slot_in_first_bank(slot) != 0) {
        baseBytes = sprite_mgr_screen_base_bytes(block);
        index = slot;
        *(s32 *)((u8 *)mgr + ((u32)index << 3) + SPRITE_MGR_BANK1_BASE_OFF) = baseBytes;
    } else {
        baseBytes = sprite_mgr_screen_base_bytes(block);
        index = slot;
        *(s32 *)((u8 *)mgr + (((u32)index - SPRITE_MGR_SLOTS_PER_BANK) << 3) + SPRITE_MGR_BANK3_BASE_OFF) = baseBytes;
    }
}

/* Store the caller's raw tile value in slot +4 of the shared sprite manager: bank 0
 * for slots 0..3, bank 2 for slots 4..7 (index masked to a byte, minus
 * SPRITE_MGR_SLOTS_PER_BANK for the upper bank).
 * NOTE (same execution): func_0204d774 writes the same first/second-bank dispatch
 * to the screen banks' +36/+100 raw fields; only the field offsets differ. */
void sprite_mgr_set_tile_raw(s32 mgr, s32 slot, s32 raw) {
    s32 sprite_mgr_slot_in_first_bank(s32);
    s32 inFirstBank = sprite_mgr_slot_in_first_bank(slot);
    u8 index = slot;
    if (inFirstBank)
        M2C_FIELD(mgr + index * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_SLOT_RAW_OFF) = raw;
    else
        M2C_FIELD(mgr + (index - SPRITE_MGR_SLOTS_PER_BANK) * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_BANK2_RAW_OFF) = raw;
}

void sprite_mgr_set_screen_raw(s32 mgr, s32 slot, s32 value) {
    s32 sprite_mgr_slot_in_first_bank(s32);
    s32 inFirstBank = sprite_mgr_slot_in_first_bank(slot);
    u8 index = slot;

    /* Write `value` into the raw +4 word of sprite-manager slot `slot`: bank 1 for
     * slots 0..3, bank 3 for slots 4..7 (after subtracting SPRITE_MGR_SLOTS_PER_BANK).
     * NOTE (same execution): sprite_mgr_set_tile_raw has the identical byte-masked
     * first/upper-bank dispatch for the tile banks (0/2); sprite_mgr_clear_slot_raw
     * clears this same screen-bank raw word to -1. */
    if (inFirstBank)
        M2C_FIELD(mgr + index * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_BANK1_RAW_OFF) = value;
    else
        M2C_FIELD(mgr + (index - SPRITE_MGR_SLOTS_PER_BANK) * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_BANK3_RAW_OFF) = value;
}

void sprite_mgr_clear_slot_tile_raw(s32 mgr, s32 slot) {
    s32 sprite_mgr_slot_in_first_bank(s32);
    s32 inFirstBank = sprite_mgr_slot_in_first_bank(slot);
    u8 index = slot;

    /* Clears a screen slot's raw field in the tile banks (0/2) of the shared sprite
     * manager to -1, dropping its previous graphics allocation. Slots 4..7 address bank 2
     * after subtracting SPRITE_MGR_SLOTS_PER_BANK. NOTE (same execution): func_0204d7f0
     * clears the matching raw field in the screen banks (1/3); screen_slot_init and
     * screen_slot_destroy always call both helpers together. */
    if (inFirstBank)
        M2C_FIELD(mgr + index * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_SLOT_RAW_OFF) = -1;
    else
        M2C_FIELD(mgr + (index - SPRITE_MGR_SLOTS_PER_BANK) * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_BANK2_RAW_OFF) = -1;
}

/* Clears (writes -1 to) a sprite-manager slot's raw +4 field when a screen slot
 * is released: bank 0 for slots 0..3, bank 3 for slots 4..7.
 * NOTE (same execution): sprite_mgr_clear_slot_tile_raw writes the same -1 store
 * sequence for the tile banks (0/2); the setters sprite_mgr_set_tile_base and
 * sprite_mgr_set_screen_base share the first/upper-bank dispatch. */
void sprite_mgr_clear_slot_raw(s32 mgr, s32 slot) {
    s32 sprite_mgr_slot_in_first_bank(s32);
    s32 inFirstBank = sprite_mgr_slot_in_first_bank(slot);
    u8 slotIndex;
    if (inFirstBank) {
        slotIndex = slot;
        M2C_FIELD(mgr + (slotIndex - SPRITE_MGR_SLOTS_PER_BANK) * SPRITE_MGR_SLOT_SIZE, s32 *, SPRITE_MGR_BANK1_BASE_OFF + 4) = -1;
    } else {
        slotIndex = slot;
        *(s32 *)((u8 *)mgr + (((u32)slotIndex - SPRITE_MGR_SLOTS_PER_BANK) << 3) + SPRITE_MGR_BANK3_BASE_OFF + 4) = -1;
    }
}
/* Unreferenced retained no-op initializer from the boot/graphics cluster: the release
 * build has no work for it, so it consists of the bare return. No decompiled C call
 * site refers to it; it survives as its own symbol next to boot_subsystem_init_noop.
 * SAME EXECUTION: every empty void function compiles to this single `bx lr`; byte
 * twins include boot_subsystem_init_noop, func_0204d984, boot_init_noop_0204df78 and boot_init_noop. */
void boot_init_noop_0204d834(void) {
}

void boot_subsystem_init_noop(void) {
    /* Boot-time subsystem init stub: intentionally empty, so the startup sequence keeps
     * its call slot but performs no setup here.
     * NOTE (same execution): like boot_init_noop_0204d834, boot_subsystem_init_noop_2 and boot_init_noop, this
     * reduces to the single instruction `bx lr`; every empty C void function matches. */
}

void *delete_data_when_uploaded_init(void *resource, s32 effectHandle, M2C_UNK archive, M2C_UNK tag, u8 mode, u8 keepHandle) {
    M2C_UNK list_item_base_init(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_delete_data_when_uploaded_vtable;
    /* Initialise a caller-allocated delete-on-upload display resource: run the shared
     * list-item base constructor, install its vtable, then capture the effect handle
     * and the two constructor flag bytes.
     * NOTE (same execution): the base-init/vtable/capture skeleton is shared with
     * font_fill_data_functor_init; the slot_00/slot_01 destructors release the same
     * handle and slot_02 gates on DISPLAY_OBJECT_UPLOAD_STATE like
     * sprite_mgr_fill_data_slot_02. */
    list_item_base_init(resource, archive, tag);
    M2C_FIELD(resource, M2C_UNK **, 0) = &g_delete_data_when_uploaded_vtable;
    M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE) = effectHandle;
    M2C_FIELD(resource, u8 *, DELETE_ON_UPLOAD_MODE) = mode;
    M2C_FIELD(resource, u8 *, DELETE_ON_UPLOAD_KEEP_FLAG) = keepHandle;
    return resource;
}

void *delete_data_when_uploaded_slot_00(void *resource) {
    M2C_UNK effect_free();
    extern M2C_UNK g_delete_data_when_uploaded_vtable;

    /* Vtable slot 00 of the "delete data when uploaded" display resource: install the
     * vtable, release and clear a pending effect handle at +12, then return the resource.
     * NOTE (same execution): delete_data_when_uploaded_slot_01 runs this exact
     * vtable/handle-reset sequence plus a trailing queue push, and slot_02 releases
     * that same +12 handle after the upload, so all three share the same execution. */
    M2C_FIELD(resource, M2C_UNK **, 0) = &g_delete_data_when_uploaded_vtable;
    if (M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE) != 0) {
        effect_free();
        M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE) = 0;
    }
    return resource;
}

void *delete_data_when_uploaded_slot_01(void *resource) {
    M2C_UNK effect_free();
    void delete_data_when_uploaded_queue_push(M2C_UNK);
    extern M2C_UNK g_delete_data_when_uploaded_vtable;

    /* Vtable slot 01 of the "delete data when uploaded" resource: install the vtable,
     * release and clear a pending effect handle, then queue the resource so the
     * display-list drain runs slot_00 on it and frees it.
     * NOTE (same execution): delete_data_when_uploaded_slot_00 is the same
     * vtable/handle-reset sequence without the trailing queue push;
     * delete_data_when_uploaded_slot_02 releases the same handle after the upload. */
    M2C_FIELD(resource, M2C_UNK **, 0) = &g_delete_data_when_uploaded_vtable;
    if (M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE) != 0) {
        effect_free();
        M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE) = 0;
    }
    delete_data_when_uploaded_queue_push((M2C_UNK)resource);
    return resource;
}

/* Vtable slot 02 of the "delete data when uploaded" display resource: once the
 * queued object's upload state reaches 0 or 1, release the effect handle at +12 and
 * clear it, unless the constructor's keep flag at +17 is set.  Returns immediately
 * while the upload is still pending (state 3).
 * NOTE (same execution): sprite_mgr_fill_data_slot_02 and font_fill_data_slot_02
 * gate their deferred work on the same upload-state test; this resource's slot_00
 * and slot_01 destructors release the same +12 handle. */
void delete_data_when_uploaded_slot_02(void *resource, void *displayObject) {
    s32 uploadState;
    s32 canFree;

    uploadState = M2C_FIELD(displayObject, s32 *, DISPLAY_OBJECT_UPLOAD_STATE);
    canFree = 1;
    if ((uploadState != 1) && (uploadState != 0)) {
        canFree = 0;
    }
    if (canFree == 0) {
        return;
    }
    if (M2C_FIELD(resource, u8 *, DELETE_ON_UPLOAD_KEEP_FLAG) != 0) {
        return;
    }
    effect_free(M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE));
    M2C_FIELD(resource, s32 *, DELETE_ON_UPLOAD_HANDLE) = 0;
}

/* Acquire a deferred-functor node from the delete-data-when-uploaded queue: recycle
 * the free list's front node, or allocate a fresh block using the caller's size,
 * file tag and line. NOTE (same execution): movie_xfer_deferred_functor_acquire
 * (main_UNIT_CONTAINER_SLOT_01.c) and func_0204dfc4 (main_0204DEA4.c) are the
 * byte-identical wrapper around pooled_node_acquire with a different free list. */
void delete_data_when_uploaded_functor_acquire(void *size, s32 fileTag, s32 line) {
    M2C_UNK pooled_node_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_delete_data_when_uploaded_queue;
    pooled_node_acquire(&g_delete_data_when_uploaded_queue, size, fileTag, line);
}

void delete_data_when_uploaded_queue_push(M2C_UNK resource) {
    M2C_UNK s_list_push_front_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_delete_data_when_uploaded_queue;

    /* Queue a "delete data when uploaded" resource for the display-list drain:
     * guarded-push it onto the front of g_delete_data_when_uploaded_queue (a null
     * resource is ignored).  delete_data_when_uploaded_slot_01 enqueues here and
     * delete_data_when_uploaded_queue_drain later drains the queue and frees the resources.
     * NOTE (same execution): movie_xfer_deferred_functor_release,
     * sound_link_push_front and display_object_size12_functor_release run the same s_list_push_front_if_nonzero
     * guarded push on their own lists. */
    s_list_push_front_if_nonzero(&g_delete_data_when_uploaded_queue, resource);
}

/* Drain one queued delete-data-when-uploaded functor from g_delete_data_when_uploaded_queue;
 * the tail call passes the drain's "did work" result back to gfx_drain_deferred_functors.
 * NOTE (same execution): movie_xfer_deferred_functor_drain, sound_item_mutex_lock/unlock
 * and take_pending_vram_region_config are the same two literal loads and tail branch,
 * differing only in the callee and the queue/mutex global. */
void delete_data_when_uploaded_queue_drain(void) {
    s32 gfx_drain_deferred_functor_direct(s32 *list);
    extern s32 g_delete_data_when_uploaded_queue;
    gfx_drain_deferred_functor_direct(&g_delete_data_when_uploaded_queue);
}

void boot_subsystem_init_noop_2(void) {
    /* Boot-time subsystem init stub: intentionally empty, so the startup sequence keeps
     * its call slot but performs no setup here.
     * NOTE (same execution): like boot_init_noop_0204d834, boot_subsystem_init_noop and
     * boot_init_noop, this reduces to the single instruction `bx lr`; every empty C
     * void function matches. */
}

M2C_UNK **display_object_init_gx_vram_vtable(M2C_UNK **obj) {
    M2C_UNK vram_transfer_data_init(M2C_UNK **, M2C_UNK);
    extern M2C_UNK gx_vram_transfer_data_vtable;

    /* Install the GX VRAM-transfer functor vtable on a size-52 display object:
     * initialise its shared transfer base fields with kind 0 (GX), then point its
     * vtable word at the three-slot GX transfer table.
     * NOTE (same execution): the size-56 and size-60 vtable installers
     * (display_object_init_size56_vtable / func_0204dbb8) run this same base-init / vtable-store
     * sequence with a different transfer kind and vtable table. */
    vram_transfer_data_init(obj, 0);
    *obj = &gx_vram_transfer_data_vtable;
    return obj;
}

/* Size-52 member of the display-object field fillers: borrow a resource ref, run the
 * shared base-field initializer with the byte size passed in `size`, release the ref,
 * then stamp the command data and output onto the object. The command-count word is
 * left untouched by this variant.
 * NOTE (same execution): display_object_init_fields_size8 (size at +8) and
 * display_object_init_fields_blob (size at +16) run the same acquire -> base-init ->
 * release -> command-field-store sequence; only the byte-size source and the final
 * field writes differ. */
void display_object_init_size52_fields(void *obj, M2C_UNK kind, s32 data, s32 out, s32 size, u8 flags, s32 resRef) {
    M2C_UNK effect_ref_acquire(M2C_UNK *, s32);
    M2C_UNK refHolder;

    effect_ref_acquire(&refHolder, resRef);
    display_object_init_base_fields(obj, kind, size, flags, &refHolder);
    effect_ref_release(&refHolder);
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_COMMAND_DATA) = data;
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_COMMAND_OUT) = out;
}

/* Acquire a deferred gfx functor for a size-52 display object: recycle the front node
 * of g_display_object_size52_functor_pool, or allocate a fresh block from the arena
 * when the pool is empty.
 * NOTE (same execution): display_object_size12_functor_acquire,
 * embedded_deferred_functor_queue_02_acquire and movie_xfer_deferred_functor_acquire
 * are the same three-argument wrapper around their own acquire helper. */
void display_object_size52_functor_acquire(void *nodeSize, s32 arena, s32 effectId) {
    M2C_UNK deferred_functor_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_display_object_size52_functor_pool;
    deferred_functor_acquire(&g_display_object_size52_functor_pool, nodeSize, arena, effectId);
}

M2C_UNK gx_vram_transfer_functor_enqueue(M2C_UNK functor) {
    M2C_UNK s_list_push_front_at32_if_nonzero(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_display_object_size52_functor_pool;

    /* Recycle a GX VRAM-transfer deferred functor: push its embedded list node (at +32)
     * onto the front of the size-52 functor free pool when the functor is nonzero.
     * gx_vram_transfer_data_slot_01 calls this after dropping the payload's effect ref.
     * NOTE (same execution): embedded_deferred_functor_queue_02_release and
     * display_object_size60_functor_queue_push do the same guarded push with their own
     * functor pools; func_0204dfec/movie_xfer_deferred_functor_release push a node held
     * directly through s_list_push_front_if_nonzero rather than one embedded at +32. */
    s_list_push_front_at32_if_nonzero(&g_display_object_size52_functor_pool, functor);
}

/* Drain one deferred gfx functor from the size-52 display-object free pool: the shared
 * helper pops the head node, runs its embedded functor's virtual m0 method and frees it.
 * NOTE (same execution): embedded_deferred_functor_queue_02_drain and display_object_size60_functor_drain
 * (size-60) are the same one-call wrapper passing their own pool to this helper. */
void display_object_size52_functor_drain(void) {
    M2C_UNK gfx_drain_deferred_functor_embedded(M2C_UNK *);
    extern M2C_UNK g_display_object_size52_functor_pool;
    gfx_drain_deferred_functor_embedded(&g_display_object_size52_functor_pool);
}

s32 gx_vram_transfer_data_slot_01(s32 transferData) {
    M2C_UNK gx_vram_transfer_functor_enqueue(s32);

    /* Vtable slot 1 of the GX VRAM-transfer data object: drop the payload's effect
     * reference, enqueue the deferred functor that performs the size-52 transfer on
     * the next drain, then return the object.
     * NOTE (same execution): nns_image_vram_transfer_data_slot_01 and
     * nns_vram_transfer_data_slot_01 run this same release -> enqueue -> return-self
     * skeleton, differing only in the enqueue helper each one calls. */
    effect_ref_release(transferData + VRAM_TRANSFER_DATA_REF);
    gx_vram_transfer_functor_enqueue(transferData);
    return transferData;
}

/* Non-deleting destructor (vtable slot 00) of the GX VRAM-transfer data object: drop the
 * effect reference to the payload held in VRAM_TRANSFER_DATA_REF (+24), then return the
 * object. Unlike slot 01, it does not recycle the deferred transfer functor.
 * NOTE (same execution): nns_vram_transfer_data_slot_00 and
 * nns_image_vram_transfer_data_slot_00 are byte-identical to this release-and-return
 * body; only the enclosing vtable and the slot-01 recycle helper differ. */
s32 gx_vram_transfer_data_slot_00(s32 transferData) {
    M2C_UNK effect_ref_release(s32);
    effect_ref_release(transferData + VRAM_TRANSFER_DATA_REF);
    return transferData;
}

/* Install the size-56 blob / nns-image VRAM-transfer functor vtable on a freshly
 * allocated display object: run the shared vram_transfer_data_init with kind 2,
 * then stamp the three-slot transfer vtable (upload slots 00/01, no-op slot 02) at +0.
 * NOTE (same execution): display_object_init_gx_vram_vtable (size-52/GX, kind 0) and func_0204dbb8
 * (size-60/NNS, kind 1) run the same init-then-install sequence; only the kind
 * and the installed vtable differ. */
M2C_UNK **display_object_init_size56_vtable(M2C_UNK **obj) {
    extern M2C_UNK display_object_vtable_size56;
    vram_transfer_data_init(obj, 2);
    *obj = &display_object_vtable_size56;
    return obj;
}

/* Blob member of the display-object field fillers: borrow a resource ref, run the
 * shared base-field initializer with the blob's byte size read from +16, release
 * the ref, then stamp the blob pointer, destination and value onto the object.
 * NOTE (same execution): display_object_init_fields_size8 (size at +8) and
 * display_object_init_fields_size52 (size passed in) run the same acquire ->
 * base-init -> release -> command-field-store sequence; only the size source and
 * the final field writes differ. */
void display_object_init_blob_fields(void *obj, M2C_UNK kind, void *blob, s32 dest, s32 value, u8 flags, s32 resRef) {
    M2C_UNK refHolder;

    effect_ref_acquire(&refHolder, resRef);
    display_object_init_base_fields(obj, kind, M2C_FIELD(blob, s32 *, DISPLAY_BLOB_SIZE), flags, &refHolder);
    effect_ref_release(&refHolder);
    M2C_FIELD(obj, void **, DISPLAY_OBJECT_COMMAND_DATA) = blob;
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_COMMAND_COUNT) = dest;
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_COMMAND_OUT) = value;
}

/* Read back the command-data blob/descriptor pointer stamped at +44 of a created
 * display object.
 * NOTE (same execution): GFX_GetCommandOut (+48) and GFX_GetCommandCount (+52) run
 * the identical single-field load; only the offset differs. */
void *GFX_GetCommandData(void *displayObject) {
    return M2C_FIELD(displayObject, void **, DISPLAY_OBJECT_COMMAND_DATA);
}

/* Return the command element count a created display object carries at +52.
 * NOTE (same execution): GFX_GetCommandOut (+48) and GFX_GetCommandData (+44)
 * are the identical single-field load; only the offset differs. */
s32 GFX_GetCommandCount(void *displayObject) {
    return M2C_FIELD(displayObject, s32 *, DISPLAY_OBJECT_COMMAND_COUNT);
}

/* Return the command output value a created display object carries at +48.
 * NOTE (same execution): GFX_GetCommandData (+44) and GFX_GetCommandCount (+52)
 * are the identical single-field load; only the offset differs. */
s32 GFX_GetCommandOut(void *displayObject) {
    return M2C_FIELD(displayObject, s32 *, DISPLAY_OBJECT_COMMAND_OUT);
}

/* Readable alias for the second gfx embedded deferred-functor queue; the linker
 * symbol keeps its data_02154d9c name (same alias as in main_021223E0.c). */
#define g_embedded_deferred_functor_queue_02 data_02154d9c

/* Queue a deferred gfx functor for the nns_image VRAM-transfer path: take a
 * recycled functor from the second embedded queue, or allocate a fresh block.
 * NOTE (same execution): display_object_size52_functor_acquire wraps the first embedded queue with the
 * same call; display_object_alloc_size60 and movie_xfer_deferred_functor_acquire
 * share it too. */
void embedded_deferred_functor_queue_02_acquire(void *nodeSize, s32 arena, s32 effectId) {
    M2C_UNK deferred_functor_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_embedded_deferred_functor_queue_02;
    deferred_functor_acquire(&g_embedded_deferred_functor_queue_02, nodeSize, arena, effectId);
}

/* Recycle an nns-image VRAM-transfer functor node into the second embedded gfx
 * deferred-functor queue: when FUNCTOR is nonzero, push its embedded node (+32) onto
 * the front of the queue's s_list free list. nns_image_vram_transfer_data_slot_01
 * calls this when deleting a transfer-data object.
 * SAME EXECUTION: gx_vram_transfer_functor_enqueue and
 * display_object_size60_functor_queue_push run the same guarded embedded-node push
 * with their own pool, and display_object_size12_functor_release uses
 * s_list_push_front_if_nonzero for a direct node; no whole function here is
 * byte-identical to this one. */
M2C_UNK embedded_deferred_functor_queue_02_release(M2C_UNK functor) {
    M2C_UNK deferred_functor_pool_recycle_embedded(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_embedded_deferred_functor_queue_02;
    deferred_functor_pool_recycle_embedded(&g_embedded_deferred_functor_queue_02, functor);
}

void embedded_deferred_functor_queue_02_drain(void) {
    extern M2C_UNK g_embedded_deferred_functor_queue_02;

    /* Drain one deferred functor from the second embedded gfx queue (nns-image
     * VRAM-transfer functors): pass the queue's s_list header to the shared
     * embedded-functor helper, which pops the head, calls its virtual m0 and
     * frees it. NOTE (same execution): this one-call drain wrapper is shared with
     * the other gfx_drain_deferred_functor_embedded helpers in
     * gfx_drain_deferred_functors (the size-52 and size-60 display-object functor
     * drains), and, with gfx_drain_deferred_functor_direct instead, with the ten
     * other drain helpers; only the queue header differs. */
    gfx_drain_deferred_functor_embedded(&g_embedded_deferred_functor_queue_02);
}

s32 nns_image_vram_transfer_data_slot_01(s32 data) {
    M2C_UNK embedded_deferred_functor_queue_02_release(s32);

    /* Deleting destructor for an nns-image VRAM-transfer data object: release the
     * effect reference held at +24, recycle this node into the second embedded
     * deferred-functor queue, then return the object.
     * NOTE (same execution): gx_vram_transfer_data_slot_01 and
     * nns_vram_transfer_data_slot_01 run the same release-then-recycle body with
     * their own functor queue/pool. */
    effect_ref_release(data + 24);
    embedded_deferred_functor_queue_02_release(data);
    return data;
}

s32 nns_image_vram_transfer_data_slot_00(s32 transferData) {
    /* Non-deleting destructor (vtable slot 00) of an nns-image VRAM-transfer data
     * object: drop the effect reference held at +24, then return the object.
     * NOTE (same execution): gx_vram_transfer_data_slot_00 and
     * nns_vram_transfer_data_slot_00 run this same release-then-return-self body. */
    effect_ref_release(transferData + VRAM_TRANSFER_DATA_REF);
    return transferData;
}

M2C_UNK **nns_vram_transfer_data_init_vtable(M2C_UNK **item) {
    extern M2C_UNK g_nns_vram_transfer_data_vtable;

    /* Initialise a VRAM-transfer data object as the NNS kind and install the NNS
     * vtable on it. NOTE (same execution): display_object_init_vtable_size52 and
     * display_object_init_vtable_size56 run the same init-then-install-vtable
     * skeleton with a different transfer kind and vtable. */
    vram_transfer_data_init(item, 1);
    *item = &g_nns_vram_transfer_data_vtable;
    return item;
}

/* Size-8 member of the display-object field fillers: borrow a resource ref, run the
 * shared base-field initializer with the descriptor's byte size at +8, release the ref,
 * then stamp the descriptor pointer, destination and value onto the object.
 * NOTE (same execution): the size-52 and blob fillers (display_object_init_size52_fields / display_object_init_blob_fields) run
 * the same acquire -> base-init -> release -> command-field-store sequence; only the
 * byte-size source and the final field writes differ. */
void display_object_init_size8_fields(void *obj, M2C_UNK kind, void *descriptor, s32 dest, s32 value, u8 flags, s32 resRef) {
    M2C_UNK refHolder;

    effect_ref_acquire(&refHolder, resRef);
    display_object_init_base_fields(obj, kind, M2C_FIELD(descriptor, s32 *, DISPLAY_SIZE8_SIZE), flags, &refHolder);
    effect_ref_release(&refHolder);
    M2C_FIELD(obj, void **, DISPLAY_OBJECT_COMMAND_DATA) = descriptor;
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_COMMAND_COUNT) = dest;
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_COMMAND_OUT) = value;
}

/* Reads the texture-upload request descriptor out of a type-1 graphics command
 * record: the request state pointer held at cmd+44.
 * NOTE (same execution): gfx_texture_upload_get_param and gfx_texture_upload_get_result
 * are the same one-field load at cmd+52 and cmd+48. */
s32 gfx_texture_upload_get_request(void *command) {
    return M2C_FIELD(command, s32 *, GFX_CMD_DATA_PTR);
}

/* Return the upload parameter word at +52 of a type-1 gfx texture-upload command.
 * NOTE (same execution): gfx_texture_upload_get_request (+44) and
 * gfx_texture_upload_get_result (+48) are the identical single-field load. */
s32 gfx_texture_upload_get_param(void *command) {
    return M2C_FIELD(command, s32 *, GFX_CMD_UPLOAD_PARAM);
}

/* Return the upload result word at +48 of a type-1 gfx texture-upload command.
 * NOTE (same execution): the identical single-field load as
 * gfx_texture_upload_get_request (+44) and gfx_texture_upload_get_param (+52). */
s32 gfx_texture_upload_get_result(void *command) {
    return M2C_FIELD(command, s32 *, GFX_CMD_OUT_PTR);
}

/* Acquire a deferred gfx functor for a size-60 display object: recycle the front node
 * of g_display_object_size60_functor_pool, or allocate a fresh block from the arena
 * when the pool is empty.
 * NOTE (same execution): display_object_size52_functor_acquire,
 * display_object_size12_functor_acquire and embedded_deferred_functor_queue_02_acquire
 * are the same three-argument wrapper around their own acquire helper. */
void display_object_alloc_size60(void *nodeSize, s32 arena, s32 effectId) {
    M2C_UNK deferred_functor_acquire(void *, void *, s32, s32);
    extern M2C_UNK g_display_object_size60_functor_pool;
    deferred_functor_acquire(&g_display_object_size60_functor_pool, nodeSize, arena, effectId);
}

M2C_UNK display_object_size60_functor_queue_push(M2C_UNK functor) {
    M2C_UNK deferred_functor_pool_recycle_embedded(M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_display_object_size60_functor_pool;

    /* Recycle a size-60 display-object deferred functor into its pool's free list by
     * tail-calling the shared helper, which pushes the node (at its +32 embedded link)
     * onto the front of the pool and ignores a NULL functor.
     * NOTE (same execution): gx_vram_transfer_functor_enqueue and
     * embedded_deferred_functor_queue_02_release are this same one-call thunk with a
     * different pool; movie_xfer_deferred_functor_release and
     * display_object_size12_functor_release are the guarded s_list front-push form. */
    deferred_functor_pool_recycle_embedded(&g_display_object_size60_functor_pool, functor);
}

/* Drains one deferred gfx functor from the size-60 display-object functor pool by
 * tail-calling the shared embedded-queue drain helper.
 * NOTE (same execution): display_object_size52_functor_drain and
 * embedded_deferred_functor_queue_02_drain are this same one-call thunk on their
 * own pools. */
void display_object_size60_functor_drain(void) {
    extern M2C_UNK g_display_object_size60_functor_pool;
    gfx_drain_deferred_functor_embedded(&g_display_object_size60_functor_pool);
}

/* Vtable slot 1 (deferred destroy) of the size-60 NNS VRAM-transfer functor: drop
 * the attached effect reference at +24, then push this functor onto the size-60
 * deferred-processing queue, whose drain frees it. NOTE (same execution):
 * gx_vram_transfer_data_slot_01 and nns_image_vram_transfer_data_slot_01 release the
 * same +24 ref and push onto their own size-52 / embedded-queue-02 pools, and
 * nns_vram_transfer_data_slot_00 is this sequence without the trailing queue push. */
s32 nns_vram_transfer_data_slot_01(s32 transferData) {
    M2C_UNK display_object_size60_functor_queue_push(s32);
    effect_ref_release(transferData + 24);
    display_object_size60_functor_queue_push(transferData);
    return transferData;
}

/* Non-deleting vtable slot 00 of the size-60 NNS VRAM-transfer functor: drop the
 * attached payload's effect reference at VRAM_TRANSFER_DATA_REF (+24) and return the
 * object without enqueuing the deferred functor (that is slot 1's job).
 * NOTE (same execution): gx_vram_transfer_data_slot_00 and
 * nns_image_vram_transfer_data_slot_00 are byte-identical release-and-return bodies,
 * and nns_vram_transfer_data_slot_01 is this release followed by a queue push. */
s32 nns_vram_transfer_data_slot_00(s32 transferData) {
    effect_ref_release(transferData + VRAM_TRANSFER_DATA_REF);
    return transferData;
}

void *effect_ref_from_ptr(void **slot, void *object) {
    /* Initialise a reference slot from a raw effect pointer: store the object in
     * the slot and acquire one reference on it (bump its refcount at +8); a null
     * object is stored without an acquire.
     * NOTE (same execution): effect_ref_acquire performs the same store-and-increment
     * when the source is another slot, and effect_ref_copy_assign uses this increment
     * sequence after releasing its old reference. */
    *slot = object;
    if (object != NULL) {
        M2C_FIELD(object, s32 *, EFFECT_REF_REFCOUNT)++;
    }
    return slot;
}

/* Acquire a reference into destSlot by copying the object pointer held in the
 * source ref slot at srcSlot, then bumping that object's refcount.  NOTE (same
 * execution): effect_ref_from_ptr has the same store / null-test / increment /
 * return-self body but takes a direct object pointer, and the tail of
 * effect_ref_copy_assign is this exact copy-and-increment sequence. */
M2C_UNK effect_ref_acquire(M2C_UNK *destSlot, s32 srcSlot) {
    M2C_UNK ref;

    ref = *(M2C_UNK *)srcSlot;
    *destSlot = ref;
    if (ref != 0) {
        M2C_FIELD((void *)ref, s32 *, EFFECT_REF_REFCOUNT) += 1;
    }
    return (M2C_UNK)destSlot;
}

#pragma cplusplus on
/* Drop one reference from the object held in the slot: once its refcount reaches
 * zero, destroy it through vtable slot 1, then clear the slot.
 * NOTE (same execution): the decrement-and-destroy sequence is shared with
 * effect_ref_copy_assign, and effect_ref_acquire supplies the matching increment. */
extern "C" M2C_UNK effect_ref_release(s32 slot) {
    if (M2C_FIELD(slot, void **, 0) != NULL) {
        M2C_FIELD(M2C_FIELD(slot, void **, 0), s32 *, EFFECT_REF_REFCOUNT) -= 1;
        if ((M2C_FIELD(M2C_FIELD(slot, void **, 0), s32 *, EFFECT_REF_REFCOUNT) == 0) && (M2C_FIELD(slot, void **, 0) != NULL)) {
            ((EffectRefVtable *)M2C_FIELD(slot, void **, 0))->m1();
        }
    }
    M2C_FIELD(slot, s32 *, 0) = 0;
    return slot;
}
#pragma cplusplus off
/* Deleting destructor (vtable slot 1) of a VRAM-transfer functor impl: recycle
 * the functor by pushing its node onto the display-object size-12 functor free
 * list, then return the functor pointer itself.
 * NOTE (same execution): byte-identical to movie_vram_transfer_slot_01 and
 * sprite_mgr_fill_data_slot_01, which recycle their own free lists, and to
 * cxxabiv1_vmi_class_type_info_slot_00 (a non-deleting slot). */
s32 vram_transfer_functor_impl_slot_01(s32 functor) {
    M2C_UNK display_object_size12_functor_release();
    display_object_size12_functor_release();
    return functor;
}

#pragma cplusplus on
/* Replace the effect reference held in *dest with the one held in *src: release
 * the old object (destroying it through its vtable when its refcount hits zero)
 * and acquire the new one.
 * NOTE (same execution): the release sequence is the one in effect_ref_release,
 * followed by the acquire sequence of effect_ref_acquire. */
extern "C" void **effect_ref_copy_assign(void **dest, void **src, M2C_UNK unused) {
    void *newRef;
    (void)unused;
    if (*dest != NULL) {
        M2C_FIELD(*dest, s32 *, EFFECT_REF_REFCOUNT) -= 1;
        if ((M2C_FIELD(*dest, s32 *, EFFECT_REF_REFCOUNT) == 0) && (*dest != NULL)) {
            ((EffectRefVtable *)*dest)->m1();
        }
    }
    newRef = *src;
    *dest = newRef;
    if (newRef != NULL)
        M2C_FIELD(newRef, s32 *, EFFECT_REF_REFCOUNT) += 1;
    return dest;
}
#pragma cplusplus off
M2C_UNK vram_transfer_data_init(M2C_UNK **item, M2C_UNK kind) {
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK vram_transfer_data_vtable;
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK s_list_object_item_vtable;

    /* Shared constructor for all three VRAM transfer data kinds (gx, nns, nns image):
     * set up the list item, the empty ref-counted payload pointer and the object item
     * that points back at this object. NOTE (same execution): this exact sequence runs
     * for every kind; the caller only installs the kind's own vtable afterwards. */
    M2C_FIELD(item, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(item, s32 *, 4) = 0;
    M2C_FIELD(item, s32 *, 8) = 0;
    M2C_FIELD(item, M2C_UNK **, 0) = &vram_transfer_data_vtable;
    M2C_FIELD(item, u8 *, 12) = kind;
    effect_ref_from_ptr((void **)((s8 *)item + 24), NULL);
    M2C_FIELD(item, M2C_UNK **, 32) = &g_list_item_vtable;
    M2C_FIELD(item, s32 *, 36) = 0;
    M2C_FIELD(item, M2C_UNK **, 32) = &s_list_object_item_vtable;
    M2C_FIELD(item, void **, 40) = item;
    return (M2C_UNK)item;
}

/* Vtable slot 00 of an s_list object item: the non-deleting destructor. The
 * item owns no resources that this slot must release, so it is an empty no-op.
 * NOTE (same execution): every empty `bx lr` no-op destructor, e.g.
 * noop_destructor, vector2f_slot_00 and the other trivial vtable-slot-0
 * teardowns in this build; s_list_object_item_delete is the deleting twin that
 * frees the item through effect_free and returns it. */
void s_list_object_item_slot_00(void) {
}

/* Fill the fields shared by every newly created display object: its kind, byte
 * size, attached ref-counted resource (copied from a borrowed ref holder) and a
 * pending upload state of 3.  Returns 3.
 * NOTE (same execution): this is the shared base filler called by all three
 * specialised field fillers - display_object_init_fields_size8,
 * display_object_init_fields_size52 and display_object_init_fields_blob - between
 * their resource-ref acquire and release; each then writes its own command fields. */
s32 display_object_init_base_fields(void *obj, s32 kind, s32 byteSize, s32 unusedFlags, void *resRef) {
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_KIND) = kind;
    resRef = effect_ref_copy_assign((void **)((u8 *)obj + DISPLAY_OBJECT_RESOURCE), (void **)resRef, M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_BYTE_SIZE) = byteSize);
    M2C_FIELD(obj, s32 *, DISPLAY_OBJECT_UPLOAD_STATE) = 3;
    return 3;
}

/* No-op display-object finalise hook: called after a newly built object is queued
 * and again from the remove-and-destroy path. The release build does no work; the
 * incoming object pointer is returned unchanged.
 * NOTE (same execution): returning the incoming pointer compiles to the same bare
 * `bx lr` as every empty void function, e.g. boot_init_noop_0204df78 and display_object_remove_noop_hook. */
s32 display_object_finalize_noop(s32 displayObject) {
    return displayObject;
}

void display_object_release_resource(void *obj) {
    void *resource;
    void (**vtable)(void *, void *);

    /* Release a queued display object's attached resource after its upload: call
     * slot 2 (release) of the resource's vtable, passing the display object as the
     * second argument so the resource can drop the handle it was holding.
     * NOTE (same execution): display_object_manager_clear dispatches the same
     * attached resource through sibling vtable slot 3 (destroy); func_02074714 and
     * sim_action_advance share this load-object / call-vtable-slot shape with
     * different offsets and slots. */
    resource = *(void **)((u8 *)obj + DISPLAY_OBJECT_RESOURCE);
    if (resource != NULL) {
        vtable = *(void (***)(void *, void *))resource;
        vtable[DISPLAY_RESOURCE_VT_RELEASE](resource, obj);
    }
}

/* Transfer-completion callback, vtable slot 02 of g_functor_base_vtable: the base
 * VRAM-transfer functor ignores completion notifications, so this hook is an
 * intentional no-op and compiles to a bare `bx lr`. Derived functor vtables
 * replace this slot with their own handler (e.g. movie_vram_transfer_slot_02).
 * NOTE (same execution): every empty void function reduces to this single
 * instruction, e.g. vram_transfer_functor_impl_slot_00 and
 * s_list_object_item_slot_00. */
void vram_transfer_functor_impl_slot_02(void) {
}
