/* identical to C_00_sub_02010818 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0x2128];u16 index;u8 gap[0x15d],id;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1e0];u16 mode,state;u8 rest[0x5b],flag;} Entry;
#define PLAYER(i) ((Entry*)((u8*)s+(i)*164))
extern struct {u8 pad[0x1833],id;} D_03000C60;
typedef struct {u8 pad[0xbf4];u16 mode;} Other;
void C_02_sub_020107C4(void){
 u16 i;
 if(D_03003950.id==D_03000C60.id){
 for(i=0;i<16;i++) {State *s=&D_03003950; PLAYER(i)->mode=0;}
 for(i=0;i<16;i++) ((Other*)((u8*)&D_03003950+i*60))->mode=0;
 }
}
