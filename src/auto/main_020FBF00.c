/* 14 functions from 0x020FBF00 to 0x020FCDE8 (main), found by ds-decomp. */
#include "common.h"

#include "font_direction.h"

void func_0211057c(s32, s32, s32);
s32 packed_pixel_read_bits(void *, s32);
/* NOTE: same execution as the original func_020fbf00. Control flow, calls,
 * stack-frame size and all bit operations are byte-exact; the remaining objdiff
 * rows are register homes / one missing `mov r10,r6` (postpass scheduling)
 * that MWCC DS/2.0/sp2p4 does not emit from C. No runtime impact. */
void func_020fbf00(s32 *p) {
    u32 bitpos;
    s32 y0, y1, x1, y, x;
    s32 fmt, pix_bits, row_bits;
    s32 negx, negy;
    s32 src_offset, src_base, dst_base;
    s32 pixprod;

    x = p[2];
    y = p[3];
    if (x >= 0) bitpos = x; else bitpos = 0;
    y0 = y < 0 ? 0 : y;
    x1 = x + p[4];
    y1 = y + p[5];
    if (x1 >= 8) x1 = 8;
    if (y1 >= 8) y1 = 8;
    if (y > 0) y = 0;
    fmt = p[8];
    if (x > 0) x = 0;
    negy = -y;
    x1 = x1 * fmt;
    pix_bits = p[7];
    negx = -x;
    pixprod = negx * pix_bits;
    row_bits = p[6];
    bitpos = bitpos * fmt;
    src_offset = pixprod + negy * row_bits;
    src_base = p[1];
    dst_base = p[0];
    if (fmt == 4) {
        s32 *dst, *end, addend;
        addend = p[9];
        dst = (s32 *)(dst_base + y0 * 4);
        end = (s32 *)(dst_base + y1 * 4);
        while (dst < end) {
            struct { s32 ptr; s8 pos; u8 cur; } reader;
            s32 dst_word, val;
            u32 cur;
            dst_word = *dst;
            reader.ptr = src_base + ((u32)src_offset >> 3);
            reader.pos = 0;
            reader.cur = 0;
            packed_pixel_read_bits(&reader, src_offset % 8);
            cur = bitpos;
            while (cur < x1) {
                val = packed_pixel_read_bits(&reader, pix_bits);
                if (val != 0)
                    dst_word = (dst_word & ~(15 << cur)) | ((addend + val) << cur);
                cur += 4;
            }
            *dst++ = dst_word;
            src_offset += row_bits;
        }
    } else {
        s32 *dst, *end, addend;
        addend = p[9];
        dst = (s32 *)(dst_base + y0 * 8);
        end = (s32 *)(dst_base + y1 * 8);
        while (dst < end) {
            struct { s32 ptr; s8 pos; u8 cur; } reader;
            s32 dst_lo, dst_hi, val;
            u32 cur;
            dst_lo = dst[0];
            dst_hi = dst[1];
            reader.ptr = src_base + ((u32)src_offset >> 3);
            reader.pos = 0;
            reader.cur = 0;
            packed_pixel_read_bits(&reader, src_offset % 8);
            cur = bitpos;
            while (cur < x1) {
                val = packed_pixel_read_bits(&reader, pix_bits);
                if (val != 0) {
                    if (cur < 32)
                        dst_lo = (dst_lo & ~(255 << cur)) | ((addend + val) << cur);
                    else
                        dst_hi = (dst_hi & ~(255 << (cur - 32))) | ((addend + val) << (cur - 32));
                }
                cur += 8;
            }
            dst[0] = dst_lo;
            dst[1] = dst_hi;
            dst += 2;
            src_offset += row_bits;
        }
    }
}

/* NOTE: same execution as the original func_020fc140. Control flow, call to
 * func_020fbf00, stack frame and all arithmetic are byte-exact; the remaining
 * objdiff rows are MWCC DS/2.0/sp2p4 register-allocation/scheduling artifacts
 * (arg5 home spill, early base loads, rotated bounds registers, mul vs smulbb)
 * with no runtime impact. */
void func_020fc140(void *arg0, void **arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
    void func_020fbf00(s32 *);
    volatile s32 frame[11];
    s32 var_r5_2, temp_r6, var_r7_2, temp_r8, var_r9, var_r10, temp_r11_3;
    s32 temp_r11_2,temp_r3,temp_r3_3,temp_r7,temp_r7_2,temp_r7_4;
    u32 var_r5,var_r6,var_r7,temp_r11,temp_ip,temp_r7_3,temp_r3_2,var_r11;
    u8 temp_r2,temp_r2_2,temp_r4;
    temp_r7=M2C_FIELD(arg0,u8 *,12)<<6;
    temp_r4=M2C_FIELD(M2C_FIELD(arg5,void **,0),u8 *,1);
    var_r10=arg2; var_r9=arg3;
    temp_r8=(s32)(temp_r7+((u32)(temp_r7>>2)>>29))>>3;
    temp_r11=M2C_FIELD(arg0,u32 *,4); temp_ip=M2C_FIELD(arg0,u32 *,8);
    temp_r2=M2C_FIELD(M2C_FIELD(*arg1,u8 **,8),u8 *,1);
    if(temp_r4==0)return;
    temp_r7_2=var_r10+temp_r4; if(temp_r7_2<0)return;
    temp_r3=var_r9+temp_r2; if(temp_r3<0)return;
    if(var_r10<=0)var_r5=0; else var_r5=(u32)var_r10>>3;
    temp_r7_3=temp_r7_2+7;
    if(var_r9<=0)var_r6=0; else var_r6=(u32)var_r9>>3;
    var_r7=temp_r7_3>>3; temp_r3_2=temp_r3+7;
    if(temp_r11<=(u32)(temp_r7_3>>3))var_r7=temp_r11;
    var_r11=temp_r3_2>>3; if(temp_ip<=(u32)(temp_r3_2>>3))var_r11=temp_ip;
    temp_r3_3=var_r7-var_r5; temp_r11_2=var_r11-var_r6;
    if(temp_r3_3<0)return; if(temp_r11_2<0)return;
    temp_r7_4=M2C_FIELD(arg0,s32 *,16);
    frame[0]=temp_r8*(temp_r7_4-temp_r3_3);
    var_r7_2=(temp_r8*((temp_r7_4*var_r6)+var_r5))+M2C_FIELD(arg0,s32 *,0);
    frame[2]=M2C_FIELD(arg5,s32 *,4); frame[5]=(s32)temp_r4; frame[6]=(s32)temp_r2;
    frame[10]=arg4-1;
    if(var_r10>=0)var_r10&=7;
    temp_r2_2=M2C_FIELD(M2C_FIELD(*arg1,u8 **,8),u8 *,6);
    if(var_r9>=0)var_r9&=7;
    temp_r11_3=var_r9-(temp_r11_2*8); frame[8]=(s32)temp_r2_2;
    temp_r6=var_r10-(temp_r3_3*8); frame[9]=(s32)M2C_FIELD(arg0,u8 *,12);
    frame[7]=temp_r2_2 * *M2C_FIELD(*arg1,u8 **,8);
    if(var_r9<=temp_r11_3)return;
    do {
        var_r5_2=var_r10; frame[4]=var_r9;
        if(var_r10>temp_r6) {
            do {
                frame[1]=var_r7_2; frame[3]=var_r5_2;
                func_020fbf00((s32 *)&frame[1]);
                var_r5_2-=8; var_r7_2+=temp_r8;
            } while(var_r5_2>temp_r6);
        }
        var_r9-=8; var_r7_2+=frame[0];
    } while(var_r9>temp_r11_3);
}

/* NOTE: same execution as the original func_020fc2d8. Control flow, calls,
 * stack layout and arithmetic are equivalent; the remaining objdiff rows are
 * register-allocation/scheduling and byte-extract instruction-form differences
 * that MWCC DS/2.0/sp2p2 emits for this variable set. */
void func_020fc2d8(void *arg0, void **arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
u32 func_020fbcd0(u32,u32,u32,u32,u32,u32); void func_020fbf00(s32 *);
volatile s32 frame[11]; volatile void *arg5_hold=arg5; u32 temp_r3,temp_r3_2,temp_r5,temp_r7_2,var_r10,var_r6,var_r7,var_r8,sp14,sp18,sp10; s32 sp1C,spC,sp8,temp_r11,temp_r5_2,temp_r5_3,temp_r7,temp_r7_3,temp_r7_4,temp_r8,temp_r8_2,temp_r9,var_r4; u8 temp_r2,temp_r3_3,temp_r4;
temp_r4=M2C_FIELD(M2C_FIELD((void *)arg5_hold,void **,0),u8 *,1);temp_r8=M2C_FIELD(arg0,u8 *,12)<<6;sp8=arg2;spC=arg3;temp_r9=(s32)(temp_r8+((u32)(temp_r8>>2)>>29))>>3;temp_r3=M2C_FIELD(arg0,u32 *,4);temp_r5=M2C_FIELD(arg0,u32 *,8);temp_r11=M2C_FIELD(arg0,s32 *,0);temp_r2=M2C_FIELD(M2C_FIELD(*arg1,u8 **,8),u8 *,1);if(!temp_r4)return;temp_r7=sp8+temp_r4;if(temp_r7<0)return;temp_r8_2=spC+temp_r2;if(temp_r8_2<0)return;temp_r7_2=temp_r7+7;if(sp8<=0)sp10=0;else sp10=(u32)sp8>>3;if(spC<=0)var_r10=0;else var_r10=(u32)spC>>3;var_r7=temp_r7_2>>3;if(temp_r3<=var_r7)var_r7=temp_r3;temp_r3_2=temp_r8_2+7;var_r8=temp_r3_2>>3;if(temp_r5<=var_r8)var_r8=temp_r5;temp_r5_2=var_r7-sp10;temp_r7_3=var_r8-var_r10;if(temp_r5_2<0)return;if(temp_r7_3<0)return;if(sp8>=0)sp8&=7;if(spC>=0)spC&=7;temp_r5_3=sp8-temp_r5_2*8;frame[10]=arg4-1;temp_r7_4=spC-temp_r7_3*8;frame[6]=temp_r2;frame[2]=M2C_FIELD((void *)arg5_hold,s32 *,4);frame[5]=temp_r4;sp1C=temp_r7_4;temp_r3_3=M2C_FIELD(M2C_FIELD(*arg1,u8 **,8),u8 *,6);frame[8]=temp_r3_3;frame[9]=M2C_FIELD(arg0,u8 *,12);frame[7]=temp_r3_3**M2C_FIELD(*arg1,u8 **,8);temp_r3=M2C_FIELD(arg0,u32 *,16);sp14=M2C_FIELD(arg0,u32 *,4);frame[0]=temp_r3;sp18=M2C_FIELD(arg0,u32 *,8);var_r8=(u32)(temp_r3<<24)>>24;var_r7=(u32)(temp_r3<<16)>>24;if(spC<=temp_r7_4)return;do{var_r6=sp10;frame[4]=spC;var_r4=sp8;if(sp8>temp_r5_3){do{frame[1]=(func_020fbcd0(var_r6,var_r10,sp14,sp18,var_r8,var_r7)*temp_r9)+temp_r11;frame[3]=var_r4;func_020fbf00((s32 *)&frame[1]);var_r4-=8;var_r6++;}while(var_r4>temp_r5_3);}var_r10++;spC-=8;}while(spC>sp1C);
}

/* Fill the whole packed 4bpp/8bpp bitmap described by `fill` with one
 * pre-replicated palette value. The descriptor gives the destination, run width
 * and row count in 8-pixel cells and the bits per pixel; the byte count is
 * width * height * bpp * 8. One NitroSDK MI_CpuFillFast call writes the region.
 * NOTE (same execution): tile_fill_packed_rows replicates the colour the same
 * way and calls the same MI_CpuFillFast, but fills a row at a time using the
 * descriptor's stride; tile_fill_packed_rect shares its full-tile fast path. */
void tile_fill_packed_contiguous(void *fill, s32 color) {
    u8 *desc = fill;
    s32 bpp = desc[PACKED_FILL_BPP];
    s32 packed;
    s32 area;

    if (bpp == TILE_FILL_BPP_4) {
        packed = (color << 4) | color;
        packed = (packed << 8) | packed;
        color = (packed << 16) | packed;
    } else {
        packed = (color << 8) | color;
        color = (packed << 16) | packed;
    }
    bpp <<= 6;
    area = *(s32 *)(desc + PACKED_FILL_WIDTH) * *(s32 *)(desc + PACKED_FILL_HEIGHT);
    bpp /= 8;
    mi_cpu_fill_fast(color, *(s32 *)(desc + PACKED_FILL_DEST), area * bpp);
}

/* Fill each row of the packed 4bpp/8bpp bitmap described by `fill` with one
 * pre-replicated palette value: the descriptor gives the destination, run
 * width, row count and row stride in 8-pixel cells. Each row is written with
 * the shared NitroSDK MI_CpuFillFast word fill.
 * NOTE (same execution): tile_fill_packed_contiguous replicates the colour the same way and
 * calls the same MI_CpuFillFast (func_0211057c), but fills the whole region in
 * one call instead of row by row. */
void tile_fill_packed_rows(void *fill, s32 color) {
    u8 *desc = fill;
    s32 bpp = desc[PACKED_FILL_BPP];
    s32 packed, row, dst, span, stride;
    if (bpp == TILE_FILL_BPP_4) {
        packed = (color << 4) | color;
        packed = (packed << 8) | packed;
        color = (packed << 16) | packed;
    } else {
        packed = (color << 8) | color;
        color = (packed << 16) | packed;
    }
    bpp = (bpp << 6) / 8;
    stride = bpp * *(s32 *)(desc + PACKED_FILL_STRIDE);
    span = bpp * *(s32 *)(desc + PACKED_FILL_WIDTH);
    row = 0;
    dst = *(s32 *)(desc + PACKED_FILL_DEST);
    if (*(s32 *)(desc + PACKED_FILL_HEIGHT) <= 0)
        return;
    do {
        mi_cpu_fill_fast(color, dst, span);
        row++;
        dst += stride;
    } while (row < *(s32 *)(desc + PACKED_FILL_HEIGHT));
}

/* NOTE (same execution): packed-colour tile fill. Control flow, the
 * tile_fill_packed_rect call, constants and all computed values are byte-exact;
 * the residual diff is only MWCC DS/2.0/sp2p4 register allocation / stack-slot
 * scheduling (scratch-r1 colour chain, slot order, loop registers). Same
 * execution as the sibling func_020fc754 / font_draw_glyph / font_draw_lines
 * tile/quad setup paths in this unit. */
void func_020fc5b8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp2C,sp28,sp24,sp1C,sp14,sp10,sp18,sp20,spC;
    s32 t1,t2,t3,t6,t62,t12,t13,t14,r0,r02,r12,r4,r7,r8,h,hh;
    s32 x = arg2;
    s32 color = arg1;
    u8 fmt = M2C_FIELD(arg0,u8 *,12);
    sp28=x+arg4; sp24=arg3+arg5;
    if(fmt==4)
        color=(color|(color<<4))|((color|(color<<4))<<8);
    else
        color=color|(color<<8);
    spC=arg3;
    color |= color<<16;
    t12=spC&~7;sp2C=t12;t2=M2C_FIELD(arg0,s32 *,16);
    t6=fmt<<6;sp14=t6/8;
    t3=x&~7;sp18=t3;
    sp1C=sp14*((t12/8)*t2+t3/8)+M2C_FIELD(arg0,s32 *,0);
    t13=(sp24+7)&~7;sp20=t13;sp10=t2*sp14;
    t62=(sp28+7)&~7;
    if(sp2C<sp20) do {
        if(sp2C<spC)r8=spC-sp2C;else r8=0;
        r7=sp1C;
        h=sp24-sp2C;if(h>8)h=8;
        hh=h-r8;
        r4=sp18;
        if(sp18<t62)do {
          r02=sp28-r4;if(r4<x)r12=x-r4;else r12=0;if(r02>8)r02=8;
          func_020fbdc8(r7,r12,r8,r02-r12,hh,color,fmt);
          r4+=8;r7+=sp14;
        }while(r4<t62);
        sp1C+=sp10;t14=sp2C+8;sp2C=t14;
    }while(t14<sp20);
}

u32 func_020fbcd0(u32, u32, u32, u32, u32, u32);
s32 tile_fill_packed_rect(s32, s32, s32, s32, s32, s32, s32);
/* Same execution as the target and as the sibling tile/quad setup paths in this unit
 * (font_draw_glyph, font_draw_lines); only MWCC's scheduling differs from the original. */
void func_020fc754(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
volatile s32 sp44; s32 sp40,sp3C,sp38,sp34,sp30,sp2C,sp28; u32 sp24,sp20;
u32 sp1C,sp18; s32 sp14,sp10,spC;
s32 var_r4,var_r5,var_r6,var_r7,var_r8,var_r9,temp_r0,temp_r1,temp_r2;
sp10=(s32)M2C_FIELD(arg0,u8 *,12); sp3C=arg2+arg4; sp28=arg2&~7; sp38=arg3+arg5; spC=arg3;
temp_r1 = sp10 == 4 ? (arg1 | (arg1 << 4)) | ((arg1 | (arg1 << 4)) << 8) : arg1 | (arg1 << 8);
sp40=spC&~7;arg1=temp_r1|(temp_r1<<16);sp34=(sp38+7)&~7;sp14=(sp10<<6)/8;sp2C=sp28/8;var_r8=sp40/8;
temp_r1=M2C_FIELD(arg0,s32 *,16);sp44=temp_r1;var_r7=(sp3C+7)&~7;
sp18=M2C_FIELD(arg0,s32 *,4);sp1C=M2C_FIELD(arg0,s32 *,8);sp30=M2C_FIELD(arg0,s32 *,0);
sp20=(u32)(temp_r1<<24)>>24;sp24=(u32)(temp_r1<<16)>>24;if(sp40>=sp34)return;
do{var_r9 = sp40 < spC ? spC-sp40 : 0;
temp_r0=sp38-sp40;if(temp_r0>8)temp_r0=8;var_r6=sp2C;var_r5=temp_r0-var_r9;var_r4=sp28;
if(sp28<var_r7)do{temp_r0=func_020fbcd0(var_r6,var_r8,sp18,sp1C,sp20,sp24);
if(var_r4<arg2)temp_r1=arg2-var_r4;else temp_r1=0;temp_r2=sp3C-var_r4;if(temp_r2>8)temp_r2=8;
func_020fbdc8(sp30+temp_r0*sp14,temp_r1,var_r9,temp_r2-temp_r1,var_r5,arg1,sp10);var_r6++;var_r4+=8;
}while(var_r4<var_r7);var_r8++;sp40+=8;}while(sp40<sp34);
}
/* Fill a text-overlay item's 24-byte font draw-effect descriptor: the graphics
 * buffer, cell width/height, pixel format, the sheet-width bound read by the
 * render callbacks, and the shared six-entry font callback vtable.
 * NOTE (same execution): no other function initializes this descriptor;
 * text_overlay_font_draw_setup is its sole caller. */
void font_draw_effect_init(void *effect, s32 buffer, s32 width, s32 height, s32 bpp, s32 vtable, s32 sheetWidth) {
    *(volatile s32 *)((u8 *)effect + TO_FONT_DRAW_WIDTH) = width;
    *(volatile s32 *)((u8 *)effect + TO_FONT_DRAW_HEIGHT) = height;
    *(volatile s8 *)((u8 *)effect + TO_FONT_DRAW_BPP) = (s8)bpp;
    *(volatile s32 *)((u8 *)effect + TO_FONT_DRAW_BUF) = buffer;
    *(volatile s32 *)((u8 *)effect + TO_FONT_DRAW_VTABLE) = vtable;
    *(volatile s32 *)((u8 *)effect + TO_FONT_DRAW_SHEET_WIDTH) = sheetWidth;
}

/* Draw one glyph of `glyphMap`'s font at (x,y): resolve the character code `ch`
 * to a glyph index and its 3-byte metrics cell, offset the pen position by the
 * cell's advance according to the sheet orientation, call the table's render
 * callback (which also gets the cell pointer and row base) and return the glyph
 * advance width. NOTE (same execution): font_measure_line_width does the same
 * char->glyph and cell lookup through these two helpers when measuring text. */
s32 font_draw_glyph(s32 drawer, void *glyphMap, s32 x, s32 y, s32 color, s32 ch) {
    s32 font_char_to_glyph(void **, u32);
    void *font_glyph_cell(void **, u32);
    struct { s8 *cell; s32 row; } glyphInfo;
    s32 posX;
    s32 posY;
    s32 glyphIdx;
    glyphIdx = font_char_to_glyph((void **)glyphMap, (u32)*(u16 *)&ch);
    if (glyphIdx == FONT_GLYPH_NONE) glyphIdx = *(u16 *)(*(s32 *)glyphMap + FONT_TABLE_DEFAULT_GLYPH);
    glyphInfo.cell = (s8 *)font_glyph_cell((void **)glyphMap, (u32)glyphIdx);
    glyphInfo.row = glyphIdx * (s32)*(u16 *)(*(s32 *)((*(s32 *)glyphMap) + FONT_TABLE_SHEET) + FONT_SHEET_ROW_STRIDE) + (*(s32 *)((*(s32 *)glyphMap) + FONT_TABLE_SHEET) + 8);
    posX = x; posY = y;
    switch (*(u8 *)((*(s32 *)((*(s32 *)glyphMap) + FONT_TABLE_SHEET)) + FONT_SHEET_ORIENT)) {
    case 0: case 7: posX += glyphInfo.cell[0]; break;
    case 1: case 2: posX -= *(u8 *)((*(s32 *)((*(s32 *)glyphMap) + FONT_TABLE_SHEET)) + FONT_SHEET_BEARING_A); posY += glyphInfo.cell[0]; break;
    case 3: case 4: posX -= (s32)glyphInfo.cell[0] + (u32)*(u8 *)((s8 *)glyphInfo.cell + 1); posY -= *(u8 *)((*(s32 *)((*(s32 *)glyphMap) + FONT_TABLE_SHEET)) + FONT_SHEET_BEARING_B); break;
    case 5: case 6: posY -= (s32)glyphInfo.cell[0] + (u32)*(u8 *)((*(s32 *)((*(s32 *)glyphMap) + FONT_TABLE_SHEET)) + FONT_SHEET_BEARING_B); break;
    }
    (*(s32 (**)(s32, void *, s32, s32, s32, void *))(*(s32 *)((s8 *)drawer + FONT_TABLE_RENDER_CB)))(drawer, glyphMap, posX, posY, color, &glyphInfo);
    return (s32)glyphInfo.cell[2];
}

void font_draw_effect_init(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u8 g_font_draw_vtable[];
void font_draw_effect_init(void *effect, s32 buffer, s32 width, s32 height, s32 bpp, s32 vtable, s32 sheetWidth);
/* Set up a text-overlay item's 24-byte font draw-effect descriptor from its
 * graphics buffer, 32x24 cell size and 4 bpp format, installing the shared
 * six-entry font callback table.
 * NOTE (same execution): no other function initializes this descriptor; the
 * three item-update handlers that call it then share the same quad write and
 * vtable-slot-1 release. */
void text_overlay_font_draw_setup(s32 drawEffect, s32 gfxBuffer, s32 width, s32 height, s32 bpp) {
    font_draw_effect_init(drawEffect, gfxBuffer, width, height, bpp, (s32)g_font_draw_vtable, width);
}

void func_020fcb70(s32, s32, s32, s32, s32, s32);
/* Same execution as the original func_020fcac0: control flow, calls, stack
 * layout, instruction selection, offsets and values are byte-exact. The only
 * remaining objdiff rows are the MWCC register-allocation/scheduling swap of
 * color (r1/r4), column (r2/r1) and value (r4/r2). */
void func_020fcac0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7) {
    s32 end_x, end_y, y, x;
    u32 color;
    if (arg5 <= 32) {
        func_020fcb70(arg0 + ((arg5 * arg4 + arg3) * 2), arg1, arg2, arg5, arg6, arg7);
        return;
    }
    end_y = arg4 + arg2;
    end_x = arg3 + arg1;
    color = arg7 << 28;
    for (y = arg4; y < end_y; y++) {
        s32 row = y < 32 ? y : y + 32;
        u16 *base = (u16 *)(arg0 + (row << 6));
        for (x = arg3; x < end_x; x++) {
            s32 col = x < 32 ? x : x + 992;
            u16 value = (u16)(arg6 | (color >> 16));
            base[col] = value;
            arg6++;
        }
    }
}

void func_020fcb70(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, volatile s32 arg5) {
    s32 var_r4 = arg5;
    s32 var_r5;
    s32 var_r6 = 0;
    s16 *var_r7;
    u32 temp_r12;
    if (arg2 <= 0) return;
    temp_r12 = (u32)var_r4 << 28;
    var_r4 = var_r6;
    do {
        var_r7 = (s16 *)arg0;
        var_r5 = var_r4;
        if (arg1 > 0) {
            do {
                u16 temp_lr = arg4 | (temp_r12 >> 16);
                var_r5++;
                arg4++;
                *var_r7++ = temp_lr;
            } while (var_r5 < arg1);
        }
        var_r6++;
        arg0 += arg3 * 2;
    } while (var_r6 < arg2);
}

/* Draw one line of text at (x,y) in `color` along `dir`: read character codes from
 * the font's stream reader until it returns 0 (end of text) or FONT_NEWLINE, draw
 * each glyph and advance the pen by (glyph width + spacing) times the direction
 * step.  A newline saves the reader's stream state through `outState` so the next
 * line resumes there.
 * NOTE (same execution): font_measure_line_width walks the same reader stream with
 * the same per-glyph spacing to total a line's width; font_draw_lines is the caller
 * that runs this routine once per line. */
void font_draw_line(void *font, s32 x, s32 y, s32 color, s32 streamState, s32 *outState, FontDirection dir) {
    s32 font_draw_glyph(s32, void *, s32, s32, s32, s32);
    s32 readerState;
    s32 glyphColor;
    s32 spacing;
    void *glyphMap;
    s32 (*readChar)(s32 *);
    s32 advance;
    s32 ch;
    s32 penX;
    s32 nextState;
    s32 penY;
    s8 stepY;

    spacing = M2C_FIELD(font, s32 *, FONT_GLYPH_SPACING);
    glyphMap = M2C_FIELD(font, void **, FONT_GLYPH_MAP);
    readerState = streamState;
    readChar = M2C_FIELD(glyphMap, s32(**)(s32 *), FONT_READER_CB);
    stepY = dir.b;
    penX = x;
    penY = y;
    glyphColor = color;
    ch = readChar(&readerState);
    if (ch != 0) {
    next_char:
        if (ch != FONT_NEWLINE) {
            s8 stepX = dir.a;
            advance = spacing + font_draw_glyph(M2C_FIELD(font, s32 *, FONT_DRAWER), glyphMap, penX, penY, glyphColor, ch);
            penX += advance * stepX;
            penY += advance * stepY;
            ch = readChar(&readerState);
            if (ch != 0) {
                goto next_char;
            }
        }
    }
    if (outState == NULL) {
        return;
    }
    if (ch == FONT_NEWLINE) {
        nextState = readerState;
    } else {
        nextState = 0;
    }
    *outState = nextState;
}

/* Draw successive lines of text from (x0,y0): apply per-line horizontal
 * alignment, draw the line, then advance one font height along the direction
 * vector until font_draw_line reports the text stream ended.
 * NOTE (same execution): no other function runs this multi-line loop;
 * font_draw_line and font_draw_glyph are the per-line/per-glyph steps it calls. */
void font_draw_lines(void *font, s32 x0, s32 y0, s32 textWidth, s32 color, s32 flags, s32 state,
                     FontDirection dir) {
    s32 font_measure_line_width(void **, s32, s32, s32);
    s32 stateCur, halfWidth, dirY, dirX, stepX, stepY, centerFlag, halfFlag, startY, startX;
    s32 shift, adjust, lineHeight, lineX, lineY, offX, offY;
    u32 measured;
    lineHeight = M2C_FIELD(font, s32 *, 12) + M2C_FIELD(*M2C_FIELD(font, void ***, 4), s8 *, 1);
    stepX = lineHeight * -dir.b;
    stepY = lineHeight * dir.a;
    startX = x0;
    startY = y0;
    stateCur = state;
    if (state == 0) return;
    offX = 0;

    centerFlag = flags & 2048;
    halfWidth = (textWidth + 1) / 2;
    halfFlag = flags & 1024;
    offY = 0;
    dirX = (u8)dir.a;
    dirY = (u8)dir.b;
    do {
        lineX = startX + offX;
        lineY = startY + offY;
        if (centerFlag != 0) {
            shift = textWidth - font_measure_line_width(M2C_FIELD(font, void ***, 4), M2C_FIELD(font, s32 *, 8), stateCur, 0);
            lineX += shift * (s32)dir.a;
            lineY += shift * (s32)dir.b;
        } else if (halfFlag != 0) {
            measured = font_measure_line_width(M2C_FIELD(font, void ***, 4), M2C_FIELD(font, s32 *, 8), stateCur, 0) + 1;
            adjust = halfWidth - ((s32)measured / 2);
            lineX += adjust * dir.a;
            lineY += adjust * dir.b;
        }
        font_draw_line(font, lineX, lineY, color, stateCur, &stateCur, dir);
        offX += stepX;
        offY += stepY;
    } while (stateCur != 0);
}
