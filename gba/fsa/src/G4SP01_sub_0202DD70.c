/* identical to G4SE01_sub_0202EB10 (matched), with its names changed by decompdecomp */
typedef struct {u16 op;u32 arg,value;} Cmd;
typedef struct {u8 pad[50];u16 v;u8 gap[13],a,b,c,d,rest[3];} Slot;
extern Slot D_03000C64[];
void G4SP01_sub_0202D840(u32,u32);
void G4SP01_sub_0202D868(u32,u32,u32);
void G4SP01_sub_0202D9C4(int,int);
void G4SP01_sub_0202D9FC(u32,u8);
void G4SP01_sub_0202DD70(Cmd *p){
 Slot *s=&D_03000C64[p->arg];
 switch(p->op){
 case 0:G4SP01_sub_0202D840(p->arg,p->value);break;
 case 1:G4SP01_sub_0202D868(p->arg>>16,p->arg&65535,p->value);break;
 case 2:G4SP01_sub_0202D9C4(p->arg,p->value);break;
 case 3:G4SP01_sub_0202D9FC(p->arg,p->value);break;
 case 6:s->d=p->value;break;
 case 4:s->v=p->value;break;
 case 5:s->a=p->value;break;
 }
}
