/* 26 functions from 0x020192F8 to 0x0201A2DC (main), found by ds-decomp. */
#include "common.h"

u8 freeze_effect_slot_04(void *effect) {
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    void *get_entity_at_queried_pos(void *);
    s32 has_distinct_parent_ref(void);
    void vector2u8_init(void *);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void *get_unit_world_pos(void *, s32);
    void fx_copy(void *, void *);
    void compute_effect_board_extent(void *, void *, void *);
    void fx_add_q12(void *, void *, s32);
    void fx_sub_q12_alt(void *, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void byte_board_pos_scale_8(void *, void *);
    void fx_accumulate(void *, void *, void *);
    void fx_sub_q12_ptr(void *, void *, void *);
    void sprite_set_angle_from_fx_degrees(void *, void *);
    void fx_angle_add_deg(void *, void *, void *);
    void *get_selected_unit(void *);
    void anim_group_replay_current(void *);
    /* Bit 0 of the flag byte at +64 is the effect's active/done flag. */
    struct BitFlags {
        u8 active : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
    } *flags;
    void *source;       /* entity the effect follows, fetched from effect+88 */
    void *shape;        /* draw/shape object built for the source */
    void *heldObj;      /* child vtable object of the selected unit */
    s32 rawW, rawH;     /* raw shape-header bytes at +30/+31 */
    s32 extentX;        /* signed horizontal extent, in 1/16 pixel units */
    s32 moveKind;       /* kind of the source unit (5/6 use a special vector) */
    s32 tmp;
    s32 rawExtent;      /* raw horizontal extent byte * 24 */
    s32 selectedKind;   /* kind of the selected unit at the tail */
    s32 isMovingKind;
    u8 *child;
    void *nextChild;
    u8 *self;
    /* Scratch record: +0/+1 shape header, +4 angle, +8/+12 source position,
       +16..+60 fixed-point intermediaries, +68/+72/+73 direction vector. */
    u8 work[76];
    u8 *shapeHeader;

    /* Per-frame update for the freeze effect: refresh the followed entity and
     * its fixed-point screen position, walk the child list advancing each
     * child's angle by 90 degrees (wrapping at 360), and on the final frame
     * release the selected unit when its kind is not a moving kind (7..19).
     * Same execution as generic_explosion_effect_update_from_unit / space_laser_effect_update_from_unit in the opening (fetch
     * the +88 entity, scale its coordinates into +20/+24); the child
     * angle step is shared with thunder_hammer_effect_slot_04 and
     * menu_entry_update. */
    self = effect;
    tmp = get_current_ref();
    tmp = same_unit_ref(self + 88, tmp) == 0;
    if (tmp == 0)
        goto tail;
    source = get_entity_at_queried_pos(self + 88);
    if (!source)
        goto tail;
    if (has_distinct_parent_ref())
        goto tail;
    vector2u8_init(work + 68);
    tmp = catalog_get_part_offset(*(s32 *)((u8 *)source + 224));
    copy_byte_board_pos(work + 60, tmp);
    shape = get_unit_world_pos(source, 0);
    *(s32 *)(work + 8) = *(s32 *)((u8 *)shape + 4);
    fx_copy(self + 20, work + 8);
    *(s32 *)(work + 12) = *(s32 *)((u8 *)shape + 8);
    fx_copy(self + 24, work + 12);
    rawExtent = *(u8 *)(work + 64) * 24;
    moveKind = *(u8 *)(*(u32 *)(*(u32 *)((u8 *)source + 352) + 8) + 92);
    extentX = (s16)rawExtent;
    compute_effect_board_extent(self, source, work + 68);
    tmp = moveKind - 5;
    if ((u32)tmp <= 1) {
        fx_add_q12(work + 48, self + 20, *(u8 *)(work + 72) >> 1);
        fx_sub_q12_alt(work + 44, self + 24, *(u8 *)(work + 73) >> 1);
        goto tail;
    }
    {
        s32 y;
        shapeHeader = (u8 *)*(u32 *)((u8 *)source + 224);
        shapeHeader = (u8 *)*(u32 *)(shapeHeader + 4);
        rawW = shapeHeader[30];
        rawH = shapeHeader[31];
        work[0] = rawW;
        work[1] = rawH;
        init_byte_board_pos(work + 36, rawW, rawH);
        byte_board_pos_scale_8(work + 52, work + 36);
        y = work[56];
        if (extentX == y) {
            tmp = extentX >> 1;
            *(s32 *)(work + 32) = tmp << 12;
            fx_accumulate(work + 28, self + 20, work + 32);
        } else {
            fx_add_q12(work + 24, self + 20, ((extentX - y) >> 1) + (y >> 1));
        }
        tmp = work[57] >> 1;
        *(s32 *)(work + 20) = tmp << 12;
        fx_sub_q12_ptr(work + 16, self + 24, work + 20);
    }
tail:
    child = (u8 *)*(u32 *)(self + 76);
    while (child) {
        nextChild = (void *)*(u32 *)(child + 4);
        child[80] = 1;
        sprite_set_angle_from_fx_degrees(child + 12, child + 76);
        fx_angle_add_deg(work + 4, child + 76, (void *)1119092736);
        if (*(s32 *)(child + 76) > 1474560)
            *(s32 *)(child + 76) = 0;
        child = nextChild;
    }
    tmp = *(s32 *)(self + 92);
    *(s32 *)(self + 92) = ((u32)tmp < 1) ? tmp + 1 : 0;
    flags = (struct BitFlags *)(self + 64);
    if (flags->active) {
        source = get_selected_unit(self + 88);
        if (source) {
            selectedKind = *(u8 *)(*(u32 *)(*(u32 *)((u8 *)source + 352) + 8) + 92);
            switch (selectedKind) {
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
                isMovingKind = 1;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            default:
                isMovingKind = 0;
                break;
            }
            if (isMovingKind == 0) {
                heldObj = *(void **)((u8 *)source + 12);
                *(u8 *)((u8 *)source + 137) = 0;
                *(u8 *)((u8 *)source + 136) = 0;
                if (heldObj)
                    anim_group_replay_current(heldObj);
            }
        }
    }
    return flags->active;
}

/* Final-frame draw for the freeze effect: for a stationary selected unit
 * (kinds 0..6) copy its end pose and palette flag out of
 * g_freeze_release_pose_table and release the unit's held object, then set up
 * the sprite manager, upload the effect's vertices and draw every visible
 * child through the GX command FIFO.
 * Same execution as func_020195d0 (which calls func_0208727c / func_020282a0
 * where this one calls get_selected_unit / palette_ref_drop) and as the
 * other slot_05 drawers coconut_storm_effect_slot_05,
 * generic_explosion_effect_slot_05 and build_construction_effect_slot_05. */
void freeze_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[152];
    extern u8 g_freeze_release_pose_table[];
    u8 screen_pos[8];    /* scratch: +4/+6 hold the computed screen x/y */
    u8 shape_work[12];   /* scratch for the sprite/shape lookup */
    u8 pose_byte;
    void *unit;          /* selected unit fetched from effect+88 */
    void *kind_obj;      /* unit's kind descriptor at +352, +8 */
    void *sprite_manager;
    void *texture_atlas;
    void *child;         /* child sprite node, from effect+76 */
    void *child_list;
    u8 *pose;            /* one 2-byte {pose, has-palette} table record */
    int is_moving_kind;
    int zero = 0;
    int one = 1;
    int has_palette;
    short screen_x;
    short screen_y;
    unit = get_selected_unit((u8 *)effect + 88);
    if (unit) {
        kind_obj = *(void **)((u8 *)unit + 352);
        kind_obj = *(void **)((u8 *)kind_obj + 8);
        is_moving_kind = ((u8 *)kind_obj)[92];
        switch (is_moving_kind) {
        case 19:
        case 18:
        case 17:
        case 16:
        case 15:
        case 14:
        case 13:
        case 12:
        case 11:
        case 10:
        case 9:
        case 8:
        case 7:
            is_moving_kind = 1;
            break;
        default:
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            is_moving_kind = 0;
            break;
        }
        if (!is_moving_kind) {
            pose = g_freeze_release_pose_table + *(u32 *)((u8 *)effect + 92) * 2;
            has_palette = pose[1] != 0;
            pose_byte = pose[0];
            ((u8 *)unit)[137] = pose_byte;
            ((u8 *)unit)[136] = has_palette;
            if (*(int *)((u8 *)unit + 12))
                anim_group_stop_current_instance();
        }
    }
    point2d_init(screen_pos);
    if (!is_world_point_visible((u8 *)effect + 16, screen_pos))
        return;
    sprite_manager = *(void **)((u8 *)g_game_state_root + 192);
    if (!is_sprite_palette_ready(effect, sprite_manager))
        return;
    palette_ref_init(shape_work, sprite_manager);
    texture_atlas = *(void **)(*(int *)(shape_work + 8) + 56);
    palette_ref_drop(shape_work);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)sprite_manager + 16, texture_atlas);
    *(volatile u32 *)GX_FIFO_440 = one;
    *(volatile u32 *)GX_FIFO_444 = zero;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = zero;
    screen_x = *(short *)(screen_pos + 4);
    screen_y = *(short *)(screen_pos + 6);
    *(volatile u32 *)GX_FIFO_470 = screen_x << 12;
    *(volatile u32 *)GX_FIFO_470 = screen_y << 12;
    *(volatile u32 *)GX_FIFO_470 = zero;
    child = *(void **)((u8 *)effect + 76);
    if (child)
        do {
            if (((u8 *)child)[80] && (child_list = *(void **)((u8 *)child + 72)) && *(void **)child_list) {
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit((u8 *)child + 12);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = *(void **)((u8 *)child + 4);
        } while (child);
    *(volatile u32 *)GX_FIFO_448 = one;
}

/* Construct the 96-byte freeze-effect skeleton in place: chain the d-list, base
 * and freeze-effect vtables, store the owning kind, zero the two fixed-point
 * vectors, board cursor and child handle, then set up the child sprite d-list.
 * NOTE (same execution): the space-laser base constructor (space_laser_effect_init_base),
 * roar_effect_construct, generic_explosion_effect_init_base and arrow_high_light_effect_init_base build the
 * same skeleton with their own vtables; fire_ball_effect_init_base and the other
 * *_effect_init_base routines build the same layout with different payload offsets. */
M2C_UNK freeze_effect_init_base(s32 effectAddr, M2C_UNK owner) {
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK freeze_effect_vtable;
    void *effect = (void *)effectAddr;

    M2C_FIELD(effect, M2C_UNK **, FREEZE_EFFECT_VTABLE) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(effect, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(effect, M2C_UNK **, FREEZE_EFFECT_VTABLE) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = owner;
    fx_vec_init((u8 *)effect + FREEZE_EFFECT_POS0);
    fx_vec_init((u8 *)effect + FREEZE_EFFECT_POS1);
    point2d_init((u8 *)effect + FREEZE_EFFECT_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &freeze_effect_vtable;
    M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ) = 0;
    d_list_init((u8 *)effect + FREEZE_EFFECT_CHILD_LIST);
    return effectAddr;
}

void freeze_effect_create_from_ref(M2C_UNK ownerRef) {
    M2C_UNK freeze_effect_init_base(s32, M2C_UNK);
    extern M2C_UNK g_freeze_effect_pool;
    s32 effectAddr;

    /* Allocate a 96-byte freeze-effect slot and build its base skeleton for the
     * owner ref (effect kind 49's reference-construction callback). SAME EXECUTION
     * as generic_explosion_effect_create_from_ref (generic explosion), roar_effect_base_create (roar),
     * func_02017c00 (fire ball) and cluster_bomb_effect_create_from_ref (cluster bomb), which allocate
     * their own pool slot and forward the ref to their *_effect_init_base. */
    effectAddr = effect_alloc(FREEZE_EFFECT_SIZE, &g_freeze_effect_pool, FREEZE_EFFECT_REF_ALLOC_ID);
    if (effectAddr == 0) {
        return;
    }
    freeze_effect_init_base(effectAddr, ownerRef);
}

/* Vtable slot 00 of freeze_animation_vtable: the default no-op virtual method of
 * a spawned freeze-effect child. Nothing to tear down or update here, but the
 * slot must exist to keep the class's vtable layout intact.
 * SAME EXECUTION as every other empty vtable stub (crab_swarm_animation_slot_00,
 * fire_ball_animation_slot_00, spawn_animation_slot_00, effect_slot_00): just
 * `bx lr`. */
void freeze_animation_slot_00(void) {
}

/* Vtable slot 09: force the freeze effect to finish by raising EFFECT_FLAG_DONE
 * in its EffectDrawFlags byte, leaving the other flags untouched.
 * NOTE (same execution): generic_explosion_effect_slot_09,
 * thunder_hammer_effect_slot_09, roar_effect_slot_09, jiggle_effect_slot_09
 * and fire_ball_effect_mark_done are byte-identical done-bit setters on the
 * same shared flag byte. */
void freeze_effect_mark_done(void *effect) {
    M2C_FIELD(effect, u8 *, FREEZE_EFFECT_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, FREEZE_EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Raises EFFECT_FLAG_ACTIVE (bit 1) in the freeze effect's flag byte.
 * NOTE (same execution): the other effect slot_08 handlers (flash_effect_slot_08,
 * earth_quake_effect_slot_08, crab_swarm_effect_slot_08, etc.) run this same
 * ldrb/orr/strb sequence on their own effect objects. */
void freeze_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, FREEZE_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FREEZE_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

#pragma push
#pragma optimization_level 3
/* Initialize a generic-explosion effect object in place: install the base and
 * final vtables, zero the two fixed-point position pairs, the board cursor and
 * the draw flags, take a fresh slot id, set up the child d-list, copy the two
 * byte spawn parameters and the source position, allocate the 20-byte fx payload
 * at +68 and finish construction through generic_explosion_effect_spawn_child_sprite.
 * NOTE (same execution): lightning_bolt_effect_init (95% identical),
 * thunder_hammer_effect_init, fire_ball_effect_init, freeze_effect_init,
 * bridge_construction_effect_init, forrest_spawn_effect_init, space_laser_effect_init and
 * arrow_volley_effect_init build the same shared effect layout with other vtables, pools
 * and constants. */
s32 generic_explosion_effect_init(s32 effect, s32 origin, s32 params, s32 *unusedValue) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    s32 effectAddr;
    M2C_UNK d_list_init(void *);
    void fx_copy(void *, void *);
    void generic_explosion_effect_spawn_child_sprite(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK generic_explosion_effect_vtable;
    extern M2C_UNK g_explosion_effect_pool;
    extern s32 g_effect_slot_id_next;
    s32 *words = (s32 *)effect;
    s32 pos1Y;
    s32 pos1X;
    s32 pos0Y;
    s32 pos0X;
    s32 originY;
    s32 originX;
    *((M2C_UNK **)((u8 *)effect)) = &vtable_d_list_item;
    words[1] = 0;
    words[2] = 0;
    *((M2C_UNK **)((u8 *)effect)) = &base_effect_vtable;
    words[3] = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)(((u8 *)effect) + FREEZE_EFFECT_POS0), &pos0X, &pos0Y);
    words[7] = 0;
    words[8] = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)(((u8 *)effect) + FREEZE_EFFECT_POS1), &pos1X, &pos1Y);
    *((u16 *)(((u8 *)effect) + 52)) = 0;
    make_board_pos(((u8 *)effect) + FREEZE_EFFECT_BOARD_POS, 0, 0);
    ((u8 *)effect)[FREEZE_EFFECT_FLAGS] &= ~1;
    ((u8 *)effect)[FREEZE_EFFECT_FLAGS] &= ~2;
    ((u8 *)effect)[FREEZE_EFFECT_FLAGS] &= ~4;
    ((u8 *)effect)[FREEZE_EFFECT_FLAGS] &= ~8;
    if (((u8 *)effect) == 0) {
    }
    words[FREEZE_EFFECT_SLOT_ID / 4] = g_effect_slot_id_next++;
    *((M2C_UNK **)((u8 *)effect)) = &generic_explosion_effect_vtable;
    d_list_init(((u8 *)effect) + FREEZE_EFFECT_CHILD_LIST);
    ((u8 *)effect)[FREEZE_EFFECT_PARAM0] = ((u8 *)params)[0];
    ((u8 *)effect)[FREEZE_EFFECT_PARAM1] = ((u8 *)params)[1];
    effectAddr = effect;
    originX = *((s32 *)(origin + 4));
    fx_copy((void *)(effectAddr + FREEZE_EFFECT_VAL0), &originX);
    originY = *((s32 *)(origin + 8));
    fx_copy((void *)(effectAddr + FREEZE_EFFECT_VAL1), &originY);
    ((u8 *)effect)[LIGHTNING_BOLT_EFFECT_PARAM2] = 0;
    words[FREEZE_EFFECT_CHILD_OBJ / 4] = effect_alloc(20, &g_explosion_effect_pool, 138);
    generic_explosion_effect_spawn_child_sprite((u8 *)effect);
    return effectAddr;
}
#pragma pop
/* Generic-explosion effect teardown, vtable slot 00: restore the class vtable at +0,
 * free the child-object/anim-table handle at +68, drain the child sprite d-list at
 * +72 (node count at +84) from the front by calling each node's destroy method, then
 * release the list head. The handle is left in r0 by the preceding check, so
 * effect_free() is called with no explicit argument.
 * NOTE (same execution): generic_explosion_effect_slot_01 is this teardown plus a final
 * effect_free of the effect itself; crab_swarm_effect_slot_00, health_boost_trail_star_effect_slot_00,
 * monkey_swarm_effect_slot_00, upgrade_effect_slot_00, lightning_bolt_effect_slot_00 and
 * fire_ball_effect_slot_00 repeat it with other vtables and field offsets (some pop the
 * child list from the back instead). */
void *generic_explosion_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK generic_explosion_effect_vtable;
    void **child;
    void (**vtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, GENERIC_EXPLOSION_EFFECT_VTABLE) = &generic_explosion_effect_vtable;
    if (M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_ANIM_TABLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_front((u8 *)effect + EXPLOSION_EFFECT_CHILD_LIST);
            if (child != NULL) {
                vtable = (void (**)(void *))*child;
                vtable[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    d_list_destructor((u8 *)effect + EXPLOSION_EFFECT_CHILD_LIST);
    return effect;
}

/* Deleting-destructor vtable slot 01 for the explosion animation: free the effect
 * and return the same handle. The incoming pointer stays in r0 while it is saved to
 * r4 for the return, so the argument-less effect_free() consumes it implicitly.
 * NOTE (same execution): star_trail_animation_slot_01, unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_vmi_class_type_info_slot_00 emit the same
 * mov r4,r0 / bl effect_free / mov r0,r4 stream. */
s32 explosion_animation_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/* Generic-explosion effect destructor (vtable slot 01): restore the class vtable,
 * free the child-object/anim-table handle at +68, drain the child sprite d_list at
 * +72 through each node's destroy method, then release the list head and free the
 * effect itself. The handle is left in r0 by the preceding check, so effect_free()
 * is called with no explicit argument.
 * NOTE (same execution): generic_explosion_effect_slot_00 is this same teardown without
 * the final effect_free; crab_swarm_effect_slot_01 and the other effect slot_01
 * destructors repeat it with other vtables and field offsets. */
void *generic_explosion_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK generic_explosion_effect_vtable;
    void **child;
    void (**vtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, GENERIC_EXPLOSION_EFFECT_VTABLE) = &generic_explosion_effect_vtable;
    if (M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_ANIM_TABLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_front((u8 *)effect + EXPLOSION_EFFECT_CHILD_LIST);
            if (child != NULL) {
                vtable = (void (**)(void *))*child;
                vtable[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    d_list_destructor((u8 *)effect + EXPLOSION_EFFECT_CHILD_LIST);
    effect_free(effect);
    return effect;
}

/* Effect kind 48's spawn handler: allocate the 92-byte generic-explosion effect from
 * the explosion pool, copy the caller's in/out param into a local and pass it, the fx
 * position and the two byte parameters to generic_explosion_effect_init. Returns early
 * if the arena cannot allocate.
 * NOTE (same execution): arrow_volley_effect_setup, crab_swarm_effect_setup,
 * flash_effect_spawn and coconut_storm_effect_spawn use the same allocate / copy-param /
 * init skeleton with other block sizes, tags, ids and initializers. */
void generic_explosion_effect_spawn(M2C_UNK fxPos, M2C_UNK byteParams, s32 *inOutValue) {
    extern M2C_UNK g_explosion_effect_pool;
    s32 paramCopy;
    s32 effect;

    effect = effect_alloc(GENERIC_EXPLOSION_EFFECT_BLOCK_SIZE, &g_explosion_effect_pool, GENERIC_EXPLOSION_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    paramCopy = *inOutValue;
    generic_explosion_effect_init(effect, fxPos, byteParams, &paramCopy);
}

void generic_explosion_effect_slot_02(void *effect) {
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    s32 get_widget_anim(s32, s32);
    s32 *animTable;
    s32 index;
    void *child;

    /* Seeds the parent's five-handle animation table at +68 from widget animations
     * 1241..1245, then hands that table to every child of the +76 list. Each child
     * stores it at +12 and configures its +16 render block through
     * sprite_configure_render; children link through their +4 next pointer.
     * NOTE (same execution): forrest_spawn_effect_slot_02,
     * bridge_construction_effect_slot_02 and health_boost_trail_star_effect_slot_02
     * run the same handle/store/render/next walk with other graphic ids and offsets;
     * generic_explosion_effect_slot_03 clears these same fields. */
    index = 0;
    do {
        (*(s32 **)((char *)effect + EXPLOSION_EFFECT_ANIM_TABLE))[index] = get_widget_anim(index + EXPLOSION_ANIM_BASE, 0);
        index++;
    } while (index < EXPLOSION_ANIM_COUNT);
    child = *(void **)((char *)effect + EXPLOSION_EFFECT_CHILD_HEAD);
    if (child == NULL) {
        return;
    }
    do {
        animTable = *(s32 **)((char *)effect + EXPLOSION_EFFECT_ANIM_TABLE);
        *(s32 **)((char *)child + EXPLOSION_SPRITE_ANIM_TABLE) = animTable;
        if (animTable != NULL) {
            sprite_configure_render((char *)child + EXPLOSION_SPRITE_RENDER, **(s32 **)((char *)child + EXPLOSION_SPRITE_ANIM_TABLE), 0);
        }
        child = *(void **)((char *)child + EXPLOSION_SPRITE_NEXT);
    } while (child != NULL);
}

void generic_explosion_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    /* Vtable slot 03: clear the parent's widget-anim handle table at +68 and
       detach every child sprite in the +76 list by clearing its +12 back-pointer.
       SAME EXECUTION: arrow_volley_effect_slot_03,
       health_boost_trail_star_effect_slot_03 and bridge_construction_effect_slot_03
       run the same clear-table / walk-children skeleton with their own table
       sizes and field offsets. */
    for (i = 0; i < EXPLOSION_ANIM_COUNT; i++) {
        ((s32 **)(effect))[EXPLOSION_EFFECT_ANIM_TABLE / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + EXPLOSION_EFFECT_CHILD_HEAD);
    while (child != NULL) {
        *(s32 *)((u8 *)child + EXPLOSION_SPRITE_ANIM_TABLE) = 0;
        child = *(void **)((u8 *)child + EXPLOSION_SPRITE_NEXT);
    }
}

void generic_explosion_effect_update_from_unit(void *);
/* Spawn the generic-explosion effect's 92-byte child sprite: allocate it from the
 * shared pool, install the animation vtable and the parent's anim-table handle, clear
 * its render state, set full intensity and white colour, append it to the parent's
 * child list, then refresh the parent's fixed-point position from its query unit.
 * NOTE (same execution): the inline fire-ball particle spawn in fire_ball_effect_slot_04
 * (main_02017434.c) and the child-sprite spawns in main_0201A2DC.c, main_02018400.c and
 * menu_entry setup (main_02014A48.c) build the same d-list sprite node. */
void generic_explosion_effect_spawn_child_sprite(void *effect) {
    extern M2C_UNK vtable_d_list_item, explosion_animation_vtable, g_explosion_effect_pool;
    s32 whiteColor[2];
    void *child;
    child = (void *)effect_alloc(92, &g_explosion_effect_pool, 208);
    if (child != 0) {
        s32 animTable = M2C_FIELD(effect, s32 *, EXPLOSION_EFFECT_ANIM_TABLE);
        M2C_FIELD(child, M2C_UNK **, 0) = &vtable_d_list_item;
        M2C_FIELD(child, s32 *, 4) = 0;
        M2C_FIELD(child, s32 *, 8) = 0;
        M2C_FIELD(child, M2C_UNK **, 0) = &explosion_animation_vtable;
        mem_fill_words(0, (u8 *)child + EXPLOSION_SPRITE_RENDER, 60);
        M2C_FIELD(child, s32 *, EXPLOSION_SPRITE_ANIM_TABLE) = animTable;
        M2C_FIELD(child, u8 *, EXPLOSION_SPRITE_READY) = 1;
        M2C_FIELD(child, s32 *, EXPLOSION_SPRITE_FRAME) = 0;
        M2C_FIELD(child, s32 *, EXPLOSION_SPRITE_LIMIT) = 5;
        M2C_FIELD(child, s32 *, EXPLOSION_SPRITE_DELAY) = 0;
    }
    sprite_set_shade((u8 *)child + EXPLOSION_SPRITE_RENDER, 31);
    color3_init(whiteColor, 31, 31, 31);
    sprite_set_rgb555((u8 *)child + EXPLOSION_SPRITE_RENDER, whiteColor);
    d_list_push_back((u8 *)effect + EXPLOSION_EFFECT_CHILD_LIST, child);
    generic_explosion_effect_update_from_unit(effect);
}

#pragma push
#pragma optimization_level 3
/* Per-frame update for the generic-explosion effect: reproject each child
 * sprite's screen Y, tick its delay/frame counters, and report when the effect
 * or any child has finished. */
s32 generic_explosion_effect_slot_04(void *effect) {
    M2C_UNK sprite_refresh_screen_y(s32, void *, s16);
    void *child;
    void *nextChild;
    s32 delay;
    s32 childFinished;

    if (((u32)(*((u8 *)effect + EXPLOSION_EFFECT_FLAGS) << 30) >> 31) == 0) {
        return 0;
    }
    child = *(void **)((char *)effect + EXPLOSION_EFFECT_CHILD_HEAD);
    childFinished = 0;
    if (child != NULL) {
        do {
            nextChild = *(void **)((char *)child + EXPLOSION_SPRITE_NEXT);
            sprite_refresh_screen_y((s32)((char *)child + EXPLOSION_SPRITE_RENDER), (char *)effect + EXPLOSION_EFFECT_POS0, *(s16 *)((char *)effect + EXPLOSION_EFFECT_Y_OFFSET));
            delay = *(s32 *)((char *)child + EXPLOSION_SPRITE_DELAY);
            if (delay == 0) {
                *(s32 *)((char *)child + EXPLOSION_SPRITE_DELAY) = 1;
                goto inc;
            }
            *(s32 *)((char *)child + EXPLOSION_SPRITE_DELAY) = delay - 1;
            childFinished = 0;
            goto cont;
        inc:
            delay = *(s32 *)((char *)child + EXPLOSION_SPRITE_FRAME);
            *(s32 *)((char *)child + EXPLOSION_SPRITE_FRAME) = delay + 1;
            childFinished = (delay >= *(s32 *)((char *)child + EXPLOSION_SPRITE_LIMIT));
        cont:
            child = nextChild;
        } while (child != NULL);
    }
    *(s32 *)((char *)effect + EXPLOSION_EFFECT_FRAME) += 1;
    if (((u32)(*((u8 *)effect + EXPLOSION_EFFECT_FLAGS) << 31) >> 31) != 0 || childFinished != 0) {
        return 1;
    }
    return 0;
}
#pragma pop
/* Draws the generic-explosion effect's billboards: uploads the palette/texture
   atlas, writes the screen-origin GX FIFO registers, then walks the child sprite
   list and sizes each child's quad from its texture. Same execution as the other
   slot_05 drawers (coconut_storm_effect_slot_05, freeze_effect_slot_05,
   build_construction_effect_slot_05). */
void generic_explosion_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    EffectDrawFlags *flags;
    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *spriteManager;
    void *textureAtlas;
    void *child;
    void *sprite;
    void **spriteList;
    void *texture;
    s32 screenX, screenY, index;
    u16 width, height;

    point2d_init(screenPos);
    flags = (EffectDrawFlags *)((u8 *)effect + 64);
    if (!flags->active)
        return;
    if (flags->fixedScreenPos) {
        screenPos[2] = M2C_FIELD(effect, s16 *, 60);
        screenPos[3] = M2C_FIELD(effect, s16 *, 62);
    } else if (!is_world_point_visible((u8 *)effect + 16, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(effect, spriteManager))
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(paletteInfo, void **, 8), void **, 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 2;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(31);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    child = M2C_FIELD(effect, void **, 76);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 88) != 0 && (spriteList = M2C_FIELD(child, void ***, 12)) != NULL && *spriteList != NULL &&
                M2C_FIELD(child, s32 *, 76) < M2C_FIELD(child, s32 *, 80)) {
                index = M2C_FIELD(child, s32 *, 76);
                sprite = spriteList[index];
                texture = M2C_FIELD(sprite, void **, 0);
                width = M2C_FIELD(texture, u16 *, 4);
                height = M2C_FIELD(texture, u16 *, 6);
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos((u8 *)child + 16, spriteSize);
                sprite_configure_render((u8 *)child + 16, sprite, 0);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit((u8 *)child + 16);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

#pragma scheduling off
/* Same execution as space_laser_effect_update_from_unit (main_0201F140.c): fetch the effect object of
   arg0+88, scale its fixed-point coordinates and push them into arg0+20/24.
   This one carries a second (Y) coordinate (spbuf[5]) via product2. */
void generic_explosion_effect_update_from_unit(void *arg0) {
    s32 get_current_ref(void);
    s32 same_unit_ref(void *, s32);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void *get_unit_world_pos(void *, s32);
    void fx_copy(void *, void *);
    void fx_accumulate(void *, void *, void *);
    s32 var_r0;
    void *temp_r5;
    void *temp_r6;
    s16 product;
    s16 product2;
    u32 sp[8];

    var_r0 = same_unit_ref((u8 *)arg0 + 88, get_current_ref()) == 0;
    if (var_r0 == 0)
        return;
    temp_r5 = get_entity_at_query_pos((u8 *)arg0 + 88);
    if (temp_r5 == 0)
        return;
    if (has_distinct_parent_ref() != 0)
        return;
    copy_byte_board_pos(&sp[6], catalog_get_part_offset(M2C_FIELD(temp_r5, s32 *, 224)));
    temp_r6 = get_unit_world_pos(temp_r5, (product = ((u8 *)sp)[28] * 24, product2 = ((u8 *)sp)[29] << 4, 0));
    sp[0] = M2C_FIELD(temp_r6, u32 *, 4);
    fx_copy((u8 *)arg0 + 20, &sp[0]);
    sp[1] = M2C_FIELD(temp_r6, u32 *, 8);
    fx_copy((u8 *)arg0 + 24, &sp[1]);
    sp[5] = (product >> 1) << 12;
    fx_accumulate(&sp[4], (u8 *)arg0 + 20, &sp[5]);
    sp[3] = (product2 >> 1) << 12;
    fx_accumulate(&sp[2], (u8 *)arg0 + 24, &sp[3]);
}
#pragma scheduling on
/* Initialize the shared base of a generic-explosion effect in place: chain the
 * d-list-item, base-effect and final class vtables, clear the d-list links, store
 * the owning kind, zero the two fixed-point vectors and the board cursor, clear
 * the sprite list and initialise the child d-list. The caller allocates the block.
 * NOTE (same execution): space_laser_effect_init_base, roar_effect_construct and func_020197d4 run the
 * identical body, differing only in the final vtable installed at +0. */
M2C_UNK generic_explosion_effect_init_base(s32 effect, M2C_UNK owner) {
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK generic_explosion_effect_vtable;
    void *self = (void *)effect;

    M2C_FIELD(self, M2C_UNK **, GENERIC_EXPLOSION_EFFECT_VTABLE) = &vtable_d_list_item;
    M2C_FIELD(self, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(self, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(self, M2C_UNK **, GENERIC_EXPLOSION_EFFECT_VTABLE) = &base_effect_vtable;
    M2C_FIELD(self, s32 *, FX_OBJ_KIND) = owner;
    fx_vec_init((u8 *)self + FX_OBJ_POS0);
    fx_vec_init((u8 *)self + FX_OBJ_POS1);
    point2d_init((u8 *)self + FX_OBJ_BOARD_POS);
    M2C_FIELD(self, M2C_UNK **, GENERIC_EXPLOSION_EFFECT_VTABLE) = &generic_explosion_effect_vtable;
    M2C_FIELD(self, s32 *, EXPLOSION_EFFECT_ANIM_TABLE) = 0;
    d_list_init((u8 *)self + EXPLOSION_EFFECT_CHILD_LIST);
    return effect;
}

void generic_explosion_effect_create_from_ref(M2C_UNK ownerRef) {
    M2C_UNK generic_explosion_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_explosion_effect_pool;
    s32 effectAddr;

    /* Effect kind 48's reference-construction callback: allocate a 92-byte block
     * from the generic-explosion pool and build its base skeleton for the owner
     * ref; do nothing if the allocation fails. SAME EXECUTION as
     * freeze_effect_create_from_ref, space_laser_effect_create_from_ref,
     * cluster_bomb_effect_create_from_ref and the other *_create_from_ref
     * callbacks, which run this same allocate / null-guard / init_base sequence
     * with different pools, sizes, ids and constructors. */
    effectAddr = effect_alloc(GENERIC_EXPLOSION_EFFECT_BLOCK_SIZE, &g_explosion_effect_pool, GENERIC_EXPLOSION_EFFECT_REF_ALLOC_ID);
    if (effectAddr == 0) {
        return;
    }
    generic_explosion_effect_init_base(effectAddr, ownerRef);
}

/* Vtable slot 00 of explosion_animation_vtable: the default (no-op) virtual method
 * of a generic-explosion child sprite; the child is animated through its render
 * state and anim-table fields, so this slot has nothing to do, but it must exist
 * to keep the class's vtable layout intact.
 * SAME EXECUTION as every other empty vtable stub (spawn_animation_slot_00,
 * crab_swarm_animation_slot_00, fire_ball_animation_slot_00,
 * draw_box_effect_noop_slot_03, sim_combat_hold_position_entity_command_slot_05):
 * just `bx lr`. */
void explosion_animation_slot_00(void) {
}

/* Vtable slot 09 of the generic-explosion effect: force the effect to finish by
 * raising the done bit in its EffectDrawFlags byte (EXPLOSION_EFFECT_FLAGS),
 * leaving the other flag bits untouched.
 * NOTE (same execution): arrow_high_light_effect_slot_09, bridge_construction_effect_slot_09,
 * thunder_hammer_effect_slot_09, roar_effect_slot_09 and jiggle_effect_slot_09
 * are byte-identical done-bit setters on the same shared flag byte. */
void generic_explosion_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, EXPLOSION_EFFECT_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, EXPLOSION_EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Vtable slot 08 of the generic explosion effect: raise bit 1 (EFFECT_STATUS_FLAG_SLOT_08)
   in the effect's shared status flag byte at +64. NOTE (same execution):
   earth_quake_effect_slot_08, cluster_bomb_effect_slot_08 and victory_effect_slot_08
   run this identical ldrb/orr/strb sequence on their own effect objects. */
void generic_explosion_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_08);
}

/* Construct a health-boost trail-star effect in place: install its base and
 * effect vtables, zero the two fixed-point coordinate pairs, board cursor and
 * draw flags, take a fresh slot id, copy the spawn values and parameters in,
 * and allocate its three-sprite array handle. Same execution as the other
 * effect constructors (artillery_effect_init, coconut_storm_effect_init,
 * arrow_volley_effect_init, roar_effect_init, upgrade_effect_init), which build the same
 * layout with different vtables, payload sizes and spawn kinds. */
M2C_UNK health_boost_trail_star_effect_init(s32 effectAddr, M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, health_boost_trail_star_effect_vtable, g_health_boost_trail_star_effect_alloc_tag;
    extern s32 g_effect_slot_id_next;
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    void fx_copy(void *, void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    s32 copiedValue, pos1Y, pos1X, pos0Y, pos0X, fxVal1, fxVal0;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)fxData;
    u8 *bytes = (u8 *)byteParams;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0; pos0Y = 0;
    vector2f_init_xy((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0; pos1Y = 0;
    vector2f_init_xy((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &health_boost_trail_star_effect_vtable;
    d_list_init((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_LIST);
    fx_vec_init((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_VEC);
    fxVal0 = src[1]; fx_copy((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_VAL0, &fxVal0);
    fxVal1 = src[2]; fx_copy((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_VAL1, &fxVal1);
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_PARAM0) = bytes[0];
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_PARAM1) = bytes[1];
    copiedValue = *valuePtr; fx_copy((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_VAL2, &copiedValue);
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES) = 0;
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_LINKED_ID) = 0;
    M2C_FIELD(effect, s32 *, 96) = 0;
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES) = effect_alloc(12, &g_health_boost_trail_star_effect_alloc_tag, 240);
    return effectAddr;
}

void *health_boost_trail_star_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK health_boost_trail_star_effect_vtable;
    void **child;
    void (**destroy)(void *);

    /* Destructor slot 00: reinstalls the trail-star vtable, releases the sprite-handle
     * array at +68, virtually destroys and drains the child d-list at +72 (back-to-front
     * via d_list_pop_back), then clears it, but leaves the effect object itself alive.
     * Same execution as health_boost_trail_star_effect_slot_01 minus its final effect_free,
     * and as the other *_effect_slot_00 destructors documented in common.h. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &health_boost_trail_star_effect_vtable;
    if (M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_back(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_LIST);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_LIST);
    return effect;
}

/* Deleting-destructor vtable slot 01 for the star-trail animation: free the effect
 * and return the same handle. The incoming pointer stays in r0 while it is saved to
 * r4 for the return, so the argument-less effect_free() consumes it implicitly.
 * NOTE (same execution): explosion_animation_slot_01, unit_container_effect_delete,
 * movie_vram_transfer_slot_01 and cxxabiv1_vmi_class_type_info_slot_00 emit the same
 * mov r4,r0 / bl effect_free / mov r0,r4 stream. */
s32 star_trail_animation_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}
