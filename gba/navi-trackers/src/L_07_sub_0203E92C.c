/* identical to L_01_sub_0203E8D4 (matched), with its names changed by decompdecomp */
extern void L_01_sub_0203EC74(u8*),L_01_sub_0203EB04(u8*,int),L_01_sub_0203EDA8(int,void*,int,u8*);
extern int L_01_sub_0203E16C(u8**),L_01_sub_0203EB58(u8*,int,u8*,u8*);
extern u8* L_07_sub_0203E190(u8**);
int L_01_sub_0203E8A0(u8*p){L_01_sub_0203EC74(p+76);return 0;}
int L_01_sub_0203E8B0(u8*p){u8 v=L_01_sub_0203E16C((u8**)(p+104));L_01_sub_0203EB04(p+12,v-93);return 0;}
int L_07_sub_0203E92C(u8*p){*(u8**)(p+104)=L_07_sub_0203E190((u8**)(p+104));return 0;}
int L_01_sub_0203E8E8(u8*p){u8*old=*(u8**)(p+104)-1;u8*v=L_07_sub_0203E190((u8**)(p+104));if(!L_01_sub_0203EB58(p+20,1,v,*(u8**)(p+104))){*(u8**)(p+104)=v;return 0;}L_01_sub_0203EDA8(4,(void*)0x0203F420,p[120],old);return 1;}
