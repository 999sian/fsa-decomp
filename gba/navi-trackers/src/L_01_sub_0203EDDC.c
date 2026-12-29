void L_01_sub_0203EDD4(int *a,int *b){int t=*a; *a=*b; *b=t;}
void L_01_sub_0203EDDC(void){}
int L_01_sub_0203EDE0(int x,int a,int b){
 if(a>b)L_01_sub_0203EDD4(&a,&b);
 return x<a?a:x>b?b:x;
}
int L_01_sub_0203EE14(int x,int a,int b){
 int width;
 if(a>b)L_01_sub_0203EDD4(&a,&b);
 width=b-a+1;
 if(x<a){while(x<a)x+=width;}
 else {while(x>b)x-=width;}
 return x;
}
