extern u8 D_03000C60[],D_03005C51;
extern u16 D_0202AFC0[],D_0202AFC6[],D_0202AF90[];
void C_00_sub_02024640(int id){
u16 i,j,start,off;
if(id==D_03000C60[0x1833]){
for(i=0;i<3;i++){
if(D_03005C51&D_0202AFC0[i]){
D_03005C51^=D_0202AFC0[i];
start=i*8;
off=D_0202AFC6[i];
for(j=0;j<4;j++){
*(u16*)(0x6009000+off+j*2)=D_0202AF90[start+j];
*(u16*)(0x6009040+off+j*2)=D_0202AF90[start+j+4];
}
}
}
}
}
