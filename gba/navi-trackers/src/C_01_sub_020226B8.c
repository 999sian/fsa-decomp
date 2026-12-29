/* identical to C_00_sub_020226C8 (matched), with its names changed by decompdecomp */
extern struct PlayerRecord {u8 pad[0x1b0],flag,tail[0xa7];} D_03002FF0[];
void C_01_sub_020226B8(int unused,u16 i){
 struct PlayerRecord *p=&D_03002FF0[i]; if(p->flag){p->flag=0;C_01_sub_020207FC(i);}
}
extern struct CourseFlags {u8 pad[0x228c],state,gap[26],step;} D_03003950;
#define G D_03003950
void C_00_sub_02022710(void){
 u16 step=G.step;switch(step){case 0:break;case 1:G.step++;break;}
 if(G.state==2){C_00_sub_0200FA9C();G.state=3;}
}
