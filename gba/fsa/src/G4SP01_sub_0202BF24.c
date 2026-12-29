/* identical to G4SE01_decodeLzUntilInputLimit (matched), with its names changed by decompdecomp */
extern int D_03005C3C,D_03005C48,D_03005C54;
extern u8 D_03005C40,D_03005C50;
extern u8 *D_03005C44,*D_03005C4C;
#define pos D_03005C3C
#define size D_03005C54
#define mask D_03005C40
#define bits D_03005C50
#define src D_03005C4C
#define dst D_03005C44
#define off D_03005C48
void G4SP01_sub_0202BF24(int end){
 int len,from,i;
 while(pos<size){
 if(!mask){
 if(off>=end)return;
 bits=src[off++];
 mask=128;
 }
 if(bits&mask){
 if(off>=end)return;
 dst[pos++]=src[off++];
 }else{
 if(off>=end-1)return;
 len=src[off]; len<<=8; len|=src[off+1];
 from=pos-(len&4095)-1;
 len>>=12;
 if(!len){
 if(off>=end-2)return;
 off+=2;
 len=src[off++]+18;
 }else{
 off+=2;
 len+=2;
 }
 for(i=0;i<len;i++){
 dst[pos++]=dst[from++];
 }
 }
 mask>>=1;
 }
}
