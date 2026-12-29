/* identical to G4SE01_sub_0202ECC0 (matched), with its names changed by decompdecomp */
typedef struct {u16 op;u32 arg,mask;} Cmd;
void G4SJ01_sub_0202EAE4(int,int);
void G4SJ01_sub_0202EB1C(u32,u8);
void G4SJ01_sub_0202F040(Cmd *p){
 int i=0;
 switch(p->op){
 case 0x200:
  while(p->mask && i<20){
   if(p->mask&1)G4SJ01_sub_0202EAE4(i,p->arg);
   i++;p->mask>>=1;
  }
  break;
 case 0x201:
  while(p->mask && i<20){
   if(p->mask&1)G4SJ01_sub_0202EB1C(i,p->arg);
   i++;p->mask>>=1;
  }
  break;
 }
}
