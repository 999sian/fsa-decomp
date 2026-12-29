void L_01_sub_0203EDA0(void){}
extern void (*D_03000000)(void);
void L_01_sub_0203EDA8(const char *fmt,...){
 void *args=(&fmt+1);
 L_01_sub_0203F2C8(fmt,&args,D_03000000);
}
extern void (*D_03000000)(void);
void L_01_sub_0203ED88(void);
void L_01_sub_0203ED8C(void){D_03000000=L_01_sub_0203ED88;}
void L_01_sub_0203ED88(void){}
