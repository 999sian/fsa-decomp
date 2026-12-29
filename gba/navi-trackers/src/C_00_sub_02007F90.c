void C_00_sub_02007F90(unsigned n,u8 *p){
 unsigned v,frame;
 if(p[495]){v=n-3;n=-v;}
 v=n;
 n=v+1;
 frame=n;
 p[464]=frame;
 C_05_sub_0200B4D4((u16)(v*2));
 if(*(u16*)(p+158)&1)p[465]++;
}
