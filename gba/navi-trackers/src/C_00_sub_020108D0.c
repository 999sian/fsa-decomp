typedef struct {u8 pad[0x2128];u16 index;u8 gap[0x15d],id;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1e0];u16 mode,state;u8 rest[0x5b],flag;} Entry;
#define PLAYER(i) ((Entry*)((u8*)s+(i)*164))
extern void (*D_020285D8[])(u16);
void C_00_sub_020106BC(u16,u16);
void C_00_sub_020108D0(u16 i){
 State *s=&D_03003950;
 u16 state;
 PLAYER(i)->mode=2;
 state=PLAYER(i)->state;
 if(PLAYER(i)->flag) C_00_sub_020105D8(i);
 else {C_00_sub_020106BC(state,i); C_00_sub_02025F7C(i,D_020285D8[state]);}
}
extern struct {u8 pad[0x1833],id;} D_03000C60;
typedef struct {u8 pad[0xbf4];u16 mode;} Other;
void C_00_sub_02010818(void){
 State *s=&D_03003950;
 u16 i;
 if(s->id==D_03000C60.id){
 for(i=0;i<16;i++) PLAYER(i)->mode=0;
 for(i=0;i<16;i++) ((Other*)((u8*)&D_03003950+i*60))->mode=0;
 }
}
