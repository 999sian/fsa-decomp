/* identical to G4SE01_sub_0202DC60 (matched), with its names changed by decompdecomp */
s16 G4SE01_sub_0202CF3C(void);
void G4SE01_sub_0202E964(u16,s16);
extern u16 D_020300E0[];
void G4SE01_sub_0202CF60(void){
 s16 i=G4SE01_sub_0202CF3C();
 if(i>=0 && D_020300E0[i]&256) G4SE01_sub_0202E964(4,0);
}
typedef struct {u8 id,state; void *owner; u8 priority,pad[111];} Channel;
extern Channel D_03000A0C[];
void G4SP01_sub_0202D6B4(void*,Channel*);
#define REG(a) (*(volatile u8*)(0x04000000+(a)))
void G4SP01_sub_0202CEC0(Channel *p){
 if(p->state){
  switch(p->id){
  case 1: REG(0x63)=8; REG(0x65)=192; break;
  case 2: REG(0x69)=8; REG(0x6D)=192; break;
  case 3: REG(0x70)=0; break;
  case 4: REG(0x79)=8; REG(0x7D)=192; break;
  }
  G4SP01_sub_0202D6B4(p->owner,p);
  p->state=0;
 }
}
Channel *G4SE01_sub_0202DE2C(u8 n,u8 priority){
 Channel *p=&D_03000A0C[n];
 if(p->state==1 && priority<p->priority)return NULL;
 if(p->state)G4SP01_sub_0202CEC0(p);
 p->state=1; p->priority=priority;
 return p;
}
typedef struct {u32 a,b; void *handles[10]; u8 pad[18],active,rest[5];} Slot;
extern Slot D_03000C64[];
void G4SE01_sub_0202E4DC(void){
 int i,j;
 for(i=0;i<20;i++){
  Slot *p=&D_03000C64[i];
  p->active=0;
  for(j=9;j>=0;j--)p->handles[j]=NULL;
 }
}
