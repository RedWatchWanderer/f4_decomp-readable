// Functions of game/ai/custompackages/SpectatorPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "types/TESPackage.h"

// @f4 0x140f59c70  game/ai/custompackages/SpectatorPackage.cpp:506
namespace ns_SpectatorPackage_LookAtCombatants {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    volatile long m_uiRefCount;
};


class Actor
{
public:
    char pad00[0x1a];
    uint8_t cFormType;
    char pad1b[5];
    BSHandleRefObject refObject;
    char pad30[0x2d0];
    class AIProcess* pCurrentProcess;
};

class AIProcess
{
public:
    void SetActionHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abSkipDelay);
};

struct BSPointerHandle_Actor
{
    uint32_t iBits;
};

struct BSPointerHandleSmartPointer
{
    Actor* m_pObject;
};

__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle_Actor& handle, BSPointerHandleSmartPointer& out) throw();

struct SpectatorThreatInfo
{
    uint32_t pad0;
    BSPointerHandle_Actor hTarget;
    char pad08[0x18];
};

struct BSTArray_SpectatorThreatInfo
{
    SpectatorThreatInfo* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad10;
    uint32_t iSize;
};


class SpectatorPackage : public TESPackage
{
public:
    void LookAtCombatants(Actor* apActor, bool bflag);

    char pad_c8[0xf0 - 0xc8];
    BSTArray_SpectatorThreatInfo ThreatInfoList;
};

// src: PC_PDB_2019 0x140f59c70
void SpectatorPackage::LookAtCombatants(Actor* apActor, bool bflag)
{
    BSPointerHandleSmartPointer sptarget;
    Actor* target = 0;
    Actor* pactor = 0;
    if (bflag && ThreatInfoList.iSize > 0)
    {
        BSPointerHandle_Actor handle;
        handle.iBits = ThreatInfoList.pBuffer[0].hTarget.iBits;
        sptarget.m_pObject = pactor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, sptarget);
        target = sptarget.m_pObject;
        pactor = target;
        if (pactor)
        {
            pactor = target->cFormType == 0x41 ? target : 0;
            if (pactor)
            {
                apActor->pCurrentProcess->SetActionHeadTrackTarget(apActor, (TESObjectREFR*)pactor);
                BSHandleRefObject* ref = &target->refObject;
                long oldRef = _InterlockedExchangeAdd(&ref->m_uiRefCount, -1);
                if (((oldRef - 1) & 0x3ff) == 0)
                    ref->DeleteThis();
                return;
            }
            BSHandleRefObject* ref = &target->refObject;
            long oldRef = _InterlockedExchangeAdd(&ref->m_uiRefCount, -1);
            if (((oldRef - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    apActor->pCurrentProcess->ClearActionHeadTrackTarget(apActor, true);
}
}   // namespace ns_SpectatorPackage_LookAtCombatants
