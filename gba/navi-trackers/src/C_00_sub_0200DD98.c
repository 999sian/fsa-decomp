typedef struct {int x,y;u8 pad[116];u16 time;u8 gap[327];u8 dir,frame,unk,anim;u8 tail[143];} ActorDD;
extern ActorDD D_03002FF0[];
extern u8 D_02026AC0[];
extern s16 D_02026ABC[];
void C_00_sub_0200DD98(u16 i){
D_03002FF0[i].anim=11;
{u8 f=D_03002FF0[i].frame&1;u8 duration=D_02026AC0[f];if(++D_03002FF0[i].time>=duration){
D_03002FF0[i].time=0;
D_03002FF0[i].frame++;}}
if(D_03002FF0[i].frame>3)D_03002FF0[i].frame=0;
{u8 dir=D_03002FF0[i].dir&1;D_03002FF0[i].y+=D_02026ABC[dir];}}
