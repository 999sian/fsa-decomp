typedef struct {u16 op;u32 arg,mask;} Cmd;
void G4SE01_sub_0202E764(int,int);
void G4SE01_sub_0202E79C(u32,u8);
void G4SE01_sub_0202ECC0(Cmd *p){
 int i=0;
 switch(p->op){
 case 0x200:
  while(p->mask && i<20){
   if(p->mask&1)G4SE01_sub_0202E764(i,p->arg);
   i++;p->mask>>=1;
  }
  break;
 case 0x201:
  while(p->mask && i<20){
   if(p->mask&1)G4SE01_sub_0202E79C(i,p->arg);
   i++;p->mask>>=1;
  }
  break;
 }
}
