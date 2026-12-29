extern u8 D_03003950[],D_03002FF0[],D_020262D1[];
extern void C_00_sub_02007F90(int,u8*);
void C_00_sub_02007FE0(void){
 u8 *p=D_03002FF0+600*D_03003950[0x2287];
 u32 i;
 u8 flags;
 p[464]=0;p[465]=0;
 flags=p[448];
 if((flags&12)&&(flags&3)){
 for(i=0;i<4;i++)if(flags==D_020262D1[i]){
 C_00_sub_02007F90(i,p);return;
 }
 }
}
