/* identical to G4SE01_sub_0202B15C (matched), with its names changed by decompdecomp */
void G4SP01_sub_0202A3BC(u16 *src,u16 *dst){
 int i,j;
 for(i=0;i<16;i++){
  u16 mask=15,a=15,b=14,c=1;
  u16 v=*src++;
  for(j=0;j<4;j++){
   if((v&mask)==a){v &= ~mask; v |= b;}
   else if((v&mask)==b){v &= ~mask; v |= c;}
   mask<<=4;a<<=4;b<<=4;c<<=4;
  }
  *dst++=v;
 }
}
