/* identical to G4SE01_sub_0202E634 (matched), with its names changed by decompdecomp */
void G4SP01_sub_0202D988(int);
struct SlotE634 { int arg; u8 *data; int entries[14]; u16 field40; u8 active,field43; int field44; };
extern struct SlotE634 D_03000C64[];
void G4SP01_sub_0202D894(int id,u8 *data,int arg){
 struct SlotE634 *s=&D_03000C64[id];
 int i,n; s8 *base; u8 *active;
 u16 *p;
 if(s->active)G4SP01_sub_0202D988(id);
 s->data=data;
 s->arg=arg;
 s->field43=0;
 G4SP01_sub_0202D770(s);
 base=(s8*)s->data; n=*base++; base++;
 i=0;active=&s->active;
 for(p=(u16*)base;i<n;i++){
  if(p[i]){
   s->entries[i]=G4SP01_sub_0202D0FC();
   G4SP01_sub_0202D124(s->entries[i],s,s->data+p[i]);
  }
 }
 *active=1;
}
