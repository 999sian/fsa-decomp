/* identical to C_00_sub_02016E38 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[64];u16 active,type;u8 gap[68];u16 state;u8 tail[26];} Record;
extern Record D_03003AF0[];
typedef void (*Handler)(Record*,u16);
extern Handler D_020272C0[];
void C_00_sub_02025F80(Record*,u16,Handler);
void C_00_sub_02016CFC(u16 i){
 Record *p=&D_03003AF0[i];
 C_00_sub_02025F80(p,i,D_020272C0[D_03003AF0[i].state]);
}
int C_01_sub_02016E28(void){
 int n=0;
 Record *p=D_03003AF0;
 Record *end=p+12;
 for(;p<end;p++)
 if(p->active && p->type==15) n++;
 return n;
}
