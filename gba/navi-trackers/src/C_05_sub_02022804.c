/* identical to C_00_sub_02022868 (matched), with its names changed by decompdecomp */
typedef struct {u16 state,phase,pad[3],delta,x,timer;u8 rest[52],flag,end[7];} Slot;
extern Slot D_03003950[];
extern u16 D_03002FF0[][300];
extern u8 D_03000C60[];
extern void (*D_0202ACCC[])(u16);
extern void (*D_0203E008)(int,int);
void C_00_sub_02025F80(int,int,void (*)(int,int));
void C_05_sub_02022800(u16);
void C_00_sub_02023154(u16 i){
 u16 phase=D_03003950[i].phase;
 C_00_sub_02025F7C(i,D_0202ACCC[phase]);
 if(phase<=1) C_00_sub_02022E94(i);
}
void C_00_sub_02023104(u16 i){
 Slot *s=&D_03003950[i];
 if(s->timer) s->timer--;
 else {s->phase++; if(i==D_03000C60[0x1833]) C_00_sub_02025F80(8,0,D_0203E008);}
}
void C_00_sub_020230AC(u16 i){
 u16 *x=&D_03002FF0[i][132];
 Slot *s=&D_03003950[i];
 *x-=48; s->delta+=48;
 if(*x<0xff00){ *x=0xff00; s->delta=256; s->phase++; }
}
void C_05_sub_02022804(u16 i){
 if(D_03003950[i].flag){ C_05_sub_02022800(i); D_03003950[i].flag=0; }
}
