/* identical to L_01_sub_020366A0 (matched), with its names changed by decompdecomp */
typedef struct {u32 data[6]; u8 pad[0x36f-24]; volatile u8 flags; u8 gap[5],enabled;} Link;
extern Link D_030024B0;
extern u8 D_03002D80[];
extern volatile u32 D_0300249C;
void C_01_sub_02020778(u32 *src){
u32 *dst; int i; switch(D_03002D80[0x253]){
case 0:D_03002D80[0x253]=1;
case 1:{
Link *p=&D_030024B0; volatile u32 *irq=&D_0300249C;
dst=p->data;
for(i=6;--i>=0;) *dst++=*src++;
p->flags = 0;
if(p->enabled) *(u32*)((u8*)p+0x2d8)=0xfcfcfc00;
*irq|=128;
*(volatile u16*)0x4000200|=128;
}
}}
