typedef struct {s32 x,y;u8 gap[42];u16 direction;u8 pad[16];u16 attr;u8 rest[94];} Actor188;
typedef struct {s32 x,y;u8 gap[14];u16 attr;u8 pad[12];u16 timer;u8 rest[22];} Effect188;
extern struct World188 {u8 pad[0x1ac];Actor188 actors[15];u8 gap[0xbe0-0x1ac-15*164];Effect188 effects[60];u8 rest[0x1aa2-0xbe0-3600];u16 index;} D_03003950;
extern s8 D_02030F84[];
void C_00_sub_02018860(u16 i){
 if(!C_00_sub_020186C0(18,4)){
 Effect188 *e=&D_03003950.effects[D_03003950.index];
 u16 dir=D_03003950.actors[i].direction*2;
 s16 x=(D_03003950.actors[i].x>>8)+D_02030F84[dir];
 s16 y=(D_03003950.actors[i].y>>8)+D_02030F84[dir+1]+3;
 e->timer=64;
 e->x=x*256;
 e->y=y*256;
 e->attr=D_03003950.actors[i].attr;
 }
}
