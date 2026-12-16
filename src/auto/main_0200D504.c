/* 26 functions from 0x0200D504 to 0x0200E500 (main), found by ds-decomp. */
#include "common.h"

M2C_UNK fx_copy(void *, s32 *);
s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
void vector2f_init_xy(void *, void *, void *);
M2C_UNK effect_free();
s32 gfx_decode_brightness(s32);
extern s32 g_timing_state;
extern M2C_UNK g_anim_group_effect_alloc_tag;
extern s32 g_field_manager;
extern M2C_UNK g_arrow_high_light_effect_alloc_tag;
extern M2C_UNK arrow_high_light_effect_vtable;
extern M2C_UNK g_brightness_state;
extern M2C_UNK g_brightness_fade_event_alloc_tag;
extern M2C_UNK brightness_fade_event_vtable;
extern M2C_UNK g_main_brightness_fade;
extern M2C_UNK g_sub_brightness_fade;
extern M2C_UNK vtable_d_list_item;
extern M2C_UNK base_effect_vtable;
extern s32 g_effect_slot_id_next;

/* Build an effect group with three children for the given item. Depending on
 * the item's state the children come from animation ids (modes 5/6), from a
 * mode-indexed table, or from a fixed id. The three construction branches have
 * the same execution shape and differ only in the constructor and ids used.
 * The resulting group handle is written to out+8. */
void item_anim_group_effect_create(void *unused0, void *out, void *item) {
    s32 anim_group_init(void);
    M2C_UNK anim_group_request_anim(s32, M2C_UNK);
    M2C_UNK anim_group_install_instance(s32, M2C_UNK, s32);
    M2C_UNK sim_owner_apply_dir_category(s32, M2C_UNK);
    s32 anim_effect_range_for_child(u16, s32);
    s32 item_anim_effect_range_desc(u8, s32);
    s32 animation_instance2_d_construct(s32, s32);
    s32 animation_instance3_d_construct(s32, s32);

    s32 group;
    s32 child0;
    register u16 anim_id;
    s32 first;
    void *obj;
    s32 special;
    s32 second;
    u8 mode;
    s32 third;

    group = effect_alloc(52, &g_anim_group_effect_alloc_tag, 35);

    if (group) {
        group = anim_group_init();
    }

    obj = M2C_FIELD(item, void **, 224);

    if (*(u8 *)(*(void **)((u8 *)obj + 4) + 8) == 0) {
        mode = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, 352), void **, 8), u8 *, 92);

        if ((mode != 6) && (mode != 5)) {
            goto label_table;
        }

        anim_id = *(u16 *)(*(void *volatile *)((u8 *)obj + 4) + 4);

        first = effect_alloc(24, &g_anim_group_effect_alloc_tag, 43);

        if (first) {
            first = animation_instance3_d_construct(first, anim_effect_range_for_child(anim_id, 0));
        }

        second = effect_alloc(24, &g_anim_group_effect_alloc_tag, 44);

        if (second != 0) {
            second = animation_instance3_d_construct(second, anim_effect_range_for_child(anim_id, 1));
        }

        third = effect_alloc(24, &g_anim_group_effect_alloc_tag, 45);

        if (third) {
            third = animation_instance3_d_construct(third, anim_effect_range_for_child(anim_id, 2));
        }

        anim_group_install_instance(group, 0, first);
        anim_group_install_instance(group, 1, second);
        anim_group_install_instance(group, 2, third);
        goto label_after;

    label_table:
        child0 = effect_alloc(28, &g_anim_group_effect_alloc_tag, 53);

        if (child0 != 0) {
            child0 = animation_instance2_d_construct(child0, item_anim_effect_range_desc(M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, 352), void **, 8), u8 *, 92), 0));
        }

        second = effect_alloc(28, &g_anim_group_effect_alloc_tag, 54);

        if (second != 0) {
            second = animation_instance2_d_construct(second, item_anim_effect_range_desc(M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, 352), void **, 8), u8 *, 92), 1));
        }

        third = effect_alloc(28, &g_anim_group_effect_alloc_tag, 55);

        if (third) {
            third = animation_instance2_d_construct(third, item_anim_effect_range_desc(M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, 352), void **, 8), u8 *, 92), 2));
        }

        anim_group_install_instance(group, 0, child0);
        anim_group_install_instance(group, 1, second);
        anim_group_install_instance(group, 2, third);

    label_after:
        special = 0;

        mode = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, 352), void **, 8), u8 *, 92);

        switch (mode) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            special = 1;
            break;

        default:
            break;
        }

        if (special != 0) {
            sim_owner_apply_dir_category(group, 0);
        } else {
            sim_owner_apply_dir_category(group, 4);
        }
    } else {
        s32 first, second, third;
        first = effect_alloc(28, &g_anim_group_effect_alloc_tag, 68);

        if (first != 0) {
            first = animation_instance2_d_construct(first, item_anim_effect_range_desc(1, 0));
        }

        second = effect_alloc(28, &g_anim_group_effect_alloc_tag, 69);

        if (second != 0) {
            second = animation_instance2_d_construct(second, item_anim_effect_range_desc(1, 1));
        }

        third = effect_alloc(28, &g_anim_group_effect_alloc_tag, 70);

        if (third != 0) {
            third = animation_instance2_d_construct(third, item_anim_effect_range_desc(1, 2));
        }

        anim_group_install_instance(group, 0, first);
        anim_group_install_instance(group, 1, second);
        anim_group_install_instance(group, 2, third);
    }

    anim_group_request_anim(group, 0);
    M2C_FIELD(out, s32 *, 8) = (u32)group;
}

/* Look up the entity on a category-17-adjacent tile: query the field manager for
 * an adjacent unit tile starting from queryPos, then return the entity found at
 * the resulting board position (or NULL when no such entity exists).
 * NOTE (same execution): field_get_adjacent_query_b_unit_entity (main_02034A04.c) runs the same
 * query/get-entity skeleton with field_query_adjacent_unit_tile_cat19 (category 19)
 * instead of cat17; the two differ only in the unit category they test. */
void *field_get_adjacent_unit_entity(M2C_UNK queryPos) {
    M2C_UNK field_query_adjacent_unit_tile_cat17(s32, M2C_UNK *, M2C_UNK);
    void *get_entity_at_queried_pos(M2C_UNK *);
    M2C_UNK adjacentPos;

    field_query_adjacent_unit_tile_cat17(g_field_manager, &adjacentPos, queryPos);
    return get_entity_at_queried_pos(&adjacentPos);
}

void *catalog_get_part_offset(s32);
void *get_unit_board_pos(void *, s32);
/* Overrides a tile's two graphic-id triples with the direction-specific catalog row
 * for a placed bridge on an adjacent tile: a wide (horizontal) bridge checks whether
 * the source tile shares its y, a tall one checks x, and the row is offset by the
 * bridge's team ref. NOTE (same execution): no byte-for-byte twin exists; the
 * six-value catalog-row copy tail mirrors tileset_resolve_tile_graphics and func_02034b44. */
void tileset_override_graphics_for_adjacent_bridge(u8 *sourcePos, u16 *outA, u16 *outB, u16 *catalog) {
    void *bridge;
    u8 *bridgePos;
    u8 *bridgeShape;
    u32 graphicRow;
    u16 *rowBase;
    u32 rowIndex;
    u32 rowOffset;

    /* calling field_get_adjacent_unit_entity without arg */
    bridge = ((void *(*)(void))field_get_adjacent_unit_entity)();
    if (bridge != NULL && *(u8 *)((u8 *)bridge + SIM_BRIDGE_PLACED_FLAG) != 0) {
        bridgePos = (u8 *)get_unit_board_pos(bridge, 0);
        bridgeShape = (u8 *)catalog_get_part_offset(*(s32 *)((u8 *)bridge + SIM_ACTOR_BOARD_POS));
        if (bridgeShape[CATALOG_PART_SHAPE_WIDTH] > bridgeShape[CATALOG_PART_SHAPE_HEIGHT]) {
            if (sourcePos[BOARD_POS_TILE_Y] == bridgePos[BOARD_POS_TILE_Y]) {
                graphicRow = TILESET_BRIDGE_ROW_WIDE_ALIGNED;
            } else {
                graphicRow = TILESET_BRIDGE_ROW_WIDE_OTHER;
            }
        } else {
            if (sourcePos[BOARD_POS_TILE_X] == bridgePos[BOARD_POS_TILE_X]) {
                graphicRow = TILESET_BRIDGE_ROW_TALL_ALIGNED;
            } else {
                graphicRow = TILESET_BRIDGE_ROW_TALL_OTHER;
            }
        }
        rowBase = (u16 *)((u8 *)catalog + 2);
        rowIndex = (u16)(graphicRow + (*(u8 *)((u8 *)bridge + SIM_ENT_TEAM_REF) * TILESET_BRIDGE_ROW_STRIDE));
        rowOffset = rowIndex * TILESET_GRAPHIC_ROW_SIZE;
        {
            u16 *row = (u16 *)((u8 *)rowBase + rowOffset);
            outA[0] = row[0];
            outA[1] = row[1];
            outA[2] = row[2];
            outB[0] = row[3];
            outB[1] = row[4];
            outB[2] = row[5];
        }
    }
}

/* Tail-call alias: forward the three Q12 multiply arguments (r0-r2 pass through
   unchanged because the callee has no prototype here) to fx_mul12_to_result and
   return its rounded product. NOTE (same execution): both symbols compute the
   identical (value * factor + 2048) >> 12 result; this one is just the public
   entry point that tail-calls the implementation. */
void fx_mul12(void) {
    void fx_mul12_to_result();
    fx_mul12_to_result();
}

void fx_mul12_to_result(s32 *result, s32 *value, s32 *factor) {
    /* Multiply two Q12 values as s64, round to nearest with FX_Q12_ROUND_BIAS and
     * shift down by FX_Q12_SHIFT, then store the rounded product through result.
     * NOTE (same execution): the sibling helpers compute the same rounded product
     * but also write it back into their value argument; this one only writes out. */
    s64 product = (s64)*value * (s64)*factor;
    *result = (s32)((product + FX_Q12_ROUND_BIAS) >> FX_Q12_SHIFT);
}

/* Reset a brightness-fade descriptor: clear its active flag, start tick and
 * duration — the three fields written by brightness_fade_to_black_init and
 * brightness_fade_restore_init. NOTE (same execution): init_brightness_static_globals
 * calls this identically on both the MAIN and SUB fade descriptors, with only the
 * descriptor argument differing. */
void brightness_fade_descriptor_clear(void *fade) {
    M2C_FIELD(fade, s8 *, FADE_ACTIVE) = 0;
    M2C_FIELD(fade, s32 *, FADE_START_TICK) = 0;
    M2C_FIELD(fade, s32 *, FADE_DURATION) = 0;
}

void brightness_fade_to_black_init(void *fade, s32 duration) {
    /* Start a master-brightness fade to black on the selected screen: capture the
     * register's current value as the start, use a fixed -16 target, and tag
     * completion events 0 (main) / 1 (sub).  Same execution as
     * brightness_fade_restore_init, which sets up the same descriptor with the
     * saved boot brightness as target and events 2/3; the two are not byte twins. */
    M2C_FIELD(fade, s8 *, FADE_ACTIVE) = 1;
    M2C_FIELD(fade, s32 *, FADE_DURATION) = duration;
    M2C_FIELD(fade, s32 *, FADE_START_TICK) = (s32)g_timing_state;
    M2C_FIELD(fade, s32 *, FADE_TARGET_VALUE) = -16;
    if (M2C_FIELD(fade, u8 *, FADE_SCREEN_SELECT) != 0) {
        M2C_FIELD(fade, s32 *, FADE_START_VALUE) = gfx_decode_brightness(GFX_BRIGHTNESS_MAIN);
        M2C_FIELD(fade, s32 *, FADE_EVENT_ID) = 0;
        return;
    }
    M2C_FIELD(fade, s32 *, FADE_START_VALUE) = gfx_decode_brightness(GFX_BRIGHTNESS_SUB);
    M2C_FIELD(fade, s32 *, FADE_EVENT_ID) = 1;
}

void brightness_fade_restore_init(void *fade, s32 duration) {
    /* Start a master-brightness fade back to the boot-time brightness of the selected
     * screen: capture the register's current value as the start, the saved value as
     * the target, and tag completion events 2 (main) / 3 (sub).  Same execution as
     * brightness_fade_to_black_init, which sets up the same descriptor with a fixed -16 target and
     * events 0/1; the two are not byte-identical twins. */
    M2C_FIELD(fade, s8 *, FADE_ACTIVE) = 1;
    M2C_FIELD(fade, s32 *, FADE_DURATION) = duration;
    M2C_FIELD(fade, s32 *, FADE_START_TICK) = (s32)g_timing_state;
    if (M2C_FIELD(fade, u8 *, FADE_SCREEN_SELECT) != 0) {
        M2C_FIELD(fade, s32 *, FADE_START_VALUE) = gfx_decode_brightness(GFX_BRIGHTNESS_MAIN);
        M2C_FIELD(fade, s32 *, FADE_TARGET_VALUE) = M2C_FIELD(&g_brightness_state, s32 *, BRIGHTNESS_SAVED_MAIN);
        M2C_FIELD(fade, s32 *, FADE_EVENT_ID) = 2;
        return;
    }
    M2C_FIELD(fade, s32 *, FADE_START_VALUE) = gfx_decode_brightness(GFX_BRIGHTNESS_SUB);
    M2C_FIELD(fade, s32 *, FADE_TARGET_VALUE) = M2C_FIELD(&g_brightness_state, s32 *, BRIGHTNESS_SAVED_SUB);
    M2C_FIELD(fade, s32 *, FADE_EVENT_ID) = 3;
}

s32 brightness_fade_is_inactive(u8 *fade) {
    /* Return 1 when the fade descriptor's active flag (FADE_ACTIVE) is clear.
     * NOTE (same execution): byte-identical to brightness_fade_is_done, which
     * tests the same flag byte with the same instruction stream. */
    if (M2C_FIELD(fade, u8 *, FADE_ACTIVE) == 0) {
        return 1;
    }
    return 0;
}

/* Return 1 when the master-brightness fade's active flag (FADE_ACTIVE) is clear,
 * meaning the fade has finished; return 0 while it is still running.
 * NOTE (same execution): brightness_fade_is_inactive tests the same flag byte with
 * the same instruction stream; this is the companion predicate used after a restore. */
s32 brightness_fade_is_done(u8 *fade) {
    if (M2C_FIELD(fade, u8 *, FADE_ACTIVE) == 0) {
        return 1;
    }
    return 0;
}

M2C_UNK brightness_fade_advance(M2C_UNK *fade) {
    s32 GetTextBuffer(void);
    void AddText(s32, M2C_UNK *);
    void game_event_base_init(void *, s32, s32, s32);
    void fx_div(void);
    void gfx_set_brightness(s32, s32);
    s32 elapsedFx, deltaFx, durationFx, progressFx, scaledFx, eventId, event;
    /* Advance one master-brightness fade: interpolate between its start and target
       values with the elapsed/duration ratio in 12.12 fixed point and write the
       result to the main or sub register.  Past the duration, deactivate the
       descriptor and queue the completion effect carrying its event id.
       NOTE: no other function has this execution; siblings only set up fades. */
    if ((u32)(g_timing_state - M2C_FIELD(fade, s32 *, FADE_START_TICK)) > (u32)M2C_FIELD(fade, s32 *, FADE_DURATION)) {
        M2C_FIELD(fade, u8 *, FADE_ACTIVE) = 0;
        eventId = M2C_FIELD(fade, s32 *, FADE_EVENT_ID);
        event = effect_alloc(28, &g_brightness_fade_event_alloc_tag, 220);
        if (event) {
            game_event_base_init(event, BRIGHTNESS_FADE_EVENT_KIND, 0, 0);
            M2C_FIELD(event, s32 *, GAME_EVENT_BASE_VTABLE_OFF) = (s32)&brightness_fade_event_vtable;
            M2C_FIELD(event, s32 *, BRIGHTNESS_FADE_EVENT_ID_OFF) = eventId;
        }
        AddText(GetTextBuffer(), (M2C_UNK *)event);
        return;
    }
    elapsedFx = (g_timing_state - M2C_FIELD(fade, s32 *, FADE_START_TICK)) << 12;
    durationFx = M2C_FIELD(fade, s32 *, FADE_DURATION) << 12;
    ((void (*)(s32 *, s32 *, s32 *, s32))fx_div)(&progressFx, &elapsedFx, &durationFx, durationFx);
    fx_copy(&elapsedFx, &progressFx);
    deltaFx = (M2C_FIELD(fade, s32 *, FADE_START_VALUE) - M2C_FIELD(fade, s32 *, FADE_TARGET_VALUE)) << 12;
    ((void (*)(s32 *, s32 *, s32 *))fx_mul12)(&scaledFx, &deltaFx, &elapsedFx);
    fx_copy(&deltaFx, &scaledFx);
    if (M2C_FIELD(fade, u8 *, FADE_SCREEN_SELECT))
        gfx_set_brightness(GFX_BRIGHTNESS_MAIN, M2C_FIELD(fade, s32 *, FADE_START_VALUE) - (deltaFx >> 12));
    else
        gfx_set_brightness(GFX_BRIGHTNESS_SUB, M2C_FIELD(fade, s32 *, FADE_START_VALUE) - (deltaFx >> 12));
}

/* Tail-call the Q12 fixed-point divide helper, forwarding the three incoming
   argument registers (result, dividend, divisor) unchanged. SAME EXECUTION as
   fx_div_by_whole, which forwards its arguments to fx_div_q12_by_whole, and as
   calling fx_div_q12_to_result directly. */
void fx_div(void) {
    void fx_div_q12_to_result();
    fx_div_q12_to_result();
}

/* Advance the active MAIN and SUB master-brightness fades once per frame: the
   descriptors' active flags alias bytes +28 and +52 of g_brightness_state.
   SAME EXECUTION: no other function ticks both fades; each active descriptor
   takes the same brightness_fade_advance path, and the sibling init helpers
   only start a fade. */
void brightness_fades_advance(void) {
    M2C_UNK brightness_fade_advance(M2C_UNK *);
    if (M2C_FIELD(&g_brightness_state, u8 *, BRIGHTNESS_MAIN_FADE_ACTIVE) != 0) {
        brightness_fade_advance(&g_main_brightness_fade);
    }
    if (M2C_FIELD(&g_brightness_state, u8 *, BRIGHTNESS_SUB_FADE_ACTIVE) == 0) {
        return;
    }
    brightness_fade_advance(&g_sub_brightness_fade);
}

/* Vtable slot 01 of the brightness-fade completion event (the effect queued when a fade
 * ends in brightness_fade_advance): free the event's effect block with effect_free and
 * return the handle. NOTE (same execution): unit_container_effect_delete and
 * movie_vram_transfer_slot_01 are byte-identical free-and-return wrappers;
 * brightness_fade_event_slot_00 is the no-op companion slot. */
s32 brightness_fade_event_slot_01(s32 event) {
    effect_free();
    return event;
}

/* Vtable slot 00 of the brightness-fade completion event: no-op.
 * SAME EXECUTION: every empty vtable slot 00 in the project (identical `bx lr`). */
void brightness_fade_event_slot_00(void) {
}

void fx_sub_q12_alt(s32 *out, s32 *value, s32 wholeUnits) {
    s32 difference;

    /* Subtract a whole-unit amount shifted into Q12 from the in-place accumulator
     * and mirror the new value into out. NOTE (same execution): byte-identical to
     * fx_sub_q12 (main_02038F28.c); both share this write-back/mirror shape, while
     * fx_sub_q12_ptr takes a Q12 pointer instead of a shifted integer. */
    difference = *value - (wholeUnits << FX_Q12_SHIFT);
    *value = difference;
    *out = difference;
}

void fx_sub_q12_to_result(s32 *result, s32 *value, s32 *subtrahend) {
    /* Subtract the Q12 value pointed to by subtrahend from the Q12 value pointed
       to by value and store the difference in result; unlike fx_sub_q12_ptr the
       minuend itself is left unchanged. SAME EXECUTION: fx_add_q12_to_result is
       byte-identical to this routine with add in place of sub. */
    *result = *value - *subtrahend;
}

/* Add *delta into the in-place accumulator at *accum and mirror the new total
 * into *out. NOTE (same execution): no byte-identical twin; fx_sub_q12_alt has
 * the same write-back/mirror shape but subtracts an immediate instead. */
void fx_accumulate(s32 *out, s32 *accum, s32 *delta) {
    s32 sum;

    sum = *accum + *delta;
    *accum = sum;
    *out = sum;
}

/* Kind-43 spawn handler for the arrow-high-light effect: allocate a
 * ARROW_HIGH_LIGHT_EFFECT_SIZE-byte block from the shared call-site tag, copy the
 * caller's in/out param into a local and hand it, the fx position and the source
 * bytes to arrow_high_light_effect_init; bail out when the arena cannot allocate.
 * NOTE (same execution): crab_swarm_effect_setup, arrow_volley_effect_setup and flash_effect_spawn
 * are this same allocate/copy-param/init skeleton with other sizes, tags, ids
 * and init functions.
 */
void arrow_high_light_effect_setup(M2C_UNK fxData, M2C_UNK source, s32 *valuePtr) {
    M2C_UNK arrow_high_light_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    s32 initValue;
    s32 effect;

    effect = effect_alloc(ARROW_HIGH_LIGHT_EFFECT_SIZE, &g_arrow_high_light_effect_alloc_tag, ARROW_HIGH_LIGHT_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    arrow_high_light_effect_init(effect, fxData, source, &initValue);
}

/* Non-deleting destructor (vtable slot 0) of Vector2<s16>: the value type owns no
 * resources, so teardown is a no-op; slot 1 is the deleting destructor.
 * NOTE (same execution): byte-identical to every other empty `bx lr` non-deleting
 * destructor in this build, e.g. vector2f_slot_00 (main_02007D80.c),
 * event_base_slot_00 (main_02009b30.c) and vector2u8_slot_00 (main_02000000.c). */
void vector2s16_slot_00(void) {
}


#pragma scheduling off
/*
 * Constructor for the arrow-high-light effect: installs the base and
 * arrow-high-light vtables, zeroes the two embedded fixed-point vectors, the
 * board position and the draw flags, takes a fresh slot id, clears the child
 * list, copies the spawn data's fixed-point pair and byte parameters, allocates
 * the visual effect and fills in the effect-specific fields. arrow_high_light_effect_vtable is
 * the arrow-high-light vtable and g_arrow_high_light_effect_alloc_tag its effect pool.
 *
 * Same execution as crab_swarm_effect_init, monkey_swarm_effect_init,
 * upgrade_effect_init, space_laser_effect_init, victory_effect_init,
 * coconut_storm_effect_init, roar_effect_init and arrow_volley_effect_init; only the final
 * vtable, payload sizes and spawn ids differ.
 */
M2C_UNK arrow_high_light_effect_init(s32 effectAddr, M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    void make_board_pos(void *, s32, s32);
    void mem_fill_words(s32, void *, s32);
    s32 pos1Y, pos1X, pos0Y, pos0X, srcY, srcX;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)fxData;
    s32 *words = (s32 *)effect;
    u8 *params = (u8 *)byteParams;
    M2C_FIELD(effect, void **, ARROW_HIGH_LIGHT_EFFECT_VTABLE) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_PREV_OFF) = 0;
    M2C_FIELD(effect, void **, ARROW_HIGH_LIGHT_EFFECT_VTABLE) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_KIND_OFF) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, ARROW_HIGH_LIGHT_EFFECT_ALPHA_BIAS) = 0;
    make_board_pos((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, void **, ARROW_HIGH_LIGHT_EFFECT_VTABLE) = &arrow_high_light_effect_vtable;
    mem_fill_words(0, (u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_CHILD_LIST, 60);
    srcX = src[1];
    fx_copy(&words[5], &srcX);
    srcY = src[2];
    fx_copy(&words[6], &srcY);
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_PARAM0) = params[0];
    M2C_FIELD(effect, u8 *, ARROW_HIGH_LIGHT_EFFECT_PARAM1) = params[1];
    M2C_FIELD(effect, s32 *, 144) = 0;
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_HANDLE) = effect_alloc(20, &g_arrow_high_light_effect_alloc_tag, 35);
    M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_ANIM_INDEX) = 0;
    M2C_FIELD(effect, s32 *, 136) = 1;
    M2C_FIELD(effect, s32 *, 148) = 5;
    return effectAddr;
}
/* Non-deleting destructor vtable slot 00 of the arrow-high-light effect: restore the
 * class vtable at +0 and, if the sprite-animation handle at +68 is present, release it
 * with the argument-less effect_free (the non-null check leaves the handle in r0), then
 * return the effect block.
 * NOTE (same execution): arrow_high_light_effect_slot_01 is this teardown plus a final
 * effect_free(effect); spell_icons_effect_slot_00, particle_data_effect_slot_00,
 * draw_box_effect_slot_00 and spell_icons_effect_base_destroy share the exact same
 * instruction shape with their own vtables and handle offsets. */
void *arrow_high_light_effect_slot_00(void *effect) {
    M2C_FIELD(effect, M2C_UNK **, ARROW_HIGH_LIGHT_EFFECT_VTABLE) = &arrow_high_light_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    return effect;
}

/* Slot 01 of the arrow-high-light effect vtable: the destroying companion to
 * arrow_high_light_effect_slot_00. Restores the vtable pointer, frees the
 * sprite-animation handle held at +68 when present (the no-argument call leaves
 * that handle in r0), then frees the effect block itself and returns it.
 * NOTE (same execution): spell_icons_effect_slot_01, draw_box_effect_slot_01
 * and build_construction_effect_slot_01 have the identical instruction stream. */
void *arrow_high_light_effect_slot_01(void *effect) {
    M2C_FIELD(effect, M2C_UNK **, ARROW_HIGH_LIGHT_EFFECT_VTABLE) = &arrow_high_light_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ARROW_HIGH_LIGHT_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    effect_free(effect);
    return effect;
}

/* Slot 02 of the arrow-high-light effect vtable: load five consecutive widget
 * animations into the handle table at +68, build the child sprite at +72 from a
 * zero origin and the first animation's texture size, then refresh that sprite's
 * alpha from the effect's world position plus the +52 bias.
 * NOTE (same execution): no byte-for-byte twin. The animation-table fill loop
 * mirrors generic_explosion_effect_slot_02 (1241 base) and
 * arrow_volley_effect_slot_02, and the zero-origin / texture-size sprite setup
 * mirrors artillery_effect_slot_02, but the full sequence is unique to this slot. */
void arrow_high_light_effect_slot_02(void *effect) {
    void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
    void refresh_sprite_screen_y_from_world(void *, void *, s16);
    void *get_widget_anim(s32, s32);
    void init_byte_board_pos(void *, u8, u8);

    s32 animFrame;
    void *spriteData;
    s32 unusedA;
    s32 unusedB;
    s32 alpha;
    s32 originX;
    s32 originY;
    u8 spriteSize[8];
    u8 origin[12];
    s32 i;
    s32 animVariant;
    void *textureHeader;
    void *anim;
    s32 value;
    s32 zero;

    i = 0;
    animVariant = i;
    do {
        value = i + ARROW_HIGH_LIGHT_EFFECT_ANIM_BASE;
        *(void **)((u8 *)*(void **)((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_HANDLE) + i * sizeof(void *)) = get_widget_anim(value, animVariant);
        i++;
    } while (i < ARROW_HIGH_LIGHT_EFFECT_ANIM_COUNT);

    zero = 0;
    originX = zero;
    originY = zero;
    vector2f_init_xy(origin, &originX, &originY);

    anim = *(void **)((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_HANDLE);
    anim = *(void **)anim;
    textureHeader = *(void **)anim;
    init_byte_board_pos(spriteSize, *(u16 *)((u8 *)textureHeader + 4) & 255, *(u16 *)((u8 *)textureHeader + 6) & 255);

    zero = 0;
    animFrame = zero;
    anim = *(void **)((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_HANDLE);
    value = 50;
    textureHeader = *(void **)anim;
    spriteData = textureHeader;
    unusedA = zero;
    unusedB = zero;
    alpha = value;
    sprite_init_quad_descriptor((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_CHILD_LIST, origin, spriteSize, 31, animFrame, spriteData, unusedA, unusedB, alpha);
    refresh_sprite_screen_y_from_world((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_CHILD_LIST, (u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_POS0, *(s16 *)((u8 *)effect + ARROW_HIGH_LIGHT_EFFECT_ALPHA_BIAS));
}

/* Clears the widget-animation id table at ARROW_HIGH_LIGHT_EFFECT_HANDLE, undoing the
 * five-entry fill done by arrow_high_light_effect_slot_02.
 * NOTE (same execution): no byte-for-byte twin; this zero-fill loop mirrors the first
 * loop of arrow_high_light_effect_slot_02, which loads the same table with widget anims. */
void arrow_high_light_effect_slot_03(void *effect) {
    s32 animIndex = 0;
    s32 zero = animIndex;
    do {
        M2C_FIELD(effect, s32 **, ARROW_HIGH_LIGHT_EFFECT_HANDLE)[animIndex] = zero;
        animIndex++;
    } while (animIndex < ARROW_HIGH_LIGHT_EFFECT_ANIM_COUNT);
}
