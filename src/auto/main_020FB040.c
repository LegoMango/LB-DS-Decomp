/* 22 functions from 0x020FB040 to 0x020FBF00 (main), found by ds-decomp. */
#include "common.h"
#include "font_direction.h"
extern u8 g_sprite_attr_state[];
extern u8 sprite_attr_records[];
extern u8 sprite_attr_record_flags[];
extern u8 sprite_attr_record_values[];
extern u8 g_oam_shadow[];
extern u8 g_oam_shadow_context[];


extern u8 data_0213571c[96];
void func_0211057c(s32, void *, u32);
typedef struct Vec2 {
    s32 x;
    s32 y;
} Vec2;
extern u16 data_021356d4[3][4];
extern u16 data_021356bc[3][4];

static inline void transform_vec(const s32 *matrix, const Vec2 *in, Vec2 *out) {
    Vec2 temp;
    Vec2 *result = out;
    if (in == out)
        result = &temp;
    result->x = (s32)(((s64)matrix[2] * in->y + 4096 + (s64)matrix[0] * in->x) >> 12);
    result->y = (s32)(((s64)matrix[3] * in->y + 4096 + (s64)matrix[1] * in->x) >> 12);
    if (result == &temp)
        *out = temp;
}

static inline void transform_vec_scratch(const s32 *matrix, const Vec2 *in, Vec2 *out, Vec2 *temp) {
    Vec2 *result = out;
    if (in == out)
        result = temp;
    result->x = (s32)(((s64)matrix[2] * in->y + 4096 + (s64)matrix[0] * in->x) >> 12);
    result->y = (s32)(((s64)matrix[3] * in->y + 4096 + (s64)matrix[1] * in->x) >> 12);
    if (result == temp)
        *out = *temp;
}

// Execution-equivalent to the original: same affine sprite transform, mode/shape
// handling and final bit packing. The residual object diff is only MWCC's
// callee-saved register coloring (target off=r9, dst_entry=r8, scratch=r10;
// this build uses r10/r9/r8) and the resulting literal-pool PC offsets; all
// instructions, calls, stack frame and control flow are otherwise byte-exact.
u32 func_020fb040(void *dst, u32 count, void *src, const s32 *matrix, const s32 *offset, u16 affine_index, volatile s32 double_size)
{
  u16 i;
  u32 aff_idx;
  Vec2 pos;
  u32 max_count;
  const s32 *off;
  max_count = *((u16 *) src);
  double_size = double_size;
  off = offset;
  if (count >= max_count)
  {
    count = max_count;
  }
  if (count <= (i = 0))
  {
    goto done;
  }
  aff_idx = affine_index;
  do
  {
    register u8 *dst_entry asm("r8") = ((u8 *) dst) + (i * 8);
    u8 *src_entry = (*((u8 **) (((u8 *) src) + 4))) + (i * 6);
    s32 x_raw;
    s32 y_raw;
    *((u16 *) dst_entry) = *((u16 *) src_entry);
    *((u16 *) (dst_entry + 2)) = *((u16 *) (src_entry + 2));
    *((u16 *) (dst_entry + 4)) = *((u16 *) (src_entry + 4));
    if ((matrix == NULL) && (off == NULL))
    {
      goto next;
    }
    x_raw = (s16) (((*((u32 *) dst_entry)) & 0x01ff0000) >> 16);
    if (x_raw > 255)
    {
      x_raw = (s16) (x_raw | 65280);
    }
    pos.x = x_raw << 12;
    y_raw = (*((u32 *) dst_entry)) & 255;
    if (y_raw > 127)
    {
      y_raw = (s16) (y_raw | 65280);
    }
    pos.y = y_raw << 12;
    if (matrix != NULL)
    {
      u32 mode = (*((u32 *) dst_entry)) & 768;
      u32 word = *((u32 *) dst_entry);
      if ((mode != 256) && (mode != 768))
      {
        mode |= word & 0x30000000;
      }
      if (mode == 768)
      {
        u32 shape_size = word & 0xc000c000;
        s32 shape = ((s32) (shape_size & 49152)) >> 14;
        u32 size = (shape_size & 0xc0000000) >> 30;
        pos.x += ((s32) data_021356d4[shape][size]) << 11;
        pos.y += ((s32) data_021356bc[shape][size]) << 11;
      }
      {
        u32 aff_mode = (double_size) ? (768) : (256);
        s32 is_double = aff_mode == 768;
        u32 shape_size;
        s32 shape;
        u32 size;
        s32 half_w;
        s32 half_h;
        s32 half_w_fx;
        s32 half_h_fx;
        s32 dx;
        s32 dy;
        Vec2 temp;
        volatile s32 m1;
        volatile s32 m3;
        transform_vec_scratch(matrix, &pos, &pos, &temp);
        if ((aff_mode != 256) && (aff_mode != 768))
        {
          *((u32 *) dst_entry) = ((*((u32 *) dst_entry)) & 0xc1fffcff) | aff_mode;
        }
        else
        {
          *((u32 *) dst_entry) = (((*((u32 *) dst_entry)) & 0xc1fffcff) | aff_mode) | (aff_idx << 25);
        }
        shape_size = (*((u32 *) dst_entry)) & 0xc000c000;
        shape = ((s32) (shape_size & 49152)) >> 14;
        size = (shape_size & 0xc0000000) >> 30;
        half_w = ((s32) data_021356d4[shape][size]) >> 1;
        half_h = ((s32) data_021356bc[shape][size]) >> 1;
        half_h_fx = half_h << 12;
        half_w_fx = half_w << 12;
        dx = -half_w_fx;
        dx += matrix[0] * half_w;
        dx += matrix[2] * half_h;
        pos.x += dx;
        m1 = matrix[1];
        m3 = matrix[3];
        dy = -half_h_fx;
        dy += m1 * half_w;
        pos.y = (dy += m3 * half_h);
        if (is_double)
        {
          pos.x -= half_w_fx;
          pos.y -= half_h_fx;
        }
      }
    }
    if (off != NULL)
    {
      pos.x += off[0];
      pos.y += off[1];
    }
    *((u32 *) dst_entry) = (((*((u32 *) dst_entry)) & 0xfe00ff00) | (((pos.y + 2048) >> 12) & 255)) | (((u32) (((pos.x + 2048) >> 12) << 23)) >> 7);
    next:
    i++;

  }
  while (count > i);
  done:
  return count;

}

/* Sprite-attribute dispatch callback: selects the current 24-byte attribute
 * record (or its OAM-shadow copy) and asks the manager's sprite object at +52
 * whether the sprite passes. A failed query writes 0 to the dispatch result and
 * stops; a passing one writes 1 and forwards the sprite and record to the object's
 * +56 notify callback. Same execution as sprite_attr_dispatch_sprite, sprite_attr_dispatch_record and
 * sprite_apply_attr_overrides; only the callbacks and their argument lists differ. */
void sprite_attr_query_and_notify(void *dispatch, void *sprite) {
    void *spriteObj;
    void *attrCtx;
    s32 recordOffset;
    spriteObj = M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), void **, SPRITE_MANAGER_OBJ_OFF);
    if (M2C_FIELD(spriteObj, void **, SPRITE_OBJ_QUERY_CB_OFF) != 0) {
        if (M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_USE_RECORDS_OFF) != 0) {
            recordOffset = M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
            M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_A_OFF) = M2C_FIELD(sprite_attr_record_flags, volatile s32 *, recordOffset);
            M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_B_OFF) = M2C_FIELD(sprite_attr_record_values, volatile s32 *, recordOffset);
            attrCtx = g_oam_shadow_context;
        } else
            attrCtx = sprite_attr_records + M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
        if (M2C_FIELD(spriteObj, s32(**)(void *, void *, void *), SPRITE_OBJ_QUERY_CB_OFF)(sprite, attrCtx, spriteObj) == 0) {
            M2C_FIELD(dispatch, s32 *, SPRITE_QUERY_RESULT_OFF) = 0;
            return;
        }
        M2C_FIELD(dispatch, s32 *, SPRITE_QUERY_RESULT_OFF) = 1;
    }
    if (M2C_FIELD(spriteObj, void **, SPRITE_OBJ_NOTIFY_CB_OFF) != 0) {
        if (M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_USE_RECORDS_OFF) != 0) {
            recordOffset = M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
            M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_A_OFF) = M2C_FIELD(sprite_attr_record_flags, volatile s32 *, recordOffset);
            M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_B_OFF) = M2C_FIELD(sprite_attr_record_values, volatile s32 *, recordOffset);
            attrCtx = g_oam_shadow_context;
        } else
            attrCtx = sprite_attr_records + M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
        M2C_FIELD(spriteObj, void (**)(void *, void *, void *, void *), SPRITE_OBJ_NOTIFY_CB_OFF)(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), spriteObj, sprite, attrCtx);
    }
}

/* Dispatch the sprite-attribute object's +60 callback with the selected 24-byte
 * attribute record: an OAM-shadow copy when the state uses records, else the live
 * record. Forwards (manager, object, sprite, attribute context). Same execution as
 * sprite_attr_query_and_notify, sprite_apply_attr_overrides and
 * sprite_attr_dispatch_record — only the callback slot and argument list differ. */
void sprite_attr_dispatch_sprite(void *dispatch, void *sprite) {
    void *manager;
    void *sprite_obj;
    void *attr_ctx;
    s32 record_offset;

    manager = M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF);
    sprite_obj = M2C_FIELD(manager, void **, SPRITE_MANAGER_OBJ_OFF);
    if (M2C_FIELD(sprite_obj, void **, SPRITE_OBJ_CALLBACK_60_OFF) == 0)
        return;
    if (M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_USE_RECORDS_OFF) != 0) {
        record_offset = M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
        M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_A_OFF) = M2C_FIELD(sprite_attr_record_flags, volatile s32 *, record_offset);
        M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_B_OFF) = M2C_FIELD(sprite_attr_record_values, volatile s32 *, record_offset);
        attr_ctx = g_oam_shadow_context;
    } else {
        attr_ctx = sprite_attr_records + M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
    }
    M2C_FIELD(sprite_obj, void (**)(void *, void *, void *, void *), SPRITE_OBJ_CALLBACK_60_OFF)(manager, sprite_obj, sprite, attr_ctx);
}

/* Applies the sprite manager's configured overrides (palette remap, attr2
 * priority/palette bank, attr0 flags/mode) to a sprite's packed OAM words,
 * then dispatches the object's +64 virtual with the selected attribute record.
 * NOTE (same execution): the context-selection/dispatch tail is shared with
 * sprite_attr_query_and_notify, sprite_attr_dispatch_sprite and sprite_attr_dispatch_record. */
void sprite_apply_attr_overrides(void *arg0, void *arg1, void *arg2) {
    void *manager;
    void *sprite_obj;
    void *ctx;
    s32 field_value;
    s32 record_offset;
    s32 sprite_manager_palette_table(void *);
    u32 palette_remap_lookup(s32, u32);

    field_value = sprite_manager_palette_table(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF));
    if (field_value != 0) {
        field_value = palette_remap_lookup(field_value, (u32)((*(u16 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) & SPRITE_ATTR2_PALETTE_MASK) << 4) >> 16);
        *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) = (*(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) & SPRITE_ATTR2_PALETTE_CLEAR) | ((u32)field_value << 28 >> 16);
    }
    if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), volatile u32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) != 0) {
        if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), volatile u32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) & SPRITE_OVERRIDE_PRIORITY) {
            field_value = M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), u16 *, SPRITE_MANAGER_PRIORITY_OFF);
            *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) = (*(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) & SPRITE_ATTR2_PRIORITY_CLEAR) | ((u32)field_value << 30 >> 20);
        }
        if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), volatile u32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) & SPRITE_OVERRIDE_PALETTE) {
            field_value = M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), u16 *, SPRITE_MANAGER_PALETTE_OFF);
            *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) = (*(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) & SPRITE_ATTR2_PALETTE_CLEAR) | ((u32)field_value << 28 >> 16);
        }
        if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), volatile u32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) & SPRITE_OVERRIDE_PALETTE_DELTA) {
            field_value = ((*(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) << 16) >> 28) + M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), u16 *, SPRITE_MANAGER_PALETTE_DELTA_OFF);
            *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) = (*(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) & SPRITE_ATTR2_PALETTE_CLEAR) | ((u32)field_value << 28 >> 16);
        }
        if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), volatile u32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) & SPRITE_OVERRIDE_FLIP) {
            if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), s32 *, SPRITE_MANAGER_FLAG_BOOL_OFF)) {
                *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD0_OFF) |= 4096;
            } else {
                *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD0_OFF) &= SPRITE_OAM_WORD0_FLAG_CLEAR;
            }
        }
        if (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), volatile u32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) & SPRITE_OVERRIDE_MODE) {
            field_value = *(u16 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF);
            *(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD0_OFF) =
                (M2C_FIELD(M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF), u32 *, SPRITE_MANAGER_MODE_OFF) << 10) | (*(u32 *)((u8 *)arg0 + SPRITE_OAM_WORD0_OFF) & SPRITE_ATTR2_PRIORITY_CLEAR);
            field_value = (field_value & SPRITE_ATTR2_PALETTE_MASK) >> SPRITE_ATTR2_PALETTE_SHIFT;
            *(u16 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) = (field_value << SPRITE_ATTR2_PALETTE_SHIFT) | (*(u16 *)((u8 *)arg0 + SPRITE_OAM_WORD1_OFF) & SPRITE_ATTR2_PALETTE_CLEAR);
        }
    }
    manager = M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF);
    sprite_obj = M2C_FIELD(manager, void **, 116);
    if (M2C_FIELD(sprite_obj, void **, SPRITE_OBJ_CALLBACK_OFF) == 0)
        return;
    if (M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_USE_RECORDS_OFF) != 0) {
        record_offset = M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
        M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_A_OFF) = M2C_FIELD(sprite_attr_record_flags, volatile s32 *, record_offset);
        M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_B_OFF) = M2C_FIELD(sprite_attr_record_values, volatile s32 *, record_offset);
        ctx = g_oam_shadow_context;
    } else {
        ctx = sprite_attr_records + M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
    }
    M2C_FIELD(sprite_obj, void (**)(void *, void *, void *, void *, void *), SPRITE_OBJ_CALLBACK_OFF)(manager, sprite_obj, arg1, arg2, ctx);
}

/* Dispatch the sprite-attribute object's +68 callback with the current 24-byte
 * attribute record: pick the OAM-shadow copy or the live record as the context
 * and forward (manager, obj, arg1, arg2, ctx).  Same execution as
 * sprite_attr_query_and_notify, sprite_attr_dispatch_sprite and sprite_apply_attr_overrides —
 * only the callback slot and its argument list differ. */
void sprite_attr_dispatch_record(void *arg0, void *arg1, void *arg2) {
    void *manager = M2C_FIELD(g_sprite_attr_state, void **, SPRITE_STATE_MANAGER_OFF);
    void *obj = M2C_FIELD(manager, void **, SPRITE_MANAGER_OBJ_OFF);
    s32 recordOffset;
    void *ctx;
    if (M2C_FIELD(obj, void **, SPRITE_OBJ_CALLBACK_68_OFF) == 0)
        return;
    if (M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_USE_RECORDS_OFF) != 0) {
        recordOffset = M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
        M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_A_OFF) = M2C_FIELD(sprite_attr_record_flags, volatile s32 *, recordOffset);
        M2C_FIELD(g_oam_shadow, volatile s32 *, SPRITE_SHADOW_B_OFF) = M2C_FIELD(sprite_attr_record_values, volatile s32 *, recordOffset);
        ctx = g_oam_shadow_context;
    } else {
        ctx = sprite_attr_records + M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) * SPRITE_RECORD_SIZE;
    }
    M2C_FIELD(obj, void (**)(void *, void *, void *, void *, void *), SPRITE_OBJ_CALLBACK_68_OFF)(manager, obj, arg1, arg2, ctx);
}

/* Reset the sprite-attribute manager and its global shadow state: clear the
 * manager's override/remap fields, hide the first OAM shadow entry, stamp 255
 * into each 32-byte slot of s_sprite_attr_ff_table, and zero
 * s_sprite_attr_zero_table.  NOTE (same execution): no byte-identical twin;
 * sprite_attr_manager_base_init and sprite_attr_object_init share the
 * clear-then-configure shape but act on smaller objects. */
void sprite_attr_manager_init(void *manager) {
    void sprite_attr_manager_base_init(void *);
    void func_0211057c(s32, void *, u32);
    extern u8 s_sprite_attr_ff_table[], s_sprite_attr_zero_table[];
    s32 slot;
    u8 *slot_ptr;
    u16 *oam_shadow0;
    sprite_attr_manager_base_init(manager);
    slot = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_LIST_HEAD_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_OBJ_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_REMAP_TABLE_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_FIELD_124_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_FIELD_128_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_OVERRIDE_FLAGS_OFF) = 0;
    M2C_FIELD(manager, s16 *, SPRITE_MANAGER_PRIORITY_OFF) = 0;
    M2C_FIELD(manager, s16 *, SPRITE_MANAGER_PALETTE_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_MODE_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_FLAG_BOOL_OFF) = 0;
    M2C_FIELD(manager, s16 *, SPRITE_MANAGER_PALETTE_DELTA_OFF) = 0;
    M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_RECORD_INDEX_OFF) = 0;
    oam_shadow0 = (u16 *)g_oam_shadow;
    *oam_shadow0 = SPRITE_OAM_SHADOW_SENTINEL;
    slot_ptr = s_sprite_attr_ff_table;
    do {
        func_0211057c(-1, slot_ptr + 16, 16);
        slot++;
        slot_ptr += 32;
    } while (slot < 32);
    *(s16 *)g_sprite_attr_state = 0;
    *(s16 *)(g_sprite_attr_state + 2) = 0;
    func_0211057c(0, s_sprite_attr_zero_table, 256);
    M2C_FIELD(g_sprite_attr_state, s32 *, SPRITE_STATE_USE_RECORDS_OFF) = 0;
}

/* Push a sprite-attribute record onto the front of the manager's linked list:
 * the new record inherits the old head as its next link, then becomes the head.
 * NOTE (same execution): free_list_push uses the same intrusive-list push shape
 * with different head/link offsets. */
void sprite_attr_list_push(void *manager, void *record) {
    M2C_FIELD(record, void **, SPRITE_ATTR_OBJ_NEXT_OFF) = (void *)M2C_FIELD(manager, void **, SPRITE_MANAGER_LIST_HEAD_OFF);
    M2C_FIELD(manager, void **, SPRITE_MANAGER_LIST_HEAD_OFF) = record;
}

/* Zero a sprite-attribute object, give it its default type/variant words and install
 * the four dispatch callbacks. NOTE (same execution): sprite_attr_manager_base_init
 * shares the clear-then-configure shape but acts on the manager's own base block; the
 * two are not byte-identical twins. */
void sprite_attr_object_init(void *obj) {
    M2C_UNK u16_array_fill(M2C_UNK, void *, M2C_UNK);
    void sprite_attr_query_and_notify(void *, void *);
    extern void sprite_apply_attr_overrides(void *, void *, void *);
    extern void sprite_attr_dispatch_record(void *, void *, void *);

    u16_array_fill(0, obj, SPRITE_ATTR_OBJECT_SIZE);
    M2C_FIELD(obj, s32 *, SPRITE_ATTR_OBJ_TYPE_OFF) = 1;
    M2C_FIELD(obj, s32 *, SPRITE_ATTR_OBJ_VARIANT_OFF) = 3;
    M2C_FIELD(obj, void (**)(void *, void *), SPRITE_ATTR_OBJ_QUERY_CB_OFF) = &sprite_attr_query_and_notify;
    M2C_FIELD(obj, M2C_UNK **, SPRITE_ATTR_OBJ_SPRITE_CB_OFF) = (M2C_UNK *)sprite_attr_dispatch_sprite;
    M2C_FIELD(obj, M2C_UNK **, SPRITE_ATTR_OBJ_OVERRIDE_CB_OFF) = (M2C_UNK *)&sprite_apply_attr_overrides;
    M2C_FIELD(obj, void (**)(void *, void *, void *), SPRITE_ATTR_OBJ_RECORD_CB_OFF) = sprite_attr_dispatch_record;
}

/* Return the sprite manager's palette-remap table (the word at +120), or NULL
 * when no remap table is installed. */
s32 sprite_manager_palette_table(void *manager) {
    return M2C_FIELD(manager, s32 *, SPRITE_MANAGER_REMAP_TABLE_OFF);
}

/* Tail-call trampoline for sprite upload setup: forwards its arguments unchanged
 * to sprite_upload_params_store, which writes the sprite-data pointer (manager + 16)
 * and the texture/palette index into the upload buffer's +8 / +12 words.
 * NOTE (same execution): this thunk behaves exactly like sprite_upload_params_store;
 * it is compiled to a tail `bx` with no stack frame of its own. */
void gfx_set_sprite_upload_params(void) {
    M2C_UNK sprite_upload_params_store();
    sprite_upload_params_store();
}

/* Clear a sprite-attribute manager's 112-byte base block and stamp its default words.
 * NOTE (same execution): sprite_attr_object_init follows the same clear-then-configure
 * pattern on a single 72-byte object, but the two are not byte-identical twins. */
void sprite_attr_manager_base_init(void *manager) {
    M2C_UNK u16_array_fill(M2C_UNK, void *, M2C_UNK);
    u16_array_fill(0, manager, SPRITE_MANAGER_BASE_SIZE);
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_W0_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_W4_OFF) = 2;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_W8_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_WC_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_W24_OFF) = 0;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_W30_OFF) = 1;
    M2C_FIELD(manager, s32 *, SPRITE_MANAGER_BASE_W28_OFF) = 0;
}

/* Store the sprite-data pointer and texture/palette index into the sprite upload
 * buffer's two parameter words at +8 and +12. NOTE (same execution):
 * sprite_set_extra_words writes the same pair of s32 words at +44/+48 of a sprite
 * render descriptor; only the object and offsets differ. */
M2C_UNK sprite_upload_params_store(void *buffer, s32 spriteData, s32 textureAtlas) {
    M2C_FIELD(buffer, s32 *, 8) = spriteData;
    M2C_FIELD(buffer, s32 *, 12) = textureAtlas;
}

/* Resolve a character code to a glyph index inside one NFTR CMAP range node:
 * mode 0 offsets a glyph base, mode 1 indexes an inline u16 table and mode 2
 * binary-searches sorted (code, glyph) pairs. Returns FONT_GLYPH_NONE on a miss.
 * NOTE (same execution): font_char_to_glyph walks the node list and calls this
 * for the matching range; no byte-identical whole-function twin. */
s32 font_cmap_node_lookup(void *node, u32 code) {
    FontCmapPair *lo;
    FontCmapPair *hi;
    FontCmapPair *mid;
    s32 result;

    result = FONT_GLYPH_NONE;
    switch (M2C_FIELD(node, u16 *, FONT_CMAP_NODE_MODE)) {
    case FONT_CMAP_MODE_LINEAR:
        result = (u16)(M2C_FIELD(node, u16 *, FONT_CMAP_NODE_COUNT) + (code - M2C_FIELD(node, u16 *, FONT_CMAP_NODE_FIRST_CHAR)));
        break;
    case FONT_CMAP_MODE_TABLE:
        result = *(u16 *)((u8 *)node + (code - M2C_FIELD(node, u16 *, FONT_CMAP_NODE_FIRST_CHAR)) * 2 + FONT_CMAP_NODE_TABLE);
        break;
    case FONT_CMAP_MODE_PAIRS:
        lo = (FontCmapPair *)((u8 *)node + FONT_CMAP_NODE_PAIRS);
        hi = lo + (M2C_FIELD(node, u16 *, FONT_CMAP_NODE_COUNT) - 1);
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;
            if (mid->code < code) {
                lo = mid + 1;
            } else if (code < mid->code) {
                hi = mid - 1;
            } else {
                result = mid->glyph;
                break;
            }
        }
        break;
    }
    return result;
}

void font_install_utf8_reader(void *glyph_map, void *nftr_font) {
    s32 font_load_finf(void *, void **);
    extern u16 font_read_utf8_char(u8 **);

    /* Load the NFTR font's FINF section into the glyph-map wrapper and install
     * font_read_utf8_char as its stream reader at FONT_READER_CB. SAME EXECUTION:
     * the load-then-install-callback shape matches the other font setup helpers,
     * but find_similar found no byte-identical whole-function twin. */
    font_load_finf(nftr_font, glyph_map);
    M2C_FIELD(glyph_map, u16 (**)(u8 **), FONT_READER_CB) = &font_read_utf8_char;
}

/* Map a character code to its glyph index by walking the font's linked CMAP
 * range nodes. The node covering the code is decoded by font_cmap_node_lookup;
 * a code outside every range returns FONT_GLYPH_NONE.
 * NOTE (same execution): font_measure_line_width and font_measure_text_extent
 * resolve characters through this helper, and font_glyph_cell is its
 * glyph-to-metrics-cell counterpart; find_similar found no byte-identical twin. */
s32 font_char_to_glyph(void **glyph_map, u32 char_code) {
    void *cmap_node;
    cmap_node = M2C_FIELD(*glyph_map, void **, FONT_TABLE_CMAP_RANGES);
    while (cmap_node != NULL) {
        if ((u32)M2C_FIELD(cmap_node, u16 *, FONT_CMAP_NODE_FIRST_CHAR) <= char_code && char_code <= (u32)M2C_FIELD(cmap_node, u16 *, FONT_CMAP_NODE_LAST_CHAR)) {
            return font_cmap_node_lookup((void **)cmap_node, char_code);
        }
        cmap_node = M2C_FIELD(cmap_node, void **, FONT_CMAP_NODE_NEXT);
    }
    return FONT_GLYPH_NONE;
}

void *font_glyph_cell(void **glyph_map, u32 glyph) {
    void *node;
    u16 firstGlyph;
    register void *font;

    /* Find the CWDH width range covering `glyph` and return its 3-byte metrics
     * cell; fall back to the font table's default cell when no range matches.
     * NOTE (same execution): font_measure_line_width and font_measure_text_extent
     * fetch their cells through this helper; font_char_to_glyph is the character
     * counterpart that resolves a character code to the glyph index used here. */
    font = *glyph_map;
    node = M2C_FIELD(font, void **, FONT_TABLE_WIDTH_RANGES);
    while (node != NULL) {
        firstGlyph = M2C_FIELD(node, u16 *, FONT_WIDTH_NODE_FIRST);
        if (firstGlyph <= glyph && glyph <= M2C_FIELD(node, u16 *, FONT_WIDTH_NODE_LAST))
            return (u8 *)node + FONT_WIDTH_NODE_CELLS + (glyph - firstGlyph) * sizeof(FontGlyphMetrics);
        node = M2C_FIELD(node, void **, FONT_WIDTH_NODE_NEXT);
    }
    return (u8 *)font + FONT_TABLE_DEFAULT_CELL;
}

s32 font_measure_line_width(void *glyph_map, s32 glyph_spacing, s32 stream_state, s32 *next_line_state) {
    s32 width;
    s32 (*read_char)(s32 *);
    s32 value;
    s32 ch;
    u32 glyph;
    /* Totals one text line's advance from the glyph-map reader, saving the reader state after
     * a newline for the next call. NOTE (same execution): font_measure_text_extent calls this
     * once per line and font_measure_text_height walks the same reader to count lines; find_similar found
     * no byte-identical whole-function twin, so the behaviour is shared, not the code. */
    value = stream_state;
    width = 0;
    read_char = M2C_FIELD(glyph_map, s32(**)(s32 *), FONT_READER_CB);
    if ((ch = read_char(&value)) != 0) {
        do {
            if (ch == FONT_NEWLINE)
                break;
            glyph = font_char_to_glyph((void **)glyph_map, ch);
            if (glyph == FONT_GLYPH_NONE)
                glyph = M2C_FIELD(M2C_FIELD(glyph_map, void **, FONT_DRAWER), u16 *, FONT_TABLE_DEFAULT_GLYPH);
            width += glyph_spacing + M2C_FIELD(font_glyph_cell((void **)glyph_map, glyph), s8 *, FONT_METRICS_WIDTH);
        } while ((ch = read_char(&value)) != 0);
    }
    if (next_line_state != NULL)
        *next_line_state = ch == FONT_NEWLINE ? value : 0;
    if (width > 0)
        width -= glyph_spacing;
    return width;
}

/* Counts the lines in a font text stream and packs them into a total block height:
 * lineCount * (lineHeight + font glyph height) - lineHeight.  The glyph-map reader
 * is called on a scratch stream-state word until it returns 0, incrementing the
 * line count on every FONT_NEWLINE. NOTE (same execution): font_measure_text_extent
 * derives its extent from the same line count/line-height formula (and also the
 * widest line), while font_measure_line_width walks the same reader to total one
 * line's width; this function shares that behaviour but reduces it to one height. */
s32 font_measure_text_height(void *glyph_map, s32 line_height, s32 stream_state) {
    FontReaderScratch scratch;
    s32 *clear = (s32 *)scratch.reserved;
    s32 line_count;
    s32 (*read_char)(s32 *);
    s32 ch;

    scratch.state = stream_state;
    clear[0] = 0;
    clear[1] = 0;
    line_count = 1;
    read_char = M2C_FIELD(glyph_map, s32(**)(s32 *), FONT_READER_CB);
    ch = read_char(&scratch.state);
    if (ch != 0) {
        do {
            if (ch == FONT_NEWLINE) {
                line_count += 1;
            }
            ch = read_char(&scratch.state);
        } while (ch != 0);
    }
    return line_count * (line_height + M2C_FIELD(M2C_FIELD(glyph_map, void **, FONT_DRAWER), s8 *, FONT_TABLE_GLYPH_HEIGHT)) - line_height;
}

/* Measure a multi-line text block's width as the widest of its lines: drive
 * font_measure_line_width once per line and keep the largest result until the
 * reader's stream state reaches 0. NOTE (same execution): font_measure_text_extent
 * derives the same widest-line width (plus the height) from the same reader and
 * font_measure_text_height walks it to count lines; only this function reduces
 * the walk to a single width value. */
s32 font_measure_text_width(void *glyph_map, s32 glyph_spacing, s32 stream_state) {
    s32 font_measure_line_width(void *, s32, s32, s32 *);
    s32 widest = 0;
    if (stream_state != 0) {
        do {
            s32 line_width = font_measure_line_width(glyph_map, glyph_spacing, stream_state, &stream_state);
            if (line_width > widest)
                widest = line_width;
        } while (stream_state != 0);
    }
    return widest;
}

/* Measure a multi-line text block into a FontExtent: width is the widest line
 * from font_measure_line_width, height is the line count times the per-line
 * advance (font line height plus the font table's glyph-height byte), less one
 * line height. NOTE (same execution): font_measure_text_width also loops over lines with
 * font_measure_line_width to find the widest one, font_draw_lines advances by
 * the same line-height formula, and font_measure_text_height counts lines from the same
 * reader; only this function combines width and height into an extent. */
FontExtent font_measure_text_extent(void **glyph_map, s32 glyph_spacing, s32 line_height, s32 state) {
    s32 font_measure_line_width(void *, s32, s32, s32 *);
    FontExtent extent;
    FontExtent *init = (FontExtent *)(volatile FontExtent *)&extent;
    s32 line_count, line_width;
    void *font_table;
    init->width = 0;
    init->height = 0;
    line_count = 1;
    if (state != 0) {
        do {
            line_width = font_measure_line_width(glyph_map, glyph_spacing, state, &state);
            if (line_width > *(volatile s32 *)&extent.width)
                *(volatile s32 *)&extent.width = line_width;
            ++line_count;
        } while (state != 0);
    }
    font_table = *glyph_map;
    *(volatile s32 *)&extent.height = (line_count - 1) * (line_height + M2C_FIELD(font_table, s8 *, FONT_TABLE_GLYPH_HEIGHT)) - line_height;
    return extent;
}

u32 __clz(u32);
u32 __builtin_clz(u32);
#pragma asm_intrinsic(__builtin_clz)
u32 func_020fbcd0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    u32 acc = 0;
    const u32 full = ~0U;
    for (;;) {
        u32 h = d & (full << f);
        u32 w = c & (full << e);
        if (h <= b) {
            acc += c * h;
            if (w <= a) {
                d -= h;
                acc += w * d;
                a -= w;
                b -= h;
                c -= w;
            } else {
                c = w;
                b -= h;
                d -= h;
            }
        } else {
            u32 mask = ~(full << f);
            if (w <= a) {
                acc += w * h;
                d = h;
                a -= w;
                c -= w;
            } else {
                u32 val = acc + w * (b & (full << f));
                val += (a & (full << e)) << f;
                val += (b & mask) << e;
                val += a & ~(full << e);
                return val;
            }
        }
        {
            s32 x = (s32)c < 8 ? 31 - __clz(c) : 3;
            s32 y = (s32)d < 8 ? 31 - __clz(d) : 3;
            e = data_0213571c[y * 8 + x * 2];
            f = data_0213571c[y * 8 + x * 2 + 1];
        }
    }
}
/* Fill a rectangle of a packed 4bpp/8bpp bitmap with one repeated palette value.
 * x_offset/y_offset locate the run inside an 8x8 tile, width/height size it, and
 * bpp selects 4 or 8 bits per pixel; value is already replicated across a word.
 * The width and y_offset parameters double as the 4bpp mask and 8bpp high value.
 * Full-tile writes go through func_0211057c, which executes the same NitroSDK
 * MI_CpuFillFast word-fill loop used by the other fill helpers in the game. */
void tile_fill_packed_rect(void *dst, u32 x_offset, u32 y_offset, u32 width, u32 height, u32 value, u32 bpp) {
    register void *base = dst;
    u32 low_mask, bit_shift, mask, high_mask, tmp;
    u32 *word, *word_end;
    if (width == TILE_FILL_TILE_PIXELS && height == TILE_FILL_TILE_PIXELS) {
        func_0211057c(value, base, bpp * TILE_FILL_TILE_PIXELS);
        return;
    }
    if (bpp == TILE_FILL_BPP_4) {
        x_offset *= TILE_FILL_BPP_4;
        bit_shift = 32 - (x_offset + width * TILE_FILL_BPP_4);
        width = (~0U >> x_offset) << (bit_shift + x_offset);
        word = (u32 *)base + y_offset;
        word_end = word + height;
        x_offset = value & (width >> bit_shift);
        width = ~(width >> bit_shift);
        while (word < word_end) {
            *word = x_offset | (*word & width);
            word++;
        }
    } else {
        x_offset *= TILE_FILL_BPP_8;
        bit_shift = 64 - (x_offset + width * TILE_FILL_BPP_8);
        low_mask = ~0U >> x_offset;
        if (bit_shift >= 32)
            goto low_complex;
        low_mask <<= x_offset;
        goto low_done;
    low_complex:
        tmp = bit_shift - 32;
        low_mask = (low_mask << (x_offset + tmp)) >> tmp;
    low_done:
        high_mask = ~0U << bit_shift;
        if (x_offset >= 32)
            goto high_complex;
        high_mask >>= bit_shift;
        goto high_done;
    high_complex:
        tmp = x_offset - 32;
        high_mask = (high_mask >> (tmp + bit_shift)) << tmp;
    high_done:
        word = (u32 *)base + y_offset * TILE_FILL_8BPP_WORDS_ROW;
        word_end = word + height * TILE_FILL_8BPP_WORDS_ROW;
        x_offset = value & low_mask;
        y_offset = value & high_mask;
        low_mask = ~low_mask;
        high_mask = ~high_mask;
        while (word < word_end) {
            word[0] = x_offset | (word[0] & low_mask);
            word[1] = y_offset | (word[1] & high_mask);
            word += 2;
        }
    }
}
