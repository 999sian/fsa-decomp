void G4SJ01_sub_02027480(u16 *, u8, u16);
extern struct State27530 {u16 pad[7],a,b,c,pad2[10],x,count;u8 pad3[26];s8 f,g,h;u8 toggle:1,other:7;} gClientState;
extern u16 D_02030D80[],D_02030EC0[];
void G4SJ01_UpdateScrollWave(void){
 int count;
 u16 *table;
 if((gClientState.f&112)==64 || !(gClientState.f&112))gClientState.count--;
 count=gClientState.count;
 if(!count){gClientState.f&=127;return;}
 table=gClientState.toggle?D_02030D80:D_02030EC0;
 if((gClientState.f&112)==32)gClientState.x+=192+7*(352-((gClientState.g&64)?gClientState.a:gClientState.c));
 else if((gClientState.f&112)==48)gClientState.x+=192+7*((gClientState.g&64)?gClientState.a:gClientState.c);
 else if((gClientState.f&112)==80)gClientState.x+=288;
 else gClientState.x+=256+16*count;
 G4SJ01_sub_02027480(table,gClientState.x>>8,gClientState.count);
 gClientState.toggle^=1;
}
