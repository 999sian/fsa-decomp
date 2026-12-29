extern u8 D_03003950[];
extern void (*D_0202AA30[])(void);
void C_00_CallViaR0(void (*)(void));
void C_00_sub_020205DC(void){u8 state=D_03003950[0x22ab]; C_00_CallViaR0(D_0202AA30[state]);}

void C_00_sub_02020604(void){
 u8 *p=&D_03003950[0x22ab];
 p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[1]=0;p[0]=0;
}
void C_00_sub_0202062C(void){return;}
