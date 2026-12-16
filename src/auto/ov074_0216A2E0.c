/* 3 functions from 0x0216A2E0 to 0x0216A830 (ov074), found by ds-decomp. */
/* Overlay 074 entry thunk; the overlay's scene code lives in separate objects. */
#include "common.h"

#pragma thumb on
/* Overlay 074 entry thunk: forwards the overlay context and script event to
 * ov074_target_dispatch. Same execution as the other ovNNN entry thunks. */
void func_ov074_0216a2e0(void *context, s32 event) {
    void ov074_target_dispatch(void *, s32);
    ov074_target_dispatch(context, event);
}
#pragma thumb on

