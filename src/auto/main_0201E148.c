/* 19 functions from 0x0201E148 to 0x0201F140 (main), found by ds-decomp. */
#include "common.h"
void *effect_find_by_id(s32);
extern M2C_UNK roar_effect_pool;
extern M2C_UNK vtable_d_list_item;
extern M2C_UNK vtable_roar_animation;

/* Roar-effect destructor (vtable slot 01): restore the class vtable, free the
 * fx payload at ROAR_EFFECT_FX_HANDLE, drain the child sprite d_list via each
 * node's destroy method, release the linked visual effect through its
 * EFFECT_VTABLE_DESTROY slot, destroy the list head and free the effect itself.
 * The payload handle is left in r0 by the preceding check, so the matching C
 * calls effect_free() without an explicit argument.  Same execution as
 * roar_effect_slot_00 (which omits the final effect_free) and the closely
 * matching space_laser_effect_slot_01 destructor. */
void *roar_effect_slot_01(void *effect) {
    void *effect_find_by_id(s32);
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void *d_list_pop_front(void *);
    extern M2C_UNK roar_effect_vtable;
    void *child;
    void *linkedEffect;

    M2C_FIELD(effect, M2C_UNK **, ROAR_EFFECT_VTABLE) = &roar_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ROAR_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, ROAR_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_front((u8 *)effect + ROAR_EFFECT_CHILD_LIST);
            if (child != NULL) {
                (*(void (**)(void *))(*(s32 *)child + 4))(child);
            }
        } while (M2C_FIELD(effect, s32 *, ROAR_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    linkedEffect = effect_find_by_id(M2C_FIELD(effect, s32 *, ROAR_EFFECT_LINKED_ID));
    if (linkedEffect != NULL) {
        (*(void (**)(void *))(*(s32 *)linkedEffect + EFFECT_VTABLE_DESTROY))(linkedEffect);
    }
    d_list_destructor((u8 *)effect + ROAR_EFFECT_CHILD_LIST);
    effect_free(effect);
    return effect;
}

/* Effect kind 7's spawn handler: allocate the 96-byte roar effect from roar_effect_pool,
 * copy the caller's in/out param into a local and pass it, the fx position and the two
 * byte parameters to roar_effect_init. Returns early if the arena cannot allocate.
 * NOTE (same execution): coconut_storm_effect_spawn, generic_explosion_effect_spawn,
 * crab_swarm_effect_setup and arrow_volley_effect_setup use the same allocate /
 * copy-param / init skeleton with other block sizes, tags, ids and initializers. */
void roar_effect_spawn(M2C_UNK fxPos, M2C_UNK byteParams, s32 *inOutValue) {
    extern M2C_UNK roar_effect_pool;
    s32 paramCopy;
    s32 effect;

    effect = effect_alloc(ROAR_EFFECT_ALLOC_SIZE, &roar_effect_pool, ROAR_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    paramCopy = *inOutValue;
    roar_effect_init(effect, fxPos, byteParams, &paramCopy);
}

/* Load the roar effect's seven widget animations and refresh each child sprite from
 * its current animation frame: cell size, fixed-point origin and end-point corners are
 * copied into the child, with cell sizes above FB_CELL_WRAP reduced by one.
 * NOTE (same execution): fire_ball_effect_slot_02, lightning_bolt_effect_slot_02 and
 * monkey_swarm_effect_slot_02 walk the same FB_CHILD_* list and write the same fields;
 * only the animation count/base id, the child's frame-index offset and the extra
 * board-position/cell-clamp steps differ. */
void roar_effect_slot_02(void *effect) {
    void *get_widget_anim(s32, s32);
    void sprite_configure_render(void *, void *, s32);
    s32 animIndex;
    void *child;
    void *anim;
    u16 cellY;
    u16 cellX;
    void *frame;

    for (animIndex = 0; animIndex < ROAR_EFFECT_ANIM_COUNT; animIndex++) {
        M2C_FIELD(effect, void ***, FB_EFFECT_ANIM_TABLE)[animIndex] = get_widget_anim(ROAR_EFFECT_ANIM_BASE + animIndex, 0);
    }
    child = M2C_FIELD(effect, void **, FB_EFFECT_CHILD_LIST);
    if (child == NULL) {
        return;
    }
    do {
        void *anims = M2C_FIELD(effect, void **, FB_EFFECT_ANIM_TABLE);
        M2C_FIELD(child, void **, FB_CHILD_ANIM_TABLE) = anims;
        if (anims != NULL) {
            anim = M2C_FIELD(child, s32 *, ROAR_CHILD_FRAME_INDEX) >= 0 ? ((void **)M2C_FIELD(child, void **, FB_CHILD_ANIM_TABLE))[M2C_FIELD(child, s32 *, ROAR_CHILD_FRAME_INDEX)]
                                                                        : ((void **)M2C_FIELD(child, void **, FB_CHILD_ANIM_TABLE))[0];
            sprite_configure_render((u8 *)child + FB_CHILD_SPRITE, anim, 0);
            frame = *(void **)anim;
            cellX = *(u16 *)((u8 *)frame + FB_FRAME_CELL_X);
            cellY = *(u16 *)((u8 *)frame + FB_FRAME_CELL_Y);
            if (cellX > FB_CELL_WRAP) {
                cellX -= 1;
            }
            if (cellY > FB_CELL_WRAP) {
                cellY -= 1;
            }
            M2C_FIELD(child, s32 *, FB_CHILD_POS_X) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_X)) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_Y) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_Y)) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_X_END) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_X) + cellX) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s32 *, FB_CHILD_POS_Y_END) = (s32)(*(s16 *)((u8 *)frame + FB_FRAME_ORIGIN_Y) + cellY) << FB_FIXED_SHIFT;
            M2C_FIELD(child, s16 *, FB_CHILD_RENDER_KIND) = *(u8 *)((u8 *)anim + FB_ANIM_RENDER_KIND);
        }
        child = M2C_FIELD(child, void **, FB_CHILD_NEXT);
    } while (child != NULL);
}

void roar_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    /* Vtable slot 03: clear the roar effect's widget-anim handle table at FB_EFFECT_ANIM_TABLE
     * and detach every child sprite in the +76 d-list by clearing its FB_CHILD_ANIM_TABLE
     * back-pointer. SAME EXECUTION: fire_ball_effect_slot_03, monkey_swarm_effect_slot_03
     * and lightning_bolt_effect_slot_03 clear the same fields with different anim counts. */
    for (i = 0; i < ROAR_EFFECT_ANIM_COUNT; i++) {
        ((s32 **)effect)[FB_EFFECT_ANIM_TABLE / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + FB_EFFECT_CHILD_LIST);
    while (child != NULL) {
        *(s32 *)((u8 *)child + FB_CHILD_ANIM_TABLE) = 0;
        child = *(void **)((u8 *)child + FB_CHILD_NEXT);
    }
}

/* Populates a roar effect: five rings of four evenly spaced sprites, then six
 * rings at four fixed angles, and finally starts the linked effect if any.
 * Both loops run the same placement sequence with different radii/angles; the
 * fx_cos/fx_sin pair likewise shares one fixed-point table-lookup execution. */
void roar_effect_spawn_sprites(void *effect) {
    void fx_vec_init(void *);
    s32 effect_alloc(s32, void *, s32);
    void mem_fill_words(s32, void *, s32);
    void fx_cos(void *, void *);
    void fx_sin(void *, void *);
    void fx_mul12(void *, void *, void *);
    void fx_copy(void *, s32 *);
    void sprite_set_pos(void *, void *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_alpha(void *, s32);
    void fx_angle_add_deg(void *, void *, f32);
    void d_list_push_back(void *, void *);
    s32 effect_create(s32, void *);
    void *effect_find_by_id(s32);

    Vec3 ringPos;
    s32 rayAngles[4];
    Vec3 rayPos;
    s32 radius;
    s32 angleFixed;
    s32 cosArg;
    s32 cosFixed;
    s32 yScaled;
    s32 sinArg;
    s32 sinFixed;
    s32 zScaled;
    u8 rgb[8];
    s32 angleOut;
    s32 radiusOut;
    s32 rayAngle;
    s32 cosArg2;
    s32 cosFixed2;
    s32 yScaled2;
    s32 sinArg2;
    s32 sinFixed2;
    s32 zScaled2;
    u8 rgb2[8];
    s32 radiusOut2;
    s32 ring;
    s32 wave;
    s32 quadrant;
    s32 spriteIndex;
    s32 ringDelay;
    void *sprite;
    void *parentAnim;
    void *linkedEffect;

    radius = 102400;
    ringDelay = ~7;
    spriteIndex = 0;
    for (ring = 0; ring < 5; ring++, spriteIndex++) {
        angleFixed = 0;
        for (quadrant = 0; quadrant < 4; quadrant++) {
            fx_vec_init(&ringPos);
            sprite = (void *)effect_alloc(92, &roar_effect_pool, 284);
            if (sprite != NULL) {
                parentAnim = *(void **)((u8 *)effect + 68);
                *(void **)sprite = &vtable_d_list_item;
                *(s32 *)((u8 *)sprite + 4) = 0;
                *(s32 *)((u8 *)sprite + 8) = 0;
                *(void **)sprite = &vtable_roar_animation;
                mem_fill_words(0, (u8 *)sprite + 16, 60);
                *(void **)((u8 *)sprite + 12) = parentAnim;
                *(s32 *)((u8 *)sprite + 76) = ringDelay;
                *(s32 *)((u8 *)sprite + 84) = 0;
                *(u8 *)((u8 *)sprite + 88) = 0;
                *(u8 *)((u8 *)sprite + 89) = 1;
                *(s32 *)((u8 *)sprite + 80) = spriteIndex;
            }
            cosArg = angleFixed;
            fx_cos(&cosFixed, &cosArg);
            fx_mul12(&yScaled, &cosFixed, &radius);
            fx_copy((s32 *)&ringPos.y, &yScaled);
            sinArg = angleFixed;
            fx_sin(&sinFixed, &sinArg);
            fx_mul12(&zScaled, &sinFixed, &radius);
            fx_copy((s32 *)&ringPos.z, &zScaled);
            sprite_set_pos((u8 *)sprite + 16, &ringPos);
            sprite_set_shade((u8 *)sprite + 16, 31);
            color3_init(rgb, 31, 31, 31);
            sprite_set_rgb555((u8 *)sprite + 16, rgb);
            sprite_set_alpha((u8 *)sprite + 16, 240);
            fx_angle_add_deg(&angleOut, &angleFixed, 90.0f);
            d_list_push_back((u8 *)effect + 72, sprite);
        }
        fx_angle_add_deg(&radiusOut, &radius, 15.0f);
        ringDelay--;
    }

    {
        void *raySprite, *parentAnim2;
        s32 waveDelay, spriteIndex2, ray;
        rayAngles[0] = 108544;
        rayAngles[1] = 108544 + 520192;
        rayAngles[2] = 108544 + 737280;
        rayAngles[3] = 1474560 - 108544;
        radius = 102400;
        waveDelay = ~11;
        spriteIndex2 = 0;
        for (wave = 0; wave < 6; wave++, spriteIndex2++) {
            for (ray = 0; ray < 4; ray++) {
                fx_vec_init(&rayPos);
                raySprite = (void *)effect_alloc(92, &roar_effect_pool, 318);
                if (raySprite != NULL) {
                    parentAnim2 = *(void **)((u8 *)effect + 68);
                    *(void **)raySprite = &vtable_d_list_item;
                    *(s32 *)((u8 *)raySprite + 4) = 0;
                    *(s32 *)((u8 *)raySprite + 8) = 0;
                    *(void **)raySprite = &vtable_roar_animation;
                    mem_fill_words(0, (u8 *)raySprite + 16, 60);
                    *(void **)((u8 *)raySprite + 12) = parentAnim2;
                    *(s32 *)((u8 *)raySprite + 76) = waveDelay;
                    *(s32 *)((u8 *)raySprite + 84) = 0;
                    *(u8 *)((u8 *)raySprite + 88) = 0;
                    *(u8 *)((u8 *)raySprite + 89) = 1;
                    *(s32 *)((u8 *)raySprite + 80) = spriteIndex2;
                }
                rayAngle = rayAngles[ray];
                fx_copy(&angleFixed, &rayAngle);
                cosArg2 = angleFixed;
                fx_cos(&cosFixed2, &cosArg2);
                fx_mul12(&yScaled2, &cosFixed2, &radius);
                fx_copy((s32 *)&rayPos.y, &yScaled2);
                sinArg2 = angleFixed;
                fx_sin(&sinFixed2, &sinArg2);
                fx_mul12(&zScaled2, &sinFixed2, &radius);
                fx_copy((s32 *)&rayPos.z, &zScaled2);
                sprite_set_pos((u8 *)raySprite + 16, &rayPos);
                sprite_set_shade((u8 *)raySprite + 16, 31);
                color3_init(rgb2, 31, 31, 31);
                sprite_set_rgb555((u8 *)raySprite + 16, rgb2);
                sprite_set_alpha((u8 *)raySprite + 16, 240);
                d_list_push_back((u8 *)effect + 72, raySprite);
            }
            fx_angle_add_deg(&radiusOut2, &radius, 15.0f);
            waveDelay--;
        }
    }
    if (*(s32 *)((u8 *)effect + 92) != -1) {
        return;
    }
    *(s32 *)((u8 *)effect + 92) = effect_create(31, (u8 *)effect + 88);
    linkedEffect = effect_find_by_id(*(s32 *)((u8 *)effect + 92));
    if (linkedEffect == NULL) {
        return;
    }
    (*(void (**)(void *))(*(s32 *)linkedEffect + 32))(linkedEffect);
}

s32 roar_effect_slot_04(void *arg0) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void *get_unit_world_pos(void *, s32);
    void fx_copy(void *, s32 *);
    void fx_accumulate(void *, void *, s32 *);
    void *d_list_remove(void *, void *);
    void *effect_find_by_id(s32);
    s32 x, y, a, b, z;
    void *c, *res, *p, *node, *next;
    u8 buf[32];

    c = get_current_ref();
    x = same_unit_ref((u8 *)arg0 + 88, c) == 0;
    if (!x)
        goto do_effect_check;
    res = get_entity_at_query_pos((u8 *)arg0 + 88);
    if (!res)
        goto do_effect_check;
    x = has_distinct_parent_ref();
    if (x)
        goto do_effect_check;
    copy_byte_board_pos(buf + 24, catalog_get_part_offset(*(s32 *)((u8 *)res + 224)));
    x = buf[28] * 24 << 16;
    y = buf[29] << 20;
    p = get_unit_world_pos(res, 0);
    *(s32 *)(buf + 0) = *(s32 *)((u8 *)p + 4);
    fx_copy((u8 *)arg0 + 20, (s32 *)(buf + 0));
    *(s32 *)(buf + 4) = *(s32 *)((u8 *)p + 8);
    fx_copy((u8 *)arg0 + 24, (s32 *)(buf + 4));
    *(s32 *)(buf + 20) = (x >> 17) << 12;
    fx_accumulate(buf + 16, (u8 *)arg0 + 20, (s32 *)(buf + 20));
    *(s32 *)(buf + 12) = (y >> 17) << 12;
    fx_accumulate(buf + 8, (u8 *)arg0 + 24, (s32 *)(buf + 12));

do_effect_check:
    if (!((u8 *)arg0)[91]) {
        p = effect_find_by_id(*(s32 *)((u8 *)arg0 + 92));
        if (p && *(u8 *)((u8 *)p + 266) == 0)
            return ((u32)(((u8 *)arg0)[64] << 31)) >> 31;
        ((u8 *)arg0)[91] = 1;
    }

    node = *(void **)((u8 *)arg0 + 76);
    if (node) {
        x = 0;
        y = 1;
        a = 0;
        b = 1;
        do {
            next = *(void **)((u8 *)node + 4);
            if (*(s32 *)((u8 *)node + 80) >= *(s32 *)((u8 *)arg0 + 32)) {
                if (*(u8 *)((u8 *)node + 88))
                    ++*(s32 *)((u8 *)arg0 + 32);
                if (*(u8 *)((u8 *)node + 89) == 0) {
                    z = *(s32 *)((u8 *)node + 76);
                    *(s32 *)((u8 *)node + 84) = z;
                } else {
                    z = *(s32 *)((u8 *)node + 76);
                    *(s32 *)((u8 *)node + 76) = z + 1;
                    *(s32 *)((u8 *)node + 84) = z;
                }
                z = *(s32 *)((u8 *)node + 84);
                if (z >= 7) {
                    *(u8 *)((u8 *)node + 88) = (u8)a;
                    x = b;
                } else {
                    if (z >= 0)
                        *(u8 *)((u8 *)node + 88) = (u8)y;
                    x = a;
                }
                if (x) {
                    d_list_remove((u8 *)arg0 + 72, node);
                    if (node)
                        (*(void (**)(void *))(*(s32 *)node + 4))(node);
                }
            }
            node = next;
        } while (node);
    }

    if (((u8 *)arg0)[90])
        goto poll;
    if (*(s32 *)((u8 *)arg0 + 84))
        goto final_exit;
    p = effect_find_by_id(*(s32 *)((u8 *)arg0 + 92));
    if (!p)
        goto setflag;
    (*(void (**)(void *))(*(s32 *)p + 36))(p);
    *(s32 *)((u8 *)arg0 + 92) = -1;
    ((u8 *)arg0)[90] = 1;
    goto poll;

setflag:
    ((u8 *)arg0)[64] = (((u8 *)arg0)[64] & ~1) | 1;
    goto final_exit;

poll:
    if (!effect_find_by_id(*(s32 *)((u8 *)arg0 + 92)))
        ((u8 *)arg0)[64] = (((u8 *)arg0)[64] & ~1) | 1;

final_exit:
    return ((u32)(((u8 *)arg0)[64] << 31)) >> 31;
}

extern void *g_game_state_root;
extern u8 g_sprite_upload_buffer[152];
