typedef struct {u16 type;u32 a,b;} Entry;
extern Entry *D_03000284,*D_03000288,*D_0300028C,*D_03000290,D_03000050[];
#define head D_03000284
#define tail D_03000288

void G4SP01_QueueSequenceStart(u16 a,u16 b,u16 c){Entry *p=tail;p->type=1;p->a=((u32)a<<16)|b;p->b=c;G4SP01_sub_0202DA34();}
