/* identical to C_00_sub_02010888 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0x2128];u16 index;u8 gap[0x15d],id;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1e0];u16 mode,state;u8 rest[0x5b],flag;} Entry;
#define PLAYER(i) ((Entry*)((u8*)&D_03003950+(i)*164))
extern void (*D_020286B0[])(void);
void C_00_sub_020109D8(void){
 u16 state=PLAYER(D_03003950.index)->state;
 C_00_CallViaR0(D_020286B0[state]);
}
extern void (*D_020285D8[])(u16);
void C_00_sub_020106BC(u16,u16);
void C_00_sub_020108D0(u16 i){
 u16 state;
 PLAYER(i)->mode=2;
 state=PLAYER(i)->state;
 if(PLAYER(i)->flag) C_00_sub_020105D8(i);
 else {C_00_sub_020106BC(state,i); C_00_sub_02025F7C(i,D_020285D8[state]);}
}
void L_04_sub_02038CD4(void);
void L_02_sub_02035E50(void){L_04_sub_02038CD4();}
extern struct {u8 pad[0x1833],id;} D_03000C60;
typedef struct {u8 pad[0xbf4];u16 mode;} Other;
void C_00_sub_02010818(void){
 u16 i;
 if(D_03003950.id==D_03000C60.id){
 for(i=0;i<16;i++) PLAYER(i)->mode=0;
 for(i=0;i<16;i++) ((Other*)((u8*)&D_03003950+i*60))->mode=0;
 }
}
