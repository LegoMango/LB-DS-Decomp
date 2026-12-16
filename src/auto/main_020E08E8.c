/* 31 functions from 0x020E08E8 to 0x020E1880 (main), found by ds-decomp. */
#include "common.h"

#pragma cplusplus on
struct VtblE08E8 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual s32 m12(s32);
};
#pragma cplusplus off

#pragma thumb on

/* Hides the icons of item-list entries scrolled out of view, then redraws each visible
 * entry's icon and per-slot tag when its collection membership changed.  No other
 * function has the same execution: the user-screen setup routines share the hide-slot
 * sequence but rebuild the whole list rather than only refreshing these slots. */
void item_slot_list_refresh(void *draw_ctx, void *list) {
    void *get_item_catalog_object(void *);
    s32 collection_contains_item(void *, void *, u32);
    void catalog_icon_draw_at_slot(void *, u32, u16);
    extern void *g_collection_manager;
    u32 i;
    u8 index;
    u32 count;
    void *item;
    void *catalog_item;
    void *widget;
    void *slot_node;
    u32 icon_tag;
    u16 item_id;
    s32 should_hide;

    for (i = 0; i < (u8)M2C_FIELD(list, volatile u32 *, ITEM_LIST_ITEM_COUNT); i++) {
        s32 first_visible = M2C_FIELD(list, s8 *, ITEM_LIST_FIRST_VISIBLE);
        if (i >= (u32)first_visible && i < (u32)(first_visible + M2C_FIELD(M2C_FIELD(list, void **, ITEM_LIST_WIDGET), u8 *, ITEM_LIST_SLOT_COUNT))) {
            continue;
        }
        index = (u8)i;
        item = (index != USER_LIST_NONE && index < (u8)M2C_FIELD(list, volatile u32 *, ITEM_LIST_ITEM_COUNT)) ? ((void **)M2C_FIELD(list, void **, ITEM_LIST_ITEMS))[index] : NULL;
        if (item != NULL && M2C_FIELD(item, void **, ITEM_ENTRY_OBJECT) != NULL) {
            slot_node = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, ITEM_ENTRY_WIDGET_GROUP), void **, 0), void **, 0);
            M2C_FIELD(M2C_FIELD(slot_node, void **, ITEM_SLOT_WIDGET), u16 *, ITEM_SLOT_WIDGET_TAG) = ITEM_SLOT_HIDDEN_TAG;
            widget = M2C_FIELD(slot_node, void **, ITEM_SLOT_WIDGET);
            if (widget != NULL) {
                *(u8 *)widget |= WIDGET_FLAG_DIRTY;
            }
        }
    }

    for (i = 0; i < M2C_FIELD(M2C_FIELD(list, void **, ITEM_LIST_WIDGET), u8 *, ITEM_LIST_SLOT_COUNT); i++) {
        index = (u8)(i + M2C_FIELD(list, s8 *, ITEM_LIST_FIRST_VISIBLE));
        count = (u8)M2C_FIELD(list, u32 *, ITEM_LIST_ITEM_COUNT);
        if (index >= count) {
            break;
        }
        item = (index != USER_LIST_NONE && index < count) ? ((void **)M2C_FIELD(list, void **, ITEM_LIST_ITEMS))[index] : NULL;
        if (item != NULL) {
            catalog_item = M2C_FIELD(item, void **, ITEM_ENTRY_OBJECT);
            if (catalog_item != NULL) {
                u8 kind;
                slot_node = M2C_FIELD(M2C_FIELD(M2C_FIELD(item, void **, ITEM_ENTRY_WIDGET_GROUP), void **, 0), void **, 0);
                icon_tag = i + ITEM_SLOT_TAG_BASE;
                should_hide = 0;
                kind = M2C_FIELD(M2C_FIELD(catalog_item, void **, CATALOG_ITEM_INFO), u8 *, CATALOG_ITEM_KIND);
                if (kind == 6 || kind == 11) {
                    item_id = M2C_FIELD(M2C_FIELD(get_item_catalog_object(catalog_item), void **, CATALOG_INFO), u16 *, CATALOG_ID);
                    should_hide = (collection_contains_item(g_collection_manager, catalog_item, 0) == 0);
                } else {
                    item_id = M2C_FIELD(M2C_FIELD(catalog_item, void **, CATALOG_INFO), u16 *, CATALOG_ID);
                    if (collection_contains_item(g_collection_manager, catalog_item, 0) == 0) {
                        should_hide = 1;
                    }
                }
                if (should_hide != 0) {
                    M2C_FIELD(M2C_FIELD(slot_node, void **, ITEM_SLOT_WIDGET), u16 *, ITEM_SLOT_WIDGET_TAG) = ITEM_SLOT_HIDDEN_TAG;
                    widget = M2C_FIELD(slot_node, void **, ITEM_SLOT_WIDGET);
                    if (widget != NULL) {
                        *(u8 *)widget |= WIDGET_FLAG_DIRTY;
                    }
                } else {
                    widget = M2C_FIELD(slot_node, void **, ITEM_SLOT_WIDGET);
                    if (icon_tag != M2C_FIELD(widget, u16 *, ITEM_SLOT_WIDGET_TAG)) {
                        M2C_FIELD(widget, u16 *, ITEM_SLOT_WIDGET_TAG) = icon_tag;
                        widget = M2C_FIELD(slot_node, void **, ITEM_SLOT_WIDGET);
                        if (widget != NULL) {
                            *(u8 *)widget |= WIDGET_FLAG_DIRTY;
                        }
                        catalog_icon_draw_at_slot(draw_ctx, item_id, i);
                    }
                }
            }
        }
    }
}

/* Clears the primary menu-tree focus transfer: drops its source/destination nodes
 * and the completion callback with its argument.
 * NOTE (same execution): menu_tree_transfer_clear_secondary is the secondary-tree
 * twin (same store sequence on +24/+28); there is no byte-identical twin. */
void menu_tree_transfer_clear_primary(void) {
    extern M2C_UNK g_menu_tree_transfer_nodes;

    M2C_FIELD(&g_menu_tree_transfer_nodes, s32 *, MENU_XFER_SRC_PRIMARY) = 0;
    M2C_FIELD(&g_menu_tree_transfer_nodes, s32 *, MENU_XFER_DST_PRIMARY) = 0;
    M2C_FIELD(&g_menu_tree_transfer_nodes, s32 *, MENU_XFER_COMPLETE_CB) = 0;
    M2C_FIELD(&g_menu_tree_transfer_nodes, s32 *, MENU_XFER_COMPLETE_ARG) = 0;
}

void menu_tree_transfer_clear_secondary(void) {
    extern M2C_UNK g_menu_tree_transfer_nodes;

    /* Drops the secondary menu-tree focus transfer's source and destination nodes.
     * NOTE (same execution): menu_tree_transfer_clear_primary zeroes the primary
     * tree's node slots and completion callback with the same store sequence;
     * only the slots differ. */
    M2C_FIELD(&g_menu_tree_transfer_nodes, s32 *, MENU_XFER_SRC_SECONDARY) = 0;
    M2C_FIELD(&g_menu_tree_transfer_nodes, s32 *, MENU_XFER_DST_SECONDARY) = 0;
}

#pragma cplusplus on
extern "C" s32 menu_tree_node_activate(void *, s32);
extern "C" void func_020e0a70(void *destNode) {
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK g_menu_tree_transfer_nodes;
    extern u8 g_menu_tree_transfer_lock;
    void *sourceNode;
    u32 *sourceFlags;

    /* Rewinds a primary-tree focus transfer to the wait phase when the destination
     * widget was still busy: releases the source node, clears the destination's
     * transfer bit and re-arms the node so it gets another chance to settle.
     * NOTE (same execution): func_020e0b18 is the secondary-tree twin, with the
     * identical control flow on the +24/+28 nodes and state word +4. */
    M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, MENU_XFER_DELAY_PRIMARY) = 2;
    g_menu_tree_transfer_state = MENU_XFER_STATE_WAIT;
    if (destNode == M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY)) {
        sourceNode = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY);
        if (sourceNode != NULL) {
            sourceFlags = (u32 *)M2C_FIELD(sourceNode, void **, MENU_NODE_STATE_FLAGS);
            if (sourceFlags != NULL) {
                if (((u32)(*(u8 *)sourceFlags << 31) >> 31) != 0) {
                    if (((VtblE08E8 *)sourceNode)->m12(0) == 0)
                        goto lbl_skip;
                }
                *(u8 *)M2C_FIELD(sourceNode, void **, MENU_NODE_STATE_FLAGS) &= ~MENU_NODE_STATE_FLAG_0;
                *(u8 *)M2C_FIELD(sourceNode, void **, MENU_NODE_STATE_FLAGS) |= MENU_NODE_STATE_FLAG_5;
            }
            M2C_FIELD(sourceNode, u8 *, MENU_NODE_STATE_A) = 0;
            M2C_FIELD(sourceNode, u8 *, MENU_NODE_STATE_B) = 0;
        lbl_skip:
            if (M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY), void **, MENU_NODE_STATE_FLAGS) != NULL)
                *(u8 *)M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY), void **, MENU_NODE_STATE_FLAGS) |= MENU_NODE_STATE_FLAG_2;
            M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) = NULL;
        }
        if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) != NULL) {
            if (M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY), void **, MENU_NODE_STATE_FLAGS) != NULL)
                *(u8 *)M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY), void **, MENU_NODE_STATE_FLAGS) &= ~MENU_NODE_STATE_FLAG_2;
            if (menu_tree_node_activate(destNode, 1) == 0 && g_menu_tree_transfer_lock == 0)
                g_menu_tree_transfer_state = MENU_XFER_STATE_SETTLE;
        }
    }
}

#pragma cplusplus on
extern "C" s32 menu_tree_node_activate(void *, s32);
/* Secondary-tree twin of func_020e0a70: when a focus transfer's destination
 * (g_menu_tree_transfer_nodes +28) is the node that just settled, mark the
 * transfer as settling, clear the source node's busy flag, set its dirty flag,
 * reset its state bytes and hand the destination node to menu_tree_node_activate.
 * NOTE (same execution): func_020e0a70 drives the primary tree (+8/+16, state
 * word +0) with the identical control flow; only the slots differ. */
extern "C" void func_020e0b18(void *dest) {
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK g_menu_tree_transfer_nodes;
    void *source;
    u32 *sourceFlags;
    M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 0) = 2;
    M2C_FIELD(&g_menu_tree_transfer_state, s32 *, MENU_XFER_STATE_SECONDARY) = MENU_XFER_SETTLE;
    if (dest == M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY)) {
        source = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY);
        if (source != NULL) {
            sourceFlags = (u32 *)M2C_FIELD(source, void **, MENU_NODE_STATE_FLAGS);
            if (sourceFlags != NULL) {
                if (((u32)(*(u8 *)sourceFlags << 31) >> 31) != 0) {
                    if (((VtblE08E8 *)source)->m12(0) == 0)
                        goto lbl_skip;
                }
                *(u8 *)M2C_FIELD(source, void **, MENU_NODE_STATE_FLAGS) &= ~MENU_NODE_STATE_BUSY;
                *(u8 *)M2C_FIELD(source, void **, MENU_NODE_STATE_FLAGS) |= MENU_NODE_STATE_DIRTY;
            }
            M2C_FIELD(source, u8 *, MENU_NODE_STATE_A) = 0;
            M2C_FIELD(source, u8 *, MENU_NODE_STATE_B) = 0;
        lbl_skip:
            if (M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY), void **, MENU_NODE_STATE_FLAGS) != NULL)
                *(u8 *)M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY), void **, MENU_NODE_STATE_FLAGS) |= MENU_NODE_STATE_FLAG_2;
            M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) = NULL;
        }
        if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) != NULL) {
            if (M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY), void **, MENU_NODE_STATE_FLAGS) != NULL)
                *(u8 *)M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY), void **, MENU_NODE_STATE_FLAGS) &= ~MENU_NODE_STATE_FLAG_2;
            menu_tree_node_activate(dest, 0);
            if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) != NULL && M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY), void **, MENU_NODE_STATE_FLAGS) != NULL)
                *(u8 *)M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY), void **, MENU_NODE_STATE_FLAGS) |= MENU_NODE_STATE_DIRTY;
        }
    }
}
#pragma cplusplus off
/* Reports whether the menu-tree focus transfers may complete: a tree with no
 * queued nodes counts as settled, otherwise its state word must be in the final
 * wait phase with its delay byte already counted down to zero.  The result is
 * stored in g_menu_tree_transfer_nodes +4 before each update tick and gates the
 * completion branch of state 4.  NOTE (same execution): the primary and
 * secondary halves are the same test on different node slots and state words,
 * and that completion branch is shared by menu_tree_transfer_update and its
 * secondary twin menu_tree_transfer_update_b. */
s8 menu_tree_transfers_settled(void) {
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK g_menu_tree_transfer_nodes;

    if ((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) == NULL) && (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) == NULL)) {
        return 1;
    }
    if ((g_menu_tree_transfer_state != MENU_XFER_STATE_WAIT) || (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, MENU_XFER_DELAY_PRIMARY) != 0)) {
        return 0;
    }
    if ((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) == NULL) && (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) == NULL)) {
        return 1;
    }
    if ((M2C_FIELD(&g_menu_tree_transfer_state, s32 *, MENU_XFER_STATE_SECONDARY) != MENU_XFER_STATE_WAIT) || (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, MENU_XFER_DELAY_SECONDARY) != 0)) {
        return 0;
    }
    return 1;
}

void item_object_clear_menu_tree_transfer(void *item) {
    extern M2C_UNK g_menu_tree_transfer_nodes;

    /* When an item object is destroyed, drop it from the menu-tree transfer it
     * belongs to: its kind byte selects the primary source/destination slots or
     * the secondary ones. NOTE (same execution): the reset helpers are also
     * called directly by screen teardown without this slot test. */
    if (M2C_FIELD(item, u8 *, ITEM_OBJECT_KIND) != 0) {
        if ((item == M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY)) || (item == M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY))) {
            menu_tree_transfer_clear_primary();
        }
    } else {
        if ((item == M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY)) || (item == M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY))) {
            menu_tree_transfer_clear_secondary();
        }
    }
}

/* Queues a focus transfer on the primary (+8/+16) menu tree: with startNow set it
 * records the source/destination and kicks the state machine, otherwise it just
 * clears the source's dirty flag and copies the selected item index to the dest.
 * NOTE (same execution): menu_tree_transfer_request_b is this function's
 * secondary-tree twin, with the same control flow on the +24/+28 nodes. */
void menu_tree_transfer_request(void *source, void *dest, s32 skipIndexCopy, s8 startNow) {
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK g_menu_tree_transfer_nodes;
    extern u8 g_menu_tree_transfer_lock;
    u8 *srcFlags;
    u8 *srcFlags2;
    u8 selectedIndex;
    void *stateFlags;

    if (g_menu_tree_transfer_lock == 0) {
        if (startNow != 0) {
            if (((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) == NULL) || (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) == source)) &&
                ((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) == NULL) || (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) != dest) ||
                 (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) == NULL) || ((u32)(g_menu_tree_transfer_state - 1) > 1U))) {
                M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_KIND_PRIMARY) = 0;
                M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_MODE_PRIMARY) = startNow;
                srcFlags = M2C_FIELD(source, u8 **, MENU_NODE_STATE_FLAGS);
                if (srcFlags != NULL) {
                    *srcFlags &= ~WIDGET_FLAG_DIRTY;
                }
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) = source;
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) = dest;
                g_menu_tree_transfer_state = 1;
            }
        } else {
            M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_KIND_PRIMARY) = 0;
            M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_MODE_PRIMARY) = startNow;
            if (source == dest) {
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) = dest;
                g_menu_tree_transfer_state = 3;
                return;
            }
            g_menu_tree_transfer_state = 1;
            if (source == NULL) {
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) = dest;
                return;
            }
            if ((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) != source) || (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) != dest)) {
                srcFlags2 = M2C_FIELD(source, u8 **, MENU_NODE_STATE_FLAGS);
                if (srcFlags2 != NULL) {
                    *srcFlags2 &= ~WIDGET_FLAG_DIRTY;
                }
                if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) == NULL) {
                    M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) = source;
                }
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_PRIMARY) = dest;
                if ((dest != NULL) && (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY) != NULL) && (skipIndexCopy == 0)) {
                    stateFlags = M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_PRIMARY), void **, MENU_NODE_STATE_FLAGS);
                    if (stateFlags != NULL) {
                        selectedIndex = M2C_FIELD(stateFlags, u8 *, 3);
                    } else {
                        selectedIndex = ITEM_VIEW_NO_ITEM;
                    }
                    M2C_FIELD(dest, s32 *, ITEM_VIEW_INDEX) = (s32)selectedIndex;
                }
            }
        }
    }
}

void menu_tree_transfer_request_b(void *source, void *dest, s8 skipIndexCopy, s32 startNow) {
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK g_menu_tree_transfer_nodes;
    extern u8 g_menu_tree_transfer_lock;
    u32 sourceDirty;
    u8 *srcFlags;
    u8 *srcFlags2;
    u8 selectedIndex;
    void *stateFlags;

    /* Queues a focus transfer on the secondary (+24/+28) menu tree: when startNow is
     * set it records the source/destination and kicks the state machine, otherwise it
     * just clears the source's dirty flag and copies the selected item index onto the
     * destination. Same execution as menu_tree_transfer_request, which drives the primary (+8/+16)
     * tree with the same control flow. */
    if (g_menu_tree_transfer_lock == 0) {
        if (source == dest) {
            srcFlags = M2C_FIELD(source, u8 **, MENU_NODE_STATE_FLAGS);
            if (srcFlags)
                sourceDirty = (u32)(*srcFlags << 26) >> 31;
            else
                sourceDirty = 1;
            if (sourceDirty)
                startNow = 1;
        }
        if (startNow != 0) {
            if (((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) == NULL) || (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) == source)) &&
                ((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) == NULL) || (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) != dest) ||
                 (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) == NULL) || ((u32)(M2C_FIELD(&g_menu_tree_transfer_state, s32 *, MENU_XFER_STATE_SECONDARY) - 1) > 1U))) {
                M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_MODE_SECONDARY) = startNow;
                srcFlags = M2C_FIELD(source, u8 **, MENU_NODE_STATE_FLAGS);
                if (srcFlags != NULL) {
                    *srcFlags &= ~WIDGET_FLAG_DIRTY;
                }
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) = source;
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) = dest;
                M2C_FIELD(&g_menu_tree_transfer_state, s32 *, MENU_XFER_STATE_SECONDARY) = 1;
            }
        } else {
            M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_MODE_SECONDARY) = startNow;
            if (source == dest) {
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_LAST_DST_SECONDARY) = dest;
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) = dest;
                M2C_FIELD(&g_menu_tree_transfer_state, s32 *, MENU_XFER_STATE_SECONDARY) = 3;
                return;
            }
            M2C_FIELD(&g_menu_tree_transfer_state, s32 *, MENU_XFER_STATE_SECONDARY) = 1;
            if (source == NULL) {
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_LAST_DST_SECONDARY) = dest;
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) = dest;
                return;
            }
            if ((M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) != source) || (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) != dest)) {
                srcFlags2 = M2C_FIELD(source, u8 **, MENU_NODE_STATE_FLAGS);
                if (srcFlags2 != NULL) {
                    *srcFlags2 &= ~WIDGET_FLAG_DIRTY;
                }
                if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) == NULL) {
                    M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) = source;
                }
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_DST_SECONDARY) = dest;
                if ((dest != NULL) && (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY) != NULL) && (skipIndexCopy == 0)) {
                    stateFlags = M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, MENU_XFER_SRC_SECONDARY), void **, MENU_NODE_STATE_FLAGS);
                    if (stateFlags != NULL) {
                        selectedIndex = M2C_FIELD(stateFlags, u8 *, 3);
                    } else {
                        selectedIndex = ITEM_VIEW_NO_ITEM;
                    }
                    M2C_FIELD(dest, s32 *, ITEM_VIEW_INDEX) = (s32)selectedIndex;
                }
            }
        }
    }
}

/* Forwards a compared pair of menu nodes into the focus-transfer queue when no
 * transfer is in flight: the secondary (+24/+28) tree when the node is expanded,
 * otherwise the primary (+8/+16) tree. NOTE (same execution):
 * menu_tree_transfer_request_checked shares this lock check and request split, but
 * issues a self-transfer with fixed flags instead of the caller's source/dest pair
 * and skip-index mode. */
void menu_tree_compare(void *source, void *dest, s32 expanded, s8 skipIndexCopy) {
    void menu_tree_transfer_request_b(void *, void *, s8, s32);
    extern u8 g_menu_tree_transfer_lock;
    if (g_menu_tree_transfer_lock == 0) {
        if (expanded != 0) {
            menu_tree_transfer_request_b(source, dest, skipIndexCopy, 0);
            return;
        }
        menu_tree_transfer_request(source, dest, (s32)skipIndexCopy, 0);
    }
}

void menu_tree_transfer_request_checked(void *node, s32 isExpanded) {
    void menu_tree_transfer_request_b(void *, void *, s8, s32);
    extern u8 g_menu_tree_transfer_lock;
    /* Refresh a menu node when no transfer is in flight: a self-transfer through
     * the secondary (+24/+28) tree when the node is expanded, otherwise through
     * the primary (+8/+16) tree. NOTE (same execution): menu_tree_compare shares
     * this lock check and request split but forwards distinct source/destination
     * nodes and the caller's mode/skip flags instead of a self-transfer. */
    if (g_menu_tree_transfer_lock == 0) {
        if (isExpanded != 0) {
            menu_tree_transfer_request_b(node, node, 0, 1);
            return;
        }
        menu_tree_transfer_request(node, node, 0, 1);
    }
}

#pragma cplusplus on
/* Advances the menu-tree focus-transfer state machine (g_menu_tree_transfer_state / g_menu_tree_transfer_nodes +8,16):
   times the transfer, releases the source widget, waits for it to settle, then fires the
   completion callback. Same execution as menu_tree_transfer_update_b, which drives the +24,+28 tree. */
extern "C" void menu_tree_transfer_update(void) {
    void brightness_fade_to_black_init(void *, s32);
    s32 brightness_fade_is_inactive(void *);
    void brightness_fade_restore_init(void *, s32);
    s32 brightness_fade_is_done(void *);
    void ui_widget_set_state(void *, s32);
    void display_object_manager_get(void);
    s32 display_object_manager_list_is_empty(void);
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK g_menu_tree_transfer_nodes, data_021510d0;
    extern void *data_02157fbc;
    void *widget;
    void *flags;
    s32 needs_update = 0, duration;
    if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8))
        switch (g_menu_tree_transfer_state) {
        case 1:
            duration = 8;
            if (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 5))
                duration = 4;
            brightness_fade_to_black_init(&data_021510d0, duration);
            g_menu_tree_transfer_state = 2;
            break;
        case 2:
            if (!brightness_fade_is_inactive(&data_021510d0))
                break;
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 16);
            if (widget && !(*(s32(**)(void *))(*(u32 *)widget + 20))(widget))
                break;
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 16);
            if (widget) {
                flags = M2C_FIELD(widget, void **, 28);
                if (flags) {
                    if (((u32)(*(u8 *)flags << 31) >> 31)) {
                        if (((VtblE08E8 *)widget)->m12(0) == 0)
                            goto skip1;
                    }
                    *(u8 *)M2C_FIELD(widget, void **, 28) &= ~1;
                    *(u8 *)M2C_FIELD(widget, void **, 28) |= 32;
                }
                M2C_FIELD(widget, u8 *, 9) = 0;
                M2C_FIELD(widget, u8 *, 10) = 0;
            skip1:
                flags = M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 16), void **, 28);
                if (flags)
                    *(u8 *)flags |= 4;
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 16) = 0;
            }
            widget = data_02157fbc;
            if (widget) {
                flags = M2C_FIELD(widget, void **, 28);
                if (flags) {
                    if (((u32)(*(u8 *)flags << 31) >> 31)) {
                        if (((VtblE08E8 *)widget)->m12(0) == 0)
                            goto skip2;
                    }
                    *(u8 *)M2C_FIELD(widget, void **, 28) &= ~1;
                    *(u8 *)M2C_FIELD(widget, void **, 28) |= 32;
                }
                M2C_FIELD(widget, u8 *, 9) = 0;
                M2C_FIELD(widget, u8 *, 10) = 0;
            skip2:;
            }
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
            if (!M2C_FIELD(widget, void **, 28))
                (*(void (**)(void *))(*(u32 *)widget + 24))(widget);
            else {
                ui_widget_set_state(widget, 2);
                widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
                if (M2C_FIELD(widget, void **, 28) && ((u32)(*(u8 *)M2C_FIELD(widget, void **, 28) << 27) >> 31) == 1 &&
                    (*(s32(**)(void *))(*(u32 *)widget + 16))(widget)) {
                    display_object_manager_get();
                    if (display_object_manager_list_is_empty())
                        needs_update = 1;
                }
            }
            g_menu_tree_transfer_state = 3;
            break;
        case 3:
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
            if (!(*(s32(**)(void *))(*(u32 *)widget + 16))(widget))
                ui_widget_set_state(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8), 2);
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
            if (M2C_FIELD(widget, void **, 28) && ((u32)(*(u8 *)M2C_FIELD(widget, void **, 28) << 27) >> 31) == 1 &&
                (*(s32(**)(void *))(*(u32 *)widget + 16))(widget)) {
                display_object_manager_get();
                if (display_object_manager_list_is_empty())
                    needs_update = 1;
            }
            break;
        case 4:
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
            if (!(*(s32(**)(void *))(*(u32 *)widget + 16))(widget))
                ui_widget_set_state(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8), 2);
            widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
            if ((*(s32(**)(void *))(*(u32 *)widget + 16))(widget)) {
                display_object_manager_get();
                if (display_object_manager_list_is_empty()) {
                    if (!M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 2)) {
                        if (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 4)) {
                            g_menu_tree_transfer_state = 5;
                            duration = 8;
                            if (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 5))
                                duration = 4;
                            brightness_fade_restore_init(&data_021510d0, duration);
                            if (!M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 3)) {
                                widget = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8);
                                if (M2C_FIELD(widget, void **, 28))
                                    *(u8 *)M2C_FIELD(widget, void **, 28) |= 4;
                            }
                            M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8) = 0;
                        }
                    } else
                        M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 2)--;
                }
            }
            break;
        }
    if (g_menu_tree_transfer_state == 5 && brightness_fade_is_done(&data_021510d0)) {
        g_menu_tree_transfer_state = 0;
        if (M2C_FIELD(&g_menu_tree_transfer_nodes, void (**)(void *), 12)) {
            M2C_FIELD(&g_menu_tree_transfer_nodes, void (**)(void *), 12)(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 20));
            M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 12) = 0;
            M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 20) = 0;
        }
    }
    if (needs_update)
        func_020e0a70(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 8));
}

#pragma cplusplus on
/* Advances the menu-tree focus-transfer state machine for the secondary tree
 * (g_menu_tree_transfer_state +4 / g_menu_tree_transfer_nodes +24,+28): times the transfer, releases the
 * source tree, waits for the new tree to settle, then fires the completion
 * callback. Same execution as menu_tree_transfer_update, which drives the
 * +8,+16 tree; cases 3 and 4 share the same settle-and-check block. */
extern "C" void menu_tree_transfer_update_b(void) {
    extern M2C_UNK g_menu_tree_transfer_nodes;
    extern s32 g_menu_tree_transfer_state;
    extern M2C_UNK data_021510e8;
    void brightness_fade_to_black_init(void *, s32);
    s32 brightness_fade_is_inactive(void *);
    void brightness_fade_restore_init(void *, s32);
    void text_overlay_refresh_for_scene_mode(void);
    void ui_widget_set_state(void *, s32);
    void display_object_manager_get(void);
    s32 display_object_manager_list_is_empty(void);
    void *tree, *flags;
    s32 duration, needs_update = 0;
    if (M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28)) {
        switch (M2C_FIELD(&g_menu_tree_transfer_state, u32 *, 4)) {
        case 1:
            duration = 8;
            if (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 1))
                duration = 4;
            brightness_fade_to_black_init(&data_021510e8, duration);
            M2C_FIELD(&g_menu_tree_transfer_state, s32 *, 4) = 2;
            break;
        case 2:
            if (!brightness_fade_is_inactive(&data_021510e8))
                break;
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 24);
            if (tree && !(*(s32(**)(void *))(*(u32 *)tree + 20))(tree))
                break;
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 24);
            if (tree) {
                flags = M2C_FIELD(tree, void **, 28);
                if (flags) {
                    if (((u32)(*(u8 *)flags << 31) >> 31)) {
                        if (((VtblE08E8 *)tree)->m12(0) == 0)
                            goto skip;
                    }
                    *(u8 *)M2C_FIELD(tree, void **, 28) &= ~1;
                    *(u8 *)M2C_FIELD(tree, void **, 28) |= 32;
                }
                M2C_FIELD(tree, u8 *, 9) = 0;
                M2C_FIELD(tree, u8 *, 10) = 0;
            skip:
                flags = M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 24), void **, 28);
                if (flags)
                    *(u8 *)flags |= 4;
                M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 24) = 0;
            }
            text_overlay_refresh_for_scene_mode();
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28);
            if (!M2C_FIELD(tree, void **, 28))
                (*(void (**)(void *))(*(u32 *)tree + 24))(tree);
            else
                ui_widget_set_state(tree, 2);
            M2C_FIELD(&g_menu_tree_transfer_state, s32 *, 4) = 3;
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28);
            flags = M2C_FIELD(tree, void **, 28);
            if (flags && ((u32)(*(u8 *)flags << 27) >> 31) == 1 && (*(s32(**)(void *))(*(u32 *)tree + 16))(tree) && (display_object_manager_get(), display_object_manager_list_is_empty()))
                needs_update = 1;
            break;
        case 3:
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28);
            if (!(*(s32(**)(void *))(*(u32 *)tree + 16))(tree))
                ui_widget_set_state(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28), 2);
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28);
            flags = M2C_FIELD(tree, void **, 28);
            if (flags && ((u32)(*(u8 *)flags << 27) >> 31) == 1 && (*(s32(**)(void *))(*(u32 *)tree + 16))(tree) && (display_object_manager_get(), display_object_manager_list_is_empty()))
                needs_update = 1;
            break;
        case 4:
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28);
            if (!(*(s32(**)(void *))(*(u32 *)tree + 16))(tree))
                ui_widget_set_state(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28), 2);
            tree = M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28);
            if ((*(s32(**)(void *))(*(u32 *)tree + 16))(tree) && (display_object_manager_get(), display_object_manager_list_is_empty())) {
                if (!M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 0)) {
                    if (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 4)) {
                        M2C_FIELD(&g_menu_tree_transfer_state, s32 *, 4) = 5;
                        duration = 8;
                        if (M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 1))
                            duration = 4;
                        brightness_fade_restore_init(&data_021510e8, duration);
                        flags = M2C_FIELD(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28), void **, 28);
                        if (flags)
                            *(u8 *)flags |= 4;
                        M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28) = 0;
                    }
                } else
                    M2C_FIELD(&g_menu_tree_transfer_nodes, u8 *, 0)--;
            }
            break;
        }
    }
    if (needs_update)
        func_020e0b18(M2C_FIELD(&g_menu_tree_transfer_nodes, void **, 28));
}
#pragma cplusplus off
/*
 * Per-frame tick for menu-tree focus transfers: record whether both transfers have
 * settled into the settled-flag byte of g_menu_tree_transfer_nodes, then advance the
 * primary and secondary transfer state machines.
 * NOTE (same execution): the two update calls are the primary/secondary twins with
 * identical control flow (menu_tree_transfer_update mirrors menu_tree_transfer_update_b);
 * no byte-identical whole-function twin of this tick exists.
 */
void menu_tree_transfers_frame_update(void) {
    s8 menu_tree_transfers_settled();
    void menu_tree_transfer_update(void);
    void menu_tree_transfer_update_b(void);
    extern M2C_UNK g_menu_tree_transfer_nodes;
    M2C_FIELD(&g_menu_tree_transfer_nodes, s8 *, MENU_XFER_SETTLED_FLAG) = menu_tree_transfers_settled();
    menu_tree_transfer_update();
    menu_tree_transfer_update_b();
}

void item_object_base_init(void *obj, s32 classId, s8 kind) {
    extern M2C_UNK g_list_item_vtable;
    extern M2C_UNK g_item_object_vtable;
    extern M2C_UNK g_item_objects;

    /* Initialize a base UI item object: install the shared item-object vtable, clear
     * its descriptor and state words, seed the flag bytes and sentinel, store the
     * constructor's kind byte, and register it in g_item_objects[classId] when the
     * class is in range. NOTE (same execution): real_time_timer_init,
     * lerp_object_init, objectives_menu_node_init, user_pause_menu_node_init,
     * init_item_screen and item_detail_view_init share this base-init skeleton and
     * add their own fields. */
    M2C_FIELD(obj, void **, ITEM_OBJECT_VTABLE) = &g_list_item_vtable;
    M2C_FIELD(obj, s32 *, 4) = 0;
    M2C_FIELD(obj, void **, ITEM_OBJECT_VTABLE) = &g_item_object_vtable;
    M2C_FIELD(obj, s8 *, ITEM_OBJECT_KIND) = kind;
    M2C_FIELD(obj, s32 *, 52) = 0;
    M2C_FIELD(obj, s32 *, ITEM_OBJECT_DESC) = 0;
    M2C_FIELD(obj, s32 *, 20) = 0;
    M2C_FIELD(obj, s32 *, 24) = 255;
    M2C_FIELD(obj, s32 *, 56) = 0;
    M2C_FIELD(obj, s8 *, ITEM_OBJECT_FLAGS + 0) = 0;
    M2C_FIELD(obj, s8 *, ITEM_OBJECT_FLAGS + 1) = 0;
    M2C_FIELD(obj, s8 *, ITEM_OBJECT_FLAGS + 2) = 0;
    M2C_FIELD(obj, s8 *, ITEM_OBJECT_FLAGS + 3) = 0;
    M2C_FIELD(obj, s32 *, 40) = 0;
    M2C_FIELD(obj, s32 *, 44) = 0;
    M2C_FIELD(obj, s32 *, 12) = 0;
    M2C_FIELD(obj, s16 *, 34) = 255;
    if (classId < ARMY_ITEM_COUNT) {
        ((void **)&g_item_objects)[classId] = obj;
    }
}

void *user_screen_type_slot_00(void *item) {
    M2C_UNK deferred_refresh_tree_clear(s32);
    M2C_UNK item_object_clear(void *);
    extern M2C_UNK g_item_object_vtable;

    /* Plain (non-deleting) vtable-slot-00 destructor for a user-screen-type item object:
     * reinstall the item-object vtable, disable and drop the cached deferred-refresh tree,
     * then run the shared item-object cleanup without freeing the object itself.
     * NOTE (same execution): byte-identical to item_object_base_cleanup;
     * user_screen_type_slot_01 runs the same teardown plus a trailing effect_free. */
    M2C_FIELD(item, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_item_object_vtable;
    if (M2C_FIELD(item, s32 *, ITEM_OBJECT_REFRESH_TREE) != 0) {
        deferred_refresh_tree_clear(M2C_FIELD(item, s32 *, ITEM_OBJECT_REFRESH_TREE));
        M2C_FIELD(item, s32 *, ITEM_OBJECT_REFRESH_TREE) = 0;
    }
    item_object_clear(item);
    return item;
}

void *user_screen_type_slot_01(void *obj) {
    s32 deferred_refresh_tree_clear(s32);
    void effect_free(void *);
    M2C_UNK item_object_clear(void *);
    extern M2C_UNK g_item_object_vtable;

    /* Deleting destructor for a user-screen-type item object: restore the item-object
     * vtable, clear its cached deferred-refresh tree, run the shared item-object cleanup
     * and finally free the object itself. NOTE (same execution): no byte-identical twin
     * in this file - user_screen_type_slot_00 and item_object_base_cleanup are the same teardown
     * without the trailing effect_free, as are the matching screen-node slot_01 handlers. */
    M2C_FIELD(obj, void **, ITEM_OBJECT_VTABLE) = &g_item_object_vtable;
    if (M2C_FIELD(obj, s32 *, ITEM_OBJECT_REFRESH_TREE) != 0) {
        deferred_refresh_tree_clear(M2C_FIELD(obj, s32 *, ITEM_OBJECT_REFRESH_TREE));
        M2C_FIELD(obj, s32 *, ITEM_OBJECT_REFRESH_TREE) = 0;
    }
    item_object_clear(obj);
    effect_free(obj);
    return obj;
}

void *item_object_base_cleanup(void *item) {
    M2C_UNK deferred_refresh_tree_clear(s32);
    M2C_UNK item_object_clear(void *);
    extern M2C_UNK g_item_object_vtable;

    /* Plain (non-deleting) destructor shared by item-screen classes: reinstall the item-object
     * vtable, disable and drop the cached deferred-refresh tree, then run the shared item-object
     * cleanup without freeing the object itself. NOTE (same execution): user_screen_type_slot_00
     * is byte-identical to this function; user_screen_type_slot_01 adds a trailing effect_free. */
    M2C_FIELD(item, M2C_UNK **, ITEM_OBJECT_VTABLE) = &g_item_object_vtable;
    if (M2C_FIELD(item, s32 *, ITEM_OBJECT_REFRESH_TREE) != 0) {
        deferred_refresh_tree_clear(M2C_FIELD(item, s32 *, ITEM_OBJECT_REFRESH_TREE));
        M2C_FIELD(item, s32 *, ITEM_OBJECT_REFRESH_TREE) = 0;
    }
    item_object_clear(item);
    return item;
}

/* Return 1 only when childIndex names a live, selectable entry of the menu tree:
 * in range of the element-list count, not rejected by entity_is_flagged, and with
 * MENU_CHILD_STATE_BLOCKED clear on its state object.
 * NOTE (same execution): no whole-function twin; the bounds check and child lookup
 * are shared with menu_tree_get_child_widget, and the entity_is_flagged guard with
 * widget_accepts_input. */
s32 menu_tree_child_is_selectable(void *menuTree, u32 childIndex) {
    s32 entity_is_flagged(void *);
    void *elementList;
    void *child;

    elementList = M2C_FIELD(menuTree, void **, UI_SCREEN_ELEMENT_LIST);
    if ((childIndex < (u32)M2C_FIELD(elementList, u8 *, UI_LIST_COUNT)) &&
        (child = M2C_FIELD((u8 *)elementList + childIndex * 4, void **, UI_LIST_ELEMENT_PTR), entity_is_flagged(child) == 0)) {
        if (((u32)(*(u8 *)M2C_FIELD(child, void **, ENTITY_STATE_PTR_OFF) << 31) >> 31) == 0) {
            goto success;
        }
    }
    return 0;
success:
    return 1;
}

/* Return the widget of the currently selected child of a menu tree: read the
 * selected-child index from the element list at UI_SCREEN_ELEMENT_LIST, bounds-check
 * it against UI_LIST_COUNT, and return that record's UI_LIST_ELEMENT_PTR.
 * NOTE (same execution): menu_tree_get_child_widget performs the same bounds-checked
 * element lookup, but takes the child index as a parameter and omits the null check. */
s32 menu_tree_get_selected_child(void *menuTree) {
    u8 selectedIndex;
    void *elementList;

    elementList = M2C_FIELD(menuTree, void **, UI_SCREEN_ELEMENT_LIST);
    if (elementList != NULL) {
        selectedIndex = M2C_FIELD(elementList, u8 *, MENU_TREE_SELECTED_CHILD);
        if ((u32)selectedIndex < (u32)M2C_FIELD(elementList, u8 *, UI_LIST_COUNT)) {
            return M2C_FIELD((elementList + (selectedIndex * 4)), s32 *, UI_LIST_ELEMENT_PTR);
        }
    }
    return 0;
}

/* Walk up the menu tree from startWidget (this is the up-direction child search,
 * exposed to callers as menu_tree_find_up_child): follow each descriptor's
 * up-neighbour index for at most MENU_TREE_NAV_MAX_STEPS hops, stopping on a
 * missing descriptor or when the walk wraps back to the start, and return
 * MENU_TREE_NAV_NO_CHILD when none qualifies. NOTE (same execution):
 * menu_tree_find_down_child, menu_tree_find_child_left and
 * menu_tree_find_right_neighbour are twins with a different neighbour index. */
u8 func_020e1398(void *menuTree, void *startWidget) {
    s32 menu_tree_child_is_selectable(void *, u32);
    u32 i;
    u8 childIndex;
    void *curr;

    curr = startWidget;
    for (i = 0; i < MENU_TREE_NAV_MAX_STEPS; i++) {
        if (curr == NULL) {
            break;
        }
        if (M2C_FIELD(curr, void **, UI_ELEMENT_DESC_PTR) == NULL) {
            break;
        }
        childIndex = M2C_FIELD(M2C_FIELD(curr, void **, UI_ELEMENT_DESC_PTR), u8 *, UI_DESC_NEIGH_UP);
        if (menu_tree_child_is_selectable(menuTree, childIndex) != 0) {
            return childIndex;
        }
        curr = (void *)menu_tree_get_child_widget(menuTree, childIndex);
        if (curr == startWidget) {
            break;
        }
    }
    return MENU_TREE_NAV_NO_CHILD;
}

/* Follow down-neighbour links from `widget` (at most ten steps) and return the index of
 * the first selectable child; stop on a missing descriptor or a link back to the start,
 * and return MENU_TREE_NAV_NO_CHILD when none is found. NOTE (same execution):
 * menu_tree_find_up_child, menu_tree_find_left_child and menu_tree_find_right_neighbour are
 * byte-identical twins of this walk, differing only in the neighbour index byte they read. */
u8 menu_tree_find_down_child(void *menu_tree, void *widget) {
    s32 menu_tree_child_is_selectable(void *, u32);
    s32 menu_tree_get_child_widget(void *, u32);
    u32 step;
    u8 child_index;
    void *current_widget;

    current_widget = widget;
    for (step = 0; step < MENU_TREE_NAV_MAX_STEPS; step++) {
        if (current_widget == NULL) {
            break;
        }
        if (M2C_FIELD(current_widget, void **, UI_ELEMENT_DESC_PTR) == NULL) {
            break;
        }
        child_index = M2C_FIELD(M2C_FIELD(current_widget, void **, UI_ELEMENT_DESC_PTR), u8 *, UI_DESC_NEIGH_DOWN);
        if (menu_tree_child_is_selectable(menu_tree, child_index) != 0) {
            return child_index;
        }
        current_widget = (void *)menu_tree_get_child_widget(menu_tree, child_index);
        if (current_widget == widget) {
            break;
        }
    }
    return MENU_TREE_NAV_NO_CHILD;
}

/* Walks up to ten left-neighbour links from the starting widget and returns the
 * index of the first selectable child, or MENU_TREE_NAV_NO_CHILD (255) if none is
 * found or the chain closes back on the start. Same execution as
 * menu_tree_find_down_child, menu_tree_find_up_child and menu_tree_find_right_neighbour:
 * only the neighbour-index byte offset (+16 here) differs. */
u8 menu_tree_find_child_left(void *menuTree, void *startWidget) {
    s32 menu_tree_child_is_selectable(void *, u32);
    u32 step;
    u8 childIndex;
    void *curr;

    curr = startWidget;
    for (step = 0; step < MENU_TREE_NAV_MAX_STEPS; step++) {
        if (curr == NULL) {
            break;
        }
        if (M2C_FIELD(curr, void **, UI_ELEMENT_DESC_PTR) == NULL) {
            break;
        }
        childIndex = M2C_FIELD(M2C_FIELD(curr, void **, UI_ELEMENT_DESC_PTR), u8 *, UI_DESC_NEIGH_LEFT);
        if (menu_tree_child_is_selectable(menuTree, childIndex) != 0) {
            return childIndex;
        }
        curr = (void *)menu_tree_get_child_widget(menuTree, childIndex);
        if (curr == startWidget) {
            break;
        }
    }
    return MENU_TREE_NAV_NO_CHILD;
}

/*
 * Find the widget to the right of startWidget: follow each widget descriptor's
 * right-neighbour child index, return the first selectable one, and stop after ten
 * steps or when the chain wraps back to the starting widget (255 = none found).
 * NOTE (same execution): menu_tree_find_down_child, menu_tree_find_child_left and
 * menu_tree_find_up_child (func_020e1398) are this function's twins, differing only
 * in the neighbour index byte each reads from the descriptor (+15/+16/+14 vs +17).
 */
u8 menu_tree_find_right_neighbour(void *menuTree, void *startWidget) {
    s32 menu_tree_child_is_selectable(void *, u32);
    u32 step;
    u8 childIndex;
    void *widget;

    widget = startWidget;
    for (step = 0; step < MENU_TREE_NAV_MAX_STEPS; step++) {
        if (widget == NULL) {
            break;
        }
        if (M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR) == NULL) {
            break;
        }
        childIndex = M2C_FIELD(M2C_FIELD(widget, void **, UI_ELEMENT_DESC_PTR), u8 *, UI_DESC_NEIGH_RIGHT);
        if (menu_tree_child_is_selectable(menuTree, childIndex) != 0) {
            return childIndex;
        }
        widget = (void *)menu_tree_get_child_widget(menuTree, childIndex);
        if (widget == startWidget) {
            break;
        }
    }
    return MENU_TREE_NAV_NO_CHILD;
}

#pragma thumb on
s32 get_item_object(s32 classId) {
    extern M2C_UNK g_item_objects;

    /* Look up the registered item object for classId, clearing its selection-changed
     * flag before returning it; out-of-range or empty slots yield 0.
     * NOTE (same execution): no byte-identical twin; item_object_base_init registers
     * into this same table but only writes, never reads back or clears this flag. */
    if (classId < ARMY_ITEM_COUNT) {
        if (((void **)&g_item_objects)[classId] != NULL) {
            ((u8 *)((void **)&g_item_objects)[classId])[ARMY_SLOT_SELECTED_FLAG] = 0;
            return ((s32 *)&g_item_objects)[classId];
        }
    }
    return 0;
}
/* Return the widget of childIndex in a menu tree's element list, or 0 when the
 * index is past the end of the list. NOTE (same execution):
 * menu_tree_get_selected_child does the same bounds-checked element lookup but
 * takes its index from the list and checks for a null list;
 * menu_tree_child_is_selectable shares the bounds check and child lookup. */
s32 menu_tree_get_child_widget(void *menuTree, u32 childIndex) {
    void *elementList;

    elementList = M2C_FIELD(menuTree, void **, UI_SCREEN_ELEMENT_LIST);
    if (childIndex >= (u32)M2C_FIELD(elementList, u8 *, UI_LIST_COUNT)) {
        return 0;
    }
    return M2C_FIELD((elementList + (childIndex * 4)), s32 *, UI_LIST_ELEMENT_PTR);
}

/* Look up a handler for arg0's current slot (index arg0->34) or scan the
   slot table for the first usable one; call it with (arg1, arg2) and report the
   result through arg3.  The coordinates arg1/arg2 are u8 in the original ABI,
   which is what makes MWCC spill them to [sp+0]/[sp+4] in that order.
   Same execution as: try slot 34, else scan 0..count-1 skipping 34. */
s32 widget_accepts_input(void *arg0, u8 arg1, u8 arg2, u16 *arg3, s32 *arg4, void **arg5) {
    s32 entity_is_flagged(void *);
    u32 var_r4;
    u16 (*temp_r3)(void *, s32, s32);
    u16 (*temp_r3_2)(void *, s32, s32);
    u16 temp_r1;
    u16 var_r0;
    u16 var_r0_2;
    s32 var_r6;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r2;

    temp_r1 = M2C_FIELD(arg0, u16 *, 34);
    temp_r2 = M2C_FIELD(arg0, void **, 28);
    if (((s32) temp_r1 < (s32) M2C_FIELD(temp_r2, u8 *, 2)) && (M2C_FIELD((temp_r2 + ((s32)temp_r1 * 4)), void **, 12) != 0) && (entity_is_flagged(M2C_FIELD((temp_r2 + (temp_r1 * 4)), void **, 12)) == 0)) {
        temp_r0 = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + (M2C_FIELD(arg0, u16 *, 34) * 4)), void **, 12);
        if (M2C_FIELD(temp_r0, s32 *, 8) != 0) {
            temp_r3 = M2C_FIELD(temp_r0, u16 (**)(void *, s32, s32), 12);
            if (temp_r3 != NULL) {
                var_r0 = temp_r3(temp_r0, arg1, arg2);
            } else {
                var_r0 = 0;
            }
            *arg3 = var_r0;
            if (*arg3 != 0) {
                *arg4 = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + (M2C_FIELD(arg0, u16 *, 34) * 4)), s32 *, 12);
                *arg5 = arg0;
                return 1;
            }
            goto block_9;
        }
    }
block_9:
    var_r6 = 0;
    if ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2) > 0) {
        var_r4 = 0;
loop_11:
        if ((M2C_FIELD((M2C_FIELD(arg0, void **, 28) + var_r4), void **, 12) != 0) && (var_r6 != (s32) M2C_FIELD(arg0, u16 *, 34)) && (entity_is_flagged(M2C_FIELD((M2C_FIELD(arg0, void **, 28) + var_r4), void **, 12)) == 0)) {
            temp_r0_2 = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + var_r4), void **, 12);
            if (M2C_FIELD(temp_r0_2, s32 *, 8) != 0) {
                temp_r3_2 = M2C_FIELD(temp_r0_2, u16 (**)(void *, s32, s32), 12);
                if (temp_r3_2 != NULL) {
                    var_r0_2 = temp_r3_2(temp_r0_2, arg1, arg2);
                } else {
                    var_r0_2 = 0;
                }
                *arg3 = var_r0_2;
                if (*arg3 != 0) {
                    *arg4 = M2C_FIELD((M2C_FIELD(arg0, void **, 28) + (var_r6 * 4)), s32 *, 12);
                    *arg5 = arg0;
                    M2C_FIELD(arg0, u16 *, 34) = (u16) var_r6;
                    return 1;
                }
            }
        }
        var_r4 += 4;
        var_r6 += 1;
        if (var_r6 < (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 28), u8 *, 2)) {
            goto loop_11;
        }
    }
    return 0;
}

u32 user_achievements_top_screen_slot_04(void *screen) {
    s32 palette_cycle_claim(void *);
    s32 can_show_message(s32, void *);
    extern s32 g_game_state_root;
    s32 pendingRequests;
    void *self;
    s32 messageA, messageB;
    u32 present;
    s32 gfxOffset;
    s32 index, ready, subReady, flag;
    volatile u8 *requests;
    void *entry, *sub, *gfx;
    s32 gfxRoot;

    /* Gate a screen on all of its requested graphics resources being present and
       ready: walk the gfx-id list at screen+28, look each id up in
       g_game_state_root (GFX_RESOURCE_STRIDE / GFX_RESOURCE_PRESENT_FLAG), require
       an active graphics object with a ready sub-object (palette_cycle_claim), then make
       sure the two optional messages can be shown before returning the request
       block's top flag bit.  Same execution as func_020e159c in this file (only
       the declaration order differs) and the same readiness walk used by
       user_achievements_top_screen_slot_07 and the sprite-widget checks. */
    self = screen;
    if ((M2C_FIELD(screen, s32 *, GFX_GATE_STATE) == 0) ||
        (requests = M2C_FIELD(self, u8 **, GFX_REQUEST_BLOCK), requests == NULL))
        return 0U;
    index = 0;
    pendingRequests = 0;
    if ((s32)M2C_FIELD(requests, u8 *, GFX_REQUEST_COUNT) > 0)
        do {
            gfxOffset = M2C_FIELD(requests + index, volatile u8 *, GFX_REQUEST_ID_FIRST);
            ready = 0;
            present = ready;
            gfxRoot = g_game_state_root;
            gfxOffset *= GFX_RESOURCE_STRIDE;
            entry = (void *)(gfxRoot + gfxOffset);
            flag = M2C_FIELD(entry, volatile u8 *, GFX_RESOURCE_PRESENT_FLAG);
            if (flag != 0) {
                if (M2C_FIELD(gfxRoot + M2C_FIELD(entry, volatile u8 *, GFX_RESOURCE_ID_OFFSET) * 4, s32 *, 4) != 0)
                    present = 1;
            }
            if (present != 0) {
                subReady = 0;
                gfx = M2C_FIELD(gfxRoot + M2C_FIELD((void *)(gfxRoot + gfxOffset), volatile u8 *, GFX_RESOURCE_ID_OFFSET) * 4, void **, 4);
                if (M2C_FIELD(gfx, u8 *, 8) != 0) {
                    sub = M2C_FIELD(gfx, void **, 84);
                    flag = 1;
                    if (sub != NULL &&
                        (M2C_FIELD(sub, u8 *, 1) != 0 || M2C_FIELD(sub, s32 *, 52) == 0 || palette_cycle_claim(sub) == 0))
                        flag = 0;
                    if (flag != 0)
                        subReady = 1;
                }
                if (subReady != 0)
                    ready = 1;
            }
            if (ready == 0)
                pendingRequests++;
            index++;
            requests = M2C_FIELD(self, u8 **, GFX_REQUEST_BLOCK);
        } while (index < (s32)M2C_FIELD(requests, u8 *, GFX_REQUEST_COUNT));
    if (pendingRequests != 0)
        return 0U;
    messageA = M2C_FIELD(self, s32 *, GFX_GATE_MSG_A);
    if (messageA != 0 && can_show_message(messageA, self) == 0)
        return 0U;
    messageB = M2C_FIELD(self, s32 *, GFX_GATE_MSG_B);
    if (messageB != 0 && can_show_message(messageB, self) == 0)
        return 0U;
    return (u32)(*M2C_FIELD(self, u8 **, GFX_REQUEST_BLOCK) << 27) >> 31;
}

u32 func_020e159c(void *arg0) {
    s32 palette_cycle_claim(void *);
    s32 can_show_message(s32, void *);
    extern s32 g_game_state_root;
    s32 sp4;
    void *sp0;
    s32 temp_r0_3, temp_r0_4;
    register s32 temp_r2;
    u32 var_r1_2;
    s32 var_r4, var_r7, var_r6, var_r5;
    u8 *var_r1;
    void *temp_r0, *temp_r0_2, *temp_r1;
    s32 base;
    sp0 = arg0;
    if ((M2C_FIELD(arg0, s32 *, 20) == 0) || (var_r1 = M2C_FIELD(sp0, u8 **, 28), var_r1 == NULL))
        return 0U;
    var_r4 = 0;
    sp4 = 0;
    if ((s32)M2C_FIELD(var_r1, u8 *, 8) > 0)
        do {
            temp_r2 = M2C_FIELD(var_r1 + var_r4, volatile u8 *, 5);
            base = g_game_state_root;
            temp_r2 *= 3;
            var_r7 = 0;
            var_r1_2 = var_r7;
            temp_r0 = (void *)(base + temp_r2);
            var_r5 = M2C_FIELD(temp_r0, volatile u8 *, 2300);
            if (var_r5 != 0) {
                if (M2C_FIELD(base + M2C_FIELD(temp_r0, volatile u8 *, 2302) * 4, s32 *, 4) != 0)
                    var_r1_2 = 1;
            }
            if (var_r1_2 != 0) {
                var_r6 = 0;
                temp_r1 = M2C_FIELD(base + M2C_FIELD((void *)(base + temp_r2), volatile u8 *, 2302) * 4, void **, 4);
                if (M2C_FIELD(temp_r1, u8 *, 8) != 0) {
                    temp_r0_2 = M2C_FIELD(temp_r1, void **, 84);
                    var_r5 = 1;
                    if (temp_r0_2 != NULL &&
                        (M2C_FIELD(temp_r0_2, u8 *, 1) != 0 || M2C_FIELD(temp_r0_2, s32 *, 52) == 0 || palette_cycle_claim(temp_r0_2) == 0))
                        var_r5 = 0;
                    if (var_r5 != 0)
                        var_r6 = 1;
                }
                if (var_r6 != 0)
                    var_r7 = 1;
            }
            if (var_r7 == 0)
                sp4++;
            var_r4++;
            var_r1 = M2C_FIELD(sp0, u8 **, 28);
        } while (var_r4 < (s32)M2C_FIELD(var_r1, u8 *, 8));
    if (sp4 != 0)
        return 0U;
    temp_r0_3 = M2C_FIELD(sp0, s32 *, 40);
    if (temp_r0_3 != 0 && can_show_message(temp_r0_3, sp0) == 0)
        return 0U;
    temp_r0_4 = M2C_FIELD(sp0, s32 *, 44);
    if (temp_r0_4 != 0 && can_show_message(temp_r0_4, sp0) == 0)
        return 0U;
    return (u32)(*M2C_FIELD(sp0, u8 **, 28) << 27) >> 31;
}

s32 user_screen_messages_free(void *screen) {
    s32 is_message_window_busy(s32, void *);
    s32 messageA;
    s32 messageB;

    /* Returns whether neither of the screen's optional message windows is busy:
     * the message ids at GFX_GATE_MSG_A (+40) and GFX_GATE_MSG_B (+44) are each
     * checked with is_message_window_busy when present, and the first busy one
     * rejects the screen. Called as the final gate by item_view_update and the
     * other user-screen slot-05 wrappers. NOTE (same execution):
     * user_achievements_top_screen_slot_04 and func_020e159c test these same two
     * ids with can_show_message instead of the busy predicate, and
     * is_message_window_busy shares its window-choice test with can_show_message
     * and show_message_window; none is a byte-identical twin. */
    messageA = M2C_FIELD(screen, s32 *, GFX_GATE_MSG_A);
    if ((messageA != 0) && (is_message_window_busy(messageA, screen) != 0)) {
        return 0;
    }
    messageB = M2C_FIELD(screen, s32 *, GFX_GATE_MSG_B);
    if ((messageB != 0) && (is_message_window_busy(messageB, screen) != 0)) {
        return 0;
    }
    return 1;
}

void item_object_install_text(void *itemObject, M2C_UNK text) {
    M2C_UNK ui_widget_install_deferred_text_effect(void *, M2C_UNK);

    /* Queues a widget's deferred text effect once, using +20 as an "already
     * installed" guard so repeated calls never queue a second effect.
     * NOTE (same execution): no byte-identical whole-function twin; this guard-
     * and-install pair is the shared text-install path used by the item-object
     * screen initializers (user_wi_fi_screen_item_init, user-store tab screens). */
    if (M2C_FIELD(itemObject, s32 *, ITEM_OBJECT_TEXT_INSTALLED) != 1) {
        ui_widget_install_deferred_text_effect(itemObject, text);
        M2C_FIELD(itemObject, s32 *, ITEM_OBJECT_TEXT_INSTALLED) = 1;
    }
}

/* Same execution as the original: the readiness scan over g_game_state_root with
   palette_cycle_claim checks is shared with user_achievements_top_screen_slot_04;
   slot_07 adds the state/mutation and callback tail. Remaining diff is pure
   register allocation (arg0 r7 vs r6, base/flag homes). */
/* Same execution as the original. This is the slot_07 achievement readiness
 * scan (g_game_state_root + palette_cycle_claim), shared in pattern with
 * user_achievements_top_screen_slot_04, followed by the slot_07 state mutation
 * and callback tail. The remaining diff is only DS/2.0/sp2 register allocation:
 * the original keeps arg0 in r6 and the list pointer in r2, this build swaps
 * those homes, which shifts the flag/literal scheduling. */
void user_achievements_top_screen_slot_07(void *arg0) {
    s32 callback_entry_create(M2C_UNK *, void *, M2C_UNK);
    s32 palette_cycle_claim(void *);
    M2C_UNK hud_build_item_message(s32, u8, M2C_UNK);
    M2C_UNK func_020e4f38(s32, void *);
    M2C_UNK func_020f00e4(s32, M2C_UNK *, s32);
    extern M2C_UNK data_0214f3dc;
    extern s32 data_02151dd8;
    extern M2C_UNK user_screen_deactivate_callback;

    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    void *r6;
    u8 *r2;
    s32 r7;
    s32 r5;
    s32 r4;
    s32 r3;
    s32 r1;
    s32 r0;
    u8 *ptr;
    void *f54;

    r6 = arg0;
    r2 = *(u8 **)((u8 *)r6 + 28);
    if ((r2 == NULL) || (*(s32 *)((u8 *)r6 + 20) == 2)) {
        return;
    }

    *r2 = (u8)(*r2 & ~16);
    *(s32 *)((u8 *)r6 + 20) = 2;
    r2 = *(u8 **)((u8 *)r6 + 28);
    spC = 0;
    r4 = 0;

    if ((s32)r2[8] > 0) {
        do {
            r0 = *(u8 *)(spC + (u8 *)r2 + 5);
            r1 = 0;
            r3 = data_02151dd8;
            r2 = (u8 *)(r0 * 3);
            sp8 = 0;
            r5 = *(u8 *)(r3 + (s32)r2 + 2300);
            if (r5 != 0) {
                r5 = *(u8 *)(r3 + (s32)r2 + 2302);
                if (*(s32 *)(r3 + (r5 << 2) + 4) != 0) {
                    r1 = 1;
                }
            }
            if (r1 != 0) {
                r0 = *(u8 *)(r3 + (s32)r2 + 2302);
                r7 = 0;
                ptr = *(u8 **)(r3 + (r0 << 2) + 4);
                if (ptr[8] != 0) {
                    f54 = *(void **)(ptr + 84);
                    r5 = 1;
                    if (f54 != NULL) {
                        if (*(u8 *)((u8 *)f54 + 1) != 0 || *(void **)((u8 *)f54 + 52) == NULL || palette_cycle_claim(f54) == 0) {
                            r5 = 0;
                        }
                    }
                    if (r5 != 0) {
                        r7 = 1;
                    }
                }
                if (r7 != 0) {
                    sp8 = 1;
                }
            }
            if (sp8 == 0) {
                r4++;
            }
            spC++;
            r2 = *(u8 **)((u8 *)r6 + 28);
        } while (spC < (s32)r2[8]);
    }

    if (*(s32 *)((u8 *)r6 + 40) != 0) {
        func_020e4f38(*(s32 *)((u8 *)r6 + 40), r6);
    }
    if (*(s32 *)((u8 *)r6 + 44) != 0) {
        func_020e4f38(*(s32 *)((u8 *)r6 + 44), r6);
    }

    if (r4 != 0) {
        r5 = 0;
        goto loop_check;
    loop_body:
        r1 = *(u8 *)(r5 + (u8 *)r2 + 5);
        r2 = (u8 *)data_02151dd8;
        r1 *= 3;
        r0 = 0;
        sp4 = 0;
        r7 = *(u8 *)((r2 + 2300) + r1);
        if (r7 != 0) {
            r3 = *(u8 *)(r2 + r1 + 2302);
            if (*(s32 *)(r2 + (r3 << 2) + 4) != 0) {
                r0 = 1;
            }
        }
        if (r0 != 0) {
            r0 = *(u8 *)(r2 + (r1 + 2302));
            ptr = *(u8 **)(r2 + (r0 << 2) + 4);
            sp0 = 0;
            if (ptr[8] != 0) {
                f54 = *(void **)(ptr + 84);
                r7 = 1;
                if (f54 != NULL) {
                    if (*(u8 *)((u8 *)f54 + 1) != 0 || *(void **)((u8 *)f54 + 52) == NULL || palette_cycle_claim(f54) == 0) {
                        r7 = 0;
                    }
                }
                if (r7 != 0) {
                    sp0 = 1;
                }
            }
            if (sp0 != 0) {
                sp4 = 1;
            }
        }
        if (sp4 == 0) {
            r4--;
            hud_build_item_message(data_02151dd8, *(u8 *)(r5 + *(u8 **)((u8 *)r6 + 28) + 5), 0);
        }
        r5++;
        r2 = *(u8 **)((u8 *)r6 + 28);
    loop_check:
        if (r5 < (s32)r2[8] && r4 != 0) {
            goto loop_body;
        }
        *r2 = (u8)(*r2 & ~1);
    }

    r0 = callback_entry_create((M2C_UNK *)&user_screen_deactivate_callback, r6, 0);
    *(s32 *)((u8 *)r6 + 52) = r0;
    func_020f00e4(r0, &data_0214f3dc, 1091);
}
