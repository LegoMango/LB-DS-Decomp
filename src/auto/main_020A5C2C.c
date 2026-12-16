/* 34 functions from 0x020A5138 to 0x020A6138 (main), found by ds-decomp. */
#include "common.h"

void user_map_trigger_register_event_listeners();
void user_map_trigger_release_listeners_thunk();
void *get_selected_unit(void *);
s16 func_020a592c(void *);

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on

#pragma thumb on
#pragma scheduling off

#pragma thumb on

#pragma scheduling on

#pragma scheduling off

#pragma thumb on

#pragma thumb on

#pragma scheduling off

#pragma scheduling off
/* Same execution as the target: parses the byte stream, copies bytes[0] to
   bytes[1], and spawns the byte-board effect. The remaining objdiff rows are
   only MWCC register allocation/scheduling in that byte-copy window. */
void *func_020a5c2c(u8 **stream) {
 s32 get_query_param_byte(void *,s32,u8); s32 func_020875c8(void *); s32 init_byte_board_pos(void *,s32,s32); void dir_effect_record_board_pos(s32,void *,void *);
 s32 func_020eec98(void *,void *,s32,s32); s32 team_collect_units_of_category(s32,s32,void *); void floor_mark_item_category_used(s32,void *,void *,void *,void *,void *);
 s32 effect_alloc(s32,void *,s32); void *item_category_mark_effect_init(void *,s32,u8 *,s32,s32,s32,s32,s32,s32); s32 func_020eed0c(void *);
 extern s32 g_current_floor; extern M2C_UNK data_0214bae8;
 struct BytePair { u8 b0; u8 b1; u8 rest[6]; };
 u32 list[9]; void *item; u32 pos[2]; u8 bytes[8]; u8 a; u32 b,c,d,e,f; s32 obj; void *result;
 struct BytePair *bp; u8 v;
 a=*(*stream)++; b=*(*stream)++; c=*(*stream)++; d=*(*stream)++; e=*(*stream)++; f=*(*stream)++;
 bytes[4]=*(*stream)++; bytes[3]=*(*stream)++; bytes[2]=*(*stream)++;
 get_query_param_byte(bytes,g_current_floor,c);
 bp=(struct BytePair *)bytes;
 v=bp->b0;
 bp->b1=v;
 obj=func_020875c8(bytes+1);
 if(obj) {
 if(d==0) { init_byte_board_pos(pos,a,b); dir_effect_record_board_pos(g_current_floor,bytes+1,pos); }
 func_020eec98(list,&data_0214bae8,72,1); team_collect_units_of_category(obj,d,list);
 if((s32)list[2]>(s32)e) { item=((void **)list[1])[e]; if(item) {
 floor_mark_item_category_used(g_current_floor,bytes+1,&item,bytes+4,bytes+3,bytes+2);
 if(item) { result=(void *)effect_alloc(24,&data_0214bae8,94);
 if(result) result=item_category_mark_effect_init(result,(s32)item,bytes+1,a,b,f,bytes[4],bytes[3],bytes[2]);
 func_020eed0c(list); return result;
 } } }
 func_020eed0c(list);
 }
 return 0;
}
#pragma scheduling on
