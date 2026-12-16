/* 17 functions from 0x0203C78C to 0x0203D6D0 (main), found by ds-decomp. */
#include "common.h"

extern u8 g_field_map_tilemap[];
extern u8 g_entity_query_filter;
extern u32 g_field_manager;

extern s32 g_resource_bank;
/* Scans the 10x12 grid of field cells, stamps the blocked tile marker into
 * each cell whose tile probe finds an entity flagged as a blocker, then
 * flushes and uploads g_field_map_tilemap. The flush/resource/upload tail has
 * the same execution as the matching tail in field_draw_query_selection_highlight and func_02038890. */
void draw_field_map_blocked_cells(void *fieldObj) {
    void vector2f_init_xy(void *, void *, void *);
    void world_fx_to_byte_board_pos(void *, void *);
    void u16_array_fill(s32, void *, s32);
    void init_byte_board_pos(void *, s32, s32);
    void set_pos_query_filter(void *, void *, void *);
    void pos_list_init(void *, s32);
    void find_matching_positions(void *, void *, void *, s32);
    s32 pos_list_count(void *);
    void pos_list_get_ref(void *, s32);
    s32 get_entity_at_queried_pos(void);
    void *field_map_tile_ptr(s32);
    void stack_array_entity_ref_slot_00(void *);
    void clean_invalidate_dcache_range(void *, s32);
    s32 display_object_size12_functor_acquire(s32, void *, void *);
    s32 vram_transfer_functor_impl_init(s32, void *, void *);
    void display_object_register(s32, s32, void *, s32, s32, s32, s32);
    s32 get_query_param_pair(void);
    u8 work[112];
    s32 filter;
    s32 row, col, base, count, resource, idx, entity;
    *(s32 *)(work + 12) = (s32) * (s16 *)((u8 *)fieldObj + FIELD_ORIGIN_X) << 12;
    *(s32 *)(work + 8) = (s32) * (s16 *)((u8 *)fieldObj + FIELD_ORIGIN_Y) << 12;
    vector2f_init_xy(work + 24, work + 12, work + 8);
    world_fx_to_byte_board_pos(work + 16, work + 24);
    u16_array_fill(31, (void *)g_field_map_tilemap, 1536);
    row = 0;
    base = 0;
    for (; row < FIELD_MAP_CELLS_Y; row++) {
        idx = base;
        for (col = 0; col < FIELD_MAP_CELLS_X; col++) {
            init_byte_board_pos(work + 0, (col + work[20]) & 255, (row + work[21]) & 255);
            *(u8 *)&filter = g_entity_query_filter;
            set_pos_query_filter(work + 100, work + 0, &filter);
            pos_list_init(work + 36, 1);
            resource = g_field_manager;
            find_matching_positions((void *)resource, work + 36, work + 100, get_query_param_pair());
            for (count = 0; count < pos_list_count(work + 36); count++) {
                pos_list_get_ref(work + 36, count);
                entity = get_entity_at_queried_pos();
                if (entity && *(u8 *)((u8 *)entity + FIELD_ENTITY_BLOCKER)) {
                    *(u16 *)field_map_tile_ptr(idx) = FIELD_MAP_TILE_BLOCKED;
                    *(u16 *)field_map_tile_ptr(idx + 1) = FIELD_MAP_TILE_BLOCKED;
                    *(u16 *)field_map_tile_ptr(idx + 2) = FIELD_MAP_TILE_BLOCKED;
                    *(u16 *)field_map_tile_ptr(idx + 32) = FIELD_MAP_TILE_BLOCKED;
                    *(u16 *)field_map_tile_ptr(idx + 33) = FIELD_MAP_TILE_BLOCKED;
                    *(u16 *)field_map_tile_ptr(idx + 34) = FIELD_MAP_TILE_BLOCKED;
                }
            }
            stack_array_entity_ref_slot_00(work + 36);
            idx += FIELD_MAP_CELL_TILES_X;
        }
        base += 64;
    }
    *((u8 *)fieldObj + FIELD_REDRAW_GUARD) = 1;
    clean_invalidate_dcache_range((void *)g_field_map_tilemap, 1664);
    resource = display_object_size12_functor_acquire(12, &g_resource_bank, (void *)4073);
    if (resource)
        resource = vram_transfer_functor_impl_init(resource, &g_resource_bank, (void *)4073);
    display_object_register(22, 0, (void *)g_field_map_tilemap, 1664, 0, resource, 0);
    *((u8 *)fieldObj + FIELD_REDRAW_GUARD) = 0;
}

/* Initialises `out` with point2d_init, then stores the signed x/y difference
 * between the two tagged byte board positions `lhs` and `rhs` as s16 fields.
 * NOTE (same execution): add_byte_board_pos runs the same load/add pair but
 * writes s8 sums; this one writes s16 differences into a FieldViewPoint. */
void board_pos_delta(FieldViewPoint *out, void *lhs, void *rhs) {
    M2C_UNK point2d_init();
    point2d_init();
    out->x = (s16)(M2C_FIELD(lhs, u8 *, BOARD_POS_X) - M2C_FIELD(rhs, u8 *, BOARD_POS_X));
    out->y = (s16)(M2C_FIELD(lhs, u8 *, BOARD_POS_Y) - M2C_FIELD(rhs, u8 *, BOARD_POS_Y));
}

void board_pos_to_field_point(FieldViewPoint *outPoint, void *fieldState, s32 boardPos) {
    M2C_UNK board_pos_to_fx(void *, s32);
    M2C_UNK point2d_init();
    s32 fxPoint[3];
    s32 fxX;
    s32 fxY;

    /* Converts a byte board position to a pixel point relative to the field's origin. */
    point2d_init();
    board_pos_to_fx(fxPoint, boardPos);
    fxX = fxPoint[1];
    fxY = fxPoint[2];
    outPoint->x = fxX >> FX_SHIFT;
    outPoint->y = fxY >> FX_SHIFT;
    outPoint->x -= *(s16 *)((u8 *)fieldState + FIELD_ORIGIN_X);
    outPoint->y -= *(s16 *)((u8 *)fieldState + FIELD_ORIGIN_Y);
}

void board_pos_copy_from_ref(M2C_UNK, s32);
extern s32 g_current_floor;
extern u8 g_field_holder[];
// Same execution as the original: only MWCC's r1/r2 register-home tie-break
// on the final halfword mask sequence differs (99.6% byte match).
void func_0203ca74(s32 arg0) {
    s32 floor_get_pixel_width(s32);
    s32 floor_get_pixel_height(s32);
    void make_board_pos(void *, s32, s32);
    void field_clamp_point_to_board(void *, void *, void *);
    void field_set_origin(void *, void *);
    s16 sp10[4];
    s16 sp8[4];
    s16 sp0[4];
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s16 adjusted;
    s16 a, b;
    board_pos_copy_from_ref((M2C_UNK)sp10, arg0);
    adjusted = sp10[2] - 136;
    sp10[2] = adjusted;
    sp10[3] = sp10[3] - 40;
    x = sp10[2];
    if (x < 0) return;
    if (x >= 96) return;
    y = sp10[3];
    if (y < 0) return;
    if (y >= 96) return;
    width = floor_get_pixel_width(g_current_floor);
    height = floor_get_pixel_height(g_current_floor);
    x = ((width - 1) * sp10[2]) / 95 - 128;
    y = ((height - 1) * sp10[3]) / 95 - 96;
    make_board_pos(sp8, (s16)x, (s16)y);
    field_clamp_point_to_board(sp0, *(void **)(g_field_holder + 4), sp8);
    a = sp0[2];
    b = sp0[3];
    a &= 65528;
    b &= 65528;
    sp8[2] = a;
    sp8[3] = b;
    field_set_origin(*(void **)(g_field_holder + 4), sp8);
}
/* Copy the tagged BoardPos embedded at REF_BOARD_POS_OFFSET of a unit/entity
 * reference into `dst`.
 * NOTE (same execution): board_pos_copy_query_max_corner and board_pos_copy_from_query_rect_max are the same
 * board_pos_copy tail-call wrapper, with the source position at +12 and +20;
 * no byte-identical twin of this +28 version is known. */
void board_pos_copy_from_ref(M2C_UNK dst, s32 ref) {
    M2C_UNK board_pos_copy(M2C_UNK, s32);
    board_pos_copy(dst, ref + REF_BOARD_POS_OFFSET);
}

/* func_0203cbb8: 99.9% (score 10). Only diff is register allocation in the
 * 2nd make_board_pos call: target `ldr r2,[sp,#140]; mov r2,r2,lsl#4`,
 * MWCC `ldr r0,[sp,#140]; mov r2,r0,lsl#4`. Same execution; regalloc
 * artifact (register asm blocked here as this is not the file's 1st func). */
#pragma opt_schedule off
void func_0203cbb8(void *arg0,int arg1,short arg2,int arg3){
    void fx_vec2_div_by_8(M2C_UNK,s32);
    void fx_copy(void *,void *);
    s32 a[39];
    s16 w;
    register s32 y2;
    board_pos_to_fx(&a[36],arg1);
    func_020f27b8(&a[33]);
    a[13]=(s32)*(s16*)((u8*)arg0+94)<<12;
    a[12]=(s32)*(s16*)((u8*)arg0+96)<<12;
    vector2f_init_xy(&a[30],&a[13],&a[12]);
    a[6]=a[31];
    fx_sub_q12_ptr(&a[7],&a[37],&a[6]);
    a[8]=a[32];
    fx_sub_q12_ptr(&a[9],&a[38],&a[8]);
    a[11]=0x18000;
    a[10]=0x10000;
    vector2f_init_xy(&a[27],&a[11],&a[10]);
    vec2_add(&a[24],&a[36],&a[27]);
    a[4]=a[25];
    fx_copy(&a[34],&a[4]);
    a[5]=a[26];
    fx_copy(&a[35],&a[5]);
    fx_vec2_div_by_8((s32)&a[21],(s32)&a[36]);
    a[2]=a[22];
    fx_copy(&a[37],&a[2]);
    a[3]=a[23];
    fx_copy(&a[38],&a[3]);
    fx_vec2_div_by_8((s32)&a[18],(s32)&a[33]);
    a[0]=a[19];
    fx_copy(&a[34],&a[0]);
    a[1]=a[20];
    fx_copy(&a[35],&a[1]);
    make_board_pos(&a[16],(a[37]<<4)>>16,(a[38]<<4)>>16);
    y2=(a[35]<<4)>>16;
    make_board_pos(&a[14],(a[34]<<4)>>16,y2);
    w=*(s16*)((u8*)a+60);
    if(w<0||*(s16*)((u8*)a+62)<0)return;
    if(*(s16*)((u8*)a+68)>31||*(s16*)((u8*)a+70)>23)return;
    if(*(s16*)((u8*)a+68)<0)*(s16*)((u8*)a+68)=0;
    if(*(s16*)((u8*)a+70)<0)*(s16*)((u8*)a+70)=0;
    if(w>32)*(s16*)((u8*)a+60)=32;
    if(*(s16*)((u8*)a+62)>24)*(s16*)((u8*)a+62)=24;
    if((u8)*(s16*)((u8*)a+70)>=(u8)*(s16*)((u8*)a+62))return;
    {u8 x,y;for(y=(u8)*(s16*)((u8*)a+70);y<(u8)*(s16*)((u8*)a+62);y++){for(x=(u8)*(s16*)((u8*)a+68);x<(u8)*(s16*)((u8*)a+60);x++){*(s16*)field_map_tile_at_xy(x,y)=arg2;}}}
}
#pragma opt_schedule reset
void fx_vec2_div_by_8(M2C_UNK outVec, s32 srcVec) {
    M2C_UNK fx_div_by_whole(M2C_UNK *, s32, M2C_UNK);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    /* Divides a fixed-point vec2's Q12 x/y components (FX_VEC2_X/Y) by 8,
     * then builds a fresh vector2f from the two quotients.
     * NOTE (same execution): unlike the fx_pair_step_init / vec2_div family,
     * this uses vector2f_init_xy (vtable + two components) instead of
     * fx_vec_init + fx_copy, so no byte-identical whole-function twin is known. */
    M2C_UNK quotientX;
    M2C_UNK quotientY;

    fx_div_by_whole(&quotientX, srcVec + FX_VEC2_X, 8);
    fx_div_by_whole(&quotientY, srcVec + FX_VEC2_Y, 8);
    vector2f_init_xy(outVec, &quotientX, &quotientY);
}

/* Copies the min/max corner tiles of two tagged board positions into the field
 * scene's cursor rectangle (FIELD_CURSOR_MIN_X/Y..MAX_X/Y), then clamps the
 * cached view origin and records whether it moved in FIELD_SCENE_ORIGIN_FLAG.
 * NOTE (same execution): world_load_terrain_chunk passes (0,0) and
 * (width-1,height-1) as the corners; no byte-identical twin of this setter is known. */
void field_scene_set_cursor_rect(void *fieldScene, void *minPos, void *maxPos) {
    s8 field_scene_clamp_origin(void *);
    M2C_FIELD(fieldScene, u8 *, FIELD_CURSOR_MIN_X) = (u8)M2C_FIELD(minPos, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(fieldScene, u8 *, FIELD_CURSOR_MIN_Y) = (u8)M2C_FIELD(minPos, u8 *, BOARD_POS_TILE_Y);
    M2C_FIELD(fieldScene, u8 *, FIELD_CURSOR_MAX_X) = (u8)M2C_FIELD(maxPos, u8 *, BOARD_POS_TILE_X);
    M2C_FIELD(fieldScene, u8 *, FIELD_CURSOR_MAX_Y) = (u8)M2C_FIELD(maxPos, u8 *, BOARD_POS_TILE_Y);
    M2C_FIELD(fieldScene, s8 *, FIELD_SCENE_ORIGIN_FLAG) = field_scene_clamp_origin(fieldScene);
}

/* Returns 1 when the tagged board position's x/y bytes (BOARD_POS_X/Y) fall
 * inside the field state's cursor rectangle FIELD_CURSOR_MIN_X/Y..MAX_X/Y.
 * NOTE (same execution): no byte-identical twin exists; the footprint-aware
 * counterpart is_step_in_field_cursor_bounds (main_0205603C.c) checks the same
 * rectangle but also accounts for a unit's part size. */
s32 is_pos_in_field_cursor_bounds(void *fieldState, void *boardPos) {
    u8 posX;
    u8 posY;

    posX = M2C_FIELD(boardPos, u8 *, BOARD_POS_X);
    if (((u32)posX <= (u32)M2C_FIELD(fieldState, u8 *, FIELD_CURSOR_MAX_X)) && ((u32)posX >= (u32)M2C_FIELD(fieldState, u8 *, FIELD_CURSOR_MIN_X))) {
        posY = M2C_FIELD(boardPos, u8 *, BOARD_POS_Y);
        if (((u32)posY <= (u32)M2C_FIELD(fieldState, u8 *, FIELD_CURSOR_MAX_Y)) && ((u32)posY >= (u32)M2C_FIELD(fieldState, u8 *, FIELD_CURSOR_MIN_Y))) {
            return 1;
        }
    }
    return 0;
}

/* Clamps the field scene's cached view origin (s16 pixels at FIELD_SCENE_ORIGIN_X/Y)
 * into the board's tile bounds: the min edge is col*FIELD_TILE_W / row*FIELD_TILE_H
 * at FIELD_CURSOR_MIN_X/Y, and the max edge is col*FIELD_TILE_W - (FIELD_QUERY_SCREEN_W
 * - FIELD_TILE_W) / row*FIELD_TILE_H - (FIELD_QUERY_SCREEN_H - FIELD_TILE_H) at
 * FIELD_CURSOR_MAX_X/Y, so a whole viewport stays on the board. Returns 1 when an
 * axis was clamped, 0 otherwise.
 * NOTE (same execution): no byte-identical twin exists; field_clamp_point_to_board
 * (main_02038F28.c) uses the same min/max board bounds but clamps a FieldViewPoint
 * in Q12 space and is not the same routine. */
s8 field_scene_clamp_origin(void *fieldScene) {
    s32 limit;
    s8 clamped = 0;
    limit = *(u8 *)((u8 *)fieldScene + FIELD_CURSOR_MIN_X) * FIELD_TILE_W;
    if (*(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_X) < limit) {
        *(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_X) = limit;
        clamped = 1;
    }
    limit = *(u8 *)((u8 *)fieldScene + FIELD_CURSOR_MIN_Y) * FIELD_TILE_H;
    if (*(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_Y) < limit) {
        *(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_Y) = limit;
        clamped = 1;
    }
    limit = *(u8 *)((u8 *)fieldScene + FIELD_CURSOR_MAX_X) * FIELD_TILE_W - (FIELD_QUERY_SCREEN_W - FIELD_TILE_W);
    if (*(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_X) > limit) {
        *(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_X) = limit;
        clamped = 1;
    }
    limit = *(u8 *)((u8 *)fieldScene + FIELD_CURSOR_MAX_Y) * FIELD_TILE_H - (FIELD_QUERY_SCREEN_H - FIELD_TILE_H);
    if (*(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_Y) > limit) {
        *(s16 *)((u8 *)fieldScene + FIELD_SCENE_ORIGIN_Y) = limit;
        clamped = 1;
    }
    return clamped;
}

/* Initialise an output Vec2b, clamp a byte board position into the 96x96 field
 * query window and store its local tile coordinates at +4/+5. The field-state
 * argument is unused. NOTE (same execution): func_0203ca74 rebases its board
 * position by the same (136, 40) origin when updating the field origin. */
void board_pos_to_query_tile(void *outTile, void *fieldState, void *boardPos) {
    s32 vector2u8_init();

    vector2u8_init();

#define CLAMP_X(x) (((x) > FIELD_QUERY_BOARD_MIN_X ? (x) : FIELD_QUERY_BOARD_MIN_X) < FIELD_QUERY_BOARD_MAX_X ? ((x) <= FIELD_QUERY_BOARD_MIN_X ? FIELD_QUERY_BOARD_MIN_X : (x)) : FIELD_QUERY_BOARD_MAX_X)
    *(u8 *)((u8 *)outTile + BOARD_POS_TILE_X) = CLAMP_X(*(u8 *)((u8 *)boardPos + BOARD_POS_TILE_X)) - FIELD_QUERY_BOARD_MIN_X;
#define CLAMP_Y(x) (((x) > FIELD_QUERY_BOARD_MIN_Y ? (x) : FIELD_QUERY_BOARD_MIN_Y) < FIELD_QUERY_BOARD_MAX_Y ? ((x) <= FIELD_QUERY_BOARD_MIN_Y ? FIELD_QUERY_BOARD_MIN_Y : (x)) : FIELD_QUERY_BOARD_MAX_Y)
    *(u8 *)((u8 *)outTile + BOARD_POS_TILE_Y) = CLAMP_Y(*(u8 *)((u8 *)boardPos + BOARD_POS_TILE_Y)) - FIELD_QUERY_BOARD_MIN_Y;
}

void set_entity_orientation_matrix(s32 entity) {
    s32 entity_get_facing_vec(void);
    void fx_pos_init_from_entity(void *, s32);
    M2C_UNK vector2f_init_xy(M2C_UNK, M2C_UNK *, M2C_UNK *);
    void vec2_normalize(void *);
    void fx_negate(void *, void *);
    void fx_copy(void *, void *);
    void angle_cos_to_q12_degrees(s32 *, s32 *);
    void fx_cos(void *, void *);
    void fx_sin(void *, void *);
    void mtx_rot_x33(void *, s32, s32);
    void func_02109360(void *, s32, s32);
    void func_02109394(void *, void *, void *);
    s32 yawScale, cosYaw, sinYaw, defaultX, defaultY, atanArg, atanOut, scaled;
    s32 zero, cosZero, negScale, negated, sinInput;
    typedef struct {
        s32 m[9];
    } OrientationMatrix;
    typedef struct {
        u8 pad[ENTITY_ORIENTATION_MATRIX];
        OrientationMatrix m;
    } EntityWithOrientation;
    s32 facing[3], defaultFacing[3], tiltMatrix[9], yawMatrix[9];
    OrientationMatrix resultMatrix;
    s32 *sinPtr;
    int i;
    /* Derive the entity's yaw from the facing vector at +280, combine a fixed
     * X tilt with that Y rotation, then cache the 3x3 matrix at +152 for the
     * entity's bounds pass. No same-execution sibling was found. */
    fx_pos_init_from_entity(facing, entity_get_facing_vec());
    defaultX = 0;
    defaultY = -4096;
    vector2f_init_xy((M2C_UNK)defaultFacing, &defaultX, &defaultY);
    vec2_normalize(facing);
    yawScale = 0;
    cosYaw = 0;
    if (facing[1] != 0 || facing[2] != 0) {
        atanArg = facing[2];
        fx_negate(&atanOut, &atanArg);
        fx_copy(&cosYaw, &atanOut);
        angle_cos_to_q12_degrees(&scaled, &cosYaw);
        fx_copy(&yawScale, &scaled);
    } else {
        zero = 0;
        fx_cos(&cosZero, &zero);
        fx_copy(&cosYaw, &cosZero);
    }
    if (facing[1] < 0) {
        negScale = yawScale;
        fx_negate(&negated, &negScale);
        sinPtr = &negated;
    } else {
        sinPtr = &yawScale;
    }
    sinInput = *sinPtr;
    fx_sin(&sinYaw, &sinInput);
    mtx_rot_x33(tiltMatrix, 2896, -2896);
    func_02109360(yawMatrix, sinYaw, cosYaw);
    func_02109394(yawMatrix, tiltMatrix, &resultMatrix);
    ((EntityWithOrientation *)entity)->m = resultMatrix;
}

s32 angle_from_cos(s32);
void angle_cos_to_q12_degrees(s32 *outDegreesQ12, s32 *cosValue) {
    /* Inverts a Q12 cosine into a 65536-unit turn angle and converts it to a
     * round-to-nearest Q12 degree value in [0, 180] (a cosine spans half a turn).
     * NOTE (same execution): no byte-identical twin of this helper is known;
     * both callers recover a whole-degree step with a >> FX_Q12_SHIFT. */
    s32 angleScaled = angle_from_cos(*cosValue) << FX_Q12_SHIFT;
    *outDegreesQ12 = (s32)(((s64)angleScaled * TRIG_COS_TO_Q12_DEG_SCALE + FX_ROUND_BIAS_32) >> 32);
}

#pragma scheduling off
#pragma opt_local_regs off
void func_0203d148(s32 arg0) {
    /* Same execution as target. */
    typedef struct { s32 m[9]; } Mat9;
    typedef struct { s32 a, b, c; } Vec3;
    s32 field_map_ui_effect_slot_find_by_id_group(s32, s32);
    void func_020875d4(void *);
    void func_02109270(void *, s32, s32, s32);
    void func_02109394(void *, void *, void *);
    void mtx_mult_vec33(void *, void *, void *);

    s32 sp[48];
    s32 *p;
    s16 *s;
    s32 i;

    *(Mat9 *)&sp[15] = *(Mat9 *)((u8 *)arg0 + 152);
    func_020875d4((void *)((u8 *)arg0 + 228));
    p = *(s32 **)((u8 *)field_map_ui_effect_slot_find_by_id_group(
        *(u16 *)(*(s32 *)(*(s32 *)(arg0 + 224) + 4) + 4),
        *(u8 *)(arg0 + 213)) + 4);
    func_02109270(&sp[6], p[14], p[14], p[14]);
    func_02109394(&sp[15], &sp[6], &sp[15]);

    sp[0] = 0x7fffffff;
    sp[1] = 0x7fffffff;
    sp[2] = 0x7fffffff;
    sp[3] = (s32)0x80000000;
    sp[4] = (s32)0x80000000;
    sp[5] = (s32)0x80000000;

    s = (s16 *)p;
    sp[24] = s[22];
    sp[25] = s[23];
    sp[26] = s[24];
    sp[27] = s[22] + s[25];
    sp[28] = s[23];
    sp[29] = s[24];
    sp[30] = s[22];
    sp[31] = s[23] + s[26];
    sp[32] = s[24];
    sp[33] = s[22] + s[25];
    sp[34] = s[23] + s[26];
    sp[35] = s[24];
    sp[36] = s[22];
    sp[37] = s[23];
    sp[38] = s[24] + s[27];
    sp[39] = s[22] + s[25];
    sp[40] = s[23];
    sp[41] = s[24] + s[27];
    sp[42] = s[22];
    sp[43] = s[23] + s[26];
    sp[44] = s[24] + s[27];
    sp[45] = s[22] + s[25];
    sp[46] = s[23] + s[26];
    sp[47] = s[24] + s[27];

    {
        s32 *v = &sp[24];
        s32 *w = &sp[24];
        for (i = 0; i < 8; i++) { mtx_mult_vec33(w, &sp[15], v); v += 3; w += 3; }
    }

    {
        s32 i;
        volatile s32 *v;
        s32 vx, vy, vz;
        s32 min0, min1, min2;
        s32 max0, max1, max2;

        v = &sp[24];
        for (i = 0; i < 8; i++) {
            vx = v[0];
            vy = v[1];

            min0 = sp[0];
            if (min0 >= vx) min0 = vx;
            sp[0] = min0;

            min1 = sp[1];
            if (min1 >= vy) min1 = vy;
            vz = v[2];
            min2 = sp[2];
            sp[1] = min1;
            if (min2 >= vz) min2 = vz;
            max0 = sp[3];
            sp[2] = min2;
            if (max0 <= vx) max0 = vx;
            sp[3] = max0;

            max1 = sp[4];
            if (max1 <= vy) max1 = vy;
            sp[4] = max1;

            max2 = sp[5];
            if (max2 <= vz) max2 = vz;
            sp[5] = max2;

            v += 3;
        }
    }

    *(Vec3 *)((u8 *)arg0 + 188) = *(Vec3 *)&sp[0];
    *(Vec3 *)((u8 *)arg0 + 200) = *(Vec3 *)&sp[3];
}
void func_020882bc(void *, void *, void *);
void pos_list_init(void *, s32);
void stack_array_entity_ref_slot_00(void *);
s32 pos_list_count(void *);
void pos_list_get_ref(void *, s32);
int vector2u8_init();
s32 get_entity_at_queried_pos(void);
s32 unit_should_draw_direction_overlay(void);
void set_entity_orientation_matrix(s32);
void field_scene_query_box_corners(void *, void *, void *);
/* Walk the board tiles inside the field scene's visible query box and set the
 * orientation matrix of every unit that should show a direction overlay, so its
 * facing arrow is drawn at the right angle this frame.  The two box corners and
 * the entity-reference position list are stack-local and released on exit.
 * NOTE (same execution): field_refresh_visible_unit_direction_overlay_bounds is
 * byte-for-byte identical except that it calls func_0203d148 (direction-effect
 * bounds) instead of set_entity_orientation_matrix; the field update in
 * main_02038F28.c invokes both in sequence. */
void field_set_visible_unit_orientations(void *fieldScene) {
    u8 positions[64];
    ByteBoardPos boxMin;
    ByteBoardPos boxMax;
    s32 entity;
    s32 posIndex;

    vector2u8_init(&boxMin);
    vector2u8_init(&boxMax);
    field_scene_query_box_corners(fieldScene, &boxMin, &boxMax);
    pos_list_init(positions, 1);
    collect_unit_positions_in_query_box(positions, &boxMin, &boxMax);
    posIndex = 0;
    if (pos_list_count(positions) > 0) {
        do {
            pos_list_get_ref(positions, posIndex);
            entity = get_entity_at_queried_pos();
            if (entity != 0 && unit_should_draw_direction_overlay() != 0) {
                set_entity_orientation_matrix(entity);
            }
            posIndex++;
        } while (posIndex < pos_list_count(positions));
    }
    stack_array_entity_ref_slot_00(positions);
}

void func_0203d148(s32);
void field_refresh_visible_unit_direction_overlay_bounds(void *fieldObj) {
    u8 positions[64];
    u8 cornerMin[8];
    u8 cornerMax[8];
    s32 entity;
    s32 i;

    /* Direction-overlay pass over the units in a field scene's query box: build
     * the box corners, collect every queried tile position, and for each live unit
     * that passes unit_should_draw_direction_overlay, recompute its overlay AABB
     * through func_0203d148. NOTE (same execution): field_set_visible_unit_orientations
     * in this file is byte-identical apart from the final helper call
     * (set_entity_orientation_matrix here vs func_0203d148 there). */
    vector2u8_init(&cornerMin);
    vector2u8_init(&cornerMax);
    field_scene_query_box_corners(fieldObj, &cornerMin, &cornerMax);
    pos_list_init(&positions, 1);
    collect_unit_positions_in_query_box(&positions, &cornerMin, &cornerMax);
    i = 0;
    if (pos_list_count(&positions) > 0) {
        do {
            pos_list_get_ref(&positions, i);
            entity = get_entity_at_queried_pos();
            if (entity != 0 && unit_should_draw_direction_overlay() != 0) {
                func_0203d148(entity);
            }
            i++;
        } while (i < pos_list_count(&positions));
    }
    stack_array_entity_ref_slot_00(&positions);
}

void func_0203d538(void *fieldObj) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    M2C_UNK message_window_setup(s32, M2C_UNK *, M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32, s32);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_resource_bank;
    extern M2C_UNK data_02144cd4;
    extern M2C_UNK data_02144ce4;
    extern M2C_UNK data_02144d04;
    extern M2C_UNK data_02144cf4;
    extern M2C_UNK field_reload_confirm_callback;
    M2C_UNK debugLabel[3];
    M2C_UNK debugCharset[3];
    M2C_UNK debugScreen[3];
    M2C_UNK fowLabel[3];
    M2C_UNK fowCharset[3];
    M2C_UNK fowScreen[3];
    int debugState;
    s32 fowState;

    /* One-shot graphics-reload prompt: for the selected slot, show a window with the
     * graphics filenames once, then arm the confirm callback (same execution in both
     * branches; only the window, filenames and message id differ). */
    if (M2C_FIELD(fieldObj, u8 *, FIELD_RELOAD_MODE) != 0) {
        debugState = M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_DEBUG);
        switch (debugState) {
        case FIELD_RELOAD_PROMPTED:
        case FIELD_RELOAD_CONFIRMED:
            return;
        case FIELD_RELOAD_NONE:
            text_load_from_string(debugLabel, NULL);
            text_load_from_string(debugCharset, &data_02144cd4);
            text_load_from_string(debugScreen, &data_02144ce4);
            message_window_setup(M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_WINDOW_DEBUG), debugLabel, debugCharset, debugScreen, &g_resource_bank, FIELD_RELOAD_MSG_DEBUG, callback_entry_create(&field_reload_confirm_callback, fieldObj, 0), 0);
            text_free(debugScreen);
            text_free(debugCharset);
            text_free(debugLabel);
            M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_DEBUG) = FIELD_RELOAD_PROMPTED;
            M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_FOW) = FIELD_RELOAD_NONE;
            return;
        }
    } else {
        fowState = M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_FOW);
        switch (fowState) {
        case FIELD_RELOAD_PROMPTED:
        case FIELD_RELOAD_CONFIRMED:
            return;
        case FIELD_RELOAD_NONE:
            text_load_from_string(fowLabel, NULL);
            text_load_from_string(fowCharset, &data_02144cf4);
            text_load_from_string(fowScreen, &data_02144d04);
            message_window_setup(M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_WINDOW_FOW), fowLabel, fowCharset, fowScreen, &g_resource_bank, FIELD_RELOAD_MSG_FOW, callback_entry_create(&field_reload_confirm_callback, fieldObj, 0), 0);
            text_free(fowScreen);
            text_free(fowCharset);
            text_free(fowLabel);
            M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_FOW) = FIELD_RELOAD_PROMPTED;
            M2C_FIELD(fieldObj, s32 *, FIELD_RELOAD_STATE_DEBUG) = FIELD_RELOAD_NONE;
            return;
        }
    }
}
