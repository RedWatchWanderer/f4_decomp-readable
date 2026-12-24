// Functions of shared/tempeffects/BSTempEffectParticle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"

// @f4 0x140734bf0
namespace ns_BSTempEffectParticle_GetControllerLifetime {
// src: PC_PDB_2019 0x140734bf0
// BSTempEffectParticle::GetControllerLifetime (Shared/TempEffects/BSTempEffectParticle.cpp): the longest controller
// key range on an object and, recursively, on all of its children.

class NiNode;
class NiAVObject;

// src: Gamebryo (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTimeController, reduced)
class NiTimeController : public NiRefObject
{
public:
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    float GetEndKeyTime() const { return m_fHiKeyTime; }
    NiTimeController* GetNext() const { return m_spNext; }

    unsigned short m_uFlags;                // 10
    float m_fFrequency;                     // 14
    float m_fPhase;                         // 18
    float m_fLoKeyTime;                     // 1C
    float m_fHiKeyTime;                     // 20
    float m_fStartTime;                     // 24
    float m_fLastTime;                      // 28
    float m_fWeightedLastTime;              // 2C
    float m_fScaledTime;                    // 30
    void* m_pkTarget;                       // 38
    NiPointer<NiTimeController> m_spNext;   // 40
};

// src: PC_PDB_2019 (NiAVObject, reduced: NiObjectNET fields and the NiObject vtable head)
class NiAVObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual void VirtualSlot03();
    virtual NiNode* IsNode();   // 04

    NiTimeController* GetControllers() const { return m_spControllers; }

    const char* m_kName;                            // 10
    NiPointer<NiTimeController> m_spControllers;    // 18
};

// src: PC_PDB_2019 (NiNode, reduced: m_kChildren is a NiTObjectArray<NiPointer<NiAVObject>> at 0x120)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return (*reinterpret_cast<NiPointer<NiAVObject>* const*>(reinterpret_cast<const char*>(this) + 0x128))[i]; }
    unsigned short GetArrayCount() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x132); }
};

// src: PC_PDB_2019 (BSTempEffectParticle, reduced)
class BSTempEffectParticle
{
public:
    float GetControllerLifetime(NiAVObject* apAVObject);
};

float BSTempEffectParticle::GetControllerLifetime(NiAVObject* apAVObject)
{
    float fLifetime = -1.0f;
    for (NiTimeController* pController = apAVObject->GetControllers(); pController; pController = pController->GetNext())
    {
        float fControllerLifetime = pController->GetEndKeyTime() - pController->GetBeginKeyTime();
        if (fLifetime <= fControllerLifetime)
            fLifetime = fControllerLifetime;
    }

    NiNode* pNode = apAVObject->IsNode();
    if (pNode)
    {
        unsigned int uiCount = pNode->GetArrayCount();
        for (unsigned int i = 0; i < uiCount; i++)
        {
            NiAVObject* pChild = pNode->GetAt(i);
            if (pChild)
            {
                float fChildLifetime = GetControllerLifetime(pChild);
                if (fLifetime <= fChildLifetime)
                    fLifetime = fChildLifetime;
            }
        }
    }
    return fLifetime;
}
}   // namespace ns_BSTempEffectParticle_GetControllerLifetime

// @f4 0x1407352b0
namespace ns_BSTempEffectParticle_Init {
extern "C" __declspec(thread) int etMemContextS;

extern "C" const float real_bf800000;
extern "C" const float real_3dcccccd;
extern "C" const __m128 xmm_7fffffff7fffffff7fffffff7fffffff;

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern "C" void* TaskQueueInterface_pInstance;

extern "C" int BSResource_EntryDB_BSModelDB_DBTraits_WaitFor(void* apInstance, void* apHandle, bool abArg, unsigned int auiArg);
extern "C" void TESObjectREFR_AddMasterParticleAddonNodes(void* apNode, bool abForce);
extern "C" float BSTempEffectParticle_GetControllerLifetime(void* apSelf, void* apObject);
extern "C" void BSTempEffectParticle_ResetGravity(void* apObject);
extern "C" void CloneFromModelHandle(void** appOut, void* apHandle, unsigned int auiFlags);
extern "C" void TaskQueueInterface_QueueNodeAttach(void* apInstance, void* apObject, void* apParent, bool abFirst, bool abSecond);
extern "C" void NiTimeController_StartAnimations(void* apObject);
extern "C" void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(void* apInstance, void* apObject);

class NiNode;

struct NiUpdateData
{
    float fTime;
    void* pCamera;
    unsigned long long uiFlags;
    unsigned int uiUpdateMode;

    NiUpdateData(float afTime = 0.0f)
    {
        pCamera = 0;
        uiFlags = 0;
        uiUpdateMode = 0;
        fTime = afTime;
    }
};

class NiObject
{
public:
    virtual void* GetRTTI() const;
    virtual void V01();
    virtual NiNode* IsNode() const;
    virtual NiNode* IsNode();
};

class NiAVObject : public NiObject
{
public:
    virtual NiNode* IsNode_2();                                              // slot 4
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void UpdateTransformAndBounds(NiUpdateData* apData);            // slot 53

    char m_pad08[0x28];
    NiTransform m_kLocal;   // 0x30
};

class BSTempEffectParticle
{
public:
    char m_pad00[0x10];
    float fLifetime;                // 0x10
    char m_pad14[0x1c];
    NiAVObject* spParticleObject;   // 0x30
    void* spCloneTask;              // 0x38
    void* ModelHandle;              // 0x40
    NiNode* spParentNode;           // 0x48
    NiMatrix3 Rotation;             // 0x50
    NiPoint3 Position;              // 0x80
    float fScale;                   // 0x8c
    unsigned int uiFlags;           // 0x90

protected:
    void Init();    // src: PC_PDB_2019 0x1407352b0
};

// Saves the thread-local marker for the scope.
struct ThreadMarker
{
    int saved;
    ThreadMarker() : saved(etMemContextS) { etMemContextS = 0x3e; }
};

void BSTempEffectParticle::Init()
{
    ThreadMarker marker;

    if (spCloneTask == 0
        && (unsigned int)BSResource_EntryDB_BSModelDB_DBTraits_WaitFor(BSTSingletonSDMBase_pinstanceS_BSModelDB, &ModelHandle, true, 7) == 0)
    {
        CloneFromModelHandle((void**)&spParticleObject, &ModelHandle, uiFlags);
    }

    if (spParticleObject != 0)
    {
        if ((uiFlags & 4) != 0)
        {
            float fControllerLifetime = BSTempEffectParticle_GetControllerLifetime(this, spParticleObject);
            if (fControllerLifetime != real_bf800000)
            {
                if (fControllerLifetime < real_3dcccccd)
                    fControllerLifetime = real_3dcccccd;
                fLifetime = fControllerLifetime;
            }
        }

        NiNode* pNode = spParticleObject->IsNode_2();
        if (pNode != 0)
            TESObjectREFR_AddMasterParticleAddonNodes(pNode, false);

        {
            NiPoint3& kDst = spParticleObject->m_kLocal.m_Translate;
            kDst.x = Position.x;
            kDst.y = Position.y;
            kDst.z = Position.z;
        }
        {
            NiMatrix3& kDst = spParticleObject->m_kLocal.m_Rotate;
            {
                float w = Rotation.m_pEntry[0].v.w;
                float z = Rotation.m_pEntry[0].v.z;
                float y = Rotation.m_pEntry[0].v.y;
                float x = Rotation.m_pEntry[0].v.x;
                kDst.m_pEntry[0].v.x = x;
                kDst.m_pEntry[0].v.y = y;
                kDst.m_pEntry[0].v.z = z;
                kDst.m_pEntry[0].v.w = w;
            }
            {
                float x = Rotation.m_pEntry[1].v.x;
                float y = Rotation.m_pEntry[1].v.y;
                float z = Rotation.m_pEntry[1].v.z;
                float w = Rotation.m_pEntry[1].v.w;
                kDst.m_pEntry[1].v.x = x;
                kDst.m_pEntry[1].v.y = y;
                kDst.m_pEntry[1].v.z = z;
                kDst.m_pEntry[1].v.w = w;
            }
            {
                float x = Rotation.m_pEntry[2].v.x;
                float y = Rotation.m_pEntry[2].v.y;
                float z = Rotation.m_pEntry[2].v.z;
                float w = Rotation.m_pEntry[2].v.w;
                kDst.m_pEntry[2].v.x = x;
                kDst.m_pEntry[2].v.y = y;
                kDst.m_pEntry[2].v.z = z;
                kDst.m_pEntry[2].v.w = w;
            }
        }
        _mm_store_ss(&spParticleObject->m_kLocal.m_fScale, _mm_and_ps(_mm_load_ss(&fScale), xmm_7fffffff7fffffff7fffffff7fffffff));

        TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, spParticleObject, spParentNode, true, true);
        BSTempEffectParticle_ResetGravity(spParticleObject);
        NiTimeController_StartAnimations(spParticleObject);

        NiUpdateData updateData;
        spParticleObject->UpdateTransformAndBounds(&updateData);
        BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, spParticleObject);
    }

    etMemContextS = marker.saved;
}
}   // namespace ns_BSTempEffectParticle_Init
