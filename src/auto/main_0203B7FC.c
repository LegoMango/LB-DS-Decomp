/* 7 functions from 0x0203B7FC to 0x0203C78C (main), found by ds-decomp. */
#include "common.h"

void field_draw_query_selection_highlight(void *arg0) {
 void field_map_refresh(void *); void u16_array_fill(s32,void*,s32); void *effect_alloc(s32,void*,s32); void *drag_manager_init(void*); u16 *field_map_tile_at_xy(u8,u8); void mem_fill_bytes(void*,s32,s32); void clean_invalidate_dcache_range(void*,s32); s32 display_object_size12_functor_acquire(s32,void*,s32); s32 vram_transfer_functor_impl_init(s32,void*,s32); void display_object_register(s32,s32,void*,s32,s32,s32,s32);
 extern u8 g_item_objects[],g_field_map_tilemap[],data_02144c2c[],data_02152160[],data_021522a0[],data_02152260[],g_resource_bank[];
 extern u8 *g_drag_manager;
 u8 x0,y0,x1,y1,tx0,ty0,tx1,ty1,px,py,*p,*buf;
 s16 x,y; s32 top,bottom,left,right,row,n,col,offset,tile,base,i,j,k,resource;
 if (*(u8 *)(*(u32 *)(g_item_objects+368)+556)) { field_map_refresh(arg0); return; }
 u16_array_fill(31,g_field_map_tilemap,1664);
 bottom=0; top=0; right=top; left=top;
 if (!g_drag_manager) { p=effect_alloc(16,data_02144c2c,33); if(p) g_drag_manager=drag_manager_init(p); }
 x0=g_drag_manager[6]; y0=g_drag_manager[7];
 if (!g_drag_manager) { p=effect_alloc(16,data_02144c2c,33); if(p) g_drag_manager=drag_manager_init(p); }
 x1=g_drag_manager[8]-4; y1=g_drag_manager[9];
 if (!g_drag_manager) { p=effect_alloc(16,data_02144c2c,33); if(p) g_drag_manager=drag_manager_init(p); }
 x=(u8)(x0-4)+(*(s16*)(g_drag_manager+10)-*(s16*)((u8*)arg0+94));
 y=y0+(*(s16*)(g_drag_manager+12)-*(s16*)((u8*)arg0+96));
 if(x<0){left=1;x0=0;}else if(x>=256){x0=255;right=1;}else{x0=x;}
 if(y<0){top=1;y0=0;}else if(y>=192){bottom=1;y0=191;}else{y0=y;}
 if(x0>x1){u8 t=x0;x0=x1;x1=t;} if(y0>y1){u8 t=y0;y0=y1;y1=t;}
 ty0=y0>>3;ty1=y1>>3;tx0=x0>>3;tx1=x1>>3;
 for(i=ty0+1;i<=ty1-1;i++){*field_map_tile_at_xy(tx0,i)=29;*field_map_tile_at_xy(tx1,i)=30;}
 for(i=tx0+1;i<=tx1-1;i++){*field_map_tile_at_xy(i,ty0)=14;*field_map_tile_at_xy(i,ty1)=46;}
 *field_map_tile_at_xy(tx0,ty0)=13;*field_map_tile_at_xy(tx0,ty1)=45;*field_map_tile_at_xy(tx1,ty0)=15;*field_map_tile_at_xy(tx1,ty1)=47;
 row=0;offset=0;tile=0;base=0;
 for(;row<3;row++){
 switch(row){case 0:case 2:n=3;break;case 1:n=2;break;}
 for(col=0;col<3;col++){
 if(col==1 && row==1)continue;
 buf=data_02152160+offset+col*64;
 switch(tile+col){
 case 0:px=tx0*8;py=ty0*8;break;
 case 1:px=(tx0+1)*8;py=ty0*8;break;
 case 2:px=tx1*8;py=ty0*8;break;
 case 3:px=tx0*8;py=(ty0+1)*8;break;
 case 4:px=(tx0+1)*8;py=(ty0+1)*8;buf=data_021522a0;break;
 case 5:px=tx1*8;py=(ty0+1)*8;buf=data_02152260;break;
 case 6:px=tx0*8;py=ty1*8;break;
 case 7:px=(tx0+1)*8;py=ty1*8;break;
 case 8:px=tx1*8;py=ty1*8;break;
 }
 mem_fill_bytes(buf,0,64);
 for(k=0;k<64;k++){s32 yy=py+k/8; s32 xx=px+k%8;
 if((yy==y0 && xx>=x0 && xx<=x1 && !top)||(xx==x0 && yy>=y0 && yy<=y1 && !left)||(yy==y1 && xx>=x0 && xx<=x1 && !bottom)||(xx==x1 && yy>=y0 && yy<=y1 && !right)) *buf=255;
 buf++;
 }
 }
 clean_invalidate_dcache_range(data_02152160+offset,64);
 resource=display_object_size12_functor_acquire(12,g_resource_bank,3654);
 if(resource){resource=vram_transfer_functor_impl_init(resource,g_resource_bank,3655);display_object_register(18,base+832,data_02152160+offset,n*64,0,resource,0);}
 offset+=192;tile+=3;base+=1024;
 }
 *((u8*)arg0+104)=1;clean_invalidate_dcache_range(g_field_map_tilemap,1664);
 resource=display_object_size12_functor_acquire(12,g_resource_bank,3663);
 if(resource){resource=vram_transfer_functor_impl_init(resource,g_resource_bank,3664);display_object_register(22,0,g_field_map_tilemap,1664,0,resource,0);}
 *((u8*)arg0+104)=0;
}

