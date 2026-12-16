/* 1 function from 0x0202E624 to 0x020309BC (main), found by ds-decomp. */
/*
 * Text builder for the HUD / objective banner. For a given item or mission id
 * it selects the localized prefix/suffix strings from the data_02144194..
 * table, composes them into temporary strings and posts the resulting message
 * through menu_set_row / menu_set_row_cached_hash (with menu_clear_row choosing the layout
 * variant), using callback_entry_create to supply the callback context. Each slot has
 * three state bytes at self+2300..+2302; they are marked busy once the message
 * for that slot has been created.
 */
#include "common.h"

void text_load_from_string(void *, void *);
void text_concat(void *, void *, void *);
void text_append_string(void *, void *);
void text_format(void *, void *, int, int, int);
int text_free(void *);
void menu_set_row(void *, int, int, void *, void *, void *);
void menu_set_row_cached_hash(void *, int, int, void *, void *, void *);
void menu_clear_row(void *, int, int);
void *callback_entry_create(void *, int, void *);
void menu_row_callback(void);
int get_profile_game_group_id(int);
extern char data_02144194[];
extern char data_02144198[];
extern char data_0214419c[];
extern char str_nclr_suffix[];
extern char str_ui_prefix[];
extern char str_ui_all_in_one[];
extern char data_021441c0[];
extern char data_021441c8[];
extern char data_021441d4[];
extern char data_021441e0[];
extern char data_021441f4[];
extern char data_02144210[];
extern char data_02144230[];
extern char data_0214423c[];
extern char data_02144250[];
extern char data_0214426c[];
extern char data_0214428c[];
extern char data_021442a8[];
extern char data_021442c8[];
extern char data_021442e0[];
extern char data_02144300[];
extern char data_0214430c[];
extern char str_mini_heads[];
extern char str_world_view_top_back_ui_nclr[];
extern char data_02144348[];
extern char data_0214435c[];
extern char data_02144378[];
extern char data_0214438c[];
extern char data_021443a4[];
extern char data_021443b4[];
extern char data_021443c4[];
extern char data_021443dc[];
extern char data_021443f4[];
extern char data_02144404[];
extern char data_0214441c[];
extern char data_02144434[];
extern char data_02144444[];
extern char data_0214445c[];
extern char data_02144474[];
extern char data_02144484[];
extern char data_02144498[];
extern char data_021444b0[];
extern char data_021444c0[];
extern char data_021444d4[];
extern char data_021444f4[];
extern char data_02144508[];
extern char data_02144518[];
extern char str_trade_minis[];
extern char data_02144548[];
extern char data_0214455c[];
extern char data_02144574[];
extern char data_02144584[];
extern char data_02144598[];
extern char data_021445a8[];
extern char data_021445bc[];
extern char data_021445d8[];
extern char data_021445f8[];
extern char data_02144614[];
extern char data_02144634[];
extern char data_02144650[];
extern char data_02144670[];
extern char data_02144688[];
extern char data_021446a8[];
extern char data_021446cc[];
extern char data_021446f4[];
extern char data_02144718[];
extern char data_02144744[];
extern char data_02144768[];
extern char data_02144790[];
extern char data_021447b0[];
extern char data_021447d4[];
extern char data_021447f0[];
extern char data_02144814[];
extern char data_02144838[];
extern char data_02144864[];
extern char data_02144888[];
extern unsigned char g_skirmish_session_state[];
extern unsigned char g_item_objects[];
extern int g_game_mode;

/*
 * Builds the localized HUD/objective row for item/mission id `itemId` and posts it
 * into `menuObj`'s three-byte-per-slot message table at +2300 (busy flag, type,
 * text id). Busy slots are skipped; ids 23..41 append a formatted multi-digit
 * count suffix, id 4 varies by the local player's profile group and id 60 by a
 * character type byte. On success the chosen text id is stored and the slot
 * marked busy.
 */
void hud_build_item_message(unsigned char *menuObj, int itemId, void *callbackCtx) {
    unsigned char *menu;
    int id;
    void *ctx;
    int slotByte;
    unsigned char *busyFlags;
    int suffixIndex;
    int column;
    int row;
    unsigned char textBuf[2060];
    id = itemId;
    menu = menuObj;
    slotByte = id * 3;
    if ((menu + slotByte)[2300] != 0)
        return;
    ctx = callbackCtx;
    busyFlags = menu + 2301;
    if (busyFlags[slotByte] != 0)
        return;
    if (id >= 23 && id <= 41) {
        suffixIndex = 0;
        column = suffixIndex;
        row = suffixIndex;
        if (id >= 23 && id < 24) {
            suffixIndex = id - 23;
            column = 1;
            row = 87;
        } else if (id >= 24 && id < 25) {
            suffixIndex = id - 24;
            column = 2;
            row = 87;
        } else if (id >= 25 && id < 26) {
            suffixIndex = id - 25;
            column = 3;
            row = 87;
        } else if (id >= 26 && id < 28) {
            suffixIndex = id - 26;
            column = 1;
            row = 75;
        } else if (id >= 28 && id < 29) {
            suffixIndex = id - 28;
            column = 2;
            row = 75;
        } else if (id >= 29 && id < 30) {
            suffixIndex = id - 29;
            column = 3;
            row = 75;
        }
        text_load_from_string(&textBuf[2048], data_02144194);
        text_load_from_string(&textBuf[2036], data_02144198);
        text_format(&textBuf[2016], data_0214419c, row, column, suffixIndex + 1);
        text_append_string(&textBuf[2048], &textBuf[2016]);
        text_append_string(&textBuf[2036], &textBuf[2016]);
        text_append_string(&textBuf[2036], str_nclr_suffix);
        menu_set_row(menu, 38, 0, &textBuf[2048], &textBuf[2036], callback_entry_create((void *)menu_row_callback, id, ctx));
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        text_free(&textBuf[2036]);
        text_free(&textBuf[2048]);
        return;
    }
    switch (id) {
    case 0: {
        text_load_from_string(&textBuf[2004], str_ui_prefix);
        text_load_from_string(&textBuf[1992], str_ui_all_in_one);
        text_concat(&textBuf[1980], &textBuf[2004], &textBuf[1992]);
        text_load_from_string(&textBuf[1968], data_021441c0);
        text_concat(&textBuf[1956], &textBuf[1980], &textBuf[1968]);
        text_load_from_string(&textBuf[1944], str_ui_prefix);
        text_load_from_string(&textBuf[1932], str_ui_all_in_one);
        text_concat(&textBuf[1920], &textBuf[1944], &textBuf[1932]);
        text_load_from_string(&textBuf[1908], data_021441c8);
        text_concat(&textBuf[1896], &textBuf[1920], &textBuf[1908]);
        menu_set_row_cached_hash(menu, 35, 2, &textBuf[1956], &textBuf[1896], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1896]);
        text_free(&textBuf[1908]);
        text_free(&textBuf[1920]);
        text_free(&textBuf[1932]);
        text_free(&textBuf[1944]);
        text_free(&textBuf[1956]);
        text_free(&textBuf[1968]);
        text_free(&textBuf[1980]);
        text_free(&textBuf[1992]);
        text_free(&textBuf[2004]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 35;
        return;
    }
    case 1: {
        text_load_from_string(&textBuf[1884], data_021441d4);
        text_load_from_string(&textBuf[1872], data_021441e0);
        menu_set_row_cached_hash(menu, 36, 2, &textBuf[1884], &textBuf[1872], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1872]);
        text_free(&textBuf[1884]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 2: {
        text_load_from_string(&textBuf[1860], data_021441f4);
        text_load_from_string(&textBuf[1848], data_02144210);
        menu_set_row_cached_hash(menu, 35, 2, &textBuf[1860], &textBuf[1848], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1848]);
        text_free(&textBuf[1860]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 35;
        return;
    }
    case 3: {
        text_load_from_string(&textBuf[1836], data_02144230);
        text_load_from_string(&textBuf[1824], data_0214423c);
        menu_set_row_cached_hash(menu, 36, 2, &textBuf[1836], &textBuf[1824], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1824]);
        text_free(&textBuf[1836]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 4: {
        int profileGroup = get_profile_game_group_id(*(int *)(g_skirmish_session_state + 76)) - 124;
        switch (profileGroup) {
        case 0:
        case 1:
            text_load_from_string(&textBuf[1812], data_02144250);
            text_load_from_string(&textBuf[1800], data_0214426c);
            menu_set_row_cached_hash(menu, 47, 2, &textBuf[1812], &textBuf[1800], callback_entry_create((void *)menu_row_callback, id, ctx));
            text_free(&textBuf[1800]);
            text_free(&textBuf[1812]);
            break;
        case 2:
        case 3:
            text_load_from_string(&textBuf[1788], data_0214428c);
            text_load_from_string(&textBuf[1776], data_021442a8);
            menu_set_row_cached_hash(menu, 47, 2, &textBuf[1788], &textBuf[1776], callback_entry_create((void *)menu_row_callback, id, ctx));
            text_free(&textBuf[1776]);
            text_free(&textBuf[1788]);
            break;
        case 4:
        case 5:
            text_load_from_string(&textBuf[1764], data_021442c8);
            text_load_from_string(&textBuf[1752], data_021442e0);
            menu_set_row_cached_hash(menu, 47, 2, &textBuf[1764], &textBuf[1752], callback_entry_create((void *)menu_row_callback, id, ctx));
            text_free(&textBuf[1752]);
            text_free(&textBuf[1764]);
            break;
        }
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 47;
        return;
    }
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[1740], data_02144300);
        text_load_from_string(&textBuf[1728], data_0214430c);
        menu_set_row_cached_hash(menu, 36, 2, &textBuf[1740], &textBuf[1728], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1728]);
        text_free(&textBuf[1740]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 44: {
        menu_clear_row(menu, 40, 1);
        if (g_game_mode == 1) {
            text_load_from_string(&textBuf[1716], str_mini_heads);
            text_load_from_string(&textBuf[1704], str_world_view_top_back_ui_nclr);
            menu_set_row(menu, 40, 3, &textBuf[1716], &textBuf[1704], callback_entry_create((void *)menu_row_callback, id, ctx));
            text_free(&textBuf[1704]);
            text_free(&textBuf[1716]);
        } else {
            text_load_from_string(&textBuf[1692], data_02144348);
            text_load_from_string(&textBuf[1680], str_world_view_top_back_ui_nclr);
            menu_set_row(menu, 40, 3, &textBuf[1692], &textBuf[1680], callback_entry_create((void *)menu_row_callback, id, ctx));
            text_free(&textBuf[1680]);
            text_free(&textBuf[1692]);
        }
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 40;
        return;
    }
    case 45: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[1668], data_0214435c);
        text_load_from_string(&textBuf[1656], str_world_view_top_back_ui_nclr);
        menu_set_row(menu, 38, 3, &textBuf[1668], &textBuf[1656], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1656]);
        text_free(&textBuf[1668]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 64: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[1644], str_ui_prefix);
        text_load_from_string(&textBuf[1632], str_ui_all_in_one);
        text_concat(&textBuf[1620], &textBuf[1644], &textBuf[1632]);
        text_load_from_string(&textBuf[1608], data_02144378);
        text_concat(&textBuf[1596], &textBuf[1620], &textBuf[1608]);
        text_load_from_string(&textBuf[1584], str_ui_prefix);
        text_load_from_string(&textBuf[1572], str_ui_all_in_one);
        text_concat(&textBuf[1560], &textBuf[1584], &textBuf[1572]);
        text_load_from_string(&textBuf[1548], data_0214438c);
        text_concat(&textBuf[1536], &textBuf[1560], &textBuf[1548]);
        menu_set_row(menu, 38, 0, &textBuf[1596], &textBuf[1536], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1536]);
        text_free(&textBuf[1548]);
        text_free(&textBuf[1560]);
        text_free(&textBuf[1572]);
        text_free(&textBuf[1584]);
        text_free(&textBuf[1596]);
        text_free(&textBuf[1608]);
        text_free(&textBuf[1620]);
        text_free(&textBuf[1632]);
        text_free(&textBuf[1644]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 51: {
        menu_clear_row(menu, 39, 1);
        text_load_from_string(&textBuf[1524], data_021443a4);
        text_load_from_string(&textBuf[1512], str_world_view_top_back_ui_nclr);
        menu_set_row(menu, 39, 3, &textBuf[1524], &textBuf[1512], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1512]);
        text_free(&textBuf[1524]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 39;
        return;
    }
    case 54: {
        menu_clear_row(menu, 40, 1);
        text_load_from_string(&textBuf[1500], str_ui_prefix);
        text_load_from_string(&textBuf[1488], str_ui_all_in_one);
        text_concat(&textBuf[1476], &textBuf[1500], &textBuf[1488]);
        text_load_from_string(&textBuf[1464], data_021443b4);
        text_concat(&textBuf[1452], &textBuf[1476], &textBuf[1464]);
        text_load_from_string(&textBuf[1440], str_ui_prefix);
        text_load_from_string(&textBuf[1428], str_ui_all_in_one);
        text_concat(&textBuf[1416], &textBuf[1440], &textBuf[1428]);
        text_load_from_string(&textBuf[1404], data_021443c4);
        text_concat(&textBuf[1392], &textBuf[1416], &textBuf[1404]);
        menu_set_row(menu, 40, 3, &textBuf[1452], &textBuf[1392], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1392]);
        text_free(&textBuf[1404]);
        text_free(&textBuf[1416]);
        text_free(&textBuf[1428]);
        text_free(&textBuf[1440]);
        text_free(&textBuf[1452]);
        text_free(&textBuf[1464]);
        text_free(&textBuf[1476]);
        text_free(&textBuf[1488]);
        text_free(&textBuf[1500]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 40;
        return;
    }
    case 55: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[1380], str_ui_prefix);
        text_load_from_string(&textBuf[1368], str_ui_all_in_one);
        text_concat(&textBuf[1356], &textBuf[1380], &textBuf[1368]);
        text_load_from_string(&textBuf[1344], data_021443dc);
        text_concat(&textBuf[1332], &textBuf[1356], &textBuf[1344]);
        text_load_from_string(&textBuf[1320], str_ui_prefix);
        text_load_from_string(&textBuf[1308], str_ui_all_in_one);
        text_concat(&textBuf[1296], &textBuf[1320], &textBuf[1308]);
        text_load_from_string(&textBuf[1284], data_021443c4);
        text_concat(&textBuf[1272], &textBuf[1296], &textBuf[1284]);
        menu_set_row(menu, 38, 0, &textBuf[1332], &textBuf[1272], callback_entry_create((void *)menu_row_callback, 53, ctx));
        text_free(&textBuf[1272]);
        text_free(&textBuf[1284]);
        text_free(&textBuf[1296]);
        text_free(&textBuf[1308]);
        text_free(&textBuf[1320]);
        text_free(&textBuf[1332]);
        text_free(&textBuf[1344]);
        text_free(&textBuf[1356]);
        text_free(&textBuf[1368]);
        text_free(&textBuf[1380]);
        menu[2460] = 1;
        menu[2461] = 38;
        return;
    }
    case 56: {
        menu_clear_row(menu, 40, 1);
        text_load_from_string(&textBuf[1260], str_ui_prefix);
        text_load_from_string(&textBuf[1248], str_ui_all_in_one);
        text_concat(&textBuf[1236], &textBuf[1260], &textBuf[1248]);
        text_load_from_string(&textBuf[1224], data_021443f4);
        text_concat(&textBuf[1212], &textBuf[1236], &textBuf[1224]);
        text_load_from_string(&textBuf[1200], str_ui_prefix);
        text_load_from_string(&textBuf[1188], str_ui_all_in_one);
        text_concat(&textBuf[1176], &textBuf[1200], &textBuf[1188]);
        text_load_from_string(&textBuf[1164], data_02144404);
        text_concat(&textBuf[1152], &textBuf[1176], &textBuf[1164]);
        menu_set_row(menu, 40, 3, &textBuf[1212], &textBuf[1152], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[1152]);
        text_free(&textBuf[1164]);
        text_free(&textBuf[1176]);
        text_free(&textBuf[1188]);
        text_free(&textBuf[1200]);
        text_free(&textBuf[1212]);
        text_free(&textBuf[1224]);
        text_free(&textBuf[1236]);
        text_free(&textBuf[1248]);
        text_free(&textBuf[1260]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 40;
        return;
    }
    case 57: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[1140], str_ui_prefix);
        text_load_from_string(&textBuf[1128], str_ui_all_in_one);
        text_concat(&textBuf[1116], &textBuf[1140], &textBuf[1128]);
        text_load_from_string(&textBuf[1104], data_0214441c);
        text_concat(&textBuf[1092], &textBuf[1116], &textBuf[1104]);
        text_load_from_string(&textBuf[1080], str_ui_prefix);
        text_load_from_string(&textBuf[1068], str_ui_all_in_one);
        text_concat(&textBuf[1056], &textBuf[1080], &textBuf[1068]);
        text_load_from_string(&textBuf[1044], data_02144404);
        text_concat(&textBuf[1032], &textBuf[1056], &textBuf[1044]);
        menu_set_row(menu, 38, 0, &textBuf[1092], &textBuf[1032], callback_entry_create((void *)menu_row_callback, 53, ctx));
        text_free(&textBuf[1032]);
        text_free(&textBuf[1044]);
        text_free(&textBuf[1056]);
        text_free(&textBuf[1068]);
        text_free(&textBuf[1080]);
        text_free(&textBuf[1092]);
        text_free(&textBuf[1104]);
        text_free(&textBuf[1116]);
        text_free(&textBuf[1128]);
        text_free(&textBuf[1140]);
        menu[2460] = 1;
        menu[2461] = 38;
        return;
    }
    case 58: {
        menu_clear_row(menu, 40, 1);
        text_load_from_string(&textBuf[1020], str_ui_prefix);
        text_load_from_string(&textBuf[1008], str_ui_all_in_one);
        text_concat(&textBuf[996], &textBuf[1020], &textBuf[1008]);
        text_load_from_string(&textBuf[984], data_02144434);
        text_concat(&textBuf[972], &textBuf[996], &textBuf[984]);
        text_load_from_string(&textBuf[960], str_ui_prefix);
        text_load_from_string(&textBuf[948], str_ui_all_in_one);
        text_concat(&textBuf[936], &textBuf[960], &textBuf[948]);
        text_load_from_string(&textBuf[924], data_02144444);
        text_concat(&textBuf[912], &textBuf[936], &textBuf[924]);
        menu_set_row(menu, 40, 3, &textBuf[972], &textBuf[912], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[912]);
        text_free(&textBuf[924]);
        text_free(&textBuf[936]);
        text_free(&textBuf[948]);
        text_free(&textBuf[960]);
        text_free(&textBuf[972]);
        text_free(&textBuf[984]);
        text_free(&textBuf[996]);
        text_free(&textBuf[1008]);
        text_free(&textBuf[1020]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 40;
        return;
    }
    case 59: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[900], str_ui_prefix);
        text_load_from_string(&textBuf[888], str_ui_all_in_one);
        text_concat(&textBuf[876], &textBuf[900], &textBuf[888]);
        text_load_from_string(&textBuf[864], data_0214445c);
        text_concat(&textBuf[852], &textBuf[876], &textBuf[864]);
        text_load_from_string(&textBuf[840], str_ui_prefix);
        text_load_from_string(&textBuf[828], str_ui_all_in_one);
        text_concat(&textBuf[816], &textBuf[840], &textBuf[828]);
        text_load_from_string(&textBuf[804], data_02144444);
        text_concat(&textBuf[792], &textBuf[816], &textBuf[804]);
        menu_set_row(menu, 38, 0, &textBuf[852], &textBuf[792], callback_entry_create((void *)menu_row_callback, 53, ctx));
        text_free(&textBuf[792]);
        text_free(&textBuf[804]);
        text_free(&textBuf[816]);
        text_free(&textBuf[828]);
        text_free(&textBuf[840]);
        text_free(&textBuf[852]);
        text_free(&textBuf[864]);
        text_free(&textBuf[876]);
        text_free(&textBuf[888]);
        text_free(&textBuf[900]);
        menu[2460] = 1;
        menu[2461] = 38;
        return;
    }
    case 52: {
        menu_clear_row(menu, 40, 1);
        text_load_from_string(&textBuf[780], str_ui_prefix);
        text_load_from_string(&textBuf[768], str_ui_all_in_one);
        text_concat(&textBuf[756], &textBuf[780], &textBuf[768]);
        text_load_from_string(&textBuf[744], data_02144474);
        text_concat(&textBuf[732], &textBuf[756], &textBuf[744]);
        text_load_from_string(&textBuf[720], str_ui_prefix);
        text_load_from_string(&textBuf[708], str_ui_all_in_one);
        text_concat(&textBuf[696], &textBuf[720], &textBuf[708]);
        text_load_from_string(&textBuf[684], data_02144484);
        text_concat(&textBuf[672], &textBuf[696], &textBuf[684]);
        menu_set_row(menu, 40, 3, &textBuf[732], &textBuf[672], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[672]);
        text_free(&textBuf[684]);
        text_free(&textBuf[696]);
        text_free(&textBuf[708]);
        text_free(&textBuf[720]);
        text_free(&textBuf[732]);
        text_free(&textBuf[744]);
        text_free(&textBuf[756]);
        text_free(&textBuf[768]);
        text_free(&textBuf[780]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 40;
        return;
    }
    case 53: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[660], str_ui_prefix);
        text_load_from_string(&textBuf[648], str_ui_all_in_one);
        text_concat(&textBuf[636], &textBuf[660], &textBuf[648]);
        text_load_from_string(&textBuf[624], data_02144498);
        text_concat(&textBuf[612], &textBuf[636], &textBuf[624]);
        text_load_from_string(&textBuf[600], str_ui_prefix);
        text_load_from_string(&textBuf[588], str_ui_all_in_one);
        text_concat(&textBuf[576], &textBuf[600], &textBuf[588]);
        text_load_from_string(&textBuf[564], data_02144484);
        text_concat(&textBuf[552], &textBuf[576], &textBuf[564]);
        menu_set_row(menu, 38, 0, &textBuf[612], &textBuf[552], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[552]);
        text_free(&textBuf[564]);
        text_free(&textBuf[576]);
        text_free(&textBuf[588]);
        text_free(&textBuf[600]);
        text_free(&textBuf[612]);
        text_free(&textBuf[624]);
        text_free(&textBuf[636]);
        text_free(&textBuf[648]);
        text_free(&textBuf[660]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 46: {
        text_load_from_string(&textBuf[540], data_021444b0);
        text_load_from_string(&textBuf[528], str_world_view_top_back_ui_nclr);
        menu_set_row_cached_hash(menu, 42, 3, &textBuf[540], &textBuf[528], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[528]);
        text_free(&textBuf[540]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 42;
        return;
    }
    case 61: {
        text_load_from_string(&textBuf[516], data_021444c0);
        text_load_from_string(&textBuf[504], data_021444d4);
        menu_set_row_cached_hash(menu, 43, 3, &textBuf[516], &textBuf[504], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[504]);
        text_free(&textBuf[516]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 43;
        return;
    }
    case 62: {
        text_load_from_string(&textBuf[492], data_021444f4);
        text_load_from_string(&textBuf[480], data_021444d4);
        menu_set_row_cached_hash(menu, 43, 3, &textBuf[492], &textBuf[480], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[480]);
        text_free(&textBuf[492]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 43;
        return;
    }
    case 47: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[468], data_02144508);
        text_load_from_string(&textBuf[456], data_02144518);
        menu_set_row(menu, 38, 0, &textBuf[468], &textBuf[456], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[456]);
        text_free(&textBuf[468]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 49: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[444], str_trade_minis);
        text_load_from_string(&textBuf[432], data_021444d4);
        menu_set_row(menu, 36, 2, &textBuf[444], &textBuf[432], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[432]);
        text_free(&textBuf[444]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 50: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[420], data_02144548);
        text_load_from_string(&textBuf[408], data_0214455c);
        menu_set_row(menu, 38, 0, &textBuf[420], &textBuf[408], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[408]);
        text_free(&textBuf[420]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 71: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[396], data_02144574);
        text_load_from_string(&textBuf[384], data_02144584);
        menu_set_row(menu, 38, 0, &textBuf[396], &textBuf[384], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[384]);
        text_free(&textBuf[396]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 69: {
        menu_clear_row(menu, 38, 1);
        text_load_from_string(&textBuf[372], str_ui_prefix);
        text_load_from_string(&textBuf[360], str_ui_all_in_one);
        text_concat(&textBuf[348], &textBuf[372], &textBuf[360]);
        text_load_from_string(&textBuf[336], data_02144598);
        text_concat(&textBuf[324], &textBuf[348], &textBuf[336]);
        text_load_from_string(&textBuf[312], str_ui_prefix);
        text_load_from_string(&textBuf[300], str_ui_all_in_one);
        text_concat(&textBuf[288], &textBuf[312], &textBuf[300]);
        text_load_from_string(&textBuf[276], data_021445a8);
        text_concat(&textBuf[264], &textBuf[288], &textBuf[276]);
        menu_set_row(menu, 38, 0, &textBuf[324], &textBuf[264], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[264]);
        text_free(&textBuf[276]);
        text_free(&textBuf[288]);
        text_free(&textBuf[300]);
        text_free(&textBuf[312]);
        text_free(&textBuf[324]);
        text_free(&textBuf[336]);
        text_free(&textBuf[348]);
        text_free(&textBuf[360]);
        text_free(&textBuf[372]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 38;
        return;
    }
    case 60: {
        signed char charType;
        menu_clear_row(menu, 36, 1);
        charType = *(signed char *)(*(unsigned char **)(*(unsigned char **)(g_item_objects + 28) + 692) + 8);
        if (charType > 75)
            goto L60_gt;
        if (charType < 73)
            goto L60_lt;
        if (charType == 73)
            goto L60_F0;
        if (charType != 75)
            goto L60_epi;
        goto L60_R94;
    L60_lt:
        if (charType > 69)
            goto L60_epi;
        if (charType < 65)
            goto L60_epi;
        switch (charType) {
        case 65:
        case 69:
            goto L60_F4;
        }
        goto L60_epi;
    L60_gt:
        if (charType > 80)
            goto L60_57;
        if (charType != 80)
            goto L60_epi;
        goto L60_F0;
    L60_57:
        if (charType != 87)
            goto L60_epi;
    L60_R94:
        text_load_from_string(&textBuf[252], data_021445bc);
        text_load_from_string(&textBuf[240], data_021445d8);
        menu_set_row(menu, 36, 2, &textBuf[252], &textBuf[240], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[240]);
        text_free(&textBuf[252]);
        goto L60_epi;
    L60_F0:
        text_load_from_string(&textBuf[228], data_021445f8);
        text_load_from_string(&textBuf[216], data_02144614);
        menu_set_row(menu, 36, 2, &textBuf[228], &textBuf[216], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[216]);
        text_free(&textBuf[228]);
        goto L60_epi;
    L60_F4:
        text_load_from_string(&textBuf[204], data_02144634);
        text_load_from_string(&textBuf[192], data_02144650);
        menu_set_row(menu, 36, 2, &textBuf[204], &textBuf[192], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[192]);
        text_free(&textBuf[204]);
    L60_epi:
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 63: {
        menu_clear_row(menu, 37, 1);
        text_load_from_string(&textBuf[180], data_02144670);
        text_load_from_string(&textBuf[168], data_02144688);
        menu_set_row(menu, 37, 2, &textBuf[180], &textBuf[168], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[168]);
        text_free(&textBuf[180]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 37;
        return;
    }
    case 72: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[156], data_021446a8);
        text_load_from_string(&textBuf[144], data_021446cc);
        menu_set_row(menu, 36, 2, &textBuf[156], &textBuf[144], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[144]);
        text_free(&textBuf[156]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 74: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[132], data_021446f4);
        text_load_from_string(&textBuf[120], data_02144718);
        menu_set_row(menu, 36, 2, &textBuf[132], &textBuf[120], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[120]);
        text_free(&textBuf[132]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 75: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[108], data_02144744);
        text_load_from_string(&textBuf[96], data_02144768);
        menu_set_row(menu, 36, 2, &textBuf[108], &textBuf[96], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[96]);
        text_free(&textBuf[108]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 77: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[84], data_02144790);
        text_load_from_string(&textBuf[72], data_021447b0);
        menu_set_row(menu, 36, 2, &textBuf[84], &textBuf[72], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[72]);
        text_free(&textBuf[84]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 73: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[60], data_021447d4);
        text_load_from_string(&textBuf[48], data_021447f0);
        menu_set_row(menu, 36, 2, &textBuf[60], &textBuf[48], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[48]);
        text_free(&textBuf[60]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 78: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[36], data_02144814);
        text_load_from_string(&textBuf[24], data_02144838);
        menu_set_row(menu, 36, 2, &textBuf[36], &textBuf[24], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[24]);
        text_free(&textBuf[36]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    case 79: {
        menu_clear_row(menu, 36, 1);
        text_load_from_string(&textBuf[12], data_02144864);
        text_load_from_string(&textBuf[0], data_02144888);
        menu_set_row(menu, 36, 2, &textBuf[12], &textBuf[0], callback_entry_create((void *)menu_row_callback, id, ctx));
        text_free(&textBuf[0]);
        text_free(&textBuf[12]);
        busyFlags[slotByte] = 1;
        (menu + slotByte)[2302] = 36;
        return;
    }
    default:
        return;
    }
}
