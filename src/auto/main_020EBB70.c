/* 37 functions from 0x020EBB70 to 0x020ECB54 (main), found by ds-decomp. */
#include "common.h"

struct Pair { u8 x; u8 y; };

extern s32 gp_field_state;
extern void *g_game_state_root;
extern u8 g_field_y_offset_clamp;
extern u8 data_02144c31;
s32 entity_has_direction_sprite(u8);
void *entity_get_facing_vec(void *);
s32 get_entity_direction_index(s32, s32, void *);
s64 s32_divmod(s32, s32);
void *rng_get_context(void);
s32 entity_direction_sprite_index(u8, s32);
void *sim_dir_effect_get(void *);
void palette_ref_init_from_field_state(M2C_UNK, s32);
void palette_ref_drop(void *);
u16 get_status_icon_tile_index(void *);
void get_icon_sheet_width(void *);
void ui_effect_widget_set_sprite_upload_palette(void *, void *);
void sprite_quad_init(void *);
void sprite_quad_set_texture_palette(void *, void *, void *);
void sprite_quad_submit(void *);
void make_screen_board_pos(void *, s32);
void *get_unit_world_pos(void *, s32);
void fx_add_whole(void *, void *, s32);
void world_minus_scroll_q12(void *, void *, s16);
s32 field_map_scroll_y_get(void);
void pair_vec_reserve_capacity();
struct Sp30 {
    s32 f00;
    s32 f04;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    u8 pad10[16];
    s16 f20;
    u8 pad22[2];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    u8 pad38[12];
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
    s8 f54;
    s8 f55;
    s16 f56;
    s8 f58;
    s8 f59;
    u8 pad5a[6];
};

#pragma opt_common_subs off
#pragma peephole off
void draw_unit_status_icon(void *arg0)
{
  struct Sp30
  {
    s32 f00;
    s32 f04;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    u8 pad10[16];
    s16 f20;
    u8 pad22[2];
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    s32 f34;
    u8 pad38[12];
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
    s8 f54;
    s8 f55;
    s16 f56;
    s8 f58;
    s8 f59;
    u8 pad5a[6];
  };
  struct Sp30 sp30;
  u8 sp24[12];
  u8 sp18[12];
  s16 sp10[4];
  s32 sp0c;
  s32 sp08;
  s32 sp04;
  s32 sp00;
  u16 temp_r5;
  void *temp_r6;
  s16 temp_r7;
  void *temp_r8;
  void *temp_r9;
  s16 temp_r4;
  s16 temp_r5_3;
  s32 r6_val;
  u16 temp_r0;
  s16 temp_r1_2;
  s16 temp_r1_3;
  palette_ref_init_from_field_state((M2C_UNK) sp24, gp_field_state);
  if ((*((u8 *) (*((void **) (&sp24[8]))))) != 0)
  {
    func_020282a0(sp24);
    return;
  }
  temp_r8 = *((void **) (((u8 *) arg0) + 368));
  temp_r5 = get_status_icon_tile_index(temp_r8);
  temp_r9 = *((void **) (((u8 *) g_game_state_root) + 136));
  temp_r6 = (void *) temp_r9;
  get_icon_sheet_width(temp_r6);
  temp_r0 = ((u32) temp_r5) >> 3;
  temp_r7 = (s16) (temp_r0 << 3);
  temp_r5 = (s16) ((temp_r5 - (((s32) temp_r0) * 8)) << 3);
  temp_r9 = *((void **) ((*((u8 **) (&sp24[8]))) + 56));
  palette_ref_block_init_from_holder((M2C_UNK) sp18, (s32) sp24);
  ui_effect_widget_set_sprite_upload_palette(temp_r6, sp18);
  func_020282a0(sp18);
  sp30.f00 = 0;
  sp30.f04 = 0;
  sp30.f44 = 0;
  sp30.f46 = 0;
  sp30.f48 = 0;
  sp30.f4a = 0;
  sp30.f4c = 0;
  sp30.f4e = 0;
  sp30.f50 = 0;
  sp30.f52 = 0;
  sp30.f54 = 0;
  sp30.f56 = 0;
  sp30.f58 = 0;
  sp30.f59 = 0;
  sp30.f55 = 31;
  sprite_quad_init(&sp30);
  sprite_quad_set_texture_palette(&sp30, ((u8 *) temp_r6) + 16, temp_r9);
  temp_r1_2 = temp_r5 + 16;
  sp30.f24 = temp_r5 << 12;
  sp30.f2c = temp_r1_2 << 12;
  temp_r1_3 = temp_r7 + 16;
  sp30.f46 = temp_r1_2;
  sp30.f28 = temp_r7 << 12;
  sp30.f44 = temp_r5;
  sp30.f48 = temp_r7;
  sp30.f4a = temp_r1_3;
  sp30.f30 = temp_r1_3 << 12;
  sp30.f4c = 16;
  sp30.f0c = 16;
  sp30.f4e = 16;
  sp30.f0e = 16;
  sp30.f58 = 0;
  sp30.f34 = 0;
  make_screen_board_pos(sp10, gp_field_state);
  fx_add_whole(&sp0c, ((u8 *) get_unit_world_pos(arg0, 0)) + 4, 4);
  world_minus_scroll_q12(&sp08, &sp0c, sp10[2]);
  temp_r4 = (s16)(sp08 >> 12);
  fx_add_whole(&sp04, ((u8 *) get_unit_world_pos(arg0, 0)) + 8, 0);
  world_minus_scroll_q12(&sp00, &sp04, sp10[3]);
  temp_r5_3 = (s16)(sp00 >> 12);
  switch (*((u8 *) ((*((void **) (((u8 *) temp_r8) + 8))) + 106)))
  {
    case 0:

    case 1:

    case 2:

    case 5:

    case 6:

    case 7:
      sp30.f54 = 0;
      sp30.f20 = 0;
      break;

    case 3:
      sp30.f54 = 8;
      sp30.f20 = 8;
      break;

    case 4:
      sp30.f54 = 7;
      sp30.f20 = 7;
      break;

    case 8:
      sp30.f54 = 8;
      sp30.f20 = 8;
      break;

    case 9:
      sp30.f54 = 13;
      sp30.f20 = 13;
      break;

  }

  sp30.f50 = temp_r4;
  sp30.f52 = temp_r5_3;
  sp30.f08 = temp_r4;
  sp30.f0a = temp_r5_3;
  r6_val = data_02144c31;
  if ((temp_r5_3 + field_map_scroll_y_get()) < r6_val)
  {
    r6_val = temp_r5_3 + field_map_scroll_y_get();
  }
  sp30.f56 = (u8) r6_val;
  sprite_quad_submit(&sp30);
  func_020282a0(sp24);
}
/* Initialize a 12-byte palette-reference block from the palette holder embedded at
 * +28 (FIELD_SCENE_PALETTE_PTR_B) of the shared field state: advance the field-state
 * pointer to that holder and tail-call the holder-based initializer, which reads the
 * palette object from holder+8 and bumps its refcount. NOTE (same execution): the
 * offset-then-tail-call shape is shared with palette_ref_init (+76) and
 * palette_ref_init_from_screen (+52); no byte-identical twin. */
void palette_ref_init_from_field_state(M2C_UNK paletteRef, s32 fieldState) {
    M2C_UNK palette_ref_block_init_from_holder(M2C_UNK, s32);
    palette_ref_block_init_from_holder(paletteRef, fieldState + FIELD_SCENE_PALETTE_PTR_B);
}

/* Derives a direction-sprite index (0..16 in the caller) from an entity's fixed-point
 * facing vector: normalizes it, measures its angle against a north reference vector
 * (0,-4096) through a fixed-point acos table, scales the angle into [indexMin,indexMax]
 * and mirrors it for the lower half-plane.  Used by the 16x16 direction-sprite picker
 * func_020ebf34.  NOTE (same execution): the lazy north-reference setup and the
 * normalize/dot/acos chain mirror set_unit_facing (main_0205A6C4.c); only the
 * angle-to-index scaling and the lower-half mirror differ.
 */
s32 get_entity_direction_index(s32 indexMin, s32 indexMax, void *facingVec) {
    void fx_pos_init_from_entity(void *, void *);
    void vec2_normalize(void *);
    void vector2f_init_xy(void *, void *, void *);
    void register_cleanup(void *, void *, void *);
    void fixed_vec2_dot(void *, void *, void *);
    s32 angle_from_cos(s32);
    extern u32 data_0215866c;
    extern u8 data_0214f858[12];
    extern void vector2f_slot_00(void);
    extern u8 data_02158670[];
    s32 facingDot;
    s32 refX;
    s32 refY;
    u8 facing[12];
    s32 span, index, angle;

    fx_pos_init_from_entity(facing, facingVec);
    vec2_normalize(facing);
    if ((data_0215866c & 1) == 0) {
        refX = 0;
        refY = -4096;
        vector2f_init_xy(data_0214f858, &refX, &refY);
        register_cleanup(data_0214f858, (void *)vector2f_slot_00, data_02158670);
        data_0215866c |= 1;
    }
    fixed_vec2_dot(&facingDot, facing, data_0214f858);
    angle = angle_from_cos(facingDot);
    span = indexMax - indexMin;
    index = (s32)s32_divmod(65536, span);
    index = (s32)s32_divmod(angle + (index / 2), index);
    index = (s32)(s32_divmod(index, span) >> 32);
    if (*(s32 *)&facing[4] < 0) {
        index = indexMax - index;
    }
    return index;
}

#pragma opt_common_subs off
#pragma peephole off
void func_020ebf34(void *arg0)
{
    /* Draws a 16x16 direction sprite for an entity: picks a sprite index from a
     * lookup table keyed by the entity's direction byte, rotates it, projects the
     * entity's position to screen space and submits a SpriteQuad. Shares the
     * sprite build-and-submit tail with draw_unit_status_icon (same execution there). */
    s32 palette_ref_block_init_from_holder(s32, s32);
    SpriteQuad sprite;
    u8 matrix[12];
    u8 matrixCopy[12];
    s16 transform[4];
    s32 rawX;
    s32 scaledX;
    s32 rawY;
    s32 scaledY;
    s32 flip = 0;
    s32 upper = 0;
    s32 spriteIndex;
    void *scene;
    void *resource;
    s32 angle;
    s32 tileOffset;
    s32 value;
    void *ptr;
    s16 screenX;
    s16 screenY;
    u32 colorValue;
    u8 depth;
    if (entity_has_direction_sprite(*((u8 *) ((*((void **) ((*((void **) (((u8 *) arg0) + 352))) + 8))) + 93))) != 0)
    {
        value = get_entity_direction_index(0, 16, entity_get_facing_vec(arg0));
        if ((value > 4) && (value <= 8))
        {
            value = 8 - value;
            upper = 1;
        }
        else if ((value > 8) && (value <= 12))
        {
            flip = 1;
            upper = flip;
            value = value - 8;
        }
        else if ((value > 12) && (value <= 16))
        {
            value = 16 - value;
            flip = 1;
        }
    }
    else
    {
        ptr = rng_get_context();
        value = (*((s32 *) (((u8 *) ptr) + 2228))) + (*((s32 *) (((u8 *) arg0) + 384)));
    }
    spriteIndex = entity_direction_sprite_index(*((u8 *) ((*((void **) ((*((void **) (((u8 *) arg0) + 352))) + 8))) + 93)), value);
    scene = *((void **) (((u8 *) g_game_state_root) + 140));
    palette_ref_init_from_field_state((s32) matrix, gp_field_state);
    if (*((u8 *) (*((void **) (&matrix[8])))))
    {
        palette_ref_drop(matrix);
        return;
    }
    resource = *((void **) ((*((u8 **) (&matrix[8]))) + 56));
    palette_ref_block_init_from_holder((s32) matrixCopy, (s32) matrix);
    ui_effect_widget_set_sprite_upload_palette(scene, matrixCopy);
    palette_ref_drop(matrixCopy);
    get_icon_sheet_width(scene);
    angle = (s16) ((spriteIndex % 32) << 3);
    value = (upper != 0) ? (16) : (0);
    spriteIndex = (s16) (value + ((((u32) spriteIndex) >> 5) * 8));
    tileOffset = (s16) ((upper != 0) ? (-16) : (16));
    sprite.texBase = 0;
    sprite.palette = 0;
    sprite.quadX0 = 0;
    sprite.quadX1 = 0;
    sprite.quadY0 = 0;
    sprite.quadY1 = 0;
    sprite.quadW = 0;
    sprite.quadH = 0;
    sprite.posX = 0;
    sprite.posY = 0;
    sprite.attr = 0;
    sprite.fixed31 = 31;
    sprite.depth = 0;
    sprite.flipFlag = 0;
    sprite._59 = 0;
    sprite_quad_init(&sprite);
    sprite_quad_set_texture_palette(&sprite, ((u8 *) scene) + 16, resource);
    sprite.quadX0 = angle;
    sprite.quadY0 = (s16) (spriteIndex - upper);
    sprite.quadX1 = (s16) (angle + 16);
    sprite.quadY1 = (s16) ((spriteIndex + tileOffset) - upper);
    sprite.u0 = angle << 12;
    sprite.u1 = ((s16) (angle + 16)) << 12;
    sprite.v0 = ((s16) ((s32)spriteIndex - upper)) << 12;
    sprite.v1 = ((s16) ((spriteIndex + tileOffset) - upper)) << 12;
    sprite.quadW = 16;
    sprite.width = 16;
    sprite.quadH = (tileOffset < 0) ? (-tileOffset) : (tileOffset);
    sprite.height = (tileOffset < 0) ? (-tileOffset) : (tileOffset);
    sprite.flipFlag = flip;
    sprite.flip = flip;
    make_screen_board_pos(transform, gp_field_state);
    fx_add_whole(&rawX, ((u8 *) get_unit_world_pos(arg0, 0)) + 4, 4);
    world_minus_scroll_q12(&scaledX, &rawX, transform[2]);
    screenX = (s16) (scaledX >> 12);
    fx_add_whole(&rawY, ((u8 *) get_unit_world_pos(arg0, 0)) + 8, 0);
    world_minus_scroll_q12(&scaledY, &rawY, transform[3]);
    screenY = (s16) (scaledY >> 12);
    if (sim_dir_effect_get(((u8 *) arg0) + 228) == 0)
    {
        colorValue = 0;
    }
    else
    {
        ptr = sim_dir_effect_get(((u8 *) arg0) + 228);
        colorValue = (*((u8 *) (((u8 *) ptr) + 20))) << 1;
    }
    sprite.posX = screenX;
    sprite.posY = screenY;
    sprite.screenX = screenX;
    sprite.screenY = screenY;
    sprite.attr = (u8)colorValue;
    sprite.color = (u8)colorValue;
    depth = (screenY + tileOffset + g_field_y_offset_clamp) & 255;
    if ((*((u8 *) (((u8 *) arg0) + 388))) != 0)
    {
        depth = data_02144c31;
    }
    if (depth >= data_02144c31)
    {
        depth = data_02144c31;
    }
    sprite.depth = depth;
    sprite_quad_submit(&sprite);
    palette_ref_drop(matrix);
}
#pragma peephole reset
#pragma opt_common_subs reset
/* Initializes an empty command-ref array: install g_array_command_ref_vtable, zero the
 * item pointer/count/capacity, set the stride and write the growth/auto-shrink flags.
 * NOTE (same execution): array_u8_init, array_u32_init, array_vector2u8_init and
 * func_020ed2d0 run this same init skeleton; only the vtable pointer differs. */
void array_command_ref_init(void *array, s8 autoShrink) {
    extern M2C_UNK g_array_command_ref_vtable;
    M2C_FIELD(array, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_array_command_ref_vtable;
    M2C_FIELD(array, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(array, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(array, s32 *, GROW_ARRAY_STRIDE_UNITS) = ARRAY_COMMAND_REF_ENTRY_STRIDE;
    M2C_FIELD(array, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(array, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

M2C_UNK **array_command_ref_slot_00(M2C_UNK **array) {
    M2C_UNK array_u16_free_items();
    extern M2C_UNK g_array_command_ref_vtable;
    /* Non-deleting destructor for a command-reference array (vtable slot 0):
     * reinstall g_array_command_ref_vtable at +0 and release its owned item
     * buffer through array_u16_free_items (called with no explicit argument
     * because r0 still holds the array), leaving the array object itself alive.
     * NOTE (same execution): array_command_ref_slot_01 runs the same
     * restore/clear sequence with a trailing effect_free; the non-deleting
     * destructor family (array_team_ref_slot_00, s_list_dtor, ...) shares
     * the install-vtable -> clear-contents skeleton with other vtables/helpers. */
    *array = &g_array_command_ref_vtable;
    array_u16_free_items();
    return array;
}

/* Deleting destructor for a command-reference array (vtable slot 1): reinstall
 * the command-ref vtable, release its owned item buffer through the u16 array
 * clear helper (the no-argument call leaves the array pointer in r0), then free
 * the array object itself. NOTE (same execution): array_command_ref_slot_00 runs
 * the same restore/clear sequence without the closing effect_free, and the
 * deleting-destructor family (array_u8_slot_01, array_team_ref_slot_01,
 * s_list_slot_01, ...) shares the restore/clear/free skeleton with a different
 * vtable and clear helper; none is byte-identical to this function. */
M2C_UNK **array_command_ref_slot_01(M2C_UNK **array) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK array_u16_free_items();
    extern M2C_UNK g_array_command_ref_vtable;
    *array = &g_array_command_ref_vtable;
    array_u16_free_items();
    effect_free(array);
    return array;
}

/* Clear a u16 growable array: when the free-on-clear flag at +20 is set,
 * release the owned item buffer through effect_free, then zero the items,
 * capacity and count fields. NOTE (same execution): array_u8_free_items,
 * func_020edc10 and func_020ee584 run the identical clear skeleton (the twins
 * take a void* and use literal field offsets; this u16 variant uses s32*
 * indexing). */
M2C_UNK array_u16_free_items(s32 *array) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(array, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(array, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(array, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(array, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

void pair_vec_reserve();
void array_u16_shrink_capacity(void *);
void array_u16_move_range(void *, s32, s32, s32);
s32 array_u16_index_of(void *self, u16 *value) {
    u32 index = 0;
    while (index < *(volatile u32 *)((u8 *)self + GROW_ARRAY_COUNT)) {
        u16 element = M2C_FIELD(self, u16 **, GROW_ARRAY_ITEMS)[index];
        if (element == *value) return index;
        index++;
    }
    return -1;
}

/* Append one u16 to a growable u16 array: bump the count, grow the backing store
 * through the shared 2-byte reserve helper, then write the value at the new last
 * slot.  NOTE (same execution): byte_vector_push_back and pair_vec_push run the
 * same count/reserve/store outline with a different element width and reserve
 * helper. */
void array_u16_push_back(void *array, u16 value, ...) {
    M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) += 1;
    pair_vec_reserve(array);
    M2C_FIELD(array, u16 **, GROW_ARRAY_ITEMS)[M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) - 1] = *(u16 *)&value;
}

void array_u16_erase_at(u16 *removed, void *array, s32 index) {
    void array_u16_trim_capacity(void *);
    void array_u16_move_range(void *, s32, s32, s32);
    volatile u16 value;
    s32 lastIndex;

    /* Remove element `index` from a u16 growable array: save its value for the
     * caller, shift the tail down, decrement the count and trim the backing
     * store when the array owns it. NOTE (same execution): array_u8_erase_at
     * and array_s32_erase_at are the same erase loop, differing only in element
     * size and in which move/trim helpers they call. */
    value = M2C_FIELD(array, u16 **, GROW_ARRAY_ITEMS)[index];
    lastIndex = M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index != lastIndex) {
        array_u16_move_range(array, index + 1, lastIndex, -1);
    }
    M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT) -= 1;
    if (M2C_FIELD(array, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        array_u16_trim_capacity(array);
    }
    *removed = value;
}

/* Return the byte size of one growth block of a 2-byte-entry pair vector: the
 * stride stored at GROW_ARRAY_STRIDE_UNITS times ARRAY_U16_ENTRY_SIZE.
 * SAME EXECUTION: array_rect2u8_element_bytes, array_element_size,
 * int_vector_growth_bytes and array_vector2u8_element_bytes read the same
 * stride field and multiply by their own entry size. */
s32 pair_vec_entry_bytes(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) * ARRAY_U16_ENTRY_SIZE;
}

void pair_vec_reserve(void *vector, u32 count) {
    s64 s32_divmod(s32, s32);
    extern char g_pair_vec_realloc_tag[];
    s32 overflow;
    s32 growth;
    s32 entryBytes;
    s32 newCapacity;
    s32 blocks;

    /* Grow a 2-byte pair vector's backing array to hold count entries: bail out
     * while the request fits in half the byte capacity or growth is disabled,
     * otherwise round the required blocks up, convert to bytes with the entry
     * size (strideUnits * 2) and realloc only when that exceeds capacity.
     * Same execution as pair_vector_reserve and pair_vector_b_reserve
     * (main_020ECB54.c): identical instruction streams, only the element-size
     * helper and the allocation tag differ. */
    if (count <= ((u32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) >> 1)) {
        return;
    }
    if (M2C_FIELD(vector, u8 *, GROW_ARRAY_CAN_GROW) == 0) {
        return;
    }
    growth = M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS);
    overflow = ((s32)(s32_divmod(count, growth) >> 32)) != 0;
    entryBytes = pair_vec_entry_bytes(vector);
    blocks = (s32)s32_divmod(count, growth);
    blocks = overflow + blocks;
    newCapacity = blocks * entryBytes;
    if (newCapacity <= (s32)M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY)) {
        return;
    }
    M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(vector, s32 *, GROW_ARRAY_ITEMS), newCapacity, g_pair_vec_realloc_tag, 213);
    M2C_FIELD(vector, u32 *, GROW_ARRAY_CAPACITY) = (u32)newCapacity;
}

void array_u16_shrink_capacity(void *array) {
    s32 effect_realloc(s32, s32, void *, s32);
    extern char g_pair_vec_realloc_tag[];
    /* Shrink a u16 growable array's backing store to fit its live count: leave
     * non-growable arrays and zero-growth arrays untouched, and only reallocate
     * when the spare capacity exceeds one growth block; an empty array has its
     * owned buffer freed instead. NOTE (same execution): pair_vec_shrink_capacity,
     * pair_vector_shrink_storage, func_020ee7a8 (array_vector2u8), func_020eddb0
     * (IntVector_Shrink) and func_020ed58c run the same canGrow/growth/count/
     * capacity test and realloc tail; this one uses ARRAY_U16_ENTRY_SIZE (2) with
     * g_pair_vec_realloc_tag and ARRAY_U16_REALLOC_LINE. */
    s32 count;
    s32 growth;

    if (M2C_FIELD(array, u8 *, GROW_ARRAY_CAN_GROW) == 0) return;
    growth = M2C_FIELD(array, s32 *, GROW_ARRAY_STRIDE_UNITS);
    if (growth == 0) return;
    count = M2C_FIELD(array, s32 *, GROW_ARRAY_COUNT);
    if (count > 0) {
        if (M2C_FIELD(array, u32 *, GROW_ARRAY_CAPACITY) <= (u32)((count + growth) * ARRAY_U16_ENTRY_SIZE)) return;
        M2C_FIELD(array, s32 *, GROW_ARRAY_CAPACITY) = count * ARRAY_U16_ENTRY_SIZE;
        M2C_FIELD(array, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(array, s32 *, GROW_ARRAY_ITEMS), count * ARRAY_U16_ENTRY_SIZE, g_pair_vec_realloc_tag, ARRAY_U16_REALLOC_LINE);
    } else {
        array_u16_free_items(array);
    }
}

/* Shifts the inclusive index range [from, to] of a u16 growable array by delta slots:
 * a nonnegative delta copies backwards (toward higher indices), a negative delta copies
 * forwards, so overlapping ranges move without corruption.  Arrays with at most one
 * element are left untouched.
 * NOTE (same execution): this is the same range-move loop as func_020ede14 /
 * func_020ef0b0 (s32 items), func_020ee3d0 / func_020eda44 (u8 items) and
 * array_vector2u8_move_range / pair_vector_b_move_range; only the element size and the
 * array's item-field width differ. */
void array_u16_move_range(void *self, s32 from, s32 to, s32 delta) {
    u16 *src;
    u16 *dst;
    s32 n;
    s32 base;
    if (M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) <= 1) return;
    base = M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS);
    if (delta >= 0) {
        src = (u16 *)(base + to * 2);
        dst = (u16 *)(base + (to + delta) * 2);
        for (n = to - from; n >= 0; n--) {
            *dst-- = *src--;
        }
    } else {
        src = (u16 *)(base + from * 2);
        dst = (u16 *)(base + (from + delta) * 2);
        for (n = to - from; n >= 0; n--) {
            *dst++ = *src++;
        }
    }
}

/* Initialises an empty 2-byte pair vector: installs the entity-ref vtable, clears
 * items/count/capacity, sets the growth step to 16 pairs and records the flags.
 * NOTE (same execution): byte-for-byte identical to array_vector2u8_init,
 * array_u8_init, array_u32_init and func_020ed2d0; only the vtable differs. */
void pair_vec_init(void *self, s8 autoShrink) {
    extern M2C_UNK g_pair_vec_vtable;
    M2C_FIELD(self, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_pair_vec_vtable;
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS) = 16;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(self, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Initialise an empty 2-byte entity-ref (pair_vec) list: install the entity-ref
 * vtable, clear items/count/capacity, then store the caller's growth step and
 * can-grow/can-free flags. NOTE (same execution): byte-for-byte identical to
 * pair_vec_init, team_ref_vector_init, func_020edae0 (int vector) and array_u8_init_growth
 * (byte vector); only the installed vtable and growth value differ. */
void entity_ref_list_init(void *list, s32 growth, s8 autoShrink) {
    extern M2C_UNK g_pair_vec_vtable;
    M2C_FIELD(list, M2C_UNK **, GROW_ARRAY_VTABLE) = &g_pair_vec_vtable;
    M2C_FIELD(list, s32 *, GROW_ARRAY_ITEMS) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_COUNT) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_CAPACITY) = 0;
    M2C_FIELD(list, s32 *, GROW_ARRAY_STRIDE_UNITS) = growth;
    M2C_FIELD(list, s8 *, GROW_ARRAY_CAN_GROW) = 1;
    M2C_FIELD(list, s8 *, GROW_ARRAY_CAN_FREE) = autoShrink;
}

/* Clear a byte-pair (entity-ref) vector's refs, then store `growth` as its
 * per-block growth unit at GROW_ARRAY_STRIDE_UNITS (+16). NOTE (same execution):
 * byte-for-byte identical to array_vector2u8_clear_and_set_growth and the
 * array_u8/int-vector growth setters, which clear their own vector first. */
void pair_vec_clear_refs_and_set_growth(void *list, s32 growth) {
    void entity_ref_list_clear();
    entity_ref_list_clear();
    M2C_FIELD(list, s32 *, GROW_ARRAY_STRIDE_UNITS) = growth;
}

/* Initialise a pair_vec with `count` copies of the 2-byte pair at `fillPair`
 * (a Vec2b entity ref), using `growth` as the per-block growth and taking
 * ownership of the freshly allocated element buffer. */
void pair_vec_init_filled(void *self, s32 count, u8 *fillPair, s32 growth) {
    M2C_UNK effect_alloc(s32, void *, s32);
    void entity_ref_list_clear(void *);
    extern M2C_UNK g_pair_vec_alloc_tag;
    s32 i;
    s32 byteOffset;
    s32 buffer;

    entity_ref_list_clear(self);
    M2C_FIELD(self, s32 *, 12) = count * 2;
    if (count == 0) {
        buffer = 0;
    } else {
        buffer = effect_alloc(M2C_FIELD(self, s32 *, 12), &g_pair_vec_alloc_tag, 53);
    }
    M2C_FIELD(self, s32 *, 4) = buffer;
    M2C_FIELD(self, volatile s32 *, 8) = count;
    M2C_FIELD(self, s32 *, 16) = growth;
    M2C_FIELD(self, u8 *, 20) = 1;
    i = 0;
    if (count <= 0) {
        return;
    }
    byteOffset = 0;
    do {
        buffer = M2C_FIELD(self, s32 *, 4);
        i += 1;
        *(u8 *)(buffer + byteOffset) = fillPair[0];
        *(u8 *)(buffer + byteOffset + 1) = fillPair[1];
        byteOffset += 2;
    } while (i < count);
}

/* Copy-constructs the pair_vec (entity-ref list) at `self` from `source`:
 * installs the default vtable, resets the buffer/count/capacity, inherits the
 * growth step, claims ownership of the element buffer, then copies the refs.
 * NOTE (same execution): array_u8_copy_ctor, array_vector2u8_copy_ctor and
 * int_vector_copy_ctor run this identical copy-ctor skeleton with other vtables. */
void *entity_ref_list_copy_ctor(void *self, void *source) {
    M2C_UNK pair_vec_copy_assign(void *, void *);
    extern M2C_UNK data_0214f8ac;
    ((PairVec *)self)->vtable = &data_0214f8ac;
    ((PairVec *)self)->items = 0;
    ((PairVec *)self)->count = 0;
    ((PairVec *)self)->capacity = 0;
    ((PairVec *)self)->growth = ((PairVec *)source)->growth;
    ((PairVec *)self)->ownsBuffer = 1;
    pair_vec_copy(self, source);
    return self;
}

/* Lean pair-vector copy: overwrite the destination's live count with the
 * source's, reserve capacity, copy count*2 bytes of Vec2b element data, then
 * shrink the destination buffer to fit.  Unlike pair_vec_copy_assign it skips
 * the count reset and returns nothing.
 * NOTE (same execution): func_020eecd8 (s32 array) and pair_vec_copy_assign /
 * array_s32_copy_assign / int_vector_copy_assign run the same
 * count/reserve/memcpy/shrink skeleton with a different element size. */
void pair_vec_copy_contents(void *self, void *source) {
    void pair_vec_shrink_capacity(void *);
    M2C_UNK msl_memcpy(s32, s32, s32);
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = (s32) M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    pair_vec_reserve_capacity();
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * PAIR_VECTOR_ENTRY_SIZE);
    pair_vec_shrink_capacity(self);
}

M2C_UNK **array_entity_ref_slot_00(M2C_UNK **list) {
    M2C_UNK pair_vec_free_storage();
    extern M2C_UNK g_pair_vec_vtable;

    /* Non-deleting destructor (vtable slot 00) of the 2-byte entity-ref (pair_vec)
     * list: reinstall the pair-vec vtable at +0 and release any owned item buffer
     * (pair_vec_free_storage is called with r0 still holding the list).
     * NOTE (same execution): array_entity_ref_slot_01 runs the same restore /
     * free-storage prefix but then also effect_free's the list; s_list_dtor,
     * byte_vector_dtor and bit_array2_d_slot_00 share this install-vtable /
     * release-storage skeleton with other element kinds and vtables. */
    *list = &g_pair_vec_vtable;
    pair_vec_free_storage();
    return list;
}

M2C_UNK **array_entity_ref_slot_01(M2C_UNK **self) {
    M2C_UNK effect_free(M2C_UNK **);
    M2C_UNK pair_vec_free_items();
    extern M2C_UNK g_pair_vec_vtable;

    /* Deleting destructor (vtable slot 01) of the 2-byte entity-ref (pair_vec) list:
     * restore the pair-vec vtable, free its owned item buffer, then free the list effect.
     * NOTE (same execution): array_entity_ref_slot_00 runs the same restore/free-storage
     * prefix without effect_free; array_command_ref_slot_01, bit_array2_d_slot_01 and
     * array_vector2u8_slot_01 share the restore-vtable / release-storage / effect-free
     * skeleton with other element kinds and vtables. */
    *self = &g_pair_vec_vtable;
    pair_vec_free_items();
    effect_free(self);
    return self;
}

/* Copy-assign a 2-byte pair vector (entity ref list): reset the destination
 * count, copy the source count, reserve capacity, copy the pair entries and
 * trim the backing store.  NOTE (same execution): array_rect2u8_assign,
 * func_020ed764 (ByteVectorAssign), int_vector_copy_assign, func_020ee50c and
 * array_s32_copy_assign run this same assign sequence with different entry sizes and
 * per-family reset/reserve/shrink helpers. */
M2C_UNK pair_vec_copy_assign(void *self, void *source) {
    void entity_ref_list_reset_count(void *);
    void pair_vec_shrink_capacity(void *);
    M2C_UNK msl_memcpy(s32, s32, s32);
    u32 length;
    entity_ref_list_reset_count(self);
    length = M2C_FIELD(source, u32 *, GROW_ARRAY_COUNT);
    M2C_FIELD(self, u32 *, GROW_ARRAY_COUNT) = length;
    ((void (*)(void *, u32))pair_vec_reserve_capacity)(self, length);
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * PAIR_VECTOR_ENTRY_SIZE);
    pair_vec_shrink_capacity(self);
    return (M2C_UNK)self;
}

void entity_ref_list_clear(void *list) {
    void entity_ref_list_reset_count(void *);
    M2C_UNK pair_vec_free_storage(void *);
    /* Clear a pair/entity-ref vector: zero its live count, then free the owned
     * item buffer when the array is growable and has a non-zero stride.
     * NOTE (same execution): gfx_list_clear, func_020edbd8, func_020ee07c and
     * array_vector2u8_clear run the same instructions with different callees. */
    entity_ref_list_reset_count(list);
    if ((M2C_FIELD(list, u8 *, GROW_ARRAY_CAN_GROW) != 0) &&
        (M2C_FIELD(list, s32 *, GROW_ARRAY_STRIDE_UNITS) != 0)) {
        pair_vec_free_storage(list);
    }
}

/* Reset a pair_vec / entity-ref list's live element count to zero, leaving its
 * item buffer and capacity untouched (the vtable's clear-count operation).
 * NOTE (same execution): magic_ref_list_reset_count, array_reset_count,
 * array_u8_reset_count, byte_vector_reset_count, array_rect2u8_reset_count,
 * int_vector_reset_count and array_vector2u8_reset_count zero this same
 * GrowableArray.count field; only the family name differs. */
void entity_ref_list_reset_count(void *list) {
    ((GrowableArray *)list)->count = 0;
}

/* Free a pair_vec / entity-ref list's owned item buffer. If GROW_ARRAY_CAN_GROW
 * (ownsBuffer) is set, release GROW_ARRAY_ITEMS via effect_free; then clear the
 * items pointer, byte capacity and live count to zero and return zero.
 * NOTE (same execution): this free-and-reset body is identical to
 * pair_vector_free_items, pair_vector_b_free_items, array_rect2u8_free_storage,
 * byte_vector_free_items, array_u8_free_items, func_020edc10 and func_020ee584. */
M2C_UNK pair_vec_free_storage(void *self) {
    M2C_UNK effect_free(M2C_UNK **);
    s32 zero = 0;
    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        effect_free((M2C_UNK **)M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS));
    }
    M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = zero;
    M2C_FIELD(self, s32 *, GROW_ARRAY_CAPACITY) = zero;
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = zero;
    return zero;
}

/* Returns 1 when the pair_vec of query-position refs at `vector` holds an entry
 * that resolves to the same entity as `ref`, 0 otherwise. The count is reloaded
 * each pass because the comparator may move entities between query positions.
 * NOTE (same execution): query_pos_vec_contains and magic_ref_list_contains run this same scan with
 * a different comparator, and pair_vec_index_of below shares the loop but
 * returns the matching index instead of a boolean. */
s32 pos_list_contains(void *vector, M2C_UNK ref) {
    s32 same_unit_ref(s32, M2C_UNK);
    u32 index;
    u32 count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    for (index = 0; index < count; index++) {
        if (same_unit_ref(M2C_FIELD(vector, s32 *, PAIR_VEC_LIST) + index * PAIR_VECTOR_ENTRY_SIZE, ref) != 0) {
            return 1;
        }
        count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    }
    return 0;
}

/* Returns the index of the first entry in the pair_vec of query-position refs at
 * `vector` that resolves to the same entity as `ref`, or -1 when none matches. The
 * count is reloaded each pass because the comparator may move entities between query
 * positions. NOTE (same execution): pos_list_contains runs this same scan with
 * same_unit_ref but returns a boolean; pair_vector_b_index_of and magic_ref_list_index_of run the same
 * index-returning scan with other comparators. */
u32 pair_vec_index_of(void *vector, M2C_UNK ref) {
    s32 same_unit_ref(s32, M2C_UNK);
    u32 index;
    u32 count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    for (index = 0; index < count; index++) {
        if (same_unit_ref(M2C_FIELD(vector, s32 *, PAIR_VEC_LIST) + index * PAIR_VECTOR_ENTRY_SIZE, ref) != 0) {
            return index;
        }
        count = M2C_FIELD(vector, u32 *, PAIR_VEC_COUNT);
    }
    return -1U;
}

/* Return 1 when a pair_vec of query positions holds no entries, else 0.
 * NOTE (same execution): c_list_is_empty, pair_vec_is_empty, func_020efa04,
 * int_vector_is_empty, array_u8_is_empty and array_vector2u8_is_empty run
 * this same count-at-+8 emptiness test. */
s32 pos_list_is_empty(void *positions) {
    if (M2C_FIELD(positions, s32 *, PAIR_VEC_COUNT) == 0) {
        return 1;
    }
    return 0;
}

#pragma scheduling off
void pair_vec_push(void *vec, struct Pair pair, ...) {
    /* Append a 2-byte pair to the tail of a pair_vec: grow first, then store at
     * the new last slot.  NOTE (same execution): func_020ed42c (the pair_vector_b
     * push) has a byte-identical body, differing only in the reserve helper. */
    M2C_FIELD(vec, s32 *, GROW_ARRAY_COUNT) += 1;
    ((void (*)(void *, u32))pair_vec_reserve_capacity)(vec, M2C_FIELD(vec, u32 *, GROW_ARRAY_COUNT));
    ((struct Pair *)M2C_FIELD(vec, u16 **, GROW_ARRAY_ITEMS))[M2C_FIELD(vec, u32 *, GROW_ARRAY_COUNT) - 1] = pair;
}
#pragma scheduling reset
void pair_vec_append(void *self, void *source) {
    /* Append every 2-byte pair of `source` onto `self`: grow the live count first,
     * reserve room through pair_vec_reserve_capacity (the new count is still in
     * r1 from the add), then memcpy the source pairs just past the old end.
     * NOTE (same execution): array_u8_append (main_020EDB50.c) runs the same
     * bail-if-empty / count-bump / reserve-then-copy sequence for 1-byte items. */
    s32 oldCount;

    if (M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) <= 0) {
        return;
    }
    oldCount = M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT);
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) = oldCount + M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT);
    pair_vec_reserve_capacity(self);
    msl_memcpy(M2C_FIELD(source, s32 *, GROW_ARRAY_ITEMS), (u8 *)M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) + (oldCount * PAIR_VECTOR_ENTRY_SIZE), M2C_FIELD(source, s32 *, GROW_ARRAY_COUNT) * PAIR_VECTOR_ENTRY_SIZE);
}

void pair_vec_take(u8 *outPair, void *self, s32 index) {
    void pair_vec_move_range(void *, s32, s32, s32);
    void pair_vec_shrink_capacity(void *);
    struct Pair taken;
    s32 last;

    /* Remove the pair at `index` from a growable vector of 2-byte pairs: copy it out,
     * shift the tail down one slot to close the gap, drop the live count, and run the
     * shrink pass when the vector allows its buffer to be freed.  The removed pair is
     * written to outPair.  NOTE (same execution): pair_vec_take_unordered removes an arbitrary
     * pair by swapping with the last one and taking that last slot, so its body differs. */
    taken = ((struct Pair *)M2C_FIELD(self, void **, GROW_ARRAY_ITEMS))[index];
    last = M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) - 1;
    if (index != last) {
        pair_vec_move_range(self, index + 1, last, -1);
    }
    M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) -= 1;
    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_FREE) != 0) {
        pair_vec_shrink_capacity(self);
    }
    *(struct Pair *)outPair = taken;
}

void pair_vec_take_unordered(void *outPair, void *self, s32 index) {
    void pair_vec_take(u8 *, void *, s32);
    struct Pair saved;
    struct Pair dummy;
    struct Pair *items = (struct Pair *)M2C_FIELD(self, void **, GROW_ARRAY_ITEMS);
    s32 count = M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT);
    struct Pair *element = &items[index];

    /* Remove the pair at index without preserving order: swap in the last pair,
       then take the redundant last slot; write the removed pair to outPair. */
    saved = *element;
    count--;
    if (index < count) {
        struct Pair *last = &items[count];
        element->x = last->x;
        element->y = last->y;
    }
    pair_vec_take((u8 *)&dummy, self, M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT) - 1);
    *(struct Pair *)outPair = saved;
}

/* Return the byte size of one growth block of a 2-byte-pair vector: the stride
 * stored at GROW_ARRAY_STRIDE_UNITS times the pair entry size.
 * NOTE (same execution): pair_vec_entry_bytes (main_020EBB70.c),
 * array_rect2u8_element_bytes, array_element_size, int_vector_growth_bytes and
 * array_vector2u8_element_bytes read the same stride field and multiply it by
 * their own entry size. */
s32 pair_vec_element_size(void *vector) {
    return M2C_FIELD(vector, s32 *, GROW_ARRAY_STRIDE_UNITS) * PAIR_VECTOR_ENTRY_SIZE;
}

/* Grow a pair_vec's backing buffer so it can hold `count` 2-byte pairs, rounding
 * the byte capacity up to a whole number of `growth`-element blocks.  Does
 * nothing when the vector cannot grow or already has enough room.
 * NOTE (same execution): pair_vec_reserve (main_020EBB70.c) runs the identical
 * grow/realloc sequence; it differs only in the allocation tag and line passed
 * to effect_realloc. */
void pair_vec_reserve_capacity(void *self, u32 count) {
    s32 effect_realloc(s32, s32, void *, s32);
    s64 s32_divmod(s32, s32);
    s32 pair_vec_element_size(void *);
    extern M2C_UNK g_pair_vec_alloc_tag;
    s32 roundUp;
    s32 growth;
    s32 blockBytes;
    s32 newCapacityBytes;
    s32 blocks;

    if (count <= ((u32) M2C_FIELD(self, u32 *, 12) >> 1)) { return; }
    if (M2C_FIELD(self, u8 *, 20) == 0) { return; }
    growth = M2C_FIELD(self, s32 *, 16);
    roundUp = ((s32) (s32_divmod(count, growth) >> 32)) != 0;
    blockBytes = pair_vec_element_size(self);
    blocks = (s32) s32_divmod(count, growth);
    blocks = roundUp + blocks;
    newCapacityBytes = blocks * blockBytes;
    if (newCapacityBytes <= (s32) M2C_FIELD(self, u32 *, 12)) { return; }
    M2C_FIELD(self, s32 *, 4) = effect_realloc(M2C_FIELD(self, s32 *, 4), newCapacityBytes, &g_pair_vec_alloc_tag, 245);
    M2C_FIELD(self, u32 *, 12) = (u32) newCapacityBytes;
}

/* pair_vec_reserve_capacity */

void pair_vec_shrink_capacity(void *self) {
    s32 pair_vec_free_items(void *);
    s32 effect_realloc(s32, s32, void *, s32);
    s32 count;
    s32 growth;
    u32 bytes;

    /* Shrink a 2-byte pair vector's backing buffer to fit its live count after a
     * removal: do nothing when growth is disabled or the excess is under one
     * growth block, otherwise reallocate to count*2 bytes; an empty vector has
     * its buffer freed.  NOTE (same execution): pair_vector_shrink_storage (pair_vector_shrink),
     * func_020ed58c (pair_vector_b_shrink), func_020eddb0 and func_020ee7a8 run
     * the same shrink sequence with different element sizes and allocation tags. */
    if (M2C_FIELD(self, u8 *, GROW_ARRAY_CAN_GROW) != 0) {
        growth = M2C_FIELD(self, s32 *, GROW_ARRAY_STRIDE_UNITS);
        if (growth != 0) {
            count = M2C_FIELD(self, s32 *, GROW_ARRAY_COUNT);
            if (count > 0) {
                if ((u32) M2C_FIELD(self, u32 *, GROW_ARRAY_CAPACITY) <= (u32) ((count + growth) * PAIR_VECTOR_ENTRY_SIZE)) {
                    return;
                }
                bytes = count * PAIR_VECTOR_ENTRY_SIZE;
                M2C_FIELD(self, u32 *, GROW_ARRAY_CAPACITY) = bytes;
                M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS) = effect_realloc(M2C_FIELD(self, s32 *, GROW_ARRAY_ITEMS), bytes, &g_pair_vec_alloc_tag, PAIR_VEC_REALLOC_LINE);
                return;
            }
            pair_vec_free_items(self);
        }
    }
}

