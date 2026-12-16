/* 16 functions from 0x020328C4 to 0x02033844 (main), found by ds-decomp. */
#include "common.h"

extern M2C_UNK data_02144a48;
extern M2C_UNK data_02144a4c;
extern M2C_UNK data_02144a70;
extern M2C_UNK g_sprite_ui_engine_vtable;
extern M2C_UNK field_visibility_grid;
extern M2C_UNK g_item_objects;

void func_02032b30(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    /* Same execution as the target: composite-anim tile/draw dispatch over sprite, effect and text layers. */
    s32 ui_effect_widget_get_origin(void *); s32 sprite_table_get(void *, u32); s32 clean_invalidate_dcache_range(s32,s32);
    s32 display_object_size12_functor_acquire(s32,M2C_UNK*,s32); s32 vram_transfer_functor_impl_init(s32,M2C_UNK*,s32);
    s32 text_get_data(void *); s32 display_object_register(s32,s32,s32,s32,s32,s32,s32);
    s32 func_0204c6e4(s32,M2C_UNK*,s32); void msl_memcpy(s32,s32,s32);
    s32 delete_data_when_uploaded_functor_acquire(s32,M2C_UNK*,s32); s32 delete_data_when_uploaded_init(s32,s32,M2C_UNK*,s32,s32,s32);
    s32 var_r8,var_r11,var_r7,var_r9,var_r6,var_r4,var_r5,var_r10;
    volatile u32 sp4c;
    s32 sp48,sp44; u32 sp40,sp3c; s32 sp38,sp34; u32 sp30; s32 sp2c; u32 sp28; s32 sp24,sp20; u32 sp1c;
    void *temp_r1; s32 temp_r0;
    temp_r1=M2C_FIELD(arg1,void**,56);
    if(temp_r1!=NULL) var_r10=M2C_FIELD(M2C_FIELD(temp_r1,void**,4),s32*,20); else var_r10=0;
    var_r5=(u32)arg5>>3; var_r6=(u32)arg4>>3;
    sp4c=32;
    if(*M2C_FIELD(M2C_FIELD(arg0,void**,84),s32**,52)==4) sp4c<<=1;
    var_r4=sp4c>>3; sp48=var_r4<<5;
    if(temp_r1!=NULL) temp_r0=M2C_FIELD(M2C_FIELD(temp_r1,void**,4),u16*,2); else temp_r0=0;
    sp44=sp4c*(temp_r0&255);
    var_r9=((u32)arg6>>3)*sp4c+((u32)arg7>>3)*sp44;
    sp20=var_r6*var_r4+((var_r5*sp48)<<3); sp40=(u32)arg3>>3; sp34=ui_effect_widget_get_origin(arg0);
    if(M2C_FIELD(arg0,s32*,12)==0) {
        sp24=sp4c<<5; sp38=var_r6*sp4c+((var_r5*sp24)<<3); sprite_table_get(M2C_FIELD(arg0,void**,52),0);
        sp3c=0;
        if(sp40<=0) return;
        do {
            var_r7=(u32)arg2>>3;
            for(var_r5=0; (u32)var_r5<(u32)var_r7; var_r5++) {
                var_r8=var_r5*sp4c; var_r4=var_r8+var_r9; clean_invalidate_dcache_range(var_r10+var_r4,sp4c);
                temp_r0=display_object_size12_functor_acquire(12,&data_02144a48,329);
                if(temp_r0!=0) temp_r0=vram_transfer_functor_impl_init(temp_r0,&data_02144a48,329);
                display_object_register(46,(sp34+sp38)+var_r8,var_r10+var_r4,sp4c,0,temp_r0,text_get_data((u8*)arg1+144));
            }
            sp38+=sp24; var_r9+=sp44; sp3c++;
        } while(sp3c<sp40);
        return;
    }
    sp2c=func_0204c6e4(2048,&data_02144a48,448);
    sp1c=0;
    if(sp40>0) {
        var_r11=0; sp28=(u32)arg2>>3;
        do {
            sp30=0;
            if(sp28>0) {
                do {
                    var_r7=sp30*var_r4; var_r8=sp30*sp4c;
                    for(var_r6=0,var_r5=0;var_r5<8;var_r6+=32,var_r5++) msl_memcpy(var_r10+(var_r5*var_r4+var_r9)+var_r8,sp2c+var_r11+var_r7+var_r6,var_r4);
                    sp30++;
                } while(sp30<sp28);
            }
            var_r11+=256; var_r9+=sp44; sp1c++;
        } while(sp1c<sp40);
    }
    clean_invalidate_dcache_range(sp2c,2048);
    if((u32)arg3>0) { var_r8=0; var_r9=0; do {
        temp_r0=display_object_size12_functor_acquire(12,&data_02144a48,483); if(temp_r0!=0) temp_r0=vram_transfer_functor_impl_init(temp_r0,&data_02144a48,483);
        display_object_register(0,sp34+sp20,sp2c+var_r9,(u32)arg2>>1,0,temp_r0,&data_02144a4c);
        sp20+=sp48; var_r9+=32; var_r8++;
    } while(var_r8<(u32)arg3); }
    if(M2C_FIELD(arg0,s32*,12)==2) {
        temp_r0=delete_data_when_uploaded_functor_acquire(20,&data_02144a48,495); if(temp_r0!=0) temp_r0=delete_data_when_uploaded_init(temp_r0,sp2c,&data_02144a48,495,1,1);
        display_object_register(5,0,0,0,0,temp_r0,&data_02144a70);
    }
}
