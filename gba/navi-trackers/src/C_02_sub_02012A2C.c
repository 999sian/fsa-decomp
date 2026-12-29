/* identical to C_00_sub_02012A80 (matched), with its names changed by decompdecomp */
typedef struct {u8 pad[0x1ac];struct {s32 x;u8 rest[160];} players[16];u8 gap[0x22f0-0x1ac-164*16],flag;} State;
extern State D_03003950;
extern struct {u8 pad[0x183a],flag;} D_03000C60;
typedef struct {u8 pad[0x1e0];u16 type,gap[6],enabled,rest[10],x,more[9],mode;} View;
#define PLAYER(i) ((View*)((u8*)s+(i)*164))
void C_00_sub_02012ABC(u16 i){
 if(D_03000C60.flag){
 State *s=&D_03003950;
 PLAYER(i)->enabled=0;
 if(s->flag || PLAYER(i)->type==7) PLAYER(i)->enabled=1;
 }else{
 State *s=&D_03003950;
 PLAYER(i)->enabled=1;
 }
}
void C_02_sub_02013170(u16);
void C_02_sub_02012A2C(u16 i,u16 mode){
 State *s=&D_03003950;
 PLAYER(i)->mode=mode;
 PLAYER(i)->x=s->players[i].x>>8;
 C_02_sub_02013170(i);
}
void C_00_sub_02012B38(u16 i){C_02_sub_02012A2C(i,10);}
void C_00_sub_02012BC4(u16 i){C_02_sub_02012A2C(i,8);}
