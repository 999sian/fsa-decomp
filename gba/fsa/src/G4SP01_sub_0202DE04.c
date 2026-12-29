/* identical to G4SE01_sub_0202EBA4 (matched), with its names changed by decompdecomp */
struct CmdBA4 {u16 cmd,pad;u32 arg,mask;};
struct GroupBA4 {u32 x,y;u8 *items[10];u8 pad[24];};
extern struct GroupBA4 D_03000C64[];
void G4SP01_sub_0202DE04(struct CmdBA4 *p){
 u32 arg=p->arg;
 struct GroupBA4 *g=&D_03000C64[arg>>16];
 int i=0;
 u8 a,b;
 switch(p->cmd){
 case 256:
 a=arg;
 while(p->mask && i<10){
 if((p->mask&1)&&g->items[i]){
 g->items[i][74]=a;
 
 }
 i++;
 p->mask>>=1;
 }
 break;
 case 258:
 a=arg;
 while(p->mask && i<10){
 if((p->mask&1)&&g->items[i]){
 g->items[i][78]=a;
 
 }
 i++;
 p->mask>>=1;
 }
 break;
 case 259:
 a=(arg&0xff00)>>8; b=arg;
 while(p->mask && i<10){
 if((p->mask&1)&&g->items[i]){
 g->items[i][80]=a;
 g->items[i][79]=b;
 }
 i++;
 p->mask>>=1;
 }
 break;
 case 257:
 a=arg;
 while(p->mask && i<10){
 if((p->mask&1)&&g->items[i]){
 g->items[i][75]=a;
 
 }
 i++;
 p->mask>>=1;
 }
 break;
 }
}
