// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "Setting.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"

// @f4 0x140fb05d0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Explosion_PushBody {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMMask3, DirectX_g_XMInfinity, xmm_40a0000040a0000040a0000040a00000;
extern __m128 vHk2BSScaleSC_Explosion, vBS2HkScaleSC_Explosion;
extern float fBS2HkScaleSC_Explosion;
extern SettingT<INISettingCollection> fMaxLinearSpeedAfterExplosion_2;
extern SettingT<GameSettingCollection> fExplosionForceMultAngular, fExplosionForceMultLinear,
    fExplosionMaxImpulse, fExplosionSourceRefMult, fExplosionForceClutterUpBias;

static __forceinline __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// SIMD loads and stores require aligned point storage.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint(const NiPoint3& p) : NiPoint3A(p) {}
    AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
    AlignedPoint operator-(const NiPoint3A& p) const { return _mm_sub_ps(_mm_load_ps(&x), p); }
};

static __forceinline AlignedPoint operator*(const AlignedPoint& point, float scale) {
    return _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(scale));
}

static __forceinline void Unitize(AlignedPoint& direction) {
    __m128 v = _mm_load_ps(&direction.x);
    __m128 square = dot3(v, v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    __m128 unit = _mm_div_ps(v, length);
    __m128 valid = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, valid);
    _mm_store_ps(&direction.x, _mm_and_ps(unit, finite));
}

static __forceinline hkVector4f PhysicsVector(const AlignedPoint& point) {
    hkVector4f v;
    v.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&point.x), vBS2HkScaleSC_Explosion), DirectX_g_XMMask3);
    return v;
}

struct BGSExplosionData {
    char effectsAndProjectile[0x44];
    float fForce;
};
class BGSExplosion {
  public:
    char components[0xd8];
    BGSExplosionData Data;
};
class NiAVObject;
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject*);

class bhkRagdollPenetrationUtil : public BSIntrusiveRefCounted {
  public:
    virtual ~bhkRagdollPenetrationUtil();
    char state[0x3c];
    bool bAttemptToInitializeNextUpdate;
};
template <> class BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> {
  public:
    bhkRagdollPenetrationUtil* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        bhkRagdollPenetrationUtil* p = ptr;
        if (p && !p->DecRef())
            delete p;
    }
};

class hknpBSWorld;
struct hknpBodyId {
    unsigned value;
};
class CFilter {
  public:
    unsigned uiFilter;
};
class bhkNPCollisionObject {
  public:
    char objectState[0x10];
    NiAVObject* m_pkSceneObject;
    bool GetCenterOfMassInWorld(hkVector4f&) const;
    CFilter GetCollisionFilterInfo() const;
    float GetMass() const;
    bool ApplyLinearImpulse(const hkVector4f&);
    bool GetLinearVelocity(hkVector4f&) const;
    bool SetLinearVelocity(const hkVector4f&);
    hknpBodyId GetBodyId() const;
    bool ApplyAngularImpulse(const hkVector4f&);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Resolving a const handle leaves the input unchanged.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

namespace TESHavokUtilities {
float ScaleGameplayImpulseForce(float, CFilter, float, bool);
}
extern hknpBSWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject*);
namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(const hknpBSWorld&, hknpBodyId);
}
extern bool Actor_GetRagdollPenetrationUtil(const Actor*,
                          BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount>&);
namespace BSRandom {
float Float(float, float);
}
class Explosion : public TESObjectREFR {
  public:
    char explosionState[0x594 - 0x110];
    RefHandle hExplodedRef;

  protected:
    void PushBody(bhkNPCollisionObject*);
};

// src: PC_PDB_2019 0x140fb05d0
void Explosion::PushBody(bhkNPCollisionObject* apColObj) {
    if (!apColObj)
        return;
    float force = reinterpret_cast<BGSExplosion*>(data.pObjectReference)->Data.fForce;
    if (force > 0.0f) {
        hkVector4f tmp;
        apColObj->GetCenterOfMassInWorld(tmp);
        AlignedPoint rbLoc(_mm_mul_ps(_mm_load_ps(&tmp(0)), vHk2BSScaleSC_Explosion));
        AlignedPoint direction = rbLoc - data.Location;
        Unitize(direction);
        CFilter bodyFilter = apColObj->GetCollisionFilterInfo();
        unsigned layer = bodyFilter.uiFilter & 127;
        if (layer == 8 || layer == 32 || layer == 33)
            direction.z += fExplosionForceClutterUpBias.uValue.f;
        bool exploded = false;
        RefHandle handle = hExplodedRef;
        NiPointer<TESObjectREFR> spexpRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spexpRef);
        NiPointer<TESObjectREFR> bodyRef(TESObjectREFR_FindReferenceFor3D(apColObj->m_pkSceneObject));
        if (spexpRef && bodyRef && bodyRef == spexpRef) {
            force *= fExplosionSourceRefMult.uValue.f;
            exploded = true;
        }
        force = TESHavokUtilities::ScaleGameplayImpulseForce(force, bodyFilter, apColObj->GetMass(), true);
        if (!exploded && force >= fExplosionMaxImpulse.uValue.f)
            force = fExplosionMaxImpulse.uValue.f;
        AlignedPoint linImplNi = direction * force * fExplosionForceMultLinear.uValue.f;
        hkVector4f linImpl = PhysicsVector(linImplNi);
        apColObj->ApplyLinearImpulse(linImpl);
        hkVector4f linVel;
        apColObj->GetLinearVelocity(linVel);
        float maxSpeed = fMaxLinearSpeedAfterExplosion_2.uValue.f * fBS2HkScaleSC_Explosion;
        if (linVel.lengthSquared<3>().getReal() > maxSpeed * maxSpeed) {
            linVel.normalize<3>();
            linVel.m_quad = _mm_mul_ps(linVel.m_quad, _mm_set1_ps(maxSpeed));
            apColObj->SetLinearVelocity(linVel);
            if (bhkNPCollisionObject_GetWorld(apColObj)) {
                TESObjectREFR* ref =
                    TESHavokUtilities::FindBodyIdRef(*bhkNPCollisionObject_GetWorld(apColObj), apColObj->GetBodyId());
                if (ref) {
                    Actor* actor = ref->cFormType == 65 ? static_cast<Actor*>(ref) : 0;
                    BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount>
                        spragdollPenUtil;
                    if (actor && Actor_GetRagdollPenetrationUtil(actor, spragdollPenUtil))
                        spragdollPenUtil.ptr->bAttemptToInitializeNextUpdate = true;
                }
            }
        }
        AlignedPoint kangularForce(
            NiPoint3(BSRandom::Float(-1, 1), BSRandom::Float(-1, 1), BSRandom::Float(-1, 1)));
        AlignedPoint angImplNi = kangularForce * force * fExplosionForceMultAngular.uValue.f;
        hkVector4f angImpl = PhysicsVector(angImplNi);
        hkSimdFloat32 maxAngular;
        maxAngular.m_real = xmm_40a0000040a0000040a0000040a00000;
        angImpl.setClampedToMaxLength(angImpl, maxAngular);
        apColObj->ApplyAngularImpulse(angImpl);
    }
}
}   // namespace ns_Explosion_PushBody
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
