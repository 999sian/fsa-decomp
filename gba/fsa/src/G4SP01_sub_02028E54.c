/* identical to G4SE01_sub_02029BF4 (matched), with its names changed by decompdecomp */
void G4SP01_sub_02028E54(int p,int a,int b){
 u16 *tiles=(u16 *)0x203c000;
 int i=a*4;
 u16 q;
 if((p&1024)!=((p-64)&1024))q=p-1088;
 else q=p-64;
 ((u16*)0x2031000)[q]=tiles[i+0];
 ((u16*)0x2031002)[q]=tiles[i+1];
 ((u16*)0x2031040)[q]=tiles[i+2];
 ((u16*)0x2031042)[q]=tiles[i+3];
 i=b*4;
 ((u16*)0x2031000)[p]=tiles[i+0];
 ((u16*)0x2031002)[p]=tiles[i+1];
 ((u16*)0x2031040)[p]=tiles[i+2];
 ((u16*)0x2031042)[p]=tiles[i+3];
}
