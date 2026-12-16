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

#pragma thumb on

void user_profile_select_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK);
    extern M2C_UNK g_user_profile_select_text_path;
    TextBuffer titleText;

    /* Load the "UI\\FE\\ProfileSelect.bin" title into a stack buffer, install it on
     * the item object, then free the buffer. NOTE (same execution): the title-install
     * slot_06 hooks of the other user screens run this identical body with their own
     * path strings (e.g. user_cheat_keyboard_screen_slot_06, user_score_screen_slot_06). */
    text_load_from_string((M2C_UNK *)&titleText, &g_user_profile_select_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK)&titleText);
}
/* Non-deleting destructor (vtable slot 0) for the user-profile-select screen item:
 * restore the slot vtable, release and clear the cached entry array at +76, then run
 * the shared item-object base cleanup and return the object. NOTE (same execution):
 * user_profile_select_item_destroy uses the same restore / free / clear prefix but
 * calls item_screen_base_cleanup and frees the screen itself afterwards. */
void *user_profile_select_slot_00(void *screen) {
    extern M2C_UNK g_user_profile_select_vtable;
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_profile_select_vtable;
    effect_free(M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ENTRIES));
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ENTRIES) = 0;
    item_object_base_cleanup(screen);
    return screen;
}

void *user_profile_select_item_destroy(void *screen) {
    M2C_UNK item_screen_base_cleanup(s32);
    extern M2C_UNK g_user_profile_select_vtable;

    /* Deleting destructor (vtable slot 1) for the user-profile-select screen item:
     * restore the slot vtable, release and clear the cached per-slot entry array,
     * run the shared item-object cleanup, then free the screen itself.
     * NOTE (same execution): user_profile_select_slot_00 performs this exact teardown
     * without the trailing effect_free(screen). */
    M2C_FIELD(screen, M2C_UNK **, 0) = &g_user_profile_select_vtable;
    effect_free(M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ENTRIES));
    M2C_FIELD(screen, s32 *, USER_PROFILE_SELECT_ENTRIES) = 0;
    item_screen_base_cleanup((s32)screen);
    effect_free((s32)screen);
    return screen;
}
