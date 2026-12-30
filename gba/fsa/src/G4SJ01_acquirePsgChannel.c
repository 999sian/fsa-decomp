extern u16 D_020300E0[];

typedef struct {u8 id,state; void *owner; u8 priority,pad[111];} Channel;
extern Channel D_03000A0C[];
#define REG(a) (*(volatile u8*)(0x04000000+(a)))
void G4SJ01_stopPsgChannel(Channel *p);
Channel *G4SJ01_acquirePsgChannel(u8 n,u8 priority){
 Channel *p=&D_03000A0C[n];
 if(p->state==1 && priority<p->priority)return NULL;
 if(p->state)G4SJ01_stopPsgChannel(p);
 p->state=1; p->priority=priority;
 return p;
}
