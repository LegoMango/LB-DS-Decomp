/* 26 functions from 0x0201125C to 0x0201216C (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct V {
    virtual void m0();
    virtual void m1();
    virtual void m2();
};
#pragma cplusplus off

void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
void vector2f_init_xy(void *, void *, void *);
void init_byte_board_pos(void *, u8, u8);
extern void *g_game_state_root;

/* Same execution as target; only remaining diff is register scheduling in the virtual call (mov/ldr order). */
/* Same execution as target; only remaining diff is register scheduling in virtual call (mov r0,r5 / ldr r1,[r0] order). */

#pragma scheduling off

#pragma scheduling reset

#pragma scheduling off

#pragma scheduling reset

/* Constructs a cluster-bomb effect in place: installs the base and concrete
 * effect vtables, zeroes its two fixed-point pairs / flags / board cursor, hands
 * it the next effect slot id, copies the two spawn values, the two byte parameters
 * and the caller's value, allocates the child fx at +72 and spawns its sprite.
 *
 * NOTE (same execution): space_laser_effect_init, freeze_effect_init,
 * roar_effect_init, coconut_storm_effect_init, artillery_effect_init and
 * arrow_volley_effect_init run this same constructor sequence with other vtables and ids. */
M2C_UNK cluster_bomb_effect_init(s32 effectAddr, M2C_UNK intParams, M2C_UNK byteParams, s32 *valuePtr) {
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, cluster_bomb_effect_vtable, cluster_bomb_effect_pool;
    extern s32 g_effect_slot_id_next;
    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    void fx_copy(s32, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    void cluster_bomb_effect_spawn_sprite(void *);
    s32 copiedValue, pos1Y, pos1X, pos0Y, pos0X, fxVal1, fxVal0;
    void *effect = (void *)effectAddr;
    s32 *src = (s32 *)intParams;
    u8 *bytes = (u8 *)byteParams;
    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = 0;
    pos0X = 0; pos0Y = 0;
    vector2f_init_xy((u8 *)effect + CLUSTER_BOMB_EFFECT_POS0, &pos0X, &pos0Y);
    M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_VAL2) = 0;
    M2C_FIELD(effect, s32 *, 32) = 0;
    pos1X = 0; pos1Y = 0;
    vector2f_init_xy((u8 *)effect + CLUSTER_BOMB_EFFECT_POS1, &pos1X, &pos1Y);
    M2C_FIELD(effect, u16 *, 52) = 0;
    make_board_pos((u8 *)effect + CLUSTER_BOMB_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) &= ~EFFECT_FLAG_DONE;
    M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) &= ~EFFECT_FLAG_ACTIVE;
    M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) &= ~EFFECT_FLAG_STATE;
    M2C_FIELD(effect, u8 *, CLUSTER_BOMB_EFFECT_FLAGS) &= ~EFFECT_FLAG_FIXED_SCREEN_POS;
    M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(effect, M2C_UNK **, 0) = &cluster_bomb_effect_vtable;
    fxVal0 = src[1];
    fx_copy((s32)(u8 *)effect + CLUSTER_BOMB_EFFECT_VAL0, &fxVal0);
    fxVal1 = src[2];
    fx_copy((s32)(u8 *)effect + CLUSTER_BOMB_EFFECT_VAL1, &fxVal1);
    { u8 *out = (u8 *)effect + CLUSTER_BOMB_EFFECT_QUERY_POS; out[0] = bytes[0]; out[1] = bytes[1]; }
    copiedValue = *valuePtr;
    fx_copy((s32)(u8 *)effect + CLUSTER_BOMB_EFFECT_VAL2, &copiedValue);
    M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_SPAWN_ARG) = 0;
    M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_FX_HANDLE) = 0;
    M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_STATE) = 0;
    M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_SPAWN_ARG) = effect_alloc(4, &cluster_bomb_effect_pool, 153);
    cluster_bomb_effect_spawn_sprite(effect);
    return effectAddr;
}

void *cluster_bomb_effect_slot_00(void *effect) {
    extern M2C_UNK cluster_bomb_effect_vtable;
    /* Deleting-destructor vtable slot 00: restore the cluster-bomb vtable, then
     * release the child fx handle at +72 and the sprite handle at +68. Each
     * non-null check leaves the handle in r0 for the argument-less effect_free().
     * NOTE (same execution): cluster_bomb_effect_slot_01 is this teardown plus the
     * final effect_free of the block itself; the other *_effect_slot_00
     * destructors repeat it with other vtables and field offsets. */
    M2C_FIELD(effect, M2C_UNK **, 0) = &cluster_bomb_effect_vtable;
    if (M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_SPAWN_ARG) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    return effect;
}

void *cluster_bomb_effect_slot_01(void *effect) {
    M2C_UNK effect_free();
    extern M2C_UNK cluster_bomb_effect_vtable;

    /* Destructor slot 01: restore the cluster-bomb vtable, release the child fx handle
     * at +72 and the sprite handle at +68, then free the effect block itself.
     * NOTE (same execution): cluster_bomb_effect_slot_00 is this teardown without the
     * final effect_free; thunder_hammer_effect_slot_01 and the other *_effect_slot_01
     * destructors repeat the sequence with other vtables and field offsets. */
    M2C_FIELD(effect, s32 *, 0) = &cluster_bomb_effect_vtable;
    if (M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_SPAWN_ARG) != 0) {
        effect_free();
    }
    if (M2C_FIELD(effect, s32 *, CLUSTER_BOMB_EFFECT_FX_HANDLE) != 0) {
        effect_free();
    }
    effect_free(effect);
    return effect;
}

void cluster_bomb_effect_spawn(M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    M2C_UNK cluster_bomb_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK cluster_bomb_effect_pool;
    s32 initValue;
    s32 effect;

    /* Allocate a CLUSTER_BOMB_EFFECT_SIZE-byte effect and initialise it from the
     * spawn fx data, the two byte parameters and the caller's value word; give up
     * quietly when the pool is exhausted.
     * NOTE (same execution): victory_effect_spawn and the other *_effect_spawn
     * helpers share this allocate-then-init shape, differing only in pool, size,
     * kind and constructor. */
    effect = effect_alloc(CLUSTER_BOMB_EFFECT_SIZE, &cluster_bomb_effect_pool, CLUSTER_BOMB_EFFECT_SPAWN_KIND);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    cluster_bomb_effect_init(effect, fxData, byteParams, &initValue);
}

/* Assigns widget animation CLUSTER_BOMB_ANIM_ID to the cluster-bomb's marker
   sprite and reconfigures that sprite's render state; a missing marker sprite or
   animation leaves the effect unchanged.
   NOTE (same execution): none — draw_box_effect_refresh_sprite_frame and the
   other effect slot_02 handlers share the get_widget_anim /
   sprite_configure_render skeleton but use different ids and field offsets. */
void cluster_bomb_effect_refresh_sprite_anim(void *effect) {
    M2C_UNK sprite_configure_render(void *, s32, M2C_UNK);
    s32 get_widget_anim(s32, M2C_UNK);
    s32 **markerSprite;
    s32 *animHandle;

    *M2C_FIELD(effect, s32 **, CLUSTER_BOMB_EFFECT_SPAWN_ARG) = get_widget_anim(CLUSTER_BOMB_ANIM_ID, 0);
    markerSprite = M2C_FIELD(effect, s32 ***, CLUSTER_BOMB_EFFECT_FX_HANDLE);
    if (markerSprite != NULL) {
        animHandle = M2C_FIELD(effect, s32 **, CLUSTER_BOMB_EFFECT_SPAWN_ARG);
        *markerSprite = animHandle;
        if (animHandle != NULL) {
            sprite_configure_render((void *)((s8 *)markerSprite + CLUSTER_BOMB_MARKER_RENDER_OFF), **markerSprite, 0);
        }
    }
}

/* Vtable slot 03 for a cluster-bomb effect: undo the widget-anim handles installed
 * by slot_02 by zeroing the cached handle pointed to by +72 and, when the marker
 * sprite exists, the sprite's anim handle pointed to by +68. The effect block is
 * left alive (slots 00/01 tear it down).
 * NOTE (same execution): this is the minimal two-pointer-clear variant of the effect
 * slot_03 teardown; freeze_effect_slot_03, upgrade_effect_slot_03,
 * e_attack_effect_slot_03 and forrest_spawn_effect_slot_03 clear the same cached
 * anim handles with their own field offsets and child walks. */
void cluster_bomb_effect_slot_03(void *effect) {
    s32 *spriteHandle;

    *M2C_FIELD(effect, s32 **, CLUSTER_BOMB_EFFECT_SPAWN_ARG) = 0;
    spriteHandle = M2C_FIELD(effect, s32 **, CLUSTER_BOMB_EFFECT_FX_HANDLE);
    if (spriteHandle != NULL) {
        *spriteHandle = 0;
    }
}
