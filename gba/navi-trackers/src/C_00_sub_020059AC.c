typedef struct {u8 pad[24]; int x,y; u8 rest[568];} PlayerMotion;
extern PlayerMotion D_03002FF0[];
u16 C_00_sub_020059AC(int i){
 u16 d=0;
 int x=D_03002FF0[i].x;
 int y=D_03002FF0[i].y;
 u16 sy=1,sx=1;
 if(x<0){sx=0;x=-x;}
 if(y<0){sy=0;y=-y;}
 if(x) d=2;
 if(y>=x) d=0;
 if(d) d+=sx; else d=sy;
 return d;
}
