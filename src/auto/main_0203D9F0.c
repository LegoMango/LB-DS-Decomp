/* 32 functions from 0x0203D6D0 to 0x0203E620 (main), found by ds-decomp. */
#include "common.h"

void field_reload_set_slot_state(void *arg0, s32 arg1);
void input_reset_held_keys(void);

// Same execution as the original; the remaining differences are register allocation.

void button_input_task(void) {
 extern M2C_UNK data_02153720; extern u16 data_02127f5c[];
 extern u8 data_02153754[]; extern u16 data_0215373c[];
 u16 keys[12], *src, *dst; u32 active, sound, value, i; u16 changed, cur, held, bit; u16 cnt;
 M2C_FIELD(&data_02153720,u16 *,6)=M2C_FIELD(&data_02153720,u16 *,4);
 changed=((*(volatile u16 *)0x04000130|*(volatile u16 *)0x027FFFA8)^12287)&12287; M2C_FIELD(&data_02153720,u16 *,4)=changed;
 src=data_02127f5c; dst=keys; i=6;
 do { dst[0]=src[0]; dst[1]=src[1]; dst+=2; src+=2; } while(--i);
 changed=M2C_FIELD(&data_02153720,u16 *,6)^changed;
 for(i=0;i<12;i++){
 bit=keys[i]; cur=M2C_FIELD(&data_02153720,u16 *,4); held=M2C_FIELD(&data_02153720,u16 *,2); active=(cur&bit)!=0;
 if(held&bit){if(!active)M2C_FIELD(&data_02153720,u16 *,2)=held&~bit;}
 else if(bit&changed){if(active)data_02153754[i]=7;data_0215373c[i]=0;sound=func_020097f8();value=create_button_event(bit,active,0,0);func_020099e4(sound,value);}
 else if(active){if(data_02153754[i]==0){sound=func_020097f8();value=create_button_event(bit,0,1,data_0215373c[i]);func_020099e4(sound,value);data_02153754[i]=7;}else data_02153754[i]--;data_0215373c[i]++;cnt=data_0215373c[i];if(cnt==30){sound=func_020097f8();value=create_button_event(bit,0,0,cnt);func_020099e4(sound,value);}}
 }
 if(M2C_FIELD(&data_02153720,u8 *,1)){sound=func_020097f8();value=create_button_event(8,M2C_FIELD(&data_02153720,u8 *,0),0,0);func_020099e4(sound,value);M2C_FIELD(&data_02153720,u8 *,0)=M2C_FIELD(&data_02153720,u8 *,0)==0;}
}
