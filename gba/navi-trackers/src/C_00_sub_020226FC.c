extern struct PlayerRecord {u8 pad[0x1b0],flag,tail[0xa7];} D_03002FF0[];
void C_00_sub_020226C8(int unused,u16 i){
 if(D_03002FF0[i].flag){D_03002FF0[i].flag=0;C_00_sub_0202080C(i);}
}
void C_00_sub_02022694(void){}
void C_00_sub_020226FC(void){}
extern struct CourseFlags {u8 pad[0x228c],state,gap[26],step;} D_03003950;
#define G D_03003950
void C_00_sub_02022710(void){
 switch(G.step){case 0:break;case 1:G.step++;break;}
 if(G.state==2){C_00_sub_0200FA9C();G.state=3;}
}
