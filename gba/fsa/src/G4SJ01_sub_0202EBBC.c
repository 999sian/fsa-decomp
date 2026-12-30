typedef struct {u16 type;u32 a,b;} Entry;
extern Entry *D_03000284,*D_03000288,*D_0300028C,*D_03000290,D_03000050[];
#define head D_03000284
#define tail D_03000288

Entry *G4SJ01_sub_0202EBBC(void){Entry *p=head;if(p==D_0300028C)return NULL;if(++head==D_03000290)head=D_03000050;return p;}
