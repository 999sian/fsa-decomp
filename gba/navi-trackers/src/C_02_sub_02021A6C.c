/* identical to C_00_sub_02021AC0 (matched), with its names changed by decompdecomp */
extern struct {u8 pad[0x21dc];u16 timer;u8 gap[0x105],state,b,c,tail[15],flag,more[14],enabled;} D_03003950;
#define G D_03003950
void C_02_sub_02021A6C(void){G.flag=1;}
void C_00_sub_02021AD4(void){G.enabled=1;}
void C_00_sub_02021AE8(void){G.state=0; G.b=0; G.timer=0; G.c=0;}
void C_00_sub_02021B1C(void){G.state=2;}
