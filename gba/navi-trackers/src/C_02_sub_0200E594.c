/* identical to C_00_sub_0200E5E8 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[226];u16 timer;u8 gap[20];u16 state;u8 gap2[90];u16 mode;u8 gap3[110];u8 phase;u8 gap4[106];u8 substate;u8 tail[40];} NTPlayer;
extern NTPlayer D_03002FF0[];
extern u8 D_03003950[];
typedef struct {u8 pad[0x80e];u16 timer;u8 gap[0x1023];u8 index;} Sync;
extern Sync D_03000C60;
void C_02_sub_0200E594(u16 i){if(++D_03002FF0[i].timer>30){D_03002FF0[i].state=1;D_03002FF0[i].mode=0;}if(i==D_03000C60.index)D_03000C60.timer=D_03002FF0[i].timer;}
