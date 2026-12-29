/* identical to G4SE01_sub_0202E728 (matched), with its names changed by decompdecomp */
typedef struct {u32 pad[2];void *items[10];u32 unk;u16 a,b,c,d;u8 gap[6],state,rest[5];} Slot;
extern Slot D_03000C64[];
int G4SE01_sub_0202F0D4(int,int);
void G4SE01_sub_0202E764(int i,int n){Slot *s=&D_03000C64[i];if(s->state){s->state=2;s->c=0;s->d=n;s->b=G4SE01_sub_0202F0D4(-s->a,n);}}
void G4SP01_sub_0202D210(void*);
void G4SP01_sub_0202D988(int i){Slot *s=&D_03000C64[i];int j;if(s->state){for(j=0;j<10;j++){G4SP01_sub_0202D210(s->items[j]);s->items[j]=0;}s->state=0;}}
void G4SE01_sub_02029CE4(int p,int t){
 ((u16*)0x2031000)[p]=((u16 (*)[4])0x203c000)[t][0];
 ((u16*)0x2031002)[p]=((u16 (*)[4])0x203c000)[t][1];
 ((u16*)0x2031040)[p]=((u16 (*)[4])0x203c000)[t][2];
 ((u16*)0x2031042)[p]=((u16 (*)[4])0x203c000)[t][3];
}
void G4SE01_sub_020285C8(u32 *out,u16 *obj,u8 i){u16 a=obj[2];int t;out[0]=0x2030000+32*(a&1023);if(i<8){out[1]=0x6010000+i*64;t=i*2;}else{i-=8;out[1]=0x6013800+i*64;t=i*2+448;}obj[2]=(a&~1023)|(t&1023);}
