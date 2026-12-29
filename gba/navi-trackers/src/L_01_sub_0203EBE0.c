typedef struct {int count,a,b;} E;
typedef struct {int n;E list[8];} S;
extern void L_01_sub_0203EDA8(int,void*,int);
void L_01_sub_0203EBD4(int*p){p[0]=0;p[1]=248;p[2]=8;}
void L_01_sub_0203EBE0(void){}
int L_01_sub_0203EB90(S*p,int x,void*msg){int v=x;E*e;if(p->n<=0)L_01_sub_0203EDA8(3,msg,v);e=&p->list[p->n-1];if(--e->count>0){e->b=x;v=e->a;}else p->n--;return v;}
int L_01_sub_0203EB70(S*p){return L_01_sub_0203EB90(p,p->list[p->n-1].b,(void*)0x0203F42C);}
