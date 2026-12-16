/* 28 functions from 0x02017434 to 0x02018400 (main), found by ds-decomp. */
#include "common.h"

/* Per-frame update for the fire-ball effect spawner. While mode (+84) is below 5
 * it allocates a 136-byte child particle from the shared pool (fire_ball_effect_pool),
 * installs fire_ball_particle_vtable, seeds its position, colour and animation
 * from the parent and links it into the child list at +72. It then walks the
 * list at +76, advancing each child's transform and frame counter (+76 toward
 * its duration +88), refreshing its colour/animation and destroying expired
 * children through the vtable. Finally it ticks the frame counter at +32 and
 * the spawn counter at +104, and returns whether the effect is finished.
 *
 * Same execution pattern as the other multi-particle spawner slot_04 updates
 * (coconut_storm_effect_slot_04, crab_swarm_effect_slot_04): allocate a child,
 * advance and cull the child list, then report completion. Only the particle
 * template and the spawn parameters differ.
 */
s32 fire_ball_effect_slot_04(void *effect) {
    void fire_ball_effect_update_from_unit(s32);
    void vector2f_init_xy(void *, s32 *, s32 *);
    s32 effect_alloc(s32, s32 *, s32);
    void mem_fill_words(s32, void *, s32);
    void fx_vec_init(void *);
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_negate(s32 *, s32 *);
    void fx_accumulate(void *, s32, s32 *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_pos(void *, void *);
    void sprite_set_alpha(void *, s32);
    void d_list_push_back(void *, void *);
    void fx_pos_init_from_entity(void *, void *);
    void vec2_sub(void *, void *, void *);
    void vec2_scale(void *, void *, void *);
    void d_list_remove(void *, void *);
    s32 fx_greater(void *, s32 *);
    s32 fx_less(void *, s32 *);
    extern M2C_UNK fire_ball_effect_pool, vtable_d_list_item, fire_ball_particle_vtable, g_fire_ball_drift_min;
    u8 animParams[12], sp7c[12], sp70[12], sp64[12], sp58[12];
    s32 sp54, sp50;
    u8 colorBuf[8];
    s32 sp44, sp40, sp3c, sp38, sp34, sp30, sp2c, sp28, sp24, sp20, sp1c, sp18, sp14, sp10, spC, sp8, sp4, sp0, index, speed, particle,
        ownerId, mode, expired;
    void *node, *nextNode;
    fire_ball_effect_update_from_unit((s32)effect);
    mode = *(s32 *)((u8 *)effect + 84);
    if (mode < 5) {
        sp54 = 0;
        sp50 = 0;
        vector2f_init_xy(animParams, &sp54, &sp50);
        index = -1;
        speed = 200;
        if (mode == 4) {
            mode = -1;
            index = 3;
            speed = 220;
        }
        particle = effect_alloc(136, (s32 *)&fire_ball_effect_pool, 352);
        if (particle) {
            ownerId = *(s32 *)((u8 *)effect + 68);
            *(s32 *)particle = (s32)&vtable_d_list_item;
            *(s32 *)(particle + 4) = 0;
            *(s32 *)(particle + 8) = 0;
            *(s32 *)particle = (s32)&fire_ball_particle_vtable;
            mem_fill_words(0, (void *)(particle + 16), 60);
            fx_vec_init((void *)(particle + 104));
            fx_vec_init((void *)(particle + 116));
            *(s32 *)(particle + 12) = ownerId;
            *(s32 *)(particle + 88) = 9;
            *(s32 *)(particle + 76) = 0;
            *(s32 *)(particle + 80) = 0;
            *(s32 *)(particle + 92) = index;
            *(s32 *)(particle + 100) = mode;
            *((u8 *)particle + 97) = 1;
            *((u8 *)particle + 96) = 0;
            sp44 = *(s32 *)((u8 *)effect + FB_EFFECT_POS_X);
            fx_copy(particle + 108, &sp44);
            sp40 = *(s32 *)((u8 *)effect + FB_EFFECT_POS_Y);
            fx_copy(particle + 112, &sp40);
            sp34 = *(s32 *)((u8 *)&g_fire_ball_drift_min + 8);
            fx_copy(particle + 128, &sp34);
            sp38 = *(s32 *)((u8 *)&g_fire_ball_drift_min + 4);
            fx_negate(&sp3c, &sp38);
            fx_copy(particle + 132, &sp3c);
        }
        sprite_set_shade((void *)(particle + 16), 31);
        color3_init(colorBuf, 31, 31, 31);
        sprite_set_rgb555((void *)(particle + 16), colorBuf);
        sprite_set_pos((void *)(particle + 16), animParams);
        sprite_set_alpha((void *)(particle + 16), speed);
        d_list_push_back((u8 *)effect + 72, (void *)particle);
    }
    node = *(void **)((u8 *)effect + FB_EFFECT_CHILD_LIST);
    fx_pos_init_from_entity(sp7c, (u8 *)effect + 16);
    while (node) {
        nextNode = *(void **)((u8 *)node + FB_CHILD_NEXT);
        vec2_sub(sp64, (u8 *)effect + 16, (u8 *)node + 104);
        vec2_scale(sp70, sp64, (u8 *)node + 128);
        sp30 = *(s32 *)(sp70 + 4);
        fx_copy((s32)((u8 *)node + 120), &sp30);
        sp2c = *(s32 *)(sp70 + 8);
        fx_copy((s32)((u8 *)node + 124), &sp2c);
        sprite_set_pos((u8 *)node + 16, (u8 *)node + 116);
        *(s32 *)((u8 *)node + FB_CHILD_FRAME_INDEX) = *(s32 *)((u8 *)node + 76);
        if (*((u8 *)node + 97)) {
            if (*(s32 *)((u8 *)node + FB_CHILD_FRAME_INDEX) == *(s32 *)((u8 *)node + 100))
                *((u8 *)node + 97) = 0;
            else
                ++*(s32 *)((u8 *)node + 76);
            if (*(s32 *)((u8 *)node + 92) > -1 && *(s32 *)((u8 *)node + 76) >= *(s32 *)((u8 *)node + 88))
                *(s32 *)((u8 *)node + 76) = *(s32 *)((u8 *)node + 92);
        }
        if (*(s32 *)((u8 *)node + FB_CHILD_FRAME_INDEX) >= *(s32 *)((u8 *)node + 88)) {
            *((u8 *)node + 96) = 0;
            expired = 1;
        } else {
            if (*(s32 *)((u8 *)node + FB_CHILD_FRAME_INDEX) >= 0) {
                sp10 = *(s32 *)((u8 *)&g_fire_ball_drift_min + 8);
                if (fx_greater((u8 *)node + 128, &sp10)) {
                    sp14 = *(s32 *)((u8 *)&g_fire_ball_drift_min + 4);
                    fx_negate(&sp18, &sp14);
                    fx_copy((s32)((u8 *)node + 132), &sp18);
                } else {
                    sp1c = *(s32 *)&g_fire_ball_drift_min;
                    if (fx_less((u8 *)node + 128, &sp1c)) {
                        sp20 = *(s32 *)((u8 *)&g_fire_ball_drift_min + 4);
                        fx_copy((s32)((u8 *)node + 132), &sp20);
                    }
                }
                sp24 = *(s32 *)((u8 *)node + 132);
                fx_accumulate(&sp28, (s32)((u8 *)node + 128), &sp24);
                if (*(s32 *)((u8 *)node + 92) > -1)
                    sprite_set_pos((u8 *)node + 16, (u8 *)node + 116);
                else {
                    vec2_scale(sp58, (u8 *)node + 116, (u8 *)node + 128);
                    sprite_set_pos((u8 *)node + 16, sp58);
                }
                *((u8 *)node + 96) = 1;
            }
            expired = 0;
        }
#pragma cplusplus on
        struct TmpV {
            virtual void v0();
            virtual void v1();
        };
        if (expired) {
            d_list_remove((u8 *)effect + 72, node);
            if (node)
                ((TmpV *)node)->v1();
        }
#pragma cplusplus reset
        node = nextNode;
    }
    ++*(s32 *)((u8 *)effect + 32);
    if (*(s32 *)((u8 *)effect + FX_OBJ_STEP_COUNT) > 0) {
        sp0 = *(s32 *)((u8 *)effect + FX_OBJ_STEP_X);
        fx_accumulate(&sp4, (s32)((u8 *)effect + FB_EFFECT_POS_X), &sp0);
        sp8 = *(s32 *)((u8 *)effect + FX_OBJ_STEP_Y);
        fx_accumulate(&spC, (s32)((u8 *)effect + FB_EFFECT_POS_Y), &sp8);
        --*(s32 *)((u8 *)effect + FX_OBJ_STEP_COUNT);
    }
    return *(s32 *)((u8 *)effect + 84) == 0 || *((u8 *)effect + 88) != 0 || (((u32)(*((u8 *)effect + FIRE_BALL_EFFECT_FLAGS) << 31) >> 31) != 0) ||
           *(s32 *)((u8 *)effect + FX_OBJ_STEP_COUNT) == 0;
}

#pragma scheduling off
void fire_ball_effect_slot_05(void *effect, s32 unused1, s32 unused2, s32 unused3) {
    /* Draws the fire-ball effect: projects the effect to screen space, uploads its
     * palette, programs the GX vertex-attribute FIFOs (including a rotation matrix
     * built from the effect's angle), then refreshes the texture rectangle and
     * byte-board position of every child in the effect's +76 list.
     * Same execution as e_attack_effect_slot_05, lightning_bolt_effect_slot_05,
     * coconut_storm_effect_slot_05, space_laser_effect_slot_05 and
     * spell_icons_armour_effect_slot_05 (only constants and field offsets differ). */
    void point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(s32);
    void fx_sin(void *, void *);
    void fx_cos(void *, void *);
    void func_0210937c(void *, s32, s32);
    void gx_mult_mtx33(void *);
    int sprite_configure_render(void *, s32, s32);
    void init_byte_board_pos(void *, u32, u32);
    void sprite_set_size_from_byte_pos(void *, void *);
    void sprite_submit(void *);
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 paletteInfo[8];
    s16 unusedPad[2];
    u8 screenPos[8];
    s32 sinValue, cosValue, angleForSin, angleForCos;
    u8 rotMatrix[40];
    u8 spriteSize[8];
    void *spriteManager;
    void *child;
    u32 height, width;
    void *texture, *textureList;
    void *textureAtlas;
    void **spriteHandle;
    volatile u32 *reg454;
    (void)unused1;
    (void)unused2;
    (void)unused3;
    point2d_init(screenPos);
    if (!is_world_point_visible((u8 *)effect + 16, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(effect, spriteManager))
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(paletteInfo, void **, 8), void **, 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    reg454 = (volatile u32 *)GX_FIFO_454;
    reg454[0] = 0;
    {
        s32 screenXFixed = *(s16 *)(screenPos + 4) << 12;
        s32 screenYFixed = *(s16 *)(screenPos + 6) << 12;
        reg454[7] = screenXFixed;
        reg454[7] = screenYFixed;
        reg454[7] = 0;
    }
    angleForSin = M2C_FIELD(effect, s32 *, 28);
    fx_sin(&sinValue, &angleForSin);
    angleForCos = M2C_FIELD(effect, s32 *, 28);
    fx_cos(&cosValue, &angleForCos);
    func_0210937c(rotMatrix + 4, sinValue, cosValue);
    gx_mult_mtx33(rotMatrix + 4);
    child = M2C_FIELD(effect, void **, 76);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 96) && (spriteHandle = M2C_FIELD(child, void ***, 12)) != NULL && (textureList = *spriteHandle) != NULL) {
                textureList = ((u32 *)spriteHandle)[M2C_FIELD(child, s32 *, 80)];
                sprite_configure_render((u8 *)child + 16, (s32)textureList, 0);
                texture = *(void **)textureList;
                width = M2C_FIELD(texture, u16 *, 4);
                height = M2C_FIELD(texture, u16 *, 6);
                if (width > 8)
                    width = (u16)(width - 1);
                if (height > 8)
                    height = (u16)(height - 1);
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos((u8 *)child + 16, spriteSize);
                M2C_FIELD(child, s32 *, 44) = M2C_FIELD(texture, s16 *, 0) << 12;
                M2C_FIELD(child, s32 *, 48) = M2C_FIELD(texture, s16 *, 2) << 12;
                M2C_FIELD(child, s32 *, 52) = (M2C_FIELD(texture, s16 *, 0) + width) << 12;
                M2C_FIELD(child, s32 *, 56) = (M2C_FIELD(texture, s16 *, 2) + height) << 12;
                M2C_FIELD(child, u16 *, 40) = M2C_FIELD(textureList, u8 *, 15);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit((u8 *)child + 16);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Same execution as generic_explosion_effect_update_from_unit (main_020192F8.c) and space_laser_effect_update_from_unit
 * (main_0201F140.c): fetch the effect object at arg0+108, scale its fixed-point
 * coordinates and push them into arg0+20/24. This one carries a second (Y)
 * coordinate (sp18[5]) via product2. */
#pragma scheduling off
void fire_ball_effect_update_from_unit(s32 effect) {
    M2C_UNK fx_copy(s32, s32 *);
    void fx_accumulate(void *, s32, s32 *);
    void *get_unit_world_pos(s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    s32 has_distinct_parent_ref();
    void *catalog_get_part_offset(void *);
    void copy_byte_board_pos(void *, void *);
    u8 boardPos[8];
    s32 offsetX;
    s32 accumX;
    s32 offsetY;
    s32 accumY;
    s32 worldY;
    s32 worldX;
    s32 queriedEntity;
    void *worldPos;
    s16 partOffsetX;
    s16 partOffsetY;
    s32 refDiffers;

    /* Refresh a fire-ball effect's live fixed-point position from the unit named by its
     * +108 query slot: if that unit exists and differs from the current ref, copy its
     * world point and add the half-tile part-shape offset into +20/+24.
     * NOTE (same execution): lightning_bolt_effect_update_from_unit, generic_explosion_effect_update_from_unit,
     * func_0200f958 and cluster_bomb_effect_spawn_sprite run the same query/entity/
     * part-offset block with other field offsets. */
    if (same_unit_ref(effect + FB_EFFECT_QUERY_POS, get_current_ref()) == 0) refDiffers = 1;
    else refDiffers = 0;
    if (refDiffers == 0) return;
    queriedEntity = get_entity_at_query_pos(effect + FB_EFFECT_QUERY_POS);
    if (queriedEntity == 0) return;
    if (has_distinct_parent_ref() != 0) return;
    copy_byte_board_pos(boardPos, catalog_get_part_offset(M2C_FIELD(queriedEntity, void **, SIM_ENT_INFO_PTR)));
    worldPos = get_unit_world_pos(queriedEntity, (partOffsetX = boardPos[4] * 24, partOffsetY = boardPos[5] << 4, 0));
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy(effect + FB_EFFECT_POS_X, &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy(effect + FB_EFFECT_POS_Y, &worldY);
    offsetX = (partOffsetX >> 1) << 12;
    fx_accumulate(&accumX, effect + FB_EFFECT_POS_X, &offsetX);
    offsetY = (partOffsetY >> 1) << 12;
    fx_accumulate(&accumY, effect + FB_EFFECT_POS_Y, &offsetY);
}
#pragma scheduling on
/* Initialise the shared 128-byte fire-ball effect object: build the standard
   effect skeleton (vtable chain, owning kind, fixed-point vectors, board cursor,
   child d-list) and finish by installing the fire-ball effect vtable.
   Same execution as crab_swarm_effect_init_base, bridge_construction_effect_init_base,
   func_0201de64 (monkey swarm), func_02018d84 (forrest spawn) and build_construction_effect_init_base
   (build construction b5) — the same skeleton with a different vtable. */
s32 fire_ball_effect_init_base(s32 effect, s32 owner) {
    void d_list_init(void *);
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK fire_ball_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = owner;
    fx_vec_init((void *)(effect + 16));
    fx_vec_init((void *)(effect + 40));
    point2d_init((void *)(effect + 56));
    M2C_FIELD(effect, M2C_UNK **, 0) = &fire_ball_effect_vtable;
    M2C_FIELD(effect, s32 *, 68) = 0;
    d_list_init((void *)(effect + 72));
    fx_vec_init((void *)(effect + 92));
    fx_vec_init((void *)(effect + 112));
    return effect;
}

/* Allocate the 128-byte fire-ball base effect and initialise it with the
 * caller's owner id; silently returns when the shared arena is full.
 * NOTE (same execution): monkey_swarm_base_create,
 * health_boost_trail_star_base_create and the other registered base_create
 * handlers allocate a different object size and forward to their own init_base. */
void fire_ball_base_create(M2C_UNK owner) {
    M2C_UNK fire_ball_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK fire_ball_effect_pool;
    s32 effect;

    effect = effect_alloc(128, &fire_ball_effect_pool, 479);
    if (effect == 0) {
        return;
    }
    fire_ball_effect_init_base(effect, owner);
}

/* Vtable slot 0 (base, non-freeing destructor) of the fire-ball animation:
   intentionally empty - this slot releases and initialises nothing.
   NOTE (same execution): every base-object slot_00 in the effect/animation/event
   vtables is this same bare `bx lr` (flash_effect_slot_00,
   registered_create_info_slot_00, do_res_default_setup_slot_00, effect_slot_00,
   and the other animation slot_00 stubs); slot_01 does the actual cleanup. */
void fire_ball_animation_slot_00(void) {
}

void fire_ball_effect_slot_09(void *effect) {
    /* Vtable slot 09 of the fire-ball effect: raise EFFECT_FLAG_DONE in the
       effect's FIRE_BALL_EFFECT_FLAGS byte, leaving the other flag bits intact.
       NOTE (same execution): thunder_hammer_effect_slot_09, roar_effect_slot_09,
       jiggle_effect_slot_09 and generic_explosion_effect_slot_09 are byte-identical
       set-done-bit wrappers on the same shared EffectDrawFlags byte. */
    M2C_FIELD(effect, u8 *, FIRE_BALL_EFFECT_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, FIRE_BALL_EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Vtable slot 08 of the fire-ball effect: raise EFFECT_FLAG_ACTIVE in the
   effect's FIRE_BALL_EFFECT_FLAGS byte at +64, marking the effect active for
   rendering. NOTE (same execution): cluster_bomb_effect_slot_08,
   victory_effect_slot_08, arrow_volley_effect_slot_08 and the other effects'
   slot_08 handlers set this same bit on their own objects; slot_09 sets a
   different flag instead. */
void fire_ball_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, FIRE_BALL_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FIRE_BALL_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Initialise a 72-byte flash effect: install the shared effect layout and the
   flash_effect_vtable, seed the two fixed-point values from the spawn data, copy
   the byte parameters and the caller's value into the trailing fields, and set
   the default counters. The `paramBytes[0] = paramBytes[0];` self-assignment is
   kept because the original emits that byte reload.
   NOTE (same execution): jiggle_effect_init, tracking_effect_init, teleport_effect_init,
   hot_wire_effect_init, effect_object_init, artillery_effect_init and
   space_laser_effect_init build the same layout with other vtables, parameter
   offsets and trailing fields. */
void *flash_effect_init(void *effect, void *spawnData, void *params, s32 *value) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, flash_effect_vtable;
    extern s32 g_effect_slot_id_next;
    s32 callerValue, pos1Y, pos1X, pos0Y, pos0X, val1, val0, slotId;
    u8 *dst = (u8 *)effect, *paramBytes = (u8 *)params;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)(dst + FX_OBJ_POS0), &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)(dst + FX_OBJ_POS1), &pos1X, &pos1Y);
    M2C_FIELD(effect, s16 *, 52) = 0;
    make_board_pos(dst + FX_OBJ_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effect, s32 *, FX_OBJ_SLOT_ID) = slotId;
    M2C_FIELD(effect, M2C_UNK **, 0) = &flash_effect_vtable;
    val0 = M2C_FIELD(spawnData, s32 *, 4);
    fx_copy(dst + FX_OBJ_VAL0, &val0);
    val1 = M2C_FIELD(spawnData, s32 *, 8);
    fx_copy(dst + FX_OBJ_VAL1, &val1);
    paramBytes[0] = paramBytes[0];
    dst[FLASH_EFFECT_PARAM0] = paramBytes[0];
    dst[FLASH_EFFECT_PARAM1] = paramBytes[1];
    callerValue = *value;
    fx_copy(dst + FX_OBJ_VAL2, &callerValue);
    dst[FLASH_EFFECT_COUNTER0] = 0;
    dst[FLASH_EFFECT_COUNTER1] = 10;
    dst[FLASH_EFFECT_COUNTER2] = 0;
    return effect;
}

/* Vtable slot 0 (base, non-freeing destructor) of the flash effect: intentionally
   empty - it releases and initialises nothing; slot 01 does the actual teardown.
   NOTE (same execution): every base-object slot_00 in the effect/animation/event
   vtables is this same bare `bx lr` (fire_ball_animation_slot_00,
   registered_create_info_slot_00, do_res_default_setup_slot_00, effect_slot_00,
   and the other animation slot_00 stubs). */
void flash_effect_slot_00(void) {
}

s32 flash_effect_destroy(s32 effect) {
    M2C_UNK effect_free();

    /* Vtable slot 1 (deleting destructor): release the flash-effect block through
     * effect_free and return the same pointer. NOTE (same execution):
     * unit_container_effect_delete, movie_vram_transfer_slot_01 and the other slot_01
     * destroy thunks are byte-identical; flash_effect_slot_00 is the same teardown
     * without the trailing free. */
    effect_free();
    return effect;
}

void flash_effect_spawn(M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK g_flash_effect_pool;
    s32 initValue;
    s32 effect;

    /* Kind-45 spawn handler: allocate a fresh flash effect block from the shared
     * pool, pass the caller's in/out value through to flash_effect_init and bail
     * out if the arena cannot allocate. NOTE (same execution):
     * coconut_storm_effect_spawn, crab_swarm_effect_setup and upgrade_effect_spawn use
     * this same allocate/copy-param/init skeleton with other sizes and init functions. */
    effect = effect_alloc(FLASH_EFFECT_ALLOC_SIZE, &g_flash_effect_pool, FLASH_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    flash_effect_init(effect, fxData, byteParams, &initValue);
}

/* Per-frame update (vtable slot 4) of the flash effect.  Refreshes the effect's
 * source position from the unit at the query slot, cycles the 9-frame burst
 * counter and its reload counter, raises EFFECT_FLAG_DONE once the optional
 * third counter has run out, and clears the matching flash bytes (+136/+137) on
 * the queried unit.  The done flag is returned as 0/1.
 * NOTE (same execution): flash_effect_update_from_unit shares the unit-lookup /
 * position-copy skeleton of draw_box_effect_update_from_unit and the other
 * *_effect_update_from_unit helpers; the flag byte's bit-31 extraction is the
 * same trick used by the other effect slot_04 updates. */
u32 flash_effect_slot_04(void *effect) {
    void flash_effect_update_from_unit(s32);
    void *get_selectable_unit_at_queried_pos(void *);
    u8 frame;
    void *unit;

    flash_effect_update_from_unit((s32)effect);
    frame = *((u8 *)effect + FLASH_EFFECT_COUNTER0);
    if ((u32)frame < FLASH_EFFECT_FRAME_LIMIT) {
        *((u8 *)effect + FLASH_EFFECT_COUNTER0) = (u8)(frame + 1);
    } else {
        if (*((u8 *)effect + FLASH_EFFECT_COUNTER1) == 0) {
            *((u8 *)effect + FLASH_EFFECT_COUNTER1) = FLASH_EFFECT_COUNTER1_RELOAD;
            *((u8 *)effect + FLASH_EFFECT_COUNTER0) = 0U;
        }
        *((u8 *)effect + FLASH_EFFECT_COUNTER1) = (u8)(*((u8 *)effect + FLASH_EFFECT_COUNTER1) - 1);
    }
    if ((*((u8 *)effect + FLASH_EFFECT_COUNTER2) != 0) && (*((u8 *)effect + FLASH_EFFECT_COUNTER1) == 0)) {
        *((u8 *)effect + FX_OBJ_FLAGS) = (u8)((*((u8 *)effect + FX_OBJ_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
    }
    if (((u32)(*((u8 *)effect + FX_OBJ_FLAGS) << 31) >> 31) != 0) {
        unit = get_selectable_unit_at_queried_pos((char *)effect + FLASH_EFFECT_PARAM0);
        if (unit != NULL) {
            *((u8 *)unit + 137) = 0;
            *((u8 *)unit + 136) = 0;
        }
    }
    return (u32)(*((u8 *)effect + FX_OBJ_FLAGS) << 31) >> 31;
}

void flash_effect_slot_05(void *effect) {
    /* Applies the current flash frame to the selectable unit at the effect's query
     * slot: copy the table's {value, tint-flag} bytes into the unit's FX_VALUE and
     * FX_FLAG fields, or clear both when the unit has a distinct parent ref.
     * Same execution as jiggle_effect_slot_05 and sim_bounce_action_slot_04. */
    s32 has_distinct_parent_ref(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    extern u8 g_flash_frame_params[];
    void *unit;
    u8 *frameParams;

    unit = get_selectable_unit_at_queried_pos((char *)effect + FLASH_EFFECT_PARAM0);
    if (unit == NULL) {
        return;
    }
    frameParams = &g_flash_frame_params[*((u8 *)effect + FLASH_EFFECT_COUNTER0) * FLASH_EFFECT_FRAME_SIZE];
    if (has_distinct_parent_ref(unit) == 0) {
        u8 value = frameParams[FLASH_FRAME_VALUE];
        u8 hasTint = (frameParams[FLASH_FRAME_FLAG] != 0);
        *((u8 *)unit + SIM_ENT_FX_VALUE) = value;
        *((u8 *)unit + SIM_ENT_FX_FLAG) = hasTint;
        return;
    }
    *((u8 *)unit + SIM_ENT_FX_VALUE) = 0;
    *((u8 *)unit + SIM_ENT_FX_FLAG) = 0;
}

/* Tracking-only half of the flash-effect update: when the unit named by the
 * effect's query slot (FLASH_EFFECT_PARAM0) differs from the current ref, copy
 * its world point into the effect's live fixed-point position at FX_OBJ_VAL0 /
 * FX_OBJ_VAL1.
 * NOTE (same execution): byte-identical to jiggle_effect_update_from_unit; the query / entity /
 * distinct-parent-ref / world-position-copy skeleton is shared with the other
 * *_effect_update_from_unit helpers. */
void flash_effect_update_from_unit(s32 effect) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 has_distinct_parent_ref();
    void *get_unit_world_pos(s32, M2C_UNK);
    s32 get_entity_at_query_pos(s32);
    s32 get_current_ref();
    s32 same_unit_ref(s32, s32);
    s32 worldY;
    s32 worldX;
    s32 queriedEntity;
    s32 refDiffers;
    void *worldPos;

    if (same_unit_ref(effect + FLASH_EFFECT_PARAM0, get_current_ref()) == 0) {
        refDiffers = 1;
    } else {
        refDiffers = 0;
    }
    if (refDiffers == 0) {
        return;
    }
    queriedEntity = get_entity_at_query_pos(effect + FLASH_EFFECT_PARAM0);
    if (queriedEntity == 0) {
        return;
    }
    if (has_distinct_parent_ref() != 0) {
        return;
    }
    worldPos = get_unit_world_pos(queriedEntity, 0);
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy(effect + FX_OBJ_VAL0, &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy(effect + FX_OBJ_VAL1, &worldY);
}

/* Construct the base 72-byte flash effect: install the d-list/base vtable chain,
 * clear the list links, store the owning effect id, initialise both fixed-point
 * vectors and the board cursor, then install the flash-effect vtable.
 * Same execution as fire_ball_effect_init_base and the other *_effect_init_base
 * functions (only the installed vtable and trailing fields differ). */
s32 flash_effect_init_base(s32 effect, s32 owner) {
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK flash_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FLASH_BASE_KIND_OFF) = owner;
    fx_vec_init((void *)(effect + FLASH_BASE_POS_OFF));
    fx_vec_init((void *)(effect + FLASH_BASE_ALT_POS_OFF));
    point2d_init((void *)(effect + FLASH_BASE_BOARD_POS_OFF));
    M2C_FIELD(effect, M2C_UNK **, 0) = &flash_effect_vtable;
    return effect;
}

void flash_effect_base_create(M2C_UNK owner) {
    M2C_UNK flash_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_flash_effect_pool;
    s32 effect;

    /* Kind-45 cleanup handler: allocate a 72-byte flash effect from the pool and
     * build its base skeleton for the owning kind; do nothing if allocation fails.
     * NOTE (same execution): fire_ball_base_create and the other *_base_create
     * callbacks run the same allocate / null-guard / init_base stream. */
    effect = effect_alloc(FLASH_EFFECT_ALLOC_SIZE, &g_flash_effect_pool, FLASH_EFFECT_BASE_CREATE_ID);
    if (effect == 0) {
        return;
    }
    flash_effect_init_base(effect, owner);
}

void flash_effect_slot_09(void *effect) {
    /* Marks the flash effect done by raising EFFECT_FLAG_DONE in its FX_OBJ_FLAGS byte.
     * Same execution as thunder_hammer_effect_slot_09, roar_effect_slot_09,
     * jiggle_effect_slot_09 and generic_explosion_effect_slot_09. */
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Raises EFFECT_FLAG_ACTIVE (bit 1) in the flash effect's FX_OBJ_FLAGS byte.
 * NOTE (same execution): every other effect slot_08 handler (earth_quake,
 * crab_swarm, arrow_volley, etc.) runs this same ldrb/orr/strb sequence on its
 * own effect object. */
void flash_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Unused vtable slot 03 of the flash effect: this hook is not called by the
   effect, so it does nothing; the effect's state lives in the slot 04
   update-from-unit handler. NOTE (same execution): draw_box_effect_noop_slot_03,
   earth_quake_effect_slot_03, hot_wire_effect_slot_03, jiggle_effect_slot_03,
   teleport_effect_slot_03, tracking_effect_slot_03 and clear_palette_flagu8_slot_03
   are this same empty stub. */
void flash_effect_slot_03(void) {
}

/* Vtable slot 02 (sprite-setup hook) of the flash effect: intentionally empty -
   this effect draws by tinting the units it queries in slot 05 rather than by
   building a child sprite of its own.
   NOTE (same execution): hot_wire_effect_slot_02, earth_quake_effect_slot_02,
   jiggle_effect_slot_02 and the other unused effect slot_02 hooks are this same
   bare `bx lr`. */
void flash_effect_slot_02(void) {
}

s32 forrest_spawn_effect_init(s32 effect, M2C_UNK origin, M2C_UNK params, s32 *value) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    void d_list_init(void *);
    void fx_vec_init(void *);
    M2C_UNK fx_copy(s32, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, forrest_spawn_effect_pool;
    extern void *forrest_spawn_effect_vtable;
    extern s32 g_effect_slot_id_next;
    s32 *words = (s32 *)effect;
    s32 pos1Y, pos1X, pos0Y, pos0X, originY, originX;
    u8 *entry = (u8 *)effect;
    /* Initialize a forrest-spawn effect: install the shared effect layout and the
     * forrest-spawn vtable, seed both fixed-point pairs and the board position,
     * clear draw flags, take a unique slot id, set up the child d-list and fx
     * vectors, copy the origin's x/y into the value fields and allocate the child
     * object from the forrest-spawn pool. params/value are unused by this kind.
     * NOTE (same execution): bridge_construction_effect_init, artillery_cleanup_effect_init,
     * fire_ball_effect_init, lightning_bolt_effect_init, generic_explosion_effect_init,
     * thunder_hammer_effect_init, freeze_effect_init, space_laser_effect_init
     * and arrow_volley_effect_init build the same layout with other vtables, pools, sizes
     * and spawn kinds. */
    *(M2C_UNK **)entry = &vtable_d_list_item;
    words[1] = 0;
    words[2] = 0;
    *(M2C_UNK **)entry = &base_effect_vtable;
    words[3] = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((M2C_UNK *)(entry + FREEZE_EFFECT_POS0), &pos0X, &pos0Y);
    words[7] = 0;
    words[8] = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((M2C_UNK *)(entry + FREEZE_EFFECT_POS1), &pos1X, &pos1Y);
    *(u16 *)(entry + 52) = 0;
    make_board_pos(entry + FREEZE_EFFECT_BOARD_POS, 0, 0);
    entry[FREEZE_EFFECT_FLAGS] &= ~1;
    entry[FREEZE_EFFECT_FLAGS] &= ~2;
    entry[FREEZE_EFFECT_FLAGS] &= ~4;
    entry[FREEZE_EFFECT_FLAGS] &= ~8;
    words[FREEZE_EFFECT_SLOT_ID / 4] = g_effect_slot_id_next++;
    *(void **)entry = &forrest_spawn_effect_vtable;
    d_list_init(entry + 76);
    fx_vec_init(entry + 96);
    fx_vec_init(entry + 108);
    originX = ((s32 *)origin)[1];
    fx_copy(effect + FREEZE_EFFECT_VAL0, &originX);
    originY = ((s32 *)origin)[2];
    fx_copy(effect + FREEZE_EFFECT_VAL1, &originY);
    entry[122] = 0;
    words[72 / 4] = 0;
    entry[123] = 0;
    words[FREEZE_EFFECT_CHILD_OBJ / 4] = effect_alloc(4, &forrest_spawn_effect_pool, 158);
    return effect;
}

void *forrest_spawn_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    void d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern void *forrest_spawn_effect_vtable;
    void **child;
    void (**childVTable)(void *);

    /* Vtable slot 00 destructor: reinstall the forrest-spawn vtable, free the owned
     * child object at +68, virtually destroy the primary child at +72, drain and
     * empty the child d-list at +76 (its count lives at +88), then clear that list.
     * NOTE (same execution): forrest_spawn_effect_slot_01 is this same teardown with
     * a final effect_free(effect); freeze/fire_ball/crab_swarm/generic_explosion/
     * monkey_swarm/upgrade slot_00 destructors use the same skeleton with their own
     * vtables and offsets, so none has identical execution to this one. */
    *(void **)effect = &forrest_spawn_effect_vtable;
    if (*(s32 *)((char *)effect + FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    child = *(void ***)((char *)effect + FORREST_EFFECT_PRIMARY_CHILD);
    if (child != NULL) {
        childVTable = (void (**)(void *))*child;
        childVTable[1]((void *)child);
    }
    if (*(s32 *)((char *)effect + FORREST_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_front((char *)effect + FORREST_EFFECT_SPRITE_LIST);
            if (child != NULL) {
                childVTable = (void (**)(void *))*child;
                childVTable[1]((void *)child);
            }
        } while (*(s32 *)((char *)effect + FORREST_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor((char *)effect + FORREST_EFFECT_SPRITE_LIST);
    return effect;
}

s32 spawn_animation_sprite_deleting_destructor(s32 sprite) {
    /* Deleting destructor (slot 1 of spawn_animation_sprite_vtable): release the
     * 172-byte unit trajectory sprite through effect_free and return `this`. The
     * handle stays in r0 from the caller, so effect_free takes no explicit argument.
     * NOTE (same execution): crab_swarm_animation_deleting_destructor is a byte-identical
     * twin; unit_container_effect_delete, movie_vram_transfer_slot_01,
     * cxxabiv1_type_info_non_deleting_destructor and
     * mods_archive_stream_deleting_destructor run the same free-then-return-`this`
     * skeleton with their own release helpers. */
    effect_free();
    return sprite;
}

void *forrest_spawn_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    void d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern void *forrest_spawn_effect_vtable;
    void **child;
    void (**childVTable)(void *);

    /* Destructor (vtable slot 01): reinstall the forrest-spawn vtable, free the
     * owned child object at +68, virtually destroy the primary child at +72,
     * drain and empty the child d-list at +76 (its count lives at +88), then
     * free the effect itself. NOTE (same execution): forrest_spawn_effect_slot_00
     * is this same teardown without the final effect_free; freeze/fire_ball/
     * lightning_bolt/crab_swarm/generic_explosion/monkey_swarm/upgrade/
     * health_boost_trail_star slot_01 destructors run the same release-and-free
     * skeleton with their own vtables and offsets. */
    *(void **)effect = &forrest_spawn_effect_vtable;
    if (*(s32 *)((char *)effect + FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    child = *(void ***)((char *)effect + FORREST_EFFECT_PRIMARY_CHILD);
    if (child != NULL) {
        childVTable = (void (**)(void *))*child;
        childVTable[1]((void *)child);
    }
    if (*(s32 *)((char *)effect + FORREST_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_front((char *)effect + FORREST_EFFECT_SPRITE_LIST);
            if (child != NULL) {
                childVTable = (void (**)(void *))*child;
                childVTable[1]((void *)child);
            }
        } while (*(s32 *)((char *)effect + FORREST_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor((char *)effect + FORREST_EFFECT_SPRITE_LIST);
    effect_free(effect);
    return effect;
}

/* Spawn callback for the forrest-spawn effect (kind 28): allocate a
 * FORREST_SPAWN_EFFECT_SIZE object from forrest_spawn_effect_pool and construct
 * it from the origin, the two-byte parameter pair and the caller's value. A
 * failed allocation leaves no effect.
 * NOTE (same execution): coconut_storm_effect_spawn, flash_effect_spawn,
 * jiggle_effect_spawn and the other effect-kind spawn handlers run this same
 * allocate / null-check / copy-value / init skeleton; none is byte-identical,
 * each using its own object size, pool, line tag and initializer. */
void forrest_spawn_effect_spawn(M2C_UNK origin, M2C_UNK params, s32 *valuePtr) {
    M2C_UNK forrest_spawn_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK forrest_spawn_effect_pool;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(FORREST_SPAWN_EFFECT_SIZE, &forrest_spawn_effect_pool, 180);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    forrest_spawn_effect_init(effect, origin, params, &initValue);
}

void forrest_spawn_effect_slot_02(void *effect) {
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    s32 get_widget_anim(s32, M2C_UNK);
    s32 *spriteList;
    s32 *childSpriteList;
    void *sprite;
    void *child;

    /* Caches the forrest-spawn widget animation on the effect and installs it on
     * the effect's own sprite and on every child of its extra d-list. Each node
     * receives the handle at +12 and has its render block at +16 configured.
     * NOTE (same execution): bridge_construction_effect_slot_02 and
     * generic_explosion_effect_slot_02 run the same handle/store/render/next walk
     * with different graphic ids and offsets; forrest_spawn_effect_slot_03 clears
     * these same fields. */
    *M2C_FIELD(effect, s32 **, FORREST_EFFECT_ANIM_HANDLE) = get_widget_anim(FORREST_GRAPHIC_BASE, 0);
    sprite = M2C_FIELD(effect, void **, FORREST_EFFECT_MAIN_SPRITE);
    if ((sprite != NULL) && (spriteList = M2C_FIELD(effect, s32 **, FORREST_EFFECT_ANIM_HANDLE), M2C_FIELD(sprite, s32 **, FORREST_SPRITE_ANIM_HANDLE) = spriteList, (spriteList != NULL))) {
        sprite_configure_render(sprite + FORREST_SPRITE_RENDER, *M2C_FIELD(sprite, s32 **, FORREST_SPRITE_ANIM_HANDLE), 0);
    }
    child = M2C_FIELD(effect, void **, FORREST_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        childSpriteList = M2C_FIELD(effect, s32 **, FORREST_EFFECT_ANIM_HANDLE);
        M2C_FIELD(child, s32 **, FORREST_SPRITE_ANIM_HANDLE) = childSpriteList;
        if (childSpriteList != NULL) {
            sprite_configure_render(child + FORREST_SPRITE_RENDER, *M2C_FIELD(child, s32 **, FORREST_SPRITE_ANIM_HANDLE), 0);
        }
        child = M2C_FIELD(child, void **, FORREST_SPRITE_NEXT);
    } while (child != NULL);
}

void forrest_spawn_effect_slot_03(void *effect) {
    void *sprite;
    void *child;

    /* Vtable slot 03: undo the widget-anim handles installed by slot_02 — zero the
     * cached handle pointed to by +68, the main sprite's back-pointer at +12 and the
     * back-pointer of every child of the +80 d-list (linked by each node's +4 next
     * pointer). NOTE (same execution): freeze_effect_slot_03, upgrade_effect_slot_03,
     * e_attack_effect_slot_03 and bridge_construction_effect_slot_03 clear these same
     * handle fields with their own offsets. */
    *M2C_FIELD(effect, s32 **, FORREST_EFFECT_ANIM_HANDLE) = 0;
    sprite = M2C_FIELD(effect, void **, FORREST_EFFECT_MAIN_SPRITE);
    if (sprite != NULL) {
        M2C_FIELD(sprite, s32 *, FORREST_SPRITE_ANIM_HANDLE) = 0;
    }
    child = M2C_FIELD(effect, void **, FORREST_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        M2C_FIELD(child, s32 *, FORREST_SPRITE_ANIM_HANDLE) = 0;
        child = M2C_FIELD(child, void **, FORREST_SPRITE_NEXT);
    } while (child != NULL);
}
