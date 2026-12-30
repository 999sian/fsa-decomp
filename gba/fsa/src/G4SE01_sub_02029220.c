typedef struct {u16 h[25];u8 a,b,pad[19],flags;u8 pad2:3,m:1,p:1;} Display;
extern Display gClientState;
extern struct {u16 pad[18],x,y;} gPlayerSprites;
#define S gClientState
#define P gPlayerSprites
void G4SE01_sub_02029220(void);

void G4SE01_sub_02029220(void){
if(S.flags&64){S.h[6]=P.x;S.h[7]=P.y;}
else {S.h[8]=P.x;S.h[9]=P.y;}
if(S.a!=S.b){S.p=1; S.m=1;}
}
