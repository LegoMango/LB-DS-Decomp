/* 63 functions from 0x0210CDC0 to 0x0210DD9C (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s32 a, b, c;
} Block12;

typedef struct {
    s32 a, b, c, d, e, f, g, h;
} Block32;

/* Upload a 32-bit tile block into the sub engine's BG1 character VRAM: resolve
 * the destination base from BG1CNT_SUB's character-base bits, then use a
 * hardware word DMA when a channel is free and the payload is large enough,
 * otherwise fall back to a CPU word copy.
 * NOTE (same execution): gfx_upload_direct_main_bg0_tiles,
 * gfx_upload_direct_main_bg1_tiles and gfx_upload_direct_sub_bg0_tiles run this same
 * DMA-or-CopyWords body; only the destination VRAM base getter differs. */
void gfx_upload_direct_sub_bg1_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg1_char_base();
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_sub_bg1_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

/* Directly upload main-engine BG2 tile data: copy byteCount bytes from src to the
 * main BG2 character/tile VRAM base (from get_main_bg2_char_base) plus vramOffset.
 * A hardware word DMA is used when a channel is configured and the payload exceeds
 * GFX_DIRECT_WORD_DMA_MIN bytes, otherwise a CPU word copy.
 * NOTE (same execution): the other four direct tile-upload helpers in this file
 * (gfx_upload_direct_sub_bg1_tiles and the sub/main BG2-BG3 tile uploads) share this
 * exact DMA-or-CopyWords body; only the VRAM base getter differs. */
void gfx_upload_direct_main_bg2_tiles(M2C_UNK src, s32 vramOffset, u32 byteCount) {
    s32 get_main_bg2_char_base(void);
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_main_bg2_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + vramOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + vramOffset, byteCount);
}

/* Upload a block of 32-bit tiles from `src` into the sub engine's BG2 character
 * VRAM at get_sub_bg2_char_base() + `dstOffset`.  `byteCount` is the transfer size;
 * a word DMA is used while gfx_upload_dma_channel is free and the payload exceeds
 * GFX_DIRECT_WORD_DMA_MIN bytes, otherwise the CPU word copy CopyWords is used.
 * NOTE (same execution): gfx_upload_direct_sub_bg1_tiles, gfx_upload_direct_main_bg2_tiles,
 * func_0210cee0 and gfx_upload_direct_sub_bg3_tiles run this identical DMA-or-CopyWords body; only the
 * character-base getter differs. */
void gfx_upload_direct_sub_bg2_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg2_char_base();
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_sub_bg2_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

/* Upload a 32-bit tile block into the main engine's BG3 character VRAM: resolve
 * the destination base from BG3CNT_MAIN's character-base bits (get_main_bg3_char_base),
 * then use a hardware word DMA when a channel is free and the payload is large
 * enough, otherwise fall back to a CPU word copy.
 * NOTE (same execution): gfx_upload_direct_main_bg0_tiles,
 * gfx_upload_direct_main_bg1_tiles, gfx_upload_direct_main_bg2_tiles,
 * gfx_upload_direct_sub_bg1_tiles, gfx_upload_direct_sub_bg2_tiles, gfx_upload_direct_sub_bg0_tiles
 * and func_0210cf40 run this identical DMA-or-CopyWords body; only the VRAM base
 * getter differs. */
void gfx_upload_direct_main_bg3_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_main_bg3_char_base();
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_main_bg3_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

/* Upload a word-sized tile block into the sub engine's BG3 character VRAM at
 * get_sub_bg3_char_base() + dstOffset.  A hardware word DMA is used when the
 * channel is free and byteCount exceeds GFX_DIRECT_WORD_DMA_MIN, otherwise the
 * copy falls back to CopyWords.
 * NOTE (same execution): the other direct tile-upload helpers in this file and
 * main_0210BDFC.c run this exact DMA-or-CopyWords body; only the destination
 * VRAM base getter differs.
 */
void gfx_upload_direct_sub_bg3_tiles(M2C_UNK src, s32 dstOffset, u32 byteCount) {
    s32 get_sub_bg3_char_base(void);
    M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    s32 vramBase;

    vramBase = get_sub_bg3_char_base();
    if ((gfx_upload_dma_channel != -1) && (byteCount > GFX_DIRECT_WORD_DMA_MIN)) {
        gfx_dma_copy_words(gfx_upload_dma_channel, src, vramBase + dstOffset, byteCount);
        return;
    }
    CopyWords(src, vramBase + dstOffset, byteCount);
}

/* Disable the main BG-palette VRAM bank currently in use, save its mask at +8,
 * and when that mask is F or G cache the matching LCD VRAM base at +4 for the
 * following gfx_upload_main_bg_palette copy; a zero mask leaves the base alone.
 * NOTE (same execution): gfx_upload_sub_bg_palette_begin and gfx_upload_vram_c_begin
 * share this begin shape and differ only in how the mask and base are obtained. */
void gfx_upload_main_bg_palette_begin(void) {
    s32 disable_main_bg_palette_banks(void);
    extern M2C_UNK gfx_tex_upload_state;
    s32 bankMask;

    bankMask = disable_main_bg_palette_banks();
    M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_TEXTURE_UPLOAD_BANK_MASK) = bankMask;
    if (bankMask == 0) {
        return;
    }
    if (bankMask != VRAM_BANK_F_BIT) {
        if (bankMask == VRAM_BANK_G_BIT) {
            M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_TEXTURE_UPLOAD_DEST_BASE) = GFX_MAIN_BG_PALETTE_BANK_G_VRAM_BASE;
        }
        return;
    }
    M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_TEXTURE_UPLOAD_DEST_BASE) = GFX_MAIN_BG_PALETTE_BANK_F_VRAM_BASE;
}

/* Upload a chunk of the main engine's BG palette: copy byteCount bytes from src into
 * VRAM at the palette base plus vramOffset, via hardware word DMA when a channel is
 * configured and a CPU word copy otherwise.
 * NOTE (same execution): gfx_upload_sub_bg_palette and gfx_upload_vram_c share this exact
 * DMA-or-CopyWords body; they differ only in where the destination base comes from. */
void gfx_upload_main_bg_palette(M2C_UNK src, s32 vramOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_words_async(s32, M2C_UNK, s32, u32, s32, s32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gfx_tex_upload_state;
    s32 vramBase;

    vramBase = M2C_FIELD(&gfx_tex_upload_state, s32 *, 4);
    if (gfx_upload_dma_channel != -1) {
        gfx_dma_copy_words_async(gfx_upload_dma_channel, src, vramBase + vramOffset, byteCount, 0, 0);
        return;
    }
    CopyWords(src, vramBase + vramOffset, byteCount);
}

/* Finish the indirect main-engine BG-palette upload: reset the DMA channel if one
 * is in use, restore the saved VRAM-bank mask with setVramBanksMainBgPalette, and
 * clear the saved mask and destination base from the upload state.
 * NOTE (same execution): gfx_upload_sub_bg_palette_end and gfx_upload_vram_c_end
 * run the same reset/restore/clear skeleton; they differ only in which state
 * field holds the saved bank mask and whether the destination base is cleared. */
void gfx_upload_main_bg_palette_end(void) {
    M2C_UNK gx_dma_channel_reset();
    M2C_UNK setVramBanksMainBgPalette(s32);
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gfx_tex_upload_state;
    if (gfx_upload_dma_channel != -1) {
        gx_dma_channel_reset(gfx_upload_dma_channel);
    }
    setVramBanksMainBgPalette(M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_TEXTURE_UPLOAD_BANK_MASK));
    M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_TEXTURE_UPLOAD_BANK_MASK) = 0;
    M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_TEXTURE_UPLOAD_DEST_BASE) = 0;
}

/* Begin the indirect sub-engine BG-palette upload: disable the sub BG-palette VRAM
 * banks and cache the returned bank mask at +24 of gfx_tex_upload_state for
 * gfx_upload_sub_bg_palette_end to restore.  The sub path uses a fixed destination
 * base, so unlike the main-engine begin no base word is saved here.
 * NOTE (same execution): gfx_upload_main_bg_palette_begin and gfx_upload_vram_c_begin
 * run the same begin/copy/end sequence for their own engines, differing only in how
 * the bank mask and destination base are obtained. */
void gfx_upload_sub_bg_palette_begin(void) {
    s32 disable_sub_bg_palette_banks(void);
    extern M2C_UNK gfx_tex_upload_state;
    s32 bankMask;

    bankMask = disable_sub_bg_palette_banks();
    M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_SUB_BG_PALETTE_BANK_MASK) = bankMask;
}

/* Upload a chunk of the sub engine's BG palette: copy byteCount bytes from src into
 * VRAM at GFX_SUB_BG_PALETTE_VRAM_BASE plus vramOffset, via hardware word DMA when a
 * channel is configured and a CPU word copy otherwise.
 * NOTE (same execution): gfx_upload_main_bg_palette and gfx_upload_vram_c share this
 * exact DMA-or-CopyWords body; they differ only in where the destination base comes from. */
void gfx_upload_sub_bg_palette(M2C_UNK src, s32 vramOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_words_async(s32, M2C_UNK, s32, u32, s32, s32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    if (gfx_upload_dma_channel != -1) {
        gfx_dma_copy_words_async(gfx_upload_dma_channel, src, vramOffset + GFX_SUB_BG_PALETTE_VRAM_BASE, byteCount, 0, 0);
        return;
    }
    CopyWords(src, vramOffset + GFX_SUB_BG_PALETTE_VRAM_BASE, byteCount);
}

/* Finish the indirect sub-engine BG-palette upload: reset the DMA channel if one
 * is in use, restore the saved sub-BG-palette VRAM-bank mask with
 * setVramBanksSubBgPalette, and clear that saved mask from the upload state.
 * NOTE (same execution): gfx_upload_main_bg_palette_end and gfx_upload_vram_c_end
 * run the same reset/restore/clear skeleton; they differ only in which state field
 * holds the saved bank mask and whether a destination base is also cleared. */
void gfx_upload_sub_bg_palette_end(void) {
    int gx_dma_channel_reset();
    void setVramBanksSubBgPalette(s32);
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gfx_tex_upload_state;
    if (gfx_upload_dma_channel != -1) {
        gx_dma_channel_reset(gfx_upload_dma_channel);
    }
    setVramBanksSubBgPalette(M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_SUB_BG_PALETTE_BANK_MASK));
    M2C_FIELD(&gfx_tex_upload_state, s32 *, GFX_SUB_BG_PALETTE_BANK_MASK) = 0;
}

/* Consume the pending VRAM bank/mode selector and apply its layout row: three
 * 4-KiB page counts become byte bases/lengths in the texture-region descriptor,
 * with the selector cached in GFX_VRAM_REGION_A_BANK.
 * NOTE (same execution): gfx_upload_vram_c_begin uses the sibling table/helper in
 * exactly the same way (one row -> bank/region fields), with a different table. */
void gfx_vram_regions_configure(void) {
    s32 take_pending_vram_region_config(void);
    extern const u16 g_vram_region_layout_table[][3];
    extern s32 gfx_vram_regions;
    s32 index = take_pending_vram_region_config();
    u16 linearPage = g_vram_region_layout_table[index][GFX_VRAM_LAYOUT_LINEAR_PAGE];
    u16 ringPage = g_vram_region_layout_table[index][GFX_VRAM_LAYOUT_RING_PAGE];
    u16 ringPages = g_vram_region_layout_table[index][GFX_VRAM_LAYOUT_RING_PAGES];
    *((s32 *) (((char *) (&gfx_vram_regions)) + GFX_VRAM_REGION_A_BANK)) = index;
    *((s32 *) (((char *) (&gfx_vram_regions)) + GFX_VRAM_LINEAR_BASE)) = linearPage << GFX_VRAM_PAGE_SHIFT;
    *((s32 *) (((char *) (&gfx_vram_regions)) + GFX_VRAM_RING_BASE)) = ringPage << GFX_VRAM_PAGE_SHIFT;
    *((s32 *) (((char *) (&gfx_vram_regions)) + GFX_VRAM_RING_SIZE)) = ringPages << GFX_VRAM_PAGE_SHIFT;
}

/* Copy byteCount bytes of VRAM starting at vramOffset into dst, honouring the
   configured texture ring: a request crossing the ring's end is split into a linear
   chunk from the descriptor's +4 base and a wrapped chunk from the +24 ring base.
   A hardware word DMA is used when gfx_upload_dma_channel is enabled, else a CPU word copy.
   NOTE (same execution): no other function does this ring-wrap split; the DMA-vs-
   CopyWords tail is shared with the sibling helpers in this unit (gfx_upload_direct_sub_bg1_tiles
   etc.).  The DMA submitters gfx_dma_copy_words (busy-wait) and gfx_dma_copy_words_async (callback,
   passed NULL here) perform the same word-DMA copy. */
void GFX_UploadToRing(M2C_UNK dst, u32 vramOffset, u32 byteCount) {
 M2C_UNK gfx_dma_copy_words(s32, M2C_UNK, s32, u32);
 M2C_UNK gfx_dma_copy_words_async(s32, M2C_UNK, s32, u32, s32, s32);
 M2C_UNK CopyWords(M2C_UNK, s32, u32);
 extern s32 gfx_upload_dma_channel;
 extern M2C_UNK gfx_vram_regions;
 s32 ringBase;
 u32 ringSpace;
 s32 srcAddr;
 s32 linearBase;
 ringBase=M2C_FIELD(&gfx_vram_regions,s32 *,GFX_VRAM_RING_BASE);
 if (ringBase==0) srcAddr=M2C_FIELD(&gfx_vram_regions,s32 *,GFX_VRAM_LINEAR_BASE)+vramOffset;
 else {
 ringSpace=M2C_FIELD(&gfx_vram_regions,u32 *,GFX_VRAM_RING_SIZE);
 if(vramOffset+byteCount<ringSpace) srcAddr=M2C_FIELD(&gfx_vram_regions,s32 *,GFX_VRAM_LINEAR_BASE)+vramOffset;
 else if(vramOffset>=ringSpace) srcAddr=ringBase+vramOffset-ringSpace;
 else {
 ringSpace-=vramOffset;
 linearBase=M2C_FIELD(&gfx_vram_regions,s32 *,GFX_VRAM_LINEAR_BASE);
 if(gfx_upload_dma_channel!=-1 && ringSpace>48U) gfx_dma_copy_words(gfx_upload_dma_channel,dst,linearBase+vramOffset,ringSpace);
 else CopyWords(dst,linearBase+vramOffset,ringSpace);
 if(gfx_upload_dma_channel!=-1) {gfx_dma_copy_words_async(gfx_upload_dma_channel,dst+ringSpace,ringBase,byteCount-ringSpace,0,0);return;}
 CopyWords(dst+ringSpace,ringBase,byteCount-ringSpace);return;
 }
 }
 if(gfx_upload_dma_channel!=-1) {gfx_dma_copy_words_async(gfx_upload_dma_channel,dst,srcAddr,byteCount,0,0);return;}
 CopyWords(dst,srcAddr,byteCount);
}

/* Reset the texture-upload DMA channel and the VRAM A-D banks, then clear the
 * linear and ring texture-region descriptors. NOTE (same execution): the
 * DMA-reset skeleton is shared with gfx_upload_vram_c_end,
 * gfx_upload_main_bg_palette_end and gfx_upload_sub_bg_palette_end, which
 * release a different bank set and clear different region fields. */
void gfx_upload_reset(void) {
    M2C_UNK setVramBanksAtoD(s32);
    M2C_UNK gx_dma_channel_reset();
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gfx_vram_regions;
    if (gfx_upload_dma_channel != -1) {
        gx_dma_channel_reset(gfx_upload_dma_channel);
    }
    setVramBanksAtoD(M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_REGION_A_BANK));
    M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_RING_SIZE) = 0;
    M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_RING_BASE) = 0;
    M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_LINEAR_BASE) = 0;
    M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_REGION_A_BANK) = 0;
}

s32 take_pending_vram_c_region_config(void);
/* Begin the indirect VRAM-C texture upload: consume the pending E/F/G bank/mode
 * mask, cache it in the region descriptor's config field and resolve the matching
 * 4-KiB page from g_vram_c_region_base_pages as the descriptor's destination base.
 * NOTE (same execution): gfx_vram_regions_configure fills the descriptor the same
 * way from its layout table; gfx_upload_main_bg_palette_begin and
 * gfx_upload_sub_bg_palette_begin are the other begin helpers with this shape. */
void gfx_upload_vram_c_begin(void)
{
  s32 take_pending_vram_c_region_config(void);
  extern s32 gfx_vram_regions;
  extern const u16 g_vram_c_region_base_pages[];
  s32 bankMask;
  s32 row;
  u16 basePage;
  bankMask = take_pending_vram_c_region_config();
  row = bankMask >> 4;
  *((s32 *) (((char *) (&gfx_vram_regions)) + GFX_VRAM_REGION_B_VALUE)) = bankMask;
  basePage = g_vram_c_region_base_pages[row];
  *((s32 *) (((char *) (&gfx_vram_regions)) + GFX_VRAM_REGION_B_BASE)) = basePage << GFX_VRAM_PAGE_SHIFT;
}

/* Upload a chunk of VRAM C: copy byteCount bytes from src into the VRAM C region base
 * (gfx_vram_regions +GFX_VRAM_REGION_B_BASE) plus vramOffset, via hardware word DMA when
 * a channel is configured and a CPU word copy otherwise.
 * NOTE (same execution): gfx_upload_main_bg_palette and gfx_upload_sub_bg_palette share this
 * exact DMA-or-CopyWords body; they differ only in where the destination base comes from. */
void gfx_upload_vram_c(M2C_UNK src, s32 vramOffset, u32 byteCount) {
    M2C_UNK gfx_dma_copy_words_async(s32, M2C_UNK, s32, u32, s32, s32);
    M2C_UNK CopyWords(M2C_UNK, s32, u32);
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gfx_vram_regions;
    s32 vramBase;

    vramBase = M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_REGION_B_BASE);
    if (gfx_upload_dma_channel != -1) {
        gfx_dma_copy_words_async(gfx_upload_dma_channel, src, vramBase + vramOffset, byteCount, 0, 0);
        return;
    }
    CopyWords(src, vramBase + vramOffset, byteCount);
}

/* Finish a VRAM C upload: reset the upload DMA channel if one was used, restore
 * banks E-G from the cached second-region bank mask, then clear that mask and the
 * second-region base in gfx_vram_regions.
 * NOTE (same execution): gfx_upload_reset, gfx_upload_main_bg_palette_end and
 * gfx_upload_sub_bg_palette_end run this same reset/restore/clear skeleton; they
 * release different bank sets and clear different region fields. */
void gfx_upload_vram_c_end(void) {
    M2C_UNK setVramBanksEtoG(s32);
    M2C_UNK gx_dma_channel_reset();
    extern s32 gfx_upload_dma_channel;
    extern M2C_UNK gfx_vram_regions;
    if (gfx_upload_dma_channel != -1) {
        gx_dma_channel_reset(gfx_upload_dma_channel);
    }
    setVramBanksEtoG(M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_REGION_B_VALUE));
    M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_REGION_B_VALUE) = 0;
    M2C_FIELD(&gfx_vram_regions, s32 *, GFX_VRAM_REGION_B_BASE) = 0;
}

void gx_fifo_send_48b(const Block12 *src, Block12 *dst) {
    *dst = *src++;
    *dst = *src++;
    *dst = *src++;
    *dst = *src++;
}

void gx_fifo_copy_16_words(const void *src, void *dst) {
    __builtin_memcpy(dst, src, 64);
}

#pragma scheduling off
/* OS_WaitIrq-style wait: with IRQs disabled, optionally clear the pending bits in
 * irqFlags at g_irq_vectors[OS_IRQ_FLAGS_OFF], restore IRQs, then sleep on the IRQ
 * wait queue until any of those bits is set again.
 * NOTE (same execution): no byte-identical twin is known; the sibling IRQ-wait
 * helpers func_0210d4d8/func_0210d5f8/func_0210d680 use the same
 * disable/clear/restore/poll idiom with different work while waiting. */
void wait_for_irq_flags(s32 waitClear, u32 irqFlags)
{
  u32 fs_irq_disable(void);
  void fs_irq_restore(u32);
  void fs_thread_wait(M2C_UNK);
  extern M2C_UNK g_irq_vectors;
  extern M2C_UNK g_irq_wait_queue;
  u32 irqState = fs_irq_disable();
  char *base;
  M2C_UNK waitQueue;
  if (waitClear)
  {
    *((u32 *) (((s8 *) (&g_irq_vectors)) + OS_IRQ_FLAGS_OFF)) &= ~irqFlags;
  }
  fs_irq_restore(irqState);
  base = (char *) (&g_irq_vectors);
  if (!(irqFlags & (*((u32 *) (base + OS_IRQ_FLAGS_OFF)))))
  {
    volatile u32 *eventFlags = (volatile u32 *) (base + OS_IRQ_FLAGS_OFF);
    waitQueue = (M2C_UNK) (&g_irq_wait_queue);
    do
    {
      fs_thread_wait(waitQueue);
    }
    while (!(irqFlags & (*eventFlags)));
  }
}
#pragma scheduling on
/* Dummy IRQ handler: does nothing. The default callback for an IRQ line with no
 * real request handler installed. NOTE (same execution): an empty stub like
 * hud_graphic_object_finish_noop/hud_graphic_object_teardown_noop; all actual
 * IRQ work is in irq_dispatch_descriptor. */
void irq_dummy_handler(void) {
}

/* Service one redirected IRQ descriptor: look up its hardware line, invoke the
   installed one-shot callback with its stored argument, mark the line's event
   flag serviced, and mask the line when no events remain.
   NOTE (same execution): the fixed-index thunks irq_dispatch_descriptor_0_thunk..irq_dispatch_descriptor_7 are
   this same body with arg0 hard-wired to 0..7 - they are the vectors that call
   it.  gfx_dma_register_callback / timer_irq_handler_slot_set write the records read here. */
void irq_dispatch_descriptor(s32 descIndex) {
    M2C_UNK irq_disable_lines(u32);
    extern M2C_UNK g_irq_handler_table;
    extern M2C_UNK g_irq_desc_event_flags;
    extern M2C_UNK g_irq_desc_handler_args;
    extern M2C_UNK g_irq_desc_line_numbers;
    extern M2C_UNK g_irq_vectors;
    s32 *eventFlagPtr;
    s32 handler;
    u32 lineMask;
    s32 events;
    u32 flags;

    lineMask = 1 << M2C_FIELD(&g_irq_desc_line_numbers, u16 *, descIndex * 2);
    handler = M2C_FIELD(&g_irq_handler_table, s32 *, descIndex * OS_IRQ_DESC_STRIDE);
    M2C_FIELD(&g_irq_handler_table, s32 *, descIndex * OS_IRQ_DESC_STRIDE) = 0;
    if (handler != 0) {
        ((void (*)(s32))handler)(M2C_FIELD(&g_irq_desc_handler_args, s32 *, descIndex * OS_IRQ_DESC_STRIDE));
    }
    eventFlagPtr = (s32 *)((u8 *)&g_irq_desc_event_flags + descIndex * OS_IRQ_DESC_STRIDE);
    flags = M2C_FIELD(&g_irq_vectors, u32 *, OS_IRQ_FLAGS_OFF);
    flags |= lineMask;
    events = *eventFlagPtr;
    M2C_FIELD(&g_irq_vectors, u32 *, OS_IRQ_FLAGS_OFF) = flags;
    if (events != 0) {
        return;
    }
    irq_disable_lines(lineMask);
}

/* IRQ line 8 (DMA0) vector: the hardware enters here and this thunk services the
 * line's redirected handler record by dispatching descriptor 0.
 * NOTE (same execution): the seven sibling thunks func_0210d570..func_0210d5d0
 * are byte-identical, differing only in the hard-wired descriptor index. */
void irq_dispatch_descriptor_0_thunk(void) {
    void irq_dispatch_descriptor(s32);
    irq_dispatch_descriptor(OS_IRQ_DESC_DMA0_INDEX);
}

/* Fixed-index IRQ vector thunk: service redirected descriptor 1 by calling
 * irq_dispatch_descriptor with its index hard-wired to 1.
 * NOTE (same execution): func_0210d560 and func_0210d580..irq_dispatch_descriptor_7 are
 * this same one-line thunk, hard-wired to descriptors 0 and 2..7 respectively. */
void irq_dispatch_descriptor_1(void) {
    irq_dispatch_descriptor(1);
}

/* Fixed-index IRQ vector thunk: service redirected descriptor 2 (DMA2 line)
 * by calling irq_dispatch_descriptor with its index hard-wired to 2.
 * NOTE (same execution): the other fixed-index thunks in this file are this
 * same one-line call, each hard-wired to a different descriptor (0, 1, 3..7). */
void irq_dispatch_descriptor_2(void) {
    irq_dispatch_descriptor(2);
}

/* Vector thunk for IRQ descriptor 3: acknowledge and service the callback installed
 * for that descriptor by handing the hard-wired index 3 to irq_dispatch_descriptor.
 * NOTE (same execution): the sibling thunks func_0210d560..irq_dispatch_descriptor_7 run this
 * same one-call body with index 0, 1, 2, 4, 5, 6 or 7 hard-wired instead. */
void irq_dispatch_descriptor_3(void) {
    irq_dispatch_descriptor(3);
}

/* Vector thunk for IRQ descriptor 4: acknowledge and service the callback installed
 * for that descriptor by handing the hard-wired index 4 to irq_dispatch_descriptor.
 * NOTE (same execution): irq_dispatch_descriptor_3 and the other fixed-index thunks
 * func_0210d560..func_0210d5d0 run this same one-call body with a different index. */
void irq_dispatch_descriptor_4(void) {
    irq_dispatch_descriptor(4);
}

/* Timer 1 (IRQ line 4) vector thunk: hand the hard-wired redirected descriptor
 * index 5 to irq_dispatch_descriptor, which invokes its one-shot callback and
 * masks the line when no events remain.
 * NOTE (same execution): all eight fixed-index thunks 0..7 are this same
 * one-call body, differing only in the descriptor index they pass. */
void irq_dispatch_descriptor_5(void) {
    irq_dispatch_descriptor(OS_IRQ_DESC_TIMER1_INDEX);
}

/* Fixed-index IRQ vector thunk: service redirected descriptor 6 (hardware line 5,
 * timer 2) by calling irq_dispatch_descriptor with that index.
 * NOTE (same execution): the sibling thunks irq_dispatch_descriptor_0_thunk and
 * irq_dispatch_descriptor_1.._5, _7 are this same one-call body with a different
 * hard-wired descriptor index. */
void irq_dispatch_descriptor_6(void) {
    irq_dispatch_descriptor(OS_IRQ_DESC_TIMER2_INDEX);
}

/* IRQ vector thunk for redirected descriptor 7 (hardware line 6 / Timer3): service
 * the one-shot callback installed for that descriptor by handing the hard-wired
 * index 7 to irq_dispatch_descriptor.
 * NOTE (same execution): the sibling thunks irq_dispatch_descriptor_0_thunk,
 * irq_dispatch_descriptor_1, irq_dispatch_dma2 and irq_dispatch_descriptor_3 run
 * this same one-call body with indices 0, 1, 2 and 3 hard-wired instead; the
 * remaining thunks hard-wire 4, 5 and 6. */
void irq_dispatch_descriptor_7(void) {
    irq_dispatch_descriptor(7);
}

void irq_wait_queue_reset(void) {
    extern M2C_UNK g_irq_wait_queue;

    /* Empty the IRQ thread wait queue during one-time subsystem setup by clearing
     * its tail and head pointers.
     * NOTE (same execution): sound_env_state_reset and sound_alloc_tracker_reset
     * clear their subsystem state the same way; func_01ff8068 (itcm) walks and
     * then clears these very same two queue pointers on IRQ wakeup. */
    M2C_FIELD(&g_irq_wait_queue, s32 *, IRQ_WAIT_QUEUE_TAIL) = 0;
    M2C_FIELD(&g_irq_wait_queue, s32 *, IRQ_WAIT_QUEUE_HEAD) = 0;
}

#pragma push
#pragma opt_strength_reduction off
/* Installs `handler` on every IRQ line whose bit is set in irqLineMask.  Lines
 * 3-6 and 8-11 are redirected into 12-byte g_irq_handler_table descriptors
 * (handler, event flags, argument); every other line is written straight into
 * the DTCM vector array.
 * NOTE (same execution): get_irq_handler applies the identical line-range to
 * descriptor-index mapping, but reads those records instead of writing them. */
void install_irq_handlers(u32 irqLineMask, s32 handler) {
    extern M2C_UNK g_irq_handler_table;
    extern M2C_UNK g_irq_vectors;
    s32 line;
    s32 *ptr;

    for (line = 0; line < OS_IRQ_LINE_COUNT; line++, irqLineMask >>= 1) {
        if ((irqLineMask & 1) != 0) {
            ptr = 0;
            if (line >= OS_IRQ_DESC_RANGE_B_LO && line <= OS_IRQ_DESC_RANGE_B_HI) {
                ptr = (s32 *)((line - OS_IRQ_DESC_RANGE_B_LO) * OS_IRQ_DESC_STRIDE + (s8 *)&g_irq_handler_table);
            } else if (line >= OS_IRQ_DESC_RANGE_A_LO && line <= OS_IRQ_DESC_RANGE_A_HI) {
                ptr = (s32 *)((line + 1) * OS_IRQ_DESC_STRIDE + (s8 *)&g_irq_handler_table);
            } else {
                M2C_FIELD(&g_irq_vectors, s32 *, line * 4) = handler;
            }
            if (ptr != 0) {
                ptr[2] = 0;
                ptr[1] = 1;
                ptr[0] = handler;
            }
        }
    }
}

/* Return the installed handler for the first IRQ line set in irqMask, reading it
   from the DTCM vector array or the redirected main-RAM descriptor records; zero
   when none of the 22 lines is set.
   NOTE (same execution): install_irq_handlers applies the identical line-range to
   descriptor-index mapping, but writes those records instead of reading them. */
s32 get_irq_handler(u32 irqMask) {
    extern s32 g_irq_handler_table;
    extern s32 g_irq_vectors;
    s32 line = 0;
    s32 *vector = &g_irq_vectors;

    while (1) {
        if (irqMask & 1) {
            if (line >= OS_IRQ_DESC_RANGE_B_LO && line <= OS_IRQ_DESC_RANGE_B_HI) {
                return *(s32 *)((u8 *)&g_irq_handler_table + (line - OS_IRQ_DESC_RANGE_B_LO) * OS_IRQ_DESC_STRIDE);
            }
            if (line >= OS_IRQ_DESC_RANGE_A_LO && line <= OS_IRQ_DESC_RANGE_A_HI) {
                return *(s32 *)((u8 *)&g_irq_handler_table + (line + 1) * OS_IRQ_DESC_STRIDE);
            }
            return *vector;
        }
        line++;
        irqMask >>= 1;
        vector++;
        if (line >= OS_IRQ_LINE_COUNT) {
            break;
        }
    }
    return 0;
}

/* Install a GX DMA channel's completion callback into its 12-byte IRQ
 * descriptor: store the handler and its argument, then acknowledge the
 * channel's IRQ line and save the surviving event flags in the descriptor.
 * NOTE (same execution): timer_irq_handler_slot_set fills the same three-field
 * descriptor for a different table; irq_dispatch_descriptor reads the records
 * written here. */
void gfx_dma_register_callback(s32 dmaChannel, s32 callback, s32 callbackArg) {
    s32 acknowledge_irq_flags(s32);
    extern s32 g_irq_handler_table;
    extern s32 g_irq_desc_event_flags;
    extern s32 g_irq_desc_handler_args;
    s32 descOffset;
    s32 lineMask;
    volatile s32 *handlerSlot;
    volatile s32 *argSlot;

    descOffset = dmaChannel * OS_IRQ_DESC_STRIDE;
    lineMask = 1 << (dmaChannel + OS_IRQ_DESC_RANGE_B_LO);
    handlerSlot = (volatile s32 *)((u8 *)&g_irq_handler_table + descOffset);
    *handlerSlot = callback;
    argSlot = (volatile s32 *)((u8 *)&g_irq_desc_handler_args + descOffset);
    *argSlot = callbackArg;
    *(s32 *)((u8 *)&g_irq_desc_event_flags + descOffset) = acknowledge_irq_flags(lineMask) & lineMask;
}

/* Install `handler` (with `handlerArg`) in timer IRQ slot `timerIndex` of
 * g_timer_irq_handlers, acknowledge that timer's IRQ line (3 + timerIndex), then
 * mark the slot's event flags active so the dispatcher will service it.
 * NOTE (same execution): no byte-identical twin exists. gfx_dma_register_callback
 * fills an analogous IrqHandlerDesc but for a DMA line and masks the returned
 * event flags with the line mask. */
void timer_irq_handler_slot_set(s32 timerIndex, s32 handler, s32 handlerArg) {
    s32 acknowledge_irq_flags(s32);
    extern IrqHandlerDesc g_timer_irq_handlers[];
    s32 descIndex;

    descIndex = timerIndex;
    g_timer_irq_handlers[descIndex].handler = handler;
    g_timer_irq_handlers[descIndex].arg = handlerArg;
    acknowledge_irq_flags(1 << (timerIndex + OS_IRQ_DESC_RANGE_A_LO));
    g_timer_irq_handlers[descIndex].events = 1;
}

#pragma pop

/* Replace the IRQ enable mask (IE at 0x04000210) with `mask` while IME is off, returning
 * the old mask; the dummy IME read flushes the IE write before interrupts are re-enabled.
 * NOTE (same execution): clear_irq_flags runs the same IME-off / register-write /
 * IME-restore skeleton, differing only in the word written (IF at +12, not IE at +8). */
s32 irq_set_enable_mask(s32 mask) {
    u16 savedIme;
    s32 oldMask;

    savedIme = *(volatile u16 *)IME_REG;
    *(volatile u16 *)IME_REG = 0;
    oldMask = *(volatile s32 *)IRQ_ENABLE_REG;
    *(volatile s32 *)IRQ_ENABLE_REG = mask;
    (void)*(volatile u16 *)IME_REG;
    *(volatile u16 *)IME_REG = savedIme;
    return oldMask;
}

/* Acknowledges the IRQ lines in irqMask (IF is write-1-to-clear) with interrupts
 * briefly disabled, returning the pending IF word as it was before the ack. The
 * dummy IME read flushes the IF write before interrupts are re-enabled.
 * NOTE (same execution): no byte-identical twin; irq_set_enable_mask uses the same
 * IME/IF shape but overwrites IF with its mask instead of OR-ing it in. */
s32 acknowledge_irq_flags(s32 irqMask) {
    u16 savedIme;
    s32 pendingFlags;

    savedIme = *(volatile u16 *)IME_REG;
    *(volatile u16 *)IME_REG = 0;
    pendingFlags = *(volatile s32 *)IF_REG;
    *(volatile s32 *)IF_REG = pendingFlags | irqMask;
    (void)*(volatile u16 *)IME_REG;
    *(volatile u16 *)IME_REG = savedIme;
    return pendingFlags;
}

/* Clears the IRQ lines named by `lineMask` in IE (0x04000210) and returns the
 * previous IE mask; IME is held at 0 for the whole update so the dispatcher
 * cannot observe a partial change.
 * NOTE (same execution): acknowledge_irq_flags, clear_irq_flags and irq_set_enable_mask
 * use the same IME-off / IE-or-IF update / IME-restore bracket; only the register
 * updated and the bit operation differ. */
s32 irq_disable_lines(u32 lineMask) {
    volatile u16 *ime = (volatile u16 *)IME_REG;
    u16 oldIme;
    s32 oldEnableMask;

    oldIme = *ime;
    *ime = 0;
    oldEnableMask = *(volatile s32 *)((u8 *)ime + IRQ_ENABLE_OFF);
    *(volatile s32 *)((u8 *)ime + IRQ_ENABLE_OFF) = oldEnableMask & ~lineMask;
    lineMask = *ime;
    *ime = oldIme;
    return oldEnableMask;
}

/* Clear the pending IRQ lines named by `flagMask` in IF (write-1-to-clear) while IME
 * is held at 0, then restore IME and return the previous IF word.
 * NOTE (same execution): irq_set_enable_mask is a byte-identical sibling with this same
 * IME-off / IF-overwrite / IME-restore bracket; acknowledge_irq_flags and
 * irq_disable_lines share the bracket but OR into IF and update IE respectively. */
s32 clear_irq_flags(s32 flagMask) {
    volatile u16 *ime = (volatile u16 *)IME_REG;
    u16 savedIme;
    s32 oldFlags;

    savedIme = *ime;
    *ime = 0;
    oldFlags = *(volatile s32 *)((u8 *)ime + IRQ_FLAGS_OFF);
    *(volatile s32 *)((u8 *)ime + IRQ_FLAGS_OFF) = flagMask;
    flagMask = *ime;
    *ime = savedIme;
    return oldFlags;
}

/* Write the two guard words that bracket the FS work arena at the top of DTCM:
 * the end guard just below the arena top (base + 16256 - 4) and the start guard
 * at the arena bottom (base + 16256 - 2048).
 * NOTE (same execution): the same guard-word pair is written by fs_scheduler_init
 * and fs_sublist_init when they lay out an arena or a worker stack. */
void fs_heap_guards_init(void) {
    extern M2C_UNK g_irq_vectors;
    extern char data_00000800[];
    u8 *dtcmBase = (u8 *)&g_irq_vectors;

    *(u32 *)(dtcmBase + (FS_HEAP_TAIL_SIZE - 4)) = FS_HEAP_GUARD_END;
    *(u32 *)((dtcmBase + FS_HEAP_TAIL_SIZE) - (u32)data_00000800) = FS_HEAP_GUARD_START;
}

/* Execution-identical to the target: the only remaining diff is the order of two
   independent prologue stores (data_0216623c=1 vs *(s32*)0x027FFFF0=0), which
   MWCC schedules differently from C and cannot be steered. */
#pragma scheduling off
void func_0210d888(void) {
    void fs_irq_lock_acquire_wait_no_fiq(M2C_UNK, M2C_UNK, M2C_UNK);
    void fs_irq_lock_release_no_fiq(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK func_02110510(M2C_UNK, void *, M2C_UNK);
    void WaitByLoop(s32);
    extern M2C_UNK data_0216623c;
    s32 var_r4;
    u16 *lp;
    void *ptr;
    volatile u16 *reg;

    if (data_0216623c != 0) {
        return;
    }
    *(s32 *)0x027FFFF0 = 0;
    data_0216623c = 1;
    fs_irq_lock_acquire_wait_no_fiq(126, 0x027FFFF0, 0);
    lp = (u16 *)0x027FFFF0;
    while (lp[3] != 0) {
        var_r4 = 1024;
        WaitByLoop(var_r4);
    }
    ptr = (void *)0x027FFFB0;
    *(s32 *)ptr = -1;
    *(s32 *)((u8 *)ptr + 4) = (s32)0xFFFF0000;
    func_02110510(0, (u8 *)ptr + 16, 40);
    reg = (volatile u16 *)0x04000204;
    *reg |= 2048;
    *reg |= 128;
    fs_irq_lock_release_no_fiq(126, 0x027FFFF0, 0);
    fs_irq_lock_acquire_wait_no_fiq(127, 0x027FFFF0, 0);
}
s32 fs_irq_lock_acquire_wait(M2C_UNK newOwner, M2C_UNK lock, M2C_UNK onAcquire, M2C_UNK maskFiq) {
    s32 fs_irq_lock_acquire(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void WaitByLoop(s32);
    /* Take an IRQ-managed lock, yielding with WaitByLoop(1024) and retrying while
     * it is still held; return once the acquire reports success (previous state
     * <= 0). Same execution as card_lock_acquire_wait on a different lock. */
    s32 prevState = fs_irq_lock_acquire(newOwner, lock, onAcquire, maskFiq);
    if (prevState <= 0) return prevState;
    do {
        WaitByLoop(1024);
        prevState = fs_irq_lock_acquire(newOwner, lock, onAcquire, maskFiq);
    } while (prevState > 0);
    return prevState;
}

void fs_irq_lock_acquire_wait_no_fiq(M2C_UNK newOwner, M2C_UNK lock, M2C_UNK onAcquire) {
    M2C_UNK fs_irq_lock_acquire_wait(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    /* Take an IRQ-managed lock via fs_irq_lock_acquire_wait with maskFiq = 0: mask
     * IRQs only and leave FIQ enabled.  Forward the owner id, lock record and
     * optional onAcquire callback unchanged.
     * NOTE (same execution): fs_irq_lock_release_no_fiq is the identical tail-call
     * wrapper that forwards to fs_irq_lock_release with maskFiq = 0; only the
     * callee differs. */
    fs_irq_lock_acquire_wait(newOwner, lock, onAcquire, 0);
}

/* Release an interrupt-managed lock record: verify the caller's owner id at +4
 * matches, then with interrupts masked clear the owner id, run the optional
 * onRelease callback, zero the atomic state word at +0, and restore interrupts.
 * maskFiq selects FIQ masking (both I and F bits) instead of plain IRQ masking.
 * Returns FS_IRQ_LOCK_NOT_OWNER if the id does not match, 0 on success.
 * NOTE (same execution): fs_irq_lock_acquire is the acquire counterpart and shares
 * this function's FIQ-vs-IRQ mask/restore skeleton and optional callback; it
 * sets the owner id where this release helper clears it. */
/* Releases an IRQ-managed lock: if the caller still owns it, clear the owner id
 * and swap word with interrupts masked, optionally invoking a callback in between;
 * returns -2 when the owner id does not match.  The lock record is described in
 * common.h (FS_IRQ_LOCK_*).
 * NOTE (same execution): the interrupt mask/restore bracket is the same one used
 * by the acquisition counterpart fs_irq_lock_acquire; no byte-identical twin exists. */
M2C_UNK fs_irq_lock_release(M2C_UNK expectedOwner, M2C_UNK lock, M2C_UNK onRelease, M2C_UNK maskFiq) {
    void *irq_cookie;

    if (expectedOwner != *(u16 *)((u8 *)lock + FS_IRQ_LOCK_OWNER_OFF)) {
        return (M2C_UNK)FS_IRQ_LOCK_NOT_OWNER;
    }
    if (maskFiq != 0) {
        irq_cookie = (void *)irq_fiq_disable();
    } else {
        irq_cookie = (void *)fs_irq_disable();
    }
    *(u16 *)((u8 *)lock + FS_IRQ_LOCK_OWNER_OFF) = 0;
    if (onRelease != 0) {
        ((void (*)(void))onRelease)();
    }
    *(s32 *)((u8 *)lock + FS_IRQ_LOCK_STATE_OFF) = 0;
    if (maskFiq != 0) {
        irq_fiq_restore(irq_cookie);
    } else {
        fs_irq_restore(irq_cookie);
    }
    return 0;
}

void fs_irq_lock_release_no_fiq(M2C_UNK expectedOwner, M2C_UNK lock, M2C_UNK onRelease) {
    M2C_UNK fs_irq_lock_release(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    /* Release an IRQ-managed lock via fs_irq_lock_release with maskFiq = 0: mask
     * IRQs only and leave FIQ enabled.  Forward the expected owner id, lock record
     * and optional onRelease callback unchanged.
     * NOTE (same execution): fs_irq_lock_acquire_wait_no_fiq is the identical
     * tail-call wrapper that forwards to fs_irq_lock_acquire_wait with maskFiq = 0;
     * only the callee differs. */
    fs_irq_lock_release(expectedOwner, lock, onRelease, 0);
}

/* Acquire an interrupt-managed lock: with interrupts masked, atomically swap newOwner
 * into the lock's state word; on a successful (previous value zero) acquire, run the
 * optional onAcquire callback and record newOwner in the owner field.  maskFiq selects
 * FIQ masking (both I and F bits) instead of plain IRQ masking; returns the previous
 * state word (zero on success).
 * NOTE (same execution): fs_irq_lock_release is the counterpart and shares this exact
 * FIQ-vs-IRQ mask/restore bracket and optional callback; it clears the owner id where
 * this sets it. */
M2C_UNK fs_irq_lock_acquire(M2C_UNK newOwner, M2C_UNK lock, M2C_UNK onAcquire, M2C_UNK maskFiq) {
    s32 fs_irq_lock_swap(M2C_UNK, M2C_UNK);
    void *irqCookie;
    s32 oldState;

    if (maskFiq != 0) {
        irqCookie = (void *)irq_fiq_disable();
    } else {
        irqCookie = (void *)fs_irq_disable();
    }
    oldState = fs_irq_lock_swap(newOwner, lock);
    if (oldState == 0) {
        if (onAcquire != 0) {
            ((void (*)(void))onAcquire)();
        }
        *(u16 *)((u8 *)lock + FS_IRQ_LOCK_OWNER_OFF) = (u16)newOwner;
    }
    if (maskFiq != 0) {
        irq_fiq_restore(irqCookie);
    } else {
        fs_irq_restore(irqCookie);
    }
    return (M2C_UNK)oldState;
}

/* Release the shared FS/card lock with IRQ and FIQ masked, restoring the
 * EXMEMCNT card-slot ownership bit through the release callback.
 * NOTE (same execution): card_lock_acquire_attempt is the identical
 * fs_irq_lock_* wrapper - only the helper and the matching EXMEMCNT
 * callback differ. */
void card_lock_release_attempt(M2C_UNK lockId) {
    M2C_UNK fs_irq_lock_release(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void card_lock_release_exmem_callback(void);
    fs_irq_lock_release(lockId, (M2C_UNK)FS_CARD_LOCK_ADDR, (M2C_UNK)(s32)card_lock_release_exmem_callback, (M2C_UNK)FS_IRQ_LOCK_MASK_FIQ);
}

#pragma push
#pragma long_calls on
extern void card_lock_release_attempt(s32);
#pragma push
#pragma long_calls on
void card_lock_release_attempt_thunk(s32 arg0) {
    void (*fp)(s32) = (void (*)(s32))card_lock_release_attempt;
    fp(arg0);
}
#pragma long_calls off
#pragma pop
/* Try to take the shared FS/card lock for `lockId` with FIQs masked.  The onAcquire
 * callback clears EXMEMCNT's card-slot ownership bit while the lock is held.
 * NOTE (same execution): card_lock_release_attempt is the release counterpart and runs this
 * same body with fs_irq_lock_release in place of fs_irq_lock_acquire. */
void card_lock_acquire_attempt(M2C_UNK lockId) {
    M2C_UNK fs_irq_lock_acquire(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    void card_lock_acquire_exmem_callback(void);
    fs_irq_lock_acquire(lockId, (M2C_UNK)FS_CARD_LOCK_ADDR, (M2C_UNK)(s32)card_lock_acquire_exmem_callback, (M2C_UNK)FS_IRQ_LOCK_MASK_FIQ);
}

/* Clear the EXMEMCNT card-slot ownership bit while the shared FS/card lock is held.
 * NOTE (same execution): card_lock_release_exmem_callback performs the same
 * EXMEMCNT read-modify-write with a set instead of clear, undoing this callback
 * when the lock is released. */
void card_lock_acquire_exmem_callback(void) {
    *(u16 *)REG_EXMEMCNT &= ~EXMEMCNT_CARD_LOCK_BIT;
}

/* Restore the EXMEMCNT card-slot ownership bit when the shared FS/card lock is
 * released, undoing the acquire callback.
 * NOTE (same execution): card_lock_acquire_exmem_callback runs this same
 * EXMEMCNT read-modify-write with the bit cleared instead of set. */
void card_lock_release_exmem_callback(void) {
    *(u16 *)REG_EXMEMCNT |= EXMEMCNT_CARD_LOCK_BIT;
}

/* Acquire the auxiliary IRQ-managed FS lock (FS_AUX_LOCK_ADDR) for `lockId`,
 * waiting with WaitByLoop until it becomes free; the callback clears EXMEMCNT's
 * auxiliary-slot ownership bit while the lock is held.  maskFiq is 0 here, so
 * only IRQs are masked around the atomic swap.
 * NOTE (same execution): no byte-identical twin; aux_lock_release_attempt is the
 * release counterpart and runs the same wrapper with the release callback. */
void aux_lock_acquire_wait(M2C_UNK lockId) {
    void aux_lock_acquire_exmem_callback(void);
    fs_irq_lock_acquire_wait_no_fiq(lockId, (M2C_UNK)FS_AUX_LOCK_ADDR, (M2C_UNK)aux_lock_acquire_exmem_callback);
}

/* Release the auxiliary IRQ-managed FS lock at FS_AUX_LOCK_ADDR held by `lockId`,
 * restoring EXMEMCNT's auxiliary ownership bit via aux_lock_release_exmem_callback.
 * NOTE (same execution): card_lock_release_attempt runs this same release wrapper on
 * the card lock with FIQ masking, and aux_lock_acquire_wait is its acquire counterpart. */
void aux_lock_release_attempt(M2C_UNK lockId) {
    void aux_lock_release_exmem_callback(void);
    fs_irq_lock_release_no_fiq(lockId, (M2C_UNK)FS_AUX_LOCK_ADDR, (M2C_UNK)aux_lock_release_exmem_callback);
}

/* Clear the auxiliary-slot ownership flag (EXMEMCNT_AUX_LOCK_BIT) in the EXMEMCNT
 * register while the shared FS AUX lock is held; the release callback sets it again
 * when the lock is freed.
 * NOTE (same execution): aux_lock_release_exmem_callback performs the same
 * read-modify-write of EXMEMCNT with a set instead of a clear. */
void aux_lock_acquire_exmem_callback(void) {
    *(u16 *)REG_EXMEMCNT &= ~EXMEMCNT_AUX_LOCK_BIT;
}

/* Restore the auxiliary-slot ownership flag (EXMEMCNT_AUX_LOCK_BIT) in the EXMEMCNT
 * register when the shared FS AUX lock is released, undoing the acquire callback.
 * NOTE (same execution): aux_lock_acquire_exmem_callback performs the same
 * read-modify-write of EXMEMCNT with a clear instead of a set. */
void aux_lock_release_exmem_callback(void) {
    *(u16 *)REG_EXMEMCNT |= EXMEMCNT_AUX_LOCK_BIT;
}

/* Return the owner lock id stored in an IRQ-managed lock record (+4); zero when free. */
u16 fs_irq_lock_read_owner(void *lock) {
    return M2C_FIELD(lock, u16 *, FS_IRQ_LOCK_OWNER_OFF);
}

u32 CLZ(u32 val);
u32 __clz(u32 val);
u32 __clz(unsigned int);
#pragma asm_intrinsic(__clz)
int __cntlzw(unsigned int);
u32 __clz(u32);
#pragma asm_intrinsic
s32 alloc_lock_id(void) {
    u32 *p = (u32 *)41942960;
    u32 v = *p;
    s32 clz = __clz(v);
    s32 base = 64;
    if (clz == 32) {
        p++;
        v = *p;
        clz = __clz(v);
        if (clz == 32) {
            return -3;
        }
        base = 96;
    }
    *p = v & ~(2147483648U >> clz);
    return base + clz;
}
/* Bump the FS scheduler's next-id counter at g_fs_sched_state+32, whose value
 * fs_sublist_init copies into a new FsSublist's id field at +108.
 * NOTE (same execution): frame_tick_increment and particle_effect_event_count_inc
 * run this same ldr/add/str of a 32-bit counter; only the global/offset differ. */
void fs_sublist_next_id(void) {
    extern s32 g_fs_sched_state;
    M2C_FIELD(&g_fs_sched_state, s32 *, FS_SCHED_NEXT_ID_OFF) += 1;
}

/* Insert `sublist` into the priority-ordered doubly-linked wait queue headed by
   `queue` (+0 head, +4 tail; the links live in FsSublist+124/+128).  Nodes stay
   ascending by FsSublist.priority, and a sublist already queued is left untouched.
   NOTE: fs_wait_queue_pop_front (pop front) and fs_sublist_remove_from_wait_queue (remove one) use these same
   queue links; fs_sublist_insert_ready does the analogous singly-linked insert
   into the scheduler's ready queue. */
void fs_wait_queue_insert(void *queue, void *sublist) {
    void *curr;
    void *prev;

    curr = *(void **)queue;
    goto start;
    do {
        if (curr == sublist) {
            return;
        }
        curr = *(void **)((u8 *)curr + FS_SUBLIST_WAIT_NEXT_OFF);
start:
        if (curr == NULL) {
            break;
        }
    } while (*(u32 *)((u8 *)curr + FS_SUBLIST_PRIORITY_OFF) <= *(u32 *)((u8 *)sublist + FS_SUBLIST_PRIORITY_OFF));

    if (curr == NULL) {
        prev = *(void **)((u8 *)queue + FS_SUBLIST_WAIT_TAIL_OFF);
        if (prev == NULL) {
            *(void **)queue = sublist;
        } else {
            *(void **)((u8 *)prev + FS_SUBLIST_WAIT_NEXT_OFF) = sublist;
        }
        *(void **)((u8 *)sublist + FS_SUBLIST_WAIT_PREV_OFF) = prev;
        *(void **)((u8 *)sublist + FS_SUBLIST_WAIT_NEXT_OFF) = NULL;
        *(void **)((u8 *)queue + FS_SUBLIST_WAIT_TAIL_OFF) = sublist;
    } else {
        prev = *(void **)((u8 *)curr + FS_SUBLIST_WAIT_PREV_OFF);
        if (prev == NULL) {
            *(void **)queue = sublist;
        } else {
            *(void **)((u8 *)prev + FS_SUBLIST_WAIT_NEXT_OFF) = sublist;
        }
        *(void **)((u8 *)sublist + FS_SUBLIST_WAIT_PREV_OFF) = prev;
        *(void **)((u8 *)sublist + FS_SUBLIST_WAIT_NEXT_OFF) = curr;
        *(void **)((u8 *)curr + FS_SUBLIST_WAIT_PREV_OFF) = sublist;
    }
}

/* Pop and return the head sublist of the wait queue `queue` (+0 head, +4 tail):
 * advance the head to the popped sublist's next link, clear that new head's
 * back-link, or clear the tail and the popped sublist's wake argument when the
 * queue becomes empty. NOTE (same execution): fs_sublist_remove_from_wait_queue
 * unlinks an arbitrary node of this same queue, and fs_wait_queue_insert is its
 * priority-ordered counterpart. */
void *fs_wait_queue_pop_front(void *queue) {
    void *next;
    void *head;

    head = M2C_FIELD(queue, void **, FS_SUBLIST_WAIT_HEAD_OFF);
    if (head != NULL) {
        next = M2C_FIELD(head, void **, FS_SUBLIST_WAIT_NEXT_OFF);
        M2C_FIELD(queue, void **, FS_SUBLIST_WAIT_HEAD_OFF) = next;
        if (next != NULL) {
            M2C_FIELD(next, s32 *, FS_SUBLIST_WAIT_PREV_OFF) = 0;
        } else {
            M2C_FIELD(queue, s32 *, FS_SUBLIST_WAIT_TAIL_OFF) = 0;
            M2C_FIELD(head, s32 *, FS_SUBLIST_WAKE_ARG_OFF) = 0;
        }
    }
    return head;
}

/* Unlink `sublist` from the doubly-linked wait queue `queue` (+0 head, +4 tail;
 * the links live in FsSublist+124/+128) and return it, or NULL if not queued.
 * NOTE (same execution): fs_wait_queue_pop_front pops this same queue's head, and
 * fs_sublist_unlink_ready unlinks from the ready queue with the same head/tail
 * fix-up; fs_sublist_insert_ready is the corresponding ordered insert. */
void *fs_sublist_remove_from_wait_queue(void *queue, void *sublist) {
    void *curr;
    void *next;
    void *prev;

    curr = *(void **)queue;
    while (curr != NULL) {
        next = *(void **)((u8 *)curr + FS_SUBLIST_WAIT_NEXT_OFF);
        if (curr == sublist) {
            prev = *(void **)((u8 *)curr + FS_SUBLIST_WAIT_PREV_OFF);
            if (*(void **)queue == curr) {
                *(void **)queue = next;
            } else {
                *(void **)((u8 *)prev + FS_SUBLIST_WAIT_NEXT_OFF) = next;
            }
            if (*(void **)((u8 *)queue + FS_SUBLIST_WAIT_TAIL_OFF) == curr) {
                *(void **)((u8 *)queue + FS_SUBLIST_WAIT_TAIL_OFF) = prev;
            } else {
                *(void **)((u8 *)next + FS_SUBLIST_WAIT_PREV_OFF) = prev;
            }
            break;
        }
        curr = next;
    }
    return curr;
}

/* Pop the front mutex off a thread's held-mutex list and return it.  `heldHead`
 * points at the list's head link (thread+MSL_THREAD_HELD_HEAD_OFF): advance that
 * link to the popped mutex's next, clear the new head's prev link, or clear the
 * tail when the list becomes empty.
 * NOTE (same execution): fs_wait_queue_pop_front runs the same pop-front body. */
void *thread_pop_held_mutex(void *heldHead) {
    void *next;
    void *head;

    head = M2C_FIELD(heldHead, void **, MSL_HELD_LIST_HEAD_OFF);
    if (head != NULL) {
        next = M2C_FIELD(head, void **, FS_MUTEX_HELD_NEXT_OFF);
        M2C_FIELD(heldHead, void **, MSL_HELD_LIST_HEAD_OFF) = next;
        if (next != NULL) {
            M2C_FIELD(next, s32 *, FS_MUTEX_HELD_PREV_OFF) = 0;
        } else {
            M2C_FIELD(heldHead, s32 *, MSL_HELD_LIST_TAIL_OFF) = 0;
        }
    }
    return head;
}

/* Insert a worker sublist into the FS scheduler's ready queue in ascending
 * FsSublist.priority order (lower values run first), linking it after every
 * sublist of strictly lower priority.
 * NOTE (same execution): fs_sublist_set_priority reinserts a worker through this
 * same ordered-insert body after changing its priority. */
void fs_sublist_insert_ready(FsSublist *sublist) {
    extern s32 g_fs_sched_state;
    FsSublist *cur;
    FsSublist *prev;

    prev = NULL;
    cur = *(FsSublist **)((u8 *)&g_fs_sched_state + FS_SCHED_READY_HEAD_OFF);
    while (cur != NULL && (u32)cur->priority < (u32)sublist->priority) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == NULL) {
        sublist->next = *(FsSublist **)((u8 *)&g_fs_sched_state + FS_SCHED_READY_HEAD_OFF);
        *(FsSublist **)((u8 *)&g_fs_sched_state + FS_SCHED_READY_HEAD_OFF) = sublist;
    } else {
        sublist->next = prev->next;
        prev->next = sublist;
    }
}

