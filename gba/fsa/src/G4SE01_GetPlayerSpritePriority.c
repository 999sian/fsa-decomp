typedef struct {u8 pad[70];u8 bits:4,other:4;u8 low:6,flip:1,high:1;} State;
extern State gClientState;
typedef struct {u8 pad[3];u8 a:4,b:2,c:2;u32 d;} Item;
extern Item gPlayerSprites[];
int G4SE01_GetPlayerSpritePriority(int i){if(((gClientState.bits>>gPlayerSprites[i].b)&1)!=((gClientState.bits>>*((u8*)gPlayerSprites+44))&1))return -1;return gPlayerSprites[i].c;}
