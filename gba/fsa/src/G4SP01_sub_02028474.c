typedef struct {u16 h[25];u8 a,b,pad[19],flags,dirty;} Display;
extern Display gClientState;
extern struct {u16 pad[18],x,y;} gPlayerSprites;
#define S gClientState
#define P gPlayerSprites
void G4SP01_StagePlayerScroll(void);
void G4SP01_sub_02028474(void){G4SP01_StagePlayerScroll();}
