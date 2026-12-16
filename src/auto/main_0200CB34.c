/* 70 functions from 0x0200C7AC to 0x0200D504 (main), found by ds-decomp. */
#include "common.h"

struct Cb34Obj {
    u8 pad[16];
    u8 color;
};
struct Cb34Ctx {
    u8 pad[4];
    struct Cb34Obj **list;
    u8 pad2[40];
    s32 index;
};

/* Same execution as the target: identical stores to list[0..2]->color and index.
   Only MWCC's register colouring of the first store differs (chain ptr r2 / byte
   r3 vs the target's r3 / r2); stmts 2/3 and the epilogue are byte-exact. */
#pragma scheduling on
void sim_owner_apply_dir_category(void *arg0, s32 arg1) {
    extern volatile u8 data_02142938[];
    struct Cb34Ctx *ctx = (struct Cb34Ctx *)arg0;
    register struct Cb34Obj *obj asm("r3");
    register u8 color asm("r2");
    color = data_02142938[arg1];
    obj = ctx->list[0];
    ctx->list[0]->color = color;
    ctx->list[1]->color = data_02142938[arg1];
    ctx->list[2]->color = data_02142938[arg1];
    ctx->index = arg1;
}
#pragma scheduling off
