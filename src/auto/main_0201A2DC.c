/* 19 functions from 0x0201A2DC to 0x0201B294 (main), found by ds-decomp. */
#include "common.h"

extern void *g_game_state_root;
extern u8 g_sprite_upload_buffer[];
extern void **g_field_view;
extern M2C_UNK g_health_boost_trail_star_effect_alloc_tag;

void *health_boost_trail_star_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_back(void *);
    extern M2C_UNK health_boost_trail_star_effect_vtable;
    void **child;
    void (**destroy)(void *);

    /* Destructor slot 01: reinstalls the trail-star vtable, releases the sprite-handle
     * array at +68, virtually destroys and drains the child d-list at +72 (back-to-front
     * via d_list_pop_back), clears it, then frees the effect itself. Same execution as
     * health_boost_trail_star_effect_slot_00 plus that final free, and as the other
     * *_effect_slot_01 destructors documented in common.h. */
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
    effect_free(effect);
    return effect;
}

#pragma opt_propagation off
void health_boost_trail_star_effect_spawn(M2C_UNK fxPos, M2C_UNK spawnBytes, s32 *valuePtr) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_health_boost_trail_star_effect_alloc_tag;
    M2C_UNK *tag;
    s32 effect;
    s32 copiedValue;

    /* Kind-50 spawn: allocate the trail-star effect, return early on allocation
     * failure, then pass the fx position, spawn bytes and caller's in/out value
     * to the initializer. NOTE (same execution): fire_ball_effect_create,
     * spell_icons_heart_effect_spawn and monkey_swarm_effect_spawn run the same allocate/copy-value/init
     * skeleton with other block sizes, tags, ids and initializers. */
    tag = &g_health_boost_trail_star_effect_alloc_tag;
    effect = effect_alloc(HEALTH_BOOST_TRAIL_STAR_EFFECT_ALLOC_SIZE, tag,
                          HEALTH_BOOST_TRAIL_STAR_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    copiedValue = *valuePtr;
    health_boost_trail_star_effect_init(effect, fxPos, spawnBytes, &copiedValue);
}
#pragma opt_propagation reset
void health_boost_trail_star_effect_slot_02(void *effect) {
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    s32 get_widget_anim(s32, s32);
    s32 *spriteHandles;
    s32 i;
    void *child;

    /* Seeds the effect's three sprite handles from the star widget animation,
     * then walks the child list: each child gets a back-pointer to that handle
     * array at +12 and configures its render block at +16 using the frame index
     * stored at +136.
     * NOTE (same execution): generic_explosion_effect_slot_02 and
     * bridge_construction_effect_slot_02 run the same seed/store/render/next walk
     * with other graphic ids and offsets; slot_03 clears these same fields. */
    i = 0;
    do {
        (*(s32 **)((char *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES))[i] = get_widget_anim(i + HEALTH_BOOST_TRAIL_STAR_ANIM_BASE, 0);
        i++;
    } while (i < HEALTH_BOOST_TRAIL_STAR_ANIM_COUNT);
    child = *(void **)((char *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_LIST + D_LIST_FIRST);
    if (child == NULL) {
        return;
    }
    do {
        spriteHandles = *(s32 **)((char *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES);
        *(s32 **)((char *)child + HEALTH_BOOST_TRAIL_STAR_CHILD_ANIMS) = spriteHandles;
        if (spriteHandles != NULL) {
            sprite_configure_render((char *)child + HEALTH_BOOST_TRAIL_STAR_CHILD_SPRITE, (*(s32 **)((char *)child + HEALTH_BOOST_TRAIL_STAR_CHILD_ANIMS))[*(s32 *)((char *)child + HEALTH_BOOST_TRAIL_STAR_CHILD_FRAME)], 0);
        }
        child = *(void **)((char *)child + D_LIST_NODE_NEXT);
    } while (child != NULL);
}

void health_boost_trail_star_effect_slot_03(void *effect) {
    s32 i;
    void *child;

    /* Vtable slot 03: clear the parent's three widget-anim handles at +68 and
     * detach every child sprite in the +76 d-list by clearing its +12 back-pointer.
     * SAME EXECUTION: generic_explosion_effect_slot_03, arrow_volley_effect_slot_03
     * and bridge_construction_effect_slot_03 run the same clear-table / walk-children
     * skeleton with their own table sizes and field offsets. */
    for (i = 0; i < HEALTH_BOOST_TRAIL_STAR_ANIM_COUNT; i++) {
        ((s32 **)effect)[HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_LIST + D_LIST_FIRST);
    if (child == NULL) {
        return;
    }
    do {
        *(s32 *)((u8 *)child + HEALTH_BOOST_TRAIL_STAR_CHILD_ANIMS) = 0;
        child = *(void **)((u8 *)child + D_LIST_NODE_NEXT);
    } while (child != NULL);
}

void health_boost_trail_star_effect_update_pos(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    M2C_UNK get_entity_at_query_pos(M2C_UNK);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void *get_unit_world_pos(void *, s32);
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    void fx_sub_q12_ptr(s32 *, s32 *, s32 *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, s32, s32, s32);
    extern M2C_UNK g_health_boost_trail_star_effect_alloc_tag;
    struct {
        s32 own_x;
        s32 own_y;
        s32 world_x;
        s32 world_y;
        s32 jittered;
        s32 jitter;
        s32 offset_result;
        s32 part_offset;
        ByteBoardPos board_pos;
    } s;
    s32 ref_differs;
    void *queried_entity;
    void *world_pos;
    s16 part_x;
    s32 random_offset;

    /* Refresh the effect's live fx position: when its query slot names a unit
     * other than the current ref, follow that unit's world point plus a part-
     * shape x offset; otherwise drift the stored position by a small random
     * amount.  A query with no entity only sets the effect's flag byte.
     * NOTE (same execution): generic_explosion_effect_update_from_unit, fire_ball_effect_update_from_unit, lightning_bolt_effect_update_from_unit and
     * func_0200f958 run the same query/entity/part-offset block with other
     * field offsets; no exact twin of this routine exists. */
    ref_differs = same_unit_ref((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_QUERY_POS, get_current_ref()) == 0;
    if (ref_differs == 0)
        goto own_position;
    queried_entity = (void *)get_entity_at_query_pos((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_QUERY_POS);
    if (!queried_entity)
        goto set_flag;
    if (has_distinct_parent_ref() != 0)
        return;
    copy_byte_board_pos(&s.board_pos, catalog_get_part_offset(M2C_FIELD(queried_entity, s32 *, 224)));
    world_pos = get_unit_world_pos(queried_entity, (part_x = s.board_pos.x * 24, 0));
    s.world_x = M2C_FIELD(world_pos, M2C_UNK *, 4);
    fx_copy((M2C_UNK *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_X), &s.world_x);
    s.world_y = M2C_FIELD(world_pos, M2C_UNK *, 8);
    fx_copy((M2C_UNK *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_Y), &s.world_y);
    s.part_offset = (part_x >> 1) << 12;
    fx_accumulate((M2C_UNK *)&s.offset_result, (M2C_UNK *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_X), &s.part_offset);
    return;
set_flag:
    *(u8 *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) |= 4;
    return;
own_position:
    s.own_x = M2C_FIELD(effect, M2C_UNK *, HEALTH_BOOST_TRAIL_STAR_EFFECT_VAL0);
    fx_copy((M2C_UNK *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_X), &s.own_x);
    s.own_y = M2C_FIELD(effect, M2C_UNK *, HEALTH_BOOST_TRAIL_STAR_EFFECT_VAL1);
    fx_copy((M2C_UNK *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_Y), &s.own_y);
    random_offset = rng_next_scaled(rng_get_context(), (s32)&g_health_boost_trail_star_effect_alloc_tag, 329, 20) + 20;
    s.jitter = random_offset << 12;
    fx_sub_q12_ptr(&s.jittered, (s32 *)((u8 *)effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_Y), &s.jitter);
}

void effect_set_unit_ref(void *effect, void *unitRef) {
    /* Copy the two-byte unit reference pair at unitRef into the effect's
       EFFECT_UNIT_REF_POS slot, used as its bound-unit query position.
       SAME EXECUTION: no byte-identical twin; user_army_squad_order_effect_set_tile, sim_action_copy_desc_tile_pos
       and sim_plotter_set_step_pos share this byte-pair copy shape but write
       to different offsets. */
    M2C_FIELD(effect, u8 *, EFFECT_UNIT_REF_POS) = (u8)M2C_FIELD(unitRef, u8 *, 0);
    M2C_FIELD(effect, u8 *, EFFECT_UNIT_REF_POS + 1) = (u8)M2C_FIELD(unitRef, u8 *, 1);
}

#pragma scheduling off
s32 health_boost_trail_star_effect_slot_04(void *arg0) {
    /* Same execution as target despite compiler codegen differences (literal caching/register allocation). */
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
    void vec2_sub(void *, void *, void *);
    s32 fx_vec_init(void *);
    void fx_negate(void *, s32 *);
    s32 rng_get_context(void);
    s32 rng_next_scaled(s32, s32, s32, s32);
    void vec2_scale(void *, void *, void *);
    void vec2_add(void *, void *, void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void *func_0201a97c(void *, s32, s32 *, s32 *, s32 *, s32);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_alpha(void *, u32);
    void d_list_push_back(void *, void *);
    void bezier_curve_evaluate_stored_t(M2C_UNK, void *);
    M2C_UNK fx_accumulate(M2C_UNK *, M2C_UNK *, s32 *);
    void sprite_set_pos(void *, void *);
    void d_list_remove(void *, void *);
    void health_boost_trail_star_effect_update_pos(void *);
    extern M2C_UNK g_health_boost_trail_star_effect_alloc_tag;
    struct {
        s32 sp8;
        s32 spc[3];
        s32 sp18;
        s32 sp1c;
        s32 sp20;
        s32 sp24;
        s32 sp28;
        s32 sp2c;
        s32 sp30;
        s32 sp34;
        s32 sp38;
        s32 sp3c[3];
        s32 sp48;
        s32 sp4c;
        s32 sp50;
        s32 sp54[3];
        s32 sp60[3];
        s32 sp6c[3];
        s32 sp78[3];
        s32 sp84[3];
        s32 sp90[3];
        s32 sp9c[3];
        s32 spa8[3];
        s32 spb4[3];
        s32 spc0[3];
        s32 spcc[3];
    } s;
    void *cur;
    void *next;
    void *alloc;
    s32 timer;
    s32 value;
    s32 flag;
    s32 regtmp;

    health_boost_trail_star_effect_update_pos(arg0);
    if (((u32)(M2C_FIELD(arg0, u8 *, 64) << 29) >> 31) == 0) {
        timer = M2C_FIELD(arg0, s32 *, 92);
        M2C_FIELD(arg0, s32 *, 92) = timer - 1;
        if (timer == 0) {
            M2C_FIELD(arg0, s32 *, 96)++;
            M2C_FIELD(arg0, s32 *, 92) = 3;
            vec2_sub(s.spcc, (u8 *)arg0 + 100, (u8 *)arg0 + 16);
            fx_vec_init(s.spc0);
            flag = ((M2C_FIELD(arg0, s32 *, 96) & 1) == 0);
            s.sp24 = s.spcc[1];
            regtmp = s.spcc[2];
            fx_copy((M2C_UNK *)&s.spcc[2], (M2C_UNK *)&s.sp24);
            s.sp28 = regtmp;
            fx_copy((M2C_UNK *)&s.spcc[1], (M2C_UNK *)&s.sp28);
            if (flag) {
                s.sp2c = s.spcc[1];
                fx_negate(&s.sp30, &s.sp2c);
                fx_copy((M2C_UNK *)&s.spcc[1], (M2C_UNK *)&s.sp30);
            } else {
                s.sp34 = s.spcc[2];
                fx_negate(&s.sp38, &s.sp34);
                fx_copy((M2C_UNK *)&s.spcc[2], (M2C_UNK *)&s.sp38);
            }
            {
                s32 r = rng_get_context();
                s.sp50 = rng_next_scaled(r, ((u8 *)&g_health_boost_trail_star_effect_alloc_tag) + 0, 368, 512) + 512;
            }
            {
                s32 r = rng_get_context();
                s.sp4c = rng_next_scaled(r, ((u8 *)&g_health_boost_trail_star_effect_alloc_tag) + 0, 369, 1024) + 1024;
            }
            vec2_sub(s.spb4, (u8 *)arg0 + 100, (u8 *)arg0 + 16);
            vec2_scale(s.spa8, s.spb4, &s.sp4c);
            vec2_add(s.sp9c, (u8 *)arg0 + 16, s.spa8);
            vec2_scale(s.sp90, s.spcc, &s.sp50);
            vec2_add(s.sp84, s.sp9c, s.sp90);
            s.sp18 = s.sp84[1];
            fx_copy((M2C_UNK *)&s.spc0[1], (M2C_UNK *)&s.sp18);
            s.sp1c = s.sp84[2];
            fx_copy((M2C_UNK *)&s.spc0[2], (M2C_UNK *)&s.sp1c);
            alloc = (void *)effect_alloc(140, ((u8 *)&g_health_boost_trail_star_effect_alloc_tag) + 0, 140 + 234);
            if ((s32)alloc > 0) {
                void *obj;

                vec2_sub(s.sp78, (u8 *)arg0 + 100, (u8 *)arg0 + 16);
                vec2_sub(s.sp6c, s.spc0, (u8 *)arg0 + 16);
                s.sp48 = 0;
                s.sp3c[2] = 0;
                vector2f_init_xy(s.sp60, &s.sp3c[2], &s.sp48);
                obj = func_0201a97c(alloc, M2C_FIELD(arg0, s32 *, 68), s.sp60, s.sp6c, s.sp78, 20);
                alloc = obj;
                sprite_set_shade((u8 *)alloc + 16, 31);
                color3_init(s.sp3c, 31, 31, 31);
                sprite_set_rgb555((u8 *)alloc + 16, s.sp3c);
                sprite_set_alpha((u8 *)alloc + 16, 200);
                d_list_push_back((u8 *)arg0 + 72, alloc);
            }
        }
    }
    cur = M2C_FIELD(arg0, void **, 76);
    if (cur != NULL) {
        do {
            next = M2C_FIELD(cur, void **, 4);
            if (M2C_FIELD(cur, s32 *, 124) < 410) {
                value = M2C_FIELD(cur, s32 *, 136) - 1;
                M2C_FIELD(cur, s32 *, 136) = value;
                if (value < 0)
                    M2C_FIELD(cur, s32 *, 136) = 0;
            }
            if (M2C_FIELD(cur, s32 *, 124) > 3441) {
                value = M2C_FIELD(cur, s32 *, 136) + 1;
                M2C_FIELD(cur, s32 *, 136) = value;
                if (value >= 3)
                    M2C_FIELD(cur, s32 *, 136) = 2;
            }
            sprite_set_shade((u8 *)cur + 16, ((s32)M2C_FIELD(cur, u8 *, 27) >> 1) & 255);
            if (M2C_FIELD(cur, s32 *, 124) < 4096) {
                bezier_curve_evaluate_stored_t((M2C_UNK)s.sp54, cur);
                s.spc[2] = s.sp54[1];
                fx_copy((M2C_UNK *)((u8 *)cur + 80), (M2C_UNK *)&s.spc[2]);
                s.spc[1] = s.sp54[2];
                fx_copy((M2C_UNK *)((u8 *)cur + 84), (M2C_UNK *)&s.spc[1]);
                s.sp8 = M2C_FIELD(cur, s32 *, 128);
                fx_accumulate((M2C_UNK *)s.spc, (M2C_UNK *)((u8 *)cur + 124), &s.sp8);
                sprite_set_pos((u8 *)cur + 16, (u8 *)cur + 76);
                value = 0;
            } else
                value = 1;
            if (value != 0) {
                d_list_remove((u8 *)arg0 + 72, cur);
                if (cur != NULL) {
                    void **vt = *(void ***)cur;
                    ((void (*)(void *))vt[1])(cur);
                }
            }
            cur = next;
        } while (next != NULL);
    }
    return (((u32)(M2C_FIELD(arg0, u8 *, 64) << 31) >> 31) != 0) || M2C_FIELD(arg0, s32 *, 84) == 0;
}
#pragma scheduling reset
void *func_0201a97c(void *arg0, s32 arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 arg5) {
    /* Same execution as the effect-slot initializer family (init_upgrade_sprite, init_artillery_sprite, init_coconut_storm_sprite). */
    int mem_fill_words(int, void *, int);
    int func_020f27b8(void *);
    int fx_copy(int *, int *);
    int fx_sub(int *, int *, int *);
    int fx_add(int *, void *, int *);
    int vector2f_init_xy(int, int *, int *);
    int fx_div_by_whole(int *, int *, int);
    void fx_mul_f32_to_result_thunk(int, int, float);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK data_021433c8;
    s32 sp54[3], sp48[3], sp44, sp40, sp3c, sp38, sp34, sp30, sp2c, sp28, sp24, sp20, sp1c, sp18, sp14, sp10, sp8c[2], sp4, sp0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_021433c8;
    mem_fill_words(0, (u8 *)arg0 + 16, 60);
    func_020f27b8((u8 *)arg0 + 76);
    func_020f27b8((u8 *)arg0 + 88);
    func_020f27b8((u8 *)arg0 + 100);
    func_020f27b8((u8 *)arg0 + 112);
    M2C_FIELD(arg0, s32 *, 12) = arg1;
    M2C_FIELD(arg0, u8 *, 132) = 1;
    M2C_FIELD(arg0, s32 *, 136) = 2;
    sp10 = arg2[1];
    fx_copy((int *)((u8 *)arg0 + 92), &sp10);
    sp14 = arg2[2];
    fx_copy((int *)((u8 *)arg0 + 96), &sp14);
    fx_sub(&sp44, &arg3[1], &arg2[1]);
    fx_mul_f32_to_result_thunk((int)&sp40, (int)&sp44, 2.0f);
    fx_sub(&sp3c, &arg3[2], &arg2[2]);
    fx_mul_f32_to_result_thunk((int)&sp38, (int)&sp3c, 2.0f);
    vector2f_init_xy((int)sp54, &sp40, &sp38);
    sp8c[0] = sp54[1];
    fx_copy((int *)((u8 *)arg0 + 104), &sp8c[0]);
    *(u32 *)&sp8c[1] = (u32)sp54[2];
    fx_copy((int *)((u8 *)arg0 + 108), &sp8c[1]);
    fx_mul_f32_to_result_thunk((int)&sp34, (int)&arg3[1], 2.0f);
    fx_sub(&sp30, &arg2[1], &sp34);
    fx_add(&sp2c, &sp30, (int *)((u8 *)arg4 + 4));
    fx_mul_f32_to_result_thunk((int)&sp28, (int)&arg3[2], 2.0f);
    fx_sub(&sp24, &arg2[2], &sp28);
    fx_add(&sp20, &sp24, (int *)((u8 *)arg4 + 8));
    vector2f_init_xy((int)sp48, &sp2c, &sp20);
    sp0 = sp48[1];
    fx_copy((int *)((u8 *)arg0 + 116), &sp0);
    sp4 = sp48[2];
    fx_copy((int *)((u8 *)arg0 + 120), &sp4);
    M2C_FIELD(arg0, s32 *, 124) = 0;
    sp1c = 4096;
    fx_div_by_whole(&sp18, &sp1c, arg5);
    fx_copy((int *)((u8 *)arg0 + 128), &sp18);
    return arg0;
}
#pragma scheduling reset
void bezier_curve_evaluate_stored_t(M2C_UNK out, void *curve) {
    /* Evaluate the quadratic Bézier curve embedded in a trail-star child sprite
     * at the fixed-point parameter t stored in that object (offset +124), writing
     * the fx position to out. Horner form: P = start + t*(linear + t*quad) per axis.
     * Same execution as bezier_curve_evaluate (t passed in) and the sibling
     * evaluators upgrade_sprite_bezier_evaluate, func_02013314, func_020105c8 (different bases). */
    M2C_UNK fx_copy(M2C_UNK *, M2C_UNK *);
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

    fx_mul12(&tCx, curve + TRAIL_CURVE_T, curve + TRAIL_CURVE_QUAD_X);
    fx_copy(&pointX, &tCx);
    fx_add(&linearX, curve + TRAIL_CURVE_LINEAR_X, &pointX);
    fx_mul12(&tLinearX, curve + TRAIL_CURVE_T, &linearX);
    fx_copy(&pointX, &tLinearX);
    startX = M2C_FIELD(curve, s32 *, TRAIL_CURVE_START_X);
    fx_accumulate(&xAcc, &pointX, &startX);
    fx_mul12(&tCy, curve + TRAIL_CURVE_T, curve + TRAIL_CURVE_QUAD_Y);
    fx_copy(&pointY, &tCy);
    fx_add(&linearY, curve + TRAIL_CURVE_LINEAR_Y, &pointY);
    fx_mul12(&tLinearY, curve + TRAIL_CURVE_T, &linearY);
    fx_copy(&pointY, &tLinearY);
    startY = M2C_FIELD(curve, s32 *, TRAIL_CURVE_START_Y);
    fx_accumulate(&yAcc, &pointY, &startY);
    vector2f_init_xy(out, &pointX, &pointY);
}

/* Slot-05 draw handler for the health-boost trail star effect: tests screen
 * visibility, loads the sprite texture and sets up the GX blend/vertex coords,
 * then walks the effect's child list and builds/draws a textured quad for each
 * visible child. Same execution as the stale placeholder func_0201ac58; same
 * execution family as upgrade_effect_slot_05, artillery_effect_slot_05 and
 * monkey_swarm_effect_slot_05. */
void health_boost_trail_star_effect_slot_05(void *arg0) {
    void point2d_init(void *);
    void make_board_pos(void *, s32, s32);
    s32 is_world_box_visible(void *, void *, void *);
    s32 is_sprite_palette_ready(void *, void *);
    void palette_ref_init(void *, void *);
    void palette_ref_drop(void *);
    void gfx_set_sprite_upload_params(void *, void *, void *);
    void gx_emit_flags_set(u32);
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);
    void sprite_set_size_from_byte_pos(void *, void *);
    void vector2u8_init(void *);
    void sprite_submit_state_single(void *);
    void vec2_add(void *, void *, void *);
    void effect_tile_footprint(void *, void *, void *, void *);
    s32 effect_tiles_visible(void *, void *);

    struct {
        u8 tileColor[8];
        u8 unitColor[8];
        u8 largeColor[8];
        u8 testRect[8];
        s16 screenVec[4];
        u8 quadVerts[32];
        u8 transform[12];
        u8 paletteInfo[12];
    } st;

    void *sprite;
    register void *child;
    u16 h;
    u16 w;
    register s16 *bounds;
    void *elem;
    s32 invisible;
    s32 x;
    s32 y;
    void **list;
    register void *tex;

    point2d_init(st.screenVec);
    make_board_pos(st.testRect, 88, 88);
    invisible = (is_world_box_visible((u8 *)arg0 + 16, st.testRect, st.screenVec) == 0) ? 1 : 0;
    if (invisible) {
        return;
    }

    sprite = *(void **)((u8 *)*(void **)&g_game_state_root + 192);
    if (is_sprite_palette_ready(arg0, sprite) == 0) {
        return;
    }

    palette_ref_init(st.paletteInfo, sprite);
    tex = *(void **)((u8 *)*(void **)(st.paletteInfo + 8) + 56);
    palette_ref_drop(st.paletteInfo);
    gfx_set_sprite_upload_params((void *)&g_sprite_upload_buffer, (u8 *)sprite + 16, tex);

    *(volatile u32 *)0x4000440 = 1;
    *(volatile u32 *)0x4000444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)0x4000454 = 0;
    x = ((s32)st.screenVec[2]) << 12;
    y = (st.screenVec[3]) << 12;
    *(volatile u32 *)0x4000470 = x;
    *(volatile u32 *)0x4000470 = y;
    *(volatile u32 *)0x4000470 = 0;

    child = *(void **)((u8 *)arg0 + 76);
    if (child != NULL) {
        do {
            if (*(u8 *)((u8 *)child + 132) != 0) {
                list = *(void ***)((u8 *)child + 12);
                if (list != NULL && list[0] != NULL) {
                    elem = list[*(s32 *)((u8 *)child + 136)];
                    sprite_configure_render((u8 *)child + 16, (s32)elem, 0);
                    bounds = *(s16 **)elem;
                    w = *(u16 *)(bounds + 2);
                    h = *(u16 *)(bounds + 3);
                    init_byte_board_pos((M2C_UNK)st.tileColor, (u8)w, (u8)h);
                    sprite_set_size_from_byte_pos((u8 *)child + 16, st.tileColor);
                    if (8 < w) {
                        w = (u16)(w - 1);
                    }
                    if (h > 8) {
                        h = (u16)(h - 1);
                    }
                    *(s32 *)((u8 *)child + 44) = bounds[0] << 12;
                    *(s32 *)((u8 *)child + 48) = bounds[1] << 12;
                    *(s32 *)((u8 *)child + 52) = (bounds[0] + w) << 12;
                    *(s32 *)((u8 *)child + 56) = ((s32)bounds[1] + h) << 12;
                    *(u16 *)((u8 *)child + 40) = *(u8 *)((u8 *)elem + 15);
                    vector2u8_init(st.quadVerts);
                    vector2u8_init(st.quadVerts + 8);
                    vector2u8_init(st.quadVerts + 16);
                    vector2u8_init(st.quadVerts + 24);
                    vec2_add(st.transform, (u8 *)arg0 + 16, (u8 *)child + 76);
                    init_byte_board_pos((M2C_UNK)st.unitColor, 1, 1);
                    init_byte_board_pos((M2C_UNK)st.largeColor, 16, 16);
                    effect_tile_footprint(st.quadVerts, st.transform, st.unitColor, st.largeColor);
                    if (effect_tiles_visible((void *)g_field_view, st.quadVerts) != 0) {
                        *(volatile u32 *)0x4000444 = 0;
                        sprite_submit_state_single((u8 *)child + 16);
                        *(volatile u32 *)0x4000448 = 1;
                    }
                }
            }
            child = *(void **)((u8 *)child + 4);
        } while (child != NULL);
    }

    *(volatile u32 *)0x4000448 = 1;
}



M2C_UNK health_boost_trail_star_effect_init_base(s32 effect, M2C_UNK owner) {
    void d_list_init(void *);
    s32 fx_vec_init(void *);
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK health_boost_trail_star_effect_vtable;

    /* Install the shared effect skeleton: the d-list and base-effect vtables with
     * empty links at +0/+4/+8, the owning kind at +12, fixed-point vectors at +16
     * and +40 and the board cursor at +56; then switch to the trail-star vtable,
     * clear the sprite handle at +68, and init the child d-list at +72 and the
     * extra fx vector at +100.
     * NOTE (same execution): thunder_hammer_effect_init_base (thunder hammer), lightning_bolt_effect_init_base
     * (lightning bolt/monkey swarm) and spell_icons_effect_init_base (spell icons) build the same
     * skeleton with their own vtables and payload offsets. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_BASE_PREV_OFF) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, M2C_UNK *, HEALTH_BOOST_TRAIL_STAR_BASE_KIND_OFF) = owner;
    fx_vec_init((void *)(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_POS0));
    fx_vec_init((void *)(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_POS1));
    point2d_init((void *)(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_BOARD_POS));
    M2C_FIELD(effect, M2C_UNK **, 0) = &health_boost_trail_star_effect_vtable;
    M2C_FIELD(effect, s32 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_SPRITES) = 0;
    d_list_init((void *)(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_CHILD_LIST));
    fx_vec_init((void *)(effect + HEALTH_BOOST_TRAIL_STAR_EFFECT_FX_VEC));
    return effect;
}

/* Allocate the 112-byte trail-star effect from its file tag and run the shared
 * base initializer with the caller's unit ref; a failed allocation does nothing.
 * NOTE (same execution): no byte-identical twin. monkey_swarm_base_create and the
 * other registered base-create callbacks use the same allocate/check/init_base
 * skeleton with other sizes, tags, ids and initializers. */
void health_boost_trail_star_base_create(M2C_UNK unitRef) {
    M2C_UNK health_boost_trail_star_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_health_boost_trail_star_effect_alloc_tag;
    s32 effect;

    effect = effect_alloc(HEALTH_BOOST_TRAIL_STAR_EFFECT_ALLOC_SIZE, &g_health_boost_trail_star_effect_alloc_tag, HEALTH_BOOST_TRAIL_STAR_BASE_CREATE_ID);
    if (effect == 0) {
        return;
    }
    health_boost_trail_star_effect_init_base(effect, unitRef);
}

/* Vtable slot 00 of the star-trail animation vtable: the default no-op virtual
 * method of a trail-star child; there is nothing to tear down or update here, but
 * the slot must exist to keep the class's vtable layout intact.
 * SAME EXECUTION as every other empty vtable stub (crab_swarm_animation_slot_00,
 * freeze_animation_slot_00, fire_ball_animation_slot_00,
 * spawn_animation_slot_00, effect_slot_00): just `bx lr`. */
void star_trail_animation_slot_00(void) {
}

/*
 * Vtable slot 09 of the health-boost trail-star effect: raise EFFECT_FLAG_STATE
 * in the effect's EffectDrawFlags byte at HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS
 * (+64), leaving the other draw flags untouched.
 * NOTE (same execution): cluster_bomb_effect_slot_09, victory_effect_slot_09
 * and the other effects' slot_09 handlers raise this same bit on their own
 * effect objects.
 */
void health_boost_trail_star_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the health-boost trail-star effect: raise EFFECT_FLAG_ACTIVE
   in the effect's HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS byte at +64, marking it
   active for rendering. NOTE (same execution): cluster_bomb_effect_slot_08,
   fire_ball_effect_slot_08, victory_effect_slot_08 and the other effects'
   slot_08 handlers set this same bit on their own objects. */
void health_boost_trail_star_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, HEALTH_BOOST_TRAIL_STAR_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

void health_boost_trail_star_effect_slot_07(M2C_UNK boardPos) {
    M2C_UNK init_byte_board_pos(M2C_UNK, M2C_UNK, M2C_UNK);

    /* Vtable slot 07: write a fresh tagged ByteBoardPos of size 88x88 (the
     * trail star's large sprite footprint, also the visibility test rect used by
     * slot 05) into boardPos by tail-calling init_byte_board_pos.
     * NOTE (same execution): health_boost_trail_star_effect_slot_06 writes the
     * same layout with the 11x11 small footprint, and
     * arrow_high_light_effect_slot_07 / arrow_high_light_effect_init_board_pos_1x1
     * use this identical one-call tail-call shape with their own fixed dimensions. */
    init_byte_board_pos(boardPos, HEALTH_BOOST_TRAIL_STAR_LARGE_FOOTPRINT, HEALTH_BOOST_TRAIL_STAR_LARGE_FOOTPRINT);
}

/* Vtable slot 06 of the health-boost trail-star effect: initialise the caller's
 * ByteBoardPos at boardPos to an 11x11 tile by tail-calling init_byte_board_pos.
 * NOTE (same execution): arrow_high_light_effect_init_board_pos_1x1 and
 * health_boost_trail_star_effect_slot_07 share this one-call init shape; only
 * the (x, y) constants differ. */
void health_boost_trail_star_effect_init_board_pos_11x11(M2C_UNK boardPos) {
    init_byte_board_pos(boardPos, 11, 11);
}

/* Same execution as the original: the only remaining diff is MWCC's scheduling of
 * the literal load for &grid_widget_registry (hoisted before the final byte stores here,
 * after them in the target), which changes only PC-relative offsets. */
void *grid_widget_init(void *arg0, s32 arg1, u8 *arg2) {
    void *func_020873c4(void);
    void c_list_push_back(void *, void *);
    void func_020f2a50(void *, s32, s32);
    void func_02110510(s32, void *, s32);
    extern M2C_UNK data_0213ad20;
    extern M2C_UNK data_02142b60;
    extern void *grid_widget_vtable;
    extern M2C_UNK g_grid_widget_file_tag;
    extern s32 data_02151118;
    extern void *grid_widget_registry;

    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    u8 b0;
    u8 b1;
    void *temp;
    void *node;
    s32 id;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_0213ad20;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &data_02142b60;
    M2C_FIELD(arg0, s32 *, 12) = 0;

    sp4 = 0;
    sp8 = 0;
    func_020f27d4((u8 *)arg0 + 16, &sp4, &sp8);

    M2C_FIELD(arg0, s32 *, 28) = 0;
    M2C_FIELD(arg0, s32 *, 32) = 0;

    spC = 0;
    sp10 = 0;
    func_020f27d4((u8 *)arg0 + 40, &spC, &sp10);

    M2C_FIELD(arg0, u16 *, 52) = 0;
    func_020f2a50((u8 *)arg0 + 56, 0, 0);

    M2C_FIELD(arg0, u8 *, 64) &= ~1;
    M2C_FIELD(arg0, u8 *, 64) &= ~2;
    M2C_FIELD(arg0, u8 *, 64) &= ~4;
    M2C_FIELD(arg0, u8 *, 64) &= ~8;

    M2C_FIELD(arg0, s32 *, 36) = data_02151118++;
    M2C_FIELD(arg0, void **, 0) = &grid_widget_vtable;

    func_02110510(0, (u8 *)arg0 + 68, 60);
    func_02110510(0, (u8 *)arg0 + 128, 60);
    func_02110510(0, (u8 *)arg0 + 188, 60);

    M2C_FIELD(arg0, s32 *, 252) = 32;
    *(Vec2b *)((u8 *)arg0 + 256) = *(Vec2b *)arg2;

    temp = func_020873c4();
    *(Vec2b *)((u8 *)arg0 + 258) = *(Vec2b *)temp;
    M2C_FIELD(arg0, s32 *, 260) = 0;
    M2C_FIELD(arg0, u8 *, 264) = 1;
    M2C_FIELD(arg0, u8 *, 265) = 0;
    M2C_FIELD(arg0, u8 *, 266) = 0;
    M2C_FIELD(arg0, s32 *, 276) = 0;
    M2C_FIELD(arg0, s32 *, 280) = 0;
    M2C_FIELD(arg0, s32 *, 284) = 0;
    M2C_FIELD(arg0, s32 *, 288) = 0;
    M2C_FIELD(arg0, s32 *, 292) = 0;
    M2C_FIELD(arg0, s32 *, 296) = 0;

    M2C_FIELD(arg0, s32 *, 248) = func_0204c6e4(76, &g_grid_widget_file_tag, 65);
    node = (void *)func_0204c6e4(16, &g_grid_widget_file_tag, 67);
    if (node != NULL) {
        b0 = arg2[0];
        b1 = arg2[1];
        id = M2C_FIELD(arg0, s32 *, 36);
        M2C_FIELD(node, s32 *, 0) = 0;
        M2C_FIELD(node, s32 *, 4) = 0;
        M2C_FIELD(node, s32 *, 8) = id;
        M2C_FIELD(node, u8 *, 12) = b0;
        *(u8 *)&sp0 = b0;
        *((u8 *)&sp0 + 1) = b1;
        M2C_FIELD(node, u8 *, 13) = b1;
        c_list_push_back(&grid_widget_registry, node);
    }

    return arg0;
}

/*
 * Grid widget vtable slot 0: re-installs the widget vtable, frees its sprite
 * pool, removes every registry entry matching this widget's cursor key and
 * owner id, and flags the queried entity when entries of other owners survive.
 * Returns the widget without freeing it. Same execution as grid_widget_destroy
 * (vtable slot 1), which does the same cleanup and then frees the widget.
 */
void *grid_widget_detach(void *self) {
    M2C_UNK effect_free();
    void *get_entity_at_queried_pos(void *);
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void c_list_remove(void *, void *);
    extern void *grid_widget_vtable;
    extern void *grid_widget_cleanup_node;
    extern void *grid_widget_registry;
    s32 isCurrentQuery;
    s32 keptEntries;
    void *ownerEntity;
    void *entry;
    void *nextEntry;

    *(void **)self = &grid_widget_vtable;
    if (*(void **)((u8 *)self + GRID_WIDGET_SPRITE_POOL) != NULL) {
        effect_free(*(void **)((u8 *)self + GRID_WIDGET_SPRITE_POOL));
    }
    keptEntries = 0;
    entry = *(void **)((u8 *)&grid_widget_cleanup_node + GRID_REGISTRY_HEAD);
    if (entry != NULL) {
        do {
            nextEntry = *(void **)entry;
            if (same_unit_ref((u8 *)entry + GRID_ENTRY_KEY, (u8 *)self + GRID_WIDGET_CURSOR_KEY) != 0) {
                if (*(s32 *)((u8 *)entry + GRID_ENTRY_OWNER_ID) == *(s32 *)((u8 *)self + GRID_WIDGET_OWNER_ID)) {
                    c_list_remove(&grid_widget_registry, entry);
                    if (entry != NULL) {
                        effect_free(entry);
                    }
                } else {
                    keptEntries += 1;
                }
            }
            entry = nextEntry;
        } while (nextEntry != NULL);
    }
    isCurrentQuery = (same_unit_ref((u8 *)self + GRID_WIDGET_CURSOR_KEY, get_current_ref()) == 0);
    if (isCurrentQuery != 0) {
        ownerEntity = get_entity_at_queried_pos((u8 *)self + GRID_WIDGET_CURSOR_KEY);
        if (ownerEntity != NULL) {
            *(u8 *)((u8 *)ownerEntity + GRID_OWNER_HAS_WIDGET) = (keptEntries != 0);
        }
    }
    return self;
}
