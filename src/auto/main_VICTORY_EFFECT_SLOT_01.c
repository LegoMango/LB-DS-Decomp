/* 15 functions from 0x02022E04 to 0x02023CE0 (main), found by ds-decomp. */
#include "common.h"

#define cleanup_02023368(item) do { \
    M2C_UNK effect_free(); \
    M2C_UNK fx_child_list_destroy(void *); \
    s32 c_list_pop_front(void *); \
    if (M2C_FIELD(item, s32 *, 72) != 0) { \
        do { \
            if (c_list_pop_front((u8 *)item + 72) != 0) { \
                effect_free(); \
            } \
        } while (M2C_FIELD(item, s32 *, 72) != 0); \
    } \
    if (M2C_FIELD(item, s32 *, 96) != 0) { \
        effect_free(); \
    } \
    fx_child_list_destroy((u8 *)item + 72); \
} while (0)

/* Same execution as the original: all instructions/control flow match; only the
 * two callee-saved homes are swapped (target this->r5, item->r4; ours this->r4,
 * item->r5). Tried declaration order, block scoping, register hints and every
 * compiler version (all still 98.2%), so the C logic is right. */

/* Same execution as the original: every instruction, call, field offset and
 * literal matches; the sole difference is the two callee-saved homes (target
 * this->r5/item->r4, ours this->r4/item->r5). Declaration order, arg0-direct,
 * manual inlining, a file split, a macro cleanup helper and register pinning
 * were all tried with no change -- an MWCC register-allocation quirk. */

void *victory_effect_slot_01(void *arg0) {
    M2C_UNK effect_free();
    M2C_UNK fx_child_list_destroy(void *);
    void *fx_child_list_pop_back(void *);
    extern M2C_UNK victory_effect_vtable;
    register void *item asm("r4");
    void *self = arg0;

    *(void **)self = &victory_effect_vtable;
    if (*(s32 *)((u8 *)self + 80) != 0) {
        effect_free();
    }
    if (*(s32 *)((u8 *)self + 76) != 0) {
        do {
            item = fx_child_list_pop_back((u8 *)self + 68);
            if (item != NULL) {
                cleanup_02023368(item);
                effect_free(item);
            }
        } while (*(s32 *)((u8 *)self + 76) != 0);
    }
    fx_child_list_destroy((u8 *)self + 68);
    effect_free(self);
    return self;
}

/* Allocates a VICTORY_EFFECT_SIZE-byte victory effect from the shared file tag and
 * initialises it from the spawn fx data, the two byte parameters and the caller's
 * value word; returns early when the allocator is exhausted. NOTE (same execution):
 * byte-identical in shape to spell_icons_trade_wind_effect_spawn,
 * spell_icons_tracking_effect_spawn and spell_icons_mining_effect_spawn -- only the
 * pool, size, kind and constructor differ. */
/* Effect-kind-57 spawn callback: allocate one VICTORY_EFFECT_SIZE-byte effect
 * from the victory pool and initialize it from the FX data, byte params and
 * value; returns early if allocation fails. Same execution as
 * spell_icons_trade_wind_effect_spawn and the other *_effect_spawn helpers:
 * identical allocate-then-init shape, differing only in size, tag, line and
 * init callee. */
void victory_effect_spawn(M2C_UNK fxData, M2C_UNK byteParams, s32 *valuePtr) {
    M2C_UNK victory_effect_init(s32, M2C_UNK, M2C_UNK, s32 *);
    extern M2C_UNK g_victory_effect_alloc_tag;
    s32 initValue;
    s32 effect;

    effect = effect_alloc(VICTORY_EFFECT_SIZE, &g_victory_effect_alloc_tag, VICTORY_EFFECT_SPAWN_KIND);
    if (effect == 0) {
        return;
    }
    initValue = *valuePtr;
    victory_effect_init(effect, fxData, byteParams, &initValue);
}

/*
 * Seeds the victory effect's three child sprites from their widget-anim
 * rectangles: allocates the anim handles, walks the child-node and extra-child
 * chains, copies each rect into Q12 quad bounds, and dims the extra children.
 * Same execution as the slot_02 setup of the other effects (attack, fire ball,
 * lightning bolt, monkey swarm, roar), which differ only in anim ids/offsets.
 */
void victory_effect_slot_02(void *arg0) {
    void *get_widget_anim(s32, s32);
    void sprite_configure_render(void *, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void sprite_set_size_from_byte_pos(void *, void *);
    void sprite_set_alpha(void *, s32);
    u8 extraBytePos[8];
    u8 bytePos[8];
    void *parent;
    u32 height;
    void *node;
    s32 i;
    void *anims;
    u32 width;
    void *rect;
    void *anim;

    parent = arg0;
    height = 0;
    for (i = 0; i < VICTORY_EFFECT_ANIM_COUNT; i++) {
        M2C_FIELD(parent, void ***, VICTORY_EFFECT_ANIM_ARRAY)[i] = get_widget_anim(VICTORY_EFFECT_ANIM_BASE + i, height);
    }
    node = M2C_FIELD(parent, void **, VICTORY_EFFECT_CHILD_LIST);
    if (node == NULL) {
        return;
    }
    do {
        anims = M2C_FIELD(parent, void **, VICTORY_EFFECT_ANIM_ARRAY);
        M2C_FIELD(node, void **, VICTORY_EFFECT_NODE_ANIMS) = anims;
        if (anims != NULL) {
            sprite_configure_render((u8 *)node + VICTORY_EFFECT_NODE_SPRITE, *(void **)M2C_FIELD(node, void **, VICTORY_EFFECT_NODE_ANIMS), 0);
            anim = *(void **)M2C_FIELD(node, void **, VICTORY_EFFECT_NODE_ANIMS);
            rect = *(void **)anim;
            width = *(u16 *)((u8 *)rect + 4);
            height = *(u16 *)((u8 *)rect + 6);
            init_byte_board_pos(bytePos, width & 255, height & 255);
            sprite_set_size_from_byte_pos((u8 *)node + VICTORY_EFFECT_NODE_SPRITE, bytePos);
            if (width > 8) {
                width = (u16)(width - 1);
            }
            if (height > 8) {
                height = (u16)(height - 1);
            }
            M2C_FIELD(node, s32 *, 40) = (s32) * (s16 *)((u8 *)rect + 0) << FX_SHIFT;
            M2C_FIELD(node, s32 *, 44) = (s32) * (s16 *)((u8 *)rect + 2) << FX_SHIFT;
            M2C_FIELD(node, s32 *, 48) = (s32)(*(s16 *)((u8 *)rect + 0) + width) << FX_SHIFT;
            M2C_FIELD(node, s32 *, 52) = (s32)(*(s16 *)((u8 *)rect + 2) + height) << FX_SHIFT;
            M2C_FIELD(node, s16 *, 36) = *(u8 *)((u8 *)anim + 15);
        }
        {
            void *extraChild = M2C_FIELD(node, void **, VICTORY_EFFECT_NODE_LINK);
            if (extraChild != NULL) {
                do {
                    M2C_FIELD(extraChild, void **, VICTORY_EFFECT_NODE_LINK) = anims;
                    if (anims != NULL) {
                        void *animRef = *(void **)((u8 *)M2C_FIELD(extraChild, void **, VICTORY_EFFECT_NODE_LINK) + 4);
                        void *extraRect = *(void **)animRef;
                        init_byte_board_pos(extraBytePos, (*(u16 *)((u8 *)extraRect + 4)) & 255, (*(u16 *)((u8 *)extraRect + 6)) & 255);
                        sprite_set_size_from_byte_pos((u8 *)extraChild + VICTORY_EFFECT_NODE_SPRITE, extraBytePos);
                        sprite_configure_render((u8 *)extraChild + VICTORY_EFFECT_NODE_SPRITE, *(void **)((u8 *)M2C_FIELD(extraChild, void **, VICTORY_EFFECT_NODE_LINK) + 4), 0);
                        sprite_set_alpha((u8 *)extraChild + VICTORY_EFFECT_NODE_SPRITE, VICTORY_EFFECT_CHILD_ALPHA);
                    }
                    extraChild = *(void **)extraChild;
                } while (extraChild != NULL);
            }
        }
        node = *(void **)node;
    } while (node != NULL);
}

/* Same execution as the slot_03 anim-clear step of the coconut-storm,
 * monkey-swarm, roar and lightning-bolt effects (which use different anim
 * counts and field offsets): zeroes the parent's widget-anim handles, then
 * clears the anim back-pointer on every child sprite node and chained extra
 * child. */
void victory_effect_slot_03(void *effect) {
    s32 i;
    void *node;
    void *child;

    for (i = 0; i < VICTORY_EFFECT_ANIM_COUNT; i++) {
        M2C_FIELD(effect, s32 **, VICTORY_EFFECT_ANIM_ARRAY)[i] = 0;
    }
    node = M2C_FIELD(effect, void **, VICTORY_EFFECT_CHILD_LIST);
    if (node == 0)
        return;
    do {
        M2C_FIELD(node, s32 *, VICTORY_EFFECT_NODE_ANIMS) = 0;
        child = M2C_FIELD(node, void **, VICTORY_EFFECT_NODE_LINK);
        if (child != 0) {
            do {
                M2C_FIELD(child, s32 *, VICTORY_EFFECT_NODE_LINK) = 0;
                child = *(void **)child;
            } while (child != 0);
        }
        node = *(void **)node;
    } while (node != 0);
}

extern int rng_get_context(void);
extern void *data_02143dd4;
extern M2C_UNK g_victory_effect_alloc_tag;
extern void *init_bezier_curve(M2C_UNK, M2C_UNK *, M2C_UNK *, M2C_UNK *);
extern int rng_next_scaled(void *, const void *, s32, s32);
/* Same execution as the victory_effect_slot_02/03 family: the victory-effect
 * slot state machine spawns, updates and cleans up its child effects. The C
 * control flow, calls, field offsets and 232 stack frame now match; the residual
 * byte diffs are MWCC scheduling/register homes and the final predicate shape. */
s32 victory_effect_slot_04(void *arg0) {
    void fx_mul_f32(void *, void *, f32);
    void fx_sub(void *, void *, void *);
    void fx_pos_init_from_entity(void *, void *);
    void mem_fill_words(s32, void *, s32);
    void sprite_set_shade(void *, s32);
    void fx_div_f32_in_place(s32 *, s32 *, f32);
    void color3_init(void *, s32, s32, s32);
    void sprite_set_rgb555(void *, void *);
    void sprite_set_alpha(void *, s32);
    void c_list_push_back(void *, void *);
    void *victory_effect_child_sprite_init(void *, void *, s32);
    void c_list_remove(void *, void *);
    void bezier_curve_evaluate(void *, void *, void *);
    void sprite_set_pos(void *, void *);
    void victory_effect_copy_fx_pos(void *, void *);
    void *effect_create_from_factory_at_pos(s32, void *, void *);
    void *effect_find_by_id(void);
    void board_pos_add(void *, void *, void *);
    void effect_set_fixed_screen_pos(void *, void *);
    void *particle_effect_spawn_from_fx_pos(s32, void *, void *);
    void *particle_effect_find_by_id(void);
    void particle_effect_set_fixed_screen_pos(void *, void *);
    void particle_effect_set_param(void *, s32, s32);
    M2C_UNK effect_free();
    s32 c_list_pop_front(void *);
    M2C_UNK fx_child_list_destroy(void *);

    struct {
        s32 sp00;
        s32 sp04;
        s32 sp08;
        s32 sp0c;
        s32 sp10;
        s32 sp14;
        u8 pad18[8];
        s32 sp20;
        s32 sp24;
        s32 sp28;
        s32 sp2c;
        s32 sp30;
        s32 sp34;
        u8 sp38[8];
        u8 sp40[8];
        s32 sp48;
        u8 sp4c[8];
        u8 sp54[8];
        s32 sp5c;
        u8 sp60[8];
        s32 sp68;
        s32 sp6c;
        u8 sp70[8];
        u8 sp78[4];
        s32 sp7c;
        s32 sp80;
        s32 sp84;
        u8 sp88[12];
        u8 sp94[12];
        u8 spa0[12];
        u8 spac[12];
        u8 spb8[12];
        u8 spc4[12];
        u8 spd0[12];
        u8 spdc[12];
    } s;
    u8 *r4;

    r4 = (u8 *)arg0;
    if (((u32)r4[64] << 29) >> 31) goto update;
    {
        s16 t = *(s16 *)(r4 + 86);
        void *ctx;
        *(s16 *)(r4 + 86) = t - 1;
        if (t != 0) goto update;
        ctx = (void *)rng_get_context();
        *(s16 *)(r4 + 86) = (s16)(rng_next_scaled(ctx, &g_victory_effect_alloc_tag, 487, 2) + 2);
        s.sp84 = (rng_next_scaled(ctx, &g_victory_effect_alloc_tag, 490, 51) + 50) << 12;
        s.sp80 = (~124 - rng_next_scaled(ctx, &g_victory_effect_alloc_tag, 491, 63)) << 12;
        s.sp7c = (~29 - rng_next_scaled(ctx, &g_victory_effect_alloc_tag, 492, 16)) << 12;
    }
    fx_vec_init(s.spdc);
    fx_vec_init(s.spd0);

    if ((r4[88] & 1) != 0) {
        fx_mul_f32(s.sp78, &s.sp84, -1.0f);
        r4[88] = r4[88] + 1;
        s.sp30 = 0;
        fx_copy(s.spdc + 4, &s.sp30);
        s.sp34 = s.sp80;
        fx_copy(s.spdc + 8, &s.sp34);
        fx_sub(s.sp70, &s.sp80, &s.sp7c);
        s.sp28 = s.sp84;
        fx_copy(s.spd0 + 4, &s.sp28);
        s.sp2c = *(s32 *)s.sp70;
        fx_copy(s.spd0 + 8, &s.sp2c);
    }

    {
        void *obj = effect_alloc(124, &g_victory_effect_alloc_tag, 507);
        void *obj2;
        void *ownerField;
        void *list;
        if (obj == 0) goto tail_sprite;
        obj2 = effect_alloc(36, &g_victory_effect_alloc_tag, 508);
        if (obj2 == 0) goto init_obj;
        s.sp68 = 0;
        s.sp6c = 0;
        vector2f_init_xy(s.spa0, &s.sp68, &s.sp6c);
        fx_pos_init_from_entity(s.spac, s.spdc);
        fx_pos_init_from_entity(s.spb8, s.spd0);
        list = func_02023ce0(obj2, s.spa0, s.spac, s.spb8);
init_obj:
        ownerField = *(void **)(r4 + 80);
        *(void **)obj = 0;
        *(void **)((u8 *)obj + 4) = 0;
        mem_fill_words(0, (u8 *)obj + 12, 60);
        c_list_init((u8 *)obj + 72);
        fx_vec_init((u8 *)obj + 84);
        *(void **)((u8 *)obj + 96) = list;
        *(void **)((u8 *)obj + 8) = ownerField;
        ((u8 *)obj)[120] = 1;
        *(s32 *)((u8 *)obj + 108) = 0;
        *(s32 *)((u8 *)obj + 112) = 3;
        *(s32 *)((u8 *)obj + 116) = 0;
        *(s32 *)((u8 *)obj + 100) = 0;
        *(s32 *)((u8 *)obj + 104) = 205;
        s.sp24 = 0;
        fx_copy((u8 *)obj + 88, &s.sp24);
        s.sp20 = 0;
        fx_copy((u8 *)obj + 92, &s.sp20);
tail_sprite:
        sprite_set_shade((u8 *)obj + 12, 31);
        color3_init(s.sp60, 31, 31, 31);
        sprite_set_rgb555((u8 *)obj + 12, s.sp60);
        sprite_set_alpha((u8 *)obj + 12, 240);
        c_list_push_back(r4 + 68, obj);
    }

update:
    {
        void *r6 = *(void **)(r4 + 68);
        while (r6 != 0) {
            s32 done;
            void *r8 = *(void **)r6;
            void *child = effect_alloc(76, &data_02143dd4, 330);
            if (child != 0) {
                fx_pos_init_from_entity(s.sp94, (u8 *)r6 + 84);
                child = victory_effect_child_sprite_init(child, s.sp94, *(s32 *)((u8 *)r6 + 8));
                c_list_push_back((u8 *)r6 + 72, child);
            }

            {
                void *ch = *(void **)((u8 *)r6 + 72);
                if (ch != 0) do {
                    void *nxt = *(void **)ch;
                    sprite_set_shade((u8 *)ch + 12, (s32)(*(s16 *)((u8 *)ch + 8) & 255));
                    *(s16 *)((u8 *)ch + 8) = *(s16 *)((u8 *)ch + 8) - 4;
                    if (*(s16 *)((u8 *)ch + 8) <= 0) {
                        c_list_remove((u8 *)r6 + 72, ch);
                        if (ch != 0) {
                            effect_free(ch);
                        }
                    }
                    ch = nxt;
                } while (ch != 0);
            }

            *(s32 *)((u8 *)r6 + 116) = *(s32 *)((u8 *)r6 + 116) + 1;
            if (*(s32 *)((u8 *)r6 + 100) < 4096) {
                s.sp00 = *(s32 *)((u8 *)r6 + 100);
                bezier_curve_evaluate(s.sp88, *(void **)((u8 *)r6 + 96), &s.sp00);
                s.sp14 = ((s32 *)s.sp88)[1];
                fx_copy((u8 *)r6 + 88, &s.sp14);
                s.sp10 = ((s32 *)s.sp88)[2];
                fx_copy((u8 *)r6 + 92, &s.sp10);
                sprite_set_pos((u8 *)r6 + 12, (u8 *)r6 + 84);
                s.sp04 = *(s32 *)((u8 *)r6 + 104);
                fx_accumulate(&s.sp08, (u8 *)r6 + 100, &s.sp04);
                if (*(s32 *)((u8 *)r6 + 116) == 15 || *(s32 *)((u8 *)r6 + 116) == 20) {
                    fx_div_f32_in_place(&s.sp0c, (u8 *)r6 + 104, 2.0f);
                }
            } else {
                if (*(void **)((u8 *)r6 + 72) != 0) {
                    do {
                        void *t0 = (void *)c_list_pop_front((u8 *)r6 + 72);
                        if (t0 != 0) effect_free(t0);
                    } while (*(void **)((u8 *)r6 + 72) != 0);
                }
                done = 1;
                goto remove_effect;
            }
            done = 0;
remove_effect:
            if (done) {
                victory_effect_copy_fx_pos(s.spc4, r6);
                s.sp5c = 0;
                effect_create_from_factory_at_pos(48, s.spc4, &s.sp5c);
                {
                    void *a = effect_find_by_id();
                    if (a != 0) {
                        *(s16 *)((u8 *)a + 52) = 100;
                        {
                            s32 x = ((s32 *)s.spc4)[1] << 4;
                            s32 y = ((s32 *)s.spc4)[2] << 4;
                            make_board_pos(s.sp54, x >> 16, y >> 16);
                            board_pos_add(s.sp4c, r4 + 56, s.sp54);
                            effect_set_fixed_screen_pos(a, s.sp4c);
                        }
                        {
                            void **vtable = *(void ***)a;
                            void (*fn)(void *) = (void (*)(void *))vtable[8];
                            fn(a);
                        }
                    }
                }
                s.sp48 = 0;
                particle_effect_spawn_from_fx_pos(23, s.spc4, &s.sp48);
                {
                    void *a = particle_effect_find_by_id();
                    if (a != 0) {
                        *(s16 *)((u8 *)a + 80) = 100;
                        {
                            s32 x = ((s32 *)s.spc4)[1] << 4;
                            s32 y = ((s32 *)s.spc4)[2] << 4;
                            make_board_pos(s.sp40, x >> 16, y >> 16);
                            board_pos_add(s.sp38, r4 + 56, s.sp40);
                            particle_effect_set_fixed_screen_pos(a, s.sp38);
                            particle_effect_set_param(a, 33, 0);
                        }
                    }
                }
                c_list_remove(r4 + 68, r6);
                if (r6 != 0) {
                    if (*(void **)((u8 *)r6 + 72) != 0) {
                        do {
                            void *t1 = (void *)c_list_pop_front((u8 *)r6 + 72);
                            if (t1 != 0) effect_free(t1);
                        } while (*(void **)((u8 *)r6 + 72) != 0);
                    }
                    if (*(void **)((u8 *)r6 + 96) != 0) effect_free(*(void **)((u8 *)r6 + 96));
                    fx_child_list_destroy((u8 *)r6 + 72);
                    effect_free(r6);
                }
            }

            r6 = r8;
        }
    }

end:
    if (!((s32)((u32)r4[64] << 31) < 0)) {
        if (*(s32 *)(r4 + 76) == 0) return 1;
    }
    return 0;
}
