s16 G4SE01_sub_0202CF3C(void);
void G4SE01_sub_0202E964(u16,s16);
extern u16 D_020300E0[];

typedef struct {u8 id,state; void *owner; u8 priority,pad[111];} Channel;
extern Channel D_03000A0C[];
void G4SE01_sub_0202E454(void*,Channel*);
#define REG(a) (*(volatile u8*)(0x04000000+(a)))
void G4SE01_stopPsgChannel(Channel *p){
 if(p->state){
  switch(p->id){
  case 1: REG(0x63)=8; REG(0x65)=192; break;
  case 2: REG(0x69)=8; REG(0x6D)=192; break;
  case 3: REG(0x70)=0; break;
  case 4: REG(0x79)=8; REG(0x7D)=192; break;
  }
  G4SE01_sub_0202E454(p->owner,p);
  p->state=0;
 }
}
