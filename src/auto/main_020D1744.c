/* 8 functions from 0x020D1744 to 0x020D2500 (main), found by ds-decomp. */
#include "common.h"
extern void *g_item_objects[];

#pragma cplusplus on
struct VtblD1744 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void *m3();
};
#pragma cplusplus off
struct Vec2b {
    u8 x;
    u8 y;
};
struct Collection {
    s32 unk0;
    u8 *items;
    s32 count;
    u8 rest[12];
};
struct BufLocal2 {
    union {
        struct {
            s32 ids1[6];
            s32 ids2[6];
        };
        s32 ids[2][6];
    };
    struct Collection collA;
    struct Collection collB;
    u8 render1[16];
    u8 render2[16];
};
struct BufLocal {
    u8 head[4];
    s32 ids2[6];
    s32 ids1[6];
    struct Collection collA;
    struct Collection collB;
    u8 render1[16];
    u8 render2[16];
};

#pragma thumb on
void func_020d1744(void *arg0) {
  void *get_selected_unit(void *,void *); void get_query_state(void); void get_queried_team_ref(void); void *sim_dir_effect_get(void);
  extern u8 g_selected_board_pos[]; extern u16 data_0214e948[];
  s32 team_state_contains_kind(void *,void *); void text_format(void *,void *,u16,u16); void set_widget_text(void *,void *);
  void magic_ref_list_init(void *,s32); void *magic_influence_find_or_current(void *); void *get_selectable_unit_at_queried_pos(void *); s32 magic_influence_list_has_tile_kind(void *,void *); void pair_vector_push_back(void *, struct Vec2b);
  void *obj; struct Vec2b head; struct BufLocal2 buf;
  /* Same execution as the original: rebuilds the item-selection widget state, the two
     collidable-icon lists and the three selectable-unit icon groups for the current screen. */
  head=*(struct Vec2b*)g_selected_board_pos;
  obj=get_selected_unit(&head,&head.x);
  if (obj == 0) return; get_query_state(); get_queried_team_ref();
  if (!team_state_contains_kind(sim_dir_effect_get(),(u8*)obj+228)) goto done;
  text_format(buf.render2,data_0214e948,*(u16*)((u8*)obj+416),*(u16*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+98));
  set_widget_text(*(void **)((u8*)arg0+936),buf.render2);
  if (*(s32*)((u8*)arg0+944)==1) {
  text_format(buf.render1,data_0214e948,*(u16*)((u8*)obj+418),*(u16*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+100));
  set_widget_text(*(void **)((u8*)arg0+940),buf.render1);
  *(*(u8**)(*(u8**)((u8*)arg0+940)+4)) &= ~2;
  } else { *(*(u8**)(*(u8**)((u8*)arg0+940)+4)) |= 2; }
  {
  s32 i; u8 *list=(u8*)obj+484; u8 *q;
  magic_ref_list_init(&buf.collB,1); magic_ref_list_init(&buf.collA,1);
  for(i=0;i<*(s32*)(list+8);i++) {
  q=magic_influence_find_or_current(*(u8**)(list+4)+i*2);
  if (!q) continue;
  if(*(s32*)(q+8)==0) { if(!magic_influence_list_has_tile_kind(arg0,&buf.collB)) pair_vector_push_back(&buf.collB,*(struct Vec2b*)(*(u8**)(list+4)+i*2)); }
  else if(*(s32*)(q+8)==1) pair_vector_push_back(&buf.collA,*(struct Vec2b*)(*(u8**)(list+4)+i*2));
  }
  }
  {
  register s32 j; s32 changed=0, kind; u8 *q,*dst, *src, *ctx, *screen; s32 x,y,w,h,sx,mode;
  void *get_widget_anim(s32,s32); s32 get_anim_x(void *,s32,s32); s32 get_anim_y(void *,s32,s32);
  s32 get_anim_width(void *,s32,s32); s32 get_anim_height(void *,s32,s32);
  s32 get_unit_icon_anim_id(s32,s32,s32); void *sim_entity_get_garrisoned_unit(void *,s32); void user_list_set_disabled(void *); void func_020ecc74(void *);
  void draw_tilemap_anim(void *,s32,s32,s32,s32,s32,s32,s32);
  s32 magic_ref_list_contains(void *,void *); void magic_ref_list_clear(void *);
  extern u8 g_ui_state[];
  u32 upgrade_influence_stat0_scale(void *); u32 upgrade_influence_stat1_scale(void *); u32 upgrade_influence_stat3_scale(void *); u32 upgrade_influence_get_info_field_28(void *);
  if (buf.collB.count!=*(s32*)((u8*)arg0+116)) changed=1;
  else for(j=0;j<buf.collB.count;j++) if(!changed && !magic_ref_list_contains((u8*)arg0+108,buf.collB.items+j*2)) changed=1;
  if(changed) {
  magic_ref_list_clear((u8*)arg0+108);
  for(j=0;j<buf.collB.count;j++) {
  q=magic_influence_find_or_current(buf.collB.items+j*2); kind=1277;
  if(q) {
  switch(*(s32*)(q+20)) { case 0: kind=324; break; case 1: kind=321; break; case 2: kind=325; break; case 3: kind=323; break; }
  if(kind!=1277 && j<3) {
  ctx=*(u8**)(g_ui_state+116); screen=*(u8**)(ctx+108);
  dst=get_widget_anim(342+j,0); src=get_widget_anim(kind,0); mode=*(s32*)(ctx+216);
  x=get_anim_x(dst,0,0); y=get_anim_y(dst,0,0); w=get_anim_width(dst,0,0); h=get_anim_height(dst,0,0);
  sx=get_anim_x(src,0,mode);
  draw_tilemap_anim(screen,(s16)x,(s16)y,w,h,mode,(s16)sx,(s16)get_anim_y(src,0,mode));
  dst[15]=src[15]; pair_vector_push_back((u8*)arg0+108,*(struct Vec2b*)(buf.collB.items+j*2));
  }
  }
  }
  }
  changed=0;
  if (buf.collA.count!=*(s32*)((u8*)arg0+140)) changed=1;
  else for(j=0;j<buf.collA.count;j++) if(!changed && !magic_ref_list_contains((u8*)arg0+132,buf.collA.items+j*2)) changed=1;
  if(changed) {
  magic_ref_list_clear((u8*)arg0+132);
  for(j=0;j<buf.collA.count;j++) {
  q=magic_influence_find_or_current(buf.collA.items+j*2); kind=1277;
  if(q) {
  if((float)upgrade_influence_stat0_scale(q)>1.0f) kind=324;
  if((float)upgrade_influence_stat1_scale(q)>1.0f) kind=321;
  if((float)upgrade_influence_stat3_scale(q)>1.0f) kind=325;
  if((float)upgrade_influence_get_info_field_28(q)>1.0f) kind=322;
  if(kind!=1277 && j<2) {
  ctx=*(u8**)(g_ui_state+116); screen=*(u8**)(ctx+108);
  dst=get_widget_anim(340+j,0); src=get_widget_anim(kind,0); mode=*(s32*)(ctx+216);
  x=get_anim_x(dst,0,0); y=get_anim_y(dst,0,0); w=get_anim_width(dst,0,0); h=get_anim_height(dst,0,0);
  sx=get_anim_x(src,0,mode);
  draw_tilemap_anim(screen,(s16)x,(s16)y,w,h,mode,(s16)sx,(s16)get_anim_y(src,0,mode));
  dst[15]=src[15]; pair_vector_push_back((u8*)arg0+132,*(struct Vec2b*)(buf.collA.items+j*2));
  }
  }
  }
  }
  {
  s32 changed2=0; u8 *list2, *dst, *src, *ctx, *screen; s32 x,y,w,h,sx,mode, j;
  void *user_list_set_enabled(void *); s32 get_unit_icon_anim_id(s32,s32,s32); void *sim_entity_get_garrisoned_unit(void *,s32); void user_list_set_disabled(void *); void func_020ecc74(void *);
  void *get_widget_anim(s32,s32); s32 get_anim_x(void *,s32,s32); s32 get_anim_y(void *,s32,s32); s32 get_anim_width(void *,s32,s32); s32 get_anim_height(void *,s32,s32);
  void draw_tilemap_anim(void *,s32,s32,s32,s32,s32,s32,s32);
  extern u8 g_ui_state[];
  user_list_set_enabled((u8*)arg0+828);
  if (*(u8*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+92)==5) {
  list2=(u8*)obj+252;
  for(j=0;j<*(s32*)(list2+8);j++) { buf.ids[1][j]=*(u16*)(*(u8**)(*(u8**)(get_selectable_unit_at_queried_pos(*(u8**)(list2+4)+j*2)+352)+4)+4); }
  if(*(s32*)(list2+8)==*(s32*)((u8*)arg0+100)) { for(j=0;j<*(s32*)(list2+8);j++) if(!changed2 && buf.ids[1][j]!=*(s32*)((u8*)arg0+76+j*4)) changed2=1; } else changed2=1;
  if(changed2) {
  for(j=0;j<*(s32*)(list2+8);j++) {
  ctx=*(u8**)(g_ui_state+116); screen=*(u8**)(ctx+108); *(s32*)((u8*)arg0+76+j*4)=buf.ids[1][j];
  dst=get_widget_anim(345+j,0); src=get_widget_anim(get_unit_icon_anim_id(buf.ids[1][j],1,0),0); mode=*(s32*)(ctx+200);
  x=get_anim_x(dst,0,0); y=get_anim_y(dst,0,0); w=get_anim_width(dst,0,0); h=get_anim_height(dst,0,0);
  sx=get_anim_x(src,0,mode);
  draw_tilemap_anim(screen,(s16)x,(s16)y,w,h,mode,(s16)sx,(s16)get_anim_y(src,0,mode)); dst[15]=src[15];
  }
  *(s32*)((u8*)arg0+100)= *(s32*)(list2+8)>6 ? 6 : *(s32*)(list2+8);
  }
  } else if (*(u8*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+92)==7 || *(u8*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+92)==11 || *(u8*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+92)==16 || *(u8*)(*(u8**)(*(u8**)((u8*)obj+352)+8)+92)==12) {
  user_list_set_disabled((u8*)arg0+828);
  for(j=0;j<*(s32*)((u8*)obj+516);j++) { buf.ids[0][j]=*(u16*)(*(u8**)(sim_entity_get_garrisoned_unit(obj,j)+4)+4); }
  if(*(s32*)((u8*)obj+516)==*(s32*)((u8*)arg0+100)) { for(j=0;j<*(s32*)((u8*)obj+516);j++) if(!changed2 && buf.ids[0][j]!=*(s32*)((u8*)arg0+76+j*4)) changed2=1; } else changed2=1;
  if(changed2) {
  for(j=0;j<*(s32*)((u8*)obj+516);j++) {
  ctx=*(u8**)(g_ui_state+116); screen=*(u8**)(ctx+108); *(s32*)((u8*)arg0+76+j*4)=buf.ids[0][j];
  dst=get_widget_anim(345+j,0); src=get_widget_anim(get_unit_icon_anim_id(buf.ids[0][j],1,0),0); mode=*(s32*)(ctx+200);
  x=get_anim_x(dst,0,0); y=get_anim_y(dst,0,0); w=get_anim_width(dst,0,0); h=get_anim_height(dst,0,0);
  sx=get_anim_x(src,0,mode);
  draw_tilemap_anim(screen,(s16)x,(s16)y,w,h,mode,(s16)sx,(s16)get_anim_y(src,0,mode)); dst[15]=src[15];
  }
  *(s32*)((u8*)arg0+100)=*(s32*)((u8*)obj+516);
  }
  } else {
  *(s32*)((u8*)arg0+100)=0;
  }
  func_020ecc74(&buf.collA); func_020ecc74(&buf.collB);
  }
  }
  done: return;
 }
void user_store_catalog_preview_update(void *screen, void *card) {
    void build_game_player_card_name(void *, void *, s32);
    void *callback_entry_create(void *, void *, s32);
    void menu_add_category_text_row(void *, void *, s32, void *);
    M2C_UNK text_free(M2C_UNK *);
    s32 text_equals(void *, void *);
    void text_append(void *, void *);
    extern void *g_game_state_root;
    extern u8 g_ui_state[];
    extern void user_store_catalog_row_refresh();
    M2C_UNK cardName[3];
    void *storeScreen;
    void *uiAnimState;
    void *cardItem;
    s32 nameChanged;
    u8 *queryFlags;
    u8 *queryFlagsCheck;
    void *menuRoot;

    /* Refresh the user-store tab's highlighted player-card preview row. Build the
     * player-card name; if it differs from the cached one, mark the store query widget
     * dirty, queue a deferred category text row when the refresh countdown has elapsed,
     * cache the new name and catalog index, and restart the countdown. Otherwise, once
     * the countdown has elapsed, clear the dirty bit and set the widget's active bit.
     * NOTE (same execution): this is the store-tab twin of user_info_tab_refresh (info tab) —
     * identical name-change detection and row installation, differing only in the query
     * widget offset (CATALOG_PREVIEW_QUERY_WIDGET_STORE) and the hand-off callback
     * (user_store_catalog_row_refresh). */
    storeScreen = screen;
    uiAnimState = *(void **)&g_ui_state[UI_STATE_ANIM_OBJ];
    cardItem = card;
    build_game_player_card_name(cardName, cardItem, 0);
    if (text_equals((u8 *)uiAnimState + CATALOG_PREVIEW_CACHED_NAME, cardName) != 0) {
        nameChanged = 0;
    } else {
        nameChanged = 1;
    }
    if (nameChanged != 0) {
        queryFlags = *(u8 **)(*(u8 **)((u8 *)storeScreen + CATALOG_PREVIEW_QUERY_WIDGET_STORE) + 4);
        *queryFlags |= CATALOG_PREVIEW_INFO_DIRTY;
        if (*(u8 *)((u8 *)uiAnimState + UI_ANIM_REFRESH_COUNT) == 0) {
            menuRoot = g_game_state_root;
            menu_add_category_text_row(menuRoot, cardItem, 0, callback_entry_create(user_store_catalog_row_refresh, storeScreen, 0));
        }
        text_append((u8 *)uiAnimState + CATALOG_PREVIEW_CACHED_NAME, cardName);
        *(s32 *)((u8 *)uiAnimState + UI_ANIM_CATALOG_INDEX) = *(u16 *)(*(u8 **)((u8 *)cardItem + 4) + 4);
        uiAnimState = (u8 *)uiAnimState + UI_ANIM_REFRESH_COUNT;
        *(u8 *)uiAnimState = *(u8 *)uiAnimState + 1;
    } else {
        uiAnimState = (u8 *)uiAnimState + UI_ANIM_REFRESH_COUNT;
        if (*(u8 *)uiAnimState == 0) {
            queryFlagsCheck = *(u8 **)(*(u8 **)((u8 *)storeScreen + CATALOG_PREVIEW_QUERY_WIDGET_STORE) + 4);
            *queryFlagsCheck &= ~CATALOG_PREVIEW_INFO_DIRTY;
            queryFlags = *(u8 **)(*(u8 **)((u8 *)storeScreen + CATALOG_PREVIEW_QUERY_WIDGET_STORE) + 4);
            if (queryFlags != NULL) {
                *queryFlags |= CATALOG_PREVIEW_INFO_ACTIVE;
            }
        }
    }
    text_free(cardName);
}

/* Initialise the item-10 cheats/achievements screen in place: base-init the item
 * object, install its 13-slot callback table, cache the passed child screen and
 * clear its handle, and install the cheats node action callback.  NOTE (same
 * execution): init_item19_screen, init_user_store_concept_art_top_screen and
 * main_menu_node_init share this base-init / vtable / clear / callback-install
 * skeleton; only the class id, vtable, stored fields and callback differ.
 */
void *init_cheats_screen(void *screen, s32 value) {
    void item_object_base_init(void *, s32, s32);
    extern void *g_cheats_screen_vtable;
    extern void *cheats_menu_node_action;
    register void *item = screen;
    item_object_base_init(item, CHEATS_SCREEN_ITEM_CLASS, CHEATS_SCREEN_ITEM_KIND);
    M2C_FIELD(item, void **, SCREEN_ITEM_VTABLE) = &g_cheats_screen_vtable;
    M2C_FIELD(item, s32 *, SCREEN_ITEM_CHILD) = value;
    M2C_FIELD(item, s32 *, MENU_NODE_CACHED_HANDLE) = 0;
    M2C_FIELD(item, void **, ITEM_EVT_CALLBACK) = &cheats_menu_node_action;
    return item;
}

#pragma thumb on
void user_cheats_screen_slot_06(M2C_UNK itemObject) {
    M2C_UNK item_object_install_text(M2C_UNK, M2C_UNK *);
    M2C_UNK text_load_from_string(M2C_UNK *, M2C_UNK *);
    M2C_UNK text_free(M2C_UNK *);
    extern M2C_UNK g_cheats_screen_text_path;
    TextBuffer titleText;

    /* Load the cheats-screen title text from "UI\\Game\\CheatsScreen.bin" into a
     * temporary TextBuffer, install it on the item object as its deferred text
     * effect and free the temporary buffer.
     * NOTE (same execution): byte-identical to user_options_slot_06,
     * user_stats_screen_slot_06, user_campaign_briefing_slot_06,
     * user_achievements_slot_06 and user_multiplayer_menu_slot_06; only the path differs. */
    text_load_from_string((M2C_UNK *)&titleText, &g_cheats_screen_text_path);
    item_object_install_text(itemObject, (M2C_UNK *)&titleText);
    text_free((M2C_UNK *)&titleText);
}
/*
 * Non-deleting destructor (vtable slot 0) of the cheats/achievements screen:
 * reinstall the 13-slot callback table, deep-clear the list widget at
 * CHEATS_LIST_WIDGET when present, then run the shared item-object teardown.
 * NOTE (same execution): user_objectives_tab_slot_00 has the identical body with a
 * different vtable and list offset; user_cheats_screen_slot_01 is this teardown
 * followed by effect_free.
 */
void *user_cheats_screen_slot_00(void *screen) {
    void item_object_base_cleanup(void *);
    void user_list_clear_deep();
    extern void *g_cheats_screen_vtable;

    M2C_FIELD(screen, void **, SCREEN_ITEM_VTABLE) = &g_cheats_screen_vtable;
    if (M2C_FIELD(screen, s32 *, CHEATS_LIST_WIDGET) != 0) {
        user_list_clear_deep();
    }
    item_object_base_cleanup(screen);
    return screen;
}

void *user_cheats_screen_slot_01(void *screen) {
    void item_screen_base_cleanup(void *);
    void user_list_clear_deep();
    void effect_free(void *);
    extern void *g_cheats_screen_vtable;

    /* Deleting destructor for the cheats/achievements screen: reinstall its callback
     * vtable, clear the embedded user list when present, run the shared item-screen
     * teardown and free the screen.  NOTE (same execution):
     * user_cheats_screen_slot_00 is this teardown without the final effect_free;
     * user_objectives_tab_slot_01, user_screen_type_slot_01 and
     * user_store_maps_slot_01 share the slot_01 skeleton with a different vtable
     * and list offset. */
    M2C_FIELD(screen, void **, SCREEN_ITEM_VTABLE) = &g_cheats_screen_vtable;
    if (M2C_FIELD(screen, s32 *, CHEATS_LIST_WIDGET) != 0) {
        user_list_clear_deep();
    }
    item_screen_base_cleanup(screen);
    effect_free(screen);
    return screen;
}

#pragma cplusplus on
extern "C" void *get_or_create_item10_screen(s32 value, void *parent) {
    /* Get or create the item-10 (cheats/achievements) screen singleton in
     * g_item_objects[10], updating value and rebuilding it on reuse, attach it
     * under parent and walk up to four levels of m3() child chains emitting
     * menu-tree comparisons. The same {next, compare, next} walk appears in
     * get_or_create_multiplayer_menu_screen, get_or_create_single_player_menu_screen, func_020c7e30,
     * get_or_create_world_view_top_screen, get_or_create_item19_screen, get_or_create_item_screen,
     * get_or_create_main_menu_screen and get_or_create_item28_screen; only the cached slot, effect type and
     * initializer differ. */
    void *effect_alloc(int, void *, int);
    void *init_cheats_screen(void *, s32);
    void func_020d27bc(void *);
    void menu_tree_compare(void *, void *, int, int);
    void menu_tree_link_tail(s32, s32, s32);
    extern int data_0214e9d4;
    void *src_child, *src_grandchild, *src_leaf, *child, *grandchild, *leaf, *leaf_child, *screen;
    screen = *(void **)((u8 *)g_item_objects + 40);
    if (!screen) {
        screen = effect_alloc(380, &data_0214e9d4, 72);
        if (screen)
            screen = init_cheats_screen(screen, value);
    } else {
        M2C_FIELD(screen, s32 *, 60) = value;
        func_020d27bc(screen);
    }
    menu_tree_compare(parent, screen, M2C_FIELD(screen, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
    if (((VtblD1744 *)screen)->m3()) {
        if (parent) {
            src_child = ((VtblD1744 *)parent)->m3();
            child = ((VtblD1744 *)screen)->m3();
            menu_tree_compare(src_child, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblD1744 *)child)->m3()) {
                if (src_child) {
                    src_grandchild = ((VtblD1744 *)src_child)->m3();
                    grandchild = ((VtblD1744 *)child)->m3();
                    menu_tree_compare(src_grandchild, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblD1744 *)grandchild)->m3()) {
                        if (src_grandchild) {
                            src_leaf = ((VtblD1744 *)src_grandchild)->m3();
                            leaf = ((VtblD1744 *)grandchild)->m3();
                            menu_tree_compare(src_leaf, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblD1744 *)leaf)->m3()) {
                                if (src_leaf) {
                                    leaf_child = ((VtblD1744 *)leaf)->m3();
                                    menu_tree_link_tail((s32)leaf_child, (s32)((VtblD1744 *)src_leaf)->m3(), 0);
                                } else {
                                    menu_tree_link_tail((s32)((VtblD1744 *)leaf)->m3(), 0, 0);
                                }
                            }
                        } else {
                            leaf = ((VtblD1744 *)grandchild)->m3();
                            menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                            if (((VtblD1744 *)leaf)->m3()) {
                                menu_tree_link_tail((s32)((VtblD1744 *)leaf)->m3(), 0, 0);
                            }
                        }
                    }
                } else {
                    grandchild = ((VtblD1744 *)child)->m3();
                    menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblD1744 *)grandchild)->m3()) {
                        leaf = ((VtblD1744 *)grandchild)->m3();
                        menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                        if (((VtblD1744 *)leaf)->m3()) {
                            menu_tree_link_tail((s32)((VtblD1744 *)leaf)->m3(), 0, 0);
                        }
                    }
                }
            }
        } else {
            child = ((VtblD1744 *)screen)->m3();
            menu_tree_compare(0, child, M2C_FIELD(child, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
            if (((VtblD1744 *)child)->m3()) {
                grandchild = ((VtblD1744 *)child)->m3();
                menu_tree_compare(0, grandchild, M2C_FIELD(grandchild, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                if (((VtblD1744 *)grandchild)->m3()) {
                    leaf = ((VtblD1744 *)grandchild)->m3();
                    menu_tree_compare(0, leaf, M2C_FIELD(leaf, u8 *, MENU_NODE_COLLAPSED_FLAG) == 0, 0);
                    if (((VtblD1744 *)leaf)->m3()) {
                        menu_tree_link_tail((s32)((VtblD1744 *)leaf)->m3(), 0, 0);
                    }
                }
            }
        }
    }
    return screen;
}
#pragma cplusplus off

s32 get_hud_context(void);
void hud_set_effect_state_for_ui_state(s32, s32);
void menu_tree_link_reverse(void *, void *, s32);
void menu_tree_compare(void *, void *, s32, s32);
extern void *g_item_objects[];
#pragma cplusplus on
extern "C" s32 cheats_menu_rebuild_chain(s32 menuObj) {
    /* Rebuild a cheats-menu node's widget chain from the cached item object in
       g_item_objects at this view's item index, reconciling up to four levels of
       next() links (menu_tree_compare / menu_tree_link_reverse) before updating the menu
       sound state. The three-level reconciliation has the same execution as
       customize_army_menu_rebuild_chain, achievements_menu_rebuild_chain,
       menu_tree_refresh_view, item_menu_rebuild_chain, score_menu_rebuild_chain,
       user_create_new_profile_menu_rebuild_chain, multiplayer_menu_rebuild_chain, equipment_menu_rebuild_chain,
       menu_tree_link_chain and user_store_link_menu_chain. */
    void *itemNode;
    void *menuNode;
    s32 expanded;
    s32 itemIndex;

    menuNode = (void *)menuObj;
    itemIndex = *(s32 *)((u8 *)menuNode + ITEM_VIEW_INDEX);
    if (itemIndex < ITEM_VIEW_ITEM_COUNT) {
        itemNode = g_item_objects[itemIndex];
    } else {
        itemNode = NULL;
    }
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblD1744 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach3;
    }
    itemNode = ((VtblD1744 *)itemNode)->m3();
    menuNode = ((VtblD1744 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblD1744 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach2;
    }
    itemNode = ((VtblD1744 *)itemNode)->m3();
    menuNode = ((VtblD1744 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblD1744 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach1;
    }
    itemNode = ((VtblD1744 *)itemNode)->m3();
    menuNode = ((VtblD1744 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)menuNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(menuNode, itemNode, expanded, 1);
    if (((VtblD1744 *)menuNode)->m3() == 0) {
        goto done;
    }
    if (itemNode == NULL) {
        goto detach0;
    }
    menuNode = ((VtblD1744 *)menuNode)->m3();
    menu_tree_link_reverse(menuNode, ((VtblD1744 *)itemNode)->m3(), 1);
    goto done;

detach0:
    menuNode = ((VtblD1744 *)menuNode)->m3();
    menu_tree_link_reverse(menuNode, NULL, 1);
    goto done;

detach1:
    itemNode = ((VtblD1744 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), NULL, 1);
    goto done;

detach2:
    itemNode = ((VtblD1744 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), NULL, 1);
    goto done;

detach3:
    itemNode = ((VtblD1744 *)menuNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0) {
        goto done;
    }
    itemNode = ((VtblD1744 *)itemNode)->m3();
    expanded = (*(u8 *)((u8 *)itemNode + MENU_NODE_COLLAPSED_FLAG) == 0) ? 1 : 0;
    menu_tree_compare(itemNode, NULL, expanded, 1);
    if (((VtblD1744 *)itemNode)->m3() == 0) {
        goto done;
    }
    menu_tree_link_reverse(((VtblD1744 *)itemNode)->m3(), NULL, 1);

done:
    hud_set_effect_state_for_ui_state(get_hud_context(), 1);
}
#pragma cplusplus off
