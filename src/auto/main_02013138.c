/* 16 functions from 0x02013138 to 0x02013B88 (main), found by ds-decomp. */
#include "common.h"

/* Initialize a coconut-storm draw sprite: store the effect kind and the three corner
 * vectors as fixed-point position, doubled edge vector and second-difference vector,
 * then set the rotation state and the per-frame angle step.
 * NOTE (same execution): init_artillery_sprite and init_upgrade_sprite run this same
 * sprite-initializer with different field offsets and effect kind ids. */
void *init_coconut_storm_sprite(void *sprite, s32 kind, s32 *origin, s32 *edge, s32 *farCorner, s32 angleWhole) {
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
    M2C_FIELD(sprite, s32 *, STORM_SPRITE_ALPHA) = 0;
    return sprite;
}

/* Evaluates the coconut-storm sprite's quadratic flight-path curve at its progress
 * parameter (the STORM_SPRITE_ROTATION field) and writes the fx position to `out`.
 * Horner form per axis: P = start + t*(linear + t*quad). Same execution as
 * bezier_curve_evaluate (which takes t as an argument) and the other twins
 * bezier_curve_evaluate_stored_t/artillery_effect_bezier_evaluate/upgrade_sprite_bezier_evaluate. */
void coconut_storm_sprite_bezier_evaluate(M2C_UNK out, void *sprite) {
    M2C_UNK fx_mul12(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    M2C_UNK fx_add(M2C_UNK *, void *, M2C_UNK *);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK pointX;
    M2C_UNK pointY;
    M2C_UNK tCx;
    M2C_UNK linearX;
    M2C_UNK tLinearX;
    s32 startX;
    M2C_UNK xAcc;
    M2C_UNK tCy;
    M2C_UNK linearY;
    M2C_UNK tLinearY;
    s32 startY;
    M2C_UNK yAcc;

    fx_mul12(&tCx, sprite + STORM_SPRITE_ROTATION, sprite + STORM_SPRITE_CURVE_X);
    fx_copy(&pointX, &tCx);
    fx_add(&linearX, sprite + STORM_SPRITE_EDGE_X, &pointX);
    fx_mul12(&tLinearX, sprite + STORM_SPRITE_ROTATION, &linearX);
    fx_copy(&pointX, &tLinearX);
    startX = M2C_FIELD(sprite, s32 *, STORM_SPRITE_POS_X);
    fx_accumulate(&xAcc, &pointX, &startX);
    fx_mul12(&tCy, sprite + STORM_SPRITE_ROTATION, sprite + STORM_SPRITE_CURVE_Y);
    fx_copy(&pointY, &tCy);
    fx_add(&linearY, sprite + STORM_SPRITE_EDGE_Y, &pointY);
    fx_mul12(&tLinearY, sprite + STORM_SPRITE_ROTATION, &linearY);
    fx_copy(&pointY, &tLinearY);
    startY = M2C_FIELD(sprite, s32 *, STORM_SPRITE_POS_Y);
    fx_accumulate(&yAcc, &pointY, &startY);
    vector2f_init_xy(out, &pointX, &pointY);
}

/* Draws the coconut-storm effect's billboards: projects the effect's world point
 * to the screen, uploads its palette/texture atlas, writes the screen-origin GX
 * FIFO registers, then walks the child list and sizes each child sprite's quad
 * from its texture. Same execution as the other slot_05 effect drawers
 * (generic_explosion_effect_slot_05, freeze_effect_slot_05,
 * e_attack_effect_slot_05, lightning_bolt_effect_slot_05); only the FIFO command
 * ids and the child-list offsets differ. */
void coconut_storm_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 paletteInfo[12];
    s16 screenPos[4];
    u8 spriteSize[8];
    void *spriteManager;
    void *textureAtlas;
    void *child;
    void *sprite;
    void **spriteList;
    s32 screenX, screenY;
    u16 width, height;

    point2d_init(screenPos);
    if (!is_world_point_visible(effect + 16, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(effect, spriteManager))
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(paletteInfo, void **, 8), void **, 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, spriteManager + 16, textureAtlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPos[2];
    screenY = screenPos[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;
    child = M2C_FIELD(effect, void **, 68);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 72) && (spriteList = M2C_FIELD(child, void ***, 8)) != NULL && (sprite = *spriteList) != NULL) {
                if (M2C_FIELD(child, s32 *, 132) < 6)
                    sprite_configure_render(child + 12, spriteList[M2C_FIELD(child, s32 *, 132)], 0);
                width = M2C_FIELD(*(void **)sprite, u16 *, 4);
                height = M2C_FIELD(*(void **)sprite, u16 *, 6);
                if (width > 8)
                    width--;
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos(child + 12, spriteSize);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single(child + 12);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = *(void **)child;
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Construct a coconut-storm effect in place from a fresh slot: install the d-list,
 * base and coconut-storm effect vtables, store the slot id, zero the two embedded
 * fx vectors, the board point, the +68 triple and the +80 word, then init the
 * last fx vector. `coconut_storm_effect_vtable` is the coconut-storm effect's vtable.
 * NOTE (same execution): arrow_volley_effect_init_from_slot, func_0201088c and
 * upgrade_effect_init_base are byte-for-byte twins with other effect vtables. */
M2C_UNK coconut_storm_effect_init_from_slot(s32 effectAddr, M2C_UNK slotId) {
    void *effect = (void *)effectAddr;
    M2C_UNK c_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK coconut_storm_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = slotId;
    fx_vec_init(effect + 16);
    fx_vec_init(effect + 40);
    point2d_init(effect + 56);
    M2C_FIELD(effect, M2C_UNK **, 0) = &coconut_storm_effect_vtable;
    c_list_init(effect + 68);
    M2C_FIELD(effect, s32 *, 80) = 0;
    fx_vec_init(effect + 92);
    return effectAddr;
}

/* Allocate a coconut-storm effect object and construct it in the fresh slot from
 * the caller's source ref; if allocation fails, nothing is created. This is the
 * handler paired with coconut_storm_effect_spawn for effect kind 25.
 * NOTE (same execution): sim_produce_unit_entity_command_create_from_ref,
 * sim_garrison_entity_command_create_from_ref, create_positioned_entity_command_no_target and func_020144cc
 * run this same allocate-then-init-from-ref body with other sizes, tags and lines. */
void coconut_storm_effect_create_from_ref(M2C_UNK sourceRef) {
    M2C_UNK coconut_storm_effect_init_from_slot(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_coconut_storm_effect_file_tag;
    s32 effectAddr;

    effectAddr = effect_alloc(COCONUT_STORM_EFFECT_SIZE, &g_coconut_storm_effect_file_tag, 471);
    if (effectAddr == 0) {
        return;
    }
    coconut_storm_effect_init_from_slot(effectAddr, sourceRef);
}

/* Vtable slot 09 of the coconut-storm effect: raise EFFECT_FLAG_STATE in the
 * effect's COCONUT_STORM_EFFECT_FLAGS byte, leaving the other flag bits intact.
 * NOTE (same execution): arrow_volley_effect_slot_09, cluster_bomb_effect_slot_09
 * and victory_effect_slot_09 are byte-identical state-bit setters on the same
 * shared EffectDrawFlags byte. */
void coconut_storm_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the coconut-storm effect: set the active bit in the effect's
 * COCONUT_STORM_EFFECT_FLAGS byte, leaving the other flag bits intact.
 * NOTE (same execution): cluster_bomb_effect_slot_08, victory_effect_slot_08,
 * arrow_volley_effect_slot_08, artillery_effect_slot_08 and the other
 * *_effect_slot_08 handlers raise EFFECT_FLAG_ACTIVE with this same byte-OR. */
void coconut_storm_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, COCONUT_STORM_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/*
 * Constructor for a crab-swarm effect entry. Installs the base/crab-swarm
 * vtables, zeroes the two embedded vectors, the board position and the flag
 * byte, takes a fresh slot id, sets up the list/byte-vector/child effect,
 * copies the source pair, flag bytes and value into the transform, then syncs
 * it. This is the same init sequence as the sibling effect constructors
 * (monkey_swarm_effect_init, arrow_volley_effect_init, space_laser_effect_init, ...); only the final vtable,
 * payload sizes and ids differ.
 */
M2C_UNK crab_swarm_effect_init(s32 effectAddr, M2C_UNK source, M2C_UNK flags, s32 *valuePtr) {
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)source;
    u8 *flagBytes = (u8 *)flags;
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, crab_swarm_effect_vtable, data_02142ecc;
    extern s32 g_effect_slot_id_next;
    extern u8 g_crab_swarm_spawn_grid[];
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    void make_board_pos(void *, s32, s32);
    void d_list_init(void *);
    void vector2u8_init(void *);
    M2C_UNK fx_vec_init(void *);

    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, void *, s32, s32);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void mem_fill_bytes(void *, s32, s32);
    void crab_swarm_effect_set_emitter_pos(void *);
    s32 value;
    u8 boardPos[8];
    s32 vec2Y, vec2X, vec1Y, vec1X, srcY, srcX;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    vec1X = 0;
    vec1Y = 0;
    vector2f_init_xy(effect + 16, &vec1X, &vec1Y);
    M2C_FIELD(effect, s32 *, 28) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    vec2X = 0;
    vec2Y = 0;
    vector2f_init_xy(effect + 40, &vec2X, &vec2Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos(effect + 56, 0, 0);
    M2C_FIELD(effect, u8 *, 64) &= ~1;
    M2C_FIELD(effect, u8 *, 64) &= ~2;
    M2C_FIELD(effect, u8 *, 64) &= ~4;
    M2C_FIELD(effect, u8 *, 64) &= ~8;
    M2C_FIELD(effect, s32 *, 36) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &crab_swarm_effect_vtable;
    d_list_init(effect + 72);
    vector2u8_init(effect + 104);
    fx_vec_init(effect + 112);
    srcX = src[1];
    fx_copy(effect + 20, &srcX);
    srcY = src[2];
    fx_copy(effect + 24, &srcY);
    M2C_FIELD(effect, u8 *, 88) = flagBytes[0];
    M2C_FIELD(effect, u8 *, 89) = flagBytes[1];
    value = *valuePtr;
    fx_copy(effect + 28, &value);
    M2C_FIELD(effect, s32 *, 92) = 20;
    M2C_FIELD(effect, s32 *, 96) = 0;
    init_byte_board_pos(boardPos, 1, 1);
    M2C_FIELD(effect, u8 *, 108) = boardPos[4];
    M2C_FIELD(effect, u8 *, 109) = boardPos[5];
    M2C_FIELD(effect, s32 *, 100) = rng_next_scaled(rng_get_context(), &data_02142ecc, 374, 4) + 3;
    M2C_FIELD(effect, s32 *, 68) = effect_alloc(12, &data_02142ecc, 377);
    mem_fill_bytes(g_crab_swarm_spawn_grid, 0, 16);
    crab_swarm_effect_set_emitter_pos(effect);
    return effectAddr;
}

/* Crab-swarm effect teardown, vtable slot 00: restore the class vtable at +0,
 * free the sprite-animation table at +68, drain the child sprite d-list at +72
 * (its node count is at +84) by calling each node's destroy method, then release
 * the list head. The table handle is left in r0 by the preceding check, so
 * effect_free() is called with no explicit argument.
 * NOTE (same execution): crab_swarm_effect_slot_01 is this teardown plus a final
 * effect_free of the effect itself; monkey_swarm_effect_slot_00,
 * upgrade_effect_slot_00 and lightning_bolt_effect_slot_00 repeat it with other
 * vtables and field offsets. */
void *crab_swarm_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK crab_swarm_effect_vtable;
    void **child;
    void (**vtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, CRAB_SWARM_EFFECT_VTABLE) = &crab_swarm_effect_vtable;
    if (M2C_FIELD(effect, s32 *, CRAB_SWARM_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, CRAB_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_back(effect + CRAB_SWARM_BASE_CHILD_LIST_OFF);
            if (child != NULL) {
                vtable = (void (**)(void *))*child;
                vtable[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, CRAB_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0);
    }
    d_list_destructor(effect + CRAB_SWARM_BASE_CHILD_LIST_OFF);
    return effect;
}

s32 crab_swarm_animation_deleting_destructor(s32 animation) {
    /* Deleting destructor (slot 1 of crab_swarm_animation_vtable): release the
     * 172-byte spawned crab-swarm animation child through effect_free and return
     * `this`. The handle stays in r0 from the caller, so effect_free takes no
     * explicit argument. NOTE (same execution): unit_container_effect_delete,
     * movie_vram_transfer_slot_01, cxxabiv1_vmi_class_type_info_slot_00,
     * cxxabiv1_type_info_non_deleting_destructor and
     * mods_archive_stream_deleting_destructor run the same free-then-return-`this`
     * skeleton with their own release helpers. */
    M2C_UNK effect_free();
    effect_free();
    return animation;
}

/* Crab-swarm effect destructor (vtable slot 01): restore the class vtable, free
 * the sprite-animation table at +68, drain the child sprite d_list at +72 through
 * each node's destroy method, then release the list head and free the effect itself.
 * The table handle is left in r0 by the preceding check, so effect_free() is called
 * with no explicit argument.
 * NOTE (same execution): crab_swarm_effect_slot_00 is this same teardown without the
 * final effect_free; monkey_swarm_effect_slot_01, upgrade_effect_slot_01 and
 * lightning_bolt_effect_destroy repeat it with other vtables and field offsets. */
void *crab_swarm_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK crab_swarm_effect_vtable;
    void **child;
    void (**vtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, CRAB_SWARM_EFFECT_VTABLE) = &crab_swarm_effect_vtable;
    if (M2C_FIELD(effect, s32 *, CRAB_SWARM_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, CRAB_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_back((u8 *)effect + CRAB_SWARM_BASE_CHILD_LIST_OFF);
            if (child != NULL) {
                vtable = (void (**)(void *))*child;
                vtable[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, CRAB_SWARM_BASE_CHILD_LIST_OFF + D_LIST_COUNT) != 0);
    }
    d_list_destructor((u8 *)effect + CRAB_SWARM_BASE_CHILD_LIST_OFF);
    effect_free(effect);
    return effect;
}

/* Spawn callback for crab-swarm effects (kind 32): allocates the 124-byte effect
 * block, copies the caller's in/out param into a local and passes it with the fx
 * position and source bytes to crab_swarm_effect_init. Returns early if the arena
 * cannot allocate. NOTE (same execution): arrow_high_light_effect_setup, arrow_volley_effect_setup,
 * flash_effect_spawn and generic_explosion_effect_spawn are this same allocate/copy-param/init skeleton
 * with other sizes, tags, ids and init functions. */
void crab_swarm_effect_setup(M2C_UNK pos, M2C_UNK source, s32 *param) {
    M2C_UNK crab_swarm_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_crab_swarm_effect_alloc_tag;
    s32 paramValue;
    s32 effect;

    effect = effect_alloc(CRAB_SWARM_EFFECT_ALLOC_SIZE, &g_crab_swarm_effect_alloc_tag, CRAB_SWARM_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    paramValue = *param;
    crab_swarm_effect_init(effect, pos, source, &paramValue);
}

void crab_swarm_effect_slot_02(void *effect) {
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    s32 get_widget_anim(s32, M2C_UNK);
    s32 *animTable;
    void *child;

    /* Cache three widget-anim ids in the effect's +68 table, then walk the +76
     * child list, giving each child the table and sizing its two sprites. */
    M2C_FIELD(M2C_FIELD(effect, s32 **, CRAB_SWARM_EFFECT_ANIM_TABLE), s32 *, 0) = get_widget_anim(CRAB_SWARM_ANIM_BASE + 0, 0);
    M2C_FIELD(M2C_FIELD(effect, s32 **, CRAB_SWARM_EFFECT_ANIM_TABLE), s32 *, 4) = get_widget_anim(CRAB_SWARM_ANIM_BASE + 1, 0);
    M2C_FIELD(M2C_FIELD(effect, s32 **, CRAB_SWARM_EFFECT_ANIM_TABLE), s32 *, 8) = get_widget_anim(CRAB_SWARM_ANIM_BASE + 2, 0);
    child = M2C_FIELD(effect, void **, CRAB_SWARM_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        animTable = M2C_FIELD(effect, s32 **, CRAB_SWARM_EFFECT_ANIM_TABLE);
        M2C_FIELD(child, s32 **, CRAB_SWARM_CHILD_ANIM_TABLE) = animTable;
        if (animTable != NULL) {
            sprite_configure_render(child + CRAB_SWARM_CHILD_SPRITE_A, *M2C_FIELD(child, s32 **, CRAB_SWARM_CHILD_ANIM_TABLE), 0);
            sprite_configure_render(child + CRAB_SWARM_CHILD_SPRITE_B, *(M2C_FIELD(child, s32 **, CRAB_SWARM_CHILD_ANIM_TABLE) + M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX)), 0);
        }
        child = M2C_FIELD(child, void **, CRAB_SWARM_CHILD_NEXT);
    } while (child != NULL);
}

/* Vtable slot 03: clear the three cached widget-anim ids in the effect's +68
 * table and null each +76 child's back-pointer to that table, detaching sprites
 * before teardown.
 * NOTE (same execution): coconut_storm_effect_slot_03, roar_effect_slot_03,
 * monkey_swarm_effect_slot_03 and lightning_bolt_effect_slot_03 run this same
 * zero-table-then-walk-children body with other table offsets/counts and child
 * field offsets. */
void crab_swarm_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    for (i = 0; i < 3; i++) {
        ((s32 **)(effect))[68 / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + 76);
    if (child == NULL) {
        return;
    }
    do {
        *(s32 *)((u8 *)child + 12) = 0;
        child = *(void **)((u8 *)child + 4);
    } while (child != NULL);
}

/* Refresh the crab-swarm effect's placement from the unit named by its query slot:
 * reject a ref that is not current or has a distinct parent, copy the unit's part-shape
 * width/height into the effect's board bytes, overwrite its two fixed-point coordinates
 * with the unit's world position, and accumulate half the part width into x.
 * NOTE (same execution): monkey_swarm_effect_update_from_unit is a byte-for-byte twin (part bytes at +104/+105);
 * arrow_volley_effect_update_from_unit, upgrade_effect_update_from_unit,
 * coconut_storm_effect_update_from_unit and func_0200f958 share this tracking skeleton
 * with their own query offsets, speeds and scales. */
void crab_swarm_effect_update_from_unit(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    void *catalog_get_part_offset(void *);
    void *get_unit_world_pos(void *, s32);
    M2C_UNK fx_copy(void *, s32 *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    s32 isCurrentRef;
    s32 unit;
    s16 product;
    void *partShape;
    void *worldPos;
    s32 halfWidthFp, halfWidthAccum, worldY, worldX;

    isCurrentRef = same_unit_ref((void *)((u8 *)effect + CRAB_SWARM_EFFECT_QUERY_POS), get_current_ref()) == 0;
    if (isCurrentRef == 0) {
        return;
    }
    unit = (s32)get_entity_at_query_pos((void *)((u8 *)effect + CRAB_SWARM_EFFECT_QUERY_POS));
    if (unit == 0) {
        return;
    }
    if (has_distinct_parent_ref() != 0) {
        return;
    }
    partShape = catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ACTOR_BOARD_POS));
    M2C_FIELD(effect, u8 *, CRAB_SWARM_EFFECT_PART_X) = M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_WIDTH);
    M2C_FIELD(effect, u8 *, CRAB_SWARM_EFFECT_PART_Y) = M2C_FIELD(partShape, u8 *, CATALOG_PART_SHAPE_HEIGHT);
    worldPos = get_unit_world_pos((void *)unit, (product = M2C_FIELD(effect, u8 *, CRAB_SWARM_EFFECT_PART_X) * 24, 0));
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL0), &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy((void *)((u8 *)effect + FX_OBJ_VAL1), &worldY);
    halfWidthFp = (product >> 1) << 12;
    fx_accumulate(&halfWidthAccum, (M2C_UNK *)((u8 *)effect + FX_OBJ_VAL0), &halfWidthFp);
}

/* Refresh the crab-swarm effect's Q12 position from its tracked unit, then mirror
   the live x/y coordinates into the child sprite's emitter position vector.
   NOTE (same execution): monkey_swarm_effect_set_emitter_pos and
   arrow_volley_effect_set_emitter_pos run the same update-then-mirror sequence with
   their own emitter offsets. */
void crab_swarm_effect_set_emitter_pos(void *effect) {
    M2C_UNK fx_copy(void *, s32 *);
    void crab_swarm_effect_update_from_unit(void *);
    s32 posY;
    s32 posX;

    crab_swarm_effect_update_from_unit(effect);
    posX = M2C_FIELD(effect, s32 *, FX_OBJ_VAL0);
    fx_copy(effect + CRAB_SWARM_EFFECT_EMIT_POS_X, &posX);
    posY = M2C_FIELD(effect, s32 *, FX_OBJ_VAL1);
    fx_copy(effect + CRAB_SWARM_EFFECT_EMIT_POS_Y, &posY);
}
