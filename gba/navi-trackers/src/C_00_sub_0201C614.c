extern struct {u8 pad[0x1ac4]; u16 mode,gap[31],values[4];u8 rest[0x2287-0x1b0c],id;} D_03003950;
extern u16 D_0202A7F0[];
typedef struct {u8 pad[314];u16 timer;u8 gap[135],state,x,dir,flag,a[6],id,b[13],v,w,c[12],z,d[29],saved,tail[80];} Actor;
extern Actor D_03002FF0[];
u8 C_00_sub_0201A290(int,int);
void C_00_sub_0201C4DC(u8);
void C_00_sub_0201C614(u16 n){
u8 i=D_03003950.id;
Actor *base,*p;
D_03003950.mode=2;
if(!C_00_sub_0201A290(7,3)){
base=D_03002FF0; p=base+i;
C_00_sub_0201C4DC(p->id);
D_03003950.values[i]=D_0202A7F0[n];
p->timer=0;
p->w=0;
p->flag=0;
p->saved=p->dir;
p->v=0;
p->z=0;
p->state=12;
}
}
