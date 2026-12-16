/* 22 functions from 0x02014A48 to 0x02015880 (main), found by ds-decomp. */
/*
 * 3D billboard menu entries (part of the main-menu / overlay UI): object
 * constructors and destructors, sprite-list setup, the per-frame state machine
 * (menu_entry_update) and the render pass (e_attack_effect_slot_05) that uploads each entry's
 * quad to the geometry engine registers at 0x04000440..0x04000470.
 * The entries keep an embedded animated-sprite list at +72, a sprite/resource
 * handle at +92 and a flag byte at +64. menu_entry_vtable, menu_entry_alt_vtable and
 * menu_entry_child_vtable are the vtables of the three related entry classes.
 */
#include "common.h"
#include "list_entry.h"

void *menu_entry_child_init(void *, s32, s32 *, s32);

/*
 * Constructs a 3D-billboard menu entry in place: installs the base and menu
 * vtables, initialises the two fixed-point coordinate pairs, the board cursor,
 * the draw-flag byte and the child list, assigns a slot id, copies the source
 * coordinates and caller value into the entry, and allocates its payload.
 * Same execution: menu_entry_alt_init and effect_object_init build the same layout
 * with other vtables, field offsets and spawn kinds.
 */
void *menu_entry_init(void *self, void *source, u8 *flags, s32 *valuePtr) {
    int vector2f_init_xy(int *, int *, int *);
    void make_board_pos(void *, M2C_UNK, M2C_UNK);
    M2C_UNK d_list_init(void *);
    int fx_copy(int, int *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, menu_entry_vtable, menu_entry_effect_pool;
    extern s32 g_effect_slot_id_next;
    s32 value, pos1Y, pos1X, pos0Y, pos0X, srcY, srcX;
    u8 *entry = (u8 *)self;
    M2C_FIELD(entry, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(entry, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(entry, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(entry, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(entry, s32 *, MENU_ENTRY_TYPE) = 0;
    pos0X = 0;
    pos0Y = 0;
    vector2f_init_xy((int *)(entry + ARTILLERY_EFFECT_POS0), &pos0X, &pos0Y);
    M2C_FIELD(entry, s32 *, ARTILLERY_EFFECT_VAL2) = 0;
    M2C_FIELD(entry, s32 *, 32) = 0;
    pos1X = 0;
    pos1Y = 0;
    vector2f_init_xy((int *)(entry + ARTILLERY_EFFECT_POS1), &pos1X, &pos1Y);
    M2C_FIELD(entry, u16 *, 52) = 0;
    make_board_pos(entry + ARTILLERY_EFFECT_BOARD_POS, 0, 0);
    M2C_FIELD(entry, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~1;
    M2C_FIELD(entry, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~2;
    M2C_FIELD(entry, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~4;
    M2C_FIELD(entry, u8 *, ARTILLERY_EFFECT_FLAGS) &= ~8;
    M2C_FIELD(entry, s32 *, ARTILLERY_EFFECT_SLOT_ID) = g_effect_slot_id_next++;
    M2C_FIELD(entry, M2C_UNK **, 0) = &menu_entry_vtable;
    d_list_init(entry + MENU_ENTRY_CHILD_LIST);
    srcX = *(s32 *)((u8 *)source + 4);
    fx_copy((int)(entry + ARTILLERY_EFFECT_VAL0), &srcX);
    srcY = *(s32 *)((u8 *)source + 8);
    fx_copy((int)(entry + ARTILLERY_EFFECT_VAL1), &srcY);
    M2C_FIELD(entry, u8 *, MENU_ENTRY_TARGET_POS) = M2C_FIELD(flags, u8 *, 0);
    M2C_FIELD(entry, u8 *, MENU_ENTRY_TARGET_POS + 1) = M2C_FIELD(flags, u8 *, 1);
    value = *valuePtr;
    fx_copy((int)(entry + ARTILLERY_EFFECT_VAL2), &value);
    M2C_FIELD(entry, s32 *, 104) = 0;
    M2C_FIELD(entry, s32 *, MENU_ENTRY_STATE) = 0;
    M2C_FIELD(entry, s32 *, MENU_ENTRY_SPRITE_LIST) = effect_alloc(4, &menu_entry_effect_pool, 176);
    return self;
}

/* Non-deleting destructor (menu-entry vtable slot 0): reinstalls the menu vtable,
 * pops and destroys every child in the embedded +72 d-list, releases the sprite
 * resource at +92 through its vtable destroy slot, and empties the list.
 * NOTE (same execution): menu_entry_destroy_and_free runs this identical teardown
 * but also calls effect_free(entry); roar_effect_slot_01 and
 * space_laser_effect_slot_01 repeat it with other vtables and field offsets. */
void *menu_entry_destroy(void *entry) {
    void *effect_find_by_id(s32);
    void d_list_destructor(void *);
    void *d_list_pop_front(void *);
    extern M2C_UNK menu_entry_vtable;
    void *child;
    void *resource;

    M2C_FIELD(entry, M2C_UNK **, 0) = &menu_entry_vtable;
    if (M2C_FIELD(entry, s32 *, MENU_ENTRY_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_front((u8 *)entry + MENU_ENTRY_CHILD_LIST);
            if (child != NULL) {
                (*(void (**)(void *))(*(s32 *)child + 4))(child);
            }
        } while (M2C_FIELD(entry, s32 *, MENU_ENTRY_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    resource = effect_find_by_id(M2C_FIELD(entry, s32 *, MENU_ENTRY_SPRITE_RESOURCE_ID));
    if (resource != NULL) {
        (*(void (**)(void *))(*(s32 *)resource + EFFECT_VTABLE_DESTROY))(resource);
    }
    d_list_destructor((u8 *)entry + MENU_ENTRY_CHILD_LIST);
    return entry;
}

/*
 * Deleting destructor thunk (vtable slot 1): frees the menu-entry object
 * through effect_free and hands the same pointer back to the caller.
 * NOTE (same execution): unit_container_effect_delete, movie_vram_transfer_slot_01
 * and the cxxabiv1 type-info deleting thunks have this exact
 * save-argument / call / restore-and-return shape with a different callee.
 */
void *menu_entry_delete(void *entry) {
    M2C_UNK effect_free();
    effect_free();
    return entry;
}

/* Vtable slot 09 of the hero-start-spell menu entry: hide the entry by raising
 * its hidden bit in the flag byte at +64 (MENU_ENTRY_FLAGS), leaving the other
 * flag bits untouched. NOTE (same execution): e_attack_effect_slot_09 in this
 * file and the other effect slot_09 bit setters raise this same bit on their
 * own objects. */
void hero_start_spell_effect_slot_09(void *entry) {
    M2C_FIELD(entry, u8 *, MENU_ENTRY_FLAGS) = (u8)(M2C_FIELD(entry, u8 *, MENU_ENTRY_FLAGS) | MENU_ENTRY_FLAG_HIDDEN);
}

/*
 * Deleting destructor (menu-entry vtable slot 1): reinstalls the menu vtable,
 * destroys every child in the embedded list at MENU_ENTRY_CHILD_LIST, releases
 * the linked resource at MENU_ENTRY_SPRITE_RESOURCE_ID and frees the entry itself.
 * Same execution: roar_effect_slot_01 and space_laser_effect_slot_01 perform this
 * child-list cleanup, resource release and effect_free with other vtables/fields.
 */
void *menu_entry_destroy_and_free(void *entry) {
    void *effect_find_by_id(s32);
    void d_list_destructor(void *);
    void *d_list_pop_front(void *);
    M2C_UNK effect_free(void *);
    extern M2C_UNK menu_entry_vtable;
    void *child;
    void *resource;

    M2C_FIELD(entry, M2C_UNK **, 0) = &menu_entry_vtable;
    if (M2C_FIELD(entry, s32 *, MENU_ENTRY_CHILD_LIST + D_LIST_COUNT) != 0) {
        do {
            child = d_list_pop_front((u8 *)entry + MENU_ENTRY_CHILD_LIST);
            if (child != NULL) {
                (*(void (**)(void *))(*(s32 *)child + 4))(child);
            }
        } while (M2C_FIELD(entry, s32 *, MENU_ENTRY_CHILD_LIST + D_LIST_COUNT) != 0);
    }
    resource = effect_find_by_id(M2C_FIELD(entry, s32 *, MENU_ENTRY_SPRITE_RESOURCE_ID));
    if (resource != NULL) {
        (*(void (**)(void *))(*(s32 *)resource + EFFECT_VTABLE_DESTROY))(resource);
    }
    d_list_destructor((u8 *)entry + MENU_ENTRY_CHILD_LIST);
    effect_free(entry);
    return entry;
}

/*
 * Creates a 3D-billboard menu entry (setup handler for effect kinds 37/39):
 * allocates one MENU_ENTRY_ALLOC_SIZE block from menu_entry_effect_pool, copies
 * the caller's value and runs the menu_entry_init constructor on it.
 * Same execution: func_02012988, tracking_effect_spawn and upgrade_effect_spawn are the same
 * allocate-then-construct factory with other sizes, tags and constructors.
 */
void menu_entry_create(void *source, u8 *flags, s32 *valuePtr) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void *menu_entry_init(void *, void *, u8 *, s32 *);
    extern M2C_UNK menu_entry_effect_pool;
    s32 value;
    s32 obj;

    obj = effect_alloc(MENU_ENTRY_ALLOC_SIZE, &menu_entry_effect_pool, 198);
    if (obj == 0) {
        return;
    }
    value = *valuePtr;
    menu_entry_init(obj, source, flags, &value);
}

/* Creates the entry's shared sprite billboard (E_ATTACK_GRAPHIC_ALT when the
 * type is MENU_ENTRY_TYPE_ALT, else E_ATTACK_GRAPHIC_BASE), caches it at
 * MENU_ENTRY_SPRITE_LIST and hands it to every child of MENU_ENTRY_CHILD_LIST:
 * each child's parent-list back-pointer is set and its render quad is sized
 * from the texture header at +4/+6. Same execution: upgrade_effect_slot_02,
 * artillery_effect_slot_02 and freeze_effect_slot_02 run the same per-child
 * quad/extent setup with other graphic ids and field offsets. */
void menu_entry_setup_children(void *self) {
    void sprite_init_quad_descriptor(void *, void *, void *, s8, u16, s32, u8, u8, u8);
    void *get_widget_anim(M2C_UNK, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK init_byte_board_pos(M2C_UNK *, u8, u8);
    void *child;
    void **spriteList;
    u8 *textureHeader;
    u8 quad[12];
    u8 boardPos[8];
    s32 boardY;
    s32 boardX;

    *M2C_FIELD(self, void ***, MENU_ENTRY_SPRITE_LIST) = get_widget_anim(M2C_FIELD(self, s32 *, MENU_ENTRY_TYPE) == MENU_ENTRY_TYPE_ALT ? E_ATTACK_GRAPHIC_ALT : E_ATTACK_GRAPHIC_BASE, 0);
    child = M2C_FIELD(self, void **, MENU_ENTRY_FIRST_CHILD);
    if (child == NULL) {
        return;
    }
    do {
        spriteList = M2C_FIELD(self, void ***, MENU_ENTRY_SPRITE_LIST);
        M2C_FIELD(child, void ***, MENU_CHILD_SPRITE_PARENT_LIST) = spriteList;
        if (spriteList != NULL) {
            textureHeader = *(u8 **)*spriteList;
            boardX = 0;
            boardY = 0;
            vector2f_init_xy(quad, &boardX, &boardY);
            init_byte_board_pos(boardPos, *(u16 *)(textureHeader + 4), *(u16 *)(textureHeader + 6));
            sprite_init_quad_descriptor((u8 *)child + MENU_CHILD_SPRITE_RENDER, quad, boardPos, 31, 0, (s32)*spriteList, 0, 0, 0);
        }
        child = M2C_FIELD(child, void **, 4);
    } while (child != NULL);
}

/* Vtable slot 03 for the e-attack effect: clear its parent sprite list at
 * MENU_ENTRY_SPRITE_LIST, then clear each child billboard's parent-list link at
 * MENU_CHILD_SPRITE_PARENT_LIST. The child list itself is left intact.
 * NOTE (same execution): byte-identical to freeze_effect_slot_03 and
 * bridge_construction_effect_slot_03; upgrade_effect_slot_03 clears the same
 * links at its own offsets (+84/+12). */
void e_attack_effect_slot_03(void *entry) {
    void *child;

    *M2C_FIELD(entry, s32 **, MENU_ENTRY_SPRITE_LIST) = 0;
    child = M2C_FIELD(entry, void **, MENU_ENTRY_FIRST_CHILD);
    if (child == NULL) {
        return;
    }
    do {
        M2C_FIELD(child, s32 *, MENU_CHILD_SPRITE_PARENT_LIST) = 0;
        child = M2C_FIELD(child, void **, D_LIST_NODE_NEXT);
    } while (child != NULL);
}

/* Spawns the ring of marker billboards for an attack spell: copies the target
 * tile and lifetime from the spell into the effect entry, then allocates eight
 * child billboards at evenly spaced angles (a full turn divided by eight),
 * positions each from cos/sin of its angle scaled by the spacing argument, tints
 * it white and appends it to the entry's child list.
 * Same execution: func_02014e20 builds this identical ring with the same entry
 * offsets and helpers, only the veneer symbol names differ. */
void spawn_spell_marker_burst(void *self, void *targetPos, s32 spacing, s32 lifetime) {
    void fx_div_by_whole(void *, void *, s32);
    void fx_cos(void *, void *);
    void fx_mul12_scale_whole_to_result_thunk(void *, void *, s32);
    void fx_sin(void *, void *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void vec2_scale(void *, void *, void *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    void fx_pos_init_from_entity(void *, void *);
    void sprite_set_shade(void *, s32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void d_list_push_back(void *, void *);
    M2C_UNK fx_accumulate(M2C_UNK *, void *, s32 *);
    extern M2C_UNK menu_entry_effect_pool;

    u8 offsetVec[12];
    u8 unitVec[12];
    u8 childPos[12];
    s32 angleStep;
    s32 angle;
    s32 radius;
    s32 fullTurn;
    s32 spacingScaled;
    s32 cosAngle;
    s32 cosValue;
    s32 cosScaled;
    s32 cosComponent;
    s32 sinAngle;
    s32 sinValue;
    s32 sinScaled;
    s32 sinComponent;
    u8 whiteColor[8];
    s32 angleStepCopy;
    s32 angleAccum;
    s32 childIndex;
    s32 child;

    *(u8 *)((u8 *)self + MENU_ENTRY_TARGET_POS) = *(u8 *)targetPos;
    *(u8 *)((u8 *)self + MENU_ENTRY_TARGET_POS + 1) = *((u8 *)targetPos + 1);
    *(s32 *)((u8 *)self + MENU_ENTRY_LIFETIME) = lifetime;
    fullTurn = FX_ANGLE_FULL_TURN;
    fx_div_by_whole(&angleStep, &fullTurn, MENU_MARKER_BURST_COUNT);
    angle = 0;
    spacingScaled = spacing << 12;
    fx_div_by_whole(&radius, &spacingScaled, lifetime);
    childIndex = 0;
    do {
        cosAngle = angle;
        fx_cos(&cosValue, &cosAngle);
        fx_mul12_scale_whole_to_result_thunk(&cosScaled, &cosValue, 8);
        fx_mul12_scale_whole_to_result_thunk(&cosComponent, &cosScaled, 3);
        sinAngle = angle;
        fx_sin(&sinValue, &sinAngle);
        fx_mul12_scale_whole_to_result_thunk(&sinScaled, &sinValue, 8);
        fx_mul12_scale_whole_to_result_thunk(&sinComponent, &sinScaled, 2);
        vector2f_init_xy((M2C_UNK *)unitVec, &cosComponent, &sinComponent);
        vec2_scale(offsetVec, unitVec, &radius);
        child = effect_alloc(112, &menu_entry_effect_pool, 257);
        if (child != 0) {
            fx_pos_init_from_entity(childPos, offsetVec);
            child = (s32)menu_entry_child_init((void *)child, *(s32 *)((u8 *)self + MENU_ENTRY_SPRITE_LIST), (s32 *)childPos, lifetime);
        }
        sprite_set_shade((u8 *)child + 12, 31);
        color3_init(whiteColor, 31, 31, 31);
        sprite_set_rgb555((u8 *)child + 12, whiteColor);
        d_list_push_back((u8 *)self + MENU_ENTRY_CHILD_LIST, (void *)child);
        angleStepCopy = angleStep;
        fx_accumulate((M2C_UNK *)&angleAccum, &angle, &angleStepCopy);
        childIndex++;
    } while (childIndex < MENU_MARKER_BURST_COUNT);
}

/*
 * Constructs one child billboard of a 3D menu marker: installs the d_list_item
 * and menu_entry_child vtables, zero-fills the embedded 60-byte render quad and
 * both fixed-point vectors, links the parent sprite list, then copies the zero
 * position and the caller's target pair and stores the lifetime.
 * NOTE (same execution): spawn_animation_sprite_construct builds the near-identical
 * unit trajectory sprite with three vectors and extra render fields.
 */
void *menu_entry_child_init(void *child, s32 parentList, s32 *sourcePos, s32 lifetime) {
    M2C_UNK mem_fill_words(M2C_UNK, void *, M2C_UNK);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    M2C_UNK fx_copy(s32, s32 *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK menu_entry_child_vtable;
    M2C_UNK zeroVec[3];
    s32 zeroX, zeroY, zeroVecY, zeroVecX, targetY, targetX;

    M2C_FIELD(child, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(child, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(child, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(child, M2C_UNK **, 0) = &menu_entry_child_vtable;
    mem_fill_words(0, child + MENU_CHILD_SPRITE_RENDER, 60);
    fx_vec_init(child + MENU_CHILD_SPRITE_POS_VEC);
    fx_vec_init(child + MENU_CHILD_SPRITE_TARGET_VEC);
    M2C_FIELD(child, s32 *, MENU_CHILD_SPRITE_PARENT_LIST) = parentList;
    M2C_FIELD(child, u8 *, MENU_CHILD_SPRITE_FLAG) = 0;
    M2C_FIELD(child, s32 *, MENU_CHILD_SPRITE_LINK) = 0;
    zeroX = 0;
    zeroY = 0;
    vector2f_init_xy(zeroVec, &zeroX, &zeroY);
    zeroVecX = zeroVec[1];
    fx_copy(child + MENU_CHILD_SPRITE_POS_X, &zeroVecX);
    zeroVecY = zeroVec[2];
    fx_copy(child + MENU_CHILD_SPRITE_POS_Y, &zeroVecY);
    targetX = sourcePos[1];
    fx_copy(child + MENU_CHILD_SPRITE_TARGET_X, &targetX);
    targetY = sourcePos[2];
    fx_copy(child + MENU_CHILD_SPRITE_TARGET_Y, &targetY);
    M2C_FIELD(child, s32 *, MENU_CHILD_SPRITE_LIFETIME) = lifetime;
    return child;
}

/*
 * Likely name: MenuEntry_Update
 * Per-frame state machine for the entry (state at +108):
 *   case 0 - create the sprite resource (+92: id 21 for type 37, else 23) and
 *            advance to state 1 once the resource exists;
 *   case 1 - decrement the lifetime counter at +112 and release the resource
 *            when it expires, moving to state 4;
 *   case 4 - set the visible bit (bit 0) of the flag byte at +64.
 * It then walks the child list at +76: each child's timer at +104 is
 * decremented, its quad is updated from the embedded transforms and children
 * whose timer expired are removed. Returns bit 0 of the flag byte at +64.
 */
#pragma cplusplus on
/* Per-frame update of a menu/attack-effect entry: drive the sprite resource
 * through init -> wait -> visible, then advance every child billboard's transform
 * and drop children whose timer ran out.  Returns bit 0 of the entry's flag byte.
 * NOTE (same execution): the child transform/expiry walk is the same execution as
 * the other billboard effect updates, and d_list_remove followed by the child's
 * virtual destructor is the same removal step as the entry destructors here. */
extern "C" u32 menu_entry_update(void *self) {
    M2C_UNK fx_accumulate(M2C_UNK *, void *, s32 *);
    M2C_UNK fx_angle_add_deg(M2C_UNK *, void *, s32);
    M2C_UNK sprite_set_pos(void *, void *);
    M2C_UNK sprite_set_angle_from_fx_degrees(void *, void *);
    void *effect_find_by_id(s32);
    s32 effect_create(s32, void *);
    M2C_UNK d_list_remove(void *, void *);
    s32 velX;
    M2C_UNK posAccumX;
    s32 velY;
    M2C_UNK posAccumY;
    s32 turnAccum;
    s32 state;
    s32 resourceId;
    s32 lifetime;
    s32 removeChild;
    void *resource;
    void *child;
    void *nextChild;
    s32 childTimer;

    state = *(s32 *)((u8 *)self + MENU_ENTRY_STATE);
    switch (state) {
    case MENU_ENTRY_INIT:
        if (*(s32 *)((u8 *)self + MENU_ENTRY_TYPE) == MENU_ENTRY_TYPE_ALT) {
            *(s32 *)((u8 *)self + MENU_ENTRY_SPRITE_RESOURCE_ID) = effect_create(21, (u8 *)self + MENU_ENTRY_TARGET_POS);
        } else {
            *(s32 *)((u8 *)self + MENU_ENTRY_SPRITE_RESOURCE_ID) = effect_create(23, (u8 *)self + MENU_ENTRY_TARGET_POS);
        }
        resource = effect_find_by_id(*(volatile s32 *)((u8 *)self + MENU_ENTRY_SPRITE_RESOURCE_ID));
        if (resource != NULL) {
            (*(void (**)(void *))(*(s32 *)resource + 32))(resource);
            *(s32 *)((u8 *)self + MENU_ENTRY_STATE) = MENU_ENTRY_WAIT;
        }
        /* fallthrough */
    case MENU_ENTRY_WAIT:
        lifetime = *(s32 *)((u8 *)self + MENU_ENTRY_LIFETIME) - 1;
        *(s32 *)((u8 *)self + MENU_ENTRY_LIFETIME) = lifetime;
        if (lifetime <= 0) {
            resource = effect_find_by_id(*(s32 *)((u8 *)self + MENU_ENTRY_SPRITE_RESOURCE_ID));
            if (resource != NULL) {
                (*(void (**)(void *))(*(s32 *)resource + 36))(resource);
                *(s32 *)((u8 *)self + MENU_ENTRY_SPRITE_RESOURCE_ID) = -1;
            }
            *(s32 *)((u8 *)self + MENU_ENTRY_STATE) = MENU_ENTRY_VISIBLE;
        }
        break;
    case MENU_ENTRY_VISIBLE:
        *(u8 *)((u8 *)self + MENU_ENTRY_FLAGS) = (*(u8 *)((u8 *)self + MENU_ENTRY_FLAGS) & ~1) | 1;
        break;
    default:
        break;
    }

    if (*(s32 *)((u8 *)self + MENU_ENTRY_STATE) != 0) {
        child = *(void **)((u8 *)self + MENU_ENTRY_FIRST_CHILD);
        if (child != NULL) {
            do {
                childTimer = *(s32 *)((u8 *)child + MENU_CHILD_SPRITE_LIFETIME);
                nextChild = *(void **)((u8 *)child + D_LIST_NODE_NEXT);
                *(s32 *)((u8 *)child + MENU_CHILD_SPRITE_LIFETIME) = childTimer - 1;
                if (childTimer > 0) {
                    *(u8 *)((u8 *)child + MENU_CHILD_SPRITE_FLAG) = 1;
                    goto RUN;
                }
                *(u8 *)((u8 *)child + MENU_CHILD_SPRITE_FLAG) = 0;
                removeChild = 1;
                goto SKIP;
            RUN:
                sprite_set_angle_from_fx_degrees((u8 *)child + MENU_CHILD_SPRITE_RENDER, (u8 *)child + 76);
                sprite_set_pos((u8 *)child + MENU_CHILD_SPRITE_RENDER, (u8 *)child + MENU_CHILD_SPRITE_POS_VEC);
                velX = *(s32 *)((u8 *)child + 96);
                fx_accumulate(&posAccumX, (u8 *)child + MENU_CHILD_SPRITE_POS_X, &velX);
                velY = *(s32 *)((u8 *)child + 100);
                fx_accumulate(&posAccumY, (u8 *)child + MENU_CHILD_SPRITE_POS_Y, &velY);
                if (*(s32 *)((u8 *)child + MENU_CHILD_SPRITE_LIFETIME) & 1) {
                    fx_angle_add_deg(&turnAccum, (u8 *)child + 76, 1119092736);
                    if (*(s32 *)((u8 *)child + 76) > FX_ANGLE_QUARTER_TURN) {
                        *(s32 *)((u8 *)child + 76) = 0;
                    }
                }
                removeChild = 0;
            SKIP:
                if (removeChild != 0) {
                    d_list_remove((u8 *)self + MENU_ENTRY_CHILD_LIST, child);
                    if (child != NULL) {
                        ((ListEntryVirtual *)child)->f1();
                    }
                }
                child = nextChild;
            } while (nextChild != NULL);
        }
    }
    return (u32)(*(u8 *)((u8 *)self + MENU_ENTRY_FLAGS) << 31) >> 31;
}
#pragma cplusplus off
/* Sets bit 1 (EFFECT_FLAG_ACTIVE) of the hero-start-spell effect's shared status
 * flag byte at +64, enabling its slot draw pass. NOTE (same execution):
 * e_attack_effect_slot_08 in this file, artillery_effect_slot_08,
 * cluster_bomb_effect_slot_08 and the other *_effect_slot_08 setters raise the
 * same flag with the identical ldrb/orr/strb sequence. */
void hero_start_spell_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8) (M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_FLAG_ACTIVE);
}

/*
 * Likely name: MenuEntry_Render
 * Draw pass (vtable slot 05) for the e_attack menu/effect entry. It culls the
 * entry against the view, uploads the shared sprite texture, programs the GX
 * FIFO registers (GX_FIFO_440..GX_FIFO_470) with the screen origin, then walks
 * the child billboards at +76: each active child's quad is sized from its
 * texture header, given the sprite's palette id and submitted with sprite_submit_state_single.
 * NOTE (same execution): lightning_bolt_effect_slot_05, fire_ball_effect_slot_05,
 * roar_effect_slot_05, coconut_storm_effect_slot_05 and
 * space_laser_effect_slot_05 run this same draw pipeline; only constants and
 * child field offsets differ.
 */
void e_attack_effect_slot_05(void *self) {
    extern void *g_game_state_root;
    extern u8 g_sprite_upload_buffer[];
    u8 spriteInfo[12];
    s16 screenPos[4];
    u8 quadSize[8];
    void *spriteManager;
    void *child;
    u32 height;
    u32 width;
    void *texture;
    void *textureList;
    void *textureAtlas;
    s32 screenX, screenY;
    void **spriteHandle;

    point2d_init(screenPos);
    if (!is_world_point_visible(self + 16, screenPos)) return;
    spriteManager = M2C_FIELD(g_game_state_root, void **, 192);
    if (!is_sprite_palette_ready(self, spriteManager)) return;
    palette_ref_init(spriteInfo, spriteManager);
    textureAtlas = M2C_FIELD(M2C_FIELD(spriteInfo, void **, 8), void **, 56);
    palette_ref_drop(spriteInfo);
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
    child = M2C_FIELD(self, void **, 76);
    if (child != NULL) {
        do {
            if (M2C_FIELD(child, u8 *, 108) && (spriteHandle = M2C_FIELD(child, void ***, 72)) != NULL && (textureList = *spriteHandle) != NULL) {
                sprite_configure_render(child + 12, textureList, 0);
                texture = *(void **)textureList;
                width = M2C_FIELD(texture, u16 *, 4);
                height = M2C_FIELD(texture, u16 *, 6);
                if (width > 8) width = (u16)(width - 1);
                if (height > 8) height = (u16)(height - 1);
                init_byte_board_pos(quadSize, width & 255, height & 255);
                sprite_set_size_from_byte_pos(child + 12, quadSize);
                M2C_FIELD(child, s32 *, 40) = M2C_FIELD(texture, s16 *, 0) << 12;
                M2C_FIELD(child, s32 *, 44) = M2C_FIELD(texture, s16 *, 2) << 12;
                M2C_FIELD(child, s32 *, 48) = (M2C_FIELD(texture, s16 *, 0) + width) << 12;
                M2C_FIELD(child, s32 *, 52) = (M2C_FIELD(texture, s16 *, 2) + height) << 12;
                M2C_FIELD(child, u16 *, 36) = M2C_FIELD(textureList, u8 *, 15);
                *(volatile u32 *)GX_FIFO_444 = 0;
                sprite_submit_state_single(child + 12);
                *(volatile u32 *)GX_FIFO_448 = 1;
            }
            child = M2C_FIELD(child, void **, 4);
        } while (child != NULL);
    }
    *(volatile u32 *)GX_FIFO_448 = 1;
}

/*
 * Likely name: MenuEntry_Base_Init
 * Constructor for the shared entry base (vtable menu_entry_vtable): installs the
 * base vtables, stores the type at +12 and initializes the embedded vectors at
 * +16/+40, the text buffer at +56 and the child list at +72.
 */
M2C_UNK menu_entry_base_init(s32 self, M2C_UNK type) {
    M2C_UNK d_list_init(void *);
    M2C_UNK fx_vec_init(void *);
    M2C_UNK point2d_init(void *);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK menu_entry_vtable;
    void *entry = (void *)self;

    /* Shared base constructor for the billboard menu entries: chain the vtable
     * from d_list_item through base_effect to menu_entry, store the entry type,
     * and zero the two fixed-point vectors, the board point, the sprite list
     * and the child list. NOTE (same execution): space_laser_effect_init_base, roar_effect_construct,
     * generic_explosion_effect_init_base and func_020197d4 are identical apart from the final vtable. */
    M2C_FIELD(entry, M2C_UNK **, 0) = &vtable_d_list_item;
    M2C_FIELD(entry, s32 *, D_LIST_NODE_NEXT) = 0;
    M2C_FIELD(entry, s32 *, D_LIST_NODE_PREV) = 0;
    M2C_FIELD(entry, M2C_UNK **, 0) = &base_effect_vtable;
    M2C_FIELD(entry, s32 *, MENU_ENTRY_TYPE) = type;
    fx_vec_init((u8 *)entry + ARTILLERY_EFFECT_POS0);
    fx_vec_init((u8 *)entry + ARTILLERY_EFFECT_POS1);
    point2d_init((u8 *)entry + ARTILLERY_EFFECT_BOARD_POS);
    M2C_FIELD(entry, M2C_UNK **, 0) = &menu_entry_vtable;
    M2C_FIELD(entry, s32 *, MENU_ENTRY_SPRITE_LIST) = 0;
    d_list_init((u8 *)entry + MENU_ENTRY_CHILD_LIST);
    return self;
}

/* Allocates one base billboard menu entry from menu_entry_effect_pool and runs
 * menu_entry_base_init with the caller's entry type; returns immediately if the
 * allocation fails. Registered for effect kinds 37 and 39.
 * Same execution: menu_entry_create uses the same allocate-then-construct body
 * with the full menu_entry_init constructor. */
void menu_entry_base_create(M2C_UNK type) {
    M2C_UNK menu_entry_base_init(s32, M2C_UNK);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK menu_entry_effect_pool;
    s32 entry;

    entry = effect_alloc(MENU_ENTRY_ALLOC_SIZE, &menu_entry_effect_pool, 385);
    if (entry == 0) {
        return;
    }
    menu_entry_base_init(entry, type);
}

/*
 * Vtable slot 00 of the e-attack menu-entry animation class: a no-op virtual
 * method (the class has no per-slot teardown/update here), kept so the vtable
 * layout stays intact.
 * SAME EXECUTION as the other empty vtable stubs (crab_swarm_animation_slot_00,
 * draw_box_effect_slot_03, sim_combat_hold_position_entity_command_slot_05):
 * just `bx lr`.
 */
void e_attack_animation_slot_00(void) {

}

/*
 * Vtable slot 09 of the e-attack effect: raise EFFECT_FLAG_STATE in the
 * effect's EffectDrawFlags byte at ARTILLERY_EFFECT_FLAGS (+64), leaving the
 * other draw flags untouched.
 * NOTE (same execution): cluster_bomb_effect_slot_09, victory_effect_slot_09
 * and the other effects' slot_09 handlers raise this same bit on their own
 * effect objects.
 */
void e_attack_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) = (u8) (M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 for the e-attack effect: raise EFFECT_FLAG_ACTIVE (bit 1) in
 * the effect's shared ARTILLERY_EFFECT_FLAGS draw-flag byte at +64 so it is drawn.
 * NOTE (same execution): arrow_volley_effect_slot_08, artillery_effect_slot_08,
 * bridge_construction_effect_slot_08, coconut_storm_effect_slot_08 and the other
 * *_effect_slot_08 setters raise this same flag with the same load/orr/store
 * sequence on their own objects; slot_09 raises EFFECT_FLAG_STATE instead. */
void e_attack_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, ARTILLERY_EFFECT_FLAGS) | EFFECT_FLAG_ACTIVE);
}

/*
 * menu_entry_alt_init - constructor for the earth-quake effect's 3D billboard
 * menu entry (vtable menu_entry_alt_vtable): installs the base vtables, zeroes
 * the vectors at +16/+40 and the text buffer at +56, clears the flag bits at
 * +64, takes a slot id from g_effect_slot_id_next, copies the source position
 * pair and the two flag bytes, creates the glyph resource at +76 and clears the
 * matching per-slot entry in g_earth_quake_slot_angles.
 * NOTE (same execution): menu_entry_init (MenuEntry_Init) and effect_object_init run
 * this same constructor sequence with different vtables and field offsets.
 */
M2C_UNK menu_entry_alt_init(s32 self, M2C_UNK source, M2C_UNK flags, s32 *valuePtr) {
    int vector2f_init_xy(int *, int *, int *);
    void make_board_pos(void *, M2C_UNK, M2C_UNK);
    int fx_copy(int, int *);
    s32 effect_create(s32, void *);
    void *effect_find_by_id();
    extern M2C_UNK vtable_d_list_item, base_effect_vtable, g_effect_slot_id_next, menu_entry_alt_vtable;
    extern u16 g_earth_quake_slot_angles[];
    u8 *entry = (u8 *)self;
    u8 *posField;
    s32 fieldValue, vec2Y, vec2X, vec1Y, vec1X, srcY, srcX, slotId;
    void *resource;
    *(M2C_UNK *)entry = &vtable_d_list_item;
    M2C_FIELD(entry, s32 *, 4) = 0;
    M2C_FIELD(entry, s32 *, 8) = 0;
    *(M2C_UNK *)entry = &base_effect_vtable;
    M2C_FIELD(entry, s32 *, 12) = 0;
    vec1X = 0; vec1Y = 0;
    vector2f_init_xy((int *)(entry + 16), &vec1X, &vec1Y);
    M2C_FIELD(entry, s32 *, 28) = 0;
    M2C_FIELD(entry, s32 *, 32) = 0;
    vec2X = 0; vec2Y = 0;
    vector2f_init_xy((int *)(entry + 40), &vec2X, &vec2Y);
    M2C_FIELD(entry, u16 *, 52) = 0;
    make_board_pos(entry + 56, 0, 0);
    M2C_FIELD(entry, u8 *, 64) &= ~1;
    M2C_FIELD(entry, u8 *, 64) &= ~2;
    M2C_FIELD(entry, u8 *, 64) &= ~4;
    M2C_FIELD(entry, u8 *, 64) &= ~8;
    slotId = (s32)g_effect_slot_id_next;
    g_effect_slot_id_next = (M2C_UNK)(slotId + 1);
    M2C_FIELD(entry, s32 *, 36) = slotId;
    *(M2C_UNK *)entry = &menu_entry_alt_vtable;
    srcX = *(s32 *)((u8 *)source + 4);
    fx_copy((int)(entry + 20), &srcX);
    srcY = *(s32 *)((u8 *)source + 8);
    fx_copy((int)(entry + 24), &srcY);
    posField = entry + 28;
    posField[37] = *(u8 *)flags;
    posField[38] = *((u8 *)flags + 1);
    fieldValue = *valuePtr;
    fx_copy((int)posField, &fieldValue);
    M2C_FIELD(entry, s32 *, 68) = 0;
    M2C_FIELD(entry, u8 *, 72) = 0;
    M2C_FIELD(entry, s32 *, 76) = effect_create(9, entry + 65);
    resource = effect_find_by_id();
    if (resource != NULL) {
        (*(void (***)(void *))resource)[8](resource);
    }
    g_earth_quake_slot_angles[M2C_FIELD(entry, u32 *, 36) % 3] = 0;
    return (M2C_UNK)self;
}

/*
 * MenuEntry_Alt_Destroy: destructor for the earth-quake effect's menu entry
 * (menu_entry_alt_vtable): resets the shared field-state cursor to board position
 * (0,0), releases the glyph resource at +76, clears the slot-id entry in
 * g_earth_quake_slot_angles and returns the object without freeing it.
 * NOTE (same execution): identical to earth_quake_effect_slot_01 apart from the
 * trailing effect_free call; the cursor reset, resource release and slot clear
 * are byte-for-byte the same.
 */
void *earth_quake_effect_slot_00(void *self) {
    void make_board_pos(void *, M2C_UNK, M2C_UNK);
    void *effect_find_by_id(s32);
    extern M2C_UNK menu_entry_alt_vtable;
    extern void *gp_field_state;
    extern u16 g_earth_quake_slot_angles[];
    BoardPos pos;
    void *resource;
    void *fieldState;

    M2C_FIELD(self, M2C_UNK **, 0) = &menu_entry_alt_vtable;
    fieldState = gp_field_state;
    make_board_pos(&pos, 0, 0);
    M2C_FIELD(fieldState, s16 *, 98) = pos.x;
    M2C_FIELD(fieldState, s16 *, 100) = pos.y;
    M2C_FIELD(fieldState, u8 *, 92) = 1;
    resource = effect_find_by_id(M2C_FIELD(self, s32 *, 76));
    if (resource != NULL) {
        (*(void (**)(void *))(*(s32 *)resource + 36))(resource);
    }
    g_earth_quake_slot_angles[M2C_FIELD(self, u32 *, 36) % 3] = 0;
    return self;
}

/*
 * Likely name: MenuEntry_Alt_DestroyAndFree
 * Destructor for the earth-quake effect's menu entry (menu_entry_alt_vtable):
 * resets the shared field-state cursor to board position (0,0), releases the
 * glyph resource at +76, clears the slot-id entry in g_earth_quake_slot_angles and
 * finally frees the object with effect_free.
 * NOTE (same execution): identical to earth_quake_effect_slot_00 apart from the
 * trailing effect_free call; the cursor reset, resource release and slot clear
 * are byte-for-byte the same.
 */
void *earth_quake_effect_slot_01(void *self) {
    void make_board_pos(void *, M2C_UNK, M2C_UNK);
    void *effect_find_by_id(s32);
    M2C_UNK effect_free(void *);
    extern M2C_UNK menu_entry_alt_vtable;
    extern void *gp_field_state;
    extern u16 g_earth_quake_slot_angles[];
    BoardPos pos;
    void *resource;
    void *fieldState;

    M2C_FIELD(self, M2C_UNK **, 0) = &menu_entry_alt_vtable;
    fieldState = gp_field_state;
    make_board_pos(&pos, 0, 0);
    M2C_FIELD(fieldState, s16 *, 98) = pos.x;
    M2C_FIELD(fieldState, s16 *, 100) = pos.y;
    M2C_FIELD(fieldState, u8 *, 92) = 1;
    resource = effect_find_by_id(M2C_FIELD(self, s32 *, 76));
    if (resource != NULL) {
        (*(void (**)(void *))(*(s32 *)resource + 36))(resource);
    }
    g_earth_quake_slot_angles[M2C_FIELD(self, u32 *, 36) % 3] = 0;
    effect_free(self);
    return self;
}

/* Kind-29 spawn handler for the earthquake effect's 3D-billboard menu entry:
 * allocate a MENU_ENTRY_ALT_SIZE-byte block, copy the caller's in/out param
 * into a local and hand it, the source position and the flag bytes to
 * menu_entry_alt_init; bail out when the arena cannot allocate.
 * NOTE (same execution): arrow_high_light_effect_setup, crab_swarm_effect_setup,
 * func_0200eb80 and flash_effect_spawn use the same allocate/copy-param/init
 * skeleton with other sizes, tags, ids and init functions.
 */
void menu_entry_alt_setup(M2C_UNK source, M2C_UNK flags, s32 *valuePtr) {
    M2C_UNK menu_entry_alt_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_menu_entry_alt_alloc_tag;
    s32 value;
    s32 obj;

    obj = effect_alloc(MENU_ENTRY_ALT_SIZE, &g_menu_entry_alt_alloc_tag, MENU_ENTRY_ALT_SPAWN_ID);
    if (obj == 0) {
        return;
    }
    value = *valuePtr;
    menu_entry_alt_init(obj, source, flags, &value);
}

