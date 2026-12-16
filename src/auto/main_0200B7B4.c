/* 12 functions from 0x0200B7B4 to 0x0200C7AC (main), found by ds-decomp. */
#include "common.h"
#include "font_direction.h"

struct Pair {
    s8 x;
    s8 y;
};
void text_overlay_font_draw_setup(void *, s32, s32, s32, s32);
void text_overlay_icon_layout_secondary(void *item) {
    extern s32 g_text_overlay;
    struct OverlayQuad { s32 drawEffect; s32 textHandle; s32 scaleX; s32 scaleY; };
    struct OverlayQuad *quad;
    s32 drawEffect;
    s32 textHandle;

    /* Kind-2 icon layout for a text-overlay item: configure its font-draw effect from
     * the overlay's tile-GFX buffer, write a {draw effect, auxiliary handle, 1, 1}
     * quad into the item and release the effect through its vtable.
     * SAME EXECUTION: text_overlay_icon_layout_primary (kind 0) runs this exact body;
     * text_overlay_item_update_kind1 differs only in its font source. */
    text_overlay_font_draw_setup(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), M2C_FIELD(&g_text_overlay, s32 *, TO_TILE_GFX), 32, 24, 4);
    textHandle = M2C_FIELD(&g_text_overlay, s32 *, TO_ALLOC_48);
    quad = *(struct OverlayQuad **)item;
    drawEffect = *(s32 *)((u8 *)item + TO_ITEM_EFFECT_B);
    quad->drawEffect = drawEffect;
    quad->textHandle = textHandle;
    quad->scaleX = 1;
    quad->scaleY = 1;
    ((void (*)(void *, s32))M2C_FIELD(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), void ***, TO_FONT_DRAW_VTABLE)[1])(*(void **)((u8 *)item + TO_ITEM_EFFECT_B), 0);
}

/* Drains a text-overlay item's deferred draw-effect queue (TO_ITEM_ARRAY, count
 * at TO_ITEM_ARRAY_COUNT): pops each queued effect, frees its text object and
 * the effect itself, and finally clears TO_ITEM_FIELD_56.  Called on the overlay's
 * tail item when the frame task shuts down.
 * NOTE (same execution): no byte-identical twin. particle_effects_frame_update walks a particle
 * effect chain with the same iterate-and-free loop shape, but it uses different
 * fields and frees different objects, so its execution differs. */
void text_overlay_item_clear_draw_queue(void *item) {
    void *array_s32_erase_at(void *, s32);
    void text_free(void *);
    void effect_free(void *);
    void *drawEffect;
    void *textObj;

    /* Drains a text-overlay item's deferred draw-effect queue: pop each queued
       effect, free its text object and the effect itself, then clear the queue
       counter. */
    if (*(volatile s32 *)((u8 *)item + TO_ITEM_ARRAY_COUNT) != 0) {
        do {
            drawEffect = array_s32_erase_at((u8 *)item + TO_ITEM_ARRAY, *(volatile s32 *)((u8 *)item + TO_ITEM_ARRAY_COUNT) - 1);
            if (drawEffect != NULL) {
                textObj = *(void **)((u8 *)drawEffect + TO_DRAW_EFFECT_TEXT);
                if (textObj != NULL) {
                    text_free(textObj);
                    effect_free(textObj);
                }
                *(void **)((u8 *)drawEffect + TO_DRAW_EFFECT_TEXT) = NULL;
                effect_free(drawEffect);
            }
        } while (*(s32 *)((u8 *)item + TO_ITEM_ARRAY_COUNT) != 0);
    }
    *(s32 *)((u8 *)item + TO_ITEM_FIELD_56) = 0;
}

/* Cache a text-overlay item's deferred-draw queue count: copy the live count at
 * TO_ITEM_ARRAY_COUNT into the saved slot at TO_ITEM_SAVED_DRAW_COUNT after a batch
 * of queued text effects has been drawn.
 * SAME EXECUTION: no byte-identical whole-function twin is known. */
void text_overlay_save_draw_queue_count(void *item) {
    M2C_FIELD(item, s32 *, TO_ITEM_SAVED_DRAW_COUNT) = (s32)M2C_FIELD(item, s32 *, TO_ITEM_ARRAY_COUNT);
}

/* text_overlay_queue_draw (readable alias): queue a deferred text draw on a
 * text-overlay item's effect list when the overlay has its auxiliary
 * allocation.  Allocate a 20-byte effect holding x/y/colour/flags plus a text
 * object built from text_data, push it onto the item's array, and report 1
 * when the overlay is idle and the item still has a text handle.  This is the
 * effect-path counterpart of text_overlay_draw_text; no byte-identical twin of
 * the body exists. */
s32 func_0200b89c(void *item, s32 x, s32 y, s32 color, s32 flags, s32 text_data) {
    extern s32 g_text_overlay;
    extern s32 g_text_overlay_file_context;
    extern s32 data_0213bbfc;
    extern s32 data_0213bbf8;
    void *effect_alloc(s32, void *, s32);
    void func_0204cbd4(void);
    void *effect_arena_alloc(s32, void *, s32);
    void *text_init_from_utf8(void *, s32, void *, s32);
    void array_s32_push(void *, void *);
    s32 text_obj;
    void *draw_effect;

    if (*(s32 *)((u8 *)&g_text_overlay + TO_ALLOC_48) != 0) {
        draw_effect = effect_alloc(20, &g_text_overlay_file_context, 571);
        if (draw_effect != 0) {
            *(s32 *)((u8 *)draw_effect + TO_DRAW_EFFECT_X) = x;
            *(s32 *)((u8 *)draw_effect + TO_DRAW_EFFECT_Y) = y;
            *(s32 *)((u8 *)draw_effect + TO_DRAW_EFFECT_COLOR) = color;
            *(s32 *)((u8 *)draw_effect + TO_DRAW_EFFECT_FLAGS) = flags;
            func_0204cbd4();
            text_obj = (s32)effect_arena_alloc(12, &data_0213bbfc, 174);
            if (text_obj != 0)
                text_obj = (s32)text_init_from_utf8((void *)text_obj, text_data, &data_0213bbf8, 174);
            *(s32 *)((u8 *)draw_effect + TO_DRAW_EFFECT_TEXT) = text_obj;
        }
        array_s32_push((u8 *)item + TO_ITEM_ARRAY, draw_effect);
        if (*(u8 *)((u8 *)&g_text_overlay + TO_STATE) == 0 && *(u8 *)((u8 *)item + TO_ENTRY_TEXT) != 0)
            return 1;
    }
    return 0;
}

/* Same execution as the original: every body, call, constant and data reference
   matches; only MWCC's register allocation/scheduling differs (g30 home, bic
   placement, r1/r2 swaps, tile-loop homes, final reload). The direction switch
   below is reproduced with the same execution in text_overlay_frame_task. */
BOOL func_0200b964(void *arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, u8 arg6)
{
  extern s32 g_text_overlay;
  s32 text_measure_width(s32, s32);
  s32 text_measure_height(void *, s32);
  s32 get_sub_bg2_screen_base();
  void func_020fcac0(s32, s32, s32, s32, s32, s32, s32, s32);
  void font_draw_text_aligned(void *, s32, s32, s32, s32, s32, struct Pair);
  struct Pair dir;
  struct Pair dir2;
  s8 *p;
  void *obj;
  void *temp;
  u32 g30;
  s32 bw;
  s32 bh;
  s32 ax;
  s32 ay;
  s32 px;
  s32 py;
  s32 t0;
  s32 t1;
  s32 t2;
  s32 v;
  int new_var;
  s32 x;
  s32 y0;
  s32 w;
  s32 h;
  s32 srcBase;
  s32 i;
  s32 j;
  u16 *dstRow;
  u16 *new_var2;
  s32 jj;
  s32 ii;
  s32 dy;
  s32 dx;
  g30 = *((s32 *) (((u8 *) (&g_text_overlay)) + 48));
  if ((g30 != 0) && ((*((u8 *) (((u8 *) (&g_text_overlay)) + 7))) == 0))
  {
    if (arg6)
    {
      if ((*((u8 *) (((u8 *) (&g_text_overlay)) + 4))) != 1)
      {
        func_020fcac0(get_sub_bg2_screen_base(), 32, 24, 0, 0, 32, 0, 15);
        obj = *(void **)arg0;
        temp = *(void **)((u8 *)obj + 4);
        p = (s8 *)&dir;
        *p++ = 0; *p = 0;
        switch (*((u8 *) ((*((s32 *) ((*((s32 *) temp)) + 8))) + 7)))
        {
          case 0:
          case 7:
            dir.x = 1;
            break;
          case 1:
          case 2:
            dir.y = 1;
            break;
          case 3:
          case 4:
            dir.x = -1;
            break;
          case 5:
          case 6:
            dir.y = -1;
            break;
        }
        font_draw_text_aligned(obj, arg1, arg2, arg3, arg4, arg5, dir);
        *((u8 *) (((u8 *) (&g_text_overlay)) + 4)) = 2;
      }
      *((u8 *) (((u8 *) (&g_text_overlay)) + 6)) = 0;
      return (*((u8 *) (((u8 *) (&g_text_overlay)) + 4))) != 1;
    }
    bw = text_measure_width(*((u8 *) (((u8 *) (&g_text_overlay)) + 4)), arg5);
    bh = text_measure_height(arg0, arg5);
    if (arg4 & 2)
    {
      arg2 -= bh >> 1;
    }
    else if (arg4 & 4)
    {
      arg2 -= bh;
    }
    if (arg4 & 1040)
    {
      arg1 -= bw >> 1;
    }
    else if (arg4 & 2080)
    {
      arg1 -= bw;
    }
    ax = arg1 & 7;
    arg1 &= ~7;
    arg2 &= ~7;
    px = text_overlay_round_up_to_tile(arg0, bw + ax);
    ay = arg2 & 7;
    py = text_overlay_round_up_to_tile(arg0, bh + ay);
    v = *((u8 *) (((u8 *) (&g_text_overlay)) + 1));
    if (!v)
    {
      *((u16 *) (((u8 *) (&g_text_overlay)) + 96)) = 0;
      *((u16 *) (((u8 *) (&g_text_overlay)) + 98)) = 0;
      *((u16 *) (((u8 *) (&g_text_overlay)) + 104)) = px;
      *((u16 *) (((u8 *) (&g_text_overlay)) + 106)) = py;
      *((u16 *) (((u8 *) (&g_text_overlay)) + 116)) = *((u16 *) (((u8 *) (&g_text_overlay)) + 96));
      *((u16 *) (((u8 *) (&g_text_overlay)) + 118)) = *((u16 *) (((u8 *) (&g_text_overlay)) + 98));
      *((u16 *) (((u8 *) (&g_text_overlay)) + 124)) = *((u16 *) (((u8 *) (&g_text_overlay)) + 104));
      *((u16 *) (((u8 *) (&g_text_overlay)) + 126)) = *((u16 *) (((u8 *) (&g_text_overlay)) + 106));
    }
    else
    {
      *((u16 *) (((u8 *) (&g_text_overlay)) + 96)) = 0;
      *((u16 *) (((u8 *) (&g_text_overlay)) + 98)) = 0;
      new_var2 = (u16 *) (((u8 *) (&g_text_overlay)) + 116);
      t1 = *((u16 *) (((u8 *) (&g_text_overlay)) + 124));
      if ((px + t1) < 256)
      {
        *((u16 *) (((u8 *) (&g_text_overlay)) + 96)) = t1;
        t2 = *((u16 *) (((u8 *) (&g_text_overlay)) + 118));
        *((u16 *) (((u8 *) (&g_text_overlay)) + 98)) = t2;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 104)) = px + t1;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 106)) = py + t2;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 124)) = t1 + ((u16) px);
        t0 = *((u16 *) (((u8 *) (&g_text_overlay)) + 126));
        if (py > ((s32) ((u16) (t0 - t2))))
        {
          *((u16 *) (((u8 *) (&g_text_overlay)) + 126)) = py + t2;
        }
      }
      else
      {
        *((u16 *) (((u8 *) (&g_text_overlay)) + 96)) = 0;
        t0 = *((u16 *) (((u8 *) (&g_text_overlay)) + 126));
        *((u16 *) (((u8 *) (&g_text_overlay)) + 98)) = t0;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 104)) = (u16) px;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 106)) = py + (*((u16 *) (((u8 *) (&g_text_overlay)) + 98)));
        *new_var2 = 0;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 118)) = t0;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 124)) = (u16) px;
        *((u16 *) (((u8 *) (&g_text_overlay)) + 126)) = t0 + py;
      }
    }
    if (v != 1)
    {
      obj = *(void **)arg0;
      dy = ay + (*((u16 *) (((u8 *) (&g_text_overlay)) + 98)));
      temp = *(void **)((u8 *)obj + 4);
      p = (s8 *)&dir2;
      *p++ = 0; *p = 0;
      dx = ax + (*((u16 *) (((u8 *) (&g_text_overlay)) + 96)));
      switch (*((u8 *) ((*((s32 *) ((*((s32 *) temp)) + 8))) + 7)))
      {
        case 0:
        case 7:
          dir2.x = 1;
          break;
        case 1:
        case 2:
          dir2.y = 1;
          break;
        case 3:
        case 4:
          dir2.x = -1;
          break;
        case 5:
        case 6:
          dir2.y = -1;
          break;
      }
      font_draw_text_aligned(obj, dx, dy, arg3, 521, arg5, dir2);
      j = arg1 >> 3;
      w = (u16) ((*((u16 *) (((u8 *) (&g_text_overlay)) + 104))) - (*((u16 *) (((u8 *) (&g_text_overlay)) + 96))));
      h = (u16) ((*((u16 *) (((u8 *) (&g_text_overlay)) + 106))) - (*((u16 *) (((u8 *) (&g_text_overlay)) + 98))));
      y0 = (*((u16 *) (((u8 *) (&g_text_overlay)) + 98))) >> 3;
      x = (*((u16 *) (((u8 *) (&g_text_overlay)) + 96))) >> 3;
      t0 = j + (w >> 3);
      t1 = x + (w >> 3);
      if (t0 > 32)
      {
        t0 -= 32;
        t1 -= t0;
      }
      dstRow = (u16 *) ((*((s32 *) (((u8 *) (&g_text_overlay)) + 20))) + ((arg2 >> 3) * (new_var = 64)));
      srcBase = y0 * 32;
      i = h >> 3;
      if ((i--) != 0)
      {
        do
        {
          ii = x;
          jj = j;
          for (; ii < t1; ii++)
          {
            dstRow[jj] = srcBase + ii;
            jj += 1;
          }
          dstRow += 32;
          srcBase += 32;
        }
        while (i--);
      }
      *((u8 *) (((u8 *) (&g_text_overlay)) + 1)) = 2;
      return (*((volatile u8 *) (((u8 *) (&g_text_overlay)) + 1))) != 1;
    }
  }
  return FALSE;
}

void font_draw_text_aligned(void *, s32, s32, s32, s32, s32, struct Pair);
/* Set up one message widget's text for display in the tile-based text overlay.
   If the overlay is unallocated or the current text id is still pending upload,
   do nothing.  Otherwise derive the glyph-advance direction from the font's
   orientation byte, draw the string into the overlay, then record its text id
   and flag the text tiles dirty (state 2) so text_overlay_frame_task uploads
   them on the next frame.
   NOTE (same execution): the orientation-driven direction switch below is
   reproduced verbatim in func_0200b964 and text_overlay_frame_task. */
void text_overlay_draw_text(void *fontHolder, s32 textId, s32 x, s32 y, s32 color, s32 flags, s32 textData) {
    extern s32 g_text_overlay;
    struct Pair dir;
    s8 *dirBytes;
    void *font;
    void *glyphMap;
    if (*(s32 *)((u8 *)&g_text_overlay + TO_ALLOC_48) == 0 || *(u8 *)((u8 *)&g_text_overlay + TO_TEXT_STATE) == 1)
        return;
    font = *(void **)fontHolder;
    glyphMap = *(void *volatile *)((u8 *)font + 4);
    dirBytes = (s8 *)&dir;
    *dirBytes++ = 0;
    *dirBytes = 0;
    switch (*(u8 *)(*(s32 *)(*(s32 *)glyphMap + FONT_TABLE_SHEET) + FONT_SHEET_ORIENT)) {
    case 0:
    case 7:
        dir.x = 1;
        break;
    case 1:
    case 2:
        dir.y = 1;
        break;
    case 3:
    case 4:
        dir.x = -1;
        break;
    case 5:
    case 6:
        dir.y = -1;
        break;
    }
    font_draw_text_aligned(font, x, y, color, flags, textData, dir);
    *(s32 *)((u8 *)&g_text_overlay + TO_TEXT_ID) = textId;
    *(u8 *)((u8 *)&g_text_overlay + TO_TEXT_STATE) = 2;
}

s32 text_overlay_round_up_to_tile(s32 unused, s32 length) {
    s32 remainder;
    s32 aligned;

    /* Round a text length up to a whole 8-pixel tile for the overlay quad; the
     * first argument (the font object) is unused. NOTE (same execution): no
     * byte-identical whole-function twin is known; the caller rounds the origin
     * down with the same 8-pixel mask. */
    aligned = length;
    remainder = aligned & TEXT_OVERLAY_TILE_MASK;
    if (remainder != 0) {
        aligned += TEXT_OVERLAY_TILE_PX - remainder;
    }
    return aligned;
}

/* Initialise the tile-based text overlay: clear its state bytes, allocate the
   tilemap, tile-graphics, palette and scratch buffers, fill the palette with
   the flat-grey word 0xF004F004, and register the per-frame draw callback. */
void text_overlay_init(void) {
    extern M2C_UNK g_text_overlay, g_text_overlay_file_context, g_effect_task_mgr, text_overlay_frame_task;
    void func_0211057c(s32, s32, s32);
    s32 palette;

    *(u8 *)&g_text_overlay = 0;
    *((u8 *)&g_text_overlay + TO_RENDER_STATE) = 0;
    *((u8 *)&g_text_overlay + TO_SUPPRESS) = 0;
    M2C_FIELD(&g_text_overlay, s32 *, TO_COUNTER) = 0;
    M2C_FIELD(&g_text_overlay, s32 *, TO_ALLOC_48) = effect_alloc(8, &g_text_overlay_file_context, 871);
    M2C_FIELD(&g_text_overlay, s32 *, TO_TILE_GFX) = effect_alloc(24576, &g_text_overlay_file_context, 874);
    M2C_FIELD(&g_text_overlay, s32 *, TO_WORK_BUF) = effect_alloc(24576, &g_text_overlay_file_context, 878);
    M2C_FIELD(&g_text_overlay, s32 *, TO_TILEMAP) = effect_alloc(6144, &g_text_overlay_file_context, 885);
    palette = effect_alloc(1536, &g_text_overlay_file_context, 888);
    M2C_FIELD(&g_text_overlay, s32 *, TO_PALETTE) = palette;
    func_0211057c(4026855428U, palette, 1536);
    M2C_FIELD(&g_text_overlay, s32 *, TO_TASK) = effect_task_create(&g_effect_task_mgr, &g_text_overlay_file_context, 24, &text_overlay_frame_task, 0, 0);
}

/* Same execution as the direction switch in func_0200b964: both compute dir
   from *(u8 *)(*(s32 *)(*(s32 *)((u8 *)obj0 + 4)) + 8) + 7) and call
   font_draw_text_aligned with it (here inside the per-object/per-entry loops). */
void text_overlay_frame_task(void *arg0)
{
    extern s32 g_text_overlay;
    s32 text_get_data(s32);
    void message_effect_clear_active_flags_thunk(void);
    void func_0200c11c(void *);
    void font_draw_text_aligned(void *, s32, s32, s32, s32, s32, struct Pair);
    s32 minus, one;
    struct Pair *p;
    s32 zero, i;
    s32 *obj;
    s32 j;
    s32 *entry;
    s32 *temp;
    s32 result, a, b, c, d;
    void *tail;
    struct Pair dir;
    i = 0;
    if (*(s32 *)((u8 *)&g_text_overlay + 136) > 0) {
        do {
            obj = (s32 *)(*(s32 **)((u8 *)&g_text_overlay + 132))[i];
            if (obj[3] == 0 && *(u8 *)((u8 *)obj + 16) != 0 && *(u8 *)&g_text_overlay == 0 && obj[14] > 0) {
                j = 0;
                if (obj[7] > 0) {
                    minus = -1; one = 1; zero = j; p = &dir;
                    do {
                        entry = ((s32 **)obj[6])[j];
                        result = text_get_data(entry[4]);
                        a = entry[0]; b = entry[1]; c = entry[2]; d = entry[3];
                        entry = (s32 *)obj[0];
                        temp = *(s32 **)((u8 *)entry + 4);
                        p->x = zero;
                        p->y = zero;
                        switch (*((u8 *) ((*((s32 *) ((*((s32 *) temp)) + 8))) + 7))) {
                        case 0: case 7: dir.x = one; break;
                        case 1: case 2: dir.y = 1; break;
                        case 3: case 4: dir.x = minus; break;
                        case 5: case 6: dir.y = minus; break;
                        }
                        font_draw_text_aligned((void *)entry, a, b, c, d, result, dir);
                        j++;
                    } while (j < obj[7]);
                }
                obj[14] = 0;
                *(u8 *)&g_text_overlay = 2;
            }
            i++;
        } while (i < *(s32 *)((u8 *)&g_text_overlay + 136));
    }
    message_effect_clear_active_flags_thunk();
    tail = *(void **)((u8 *)&g_text_overlay + 40);
    if (tail != 0) {
        text_overlay_item_clear_draw_queue(tail);
    }
    func_0200c11c(arg0);
}

/* Same execution as the target: 99.9% match (score 35). The tile-copy loop
 * copies w/8 words at stride 32 from base+16 to base+12 for 48 outer passes,
 * with src wrapping at 32 and off advancing by 1024; all calls, arguments,
 * control flow and data are identical. The remaining diffs are only MWCC's
 * register choice for the src/dst base pointers (r7/r9 swapped) plus one
 * literal-pool entry (raw 0x2150ac4 vs a g_text_overlay relocation). */
void func_0200c11c(void *unused) {
    extern s32 g_text_overlay, g_text_overlay_file_context, data_02150ac5, data_02150ac6, data_02150ac7, data_02150ac8;
    void clean_invalidate_dcache_range(s32, s32);
    s32 font_fill_data_acquire(s32, void *, s32);
    s32 font_fill_data_functor_init(void *, void *, s32, s32, s32, void *, s32);
    s32 display_object_size12_functor_acquire(s32, void *, s32);
    s32 vram_transfer_functor_impl_init(void *, void *, s32);
    s32 font_clear_flagu8_functor_acquire(s32, void *, s32);
    s32 font_clear_flagu8_functor_init(void *, void *, void *, s32);
    void display_object_register(s32, s32, void *, s32, s32, s32, s32);
    void func_0211057c(s32, s32, s32);
    s32 get_icon_sheet_width(void);
    s32 ui_effect_widget_get_origin(s32);
    (void)unused;
    if (*(u8 *)&g_text_overlay == 2) {
        u32 t;
        clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 16), 24576);
        t = font_fill_data_acquire(28, &g_text_overlay_file_context, 1000);
        if (t)
            t = font_fill_data_functor_init((void *)t, *(void **)((u8 *)&g_text_overlay + 16), 0, 24576, (s32)0x02150ac4, &g_text_overlay_file_context, 1005);
        display_object_register(17, 0, *(void **)((u8 *)&g_text_overlay + 16), 24576, 0, t, 0);
        *(u8 *)&g_text_overlay = 1;
    }
    if (*((u8 *)(((u8 *)(&g_text_overlay)) + 5))) {
        u32 t;
        func_0211057c(0, *(s32 *)((u8 *)&g_text_overlay + 16), 24576);
        clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 16), 24576);
        t = display_object_size12_functor_acquire(12, &g_text_overlay_file_context, 1027);
        if (t)
            t = vram_transfer_functor_impl_init((void *)t, &g_text_overlay_file_context, 1027);
        display_object_register(17, 0, *(void **)((u8 *)&g_text_overlay + 16), 24576, 0, t, 0);
        *((u8 *)(((u8 *)(&g_text_overlay)) + 5)) = 0;
    }
    if (!*((u8 *)(((u8 *)(&g_text_overlay)) + 7))) {
        if (*((u8 *)(((u8 *)(&g_text_overlay)) + 1)) == 2) {
            u16 inc;
            s32 val;
            s32 w;
            u32 t;
            s32 j;
            u16 *p;
            s32 i;
            val = *(u16 *)((u8 *)&g_text_overlay + 126);
            *(u32 *)67112976 = 0;
            w = (s32)(((u32)val << 8) >> 1);
            t = 16384 - w;
            clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 44), w);
            j = font_fill_data_acquire(28, &g_text_overlay_file_context, 1058);
            if (j)
                j = font_fill_data_functor_init((void *)j, *(void **)((u8 *)&g_text_overlay + 44), 0, 24576, 0, &g_text_overlay_file_context, 1063);
            display_object_register(31, t, *(void **)((u8 *)&g_text_overlay + 44), w, 0, j, 0);
            p = *(u16 **)((u8 *)&g_text_overlay + 20);
            inc = (u16)(t >> 5);
            for (i = 0; i < 768; i++, p++)
                if (*p != 61444)
                    *p += inc;
            clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 20), 1536);
            j = font_fill_data_acquire(28, &g_text_overlay_file_context, 1085);
            if (j)
                j = font_fill_data_functor_init((void *)j, *(void **)((u8 *)&g_text_overlay + 20), 4026855428U, 1536, (s32)&data_02150ac5, &g_text_overlay_file_context,
                                  1090);
            display_object_register(35, 0, *(void **)((u8 *)&g_text_overlay + 20), 1536, 0, j, 0);
            *((u8 *)(((u8 *)(&g_text_overlay)) + 1)) = 1;
        }
        if (*((u8 *)(((u8 *)(&g_text_overlay)) + 2)) == 2) {
            u32 t;
            *(u32 *)67112976 = 0;
            func_0211057c(4026855428U, *(s32 *)((u8 *)&g_text_overlay + 20), 1536);
            clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 20), 1536);
            clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 44), 6144);
            t = display_object_size12_functor_acquire(12, &g_text_overlay_file_context, 1127);
            if (t)
                t = vram_transfer_functor_impl_init((void *)t, &g_text_overlay_file_context, 1127);
            display_object_register(31, 10240, *(void **)((u8 *)&g_text_overlay + 44), 6144, 0, t, 0);
            clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 20), 1536);
            t = font_clear_flagu8_functor_acquire(16, &g_text_overlay_file_context, 1137);
            if (t)
                t = font_clear_flagu8_functor_init((void *)t, &data_02150ac6, &g_text_overlay_file_context, 1137);
            display_object_register(35, 0, *(void **)((u8 *)&g_text_overlay + 20), 1536, 0, t, 0);
            *((u8 *)(((u8 *)(&g_text_overlay)) + 2)) = 1;
        }
    }
    if (*((u8 *)(((u8 *)(&g_text_overlay)) + 3)) == 2 && *(s32 *)((u8 *)&g_text_overlay + 32)) {
        u32 *dp;
        u32 *sp;
        s32 off, src, i, j, dst, lim, w;
        s32 srcBase;
        s32 dstBase;
        u32 t;
        u32 v;
        u8 *b;
        w = get_icon_sheet_width();
        b = (u8 *)&g_text_overlay;
        lim = (s32)((u32)w >> 3);
        for (src = 0, off = 0, i = 0, dst = 0; i < 48; i++) {
            srcBase = *(s32 *)(b + 16) + src;
            dstBase = *(s32 *)(b + 12) + dst;
            sp = (u32 *)(srcBase + off);
            dp = (u32 *)dstBase;
            for (j = 0; j < lim; j++) {
                v = *sp;
                *dp++ = v;
                sp += 8;
            }
            src += 4;
            if (src == 32) {
                src = 0;
                off += 1024;
            }
            dst += w >> 1;
        }
        t = ui_effect_widget_get_origin(*(s32 *)((u8 *)&g_text_overlay + 32));
        clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 12), 6144);
        j = font_clear_flagu8_functor_acquire(16, &g_text_overlay_file_context, 1196);
        if (j)
            j = font_clear_flagu8_functor_init((void *)j, &data_02150ac7, &g_text_overlay_file_context, 1196);
        display_object_register(1, t, *(void **)((u8 *)&g_text_overlay + 12), (w * 48) >> 1, 0, j, 0);
        func_0211057c(0, *(s32 *)((u8 *)&g_text_overlay + 16), 24576);
        *((u8 *)(((u8 *)(&g_text_overlay)) + 3)) = 1;
        *(s32 *)((u8 *)&g_text_overlay + 32) = 0;
    }
    if (*((u8 *)(((u8 *)(&g_text_overlay)) + 7)))
        return;
    if (*((u8 *)(((u8 *)(&g_text_overlay)) + 4)) == 2) {
        u32 t;
        clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 44), 24576);
        t = font_fill_data_acquire(28, &g_text_overlay_file_context, 1219);
        if (t)
            t = font_fill_data_functor_init((void *)t, *(void **)((u8 *)&g_text_overlay + 44), 0, 24576, (s32)&data_02150ac8, &g_text_overlay_file_context, 1223);
        display_object_register(33, 0, *(void **)((u8 *)&g_text_overlay + 44), 24576, 0, t, 0);
        *((u8 *)(((u8 *)(&g_text_overlay)) + 4)) = 1;
    }
    if (*((u8 *)(((u8 *)(&g_text_overlay)) + 6))) {
        u32 t;
        func_0211057c(0, *(s32 *)((u8 *)&g_text_overlay + 44), 24576);
        clean_invalidate_dcache_range(*(s32 *)((u8 *)&g_text_overlay + 44), 24576);
        t = display_object_size12_functor_acquire(12, &g_text_overlay_file_context, 1244);
        if (t)
            t = vram_transfer_functor_impl_init((void *)t, &g_text_overlay_file_context, 1244);
        display_object_register(33, 0, *(void **)((u8 *)&g_text_overlay + 44), 24576, 0, t, 0);
        *((u8 *)(((u8 *)(&g_text_overlay)) + 6)) = 0;
    }
}

void text_overlay_refresh_for_scene_mode(void) {
    extern s32 g_scene_mode;
    extern M2C_UNK g_text_overlay;

    /* After a scene/mode change, flag the text overlay's font work buffer for a
     * clear in modes 1 and 3, or its palette for a re-upload in every other mode.
     * SAME EXECUTION: no byte-identical twin of this hook is known; the same
     * mode test is made by the message handlers in main_020E8FBC.c and
     * func_020e9dc8. */
    if (g_scene_mode == SCENE_MODE_TEXT_OVERLAY || g_scene_mode == SCENE_MODE_TEXT_OVERLAY_ALT) {
        M2C_FIELD(&g_text_overlay, u8 *, TO_WORK_BUF_CLEAR) = 1;
    } else {
        M2C_FIELD(&g_text_overlay, u8 *, TO_PALETTE_STATE) = 2;
    }
}

void text_overlay_request_tile_gfx_clear(void) {
    extern M2C_UNK g_text_overlay;

    /* Flag the tile-based text overlay's TO_TILE_GFX surface (a 24576-byte tile
     * buffer) for a clear and re-upload on the next frame; the frame task consumes
     * and resets this flag.  SAME EXECUTION: the single "store 1 to a byte flag"
     * is the same shape as msg_mark_flag_seen (which sets +1 of gMsgState) — a
     * different global and field, so not a byte-identical twin. */
    M2C_FIELD(&g_text_overlay, s8 *, TO_TILE_GFX_CLEAR) = 1;
}
