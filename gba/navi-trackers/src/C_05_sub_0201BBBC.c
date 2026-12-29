/* identical to C_00_FindObjectIndexByType (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[64];u16 active,type;u8 gap[54];u16 phase;u8 tail[40];} NTObject164;
extern struct {u8 pad[416];NTObject164 obj[12];} D_03003950;
extern NTObject164 D_03003AF0[];
u8 C_00_sub_0201BC5C(void){unsigned i;for(i=0;i<12;i++)if(!D_03003950.obj[i].active)return i;return 255;}
u8 C_00_sub_0201BC88(void){unsigned i;for(i=0;i<12;i++)if(D_03003950.obj[i].type==7 && D_03003950.obj[i].phase!=11)return i;return 255;}
u8 C_05_sub_0201BBBC(u16 type){u16 i;for(i=0;i<12;i++)if(D_03003950.obj[i].type==type)return i;return 255;}
NTObject164 *C_00_sub_0201BCC0(void){NTObject164 *p;for(p=D_03003AF0;p<D_03003AF0+12;p++)if(p->type==7 && p->phase!=11)return p;return 0;}
