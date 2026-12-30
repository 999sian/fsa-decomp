void G4SP01_sub_0202C43C(void *);
void G4SP01_sub_0202C1F0(void);
void G4SP01_sub_0202C0D0(void);

extern u8 D_0202F5AC[];
extern u32 G4SP01_gPitchBendFactors[];
extern u16 D_0202F61C[];
s16 G4SP01_sub_0202C19C(void);
void G4SP01_sub_0202DAEC(u16,u8);
void G4SP01_sub_0202C164(u16);

u32 G4SP01_getVoicePitch(u8 *p,u8 a,u8 b){
 s16 i=a+48-b;
 if(i<0)i=0; else if(i>=120)i=120;
 if(!*p)return G4SP01_gPitchBendFactors[i];
 else if(*p==4)return i;
 else return D_0202F61C[i];
}
