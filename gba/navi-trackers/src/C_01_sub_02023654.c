/* identical to C_00_sub_02023664 (matched), with its names changed by decompdecomp */
typedef struct {u16 state,phase,pad[5],timer,rest[30];} Slot;
extern struct {Slot slots[4];u8 gap[0x21f0-304];u16 count;u8 gap2[199],enabled,id,gap3[39],busy;} D_03003950;
#define G D_03003950
extern void (*D_0202AF10[])(u16),(*D_0202AF00[])(u16);
void C_00_sub_02022E94(u16);
void C_00_EnqueueRepeatedValue(int,int,int);
void C_01_sub_02023654(u16 i){if(G.slots[i].timer)G.slots[i].timer--;else{G.slots[i].phase=0;G.slots[i].state=1;}}
