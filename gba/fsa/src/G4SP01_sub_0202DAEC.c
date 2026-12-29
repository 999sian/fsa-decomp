/* identical to G4SE01_sub_0202E88C (matched), with its names changed by decompdecomp */
typedef struct {u16 type;u32 a,b;} Entry;
extern Entry *D_03000284,*D_03000288,*D_0300028C,*D_03000290,D_03000050[];
#define head D_03000284
#define tail D_03000288
void G4SE01_sub_0202E878(void){D_0300028C=tail;}
void G4SP01_sub_0202DAEC(u16 a,u16 b){Entry *p=tail;p->type=0;p->a=a;p->b=b;G4SP01_sub_0202DA34();}
void G4SE01_sub_0202E8B0(u16 a,u16 b,u16 c){Entry *p=tail;p->type=1;p->a=((u32)a<<16)|b;p->b=c;G4SP01_sub_0202DA34();}
Entry *G4SE01_sub_0202E83C(void){Entry *p=head;if(p==D_0300028C)return NULL;if(++head==D_03000290)head=D_03000050;return p;}
