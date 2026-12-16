/* 66 functions from 0x02087C08 to 0x02088A18 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 x; } One;

/* Creates the kind-58 idle-inventory team-ref sim event posted by
 * inventory_refresh_kind_display; does nothing when the effect arena is full.
 * NOTE (same execution): the kind-57 and kind-59 wrappers share this allocate /
 * null-check / scroll_display_sim_event_init skeleton; only the call-site line
 * and event kind differ. */
void idle_inventory_sim_event_create(u8 *teamRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *scroll_display_sim_event_init(void *, M2C_UNK, u8 *);
    extern M2C_UNK g_sim_event_alloc_tag;
    void *effect;

    effect = (void *)effect_alloc(TEAM_REF_SIM_EVENT_SIZE, &g_sim_event_alloc_tag, IDLE_INVENTORY_EVENT_ALLOC_LINE);
    if (effect == NULL) {
        return;
    }
    scroll_display_sim_event_init(effect, GAME_RULE_EVT_IDLE_INVENTORY, teamRef);
}

/* Allocates a 24-byte direction-effect notice sim event from the shared sim-event tag
 * and base-initialises it with kind 63; does nothing when the effect arena is full.
 * NOTE (same execution): all_directions_clear_message_create and sim_status_message_create use the same
 * allocate / null-check / base-init skeleton; only the call-site id and kind differ. */
void dir_effect_notice_event_create(void) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK notice_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_sim_event_alloc_tag;
    void *effect;

    effect = (void *)effect_alloc(DIR_EFFECT_NOTICE_EVENT_SIZE, &g_sim_event_alloc_tag, DIR_EFFECT_NOTICE_EVENT_ALLOC_LINE);
    if (effect == NULL) {
        return;
    }
    notice_event_base_init(effect, DIR_EFFECT_NOTICE_EVENT_KIND, 0, 0);
}

/* Creates the scroll-display sim event for an inventory player ref: allocates a
 * 28-byte effect, initialises it with kind 59 and the player-ref byte at +24, and
 * leaves it for the caller to queue with AddText; does nothing if the arena is full.
 * NOTE (same execution): selection_state_sound_event_create (kind 57) and
 * idle_inventory_sim_event_create (kind 58) share
 * this allocate / null-check / scroll_display_sim_event_init skeleton; only the
 * call-site id and event kind differ. */
void scroll_display_effect_create(u8 *playerRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *scroll_display_sim_event_init(void *, M2C_UNK, u8 *);
    extern M2C_UNK g_sim_event_alloc_tag;
    void *effect;

    effect = (void *)effect_alloc(SCROLL_DISPLAY_EVENT_SIZE, &g_sim_event_alloc_tag, SCROLL_DISPLAY_EVENT_ALLOC_LINE);
    if (effect == NULL) {
        return;
    }
    scroll_display_sim_event_init(effect, SCROLL_DISPLAY_SIM_EVENT_KIND, playerRef);
}

/* Allocates a 32-byte stud-notice sim-event effect, initialises it with the caller's
 * message-cursor byte and action id, and returns it for AddText to queue; does nothing
 * when the effect arena is full.  NOTE (same execution): create_action_event,
 * produced_unit_sim_event_create and constructed_structure_sim_event_create use the same allocate / null-check / construct
 * skeleton; only the size, call-site id and constructor differ. */
void spawn_stud_notice_effect(One *msgCursor, M2C_UNK actionId) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *stud_notice_event_construct(void *, volatile One, void *, ...);
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(STUD_NOTICE_EVENT_SIZE, &g_sim_event_alloc_tag, STUD_NOTICE_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    stud_notice_event_construct((void *)effect, *msgCursor, (void *)actionId);
}

/* Creates the terrain-tile sim-event effect for a unit standing on a type-1 tile:
 * allocates a 32-byte effect, initialises it with the terrain-tile event kind,
 * installs the terrain-tile vtable and copies the board position to +24; callers
 * queue the returned effect with AddText.
 * NOTE (same execution): forrest_spell_tile_sim_event_create and map_changed_text_effect_create use the
 * same allocate/init/replace-vtable/copy-board-pos skeleton; only the ids, kind
 * and vtable differ. */
void *terrain_tile_sim_event_create(M2C_UNK boardPos) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK terrain_tile_sim_event_vtable;
    extern M2C_UNK g_sim_event_alloc_tag;
    void *effect;

    effect = (void *)effect_alloc(TERRAIN_TILE_EVENT_SIZE, &g_sim_event_alloc_tag, TERRAIN_TILE_EVENT_ID);
    if (effect != NULL) {
        sim_event_base_init(effect, TERRAIN_TILE_SIM_EVENT_KIND, 0, 0);
        M2C_FIELD(effect, M2C_UNK **, 0) = &terrain_tile_sim_event_vtable;
        copy_byte_board_pos((s8 *)effect + 24, boardPos);
    }
    return effect;
}

/* Allocate the Forrest-spell tile marker: a terrain-tile sim-event effect whose
 * base carries kind 47, whose +0 word holds the terrain-tile vtable and whose +24
 * holds a byte board position. NOTE (same execution): terrain_tile_sim_event_create (kind 48)
 * builds the same effect with a different call-site id and kind, and
 * map_changed_text_effect_create uses the same shape with its own vtable. */
void *forrest_spell_tile_sim_event_create(M2C_UNK boardPos) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK terrain_tile_sim_event_vtable;
    extern M2C_UNK g_sim_event_alloc_tag;
    void *effect;

    effect = (void *)effect_alloc(FORREST_SPELL_TILE_EFFECT_SIZE, &g_sim_event_alloc_tag, FORREST_SPELL_TILE_EFFECT_ID);
    if (effect != NULL) {
        sim_event_base_init(effect, FORREST_SPELL_TILE_SIM_EVENT_KIND, 0, 0);
        M2C_FIELD(effect, M2C_UNK **, 0) = &terrain_tile_sim_event_vtable;
        copy_byte_board_pos((s8 *)effect + 24, boardPos);
    }
    return effect;
}

/* Allocates a 28-byte simulation-paused sim event from the shared sim-event tag and
 * initialises it with the caller's value; does nothing when the effect arena is full.
 * NOTE (same execution): resource_collected_sim_event_create and func_02087ba4 use the same allocate /
 * null-check / construct skeleton; only the size, call-site id and constructor differ. */
void simulation_paused_sim_event_create(s32 value) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *simulation_paused_sim_event_construct(void *, s32);
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(SIMULATION_PAUSED_SIM_EVENT_SIZE, &g_sim_event_alloc_tag, SIMULATION_PAUSED_SIM_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    simulation_paused_sim_event_construct((void *)effect, value);
}

/* Allocate a payload-free 24-byte sim-event text effect of kind 41 and initialise
 * its event base; the caller queues the result with AddText. Does nothing when the
 * effect arena is full. NOTE (same execution): sim_status_message_create (kind 42)
 * and dir_effect_notice_event_create (kind 63) use this identical allocate /
 * null-check / notice_event_base_init skeleton; only the call-site id and message
 * kind differ. */
void all_directions_clear_message_create(void) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(ALL_DIRECTIONS_CLEAR_EVENT_SIZE, &g_sim_event_alloc_tag, ALL_DIRECTIONS_CLEAR_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    notice_event_base_init(effect, ALL_DIRECTIONS_CLEAR_EVENT_KIND, 0, 0);
}

/* Allocate a 24-byte base sim event of kind 42 when the simulation status countdown
 * expires and initialise it; AddText queues the result as floating status text.
 * NOTE (same execution): all_directions_clear_message_create (kind 41), sim_frame_text_event_create (kind 46) and
 * dir_effect_notice_event_create (kind 63) share this allocate / null-check /
 * construct skeleton; only the call-site id and event kind differ. */
void sim_status_message_create(void) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(SIM_STATUS_MESSAGE_EFFECT_SIZE, &g_sim_event_alloc_tag, SIM_STATUS_MESSAGE_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    notice_event_base_init(effect, SIM_STATUS_MESSAGE_KIND, 0, 0);
}

/* Create the floating text effect shown when the map changes: allocate a 32-byte
 * sim-event effect, initialise it with the map-changed event kind and the text bank/id,
 * install the map-changed vtable and copy the board position to +24.
 * NOTE (same execution): terrain_tile_sim_event_create and forrest_spell_tile_sim_event_create use the same
 * allocate/init/replace-vtable/copy-board-pos skeleton; only the ids, kind and vtable differ. */
void *map_changed_text_effect_create(M2C_UNK boardPos, M2C_UNK textBank, M2C_UNK textId) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    M2C_UNK sim_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK copy_byte_board_pos(void *, M2C_UNK);
    extern M2C_UNK map_changed_sim_event_vtable;
    extern M2C_UNK g_sim_event_alloc_tag;
    void *effect;

    effect = (void *)effect_alloc(MAP_CHANGED_TEXT_EFFECT_SIZE, &g_sim_event_alloc_tag, MAP_CHANGED_TEXT_EFFECT_ID);
    if (effect != NULL) {
        sim_event_base_init(effect, MAP_CHANGED_SIM_EVENT_KIND, textBank, textId);
        M2C_FIELD(effect, M2C_UNK **, 0) = &map_changed_sim_event_vtable;
        copy_byte_board_pos((s8 *)effect + 24, boardPos);
    }
    return effect;
}

/* Allocate a 28-byte harvested-resource sim event from the shared sim-event tag,
 * initialise it with kind 62 and the resource type byte, and leave the effect for
 * AddText to queue; does nothing when the effect arena is full.
 * NOTE (same execution): simulation_paused_sim_event_create, func_02087ba4, sim_die_entity_command_create
 * and text_line_effect_create run this same effect_alloc / null-guard / init-body
 * instruction stream with other tags, ids and constructors; only the kind-62
 * resource-collected constructor differs here. */
void resource_collected_sim_event_create(u8 *resourceType) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void *resource_collected_sim_event_init(void *, u8 *);
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(RESOURCE_COLLECTED_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, RESOURCE_COLLECTED_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    resource_collected_sim_event_init((void *)effect, resourceType);
}

/* Allocate a 40-byte load-new-sprite sim-event effect and give it the four floating-text
 * fields (effect source, entity name index, unit context and owner direction category);
 * the caller queues the returned effect with AddText. Returns without doing anything when
 * the effect arena is full. NOTE (same execution): the other script-effect wrappers here
 * (idle_inventory_sim_event_create, dir_effect_notice_event_create, sim_status_message_create, ...) use the same
 * effect_alloc / null-check / construct skeleton; only the size, call-site id and
 * constructor differ. */
void spawn_text_message_effect(s32 effectSource, s32 nameIndex, s32 context, s32 dirCategory) {
    extern M2C_UNK g_sim_event_alloc_tag;
    s32 effect;

    effect = effect_alloc(LOAD_NEW_SPRITE_EVENT_ALLOC_SIZE, &g_sim_event_alloc_tag, LOAD_NEW_SPRITE_EVENT_ALLOC_LINE);
    if (effect == 0) {
        return;
    }
    load_new_sprite_sim_event_construct(effect, effectSource, nameIndex, context, dirCategory);
}

s32 map_changed_sim_event_slot_01(s32 effect) {
    M2C_UNK effect_free();

    /* Deleting destructor (vtable slot 1) for a map-changed sim-event effect:
     * free the effect and return the original pointer. NOTE (same execution):
     * terrain_tile_sim_event_slot_01, simulation_paused_sim_event_slot_01,
     * stud_notice_event_slot_01 and team_sim_event_slot_01 in this file use the
     * identical effect_free / return-argument body; only the owning event type differs. */
    effect_free();
    return effect;
}

/* Non-deleting destructor (map-changed sim-event vtable slot 00): the map-changed
 * event owns no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to map_changed_sim_event_slot_01's no-op siblings in
 * this file (terrain_tile_sim_event_slot_00, simulation_paused_sim_event_slot_00),
 * to every empty sim-event slot-00 destructor in main_02086C1C, and to
 * sim_scan_command_slot_00 / vector2u8_slot_00; map_changed_sim_event_slot_01 is its
 * effect_free-and-return deleting twin at slot 01. */
void map_changed_sim_event_slot_00(void) {

}

/* Deleting destructor (vtable slot 01) for a terrain-tile sim-event effect: free the
 * effect block through effect_free (still left in r0) and return that same pointer in
 * r0 (C++ deleting-dtor convention).
 * NOTE (same execution): byte-identical to map_changed_sim_event_slot_01,
 * simulation_paused_sim_event_slot_01, stud_notice_event_slot_01 and
 * team_sim_event_slot_01 in this file, and to unit_container_effect_delete /
 * movie_vram_transfer_slot_01 elsewhere -- each frees its block and returns it. */
s32 terrain_tile_sim_event_effect_delete(s32 effect) {
    effect_free();
    return effect;
}

/* Non-deleting destructor (terrain-tile sim-event vtable slot 00): the terrain-tile
 * event owns no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to map_changed_sim_event_slot_00 and
 * simulation_paused_sim_event_slot_00 in this file, to every empty sim-event slot-00
 * destructor in main_02086C1C, and to sim_scan_command_slot_00 / vector2u8_slot_00;
 * terrain_tile_sim_event_effect_delete is its effect_free-and-return deleting twin
 * at slot 01. */
void terrain_tile_sim_event_slot_00(void) {

}

/* Initialise a simulation-paused sim event: base-init with kind 40, install the
 * simulation-paused vtable at +0 and store the caller's value as an s16 at +24.
 * NOTE (same execution): command_executed_sim_event_construct,
 * wi_fi_error_event_construct, pause_game_event_construct and
 * unpause_game_event_construct share this base-init / vtable-install / value-store
 * body; only the kind, vtable and store width differ. */
void *simulation_paused_sim_event_construct(void *effect, s32 value) {
    M2C_UNK sim_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK simulation_paused_sim_event_vtable;

    sim_event_base_init(effect, SIMULATION_PAUSED_SIM_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, SIMULATION_PAUSED_SIM_EVENT_VTABLE) = &simulation_paused_sim_event_vtable;
    M2C_FIELD(effect, s16 *, SIMULATION_PAUSED_SIM_EVENT_VALUE) = (s16)value;
    return effect;
}

/* Deleting destructor (vtable slot 1) for the simulation-paused sim-event effect:
 * free the effect whose pointer arrives in the argument and return that pointer.
 * NOTE (same execution): map_changed_sim_event_slot_01, terrain_tile_sim_event_effect_delete,
 * stud_notice_event_slot_01 and team_sim_event_destroy in this file run this same
 * effect_free / return-self body; simulation_paused_sim_event_slot_00 is the no-op. */
s32 simulation_paused_sim_event_slot_01(s32 effect) {
    effect_free();
    return effect;
}

/* Non-deleting destructor (simulation-paused sim-event vtable slot 00): the effect
 * owns no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to map_changed_sim_event_slot_00 and
 * terrain_tile_sim_event_slot_00 in this file and to every empty sim-event slot-00
 * destructor; simulation_paused_sim_event_slot_01 is its effect_free-and-return
 * deleting twin at slot 01. */
void simulation_paused_sim_event_slot_00(void) {

}

/* Initialise the stud-notice sim event: base-init with kind 44, install the stud-notice
 * vtable at +0, store the AddText action id at +24 and the message-cursor byte at +28,
 * then return the same effect. NOTE (same execution): user_command_event_construct uses
 * the identical base-init / vtable-install / action-id-and-cursor-store sequence with
 * kind 35 and its own vtable. */
void *stud_notice_event_construct(void *effect, volatile One msgCursor, void *actionId, ...) {
    M2C_UNK sim_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK stud_notice_event_vtable;

    sim_event_base_init(effect, STUD_NOTICE_EVENT_KIND, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, STUD_NOTICE_EVENT_VTABLE) = &stud_notice_event_vtable;
    M2C_FIELD(effect, void **, STUD_NOTICE_EVENT_ACTION_ID) = actionId;
    M2C_FIELD(effect, u8 *, STUD_NOTICE_EVENT_MSG_CURSOR) = msgCursor.x;
    return effect;
}

/* Deleting destructor (stud_notice_event_vtable slot 1): frees the effect backing
 * the stud-notice sim event and returns the same effect pointer. NOTE (same
 * execution): simulation_paused_sim_event_slot_01, team_sim_event_destroy and
 * unit_container_effect_delete run this same effect_free / return-this skeleton. */
s32 stud_notice_event_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/* Non-deleting destructor (stud-notice sim-event vtable slot 00): the stud-notice
 * event owns no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to map_changed_sim_event_slot_00,
 * terrain_tile_sim_event_slot_00, simulation_paused_sim_event_slot_00 and
 * team_sim_event_slot_00 in this file, to every empty sim-event slot-00 destructor
 * in main_02086C1C, and to sim_scan_command_slot_00 / vector2u8_slot_00;
 * stud_notice_event_slot_01 is its effect_free-and-return deleting twin at slot 01. */
void stud_notice_event_slot_00(void) {

}

void *scroll_display_sim_event_init(void *effect, M2C_UNK eventKind, u8 *playerRef) {
    M2C_UNK sim_event_base_init(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK scroll_display_sim_event_vtable;
    /* Initialise a scroll-display sim event: base-init it with the caller's event kind,
     * install the scroll-display vtable and copy the owning player-ref byte to +24.
     * NOTE (same execution): resource_collected_sim_event_init and the other sim-event
     * constructors share this base-init/replace-vtable/store-field skeleton with
     * different kinds, vtables and stored fields. */
    sim_event_base_init(effect, eventKind, 0, 0);
    M2C_FIELD(effect, M2C_UNK **, 0) = &scroll_display_sim_event_vtable;
    M2C_FIELD(effect, u8 *, SCROLL_DISPLAY_PLAYER_REF) = (u8) *playerRef;
    return effect;
}

/* Deleting destructor at the team sim event's vtable slot 1: frees the event with
 * effect_free and returns the event pointer unchanged.
 * NOTE (same execution): byte-identical to the other slot_01 destroy thunks
 * (unit_container_effect_delete, movie_vram_transfer_slot_01,
 * sim_scan_command_destroy); the slot 00 twin is the empty non-deleting destructor. */
s32 team_sim_event_destroy(s32 event) {
    effect_free();
    return event;
}

/* Non-deleting destructor (team sim-event vtable slot 00): the team sim event owns
 * no resources for this hook to release, so it does nothing and returns.
 * SAME EXECUTION: byte-identical to map_changed_sim_event_slot_00,
 * terrain_tile_sim_event_slot_00 and simulation_paused_sim_event_slot_00 in this
 * file and to every empty sim-event slot-00 destructor; team_sim_event_destroy is
 * its effect_free-and-return deleting twin at slot 01. */
void team_sim_event_slot_00(void) {

}

/* Caches the team sim event screen's skirmish-init (kind 13) and simulation-cleanup
 * (kind 15) menu handles.  NOTE (same execution): catalog_blueprint_register_menus and
 * pathfind_context_register_menus register the same pair of menu kinds through one
 * callback each, with their own handle holders and registration ids. */
void team_sim_event_register_menus(void) {
    extern M2C_UNK g_team_sim_event_file_context;
    extern M2C_UNK g_team_sim_event_menus;
    extern void team_sim_event_menu_handler(void *, void *);

    M2C_FIELD(&g_team_sim_event_menus, s32 *, TEAM_SIM_MENU_INIT_ENTRY) = create_menu_entry(GetTextBuffer(), TEAM_SIM_MENU_EVT_INIT, &team_sim_event_menu_handler, 0, &g_team_sim_event_file_context, TEAM_SIM_MENU_REG_INIT);
    M2C_FIELD(&g_team_sim_event_menus, s32 *, TEAM_SIM_MENU_CLEANUP_ENTRY) = create_menu_entry(GetTextBuffer(), TEAM_SIM_MENU_EVT_CLEANUP, &team_sim_event_menu_handler, 0, &g_team_sim_event_file_context, TEAM_SIM_MENU_REG_CLEANUP);
}

/* Bare tail-call alias of sim_active_simulation_set_running: mark the active
 * skirmish simulation as running. NOTE (same execution): get_current_ref,
 * get_current_query_pair and current_query_ref_pair are the same kind of
 * argument-forwarding tail-call thunk. */
void sim_active_simulation_set_running_thunk(void) {
    M2C_UNK sim_active_simulation_set_running();
    sim_active_simulation_set_running();
}

s32 rng_get_frame_counter(void) {
    /* Return the frame clock kept in the active RNG/simulation context at
     * +RNG_FRAME_COUNTER. NOTE (same execution): no byte-identical twin is
     * known; callers read this same field for frame-timing checks. */
    void *rng_get_context();
    return M2C_FIELD(rng_get_context(), s32 *, RNG_FRAME_COUNTER);
}

void team_sim_event_handle_command(void *event) {
    s32 text_line_effect_create(M2C_UNK);
    void team_sim_event_skirmish_init(void *);
    s32 command;
    s32 textBuffer;

    /* Handle the team sim screen's kind-13 menu event: command 2 builds the skirmish
     * simulation and then queues a text line, command 15 only queues the text line.
     * NOTE (same execution): the GetTextBuffer / text_line_effect_create / AddText
     * tail is shared with the other UI window handlers. */
    command = M2C_FIELD(event, s32 *, UI_WINDOW_CMD_OFFSET);
    switch (command) { /* irregular */
    case TEAM_SIM_CMD_SKIRMISH_INIT:
        team_sim_event_skirmish_init(event);
        textBuffer = GetTextBuffer();
        AddText(textBuffer, text_line_effect_create(0));
        return;
    case TEAM_SIM_CMD_TEXT:
        textBuffer = GetTextBuffer();
        AddText(textBuffer, text_line_effect_create(0));
        return;
    }
}

/*
 * Handles the kind-15 team-sim cleanup event: when its MENU_EVT_SELECT_SUBCODE at
 * +24 is TEAM_SIM_CLEANUP_DESTROY, tears down the active skirmish simulation and
 * queues the idle line; any other subcode is a no-op.
 * NOTE (same execution): the AddText(GetTextBuffer(), idle_line_text_effect_create())
 * tail is shared with the other message-window close handlers (score screen, query
 * result, retry result); no byte-identical whole-function twin is known.
 */
void team_sim_event_menu_cleanup(void *event) {
    s32 GetTextBuffer();
    M2C_UNK AddText(s32, s32);
    s32 idle_line_text_effect_create();
    M2C_UNK sim_active_simulation_destroy();
    s32 textBuffer;

    if (M2C_FIELD(event, s32 *, MENU_EVT_SELECT_SUBCODE) != TEAM_SIM_CLEANUP_DESTROY) {
        return;
    }
    sim_active_simulation_destroy();
    textBuffer = GetTextBuffer();
    AddText(textBuffer, idle_line_text_effect_create());
}

/* Tail-call forwarder for the item team-colour lookup: passes the process-wide
 * team ref list g_item_ref_list and itemRefId to sim_dir_effect_find_team_ref_for_id,
 * which returns a pointer to the owning team's ref/colour byte (callers dereference
 * the r0 result). NOTE (same execution): get_item_team_ref_color_unfiltered, collect_player_item_refs
 * and get_pos_tile_type are the same global-plus-argument tail-call forwarder with
 * only the callee changed. */
void get_item_team_ref_color(M2C_UNK itemRefId) {
    M2C_UNK sim_dir_effect_find_team_ref_for_id(s32, M2C_UNK);
    extern s32 g_item_ref_list;
    sim_dir_effect_find_team_ref_for_id(g_item_ref_list, itemRefId);
}

void get_item_team_ref_color_unfiltered(M2C_UNK itemRefId) {
    M2C_UNK sim_dir_effect_find_team_ref_for_id_unfiltered(s32, M2C_UNK);
    extern s32 g_item_ref_list;

    /* Tail-call forwarder: resolve itemRefId against the process-wide g_item_ref_list with
     * the unfiltered finder (r0 holds the owning team's ref byte). NOTE (same execution):
     * get_item_team_ref_color, collect_player_item_refs and get_pos_tile_type are the same
     * global-plus-argument tail-call forwarder with only the callee changed. */
    sim_dir_effect_find_team_ref_for_id_unfiltered(g_item_ref_list, itemRefId);
}

/* Resolve the other team from the direction-effect query ref in teamRef (left in r0
 * for the no-argument call) and append every unit of category to outList; when no
 * team resolves, clear outList instead. NOTE (same execution): get_other_team_state
 * is a bare tail-call alias of sim_dir_effect_get, so the resolve here executes
 * exactly like sim_dir_effect_get(teamRef); this wrapper has no byte-identical twin. */
void dir_effect_query_collect_category_units(M2C_UNK teamRef, M2C_UNK category, M2C_UNK outList) {
    M2C_UNK team_collect_units_of_category(s32, M2C_UNK, M2C_UNK);
    s32 get_other_team_state();
    M2C_UNK gfx_list_clear(M2C_UNK);
    s32 team;

    team = get_other_team_state();
    if (team != 0) {
        team_collect_units_of_category(team, category, outList);
        return;
    }
    gfx_list_clear(outList);
}

/* Sum the resource value of selected units within radius tiles of a board position:
 * forward the query to sum_resources_in_query_box on the global field manager, passing
 * resourceKind as the kind-byte filter, and write the total through outSum.
 * NOTE (same execution): field_query_collect_refs and func_02088220 are other thin
 * g_field_manager query wrappers with this call skeleton; no byte-identical twin is known. */
void field_query_resource_sum(u8 *queryPos, s32 radius, s32 *outSum, u8 *resourceKind) {
    s32 sum_resources_in_query_box(s32, void *, s32, void *);
    extern s32 g_field_manager;

    *outSum = sum_resources_in_query_box(g_field_manager, queryPos, radius, resourceKind);
}

/* Clears the entity ref list and keeps only refs whose selected units overlap the query
 * box spanned by two field-view points, expanded by one tile on each side; queryParam is
 * the entity-kind filter forwarded to the field query.
 * NOTE (same execution): field_query_resource_sum, field_query_collect_refs and func_02088220 are thin
 * g_field_manager query wrappers with the same call skeleton; no byte-identical twin. */
void field_clear_refs_outside_view_point_box(M2C_UNK refList, const FieldViewPoint *loPos,
                                             const FieldViewPoint *hiPos, s32 queryParam) {
    extern s32 g_field_manager;

    field_clear_refs_outside_query_box(g_field_manager, refList, loPos->x, loPos->y,
                                       (s32)hiPos->x, (s32)hiPos->y, queryParam);
}

/* Alias: collect_positions_in_board_rect. Build a FieldTileRect from the origin
 * tile to the given far tile corner and collect the entity positions matching a
 * query filter into outPositions. The two leading arguments are passed by
 * callers but unused by this helper.
 * NOTE (same execution): the rect -> collect_positions_in_query_box skeleton is
 * shared with func_020882bc; no byte-identical twin of this routine is known. */
void func_02088220(M2C_UNK outPositions, M2C_UNK unusedA, M2C_UNK unusedB, M2C_UNK maxCol, u8 maxRow, s32 queryFilter, s32 queryParam) {
    extern s32 g_field_manager;
    FieldTileRect queryRect;
    ByteBoardPos minCorner;
    ByteBoardPos maxCorner;

    init_byte_board_pos(&minCorner);
    init_byte_board_pos(&maxCorner, maxCol, maxRow);
    field_tile_rect_init_corners(&queryRect, &minCorner, &maxCorner);
    collect_positions_in_query_box(g_field_manager, outPositions, &queryRect, queryFilter, queryParam);
}

/* Thin wrapper on the global field manager: collect into outPositions the entity
 * refs matching queryKind/queryParam in the tiles within radius of centerPos.
 * NOTE (same execution): field_query_resource_sum and func_02088220 are other thin
 * g_field_manager query wrappers with this call skeleton; no byte-identical twin. */
void field_query_collect_refs(M2C_UNK outPositions, M2C_UNK centerPos, M2C_UNK radius, s32 queryKind, s32 queryParam) {
    M2C_UNK collect_positions_in_radius(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    extern s32 g_field_manager;
    collect_positions_in_radius(g_field_manager, outPositions, centerPos, radius, queryKind, queryParam);
}

void func_020882bc(void *out_positions, u8 *min_corner, u8 *max_corner) {
    M2C_UNK collect_sim_effect_refs_in_rect(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK collect_positions_in_query_box(s32, M2C_UNK, void *, u8 *, s32);
    s32 get_query_param_pair(void);
    M2C_UNK field_tile_rect_init_corners(void *, M2C_UNK, void *);
    extern u8 g_entity_query_filter;
    extern s32 g_field_manager;
    FieldTileRect query_rect;
    u8 query_kind;
    s32 field_manager;

    /* Build a FieldTileRect from the two byte-board-position corners, gather the unit
     * positions matching the entity query filter into out_positions, then append the
     * global sim-effect refs that lie inside the same rectangle.
     * NOTE (same execution): no byte-identical twin for the whole two-pass routine;
     * each pass is one of the collect_positions_in_query_box /
     * collect_sim_effect_refs_in_rect helpers. */
    field_tile_rect_init_corners(&query_rect, min_corner, max_corner);
    query_kind = g_entity_query_filter;
    field_manager = g_field_manager;
    collect_positions_in_query_box(field_manager, out_positions, &query_rect, &query_kind, get_query_param_pair());
    collect_sim_effect_refs_in_rect(out_positions, min_corner, max_corner);
}

/* Returns the SIM_ENT_UNIT_CATEGORY byte of the ordinary unit at the queried board
 * position, or -1 when no such unit is there. NOTE (same execution):
 * queried_unit_has_category_b resolves the same queried unit and reads the same
 * (+352 -> +8 -> +92) category chain, but compares it against category B. */
s32 get_queried_unit_category(void) {
    void *get_entity_at_queried_pos(void);
    void *unit;

    unit = get_entity_at_queried_pos();
    if (unit != NULL) {
        return M2C_FIELD(M2C_FIELD(M2C_FIELD(unit, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY);
    }
    return -1;
}

/* Bare tail-call alias of sim_all_active_dirs_clear: jump straight to the live
 * simulation's active-direction clear check with the same arguments.
 * NOTE (same execution): this thunk executes exactly like sim_all_active_dirs_clear
 * (and like field_manager_create_alias, the field_manager_create alias just below it here). */
void sim_active_dirs_all_clear(void) {
    s32 sim_all_active_dirs_clear();
    sim_all_active_dirs_clear();
}

/* Bare tail-call alias of field_manager_create: jumps straight to the field-manager
 * constructor and does exactly the same work. NOTE (same execution): this thunk
 * executes exactly like field_manager_create and like sim_active_dirs_all_clear,
 * the sibling tail-call alias just above it. */
void field_manager_create_alias(void) {
    void field_manager_create(void);
    field_manager_create();
}

void team_sim_event_menu_handler(void *manager, void *event) {
    /* Routes a team-sim menu event by the kind stored at +12: kind 13 starts the skirmish
     * simulation and queues its text line, kind 15 tears the simulation down and queues the
     * idle line. NOTE (same execution): catalog_blueprint_menu_handler, sim_team_event_dispatch
     * and the pathfinding menu dispatch (func_0208248c) read the same kind at +12 and switch
     * to their own handlers with this same skeleton. */
    s32 kind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (kind) {
    case TEAM_SIM_MENU_EVT_INIT:
        team_sim_event_handle_command(event);
        break;
    case TEAM_SIM_MENU_EVT_CLEANUP:
        team_sim_event_menu_cleanup(event);
        break;
    }
}

s32 register_event_listener(s32 eventKind, s32 handler, s32 context, s32 ownerTag, s32 sourceLine) {
    s32 create_menu_entry(s32 manager, s32 kind, s32 callback, s32 owner, s32 tag, s32 line);

    /* Registers an event listener on the active simulation's event manager: forwards the
     * caller's event kind, handler, context, owner tag and source-line tag to
     * create_menu_entry with the manager at rng_get_context() + SIM_OBJ_EVENT_MGR, and
     * returns the new listener handle. NOTE (same execution): the
     * create_menu_entry(rng_get_context() + SIM_OBJ_EVENT_MGR, ...) manager expression is
     * also used by sprite_category_menu_init (main_0204A070.c) and the collectable-item
     * menu registration (main_020587AC.c); the many create_menu_entry(GetTextBuffer(), ...)
     * sites reach the same callee with a UI text manager instead. */
    return create_menu_entry(rng_get_context() + SIM_OBJ_EVENT_MGR, eventKind, handler, context, ownerTag, sourceLine);
}

void ref_handle_mark_release_value(void *handleValue, ...) {
    M2C_UNK ref_handle_mark_release(void *);

    /* By-value thunk for ref_handle_mark_release: stages the passed-in handle value in a
     * temporary slot and passes that slot's address so the referenced object is flagged
     * for release. NOTE (same execution): ref_handle_mark_release is the by-reference twin
     * that works on a caller-owned slot directly; this wrapper differs only in that the
     * slot is a local temp, so clearing it has no external effect. */
    ref_handle_mark_release(&handleValue);
}

/* Fill outList with the player's item refs by forwarding to inventory_collect_player_refs
 * with the shared g_item_ref_list holder. NOTE (same execution): get_item_team_ref_color
 * and get_item_team_ref_color_unfiltered are the same bare tail-call wrapper over this global, differing only
 * in the callee. */
void collect_player_item_refs(M2C_UNK outList) {
    M2C_UNK inventory_collect_player_refs(s32, M2C_UNK);
    extern s32 g_item_ref_list;
    inventory_collect_player_refs(g_item_ref_list, outList);
}

/* Runs the occupancy-grid placement matcher for a bare catalog part (no entity):
 * writes the closest legal tile into outPos within maxDist of srcRef and reports
 * whether one was found; extraRadius widens the per-tile footprint probe.
 * NOTE (same execution): occ_grid_find_entity_location and
 * selected_unit_target_tile_match share this single-call delegation to
 * occ_grid_location_matcher_20718; no byte-identical whole-function twin exists. */
void occ_grid_find_bare_part_location(M2C_UNK srcRef, ByteBoardPos *outPos, s32 maxDist, s32 queryRef, u8 extraRadius) {
    extern s32 g_field_manager;
    occ_grid_location_matcher_20718(g_field_manager, 0, srcRef, outPos, maxDist, queryRef, 0, (s32) extraRadius, 0);
}

#pragma thumb on
/* Returns the shared 48-byte HUD context, the global that caches the HUD's
 * initialised flag, menu/listener handles and camera board-area rectangle.
 * SAME EXECUTION: every trivial global-address accessor, e.g. get_query_state
 * and get_game_settings_record, compiles to the same ldr/bx pair with only the
 * returned global differing. */
M2C_UNK *get_hud_context(void) {
    extern M2C_UNK g_hud_context;

    return &g_hud_context;
}

/* Static initializer for the global HUD context: zeroes the init flag, menu handles
 * and cached listener handles, constructs the three cached vector2u8 board positions,
 * and clears the cached-area valid flag, then returns ctx.
 * NOTE (same execution): weapon_menu_sub_ctor, user_action_query_init and dialog_init
 * share the zero-words / init-subobjects / return-self skeleton; the field layout is
 * HUD-specific. */
void *hud_context_zero_init(void *ctx) {
    M2C_UNK vector2u8_init(void *);
    M2C_FIELD(ctx, s32 *, HUD_CTX_STATE) = 0;
    M2C_FIELD(ctx, s32 *, HUD_CTX_ICON_LIST_MENU) = 0;
    M2C_FIELD(ctx, s32 *, HUD_CTX_CLEANUP_MENU) = 0;
    M2C_FIELD(ctx, s32 *, HUD_CTX_DIR_LISTENER) = 0;
    M2C_FIELD(ctx, s32 *, HUD_CTX_OTHER_LISTENER) = 0;
    vector2u8_init(ctx + HUD_CTX_AREA_MIN_POS);
    vector2u8_init(ctx + HUD_CTX_AREA_MAX_POS);
    vector2u8_init(ctx + HUD_CTX_AREA_CAM_POS);
    M2C_FIELD(ctx, s8 *, HUD_AREA_VALID) = 0;
    return ctx;
}

/* No-op destructor registered as the HUD context's cleanup handler: the HUD context
 * owns no resources of its own, so teardown leaves it to its owners.
 * SAME EXECUTION: an empty body; it is the trivial twin of the other no-op slot_00
 * destructors such as vector2u8_slot_00. */
void hud_context_noop_dtor(void) {
}

#pragma thumb on
#pragma opt_common_subs off
/* Set up the HUD context on first use: create the timed refresh and per-frame
 * update tasks and register the icon-list and cleanup menu entries. NOTE (same
 * execution): no byte-identical twin; the init guard and effect_task_create /
 * create_menu_entry shape is shared with other screen initializers, but the
 * task kinds, menu kinds and callback here are HUD-specific. */
void hud_context_init(void *ctx) {
    M2C_UNK effect_task_create(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK *, void *, s32);
    s32 GetTextBuffer(void);
    extern M2C_UNK g_hud_icon_owner;
    extern M2C_UNK g_effect_task_mgr;
    extern M2C_UNK hud_context_event_handler;
    extern M2C_UNK hud_update_task;
    extern M2C_UNK hud_revert_other_team_icon_task;
    s32 *p = (s32 *)ctx;

    if (M2C_FIELD(p, s32 *, HUD_CTX_STATE) == 0) {
        M2C_FIELD(p, s32 *, HUD_CTX_STATE) = 0;
        effect_task_create(&g_effect_task_mgr, &g_hud_icon_owner, HUD_TASK_KIND_PERIODIC, &hud_revert_other_team_icon_task, p, 0);
        effect_task_create(&g_effect_task_mgr, &g_hud_icon_owner, HUD_TASK_KIND_UPDATE, &hud_update_task, p, 0);
        {
            s32 r0 = GetTextBuffer();
            M2C_FIELD(p, s32 *, HUD_CTX_ICON_LIST_MENU) = create_menu_entry(r0, HUD_MENU_EVT_ICON_LIST, (s32)&hud_context_event_handler, (s32)p, (s32)&g_hud_icon_owner, HUD_MENU_REG_ICON_LIST);
        }
        {
            s32 r0 = GetTextBuffer();
            M2C_FIELD(p, s32 *, HUD_CTX_CLEANUP_MENU) = create_menu_entry(r0, HUD_MENU_EVT_CLEANUP, (s32)&hud_context_event_handler, (s32)p, (s32)&g_hud_icon_owner, HUD_MENU_REG_CLEANUP);
        }
        M2C_FIELD(p, s32 *, HUD_CTX_STATE) = 1;
    }
}
s32 hud_icon_load_finalize(s32 *progress) {
    s32 hud_item_icon_preload(s32);
    void hud_icon_batch_commit(void);
    s32 hud_item_object_preload(s32);
    void hud_set_mode(void *, void *);
    /* Final stage of the HUD icon-load session: preload the item icon and the
     * standard-mode object, committing the archive heap between the two, then
     * select the standard HUD mode and report the finished stage (2) through
     * progress. NOTE (same execution): hud_icon_load_session_begin and
     * hud_icon_load_session_run drive the earlier stages of the same load session with the
     * same preload/commit skeleton; no byte-identical whole-function twin. */
    hud_item_icon_preload(0);
    hud_icon_batch_commit();
    hud_item_object_preload(0);
    hud_icon_batch_commit();
    hud_set_mode(progress, (void *)HUD_MODE_STANDARD);
    *progress = 2;
    return 2;
}
void hud_icon_load_session_run(s32 *progress) {
    M2C_UNK hud_icon_load_finalize(s32 *);
    M2C_UNK hud_icon_load_session_reset();
    M2C_UNK hud_icon_load_session_begin();
    /* Drives the three-stage HUD icon load session: resets state, reports stage 0,
     * begins the load, reports stage 1, then finalizes (which reports stage 2).
     * NOTE (same execution): the reset, begin and finalize helpers perform the
     * individual stages; this function only sequences them and publishes the
     * current stage through progress. */
    hud_icon_load_session_reset();
    *progress = 0;
    hud_icon_load_session_begin();
    *progress = 1;
    hud_icon_load_finalize(progress);
}

#pragma thumb on
/* HUD context menu/listener dispatcher: reads the event kind at +12 and routes the
 * icon-list build, menu cleanup and the two selection listeners to their handlers.
 * NOTE (same execution): world_view_top_screen_event_handler and the other menu
 * dispatchers share the same switch-on-kind shape, with different kinds and callees. */
void hud_context_event_handler(void *hud, void *event) {
    void Hud_BuildUnitIconList();
    void hud_cleanup_menu_event_handler(M2C_UNK, void *);
    void hud_dir_effect_selection_event_handler();
    void hud_other_team_selection_event_handler();
    s32 eventKind;

    eventKind = M2C_FIELD(event, s32 *, MENU_EVT_KIND_OFFSET);
    switch (eventKind) {
    case HUD_MENU_EVT_ICON_LIST:
        Hud_BuildUnitIconList();
        return;
    case HUD_MENU_EVT_CLEANUP:
        hud_cleanup_menu_event_handler((M2C_UNK)hud, event);
        return;
    case HUD_EVT_DIR_EFFECT_SELECTION:
        hud_dir_effect_selection_event_handler();
        return;
    case HUD_EVT_OTHER_TEAM_SELECTION:
        hud_other_team_selection_event_handler();
        return;
    }
}

#pragma thumb on
/* Handles event 22 for the HUD icon window: registers the primary/secondary
 * icon sets, then walks all four unit groups and their members, mapping each
 * unit and its types to a HUD icon id (registering it, or inserting a
 * placeholder when the icon is unavailable) before finalizing the selection.
 * Note: Hud_GetUnitIcon / Hud_GetUnitIconAlt and Hud_GetUnitIconById / Hud_GetUnitIconByIdAlt
 * are paired helpers with the same execution, differing only in their tables. */
void Hud_BuildUnitIconList(void *hud, void *event) {
    extern M2C_UNK g_hud_icon_owner;
    s32 hud_item_icon_preload(s32);
    s32 hud_item_object_preload(s32);
    void hud_icon_batch_commit(void);
    M2C_UNK hud_icon_load_session_reset();
    M2C_UNK hud_icon_load_session_begin();
    void effect_arena_record_free_stats(s32);
    void *catalog_event_slot_blueprint_ref(void *, s32);
    s32 unit_group_count_members(void *);
    void *unit_group_get_member_at_index(void *, s32);
    s32 Hud_GetUnitIcon(void *, void *);
    s32 Hud_GetUnitIconAlt(void *, void *);
    s32 Hud_GetUnitIconById(void *, s32);
    s32 Hud_GetUnitIconByIdAlt(void *, s32);
    void array_u8_init(void *, s32);
    void unit_info_collect_kinds(void *, void *);
    void byte_vector_dtor(void *);
    s32 GetTextBuffer(void);
    s32 text_line_effect_create(s32);
    M2C_UNK AddText(s32, s32);
    void *get_query_state(void);
    void *mission_get_active_param_blueprint_list(void);
    s32 group_blueprint_get_faction_group_id(void);
    s32 func_0200239c(void *);
    void hud_set_mode(void *, void *);
    M2C_UNK hud_set_icon_index(M2C_UNK, M2C_UNK);
    M2C_UNK hud_refresh_unit_icons(M2C_UNK);
    s32 groupIdx;
    void *group;
    s32 groupCount, unitIdx, typeIdx, value, choice;
    void *unit, *focusUnit;
    struct { s32 unk; u8 *data; s32 count; s32 rest[3]; } typeList;
    if (M2C_FIELD(event, s32 *, 260) == 22) {
        if (M2C_FIELD(hud, s32 *, 12) == 0)
            M2C_FIELD(hud, s32 *, 12) = register_event_listener(57, (s32)hud_context_event_handler, (s32)hud, (s32)&g_hud_icon_owner, 186);
        if (M2C_FIELD(hud, s32 *, 16) == 0)
            M2C_FIELD(hud, s32 *, 16) = register_event_listener(54, (s32)hud_context_event_handler, (s32)hud, (s32)&g_hud_icon_owner, 197);
        hud_icon_load_session_reset();
        M2C_FIELD(hud, s32 *, 0) = 0;
        hud_icon_load_session_begin();
        M2C_FIELD(hud, s32 *, 0) = 1;
        hud_icon_batch_commit();
        if (!hud_item_icon_preload(0)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_icon_preload(1)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_object_preload(0)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        for (groupIdx = 0; groupIdx < 4; groupIdx++) {
            group = catalog_event_slot_blueprint_ref(event, groupIdx);
            if (!group) break;
            groupCount = unit_group_count_members(group);
            for (unitIdx = 0; unitIdx < groupCount; unitIdx++) {
                unit = unit_group_get_member_at_index(group, unitIdx);
                value = Hud_GetUnitIcon(hud, unit);
                if (value != 65535) {
                    if (!hud_item_icon_preload(value)) effect_arena_record_free_stats(3);
                    hud_icon_batch_commit();
                }
                value = Hud_GetUnitIconAlt(hud, unit);
                if (value != 65535) {
                    if (!hud_item_object_preload(value)) effect_arena_record_free_stats(3);
                    hud_icon_batch_commit();
                }
                if (M2C_FIELD(M2C_FIELD(unit, void **, 8), u8 *, 92) == 0) {
                    array_u8_init(&typeList, 1);
                    unit_info_collect_kinds(unit, &typeList);
                    for (typeIdx = 0; typeIdx < typeList.count; typeIdx++) {
                        value = typeList.data[typeIdx];
                        choice = Hud_GetUnitIconById(hud, value);
                        if (choice != 65535) {
                            if (!hud_item_icon_preload(choice)) effect_arena_record_free_stats(3);
                            hud_icon_batch_commit();
                        }
                        choice = Hud_GetUnitIconByIdAlt(hud, value);
                        if (choice != 65535) {
                            if (!hud_item_object_preload(choice)) effect_arena_record_free_stats(3);
                            hud_icon_batch_commit();
                        }
                    }
                    byte_vector_dtor(&typeList);
                }
            }
        }
        if (!hud_item_icon_preload(201)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_object_preload(184)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_icon_preload(202)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_object_preload(185)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_object_preload(1)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_icon_preload(216)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        if (!hud_item_object_preload(199)) effect_arena_record_free_stats(3);
        hud_icon_batch_commit();
        M2C_FIELD(hud, s32 *, 0) = 2;
        value = GetTextBuffer();
        AddText(value, text_line_effect_create(0));
        get_query_state();
        focusUnit = mission_get_active_param_blueprint_list();
        value = group_blueprint_get_faction_group_id();
        if (func_0200239c(focusUnit)) value = M2C_FIELD(focusUnit, u8 *, 49);
        choice = 6;
        switch (value) {
        case 124: choice = 0; break;
        case 125: choice = 1; break;
        case 126: choice = 2; break;
        case 127: choice = 3; break;
        case 128: choice = 4; break;
        case 129: choice = 5; break;
        }
        hud_set_mode(hud, (void *)choice);
        hud_set_icon_index((M2C_UNK)hud, 1);
        hud_refresh_unit_icons((M2C_UNK)hud);
        M2C_FIELD(hud, u8 *, 44) = 0;
    }
}
void hud_release_cached_listeners(void *hud) {
    M2C_UNK ref_handle_mark_release(void *);
    /* Release the two cached HUD sim-event listeners: for each non-null handle, mark the
     * ref handle for release and then clear its slot. NOTE (same execution):
     * release_cached_event_listeners, item_detail_view_clear_widgets and
     * world_view_release_query_handles run this identical mark-then-zero skeleton with
     * different field offsets. */
    if (M2C_FIELD(hud, s32 *, HUD_CTX_DIR_LISTENER) != 0) {
        ref_handle_mark_release(hud + HUD_CTX_DIR_LISTENER);
        M2C_FIELD(hud, s32 *, HUD_CTX_DIR_LISTENER) = 0;
    }
    if (M2C_FIELD(hud, s32 *, HUD_CTX_OTHER_LISTENER) != 0) {
        ref_handle_mark_release(hud + HUD_CTX_OTHER_LISTENER);
        M2C_FIELD(hud, s32 *, HUD_CTX_OTHER_LISTENER) = 0;
    }
}

/* On the HUD's kind-15 cleanup event, release the cached direction/other-team listener
 * handles only when the event carries no queried entity (its +24 query word is zero).
 * NOTE (same execution): world_view_top_screen_cleanup_handler, world_view_selection_cleanup_handler,
 * world_view_screen_cleanup_handler and collect_marked_units_objective_release_listener run the same load-test-call
 * shape with their own release helper. */
void hud_cleanup_menu_event_handler(M2C_UNK hud, void *event) {

    if (M2C_FIELD(event, s32 *, HUD_MENU_EVT_QUERY_POS) == 0) {
        hud_release_cached_listeners(hud);
    }
}

M2C_UNK hud_request_graphic(M2C_UNK arg0, M2C_UNK arg1);
M2C_UNK hud_refresh_unit_icons(M2C_UNK arg0);
M2C_UNK hud_set_icon_index(M2C_UNK arg0, M2C_UNK arg1);

void hud_dir_effect_selection_event_handler(int, int);
#pragma thumb on
void hud_dir_effect_selection_event_handler(int hud, int eventKey) {
    s32 sim_team_get_id(void *);
    void *sim_dir_effect_get(s32);
    void *get_query_state(void);
    M2C_UNK hud_request_graphic(M2C_UNK, M2C_UNK);
    M2C_UNK hud_refresh_unit_icons(M2C_UNK);
    M2C_UNK hud_set_icon_index(M2C_UNK, M2C_UNK);
    void *dirEffect;
    s32 queryTeamId;
    s32 effectTeamId;
    u32 selectionState;

    /* On a direction-selection event for the current query team, look up that team's
     * direction effect and map its selection state to a HUD icon index, then request
     * and refresh the icon graphic. Other teams and idle effects do nothing.
     * NOTE (same execution): no byte-for-byte twin. hud_other_team_selection_event_handler shares the query-team
     * check and the graphic/icon/refresh trio but reads the other team's state and
     * always selects icon 2, so its execution differs. */
    dirEffect = sim_dir_effect_get(eventKey + DIR_EFFECT_EVENT_KEY_OFF);
    if (dirEffect != NULL) {
        queryTeamId = *(s32 *)((u8 *)get_query_state() + QUERY_STATE_TEAM_KEY);
        effectTeamId = sim_team_get_id(dirEffect);
        if (effectTeamId == queryTeamId) {
            selectionState = *(u32 *)((u8 *)dirEffect + DIR_EFFECT_SELECTION_STATE);
            if (selectionState != 0) {
                switch (selectionState) {
                case 1:
                case 3:
                    hud_request_graphic(hud, 0);
                    hud_set_icon_index(hud, HUD_DIR_ICON_OTHER);
                    hud_refresh_unit_icons(hud);
                    break;
                case DIR_EFFECT_SELECTION_CHOSEN:
                    hud_request_graphic(hud, 0);
                    hud_set_icon_index(hud, HUD_DIR_ICON_CHOSEN);
                    hud_refresh_unit_icons(hud);
                    break;
                case DIR_EFFECT_SELECTION_ACTIVE:
                    hud_request_graphic(hud, 0);
                    hud_set_icon_index(hud, HUD_DIR_ICON_ACTIVE);
                    hud_refresh_unit_icons(hud);
                    break;
                case 0:
                default:
                    break;
                }
            }
        }
    }
}
void hud_other_team_selection_event_handler(void *hud, void *event) {
    s32 sim_team_get_id(void *);
    void get_selected_unit_resource(void *);
    s32 get_other_team_state();
    s32 rng_get_frame_counter(void);
    M2C_UNK hud_request_graphic(M2C_UNK, M2C_UNK);
    M2C_UNK hud_refresh_unit_icons(M2C_UNK);
    M2C_UNK hud_set_icon_index(M2C_UNK, M2C_UNK);
    void *get_query_state(void);
    extern s32 g_hud_selection_icon_state;
    extern s32 g_hud_other_team_select_frame;
    GridPos queryPair;
    void *otherTeamState;
    s32 queryTeamId;
    s32 otherTeamId;

    /* Handles HUD event 54: re-resolve the selected unit from the event's query pair
     * at DIR_EFFECT_EVENT_KEY_OFF, then, when the other team's state belongs to the
     * queried team, stamp the selection frame and (while the icon state is
     * HUD_ICON_STATE_OTHER_TEAM) request graphic 0, select HUD_OTHER_TEAM_ICON and
     * refresh the unit icons.
     * NOTE (same execution): no byte-identical twin. hud_request_graphic and
     * hud_set_icon_index are the same one-argument tail-call forwarder skeleton;
     * this handler shares the query-team gate and the graphic/icon/refresh trio
     * with hud_dir_effect_selection_event_handler, which instead derives its icon
     * index from the direction effect's selection state, so the two differ. */
    queryPair = *(GridPos *)((u8 *)event + DIR_EFFECT_EVENT_KEY_OFF);
    get_selected_unit_resource(&queryPair);
    otherTeamState = (void *)get_other_team_state();
    if (otherTeamState != NULL) {
        queryTeamId = *(s32 *)((u8 *)get_query_state() + QUERY_STATE_TEAM_KEY);
        otherTeamId = sim_team_get_id(otherTeamState);
        if (otherTeamId == queryTeamId) {
            g_hud_other_team_select_frame = rng_get_frame_counter();
            if (g_hud_selection_icon_state == HUD_ICON_STATE_OTHER_TEAM) {
                hud_request_graphic((M2C_UNK)hud, 0);
                hud_set_icon_index((M2C_UNK)hud, HUD_OTHER_TEAM_ICON);
                hud_refresh_unit_icons((M2C_UNK)hud);
            }
        }
    }
}
/* Forwards the requested fade-step count to hud_request_graphic_impl, ignoring the
 * HUD argument (the callee reads the global HUD state). NOTE (same execution):
 * hud_set_icon_index below is the same one-argument tail-call forwarder skeleton. */
s32 hud_request_graphic(s32 hud, s32 fadeSteps) {
    s32 hud_request_graphic_impl(s32);
    hud_request_graphic_impl(fadeSteps);
}
#pragma thumb on

/*
 * Rebuild the HUD unit-icon display: refresh the graphic selection and then
 * advance the playing slot, twice, so the second pass sees what the first
 * changed. The hud argument is ignored; both helpers use the global HUD state.
 * NOTE (same execution): no byte-identical twin; mission_get_active_param_blueprint_list has the same
 * two-call forwarder shape but dispatches different callees.
 */
M2C_UNK hud_refresh_unit_icons(M2C_UNK hud) {
    M2C_UNK hud_refresh();
    M2C_UNK hud_switch_graphic_slot();
    hud_refresh();
    hud_switch_graphic_slot();
}

void Hud_SetMode(void *);
/* Forwards the mode id to Hud_SetMode, ignoring the HUD argument (the callee uses the
 * global HUD state; Hud_SetMode lives in main_02088A18). NOTE (same execution):
 * hud_request_graphic and hud_set_icon_index are the same two-argument tail-call
 * forwarder with this ldr/mov/bx skeleton, differing only in the callee. */
void hud_set_mode(void *hud, void *mode) {
    void Hud_SetMode(void *);
    Hud_SetMode(mode);
}

/* Forwards iconIndex to hud_set_index, ignoring the unused HUD argument: the callee
 * writes the icon index in the global HUD state. NOTE (same execution): this is the
 * same one-argument tail-call forwarder skeleton as hud_request_graphic above; only
 * the destination callee differs. */
s32 hud_set_icon_index(s32 hud, s32 iconIndex) {
    s32 hud_set_index(s32);
    hud_set_index(iconIndex);
}

/* Request icon-sound playback for a HUD slot/value pair, but only once the HUD
 * state's screen word has reached HUD_SCREEN_GRAPHIC; earlier writes are ignored.
 * NOTE (same execution): no byte-identical twin; the similar HUD/settings handlers
 * guard a different field or compare against a different threshold. */
void Hud_SetGraphic(s32 *hudState, M2C_UNK iconSlot, M2C_UNK iconValue) {
    M2C_UNK hud_icon_sound_request(M2C_UNK, M2C_UNK);
    if ((s32) *hudState >= HUD_SCREEN_GRAPHIC) {
        hud_icon_sound_request(iconSlot, iconValue);
    }
}

#pragma thumb on
/* Per-frame HUD update task registered by hud_context_init (HUD_TASK_KIND_UPDATE):
   tail-calls hud_update, which advances the graphic playback and clears the icon
   dirty-flag grid. NOTE (same execution): hud_set_mode, hud_request_graphic and
   hud_set_icon_index are the same tail-call thunk skeleton with another callee. */
void hud_update_task(void) {
    void hud_update(void);
    hud_update();
}
/* Periodic HUD task: once the other-team icon has been pending revert for more
 * than HUD_OTHER_TEAM_ICON_TIMEOUT_FRAMES, restore the active-player graphic and
 * icon index and refresh the icon list. NOTE (same execution):
 * hud_other_team_selection_event_handler stamps g_hud_other_team_select_frame and
 * installs the other-team icon; this is its timed counterpart. */
void hud_revert_other_team_icon_task(void) {
    M2C_UNK hud_set_index(M2C_UNK);
    M2C_UNK hud_request_graphic_impl(M2C_UNK);
    extern s32 g_hud_selection_icon_state;
    extern s32 g_hud_other_team_select_frame;
    s32 elapsedFrames;

    if (rng_get_context() != 0) {
        elapsedFrames = rng_get_frame_counter() - g_hud_other_team_select_frame;
        if ((g_hud_selection_icon_state == HUD_ICON_STATE_REVERT) && (elapsedFrames > HUD_OTHER_TEAM_ICON_TIMEOUT_FRAMES)) {
            hud_request_graphic_impl(0);
            hud_set_index(HUD_ICON_INDEX_ACTIVE_PLAYER);
            hud_refresh();
            hud_switch_graphic_slot();
        }
    }
}

/* Map a unit type to its HUD palette group: types within the first band range are
 * split into groups of 20, anything else yields the no-group sentinel so the caller
 * falls back to its explicit type-to-icon table. The owner argument is unused.
 * NOTE (same execution): no byte-identical twin of this mapping is known. */
s32 Hud_GetUnitPaletteIndex(M2C_UNK owner, u32 unitType) {
    u64 s32_divmod(u32, M2C_UNK);
    s32 paletteGroup;
    paletteGroup = HUD_UNIT_PALETTE_GROUP_NONE;
    if (unitType > HUD_UNIT_TYPE_MAX) {
        return HUD_UNIT_PALETTE_GROUP_NONE;
    }
    if (unitType <= HUD_UNIT_PALETTE_BAND_MAX) {
        paletteGroup = (s32)(s32_divmod(unitType, HUD_UNIT_PALETTE_BAND_SIZE) >> 32);
    }
    return paletteGroup;
}

