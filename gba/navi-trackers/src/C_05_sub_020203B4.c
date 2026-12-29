/* identical to C_00_sub_02020418 (matched), with its names changed by decompdecomp */
extern struct Scene {u8 pad[0x22ab],a,state,timer,flag;} D_03003950;
extern struct System {u8 pad[2048]; u16 flags,b[4],c,d,value; u8 rest[0x1833-0x810],index;} D_03000C60;
extern struct Player {u8 pad[400];u16 val;u8 rest[170],status,end[27];} D_03002FF0[];
extern void (*D_0202AA08[])(void);
void C_00_CallViaR0(void (*)(void));
void C_00_CpuSet(const void *,void *,u32);
void C_00_sub_02025F50(const void *,void *);
extern u16 D_02038800[];
extern u8 D_0202B010[];
#define S D_03003950
#define G D_03000C60
void C_00_sub_0202039C(void){
 u8 state=S.state,status;
 S.flag=1;
 C_00_CallViaR0(D_0202AA08[state]);
 status=D_03002FF0[G.index].status;
 if(status && status!=3 && (G.flags&2048)) G.flags^=2048;
}
void C_05_sub_020203B4(void){ S.a=0; S.state=0; S.timer=0; }
void C_00_sub_020204EC(void){
 u16 fill=D_02038800[0];
 C_00_CpuSet(&fill,(void*)0x60032c0,0x1000040);
 C_00_sub_02025F50(D_0202B010,(void*)0x600e000);
 S.state++;
}
void C_00_sub_02020538(void){
 if(++S.timer>=160){
 S.timer=0;
 G.c=255;
 D_03002FF0[G.index].val=G.value;
 S.state++;
 }
}
