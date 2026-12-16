/* 16 functions from 0x020ABEA4 to 0x020ACCFC (main), found by ds-decomp. */
/* Camera/analog-input rotation handling: smooth d-pad-driven angle changes,
 * direction snapping tables and the camera control object's creation. */
#include "common.h"
#pragma cplusplus on
class VtblACA70 {
public:
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off

struct Point2D {
    void *vtable;
    s16 x;
    s16 y;
};
void camera_snap_angle_0(s8 *);
void camera_snap_angle_1(s8 *);
void camera_snap_angle_2(s8 *);
void camera_snap_angle_3(s8 *);
void camera_snap_angle_4(s8 *);
void camera_snap_angle_5(s8 *);
void camera_snap_angle_6(s8 *);
void camera_snap_angle_7(s8 *);
void point2d_init(void *);
extern M2C_UNK gp_field_state;
extern s8 g_camera_angle_x, g_camera_angle_y;

/* Ramps g_camera_state's signed d-pad angles toward the held direction (up/down
 * drives the Y angle, left/right the X), halving them when no direction is held,
 * then clamps each axis to the magnitude of the other so the view stays in a
 * cone. With no directional input it falls back to camera mode 4. The X and Y
 * ramp blocks have the same execution shape: only the angle byte and button
 * bits differ. */
void camera_update_dpad_rotation(void) {
    void camera_set_mode(s32);
    s32 camera_direction_input_pending(void);
    s32 abs_i32(s32);
    extern u16 g_pad_buttons;
    extern u8 g_camera_state[];
    s32 absAngleY;
    s32 absAngleX;
    s8 angleX;
    s8 angleY;
    u16 padButtons;

    if (camera_direction_input_pending() == 0) {
        camera_set_mode(4);
        return;
    }
    padButtons = g_pad_buttons;
    if (padButtons & PAD_BUTTON_UP) {
        s8 angle = *(s8 *)&g_camera_state[CAMERA_ANGLE_Y];
        if (angle > 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = -angle;
        } else if (angle == 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = -1;
        } else if (angle > -CAMERA_ANGLE_LIMIT) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = angle * 2;
        }
    } else if (padButtons & PAD_BUTTON_DOWN) {
        s8 angle = *(s8 *)&g_camera_state[CAMERA_ANGLE_Y];
        if (angle < 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = -angle;
        } else if (angle == 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = 1;
        } else if (angle < CAMERA_ANGLE_LIMIT) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = angle * 2;
        }
    } else if (!(padButtons & PAD_DIR_Y_MASK)) {
        s8 angle = *(s8 *)&g_camera_state[CAMERA_ANGLE_Y];
        if (angle == -1) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = 0;
        } else {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = angle / 2;
        }
    }

    if (padButtons & PAD_BUTTON_LEFT) {
        s8 angle = *(s8 *)&g_camera_state[CAMERA_ANGLE_X];
        if (angle > 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = -angle;
        } else if (angle == 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = -1;
        } else if (angle > -CAMERA_ANGLE_LIMIT) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = angle * 2;
        }
    } else if (padButtons & PAD_BUTTON_RIGHT) {
        s8 angle = *(s8 *)&g_camera_state[CAMERA_ANGLE_X];
        if (angle < 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = -angle;
        } else if (angle == 0) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = 1;
        } else if (angle < CAMERA_ANGLE_LIMIT) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = angle * 2;
        }
    } else if (!(padButtons & PAD_DIR_X_MASK)) {
        s8 angle = *(s8 *)&g_camera_state[CAMERA_ANGLE_X];
        if (angle == -1) {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = 0;
        } else {
            *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = angle / 2;
        }
    }

    if (padButtons & PAD_DIR_Y_MASK) {
        absAngleX = abs_i32(*(s8 *)&g_camera_state[CAMERA_ANGLE_X]);
        angleY = *(s8 *)&g_camera_state[CAMERA_ANGLE_Y];
        if (absAngleX > abs_i32(angleY)) {
            if (angleY < 0) {
                *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = -absAngleX;
            } else {
                *(s8 *)&g_camera_state[CAMERA_ANGLE_Y] = absAngleX;
            }
        }
    }

    if (!(padButtons & PAD_DIR_X_MASK)) {
        return;
    }

    absAngleY = abs_i32(*(s8 *)&g_camera_state[CAMERA_ANGLE_Y]);
    angleX = *(s8 *)&g_camera_state[CAMERA_ANGLE_X];
    if (absAngleY <= abs_i32(angleX)) {
        return;
    }
    if (angleX < 0) {
        *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = -absAngleY;
        return;
    }
    *(s8 *)&g_camera_state[CAMERA_ANGLE_X] = absAngleY;
}

/* Snaps the camera's X/Y angle offsets (g_camera_angle_x / g_camera_angle_y)
 * to the nearest allowed value for the current movement direction. The X and Y
 * direction indices come from gp_field_state fields 94/96 masked to 0..7 and
 * each select one of eight snap tables. Directions 5 and 6 use identical snap
 * tables (camera_snap_angle_5 and camera_snap_angle_6 have the same code). */
void camera_snap_axes(void) {
    struct Point2D direction;

    point2d_init(&direction);
    direction.x = M2C_FIELD(*(void **)&gp_field_state, s16 *, 94);
    direction.y = M2C_FIELD(*(void **)&gp_field_state, s16 *, 96);
    direction.x &= 7;
    switch (direction.x) {
    case 0:
        camera_snap_angle_0(&g_camera_angle_x);
        break;
    case 1:
        camera_snap_angle_1(&g_camera_angle_x);
        break;
    case 2:
        camera_snap_angle_2(&g_camera_angle_x);
        break;
    case 3:
        camera_snap_angle_3(&g_camera_angle_x);
        break;
    case 4:
        camera_snap_angle_4(&g_camera_angle_x);
        break;
    case 5:
        camera_snap_angle_5(&g_camera_angle_x);
        break;
    case 6:
        camera_snap_angle_6(&g_camera_angle_x);
        break;
    case 7:
        camera_snap_angle_7(&g_camera_angle_x);
        break;
    }
    direction.y &= 7;
    switch (direction.y) {
    case 0:
        camera_snap_angle_0(&g_camera_angle_y);
        return;
    case 1:
        camera_snap_angle_1(&g_camera_angle_y);
        return;
    case 2:
        camera_snap_angle_2(&g_camera_angle_y);
        return;
    case 3:
        camera_snap_angle_3(&g_camera_angle_y);
        return;
    case 4:
        camera_snap_angle_4(&g_camera_angle_y);
        return;
    case 5:
        camera_snap_angle_5(&g_camera_angle_y);
        return;
    case 6:
        camera_snap_angle_6(&g_camera_angle_y);
        return;
    case 7:
        camera_snap_angle_7(&g_camera_angle_y);
        return;
    }
}

/* Returns nonzero when camera control is in the settled (cursor-track) mode. */
s32 camera_mode_is_settled(void) {
    extern s8 g_camera_ctrl;
    if (*(s32 *)((&g_camera_ctrl) + CAMERA_CTRL_MODE) == CAMERA_MODE_CURSOR_TRACK) {
        return 1;
    }
    return 0;
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 0: negatives fold toward -8/-4/0 and positives toward
 * +4/+8, while the anchor values -15/-14/-3/5/6 are left unchanged.  One of
 * the eight sibling camera_snap_angle_N direction tables; it has no byte-identical
 * twin, though it is closest to camera_snap_angle_7 (cases -2/-1/0/2/4 differ). */
void camera_snap_angle_0(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -14:
        break;
    case -8:
        *angle = -4;
        break;
    case -3:
        break;
    case -2:
        *angle = 0;
        break;
    case -1:
        *angle = 0;
        break;
    case 1:
        *angle = 0;
        break;
    case 2:
        *angle = 0;
        break;
    case 5:
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 1: negatives fold toward -8/-4/-1, positives toward +4/+8,
 * while the anchor values -15/4/6 are left unchanged. One of the eight sibling
 * camera_snap_angle_N direction tables; it has no byte-identical twin, though it
 * is closest to camera_snap_angle_2 (differs only in cases 1, 2 and 4). */
void camera_snap_angle_1(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -8:
        *angle = -4;
        break;
    case -2:
        *angle = -1;
        break;
    case -1:
        *angle = -1;
        break;
    case 0:
        *angle = -1;
        break;
    case 1:
        *angle = 4;
        break;
    case 2:
        *angle = 4;
        break;
    case 4:
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 2: negatives fold toward -8/-4/-1, positives toward +2/+4/+8,
 * while the anchor values -15/2/6 are left unchanged. One of the eight sibling
 * camera_snap_angle_N direction tables; it has no byte-identical twin, though it
 * is closest to camera_snap_angle_1 (differs only in cases 1, 2 and 4). */
void camera_snap_angle_2(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -8:
        *angle = -4;
        break;
    case -2:
        *angle = -1;
        break;
    case -1:
        *angle = -1;
        break;
    case 0:
        *angle = -1;
        break;
    case 1:
        *angle = 2;
        break;
    case 2:
        break;
    case 4:
        *angle = 2;
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 3: negatives fold toward -8/-4/-2, positives toward +2/+4/+8,
 * with the anchor values -15/2/6 left unchanged. One of the eight sibling
 * camera_snap_angle_N direction tables; it has the same execution as
 * camera_snap_angle_4 (identical switch bodies). */
void camera_snap_angle_3(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -8:
        *angle = -4;
        break;
    case -4:
        *angle = -2;
        break;
    case -1:
        *angle = -2;
        break;
    case 0:
        *angle = -2;
        break;
    case 1:
        *angle = 2;
        break;
    case 2:
        break;
    case 4:
        *angle = 2;
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (a signed camera angle offset) to the nearest allowed value for
 * movement direction 4: negatives fold toward -8/-4/-2 and positives toward
 * +2/+4/+8, with the anchor values -15/2/6 left unchanged. One of the eight
 * camera_snap_angle_N direction tables; it has the same execution as
 * camera_snap_angle_3 (identical switch bodies). */
void camera_snap_angle_4(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -8:
        *angle = -4;
        break;
    case -4:
        *angle = -2;
        break;
    case -1:
        *angle = -2;
        break;
    case 0:
        *angle = -2;
        break;
    case 1:
        *angle = 2;
        break;
    case 2:
        break;
    case 4:
        *angle = 2;
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 5: negatives fold toward -8/-4/-2, zero and small positives
 * toward +2, larger ones toward +4/+8, with the anchor values -15/2/6 unchanged.
 * One of the eight sibling camera_snap_angle_N direction tables. Same execution
 * as camera_snap_angle_6: the switch bodies are identical. */
void camera_snap_angle_5(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -8:
        *angle = -4;
        break;
    case -4:
        *angle = -2;
        break;
    case -1:
        *angle = -2;
        break;
    case 0:
        *angle = 2;
        break;
    case 1:
        *angle = 2;
        break;
    case 2:
        break;
    case 4:
        *angle = 2;
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 6: negatives fold toward -8/-4/-2, zero and small positives
 * toward +2, larger ones toward +4/+8, with the anchor values -15/2/6 unchanged.
 * One of the eight sibling camera_snap_angle_N direction tables. Same execution
 * as camera_snap_angle_5: the switch bodies are identical. */
void camera_snap_angle_6(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -8:
        *angle = -4;
        break;
    case -4:
        *angle = -2;
        break;
    case -1:
        *angle = -2;
        break;
    case 0:
        *angle = 2;
        break;
    case 1:
        *angle = 2;
        break;
    case 2:
        break;
    case 4:
        *angle = 2;
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Snaps *angle (the camera's signed angle offset) to the allowed value for
 * movement direction 7: negatives fold toward -8/-4 (and -1 toward +1), small
 * nonnegatives toward +1, larger ones toward +4/+8, with the anchor values
 * -15/-14/5/6 left unchanged. The last of the eight sibling camera_snap_angle_N
 * direction tables; it has no byte-identical twin. */
void camera_snap_angle_7(s8 *angle) {
    switch (*angle) {
    case -16:
        *angle = -8;
        break;
    case -15:
        break;
    case -14:
        break;
    case -8:
        *angle = -4;
        break;
    case -2:
        *angle = -4;
        break;
    case -1:
        *angle = 1;
        break;
    case 0:
        *angle = 1;
        break;
    case 2:
        *angle = 1;
        break;
    case 4:
        *angle = 1;
        break;
    case 5:
        break;
    case 6:
        break;
    case 8:
        *angle = 4;
        break;
    case 16:
        *angle = 8;
        break;
    }
}

/* Copies the given board position into a temporary FieldViewPoint, rounds both
 * grid coordinates down to 8-tile cells, and installs it as the field view
 * origin via field_set_origin (gp_field_state).
 * NOTE (same execution): no byte-identical twin is known; the snap/clamp tail
 * is shared with the other field-cursor writers in this file. */
void field_cursor_move_to(FieldViewPoint *boardPos) {
    void field_set_origin(s32, void *);
    void board_pos_copy(void *, void *);
    FieldViewPoint point;

    board_pos_copy(&point, boardPos);
    point.x &= FIELD_CURSOR_GRID_MASK;
    point.y &= FIELD_CURSOR_GRID_MASK;
    field_set_origin(gp_field_state, &point);
}

#pragma thumb on
/* Construct the camera/options-screen item object: base-init g_item_objects slot
 * CAMERA_OPTIONS_SCREEN_ITEM_CLASS, install the options-screen vtable and the
 * item-view activation callback, embed a user-list entry at SCREEN_ITEM_LIST_ENTRY,
 * and clear the child/list/cursor words, the special-mode dialog handle and the
 * item-view flag bytes.
 * NOTE (same execution): no byte-identical twin; the base-init + vtable-install
 * + field-clear skeleton is shared with menu_item_init, user_dialog_screen_init
 * and customize_army_menu_item_init, but the slot, vtable and embedded fields differ. */
void *camera_options_screen_item_init(void *self) {
    M2C_UNK item_object_base_init(void *, M2C_UNK, M2C_UNK);
    M2C_UNK user_list_entry_init(void *);
    extern M2C_UNK g_camera_options_screen_vtable;
    extern M2C_UNK item_view_item_activation_handler;
    s32 zeroValue;

    item_object_base_init(self, CAMERA_OPTIONS_SCREEN_ITEM_CLASS, 1);
    M2C_FIELD(self, M2C_UNK **, SCREEN_ITEM_VTABLE) = &g_camera_options_screen_vtable;
    zeroValue = 0;
    M2C_FIELD(self, s32 *, SCREEN_ITEM_CHILD) = zeroValue;
    M2C_FIELD(self, s32 *, ITEM_VIEW_ACTIVE_LIST) = zeroValue;
    M2C_FIELD(self, s32 *, SCREEN_ITEM_CURSOR) = zeroValue;
    user_list_entry_init((s8 *)self + SCREEN_ITEM_LIST_ENTRY);
    M2C_FIELD(self, s32 *, ITEM_VIEW_SPECIAL_DIALOG) = zeroValue;
    M2C_FIELD(self, s8 *, ITEM_VIEW_SPECIAL_MODE) = zeroValue;
    M2C_FIELD(self, s8 *, ITEM_VIEW_SELECTION_CHANGED) = zeroValue;
    M2C_FIELD(self, s8 *, ITEM_VIEW_PENDING_REDRAW) = zeroValue;
    M2C_FIELD(self, M2C_UNK **, SCREEN_ITEM_CALLBACK) = &item_view_item_activation_handler;
    return self;
}

/* Load the options-screen title text from "UI/Common/Options.bin" into a temporary
 * TextBuffer, install it on the item object as its deferred text effect and free
 * the temporary buffer.
 * NOTE (same execution): this load/install/free sequence is byte-identical to
 * user_stats_screen_slot_06 and user_campaign_briefing_slot_06; only the path differs. */
void user_options_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_options_text_path;
    TextBuffer titleText;

    text_load_from_string((M2C_UNK *)&titleText, &g_options_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}

#pragma cplusplus on
/* Get the camera/options screen singleton, creating it through camera_options_screen_item_init
 * (vtable g_camera_options_screen_vtable, "UI/Common/Options.bin") and refreshing it through
 * item_view_set_mode when it already exists. Then walk up to four levels of m3()
 * children of both the parent and the new screen, emitting tree comparisons.
 * get_or_create_dialog_screen has the same execution shape with a different screen class. */
extern "C" void *camera_options_screen_create(void *parent) {
    void *effect_alloc(int, void *, int);
    void *camera_options_screen_item_init(void *);
    void item_view_set_mode(void *);
    int menu_tree_compare(void *, void *, int, int);
    int menu_tree_link_tail(void *, void *, int);
    extern M2C_UNK data_0214bccc;
    extern M2C_UNK data_02157fbc;
    void *src_child, *src_grandchild, *src_leaf;
    void *child, *grandchild, *leaf, *leaf_child, *screen;

    screen = M2C_FIELD(&data_02157fbc, void **, 4);
    if (!screen) {
        screen = effect_alloc(144, &data_0214bccc, 52);
        if (screen)
            screen = camera_options_screen_item_init(screen);
    } else {
        item_view_set_mode(screen);
    }
    if (parent) {
        M2C_FIELD(screen, void **, 60) = ((VtblACA70 *)parent)->m3();
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, 16) == 0, 0);
    if (((VtblACA70 *)screen)->m3()) {
        if (parent) {
            src_child = ((VtblACA70 *)parent)->m3();
            child = ((VtblACA70 *)screen)->m3();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, 16) == 0, 0);
            if (((VtblACA70 *)child)->m3()) {
                if (src_child) {
                    src_grandchild = ((VtblACA70 *)src_child)->m3();
                    grandchild = ((VtblACA70 *)child)->m3();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, 16) == 0, 0);
                    if (((VtblACA70 *)grandchild)->m3()) {
                        if (src_grandchild) {
                            src_leaf = ((VtblACA70 *)src_grandchild)->m3();
                            leaf = ((VtblACA70 *)grandchild)->m3();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                            if (((VtblACA70 *)leaf)->m3()) {
                                if (src_leaf) {
                                    leaf_child = ((VtblACA70 *)leaf)->m3();
                                    menu_tree_link_tail(leaf_child, ((VtblACA70 *)src_leaf)->m3(), 0);
                                } else {
                                    menu_tree_link_tail(((VtblACA70 *)leaf)->m3(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((VtblACA70 *)grandchild)->m3();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                            if (((VtblACA70 *)leaf)->m3()) {
                                menu_tree_link_tail(((VtblACA70 *)leaf)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((VtblACA70 *)child)->m3();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, 16) == 0, 0);
                    if (((VtblACA70 *)grandchild)->m3()) {
                        leaf = ((VtblACA70 *)grandchild)->m3();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                        if (((VtblACA70 *)leaf)->m3()) {
                            menu_tree_link_tail(((VtblACA70 *)leaf)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((VtblACA70 *)screen)->m3();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, 16) == 0, 0);
            if (((VtblACA70 *)child)->m3()) {
                grandchild = ((VtblACA70 *)child)->m3();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, 16) == 0, 0);
                if (((VtblACA70 *)grandchild)->m3()) {
                    leaf = ((VtblACA70 *)grandchild)->m3();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, 16) == 0, 0);
                    if (((VtblACA70 *)leaf)->m3()) {
                        menu_tree_link_tail(((VtblACA70 *)leaf)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off
/* Vtable slot 03 of Battles::User::AchievementsTopScreen (the same address is
 * reused by 28 class/slot entries, among them CameraState::GetFlag): a constant
 * getter that always reports the default flag value 0.
 * NOTE (same execution): byte-identical to every vtable slot that just returns 0,
 * e.g. campaign_mission1_cargo_pods_act1_slot_05; all compile to
 * `mov r0, #0; bx lr`. */
s32 user_achievements_top_screen_slot_03(void) {
    return 0;
}
