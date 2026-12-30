typedef struct {u16 type;u32 a,b;} Entry;
extern Entry *D_03000284,*D_03000288,*D_0300028C,*D_03000290,D_03000050[];
#define head D_03000284
#define tail D_03000288

void G4SE01_sub_0202E88C(u16 a,u16 b){Entry *p=tail;p->type=0;p->a=a;p->b=b;G4SE01_sub_0202E7D4();}
