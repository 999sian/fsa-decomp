/* identical to C_00_sub_020154D8 (matched), with its names changed by decompdecomp */
void C_05_sub_0201A898(u16,u16,u16,u16);
void C_03_sub_02010584(u16);
typedef struct {u8 pad[0x1ac];struct {s32 x,y;u8 rest[156];} players[4];} State;
extern State D_03003950;
typedef struct {u8 pad[0x1ee];u16 mode, a; u8 gap[32];u16 timer,b;u8 rest[18];u16 count;} Entry;
#define PLAYER(i) ((Entry*)((u8*)s+(i)*164))
extern void (*D_0202723C[])(u16);
void C_00_sub_02015A34(u16 i){
 State *s=&D_03003950;
 u16 state=PLAYER(i)->count;
 C_00_sub_02025F7C(i,D_0202723C[state]);
}
void C_00_sub_02015A64(void){}
void C_00_sub_02015A68(u16 i){
 State *s=&D_03003950;
 if(PLAYER(i)->timer) PLAYER(i)->mode=PLAYER(i)->timer-1;
}
extern void (*D_0203E008)(int,int);
void C_05_sub_02025CEC(int,int,void (*)(int,int));
void C_05_sub_0201A898(u16,u16,u16,u16);
void C_05_sub_02015474(u16 i){
 State *s=&D_03003950;
 C_05_sub_0201A898(s->players[i].x>>8,s->players[i].y>>8,PLAYER(i)->a,PLAYER(i)->b);
 C_03_sub_02010584(i);
 C_05_sub_02025CEC(76,0,D_0203E008);
}
