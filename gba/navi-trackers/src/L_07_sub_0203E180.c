/* identical to L_01_sub_0203E178 (matched), with its names changed by decompdecomp */
int L_01_sub_0203E16C(u8 **p){int v=**p;(*p)++;return v;}
s8 L_07_sub_0203E180(u8 *a){u8 **p=(u8**)a;s8 v=**p;(*p)++;return v;}
extern int L_01_sub_0203E354(int);
extern void L_01_sub_0203E2B4(int,int);
void L_01_sub_0203E158(int a){L_01_sub_0203E2B4(L_01_sub_0203E354(a),a);}
u32 L_01_sub_0203E188(u8 **p,int n){int i,v;u32 a;if(n==1)a=(u32)*p;else if(n==2)a=0x0203F48C;else a=0;
for(i=0;i<n;i++){if(i==0&&n==1)v=*(s8*)*p;else v=**p;(*p)++;a+=v<<(i*8);}return a;}
