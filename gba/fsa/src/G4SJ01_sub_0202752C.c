/* identical to G4SE01_sub_02027530 (matched), with its names changed by decompdecomp */
void G4SJ01_sub_02027480(u16 *, u8, u16);
extern struct State27530 {u16 pad[7],a,b,c,pad2[10],x,count;u8 pad3[26];s8 f,g,h;u8 toggle:1,other:7;} D_030014F0;
extern u16 D_02030D80[],D_02030EC0[];
void G4SJ01_sub_0202752C(void){
 int count;
 u16 *table;
 if((D_030014F0.f&112)==64 || !(D_030014F0.f&112))D_030014F0.count--;
 count=D_030014F0.count;
 if(!count){D_030014F0.f&=127;return;}
 table=D_030014F0.toggle?D_02030D80:D_02030EC0;
 if((D_030014F0.f&112)==32)D_030014F0.x+=192+7*(352-((D_030014F0.g&64)?D_030014F0.a:D_030014F0.c));
 else if((D_030014F0.f&112)==48)D_030014F0.x+=192+7*((D_030014F0.g&64)?D_030014F0.a:D_030014F0.c);
 else if((D_030014F0.f&112)==80)D_030014F0.x+=288;
 else D_030014F0.x+=256+16*count;
 G4SJ01_sub_02027480(table,D_030014F0.x>>8,D_030014F0.count);
 D_030014F0.toggle^=1;
}
