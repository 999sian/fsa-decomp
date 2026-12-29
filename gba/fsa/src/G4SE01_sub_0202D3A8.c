typedef struct {u8 id,a,pad[2],b,c,d,e,rest[112];} Channel;
extern u8 D_02030240[];
extern u32 D_020302B8[];
extern u16 D_02030150[];
extern Channel D_03000A84[];
extern u32 D_03000030;
extern u8 D_03000014[];
extern u8 D_0300001C[];
extern u8 D_03000021;
extern u8 D_03000022;
extern u8 D_03000023;
extern u16 D_03000008[];
u8 G4SE01_sub_0202D3FC(u16 i){if(i>119)i=119; return D_02030240[i];}
u32 G4SE01_sub_0202D3A8(u8 *p,u8 a,u8 b){
 s16 i=a+48-b;
 if(i<0)i=0; else if(i>=120)i=120;
 if(!*p)return D_020302B8[i];
 else if(*p==4)return i;
 else return D_02030150[i];
}
void G4SE01_sub_0202D35C(void){
 Channel *base=D_03000A84,*p;
 int i;
 D_03000030=0;
 for(p=base,i=0;i<4;p++,i++){p->a=0;p->b=0;p->c=0;p->d=0;p->e=0;}
 base[0].id=1;base[1].id=2;base[2].id=3;base[3].id=4;
}
void G4SE01_sub_0202CF90(void){
 int i;
 u16 v;
 for(i=0;i<5;i++){D_03000014[i]=0;D_0300001C[i]=0;}
 D_03000021=0;D_03000022=0;D_03000023=0;
 v=0xffff; G4SE01_sub_0202F06C(&v,D_03000008,0x1000005);
}
