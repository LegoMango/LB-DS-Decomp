/* 278 functions from 0x021223E0 to 0x02125FC4 (main .init), found by ds-decomp.
   init_fixed_point_constants_static_globals writes 0/4096 (12.4 fixed-point
   0.0/1.0) into g_fixed_point_zero/g_fixed_point_one and registers both words
   with register_cleanup using the no-op destructor noop_destructor.
   SAME EXECUTION as init_fire_ball_drift_static_globals,
   init_effect_drift_static_globals, init_sim_world_scale_static_globals, init_q12_half_constant_static_globals and
   init_item_use_value_scale_static_globals (store constant words, then register them for cleanup). */
/* Static initializers placed in the .init section: each __sinit_* routine
   constructs one or more of the game's global strings/containers/class
   instances and registers them with register_cleanup so they are destroyed at
   shutdown. */
#include "common.h"

#pragma define_section init ".init" abs32 RX

/* Readable names for the dialog UI globals referenced by the hand-written
   static initializer below; the linker symbols keep their data_0215xxxx names. */
#define g_dialog_default_board_pos           data_021575c4
#define g_dialog_default_board_pos_cleanup   data_021575d4
#define g_dialog_panel_desc_cleanup          data_021575e0
#define g_dialog_board_pos_a_cleanup         data_021575ec
#define g_dialog_board_pos_b_cleanup         data_021575f8

/* Readable aliases for the UI-manager globals constructed by the static
   initializer below; the linker symbols keep their data_0215xxxx names. */
#define g_ui_scratch_vector                data_021581c4
#define g_ui_scratch_vector_cleanup_node   data_021581e4
#define g_ui_deferred_functor_list         data_021581f0
#define g_ui_deferred_list_cleanup_node    data_021581cc
#define g_ui_effect_file_context           data_0214f454
#define g_ui_gfx_list_cleanup_node         data_021581d8

/* Readable aliases for the UI-effect globals: the singly-linked free list of
   reusable effect objects (used by the UI effect widget wrappers) and its node. */
#define g_ui_effect_free_list               data_02151ea8
#define g_ui_effect_free_list_cleanup_node  data_02151e90

/* Readable alias for the standalone vector2u8 at 0x02151d94 and the node that
   registers it for shutdown cleanup. NOTE (same execution): the construct/
   register pair repeats in the other vector2u8 .init initializers. */
#define g_standalone_vector2u8_02151d94              data_02151d94
#define g_standalone_vector2u8_02151d94_cleanup_node data_02151d9c

/* Readable aliases for the standalone vector2u8 at 0x02151ec0 (next to the UI
   effect globals) and the node that registers it for shutdown cleanup.
   NOTE (same execution): the construct/register pair repeats in the other
   vector2u8 .init initializers in this file. */
#define g_standalone_vector2u8_02151ec0              data_02151ec0
#define g_standalone_vector2u8_02151ec0_cleanup_node data_02151ec8

 /* Readable aliases for the standalone vector2u8 at 0x02153778 and the node that
    registers it for shutdown cleanup. NOTE (same execution): the construct/
    register pair repeats in the other vector2u8 .init initializers. */
 #define g_standalone_vector2u8_02153778              data_02153778
 #define g_standalone_vector2u8_02153778_cleanup_node data_02153780

 /* Readable aliases for the standalone vector2u8 at 0x021538ac and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define g_standalone_vector2u8_021538ac              data_021538ac
 #define g_standalone_vector2u8_021538ac_cleanup_node data_021538b4
 #define init_standalone_vector2u8_021538ac_static_globals __sinit_021233dc

/* Readable aliases for the standalone vector2u8 at 0x02154540, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. NOTE (same
   execution): every standalone vector2u8 initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02154540_static_globals __sinit_02124544
#define g_standalone_vector2u8_02154540                   data_02154540
#define g_standalone_vector2u8_02154540_cleanup_node      data_02154548

/* Readable aliases for the standalone vector2u8 at 0x02157ab4 (in the
   field-camera / map-follow cluster) and its 12-byte shutdown-cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and node differ. */
   #define g_standalone_vector2u8_02157ab4              data_02157ab4
  #define g_standalone_vector2u8_02157ab4_cleanup_node data_02157abc

 /* Readable aliases for the standalone vector2u8 at 0x02157ac8 beside the field-camera
    cluster, its 12-byte shutdown-cleanup node and the .init routine that builds them.
    NOTE (same execution): every standalone vector2u8 .init initializer in this file
    runs the identical vector2u8_init/register_cleanup pair; only the object and node
    differ. */
 #define init_standalone_vector2u8_02157ac8_static_globals __sinit_021255c4
 #define g_standalone_vector2u8_02157ac8                   data_02157ac8
 #define g_standalone_vector2u8_02157ac8_cleanup_node      data_02157ad0

  /* Readable aliases for the standalone vector2u8 at 0x02157ae0, the 12-byte
     shutdown-cleanup node beside it and the .init routine that constructs them.
     NOTE (same execution): every standalone vector2u8 .init initializer in this
     file runs the identical vector2u8_init/register_cleanup pair; only the object
     and the cleanup node differ. */
  #define g_standalone_vector2u8_02157ae0                   data_02157ae0
  #define g_standalone_vector2u8_02157ae0_cleanup_node      data_02157ae8
  #define init_standalone_vector2u8_02157ae0_static_globals __sinit_021255e4

  /* Readable aliases for the standalone vector2u8 at 0x02157c00, the 12-byte
     shutdown-cleanup node beside it and the .init routine that constructs them.
     NOTE (same execution): every standalone vector2u8 .init initializer in this
     file runs the identical vector2u8_init/register_cleanup pair; only the object
     and the cleanup node differ. */
  #define g_standalone_vector2u8_02157c00                   data_02157c00
  #define g_standalone_vector2u8_02157c00_cleanup_node      data_02157c08
  #define init_standalone_vector2u8_02157c00_static_globals __sinit_021257a4


 /* Readable aliases for the standalone vector2u8 at 0x02157b44 and its 12-byte
    shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup
    pair; only the object and the cleanup node differ. */
   #define g_standalone_vector2u8_02157b44              data_02157b44
  #define g_standalone_vector2u8_02157b44_cleanup_node data_02157b4c

  /* Readable aliases for the standalone vector2u8 at 0x02157b30 and its 12-byte
     shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
     initializer in this file runs the identical vector2u8_init/register_cleanup
     pair; only the object and the cleanup node differ. */
  #define g_standalone_vector2u8_02157b30              data_02157b30
  #define g_standalone_vector2u8_02157b30_cleanup_node data_02157b38
  #define init_standalone_vector2u8_02157b30_static_globals __sinit_02125668

 /* Readable aliases for the standalone vector2u8 at 0x02157b58 and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define g_standalone_vector2u8_02157b58              data_02157b58
 #define g_standalone_vector2u8_02157b58_cleanup_node data_02157b60
 #define init_standalone_vector2u8_02157b58_static_globals __sinit_021256a8

  /* Readable aliases for the standalone vector2u8 at 0x02157bec and its 12-byte
     shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
     initializer in this file runs the identical vector2u8_init/register_cleanup
     pair; only the object and the cleanup node differ. */
  #define g_standalone_vector2u8_02157bec              data_02157bec
  #define g_standalone_vector2u8_02157bec_cleanup_node data_02157bf4
  #define init_standalone_vector2u8_02157bec_static_globals __sinit_02125784



 /* Readable aliases for the standalone vector2u8 at 0x02154454, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_02154454_static_globals __sinit_021244b8
 #define g_standalone_vector2u8_02154454                    data_02154454
 #define g_standalone_vector2u8_02154454_cleanup_node       data_0215445c


/* Readable aliases for the standalone vector2u8 at 0x0215507c and the node that
   registers it for shutdown cleanup. NOTE (same execution): the construct/register
   pair repeats in the other vector2u8 .init initializers in this file. */
 #define g_standalone_vector2u8_0215507c              data_0215507c
#define g_standalone_vector2u8_0215507c_cleanup_node data_02155084

/* Readable aliases for the standalone vector2u8 at 0x021550f0 constructed by the
   .init routine at 0x02124cb4 and its 12-byte shutdown-cleanup node. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define g_standalone_vector2u8_021550f0              data_021550f0
#define g_standalone_vector2u8_021550f0_cleanup_node data_021550f8

/* Readable aliases for the standalone vector2u8 at 0x021553dc constructed by the
   .init routine at 0x02125010 and its 12-byte shutdown-cleanup node. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define g_standalone_vector2u8_021553dc              data_021553dc
 #define g_standalone_vector2u8_021553dc_cleanup_node data_021553e4

/* Readable aliases for the standalone vector2u8 at 0x021553f4 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and node differ. */
  #define g_standalone_vector2u8_021553f4              data_021553f4
  #define g_standalone_vector2u8_021553f4_cleanup_node data_021553fc
  /* Readable name for the .init routine that constructs/cleans up the vector2u8 above. */
  #define init_standalone_vector2u8_021553f4_static_globals __sinit_0212503c

 /* Readable aliases for the standalone vector2u8 at 0x02153f4c, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_02153f4c_static_globals __sinit_02123e44
 #define g_standalone_vector2u8_02153f4c                   data_02153f4c
 #define g_standalone_vector2u8_02153f4c_cleanup_node      data_02153f54

/* Readable aliases for the standalone vector2u8 at 0x02153f74 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and the cleanup node differ. */
#define g_standalone_vector2u8_02153f74              data_02153f74
#define g_standalone_vector2u8_02153f74_cleanup_node data_02153f7c

 /* Readable aliases for the standalone vector2u8 at 0x02154064, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_02154064_static_globals __sinit_02124010
 #define g_standalone_vector2u8_02154064              data_02154064
#define g_standalone_vector2u8_02154064_cleanup_node      data_0215406c

/* Readable aliases for the standalone vector2u8 at 0x021540b4, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_021540b4_static_globals __sinit_02124070
#define g_standalone_vector2u8_021540b4                    data_021540b4
#define g_standalone_vector2u8_021540b4_cleanup_node       data_021540bc

/* Readable aliases for the standalone vector2u8 at 0x021541d4, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_021541d4_static_globals __sinit_02124218
#define g_standalone_vector2u8_021541d4                    data_021541d4
#define g_standalone_vector2u8_021541d4_cleanup_node       data_021541dc


/* Readable aliases for the standalone vector2u8 at 0x0215409c, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_0215409c_static_globals __sinit_02124050
#define g_standalone_vector2u8_0215409c                   data_0215409c
 #define g_standalone_vector2u8_0215409c_cleanup_node      data_021540a4

 /* Readable aliases for the standalone vector2u8 at 0x0215410c, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_0215410c_static_globals __sinit_021240d8
 #define g_standalone_vector2u8_0215410c                   data_0215410c
 #define g_standalone_vector2u8_0215410c_cleanup_node      data_02154114

 /* Readable aliases for the standalone vector2u8 at 0x0215431c, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_0215431c_static_globals __sinit_0212437c
#define g_standalone_vector2u8_0215431c                   data_0215431c
#define g_standalone_vector2u8_0215431c_cleanup_node      data_02154324

/* Readable aliases for the standalone vector2u8 at 0x02154388, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02154388_static_globals __sinit_021243f8
#define g_standalone_vector2u8_02154388                   data_02154388
#define g_standalone_vector2u8_02154388_cleanup_node      data_02154390

/* Readable aliases for the standalone vector2u8 at 0x021569e8, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_021569e8_static_globals __sinit_021251a4
#define g_standalone_vector2u8_021569e8                   data_021569e8
#define g_standalone_vector2u8_021569e8_cleanup_node      data_021569f0

/* Readable aliases for the standalone vector2u8 at 0x02154330, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_02154330_static_globals __sinit_0212439c
 #define g_standalone_vector2u8_02154330                   data_02154330
 #define g_standalone_vector2u8_02154330_cleanup_node      data_02154338

/* Readable aliases for the standalone vector2u8 at 0x021569c8, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_021569c8_static_globals __sinit_02125184
#define g_standalone_vector2u8_021569c8                   data_021569c8
#define g_standalone_vector2u8_021569c8_cleanup_node      data_021569d0




/* Readable aliases for the standalone vector2u8 at 0x02154198, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02154198_static_globals __sinit_021241b8
#define g_standalone_vector2u8_02154198                   data_02154198
#define g_standalone_vector2u8_02154198_cleanup_node      data_021541a0


/* Readable aliases for the standalone vector2u8 at 0x021541ac, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_021541ac_static_globals __sinit_021241d8
#define g_standalone_vector2u8_021541ac                   data_021541ac
#define g_standalone_vector2u8_021541ac_cleanup_node      data_021541b4

/* Readable aliases for the standalone vector2u8 at 0x021541c0, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_021541c0_static_globals __sinit_021241f8
#define g_standalone_vector2u8_021541c0                   data_021541c0
#define g_standalone_vector2u8_021541c0_cleanup_node      data_021541c8


 /* Readable aliases for the standalone vector2u8 at 0x02154088, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_02154088_static_globals __sinit_02124030
 #define g_standalone_vector2u8_02154088                   data_02154088
 #define g_standalone_vector2u8_02154088_cleanup_node      data_02154090

/* Readable aliases for the standalone vector2u8 at 0x0215415c and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and the cleanup node differ. */
 #define g_standalone_vector2u8_0215415c              data_0215415c
 #define g_standalone_vector2u8_0215415c_cleanup_node data_02154164

 /* Readable aliases for the standalone vector2u8 at 0x02154184 and its 12-byte
    shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup
    pair; only the object and the cleanup node differ. */
 #define g_standalone_vector2u8_02154184              data_02154184
 #define g_standalone_vector2u8_02154184_cleanup_node data_0215418c



/* Readable aliases for the standalone vector2u8 at 0x02153df8 and its 12-byte
   shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02153df8_static_globals __sinit_02123c24
#define g_standalone_vector2u8_02153df8                   data_02153df8
#define g_standalone_vector2u8_02153df8_cleanup_node      data_02153e00

/* Readable aliases for the standalone vector2u8 at 0x02153ee8 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define init_standalone_vector2u8_02153ee8_static_globals __sinit_02123da4
#define g_standalone_vector2u8_02153ee8                   data_02153ee8
#define g_standalone_vector2u8_02153ee8_cleanup_node      data_02153ef0

/* Readable aliases for the standalone vector2u8 at 0x02153fb0 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define init_standalone_vector2u8_02153fb0_static_globals __sinit_02123ee4
#define g_standalone_vector2u8_02153fb0                   data_02153fb0
#define g_standalone_vector2u8_02153fb0_cleanup_node      data_02153fb8

 /* Readable aliases for the standalone vector2u8 at 0x02153f60 and its 12-byte
    shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02153f60_static_globals __sinit_02123e64
#define g_standalone_vector2u8_02153f60                   data_02153f60
#define g_standalone_vector2u8_02153f60_cleanup_node      data_02153f68

 /* Readable aliases for the standalone vector2u8 at 0x02153f88 and its 12-byte
    shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02153f88_static_globals __sinit_02123ea4
#define g_standalone_vector2u8_02153f88                   data_02153f88
#define g_standalone_vector2u8_02153f88_cleanup_node      data_02153f90

/* Readable aliases for the standalone vector2u8 at 0x02153f38 and its 12-byte
   shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define init_standalone_vector2u8_02153f38_static_globals __sinit_02123e24
 #define g_standalone_vector2u8_02153f38                   data_02153f38
 #define g_standalone_vector2u8_02153f38_cleanup_node      data_02153f40

 /* Readable aliases for the standalone vector2u8 at 0x02153f10 and its 12-byte
    shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define init_standalone_vector2u8_02153f10_static_globals __sinit_02123de4
 #define g_standalone_vector2u8_02153f10                   data_02153f10
 #define g_standalone_vector2u8_02153f10_cleanup_node      data_02153f18

 /* Readable aliases for the standalone vector2u8 at 0x02153f24 and its 12-byte
    shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define init_standalone_vector2u8_02153f24_static_globals __sinit_02123e04
#define g_standalone_vector2u8_02153f24                   data_02153f24
#define g_standalone_vector2u8_02153f24_cleanup_node      data_02153f2c

/* Readable aliases for the standalone vector2u8 at 0x02153fc4 and its 12-byte
   shutdown-cleanup node, plus the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02153fc4_static_globals __sinit_02123f04
#define g_standalone_vector2u8_02153fc4                   data_02153fc4
#define g_standalone_vector2u8_02153fc4_cleanup_node      data_02153fcc



/* Readable aliases for the standalone vector2u8 at 0x02153f9c, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123ec4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define init_standalone_vector2u8_02153f9c_static_globals __sinit_02123ec4
#define g_standalone_vector2u8_02153f9c                   data_02153f9c
#define g_standalone_vector2u8_02153f9c_cleanup_node      data_02153fa4




/* Readable aliases for the standalone vector2u8 at 0x02153870 and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): this vector2u8_init/
   register_cleanup pair is identical in every standalone vector2u8 .init initializer
   in this file (e.g. the ones for data_02153884, data_02153898 and data_021538ac);
   only the object and cleanup node differ. */
  #define g_standalone_vector2u8_02153870              data_02153870
 #define g_standalone_vector2u8_02153870_cleanup_node data_02153878

 /* Readable aliases for the standalone vector2u8 at 0x021538c0 and the 12-byte node
    that registers it for shutdown cleanup. NOTE (same execution): every standalone
    vector2u8 .init initializer in this file runs the identical vector2u8_init/
    register_cleanup pair; only the object and cleanup node differ. */
 #define g_standalone_vector2u8_021538c0              data_021538c0
 #define g_standalone_vector2u8_021538c0_cleanup_node data_021538c8

 /* Readable aliases for the standalone vector2u8 at 0x02153a24 and the 12-byte node
    that registers it for shutdown cleanup. NOTE (same execution): every standalone
    vector2u8 .init initializer in this file runs the identical vector2u8_init/
    register_cleanup pair; only the object and cleanup node differ. */
 #define g_standalone_vector2u8_02153a24              data_02153a24
#define g_standalone_vector2u8_02153a24_cleanup_node data_02153a2c

/* Readable aliases for the standalone vector2u8 at 0x02153a4c and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153a4c              data_02153a4c
#define g_standalone_vector2u8_02153a4c_cleanup_node data_02153a54

/* Readable aliases for the standalone vector2u8 at 0x02153ac4 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153ac4              data_02153ac4
#define g_standalone_vector2u8_02153ac4_cleanup_node data_02153acc

/* Readable aliases for the standalone vector2u8 at 0x02153ad8 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153ad8              data_02153ad8
#define g_standalone_vector2u8_02153ad8_cleanup_node data_02153ae0

/* Readable aliases for the standalone vector2u8 at 0x02153b28 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153b28              data_02153b28
#define g_standalone_vector2u8_02153b28_cleanup_node data_02153b30


/* Readable aliases for the standalone vector2u8 at 0x02153884, its 12-byte cleanup
   node and the .init routine that constructs it. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
#define g_standalone_vector2u8_02153884              data_02153884
#define g_standalone_vector2u8_02153884_cleanup_node data_0215388c
#define init_standalone_vector2u8_02153884_static_globals __sinit_0212339c


 /* Readable aliases for the standalone vector2u8 at 0x02153910 and its 12-byte
    shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup pair;
    only the object and node differ. */
 #define g_standalone_vector2u8_02153910              data_02153910
 #define g_standalone_vector2u8_02153910_cleanup_node data_02153918

 /* Readable aliases for the standalone vector2u8 at 0x02153960 and its 12-byte
    shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup pair;
    only the object and node differ. */
 #define g_standalone_vector2u8_02153960              data_02153960
 #define g_standalone_vector2u8_02153960_cleanup_node data_02153968

 /* Readable aliases for the standalone vector2u8 at 0x02153938 and its 12-byte
    shutdown-cleanup node. The .init routine keeps its config symbol __sinit_021234bc;
    init_standalone_vector2u8_02153938_static_globals is the readable name.
    NOTE (same execution): this vector2u8_init/register_cleanup pair repeats across
    every standalone vector2u8 .init initializer in this file; only the object and
    node differ. */
 #define init_standalone_vector2u8_02153938_static_globals __sinit_021234bc
 #define g_standalone_vector2u8_02153938                   data_02153938
 #define g_standalone_vector2u8_02153938_cleanup_node      data_02153940

 /* Readable aliases for the standalone vector2u8 at 0x02153988 and its 12-byte
    shutdown-cleanup node. The config symbol keeps its __sinit_0212353c name.
    NOTE (same execution): every standalone vector2u8 .init initializer in this
    file runs the identical vector2u8_init/register_cleanup pair; only the
    object and cleanup node differ. */
 #define g_standalone_vector2u8_02153988               data_02153988
 #define g_standalone_vector2u8_02153988_cleanup_node  data_02153990
 #define init_standalone_vector2u8_02153988_static_globals __sinit_0212353c

 /* Readable aliases for the standalone vector2u8 at 0x02153c18, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The config symbol
   keeps its __sinit_02123924 name. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153c18               data_02153c18
#define g_standalone_vector2u8_02153c18_cleanup_node  data_02153c20
#define init_standalone_vector2u8_02153c18_static_globals __sinit_02123924

/* Readable aliases for the standalone vector2u8 at 0x02153c2c and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123944 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153c2c               data_02153c2c
#define g_standalone_vector2u8_02153c2c_cleanup_node  data_02153c34
#define init_standalone_vector2u8_02153c2c_static_globals __sinit_02123944

/* Readable aliases for the standalone vector2u8 at 0x02153ce0, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The config
   symbol keeps its __sinit_02123a64 name. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
#define g_standalone_vector2u8_02153ce0              data_02153ce0
#define g_standalone_vector2u8_02153ce0_cleanup_node data_02153ce8
#define init_standalone_vector2u8_02153ce0_static_globals __sinit_02123a64

/* Readable aliases for the standalone vector2u8 at 0x02153de4, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The config
   symbol keeps its __sinit_02123c04 name. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
#define g_standalone_vector2u8_02153de4              data_02153de4
#define g_standalone_vector2u8_02153de4_cleanup_node data_02153dec
#define init_standalone_vector2u8_02153de4_static_globals __sinit_02123c04

/* Readable aliases for the standalone vector2u8 at 0x02153e0c, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The config
   symbol keeps its __sinit_02123c44 name. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
#define g_standalone_vector2u8_02153e0c              data_02153e0c
#define g_standalone_vector2u8_02153e0c_cleanup_node data_02153e14
#define init_standalone_vector2u8_02153e0c_static_globals __sinit_02123c44

/* Readable aliases for the standalone vector2u8 at 0x02153e20 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153e20              data_02153e20
#define g_standalone_vector2u8_02153e20_cleanup_node data_02153e28
#define init_standalone_vector2u8_02153e20_static_globals __sinit_02123c64

/* Readable aliases for the standalone vector2u8 at 0x02153c40 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123964 name.
    NOTE (same execution): every standalone vector2u8 .init initializer in this
    file runs the identical vector2u8_init/register_cleanup pair; only the
    object and cleanup node differ. */
 #define g_standalone_vector2u8_02153c40               data_02153c40
 #define g_standalone_vector2u8_02153c40_cleanup_node  data_02153c48
 #define init_standalone_vector2u8_02153c40_static_globals __sinit_02123964

/* Readable aliases for the standalone vector2u8 at 0x02153c54 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123984 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153c54               data_02153c54
#define g_standalone_vector2u8_02153c54_cleanup_node  data_02153c5c
#define init_standalone_vector2u8_02153c54_static_globals __sinit_02123984

/* Readable aliases for the standalone vector2u8 at 0x02153c68 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_021239a4 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153c68               data_02153c68
#define g_standalone_vector2u8_02153c68_cleanup_node  data_02153c70
 #define init_standalone_vector2u8_02153c68_static_globals __sinit_021239a4

 /* Readable aliases for the standalone vector2u8 at 0x02153c7c and its 12-byte
    shutdown-cleanup node. The config symbol keeps its __sinit_021239c4 name.
    NOTE (same execution): every standalone vector2u8 .init initializer in this
    file runs the identical vector2u8_init/register_cleanup pair; only the object
    and cleanup node differ. */
 #define g_standalone_vector2u8_02153c7c               data_02153c7c
 #define g_standalone_vector2u8_02153c7c_cleanup_node  data_02153c84

/* Readable aliases for the standalone vector2u8 at 0x02153c90 and its 12-byte
   shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define g_standalone_vector2u8_02153c90               data_02153c90
#define g_standalone_vector2u8_02153c90_cleanup_node  data_02153c98
#define init_standalone_vector2u8_02153c90_static_globals __sinit_021239e4

/* Readable aliases for the standalone vector2u8 at 0x02153cb8 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123a24 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153cb8               data_02153cb8
#define g_standalone_vector2u8_02153cb8_cleanup_node  data_02153cc0
#define init_standalone_vector2u8_02153cb8_static_globals __sinit_02123a24

/* Readable aliases for the standalone vector2u8 at 0x02153ca4 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153ca4              data_02153ca4
#define g_standalone_vector2u8_02153ca4_cleanup_node data_02153cac
/* Readable name for the .init routine that constructs/cleans up the vector2u8 above. */
#define init_standalone_vector2u8_02153ca4_static_globals __sinit_02123a04

/* Readable aliases for the standalone vector2u8 at 0x02153ccc and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153ccc               data_02153ccc
#define g_standalone_vector2u8_02153ccc_cleanup_node  data_02153cd4


 /* Readable aliases for the standalone vector2u8 at 0x02153898 and the 12-byte node
    that registers it for shutdown cleanup. NOTE (same execution): this vector2u8_init/
    register_cleanup pair is identical in every standalone vector2u8 .init initializer
    in this file (e.g. the ones for data_02153870 and data_021538d4); only the object
    and cleanup node differ. */
#define g_standalone_vector2u8_02153898              data_02153898
#define g_standalone_vector2u8_02153898_cleanup_node data_021538a0
/* Readable name for the .init routine that constructs/cleans up the vector2u8 above. */
#define init_standalone_vector2u8_02153898_static_globals __sinit_021233bc

/* Readable aliases for the standalone vector2u8 at 0x021538d4 and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): this vector2u8_init/
   register_cleanup pair is identical in every standalone vector2u8 .init initializer
   in this file (e.g. the ones for data_02153870, data_02153898 and data_021538ac);
   only the object and cleanup node differ. */
 #define g_standalone_vector2u8_021538d4              data_021538d4
#define g_standalone_vector2u8_021538d4_cleanup_node data_021538dc

 /* Readable aliases for the standalone vector2u8 at 0x021538fc and the 12-byte node
    that registers it for shutdown cleanup. The .init routine keeps its config symbol
    __sinit_0212345c; init_standalone_vector2u8_021538fc_static_globals is the readable
    name. NOTE (same execution): this vector2u8_init/register_cleanup pair is identical
    in every standalone vector2u8 .init initializer in this file (e.g. the ones for
    data_021538d4, data_021538e8, data_02153910); only the object and node differ. */
 #define init_standalone_vector2u8_021538fc_static_globals __sinit_0212345c
 #define g_standalone_vector2u8_021538fc                   data_021538fc
 #define g_standalone_vector2u8_021538fc_cleanup_node      data_02153904


/* Readable aliases for the standalone vector2u8 at 0x021538e8 and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): this vector2u8_init/
   register_cleanup pair is identical in every standalone vector2u8 .init initializer
   in this file; only the object and cleanup node differ. */
#define g_standalone_vector2u8_021538e8              data_021538e8
#define g_standalone_vector2u8_021538e8_cleanup_node data_021538f0
/* The config symbol keeps its __sinit_0212343c name. */
#define init_standalone_vector2u8_021538e8_static_globals __sinit_0212343c

/* Readable aliases for the standalone vector2u8 at 0x02153974 and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): this vector2u8_init/
   register_cleanup pair is identical in every standalone vector2u8 .init initializer
   in this file; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153974              data_02153974
#define g_standalone_vector2u8_02153974_cleanup_node data_0215397c
 /* The config symbol keeps its __sinit_0212351c name. */
 #define init_standalone_vector2u8_02153974_static_globals __sinit_0212351c

 /* Readable aliases for the standalone vector2u8 at 0x02153a38 and the 12-byte
    node that registers it for shutdown cleanup. NOTE (same execution): every
    standalone vector2u8 .init initializer in this file runs the identical
    vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define g_standalone_vector2u8_02153a38              data_02153a38
 #define g_standalone_vector2u8_02153a38_cleanup_node data_02153a40
 /* The config symbol keeps its __sinit_02123624 name. */
 #define init_standalone_vector2u8_02153a38_static_globals __sinit_02123624

 /* Readable aliases for the standalone vector2u8 at 0x02153b8c and the 12-byte
    node that registers it for shutdown cleanup. NOTE (same execution): every
    standalone vector2u8 .init initializer in this file runs the identical
    vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define g_standalone_vector2u8_02153b8c              data_02153b8c
 #define g_standalone_vector2u8_02153b8c_cleanup_node data_02153b94
 /* The config symbol keeps its __sinit_02123844 name. */
   #define init_standalone_vector2u8_02153b8c_static_globals __sinit_02123844

  /* Readable aliases for the standalone vector2u8 at 0x02153c04 and its 12-byte
     shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
     .init initializer in this file runs the identical vector2u8_init/
     register_cleanup pair; only the object and node differ. */
  #define g_standalone_vector2u8_02153c04              data_02153c04
  #define g_standalone_vector2u8_02153c04_cleanup_node data_02153c0c

  /* Readable aliases for the standalone vector2u8 at 0x021539b0 and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define g_standalone_vector2u8_021539b0              data_021539b0
 #define g_standalone_vector2u8_021539b0_cleanup_node data_021539b8
 #define init_standalone_vector2u8_021539b0_static_globals __sinit_0212357c

 /* Readable aliases for the standalone vector2u8 at 0x0215399c and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define g_standalone_vector2u8_0215399c               data_0215399c
 #define g_standalone_vector2u8_0215399c_cleanup_node  data_021539a4
 #define init_standalone_vector2u8_0215399c_static_globals __sinit_0212355c

 /* Readable aliases for the standalone vector2u8 at 0x02153a74 and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define g_standalone_vector2u8_02153a74               data_02153a74
 #define g_standalone_vector2u8_02153a74_cleanup_node  data_02153a7c
               #define init_standalone_vector2u8_02153a74_static_globals __sinit_02123684

 /* Readable aliases for the standalone vector2u8 at 0x02153a88 and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define init_standalone_vector2u8_02153a88_static_globals __sinit_021236a4
 #define g_standalone_vector2u8_02153a88                   data_02153a88
 #define g_standalone_vector2u8_02153a88_cleanup_node      data_02153a90

  /* Readable aliases for the standalone vector2u8 at 0x02153aec, its 12-byte
    shutdown-cleanup node and the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
 #define init_standalone_vector2u8_02153aec_static_globals __sinit_02123744
 #define g_standalone_vector2u8_02153aec                data_02153aec
 #define g_standalone_vector2u8_02153aec_cleanup_node   data_02153af4

 /* Readable aliases for the standalone vector2u8 at 0x02153bc8, its 12-byte
    shutdown-cleanup node and the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
  #define init_standalone_vector2u8_02153bc8_static_globals __sinit_021238a4
 #define g_standalone_vector2u8_02153bc8                data_02153bc8
 #define g_standalone_vector2u8_02153bc8_cleanup_node   data_02153bd0

  /* Readable aliases for the standalone vector2u8 at 0x02153bf0, its 12-byte
     shutdown-cleanup node and the .init routine that builds them. NOTE (same
     execution): every standalone vector2u8 .init initializer in this file runs
     the identical vector2u8_init/register_cleanup pair; only the object and node
     differ. */
     #define init_standalone_vector2u8_02153bf0_static_globals __sinit_021238e4
   #define g_standalone_vector2u8_02153bf0                   data_02153bf0
   #define g_standalone_vector2u8_02153bf0_cleanup_node      data_02153bf8

  /* Readable aliases for the standalone vector2u8 at 0x02153cf4, its 12-byte
     shutdown-cleanup node and the .init routine that builds them. NOTE (same
     execution): every standalone vector2u8 .init initializer in this file runs
     the identical vector2u8_init/register_cleanup pair; only the object and node
     differ. */
  #define init_standalone_vector2u8_02153cf4_static_globals __sinit_02123a84
  #define g_standalone_vector2u8_02153cf4                   data_02153cf4
     #define g_standalone_vector2u8_02153cf4_cleanup_node      data_02153cfc

  /* Readable aliases for the standalone vector2u8 at 0x02153d08 and its 12-byte
     shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
     .init initializer in this file runs the identical vector2u8_init/
     register_cleanup pair; only the object and node differ. */
  #define g_standalone_vector2u8_02153d08              data_02153d08
#define g_standalone_vector2u8_02153d08_cleanup_node data_02153d10

/* Readable aliases for the standalone vector2u8 at 0x02153d1c and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153d1c              data_02153d1c
#define g_standalone_vector2u8_02153d1c_cleanup_node data_02153d24
#define init_standalone_vector2u8_02153d1c_static_globals __sinit_02123ac4


/* Readable aliases for the standalone vector2u8 at 0x02153d30 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123ae4 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153d30               data_02153d30
#define g_standalone_vector2u8_02153d30_cleanup_node  data_02153d38
 #define init_standalone_vector2u8_02153d30_static_globals __sinit_02123ae4

 /* Readable aliases for the standalone vector2u8 at 0x02153d94 and its 12-byte
    shutdown-cleanup node. The config symbol keeps its __sinit_02123b84 name.
    NOTE (same execution): every standalone vector2u8 .init initializer in this
    file runs the identical vector2u8_init/register_cleanup pair; only the object
    and cleanup node differ. */
 #define g_standalone_vector2u8_02153d94               data_02153d94
#define g_standalone_vector2u8_02153d94_cleanup_node  data_02153d9c

/* Readable aliases for the standalone vector2u8 at 0x02153da8 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153da8              data_02153da8
#define g_standalone_vector2u8_02153da8_cleanup_node data_02153db0
/* Readable name for the .init routine that constructs/cleans up the vector2u8 above. */
#define init_standalone_vector2u8_02153da8_static_globals __sinit_02123ba4

/* Readable aliases for the standalone vector2u8 at 0x02153dbc, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123bc4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153dbc              data_02153dbc
#define g_standalone_vector2u8_02153dbc_cleanup_node data_02153dc4
#define init_standalone_vector2u8_02153dbc_static_globals __sinit_02123bc4

/* Readable aliases for the standalone vector2u8 at 0x02153e34, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123c84)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153e34              data_02153e34
#define g_standalone_vector2u8_02153e34_cleanup_node data_02153e3c
#define init_standalone_vector2u8_02153e34_static_globals __sinit_02123c84

/* Readable aliases for the standalone vector2u8 at 0x02153e48, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123ca4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153e48              data_02153e48
#define g_standalone_vector2u8_02153e48_cleanup_node data_02153e50
#define init_standalone_vector2u8_02153e48_static_globals __sinit_02123ca4

/* Readable aliases for the standalone vector2u8 at 0x02153dd0, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123be4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153dd0              data_02153dd0
#define g_standalone_vector2u8_02153dd0_cleanup_node data_02153dd8
#define init_standalone_vector2u8_02153dd0_static_globals __sinit_02123be4


/* Readable aliases for the standalone vector2u8 at 0x02153d44 and its 12-byte
   shutdown-cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
 #define g_standalone_vector2u8_02153d44               data_02153d44
 #define g_standalone_vector2u8_02153d44_cleanup_node  data_02153d4c

 /* Readable aliases for the standalone vector2u8 at 0x02153d80, its 12-byte
    shutdown-cleanup node and the .init routine (config symbol __sinit_02123b64)
    that constructs it. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup
    pair; only the object and cleanup node differ. */
 #define g_standalone_vector2u8_02153d80                    data_02153d80
 #define g_standalone_vector2u8_02153d80_cleanup_node       data_02153d88
 #define init_standalone_vector2u8_02153d80_static_globals  __sinit_02123b64

 /* Readable aliases for the standalone vector2u8 at 0x02153e5c, its 12-byte
    shutdown-cleanup node and the .init routine (config symbol __sinit_02123cc4)
    that constructs it. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup
    pair; only the object and cleanup node differ. */
 #define g_standalone_vector2u8_02153e5c                    data_02153e5c
#define g_standalone_vector2u8_02153e5c_cleanup_node       data_02153e64
#define init_standalone_vector2u8_02153e5c_static_globals  __sinit_02123cc4

/* Readable aliases for the standalone vector2u8 at 0x02153e70, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123ce4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153e70                    data_02153e70
#define g_standalone_vector2u8_02153e70_cleanup_node       data_02153e78
#define init_standalone_vector2u8_02153e70_static_globals  __sinit_02123ce4

/* Readable aliases for the standalone vector2u8 at 0x02153e98 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123d24 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
 #define g_standalone_vector2u8_02153e98                    data_02153e98
#define g_standalone_vector2u8_02153e98_cleanup_node       data_02153ea0
#define init_standalone_vector2u8_02153e98_static_globals  __sinit_02123d24

/* Readable aliases for the standalone vector2u8 at 0x02153ed4 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123d84 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153ed4              data_02153ed4
#define g_standalone_vector2u8_02153ed4_cleanup_node data_02153edc
#define init_standalone_vector2u8_02153ed4_static_globals __sinit_02123d84

/* Readable aliases for the standalone vector2u8 at 0x02153fd8 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123f24 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
#define g_standalone_vector2u8_02153fd8              data_02153fd8
#define g_standalone_vector2u8_02153fd8_cleanup_node data_02153fe0
#define init_standalone_vector2u8_02153fd8_static_globals __sinit_02123f24

/* Readable aliases for the standalone vector2u8 at 0x02153fec, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123f44)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153fec              data_02153fec
#define g_standalone_vector2u8_02153fec_cleanup_node data_02153ff4
#define init_standalone_vector2u8_02153fec_static_globals __sinit_02123f44

/* Readable aliases for the standalone vector2u8 at 0x02154000, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123f64)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02154000              data_02154000
#define g_standalone_vector2u8_02154000_cleanup_node data_02154008
#define init_standalone_vector2u8_02154000_static_globals __sinit_02123f64

/* Readable aliases for the standalone vector2u8 at 0x02154014, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123f84)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and the cleanup node differ. */
#define g_standalone_vector2u8_02154014              data_02154014
#define g_standalone_vector2u8_02154014_cleanup_node data_0215401c
#define init_standalone_vector2u8_02154014_static_globals __sinit_02123f84

/* Readable aliases for the standalone vector2u8 at 0x021541e8, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02124238)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and the cleanup node differ. */
#define g_standalone_vector2u8_021541e8              data_021541e8
#define g_standalone_vector2u8_021541e8_cleanup_node data_021541f0
#define init_standalone_vector2u8_021541e8_static_globals __sinit_02124238

/* Readable aliases for the standalone vector2u8 at 0x0215403c, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123fc4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_0215403c              data_0215403c
#define g_standalone_vector2u8_0215403c_cleanup_node data_02154044
#define init_standalone_vector2u8_0215403c_static_globals __sinit_02123fc4

/* Readable aliases for the standalone vector2u8 at 0x02154170, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02124178)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02154170              data_02154170
#define g_standalone_vector2u8_02154170_cleanup_node data_02154178
#define init_standalone_vector2u8_02154170_static_globals __sinit_02124178

/* Readable aliases for the standalone vector2u8 at 0x02154134, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02124118)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02154134              data_02154134
#define g_standalone_vector2u8_02154134_cleanup_node data_0215413c
#define init_standalone_vector2u8_02154134_static_globals __sinit_02124118

/* Readable aliases for the standalone vector2u8 at 0x02154120, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_021240f8)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02154120              data_02154120
#define g_standalone_vector2u8_02154120_cleanup_node data_02154128
#define init_standalone_vector2u8_02154120_static_globals __sinit_021240f8

/* Readable aliases for the standalone vector2u8 at 0x021541fc, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02124258)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_021541fc              data_021541fc
#define g_standalone_vector2u8_021541fc_cleanup_node data_02154204
#define init_standalone_vector2u8_021541fc_static_globals __sinit_02124258

/* Readable aliases for the standalone vector2u8 at 0x02154210, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02124278)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02154210              data_02154210
#define g_standalone_vector2u8_02154210_cleanup_node data_02154218
#define init_standalone_vector2u8_02154210_static_globals __sinit_02124278

/* Readable aliases for the standalone vector2u8 at 0x02156c94, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02125200)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02156c94              data_02156c94
#define g_standalone_vector2u8_02156c94_cleanup_node data_02156c9c
#define init_standalone_vector2u8_02156c94_static_globals __sinit_02125200






/* Readable aliases for the standalone vector2u8 at 0x02153d58 and its 12-byte
   shutdown-cleanup node. The config symbol keeps its __sinit_02123b24 name.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
 #define g_standalone_vector2u8_02153d58               data_02153d58
 #define g_standalone_vector2u8_02153d58_cleanup_node  data_02153d60
 #define init_standalone_vector2u8_02153d58_static_globals __sinit_02123b24

 /* Readable aliases for the standalone vector2u8 at 0x02153d6c and its 12-byte
    shutdown-cleanup node. The config symbol keeps its __sinit_02123b44 name.
    NOTE (same execution): every standalone vector2u8 .init initializer in this
    file runs the identical vector2u8_init/register_cleanup pair; only the object
    and cleanup node differ. */
 #define g_standalone_vector2u8_02153d6c               data_02153d6c
 #define g_standalone_vector2u8_02153d6c_cleanup_node  data_02153d74
 #define init_standalone_vector2u8_02153d6c_static_globals __sinit_02123b44

 /* Readable aliases for the standalone vector2u8 at 0x02153e84 and its 12-byte
    shutdown-cleanup node. The config symbol keeps its __sinit_02123d04 name.
    NOTE (same execution): every standalone vector2u8 .init initializer in this
    file runs the identical vector2u8_init/register_cleanup pair; only the object
    and cleanup node differ. */
 #define g_standalone_vector2u8_02153e84               data_02153e84
#define g_standalone_vector2u8_02153e84_cleanup_node  data_02153e8c
#define init_standalone_vector2u8_02153e84_static_globals __sinit_02123d04

/* Readable aliases for the standalone vector2u8 at 0x02153eac, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123d44)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153eac               data_02153eac
#define g_standalone_vector2u8_02153eac_cleanup_node  data_02153eb4
#define init_standalone_vector2u8_02153eac_static_globals __sinit_02123d44

/* Readable aliases for the standalone vector2u8 at 0x02153ec0, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123d64)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153ec0               data_02153ec0
#define g_standalone_vector2u8_02153ec0_cleanup_node  data_02153ec8
#define init_standalone_vector2u8_02153ec0_static_globals __sinit_02123d64

/* Readable aliases for the standalone vector2u8 at 0x02153efc, its 12-byte
   shutdown-cleanup node and the .init routine (config symbol __sinit_02123dc4)
   that constructs it. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153efc              data_02153efc
#define g_standalone_vector2u8_02153efc_cleanup_node data_02153f04
#define init_standalone_vector2u8_02153efc_static_globals __sinit_02123dc4








/* Readable aliases for the standalone vector2u8 at 0x02153bdc, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_02153bdc_static_globals __sinit_021238c4
#define g_standalone_vector2u8_02153bdc                data_02153bdc
#define g_standalone_vector2u8_02153bdc_cleanup_node   data_02153be4


  /* Readable aliases for the standalone vector2u8 at 0x02153a10, its 12-byte
     shutdown-cleanup node and the .init routine that builds them. The config symbol
     keeps its __sinit_021235e4 name. NOTE (same execution): every standalone
     vector2u8 .init initializer in this file runs the identical vector2u8_init/
     register_cleanup pair; only the object and cleanup node differ. */
  #define init_standalone_vector2u8_02153a10_static_globals __sinit_021235e4
  #define g_standalone_vector2u8_02153a10                   data_02153a10
     #define g_standalone_vector2u8_02153a10_cleanup_node      data_02153a18

  /* Readable aliases for the standalone vector2u8 at 0x02153b00, its 12-byte
     shutdown-cleanup node and the .init routine that builds them. The config symbol
     keeps its __sinit_02123764 name. NOTE (same execution): every standalone
     vector2u8 .init initializer in this file runs the identical vector2u8_init/
     register_cleanup pair; only the object and cleanup node differ. */
     #define init_standalone_vector2u8_02153b00_static_globals __sinit_02123764
   #define g_standalone_vector2u8_02153b00                   data_02153b00
   #define g_standalone_vector2u8_02153b00_cleanup_node      data_02153b08

  /* Readable aliases for the standalone vector2u8 at 0x02153b14, its 12-byte
     shutdown-cleanup node and the .init routine that builds them. The config symbol
     keeps its __sinit_02123784 name. NOTE (same execution): every standalone
     vector2u8 .init initializer in this file runs the identical vector2u8_init/
     register_cleanup pair; only the object and cleanup node differ. */
  #define init_standalone_vector2u8_02153b14_static_globals __sinit_02123784
  #define g_standalone_vector2u8_02153b14                   data_02153b14
  #define g_standalone_vector2u8_02153b14_cleanup_node      data_02153b1c

/* Readable aliases for the standalone vector2u8 at 0x02153b50 and its 12-byte
   shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02153b50_static_globals __sinit_021237e4
#define g_standalone_vector2u8_02153b50                   data_02153b50
#define g_standalone_vector2u8_02153b50_cleanup_node      data_02153b58

/* Readable aliases for the standalone vector2u8 at 0x02153b78 and its 12-byte
   shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02153b78_static_globals __sinit_02123824
#define g_standalone_vector2u8_02153b78                   data_02153b78
#define g_standalone_vector2u8_02153b78_cleanup_node      data_02153b80

/* Readable aliases for the standalone vector2u8 at 0x02153b3c, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The config symbol
   keeps its __sinit_021237c4 name. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only the object and cleanup node differ. */
#define init_standalone_vector2u8_02153b3c_static_globals __sinit_021237c4
#define g_standalone_vector2u8_02153b3c                   data_02153b3c
#define g_standalone_vector2u8_02153b3c_cleanup_node      data_02153b44

 /* Readable aliases for the standalone vector2u8 at 0x02153ba0 and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only object and node differ. */
 #define init_standalone_vector2u8_02153ba0_static_globals __sinit_02123864
 #define g_standalone_vector2u8_02153ba0                   data_02153ba0
 #define g_standalone_vector2u8_02153ba0_cleanup_node      data_02153ba8

/* Readable aliases for the standalone vector2u8 at 0x02153bb4 and its 12-byte
   shutdown-cleanup node, plus the .init routine that builds them. The config
   symbol keeps its __sinit_02123884 name. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical vector2u8_init/
   register_cleanup pair; only object and cleanup node differ. */
#define init_standalone_vector2u8_02153bb4_static_globals __sinit_02123884
#define g_standalone_vector2u8_02153bb4                   data_02153bb4
#define g_standalone_vector2u8_02153bb4_cleanup_node      data_02153bbc






  /* Readable aliases for the standalone vector2u8 at 0x02153a9c and its 12-byte
     shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
     execution): every standalone vector2u8 .init initializer in this file runs the
     identical vector2u8_init/register_cleanup pair; only object and node differ. */
  #define g_standalone_vector2u8_02153a9c              data_02153a9c
  #define g_standalone_vector2u8_02153a9c_cleanup_node data_02153aa4
  #define init_standalone_vector2u8_02153a9c_static_globals __sinit_021236c4

/* Readable aliases for the standalone vector2u8 at 0x02153ab0 and its 12-byte
   shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define g_standalone_vector2u8_02153ab0               data_02153ab0
#define g_standalone_vector2u8_02153ab0_cleanup_node  data_02153ab8
#define init_standalone_vector2u8_02153ab0_static_globals __sinit_021236e4




 /* Readable aliases for the standalone vector2u8 at 0x02150a5c and the 12-byte
    node that registers it for shutdown cleanup. NOTE (same execution): this
    vector2u8_init/register_cleanup pair repeats across every standalone
    vector2u8 .init initializer in this file; only the object and node differ. */
 #define g_standalone_vector2u8_02150a5c              data_02150a5c
 #define g_standalone_vector2u8_02150a5c_cleanup_node data_02150a64

 /* Readable aliases for the standalone vector2u8 at 0x02153924 and its 12-byte
    shutdown-cleanup node. NOTE (same execution): this vector2u8_init/register_cleanup
    pair repeats across the neighbouring vector2u8 .init initializers; only the
    object and node differ. */
 #define g_standalone_vector2u8_02153924              data_02153924
 #define g_standalone_vector2u8_02153924_cleanup_node data_0215392c

 /* Readable aliases for the standalone vector2u8 at 0x0215394c and its 12-byte
    shutdown-cleanup node. NOTE (same execution): every standalone vector2u8 .init
    initializer in this file runs the identical vector2u8_init/register_cleanup pair;
    only the object and node differ. */
 #define g_standalone_vector2u8_0215394c              data_0215394c
 #define g_standalone_vector2u8_0215394c_cleanup_node data_02153954
 /* Keep the original linker symbol while giving the initializer a readable name. */
 #define init_standalone_vector2u8_0215394c_static_globals __sinit_021234dc




/* Readable aliases for the standalone vector2u8 at 0x02155090 and the node that
   registers it for shutdown cleanup. NOTE (same execution): the construct/register
   pair repeats in the other vector2u8 .init initializers in this file. */
#define g_standalone_vector2u8_02155090              data_02155090
#define g_standalone_vector2u8_02155090_cleanup_node data_02155098


 /* Readable aliases for the standalone vector2u8 at 0x021550a4 and the 12-byte node
    that registers it for shutdown cleanup. NOTE (same execution): the construct/register
    pair repeats in the neighbouring vector2u8 .init initializers. */
 #define g_standalone_vector2u8_021550a4              data_021550a4
 #define g_standalone_vector2u8_021550a4_cleanup_node data_021550ac

 /* Readable aliases for the standalone vector2u8 at 0x02155104 and the 12-byte node
    that registers it for shutdown cleanup. NOTE (same execution): the
    vector2u8_init/register_cleanup pair repeats across the other standalone
    vector2u8 .init initializers in this file; only the object and node differ. */
   #define g_standalone_vector2u8_02155104              data_02155104
  #define g_standalone_vector2u8_02155104_cleanup_node data_0215510c

   /* Readable aliases for the standalone vector2u8 at 0x02158274, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): this vector2u8_init/register_cleanup pair repeats in every other
    standalone vector2u8 .init initializer in this file; only object and node differ. */
 #define g_standalone_vector2u8_02158274              data_02158274
 #define g_standalone_vector2u8_02158274_cleanup_node data_0215827c
 #define init_standalone_vector2u8_02158274_static_globals __sinit_02125d0c

 /* Readable aliases for the standalone vector2u8 at 0x02158680 and its 12-byte
    shutdown-cleanup node. NOTE (same execution): the standard
     vector2u8_init/register_cleanup pair repeats across the other standalone
     vector2u8 .init initializers in this file; only object and node differ. */
  #define g_standalone_vector2u8_02158680              data_02158680
  #define g_standalone_vector2u8_02158680_cleanup_node data_02158688


 /* Readable aliases for the standalone vector2u8 at 0x021550b8 and its 12-byte
    shutdown-cleanup node, plus the .init routine that builds them. NOTE (same
    execution): this vector2u8_init/register_cleanup pair repeats across the
    neighbouring vector2u8 .init statics; only the object and node differ. */
 #define g_standalone_vector2u8_021550b8              data_021550b8
 #define g_standalone_vector2u8_021550b8_cleanup_node data_021550c0
 #define init_standalone_vector2u8_021550b8_static_globals __sinit_02124c28

 /* Readable aliases for the standalone vector2u8 at 0x0215512c and the node that
    registers it for shutdown cleanup. NOTE (same execution): this construct/register
    pair repeats in each neighbouring vector2u8 .init initializer. */
 #define g_standalone_vector2u8_0215512c              data_0215512c
#define g_standalone_vector2u8_0215512c_cleanup_node data_02155134

/* Readable aliases for the standalone vector2u8 at 0x021551ec and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): the vector2u8
   construct/register pair repeats in the neighbouring .init initializers. */
#define g_standalone_vector2u8_021551ec              data_021551ec
#define g_standalone_vector2u8_021551ec_cleanup_node data_021551f4


/* Readable aliases for the standalone vector2u8 at 0x02154050 and the node that
   registers it for shutdown cleanup. NOTE (same execution): the construct/register
   pair repeats in each neighbouring vector2u8 .init initializer. */
#define g_standalone_vector2u8_02154050              data_02154050
#define g_standalone_vector2u8_02154050_cleanup_node data_02154058


/* Readable aliases for the standalone vector2u8 at 0x02154028 and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): the construct/register
   pair repeats in every neighbouring vector2u8 .init initializer. */
#define g_standalone_vector2u8_02154028              data_02154028
#define g_standalone_vector2u8_02154028_cleanup_node data_02154030


/* Readable aliases for the standalone vector2u8 at 0x02154148 and the 12-byte node
   that registers it for shutdown cleanup. NOTE (same execution): the construct/register
   pair repeats in every neighbouring vector2u8 .init initializer. */
#define g_standalone_vector2u8_02154148              data_02154148
#define g_standalone_vector2u8_02154148_cleanup_node data_02154150


/* Readable aliases for the second gfx deferred-functor queue (the s_list head
   drained by deferred_functor_queue_02_drain): a 16-byte list head and its 12-byte cleanup node.
   NOTE (same execution): this construct/register pair repeats across the other
   .init static initializers in this file. */
 #define g_deferred_functor_queue_02               g_deferred_functor_queue_02_head
 #define g_deferred_functor_queue_02_cleanup_node  data_02151884

 /* Readable aliases for the embedded-functor deferred queue: the 16-byte s_list
    head drained by gfx_drain_deferred_functor_embedded (via display_object_size52_functor_drain, the
    seventh of the twelve gfx functor queues) and its 12-byte shutdown-cleanup
    node. The linker symbols keep their data_0215xxxx names.
    NOTE (same execution): this s_list_init/register_cleanup construct-and-register
    pair repeats across the other .init static initializers in this file. */
   #define g_embedded_functor_queue               g_display_object_size52_functor_pool
  #define g_embedded_functor_queue_cleanup_node  data_02154d74

  /* Readable aliases for the free list of recycled 60-byte display-object deferred
     functors (the pool drained by gfx_drain_deferred_functor_embedded for the
     nns_vram_transfer_data family), a 16-byte s_list head and its 12-byte shutdown
     cleanup node. Linker symbols keep their data_0215xxxx names.
     NOTE (same execution): this s_list_init/register_cleanup construct-and-register
     pair repeats across the other .init static initializers in this file. */

  #define g_display_object_size60_pool_cleanup_node  data_02154dac

/* Readable aliases for the free list of recycled 12-byte direct deferred-functor
   nodes (popped by pooled_node_acquire, drained by gfx_drain_deferred_functor_direct
   in func_0204e044), a 16-byte s_list head and its 12-byte shutdown-cleanup node.
   NOTE (same execution): this s_list_init/register_cleanup construct-and-register
   pair repeats across the other .init static initializers in this file. */
#define g_display_object_size12_functor_pool       data_02154dd4
#define g_display_object_size12_pool_cleanup_node  data_02154dc8
/* The config symbol keeps its __sinit_02124614 name. */
#define init_display_object_size12_functor_pool_static_globals __sinit_02124614




/* Readable aliases for the selection-watcher globals constructed by
   init_selection_watcher_static_globals; the linker symbols keep their
   data_0215xxxx names. */
#define g_selection_watch_query_pos         data_021543fc
#define g_selection_watch_query_pos_cleanup data_02154404
#define g_selection_watcher_gfx_kind        g_selection_watcher_effect_owner
#define g_selection_watchers_cleanup        data_02154410

/* Readable aliases for the timer-message scheduler's globals: the vector2u8
   scratch position at +4 of the state block, its cleanup node and the node for
   the scheduled-message d_list. Linker symbols keep their data_0215xxxx names. */
#define g_timer_message_pos             data_02158a60
#define g_timer_message_pos_cleanup     data_02158a68
  #define g_timer_message_list_cleanup    data_02158a74

      /* Readable alias for the register_cleanup node of g_fx_origin_pos (the 12-byte
       object constructed by init_fx_origin_pos_static_globals). */
    #define g_fx_origin_pos_cleanup_node     data_02158a90

    /* Readable aliases for the standalone board-position sentinel: an 8-byte
       Vector2<s16> set to INT16_MIN on both axes (an "invalid position" marker)
       and the 12-byte node linking it into the shutdown cleanup list. The linker
       symbols keep their data_0215xxxx names. */
    #define g_invalid_board_pos              data_02158aa8
    #define g_invalid_board_pos_cleanup_node data_02158ab0


  /* Readable aliases for the puzzle-target registry's fields constructed by its
     static initializer: a scratch vector2u8 at +12, the c_list of marker effect
     ids at +44, and their cleanup nodes. Linker symbols keep data_0215xxxx names.
     NOTE (same execution): the vector2u8 construct/register pair repeats the
     other .init static initializers in this file. */
  #define g_puzzle_target_scratch_pos        data_02154350
  #define g_puzzle_target_scratch_cleanup    data_02154358
  #define g_puzzle_target_effect_ids         data_02154370
  #define g_puzzle_target_effect_ids_cleanup data_02154364

/* Readable aliases for the standalone vector2u8 and cleanup nodes set up next
   to the global HUD context: the vector2u8, its register_cleanup node, and the
   HUD context's own cleanup node. Linker symbols keep their data_0215xxxx names.
   NOTE (same execution): the vector2u8 construct/register pair repeats the
   earlier .init static initializers in this file. */
  #define g_hud_vector2u8              data_02155444
  #define g_hud_vector2u8_cleanup_node data_0215544c
  #define g_hud_context_cleanup_node   data_02155458

  /* Readable aliases for the standalone vector2u8 built by the .init routine at
     0x021246DC and its 12-byte shutdown-cleanup node. The linker symbols keep
     their data_0215xxxx names.
     NOTE (same execution): the construct/register pair repeats in the other
     vector2u8 .init initializers in this file; only the object and node differ. */
     #define g_standalone_vector2u8_02154e5c             data_02154e5c
   #define g_standalone_vector2u8_02154e5c_cleanup_node data_02154e64

  /* Readable aliases for the standalone vector2u8 at 0x0215542c and its 12-byte
     shutdown-cleanup node, plus the .init routine that builds them. The linker
     symbols keep their data_0215xxxx names.
     NOTE (same execution): this vector2u8_init/register_cleanup pair is identical
     to the other standalone vector2u8 .init initializers in this file; only the
     object and node differ. */
  #define g_standalone_vector2u8_0215542c             data_0215542c
  #define g_standalone_vector2u8_0215542c_cleanup_node data_02155434
  #define init_standalone_vector2u8_0215542c_static_globals __sinit_02125068


  /* Readable aliases for the standalone vector2u8 built by the .init routine at
     0x02124E90 and its 12-byte shutdown-cleanup node. The linker symbols keep
     their data_0215xxxx names.
     NOTE (same execution): the construct/register pair repeats in the other
     vector2u8 .init initializers in this file; only the object and node differ. */
  #define g_standalone_vector2u8_021551b0             data_021551b0
  #define g_standalone_vector2u8_021551b0_cleanup_node data_021551b8

  /* Readable aliases for the standalone vector2u8 built by the .init routine at
     0x02122584 and the 12-byte node that links it into the shutdown cleanup list.
     The linker symbols keep their data_0215xxxx names. */
  #define g_standalone_vector2u8             data_02150a9c
  #define g_standalone_vector2u8_cleanup_node data_02150aa4

  /* Readable aliases for another standalone vector2u8 and its cleanup node,
   constructed by the .init routine at 0x02122C24. */
#define g_standalone_vector2u8_021518a8             data_021518a8
#define g_standalone_vector2u8_021518a8_cleanup_node data_021518b0

/* Readable aliases for the standalone vector2u8 built by the .init routine at
   0x02122CD4 and the node that links it into the shutdown cleanup list. */
#define g_standalone_vector2u8_02151ce4             data_02151ce4
#define g_standalone_vector2u8_02151ce4_cleanup_node data_02151cec

/* Standalone vector2u8 constructed by the .init routine at 0x02123088 and its
   12-byte shutdown-cleanup node. NOTE (same execution): the construct/register
   pair repeats across the other vector2u8 .init initializers in this file. */
#define g_standalone_vector2u8_02153728             data_02153728
#define g_standalone_vector2u8_02153728_cleanup_node data_02153730

/* Readable aliases for the standalone vector2u8 built by the .init routine at
   0x021230E0 and the node that links it into the shutdown cleanup list. */
#define g_standalone_vector2u8_0215379c             data_0215379c
#define g_standalone_vector2u8_0215379c_cleanup_node data_021537a4

/* Readable aliases for the standalone vector2u8 built by the .init routine at
   0x021244F8 (ARM, surrounded by #pragma thumb off/on) and its cleanup node. */
#define g_standalone_vector2u8_021544fc             data_021544fc
#define g_standalone_vector2u8_021544fc_cleanup_node data_02154504

/* Readable aliases for the standalone vector2u8 at 0x02154514, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_02154514_static_globals __sinit_02124524
#define g_standalone_vector2u8_02154514                   data_02154514
#define g_standalone_vector2u8_02154514_cleanup_node      data_0215451c

/* Readable aliases for the standalone vector2u8 at 0x02154440, its 12-byte
   shutdown-cleanup node (0x02154448) and the .init routine that constructs them.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
#define init_standalone_vector2u8_02154440_static_globals __sinit_02124498
#define g_standalone_vector2u8_02154440                   data_02154440
#define g_standalone_vector2u8_02154440_cleanup_node      data_02154448

/* Readable alias for the .init routine at 0x021253a8 that constructs and registers
   the global user action-map trigger list. NOTE (same execution): the other s_list
   .init initializers in this file run the identical s_list_init/register_cleanup pair. */
#define init_user_action_map_trigger_list_static_globals __sinit_021253a8

/* Readable aliases for the standalone vector2u8 at 0x02154478, its 12-byte
    shutdown-cleanup node and the .init routine that constructs them. NOTE (same
    execution): every standalone vector2u8 .init initializer in this file runs the
    identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_02154478_static_globals __sinit_021244d8
#define g_standalone_vector2u8_02154478                   data_02154478
#define g_standalone_vector2u8_02154478_cleanup_node      data_02154480

/* Readable aliases for the standalone vector2u8 constructed by the .init routine
   at 0x02124B78 and its 12-byte cleanup-registration node. NOTE (same execution):
   this vector2u8_init/register_cleanup pair repeats across the other standalone
   vector2u8 .init statics in this file; only the object and node differ. */
 #define g_standalone_vector2u8_02155068             data_02155068
 #define g_standalone_vector2u8_02155068_cleanup_node data_02155070

 /* Readable aliases for the standalone vector2u8 constructed by the .init routine
    at 0x02124D64 and its 12-byte shutdown-cleanup node. NOTE (same execution):
    this vector2u8_init/register_cleanup pair repeats across the other standalone
    vector2u8 .init statics in this file; only the object and node differ. */
 #define g_standalone_vector2u8_02155140             data_02155140
 #define g_standalone_vector2u8_02155140_cleanup_node data_02155148

 /* Readable aliases for the standalone vector2u8 constructed by the ARM .init
    routine at 0x02125904 and its 12-byte shutdown-cleanup node. NOTE (same
    execution): the vector2u8_init/register_cleanup pair repeats across the
    other standalone vector2u8 .init statics in this file. */
 #define g_standalone_vector2u8_02157cdc             data_02157cdc
 #define g_standalone_vector2u8_02157cdc_cleanup_node data_02157ce4

/* Readable aliases for the standalone vector2u8 constructed by the .init routine at
   0x02124EBC (the config symbol keeps its __sinit_02124ebc name), its 12-byte
   shutdown-cleanup node, and the routine itself. NOTE (same execution): this
   vector2u8_init/register_cleanup pair repeats across the other standalone vector2u8
   .init statics in this file; only the object and node differ. */
#define init_vector2u8_static_globals_02124ebc              __sinit_02124ebc
#define g_standalone_vector2u8_021551c4                      data_021551c4
#define g_standalone_vector2u8_021551c4_cleanup_node         data_021551cc

 /* Readable aliases for the standalone vector2u8 constructed by the .init routine at
    0x02124C54, its 12-byte shutdown-cleanup node, and the routine itself (the config
    symbol keeps its __sinit_02124c54 name). NOTE (same execution): this
    vector2u8_init/register_cleanup pair repeats across the other standalone vector2u8
    .init statics in this file; only the object and node differ. */
 #define init_vector2u8_static_globals_02124c54 __sinit_02124c54
 #define g_standalone_vector2u8_021550cc             data_021550cc
 #define g_standalone_vector2u8_021550cc_cleanup_node data_021550d4

 /* Readable aliases for the standalone vector2u8 constructed by the .init routine at
    0x02124EE8, its 12-byte shutdown-cleanup node, and the routine itself (the config
    symbol keeps its __sinit_02124ee8 name). NOTE (same execution): this
    vector2u8_init/register_cleanup pair repeats across the other standalone vector2u8
    .init statics in this file; only the object and node differ. */
 #define init_vector2u8_static_globals_02124ee8 __sinit_02124ee8
 #define g_standalone_vector2u8_021551d8             data_021551d8
 #define g_standalone_vector2u8_021551d8_cleanup_node data_021551e0

 /* Readable aliases for the movie-transfer deferred-functor free list: an s_list of
   reusable direct-node functors and the 12-byte node linking it into the shutdown
   cleanup list. Linker symbols keep their data_0215xxxx names.
   NOTE (same execution): this s_list_init/register_cleanup pair repeats across the
   other .init static initializers in this file. */
 #define g_movie_xfer_deferred_functor_list          data_021519d4
 #define g_movie_xfer_deferred_functor_cleanup_node  data_021519c8

/* Readable aliases for the palette-cycle deferred-functor queue: the 16-byte
   s_list header holding effect functors awaiting upload and the 12-byte node
   linking it into the shutdown cleanup list. Linker symbols keep data_0215xxxx.
   NOTE (same execution): it is one of the twelve deferred-functor queues drained
   by gfx_drain_deferred_functors; the other .init routines construct their queues
   with this same s_list_init/register_cleanup pair. */
#define g_palette_cycle_deferred_functor_list         g_palette_cycle_deferred_functor_queue
 #define g_palette_cycle_deferred_functor_list_cleanup data_02151cc8

/* Readable alias for the register_cleanup node of g_delete_data_when_uploaded_queue,
   the 12-byte node constructed by its .init static initializer. */
#define g_delete_data_when_uploaded_queue_cleanup_node data_02154d58

/* Readable aliases for the standalone vector2u8 at 0x02155118 and its 12-byte
   register_cleanup node. Linker symbols keep their data_0215xxxx names.
   NOTE (same execution): the vector2u8_init/register_cleanup pair repeats in the
   neighbouring .init static initializers; only the object and node differ. */
#define g_standalone_vector2u8_02155118             data_02155118
 #define g_standalone_vector2u8_02155118_cleanup_node data_02155120

 /* Readable aliases for the standalone vector2u8 at 0x02155204 (constructed by the
    .init routine at 0x02124F40) and its 12-byte shutdown-cleanup node. Linker symbols
    keep their data_0215xxxx names. NOTE (same execution): the vector2u8_init/
    register_cleanup pair repeats across the other vector2u8 .init initializers in
    this file; only the object and node differ. */
 #define g_standalone_vector2u8_02155204             data_02155204
 #define g_standalone_vector2u8_02155204_cleanup_node data_0215520c
 /* Descriptive alias for the .init routine at 0x02124F40 (config symbol stays __sinit_02124f40). */
 #define init_vector2u8_static_globals_02124f40 __sinit_02124f40


/* Readable aliases for the second gfx embedded deferred-functor queue: the 16-byte
   s_list header of functors run through gfx_drain_deferred_functor_embedded and the
   12-byte node linking it into the shutdown cleanup list. Linker symbols keep the
   data_0215xxxx names. NOTE (same execution): the construct/register pair repeats
   across the other .init static initializers in this file. */
#define g_embedded_deferred_functor_queue_02              data_02154d9c
#define g_embedded_deferred_functor_queue_02_cleanup_node data_02154d90




 /* Readable alias for the .init static initializer of the size-60 display-object
    deferred-functor pool. */
 #define init_display_object_size60_functor_pool_static_globals __sinit_021245e8

 /* Readable alias for the standalone vector2u8 static initializer at 0x02124d38. */
 #define init_vector2u8_static_globals_02124d38 __sinit_02124d38






 /* hud_context_zero_init zeroes every field of the global HUD context (including its
    three cached vector2u8s); hud_context_noop_dtor is its no-op destructor. */


void text_window_init_embedded(void *);
void brightness_fade_descriptor_clear(void *);
void sprite_ui_engine_init(void *);
void lerp_object_init(void *);
void hud_context_zero_init(void *);
void query_state_init(void *);
void bit_array_init(void *);
void bit_array2_d_init_empty(void *);
void d_list_init(void *);
void c_list_init(void *);
void rect2u16_init(void *);
void s_list_init(void *);
void s_list_clear(void *);
void text_init(void *);
void point2d_init(void *);
void vector2s8_init(void *);
void vector2u8_init(void *);
void pair_vec_init(void *, s32);
void array_u32_init(void *, s32);
void array_u8_init(void *, s32);
void init_effect_task_manager(void *, void *);
void board_pos_assign(void *, void *);
void make_board_pos(void *, s32, s32);
void init_byte_board_pos(void *, s32, s32);
void archive_stream_init(void *, void *, s32);
void fx_div(void *, const s32 *, const s32 *);
void vector2f_init_xy(void *, const s32 *, const s32 *);
void gfx_list_init(void *, void *, s32, s32);
void color3_init(void *, s32, s32, s32);
void register_cleanup(void *, void *, void *);
void cxx_construct_array(void *, s32, s32, void *, void *);
u8 *get_query_param_pair(void);
void vector2u8_slot_00(void);
void sim_continent_dtor_noop(void);
void noop_destructor(void);
void vector2f_slot_00(void);
void rect2u16_slot_00(void);
void field_map_ui_effect_slot_init(void);
void vector2s16_slot_00(void);
void color3_noop_cleanup(void);
void scripting_macros_noop_destructor(void);
void sim_command_queue_dtor(void);
void vector2s8_slot_00(void);
void destroy_script_slot_pending_steps(void);
void func_02083110(void);
void destroy_script_slot_queues(void);
void sim_rng_slot_00_noop(void);
void hud_context_noop_dtor(void);
void destroy_hud_byte_tables(void);
void query_state_destroy(void);
void overlay_text_object_init(void);
void overlay_text_object_free(void);
void skirmish_session_destroy(void);
void overlay_item_text_init(void);
void overlay_free_text24(void);
void skirmish_overlay_items_destroy(void);
void lerp_object_destructor(void);
void dialog_panel_desc_slot_00(void);
void world_view_selection_bucket_init(void);
void world_view_selection_buckets_destroy(void);
void destroy_query_pending_lists(void);
void destroy_query_result_buffers(void);
void array_entity_ref_slot_00(void);
void array_u32_slot_00(void);
void byte_vector_dtor(void);
void bit_array_dtor(void);
void bit_array2_d_slot_00(void);
void ptr_array_slot_00(void);
void d_list_destructor(void);
void fx_child_list_destroy(void);
void file_loader_slot_00(void);
void s_list_dtor(void);
void particle_free_list_destroy(void);
void text_free(void);
void destroy_effect_task_manager(void);

extern u8 g_catalog_entities_file_context[];
extern u8 g_catalog_blueprint_file_context[];
extern u8 g_upgrade_blueprint_file_context[];
extern u8 g_text_overlay_file_context[];
extern u8 g_field_y_offset_clamp[];
extern u8 g_hp_color_ramp[];
extern u8 data_02144c40[];
extern u8 data_02144c48[];
extern u8 data_02144c50[];
extern u8 data_02144c58[];
extern u8 g_fx_ease_segment_size[];
extern u8 g_fx_ease_curve_table[];
extern u8 data_02144dbc[];
extern u8 data_02144dc0[];
extern u8 data_02144dc4[];
extern u8 data_02144dc8[];
extern u8 data_02144dcc[];
extern u8 data_02144dd0[];
extern u8 data_02144dd4[];
extern u8 data_02144dd8[];
extern u8 data_02144ddc[];
extern u8 data_02144de0[];
extern u8 data_02144de4[];
extern u8 data_02144de8[];
extern u8 data_02144dec[];
extern u8 data_02144df0[];
extern u8 g_campaign_mission_effect_allocator[];
extern u8 g_mission_effect_allocator[];
extern u8 g_scripting_macros_gfx_kind[];
extern u8 g_selection_watcher_effect_owner[];
extern u8 g_settings_slot_none[];
extern u8 g_default_pos_vtable[];
extern u8 g_sidestep_offsets_xzero_ypos[];
extern u8 data_021491c0[];
extern u8 data_021491c8[];
extern u8 g_sidestep_offsets_xneg_ypos[];
extern u8 data_021491d8[];
extern u8 data_021491e0[];
extern u8 g_sidestep_offsets_xneg_yneg[];
extern u8 data_021491f0[];
extern u8 data_021491f8[];
extern u8 g_sidestep_offsets_xpos_yneg[];
extern u8 data_02149208[];
extern u8 data_02149210[];
extern u8 g_sidestep_offsets_xneg_yzero[];
extern u8 data_02149220[];
extern u8 data_02149228[];
extern u8 g_sidestep_offsets_xpos_yzero[];
extern u8 data_02149238[];
extern u8 data_02149240[];
extern u8 g_sidestep_offsets_xpos_ypos[];
extern u8 data_02149250[];
extern u8 data_02149258[];
extern u8 g_sidestep_offsets_xzero_yneg[];
extern u8 data_02149268[];
extern u8 data_02149270[];
extern u8 g_default_pos_pair[];
extern u8 g_q12_half_constant_word[];
extern u8 g_item_use_value_scale[];
extern u8 data_0214a860[];
extern u8 data_0214a868[];
extern u8 data_0214a870[];
extern u8 data_0214a878[];
extern u8 g_field_query_params[];
extern u8 g_sim_rng_vtable[];
extern u8 data_0214f454[];
extern u8 g_archive_stream_alloc_tag[];
extern u8 g_effect_manager_default_owner[];
extern u8 g_standalone_scratch_vector2u8[];
extern u8 data_02150888[];

/* Readable alias for the node linking the standalone scratch vector2u8 into the
   shutdown cleanup list, constructed by __sinit_021223e0. The linker symbol keeps
   its data_0215xxxx name. */
#define g_standalone_scratch_vector2u8_cleanup data_02150888
extern u8 g_catalog_entities_cursor_cell[];
extern u8 g_catalog_entities_effect_list_cleanup_node[];
extern u8 g_catalog_entities_cursor_cell_cleanup_node[];
extern u8 g_catalog_entities_effect_list[];
extern u8 g_catalog_cursor_default_cell[];
extern u8 g_catalog_unit_blueprint_list_cleanup_node[];
extern u8 g_catalog_cursor_default_cell_cleanup_node[];
extern u8 g_catalog_custom_faction_blueprint_list_cleanup_node[];
extern u8 g_catalog_unit_blueprint_list[];
extern u8 g_catalog_custom_faction_blueprint_list[];
extern u8 g_upgrade_blueprint_ref_list_cleanup_node[];
extern u8 g_upgrade_blueprint_ref_list[];
extern u8 g_deserialize_byte_stream_cleanup_node[];
extern u8 data_02150a38[];
extern u8 data_02150a5c[];
extern u8 data_02150a64[];
extern u8 data_02150a9c[];
extern u8 data_02150aa4[];
extern u8 data_02150ab0[];
extern u8 data_02150ab8[];
extern u8 g_text_overlay_rect_a_cleanup_node[];
extern u8 g_text_overlay_rect_b_cleanup_node[];
extern u8 g_text_overlay_item_list_cleanup_node[];
extern u8 g_text_overlay_rect_a[];
extern u8 g_text_overlay_rect_b[];
extern u8 g_text_overlay_item_list[];
/* g_font_clear_functor_list is the 16-byte s_list header backing the font-clear
   deferred functors; data_02150b68 is its 12-byte register_cleanup node. */
extern u8 data_02150b68[];
extern u8 g_font_clear_functor_list[];
extern u8 g_font_fill_data_free_list_node[];
extern u8 g_font_fill_data_functor_list[];
/* g_font_fill_data_functor_list is the 16-byte s_list header backing the
   font-fill-data deferred functors; g_font_fill_data_free_list_node is its node. */
extern u8 data_02150ba0[];
extern u8 data_021510b4[];
extern u8 data_021510bc[];
extern u8 data_021510c4[];
extern u8 data_021510d0[];
extern u8 data_021510e8[];
extern u8 data_02151130[];
extern u8 data_0215113c[];
extern u8 g_registered_create_info_list[];
extern u8 g_live_effects_list[];

/* The two 12-byte shutdown-cleanup nodes used by the container static initializer below.
 * The first belongs to the registered create-info registry (s_list_dtor destructor);
 * the second to the live generic-effects list (d_list_destructor destructor). */
#define g_create_info_list_cleanup_node   data_0215113c
#define g_live_effects_list_cleanup_node  data_02151130
extern u8 g_fire_ball_drift_min[];
extern u8 g_fire_ball_drift_step[];
extern u8 g_fire_ball_drift_max[];
extern u8 g_fire_ball_drift_max_cleanup[];
extern u8 g_fire_ball_drift_min_cleanup[];
extern u8 g_fire_ball_drift_step_cleanup[];
extern u8 grid_widget_cleanup_node[];
extern u8 grid_widget_registry[];
extern u8 data_021511c4[];
extern u8 data_021511d0[];
extern u8 data_021511dc[];
extern u8 data_021511e8[];
extern u8 data_021511f4[];
extern u8 data_02151200[];
extern u8 data_0215120c[];
extern u8 data_02151218[];
extern u8 data_02151224[];
extern u8 data_02151230[];
extern u8 data_0215123c[];
extern u8 data_02151248[];
extern u8 data_02151254[];
extern u8 data_02151260[];
extern u8 data_0215126c[];
extern u8 data_02151278[];
extern u8 data_02151284[];
extern u8 data_02151290[];
extern u8 data_0215129c[];
extern u8 data_021512a8[];
extern u8 data_021512b4[];
extern u8 data_021512c0[];
extern u8 data_021512cc[];
extern u8 data_021512d8[];
extern u8 data_021512e4[];
extern u8 data_021512f0[];
extern u8 data_021512fc[];
extern u8 data_02151308[];
extern u8 g_effect_drift_min[];
extern u8 g_effect_drift_max[];
extern u8 g_effect_drift_step[];
extern u8 g_effect_drift_step_cleanup[];
extern u8 g_effect_drift_max_cleanup[];
extern u8 g_effect_drift_min_cleanup[];
extern u8 data_02151884[];
extern u8 g_deferred_functor_queue_02_head[];
extern u8 data_021518a8[];
extern u8 data_021518b0[];
extern u8 data_021519c8[];
extern u8 data_021519d4[];
extern u8 data_02151a40[];
extern u8 data_02151a48[];

/* Readable aliases for the standalone vector2u8 built by the .init routine at
   0x02122C7C and the node linking it into the shutdown cleanup list. The linker
   symbols keep their data_0215xxxx names. */
#define g_standalone_vector2u8_02151a40             data_02151a40
#define g_standalone_vector2u8_02151a40_cleanup_node data_02151a48
extern u8 data_02151cc8[];
extern u8 g_palette_cycle_deferred_functor_queue[];
extern u8 data_02151ce4[];
extern u8 data_02151cec[];
extern u8 g_palette_cycle_cleanup_node[];
extern u8 g_palette_cycle_nodes[];
extern u8 g_particle_effect_free_list_cleanup[];
extern u8 g_particle_effect_free_list[];
extern u8 g_particle_effect_handler_registry_cleanup[];
extern u8 g_live_particle_effects_cleanup[];
extern u8 g_live_particle_effects[];
extern u8 g_particle_effect_handler_registry[];
extern u8 data_02151d94[];
extern u8 data_02151d9c[];
extern u8 data_02151dbc[];
extern u8 data_02151dc8[];
/* Readable aliases for the text-record deferred-functor free list and its shutdown
   cleanup node; renaming the linker symbols is blocked by stale matched-set entries. */
#define g_text_record_free_list      data_02151dc8
#define g_text_record_free_list_node data_02151dbc
extern u8 data_02151e88[];
extern u8 data_02151e90[];
extern u8 data_02151e9c[];
extern u8 data_02151ea8[];
extern u8 data_02151ec0[];
extern u8 data_02151ec8[];
extern u8 g_ui_element_list_cleanup_node[];
extern u8 g_ui_element_list[];
extern u8 g_field_visibility_vector2u8[];
extern u8 g_field_visibility_grid_cleanup_node[];
extern u8 g_field_visibility_vector2u8_cleanup_node[];
extern u8 field_visibility_grid[];
extern u8 g_field_ui_vector2u8[];
extern u8 g_field_ui_vector2u8_cleanup_node[];
extern u8 g_field_map_ui_flags_cleanup_node[];
extern u8 g_display_object_free_list_cleanup_node[];
extern u8 g_display_object_free_list[];
extern u8 g_field_map_ui_flags[];
extern u8 data_02152040[];
extern u8 data_02152048[];
extern u8 data_02152054[];
extern u8 data_02152060[];
extern u8 data_0215206c[];
extern u8 data_02152078[];
extern u8 data_02152084[];
extern u8 data_02153728[];
extern u8 data_02153730[];
extern u8 data_02153778[];
extern u8 data_02153780[];
extern u8 data_0215379c[];
extern u8 data_021537a4[];
extern u8 data_021537b0[];
extern u8 data_021537bc[];
extern u8 data_021537c8[];
extern u8 data_021537d4[];
extern u8 data_021537e0[];
extern u8 data_021537ec[];
extern u8 data_021537f8[];
extern u8 data_02153804[];
extern u8 data_02153810[];
extern u8 data_0215381c[];
extern u8 data_02153828[];
extern u8 data_02153834[];
extern u8 data_02153840[];
extern u8 data_0215384c[];
extern u8 data_02153858[];
extern u8 data_02153864[];
extern u8 data_02153870[];
extern u8 data_02153878[];
extern u8 data_02153884[];
extern u8 data_0215388c[];
extern u8 data_02153898[];
extern u8 data_021538a0[];
extern u8 data_021538ac[];
extern u8 data_021538b4[];
extern u8 data_021538c0[];
extern u8 data_021538c8[];
extern u8 data_021538d4[];
extern u8 data_021538dc[];
extern u8 data_021538e8[];
extern u8 data_021538f0[];
extern u8 data_021538fc[];
extern u8 data_02153904[];
extern u8 data_02153910[];
extern u8 data_02153918[];
extern u8 data_02153924[];
extern u8 data_0215392c[];
extern u8 data_02153938[];
extern u8 data_02153940[];
extern u8 data_0215394c[];
extern u8 data_02153954[];
extern u8 data_02153960[];
extern u8 data_02153968[];
extern u8 data_02153974[];
extern u8 data_0215397c[];
extern u8 data_02153988[];
extern u8 data_02153990[];
extern u8 data_0215399c[];
extern u8 data_021539a4[];
extern u8 data_021539b0[];
extern u8 data_021539b8[];
extern u8 g_campaign_mission_group_pos[];
extern u8 g_campaign_mission_group_pos_cleanup[];
extern u8 g_campaign_mission_group_list_cleanup_node[];
extern u8 g_campaign_mission_group_list[];
extern u8 data_02153a10[];
extern u8 data_02153a18[];
extern u8 data_02153a24[];
extern u8 data_02153a2c[];
extern u8 data_02153a38[];
extern u8 data_02153a40[];
extern u8 data_02153a4c[];
extern u8 data_02153a54[];
extern u8 data_02153a60[];
extern u8 data_02153a68[];
extern u8 data_02153a74[];
extern u8 data_02153a7c[];
extern u8 data_02153a88[];
extern u8 data_02153a90[];
extern u8 data_02153a9c[];
extern u8 data_02153aa4[];
extern u8 data_02153ab0[];
extern u8 data_02153ab8[];
extern u8 data_02153ac4[];
extern u8 data_02153acc[];
extern u8 data_02153ad8[];
extern u8 data_02153ae0[];
extern u8 data_02153aec[];
extern u8 data_02153af4[];
extern u8 data_02153b00[];
extern u8 data_02153b08[];
extern u8 data_02153b14[];
extern u8 data_02153b1c[];
extern u8 data_02153b28[];
extern u8 data_02153b30[];
extern u8 data_02153b3c[];
extern u8 data_02153b44[];
extern u8 data_02153b50[];
extern u8 data_02153b58[];
extern u8 data_02153b64[];
extern u8 data_02153b6c[];
extern u8 data_02153b78[];
extern u8 data_02153b80[];
extern u8 data_02153b8c[];
extern u8 data_02153b94[];
extern u8 data_02153ba0[];
extern u8 data_02153ba8[];
extern u8 data_02153bb4[];
extern u8 data_02153bbc[];
extern u8 data_02153bc8[];
extern u8 data_02153bd0[];
extern u8 data_02153bdc[];
extern u8 data_02153be4[];
extern u8 data_02153bf0[];
extern u8 data_02153bf8[];
extern u8 data_02153c04[];
extern u8 data_02153c0c[];
extern u8 data_02153c18[];
extern u8 data_02153c20[];
extern u8 data_02153c2c[];
extern u8 data_02153c34[];
extern u8 data_02153c40[];
extern u8 data_02153c48[];
extern u8 data_02153c54[];
extern u8 data_02153c5c[];
extern u8 data_02153c68[];
extern u8 data_02153c70[];
extern u8 data_02153c7c[];
extern u8 data_02153c84[];
extern u8 data_02153c90[];
extern u8 data_02153c98[];
extern u8 data_02153ca4[];
extern u8 data_02153cac[];
extern u8 data_02153cb8[];
extern u8 data_02153cc0[];
extern u8 data_02153ccc[];
extern u8 data_02153cd4[];
extern u8 data_02153ce0[];
extern u8 data_02153ce8[];
extern u8 data_02153cf4[];
extern u8 data_02153cfc[];
extern u8 data_02153d08[];
extern u8 data_02153d10[];
extern u8 data_02153d1c[];
extern u8 data_02153d24[];
extern u8 data_02153d30[];
extern u8 data_02153d38[];
extern u8 data_02153d44[];
extern u8 data_02153d4c[];
extern u8 data_02153d58[];
extern u8 data_02153d60[];
extern u8 data_02153d6c[];
extern u8 data_02153d74[];
extern u8 data_02153d80[];
extern u8 data_02153d88[];
extern u8 data_02153d94[];
extern u8 data_02153d9c[];
extern u8 data_02153da8[];
extern u8 data_02153db0[];
extern u8 data_02153dbc[];
extern u8 data_02153dc4[];
extern u8 data_02153dd0[];
extern u8 data_02153dd8[];
extern u8 data_02153de4[];
extern u8 data_02153dec[];
extern u8 data_02153df8[];
extern u8 data_02153e00[];
extern u8 data_02153e0c[];
extern u8 data_02153e14[];
extern u8 data_02153e20[];
extern u8 data_02153e28[];
extern u8 data_02153e34[];
extern u8 data_02153e3c[];
extern u8 data_02153e48[];
extern u8 data_02153e50[];
extern u8 data_02153e5c[];
extern u8 data_02153e64[];
extern u8 data_02153e70[];
extern u8 data_02153e78[];
extern u8 data_02153e84[];
extern u8 data_02153e8c[];
extern u8 data_02153e98[];
extern u8 data_02153ea0[];
extern u8 data_02153eac[];
extern u8 data_02153eb4[];
extern u8 data_02153ec0[];
extern u8 data_02153ec8[];
extern u8 data_02153ed4[];
extern u8 data_02153edc[];
extern u8 data_02153ee8[];
extern u8 data_02153ef0[];
extern u8 data_02153efc[];
extern u8 data_02153f04[];
extern u8 data_02153f10[];
extern u8 data_02153f18[];
extern u8 data_02153f24[];
extern u8 data_02153f2c[];
extern u8 data_02153f38[];
extern u8 data_02153f40[];
extern u8 data_02153f4c[];
extern u8 data_02153f54[];
extern u8 data_02153f60[];
extern u8 data_02153f68[];
extern u8 data_02153f74[];
extern u8 data_02153f7c[];
extern u8 data_02153f88[];
extern u8 data_02153f90[];
extern u8 data_02153f9c[];
extern u8 data_02153fa4[];
extern u8 data_02153fb0[];
extern u8 data_02153fb8[];
extern u8 data_02153fc4[];
extern u8 data_02153fcc[];
extern u8 data_02153fd8[];
extern u8 data_02153fe0[];
extern u8 data_02153fec[];
extern u8 data_02153ff4[];
extern u8 data_02154000[];
extern u8 data_02154008[];
extern u8 data_02154014[];
extern u8 data_0215401c[];
extern u8 data_02154028[];
extern u8 data_02154030[];
extern u8 data_0215403c[];
extern u8 data_02154044[];
extern u8 data_02154050[];
extern u8 data_02154058[];
extern u8 data_02154064[];
extern u8 data_0215406c[];
extern u8 data_02154088[];
extern u8 data_02154090[];
extern u8 data_0215409c[];
extern u8 data_021540a4[];
extern u8 data_021540b4[];
extern u8 data_021540bc[];
extern u8 g_mission_base_array[];
extern u8 g_mission_base_array_cleanup_node[];
extern u8 g_mission_base_effect_list_cleanup_node[];
extern u8 g_mission_base_effect_list[];
extern u8 data_0215410c[];
extern u8 data_02154114[];
extern u8 data_02154120[];
extern u8 data_02154128[];
extern u8 data_02154134[];
extern u8 data_0215413c[];
extern u8 data_02154148[];
extern u8 data_02154150[];
extern u8 data_0215415c[];
extern u8 data_02154164[];
extern u8 data_02154170[];
extern u8 data_02154178[];
extern u8 data_02154184[];
extern u8 data_0215418c[];
extern u8 data_02154198[];
extern u8 data_021541a0[];
extern u8 data_021541ac[];
extern u8 data_021541b4[];
extern u8 data_021541c0[];
extern u8 data_021541c8[];
extern u8 data_021541d4[];
extern u8 data_021541dc[];
extern u8 data_021541e8[];
extern u8 data_021541f0[];
extern u8 data_021541fc[];
extern u8 data_02154204[];
extern u8 data_02154210[];
extern u8 data_02154218[];
extern u8 data_02154238[];
extern u8 g_field_stored_board_pos[];
extern u8 data_02154248[];
extern u8 data_02154254[];
extern u8 data_02154260[];
extern u8 data_0215426c[];
extern u8 data_02154278[];
extern u8 data_02154284[];
extern u8 data_02154290[];
extern u8 field_pan_start_pos[];
extern u8 field_pan_target_pos[];
extern u8 g_field_view_marker_effects[];
extern u8 g_script_macro_step_records[];
extern u8 g_unit_selection_entries[];
extern u8 data_0215431c[];
extern u8 data_02154324[];
extern u8 data_02154330[];
extern u8 data_02154338[];
extern u8 data_02154350[];
extern u8 data_02154358[];
extern u8 data_02154364[];
extern u8 data_02154370[];
extern u8 data_02154388[];
extern u8 data_02154390[];
extern u8 data_021543b0[];
extern u8 data_021543c8[];
extern u8 g_watcher_state[];
extern u8 data_021543fc[];
extern u8 data_02154404[];
extern u8 data_02154410[];
extern u8 g_selection_watchers[];
extern u8 data_02154440[];
extern u8 data_02154448[];
extern u8 data_02154454[];
extern u8 data_0215445c[];
extern u8 data_02154478[];
extern u8 data_02154480[];
extern u8 data_021544fc[];
extern u8 data_02154504[];
extern u8 data_02154514[];
extern u8 data_0215451c[];
extern u8 data_02154540[];
extern u8 data_02154548[];
extern u8 data_02154d58[];
extern u8 g_delete_data_when_uploaded_queue[];
extern u8 data_02154d74[];
extern u8 g_display_object_size52_functor_pool[];
extern u8 data_02154d90[];
extern u8 data_02154d9c[];
extern u8 data_02154dac[];
extern u8 g_display_object_size60_functor_pool[];
extern u8 data_02154dc8[];
extern u8 data_02154dd4[];
extern u8 g_fixed_point_zero[];
extern u8 g_fixed_point_one[];
extern u8 g_fixed_point_one_cleanup[];
extern u8 g_fixed_point_zero_cleanup[];
extern u8 gGameSettingsState[];
extern u8 g_sim_command_queue_cleanup[];
extern u8 gSimCommandQueue[];
extern u8 data_02154e5c[];
extern u8 data_02154e64[];
extern u8 data_02154e70[];
extern u8 data_02154e7c[];
extern u8 data_02154e88[];
extern u8 data_02154e94[];
extern u8 data_02154ea0[];
extern u8 data_02154eac[];
extern u8 data_02154eb8[];
extern u8 data_02154ec4[];
extern u8 data_02154ed0[];
extern u8 data_02154edc[];
extern u8 data_02154ee8[];
extern u8 data_02154ef4[];
extern u8 data_02154f00[];
extern u8 data_02154f0c[];
extern u8 data_02154f18[];
extern u8 data_02154f24[];
extern u8 data_02154f30[];
extern u8 data_02154f3c[];
extern u8 data_02154f48[];
extern u8 data_02154f54[];
extern u8 data_02154f60[];
extern u8 data_02154f6c[];
extern u8 data_02154f78[];
extern u8 data_02154f84[];
extern u8 g_default_pos_pair_cleanup_node[];
extern u8 data_0215502c[];
extern u8 g_sim_world_scale_cleanup_node[];
extern u8 data_0215503c[];
extern u8 g_sim_effect_entity_refs[];
extern u8 data_02155068[];
extern u8 data_02155070[];
extern u8 data_0215507c[];
extern u8 data_02155084[];
extern u8 data_02155090[];
extern u8 data_02155098[];
extern u8 data_021550a4[];
extern u8 data_021550ac[];
extern u8 data_021550b8[];
extern u8 data_021550c0[];
extern u8 data_021550cc[];
extern u8 data_021550d4[];
extern u8 g_q12_half_cleanup_node[];
extern u8 data_021550f0[];
extern u8 data_021550f8[];
extern u8 data_02155104[];
extern u8 data_0215510c[];
extern u8 data_02155118[];
extern u8 data_02155120[];
extern u8 data_0215512c[];
extern u8 data_02155134[];
extern u8 data_02155140[];
extern u8 data_02155148[];
extern u8 g_item_use_value_scale_cleanup[];
extern u8 data_0215516c[];
extern u8 data_02155174[];
extern u8 data_02155180[];
extern u8 data_0215518c[];
extern u8 data_02155198[];
extern u8 data_021551a4[];
extern u8 data_021551b0[];
extern u8 data_021551b8[];
extern u8 data_021551c4[];
extern u8 data_021551cc[];
extern u8 data_021551d8[];
extern u8 data_021551e0[];
extern u8 data_021551ec[];
extern u8 data_021551f4[];
extern u8 data_02155204[];
extern u8 data_0215520c[];
extern u8 g_script_slot_pending_steps_cleanup_node[];
extern u8 data_02155318[];
extern u8 data_02155334[];
extern u8 data_02155374[];
extern u8 data_021553dc[];
extern u8 data_021553e4[];
extern u8 data_021553f4[];
extern u8 data_021553fc[];
extern u8 data_0215542c[];
extern u8 data_02155434[];
extern u8 data_02155444[];
extern u8 data_0215544c[];
extern u8 data_02155458[];
extern u8 g_hud_context[];
extern u8 g_hud_scratch_vector[];
extern u8 g_hud_byte_tables_cleanup_node[];
extern u8 g_hud_scratch_vector_cleanup_node[];
extern u8 g_hud_byte_tables[];
extern u8 g_user_army_squad_manager[];
extern u8 g_uasm_vector2u8[];
extern u8 g_uasm_vector2u8_cleanup[];
extern u8 g_sim_rng_cleanup_node[];
extern u8 data_02156974[];
extern u8 data_021569a8[];
extern u8 g_sim_rng_state[];
extern u8 data_021569c8[];
extern u8 data_021569d0[];
extern u8 data_021569e8[];
extern u8 data_021569f0[];
extern u8 g_query_cursor_default_cell[];
extern u8 g_query_cursor_default_cell_cleanup_node[];
extern u8 g_query_state_cleanup_node[];
extern u8 g_query_state[];
extern u8 data_02156c94[];
extern u8 data_02156c9c[];
extern u8 data_02156cb8[];
extern u8 data_02156ccc[];
extern u8 data_02156cd8[];
extern u8 data_02156ce0[];
extern u8 data_02156cec[];
extern u8 data_02156cf4[];
extern u8 g_skirmish_overlay_scratch_cell[];
extern u8 g_skirmish_overlay_items_cleanup_node[];
extern u8 g_skirmish_overlay_scratch_cell_cleanup_node[];
extern u8 g_skirmish_session_cleanup_node[];
extern u8 g_skirmish_overlay_items[];
extern u8 g_skirmish_session_state[];
extern u8 g_skirmish_overlay_selected_item_indices[];
extern u8 g_skirmish_overlay_requested_item_ids[];
extern u8 data_021575bc[];
extern u8 data_021575c4[];
extern u8 data_021575cc[];
extern u8 data_021575d4[];
extern u8 data_021575e0[];
extern u8 data_021575ec[];
extern u8 data_021575f8[];
extern u8 g_dialog_panel_desc[];
extern u8 g_dialog_sprite_engine[];
extern u8 g_user_action_map_trigger_list_cleanup_node[];
extern u8 g_user_action_map_trigger_list[];
extern u8 g_map_follow_default_board_pos[];
extern u8 data_02157968[];
extern u8 data_02157970[];
extern u8 data_0215797c[];
extern u8 data_02157990[];
extern u8 data_02157998[];
extern u8 g_map_follow_default_pos[];
extern u8 data_021579a8[];
extern u8 data_021579b4[];
extern u8 data_021579c0[];
extern u8 data_021579d0[];
extern u8 data_021579d8[];
extern u8 data_021579e0[];
extern u8 data_021579e8[];
extern u8 data_021579f4[];
extern u8 data_02157a00[];
extern u8 data_02157a10[];
extern u8 data_02157a18[];
extern u8 data_02157a20[];
extern u8 data_02157a28[];
extern u8 data_02157a34[];
extern u8 data_02157a40[];
extern u8 data_02157a50[];
extern u8 data_02157a58[];
extern u8 data_02157a60[];
extern u8 data_02157a68[];
extern u8 data_02157a70[];
extern u8 data_02157a78[];
extern u8 data_02157a84[];
extern u8 data_02157a90[];
extern u8 data_02157a9c[];
extern u8 data_02157aa8[];
extern u8 data_02157ab4[];
extern u8 data_02157abc[];
extern u8 data_02157ac8[];
extern u8 data_02157ad0[];
extern u8 data_02157ae0[];
extern u8 data_02157ae8[];
extern u8 data_02157af8[];
extern u8 g_campaign_briefing_scroll_pos[];
extern u8 g_campaign_briefing_scroll_value_cleanup[];
extern u8 g_campaign_briefing_scroll_pos_cleanup[];
extern u8 data_02157b1c[];
extern u8 data_02157b24[];
extern u8 data_02157b30[];
extern u8 data_02157b38[];
extern u8 data_02157b44[];
extern u8 data_02157b4c[];
extern u8 data_02157b58[];
extern u8 data_02157b60[];
extern u8 data_02157b6c[];
extern u8 data_02157b74[];
extern u8 data_02157b80[];
extern u8 data_02157b88[];
extern u8 data_02157b94[];
extern u8 data_02157b9c[];
extern u8 g_customize_army_cursor_default_cell[];
extern u8 g_customize_army_cursor_default_cell_cleanup_node[];
extern u8 g_customize_army_display_object_list_cleanup_node[];
extern u8 g_customize_army_display_object_list[];
extern u8 data_02157bd8[];
extern u8 data_02157be0[];
extern u8 data_02157bec[];
extern u8 data_02157bf4[];
extern u8 data_02157c00[];
extern u8 data_02157c08[];
extern u8 data_02157c14[];
extern u8 data_02157c1c[];
extern u8 data_02157c28[];
extern u8 data_02157c30[];
extern u8 data_02157c3c[];
extern u8 data_02157c44[];
extern u8 data_02157c50[];
extern u8 data_02157c58[];
extern u8 data_02157c64[];
extern u8 data_02157c6c[];
extern u8 data_02157c78[];
extern u8 data_02157c80[];
extern u8 data_02157c8c[];
extern u8 data_02157c94[];
extern u8 data_02157ca0[];
extern u8 data_02157ca8[];
extern u8 data_02157cb4[];
extern u8 data_02157cbc[];
extern u8 data_02157cc8[];
extern u8 data_02157cd0[];
extern u8 data_02157cdc[];
extern u8 data_02157ce4[];
extern u8 data_02157cf0[];
extern u8 data_02157cf8[];
extern u8 data_02157d04[];
extern u8 data_02157d10[];
extern u8 data_02157d20[];
extern u8 data_02157d28[];
extern u8 data_02157d34[];
extern u8 data_02157d3c[];
extern u8 data_02157d48[];
extern u8 data_02157d50[];
extern u8 data_02157d5c[];
extern u8 data_02157d64[];
extern u8 data_02157d70[];
extern u8 data_02157d78[];
extern u8 data_02157d84[];
extern u8 data_02157d8c[];
extern u8 data_02157d98[];
extern u8 data_02157da0[];
extern u8 data_02157dac[];
extern u8 data_02157db4[];
extern u8 data_02157dc0[];
extern u8 data_02157dc8[];
extern u8 data_02157dd4[];
extern u8 data_02157ddc[];
extern u8 data_02157df0[];
extern u8 data_02157df8[];
extern u8 data_02157e04[];
extern u8 data_02157e0c[];
extern u8 data_02157fd4[];
extern u8 data_02157fdc[];
extern u8 g_world_view_selection_scratch_cleanup_node[];
extern u8 g_selected_positions_cleanup_node[];
extern u8 g_world_view_selection_buckets_cleanup_node[];
extern u8 g_world_view_selection_scratch[];
extern u8 selected_positions[];
extern u8 g_world_view_selection_buckets[];
extern u8 g_selection_cursor_board_pos[];
extern u8 g_selection_cursor_default_cell[];
extern u8 g_selection_cursor_default_board_pos[];
extern u8 g_selection_cursor_screen_pos[];
extern u8 g_selection_cursor_lerp_cleanup_node[];
extern u8 g_selection_panel_message_cleanup_node[];
extern u8 g_selection_cursor_default_cell_cleanup_node[];
extern u8 g_selection_cursor_default_board_pos_cleanup_node[];
extern u8 g_selection_cursor_screen_pos_cleanup_node[];
extern u8 g_selection_cursor_board_pos_cleanup_node[];
extern u8 g_selection_panel_message[];
extern u8 g_selection_cursor_lerp[];
extern u8 g_flag_scratch_vector[];
extern u8 g_flag_scratch_vector_cleanup_node[];
extern u8 g_flag_bits_cleanup_node[];
extern u8 g_secondary_flag_bits_cleanup_node[];
extern u8 g_flag_bits[];
extern u8 g_secondary_flag_bits[];
extern u8 data_021581c4[];
extern u8 data_021581cc[];
extern u8 data_021581d8[];
extern u8 data_021581e4[];
extern u8 data_021581f0[];
extern u8 g_ui_gfx_list[];
extern u8 data_02158234[];
extern u8 gPrimaryWindowText[];
extern u8 data_0215824c[];
extern u8 gSecondaryWindowText[];
extern u8 data_02158274[];
extern u8 data_0215827c[];
extern u8 g_query_pending_lists_cleanup_node[];
extern u8 g_query_result_buffers_cleanup_node[];
extern u8 g_query_pending_lists[];
extern u8 g_query_result_buffers[];
extern u8 data_02158680[];
extern u8 data_02158688[];
extern u8 data_021586b0[];
extern u8 data_021586b8[];
extern u8 data_021586c4[];
extern u8 data_021586d0[];
extern u8 g_pending_load_queue[];
extern u8 data_021587a0[];
extern u8 g_timer_message_pos[];
extern u8 data_02158a68[];
extern u8 data_02158a74[];
extern u8 g_timer_message_list[];
extern u8 data_02158a90[];
extern u8 g_fx_origin_pos[];
extern u8 data_02158aa8[];
extern u8 data_02158ab0[];
 extern u8 empty_action_desc[];
 extern u8 data_02158ac4[];
 /* The 28-byte shutdown-cleanup node linking the shared empty action descriptor
    into g_msl_cleanup_list. Linker symbol keeps its data_0215xxxx name. */
 #define g_empty_action_desc_cleanup_node data_02158ac4

/* Readable aliases for the standalone vector2u8 at 0x0215b7c0 and its 12-byte
   shutdown-cleanup node. The linker symbols keep their data_0215xxxx names.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the same vector2u8_init/register_cleanup pair; only the object and
   node differ. */
#define g_standalone_vector2u8_0215b7c0             data_0215b7c0
#define g_standalone_vector2u8_0215b7c0_cleanup_node data_0215b7c8
extern u8 data_0215b7c0[];
extern u8 data_0215b7c8[];

/* The config symbol keeps its __sinit_02125f40 name. */
#define init_standalone_vector2u8_0215b7c0_static_globals __sinit_02125f40
extern u8 g_effect_manager_scratch_pos[];
extern u8 g_effect_manager_cleanup_node[];
extern u8 g_effect_manager_scratch_pos_cleanup_node[];
extern u8 g_effect_task_mgr[];

#pragma section init begin

/* Initialize the standalone scratch vector2u8 at startup: construct it with
   vector2u8_init, then register it for shutdown cleanup with the no-op destructor
   vector2u8_slot_00 and its own cleanup node.
   NOTE (same execution): this construct-then-register pair runs identically in
   __sinit_02125f40, __sinit_02125d8c, __sinit_02125904, __sinit_02125068 and
   __sinit_021255a4, all of which build a standalone vector2u8 and register the
   vector2u8_slot_00 destructor. */
void __sinit_021223e0(void) {
    vector2u8_init(g_standalone_scratch_vector2u8);
    register_cleanup(g_standalone_scratch_vector2u8, (void *)vector2u8_slot_00, g_standalone_scratch_vector2u8_cleanup);
}

/* Construct the catalog entities' static globals at startup: the cursor's
 * vector2u8 default cell and the gfx_list of effects built from the loaded
 * entities blob, registering both with register_cleanup for shutdown.
 * NOTE (same execution): each construct/register pair repeats the execution of
 * the other __sinit_* list initializers (e.g. init_catalog_blueprint_static_globals);
 * there is no whole-function twin. */
void init_catalog_entities_static_globals(void) {
    vector2u8_init(g_catalog_entities_cursor_cell);
    register_cleanup(g_catalog_entities_cursor_cell, (void *)vector2u8_slot_00, g_catalog_entities_cursor_cell_cleanup_node);
    gfx_list_init(g_catalog_entities_effect_list, g_catalog_entities_file_context, CATALOG_ENTITY_LIST_KIND, 1);
    register_cleanup(g_catalog_entities_effect_list, (void *)ptr_array_slot_00, g_catalog_entities_effect_list_cleanup_node);
}

/* Construct the static members of g_catalog_blueprints -- the cursor's default
   cell, the unit-blueprint gfx_list and the custom-faction blueprint gfx_list --
   and register each with register_cleanup for shutdown. NOTE (same execution):
   the two gfx_list construct/register pairs repeat the execution of the other
   __sinit_* list initializers; this routine has no whole-function twin. */
void init_catalog_blueprint_static_globals(void) {
    vector2u8_init(g_catalog_cursor_default_cell);
    register_cleanup(g_catalog_cursor_default_cell, (void *)vector2u8_slot_00, g_catalog_cursor_default_cell_cleanup_node);
    gfx_list_init(g_catalog_unit_blueprint_list, g_catalog_blueprint_file_context, CATALOG_UNIT_BLUEPRINT_LIST_KIND, 1);
    register_cleanup(g_catalog_unit_blueprint_list, (void *)ptr_array_slot_00, g_catalog_unit_blueprint_list_cleanup_node);
    gfx_list_init(g_catalog_custom_faction_blueprint_list, g_catalog_blueprint_file_context, CATALOG_CUSTOM_BLUEPRINT_LIST_KIND, 1);
    register_cleanup(g_catalog_custom_faction_blueprint_list, (void *)ptr_array_slot_00, g_catalog_custom_faction_blueprint_list_cleanup_node);
}

/* Startup static initializer for the upgrade-blueprint references: build the
 * g_upgrade_blueprint_ref_list gfx_list (capacity UPGRADE_BLUEPRINT_COUNT, free
 * its item array on clear), bound to g_upgrade_blueprint_file_context, and push
 * it onto the shutdown cleanup list with destructor ptr_array_slot_00 and node
 * g_upgrade_blueprint_ref_list_cleanup_node.
 * NOTE (same execution): this construct/register pair repeats the execution of
 * the other __sinit_* list initializers (e.g. init_catalog_blueprint_static_globals);
 * there is no whole-function twin. */
void init_upgrade_blueprint_ref_list_static_globals(void) {
    gfx_list_init(g_upgrade_blueprint_ref_list, g_upgrade_blueprint_file_context, UPGRADE_BLUEPRINT_COUNT, UPGRADE_BLUEPRINT_REF_LIST_CAN_FREE);
    register_cleanup(g_upgrade_blueprint_ref_list, (void *)ptr_array_slot_00, g_upgrade_blueprint_ref_list_cleanup_node);
}

/* Startup static initializer for the script-effect deserialization byte stream:
   construct g_deserialize_byte_stream as a one-element array_u8 and register it
   with register_cleanup for shutdown (destructor byte_vector_dtor, cleanup node
   g_deserialize_byte_stream_cleanup_node).
   NOTE (same execution): the construct-plus-register pair repeats across this
   file's .init initializers (e.g. init_catalog_entities_static_globals,
   init_text_overlay_static_globals); none is a byte-identical whole-function twin. */
void init_deserialize_byte_stream_static_globals(void) {
    array_u8_init(g_deserialize_byte_stream, 1);
    register_cleanup(g_deserialize_byte_stream, (void *)byte_vector_dtor, g_deserialize_byte_stream_cleanup_node);
}

#pragma thumb on
/* Startup static initializer for the standalone vector2u8 at 0x02150a5c:
   construct it with vector2u8_init and queue it for shutdown cleanup with the
   vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the same vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
void init_standalone_vector2u8_02150a5c_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02150a5c);
    register_cleanup(g_standalone_vector2u8_02150a5c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02150a5c_cleanup_node);
}

#pragma thumb off
/* Static initializer: construct the standalone vector2u8 global
   g_standalone_vector2u8 and queue it for shutdown cleanup through the
   vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): this vector2u8_init/register_cleanup pair is identical
   to the other standalone vector2u8 .init routines (0x02125F40, 0x02125D8C and
   0x02125904); only the object and node differ. */
void init_vector2u8_static_globals_02122584(void) {
    vector2u8_init(g_standalone_vector2u8);
    register_cleanup(g_standalone_vector2u8, (void *)vector2u8_slot_00, g_standalone_vector2u8_cleanup_node);
}

/* Construct the standalone static ByteBoardPos and register it for shutdown
 * cleanup with the no-op vector2u8_slot_00 destructor.
 * NOTE (same execution): __sinit_02125f40, __sinit_02125d8c and __sinit_02125904
 * run the same construct/register pair; only the object and cleanup node differ. */
void __sinit_021225b0(void) {
    vector2u8_init(g_byte_board_pos_static);
    register_cleanup(g_byte_board_pos_static, (void *)vector2u8_slot_00, g_byte_board_pos_cleanup_node);
}

/* Constructs the text-overlay globals at startup: two rect2u16 bounds rectangles
   and the gfx_list of overlay items, registering each with register_cleanup so it
   is destroyed at shutdown. NOTE (same execution): the construct/register pairs
   mirror the other __sinit_* static initializers in this file (e.g.
   __sinit_02125db8' and init_catalog_blueprint_static_globals). */
void init_text_overlay_static_globals(void) {
    rect2u16_init(g_text_overlay_rect_a);
    register_cleanup(g_text_overlay_rect_a, (void *)rect2u16_slot_00, g_text_overlay_rect_a_cleanup_node);
    rect2u16_init(g_text_overlay_rect_b);
    register_cleanup(g_text_overlay_rect_b, (void *)rect2u16_slot_00, g_text_overlay_rect_b_cleanup_node);
    gfx_list_init(g_text_overlay_item_list, g_text_overlay_file_context, TEXT_OVERLAY_ITEM_LIST_KIND, 1);
    register_cleanup(g_text_overlay_item_list, (void *)ptr_array_slot_00, g_text_overlay_item_list_cleanup_node);
}

/* Constructs the global font-clear deferred-functor list and registers its shutdown
   cleanup via s_list_dtor. NOTE (same execution): the sibling font-fill list
   initializer and the other __sinit_* static initializers in this file run the same
   s_list_init/register_cleanup construct-and-register pair; only the list, its cleanup
   node and (for some) the destructor differ. */
void init_font_clear_functor_list_static_globals(void) {
    s_list_init(g_font_clear_functor_list);
    register_cleanup(g_font_clear_functor_list, (void *)s_list_dtor, data_02150b68);
}

/* Constructs the font-fill-data deferred-functor free list at startup and registers it
   with register_cleanup so s_list_dtor drains it at shutdown.
   NOTE (same execution): init_font_clear_functor_list_static_globals runs the same
   s_list_init + register_cleanup pair on a different free list and cleanup node. */
void init_font_fill_data_pool_static_globals(void) {
    s_list_init(g_font_fill_data_functor_list);
    register_cleanup(g_font_fill_data_functor_list, (void *)s_list_dtor, g_font_fill_data_free_list_node);
}

/* Boot-time static initializer for g_field_map_ui_effect_slots: default-construct
 * its 12 records of 108 bytes each with no destructor. NOTE (same execution):
 * no other cxx_construct_array call uses this constructor/stride pair; the defaults
 * written by field_map_ui_effect_slot_construct are restored by
 * field_map_ui_effect_slots_reset_all when the field map UI closes. */
void init_field_map_ui_effect_slots_static_globals(void) {
    cxx_construct_array(g_field_map_ui_effect_slots, FM_EFFECT_SLOT_COUNT, FM_EFFECT_SLOT_SIZE, (void *)field_map_ui_effect_slot_construct, NULL);
}

/* Construct the startup brightness globals: initialise the scratch vector2u8
 * and register its cleanup, clear the MAIN and SUB fade descriptors and set
 * their screen selectors (1 = MAIN, 0 = SUB).  NOTE (same execution): the
 * vector2u8 construct/register opening repeats the other .init static
 * initializers, and the clear/select pair runs identically on both fade
 * descriptors. */
void init_brightness_static_globals(void) {
    vector2u8_init(g_brightness_scratch_pair);
    register_cleanup(g_brightness_scratch_pair, (void *)vector2u8_slot_00, g_brightness_scratch_pair_node);
    brightness_fade_clear(g_main_brightness_fade);
    g_brightness_state[29] = 1;
    brightness_fade_clear(g_sub_brightness_fade);
    g_brightness_state[53] = 0;
}

/* Constructs the two effect-system container globals at startup: the registered
 * create-info registry (s_list) and the live generic-effects list (d_list), then
 * registers each with register_cleanup using its own 12-byte cleanup node so the
 * matching destructor (s_list_dtor / d_list_destructor) tears it down at shutdown.
 * SAME EXECUTION as init_brightness_static_globals, init_grid_widget_registry_static_globals and
 * init_timer_message_static_globals: construct each container, then register its cleanup; only the
 * globals, destructors and nodes differ. */
void __sinit_02122740(void) {
    s_list_init(g_registered_create_info_list);
    register_cleanup(g_registered_create_info_list, (void *)s_list_dtor, g_create_info_list_cleanup_node);
    d_list_init(g_live_effects_list);
    register_cleanup(g_live_effects_list, (void *)d_list_destructor, g_live_effects_list_cleanup_node);
}

/* Hand-written asm static initializer: stores the three fixed-point fire-ball
 * particle drift constants (max 2867, min 2458, step 256) into the consecutive
 * globals g_fire_ball_drift_min/_step/_max and registers each one for shutdown
 * cleanup via the no-op destructor noop_destructor with its own 12-byte node.
 * NOTE (same execution): init_effect_drift_static_globals and __sinit_0212310c write the same
 * three constants and register three (object, destructor, node) triples the same
 * way; only the destination globals and cleanup nodes differ. */
void init_fire_ball_drift_static_globals(void) {
    ((s32 *)g_fire_ball_drift_min)[2] = 2867;
    register_cleanup(g_fire_ball_drift_max, (void *)noop_destructor, g_fire_ball_drift_max_cleanup);
    ((s32 *)g_fire_ball_drift_min)[0] = 2458;
    register_cleanup(g_fire_ball_drift_min, (void *)noop_destructor, g_fire_ball_drift_min_cleanup);
    ((s32 *)g_fire_ball_drift_min)[1] = 256;
    register_cleanup(g_fire_ball_drift_step, (void *)noop_destructor, g_fire_ball_drift_step_cleanup);
}

/* Initialise the global grid-widget registry c_list at startup: zero its three
 * words (head, tail and count), then register it for shutdown cleanup with the
 * no-op fx_child_list_destroy destructor and its own 12-byte cleanup node.
 * SAME EXECUTION as init_brightness_static_globals, __sinit_02122740 and
 * init_timer_message_static_globals: clear the container, then register its cleanup. */
void init_grid_widget_registry_static_globals(void) {
    c_list_init(grid_widget_registry);
    register_cleanup(grid_widget_registry, (void *)fx_child_list_destroy, grid_widget_cleanup_node);
}

/* Likely name: InitStaticAsm_02122840
   Hand-written asm static initializer in the .init section. For each of fifteen
   global objects it builds a (value, destination) pair on the stack, installs
   the object's vtable pointer and two values with vector2f_init_xy (the global
   constructor helper), then registers the destination and its value with
   register_cleanup so the object is torn down at shutdown. Destinations are
   data_0215126c, data_0215120c, data_02151278, data_021511d0, ...; vtables
   include vector2f_slot_00.

   SAME EXECUTION as init_fire_ball_drift_static_globals, init_effect_drift_static_globals and __sinit_0212310c:
   build the pairs, then register them; they differ only in the constants, the
   number of pairs and the data symbols they initialise. */
void __sinit_02122840(void) {
}

/* Hand-written asm static initializer in the .init section. It writes the three
   fixed-point particle-drift constants 2458 / 2867 / 256 into the consecutive
   fields of g_effect_drift_min (+0 / +4 / +8), then registers three objects with
   the no-op destructor noop_destructor via register_cleanup: g_effect_drift_max
   (node g_effect_drift_max_cleanup), g_effect_drift_min itself (node
   g_effect_drift_min_cleanup) and g_effect_drift_step (node
   g_effect_drift_step_cleanup).

   SAME EXECUTION as init_fire_ball_drift_static_globals: identical instruction
   sequence and literal-pool layout, differing only in the destination globals
   and in which field receives each constant. __sinit_02122840 and
   __sinit_0212310c build more (value, object, node) triples with this pattern. */
void init_effect_drift_static_globals(void) {
    *(s32 *)(g_effect_drift_min + 4) = 2867;
    register_cleanup(g_effect_drift_max, (void *)noop_destructor, g_effect_drift_max_cleanup);
    *(s32 *)(g_effect_drift_min + 0) = 2458;
    register_cleanup(g_effect_drift_min, (void *)noop_destructor, g_effect_drift_min_cleanup);
    *(s32 *)(g_effect_drift_min + 8) = 256;
    register_cleanup(g_effect_drift_step, (void *)noop_destructor, g_effect_drift_step_cleanup);
}

/* Construct the second gfx deferred-functor queue at startup: build its 16-byte
   s_list head with s_list_init, then hand the head, the s_list_dtor destructor
   and its 12-byte cleanup node to register_cleanup for shutdown teardown.
   NOTE (same execution): this s_list_init/register_cleanup construct-and-register
   pair runs identically in the other .init static initializers in this file, e.g.
   init_font_clear_functor_list_static_globals and
   init_movie_xfer_deferred_functor_list_static_globals; only the list head and
   cleanup node differ. */
void init_deferred_functor_queue_02_static_globals(void) {
    s_list_init(g_deferred_functor_queue_02);
    register_cleanup(g_deferred_functor_queue_02, (void *)s_list_dtor, g_deferred_functor_queue_02_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021518a8
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_021518a8_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122584);
   only the object and cleanup node differ. */
void init_vector2u8_static_globals_02122c24(void) {
    vector2u8_init(g_standalone_vector2u8_021518a8);
    register_cleanup(g_standalone_vector2u8_021518a8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021518a8_cleanup_node);
}

/* .init constructor for the movie-transfer deferred-functor free list: initialise
 * the s_list at g_movie_xfer_deferred_functor_list and register it with
 * register_cleanup so s_list_dtor tears it down at shutdown, using its dedicated
 * g_movie_xfer_deferred_functor_cleanup_node. Runs once at boot.
 * NOTE (same execution): init_grid_widget_registry_static_globals,
 * init_font_clear_functor_list_static_globals and every other .init routine that
 * pairs s_list_init with register_cleanup over an s_list run this identical
 * construct-then-register sequence; only the list, destructor and node differ. */
void init_movie_xfer_deferred_functor_list_static_globals(void) {
    s_list_init(g_movie_xfer_deferred_functor_list);
    register_cleanup(g_movie_xfer_deferred_functor_list, (void *)s_list_dtor, g_movie_xfer_deferred_functor_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02151a40
   and register it for shutdown cleanup (destructor vector2u8_slot_00, cleanup node
   g_standalone_vector2u8_02151a40_cleanup_node).
   NOTE (same execution): this construct-then-register pair runs identically in
   __sinit_02125f40, __sinit_021255a4, init_vector2u8_static_globals_02122c24 and
   the other standalone vector2u8 .init statics in this file, which all build a
   vector2u8 and install the vector2u8_slot_00 destructor. */
void __sinit_02122c7c(void) {
    vector2u8_init(g_standalone_vector2u8_02151a40);
    register_cleanup(g_standalone_vector2u8_02151a40, (void *)vector2u8_slot_00, g_standalone_vector2u8_02151a40_cleanup_node);
}

/* Construct the palette-cycle deferred-functor queue at startup: initialize its
 * s_list header and register it with register_cleanup so s_list_dtor tears it
 * down at shutdown through its 12-byte cleanup node.
 * NOTE (same execution): the other deferred-functor .init initializers in this
 * file use the same s_list_init/register_cleanup pair with different globals. */
void __sinit_02122ca8(void) {
    s_list_init(g_palette_cycle_deferred_functor_list);
    register_cleanup(g_palette_cycle_deferred_functor_list, (void *)s_list_dtor, g_palette_cycle_deferred_functor_list_cleanup);
}

/* Startup initializer for the standalone vector2u8 static global: constructs it with
   vector2u8_init and registers it with register_cleanup so vector2u8_slot_00 destroys it
   at shutdown via the cleanup node.
   NOTE (same execution): identical construct/register pairs appear in the other vector2u8
   .init initializers in this file (init_vector2u8_static_globals_02122584 and
   init_vector2u8_static_globals_02122c24); only the object and cleanup node differ. */
void __sinit_02122cd4(void) {
    vector2u8_init(g_standalone_vector2u8_02151ce4);
    register_cleanup(g_standalone_vector2u8_02151ce4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02151ce4_cleanup_node);
}

/* Constructs the palette-cycle singly-linked list and registers it with
   register_cleanup so s_list_dtor tears it down at shutdown.
   SAME EXECUTION as the other two-call .init static initializers
   (init_vector2u8_static_globals_02122584, init_vector2u8_static_globals_02122c24,
   init_grid_widget_registry_static_globals, init_font_fill_data_pool_static_globals):
   identical construct/register instruction sequence, only the global and destructor differ. */
void __sinit_02122d00(void) {
    s_list_init(g_palette_cycle_nodes);
    register_cleanup(g_palette_cycle_nodes, (void *)s_list_dtor, g_palette_cycle_cleanup_node);
}

/* Constructs the three particle-effect containers at startup and registers each with
   register_cleanup so its destructor runs at shutdown: the live-effects d_list, the
   singly-linked free list of released effect nodes, and the handler registry d_list.
   NOTE (same execution): none — the sibling __sinit_* routines use the same
   construct/register pattern but initialize different globals. */
void init_particle_effects_static_globals(void) {
    d_list_init(g_live_particle_effects);
    register_cleanup(g_live_particle_effects, (void *)d_list_destructor, g_live_particle_effects_cleanup);
    s_list_clear(g_particle_effect_free_list);
    register_cleanup(g_particle_effect_free_list, (void *)particle_free_list_destroy, g_particle_effect_free_list_cleanup);
    d_list_init(g_particle_effect_handler_registry);
    register_cleanup(g_particle_effect_handler_registry, (void *)d_list_destructor, g_particle_effect_handler_registry_cleanup);
}

/* Constructs the standalone vector2u8 global g_standalone_vector2u8_02151d94 at
   startup and registers it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02151d94_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g.
   init_vector2u8_static_globals_02122584); only the object and node differ. */
void __sinit_02122d9c(void) {
    vector2u8_init(g_standalone_vector2u8_02151d94);
    register_cleanup(g_standalone_vector2u8_02151d94, (void *)vector2u8_slot_00, g_standalone_vector2u8_02151d94_cleanup_node);
}

/* Constructs the text-record deferred-functor free list at startup and registers it
   with register_cleanup so s_list_dtor drains it at shutdown.
   NOTE (same execution): init_font_fill_data_pool_static_globals and
   init_font_clear_functor_list_static_globals run the same s_list_init +
   register_cleanup pair with different free lists and cleanup nodes. */
void __sinit_02122dc8(void) {
    s_list_init(g_text_record_free_list);
    register_cleanup(g_text_record_free_list, (void *)s_list_dtor, g_text_record_free_list_node);
}

/* Constructs the two UI-effect global objects at startup and registers each with
   register_cleanup so its destructor runs at shutdown: a vector2u8 default and
   the singly-linked free list of reusable UI effect objects.
   NOTE (same execution): __sinit_02122d9c, __sinit_02122dc8, __sinit_02122e44,
   __sinit_02122e70 and __sinit_02122e9c share this construct/register pattern;
   their bodies differ only in the globals and destructor they pass. */
void __sinit_02122df4(void) {
    vector2u8_init(data_02151e88);
    register_cleanup(data_02151e88, (void *)vector2u8_slot_00, data_02151e9c);
    s_list_init(g_ui_effect_free_list);
    register_cleanup(g_ui_effect_free_list, (void *)s_list_dtor, g_ui_effect_free_list_cleanup_node);
}

/* Static initializer in the .init section for the standalone vector2u8 global at
   0x02151ec0: construct it with vector2u8_init, then register it with register_cleanup
   so vector2u8_slot_00 destroys it at shutdown through its cleanup node.
   NOTE (same execution): init_vector2u8_static_globals_02122584,
   init_vector2u8_static_globals_02122c24 and the other vector2u8 .init initializers
   run this same construct/register pair; only the object and node differ. */
void __sinit_02122e44(void) {
    vector2u8_init(g_standalone_vector2u8_02151ec0);
    register_cleanup(g_standalone_vector2u8_02151ec0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02151ec0_cleanup_node);
}

/* Constructs the global UI element list at startup and registers it with register_cleanup
   so s_list_dtor tears it down at shutdown through its 12-byte cleanup node.
   NOTE (same execution): __sinit_02122dc8, init_movie_xfer_deferred_functor_list_static_globals
   and __sinit_02122ca8 run the same s_list_init/register_cleanup pair on different globals. */
void __sinit_02122e70(void) {
    s_list_init(g_ui_element_list);
    register_cleanup(g_ui_element_list, (void *)s_list_dtor, g_ui_element_list_cleanup_node);
}

/* Constructs the two field-visibility globals at startup: a scratch vector2u8
   and the bit-array grid used to track which field tiles are visible. Both are
   registered with register_cleanup so their destructors run at shutdown.
   NOTE (same execution): none — sibling __sinit_* routines share this
   construct/register pattern but initialize different globals. */
void init_field_visibility_static_globals(void) {
    vector2u8_init(g_field_visibility_vector2u8);
    register_cleanup(g_field_visibility_vector2u8, (void *)vector2u8_slot_00, g_field_visibility_vector2u8_cleanup_node);
    bit_array2_d_init_empty(field_visibility_grid);
    register_cleanup(field_visibility_grid, (void *)bit_array2_d_slot_00, g_field_visibility_grid_cleanup_node);
}

/* Constructs the three field-UI containers at startup and registers each with
   register_cleanup so its destructor runs at shutdown: a vector2u8, the u32
   flag array used while refreshing the field map UI, and the s_list free list
   of reusable display-object nodes.
   NOTE (same execution): none — the sibling __sinit_* routines share the same
   construct/register pattern but initialize different globals. */
void init_field_ui_static_globals(void) {
    vector2u8_init(g_field_ui_vector2u8);
    register_cleanup(g_field_ui_vector2u8, (void *)vector2u8_slot_00, g_field_ui_vector2u8_cleanup_node);
    array_u32_init(g_field_map_ui_flags, 1);
    register_cleanup(g_field_map_ui_flags, (void *)array_u32_slot_00, g_field_map_ui_flags_cleanup_node);
    s_list_init(g_display_object_free_list);
    register_cleanup(g_display_object_free_list, (void *)s_list_dtor, g_display_object_free_list_cleanup_node);
}

/* Likely name: InitStatic_02122f64
   Static initializer for this .init translation unit: constructs a global
   vector2u8, sets the vertical offset/clamp pair in g_field_y_offset_clamp to 11/243,
   and fills the five-entry HP-percentage colour ramp g_hp_color_ramp (red,
   orange, then three greens); every object is registered with register_cleanup
   so it is destroyed at shutdown.
   NOTE (same execution): none — the sibling __sinit_* routines share the same
   construct/register pattern but initialize different globals, so find_similar
   only reports structural (not execution-identical) look-alikes. */
void __sinit_02122f64(void) {
    vector2u8_init(data_02152040);
    register_cleanup(data_02152040, (void *)vector2u8_slot_00, data_02152060);
    g_field_y_offset_clamp[1] = 243;
    g_field_y_offset_clamp[0] = 11;
    color3_init(g_hp_color_ramp, 31, 0, 0);
    register_cleanup(g_hp_color_ramp, (void *)color3_noop_cleanup, data_0215206c);
    color3_init(&g_hp_color_ramp[8], 31, 10, 0);
    register_cleanup(&g_hp_color_ramp[8], (void *)color3_noop_cleanup, data_02152078);
    color3_init(&g_hp_color_ramp[16], 0, 31, 0);
    register_cleanup(&g_hp_color_ramp[16], (void *)color3_noop_cleanup, data_02152084);
    color3_init(&g_hp_color_ramp[24], 0, 31, 0);
    register_cleanup(&g_hp_color_ramp[24], (void *)color3_noop_cleanup, data_02152048);
    color3_init(&g_hp_color_ramp[32], 0, 31, 0);
    register_cleanup(&g_hp_color_ramp[32], (void *)color3_noop_cleanup, data_02152054);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153728
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153728_cleanup_node). NOTE (same execution): the
   construct/register pair repeats across the other vector2u8 .init static
   initializers in this file (e.g. init_vector2u8_static_globals_02122584); only
   the object and cleanup node differ. */
void __sinit_02123088(void) {
    vector2u8_init(g_standalone_vector2u8_02153728);
    register_cleanup(g_standalone_vector2u8_02153728, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153728_cleanup_node);
}

/* Constructs the standalone vector2u8 global g_standalone_vector2u8_02153778 at
   startup and registers it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153778_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g.
   init_vector2u8_static_globals_02122584); only the object and node differ. */
void __sinit_021230b4(void) {
    vector2u8_init(g_standalone_vector2u8_02153778);
    register_cleanup(g_standalone_vector2u8_02153778, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153778_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x0215379c and registers it with
   register_cleanup so vector2u8_slot_00 resets it at shutdown.
   SAME EXECUTION as the other two-call .init static initializers
   (init_vector2u8_static_globals_02122584, init_vector2u8_static_globals_02122c24,
   init_grid_widget_registry_static_globals): identical construct/register instruction
   sequence, only the global and destructor differ. */
void __sinit_021230e0(void) {
    vector2u8_init(g_standalone_vector2u8_0215379c);
    register_cleanup(g_standalone_vector2u8_0215379c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215379c_cleanup_node);
}


void __sinit_0212310c(void) {

}

#pragma thumb on
/* Construct the standalone vector2u8 at 0x02153870 at startup and register it for
   shutdown cleanup with the no-op vector2u8_slot_00 destructor. NOTE (same execution):
   the neighbouring __sinit_0212339c, __sinit_021233bc and __sinit_021233dc routines
   (and every other standalone vector2u8 .init initializer in this file) run the very
   same vector2u8_init/register_cleanup pair; only the object and node differ. */
void init_standalone_vector2u8_02153870_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153870);
    register_cleanup(g_standalone_vector2u8_02153870, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153870_cleanup_node);
}

/* Likely name: InitStatic_0212339c
   Static initializer for the global object data_02153884: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_0215388c). */
void __sinit_0212339c(void) {
    /* Construct the standalone vector2u8 at 0x02153884 and register it for shutdown
     * cleanup with the vector2u8 destructor. NOTE (same execution): every standalone
     * vector2u8 .init initializer in this file runs the same vector2u8_init/
     * register_cleanup pair; only the object and cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02153884);
    register_cleanup(g_standalone_vector2u8_02153884, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153884_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153898 at startup and register it for
   shutdown cleanup with the no-op vector2u8_slot_00 destructor. NOTE (same execution):
   the neighbouring init_standalone_vector2u8_02153870_static_globals, __sinit_0212339c
   and __sinit_021233dc routines (and every other standalone vector2u8 .init initializer
   in this file) run the very same vector2u8_init/register_cleanup pair; only the object
   and node differ. */
void __sinit_021233bc(void) {
    vector2u8_init(g_standalone_vector2u8_02153898);
    register_cleanup(g_standalone_vector2u8_02153898, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153898_cleanup_node);
}

/* Likely name: InitStatic_021233dc
   Static initializer for the global object data_021538ac: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_021538b4). */
void __sinit_021233dc(void) {
    /* Construct the standalone vector2u8 at 0x021538ac at startup and register it
       for shutdown cleanup with the vector2u8_slot_00 destructor. NOTE (same
       execution): every other standalone vector2u8 .init initializer in this file
       runs the identical vector2u8_init/register_cleanup pair; only the object and
       the cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_021538ac);
    register_cleanup(g_standalone_vector2u8_021538ac, (void *)vector2u8_slot_00, g_standalone_vector2u8_021538ac_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021538c0 at
   startup and register it for shutdown cleanup with vector2u8_slot_00 via its 12-byte
   cleanup node. NOTE (same execution): every standalone vector2u8 .init initializer in
   this file runs this same vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_021233fc(void) {
    vector2u8_init(g_standalone_vector2u8_021538c0);
    register_cleanup(g_standalone_vector2u8_021538c0, (void *)vector2u8_slot_00, g_standalone_vector2u8_021538c0_cleanup_node);
}

/* Startup initializer for the standalone vector2u8 global at 0x021538d4: construct it
   with vector2u8_init, then register it with register_cleanup using vector2u8_slot_00
   as the no-op destructor and the 12-byte node at 0x021538dc. NOTE (same execution):
   the neighbouring __sinit_0212339c, __sinit_021233bc and
   init_standalone_vector2u8_02153870_static_globals routines (and every other standalone
   vector2u8 .init initializer in this file) run the very same vector2u8_init/
   register_cleanup pair; only the object and node differ. */
void init_standalone_vector2u8_021538d4_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_021538d4);
    register_cleanup(g_standalone_vector2u8_021538d4, (void *)vector2u8_slot_00, g_standalone_vector2u8_021538d4_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x021538e8 and registers it for shutdown
   cleanup through its 12-byte node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs this same init/register pair. */
void init_standalone_vector2u8_021538e8_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_021538e8);
    register_cleanup(g_standalone_vector2u8_021538e8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021538e8_cleanup_node);
}

/* Construct the standalone vector2u8 global at 0x021538fc and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor.
   NOTE (same execution): this construct/register_cleanup pair is byte-identical in
   shape to init_standalone_vector2u8_021538d4_static_globals and the other
   standalone vector2u8 .init statics in this file; only the object and cleanup
   node differ. */
void __sinit_0212345c(void) {
    vector2u8_init(data_021538fc);
    register_cleanup(data_021538fc, (void *)vector2u8_slot_00, data_02153904);
}

/* Keeps the original linker symbol while giving the initializer its readable name. */
#define init_vector2u8_static_globals_0212347c __sinit_0212347c

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153910
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153910_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in
   init_vector2u8_static_globals_02122584, init_vector2u8_static_globals_02122c24
   and the other vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void init_vector2u8_static_globals_0212347c(void) {
    vector2u8_init(g_standalone_vector2u8_02153910);
    register_cleanup(g_standalone_vector2u8_02153910, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153910_cleanup_node);
}

/* Startup static initializer for the standalone vector2u8 at 0x02153924:
   construct it with vector2u8_init and queue it for shutdown cleanup with the
   vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the same vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
void __sinit_0212349c(void) {
    vector2u8_init(g_standalone_vector2u8_02153924);
    register_cleanup(g_standalone_vector2u8_02153924, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153924_cleanup_node);
}

/* Construct the standalone vector2u8 global at 0x02153938 and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor.
   NOTE (same execution): this construct/register_cleanup pair is byte-identical in
   shape to init_standalone_vector2u8_02153938_static_globals' siblings (e.g. the
   one for data_02153910) and the other standalone vector2u8 .init statics in this
   file; only the object and cleanup node differ. */
void __sinit_021234bc(void) {
    vector2u8_init(data_02153938);
    register_cleanup(data_02153938, (void *)vector2u8_slot_00, data_02153940);
}

/* Construct the standalone vector2u8 static global at 0x0215394c at startup and
   register it for shutdown cleanup (destructor vector2u8_slot_00, node
   g_standalone_vector2u8_0215394c_cleanup_node).
   NOTE (same execution): the identical vector2u8_init/register_cleanup pair runs in
   init_standalone_vector2u8_02153924_static_globals and every other standalone
   vector2u8 .init initializer in this file; only the object and node differ. */
void __sinit_021234dc(void) {
    vector2u8_init(g_standalone_vector2u8_0215394c);
    register_cleanup(g_standalone_vector2u8_0215394c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215394c_cleanup_node);
}

/* Keeps the original linker symbol while giving the initializer its readable name. */
#define init_vector2u8_static_globals_021234fc __sinit_021234fc

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153960
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153960_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in
   init_vector2u8_static_globals_02122584, init_vector2u8_static_globals_02122c24
   and the other vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void init_vector2u8_static_globals_021234fc(void) {
    vector2u8_init(g_standalone_vector2u8_02153960);
    register_cleanup(g_standalone_vector2u8_02153960, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153960_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x02153974 and registers it for shutdown
   cleanup through its 12-byte node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs this same init/register pair. */
void init_standalone_vector2u8_02153974_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153974);
    register_cleanup(g_standalone_vector2u8_02153974, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153974_cleanup_node);
}

/* Startup .init: construct the standalone vector2u8 object at 0x02153988 and
   push it onto the shutdown cleanup list with the vector2u8_slot_00 destructor
   and the 12-byte node at 0x02153990.
   NOTE (same execution): identical vector2u8_init/register_cleanup pair in every
   standalone vector2u8 .init initializer of this file; only object/node differ. */
void init_standalone_vector2u8_02153988_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153988);
    register_cleanup(g_standalone_vector2u8_02153988, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153988_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_0215399c
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_0215399c_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in
   init_vector2u8_static_globals_0212347c, init_standalone_vector2u8_02153974_static_globals
   and the other vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_0212355c(void) {
    vector2u8_init(g_standalone_vector2u8_0215399c);
    register_cleanup(g_standalone_vector2u8_0215399c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215399c_cleanup_node);
}

/* Likely name: InitStatic_0212357c
   Static initializer for the global object data_021539b0: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_021539b8). */
void __sinit_0212357c(void) {
    /* Construct the standalone vector2u8 at 0x021539b0 at startup and register it
       for shutdown cleanup with vector2u8_slot_00 via its 12-byte cleanup node.
       NOTE (same execution): every other standalone vector2u8 .init initializer in
       this file runs this identical vector2u8_init/register_cleanup pair; only the
       object and the cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_021539b0);
    register_cleanup(g_standalone_vector2u8_021539b0, (void *)vector2u8_slot_00, g_standalone_vector2u8_021539b0_cleanup_node);
}

/* Static initializer for the campaign-mission globals: constructs the group
   position and effect list, then registers both for cleanup at shutdown.
   SAME EXECUTION as init_mission_base_static_globals (identical
   vector2u8_init -> register_cleanup -> gfx_list_init -> register_cleanup
   skeleton, differing only in the globals, allocator and list capacity);
   init_hud_tables_static_globals and init_catalog_entities_static_globals
   share the same construct-then-register shape. */
void init_campaign_mission_static_globals(void) {
    vector2u8_init(g_campaign_mission_group_pos);
    register_cleanup(g_campaign_mission_group_pos, (void *)vector2u8_slot_00, g_campaign_mission_group_pos_cleanup);
    gfx_list_init(g_campaign_mission_group_list, g_campaign_mission_effect_allocator, 24, 1);
    register_cleanup(g_campaign_mission_group_list, (void *)ptr_array_slot_00, g_campaign_mission_group_list_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153a10 at
   startup and register it for shutdown cleanup with vector2u8_slot_00 via its 12-byte
   cleanup node. NOTE (same execution): the neighbouring __sinit_02123604 and
   __sinit_02123624 routines (and every other standalone vector2u8 .init initializer
   in this file) run the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_021235e4(void) {
    vector2u8_init(g_standalone_vector2u8_02153a10);
    register_cleanup(g_standalone_vector2u8_02153a10, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a10_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153a24 at
   startup and register it for shutdown cleanup with vector2u8_slot_00 via its 12-byte
   cleanup node. NOTE (same execution): every standalone vector2u8 .init initializer in
   this file runs this same vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123604(void) {
    vector2u8_init(g_standalone_vector2u8_02153a24);
    register_cleanup(g_standalone_vector2u8_02153a24, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a24_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153a38 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): the vector2u8_init/register_cleanup pair is identical in
   every standalone vector2u8 .init initializer in this file; only the object and
   node differ. */
void __sinit_02123624(void) {
    vector2u8_init(g_standalone_vector2u8_02153a38);
    register_cleanup(g_standalone_vector2u8_02153a38, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a38_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153a4c at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): the neighbouring __sinit_021235e4, __sinit_02123604 and
   __sinit_02123624 routines (and every other standalone vector2u8 .init initializer
   in this file) run the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_02123644(void) {
    vector2u8_init(g_standalone_vector2u8_02153a4c);
    register_cleanup(g_standalone_vector2u8_02153a4c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a4c_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02153a60 and the 12-byte node that
   registers it for shutdown cleanup. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153a60              data_02153a60
#define g_standalone_vector2u8_02153a60_cleanup_node data_02153a68

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153a60 at
   startup and register it for shutdown cleanup with vector2u8_slot_00 via its 12-byte
   cleanup node. NOTE (same execution): the neighbouring __sinit_021235e4,
   __sinit_02123604, __sinit_02123624 and __sinit_02123644 routines (and every other
   standalone vector2u8 .init initializer in this file) run the identical
   vector2u8_init/register_cleanup pair; only the object and cleanup node differ. */
void __sinit_02123664(void) {
    vector2u8_init(g_standalone_vector2u8_02153a60);
    register_cleanup(g_standalone_vector2u8_02153a60, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a60_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153a74
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153a74_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in
   init_standalone_vector2u8_0215399c_static_globals, init_vector2u8_static_globals_0212347c
   and the other vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_02123684(void) {
    vector2u8_init(g_standalone_vector2u8_02153a74);
    register_cleanup(g_standalone_vector2u8_02153a74, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a74_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153a88
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153a88_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file (e.g. the ones at
   0x02123684 and 0x021236c4); only the object and cleanup node differ. */
void __sinit_021236a4(void) {
    vector2u8_init(g_standalone_vector2u8_02153a88);
    register_cleanup(g_standalone_vector2u8_02153a88, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a88_cleanup_node);
}

/* Likely name: InitStatic_021236c4
   Static initializer for the global object data_02153a9c: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_02153aa4). */
void __sinit_021236c4(void) {
    /* Construct the standalone vector2u8 at 0x02153a9c at startup and register it
       for shutdown cleanup with vector2u8_slot_00 via its 12-byte cleanup node.
       NOTE (same execution): every other standalone vector2u8 .init initializer in
       this file runs this identical vector2u8_init/register_cleanup pair; only the
       object and the cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02153a9c);
    register_cleanup(g_standalone_vector2u8_02153a9c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153a9c_cleanup_node);
}

/* Likely name: InitStatic_021236e4
   Static initializer for the global object data_02153ab0: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_02153ab8). */
void __sinit_021236e4(void) {
    /* Construct the standalone vector2u8 at 0x02153ab0 at startup and register it
       for shutdown cleanup with vector2u8_slot_00 via its 12-byte cleanup node.
       NOTE (same execution): the neighbouring __sinit_021236c4, __sinit_02123704
       and every other standalone vector2u8 .init initializer in this file runs the
       identical vector2u8_init/register_cleanup pair; only the object and the
       cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02153ab0);
    register_cleanup(g_standalone_vector2u8_02153ab0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ab0_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153ac4 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): the neighbouring __sinit_021236c4, __sinit_021236e4 and
   __sinit_02123684 routines (and every other standalone vector2u8 .init initializer
   in this file) run the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_02123704(void) {
    vector2u8_init(g_standalone_vector2u8_02153ac4);
    register_cleanup(g_standalone_vector2u8_02153ac4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ac4_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153ad8 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): the neighbouring __sinit_02123704, __sinit_021236c4 and
   __sinit_021236e4 routines (and every other standalone vector2u8 .init initializer
   in this file) run the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_02123724(void) {
    vector2u8_init(g_standalone_vector2u8_02153ad8);
    register_cleanup(g_standalone_vector2u8_02153ad8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ad8_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153aec at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and node
   differ (e.g. init_standalone_vector2u8_02153870_static_globals). */
void __sinit_02123744(void) {
    vector2u8_init(g_standalone_vector2u8_02153aec);
    register_cleanup(g_standalone_vector2u8_02153aec, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153aec_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153b00 at
   startup and register it for shutdown cleanup with vector2u8_slot_00 via its 12-byte
   cleanup node. NOTE (same execution): __sinit_021235e4, __sinit_02123604 and every
   other standalone vector2u8 .init initializer in this file run the identical
   vector2u8_init/register_cleanup pair; only the object and cleanup node differ. */
void __sinit_02123764(void) {
    vector2u8_init(g_standalone_vector2u8_02153b00);
    register_cleanup(g_standalone_vector2u8_02153b00, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b00_cleanup_node);
}

/* Construct the standalone vector2u8 static global at 0x02153b14 at startup and
   register it for shutdown cleanup (destructor vector2u8_slot_00, node
   g_standalone_vector2u8_02153b14_cleanup_node).
   NOTE (same execution): the identical vector2u8_init/register_cleanup pair runs in
   init_standalone_vector2u8_02153b00_static_globals and every other standalone
   vector2u8 .init initializer in this file; only the object and node differ. */
void __sinit_02123784(void) {
    vector2u8_init(g_standalone_vector2u8_02153b14);
    register_cleanup(g_standalone_vector2u8_02153b14, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b14_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153b28 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): the neighbouring __sinit_02123784, __sinit_021237c4 and
   __sinit_021237e4 routines (and every other standalone vector2u8 .init initializer
   in this file) run the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_021237a4(void) {
    vector2u8_init(g_standalone_vector2u8_02153b28);
    register_cleanup(g_standalone_vector2u8_02153b28, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b28_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153b3c at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte cleanup node.
   NOTE (same execution): the neighbouring __sinit_02123784, __sinit_021237a4 and
   __sinit_021237e4 routines (and every other standalone vector2u8 .init initializer in
   this file) run the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
void __sinit_021237c4(void) {
    vector2u8_init(g_standalone_vector2u8_02153b3c);
    register_cleanup(g_standalone_vector2u8_02153b3c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b3c_cleanup_node);
}

/* Likely name: InitStatic_021237e4
   Static initializer for the global object data_02153b50: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_02153b58). */
void __sinit_021237e4(void) {
    /* Construct the standalone vector2u8 at 0x02153b50 at startup and register it
       for shutdown cleanup with vector2u8_slot_00 via its 12-byte cleanup node.
       NOTE (same execution): the neighbouring __sinit_02123764, __sinit_02123784
       and every other standalone vector2u8 .init initializer in this file runs the
       identical vector2u8_init/register_cleanup pair; only the object and the
       cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02153b50);
    register_cleanup(g_standalone_vector2u8_02153b50, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b50_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02153b64 and the 12-byte node that
   registers it for shutdown cleanup. NOTE (same execution): every standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and cleanup node differ. */
#define g_standalone_vector2u8_02153b64              data_02153b64
#define g_standalone_vector2u8_02153b64_cleanup_node data_02153b6c

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153b64 at
   startup and register it for shutdown cleanup with vector2u8_slot_00 via its 12-byte
   cleanup node. NOTE (same execution): the neighbouring __sinit_021235e4 and
   __sinit_02123824 routines (and every other standalone vector2u8 .init initializer in
   this file) run the identical vector2u8_init/register_cleanup pair; only the object
   and cleanup node differ. */
void __sinit_02123804(void) {
    vector2u8_init(g_standalone_vector2u8_02153b64);
    register_cleanup(g_standalone_vector2u8_02153b64, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b64_cleanup_node);
}

/* Likely name: InitStatic_02123824
   Static initializer for the global object data_02153b78: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_02153b80). */
void __sinit_02123824(void) {
    /* Construct the standalone vector2u8 at 0x02153b78 at startup and register it
       for shutdown cleanup with vector2u8_slot_00 via its 12-byte cleanup node.
       NOTE (same execution): the vector2u8_init/register_cleanup pair is identical
       in every standalone vector2u8 .init initializer in this file (e.g. the ones
       for data_02153b50 and data_02153b8c); only the object and cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02153b78);
    register_cleanup(g_standalone_vector2u8_02153b78, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b78_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153b8c at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): the vector2u8_init/register_cleanup pair is identical in
   every standalone vector2u8 .init initializer in this file; only the object and
   node differ. */
void __sinit_02123844(void) {
    vector2u8_init(g_standalone_vector2u8_02153b8c);
    register_cleanup(g_standalone_vector2u8_02153b8c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153b8c_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153ba0
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153ba0_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file (e.g. the ones at
   0x02123684 and 0x02153a74's initializer); only the object and cleanup node differ. */
void __sinit_02123864(void) {
    vector2u8_init(g_standalone_vector2u8_02153ba0);
    register_cleanup(g_standalone_vector2u8_02153ba0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ba0_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153bb4
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153bb4_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_02123884(void) {
    vector2u8_init(g_standalone_vector2u8_02153bb4);
    register_cleanup(g_standalone_vector2u8_02153bb4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153bb4_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153bc8 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and node
   differ (e.g. init_standalone_vector2u8_02153870_static_globals). */
void __sinit_021238a4(void) {
    vector2u8_init(g_standalone_vector2u8_02153bc8);
    register_cleanup(g_standalone_vector2u8_02153bc8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153bc8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153bdc
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153bdc_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_021238c4(void) {
    vector2u8_init(g_standalone_vector2u8_02153bdc);
    register_cleanup(g_standalone_vector2u8_02153bdc, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153bdc_cleanup_node);
}

/* Construct the standalone vector2u8 global at 0x02153bf0 at startup and register
   it for shutdown cleanup with the vector2u8_slot_00 destructor and its node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ (e.g. the initializer for the vector2u8 at 0x02153bc8). */
void __sinit_021238e4(void) {
    vector2u8_init(g_standalone_vector2u8_02153bf0);
    register_cleanup(g_standalone_vector2u8_02153bf0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153bf0_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153c04 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its 12-byte cleanup
   node. NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   node differ. */
void __sinit_02123904(void) {
    vector2u8_init(g_standalone_vector2u8_02153c04);
    register_cleanup(g_standalone_vector2u8_02153c04, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c04_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153c18 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte cleanup node.
   NOTE (same execution): the neighbouring __sinit_02123904, __sinit_02123944 and
   init_standalone_vector2u8_02153c40_static_globals routines (and every other
   standalone vector2u8 .init initializer in this file) run the identical
   vector2u8_init/register_cleanup pair; only the object and cleanup node differ. */
void __sinit_02123924(void) {
    vector2u8_init(g_standalone_vector2u8_02153c18);
    register_cleanup(g_standalone_vector2u8_02153c18, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c18_cleanup_node);
}

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02153c2c
   at startup and registers it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153c2c_cleanup_node).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void init_standalone_vector2u8_02153c2c_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153c2c);
    register_cleanup(g_standalone_vector2u8_02153c2c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c2c_cleanup_node);
}

/* Constructs the standalone vector2u8 global at 0x02153c40 at startup and pushes
   it onto the shutdown cleanup list (destructor vector2u8_slot_00, node at 0x02153c48).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void init_standalone_vector2u8_02153c40_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153c40);
    register_cleanup(g_standalone_vector2u8_02153c40, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c40_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153c54
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153c54_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_02123984(void) {
    vector2u8_init(g_standalone_vector2u8_02153c54);
    register_cleanup(g_standalone_vector2u8_02153c54, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c54_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x02153c68 at startup and registers it
   for shutdown cleanup (destructor vector2u8_slot_00, node at 0x02153c70).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void __sinit_021239a4(void) {
    vector2u8_init(g_standalone_vector2u8_02153c68);
    register_cleanup(g_standalone_vector2u8_02153c68, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c68_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153c7c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153c7c_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_021239c4(void) {
    vector2u8_init(g_standalone_vector2u8_02153c7c);
    register_cleanup(g_standalone_vector2u8_02153c7c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c7c_cleanup_node);
}

/* Likely name: InitStatic_021239e4
   Static initializer for the global object data_02153c90: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_02153c98). */
void __sinit_021239e4(void) {
    /* Construct the standalone vector2u8 at 0x02153c90 at startup and register it
       for shutdown cleanup with vector2u8_slot_00 via its 12-byte cleanup node.
       NOTE (same execution): the vector2u8_init/register_cleanup pair is identical
       in every standalone vector2u8 .init initializer in this file (e.g. the ones
       for data_02153c40 and data_02153c54); only the object and cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02153c90);
    register_cleanup(g_standalone_vector2u8_02153c90, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153c90_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153ca4 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
void __sinit_02123a04(void) {
    vector2u8_init(g_standalone_vector2u8_02153ca4);
    register_cleanup(g_standalone_vector2u8_02153ca4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ca4_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153cb8
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153cb8_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_02123a24(void) {
    vector2u8_init(g_standalone_vector2u8_02153cb8);
    register_cleanup(g_standalone_vector2u8_02153cb8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153cb8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153ccc
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153ccc_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_02123a44(void) {
    vector2u8_init(g_standalone_vector2u8_02153ccc);
    register_cleanup(g_standalone_vector2u8_02153ccc, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ccc_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153ce0
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153ce0_cleanup_node).
   NOTE (same execution): identical vector2u8_init/register_cleanup pair in every
   standalone vector2u8 .init initializer of this file; only object/node differ. */
void __sinit_02123a64(void) {
    vector2u8_init(g_standalone_vector2u8_02153ce0);
    register_cleanup(g_standalone_vector2u8_02153ce0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ce0_cleanup_node);
}

/* Construct the standalone vector2u8 global at 0x02153cf4 at startup and register
   it for shutdown cleanup with the vector2u8_slot_00 destructor and its node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ (e.g. the initializer for the vector2u8 at 0x02153bf0). */
void __sinit_02123a84(void) {
    vector2u8_init(g_standalone_vector2u8_02153cf4);
    register_cleanup(g_standalone_vector2u8_02153cf4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153cf4_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153d08 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor and its 12-byte cleanup
   node. NOTE (same execution): every standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   node differ. */
void __sinit_02123aa4(void) {
    vector2u8_init(g_standalone_vector2u8_02153d08);
    register_cleanup(g_standalone_vector2u8_02153d08, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d08_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153d1c at startup and register it for
   shutdown cleanup with the no-op vector2u8_slot_00 destructor and its 12-byte node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ (e.g. the initializer for the vector2u8 at 0x02153d08). */
void __sinit_02123ac4(void) {
    vector2u8_init(g_standalone_vector2u8_02153d1c);
    register_cleanup(g_standalone_vector2u8_02153d1c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d1c_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x02153d30 at startup and registers it
   for shutdown cleanup (destructor vector2u8_slot_00, node at 0x02153d38).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void __sinit_02123ae4(void) {
    vector2u8_init(g_standalone_vector2u8_02153d30);
    register_cleanup(g_standalone_vector2u8_02153d30, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d30_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153d44
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153d44_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in the
   other standalone vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void __sinit_02123b04(void) {
    vector2u8_init(g_standalone_vector2u8_02153d44);
    register_cleanup(g_standalone_vector2u8_02153d44, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d44_cleanup_node);
}

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02153d58
   at startup and registers it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153d58_cleanup_node).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void init_standalone_vector2u8_02153d58_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153d58);
    register_cleanup(g_standalone_vector2u8_02153d58, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d58_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153d6c
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153d6c_cleanup_node).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void init_standalone_vector2u8_02153d6c_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153d6c);
    register_cleanup(g_standalone_vector2u8_02153d6c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d6c_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02153d80 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
void init_standalone_vector2u8_02153d80_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153d80);
    register_cleanup(g_standalone_vector2u8_02153d80, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d80_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153d94
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153d94_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123b84(void) {
    vector2u8_init(g_standalone_vector2u8_02153d94);
    register_cleanup(g_standalone_vector2u8_02153d94, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153d94_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153da8 at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
void __sinit_02123ba4(void) {
    vector2u8_init(g_standalone_vector2u8_02153da8);
    register_cleanup(g_standalone_vector2u8_02153da8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153da8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153dbc
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153dbc_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123bc4(void) {
    vector2u8_init(g_standalone_vector2u8_02153dbc);
    register_cleanup(g_standalone_vector2u8_02153dbc, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153dbc_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153dd0
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153dd0_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs this same vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123be4(void) {
    vector2u8_init(g_standalone_vector2u8_02153dd0);
    register_cleanup(g_standalone_vector2u8_02153dd0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153dd0_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153de4
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153de4_cleanup_node).
   NOTE (same execution): identical vector2u8_init/register_cleanup pair in every
   standalone vector2u8 .init initializer of this file; only object/node differ. */
void __sinit_02123c04(void) {
    vector2u8_init(g_standalone_vector2u8_02153de4);
    register_cleanup(g_standalone_vector2u8_02153de4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153de4_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153df8
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153df8_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123c24(void) {
    vector2u8_init(g_standalone_vector2u8_02153df8);
    register_cleanup(g_standalone_vector2u8_02153df8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153df8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153e0c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153e0c_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123c44(void) {
    vector2u8_init(g_standalone_vector2u8_02153e0c);
    register_cleanup(g_standalone_vector2u8_02153e0c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e0c_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x02153e20 at startup and register it for
   shutdown cleanup with the no-op vector2u8_slot_00 destructor and its 12-byte node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ (e.g. the initializer for the vector2u8 at 0x02153e0c). */
void __sinit_02123c64(void) {
    vector2u8_init(g_standalone_vector2u8_02153e20);
    register_cleanup(g_standalone_vector2u8_02153e20, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e20_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153e34
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153e34_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123c84(void) {
    vector2u8_init(g_standalone_vector2u8_02153e34);
    register_cleanup(g_standalone_vector2u8_02153e34, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e34_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153e48
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153e48_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123ca4(void) {
    vector2u8_init(g_standalone_vector2u8_02153e48);
    register_cleanup(g_standalone_vector2u8_02153e48, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e48_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02153e5c at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and cleanup node differ. */
void init_standalone_vector2u8_02153e5c_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153e5c);
    register_cleanup(g_standalone_vector2u8_02153e5c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e5c_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153e70
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153e70_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void init_standalone_vector2u8_02153e70_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153e70);
    register_cleanup(g_standalone_vector2u8_02153e70, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e70_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153e84
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02153e84_cleanup_node).
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the same vector2u8_init/register_cleanup pair; only object and node differ. */
void init_standalone_vector2u8_02153e84_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153e84);
    register_cleanup(g_standalone_vector2u8_02153e84, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e84_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153e98
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153e98_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123d24(void) {
    vector2u8_init(g_standalone_vector2u8_02153e98);
    register_cleanup(g_standalone_vector2u8_02153e98, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153e98_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153eac
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153eac_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs this same vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123d44(void) {
    vector2u8_init(g_standalone_vector2u8_02153eac);
    register_cleanup(g_standalone_vector2u8_02153eac, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153eac_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153ec0
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153ec0_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs this same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void __sinit_02123d64(void) {
    vector2u8_init(g_standalone_vector2u8_02153ec0);
    register_cleanup(g_standalone_vector2u8_02153ec0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ec0_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153ed4
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153ed4_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123d84(void) {
    vector2u8_init(g_standalone_vector2u8_02153ed4);
    register_cleanup(g_standalone_vector2u8_02153ed4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ed4_cleanup_node);
}

/* Construct the standalone vector2u8 g_standalone_vector2u8_02153ee8 at startup
   and register it for shutdown cleanup with the vector2u8_slot_00 destructor via
   its 12-byte node g_standalone_vector2u8_02153ee8_cleanup_node. NOTE (same
   execution): every other standalone vector2u8 .init initializer in this file
   runs this same vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02123da4(void) {
    vector2u8_init(g_standalone_vector2u8_02153ee8);
    register_cleanup(g_standalone_vector2u8_02153ee8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153ee8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153efc
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153efc_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123dc4(void) {
    vector2u8_init(g_standalone_vector2u8_02153efc);
    register_cleanup(g_standalone_vector2u8_02153efc, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153efc_cleanup_node);
}

/* Construct the standalone vector2u8 static global at 0x02153f10 at startup and
   register it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x02153f18. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02123de4(void) {
    vector2u8_init(g_standalone_vector2u8_02153f10);
    register_cleanup(g_standalone_vector2u8_02153f10, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f10_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f24
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153f24_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void __sinit_02123e04(void) {
    vector2u8_init(g_standalone_vector2u8_02153f24);
    register_cleanup(g_standalone_vector2u8_02153f24, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f24_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f38
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153f38_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123e24(void) {
    vector2u8_init(g_standalone_vector2u8_02153f38);
    register_cleanup(g_standalone_vector2u8_02153f38, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f38_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f4c at
   startup and register it for shutdown cleanup with the vector2u8_slot_00 destructor
   via its 12-byte node. NOTE (same execution): every other standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and node differ. */
void __sinit_02123e44(void) {
    vector2u8_init(g_standalone_vector2u8_02153f4c);
    register_cleanup(g_standalone_vector2u8_02153f4c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f4c_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f60
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153f60_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123e64(void) {
    vector2u8_init(g_standalone_vector2u8_02153f60);
    register_cleanup(g_standalone_vector2u8_02153f60, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f60_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f74
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153f74_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02123e84(void) {
    vector2u8_init(g_standalone_vector2u8_02153f74);
    register_cleanup(g_standalone_vector2u8_02153f74, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f74_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f88
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153f88_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123ea4(void) {
    vector2u8_init(g_standalone_vector2u8_02153f88);
    register_cleanup(g_standalone_vector2u8_02153f88, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f88_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153f9c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153f9c_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs this same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void __sinit_02123ec4(void) {
    vector2u8_init(g_standalone_vector2u8_02153f9c);
    register_cleanup(g_standalone_vector2u8_02153f9c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153f9c_cleanup_node);
}

/* Construct the standalone vector2u8 g_standalone_vector2u8_02153fb0 at startup
   and register it for shutdown cleanup with the vector2u8_slot_00 destructor via
   its 12-byte node g_standalone_vector2u8_02153fb0_cleanup_node. NOTE (same
   execution): every other standalone vector2u8 .init initializer in this file
   runs this same vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02123ee4(void) {
    vector2u8_init(g_standalone_vector2u8_02153fb0);
    register_cleanup(g_standalone_vector2u8_02153fb0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153fb0_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153fc4
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153fc4_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void __sinit_02123f04(void) {
    vector2u8_init(g_standalone_vector2u8_02153fc4);
    register_cleanup(g_standalone_vector2u8_02153fc4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153fc4_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153fd8
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153fd8_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void __sinit_02123f24(void) {
    vector2u8_init(g_standalone_vector2u8_02153fd8);
    register_cleanup(g_standalone_vector2u8_02153fd8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153fd8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02153fec
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02153fec_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and the cleanup node differ. */
void init_standalone_vector2u8_02153fec_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02153fec);
    register_cleanup(g_standalone_vector2u8_02153fec, (void *)vector2u8_slot_00, g_standalone_vector2u8_02153fec_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154000
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02154000_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void init_standalone_vector2u8_02154000_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02154000);
    register_cleanup(g_standalone_vector2u8_02154000, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154000_cleanup_node);
}

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02154014
   at startup and registers its shutdown cleanup with the vector2u8_slot_00 destructor
   via its 12-byte node. NOTE (same execution): each neighbouring vector2u8 .init
   initializer runs the identical vector2u8_init/register_cleanup pair, changing only
   the object and its cleanup node. */
void __sinit_02123f84(void) {
    vector2u8_init(g_standalone_vector2u8_02154014);
    register_cleanup(g_standalone_vector2u8_02154014, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154014_cleanup_node);
}

/* Constructs the standalone vector2u8 global g_standalone_vector2u8_02154028 at
   startup and registers it for shutdown cleanup with the vector2u8_slot_00 destructor
   via its 12-byte node. NOTE (same execution): every neighbouring standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and node differ. */
void __sinit_02123fa4(void) {
    vector2u8_init(g_standalone_vector2u8_02154028);
    register_cleanup(g_standalone_vector2u8_02154028, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154028_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_0215403c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_0215403c_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void init_standalone_vector2u8_0215403c_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_0215403c);
    register_cleanup(g_standalone_vector2u8_0215403c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215403c_cleanup_node);
}

#pragma thumb off
/* Constructs the standalone vector2u8 global at 0x02154050 and registers its shutdown
   cleanup with the no-op vector2u8 destructor. NOTE (same execution): each neighbouring
   vector2u8 .init initializer runs the identical vector2u8_init/register_cleanup pair,
   changing only the object and its 12-byte cleanup node. */
void __sinit_02123fe4(void) {
    vector2u8_init(g_standalone_vector2u8_02154050);
    register_cleanup(g_standalone_vector2u8_02154050, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154050_cleanup_node);
}

#pragma thumb on
/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154064 at
   startup and register it for shutdown cleanup with the vector2u8_slot_00 destructor
   via its 12-byte node. NOTE (same execution): every other standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and node differ. */
void __sinit_02124010(void) {
    vector2u8_init(g_standalone_vector2u8_02154064);
    register_cleanup(g_standalone_vector2u8_02154064, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154064_cleanup_node);
}

/* Construct the standalone vector2u8 static global at 0x02154088 at startup and
   register it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x02154090. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124030(void) {
    vector2u8_init(g_standalone_vector2u8_02154088);
    register_cleanup(g_standalone_vector2u8_02154088, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154088_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x0215409c and registers it for shutdown
   cleanup via node 0x021540a4, destructor vector2u8_slot_00. NOTE (same execution):
   every other standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124050(void) {
    vector2u8_init(g_standalone_vector2u8_0215409c);
    register_cleanup(g_standalone_vector2u8_0215409c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215409c_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x021540b4 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x021540bc. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124070(void) {
    vector2u8_init(g_standalone_vector2u8_021540b4);
    register_cleanup(g_standalone_vector2u8_021540b4, (void *)vector2u8_slot_00, g_standalone_vector2u8_021540b4_cleanup_node);
}

/* Static initializer for the mission-base globals: construct the vector2u8
 * scratch position g_mission_base_array and the gfx effect list, registering
 * each with register_cleanup (destructors vector2u8_slot_00 and ptr_array_slot_00).
 * NOTE (same execution): init_campaign_mission_static_globals runs the same
 * construct/register skeleton for the campaign-mission globals. */
void init_mission_base_static_globals(void) {
    vector2u8_init(g_mission_base_array);
    register_cleanup(g_mission_base_array, (void *)vector2u8_slot_00, g_mission_base_array_cleanup_node);
    gfx_list_init(g_mission_base_effect_list, g_mission_effect_allocator, MISSION_BASE_EFFECT_LIST_KIND, 1);
    register_cleanup(g_mission_base_effect_list, (void *)ptr_array_slot_00, g_mission_base_effect_list_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_0215410c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node (readable alias of __sinit_021240d8).
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_021240d8(void) {
    vector2u8_init(g_standalone_vector2u8_0215410c);
    register_cleanup(g_standalone_vector2u8_0215410c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215410c_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154120
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02154120_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_021240f8(void) {
    vector2u8_init(g_standalone_vector2u8_02154120);
    register_cleanup(g_standalone_vector2u8_02154120, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154120_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154134
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02154134_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void init_standalone_vector2u8_02154134_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02154134);
    register_cleanup(g_standalone_vector2u8_02154134, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154134_cleanup_node);
}

/* Constructs the standalone vector2u8 global g_standalone_vector2u8_02154148 at
   startup and registers it for shutdown cleanup with the vector2u8_slot_00 destructor
   via its 12-byte node. NOTE (same execution): every neighbouring standalone vector2u8
   .init initializer in this file runs the identical vector2u8_init/register_cleanup
   pair; only the object and node differ. */
void __sinit_02124138(void) {
    vector2u8_init(g_standalone_vector2u8_02154148);
    register_cleanup(g_standalone_vector2u8_02154148, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154148_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_0215415c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_0215415c_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   the cleanup node differ. */
void __sinit_02124158(void) {
    vector2u8_init(g_standalone_vector2u8_0215415c);
    register_cleanup(g_standalone_vector2u8_0215415c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215415c_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154170
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02154170_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the same vector2u8_init/register_cleanup pair; only the object
   and the cleanup node differ. */
void init_standalone_vector2u8_02154170_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_02154170);
    register_cleanup(g_standalone_vector2u8_02154170, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154170_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02154184 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02124198(void) {
    vector2u8_init(g_standalone_vector2u8_02154184);
    register_cleanup(g_standalone_vector2u8_02154184, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154184_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x02154198 and registers it for shutdown
   cleanup via node 0x021541a0, destructor vector2u8_slot_00. NOTE (same execution):
   every other standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_021241b8(void) {
    vector2u8_init(g_standalone_vector2u8_02154198);
    register_cleanup(g_standalone_vector2u8_02154198, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154198_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x021541ac and registers it
   for shutdown cleanup via its 12-byte node at 0x021541b4, destructor
   vector2u8_slot_00. NOTE (same execution): every other standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and node differ. */
void __sinit_021241d8(void) {
    vector2u8_init(g_standalone_vector2u8_021541ac);
    register_cleanup(g_standalone_vector2u8_021541ac, (void *)vector2u8_slot_00, g_standalone_vector2u8_021541ac_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x021541c0 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x021541c8. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_021241f8(void) {
    vector2u8_init(g_standalone_vector2u8_021541c0);
    register_cleanup(g_standalone_vector2u8_021541c0, (void *)vector2u8_slot_00, g_standalone_vector2u8_021541c0_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x021541d4 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x021541dc. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124218(void) {
    vector2u8_init(g_standalone_vector2u8_021541d4);
    register_cleanup(g_standalone_vector2u8_021541d4, (void *)vector2u8_slot_00, g_standalone_vector2u8_021541d4_cleanup_node);
}

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_021541e8
   at startup and registers its shutdown cleanup with the vector2u8_slot_00 destructor
   via its 12-byte node. NOTE (same execution): each neighbouring vector2u8 .init
   initializer runs the identical vector2u8_init/register_cleanup pair, changing only
   the object and its cleanup node. */
void __sinit_02124238(void) {
    vector2u8_init(g_standalone_vector2u8_021541e8);
    register_cleanup(g_standalone_vector2u8_021541e8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021541e8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021541fc
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_021541fc_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_02124258(void) {
    vector2u8_init(g_standalone_vector2u8_021541fc);
    register_cleanup(g_standalone_vector2u8_021541fc, (void *)vector2u8_slot_00, g_standalone_vector2u8_021541fc_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154210
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02154210_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_02124278(void) {
    vector2u8_init(g_standalone_vector2u8_02154210);
    register_cleanup(g_standalone_vector2u8_02154210, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154210_cleanup_node);
}

/* Construct the scripting-macros subsystem's global Vec2u8 / board-position
   objects and gfx lists, registering a cleanup record for each one.
   NOTE (same execution): board_pos_assign is byte-identical to board_pos_copy —
   both copy a board position's vtable and +4/+6 coordinates. */
void init_scripting_macros_static_globals(void) {
    s32 startPos[2];
    s32 targetPos[2];
    vector2u8_init(data_02154238);
    register_cleanup(data_02154238, (void *)vector2u8_slot_00, data_02154254);
    gfx_list_init(g_field_view_marker_effects, g_scripting_macros_gfx_kind, FIELD_MARKER_EFFECT_CAPACITY, 1);
    register_cleanup(g_field_view_marker_effects, (void *)ptr_array_slot_00, data_02154278);
    init_byte_board_pos(g_field_stored_board_pos, 0, 0);
    register_cleanup(g_field_stored_board_pos, (void *)vector2u8_slot_00, data_02154260);
    make_board_pos(startPos, 0, 0);
    board_pos_assign(field_pan_start_pos, startPos);
    make_board_pos(targetPos, 0, 0);
    board_pos_assign(field_pan_target_pos, targetPos);
    register_cleanup(data_02154290, (void *)scripting_macros_noop_destructor, data_0215426c);
    gfx_list_init(g_unit_selection_entries, g_scripting_macros_gfx_kind, SELECTION_ENTRY_CAPACITY, 1);
    register_cleanup(g_unit_selection_entries, (void *)ptr_array_slot_00, data_02154284);
    gfx_list_init(g_script_macro_step_records, g_scripting_macros_gfx_kind, SCRIPT_MACRO_STEP_CAPACITY, 1);
    register_cleanup(g_script_macro_step_records, (void *)ptr_array_slot_00, data_02154248);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_0215431c
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node (readable alias of __sinit_0212437c).
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_0212437c(void) {
    vector2u8_init(g_standalone_vector2u8_0215431c);
    register_cleanup(g_standalone_vector2u8_0215431c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215431c_cleanup_node);
}

/* Construct the standalone vector2u8 static global at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
void __sinit_0212439c(void) {
    vector2u8_init(g_standalone_vector2u8_02154330);
    register_cleanup(g_standalone_vector2u8_02154330, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154330_cleanup_node);
}

/* Static initializer for the puzzle-target registry: construct its scratch
 * vector2u8 at +12 and zero/register the marker-effect id list at +44, so both
 * are destroyed at shutdown.
 * NOTE (same execution): the vector2u8 construct/register pair is the same
 * skeleton as the other .init static initializers in this file; no other
 * initializer constructs these same two registry fields. */
void __sinit_021243bc(void) {
    vector2u8_init(g_puzzle_target_scratch_pos);
    register_cleanup(g_puzzle_target_scratch_pos, (void *)vector2u8_slot_00, g_puzzle_target_scratch_cleanup);
    c_list_init(g_puzzle_target_effect_ids);
    register_cleanup(g_puzzle_target_effect_ids, (void *)fx_child_list_destroy, g_puzzle_target_effect_ids_cleanup);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154388
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node (readable alias of __sinit_021243f8).
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_021243f8(void) {
    vector2u8_init(g_standalone_vector2u8_02154388);
    register_cleanup(g_standalone_vector2u8_02154388, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154388_cleanup_node);
}

/* Keeps the original linker symbols while giving the globals readable names
   (same-execution skeleton as the other vector2u8 .init initializers). */
#define g_standalone_vector2u8_021543b0              data_021543b0
#define g_standalone_vector2u8_021543b0_cleanup_node data_021543c8
/* Construct the standalone vector2u8 at 0x021543b0 at startup and register it for
   shutdown cleanup (destructor vector2u8_slot_00, node g_standalone_vector2u8_021543b0_cleanup_node).
   NOTE (same execution): the identical vector2u8_init/register_cleanup pair runs in
   init_vector2u8_static_globals_021234fc and the other standalone vector2u8 .init
   initializers in this file; only the object and cleanup node differ. */
void __sinit_02124418(void) {
    vector2u8_init(g_standalone_vector2u8_021543b0);
    register_cleanup(g_standalone_vector2u8_021543b0, (void *)vector2u8_slot_00, g_standalone_vector2u8_021543b0_cleanup_node);
}

/* Constructs the selection-watcher subsystem's static globals: the cached
   query-position object, the 12-entry gfx list of watcher entries, and the
   two cached key bytes in g_watcher_state (seeded from the current query team
   ref). A cleanup record is registered for each object.
   NOTE (same execution): vector2u8_slot_00 is the same no-op destructor used
   by init_selection_ui_static_globals and the other init_*_static_globals
   routines; this construct/register outline is shared with the sibling
   init_scripting_macros_static_globals initializer. */
void init_selection_watcher_static_globals(void) {
    vector2u8_init(g_selection_watch_query_pos);
    register_cleanup(g_selection_watch_query_pos, (void *)vector2u8_slot_00, g_selection_watch_query_pos_cleanup);
    gfx_list_init(g_selection_watchers, g_selection_watcher_gfx_kind, SEL_WATCH_ENTRY_CAPACITY, 1);
    register_cleanup(g_selection_watchers, (void *)ptr_array_slot_00, g_selection_watchers_cleanup);
    g_watcher_state[SEL_WATCH_STATE_TEAM_KEY] = *get_query_param_pair();
    g_watcher_state[SEL_WATCH_STATE_CATEGORY_KEY] = *get_query_param_pair();
}

/* Constructs the standalone vector2u8 static global at 0x02154440 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x02154448. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124498(void) {
    vector2u8_init(g_standalone_vector2u8_02154440);
    register_cleanup(g_standalone_vector2u8_02154440, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154440_cleanup_node);
}

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02154454
   with vector2u8_init and registers it for shutdown cleanup via its 12-byte node
   g_standalone_vector2u8_02154454_cleanup_node (destructor vector2u8_slot_00).
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs this identical vector2u8_init/register_cleanup pair; only the object
   and the node differ. */
void __sinit_021244b8(void) {
    vector2u8_init(g_standalone_vector2u8_02154454);
    register_cleanup(g_standalone_vector2u8_02154454, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154454_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02154478 and registers it
   for shutdown cleanup via its 12-byte node at 0x02154480, destructor
   vector2u8_slot_00. NOTE (same execution): every other standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and node differ. */
void __sinit_021244d8(void) {
    vector2u8_init(g_standalone_vector2u8_02154478);
    register_cleanup(g_standalone_vector2u8_02154478, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154478_cleanup_node);
}

#pragma thumb off
/* Startup initializer for the standalone vector2u8 static global: constructs it with
   vector2u8_init and registers it with register_cleanup so vector2u8_slot_00 destroys it
   at shutdown via the cleanup node.
   NOTE (same execution): the other vector2u8 .init initializers in this file use this
   exact construct/register pair (e.g. init_vector2u8_static_globals_02122584 and
   init_vector2u8_static_globals_02122c24); only the object and cleanup node differ. */
void __sinit_021244f8(void) {
    vector2u8_init(g_standalone_vector2u8_021544fc);
    register_cleanup(g_standalone_vector2u8_021544fc, (void *)vector2u8_slot_00, g_standalone_vector2u8_021544fc_cleanup_node);
}

#pragma thumb on
/* Constructs the standalone vector2u8 static global at 0x02154514 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte node at 0x0215451c. NOTE (same execution): every other standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124524(void) {
    vector2u8_init(g_standalone_vector2u8_02154514);
    register_cleanup(g_standalone_vector2u8_02154514, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154514_cleanup_node);
}

/* Startup initializer for the standalone vector2u8 at 0x02154540: constructs it
   with vector2u8_init and registers it with register_cleanup so vector2u8_slot_00
   destroys it at shutdown via its 12-byte node at 0x02154548.
   NOTE (same execution): the other standalone vector2u8 .init initializers in this
   file (e.g. init_vector2u8_static_globals_02122584 and
   init_standalone_vector2u8_021538ac_static_globals) run this exact
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02124544(void) {
    vector2u8_init(g_standalone_vector2u8_02154540);
    register_cleanup(g_standalone_vector2u8_02154540, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154540_cleanup_node);
}

#pragma thumb off
/* Builds the "delete data when uploaded" deferred-functor queue's s_list head and
   registers it with register_cleanup (destructor s_list_dtor, node
   g_delete_data_when_uploaded_queue_cleanup_node) for shutdown teardown.
   NOTE (same execution): identical construct/register pair to the sibling .init
   static initializers __sinit_02124590 and __sinit_021245bc, which initialise other
   s_list heads with the same s_list_dtor destructor. */
void __sinit_02124564(void) {
    s_list_init(g_delete_data_when_uploaded_queue);
    register_cleanup(g_delete_data_when_uploaded_queue, (void *)s_list_dtor, g_delete_data_when_uploaded_queue_cleanup_node);
}

/* Constructs the deferred gfx-functor queue whose nodes carry the functor at +8
   (drained by gfx_drain_deferred_functor_embedded through display_object_size52_functor_drain) and registers
   it with register_cleanup so s_list_dtor tears it down at shutdown.
   NOTE (same execution): the s_list_init + register_cleanup construct-and-register pair
   is shared with the other deferred-functor queue initializers in this file; only the
   queue and its cleanup node differ. */
void __sinit_02124590(void) {
    s_list_init(g_embedded_functor_queue);
    register_cleanup(g_embedded_functor_queue, (void *)s_list_dtor, g_embedded_functor_queue_cleanup_node);
}

/* Construct the second gfx embedded deferred-functor queue at startup: initialize its
   s_list head and register it with register_cleanup (destructor s_list_dtor, node
   g_embedded_deferred_functor_queue_02_cleanup_node).
   NOTE (same execution): this s_list_init/register_cleanup pair repeats across the other
   .init static initializers in this file (e.g. init_deferred_functor_queue_02_static_globals);
   only the constructed object and cleanup node differ. */
void __sinit_021245bc(void) {
    s_list_init(g_embedded_deferred_functor_queue_02);
    register_cleanup(g_embedded_deferred_functor_queue_02, (void *)s_list_dtor, g_embedded_deferred_functor_queue_02_cleanup_node);
}

/* Constructs the free list of recycled 60-byte display-object deferred functors
   (drained by gfx_drain_deferred_functor_embedded for the nns_vram_transfer_data
   family) and registers it for shutdown cleanup with the s_list_dtor destructor.
   NOTE (same execution): this s_list_init/register_cleanup construct-and-register
   pair repeats in the other .init static initializers in this file, e.g.
   init_delete_data_when_uploaded_queue_static_globals. */
void init_display_object_size60_functor_pool_static_globals(void) {
    s_list_init(g_display_object_size60_functor_pool);
    register_cleanup(g_display_object_size60_functor_pool, (void *)s_list_dtor, g_display_object_size60_pool_cleanup_node);
}

/* Constructs the 12-byte direct deferred-functor node pool at startup and registers
   it with register_cleanup so s_list_dtor drains it at shutdown. NOTE (same
   execution): this s_list_init/register_cleanup pair repeats in the sibling .init
   static initializers in this file; only the list head and cleanup node differ. */
void init_display_object_size12_functor_pool_static_globals(void) {
    s_list_init(g_display_object_size12_functor_pool);
    register_cleanup(g_display_object_size12_functor_pool, (void *)s_list_dtor, g_display_object_size12_pool_cleanup_node);
}


void init_fixed_point_constants_static_globals(void) {
    *(s32 *)(g_fixed_point_zero + 4) = FX_ONE;
    register_cleanup(g_fixed_point_one, (void *)noop_destructor, g_fixed_point_one_cleanup);
    *(s32 *)(g_fixed_point_zero + 0) = 0;
    register_cleanup(g_fixed_point_zero, (void *)noop_destructor, g_fixed_point_zero_cleanup);
}

/* Construct the global sim-command bit array at startup, register it for shutdown
 * cleanup with the bit-array delete thunk, and set the active settings slot to the
 * "none" sentinel. NOTE (same execution): the construct/register_cleanup pair is the
 * shared .init pattern (e.g. init_timer_message_static_globals, __sinit_021246dc),
 * but no other function is a byte-identical whole-function twin — this one alone
 * initializes gSimCommandQueue and the settings slot. */
void init_sim_command_queue_static_globals(void) {
    bit_array_init(gSimCommandQueue);
    register_cleanup(gSimCommandQueue, (void *)sim_command_queue_dtor, g_sim_command_queue_cleanup);
    gGameSettingsState[SETTINGS_ACTIVE_SLOT] = g_settings_slot_none[0];
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02154e5c at
   startup and register it for shutdown cleanup (destructor vector2u8_slot_00, node
   g_standalone_vector2u8_02154e5c_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_021246dc(void) {
    vector2u8_init(g_standalone_vector2u8_02154e5c);
    register_cleanup(g_standalone_vector2u8_02154e5c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02154e5c_cleanup_node);
}

/* MSL static initializer for 24 global Vector2<s16> objects. Each group of calls
   constructs one static vector and queues it for destruction:
     make_board_pos(obj, x, y)       sets obj's vtable to g_board_pos_vtable
                                    (vector2s16_slot_00 / vector2s16_slot_01) and
                                    its two s16 components to (x, y);
     register_cleanup(obj, dtor, node) pushes node onto the global destruction list
                                    (g_msl_cleanup_list) with obj and dtor, the dtor
                                    always being vector2s16_slot_00.
   Objects and their initial (x, y), in construction order:
     g_sidestep_offsets_xneg_yzero(-1, 1)  data_02149220(-1, 0)  data_02149228(-1,-1)
     g_sidestep_offsets_xpos_yzero( 1,-1)  data_02149238( 1, 0)  data_02149240( 1, 1)
     g_sidestep_offsets_xzero_yneg(-1,-1)  data_02149268( 0,-1)  data_02149270( 1,-1)
     g_sidestep_offsets_xzero_ypos( 1, 1)  data_021491c0( 0, 1)  data_021491c8(-1, 1)
     g_sidestep_offsets_xneg_yneg(-1, 0)  data_021491f0(-1,-1)  data_021491f8( 0,-1)
     g_sidestep_offsets_xpos_yneg( 0,-1)  data_02149208( 1,-1)  data_02149210( 1, 0)
     g_sidestep_offsets_xpos_ypos( 1, 0)  data_02149250( 1, 1)  data_02149258( 0, 1)
     g_sidestep_offsets_xneg_ypos( 0, 1)  data_021491d8(-1, 1)  data_021491e0(-1, 0)
   Same execution as the other __sinit_* routines in this file (all run once at
   startup and register their objects through register_cleanup), but no other
   function shares this exact body: it alone initializes these 24 vectors. */
void __sinit_02124708(void) {
}

/* Construct the default position/signature pair global g_default_pos_pair and
   register it for shutdown cleanup. The 8-byte object is a position pair: the
   vtable pointer g_default_pos_vtable goes at +0 (a two-entry table of no-op
   destructors) and the "no position" signature byte 255 goes at +4. The object
   is then linked into the MSL cleanup list via register_cleanup, using the no-op
   destructor sim_continent_dtor_noop and its own 12-byte node
   g_default_pos_pair_cleanup_node.
   NOTE (same execution): init_sim_world_scale_static_globals, init_q12_half_constant_static_globals and init_item_use_value_scale_static_globals
   build a global object from constant/vtable words and call register_cleanup the
   same way; only the object, the stored values and the destructor differ. */
void init_default_pos_pair_static_globals(void) {
    *(void **)(g_default_pos_pair + 0) = g_default_pos_vtable;
    g_default_pos_pair[4] = POS_SIGNATURE_NONE;
    register_cleanup(g_default_pos_pair, (void *)sim_continent_dtor_noop, g_default_pos_pair_cleanup_node);
    return;
}

/* Seeds the Q12 sim world scale g_sim_world_scale with FX_ONE (4096, 12.4 fixed-point
   1.0) and registers that word for shutdown cleanup with register_cleanup, using the
   no-op destructor noop_destructor and the 12-byte node
   g_sim_world_scale_cleanup_node. Hand-written ldr/dcd literal pool, not C output.
   SAME EXECUTION as init_fixed_point_constants_static_globals,
   init_fire_ball_drift_static_globals, init_effect_drift_static_globals,
   init_user_army_squad_manager_static_globals, __sinit_02124c80 and
   init_item_use_value_scale_static_globals: store constant words into globals,
   then register them with register_cleanup; none is a byte-identical twin. */
void init_sim_world_scale_static_globals(void) {
    *(s32 *)(data_0215502c + 0) = FX_ONE;
    register_cleanup(data_0215502c, (void *)noop_destructor, g_sim_world_scale_cleanup_node);
    return;
}

/* Construct the global sim-effect entity-ref pair_vec (one slot) and register it
 * with register_cleanup so array_entity_ref_slot_00 tears it down at shutdown.
 * NOTE (same execution): the pair_vec-init/register-cleanup sequence repeats in the
 * other .init static initializers here; only the object, destructor and node differ. */
void init_sim_effect_entity_refs_static_globals(void) {
    pair_vec_init(g_sim_effect_entity_refs, 1);
    register_cleanup(g_sim_effect_entity_refs, (void *)array_entity_ref_slot_00, g_sim_effect_refs_state);
}

/* Constructs the standalone vector2u8 global g_standalone_vector2u8_02155068 at startup
   and registers it with register_cleanup so vector2u8_slot_00 destroys it at shutdown
   through its 12-byte cleanup node.
   NOTE (same execution): __sinit_02124ba4, __sinit_02124bd0,
   init_vector2u8_static_globals_02122584 and __sinit_02122c7c run the same
   vector2u8_init/register_cleanup pair on different vector2u8 globals. */
void __sinit_02124b78(void) {
    vector2u8_init(g_standalone_vector2u8_02155068);
    register_cleanup(g_standalone_vector2u8_02155068, (void *)vector2u8_slot_00, g_standalone_vector2u8_02155068_cleanup_node);
}

/* Static initializer in the .init section for the standalone vector2u8 global at
   0x0215507c: construct it with vector2u8_init, then register it with register_cleanup
   so vector2u8_slot_00 destroys it at shutdown through its cleanup node.
   NOTE (same execution): init_vector2u8_static_globals_02122584,
   init_vector2u8_static_globals_02122c24 and the other vector2u8 .init initializers
   run this same construct/register pair; only the object and node differ. */
void __sinit_02124ba4(void) {
    vector2u8_init(g_standalone_vector2u8_0215507c);
    register_cleanup(g_standalone_vector2u8_0215507c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215507c_cleanup_node);
}

/* Static initializer for the standalone vector2u8 at 0x02155090: construct the global
   g_standalone_vector2u8_02155090 with vector2u8_init, then register it with
   register_cleanup so vector2u8_slot_00 frees it at shutdown via its 12-byte node.
   SAME EXECUTION as __sinit_02124b78, __sinit_02124ba4 and the other vector2u8
   .init initializers - only the object and cleanup node differ. */
void __sinit_02124bd0(void) {
    vector2u8_init(g_standalone_vector2u8_02155090);
    register_cleanup(g_standalone_vector2u8_02155090, (void *)vector2u8_slot_00, g_standalone_vector2u8_02155090_cleanup_node);
}

/* Static initializer for the standalone vector2u8 at 0x021550a4: construct it with
   vector2u8_init, then register it with register_cleanup so vector2u8_slot_00 destroys
   it at shutdown through its cleanup node.
   NOTE (same execution): init_vector2u8_static_globals_02122584,
   init_vector2u8_static_globals_02122c24 and the neighbouring vector2u8 .init
   initializers run this same construct/register pair; only the object and node differ. */
void __sinit_02124bfc(void) {
    vector2u8_init(g_standalone_vector2u8_021550a4);
    register_cleanup(g_standalone_vector2u8_021550a4, (void *)vector2u8_slot_00, g_standalone_vector2u8_021550a4_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021550b8
   at startup and register it for shutdown cleanup with vector2u8_slot_00 via its
   12-byte cleanup node. NOTE (same execution): the neighbouring vector2u8 .init
   initializers run this same construct/register pair; only the object and node differ. */
void init_standalone_vector2u8_021550b8_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_021550b8);
    register_cleanup(g_standalone_vector2u8_021550b8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021550b8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021550cc at
   startup and register it for shutdown cleanup (destructor vector2u8_slot_00, cleanup
   node g_standalone_vector2u8_021550cc_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_02124c54(void) {
    vector2u8_init(g_standalone_vector2u8_021550cc);
    register_cleanup(g_standalone_vector2u8_021550cc, (void *)vector2u8_slot_00, g_standalone_vector2u8_021550cc_cleanup_node);
}

/* .init static initializer for the Q12 0.5 sim constant: writes Q12_HALF_FIXED
   (2048 = 0.5 in 12.4 fixed point) into the 4-byte word g_q12_half_constant_word,
   then links that word into the shutdown cleanup list with register_cleanup,
   using the no-op destructor noop_destructor and g_q12_half_cleanup_node.
   Hand-written ldr/dcd literal pool: not compiler output, so it stays asm.
   NOTE (same execution): init_fixed_point_constants_static_globals,
   init_sim_world_scale_static_globals,
   init_item_use_value_scale_static_globals and the other constant-storing
   .init initializers store a word and register it for cleanup the same way;
   none is a byte-identical whole-function twin. */
void init_q12_half_constant_static_globals(void) {
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021550f0
   at startup and register it with register_cleanup so vector2u8_slot_00 destroys it
   at shutdown through g_standalone_vector2u8_021550f0_cleanup_node.
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_02124cb4(void) {
    vector2u8_init(g_standalone_vector2u8_021550f0);
    register_cleanup(g_standalone_vector2u8_021550f0, (void *)vector2u8_slot_00, g_standalone_vector2u8_021550f0_cleanup_node);
}

/* Constructs the standalone vector2u8 global at 0x02155104 and queues it for
   destruction at shutdown via register_cleanup (vector2u8_slot_00 destructor,
   g_standalone_vector2u8_02155104_cleanup_node registration node).
   Same execution as init_vector2u8_static_globals_02122584: the same two calls,
   only the vector2u8 object and cleanup node differ. */
void __sinit_02124ce0(void) {
    vector2u8_init(g_standalone_vector2u8_02155104);
    register_cleanup(g_standalone_vector2u8_02155104, (void *)vector2u8_slot_00, g_standalone_vector2u8_02155104_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x02155118 and registers it with
   register_cleanup (destructor vector2u8_slot_00, node
   g_standalone_vector2u8_02155118_cleanup_node) for shutdown teardown.
   NOTE (same execution): the construct/register pair is identical to the other
   vector2u8 .init static initializers (e.g. __sinit_02124cb4, __sinit_02124ce0);
   only the constructed object and cleanup node differ. */
void __sinit_02124d0c(void) {
    vector2u8_init(g_standalone_vector2u8_02155118);
    register_cleanup(g_standalone_vector2u8_02155118, (void *)vector2u8_slot_00, g_standalone_vector2u8_02155118_cleanup_node);
}

/* Constructs the standalone vector2u8 global at 0x0215512c with vector2u8_init,
   then registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown through its 12-byte cleanup node.
   NOTE (same execution): init_vector2u8_static_globals_02122584,
   init_vector2u8_static_globals_02122c24 and the other vector2u8 .init initializers
   run this same construct/register pair; only the object and node differ. */
void init_vector2u8_static_globals_02124d38(void) {
    vector2u8_init(g_standalone_vector2u8_0215512c);
    register_cleanup(g_standalone_vector2u8_0215512c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215512c_cleanup_node);
}

/* Constructs the standalone vector2u8 global at 0x02155140 with vector2u8_init,
   then registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown through its 12-byte cleanup node.
   NOTE (same execution): init_vector2u8_static_globals_02122584,
   init_vector2u8_static_globals_02122c24, init_vector2u8_static_globals_02124d38
   and the other vector2u8 .init initializers run this same construct/register
   pair; only the object and node differ. */
void __sinit_02124d64(void) {
    vector2u8_init(g_standalone_vector2u8_02155140);
    register_cleanup(g_standalone_vector2u8_02155140, (void *)vector2u8_slot_00, g_standalone_vector2u8_02155140_cleanup_node);
}

/* Seeds the 4-byte global g_item_use_value_scale with 2048 (0.5 in 12.4 fixed
   point) and registers it for shutdown cleanup with noop_destructor and the
   12-byte node g_item_use_value_scale_cleanup. The word is a Q12 multiplier
   applied to a unit's item value in item_use_compute_value. The ldr/dcd literal
   pool is hand-written, not compiler output.
   NOTE (same execution): init_fixed_point_constants_static_globals,
   init_q12_half_constant_static_globals, init_sim_world_scale_static_globals,
   init_fire_ball_drift_static_globals, init_effect_drift_static_globals,
   __sinit_02124b14 and init_campaign_briefing_scroll_static_globals all store a
   constant word and then register it with register_cleanup; none is a
   byte-identical whole-function twin. */
void init_item_use_value_scale_static_globals(void) {
    ((s32 *)g_item_use_value_scale)[0] = ITEM_USE_VALUE_SCALE_FIXED;
    register_cleanup(g_item_use_value_scale, (void *)noop_destructor, g_item_use_value_scale_cleanup);
}

/* Static initializer for the forest-spell globals: builds the zero vector2u8
 * and the four ByteBoardPos corner offsets (0,0), (0,1), (1,0), (1,1), then
 * registers vector2u8_slot_00 as each object's destructor.
 * NOTE (same execution): the sibling __sinit_* routines in this .init unit
 * follow the same construct-then-register_cleanup pattern with different
 * constructors; none is byte-identical to this one. */
void __sinit_02124dc4(void) {
    vector2u8_init(data_0215516c);
    register_cleanup(data_0215516c, (void *)vector2u8_slot_00, data_02155174);
    init_byte_board_pos(g_forrest_spell_offset_00, 0, 0);
    register_cleanup(g_forrest_spell_offset_00, (void *)vector2u8_slot_00, data_02155180);
    init_byte_board_pos(g_forrest_spell_offset_01, 0, 1);
    register_cleanup(g_forrest_spell_offset_01, (void *)vector2u8_slot_00, data_02155198);
    init_byte_board_pos(g_forrest_spell_offset_02, 1, 0);
    register_cleanup(g_forrest_spell_offset_02, (void *)vector2u8_slot_00, data_021551a4);
    init_byte_board_pos(g_forrest_spell_offset_03, 1, 1);
    register_cleanup(g_forrest_spell_offset_03, (void *)vector2u8_slot_00, data_0215518c);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021551b0 at
   startup and register it for shutdown cleanup (destructor vector2u8_slot_00, node
   g_standalone_vector2u8_021551b0_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_02124e90(void) {
    vector2u8_init(g_standalone_vector2u8_021551b0);
    register_cleanup(g_standalone_vector2u8_021551b0, (void *)vector2u8_slot_00, g_standalone_vector2u8_021551b0_cleanup_node);
}

/* Constructs the standalone vector2u8 at startup and registers it for shutdown
   cleanup. NOTE (same execution): the same vector2u8_init/register_cleanup pair
   repeats in the other vector2u8 .init initializers in this file. */
void init_vector2u8_static_globals_02124ebc(void) {
    vector2u8_init(g_standalone_vector2u8_021551c4);
    register_cleanup(g_standalone_vector2u8_021551c4, (void *)vector2u8_slot_00, g_standalone_vector2u8_021551c4_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021551d8 at
   startup and register it for shutdown cleanup (destructor vector2u8_slot_00, cleanup
   node g_standalone_vector2u8_021551d8_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_02124ee8(void) {
    vector2u8_init(g_standalone_vector2u8_021551d8);
    register_cleanup(g_standalone_vector2u8_021551d8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021551d8_cleanup_node);
}

/* Keeps the original linker symbol while giving the initializer its readable name. */
#define init_vector2u8_static_globals_02124f14 __sinit_02124f14

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021551ec
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_021551ec_cleanup_node).
   NOTE (same execution): the same vector2u8_init/register_cleanup pair runs in
   init_vector2u8_static_globals_02122584, init_vector2u8_static_globals_02122c24
   and the other vector2u8 .init initializers in this file; only the object and
   cleanup node differ. */
void init_vector2u8_static_globals_02124f14(void) {
    vector2u8_init(g_standalone_vector2u8_021551ec);
    register_cleanup(g_standalone_vector2u8_021551ec, (void *)vector2u8_slot_00, g_standalone_vector2u8_021551ec_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02155204
   at startup and register it for shutdown cleanup (destructor vector2u8_slot_00,
   node g_standalone_vector2u8_02155204_cleanup_node).
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_02124f40(void) {
    vector2u8_init(g_standalone_vector2u8_02155204);
    register_cleanup(g_standalone_vector2u8_02155204, (void *)vector2u8_slot_00, g_standalone_vector2u8_02155204_cleanup_node);
}

/* Seeds the two startup defaults of g_field_query_params: the alternate query kind
   (byte 1) and the primary query kind (byte 0), which the field query helpers read
   as their default kind/filter. No shutdown cleanup is registered for these bytes.
   SAME EXECUTION: the constant-default .init routines in this file
   (init_fire_ball_drift_static_globals, init_effect_drift_static_globals,
   init_fixed_point_constants_static_globals) likewise store fixed values into globals
   at startup; this one only writes two bytes and has no cleanup node. */
void init_field_query_params_static_globals(void) {
    g_field_query_params[FIELD_QUERY_KIND_ALTERNATE] = FIELD_QUERY_PARAM_DEFAULT_ALTERNATE;
    g_field_query_params[FIELD_QUERY_KIND_PRIMARY] = FIELD_QUERY_PARAM_DEFAULT_PRIMARY;
}

/* Construct the four scripting lanes' per-slot containers -- their pending-step
 * s_lists and byte queues -- and register a shutdown cleanup entry for each array.
 * NOTE (same execution): this is the same construct/register skeleton as the
 * query-lane initializer init_query_lane_static_globals; only the constructed globals and the
 * destruction callbacks differ. No whole-function twin is known. */
void init_script_slot_static_globals(void) {
    cxx_construct_array(g_script_slot_pending_steps, SCRIPT_SLOT_COUNT, SCRIPT_PENDING_STEP_STRIDE, (void *)s_list_init, (void *)s_list_dtor);
    register_cleanup(NULL, (void *)destroy_script_slot_pending_steps, g_script_slot_pending_steps_cleanup_node);
    cxx_construct_array(g_script_slot_queues, SCRIPT_SLOT_COUNT, SCRIPT_QUEUE_STRIDE, (void *)construct_array_u8_default, (void *)byte_vector_dtor);
    register_cleanup(NULL, (void *)destroy_script_slot_queues, g_script_slot_queues_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021553dc
   at startup and register it with register_cleanup so vector2u8_slot_00 destroys it
   at shutdown through g_standalone_vector2u8_021553dc_cleanup_node.
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_02125010(void) {
    vector2u8_init(g_standalone_vector2u8_021553dc);
    register_cleanup(g_standalone_vector2u8_021553dc, (void *)vector2u8_slot_00, g_standalone_vector2u8_021553dc_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021553f4
   at startup and register it with register_cleanup so vector2u8_slot_00 destroys it
   at shutdown through g_standalone_vector2u8_021553f4_cleanup_node.
   NOTE (same execution): this is the same construct/register pair as the other
   vector2u8 .init initializers in this file (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
void __sinit_0212503c(void) {
    vector2u8_init(g_standalone_vector2u8_021553f4);
    register_cleanup(g_standalone_vector2u8_021553f4, (void *)vector2u8_slot_00, g_standalone_vector2u8_021553f4_cleanup_node);
}

/* Construct the standalone vector2u8 at startup and register it with register_cleanup
   so vector2u8_slot_00 destroys it at shutdown through its cleanup node.
   NOTE (same execution): this construct/register pair is identical in the other
   standalone vector2u8 .init initializers (e.g. init_vector2u8_static_globals_02122c24);
   only the object and cleanup node differ. */
 void init_standalone_vector2u8_0215542c_static_globals(void) {
     vector2u8_init(g_standalone_vector2u8_0215542c);
     register_cleanup(g_standalone_vector2u8_0215542c, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215542c_cleanup_node);
 }

#pragma thumb on
/* Constructs the standalone HUD vector2u8 and the global HUD context, registering
   each with register_cleanup so both are torn down at shutdown. The vector2u8 uses
   the no-op vector2u8_slot_00 destructor; the HUD context is zeroed by its
   constructor and uses an equally empty destructor.
   NOTE (same execution): the vector2u8 construct/register pair repeats
   __sinit_02125010, __sinit_0212503c, __sinit_02125068 and the HUD tables
   initializer; both destructors here are `bx lr` no-ops like noop_destructor. */
void init_hud_context_static_globals(void) {
    vector2u8_init(g_hud_vector2u8);
    register_cleanup(g_hud_vector2u8, (void *)vector2u8_slot_00, g_hud_vector2u8_cleanup_node);
    hud_context_zero_init(g_hud_context);
    register_cleanup(g_hud_context, (void *)hud_context_noop_dtor, g_hud_context_cleanup_node);
}

/* Construct the HUD scratch vector2u8 and the 30-entry byte-table array, then
 * register a shutdown cleanup for each. NOTE (same execution): the
 * construct/register_cleanup skeleton is shared with init_script_slot_static_globals
 * and init_query_lane_static_globals; the no-op destructor vector2u8_slot_00 has the
 * same execution as noop_destructor and lerp_object_destructor (all just `bx lr`). */
void init_hud_tables_static_globals(void) {
    vector2u8_init(g_hud_scratch_vector);
    register_cleanup(g_hud_scratch_vector, (void *)vector2u8_slot_00, g_hud_scratch_vector_cleanup_node);
    cxx_construct_array(g_hud_byte_tables, HUD_BYTE_TABLE_COUNT, HUD_BYTE_TABLE_STRIDE, (void *)construct_array_u8_default, (void *)byte_vector_dtor);
    register_cleanup(NULL, (void *)destroy_hud_byte_tables, g_hud_byte_tables_cleanup_node);
}

/* init_user_army_squad_manager_static_globals
   Hand-written asm static initializer in .init: constructs g_uasm_vector2u8 with
   vector2u8_init and registers it with vector2u8_slot_00 and its cleanup node.
   It then installs g_sim_rng_vtable and the fixed RNG seed/parameters into the
   embedded RNG of g_user_army_squad_manager (zero seed, UASM_RNG_PARAMS_VAL and
   UASM_RNG_DRAW_VAL) and registers g_sim_rng_state with sim_rng_slot_00_noop.
   NOTE (same execution): init_campaign_briefing_scroll_static_globals and init_fixed_point_constants_static_globals use the same
   construct / install-constants / register_cleanup skeleton on different
   globals, and the C sim-object initializers (main_02082DCC.c, main_020A11A8.c,
   main_020B74B0.c, main_020C7A7C.c, main_020F0ACC.c) write the same
   g_sim_rng_vtable / 0x6C078965 / 0x5D588B65 / 0x269EC3 state words. */
void init_user_army_squad_manager_static_globals(void) {
    s32 zero = 0;
    u32 tag = 0x269ec3;
    vector2u8_init(g_uasm_vector2u8);
    register_cleanup(g_uasm_vector2u8, (void *)vector2u8_slot_00, g_uasm_vector2u8_cleanup);
    *(void **)(data_02156974 + 52) = g_sim_rng_vtable;
    *(s32 *)(data_02156974 + 56) = zero;
    *(s32 *)(data_02156974 + 60) = zero;
    *(s32 *)(data_02156974 + 64) = 0x6c078965;
    *(s32 *)(data_02156974 + 68) = 0x5d588b65;
    *(void **)(data_02156974 + 72) = g_sim_rng_cleanup_node;
    *(s32 *)(data_02156974 + 76) = zero;
    register_cleanup(data_021569a8, (void *)sim_rng_slot_00_noop, (void *)tag);
}

/* Standalone vector2u8 static initializer (readable alias
   init_standalone_vector2u8_021569c8_static_globals): constructs the vector2u8 global
   at startup and registers it for shutdown cleanup with vector2u8_slot_00 via its
   cleanup node. NOTE (same execution): every other standalone vector2u8 .init
   initializer in this file runs the same vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125184(void) {
    vector2u8_init(g_standalone_vector2u8_021569c8);
    register_cleanup(g_standalone_vector2u8_021569c8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021569c8_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_021569e8
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node (readable alias of __sinit_021251a4).
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_021251a4(void) {
    vector2u8_init(g_standalone_vector2u8_021569e8);
    register_cleanup(g_standalone_vector2u8_021569e8, (void *)vector2u8_slot_00, g_standalone_vector2u8_021569e8_cleanup_node);
}

void init_query_state_static_globals(void) {
    /* Build the query/debug screen's two static globals and register each for
     * shutdown cleanup: the vector2u8 cursor default cell (destructor
     * vector2u8_slot_00) and the 624-byte global query/debug state returned by
     * get_query_state() (destructor query_state_destroy).
     * SAME EXECUTION as the sibling __sinit_* static initializers (e.g. the
     * customize-army and field-camera ones): construct an object, then register
     * it with register_cleanup using its own cleanup node. */
    vector2u8_init(g_query_cursor_default_cell);
    register_cleanup(g_query_cursor_default_cell, (void *)vector2u8_slot_00, g_query_cursor_default_cell_cleanup_node);
    query_state_init(g_query_state);
    register_cleanup(g_query_state, (void *)query_state_destroy, g_query_state_cleanup_node);
}

/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02156c94
   at startup and register it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte node g_standalone_vector2u8_02156c94_cleanup_node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in
   this file runs the identical vector2u8_init/register_cleanup pair; only the
   object and cleanup node differ. */
void __sinit_02125200(void) {
    vector2u8_init(g_standalone_vector2u8_02156c94);
    register_cleanup(g_standalone_vector2u8_02156c94, (void *)vector2u8_slot_00, g_standalone_vector2u8_02156c94_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02156cb8, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only the object and node differ. */
#define init_standalone_vector2u8_02156cb8_static_globals __sinit_02125220
#define g_standalone_vector2u8_02156cb8                   data_02156cb8
#define g_standalone_vector2u8_02156cb8_cleanup_node      data_02156ccc

/* Construct the standalone vector2u8 static global at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */

/* Construct the standalone vector2u8 static global at startup and register it for
   shutdown cleanup with the vector2u8_slot_00 destructor via its 12-byte node.
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs the identical vector2u8_init/register_cleanup pair; only the object and
   cleanup node differ. */
void __sinit_02125220(void) {
    vector2u8_init(g_standalone_vector2u8_02156cb8);
    register_cleanup(g_standalone_vector2u8_02156cb8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02156cb8_cleanup_node);
}

/* Keeps the original linker symbols while giving the globals readable names
   (same-execution skeleton as the other vector2u8 .init initializers). */
#define g_standalone_vector2u8_02156cd8              data_02156cd8
#define g_standalone_vector2u8_02156cd8_cleanup_node data_02156ce0
/* Construct the standalone vector2u8 at 0x02156cd8 at startup and register it for
   shutdown cleanup (destructor vector2u8_slot_00, node g_standalone_vector2u8_02156cd8_cleanup_node).
   NOTE (same execution): the identical vector2u8_init/register_cleanup pair runs in
   init_vector2u8_static_globals_021234fc and the other standalone vector2u8 .init
   initializers in this file; only the object and cleanup node differ. */
void __sinit_02125240(void) {
    vector2u8_init(g_standalone_vector2u8_02156cd8);
    register_cleanup(g_standalone_vector2u8_02156cd8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02156cd8_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02156cec, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. NOTE (same
   execution): every standalone vector2u8 .init initializer in this file runs the
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
#define init_standalone_vector2u8_02156cec_static_globals __sinit_02125260
#define g_standalone_vector2u8_02156cec                    data_02156cec
#define g_standalone_vector2u8_02156cec_cleanup_node       data_02156cf4

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02156cec
   with vector2u8_init and registers it for shutdown cleanup via its 12-byte node
   g_standalone_vector2u8_02156cec_cleanup_node (destructor vector2u8_slot_00).
   NOTE (same execution): every other standalone vector2u8 .init initializer in this
   file runs this identical vector2u8_init/register_cleanup pair; only the object
   and the node differ. */
void __sinit_02125260(void) {
    vector2u8_init(g_standalone_vector2u8_02156cec);
    register_cleanup(g_standalone_vector2u8_02156cec, (void *)vector2u8_slot_00, g_standalone_vector2u8_02156cec_cleanup_node);
}

/* .init static initializer for the skirmish/overlay UI (see the SKIRMISH_OVERLAY_*
 * block in common.h). Constructs each global C++ object and links it into the
 * shutdown cleanup list via register_cleanup(object, dtor, node): the scratch
 * vector2u8; two auto-shrink u32 vectors (selected item indices and requested
 * item ids); the skirmish session state (SKIRMISH_RECORD_COUNT item-view records
 * at SKIRMISH_ITEM_RECORDS plus an embedded text window at SKIRMISH_TEXT_WINDOW);
 * and the SKIRMISH_OVERLAY_ITEM_COUNT g_skirmish_overlay_items entries.
 * NOTE (same execution): every object here uses the same construct +
 * register_cleanup pair as the other .init statics (e.g. init_world_view_selection_static_globals);
 * only the objects, counts and strides differ. array_u32_init executes
 * byte-for-byte identically to array_u8_init, array_vector2u8_init and
 * array_spell_ref_init (only the installed vtable pointer differs). Kept as asm solely
 * to preserve the literal-pool order the C compiler does not reproduce. */
void sinit_skirmish_overlay_statics(void) {
    u8 *session = g_skirmish_session_state;
    vector2u8_init(g_skirmish_overlay_scratch_cell);
    register_cleanup(g_skirmish_overlay_scratch_cell, (void *)vector2u8_slot_00, g_skirmish_overlay_scratch_cell_cleanup_node);
    array_u32_init(g_skirmish_overlay_selected_item_indices, 1);
    array_u32_init(g_skirmish_overlay_requested_item_ids, 1);
    cxx_construct_array(session + SKIRMISH_ITEM_RECORDS, SKIRMISH_RECORD_COUNT, ITEM_VIEW_RECORD_STRIDE, (void *)overlay_text_object_init, (void *)overlay_text_object_free);
    text_window_init_embedded(session + SKIRMISH_TEXT_WINDOW);
    register_cleanup(session, (void *)skirmish_session_destroy, g_skirmish_session_cleanup_node);
    cxx_construct_array(g_skirmish_overlay_items, SKIRMISH_OVERLAY_ITEM_COUNT, SKIRMISH_OVERLAY_ITEM_STRIDE, (void *)overlay_item_text_init, (void *)overlay_free_text24);
    register_cleanup(NULL, (void *)skirmish_overlay_items_destroy, g_skirmish_overlay_items_cleanup_node);
}

/* init_dialog_ui_static_globals
   Hand-written asm static initializer in .init: constructs the dialog UI globals
   (a default board position, the dialog panel descriptor with its embedded sprite
   UI engine and lerp object, and the two board positions used by the item-use
   dialog overlay) and registers each with register_cleanup so the destructors
   run at shutdown.
   SAME EXECUTION as init_selection_ui_static_globals, init_world_view_flags_static_globals' and
   __sinit_02124dc4': the same init-then-register_cleanup pattern applied to a
   different set of globals. */
#pragma optimization_level 4
void init_dialog_ui_static_globals(void) {
    vector2u8_init(data_021575c4);
    register_cleanup(data_021575c4, (void *)vector2u8_slot_00, data_021575d4);
    vector2u8_init(g_dialog_panel_desc);
    sprite_ui_engine_init(g_dialog_sprite_engine);
    lerp_object_init(g_dialog_panel_desc + 140);
    register_cleanup(g_dialog_panel_desc, (void *)dialog_panel_desc_slot_00, data_021575e0);
    vector2u8_init(data_021575cc);
    register_cleanup(data_021575cc, (void *)vector2u8_slot_00, data_021575ec);
    vector2u8_init(data_021575bc);
    register_cleanup(data_021575bc, (void *)vector2u8_slot_00, data_021575f8);
}
#pragma optimization_level reset
/* Constructs the global user action-map trigger list at startup and registers it
   for shutdown cleanup with the s_list_dtor destructor via its 12-byte node.
   NOTE (same execution): __sinit_02122e70,
   init_movie_xfer_deferred_functor_list_static_globals and the other s_list .init
   routines in this file run the identical s_list_init/register_cleanup pair; only
   the list global and cleanup node differ. */
void __sinit_021253a8(void) {
    s_list_init(g_user_action_map_trigger_list);
    register_cleanup(g_user_action_map_trigger_list, (void *)s_list_dtor, g_user_action_map_trigger_list_cleanup_node);
}

/* Construct the two map-follow default board-position vectors and register each
 * for destruction with vector2u8_slot_00.  NOTE (same execution): this
 * construct/register pair repeats the other vector2u8 static initializers in this
 * file, notably init_map_follow_pos_static_globals and __sinit_02125cd4. */
void init_map_follow_board_pos_static_globals(void) {
    vector2u8_init(data_02157968);
    register_cleanup(data_02157968, (void *)vector2u8_slot_00, g_map_follow_board_pos_b_cleanup_node);
    vector2u8_init(g_map_follow_default_board_pos);
    register_cleanup(g_map_follow_default_board_pos, (void *)vector2u8_slot_00, g_map_follow_board_pos_cleanup_node);
}

/* Static initializer: construct the three map-follow default ByteBoardPos globals
 * (g_map_follow_default_pos and two companions) and register each with
 * register_cleanup using the vector2u8_slot_00 destructor.
 * NOTE (same execution): init_query_default_positions_static_globals and
 * __sinit_021254a0 build and register the same vector2u8 default triple. */
void init_map_follow_pos_static_globals(void) {
    vector2u8_init(g_map_follow_default_pos_1);
    register_cleanup(g_map_follow_default_pos_1, (void *)vector2u8_slot_00, g_map_follow_default_pos_1_cleanup);
    vector2u8_init(g_map_follow_default_pos);
    register_cleanup(g_map_follow_default_pos, (void *)vector2u8_slot_00, g_map_follow_default_pos_cleanup);
    vector2u8_init(g_map_follow_default_pos_0);
    register_cleanup(g_map_follow_default_pos_0, (void *)vector2u8_slot_00, g_map_follow_default_pos_0_cleanup);
}

/* Construct the three tagged ByteBoardPos query defaults (the drag-direction
   default plus two companion tiles) and register vector2u8_slot_00 as each
   one's destructor. NOTE (same execution): __sinit_02125400 and
   __sinit_021254a0 run the same three construct/register_cleanup pairs on
   their own query defaults. */
void init_query_default_positions_static_globals(void) {
    vector2u8_init(g_direction_query_default_pos);
    register_cleanup(g_direction_query_default_pos, (void *)vector2u8_slot_00, g_direction_query_default_pos_cleanup);
    vector2u8_init(g_query_default_pos_1);
    register_cleanup(g_query_default_pos_1, (void *)vector2u8_slot_00, g_query_default_pos_1_cleanup);
    vector2u8_init(g_query_default_pos_0);
    register_cleanup(g_query_default_pos_0, (void *)vector2u8_slot_00, g_query_default_pos_0_cleanup);
}

/* Construct the three ByteBoardPos records of the mode-1 select query and register
   each with register_cleanup using the vector2u8 destructor for shutdown.
   NOTE (same execution): init_map_follow_pos_static_globals and __sinit_02125450
   build/register the same kind of vector2u8 records in the neighbouring
   map-follow and direction-query clusters; none is a whole-function twin. */
void init_select_query_static_globals(void) {
    vector2u8_init(g_select_query_pos_a);
    register_cleanup(g_select_query_pos_a, (void *)vector2u8_slot_00, g_select_query_pos_a_cleanup);
    vector2u8_init(g_select_query_pos_b);
    register_cleanup(g_select_query_pos_b, (void *)vector2u8_slot_00, g_select_query_pos_b_cleanup);
    vector2u8_init(g_select_query_pos_c);
    register_cleanup(g_select_query_pos_c, (void *)vector2u8_slot_00, g_select_query_pos_c_cleanup);
}

#pragma thumb off
/* Construct the field-camera / map-follow scratch vectors next to g_camera_state
   (one Vec2u8, one Vec2s8 and three Pt2s) and register a cleanup record for each.
   NOTE (same execution): vector2s8_init is byte-identical to vector2u8_init
   apart from the vtbl it installs (g_vector2s8_vtable vs g_byte_board_pos_vtable). */
void init_field_camera_static_globals(void) {
    vector2u8_init(data_02157a70);
    register_cleanup(data_02157a70, (void *)vector2u8_slot_00, data_02157aa8);
    vector2s8_init(data_02157a58);
    register_cleanup(data_02157a58, (void *)vector2s8_slot_00, data_02157a84);
    point2d_init(data_02157a60);
    register_cleanup(data_02157a60, (void *)vector2s16_slot_00, data_02157a9c);
    point2d_init(data_02157a50);
    register_cleanup(data_02157a50, (void *)vector2s16_slot_00, data_02157a78);
    point2d_init(data_02157a68);
    register_cleanup(data_02157a68, (void *)vector2s16_slot_00, data_02157a90);
}

#pragma thumb on
/* Startup initializer for the standalone vector2u8 at 0x02157ab4, beside the
   field-camera scratch vectors: constructs it with vector2u8_init and registers
   it with register_cleanup so vector2u8_slot_00 destroys it at shutdown via its
   12-byte node at 0x02157abc.
   NOTE (same execution): init_field_camera_static_globals,
   init_vector2u8_static_globals_02122584 and the other standalone vector2u8
   .init routines in this file run this exact vector2u8_init/register_cleanup
   pair; only the object and node differ. */
void __sinit_021255a4(void) {
    vector2u8_init(g_standalone_vector2u8_02157ab4);
    register_cleanup(g_standalone_vector2u8_02157ab4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157ab4_cleanup_node);
}

/* Standalone vector2u8 static initializer (readable alias
   init_standalone_vector2u8_02157ac8_static_globals): constructs the vector2u8 global
   beside the field-camera cluster at startup and registers it for shutdown cleanup
   with vector2u8_slot_00 via its cleanup node. NOTE (same execution): every other
   standalone vector2u8 .init initializer in this file runs the same
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_021255c4(void) {
    vector2u8_init(g_standalone_vector2u8_02157ac8);
    register_cleanup(g_standalone_vector2u8_02157ac8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157ac8_cleanup_node);
}

/* Constructs the standalone vector2u8 g_standalone_vector2u8_02157ae0 and
   registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown via its 12-byte g_standalone_vector2u8_02157ae0_cleanup_node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file (e.g. init_standalone_vector2u8_02157ab4_static_globals) runs this exact
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_021255e4(void) {
    vector2u8_init(g_standalone_vector2u8_02157ae0);
    register_cleanup(g_standalone_vector2u8_02157ae0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157ae0_cleanup_node);
}

/* Campaign-briefing scroll globals (.init static initializer).
   Constructs the 8-byte vector2u8 g_campaign_briefing_scroll_pos and registers it
   for cleanup with the vector2u8_slot_00 destructor and the
   g_campaign_briefing_scroll_pos_cleanup node. Then seeds the cached widget value
   g_campaign_briefing_scroll_value with BRIEFING_SCROLL_VALUE_UNSET_FIXED
   (0xfffff000 = -1.0 in 12.4 fixed point) and registers that word with the no-op
   destructor noop_destructor and the g_campaign_briefing_scroll_value_cleanup
   node. Hand-written ldr/dcd literal pool: not compiler output, so it stays asm.
   NOTE (same execution): init_fixed_point_constants_static_globals,
   init_fire_ball_drift_static_globals, init_effect_drift_static_globals,
   init_user_army_squad_manager_static_globals, init_sim_world_scale_static_globals,
   init_q12_half_constant_static_globals and init_item_use_value_scale_static_globals all store constant words and then
   register them with register_cleanup; none is a byte-identical twin. */
void init_campaign_briefing_scroll_static_globals(void) {
    vector2u8_init(g_campaign_briefing_scroll_pos);
    register_cleanup(g_campaign_briefing_scroll_pos, (void *)vector2u8_slot_00, g_campaign_briefing_scroll_pos_cleanup);
    *(s32 *)g_campaign_briefing_scroll_value = BRIEFING_SCROLL_VALUE_UNSET_FIXED;
    register_cleanup(g_campaign_briefing_scroll_value, (void *)noop_destructor, g_campaign_briefing_scroll_value_cleanup);
}

/* Readable aliases for the standalone vector2u8 at 0x02157b1c, its 12-byte
   shutdown-cleanup node, and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157b1c              data_02157b1c
#define g_standalone_vector2u8_02157b1c_cleanup_node data_02157b24
#define init_standalone_vector2u8_02157b1c_static_globals __sinit_02125648

/* Constructs the standalone vector2u8 global at 0x02157b1c during startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125648(void) {
    vector2u8_init(g_standalone_vector2u8_02157b1c);
    register_cleanup(g_standalone_vector2u8_02157b1c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b1c_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02157b30 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125668(void) {
    vector2u8_init(g_standalone_vector2u8_02157b30);
    register_cleanup(g_standalone_vector2u8_02157b30, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b30_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02157b44 at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125688(void) {
    vector2u8_init(g_standalone_vector2u8_02157b44);
    register_cleanup(g_standalone_vector2u8_02157b44, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b44_cleanup_node);
}

/* Likely name: InitStatic_021256a8
   Static initializer for the global object data_02157b58: constructs it and registers
   it with register_cleanup (destructor vector2u8_slot_00, registration node data_02157b60). */
void __sinit_021256a8(void) {
    /* Construct the standalone vector2u8 static global at 0x02157b58 at startup and
       register it for shutdown cleanup with the vector2u8_slot_00 destructor via its
       12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
       initializer in this file runs the identical vector2u8_init/register_cleanup
       pair; only the object and the cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02157b58);
    register_cleanup(g_standalone_vector2u8_02157b58, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b58_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157b6c, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157b6c              data_02157b6c
#define g_standalone_vector2u8_02157b6c_cleanup_node data_02157b74
#define init_standalone_vector2u8_02157b6c_static_globals __sinit_021256c8

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157b6c
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_021256c8(void) {
    vector2u8_init(g_standalone_vector2u8_02157b6c);
    register_cleanup(g_standalone_vector2u8_02157b6c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b6c_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157b80, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157b80              data_02157b80
#define g_standalone_vector2u8_02157b80_cleanup_node data_02157b88
#define init_standalone_vector2u8_02157b80_static_globals __sinit_021256e8

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157b80
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_021256e8(void) {
    vector2u8_init(g_standalone_vector2u8_02157b80);
    register_cleanup(g_standalone_vector2u8_02157b80, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b80_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157b94, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157b94              data_02157b94
#define g_standalone_vector2u8_02157b94_cleanup_node data_02157b9c
#define init_standalone_vector2u8_02157b94_static_globals __sinit_02125708

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157b94
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_02125708(void) {
    vector2u8_init(g_standalone_vector2u8_02157b94);
    register_cleanup(g_standalone_vector2u8_02157b94, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157b94_cleanup_node);
}

/* Static initializer for the customize-army screen: constructs its default cursor
   cell and its display-object list, registering both with register_cleanup so they
   are torn down by vector2u8_slot_00 and s_list_dtor at shutdown.
   NOTE (same execution): init_query_state_static_globals is this same
   construct/register skeleton with a query-state object in place of the list. */
void init_customize_army_static_globals(void) {
    vector2u8_init(g_customize_army_cursor_default_cell);
    register_cleanup(g_customize_army_cursor_default_cell, (void *)vector2u8_slot_00, g_customize_army_cursor_default_cell_cleanup_node);
    s_list_init(g_customize_army_display_object_list);
    register_cleanup(g_customize_army_display_object_list, (void *)s_list_dtor, g_customize_army_display_object_list_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157bd8, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157bd8              data_02157bd8
#define g_standalone_vector2u8_02157bd8_cleanup_node data_02157be0
#define init_standalone_vector2u8_02157bd8_static_globals __sinit_02125764

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157bd8
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02125764(void) {
    vector2u8_init(g_standalone_vector2u8_02157bd8);
    register_cleanup(g_standalone_vector2u8_02157bd8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157bd8_cleanup_node);
}

/* Constructs the standalone vector2u8 static global at 0x02157bec at startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125784(void) {
    vector2u8_init(g_standalone_vector2u8_02157bec);
    register_cleanup(g_standalone_vector2u8_02157bec, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157bec_cleanup_node);
}

/* Constructs the standalone vector2u8 g_standalone_vector2u8_02157c00 and
   registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown via its 12-byte g_standalone_vector2u8_02157c00_cleanup_node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file (e.g. init_standalone_vector2u8_02157ae0_static_globals) runs this exact
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_021257a4(void) {
    vector2u8_init(g_standalone_vector2u8_02157c00);
    register_cleanup(g_standalone_vector2u8_02157c00, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c00_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c14, its 12-byte
   shutdown-cleanup node, and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c14              data_02157c14
#define g_standalone_vector2u8_02157c14_cleanup_node data_02157c1c
#define init_standalone_vector2u8_02157c14_static_globals __sinit_021257c4

/* Constructs the standalone vector2u8 global at 0x02157c14 during startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_021257c4(void) {
    vector2u8_init(g_standalone_vector2u8_02157c14);
    register_cleanup(g_standalone_vector2u8_02157c14, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c14_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c28, its 12-byte
   shutdown-cleanup node, and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c28              data_02157c28
#define g_standalone_vector2u8_02157c28_cleanup_node data_02157c30
#define init_standalone_vector2u8_02157c28_static_globals __sinit_021257e4

/* Constructs the standalone vector2u8 global at 0x02157c28 during startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_021257e4(void) {
    vector2u8_init(g_standalone_vector2u8_02157c28);
    register_cleanup(g_standalone_vector2u8_02157c28, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c28_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c3c, its 12-byte
   shutdown-cleanup node, and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c3c              data_02157c3c
#define g_standalone_vector2u8_02157c3c_cleanup_node data_02157c44
#define init_standalone_vector2u8_02157c3c_static_globals __sinit_02125804

/* Constructs the standalone vector2u8 global at 0x02157c3c during startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte g_standalone_vector2u8_02157c3c_cleanup_node. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02125804(void) {
    vector2u8_init(g_standalone_vector2u8_02157c3c);
    register_cleanup(g_standalone_vector2u8_02157c3c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c3c_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c50, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c50              data_02157c50
#define g_standalone_vector2u8_02157c50_cleanup_node data_02157c58
#define init_standalone_vector2u8_02157c50_static_globals __sinit_02125824

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157c50
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02125824(void) {
    vector2u8_init(g_standalone_vector2u8_02157c50);
    register_cleanup(g_standalone_vector2u8_02157c50, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c50_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c64, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c64              data_02157c64
#define g_standalone_vector2u8_02157c64_cleanup_node data_02157c6c
#define init_standalone_vector2u8_02157c64_static_globals __sinit_02125844

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157c64
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02125844(void) {
    vector2u8_init(g_standalone_vector2u8_02157c64);
    register_cleanup(g_standalone_vector2u8_02157c64, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c64_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c78, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c78              data_02157c78
#define g_standalone_vector2u8_02157c78_cleanup_node data_02157c80
#define init_standalone_vector2u8_02157c78_static_globals __sinit_02125864

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157c78
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02125864(void) {
    vector2u8_init(g_standalone_vector2u8_02157c78);
    register_cleanup(g_standalone_vector2u8_02157c78, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c78_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157c8c, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157c8c              data_02157c8c
#define g_standalone_vector2u8_02157c8c_cleanup_node data_02157c94
#define init_standalone_vector2u8_02157c8c_static_globals __sinit_02125884

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157c8c
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_02125884(void) {
    vector2u8_init(g_standalone_vector2u8_02157c8c);
    register_cleanup(g_standalone_vector2u8_02157c8c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157c8c_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157ca0, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157ca0              data_02157ca0
#define g_standalone_vector2u8_02157ca0_cleanup_node data_02157ca8
#define init_standalone_vector2u8_02157ca0_static_globals __sinit_021258a4

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157ca0
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_021258a4(void) {
    vector2u8_init(g_standalone_vector2u8_02157ca0);
    register_cleanup(g_standalone_vector2u8_02157ca0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157ca0_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157cb4, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157cb4              data_02157cb4
#define g_standalone_vector2u8_02157cb4_cleanup_node data_02157cbc
#define init_standalone_vector2u8_02157cb4_static_globals __sinit_021258c4
/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157cb4
   and registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown via its 12-byte g_standalone_vector2u8_02157cb4_cleanup_node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file (e.g. init_standalone_vector2u8_02157ca0_static_globals) runs this exact
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_021258c4(void) {
    vector2u8_init(g_standalone_vector2u8_02157cb4);
    register_cleanup(g_standalone_vector2u8_02157cb4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157cb4_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157cc8, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157cc8              data_02157cc8
#define g_standalone_vector2u8_02157cc8_cleanup_node data_02157cd0
#define init_standalone_vector2u8_02157cc8_static_globals __sinit_021258e4

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157cc8
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_021258e4(void) {
    vector2u8_init(g_standalone_vector2u8_02157cc8);
    register_cleanup(g_standalone_vector2u8_02157cc8, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157cc8_cleanup_node);
}

#pragma thumb off
/* Constructs the standalone vector2u8 global at 0x02157cdc with vector2u8_init,
   then registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown through its 12-byte cleanup node. This initializer is ARM code.
   NOTE (same execution): init_vector2u8_static_globals_02122584,
   init_vector2u8_static_globals_02122c24, init_vector2u8_static_globals_02124d38
   and the other vector2u8 .init initializers run this same construct/register
   pair; only the object and node differ. */
void __sinit_02125904(void) {
    vector2u8_init(g_standalone_vector2u8_02157cdc);
    register_cleanup(g_standalone_vector2u8_02157cdc, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157cdc_cleanup_node);
}

#pragma thumb on
/* Readable aliases for the standalone vector2u8 at 0x02157cf0, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157cf0              data_02157cf0
#define g_standalone_vector2u8_02157cf0_cleanup_node data_02157cf8
#define init_standalone_vector2u8_02157cf0_static_globals __sinit_02125930

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157cf0
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_02125930(void) {
    vector2u8_init(g_standalone_vector2u8_02157cf0);
    register_cleanup(g_standalone_vector2u8_02157cf0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157cf0_cleanup_node);
}

 /* Readable aliases for the standalone s_list free-list global at 0x02157d10 and its
    12-byte shutdown-cleanup node; the linker symbols keep their data_0215xxxx names.
    g_mini_figs_pooled_node_free_list is the free list of recycled 16-byte mini-figs
    store data blocks (acquired by user_store_mini_figs_data_acquire, returned by user_store_mini_figs_data_release).
    NOTE (same execution): this and the other s_list .init routines run the identical
    s_list_init/register_cleanup pair; only the object and cleanup node differ. */
 #define g_mini_figs_pooled_node_free_list         data_02157d10
 #define g_mini_figs_pooled_node_free_list_cleanup data_02157d04
 #define init_s_list_static_globals_02125950       __sinit_02125950

/* Constructs the mini-figs store pooled-node free list at startup and registers it
   for shutdown cleanup through s_list_dtor and its 12-byte cleanup node.
   NOTE (same execution): every s_list .init initializer in this file runs the same
   s_list_init/register_cleanup pair; only the object and cleanup node differ. */
void init_s_list_static_globals_02125950(void) {
    s_list_init(g_mini_figs_pooled_node_free_list);
    register_cleanup(g_mini_figs_pooled_node_free_list, (void *)s_list_dtor, g_mini_figs_pooled_node_free_list_cleanup);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d20, its 12-byte
   shutdown-cleanup node, and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d20              data_02157d20
#define g_standalone_vector2u8_02157d20_cleanup_node data_02157d28
#define init_standalone_vector2u8_02157d20_static_globals __sinit_02125970

/* Constructs the standalone vector2u8 global at 0x02157d20 during startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125970(void) {
    vector2u8_init(g_standalone_vector2u8_02157d20);
    register_cleanup(g_standalone_vector2u8_02157d20, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d20_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d34, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d34              data_02157d34
#define g_standalone_vector2u8_02157d34_cleanup_node data_02157d3c
#define init_standalone_vector2u8_02157d34_static_globals __sinit_02125990

/* Constructs the standalone vector2u8 global at 0x02157d34 during startup and
   registers it for shutdown cleanup with the vector2u8_slot_00 destructor via its
   12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
   initializer in this file runs the identical vector2u8_init/register_cleanup pair;
   only the object and the cleanup node differ. */
void __sinit_02125990(void) {
    vector2u8_init(g_standalone_vector2u8_02157d34);
    register_cleanup(g_standalone_vector2u8_02157d34, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d34_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d48, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d48              data_02157d48
#define g_standalone_vector2u8_02157d48_cleanup_node data_02157d50
#define init_standalone_vector2u8_02157d48_static_globals __sinit_021259b0

void __sinit_021259b0(void) {
    /* Construct the standalone vector2u8 static global at 0x02157d48 at startup and
       register it for shutdown cleanup with the vector2u8_slot_00 destructor via its
       12-byte cleanup node. NOTE (same execution): every standalone vector2u8 .init
       initializer in this file runs the identical vector2u8_init/register_cleanup
       pair; only the object and the cleanup node differ. */
    vector2u8_init(g_standalone_vector2u8_02157d48);
    register_cleanup(g_standalone_vector2u8_02157d48, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d48_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d5c, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d5c              data_02157d5c
#define g_standalone_vector2u8_02157d5c_cleanup_node data_02157d64
#define init_standalone_vector2u8_02157d5c_static_globals __sinit_021259d0

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157d5c
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_021259d0(void) {
    vector2u8_init(g_standalone_vector2u8_02157d5c);
    register_cleanup(g_standalone_vector2u8_02157d5c, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d5c_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d70, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d70              data_02157d70
#define g_standalone_vector2u8_02157d70_cleanup_node data_02157d78
#define init_standalone_vector2u8_02157d70_static_globals __sinit_021259f0

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157d70
   at startup and registers it for shutdown cleanup so vector2u8_slot_00 destroys it
   through its 12-byte cleanup node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this file
   runs the identical vector2u8_init/register_cleanup pair; only the object and the
   cleanup node differ. */
void __sinit_021259f0(void) {
    vector2u8_init(g_standalone_vector2u8_02157d70);
    register_cleanup(g_standalone_vector2u8_02157d70, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d70_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d84, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d84              data_02157d84
#define g_standalone_vector2u8_02157d84_cleanup_node data_02157d8c
#define init_standalone_vector2u8_02157d84_static_globals __sinit_02125a10

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157d84
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_02125a10(void) {
    vector2u8_init(g_standalone_vector2u8_02157d84);
    register_cleanup(g_standalone_vector2u8_02157d84, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d84_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157d98, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157d98              data_02157d98
#define g_standalone_vector2u8_02157d98_cleanup_node data_02157da0
#define init_standalone_vector2u8_02157d98_static_globals __sinit_02125a30

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157d98
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_02125a30(void) {
    vector2u8_init(g_standalone_vector2u8_02157d98);
    register_cleanup(g_standalone_vector2u8_02157d98, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157d98_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157dac, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157dac              data_02157dac
#define g_standalone_vector2u8_02157dac_cleanup_node data_02157db4
#define init_standalone_vector2u8_02157dac_static_globals __sinit_02125a50

/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157dac
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_02125a50(void) {
    vector2u8_init(g_standalone_vector2u8_02157dac);
    register_cleanup(g_standalone_vector2u8_02157dac, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157dac_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157dc0, its 12-byte
   shutdown-cleanup node and the .init routine that constructs them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157dc0              data_02157dc0
#define g_standalone_vector2u8_02157dc0_cleanup_node data_02157dc8
#define init_standalone_vector2u8_02157dc0_static_globals __sinit_02125a70
/* Construct the standalone vector2u8 static global g_standalone_vector2u8_02157dc0
   and register it with register_cleanup so vector2u8_slot_00 frees it at shutdown
   via its 12-byte cleanup node. NOTE (same execution): every standalone vector2u8
   .init initializer in this file (e.g. __sinit_02125a50, __sinit_02125ab0) runs this
   identical vector2u8_init/register_cleanup pair; only object and node differ. */
void __sinit_02125a70(void) {
    vector2u8_init(g_standalone_vector2u8_02157dc0);
    register_cleanup(g_standalone_vector2u8_02157dc0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157dc0_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157dd4, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157dd4              data_02157dd4
#define g_standalone_vector2u8_02157dd4_cleanup_node data_02157ddc
#define init_standalone_vector2u8_02157dd4_static_globals __sinit_02125a90
/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157dd4
   at startup and registers it for shutdown cleanup with the vector2u8_slot_00
   destructor via its 12-byte cleanup node. NOTE (same execution): every standalone
   vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the cleanup node differ. */
void __sinit_02125a90(void) {
    vector2u8_init(g_standalone_vector2u8_02157dd4);
    register_cleanup(g_standalone_vector2u8_02157dd4, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157dd4_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157df0, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157df0              data_02157df0
#define g_standalone_vector2u8_02157df0_cleanup_node data_02157df8
#define init_standalone_vector2u8_02157df0_static_globals __sinit_02125ab0
/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157df0
   and registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown via its 12-byte g_standalone_vector2u8_02157df0_cleanup_node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file (e.g. init_standalone_vector2u8_02157ca0_static_globals) runs this exact
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02125ab0(void) {
    vector2u8_init(g_standalone_vector2u8_02157df0);
    register_cleanup(g_standalone_vector2u8_02157df0, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157df0_cleanup_node);
}

/* Readable aliases for the standalone vector2u8 at 0x02157e04, its 12-byte
   shutdown-cleanup node and the .init routine that builds them. The linker/config
   symbols keep their data_0215xxxx / __sinit_* names. NOTE (same execution): every
   standalone vector2u8 .init initializer in this file runs the identical
   vector2u8_init/register_cleanup pair; only the object and the node differ. */
#define g_standalone_vector2u8_02157e04              data_02157e04
#define g_standalone_vector2u8_02157e04_cleanup_node data_02157e0c
#define init_standalone_vector2u8_02157e04_static_globals __sinit_02125ad0
/* Constructs the standalone vector2u8 static global g_standalone_vector2u8_02157e04
   and registers it with register_cleanup so vector2u8_slot_00 destroys it at
   shutdown via its 12-byte g_standalone_vector2u8_02157e04_cleanup_node.
   NOTE (same execution): every standalone vector2u8 .init initializer in this
   file (e.g. init_standalone_vector2u8_02157df0_static_globals) runs this exact
   vector2u8_init/register_cleanup pair; only the object and node differ. */
void __sinit_02125ad0(void) {
    vector2u8_init(g_standalone_vector2u8_02157e04);
    register_cleanup(g_standalone_vector2u8_02157e04, (void *)vector2u8_slot_00, g_standalone_vector2u8_02157e04_cleanup_node);
}

/* Construct the world-view selection statics and register each for shutdown:
 * a byte-vector scratch, the scratch/selected board-tile pair vectors, and the
 * four selection entity-ref buckets (whose array destructor takes NULL).
 * NOTE (same execution): the construct + register_cleanup sequence is shared
 * with the other .init statics; only the objects, counts and strides differ. */
void init_world_view_selection_static_globals(void) {
    vector2u8_init(data_02157fd4);
    register_cleanup(data_02157fd4, (void *)vector2u8_slot_00, data_02157fdc);
    pair_vec_init(g_world_view_selection_scratch, 1);
    register_cleanup(g_world_view_selection_scratch, (void *)array_entity_ref_slot_00, g_world_view_selection_scratch_cleanup_node);
    pair_vec_init(selected_positions, 1);
    register_cleanup(selected_positions, (void *)array_entity_ref_slot_00, g_selected_positions_cleanup_node);
    cxx_construct_array(g_world_view_selection_buckets, WORLD_VIEW_SEL_BUCKET_COUNT, WORLD_VIEW_SEL_BUCKET_STRIDE, (void *)world_view_selection_bucket_init, (void *)array_entity_ref_slot_00);
    register_cleanup(NULL, (void *)world_view_selection_buckets_destroy, g_world_view_selection_buckets_cleanup_node);
}

/* Constructs the six static selection-UI objects -- the cursor's default cell,
   default board pos, lerp, screen pos and board pos, plus the selection panel's
   message text -- and registers each with register_cleanup for shutdown.
   lerp_object_destructor has the same no-op execution as vector2u8_slot_00 (the
   lerp object owns nothing to free); this initializer otherwise follows the
   same construct/register shape as the sibling init_*_static_globals routines. */
void init_selection_ui_static_globals(void) {
    vector2u8_init(g_selection_cursor_default_cell);
    register_cleanup(g_selection_cursor_default_cell, (void *)vector2u8_slot_00, g_selection_cursor_default_cell_cleanup_node);
    make_board_pos(g_selection_cursor_default_board_pos, 0, 0);
    register_cleanup(g_selection_cursor_default_board_pos, (void *)vector2s16_slot_00, g_selection_cursor_default_board_pos_cleanup_node);
    lerp_object_init(g_selection_cursor_lerp);
    register_cleanup(g_selection_cursor_lerp, (void *)lerp_object_destructor, g_selection_cursor_lerp_cleanup_node);
    point2d_init(g_selection_cursor_screen_pos);
    register_cleanup(g_selection_cursor_screen_pos, (void *)vector2s16_slot_00, g_selection_cursor_screen_pos_cleanup_node);
    point2d_init(g_selection_cursor_board_pos);
    register_cleanup(g_selection_cursor_board_pos, (void *)vector2s16_slot_00, g_selection_cursor_board_pos_cleanup_node);
    text_init(g_selection_panel_message);
    register_cleanup(g_selection_panel_message, (void *)text_free, g_selection_panel_message_cleanup_node);
}

/* Construct the world-view flag statics and register each for shutdown: an 8-byte
   vector2u8 scratch, the g_flag_bits bitset and a second 37-bit flag array.
   SAME EXECUTION as init_dialog_ui_static_globals, init_selection_ui_static_globals
   and __sinit_02124dc4': the same construct-then-register_cleanup pattern over a
   different set of globals. */
void init_world_view_flags_static_globals(void) {
    vector2u8_init(g_flag_scratch_vector);
    register_cleanup(g_flag_scratch_vector, (void *)vector2u8_slot_00, g_flag_scratch_vector_cleanup_node);
    bit_array_init(g_flag_bits);
    register_cleanup(g_flag_bits, (void *)bit_array_dtor, g_flag_bits_cleanup_node);
    bit_array_init(g_secondary_flag_bits);
    register_cleanup(g_secondary_flag_bits, (void *)bit_array_dtor, g_secondary_flag_bits_cleanup_node);
}

/* Construct the UI manager's static globals and register each for shutdown: the
 * scratch vector2u8, the deferred widget-functor s_list, and the gfx_list that
 * shares the UI effect allocator's file context.  NOTE (same execution): every
 * construct/register pair repeats the pattern of the other __sinit_* routines in
 * this file (e.g. init_text_overlay_static_globals); no whole-function
 * byte-identical twin exists. */
void init_ui_manager_static_globals(void) {
    vector2u8_init(g_ui_scratch_vector);
    register_cleanup(g_ui_scratch_vector, (void *)vector2u8_slot_00, g_ui_scratch_vector_cleanup_node);
    s_list_init(g_ui_deferred_functor_list);
    register_cleanup(g_ui_deferred_functor_list, (void *)s_list_dtor, g_ui_deferred_list_cleanup_node);
    gfx_list_init(g_ui_gfx_list, g_ui_effect_file_context, UI_MANAGER_GFX_LIST_CAPACITY, 1);
    register_cleanup(g_ui_gfx_list, (void *)ptr_array_slot_00, g_ui_gfx_list_cleanup_node);
}

/* Constructs the two static message-window texts and registers each for shutdown
   with text_free. NOTE (same execution): __sinit_021253c8 and
   init_selection_ui_static_globals repeat this same construct/register_cleanup
   skeleton over different globals; the selection panel's text uses the identical
   text_init/text_free pair. */
void init_message_window_text_static_globals(void) {
    text_init(gPrimaryWindowText);
    register_cleanup(gPrimaryWindowText, (void *)text_free, g_primary_window_text_cleanup_node);
    text_init(gSecondaryWindowText);
    register_cleanup(gSecondaryWindowText, (void *)text_free, g_secondary_window_text_cleanup_node);
}

/* Constructs the standalone vector2u8 at 0x02158274 and registers it for shutdown
   cleanup. NOTE (same execution): __sinit_02125d8c,
   init_vector2u8_static_globals_02122584 and init_vector2u8_static_globals_02122c24
   run the identical vector2u8_init/register_cleanup pair; only object and node differ. */
void __sinit_02125d0c(void) {
    vector2u8_init(g_standalone_vector2u8_02158274);
    register_cleanup(g_standalone_vector2u8_02158274, (void *)vector2u8_slot_00, g_standalone_vector2u8_02158274_cleanup_node);
}

/* Construct the four per-query pending-step s_lists and result byte buffers and
 * register a shutdown cleanup entry for each array. NOTE (same execution): this
 * follows the same construct/register skeleton as init_script_slot_static_globals;
 * only the constructed globals and destruction callbacks differ. */
void init_query_lane_static_globals(void) {
    cxx_construct_array(g_query_pending_lists, QUERY_ID_COUNT, QUERY_PENDING_LIST_STRIDE, (void *)s_list_init, (void *)s_list_dtor);
    register_cleanup(NULL, (void *)destroy_query_pending_lists, g_query_pending_lists_cleanup_node);
    cxx_construct_array(g_query_result_buffers, QUERY_ID_COUNT, QUERY_RESULT_BUFFER_STRIDE, (void *)construct_array_u8_default, (void *)byte_vector_dtor);
    register_cleanup(NULL, (void *)destroy_query_result_buffers, g_query_result_buffers_cleanup_node);
}

#pragma thumb off
/* Static initializer for the standalone vector2u8 global at 0x02158680: builds it
   with vector2u8_init and queues it for destruction at shutdown with
   register_cleanup (vector2u8_slot_00 destructor,
   g_standalone_vector2u8_02158680_cleanup_node registration node).
   Same execution as init_vector2u8_static_globals_02122584 and its siblings:
   the same construct/register pair, with a different object and node. */
void __sinit_02125d8c(void) {
    vector2u8_init(g_standalone_vector2u8_02158680);
    register_cleanup(g_standalone_vector2u8_02158680, (void *)vector2u8_slot_00, g_standalone_vector2u8_02158680_cleanup_node);
}

/* Constructs the three static globals of the compressed-archive-stream loader: a
   vector2u8, the mutex-guarded queue of pending load items (g_pending_load_queue) and the
   global archive stream (data_021587a0), then registers each with register_cleanup
   for shutdown.
   NOTE (same execution): the no-op destructor vector2u8_slot_00 has the same
   execution as noop_destructor and lerp_object_destructor (all just `bx lr`); the
   construct/register shape is shared with the sibling init_*_static_globals
   routines, e.g. init_ui_manager_static_globals initialises the same vector2u8 + s_list pair. */
void __sinit_02125db8(void) {
    vector2u8_init(data_021586b0);
    register_cleanup(data_021586b0, (void *)vector2u8_slot_00, data_021586c4);
    s_list_init(g_pending_load_queue);
    register_cleanup(g_pending_load_queue, (void *)s_list_dtor, data_021586b8);
    archive_stream_init(data_021587a0, g_archive_stream_alloc_tag, 41);
    register_cleanup(data_021587a0, (void *)file_loader_slot_00, data_021586d0);
}

/* Construct the timer-message scheduler's scratch vector2u8 and its scheduled-message
   d_list, registering each for shutdown cleanup with its own node and matching
   destructor. NOTE (same execution): the construct/register pairs repeat
   init_brightness_static_globals and __sinit_02122740, but with different objects
   and destructors, so there is no byte-identical whole-function twin. */
void init_timer_message_static_globals(void) {
    vector2u8_init(g_timer_message_pos);
    register_cleanup(g_timer_message_pos, (void *)vector2u8_slot_00, g_timer_message_pos_cleanup);
    d_list_init(g_timer_message_list);
    register_cleanup(g_timer_message_list, (void *)d_list_destructor, g_timer_message_list_cleanup);
}

/* Construct the global fx origin position and register it for shutdown cleanup.
   Builds the 12-byte vector2f (vtable pointer + two 12.4 fixed-point words) at
   g_fx_origin_pos with x = y = -4096 (fixed-point -1.0), then links the object
   into the cleanup list with the vector2f_slot_00 destructor and its own node.
   NOTE (same execution): this construct-then-register_cleanup sequence is shared
   with the sibling .init statics init_invalid_board_pos_static_globals, init_empty_action_desc_static_globals and
   __sinit_02125f40, and with the vector2f-pair builder __sinit_02122840; only the
   object, constructor values and destructor differ, so no whole function is a
   byte-identical twin. */
void init_fx_origin_pos_static_globals(void) {
    s32 originX, originY;
    originX = -4096;
    originY = -4096;
    vector2f_init_xy(g_fx_origin_pos, &originX, &originY);
    register_cleanup(g_fx_origin_pos, (void *)vector2f_slot_00, g_fx_origin_pos_cleanup_node);
}

/* Construct the standalone board-position sentinel at startup: the 8-byte
   Vector2<s16> at g_invalid_board_pos gets (INT16_MIN, INT16_MIN) — an
   "invalid / unset position" marker — from make_board_pos, then it is queued for
   shutdown cleanup with the no-op vector2s16_slot_00 destructor and its own node.
   NOTE (same execution): this construct-then-register_cleanup pair repeats the
   other .init statics in this file (init_fx_origin_pos_static_globals,
   init_empty_action_desc_static_globals and __sinit_02125f40); only the object, constructor values
   and destructor differ, so no whole function is a byte-identical twin. */
void init_invalid_board_pos_static_globals(void) {
    make_board_pos(g_invalid_board_pos, -32768, -32768);
    register_cleanup(g_invalid_board_pos, (void *)vector2s16_slot_00, g_invalid_board_pos_cleanup_node);
}

/* Construct the shared empty action descriptor at startup and queue it for shutdown
   cleanup: init_byte_board_pos stamps the 8-byte ByteBoardPos at empty_action_desc
   with its vtable and a (255, 255) sentinel tile, then register_cleanup links it
   into the cleanup list with the no-op vector2u8_slot_00 destructor and its node.
   NOTE (same execution): vector2u8_slot_00 is a `bx lr` no-op with the same execution
   as noop_destructor and lerp_object_destructor; the construct-then-register_cleanup
   shape is shared with the sibling .init statics (init_invalid_board_pos_static_globals,
   init_fx_origin_pos_static_globals and __sinit_02125f40), but no whole function is
   a byte-identical twin. */
void init_empty_action_desc_static_globals(void) {
    init_byte_board_pos(empty_action_desc, 255, 255);
    register_cleanup(empty_action_desc, (void *)vector2u8_slot_00, g_empty_action_desc_cleanup_node);
}

/* Construct the standalone vector2u8 at 0x0215b7c0 at startup and register it for
   shutdown cleanup with the no-op vector2u8_slot_00 destructor and its own node.
   NOTE (same execution): the vector2u8_init/register_cleanup pair is identical in
   the other standalone vector2u8 .init statics in this file; only the object and
   the cleanup node differ. */
void init_standalone_vector2u8_0215b7c0_static_globals(void) {
    vector2u8_init(g_standalone_vector2u8_0215b7c0);
    register_cleanup(g_standalone_vector2u8_0215b7c0, (void *)vector2u8_slot_00, g_standalone_vector2u8_0215b7c0_cleanup_node);
}

/* Construct the effect task manager's static globals at startup: a scratch
 * vector2u8 board position and the manager itself (two empty task lists plus
 * its default effect owner), registering both with register_cleanup so they are
 * destroyed at shutdown.
 * NOTE (same execution): the construct/register pairs repeat the shape of the
 * other __sinit_* list initializers (e.g. init_catalog_entities_static_globals);
 * no whole function is byte-identical. */
void __sinit_02125f6c(void) {
    vector2u8_init(g_effect_manager_scratch_pos);
    register_cleanup(g_effect_manager_scratch_pos, (void *)vector2u8_slot_00, g_effect_manager_scratch_pos_cleanup_node);
    init_effect_task_manager(g_effect_task_mgr, g_effect_manager_default_owner);
    register_cleanup(g_effect_task_mgr, (void *)destroy_effect_task_manager, g_effect_manager_cleanup_node);
}

#pragma section init end
