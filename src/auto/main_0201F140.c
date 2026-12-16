/* 17 functions from 0x0201F140 to 0x020200B8 (main), found by ds-decomp. */
#include "common.h"
#include "list_entry.h"
struct M2CFlags40 {
    u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
};

void fx_accumulate(void *, void *, void *);
void fx_sub_f32_thunk(void *, void *, s32);
void sprite_set_alpha(void *, s32);
void sprite_set_rgb555(void *, void *);
void sprite_set_pos(void *, void *);
void sprite_set_shade(void *, u8);
void space_laser_effect_update_from_unit(void *);
s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
void d_list_push_back(void *, void *);
void d_list_remove(void *, void *);
void vector2f_init_xy(void *, void *, void *);
void color3_init(void *, s32, s32, s32);
void mem_fill_words(s32, void *, s32);
#pragma scheduling off
void space_laser_effect_update_from_unit(void *effect) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    s32 has_distinct_parent_ref(void);
    s32 catalog_get_part_offset(s32);
    void copy_byte_board_pos(void *, s32);
    void *get_unit_world_pos(void *, s32);
    void fx_copy(void *, void *);
    void fx_accumulate(void *, void *, void *);
    s32 hasTrackedUnit;
    void *unit;
    void *worldPos;
    s16 partWidthPx;
    u8 partShape[8];
    s32 halfWidthFp;
    s32 accumOut;
    s32 worldY;
    s32 worldX;

    /* Centre the beam on the unit named by the effect's query slot: copy its
     * world position into the effect's fixed-point coordinates and shift x by
     * half the unit's part width.
     * NOTE (same execution): generic_explosion_effect_update_from_unit is this skeleton with a second y
     * accumulation; the arrow-volley, upgrade, coconut-storm, crab-swarm and
     * func_0200f958 trackers share it with their own offsets and scales. */
    if (same_unit_ref((void *)((s32)effect + SPACE_LASER_EFFECT_PARAM0), get_current_ref()) == 0) {
        hasTrackedUnit = 1;
    } else {
        hasTrackedUnit = 0;
    }
    if (hasTrackedUnit == 0) {
        return;
    }
    unit = get_entity_at_query_pos((void *)((s32)effect + SPACE_LASER_EFFECT_PARAM0));
    if (unit == 0) {
        return;
    }
    if (has_distinct_parent_ref() != 0) {
        return;
    }
    copy_byte_board_pos(partShape, catalog_get_part_offset(M2C_FIELD(unit, s32 *, SIM_ACTOR_BOARD_POS)));
    worldPos = get_unit_world_pos(unit, (partWidthPx = (u8)partShape[CATALOG_PART_SHAPE_WIDTH] * 24, 0));
    worldX = M2C_FIELD(worldPos, s32 *, 4);
    fx_copy((void *)((s32)effect + SPACE_LASER_EFFECT_VAL0), &worldX);
    worldY = M2C_FIELD(worldPos, s32 *, 8);
    fx_copy((void *)((s32)effect + SPACE_LASER_EFFECT_VAL1), &worldY);
    halfWidthFp = (partWidthPx >> 1) << 12;
    fx_accumulate(&accumOut, (void *)((s32)effect + SPACE_LASER_EFFECT_VAL0), &halfWidthFp);
}
#pragma scheduling off
#pragma opt_local_regs off
void func_0201f218(void *arg0) {
    extern M2C_UNK data_0213ad20;
    extern M2C_UNK data_0214379c;
    extern M2C_UNK data_02143818;
    u8 sp38[12];
    u8 sp2C[12];
    s32 sp24[2];
    s32 sp20;
    u8 sp18[8];
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    u8 sp0[8];
    void *temp_r4;
    void *temp_r5;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    void *temp_r0;
    s32 temp_r9;

    space_laser_effect_update_from_unit(arg0);
    sp24[1] = -0x38000;
    sp24[0] = 32768;
    var_r6 = 0;
    var_r5 = var_r6;
    do {
        var_r7 = var_r6;
        if (var_r6 > 3) {
            var_r7 = 3;
        }
        temp_r0 = (void *)func_0204c6e4(104, (s32 *)&data_02143818, 308);
        if (temp_r0 != NULL) {
            temp_r9 = M2C_FIELD(arg0, s32 *, 68);
            M2C_FIELD(temp_r0, void **, 0) = &data_0213ad20;
            M2C_FIELD(temp_r0, s32 *, 4) = 0;
            M2C_FIELD(temp_r0, s32 *, 8) = 0;
            M2C_FIELD(temp_r0, void **, 0) = &data_0214379c;
            func_02110510(0, (u8 *)temp_r0 + 16, 60);
            M2C_FIELD(temp_r0, s32 *, 12) = temp_r9;
            M2C_FIELD(temp_r0, u8 *, 76) = (u8)var_r5;
            M2C_FIELD(temp_r0, s32 *, 80) = -var_r6;
            M2C_FIELD(temp_r0, s32 *, 100) = var_r5;
            M2C_FIELD(temp_r0, s32 *, 84) = var_r7;
            M2C_FIELD(temp_r0, s32 *, 88) = var_r7;
            M2C_FIELD(temp_r0, s32 *, 92) = 31;
            M2C_FIELD(temp_r0, s32 *, 96) = 7 - var_r6;
        }
        sp20 = 0;
        func_020f27d4(sp38, &sp20, &sp24[1]);
        func_02015de0((u8 *)temp_r0 + 16, sp38);
        sprite_set_shade((u8 *)temp_r0 + 16, 31);
        func_020f2cfc(sp18, 31, 31, 31);
        func_02015db8((u8 *)temp_r0 + 16, sp18);
        func_02015d9c((u8 *)temp_r0 + 16, 200);
        sp14 = 32768;
        func_0200dc98(&sp10, &sp24[1], &sp14);
        func_020ef828((u8 *)arg0 + 72, temp_r0);
        var_r6 += 1;
    } while (var_r6 < 7);
    temp_r4 = (void *)func_0204c6e4(104, (s32 *)&data_02143818, 333);
    if (temp_r4 != NULL) {
        temp_r5 = (u8 *)M2C_FIELD(arg0, void **, 68) + 16;
        M2C_FIELD(temp_r4, void **, 0) = &data_0213ad20;
        M2C_FIELD(temp_r4, s32 *, 4) = 0;
        M2C_FIELD(temp_r4, s32 *, 8) = 0;
        M2C_FIELD(temp_r4, void **, 0) = &data_0214379c;
        func_02110510(0, (u8 *)temp_r4 + 16, 60);
        M2C_FIELD(temp_r4, void **, 12) = temp_r5;
        M2C_FIELD(temp_r4, u8 *, 76) = 0;
        M2C_FIELD(temp_r4, s32 *, 80) = -7;
        M2C_FIELD(temp_r4, s32 *, 100) = 0;
        M2C_FIELD(temp_r4, s32 *, 84) = 3;
        M2C_FIELD(temp_r4, s32 *, 88) = 0;
        M2C_FIELD(temp_r4, s32 *, 92) = 31;
        M2C_FIELD(temp_r4, s32 *, 96) = 0;
    }
    M2C_FIELD(arg0, void **, 88) = temp_r4;
    spC = -8192;
    fx_sub_f32_thunk(&sp8, &sp24[1], 0x40800000);
    func_020f27d4(sp2C, &spC, &sp8);
    func_02015de0((u8 *)temp_r4 + 16, sp2C);
    sprite_set_shade((u8 *)temp_r4 + 16, 31);
    func_020f2cfc(sp0, 31, 31, 31);
    func_02015db8((u8 *)temp_r4 + 16, sp0);
    func_02015d9c((u8 *)temp_r4 + 16, 220);
}
#pragma opt_local_regs reset
/* Per-frame update for the space-laser effect: tick the effect's own timer and
 * child-particle list, advance each particle's texture frame and fade its alpha,
 * cull expired particles, and report whether the effect is finished.
 * NOTE (same execution): the other *effect_slot_04 per-frame updates (e.g.
 * fire_ball_effect_slot_04, coconut_storm_effect_slot_04) share this frame/alpha/
 * cull skeleton; only the spawned particle template and spawn data differ. */
s32 space_laser_effect_slot_04(void *effect) {
    s32 frame;
    void *extraNode;
    s32 extraFrame;
    s32 extraAlpha;
    s32 timer;
    s32 nextFrame;
    s32 nodeAlpha;
    void *nodeToFree;
    s32 extraNextFrame;
    void *node;
    s32 animate;
    void *nextNode;
    space_laser_effect_update_from_unit(effect);
    timer = M2C_FIELD(effect, s32 *, 96);
    animate = 1;
    M2C_FIELD(effect, s32 *, 96) = (s32)(timer - 1);
    if ((0 <= timer) && (((struct M2CFlags40 *)((char *)effect + 64))->b2 == 0)) {
        animate = 0;
    }
    node = M2C_FIELD(effect, void **, 76);
    if (node != NULL) {
        do {
            frame = M2C_FIELD(node, s32 *, 80);
            nextNode = M2C_FIELD(node, void **, 4);
            if (0 <= frame) {
                M2C_FIELD(node, s32 *, 100) = frame;
                M2C_FIELD(node, s8 *, 76) = 1;
                if (animate) {
                    sprite_set_shade((char *)node + 16, (u8)M2C_FIELD(node, s32 *, 92));
                    nodeAlpha = M2C_FIELD(node, s32 *, 92) - 4;
                    M2C_FIELD(node, s32 *, 92) = nodeAlpha;
                    if (nodeAlpha < 0) {
                        M2C_FIELD(node, s32 *, 92) = 0;
                    }
                    M2C_FIELD(node, s32 *, 96) = (s32)(M2C_FIELD(node, s32 *, 96) - 1);
                }
            }
            nextFrame = M2C_FIELD(node, s32 *, 80) + 1;
            M2C_FIELD(node, s32 *, 80) = nextFrame;
            if (nextFrame >= (s32)M2C_FIELD(node, s32 *, 84)) {
                M2C_FIELD(node, s32 *, 80) = (s32)M2C_FIELD(node, s32 *, 88);
            }
            if ((s32)M2C_FIELD(node, s32 *, 96) < 0) {
                d_list_remove((char *)effect + 72, node);
                if (node != NULL) {
#pragma cplusplus on
                    ((ListEntryVirtual *)node)->f1();
#pragma cplusplus off
                }
            }
            node = nextNode;
        } while (nextNode != NULL);
    }
    extraNode = M2C_FIELD(effect, void **, 88);
    if (extraNode != NULL) {
        extraFrame = M2C_FIELD(extraNode, s32 *, 80);
        if (extraFrame >= 0) {
            M2C_FIELD(extraNode, s32 *, 100) = extraFrame;
            M2C_FIELD(extraNode, s8 *, 76) = 1;
            if (animate != 0) {
                sprite_set_shade((char *)extraNode + 16, (u8)M2C_FIELD(extraNode, s32 *, 92));
                extraAlpha = M2C_FIELD(extraNode, s32 *, 92) - 4;
                M2C_FIELD(extraNode, s32 *, 92) = extraAlpha;
                if (extraAlpha < 0) {
                    M2C_FIELD(extraNode, s32 *, 92) = 0;
                }
                M2C_FIELD(extraNode, s32 *, 96) = (s32)(M2C_FIELD(extraNode, s32 *, 96) - 1);
            }
        }
        extraNextFrame = M2C_FIELD(extraNode, s32 *, 80) + 1;
        M2C_FIELD(extraNode, s32 *, 80) = extraNextFrame;
        if (extraNextFrame >= (s32)M2C_FIELD(extraNode, s32 *, 84)) {
            M2C_FIELD(extraNode, s32 *, 80) = M2C_FIELD(extraNode, s32 *, 88);
        }
        if (M2C_FIELD(extraNode, s32 *, 96) < 0) {
            nodeToFree = M2C_FIELD(effect, void **, 88);
            if (nodeToFree != NULL) {
#pragma cplusplus on
                ((ListEntryVirtual *)nodeToFree)->f1();
#pragma cplusplus off
            }
            M2C_FIELD(effect, void **, 88) = NULL;
        }
    }
    if ((((struct M2CFlags40 *)((char *)effect + 64))->b0 != 0) || (M2C_FIELD(effect, s32 *, 84) == 0)) {
        return 1;
    }
    return 0;
}

void space_laser_effect_slot_05(void *effect, u32 arg1, u32 arg2, u32 arg3) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    s16 screenPos[4];
    u8 spriteSize[8];
    u8 nodeSpriteSize[8];
    u8 paletteInfo[12];
    void *spriteManager, *textureAtlas, *child;
    u32 height, width;
    void *texture, *textureList;
    void **spriteHandle;
    s32 x, y;
    u32 nodeHeight, nodeWidth;
    void *nodeDesc, *nodeItem, *node;

    // Project the effect sprite to screen space, upload its palette and program the
    // GX blend/window registers at that position, then refresh the texture, size and
    // fixed-point bounds of every child sprite (and the single extra sprite at +88).
    // Same execution as e_attack_effect_slot_05 / lightning_bolt_effect_slot_05 /
    // fire_ball_effect_slot_05 (only constants and field offsets differ); the palette
    // and GX-register setup is also shared with spell_icons_armour_effect_slot_05.
    point2d_init(screenPos);
    if (!is_world_point_visible((u8 *)effect + 16, screenPos))
        return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(effect, spriteManager))
        return;
    palette_ref_init(paletteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(paletteInfo, void **, 8), void **, 56);
    palette_ref_drop(paletteInfo);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)spriteManager + 16, textureAtlas);
    *(volatile u32 *)67109952 = 1;
    *(volatile u32 *)67109956 = 0;
    gx_emit_flags_set(15);
    *(volatile u32 *)67109972 = 0;
    x = screenPos[2];
    y = screenPos[3];
    *(volatile u32 *)67110000 = x << 12;
    *(volatile u32 *)67110000 = y << 12;
    *(volatile u32 *)67110000 = 0;
    child = M2C_FIELD(effect, void **, 76);
    if (child != NULL)
        do {
            if (M2C_FIELD(child, u8 *, 76) && (spriteHandle = M2C_FIELD(child, void ***, 12)) && *spriteHandle) {
                textureList = (void *)spriteHandle[M2C_FIELD(child, u32 *, 100)];
                sprite_configure_render((u8 *)child + 16, textureList, 0);
                texture = *(void **)textureList;
                width = M2C_FIELD(texture, u16 *, 4);
                height = M2C_FIELD(texture, u16 *, 6);
                if (width > 8)
                    width = (u16)(width - 1);
                if (height > 8)
                    height = (u16)(height - 1);
                init_byte_board_pos(spriteSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos((u8 *)child + 16, spriteSize);
                M2C_FIELD(child, s32 *, 44) = (s32)M2C_FIELD(texture, s16 *, 0) << 12;
                M2C_FIELD(child, s32 *, 48) = (s32)M2C_FIELD(texture, s16 *, 2) << 12;
                M2C_FIELD(child, s32 *, 52) = (M2C_FIELD(texture, s16 *, 0) + width) << 12;
                M2C_FIELD(child, s32 *, 56) = (M2C_FIELD(texture, s16 *, 2) + height) << 12;
                M2C_FIELD(child, u16 *, 40) = M2C_FIELD(textureList, u8 *, 15);
                *(volatile u32 *)67109956 = 0;
                sprite_submit_state_single((u8 *)child + 16);
                *(volatile u32 *)67109960 = 1;
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    node = M2C_FIELD(effect, void **, 88);
    if (node && M2C_FIELD(node, u8 *, 76) && (spriteHandle = M2C_FIELD(node, void ***, 12)) && *spriteHandle) {
        nodeItem = (void *)spriteHandle[M2C_FIELD(node, u32 *, 100)];
        sprite_configure_render((u8 *)node + 16, nodeItem, 0);
        nodeDesc = *(void **)nodeItem;
        nodeWidth = M2C_FIELD(nodeDesc, u16 *, 4);
        nodeHeight = M2C_FIELD(nodeDesc, u16 *, 6);
        if (nodeWidth > 8)
            nodeWidth = (u16)(nodeWidth - 1);
        if (nodeHeight > 8)
            nodeHeight = (u16)(nodeHeight - 1);
        init_byte_board_pos(nodeSpriteSize, nodeWidth & 255, nodeHeight & 255);
        sprite_set_size_from_byte_pos((u8 *)node + 16, nodeSpriteSize);
        M2C_FIELD(node, s32 *, 44) = (s32)M2C_FIELD(nodeDesc, s16 *, 0) << 12;
        M2C_FIELD(node, s32 *, 48) = (s32)M2C_FIELD(nodeDesc, s16 *, 2) << 12;
        M2C_FIELD(node, s32 *, 52) = (M2C_FIELD(nodeDesc, s16 *, 0) + nodeWidth) << 12;
        M2C_FIELD(node, s32 *, 56) = (M2C_FIELD(nodeDesc, s16 *, 2) + nodeHeight) << 12;
        M2C_FIELD(node, u16 *, 40) = M2C_FIELD(nodeItem, u8 *, 15);
        *(volatile u32 *)67109956 = 0;
        sprite_submit_state_single((u8 *)node + 16);
        *(volatile u32 *)67109960 = 1;
    }
    *(volatile u32 *)67109960 = 1;
}

/* Construct the 100-byte space-laser effect skeleton in place: chain the d-list,
 * base and space-laser vtables, store the owning kind, zero the two fixed-point
 * vectors, board cursor and sprite-animation handle, then set up the child d-list.
 * NOTE (same execution): freeze_effect_init_base, roar_effect_construct, generic_explosion_effect_init_base and
 * arrow_high_light_effect_init_base build the same skeleton with their own vtables;
 * fire_ball_effect_init_base and the other *_effect_init_base routines build the
 * same layout with different payload offsets. */
M2C_UNK space_laser_effect_init_base(s32 effectAddr, M2C_UNK owner) {
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK space_laser_effect_vtable;
    void *effect = (void *)effectAddr;

    M2C_FIELD(effect, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, 4) = 0;
    M2C_FIELD(effect, s32 *, 8) = 0;
    M2C_FIELD(effect, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(effect, s32 *, 12) = owner;
    fx_vec_init((u8 *)effect + SPACE_LASER_EFFECT_POS0);
    fx_vec_init((u8 *)effect + SPACE_LASER_EFFECT_POS1);
    point2d_init((u8 *)effect + SPACE_LASER_EFFECT_BOARD_POS);
    M2C_FIELD(effect, M2C_UNK **, 0) = &space_laser_effect_vtable;
    M2C_FIELD(effect, s32 *, SPACE_LASER_EFFECT_FX_HANDLE) = 0;
    d_list_init((u8 *)effect + SPACE_LASER_EFFECT_CHILD_LIST);
    return effectAddr;
}

void space_laser_effect_create_from_ref(M2C_UNK ownerRef) {
    M2C_UNK space_laser_effect_init_base(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK space_laser_effect_pool;
    s32 effectAddr;

    /* Allocate a space-laser slot and build its base skeleton for the owner ref
     * (effect kind 38's reference-construction callback). SAME EXECUTION as
     * freeze_effect_create_from_ref, generic_explosion_effect_create_from_ref (generic explosion),
     * roar_effect_base_create (roar), func_02017c00 (fire ball) and cluster_bomb_effect_create_from_ref
     * (cluster bomb): each allocates a pool slot and forwards the ref to its
     * own *_effect_init_base. */
    effectAddr = effect_alloc(SPACE_LASER_EFFECT_ALLOC_SIZE, &space_laser_effect_pool, SPACE_LASER_EFFECT_REF_ALLOC_ID);
    if (effectAddr == 0) {
        return;
    }
    space_laser_effect_init_base(effectAddr, ownerRef);
}

/* Vtable slot 00 of the laser-beam animation: default no-op virtual method.
 * It tears down and initialises nothing; the slot exists to keep the class's
 * vtable layout intact, while slot 01 frees the animation object.
 * NOTE (same execution): fire_ball_animation_slot_00, crab_swarm_animation_slot_00,
 * spawn_animation_slot_00, freeze_animation_slot_00, monkey_swarm_animation_slot_00
 * and the other animation slot_00 stubs are this same empty `bx lr` body. */
void laser_beam_animation_slot_00(void) {
}

/* Vtable slot 09 of the space-laser effect: raise EFFECT_FLAG_STATE (bit 2)
 * in the effect's shared EffectDrawFlags byte so subsequent draws treat it as
 * active-state.
 * NOTE (same execution): lightning_bolt_effect_slot_09, cluster_bomb_effect_slot_09,
 * victory_effect_slot_09, coconut_storm_effect_slot_09, crab_swarm_effect_slot_09,
 * artillery_effect_slot_09 and arrow_volley_effect_slot_09 set the same bit on
 * their own effect objects with the identical load/orr/store sequence. */
void space_laser_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the space-laser effect: raise EFFECT_FLAG_ACTIVE (bit 1) in
 * the effect's SPACE_LASER_EFFECT_FLAGS byte at +64 with a byte load/orr/store.
 * NOTE (same execution): cluster_bomb_effect_slot_08, victory_effect_slot_08 and
 * the other *_effect_slot_08 handlers raise this same flag with the same byte-OR
 * on their own effect objects; space_laser_effect_slot_09 sets EFFECT_FLAG_STATE. */
void space_laser_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, SPACE_LASER_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/* Shared base constructor for every spell-icon effect kind: installs the list
 * and per-kind vtables, zeroes the embedded vectors and board position, clears
 * the effect flag byte, takes a fresh slot id, clears the 60-byte child block,
 * copies the active entity's two id bytes and the source position/flags, then
 * allocates the sprite list. Same setup sequence as crab_swarm_effect_init and
 * spell_icons_effect_init_base; only the final vtable, field offsets and ids differ. */
void *spell_icons_effect_init(void *effect, void *sourcePos, void *flagBytes) {
    void vector2f_init_xy(void *, void *, void *);
    void make_board_pos(void *, s32, s32);
    void mem_fill_words(s32, void *, s32);
    void *get_current_ref(void);
    void fx_copy(void *, void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern s32 g_effect_slot_id_next;
    extern M2C_UNK spell_icons_effect_vtable;
    extern M2C_UNK g_spell_icons_effect_alloc_desc;

    u8 *effectBytes = (u8 *)effect;
    s32 *effectWords = (s32 *)effect;
    struct {
        s32 srcX;
        s32 srcY;
        s32 posX;
        s32 posY;
        s32 edgeX;
        s32 edgeY;
        s32 extraY;
        s32 extraX;
    } tmp;
    u8 idByte0;
    u8 idByte1;
    u8 *currentRef;

    M2C_FIELD(effectBytes, M2C_UNK **, 0) = &vtable_d_list_item;
    effectWords[1] = 0;
    effectWords[2] = 0;
    M2C_FIELD(effectBytes, M2C_UNK **, 0) = &base_effect_vtable;
    effectWords[3] = 0;

    tmp.posX = 0;
    tmp.posY = 0;
    vector2f_init_xy(effectBytes + 16, &tmp.posX, &tmp.posY);

    effectWords[7] = 0;
    effectWords[8] = 0;

    tmp.edgeX = 0;
    tmp.edgeY = 0;
    vector2f_init_xy(effectBytes + 40, &tmp.edgeX, &tmp.edgeY);

    *(u16 *)(effectBytes + 52) = 0;
    make_board_pos(effectBytes + 56, 0, 0);

    effectBytes[64] &= ~1;
    effectBytes[64] &= ~2;
    effectBytes[64] &= ~4;
    effectBytes[64] &= ~8;

    effectWords[9] = g_effect_slot_id_next++;
    M2C_FIELD(effectBytes, M2C_UNK **, 0) = &spell_icons_effect_vtable;

    mem_fill_words(0, effectBytes + 72, 60);

    currentRef = (u8 *)get_current_ref();
    idByte0 = ((volatile u8 *)currentRef)[0];
    idByte1 = ((volatile u8 *)currentRef)[1];
    effectBytes[134] = idByte0;
    effectBytes[135] = idByte1;
    effectWords[136 / 4] = 12;
    effectWords[140 / 4] = 0;
    effectBytes[144] = 0;
    effectBytes[145] = 31;

    tmp.extraX = 0;
    tmp.extraY = 0;
    vector2f_init_xy(effectBytes + 148, &tmp.extraX, &tmp.extraY);

    tmp.srcX = *((s32 *)sourcePos + 1);
    fx_copy(effectBytes + 20, &tmp.srcX);

    tmp.srcY = *((s32 *)sourcePos + 2);
    fx_copy(effectBytes + 24, &tmp.srcY);

    effectBytes[132] = *(u8 *)flagBytes;
    effectBytes[133] = *((u8 *)flagBytes + 1);
    effectWords[68 / 4] = effect_alloc(4, &g_spell_icons_effect_alloc_desc, 39);

    return effect;
}

void *spell_icons_effect_slot_00(void *effect) {
    M2C_UNK effect_free();
    extern M2C_UNK spell_icons_effect_vtable;
    /* Non-deleting destructor vtable slot 00: restore the spell-icons class vtable,
     * release the base d-list object at +68 when present, then return the effect.
     * NOTE (same execution): spell_icons_effect_base_destroy is this exact teardown;
     * spell_icons_effect_slot_01 adds the final effect_free(effect). */
    M2C_FIELD(effect, M2C_UNK **, SPELL_ICONS_EFFECT_VTABLE) = &spell_icons_effect_vtable;
    if (M2C_FIELD(effect, s32 *, SPELL_ICONS_BASE_DLIST_OBJ_OFF) != 0) {
        effect_free();
    }
    return effect;
}

void *spell_icons_effect_slot_01(void *effect) {
    extern M2C_UNK spell_icons_effect_vtable;

    /* Deleting-destructor vtable slot 01: restore the spell-icons class vtable,
     * release the d-list object at +68 when present (the non-null check leaves it
     * in r0 for the argument-less effect_free), then free the effect block itself.
     * NOTE (same execution): spell_icons_effect_slot_00 is this teardown without
     * the final effect_free; build_construction_effect_slot_01 and the other effect
     * slot_01 destructors repeat it with other vtables and field offsets. */
    M2C_FIELD(effect, M2C_UNK **, SPELL_ICONS_EFFECT_VTABLE) = &spell_icons_effect_vtable;
    if (M2C_FIELD(effect, s32 *, SPELL_ICONS_BASE_DLIST_OBJ_OFF) != 0) {
        effect_free();
    }
    effect_free(effect);
    return effect;
}

/* Base teardown shared by the spell-icons slot_00 and slot_01 vtable entries: put the
 * spell-icons class vtable back at +0, free the d-list object at +68 when present (the
 * non-null test leaves it in r0 for the no-argument effect_free call), and return the
 * effect block; slot_01 frees the block itself after this returns.
 * NOTE (same execution): spell_icons_effect_slot_00 is this exact teardown, while
 * spell_icons_effect_slot_01 adds the final effect_free(effect); other effect slot_01
 * destructors repeat it with their own vtables and field offsets. */
void *spell_icons_effect_base_destroy(void *effect) {
    extern M2C_UNK spell_icons_effect_vtable;

    M2C_FIELD(effect, M2C_UNK **, SPELL_ICONS_EFFECT_VTABLE) = &spell_icons_effect_vtable;
    if (M2C_FIELD(effect, s32 *, SPELL_ICONS_BASE_DLIST_OBJ_OFF) != 0) {
        effect_free();
    }
    return effect;
}

/* Reinstall the armour spell-icon effect unless it has been disabled: if the
 * effect's kind word holds the disabled sentinel, leave it alone; otherwise
 * re-run spell_icons_effect_setup with the kind already stored there.
 * NOTE (same execution): hero_start_spell_effect_slot_02 is the byte-identical
 * guard-then-setup shape on a different kind field, and the armour effect's
 * slot_04/_05 bail on this same disabled sentinel. */
void spell_icons_armour_effect_slot_02(void *effect) {
    M2C_UNK spell_icons_effect_setup(void *);
    if (M2C_FIELD(effect, s32 *, SPELL_ICONS_EFFECT_KIND_OFF) == SPELL_ICON_EFFECT_DISABLED) {
        return;
    }
    spell_icons_effect_setup(effect);
}

/* Vtable slot 03: release the armour icon's cached widget-anim handle by clearing
 * the first word of the d-list object at +68 (slots 00/01 tear down the effect).
 * Same execution as upgrade_effect_slot_03, freeze_effect_slot_03,
 * e_attack_effect_slot_03 and bridge_construction_effect_slot_03, which clear the
 * same handle with their own field offsets. */
void spell_icons_armour_effect_slot_03(void *effect) {
    *M2C_FIELD(effect, s32 **, SPELL_ICONS_ARMOUR_ANIM_HANDLE) = 0;
}

/* Per-frame update for the spell-icon armour effect. While the icon's two input
   keys are held, place the icon from its owning entity and animate it through
   the 12-byte frame table at data_0215126c; set the done flag once the entity
   is lost or the frame counter overruns.

   SAME EXECUTION as the stale label func_0201fbf8: that symbol points at this
   same routine (0x0201FBF8), not at a second copy. */
s32 spell_icons_armour_effect_slot_04(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    void *get_selectable_unit_at_queried_pos(void *);
    s32 has_distinct_parent_ref(void);
    void vector2u8_init(void *);
    void compute_effect_board_extent_if_generic(void *, void *, void *);
    void *get_unit_world_pos(void *, s32);
    void fx_copy(void *, void *);
    void fx_accumulate(void *, void *, void *);
    void vec2_add(void *, void *, void *);
    void refresh_sprite_screen_y_from_world(void *, void *, s32);
    extern u8 data_0215126c[12];
    u8 *effectBytes = (u8 *)arg0;
    s32 frameA[3], dirOffset[2], xScratch[2], yScratch[2], entityPos[2], posA[2], posB[2], frameB[3];
    void *entity;
    s32 frameIndex;
    s32 ownedByActive;
    if (M2C_FIELD(effectBytes, s32 *, 136) == 12)
        return ((struct M2CFlags40 *)(effectBytes + 64))->b0;
    ownedByActive = (same_unit_ref(effectBytes + 132, get_current_ref()) == 0);
    if (ownedByActive != 0) {
        entity = get_entity_at_query_pos(effectBytes + 132);
        if (entity != 0) {
            if (!has_distinct_parent_ref()) {
                vector2u8_init(dirOffset);
                compute_effect_board_extent_if_generic(effectBytes, entity, dirOffset);
                entity = get_unit_world_pos(entity, 0);
                entityPos[0] = M2C_FIELD(entity, s32 *, 4);
                fx_copy(effectBytes + 20, entityPos);
                entityPos[1] = M2C_FIELD(entity, s32 *, 8);
                fx_copy(effectBytes + 24, &entityPos[1]);
                xScratch[1] = ((u8 *)dirOffset)[4] >> 1 << 12;
                fx_accumulate(xScratch, effectBytes + 20, &xScratch[1]);
                yScratch[1] = ((u8 *)dirOffset)[5] >> 1 << 12;
                fx_accumulate(yScratch, effectBytes + 24, &yScratch[1]);
            }
        } else {
            ((struct M2CFlags40 *)(effectBytes + 64))->b0 = 1;
        }
    }
    ownedByActive = (same_unit_ref(effectBytes + 134, get_current_ref()) == 0);
    if (ownedByActive != 0) {
        if (get_selectable_unit_at_queried_pos(effectBytes + 134) == 0)
            return 1;
    }
    effectBytes[144] = 1;
    if ((u32)M2C_FIELD(effectBytes, s32 *, 32) >= 14)
        M2C_FIELD(effectBytes, s32 *, 32) = 0;
    if (((struct M2CFlags40 *)(effectBytes + 64))->b2 == 0) {
        frameIndex = M2C_FIELD(effectBytes, s32 *, 32);
        vec2_add(frameA, data_0215126c + frameIndex * 12, effectBytes + 40);
        posA[0] = frameA[1];
        fx_copy(effectBytes + 152, posA);
        posA[1] = frameA[2];
        fx_copy(effectBytes + 156, &posA[1]);
        refresh_sprite_screen_y_from_world(effectBytes + 72, effectBytes + 16, M2C_FIELD(effectBytes, s16 *, 52));
    } else {
        vec2_add(frameB, data_0215126c, effectBytes + 40);
        posB[0] = frameB[1];
        fx_copy(effectBytes + 152, posB);
        posB[1] = frameB[2];
        fx_copy(effectBytes + 156, &posB[1]);
        refresh_sprite_screen_y_from_world(effectBytes + 72, effectBytes + 16, M2C_FIELD(effectBytes, s16 *, 52));
        effectBytes[145] = (M2C_FIELD(effectBytes, s32 *, 140) & 1) ? 5 : 31;
        if (M2C_FIELD(effectBytes, s32 *, 140)++ > 10) {
            ((struct M2CFlags40 *)(effectBytes + 64))->b0 = 1;
        }
    }
    M2C_FIELD(effectBytes, s32 *, 32)++;
    return ((struct M2CFlags40 *)(effectBytes + 64))->b0;
}

void sprite_init_quad_descriptor(void *, void *, void *, s32, s32, void *, s32, s32, s32);
/* Draw the armour spell-icon effect: project the effect position to screen space,
   upload its palette, program the GX translation/rotation, then spawn the tinted
   sprite. Note: this has the same execution as grid_widget_render,
   fire_ball_effect_slot_05, thunder_hammer_effect_slot_05 and
   health_boost_trail_star_effect_slot_05 (only constants, field offsets and the
   spawned sprite differ). */
void spell_icons_armour_effect_slot_05(void *effect) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[152];
    void *sprite_manager;
    void *texture_atlas;
    s32 hidden;
    s32 screen_x;
    s32 screen_y;
    s32 screen_x_fixed;
    s32 screen_y_fixed;
    volatile u32 *gx_fifo;
    M2C_UNK rot_matrix[9], effect_pos[3], palette_info[3], origin[3], screen_pos[2], sin_value[1], cos_value[1], sprite_size[2], box_size[2], angle_sin[1], angle_cos[1], zero_x[1], zero_y[1];
    if (*(u32 *)((u8 *)effect + 136) == 12 || !*((u8 *)effect + 144) || !**(u32 **)((u8 *)effect + 68))
        return;
    point2d_init(screen_pos);
    vec2_add(effect_pos, (u8 *)effect + 16, (u8 *)effect + 148);
    make_board_pos(box_size, 24, 24);
    hidden = (is_world_box_visible(effect_pos, box_size, screen_pos) == 0);
    if (hidden != 0)
        return;
    hidden = (same_unit_ref((u8 *)effect + 132, get_current_ref()) == 0);
    if (hidden == 0)
        goto aftercheck;
    if (get_entity_at_query_pos((u8 *)effect + 132) == 0)
        goto aftercheck;
    if (has_distinct_parent_ref() != 0)
        return;
aftercheck:;
    sprite_manager = *(void **)((u8 *)g_game_state_root + 192);
    if (!is_sprite_palette_ready(effect, sprite_manager))
        return;
    palette_ref_init(palette_info, sprite_manager);
    texture_atlas = *(void **)(*(u32 *)(palette_info + 2) + 56);
    palette_ref_drop(palette_info);
    gfx_set_sprite_upload_params(g_sprite_upload_buffer, (u8 *)sprite_manager + 16, texture_atlas);
    *(volatile u32 *)GX_FIFO_440 = 1;
    *(volatile u32 *)GX_FIFO_444 = 0;
    gx_emit_flags_set(15);
    gx_fifo = (volatile u32 *)GX_FIFO_454;
    gx_fifo[0] = 0;
    screen_x = *(s16 *)((u8 *)screen_pos + 4);
    screen_y = *(s16 *)((u8 *)screen_pos + 6);
    screen_x_fixed = screen_x << 12;
    screen_y_fixed = screen_y << 12;
    *(volatile u32 *)GX_FIFO_470 = screen_x_fixed;
    *(volatile u32 *)GX_FIFO_470 = screen_y_fixed;
    *(volatile u32 *)GX_FIFO_470 = 0;
    *(u32 *)angle_sin = *(u32 *)((u8 *)effect + 28);
    fx_sin(sin_value, angle_sin);
    *(u32 *)angle_cos = *(u32 *)((u8 *)effect + 28);
    fx_cos(cos_value, angle_cos);
    func_0210937c(rot_matrix, *(u32 *)sin_value, *(u32 *)cos_value);
    gx_mult_mtx33(rot_matrix);
    init_byte_board_pos(sprite_size, *(u16 *)(***(u32 ***)((u8 *)effect + 68) + 4) & 255, *(u16 *)(***(u32 ***)((u8 *)effect + 68) + 6) & 255);
    *(u32 *)zero_x = 0;
    *(u32 *)zero_y = 0;
    vector2f_init_xy(origin, zero_x, zero_y);
    sprite_init_quad_descriptor((u8 *)effect + 72, origin, sprite_size, *(u8 *)((u8 *)effect + 145), 0, **(u32 **)((u8 *)effect + 68), 0, 0, 200);
    *(volatile u32 *)GX_FIFO_444 = 0;
    sprite_submit_state_single((u8 *)effect + 72);
    *(volatile u32 *)GX_FIFO_448 = 1;
    *(volatile u32 *)GX_FIFO_448 = 1;
}
