/* identical to C_00_sub_02020D34 (matched), with its names changed by decompdecomp */
extern u16 D_03002FF0[],D_03003950[];
extern u8 D_03000C60[],D_03002FD1[];
typedef struct {u8 pad[304];u32 queue[64];u8 gap[33],write,read;} Queue;
extern Queue D_03002D80;
#define q D_03002D80
#define id D_03000C60[0x1833]
void C_00_sub_02020E74(void){}
void C_02_sub_02020CE0(u16 *p){
 u16 a=*p++,b=*p++,c=*p++,d=*p;
 a&=~D_03002FF0[109];b&=~D_03002FF0[409];
 c&=~D_03002FF0[709];d&=~D_03002FF0[1009];
 D_03002FF0[110]=a|0xfc00;D_03002FF0[410]=b|0xfc00;
 D_03002FF0[710]=c|0xfc00;D_03002FF0[1010]=d|0xfc00;
}
u16 C_00_sub_02020B5C(void){
 u16 *p=&D_03003950[0xd82+id],v;
 if(*p){v=*p;*p=0;return v;}
 if(q.read!=q.write){v=q.queue[q.read];q.queue[q.read]=0;q.read=(q.read+1)&63;return v;}
 return 0;
}
void C_00_EnqueueRepeatedValue(u16 v,u16 player,u8 n){
 u8 i;
 if(player==id)for(i=0;i<n;i++){
 ((u32*)(D_03002FD1-289))[*D_03002FD1]=v;
 *D_03002FD1=(*D_03002FD1+1)&63;
 }
}
