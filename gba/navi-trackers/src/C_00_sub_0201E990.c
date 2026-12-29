typedef struct Player {u8 pad[218];u16 a,b;u8 gap[88];u16 c,d;u8 tail[241],mode,end[44];} Player;
extern Player D_03002FF0[];
extern C00Slot D_03003950[];
typedef void (*Action)(Player *);
extern Action D_0202A994[];
extern void (*D_0202A9A4[])(u16);
#define P D_03002FF0[i]
void C_00_sub_0201E990(u16 i){
 if(P.mode) ((void (*)(Player *, Action))C_00_sub_02025F7C)(&P,D_0202A994[P.mode]);
}
void C_00_sub_0201E98C(void){}
void C_00_sub_0201E9E0(void){}
void C_00_sub_0201E9E4(u16 i){
 if(D_03003950[i].flag42){
 C_00_sub_02025F7C(i,D_0202A9A4[D_03003950[i].flag42]);
 P.a=0; P.b=0; P.c=0; P.d=0;
 }
}
