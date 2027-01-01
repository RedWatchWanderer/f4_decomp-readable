#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "AIProcess.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIteratorBase.h"

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCamera;
class ExtraDataList;
class ProcessLists;
class TaskQueueInterface;
class hknpBSWorld;
struct bhkIAddToWorld;
class bhkNPCollisionObject;

enum LIMB_ENUM
{
    LIMB_NONE = -1
};

enum ImpactResult
{
    IMPACT_RESULT_NONE,
    IMPACT_RESULT_DESTROY,
    IMPACT_RESULT_BOUNCE,
    IMPACT_RESULT_IMPALE,
    IMPACT_RESULT_STICK
};

struct hknpMotionPropertiesId { enum Preset { PRESET_KEYFRAMED = 2 }; };

// src: PC_PDB_2019 class NiMatrix3 (NiPoint4 m_pEntry[3]); stand-in with the engine's inline DirectXMath bodies
class NiMatrix3
{
public:
    NiMatrix3() {}

    NiMatrix3 Transpose() const
    {
        __m128 r0 = _mm_load_ps(m_pEntry[0].m_pt);
        __m128 r1 = _mm_load_ps(m_pEntry[1].m_pt);
        __m128 r2 = _mm_load_ps(m_pEntry[2].m_pt);
        __m128 vTemp1 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp3 = _mm_shuffle_ps(r0, r1, _MM_SHUFFLE(3, 2, 3, 2));
        __m128 vTemp2 = _mm_shuffle_ps(r2, DirectX::g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp4 = _mm_shuffle_ps(r2, DirectX::g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
        NiMatrix3 kResult;
        _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0)));
        _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1)));
        _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0)));
        return kResult;
    }
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        NiMatrix3 kResult;
        __m128 kRow0 = _mm_load_ps(m_pEntry[0].m_pt);
        __m128 kRow1 = _mm_load_ps(m_pEntry[1].m_pt);
        __m128 kRow2 = _mm_load_ps(m_pEntry[2].m_pt);
        __m128 kMat0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
        __m128 kMat1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
        _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0x55), kRow1), _mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0), kRow0)), _mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0xaa), kRow2)));
        _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0x55), kRow1), _mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0), kRow0)), _mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0xaa), kRow2)));
        __m128 kMat2 = _mm_load_ps(mat.m_pEntry[2].m_pt);
        _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0x55), kRow1), _mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0), kRow0)), _mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0xaa), kRow2)));
        return kResult;
    }
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 class NiTransform (size 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PC_PDB_2019 class NiUpdateData (size 0x20)
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual void VSlot002(); virtual void VSlot003();
    virtual NiNode* IsNode();
    virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007(); virtual void VSlot008(); virtual void VSlot009();
    virtual void VSlot010(); virtual void VSlot011(); virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014();
    virtual void VSlot015(); virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020(); virtual void VSlot021(); virtual void VSlot022(); virtual void VSlot023(); virtual void VSlot024();
    virtual void VSlot025(); virtual void VSlot026(); virtual void VSlot027(); virtual void VSlot028(); virtual void VSlot029();
    virtual void VSlot030(); virtual void VSlot031(); virtual void VSlot032(); virtual void VSlot033(); virtual void VSlot034();
    virtual void VSlot035(); virtual void VSlot036(); virtual void VSlot037(); virtual void VSlot038(); virtual void VSlot039();
    virtual void VSlot040(); virtual void VSlot041(); virtual void VSlot042(); virtual void VSlot043(); virtual void VSlot044();
    virtual void SetAppCulled(bool abValue);
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    void SetLocalRotate(const NiMatrix3& kRot) { m_kLocal.m_Rotate = kRot; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

void NiObjectNET_SetName(NiObjectNET* apObject, const BSFixedString& arName);   // NiObjectNET::SetName
void NiAVObject_Update(NiAVObject* apObject, NiUpdateData& arData);       // NiAVObject::Update


template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator : public BSTArrayIteratorBase
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }

        T* pItem;
    };

    bool empty() const { return size == 0; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
    iterator begin()
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }
    iterator end()
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = static_cast<T*>(data) + size;
        return iterator(pLast);
    }
};

struct DismemberedLimb
{
    uint64_t ObjectArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t DismemberRoot_pData;
    float fDepth;
    unsigned char ucLimb;
    bool bRemoved;
};

class DismemberedLimbsExtraData : public BSExtraData
{
public:
    uint64_t unk18;
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> LimbsA;
};

struct ImpactData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t hImpactDecalQuery_ullData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollidee;
    uint32_t unk24;
    uint64_t spColObj_m_pObject;
    uint64_t pMaterialType;
    LIMB_ENUM eDamageLimb;
    uint32_t eCollisionLayer;
    uint64_t spClosestBone_m_pObject;
    uint64_t unk48;
    uint64_t unk50;
    bool bProcessed;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Points the smart pointer at the handle's object; clears a stale handle and the pointer.  src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        const unsigned int iBits = aHandle.iBits;
        if (iBits)
        {
            const unsigned int iIndex = iBits & 0x1fffff;
            const unsigned int iAge = iBits & 0x3e00000;
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
                || (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

class bhkWorld
{
public:
    bool AddObjects(NiAVObject* apObject, bool abAddRoot, bool abForceAdd, unsigned int auiGroup, bool abRecurse, const bhkIAddToWorld* apAdder);
    static bool SetCollisionGroup(NiAVObject* apObject, unsigned int auiGroup, bool abRecurse, bool abForce);
    static bool UpdatePosition(NiAVObject* apObject, bool abRecurse, bool abForce);
    static bool SetMotion(NiAVObject* apObject, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abActivate);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t CharProxyManagerLock;
    uint64_t CharRigidBodyManagerLock;
    uint64_t StepListenerALock;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* spWorldNP;
};

bhkWorld* TESObjectCELL_GetbhkWorld(TESObjectCELL* apCell);   // TESObjectCELL::GetbhkWorld
bool TESObjectREFR_GetDismembered(TESObjectREFR* apRef, LIMB_ENUM aeLimb);   // TESObjectREFR::GetDismembered
void TESObjectREFR_SetLimbRemoved(TESObjectREFR* apRef, LIMB_ENUM aeLimb, bool abRemoved);   // TESObjectREFR::SetLimbRemoved
BSExtraData* ExtraDataList_GetDismembermentExtra(const ExtraDataList* apList);   // the dismembered limbs extra data of a list
NiNode* AIProcess_GetDamageNode(const AIProcess* apProcess, LIMB_ENUM aeLimb);   // AIProcess::GetDamageNode
void AIProcess_StoreDismemberedLimbNode(AIProcess* apProcess, LIMB_ENUM aeLimb, NiNode* apNode);   // AIProcess::StoreDismemberedLimbNode
void ProcessLists_RemoveParticleTempEffectsFor3D(ProcessLists* apLists, NiAVObject* apObject);   // ProcessLists::RemoveParticleTempEffectsFor3D
void TaskQueueInterface_QueueNodeAttach(TaskQueueInterface* apQueue, NiAVObject* apObject, NiNode* apParent, bool abUpdate, bool abSkipTransform);   // QueueNodeAttach
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BSFixedString FixedStrings_strPinnedLimb;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern const float fCombatMissileImpaleDepth_uValue_str;

// World write-lock RAII scope
class WorldWriteLocker
{
public:
    WorldWriteLocker(bhkWorld* apWorld)
    {
        iMode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? apWorld->spWorldNP : 0;
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            iMode = 2;
            pWorld = 0;
        }
    }
    ~WorldWriteLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

class Projectile : public TESObjectREFR
{
public:
         
        
        
        
        
        
        
        
        
        
        
        
        
       
        
        
        
        
        
        
        
        
        
        
       virtual void VSlot198(); virtual void VSlot199();
    virtual void VSlot200(); virtual void VSlot201(); virtual void VSlot202(); virtual void VSlot203(); virtual void VSlot204();
    virtual void VSlot205(); virtual void VSlot206(); virtual void VSlot207(); virtual void VSlot208(); virtual void VSlot209();
    virtual void VSlot210(); virtual void VSlot211(); virtual void VSlot212(); virtual void VSlot213(); virtual void VSlot214();
    virtual void VSlot215(); virtual void VSlot216(); virtual void VSlot217(); virtual void VSlot218(); virtual void VSlot219();
    virtual void VSlot220(); virtual void VSlot221(); virtual void VSlot222(); virtual void VSlot223();
    virtual unsigned int GetCollisionLayer() const;

    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t spCollisionObject; uint64_t spDroppedRefr; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t spLight; uint64_t spActorCause; uint64_t unk1a8; uint64_t hSndHandle; uint64_t hSndCountdown;
    uint64_t pExplosion; uint64_t pSpell; uint64_t unk1d0; uint64_t pAVEffect; uint64_t spProjectileDBFiles; uint64_t hMuzzleFlashDBHandle;
    uint64_t spMuzzleFlashArt_m_pObject; uint64_t pParticles; uint64_t unk200; uint64_t spTargetLimbObj; uint64_t pClonePoolKey; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t WeaponSource_pObject; uint64_t WeaponSource_spInstanceData; uint64_t pAmmoSource;
    uint64_t unk250; uint64_t unk258; uint64_t uiFlags; uint64_t unk268;
};

class MissileProjectile : public Projectile
{
protected:
    void ProcessImpale();
    void ProcessStick();

public:
    NiMatrix3 DismemberedLimbRotation;
    NiPoint3 DismemberedLimbOffset;
    NiPointer<bhkNPCollisionObject> spModelCollision;
    ImpactResult eImpactResult;
    bool bWaitingToInitialize3D;
    bool bDeferProcessImpale;
};


// src: PC_PDB_2019 0x140fc5160
void MissileProjectile::ProcessImpale()
{
    if (ImpactsA.empty() || !Get3D())
        return;

    NiNode* pprojectile3D = Get3D()->IsNode();
    ImpactData& rimpact = ImpactsA[0];
    NiPointer<TESObjectREFR> spcollidee;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rimpact.hCollidee, spcollidee);

    Actor* pactor = 0;
    if (spcollidee)
        pactor = (spcollidee->cFormType == ACHR_ID) ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spcollidee)) : pactor;

    DismemberedLimbsExtraData* pextra;
    if (pactor && pprojectile3D && (pextra = static_cast<DismemberedLimbsExtraData*>(ExtraDataList_GetDismembermentExtra(pactor->spExtraList.pPtr))) != 0
        && TESObjectREFR_GetDismembered(pactor, rimpact.eDamageLimb))
    {
        for (DismemberedLimb* plimb : pextra->LimbsA)
        {
            if (plimb && plimb->ucLimb == rimpact.eDamageLimb)
            {
                if (!plimb->bRemoved && pactor->pCurrentProcess)
                {
                    NiPointer<NiNode> splimbNode = AIProcess_GetDamageNode(pactor->pCurrentProcess, rimpact.eDamageLimb);
                    if (splimbNode)
                    {
                        TESObjectREFR_SetLimbRemoved(pactor, rimpact.eDamageLimb, true);
                        AIProcess_StoreDismemberedLimbNode(pactor->pCurrentProcess, rimpact.eDamageLimb, 0);
                        ProcessLists_RemoveParticleTempEffectsFor3D(BSTSingletonSDMBase_pinstanceS_ProcessLists, splimbNode);
                        splimbNode->SetAppCulled(false);
                        NiUpdateData updateData;
                        NiAVObject_Update(splimbNode, updateData);
                        bhkWorld* phw = TESObjectCELL_GetbhkWorld(pParentCell);
                        if (phw)
                            phw->AddObjects(splimbNode, true, false, 0, true, 0);
                        if (!bWaitingToInitialize3D)
                        {
                            NiMatrix3 projInverseRot = pprojectile3D->m_kWorld.m_Rotate.Transpose();
                            DismemberedLimbRotation = projInverseRot * splimbNode->m_kWorld.m_Rotate;
                            float fOff = fCombatMissileImpaleDepth_uValue_str;
                            DismemberedLimbOffset.x = 0.0f;
                            DismemberedLimbOffset.z = 0.0f;
                            DismemberedLimbOffset.y = fOff;
                            NiPoint3 kdir(splimbNode->m_kWorld.m_Rotate.m_pEntry[0].v.x, splimbNode->m_kWorld.m_Rotate.m_pEntry[0].v.y, splimbNode->m_kWorld.m_Rotate.m_pEntry[0].v.z);
                            NiPoint3 kturn = projInverseRot * (kdir * (-plimb->fDepth - 4.0f));
                            DismemberedLimbOffset.x = kturn.x;
                            DismemberedLimbOffset.z = kturn.z;
                            DismemberedLimbOffset.y = kturn.y + fOff;
                        }
                        splimbNode->SetLocalRotate(DismemberedLimbRotation);
                        splimbNode->m_kLocal.m_Translate = DismemberedLimbOffset;
                        TaskQueueInterface_QueueNodeAttach(TaskQueueInterface_pInstance, splimbNode, pprojectile3D, true, false);
                        NiObjectNET_SetName(splimbNode, FixedStrings_strPinnedLimb);
                        {
                            WorldWriteLocker kLocker(phw);
                            bhkWorld::SetCollisionGroup(splimbNode, GetCollisionLayer(), true, true);
                            bhkWorld::UpdatePosition(splimbNode, true, true);
                            bhkWorld::SetMotion(splimbNode, hknpMotionPropertiesId::PRESET_KEYFRAMED, true, true, true);
                            NiUpdateData UpdateData;
                            NiAVObject_Update(pprojectile3D, UpdateData);
                            rimpact.bProcessed = true;
                        }
                    }
                }
                break;
            }
        }
    }
    else
    {
        eImpactResult = IMPACT_RESULT_STICK;
        ProcessStick();
    }
}
