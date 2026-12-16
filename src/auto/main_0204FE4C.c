/* 31 functions from 0x0204FE4C to 0x0205079C (main), found by ds-decomp. */
/*
 * UI list/menu widget layer: text truncation and record-copy helpers for the
 * shared UI state (gGameSettingsState..gSettingsRecordsTagBytes), the base widget object
 * (vtable g_pair_widget_vtable) with its two constructors, the per-frame input/update
 * dispatcher widget_update, and a large set of small factory wrappers that
 * allocate the concrete widget classes from the shared factory tag
 * (g_action_factory_alloc_tag).
 */
#include "common.h"

#pragma cplusplus on
/* Vtable of the pair-list widget: slot 4 is the update check that decides
 * whether the widget still has a target to act on. */
class PairWidgetVtbl {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 f4(void *);
};
#pragma cplusplus reset

struct Pair {
    u8 x;
    u8 y;
};

/*
 * Copies the longest prefix of `text` that fits a 10-unit width budget into the
 * shared 11-byte UI text buffer (gUiTextBuffer), zeroing the buffer first and
 * stopping at a NUL or when the next UTF-8 character would not fit; character
 * widths come from utf8_char_len. NOTE (same execution): the 11-byte zeroing of
 * gUiTextBuffer is the same operation performed by settings_set_ui_text_flag.
 */
void text_truncate_to_width(void *text) {
    s32 utf8_char_len(u8 *);
    u8 *text_get_data(void *);
    void mem_fill_bytes(void *, s32, s32);
    void msl_memcpy(u8 *, void *, s32);
    extern u8 gUiTextBuffer;
    s32 remainingWidth = UI_TEXT_MAX_WIDTH;
    u8 *cursor;

    cursor = text_get_data(text);
    mem_fill_bytes(&gUiTextBuffer, 0, UI_TEXT_BUFFER_BYTES);
    if (cursor != 0) {
        goto check;
        do {
            remainingWidth -= utf8_char_len(cursor);
            cursor += utf8_char_len(cursor);
    check:
            if (*cursor == 0) {
                break;
            }
        } while (utf8_char_len(cursor) <= remainingWidth);

        remainingWidth = cursor - text_get_data(text);
        msl_memcpy(text_get_data(text), &gUiTextBuffer, remainingWidth);
    }
}

void customize_army_store_settings_record(s32 recordIndex, void *record) {
    extern ArmySettingsWordsHead gSettingsRecords;
    extern ArmySettingsWordsTail gSettingsRecordsWordsTail;
    extern u8 gSettingsRecordsFlagBytes;
    extern u8 gSettingsRecordsTagBytes;
    s32 offset = recordIndex * ARMY_SETTINGS_RECORD_SIZE;
    ArmySettingsRecord *src = (ArmySettingsRecord *)record;

    /* Copy one 20-byte saved settings record into the four adjacent global arrays.
     * NOTE (same execution): the record stride matches get_army_settings_record and
     * the layout is the one customize_army_apply_settings_record reads back. */
    *(ArmySettingsWordsHead *)((u8 *)&gSettingsRecords + offset) = src->head;
    *(ArmySettingsWordsTail *)((u8 *)&gSettingsRecordsWordsTail + offset) = src->tail;
    *((u8 *)&gSettingsRecordsFlagBytes + offset) = src->flag;
    *((u8 *)&gSettingsRecordsTagBytes + offset) = src->tag;
}

/* Copies the pause-menu item view's selection header into the shared game
 * settings: three flag/value bytes and the chosen item's 32-bit value.
 * NOTE (same execution): these are the same SETTINGS_VALUE_30/31/FLAG_32/
 * VALUE_34 fields that settings_save restores from the save bitstream. */
void game_settings_store_item_view_header(u8 *header) {
    extern M2C_UNK gGameSettingsState;
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_30) = header[0];
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_VALUE_31) = header[1];
    M2C_FIELD(&gGameSettingsState, u8 *, SETTINGS_FLAG_32) = header[2];
    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_34) = *(u32 *)(header + 4);
}

/*
 * Sets the player's spendable points (studs), the s16 held at
 * gGameSettingsState[SETTINGS_VALUE_4C]. NOTE (same execution): this is the store
 * counterpart of get_spendable_points' load of the same field, and mirrors the
 * set_total_play_seconds/get_total_play_seconds pair for the adjacent +80 word.
 */
void set_spendable_points(s16 points) {
    extern M2C_UNK gGameSettingsState;
    M2C_FIELD(&gGameSettingsState, s16 *, SETTINGS_VALUE_4C) = points;
}

/* Store the accumulated play time (seconds) in gGameSettingsState[SETTINGS_VALUE_50].
 * NOTE (same execution): set_spendable_points writes the adjacent u16 with the
 * same store pattern, and settings_save restores this same field from the save bitstream. */
void set_total_play_seconds(u32 seconds) {
    extern M2C_UNK gGameSettingsState;

    M2C_FIELD(&gGameSettingsState, u32 *, SETTINGS_VALUE_50) = seconds;
}

/*
 * Cleanup callback registered for the global sim-command bitset: forwards the
 * bitset to bit_array_dtor (the incoming pointer stays in r0 across the call)
 * and returns that same pointer. NOTE (same execution): unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and sim_action_base_effect_delete are the identical
 * pass-through destroy thunk with a different release helper.
 */
s32 sim_command_queue_dtor(s32 bitset) {
    M2C_UNK bit_array_dtor();
    bit_array_dtor();
    return bitset;
}

/*
 * Initialises the shared simulation-action base prefix: installs the list-item
 * vtable then g_sim_action_base_vtable, clears the intrusive next link, and
 * stores the pass-through word, action kind and two byte fields.
 * NOTE (same execution): func_0200a200 installs the same list-item/vtable opening
 * with the event-base vtable and a different field layout.
 */
void sim_action_base_construct(void *action, s32 baseParam, s32 kind, s32 byteParam) {
    extern void *g_list_item_vtable;
    extern void *g_sim_action_base_vtable;

    *(void **)action = &g_list_item_vtable;
    *(s32 *)((u8 *)action + SIM_ACTION_BASE_NEXT_OFF) = 0;
    *(void **)action = &g_sim_action_base_vtable;
    *(s32 *)((u8 *)action + SIM_ACTION_BASE_PARAM_OFF) = baseParam;
    *(s32 *)((u8 *)action + SIM_ACTION_BASE_KIND_OFF) = kind;
    *(s8 *)((u8 *)action + SIM_ACTION_BASE_BYTE_OFF) = byteParam;
    *(s8 *)((u8 *)action + SIM_ACTION_BASE_BYTE2_OFF) = 0;
}

/*
 * Likely name: Widget_Dispatch
 * Calls virtual slot 0 of the object at self+8, passing self as the third
 * argument (delegated update/render notification).
 */
#pragma optimization_level 2
/* Virtual dispatch thunk: call slot 0 of the vtable on the object held at self+8,
 * passing that object first, param second and self third (a delegated notification).
 * NOTE (same execution): func_02074714 dispatches the same vtable slot 0 with a
 * different object offset and two arguments; the saved incoming self in r2 here is
 * simply the third call argument. */
void sim_action_advance(void *self, M2C_UNK param) {
    (*(M2C_UNK (***)(void *, M2C_UNK, void *)) M2C_FIELD(self, void **, 8))[0](M2C_FIELD(self, void **, 8), param, self);
}
#pragma optimization_level reset
/*
 * Pass-through delete thunk for the sim_action_base class: releases the action
 * object with effect_free and returns that same pointer.
 * NOTE (same execution): unit_container_effect_delete, movie_vram_transfer_slot_01
 * and cxxabiv1_vmi_class_type_info_slot_00 are the identical pass-through
 * destroy thunk, differing only in the release helper they call.
 */
s32 sim_action_base_effect_delete(s32 action) {
    M2C_UNK effect_free();
    effect_free();
    return action;
}

/* Non-deleting destructor (vtable slot 00) of g_sim_action_base_vtable: the
 * shared simulation-action base owns no resources of its own, so this slot is an
 * intentional no-op. The deleting twin, slot 01, is sim_action_base_effect_delete,
 * which frees the action through effect_free before returning it.
 * NOTE (same execution): every empty void function reduces to this same bare
 * `bx lr`, e.g. sim_attack_action_slot_00, vram_transfer_functor_impl_slot_00,
 * vram_transfer_functor_impl_slot_02 and s_list_object_item_slot_00. */
void sim_action_base_slot_00(void) {
}

/* Allocates a follow-attack action for a combat command and initialises it with the
 * command's kind and target ref. NOTE (same execution): the allocate-then-construct
 * shape is shared with the other action factories in this file (e.g.
 * sim_create_fixed_attack_action and sim_create_projectile_spell_move_action); only
 * the allocation size, class id and constructor differ. */
void sim_create_follow_attack_action(M2C_UNK command, M2C_UNK kind, M2C_UNK queryRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void *widget_init_pair_from_args(void *, M2C_UNK, M2C_UNK, struct Pair *);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    /* Queue nothing when the action pool cannot supply a follow-attack object. */
    action = effect_alloc(SIM_FOLLOW_ATTACK_ACTION_SIZE, &g_action_factory_alloc_tag, SIM_FOLLOW_ATTACK_ACTION_ID);
    if (action == 0) {
        return;
    }
    widget_init_pair_from_args((void *)action, command, kind, (struct Pair *)queryRef);
}

/* Allocates a fixed attack-reaction action (class 65) from the shared factory tag
 * and builds its pair widget from the current input ref; the caller queues the
 * result with sim_enqueue_action.
 * NOTE (same execution): the allocate/null-check/construct body is byte-identical
 * to sim_create_follow_attack_action, sim_create_move_arc_projectile_action and
 * sim_create_direct_vector_attack_action; only the size, class id and constructor
 * differ. */
void sim_create_fixed_attack_action(M2C_UNK owner, M2C_UNK reactionId, M2C_UNK sourcePos) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void *widget_init_pair_from_input(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(FIXED_ATTACK_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, FIXED_ATTACK_ACTION_CLASS_ID);
    if (action == 0) {
        return;
    }
    widget_init_pair_from_input((void *)action, owner, reactionId, sourcePos);
}

/* Allocate a 28-byte class-74 widget action from the shared factory tag and construct
 * it with the caller's parent, byte parameter and target board tile; do nothing when
 * the allocation fails.
 * NOTE (same execution): the allocate-then-construct shape is shared with the other
 * action factories in this file (sim_create_follow_attack_action,
 * sim_create_fixed_attack_action, sim_create_move_arc_projectile_action); only the
 * size, class id and constructor differ. */
void sim_create_widget_class_74_action(M2C_UNK parent, M2C_UNK byteParam, M2C_UNK targetPos) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK widget_class_74_init(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(WIDGET_CLASS_74_ALLOC_SIZE, &g_action_factory_alloc_tag, WIDGET_CLASS_74_CLASS_ID);
    if (action == 0) {
        return;
    }
    widget_class_74_init(action, parent, byteParam, targetPos);
}

/*
 * Allocates the 76-byte construct-progress action (class id 84) for the selected
 * unit and, on success, initializes it with the caller's command, byte selector
 * and unit reference. NOTE (same execution): this allocate-null-check-construct
 * body is byte-identical to sim_create_produce_unit_action, sim_create_item_use_action
 * and the other action factories in this file; only the size, class id and
 * constructor differ.
 */
void sim_create_construct_selected_action(M2C_UNK baseParam, M2C_UNK byteParam, M2C_UNK unitRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK sim_construct_progress_action_init_selected(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(CONSTRUCT_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, SELECTED_UNIT_ACTION_CLASS_ID);
    if (action == 0) {
        return;
    }
    sim_construct_progress_action_init_selected(action, baseParam, byteParam, unitRef);
}

/*
 * Allocates a 76-byte produce-unit construct-progress action (class 100) from the
 * shared action factory tag, then on success runs its initializer with the caller's
 * base/state parameters and source/target refs.
 * NOTE (same execution): this allocate-then-construct shape is shared with the other
 * action/widget factory wrappers (e.g. sim_create_item_use_action, sim_create_load_action);
 * only the size, class id and constructor differ.
 */
void sim_create_produce_unit_action(M2C_UNK baseParam, M2C_UNK stateFlag, M2C_UNK sourceRef, M2C_UNK targetRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void sim_produce_unit_action_init(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(CONSTRUCT_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, PRODUCE_UNIT_ACTION_CLASS_ID);
    if (action == 0) {
        return;
    }
    sim_produce_unit_action_init(action, baseParam, stateFlag, sourceRef, targetRef);
}

/* Allocates the class-118 construct-progress action that plays an item-use
 * animation and initialises it with the item id, target ref and item-kind selector.
 * NOTE (same execution): this allocate-then-construct shape is shared with the
 * other action/widget factories; only the size, call-site id and constructor differ. */
void sim_create_item_use_action(M2C_UNK owner, M2C_UNK actionType, M2C_UNK itemId, M2C_UNK targetRef, u8 itemKind) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void sim_construct_progress_action_init_kind(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, u32);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(CONSTRUCT_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, ITEM_USE_ACTION_CLASS_ID);
    if (action == 0) {
        return;
    }
    sim_construct_progress_action_init_kind(action, owner, actionType, itemId, targetRef, itemKind);
}

/*
 * Allocates the 76-byte class-136 construct-progress action from the shared
 * action-factory tag and initializes it as the research/spawn-fx action: the
 * owner/type pair feeds the base init, the unit ref and source id go to the
 * constructor. NOTE (same execution): the allocate-then-construct shape is shared
 * with sim_create_item_use_action and the other class factories in this file;
 * only the size, class id and initializer differ.
 */
void sim_create_research_action(M2C_UNK owner, M2C_UNK actionType, M2C_UNK unitRef, M2C_UNK sourceRef) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void sim_construct_progress_action_init_spawn_fx(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(CONSTRUCT_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, RESEARCH_ACTION_CLASS_ID);
    if (action == 0) {
        return;
    }
    sim_construct_progress_action_init_spawn_fx(action, owner, actionType, unitRef, sourceRef);
}

/*
 * Allocates a 28-byte delay action (class 152) from the shared action-factory tag
 * and hands it to its initializer with the action id, frame count and repeat flag.
 * NOTE (same execution): the allocate-then-construct shape is shared with the other
 * class factories in this file (e.g. the class-185 factory that calls
 * sim_load_action_init); only the size, call-site id and constructor differ.
 */
void sim_create_delay_action(M2C_UNK owner, M2C_UNK actionId, M2C_UNK delayFrames, s32 repeat) {
    s32 action;
    extern M2C_UNK g_action_factory_alloc_tag;

    action = effect_alloc(DELAY_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, DELAY_ACTION_CLASS_ID);
    if (action == 0) return;
    sim_delay_action_init(action, owner, actionId, delayFrames, repeat);
}

/*
 * Allocates a 48-byte simulation harvest action (class id 170) from the shared
 * factory tag and, on success, initializes it with the caller's base/state params
 * and source tile. NOTE (same execution): this allocate-null-check-construct body
 * is byte-identical to sim_create_follow_attack_action, sim_create_fixed_attack_action
 * and sim_create_move_arc_projectile_action; only the size, class id and constructor
 * differ.
 */
void sim_create_harvest_action(M2C_UNK baseParam, M2C_UNK byteParam, M2C_UNK sourceTile) {
    s32 action;
    extern M2C_UNK g_action_factory_alloc_tag;

    action = effect_alloc(HARVEST_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, HARVEST_ACTION_CLASS_ID);
    if (action == 0) return;
    sim_harvest_action_init(action, baseParam, byteParam, sourceTile);
}

/*
 * Allocates a 28-byte simulation load action from the shared action factory and
 * constructs it with sim_load_action_init (parent, kind, source tile, hand-off mode).
 * NOTE (same execution): every factory in this file shares this allocate-then-construct
 * shape; only the size, call-site id and constructor differ.
 */
void sim_create_load_action(M2C_UNK parent, M2C_UNK byteParam, M2C_UNK sourceTile, s32 handoffMode) {
    s32 action;
    extern M2C_UNK g_action_factory_alloc_tag;
    action = effect_alloc(LOAD_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, LOAD_ACTION_CLASS_ID);
    if (action == 0) return;
    sim_load_action_init(action, parent, byteParam, sourceTile, handoffMode);
}

/*
 * Likely name: Widget_CreateClass194
 * Factory: allocates the 232-byte widget class (id 194) via shop_entry_ctor_8.
 */
void sim_create_astar_move_action(M2C_UNK command, M2C_UNK byteParam, M2C_UNK destRef) {
    s32 obj;
    extern M2C_UNK g_action_factory_alloc_tag;

    /* Allocates the 232-byte class-194 A* move action and constructs it with
     * shop_entry_ctor_8 for the owning command, byte parameter and destination.
     * NOTE (same execution): this allocate/null-check/construct shape is shared with
     * the other action factories in this file; only the size, class id and ctor differ. */
    obj = effect_alloc(ASTAR_MOVE_ACTION_SIZE, &g_action_factory_alloc_tag, ASTAR_MOVE_ACTION_CLASS_ID);
    if (obj == 0) return;
    shop_entry_ctor_8(obj, command, byteParam, destRef);
}

/*
 * Allocates the 156-byte direct-vector attack move action (class 212) from the
 * shared action-factory tag and constructs it with shop_entry_ctor_10 for the
 * owning command, byte selector and destination reference.
 * NOTE (same execution): the allocate/null-check-construct body is byte-identical to
 * sim_create_astar_move_action, sim_create_move_arc_projectile_action and the other
 * action factories in this file; only the size, class id and constructor differ.
 */
void sim_create_direct_vector_attack_action(M2C_UNK command, M2C_UNK byteParam, M2C_UNK destRef) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void shop_entry_ctor_10(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(DIRECT_VECTOR_ACTION_SIZE, &g_action_factory_alloc_tag, DIRECT_VECTOR_ACTION_CLASS_ID);
    if (action == 0) return;
    shop_entry_ctor_10(action, command, byteParam, destRef);
}

/*
 * Allocates a 196-byte class-221 arc-projectile move action from the shared action
 * factory tag and, on success, constructs it with shop_entry_ctor_9 using the
 * caller's command, arc action kind (2 = query, 3 = stored) and source position.
 * NOTE (same execution): the allocate/null-check/construct body is shared with the
 * other action factories in this file (e.g. sim_create_projectile_spell_move_action,
 * sim_create_widget_class_74_action); only size, class id and constructor differ.
 */
void sim_create_move_arc_projectile_action(M2C_UNK command, M2C_UNK kind, M2C_UNK sourcePos) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void shop_entry_ctor_9(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(ARC_PROJ_MOVE_ACTION_SIZE, &g_action_factory_alloc_tag, ARC_PROJ_MOVE_ACTION_ID);
    if (action == 0) return;
    shop_entry_ctor_9(action, command, kind, sourcePos);
}

/* Allocates the 156-byte type-11 shop-entry move action (class 231) from the shared
 * action factory pool and constructs it with the owning projectile-spell command,
 * its target ref and the destination ref. Called by
 * sim_move_projectile_spell_entity_command_slot_08 before sim_enqueue_action.
 * NOTE (same execution): the allocate-then-construct shape is shared with the other
 * action/widget factories (e.g. sim_create_direct_vector_attack_action and
 * sim_create_move_arc_projectile_action); only the size, class id and constructor differ. */
void sim_create_projectile_spell_move_action(M2C_UNK command, M2C_UNK param, M2C_UNK targetRef, s32 destRef) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void shop_entry_ctor_11(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(PROJ_SPELL_MOVE_ACTION_SIZE, &g_action_factory_alloc_tag, PROJ_SPELL_MOVE_ACTION_ID);
    if (action == 0) return;
    shop_entry_ctor_11(action, command, param, targetRef, destRef);
}

/* Allocates the 40-byte repair-structure action (class 240) from the shared action
 * factory pool and initialises it with the owning command, team ref and target ref.
 * NOTE (same execution): the allocate/null-check/construct shape is shared with the
 * other action factories in this file (e.g. sim_create_direct_vector_attack_action
 * and sim_create_move_arc_projectile_action); only the size, class id and constructor
 * differ. */
void sim_create_repair_structure_action(M2C_UNK command, M2C_UNK teamRef, M2C_UNK targetRef) {
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void sim_repair_structure_action_init(s32, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(SIM_REPAIR_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, SIM_REPAIR_ACTION_CLASS_ID);
    if (action == 0) return;
    sim_repair_structure_action_init(action, command, teamRef, targetRef);
}

/* Allocate a queued unload action for the issuing command and initialise it with the
 * command ref and kind; nothing is queued when the effect pool is exhausted.
 * NOTE (same execution): the allocate/null-check/construct body is byte-identical to
 * make_ungarrison_order, make_stop_order and marked_unit_marker_effect_create; only
 * the allocation size, class id and constructor differ. */
void make_unload_action(M2C_UNK commandRef, M2C_UNK kind) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    M2C_UNK sim_unload_action_init(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK g_action_factory_alloc_tag;
    s32 action;

    action = effect_alloc(SIM_UNLOAD_ACTION_ALLOC_SIZE, &g_action_factory_alloc_tag, SIM_UNLOAD_ACTION_CLASS_ID);
    if (action == 0) {
        return;
    }
    sim_unload_action_init(action, commandRef, kind);
}

/*
 * Pair-list widget constructor: initialise the base object with the given id and
 * byte flag, install g_pair_widget_vtable, set layout mode 8, copy the caller's
 * 2-byte query ref into PAIR_WIDGET_QUERY_POS, initialise the embedded byte-board
 * descriptor from the shared empty_action_desc and clear the result word.
 * Called by sim_create_follow_attack_action after allocating the 44-byte object.
 * SAME EXECUTION as widget_init_pair_from_input and the sim move-action
 * initializer sim_load_action_init (same base-init / vtable / layout-mode opening; only
 * the pair and descriptor sources, and the tail, differ).
 */
void *widget_init_pair_from_args(void *widget, s32 widgetId, s32 stateFlag, struct Pair *pair) {
    void copy_byte_board_pos(void *, void *);
    extern M2C_UNK g_pair_widget_vtable;
    extern M2C_UNK empty_action_desc;

    sim_action_base_init(widget, widgetId, 0, stateFlag);
    M2C_FIELD(widget, M2C_UNK **, PAIR_WIDGET_VTABLE) = &g_pair_widget_vtable;
    M2C_FIELD(widget, s32 *, PAIR_WIDGET_LAYOUT) = 8;
    *(struct Pair *)((u8 *)widget + PAIR_WIDGET_QUERY_POS) = *pair;
    copy_byte_board_pos((u8 *)widget + PAIR_WIDGET_DESC, &empty_action_desc);
    M2C_FIELD(widget, s32 *, PAIR_WIDGET_RESULT) = 0;
    return widget;
}

/*
 * Pair-list widget constructor: installs the vtable and layout mode, copies the
 * current input ref into the query position, initializes the embedded descriptor
 * from the caller, clears the result and caches a second current ref as the cursor.
 * NOTE (same execution): shares the base-init / vtable-install / layout-mode opening
 * with widget_init_pair_from_args and sim_load_action_init; only the pair and descriptor sources differ.
 */
void *widget_init_pair_from_input(void *widget, M2C_UNK widgetId, M2C_UNK flag, M2C_UNK desc) {
    struct Pair *get_current_ref(void);
    extern M2C_UNK g_pair_widget_vtable;

    sim_action_base_init(widget, widgetId, 0, flag);
    M2C_FIELD(widget, M2C_UNK **, PAIR_WIDGET_VTABLE) = &g_pair_widget_vtable;
    M2C_FIELD(widget, s32 *, PAIR_WIDGET_LAYOUT) = 8;
    *(struct Pair *)((u8 *)widget + PAIR_WIDGET_QUERY_POS) = *get_current_ref();
    copy_byte_board_pos((u8 *)widget + PAIR_WIDGET_DESC, (void *)desc);
    M2C_FIELD(widget, s32 *, PAIR_WIDGET_RESULT) = 0;
    *(struct Pair *)((u8 *)widget + PAIR_WIDGET_CURSOR_REF) = *get_current_ref();
    return widget;
}

/*
 * Likely name: Widget_Update
 * Per-frame update for the pair-list widget. It refreshes the 2-byte cursor at
 * +40 when the input pair or the context pair at context+220 changes, then:
 *  - if the widget is marked busy (+17 != 0) it hides it when the context is
 *    active and the context type (context+352/+8/+92) is outside 7..19, and
 *    returns;
 *  - otherwise it runs the virtual slot 4 check. When that succeeds it hides
 *    the widget if the context is active and its type is not in 7..19;
 *  - otherwise it asks entity_info_has_no_target/entity_info_has_target whether the widget may stay
 *    hidden, and finally dispatches to func_0205079c or func_02050f3c.
 */
#pragma cplusplus on
/* Per-frame update for the pair-list widget: refresh the 2-byte cursor at
 * widget+40 from `context` when it no longer matches the current/context ref,
 * then run the virtual slot-4 check. A busy flag (widget+17) or an active
 * context whose entity kind is outside 7..19 hides the widget; otherwise the
 * simulation dispatchers finish the update. No execution-equivalent twin
 * exists in the game — the closest look-alikes are unrelated slot handlers. */
extern "C" void widget_update(void *widget, void *context) {
    void func_0205079c(void *, void *);
    void func_02050f3c(void *, void *);
    void widget_action_set_kind(void *, s32);
    s32 action_is_unpositioned_other_unit(void *);
    void entity_release_command(void *);
    s32 entity_info_has_no_target(void *);
    s32 entity_info_has_target(void *);
    struct Pair *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    s32 flag;
    u8 entityKind;

    if (same_unit_ref((u8 *)widget + 40, get_current_ref()) == 0) {
        flag = (same_unit_ref((u8 *)widget + 40, (u8 *)context + 220) == 0);
        if (flag != 0) {
            goto block_copy;
        }
    } else {
block_copy:
        *(u8 *)((u8 *)widget + 40) = *(u8 *)((u8 *)context + 220);
        *(u8 *)((u8 *)widget + 41) = *(u8 *)((u8 *)context + 221);
    }

    if (M2C_FIELD(widget, u8 *, 17) != 0) {
        if (M2C_FIELD(context, s32 *, 12) != 0) {
            entityKind = (u8)M2C_FIELD(M2C_FIELD(M2C_FIELD(context, void **, 352), void **, 8), u8 *, 92);
            switch (entityKind) {
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
                flag = 1;
                break;
            default:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                flag = 0;
                break;
            }
            if (flag == 0) {
                entity_release_command(context);
            }
        }
        widget_action_set_kind(widget, 1);
        return;
    }

    {
        s32 checkResult;
        checkResult = ((PairWidgetVtbl *)widget)->f4(context);
        if (checkResult != 0) {
            if (M2C_FIELD(context, s32 *, 12) == 0) {
                return;
            }
            entityKind = (u8)M2C_FIELD(M2C_FIELD(M2C_FIELD(context, void **, 352), void **, 8), u8 *, 92);
            switch (entityKind) {
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
                flag = 1;
                break;
            default:
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                flag = 0;
                break;
            }
            if (flag != 0) {
                return;
            }
            entity_release_command(context);
            return;
        }
    }

    if (entity_info_has_no_target(context) == 0 && entity_info_has_target(context) == 0) {
        widget_action_set_kind(widget, 2);
        return;
    }

    if (action_is_unpositioned_other_unit(widget) != 0) {
        func_0205079c(widget, context);
        return;
    }
    func_02050f3c(widget, context);
}
#pragma cplusplus off
/*
 * Attack-action vtable slot 3 (activation): mark the action busy and forward the
 * notification to vtable slot 4. NOTE (same execution): the load/unload/repair/
 * harvest slot-03 handlers run this same set-+17-then-notify-slot-4 body.
 */
void sim_attack_action_set_busy_and_notify(void *action, M2C_UNK notification) {
    M2C_FIELD(action, s8 *, SIM_ACTION_BASE_BYTE2_OFF) = 1;
    (M2C_FIELD(M2C_FIELD(action, void **, SIM_ACTION_BASE_VTABLE_OFF), M2C_UNK (**)(void *, M2C_UNK), SIM_ACTION_NOTIFY_METHOD_OFF))(action, notification);
}

/* Attack-action vtable slot 4: activation gate. Returns 1 when the action's coarse
 * get_action_type family is LOW (kinds 0/1), or MID (kinds 2/3/4/5/7/8) but its
 * specific SIM_ACTION_KIND is not 8; returns 0 otherwise. NOTE (same execution):
 * the load/repair/unload slot-04 predicates run the same family-or-kind test with
 * a different classifier and excluded kind (7, 7 and 4). */
s32 sim_attack_action_slot_04(void *action) {
    s32 get_action_type(void *);
    if (get_action_type(action) == ACTION_KIND_FAMILY_LOW || (get_action_type(action) == ACTION_KIND_FAMILY_MID && M2C_FIELD(action, s32 *, SIM_ACTION_KIND) != 8)) {
        return 1;
    }
    return 0;
}

