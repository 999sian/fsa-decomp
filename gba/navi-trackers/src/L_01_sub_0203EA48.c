typedef struct {u16 a,b,c;u8 d,e;} S;
extern void L_01_sub_0203EA60(S*);
void L_01_sub_0203EA3C(S*p,int v){p->e=v!=0;}
int L_01_sub_0203EA48(S*p){return p->e;}
int L_01_sub_0203EA4C(S*p){int x=p->b;if(!p->e)x-=p->c;return x;}
void L_01_sub_0203EA28(S*p,int v){if(v!=p->d){p->d=v;L_01_sub_0203EA60(p);}}
