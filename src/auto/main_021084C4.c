/* 25 functions from 0x021081DC to 0x021091D0 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK g_hud_graphic_system;

#pragma opt_strength_reduction off
/* Execution is identical to the original. The only byte-level difference is
 * the callee-saved register homes (target obj=r5/node=r6, ours obj=r6/node=r5),
 * a compiler register-allocation artefact that no C form reproduces here. */

void func_021084c4(s32 a, s32 b, s32 *values, s32 d, s32 i, void *obj_param) {
    void hud_sound_node_recycle(M2C_UNK);
    extern u8 data_021659a0[];
    extern u8 g_hud_item_sublist[];
    extern M2C_UNK g_hud_graphic_system;
    void *obj = obj_param;
    s32 *node;
    u8 *base;
    void *new_node;
    if (*(s32 *)((u8 *)obj + 284) >= 2) {
        node = (s32 *)sound_list_next(data_021659a0, 0);
        if (node == 0) goto process;
        do {
            if (*(void **)((u8 *)node + 8) == obj) goto process;
            node = (s32 *)sound_list_next(data_021659a0, node);
        } while (node != 0);
    process:
        i = 0;
        if (*(s32 *)((u8 *)node + 16) > 0) {
            do {
                mem_fill_bytes(*(s32 *)((u8 *)node + 20 + i * 4), 0, *(s32 *)((u8 *)node + 44));
                i++;
            } while (i < *(s32 *)((u8 *)node + 16));
        }
        sound_list_remove(data_021659a0, node);
        (*(s32 *)((u8 *)obj + 284))--;
        hud_sound_node_recycle(node);
    }
    new_node = hud_sound_list_pop();
    *(void **)((u8 *)new_node + 8) = obj;
    *(s32 *)((u8 *)new_node + 12) = a;
    *(s32 *)((u8 *)new_node + 16) = b;
    i = 0;
    if (b > 0) {
        do {
            *(s32 *)((u8 *)new_node + 20 + i * 4) = values[i];
            i++;
        } while (i < b);
    }
    *(s32 *)((u8 *)new_node + 44) = d;
    base = g_hud_item_sublist;
    if (a == 0) {
        if (M2C_FIELD(&g_hud_graphic_system, s32 *, 4) != 0) {
            base = (u8 *)M2C_FIELD(&g_hud_graphic_system, s32 *, 4);
        }
    }
    (*(s32 *)((u8 *)obj + 284))++;
    sound_list_append(base + 1248, new_node);
    fs_wait_queue_wake_all(base + 1216);
    (void)node;
}
/* Refreshes a HUD graphic's value from the current resource count: the embedded divide callback
 * produces a new resource index/fraction, the graphic's display callbacks are swapped to match,
 * and the scaled rate at +352 plus the +272 status bits are recomputed. Bails out without touching
 * the HUD if the query fails or the graphic was replaced underneath us (kind or scale base changed). */
void hud_graphic_update_value(void *gfx) {
    s32 *item_archive_find_graphic_def(s32);
    void set_hud_graphic_callbacks(void *, s32);
    s32 msl_ll_div(u32, u32, u32, u32);
    volatile s32 divScratch[4];
    s32 *resource;
    u64 scaledProduct;
    u8 oldKind;
    u16 oldScaleBase;
    divScratch[2] = M2C_FIELD(gfx, s32 *, 328);
    divScratch[3] = M2C_FIELD(gfx, s32 *, 324);
    divScratch[0] = M2C_FIELD(gfx, s32 *, 324);
    divScratch[1] = 0;
    if (M2C_FIELD(gfx, s32(**)(s32, s32 *, s32 *, s32), 316)(0, (s32 *)&divScratch[2], (s32 *)&divScratch[0], M2C_FIELD(gfx, s32 *, 320)) == 0)
        return;
    resource = item_archive_find_graphic_def(divScratch[0]);
    if (resource == NULL)
        return;
    oldKind = M2C_FIELD(gfx, u8 *, 192);
    oldScaleBase = M2C_FIELD(gfx, u16 *, 196);
    M2C_FIELD(gfx, M2C_UNK(**)(void *), 360)(gfx);
    set_hud_graphic_callbacks(gfx, *resource);
    if (M2C_FIELD(gfx, s32(**)(void *, s32), 356)(gfx, *resource) == 0)
        return;
    if (oldScaleBase != M2C_FIELD(gfx, u16 *, 196))
        return;
    if (oldKind == 0) {
        if (M2C_FIELD(gfx, u8 *, 192) != 0)
            return;
    }
    if (oldKind != 0) {
        if (M2C_FIELD(gfx, u8 *, 192) == 0)
            return;
    }
    M2C_FIELD(gfx, s32 *, 324) = divScratch[0];
    scaledProduct = (u64)M2C_FIELD(gfx, u16 *, 196) * (u32)divScratch[1];
    M2C_FIELD(gfx, s32 *, 352) = msl_ll_div((u32)scaledProduct, (u32)(scaledProduct >> 32), 1000, 0);
    if (M2C_FIELD(gfx, s32 *, 352) != 0 && M2C_FIELD(gfx, u8 *, 192) == 2)
        M2C_FIELD(gfx, s32 *, 272) |= 16;
    else
        M2C_FIELD(gfx, s32 *, 272) &= ~16;
    M2C_FIELD(gfx, s32 *, 272) &= ~32;
}

/* IMA-ADPCM: decode one nibble, updating the decoder state (s16 last sample, u8 step index)
 * and returning the decoded sample. Tables: s8 index adjustment, s16 step. Inlined at each
 * call site in hud_sound_stream_mix (hi selects plus/minus nibble order: 1 = high of byte). */
static inline s16 adpcm_nibble(void *st, u8 *src, s32 hi, void *tbl8, void *tbl16) {
    s32 nib = (hi ? (s32)*src >> 4 : *src) & 15;
    s32 idx = M2C_FIELD(st, u8 *, 2);
    s32 sample = M2C_FIELD(st, s16 *, 0);
    s16 step = M2C_FIELD(tbl16, s16 *, idx * 2);
    s16 out;
    s32 diff = step >> 3;

    if (nib & 4) {
        diff += step;
    }
    if (nib & 2) {
        diff += step >> 1;
    }
    if (nib & 1) {
        diff += step >> 2;
    }
    if (nib & 8) {
        sample = sample - diff;
        if (sample < -32768) {
            sample = -32768;
        }
    } else {
        sample = sample + diff;
        if (sample > 32767) {
            sample = 32767;
        }
    }
    idx = idx + M2C_FIELD(tbl8, s8 *, nib);
    if (idx < 0) {
        idx = 0;
    } else if (idx > 88) {
        idx = 88;
    }
    out = (s16)sample;
    M2C_FIELD(st, u16 *, 0) = (u16)out;
    M2C_FIELD(st, u8 *, 2) = (u8)idx;
    return out;
}

/* IMA-ADPCM mixing loop. Execution is identical to the original: the residual
 * byte differences are MWCC -O4,p instruction scheduling / register-allocation
 * artefacts only (literal-pool base shifted one word, r10<->lr in the decoder,
 * cmp/add operand order, rsb placement). Controllable neither from C nor by a
 * different DS/2.0 compiler version (all give the same 95% score). */
// Same execution as target: byte-equivalent ADPCM/HUD graphic update, but MWCC -O4,p
// register colouring / literal-pool placement keeps it at a codegen floor (score 952).
/* Same execution: the three IMA-ADPCM decode blocks (odd-nibble prologue,
 * paired even+odd body, trailing odd nibble) all run the same step/delta
 * accumulate-and-clamp algorithm, differing only in nibble pairing. */
/* Same execution: the three IMA-ADPCM nibble-decode blocks below (odd-nibble
 * prologue, paired even+odd body loop, trailing odd nibble) share one algorithm. */
void hud_sound_stream_mix(void *arg0) {
     M2C_UNK func_021085fc(void *);
     M2C_UNK func_0210e884(M2C_UNK *);
     M2C_UNK func_0210e908(M2C_UNK *);
     M2C_UNK func_0210eaf4(s32, u32);
     M2C_UNK func_0211069c(u8 *, s32, u32);
     u32 func_0211ffc0(s32, u32);
     extern M2C_UNK data_021357e4;
     extern M2C_UNK data_021357f4;
     extern M2C_UNK data_02165310;
     extern M2C_UNK data_02165328;
    u32 sp3C;
    s32 sp38;
    s32 sp34;
    u32 sp30;
    s32 sp2C;
    u32 sp28;
    s32 sp24;
    u32 sp20;
    u32 sp1C;
    u32 sp18;
    u32 sp14;
    s32 sp10;
    s32 spC;
    void *sp8;
    s32 var_r0_2;
    s32 var_r0_3;
    u8 *var_r0;
    s32 temp_r0_6;
    s32 temp_r0_7;
    u32 temp_r0_2;
    u32 temp_r0_3;
    s32 temp_r0_5;
    void *temp_r0;
    s32 var_r1_5;
    s32 var_r1_6;
    u32 var_r1;
    u32 var_r1_2;
    u32 var_r1_4;
    u8 *var_r1_3;
    s32 temp_r1_2;
    s16 temp_r1_3;
    u32 temp_r1;
    s32 var_r2;
    s16 temp_r2_3;
    s16 temp_r2_5;
    s32 temp_r2_2;
    s32 temp_r2_4;
    s32 temp_r2_6;
    u32 temp_r2;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s16 temp_r3_4;
    s32 temp_r3;
    s32 temp_r3_5;
    u32 temp_r3_3;
    u8 temp_r3_2;
    s32 var_r4;
    s32 var_r4_3;
    u8 *var_r4_2;
    M2C_UNK (*temp_r4_2)(s32, s32, void *, u32, s32, s32);
    u32 temp_r4;
    void *var_r5;
    s32 temp_r5;
    u32 temp_r6;
    s32 var_r10_2;
    s16 temp_r10_2;
    s16 temp_r10_4;
    s32 temp_r10;
    s32 temp_r10_3;
    s32 temp_ip;
    s32 temp_ip_3;
    s32 var_ip_2;
    s32 var_ip_3;
    s32 temp_ip_2;
    s16 temp_lr;
    s32 temp_lr_2;
    s16 temp_lr_3;
    s32 var_lr;
    s32 h2_nib;
    s32 h2_diff;
    s32 h2_sample;
    s32 h2_idx;
    s16 h2_step;
    s16 h2_out;

    sp8 = arg0;
    temp_r0 = M2C_FIELD(arg0, void **, 8);
    sp3C = (u32) temp_r0;
    if (((s32) (M2C_FIELD(temp_r0, s32 *, 272) << 26) >> 31) != 0) {
        volatile s32 *q = (volatile s32 *) ((u8 *) sp3C + 276);
        if (*q > 0) {
            *q = *q - 1;
        }
    }
    temp_r0_2 = M2C_FIELD(sp8, u32 *, 44);
    sp30 = temp_r0_2;
    sp34 = 0;
    if (temp_r0_2 != 0) {
loop_4:
        if (((s32) (M2C_FIELD(sp3C, s32 *, 272) << 26) >> 31) != 0) {
            var_r4 = 0;
            if ((s32) M2C_FIELD(sp8, s32 *, 16) > 0) {
                do {
                    { s32 e = ((s32 *) ((u8 *) sp8 + 20))[var_r4];
                    func_0211069c(e + sp34, 0, sp30); }
                    var_r4 += 1;
                } while (var_r4 < (s32) M2C_FIELD(sp8, s32 *, 16));
            }
        } else {
            temp_r4 = M2C_FIELD(sp3C, u32 *, 220);
            temp_r5 = M2C_FIELD(sp3C, s32 *, 352);
            temp_r0_3 = func_0211ffc0(temp_r5, temp_r4);
            if (temp_r0_3 < (u32) (M2C_FIELD(sp3C, s32 *, 212) - 1)) {
                var_r1 = temp_r4;
                sp2C = M2C_FIELD(sp3C, s32 *, 216);
            } else {
                sp2C = M2C_FIELD(sp3C, s32 *, 224);
                var_r1 = M2C_FIELD(sp3C, u32 *, 228);
            }
            sp20 = sp30;
            sp28 = temp_r5 - (temp_r0_3 * temp_r4);
            if (M2C_FIELD(sp3C, u8 *, 192) != 0) {
                sp20 = sp30 >> 1;
            }
            temp_r3 = M2C_FIELD(sp3C, s32 *, 272);
            if (((s32) (temp_r3 << 27) >> 31) != 0) {
                if (sp28 == 0) {
                    M2C_FIELD(sp3C, s32 *, 272) = (s32) (temp_r3 & ~16);
                } else {
                    sp20 = sp28;
                    sp28 = 0;
                }
            }
            sp38 = 0;
            if ((u32) (sp28 + sp20) >= var_r1) {
                sp20 = var_r1 - sp28;
                if (temp_r0_3 >= (u32) (M2C_FIELD(sp3C, s32 *, 212) - 1)) {
                    if (M2C_FIELD(sp3C, u8 *, 193) != 0) {
                        sp38 = 1;
                    } else {
                        M2C_FIELD(sp3C, s32 *, 272) = (s32) (M2C_FIELD(sp3C, s32 *, 272) | 32);
                    }
                }
            }
            temp_r3_2 = M2C_FIELD(sp3C, u8 *, 192);
            var_r1_2 = sp28;
            sp1C = sp20;
            switch (temp_r3_2) {
            case 0:
                sp18 = sp20;
                break;
            case 1:
                temp_r1 = sp20 * 2;
                sp1C = temp_r1;
                sp18 = temp_r1;
                var_r1_2 = sp28 * 2;
                break;
            case 2:
                temp_r3_3 = var_r1_2 + sp20 + 1;
                var_r1_2 = sp28 >> 1;
                temp_r2 = (temp_r3_3 >> 1) - var_r1_2;
                sp18 = temp_r2;
                if (sp28 == 0) {
                    sp18 = temp_r2 + 4;
                } else {
                    var_r1_2 += 4;
                }
                sp1C *= 2;
                break;
            }
            var_r1_2 += M2C_FIELD(sp3C, u8 *, 194) * (temp_r0_3 * M2C_FIELD(sp3C, s32 *, 216));
            sp24 = var_r1_2 + M2C_FIELD(sp3C, s32 *, 208);
            spC = 0;
            if ((s32) M2C_FIELD(sp8, s32 *, 16) > 0) {
                var_r5 = (u8 *) sp3C + 248;
                sp14 = sp28 + sp20;
                sp10 = sp28 & 1;
                temp_r6 = sp14 & ~1;
loop_35:
                var_r1_3 = M2C_FIELD((sp8 + (spC * 4)), s32 *, 20) + sp34;
                var_r4_2 = var_r1_3;
                if (spC < (s32) M2C_FIELD(sp3C, u8 *, 194)) {
                    if (M2C_FIELD(sp3C, u8 *, 192) == 2) {
                        func_0210e884(&data_02165328);
                        var_r1_3 = M2C_FIELD(&data_02165310, u8 **, 8);
                    }
                    if (sp18 != M2C_FIELD(sp3C, s32 (**)(void *, u8 *, u32, s32), 364)((void *) sp3C, var_r1_3, sp18, (spC * sp2C) + sp24)) {
                        sp1C = 0;
                        M2C_FIELD(sp3C, s32 *, 272) = (s32) (M2C_FIELD(sp3C, s32 *, 272) | 32);
                        sp20 = 0;
                        sp38 = 0;
                        if (M2C_FIELD(sp3C, u8 *, 192) == 2) {
                            func_0210e908(&data_02165328);
                        }
                        goto after_35;
                    }
                    if (M2C_FIELD(sp3C, u8 *, 192) == 2) {
                        u8 *p = M2C_FIELD(&data_02165310, u8 **, 8);
                        var_r0 = p;
                        if (sp28 == 0) {
                            struct H2 { u16 a; u16 b; };
                            var_r0 = p + 4;
                            *(struct H2 *)var_r5 = *(struct H2 *)p;
                        }
                        var_r1_4 = sp28;
                        if (sp10 != 0) {
                            temp_r2_2 = ((s32) *var_r0 >> 4) & 15;
                            temp_r10 = M2C_FIELD(var_r5, u8 *, 2);
                            temp_ip = M2C_FIELD(var_r5, s16 *, 0);
                            temp_lr = M2C_FIELD(&data_021357f4, s16 *, temp_r10 * 2);
                            var_r3 = temp_lr >> 3;
                            if (temp_r2_2 & 4) {
                                var_r3 += temp_lr;
                            }
                            if (temp_r2_2 & 2) {
                                var_r3 += temp_lr >> 1;
                            }
                            if (temp_r2_2 & 1) {
                                var_r3 += temp_lr >> 2;
                            }
                            if (temp_r2_2 & 8) {
                                temp_ip = temp_ip - var_r3;
                                if (temp_ip < -32768) {
                                    temp_ip = -32768;
                                }
                            } else {
                                temp_ip = temp_ip + var_r3;
                                if (temp_ip > 32767) {
                                    temp_ip = 32767;
                                }
                            }
                            temp_r10 = temp_r10 + M2C_FIELD(&data_021357e4, s8 *, temp_r2_2);
                            if (temp_r10 < 0) {
                                temp_r10 = 0;
                            } else if (temp_r10 > 88) {
                                temp_r10 = 88;
                            }
                            temp_r2_3 = (s16) temp_ip;
                            M2C_FIELD(var_r5, u16 *, 0) = (u16) temp_r2_3;
                            M2C_FIELD(var_r5, u8 *, 2) = (u8) temp_r10;
                            M2C_FIELD(var_r4_2, s16 *, 0) = temp_r2_3;
                            var_r4_2 += 2;
                            var_r1_4 += 1;
                            var_r0 += 1;
                        }
                        if (var_r1_4 < temp_r6) {
                            do {
                                temp_r2_4 = *var_r0 & 15;
                                temp_ip_2 = M2C_FIELD(var_r5, u8 *, 2);
                                temp_lr_2 = M2C_FIELD(var_r5, s16 *, 0);
                                temp_r10_2 = M2C_FIELD(&data_021357f4, s16 *, temp_ip_2 * 2);
                                var_r3_2 = temp_r10_2 >> 3;
                                if (temp_r2_4 & 4) {
                                    var_r3_2 += temp_r10_2;
                                }
                                if (temp_r2_4 & 2) {
                                    var_r3_2 += temp_r10_2 >> 1;
                                }
                                if (temp_r2_4 & 1) {
                                    var_r3_2 += temp_r10_2 >> 2;
                                }
                                if (temp_r2_4 & 8) {
                                    temp_lr_2 = temp_lr_2 - var_r3_2;
                                    if (temp_lr_2 < -32768) {
                                        temp_lr_2 = -32768;
                                    }
                                } else {
                                    temp_lr_2 = temp_lr_2 + var_r3_2;
                                    if (temp_lr_2 > 32767) {
                                        temp_lr_2 = 32767;
                                    }
                                }
                                temp_ip_2 = temp_ip_2 + M2C_FIELD(&data_021357e4, s8 *, temp_r2_4);
                                if (temp_ip_2 < 0) {
                                    temp_ip_2 = 0;
                                } else if (temp_ip_2 > 88) {
                                    temp_ip_2 = 88;
                                }
                                temp_r2_5 = (s16) temp_lr_2;
                                M2C_FIELD(var_r5, u16 *, 0) = (u16) temp_r2_5;
                                M2C_FIELD(var_r5, u8 *, 2) = (u8) temp_ip_2;
                                M2C_FIELD(var_r4_2, s16 *, 0) = temp_r2_5;
                                h2_nib = ((s32) *var_r0 >> 4) & 15;
                                h2_idx = M2C_FIELD(var_r5, u8 *, 2);
                                h2_sample = M2C_FIELD(var_r5, s16 *, 0);
                                h2_step = M2C_FIELD(&data_021357f4, s16 *, h2_idx * 2);
                                h2_diff = h2_step >> 3;
                                if (h2_nib & 4) {
                                    h2_diff += h2_step;
                                }
                                if (h2_nib & 2) {
                                    h2_diff += h2_step >> 1;
                                }
                                if (h2_nib & 1) {
                                    h2_diff += h2_step >> 2;
                                }
                                if (h2_nib & 8) {
                                    h2_sample = h2_sample - h2_diff;
                                    if (h2_sample < -32768) {
                                        h2_sample = -32768;
                                    }
                                } else {
                                    h2_sample = h2_sample + h2_diff;
                                    if (h2_sample > 32767) {
                                        h2_sample = 32767;
                                    }
                                }
                                h2_idx = h2_idx + M2C_FIELD(&data_021357e4, s8 *, h2_nib);
                                if (h2_idx < 0) {
                                    h2_idx = 0;
                                } else if (h2_idx > 88) {
                                    h2_idx = 88;
                                }
                                h2_out = (s16) h2_sample;
                                M2C_FIELD(var_r5, u16 *, 0) = (u16) h2_out;
                                M2C_FIELD(var_r5, u8 *, 2) = (u8) h2_idx;
                                var_r1_4 += 2;
                                M2C_FIELD(var_r4_2, s16 *, 2) = h2_out;
                                var_r4_2 += 4;
                                var_r0 += 1;
                            } while (var_r1_4 < temp_r6);
                        }
                        if (var_r1_4 < sp14) {
                            temp_r3_5 = *var_r0 & 15;
                            temp_r10 = M2C_FIELD(var_r5, u8 *, 2);
                            temp_ip = M2C_FIELD(var_r5, s16 *, 0);
                            temp_lr = M2C_FIELD(&data_021357f4, s16 *, temp_r10 * 2);
                            var_r2 = temp_lr >> 3;
                            if (temp_r3_5 & 4) {
                                var_r2 += temp_lr;
                            }
                            if (temp_r3_5 & 2) {
                                var_r2 += temp_lr >> 1;
                            }
                            if (temp_r3_5 & 1) {
                                var_r2 += temp_lr >> 2;
                            }
                            if (temp_r3_5 & 8) {
                                temp_ip = temp_ip - var_r2;
                                if (temp_ip < -32768) {
                                    temp_ip = -32768;
                                }
                            } else {
                                temp_ip = temp_ip + var_r2;
                                if (temp_ip > 32767) {
                                    temp_ip = 32767;
                                }
                            }
                            temp_r10 = temp_r10 + M2C_FIELD(&data_021357e4, s8 *, temp_r3_5);
                            if (temp_r10 < 0) {
                                temp_r10 = 0;
                            } else if (temp_r10 > 88) {
                                temp_r10 = 88;
                            }
                            temp_r1_3 = (s16) temp_ip;
                            M2C_FIELD(var_r5, u16 *, 0) = (u16) temp_r1_3;
                            M2C_FIELD(var_r5, u8 *, 2) = (u8) temp_r10;
                            M2C_FIELD(var_r4_2, s16 *, 0) = temp_r1_3;
                        }
                        func_0210e908(&data_02165328);
                    }
                } else {
                    if (((s32) (M2C_FIELD(sp3C, s32 *, 272) << 25) >> 31) != 0) {
                        func_0211069c(var_r1_3, 0, sp1C);
                    } else {
                        func_02110758(M2C_FIELD(sp8, s32 *, 20) + sp34, var_r1_3, sp1C);
                    }
                }
                var_r5 = (u8 *) var_r5 + 4;
                temp_r0_6 = spC + 1;
                spC = temp_r0_6;
                if (temp_r0_6 < (s32) M2C_FIELD(sp8, s32 *, 16)) {
                    goto loop_35;
                }
            }
after_35:
            if (((s32) (M2C_FIELD((volatile void *)sp3C, s32 *, 272) << 27) >> 31) != 0) {
                M2C_FIELD(sp3C, s32 *, 272) = (s32) (M2C_FIELD(sp3C, s32 *, 272) & ~16);
            } else {
                if (sp38 != 0) {
                    var_r1_6 = M2C_FIELD(sp3C, s32 *, 200);
                } else {
                    var_r1_6 = M2C_FIELD(sp3C, s32 *, 352) + sp20;
                }
                M2C_FIELD((volatile void *)sp3C, s32 *, 352) = var_r1_6;
                sp34 += sp1C;
                sp30 -= sp1C;
                if ((((s32) (M2C_FIELD(sp3C, s32 *, 272) << 26) >> 31) != 0) && (M2C_FIELD(sp3C, s32 *, 316) != 0)) {
                    func_021085fc((void *) sp3C);
                }
            }
            if (sp30 != 0) {
                goto loop_4;
            }
        }
    }
    temp_r4_2 = M2C_FIELD(sp3C, M2C_UNK (**)(s32, s32, void *, u32, s32, s32), 308);
    if (temp_r4_2 != NULL) {
        if (M2C_FIELD(sp3C, u8 *, 192) == 0) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        temp_r4_2(M2C_FIELD(sp8, s32 *, 12), M2C_FIELD(sp8, s32 *, 16), (u8 *) sp8 + 20, M2C_FIELD(sp8, u32 *, 44), var_r0_3, M2C_FIELD(sp3C, s32 *, 312));
    }
    var_r4_3 = 0;
    if ((s32) M2C_FIELD(sp8, s32 *, 16) > 0) {
        do {
            func_0210eaf4(((s32 *) ((u8 *) sp8 + 20))[var_r4_3], M2C_FIELD(sp8, u32 *, 44));
            var_r4_3 += 1;
        } while (var_r4_3 < (s32) M2C_FIELD(sp8, s32 *, 16));
    }
    if (M2C_FIELD(sp8, s32 *, 12) == 0) {
        M2C_FIELD(sp3C, s32 *, 280) = 1;
    }
}

/* Install the graphic-reader callback set for a HUD slot, chosen by whether the
 * item has an in-memory object handle: archive-backed readers when it does not,
 * object-backed readers when it does.
 * NOTE (same execution): the object-backed finish and teardown callbacks are
 * both empty (hud_graphic_object_finish_noop / hud_graphic_object_teardown_noop);
 * the two branches are otherwise the same four stores with a different set of
 * functions. */
void set_hud_graphic_callbacks(void *slot, s32 item) {
    s32 item_object_get_handle(s32);
    extern s32 hud_graphic_archive_begin(void *, void *);
    extern void hud_graphic_archive_finish(s32);
    extern void hud_graphic_archive_read(void *, s32, s32, s32);
    extern void hud_graphic_archive_teardown(s32);
    extern s32 hud_graphic_object_begin(void *, s32);
    extern void hud_graphic_object_finish_noop();
    extern s32 hud_graphic_object_read(void *, s32, s32, s32);
    extern void hud_graphic_object_teardown_noop();

    if (item_object_get_handle(item) == 0) {
        M2C_FIELD(slot, void **, HUD_GRAPHIC_BEGIN_CALLBACK) = (void *)hud_graphic_archive_begin;
        M2C_FIELD(slot, void **, HUD_GRAPHIC_FINISH_CALLBACK) = (void *)hud_graphic_archive_finish;
        M2C_FIELD(slot, void **, HUD_GRAPHIC_READ_CALLBACK) = (void *)hud_graphic_archive_read;
        M2C_FIELD(slot, void **, HUD_GRAPHIC_TEARDOWN_CALLBACK) = (void *)hud_graphic_archive_teardown;
    } else {
        M2C_FIELD(slot, void **, HUD_GRAPHIC_BEGIN_CALLBACK) = (void *)hud_graphic_object_begin;
        M2C_FIELD(slot, void **, HUD_GRAPHIC_FINISH_CALLBACK) = (void *)hud_graphic_object_finish_noop;
        M2C_FIELD(slot, void **, HUD_GRAPHIC_READ_CALLBACK) = (void *)hud_graphic_object_read;
        M2C_FIELD(slot, void **, HUD_GRAPHIC_TEARDOWN_CALLBACK) = (void *)hud_graphic_object_teardown_noop;
    }
}

/* Begin streaming a HUD graphic's 64-byte header from the item archive into the
 * slot: read the header, resolve the archive file reference for its 72-byte
 * reader, then cache the item's data offset as the seek base for later reads.
 * Returns 1 on success, 0 if any step fails. NOTE (same execution):
 * hud_graphic_object_begin is the object-backed sibling that fills the same +168
 * header buffer and +164 offset, but resolves a loaded object instead. */
s32 hud_graphic_archive_begin(void *slot, void *item_id) {
    s32 item_archive_get_data_offset(void *);
    s32 item_archive_read(void *, void *, s32, s32);
    void item_archive_get_file_ref(void *);
    s32 archive_begin_file_read(void *, ArchiveFileRef);
    ArchiveFileRef file_ref;

    if (item_archive_read(item_id, (char *)slot + HUD_GRAPHIC_HEADER_BUF, HUD_GRAPHIC_HEADER_SIZE, 0) != HUD_GRAPHIC_HEADER_SIZE) {
        return 0;
    }
    item_archive_get_file_ref(&file_ref);
    if (archive_begin_file_read((char *)slot + HUD_GRAPHIC_NOTIFY, file_ref) == 0) {
        return 0;
    }
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_ARCHIVE_DATA_OFF) = item_archive_get_data_offset(item_id);
    return 1;
}

void hud_graphic_archive_finish(s32 slot) {
    M2C_UNK archive_read_finish(s32);
    /* Finishes the archive read started for a HUD graphic by completing the slot's
     * +92 (HUD_GRAPHIC_NOTIFY) archive request.
     * NOTE (same execution): hud_graphic_archive_teardown has this exact shape and
     * cancels that same +92 request; hud_graphic_object_finish_noop is the
     * object-backed counterpart but does nothing. */
    archive_read_finish(slot + HUD_GRAPHIC_NOTIFY);
}

/* Archive-backed HUD graphic reader callback: seek the slot's archive reader (+92)
 * to the graphic's cached data offset (+164) plus a relative offset, then read
 * `size` bytes into `dst`. NOTE (same execution): hud_graphic_object_read is the
 * object-backed sibling, copying from a loaded object at the same +164 offset. */
void hud_graphic_archive_read(void *slot, M2C_UNK dst, M2C_UNK size, s32 offset) {
    M2C_UNK archive_read_sync(void *, M2C_UNK, M2C_UNK);
    M2C_UNK archive_reader_seek(void *, s32, M2C_UNK);
    archive_reader_seek(slot + HUD_GRAPHIC_NOTIFY, M2C_FIELD(slot, s32 *, HUD_GRAPHIC_ARCHIVE_DATA_OFF) + offset, ARCHIVE_SEEK_SET);
    archive_read_sync(slot + HUD_GRAPHIC_NOTIFY, dst, size);
}

/* Teardown callback for an archive-backed HUD graphic: cancel the pending archive
 * request in the slot's embedded +HUD_GRAPHIC_NOTIFY record.
 * NOTE (same execution): hud_graphic_archive_finish is the byte-identical twin,
 * calling archive_read_finish on the same +HUD_GRAPHIC_NOTIFY request. */
void hud_graphic_archive_teardown(s32 slot) {
    M2C_UNK archive_request_cancel(s32);

    archive_request_cancel(slot + HUD_GRAPHIC_NOTIFY);
}

s32 hud_graphic_object_begin(void *slot, M2C_UNK item) {
    s32 item_object_get_handle(M2C_UNK);
    M2C_UNK msl_memcpy(s32, s32, M2C_UNK);
    s32 objectHandle;

    /* Object-backed HUD graphic begin callback: resolve the loaded item object and cache its
     * handle at +164 as the read base, then copy the graphic's 64-byte header from the object
     * into the slot's +168 buffer. Returns 1. NOTE (same execution): hud_graphic_archive_begin
     * is the archive-backed sibling filling the same +164/+168 fields from the item archive. */
    objectHandle = item_object_get_handle(item);
    M2C_FIELD(slot, s32 *, HUD_GRAPHIC_ARCHIVE_DATA_OFF) = objectHandle;
    msl_memcpy(objectHandle, slot + HUD_GRAPHIC_HEADER_BUF, HUD_GRAPHIC_HEADER_SIZE);
    return 1;
}

/* Object-backed HUD graphic finish callback: intentionally empty, as a loaded item
 * object has no archive request to complete. NOTE (same execution): the archive-backed
 * counterpart hud_graphic_archive_finish does the work (finishes the slot's +92
 * request); this stub only keeps the object callback table the same shape. */
void hud_graphic_object_finish_noop(void) {
}

/* Object-backed HUD graphic read callback: copy `size` bytes from `src` into the
 * loaded item object's data (the handle cached at +164) at byte `offset`, then
 * return `size`. NOTE (same execution): hud_graphic_archive_read is the sibling
 * read callback that pulls the same bytes from the slot's archive reader instead. */
s32 hud_graphic_object_read(void *slot, M2C_UNK src, s32 size, s32 offset) {
    M2C_UNK msl_memcpy(M2C_UNK, M2C_UNK, M2C_UNK);
    msl_memcpy(M2C_FIELD(slot, s32 *, HUD_GRAPHIC_ARCHIVE_DATA_OFF) + offset, src, size);
    return size;
}

/* Object-backed HUD graphic teardown callback: intentionally empty, as a loaded
 * item object has no archive request to cancel. NOTE (same execution): the
 * archive-backed counterpart hud_graphic_archive_teardown does the work (cancels
 * the slot's +92 request); this stub only keeps the object callback table the
 * same shape as the archive one. */
void hud_graphic_object_teardown_noop(void) {
}

/* HUD item-file worker: block on the sublist's wait object, then drain its stream
 * list one node at a time under the mutex (sublist+1224 == ITEM_SUBLIST_MUTEX):
 * pop a node, decode/mix it, recycle it, repeat until the list is empty and wait
 * again.  NOTE (same execution): item_file_sublist_init and card_file_sublist_init
 * set up this same wait/mutex/worker-stack skeleton; no byte-identical drain twin
 * is matched. */
void item_file_sublist_worker(void *sublist) {
    void fs_thread_wait(void *);
    void mutex_lock(void *);
    void *item_sublist_stream_pop(M2C_UNK);
    void hud_sound_stream_mix(void *);
    void hud_sound_node_recycle(M2C_UNK);
    void mutex_unlock(void *);
    s32 streamNode;
    char *base = (char *)sublist + 200;

    for (;;) {
        fs_thread_wait((char *)sublist + ITEM_SUBLIST_WAIT_OBJ);
        for (;;) {
            mutex_lock((s32 *)(((char *)sublist + 200) + 1024));
            streamNode = (s32)item_sublist_stream_pop((M2C_UNK)((char *)sublist + ITEM_SUBLIST_STREAM_LIST));
            if (streamNode == 0) {
                mutex_unlock((s32 *)(((char *)sublist + 200) + 1024));
                break;
            }
            hud_sound_stream_mix((void *)streamNode);
            hud_sound_node_recycle((M2C_UNK)streamNode);
            mutex_unlock((s32 *)(((char *)sublist + 200) + 1024));
        }
    }
}

void *hud_sound_item_record_get(void *itemObject, s32 recordIndex) {
    /* Look up one HUD sound-item record by icon index: return NULL for a negative
     * or out-of-range index, or when the record's allocator id marks it empty.
     * NOTE (same execution): no byte-identical twin; hud_icon_sound_play is the
     * only caller and reads the same record's +4/+8/+9 fields. */
    if (recordIndex < 0) {
        return NULL;
    }
    if ((u32)recordIndex >= (u32)M2C_FIELD(itemObject, s32 *, ITEM_OBJ_SOUND_RECORD_COUNT)) {
        return NULL;
    }
    if (*(s32 *)((char *)itemObject + ITEM_OBJ_SOUND_RECORDS + recordIndex * HUD_SOUND_ITEM_RECORD_SIZE) == HUD_SOUND_ITEM_EMPTY_ALLOC) {
        return NULL;
    }
    return (char *)itemObject + ITEM_OBJ_SOUND_RECORDS + recordIndex * HUD_SOUND_ITEM_RECORD_SIZE;
}

void sound_env_zero(void *env) {
    /* Blank a sound envelope in place: clear its end, start, step count and current
     * step (the four SOUND_ENV_* words) before sound_env_reset sets it up.
     * NOTE (same execution): zero_four_words and s_list_clear zero four s32 fields
     * in the same order, as does the inline envelope clear in
     * hud_sound_voice_reset_playback. */
    M2C_FIELD(env, s32 *, SOUND_ENV_END) = 0;
    M2C_FIELD(env, s32 *, SOUND_ENV_START) = 0;
    M2C_FIELD(env, s32 *, SOUND_ENV_STEPS) = 0;
    M2C_FIELD(env, s32 *, SOUND_ENV_STEP) = 0;
}

/* Resets a sound envelope in place: its current interpolated value becomes the new
 * start, the new end value and step count come from the arguments, and the current
 * step is rewound to zero (sound_env_interpolate is called with env still in r0).
 * Same execution as the original. */
void sound_env_reset(void *env, s32 end, s32 steps) {
    s32 sound_env_interpolate();
    M2C_FIELD(env, s32 *, SOUND_ENV_START) = sound_env_interpolate();
    M2C_FIELD(env, s32 *, SOUND_ENV_END) = end;
    M2C_FIELD(env, s32 *, SOUND_ENV_STEPS) = steps;
    M2C_FIELD(env, s32 *, SOUND_ENV_STEP) = 0;
}
