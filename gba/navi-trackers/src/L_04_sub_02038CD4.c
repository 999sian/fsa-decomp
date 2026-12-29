/* identical to L_01_sub_02038C7C (matched), with its names changed by decompdecomp */
extern struct L01Object D_03003080[];
extern void (*D_0203AE04[])(struct L01Object *);
extern u16 D_03002FF0[];
void L_01_sub_02037F0C(void);
u8 L_04_sub_02037EE8(int);
void L_01_sub_02038C30(void){
 struct L01Object *p;
 for(p=D_03003080;p<D_03003080+24;p++)
  if(p->state) D_0203AE04[p->active-1](p);
 D_03002FF0[46]++;
 L_01_sub_02037F0C();
}
void L_04_sub_02038CD4(void){
 struct L01Object *p=&D_03003080[L_04_sub_02037EE8(4)];
 p->x=0x5800;p->y=0x1000;p->h26=12;
}
void L_01_sub_02038CA8(void){
 struct L01Object *p;
 for(p=D_03003080;p<D_03003080+24;p++){p->state=0;p->active=0;}
 L_04_sub_02038CD4();
}
extern u8 D_03002D40[],D_0203ADC1[];
extern u16 D_0600B0C6[];
int L_01_sub_020383F8(u8 i){
 u8 *c=D_03002D40+50+i;
 if((u16)(*c-66)>4)return 0;
 *c-=5;
 D_03003080[24].x=D_0203ADC1[*c-46];
 D_0600B0C6[i]=D_03003080[24].x|0xf100;
 return 1;
}
