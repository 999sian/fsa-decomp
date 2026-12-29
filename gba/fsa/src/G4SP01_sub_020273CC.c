/* identical to G4SE01_sub_0202816C (matched), with its names changed by decompdecomp */
struct Packed { unsigned a:17,id:10,type:3,b:1,mode:2; } __attribute__((packed, aligned(4)));
int G4SP01_sub_020273CC(struct Packed *p){
 int t=p->type, i;
 if(t==2){
 int j=p->id;
 if(j>=57 && j<=68)return 4;
 if((unsigned)j<=36)return -1;
 if(j>511 || p->mode==2)return 1;
 }else if(t<=1){
 i=p->id;
 if((i>=192&&i<=210)||(i>=341&&i<=343))return 3;
 if(i>=55&&i<=64)return 2;
 if((*(u16 *)((u8 *)p+2)&0x7fe)==0x79a)return -1;
 if(i>=675&&i<=681)return 4;
 return t;
 }
 return 0;
}
