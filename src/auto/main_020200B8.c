/* 60 functions from 0x020200B8 to 0x02021024 (main), found by ds-decomp. */
#include "common.h"

/* Shared setup for spell-icon effect slots: while the effect still belongs to the
 * active entity, position it just off that entity using its direction and offset
 * bytes, then store the requested effect kind and point its label at the matching
 * glyph. Cases 0 and 5 (and the 133/default fallbacks of case 7) execute identically. */
void spell_icons_effect_setup(void *effect, int effectKind) {
    void *get_current_ref(void);
    s32 same_unit_ref(void *, void *);
    void *get_selectable_unit_at_queried_pos(void *);
    void *catalog_get_part_offset(void *);
    void copy_byte_board_pos(void *, void *);
    void init_byte_board_pos(void *, u8, u8);
    void byte_board_pos_scale_8(void *, void *);
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    void spell_icons_effect_set_position(s32, void *);
    void *get_widget_anim(s32, s32);
    SpellIconEffectPos sp;
    s32 glyph = 551;
    s32 useAlt = 1;
    s32 ownedByActive;
    void *entity;
    void *kindDelta;
    u8 entityKind;
    s16 dirX;
    s16 dirY;
    s16 clampedX;
    s16 halfX;
    s16 offsetY;
    s32 lift;

    ownedByActive = same_unit_ref((u8 *)effect + 132, get_current_ref()) == 0;
    if (ownedByActive != 0) {
        entity = get_selectable_unit_at_queried_pos((u8 *)effect + 132);
        if (entity != 0) {
            entityKind = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 352), void **, 8), u8 *, 92);
            kindDelta = (void *)(s32)(entityKind - 5);
            if ((u32)kindDelta <= 1) {
                if (M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u8 *, 24) != 0) {
                    useAlt = 0;
                }
            }
            glyph = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u16 *, 4);
            copy_byte_board_pos(sp.dirOffset, catalog_get_part_offset(M2C_FIELD(entity, void **, 224)));
            {
                u8 b0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u8 *, 30);
                u8 b1 = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u8 *, 31);
                sp.paramA = b0;
                sp.paramB = b1;
                init_byte_board_pos(sp.rawOffset, b0, b1);
            }
            byte_board_pos_scale_8(sp.scaledOffset, sp.rawOffset);
            dirX = (s16)(sp.dirOffset[4] * 24);
            dirY = (s16)(sp.dirOffset[5] * 16);
            clampedX = sp.scaledOffset[4] ? sp.scaledOffset[4] : dirX;
            halfX = (s16)((dirX - clampedX) >> 1);
            offsetY = sp.scaledOffset[5] ? -(s16)sp.scaledOffset[5] : -dirY;
            lift = 0;
            if ((s32)entityKind <= 4) lift = 8;
            else if ((u32)kindDelta <= 1) lift = 20;
            sp.x = halfX << 12;
            sp.y = (offsetY - lift) << 12;
            vector2f_init_xy((M2C_UNK *)sp.posRecord, &sp.x, &sp.y);
            spell_icons_effect_set_position((s32)effect, sp.posRecord);
            *(u16 *)((u8 *)effect + 52) = 100;
        }
    }
    *(int *)((u8 *)effect + 136) = effectKind;
    switch (effectKind) {
    case 0: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1236, 0); return;
    case 1: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1234, 0); return;
    case 2: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1230, 0); return;
    case 3: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1228, 0); return;
    case 4: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1229, 0); return;
    case 5: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1236, 0); return;
    case 6: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1232, 0); return;
    case 7:
        if (glyph == 177) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1219, 0); return; }
        else if (glyph == 133) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1218, 0); return; }
        else if (glyph == 176) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1225, 0); return; }
        else { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1218, 0); return; }
    case 8:
        if (glyph == 175) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1215, 0); return; }
        else if (glyph == 129) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1216, 0); return; }
        else if (glyph == 177) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1226, 0); return; }
        else { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1215, 0); return; }
    case 9:
        if (useAlt) { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1227, 0); return; }
        else { *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1208, 0); return; }
    case 10: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1221, 0); return;
    case 11: *(*(void ***)((u8 *)effect + 68)) = get_widget_anim(1220, 0); return;
    default: return;
    }
}

/* Copies a scratch fixed-point vector's x/y words into the spell-icons effect's
 * auxiliary position vector (fx vec cells FX_VEC_X/FX_VEC_Y), staging each through
 * a stack local for fx_copy. SAME EXECUTION: effect_set_position_fx and particle_system_set_position_fx
 * stage the same two words and call fx_copy into their own effect offsets; only the
 * destination offsets differ, so none is a byte-identical twin. */
void spell_icons_effect_set_position(s32 effect, void *pos) {
    M2C_UNK fx_copy(s32, s32 *);
    s32 posY;
    s32 posX;

    posX = M2C_FIELD(pos, s32 *, FX_VEC_X);
    fx_copy(effect + SPELL_ICONS_BASE_ALT_POS_X, &posX);
    posY = M2C_FIELD(pos, s32 *, FX_VEC_Y);
    fx_copy(effect + SPELL_ICONS_BASE_ALT_POS_Y, &posY);
}

/* Initialize the shared base of a 160-byte spell-icons effect object: install the
 * d-list, base-effect and spell-icons vtables, store the owning kind at +12, and
 * set up the fixed-point vectors at +16/+40, the board cursor at +56, a zeroed
 * 60-byte child/sprite region at +72 and the extra vector at +148.
 * NOTE (same execution): thunder_hammer_effect_init_base (thunder hammer), lightning_bolt_effect_init_base (lightning
 * bolt/monkey swarm) and health_boost_trail_star_effect_init_base (health-boost trail star) build the same
 * skeleton with their own vtables and offsets, as do the *_effect_init_base
 * routines (monkey swarm, crab swarm, bridge construction, forrest spawn, flash). */
M2C_UNK **spell_icons_effect_init_base(effect, owner)
M2C_UNK **effect;
M2C_UNK owner;
{
    void fx_vec_init(void *);
    void point2d_init(void *);
    void mem_fill_words(s32, void *, s32);
    extern M2C_UNK vtable_d_list_item;
    extern M2C_UNK base_effect_vtable;
    extern M2C_UNK spell_icons_effect_vtable;

    *effect = &vtable_d_list_item;
    M2C_FIELD(effect, s32 *, SPELL_ICONS_BASE_NEXT_OFF) = 0;
    M2C_FIELD(effect, s32 *, SPELL_ICONS_BASE_PREV_OFF) = 0;
    *effect = &base_effect_vtable;
    M2C_FIELD(effect, M2C_UNK *, SPELL_ICONS_BASE_KIND_OFF) = owner;
    fx_vec_init((void *)((s32)effect + SPELL_ICONS_BASE_POS_OFF));
    fx_vec_init((void *)((s32)effect + SPELL_ICONS_BASE_ALT_POS_OFF));
    point2d_init((void *)((s32)effect + SPELL_ICONS_BASE_BOARD_POS_OFF));
    *effect = &spell_icons_effect_vtable;
    M2C_FIELD(effect, s32 *, SPELL_ICONS_BASE_DLIST_OBJ_OFF) = 0;
    mem_fill_words(0, (void *)((s32)effect + SPELL_ICONS_BASE_CHILD_LIST_OFF), 60);
    fx_vec_init((void *)((s32)effect + SPELL_ICONS_BASE_EXTRA_VEC_OFF));
    return effect;
}

/* Constructs the heart spell-icon effect: initialises the shared spell-icons base,
 * installs the heart vtable and selects spell-icon kind 2 (the heart glyph). The
 * caller's init value is copied to a stack local for spell_icons_effect_init.
 * NOTE (same execution): spell_icons_sword_effect_construct,
 * spell_icons_hot_wire_effect_construct, spell_icons_tracking_effect_construct,
 * spell_icons_chopping_effect_construct and spell_icons_mining_effect_construct
 * share this init/vtable/setup skeleton; only the vtable and icon kind differ. */
M2C_UNK **spell_icons_heart_effect_construct(M2C_UNK **effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_heart_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *effect = &spell_icons_heart_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_HEART_EFFECT_KIND);
    return effect;
}

/* The original loads &g_spell_icons_effect_alloc_desc into r1 right after the argument saves.
   With the address written straight into the call, MWCC folds it and sinks the
   load below `mov r4,r2`; opt_propagation off plus this local keeps it in the
   original's slot (a plain local, not static: a static pointer would add an
   object and an indirection the original does not have).
  SAME EXECUTION: spell_icons_sword_effect_spawn, spell_icons_trade_wind_effect_spawn,
  spell_icons_mining_effect_spawn, spell_icons_tracking_effect_spawn,
  spell_icons_hot_wire_effect_spawn and spell_icons_chopping_effect_spawn use the
  same allocate-then-construct skeleton with other construct helpers / line ids. */
#pragma opt_propagation off
void spell_icons_heart_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, M2C_UNK);
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    M2C_UNK *allocDesc;
    s32 initValue;
    s32 effect;

    allocDesc = &g_spell_icons_effect_alloc_desc;
    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, allocDesc, 385);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_heart_effect_construct(effect, sourcePos, queryRef, &initValue);
}
#pragma opt_propagation reset
/* Initialize a spell-icons effect in place as a heart icon: run the shared 160-byte
 * spell-icons base initializer, then install the heart vtable at +0.
 * SAME EXECUTION: spell_icons_speed_effect_init_base, spell_icons_sword_effect_init_base,
 * spell_icons_armour_effect_init and the other spell-icon *_init_base helpers are
 * byte-identical apart from the final vtable relocation. */
M2C_UNK **spell_icons_heart_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_heart_effect_vtable;
    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_heart_effect_vtable;
    return effect;
}

/* Base-create callback registered for effect kind 47 (heart spell icon): allocate
 * a SPELL_ICONS_EFFECT_SIZE-byte slot from the shared spell-icons pool and install
 * the heart vtable over its shared base, forwarding the caller's owner ref.
 * NOTE (same execution): spell_icons_speed_base_create, spell_icons_sword_base_create,
 * spell_icons_armour_effect_cleanup and spell_icons_hot_wire_effect_create_from_ref
 * run the same allocate / null-guard / init-base body with a different call-site
 * id and vtable initializer. */
void spell_icons_heart_base_create(M2C_UNK owner) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, SPELL_ICON_HEART_BASE_CREATE_ID);
    if (effect != 0) {
        ((void (*)())spell_icons_heart_effect_init_base)(effect, owner);
    }
}

/* Constructs the speed spell-icon effect (kind 6): initialises the 160-byte effect,
 * installs the speed vtable and selects the speed glyph. NOTE (same execution):
 * spell_icons_heart_effect_construct, spell_icons_sword_effect_construct,
 * spell_icons_mining_effect_construct, spell_icons_tracking_effect_construct,
 * spell_icons_chopping_effect_construct, spell_icons_hot_wire_effect_construct,
 * spell_icons_trade_wind_effect_construct and func_02020884 build the same effect
 * with their own vtables and icon kinds. */
M2C_UNK **spell_icons_speed_effect_construct(M2C_UNK **effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_speed_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *effect = &spell_icons_speed_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_SPEED_EFFECT_KIND);
    return effect;
}

#pragma cplusplus on
extern "C" void func_020206a0(M2C_UNK arg0, M2C_UNK arg1, s32 *arg2) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    M2C_UNK *cls;
    s32 sp0;
    s32 temp_r0;

    cls = &g_spell_icons_effect_alloc_desc;
    temp_r0 = effect_alloc(160, cls, 413);
    if (temp_r0 == 0) {
        return;
    }
    sp0 = *arg2;
    spell_icons_speed_effect_construct((M2C_UNK **)temp_r0, arg0, arg1, &sp0);
}
#pragma cplusplus off
/* Rebuild a spell-icons effect's shared base and install the speed vtable over it,
 * returning the effect. NOTE (same execution): spell_icons_heart_effect_init_base,
 * spell_icons_sword_effect_init_base, spell_icons_tracking_effect_init_base and every
 * other spell_icons_*_effect_init_base call spell_icons_effect_init_base and store
 * their own vtable with this same store-and-return shape. */
M2C_UNK **spell_icons_speed_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_speed_effect_vtable;
    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_speed_effect_vtable;
    return effect;
}

/* Allocate the 160-byte speed spell-icon effect and install the speed vtable
 * over the shared spell-icons base; silently returns when the arena is full.
 * NOTE (same execution): spell_icons_heart_base_create (heart), spell_icons_sword_base_create (sword) and the
 * other registered spell-icon base_create handlers allocate the same object and
 * forward to their own init_base with a different vtable and source line. */
void spell_icons_speed_base_create(M2C_UNK owner) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;

    effect = effect_alloc(160, &g_spell_icons_effect_alloc_desc, 426);
    if (effect == 0) return;
    ((void (*)(M2C_UNK, M2C_UNK))spell_icons_speed_effect_init_base)(effect, owner);
}

/* Constructs a sword spell-icon effect in place: stage the caller's init value on
 * the stack, initialise the shared effect base, install the sword-effect vtable and
 * configure icon kind 1. NOTE (same execution): spell_icons_heart_effect_construct,
 * spell_icons_speed_effect_construct, spell_icons_armour_effect_construct, spell_icons_hot_wire_effect_construct and
 * spell_icons_tracking_effect_construct use this same init/install/setup skeleton;
 * only the vtable and icon kind differ. */
M2C_UNK **spell_icons_sword_effect_construct(M2C_UNK **effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_sword_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *effect = &spell_icons_sword_effect_vtable;
    spell_icons_effect_setup(effect, 1);
    return effect;
}

/* Spawns the sword spell-icon effect (icon kind 1): allocates a
 * SPELL_ICONS_EFFECT_SIZE-byte effect and, on success, copies the caller's init
 * value and hands the effect, source position and query ref to
 * spell_icons_sword_effect_construct. NOTE (same execution): func_020205bc,
 * func_020206a0, spell_icons_armour_effect_spawn and every other spell-icon spawn wrapper in this
 * unit share this allocate-then-construct skeleton; only the construct helper
 * (vtable/icon kind) and the source line passed to effect_alloc differ. */
void spell_icons_sword_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 444);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_sword_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Reinitialise a sword spell-icon effect in place: rebuild the shared spell-icons
 * effect base, then install the sword-effect vtable over it.
 * NOTE (same execution): spell_icons_heart_effect_init_base,
 * spell_icons_speed_effect_init_base, spell_icons_hot_wire_effect_init_base,
 * spell_icons_tracking_effect_init_base, spell_icons_trade_wind_effect_init_base,
 * spell_icons_chopping_effect_init_base, spell_icons_mining_effect_init_base and
 * spell_icons_armour_effect_init are byte-identical twins: each calls
 * spell_icons_effect_init_base then installs its own vtable; only that vtable differs. */
M2C_UNK **spell_icons_sword_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_sword_effect_vtable;

    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_sword_effect_vtable;
    return effect;
}

/* Base-create callback registered alongside spell_icons_sword_effect_spawn for the
 * sword spell-icons effect (kind 5): allocates a SPELL_ICONS_EFFECT_SIZE block from
 * the shared spell-icons arena and, on success, reinitialises it in place through
 * spell_icons_sword_effect_init_base, passing the caller's owner value through.
 * Allocation failure is silently ignored.
 * SAME EXECUTION: spell_icons_speed_base_create, spell_icons_armour_effect_cleanup,
 * spell_icons_trade_wind_base_create, spell_icons_mining_effect_base_create,
 * func_02020630 (heart), func_02020d1c (chopping), func_020208e4, func_020209d0,
 * func_02020abc, func_02020aec, func_02020c64 and func_02020d4c run the same
 * allocate-then-init-base skeleton with a different vtable and call-site id. */
void spell_icons_sword_base_create(M2C_UNK owner) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 456);
    if (effect == 0) return;
    ((void (*)(M2C_UNK, M2C_UNK))spell_icons_sword_effect_init_base)(effect, owner);
}

/* Spawns the armour spell-icon effect (effect handler 6): allocates a
 * SPELL_ICONS_EFFECT_SIZE-byte effect and hands it to the armour construct
 * helper spell_icons_armour_effect_construct, which installs vtable spell_icons_armour_effect_vtable and icon kind 5.
 * NOTE (same execution): spell_icons_heart_effect_spawn, func_020206a0, spell_icons_sword_effect_spawn,
 * spell_icons_hot_wire_effect_spawn, spell_icons_tracking_effect_spawn, spell_icons_trade_wind_effect_spawn, spell_icons_chopping_effect_spawn and spell_icons_mining_effect_spawn
 * use this same allocate-then-construct skeleton with their own vtables/kinds. */
void spell_icons_armour_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    M2C_UNK spell_icons_armour_effect_construct(s32, M2C_UNK, M2C_UNK, s32 *);
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 465);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_armour_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Constructs the armour spell-icon effect: stages the caller's init value, runs the
 * shared spell-icons init, installs the armour vtable and selects icon kind 5.
 * NOTE (same execution): spell_icons_heart_effect_construct,
 * spell_icons_sword_effect_construct, spell_icons_tracking_effect_construct,
 * spell_icons_mining_effect_construct and spell_icons_chopping_effect_construct
 * share this init/vtable/setup skeleton; only the vtable and icon kind differ. */
s32 spell_icons_armour_effect_construct(M2C_UNK effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_armour_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *(M2C_UNK **)effect = &spell_icons_armour_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_ARMOUR_EFFECT_KIND);
    return effect;
}

/* Base-initialise the armour spell-icon effect: run the shared spell-icons base
 * setup, then install the armour vtable over it. NOTE (same execution):
 * spell_icons_heart_effect_init_base and the other spell-icons *_effect_init_base
 * helpers run this same init-then-install-vtable sequence with their own vtables. */
M2C_UNK **spell_icons_armour_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_armour_effect_vtable;
    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_armour_effect_vtable;
    return effect;
}

/* Cleanup handler for spell-icon effect kind 6 (armour): allocate a fresh
 * SPELL_ICONS_EFFECT_SIZE-byte effect block from the shared spell-icons arena,
 * then reinitialise it in place with the armour vtable, passing the caller's
 * owner value through to the init helper. Allocation failure is ignored.
 * NOTE (same execution): spell_icons_heart_base_create (heart), spell_icons_speed_base_create
 * (speed) and spell_icons_sword_base_create (sword) run the same allocate-then-init cleanup with
 * a different call-site id and init helper. */
void spell_icons_armour_effect_cleanup(M2C_UNK **owner) {
    s32 effectBlock;
    extern M2C_UNK g_spell_icons_effect_alloc_desc;

    effectBlock = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 485);
    if (effectBlock == 0) return;
    ((void (*)(s32, M2C_UNK **))spell_icons_armour_effect_init_base)(effectBlock, owner);
}

/* Spawns the hot-wire spell-icon effect (effect handler 8): allocates a
 * SPELL_ICONS_EFFECT_SIZE-byte effect and hands it to
 * spell_icons_hot_wire_effect_construct, which installs the hot-wire vtable and
 * icon kind 7. NOTE (same execution): spell_icons_heart_effect_spawn,
 * spell_icons_sword_effect_spawn, spell_icons_armour_effect_spawn,
 * spell_icons_tracking_effect_spawn, spell_icons_trade_wind_effect_spawn and
 * victory_effect_spawn use this same allocate-then-construct skeleton with
 * their own effect tags, ids and construct helpers. */
void spell_icons_hot_wire_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK g_spell_icons_effect_file_tag;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_file_tag, 495);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_hot_wire_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Constructs the hot-wire spell-icon effect in place: stage the caller's init value
 * on the stack, initialise the shared spell-icons base, install the hot-wire vtable
 * and select icon kind 7. NOTE (same execution): spell_icons_tracking_effect_construct,
 * spell_icons_heart_effect_construct and the other spell-icons construct helpers run
 * this same init/install/setup skeleton; only the vtable and icon kind differ. */
s32 spell_icons_hot_wire_effect_construct(M2C_UNK effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_hot_wire_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *(M2C_UNK **)effect = &spell_icons_hot_wire_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_HOT_WIRE_EFFECT_KIND);
    return effect;
}

/* Initialise a hot-wire spell-icon effect slot: set up the shared spell-icons effect
 * base, then install the hot-wire vtable on the effect object.
 * NOTE (same execution): spell_icons_heart_effect_init_base, spell_icons_speed_effect_init_base,
 * spell_icons_sword_effect_init_base, spell_icons_armour_effect_init,
 * spell_icons_tracking_effect_init_base, spell_icons_trade_wind_effect_init_base,
 * spell_icons_chopping_effect_init_base and spell_icons_mining_effect_init_base run the same
 * base-init-then-vtable-install body, differing only in the vtable they install. */
M2C_UNK **spell_icons_hot_wire_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_hot_wire_effect_vtable;
    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_hot_wire_effect_vtable;
    return effect;
}

/* Handler paired with spell_icons_hot_wire_effect_spawn for effect kind 8: allocate a
 * 160-byte effect with the shared spell-icons call-site tag and construct its hot-wire
 * base from the source ref; do nothing if the allocation fails.
 * NOTE (same execution): spell_icons_heart_base_create (heart) and spell_icons_tracking_base_create (tracking) run this
 * same allocate-then-init-base body with other line ids and vtable initializers. */
void spell_icons_hot_wire_effect_create_from_ref(M2C_UNK **sourceRef) {
    s32 effect;
    extern M2C_UNK g_spell_icons_effect_alloc_desc;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 513);
    if (effect == 0) return;
    ((void (*)(s32, M2C_UNK **))spell_icons_hot_wire_effect_init_base)(effect, sourceRef);
}

/* Spawns the tracking spell-icon effect: allocates one SPELL_ICONS_EFFECT_SIZE-byte
 * effect, then copies the caller's init value onto the stack and hands the effect,
 * source position, query ref and that value to spell_icons_tracking_effect_construct.
 * Returns early if the allocation fails. NOTE (same execution): spell_icons_heart_effect_spawn,
 * func_020206a0, spell_icons_sword_effect_spawn, spell_icons_armour_effect_spawn, func_02020aec, func_02020c64 and
 * func_02020d4c share this allocate-then-construct skeleton; they differ only in
 * the construct helper (vtable/icon kind) and the source line passed to effect_alloc. */
void spell_icons_tracking_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK data_02143c0c;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &data_02143c0c, 522);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_tracking_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Constructs a tracking spell-icon effect in place: stage the caller's init value on
 * the stack, initialise the shared effect base, install the tracking-effect vtable
 * and configure icon kind 8. NOTE (same execution): spell_icons_sword_effect_construct,
 * spell_icons_heart_effect_construct, spell_icons_speed_effect_construct, spell_icons_armour_effect_construct and
 * spell_icons_hot_wire_effect_construct use this same init/install/setup skeleton;
 * only the vtable and icon kind differ. */
s32 spell_icons_tracking_effect_construct(M2C_UNK effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_tracking_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *(M2C_UNK **)effect = &spell_icons_tracking_effect_vtable;
    spell_icons_effect_setup(effect, 8);
    return effect;
}

/* Rebuild a spell-icons effect's shared base and install the tracking vtable over it,
 * returning the effect. NOTE (same execution): spell_icons_speed_effect_init_base,
 * spell_icons_heart_effect_init_base, spell_icons_sword_effect_init_base and every
 * other spell_icons_*_effect_init_base call spell_icons_effect_init_base and store
 * their own vtable with this same store-and-return shape. */
M2C_UNK **spell_icons_tracking_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_tracking_effect_vtable;
    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_tracking_effect_vtable;
    return effect;
}

/* Base-create callback registered for effect handler 12 (tracking spell icon):
 * allocate a SPELL_ICONS_EFFECT_SIZE-byte effect from the shared spell-icons arena
 * and, on success, reinitialise it in place through
 * spell_icons_tracking_effect_init_base with the caller's owner value; an
 * allocation failure is ignored. NOTE (same execution): spell_icons_speed_base_create,
 * spell_icons_trade_wind_base_create, spell_icons_heart_base_create and the other
 * spell-icon base-create callbacks run this same allocate-then-init-base body;
 * only the effect_alloc call-site id and the init helper differ. */
void spell_icons_tracking_base_create(M2C_UNK owner) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 540);
    if (effect == 0) return;
    ((void (*)(M2C_UNK, M2C_UNK))spell_icons_tracking_effect_init_base)(effect, owner);
}

/* Spawns the trade-wind spell-icon effect (handler 13): allocates one
 * SPELL_ICONS_EFFECT_SIZE-byte effect with the spell-icons call-site tag, then copies
 * the caller's init value onto the stack and hands the effect, source position, query
 * ref and that value to spell_icons_trade_wind_effect_construct. Returns early if the
 * allocation fails. NOTE (same execution): spell_icons_tracking_effect_spawn,
 * spell_icons_mining_effect_spawn, spell_icons_heart_effect_spawn, func_020206a0, spell_icons_sword_effect_spawn,
 * spell_icons_armour_effect_spawn, func_02020aec, func_02020c64 and func_02020d4c share this
 * allocate-then-construct skeleton; they differ only in the construct helper (vtable /
 * icon kind) and the source line passed to effect_alloc. */
void spell_icons_trade_wind_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK g_spell_icons_effect_file_tag;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_file_tag, 550);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_trade_wind_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Constructs the effect for handler 13: initialises it, installs the trade-wind
 * vtable and selects spell-icon kind 9. When the query ref still belongs to the
 * active entity and its sprite glyph is one of the six spell icons, the icon is
 * shifted to (0, -35). Shares the init/vtable/setup skeleton with the sibling
 * spell-icon constructors in this unit (same execution up to the extra override). */
s32 spell_icons_trade_wind_effect_construct(s32 effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    M2C_UNK vector2f_init_xy(M2C_UNK *, s32 *, s32 *);
    s32 same_unit_ref(void *, void *);
    void *get_entity_at_query_pos(void *);
    void *get_current_ref(void);
    extern M2C_UNK spell_icons_trade_wind_effect_vtable;
    s32 iconPos[3];
    s32 initValue;
    s32 posX;
    s32 posY;
    s32 ownedByActive;
    void *entity;
    u16 iconGlyph;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *(M2C_UNK **)effect = &spell_icons_trade_wind_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_TRADE_WIND_EFFECT_KIND);
    ownedByActive = (same_unit_ref(queryRef, get_current_ref()) == 0);
    if (ownedByActive != 0) {
        entity = get_entity_at_query_pos(queryRef);
        if (entity != NULL) {
            iconGlyph = M2C_FIELD(M2C_FIELD(M2C_FIELD(entity, void **, 224), void **, 4), u16 *, 4);
            if ((iconGlyph != 29) && (iconGlyph != 47) && (iconGlyph != 49) && (iconGlyph != 67) && (iconGlyph != 69) && (iconGlyph != 66)) {
                goto end;
            }
            posX = 0;
            posY = SPELL_ICON_TRADE_WIND_OFFSET_Y;
            vector2f_init_xy(iconPos, &posX, &posY);
            spell_icons_effect_set_position(effect, iconPos);
        }
    }
end:
    return effect;
}

/* Initialize a spell-icons effect in place as a trade-wind icon: run the shared
 * 160-byte spell-icons base initializer, then install the trade-wind vtable at +0.
 * SAME EXECUTION: spell_icons_heart_effect_init_base, spell_icons_speed_effect_init_base,
 * spell_icons_sword_effect_init_base, spell_icons_armour_effect_init and the other
 * spell-icon *_init_base helpers are byte-identical apart from the final vtable. */
M2C_UNK **spell_icons_trade_wind_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_trade_wind_effect_vtable;
    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_trade_wind_effect_vtable;
    return effect;
}

/* Base-create callback registered alongside spell_icons_trade_wind_effect_spawn (kind 13):
 * allocates a spell-icons effect slot and installs the trade-wind base skeleton/vtable.
 * NOTE (same execution): spell_icons_speed_base_create, spell_icons_sword_base_create, func_020208e4,
 * func_020209d0, spell_icons_tracking_base_create, func_02020aec, func_02020c64 and func_02020d4c share this
 * allocate-then-init-base shape; only the vtable and effect_alloc call-site id differ. */
void spell_icons_trade_wind_base_create(M2C_UNK kind) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;
    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 587);
    if (effect == 0) return;
    ((void (*)(s32, M2C_UNK))spell_icons_trade_wind_effect_init_base)(effect, kind);
}

/* Spawns the chopping spell-icon effect: allocates one SPELL_ICONS_EFFECT_SIZE-byte
 * effect and hands it, with the caller's source position/query ref and a copy of
 * the init value, to spell_icons_chopping_effect_construct. Returns early if the
 * allocation fails. NOTE (same execution): spell_icons_heart_effect_spawn, func_020206a0,
 * spell_icons_sword_effect_spawn, spell_icons_armour_effect_spawn, spell_icons_hot_wire_effect_spawn,
 * spell_icons_tracking_effect_spawn, spell_icons_trade_wind_effect_spawn and
 * spell_icons_mining_effect_spawn use this same allocate-then-construct skeleton
 * with their own vtables/kinds. */
void spell_icons_chopping_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 598);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_chopping_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Constructs the chopping spell-icon effect: initialises the shared spell-icons base,
 * installs the chopping vtable and selects spell-icon kind 10 (the chopping glyph).
 * The caller's init value is copied to a stack local for spell_icons_effect_init.
 * NOTE (same execution): spell_icons_heart_effect_construct,
 * spell_icons_sword_effect_construct, spell_icons_hot_wire_effect_construct,
 * spell_icons_tracking_effect_construct and spell_icons_mining_effect_construct
 * share this init/vtable/setup skeleton; only the vtable and icon kind differ. */
s32 spell_icons_chopping_effect_construct(M2C_UNK effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK spell_icons_chopping_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *(M2C_UNK **)effect = &spell_icons_chopping_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_CHOPPING_EFFECT_KIND);
    return effect;
}

/* Reinitialise a chopping spell-icon effect in place: rebuild the shared
 * spell-icons effect base, then install the chopping-effect vtable over it.
 * NOTE (same execution): spell_icons_sword_effect_init_base,
 * spell_icons_heart_effect_init_base, spell_icons_speed_effect_init_base,
 * spell_icons_hot_wire_effect_init_base, spell_icons_tracking_effect_init_base,
 * spell_icons_trade_wind_effect_init_base, spell_icons_mining_effect_init_base and
 * spell_icons_armour_effect_init are byte-identical twins: each calls
 * spell_icons_effect_init_base then installs its own vtable; only that vtable differs. */
M2C_UNK **spell_icons_chopping_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK spell_icons_chopping_effect_vtable;

    spell_icons_effect_init_base(effect);
    *effect = &spell_icons_chopping_effect_vtable;
    return effect;
}

void spell_icons_chopping_base_create(M2C_UNK owner) {
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;

    /* Allocate a spell-icons chopping effect from the shared pool and base-create
       it with the caller's owner; do nothing if the allocation fails.
       SAME EXECUTION: spell_icons_speed_base_create, func_02020630 (heart) and
       func_020207fc (sword) run the same allocate / null-guard / init_base stream
       with their own vtable and source line. */
    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, SPELL_ICONS_CHOPPING_BASE_ALLOC_ID);
    if (effect == 0) return;
    ((void (*)(M2C_UNK, M2C_UNK))spell_icons_chopping_effect_init_base)(effect, owner);
}

/* Spawns the mining spell-icon effect (effect handler 14): allocates one
 * SPELL_ICONS_EFFECT_SIZE-byte effect and hands it, the source position, the
 * query ref and a copy of the caller's init value to
 * spell_icons_mining_effect_construct, which installs the mining vtable and
 * icon kind 11. Returns early if the allocation fails.
 * NOTE (same execution): spell_icons_heart_effect_spawn, func_020206a0, spell_icons_sword_effect_spawn,
 * spell_icons_armour_effect_spawn, spell_icons_hot_wire_effect_spawn,
 * spell_icons_tracking_effect_spawn and spell_icons_chopping_effect_spawn
 * share this allocate-then-construct skeleton; only the construct helper
 * (vtable/icon kind) and the source line passed to effect_alloc differ. */
void spell_icons_mining_effect_spawn(M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK g_spell_icons_effect_file_tag;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_file_tag, 627);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    spell_icons_mining_effect_construct(effect, sourcePos, queryRef, &initValue);
}

/* Constructs the mining spell-icon effect: initialises the shared spell-icons base,
 * installs the mining vtable and selects spell-icon kind 11 (the mining glyph).
 * The caller's init value is copied to a stack local for spell_icons_effect_init.
 * NOTE (same execution): spell_icons_heart_effect_construct,
 * spell_icons_sword_effect_construct, spell_icons_hot_wire_effect_construct,
 * spell_icons_tracking_effect_construct and spell_icons_chopping_effect_construct
 * share this init/vtable/setup skeleton; only the vtable and icon kind differ. */
s32 spell_icons_mining_effect_construct(M2C_UNK effect, M2C_UNK sourcePos, M2C_UNK queryRef, s32 *valuePtr) {
    extern M2C_UNK g_spell_icons_mining_effect_vtable;
    s32 initValue;

    initValue = *valuePtr;
    spell_icons_effect_init(effect, sourcePos, queryRef, &initValue);
    *(M2C_UNK **)effect = &g_spell_icons_mining_effect_vtable;
    spell_icons_effect_setup(effect, SPELL_ICON_MINING_EFFECT_KIND);
    return effect;
}

/* Reinitialise a spell-icons mining effect in place: rebuild the shared
 * spell-icons effect base, then install the mining vtable at +0.
 * SAME EXECUTION: spell_icons_heart_effect_init_base, spell_icons_sword_effect_init_base,
 * spell_icons_speed_effect_init_base, spell_icons_tracking_effect_init_base,
 * spell_icons_chopping_effect_init_base and the other spell-icon *_init_base helpers are
 * byte-identical twins: each calls spell_icons_effect_init_base and installs its own vtable. */
M2C_UNK **spell_icons_mining_effect_init_base(M2C_UNK **effect) {
    extern M2C_UNK g_spell_icons_mining_effect_vtable;

    spell_icons_effect_init_base(effect);
    *effect = &g_spell_icons_mining_effect_vtable;
    return effect;
}

/* Allocates one SPELL_ICONS_EFFECT_SIZE spell-icons mining effect from the shared
 * alloc desc and installs its mining base vtable, unless the allocation fails.
 * Same execution: the other spell-icons base wrappers (spell_icons_heart_base_create,
 * func_02020714, spell_icons_sword_base_create, ...) allocate the same block and call their own
 * base initializer with a different source-line id. */
void spell_icons_mining_effect_base_create(M2C_UNK owner) {
    s32 effect_alloc(M2C_UNK, M2C_UNK *, s32);
    extern M2C_UNK g_spell_icons_effect_alloc_desc;
    s32 effect;

    effect = effect_alloc(SPELL_ICONS_EFFECT_SIZE, &g_spell_icons_effect_alloc_desc, 645);
    if (effect == 0) return;
    ((void (*)(M2C_UNK, M2C_UNK))spell_icons_mining_effect_init_base)(effect, owner);
}

/* Vtable slot 09 of the armour spell-icon effect: raise EFFECT_FLAG_STATE in the
 * effect's draw-flag byte, leaving the other flag bits intact.
 * NOTE (same execution): cluster_bomb_effect_slot_09, victory_effect_slot_09,
 * arrow_volley_effect_slot_09 and the other *_effect_slot_09 handlers set this
 * same state bit with the identical byte-OR on their own effect objects. */
void spell_icons_armour_effect_slot_09(void *effect) {
    M2C_FIELD(effect, u8 *, SPELL_ICONS_ARMOUR_EFFECT_FLAGS) = (u8)(M2C_FIELD(effect, u8 *, SPELL_ICONS_ARMOUR_EFFECT_FLAGS) | EFFECT_FLAG_STATE);
}

/* Vtable slot 08 of the armour spell-icon effect: raise bit 1 (EFFECT_STATUS_FLAG_SLOT_08)
 * in the effect's shared status flag byte at +64. NOTE (same execution):
 * earth_quake_effect_slot_08, space_laser_effect_slot_08, teleport_effect_slot_08,
 * tracking_effect_slot_08, upgrade_effect_slot_08 and victory_effect_slot_08 run this
 * identical ldrb/orr/strb sequence on their own effect objects. */
void spell_icons_armour_effect_slot_08(void *effect) {
    M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) = (u8)(M2C_FIELD(effect, u8 *, EFFECT_STATUS_FLAGS_OFF) | EFFECT_STATUS_FLAG_SLOT_08);
}

/* Armour spell-icon effect vtable slot 10: store a two-byte (x, y) icon position into
 * effect bytes 134/135. NOTE (same execution): hero_start_spell_effect_slot_10 does
 * the same two-byte store at different effect offsets (258/259). */
void spell_icons_armour_effect_slot_10(void *effect, SpellIconBytePos pos) {
    M2C_FIELD(effect, u8 *, 134) = pos.x;
    M2C_FIELD(effect, u8 *, 135) = pos.y;
}

s32 spell_icons_mining_effect_slot_01(s32 effect) {
    M2C_UNK effect_free(s32);
    /* Deleting-destructor vtable slot 01 for the mining spell-icon: run the shared
     * spell-icons base teardown (the effect handle stays in r0 across the
     * argument-less call), then release the effect block itself to the arena and
     * return it.
     * SAME EXECUTION: spell_icons_chopping_effect_slot_01,
     * spell_icons_trade_wind_effect_slot_01, spell_icons_tracking_effect_delete,
     * spell_icons_hot_wire_effect_slot_01, spell_icons_armour_effect_slot_01,
     * spell_icons_sword_effect_destroy, spell_icons_speed_effect_destroy and
     * spell_icons_heart_effect_slot_01 in this file, and spell_icons_effect_slot_01
     * in main_0201F140, run this same body; the slot_00 twins omit the final free. */
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

/* Vtable slot 00 (non-deleting destructor) of the mining spell-icon effect:
 * run the shared spell-icons base teardown with the effect pointer left in r0
 * (argument-less call), keep the effect block itself and return that pointer.
 * NOTE (same execution): spell_icons_chopping_effect_slot_00,
 * spell_icons_trade_wind_effect_slot_00 and the other spell-icons subclass
 * slot_00 routines in this file use this base-destroy-and-return body; their
 * slot_01 twins additionally call effect_free on the block. */
s32 spell_icons_mining_effect_slot_00(s32 effect) {
    M2C_UNK spell_icons_effect_base_destroy();
    spell_icons_effect_base_destroy();
    return effect;
}

/* Chopping spell-icon effect destructor (vtable slot 01): restore the spell-icons base
 * vtable and free its d-list object, then free the effect block itself and return the
 * pointer unchanged.
 * SAME EXECUTION: spell_icons_mining_effect_slot_01, spell_icons_trade_wind_effect_slot_01,
 * spell_icons_tracking_effect_slot_01, spell_icons_hot_wire_effect_slot_01,
 * spell_icons_armour_effect_slot_01, spell_icons_sword_effect_slot_01,
 * spell_icons_speed_effect_destroy and spell_icons_heart_effect_slot_01 run this same
 * destroy-then-free body with their own effect pointer; they are separate functions,
 * not byte-identical twins. */
s32 spell_icons_chopping_effect_destroy(s32 effect) {
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

/* Vtable slot 00 (non-deleting destructor) of the chopping spell-icon effect:
 * run the shared spell-icons base teardown with the effect pointer left in r0
 * (argument-less call), keep the effect block itself and return that pointer.
 * NOTE (same execution): spell_icons_mining_effect_slot_00,
 * spell_icons_trade_wind_effect_slot_00 and the other spell-icons subclass
 * slot_00 routines in this file use this base-destroy-and-return body; their
 * slot_01 twins additionally call effect_free on the block. */
s32 spell_icons_chopping_effect_slot_00(s32 effect) {
    spell_icons_effect_base_destroy();
    return effect;
}

/* Deleting destructor (vtable slot 01) for a trade-wind spell-icons effect:
 * run the shared spell-icons base destroy, free the effect block through
 * effect_free, and return the effect pointer (C++ deleting-dtor convention).
 * NOTE (same execution): byte-identical to spell_icons_mining_effect_slot_01,
 * spell_icons_chopping_effect_slot_01, spell_icons_tracking_effect_slot_01,
 * spell_icons_hot_wire_effect_slot_01, spell_icons_armour_effect_slot_01,
 * spell_icons_sword_effect_slot_01, spell_icons_speed_effect_destroy and
 * spell_icons_heart_effect_slot_01 -- every spell-icons subclass slot_01 is
 * this base-destroy + effect_free skeleton; slot_00 omits effect_free. */
s32 spell_icons_trade_wind_effect_delete(s32 effect) {
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

/* Vtable slot 00 (non-deleting destructor) of the trade-wind spell-icon effect:
 * run the shared spell-icons base teardown with the effect pointer left in r0
 * (argument-less call), keep the effect block itself and return that pointer.
 * NOTE (same execution): spell_icons_mining_effect_slot_00,
 * spell_icons_chopping_effect_slot_00, spell_icons_tracking_effect_slot_00 and
 * the other spell-icons subclass slot_00 routines in this file use this
 * base-destroy-and-return body; their slot_01 twins additionally free the block. */
s32 spell_icons_trade_wind_effect_slot_00(s32 effect) {
    spell_icons_effect_base_destroy();
    return effect;
}

/* Deleting destructor (vtable slot 01) for a tracking spell-icons effect: restore
 * the shared spell-icons base vtable (via spell_icons_effect_base_destroy), release
 * the effect block back to the arena with effect_free, then return the same
 * pointer in r0 (C++ deleting-dtor convention).
 * NOTE (same execution): byte-identical to spell_icons_mining_effect_slot_01,
 * spell_icons_chopping_effect_destroy, spell_icons_trade_wind_effect_delete,
 * spell_icons_hot_wire_effect_slot_01, spell_icons_armour_effect_slot_01,
 * spell_icons_sword_effect_destroy, spell_icons_speed_effect_destroy and
 * spell_icons_heart_effect_slot_01 -- every spell-icons subclass slot_01 is this
 * base-destroy + effect_free skeleton; slot_00 omits effect_free. */
s32 spell_icons_tracking_effect_delete(s32 effectPtr) {
    spell_icons_effect_base_destroy();
    effect_free(effectPtr);
    return effectPtr;
}

/* Vtable slot 00 (non-deleting destructor) of the tracking spell-icons effect: run the
 * shared spell-icons base teardown, keep the effect block itself, and return the
 * unchanged effect handle in r0.
 * NOTE (same execution): spell_icons_mining_effect_slot_00, spell_icons_trade_wind_effect_slot_00,
 * spell_icons_chopping_effect_slot_00, spell_icons_hot_wire_effect_slot_00,
 * spell_icons_armour_effect_slot_00, spell_icons_sword_effect_slot_00,
 * spell_icons_speed_effect_slot_00 and spell_icons_heart_effect_slot_00 run this same
 * base-destroy-and-return body; their slot_01 twins additionally free the block. */
s32 spell_icons_tracking_effect_slot_00(s32 effect) {
    spell_icons_effect_base_destroy();
    return effect;
}

s32 spell_icons_hot_wire_effect_slot_01(s32 effect) {
    /* Deleting-destructor vtable slot 01 for the hot-wire spell-icon: run the shared
     * spell-icons base teardown (the effect handle stays in r0 across the
     * argument-less call), then release the effect block itself to the arena and
     * return it.
     * SAME EXECUTION: spell_icons_mining_effect_slot_01,
     * spell_icons_chopping_effect_slot_01, spell_icons_trade_wind_effect_slot_01,
     * spell_icons_tracking_effect_delete, spell_icons_armour_effect_slot_01,
     * spell_icons_sword_effect_destroy, spell_icons_speed_effect_destroy and
     * spell_icons_heart_effect_slot_01 in this file, and spell_icons_effect_slot_01
     * in main_0201F140, run this same body; the slot_00 twins omit the final free. */
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

/* Non-deleting destructor (vtable slot 00) for the hot-wire spell-icon: run the
 * shared spell-icons base teardown (the effect handle stays in r0 across the
 * argument-less call) and return the same handle.
 * SAME EXECUTION: spell_icons_mining_effect_slot_00, spell_icons_chopping_effect_slot_00,
 * spell_icons_trade_wind_effect_slot_00, spell_icons_tracking_effect_slot_00,
 * spell_icons_armour_effect_slot_00, spell_icons_sword_effect_slot_00,
 * spell_icons_speed_effect_slot_00 and spell_icons_heart_effect_slot_00 in this file
 * run this same body; the slot_01 twins additionally free the effect block. */
s32 spell_icons_hot_wire_effect_slot_00(s32 effect) {
    spell_icons_effect_base_destroy();
    return effect;
}

s32 spell_icons_armour_effect_slot_01(s32 effect) {
    /* Deleting-destructor vtable slot 01 for the armour spell-icon: run the shared
     * spell-icons base teardown (the effect handle stays in r0 across the
     * argument-less call), then release the effect block itself to the arena and
     * return it.
     * SAME EXECUTION: spell_icons_mining_effect_slot_01,
     * spell_icons_chopping_effect_slot_01, spell_icons_trade_wind_effect_slot_01,
     * spell_icons_tracking_effect_slot_01, spell_icons_hot_wire_effect_slot_01,
     * spell_icons_sword_effect_slot_01, spell_icons_speed_effect_destroy and
     * spell_icons_heart_effect_slot_01 in this file, and spell_icons_effect_slot_01
     * in main_0201F140, run this same body; the slot_00 twins omit the final free. */
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

s32 spell_icons_armour_effect_slot_00(s32 effect) {
    /* Non-deleting destructor (vtable slot 00) for the armour spell-icon: run the
     * shared spell-icons base teardown with the effect handle left in r0 across
     * the argument-less call, keep the effect block, and return that pointer.
     * NOTE (same execution): spell_icons_mining_effect_slot_00,
     * spell_icons_chopping_effect_slot_00, spell_icons_trade_wind_effect_slot_00,
     * spell_icons_tracking_effect_slot_00, spell_icons_hot_wire_effect_slot_00,
     * spell_icons_sword_effect_slot_00, spell_icons_speed_effect_slot_00 and
     * spell_icons_heart_effect_slot_00 run this same base-destroy-and-return body;
     * their slot_01 twins additionally free the effect block. */
    spell_icons_effect_base_destroy();
    return effect;
}

/* Deleting destructor (vtable slot 01) for the sword spell-icon: restore the shared
 * spell-icons base vtable, release the effect block to the arena and return the same
 * handle (C++ deleting-dtor convention).
 * SAME EXECUTION: identical destroy-then-free bodies (with their own pointer and vtable
 * relocations) are spell_icons_mining_effect_slot_01, spell_icons_chopping_effect_slot_01,
 * spell_icons_trade_wind_effect_slot_01, spell_icons_tracking_effect_delete,
 * spell_icons_hot_wire_effect_slot_01, spell_icons_armour_effect_slot_01,
 * spell_icons_speed_effect_destroy and spell_icons_heart_effect_slot_01 in this file,
 * plus spell_icons_effect_slot_01 in main_0201F140; slot_00 omits the final free. */
s32 spell_icons_sword_effect_destroy(s32 effectPtr) {
    spell_icons_effect_base_destroy();
    effect_free(effectPtr);
    return effectPtr;
}


/* Non-deleting destructor (vtable slot 00) for the sword spell-icon effect: run the
 * shared spell-icons base teardown with the effect pointer left in r0 across the
 * argument-less call, then return the effect block unchanged (slot_01 frees it).
 * SAME EXECUTION: spell_icons_mining_effect_slot_00, spell_icons_trade_wind_effect_slot_00,
 * spell_icons_tracking_effect_slot_00, spell_icons_hot_wire_effect_slot_00,
 * spell_icons_armour_effect_slot_00, spell_icons_speed_effect_slot_00 and
 * spell_icons_heart_effect_slot_00 in this file run this base-destroy-and-return body. */
s32 spell_icons_sword_effect_slot_00(s32 effect) {
    spell_icons_effect_base_destroy();
    return effect;
}

/* Speed spell-icon effect destructor (vtable slot 01): restore the spell-icons base
 * vtable and free its d-list object, then free the effect block itself and return the
 * pointer unchanged.
 * SAME EXECUTION: spell_icons_chopping_effect_destroy, spell_icons_mining_effect_slot_01,
 * spell_icons_trade_wind_effect_slot_01, spell_icons_tracking_effect_slot_01,
 * spell_icons_hot_wire_effect_slot_01, spell_icons_armour_effect_slot_01,
 * spell_icons_sword_effect_slot_01 and spell_icons_heart_effect_slot_01 run this same
 * destroy-then-free body with their own effect pointer; they are separate functions,
 * not byte-identical twins. */
s32 spell_icons_speed_effect_destroy(s32 effect) {
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

/* Non-deleting destructor (vtable slot 00) for the speed spell-icon effect: run the
 * shared spell-icons base teardown with the effect handle left in r0 across the
 * argument-less call, then return the effect block unchanged (slot_01 frees it).
 * SAME EXECUTION: spell_icons_mining_effect_slot_00, spell_icons_chopping_effect_slot_00,
 * spell_icons_trade_wind_effect_slot_00, spell_icons_tracking_effect_slot_00,
 * spell_icons_hot_wire_effect_slot_00, spell_icons_armour_effect_slot_00,
 * spell_icons_sword_effect_slot_00 and spell_icons_heart_effect_slot_00 run this same
 * base-destroy-and-return body; their slot_01 twins additionally free the block. */
s32 spell_icons_speed_effect_slot_00(s32 effect) {
    spell_icons_effect_base_destroy();
    return effect;
}

s32 spell_icons_heart_effect_slot_01(s32 effect) {
    /* Deleting-destructor vtable slot 01 for the heart spell-icon: run the shared
     * spell-icons base teardown (the effect handle stays in r0 across the
     * argument-less call), then release the effect block itself to the arena and
     * return it.
     * SAME EXECUTION: spell_icons_mining_effect_slot_01,
     * spell_icons_chopping_effect_slot_01, spell_icons_trade_wind_effect_slot_01,
     * spell_icons_tracking_effect_slot_01, spell_icons_hot_wire_effect_slot_01,
     * spell_icons_armour_effect_slot_01, spell_icons_sword_effect_slot_01 and
     * spell_icons_speed_effect_slot_01 in this file, and spell_icons_effect_slot_01
     * in main_0201F140, run this same body; the slot_00 twins omit the final free. */
    spell_icons_effect_base_destroy();
    effect_free(effect);
    return effect;
}

s32 spell_icons_heart_effect_slot_00(s32 effect) {
    /* Non-deleting destructor (vtable slot 00) for the heart spell-icon effect: run the
     * shared spell-icons base teardown with the effect handle left in r0 across the
     * argument-less call, keep the effect block, and return that pointer (slot_01 frees it).
     * SAME EXECUTION: spell_icons_mining_effect_slot_00, spell_icons_chopping_effect_slot_00,
     * spell_icons_trade_wind_effect_slot_00, spell_icons_tracking_effect_slot_00,
     * spell_icons_hot_wire_effect_slot_00, spell_icons_armour_effect_slot_00,
     * spell_icons_sword_effect_slot_00 and spell_icons_speed_effect_slot_00 in this file
     * run this same base-destroy-and-return body; only the effect handle differs. */
    spell_icons_effect_base_destroy();
    return effect;
}

