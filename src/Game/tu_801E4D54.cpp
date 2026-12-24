#include "types.h"
#include "sdk/stl/float.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/BogfVortex.h"

extern "C" void fn_801E4D54(u8* this_) {
    *(u32*)(this_ + 0x230) &= ~0x4000;
    this_[0x5ce] = 0;
    *(f32*)(this_ + 0x4bc) = 0.0f;
}

extern "C" void fn_801E4D74(u8* this_) {
    this_[0x5ce] = 0x32;
    *(f32*)(this_ + 0x4bc) = 255.0f;
}

extern "C" u8* GetActorPool();
extern "C" s32 fn_801F7818(u8* this_, u32 fourcc, s32 room, u8** list, s32 max);
extern "C" s32 ActorPool_GetByHandle(u8* a, s32 id);
extern "C" void fn_801D7874(u8* p);
extern "C" void fn_801D7830(u8* p);
extern "C" void fn_801EB00C(u8*, f32*, f32*);
typedef const f32 BombThrowDir;
extern "C" void fn_801E5BA8(u8*, u8*, BombThrowDir*, u8);
extern "C" f32 lbl_8053F578;
extern "C" f32 lbl_8053F580;

static inline u8 hasBombSlot(u8* self, u8* actor, int flag) {
    u8* slot;
    u8 found = 0;
    int i;
    if (*(u32*)(actor + 0x1a0) == 0x48424d42) {
        i = found;
        slot = self;
        for (; i < 16; slot += 0x14, i++) {
            if (*(s32*)(slot + 0x308) == *(s32*)(actor + 0x198) && slot[flag]) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

#pragma opt_lifetimes off
extern "C" void fn_801E4D88(u8* this_) {
    u8* e;
    u8** actors;
    s32 i;
    u8* p;
    s32 id;
    s32 count;
    u8* list[0x400];
    int cleanupIndex;
    JGeometry::TVec3<f32> pv;
    JGeometry::TVec3<f32> sum;
    JGeometry::TVec3<f32> out;
    JGeometry::TVec3<f32> zero;
    JGeometry::TVec3<f32> zero2;
    JGeometry::TVec3<f32> movePos;
    count = fn_801F7818(GetActorPool(), 0x48424D42, *(s32*)(this_ + 4), list, -1);
    for (cleanupIndex = 0, p = this_; cleanupIndex < 16; cleanupIndex++, p += 0x14) {
        if (p[0x30c] == 0) continue;
        id = *(s32*)(p+0x308);
        if (id < 0) {
            u8* slot=p+0x308;
            fn_801D7874(slot); slot[4]=0; continue;
        }
        u8* e = (u8*)ActorPool_GetByHandle(GetActorPool(), id);
        if (e == 0) {
            u8* slot=p+0x308;
            fn_801D7874(slot); slot[4]=0; continue;
        }
        if (!e[0x11c] || *(s32*)(e+4)!=*(s32*)(this_+4) || *(u16*)(e+0x94)==1 || *(u32*)(e+0x90)) {
            u8* slot=p+0x308;
            fn_801D7874(slot); slot[4]=0; continue;
        }
        {
            s32 j;
            u8** cursor=list;
            for(j=0;j<count;cursor++,j++) {
                if (*(s32*)(e+0x198)==*(s32*)(*cursor+0x198)) break;
            }
            if(j<count) continue;
        }
        u8* slot=p+0x308;
        fn_801D7874(slot);
        slot[4]=0;
    }
    actors=list;
    for (i=0;i<count;actors++,i++) {
        e=*actors;
        if (e==0 || !e[0x11c] || *(u16*)(e+0x94)==1 || *(u32*)(e+0x90)!=0) continue;
        if(hasBombSlot(this_,e,0x30c) && hasBombSlot(this_,e,0x30d)) {
            zero.setAll(0.0f);
            *(JGeometry::TVec3<f32>*)(e+0x3c)=zero;
            s32 j;
            u8* scan=this_;
            for(j=0;j<16;scan+=0x14,j++) {
                if(*(s32*)(scan+0x308)==*(s32*)(e+0x198) && scan[0x30c] && scan[0x30d]) {
                    u8* slot=this_+j*0x14+0x308;
                    fn_801D7830(slot);
                    movePos=*(JGeometry::TVec3<f32>*)(e+0xc);
                    movePos.add(*(JGeometry::TVec3<f32>*)(slot+8));
                    if(movePos.z<0.0f) {
                        ((JGeometry::TVec3<f32>*)(slot+8))->x=0.0f;
                        ((JGeometry::TVec3<f32>*)(slot+8))->y=0.0f;
                        movePos.z=0.0f;
                        ((JGeometry::TVec3<f32>*)(slot+8))->z=0.0f;
                    }
                    *(JGeometry::TVec3<f32>*)(e+0xc)=movePos;
                    break;
                }
            }
            continue;
        }
        f32 dy=*(f32*)(this_+0x10)-*(f32*)(this_+0x1c);
        f32 dx=*(f32*)(this_+0xc)-*(f32*)(this_+0x18);
        pv.x=*(f32*)(e+0xc); pv.y=*(f32*)(e+0x10); pv.z=*(f32*)(e+0x14);
        if(hasBombSlot(this_,e,0x30c) && !hasBombSlot(this_,e,0x30d)) {
            pv.x+=dx; pv.y+=dy;
        }
        f32 x=pv.x-*(f32*)(this_+0xc);
        f32 y=pv.y-*(f32*)(this_+0x10);
        f32 range=*(f32*)(this_+0x47c);
        x=x*x;
        f32 rangeSquared=range*range;
        y=y*y;
        if(x+y <= rangeSquared) {
            fn_801EB00C(this_+0x464,&pv.x,&out.x);
            u32 flags=*(u32*)(this_+0x230)&0x4000;
            if(!flags && hasBombSlot(this_,e,0x30c) && !hasBombSlot(this_,e,0x30d)) {
                fn_801E5BA8(this_,e,&out.x,0);
            } else if(flags) {
                u8 isZero = out.isZero() != 0;
                if(isZero) continue;
                if(out.z>0.0f) {
                    zero2.setAll(0.0f);
                    *(JGeometry::TVec3<f32>*)(e+0x3c)=zero2;
                    if(!hasBombSlot(this_,e,0x30c)) {
                        s32 j;
                        u8* scan=this_;
                        for(j=0;j<16;scan+=0x14,j++) {
                            if(!scan[0x30c]) {
                                u8* slot=this_+j*0x14+0x308;
                                *(s32*)slot=*(s32*)(e+0x198);
                                slot[4]=1;
                                break;
                            }
                        }
                    }
                }
                sum.x=pv.x;sum.y=pv.y;sum.z=pv.z;
                sum.add(out);
                if(sum.z>*(f32*)(this_+0x478)) fn_801E5BA8(this_,e,&out.x,1);
                *(JGeometry::TVec3<f32>*)(e+0xc)=sum;
            }
        }
    }
}
#pragma opt_lifetimes reset
extern "C" f32 lbl_8053F578;
extern "C" s32 fn_8023F264(s32 i);
extern "C" s32 fn_80236B50(s32 i);
extern "C" s32 fn_8022D75C(s32 i);
extern "C" s32 fn_8023DE58(s32 i);
extern "C" void fn_801D789C(u8* p);
extern "C" s32 fn_80230188(s32 i);
extern "C" void fn_80230224(s32 i, s32 b);
extern "C" s32 fn_801D08B4(u8* this_, s32 i, u8* pos, f32 range);
extern "C" f32* GetPlayerPosition(s32 i);
extern "C" void fn_80236074(s32 i, s32 a, s32 b);
extern "C" void fn_801EB00C(u8* a, f32* b, f32* c);
extern "C" s32 fn_802300EC(s32 i);
extern "C" s32 fn_80236BEC(s32 i);
extern "C" void fn_80230C6C(s32 i);
extern "C" void fn_80230AD4(s32 i);
extern "C" s32 fn_80230CFC(s32 i);
extern "C" void fn_8021BD18(u8* p, s32 v);
extern "C" void fn_8021BCBC(u8* p);
extern "C" void fn_80230498(s32 i, f32* v, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void fn_8022CB94(s32 i);
extern "C" s32 fn_80238548(s32 i, s32 b, f32* p, s32 d);
extern "C" void fn_8023DFF4(s32 i, f32* v);
extern "C" void fn_8022CD48(s32 i);
// Bogf_UpdateVortexPlayers: what the boss's vortex does to the players. It pulls in those in range, and lifts
// and spins those who reach the middle, who lose rupees all the while. Once they're at the top it throws them
// out, hurting them; when the vortex ends, it drops them.
// Both loops step a Bogf pointer by one player slot, so mPlayers[0] of it is the slot of the loop's player.
extern "C" void fn_801E5754(Bogf* bogf) {
    s32 j;
    s32 i;
    Bogf* slot;
    Bogf* checkedSlot;
    s32 room;
    JGeometry::TVec3<f32> playerPos;
    JGeometry::TVec3<f32> newPos;
    JGeometry::TVec3<f32> pull;
    f32 hitFrom[2];
    f32 bogfDx, bogfDy;
    u8 dropped, thrown;
    s32 wasHit;

    // Let go of players who left the game or the room, or whom something else took over.
    for (i = 0, checkedSlot = bogf; i < 4;
         i++, checkedSlot = (Bogf*)((u8*)checkedSlot + sizeof(BogfCaughtPlayer))) {
        if (checkedSlot->mPlayers[0].mCaught != 0) {
            if (!(u8)fn_8023F264(i) || (u8)fn_80236B50(i) || (u8)fn_8022D75C(i)) goto clear_slot;
            room = bogf->mRoom;
            s32 playerRoom = fn_8023DE58(i);
            if (playerRoom != room) {
clear_slot:
                slot = (Bogf*)&checkedSlot->mPlayers[0];
                fn_801D789C((u8*)slot);
                ((BogfCaughtPlayer*)slot)->mCaught = 0;
                if ((u8)fn_80230188(i)) fn_80230224(i, 0);
            }
        }
    }

    for (j = 0, slot = bogf; j < 4; j++, slot = (Bogf*)((u8*)slot + sizeof(BogfCaughtPlayer))) {
        if (slot->mPlayers[0].mCooldown > 0) {
            if (slot->mPlayers[0].mCooldown > 0) --*(volatile s32*)&slot->mPlayers[0].mCooldown;
            continue;
        }
        if (!slot->mPlayers[0].mCaught &&
            !(u8)fn_801D08B4((u8*)bogf, j, (u8*)&bogf->mPos, bogf->mVortexRadius)) continue;
        bogfDy = bogf->mPos.y - bogf->mPrevPos.y;
        bogfDx = bogf->mPos.x - bogf->mPrevPos.x;
        f32* pos = GetPlayerPosition(j);
        playerPos.x = pos[0];
        playerPos.y = pos[1];
        playerPos.z = pos[2];
        if (slot->mPlayers[0].mCaught) {
            playerPos.x += bogfDx;
            playerPos.y += bogfDy;
            if (bogf->mFlags & BOGF_FLAG_VORTEX_ON) {
                ++*(volatile s32*)&slot->mPlayers[0].mCaughtFrames;
                if (slot->mPlayers[0].mCaughtFrames % BOGF_RUPEE_LOSS_INTERVAL == 0) {
                    fn_80236074(j, BOGF_RUPEE_LOSS, 0);
                }
            }
        }
        fn_801EB00C(bogf->mVortex, &playerPos.x, &pull.x);
        if (pull.z > lbl_8053F578) {
            // In the middle, where it lifts.
            if ((bogf->mFlags & BOGF_FLAG_VORTEX_ON) && !(u8)fn_80230188(j) && (u8)fn_802300EC(j) &&
                !(u8)fn_80236BEC(j)) {
                fn_80230C6C(j);
                fn_80230AD4(j);
                slot->mPlayers[0].mCaught = 1;
                fn_8021BD18((u8*)&slot->mPlayers[0].mSpinFrame, fn_80230CFC(j));
            }
            if (!(u8)fn_80230188(j)) {
                if ((bogf->mFlags & BOGF_FLAG_VORTEX_ON) && !(u8)fn_80236BEC(j)) {
                    pull.x += bogfDx;
                    pull.y += bogfDy;
                    fn_8023DFF4(j, &pull.x);
                    fn_8022CD48(j);
                }
            } else {
                newPos.x = playerPos.x;
                newPos.y = playerPos.y;
                newPos.z = playerPos.z;
                newPos.add(pull);
                fn_8021BCBC((u8*)&slot->mPlayers[0].mSpinFrame);
                fn_80230498(j, &newPos.x, slot->mPlayers[0].mSpinFrame, 255, -128, -128, 0);
                fn_8022CB94(j);
                dropped = 0;
                thrown = 0;
                wasHit = 0;
                hitFrom[0] = playerPos.x;
                hitFrom[1] = playerPos.y;
                hitFrom[0] -= pull.x;
                hitFrom[1] -= pull.y;
                if (!(bogf->mFlags & BOGF_FLAG_VORTEX_ON)) {
                    dropped = 1;
                    wasHit = fn_80238548(j, 0, hitFrom, BOGF_HIT_ACTION_DROPPED);
                } else if (newPos.z > bogf->mVortexTop) {
                    thrown = 1;
                    wasHit = fn_80238548(j, bogf->mDamage, hitFrom, BOGF_HIT_ACTION_THROWN);
                }
                if (dropped || thrown) {
                    fn_80230224(j, 0);
                    fn_801D789C((u8*)&slot->mPlayers[0]);
                    slot->mPlayers[0].mCaught = 0;
                    if ((u8)wasHit) slot->mPlayers[0].mCooldown = BOGF_HIT_COOLDOWN;
                    else slot->mPlayers[0].mCooldown = BOGF_RELEASE_COOLDOWN;
                }
            }
        } else if ((bogf->mFlags & BOGF_FLAG_VORTEX_ON) && !(GetPlayerPosition(j)[2] >= bogf->mVortexTop) &&
                   !(u8)fn_80236BEC(j)) {
            fn_8023DFF4(j, &pull.x);
            fn_8022CD48(j);
        }
    }
}

extern "C" f32 lbl_8053F578;
extern "C" f32 lbl_8053F580;
extern "C" f32 lbl_8053F584;
extern "C" f32 lbl_8053F588;
extern "C" f32 lbl_8053F58C;
extern "C" f32 lbl_8053F590;
extern "C" f32 lbl_8053F594;
extern "C" f32 lbl_8053F598;
extern "C" s32 fn_801D05F8(u8* this_, u8* pos, f32 range);
extern "C" s16 fn_801D0280(const u8* this_, s32 idx = -1);

// Throws the caught bomb `actorId` out: along dir, or when it's lifted, at the nearest player.
static inline void throwBomb(Bogf* bogf, s32 actorId, const f32* dir, u8 lifted) {
    JGeometry::TVec2<f32> v;
    for (int i = 0; i < 16; i++) {
        if (bogf->mBombs[i].mCaught == 0 || bogf->mBombs[i].mActorId != actorId) {
            continue;
        }
        if (lifted == 0) {
            v.set(dir[0], dir[1]);
            v.normalize();
            v.scale(lbl_8053F58C);
            bogf->mBombs[i].mVelocity.set(v.x, v.y, lbl_8053F590);
            bogf->mBombs[i].mThrown = 1;
            return;
        } else {
            s32 player = fn_801D05F8((u8*)bogf, (u8*)&bogf->mPos, lbl_8053F594);
            if (player >= 0 && bogf->mPlayers[player].mCaught == 0) {
                u16 angle = fn_801D0280((u8*)bogf, player);
                v.set(JMath::sincosTable_.mTable[angle >> 5].first, JMath::sincosTable_.mTable[angle >> 5].second);
            } else {
                v.set(dir[0], dir[1]);
                v.normalize();
            }
            v.scale(lbl_8053F598);
            bogf->mBombs[i].mVelocity.set(v.x, v.y, lbl_8053F588);
            bogf->mBombs[i].mThrown = 1;
            return;
        }
    }
}
extern "C" void fn_801E5BA8(u8* this_, u8* actor, BombThrowDir* dir, u8 flag) {
    JGeometry::TVec2<f32> v;
    s32 id = *(s32*)(actor + 0x198);
    for (int i = 0; i < 16; i++) {
        if (((Bogf*)this_)->mBombs[i].mCaught == 0 || ((Bogf*)this_)->mBombs[i].mActorId != id) {
            continue;
        }
        if (flag == 0) {
            v.set(dir[0], dir[1]);
            v.normalize();
            v.scale(lbl_8053F58C);
            ((JGeometry::TVec3<f32>*)(this_ + i * 0x14 + 0x310))->set(v.x, v.y, lbl_8053F590);
            *(u8*)(this_ + i * 0x14 + 0x30d) = 1;
            return;
        } else {
            s32 idx = fn_801D05F8(this_, this_ + 0xc, lbl_8053F594);
            if (idx >= 0 && this_[idx * 0x18 + 0x2a8] == 0) {
                u16 ang = fn_801D0280(this_, idx);
                v.set(JMath::sincosTable_.mTable[ang >> 5].first, JMath::sincosTable_.mTable[ang >> 5].second);
            } else {
                v.set(dir[0], dir[1]);
                v.normalize();
            }
            v.scale(lbl_8053F598);
            ((JGeometry::TVec3<f32>*)(this_ + i * 0x14 + 0x310))->set(v.x, v.y, lbl_8053F588);
            *(u8*)(this_ + i * 0x14 + 0x30d) = 1;
            return;
        }
    }
}

