// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "types/bhkNPCollisionObject.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_Actor[64];

// @f4 0x140d866a0  game/ai/Actor.cpp:5229
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor



extern "C" const float fHk2BSScaleSC_Actor;


enum PROCESS_TYPE { PROCESS_TYPE_NONE = -1, PROCESS_TYPE_HIGH = 0 };

class AIProcess {
public:
    float GetActorHeight() const;
    void SetActorHeight(float);
    bhkNPCollisionObject* GetPoseBound() const;
    PROCESS_TYPE GetProcessType() const { return static_cast<PROCESS_TYPE>(ucProcessLevel); }

private:
    char beforeProcessLevel[0xdf];
    uint8_t ucProcessLevel;
};

class TESObjectREFR {
public:
    float GetScale() const;

protected:
    struct VTable {
        void* beforeBounds[0x498 / sizeof(void*)];
        const NiPoint3& (*GetBoundMin)(const TESObjectREFR*, NiPoint3&);
        const NiPoint3& (*GetBoundMax)(const TESObjectREFR*, NiPoint3&);
    };
    const VTable* Methods() const { return *reinterpret_cast<const VTable* const*>(this); }
    const NiPoint3& GetBoundMin(NiPoint3& bound) const { return Methods()->GetBoundMin(this, bound); }
    const NiPoint3& GetBoundMax(NiPoint3& bound) const { return Methods()->GetBoundMax(this, bound); }
};

class Actor : public TESObjectREFR {
public:
    float GetHeight() const;

private:
    enum KNOCK_STATE { kRagdoll = 5, kRagdollPose = 8 };
    bool ShouldBeRagdolled() const
    {
        if (static_cast<uint8_t>(m_uFlags >> 18) & 1) {
            const unsigned state = (actorState >> 21) & 0xf;
            if (state == kRagdollPose)
                return true;
            return state == kRagdoll;
        }
        return false;
    }
    PROCESS_TYPE GetCurrentProcessType() const
    {
        return pCurrentProcess ? pCurrentProcess->GetProcessType() : PROCESS_TYPE_NONE;
    }

    char beforeActorState[0x130];
    uint32_t actorState;
    char beforeActorFlags[0x2d0 - 0x134];
    uint32_t m_uFlags;
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d866a0
float Actor::GetHeight() const
{
    struct Bounds {
        NiPoint3 upper;
        NiPoint3 lower;
    } referenceBounds;
    if (GetCurrentProcessType() == PROCESS_TYPE_HIGH) {
        float height = pCurrentProcess->GetActorHeight();
        if (height == 0.0f) {
            const float extent = GetBoundMax(referenceBounds.upper).z - GetBoundMin(referenceBounds.lower).z;
            height = GetScale() * extent;
            pCurrentProcess->SetActorHeight(height);
        } else if (ShouldBeRagdolled() && pCurrentProcess) {
            const bhkNPCollisionObject* ppose = pCurrentProcess->GetPoseBound();
            hkAabb ragdollPoseAABB;
            if (ppose && ppose->GetAabb(ragdollPoseAABB)) {
                hkVector4 extent;
                ragdollPoseAABB.getExtents(extent);
                height = extent.getComponent(2).getReal() * fHk2BSScaleSC_Actor;
            }
        }
        return height;
    }
    const float extent = GetBoundMax(referenceBounds.lower).z - GetBoundMin(referenceBounds.upper).z;
    return GetScale() * extent;
}
#pragma pop_macro("HK_MASKTOCMP_F")
