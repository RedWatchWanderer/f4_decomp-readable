// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include <math.h>
#include <string.h>

// @f4 0x1407d6eb0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BGSWaterCollisionManager_ProcessBody {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // thread is inside a physics step

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() const { etMemContextS_2 = previous; }
};

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};

class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpShape : public hkReferencedObject {
  public:
    // The two slots preceding calcAabb follow the inherited reference methods.
    virtual void slot4();
    virtual void slot5();
    virtual void calcAabb(const hkTransformf &transform, hkAabb &aabbOut) const = 0;
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    char pad44[0x68 - 0x44];
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    char pad70[0x90 - 0x70];

    bool isStaticOrKeyframed() const { return (m_flags & 5) != 0; }
    bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }
};

struct hknpMotion {
    hkVector4f m_centerOfMass;
    char pad10[0x10];
    hkHalf m_inverseInertia[4];
    char pad28[0x80 - 0x28];

    __forceinline hkSimdFloat32 getInverseMass() const {
        hkVector4f v;
        v.load<4>(m_inverseInertia);
        return v.getComponent<3>();
    }
    __forceinline hkSimdFloat32 getMass() const {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};

class hknpWorld {
  public:
    char pad000[0x20];
    hknpBody *m_bodies;
    char pad028[0xe0 - 0x28];
    hknpMotion *m_motions;
    char pad0e8[0x5b0 - 0xe8];
    hkVector4f m_gravity;
    char pad5c0[0x690 - 0x5c0];
    mutable hknpThreadSafetyCheck m_check;

    struct ReadAccess {
        hknpThreadSafetyCheck *check;
        __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
        __forceinline void Release() { check->releaseReadAccess(); }
    };
    __forceinline const hknpBody &getBody(hknpBodyId aId) const {
        ReadAccess access(&m_check);
        const hknpBody &body = m_bodies[(int)aId.value()];
        access.Release();
        return body;
    }
    __forceinline const hknpMotion &getMotion(hknpMotionId aId) const {
        ReadAccess access(&m_check);
        const hknpMotion &motion = m_motions[(int)aId.value()];
        access.Release();
        return motion;
    }
    __forceinline const hkVector4f &getGravity() const {
        ReadAccess access(&m_check);
        access.Release();
        return m_gravity;
    }
};

class hknpBSWorld : public hknpWorld {};
class NiAVObject;
class bhkNPCollisionObject {
  public:
    static bhkNPCollisionObject *Getbhk(const hknpBody &);
    const hknpShape *GetShape() const;
    bool IsBodyConstrained() const;
};

struct BodyIdSet {
    struct Entry {
        hknpBodyId key;
        Entry *next;
    };
    struct NoOpPreviousValueFunctor {};
    unsigned pad00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
};

extern NiAVObject *bhkUtilFunctions_GetAVObjectFromBodyID(const hknpBSWorld &arWorld, hknpBodyId aBodyId);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *apAVObjectIn);
extern void hknpWorld_getBodyAabb(const hknpWorld *self, hknpBodyId bodyId, hkAabb &aabbOut);
namespace TESHavokUtilities {
float GetTotalBuoyancy(const hknpBody &arBody);
}

extern void hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(hkVector4f *self, const hkMatrix3f &a, const hkVector4f &b);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *self);
extern void hknpBSWorld_applyBodyImpulseAt(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &impulse,
                          const hkVector4f &position);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *self);
extern void BGSWaterCollisionManager_SetWaterGravityFactor(hknpBSWorld *apPhysicsWorld, hknpBodyId aBodyId, float aGravityFactor);
extern const hkVector4f &hknpWorld_getBodyLinearVelocity(const hknpWorld *self, hknpBodyId bodyId);
extern void hknpWorld_getBodyAngularVelocity(const hknpWorld *self, hknpBodyId bodyId, hkVector4f &angularVelocity);
extern void hknpBSWorld_setBodyLinearVelocity(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &linearVelocity);
extern void hknpBSWorld_setBodyAngularVelocity(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &angularVelocity);
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern bool TESObjectREFR_QUnderwater(TESObjectREFR *self);

extern bool BSTScatterTableKernel_SetAt_LoadedAreaBound(BodyIdSet *self, BodyIdSet::Entry *apTable, unsigned int auiHashValue,
                          const hknpBodyId &aKey, const hknpBodyId &aValue,
                          BodyIdSet::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_LoadedAreaBound(BodyIdSet *self);

extern BodyIdSet BGSWaterCollisionManager_UnderwaterBodySet_at_8; // bodies currently in water
extern BodyIdSet BGSWaterCollisionManager_FrameProcessedBodySet_at_8; // bodies processed this update

extern SettingT<INISettingCollection> NAVMESH_TRIANGLE_PRECUT_MASK_BGSWaterCollisionManager;
extern SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod_2;
extern SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter_2;
extern SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent_2;
extern SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier_2;
extern SettingT<INISettingCollection> fWaterGravityFactor_2;
extern SettingT<GameSettingCollection> fSubmergedMaxSpeed_2;
extern SettingT<GameSettingCollection> fSubmergedLinearDampingH_2;
extern SettingT<GameSettingCollection> fSubmergedLinearDampingV_2;
extern SettingT<GameSettingCollection> fSubmergedAngularDamping_2;

struct WorldWriteLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    __forceinline WorldWriteLock(hknpBSWorld *apWorld) : world(apWorld), mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    __forceinline void Unlock() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

static __forceinline unsigned Hash(const hknpBodyId &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, key.value(), 0);
    return crc;
}

static __forceinline bool Contains(const BodyIdSet &set, const hknpBodyId &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key.value(), 0);
    if (set.entries) {
        const BodyIdSet::Entry *cursor = set.entries + ((set.capacity - 1) & size_t(hash));
        if (cursor && cursor->next) {
            do {
                if (cursor->key.value() == key.value())
                    return true;
                cursor = cursor->next;
            } while (cursor && cursor != set.sentinel);
        }
    }
    return false;
}

static __forceinline void Remove(BodyIdSet &set, const hknpBodyId &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key.value(), 0);
    if (set.entries) {
        BodyIdSet::Entry *entry = set.entries + ((set.capacity - 1) & size_t(hash));
        if (entry->next) {
            BodyIdSet::Entry *previous = 0;
            do {
                if (entry->key.value() == key.value()) {
                    BodyIdSet::Entry *next = entry->next;
                    if (next == set.sentinel) {
                        if (previous)
                            previous->next = set.sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(BodyIdSet::Entry), next, sizeof(BodyIdSet::Entry));
                        next->next = 0;
                    }
                    ++set.freeCount;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != set.sentinel);
        }
    }
}

static __forceinline void Insert(BodyIdSet &set, const hknpBodyId &key) {
    BodyIdSet::NoOpPreviousValueFunctor functor;
    unsigned hash = Hash(key);
    while (!BSTScatterTableKernel_SetAt_LoadedAreaBound(&set, set.entries, hash, key, key, functor))
        BSTScatterTableBase_Rehash_LoadedAreaBound(&set);
}

static __forceinline int IndexOfMaxComponent(const hkVector4f &v) {
    return v(0) < v(1) ? (v(1) < v(2) ? 2 : 1) : (v(0) < v(2) ? 2 : 0);
}

static __forceinline int IndexOfMinComponent(const hkVector4f &v) {
    return v(0) > v(1) ? (v(1) > v(2) ? 2 : 1) : (v(0) > v(2) ? 2 : 0);
}

namespace BGSWaterCollisionManager {
void PlaySplashEffects(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld, float afWaterHeight);
enum RB_RESULT { RB_NONE, RB_LEFT_WATER, RB_IN_WATER, RB_STAYED_IN_WATER };

// src: PC_PDB_2019 0x1407d6eb0
RB_RESULT ProcessBody(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld, float afTime, float afWaterHeight) {
    MemoryContext context(0x22);
    RB_RESULT result = RB_NONE;
    const hknpBody &body = apPhysicsWorld->getBody(aBodyId);
    TESObjectREFR *pRef = TESObjectREFR_FindReferenceFor3D(bhkUtilFunctions_GetAVObjectFromBodyID(*apPhysicsWorld, aBodyId));
    if (pRef)
        pRef->IncRefCount();

    hkAabb aabb;
    hknpWorld_getBodyAabb(apPhysicsWorld, aBodyId, aabb);
    if (aabb.m_min(2) <= afWaterHeight) {
        if (!body.isStaticOrKeyframed() && body.isAddedToWorld()) {
            bhkNPCollisionObject *pColObj = bhkNPCollisionObject::Getbhk(body);
            hkAabb shapeAabb;
            if (pColObj) {
                hkPadSpu<const hknpShape *> pShape = pColObj->GetShape();
                if (pShape)
                    pShape->calcAabb(hkTransformf::getIdentity(), shapeAabb);
            }

            float fBuoyancy = TESHavokUtilities::GetTotalBuoyancy(body);
            bool bConstrained;
            if (pColObj)
                bConstrained = pColObj->IsBodyConstrained();
            else
                bConstrained = false;
            bool bFree = !bConstrained;

            hkVector4f centerOfMass = apPhysicsWorld->getMotion(body.m_motionId).m_centerOfMass;
            float fSubmerged = (afWaterHeight - centerOfMass(2)) / (aabb.m_max(2) - centerOfMass(2));
            if (fSubmerged <= fFloatingObjectStartBobAtSubmergedPercent_2.uValue.f && fBuoyancy > 0.0f)
                fBuoyancy *= fFloatingObjectBobbingForceMultiplier_2.uValue.f;

            float fMass = apPhysicsWorld->getMotion(body.m_motionId).getMass().getReal();
            const hkVector4f &gravity = apPhysicsWorld->getGravity();
            hkVector4f force;
            force.setMul(hkSimdFloat32(-(fMass * fBuoyancy)), gravity);

            hkVector4f dimensions;
            dimensions.setSub(shapeAabb.m_max, shapeAabb.m_min);
            int iMax = IndexOfMaxComponent(dimensions);
            int iMin = IndexOfMinComponent(dimensions);

            hkVector4f forceLocation;
            if (bFree) {
                hkVector4f offset;
                offset.set(0.0f, 0.0f, 0.0f, 0.0f);
                const float &fMin = dimensions(iMin);
                float fMax = dimensions(iMax);
                float fTolerance = fFloatingObjectFlattenedPrecisionMod_2.uValue.f * fMin;
                if (fMax > fMin + fTolerance || fMax < fMin - fTolerance) {
                    offset(iMin) = fFloatingObjectClampOffsetForceDistanceFromCenter_2.uValue.f * fMin * fMax * (fBuoyancy == 0.0f ? 0.0f : 1.0f);
                    hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(&forceLocation, body.m_transform.getRotation(), offset);
                    forceLocation.add(centerOfMass);
                } else {
                    forceLocation = centerOfMass;
                }
            } else {
                forceLocation = centerOfMass;
            }

            hkSimdFloat32 time = hkSimdFloat32::fromFloat(afTime);
            if (centerOfMass(2) < afWaterHeight - fFloatingObjectFlattenedPrecisionMod_2.uValue.f * dimensions(iMin)) {
                WorldWriteLock lock(apPhysicsWorld);
                hkVector4f impulse;
                impulse.setMul(time, force);
                hknpBSWorld_applyBodyImpulseAt(apPhysicsWorld, aBodyId, impulse, forceLocation);
                lock.Unlock();
            }
            BGSWaterCollisionManager_SetWaterGravityFactor(apPhysicsWorld, aBodyId, fWaterGravityFactor_2.uValue.f);

            hkVector4f linVelocity = hknpWorld_getBodyLinearVelocity(apPhysicsWorld, aBodyId);
            float fZ = linVelocity.getComponent<2>().getReal();
            linVelocity(2) = 0.0f;
            fZ *= expf(fSubmergedLinearDampingV_2.uValue.f * -1.0f * afTime);
            if (linVelocity.length<3>().getReal() > fSubmergedMaxSpeed_2.uValue.f)
                linVelocity.mul(expf(fSubmergedLinearDampingH_2.uValue.f * -1.0f * afTime));
            linVelocity(2) = fZ;

            hkVector4f angVelocity;
            hknpWorld_getBodyAngularVelocity(apPhysicsWorld, aBodyId, angVelocity);
            angVelocity.mul(expf(fSubmergedAngularDamping_2.uValue.f * -1.0f * afTime));
            {
                WorldWriteLock lock(apPhysicsWorld);
                hknpBSWorld_setBodyLinearVelocity(apPhysicsWorld, aBodyId, linVelocity);
                hknpBSWorld_setBodyAngularVelocity(apPhysicsWorld, aBodyId, angVelocity);
                lock.Unlock();
            }

            if (Contains(BGSWaterCollisionManager_UnderwaterBodySet_at_8, aBodyId)) {
                result = RB_STAYED_IN_WATER;
            } else {
                if (!pRef || !TESObjectREFR_QUnderwater(pRef))
                    PlaySplashEffects(aBodyId, apPhysicsWorld, afWaterHeight * NAVMESH_TRIANGLE_PRECUT_MASK_BGSWaterCollisionManager.uValue.f);
                result = RB_IN_WATER;
            }
            Insert(BGSWaterCollisionManager_UnderwaterBodySet_at_8, aBodyId);
        }
    } else {
        if (Contains(BGSWaterCollisionManager_UnderwaterBodySet_at_8, aBodyId)) {
            if (!pRef || TESObjectREFR_QUnderwater(pRef))
                PlaySplashEffects(aBodyId, apPhysicsWorld, afWaterHeight * NAVMESH_TRIANGLE_PRECUT_MASK_BGSWaterCollisionManager.uValue.f);
            result = RB_LEFT_WATER;
            BGSWaterCollisionManager_SetWaterGravityFactor(apPhysicsWorld, aBodyId, 1.0f);
        }
        Remove(BGSWaterCollisionManager_UnderwaterBodySet_at_8, aBodyId);
    }
    Insert(BGSWaterCollisionManager_FrameProcessedBodySet_at_8, aBodyId);
    if (pRef)
        pRef->DecRefCount();
    context.Restore();
    return result;
}
}
}   // namespace ns_BGSWaterCollisionManager_ProcessBody
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
