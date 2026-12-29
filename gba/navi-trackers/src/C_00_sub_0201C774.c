void C_00_sub_0201C778(void){u16 i;for(i=0;i<4;i++)((u8*)0x3003950)[76*i+64]=0;}
void C_00_sub_0201C774(void){}
void C_00_sub_0201C7A0(unsigned x,unsigned y,int tile,int layer,int set){
 unsigned off=(x&15)*4+(y&15)*128+(x>>4)*2048+(y>>4)*4096;
 u32 *p=set?(u32*)0x2026dcc:(u32*)0x2026d04;
 p+=tile*2;
 if(!layer){*(u32*)(0x600a000+off)=p[0];*(u32*)(0x600a040+off)=p[1];}
 else {*(u32*)(0x600c000+off)=p[0];*(u32*)(0x600c040+off)=p[1];}
}
extern u8 gState[];
int C_00_sub_0201C810(unsigned x,unsigned y,int id){
 int i=((u8*)0x3000c60)[0x1833];
 if(id==i)return 1;
 {u8 *p=(u8*)0x3002ff0+i*600;
 unsigned a=*(u16*)(p+258)>>4,b=a-3,c=*(u16*)(p+266)>>4,d=c-3;
 x>>=4;y>>=4;
 if(x>=b && x<=a+18 && y>=d && y<=c+13)return 1;}
 return 0;
}
