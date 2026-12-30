struct SlotE634 { int arg; u8 *data; int entries[14]; u16 field40; u8 active,field43; int field44; };
extern struct SlotE634 gSequenceSlots[];
void G4SE01_sub_0202E634(int id,u8 *data,int arg){
 struct SlotE634 *s=&gSequenceSlots[id];
 int i,n; s8 *base; u8 *active;
 u16 *p;
 if(s->active)G4SE01_sub_0202E728(id);
 s->data=data;
 s->arg=arg;
 s->field43=0;
 G4SE01_sub_0202E510(s);
 base=(s8*)s->data; n=*base++; base++;
 i=0;active=&s->active;
 for(p=(u16*)base;i<n;i++){
  if(p[i]){
   s->entries[i]=G4SE01_sub_0202DE9C();
   G4SE01_sub_0202DEC4(s->entries[i],s,s->data+p[i]);
  }
 }
 *active=1;
}
