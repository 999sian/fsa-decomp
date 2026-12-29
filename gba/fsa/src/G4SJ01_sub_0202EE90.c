/* identical to G4SE01_sub_0202EB10 (matched), with its names changed by decompdecomp */
typedef struct {u16 op;u32 arg,value;} Cmd;
typedef struct {u8 pad[50];u16 v;u8 gap[13],a,b,c,d,rest[3];} Slot;
extern Slot D_03000C64[];
void G4SJ01_sub_0202E960(u32,u32);
void G4SE01_sub_0202E988(u32,u32,u32);
void G4SJ01_sub_0202EAE4(int,int);
void G4SJ01_sub_0202EB1C(u32,u8);
void G4SJ01_sub_0202EE90(Cmd *p){
 Slot *s=&D_03000C64[p->arg];
 switch(p->op){
 case 0:G4SJ01_sub_0202E960(p->arg,p->value);break;
 case 1:G4SE01_sub_0202E988(p->arg>>16,p->arg&65535,p->value);break;
 case 2:G4SJ01_sub_0202EAE4(p->arg,p->value);break;
 case 3:G4SJ01_sub_0202EB1C(p->arg,p->value);break;
 case 6:s->d=p->value;break;
 case 4:s->v=p->value;break;
 case 5:s->a=p->value;break;
 }
}
