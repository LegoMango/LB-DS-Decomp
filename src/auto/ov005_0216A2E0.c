/* 3 functions from 0x0216A2E0 to 0x0216A774 (ov005), found by ds-decomp. */
/* Overlay 005 entry thunk; the overlay's scene code lives in separate objects. */
#include "common.h"

/* Overlay 005 event dispatcher, reached through the overlay entry thunk. */
#define ov005_event_dispatch func_ov005_0216a2e8

#pragma thumb on
/* Trampoline that invokes the overlay event dispatcher.
 * NOTE (same execution): like every overlay's entry trampoline (ov008, ov000,
 * ov002, ov090, ...), this just branches to its dispatcher; only the target differs. */
void ov005_overlay_entry(void) {
    extern void ov005_event_dispatch();
    ov005_event_dispatch();
}

#pragma thumb on

