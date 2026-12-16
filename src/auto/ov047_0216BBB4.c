/* 1 function from 0x0216BBB4 to 0x0216BBC4 (ov047), found by ds-decomp. */
/* Overlay 047 entry-point registration only; the dispatcher lives elsewhere in the overlay. */
#include "common.h"

/* Source alias: the game's symbol keeps its original name for byte-exact linking;
 * this name makes the registration readable. */
#define ov047_overlay_entry func_ov047_0216a2e0

extern void overlay_entry_point_set(void *);
extern void ov047_overlay_entry(void);

#pragma thumb on
/* Installs overlay 047's entry thunk as the active overlay entry point through
 * overlay_entry_point_set. NOTE (same execution): every ovNNN register veneer
 * (e.g. ov000_overlay_register, ov006_overlay_register, ov023_overlay_register)
 * runs the same one-call sequence, each passing its own overlay's entry thunk.
 */
void func_ov047_0216bbb4(void) {
    overlay_entry_point_set(&ov047_overlay_entry);
}
