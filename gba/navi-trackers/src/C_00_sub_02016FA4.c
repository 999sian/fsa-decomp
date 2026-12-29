typedef struct {u8 pad[64];u16 active,type;u8 gap[68];u16 state;u8 tail[26];} Record;
extern Record D_03003AF0[];
typedef void (*Handler)(Record*,u16);
extern Handler D_020272C0[];
void C_00_sub_02025F80(Record*,u16,Handler);
void C_00_sub_02016CFC(u16 i){
 Record *p=&D_03003AF0[i];
 C_00_sub_02025F80(p,i,D_020272C0[p->state]);
}
int C_00_sub_02016E38(void){
 int n=0;
 Record *p;
 for(p=D_03003AF0;p<&D_03003AF0[12];p++)
 if(p->active && p->type==15) n++;
 return n;
}
void C_00_sub_02016B0C(void){}
void C_00_sub_02016FA4(void){}
