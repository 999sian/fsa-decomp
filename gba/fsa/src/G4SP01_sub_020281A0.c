/* identical to G4SE01_sub_02028F40 (matched), with its names changed by decompdecomp */
int G4SP01_sub_020273CC(struct Packed *);
void G4SP01_sub_020280DC(struct Packed *);
struct Packed {u32 y:8,x:9,other:15;u32 data;};
extern struct Packed D_030058A0[38],D_030046C0[4];
extern struct {u8 pad[62],timer[4],active[4];} D_030014F0;
int G4SP01_sub_02027470(int);
void G4SP01_sub_02027890(int);
#define A D_030046C0
#define B D_030058A0
#define S D_030014F0
#define P(i) G4SP01_sub_02027470(i)
#define Q(i) G4SP01_sub_020273CC(&B[i])
#define BEFORE(i,j) (P(i)>Q(j)||(P(i)==Q(j)&&A[i].y>=B[j].y))
void G4SP01_sub_020281A0(void){
int i,j,a,b,c;
for(i=0;i<4;i++){
if(S.active[i]){if(S.timer[i]<=16)S.timer[i]++;}
else S.timer[i]=0;
}
for(i=3;i>0;i--)for(j=0;j<i;j++){
if(P(j)<P(j+1)||(P(j)==P(j+1)&&A[j].y<A[j+1].y)){
u32 *p=(u32*)&A[j],*q=(u32*)&A[j+1],tmp;
tmp=*p;*p++=*q;*q++=tmp;
tmp=*p;*p=*q;*q=tmp;
}
}
a=0;b=0;c=0;
while(b<19){int x=B[b].x;if(x!=384)break;b++;}
while(c<19){int x=B[c+19].x;if(x!=384)break;c++;}
while(a<4||b<19||c<19){
if(a<4&&(b>=19||BEFORE(a,b))&&(c>=19||BEFORE(a,c+19))){
G4SP01_sub_02027890(a);a++;
}else if(b<19&&(c>=19||Q(b)>Q(c+19)||(Q(b)==Q(c+19)&&B[b].y>=B[c+19].y))){
G4SP01_sub_020280DC(&B[b]);b++;
while(b<19){int x=B[b].x;if(x!=384)break;b++;}
}else{
G4SP01_sub_020280DC(&B[c+19]);c++;
while(c<19){int x=B[c+19].x;if(x!=384)break;c++;}
}
}
}
