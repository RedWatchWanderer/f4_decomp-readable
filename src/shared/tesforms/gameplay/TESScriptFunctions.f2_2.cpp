// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include <math.h>

// @f4 0x14050b6b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Script_ApplyHavokImpulse {
#define NIPOINT3_SPECIAL_MEMBERS

extern unsigned tls_index;                              // _tls_index
extern "C" __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;  // per-thread physics world lock state

extern const float real_3f800000;   // 1.0f
extern const float real_358637bd;   // 1e-06f, the unitize tolerance
extern const float NiPoint3_ZERO_2;   // NiPoint3::ZERO.x
extern const float NiPoint3_ZERO_y;   // NiPoint3::ZERO.y
extern const float NiPoint3_ZERO_z;   // NiPoint3::ZERO.z

class hknpBSWorld;
class NiAVObject;

// The physics world a cell keeps for its collision.  src: PDB 1.10.155
struct bhkWorld
{
    unsigned char pad00[0x60];
    hknpBSWorld* pWorldNP;   // 0x60
};

extern "C" bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* apCell);   // TESObjectCELL::GetbhkWorld
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);         // hknpBSWorld::markForWrite
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);         // hknpBSWorld::unmarkForWrite
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);         // hknpBSWorld::unmarkForRead

extern "C" bool Script_ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int* auiOffset, void* apRefObject, void* apContainer, void* apScript,
                              void* apScriptLocals, float* afImpulseMag, float* afx, float* afy, float* afz);

// The lock the impulse holds on the physics world while it is being pushed.  src: PDB 1.10.155
class hknpBSWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    hknpBSWorldLock(hknpBSWorld* apWorld, LockType aeType) : m_pWorld(apWorld), m_eType(aeType)
    {
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (m_pWorld != nullptr)
            {
                if (m_eType == kRead)
                    hknpBSWorld_unmarkForRead(m_pWorld);
                else
                    hknpBSWorld_markForWrite(m_pWorld);
            }
        }
        else
        {
            m_pWorld = nullptr;
            m_eType = kNone;
        }
    }

    void UnlockRead() { hknpBSWorld_unmarkForRead(m_pWorld); }
    void UnlockWrite() { hknpBSWorld_unmarkForWrite(m_pWorld); }
    void Unlock()
    {
        if (m_eType == kRead) UnlockRead(); else UnlockWrite();
    }
    ~hknpBSWorldLock()
    {
        if (m_pWorld != nullptr)
        {
            if (m_eType == kRead)
                hknpBSWorld_unmarkForRead(m_pWorld);
            else
                hknpBSWorld_unmarkForWrite(m_pWorld);
        }
    }

    hknpBSWorld* m_pWorld;   // 0x00
    LockType m_eType;        // 0x08
};

// What the traversal applies to every collision object of the reference.
struct ApplyImpulseVisitor
{
    ApplyImpulseVisitor(float afX, float afY, float afZ, float afMagnitude, hknpBSWorld* apWorld)
        : m_kDirection(afX, afY, afZ), m_fMagnitude(afMagnitude), m_pWorld(apWorld) {}

    NiPoint3 m_kDirection;   // 0x00
    float m_fMagnitude;      // 0x0c
    hknpBSWorld* m_pWorld;   // 0x10
};

extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10(NiAVObject* apObject, const ApplyImpulseVisitor& arVisitor);

typedef NiAVObject* (__fastcall* Get3DFn)(void* pObject);

class Script
{
public:
    static bool ApplyHavokImpulse(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                  TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                  ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Pushes the collision of the reference along the direction the parameters give.
// src: PC_PDB_2019 0x14050b6b0
bool Script::ApplyHavokImpulse(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                               TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                               ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float fimpulseMag = 0.0f;
    float fx = 0.0f;
    float fy = 0.0f;
    float fz = 0.0f;

    if (Script_ParseParameters(apParameters, apCompiledParams, &auiOffset, apRefObject, apContainer, apScript,
                      apScriptLocals, &fimpulseMag, &fx, &fy, &fz))
    {
        NiAVObject* pObject3D = ((Get3DFn)(*(void***)apRefObject)[0x460 / 8])(apRefObject);
        if (pObject3D != nullptr && (fx != NiPoint3_ZERO_2 || fy != NiPoint3_ZERO_y || fz != NiPoint3_ZERO_z))
        {
        NiPoint3 kDirection(fx, fy, fz);
        float fLength = sqrtf(kDirection.x * kDirection.x + kDirection.y * kDirection.y + kDirection.z * kDirection.z);
        if (fLength > real_358637bd)
        {
            float fRecip = real_3f800000 / fLength;
            kDirection.x *= fRecip;
            kDirection.y *= fRecip;
            kDirection.z *= fRecip;
        }
        else
        {
            kDirection.x = 0.0f;
            kDirection.y = 0.0f;
            kDirection.z = 0.0f;
        }

        TESObjectCELL* pParentCell = apRefObject->pParentCell;
        hknpBSWorld* pWorldNP = pParentCell != nullptr ? TESObjectCELL_GetbhkWorld(pParentCell)->pWorldNP : nullptr;
        hknpBSWorld* pLockWorld = pWorldNP;
        hknpBSWorldLock::LockType eType = hknpBSWorldLock::kWrite;
        if (bhkAutoWorldMark_UseEmptyMarks == 0)
        {
            if (pLockWorld != nullptr)
                hknpBSWorld_markForWrite(pLockWorld);
        }
        else
        {
            pLockWorld = nullptr;
            eType = hknpBSWorldLock::kNone;
        }
        BSVisit_TraverseScenegraphNPCollision_lambda_059e7a10(pObject3D, ApplyImpulseVisitor(kDirection.x, kDirection.y, kDirection.z, fimpulseMag, pWorldNP));
        if (pLockWorld != nullptr)
        {
            if (eType == hknpBSWorldLock::kRead)
            {
                hknpBSWorld_unmarkForRead(pLockWorld);
                return true;
            }
            hknpBSWorld_unmarkForWrite(pLockWorld);
            return true;
        }
        return true;
        }
        return true;
    }
    return false;
}
}   // namespace ns_Script_ApplyHavokImpulse
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
