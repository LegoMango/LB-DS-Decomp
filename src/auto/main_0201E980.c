/* 19 functions from 0x0201E148 to 0x0201F140 (main), found by ds-decomp. */
#include "common.h"
void *effect_find_by_id(s32);

extern void *g_game_state_root;
extern u8 g_sprite_upload_buffer[152];

#pragma scheduling off
/*
 * Draws the roar effect: projects the effect's world position to screen space,
 * uploads the shared sprite atlas/palette and programs the geometry-engine
 * registers at 0x04000440..0x04000458, then walks the child list at +76 and
 * rebuilds each child's OAM rectangle from its sprite header (clamping width
 * and height to at most 8) before submitting it.
 *
 * Same execution as the sibling effect drawers fire_ball_effect_slot_05,
 * e_attack_effect_slot_05, lightning_bolt_effect_slot_05 and
 * coconut_storm_effect_slot_05: identical draw pipeline, only the effect
 * constants and entity field offsets differ.
 */
void roar_effect_slot_05(void *arg0) {
    u8 rotMatrix[36];
    u8 atlasInfo[12];
    s16 screenBounds[4];
    s32 sinVal, cosVal, angleSin, angleCos;
    u8 oamRect[8];
    void *spriteManager, *child;
    u32 height, width;
    void *spriteData, *spriteEntry, *atlasPtr;
    void **spriteList;
    volatile u32 *gxFifo, *gxOrigin, *gxCtrl;
    point2d_init(screenBounds);
    if (!is_world_point_visible((u8 *)arg0 + 16, screenBounds)) return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (spriteManager == NULL) return;
    palette_ref_init(atlasInfo, spriteManager);
    atlasPtr = M2C_FIELD(M2C_FIELD(atlasInfo, void **, 8), void **, 56);
    palette_ref_drop(atlasInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, atlasPtr);
    gxFifo = (volatile u32 *)67109952;
    gxFifo[0] = 1;
    gxFifo[1] = 0;
    gx_emit_flags_set(15);
    gxOrigin = (volatile u32 *)67109972;
    gxOrigin[0] = 0;
    {
        s32 xs = screenBounds[2] << 12;
        s32 ys = screenBounds[3] << 12;
        gxOrigin[7] = xs;
        gxOrigin[7] = ys;
        gxOrigin[7] = 0;
    }
    angleSin = M2C_FIELD(arg0, s32 *, 28);
    fx_sin(&sinVal, &angleSin);
    angleCos = M2C_FIELD(arg0, s32 *, 28);
    fx_cos(&cosVal, &angleCos);
    func_0210937c(rotMatrix, sinVal, cosVal);
    gx_mult_mtx33(rotMatrix);
    child = M2C_FIELD(arg0, void **, 76);
    if (child != NULL) {
        gxCtrl = (volatile u32 *)67109956;
        do {
            if (M2C_FIELD(child, u8 *, 88) && M2C_FIELD(child, s32 *, 84) >= 0 && (spriteList = M2C_FIELD(child, void ***, 12)) != NULL && *spriteList != 0) {
                spriteEntry = (void *)spriteList[M2C_FIELD(child, s32 *, 84)];
                sprite_configure_render((u8 *)child + 16, spriteEntry, 0);
                spriteData = *(void **)spriteEntry;
                width = M2C_FIELD(spriteData, u16 *, 4);
                height = M2C_FIELD(spriteData, u16 *, 6);
                if (width > 8) width = (u16)(width - 1);
                if (height > 8) height = (u16)(height - 1);
                init_byte_board_pos(oamRect, (u8)(width & 255), (u8)(height & 255));
                sprite_set_size_from_byte_pos((u8 *)child + 16, oamRect);
                M2C_FIELD(child, s32 *, 44) = M2C_FIELD(spriteData, s16 *, 0) << 12;
                M2C_FIELD(child, s32 *, 48) = M2C_FIELD(spriteData, s16 *, 2) << 12;
                M2C_FIELD(child, s32 *, 52) = (M2C_FIELD(spriteData, s16 *, 0) + width) << 12;
                M2C_FIELD(child, s32 *, 56) = (M2C_FIELD(spriteData, s16 *, 2) + height) << 12;
                M2C_FIELD(child, u16 *, 40) = M2C_FIELD(spriteEntry, u8 *, 15);
                gxCtrl[0] = 0;
                sprite_submit_state_single((u8 *)child + 16);
                gxCtrl[1] = 1;
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    }
    *(volatile u32 *)67109960 = 1;
}
#pragma scheduling on
M2C_UNK roar_effect_construct(s32 effectAddr, M2C_UNK parent) {
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK roar_effect_vtable;
    void *effect = (void *)effectAddr;

    /* Base constructor for a roar effect: install the d-list-item, base-effect and
     * roar class vtables in turn, clear the list links, store the parent back-pointer,
     * initialise the two fixed-point vectors and the board cursor, clear the fx
     * handle and set up the child list.
     * SAME EXECUTION: space_laser_effect_init_base (space laser), func_020197d4 (freeze) and
     * generic_explosion_effect_init_base run the same body with a different class vtable. */
    M2C_FIELD(effect, M2C_UNK **, ROAR_EFFECT_VTABLE) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, ROAR_EFFECT_VTABLE) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = parent;
    fx_vec_init((u8 *)effect + ROAR_EFFECT_POS0);
    fx_vec_init((u8 *)effect + ROAR_EFFECT_POS1);
    point2d_init((u8 *)effect + ROAR_EFFECT_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, ROAR_EFFECT_VTABLE) = &roar_effect_vtable;
    M2C_FIELD(effect, s32 *, ROAR_EFFECT_FX_HANDLE) = 0;
    d_list_init((u8 *)effect + ROAR_EFFECT_CHILD_LIST);
    return effectAddr;
}

void roar_effect_base_create(M2C_UNK owner) {
    M2C_UNK roar_effect_construct(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK roar_effect_pool;
    s32 effect;

    /* Base-create callback registered for the roar effect kind (7): allocate a
     * ROAR_EFFECT_ALLOC_SIZE-byte block from roar_effect_pool and build its base
     * skeleton for the caller's owner/back-pointer, doing nothing if the arena
     * is full. NOTE (same execution): menu_entry_alt_base_create,
     * menu_entry_base_create, build_construction_effect_base_create,
     * upgrade_effect_base_create and resource_collected_sim_event_create run this same effect_alloc /
     * null-guard / construct instruction stream with other sizes, pools, ids and
     * constructor callees. */
    effect = effect_alloc(ROAR_EFFECT_ALLOC_SIZE, &roar_effect_pool, ROAR_EFFECT_BASE_CREATE_ID);
    if (effect == 0) {
        return;
    }
    roar_effect_construct(effect, owner);
}

/* Vtable slot 00 of the roar animation: the intentionally empty base-object
 * destructor. It tears down and updates nothing; the deleting destructor in
 * slot 01 does the actual cleanup, and the slot exists only to keep the vtable
 * layout intact.
 * SAME EXECUTION as every other empty vtable stub (fire_ball_animation_slot_00,
 * crab_swarm_animation_slot_00, freeze_animation_slot_00, spawn_animation_slot_00,
 * effect_slot_00): just `bx lr`. */
void roar_animation_slot_00(void) {
}

/* Vtable slot 09 of the roar effect: raise bit 0 (the shared active flag) of the
 * effect's status flag byte at +64, leaving the other flag bits untouched.
 * NOTE (same execution): thunder_hammer_effect_slot_09, jiggle_effect_slot_09,
 * generic_explosion_effect_slot_09 and earth_quake_effect_slot_09 run this same
 * ldrb/bic/orr/strb sequence on their own effect objects. */
void roar_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8) ((M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) & ~EFFECT_STATUS_ACTIVE) | EFFECT_STATUS_ACTIVE);
}

/* Vtable slot 08 of the roar effect: raise bit 1 (EFFECT_STATUS_FLAG_SLOT_08)
 * in the effect's shared status flag byte at +64 so the effect is drawn.
 * NOTE (same execution): earth_quake_effect_slot_08, cluster_bomb_effect_slot_08
 * and victory_effect_slot_08 run this identical ldrb/orr/strb sequence on their
 * own effect objects. */
void roar_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8) (M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_08);
}

/*
 * Initialises a space-laser / arrow-highlight effect object: installs the
 * space-laser vtable, zeroes both fixed-point coordinate pairs and the board
 * cursor, clears the draw flags, assigns a fresh slot id, sets up the child
 * list and copies the spawn parameters in.
 *
 * Same execution as roar_effect_init, coconut_storm_effect_init,
 * artillery_effect_init, upgrade_effect_init, crab_swarm_effect_init,
 * monkey_swarm_effect_init, arrow_volley_effect_init, health_boost_trail_star_effect_init
 * and victory_effect_init:
 * only the vtable, payload size and spawn id differ.
 */
M2C_UNK space_laser_effect_init(s32 effectAddr, M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, space_laser_effect_vtable, space_laser_effect_pool;
    extern s32 g_effect_slot_id_next;
    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    M2C_UNK d_list_init(void *);
    void fx_copy(void *, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void func_0201f218(void *);
    s32 fxVal2, pos1Y, pos1X, pos0Y, pos0X, fxVal1, fxVal0;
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
    vector2f_init_xy((u8 *)effect + SPACE_LASER_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((u8 *)effect + SPACE_LASER_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + SPACE_LASER_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &space_laser_effect_vtable;
    d_list_init((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST);
    fxVal0 = src[1];
    fx_copy((u8 *)effect + SPACE_LASER_EFFECT_VAL0, &fxVal0);
    fxVal1 = src[2];
    fx_copy((u8 *)effect + SPACE_LASER_EFFECT_VAL1, &fxVal1);
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_PARAM0) = bytes[0];
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_PARAM1) = bytes[1];
    fxVal2 = *valuePtr;
    fx_copy((u8 *)effect + SPACE_LASER_EFFECT_VAL2, &fxVal2);
    M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_EXTRA_CHILD) = 0;
    M2C_FIELD(effect, s32 *, 96) = 70;
    M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_FX_HANDLE) = effect_alloc(32, &space_laser_effect_pool, 191);
    func_0201f218(effect);
    return effectAddr;
}

/*
 * Space-laser effect destructor (vtable slot 00): restore the class vtable,
 * free the sprite-animation table at SPACE_LASER_EFFECT_FX_HANDLE, drain the
 * child sprite d_list at +72 through each node's destroy method and destroy the
 * extra sprite node at SPACE_LASER_EFFECT_EXTRA_CHILD before releasing the list
 * head.  The payload handle is left in r0 by the preceding check, so
 * effect_free() is called without an explicit argument.
 * Same execution as space_laser_effect_slot_01 (which additionally frees the
 * effect itself) and roar_effect_slot_00 (which pops from the front and releases
 * its linked effect through EFFECT_VTABLE_DESTROY); the other effects' slot_00
 * destructors share the same skeleton.
 */
void *space_laser_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void *d_list_pop_back(void *);
    extern M2C_UNK space_laser_effect_vtable;
    void *child;
    void *extraChild;

    M2C_FIELD(effect, M2C_UNK **, SPACE_LASER_EFFECT_VTABLE) = &space_laser_effect_vtable;
    if (M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_back((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST);
            if (child != NULL) {
                (*(void (**)(void *))(*(s32 *)child + 4))(child);
            }
        } while (M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    extraChild = M2C_FIELD(effect, void **, SPACE_LASER_EFFECT_EXTRA_CHILD);
    if (extraChild != NULL) {
        (*(void (**)(void *))(*(s32 *)extraChild + 4))(extraChild);
    }
    d_list_destructor((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST);
    return effect;
}

/* Deleting-destructor vtable slot 01 for the laser-beam animation: free the effect
 * and return the same handle. The incoming pointer stays in r0 while it is saved to
 * r4 for the return, so the argument-less effect_free() consumes it implicitly.
 * NOTE (same execution): explosion_animation_slot_01, star_trail_animation_slot_01,
 * unit_container_effect_delete, movie_vram_transfer_slot_01 and
 * cxxabiv1_vmi_class_type_info_slot_00 emit the same mov r4,r0 / bl effect_free /
 * mov r0,r4 stream. */
s32 laser_beam_animation_slot_01(s32 effect) {
    M2C_UNK effect_free();
    effect_free();
    return effect;
}

/*
 * Space-laser effect destructor (vtable slot 01): restore the class vtable,
 * free the sprite-animation table at SPACE_LASER_EFFECT_FX_HANDLE, drain the
 * child sprite d_list at +72 through each node's destroy method, destroy the
 * extra sprite node at SPACE_LASER_EFFECT_EXTRA_CHILD, release the list head
 * and free the effect itself.  The payload handle is left in r0 by the
 * preceding check, so effect_free() is called without an explicit argument.
 * Same execution as space_laser_effect_slot_00 (which omits the final
 * effect_free) and roar_effect_slot_01 (which pops from the front and releases
 * its linked effect through EFFECT_VTABLE_DESTROY); roar_effect_slot_00 and the
 * other effects' slot_01 destructors share the same skeleton.
 */
void *space_laser_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    M2C_UNK d_list_destructor(void *);
    void *d_list_pop_back(void *);
    extern M2C_UNK space_laser_effect_vtable;
    void *child;
    void *extraChild;

    M2C_FIELD(effect, M2C_UNK **, SPACE_LASER_EFFECT_VTABLE) = &space_laser_effect_vtable;
    if (M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_back((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST);
            if (child != NULL) {
                (*(void (**)(void *))(*(s32 *)child + 4))(child);
            }
        } while (M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    extraChild = M2C_FIELD(effect, void **, SPACE_LASER_EFFECT_EXTRA_CHILD);
    if (extraChild != NULL) {
        (*(void (**)(void *))(*(s32 *)extraChild + 4))(extraChild);
    }
    d_list_destructor((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST);
    effect_free(effect);
    return effect;
}

/*
 * Kind-38 spawn handler for the space-laser effect: allocate a fresh effect
 * block, copy the caller's in/out value into a temporary and pass it to
 * space_laser_effect_init; return immediately if the arena cannot allocate.
 * NOTE (same execution): coconut_storm_effect_spawn, artillery_effect_spawn
 * and the other *_effect_spawn wrappers use this same allocate / null-check /
 * copy-value / init skeleton with other sizes, tags and init functions.
 */
void space_laser_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    M2C_UNK space_laser_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK space_laser_effect_pool;
    s32 spawnValue;
    s32 effectAddr;

    effectAddr = effect_alloc(SPACE_LASER_EFFECT_ALLOC_SIZE, &space_laser_effect_pool, SPACE_LASER_EFFECT_SPAWN_ID);
    if (effectAddr == 0) {
        return;
    }
    spawnValue = *valuePtr;
    space_laser_effect_init(effectAddr, sourcePos, queryRef, &spawnValue);
}

/* Space-laser effect slot 02: loads eight widget animations into the effect's sprite
 * table at +68, then walks the child list at +76 and the extra child at +88. Each child
 * is given the sprite table and has its OAM rectangle rebuilt (+40, +44..+56) from the
 * selected sprite entry's header, clamping width/height to at most 8 pixels. The extra
 * child at +88 uses the same table shifted forward by four entries.
 *
 * Same execution as the other effect slot-02 builders (roar_effect_slot_02,
 * fire_ball_effect_slot_02, lightning_bolt_effect_slot_02, e_attack_effect_slot_05):
 * they all load widget animations and rebuild each child's OAM rectangle the same way.
 * Only the widget-id base (1253), the child sprite-index offset (+100), the eight-anim
 * table and this function's extra +88 node differ.
 */
void space_laser_effect_slot_02(void *effect) {
    s32 widgetOffset;
    s32 tableIdx;
    s32 zero;
    void *child;
    void *spriteEntry;
    void *lastNode;

    tableIdx = 0;
    widgetOffset = 0;
    zero = 0;
    for (widgetOffset = 0; widgetOffset < 8; widgetOffset++, tableIdx++) {
        M2C_FIELD(effect, void ***, 68)[tableIdx] = get_widget_anim(1253 + widgetOffset, zero);
    }

    child = M2C_FIELD(effect, void **, 76);
    if (child != NULL) {
        zero = 0;
        do {
            void *spriteTable = M2C_FIELD(effect, void **, 68);
            M2C_FIELD(child, void **, 12) = spriteTable;
            if (spriteTable != NULL) {
                u16 h;
                u16 w;
                void *spriteHeader;

                spriteEntry = M2C_FIELD(child, s32 *, 100) >= 0
                    ? ((void **)M2C_FIELD(child, void **, 12))[M2C_FIELD(child, s32 *, 100)]
                    : ((void **)M2C_FIELD(child, void **, 12))[0];

                sprite_configure_render((u8 *)child + 16, spriteEntry, zero);
                spriteHeader = *(void **)spriteEntry;
                w = *(u16 *)((u8 *)spriteHeader + 4);
                h = *(u16 *)((u8 *)spriteHeader + 6);
                M2C_FIELD(child, s32 *, 44) = (s32)(*(s16 *)((u8 *)spriteHeader + 0)) << 12;
                if (w > 8) w--;
                M2C_FIELD(child, s32 *, 48) = (s32)(*(s16 *)((u8 *)spriteHeader + 2)) << 12;
                if (h > 8) h--;
                M2C_FIELD(child, s32 *, 52) = (s32)(*(s16 *)((u8 *)spriteHeader + 0) + w) << 12;
                M2C_FIELD(child, s32 *, 56) = (s32)(*(s16 *)((u8 *)spriteHeader + 2) + h) << 12;
                M2C_FIELD(child, u16 *, 40) = *(u8 *)((u8 *)spriteEntry + 15);
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    }

    lastNode = M2C_FIELD(effect, void **, 88);
    if (lastNode == NULL) return;
    {
        void **table2 = (void **)M2C_FIELD(effect, void ***, 68) + 4;
        M2C_FIELD(lastNode, void ***, 12) = table2;
        if (table2 == NULL) return;
        {
            void *spriteEntry2;
            u16 h2;
            u16 w2;
            void *spriteHeader2;

            spriteEntry2 = M2C_FIELD(lastNode, s32 *, 100) >= 0
                ? ((void **)M2C_FIELD(lastNode, void **, 12))[M2C_FIELD(lastNode, s32 *, 100)]
                : ((void **)M2C_FIELD(lastNode, void **, 12))[0];

            sprite_configure_render((u8 *)lastNode + 16, spriteEntry2, 0);
            spriteHeader2 = *(void **)spriteEntry2;
            w2 = *(u16 *)((u8 *)spriteHeader2 + 4);
            h2 = *(u16 *)((u8 *)spriteHeader2 + 6);
            if (w2 > 8) w2--;
            if (h2 > 8) h2--;
            M2C_FIELD(lastNode, s32 *, 44) = (s32)(*(s16 *)((u8 *)spriteHeader2 + 0)) << 12;
            M2C_FIELD(lastNode, s32 *, 48) = (s32)(*(s16 *)((u8 *)spriteHeader2 + 2)) << 12;
            M2C_FIELD(lastNode, s32 *, 52) = (s32)(*(s16 *)((u8 *)spriteHeader2 + 0) + w2) << 12;
            M2C_FIELD(lastNode, s32 *, 56) = (s32)(*(s16 *)((u8 *)spriteHeader2 + 2) + h2) << 12;
            M2C_FIELD(lastNode, u16 *, 40) = *(u8 *)((u8 *)spriteEntry2 + 15);
        }
    }
}

/*
 * Space-laser effect vtable slot 03: clears the eight widget-animation entries
 * of the sprite table held at SPACE_LASER_EFFECT_FX_HANDLE, then drops every
 * child sprite's back-pointer to that table (child offset +12), both for the
 * d_list at SPACE_LASER_EFFECT_CHILD_LIST and for the extra child at
 * SPACE_LASER_EFFECT_EXTRA_CHILD.
 * Same execution as roar_effect_slot_03 (seven entries, no extra child);
 * arrow_high_light_effect_slot_03, fire_ball_effect_slot_03 and
 * monkey_swarm_effect_slot_03 clear only their animation table.
 */
void space_laser_effect_slot_03(void *effect) {
    s32 i;
    void *child;
    void *lastChild;

    for (i = 0; i < SPACE_LASER_EFFECT_ANIM_COUNT; i++) {
        ((s32 **)(effect))[SPACE_LASER_EFFECT_FX_HANDLE / 4][i] = 0;
    }
    child = *(void **)((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST + D_LIST_FIRST);
    while (child != NULL) {
        *(s32 *)((u8 *)child + SPACE_LASER_CHILD_ANIM_TABLE) = 0;
        child = *(void **)((u8 *)child + D_LIST_NODE_NEXT);
    }
    lastChild = *(void **)((u8 *)effect + SPACE_LASER_EFFECT_EXTRA_CHILD);
    if (lastChild != NULL) {
        *(s32 *)((u8 *)lastChild + SPACE_LASER_CHILD_ANIM_TABLE) = 0;
    }
}
