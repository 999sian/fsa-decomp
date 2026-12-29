struct State {int x,y,a[9];u16 b[13],c[6];u8 pad[11],mode,active,d,e,f,g,h,i[4];};
extern struct State D_03002EF0;
extern void (*D_0203CD64[])(void);
extern u8 D_0203CD5E[];
#define S (&D_03002EF0)
void L_07_sub_02038188(void){void (**table)(void)=D_0203CD64;struct State *p=S;L_07_sub_02039748(table[p->mode]);L_07_sub_02037E64();}
void L_07_sub_0203812C(void){struct State *p=S;u8 *times; p->b[0]++;times=D_0203CD5E;if(p->b[0]>=times[p->d]){
 p->b[0]=0;
 if(++p->d==4)L_07_sub_020394F0();
 if(p->d>4){p->d=0;p->i[2]=0;p->mode=0;}
 }
 L_07_sub_02037E64();
}
