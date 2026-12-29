/* identical to C_00_sub_02021EC8 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[20];u16 field14;u8 gap[42];u8 field40,rest[3],field44,gap45[2],field47,pad48[4];} C00SlotFlags;
extern C00SlotFlags D_03003950[];
void C_02_sub_02021E74(void){u16 i;for(i=0;i<4;i++)D_03003950[i].field47=1;}
void C_00_sub_02021EF0(void){}
void C_00_sub_02021EF4(void){u16 i;for(i=0;i<4;i++)D_03003950[i].field44=1;}
void C_00_sub_02021E94(void){u16 i;((u8*)D_03003950)[0x22d6]=1;for(i=0;i<4;i++)D_03003950[i].field14=1;}
