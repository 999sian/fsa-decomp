#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

/* Actor with the 0x18 bytes of members that follow the base (size 0x250). */
struct ActorExt : Actor {
    /* 0x230 */ s32 m230;
    /* 0x234 */ s32 m234;
    /* 0x238 */ s32 m238;
    /* 0x23C */ s32 m23C;
    /* 0x240 */ s32 m240;
    /* 0x244 */ s32 m244;
    /* 0x248 */ s32 m248;
    /* 0x24C */ s32 m24C;
};


extern "C" char lbl_804A8010[];
extern "C" void __dt__5ActorFv(void* p, int how);
extern "C" Actor* fn_802A8220(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804A8010;
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_802A8280(void)
{
    return;
}

#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
extern "C" u8* gGameContext;
extern "C" u8* gGraphicsMgr;
extern "C" void* gSoundMgr;
extern "C" u8* GetAreaManager();
extern "C" void Actor_PlayJingle(void*,s32);
extern "C" void PlayMenuSound(void*,s32,s32);
extern "C" s32 Game_CountActivePlayers(void*);
extern "C" void* GetActorPool();
extern "C" s32 Actor_CreateByID(void*,u32,u32,void*,u32,s32,s32);
extern "C" Actor* ActorPool_GetByHandle(void*,s32);
extern "C" s32 Actor_Spawn(void*,u32,u32,void*,u32);
extern "C" void setRoomSwitch(void*,u32,u8,u8);
extern "C" const f32 sincosTable___5JMath[];
extern "C" const f32 lbl_80540840,lbl_80540844,lbl_80540848,lbl_8054084C,lbl_80540850,lbl_80540854,lbl_80540858,lbl_8054085C,lbl_80540860,lbl_80540864,lbl_80540868,lbl_8054086C,lbl_80540870;

#pragma push
#pragma opt_propagation off
#pragma bool off
static inline s32 SpawnRadiusNonZero(f32 value) {
    return value!=lbl_80540854;
}

static inline u8 SpawnRadiusZero(f32 value) {
    u8 zero=!SpawnRadiusNonZero(value);
    return zero;
}
#pragma bool reset


#include "Game/RegionalOffsets.h"

struct SpawnGame {
    u8 pad[GAME_RNG_SEED];
    u32 seed;
};

static inline f32 SpawnRandomFrom(SpawnGame* game, int multiplier) {
    union { f32 f; u32 s; } out;
    game->seed=game->seed*multiplier+0x3c6ef35f;
    out.s=(game->seed>>9)|0x3f800000;
    return out.f-lbl_80540858;
}

static inline f32 SpawnRandom() {
    return SpawnRandomFrom((SpawnGame*)gGameContext,0x19660d);
}

static inline void SpawnSetPos(Vec* pos, f32 x, f32 y, f32 z) {
    pos->x=x;
    pos->y=y;
    pos->z=z;
}

/* Byte 0x131df + room: the room is seen from the side. */
static inline u8 SpawnRoomIsSide(s32 room) {
    u8* rooms=GetAreaManager();
    return rooms[room+0x131df];
}

/* A random point in the air above the box (x0, y0, x1, y1). */
static inline void SpawnPosInBox(Vec* pos, f32* box) {
    SpawnSetPos(pos,box[0]+(box[2]-box[0])*SpawnRandom(),
                box[1]+(box[3]-box[1])*SpawnRandom(),300.0f+50.0f*SpawnRandom());
}

/* The bounds of a room: a TV room (0-7) or a GBA room. */
static inline f32* SpawnRoomBox(s32 room) {
    u8* rooms=GetAreaManager();
    return room<8?(f32*)(rooms+0xcc):(f32*)(rooms+0xdc);
}

#pragma opt_propagation on
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" void fn_802A8284(ActorExt* a) {
    struct Around { static inline void set(Vec* pos,ActorExt* a,f32 radius,f32 range) {
        SpawnSetPos(pos,a->field_0C.x+(radius-range*SpawnRandom()),
                    a->field_0C.y+(radius-range*SpawnRandom()),50.0f*SpawnRandom()+300.0f);
    } };
    struct Launch { static inline void set(Actor* spawned,f32 speed) {
        Vec velocity;velocity.x=0.0f;velocity.y=0.0f;velocity.z=speed;
        JGeometry::setTVec3f((f32*)&velocity,(f32*)&spawned->field_3C);
    } };
    struct Update { static inline void run(ActorExt* a,Vec& pos) {
    s32 areaRoom;
    s32 type;
    s32 handle;
    s32 room;
    s32 i;
    s32 j;
    s32 k;
    u32 id;
    u32 param;
    s32 angle;
    f32* box;
    room=a->field_04;
    u8* rooms=GetAreaManager();
    if(room<8)box=(f32*)(rooms+0xcc);
    else box=(f32*)(rooms+0xdc);
    switch((s32)a->m230) {
    case 0: {
        if(a->m244==3||a->m244==12){Actor_PlayJingle(a,3);a->m230=1;break;}
        if(!(u8)a->v11())break;
        param=0;
        if((s32)a->m248>0)--a->m248;
        if(a->m24C>0)--a->m24C;
        if(a->m24C!=0) {
            if(a->m244==0||a->m244==1||a->m244==11||a->m244==13){ u8* camera=*(u8**)(gGraphicsMgr+0x24);if(!camera[0x7f4])camera[0x7f5]=1; }
            return;
        }
        if(a->m244==0||a->m244==1||a->m244==11||a->m244==13){ u8* camera=*(u8**)(gGraphicsMgr+0x24);if(!camera[0x7f4])camera[0x7f5]=1; }
        switch(a->m244) {
        case 0:case 6:case 7:Actor_PlayJingle(a,3);a->m230=1;break;
        case 5:a->m240=128;PlayMenuSound(gSoundMgr,6,-1);a->m230=3;break;
        case 1:a->m240=8;PlayMenuSound(gSoundMgr,6,-1);a->m230=3;break;
        case 2:a->m240=8;PlayMenuSound(gSoundMgr,6,-1);param=3;id='HBMB';break;
        case 4:a->m240=8;PlayMenuSound(gSoundMgr,6,-1);param=0x50000;id='SLR1';break;
        case 10:a->m240=1;id='SLR1';param=0x30000;param|=0x102;break;
        case 8:a->m240=2;PlayMenuSound(gSoundMgr,6,-1);param=1;id='HINO';break;
        case 9:a->m240=8;PlayMenuSound(gSoundMgr,6,-1);param=4;id='STAL';break;
        case 11:PlayMenuSound(gSoundMgr,6,-1);
        case 13:param=0;id='ROPE';break;
        }
        if(a->m244==2||a->m244==4||(u32)(a->m244-8)<=3||a->m244==13) {
            for(i=0,angle=i;i<a->m240;angle+=0x2000,i++) {
                if(a->m244==8) {
                    if(i==0) {
                        SpawnSetPos(&pos,48.0f*sincosTable___5JMath[0x400]+a->field_0C.x,48.0f*sincosTable___5JMath[0x401]+a->field_0C.y,1000.0f);
                    } else {
                        SpawnSetPos(&pos,48.0f*sincosTable___5JMath[0xc00]+a->field_0C.x,48.0f*sincosTable___5JMath[0xc01]+a->field_0C.y,1000.0f);
                    }
                } else if(a->m244==10) {
                    pos.x=a->field_0C.x;pos.y=a->field_0C.y;pos.z=a->field_0C.z;pos.z=400.0f;
                } else if(a->m244==11||a->m244==13) {
                    f32 radius=8.0f*(f32)((a->field_90>>8)&15);
                    s32 isZero=SpawnRadiusZero(radius);
                    if(isZero&0xff)radius=64.0f;
                    f32 range=2.0f*radius;
                    Around::set(&pos,a,radius,range);
                } else {
                    s32 idx=(u16)(s16)angle>>5;
                    f32 left=a->field_0C.x;
                    f32 y=lbl_80540868*sincosTable___5JMath[idx*2+1]+a->field_0C.y;
                    f32 x=lbl_80540868*sincosTable___5JMath[idx*2]+left;
                    pos.z=1000.0f;pos.x=x;pos.y=y;
                }
                if(SpawnRoomIsSide(a->field_04)) {pos.y=a->field_0C.y;pos.z=0.0f;}
                handle=Actor_CreateByID(GetActorPool(),id,a->field_04,&pos,param,-1,-1);
                if(handle>=0) {
                    Actor* spawned=ActorPool_GetByHandle(GetActorPool(),handle);
                    if(spawned)Launch::set(spawned,-1.0f);
                }
            }
            a->m248=40;a->m230=4;
        }
        break;
    }
    case 1:
        switch(a->m238) {
        case 1:
            if(Game_CountActivePlayers(gGameContext)==2)a->m240=80;
            if(Game_CountActivePlayers(gGameContext)>2){a->m240=80;a->m234=2;}break;
        case 2:
            if(Game_CountActivePlayers(gGameContext)==2)a->m240=240;
            if(Game_CountActivePlayers(gGameContext)>2){a->m240=240;a->m234=2;}break;
        case 3:
            if(Game_CountActivePlayers(gGameContext)>1) {
                a->m240=255;
                if(Game_CountActivePlayers(gGameContext)>2)a->m234=Game_CountActivePlayers(gGameContext)-1;
            }break;
        }
        a->m230=2;
    case 2: {
        { u8* camera=*(u8**)(gGraphicsMgr+0x24);if(!camera[0x7f4])camera[0x7f5]=1; }
        pos.x=a->field_0C.x;pos.y=a->field_0C.y;pos.z=a->field_0C.z;
        for(j=0;j<2;j++) {
            if(SpawnRoomIsSide(a->field_04)) {
                if(a->m244==6||a->m244==7||a->m244==12){
                    f32 radius=8.0f*(f32)((a->field_90>>8)&15);
                    s32 isZero=SpawnRadiusZero(radius);
                    if(isZero&0xff)radius=64.0f;
                    pos.x=a->field_0C.x+(radius-2.0f*radius*SpawnRandom());
                }else pos.x=box[0]+(box[2]-box[0])*SpawnRandom();
                pos.z=0.0f;
            } else if(a->m244==6||a->m244==7||a->m244==12) {
                f32 radius=8.0f*(f32)((a->field_90>>8)&15);
                s32 isZero=SpawnRadiusZero(radius);
                if(isZero&0xff)radius=64.0f;
                f32 range=2.0f*radius;
                Around::set(&pos,a,radius,range);
            } else {
                SpawnPosInBox(&pos,box);
            }
            s32 pick=100.0f*SpawnRandom();
            if(pick<5)type=2;else if(pick<20)type=1;else type=0;
            Actor_Spawn(GetActorPool(),'RUPY',a->field_04,&pos,type);
            ++a->m23C;
            if((s32)a->m23C>=a->m240)break;
        }
        if((s32)a->m23C>=a->m240) {
            for(k=0;k<(s32)a->m234;k++) {
                pos.x=a->field_0C.x;pos.y=a->field_0C.y;pos.z=a->field_0C.z;
                if(SpawnRoomIsSide(a->field_04)) {pos.y=a->field_0C.y;pos.z=0.0f;}
                else if(a->m244==6||a->m244==7||a->m244==12) {
                    f32 radius=8.0f*(f32)((a->field_90>>8)&15);
                    s32 isZero=SpawnRadiusZero(radius);
                    if(isZero&0xff)radius=64.0f;
                    f32 range=2.0f*radius;
                    Around::set(&pos,a,radius,range);
                } else {
                    SpawnPosInBox(&pos,box);
                }
                if(a->m244==7){Actor_CreateByID(GetActorPool(),'LPLK',a->field_04,&a->field_0C,0x400,-1,-1);break;}
                Actor_Spawn(GetActorPool(),'RUPY',a->field_04,&pos,4);
            }
        }
        break;
    }
    case 3: {
        if(a->m244==1){ u8* camera=*(u8**)(gGraphicsMgr+0x24);if(!camera[0x7f4])camera[0x7f5]=1; }
        SpawnPosInBox(&pos,box);
        areaRoom=a->field_04;
        if(*(u8*)((u32)GetAreaManager()+0x131df+areaRoom)) {pos.y=a->field_0C.y;pos.z=0.0f;}
        if((s32)a->m248==0){
            if(a->m244==1){
                handle=Actor_CreateByID(GetActorPool(),'HBMB',a->field_04,&pos,3,-1,-1);
                if(handle>=0){
                    Actor* spawned=ActorPool_GetByHandle(GetActorPool(),handle);
                    if(spawned)Launch::set(spawned,1.0f);
                }
                a->m248=30;
            }else Actor_CreateByID(GetActorPool(),'POPO',a->field_04,&pos,1,-1,-1);
            ++a->m23C;
        }
        break;
    }
    case 4:
        if(a->m244==11||a->m244==13){ u8* camera=*(u8**)(gGraphicsMgr+0x24);if(!camera[0x7f4])camera[0x7f5]=1; }
        if((s32)a->m248==0)a->detach();
        break;
    }
    if(a->m230!=0) {
        if((s32)a->m248>0)--a->m248;
        if(a->m24C>0)--a->m24C;
        if(a->m230!=4 && (s32)a->m23C>=a->m240){
            setRoomSwitch(GetAreaManager(),(a->field_90>>22)&31,1,255);
            a->detach();
        }
    }
    } };
    Vec pos;
    Update::run(a,pos);
}
extern "C" void fn_802A92FC(ActorExt* param_1)
{
    param_1->m248 = 0;
    param_1->m24C = 0;
    param_1->m230 = 0;
    param_1->m23C = 0;
    param_1->m240 = 0;
    param_1->m244 = (u8)param_1->field_90;
    if (param_1->m244 != 3 && param_1->m244 != 0xc && (u8)param_1->v11()) {
        param_1->field_11C = 0;
    }
    param_1->m240 = (param_1->field_90 >> 12) & 0xff;
    if (param_1->m240 == 0) {
        param_1->m240 = 0x100;
    }
    param_1->m234 = 1;
    param_1->m238 = 0;
    switch (param_1->m240) {
    case 0x28:
        param_1->m238 = 1;
        break;
    case 0x78:
        param_1->m238 = 2;
        break;
    case 200:
        param_1->m238 = 3;
        break;
    }
    if (param_1->m244 == 2 || param_1->m244 == 4 || (u32)param_1->m244 <= 1 || (u32)param_1->m244 - 8 <= 3 || param_1->m244 == 0xd) {
        param_1->m24C = 0x28;
    }
}


