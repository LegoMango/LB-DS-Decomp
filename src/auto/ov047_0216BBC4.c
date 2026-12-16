/* 1 function from 0x0216BBC4 to 0x0216BBE4 (ov047 .init), found by ds-decomp. */
/* Overlay 047 static initializer: initializes the overlay's static buffer and registers its destructor with the C++ runtime. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov047_0216bc00[];
extern u8 data_ov047_0216bc08[];

#pragma section init begin

#pragma thumb on
/* Likely name: Overlay_StaticInit
 * Registers the overlay-local static object in data_ov047_*.  vector2u8_init
 * clears the embedded buffer and register_cleanup installs vector2u8_slot_00 as its
 * destructor (__cxa_atexit-style registration).
 */
void __sinit_ov047_0216bbc4(void) {
    vector2u8_init(data_ov047_0216bc00);
    register_cleanup(data_ov047_0216bc00, (void *)vector2u8_slot_00, data_ov047_0216bc08);
}
#pragma thumb off

#pragma section init end
