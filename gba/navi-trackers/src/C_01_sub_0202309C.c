/* identical to C_00_sub_020230AC (matched), with its names changed by decompdecomp */
typedef struct {u16 state,phase,pad[3],delta,x,timer;u8 rest[52],flag,end[7];} Slot;
extern Slot D_03003950[];
extern struct Player {u16 pad[132],x,rest[167];} D_03002FF0[];
extern u8 D_03000C60[];
extern void (*D_0202ACCC[])(u16);
extern void (*D_0203E008)(int,int);
void C_00_sub_02025F80(int,int,void (*)(int,int));
void C_00_sub_020253EC(u16);
void C_00_sub_02023154(u16 i){
 u16 phase=D_03003950[i].phase;
 C_00_sub_02025F7C(i,D_0202ACCC[phase]);
 if(phase<=1) C_00_sub_02022E94(i);
}
void C_00_sub_02023104(u16 i){

 if(D_03003950[i].timer) D_03003950[i].timer--;
 else {D_03003950[i].phase++; if(i==D_03000C60[0x1833]) C_00_sub_02025F80(8,0,D_0203E008);}
}
void C_01_sub_0202309C(u16 i){


 D_03002FF0[i].x-=48; D_03003950[i].delta+=48;
 if(D_03002FF0[i].x<0xff00){ D_03002FF0[i].x=0xff00; D_03003950[i].delta=256; D_03003950[i].phase++; }
}
void C_00_sub_02022868(u16 i){
 if(D_03003950[i].flag){ C_00_sub_020253EC(i); D_03003950[i].flag=0; }
}
