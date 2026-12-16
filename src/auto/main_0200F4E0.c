/* 20 functions from 0x0200F4E0 to 0x02010378 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct Class0200f5a4 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
};
#pragma cplusplus off

extern M2C_UNK data_02142c28;
extern M2C_UNK data_02142c88;


struct Struct_r8 {
    struct Struct_r8 *next;
    s32 pad4;
    void **ptr8;
    u8 field_C[1];
};

struct Struct_r10 {
    u8 pad[68];
    struct Struct_r8 *list;
    s32 pad48;
    s32 pad4C;
    void *field_50;
};

/* Descriptive aliases for the local effect node structs, mirroring
 * CoconutStormChild/CoconutStormEffect in main_CLUSTER_BOMB_EFFECT_SLOT_04.c. */
typedef struct Struct_r8  ArtilleryEffectChild;
typedef struct Struct_r10 ArtilleryEffect;

s32 fx_less(s32 *, s32 *);
void fx_angle_add_deg(s32 *, s32 *, f32);

/* Initialize an arrow-volley effect object at effectAddr from a spawn key.
 * Installs the vtable chain (list item -> base effect -> arrow volley), zeroes the
 * list links and both coordinate pairs, stores the key, then sets up the board
 * position, fx list, effect handle and trail vector.
 * Same execution as func_0201088c and func_02013594, which construct other
 * effect objects with this same base-field layout and a different vtable. */
M2C_UNK arrow_volley_effect_init_from_slot(s32 effectAddr, M2C_UNK effectKey) {
    void *effect = (void *)effectAddr;
    M2C_UNK c_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK arrow_volley_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = effectKey;
    fx_vec_init(effect + ARTILLERY_EFFECT_POS0);
    fx_vec_init(effect + ARTILLERY_EFFECT_POS1);
    point2d_init(effect + ARTILLERY_EFFECT_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &arrow_volley_effect_vtable;
    c_list_init(effect + ARTILLERY_EFFECT_FX_LIST);
    M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_HANDLE) = 0;
    fx_vec_init(effect + 92);
    return effectAddr;
}

/* Base-create callback for effect kind 35: allocate a 104-byte arrow-volley
 * effect block and hand it, with the caller's slot key, to the in-place
 * initializer; no effect is built when the allocator returns NULL.
 * NOTE (same execution): health_boost_trail_star_base_create and the other
 * registered base-create callbacks use the same allocate / null-check / init
 * skeleton; only the block size, call-site id, tag and initializer differ. */
void arrow_volley_effect_base_create(M2C_UNK slotKey) {
    M2C_UNK arrow_volley_effect_init_from_slot(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_arrow_volley_effect_alloc_tag;
    s32 effectAddr;

    effectAddr = effect_alloc(ARROW_VOLLEY_EFFECT_BLOCK_SIZE, &g_arrow_volley_effect_alloc_tag, ARROW_VOLLEY_EFFECT_BASE_CREATE_ID);
    if (effectAddr == 0) {
        return;
    }
    arrow_volley_effect_init_from_slot(effectAddr, slotKey);
}

/* Vtable slot 09 of the arrow-volley effect: raise EFFECT_FLAG_STATE in the
 * effect's ARTILLERY_EFFECT_FLAGS byte, leaving the other flag bits intact.
 * NOTE (same execution): cluster_bomb_effect_slot_09 and victory_effect_slot_09
 * are byte-identical state-bit setters on the same shared EffectDrawFlags byte. */
void arrow_volley_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08: raise EFFECT_FLAG_ACTIVE in the arrow-volley effect's draw-flag
 * byte at +64, marking the effect active for rendering. SAME EXECUTION as the other
 * effect slot_08 handlers (artillery, coconut storm, etc.), which set this same bit
 * on their own objects; slot_09 sets EFFECT_FLAG_STATE instead. */
void arrow_volley_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

#pragma cplusplus on
/* Construct an artillery effect: install its vtables, zero its coordinate pairs
 * and draw flags, assign a unique slot id, copy the spawn data and parameters
 * in, allocate its visual effect and finish construction through vtable m2.
 * Same execution as arrow_volley_effect_init, coconut_storm_effect_init and health_boost_trail_star_effect_init, which
 * build the same object with a different spawned effect. */
extern "C" M2C_UNK artillery_effect_init(s32 effectAddr, M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, artillery_effect_vtable, data_02142c88;
    extern s32 g_effect_slot_id_next;
    int vector2f_init_xy(int *, int *, int *);
    void make_board_pos(void *, s32, s32);
    M2C_UNK c_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK fx_copy(void *, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    s32 copiedValue, pos1Y, pos1X, pos0Y, pos0X, fxVal1, fxVal0;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)fxData;
    u8 *bytes = (u8 *)byteParams;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((int *)((u8 *)effect + ARTILLERY_EFFECT_POS0), &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, 28) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((int *)((u8 *)effect + ARTILLERY_EFFECT_POS1), &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + ARTILLERY_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &artillery_effect_vtable;
    c_list_init((u8 *)effect + ARTILLERY_EFFECT_FX_LIST);
    fx_vec_init((u8 *)effect + 92);
    fxVal0 = src[1];
    fx_copy((u8 *)effect + ARTILLERY_EFFECT_VAL0, &fxVal0);
    fxVal1 = src[2];
    fx_copy((u8 *)effect + ARTILLERY_EFFECT_VAL1, &fxVal1);
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_PARAM0) = bytes[0];
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_PARAM1) = bytes[1];
    copiedValue = *valuePtr;
    fx_copy((u8 *)effect + ARTILLERY_EFFECT_VAL2, &copiedValue);
    M2C_FIELD(effect, s32 *, 88) = 0;
    M2C_FIELD(effect, u8 *, 86) = 0;
    M2C_FIELD(effect, u8 *, 108) = 0;
    M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_HANDLE) = effect_alloc(4, &data_02142c88, 217);
    ((Class0200f5a4 *)effect)->m2();
    return effectAddr;
}
#pragma cplusplus off
/* Release the artillery effect's spawned visual handle at +80 and pop and free
 * every child in the fx list at +68, then destroy the child list.  Unlike slot_01
 * this leaves the effect object itself allocated: it only tears down its children.
 * NOTE (same execution): structurally identical to arrow_volley_effect_slot_00,
 * coconut_storm_effect_slot_00 and bridge_construction_effect_slot_00; only the
 * installed vtable differs. */
void *artillery_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 fx_child_list_pop_back(void *);
    extern M2C_UNK artillery_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &artillery_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_CHILD_COUNT) != 0) {
        do {
            if (fx_child_list_pop_back(effect + ARTILLERY_EFFECT_FX_LIST) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_CHILD_COUNT) != 0);
    }
    fx_child_list_destroy(effect + ARTILLERY_EFFECT_FX_LIST);
    return effect;
}

/* Destroy an artillery effect and free it: reinstall the vtable, release the
 * spawned handle at +80, pop and free each child in the fx list at +68, destroy
 * the child list and free the effect object itself.
 * NOTE (same execution): structurally identical to arrow_volley_effect_slot_01,
 * coconut_storm_effect_slot_01 and bridge_construction_effect_slot_01; only the
 * installed vtable differs. */
void *artillery_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    s32 fx_child_list_pop_back(void *);
    extern M2C_UNK artillery_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, 0) = &artillery_effect_vtable;
    if (M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_CHILD_COUNT) != 0) {
        do {
            if (fx_child_list_pop_back(effect + ARTILLERY_EFFECT_FX_LIST) != 0) {
                effect_free();
            }
        } while (M2C_FIELD(effect, s32 *, ARTILLERY_EFFECT_CHILD_COUNT) != 0);
    }
    fx_child_list_destroy(effect + ARTILLERY_EFFECT_FX_LIST);
    effect_free(effect);
    return effect;
}

void artillery_effect_spawn(M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    M2C_UNK artillery_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_artillery_effect_alloc_tag;
    s32 initValue;
    s32 effect;

    /* Kind-33 spawn handler: allocate a fresh artillery effect block, pass the
     * caller's in/out value through to artillery_effect_init and bail out if the
     * arena cannot allocate. NOTE (same execution): crab_swarm_effect_setup,
     * victory_effect_spawn and func_02012988 (coconut storm) use this same
     * allocate/copy-param/init skeleton with other sizes, tags and init functions. */
    effect = effect_alloc(ARTILLERY_EFFECT_ALLOC_SIZE, &g_artillery_effect_alloc_tag, ARTILLERY_EFFECT_SPAWN_ID);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    artillery_effect_init(effect, fxData, byteParams, &initValue);
}

/* Caches the artillery sprite's widget anim (ARTILLERY_ANIM_ID) in the effect's +80
 * handle, then walks the +68 child list: each child receives the anim handle at +8
 * and its animated quad is sized from the texture at that handle's head.
 * NOTE (same execution): coconut_storm_effect_slot_02, upgrade_effect_slot_02,
 * menu_entry_setup_children and freeze_effect_slot_02 run the same per-child
 * sprite/quad/extent setup. */
void artillery_effect_slot_02(ArtilleryEffect *effect) {
    void sprite_init_quad_descriptor(void *, void *, void *, s8, u16, s32, u8, u8, u8);
    M2C_UNK sprite_configure_render(void *, void *, M2C_UNK);
    void *get_widget_anim(M2C_UNK, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    ArtilleryEffectChild *child;
    u8 *texture;
    register void *animArray;
    u8 vec[12];
    u8 boardPos[8];
    s32 zeroY;
    s32 zeroX;

    *(void **)effect->field_50 = get_widget_anim(ARTILLERY_ANIM_ID, 0);
    child = effect->list;
    if (child == NULL) {
        return;
    }
    do {
        animArray = effect->field_50;
        child->ptr8 = (void **)animArray;
        if (animArray != NULL) {
            sprite_configure_render(child->field_C, *child->ptr8, 0);
            texture = *(u8 **)*child->ptr8;
            zeroX = 0;
            zeroY = 0;
            vector2f_init_xy(vec, &zeroX, &zeroY);
            init_byte_board_pos(boardPos, *(u16 *)(texture + 4), *(u16 *)(texture + 6));
            sprite_init_quad_descriptor(child->field_C, vec, boardPos, 31, 0, (s32)*child->ptr8, 0, 0, 0);
        }
        child = child->next;
    } while (child != NULL);
}

/* Vtable slot 03: clear the single cached widget-anim handle at
 * ARTILLERY_EFFECT_HANDLE (+80), then walk the ARTILLERY_EFFECT_FX_LIST (+68)
 * child list and null each child's anim back-pointer at +8, detaching the
 * sprites without freeing the effect itself.
 * NOTE (same execution): arrow_volley_effect_slot_03,
 * bridge_construction_effect_slot_03, crab_swarm_effect_slot_03 and
 * health_boost_trail_star_effect_slot_03 run the same clear-handle / walk-
 * children body with their own field offsets and child layouts. */
void artillery_effect_slot_03(void *effect) {
    void *child;

    *M2C_FIELD(effect, s32 **, ARTILLERY_EFFECT_HANDLE) = 0;
    child = M2C_FIELD(effect, void **, ARTILLERY_EFFECT_FX_LIST);
    if (child == NULL) {
        return;
    }
    do {
        M2C_FIELD(child, s32 *, 8) = 0;
        child = M2C_FIELD(child, void **, 0);
    } while (child != NULL);
}

/* Tracks the unit at the artillery effect's query position: copies its board shape
 * and world position into the effect, then advances the effect's two angles.
 * Same execution as coconut_storm_effect_update_from_unit, with different turn/tilt speeds. */
void func_0200f958(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(M2C_UNK *, s32);
    M2C_UNK byte_board_pos_scale_8(M2C_UNK *, M2C_UNK *);
    void *get_unit_world_pos(void *, s32);
    M2C_UNK fx_accumulate(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_sub_f32_in_place(M2C_UNK *, s32 *, f32);
    M2C_UNK fx_add_f32(M2C_UNK *, s32 *, f32);
    M2C_UNK fx_sub_q12_ptr(M2C_UNK *, s32 *, M2C_UNK *);
    struct {
        u8 tileX;
        u8 tileY;
        s32 worldX;
        s32 worldY;
        s32 tiltOut;
        s32 turnAdj;
        s32 tiltShifted;
        s32 angleFallback;
        s32 angleFast;
        s32 worldXCopy;
        s32 accumOut;
        s32 halfWidthFp;
        u8 boardPos[8];
        u8 partShape[8];
        u8 catalogPart[8];
    } s;
    void *unitObj;
    void *board;
    s32 result;
    result = same_unit_ref((u8 *)effect + ARTILLERY_EFFECT_QUERY_POS, get_current_ref()) == 0;
    if (result == 0)
        return;
    unitObj = get_entity_at_query_pos((u8 *)effect + ARTILLERY_EFFECT_QUERY_POS);
    if (!unitObj)
        return;
    if (has_distinct_parent_ref() != 0)
        return;
    copy_byte_board_pos((M2C_UNK *)s.catalogPart, catalog_get_part_offset(*(s32 *)((u8 *)unitObj + SIM_ACTOR_BOARD_POS)));
    board = *(void **)((u8 *)unitObj + SIM_ACTOR_BOARD_POS);
    board = *(void **)((u8 *)board + 4);
    {
        u8 b0 = *((u8 *)board + 30);
        u8 b1 = *((u8 *)board + 31);
        s.tileX = b0;
        s.tileY = b1;
        init_byte_board_pos((M2C_UNK *)s.boardPos, b0, b1);
    }
    byte_board_pos_scale_8((M2C_UNK *)s.partShape, (M2C_UNK *)s.boardPos);
    unitObj = get_unit_world_pos(unitObj, 0);
    s.worldX = *(s32 *)((u8 *)unitObj + 4);
    fx_copy((u8 *)effect + ARTILLERY_EFFECT_VAL0, &s.worldX);
    s.worldY = *(s32 *)((u8 *)unitObj + 8);
    fx_copy((u8 *)effect + ARTILLERY_EFFECT_VAL1, &s.worldY);
    s.halfWidthFp = (s.partShape[4] >> 1) << 12;
    fx_accumulate((M2C_UNK *)&s.accumOut, (s32 *)((u8 *)effect + ARTILLERY_EFFECT_VAL0), &s.halfWidthFp);
    s.worldXCopy = *(s32 *)((u8 *)effect + ARTILLERY_EFFECT_VAL0);
    result = fx_less((s32 *)((u8 *)effect + ARTILLERY_EFFECT_TURN_LIMIT), &s.worldXCopy);
    if (result)
        fx_sub_f32_in_place((M2C_UNK *)&s.angleFast, (s32 *)((u8 *)effect + ARTILLERY_EFFECT_VAL0), ARTILLERY_TURN_SPEED_DEG);
    else
        fx_angle_add_deg(&s.angleFallback, (s32 *)((u8 *)effect + ARTILLERY_EFFECT_VAL0), ARTILLERY_TILT_SPEED_DEG);
    s.tiltShifted = s.partShape[5] << 12;
    fx_add_f32((M2C_UNK *)&s.turnAdj, &s.tiltShifted, ARTILLERY_TURN_SPEED_DEG);
    fx_sub_q12_ptr((M2C_UNK *)&s.tiltOut, (s32 *)((u8 *)effect + ARTILLERY_EFFECT_VAL1), (M2C_UNK *)&s.turnAdj);
}

s32 fx_less(s32 *left, s32 *right) {
    /* Return 1 when the Q12 value at left is less than the one at right, else 0.
       SAME EXECUTION: no byte-identical twin; fx_less_equal and fx_greater_equal
       share this compare-and-return-0-or-1 shape with a different condition code. */
    if ((s32)*left < (s32)*right) {
        return 1;
    }
    return 0;
}

/* Rounds a float angle delta to a Q12 angle and adds it to *angle, storing the
 * new value through both pointers (positive deltas round up, negative down).
 * NOTE (same execution): the float->Q12 rounding prologue is shared byte for byte
 * with fx_sub_f32_reversed, fx_div_f32, fx_sub_f32 and vec2_div_f32; only the final
 * operation (add here) differs. */
void fx_angle_add_deg(s32 *result, s32 *angle, f32 degrees) {
    s32 newAngle;
    f32 q12Delta;

    if (degrees > 0.0f) {
        q12Delta = FX_Q12_ROUND_HALF + degrees * FX_Q12_SCALE;
    } else {
        q12Delta = degrees * FX_Q12_SCALE - FX_Q12_ROUND_HALF;
    }
    newAngle = *angle + (s32)q12Delta;
    *angle = newAngle;
    *result = newAngle;
}

/* Sets an FX object's homing step from a Q12 vector and an integer count: copies
 * the vector's x/y (+4/+8) into the effect's step pair (FX_OBJ_STEP_X/Y) and stores
 * the count in FX_OBJ_STEP_COUNT.
 * NOTE (same execution): effect_set_step_direct in main_CLUSTER_BOMB_EFFECT_SLOT_04.c
 * writes these same +96/+100/+104 fields; effect_set_step_toward_target derives the
 * step from a target instead of copying it. */
void func_0200fb40(void *effect, void *stepVec, s32 stepCount) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 stepY;
    s32 stepX;

    stepX = M2C_FIELD(stepVec, s32 *, 4);
    fx_copy(effect + FX_OBJ_STEP_X, &stepX);
    stepY = M2C_FIELD(stepVec, s32 *, 8);
    fx_copy(effect + FX_OBJ_STEP_Y, &stepY);
    M2C_FIELD(effect, s32 *, FX_OBJ_STEP_COUNT) = stepCount;
}

#pragma scheduling off
u32 artillery_effect_slot_04(void *arg0) {
    /* Same execution as coconut_storm_effect_slot_04 (main_02012988_split.c) and the
       health_boost_trail_star_effect_slot_04 family: per-frame effect update, deferred
       child-spawn tick, child-list pass and a final done-bit return; only the effect-
       specific helpers/data differ. */
    void *func_02010378();
    void func_02010218(s32, s32, f32);
    void func_020102b4(M2C_UNK, s32);
    void fx_mul12_scale_whole_to_result_thunk(void);
    void func_02010320(s32, s32, M2C_UNK);

    char sp[404];
    u8 *self = (u8 *)arg0;
    void *obj;
    s32 tmp;
    s32 cnt;
    s32 count;
    s32 sp_b4;
    void *o;
    void *rng;
    s32 v;
    s32 r5i;
    s32 r8i;
    void *r9;
    void *r7;

    func_0200f958(arg0);

    if (*(s32 *)(self + 104) == -1) goto L_check;

    tmp = *(s32 *)(self + 20);
    *(s32 *)(sp + 176) = tmp;
    *(u8 *)(self + 86) = (u8)(func_0200fac4((s32 *)(self + 96), (s32 *)(sp + 176)) != 0);

    obj = effect_find_by_id(*(s32 *)(self + 104));
    if (obj == 0) goto L_check;

    if (*(u8 *)(self + 108) == 0 && *(u8 *)((u8 *)obj + 266) == 0) {
        return ((u32)(*(u8 *)(self + 64) << 31)) >> 31;
    }

    *(u8 *)(self + 108) = 1;
    grid_widget_set_variant(obj, *(u8 *)(self + 86));

L_check:
    if (((u32)(*(u8 *)(self + 64) << 29) >> 31) != 0) {
        goto L_bbc;
    }

    cnt = *(s32 *)(self + 88);
    *(s32 *)(self + 88) = cnt - 1;
    if (cnt != 0) {
        goto L_bbc;
    }

    sp_b4 = 0;
    *(s32 *)(sp + 172) = sp_b4;
    func_02016a48(48, self + 16, (s32 *)(sp + 172));
    o = ((void *(*)(void))effect_find_by_id)();
    if (o != 0) {
        *(u16 *)((u8 *)o + 52) = 200;
        ((void (*)(void *))(*(void **)((*(void **)o) + 32)))(o);
    }

    rng = func_0208330c();
    v = func_020833e4(rng, &data_02142c88, 361, 2048) + 2048;
    *(s32 *)(sp + 196) = v;

    func_020f27f4(sp + 392, self + 92);
    fx_vec_init(sp + 380);
    fx_vec_init(sp + 368);
    fx_vec_init(sp + 356);

    func_0200f2ac(sp + 332, sp + 392, self + 16);
    func_02010218(sp + 320, sp + 332, 2.0f);

    *(s32 *)(sp + 92) = *(s32 *)(sp + 324);
    func_02004344(sp + 384, (s32 *)(sp + 92));

    *(s32 *)(sp + 96) = *(s32 *)(sp + 328);
    func_02004344(sp + 388, (s32 *)(sp + 96));

    func_0200f150(sp + 308, sp + 392, self + 16);

    *(s32 *)(sp + 84) = *(s32 *)(sp + 312);
    func_02004344(sp + 372, (s32 *)(sp + 84));

    *(s32 *)(sp + 88) = *(s32 *)(sp + 316);
    func_02004344(sp + 376, (s32 *)(sp + 88));

    *(s32 *)(sp + 76) = *(s32 *)(sp + 372);
    func_02004344(sp + 360, (s32 *)(sp + 76));

    *(s32 *)(sp + 80) = *(s32 *)(sp + 376);
    func_02004344(sp + 364, (s32 *)(sp + 80));

    func_020102b4(sp + 184, sp + 368);
    func_02007b60(sp + 180, sp + 184, 16384);

    if (*(s32 *)(sp + 180) > 4096) {
        *(s32 *)(sp + 180) = 4096;
    }

    ((void (*)(s32, s32, s32))fx_mul12_scale_whole_to_result_thunk)((s32)(sp + 168), (s32)(sp + 180), 30);

    {
        s32 r3 = *(s32 *)&data_02142c28;
        s32 r2 = r3 * r3;
        count = (*(s32 *)(sp + 168) >> 12);
        if (count < 7) count = 7;
        if (count > 10) {
            *(s32 *)(self + 88) = 10;
        } else {
            *(s32 *)(self + 88) = count;
        }
        *(s32 *)(sp + 164) = r2 << 12;
    }

    if (func_02008624(sp + 184, sp + 164) == 0) {
        goto L_alloc;
    }

    r5i = *(u8 *)(self + 86);
    {
        s32 t2 = *(s32 *)(sp + 372);
        s32 t6 = *(s32 *)(sp + 376);
        *(s32 *)(sp + 52) = t2;
        func_02004344(sp + 376, (s32 *)(sp + 52));
        *(s32 *)(sp + 56) = t6;
        func_02004344(sp + 372, (s32 *)(sp + 56));
    }

    if (r5i != 0) {
        s32 t2 = *(s32 *)(sp + 376);
        *(s32 *)(sp + 68) = t2;
        func_0200e91c(sp + 72, (s32 *)(sp + 68));
        func_02004344(sp + 376, (s32 *)(sp + 72));
    } else {
        s32 t2 = *(s32 *)(sp + 372);
        *(s32 *)(sp + 60) = t2;
        func_0200e91c(sp + 64, (s32 *)(sp + 60));
        func_02004344(sp + 372, (s32 *)(sp + 64));
    }

    func_02010320(sp + 296, sp + 368, sp + 196);

    *(s32 *)(sp + 32) = *(s32 *)(sp + 300);
    func_0200dc98(sp + 36, (s32 *)(sp + 384), (s32 *)(sp + 32));

    *(s32 *)(sp + 40) = *(s32 *)(sp + 304);
    func_0200dc98(sp + 44, (s32 *)(sp + 388), (s32 *)(sp + 40));

    *(s32 *)(sp + 160) = *(s32 *)(sp + 360);
    func_02004344(sp + 192, (s32 *)(sp + 160));

    *(s32 *)(sp + 156) = *(s32 *)(sp + 364);
    func_02004344(sp + 188, (s32 *)(sp + 156));

    if (*(s32 *)(sp + 192) >= 0) {
        goto L_a04;
    }
    *(s32 *)(sp + 152) = *(s32 *)(sp + 192);
    func_0200e91c(sp + 148, (s32 *)(sp + 152));
    *(s32 *)(sp + 144) = *(s32 *)(sp + 148);
    func_02004344(sp + 192, (s32 *)(sp + 144));

L_a04:
    if (*(s32 *)(sp + 188) >= 0) {
        goto L_a40;
    }
    *(s32 *)(sp + 140) = *(s32 *)(sp + 188);
    func_0200e91c(sp + 136, (s32 *)(sp + 140));
    *(s32 *)(sp + 132) = *(s32 *)(sp + 136);
    func_02004344(sp + 188, (s32 *)(sp + 132));

L_a40:
    *(s32 *)(sp + 128) = *(s32 *)(self + 24);
    r5i = 0;
    if (func_0200fac4((s32 *)(sp + 400), (s32 *)(sp + 128)) != 0) {
        if (*(s32 *)(sp + 188) > 41) {
            func_0200dc08(sp + 124, sp + 192, sp + 188);
            if (*(s32 *)(sp + 124) < 2363) {
                r5i = 1;
            }
        }
    }
    if (r5i == 0) {
        goto L_alloc;
    }

L_aa0:
    func_02010320(sp + 284, sp + 368, sp + 196);
    *(s32 *)(sp + 16) = *(s32 *)(sp + 288);
    func_0200e57c(sp + 20, (s32 *)(sp + 384), (s32 *)(sp + 16));
    *(s32 *)(sp + 24) = *(s32 *)(sp + 292);
    func_0200e57c(sp + 28, (s32 *)(sp + 388), (s32 *)(sp + 24));
L_alloc:
    r5i = effect_alloc(132, &data_02142c88, 417);
    if (r5i == 0) {
        goto L_b5c;
    }

    func_0200f150(sp + 272, sp + 392, self + 16);
    func_0200f150(sp + 260, sp + 380, self + 16);
    *(s32 *)(sp + 120) = 0;
    *(s32 *)(sp + 116) = 0;
    vector2f_init_xy(sp + 248, (s32 *)(sp + 116), (M2C_UNK *)(sp + 120));

    {
        s32 *p2 = (s32 *)(self + 80);
        r7 = ((void *(*)(s32, s32, void *, void *, void *, s32))func_02010378)(r5i, p2[0], sp + 248, sp + 260, sp + 272, count);
    }
    r5i = (s32)r7;

    sprite_set_shade((u8 *)r7 + 12, 31);
    color3_init(sp + 108, 31, 31, 31);
    sprite_set_rgb555((u8 *)r7 + 12, sp + 108);
    *(s32 *)(sp + 104) = 0;
    *(s32 *)(sp + 100) = 0;
    vector2f_init_xy(sp + 236, (s32 *)(sp + 104), (s32 *)(sp + 100));
    sprite_set_pos((u8 *)r7 + 12, sp + 236);
    c_list_push_back(self + 68, r7);

L_bbc:
L_b5c:
    r7 = *(void **)(self + 68);
    if (r7 == 0) {
        goto L_cec;
    }

    r8i = 0;

L_loop_start:
    r9 = *(void **)r7;
    {
        s32 r7_7c = *(s32 *)((u8 *)r7 + 124);
        if (r7_7c >= 4096) goto L_c44;
        func_020105c8((void *)(sp + 212), r7);
        *(s32 *)(sp + 12) = *(s32 *)(sp + 216);
        func_02004344((u8 *)r7 + 80, (s32 *)(sp + 12));
        *(s32 *)(sp + 8) = *(s32 *)(sp + 220);
        func_02004344((u8 *)r7 + 84, (s32 *)(sp + 8));
        *(s32 *)(sp + 0) = *(s32 *)((u8 *)r7 + 128);
        func_0200dc98(sp + 4, (s32 *)((u8 *)r7 + 124), (s32 *)(sp + 0));
        sprite_set_pos((u8 *)r7 + 12, (u8 *)r7 + 76);
        goto L_c4c;
    }

L_c44:
    r8i = 1;
    goto L_c50;

L_c4c:
    r8i = 0;

L_c50:
    func_020f27f4(sp + 200, self + 16);
    func_02015f4c((u8 *)r7 + 12, sp + 200, 50);
    if (r8i == 0) {
        goto L_next;
    }

    fx_pos_init_from_sprite((s32)(sp + 224), (s32)r7);
    func_0200f2ac(sp + 344, self + 16, sp + 224);

L_ce0:
    *(s32 *)(sp + 172) = 0;
    func_02016a48(48, sp + 344, (s32 *)(sp + 172));
    o = ((void *(*)(void))effect_find_by_id)();
    if (o != 0) {
        *(u16 *)((u8 *)o + 52) = 200;
        ((void (*)(void *))(*(void **)((*(void **)o) + 32)))(o);
    }

    func_020efb00(self + 68, r7);
    if (r7 != 0) {
        func_0204ca50(r7);
    }
L_next:
    r7 = r9;
    if (r7 != 0) {
        goto L_loop_start;
    }
    goto L_cec;

L_cec:
    if (((u32)(*(u8 *)(self + 64) << 29) >> 31) != 0) {
        if (*(s32 *)(self + 76) == 0) {
            return 1;
        }
    }
    goto ret_bit0;

ret_bit0:
    return ((u32)(*(u8 *)(self + 64) << 31)) >> 31;
}
/* Divides the Q12 vec2 at src (x/y components at +4/+8) by a float scalar and
 * stores the quotient in dst. The scalar is rounded to Q12 with FX_Q12_SCALE
 * before the per-component fx_div/fx_copy loop.
 * SAME EXECUTION: vec2_div (main_0201684C.c) runs the identical divide loop on a
 * pre-converted Q12 divisor, vec2_scale is the multiply counterpart, and the
 * float->Q12 rounding prologue is shared with fx_angle_add_deg and fx_sub_f32_reversed. */
void vec2_div_f32(s32 dst, s32 src, f32 divisor) {
    M2C_UNK fx_div(M2C_UNK *, s32, s32 *);
    M2C_UNK fx_copy(s32, M2C_UNK *);
    M2C_UNK fx_vec_init();
    s32 divisorFx;
    M2C_UNK quotientX;
    M2C_UNK quotientY;
    f32 scaled;

    fx_vec_init();
    if (divisor > 0.0f) {
        scaled = 0.5f + divisor * FX_Q12_SCALE;
    } else {
        scaled = divisor * FX_Q12_SCALE - 0.5f;
    }
    divisorFx = (s32)scaled;
    fx_div(&quotientX, src + FX_VEC2_X, &divisorFx);
    fx_copy(dst + FX_VEC2_X, &quotientX);
    fx_div(&quotientY, src + FX_VEC2_Y, &divisorFx);
    fx_copy(dst + FX_VEC2_Y, &quotientY);
}

/* Squared length of a fixed-point vec2: multiply each Q12 component at +4/+8
 * by itself with fx_mul12 and sum the two products with fx_add into result.
 * SAME EXECUTION: fixed_vec2_dot (main_0205A6C4.c) is this same multiply-and-add
 * pair when both of its vec2 pointers refer to this one vec2. */
void fx_vec2_length_sq(s32 result, s32 vec) {
    s32 fx_mul12(s32 *, s32, s32);
    s32 fx_add(s32, s32 *, s32 *);
    s32 productX;
    s32 productY;
    s32 xAddr;
    s32 yAddr;

    xAddr = vec + FX_VEC2_X;
    fx_mul12(&productX, xAddr, xAddr);
    yAddr = vec + FX_VEC2_Y;
    fx_mul12(&productY, yAddr, yAddr);
    fx_add(result, &productX, &productY);
}

/* Tail-call stub: forwards its arguments unchanged to fx_mul12_scale_whole_to_result
 * and returns that call's result, so it has the same execution as that function.
 * The compiler emits only `ldr r12, [pc]; bx r12` (an argument-preserving tail call). */
void fx_mul12_scale_whole_to_result_thunk(void) {
    M2C_UNK fx_mul12_scale_whole_to_result();
    fx_mul12_scale_whole_to_result();
}

/* Scale a Q12 value by a whole-number factor: promote the factor to Q12 with
 * FX_Q12_SHIFT, then store fx_mul12_to_result's rounded product through result.
 * NOTE (same execution): fx_mul12_scale_whole_in_place computes the same shifted
 * and rounded product but also writes it back into the value; fx_mul12_to_result
 * multiplies two Q12 pointers without the whole-factor shift. */
M2C_UNK fx_mul12_scale_whole_to_result(s32 *result, s32 *value, s32 wholeFactor) {
    s32 factorFx;
    void fx_mul12_to_result(s32 *, s32 *, s32 *);
    factorFx = wholeFactor << FX_Q12_SHIFT;
    fx_mul12_to_result(result, value, &factorFx);
}

/* Scales the two Q12 components (+4/+8) of the src vec2 by a Q12 factor and
 * stores the products in dst, using a temporary for each component.
 * SAME EXECUTION: vec2_div (main_0201684C.c) uses this identical per-component
 * loop with fx_div instead of fx_mul12; fx_pair_scale_f32 and fx_pair_step_init reuse
 * the loop with their own multiply wrapper. */
void vec2_scale(s32 dst, s32 src, M2C_UNK scaleFx) {
    M2C_UNK fx_vec_init();
    M2C_UNK scaledX;
    M2C_UNK scaledY;

    fx_vec_init();
    fx_mul12(&scaledX, src + FX_VEC2_X, scaleFx);
    fx_copy(dst + FX_VEC2_X, &scaledX);
    fx_mul12(&scaledY, src + FX_VEC2_Y, scaleFx);
    fx_copy(dst + FX_VEC2_Y, &scaledY);
}
