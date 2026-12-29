#include "dolphin/mtx.h"
#include "JSystem/JParticle/JPABlock.h"
#include "JSystem/JParticle/JPAEmitter.h"
#include "JSystem/JParticle/JPAField.h"
#include "JSystem/JUtility/JUTAssert.h"
#include "types.h"

void JPAFieldBase::calcAffect(JPAFieldBlock *block, JPABaseParticle *particle)
{
    JGeometry::TVec3f vec = _04;
    if (!particle->checkStatus(0x4) && block->checkStatus(0x8 | 0x30 | 0x40)) {
        vec.scale(calcFadeAffect(block, particle->mTime));
    }

    switch (block->getAddType()) {
    case 0:
        particle->mVelType0.add(vec);
        break;
    case 1:
        particle->mVelType1.add(vec);
        break;
    case 2:
        particle->mVelType2.add(vec);
        break;
    }
}

f32 JPAFieldBase::calcFadeAffect(JPAFieldBlock *block, f32 time) const
{
    f32 fadeAffect = 1.0f;
    if ((block->checkStatus(0x8) && time < block->getEnTime()) || (block->checkStatus(0x10) && time >= block->getDisTime())) {
        fadeAffect = 0.0f;

    } else if (block->checkStatus(0x40) && time >= block->getFadeOutTime()) {
        fadeAffect = (block->getDisTime() - time) * block->getFadeOutRate();

    } else if (block->checkStatus(0x20) && time < block->getFadeInTime()) {
        fadeAffect = (time - block->getEnTime()) * block->getFadeInRate();
    }

    return fadeAffect;
}

void JPAFieldGravity::prepare(JPAEmitterWorkData *workData, JPAFieldBlock *block)
{
    if (block->checkStatus(2)) {
        _04.scale(block->getMag(), block->getDir());
    } else {
        PSMTXMultVecSR(workData->mRotationMtx, (Vec*)&block->getDir(), (Vec*)&_04);
        _04.scale(block->getMag());
    }
}

void JPAFieldGravity::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle) { calcAffect(block, particle); }

void JPAFieldAir::prepare(JPAEmitterWorkData *workData, JPAFieldBlock *block)
{
    JGeometry::TVec3f normVec;
    normVec.normalize(block->getDir());
    if (block->checkStatus(2)) {
        _04.scale(block->getMag(), normVec);
    } else {
        PSMTXMultVecSR(workData->mRotationMtx, (Vec*)&normVec, (Vec*)&_04);
        _04.scale(block->getMag());
    }
}

void JPAFieldAir::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    calcAffect(block, particle);
    if (block->checkStatus(4)) {
        f32 len = particle->mVelType1.length();
        if (len > block->getMagRndm()) {
            particle->mVelType1.scale(block->getMagRndm() / len);
        }
    }
}

void JPAFieldMagnet::prepare(JPAEmitterWorkData* data, JPAFieldBlock* block)
{
    _10.sub(block->getPos(), data->mEmitterPos);
    PSMTXMultVecSR(data->mRotationMtx, (Vec*)&_10, (Vec*)&_10);
}

void JPAFieldMagnet::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    _04.sub(_10, particle->mLocalPosition);
    _04.setLength(block->getMag());
    calcAffect(block, particle);
}

void JPAFieldNewton::prepare(JPAEmitterWorkData* data, JPAFieldBlock* block)
{
    _10.sub(block->getPos(), data->mEmitterPos);
    PSMTXMultVecSR(data->mRotationMtx, (Vec*)&_10, (Vec*)&_10);
    _1C = block->getVal1() * block->getVal1();
}

// Newton (point attraction) field: accelerates the particle toward the field position (_10),
// with inverse-square falloff beyond the cutoff radius squared (_1C), then applies it.
void JPAFieldNewton::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    _04.sub(_10, particle->mLocalPosition);
    f32 distSq = _04.squared();
    if (distSq > _1C) {
        _04.setLength((_1C * (10.0f * block->getMag())) / distSq);
    } else {
        _04.setLength(10.0f * block->getMag());
    }

    calcAffect(block, particle);
}

void JPAFieldVortex::prepare(JPAEmitterWorkData *workData, JPAFieldBlock *block)
{
    PSMTXMultVecSR(workData->mGlobalRot, (Vec*)&block->getDir(), (Vec*)&_10);
    _10.normalize();
    _1C = block->getPos().z * block->getPos().z;
    _20 = 1.0f / _1C;
}

// Swirls the particle around the vortex axis: the force is tangent to the axis, its strength
// blends from getMag() at the axis to getMagRndm() at the radius (and getMagRndm() beyond it).
void JPAFieldVortex::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    JGeometry::TVec3f radial;
    radial.scale(_10.dot(particle->mLocalPosition), _10);
    radial.sub(particle->mLocalPosition, radial);

    f32 strength = radial.squared();
    if (strength > _1C)
        strength = block->getMagRndm();
    else {
        strength = strength * _20;
        f32 outerPart = strength * block->getMagRndm();
        strength = (1.0f - strength) * block->getMag() + outerPart;
    }

    radial.normalize();
    _04.cross(radial, _10);
    _04.scale(strength);

    calcAffect(block, particle);
}

void JPAFieldConvection::prepare(JPAEmitterWorkData *workData, JPAFieldBlock *block)
{
    // Rotate and normalize the two radial basis vectors and the convection axis.
    JGeometry::TVec3f radialBasis;
    JGeometry::TVec3f crossBasis;

    crossBasis.cross(block->getPos(), block->getDir());
    radialBasis.cross(block->getDir(), crossBasis);
    PSMTXMultVecSR(workData->mGlobalRot, (Vec*)&radialBasis, (Vec*)&_10);
    PSMTXMultVecSR(workData->mGlobalRot, (Vec*)&block->getDir(), (Vec*)&_1C);
    PSMTXMultVecSR(workData->mGlobalRot, (Vec*)&crossBasis, (Vec*)&_28);
    _10.normalize();
    _1C.normalize();
    _28.normalize();
}

void JPAFieldConvection::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    JGeometry::TVec3f vec1; // 0x20
    JGeometry::TVec3f vec2; // 0x14
    JGeometry::TVec3f vec3; // 0x8

    vec1.scale(_10.dot(particle->mLocalPosition), _10);
    vec3.scale(_28.dot(particle->mLocalPosition), _28);
    vec1.add(vec3);
    vec1.setLength(vec1, block->getVal1());
    vec2.sub(particle->mLocalPosition, vec1);
    vec3.cross(_1C, vec1);
    _04.cross(vec3, vec2);
    _04.setLength(block->getMag());

    calcAffect(block, particle);
}

// Random field: on particle birth (age 0) and every block->getCycle() frames thereafter,
// picks a random vector with components in [-0.5, 0.5), scales it by the field magnitude
// into _04, and applies the resulting velocity/acceleration to the particle.
void JPAFieldRandom::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    if (!particle->mAge || (block->getCycle() && particle->mAge % block->getCycle() == 0)) {
        JPABaseEmitter* emitter = workData->mEmitter;
        _04.set(emitter->getRandZH(), emitter->getRandZH(), emitter->getRandZH());
        _04.scale(block->getMag());
        calcAffect(block, particle);
    }
}

void JPAFieldDrag::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    if (!particle->checkStatus(4)) {
        f32 fadeAffect = calcFadeAffect(block, particle->mTime);
        particle->mDrag *= 1.0f - fadeAffect * (1.0f - block->getMag());
    } else {
        particle->mDrag *= block->getMag();
    }
}

void JPAFieldSpin::prepare(JPAEmitterWorkData *workData, JPAFieldBlock *block)
{
    JGeometry::TVec3f vec;
    PSMTXMultVecSR(workData->mGlobalRot, (Vec*)&block->getDir(), (Vec*)&vec);
    vec.normalize();
    Mtx mtx;
    PSMTXRotAxisRad(mtx, (Vec*)&vec, block->getMag());
    _10.set(mtx[0][0], mtx[1][0], mtx[2][0]);
    _1C.set(mtx[0][1], mtx[1][1], mtx[2][1]);
    _28.set(mtx[0][2], mtx[1][2], mtx[2][2]);
}

// Spin field: reconstructs the per-frame spin rotation matrix from the three
// precomputed basis columns (_10, _1C, _28), rotates the particle's local
// position, and applies the resulting displacement delta via calcAffect.
void JPAFieldSpin::calc(JPAEmitterWorkData *workData, JPAFieldBlock *block, JPABaseParticle *particle)
{
    Mtx rotMtx;
    rotMtx[0][0] = _10.x;
    rotMtx[1][0] = _10.y;
    rotMtx[2][0] = _10.z;
    rotMtx[0][1] = _1C.x;
    rotMtx[1][1] = _1C.y;
    rotMtx[2][1] = _1C.z;
    rotMtx[0][2] = _28.x;
    rotMtx[1][2] = _28.y;
    rotMtx[2][2] = _28.z;
    rotMtx[0][3] = rotMtx[1][3] = rotMtx[2][3] = 0.0f;
    Vec rotatedPos;
    PSMTXMultVecSR(rotMtx, (Vec*)&particle->mLocalPosition, &rotatedPos);
    _04.set(rotatedPos.x - particle->mLocalPosition.x, rotatedPos.y - particle->mLocalPosition.y, rotatedPos.z - particle->mLocalPosition.z);
    calcAffect(block, particle);
}

JPAFieldBlock::JPAFieldBlock(const u8 *data, JKRHeap *heap)
{
    mData = reinterpret_cast<const Data*>(data);
    init(heap);
}

void JPAFieldBlock::init_jpa(const u8*, JKRHeap*)
{
    // UNUSED FUNCTION
}

// Precomputes the field's fade-in/out rates and initial vectors, then allocates the field object for its type.
void JPAFieldBlock::init(JKRHeap* heap)
{
    mFadeInRate = getFadeInTime() - getEnTime();
    if (mFadeInRate == 0.0f) {
        mFadeInRate = 1.0f;
    } else {
        mFadeInRate = 1.0f / mFadeInRate;
    }

    mFadeOutRate = getDisTime() - getFadeOutTime();
    if (mFadeOutRate == 0.0f) {
        mFadeOutRate = 1.0f;
    } else {
        mFadeOutRate = 1.0f / mFadeOutRate;
    }

    getPosOrig(&mOffset);
    getDirOrig(&mVelocity);
    mSpeed = getMagOrig();

    switch (getType()) {
    case JPAFIELD_Gravity:
        pFld = new (heap, 0) JPAFieldGravity;
        break;
    case JPAFIELD_Air:
        pFld = new (heap, 0) JPAFieldAir;
        break;
    case JPAFIELD_Magnet:
        pFld = new (heap, 0) JPAFieldMagnet;
        break;
    case JPAFIELD_Newton:
        pFld = new (heap, 0) JPAFieldNewton;
        break;
    case JPAFIELD_Vortex:
        pFld = new (heap, 0) JPAFieldVortex;
        break;
    case JPAFIELD_Random:
        pFld = new (heap, 0) JPAFieldRandom;
        break;
    case JPAFIELD_Drag:
        pFld = new (heap, 0) JPAFieldDrag;
        break;
    case JPAFIELD_Convection:
        pFld = new (heap, 0) JPAFieldConvection;
        break;
    case JPAFIELD_Spin:
        pFld = new (heap, 0) JPAFieldSpin;
        break;
    default:
        pFld = nullptr;
#line 483
        JUT_WARNING_F2("JPA : WRONG ID (%d) in field data\n", getType());
        break;
    }
#line 485
    JUT_ASSERT(pFld != 0);
}
