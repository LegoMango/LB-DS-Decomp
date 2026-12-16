/* 20 functions from 0x02013B88 to 0x02014A48 (main), found by ds-decomp. */
/* Entity/effect update system: spawns sprite-effect entities, animates them and draws the registered effects through the 2D engine. */
#include "common.h"

#pragma cplusplus on
struct Entity {
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

static inline void entity_init(void *obj) {
    ((Entity *)obj)->v2();
}

static inline void entity_destroy(void *obj) {
    ((Entity *)obj)->v1();
}
#pragma cplusplus reset


/* Likely name: UpdateEffectSpawner
 * Per-frame update for the effect spawner: spawns new sprite effects up to the limit at +100, advances their state machines (fade-in, hold, fade-out) and updates linked vertices. Uses the manager pointers at +72/+76 and the spawn grid g_crab_swarm_spawn_grid.
 */
s32 crab_swarm_effect_slot_04(void *self) {
    /* Per-frame update of the crab-swarm spawner: tick the spawn counter and allocate one
     * child particle on a free tile of the 4x4 spawn grid, seed its two sprites, then walk
     * the child list driving the rise/hold/fall/done state machine and projecting both
     * sprites to the screen. Returns 1 when the effect's done bit is set or no children
     * remain.
     * NOTE (same execution): monkey_swarm_effect_slot_04, fire_ball_effect_slot_04 and
     * coconut_storm_effect_slot_04 run this same spawn/advance/cull pipeline with their
     * own particle templates, constants and field offsets. */
    void crab_swarm_effect_update_from_unit();
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void mem_fill_words(s32, void *, s32);
    void *rng_get_context(void);
    s32 rng_next_scaled(void *, void *, s32, s32);
    void fx_mul12_scale_whole_to_result_thunk(void *, void *, s32);
    void fx_add(void *, void *, void *);
    void fx_copy(void *, void *);
    void fx_sub(void *, void *, void *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void d_list_push_back(void *, void *);
    void vector2f_init_xy(void *, void *, void *);
    void sprite_set_pos(void *, void *);
    M2C_UNK init_byte_board_pos(void *, u8, u8);
    void sprite_set_size_from_byte_pos(void *, void *);
    void fx_sub_q12_ptr(void *, void *, void *);
    void *get_hud_context(void);
    void Hud_SetIconById(void *, Vec2b, s32, s32);
    void fx_accumulate(void *, void *, void *);
    void d_list_remove(void *, void *);
    void vec2_add(void *, void *, void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);

    extern M2C_UNK g_crab_swarm_effect_alloc_tag;
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK crab_swarm_animation_vtable;
    extern M2C_UNK g_crab_swarm_spawn_x_rng_state;
    extern u8 g_crab_swarm_spawn_grid[16];
    extern M2C_UNK g_crab_swarm_spawn_y_rng_state;

    void *child;
    void *nextChild;
    u8 fallPosB[12];
    u8 fallPosA[12];
    u8 risePosB[12];
    u8 risePosA[12];
    s32 worldB[3];
    u8 worldPosB[12];
    u8 worldPosA[12];
    u8 worldA[12];
    u8 whiteSpriteA[8];
    u8 whiteSpriteB[8];
    s32 childRise;
    s32 riseOffset;
    s32 tileYFx;
    s32 tileYScaled;
    s32 tileYRange;
    s32 tileYLo;
    s32 tileXFx;
    s32 tileXScaled;
    s32 tileXRange;
    s32 tileXLo;
    s32 fallbackY;
    s32 fallbackYScaled;
    s32 fallbackYRange;
    s32 fallbackYLo;
    s32 fallbackX;
    s32 fallbackXScaled;
    s32 fallbackXRange;
    s32 fallbackXLo;
    s32 fallRiseY;
    s32 riseDelta;
    s32 fallAccum;
    s32 fallStep;
    u8 fallBoardPos[8];
    u8 maxBoardPos[8];
    s32 stepResult;
    s32 stepValue;
    u8 riseBoardPos[8];
    s32 worldBY1;
    s32 worldBY2;
    Vec2b iconPos;

    s32 spawnIndex;
    void *spawnedChild;
    s32 animTable;
    s32 attempts;
    s32 tileY;
    s32 tileX;
    s32 holdTimer;

    crab_swarm_effect_update_from_unit(self);
    spawnIndex = M2C_FIELD(self, s32 *, CRAB_SWARM_EFFECT_SPAWN_TIMER);
    M2C_FIELD(self, s32 *, CRAB_SWARM_EFFECT_SPAWN_TIMER) = spawnIndex + 1;
    if (spawnIndex < M2C_FIELD(self, s32 *, CRAB_SWARM_EFFECT_SPAWN_LIMIT)) {
        spawnedChild = (void *)effect_alloc(172, &g_crab_swarm_effect_alloc_tag, 490);
        if (spawnedChild != NULL) {
            animTable = M2C_FIELD(self, s32 *, CRAB_SWARM_EFFECT_ANIM_TABLE);
            M2C_FIELD(spawnedChild, M2C_UNK **, 0) = &vtable_d_list_item;
            M2C_FIELD(spawnedChild, s32 *, 4) = 0;
            M2C_FIELD(spawnedChild, s32 *, 8) = 0;
            M2C_FIELD(spawnedChild, M2C_UNK **, 0) = &crab_swarm_animation_vtable;
            mem_fill_words(0, (u8 *)spawnedChild + 16, 60);
            mem_fill_words(0, (u8 *)spawnedChild + 76, 60);
            M2C_FIELD(spawnedChild, s32 *, CRAB_SWARM_CHILD_ANIM_TABLE) = animTable;
            M2C_FIELD(spawnedChild, u8 *, CRAB_SWARM_CHILD_SPRITE_A_VISIBLE) = 1;
            attempts = 0;
            M2C_FIELD(spawnedChild, u8 *, CRAB_SWARM_CHILD_SPRITE_B_VISIBLE) = 0;
            M2C_FIELD(spawnedChild, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) = 1;
            M2C_FIELD(spawnedChild, s32 *, CRAB_SWARM_CHILD_HOLD_TIMER) = 2;
            do {
                tileX = rng_next_scaled(rng_get_context(), &g_crab_swarm_spawn_x_rng_state, 64, 4);
                tileY = rng_next_scaled(rng_get_context(), &g_crab_swarm_spawn_y_rng_state, 65, 4);
                attempts++;
                if (g_crab_swarm_spawn_grid[tileX + tileY * CRAB_SWARM_SPAWN_GRID_W] == 0) {
                    break;
                }
            } while (attempts < 16);

            if (attempts == 16) {
                fallbackXLo = CRAB_SWARM_SPAWN_X_LO;
                fallbackXRange = CRAB_SWARM_SPAWN_X_RANGE;
                fx_mul12_scale_whole_to_result_thunk(&fallbackXScaled, &fallbackXRange, 4);
                fx_add(&fallbackX, &fallbackXLo, &fallbackXScaled);
                fx_copy((u8 *)spawnedChild + CRAB_SWARM_CHILD_POS_X, &fallbackX);
                fallbackYLo = CRAB_SWARM_SPAWN_Y_LO;
                fallbackYRange = CRAB_SWARM_SPAWN_Y_RANGE;
                fx_mul12_scale_whole_to_result_thunk(&fallbackYScaled, &fallbackYRange, 4);
                fx_add(&fallbackY, &fallbackYLo, &fallbackYScaled);
                fx_copy((u8 *)spawnedChild + CRAB_SWARM_CHILD_POS_Y, &fallbackY);
            } else {
                g_crab_swarm_spawn_grid[tileX + tileY * CRAB_SWARM_SPAWN_GRID_W] = 1;
                tileXLo = CRAB_SWARM_SPAWN_X_LO;
                tileXRange = CRAB_SWARM_SPAWN_X_RANGE;
                fx_mul12_scale_whole_to_result_thunk(&tileXScaled, &tileXRange, tileX);
                fx_add(&tileXFx, &tileXLo, &tileXScaled);
                fx_copy((u8 *)spawnedChild + CRAB_SWARM_CHILD_POS_X, &tileXFx);
                tileYLo = CRAB_SWARM_SPAWN_Y_LO;
                tileYRange = CRAB_SWARM_SPAWN_Y_RANGE;
                fx_mul12_scale_whole_to_result_thunk(&tileYScaled, &tileYRange, tileY);
                fx_add(&tileYFx, &tileYLo, &tileYScaled);
                fx_copy((u8 *)spawnedChild + CRAB_SWARM_CHILD_POS_Y, &tileYFx);
            }
            riseOffset = CRAB_SWARM_RISE_OFFSET;
            fx_sub(&childRise, (u8 *)spawnedChild + CRAB_SWARM_CHILD_POS_Y, &riseOffset);
            fx_copy((u8 *)spawnedChild + CRAB_SWARM_CHILD_RISE_Y, &childRise);
            M2C_FIELD(spawnedChild, s32 *, CRAB_SWARM_CHILD_STEP) = CRAB_SWARM_CHILD_STEP_INIT;
            M2C_FIELD(spawnedChild, u8 *, CRAB_SWARM_CHILD_FRAME) = 0;
            M2C_FIELD(spawnedChild, s32 *, CRAB_SWARM_CHILD_STATE) = CRAB_SWARM_STATE_RISE;
            M2C_FIELD(spawnedChild, u8 *, CRAB_SWARM_CHILD_SPRITE_B_VISIBLE) = 1;
        }
        sprite_set_shade((u8 *)spawnedChild + 16, 31);
        color3_init(whiteSpriteA, 31, 31, 31);
        sprite_set_rgb555((u8 *)spawnedChild + 16, whiteSpriteA);
        sprite_set_shade((u8 *)spawnedChild + 76, 31);
        color3_init(whiteSpriteB, 31, 31, 31);
        sprite_set_rgb555((u8 *)spawnedChild + 76, whiteSpriteB);
        d_list_push_back((u8 *)self + CRAB_SWARM_BASE_CHILD_LIST_OFF, spawnedChild);
    }

    child = M2C_FIELD(self, void **, CRAB_SWARM_EFFECT_CHILD_LIST);
    if (child != NULL) {
        do {
            nextChild = M2C_FIELD(child, void **, CRAB_SWARM_CHILD_NEXT);
            if (((u32)(M2C_FIELD(self, u8 *, FX_OBJ_FLAGS) << 29) >> 31) != 0 && M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STATE) == CRAB_SWARM_STATE_HOLD) {
                M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) = 1;
                M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STATE) = CRAB_SWARM_STATE_FALL;
            }
            iconPos = *(Vec2b *)((u8 *)self + CRAB_SWARM_EFFECT_QUERY_POS);
            switch (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STATE)) {
            case CRAB_SWARM_STATE_RISE:
                if (M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) <= 8) {
                    vector2f_init_xy(risePosA, (u8 *)child + CRAB_SWARM_CHILD_POS_X, (u8 *)child + CRAB_SWARM_CHILD_POS_Y);
                    sprite_set_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_A, risePosA);
                    init_byte_board_pos(riseBoardPos, 24, M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME));
                    sprite_set_size_from_byte_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_A, riseBoardPos);
                    stepValue = M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STEP);
                    fx_sub_q12_ptr(&stepResult, (u8 *)child + CRAB_SWARM_CHILD_POS_Y, &stepValue);
                    M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) = M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) + 1;
                    vector2f_init_xy(risePosB, (u8 *)child + CRAB_SWARM_CHILD_POS_X, (u8 *)child + CRAB_SWARM_CHILD_RISE_Y);
                    sprite_set_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_B, risePosB);
                    if (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) == 1) {
                        M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) = 2;
                    } else {
                        M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) = 1;
                        if (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ALT_TOGGLE) != 0) {
                            M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ALT_TOGGLE) = 0;
                        } else {
                            M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ALT_TOGGLE) = 1;
                        }
                    }
                    M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_SPRITE_B_VISIBLE) = 1;
                } else {
                    init_byte_board_pos(maxBoardPos, 24, 16);
                    sprite_set_size_from_byte_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_A, maxBoardPos);
                    M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) = 16;
                    M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_SPRITE_B_VISIBLE) = 0;
                    M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STATE) = CRAB_SWARM_STATE_HOLD;
                }
                break;
            case CRAB_SWARM_STATE_HOLD:
                holdTimer = M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_HOLD_TIMER);
                M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_HOLD_TIMER) = holdTimer - 1;
                if (holdTimer < 0) {
                    if (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_HUD_TOGGLE) != 0) {
                        M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_HUD_TOGGLE) = 0;
                    } else {
                        M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_HUD_TOGGLE) = 1;
                    }
                    M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_HOLD_TIMER) = 2;
                    Hud_SetIconById(get_hud_context(), iconPos, CRAB_SWARM_HUD_ICON_ID, 1);
                }
                break;
            case CRAB_SWARM_STATE_FALL:
                if (M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) > 8) {
                    vector2f_init_xy(fallPosA, (u8 *)child + CRAB_SWARM_CHILD_POS_X, (u8 *)child + CRAB_SWARM_CHILD_POS_Y);
                    sprite_set_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_A, fallPosA);
                    init_byte_board_pos(fallBoardPos, 24, M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME));
                    sprite_set_size_from_byte_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_A, fallBoardPos);
                    fallStep = M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STEP);
                    fx_accumulate(&fallAccum, (u8 *)child + CRAB_SWARM_CHILD_POS_Y, &fallStep);
                    M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) = M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_FRAME) - 1;
                    riseDelta = CRAB_SWARM_RISE_DELTA;
                    fx_add(&fallRiseY, (u8 *)child + CRAB_SWARM_CHILD_RISE_Y, &riseDelta);
                    vector2f_init_xy(fallPosB, (u8 *)child + CRAB_SWARM_CHILD_POS_X, &fallRiseY);
                    sprite_set_pos((u8 *)child + CRAB_SWARM_CHILD_SPRITE_B, fallPosB);
                    if (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) == 1) {
                        M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) = 2;
                    } else {
                        M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ANIM_INDEX) = 1;
                        if (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ALT_TOGGLE) != 0) {
                            M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ALT_TOGGLE) = 0;
                        } else {
                            M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_ALT_TOGGLE) = 1;
                        }
                    }
                    M2C_FIELD(child, u8 *, CRAB_SWARM_CHILD_SPRITE_B_VISIBLE) = 1;
                } else {
                    M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STATE) = CRAB_SWARM_STATE_DONE;
                }
                break;
            }

            if (M2C_FIELD(child, s32 *, CRAB_SWARM_CHILD_STATE) == CRAB_SWARM_STATE_DONE) {
                d_list_remove((u8 *)self + CRAB_SWARM_BASE_CHILD_LIST_OFF, child);
                if (child != NULL) {
                    entity_destroy(child);
                }
            }
            vector2f_init_xy(worldPosA, (u8 *)child + 148, (u8 *)child + 152);
            vec2_add(worldA, (u8 *)self + 16, worldPosA);
            refresh_sprite_screen_y_from_world((u8 *)child + 16, worldA, 10);
            vector2f_init_xy(worldPosB, (u8 *)child + 148, (u8 *)child + 156);
            vec2_add(worldB, (u8 *)self + 16, worldPosB);
            worldBY1 = worldB[1];
            fx_copy(worldA + 4, &worldBY1);
            worldBY2 = worldB[2];
            fx_copy(worldA + 8, &worldBY2);
            refresh_sprite_screen_y_from_world((u8 *)child + 76, worldA, 15);
            child = nextChild;
        } while (nextChild != NULL);
    }

    if (((u32)(M2C_FIELD(self, u8 *, FX_OBJ_FLAGS) << 31) >> 31) != 0 || M2C_FIELD(self, s32 *, CRAB_SWARM_EFFECT_CHILD_COUNT) == 0) {
        return 1;
    }
    return 0;
}

/* Draws one crab-swarm effect: projects the effect's world position to screen space, submits the
 * shared sprite atlas/palette to the 2D engine, then rebuilds the OAM rectangles of each effect
 * entity in the list at +76 (a primary sprite at +16 and a secondary one at +76) and commits
 * them to the GX command FIFO.
 *
 * Same execution as the other effect drawers (e_attack_effect_slot_05,
 * lightning_bolt_effect_slot_05, fire_ball_effect_slot_05, roar_effect_slot_05,
 * upgrade_effect_slot_05, artillery_effect_slot_05): this identical draw pipeline is shared;
 * only the effect-specific constants and entity field offsets differ.
 */
void crab_swarm_effect_slot_05(void *self) {
    void point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *, void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(s32);
    void sprite_configure_render(void *, s32, s32);
    M2C_UNK init_byte_board_pos(void *, u8, u8);
    void sprite_set_size_from_byte_pos(void *, void *);
    void sprite_submit_state_single();
    extern M2C_UNK *g_game_state_root;
    extern M2C_UNK g_sprite_upload_buffer;
    struct {
        s16 v[4];
    } screenBounds;
    struct {
        u8 pad[8];
        void *atlas;
    } atlasInfo;
    u8 oamRect2[8], oamRect1[8];
    void *spriteManager, *effect, *spriteData, *textureList, *spriteList, *spriteBank;
    s32 coordX, coordY, screenX, screenY;
    u16 texHeight, texWidth;

    point2d_init(&screenBounds);
    if (is_world_point_visible((u8 *)self + 112, &screenBounds) == 0)
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (is_sprite_palette_ready(self, spriteManager) == 0)
        return;
    palette_ref_init(&atlasInfo, spriteManager);
    spriteBank = atlasInfo.atlas;
    spriteData = M2C_FIELD(spriteBank, void **, 56);
    palette_ref_drop(&atlasInfo, spriteBank);
    gfx_set_sprite_upload_params(&g_sprite_upload_buffer, (u8 *)spriteManager + 16, spriteData);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(31);
    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenBounds.v[2];
    screenY = screenBounds.v[3];
    *(volatile u32 *)67110000 = screenX << 12;
    *(volatile u32 *)67110000 = screenY << 12;
    *(volatile u32 *)67110000 = 0;
    effect = M2C_FIELD(self, void **, 76);
    while (effect != NULL) {
        spriteList = M2C_FIELD(effect, void **, 12);
        if (spriteList != NULL) {
            textureList = *(void **)spriteList;
            if (textureList != NULL) {
                if (M2C_FIELD(effect, u8 *, 136) != 0) {
                    sprite_configure_render((u8 *)effect + 16, (s32)textureList, 0);
                    spriteData = *(void **)textureList;
                    texWidth = M2C_FIELD(spriteData, u16 *, 4);
                    init_byte_board_pos(oamRect1, (u8)texWidth, M2C_FIELD(effect, u8 *, 164));
                    sprite_set_size_from_byte_pos((u8 *)effect + 16, oamRect1);
                    coordX = M2C_FIELD(spriteData, s16 *, 0);
                    M2C_FIELD(effect, s32 *, 44) = coordX << 12;
                    coordY = M2C_FIELD(spriteData, s16 *, 2);
                    M2C_FIELD(effect, s32 *, 48) = coordY << 12;
                    M2C_FIELD(effect, s32 *, 52) = (M2C_FIELD(spriteData, s16 *, 0) + 24) << 12;
                    M2C_FIELD(effect, s32 *, 56) = (M2C_FIELD(spriteData, s16 *, 2) + M2C_FIELD(effect, u8 *, 164)) << 12;
                    *(volatile u32 *)GX_FIFO_444 = 0;
                    sprite_submit_state_single((u8 *)effect + 16);
                    *(volatile u32 *)GX_FIFO_448 = 1;
                }
                if (M2C_FIELD(effect, u8 *, 137) != 0) {
                    spriteList = M2C_FIELD(effect, void **, 12);
                    textureList = M2C_FIELD(spriteList, void **, M2C_FIELD(effect, s32 *, 140) * 4);
                    sprite_configure_render((u8 *)effect + 76, (s32)textureList, 0);
                    spriteData = *(void **)textureList;
                    texWidth = M2C_FIELD(spriteData, u16 *, 4);
                    texHeight = M2C_FIELD(spriteData, u16 *, 6);
                    init_byte_board_pos(oamRect2, (u8)texWidth, (u8)texHeight);
                    sprite_set_size_from_byte_pos((u8 *)effect + 76, oamRect2);
                    M2C_FIELD(effect, s32 *, 104) = (s32)M2C_FIELD(spriteData, s16 *, 0) << 12;
                    M2C_FIELD(effect, s32 *, 108) = (s32)M2C_FIELD(spriteData, s16 *, 2) << 12;
                    M2C_FIELD(effect, s32 *, 112) = ((s32)M2C_FIELD(spriteData, s16 *, 0) + texWidth) << 12;
                    M2C_FIELD(effect, s32 *, 116) = ((s32)M2C_FIELD(spriteData, s16 *, 2) + texHeight) << 12;
                    *(volatile u32 *)GX_FIFO_444 = 0;
                    sprite_submit_state_single((u8 *)effect + 76);
                    *(volatile u32 *)GX_FIFO_448 = 1;
                }
            }
        }
        effect = M2C_FIELD(effect, void **, 4);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Initialize the shared base of a 124-byte crab-swarm effect block: install the
 * d-list/effect vtables, store the owning kind at +12, and set up the fixed-point
 * vectors at +16/+40, the board cursor at +56, an empty child list at +72 and
 * the colour/emitter vectors at +104/+112. Called by the effect spawner after it
 * allocates the block.
 * NOTE (same execution): bridge_construction_effect_init_base, monkey_swarm_effect_init_base
 * (monkey swarm), forrest_spawn_effect_init_base (forrest spawn), fire_ball_effect_init_base (flash) and
 * build_construction_effect_init_base (build construction b5) build the same skeleton with their own
 * vtables and offsets. */
s32 crab_swarm_effect_init_base(s32 effect, s32 owner) {
    void d_list_init(void *);
    void fx_vec_init(void *);
    void point2d_init(void *);
    void vector2u8_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK crab_swarm_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, CRAB_SWARM_BASE_KIND_OFF) = owner;
    fx_vec_init((void *)(effect + CRAB_SWARM_BASE_POS_OFF));
    fx_vec_init((void *)(effect + CRAB_SWARM_BASE_ALT_POS_OFF));
    point2d_init((void *)(effect + CRAB_SWARM_BASE_BOARD_POS_OFF));
    M2C_FIELD(effect, M2C_UNK **, 0) = &crab_swarm_effect_vtable;
    M2C_FIELD(effect, s32 *, CRAB_SWARM_BASE_DLIST_OBJ_OFF) = 0;
    d_list_init((void *)(effect + CRAB_SWARM_BASE_CHILD_LIST_OFF));
    vector2u8_init((void *)(effect + CRAB_SWARM_BASE_COLOR_VEC_OFF));
    fx_vec_init((void *)(effect + CRAB_SWARM_BASE_EMIT_VEC_OFF));
    return effect;
}

/* Allocate a 124-byte crab-swarm effect block from the tagged arena and construct it
 * with the caller's owner ref; silently returns when the arena cannot allocate.
 * NOTE (same execution): func_0201dee0 (monkey swarm),
 * sim_produce_unit_entity_command_create_from_ref and
 * sim_garrison_entity_command_create_from_ref use the same allocate/bail/init skeleton. */
void crab_swarm_effect_create_from_ref(M2C_UNK owner) {
    M2C_UNK crab_swarm_effect_init_base(s32 effect, s32 owner);
    extern M2C_UNK g_crab_swarm_effect_alloc_tag;
    s32 effect;

    effect = effect_alloc(CRAB_SWARM_EFFECT_ALLOC_SIZE, &g_crab_swarm_effect_alloc_tag, CRAB_SWARM_EFFECT_CREATE_ID);
    if (effect == 0) {
        return;
    }
    crab_swarm_effect_init_base(effect, owner);
}

/* Vtable slot 00 of crab_swarm_animation_vtable: the default (no-op) virtual
 * method of a spawned crab-swarm child; nothing to tear down or update here, but
 * the slot must exist to keep the class's vtable layout intact.
 * SAME EXECUTION as every other empty vtable stub (draw_box_effect_noop_slot_03,
 * sim_combat_hold_position_entity_command_slot_05): just `bx lr`. */
void crab_swarm_animation_slot_00(void) {
}

/* Vtable slot 09: raise EFFECT_FLAG_STATE in the crab-swarm effect's draw-flag
 * byte at +64. SAME EXECUTION as the other effect slot_09 handlers (cluster bomb,
 * arrow volley, victory, etc.), which set this same bit on their own objects;
 * slot_08 sets EFFECT_FLAG_ACTIVE instead. */
void crab_swarm_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 for the crab-swarm effect (likely SetVisibleFlag): raise
 * EFFECT_FLAG_ACTIVE in the effect's shared draw-flag byte at +64 so the effect
 * is drawn.
 * NOTE (same execution): artillery_effect_slot_08 (main_02010378.c),
 * arrow_volley_effect_slot_08, bridge_construction_effect_slot_08 and the other
 * *_effect_slot_08 setters raise this same bit with the identical load/orr/store
 * sequence; crab_swarm_effect_slot_09 raises EFFECT_FLAG_STATE instead. */
void crab_swarm_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, CRAB_SWARM_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, CRAB_SWARM_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Constructs an effect object: chains it into the effect list, installs the
 * effect_object_vtable, zeroes the two coordinate pairs, board cursor and draw
 * flags, takes a fresh id from g_effect_slot_id_next, copies the spawn source's
 * fixed-point pair, the two parameter bytes (+76/+77) and the caller's value,
 * then runs the entity's v2 init hook.
 * NOTE (same execution): jiggle_effect_init, tracking_effect_init, teleport_effect_init,
 * hot_wire_effect_init, flash_effect_init, artillery_effect_init and
 * space_laser_effect_init build the same layout with other vtables and
 * parameter offsets; only the trailing fields and vtable differ.
 */
s32 effect_object_init(s32 effect, M2C_UNK spawnData, M2C_UNK byteParams, s32 *valuePtr) {
    M2C_UNK make_board_pos(void *, M2C_UNK, M2C_UNK);
    void fx_copy(void *, void *);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, effect_object_vtable;
    extern s32 g_effect_slot_id_next;
    s32 value, pos1Y, pos1X, pos0Y, pos0X, val1, val0, slotId;
    u8 *bytes, *dst;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((u8 *)effect + FX_OBJ_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, FX_OBJ_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)effect + FX_OBJ_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, s16 *, 52) = 0;
    make_board_pos((u8 *)effect + FX_OBJ_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    slotId = g_effect_slot_id_next;
    g_effect_slot_id_next = slotId + 1;
    M2C_FIELD(effect, s32 *, FX_OBJ_SLOT_ID) = slotId;
    M2C_FIELD(effect, M2C_UNK **, 0) = &effect_object_vtable;
    val0 = M2C_FIELD(spawnData, s32 *, 4);
    ((M2C_UNK (*)(void *, void *))fx_copy)((u8 *)effect + FX_OBJ_VAL0, &val0);
    val1 = M2C_FIELD(spawnData, s32 *, 8);
    ((M2C_UNK (*)(void *, void *))fx_copy)((u8 *)effect + FX_OBJ_VAL1, &val1);
    bytes = (u8 *)byteParams;
    dst = (u8 *)effect + FX_OBJ_VAL2;
    dst[48] = bytes[0];
    dst[49] = bytes[1];
    value = *valuePtr;
    ((M2C_UNK (*)(void *, void *))fx_copy)(dst, &value);
    M2C_FIELD(effect, s32 *, FX_OBJ_FX_HANDLE) = 0;
    M2C_FIELD(effect, s32 *, FX_OBJ_SPRITE) = 0;
    entity_init((void *)effect);
    return effect;
}

/* Likely name: EffectObjectDtor
 * Non-deleting destructor: installs the effect_object_vtable vtable and frees the sprite object at +72 when present.
 */
void *draw_box_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    extern M2C_UNK effect_object_vtable;

    /* Non-deleting destructor (vtable slot 00): restore the effect_object class vtable
     * at +0 and free the child sprite held at +72 when present (the non-null test leaves
     * its handle in r0 for the argument-less effect_free call), then return the block.
     * NOTE (same execution): spell_icons_effect_slot_00, spell_icons_effect_base_destroy
     * and build_construction_effect_slot_00 run this identical instruction stream with
     * other vtables and child-object offsets; slot_01 adds a final effect_free(effect). */
    M2C_FIELD(effect, M2C_UNK **, DRAW_BOX_EFFECT_VTABLE) = &effect_object_vtable;
    if (M2C_FIELD(effect, s32 *, DRAW_BOX_EFFECT_SPRITE) != 0) {
        effect_free();
    }
    return effect;
}

/* Deleting destructor for the draw-box effect object: reinstalls the shared
 * effect_object_vtable, frees the child sprite held at +72 when present (the
 * no-argument call leaves that handle in r0), then frees the object itself and
 * returns it. NOTE (same execution): arrow_high_light_effect_slot_01,
 * spell_icons_effect_slot_01 and build_construction_effect_slot_01 run the
 * identical instruction stream with a different vtable and sprite offset. */
void *draw_box_effect_slot_01(void *self) {
    M2C_UNK effect_free();
    extern M2C_UNK effect_object_vtable;

    M2C_FIELD(self, M2C_UNK **, 0) = &effect_object_vtable;
    if (M2C_FIELD(self, s32 *, DRAW_BOX_EFFECT_SPRITE) != 0) {
        effect_free();
    }
    effect_free(self);
    return self;
}

/* Spawn callback for the draw-box effect (kind 58): allocate a fresh 84-byte effect
 * object and construct it from the spawn data, the two-byte parameter pair and the
 * caller's value.  NOTE (same execution): this is the allocate-then-init skeleton
 * shared by cluster_bomb_effect_spawn and the other effect-kind spawn handlers
 * (teleport, etc.); none is byte-identical to this one — they use their own pools,
 * line tags and init functions. */
void draw_box_effect_spawn(M2C_UNK spawnData, M2C_UNK byteParams, s32 *valuePtr) {
    M2C_UNK effect_object_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK draw_box_effect_pool;
    s32 value;
    s32 effect;

    effect = effect_alloc(DRAW_BOX_EFFECT_ALLOC_SIZE, &draw_box_effect_pool, DRAW_BOX_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    value = *valuePtr;
    effect_object_init(effect, spawnData, byteParams, &value);
}

/* Refresh the draw-box effect's animation cell at +68: free the old cell, allocate
   a fresh 4-byte cell from draw_box_effect_pool, fill it with widget animation 1252,
   then attach it to the child sprite at +72 and reconfigure that sprite through
   sprite_configure_render.  NOTE (same execution): the other effect slot_02 refresh
   handlers rebuild the +68 animation cell and reconfigure their child sprite via
   this same get_widget_anim / sprite_configure_render skeleton with different ids
   and field offsets; none is byte-identical to this one. */
void draw_box_effect_refresh_sprite_frame(void *self) {
    M2C_UNK effect_alloc();
    M2C_UNK effect_free();
    s32 get_widget_anim(s32, s32);
    void sprite_configure_render(void *, s32, s32);
    extern M2C_UNK draw_box_effect_pool;
    void *sprite;
    s32 *anim_cell;

    if (M2C_FIELD(self, void **, DRAW_BOX_EFFECT_FRAME_HANDLE) != NULL) {
        effect_free(M2C_FIELD(self, void **, DRAW_BOX_EFFECT_FRAME_HANDLE));
    }
    M2C_FIELD(self, void **, DRAW_BOX_EFFECT_FRAME_HANDLE) = (void *)effect_alloc(DRAW_BOX_EFFECT_FRAME_SIZE, &draw_box_effect_pool, DRAW_BOX_EFFECT_FRAME_ID);
    *M2C_FIELD(self, s32 **, DRAW_BOX_EFFECT_FRAME_HANDLE) = get_widget_anim(DRAW_BOX_EFFECT_FRAME_WIDGET, 0);
    sprite = M2C_FIELD(self, void **, DRAW_BOX_EFFECT_SPRITE);
    if (sprite == NULL) {
        return;
    }
    anim_cell = M2C_FIELD(self, s32 **, DRAW_BOX_EFFECT_FRAME_HANDLE);
    M2C_FIELD(sprite, s32 **, DRAW_BOX_SPRITE_ANIM_HANDLE) = anim_cell;
    sprite_configure_render(sprite, *anim_cell, 0);
}

/* Convert a ByteBoardPos cell (u8 x/y at +4/+5) into a Q12 pixel vector: x is scaled
 * by the 24-pixel field tile width and y by 16 pixels, then stored as the +4/+8
 * components of outFx through vector2f_init_xy.
 * NOTE (same execution): board_pos_copy uses the same shared ByteBoardPos layout for
 * the input cell; no other routine performs this exact cell-to-Q12 conversion. */
void board_pos_to_fx(M2C_UNK outFx, void *boardPos) {
    M2C_UNK vector2f_init_xy(M2C_UNK, s32 *, s32 *);
    s32 fxX;
    s32 fxY;

    fxX = (M2C_FIELD(boardPos, u8 *, BOARD_POS_X) * FIELD_TILE_W) << FX_Q12_SHIFT;
    fxY = M2C_FIELD(boardPos, u8 *, BOARD_POS_Y) << 16;
    vector2f_init_xy(outFx, &fxX, &fxY);
}

/* Draw-box vtable slot 04: track the queried unit's board position and activate the child sprite. */
s32 draw_box_effect_update_from_unit(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    void *get_unit_board_pos(void *, s32);
    void fx_copy(void *, void *);

    s32 fxY;
    s32 fxX;
    s32 boardFx[3];
    void *queriedUnit;
    void *boardPos;
    u8 flags;
    void *sprite;
    s32 refDiffers;
    s32 fxTemp;
    EffectDrawFlags *drawFlags;

    /* Refresh a draw-box effect's fixed-point x/y from the board position of the
     * unit in its +76 query slot (when it exists, differs from the current ref
     * and has no distinct parent); on a miss set the done flag, then always
     * activate the child sprite and return the done flag.
     * NOTE (same execution): thunder_hammer_effect_update_from_unit,
     * lightning_bolt_effect_update_from_unit, fire_ball_effect_update_from_unit,
     * crab_swarm_effect_update_from_unit, monkey_swarm_effect_update_from_unit,
     * space_laser_effect_update_from_unit, construction_effect_load_source,
     * jiggle_effect_update_from_unit and flash_effect_update_from_unit share the same_unit_ref /
     * get_entity_at_query_pos / has_distinct_parent_ref / position-copy skeleton;
     * this one is the board-position variant with the child-sprite tail. */
    refDiffers = same_unit_ref((u8 *)effect + DRAW_BOX_EFFECT_QUERY_POS, get_current_ref()) == 0;
    if (refDiffers) {
        queriedUnit = get_entity_at_query_pos((u8 *)effect + DRAW_BOX_EFFECT_QUERY_POS);
        if (queriedUnit != NULL) {
            if (has_distinct_parent_ref() == 0) {
                boardPos = get_unit_board_pos(queriedUnit, 0);
                board_pos_to_fx((M2C_UNK)boardFx, boardPos);
                fxTemp = boardFx[1];
                fxX = fxTemp;
                fx_copy((u8 *)effect + FX_OBJ_VAL0, &fxX);
                fxTemp = boardFx[2];
                fxY = fxTemp;
                fx_copy((u8 *)effect + FX_OBJ_VAL1, &fxY);
            }
        } else {
            flags = *(u8 *)((u8 *)effect + FX_OBJ_FLAGS);
            flags = (flags & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE;
            *(u8 *)((u8 *)effect + FX_OBJ_FLAGS) = flags;
        }
    }
    sprite = *(void **)((u8 *)effect + FX_OBJ_SPRITE);
    if (sprite != NULL) {
        *(u8 *)((u8 *)sprite + FX_OBJ_FLAGS) = EFFECT_FLAG_DONE;
    }
    drawFlags = (void *)((u8 *)effect + FX_OBJ_FLAGS);
    return drawFlags->done;
}

/* Draw this effect's child sprite at its projected world point: upload the sprite
 * manager's graphics, program the 2D engine's translation FIFO and submit the sprite
 * when its active flag is set.  The upload/FIFO sequence is the same execution as
 * the other *_effect_slot_05 drawers (e.g. arrow_high_light_effect_slot_05), but
 * this simple drawer has no per-child sprite configuration. */
void draw_box_effect_slot_05(void *self) {
    void point2d_init(void *);
    s32 is_world_point_visible(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *, void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(s32);
    void sprite_submit_state_single(void *);
    extern M2C_UNK *g_game_state_root;
    extern M2C_UNK g_sprite_upload_buffer;

    struct {
        s16 v[4];
    } screenPoint;
    struct {
        u8 pad[8];
        void *atlas;
    } atlasInfo;
    void *spriteManager;
    void *spriteBank;
    void *spriteData;
    void *sprite;
    s32 screenX;
    s32 screenY;

    point2d_init(&screenPoint);
    if (!is_world_point_visible((u8 *)self + 16, &screenPoint)) {
        return;
    }

    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    palette_ref_init(&atlasInfo, spriteManager);
    spriteBank = atlasInfo.atlas;
    spriteData = M2C_FIELD(spriteBank, void **, 56);
    palette_ref_drop(&atlasInfo, spriteBank);
    gfx_set_sprite_upload_params(&g_sprite_upload_buffer, (u8 *)spriteManager + 16, spriteData);

    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);

    *(volatile u32 *)GX_FIFO_454 = 0;
    screenX = screenPoint.v[2];
    screenY = screenPoint.v[3];
    *(volatile u32 *)GX_FIFO_470 = screenX << 12;
    *(volatile u32 *)GX_FIFO_470 = screenY << 12;
    *(volatile u32 *)GX_FIFO_470 = 0;

    sprite = M2C_FIELD(self, void **, 72);
    if (sprite != NULL && M2C_FIELD(sprite, u8 *, 64) != 0) {
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single(sprite);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Construct the simpler 84-byte effect object: chain it as a d_list item, install
 * base_effect_vtable, store the owner as its kind id, initialise the two fixed-point
 * position pairs and the board cursor, then install effect_object_vtable.
 * NOTE (same execution): tracking_effect_init_base, func_02021564 and func_0201c690 build this
 * identical skeleton with tracking/teleport/jiggle vtables; the full effect_object_init
 * extends the same base layout with the sprite list and copied values. */
s32 effect_object_init_simple(s32 effect, s32 owner) {
    void fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK effect_object_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, FX_OBJ_KIND) = owner;
    fx_vec_init((void *)(effect + FX_OBJ_POS0));
    fx_vec_init((void *)(effect + FX_OBJ_POS1));
    point2d_init((void *)(effect + FX_OBJ_BOARD_POS));
    M2C_FIELD(effect, M2C_UNK **, 0) = &effect_object_vtable;
    return effect;
}

/* Allocate a draw-box effect block from the kind-58 pool and construct the simple
 * effect skeleton with the caller's owner; do nothing if the arena cannot allocate.
 * NOTE (same execution): crab_swarm_effect_create_from_ref, lightning_bolt_base_create and
 * coconut_storm_effect_create_from_ref run the same effect_alloc / null-guard / init_base
 * instruction stream with other block sizes, pools, call-site ids and constructors. */
void draw_box_effect_create_from_ref(M2C_UNK owner) {
    M2C_UNK effect_object_init_simple(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK draw_box_effect_pool;
    s32 effect;

    effect = effect_alloc(DRAW_BOX_EFFECT_ALLOC_SIZE, &draw_box_effect_pool, DRAW_BOX_EFFECT_CREATE_ID);
    if (effect == 0) {
        return;
    }
    effect_object_init_simple(effect, owner);
}

/* Vtable slot 09 for the draw-box effect: force the done flag on by clearing and
 * re-setting EFFECT_FLAG_DONE in the FX_OBJ_FLAGS byte, marking this effect finished.
 * NOTE (same execution): thunder_hammer_effect_slot_09, roar_effect_slot_09,
 * jiggle_effect_slot_09 and the other *_effect_slot_09 bit-0 setters emit the same
 * ldrb/bic/orr/strb stream.
 */
void draw_box_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Likely name: SetFlag2
 * Sets bit 1 (value 2) of the flags byte at +64.
 */
void draw_box_effect_slot_08(void *effect) {
    /* Vtable slot 08: raise EFFECT_FLAG_ACTIVE in the draw-box effect's draw-flag
     * byte at +64 (FX_OBJ_FLAGS), marking it active for rendering. SAME EXECUTION
     * as the other effect slot_08 handlers (crab_swarm, cluster_bomb, arrow volley,
     * victory, etc.), which set this same bit on their own objects; slot_09 sets
     * EFFECT_FLAG_STATE instead. */
    M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FX_OBJ_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Virtual stub for vtable slot 03 of the draw-box effect: this hook is not used
 * by the effect, so it does nothing (the object's state lives in slot 04's
 * update-from-unit handler). SAME EXECUTION: flash_effect_slot_03,
 * earth_quake_effect_slot_03, hot_wire_effect_slot_03, jiggle_effect_slot_03,
 * teleport_effect_slot_03, tracking_effect_slot_03 and
 * clear_palette_flagu8_slot_03 are the same empty stub. */
void draw_box_effect_noop_slot_03(void) {
}
