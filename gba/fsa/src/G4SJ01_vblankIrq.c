/* identical to G4SE01_vblankIrq (matched), with its names changed by decompdecomp */
void G4SJ01_sub_0202F3E8(const void *, void *, u32);
void G4SJ01_sub_02027A74(u8);
void G4SJ01_sub_020270EC(void);
typedef struct {u8 *src,*dst;} Pair;
extern Pair D_03005720[],D_03005728[];
typedef struct {u16 h[22];u8 a,b,pad[2],x30,x31,x32,y[7],x3a,x3b,x3c,z[9],x46,x47;union {u8 raw;struct {u8 ready:1,rest:3,pal:1,more:3;} __attribute__((packed)) bits;} __attribute__((packed)) flags;struct {u8 bank:1,active:1,frame:2;} __attribute__((packed)) anim;} State;
extern State D_030014F0;
#define S D_030014F0
#define B(i) (S.x##i)
#define C(a,b,c) G4SJ01_sub_0202F3E8((void*)0x##a,(void*)0x##b,0x##c)
#define H(a) (*(vu16*)0x040000##a)
#define W(a) (*(vu32*)0x040000##a)
void G4SJ01_vblankIrq(void){
int i; Pair *entry;
G4SJ01_sub_0202D5CC(); W(B8)=0; W(DC)=0; G4SE01_sub_02025F0C();
if(S.flags.raw&1){
if(!(B(47)&64)){
C(03001F60,07000000,100);
for(i=0;i<B(30);i++){
entry=&D_03005720[2*i];
G4SJ01_sub_0202F3E8(entry->src,entry->dst,16);G4SJ01_sub_0202F3E8(entry->src+1024,entry->dst+1024,16);
}}
else{
C(030038A0,07000000,100);
for(i=0;i<B(31);i++){
entry=&D_03005728[2*i];
G4SJ01_sub_0202F3E8(entry->src,entry->dst,16);G4SJ01_sub_0202F3E8(entry->src+1024,entry->dst+1024,16);
}}
if(!(B(47)&128)){
if((B(47)&48)!=16){
if(S.flags.raw&8){C(02031000,0600C000,800);C(0203E000,0600E000,800);}
G4SJ01_sub_02029274();}
if(S.flags.raw&16){
if((B(47)&48)&&B(3c)==4){C(03004700,05000000,80);C(03002360,05000200,80);}
else if(B(32)==1||(S.flags.raw&160)!=32){C(03001540,05000000,80);C(03001220,05000200,80);}
else{C(03004D10,05000000,80);C(030044B0,05000200,80);}
S.flags.bits.pal=0;}}
S.flags.bits.ready=0;}
if(B(47)&48){G4SJ01_sub_02027A74(2);G4SJ01_sub_02027A74(3);}
C(03003CA0,06009000,200);
H(14)=S.h[14];H(00)=S.h[0];H(4C)=S.h[1];H(50)=S.h[2];H(52)=S.b<<8|S.a;H(54)=S.h[3];
if(B(46)&128){
{vu32 *dma=(vu32*)0x040000B0;
dma[0]=0x02030D82+320*S.anim.bank;dma[1]=0x0400001C;dma[2]=0xA2600001;dma[2];}
{vu32 *dma=(vu32*)0x040000D4;
dma[0]=0x02030D82+320*S.anim.bank;dma[1]=0x04000018;dma[2]=0xA2600001;dma[2];}
}
B(3a)+=32;
if(S.anim.active&&++B(3b)>9){B(3b)=0;S.anim.frame++;G4SJ01_sub_0202F3E8((u8*)0x02030C80+64*S.anim.frame,(void*)0x06000200,16);}
*(vu16*)0x04000202=1;*(vu16*)0x04000202=2;
G4SJ01_sub_0202D5D0();G4SJ01_sub_020270EC();G4SJ01_sub_0202D19C();
}
