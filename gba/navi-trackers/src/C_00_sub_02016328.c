extern u8 D_0202D325[];extern struct {u8 pad[0x20ea];u16 flags,a[7],x,y;} D_03003950;
extern struct {int x,y;u8 pad[506],active,tail[85];} D_03002FF0[];
u16 C_00_sub_02016328(u8 *ptr,int arg){int *p=(int*)ptr;u16 dy=arg;
u16 x=(p[3]>>8)+D_0202D325[0],y=(p[4]>>8)+(p[5]>>8)+D_0202D325[2]+dy;
int w=D_0202D325[1]+8,h=D_0202D325[3]+8;
u8 mask=1;u16 i;
for(i=0;i<4;mask<<=1,i++){
if((D_03003950.flags&mask)&&D_03002FF0[i].active){
D_03003950.x=w+((D_03002FF0[i].x>>8)-(x-8));
D_03003950.y=h+((D_03002FF0[i].y>>8)-(y-16));
if(D_03003950.x<2*w&&D_03003950.y<2*h)return i+1;
}}
return 0;
}
