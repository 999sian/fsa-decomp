/* identical to C_00_sub_020176E8 (matched), with its names changed by decompdecomp */
typedef struct {u16 v[77];u8 a,b,pad[8];} Actor;
extern struct Game {u8 pad[416]; Actor actors[4]; u8 rest[7416]; u16 index;} D_03003950;
extern Actor D_03003AC_00_sub_020176E8[];
extern void (*D_020272D4[])(u16), (*D_0202730C[])(u16);
void C_05_sub_0201741C(u16,u16);
void C_00_sub_02011A40(u16);
void C_00_sub_020173BC(Actor*);
void C_05_sub_02017FF4(u16 i){C_05_sub_0201741C(i,D_03003950.actors[i].b-1);}
void C_00_sub_02017714(void){Actor *p=&D_03003950.actors[D_03003950.index];if(!p->v[62])p->v[18]=1;}
void C_00_sub_02017430(u16 i){Actor *p=&D_03003AC_00_sub_020176E8[i];
 if(p->v[21])p->v[21]--;
 if(p->v[22])p->v[22]--;
 C_00_sub_02011A40(i);
 D_020272D4[p->v[33]](i);}
void C_00_sub_020173E8(u16 i){Actor *p=&D_03003AC_00_sub_020176E8[i];
 p->v[32]=7;
 C_00_sub_020173BC(p);
 C_00_sub_02011A40(i);
 D_0202730C[p->v[33]](i);}
