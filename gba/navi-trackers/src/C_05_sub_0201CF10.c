/* identical to C_00_sub_0201CF74 (matched), with its names changed by decompdecomp */
extern u8 D_03002FF0[];
extern u16 D_03005454[];
extern u8 C_00_sub_0201BC5C(void);
extern void C_00_sub_0201D590(int,u8*,int,int);
void C_00_sub_0201D678(u16 i){
 u8 *p=D_03002FF0+i*600;
 u16 *v=(u16*)(p+388);
 if(*v){
 u8 id=C_00_sub_0201BC5C();
 if(id!=255){
 C_00_sub_0201D590(id,p,5,0);
 if(*v>=20)*v-=20;else *v=0;
 }
 }
}
void C_00_sub_0201D58C(void){}
void C_05_sub_0201CF10(void){
 u16 i;
 for(i=0;i<4;i++){
 u8 *p=D_03002FF0+i*600;
 u16 *v=(u16*)(p+388), *prev=(u16*)(p+390);
 if(*v!=*prev && !D_03005454[i]){
 D_03005454[i]=*v+0x8000;
 *prev=*v;
 }
 }
}
void C_00_sub_0201CD50(void){}
