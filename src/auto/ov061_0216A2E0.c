/* 3 functions from 0x0216A2E0 to 0x0216A718 (ov061), found by ds-decomp. */
/* Overlay 061 entry thunk; the overlay's scene code lives in separate objects. */
#include "common.h"

#pragma thumb on
/* Overlay 061 entry point: a two-instruction veneer that tail-jumps to the
 * overlay's scene/event dispatcher, func_ov061_0216a2e8. */
void func_ov061_0216a2e0(void) {
    void func_ov061_0216a2e8();
    func_ov061_0216a2e8();
}

void func_ov061_0216a2e0(void);
#pragma thumb on

