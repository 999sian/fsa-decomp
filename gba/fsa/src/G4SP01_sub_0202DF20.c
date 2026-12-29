/* identical to G4SE01_sub_0202ECC0 (matched), with its names changed by decompdecomp */
typedef struct {u16 op;u32 arg,mask;} Cmd;
void G4SP01_sub_0202D9C4(int,int);
void G4SP01_sub_0202D9FC(u32,u8);
void G4SP01_sub_0202DF20(Cmd *p){
 int i=0;
 switch(p->op){
 case 0x200:
  while(p->mask && i<20){
   if(p->mask&1)G4SP01_sub_0202D9C4(i,p->arg);
   i++;p->mask>>=1;
  }
  break;
 case 0x201:
  while(p->mask && i<20){
   if(p->mask&1)G4SP01_sub_0202D9FC(i,p->arg);
   i++;p->mask>>=1;
  }
  break;
 }
}
