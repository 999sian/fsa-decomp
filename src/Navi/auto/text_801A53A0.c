#include "types.h"
extern u8 lbl_802EE640[][3];
#include "dolphin/mtx.h"
#include "JSystem/J3D/J3DTevBlock.h"
#include "JSystem/J3D/J3DDrawBuffer.h"
#include "JSystem/J3D/J3DMaterial.h"
#include "JSystem/J3D/J3DPacket.h"
#include "JSystem/J3D/J3DSys.h"
#include "JSystem/J3D/J3DTexture.h"
#include "dolphin/gd.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801a53a0-0x801a7b40 (33 functions). split_file divides it into the game's real files.

struct VObj_801A7A38 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

extern "C" void fn_801E10DC(void* p);
extern u8 lbl_8029B188[];

extern "C" void fn_801A59E8(u8*, Mtx);
extern "C" void fn_801E012C(void);
extern "C" void fn_801A66A8(u8* param_1, s32 param_2);
extern "C" void fn_801A670C(u8* param_1, s32 param_2);
extern "C" void fn_801A676C(u8* param_1, s32 param_2, u8 param_3);
extern "C" void fn_801A6CEC(u8* param_1, s32 param_2);
extern u8 lbl_802F0408[];
extern u8 lbl_802F0B08[32][3];
extern u8 g_j3dSys[];
extern u32* lbl_802FFA80;
extern "C" void fn_8018F6A4(u32 a, f32 b, f32 c, f32 d);
extern "C" void fn_8018F27C(u32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
extern "C" void fn_8018F594(u32 a, u32* b);
extern "C" void fn_8018F890(u32 a, f32 b, f32 c, f32 d);
extern "C" void fn_801A53A0(u8* param_1, u32 param_2) {
    extern u32* lbl_802FFA80;
    u32 local;
    u32 mask;
    if ((lbl_802FFA80[2] + 0x48) > lbl_802FFA80[3]) {
        fn_801E012C();
    }
    mask = 1 << param_2;
    fn_8018F6A4(mask, *(f32*)(param_1 + 0x0), *(f32*)(param_1 + 0x4), *(f32*)(param_1 + 0x8));
    fn_8018F27C(mask, *(f32*)(param_1 + 0x1c), *(f32*)(param_1 + 0x20), *(f32*)(param_1 + 0x24), *(f32*)(param_1 + 0x28), *(f32*)(param_1 + 0x2c), *(f32*)(param_1 + 0x30));
    local = *(u32*)(param_1 + 0x18);
    fn_8018F594(mask, &local);
    fn_8018F890(mask, *(f32*)(param_1 + 0xc), *(f32*)(param_1 + 0x10), *(f32*)(param_1 + 0x14));
}

extern "C" void fn_801A598C(u8* param_1, s32 param_2) {
    if (*(u32*)(g_j3dSys + 0x34) & 0x40000000) {
        fn_801A670C(param_1, param_2);
    } else {
        fn_801A66A8(param_1, param_2);
    }
}

extern "C" void fn_801A59C8(u8* p, Mtx view) {
    fn_801A59E8(p, view);
}

extern Mtx lbl_8029AFC0, lbl_8029AFF0;
extern "C" void fn_8019349C(void*, void*, Mtx);
extern "C" void fn_80193604(void*, Mtx);
extern "C" void fn_80193550(void*, void*, Mtx);
extern "C" void fn_801936B4(void*, Mtx);
extern "C" void fn_8019381C(Mtx, void*, Mtx);
extern "C" void fn_801C5DA8(Mtx, Mtx, Mtx);
extern "C" void fn_801A59E8(u8* p, Mtx view) {
    Mtx44 a;
    Mtx44 b;
    u32 maya = (p[1] >> 7) & 1;
    switch (p[1] & 0x3f) {
    case 8:
    case 9:
    case 11:
        if (maya == 0) {
            fn_8019349C(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_80193604(p + 0x10, b);
        }
        fn_801C5DA8(b, lbl_8029AFC0, b);
        fn_8019381C(b, p + 0x24, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 7:
        if (maya == 0) {
            fn_8019349C(p + 0x10, p + 4, a);
        } else if (maya == 1) {
            fn_80193604(p + 0x10, a);
        }
        fn_801C5DA8(a, lbl_8029AFC0, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 10:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_801C5DA8(b, lbl_8029AFF0, b);
        fn_8019381C(b, p + 0x24, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 6:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, a);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, a);
        }
        fn_801C5DA8(a, lbl_8029AFF0, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 1:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, a);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, a);
        }
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 2:
    case 3:
    case 5:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_8019381C(b, p + 0x24, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 4:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_8019381C(b, p + 0x24, (MtxPtr)(p + 0x64));
        break;
    default:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, (MtxPtr)(p + 0x64));
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, (MtxPtr)(p + 0x64));
        }
        break;
    }
}

extern Mtx lbl_8029B050, lbl_8029B080;
extern "C" void fn_801A5CD4(u8* p, Mtx view) {
    Mtx44 a;
    Mtx44 b;
    u32 maya = (p[1] >> 7) & 1;
    switch (p[1] & 0x3f) {
    case 8:
    case 11:
        if (maya == 0) {
            fn_8019349C(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_80193604(p + 0x10, b);
        }
        fn_801C5DA8(b, lbl_8029B050, b);
        fn_8019381C(b, p + 0x24, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 9:
        if (maya == 0) {
            fn_8019349C(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_80193604(p + 0x10, b);
        }
        fn_801C5DA8(b, lbl_8029B050, b);
        fn_8019381C(b, p + 0x24, (MtxPtr)(p + 0x64));
        break;
    case 7:
        if (maya == 0) {
            fn_8019349C(p + 0x10, p + 4, a);
        } else if (maya == 1) {
            fn_80193604(p + 0x10, a);
        }
        fn_801C5DA8(a, lbl_8029B050, (MtxPtr)(p + 0x64));
        break;
    case 10:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_801C5DA8(b, lbl_8029B080, b);
        fn_8019381C(b, p + 0x24, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 6:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, a);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, a);
        }
        fn_801C5DA8(a, lbl_8029B080, (MtxPtr)(p + 0x64));
        break;
    case 1:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, (MtxPtr)(p + 0x64));
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, (MtxPtr)(p + 0x64));
        }
        break;
    case 2:
    case 5:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_8019381C(b, p + 0x24, a);
        fn_801C5DA8(a, view, (MtxPtr)(p + 0x64));
        break;
    case 3:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_8019381C(b, p + 0x24, (MtxPtr)(p + 0x64));
        break;
    case 4:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, b);
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, b);
        }
        fn_8019381C(b, p + 0x24, (MtxPtr)(p + 0x64));
        break;
    default:
        if (maya == 0) {
            fn_80193550(p + 0x10, p + 4, (MtxPtr)(p + 0x64));
        } else if (maya == 1) {
            fn_801936B4(p + 0x10, (MtxPtr)(p + 0x64));
        }
        break;
    }
}

extern "C" BOOL fn_801A602C(u8* param_1) {
    if (param_1[1] >= 0x80 && param_1[1] <= 0xBB) {
        return TRUE;
    }
    return FALSE;
}

extern "C" void fn_80190684(void* param_1, u16 param_2);
extern u8 g_j3dSys[];
extern "C" u16 fn_801A6050(void* param_1) {
    return *(u32*)((u8*)param_1 + 1);
}

extern u16 lbl_802EE5D4[][4];
extern "C" void fn_801905F4(u32,void*);
extern "C" void fn_8019054C(u32,u16,u16,u32);
extern "C" void fn_801903A0(u32,u8,u8,u8,u8,f32,f32,f32,u8,u8,u8);
extern "C" void fn_801907F0(void*,u32,u32);
extern "C" void fn_80190758(u32,u32,u8);
extern "C" void fn_801A605C(u32 id, u16* index) {
    unsigned int n = *index;
    ResTIMG* t = ((J3DSys*)g_j3dSys)->getTexture()->getResTIMG((u16)n);
    lbl_802EE5D4[id][0] = t->mSizeX;
    lbl_802EE5D4[id][1] = t->mSizeY;
    GDOverflowCheck(20);
    fn_801905F4(id, (u8*)t + t->mImageDataOffset);
    fn_8019054C(id, t->mSizeX, t->mSizeY, t->mTextureFormat & 15);
    fn_801903A0(id, t->mWrapS, t->mWrapT, t->mMinFilterType, t->mMagFilterType,
                0.125f * t->mMinLOD, 0.125f * t->mMaxLOD, 0.01f * t->mLODBias,
                t->mIsBiasClamp, t->mDoEdgeLOD, t->mIsMaxAnisotropy);
    if (t->mPaletteFormat == 1) {
        u32 size = 1;
        if (t->mPaletteEntryCount > 16) size = 16;
        GDOverflowCheck(20);
        u32 addr = 0xf0000 + (id << 13);
        fn_801907F0((u8*)t + t->mPaletteOffset, addr, size);
        fn_80190758(id, addr, t->mLutFormat);
    }
}

extern "C" void fn_801A6214(void* param_1, const u16* param_2) {
    fn_80190684(param_1, param_2[0]);
}

extern "C" void fn_801A6238(u8* param_1) {
    if (*param_1 == 1) {
        *(u8**)(g_j3dSys + 0x118) = param_1 + 4;
    } else {
        *(u8**)(g_j3dSys + 0x118) = NULL;
    }
}

#pragma use_lmw_stmw off
extern "C" void fn_801A626C(void) {
    u8 matrices[] = {30, 33, 36, 39, 42, 45, 48, 51, 54, 57, 60};
    u32 i, j;
    int k;
    u32 row;
    for (i = 0, row = 0; i < 11; i++, row += 231) {
        for (j = 0; j < 21; j++) {
            for (k = 0; k < 11; k++) {
                u32 idx = k + (j * 11 + row);
                lbl_802EE640[idx][0] = i;
                lbl_802EE640[idx][1] = j;
                lbl_802EE640[idx][2] = matrices[k];
            }
        }
    }
}
#pragma use_lmw_stmw reset
extern u8 J3DTevs_alphaCmpTable[][3];
#pragma use_lmw_stmw off
/**
 * Fills J3DTevs_alphaCmpTable, which turns an alpha compare ID (see calcAlphaCmpID) back into its parts:
 * the first comparison (GXCompare), the operator joining both (GXAlphaOp) and the second comparison.
 * It's makeAlphaCmpTable of JSystem's J3DTevs.cpp.
 */
extern "C" void J3DTevs_makeAlphaCmpTable(void) {
    u32 comp0, op, comp0Offset, opOffset;
    for (comp0 = 0, comp0Offset = 0; comp0 < 8; comp0++, comp0Offset += 32) {
        for (op = 0, opOffset = 0; op < 4; op++, opOffset += 8) {
            for (u32 comp1 = 0; comp1 < 8; comp1++) {
                u32 id = comp0Offset + opOffset + comp1;
                J3DTevs_alphaCmpTable[id][0] = comp0;
                J3DTevs_alphaCmpTable[id][1] = op;
                J3DTevs_alphaCmpTable[id][2] = comp1;
            }
        }
    }
}
#pragma use_lmw_stmw reset
extern "C" void fn_801A652C(void) {
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 2; k++) {
                int index = ((j << 1) | (i << 4)) + k;
                lbl_802F0B08[index][0] = i;
                lbl_802F0B08[index][1] = j;
                lbl_802F0B08[index][2] = k;
            }
        }
    }
}

extern "C" void fn_801A6664(void) {
    u8* p = lbl_802F0408;
    s32 i = 0;
    do {
        p[0] = i >> 6;
        p[1] = (i >> 4) & 3;
        p[2] = (i >> 2) & 3;
        p[3] = i & 3;
        i++;
        p += 4;
    } while (i < 0x100);
}

extern "C" void fn_801A66A8(u8* param_1, s32 param_2) {
    if ((u32)(lbl_802FFA80[2] + 0x35) > (u32)lbl_802FFA80[3]) {
        fn_801E012C();
    }
    fn_801A676C(param_1 + 0x64, param_2 * 3 + 0x1e, *param_1);
}

extern "C" void fn_801A670C(u8* param_1, s32 param_2) {
    if ((u32)(lbl_802FFA80[2] + 0x35) > (u32)lbl_802FFA80[3]) {
        fn_801E012C();
    }
    fn_801A6CEC(param_1 + 0x64, param_2 * 3 + 0x40);
}

extern f32 lbl_80301D38;
extern f32 lbl_80301D3C;
extern f64 lbl_80301D40;
extern "C" int fn_8015AA60(int a, int b);
extern "C" void fn_801A73A4(u8* p);
extern "C" void fn_801A7258(u8* param_1) {
    *(u32*)(param_1 + 0x8) = 0;
    *(u32*)(param_1 + 0xc) = 0;
    *(f32*)(param_1 + 0x10) = lbl_80301D38;
    *(f32*)(param_1 + 0x14) = lbl_80301D3C;
    *(u32*)(param_1 + 0x1c) = 0;
    *(u32*)(param_1 + 0x20) = 0;
    *(u32*)(param_1 + 0x4) = 0x20;
    *(f32*)(param_1 + 0x18) = (*(f32*)(param_1 + 0x14) - *(f32*)(param_1 + 0x10)) / (f32)*(u32*)(param_1 + 0x4);
}

extern "C" u32 fn_801A72C0(u8* param_1, s32 param_2) {
    *(u32*)param_1 = fn_8015AA60(param_2 << 2, 0x20);
    *(s32*)(param_1 + 0x4) = param_2;
    fn_801A73A4(param_1);
    *(f32*)(param_1 + 0x18) = (*(f32*)(param_1 + 0x14) - *(f32*)(param_1 + 0x10)) / (f32)*(u32*)(param_1 + 0x4);
    return 0;
}

extern "C" void fn_8015AB40(void* p);
extern "C" void fn_8015AB1C(void* p);
extern "C" void fn_801A73A4(u8* p);
extern "C" void fn_80193E40(u32 a, u8* b);
extern "C" u32* fn_801A7344(u32* param_1, s16 param_2) {
    if (param_1 != NULL) {
        fn_801A73A4((u8*)param_1);
        fn_8015AB40(*(void**)param_1);
        param_1[0] = 0;
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_801A73A4(u8* param_1) {
    u32 i;
    u32 count;
    u32 off;

    i = 0;
    count = *(u32*)(param_1 + 4);
    if (count != 0) {
        if (count > 8) {
            off = 0;
            for (; count - 8 > 0; i += 8, off += 0x20) {
                *(u32*)(*(u8**)param_1 + off) = 0;
                *(u32*)(*(u8**)param_1 + off + 4) = 0;
                *(u32*)(*(u8**)param_1 + off + 8) = 0;
                *(u32*)(*(u8**)param_1 + off + 12) = 0;
                *(u32*)(*(u8**)param_1 + off + 16) = 0;
                *(u32*)(*(u8**)param_1 + off + 20) = 0;
                *(u32*)(*(u8**)param_1 + off + 24) = 0;
                *(u32*)(*(u8**)param_1 + off + 28) = 0;
            }
        }
        for (; i < count; i++) {
            *(u32*)(*(u8**)param_1 + i * 4) = 0;
        }
    }
    *(u32*)(param_1 + 0x20) = 0;
}

extern "C" bool J3DMatPacket_isSame(void* matPacket, void* other);
extern "C" void J3DMatPacket_addShapePacket(void* matPacket, void* shapePacket);
#pragma use_lmw_stmw off
// Adds a material packet to the draw buffer, in the list picked by the address of its first texture's image, so
// materials that share a texture are drawn together. If the list already has a packet with the same material, that
// one takes over this packet's shapes and FALSE is returned. Packets whose material has changed go in the first list
// without being compared. JSystem's J3DDrawBuffer::entryMatSort.
extern "C" BOOL J3DDrawBuffer_entryMatSort(J3DDrawBuffer* buffer, J3DMatPacket* matPacket) {
    matPacket->drawClear();
    matPacket->getShapePacket()->drawClear();
    if (matPacket->mDiffFlag & J3DMatPacket::J3DMP_IsChanged) {
        matPacket->mNextPacket = buffer->mBuffer[0];
        buffer->mBuffer[0] = matPacket;
        return TRUE;
    }
    J3DMaterial* material = matPacket->mMaterial;
    J3DTexture* texture = ((J3DSys*)g_j3dSys)->mTexture;
    J3DTevBlock* tevBlock = material->mTevBlock;
    u16 texNo = tevBlock->getTexNo(0);
    u32 hash;
    if (texNo == 0xffff) {
        hash = 0;
    } else {
        ResTIMG* image = &texture->mRes[texNo];
        hash = ((u32)image + image->mImageDataOffset) >> 5;
    }
    u32 slot = hash & (buffer->mBufferSize - 1);
    if (!buffer->mBuffer[slot]) {
        buffer->mBuffer[slot] = matPacket;
        return TRUE;
    }
    for (J3DMatPacket* packet = (J3DMatPacket*)buffer->mBuffer[slot]; packet; packet = (J3DMatPacket*)packet->mNextPacket) {
        if (J3DMatPacket_isSame(packet, matPacket)) {
            J3DMatPacket_addShapePacket(packet, matPacket->mShapePacket);
            return FALSE;
        }
    }
    matPacket->mNextPacket = buffer->mBuffer[slot];
    buffer->mBuffer[slot] = matPacket;
    return TRUE;
}

extern "C" BOOL fn_801A75E8(J3DDrawBuffer* buffer, J3DMatPacket* matPacket) {
    J3DMaterialAnm* anm = matPacket->mMaterialAnm;
    u32 slot = (u32)anm & (buffer->mBufferSize - 1);
    if (!anm) {
        return J3DDrawBuffer_entryMatSort(buffer, matPacket);
    }
    matPacket->drawClear();
    matPacket->getShapePacket()->drawClear();
    if (!buffer->mBuffer[slot]) {
        buffer->mBuffer[slot] = matPacket;
        return TRUE;
    }
    for (J3DMatPacket* packet = (J3DMatPacket*)buffer->mBuffer[slot]; packet; packet = (J3DMatPacket*)packet->mNextPacket) {
        if (packet->mMaterialAnm == anm) {
            J3DMatPacket_addShapePacket(packet, matPacket->mShapePacket);
            return FALSE;
        }
    }
    matPacket->mNextPacket = buffer->mBuffer[slot];
    buffer->mBuffer[slot] = matPacket;
    return TRUE;
}

#pragma use_lmw_stmw reset

extern "C" BOOL fn_801A77D0(u8* buffer, u8* packet) {
    *(u8**)(packet + 4) = NULL;
    *(u8**)(packet + 8) = NULL;
    u8* shape = *(u8**)(packet + 0x2c);
    *(u8**)(shape + 4) = NULL;
    *(u8**)(shape + 8) = NULL;
    MtxPtr m = *(MtxPtr*)(buffer + 0x1c);
    Vec pos;
    pos.x = m[0][3];
    pos.y = m[1][3];
    pos.z = m[2][3];
    Vec v = pos;
    f32* row = (f32*)(g_j3dSys + 0x20);
    f32 depth = -((v.z * row[2] + v.x * row[0]) + (lbl_80301D38 * row[3] + v.y * row[1]));
    f32 step = *(f32*)(buffer + 0x18);
    u32 index;
    if (*(f32*)(buffer + 0x10) + step < depth) {
        if (*(f32*)(buffer + 0x14) - step > depth) {
            index = (u32)(depth / step);
        } else {
            index = *(u32*)(buffer + 4) - 1;
        }
    } else {
        index = 0;
    }
    index = *(u32*)(buffer + 4) - 1 - index;
    *(u8**)(packet + 4) = (*(u8***)buffer)[index];
    (*(u8***)buffer)[index] = packet;
    return TRUE;
}

extern "C" BOOL fn_801A78EC(u8* param_1, u8* param_2) {
    *(u32*)(param_2 + 4) = 0;
    *(u32*)(param_2 + 8) = 0;
    u8* p = *(u8**)(param_2 + 0x2c);
    *(u32*)(p + 4) = 0;
    *(u32*)(p + 8) = 0;
    if (*(u32*)(param_1 + 0x20) != 0) {
        fn_80193E40(*(u32*)(param_1 + 0x20), param_2);
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL fn_801A793C(u8* param_1, u8* param_2) {
    *(u32*)(param_2 + 4) = 0;
    *(u32*)(param_2 + 8) = 0;
    u8* p = *(u8**)(param_2 + 0x2c);
    *(u32*)(p + 4) = 0;
    *(u32*)(p + 8) = 0;
    u32 v = *(u32*)(param_1 + 0x20);
    if (v != 0) {
        fn_80193E40(v, *(u8**)(param_2 + 0x2c));
        return TRUE;
    }
    return FALSE;
}

extern "C" BOOL fn_801A7990(u32** param_1, u32* param_2) {
    param_2[1] = 0;
    param_2[2] = 0;
    u32* p = (u32*)param_2[11];
    p[1] = 0;
    p[2] = 0;
    param_2[1] = (*param_1)[0];
    (*param_1)[0] = (u32)param_2;
    return TRUE;
}

extern "C" BOOL fn_801A79C4(u32** param_1, u32* param_2, u16 param_3) {
    param_2[1] = (*param_1)[param_3];
    (*param_1)[param_3] = (u32)param_2;
    return TRUE;
}

extern "C" void fn_801A79E4(u8* param_1) {
    fn_801E10DC(param_1);
}

extern "C" void fn_801A7A38(u32* param_1) {
    u32** arr;
    u32 count;
    u32 i;
    u32* node;
    arr = (u32**)param_1[0];
    count = param_1[1];
    for (i = 0; i < count; arr++, i++) {
        node = *arr;
        while (node != NULL) {
            ((VObj_801A7A38*)node)->v1();
            node = (u32*)node[1];
        }
    }
}

extern "C" void fn_801A7ABC(u32* param_1) {
    u32 count;
    u32** arr;
    u32** p;
    s32 i;
    count = param_1[1];
    arr = (u32**)param_1[0];
    i = count - 1;
    p = arr + i;
    for (; i >= 0; p--, i--) {
        u32* node = *p;
        while (node != NULL) {
            ((VObj_801A7A38*)node)->v1();
            node = (u32*)node[1];
        }
    }
}

