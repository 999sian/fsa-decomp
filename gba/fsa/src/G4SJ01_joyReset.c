/* identical to G4SE01_joyReset (matched), with its names changed by decompdecomp */
typedef struct { u8 a:8,b:8,count:8,flag:8,c:8; u32 pad[1],word; } Joy;
#define J (*(volatile Joy *)0x03005A40)
void G4SJ01_joyReset(void){*(vu32*)0x4000150; *(vu32*)0x4000154=J.word; *(vu16*)0x4000158=32; J.a=0; J.b=1; J.c=0;}
