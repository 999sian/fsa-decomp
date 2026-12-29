/* identical to C_00_sub_02021E94 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[20];u16 field14;u8 gap[42];u8 field40,rest[3],field44,gap45[2],field47,pad48[4];} C00SlotFlags;
extern struct {C00SlotFlags slots[4];u8 pad[0x22d6-304];u8 flag;} D_03003950;
void C_02_sub_02021E40(void){u16 i;D_03003950.flag=1;for(i=0;i<4;i++)D_03003950.slots[i].field14=1;}
