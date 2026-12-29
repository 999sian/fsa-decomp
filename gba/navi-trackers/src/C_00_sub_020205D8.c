extern u8 D_03003950[];
extern void (*D_0202AA30[])(void);
void C_00_sub_02025F78(void (*)(void));
void C_00_sub_020205DC(void){u8 state=D_03003950[0x22ab]; C_00_sub_02025F78(D_0202AA30[state]);}
void C_00_sub_020205D8(void){}
void C_00_sub_02020604(void){
 u8 *p=D_03003950;
 p[0x22ae]=0;p[0x22af]=0;p[0x22b0]=0;p[0x22b1]=0;p[0x22ac]=0;p[0x22ab]=0;
}
void C_00_sub_0202062C(void){}
