/* identical to C_00_sub_02013C78 (matched), with its names changed by decompdecomp */
void C_03_sub_02010584(u16);
typedef struct {u8 pad[0x1b4];struct {s32 y;u8 rest[160];} players[4];u8 tail[0x2128-0x1b4-656];u16 index; u8 gap[0xb0]; u16 flags;} State;
extern State D_03003950;
typedef struct {u8 pad[0x1e8];u16 speed, gap[2], mode;u8 rest[56];u16 count;} Entry;
#define PLAYER(i) ((Entry*)((u8*)&D_03003950+(i)*164))
extern void (*D_02026F78[])(void);
void C_00_sub_02025F78(void (*)(void));
void C_00_sub_02013C48(u16 i){C_00_sub_02025F78(D_02026F78[PLAYER(i)->count]);}
void C_02_sub_02013C24(u16 i){
 if(D_03003950.flags&2) C_03_sub_02010584(i);
 else {PLAYER(i)->count=8; PLAYER(i)->mode=1;}
}
void C_00_sub_02013BE0(void){
 u16 i=D_03003950.index;
 Entry *p;
 
 p=PLAYER(i);
 p->speed+=4;
 if(p->speed>=64) p->speed=64;
 C_00_sub_02010638(i);
 if(D_03003950.players[i].y>=0){
 D_03003950.players[i].y=0;
 p->speed=-64;
 p->count++;
 }
}
void C_00_sub_02013B84(void){
 u16 i=D_03003950.index;
 Entry *p;
 C_00_sub_02010638(i);
 p=PLAYER(i);
 p->speed+=2;
 if(p->speed>=8) p->speed=8;
 
 if(D_03003950.players[i].y>=0){
 D_03003950.players[i].y=0;
 
 p->count++;
 }
}
