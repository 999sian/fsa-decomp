/* identical to G4SE01_sub_02025F0C (matched), with its names changed by decompdecomp */
typedef struct { u8 a:8,b:8,count:8,flag:8,c:8; u32 pad[1],word; } Joy;
#define J (*(volatile Joy *)0x03005A40)
int G4SP01_sub_02024F0C(void){if(J.count<=10){J.count++;return 0;} J.flag=1;return 1;}
