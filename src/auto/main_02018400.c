/* 18 functions from 0x02018400 to 0x020192F8 (main), found by ds-decomp. */
/* Hero/battle-unit object support: creation of the unit's main sprite child
   and item-slot children, per-frame animation/update, and the associated
   class constructors, flag setters and destructors. */
#include "common.h"

#pragma cplusplus on
struct Entity_02018400 {
    virtual void v0();
    virtual void v1();
};

/* Destroy a child object through the second vtable slot. */
static inline void entity_destroy(void *obj) {
    ((Entity_02018400 *)obj)->v1();
}
#pragma cplusplus reset

void *spawn_animation_sprite_construct(void *, s32, s32 *, s32, s32 *);
s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
void **d_list_pop_front(void *);
M2C_UNK board_pos_to_fx(void *, M2C_UNK);

void fx_pair_step_init(s32, s32, M2C_UNK);
/* Likely name: Entity_SetupChildren
   Rebuilds an actor's sprite tree: destroys the old child at +72 and drains the
   child list at +76, constructs a fresh main sprite child, and, for layout
   variants 11/12, appends four item-slot sprites. Note that the main-sprite
   block and each item-slot block run the same sprite-init sequence (tint,
   position and alpha setup). */
void func_02018400(void *actor, s32 cellA, s32 cellB, s32 layout) {
    u8 work[216];
    s32 slotIndex;
    void **childNode;
    void (**vtable)(void *);
    void *mainSprite, *slotSprite;
    extern s32 forrest_spawn_effect_pool;
    extern u32 data_02151198[2], data_0215119c, data_021511a0[3];
    extern void *noop_destructor;
    childNode = (void **)M2C_FIELD(actor, void **, 72);
    if (childNode) {
        if (childNode) {
            vtable = (void (**)(void *))*childNode;
            vtable[1](childNode);
        }
        M2C_FIELD(actor, void **, 72) = 0;
    }
    if (M2C_FIELD(actor, s32 *, 88) != 0)
        do {
            childNode = d_list_pop_front((u8 *)actor + 76);
            if (childNode) {
                vtable = (void (**)(void *))*childNode;
                vtable[1](childNode);
            }
        } while (M2C_FIELD(actor, s32 *, 88) != 0);
    board_pos_to_fx(work + 168, cellA);
    *(s32 *)(work + 16) = *(s32 *)(work + 172);
    fx_copy((s32)((u8 *)actor + 20), (s32 *)(work + 16));
    *(s32 *)(work + 20) = *(s32 *)(work + 176);
    fx_copy((s32)((u8 *)actor + 24), (s32 *)(work + 20));
    *(s32 *)(work + 8) = M2C_FIELD(actor, s32 *, 20);
    fx_copy((s32)((u8 *)actor + 100), (s32 *)(work + 8));
    *(s32 *)(work + 12) = M2C_FIELD(actor, s32 *, 24);
    fx_copy((s32)((u8 *)actor + 104), (s32 *)(work + 12));
    board_pos_to_fx(work + 156, cellB);
    *(s32 *)work = *(s32 *)(work + 160);
    fx_copy((s32)((u8 *)actor + 112), (s32 *)work);
    *(s32 *)(work + 4) = *(s32 *)(work + 164);
    fx_copy((s32)((u8 *)actor + 116), (s32 *)(work + 4));
    *(s32 *)(work + 84) = 0;
    *(s32 *)(work + 80) = 0;
    vector2f_init_xy(work + 204, work + 84, work + 80);
    mainSprite = (void *)effect_alloc(124, &forrest_spawn_effect_pool, 253);
    if (mainSprite) {
        *(s32 *)(work + 76) = 0;
        *(s32 *)(work + 72) = 0;
        vector2f_init_xy(work + 144, work + 72, work + 76);
        vec2_sub(work + 132, (u8 *)actor + 108, (u8 *)actor + 96);
        mainSprite = spawn_animation_sprite_construct(mainSprite, M2C_FIELD(actor, s32 *, 68), (s32 *)(work + 132), 10, (s32 *)(work + 144));
    }
    M2C_FIELD(actor, void **, 72) = mainSprite;
    sprite_set_shade((u8 *)mainSprite + 16, 31);
    color3_init(work + 64, 31, 31, 31);
    sprite_set_rgb555((u8 *)mainSprite + 16, work + 64);
    sprite_set_pos((u8 *)mainSprite + 16, work + 204);
    sprite_set_alpha((u8 *)mainSprite + 16, 0);
    if ((u32)(layout - 11) > 1)
        return;
    *(s32 *)(work + 92) = 0;
    *(s32 *)(work + 60) = 1474560;
    fx_div_by_whole(work + 88, work + 60, 4);
    vec2_sub(work + 192, (u8 *)actor + 108, (u8 *)actor + 96);
    for (slotIndex = 0; slotIndex < 4; slotIndex++) {
        if (!(data_02151198[0] & 1)) {
            data_02151198[1] = 409600;
            register_cleanup(&data_0215119c, &noop_destructor, data_021511a0);
            data_02151198[0] |= 1;
        }
        *(s32 *)(work + 56) = *(s32 *)(work + 92);
        fx_cos(work + 52, work + 56);
        *(s32 *)(work + 48) = *(s32 *)(work + 92);
        fx_sin(work + 44, work + 48);
        vector2f_init_xy(work + 120, work + 52, work + 44);
        *(s32 *)(work + 40) = data_02151198[1];
        vec2_scale(work + 180, work + 120, work + 40);
        slotSprite = (void *)effect_alloc(124, &forrest_spawn_effect_pool, 278);
        if (slotSprite) {
            fx_pos_init_from_entity(work + 108, work + 192);
            fx_pos_init_from_entity(work + 96, work + 180);
            slotSprite = spawn_animation_sprite_construct(slotSprite, M2C_FIELD(actor, s32 *, 68), work + 96, 10, work + 108);
        }
        sprite_set_shade((u8 *)slotSprite + 16, 31);
        color3_init(work + 32, 31, 31, 31);
        sprite_set_rgb555((u8 *)slotSprite + 16, work + 32);
        sprite_set_pos((u8 *)slotSprite + 16, work + 204);
        sprite_set_alpha((u8 *)slotSprite + 16, 0);
        d_list_push_back((u8 *)actor + 76, slotSprite);
        *(s32 *)(work + 28) = *(s32 *)(work + 88);
        fx_accumulate(work + 24, work + 92, work + 28);
    }
}

/* Likely name: Sprite_Construct
   Initializes a sprite/animation object (vtable spawn_animation_sprite_vtable) with an id,
   lifetime counter, position at +92/+96, bounds at +104/+108 and a rotated
   extent at +116/+120. */
void *spawn_animation_sprite_construct(void *sprite, s32 graphicId, s32 *stepSrc, s32 lifetime, s32 *edgeVec) {
    /* Construct a unit's trajectory sprite: install its vtable, clear the embedded
       render state, then set the id, visibility, lifetime, angle and three fx
       vectors (zero position, caller edge, computed step). No byte-identical twin;
       menu_entry_child_init is a near-identical menu-marker constructor. */
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_copy(s32, M2C_UNK *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK spawn_animation_sprite_vtable;
    M2C_UNK zeroVec[3];
    M2C_UNK stepVec[3];
    s32 zeroX, zeroY, zeroVecY, zeroVecX, edgeY, edgeX, stepY, stepX;
    *(M2C_UNK **)sprite = &vtable_d_list_item;
    *(s32 *)((u8 *)sprite + SPAWN_SPRITE_NEXT) = 0;
    *(s32 *)((u8 *)sprite + SPAWN_SPRITE_PREV) = 0;
    *(M2C_UNK **)sprite = &spawn_animation_sprite_vtable;
    mem_fill_words(0, (u8 *)sprite + SPAWN_SPRITE_RENDER, 60);
    fx_vec_init((u8 *)sprite + SPAWN_SPRITE_POS_VEC);
    fx_vec_init((u8 *)sprite + SPAWN_SPRITE_EDGE_VEC);
    fx_vec_init((u8 *)sprite + SPAWN_SPRITE_STEP_VEC);
    *(s32 *)((u8 *)sprite + SPAWN_SPRITE_ID) = graphicId;
    *((u8 *)sprite + SPAWN_SPRITE_VISIBLE) = 0;
    *(s32 *)((u8 *)sprite + SPAWN_SPRITE_ANGLE) = 0;
    zeroX = 0;
    zeroY = 0;
    vector2f_init_xy(zeroVec, &zeroX, &zeroY);
    zeroVecX = zeroVec[1];
    fx_copy((s32)((u8 *)sprite + SPAWN_SPRITE_POS_X), &zeroVecX);
    zeroVecY = zeroVec[2];
    fx_copy((s32)((u8 *)sprite + SPAWN_SPRITE_POS_Y), &zeroVecY);
    edgeX = edgeVec[1];
    fx_copy((s32)((u8 *)sprite + SPAWN_SPRITE_EDGE_X), &edgeX);
    edgeY = edgeVec[2];
    fx_copy((s32)((u8 *)sprite + SPAWN_SPRITE_EDGE_Y), &edgeY);
    *(s32 *)((u8 *)sprite + SPAWN_SPRITE_LIFETIME) = lifetime;
    fx_pair_step_init((s32)stepVec, (s32)stepSrc, lifetime);
    stepX = stepVec[1];
    fx_copy((s32)((u8 *)sprite + SPAWN_SPRITE_STEP_X), &stepX);
    stepY = stepVec[2];
    fx_copy((s32)((u8 *)sprite + SPAWN_SPRITE_STEP_Y), &stepY);
    return sprite;
}

/* Likely name: Vec_SetPair
   Copies a two-component value (from src+4 and src+8, sized by size) into the
   object fields at +4 and +8. */
void fx_pair_step_init(s32 dst, s32 src, M2C_UNK count) {
    /* Compute the per-frame fx step pair from the two components at src+4/src+8
       (divided by count) and store it at dst+4/dst+8.
       NOTE (same execution): fx_pair_scale_f32, vec2_div and vec2_scale are
       byte-identical to this helper. */
    M2C_UNK fx_copy(s32, M2C_UNK *);
    M2C_UNK fx_div_by_whole(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK fx_vec_init();
    M2C_UNK stepX;
    M2C_UNK stepY;

    fx_vec_init();
    fx_div_by_whole(&stepX, src + 4, count);
    fx_copy(dst + 4, &stepX);
    fx_div_by_whole(&stepY, src + 8, count);
    fx_copy(dst + 8, &stepY);
}

/* Per-frame update for the effect's control object (vtable slot 4). It refreshes
 * the main sprite and then every child in the list at +80: recompute/screen-set
 * the position, integrate X and Y by the stored step, add 90 degrees to the
 * angle, wrap a full turn back to zero, and tick the lifetime byte at +76. When
 * the main lifetime expires it destroys children whose own timer ran out and
 * marks +123. Returns 1 when the lifetime is over and no children remain, or
 * when flag bit0 at +64 is set.
 * NOTE: the main-sprite block and each iteration of the child loop have this
 * same execution; they differ only in which sprite they operate on. */
s32 control_update(void *self) {
    M2C_UNK fx_accumulate(M2C_UNK *, void *, s32 *);
    M2C_UNK vec2_add(M2C_UNK *, void *, void *);
    M2C_UNK fx_angle_add_deg(M2C_UNK *, void *, s32);
    M2C_UNK sprite_set_pos(void *, M2C_UNK *);
    M2C_UNK sprite_set_angle_from_fx_degrees(s32, s32);
    M2C_UNK d_list_remove(void *, void *);
    M2C_UNK mainPos[3];
    M2C_UNK childPos[3];
    s32 mainStepX;
    M2C_UNK mainPosX;
    s32 mainStepY;
    M2C_UNK mainPosY;
    M2C_UNK mainAngle;
    s32 childStepX;
    M2C_UNK childPosX;
    unsigned long childStepY;
    M2C_UNK childPosY;
    void *child;
    M2C_UNK childAngle;
    void *mainSprite;
    void *nextChild;
    s32 finished;

    mainSprite = M2C_FIELD(self, void **, 72);
    sprite_set_angle_from_fx_degrees((s32)(mainSprite + 16), (s32)(mainSprite + 84));
    vec2_add(mainPos, mainSprite + 88, mainSprite + 100);
    sprite_set_pos(mainSprite + 16, mainPos);
    mainStepX = M2C_FIELD(mainSprite, s32 *, 116);
    fx_accumulate(&mainPosX, mainSprite + 92, &mainStepX);
    mainStepY = M2C_FIELD(mainSprite, s32 *, 120);
    fx_accumulate(&mainPosY, mainSprite + 96, &mainStepY);
    fx_angle_add_deg(&mainAngle, mainSprite + 84, 1119092736);
    finished = 1;
    if ((s32)M2C_FIELD(mainSprite, s32 *, 84) > FX_ANGLE_FULL_TURN) {
        M2C_FIELD(mainSprite, s32 *, 84) = 0;
    }
    --*(s32 *)((u8 *)mainSprite + 80);
    *(u8 *)((u8 *)mainSprite + 76) = finished;
    finished = (*(s32 *)((u8 *)mainSprite + 80) <= 0);
    if (finished) {
        child = M2C_FIELD(self, void **, 80);
        if (child != NULL) {
            do {
                nextChild = M2C_FIELD(child, void **, 4);
                sprite_set_angle_from_fx_degrees((s32)(child + 16), (s32)(child + 84));
                vec2_add(childPos, child + 88, child + 100);
                sprite_set_pos(child + 16, childPos);
                childStepX = M2C_FIELD(child, s32 *, 116);
                fx_accumulate(&childPosX, child + 92, &childStepX);
                childStepY = M2C_FIELD(child, s32 *, 120);
                fx_accumulate(&childPosY, child + 96, (s32 *)&childStepY);
                fx_angle_add_deg(&childAngle, child + 84, 1119092736);
                if ((s32)M2C_FIELD(child, s32 *, 84) > FX_ANGLE_FULL_TURN) {
                    M2C_FIELD(child, s32 *, 84) = 0;
                }
                --*(s32 *)((u8 *)child + 80);
                *(u8 *)((u8 *)child + 76) = 1;
                if (*(s32 *)((u8 *)child + 80) <= 0) {
                    d_list_remove(self + 76, child);
                    if (child != NULL) {
                        entity_destroy(child);
                    }
                }
                child = nextChild;
            } while (nextChild != NULL);
        }
        M2C_FIELD(self, s8 *, 123) = 1;
    }
    if (((finished) && (M2C_FIELD(self, s32 *, 88) == 0)) || (((u32)(M2C_FIELD(self, u8 *, 64) << 31) >> 31) != 0)) {
        return 1;
    }
    return 0;
}

/* Recomputes the main sprite's and every child sprite's size and screen rect
   from their current graphic entries, then flushes the OAM/GX registers. The
   main-sprite block and each iteration of the child loop run the same layout
   sequence, so those two paths have identical execution. */
void sprite_apply_layout(void *self) {
    void point2d_init(void *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 view[12];
    s16 screenRect[4];
    u8 mainTileSize[8];
    u8 childTileSize[8];
    void *manager;
    void *viewSprite;
    s32 posX, posY;

    u32 mainHeight;
    u32 mainWidth;
    void *mainImage;
    void *mainSprite;
    void *mainEntry;
    void **mainEntryList;

    void *childSprite;
    u32 childHeight;
    u32 childWidth;
    void *childImage;
    void *childEntry;
    void **childEntryList;

    point2d_init(screenRect);
    manager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(self, manager))
        return;
    if (!is_world_point_visible((u8 *)self + 16, screenRect))
        return;
    palette_ref_init(view, manager);
    viewSprite = M2C_FIELD(M2C_FIELD(view, void **, 8), void **, 56);
    palette_ref_drop(view);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)manager + 16, viewSprite);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)GX_FIFO_454 = 0;
    posX = screenRect[2];
    posY = screenRect[3];
    *(volatile u32 *)67110000 = posX << 12;
    *(volatile u32 *)67110000 = posY << 12;
    *(volatile u32 *)67110000 = 0;

    mainSprite = M2C_FIELD(self, void **, 72);
    if (mainSprite && M2C_FIELD(mainSprite, u8 *, 76) && (mainEntryList = M2C_FIELD(mainSprite, void ***, 12)) && (mainEntry = *mainEntryList)) {
        sprite_configure_render((u8 *)mainSprite + 16, mainEntry, 0);
        mainImage = *(void **)mainEntry;
        mainWidth = M2C_FIELD(mainImage, u16 *, 4);
        mainHeight = M2C_FIELD(mainImage, u16 *, 6);
        if (mainWidth > 8)
            mainWidth = (u16)(mainWidth - 1);
        if (mainHeight > 8)
            mainHeight = (u16)(mainHeight - 1);
        init_byte_board_pos(mainTileSize, mainWidth & 255, mainHeight & 255);
        sprite_set_size_from_byte_pos((u8 *)mainSprite + 16, mainTileSize);
        M2C_FIELD(mainSprite, s32 *, 44) = M2C_FIELD(mainImage, s16 *, 0) << 12;
        M2C_FIELD(mainSprite, s32 *, 48) = M2C_FIELD(mainImage, s16 *, 2) << 12;
        M2C_FIELD(mainSprite, s32 *, 52) = (M2C_FIELD(mainImage, s16 *, 0) + mainWidth) << 12;
        M2C_FIELD(mainSprite, s32 *, 56) = (M2C_FIELD(mainImage, s16 *, 2) + mainHeight) << 12;
        M2C_FIELD(mainSprite, u16 *, 40) = M2C_FIELD(mainEntry, u8 *, 15);
        *(volatile u32 *)GX_FIFO_444 = 0;
        sprite_submit_state_single((u8 *)mainSprite + 16);
        *(volatile u32 *)GX_FIFO_448 = 1;
    }

    childSprite = M2C_FIELD(self, void **, 80);
    while (childSprite != NULL) {
        if (M2C_FIELD(childSprite, u8 *, 76) && (childEntryList = M2C_FIELD(childSprite, void ***, 12)) && (childEntry = *childEntryList)) {
            sprite_configure_render((u8 *)childSprite + 16, childEntry, 0);
            childImage = *(void **)childEntry;
            childWidth = M2C_FIELD(childImage, u16 *, 4);
            childHeight = M2C_FIELD(childImage, u16 *, 6);
            if (childWidth > 8)
                childWidth = (u16)(childWidth - 1);
            if (childHeight > 8)
                childHeight = (u16)(childHeight - 1);
            init_byte_board_pos(childTileSize, childWidth & 255, childHeight & 255);
            sprite_set_size_from_byte_pos((u8 *)childSprite + 16, childTileSize);
            M2C_FIELD(childSprite, s32 *, 44) = M2C_FIELD(childImage, s16 *, 0) << 12;
            M2C_FIELD(childSprite, s32 *, 48) = M2C_FIELD(childImage, s16 *, 2) << 12;
            M2C_FIELD(childSprite, s32 *, 52) = (M2C_FIELD(childImage, s16 *, 0) + childWidth) << 12;
            M2C_FIELD(childSprite, s32 *, 56) = (M2C_FIELD(childImage, s16 *, 2) + childHeight) << 12;
            M2C_FIELD(childSprite, u16 *, 40) = M2C_FIELD(childEntry, u8 *, 15);
            *(volatile u32 *)GX_FIFO_444 = 0;
            sprite_submit_state_single((u8 *)childSprite + 16);
            *(volatile u32 *)GX_FIFO_448 = 1;
        }
        childSprite = M2C_FIELD(childSprite, void **, 4);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/* Base-initialize a forrest-spawn control object: install the d-list, base and
 * forrest vtables in turn, clear the list links and owner, zero the two position
 * vectors, board position and child handle, then set up the child sprite d-list
 * and the two trailing fx vectors.
 * NOTE (same execution): fire_ball_effect_init_base, crab_swarm_effect_init_base
 * and func_0201de64 run this identical vtable/list/vector skeleton with their own
 * vtables and offsets. */
s32 forrest_spawn_effect_init_base(s32 control, M2C_UNK owner) {
    void d_list_init(void *);
    M2C_UNK fx_vec_init();
    void point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK forrest_spawn_effect_vtable;

    M2C_FIELD(control, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(control, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(control, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(control, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(control, M2C_UNK *, FX_OBJ_KIND) = owner;
    fx_vec_init((void *)(control + FREEZE_EFFECT_POS0));
    fx_vec_init((void *)(control + FREEZE_EFFECT_POS1));
    point2d_init((void *)(control + FREEZE_EFFECT_BOARD_POS));
    M2C_FIELD(control, M2C_UNK **, 0) = &forrest_spawn_effect_vtable;
    M2C_FIELD(control, s32 *, FREEZE_EFFECT_CHILD_OBJ) = 0;
    d_list_init((void *)(control + FORREST_EFFECT_SPRITE_LIST));
    fx_vec_init((void *)(control + FORREST_CTRL_VEC_A));
    fx_vec_init((void *)(control + FORREST_CTRL_VEC_B));
    return control;
}

void forrest_spawn_base_create(M2C_UNK owner) {
    M2C_UNK forrest_spawn_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK forrest_spawn_effect_pool;
    s32 effect;

    /* Allocate a forrest-spawn control object from the pool and base-initialize it
       with the caller's owner; do nothing if the allocation fails.
       SAME EXECUTION: fire_ball_base_create, monkey_swarm_base_create and
       spell_icons_mining_effect_base_create run the same allocate / null-guard /
       constructor stream with other sizes, pools and initializers. */
    effect = effect_alloc(FORREST_SPAWN_EFFECT_SIZE, &forrest_spawn_effect_pool, FORREST_SPAWN_BASE_ALLOC_ID);
    if (effect == 0) {
        return;
    }
    forrest_spawn_effect_init_base(effect, owner);
}

/* Vtable slot 00 of spawn_animation_sprite_vtable: the default (no-op) virtual
 * method of a battle unit's spawned trajectory sprite; there is nothing to tear
 * down or update here, but the slot must exist to keep the class's vtable layout.
 * SAME EXECUTION as every other empty vtable stub (crab_swarm_animation_slot_00,
 * fire_ball_animation_slot_00, draw_box_effect_noop_slot_03,
 * sim_combat_hold_position_entity_command_slot_05): just `bx lr`. */
void spawn_animation_slot_00(void) {
}

/* Set EFFECT_FLAG_DONE in the effect's EffectDrawFlags byte, forcing the frame
 * updater to retire it on the next pass. NOTE (same execution): byte-identical to
 * freeze_effect_mark_done and to the other *_effect_slot_09 setters
 * (generic_explosion, thunder_hammer, roar, jiggle, flash, earth_quake, draw_box,
 * bridge_construction, arrow_high_light) - all raise bit 0 of the +64 flag byte. */
void forrest_spawn_effect_mark_done(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_FLAGS) = (u8)((M2C_FIELD(effect, u8 *, EFFECT_FLAGS) & ~EFFECT_FLAG_DONE) | EFFECT_FLAG_DONE);
}

/* Vtable slot 08 for the forrest-spawn effect: raise EFFECT_FLAG_ACTIVE (bit 1)
 * in the effect's shared FORREST_EFFECT_FLAGS draw-flag byte at +64 so it is drawn.
 * NOTE (same execution): arrow_volley_effect_slot_08, artillery_effect_slot_08,
 * e_attack_effect_slot_08, bridge_construction_effect_slot_08 and the other
 * *_effect_slot_08 setters raise this same flag with the same load/orr/store
 * sequence on their own objects; slot_09 raises EFFECT_FLAG_STATE instead. */
void forrest_spawn_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, FORREST_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, FORREST_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Freeze-effect constructor: clear the base effect fields, set up both position
 * vectors, the board position and draw flags, take a unique effect id, copy the
 * caller's transform, two flag bytes and value, then allocate the child object
 * and attach a child sprite.
 * NOTE (same execution): bridge_construction_effect_init, artillery_cleanup_effect_init,
 * fire_ball_effect_init, lightning_bolt_effect_init, generic_explosion_effect_init, thunder_hammer_effect_init,
 * forrest_spawn_effect_init, space_laser_effect_init and arrow_volley_effect_init build the same
 * shared effect layout with other vtables, payload sizes and spawn kinds. */
s32 freeze_effect_init(s32 effect, s32 origin, s32 params, s32 *value) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, freeze_effect_vtable, g_freeze_effect_pool;
    extern s32 g_effect_slot_id_next;
    void d_list_init(void *);
    s32 copiedValue, pos2Y, pos2X, pos1Y, pos1X, originY, originX;
    void *object = (void *)effect;
    s32 *originVec = (s32 *)origin;
    u8 *paramBytes = (u8 *)params;
    M2C_FIELD(object, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(object, s32 *, 4) = 0;
    M2C_FIELD(object, s32 *, 8) = 0;
    M2C_FIELD(object, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(object, s32 *, 12) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)object + FREEZE_EFFECT_POS0, &pos1X, &pos1Y);
    M2C_FIELD(object, s32 *, 28) = 0;
    M2C_FIELD(object, s32 *, 32) = 0;
    pos2X = 0;
    pos2Y = 0;
    vector2f_init_xy((u8 *)object + FREEZE_EFFECT_POS1, &pos2X, &pos2Y);
    M2C_FIELD(object, u16 *, 52) = 0;
    make_board_pos((u8 *)object + FREEZE_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(object, u8 *, FREEZE_EFFECT_FLAGS) &= ~1;
    M2C_FIELD(object, u8 *, FREEZE_EFFECT_FLAGS) &= ~2;
    M2C_FIELD(object, u8 *, FREEZE_EFFECT_FLAGS) &= ~4;
    M2C_FIELD(object, u8 *, FREEZE_EFFECT_FLAGS) &= ~8;
    M2C_FIELD(object, s32 *, FREEZE_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(object, M2C_UNK **, 0) = &freeze_effect_vtable;
    d_list_init((u8 *)object + FREEZE_EFFECT_CHILD_LIST);
    originX = originVec[1];
    fx_copy((u8 *)object + FREEZE_EFFECT_VAL0, &originX);
    originY = originVec[2];
    fx_copy((u8 *)object + FREEZE_EFFECT_VAL1, &originY);
    M2C_FIELD(object, u8 *, FREEZE_EFFECT_PARAM0) = paramBytes[0];
    M2C_FIELD(object, u8 *, FREEZE_EFFECT_PARAM1) = paramBytes[1];
    copiedValue = *value;
    fx_copy((u8 *)object + FREEZE_EFFECT_SOURCE_VAL, &copiedValue);
    M2C_FIELD(object, s32 *, FREEZE_EFFECT_LINKED_ID) = 0;
    M2C_FIELD(object, s32 *, FREEZE_EFFECT_CHILD_OBJ) = effect_alloc(4, &g_freeze_effect_pool, 143);
    freeze_effect_add_child_sprite(object);
    return effect;
}

/* Likely name: Actor_Unlink
   Destructor-side cleanup: frees the +68 allocation if present, destroys all
   children in the +72 list and reinitializes that list. */
void *freeze_effect_slot_00(void *effect) {
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK freeze_effect_vtable;
    void **child;
    void (**destroy)(void *);

    /* Vtable slot 00: reinstall the freeze-effect vtable, free the cached child
       object at +68, then virtually destroy (slot 1) and drain every node of the
       front-to-back child d-list at +72 until its count at +84 is zero, and clear
       the list. SAME EXECUTION: fire_ball_effect_slot_00, forrest_spawn_effect_slot_00
       and lightning_bolt_effect_slot_00 run this exact teardown with their own
       vtables and offsets; the matching slot_01 destructors add a final effect_free. */
    M2C_FIELD(effect, M2C_UNK **, FREEZE_EFFECT_VTABLE) = &freeze_effect_vtable;
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_COUNT) != 0) {
        do {
            child = d_list_pop_front(effect + FREEZE_EFFECT_CHILD_LIST);
            if (child != NULL) {
                destroy = (void (**)(void *))*child;
                destroy[1](child);
            }
        } while (M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_COUNT) != 0);
    }
    d_list_destructor(effect + FREEZE_EFFECT_CHILD_LIST);
    return effect;
}

/* Likely name: Actor_Delete
   Deleting-destructor wrapper: frees the object memory. */
s32 freeze_animation_slot_01(s32 self) {
    M2C_UNK effect_free();
    /* Deleting destructor (vtable slot 01): release the animation object with
     * effect_free and hand back the same pointer. Same execution as
     * unit_container_effect_delete, movie_vram_transfer_slot_01 and
     * cxxabiv1_vmi_class_type_info_slot_00 (each frees through its own allocator). */
    effect_free();
    return self;
}

/* Full destructor for a freeze effect: reinstall its vtable, free the +68 child
   allocation, destroy every child in the +72 list, reinitialize that list, then
   free the effect itself. NOTE (same execution): fire_ball_effect_slot_01,
   generic_explosion_effect_slot_01 and lightning_bolt_effect_destroy run this
   identical destructor (same offsets, d_list_pop_front and effect_free calls);
   only the vtable installed at +0 differs. */
void *freeze_effect_destroy(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void **d_list_pop_front(void *);
    extern M2C_UNK freeze_effect_vtable;
    void **childNode;
    void (**childVtable)(void *);

    M2C_FIELD(effect, M2C_UNK **, 0) = &freeze_effect_vtable;
    if (M2C_FIELD(effect, s32 *, 68) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, 84) != 0) {
        do {
            childNode = d_list_pop_front(effect + 72);
            if (childNode != NULL) {
                childVtable = (void (**)(void *))*childNode;
                childVtable[1](childNode);
            }
        } while (M2C_FIELD(effect, s32 *, 84) != 0);
    }
    d_list_destructor(effect + 72);
    effect_free(effect);
    return effect;
}

/* Effect kind 49's setup handler: allocate a 96-byte freeze effect from
 * g_freeze_effect_pool and construct it from the caller's transform, two flag
 * bytes and value. SAME EXECUTION: fire_ball_effect_create and the other effect
 * spawn callbacks allocate a pool slot, copy *valuePtr into a temporary and
 * forward it to the matching *_effect_init. */
void freeze_effect_create(M2C_UNK origin, M2C_UNK params, s32 *valuePtr) {
    M2C_UNK freeze_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_freeze_effect_pool;
    s32 copiedValue;
    s32 effect;

    effect = effect_alloc(FREEZE_EFFECT_SIZE, &g_freeze_effect_pool, FREEZE_EFFECT_ALLOC_ID);
    if (effect == 0) {
        return;
    }
    copiedValue = *valuePtr;
    freeze_effect_init(effect, origin, params, &copiedValue);
}

/* Builds the freeze effect's child sprites: picks a widget-animation table from
 * the queried unit's category (6 selects the alternate graphic), stores it at +68,
 * then gives each child of the +76 list that table as its +72 back-pointer and a
 * sized animated quad. No byte-identical twin; menu_entry_setup_children,
 * upgrade_effect_slot_02 and artillery_effect_slot_02 run the same per-child
 * quad/extent setup, differing only in the graphic id, field offsets and last
 * (alpha) argument. */
void freeze_effect_slot_02(void *self) {
    M2C_UNK sprite_init_quad_descriptor(void *, void *, void *, s8, u16, s32, u8, u8, u8);
    M2C_UNK sprite_configure_render(void *, void **, M2C_UNK);
    void *get_entity_at_queried_pos(s32);
    void **get_widget_anim(s32, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    u8 quad[12];
    u8 extent[8];
    s32 extentY;
    s32 extentX;
    void *child;
    void **spriteList;
    void *texture;
    s32 animId;
    void *queried;
    queried = get_entity_at_queried_pos((u8 *)self + 88);
    if (queried && M2C_FIELD(M2C_FIELD(M2C_FIELD(queried, void **, SIM_ENT_UNIT_INFO), void **, SIM_ENT_UNIT_INFO_DETAIL), u8 *, SIM_ENT_UNIT_CATEGORY) == FREEZE_QUERY_CATEGORY_ALT)
        animId = FREEZE_GRAPHIC_ALT;
    else
        animId = FREEZE_GRAPHIC_BASE;
    *M2C_FIELD(self, void ***, 68) = get_widget_anim(animId, 0);
    child = M2C_FIELD(self, void **, 76);
    if (!child)
        return;
    do {
        spriteList = M2C_FIELD(self, void ***, 68);
        M2C_FIELD(child, void ***, 72) = spriteList;
        if (spriteList) {
            sprite_configure_render((u8 *)child + 12, *(void **)M2C_FIELD(child, void ***, 72), 0);
            texture = *(void **)*spriteList;
            extentX = 0;
            extentY = 0;
            vector2f_init_xy((M2C_UNK *)quad, &extentX, &extentY);
            init_byte_board_pos((M2C_UNK *)extent, (u8)M2C_FIELD(texture, u16 *, 4), (u8)M2C_FIELD(texture, u16 *, 6));
            sprite_init_quad_descriptor((u8 *)child + 12, quad, extent, 31, 0, (s32)*spriteList, 0, 0, 30);
        }
        child = M2C_FIELD(child, void **, 4);
    } while (child);
}

void freeze_effect_slot_03(void *effect) {
    void *sprite;

    /* Vtable slot 03: undo slot_02 by clearing the widget-anim table handle at
     * +68 and every child's +72 back-pointer, walking the +76 d-list through each
     * node's +4 next link. The effect block is left alive (slots 00/01 tear it
     * down). NOTE (same execution): upgrade_effect_slot_03,
     * e_attack_effect_slot_03 and bridge_construction_effect_slot_03 clear the
     * same handle/back-pointer fields with their own offsets;
     * forrest_spawn_effect_slot_03 runs the same handle/list walk. */
    *M2C_FIELD(effect, s32 **, FREEZE_EFFECT_ANIM_TABLE) = 0;
    sprite = M2C_FIELD(effect, void **, FREEZE_EFFECT_SPRITE_LIST);
    if (sprite == NULL) {
        return;
    }
    do {
        M2C_FIELD(sprite, s32 *, FREEZE_SPRITE_ANIM_TABLE) = 0;
        sprite = M2C_FIELD(sprite, void **, FREEZE_SPRITE_NEXT);
    } while (sprite != NULL);
}

/* Allocates the freeze effect's 84-byte child sprite from g_freeze_effect_pool,
 * installs its d-list node and then freeze animation vtables, copies the parent's
 * child-object handle into the child, zeroes its counters, tints it white at alpha
 * 30 and appends it to the parent's child list.
 * SAME EXECUTION: generic_explosion_effect_spawn_child_sprite runs the same build
 * / tint / list-append sequence with a different size, vtable, render offset and
 * counter fields. */
s32 freeze_effect_add_child_sprite(void *effect) {
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK freeze_animation_vtable;
    extern M2C_UNK g_freeze_effect_pool;
    s32 whiteColor[2];
    void *child;
    s32 parentHandle;

    child = effect_alloc(FREEZE_EFFECT_SPAWN_SIZE, &g_freeze_effect_pool, FREEZE_EFFECT_SPAWN_ID);
    if (child != NULL) {
        parentHandle = M2C_FIELD(effect, s32 *, FREEZE_EFFECT_CHILD_OBJ);
        M2C_FIELD(child, s32 *, 0) = &vtable_d_list_item;
        M2C_FIELD(child, s32 *, 4) = 0;
        M2C_FIELD(child, s32 *, 8) = 0;
        M2C_FIELD(child, s32 *, 0) = &freeze_animation_vtable;
        mem_fill_words(0, (u8 *)child + FREEZE_SPRITE_RENDER, 60);
        M2C_FIELD(child, s32 *, FREEZE_SPRITE_ANIM_TABLE) = parentHandle;
        M2C_FIELD(child, u8 *, FREEZE_SPRITE_U8_80) = 0;
        M2C_FIELD(child, s32 *, FREEZE_SPRITE_U32_76) = 0;
    }
    sprite_set_shade((u8 *)child + FREEZE_SPRITE_RENDER, 31);
    color3_init(whiteColor, 31, 31, 31);
    sprite_set_rgb555((u8 *)child + FREEZE_SPRITE_RENDER, whiteColor);
    sprite_set_alpha((u8 *)child + FREEZE_SPRITE_RENDER, 30);
    d_list_push_back((u8 *)effect + FREEZE_EFFECT_CHILD_LIST, child);
}
