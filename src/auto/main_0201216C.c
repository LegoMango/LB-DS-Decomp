/* 17 functions from 0x0201216C to 0x02013138 (main), found by ds-decomp. */
#include "common.h"


/* Spawns the cluster-bomb's visual sprite: when the effect's +76 query slot
 * names a different unit, copies that unit's world position into the effect's
 * fixed-point pair at +20/+24; then allocates an 80-byte sprite, attaches it at
 * +68 and sets its white colour, fixed position and alpha.
 *
 * NOTE (same execution): health_boost_trail_star_effect_update_pos, lightning_bolt_effect_update_from_unit and generic_explosion_effect_update_from_unit run the
 * same unit-query / fx-position body with their own field offsets. */
void cluster_bomb_effect_spawn_sprite(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(M2C_UNK *, s32);
    void *get_unit_world_pos(void *, s32);
    M2C_UNK fx_copy(s32, s32 *);
    M2C_UNK fx_accumulate(M2C_UNK *, s32 *, s32 *);
    s32 effect_alloc(s32, M2C_UNK *, s32);
    void *cluster_bomb_effect_marker_sprite_init(void *, s32, s32 *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void sprite_set_pos(void *, void *);
    void sprite_set_alpha(void *, s32);
    extern M2C_UNK cluster_bomb_effect_pool;

    u8 spritePos[12];
    u8 boardPos[8];
    s32 accumulated;
    s32 fxAccum;
    s32 depth;
    u8 color[8];
    s32 spritePosX;
    s32 spritePosY;
    s32 worldY;
    s32 worldX;
    s32 isDifferentUnit;
    void *sprite;
    void *obj;
    void *worldPos;
    s16 scaledPart;

    isDifferentUnit = same_unit_ref((u8 *)effect + CLUSTER_BOMB_EFFECT_QUERY_POS, get_current_ref()) == 0;
    if (isDifferentUnit != 0) {
        obj = get_entity_at_query_pos((u8 *)effect + CLUSTER_BOMB_EFFECT_QUERY_POS);
        if ((obj != NULL) && (has_distinct_parent_ref() == 0)) {
            copy_byte_board_pos((M2C_UNK *)boardPos, catalog_get_part_offset(*(s32 *)((u8 *)obj + 224)));
            worldPos = get_unit_world_pos(obj, (scaledPart = boardPos[4] * 24, 0));
            worldX = *(s32 *)((u8 *)worldPos + 4);
            fx_copy((s32)((u8 *)effect + CLUSTER_BOMB_EFFECT_VAL0), &worldX);
            worldY = *(s32 *)((u8 *)worldPos + 8);
            fx_copy((s32)((u8 *)effect + CLUSTER_BOMB_EFFECT_VAL1), &worldY);
            accumulated = (scaledPart >> 1) << 12;
            fx_accumulate((M2C_UNK *)&fxAccum, (s32 *)((u8 *)effect + CLUSTER_BOMB_EFFECT_VAL0), &accumulated);
        }
    }
    obj = (void *)effect_alloc(80, &cluster_bomb_effect_pool, 219);
    if (obj != NULL) {
        depth = -262144;
        obj = cluster_bomb_effect_marker_sprite_init(obj, *(s32 *)((u8 *)effect + CLUSTER_BOMB_EFFECT_SPAWN_ARG), &depth);
    }
    *(void **)((u8 *)effect + CLUSTER_BOMB_EFFECT_FX_HANDLE) = obj;
    sprite = *(void **)((u8 *)effect + CLUSTER_BOMB_EFFECT_FX_HANDLE);
    sprite_set_shade((u8 *)sprite + 4, 31);
    color3_init(color, 31, 31, 31);
    sprite_set_rgb555((u8 *)sprite + 4, color);
    spritePosX = 0;
    spritePosY = -262144;
    vector2f_init_xy((M2C_UNK *)spritePos, &spritePosX, &spritePosY);
    sprite_set_pos((u8 *)sprite + 4, spritePos);
    sprite_set_alpha((u8 *)sprite + 4, 200);
}

/* Initializes the cluster-bomb effect's 80-byte marker sprite: zero the render
 * state, store the spawn kind, clear the fade flag, copy the initial Q12 Y
 * position and set the per-frame step and graphic id. Returns the sprite.
 * NOTE (no identical twin): the clear-render / kind / flag / fx_copy skeleton is
 * shared with arrow_high_light_child_sprite_init but with different field offsets
 * and trailing values, so those two do not have the same execution. */
void *cluster_bomb_effect_marker_sprite_init(void *sprite, s32 spriteKind, s32 *yPos) {
    M2C_UNK mem_fill_words(M2C_UNK, s32, M2C_UNK);
    s32 yValue;

    mem_fill_words(0, sprite + CLUSTER_BOMB_MARKER_RENDER_OFF, 60);
    M2C_FIELD(sprite, s32 *, CLUSTER_BOMB_MARKER_KIND_OFF) = spriteKind;
    M2C_FIELD(sprite, s8 *, CLUSTER_BOMB_MARKER_FLAG_OFF) = 0;
    yValue = *yPos;
    fx_copy(sprite + CLUSTER_BOMB_MARKER_Y_OFF, &yValue);
    M2C_FIELD(sprite, s32 *, CLUSTER_BOMB_MARKER_ID_OFF) = CLUSTER_BOMB_MARKER_ID;
    M2C_FIELD(sprite, s32 *, CLUSTER_BOMB_MARKER_STEP_OFF) = CLUSTER_BOMB_MARKER_STEP_INIT;
    return sprite;
}
