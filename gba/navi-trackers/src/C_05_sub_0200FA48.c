/* identical to C_00_sub_0200FA9C (matched), with its names changed by decompdecomp */
extern u8 D_03002495,D_02026B3E[],D_03003950[];
extern struct PlayerFlags {u8 unk[430],flags[170];} D_03002FF0[];
extern void C_05_sub_02022664(int,int);
extern void C_00_sub_0202080C(u16);
void C_05_sub_0200FA48(void){u16 i;for(i=0;i<4;i++)C_05_sub_02022664(D_03002495,i);}
void C_00_sub_0200FAC0(int n,int i){struct PlayerFlags *p=D_03002FF0+i;u8 j=D_02026B3E[n];if(j!=255){p->flags[j]=0;if((unsigned)(j-12)>1)C_00_sub_0202080C(i);}}
void C_00_sub_0200F6D4(void){D_03003950[0x22cc]=0;D_03003950[0x22cb]=0;D_03003950[0x22cd]=0;}
void C_00_sub_0200FED4(void){}
