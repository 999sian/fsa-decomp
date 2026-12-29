/* identical to C_00_sub_02011344 (matched), with its names changed by decompdecomp */
extern u8 D_030053D4[], D_03003950[];
extern u8 D_02030F4C[][4], D_03002FF0[][600];
#define H(p,o) (*(u16 *)((p)+(o)))
#define W(p,o) (*(s32 *)((p)+(o)))
int C_00_sub_02011594(int);
int C_00_sub_02011670(int a){
 u8 *p=D_030053D4;
 int i=H(p,0x6a4)*164;
 int r;
 H(p,0x694)=(W(p-0x18d8,i)>>8)+H(p,0);
 H(p,0x696)=(W(p-0x18d4,i)>>8)+H(p,4);
 r=C_00_sub_02011594(a);
 if(r && W(p-0x18d0,i)<-2048) r=0;
 return r;
}
int C_00_sub_02011770(int i,int a){
 u8 *p=D_030053D4;
 u8 *q=D_02030F4C[H(p+i*164,-0x18aa)&1023];
 H(p,0)=q[0]; H(p,4)=q[2]; H(p,8)=q[1]; H(p,12)=q[3];
 return C_00_sub_02011670(a);
}
void C_00_sub_02011558(u16 i){
 u8 *p=D_03003950;
 W(p+0x1ac,i*164)=W(p,0x107c);
 W(p+0x1b0,i*164)=W(p,0x1080);
}
void C_02_sub_020112F0(void){
 u8 *p=D_03003950,*q=D_03002FF0[p[0x2287]];
 if((u16)(W(q,48)|W(q,52)) && q[0x1c3]!=23 && H(H(p,0x2128)*164+p,0x1e2)!=1){
 W(q,0)=W(q,12); W(q,4)=W(q,16);
 }
}
