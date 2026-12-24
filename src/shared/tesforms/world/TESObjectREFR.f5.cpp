// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"

// @f4 0x140405810
namespace ns_TESObjectREFR_Set3DSimple {
class NiAVObject;
class BSMultiBoundRoom;
class BSPortal;
class BGSKeyword;
class TBO_InstanceData;
class TESEffectShader;
class ShaderReferenceEffect;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    void SetRoom(BSMultiBoundRoom* apRoom);
    void SetPortal(BSPortal* apPortal);
    float GetCurrentCharge() const;

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    void* HandleList;
    NiPointer<NiAVObject> m_spData3D;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void RecreateSubsegmentDamage(const TESObjectREFR& arRef, bool abForce) const;
};

// src: PC_PDB_2019 (MagicSystem::CastingType)
namespace MagicSystem
{
enum CastingType
{
    kConstantEffect = 0,
    kFireAndForget = 1,
    kConcentration = 2,
    kScroll = 3
};
}

// src: PC_PDB_2019 (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    char pad000[0x28];
    TESEffectShader* pEffectShader;
};

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    char pad000[0xb0];
    TESEffectShader* pEnchantEffect;
    char pad0b8[0x88];
    BGSReferenceEffect* pEnchantVisuals;
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual MagicSystem::CastingType GetCastingType() const;

    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (EnchantmentItem)
class EnchantmentItem : public MagicItem
{
};

class TESForm;

// src: PC_PDB_2019 (TESEnchantableForm)
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtraList);
};

// src: PC_PDB_2019 (ReferenceEffect)
class ReferenceEffect
{
public:
    template <class T, class E>
    static E* InstantiateTransientHitEffect(TESObjectREFR* apTarget, T* apEffect, float afDuration, TESObjectREFR* apAggressor, bool abFaceTarget,
                                            bool abAttachToCamera, NiAVObject* apAttachRoot, bool abInterfaceEffect);
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual bool DetachHavok(NiAVObject* ap3D);
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// The handle object, event sinks and animation graph holder of a reference.
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad028[0x28];
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    float Angle[4];
    float Location[4];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase
{
public:
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    void Set3DVerySimple(NiAVObject* ap3D);

protected:
    void NotifyObstacleManagerOn3DChange(NiAVObject* ap3D);
    void UpdateDynamicNavmesh(bool abHas3D);

public:
    char pad058[0x60];
    void* pParentCell;
    OBJ_REFR data;
    char pad0e8[0x8];
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueHavokDetach(TESObjectREFR* apRef);
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
};

namespace PowerArmor
{
void HandleFurniture3DLoad(TESObjectREFR& arRef);
}

// PowerArmor::GetPipboyLightOverrideKeyword.
BGSKeyword* PowerArmor_GetFurnitureKeyword();

// The room and portal markers.
extern TESBoundObject* pRoomMarker_2;
extern TESBoundObject* pPortalMarker;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
// The length of the enchantment shader.
extern const float real_bf800000;
// The reference whose 3D is being set up on this thread, and that 3D.
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;

// src: PC_PDB_2019 0x140405810
void TESObjectREFR::Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks)
{
    NotifyObstacleManagerOn3DChange(ap3D);
    if (!ap3D)
    {
        if (data.pObjectReference == pRoomMarker_2)
            spExtraList->SetRoom(0);
        else if (data.pObjectReference == pPortalMarker)
            spExtraList->SetPortal(0);
    }

    NiAVObject* pOld3D = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        pOld3D = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
        pOld3D = pLoadedData->m_spData3D;
    if (pOld3D && pOld3D != ap3D)
    {
        if (abQueue3DTasks)
            TaskQueueInterface_pInstance->QueueHavokDetach(this);
        else
            DetachHavok(0);
    }

    Set3DVerySimple(ap3D);
    UpdateDynamicNavmesh(ap3D != 0);

    if (abQueue3DTasks)
    {
        TaskQueueInterface_pInstance->QueueAttachEnchantmentVisuals(this);
    }
    else if (Get3D())
    {
        EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(reinterpret_cast<TESForm*>(data.pObjectReference), spExtraList);
        if (pEnchantment && (pEnchantment->GetCastingType() == MagicSystem::kConstantEffect || spExtraList->GetCurrentCharge() != 0.0f))
        {
            EffectSetting* pEffect = pEnchantment->GetAVEffect();
            if (pEffect)
            {
                TESEffectShader* pShader = pEffect->pEnchantVisuals ? pEffect->pEnchantVisuals->pEffectShader : pEffect->pEnchantEffect;
                if (pShader)
                    ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(this, pShader, real_bf800000, 0, false, false, 0, false);
            }
        }
    }

    if (spExtraList->HasType(0x35))
    {
        BGSObjectInstanceExtra* pInstance = reinterpret_cast<BGSObjectInstanceExtra*>(spExtraList->GetByType(0x35));
        if (pInstance)
            pInstance->RecreateSubsegmentDamage(*this, false);
    }

    if (ap3D && HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
        PowerArmor::HandleFurniture3DLoad(*this);
}
}   // namespace ns_TESObjectREFR_Set3DSimple

// @f4 0x140416dc0
namespace ns_lambda_95acb38f_operator_call {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a rotation, a position and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    // src: PC_PDB_2019 0x141accf70
    float GetListenerDistanceSq(const NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager& BSAudioManager_QInstance();
// src: PC_PDB_2019 0x140416b50 (`anonymous namespace'::StartLoopingSoundOnRefr)
void StartLoopingSoundOnRefr_TESObjectREFR_u_short(TESObjectREFR& arRef, uint16_t usFlags);
// src: PC_PDB_2019 0x140416d10 (`anonymous namespace'::StopLoopingSoundOnRefr)
void StopLoopingSoundOnRefr_TESObjectREFR_u_short(TESObjectREFR& arRef, uint16_t usFlags);
extern const uint16_t uiDefaultReferenceSoundFadeTimeMS_uValue_str;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace RefrAudioUtils
{
    // src: PC_PDB_2019 (RefrAudioUtils::RefrLoopingSoundEntry)
    // src: reasoned name (the members: the distance at which the sound plays, and whether it is playing)
    class RefrLoopingSoundEntry
    {
    public:
        uint64_t unk00;             // 00
        uint64_t unk08;             // 08
        float fMaxDistanceSq;       // 10
        bool bPlaying;              // 14
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR.cpp; it captures nothing)
struct lambda_95acb38feef556d7018db3c4fdc1d21f
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
        const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140416dc0
// Starts or stops the looping sound of one reference by the listener's distance; a reference that is gone is
// marked for removal from the table.
BSContainer::ForEachResult lambda_95acb38feef556d7018db3c4fdc1d21f::operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
    const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where the
    // reference was found; one owning holder filled at the top tests the pointer again before the release and
    // moves the removal block.
    NiPointer<TESObjectREFR> spfound(LookupRefByHandle(aRefHndl));
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        // How far the listener is from the reference, squared.
        float fDistanceSq = BSAudioManager_QInstance().GetListenerDistanceSq(spref->location);
        if (arEntry->bPlaying && fDistanceSq > arEntry->fMaxDistanceSq) {
            // Out of range: stop the sound.
            StopLoopingSoundOnRefr_TESObjectREFR_u_short(*spref, uiDefaultReferenceSoundFadeTimeMS_uValue_str);
            arEntry->bPlaying = false;
        } else if (!arEntry->bPlaying && fDistanceSq <= arEntry->fMaxDistanceSq) {
            // Back in range: start the sound again.
            StartLoopingSoundOnRefr_TESObjectREFR_u_short(*spref, 0);
            arEntry->bPlaying = true;
        }
    } else {
        // The reference no longer exists: drop its entry.
        arRemove = true;
    }
    // Go on with the next entry.
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_95acb38f_operator_call

// @f4 0x14041a500
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_95acb38f {
class BGSSoundDescriptorForm;
namespace RefrAudioUtils {
struct RefrLoopingSoundEntry {
  long refCount;
  const BGSSoundDescriptorForm *pSound;
  float MaxDistSq;
  bool Active;
  static void operator delete(void *value) { MemoryManager::Instance().Deallocate(value, false); }
};
}
using RefrAudioUtils::RefrLoopingSoundEntry;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > SoundHandle;
struct Entry {
  SoundHandle key;
  RefrLoopingSoundEntry *value;
  Entry *next;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(SoundHandle &, TESObjectREFR *&);
class BSAudioManager { public: float GetListenerDistanceSq(const NiPoint3 &) const; };
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
extern void StopLoopingSoundOnRefr_TESObjectREFR_u_short(TESObjectREFR &, unsigned short);
extern void StartLoopingSoundOnRefr_TESObjectREFR_u_short(TESObjectREFR &, unsigned short);
extern unsigned short uiDefaultReferenceSoundFadeTimeMS_uValue_str;
namespace BSCRC32 { void GenerateCRC(unsigned &, unsigned, unsigned); }
extern Entry &BSTScatterTableEntry_operator_assign_TESObjectREFR(Entry *, const Entry &);

struct ReferenceOwner {
  TESObjectREFR *ptr;
  explicit ReferenceOwner(TESObjectREFR *ref) : ptr(ref) {}
  ~ReferenceOwner() { if (ptr) ptr->DecRefCount(); }
  TESObjectREFR *operator->() const { return ptr; }
  TESObjectREFR &operator*() const { return *ptr; }
  operator bool() const { return ptr != 0; }
};
class lambda_95acb38feef556d7018db3c4fdc1d21f {
public:
  __forceinline bool operator()(SoundHandle key, RefrLoopingSoundEntry *const &sound) const {
    TESObjectREFR *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(key, ref);
    ReferenceOwner object(ref);
    if (!object) return true;
    float distanceSq = BSAudioManager_QInstance().GetListenerDistanceSq(object->data.Location);
    if (sound->Active && distanceSq > sound->MaxDistSq) {
      StopLoopingSoundOnRefr_TESObjectREFR_u_short(*object, uiDefaultReferenceSoundFadeTimeMS_uValue_str);
      sound->Active = false;
    } else if (!sound->Active && distanceSq <= sound->MaxDistSq) {
      StartLoopingSoundOnRefr_TESObjectREFR_u_short(*object, 0);
      sound->Active = true;
    }
    return false;
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<SoundHandle, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<SoundHandle, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<SoundHandle>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14041a500
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    const lambda_95acb38feef556d7018db3c4fdc1d21f &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, curr->key.iBits, 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
          ++following;
        } else {
          BSTScatterTableEntry_operator_assign_TESObjectREFR(curr, *next);
          removed = next;
          if (next < curr)
            ++following;
        }
        removed->next = 0;
        RefrLoopingSoundEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->refCount)) {
            delete entry;
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_95acb38f
