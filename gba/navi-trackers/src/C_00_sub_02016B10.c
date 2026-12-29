typedef struct {int pad[3],x,y,z; s16 dx,dy; u8 gap[30]; u16 mode; u8 rest[54]; u16 speed,unk[5],flag;} Mover;
extern u16 D_0202D2DA[];
u16 C_08_sub_02016184(Mover*);
u16 C_08_sub_0201601C(Mover*,int);
void C_00_sub_02016A60(u16,u16);
void C_00_sub_02016B10(Mover *p,u16 id){
u16 hit=C_08_sub_02016184(p);
u16 old,step;
u32 x;
if(hit){C_00_sub_02016A60(id,hit-1);return;}
old=p->mode;
p->mode=12;
if(C_08_sub_0201601C(p,1)){
p->speed+=16;
if(p->speed>=208)p->speed=208;
}else{
p->speed-=16;
if(p->speed<128)p->speed=128;
}
p->mode=old;
step=p->speed;
if(p->dx<0)step=-step;
p->x+=(s16)step;
step=p->speed;
if(p->dy<0)step=-step;
p->y+=(s16)step;
if(!p->flag){
x=p->x>>8;
if(x<D_0202D2DA[0]||x>=D_0202D2DA[1])p->dx=-p->dx;
x=p->y>>8;
if(x<D_0202D2DA[2]||x>=D_0202D2DA[3])p->dy=-p->dy;
}
}
