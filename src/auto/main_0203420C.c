/* 6 functions from 0x02033844 to 0x02034844 (main), found by ds-decomp. */
#include "common.h"

#pragma opt_schedule off

extern u16 field_visibility_grid[12];

#pragma opt_local_regs off
/* Same execution as the target: all instructions, calls, control flow, field
 * offsets and side effects match; the residual differences are only MWCC
 * register-allocation/scheduling tie-breaks (97.0%, score 660). */
void func_0203420c(void *arg0) {
    void func_0202d858(void);
    void sprite_quad_submit(void *);
    void bit_array2_d_set_bit(void *, s32, s32, s32);
    u16 get_anim_width(void *, M2C_UNK, void *);
    u16 get_anim_height(void *, M2C_UNK, void *);
    extern u16 field_visibility_grid[];
    void *q; u8 flag; s16 a, b, c, d;
    s32 v2, v1, v0, v3;
    u8 x, ylim, xlim, y;
    void *r0p; void *r1p; void *r3p;
    u8 idx; u8 idxb;
    void *r2p; void *arg; u16 r4v; s32 ystep;
    register s32 bval asm("r2");
    s32 val1, val0, sp4, count;
    s32 r12, r1w, lr, r2y;
    s32 outer, inner;
    u16 arrval; u8 r10idx, r3b;
    s32 vv1, vv0; u16 r9f;
    u8 idx2; void *r2base;
    s32 count2, val1b, val0b, v0c, v0c2, v0c3, sp4b, outer2, inner2;
    u8 idx3; u16 r9v, r8v, r10v; u8 r0a;
    s32 r10d, r9d, r8d, r10d2, r8d2, r9f2, r0f;

    if (M2C_FIELD(arg0, void **, 112) != 0) { func_0202d858(); return; }
    q = M2C_FIELD(arg0, void **, 108);
    if (q != 0) {
        if (M2C_FIELD(arg0, u8 *, 122) == 0) {
            flag = M2C_FIELD(q, u8 *, 89);
            a = M2C_FIELD(q, s16 *, 90);
            b = M2C_FIELD(q, s16 *, 8);
            c = M2C_FIELD(q, s16 *, 92);
            d = M2C_FIELD(q, s16 *, 10);
            if (flag == 0) { a = M2C_FIELD(q, s16 *, 12); c = M2C_FIELD(q, s16 *, 14); }
            v2 = (s32)(s16)(b - 4);
            v1 = a + v2; v0 = d + c; v3 = d;
            v2 >>= 3; v3 >>= 3; v1 >>= 3; v0 >>= 3;
            if (v2 < 0) v2 = 0; if (v3 < 0) v3 = 0;
            if (v1 < 0) v1 = 0; if (v0 < 0) v0 = 0;
            if (v1 > 32) v1 = 32; if (v0 > 24) v0 = 24;
            x = (u8)v2; xlim = (u8)v1;
            if (x < xlim) {
                ylim = (u8)v0; y = (u8)v3;
                do {
                    y = (u8)v3;
                    while (y < ylim) { bit_array2_d_set_bit(field_visibility_grid, x, y, 1); y++; }
                    x++;
                } while (x < xlim);
            }
        }
        sprite_quad_submit(M2C_FIELD(arg0, void **, 108));
        return;
    }
    r0p = M2C_FIELD(arg0, void **, 116);
    if (r0p == 0) return;
    r1p = M2C_FIELD(r0p, void **, 44);
    if (r1p == 0) return;
    r1p = (u8 *)r1p + 12;
    if (M2C_FIELD(arg0, u8 *, 121) != 0) {
        idx = M2C_FIELD(arg0, u8 *, 120);
        r2p = M2C_FIELD(arg0, void **, 104);
        arg = (void *)((u8 *)arg0 + 16);
        r4v = get_anim_width(arg, idx, r2p);
        idx = M2C_FIELD(arg0, u8 *, 120);
        r2p = M2C_FIELD(arg0, void **, 104);
        arg = (void *)((u8 *)arg0 + 16);
        ystep = get_anim_height(arg, idx, r2p);
        idxb = M2C_FIELD(arg0, u8 *, 120);
        r3p = M2C_FIELD(arg0, void **, 24);
        count = 0;
        val0 = *(u16 *)((u8 *)r3p + (idxb << 2));
        val1 = *(u16 *)((u8 *)r3p + (idxb << 2) + 2);
        bval = val0;
        if (val0 <= val1) { do { count++; bval += 32; } while (bval <= val1); }
        sp4 = val1 - (val0 + ((count - 1) << 5)) + 1;
        outer = 0;
        if (count <= 0) return;
        do {
            inner = 0;
            while (inner < sp4) {
                r12 = M2C_FIELD(arg0, u16 *, 128);
                if (r12 < M2C_FIELD(arg0, u16 *, 128) + M2C_FIELD(arg0, u16 *, 124)) {
                    do {
                        lr = M2C_FIELD(arg0, u16 *, 130);
                        if (lr < M2C_FIELD(arg0, u16 *, 130) + M2C_FIELD(arg0, u16 *, 126)) {
                            do {
                                r10idx = M2C_FIELD(arg0, u8 *, 120);
                                r3b = M2C_FIELD(arg0, u8 *, 10);
                                arrval = *(u16 *)((u8 *)M2C_FIELD(arg0, void **, 24) + (r10idx << 2));
                                vv1 = outer + (lr >> 3);
                                vv0 = inner + arrval;
                                r9f = (outer << 5) + vv0 + (r3b << 12);
                                ((u16 *)r1p)[inner + (r12 >> 3) + (vv1 << 5)] = r9f;
                                lr += ystep;
                            } while (lr < M2C_FIELD(arg0, u16 *, 130) + M2C_FIELD(arg0, u16 *, 126));
                        }
                        r12 += r4v;
                    } while (r12 < M2C_FIELD(arg0, u16 *, 128) + M2C_FIELD(arg0, u16 *, 124));
                }
                inner++;
            }
            outer++;
        } while (outer < count);
        return;
    }
    idx2 = M2C_FIELD(arg0, u8 *, 120);
    r2base = M2C_FIELD(arg0, void **, 24);
    count2 = 0;
    val0b = *(u16 *)((u8 *)r2base + (idx2 << 2));
    val1b = *(u16 *)((u8 *)r2base + (idx2 << 2) + 2);
    v0c = val0b;
    if (val0b <= val1b) { do { v0c += 32; count2++; } while (v0c <= val1b); }
    v0c2 = val0b + ((count2 - 1) << 5);
    v0c3 = val1b - v0c2;
    sp4b = v0c3 + 1;
    outer2 = 0;
    if (count2 <= 0) return;
    inner2 = 0;
    do {
        inner2 = 0;
        while (inner2 < sp4b) {
            idx3 = M2C_FIELD(arg0, u8 *, 120);
            r9v = M2C_FIELD(arg0, u16 *, 128);
            r8v = M2C_FIELD(arg0, u16 *, 130);
            r0a = M2C_FIELD(arg0, u8 *, 10);
            r10v = *(u16 *)((u8 *)M2C_FIELD(arg0, void **, 24) + (idx3 << 2));
            r10d = inner2 + r10v;
            r9d = inner2 + (r9v >> 3);
            r8d = outer2 + (r8v >> 3);
            r10d2 = (outer2 << 5) + r10d;
            r8d2 = r9d + (r8d << 5);
            inner2++;
            r9f2 = r10d2 + (r0a << 12);
            r0f = r8d2 << 1;
            *(u16 *)((u8 *)r1p + r0f) = (u16)r9f2;
            if (inner2 >= sp4b) break;
        }
        outer2++;
    } while (outer2 < count2);
    return;
}
/* Set the engine's default tint and forward it to the attached 96-byte base
 * effect's two tint bytes. NOTE (same execution): the store-then-reload
 * forwarding shape is shared with sprite_ui_engine_set_shade and
 * sprite_ui_engine_set_opacity; no byte-identical whole-function twin. */
void sprite_ui_engine_set_tint(void *engine, u8 tint) {
    u8 storedTint;
    void *baseEffect;

    M2C_FIELD(engine, u8 *, SPRITE_UI_TINT) = tint;
    baseEffect = M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT);
    if (baseEffect != NULL) {
        storedTint = M2C_FIELD(engine, u8 *, SPRITE_UI_TINT);
        M2C_FIELD(baseEffect, u8 *, BASE_FX_TINT) = storedTint;
        M2C_FIELD(baseEffect, u8 *, BASE_FX_TINT_ALT) = storedTint;
    }
}

/* Set up a widget sprite's animation layers: with an overlay sprite (+108)
 * blit two animations, otherwise blit one tile layer from +116. Both paths
 * share the same tail (the anim's tile-index byte at +15 is copied to +31
 * and +10). get_anim_width/get_anim_height and get_anim_x/get_anim_y are
 * paired "same execution" helpers, differing only in their frame offsets. */
void update_widget_sprite_anim(void *sprite, s32 overlayAnimId, s32 baseAnimId, s32 frameIndex)
{
  s32 draw_tilemap_anim(s32, s16, s16, s32, s32, s32, s16, s16);
  s32 draw_composite_anim(s32, s32, s32, s32, s16, s16, s16, s16);
  u16 get_anim_width(void *, s32, void *);
  u16 get_anim_height(void *, s32, void *);
  s16 get_anim_y(void *, s32, s32);
  s16 get_anim_x(void *, s32, s32);
  void *get_widget_anim(s32, s32);
  s32 get_widget_gfx_id(s32);
  extern s32 *g_game_state_root;
  s32 tileWidth;
  s32 frameWidth;
  s32 cellHeight;
  s32 cellWidth;
  s16 baseX;
  s32 tileFrameWidth;
  s32 unusedTemp;
  s32 tileAnimX;
  s32 tileHeight;
  s32 tileX;
  s32 tileY;
  s32 overlayTile;
  s32 baseTile;
  void *overlayAnim;
  void *baseAnim;
  void *tileAnim;
  s32 gfxId;
  if ((*((s32 *) (((char *) sprite) + 108))) != 0)
  {
    s32 overlayX, overlayY, frameX, baseY;
    overlayAnim = get_widget_anim(overlayAnimId, 0);
    baseAnim = get_widget_anim(baseAnimId, 0);
    gfxId = get_widget_gfx_id(overlayAnimId);
    overlayTile = *((s32 *) ((u8 *) g_game_state_root + (*((u8 *) ((u8 *) g_game_state_root + (gfxId * 3) + 2302)) * 4) + 4));
    gfxId = get_widget_gfx_id(baseAnimId);
    baseTile = *((s32 *) ((u8 *) g_game_state_root + (*((u8 *) ((u8 *) g_game_state_root + (gfxId * 3) + 2302)) * 4) + 4));
    cellWidth = get_anim_width(sprite + 16, 0, 0);
    cellHeight = get_anim_height(sprite + 16, 0, 0);
    overlayX = get_anim_x(overlayAnim, 0, *((s32 *) (((char *) sprite) + 104)));
    overlayY = get_anim_y(overlayAnim, 0, *((s32 *) (((char *) sprite) + 104)));
    baseX = get_anim_x(baseAnim, 0, 0);
    frameWidth = get_anim_width(sprite + 16, 0, 0);
    baseY = get_anim_y(baseAnim, 0, 0);
    frameX = frameIndex * frameWidth + baseX;
    draw_composite_anim(overlayTile, baseTile, cellWidth, cellHeight, overlayX, overlayY, frameX, baseY);
    *((u8 *) (((char *) sprite) + 31)) = (u8) (*((u8 *) (((char *) baseAnim) + 15)));
    *((u8 *) (((char *) sprite) + 10)) = (u8) (*((u8 *) (((char *) baseAnim) + 15)));
    return;
  }
  if ((*((s32 *) (((char *) sprite) + 116))) == 0)
  {
    return;
  }
  {
    s32 tileFrameX;
    s32 tileAnimY;
    tileAnim = get_widget_anim(baseAnimId, 0);
    tileX = get_anim_x(sprite + 16, 0, 0);
    tileY = get_anim_y(sprite + 16, 0, 0);
    tileWidth = get_anim_width(sprite + 16, 0, 0);
    tileHeight = get_anim_height(sprite + 16, 0, 0);
    tileAnimX = get_anim_x(tileAnim, 0, *((s32 *) (((char *) sprite) + 104)));
    tileFrameWidth = get_anim_width(sprite + 16, 0, 0);
    tileAnimY = get_anim_y(tileAnim, 0, *((s32 *) (((char *) sprite) + 104)));
    tileFrameX = frameIndex * tileFrameWidth + tileAnimX;
    draw_tilemap_anim(*((s32 *) (((char *) sprite) + 116)), tileX, tileY, tileWidth, tileHeight, *((s32 *) (((char *) sprite) + 104)), tileFrameX, tileAnimY);
    *((u8 *) (((char *) sprite) + 31)) = (u8) (*((u8 *) (((char *) tileAnim) + 15)));
    *((u8 *) (((char *) sprite) + 10)) = (u8) (*((u8 *) (((char *) tileAnim) + 15)));
  }
}

/* Set the sprite UI engine's default shade and forward it to the attached base
 * effect's GX depth, biased by BASE_FX_DEPTH_BIAS. NOTE (same execution): the
 * base-effect setup in sprite_ui_engine_set_anim writes this same depth from the
 * shade byte; sprite_ui_engine_set_tint mirrors the store-then-forward shape
 * with a different field. No byte-identical whole-function twin is known. */
void sprite_ui_engine_set_shade(void *engine, u8 shade) {
    void *baseEffect;

    M2C_FIELD(engine, u8 *, SPRITE_UI_SHADE) = shade;
    baseEffect = M2C_FIELD(engine, void **, SPRITE_UI_BASE_EFFECT);
    if (baseEffect == NULL) {
        return;
    }
    M2C_FIELD(baseEffect, s16 *, BASE_FX_DEPTH) = (s16)(M2C_FIELD(engine, u8 *, SPRITE_UI_SHADE) + BASE_FX_DEPTH_BIAS);
}
