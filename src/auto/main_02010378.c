/* 21 functions from 0x02010378 to 0x0201125C (main), found by ds-decomp. */
#include "common.h"

void *bridge_construction_effect_sparkle_init(void *, s32, void *, s16);
M2C_UNK sprite_set_shade(void *, u8);

/* Initialize an artillery-effect draw sprite: store the effect kind and the three corner
 * vectors as fixed-point position, doubled edge vector and second-difference vector,
 * then set the rotation state and the per-frame angle step.
 * NOTE (same execution): init_coconut_storm_sprite and init_upgrade_sprite run this same
 * sprite-initializer with different field offsets and effect kind ids. */
void *init_artillery_sprite(void *sprite, s32 kind, s32 *origin, s32 *edge, s32 *farCorner, s32 angleWhole) {
    M2C_UNK mem_fill_words(s32, void *, s32);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK fx_copy(s32 *, s32 *);
    M2C_UNK fx_sub(s32 *, s32 *, s32 *);
    M2C_UNK fx_add(s32 *, void *, s32 *);
    M2C_UNK vector2f_init_xy(s32, s32 *, s32 *);
    M2C_UNK fx_div_by_whole(s32 *, s32 *, s32);
    void fx_mul_f32_to_result_thunk(s32, s32, f32);
    s32 edgeVec[3], curveVec[3];
    s32 dx, scaledDx, dy, scaledDy, twiceEdgeX, secondDx, curveX, twiceEdgeY, secondDy, curveY, angleFrac, angleValue, posY, posX, edgeY, edgeX, curveYTemp, curveXTemp;
    M2C_FIELD(sprite, s32 *, 0) = 0;
    M2C_FIELD(sprite, s32 *, 4) = 0;
    mem_fill_words(0, sprite + 12, 60);
    fx_vec_init(sprite + 76);
    fx_vec_init(sprite + 88);
    fx_vec_init(sprite + 100);
    fx_vec_init(sprite + 112);
    M2C_FIELD(sprite, s32 *, STORM_SPRITE_KIND) = kind;
    M2C_FIELD(sprite, u8 *, 72) = 1;
    posX = origin[1];
    fx_copy(sprite + STORM_SPRITE_POS_X, &posX);
    posY = origin[2];
    fx_copy(sprite + STORM_SPRITE_POS_Y, &posY);
    fx_sub(&dx, &edge[1], &origin[1]);
    fx_mul_f32_to_result_thunk((s32)&scaledDx, (s32)&dx, 2.0f);
    fx_sub(&dy, &edge[2], &origin[2]);
    fx_mul_f32_to_result_thunk((s32)&scaledDy, (s32)&dy, 2.0f);
    vector2f_init_xy((s32)edgeVec, &scaledDx, &scaledDy);
    edgeX = edgeVec[1];
    fx_copy(sprite + STORM_SPRITE_EDGE_X, &edgeX);
    edgeY = edgeVec[2];
    fx_copy(sprite + STORM_SPRITE_EDGE_Y, &edgeY);
    fx_mul_f32_to_result_thunk((s32)&twiceEdgeX, (s32)&edge[1], 2.0f);
    fx_sub(&secondDx, &origin[1], &twiceEdgeX);
    fx_add(&curveX, &secondDx, &farCorner[1]);
    fx_mul_f32_to_result_thunk((s32)&twiceEdgeY, (s32)&edge[2], 2.0f);
    fx_sub(&secondDy, &origin[2], &twiceEdgeY);
    fx_add(&curveY, &secondDy, &farCorner[2]);
    vector2f_init_xy((s32)curveVec, &curveX, &curveY);
    curveXTemp = curveVec[1];
    fx_copy(sprite + STORM_SPRITE_CURVE_X, &curveXTemp);
    curveYTemp = curveVec[2];
    fx_copy(sprite + STORM_SPRITE_CURVE_Y, &curveYTemp);
    M2C_FIELD(sprite, s32 *, STORM_SPRITE_ROTATION) = 0;
    angleFrac = MTX_FIXED_SCALE;
    fx_div_by_whole(&angleValue, &angleFrac, angleWhole);
    fx_copy(sprite + STORM_SPRITE_ANGLE, &angleValue);
    return sprite;
}

/* Thin tail-call thunk: forward to fx_mul_f32_to_result, which rounds the float
 * `factor` to Q12 and multiplies it with the fixed-point value at `value`,
 * writing the product through `result`.
 * NOTE (same execution): fx_sub_f32_thunk (main_0200E500.c) has the identical
 * one-call wrapper shape; only the tail-call relocation (its target) differs. */
void fx_mul_f32_to_result_thunk(M2C_UNK result, M2C_UNK value, f32 factor) {
    void fx_mul_f32_to_result(M2C_UNK, M2C_UNK, f32);

    fx_mul_f32_to_result(result, value, factor);
}

/* Scales the Q12 value at `value` by a float factor: round the factor to Q12 and
 * multiply with fx_mul12's biased shift, writing only through `result`.
 * Same execution as func_02015b70 (divide) and fx_sub_f32_reversed (subtract). */
void fx_mul_f32_to_result(M2C_UNK result, M2C_UNK value, f32 factor) {
    int fx_mul12_to_result();
    s32 factorFx;
    f32 rounded;

    if (factor > 0.0f) {
        rounded = FX_Q12_ROUND_HALF + factor * FX_Q12_SCALE;
    } else {
        rounded = factor * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    factorFx = (s32)rounded;
    fx_mul12_to_result(result, value, &factorFx);
}

/* Evaluate the storm sprite's stored quadratic Bezier path for one artillery-effect
 * child: P = start + t*(edge + t*curve) per axis, with t read from the sprite's
 * rotation field. Writes the resulting fx position to `out`.
 * NOTE (same execution): bezier_curve_evaluate (main_02023CE0.c) computes the same
 * curve but takes t as an argument; the upgrade/crab-swarm twins upgrade_sprite_bezier_evaluate,
 * func_0201ab70 and func_02013314 read t from their own sprite structs. */
void artillery_effect_bezier_evaluate(M2C_UNK out, void *sprite) {
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_mul12(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    M2C_UNK fx_add(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK pointX;
    M2C_UNK pointY;
    M2C_UNK tCurveX;
    M2C_UNK linearX;
    M2C_UNK tLinearX;
    s32 startX;
    M2C_UNK xAcc;
    M2C_UNK tCurveY;
    M2C_UNK linearY;
    M2C_UNK tLinearY;
    s32 startY;
    M2C_UNK yAcc;

    fx_mul12(&tCurveX, sprite + STORM_SPRITE_ROTATION, sprite + STORM_SPRITE_CURVE_X);
    fx_copy(&pointX, &tCurveX);
    fx_add(&linearX, sprite + STORM_SPRITE_EDGE_X, &pointX);
    fx_mul12(&tLinearX, sprite + STORM_SPRITE_ROTATION, &linearX);
    fx_copy(&pointX, &tLinearX);
    startX = M2C_FIELD(sprite, s32 *, STORM_SPRITE_POS_X);
    fx_accumulate(&xAcc, &pointX, &startX);
    fx_mul12(&tCurveY, sprite + STORM_SPRITE_ROTATION, sprite + STORM_SPRITE_CURVE_Y);
    fx_copy(&pointY, &tCurveY);
    fx_add(&linearY, sprite + STORM_SPRITE_EDGE_Y, &pointY);
    fx_mul12(&tLinearY, sprite + STORM_SPRITE_ROTATION, &linearY);
    fx_copy(&pointY, &tLinearY);
    startY = M2C_FIELD(sprite, s32 *, STORM_SPRITE_POS_Y);
    fx_accumulate(&yAcc, &pointY, &startY);
    vector2f_init_xy(out, &pointX, &pointY);
}

/* Initialize an fx position vector from a sprite's fixed-point world position:
 * the sprite's vector2f lives at +76 (76), so add that offset and let
 * fx_pos_init_from_entity copy its vtable, x and y into `outPos`.
 * NOTE (same execution): func_02023fc8 in main_02023CE0.c is the same one-line
 * wrapper, with the source vector at +84 instead of +76. */
void fx_pos_init_from_sprite(M2C_UNK outPos, s32 spriteBase) {
    M2C_UNK fx_pos_init_from_entity(M2C_UNK, s32);
    fx_pos_init_from_entity(outPos, spriteBase + 76);
}

/* Slot-05 draw pass for the artillery strike effect: project the effect's world
 * point to the screen, set up the sprite palette and vertex-translation FIFO,
 * then walk the effect's child list and upload a quad for each visible tile.
 * NOTE (same execution): this is one of the slot-05 effect drawers
 * (monkey_swarm, upgrade, lightning_bolt, fire_ball, roar); only the child field
 * offsets and the world-point offset differ between them. */
void artillery_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *spriteManager;
    void *child;
    u32 height;
    u32 width;
    void *texture;
    void *textureList;
    void *textureAtlas;
    s32 screenX, screenY;
    void **spriteHandle;

    point2d_init(screenPos);
    if (!is_world_point_visible((u8 *)effect + ARTILLERY_EFFECT_POS0, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (spriteManager == NULL)
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(paletteInfo, void **, 8), void **, 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    child = M2C_FIELD(effect, void **, ARTILLERY_EFFECT_FX_LIST);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 72) && (spriteHandle = M2C_FIELD(child, void ***, 8)) != NULL && (textureList = *spriteHandle) != NULL) {
                sprite_configure_render((u8 *)child + 12, textureList, 0);
                texture = *(void **)textureList;
                width = M2C_FIELD(texture, u16 *, 4);
                height = M2C_FIELD(texture, u16 *, 6);
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos((u8 *)child + 12, spriteSize);
                if (width > 8)
                    width = (u16)(width - 1);
                if (height > 8)
                    height = (u16)(height - 1);
                M2C_FIELD(child, s32 *, 40) = ((s16 *)texture)[0] << 12;
                M2C_FIELD(child, s32 *, 44) = ((s16 *)texture)[1] << 12;
                M2C_FIELD(child, s32 *, 48) = (((s16 *)texture)[0] + width) << 12;
                M2C_FIELD(child, s32 *, 52) = (((s16 *)texture)[1] + height) << 12;
                M2C_FIELD(child, u16 *, 36) = M2C_FIELD(textureList, u8 *, 15);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single((u8 *)child + 12);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = M2C_FIELD(child, void **, 0);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Initialize the 112-byte companion effect spawned when an artillery effect is
 * cleaned up: chain it into the d-list, install the base and artillery vtables,
 * keep the spawning effect at +12, zero the two coordinate pairs and the board
 * cursor, clear the fx record and handle, and prepare a scratch vector.
 * NOTE (same execution): bridge_construction_effect_init, fire_ball_effect_init,
 * lightning_bolt_effect_init, generic_explosion_effect_init, thunder_hammer_effect_init,
 * forrest_spawn_effect_init, space_laser_effect_init and arrow_volley_effect_init build the
 * same shared effect layout with other vtables, sizes and spawn kinds. */
M2C_UNK artillery_cleanup_effect_init(s32 effect, M2C_UNK parentEffect) {
    void *this = (void *)effect;
    M2C_UNK c_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK artillery_effect_vtable;

    M2C_FIELD(this, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(this, s32 *, ARTILLERY_CLEANUP_FX_DLIST_PREV) = 0;
    M2C_FIELD(this, s32 *, ARTILLERY_CLEANUP_FX_DLIST_NEXT) = 0;
    M2C_FIELD(this, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(this, s32 *, ARTILLERY_CLEANUP_FX_PARENT) = parentEffect;
    fx_vec_init(this + ARTILLERY_CLEANUP_FX_POS0);
    fx_vec_init(this + ARTILLERY_CLEANUP_FX_POS1);
    point2d_init(this + ARTILLERY_CLEANUP_FX_BOARD_POS);
    M2C_FIELD(this, M2C_UNK **, 0) = &artillery_effect_vtable;
    c_list_init(this + ARTILLERY_CLEANUP_FX_RECORD);
    M2C_FIELD(this, s32 *, ARTILLERY_CLEANUP_FX_HANDLE) = 0;
    fx_vec_init(this + ARTILLERY_CLEANUP_FX_VEC);
    return effect;
}

void artillery_effect_cleanup(M2C_UNK cleanedEffect) {
    M2C_UNK artillery_cleanup_effect_init(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_artillery_effect_alloc_tag;
    s32 cleanupEffect;

    /* Registered cleanup handler for effect kind 33: allocate the 112-byte
     * artillery cleanup companion effect from the tagged arena and initialise it
     * with a back-pointer to the effect being torn down; give up when full.
     * NOTE (same execution): func_020144cc (crab swarm) and bridge_construction_effect_create_from_ref (bridge
     * construction) are the same allocate-then-init cleanup skeleton with other
     * sizes, tags, call-site ids and init functions. */
    cleanupEffect = effect_alloc(ARTILLERY_CLEANUP_EFFECT_SIZE, &g_artillery_effect_alloc_tag, ARTILLERY_CLEANUP_SPAWN_ID);
    if (cleanupEffect == 0) {
        return;
    }
    artillery_cleanup_effect_init(cleanupEffect, cleanedEffect);
}

/* Sets bit 2 (EFFECT_FLAG_STATE) of the artillery effect's shared status flag byte
 * at +64. NOTE (same execution): cluster_bomb_effect_slot_09,
 * victory_effect_slot_09, upgrade_effect_slot_09, tracking_effect_slot_09 and
 * teleport_effect_slot_09 set the same bit with the identical ldrb/orr/strb sequence. */
void artillery_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 for the artillery effect: set EFFECT_FLAG_ACTIVE (bit 1) in
 * the effect's shared draw-flag byte at +64 so the effect is drawn.
 * NOTE (same execution): arrow_volley_effect_slot_08 (main_0200F4E0.c),
 * bridge_construction_effect_slot_08 (main_0201125C.c), coconut_storm_effect_slot_08
 * and the other *_effect_slot_08 setters raise this same flag with the same
 * load/orr/store sequence; artillery_effect_slot_09 raises EFFECT_FLAG_STATE instead. */
void artillery_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Bridge-construction effect constructor: lay out the 144-byte effect block —
 * vtable and d-list links, effect kind, fixed-point world position, board
 * position, colour bytes and sparkle-emitter state — then allocate its child
 * d-list and finish the emitter setup.
 * NOTE (same execution): fire_ball_effect_init, lightning_bolt_effect_init, generic_explosion_effect_init,
 * thunder_hammer_effect_init, forrest_spawn_effect_init, space_laser_effect_init, freeze_effect_init and
 * arrow_volley_effect_init run this same initializer with different field offsets and
 * effect-kind constants. */
M2C_UNK bridge_construction_effect_init(s32 effect, M2C_UNK origin, M2C_UNK coords, s32 *unused) {
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK make_board_pos(M2C_UNK, s32, s32);
    M2C_UNK c_list_init(void *);
    M2C_UNK vector2u8_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void bridge_construction_effect_init_emitter(void *);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, bridge_construction_effect_vtable, g_bridge_construction_effect_file_tag;
    extern s32 g_effect_slot_id_next;
    void *this = (void *)effect;
    M2C_UNK auxPosY, auxPosX, posY, posX;
    s32 originY, originX;
    u8 coord0, coord1;

    M2C_FIELD(this, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(this, s32 *, BRIDGE_FX_LIST_PREV_OFF) = 0;
    M2C_FIELD(this, s32 *, BRIDGE_FX_LIST_NEXT_OFF) = 0;
    M2C_FIELD(this, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(this, s32 *, BRIDGE_FX_KIND_OFF) = 0;
    posX = 0; posY = 0;
    vector2f_init_xy(effect + BRIDGE_FX_POS_OFF, &posX, &posY);
    M2C_FIELD(this, s32 *, 28) = 0;
    M2C_FIELD(this, s32 *, 32) = 0;
    auxPosX = 0; auxPosY = 0;
    vector2f_init_xy(effect + BRIDGE_FX_ALT_POS_OFF, &auxPosX, &auxPosY);
    M2C_FIELD(this, u16 *, BRIDGE_FX_UNUSED_U16_OFF) = 0;
    make_board_pos(effect + BRIDGE_FX_BOARD_POS_OFF, 0, 0);
    M2C_FIELD(this, u8 *, BRIDGE_FX_FLAGS_OFF) &= ~1;
    M2C_FIELD(this, u8 *, BRIDGE_FX_FLAGS_OFF) &= ~2;
    M2C_FIELD(this, u8 *, BRIDGE_FX_FLAGS_OFF) &= ~4;
    M2C_FIELD(this, u8 *, BRIDGE_FX_FLAGS_OFF) &= ~8;
    M2C_FIELD(this, s32 *, BRIDGE_FX_SLOT_ID_OFF) = g_effect_slot_id_next++;
    M2C_FIELD(this, M2C_UNK **, 0) = &bridge_construction_effect_vtable;
    c_list_init((void *)((u8 *)this + BRIDGE_FX_SPARKLE_LIST_OFF));
    vector2u8_init((void *)((u8 *)this + BRIDGE_FX_COLOR_VEC_OFF));
    fx_vec_init((void *)((u8 *)this + BRIDGE_FX_VEC_A_OFF));
    fx_vec_init((void *)((u8 *)this + BRIDGE_FX_VEC_B_OFF));
    coord0 = ((u8 *)coords)[0];
    M2C_FIELD(this, u8 *, BRIDGE_FX_COLOR_A_OFF) = coord0;
    coord1 = ((u8 *)coords)[1];
    M2C_FIELD(this, u8 *, BRIDGE_FX_COLOR_B_OFF) = coord1;
    originX = M2C_FIELD((void *)origin, s32 *, 4);
    fx_copy((M2C_UNK *)(effect + BRIDGE_FX_POS_X_OFF), &originX);
    originY = M2C_FIELD((void *)origin, s32 *, 8);
    fx_copy((M2C_UNK *)(effect + BRIDGE_FX_POS_Y_OFF), &originY);
    M2C_FIELD(this, s32 *, BRIDGE_FX_SPAWN_TIMER_OFF) = 2;
    M2C_FIELD(this, s32 *, BRIDGE_FX_DLIST_OFF) = effect_alloc(4, &g_bridge_construction_effect_file_tag, 236);
    bridge_construction_effect_init_emitter(this);
    return effect;
}

void *bridge_construction_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 c_list_pop_front(void *);
    extern M2C_UNK bridge_construction_effect_vtable;

    /* Vtable slot 00: begin tearing down a bridge-construction effect. Reinstall the
       class vtable, release the sprite-animation handle, drain the sparkle list
       (freeing each node) and clear the list. SAME EXECUTION:
       bridge_construction_effect_slot_01 is this teardown plus a final effect_free;
       coconut_storm_effect_slot_00, artillery_effect_slot_00 and arrow_volley_effect_slot_00
       run the same release-and-clear skeleton with other vtables and field offsets. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &bridge_construction_effect_vtable;
    if (M2C_FIELD(effect, s32 *, BRIDGE_FX_DLIST_OFF) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, BRIDGE_FX_SPARKLE_COUNT_OFF) != 0) {
        do {
            if (c_list_pop_front((u8 *)effect + BRIDGE_FX_SPARKLE_LIST_OFF) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, BRIDGE_FX_SPARKLE_COUNT_OFF) != 0);
    }
    fx_child_list_destroy((u8 *)effect + BRIDGE_FX_SPARKLE_LIST_OFF);
    return effect;
}

void *bridge_construction_effect_slot_01(void *effect) {
    extern M2C_UNK bridge_construction_effect_vtable;

    /* Vtable slot 01: destroy the bridge-construction effect and return its block
       to the arena. Reinstall the class vtable, release the sprite-animation table
       handle, drain the sparkle list and free the effect itself. SAME EXECUTION:
       bridge_construction_effect_slot_00 is this teardown without the final
       effect_free; arrow_volley_effect_slot_01, crab_swarm_effect_slot_01 and the
       other effect slot_01 destructors use the same sequence with other vtables
       and field offsets. */
    M2C_FIELD(effect, s32 *, 0) = &bridge_construction_effect_vtable;
    if (M2C_FIELD(effect, s32 *, BRIDGE_FX_DLIST_OFF) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, BRIDGE_FX_SPARKLE_COUNT_OFF) != 0) {
        do {
            if (c_list_pop_front((u8 *)effect + BRIDGE_FX_SPARKLE_LIST_OFF) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, BRIDGE_FX_SPARKLE_COUNT_OFF) != 0);
    }
    func_020efa2c((u8 *)effect + BRIDGE_FX_SPARKLE_LIST_OFF);
    effect_free(effect);
    return effect;
}

/* Spawn effect kind 54: allocate a bridge-construction effect block and initialise it
 * from the caller's fx position, colour pair and in/out param; give up if the arena is full.
 * NOTE (same execution): coconut_storm_effect_spawn, upgrade_effect_spawn and tracking_effect_spawn run
 * this same allocate/copy-param/init skeleton with other sizes, tags, ids and init functions. */
void bridge_construction_effect_setup(M2C_UNK origin, M2C_UNK colorPair, s32 *unusedValue) {
    M2C_UNK bridge_construction_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_bridge_construction_effect_file_tag;
    s32 copiedParam;
    s32 effect;

    effect = effect_alloc(BRIDGE_CONSTRUCTION_EFFECT_ALLOC_SIZE, &g_bridge_construction_effect_file_tag, BRIDGE_CONSTRUCTION_EFFECT_SETUP_ID);
    if (effect == 0) {
        return;
    }
    copiedParam = *unusedValue;
    bridge_construction_effect_init(effect, origin, colorPair, &copiedParam);
}

void bridge_construction_effect_slot_02(void *effect) {
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    s32 get_widget_anim(s32, M2C_UNK);
    s32 *animHandle;
    void *child;

    /* Seeds the effect's single widget-animation handle at +68 from animation id 1074,
     * then walks the child list at +72: each child stores a back-pointer to that handle
     * at +8 and configures its +12 render block through sprite_configure_render.
     * NOTE (same execution): generic_explosion_effect_slot_02, forrest_spawn_effect_slot_02
     * and health_boost_trail_star_effect_slot_02 run the same handle/store/render/next
     * walk with other graphic ids and offsets; bridge_construction_effect_slot_03 clears
     * these same fields. */
    *M2C_FIELD(effect, s32 **, BRIDGE_CONSTRUCTION_EFFECT_ANIM_HANDLE) = get_widget_anim(BRIDGE_CONSTRUCTION_ANIM_ID, 0);
    child = M2C_FIELD(effect, void **, BRIDGE_CONSTRUCTION_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        animHandle = M2C_FIELD(effect, s32 **, BRIDGE_CONSTRUCTION_EFFECT_ANIM_HANDLE);
        M2C_FIELD(child, s32 **, BRIDGE_CONSTRUCTION_CHILD_ANIM_HANDLE) = animHandle;
        if (animHandle != NULL) {
            sprite_configure_render((char *)child + BRIDGE_CONSTRUCTION_CHILD_SPRITE, *M2C_FIELD(child, s32 **, BRIDGE_CONSTRUCTION_CHILD_ANIM_HANDLE), 0);
        }
        child = M2C_FIELD(child, void **, BRIDGE_CONSTRUCTION_CHILD_NEXT);
    } while (child != NULL);
}

/* Vtable slot 03: clear the bridge-construction effect's widget-anim handle at
 * +68 and, walking the +72 child list, zero each child's copied handle at +8;
 * the effect block itself is left alive (slots 00/01 do the teardown).
 * NOTE (same execution): upgrade_effect_slot_03, freeze_effect_slot_03 and
 * e_attack_effect_slot_03 run the same clear-handle / walk-child-list sequence
 * with their fields at +84/+12/+4; bridge_construction_effect_slot_02 walks
 * this same list but installs and renders the animations instead of clearing
 * them. */
void bridge_construction_effect_slot_03(void *effect) {
    void *child;

    *M2C_FIELD(effect, s32 **, BRIDGE_CONSTRUCTION_EFFECT_ANIM_HANDLE) = 0;
    child = M2C_FIELD(effect, void **, BRIDGE_CONSTRUCTION_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        M2C_FIELD(child, s32 *, BRIDGE_CONSTRUCTION_CHILD_ANIM_HANDLE) = 0;
        child = M2C_FIELD(child, void **, BRIDGE_CONSTRUCTION_CHILD_NEXT);
    } while (child != NULL);
}

/* Initialise the bridge effect's sparkle emitter. After refreshing the source
 * structure's cached world position and board tile, size the sweep rectangle from
 * that tile (x scaled by 24, y by 16, minus one tile on the longer axis), set the
 * per-sparkle fixed-point step, and reload the countdown and its saved extents.
 * NOTE (same execution): no byte-identical twin exists. world_fx_to_byte_board_pos uses the
 * same 24/16 tile scaling for a different (world-to-board) calculation, and
 * build_construction_effect_init lays out a separate, emitter-free state block. */
void bridge_construction_effect_init_emitter(void *effect) {
    M2C_UNK fx_div_by_whole(s32 *, s32 *, s32);
    M2C_UNK construction_effect_load_source();
    s32 xStepScale;
    s32 xStep;
    s32 yStepScale;
    s32 yStep;
    s32 baseSpanY;
    s32 baseSpanX;
    u8 tileY;
    u8 tileX;

    construction_effect_load_source();
    M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF) = BRIDGE_EMIT_TIMER_INIT;
    tileY = M2C_FIELD(effect, u8 *, BRIDGE_EMIT_TILE_Y_OFF);
    tileX = M2C_FIELD(effect, u8 *, BRIDGE_EMIT_TILE_X_OFF);
    if ((u32)tileX > (u32)tileY) {
        M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SPAN_X_OFF) = (s32)((((s32)(tileX * BRIDGE_EMIT_TILE_PX_X) >> 1) - BRIDGE_EMIT_LONG_AXIS_CORR) << 12);
        xStepScale = BRIDGE_EMIT_STEP_SCALE;
        fx_div_by_whole(&xStep, &xStepScale, M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF));
        fx_copy(effect + BRIDGE_EMIT_STEP_OFF, &xStep);
        M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SPAN_Y_OFF) = (s32)(((s32)(M2C_FIELD(effect, u8 *, BRIDGE_EMIT_TILE_Y_OFF) * BRIDGE_EMIT_TILE_PX_Y) >> 1) << 12);
        M2C_FIELD(effect, s8 *, BRIDGE_EMIT_LONG_AXIS_OFF) = 1;
    } else {
        M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SPAN_Y_OFF) = (s32)((((s32)(tileY * BRIDGE_EMIT_TILE_PX_Y) >> 1) - BRIDGE_EMIT_LONG_AXIS_CORR) << 12);
        yStepScale = BRIDGE_EMIT_STEP_SCALE;
        fx_div_by_whole(&yStep, &yStepScale, M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF));
        fx_copy(effect + BRIDGE_EMIT_STEP_OFF, &yStep);
        M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SPAN_X_OFF) = (s32)(((s32)(M2C_FIELD(effect, u8 *, BRIDGE_EMIT_TILE_X_OFF) * BRIDGE_EMIT_TILE_PX_X) >> 1) << 12);
        M2C_FIELD(effect, s8 *, BRIDGE_EMIT_LONG_AXIS_OFF) = 0;
    }
    baseSpanX = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SPAN_X_OFF);
    fx_copy(effect + BRIDGE_EMIT_BASE_SPAN_X, &baseSpanX);
    baseSpanY = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SPAN_Y_OFF);
    fx_copy(effect + BRIDGE_EMIT_BASE_SPAN_Y, &baseSpanY);
    M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_RELOAD) = (s32)M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF);
    M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SEED_OFF) = 0;
}

/* Bridge-construction effect: while its spawn timer is running, emit a short
 * sparkle sprite at a jittered position and append it to the effect list; once
 * the timer runs out, restore the base position and reload the timer/counter.
 * NOTE (same execution): the vector copy here (fx_pos_init_from_entity) duplicates
 * vector2f_init_xy, and the list insert (c_list_push_back) duplicates
 * d_list_push_back; both keep their old symbol names elsewhere. */
void bridge_construction_effect_spawn(void *effect) {
    extern M2C_UNK g_bridge_construction_effect_file_tag;
    s32 base_pos[3], jitter[3], spawn_pos[3], jitter2[3], sprite_pos[3];
    s32 jitter_x, jitter_y, raw_jitter_x, raw_jitter_y, rgb555[2];
    s32 color_copy, color_adjusted, color_copy2, color_adjusted2, saved_y, saved_x;
    s32 timer, counter, sparkle;

    fx_pos_init_from_entity(base_pos, effect + BRIDGE_FX_VEC_A_OFF);
    timer = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF);
    if (timer >= 0) {
        M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF) = timer - 1;
        raw_jitter_x = (rng_next_scaled(rng_get_context(), &g_bridge_construction_effect_file_tag, 362, 11) - 5) << 12;
        fx_copy(&jitter_x, &raw_jitter_x);
        raw_jitter_y = (rng_next_scaled(rng_get_context(), &g_bridge_construction_effect_file_tag, 363, 11) - 5) << 12;
        fx_copy(&jitter_y, &raw_jitter_y);
        sparkle = effect_alloc(BRIDGE_SPARKLE_ALLOC_SIZE, &g_bridge_construction_effect_file_tag, BRIDGE_SPARKLE_ALLOC_ID);
        if (sparkle != 0) {
            vector2f_init_xy(jitter, &jitter_x, &jitter_y);
            vec2_add(spawn_pos, effect + BRIDGE_FX_VEC_A_OFF, jitter);
            counter = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SEED_OFF);
            M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SEED_OFF) = counter - 1;
            sparkle = ((void *(*)(void *, s32, void *, ...))bridge_construction_effect_sparkle_init)(sparkle, M2C_FIELD(effect, s32 *, BRIDGE_CONSTRUCTION_EFFECT_ANIM_HANDLE), spawn_pos, counter);
        }
        sprite_set_shade(sparkle + BRIDGE_SPARKLE_SPRITE_OFF, 31);
        color3_init(rgb555, 31, 31, 31);
        sprite_set_rgb555(sparkle + BRIDGE_SPARKLE_SPRITE_OFF, rgb555);
        vector2f_init_xy(jitter2, &jitter_x, &jitter_y);
        vec2_add(sprite_pos, effect + BRIDGE_FX_VEC_A_OFF, jitter2);
        sprite_set_pos(sparkle + BRIDGE_SPARKLE_SPRITE_OFF, sprite_pos);
        sprite_set_alpha(sparkle + BRIDGE_SPARKLE_SPRITE_OFF, 200);
        c_list_push_back(effect + BRIDGE_FX_SPARKLE_LIST_OFF, sparkle);
        counter = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_STEP_OFF);
        if (M2C_FIELD(effect, u8 *, BRIDGE_EMIT_LONG_AXIS_OFF) != 0) {
            color_copy = counter;
            fx_accumulate(&color_adjusted, effect + BRIDGE_EMIT_SPAN_X_OFF, &color_copy);
        } else {
            color_copy2 = counter;
            fx_accumulate(&color_adjusted2, effect + BRIDGE_EMIT_SPAN_Y_OFF, &color_copy2);
        }
        M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SEED_OFF) = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SEED_OFF) - 1;
        return;
    }
    M2C_FIELD(effect, s32 *, BRIDGE_FX_SPAWN_TIMER_OFF) = M2C_FIELD(effect, s32 *, BRIDGE_FX_SPAWN_TIMER_OFF) - 1;
    saved_x = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_BASE_SPAN_X);
    fx_copy(effect + BRIDGE_EMIT_SPAN_X_OFF, &saved_x);
    saved_y = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_BASE_SPAN_Y);
    fx_copy(effect + BRIDGE_EMIT_SPAN_Y_OFF, &saved_y);
    M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_OFF) = M2C_FIELD(effect, s32 *, BRIDGE_EMIT_TIMER_RELOAD);
    M2C_FIELD(effect, s32 *, BRIDGE_EMIT_SEED_OFF) = 0;
}

void *bridge_construction_effect_sparkle_init(void *sparkle, s32 dlistId, void *spawnPos, s16 seed) {
    s32 rng_get_context();
    s32 rng_next_scaled(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    extern M2C_UNK bridge_sparkle_angle_rng_state;
    M2C_UNK scaledAngle;
    s32 angleJitter;
    s32 targetAngle;
    s32 spawnY;
    s32 spawnX;

    /* Set up a bridge-construction sparkle from its spawn position: clear the
     * d-list links and embedded sprite, store the owning d-list id and seed,
     * then build a fixed-point start angle (the base angle scaled by three plus
     * a random jitter) as the rotation target, reset fade/state, and copy the
     * spawn x/y into the sparkle's position vector. SAME EXECUTION: none - this
     * initializer's field layout is unique; the closest sprite initializers
     * (init_artillery_sprite, menu_entry_child_init) share the zero/position
     * idiom but store different fields. */
    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_NEXT_OFF) = 0;
    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_PREV_OFF) = 0;
    mem_fill_words(0, sparkle + BRIDGE_SPARKLE_SPRITE_OFF, 60);
    fx_vec_init(sparkle + BRIDGE_SPARKLE_POS_VEC_OFF);
    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_LIST_ID_OFF) = dlistId;
    M2C_FIELD(sparkle, s8 *, BRIDGE_SPARKLE_ACTIVE_OFF) = 0;
    M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_AGE_OFF) = seed;
    M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) = 0;
    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_ANGLE_OFF) = BRIDGE_SPARKLE_ANGLE_INIT;
    fx_mul_f32_to_result_thunk(&scaledAngle, sparkle + BRIDGE_SPARKLE_ANGLE_OFF, 3.0f);
    angleJitter = rng_next_scaled(rng_get_context(), &bridge_sparkle_angle_rng_state, 46, 2048);
    fx_add(&targetAngle, &scaledAngle, &angleJitter);
    fx_copy(sparkle + BRIDGE_SPARKLE_TARGET_OFF, &targetAngle);
    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_STATE_OFF) = BRIDGE_SPARKLE_STATE_GROW;
    spawnX = M2C_FIELD(spawnPos, s32 *, 4);
    fx_copy(sparkle + BRIDGE_SPARKLE_POS_X, &spawnX);
    spawnY = M2C_FIELD(spawnPos, s32 *, 8);
    fx_copy(sparkle + BRIDGE_SPARKLE_POS_Y, &spawnY);
    return sparkle;
}

/* Per-frame update for the bridge-construction effect: emit any queued sparkles,
 * then advance each sparkle's fixed-point angle toward its target while its
 * brightness ramps up, fade it back out and drop it once it is spent.  Returns
 * 1 when the effect's force flag is set or no live sparkles remain.  No other
 * function has the same execution. */
s32 bridge_construction_effect_slot_04(void *effect) {
    s32 fx_greater(void *, s32 *);
    M2C_UNK fx_angle_add_deg(M2C_UNK *, void *, s32);
    M2C_UNK refresh_sprite_screen_y_from_world(s32, void *, M2C_UNK);
    void bridge_construction_effect_spawn(void *);
    s32 targetAngle;
    s32 clampedAngle;
    s32 limitAngle;
    M2C_UNK angleStep;
    s32 state;
    s32 stateAfter;
    s32 phase;
    s32 toggledA;
    s32 toggledB;
    s32 alive;
    s32 aliveCount;
    void *sparkle;
    s32 age;
    s32 reachedTarget;

    if (M2C_FIELD(effect, s32 *, BRIDGE_FX_SPAWN_TIMER_OFF) != 0) {
        bridge_construction_effect_spawn(effect);
    }
    sparkle = M2C_FIELD(effect, void **, BRIDGE_FX_SPARKLE_LIST_OFF);
    aliveCount = 0;
    if (sparkle != NULL) {
        do {
            refresh_sprite_screen_y_from_world(sparkle + BRIDGE_SPARKLE_SPRITE_OFF, effect + BRIDGE_FX_POS_OFF, 0);
            age = M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_AGE_OFF);
            M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_AGE_OFF) = (s16)(age + 1);
            if ((s32)age >= 0) {
                state = M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_STATE_OFF);
                switch (state) { /* irregular */
                case BRIDGE_SPARKLE_STATE_GROW:
                    M2C_FIELD(sparkle, s8 *, BRIDGE_SPARKLE_ACTIVE_OFF) = 1;
                    fx_angle_add_deg(&angleStep, sparkle + BRIDGE_SPARKLE_ANGLE_OFF, BRIDGE_SPARKLE_ANGLE_STEP);
                    limitAngle = M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TARGET_OFF);
                    if (fx_greater(sparkle + BRIDGE_SPARKLE_ANGLE_OFF, &limitAngle) != 0) {
                        clampedAngle = M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TARGET_OFF);
                        fx_copy(sparkle + BRIDGE_SPARKLE_ANGLE_OFF, &clampedAngle);
                    }
                    reachedTarget = 0;
                    M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) = (s16)(M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) + 4);
                    if ((s32)M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) > BRIDGE_SPARKLE_FADE_MAX) {
                        M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) = BRIDGE_SPARKLE_FADE_MAX;
                    }
                    if (M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) == BRIDGE_SPARKLE_FADE_MAX) {
                        targetAngle = M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TARGET_OFF);
                        if (fx_angle_equal(sparkle + BRIDGE_SPARKLE_ANGLE_OFF, &targetAngle) != 0) {
                            reachedTarget = 1;
                        }
                    }
                    if (reachedTarget != 0) {
                        M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_STATE_OFF) = BRIDGE_SPARKLE_STATE_FADE;
                    }
                    break;
                case BRIDGE_SPARKLE_STATE_FADE:
                    sprite_set_shade(sparkle + BRIDGE_SPARKLE_SPRITE_OFF, (u8)M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF));
                    M2C_FIELD(sparkle, s8 *, BRIDGE_SPARKLE_SHADE_OFF) = (s8)(231 - M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF));
                    M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) = (s16)(M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) - 4);
                    if ((s32)M2C_FIELD(sparkle, s16 *, BRIDGE_SPARKLE_FADE_OFF) < 0) {
                        M2C_FIELD(sparkle, s8 *, BRIDGE_SPARKLE_ACTIVE_OFF) = 0;
                        M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_STATE_OFF) = BRIDGE_SPARKLE_STATE_DEAD;
                    }
                    break;
                }
                phase = age & 3;
                if (phase == 0) {
                    if (M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TOGGLE_A_OFF) == 0) {
                        toggledA = 1;
                    } else {
                        toggledA = 0;
                    }
                    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TOGGLE_A_OFF) = toggledA;
                }
                if (phase == 1) {
                    if (M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TOGGLE_B_OFF) == 0) {
                        toggledB = 1;
                    } else {
                        toggledB = 0;
                    }
                    M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_TOGGLE_B_OFF) = toggledB;
                }
            }
            stateAfter = M2C_FIELD(sparkle, s32 *, BRIDGE_SPARKLE_STATE_OFF);
            sparkle = M2C_FIELD(sparkle, void **, BRIDGE_SPARKLE_NEXT_OFF);
            if (stateAfter != BRIDGE_SPARKLE_STATE_DEAD) {
                alive = 1;
            } else {
                alive = 0;
            }
            aliveCount += alive;
        } while (sparkle != NULL);
    }
    M2C_FIELD(effect, s32 *, BRIDGE_FX_FRAME_OFF) = (s32)(M2C_FIELD(effect, s32 *, BRIDGE_FX_FRAME_OFF) + 1);
    if ((((u32)(M2C_FIELD(effect, u8 *, BRIDGE_FX_FLAGS_OFF) << 31) >> 31) != 0) || (aliveCount == 0)) {
        return 1;
    }
    return 0;
}

s32 fx_angle_equal(s32 *left, s32 *right) {
    /* Return 1 when the two Q12 fixed-point angle cells hold the same value, else 0.
       SAME EXECUTION: crc32_context_equal (main_020EF244.c) uses this same equality
       compare and return-1-or-0 shape; fx_less (main_0200F4E0.c) and fx_greater
       share the compare-and-return shape with a different condition code. */
    if (*left == *right) {
        return 1;
    }
    return 0;
}
