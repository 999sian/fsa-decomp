/* identical to C_00_sub_02023A20 (matched), with its names changed by decompdecomp */
void C_00_sub_02025F7C(u16,void (*)(u16));
typedef struct {u16 state,phase,pad[5],timer,rest[30];} Slot;
extern struct {Slot slots[4];u8 gap[0x21f0-304];u16 count;u8 gap2[199],enabled,id,gap3[39],busy;} D_03003950;
#define G D_03003950
extern void (*D_0202AF10[])(u16),(*D_0202AF00[])(u16);
void C_00_sub_02022E94(u16);
void C_01_sub_02020AF4(int,int,int);
void C_00_sub_020238DC(u16 i){if(!G.busy)C_00_sub_02025F7C(i,D_0202AF10[G.slots[i].state]);}
void C_00_sub_020238A8(u16 i){C_00_sub_02025F7C(i,D_0202AF00[G.slots[i].phase]);C_00_sub_02022E94(i);}
void C_01_sub_02023A10(void){u32 n=G.count;if(G.enabled){if(++n>=180){n=0;C_01_sub_02020AF4(0x265,G.id,1);}}else n=0;G.count=n;}
void C_00_sub_02023664(u16 i){Slot *p=G.slots+i;if(p->timer)p->timer--;else{p->phase=0;p->state=1;}}
