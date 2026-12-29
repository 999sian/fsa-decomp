/* identical to L_01_UpdateKeys (matched), with its names changed by decompdecomp */
extern u8 D_03000C60[],D_0203AE14[],D_03001672[];
extern struct State {u16 pad[952];u16 value;} D_03003080;
typedef struct {u32 a,b;} Entry;
void L_01_sub_0203AB94(const void *,void *,u32);
void L_01_sub_0203AB90(const void *,void *,u32);
void L_01_sub_020353B8(void){
 u8 *p=D_03000C60,*dst;
 if(p[0x1834]) p+=1024;
 *(Entry*)p=*(const Entry*)0x0203AC34;
 dst=p+8;
 L_01_sub_0203AB94(p,dst,0x4000006);
 dst=p+32;
 L_01_sub_0203AB90(p,dst,248);
}
void L_02_sub_02035428(void){
 u16 k=~*(volatile u16*)0x4000130;
 u16 *p=(u16*)&D_03003080;
 u16 hit=k & ~p[923];
 p[924]=hit;
 p[923]=k;
}
void L_01_sub_020356D8(void){}
void L_01_sub_020356DC(void){
 u16 z;
 u8 *p;
 D_03003080.value=0;
 p=D_03001672;
 L_01_sub_0203AB94(D_0203AE14,p,256);
 z=0;
 L_01_sub_0203AB94(&z,p+1536,0x1000200);
 L_01_sub_0203AB94(p-512,p+512,512);
}
