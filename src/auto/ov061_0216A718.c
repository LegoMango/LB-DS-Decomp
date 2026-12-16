/* 1 function from 0x0216A718 to 0x0216A738 (ov061 .init), found by ds-decomp. */
/* Overlay 061 static initializer: initializes the overlay's static buffer and registers its destructor with the C++ runtime. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

void vector2u8_init(void *);
void register_cleanup(void *, void *, void *);
void vector2u8_slot_00(void);

extern u8 data_ov061_0216a760[];
extern u8 data_ov061_0216a768[];

/* Readable aliases for overlay 061's standalone vector2u8, its shutdown-cleanup
   node and the .init routine that builds them. The linker/config symbols keep
   their data_ov061_* / __sinit_* names. NOTE (same execution): every overlay
   .init initializer runs the identical vector2u8_init/register_cleanup pair;
   only the object and node differ. */
#define g_ov061_vector2u8_static        data_ov061_0216a760
#define g_ov061_vector2u8_cleanup_node  data_ov061_0216a768
#define init_ov061_vector2u8_static_globals __sinit_ov061_0216a718

#pragma section init begin

#pragma thumb on
/* Constructs overlay 061's standalone vector2u8 static global g_ov061_vector2u8_static
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its cleanup node. NOTE (same execution): every overlay .init
   initializer runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_ov061_0216a718(void) {
    vector2u8_init(g_ov061_vector2u8_static);
    register_cleanup(g_ov061_vector2u8_static, (void *)vector2u8_slot_00, g_ov061_vector2u8_cleanup_node);
}
#pragma thumb off

#pragma section init end
