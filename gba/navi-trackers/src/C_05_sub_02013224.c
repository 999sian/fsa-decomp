/* identical to C_00_sub_02013288 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0x2128];u16 index;} State;
extern State D_03003950;
typedef struct {u8 pad[0x212];u16 flag, gap[4], value, gap2[5], count;} Entry;
void C_05_sub_02013224(void){Entry *p=(Entry*)((u8*)&D_03003950+D_03003950.index*0xa4);
p->value=48;
if(p->flag) p->value=0x800;
++p->count;}
void C_00_sub_02013258(void){Entry *p=(Entry*)((u8*)&D_03003950+D_03003950.index*0xa4);
p->value=16;
++p->count;}
