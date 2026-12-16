/* 20 functions from 0x020C1088 to 0x020C1F68 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct VtblC1088 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual struct VtblC1088 *m3();
};
struct ObjC1088 {
    unsigned char pad[124];
    int unk7C;
};
#pragma cplusplus off

#pragma thumb on

/* Construct the freshly allocated user-profile-select screen item object: install
   the slot dispatch vtable and activation callback, create the menu child, then
   allocate and zero the per-slot entry records.
   NOTE (same execution): the setup mirrors the menu-child initializers
   main_menu_node_init, movie_screen_item_init and customize_army_menu_item_init, but this one additionally
   allocates and clears the entry array, so none has identical execution.
   Assigning allocTag after the callback store keeps MWCC's r4/r5 allocation
   identical to the target. */
#pragma opt_propagation off
#pragma opt_local_regs off
/* Construct the freshly allocated user-profile-select screen item object: install
   the slot dispatch vtable and activation callback, create the menu child, then
   allocate and zero the per-slot entry records.
   NOTE (same execution): the setup mirrors the menu-child initializers
   main_menu_node_init, movie_screen_item_init and customize_army_menu_item_init, but this one additionally
   allocates and clears the entry array, so none has identical execution.
   Assigning allocTag after the callback store keeps MWCC's r4/r5 allocation
   identical to the target. */
void *user_profile_select_item_construct(void *screen) {
    s32 effect_alloc(s32, void *, s32);
    s32 settings_slot_count(void);
    s32 get_or_create_menu_child(s32);
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK mem_fill_bytes(void *, M2C_UNK, s32);
    extern M2C_UNK g_user_profile_select_vtable;
    extern void *g_user_profile_select_alloc_tag;
    extern M2C_UNK user_profile_select_item_event_handler;
    void *allocTag;
    s32 count;
    item_object_base_init(screen, USER_PROFILE_SELECT_SCREEN_ITEM_ID, 1);
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_profile_select_vtable;
    M2C_FIELD(screen, s32 *, MENU_NODE_CHILD) = 0;
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_SYNC_ITEM) = 0;
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_INACTIVE_ITEM) = 0;
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ACTIVATE_ITEM) = 0;
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ENTRIES) = 0;
    M2C_FIELD(screen, s8 *, USER_PROFILE_SELECT_CONFIRMED) = 0;
    M2C_FIELD(screen, s8 *, USER_PROFILE_SELECT_CHANGED) = 0;
    M2C_FIELD(screen, s32 *, MENU_NODE_CHILD) = get_or_create_menu_child(0);
    M2C_FIELD(screen, M2C_UNK **, 56) = &user_profile_select_item_event_handler;
    allocTag = &g_user_profile_select_alloc_tag;
    count = settings_slot_count();
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ENTRIES) = effect_alloc(count * 8, allocTag, 44);
    count = settings_slot_count() << 3;
    mem_fill_bytes(M2C_FIELD(screen, void **, USER_PROFILE_SELECT_ENTRIES), 0, count);
    M2C_FIELD(screen, s32 *, 80) = 0;
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_DIALOG_HANDLE) = 0;
    return screen;
}
