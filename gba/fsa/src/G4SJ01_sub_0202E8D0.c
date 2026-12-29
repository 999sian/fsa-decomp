/* identical to G4SE01_sub_0202E550 (matched), with its names changed by decompdecomp */
void G4SJ01_sub_0202EAA8(int);
struct SlotE550 {int arg; u8 *data; int entries[10]; int field30; u16 value,delta,target,count; u8 pad[6],active,field43; int field44;};
extern struct SlotE550 D_03000C64[];
u8 G4SJ01_sub_0202E348(int);
void G4SJ01_sub_0202E8D0(void){
 int i,j,any;
 for(i=0;i<20;i++){
 struct SlotE550 *s=&D_03000C64[i];
 if(!s->active)continue;
 if(!s->count){
 if(s->active==2){G4SJ01_sub_0202EAA8(i);continue;}
 }else{
 s->value+=s->delta;
 if(!--s->count)s->value=s->target;
 }
 any=0;
 for(j=0;j<10;j++){
 if(s->entries[j]){
 if(!G4SJ01_sub_0202E348(s->entries[j]))any=1;
 else s->entries[j]=0;
 }
 }
 if(!any)G4SJ01_sub_0202EAA8(i);
 }
}
