extern struct L01Object D_03003080[];
extern void (*const D_0203AE04[])(struct L01Object *);
extern u16 D_03002FF0[];
void L_01_sub_02037F0C(void);
u8 L_01_sub_02037E90(int);
void L_01_sub_0203ABC4(struct L01Object *,void (*)(struct L01Object *));
void L_01_sub_02038C30(void){
 struct L01Object *p=D_03003080, *end=p+24;
 for(;p<end;p++)
  if(p->state) L_01_sub_0203ABC4(p,D_0203AE04[p->active-1]);
 D_03002FF0[46]++;
 L_01_sub_02037F0C();
}
extern struct TextBuf {u8 pad[50], chars[64];} D_03002D40;
extern u8 D_0203ADC1[];
extern u16 D_0600B0C6[];
int L_01_sub_020383F8(u8 i){
 u8 *c=&D_03002D40.chars[i];
 u16 ch=*c;
 if((u16)(ch-66)<=4){
 *c=ch-5;
 D_03003080[24].x=D_0203ADC1[*c-46];
 D_0600B0C6[i]=D_03003080[24].x|0xf100;
 return 1;} return 0;
}
