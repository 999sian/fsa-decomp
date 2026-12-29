extern u16 D_0202AA6C[];
extern u8 D_03002D56[4][6],D_0202AA78[],D_03003190[4][600];
void C_00_sub_020224CC(u16 index){
 u16 value=D_0202AA6C[index];
 u8 i,j;
 for(i=0;i<4;i++){
  for(j=0;j<6;j++){
   if(D_03002D56[i][j]==value){
    u8 offset=D_0202AA78[index];
    D_03003190[i][offset]=value;
    break;
   }
  }
 }
}
