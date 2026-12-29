/* identical to G4SE01_sub_0202D35C (matched), with its names changed by decompdecomp */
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
void G4SJ01_sub_0202D6DC(void){
 Channel *base; u8 *p;
 int i;
 D_03000030=0;
 base=D_03000A84;
 for(i=0;i<4;i++){base[i].a=0;base[i].b=0;base[i].c=0;base[i].d=0;base[i].e=0;}
 base[0].id=1;base[1].id=2;base[2].id=3;base[3].id=4;
}
void G4SE01_sub_0202CF90(void){
 int i;
 vu16 v;
 for(i=0;i<5;i++){D_03000014[i]=0;D_0300001C[i]=0;}
 D_03000023=D_03000021=0; D_03000022=0;
 v=0xffff; G4SE01_sub_0202F06C(&v,D_03000008,0x1000005);
}
