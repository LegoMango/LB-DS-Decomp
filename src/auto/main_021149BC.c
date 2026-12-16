/* 16 functions from 0x02113BE8 to 0x02114A38 (main), found by ds-decomp. */
#include "common.h"
extern void (*sha1_transform_fn)(void *, s32, u32);

void hmac_compute(void *, void *, s32, void *, s32, void *);
extern u32 g_hmac_desc_templates[];
extern void sha1_init(void *);
extern void sha1_update(void *, s32, u32);

extern void sha1_final(void *, u8 *, u32, u32);

void func_021149bc(void *arg0) {
    u32 *src = (u32 *)67109520;
    u32 *dst = (u32 *)arg0;
    u16 divcnt;
    u16 sqrtcnt;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    divcnt = *(u16 *)67109504;
    dst[4] = *(u32 *)67109560;
    dst[5] = *(u32 *)67109564;
    sqrtcnt = *(u16 *)67109552;
    *(u16 *)&dst[6] = divcnt & 3;
    *((u16 *)&dst[6] + 1) = sqrtcnt & 1;
}

void func_021149fc(void *arg0) {
    struct Pair4 { s32 a, b, c, d; };
    u8 *dst = (u8 *)67109520;
    u8 *src = arg0;
    u16 a, b;
    *(struct Pair4 *)dst = *(struct Pair4 *)src;
    a = *(u16 *)(src + 24);
    b = *(u16 *)(src + 26);
    *(u16 *)(dst - 16) = a;
    *(u16 *)(dst + 32) = b;
    *(long long *)(dst + 40) = *(long long *)(src + 16);
}
