/* 1 function from 0x0216A2E0 to 0x0216A2E8 (ov047), found by ds-decomp. */
/* Overlay 047 entry thunk; the overlay's scene code lives in separate objects. */
#include "common.h"

/* Source aliases: the game's symbols keep their original names for byte-exact
 * linking; these names make the entry thunk and its target readable. */
#define ov047_overlay_entry func_ov047_0216a2e0
#define ov047_event_dispatch func_ov047_0216a2e8

extern void func_ov047_0216a2e8(void);

#pragma thumb on
/* Overlay 047's entry trampoline: loads the address of the overlay's event
 * dispatcher into r3 and branches to it, passing the caller's arguments through
 * untouched.
 *
 * Same execution in every overlay: each ovNNN entry thunk is the same
 * register-indirect jump to that overlay's own event dispatcher (here
 * ov047_event_dispatch); only the target address differs. */
void func_ov047_0216a2e0(void) {
    register void (*dispatch)(void) asm("r3") = ov047_event_dispatch;
    dispatch();
}
