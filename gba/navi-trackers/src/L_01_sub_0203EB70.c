typedef struct {int count,a,b;} E;
typedef struct {int n;E list[8];} S;
extern void L_01_sub_0203EDA8(int,void*,int);
extern int L_01_sub_0203EB90(S*,int,void*);
int L_01_sub_0203EB70(S*p){E*e=&p->list[p->n-1];return L_01_sub_0203EB90(p,e->b,(void*)0x0203F42C);}
