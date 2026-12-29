typedef struct {int x,y;u8 a[40];u16 dx,pad,dy;u8 b[124];u16 flags;u8 c[60];u16 tx,ty,z,v;u8 d[203],state,e,dir,f[22],mode,g[4],bit,h[25],other,tail[92];} PlayerB;
extern PlayerB D_03002FF0[];
extern u8 D_03003950[];
extern u16 D_02026874[],D_020268C4[];
void C_00_sub_0200728C(void);
void C_00_sub_0200AD68(int,u16,u16);
void C_00_sub_0200BAD4(void);
void C_00_sub_0200B4D4(u16 n){
u8 i=D_03003950[0x2287];C_00_sub_0200728C();
D_03002FF0[i].tx=(D_03002FF0[i].x>>8)+D_02026874[n/2];
D_03002FF0[i].ty=(D_03002FF0[i].y>>8)+D_020268C4[n/2];
C_00_sub_0200AD68(1,D_03002FF0[i].tx,D_03002FF0[i].ty);}
void C_00_sub_0200B7B0(u16 i){
PlayerB *base=D_03002FF0,*p=base+i;p->mode=1;if(p->flags&2)p->mode=2;}
void C_00_sub_0200B1F0(u16 n){
u8 i=D_03003950[0x2287];u16 v;
if(n)v=D_03002FF0[i].dy;else v=D_03002FF0[i].dx;
if((s16)v>=0)v=-v;D_03002FF0[i].v=v;}
void C_00_sub_0200BBD4(void){
u8 i=D_03003950[0x2287];PlayerB *base=D_03002FF0,*p=base+i;
C_00_sub_0200B4D4((p->dir+36)*2);p->bit=p->flags&1;
if(!(p->flags&1)){p->state=0;p->other=0;}else C_00_sub_0200BAD4();}
