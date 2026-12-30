typedef struct {u8 a,b;u16 c,d;u8 e,f;} State;
void G4SP01_InitFixedKeyInstrument(void){
 State *s=(State*)0x3000028;
 s->a=0;s->b=0;s->c=0;s->d=0;s->e=0;s->f=48;
}
