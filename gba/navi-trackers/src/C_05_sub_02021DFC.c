/* identical to C_00_sub_02021E60 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[18];u16 value;u8 gap[52],flag,tail[3];} Slot76;
extern Slot76 D_03003950[];
void C_05_sub_02021DFC(void){u16 i;for(i=0;i<4;i++)if(!D_03003950[i].flag){D_03003950[i].flag=1;D_03003950[i].value=1;}}
void C_00_sub_02021E28(void){u16 i;((u8*)D_03003950)[0x22d4]=1;for(i=0;i<4;i++)D_03003950[i].flag=0;}
