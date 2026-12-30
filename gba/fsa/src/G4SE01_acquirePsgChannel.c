s16 G4SE01_sub_0202CF3C(void);
void G4SE01_sub_0202E964(u16,s16);
extern u16 D_020300E0[];

typedef struct {u8 id,state; void *owner; u8 priority,pad[111];} Channel;
extern Channel D_03000A0C[];
void G4SE01_unlinkTrackVoice(void*,Channel*);
#define REG(a) (*(volatile u8*)(0x04000000+(a)))
void G4SE01_stopPsgChannel(Channel *p);
Channel *G4SE01_acquirePsgChannel(u8 n,u8 priority){
 Channel *p=&D_03000A0C[n];
 if(p->state==1 && priority<p->priority)return NULL;
 if(p->state)G4SE01_stopPsgChannel(p);
 p->state=1; p->priority=priority;
 return p;
}
