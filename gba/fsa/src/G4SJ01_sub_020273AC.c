/* identical to G4SE01_sub_020273B0 (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02028074(void);
extern struct State14F0 {
 u16 a,b,c,d; u8 pad[26]; u16 x; u8 pad2[8],v,w,pad3[4]; s8 i; u8 j,k,l,m,n,pad4[5],count,pad5[8]; s8 f,g,h,t,u;
} D_030014F0;
extern u8 D_030046B0;
void G4SJ01_sub_020273AC(void){
 struct State14F0 *p=&D_030014F0;
 p->a=0x1200;p->c=0;p->v=16;p->w=16;p->d=0;
 *(u8 *)&p->g|=128; D_030046B0=0;p->h&=~32;
 p->j=255;p->i=-1;p->h&=~4;p->h|=2;p->g&=~3;
 p->k=15;p->l=0;p->m=0;p->n=0;p->x=0;
 p->t&=~16;p->t&=~32;p->h&=~8;p->g&=~48;
 p->f&=~112;p->t&=~64;p->u&=~1;
 G4SJ01_sub_02028074();
}
