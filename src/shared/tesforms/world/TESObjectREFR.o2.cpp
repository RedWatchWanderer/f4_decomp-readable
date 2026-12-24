// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <new>
#include <cstdint>
#include "NiObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BaseFormComponent.h"
#include <stdlib.h>
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <string.h>
#include <atomic>
#include <utility>
#include <stddef.h>

// @f4 0x140416990
namespace ns_lambda_5ec7cd0a_helper_func_cdecl {
// Reasoned: calls virtual 0x168 with false; returns 0.
class lambda_5ec7cd0a_helper_func_cdecl_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168

    uint32_t lambda_5ec7cd0a_helper_func_cdecl();
};

uint32_t lambda_5ec7cd0a_helper_func_cdecl_Object::lambda_5ec7cd0a_helper_func_cdecl()
{
    SetState(false);
    return 0;
}
}   // namespace ns_lambda_5ec7cd0a_helper_func_cdecl

// @f4 0x1404169d0
namespace ns_lambda_f3a0daef_operator_call {
extern "C" uint32_t lambda_f3a0daef_operator_call(void** self, void* obj)
{
    void* result;
    if (obj != nullptr) {
        void** vtable = *static_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        result = reinterpret_cast<Fn>(vtable[0x14])(obj);
    } else {
        result = nullptr;
    }
    void** slot = static_cast<void**>(*self);
    *slot = result;
    void** slot2 = static_cast<void**>(*self);
    return (*slot2 != nullptr) ? 1U : 0U;
}
}   // namespace ns_lambda_f3a0daef_operator_call

// @f4 0x140416a20
namespace ns_lambda_8968cc37_operator_call {
class lambda_8968cc37_operator_call_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168
};

// Reasoned: sets the object's state (virtual 0x168, true); returns 0 (the owner is not used).
struct lambda_8968cc37_operator_call_Owner
{
    uint32_t lambda_8968cc37_operator_call(lambda_8968cc37_operator_call_Object* object);
};

uint32_t lambda_8968cc37_operator_call_Owner::lambda_8968cc37_operator_call(lambda_8968cc37_operator_call_Object* object)
{
    object->SetState(true);
    return 0;
}
}   // namespace ns_lambda_8968cc37_operator_call

// @f4 0x140416a40
namespace ns_lambda_8968cc37_helper_func_cdecl {
// Reasoned: calls virtual 0x168 with true; returns 0.
class lambda_8968cc37_helper_func_cdecl_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();    virtual void SetState(bool value); // 0x168

    uint32_t lambda_8968cc37_helper_func_cdecl();
};

uint32_t lambda_8968cc37_helper_func_cdecl_Object::lambda_8968cc37_helper_func_cdecl()
{
    SetState(true);
    return 0;
}
}   // namespace ns_lambda_8968cc37_helper_func_cdecl

// @f4 0x140416b50
namespace ns_StartLoopingSoundOnRefr {
class ActorValueInfo;
class NiAVObject;
class TESObjectCELL;
class BGSInventoryList;

// Only the TESForm base is used here.
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
};
struct LOADED_REF_DATA;


// src: PC_PDB_2019 (NiPoint3A: a 16-byte aligned NiPoint3)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float w;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;                     // 0x00
    NiPoint3A Location;                  // 0x10
    TESBoundObject* pObjectReference;    // 0x20
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiID((unsigned int)-1), bAssumeSuccess(false), eState(0) {}

    bool BSSoundHandle_IsValid() const;   // BSSoundHandle::GetSoundType (no map name)
    bool IsPlaying() const;
    bool IsPaused() const;
    bool Release(bool abWaitForStop);
    bool SetPosition(const NiPoint3& arPos);
    bool SetBeamEnd(const NiPoint3& arPos);
    void SetObjectToFollow(NiAVObject* apObject);
    bool FadeInPlay(unsigned short ausFadeMS);

    unsigned int uiID;      // 0x0
    bool bAssumeSuccess;    // 0x4
    char eState;            // 0x5
};

class ExtraDataList
{
public:
    bool GetSound(BSSoundHandle& arHandle) const;
    void SetSound(const BSSoundHandle& arHandle);
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// Only the sound descriptor base at +0x20 is modelled.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

class BSAudioManager
{
public:
    static BSAudioManager& QInstance();   // BSAudioManager::QPlatformInstance (no map name)
    float GetListenerDistance(const NiPoint3& arPos) const;
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 vtable bases of TESObjectREFR
class BSHandleRefObject : public NiRefObject {};
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};

class TESSound
{
public:
    static bool CalcBeamData(const TESObjectREFR& arRef, NiPoint3A& arStart, NiPoint3A& arEnd);
};

extern const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO (no map name)

const BGSSoundDescriptorForm* GetSoundForBaseObj_TESObjectREFR(const TESObjectREFR& arRef);   // `anonymous namespace'::GetSoundForBaseObj

namespace
{
// src: PC_PDB_2019 0x140416b50
void StartLoopingSoundOnRefr(TESObjectREFR& arRef, unsigned short aFadeMS)
{
    BSSoundHandle hcurrSound;
    if (arRef.spExtraList->GetSound(hcurrSound) && hcurrSound.BSSoundHandle_IsValid() && (hcurrSound.IsPlaying() || hcurrSound.IsPaused()))
        return;

    const BGSSoundDescriptorForm* pSound = GetSoundForBaseObj_TESObjectREFR(arRef);
    if (pSound)
    {
        hcurrSound.Release(true);
        float offset = BSAudioManager::QInstance().GetListenerDistance(arRef.data.Location);
        const ENUM_FORM_ID eBaseType = (ENUM_FORM_ID)arRef.data.pObjectReference->cFormType;
        BSAudioManager::QInstance().GetSoundHandle(hcurrSound, *pSound, offset, 0, 0);

        NiPoint3A beamPos[2];
        beamPos[0] = NiPoint3_ZERO_2;
        beamPos[1] = NiPoint3_ZERO_2;
        hcurrSound.bAssumeSuccess = true;
        if (TESSound::CalcBeamData(arRef, beamPos[0], beamPos[1]))
        {
            hcurrSound.SetPosition(beamPos[0]);
            hcurrSound.SetBeamEnd(beamPos[1]);
        }
        else
        {
            hcurrSound.SetPosition(arRef.data.Location);
        }
        if (eBaseType == 0x22)   // a light (LIGH) follows its reference's 3D
            hcurrSound.SetObjectToFollow(arRef.Get3D());
        hcurrSound.FadeInPlay(aFadeMS);
        arRef.spExtraList->SetSound(hcurrSound);
    }
}
}
}   // namespace ns_StartLoopingSoundOnRefr

// @f4 0x140416d10
namespace ns_StopLoopingSoundOnRefr {
struct BSReadWriteLock
{
    void LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Handle
{
    uint32_t id;
    uint8_t flags0;
    uint8_t flags1;
};

struct Set
{
    bool BaseExtraList_RemoveExtra_u_char(uint8_t id) throw();
};

struct ExtraDataList
{
    uint8_t pad00[8];
    Set set;          // 0x08
    uint8_t pad[0x20 - 0x09];
    BSReadWriteLock lock;       // 0x20
};

bool ExtraDataList_GetSound(ExtraDataList* list, Handle* out) throw();
bool BSSoundHandle_IsValid(Handle* h) throw();
bool BSSoundHandle_IsEnvelopeLoop(Handle* h) throw();
void BSSoundHandle_Release(Handle* h, int v) throw();
void BSSoundHandle_FadeOutAndRelease(Handle* h, uint16_t v) throw();

struct Owner
{
    uint8_t pad[0x100];
    ExtraDataList* list;

    void StopLoopingSoundOnRefr_TESObjectREFR_u_short(uint16_t value);
};

void Owner::StopLoopingSoundOnRefr_TESObjectREFR_u_short(uint16_t value)
{
    Handle h;
    h.id = 0xffffffff;
    h.flags0 = 0;
    h.flags1 = 0;
    if (ExtraDataList_GetSound(list, &h))
    {
        if (BSSoundHandle_IsValid(&h))
        {
            if (BSSoundHandle_IsEnvelopeLoop(&h))
                BSSoundHandle_Release(&h, 0);
            else
                BSSoundHandle_FadeOutAndRelease(&h, value);
        }
        ExtraDataList* l = list;
        BSAutoWriteLock guard(&l->lock);
        l->set.BaseExtraList_RemoveExtra_u_char(0x4e);
    }
}
}   // namespace ns_StopLoopingSoundOnRefr

// @f4 0x140416e90
namespace ns_lambda_95acb38f_helper_func_cdecl {
extern "C" void lambda_95acb38f_operator_call(uint32_t param_rcx, uint32_t* param_rdx, void* param_r8, void* param_r9);

void lambda_95acb38f_helper_func_cdecl(void* param_rcx, void* param_rdx, void* param_r8)
{
    uint32_t param_rcx_val = *(uint32_t*)param_rcx;
    void* param_r9_val = param_r8;
    uint32_t out_val = param_rcx_val;

    lambda_95acb38f_operator_call(0, &out_val, param_rdx, param_r9_val);
}
}   // namespace ns_lambda_95acb38f_helper_func_cdecl

// @f4 0x140416ed0
namespace ns_lambda_d477fbaf_operator_call {
class TESObjectREFR;

// The handle-refcount base's virtual table; slot 1 releases it.
// src: reasoned name
struct BaseVTable {
    void* m_pad000;
    void (*m_pMethod1)(void* self);   // +0x08
};

// src: reasoned name
struct Base {
    BaseVTable* m_pVTable;      // +0x00
    volatile long m_refCount;   // +0x08
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    Base m_handleRef;           // +0x20
};

// src: reasoned name
class Handle {
public:
    uint32_t m_uValue;          // +0x00
};

// src: shared NiPointer
template <class T>
class NiPointer {
public:
    T* m_pObject;               // +0x00
    NiPointer() : m_pObject(0) {}
};

// bool GetSmartPointer(handle, NiPointer&).  src: traced callee 0x14000ab60
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle& aHandle, NiPointer<TESObjectREFR>& apResult);

// The object's per-frame update with a 16-bit flag.  src: traced callee 0x140416d10
extern "C" void StopLoopingSoundOnRefr_TESObjectREFR_u_short(TESObjectREFR* apObject, unsigned short auiFlags);

// src: PC_PDB_2019 0x140416ed0 (<lambda_d477fbaf...>::operator())
struct Lambda {
    int operator()(Handle& aRefHndl, unsigned int auiExtra) const;
};

// Resolves the reference, runs its update and releases the handle reference.
//
// The second parameter is unused in the body, but it is load-bearing: a lambda
// operator() with two declared parameters makes cl reserve the incoming r8
// home slot, which is what moves the `spref` local from rsp+0x40 to the game's
// rsp+0x48.  With one declared parameter the whole body is identical except
// that the local sits one slot lower.
int Lambda::operator()(Handle& aRefHndl, unsigned int auiExtra) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aRefHndl, spref);

    TESObjectREFR* p = spref.m_pObject;
    if (p)
    {
        StopLoopingSoundOnRefr_TESObjectREFR_u_short(p, 0);

        Base* b = &p->m_handleRef;
        if ((_InterlockedDecrement(&b->m_refCount) & 0x3ff) == 0)
            b->m_pVTable->m_pMethod1(b);
    }

    return 1;
}
}   // namespace ns_lambda_d477fbaf_operator_call

// @f4 0x140417320
namespace ns_lambda_6ec201c2_operator_call {
struct Form {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x1dd];
    Form* linkedForm;
};

struct ExtraData {
    uint8_t unk00[0x60];
    Form* form;
};

struct InventoryItem {
    Form* form;
    void* stacks;
};

struct InventoryList {
    uint8_t unk00[0x58];
    InventoryItem* items;
    uint8_t unk60[0x8];
    uint32_t itemCount;
};

struct Reference {
    uint8_t unk000[0xf8];
    InventoryList* inventory;
};

struct FormList;

struct Context {
    FormList* list;
    Reference* reference;
};

bool TESContainer_ContainerCanHoldForm(Form* form);
uint32_t BGSInventoryList_FindItemIndex(InventoryList* inventory, Form* form);
void TESObjectREFR_AddInventoryItem(Reference* reference, Form* form, void** extra, uint32_t count,
                   void* arg5, void* arg6, void* arg7);
InventoryItem* TESObjectREFR_GetInventoryItem(Reference* reference, Form* form);
ExtraData* BGSInventoryItem_GetInstanceData(InventoryItem* item, uint32_t index);
void lambda_f5aeb87c_operator_call(FormList* list, Form* form);

// Adds a form to the list; for other kinds the reference gets one first, and type 0x2B adds its linked form.
uint32_t lambda_6ec201c2_operator_call(Context* context, Form* form)
{
    if (form && TESContainer_ContainerCanHoldForm(form)) {
        if (form->formType == 0x38) {
            lambda_f5aeb87c_operator_call(context->list, form);
        } else {
            Reference* reference = context->reference;
            InventoryItem* item = nullptr;
            if (reference->inventory) {
                uint32_t index = BGSInventoryList_FindItemIndex(reference->inventory, form);
                InventoryList* inventory = reference->inventory;
                if (index < inventory->itemCount)
                    item = &inventory->items[index];
            }
            if (!item) {
                void* extra = nullptr;
                TESObjectREFR_AddInventoryItem(context->reference, form, &extra, 1, nullptr, nullptr, nullptr);
                item = TESObjectREFR_GetInventoryItem(context->reference, form);
            }
            if (form->formType == 0x2b) {
                ExtraData* extra;
                if (item && (extra = BGSInventoryItem_GetInstanceData(item, 0)) != nullptr)
                    lambda_f5aeb87c_operator_call(context->list, extra->form);
                else
                    lambda_f5aeb87c_operator_call(context->list, form->linkedForm);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_6ec201c2_operator_call

// @f4 0x140417420
namespace ns_lambda_c68653e8_operator_call {
uint64_t BGSInventoryItem_GetInventoryValue_bool(uint64_t, uint8_t);

uint32_t lambda_c68653e8_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = BGSInventoryItem_GetInventoryValue_bool(arg2, 1);
    *reinterpret_cast<uint32_t*>(value1) = (*reinterpret_cast<const uint32_t*>(value1) + static_cast<uint32_t>(callResult1));
    return 1;
}
}   // namespace ns_lambda_c68653e8_operator_call

// @f4 0x140417470
namespace ns_lambda_aa46ac5a_operator_call {
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void BGSInventoryItem_ForEachStack_lambda_aac15f3f(void* self, void* a);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Ctx {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" int lambda_aa46ac5a_operator_call(Cls* self, void** arg)
{
    void* rcx = *arg;
    uint32_t flag = 0;
    void* r = BGSKeywordForm_GetFormAsKeywordForm(rcx);
    Ctx ctx;
    ctx.unk00 = arg;
    ctx.unk08 = *reinterpret_cast<void**>(self);
    ctx.unk10 = &r;
    ctx.unk18 = reinterpret_cast<void*>(self->unk08);
    ctx.unk20 = reinterpret_cast<void*>(self->unk10);
    ctx.unk28 = reinterpret_cast<void*>(self->unk18);
    ctx.unk30 = &flag;
    BGSInventoryItem_ForEachStack_lambda_aac15f3f(arg, &ctx);
    return 1;
}
}   // namespace ns_lambda_aa46ac5a_operator_call

// @f4 0x140417540
namespace ns_lambda_aac15f3f_operator_call {
// src: PC_PDB_2019 0x140417540 (declaration types; members are read and written at byte offsets)

bool ExtraDataList_HasQuestObjectAlias(uint8_t*);
int32_t BGSInventoryItemUtils_GetInventoryValue(uint8_t*, uint8_t*);
uint32_t BSTArray_unsigned_int_BSScrapArrayAllocator_Add(uint8_t*, uint8_t*);
uint8_t* ExtraDataList_GetInstanceData(uint8_t*);
void BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(uint64_t, uint8_t*);
void BSScrapArrayAllocator_Deallocate(uint8_t*);

uint32_t lambda_aac15f3f_operator_call(uint64_t a0, uint8_t* a1)
{
    uint64_t l28[4];
    uint8_t h8;
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint8_t* v9;
    uint8_t* v10;
    uint8_t* v11;
    uint8_t* v12;
    uint8_t* v13;
    uint8_t* v14;
    uint8_t* v15;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t r5;
    uint64_t t6;
    bool r7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    uint64_t t11;
    uint64_t t12;
    uint64_t r13;
    uint64_t t14;
    uint64_t t15;
    uint64_t t16;
    int32_t r17;
    uint64_t t18;
    uint64_t t19;
    uint64_t t20;
    uint64_t t21;
    uint64_t t22;
    uint64_t t23;
    uint64_t t24;
    int32_t r25;
    uint64_t t26;
    uint64_t t27;
    uint64_t t28;
    uint64_t t29;
    uint64_t t30;
    uint64_t t31;
    uint64_t t32;
    int32_t r33;
    uint64_t t34;
    uint64_t t35;
    uint64_t t36;
    uint64_t t37;
    t0 = *(uint64_t*)(a1 + 0x18);
    r1 = ExtraDataList_GetInstanceData((uint8_t*)t0);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
    r5 = ((uint64_t (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0xe8))(t3, r1);
    if (((uint8_t)r5 != (uint8_t)0x0)) {
        t6 = *(uint64_t*)(a1 + 0x18);
        r7 = ExtraDataList_HasQuestObjectAlias((uint8_t*)t6);
        if (((uint8_t)r7 == (uint8_t)0x0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
            t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t8);
            if ((t9 != (uint64_t)0)) {
                t10 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x10);
                t11 = *(uint64_t*)((uint8_t*)(uint8_t*)t10);
                if ((t11 != (uint64_t)0)) {
                    t12 = *(uint64_t*)((uint8_t*)(uint8_t*)t11 + 0x8);
                    r13 = ((uint64_t (*)(uint64_t, uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x8))((t11 + (uint64_t)8), t9, r1);
                    if (((uint8_t)r13 == (uint8_t)0x0)) {
                        t14 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        t15 = *(uint64_t*)(a1 + 0x18);
                        t16 = *(uint64_t*)((uint8_t*)(uint8_t*)t14);
                        r17 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t16, (uint8_t*)t15);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                            if (((int32_t)r17 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                                    if (((uint32_t)r17 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                        t18 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                        *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                        *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                        h8 = (uint8_t)0x1;
                                        *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                        BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(t18, ((uint8_t*)l28));
                                        if ((h8 != (uint8_t)0x0)) {
                                            BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                        }
                                    }
                                }
                                v0 = a1;
                            } else {
                                t19 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t19 + 0x8) != (uint64_t)0)) {
                                    BSScrapArrayAllocator_Deallocate((uint8_t*)t19);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t19 + 0x18) = 0;
                                }
                                *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r17;
                                v0 = (uint8_t*)t19;
                            }
                            v1 = v0;
                        } else {
                            t20 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                            t21 = *(uint64_t*)((uint8_t*)(uint8_t*)t20 + 0x8);
                            if ((t21 != (uint64_t)0)) {
                                BSScrapArrayAllocator_Deallocate((uint8_t*)t20);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t20 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                            BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r17;
                            v1 = (uint8_t*)t20;
                        }
                        v2 = (uint8_t*)r17;
                        v3 = v1;
                    } else {
                        v2 = r1;
                        v3 = a1;
                    }
                    v6 = v2;
                    v7 = v3;
                } else {
                    t22 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                    t23 = *(uint64_t*)(a1 + 0x18);
                    t24 = *(uint64_t*)((uint8_t*)(uint8_t*)t22);
                    r25 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t24, (uint8_t*)t23);
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                        if (((int32_t)r25 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                                if (((uint32_t)r25 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                    t26 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                    *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                    h8 = (uint8_t)0x1;
                                    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                    BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(t26, ((uint8_t*)l28));
                                    if ((h8 != (uint8_t)0x0)) {
                                        BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                    }
                                }
                            }
                            v4 = a1;
                        } else {
                            t27 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t27 + 0x8) != (uint64_t)0)) {
                                BSScrapArrayAllocator_Deallocate((uint8_t*)t27);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t27 + 0x18) = 0;
                            }
                            *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                            BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                            *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r25;
                            v4 = (uint8_t*)t27;
                        }
                        v5 = v4;
                    } else {
                        t28 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                        t29 = *(uint64_t*)((uint8_t*)(uint8_t*)t28 + 0x8);
                        if ((t29 != (uint64_t)0)) {
                            BSScrapArrayAllocator_Deallocate((uint8_t*)t28);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t28 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r25;
                        v5 = (uint8_t*)t28;
                    }
                    v6 = (uint8_t*)r25;
                    v7 = v5;
                }
                v10 = v6;
                v11 = v7;
            } else {
                t30 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                t31 = *(uint64_t*)(a1 + 0x18);
                t32 = *(uint64_t*)((uint8_t*)(uint8_t*)t30);
                r33 = BGSInventoryItemUtils_GetInventoryValue((uint8_t*)t32, (uint8_t*)t31);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) != (uint64_t)0)) {
                    if (((int32_t)r33 <= (int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) == *(uint64_t*)((uint8_t*)(uint8_t*)a0))) {
                            if (((uint32_t)r33 == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)))) {
                                t34 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                                *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
                                h8 = (uint8_t)0x1;
                                *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)a1;
                                BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(t34, ((uint8_t*)l28));
                                if ((h8 != (uint8_t)0x0)) {
                                    BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                                }
                            }
                        }
                        v8 = a1;
                    } else {
                        t35 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t35 + 0x8) != (uint64_t)0)) {
                            BSScrapArrayAllocator_Deallocate((uint8_t*)t35);
                            *(uint32_t*)((uint8_t*)(uint8_t*)t35 + 0x18) = 0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                        BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                        *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r33;
                        v8 = (uint8_t*)t35;
                    }
                    v9 = v8;
                } else {
                    t36 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28);
                    t37 = *(uint64_t*)((uint8_t*)(uint8_t*)t36 + 0x8);
                    if ((t37 != (uint64_t)0)) {
                        BSScrapArrayAllocator_Deallocate((uint8_t*)t36);
                        *(uint32_t*)((uint8_t*)(uint8_t*)t36 + 0x18) = 0;
                    }
                    *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x18)) = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
                    BSTArray_unsigned_int_BSScrapArrayAllocator_Add((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x28), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30));
                    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20)) = (uint32_t)r33;
                    v9 = (uint8_t*)t36;
                }
                v10 = (uint8_t*)r33;
                v11 = v9;
            }
            v12 = v10;
            v13 = v11;
        } else {
            v12 = r1;
            v13 = a1;
        }
        v14 = v12;
        v15 = v13;
    } else {
        v14 = r1;
        v15 = a1;
    }
    *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x30)) + 1);
    return 1;
}
}   // namespace ns_lambda_aac15f3f_operator_call

// @f4 0x1404176b0
namespace ns_lambda_ba60dd45_operator_call {
struct Object;

struct Flag
{
    uint8_t value;
};

struct Capture
{
    void* m0;
    Flag* volatile m8;
    int64_t m10;
    uint8_t pad8[0x8];

    uint32_t lambda_ba60dd45_operator_call(uint32_t stackIndex);
};

Object* BGSInventoryItem_GetStackAt(void*, uint32_t) throw();
uint64_t ExtraDataList_CompareListForUI(int64_t firstArg, int64_t secondArg) throw();

uint32_t Capture::lambda_ba60dd45_operator_call(uint32_t stackIndex)
{
    char compareResult;
    Object* stack;
    uint32_t result;
    uint64_t listBase;
    int64_t firstArg;
    int64_t secondArg;

    stack = BGSInventoryItem_GetStackAt(m0, stackIndex);
    if (0 == stack)
        goto noStack;

    listBase = m10;
    secondArg = (int64_t)*(uint64_t*)((uint8_t*)stack + 0x18);
    auto t1 = *(uint64_t*)(listBase + 0x18);
    firstArg = (int64_t)t1;
    compareResult = (uint8_t)ExtraDataList_CompareListForUI(firstArg, secondArg);
    if (compareResult == '\0')
    {
        result = 1u;
        goto storeResult;
    }

noStack:
    result = 0;

storeResult:
    m8->value = (uint8_t)result;
    return (&m8->value)[0] != 0;
}
}   // namespace ns_lambda_ba60dd45_operator_call

// @f4 0x140417710
namespace ns_lambda_d3abe230_operator_call {
extern "C" void BSGeometrySegmentData_EnableAllSegments(void* self);

extern "C" int lambda_d3abe230_operator_call(void* self, void* obj)
{
    void* r = (*(void*(**)(void*))(*(uintptr_t*)obj + 0x40))(obj);
    if (r != nullptr) {
        void* r2 = (*(void*(**)(void*))(*(uintptr_t*)r + 0x1d8))(r);
        if (r2 != nullptr) {
            BSGeometrySegmentData_EnableAllSegments(r2);
        }
    }
    return 1;
}
}   // namespace ns_lambda_d3abe230_operator_call

// @f4 0x140417750
namespace ns_lambda_d3abe230_helper_func_cdecl {
struct ObjectResource;
struct ResourceOwner;
struct ResourceOwnerTable {
  const void *unknown[8];
  ObjectResource *(*GetObject)(ResourceOwner *owner);
};
struct ResourceOwner {
  const ResourceOwnerTable *vtable;
};
struct ObjectResourceTable {
  const void *unknown[59];
  void *(*GetResource)(ObjectResource *object);
};
struct ObjectResource {
  const ObjectResourceTable *vtable;
};
extern void BSGeometrySegmentData_EnableAllSegments(void *resource);
// src: reasoned release of a resource obtained through two optional interfaces.
uint32_t ReleaseOptionalObjectResource(ResourceOwner *owner) {
  ObjectResource *object = owner->vtable->GetObject(owner);
  if (object) {
    void *resource = object->vtable->GetResource(object);
    if (resource)
      BSGeometrySegmentData_EnableAllSegments(resource);
  }
  return 1;
}
}   // namespace ns_lambda_d3abe230_helper_func_cdecl

// @f4 0x1404177c0
namespace ns_lambda_ea0d1a46_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};

struct vc1 {
    virtual void s0(int);
};

struct BGSEquipIndex {
    volatile int iIndex;
};

struct Lambda {
    volatile __int64 m0;
    volatile __int64 m8;
};

extern unsigned char BGSEquipIndex_DEFAULT[];
__int64 BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(__int64, unsigned int) throw();
void BipedAnim_SetBipedTorch(__int64, __int64, int);
__int64 BGSEquipSlot_GetBaseSlot(__int64, int);
__int64 AIProcess_GetEquippedItem(__int64, __int64, __int64);
void AIProcess_SetEquippedItem(__int64, __int64, __int64, __int64);

int lambda_ea0d1a46_operator_call(Lambda* a0, unsigned int a1)
{
    struct { __int64 q[2]; } lframe;
    Lambda* v1006;
    __int64 v1007;
    BGSEquipIndex v_lh0;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1031;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1047;
    unsigned int v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1060;
    unsigned int v1059;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __declspec(align(16)) int v_lh2;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1004;
    __int64 v1087;
    __int64 v1088;
    __int64 v1093;
    __int64 v1102;
    __int64 v1103;
    unsigned char v1104;
    __int64 v1105;
    unsigned int v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    unsigned char t24;
    __int64 t27;
    int t29;
    v1006 = a0;
    v1007 = 0;
    v_lh0.iIndex = 0;
    v1008 = a0->m0;
    v1013 = BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(v1008, a1);
    v1022 = v1006->m8;
    v1023 = *(int*)BGSEquipIndex_DEFAULT;
    v1024 = *(__int64*)v1022;
    v1025 = v1013;
    if (v1013 != 0) {
        v1031 = ((vc0*)v1024)->s145();
        v1040 = v1031;
        if (v1031 != 0) {
            v1041 = 0;
            v1042 = v1025;
            v1047 = BGSEquipSlot_GetBaseSlot(v1042, v1041);
            v1056 = *(int*)((char*)v1040 + 1512);
            v1057 = (unsigned int)-1;
            v1058 = v1047;
            v1059 = (unsigned int)v1007;
            if (v1056 != 0) {
                v1060 = (unsigned int)v1007;
                L1404179d0:;
                if (v1057 == (unsigned int)-1) {
                    v1061 = *(__int64*)((char*)v1040 + 1496);
                    if (*(__int64*)((char*)v1060 + v1061) == v1058) {
                        v1057 = v1059;
                    }
                    v1059 = v1059 + 1;
                    v1060 = v1060 + 16;
                    if (v1059 < v1056) goto L1404179d0;
                }
            }
            v_lh0.iIndex = (int)v1057;
            v1062 = (__int64)&v_lh0;
        } else {
            v1063 = *(int*)BGSEquipIndex_DEFAULT;
            v_lh2 = (int)v1063;
            v1062 = (__int64)&v_lh2;
        }
        v1023 = *(int*)v1062;
    }
    v1064 = v1006->m8;
    v1065 = v1006->m0;
    v1066 = *(__int64*)((char*)v1064 + 8);
    v1067 = *(__int64*)v1066;
    BipedAnim_SetBipedTorch(v1067, *(__int64*)v1065, (int)v1023);
    v1081 = v1006->m8;
    v1082 = v1007;
    (&*(unsigned char*)((char*)v1081 + 33))[0] = 1;
    v1083 = v1006->m8;
    v1084 = *(__int64*)v1083;
    v1085 = (*(unsigned char*)((char*)v1084 + 26) == 65) ? v1084 : v1082;
    if (v1085 != 0) {
        v1086 = *(__int64*)((char*)v1085 + 768);
        if (v1086 != 0) {
            v1004 = v1006->m0;
            v1087 = (__int64)&lframe;
            v1088 = v1025;
            v1007 = 1;
            v1093 = AIProcess_GetEquippedItem(v1086, v1087, v1088);
            v1102 = *(__int64*)v1093;
            if (*(__int64*)v1004 == v1102) {
                v1103 = *(__int64*)((char*)v1093 + 8);
                if (*(__int64*)((char*)v1004 + 8) == v1103) goto L140417a76;
            }
            v1104 = (unsigned char)v1007;
            goto L140417a79;
        }
    }
    L140417a76:;
    v1104 = 0;
    L140417a79:;
    t24 = (unsigned char)v1007 & 1;
    if (t24 != 0) {
        v1105 = *(__int64*)((char*)&lframe + 8);
        if (v1105 != 0) {
            t27 = (__int64)&*(int*)((char*)v1105 + 8);
            t29 = (int)_InterlockedDecrement((long*)t27);
            if (t29 == 0) {
                v1107 = 1;
                ((vc1*)v1105)->s0(v1107);
            }
        }
    }
    if (v1104 != 0) {
        v1121 = v1006->m0;
        v1122 = *(__int64*)((char*)v1085 + 768);
        v1123 = v1025;
        v1124 = v1085;
        AIProcess_SetEquippedItem(v1122, v1124, v1121, v1123);
    }
    return 1;
}
}   // namespace ns_lambda_ea0d1a46_operator_call

// @f4 0x140417960
namespace ns_lambda_cd15dccd_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual void s140();
    virtual void s141();
    virtual void s142();
    virtual void s143();
    virtual void s144();
    virtual __int64 s145();
};

struct vc1 {
    virtual void s0(int);
};

struct BGSEquipIndex {
    volatile int iIndex;
};

struct Lambda {
    volatile __int64 m0;
    volatile __int64 m8;
};

extern unsigned char BGSEquipIndex_DEFAULT[];
__int64 BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(__int64, unsigned int) throw();
void BipedAnim_SetBipedWeapon(__int64, __int64, int);
__int64 BGSEquipSlot_GetBaseSlot(__int64, int);
__int64 AIProcess_GetEquippedItem(__int64, __int64, __int64);
void AIProcess_SetEquippedItem(__int64, __int64, __int64, __int64);

int lambda_cd15dccd_operator_call(Lambda* a0, unsigned int a1)
{
    struct { __int64 q[2]; } lframe;
    Lambda* v1006;
    __int64 v1007;
    BGSEquipIndex v_lh0;
    __int64 v1008;
    __int64 v1013;
    __int64 v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1031;
    __int64 v1040;
    unsigned int v1041;
    __int64 v1042;
    __int64 v1047;
    unsigned int v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1060;
    unsigned int v1059;
    __int64 v1061;
    __int64 v1062;
    unsigned int v1063;
    __declspec(align(16)) int v_lh2;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1004;
    __int64 v1087;
    __int64 v1088;
    __int64 v1093;
    __int64 v1102;
    __int64 v1103;
    unsigned char v1104;
    __int64 v1105;
    unsigned int v1107;
    __int64 v1121;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    unsigned char t24;
    __int64 t27;
    int t29;
    v1006 = a0;
    v1007 = 0;
    v_lh0.iIndex = 0;
    v1008 = a0->m0;
    v1013 = BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(v1008, a1);
    v1022 = v1006->m8;
    v1023 = *(int*)BGSEquipIndex_DEFAULT;
    v1024 = *(__int64*)v1022;
    v1025 = v1013;
    if (v1013 != 0) {
        v1031 = ((vc0*)v1024)->s145();
        v1040 = v1031;
        if (v1031 != 0) {
            v1041 = 0;
            v1042 = v1025;
            v1047 = BGSEquipSlot_GetBaseSlot(v1042, v1041);
            v1056 = *(int*)((char*)v1040 + 1512);
            v1057 = (unsigned int)-1;
            v1058 = v1047;
            v1059 = (unsigned int)v1007;
            if (v1056 != 0) {
                v1060 = (unsigned int)v1007;
                L1404179d0:;
                if (v1057 == (unsigned int)-1) {
                    v1061 = *(__int64*)((char*)v1040 + 1496);
                    if (*(__int64*)((char*)v1060 + v1061) == v1058) {
                        v1057 = v1059;
                    }
                    v1059 = v1059 + 1;
                    v1060 = v1060 + 16;
                    if (v1059 < v1056) goto L1404179d0;
                }
            }
            v_lh0.iIndex = (int)v1057;
            v1062 = (__int64)&v_lh0;
        } else {
            v1063 = *(int*)BGSEquipIndex_DEFAULT;
            v_lh2 = (int)v1063;
            v1062 = (__int64)&v_lh2;
        }
        v1023 = *(int*)v1062;
    }
    v1064 = v1006->m8;
    v1065 = v1006->m0;
    v1066 = *(__int64*)((char*)v1064 + 8);
    v1067 = *(__int64*)v1066;
    BipedAnim_SetBipedWeapon(v1067, v1065, (int)v1023);
    v1081 = v1006->m8;
    v1082 = v1007;
    (&*(unsigned char*)((char*)v1081 + 33))[0] = 1;
    v1083 = v1006->m8;
    v1084 = *(__int64*)v1083;
    v1085 = (*(unsigned char*)((char*)v1084 + 26) == 65) ? v1084 : v1082;
    if (v1085 != 0) {
        v1086 = *(__int64*)((char*)v1085 + 768);
        if (v1086 != 0) {
            v1004 = v1006->m0;
            v1087 = (__int64)&lframe;
            v1088 = v1025;
            v1007 = 1;
            v1093 = AIProcess_GetEquippedItem(v1086, v1087, v1088);
            v1102 = *(__int64*)v1093;
            if (*(__int64*)v1004 == v1102) {
                v1103 = *(__int64*)((char*)v1093 + 8);
                if (*(__int64*)((char*)v1004 + 8) == v1103) goto L140417a76;
            }
            v1104 = (unsigned char)v1007;
            goto L140417a79;
        }
    }
    L140417a76:;
    v1104 = 0;
    L140417a79:;
    t24 = (unsigned char)v1007 & 1;
    if (t24 != 0) {
        v1105 = *(__int64*)((char*)&lframe + 8);
        if (v1105 != 0) {
            t27 = (__int64)&*(int*)((char*)v1105 + 8);
            t29 = (int)_InterlockedDecrement((long*)t27);
            if (t29 == 0) {
                v1107 = 1;
                ((vc1*)v1105)->s0(v1107);
            }
        }
    }
    if (v1104 != 0) {
        v1121 = v1006->m0;
        v1122 = *(__int64*)((char*)v1085 + 768);
        v1123 = v1025;
        v1124 = v1085;
        AIProcess_SetEquippedItem(v1122, v1124, v1121, v1123);
    }
    return 1;
}
}   // namespace ns_lambda_cd15dccd_operator_call

// @f4 0x140417af0
namespace ns_lambda_3fa7211a_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BGSInventoryItem_dtor(__int64);
unsigned char BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(__int64, int);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int lambda_3fa7211a_operator_call(__int64 obj, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
    } locals;
    __int64 ptr;
    __int64 value;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    __int64 ptr2;
    if (BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(obj2, 142) != 0) {
        ptr = *(__int64*)obj;
        value = (__int64)&locals;
        value2 = *(int*)((char*)ptr + 0x10);
        value3 = ptr + 24;
        value4 = *(__int64*)obj2;
        locals.first = (__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        locals.second = ptr;
        ptr2 = *(__int64*)((char*)ptr + 8) + ((__int64)(unsigned int)BSTArrayBase_AddUninitialized(value3, value, value2, 8) << 3);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = value4;
        }
    }
    BGSInventoryItem_dtor(obj2);
    return 1;
}
}   // namespace ns_lambda_3fa7211a_operator_call

// @f4 0x140417b90
namespace ns_lambda_178f5321_operator_call {
struct QueryContext;
struct QueryEntry;
struct QueryOutput;
struct QueryFilter {};
struct QueryTarget;

struct QueryDispatch
{
    void (*otherOperations[109])();
    void (*visit)(QueryTarget* target, const QueryFilter& filter, QueryOutput& output);
};

struct QueryTarget
{
    const QueryDispatch* dispatch;
};

struct QueryOwner
{
    QueryTarget* target;
};

struct InlineStorage
{
    uint32_t capacity : 31;
    uint32_t usingInlineStorage : 1;

    InlineStorage() : capacity(0), usingInlineStorage(1) {}
    union
    {
        QueryEntry* heapEntries;
        uint64_t inlineEntries[2];
    };
};

struct QueryOutput
{
    InlineStorage storage;
    uint32_t count;
    QueryContext* context;
    size_t contextCount;
    __m128i selection;
    QueryEntry* current;
};

void BSTArrayBase_ctor(uint32_t* count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);

int lambda_178f5321_operator_call(QueryOwner* owner, QueryContext* context)
{
    QueryOutput output;
    BSTArrayBase_ctor(&output.count);
    output.context = context;
    output.contextCount = 1;
    output.selection = _mm_setzero_si128();
    output.current = 0;

    QueryFilter filter;
    QueryTarget* target = owner->target;
    target->dispatch->visit(target, filter, output);
    if (output.storage.usingInlineStorage || output.storage.heapEntries)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&output.storage);
        output.count = 0;
    }
    BSTArrayBase_dtor(&output.count);
    return 1;
}
}   // namespace ns_lambda_178f5321_operator_call

// @f4 0x140417c60
namespace ns_lambda_7f190115_operator_call {
extern "C" bool BGSInventoryItem_Stack_IsUIEqual(void* self, void* other);

struct lambda_7f190115_operator_call_Struct {
    void** unk00;
    uint8_t* unk08;
};

extern "C" bool lambda_7f190115_operator_call(lambda_7f190115_operator_call_Struct* self, void* other)
{
    void* inner = *self->unk00;
    if (inner != other && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x20) != 0) {
        if (BGSInventoryItem_Stack_IsUIEqual(inner, other)) {
            *self->unk08 = 0;
        }
    }
    return *self->unk08 != 0;
}
}   // namespace ns_lambda_7f190115_operator_call

// @f4 0x140417cd0
namespace ns_lambda_2deb3095_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned int u0;
};

unsigned char BGSInventoryItem_Stack_operator_eq(unsigned __int64, unsigned __int64);

unsigned int lambda_2deb3095_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = BGSInventoryItem_Stack_operator_eq(auiArg1, apThis->p0->u0);
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	return 0;
	}
	++apThis->p8->u0;
	return 1;
}
}   // namespace ns_lambda_2deb3095_operator_call

// @f4 0x140417d20
namespace ns_lambda_78f18ee2_operator_call {
void* ExtraDataList_GetInstanceData(void* key);

template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t flags;
    uint32_t unk04;
    void** items;
    uint8_t unk10[N - 8];
    BSTArrayBase array;
};

static __forceinline void** GetItems(BSTSmallArrayHeapAllocator<0x200>* collection)
{
    if (collection->flags & 0x80000000u)
        return (void**)(&collection->items);
    return collection->items;
}

typedef BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200>> AllocatorFunctor;

struct Holder
{
    BSTSmallArrayHeapAllocator<0x200>* collection;
};

struct Context
{
    uint8_t unk00[0x18];
    void* key;
};

static __forceinline void PushBack(BSTSmallArrayHeapAllocator<0x200>* collection, void* entry)
{
    uint32_t capacity = collection->flags & 0x7fffffffu;
    AllocatorFunctor allocator(collection);
    uint32_t added = collection->array.AddUninitialized(allocator, capacity, sizeof(void*));
    if (added != UINT32_MAX)
    {
        void** slot = GetItems(collection) + added;
        if (slot != 0)
            *slot = entry;
    }
}

// src: PC_PDB_2019 0x140417d20
int lambda_78f18ee2_operator_call(Holder* holder, const Context* context)
{
    void* entry = ExtraDataList_GetInstanceData(context->key);
    BSTSmallArrayHeapAllocator<0x200>* collection = holder->collection;

    uint32_t found = UINT32_MAX;
    uint32_t count = collection->array.size;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (GetItems(collection)[index] == entry)
            found = index;
    }
    if (found == UINT32_MAX)
        PushBack(collection, entry);
    return 1;
}
}   // namespace ns_lambda_78f18ee2_operator_call

// @f4 0x140417e20
namespace ns_lambda_cabe194b_operator_call {
struct Reference;
struct ObjectData
{
    virtual ~ObjectData();
    long referenceCount;
};
struct VisitContext
{
    Reference* reference;
    ObjectData* data;
};
struct VisitCallback
{
    virtual uint32_t Visit(Reference** reference, VisitContext* context);
};
struct VisitOperation
{
    VisitCallback* callback;
    Reference** reference;
};

VisitContext* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(VisitContext* context, Reference* reference, ObjectData* data);

uint32_t lambda_cabe194b_operator_call(VisitOperation* operation, ObjectData* data)
{
    VisitContext context;
    Reference* reference = *operation->reference;
    uint32_t result = operation->callback->Visit(operation->reference,
        BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&context, reference, data));
    ObjectData* retained = context.data;
    if (retained && _InterlockedDecrement(&retained->referenceCount) == 0)
        delete retained;
    return result;
}
}   // namespace ns_lambda_cabe194b_operator_call

// @f4 0x140417eb0
namespace ns_lambda_8c8cb381_operator_call {
// src: PC_PDB_2019 0x140417eb0 (declaration types; members are read and written at byte offsets)

struct TESForm140417eb0
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : TESForm140417eb0
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct ComponentArray;  // BSTArray<TESForm*, BSScrapArrayAllocator>

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const TESForm140417eb0* form);
// AddUnique<TESForm*, BSScrapArrayAllocator>
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(ComponentArray& array, TESForm140417eb0* const& form);

// Lambda: collect every misc item that has the captured component.
struct CollectItemsWithComponent
{
    TESForm140417eb0*& component;
    ComponentArray& result;

    uint32_t lambda_8c8cb381_operator_call(TESBoundObject* const& item);
};

uint32_t CollectItemsWithComponent::lambda_8c8cb381_operator_call(TESBoundObject* const& item)
{
    TESForm140417eb0* form = item;
    TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
        ? form->As<TESObjectMISC>() : 0;
    if (misc && BGSTypedFormValuePair_GetFormValue(misc->componentData, component)) {
        AddUnique_TESForm_BSScrapArrayAllocator(result, item);
    }
    return 1;  // continue
}
}   // namespace ns_lambda_8c8cb381_operator_call

// @f4 0x140417f40
namespace ns_lambda_254f362c_operator_call {
struct Form;

struct FormDispatch
{
    void (*formOperations[0x170 / sizeof(void*)])();
    bool (*isCountable)(Form*);
};

struct Form
{
    FormDispatch* dispatch;
    uint32_t flags;
    uint32_t id;
    uint64_t fileState;
    uint16_t fileIndex;
    uint8_t type;
};

struct CountVisitor
{
    uint32_t* total;
    void* inventory;
    const uint8_t* filter;
};

uint32_t TESObjectREFR_GetKeywordItemCount(void* inventory, Form* form, void* extra, bool includeEquipped, void* context);
uint32_t TESObjectREFR_GetComponentItemCount(void* inventory, Form* form, uint8_t filter);
uint32_t TESObjectREFR_GetInventoryObjectCount(void* inventory, Form* form);

uint32_t lambda_254f362c_operator_call(CountVisitor* visitor, Form* form)
{
    if (form->type == 4) {
        *visitor->total += TESObjectREFR_GetKeywordItemCount(visitor->inventory, form, 0, false, 0);
    } else if (form->type == 8) {
        *visitor->total += TESObjectREFR_GetComponentItemCount(visitor->inventory, form, *visitor->filter);
    } else if (form->dispatch->isCountable(form)) {
        *visitor->total += TESObjectREFR_GetInventoryObjectCount(visitor->inventory, form);
    }
    return 1;
}
}   // namespace ns_lambda_254f362c_operator_call

// @f4 0x140417ff0
namespace ns_lambda_dbe25038_operator_call {
extern "C" int BGSInventoryItem_SumStackCounts(void* self);

struct lambda_dbe25038_operator_call_Inner {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct lambda_dbe25038_operator_call_Outer {
    uint8_t unk00[0xf8];
    uint64_t unkf8;
};

struct lambda_dbe25038_operator_call_Self {
    lambda_dbe25038_operator_call_Outer* unk00;
    int* unk08;
};

extern "C" int lambda_dbe25038_operator_call(lambda_dbe25038_operator_call_Self* self, lambda_dbe25038_operator_call_Inner** param)
{
    if (self->unk00->unkf8 == 0 && (*param)->unk1a == 0x38) {
        return 1;
    }
    int* counter = self->unk08;
    int result = BGSInventoryItem_SumStackCounts(param);
    *counter += result;
    return 1;
}
}   // namespace ns_lambda_dbe25038_operator_call

// @f4 0x140418060
namespace ns_lambda_15f9e00c_operator_call {
// src: PC_PDB_2019 0x140418060 (declaration types; members are read and written at byte offsets)

struct TESForm140418060
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : TESForm140418060
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct BGSInventoryItem140418060
{
    TESBoundObject* object;  // 00
    void* stackData;                  // 08

    // BGSInventoryItem::SumStackCounts
    uint32_t BGSInventoryItem_SumStackCounts() const;
};

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const TESForm140418060* form);

// Lambda: add up how many of the captured component the inventory's misc items hold.
struct CountComponent
{
    TESForm140418060*& component;
    bool& countAll;
    uint32_t& total;

    uint32_t lambda_15f9e00c_operator_call(const BGSInventoryItem140418060& item);
};

uint32_t CountComponent::lambda_15f9e00c_operator_call(const BGSInventoryItem140418060& item)
{
    TESForm140418060* form = item.object;
    TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
        ? form->As<TESObjectMISC>() : 0;
    if (misc) {
        uint32_t value = BGSTypedFormValuePair_GetFormValue(misc->componentData, component);
        uint32_t count = countAll ? value : (value < 1 ? value : 1);
        total += item.BGSInventoryItem_SumStackCounts() * count;
    }
    return 1;  // continue
}
}   // namespace ns_lambda_15f9e00c_operator_call

// @f4 0x1404180e0
namespace ns_GetActorValueStorage {
// src: PC_PDB_2019 0x1404180e0
// `anonymous namespace'::GetActorValueStorage

class ActorValueStorage {
public:
    char data[8];
};

class BSExtraData {
public:
    void* vtable;
    void* field08;
    void* field10;
    ActorValueStorage storage;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t readers;
};

struct LockRef {
    BSReadWriteLock* pLock;
    void ReadLock() const { pLock->LockForRead(); }
    void ReadUnlock() const { if (pLock) pLock->UnlockRead(); }
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    char entries[0x18];
};

class ExtraDataList {
public:
    void* vtable;
    BaseExtraList base;
    BSReadWriteLock lock;
};

class TESObjectREFR {
public:
    char earlierFields[0x100];
    ExtraDataList* spExtraList;
};

ActorValueStorage* GetActorValueStorage_TESObjectREFR(const TESObjectREFR& arReference)
{
    ExtraDataList* pExtraList = arReference.spExtraList;
    LockRef ref = { &pExtraList->lock };
    ref.ReadLock();
    BSExtraData* pExtra = pExtraList->base.GetExtraData(0xc2);
    ref.ReadUnlock();
    return pExtra ? &pExtra->storage : nullptr;
}
}   // namespace ns_GetActorValueStorage

// @f4 0x140418290
namespace ns_HasSafeLinkData {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

struct BSAutoReadLock
{
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock)
    {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave()
    {
        if (pLock)
            pLock->UnlockRead();
    }
};

class BGSKeyword;

struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint64_t pRef;
};

struct LinkedRefArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t uiPad04;
    union
    {
        LinkedRefEntry* pHeap;
        LinkedRefEntry aLocal[1];
    };
    uint32_t uiSize;

    LinkedRefEntry* begin()
    {
        if (!uiSize)
            return 0;
        if (uiCapacityAndFlags & 0x80000000u)
            return aLocal;
        return pHeap;
    }

    LinkedRefEntry* end()
    {
        if (!uiSize)
            return 0;
        LinkedRefEntry* pBase = (uiCapacityAndFlags & 0x80000000u) ? aLocal : pHeap;
        return pBase + uiSize;
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cType;
};

class ExtraLinkedRef : public BSExtraData
{
public:
    LinkedRefArray kLinkedRefs;
};

class BaseExtraList
{
public:
    bool HasExtra(uint8_t acType) const;
    BSExtraData* GetExtraData(uint8_t acType) const;

    void* pHead;
    void* pPresenceBitfield;
    uint64_t unk10;
};

class ExtraDataList
{
public:
    uint64_t unk00;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;

    bool HasType(uint8_t acType) const
    {
        BSAutoReadLock kLock;
        kLock.Enter(ExtraRWLock);
        bool bHas = ExtraData.HasExtra(acType);
        kLock.Leave();
        return bHas;
    }

    BSExtraData* GetByType(uint8_t acType) const
    {
        BSAutoReadLock kLock;
        kLock.Enter(ExtraRWLock);
        BSExtraData* pExtra = ExtraData.GetExtraData(acType);
        kLock.Leave();
        return pExtra;
    }
};

struct SafeLinkVisitor
{
    bool* pRetval;
    BGSKeyword** ppLodLink;
};

struct SafeLinkVisitContext
{
    SafeLinkVisitor* pVisitor;
    ExtraLinkedRef* pExtra;
    bool* pContinue;
};

void BSTArray_ForEach_lambda_e4761c29(LinkedRefArray* apArray, SafeLinkVisitContext* apContext);

extern BGSKeyword* LODLinkDO_pForm;

namespace {

// src: PC_PDB_2019 0x140418290
bool HasSafeLinkData(const ExtraDataList& arExtra)
{
    bool bretval = true;
    if (!arExtra.HasType(0x50) && !arExtra.HasType(0x51))
        return bretval;

    BGSKeyword* plodlink = LODLinkDO_pForm;
    if (plodlink)
    {
        SafeLinkVisitor kVisitor = { &bretval, &plodlink };
        ExtraLinkedRef* pLinkedRef = static_cast<ExtraLinkedRef*>(arExtra.GetByType(0x50));
        if (pLinkedRef)
        {
            bool bContinue = true;
            SafeLinkVisitContext kContext = { &kVisitor, pLinkedRef, &bContinue };
            BSTArray_ForEach_lambda_e4761c29(&pLinkedRef->kLinkedRefs, &kContext);
        }

        if (bretval)
        {
            ExtraLinkedRef* pLinkedRefChildren = static_cast<ExtraLinkedRef*>(arExtra.GetByType(0x51));
            if (pLinkedRefChildren)
            {
                LinkedRefEntry* it = pLinkedRefChildren->kLinkedRefs.begin();
                LinkedRefEntry* end = pLinkedRefChildren->kLinkedRefs.end();
                for (; it != end; ++it)
                {
                    if (it->pKeyword != plodlink)
                    {
                        bretval = false;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        bretval = false;
    }

    return bretval;
}

} // namespace
}   // namespace ns_HasSafeLinkData

// @f4 0x140418490
namespace ns_lambda_1c3e61f1_operator_call {
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

class NiTimeController;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiParticles;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
        {
            if (rtti == apRTTI)
                return true;
        }
        return false;
    }

    unsigned int m_uiRefCount;
};

class NiObjectNET : public NiObject
{
public:
    bool HasControllers() const
    {
        bool bResult = false;
        if (m_spControllers)
            bResult = true;
        return bResult;
    }

    const char* m_kName;
    NiTimeController* m_spControllers;
    void* pExtra;
};

class NiProperty : public NiObjectNET
{
};

class NiAVObject : public NiObjectNET
{
};

class BSTriShape : public NiAVObject
{
public:
    char pad28[0x130 - 0x28];
    NiProperty* spProperties[2];
};

extern const NiRTTI NiBillboardNode_ms_RTTI;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1
    };
}

inline bool NiIsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
{
    return apObject && apObject->IsKindOf(apRTTI);
}

struct HideCheckClosure
{
    bool& bCanHide;
    bool& bHasTriShape;
};

// <lambda_1c3e61f1d25eb475644b6bdcfd859f32>::operator() in TESObjectREFR.cpp
BSVisit::BSVisitControl lambda_1c3e61f1_operator_call(HideCheckClosure* closure, NiAVObject* ap3D)
{
    closure->bCanHide = closure->bCanHide && !ap3D->IsParticlesGeom();
    closure->bCanHide = closure->bCanHide && !ap3D->IsSwitchNode();
    closure->bCanHide = closure->bCanHide && !NiIsKindOf(&NiBillboardNode_ms_RTTI, ap3D);
    closure->bCanHide = closure->bCanHide && !ap3D->m_spControllers;

    BSTriShape* triShape = ap3D->IsTriShape();
    if (closure->bCanHide && triShape)
    {
        closure->bHasTriShape |= true;
        NiProperty* effect = triShape->spProperties[1];
        if (effect)
            closure->bCanHide = !effect->HasControllers();
        if (closure->bCanHide)
        {
            NiProperty* shader = triShape->spProperties[0];
            if (shader)
                closure->bCanHide = !shader->HasControllers();
        }
    }

    closure->bHasTriShape = closure->bHasTriShape || ap3D->IsTriShape();

    return closure->bCanHide ? BSVisit::BSVISIT_CONTINUE : BSVisit::BSVISIT_STOP;
}
}   // namespace ns_lambda_1c3e61f1_operator_call

// @f4 0x1404185f0
namespace ns_UpdateLightVisibility {
extern "C" bool BSPreCulledObjects_QEnabled(void* self);
extern "C" void BSLight_ClearRenderPasses(void* self);

struct Obj {
    uint8_t unk00[0x17C];
    uint8_t unk17C;
};

extern "C" void UpdateLightVisibility_void_bool(Obj* self, uint8_t flag)
{
    if (self == nullptr) {
        return;
    }
    if (BSPreCulledObjects_QEnabled(self)) {
        if (self->unk17C == flag) {
            BSLight_ClearRenderPasses(self);
            self->unk17C = (flag == 0) ? 1 : 0;
        }
    }
}
}   // namespace ns_UpdateLightVisibility

// @f4 0x140418650
namespace ns_lambda_81a942c8_operator_call {
extern "C" bool TESContainer_IsGold(void* self);
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* self);

extern "C" uint32_t lambda_81a942c8_operator_call(uint32_t** out, void* arg)
{
    void* obj = *reinterpret_cast<void**>(arg);
    if (TESContainer_IsGold(obj)) {
        uint32_t value = BGSInventoryItem_SumStackCounts(arg);
        *(*out) = value;
        return 0;
    }
    return 1;
}
}   // namespace ns_lambda_81a942c8_operator_call

// @f4 0x1404186c0
namespace ns_lambda_9011be17_operator_call {
struct NameHolder
{
    const char* unk00;
};

struct NameProvider
{
    virtual void unk00(); virtual void unk08(); virtual void unk10(); virtual void unk18();
    virtual void unk20(); virtual void unk28(); virtual void unk30(); virtual void unk38();
    virtual void unk40(); virtual void unk48(); virtual void unk50(); virtual void unk58();
    virtual void unk60(); virtual void unk68(); virtual void unk70(); virtual void unk78();
    virtual void unk80(); virtual void unk88(); virtual void unk90(); virtual void unk98();
    virtual void unka0(); virtual void unka8(); virtual void unkb0(); virtual void unkb8();
    virtual void unkc0(); virtual void unkc8(); virtual void unkd0(); virtual void unkd8();
    virtual void unke0(); virtual void unke8(); virtual void unkf0(); virtual void unkf8();
    virtual void unk100(); virtual void unk108(); virtual void unk110(); virtual void unk118();
    virtual void unk120(); virtual void unk128(); virtual void unk130(); virtual void unk138();
    virtual void unk140(); virtual void unk148(); virtual void unk150(); virtual void unk158();
    virtual void unk160(); virtual void unk168(); virtual void unk170(); virtual void unk178();
    virtual void unk180(); virtual void unk188(); virtual void unk190(); virtual void unk198();
    virtual void unk1a0(); virtual void unk1a8(); virtual void unk1b0(); virtual void unk1b8();
    virtual void unk1c0(); virtual void unk1c8();
    virtual const char* unk1d0();

    uint64_t field08;
    uint32_t field10;
    uint32_t unk14;
};

struct Context
{
    NameHolder* unk00;
    NameProvider* field08;
};

struct Object
{
    char unk00[0x100];
    const char* unk100;
    uint32_t unk108;
};

struct Object2
{
    const char* unk00;
};

extern char string_2;
extern char string_180;

int BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(Object* buffer, const char* format, ...);
Object2* BSFixedString_operator_shl(Object2* str, const char* text);

void lambda_9011be17_operator_call(Context* context, Object2* output)
{
    Object buffer;
    buffer.unk100 = 0;
    buffer.unk108 = 0;

    NameProvider* provider = context->field08;
    const uint32_t value = provider->unk14;
    const char* name = provider->unk1d0();

    const char* subject = context->unk00->unk00;

    BSStringT_char_256_FixedLengthMemoryManagementPol_SPrintF(&buffer, &string_180, subject, name, value);

    const char* text = buffer.unk100 != 0 ? buffer.unk100 : &string_2;
    BSFixedString_operator_shl(output, text);
}
}   // namespace ns_lambda_9011be17_operator_call

// @f4 0x140418760
namespace ns_lambda_e1433b15_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e1433b15_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_e1433b15_operator_call

// @f4 0x1404187e0
namespace ns_lambda_c964a0fa_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c964a0fa_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_c964a0fa_operator_call

// @f4 0x140418860
namespace ns_lambda_a4709694_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a4709694_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_a4709694_operator_call

// @f4 0x1404188e0
namespace ns_lambda_0b82fa52_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0b82fa52_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_TES_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_23) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_0b82fa52_operator_call

// @f4 0x140418960
namespace ns_lambda_b75995e4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_16;

void BSResource_Streamer_RescheduleEntry_TES(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b75995e4_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_TES(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_16) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_b75995e4_operator_call

// @f4 0x1404189f0
namespace ns_lambda_d1e38f93_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_d1e38f93_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_d1e38f93_operator_call

// @f4 0x140418a40
namespace ns_lambda_d1e38f93_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1e38f93_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_d1e38f93_helper_func_cdecl

// @f4 0x140418ac0
namespace ns_lambda_c40806e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_c40806e9_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_c40806e9_operator_call

// @f4 0x140418ae0
namespace ns_lambda_c40806e9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c40806e9_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_c40806e9_helper_func_cdecl

// @f4 0x140418b70
namespace ns_lambda_705518d7_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_705518d7_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_705518d7_operator_call

// @f4 0x140418bc0
namespace ns_lambda_705518d7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_705518d7_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_705518d7_helper_func_cdecl

// @f4 0x140418c20
namespace ns_lambda_93352f54_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_93352f54_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_93352f54_operator_call

// @f4 0x140418c40
namespace ns_lambda_93352f54_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_93352f54_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, object);
    return true;
}
}   // namespace ns_lambda_93352f54_helper_func_cdecl

// @f4 0x140418c70
namespace ns_lambda_670e8130_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_670e8130_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_670e8130_operator_call

// @f4 0x140418c90
namespace ns_lambda_670e8130_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_670e8130_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, object);
    return true;
}
}   // namespace ns_lambda_670e8130_helper_func_cdecl

// @f4 0x140418d30
namespace ns_lambda_efe21f52_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_lambda_efe21f52_operator_call

// @f4 0x140418d70
namespace ns_lambda_c7f26deb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_c7f26deb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_c7f26deb_operator_call

// @f4 0x140418db0
namespace ns_lambda_d1d17f16_operator_call {
struct InventoryItem;
struct InventoryCandidate
{
    uint32_t quantity;
    InventoryItem* item;
};

struct InventoryCriteria
{
    void* filter;
    InventoryCriteria* next;
    void* fallbackFilter;
    void* owner;
    uint32_t quantity;
};

struct InventorySearch
{
    InventoryItem* item;
    InventoryCriteria* criteria;
};

struct InventoryResult
{
    void* reference;
    void* match;
    uint32_t status;
};

struct InventoryVisitor
{
    InventorySearch* search;
    InventoryResult* result;
};

void BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(InventorySearch* search, InventoryResult* result);

uint32_t lambda_d1d17f16_operator_call(InventoryVisitor* visitor, const InventoryCandidate* candidate)
{
    uint32_t status = 1;
    if (candidate)
    {
        InventorySearch* search = visitor->search;
        InventoryItem* item = candidate->item;
        const uint32_t quantity = candidate->quantity;
        search->item = item;
        InventoryCriteria* criteria = search->criteria;
        if (criteria)
            criteria->quantity = quantity < status ? status : quantity;

        InventoryResult* result = visitor->result;
        BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(visitor->search, result);
        status = result->status;
    }
    return status;
}
}   // namespace ns_lambda_d1d17f16_operator_call

// @f4 0x140418e80
namespace ns_lambda_be24b7a4_operator_call {
struct MemoryManager;
struct BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSXFlags* BSXFlags_ctor_void(void* storage);

BSXFlags* lambda_be24b7a4_operator_call()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
    return storage ? BSXFlags_ctor_void(storage) : 0;
}
}   // namespace ns_lambda_be24b7a4_operator_call

// @f4 0x140418ee0
namespace ns_lambda_be24b7a4_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor_void(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_be24b7a4_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor_void(storage);
    }
    return nullptr;
}
}   // namespace ns_lambda_be24b7a4_helper_func_cdecl

// @f4 0x140418f70
namespace ns_lambda_78193e8b_operator_call {
extern "C" uint8_t BGSInventoryItem_ForEachExtraList_FindOutfitFunctor(int64_t a1, int64_t *a2);

static inline void Help_1(uint64_t * slot, uint64_t form, uint32_t count, uint32_t result)
{
    int64_t node;
        *slot = form;
        node = (int64_t)slot[1];
        if (node != 0) {
            if (count < result)
                count = result;
            *(uint32_t *)(node + 0x20) = count;
        }
}

uint32_t lambda_78193e8b_operator_call(int64_t *a1, int *a2)
{
    uint32_t result = 1;
    if (a2 != (int *)0x0) {
        {
          uint64_t form = *(uint64_t *)(a2 + 2);
          uint64_t *slot = (uint64_t *)*a1;
          {
            uint32_t count = (uint32_t)*a2;

            Help_1(slot, form, count, result);
          }
        }
        int64_t *item = (int64_t *)*a1;
        int64_t owner = a1[1];
        if (*((int64_t *)((int64_t *)(owner + 8))) == 0 || *((int64_t *)((int64_t *)(owner + 8))) == *item) {
            BGSInventoryItem_ForEachExtraList_FindOutfitFunctor((int64_t)item, (((int64_t *)owner)));
        }
        result = (*(uint8_t *)(owner + 0x10) == 0);
    }
    return result;
}
}   // namespace ns_lambda_78193e8b_operator_call

// @f4 0x140419010
namespace ns_lambda_d0eca752_operator_call {
struct StreamState {
    uint8_t unk00[0x20];
    uint32_t windowBits;
};

struct StreamHeader {
    void* buffer;
    StreamState* state;
};

struct StreamSource {
    uint32_t windowBits;
    uint32_t pad04;
    void* buffer;
};

struct StreamEngine {
    uint64_t unk00;
    uint64_t pending;
    StreamHeader* header;
    uint32_t used;
};

void BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(StreamHeader* header, StreamEngine* engine);

struct StreamPair {
    int32_t lambda_d0eca752_operator_call(const StreamSource* source);

    StreamHeader* header;
    StreamEngine* engine;
};

// Resets the stream from source; returns whether nothing is pending.
int32_t StreamPair::lambda_d0eca752_operator_call(const StreamSource* source) {
    int32_t result = 1;
    if (source) {
        StreamHeader* current = header;
        void* buffer = source->buffer;
        uint32_t bits = source->windowBits;
        current->buffer = buffer;
        if (current->state) {
            current->state->windowBits = bits < 1 ? 1 : bits;
        }
        StreamHeader* h = header;
        StreamEngine* e = engine;
        e->header = h;
        e->used = 0;
        BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(h, e);
        result = e->pending == 0;
    }
    return result;
}
}   // namespace ns_lambda_d0eca752_operator_call

// @f4 0x1404190b0
namespace ns_lambda_c493f158_operator_call {
struct ContainerItem {
    uint32_t count;
    uint32_t pad04;
    void* object;
};

struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

class BGSInventoryItem {
public:
    void* object;
    InventoryStack* stackData;

    void Set(void* apObject, uint32_t auiCount) {
        object = apObject;
        if (stackData) {
            stackData->count = (auiCount < 1) ? 1 : auiCount;
        }
    }

    int32_t GetInventoryValue(bool abIncludeMods) const;
};

struct TotalValueCapture {
    int32_t& totalValue;
};

struct InventoryValueFunctor {
    BGSInventoryItem& item;
    TotalValueCapture* capture;

    uint32_t lambda_c493f158_operator_call(const ContainerItem* containerItem) const;
};

// src: reasoned
uint32_t InventoryValueFunctor::lambda_c493f158_operator_call(const ContainerItem* containerItem) const {
    if (containerItem) {
        item.Set(containerItem->object, containerItem->count);
        BGSInventoryItem& invItem = item;
        int32_t& total = capture->totalValue;
        total += invItem.GetInventoryValue(true);
    }
    return 1;
}
}   // namespace ns_lambda_c493f158_operator_call

// @f4 0x140419130
namespace ns_lambda_e2729010_operator_call {
bool BGSInventoryItem_IsEquipped_u_int(void* item, int flags);
int FindEquippedObjectFunctor_operator_call(void* container, void* item);

int lambda_e2729010_operator_call(void** container, void* item)
{
    if (BGSInventoryItem_IsEquipped_u_int(item, 0))
        return FindEquippedObjectFunctor_operator_call(*container, item);
    return 1;
}
}   // namespace ns_lambda_e2729010_operator_call

// @f4 0x140419190
namespace ns_lambda_30569f16_operator_call {
void BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(void*, void*);

int lambda_30569f16_operator_call(void* apArg1, void* apArg2)
{
    BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace ns_lambda_30569f16_operator_call

// @f4 0x1404191e0
namespace ns_lambda_6f174649_operator_call {
struct Form {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70();
    virtual uint32_t GetFlags();

    uint8_t pad8[0x12];
    uint8_t type;
};

struct Node {
    uint8_t pad0[0x20];
    uint32_t count;
};

struct Slot {
    Form* form;
    Node* node;
};

struct Src {
    uint32_t count;
    uint8_t pad4[0x4];
    Form* form;
};

struct Ctx {
    Slot* slot;
    uint32_t* out;
};

bool BGSInventoryItem_IsEquipped_u_int(Slot* a, int b);

uint32_t lambda_6f174649_operator_call(Ctx* ctx, Src* src)
{
    if (src) {
        Slot* slot = ctx->slot;
        uint32_t count = src->count;
        slot->form = src->form;
        Node* node = slot->node;
        if (node) {
            if (count < 1)
                count = 1;
            node->count = count;
        }
        Slot* s = ctx->slot;
        uint32_t* out = ctx->out;
        if (s->form) {
            if (BGSInventoryItem_IsEquipped_u_int(s, 0)) {
                Form* form = s->form;
                uint32_t type = form->type;
                if (type != 0x22 && (uint32_t)(type - 0x2b) > 1) {
                    *out |= form->GetFlags();
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_6f174649_operator_call

// @f4 0x140419310
namespace ns_lambda_ee2581b6_operator_call {
struct ItemForm;
struct Inventory;
struct StackData;

struct ItemStack
{
    void* vtable;
    StackData* extraData;
    ItemStack* next;
    uint32_t stackId;
    uint32_t stackFlags;
    uint32_t count;
};

struct InventoryItem
{
    ItemForm* form;
    ItemStack* stack;

    void Set(ItemForm* itemForm, uint32_t count)
    {
        form = itemForm;
        if (stack)
        {
            stack->count = count < 1 ? 1 : count;
        }
    }
};

struct InventoryTarget
{
    bool includeFlaggedStacks;
    Inventory* inventory;
};

struct ItemVisitor
{
    InventoryItem* item;
    InventoryTarget* target;
};

struct ItemRecord
{
    uint32_t count;
    ItemForm* form;
};

bool BGSInventoryItem_IsEquipped_u_int(InventoryItem* item, uint32_t stackIndex);
void BGSInventoryList_AddItem_BGSInventoryItem(Inventory* inventory, InventoryItem* item);

uint32_t lambda_ee2581b6_operator_call(ItemVisitor* visitor, const ItemRecord* record)
{
    if (record)
    {
        visitor->item->Set(record->form, record->count);
        InventoryTarget* target = visitor->target;
        InventoryItem* item = visitor->item;
        if (target->includeFlaggedStacks || !BGSInventoryItem_IsEquipped_u_int(item, 0))
        {
            BGSInventoryList_AddItem_BGSInventoryItem(target->inventory, item);
        }
    }
    return 1;
}
}   // namespace ns_lambda_ee2581b6_operator_call

// @f4 0x1404193b0
namespace ns_lambda_1c5ee9a3_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void*, int);
extern "C" int BGSInventoryList_CanUnequipObjectFunctor_operator_call(void*, void*);
int lambda_1c5ee9a3_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_u_int(arg2, 0)) {
        return BGSInventoryList_CanUnequipObjectFunctor_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_lambda_1c5ee9a3_operator_call

// @f4 0x140419410
namespace ns_lambda_e6747353_operator_call {
// Linked entry with three type bits at +0x24.
struct ListNode {
    void* unk00;
    void* unk08;
    ListNode* next;  // +0x10
    void* unk18;
    uint32_t unk20;
    uint8_t flags;   // +0x24
};

// Keyed item holding a list of entries.
struct KeyedItem {
    void* key;
    ListNode* entries;  // +0x08
};

bool BGSInventoryItem_IsEquipped_u_int(KeyedItem* item, bool strict);

// Search state: the key, how many entries to skip (-1 = any) and whether a typed entry was found.
struct EntrySearch {
    void* key;
    int32_t skip;
    bool found;  // +0x0C
};

struct EntrySearchVisitor {
    EntrySearch* search;

    int lambda_e6747353_operator_call(KeyedItem* item);
};

// Visits an item: for the searched key, walks its entries counting down skip, then records whether the entry is typed.
int EntrySearchVisitor::lambda_e6747353_operator_call(KeyedItem* item) {
    if (BGSInventoryItem_IsEquipped_u_int(item, false)) {
        EntrySearch* state = search;
        int result = 1;
        if (item->key == state->key) {
            ListNode* node = item->entries;
            int last;
            do {
                if (!node)
                    break;
                int visit = 1;
                bool any = state->skip == -1;
                if (!any && state->skip != 0) {
                    --state->skip;
                } else {
                    state->found = (node->flags & 7) != 0;
                    if (state->found || !any)
                        visit = 0;
                }
                last = visit;
                node = node->next;
            } while (last == 1);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace ns_lambda_e6747353_operator_call

// @f4 0x1404194d0
namespace ns_lambda_3b7d2ebb_operator_call {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(Type2_0*, unsigned __int64, Type2_0*, unsigned int);

unsigned int lambda_3b7d2ebb_operator_call(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apArg1->u0;
	apThis->p0->u0 = apArg1->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(apThis->p0, apThis->u8, v0, v3);
	return 1;
	}
	return 1;
}
}   // namespace ns_lambda_3b7d2ebb_operator_call

// @f4 0x140419550
namespace ns_lambda_63fc9b83_operator_call {
// Real name: <lambda_63fc9b834b1d800de286947d5b4937f8>::operator()  // src: PC_PDB_2019 0x140419550
// Field and parameter names from the PDB 1.10.155 decompilation of TESObjectREFR.cpp.
// Copies the referenced form into the inventory item, clamps the stack count to at
// least one, and walks the item's extra lists when the two forms are identical.

struct StackData
{
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct InventoryItem
{
    void* pObject;
    StackData* spStackData;
};

struct FindRefFunctor
{
    struct RefData
    {
        uint8_t pad[0xe0];
        void* pObjectReference;
    }* rRef;
};

struct FindRefLambda
{
    InventoryItem* ritem;
    FindRefFunctor* arFunctor;
};

struct ContainerObject
{
    uint32_t i_count;
    uint8_t pad[4];
    void* pObj;
};

void BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(InventoryItem* item, FindRefFunctor* functor);

uint32_t lambda_63fc9b83_operator_call(FindRefLambda* closure, ContainerObject* container)
{
    uint32_t result = 1;
    do
    {
        if (container == nullptr)
            break;

        InventoryItem* ritem = closure->ritem;
        void* form = container->pObj;
        uint32_t i_count = container->i_count;
        ritem->pObject = form;

        StackData* pPtr = ritem->spStackData;
        if (pPtr != nullptr)
        {
            if (i_count < 1)
                i_count = 1;
            pPtr->uiCount = i_count;
        }

        InventoryItem* current = closure->ritem;
        if (current->pObject == closure->arFunctor->rRef->pObjectReference)
        {
            BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(current, closure->arFunctor);
            result = 0;
        }
    } while (0);
    return result;
}
}   // namespace ns_lambda_63fc9b83_operator_call

// @f4 0x140419640
namespace ns_lambda_bc8a8526_operator_call {
struct Limit
{
    char pad00[0x20];
    uint32_t value;         // 0x20
};

struct Target
{
    void* pointer;          // 0x00
    Limit* limit; // 0x08
};

struct Source
{
    uint32_t count;         // 0x00
    uint32_t pad04;
    void* pointer;          // 0x08
};

struct Temp
{
    char pad[0x10];
};

struct Result;
Result* BGSInventoryItem_ctor_BGSInventoryItem(Temp* out, Target* target);
int lambda_3fa7211a_operator_call(void* owner, Result* result);

struct Holder
{
    Target* target;   // 0x00
    void* owner;                // 0x08

    int lambda_bc8a8526_operator_call(Source* src);
};

int Holder::lambda_bc8a8526_operator_call(Source* src)
{
    int result = 1;
    if (src)
    {
        Target* t = target;
        uint32_t count = src->count;
        t->pointer = src->pointer;
        if (t->limit)
            t->limit->value = count < 1 ? 1 : count;
        Temp tmp;
        result = lambda_3fa7211a_operator_call(owner, BGSInventoryItem_ctor_BGSInventoryItem(&tmp, target));
    }
    return result;
}
}   // namespace ns_lambda_bc8a8526_operator_call

// @f4 0x1404196c0
namespace ns_lambda_4f497865_operator_call {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
    char pad18[0x24 - 0x18];
    uint32_t flags;             // 0x24
};

struct Entry
{
    void* key;                  // 0x00
    Node* node;       // 0x08
};

struct Search
{
    void* key;                  // 0x00
    uint32_t index;             // 0x08
    uint32_t counter;           // 0x0c
};

struct Visitor
{
    Search* search;   // 0x00

    int lambda_4f497865_operator_call(Entry* entry);
};

int Visitor::lambda_4f497865_operator_call(Entry* entry)
{
    if (HasIndexedStackActivity(entry, 0)) {
        Search* s = search;
        int result = 1;
        if (entry->key == s->key) {
            Node* node = entry->node;
            do {
                if (!node) break;
                if (node->flags & 7)
                    s->index = s->counter;
                else
                    ++s->counter;
                node = node->next;
            } while (s->index == 0xffffffff);
            result = 0;
        }
        return result;
    }
    return 1;
}
}   // namespace ns_lambda_4f497865_operator_call

// @f4 0x140419760
namespace ns_lambda_31b7cbe8_operator_call {
struct Inner
{
    uint8_t pad[0x20];
    uint32_t value;
};

struct Key
{
    uint8_t pad[0x14];
    uint32_t id;
};

struct Ctx
{
    Key* key;
    Inner* inner;
};

struct Node
{
    uint32_t id;
    uint8_t flag;
    uint8_t done;
};

struct Args
{
    Ctx* ctx;
    Node* node;
};

struct Elem
{
    uint32_t count;
    Key* key;
};

void BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(Ctx* ctx, Node* node);

int lambda_31b7cbe8_operator_call(Args* args, Elem* e)
{
    int result = 1;
    if (e)
    {
        Ctx* ctx = args->ctx;
        Key* key = e->key;
        uint32_t count = e->count;
        ctx->key = key;
        if (ctx->inner)
            ctx->inner->value = count < 1 ? 1 : count;
        Node* node = args->node;
        ctx = args->ctx;
        if (ctx->key->id == node->id)
        {
            node->done = 1;
        }
        else if (node->flag == 0)
        {
            BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(ctx, node);
        }
        result = node->done == 0;
    }
    return result;
}
}   // namespace ns_lambda_31b7cbe8_operator_call

// @f4 0x140419810
namespace ns_lambda_1ebd4f6f_operator_call {
// src: PDB 1.10.155
struct TESBoundObject {
    char pad0[0x1a];
    unsigned char cFormType;
};

struct ContainerItemExtra;

struct ContainerObject {
    int count;
    TESBoundObject* obj;
    ContainerItemExtra* itemExtra;
};

struct CountInventoryFunctor {
    TESBoundObject* pObject;
    unsigned int uiCount;
    bool bOnlyCountPlayable;
    bool bOnlyCountEquipped;
};

struct BGSInventoryItem {
    struct Stack {
        char pad0[0x20];
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* spStackData;
};

int BGSInventoryItem_ForEachStack_CountInventoryFunctor(BGSInventoryItem* item, CountInventoryFunctor* functor);

// Counts one container object's single stack into the shared count functor.
// src: PC_PDB_2019 0x140419810 (<lambda_1ebd4f6f68f7d468a14da7caac5dc4b8>::operator())
struct ForEachContainerObjectLambda {
    BGSInventoryItem* ritem;
    CountInventoryFunctor* arFunctor;

    int operator()(ContainerObject* apContObj);
};

int ForEachContainerObjectLambda::operator()(ContainerObject* apContObj)
{
    if (apContObj) {
        BGSInventoryItem* item = this->ritem;
        TESBoundObject* object = apContObj->obj;
        unsigned int count = apContObj->count;
        item->pObject = object;
        BGSInventoryItem::Stack* stack = item->spStackData;
        if (stack != nullptr) {
            if (count < 1)
                count = 1;
            stack->uiCount = count;
        }

        BGSInventoryItem* stackItem = this->ritem;
        CountInventoryFunctor* functor = this->arFunctor;
        object = stackItem->pObject;
        if (object->cFormType != 56) {
            functor->pObject = object;
            BGSInventoryItem_ForEachStack_CountInventoryFunctor(stackItem, functor);
            functor->pObject = nullptr;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_1ebd4f6f_operator_call

// @f4 0x140419920
namespace ns_lambda_674b5da7_operator_call {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;
struct Type4_8;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x20];
	unsigned int u20;
};

struct Type4_8
{
	unsigned char u0;
};

unsigned char BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(Type2_0*, unsigned int, Type2_0*, unsigned int);

unsigned int lambda_674b5da7_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned int v6;
	v6 = 1;
	if (apArg1)
	{
	Type2_0* v0 = apThis->p0;
	unsigned int v1 = apArg1->u0;
	apThis->p0->u0 = apArg1->u8;
	Type3_8* v2 = v0->p8;
	unsigned int v3;
	v3 = v1;
	if (v2)
	{
	v2->u20 = v1 < 1 ? 1 : v1;
	v3 = v1 < 1 ? 1 : v1;
	}
	Type4_8* v4 = apThis->p8;
	unsigned char r0 = BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(apThis->p0, 0x88, v0, v3);
	unsigned int v5;
	v5 = 1;
	if ((unsigned char)r0)
	{
	v4->u0 = 1;
	v5 = 0;
	}
	v6 = v5;
	}
	return v6;
}
}   // namespace ns_lambda_674b5da7_operator_call

// @f4 0x140419be0
namespace ns_lambda_a989d63b_operator_call {
// src: PC_PDB_2019 0x140419be0 (declaration types; members are read and written at byte offsets)

struct TESForm140419be0
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject : TESForm140419be0
{
};

struct TESObjectMISC : TESBoundObject
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    void* componentData;  // 158: BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>*
};

struct ComponentArray;  // BSTArray<TESForm*, BSScrapArrayAllocator>

// BGSTypedFormValuePair::GetFormValue
uint32_t BGSTypedFormValuePair_GetFormValue(void* array, const TESForm140419be0* form);
// AddUnique<TESForm*, BSScrapArrayAllocator>
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(ComponentArray& array, TESForm140419be0* const& form);

// TESContainer::ContainerObject
struct ContainerObject140419be0
{
    uint32_t count;                 // 00
    TESBoundObject* obj;   // 08
};

struct CountHolder
{
    uint8_t unk00[0x20];
    uint32_t count;  // 20
};

// The object currently visited and where its count goes.
struct CurrentItem
{
    TESBoundObject* obj;  // 00
    CountHolder* holder;  // 08

    void Set(TESBoundObject* object, uint32_t count)
    {
        obj = object;
        if (holder) {
            holder->count = count < 1 ? 1 : count;
        }
    }
};

// Inner lambda: collect every misc item that has the captured component.
struct CollectItemsWithComponent
{
    TESForm140419be0*& component;
    ComponentArray& result;

    uint32_t operator()(TESBoundObject* const& item)
    {
        TESForm140419be0* form = item;
        TESObjectMISC* misc = (form && form->formType == TESObjectMISC::kFormType)
            ? form->As<TESObjectMISC>() : 0;
        if (misc && BGSTypedFormValuePair_GetFormValue(misc->componentData, component)) {
            AddUnique_TESForm_BSScrapArrayAllocator(result, item);
        }
        return 1;  // continue
    }
};

// Lambda over container entries: record the entry, then run the collector on its object.
struct VisitContainerObject
{
    CurrentItem& current;
    CollectItemsWithComponent& collect;

    uint32_t lambda_a989d63b_operator_call(ContainerObject140419be0* entry);
};

uint32_t VisitContainerObject::lambda_a989d63b_operator_call(ContainerObject140419be0* entry)
{
    if (entry) {
        current.Set(entry->obj, entry->count);
        collect(current.obj);
    }
    return 1;
}
}   // namespace ns_lambda_a989d63b_operator_call

// @f4 0x140419cb0
namespace ns_lambda_12f4dc6f_operator_call {
extern "C" uint32_t BGSInventoryItem_SumStackCounts(void* obj);

struct LambdaStackForm {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct LambdaStackCount {
    uint8_t pad00[0x20];
    uint32_t count;
};

struct LambdaStackEntry {
    uint32_t count;
    LambdaStackForm* form;
};

struct LambdaHolder {
    LambdaStackForm* form;
    LambdaStackCount* count;
};

struct LambdaGuard {
    uint8_t pad00[0xf8];
    uint64_t value;
};

struct LambdaCounterBlock {
    LambdaGuard* guard;
    uint32_t* counter;
};

struct LambdaContext {
    LambdaHolder* holder;
    LambdaCounterBlock* counterBlock;
};

// src: PC_PDB_2019 0x140419cb0
uint32_t lambda_12f4dc6f_operator_call(LambdaContext* context, LambdaStackEntry* entry)
{
    if (entry) {
        LambdaHolder* holder = context->holder;
        LambdaStackForm* form = (LambdaStackForm*)entry->form;
        uint32_t count = entry->count;
        holder->form = form;
        LambdaStackCount* stackCount = holder->count;
        if (stackCount) {
            if (count < 1) {
                count = 1;
            }
            stackCount->count = count;
        }
        LambdaCounterBlock* block = context->counterBlock;
        LambdaHolder* holderAgain = context->holder;
        if (block->guard->value != 0 || holderAgain->form->formType != 0x38) {
            uint32_t* counter = block->counter;
            *counter += BGSInventoryItem_SumStackCounts(holderAgain);
        }
    }
    return 1;
}
}   // namespace ns_lambda_12f4dc6f_operator_call

// @f4 0x140419dc0
namespace ns_lambda_e6a68d6b_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object3* m0;
    Object5* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
};

unsigned char TESContainer_IsGold(void*);
unsigned int BGSInventoryItem_SumStackCounts(void*);

int lambda_e6a68d6b_operator_call(Object* apArg1, Object2* apArg2)
{
    int value7 = 1;
    if (apArg2 != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apArg2->m0;
        value->m0 = apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object3* value3 = apArg1->m0;
        Object5* value4 = apArg1->m8;
        int value6 = 1;
        if ((TESContainer_IsGold(value3->m0)) != 0)
        {
            unsigned int result = BGSInventoryItem_SumStackCounts(value3);
            (&value4->m0)[0]->m0 = (int)result;
            value6 = 0;
        }
        value7 = value6;
    }
    return value7;
}
}   // namespace ns_lambda_e6a68d6b_operator_call

// @f4 0x140419ea0
namespace ns_lambda_c4e6530a_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_c4e6530a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_c4e6530a_operator_call

// @f4 0x140419fa0
namespace ns_lambda_e4761c29_operator_call {
extern "C" void ExtraLinkedRef_GetReferenceFromData(void* self, void* arg, uint8_t flag);

struct Outer {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Inner {
    uint8_t* unk00;
    uint8_t* unk08;
};

extern "C" uint8_t lambda_e4761c29_operator_call(Outer* self, void** arg)
{
    uint8_t* p = static_cast<uint8_t*>(self->unk10);
    ExtraLinkedRef_GetReferenceFromData(self->unk08, arg, *p);
    Inner* inner = static_cast<Inner*>(self->unk00);
    uint8_t** slot = reinterpret_cast<uint8_t**>(inner->unk08);
    uint8_t* target = *slot;
    uint8_t* flagPtr = inner->unk00;
    *flagPtr = (*arg == target) ? 1 : 0;
    return (*inner->unk00 != 0) ? 1 : 0;
}
}   // namespace ns_lambda_e4761c29_operator_call

// @f4 0x14041a090
namespace ns_BSTArray_Add_BShkbAnimationGraph_TESObjectREFR {
struct Base_A { char pad[0x68]; };
struct Base_B { char pad[8]; };
struct Item : Base_A, Base_B {};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;

    Base_B*& operator[](uint32_t i) { return ((Base_B**)data)[i]; }
};

uint32_t BSTArray_Add_BShkbAnimationGraph_TESObjectREFR(ScrapArray* array, Item* item)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        Base_B** slot = &(*array)[index];
        if (slot)
            *slot = item;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BShkbAnimationGraph_TESObjectREFR

// @f4 0x14041a110
namespace ns_BSTArray_Add_TESObjectREFR {
class TESBoundObject;

namespace TESObjectREFR {
namespace HandleOutfitItemsFunctor {
union SecondData {
    void* pExtra;
    unsigned int uiStackID;
};
}
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

// src: PC_PDB_2019 0x14041a110
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<Allocator> functor(static_cast<Allocator*>(this));
    uint32_t index = BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    if (index != -1) {
        BSTTuple<T1, T2> tuple = { aP0, aP1 };
        T* item = (T*)data + index;
        if (item) {
            *item = tuple;
        }
    }
    return index;
}

template struct BSTArray<BSTTuple<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>;
template uint32_t BSTArray<BSTTuple<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>, BSTArrayHeapAllocator>::Add<TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData>(TESBoundObject*, TESObjectREFR::HandleOutfitItemsFunctor::SecondData);
}   // namespace ns_BSTArray_Add_TESObjectREFR

// @f4 0x14041a180
namespace ns_AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// BSTSmallArray<uint64_t, 64>: inline storage while bit 31 of capacity is set.
struct KeyArray : BSTSmallArrayHeapAllocator<0x200>, BSTArrayBase
{
    uint32_t Find(const uint64_t& key)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
        {
            const uint64_t* items = (capacity & 0x80000000) ? reinterpret_cast<const uint64_t*>(local) : static_cast<const uint64_t*>(heap);
            if (items[i] == key)
                index = i;
        }
        return index;
    }

    uint32_t BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add(const uint64_t& key);
    uint32_t AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512(const uint64_t& key);
};

// Returns the index of key, adding it when it is not present yet.
uint32_t KeyArray::AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512(const uint64_t& key)
{
    uint32_t index = Find(key);
    if (index == 0xFFFFFFFF)
        index = BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_Add(key);
    return index;
}
}   // namespace ns_AddUnique_TBO_InstanceData_BSTSmallArrayHeapAllocator_512

// @f4 0x14041a1f0
namespace ns_AddUnique_TESForm_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_TESForm_BSScrapArrayAllocator(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace ns_AddUnique_TESForm_BSScrapArrayAllocator

// @f4 0x14041a2a0
namespace ns_AddUnique_TESObjectREFR {
struct Array
{
    char pad00[8];
    void** data;      // 0x08
    char pad10[8];
    uint32_t size;    // 0x18

    int BSTArray_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void** item) throw();   // push back
    int AddUnique_TESObjectREFR(void** item);
};

int Array::AddUnique_TESObjectREFR(void** item)
{
    int found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i)
    {
        if (data[i] == *item)
            found = i;
    }
    int result = found;
    if (found == -1)
        result = BSTArray_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(item);
    return result;
}
}   // namespace ns_AddUnique_TESObjectREFR

// @f4 0x14041a300
namespace ns_AddUnique_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32 {
class NiAVObject {
public:
    uint8_t pad00[8];
    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(const NiPointer& rhs) : ptr(rhs.ptr) {
        T* p = rhs.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct BSTObjectArenaScrapAlloc {};

extern "C" uint32_t Find_TESObjectREFR_13(void* self, const NiPointer<NiAVObject>* item, uint32_t* out);

template <class T, class Alloc, uint32_t N>
class BSTObjectArena {
private:
    void* Reserve();

public:
    uint8_t pad00[0x38];
    uint32_t count;

    uint32_t AddUnique(const T& item) {
        uint32_t dummy;
        uint32_t idx = Find_TESObjectREFR_13(this, &item, &dummy);
        if (idx == static_cast<uint32_t>(-1)) {
            idx = count;
            void* slot = Reserve();
            if (slot) {
                new (slot) T(item);
            }
        }
        return idx;
    }
};

uint32_t AddUnique_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32(BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* self, const NiPointer<NiAVObject>& item) {
    return self->AddUnique(item);
}
}   // namespace ns_AddUnique_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32

// @f4 0x14041a360
namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_9011be17 {
// vftable of BSInputEnableManager::DebugNameFunctor<lambda>.  src: RTTI
extern const void* const BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable[];

// src: RTTI - BSInputEnableManager::DebugNameFunctor<lambda>: the lambda's capture.
struct DebugNameFunctor14041a360 {
    const void* const* vftable;   // 00
    void* capture;                // 08
};
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor14041a360* functor);

void BSInputEnableManager_AllocateNewLayer_lambda_9011be17(void* a, void* b, void* capture)
{
    DebugNameFunctor14041a360 functor;
    functor.vftable = BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;
    functor.capture = capture;
    BSInputEnableManager_AllocateNewLayerImpl(a, b, &functor);
}
}   // namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_9011be17

// @f4 0x14041a3a0
namespace ns_BSCRC32_CRC_unsigned_short_u_short_u_int {
// BSCRC32_CRC_unsigned_short_u_short_u_int: hashes a 16-bit key with a given seed through the engine's hash of a 32-bit value. The key is a
// private stand-in in own words.

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

struct ShortKey
{
    uint32_t BSCRC32_CRC_unsigned_short_u_short_u_int(uint32_t seed) const;

    uint16_t value;
};

uint32_t ShortKey::BSCRC32_CRC_unsigned_short_u_short_u_int(uint32_t seed) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_unsigned_short_u_short_u_int

// @f4 0x14041a3c0
namespace ns_BSCRC32_CRC_unsigned_short_u_short_u_int_BSIntToType_2 {
// Builds a lookup key from an id and a mode.  src: reasoned name
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t id, uint32_t mode);

// Object whose first word is the id.  src: reasoned name
struct IdHolder {
    uint16_t id;    // +0
};

// Returns the lookup key for the holder's id.  src: reasoned name
uint32_t BSCRC32_CRC_unsigned_short_u_short_u_int_BSIntToType_2(IdHolder* holder, uint32_t mode)
{
    uint32_t key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, holder->id, mode);
    return key;
}
}   // namespace ns_BSCRC32_CRC_unsigned_short_u_short_u_int_BSIntToType_2

// @f4 0x14041a410
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableKernel_DestructEntry_TESObjectREFR(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableKernel_DestructEntry_TESObjectREFR(entry);
                    } else {
                        BSTScatterTableKernel_DestructEntry_TESObjectREFR(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR

// @f4 0x14041a870
namespace ns_BSTArray_ConstructItems_u_int_u_int_ColObjSaveLoad {
struct RecordPoint {
    float x, y, z;
    RecordPoint(const RecordPoint& point) : x(point.x), y(point.y), z(point.z) {}
};

struct Entry {
    RecordPoint position, direction;
    void* object;
    unsigned char kind, flags, mode, state;
};

class ScrapHeap;
struct EntryStorage {
    ScrapHeap* heap;
    Entry* entries;
};

// src: reasoned from scrap array insertion
void ConstructScrapArrayEntries(EntryStorage* storage, unsigned first, unsigned count, const Entry& value)
{
    Entry* next = storage->entries + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) Entry(value);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_ColObjSaveLoad

// @f4 0x14041ac80
namespace ns_Find_TESObjectREFR {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkActorValueEvents_ActorValueChangedEvent* a, const BSTEventSinkActorValueEvents_ActorValueChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key, uint32_t start, BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR

// @f4 0x14041acd0
namespace ns_Find_TESObjectREFR_2 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_2(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_2

// @f4 0x14041ad20
namespace ns_Find_TESObjectREFR_3 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_3(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, uint32_t start, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_3

// @f4 0x14041ad70
namespace ns_Find_TESObjectREFR_4 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_4(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_4

// @f4 0x14041adc0
namespace ns_Find_TESObjectREFR_5 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTEventSink<InventoryInterface::CountChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_CountChangedEvent* a, const BSTEventSinkInventoryInterface_CountChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_5(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key, uint32_t start, BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_5

// @f4 0x14041ae10
namespace ns_Find_TESObjectREFR_6 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_6(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_6

// @f4 0x14041ae60
namespace ns_Find_TESObjectREFR_7 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Activation::Event>*, BSTEventSink<Activation::Event>*>: tells whether two items are the same.
struct BSTEventSinkActivation_EventEqualFunctor {
    bool operator()(const BSTEventSinkActivation_Event* a, const BSTEventSinkActivation_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_7(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key, uint32_t start, BSTEventSinkActivation_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActivation_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_7

// @f4 0x14041aeb0
namespace ns_Find_TESObjectREFR_8 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_8(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActivation_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_8

// @f4 0x14041af00
namespace ns_Find_TESObjectREFR_9 {
uint32_t Find_TESObjectREFR_9(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 520);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_TESObjectREFR_9

// @f4 0x14041af60
namespace ns_Find_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_TBO_InstanceData {
typedef uint64_t _Elem_14041af60;
struct _SmallArr_14041af60 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_14041af60 inlineBuf[1];
        _Elem_14041af60* heapPtr;
    };
    uint8_t pad10[0x1f8];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_14041af60* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(_SmallArr_14041af60* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_TBO_InstanceData

// @f4 0x14041afc0
namespace ns_Find_TESForm_BSScrapArrayAllocator_TESForm {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESForm_BSScrapArrayAllocator_TESForm(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESForm_BSScrapArrayAllocator_TESForm

// @f4 0x14041b010
namespace ns_Find_TESObjectREFR_10 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_TESObjectREFR_10(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_TESObjectREFR_10

// @f4 0x14041b060
namespace ns_Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESObjectREFR {
struct Entry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESObjectREFR(SearchArray* array, SearchValue* target)
{
    int found = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i].value == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_EquipSlotData_BSTArrayHeapAllocator_BGSEquipSlot_TESObjectREFR

// @f4 0x14041b0b0
namespace ns_Find_TESObjectREFR_11 {
int32_t Find_TESObjectREFR_11(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_TESObjectREFR_11

// @f4 0x14041b100
namespace ns_Find_TESObjectREFR_12 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESObjectREFR_12(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESObjectREFR_12

// @f4 0x14041b150
namespace ns_Find_TESObjectREFR_13 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_TESObjectREFR_13

// @f4 0x14041b230
namespace ns_BSTArray_ForEach_HeadPart_HideHeadPartFunctor {
struct Item;
struct Context;

uint32_t HeadPart_HideHeadPartFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_HeadPart_HideHeadPartFunctor(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = HeadPart_HideHeadPartFunctor_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HeadPart_HideHeadPartFunctor

// @f4 0x14041b2a0
namespace ns_InitActionI_ForEach_lambda_0f865b12 {
struct Node {
    void* vtable;
    Node* next;
};

extern "C" void InitActionI_ForEach_lambda_0f865b12(Node* node, void** value)
{
    if (node == nullptr)
        return;
    do {
        void* vtable = node->vtable;
        void* arg = *value;
        typedef void (*Func)(void*, void*);
        Func func = reinterpret_cast<Func>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 8));
        func(node, arg);
        node = node->next;
    } while (node != nullptr);
}
}   // namespace ns_InitActionI_ForEach_lambda_0f865b12

// @f4 0x14041b3b0
namespace ns_BGSInventoryList_ForEach_lambda_15f9e00c {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_15f9e00c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_15f9e00c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_15f9e00c

// @f4 0x14041b400
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_178f5321_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->lambda_178f5321_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_178f5321

// @f4 0x14041b470
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_u_int(Element* element, int flags);
extern int BGSInventoryList_CanUnequipObjectFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_u_int(element, 0)) {
        return BGSInventoryList_CanUnequipObjectFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3

// @f4 0x14041b500
namespace ns_BGSInventoryList_ForEach_lambda_1c5ee9a3 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_1c5ee9a3(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_1c5ee9a3(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1c5ee9a3(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1c5ee9a3

// @f4 0x14041b550
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff {
struct Inner;

struct Form
{
    char pad00[0x1a];
    uint8_t formType;                 // 0x1a
    char pad1b[0x2a8 - 0x1b];
    uint32_t flags;                   // 0x2a8
    char pad2ac[0x2e0 - 0x2ac];
    Inner* inner;           // 0x2e0

    bool IsFlagged() const { return (flags >> 19) & 1; }
};

struct Args
{
    void* a;                          // 0x00
    void* b;                          // 0x08
};

void BGSMod_Attachment_Mod_Queue_TESModelDB_TESQueuedHandles_BSModelDB_DBTraits_ArgsType_bool(Inner* inner, void* a, void* b, uint32_t c);

struct Entry
{
    Form* form;             // 0x00
    void* extra;                      // 0x08
};

struct Holder
{
    Entry* data;            // 0x00
    char pad08[8];
    uint32_t size;                    // 0x10

    Entry* begin() const { return size == 0 ? 0 : data; }
    Entry* end() const { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(Args* args);
};

int Holder::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(Args* args)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        Form* form = it->form;
        if (form->formType == 0x2b && form->IsFlagged() && form->inner)
            BGSMod_Attachment_Mod_Queue_TESModelDB_TESQueuedHandles_BSModelDB_DBTraits_ArgsType_bool(form->inner, args->a, args->b, 0);
    }
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff

// @f4 0x14041b5d0
namespace ns_BGSInventoryList_ForEach_lambda_1f41b6ff {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_1f41b6ff(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_1f41b6ff(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1f41b6ff(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1f41b6ff

// @f4 0x14041b620
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_30569f16 {
struct Element
{
    unsigned char unknown000[0x10];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(Element* element, const void* source);

uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_30569f16(const ElementArray* array, const void* const& source)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor(element, source);
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_30569f16

// @f4 0x14041b810
namespace ns_BGSInventoryList_ForEach_lambda_3fa7211a {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_3fa7211a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_3fa7211a(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_3fa7211a

// @f4 0x14041b860
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_413693db {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_413693db(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_413693db

// @f4 0x14041b8e0
namespace ns_InitActionI_ForEach_lambda_4ddae766 {
struct Cls {
    Cls* next;
    uint8_t unk08[8];
};

extern "C" void InitActionI_ForEach_lambda_4ddae766(Cls* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    do {
        void** vtable = *reinterpret_cast<void***>(self);
        void* a = *reinterpret_cast<void**>(arg);
        typedef void (*Fn)(Cls*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[2]);
        fn(self, a);
        Cls* nxt = reinterpret_cast<Cls*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8));
        self = nxt;
    } while (self != nullptr);
}
}   // namespace ns_InitActionI_ForEach_lambda_4ddae766

// @f4 0x14041b930
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865 {
class TESBoundObject;

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    enum { EquipStateMask = 7 };

    bool IsEquipped() const { return (flags & EquipStateMask) != 0; }

    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    uint64_t unk18;
    uint32_t count;
    uint32_t flags;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    bool BGSInventoryItem_IsEquipped_u_int(uint32_t unk) const;

    TESBoundObject* object;
    InventoryStack* stackData;
};

// What the search looks for and what it has found so far.
struct EquippedStackSearch {
    TESBoundObject* object;
    int32_t equippedIndex;
    int32_t stackIndex;
};

// Finds the first equipped stack of the searched object and stops the walk at that object.
struct FindEquippedStack {
    uint32_t operator()(const BGSInventoryItem& item) const
    {
        if (!item.BGSInventoryItem_IsEquipped_u_int(0)) {
            return 1;
        }
        EquippedStackSearch& state = *search;
        uint32_t result = 1;
        if (item.object == state.object) {
            InventoryStack* stack = item.stackData;
            do {
                if (!stack) {
                    break;
                }
                if (stack->IsEquipped()) {
                    state.equippedIndex = state.stackIndex;
                } else {
                    ++state.stackIndex;
                }
                stack = stack->nextStack;
            } while (state.equippedIndex == -1);
            result = 0;
        }
        return result;
    }

    EquippedStackSearch* search;
};

// The items of an inventory, laid out as the engine's dynamic array.
struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem* begin() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }

    uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(FindEquippedStack& functor);
};

// Calls the functor for each item until it answers something other than 1 (go on); returns the last answer.
uint32_t InventoryItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(FindEquippedStack& functor)
{
    uint32_t result = 1;
    BGSInventoryItem* item = begin();
    BGSInventoryItem* last = end();
    for (; item != last; ++item) {
        result = functor(*item);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865

// @f4 0x14041b9f0
namespace ns_BGSInventoryList_ForEach_lambda_4f497865 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_4f497865(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_4f497865(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_4f497865

// @f4 0x14041ba40
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_6ec201c2 {
struct Item;
struct Context;

uint32_t lambda_6ec201c2_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_6ec201c2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_6ec201c2_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_6ec201c2

// @f4 0x14041bb20
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8 {
class TESObject;

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BGSInventoryItem
{
    TESObject* pObject;         // 0x00
    void* spStackData;          // 0x08
    uint32_t SumStackCounts() const throw();
};

bool TESContainer_IsGold(const TESObject* apObject) throw();     // TESContainer::IsGold

struct GoldCountFunctor
{
    uint32_t* pCount;
    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (TESContainer_IsGold(item.pObject))
        {
            *pCount = item.SumStackCounts();
            result = BSContainer::kStop;
        }
        return result;
    }
};

struct ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    const BGSInventoryItem* begin() const { return size == 0 ? 0 : (const BGSInventoryItem*)data; }
    const BGSInventoryItem* end() const { return size == 0 ? 0 : (const BGSInventoryItem*)data + size; }

    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(const GoldCountFunctor& functor) const;
};

BSContainer::ForEachResult ItemArray::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(const GoldCountFunctor& functor) const
{
    const BGSInventoryItem* it = begin();
    const BGSInventoryItem* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8

// @f4 0x14041bbc0
namespace ns_BGSInventoryList_ForEach_lambda_81a942c8 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_81a942c8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_81a942c8(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_81a942c8

// @f4 0x14041bd40
namespace ns_BGSInventoryList_ForEach_lambda_8c8cb381 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_8c8cb381(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_8c8cb381(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8c8cb381

// @f4 0x14041bd90
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TBO_InstanceData;
class TESBoundObject;
class TESObjectCELL;
class BGSInventoryList;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRHS) const { return pEntry != arRHS.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESForm {
public:
    virtual ~TESForm();

    // bit 5 of the in-game form flags (name guessed: the keyword is skipped without it)
    bool QInGameFlag5() const { return (usInGameFormFlags >> 5) & 1; }

    void* pSourceFiles;          // 08
    uint32_t uiFormFlags;        // 10
    uint32_t uiFormID;           // 14
    uint16_t usInGameFormFlags;  // 18
    uint8_t ucFormType;          // 1A
};

class BGSKeyword : public TESForm {
};

class ExtraDataList {
public:
    bool QAttractionKeywordIgnored(const BGSKeyword* apKeyword) const;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSHandleRefObject : public NiRefObject {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> sinks;               // 00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingRegisters;    // 18
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pendingUnregisters;  // 30
    BSSpinLock kLock;                                                          // 48
    bool bNotifying;                                                           // 50
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
    float w;
};

struct OBJ_REFR {
    NiPoint3A kAngle;                   // 00
    NiPoint3A kLocation;                // 10
    TESBoundObject* pObjectReference;   // 20
};

class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    TESObjectCELL* pParentCell;                  // B8
    OBJ_REFR kData;                              // C0
    LOADED_REF_DATA* pLoadedData;                // F0
    BGSInventoryList* pInventoryList;            // F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // 100
};

// The closure of the lambda in TESObjectREFR.cpp that looks for the first keyword the extra source
// does not ignore and the keyword source has.
struct KeywordFinder {
    TESObjectREFR& rExtraSource;
    TESObjectREFR& rKeywordSource;
    const BGSKeyword*& rpFoundKeyword;

    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apKeyword && apKeyword->QInGameFlag5()) {
            if (!rExtraSource.spExtraList->QAttractionKeywordIgnored(apKeyword)) {
                if (rKeywordSource.HasKeyword(apKeyword, 0)) {
                    eResult = BSContainer::kStop;
                    rpFoundKeyword = apKeyword;
                }
            }
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x14041bd90
template <>
template <>
BSContainer::ForEachResult BSTArray<const BGSKeyword*, BSScrapArrayAllocator>::ForEach<KeywordFinder>(const KeywordFinder& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; item != last; ++item) {
        eResult = functor(*item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ForEach_lambda_a4994c7e

// @f4 0x14041be80
namespace ns_BSTArray_ForEach_lambda_e4761c29 {
struct Form;
struct FormResolver;

struct FormEntry
{
    Form* form;
    uintptr_t value;
};

void* ExtraLinkedRef_GetReferenceFromData(FormResolver* resolver, FormEntry* entry, bool resolve);

struct FormMatch
{
    bool* matched;
    Form* const* target;

    void Apply(const FormEntry& entry)
    {
        *matched = entry.form == *target;
    }
};

struct FormVisitor
{
    FormMatch* match;
    FormResolver* resolver;
    const bool* resolve;

    uint32_t Visit(FormEntry& entry)
    {
        ExtraLinkedRef_GetReferenceFromData(resolver, &entry, *resolve);
        FormMatch* predicate = match;
        predicate->Apply(entry);
        return *predicate->matched ? 1u : 0u;
    }
};

struct FormArray
{
    uint32_t capacityAndFlags;
    union
    {
        FormEntry inlineEntry;
        FormEntry* allocatedEntries;
    };
    uint32_t count;

    FormEntry* IteratorAt(uint32_t index)
    {
        if (!count)
            return 0;
        FormEntry* entries = capacityAndFlags & 0x80000000u ? &inlineEntry : allocatedEntries;
        return entries + index;
    }

    uint32_t BSTArray_ForEach_lambda_e4761c29(FormVisitor& visitor);
};

uint32_t FormArray::BSTArray_ForEach_lambda_e4761c29(FormVisitor& visitor)
{
    FormEntry* entry = IteratorAt(0);
    FormEntry* end = IteratorAt(count);
    uint32_t status = 1;
    for (; entry != end; ++entry)
    {
        status = visitor.Visit(*entry);
        if (status != 1)
            break;
    }
    return status;
}
}   // namespace ns_BSTArray_ForEach_lambda_e4761c29

// @f4 0x14041bf50
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_a7805508_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_a7805508_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508

// @f4 0x14041bfc0
namespace ns_BGSInventoryList_ForEach_lambda_a7805508 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_a7805508(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_a7805508(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_a7805508

// @f4 0x14041c010
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject : public TESForm {};
class BGSKeyword;
class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm*);
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    class Stack;
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BSScrapArrayAllocator;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* entry) : pEntry(entry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
    private:
        const T* pEntry;
    };

    const_iterator begin() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data));
    }
    const_iterator end() const {
        if (!size) return const_iterator(0);
        return const_iterator(static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTArray<unsigned int, BSScrapArrayAllocator> StackIndices;

// Capture names inferred from the stack visitor's keyword and inventory value checks.
struct lambda_aac15f3f0eb51315cf55832b00da3185 {
    const BGSInventoryItem& item;
    const BGSKeyword*& excludedKeyword;
    BGSKeywordForm*& keywordForm;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;
    unsigned int& stackIndex;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_aac15f3f(const BGSInventoryItem* item,
    const lambda_aac15f3f0eb51315cf55832b00da3185& functor);

struct lambda_aa46ac5a19399fc874b078246864fa45 {
    const BGSKeyword*& excludedKeyword;
    const BGSInventoryItem*& bestItem;
    int& bestValue;
    StackIndices& indices;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const {
        unsigned int stackIndex = 0;
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(item.pObject);
        lambda_aac15f3f0eb51315cf55832b00da3185 visit = {
            item, excludedKeyword, keywordForm, bestItem, bestValue, indices, stackIndex
        };
        BGSInventoryItem_ForEachStack_lambda_aac15f3f(&item, visit);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14041c010
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const {
    const_iterator item = begin();
    const_iterator last = end();
    for (; item != last; ++item) {
        if (functor(*item) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(const lambda_aa46ac5a19399fc874b078246864fa45&) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a

// @f4 0x14041c0d0
namespace ns_BGSInventoryList_ForEach_lambda_aa46ac5a {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_aa46ac5a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_aa46ac5a(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_aa46ac5a(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_aa46ac5a

// @f4 0x14041c120
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class ExtraDataList {
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

template <class T>
class BSTSmartPointer {
public:
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
    };
    const Stack* GetStackAt(uint32_t auiIndex) const;
};

class ScrapHeap;

class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;        // 00
    void* pBuffer;           // 08
    uint32_t uiBufferSize;   // 10
};

// The functor of the stack search: flags whether the stack at an index differs from the reference stack.
struct FindDifferentStackFunctor {
    BSContainer::ForEachResult operator()(const uint32_t& auiIndex) const {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(auiIndex);
        *pbDifferent = pStack && !pReference->spExtra->CompareListForUI(*pStack->spExtra);
        return *pbDifferent ? BSContainer::kContinue : BSContainer::kStop;
    }
    const BGSInventoryItem* pItem;             // 00
    bool* pbDifferent;                         // 08
    const BGSInventoryItem::Stack* pReference; // 10
};

class ScrapIndexArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    class iterator {
    public:
        explicit iterator(uint32_t* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        uint32_t& operator*() const { return *pItem; }
        uint32_t* pItem;
    };
    iterator begin() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer)); }
    iterator end() const { return iterator(size == 0 ? 0 : static_cast<uint32_t*>(pBuffer) + size); }

    BSContainer::ForEachResult BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(const FindDifferentStackFunctor& arFunctor) const;
};

BSContainer::ForEachResult ScrapIndexArray::BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45(const FindDifferentStackFunctor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        eResult = arFunctor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ForEach_lambda_ba60dd45

// @f4 0x14041c1e0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    int GetInventoryValue(bool abUseInstance) const;

    TESBoundObject* pObject;
    void* pStackData;
};

// The lambda in TESObjectREFR.cpp that adds up the value of the inventory.
class lambda_c68653e89c518e8054d2831584be46f5
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        riValue += arItem.GetInventoryValue(true);
        return BSContainer::Continue;
    }

    int& riValue;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x14041c1e0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_c68653e89c518e8054d2831584be46f5>(const lambda_c68653e89c518e8054d2831584be46f5& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8

// @f4 0x14041c260
namespace ns_BGSInventoryList_ForEach_lambda_c68653e8 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_c68653e8(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_c68653e8(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_c68653e8

// @f4 0x14041c3a0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038 {
struct Node
{
    uint8_t unk00[0x1a];
    uint8_t type;
};

struct Element
{
    Node* object;
    uint64_t unk08;
};

struct Settings
{
    uint8_t unk00[0xf8];
    uint64_t condition;
};

struct Context
{
    Settings* settings;
    int32_t* total;
};

struct Object
{
    Element* data;
    uint8_t unk08[8];
    uint32_t count;
};

int BGSInventoryItem_SumStackCounts(Element* element);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(Object* array, Context* context)
{
    Element* end = 0;
    Element* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Element* element = begin; element != end; ++element)
    {
        if (context->settings->condition != 0 || element->object->type != 0x38)
            *context->total += BGSInventoryItem_SumStackCounts(element);
    }
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038

// @f4 0x14041c430
namespace ns_BGSInventoryList_ForEach_lambda_dbe25038 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_dbe25038(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_dbe25038(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_dbe25038

// @f4 0x14041c480
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_u_int(Element* element, int flags);
extern int FindEquippedObjectFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_u_int(element, 0)) {
        return FindEquippedObjectFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010

// @f4 0x14041c510
namespace ns_BGSInventoryList_ForEach_lambda_e2729010 {
struct ReadWriteLock
{
    uint32_t writerThread;
    uint32_t state;
};

struct RegistryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
    void* allocator;
};

struct Registry
{
    RegistryArray active;
    RegistryArray pending;
    void* context;
    void* owner;
    uint64_t generation;
    RegistryArray records;
    ReadWriteLock recordsLock;
};

struct Visitor;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010(RegistryArray* records, Visitor* visitor);

struct ReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock* readLock)
    {
        lock = readLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void BGSInventoryList_ForEach_lambda_e2729010(Registry* registry, Visitor* visitor)
{
    ReadScope scope;
    scope.Enter(&registry->recordsLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e2729010(&registry->records, visitor);
    scope.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e2729010

// @f4 0x14041c560
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c {
struct Object
{
    uint8_t unk00[0x1a];
    uint8_t kind;
    uint8_t unk1b[0x28d];
    uint32_t flags;
    uint8_t unk2ac[0x34];
    void* target;
};

struct Object2
{
    Object* object;
    uint64_t unk08;
};

struct EntryArray
{
    Object2* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct Context
{
    void* unk00;
    void** unk08;
};

void TESObjectREFR_AttachEmbeddedWeapon(void* first, Object* object, void* third);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c(EntryArray* array, Context* context)
{
    Object2* end = 0;
    Object2* begin = 0;
    if (array->count != 0)
    {
        begin = array->data;
        end = begin + array->count;
    }
    for (Object2* entry = begin; entry != end; ++entry)
    {
        Object* object = entry->object;
        if (object->kind == 0x2b &&
            ((uint8_t)(object->flags >> 0x13) & 1) != 0 &&
            object->target != 0)
        {
            TESObjectREFR_AttachEmbeddedWeapon(context->unk00, object, *context->unk08);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c

// @f4 0x14041c5e0
namespace ns_BGSInventoryList_ForEach_lambda_e4ebf25c {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e4ebf25c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_e4ebf25c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e4ebf25c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e4ebf25c

// @f4 0x14041c630
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_e6747353_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_e6747353_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353

// @f4 0x14041c6a0
namespace ns_BGSInventoryList_ForEach_lambda_e6747353 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e6747353(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_e6747353(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e6747353(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e6747353

// @f4 0x14041c6f0
namespace ns_BSTArray_ForEach_AddCalcedObjectToInventoryFunctor {
struct Elem88 {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

int32_t AddCalcedObjectToInventoryFunctor_operator_call(void* visitor, const Elem88* elem);

struct ElemArray {  // src: reasoned
    uint64_t unk00;
    Elem88* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t count;

    int32_t BSTArray_ForEach_AddCalcedObjectToInventoryFunctor(void* visitor) const;  // src: reasoned
};

int32_t ElemArray::BSTArray_ForEach_AddCalcedObjectToInventoryFunctor(void* visitor) const {
    const Elem88* last = nullptr;
    const Elem88* it = nullptr;
    if (count != 0) {
        it = data;
        last = it + count;
    }
    int32_t res = 1;
    for (; it != last; ++it) {
        res = AddCalcedObjectToInventoryFunctor_operator_call(visitor, it);
        if (res != 1) {
            break;
        }
    }
    return res;
}
}   // namespace ns_BSTArray_ForEach_AddCalcedObjectToInventoryFunctor

// @f4 0x14041c760
namespace ns_BSTArray_ForEach_TESObjectREFR_AddOutfitFunctor {
struct Item;
struct Context;

uint32_t TESObjectREFR_AddOutfitFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_TESObjectREFR_AddOutfitFunctor(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESObjectREFR_AddOutfitFunctor_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESObjectREFR_AddOutfitFunctor

// @f4 0x14041c7d0
namespace ns_BSTArray_ForEach_CollectUsedUniqueIDsVisitor {
// One 0x10-byte element of the array.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x10];
};

// The array: the data pointer at +0x00 and the count at +0x10.
// src: reasoned name
struct ElementArray {
    Element* m_pData;      // +0x00
    uint8_t m_pad08[0x08]; // +0x08
    uint32_t m_uiCount;    // +0x10
};

// Applies the visitor to one element.  src: reasoned name
extern "C" void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(Element* pElement, void* pArg);

// Visits every element and returns true.  src: reasoned name
int32_t BSTArray_ForEach_CollectUsedUniqueIDsVisitor(ElementArray* pArray, void* pArg)
{
    Element* pEnd = NULL;
    Element* pBegin = NULL;

    if (pArray->m_uiCount != 0)
        pBegin = pArray->m_pData;
    if (pArray->m_uiCount != 0)
        pEnd = pArray->m_pData + pArray->m_uiCount;

    for (Element* p = pBegin; p != pEnd; ++p)
        BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(p, pArg);

    return true;
}
}   // namespace ns_BSTArray_ForEach_CollectUsedUniqueIDsVisitor

// @f4 0x14041c8c0
namespace ns_BSTArray_ForEach_CopyToListFunctor {
// One entry of the list.
struct Entry {
    uint64_t storage[2];
};

struct Collector;
bool BGSInventoryItem_IsEquipped_u_int(Entry* entry, uint32_t flags);
void BGSInventoryList_AddItem_BGSInventoryItem(Collector* collector, Entry* entry);

// What decides which entries are collected, and where they go.
struct CollectRequest {
    bool includeAll;
    Collector* collector;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* begin()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data);
        }
        return result;
    }
    Entry* end()
    {
        Entry* result = 0;
        if (size) {
            result = static_cast<Entry*>(data) + size;
        }
        return result;
    }

    uint32_t BSTArray_ForEach_CopyToListFunctor(CollectRequest* request);
};

// Gives the collector every entry, or only those BGSInventoryItem_IsEquipped_u_int rejects when not all are asked for.
uint32_t EntryArray::BSTArray_ForEach_CopyToListFunctor(CollectRequest* request)
{
    Entry* entry = begin();
    Entry* last = end();
    for (; entry != last; ++entry) {
        if (request->includeAll || !BGSInventoryItem_IsEquipped_u_int(entry, 0)) {
            BGSInventoryList_AddItem_BGSInventoryItem(request->collector, entry);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_CopyToListFunctor

// @f4 0x14041c930
namespace ns_BGSInventoryList_ForEach_CopyToListFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_CopyToListFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_CopyToListFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_CopyToListFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_CopyToListFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_CopyToListFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_CopyToListFunctor

// @f4 0x14041c980
namespace ns_BSTArray_ForEach_CountInventoryFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class TBO_InstanceData;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESFormLayout
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, extra data at 0x18, count at 0x20, flags at 0x24)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int uiRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
        unsigned int iCount;
        unsigned short usFlags;
    };

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// Counts the items of an inventory (only playable or only equipped ones if asked).  src: PC_PDB_2019 (CountInventoryFunctor, 16 bytes)
class CountInventoryFunctor
{
public:
    bool IsPlayable(TESBoundObject* apObject, const TBO_InstanceData* apInstanceData);

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        if ((!bOnlyCountPlayable || IsPlayable(pObject, arStack.spExtra->GetInstanceData())) && (!bOnlyCountEquipped || (arStack.usFlags & 7)))
            uiCount += arStack.iCount < 1 ? 1 : arStack.iCount;
        return BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (reinterpret_cast<const TESFormLayout*>(arItem.pObject)->cFormType != 0x38)
        {
            pObject = arItem.pObject;
            arItem.ForEachStack(*this);
            pObject = 0;
        }
        return BSContainer::Continue;
    }

    TESBoundObject* pObject;
    unsigned int uiCount;
    bool bOnlyCountPlayable;
    bool bOnlyCountEquipped;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x14041c980
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<CountInventoryFunctor>(CountInventoryFunctor& functor) const;
}   // namespace ns_BSTArray_ForEach_CountInventoryFunctor

// @f4 0x14041ca50
namespace ns_BGSInventoryList_ForEach_CountInventoryFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_CountInventoryFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_CountInventoryFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_CountInventoryFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_CountInventoryFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_CountInventoryFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_CountInventoryFunctor

// @f4 0x14041caa0
namespace ns_BSTArray_ForEach_FindFormIDFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindFormIDFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(struct FindFormIDFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an item by form id, in the items or in their extra data.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct FindFormIDFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (item.object->formID == formID) {
            found = true;
        } else if (!objectsOnly) {
            item.ForEachExtraList(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t formID;
    bool objectsOnly;  // src: reasoned (+0x4)
    bool found;        // src: reasoned (+0x5)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindFormIDFunctor>(FindFormIDFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindFormIDFunctor

// @f4 0x14041cb40
namespace ns_BGSInventoryList_ForEach_FindFormIDFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindFormIDFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindFormIDFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindFormIDFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_FindFormIDFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindFormIDFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_FindFormIDFunctor

// @f4 0x14041cb90
namespace ns_BSTArray_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        bool IsEquippedInSlot(unsigned int auiSlot) const { return (usFlags & (1 << auiSlot)) != 0; }

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint16_t usFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    unsigned int GetExtraLevelItemFormID() const;
};

class TESObjectREFR {
public:
    // src: PC_PDB_2019 (class and field names)
    class FindLeveledItemObjectFunctor {
    public:
        BSContainer::ForEachResult VisitStack(const BGSInventoryItem::Stack& arStack)
        {
            if (arStack.pExtra->GetExtraLevelItemFormID() == iLevItemFormID) {
                pFoundObj = pCurrentItem->pObject;
                uiCount = arStack.uiCount;
                return BSContainer::Stop;
            }
            ++uiStackID;
            pFoundObj = nullptr;
            uiCount = 0;
            return BSContainer::Continue;
        }

        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
        {
            pCurrentItem = &arItem;
            uiStackID = 0;
            BSContainer::ForEachResult eStackResult = BSContainer::Continue;
            BGSInventoryItem::Stack* pStack = arItem.pStackData;
            while (eStackResult == BSContainer::Continue) {
                if (!pStack) {
                    break;
                }
                eStackResult = VisitStack(*pStack);
                pStack = pStack->pNextStack;
            }
            return pFoundObj ? BSContainer::Stop : BSContainer::Continue;
        }

        unsigned int iLevItemFormID;
        TESBoundObject* pFoundObj;
        const BGSInventoryItem* pCurrentItem;
        unsigned int uiStackID;
        unsigned int uiCount;
    };
};

// src: PC_PDB_2019 0x14041cb90
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(TESObjectREFR::FindLeveledItemObjectFunctor&) const;
}   // namespace ns_BSTArray_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor

// @f4 0x14041cc60
namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor {
void BSReadWriteLock_LockForRead(void* lock) throw();
void BSReadWriteLock_UnlockRead(void* lock) throw();
void BSTArray_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(void* sub, void* arg) throw();

struct AutoLock {  // src: reasoned
    void* lock;

    explicit AutoLock(void* l) throw() : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }

    ~AutoLock() throw() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct LockOwner {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t sub58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t lock78;

    void BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(void* arg);  // src: reasoned
};

void LockOwner::BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(void* arg) {
    AutoLock guard(&lock78);
    BSTArray_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(&sub58, arg);
}
}   // namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor

// @f4 0x14041ccb0
namespace ns_BSTArray_ForEach_FindOutfitFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(struct FindOutfitFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds an outfit item in the extra data of the items (of one object when one is given).  src: modding community
// (Buffout 4 PDB, name); layout src: reasoned
struct FindOutfitFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (!object || object == item.object) {
            item.ForEachExtraList(*this);
        }
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    TESForm* object;  // src: reasoned (+0x8)
    bool found;       // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindOutfitFunctor>(FindOutfitFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindOutfitFunctor

// @f4 0x14041cd40
namespace ns_BGSInventoryList_ForEach_FindOutfitFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_FindOutfitFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindOutfitFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindOutfitFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_FindOutfitFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_FindOutfitFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_FindOutfitFunctor

// @f4 0x14041cd90
namespace ns_BSTArray_ForEach_TESObjectREFR_FindRefFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;  // src: modding community (TESForm, +0x14)
};

// A reference.  src: RTTI
class TESObjectREFR {
public:
    struct FindRefFunctor;

    uint8_t pad000[0xe0];
    TESForm* baseObject;  // src: modding community (TESObjectREFR, +0xe0)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(TESObjectREFR::FindRefFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the inventory item of a reference's base object, and looks in its extra data.  src: modding community (Buffout
// 4 PDB, name); layout src: reasoned
struct TESObjectREFR::FindRefFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (item.object == ref->baseObject) {
            item.ForEachExtraList(*this);
            result = BSContainer::kStop;
        }
        return result;
    }

    TESObjectREFR* ref;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESObjectREFR_FindRefFunctor

// @f4 0x14041ce30
namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_TESObjectREFR_FindRefFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_TESObjectREFR_FindRefFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_TESObjectREFR_FindRefFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_TESObjectREFR_FindRefFunctor

// @f4 0x14041ce80
namespace ns_BSTArray_ForEach_FindTextDataFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachExtraList<FindTextDataFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachExtraList(struct FindTextDataFunctor& functor);

    TESForm* object;
    void* stacks;
};

// Finds the text data of an item in its extra data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct FindTextDataFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        item.ForEachExtraList(*this);
        return result;
    }

    uint8_t pad00[0x10];
    BSContainer::ForEachResult result;  // src: reasoned (+0x10)
};


// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindTextDataFunctor>(FindTextDataFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindTextDataFunctor

// @f4 0x14041cf00
namespace ns_BGSInventoryList_ForEach_FindTextDataFunctor {
struct InventoryStackVisitor;

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase size;
};

struct InventoryEventSource
{
    BSSpinLock sinkLock;
    HeapArray sinks;
    HeapArray pendingRegistrations;
    HeapArray pendingRemovals;
    uint8_t notifying;
};

struct ReadWriteLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct InventoryList
{
    InventoryEventSource inventoryEvents;
    HeapArray items;
    float cachedWeight;
    uint32_t ownerHandle;
    ReadWriteLock lock;

    void BGSInventoryList_ForEach_FindTextDataFunctor(InventoryStackVisitor* visitor);
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);
uint32_t BSTArray_ForEach_FindTextDataFunctor(HeapArray* items, InventoryStackVisitor* visitor);

struct InventoryReadScope
{
    ReadWriteLock* lock;

    void Enter(ReadWriteLock& inventoryLock)
    {
        lock = &inventoryLock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

static_assert(offsetof(InventoryList, items) == 0x58, "inventory items offset");
static_assert(offsetof(InventoryList, lock) == 0x78, "inventory lock offset");

void InventoryList::BGSInventoryList_ForEach_FindTextDataFunctor(InventoryStackVisitor* visitor)
{
    InventoryReadScope scope;
    scope.Enter(lock);
    BSTArray_ForEach_FindTextDataFunctor(&items, visitor);
    scope.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_FindTextDataFunctor

// @f4 0x14041cf50
namespace ns_BSTArray_ForEach_GetBestAmmoFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryScoringFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetBestAmmoFunctor(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryScoringFunctor_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestAmmoFunctor

// @f4 0x14041cfc0
namespace ns_BGSInventoryList_ForEach_GetBestAmmoFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestAmmoFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestAmmoFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestAmmoFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetBestAmmoFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestAmmoFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestAmmoFunctor

// @f4 0x14041d010
namespace ns_BSTArray_ForEach_GetBestArmorFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryScoringFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetBestArmorFunctor(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryScoringFunctor_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestArmorFunctor

// @f4 0x14041d080
namespace ns_BGSInventoryList_ForEach_GetBestArmorFunctor {
struct DispatchVisitor;

struct DispatchEntry;
struct DispatchEntries
{
    DispatchEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
};

struct DispatchList
{
    DispatchEntries storage;
    uint32_t count;
};

struct DispatchLock
{
    uint32_t writerThread;
    uint32_t lockState;
};

struct DispatchTable
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    DispatchList list;
    uint64_t unknown70;
    DispatchLock listLock;
};

void BSReadWriteLock_LockForRead(DispatchLock* lock);
void BSReadWriteLock_UnlockRead(DispatchLock* lock);
int BSTArray_ForEach_GetBestArmorFunctor(DispatchList* list, DispatchVisitor* visitor);

struct ReadGuard
{
    DispatchLock* lock;

    void Enter(DispatchLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void BGSInventoryList_ForEach_GetBestArmorFunctor(DispatchTable* table, DispatchVisitor* visitor)
{
    ReadGuard guard;
    guard.Enter(&table->listLock);
    BSTArray_ForEach_GetBestArmorFunctor(&table->list, visitor);
    guard.Leave();
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestArmorFunctor

// @f4 0x14041d0d0
namespace ns_BSTArray_ForEach_GetBestLightFunctor {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}  // namespace BSContainer

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0)
        {
            p = static_cast<T*>(data);
        }
        return p;
    }
    T* end() const
    {
        T* p = nullptr;
        if (size != 0)
        {
            p = static_cast<T*>(data) + size;
        }
        return p;
    }
};

struct TESBoundObject;  // src: PDB 1.10.155

// One entry of a BGSInventoryList's item array.  src: PDB 1.10.155
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    void* spStackData;  // BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>
};

// src: PDB 1.10.155
struct GetBestLightFunctor
{
};

// InventoryScoringFunctor::operator()  // src: PDB 1.10.155
BSContainer::ForEachResult InventoryScoringFunctor_operator_call(GetBestLightFunctor* functor, const BGSInventoryItem* item);

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<GetBestLightFunctor>  // src: PDB 1.10.155
BSContainer::ForEachResult BSTArray_ForEach_GetBestLightFunctor(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* inventoryArray,
                                        GetBestLightFunctor* functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem* it = inventoryArray->begin(), *itEnd = inventoryArray->end(); it != itEnd; ++it)
    {
        result = InventoryScoringFunctor_operator_call(functor, it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestLightFunctor

// @f4 0x14041d140
namespace ns_BGSInventoryList_ForEach_GetBestLightFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestLightFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestLightFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestLightFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetBestLightFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestLightFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestLightFunctor

// @f4 0x14041d190
namespace ns_BSTArray_ForEach_GetBestWeaponFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t InventoryScoringFunctor_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetBestWeaponFunctor(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = InventoryScoringFunctor_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetBestWeaponFunctor

// @f4 0x14041d200
namespace ns_BGSInventoryList_ForEach_GetBestWeaponFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetBestWeaponFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetBestWeaponFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetBestWeaponFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetBestWeaponFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetBestWeaponFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetBestWeaponFunctor

// @f4 0x14041d250
namespace ns_BSTArray_ForEach_GetKeywordItemCountFunctor {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t GetKeywordItemCountFunctor_operator_call_BGSInventoryItem(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_GetKeywordItemCountFunctor(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = GetKeywordItemCountFunctor_operator_call_BGSInventoryItem(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetKeywordItemCountFunctor

// @f4 0x14041d2c0
namespace ns_BGSInventoryList_ForEach_GetKeywordItemCountFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetKeywordItemCountFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetKeywordItemCountFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetKeywordItemCountFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetKeywordItemCountFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetKeywordItemCountFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetKeywordItemCountFunctor

// @f4 0x14041d310
namespace ns_BSTArray_ForEach_GetWornMaskVisitor {
struct Form;
struct InventoryStack;

typedef uint32_t (*GetSlotMask)(const Form* form);

struct Form
{
    const GetSlotMask* virtualMethods;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t type;

    uint32_t GetFilledSlots() const
    {
        const size_t getFilledSlotsIndex = 0x47;
        return virtualMethods[getFilledSlotsIndex](this);
    }
};

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    InventoryItem* At(uint32_t index) const
    {
        InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

bool BGSInventoryItem_IsEquipped_u_int(const InventoryItem* item, uint32_t stackIndex);

uint32_t BSTArray_ForEach_GetWornMaskVisitor(const InventoryItems* inventory, uint32_t* slotMask)
{
    const uint8_t light = 0x22;
    const uint8_t weapon = 0x2B;
    const uint8_t ammo = 0x2C;

    InventoryItem* item = inventory->At(0);
    InventoryItem* end = inventory->At(inventory->count);
    for (; item != end; ++item)
    {
        if (!item->form || !BGSInventoryItem_IsEquipped_u_int(item, 0))
            continue;

        Form* form = item->form;
        const uint32_t type = form->type;
        if (type != light && type - weapon > ammo - weapon)
            *slotMask |= form->GetFilledSlots();
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_GetWornMaskVisitor

// @f4 0x14041d3a0
namespace ns_BGSInventoryList_ForEach_GetWornMaskVisitor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_GetWornMaskVisitor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_GetWornMaskVisitor(void* items, void* argument) throw();

// Run BSTArray_ForEach_GetWornMaskVisitor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_GetWornMaskVisitor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_GetWornMaskVisitor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_GetWornMaskVisitor

// @f4 0x14041d3f0
namespace ns_BSTArray_ForEach_TESObjectREFR_HandleOutfitItemsFunctor {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    virtual uint32_t unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_TESObjectREFR_HandleOutfitItemsFunctor(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_TESObjectREFR_HandleOutfitItemsFunctor(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->unknown000(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESObjectREFR_HandleOutfitItemsFunctor

// @f4 0x14041d460
namespace ns_BSTArray_ForEach_HasAliasedObjectFunctor {
struct Entry {
    void* a;
    void* b;
};

struct EntryArray {
    Entry* entries;
    uint32_t capacity;
    uint32_t pad;
    uint32_t count;
};

bool BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(Entry* entry, uint32_t flag);

inline int VisitEntry(Entry* entry, bool* found) {
    int result = 1;
    if (BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(entry, 0x88)) {
        *found = true;
        result = 0;
    }
    return result;
}

int BSTArray_ForEach_HasAliasedObjectFunctor(EntryArray* array, bool* found) {
    Entry* it = array->count == 0 ? 0 : array->entries;
    Entry* end = array->count == 0 ? 0 : array->entries + array->count;
    int result = 1;
    for (; it != end; ++it) {
        result = VisitEntry(it, found);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HasAliasedObjectFunctor

// @f4 0x14041d500
namespace ns_BGSInventoryList_ForEach_HasAliasedObjectFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_HasAliasedObjectFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_HasAliasedObjectFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_HasAliasedObjectFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_HasAliasedObjectFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_HasAliasedObjectFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_HasAliasedObjectFunctor

// @f4 0x14041d550
namespace ns_BSTArray_ForEach_HasQuestObjectFunctor {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

class TESBoundObject;
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        uint8_t storage[0x10];
        Stack* nextStack;
        ExtraDataList* extra;
    };

    TESBoundObject* object;
    Stack* stackData;
};

class HasQuestObjectFunctor {
public:
    bool bFound;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        const BGSInventoryItem::Stack* stack = item.stackData;
        while (result == BSContainer::Continue && stack) {
            result = BSContainer::Continue;
            if (stack->extra->HasQuestObjectAlias()) {
                bFound = true;
                result = BSContainer::Stop;
            }
            stack = stack->nextStack;
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: PC_PDB_2019 0x14041d550
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(HasQuestObjectFunctor&) const;
}   // namespace ns_BSTArray_ForEach_HasQuestObjectFunctor

// @f4 0x14041d610
namespace ns_BGSInventoryList_ForEach_HasQuestObjectFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_HasQuestObjectFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_HasQuestObjectFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_HasQuestObjectFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_HasQuestObjectFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_HasQuestObjectFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_HasQuestObjectFunctor

// @f4 0x14041d660
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// src: RTTI
class TESAmmo : public TESBoundObject {
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kLIGH = 0x22,
    kWEAP = 0x2b,
    kAMMO = 0x2c
};

struct InitWornFunctor;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::ForEachStack<InitWornFunctor>  // src: modding community (Buffout 4 PDB)
    void ForEachStack(InitWornFunctor& functor);

    TESBoundObject* object;
    void* stacks;
};

// The parts an actor wears.  src: RTTI
class BipedAnim {
public:
    // BipedAnim::SetBipedAmmo  // src: modding community (Buffout 4 PDB)
    void SetBipedAmmo(TESAmmo* ammo);
};

// Sets up the worn items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct InitWornFunctor {
    // InitWornFunctor::ItemQualifies  // src: modding community (Buffout 4 PDB)
    bool ItemQualifies(BGSInventoryItem& item);

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (ItemQualifies(item)) {
            ammoSet = false;
            object = item.object;
            if (object) {
                switch (object->formType) {
                case kARMO:
                case kLIGH:
                case kWEAP:
                    formType = object->formType;
                    item.ForEachStack(*this);
                    break;
                case kAMMO:
                    (*biped)->SetBipedAmmo(static_cast<TESAmmo*>(object));
                    ammoSet = true;
                    break;
                }
            }
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BipedAnim** biped;        // src: reasoned (+0x8)
    uint8_t pad10[0x4];
    uint32_t formType;        // src: reasoned (+0x14)
    TESBoundObject* object;   // src: reasoned (+0x18)
    uint8_t pad20[0x1];
    bool ammoSet;             // src: reasoned (+0x21)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<InitWornFunctor>(InitWornFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor

// @f4 0x14041d710
namespace ns_BGSInventoryList_ForEach_InitWornFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_InitWornFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_InitWornFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_InitWornFunctor

// @f4 0x14041d760
namespace ns_BSTArray_ForEach_RemoveOutfitItemsFunctor {
struct Form;
struct InventoryStack;

struct InventoryItem
{
    Form* form;
    InventoryStack* stacks;
};

enum InventoryVisitResult : uint32_t
{
    ContinueTraversal = 1
};

struct InventoryVisitor
{
    virtual ~InventoryVisitor();
    virtual InventoryVisitResult Visit(const InventoryItem& item) = 0;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    const InventoryItem* At(uint32_t index) const
    {
        const InventoryItem* item = 0;
        if (count)
            item = entries + index;
        return item;
    }
};

InventoryVisitResult BSTArray_ForEach_RemoveOutfitItemsFunctor(const InventoryItems* inventory, InventoryVisitor* visitor)
{
    const InventoryItem* current = inventory->At(0);
    const InventoryItem* end = inventory->At(inventory->count);
    InventoryVisitResult result = ContinueTraversal;
    for (; current != end; ++current)
    {
        result = visitor->Visit(*current);
        if (result != ContinueTraversal)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_RemoveOutfitItemsFunctor

// @f4 0x14041d7d0
namespace ns_BGSInventoryList_ForEach_RemoveOutfitItemsFunctor {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_RemoveOutfitItemsFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_RemoveOutfitItemsFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_RemoveOutfitItemsFunctor on the items under the read lock.
void Collection::BGSInventoryList_ForEach_RemoveOutfitItemsFunctor(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_RemoveOutfitItemsFunctor(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_RemoveOutfitItemsFunctor

// @f4 0x14041da80
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor {
struct InventoryVisitor;

struct Inventory
{
    virtual ~Inventory();
    long referenceCount;
};

struct InventoryReference
{
    Inventory* inventory;

    InventoryReference() : inventory(0) {}

    void Release()
    {
        Inventory* value = inventory;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
        {
            delete value;
        }
    }
};

struct InventoryProvider
{
    virtual ~InventoryProvider();
    virtual void* GetOwner();
    virtual void* GetContext();
    virtual bool HasInventory();
    virtual bool GetInventory(InventoryReference& inventory);

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor(InventoryVisitor* visitor);
};

void BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor(Inventory* inventory, InventoryVisitor* visitor);

void InventoryProvider::IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor(InventoryVisitor* visitor)
{
    InventoryReference inventory;
    if (GetInventory(inventory))
    {
        BSAnimationGraphManager_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor(inventory.inventory, visitor);
    }
    inventory.Release();
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_RagdollSystemUtils_SetUnlockedBoneConstraintsEnabledFunctor

// @f4 0x14041dad0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_3884ac29_lambda_f047127a

// @f4 0x14041dba0
namespace ns_BipedAnim_ForEachBipedObject_lambda_5e79b155 {
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer {
public:
    T* pPtr;
};
template <class TObject>
class NiPointer
{
public:
    NiPointer(TObject& object) : m_pObject(&object) { m_pObject = Acquire(object); }
    static TObject* Acquire(TObject& object)
    {
        object.IncRefCount();
        return &object;
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
private:
    TObject* m_pObject;
};

class TESForm;
class NiTimeController;
class NiExtraDataContainer;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() { return m_pkParent; }
    const NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;

};

class NiNode : public NiAVObject
{
};

class TBO_InstanceData;
class WeaponAnimationGraphManagerHolder;
class ModelReferenceEffect;
class BGSObjectInstanceExtra;
class TESObjectARMA;
class TESModel;
class BGSTextureSet;

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

namespace BSModelDB
{
    class HandleList;

    class HandleListHead
    {
    public:
        HandleList* pHead;
    };
}

struct BIPOBJECT
{
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

typedef NiPointer<NiAVObject> ParentBonePointer;

struct ObjectPage
{
    ParentBonePointer entries[32];
    ObjectPage* next;
};

struct ObjectIterator
{
    ParentBonePointer* position;
    ObjectPage* page;

};

struct ParentBoneArena
{
    class ScrapHeap* allocator;
    ObjectPage* firstPage;
    ObjectPage** tailLink;
    ObjectPage* lastPage;
    ObjectPage* freePages;
    ParentBonePointer* end;
    ParentBonePointer* begin;
    uint32_t size;

    ParentBonePointer* EndPosition() const
    {
        ParentBonePointer* position = end;
        if (lastPage && position >= lastPage->entries + 32 && lastPage->next)
            position = lastPage->next->entries;
        return position;
    }

};

void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(ParentBoneArena* arena);

struct CullBoneHelperVisit {
    ParentBoneArena& parentBones;
};

class TESObjectREFR;
class BipedAnim : public BSIntrusiveRefCounted {
public:
    void ForEachBipedObject(const CullBoneHelperVisit& visitor) const;
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hActorRef;
};

void BipedAnim::ForEachBipedObject(const CullBoneHelperVisit& visitor) const
{
    for (unsigned int i = 0; i < 44; ++i)
    {
        const BIPOBJECT& slot = object[i];
        if (slot.spPartClone.getPtr() && slot.spPartClone->GetParent())
        {
            NiAVObject* parent = slot.spPartClone->GetParent();
            parent->IncRefCount();
            ParentBoneArena& parents = visitor.parentBones;
            int foundIndex = -1;
            int index = 0;
            ObjectIterator front;
            ObjectIterator back;
            const ObjectIterator* first;
            if (parents.begin == parents.end)
            {
                back.position = parents.EndPosition();
                back.page = 0;
                first = &back;
            }
            else
            {
                ObjectPage* page = parents.firstPage;
                front.position = page ? parents.begin : 0;
                front.page = page;
                first = &front;
            }
            ParentBonePointer* position = first->position;
            ObjectPage* page = first->page;
            ParentBonePointer* limit = parents.EndPosition();
            while (position != limit)
            {
                if (position->getPtr() == parent)
                {
                    foundIndex = index;
                    break;
                }
                ParentBonePointer* pageEnd = page->entries + 32;
                ++position;
                ++index;
                if (position >= pageEnd)
                {
                    page = page->next;
                    if (page)
                        position = page->entries;
                }
            }
            if (foundIndex == -1)
            {
                void* storage = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(&parents);
                if (storage)
                    new (storage) NiPointer<NiAVObject>(*parent);
            }
            parent->DecRefCount();
        }
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_5e79b155

// @f4 0x14041dcf0
namespace ns_NiNode_ForEachChild_lambda_c3ffef73 {
struct Condition;

struct ConditionSet {
    uint8_t conditionState[0x128];
    Condition** entries;
    uint16_t capacity;
    uint16_t count;
};

struct ConditionVisit {
    bool* matched;
    const uint8_t* mode;
};

extern bool DoAttachedModsHavePhysicsRec(Condition* condition, uint8_t mode);

uint32_t NiNode_ForEachChild_lambda_c3ffef73(const ConditionSet* conditions, const ConditionVisit* visit) {
    uint32_t index = 0;
    uint32_t status = 1;
    do {
        if (index >= conditions->count)
            break;
        Condition* condition = conditions->entries[index];
        if (condition) {
            *visit->matched = DoAttachedModsHavePhysicsRec(condition, *visit->mode);
            status = *visit->matched ? 0 : 1;
        }
        ++index;
    } while (status == 1);
    return status;
}
}   // namespace ns_NiNode_ForEachChild_lambda_c3ffef73

// @f4 0x14041dd70
namespace ns_NiNode_ForEachChild_lambda_a0a352cc {
// Walks a node's children, forwarding a matching body-part node to the task
// queue and refreshing the actor's AI process with the remaining node tree.
// src: PC_PDB_2019 0x14041dd70

class NiAVObject;
class NiNode;
class AIProcess;
class BGSBodyPartData;
class Actor;
class TaskQueueInterface;

extern void* FixedStrings_strLimbNodeName;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class NiAVObject {
public:
    virtual void* FirstVirtual() = 0;
    virtual void* SecondVirtual() = 0;
    virtual void* ThirdVirtual() = 0;
    virtual void* FourthVirtual() = 0;
    virtual void* GetMatchingNode() = 0;

    void* m_unused;
    void* m_typeTag;
};

class NiNode {
public:
    char m_padding[0x128];
    NiAVObject** m_children;
    char m_padding2[2];
    uint16_t m_childCount;
};

class BGSBodyPartData {};
class AIProcess {};

class Actor {
public:
    char m_padding[0x300];
    AIProcess* m_process;
};

class TaskQueueInterface {};

void TaskQueueInterface_QueueNodeDetach(TaskQueueInterface* queue, NiAVObject* node);
BGSBodyPartData* Actor_GetBodyPartData(Actor* actor);
void AIProcess_StoreNodes(AIProcess* process, NiNode* node, BGSBodyPartData* parts);

struct Functor {
    Actor** m_actor;
    NiNode** m_node;
};

int NiNode_ForEachChild_lambda_a0a352cc(const NiNode* node, const Functor& functor) {
    int result = 1;
    unsigned int i = 0;
    while (result == 1) {
        unsigned int count = node->m_childCount;
        if (i >= count)
            break;
        NiAVObject* child = node->m_children[i];
        if (child) {
            if (child->GetMatchingNode() && child->m_typeTag == FixedStrings_strLimbNodeName) {
                TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, child);
                Actor* actor = *functor.m_actor;
                if (actor) {
                    AIProcess* process = actor->m_process;
                    if (process) {
                        AIProcess_StoreNodes(process, *functor.m_node, Actor_GetBodyPartData(actor));
                    }
                }
                result = 0;
            } else {
                result = 1;
            }
        }
        ++i;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_a0a352cc

// @f4 0x14041de40
namespace ns_NiNode_ForEachChild_lambda_cbf364f3 {
struct Node {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void* unk40() = 0;
};

struct Info {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t flags;
    uint8_t byteValue;
};

struct BigObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    void* expected2e0;
};

struct Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    Node** nodes;
    uint16_t unk130;
    uint16_t count;
};

struct Context {
    uint8_t* value;
    BigObject** target;
    void* lookupContext;
    BigObject** flagTarget;
};

extern char BSConnectPoint_ChildOrigin_TagS;
extern void* TaskQueueInterface_pInstance;

Info* NiObjectNET_GetExtraData(Node* node, const char* name);
void* BGSObjectInstanceExtra_GetModFromID(uint32_t flags, const uint8_t* data, uint8_t value);
void* TESObjectREFR_GetHandle(void* context, uint64_t* out);
void TaskQueueInterface_QueueBiped3DDetach(void* manager, void* item, Node* node, bool flag);

int NiNode_ForEachChild_lambda_cbf364f3(Self* self, Context* context)
{
    int result = 1;
    uint32_t index = 0;
    for (; result == 1; ++index)
    {
        if (index >= self->count)
            break;
        Node* node = self->nodes[index];
        if (node == 0)
            continue;
        result = 1;
        if (node->unk40() == 0)
            continue;
        Info* info = NiObjectNET_GetExtraData(node, &BSConnectPoint_ChildOrigin_TagS);
        if (info == 0)
            continue;
        uint32_t flags = info->flags;
        if (flags == 0)
            continue;
        uint8_t* valuePtr = context->value;
        uint8_t value = *valuePtr;
        if (value != 0xff && info->byteValue != value)
            continue;
        void* found = BGSObjectInstanceExtra_GetModFromID(flags, valuePtr, value);
        if (found != context->target[0]->expected2e0)
            continue;
        void* manager = TaskQueueInterface_pInstance;
        uint64_t scratch;
        void* item = TESObjectREFR_GetHandle(context->lookupContext, &scratch);
        TaskQueueInterface_QueueBiped3DDetach(manager, item, node, true);
        context->flagTarget[0]->flags108 &= 0xffffffffbfffffffULL;
        result = 0;
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_cbf364f3

// @f4 0x14041df40
namespace ns_NiNode_ForEachChild_lambda_d3abe230 {
typedef uint64_t code_t(...);

void BSGeometrySegmentData_EnableAllSegments(void*);

static bool HasNext(void* node, uint32_t index)
{
    return index < *(uint16_t*)((uint8_t*)node + 0x132) && node != 0;
}

int NiNode_ForEachChild_lambda_d3abe230(void* node)
{
    uint32_t i = 0;
    while (HasNext(node, i))
    {
        void** children = *(void***)((uint8_t*)node + 0x128);
        void* child = children[i];
        if (child != 0)
        {
            void* step = (void*)((code_t**)*(void**)child)[8](child);
            if (step != 0)
            {
                uint64_t result = ((code_t**)*(void**)step)[0x1d8 / 8](step);
                if (result != 0)
                {
                    BSGeometrySegmentData_EnableAllSegments((void*)result);
                }
            }
        }
        ++i;
    }
    return 1;
}
}   // namespace ns_NiNode_ForEachChild_lambda_d3abe230

// @f4 0x14041dfb0
namespace ns_TESContainer_ForEachContainerObject_lambda_9301049b {
// Walks a list of entries in order: each entry present becomes the target's current object (with its count, at
// least 1, passed to the target's helper when it has one) and is handed to the context's step. The walk ends
// early when a step answers other than 1; returns the last answer, or 1.

typedef unsigned int uint32_t;

class Object;
class Context;

struct Entry
{
    uint32_t count;
    Object* object;
};

struct Helper
{
    unsigned char unknown000[0x20];
    uint32_t count;
};

struct Target
{
    void SetCurrent(Object* object, uint32_t count)
    {
        current = object;
        if (helper)
            helper->count = count < 1 ? 1 : count;
    }

    Object* current;
    Helper* helper;
};

uint32_t GetKeywordItemCountFunctor_operator_call_BGSInventoryItem(Context* context, Target* target);  // one step

struct StepArguments
{
    uint32_t Visit(Entry* entry) const
    {
        uint32_t result = 1;
        if (entry)
        {
            target->SetCurrent(entry->object, entry->count);
            result = GetKeywordItemCountFunctor_operator_call_BGSInventoryItem(context, target);
        }
        return result;
    }

    Target* target;
    Context* context;
};


class EntryList
{
public:
    uint32_t TESContainer_ForEachContainerObject_lambda_9301049b(const StepArguments& arguments);

    unsigned char unknown000[8];
    Entry** entries;
    uint32_t count;
};

uint32_t EntryList::TESContainer_ForEachContainerObject_lambda_9301049b(const StepArguments& arguments)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < count; ++index)
    {
        result = arguments.Visit(entries[index]);
        if (result != 1)
            index = count;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9301049b

// @f4 0x14041e040
namespace ns_TESContainer_ForEachContainerObject_lambda_12f4dc6f {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct ContainerObject
{
    uint32_t count;
    uint32_t pad04;
    TESBoundObject* obj;
};

struct InventoryStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
};

class BGSInventoryItem
{
public:
    TESBoundObject* object;
    InventoryStack* stackData;

    uint32_t SumStackCounts() const;
};

struct RefTarget
{
    uint64_t unk00[31];
    void* fieldF8;
};

struct CountOwner
{
    RefTarget* ref;
    uint32_t* total;
};

struct ContainerVisitor
{
    BGSInventoryItem* item;
    CountOwner* owner;

    BSContainer::ForEachResult operator()(ContainerObject* entry) const
    {
        uint32_t count = entry->count;
        BGSInventoryItem* localItem = item;
        localItem->object = entry->obj;
        if (localItem->stackData)
        {
            localItem->stackData->count = count < 1 ? 1 : count;
        }
        CountOwner* localOwner = owner;
        BGSInventoryItem* itemArg = item;
        if (localOwner->ref->fieldF8 || itemArg->object->formType != 0x38)
        {
            *localOwner->total += itemArg->SumStackCounts();
        }
        return BSContainer::kContinue;
    }
};

class TESContainer
{
public:
    uint64_t baseFormComponent;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult ForEachContainerObject(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x14041e040
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerVisitor& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* entry = pContainerObjectsA[i];
        if (entry)
        {
            if (arFunc(entry) == BSContainer::kAbort)
            {
                return BSContainer::kAbort;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_12f4dc6f

// @f4 0x14041e0f0
namespace ns_TESContainer_ForEachContainerObject_lambda_1ebd4f6f {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

struct StackNode
{
	unsigned char pad[0x20];
	unsigned int value;
};

struct BGSInventoryItem;

struct CountInventoryFunctor
{
	void* current;
};

struct BGSInventoryItem
{
	void* form;
	StackNode* stack;

	BSContainer::ForEachResult ForEachStack(CountInventoryFunctor& functor);
};

struct Form
{
	unsigned char pad[0x1a];
	unsigned char formType;
};

struct Entry
{
	unsigned int count;
	unsigned int pad;
	void* form;
};

struct Closure
{
	BGSInventoryItem* item;
	CountInventoryFunctor* functor;
};

struct Container
{
	unsigned char pad[8];
	Entry** entries;
	unsigned int count;
};

BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_1ebd4f6f(Container* self, Closure* closure)
{
	for (unsigned int i = 0; i < self->count; ++i)
	{
		Entry* entry = self->entries[i];
		if (!entry)
			continue;

		BGSInventoryItem* item = closure->item;
		CountInventoryFunctor* functor = closure->functor;
		unsigned int amount = entry->count;
		item->form = entry->form;
		if (item->stack)
		{
			if (amount < 1u)
				amount = 1u;
			item->stack->value = amount;
		}

		item = closure->item;
		functor = closure->functor;
		if (((Form*)item->form)->formType != 0x38)
		{
			functor->current = item->form;
			item->ForEachStack(*functor);
			functor->current = 0;
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_1ebd4f6f

// @f4 0x14041e1a0
namespace ns_TESContainer_ForEachContainerObject_lambda_31b7cbe8 {
// src: PC_PDB_2019 0x14041e1a0 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and runs FindFormIDFunctor on it; the walk stops once found.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    char unk00[0x14];
    uint32_t formID;   // 14
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

class FindFormIDFunctor;

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunc) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: PC_PDB_2019 (FindFormIDFunctor)
class FindFormIDFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject->formID == uiFormID)
            bFound = true;
        else if (!bSkipExtraLists)
            arItem.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t uiFormID;       // 00
    bool bSkipExtraLists;    // 04
    bool bFound;             // 05
};

// The lambda of the caller: captures the temporary item and the functor by reference.  Reasoned name.
struct ForEachContainerObjectFindFormID
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            eResult = rFunctor(rItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    FindFormIDFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectFindFormID>(const ForEachContainerObjectFindFormID&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_31b7cbe8

// @f4 0x14041e260
namespace ns_TESContainer_ForEachContainerObject_lambda_3b7d2ebb {
extern "C" void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
    uint32_t unk14;
};

struct Node {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct List {
    void* head;
    void* unk08;
};

struct Item {
    uint8_t unk00[0x20];
    uint32_t unk20;
};

extern "C" uint32_t TESContainer_ForEachContainerObject_lambda_3b7d2ebb(Cls* self, List* list)
{
    uint32_t ebx = 0;
    uint32_t ebp = 1;
    if (self->count > ebx) {
        do {
            Node* node = static_cast<Node*>(self->data[ebx]);
            if (node != nullptr) {
                void* rcx = list->head;
                uint32_t edx = node->unk00;
                void* rax = node->unk08;
                void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 8);
                *reinterpret_cast<void**>(rcx) = rax;
                if (r8 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    reinterpret_cast<Item*>(r8)->unk20 = edx;
                }
                BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(list->head, list->unk08);
            }
            ++ebx;
        } while (ebx < self->count);
        return ebp;
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3b7d2ebb

// @f4 0x14041e2f0
namespace ns_TESContainer_ForEachContainerObject_lambda_63fc9b83 {
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

struct ContainerObject
{
    uint32_t count;
    uint32_t pad04;
    void* item;
};

struct BGSInventoryStack
{
    uint8_t unk00[0x20];
    uint32_t count;
};

struct BGSInventoryItem
{
    void* object;
    BGSInventoryStack* stackData;
};

struct TESBoundObject
{
    uint8_t unk00[0xe0];
    void* form;
};

struct FindRefFunctor
{
    TESBoundObject* ref;
};

BSContainer::ForEachResult BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(BGSInventoryItem* item, FindRefFunctor* functor);

struct Lambda_63fc9b834b1d800de286947d5b4937f8
{
    BGSInventoryItem* item;
    FindRefFunctor* functor;

    BSContainer::ForEachResult operator()(ContainerObject* entry) const
    {
        BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
        if (entry)
        {
            uint32_t count = entry->count;
            BGSInventoryItem* curItem = item;
            curItem->object = entry->item;
            BGSInventoryStack* stack = curItem->stackData;
            if (stack)
            {
                if (count < 1)
                {
                    count = 1;
                }
                stack->count = count;
            }
            result = BSContainer::FOR_EACH_CONTINUE;
            if (item->object == functor->ref->form)
            {
                BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor(item, functor);
                result = BSContainer::FOR_EACH_STOP;
            }
        }
        return result;
    }
};

class TESContainer
{
public:
    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_63fc9b83(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc);
};

// src: PC_PDB_2019 0x14041e2f0
BSContainer::ForEachResult TESContainer::TESContainer_ForEachContainerObject_lambda_63fc9b83(Lambda_63fc9b834b1d800de286947d5b4937f8 const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::FOR_EACH_CONTINUE;
    for (uint32_t index = 0; index < uiNumContainerObjects; ++index)
    {
        result = arFunc(pContainerObjectsA[index]);
        if (result != BSContainer::FOR_EACH_CONTINUE)
        {
            index = uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_63fc9b83

// @f4 0x14041e3a0
namespace ns_TESContainer_ForEachContainerObject_lambda_674b5da7 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

enum EXTRA_DATA_TYPE
{
    EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY = 0x88,
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// The lambda of TESObjectREFR::HasAliasedObject: stops at the first item that is in a quest alias.
struct HasAliasedObjectFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        bool& rbResult = rbAliased;
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.HasExtra(EXTRA_DATA_TYPE_ALIAS_INSTANCE_ARRAY))
        {
            rbResult = true;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    bool& rbAliased;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_674b5da7f809830817d51aab7b5088d5
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = Functor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const HasAliasedObjectFunctor Functor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x14041e3a0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_674b5da7f809830817d51aab7b5088d5>(const lambda_674b5da7f809830817d51aab7b5088d5& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_674b5da7

// @f4 0x14041e450
namespace ns_TESContainer_ForEachContainerObject_lambda_6f174649 {
struct Form
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual uint32_t unk238();

    uint64_t field08;
    uint64_t field10;
    uint16_t field18;
    uint8_t kind;
};

struct Weight
{
    uint64_t unk00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint32_t unk20;
};

struct ContainerObject
{
    uint32_t count;
    uint32_t unk04;
    Form* form;
};

struct Capture
{
    Form* form;
    Weight* weight;
};

struct ArFunc
{
    Capture* capture;
    uint32_t* flags;
};

struct Container
{
    void* unk00;
    ContainerObject** objects;
    uint32_t count;
    uint32_t unk14;
};

bool BGSInventoryItem_IsEquipped_u_int(const void* object, uint32_t index);

// src: PC_PDB_2019 0x14041e450
uint32_t TESContainer_ForEachContainerObject_lambda_6f174649(Container* container, ArFunc* arFunc)
{
    uint32_t index = 0;

    for (; index < container->count; ++index)
    {
        ContainerObject* object = container->objects[index];
        if (object == 0)
            continue;

        uint32_t objectCount = object->count;
        Capture* captureForStore = arFunc->capture;
        Form* form = object->form;
        captureForStore->form = form;

        Weight* weight = captureForStore->weight;
        if (weight != 0)
        {
            if (objectCount < 1u)
                objectCount = 1u;
            weight->unk20 = objectCount;
        }

        Capture* capture = arFunc->capture;
        uint32_t* flags = arFunc->flags;
        if (capture->form == 0)
            continue;

        if (!BGSInventoryItem_IsEquipped_u_int(capture, 0))
            continue;

        Form* currentForm = capture->form;
        uint32_t kind = currentForm->kind;
        if (kind == 0x22)
            continue;

        uint32_t code = kind - 0x2b;
        if (code <= 1u)
            continue;

        *flags |= currentForm->unk238();
    }

    return 1u;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_6f174649

// @f4 0x14041e520
namespace ns_TESContainer_ForEachContainerObject_lambda_78193e8b {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESBoundObject {};
class ExtraDataList;

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned int uiUnknown0;   // meaning unknown
        unsigned int uiUnknown4;   // meaning unknown
        unsigned int uiUnknown8;   // meaning unknown
        unsigned int uiUnknownC;   // meaning unknown
        unsigned int uiUnknown10;  // meaning unknown
        unsigned int uiUnknown14;  // meaning unknown
        unsigned int uiUnknown18;  // meaning unknown
        unsigned int uiUnknown1C;  // meaning unknown
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    Stack* pStackData;

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunc) const;
};

// Layout guessed from the one use site.
class FindOutfitFunctor {
public:
    void* pUnknown0;               // meaning unknown
    TESBoundObject* pFilterObject;  // guess
    bool bFound;                    // guess

    BSContainer::ForEachResult operator()(const BGSInventoryItem& current)
    {
        if (!pFilterObject || pFilterObject == current.pObject)
            current.ForEachExtraList(*this);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class ContainerObject {
public:
    unsigned int uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;

    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

struct lambda_78193e8b5be37364e6f477ea2835835e {
    BGSInventoryItem& item;
    FindOutfitFunctor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (entry) {
            unsigned int count = entry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = entry->pObject;
            if (current.pStackData)
                current.pStackData->uiCount = count < 1 ? 1 : count;
            result = functor(item);
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14041e520
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_78193e8b5be37364e6f477ea2835835e&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_78193e8b

// @f4 0x14041e5d0
namespace ns_TESContainer_ForEachContainerObject_lambda_7c1f6f0a {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_7c1f6f0a(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_7c1f6f0a

// @f4 0x14041e660
namespace ns_TESContainer_ForEachContainerObject_lambda_94c0e5ce {
bool ExtraDataList_HasQuestObjectAlias(void* item);

// A list node; the head node also carries a use count.
struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
    void* item;                 // 0x18
    uint32_t useCount;          // 0x20
};

struct Context
{
    uint64_t value;
    Node* list;       // 0x08
};

struct Entry
{
    uint32_t useCount;
    uint64_t value;             // 0x08
};

// Stores an entry into the context, then looks for a list item that passes ExtraDataList_HasQuestObjectAlias.
struct Visitor
{
    Context* context;
    bool* found;                // 0x08

    int operator()(Entry* entry)
    {
        Context* target = context;
        uint32_t useCount = entry->useCount;
        target->value = entry->value;
        if (Node* head = target->list)
            head->useCount = useCount < 1 ? 1 : useCount;
        bool* result = found;
        int status = 1;
        for (Node* node = context->list; status == 1 && node; node = node->next)
        {
            status = 1;
            if (ExtraDataList_HasQuestObjectAlias(node->item))
            {
                *result = true;
                status = 0;
            }
        }
        return *result == false;
    }
};

struct EntryArray
{
    void* allocator;
    Entry** entries;  // 0x08
    uint32_t count;             // 0x10
};

// Visits every non-null entry until the visitor stops; returns 1 when all were visited, 0 when stopped.
int TESContainer_ForEachContainerObject_lambda_94c0e5ce(EntryArray* array, Visitor& visitor)
{
    int result = 1;
    for (uint32_t i = 0; i < array->count; ++i)
    {
        Entry* entry = array->entries[i];
        int status = 1;
        if (entry)
            status = visitor(entry);
        result = status;
        if (status != 1)
            i = array->count;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_94c0e5ce

// @f4 0x14041e750
namespace ns_TESContainer_ForEachContainerObject_lambda_9b7a32b3 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_9b7a32b3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9b7a32b3

// @f4 0x14041e950
namespace ns_TESContainer_ForEachContainerObject_lambda_ac7e0394 {
// src: PC_PDB_2019 0x14041e950 (Shared/TESForms/World/TESObjectREFR.cpp)
// BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda>(const lambda& arFunc), instantiated for the
// worn-item initialisation lambda: each container object is loaded into a scratch inventory item (count at least 1)
// and handed to an InitWornFunctor, whose call operator is inlined. The lambda type is compiler-named and cannot be
// bound, so the instantiation is written as a FUN_ member taking an equivalent named functor.

namespace BSContainer
{
// src: PC_PDB_2019
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESAmmo;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum FORM_TYPE
    {
        kARMO = 29,
        kBOOK = 34,
        kLIGH = 43,
        kAMMO = 44
    };

    virtual ~TESForm();

    void* pSourceFiles;               // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BipedAnim)
class BipedAnim
{
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

class InitWornFunctor;

// src: PC_PDB_2019 (BGSInventoryItem, reduced)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack, reduced)
    class Stack
    {
    public:
        virtual ~Stack();

        void* pNextStack;           // 08
        void* pExtra;               // 10
        void* pReserved;            // 18
        unsigned int iCount;        // 20
    };

    template <class T>
    BSContainer::ForEachResult ForEachStack(T& arFunctor) const;

    // Reasoned name: points a scratch item at an object and gives its stack the count (at least one).
    void SetObject(TESBoundObject* apObject, unsigned int aiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->iCount = aiCount < 1 ? 1 : aiCount;
    }

    TESBoundObject* pObject;        // 00
    Stack* pStackData;              // 08
};

// src: PC_PDB_2019 (InitWornFunctor, reduced)
class InitWornFunctor
{
public:
    virtual ~InitWornFunctor();

    bool ItemQualifies(const BGSInventoryItem& arItem);

    __forceinline void operator()(const BGSInventoryItem& arItem)
    {
        if (ItemQualifies(arItem))
        {
            bAmmoEquipped = false;
            pItemForm = arItem.pObject;
            if (pItemForm)
            {
                switch (pItemForm->cFormType)
                {
                case TESForm::kARMO:
                case TESForm::kBOOK:
                case TESForm::kLIGH:
                    eItemType = pItemForm->cFormType;
                    arItem.ForEachStack(*this);
                    break;
                case TESForm::kAMMO:
                    (*ppBiped)->SetBipedAmmo((TESAmmo*)pItemForm);
                    bAmmoEquipped = true;
                    break;
                }
            }
        }
    }

    BipedAnim** ppBiped;            // 08
    unsigned int uiSlotMask;        // 10
    unsigned int eItemType;         // 14
    TESBoundObject* pItemForm;      // 18
    bool bFirstPerson;              // 20
    bool bAmmoEquipped;             // 21
};

// src: PC_PDB_2019 (TESContainer::ContainerObject, reduced)
struct ContainerObject
{
    unsigned int iCount;            // 00
    TESBoundObject* pObj;           // 08
};

// The worn-item lambda: its captures, by reference.
struct InitWornContainerObject
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        rItem.SetObject(apObject->pObj, apObject->iCount);
        rFunctor(rItem);
        return BSContainer::kContinue;
    }

    BGSInventoryItem& rItem;
    InitWornFunctor& rFunctor;
};

// src: PC_PDB_2019 (TESContainer, reduced)
class TESContainer
{
public:
    virtual ~TESContainer();

    BSContainer::ForEachResult ForEachContainerObject(const InitWornContainerObject& arFunc);

    ContainerObject** pContainerObjectsA;   // 08
    unsigned int uiNumContainerObjects;     // 10
};

BSContainer::ForEachResult TESContainer::ForEachContainerObject(const InitWornContainerObject& arFunc)
{
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        if (pObject)
        {
            if (arFunc(pObject) == BSContainer::kStop)
                return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_ac7e0394

// @f4 0x14041ea50
namespace ns_TESContainer_ForEachContainerObject_lambda_b3ff7820 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_b3ff7820(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b3ff7820

// @f4 0x14041ec10
namespace ns_TESContainer_ForEachContainerObject_lambda_c493f158 {
struct Cls {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
};

struct Elem {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
};

struct Outer {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t BGSInventoryItem_GetInventoryValue_bool(void* self, uint8_t flag);

extern "C" uint32_t TESContainer_ForEachContainerObject_lambda_c493f158(Cls* self, Outer* outer)
{
    uint32_t ebx = 0;
    if (self->count > ebx) {
        uint32_t ebp = ebx + 1;
        do {
            Elem* elem = static_cast<Elem*>(self->data[ebx]);
            if (elem != nullptr) {
                uint32_t edx = elem->unk00;
                void* rcx = outer->unk00;
                void* rax = elem->unk08;
                *static_cast<void**>(rcx) = rax;
                void* rax2 = *reinterpret_cast<void**>(static_cast<uint8_t*>(rcx) + 8);
                if (rax2 != nullptr) {
                    if (edx < ebp) {
                        edx = ebp;
                    }
                    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(rax2) + 0x20) = edx;
                }
                void* rdx = outer->unk08;
                void* rcx2 = outer->unk00;
                uint32_t* rdi = *reinterpret_cast<uint32_t**>(rdx);
                uint32_t eax = BGSInventoryItem_GetInventoryValue_bool(rcx2, static_cast<uint8_t>(ebp));
                *rdi += eax;
            }
            ++ebx;
        } while (ebx < self->count);
        return ebp;
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c493f158

// @f4 0x14041ecb0
namespace ns_TESContainer_ForEachContainerObject_lambda_d0eca752 {
// Result of one visit in a for-each walk: stop the walk or go on to the next element.
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct ExtraDataList;

// Reads a 32-bit value from one kind of extra data in the list (0 when the list has none).
uint32_t ExtraDataList_GetExtraLevelItemFormID(ExtraDataList* extra);

// One stack of an inventory item: a singly linked list of stacks, each with its own extra data and count.
struct InventoryStack {
    void* unk00;            // 00
    void* unk08;            // 08
    InventoryStack* next;   // 10
    ExtraDataList* extra;   // 18
    uint32_t count;         // 20
};

// An inventory item: the object and its first stack.
struct InventoryItem {
    void* object;               // 00
    InventoryStack* firstStack;  // 08
};

// One entry of a container: how many of which object.
struct ContainerEntry {
    uint32_t count;  // 00
    void* object;    // 08
};

// Finds the stack whose extra data value equals the key.
struct StackSearch {
    uint32_t key;          // 00
    void* foundObject;     // 08
    InventoryItem* item;   // 10
    uint32_t stackIndex;   // 18
    uint32_t stackCount;   // 1C
};

// What each container entry is visited with: a scratch item to fill and the search to run on it.
struct EntryVisitor {
    InventoryItem* item;   // 00
    StackSearch* search;   // 08
};

// A container's entry list.
struct ContainerEntries {
    void* unk00;               // 00
    ContainerEntry** entries;  // 08
    uint32_t entryCount;       // 10
};

// Loads each container entry into the visitor's item (at least one in its first stack) and runs the stack search
// on it; the walk stops at the first entry for which the search finds a stack.
ForEachResult TESContainer_ForEachContainerObject_lambda_d0eca752(ContainerEntries* container, EntryVisitor* visitor)
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < container->entryCount; ++i) {
        ContainerEntry* entry = container->entries[i];
        ForEachResult visit = kContinue;
        if (entry) {
            uint32_t count = entry->count;
            InventoryItem* item = visitor->item;
            item->object = entry->object;
            if (item->firstStack) {
                item->firstStack->count = count < 1 ? 1 : count;
            }
            StackSearch* search = visitor->search;
            search->item = visitor->item;
            search->stackIndex = 0;
            ForEachResult step = kContinue;
            InventoryStack* stack = search->item->firstStack;
            while (step == kContinue && stack) {
                if (ExtraDataList_GetExtraLevelItemFormID(stack->extra) == search->key) {
                    search->foundObject = search->item->object;
                    search->stackCount = stack->count;
                    step = kStop;
                } else {
                    ++search->stackIndex;
                    search->foundObject = NULL;
                    search->stackCount = 0;
                    step = kContinue;
                }
                stack = stack->next;
            }
            visit = search->foundObject == NULL ? kContinue : kStop;
        }
        result = visit;
        if (result != kContinue) {
            i = container->entryCount;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d0eca752

// @f4 0x14041edc0
namespace ns_TESContainer_ForEachContainerObject_lambda_d1d17f16 {
struct ListEntry
{
    uint32_t quantity;
    void* object;
};

struct EntryDisplay
{
    void* vtable;
    void* owner;
    void* object;
    void* extraData;
    uint32_t quantity;
};

struct EntrySelection
{
    void* object;
    EntryDisplay* display;

    void SetEntry(void* newObject, uint32_t quantity)
    {
        object = newObject;
        if (display)
        {
            display->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct EntryProcessor
{
    void* vtable;
    void* context;
    uint32_t result;
};

void BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(EntrySelection* selection, EntryProcessor* processor);

struct EntryVisitor
{
    EntrySelection* selection;
    EntryProcessor* processor;

    uint32_t Visit(const ListEntry* entry)
    {
        uint32_t result = 1;
        if (entry)
        {
            selection->SetEntry(entry->object, entry->quantity);
            EntryProcessor* currentProcessor = processor;
            BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(selection, currentProcessor);
            result = currentProcessor->result;
        }
        return result;
    }
};

struct EntryList
{
    void* owner;
    ListEntry** entries;
    uint32_t count;
};

uint32_t TESContainer_ForEachContainerObject_lambda_d1d17f16(const EntryList* list, EntryVisitor& visitor)
{
    const uint32_t continueVisiting = 1;
    uint32_t result = continueVisiting;
    for (uint32_t index = 0; index < list->count; ++index)
    {
        result = visitor.Visit(list->entries[index]);
        if (result != continueVisiting)
        {
            index = list->count;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d1d17f16

// @f4 0x14041ef50
namespace ns_TESContainer_ForEachContainerObject_lambda_d70e6a83 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_a7805508_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_a7805508_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_d70e6a83(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d70e6a83

// @f4 0x14041efe0
namespace ns_TESContainer_ForEachContainerObject_lambda_de77710d {
struct ItemEntry
{
	uint32_t count;
	void* item;
};

struct ItemExtra
{
	uint8_t unk00[0x20];
	uint32_t count;
};

struct ItemCursor
{
	void* item;
	ItemExtra* extra;
};

class ItemFunctor
{
public:
	virtual ~ItemFunctor();
	virtual uint32_t Visit(ItemCursor* cursor);
};

struct ItemVisitor
{
	ItemCursor* cursor;
	ItemFunctor* functor;
};

struct ItemEntryArray
{
	void* unk00;
	ItemEntry** entries;
	uint32_t size;
};

// Visits every entry, stopping as soon as the functor does not ask to continue (1).
uint32_t TESContainer_ForEachContainerObject_lambda_de77710d(ItemEntryArray* entries, ItemVisitor* visitor)
{
	uint32_t result = 1;
	for (uint32_t i = 0; i < entries->size; ++i)
	{
		uint32_t visit = 1;
		ItemEntry* entry = entries->entries[i];
		if (entry)
		{
			uint32_t count = entry->count;
			ItemCursor* cursor = visitor->cursor;
			cursor->item = entry->item;
			if (cursor->extra)
				cursor->extra->count = count < 1 ? 1 : count;
			visit = visitor->functor->Visit(visitor->cursor);
		}
		result = visit;
		if (result != 1)
			i = entries->size;
	}
	return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_de77710d

// @f4 0x14041f080
namespace ns_TESContainer_ForEachContainerObject_lambda_e6a68d6b {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESObject;

struct InventoryStack
{
    uint64_t vtable;
    uint64_t nextStack;
    uint64_t extra;
    uint64_t pad18;
    uint32_t uiCount;
};

struct BGSInventoryItem
{
    TESObject* pObject;
    InventoryStack* spStackData;

    void Set(TESObject* object, uint32_t count)
    {
        pObject = object;
        if (spStackData)
            spStackData->uiCount = count < 1 ? 1 : count;
    }

    uint32_t SumStackCounts() const;
};

struct ContainerObject
{
    uint32_t uiCount;
    TESObject* pObject;
};

struct GoldCountVisitor
{
    uint32_t& goldCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const;
};

struct ContainerGoldCountVisitor
{
    BGSInventoryItem& item;
    GoldCountVisitor& functor;

    BSContainer::ForEachResult operator()(ContainerObject& entry) const
    {
        item.Set(entry.pObject, entry.uiCount);
        return functor(item);
    }
};

struct TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    static bool IsGold(const TESObject* object);

    BSContainer::ForEachResult ForEachContainerObject(const ContainerGoldCountVisitor& arFunc);
};

inline BSContainer::ForEachResult GoldCountVisitor::operator()(const BGSInventoryItem& item) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (TESContainer::IsGold(item.pObject))
    {
        goldCount = item.SumStackCounts();
        result = BSContainer::kStop;
    }
    return result;
}

BSContainer::ForEachResult TESContainer::ForEachContainerObject(const ContainerGoldCountVisitor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        BSContainer::ForEachResult eObjectResult = BSContainer::kContinue;
        if (pContainerObjectsA[i])
            eObjectResult = arFunc(*pContainerObjectsA[i]);
        eResult = eObjectResult;
        if (eObjectResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_e6a68d6b

// @f4 0x14041f160
namespace ns_TESContainer_ForEachContainerObject_lambda_ee2581b6 {
// src: PC_PDB_2019 0x14041f160 (TESContainer::ForEachContainerObject<lambda>, Shared/TESForms/World/TESObjectREFR.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and adds it to an inventory list, skipping equipped items
// unless they are wanted too.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    char unk00[0x14];
    uint32_t formID;   // 14
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    bool IsEquipped(uint32_t auiStackIndex) const;

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// src: modding community (BGSInventoryList)
class BGSInventoryList
{
public:
    void AddItem(const BGSInventoryItem& arItem);
};

// The owner of the lambda (captured as this): whether equipped items are copied too, and the list to fill.
struct InventoryListFiller
{
    bool bIncludeEquipped;          // 00
    BGSInventoryList* pList;        // 08
};

// The lambda of the caller: captures the temporary item by reference and its owner.  Reasoned name.
struct ForEachContainerObjectAddToList
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            const InventoryListFiller* pFiller = pOwner;
            const BGSInventoryItem& rObjectItem = rItem;
            if (pFiller->bIncludeEquipped || !rObjectItem.IsEquipped(0))
                pFiller->pList->AddItem(rObjectItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const InventoryListFiller* pOwner;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectAddToList>(const ForEachContainerObjectAddToList&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_ee2581b6

// @f4 0x14041f220
namespace ns_TESContainer_ForEachContainerObject_lambda_fe945bdb {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t InventoryScoringFunctor_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = InventoryScoringFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_fe945bdb(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_fe945bdb

// @f4 0x14041f2b0
namespace ns_TESContainer_ForEachContainerObject_AddAliasContainerListFunctor {
struct Form;
struct ExtraData;
struct InventoryEntry
{
    int32_t quantity;
    Form* item;
    ExtraData* extras;
};

struct InventoryTransfer
{
    Form* owner;
    InventoryEntry** entries;
    uint32_t count;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(InventoryTransfer* destination, Form* item, int32_t quantity,
                   ExtraData* extras, InventoryEntry** existing, uint32_t existingCount,
                   void* filter);

uint32_t TESContainer_ForEachContainerObject_AddAliasContainerListFunctor(const InventoryTransfer* source, InventoryTransfer* destination)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        const InventoryEntry* entry = source->entries[index];
        AddAliasContainerListFunctor_AddAliasContainerObject(destination, entry->item, entry->quantity, entry->extras,
                       destination->entries, destination->count, 0);
    }
    return 1;
}
}   // namespace ns_TESContainer_ForEachContainerObject_AddAliasContainerListFunctor

// @f4 0x14041f4f0
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68 {
struct Attachment
{
    virtual ~Attachment();
    long references;
};

struct AttachmentResult
{
    void* data;
    Attachment* owner;

    void Release()
    {
        Attachment* object = owner;
        if (object && _InterlockedDecrement(&object->references) == 0)
        {
            delete object;
        }
    }
};

struct AttachmentSource
{
    void* data;
};

struct AttachmentTarget;
typedef void (*AttachmentMethod)(AttachmentTarget*, const AttachmentResult&, void*);

struct AttachmentTarget
{
    AttachmentMethod* dispatch;
};

struct AttachmentVisitor
{
    AttachmentTarget** target;
    AttachmentSource* source;
};

void* BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(AttachmentSource* source, uint32_t index);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(AttachmentResult* result, void* data, uint32_t flags);

struct AttachmentMask
{
    uint32_t flags;
    uint32_t BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68(const AttachmentVisitor& visitor);
};

uint32_t AttachmentMask::BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68(const AttachmentVisitor& visitor)
{
    uint32_t slot = 0;
    uint32_t mask = 1;
    do
    {
        if (flags & mask)
        {
            void* sourceData = visitor.source->data;
            void* entry = BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(visitor.source, slot);
            AttachmentTarget** target = visitor.target;
            AttachmentResult result;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&result, sourceData, 0);
            AttachmentTarget* object = *target;
            object->dispatch[118](object, result, entry);
            result.Release();
        }
        mask = _rotl(mask, 1);
    }
    while (++slot < 3);
    return 1;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_e407fc68

// @f4 0x14041f770
namespace ns_TESObjectREFR_ForEachEquippedItem_BGSInventoryList_CanUnequipObjectFunctor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry14041f770 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry14041f770* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry14041f770* Begin() { return !count ? 0 : entries; }
    inline Entry14041f770* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry14041f770* entry, void* filter) throw();
uint32_t BGSInventoryList_CanUnequipObjectFunctor_operator_call(EntryVisitor* visitor, Entry14041f770* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry14041f770* p; } it;
    it.p = list->Begin();
    Entry14041f770* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (BGSInventoryList_CanUnequipObjectFunctor_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_BGSInventoryList_CanUnequipObjectFunctor

// @f4 0x14041f820
namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor(TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4f497865((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor

// @f4 0x14041f870
namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjectFunctor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry14041f870 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry14041f870* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry14041f870* Begin() { return !count ? 0 : entries; }
    inline Entry14041f870* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry14041f870* entry, void* filter) throw();
uint32_t FindEquippedObjectFunctor_operator_call(EntryVisitor* visitor, Entry14041f870* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry14041f870* p; } it;
    it.p = list->Begin();
    Entry14041f870* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (FindEquippedObjectFunctor_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_FindEquippedObjectFunctor

// @f4 0x14041f920
namespace ns_TESObjectREFR_ForEachEquippedItem_TESObjectREFR_IsObjectStackEquippedFunctor {
class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        explicit const_iterator(const T* apCur) : pCur(apCur) {}
        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
        const_iterator& operator++() { ++pCur; return *this; }
        const T& operator*() const { return *pCur; }
        const T* operator->() const { return pCur; }

        const T* pCur;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

struct BGSInventoryItem
{
    struct Stack
    {
        void* pVtable;
        uint32_t uiRefCount;
        uint32_t uiPad0C;
        Stack* pNextStack;
        void* pExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    bool IsEquipped(uint32_t auiStackID) const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

extern "C" bool BGSInventoryItem_IsEquipped_u_int(const BGSInventoryItem* apItem, uint32_t auiStackID);

struct BGSInventoryListEventSource
{
    void* pVtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

class BGSInventoryList
{
public:
    BGSInventoryListEventSource kEventSource;
    BSTArray<BGSInventoryItem> aData;
    uint32_t uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

struct TESObjectREFRBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

class TESObjectREFR
{
public:
    class IsObjectStackEquippedFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack)
        {
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            bool bAnyStack = uiStackID == (unsigned int)-1;
            if (!bAnyStack && uiStackID)
            {
                --uiStackID;
            }
            else
            {
                bEquipped = (apStack->usFlags & 7) != 0;
                if (bEquipped || !bAnyStack)
                    eResult = BSContainer::FER_STOP;
            }
            return eResult;
        }

        TESBoundObject* pObject;
        unsigned int uiStackID;
        bool bEquipped;
    };

    template <class T>
    void ForEachEquippedItem(T& arFunctor) const;

    TESObjectREFRBase kBase;
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x14041f920
template <class T>
void TESObjectREFR::ForEachEquippedItem(T& arFunctor) const
{
    BGSInventoryList* pList = pInventoryList;
    if (!pList)
        return;

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
    BSTArray<BGSInventoryItem>::const_iterator it = pList->aData.begin();
    BSTArray<BGSInventoryItem>::const_iterator itEnd = pList->aData.end();
    for (; it != itEnd; ++it)
    {
        if (BGSInventoryItem_IsEquipped_u_int(&*it, 0) && it->pObject == arFunctor.pObject)
        {
            BGSInventoryItem::Stack* pStack = it->pStackData;
            BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
            for (; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
                eResult = arFunctor(pStack);
            break;
        }
    }
}

template void TESObjectREFR::ForEachEquippedItem<TESObjectREFR::IsObjectStackEquippedFunctor>(TESObjectREFR::IsObjectStackEquippedFunctor&) const;
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_TESObjectREFR_IsObjectStackEquippedFunctor

// @f4 0x14041fa30
namespace ns_BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor {
class ExtraDataList {
public:
    void GetUniqueID(unsigned short& arID, unsigned int& arBaseID) const;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aData, unsigned int aSeed);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel;

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;
    uint32_t unk08;
    uint32_t uiSize0C;
    uint32_t uiFree10;
    uint32_t uiLastFree14;
    void* pSentinel18;
    uint64_t unk20;
    entry_type* pEntries28;
private:
    void Rehash();
    friend struct BSTScatterTableKernel<Traits>;
};

template <class Traits>
struct BSTScatterTableKernel : public BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int aHash, const key_type& aKey, const value_type& aValue, F& arFunctor);

    static unsigned int CalcHash(const key_type& aKey) { unsigned int h; BSCRC32::GenerateCRC(h, aKey, 0); return h; }

    void Insert(const key_type& aKey, const value_type& aValue) {
        unsigned int hash = CalcHash(aKey);
        NoOpPreviousValueFunctor f;
        while (!SetAt(this->pEntries28, hash, aKey, aValue, f))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<unsigned short, bool, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned short>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, bool, BSTScatterTableDefaultKVStorage> >, 8> UsedIDTraits;

struct BSTHashMap_U16Bool {
    uint64_t unk00;
    BSTScatterTableKernel<UsedIDTraits> kTable;
};

class CollectUsedUniqueIDsVisitor {
public:
    BSTHashMap_U16Bool UsedIDMap;

    bool operator()(const ExtraDataList* apList) {
        unsigned int baseID = 0;
        unsigned short id = 0;
        apList->GetUniqueID(id, baseID);
        if (id != 0)
            UsedIDMap.kTable.Insert(id, true);
        return true;
    }
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESBoundObject;

class BGSInventoryItem {
public:
    struct Stack {
        void* vtbl00;
        uint32_t uiRefCount08;
        uint32_t unk0C;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };
    TESBoundObject* pObject;
    Stack* spStackData;

    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;
};

// src: PC_PDB_2019 0x14041fa30
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<CollectUsedUniqueIDsVisitor>(CollectUsedUniqueIDsVisitor& arFunctor) const {
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData;
    while (eResult == BSContainer::kContinue && pStack) {
        eResult = arFunctor(pStack->pExtra) ? BSContainer::kContinue : BSContainer::kStop;
        pStack = pStack->pNextStack;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor

// @f4 0x14041fb30
namespace ns_BGSInventoryItem_ForEachExtraList_FindFormIDFunctor {
class TESObjectREFR;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    void Get(struct SmartPtr& sp) const throw();
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReferenceHandle() const throw();
};

struct HandleRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_14041fb30
{
    char pad00[0x14];
    uint32_t formID;                  // 0x14
    char pad18[8];
    HandleRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    TESObjectREFR_14041fb30* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

template <class T, class H>
inline void BSPointerHandle<T, H>::Get(SmartPtr& sp) const throw()
{
    sp.ptr = 0;
    ResolveHandle(&this->bits, sp);
}

struct ListNode
{
    char pad00[0x10];
    ListNode* next;         // 0x10
    ExtraDataList* list;              // 0x18
};

struct Query
{
    uint32_t id;                      // 0x00
    char pad04;
    uint8_t found;                    // 0x05
};

struct Owner
{
    char pad00[8];
    ListNode* head;         // 0x08

    int BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(Query* query);
};

int Owner::BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(Query* query)
{
    int result = 1;
    ListNode* node = head;
    do
    {
        if (!node)
            break;
        SmartPtr sp;
        node->list->GetOriginalReferenceHandle().Get(sp);
        TESObjectREFR_14041fb30* refr = sp.ptr;
        if (refr && refr->formID == query->id)
            query->found = 1;
        result = query->found == 0;
        if (refr)
        {
            HandleRefObject* o = &refr->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindFormIDFunctor

// @f4 0x14041fbd0
namespace ns_BGSInventoryItem_ForEachExtraList_FindOutfitFunctor {
namespace BSContainer { enum ForEachResult { kContinue = 0, kStop = 1 }; }
class BSReadWriteLock { public: unsigned int a; unsigned int b; void LockForRead() throw(); void UnlockRead() throw(); };
class BSExtraData { public: char unk00[0x18]; unsigned int iID; };
class BaseExtraList { public: char unk00[0x18]; bool HasExtra(unsigned char aeType) const throw(); };
class ExtraDataList { public: char unk00[8]; BaseExtraList extraData; BSReadWriteLock extraRWLock; };
struct BGSOutfit { char unk00[0x14]; unsigned int iFormID; };
struct FindOutfitFunctor { const BGSOutfit* rOutfit; void* pTargetObj; unsigned char bFound; };
struct Stack { char unk00[0x10]; Stack* spNext; ExtraDataList* spExtra; };
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList) throw();
class BGSInventoryItem
{
public:
    void* pObject;
    Stack* spStackData;
    template <class F> BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;
};
// src: PC_PDB_2019 0x14041fbd0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindOutfitFunctor>(FindOutfitFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kStop;
    Stack* pStack = spStackData;
    while (pStack)
    {
        ExtraDataList* pExtra = pStack->spExtra;
        BSReadWriteLock* pLock = &pExtra->extraRWLock;
        pLock->LockForRead();
        bool bHas = pExtra->extraData.HasExtra(0x8e);
        if (pLock)
            pLock->UnlockRead();
        int bFound;
        unsigned int uiID;
        if (bHas && (uiID = arFunctor.rOutfit->iFormID, GetOutfitItemExtraData(pExtra)->iID == uiID))
            bFound = true;
        else
            bFound = false;
        arFunctor.bFound = (unsigned char)bFound;
        pStack = pStack->spNext;
        eResult = ((unsigned char)bFound != 0) ? BSContainer::kContinue : BSContainer::kStop;
        if (eResult == BSContainer::kStop)
            continue;
        break;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindOutfitFunctor

// @f4 0x14041fc80
namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor {
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    bool operator==(BSUntypedPointerHandle arOther) const { return iHandle == arOther.iHandle; }
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    explicit BSPointerHandle(T* apPtr);
};

extern "C" BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
};

class TESObjectREFR
{
public:
    class FindRefFunctor;

    uint8_t pad00[0x28];
    uint32_t uiRefCount;   // +0x28
};

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apPtr)
{
    if (apPtr && (apPtr->uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apPtr);
}

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

class TESObjectREFR::FindRefFunctor
{
public:
    BSContainer::ForEachResult operator()(ExtraDataList* apList)
    {
        BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
        if (apList->GetOriginalReferenceHandle() == MakeRefHandle(&rRef))
        {
            bFound = true;
            eResult = BSContainer::FER_STOP;
        }
        else
        {
            ++uiStackID;
        }
        return eResult;
    }

    TESObjectREFR& rRef;
    bool bFound;
    unsigned int uiStackID;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
    };

    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& arFunctor) const;

    void* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 0x14041fc80
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<TESObjectREFR::FindRefFunctor>(TESObjectREFR::FindRefFunctor& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (Stack* pStack = pStackData; eResult == BSContainer::FER_CONTINUE && pStack; pStack = pStack->pNextStack)
        eResult = arFunctor(pStack->pExtra);
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_FindRefFunctor

// @f4 0x14041fd20
namespace ns_BGSInventoryItem_ForEachExtraList_FindTextDataFunctor {
// src: PC_PDB_2019 0x14041fd20
extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct Handle { explicit Handle(TESObjectREFR* ref); unsigned id; Handle() : id(BSUntypedPointerHandle_21_5_hNull) {} Handle(const Handle& h) : id(h.id) {} };
Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR*);
inline Handle fromRef(TESObjectREFR* ref) {
    if (ref && !(ref->m_uiRefCount & 1023)) return Handle();
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
class ExtraDataList { public: Handle GetOriginalReferenceHandle() const; };
class BSExtraData;
BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList*);
namespace BSContainer { enum ForEachResult { Stop,Continue }; }
class FindTextDataFunctor {
public:
    TESObjectREFR* reference;
    BSExtraData* text;
    BSContainer::ForEachResult result;
    BSContainer::ForEachResult operator()(ExtraDataList* list) {
        unsigned target = fromRef(reference).id;
        if (list->GetOriginalReferenceHandle().id == target) {
            text = GetTextDisplayDataExtraData(list);
            result = BSContainer::Stop;
        }
        return result;
    }
};
class BGSInventoryItem {
    struct Stack { char state[16]; Stack* next; ExtraDataList* extra; };
    void* form;
    Stack* stack;
public:
    template<class F> BSContainer::ForEachResult ForEachExtraList(F&) const;
};
template<> BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(FindTextDataFunctor& visit) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* node=stack; result == BSContainer::Continue && node; node=node->next) result = visit(node->extra);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindTextDataFunctor

// @f4 0x14041fdc0
namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor {
class TESBoundObject;
class TESObjectREFR;
class ExtraDataList;

// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// An extra data entry.  src: PC_PDB_2019 BSExtraData
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint32_t unk10;
};

// The outfit an item was equipped by.  src: PC_PDB_2019 ExtraOutfitItem
class ExtraOutfitItem : public BSExtraData {
public:
    uint32_t iID;
};

// src: f4decomp_symbols.json (GetOutfitItemExtraData)
BSExtraData* GetOutfitItemExtraData(const ExtraDataList* apList);

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
class BSTTuple {
public:
    BSTTuple(const T1& first, const T2& second) : first(first), second(second) {}

    T1 first;
    T2 second;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor (field type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class A0, class A1>
    void Add(A0 a0, A1 a1)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(a0, a1);
        }
    }
};

// src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR {
public:
    // Collects the items of one outfit with their stack.  src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor
    class HandleOutfitItemsFunctor {
    public:
        // src: PC_PDB_2019 TESObjectREFR::HandleOutfitItemsFunctor::SecondData
        union SecondData {
            ExtraDataList* pExtra;
            uint32_t uiStackID;
        };

        virtual ~HandleOutfitItemsFunctor();

        BSContainer::ForEachResult operator()(ExtraDataList* apList)
        {
            BSContainer::ForEachResult result = BSContainer::kContinue;
            BSExtraData* pExtra = GetOutfitItemExtraData(apList);
            if (pExtra && static_cast<ExtraOutfitItem*>(pExtra)->iID == uiOutfitID) {
                SecondData kData;
                SetSecondDataFn(apList, uiStackIndex, kData);
                OutfitObjectCollectionA.Add(pCurrentObject, kData);
                result = BSContainer::kStop;
            } else {
                ++uiStackIndex;
            }
            return result;
        }

        BSTArray<BSTTuple<TESBoundObject*, SecondData> > OutfitObjectCollectionA;
        uint32_t uiStackIndex;
        uint32_t uiOutfitID;
        TESBoundObject* pCurrentObject;
        TESObjectREFR& rInventoryOwner;
        void (*SetSecondDataFn)(ExtraDataList* apList, uint32_t auiStackIndex, SecondData& arData);
    };
};

// An item in an inventory.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    // Visits the extra list of every stack.  src: PC_PDB_2019 0x14041fdc0
    BSContainer::ForEachResult ForEachExtraList(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(TESObjectREFR::HandleOutfitItemsFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack) {
        result = arFunctor(pStack->spExtra);
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor

// @f4 0x14041fea0
namespace ns_BGSInventoryItem_ForEachExtraList_HasQuestObjectFunctor {
uint64_t ExtraDataList_HasQuestObjectAlias(uint64_t);

uint32_t BGSInventoryItem_ForEachExtraList_HasQuestObjectFunctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    uint64_t loopValue9_1 = value151;
    uint32_t loopValue9_2 = 1;
    while (!(loopValue9_1 == 0)) {
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x18);
        loopValue9_2 = 1;
        const uint64_t callResult461 = ExtraDataList_HasQuestObjectAlias(value371);
        if (!(static_cast<uint8_t>(callResult461) == 0)) {
            *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(loopValue9_2);
            loopValue9_2 = 0;
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(loopValue9_1 + 0x10);
        loopValue9_1 = value601;
        if (loopValue9_2 == 1) {
            continue;
        } else {
            return loopValue9_2;
        }
    }
    return loopValue9_2;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_HasQuestObjectFunctor

// @f4 0x14041ff00
namespace ns_BGSListForm_ForEachInList_lambda_254f362c {
enum ENUM_FORM_ID
{
    kNONE = 0,
    kKYWD = 4,
    kCMPO = 8,
};

class TESObject;
class BGSKeyword;
class BGSComponent;
class TESBoundObject;
class BaseFormComponent;

template <class T>
class BSScrapArray;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10();
    virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20();
    virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25();
    virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30();
    virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35();
    virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40();
    virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45();
    virtual bool IsBoundObject() const;      // slot 46

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    char pad08[0x1a - 0x08];
    unsigned char cFormType;                 // +1A
};

BaseFormComponent* TESForm_GetFormComponent_TESForm_2(TESForm* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent

class TESContainer
{
public:
    int GetObjectCount(const TESObject* apObject) const;
};

class BGSInventoryList
{
public:
    unsigned int GetCount(const TESBoundObject* apObject) const;
};

class TESObjectREFR
{
public:
    unsigned int GetKeywordItemCount(const BGSKeyword* apKeyword, ENUM_FORM_ID aeType, bool abUnk, BSScrapArray<TESForm*>* apFoundItems) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abUnk) const;

    char pad00[0xe0];
    TESForm* pObjectReference;               // +E0 (data.pObjectReference)
    char padE8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;        // +F8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator {
        iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

// The lambda's captures (all by reference)
struct CountItemsInListFunctor
{
    __forceinline void operator()(TESForm* apForm) const
    {
        if (apForm->GetFormType() == kKYWD)
        {
            ruiCount += rRef.GetKeywordItemCount(reinterpret_cast<BGSKeyword*>(apForm), kNONE, false, 0);
        }
        else if (apForm->GetFormType() == kCMPO)
        {
            ruiCount += rRef.GetComponentItemCount(reinterpret_cast<BGSComponent*>(apForm), rbFlag);
        }
        else if (apForm->IsBoundObject())
        {
            unsigned int uiItemCount = 0;
            if (rRef.pInventoryList)
            {
                uiItemCount = rRef.pInventoryList->GetCount(reinterpret_cast<TESBoundObject*>(apForm));
            }
            else if (rRef.pObjectReference)
            {
                const TESContainer* pContainer = reinterpret_cast<TESContainer*>(TESForm_GetFormComponent_TESForm_2(rRef.pObjectReference, 'TNCC'));
                if (pContainer)
                    uiItemCount = pContainer->GetObjectCount(reinterpret_cast<TESObject*>(apForm));
            }
            ruiCount += uiItemCount;
        }
    }

    unsigned int& ruiCount;
    TESObjectREFR& rRef;
    bool& rbFlag;
};

class BGSListForm
{
public:
    char pad00[0x20];
    BSTArray<TESForm*> ArrayOfForms;         // +20
};

// src: BGSListForm::ForEachInList<lambda> (PC_PDB_2019 0x14041ff00)
void BGSListForm_ForEachInList_lambda_254f362c(BGSListForm* apList, const CountItemsInListFunctor& arFunc)
{
    for (TESForm* pForm : apList->ArrayOfForms)
        arFunc(pForm);
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_254f362c

// @f4 0x140420010
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d6ae7bb7(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_15f9e00c(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_d6ae7bb7(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_15f9e00c

// @f4 0x1404200c0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_bc8a8526(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_3fa7211a(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_bc8a8526(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_3fa7211a

// @f4 0x140420170
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_81a942c8 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_e6a68d6b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_81a942c8(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_81a942c8(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_81a942c8(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_e6a68d6b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_81a942c8

// @f4 0x140420220
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_a989d63b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8c8cb381(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_a989d63b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_8c8cb381

// @f4 0x1404202d0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_a7805508 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d70e6a83(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_a7805508(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_a7805508(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_a7805508(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_d70e6a83(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_a7805508

// @f4 0x140420380
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_c68653e8 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c493f158(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_c68653e8(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_c68653e8(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_c68653e8(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_c493f158(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_c68653e8

// @f4 0x140420430
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dbe25038 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_12f4dc6f(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_lambda_dbe25038(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_lambda_dbe25038(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_dbe25038(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_12f4dc6f(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_dbe25038

// @f4 0x1404204e0
namespace ns_TESObjectREFR_ForEachInventoryItem_CollectUsedUniqueIDsVisitor {
struct Object
{
    uint8_t pad0[0xe0]; // +0x0
    void* me0; // +0xe0
    uint8_t pade8[0x10]; // +0xe8
    void* mf8; // +0xf8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern "C" void BGSInventoryList_ForEach_CollectUsedUniqueIDsVisitor(void*, void*);
extern "C" void* TESForm_GetFormComponent_TESForm_2(void*, int);
void* BGSInventoryItem_GetScratchItem() throw();
extern "C" void TESContainer_ForEachContainerObject_lambda_3b7d2ebb(void*, void*);

static inline void ProcessOriginal(void* container, void* functor)
{
    void* result = TESForm_GetFormComponent_TESForm_2(container, 0x544e4343);
    if (result != 0)
    {
        StackObj20 tmp;
        tmp.m0 = BGSInventoryItem_GetScratchItem();
        tmp.m8 = functor;
        TESContainer_ForEachContainerObject_lambda_3b7d2ebb(result, &tmp);
    }
}

void TESObjectREFR_ForEachInventoryItem_CollectUsedUniqueIDsVisitor(Object* apArg1, void* apArg2, bool abSkipIfOriginalContainer)
{
    void* inventoryList = apArg1->mf8;
    if (inventoryList != 0)
    {
        BGSInventoryList_ForEach_CollectUsedUniqueIDsVisitor(inventoryList, apArg2);
    }
    else if (!abSkipIfOriginalContainer && apArg1->me0 != 0)
    {
        ProcessOriginal(apArg1->me0, apArg2);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_CollectUsedUniqueIDsVisitor

// @f4 0x140420560
namespace ns_TESObjectREFR_ForEachInventoryItem_CopyToListFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_CopyToListFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_ee2581b6(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_CopyToListFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_CopyToListFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_CopyToListFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_ee2581b6(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_CopyToListFunctor

// @f4 0x140420610
namespace ns_TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_CountInventoryFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_1ebd4f6f(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_CountInventoryFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_1ebd4f6f(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_CountInventoryFunctor

// @f4 0x1404206c0
namespace ns_TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindFormIDFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_31b7cbe8(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindFormIDFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_31b7cbe8(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindFormIDFunctor

// @f4 0x140420770
namespace ns_TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindLeveledItemObjectFunctor_bool {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d0eca752(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindLeveledItemObjectFunctor_bool(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindLeveledItemObjectFunctor_bool(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_TESObjectREFR_FindLeveledItemObjectFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_d0eca752(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindLeveledItemObjectFunctor_bool

// @f4 0x140420820
namespace ns_TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindOutfitFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_78193e8b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindOutfitFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_78193e8b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindOutfitFunctor

// @f4 0x1404208d0
namespace ns_TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_TESObjectREFR_FindRefFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_63fc9b83(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_TESObjectREFR_FindRefFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_63fc9b83(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_TESObjectREFR_FindRefFunctor

// @f4 0x140420980
namespace ns_TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_FindTextDataFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_d1d17f16(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_FindTextDataFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_d1d17f16(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_FindTextDataFunctor

// @f4 0x140420a30
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetBestAmmoFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_7c1f6f0a(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetBestAmmoFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_7c1f6f0a(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestAmmoFunctor

// @f4 0x140420ae0
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetBestArmorFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b3ff7820(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetBestArmorFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_b3ff7820(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestArmorFunctor

// @f4 0x140420b90
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetBestLightFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_fe945bdb(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetBestLightFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_fe945bdb(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestLightFunctor

// @f4 0x140420c40
namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_140420c40
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock_140420c40* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140420c40* lock;
};

struct Item;

struct ItemList
{
    void BSTArray_ForEach_GetBestWeaponFunctor(Item* item) throw();
};

struct RuntimeData
{
    char pad00[0x58];
    ItemList items;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock_140420c40 lock;     // 0x78
};

struct PendingItem
{
    void* owner;
    Item* item;
};

struct Component
{
    void TESContainer_ForEachContainerObject_lambda_9b7a32b3(PendingItem* pending);
};

Component* TESForm_GetFormComponent_TESForm_2(void* form, uint32_t type);    // finds a component by type
void* BGSInventoryItem_GetScratchItem();

class Reference
{
public:
    void TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor(Item* item, bool runtimeOnly);

    char pad00[0xE0];
    void* baseForm;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    RuntimeData* runtime;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void Reference::TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor(Item* item, bool runtimeOnly)
{
    RuntimeData* data = runtime;
    if (data)
    {
        BSAutoWriteLock guard(&data->lock);
        data->items.BSTArray_ForEach_GetBestWeaponFunctor(item);
    }
    else if (!runtimeOnly && baseForm)
    {
        Component* component = TESForm_GetFormComponent_TESForm_2(baseForm, 'TNCC');
        if (component)
        {
            PendingItem pending = { BGSInventoryItem_GetScratchItem(), item };
            component->TESContainer_ForEachContainerObject_lambda_9b7a32b3(&pending);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetBestWeaponFunctor

// @f4 0x140420cf0
namespace ns_TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetKeywordItemCountFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_9301049b(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetKeywordItemCountFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_9301049b(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetKeywordItemCountFunctor

// @f4 0x140420da0
namespace ns_TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_GetWornMaskVisitor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_6f174649(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_GetWornMaskVisitor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_6f174649(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_GetWornMaskVisitor

// @f4 0x140420e50
namespace ns_TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor {
// BSReadWriteLock (write side used here).
struct BSReadWriteLock_140420e50
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Holds the write lock for its scope.
struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock_140420e50* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_140420e50* lock;
};

struct Item;

struct ItemList
{
    void BSTArray_ForEach_HasAliasedObjectFunctor(Item* item) throw();
};

struct RuntimeData
{
    char pad00[0x58];
    ItemList items;           // 0x58
    char pad59[0x78 - 0x59];
    BSReadWriteLock_140420e50 lock;     // 0x78
};

struct PendingItem
{
    void* owner;
    Item* item;
};

struct Component
{
    void TESContainer_ForEachContainerObject_lambda_674b5da7(PendingItem* pending);
};

Component* TESForm_GetFormComponent_TESForm_2(void* form, uint32_t type);    // finds a component by type
void* BGSInventoryItem_GetScratchItem();

class Reference
{
public:
    void TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor(Item* item, bool runtimeOnly);

    char pad00[0xE0];
    void* baseForm;                     // 0xE0
    char padE8[0xF8 - 0xE8];
    RuntimeData* runtime;     // 0xF8
};

// Adds the item to the runtime list under its lock; without runtime data, queues it on the base form's 'CCNT' component.
void Reference::TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor(Item* item, bool runtimeOnly)
{
    RuntimeData* data = runtime;
    if (data)
    {
        BSAutoWriteLock guard(&data->lock);
        data->items.BSTArray_ForEach_HasAliasedObjectFunctor(item);
    }
    else if (!runtimeOnly && baseForm)
    {
        Component* component = TESForm_GetFormComponent_TESForm_2(baseForm, 'TNCC');
        if (component)
        {
            PendingItem pending = { BGSInventoryItem_GetScratchItem(), item };
            component->TESContainer_ForEachContainerObject_lambda_674b5da7(&pending);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_HasAliasedObjectFunctor

// @f4 0x140420f00
namespace ns_TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_HasQuestObjectFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_94c0e5ce(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_HasQuestObjectFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_94c0e5ce(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_HasQuestObjectFunctor

// @f4 0x140420fb0
namespace ns_TESObjectREFR_ForEachInventoryItem_InitWornFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_ac7e0394(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_InitWornFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_InitWornFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_InitWornFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_ac7e0394(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_InitWornFunctor

// @f4 0x140421060
namespace ns_TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTArray_ForEach_RemoveOutfitItemsFunctor(void* target, void* arg);
void* TESForm_GetFormComponent_TESForm_2(void* obj, uint32_t tag);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_de77710d(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor(void* arg, bool skip);
};

void Owner::TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        BSTArray_ForEach_RemoveOutfitItemsFunctor(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = TESForm_GetFormComponent_TESForm_2(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = BGSInventoryItem_GetScratchItem();
            tmp.b = arg;
            TESContainer_ForEachContainerObject_lambda_de77710d(p, &tmp);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_RemoveOutfitItemsFunctor

// @f4 0x140421120
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR {
struct BGSKeyword;
struct BSScrapArrayKeyword;
struct BGSKeywordForm;

// AddUnique<BGSKeyword const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(BSScrapArrayKeyword* pArray, const BGSKeyword** ppKeyword);

struct BGSKeywordFormVtbl // src: PDB 1.10.155
{
    void* dtr_BaseFormComponent;
    void* GetFormComponentType;
    void* InitializeDataComponent;
    void* ClearDataComponent;
    void* InitComponent;
    void* CopyComponent;
    void* CopyComponent2;
    BGSKeyword* (*GetDefaultKeyword)(BGSKeywordForm* pForm);
};

struct BGSKeywordForm // src: PDB 1.10.155
{
    BGSKeywordFormVtbl* vtable;
    void* keywordFormBase;
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

struct CollectAllKeywordsFunctor // src: PDB 1.10.155
{
    BSScrapArrayKeyword* arOutKeywordA;
};

// BGSKeywordForm::ForEachKeyword<CollectAllKeywordsFunctor>  // src: PDB 1.10.155
void BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR(BGSKeywordForm* pForm, CollectAllKeywordsFunctor* pFunctor)
{
    const BGSKeyword* keyword;
    unsigned int i = 0;
    for (; i < pForm->uiNumKeywords; ++i)
    {
        keyword = pForm->pKeywordsA[i];
        if (keyword != nullptr)
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(pFunctor->arOutKeywordA, &keyword);
    }

    if (BGSKeyword* defaultKeyword = pForm->vtable->GetDefaultKeyword(pForm))
    {
        keyword = defaultKeyword;
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(pFunctor->arOutKeywordA, &keyword);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR

// @f4 0x1404211a0
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2 {
// Release one slot owned by the holder.  The slot holds a pointer that the
// holder consumes (it is passed by address so it can be cleared).
extern "C" void AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(void* holder, void** slot);

// A container of pointers whose trailing block is obtained through its
// vtable (slot 7).  src: reasoned name -- destructor-like release helper.
struct ReleaseArray {
    virtual void* vt0() = 0;
    virtual void* vt1() = 0;
    virtual void* vt2() = 0;
    virtual void* vt3() = 0;
    virtual void* vt4() = 0;
    virtual void* vt5() = 0;
    virtual void* vt6() = 0;
    virtual void* tail() = 0;   // vtable + 0x38

    void* reserved;             // 0x8
    void** data;                // 0x10
    uint32_t size;              // 0x18
};

// BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2: release every element of the array, then its trailing block.
void BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2(ReleaseArray* self, void** holder)
{
    void* slot;
    for (uint32_t i = 0; i < self->size; ++i) {
        slot = self->data[i];
        if (slot)
            AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*holder, &slot);
    }
    void* tail = self->tail();
    if (tail) {
        slot = tail;
        AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSMod_Container(*holder, &slot);
    }
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_7ac7f0f8_TESObjectREFR_2

// @f4 0x140421310
namespace ns_ExtraLinkedRef_ForEachPair_lambda_9109c88b {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void BSTArray_ForEach_lambda_e4761c29(void* object, CallArgs* args);

void ExtraLinkedRef_ForEachPair_lambda_9109c88b(Object* object, void* source, uint8_t flag)
{
    CallArgs args;
    args.unknown000 = source;
    args.unknown008 = object;
    args.flagPtr = &flag;
    BSTArray_ForEach_lambda_e4761c29(&object->unknown018, &args);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_9109c88b

// @f4 0x140421340
namespace ns_BGSInventoryItem_ForEachStack_lambda_2deb3095 {
// The stack state.  src: PC_PDB_2019
class InventoryStackState
{
public:
    char pad000[0x10];
};

// One inventory stack.  src: PC_PDB_2019
class Stack : public InventoryStackState
{
public:
    Stack* m_pNext;   // 0x10
};

// The inventory item.  src: PC_PDB_2019
class BGSInventoryItem
{
public:
    void* pObject;       // 0x00
    Stack* spStackData;  // 0x08
};

// The lambda's captures.  src: reasoned
struct Functor
{
    InventoryStackState const** m_ppState;   // 0x00
    int* m_pCounter;                         // 0x08
};

// Compares two stack states.  src: PC_PDB_2019
extern "C" bool BGSInventoryItem_Stack_operator_eq(InventoryStackState const* a1, InventoryStackState const* a2);

// Visits every stack.  src: PC_PDB_2019 0x140421340
int BGSInventoryItem_ForEachStack_lambda_2deb3095(BGSInventoryItem const* self, Functor const* arFunctor)
{
    int result = 1;
    Stack* p = self->spStackData;
    while (p != NULL)
    {
        if (BGSInventoryItem_Stack_operator_eq(p, *arFunctor->m_ppState))
            result = 0;
        else
        {
            ++(*arFunctor->m_pCounter);
            result = 1;
        }
        p = p->m_pNext;
        if (result == 1)
            continue;
        break;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_2deb3095

// @f4 0x1404214a0
namespace ns_BGSInventoryItem_ForEachStack_lambda_7f190115 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_7f190115afd2b238b8f037e066b1602c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_7f190115(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_7f190115afd2b238b8f037e066b1602c_: finds out whether no other stack has the same data as one stack (its type
// has no name in C++).
struct UniqueStack7f190115 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (self != &stack && stack.count != 0 && self->HaveEquivalentStackData(&stack)) {
            unique = false;
        }
        return unique ? BSContainer::kContinue : BSContainer::kStop;
    }

    const InventoryStackState*& self;
    bool& unique;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_7f190115<UniqueStack7f190115>(UniqueStack7f190115& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_7f190115

// @f4 0x1404216e0
namespace ns_BGSInventoryItem_ForEachStack_lambda_e49b2a42 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};

// src: RTTI
class ExtraDataList {
public:
    // src: modding community (Buffout 4 PDB)
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_e49b2a423839891195d279590112f581_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_e49b2a42(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_e49b2a423839891195d279590112f581_: finds the index of the stack whose original reference is one reference
// (its type has no name in C++).
struct FindRefStackE49b2a42 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        const BSPointerHandle<TESObjectREFR>& wanted = handle;
        if (stack.extra->GetOriginalReferenceHandle() == wanted) {
            found = index;
        } else {
            ++index;
        }
        return found == -1 ? BSContainer::kContinue : BSContainer::kStop;
    }

    const BSPointerHandle<TESObjectREFR>& handle;
    int32_t& found;
    int32_t& index;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_e49b2a42<FindRefStackE49b2a42>(FindRefStackE49b2a42& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_e49b2a42

// @f4 0x140421870
namespace ns_BGSInventoryItem_ForEachStack_CountInventoryFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* GetInstanceData();
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Counts the items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct CountInventoryFunctor {
    // CountInventoryFunctor::IsPlayable  // src: modding community (Buffout 4 PDB)
    bool IsPlayable(TESBoundObject* object, TBO_InstanceData* instance);

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (!playableOnly || IsPlayable(object, stack.extra->GetInstanceData())) {
            if (!equippedOnly || (stack.flags & 7) != 0) {
                uint32_t n = stack.count;
                count += n < 1 ? 1 : n;
            }
        }
        return BSContainer::kContinue;
    }

    TESBoundObject* object;
    int32_t count;      // src: reasoned (+0x8)
    bool playableOnly;  // src: reasoned (+0xc)
    bool equippedOnly;  // src: reasoned (+0xd)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<CountInventoryFunctor>(CountInventoryFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_CountInventoryFunctor

// @f4 0x140421930
namespace ns_BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor {
// src: reasoned
struct SearchNode {
    uint64_t unknown00;
    uint64_t unknown08;
    SearchNode* next;
    void* form;
    uint32_t value;
};

// src: reasoned
struct SearchList {
    uint64_t unknown00;
    SearchNode* head;
};

// What the search is looking for, and what it found.  src: reasoned
struct SearchState {
    uint32_t id;
    uint32_t unknown04;
    void* found;
    void** source;
    uint32_t misses;
    uint32_t value;
};

uint32_t ExtraDataList_GetExtraLevelItemFormID(void* form);

int BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor(SearchList* list, SearchState* state)
{
    int result = 1;
    SearchNode* node = list->head;
    do {
        if (!node)
            break;
        if (ExtraDataList_GetExtraLevelItemFormID(node->form) == state->id) {
            state->found = *state->source;
            state->value = node->value;
            result = 0;
        } else {
            ++state->misses;
            state->found = 0;
            state->value = 0;
            result = 1;
        }
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_TESObjectREFR_FindLeveledItemObjectFunctor

// @f4 0x1404219a0
namespace ns_BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor {
struct Node {
    char pad00[0x10];
    Node* next;       // 0x10
    char pad18[8];
    uint32_t amount;            // 0x20
    uint32_t flags;             // 0x24
};

struct Context {
    void* target;               // 0x00
    void* arg1;                 // 0x08
    void* arg2;                 // 0x10
    char field18[8];            // 0x18
    uint32_t total;             // 0x20
    char pad24[4];
    uint8_t filtered;           // 0x28
};

bool BGSInventoryItem_Stack_HasKeyword(Node* node, void* a, void* b) throw();
void AddUnique_TESForm_BSScrapArrayAllocator(void* target, void* field) throw();

struct List {
    char pad00[8];
    Node* head;       // 0x08
    int BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor(Context* context);
};

int List::BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor(Context* context)
{
    Node* node = head;
    bool done = false;
    while (!done)
    {
        if (!node)
            done = true;
        else
        {
            if (!context->filtered || (node->flags & 7))
            {
                if (BGSInventoryItem_Stack_HasKeyword(node, context->arg2, context->arg1))
                {
                    context->total += node->amount;
                    if (context->target)
                        AddUnique_TESForm_BSScrapArrayAllocator(context->target, context->field18);
                }
            }
            node = node->next;
        }
    }
    return 1;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetKeywordItemCountFunctor

// @f4 0x140421c00
namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR {
// One 24-byte slot of the hash table's bucket array.
struct Entry {
    uint64_t m_key;             // +0x00
    uint64_t m_value;           // +0x08
    Entry* m_next;    // +0x10
};

// Stand-in for the hash table head (Q5 flagged until include/ has the class).
struct Table {
    uint32_t unk00;             // +0x00
    uint32_t m_bucketCount;     // +0x04
    void* unk08;                // +0x08
    Entry* m_end;     // +0x10

    bool BSTScatterTableKernel_GetAt_TESObjectREFR(Entry* buckets, uint32_t hash, const uint64_t* key, uint64_t* out);
};

// Looks up key in the bucket chain of the bucket array and copies the
// matched entry's value into out. Returns whether an entry was found.
bool Table::BSTScatterTableKernel_GetAt_TESObjectREFR(Entry* buckets, uint32_t hash,
                                     const uint64_t* key, uint64_t* out)
{
    Entry* found = 0;
    if (buckets != 0) {
        Entry* e = &buckets[hash & (m_bucketCount - 1)];
        if (e != 0 && e->m_next != 0) {
            uint64_t k = *key;
            for (;;) {
                if (e->m_key == k) {
                    found = e;
                    break;
                }
                e = e->m_next;
                if (e != 0 && e != m_end)
                    continue;
                break;
            }
        }
    }
    bool ok = (found != 0);
    if (ok)
        *out = found->m_value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR

// @f4 0x140421c70
namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_2 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_TESObjectREFR_2(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectREFR_2

// @f4 0x140421d40
namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_TESObjectREFR {
// AnimationSystemUtils::GetEventSourcePointersFromGraph<BSAnimationGraphEvent> // src: PDB 1.10.155

extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_TESObjectREFR(void* pGraphManager, void* pFunctor);

bool AnimationSystemUtils_GetEventSourcePointersFromGraph_TESObjectREFR(void** aspGraphManager, void* arpEventSourceA)
{
    void* pPtr = *aspGraphManager;
    if (pPtr != nullptr) {
        struct {
            void* rEventSourceA;
            bool bSuccessful;
        } functor;
        functor.rEventSourceA = arpEventSourceA;
        functor.bSuccessful = false;
        BSAnimationGraphManager_ForEachAnimationGraph_TESObjectREFR(pPtr, &functor);
        return functor.bSuccessful;
    }
    return false;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFromGraph_TESObjectREFR

// @f4 0x140421f00
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_4a6cf03d {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_4a6cf03d(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_4a6cf03d(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_4a6cf03d

// @f4 0x140422040
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_be24b7a4(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS_2; etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_be24b7a4(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_be24b7a4

// @f4 0x140422300
namespace ns_IsInArray_TESObjectREFR {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkActorValueEvents_ActorValueChangedEvent* a, const BSTEventSinkActorValueEvents_ActorValueChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key, BSTEventSinkActorValueEvents_ActorValueChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR

// @f4 0x140422360
namespace ns_IsInArray_TESObjectREFR_2 {
struct BSTEventSinkActorValueEvents_ActorValueChangedEvent;  // BSTEventSink<ActorValueEvents::ActorValueChangedEvent>

// BSTArray<BSTEventSink<ActorValueEvents::ActorValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_2(BSTEventSinkActorValueEvents_ActorValueChangedEventPtrArray& array, BSTEventSinkActorValueEvents_ActorValueChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorValueEvents_ActorValueChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_2

// @f4 0x1404223c0
namespace ns_IsInArray_TESObjectREFR_3 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAnimationGraphEvent>*, BSTEventSink<BSAnimationGraphEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAnimationGraphEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAnimationGraphEvent* a, const BSTEventSinkBSAnimationGraphEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_3(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key, BSTEventSinkBSAnimationGraphEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_3

// @f4 0x140422420
namespace ns_IsInArray_TESObjectREFR_4 {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_4(BSTEventSinkBSAnimationGraphEventPtrArray& array, BSTEventSinkBSAnimationGraphEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAnimationGraphEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_4

// @f4 0x140422480
namespace ns_IsInArray_TESObjectREFR_5 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTEventSink<InventoryInterface::CountChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkInventoryInterface_CountChangedEvent* a, const BSTEventSinkInventoryInterface_CountChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_5(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key, BSTEventSinkInventoryInterface_CountChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_5

// @f4 0x1404224e0
namespace ns_IsInArray_TESObjectREFR_6 {
struct BSTEventSinkInventoryInterface_CountChangedEvent;  // BSTEventSink<InventoryInterface::CountChangedEvent>

// BSTArray<BSTEventSink<InventoryInterface::CountChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryInterface_CountChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_6(BSTEventSinkInventoryInterface_CountChangedEventPtrArray& array, BSTEventSinkInventoryInterface_CountChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryInterface_CountChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_6

// @f4 0x140422540
namespace ns_IsInArray_TESObjectREFR_7 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Activation::Event>*, BSTEventSink<Activation::Event>*>: tells whether two items are the same.
struct BSTEventSinkActivation_EventEqualFunctor {
    bool operator()(const BSTEventSinkActivation_Event* a, const BSTEventSinkActivation_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectREFR_7(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key, BSTEventSinkActivation_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActivation_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_7

// @f4 0x1404225a0
namespace ns_IsInArray_TESObjectREFR_8 {
struct BSTEventSinkActivation_Event;  // BSTEventSink<Activation::Event>

// BSTArray<BSTEventSink<Activation::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActivation_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectREFR_8(BSTEventSinkActivation_EventPtrArray& array, BSTEventSinkActivation_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActivation_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectREFR_8

// @f4 0x140422600
namespace ns_IsInObjectArena_TESObjectREFR {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (true when an element equal to *value is in the array)
bool SegmentedPointerArray_Contains(SegmentedPointerArray* array, void* const* value)
{
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return true;
        ++current;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return false;
}
}   // namespace ns_IsInObjectArena_TESObjectREFR

// @f4 0x1404226e0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_short_bool_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_short_bool_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 2);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_short_bool_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404227a0
namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR {
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct SharedBlock {
    long refCount;
};

struct CacheEntry {
    uint32_t key;
    uint32_t unk04;
    SharedBlock* shared;
    int64_t handle;
};

struct CacheTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    CacheEntry* entries;
};

typedef void (*ReleaseCallback)(uint32_t* key, SharedBlock** shared);

int BSTScatterTableBase_KillTable_TESObjectREFR(CacheTable* self, ReleaseCallback release, bool freeAll)
{
    CacheEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->handle != 0)
            {
                uint32_t key = entry->key;
                release(&key, &entry->shared);
                SharedBlock* shared = entry->shared;
                entry->handle = 0;
                if (shared != nullptr)
                {
                    if (_InterlockedDecrement(&shared->refCount) == 0)
                    {
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
                    }
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            CacheEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, false);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectREFR

// @f4 0x1404229e0
namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiQuaternion {
struct Object;
struct Arg1;
struct Blob2;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

struct Blob2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

void BGSSaveGameBuffer_ExpandBuffer(Object*, unsigned int);

unsigned int BGSSaveGameBuffer_SaveSimpleData_NiQuaternion(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u14 + 0x10;
	if ((v0) > apThis->u10)
	{
	BGSSaveGameBuffer_ExpandBuffer(apThis, v0);
	}
	Blob2* v1 = (Blob2*)((char*)apThis->u8 + (unsigned __int64)apThis->u14);
	(*(Blob2*)((char*)apThis->u8 + (unsigned __int64)apThis->u14)).u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	v1->u8 = apArg1->u8;
	unsigned int v2 = apArg1->uc;
	v1->uc = v2;
	apThis->u14 = v0;
	return v2;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiQuaternion

// @f4 0x140422a40
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR {
// src: PC_PDB_2019 0x140422a40

struct Entry {
    uint16_t key;
    bool     value;
    uint8_t  pad03[5];
    Entry* next;
};

struct Table {
    uint32_t uiUnknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

namespace BSCRC32 { void GenerateCRC(uint32_t& auiResult, uint32_t auiKey, uint32_t auiMode); }
extern "C" Entry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR(Table* apThis, Entry* apTable);

bool BSTScatterTableKernel_SetAt_TESObjectREFR(Table* apThis, Entry* apTable, uint32_t auiHashValue, uint16_t const& arKey, bool const& arValue, void* apFunctor)
{
    (void)apFunctor;
    bool result = false;
    if (apTable)
    {
        uint32_t uiIndex = (apThis->uiSize - 1) & auiHashValue;
        Entry* pEntry = &apTable[uiIndex];
        uint16_t wanted = arKey;

        if (!pEntry->next)
        {
            Entry* pOld = pEntry;
            Entry* pTerm = apThis->pTerminator;
            pOld->key = wanted;
            pOld->value = arValue;
            pOld->next = pTerm;
            --apThis->uiFree;
            result = true;
        }
        else
        {
            Entry* pCur = pEntry;
            Entry* pFound = 0;
            do
            {
                if (pCur->key == wanted)
                {
                    pFound = pCur;
                    break;
                }
                pCur = pCur->next;
            } while (pCur != apThis->pTerminator);

            if (pFound)
            {
                pFound->value = arValue;
                result = true;
            }
            else
            {
            Entry* pNew = BSTScatterTableKernel_GetNewEntry_TESObjectREFR(apThis, apTable);
            if (pNew)
            {
                uint32_t crc;
                BSCRC32::GenerateCRC(crc, pEntry->key, 0);
                uint32_t uiNewIndex = (apThis->uiSize - 1) & crc;
                Entry* pNewEntry = &apTable[uiNewIndex];

                if (pEntry == pNewEntry)
                {
                    Entry* pOld = pEntry;
                    Entry* pNext = pOld->next;
                    pNew->key = arKey;
                    pNew->value = arValue;
                    pNew->next = pNext;
                    pOld->next = pNew;
                }
                else
                {
                    Entry* pPrev = pNewEntry;
                    while (pPrev->next != pEntry)
                        pPrev = pPrev->next;

                    memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
                    pPrev->next = pNew;
                    Entry* pOld = pEntry;
                    uint16_t k = arKey;
                    Entry* pTerm = apThis->pTerminator;
                    pOld->key = k;
                    pOld->value = arValue;
                    pOld->next = pTerm;
                }
                result = true;
            }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR

// @f4 0x140422bd0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_2 {
struct RefObj {
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool BSTScatterTableKernel_SetAt_TESObjectREFR_2(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x140422bd0
bool ScatterTable::BSTScatterTableKernel_SetAt_TESObjectREFR_2(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectREFR_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectREFR_2

// @f4 0x140422db0
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR {
// BSTScatterTableBase_SetAtImpl_TESObjectREFR: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.


void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_TESObjectREFR(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_TESObjectREFR();  // grows the table
    void BSTScatterTableBase_SetAtImpl_TESObjectREFR(const uint16_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_TESObjectREFR(const uint16_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_TESObjectREFR();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR

// @f4 0x140422e40
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectREFR_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESObjectREFR_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectREFR_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectREFR_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESObjectREFR_2(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectREFR_2

// @f4 0x140422fc0
namespace ns_TraverseAttachReferences_lambda_df62b8da {
// src: PDB 1.10.155 -- TESObjectREFR::FinishLoadGame traversal lambda
enum BSVisitControl {
    kVisitContinue = 0,
    kVisitStop = 1,
    kVisitSkip = 2
};

class HandleRef {
public:
    virtual void Unknown0();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

class ChildEntry {
public:
    virtual void Unknown0();
    ChildEntry* next;
};

class SceneNode {
public:
    virtual void Unknown0();
    char pad08[0x18];
    HandleRef handleRef;
    char pad30[0x18];
    char graphHolder[0xb8];
    void* extraList;
};

struct VisitVisitor {
    unsigned char* active;
};

struct SmartPtr {
    SceneNode* m_pObject;
};

bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* graphHolder);
ChildEntry* ExtraDataList_GetAttachRefChildren(void* extraList);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ChildEntry* entry, SmartPtr* child);

// Walks a node and its attached children depth first until the visitor stops.
int TraverseAttachReferences_lambda_df62b8da(SceneNode* node, VisitVisitor* visitor)
{
    if (node != nullptr) {
        SceneNode* child;
        ChildEntry* link;
        SmartPtr spattachChild;
        unsigned int active = IAnimationGraphManagerHolder_HasAnimationGraphManager(node->graphHolder);
        *visitor->active = static_cast<unsigned char>(active);
        int result = *visitor->active != 0;
        if (result == kVisitSkip)
            return 0;

        link = ExtraDataList_GetAttachRefChildren(node->extraList);
        while (link != nullptr) {
            if (result == kVisitStop)
                break;
            spattachChild.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(link, &spattachChild);

            // The smart-pointer copy is sequenced before reading its object.
            SmartPtr resolved = spattachChild;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            child = resolved.m_pObject;

            if (child != nullptr)
                result = TraverseAttachReferences_lambda_df62b8da(child, visitor);
            link = link->next;
            if (child != nullptr)
                child->handleRef.DecRef();
        }
        return result;
    }
    return 0;
}
}   // namespace ns_TraverseAttachReferences_lambda_df62b8da

// @f4 0x1404230b0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_1c3e61f1_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_1c3e61f1_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1c3e61f1

// @f4 0x140423180
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_4ae5afbd_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_4ae5afbd_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_4ae5afbd

// @f4 0x140423250
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4 {
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual Leaf* unka0();
};

struct Leaf {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(int arg);
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

extern void* BSShaderManager_St;

void ShadowSceneNode_AddLight_NiLight_bool(void* manager, Leaf* leaf, bool flag);

int BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->unka0()) {
            leaf->unk168(0);
            ShadowSceneNode_AddLight_NiLight_bool(BSShaderManager_St, leaf, true);
        }
        if (Node* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5c5ea8f4

// @f4 0x140423330
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a {
struct Node;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(int arg);
};

struct Node {
    uint8_t field00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        object->unk168(0);
        Node* node = object->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_5ec7cd0a

// @f4 0x1404233e0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6436565b {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_6436565b_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_6436565b(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_6436565b_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_6436565b(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6436565b

// @f4 0x1404234b0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a {
struct Child;

struct Node
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual Node* GetOwner();   // slot 4 (+0x20)
	virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
	virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void* GetKey();               // slot 20 (+0xa0)
	char pad[0x128 - 8];
	Node** children;            // +0x128
	char pad2[0x132 - 0x130];
	uint16_t childCount;                  // +0x132
};

extern void* BSShaderManager_St;
void ShadowSceneNode_RemoveLight_NiLight(void* a, void* b);

int BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a(Node* node, void* arg)
{
	int result = 0;
	if (node) {
		void* key = node->GetKey();
		if (key)
			ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, key);
		Node* owner = node->GetOwner();
		if (owner) {
			uint32_t n = owner->childCount;
			uint32_t i = 0;
			if (n != 0) {
				uint64_t offset = i;
				do {
					if (result == 1)
						break;
					Node* child = *(Node**)(offset + (char*)owner->children);
					result = BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a(child, arg);
					++i;
					offset += 8;
				} while (i < n);
			}
		}
	}
	return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6ff0289a

// @f4 0x140423580
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6f3742e5 {
class NiNode;
class NiRTTI;
class bhkNPCollisionObject;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)
    // overloaded virtuals: Visual C++ lays them out in reverse order, so this gives const at +0x18, non-const at +0x20
    virtual NiNode* IsNode();                // slot 4 (+0x20)
    virtual const NiNode* IsNode() const;    // slot 3 (+0x18)
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    char pad18[0x28 - 0x18];
};

class NiAVObject : public NiObjectNET
{
public:
    char pad28[0x120 - 0x28];
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);   // src: PC_PDB_2019 0x141d7f370
};

extern BSFixedString FixedStrings_strLimbNodeName;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVISIT_CONTINUE = 0,
        BSVISIT_STOP = 1,
        BSVISIT_SKIP_CHILDREN = 2
    };
}

// Stand-ins for the two lambdas of TESObjectREFR.cpp: the inner one (0x140415510) takes each collision object,
// the outer one finds the named node and passes the collision objects on.
struct CollisionLambda
{
    void lambda_4d9bb533_operator_call(bhkNPCollisionObject* apCollision) const;
};

struct FindNodeLambda
{
    NiAVObject*& rpFound;
    const CollisionLambda& rCollisionFunctor;

    BSVisit::BSVisitControl operator()(NiAVObject* apAVObject) const
    {
        BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
        if (apAVObject->m_kName.pData == FixedStrings_strLimbNodeName.pData)
        {
            rpFound = apAVObject;
            eResult = BSVisit::BSVISIT_SKIP_CHILDREN;
        }
        else
        {
            bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apAVObject);
            if (pCollision)
                rCollisionFunctor.lambda_4d9bb533_operator_call(pCollision);
        }
        return eResult;
    }
};

namespace BSVisit
{
    // src: PC_PDB_2019 0x140423580
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apAVObject, const FindNodeLambda& visitor)
    {
        BSVisitControl eResult = BSVISIT_CONTINUE;
        if (apAVObject)
        {
            eResult = visitor(apAVObject);
            if (eResult == BSVISIT_SKIP_CHILDREN)
            {
                eResult = BSVISIT_CONTINUE;
            }
            else
            {
                NiNode* pNode = apAVObject->IsNode();
                if (pNode)
                {
                    const unsigned int uiCount = pNode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < uiCount && eResult != BSVISIT_STOP; ++i)
                        eResult = TraverseScenegraphAVObjects(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
        return eResult;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_6f3742e5

// @f4 0x140423650
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48 {
struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* v20();

    int BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(void*** arg);
};

int Object::BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(void*** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **arg = this->v20();
        result = (**arg != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48(arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d05fcb48

// @f4 0x140423710
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_d7f8d49d_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_d7f8d49d_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d7f8d49d

// @f4 0x1404237e0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d871e172 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_d871e172_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_d871e172(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_d871e172_operator_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_d871e172(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d871e172

// @f4 0x1404238b0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164 {
struct FlagHolder {
    char pad00[0x18];
    uint16_t flags;
};

struct EntryNode {
    char pad00[0x128];
    EntryNode **children;
    char pad130[2];
    uint16_t childCount;
};

struct EntryVtbl {
    char pad00[0x20];
    EntryNode *(__fastcall *getNode)(void *self);
};

struct EntryObj {
    EntryVtbl *vptr;
};

extern FlagHolder *bhkNPCollisionObject_GetbhkNPCollisionObject(void *self);
extern void bhkNPCollisionObject_ReleaseSystemInstance(FlagHolder *holder);
extern void *NiObjectNET_GetExtraData(void *self, const char *name);
extern void BSClothExtraData_SetWorld(void *target, int value);
extern char BSClothExtraData_ExtraDataStr;

int BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(void *self, void *context);

int BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(void *self, void *context)
{
    int result = 0;

    if (self) {
        FlagHolder *holder = bhkNPCollisionObject_GetbhkNPCollisionObject(self);
        if (holder) {
            bhkNPCollisionObject_ReleaseSystemInstance(holder);
            holder->flags |= 0x80;
        }

        void *found = NiObjectNET_GetExtraData(self, &BSClothExtraData_ExtraDataStr);
        if (found)
            BSClothExtraData_SetWorld(found, 0);

        EntryNode *node = ((EntryObj *)self)->vptr->getNode(self);
        if (node) {
            unsigned int count = node->childCount;
            unsigned int i = 0;
            while (i < count && result != 1) {
                EntryNode *child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164(child, context);
                ++i;
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_e7c79164

// @f4 0x140423990
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef {
struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void* v20();

    int BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(void*** arg);
};

int Object::BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(void*** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (this) {
        **arg = this->v20();
        result = (**arg != nullptr);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = this->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = child->BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef(arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_f3a0daef

// @f4 0x140423a50
namespace ns_BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector {
class NiNode;

// src: RTTI (NiAVObject); only the virtual function used here is named.
class NiAVObject
{
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual NiNode* IsNode();
};

// src: modding community (NiTObjectArray)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    T GetAt(uint32_t index) const { return data[index]; }

    T*       data;     // 0x08
    uint16_t capacity; // 0x10
    uint16_t count;    // 0x12
    uint16_t used;
    uint16_t growBy;
};

// src: RTTI (NiNode); layout src: modding community.
class NiNode : public NiAVObject
{
public:
    uint8_t                     unk008[0x118];
    NiTObjectArray<NiAVObject*> children; // 0x120
};

struct SceneVisitor;

uint32_t CurrentPlaneCollector_operator_call(SceneVisitor* visitor, NiAVObject* object);

// Visits the object and then its children, depth first. The visitor returns 2 to skip an object's subtree and
// 1 to stop the whole traversal.
uint32_t BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(NiAVObject* object, SceneVisitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        result = CurrentPlaneCollector_operator_call(visitor, object);
        if (result == 2)
        {
            result = 0;
        }
        else
        {
            NiNode* node = object->IsNode();
            if (node)
            {
                uint32_t count = node->children.count;
                for (uint32_t index = 0; index < count; ++index)
                {
                    if (result == 1)
                        break;
                    result = BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector(node->children.GetAt(index), visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_CurrentPlaneCollector

// @f4 0x140423b20
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_428baf66 {
extern char BSLightingShaderProperty_ms_RTTI;

enum BSVisitControl
{
    kContinue = 0,
    kStop = 1
};

struct Property
{
    virtual void unk00();
    virtual void unk08();
    virtual const void* unk10();

    char field08[0xda];
    unsigned short unkE2;
};

struct Geometry
{
    char unk000[0x138];
    Property* mpProperty;
};

struct Node;

struct SceneObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Geometry* unk40();
};

struct ChildPointer
{
    operator SceneObject*() const { return mpObject; }

    SceneObject* mpObject;
};

struct ChildArray
{
    const ChildPointer& operator[](unsigned int auiIndex) const { return mpBase[auiIndex]; }

    ChildPointer* mpBase;
    unsigned short musCapacity;
    unsigned short musSize;
};

struct Node
{
    char unk000[0x128];
    ChildArray mChildren;
};

struct Visitor
{
    BSVisitControl operator()(Geometry* apGeometry) const
    {
        if (apGeometry->mpProperty && apGeometry->mpProperty->unk10() == &BSLightingShaderProperty_ms_RTTI)
        {
            apGeometry->mpProperty->unkE2 = 1;
        }
        return kContinue;
    }
};

// src: PC_PDB_2019 0x140423b20
BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_428baf66(SceneObject* apAVObject, const Visitor& arVisitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject)
    {
        Geometry* geometry = apAVObject->unk40();
        if (geometry)
        {
            result = arVisitor(geometry);
        }
        else
        {
            Node* node = apAVObject->unk20();
            if (node)
            {
                const unsigned int size = node->mChildren.musSize;
                for (unsigned int i = 0; i < size; ++i)
                {
                    if (result == kStop)
                    {
                        break;
                    }
                    result = BSVisit_TraverseScenegraphGeometries_lambda_428baf66(node->mChildren[i], arVisitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_428baf66

// @f4 0x140423c10
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4bdac7d4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4bdac7d4_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4

// @f4 0x140423cf0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f {
// Whether a scene graph walk goes on or stops.
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};

// The physics data a collision object points at; the walk marks it.
struct CollisionData {
    uint8_t pad00[0x20];
    bool bMarked;
};

class CollisionObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();

    uint8_t pad08[0x18];
    CollisionData* pData;
};

class Node;

class AVObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();

    uint8_t pad08[0x100 - 0x08];
    CollisionObject* m_spCollisionObject;
    uint8_t pad108[0x120 - 0x108];
};

class Node : public AVObject {
public:
    void* childrenVtable;
    AVObject** children;
    uint16_t capacity;
    uint16_t size;
};

// The visitor: marks the physics data of each collision object it reaches.
struct Visitor {
    BSVisitControl operator()(CollisionObject* collision) const
    {
        if (collision->unkc8() && collision->pData)
            collision->pData->bMarked = true;
        return kContinue;
    }
};

// src: PC_PDB_2019 0x140423cf0
BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f(AVObject* apAVObject, const Visitor& visitor)
{
    BSVisitControl result = kContinue;
    if (apAVObject) {
        CollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision)
            result = visitor(collision);
        Node* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->size;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == kStop)
                    break;
                AVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65fa405f

// @f4 0x140423db0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_caabe569 {
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void* unkc8();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    void* unk00;
    void* unk08;
};

struct Counter {
    uint8_t unk00[0x6c];
    int count;
};

void lambda_4d9bb533_operator_call(void* target, void* source);

int BSVisit_TraverseScenegraphNPCollision_lambda_caabe569(Object* object, Visitor* visitor)
{
    int result = 0;
    if (object) {
        Object* owner = *(Object**)((uint8_t*)object + 0x100);
        if (owner) {
            if (owner->unkc8()) {
                lambda_4d9bb533_operator_call(visitor->unk00, owner);
                ++((Counter*)visitor->unk08)->count;
                result = 0;
            }
        }
        if (Node* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_caabe569(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_caabe569

// @f4 0x140423e80
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a848c772 {
int BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(__int64, __int64);

int BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(__int64 a0, __int64 a1)
{
    uint32_t v1005;
    __int64 v1006;
    int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;

    __int64 v1024;

    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1044;
    __int64 v1045;
    __int64 v1050;
    __int64 v_lh2;
    unsigned int v1059;
    int v_lh0;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(a0));
    v1007 = (int)(v1005);
    __int64 v1015;
    if ((__int64)(a0) != (__int64)0) {
        __int64 v1025;
        v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 256));
        if (v1008 != (__int64)0) {
            v1009 = (__int64)(*(__int64*)((char*)(v1008)));
            v1010 = (__int64)(v1008);
            v1015 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1009) + 200)))((__int64)(v1010));
            if (v1015 != (__int64)0) {
                v1024 = (__int64)((__int64)(a1));
                v1025 = (__int64)(*(__int64*)((char*)(v1024)));
                if ((__int64)*(__int64*)((char*)(v1025)) == (__int64)(v1007)) {
                    *(__int64*)((char*)(v1025)) = (__int64)(v1008);
                }
                v1026 = (__int64)(*(__int64*)((char*)(v1024) + 8));
                *(int*)((char*)(v1026)) += (int)1;
                v1027 = (__int64)(*(__int64*)((char*)(v1024) + 16));
                v1028 = (__int64)(*(__int64*)((char*)(v1008)));
                v1029 = (__int64)(*(__int64*)((char*)(v1027)));
                v1030 = (__int64)(v1008);
                ((void (*)(__int64, __int64))(*(__int64*)((char*)(v1028) + 360)))((__int64)(v1030), (__int64)(v1029));
            }
        }
        v1044 = (__int64)(*(__int64*)((char*)(v1006)));
        v1045 = (__int64)(v1006);
        v1050 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1044) + 32)))((__int64)(v1045));
        v_lh2 = (__int64)(v1050);
        if (v1050 != (__int64)0) {
            v1059 = (unsigned int)(*(unsigned short*)((char*)(v1050) + 306));
            v_lh0 = (int)(v1059);
            if (v1059 != (unsigned int)0) {
                v1060 = (__int64)((__int64)(a1));
                v1061 = (__int64)(v1005);
                L140423f12:;
                if (v1007 != (int)1) {
                    v1062 = (__int64)(*(__int64*)((char*)(v1050) + 296));
                    v1063 = (__int64)(v1060);
                    v1064 = (__int64)(*(__int64*)((char*)(v1061) + v1062));
                    v1007 = (int)(BSVisit_TraverseScenegraphNPCollision_lambda_a848c772((__int64)(v1064), (__int64)(v1063)));
                    v1005 = v1005 + (uint32_t)1;
                    v1061 = (__int64)(v1061 + (__int64)8);
                    v1050 = (__int64)(v_lh2);
                    if (v1005 < (uint32_t)(v_lh0)) goto L140423f12;
                }
            }
        }
    }
    return v1007;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a848c772

// @f4 0x140423f60
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
// BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6b9008> > in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): BSVisit::TraverseScenegraphNPCollision<<lambda_cdd2bb87b239c9bcd6ebe5cfff6)
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c4262e3a

// @f4 0x140424040
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87 {
namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x140424040
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cdd2bb87

// @f4 0x140424120
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_6afb665b {
// BSVisit_TraverseScenegraphNodes_lambda_6afb665b: walks a scene graph depth first. Each node is handed to lambda_6afb665b_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_6afb665b_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_6afb665b(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_6afb665b_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_6afb665b(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_6afb665b

// @f4 0x1404241e0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_8968cc37 {
struct SceneObject;
struct SceneNode;
struct TraversalContext;

struct SceneObjectVtable
{
    typedef void (*Operation)();
    Operation objectOperations[4];
    SceneNode* (*asNode)(SceneObject* object);
    Operation nodeOperations[40];
    void (*prepareChildren)(SceneNode* node, bool recursive);
};

struct SceneObject
{
    const SceneObjectVtable* vtable;
};

struct SceneNode : SceneObject
{
    uint8_t sceneObjectState[0x120];
    SceneObject** children;
    uint16_t childCapacity;
    uint16_t childLimit;
    uint16_t childCount;
    uint16_t growthIncrement;
};

uint32_t BSVisit_TraverseScenegraphNodes_lambda_8968cc37(SceneObject* object, TraversalContext* context)
{
    uint32_t result = 0;
    if (object)
    {
        SceneNode* node = object->vtable->asNode(object);
        if (node)
        {
            node->vtable->prepareChildren(node, true);
            uint32_t count = node->childLimit;
            for (uint32_t index = 0; index < count && result != 1; ++index)
            {
                SceneObject* child = node->children[index];
                if (child)
                {
                    result = BSVisit_TraverseScenegraphNodes_lambda_8968cc37(child, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_8968cc37

// @f4 0x1404242b0
namespace ns_BSVisit_TraverseScenegraphNodes_CullAddonsFunctor {
struct Node;

struct SceneObject
{
    virtual ~SceneObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Node* CastToNode();
};

// The node's child array (an object array at +0x120 of the node).
struct ChildArray
{
    const void* const* vtable;
    SceneObject** data;
    uint16_t capacity;
    uint16_t count;
};

struct Node : SceneObject
{
    ChildArray& GetChildren() { return *reinterpret_cast<ChildArray*>(reinterpret_cast<uint8_t*>(this) + 0x120); }
};

struct NodeVisitor
{
    int CullAddonsFunctor_operator_call(SceneObject* object);
};

// Visits a node and, unless the visitor skips or stops, every child below it.
int BSVisit_TraverseScenegraphNodes_CullAddonsFunctor(SceneObject* object, NodeVisitor* visitor)
{
    int result = 0;
    if (object)
    {
        Node* node = object->CastToNode();
        if (node)
        {
            result = visitor->CullAddonsFunctor_operator_call(node);
            if (result == 2)
                result = 0;
            else
            {
                ChildArray& children = node->GetChildren();
                uint32_t count = children.count;
                for (uint32_t i = 0; i < count; ++i)
                {
                    if (result == 1)
                        break;
                    SceneObject* child = children.data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_CullAddonsFunctor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_CullAddonsFunctor

// @f4 0x140424370
namespace ns_BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor {
struct TESForm;
struct TESBoundObject;
struct BGSEquipSlot;
struct ExtraDataList;
struct InventoryStack;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

struct BGSObjectInstance
{
    TESForm* object;
    TBO_InstanceData* instanceData;
};

struct BGSInventoryEquipSlots
{
    BGSInventoryEquipSlots(unsigned int slots) : uiSlots(slots) {}
    bool QSlot(unsigned int index) const { return (uiSlots & (1u << index)) != 0; }

    unsigned int uiSlots;
};

struct InventoryStack
{
    void* vtable;
    unsigned int refCount;
    int unk0C;
    InventoryStack* next;
    ExtraDataList* extraData;
    uint32_t count;
    uint16_t flags;
    uint16_t unk26;

    BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(flags & 7); }
};

struct TESObjectREFR
{
    void* vtable;
};

struct BGSInventoryItem
{
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject* apObject, InventoryStack* apStack);

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ClearEquipFlagsFunctor : public StackDataWriteFunctor
    {
    public:
        virtual void WriteDataImpl(TESBoundObject* apObject, InventoryStack* apStack);
    };

    TESBoundObject* pObject;
    InventoryStack* spStackData;

    void MergeStacks();

    template <class T>
    void Unequip(T& arPostProcessFunc);
};

struct CompletelyRemoveWornFunctor
{
    TESObjectREFR* rRef;
};

extern "C" TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* list);
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance* result, TESForm* object, TBO_InstanceData* instanceData);
extern "C" const BGSEquipSlot* BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(const BGSObjectInstance& object, uint32_t index);
extern "C" void BGSInventoryItem_StackDataWriteFunctor_WriteData(BGSInventoryItem::StackDataWriteFunctor* functor, TESBoundObject* object, InventoryStack* stack);

// src: PC_PDB_2019 0x140424370
template <>
void BGSInventoryItem::Unequip<CompletelyRemoveWornFunctor>(CompletelyRemoveWornFunctor& arPostProcessFunc)
{
    InventoryStack* stack = spStackData;
    while (stack)
    {
        if (stack->flags & 7)
        {
            TESForm* itemObject = (TESForm*)pObject;
            BGSObjectInstance object;
            BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&object, itemObject, ExtraDataList_GetInstanceData(stack->extraData));
            BGSInventoryEquipSlots equipSlots = stack->GetEquipSlots();
            for (unsigned int i = 0; i < 3; ++i)
            {
                if (equipSlots.QSlot(i))
                {
                    TESForm* equipObject = object.object;
                    const BGSEquipSlot* equipSlot = BGSEquipType_GetEquipSlot_BGSObjectInstance_u_int(object, i);
                    BGSObjectInstance equipInstance;
                    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&equipInstance, equipObject, 0);

                    void** vtable = *(void***)arPostProcessFunc.rRef;
                    ((void (*)(void*, BGSObjectInstance*, const BGSEquipSlot*))vtable[0x3b0 / 8])(
                        arPostProcessFunc.rRef, &equipInstance, equipSlot);

                    TBO_InstanceData* shared = equipInstance.instanceData;
                    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
                        delete shared;
                }
            }

            ClearEquipFlagsFunctor clearFlags;
            clearFlags.bShouldSplitStacks = true;
            BGSInventoryItem_StackDataWriteFunctor_WriteData(&clearFlags, pObject, stack);

            TBO_InstanceData* shared = object.instanceData;
            if (shared && _InterlockedDecrement(&shared->refCount) == 0)
                delete shared;
        }
        stack = stack->next;
    }

    MergeStacks();
}
}   // namespace ns_BGSInventoryItem_Unequip_CompletelyRemoveWornFunctor

// @f4 0x140424560
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_TESObjectREFR(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectREFR

// @f4 0x1404246e0
namespace ns_hkSignal2_hasSubscription {
void* hkSignal_find(void* a, void* b, const void* data, uint32_t size);

bool hkSignal2_hasSubscription(void* a, void* b, void* value)
{
    return hkSignal_find(a, b, &value, sizeof(value)) != NULL;
}
}   // namespace ns_hkSignal2_hasSubscription

// @f4 0x140424750
namespace ns_hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char {
// src: PDB 1.10.155 - hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>::subscribe<void (*)(hknpEventHandlerInput const &,hknpEvent const &)>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_vftable[]; // GlobalSlot vftable
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(Signal* signal, const void* method)
{
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_GlobalSlot_void_cdecl_hknpEventHandlerInput_hknpEvent_vftable;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char

// @f4 0x1404247f0
namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstanceT_TESObjectARMO {
void BGSObjectInstance_ctor_BGSObjectInstance(void* apThis);

void* BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstanceT_TESObjectARMO(void* apThis)
{
	BGSObjectInstance_ctor_BGSObjectInstance(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectARMO_ctor_BGSObjectInstanceT_TESObjectARMO

// @f4 0x140424810
namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_BGSObjectInstanceT_TESObjectWEAP {
void BGSObjectInstance_ctor_BGSObjectInstance(void* apThis);

void* BGSObjectInstanceT_TESObjectWEAP_ctor_BGSObjectInstanceT_TESObjectWEAP(void* apThis)
{
	BGSObjectInstance_ctor_BGSObjectInstance(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_BGSObjectInstanceT_TESObjectWEAP

// @f4 0x140424830
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_u_int {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_u_int(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTEventSource_BSAnimationGraphEvent_ctor_u_int
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1404248a0
namespace ns_BSScrapArray_NiAVObject_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiAVObject_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiAVObject_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiAVObject_ctor_void

// @f4 0x1404248d0
namespace ns_BSScrapArray_TESBoundObject_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESBoundObject_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESBoundObject_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESBoundObject_ctor_void

// @f4 0x140424900
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTTuple_bhkNPCollisionObject_bhkNPCollisionObject_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424970
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ColObjSaveLoad_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ColObjSaveLoad_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace ns_BSScrapArray_ColObjSaveLoad_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1404249e0
namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ctor_void

// @f4 0x140424a10
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_ctor_TESObjectREFR {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_ctor_TESObjectREFR(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_ctor_TESObjectREFR
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424ac0
namespace ns_BSTArray_ctor_TESObjectREFR {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR

// @f4 0x140424ae0
namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Activation_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140424b00
namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_u_int {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_u_int(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSource_BSAnimationGraphEvent_BSScrapArrayAllocator_ctor_u_int

// @f4 0x140424b70
namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_DECAL_CREATION_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x140424b90
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ctor_void

// @f4 0x140424bc0
namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x208);
    return self;
}
}   // namespace ns_BSTArray_TBO_InstanceData_BSTSmallArrayHeapAllocator_512_ctor

// @f4 0x140424bf0
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ctor_void

// @f4 0x140424c20
namespace ns_BSTArray_ctor_TESObjectREFR_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectREFR_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_2

// @f4 0x140424c40
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_TESObjectREFR_3 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_TESObjectREFR_3(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_3
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424cb0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace ns_BSTArray_ColObjSaveLoad_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424d20
namespace ns_BSTArray_ctor_TESObjectREFR_4 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_TESObjectREFR_4();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_TESObjectREFR_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_4

// @f4 0x140424d50
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_ctor_TESObjectREFR_5 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_ctor_TESObjectREFR_5(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_5
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140424fd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ActorValueEvents_ActorValueChangedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_ActorValueEvents_ActorValueChangedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140425040
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Activation_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_Activation_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Activation_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140425130
namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_HavokBodySaveLoad_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1404252e0
namespace ns_BSTSmallArray_TBO_InstanceData_64_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* BSTSmallArray_TBO_InstanceData_64_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x208);
    return self;
}
}   // namespace ns_BSTSmallArray_TBO_InstanceData_64_ctor

// @f4 0x1404254c0
namespace ns_NiTMap_ctor_TESObjectREFR {
class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* NiMalloc_u_int64(unsigned int size);
void* memset_2(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(NiMalloc_u_int64(hashSize * 8));
        memset_2(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@V?$BSPointerHandle@VTESObjectREFR@@V?$BSUntypedPointerHandle@$0BF@$04@@@@V1@@@6B@)
template <>
NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >>(hashSize)
{
}
}   // namespace ns_NiTMap_ctor_TESObjectREFR

// @f4 0x140425520
namespace ns_NiTMapBase_ctor_TESObjectREFR {
extern "C" void *NiMalloc_u_int64(unsigned int bytes);
extern "C" char NiTMapBase_vftable_3;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *NiTMapBase_ctor_TESObjectREFR(unsigned int buckets_);
};

MapStub *MapStub::NiTMapBase_ctor_TESObjectREFR(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &NiTMapBase_vftable_3;
    this->size = 0;

    void *table = NiMalloc_u_int64(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace ns_NiTMapBase_ctor_TESObjectREFR

// @f4 0x1404255e0
namespace ns_BGSDecalGroup_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Decals placed together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSDecalGroup {
public:
    BGSDecalGroup(bool permanent, bool skinned);

    bool permanent;
    bool skinned;
    BSTArray decals;
    BSTArray geometry;
};

// src: modding community (Buffout 4 PDB)
BGSDecalGroup::BGSDecalGroup(bool permanent, bool skinned) : permanent(permanent), skinned(skinned)
{
}
}   // namespace ns_BGSDecalGroup_ctor

// @f4 0x140425630
namespace ns_BGSHavokSaveData_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* __restrict m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint32_t m38; // +0x38
    char pad3c[0x4];
    void* m40; // +0x40
    void* m48; // +0x48
    void* __restrict m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    char m70; // +0x70
};

void BSTObjectArenaScrapAllocBase_ctor(void*) throw();
void* BGSHavokSaveData_ctor(Object* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    apArg1->m8 = 0;
    (&apArg1->m18)[0] = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    (&apArg1->m30)[0] = 0;
    (&apArg1->m38)[0] = 0;
    (&apArg1->m10)[0] = &apArg1->m8;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace ns_BGSHavokSaveData_ctor

// @f4 0x1404256f0
namespace ns_BSTextureExtra_ctor {
extern uint8_t BSTextureExtra_vftable[];
void NiExtraData_ctor_void();

uint64_t * BSTextureExtra_ctor(uint64_t *argument1,int64_t argument2)

{
  NiExtraData_ctor_void();
  *argument1 = (uint64_t)BSTextureExtra_vftable;
  argument1[3] = argument2;
  if (argument2 != 0) {
        _InterlockedIncrement((long *)((int *)(argument2 + 8)));
  }
  return argument1;
}
}   // namespace ns_BSTextureExtra_ctor

// @f4 0x140425750
namespace ns_BGSInventoryList_CanUnequipObjectFunctor_ctor {
// Initialises the base object.  src: reasoned name
extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(void* aSelf, void* a2);

// The value passed by value.  src: reasoned name
struct IntRef
{
    int m_iValue;
};

// The object being initialised.  src: reasoned name
struct Self
{
    char pad000[0x10];
    int m_i10;             // 0x10
    unsigned char m_uc14;  // 0x14
};

// Initialises the object and marks it ready.
// src: reasoned name
Self* BGSInventoryList_CanUnequipObjectFunctor_ctor(Self* self, void* a2, IntRef a3)
{
    BGSObjectInstance_ctor_BGSObjectInstance(self, a2);
    self->m_i10 = a3.m_iValue;
    self->m_uc14 = 1;
    return self;
}
}   // namespace ns_BGSInventoryList_CanUnequipObjectFunctor_ctor

// @f4 0x140425930
namespace ns_CurrentPlaneCollector_ctor {
void* BSTArrayBase_ctor(BSTArrayBase* base);

struct RefCountedTarget
{
    char pad00[0x08];
    long refCount;
};

struct Holder
{
    void* data;
    void** items;
    uint32_t count;
    uint32_t unk14;
    BSTArrayBase base;
    RefCountedTarget* target;
};

Holder* CurrentPlaneCollector_ctor(Holder* self, RefCountedTarget* target)
{
    self->data = 0;
    self->items = 0;
    self->count = 0;
    BSTArrayBase_ctor(&self->base);
    self->target = target;
    if (target != 0)
        _InterlockedIncrement(&target->refCount);
    return self;
}
}   // namespace ns_CurrentPlaneCollector_ctor

// @f4 0x1404259b0
namespace ns_FindEquippedObjectFunctor_ctor {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
};

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, unsigned int, unsigned int);

Object* FindEquippedObjectFunctor_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	apThis->u0 = auiArg1;
	apThis->u8 = (unsigned int)auiArg2;
	apThis->uc = (unsigned int)auiArg3;
	BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&apThis->k10, 0, 0);
	return apThis;
}
}   // namespace ns_FindEquippedObjectFunctor_ctor

// @f4 0x140425af0
namespace ns_GetBestAmmoFunctor_ctor {
// vftables bound by the shared symbol map (src: RTTI).
extern char InventoryScoringFunctor_vftable;
extern char GetBestAmmoFunctor_vftable;

void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* object, void* first, void* second);

// src: RTTI (GetBestAmmoFunctor vftable reference in this function).
struct GetBestAmmoFunctor {
    void* vftable;
    void* source;
    void* boundObject;
    void* handle;
    int index;
    float bestScore;

    GetBestAmmoFunctor(void* source);
};

GetBestAmmoFunctor::GetBestAmmoFunctor(void* source) {
    this->source = source;
    this->vftable = &InventoryScoringFunctor_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&this->boundObject, 0, 0);
    this->index = 0;
    this->vftable = &GetBestAmmoFunctor_vftable;
    this->bestScore = -3.4028234663852886e38f;
}
}   // namespace ns_GetBestAmmoFunctor_ctor

// @f4 0x140425b40
namespace ns_GetBestArmorFunctor_ctor {
// src: PC_PDB_2019 0x140425b40 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;
class TESForm;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

class InventoryScoringFunctor
{
public:
    InventoryScoringFunctor(void* aunk08) : unk08(aunk08), unk20(0), unk24((uint32_t)0xff7fffff), m10(0, 0) {}
    virtual ~InventoryScoringFunctor();

    void* unk08;   // 08
    BGSObjectInstance m10;   // 10
    uint32_t unk20;   // 20
    uint32_t unk24;   // 24
};

enum BIPED_OBJECT {};

class GetBestArmorFunctor : public InventoryScoringFunctor
{
public:
    GetBestArmorFunctor(TESForm const*, BIPED_OBJECT, bool);

    BIPED_OBJECT eBipedObject;   // 28 BIPED_OBJECT
    bool bUseCannotWear;   // 2C
};

GetBestArmorFunctor::GetBestArmorFunctor(TESForm const* apUser, BIPED_OBJECT aeBipedObject, bool abUseCannotWear)
    : InventoryScoringFunctor((void*)apUser), eBipedObject((BIPED_OBJECT)(uint32_t)aeBipedObject), bUseCannotWear(abUseCannotWear)
{
}
}   // namespace ns_GetBestArmorFunctor_ctor

// @f4 0x140425bb0
namespace ns_GetBestLightFunctor_ctor {
extern "C" void* InventoryScoringFunctor_vftable;
extern "C" void* GetBestLightFunctor_vftable;
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* self, uint64_t a, uint64_t b);

struct GetBestLightFunctor_ctor_Struct {
    void* vtable;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" GetBestLightFunctor_ctor_Struct* GetBestLightFunctor_ctor(GetBestLightFunctor_ctor_Struct* self, void* arg)
{
    self->unk08 = arg;
    self->vtable = &InventoryScoringFunctor_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(reinterpret_cast<uint8_t*>(self) + 0x10, 0, 0);
    self->unk20 = 0;
    self->vtable = &GetBestLightFunctor_vftable;
    self->unk24 = 0xFF7FFFFF;
    return self;
}
}   // namespace ns_GetBestLightFunctor_ctor

// @f4 0x140425c00
namespace ns_GetBestWeaponFunctor_ctor {
// InventoryScoringFunctor vftable, then GetBestWeaponFunctor vftable.
extern const unsigned char InventoryScoringFunctor_vftable[];
extern const unsigned char GetBestWeaponFunctor_vftable[];
// BIPED_OBJECT values indexed by WEAPON_TYPE.
extern const int weaponToBipedObject[];

extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* pInstance, void* pArg2, void* pArg3);

struct TESForm;

struct BGSObjectInstance {
    char storage[0x10];
};

// GetBestWeaponFunctor  // src: PDB 1.10.155
struct GetBestWeaponFunctor {
    const unsigned char* __vftable;
    const TESForm* pUser;
    BGSObjectInstance BestCandidate;
    unsigned int uiBestCandidateCount;
    float fBestScore;
    int eCombatWeaponType;
    int eWeaponType;
    int eBipedObject;
};

// GetBestWeaponFunctor::GetBestWeaponFunctor  // src: PDB 1.10.155
GetBestWeaponFunctor* GetBestWeaponFunctor_ctor(GetBestWeaponFunctor* pThis,
                                    const TESForm* apUser,
                                    int aeCWType,
                                    int aeWType,
                                    bool abUseCannotWear)
{
    pThis->pUser = apUser;
    pThis->__vftable = InventoryScoringFunctor_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&pThis->BestCandidate, nullptr, nullptr);
    pThis->__vftable = GetBestWeaponFunctor_vftable;
    pThis->uiBestCandidateCount = 0;
    pThis->fBestScore = -3.402823466e38f;
    pThis->eCombatWeaponType = aeCWType;
    pThis->eWeaponType = aeWType;
    pThis->eBipedObject = -1;
    if (abUseCannotWear) {
        pThis->eBipedObject = (static_cast<unsigned int>(aeWType) <= 0xB)
                                 ? weaponToBipedObject[aeWType]
                                 : 0x20;
    }
    return pThis;
}
}   // namespace ns_GetBestWeaponFunctor_ctor

// @f4 0x140425cd0
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// The engine's dynamic array; the two parts are set up by their own out-of-line constructors.  The count part
// starts at its only member, which is how its address is taken here.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }
};

class ExtraDataList;
class TESBoundObject;

class TESObjectREFR {
public:
    // Visits the inventory items that belong to an outfit.
    class HandleOutfitItemsFunctor {
    public:
        union SecondData {
            unsigned int uiStackIndex;
            void* pData;
        };
        typedef void (*SetSecondDataFunction)(ExtraDataList& arExtra, unsigned int auiIndex, SecondData& arData);

        HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR& arInventoryOwner);
        virtual ~HandleOutfitItemsFunctor();

        static void SetSecondDataAsStackIndex(ExtraDataList& arExtra, unsigned int auiIndex, SecondData& arData);

        BSTArray<void*> m_Items;
        unsigned int m_uiItemCount;
        unsigned int m_uiOutfitID;
        TESBoundObject* m_pCurrentObject;
        TESObjectREFR* m_pInventoryOwner;
        SetSecondDataFunction m_pfnSetSecondData;
    };
};

// src: PC_PDB_2019 0x140425cd0
TESObjectREFR::HandleOutfitItemsFunctor::HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR& arInventoryOwner)
    : m_uiItemCount(0), m_uiOutfitID(auiOutfitID), m_pCurrentObject(0), m_pInventoryOwner(&arInventoryOwner),
      m_pfnSetSecondData(SetSecondDataAsStackIndex)
{
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_ctor

// @f4 0x140425dd0
namespace ns_InventoryScoringFunctor_ctor {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned int u20;
	unsigned int u24;
};

extern void* InventoryScoringFunctor_vftable[];
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, unsigned int, unsigned int);

Object* InventoryScoringFunctor_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u8 = auiArg1;
	apThis->pVtable = InventoryScoringFunctor_vftable;
	BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&apThis->k10, 0, 0);
	apThis->u20 = 0;
	apThis->u24 = 0xff7fffff;
	return apThis;
}
}   // namespace ns_InventoryScoringFunctor_ctor

// @f4 0x140425e50
namespace ns_NonActorMagicCaster_ctor_TESObjectREFR {
// NonActorMagicCaster's constructor: builds the BSExtraData base, installs both vtables, records the
// reference that owns the caster and clears the following state word.
// src: RTTI (??_7NonActorMagicCaster@@6B@)

class TESObjectREFR;
class BSExtraData;

void ExtraMagicCaster_ctor(BSExtraData* caster);   // BSExtraData's constructor

class __declspec(novtable) BSExtraData {
public:
    BSExtraData() { ExtraMagicCaster_ctor(this); }
    virtual ~BSExtraData();

    void* next;      // +0x08
    uint16_t unk10;
    uint8_t type;
};

class __declspec(novtable) MagicCaster {
public:
    virtual ~MagicCaster();

    uint8_t unk08[0x48 - 0x8];
};

struct CasterState {
    CasterState() : value(0) {}

    uint32_t value;
};

class NonActorMagicCaster : public BSExtraData, public MagicCaster {
public:
    NonActorMagicCaster(TESObjectREFR* ref);
    virtual ~NonActorMagicCaster();

    TESObjectREFR* ref;   // +0x60
    CasterState unk68;   // +0x68
};

NonActorMagicCaster::NonActorMagicCaster(TESObjectREFR* ref) : ref(ref)
{
}
}   // namespace ns_NonActorMagicCaster_ctor_TESObjectREFR

// @f4 0x140425ef0
namespace ns_OwnedController_ctor_TESObjectREFR_TESEffectShader_TESObjectREFR_NiAVObject {
class NiAVObject
{
public:
    virtual void v0();
    volatile long refCount;     // 0x08
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) _InterlockedIncrement(&m_pObject->refCount); }
    T* m_pObject;
};

class TESEffectShader;
class BGSArtObject;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out, TESObjectREFR* ref) throw();

class ReferenceEffectController
{
public:
    virtual void v0();
};

class OwnedController : public ReferenceEffectController
{
public:
    OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride);
    virtual void v0();
    void SetTargetReference(TESObjectREFR* apTarget) throw();
    void UpdateAttachRootOverride() throw();

    TESEffectShader* pShader;           // 0x08
    BGSArtObject* pArt;                 // 0x10
    NiPointer<NiAVObject> spAttachRootOverride;   // 0x18
    uint32_t hTarget;                   // 0x20
    uint32_t hFacingTarget;             // 0x24
};

// src: PC_PDB_2019 0x140425ef0
OwnedController::OwnedController(TESObjectREFR* apTarget, TESEffectShader* apShader, TESObjectREFR* apFacingTarget, NiAVObject* apAttachRootOverride)
    : pShader(apShader), pArt(0), spAttachRootOverride(apAttachRootOverride), hTarget(0), hFacingTarget(0)
{
    if (apFacingTarget && (apFacingTarget->m_uiRefCount & 0x3ff) == 0)
        hFacingTarget = BSUntypedPointerHandle_21_5_hNull;
    else {
        uint32_t out;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out, apFacingTarget);
        hFacingTarget = out;
    }
    SetTargetReference(apTarget);
    UpdateAttachRootOverride();
}
}   // namespace ns_OwnedController_ctor_TESObjectREFR_TESEffectShader_TESObjectREFR_NiAVObject

// @f4 0x140427070
namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void TESObjectREFR_HandleOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_TESObjectREFR_HandleOutfitItemsFunctor_dtor

// @f4 0x1404270e0
namespace ns_LOADED_REF_DATA_dtor {
extern "C" {
    void BSModelDB_HandleListHead_Clear(void* param);
}

struct RefCountedObject {
    void* vtable;
    uint32_t refCount;
};

struct TargetContainer {
    void* unk_field_0;
    RefCountedObject* obj;
};

void LOADED_REF_DATA_dtor(TargetContainer* self) {
    RefCountedObject* obj = self->obj;

    if (obj != nullptr) {
        if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
            void** vtable_ptr = (void**)obj->vtable;
            typedef void (*DestructorFn)(void*);
            DestructorFn destructor = (DestructorFn)vtable_ptr[1];
            destructor(obj);
        }
    }

    BSModelDB_HandleListHead_Clear(self);
}
}   // namespace ns_LOADED_REF_DATA_dtor

// @f4 0x140427110
namespace ns_OwnedCameraEffectController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};
void ReferenceEffectController_dtor(Object* apThis);

void OwnedCameraEffectController_dtor(Object* apThis)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	ReferenceEffectController_dtor(apThis);
}
}   // namespace ns_OwnedCameraEffectController_dtor

// @f4 0x140427150
namespace ns_RemoveOutfitItemsFunctor_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void RemoveOutfitItemsFunctor_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_RemoveOutfitItemsFunctor_dtor

// @f4 0x140427190
namespace ns_TESObjectREFRFactory_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* TESObjectREFRFactory_vftable[];
void IFormFactory_UnregisterFormFactory(unsigned char);
void IFormFactory_dtor(Object*);

void TESObjectREFRFactory_dtor(Object* apThis)
{
	apThis->pVtable = TESObjectREFRFactory_vftable;
	IFormFactory_UnregisterFormFactory(0x40);
	IFormFactory_dtor(apThis);
}
}   // namespace ns_TESObjectREFRFactory_dtor

// @f4 0x1404271c0
namespace ns_hkSignal2_GlobalSlot_operator_new_TESObjectREFR {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008(uint32_t value);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    VirtualObject* unknown058;
};

void hkSignal2_GlobalSlot_operator_new_TESObjectREFR()
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->unknown058->unknown008(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_new_TESObjectREFR

// @f4 0x1404271f0
namespace ns_BGSWaterCollisionManager_AutoWater_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BGSWaterCollisionManager_AutoWater_operator_new(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 16, true);
}
}   // namespace ns_BGSWaterCollisionManager_AutoWater_operator_new

// @f4 0x140427240
namespace ns_hkSignal2_GlobalSlot_operator_delete_TESObjectREFR {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_GlobalSlot_operator_delete_TESObjectREFR(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_TESObjectREFR

// @f4 0x140427280
namespace ns_TESObjectREFR_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TESObjectREFR_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_TESObjectREFR_operator_delete

// @f4 0x1404272c0
namespace ns_BSTScatterTableEntry_operator_assign_TESObjectREFR {
// BSTScatterTableEntry_operator_assign_TESObjectREFR: assigns one record to another, member by member: a 32-bit value, a counted pointer (the new block
// gains a reference first; a block that loses its last reference goes back to the heap) and a 64-bit value. The record,
// the pointer and the block are private stand-ins (the count at +0; fields that are only copied are named by offset);
// MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct CountedBlock
{
    long refCount;
};

class CountedPointer
{
public:
    CountedPointer& operator=(const CountedPointer& other)
    {
        CountedBlock* ptr = other._ptr;
        CountedBlock* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->refCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                GetMemoryManager().Deallocate(old, false);
        }
        return *this;
    }

    CountedBlock* _ptr;
};

struct SharedRecord
{
    SharedRecord& BSTScatterTableEntry_operator_assign_TESObjectREFR(const SharedRecord& other);

    uint32_t unknown000;
    CountedPointer pointer;
    uint64_t unknown010;
};

SharedRecord& SharedRecord::BSTScatterTableEntry_operator_assign_TESObjectREFR(const SharedRecord& other)
{
    unknown000 = other.unknown000;
    pointer = other.pointer;
    unknown010 = other.unknown010;
    return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_TESObjectREFR

// @f4 0x140427350
namespace ns_BSTSmartPointer_operator_assign_TESObjectREFR {
struct RefCounted
{
    long refCount;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedIncrement(long* addend);
extern "C" long _InterlockedDecrement(long* addend);

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

Reference* BSTSmartPointer_operator_assign_TESObjectREFR(Reference* reference, RefCounted** source)
{
    RefCounted* newObject = *source;
    RefCounted* oldObject = reference->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        reference->object = newObject;
        if (oldObject != NULL)
        {
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(oldObject, false);
            }
        }
    }
    return reference;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESObjectREFR

// @f4 0x1404273c0
namespace ns_NiPointer_NiLight_operator_assign_NiLight {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiLight_operator_assign_NiLight(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiLight_operator_assign_NiLight

// @f4 0x140427400
namespace ns_BSResource_RHandleType_operator_assign_TESObjectREFR {
struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSProcedureHeadtrack(void *apBucket, Entry *apEntry);

extern "C" void *BSTSingletonSDMBase_pinstanceS_22;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[2];          // +0x0000
    unsigned int m_uiCount;             // +0x0030
};

struct EntryDBBase
{
    char             m_pad00[0x2700];
    EntryBucketQueue ReleaseQueue;      // +0x2700
};

struct Holder2
{
    Entry *m_pEntry;

    Holder2 &operator=(Holder2 &aOther);
};

// src: PC_PDB_2019 0x140427400 (distinct copy)
Holder2 &Holder2::operator=(Holder2 &aOther)
{
    Entry *entry = aOther.m_pEntry;
    Entry *old   = m_pEntry;

    if (entry != old)
    {
        aOther.m_pEntry = 0;
        m_pEntry = entry;

        if (old)
        {
            EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_22;

            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
            {
                EntryBucketQueue &queue = db->ReleaseQueue;

                unsigned int a[1];
                a[0] = queue.m_uiCount + 1;

                Bucket *bucket = &queue.m_Buckets[a[0] & 1];
                BSResource_EntryQueue_Push_BGSProcedureHeadtrack(bucket, old);
            }
        }
    }

    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_TESObjectREFR

// @f4 0x140427950
namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call {
class PinnedArrayAllocator;
void lambda_9011be17_operator_call(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call()
{
    lambda_9011be17_operator_call(allocator);
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_lambda_9011be17_operator_call

// @f4 0x140427960
namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_TESObjectREFR {
uint64_t BSTArray_Add_BShkbAnimationGraph_TESObjectREFR(uint64_t, uint64_t);

uint32_t AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_TESObjectREFR(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    BSTArray_Add_BShkbAnimationGraph_TESObjectREFR(value2, value1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 1;
    return 1;
}
}   // namespace ns_AnimationSystemUtils_GetEventSourcePointersFunctor_operator_call_TESObjectREFR

// @f4 0x140427990
namespace ns_AddAliasContainerListFunctor_operator_call {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

void AddAliasContainerListFunctor_AddAliasContainerObject(Object*, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned int AddAliasContainerListFunctor_operator_call(Object* apThis, Arg1* apArg1)
{
	AddAliasContainerListFunctor_AddAliasContainerObject(apThis, apArg1->u8, apArg1->u0, apArg1->u10, apThis->u8, apThis->u10, 0);
	return 1;
}
}   // namespace ns_AddAliasContainerListFunctor_operator_call

// @f4 0x140427d40
namespace ns_CalcContainerWeight_operator_call_BGSInventoryItem_Stack {
class TESBoundObject : public TESForm {};
class TBO_InstanceData;

template <class T>
class BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};

class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };
};

class TESObjectREFR {
public:
    virtual void VirtualSlot000();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    // Lets the reference adjust the weight of an item it carries (perks and the like).
    virtual float GetModifiedItemWeight(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, float afWeight,
                                        bool* apModifyWholeStack);
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BGSInventoryList {
public:
    class InventoryWeightFunctor {
    public:
        virtual ~InventoryWeightFunctor();

        uint64_t uiUnused08;
    };
};

class CalcContainerWeight : public BGSInventoryList::InventoryWeightFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);

    TESObjectREFR& rRef;
    TESBoundObject* pCurrObj;
    float fItemWeight;
};

// Adds the weight of one stack to the running total; quest items weigh nothing.
// src: PC_PDB_2019 0x140427d40
BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem::Stack& arStack) {
    float fWeight = 0.0f;
    if (!arStack.spExtra->HasQuestObjectAlias()) {
        float fBaseWeight = TESWeightForm::GetFormWeight(pCurrObj, arStack.spExtra->GetInstanceData());
        fBaseWeight = fBaseWeight >= 0.0f ? fBaseWeight : 0.0f;
        uint32_t uiModified = 0;
        float fModifiedWeight = 0.0f;
        if (pCurrObj && arStack.uiCount > 0) {
            bool bmodifyWholeStack = false;
            fModifiedWeight = rRef.GetModifiedItemWeight(pCurrObj, arStack, fBaseWeight, &bmodifyWholeStack);
            if (bmodifyWholeStack) {
                uiModified = arStack.uiCount;
            } else {
                uiModified = 1;
            }
        }
        fWeight = (arStack.uiCount - uiModified) * fBaseWeight + uiModified * fModifiedWeight;
    }
    fItemWeight += fWeight;
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_CalcContainerWeight_operator_call_BGSInventoryItem_Stack

// @f4 0x140427e30
namespace ns_CalcContainerWeight_operator_call_BGSInventoryItem {
void BGSInventoryList_InventoryWeightFunctor_operator_call();

void CalcContainerWeight_operator_call(void)
{
    BGSInventoryList_InventoryWeightFunctor_operator_call();
    return;
}
}   // namespace ns_CalcContainerWeight_operator_call_BGSInventoryItem

// @f4 0x140427e40
namespace ns_CollectUsedUniqueIDsVisitor_operator_call_BGSInventoryItem {
void BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(void*, void*);

int CollectUsedUniqueIDsVisitor_operator_call_BGSInventoryItem(void* apArg1, void* apArg2)
{
    BGSInventoryItem_ForEachExtraList_CollectUsedUniqueIDsVisitor(apArg2, apArg1);
    return 1;
}
}   // namespace ns_CollectUsedUniqueIDsVisitor_operator_call_BGSInventoryItem

// @f4 0x140427e60
namespace ns_CollectUsedUniqueIDsVisitor_operator_call_ExtraDataList {
struct CollectUsedUniqueIDsVisitor;
struct Object2;

struct CollectUsedUniqueIDsVisitor
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

void ExtraDataList_GetUniqueID(void*, void*, void*);
unsigned char BSTScatterTableKernel_SetAt_TESObjectREFR(Object2*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_TESObjectREFR(Object2*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

int CollectUsedUniqueIDsVisitor_operator_call_ExtraDataList(CollectUsedUniqueIDsVisitor* apThis, void* arExtra)
{
    int tmp;
    unsigned short tmp2;
    int tmp3;
    unsigned char tmp4;
    char tmp5;
    tmp = 0;
    tmp2 = 0;
    ExtraDataList_GetUniqueID(arExtra, &tmp2, &tmp);
    if (tmp2 != 0)
    {
        tmp4 = 1;
        Object2* sub = (Object2*)&apThis->m8;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&tmp3, tmp2, 0);
        int value2 = tmp3;
        void* field = sub->m20;
        void* scratch = &tmp5;
        (&scratch)[0] = &tmp5;
        unsigned char result = BSTScatterTableKernel_SetAt_TESObjectREFR(sub, field, tmp3, &tmp2, &tmp4, scratch);
        if (result == 0)
        {
            do
            {
                BSTScatterTableBase_Rehash_TESObjectREFR(sub);
                field = sub->m20;
                void* scratch2 = &tmp5;
                (&scratch2)[0] = &tmp5;
                result = BSTScatterTableKernel_SetAt_TESObjectREFR(sub, field, value2, &tmp2, &tmp4, scratch2);
            } while (result == 0);
        }
    }
    return 1;
}
}   // namespace ns_CollectUsedUniqueIDsVisitor_operator_call_ExtraDataList

// @f4 0x140427f40
namespace ns_CompletelyRemoveWornFunctor_operator_call {
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* self, void* a, uint32_t b);

struct Cls_Ref {
    void* vtable;
    volatile long refCount;
};

struct Cls_Inner {
    uint8_t unk00[0x3b0];
    void* (__fastcall* fn3b0)(void* self, void* a, void* b);
};

struct Cls_Outer {
    Cls_Inner* inner;
};

extern "C" void CompletelyRemoveWornFunctor_operator_call(Cls_Outer* self, void* a, void* b)
{
    uint8_t local[16];
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(local, a, 0);
    Cls_Inner* inner = self->inner;
    void* vtable = *reinterpret_cast<void**>(inner);
    reinterpret_cast<void* (__fastcall*)(void*, void*, void*)>(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x3b0))(inner, local, b);
    Cls_Ref* ref = *reinterpret_cast<Cls_Ref**>(local + 8);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void (__fastcall*)(void*, int)>(vt[0])(ref, 1);
        }
    }
}
}   // namespace ns_CompletelyRemoveWornFunctor_operator_call

// @f4 0x140427fa0
namespace ns_CopyToListFunctor_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_u_int(void* self, uint32_t flags);
extern "C" void BGSInventoryList_AddItem_BGSInventoryItem(void* self, void* ptr);

struct Cls {
    uint8_t unk00;
    uint8_t unk01[7];
    void* unk08;
};

extern "C" uint32_t CopyToListFunctor_operator_call(Cls* self, void* ptr)
{
    if (self->unk00 == 0) {
        if (BGSInventoryItem_IsEquipped_u_int(ptr, 0)) {
            return 1;
        }
    }
    BGSInventoryList_AddItem_BGSInventoryItem(self->unk08, ptr);
    return 1;
}
}   // namespace ns_CopyToListFunctor_operator_call

// @f4 0x140427fe0
namespace ns_CountInventoryFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachStack_CountInventoryFunctor(void* self, void* out);

extern "C" int CountInventoryFunctor_operator_call_BGSInventoryItem(void* self, void* arg)
{
    void* node = *reinterpret_cast<void**>(arg);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0x1A) != 0x38) {
        *reinterpret_cast<void**>(self) = node;
        BGSInventoryItem_ForEachStack_CountInventoryFunctor(arg, self);
        *reinterpret_cast<void**>(self) = nullptr;
    }
    return 1;
}
}   // namespace ns_CountInventoryFunctor_operator_call_BGSInventoryItem

// @f4 0x140428020
namespace ns_CountInventoryFunctor_operator_call_BGSInventoryItem_Stack {
struct Owner {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t unk20;
    uint8_t unk24;
};

void* ExtraDataList_GetInstanceData(void* value);
bool CountInventoryFunctor_IsPlayable(Owner* owner, void* effect, void* computed);

int CountInventoryFunctor_operator_call_BGSInventoryItem_Stack(Owner* owner, Source* source)
{
    if (owner->unk0c != 0)
    {
        void* computed = ExtraDataList_GetInstanceData(source->unk18);
        if (!CountInventoryFunctor_IsPlayable(owner, owner->unk00, computed))
            return 1;
    }

    if (owner->unk0d == 0 || (source->unk24 & 7) != 0)
    {
        uint32_t amount = source->unk20;
        if (amount < 1)
            amount = 1;
        owner->unk08 += amount;
        return 1;
    }

    return 1;
}
}   // namespace ns_CountInventoryFunctor_operator_call_BGSInventoryItem_Stack

// @f4 0x140428090
namespace ns_CullAddonsFunctor_operator_call {
struct RuntimeType
{
    const char* name;
    const RuntimeType* base;
};

struct SceneObject;
struct SceneDispatch
{
    const void* destroy;
    const void* deleteThis;
    const RuntimeType* (*getRuntimeType)(const SceneObject* object);
    const void* inheritedSlots[42];
    void (*setFlag)(SceneObject* object, bool enabled);
};

struct SceneObject
{
    const SceneDispatch* dispatch;
};

extern const RuntimeType BSValueNode_ms_RTTI;

struct FlagVisitor
{
    bool enabled;

    uint32_t CullAddonsFunctor_operator_call(SceneObject* object) const;
};

uint32_t FlagVisitor::CullAddonsFunctor_operator_call(SceneObject* object) const
{
    if (object)
    {
        const RuntimeType* type = object->dispatch->getRuntimeType(object);
        if (type)
        {
            do
            {
                if (type == &BSValueNode_ms_RTTI)
                {
                    object->dispatch->setFlag(object, enabled);
                    return 2;
                }
                type = type->base;
            } while (type);
        }
    }
    return 0;
}
}   // namespace ns_CullAddonsFunctor_operator_call

// @f4 0x140428100
namespace ns_CurrentPlaneCollector_operator_call {
extern void* CurrentPlaneCollector_cCurrentPlaneID; // the wanted type

// src: reasoned (an object with its type at 0x10)
struct Object_140428100
{
    uint8_t unk00[0x10];
    void*   type; // 0x10
};

// src: modding community (BSScrapArray<Object*>)
class BSScrapArray_140428100 : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    int32_t CurrentPlaneCollector_operator_call(Object_140428100* object);
};

// Collects objects of the wanted type: returns 2 after adding one, 0 for others.
int32_t BSScrapArray_140428100::CurrentPlaneCollector_operator_call(Object_140428100* object)
{
    if (object->type == CurrentPlaneCollector_cCurrentPlaneID)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        if (index != 0xFFFFFFFF)
            new (&static_cast<Object_140428100**>(data)[index]) Object_140428100*(object);
        return 2;
    }
    return 0;
}
}   // namespace ns_CurrentPlaneCollector_operator_call

// @f4 0x1404281f0
namespace ns_FindEquippedObjectFunctor_operator_call {
struct RefObj
{
    virtual ~RefObj() throw();
    long refCount;      // 0x8
};

struct Target
{
    char pad[0x1a];
    uint8_t type;       // 0x1a
};

struct Holder
{
    uint64_t pad;
    RefObj* obj;      // 0x8
};

struct Owner
{
    Target* expected;     // 0x00
    uint32_t index;                 // 0x08
    uint32_t type;                  // 0x0c
    void* result;                   // 0x10

    bool FindEquippedObjectFunctor_operator_call(Target** src);
};

bool BGSInventoryItem_IsEquipped_BIPED_OBJECT(Target** src, uint32_t index) throw();
void* BGSInventoryItem_GetInstanceData(Target** src, int arg) throw();
Holder* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Holder* out, Target* t, void* arg) throw();
void BGSObjectInstance_operator_assign(void** dst, Holder* src) throw();

bool Owner::FindEquippedObjectFunctor_operator_call(Target** src)
{
    if (!expected || *src == expected)
    {
        if (BGSInventoryItem_IsEquipped_BIPED_OBJECT(src, index))
        {
            if (!type || (*src)->type == type)
            {
                Holder tmp;
                Target* t = *src;
                BGSObjectInstance_operator_assign(&result, BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&tmp, t, BGSInventoryItem_GetInstanceData(src, 0)));
                RefObj* o = tmp.obj;
                if (o && _InterlockedDecrement(&o->refCount) == 0)
                    delete o;
            }
        }
    }
    return result == 0;
}
}   // namespace ns_FindEquippedObjectFunctor_operator_call

// @f4 0x140428290
namespace ns_FindFormIDFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(void* self, void* arg);

struct FindFormIDFunctor_operator_call_BGSInventoryItem_Other {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct FindFormIDFunctor_operator_call_BGSInventoryItem_Struct {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

extern "C" bool FindFormIDFunctor_operator_call_BGSInventoryItem(FindFormIDFunctor_operator_call_BGSInventoryItem_Struct* self, FindFormIDFunctor_operator_call_BGSInventoryItem_Other** other)
{
    FindFormIDFunctor_operator_call_BGSInventoryItem_Other* o = *other;
    if (o->unk14 == self->unk00) {
        self->unk05 = 1;
    } else if (self->unk04 == 0) {
        BGSInventoryItem_ForEachExtraList_FindFormIDFunctor(other, self);
    }
    return self->unk05 == 0;
}
}   // namespace ns_FindFormIDFunctor_operator_call_BGSInventoryItem

// @f4 0x1404282e0
namespace ns_FindFormIDFunctor_operator_call_ExtraDataList {
// FindFormIDFunctor::operator()  // src: PDB 1.10.155
struct ExtraDataList;

struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct TESObjectREFR
{
    void* __vftable;                    // +0x00
    char pad_08[0x0C];                  // +0x08
    unsigned int iFormID;               // +0x14
    char pad_18[0x08];                  // +0x18
    NiRefObject BSHandleRefObject;      // +0x20
};

struct BSPointerHandle_TESObjectREFR
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;
};

// ExtraDataList::GetOriginalReferenceHandle  // src: PDB 1.10.155
extern "C" BSPointerHandle_TESObjectREFR* ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList* arExtra, BSPointerHandle_TESObjectREFR* href);
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSPointerHandle_TESObjectREFR* handle, BSPointerHandleSmartPointer_TESObjectREFR* spref);

struct FindFormIDFunctor
{
    unsigned int uiSearchForID;  // +0x00
    bool bSkipRefHandleCheck;    // +0x04
    bool bFound;                 // +0x05
};

unsigned int FindFormIDFunctor_operator_call_ExtraDataList(FindFormIDFunctor* functor, const ExtraDataList* arExtra)
{
    BSPointerHandle_TESObjectREFR handle;
    BSPointerHandleSmartPointer_TESObjectREFR spref;
    unsigned int result = 0;

    BSPointerHandle_TESObjectREFR* handlePtr = ExtraDataList_GetOriginalReferenceHandle(arExtra, &handle);
    spref.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handlePtr, &spref);
    TESObjectREFR* object = spref.m_pObject;
    if (object != nullptr && object->iFormID == functor->uiSearchForID)
        functor->bFound = true;
    result = !functor->bFound;
    if (object != nullptr)
    {
        NiRefObject* refObj = &object->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace ns_FindFormIDFunctor_operator_call_ExtraDataList

// @f4 0x140428360
namespace ns_FindOutfitFunctor_operator_call_BGSInventoryItem {
extern "C" void BGSInventoryItem_ForEachExtraList_FindOutfitFunctor(void* self, void* arg);

struct Obj {
    uint64_t unk00;
    void* unk08;
    uint8_t unk10;
};

extern "C" bool FindOutfitFunctor_operator_call(Obj* self, void** arg)
{
    void* p = self->unk08;
    if (p == nullptr || p == *arg) {
        BGSInventoryItem_ForEachExtraList_FindOutfitFunctor(arg, self);
    }
    return self->unk10 == 0;
}
}   // namespace ns_FindOutfitFunctor_operator_call_BGSInventoryItem

// @f4 0x140428430
namespace ns_FindTextDataFunctor_operator_call_BGSInventoryItem {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

void BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(unsigned __int64, Object*);

unsigned int FindTextDataFunctor_operator_call_BGSInventoryItem(Object* apThis, unsigned __int64 auiArg1)
{
	BGSInventoryItem_ForEachExtraList_FindTextDataFunctor(auiArg1, apThis);
	return apThis->u10;
}
}   // namespace ns_FindTextDataFunctor_operator_call_BGSInventoryItem

// @f4 0x140428450
namespace ns_FindTextDataFunctor_operator_call_ExtraDataList {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* __restrict m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    int m0; // +0x0
};

struct Handle
{
    int m0;
    Handle() {}
    Handle(int v) : m0(v) {}
    Handle(const Handle& other) : m0(other.m0) {}
    Handle& operator=(const Handle& other) { m0 = other.m0; return *this; }
};

extern "C" int BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void*, void*);
extern "C" void* ExtraDataList_GetTextData(void*);
extern "C" Object3* ExtraDataList_GetOriginalReferenceHandle(void*, void*);

uint32_t FindTextDataFunctor_operator_call_ExtraDataList(Object* apArg1, void* apArg2)
{
    __int64 tmp2;
    int scratch;
    Handle handle;
    if (apArg1->m0 != 0 && (apArg1->m0->m28 & 0x3ff) == 0)
    {
        handle = Handle(BSUntypedPointerHandle_21_5_hNull);
    }
    else
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&scratch, (apArg1->m0));
        handle = Handle(scratch);
    }
    Object3* result = (Object3*)(ExtraDataList_GetOriginalReferenceHandle(apArg2, &tmp2));
    if (result->m0 == handle.m0)
    {
        void* __restrict data = ExtraDataList_GetTextData(apArg2);
        (&apArg1->m10)[0] = 0;
        apArg1->m8 = data;
    }
    return apArg1->m10;
}
}   // namespace ns_FindTextDataFunctor_operator_call_ExtraDataList

// @f4 0x1404284d0
namespace ns_GetKeywordItemCountFunctor_operator_call_BGSInventoryItem {
class BGSKeyword;
template <class T, class Allocator> class BSTArray;

namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

class BGSKeywordForm {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* aForm);
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        void* pRefCountOwner;   // 0x00
        void* pExtra;           // 0x08
        Stack* pNext;           // 0x10
        void* pReserved;        // 0x18
        uint32_t uiCount;       // 0x20
        uint32_t uiFlags;       // 0x24
        bool HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apForm) const;
    };
    TESForm* pObject;           // 0x00
    Stack* spStackData;         // 0x08
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arItem);

namespace {
class GetKeywordItemCountFunctor {
public:
    BSTArray<TESForm*, BSScrapArrayAllocator>* pFormsSeen; // 0x00
    BGSKeywordForm* pKeywordForm;                          // 0x08
    const BGSKeyword* pKeyword;                            // 0x10
    TESForm* pCurrentForm;                                 // 0x18
    uint32_t uiCount;                                      // 0x20
    uint32_t uiFormType;                                   // 0x24
    bool bSkipUnowned;                                     // 0x28

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x1404284d0
BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem& arItem)
{
    pKeywordForm = arItem.pObject ? BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject) : 0;
    if (uiFormType && (!arItem.pObject || arItem.pObject->cFormType != uiFormType))
        return BSContainer::kContinue;
    pCurrentForm = arItem.pObject;
    BGSInventoryItem::Stack* pStack = arItem.spStackData;
    for (;;) {
        if (pStack && ((!bSkipUnowned || (pStack->uiFlags & 7))) && pStack->HasKeyword(pKeyword, pKeywordForm)) {
            uiCount += pStack->uiCount;
            if (pFormsSeen)
                AddUnique(*pFormsSeen, pCurrentForm);
        }
        if (!pStack) break;
        pStack = pStack->pNext;
    }
    return BSContainer::kContinue;
}
}
}   // namespace ns_GetKeywordItemCountFunctor_operator_call_BGSInventoryItem

// @f4 0x140428580
namespace ns_GetKeywordItemCountFunctor_operator_call_BGSInventoryItem_Stack {
struct StackArray;
struct InventoryStack;
struct ItemFilter;
struct InventoryItem;

struct StackRecord
{
    uint64_t unidentified00;
    uint64_t unidentified08;
    uint64_t unidentified10;
    InventoryStack* stack;
    uint32_t quantity;
    uint8_t flags;
};

struct StackCounter
{
    StackArray* matchingItems;
    ItemFilter* filter;
    InventoryItem* requestedItem;
    InventoryItem* currentItem;
    uint32_t quantity;
    uint32_t unidentified24;
    bool equippedOnly;
};

bool BGSInventoryItem_Stack_HasKeyword(const StackRecord* record, InventoryItem* item, ItemFilter* filter);
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(StackArray* results, InventoryItem* const& item);

uint32_t GetKeywordItemCountFunctor_operator_call_BGSInventoryItem_Stack(StackCounter* counter, const StackRecord* record)
{
    if ((!counter->equippedOnly || (record->flags & 7))
        && BGSInventoryItem_Stack_HasKeyword(record, counter->requestedItem, counter->filter))
    {
        counter->quantity += record->quantity;
        if (counter->matchingItems)
        {
            AddUnique_TESForm_BSScrapArrayAllocator(counter->matchingItems, counter->currentItem);
        }
    }
    return 1;
}
}   // namespace ns_GetKeywordItemCountFunctor_operator_call_BGSInventoryItem_Stack

// @f4 0x1404285e0
namespace ns_GetWornMaskVisitor_operator_call {
bool BGSInventoryItem_IsEquipped_u_int(const void* stack, uint32_t index);

class ActivityObjectBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual uint32_t unknown238();
};

class ActivityObject : public ActivityObjectBase
{
public:
    uint8_t unknown008[0x12];
    uint8_t unknown01a;
};

struct ActivityStack
{
    ActivityObject* object;
};

uint32_t GetWornMaskVisitor_operator_call(uint32_t* flags, ActivityStack* stack)
{
    if (stack->object != NULL)
    {
        if (BGSInventoryItem_IsEquipped_u_int(stack, 0))
        {
            ActivityObject* object = stack->object;
            uint32_t kind = object->unknown01a;
            if (kind != 0x22 && (kind < 0x2b || kind > 0x2c))
                *flags |= object->unknown238();
        }
    }
    return 1;
}
}   // namespace ns_GetWornMaskVisitor_operator_call

// @f4 0x140428640
namespace ns_HasAliasedObjectFunctor_operator_call {
extern "C" bool BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(void* self, uint32_t size);

extern "C" int HasAliasedObjectFunctor_operator_call(uint8_t* self, void* arg)
{
    if (BGSInventoryItem_HasExtra_EXTRA_DATA_TYPE(arg, 0x88)) {
        *self = 1;
        return 0;
    }
    return 1;
}
}   // namespace ns_HasAliasedObjectFunctor_operator_call

// @f4 0x140428680
namespace ns_HasQuestObjectFunctor_operator_call_BGSInventoryItem {
struct Object;
struct Object2;
struct HasQuestObjectFunctor;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    void* m18;
};

struct HasQuestObjectFunctor
{
    unsigned char m0;
};

unsigned char ExtraDataList_HasQuestObjectAlias(void*);

int HasQuestObjectFunctor_operator_call_BGSInventoryItem(HasQuestObjectFunctor* apThis, Object* arItem)
{
    unsigned int result = 0;
    void* value;
    Object2* cur;
    value = arItem->m8;
    cur = (Object2*)value;
    int value3;
    do
    {
        if (cur == 0)
        {
            goto L_45;
        }
        value3 = 1;
        if (ExtraDataList_HasQuestObjectAlias(cur->m18) != 0)
        {
            apThis->m0 = 1;
            value3 = result;
        }
        cur = (Object2*)cur->m10;
    } while (value3 == 1);
    L_45: ;
    result = (apThis->m0 == result);
    return result != 0;
}
}   // namespace ns_HasQuestObjectFunctor_operator_call_BGSInventoryItem

// @f4 0x1404286f0
namespace ns_HasQuestObjectFunctor_operator_call_ExtraDataList {
uint64_t ExtraDataList_HasQuestObjectAlias(uint64_t);

uint32_t HasQuestObjectFunctor_operator_call_ExtraDataList(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = ExtraDataList_HasQuestObjectAlias(arg2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        *reinterpret_cast<uint8_t*>(arg1) = 1;
        return 0;
    }
    return 1;
}
}   // namespace ns_HasQuestObjectFunctor_operator_call_ExtraDataList

// @f4 0x140428720
namespace ns_InitWornFunctor_operator_call_BGSInventoryItem {
namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
}

enum ENUM_FORM_ID {
    kFormType_ARMO = 0x1D,
    kFormType_LIGH = 0x22,
    kFormType_WEAP = 0x2B,
    kFormType_AMMO = 0x2C
};

class TESObjectREFR;
class TESAmmo;

class TESBoundObject {
public:
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class TESAmmo : public TESBoundObject {};

class BipedAnim {
public:
    void SetBipedAmmo(TESAmmo* apAmmo);
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(Functor& arFunctor) const;
};

class InitWornFunctor {
public:
    TESObjectREFR& rRef;
    const BSTSmartPointer<BipedAnim>& rspBipedAnim;
    ENUM_FORM_ID eTargetFormType;
    ENUM_FORM_ID eCurrentFormType;
    TESBoundObject* pCurrentObj;
    bool bFavorites;
    bool bOK;

    bool ItemQualifies(const BGSInventoryItem& arItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
};

// src: PC_PDB_2019 0x140428720
BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem& arItem) {
    if (ItemQualifies(arItem)) {
        bOK = false;
        pCurrentObj = arItem.pObject;
        if (pCurrentObj) {
            ENUM_FORM_ID formType = static_cast<ENUM_FORM_ID>(pCurrentObj->formType);
            switch (formType) {
            case kFormType_ARMO:
            case kFormType_LIGH:
            case kFormType_WEAP:
                eCurrentFormType = formType;
                arItem.ForEachStack(*this);
                break;
            case kFormType_AMMO:
                rspBipedAnim.ptr->SetBipedAmmo(static_cast<TESAmmo*>(pCurrentObj));
                bOK = true;
                return BSContainer::kContinue;
            default:
                break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_InitWornFunctor_operator_call_BGSInventoryItem

// @f4 0x1404287b0
namespace ns_InitWornFunctor_operator_call_BGSInventoryItem_Stack {
struct Object;
struct InitWornFunctor;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0x4];
    unsigned short m24;
};

struct InitWornFunctor
{
    Object3* m0;
    void* m8;
    uint8_t pad10[0x4];
    int m14;
    void* pCurrentObj;
    uint8_t pad20[0x1];
    unsigned char m21;
};

struct Object3
{
    uint8_t pad0[0xe0];
    Object6* me0;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
    uint8_t padc[0x4a];
    unsigned short m56;
};

struct Object5
{
    uint8_t pad0[0x2a6];
    unsigned short m2a6;
};

struct Object6
{
    uint8_t pad0[0x70];
    int m70;
    uint8_t pad74[0x144];
    void* m1b8;
};

struct Object7
{
    virtual void* vf0(int);
    int m8;
};

struct StackObj30
{
    Object5* m0;
    Object4* m8;
};

struct StackObj60
{
    void* m0;
    void* m8;
};

struct StackObj50
{
    void* m0;
    void* m8;
};

struct StackObj40
{
    uint8_t pad0[0x8];
    Object7* m8;
};

void* ExtraDataList_GetInstanceData(void*);
void* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, void*, void*);
void* TESObjectARMO_AddToBiped(void*, void*, void*, int, unsigned short);
void* BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_cd15dccd(void*, void*);
void* BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_ea0d1a46(void*, void*);

int InitWornFunctor_operator_call(InitWornFunctor* apThis, Object* arStack)
{
    StackObj40 tmp;
    StackObj50 tmp2;
    int tmp3;
    StackObj60 tmp4;
    int tmp5;
    StackObj30 tmp6;
    void* result;
    void* result2;
    int value3;
    void* result3;
    int value5;
    void* result4;
    Object6* value7;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    Object7* value11;
    Object7* value12;
    result = ExtraDataList_GetInstanceData(arStack->m18);
    result2 = BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&tmp, apThis->pCurrentObj, result);
    if (apThis->m14 != 0x1d)
    {
        if (apThis->m14 != 0x22)
        {
            if (apThis->m14 != 0x2b)
            {
                goto L_14b;
            }
            tmp2.m0 = &tmp;
            value3 = arStack->m24;
            tmp2.m8 = apThis;
            tmp3 = value3 & 7;
            result3 = BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_cd15dccd(&tmp3, &tmp2);
            goto L_14b;
        }
        tmp4.m0 = &tmp;
        value5 = arStack->m24;
        tmp4.m8 = apThis;
        tmp5 = value5 & 7;
        result4 = BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_ea0d1a46(&tmp5, &tmp4);
    }
    else
    {
        if (((*(unsigned char*)&arStack->m24) & 7) != 0)
        {
            value7 = apThis->m0->me0;
            result5 = ExtraDataList_GetInstanceData(arStack->m18);
            result6 = BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&tmp6, apThis->pCurrentObj, result5);
            int value10;
            if (tmp6.m8 != 0)
            {
                value10 = tmp6.m8->m56;
            }
            else
            {
                value10 = tmp6.m0->m2a6;
            }
            result7 = TESObjectARMO_AddToBiped(&tmp6, value7->m1b8, apThis->m8, value7->m70 & 1, value10);
            apThis->m21 = 1;
            value11 = (Object7 *)(tmp6.m8);
            if (value11 != 0)
            {
                if (_InterlockedDecrement((long*)&value11->m8) == 0)
                {
                    result8 = value11->vf0(1);
                }
            }
        }
    }
    L_14b: ;
    value12 = tmp.m8;
    if (value12 != 0)
    {
        if (_InterlockedDecrement((long*)&value12->m8) == 0)
        {
            result9 = value12->vf0(1);
        }
    }
    return 1;
}
}   // namespace ns_InitWornFunctor_operator_call_BGSInventoryItem_Stack

// @f4 0x1404289e0
namespace ns_RemoveOutfitItemsFunctor_operator_call_TESObjectREFR {
// src: PC_PDB_2019 0x1404289e0

// The block of inline elements and capacity of a small dynamic array; the top bit of the
// capacity word says the elements live in the inline block instead of a heap block.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;   // 0x00
    uint32_t isInline : 1;    // 0x00
    union {
        void* data;           // 0x08 heap block
        int inlineItems[4];   // 0x08 inline elements
    };
};

template <unsigned N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

// The array base's constructor and destructor, bound to their addresses in the shared map.
void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

// A dynamic array: the allocator block first, then the element count.
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        allocator.capacity = 0;
        allocator.isInline = 1;
        BSTArrayBase_ctor(&base);
    }

    void Add(T const& arValue) {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* items = allocator.isInline != 0 ? reinterpret_cast<T*>(allocator.inlineItems) : static_cast<T*>(allocator.data);
            T* slot = items + index;
            if (slot != 0) {
                *slot = arValue;
            }
        }
    }

    void Release() {
        if (allocator.isInline != 0 || allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

namespace BSContainer {
enum ForEachResult {
    kContinue = 1
};
}

class TESBoundObject;
class TESObjectREFR;
class NiPoint3;

// A handle that refers to a reference; it is returned by value through a caller buffer.
template <class T>
class BSPointerHandle {
public:
    BSPointerHandle(BSPointerHandle const& arOther);
    uint32_t handle;
};

// What a reference drops: the item, how many, why, and where it goes.
class TESObjectREFR {
public:
    typedef BSTArray<int, BSTSmallArrayHeapAllocator<16> > StackIndexArray;

    class RemoveItemData {
    public:
        RemoveItemData(TESBoundObject* apObject, int aCount, int aReason, uint32_t aStackIndex,
                       TESObjectREFR* apMoveTo, NiPoint3 const* apPos, NiPoint3 const* apRot)
            : m_stacks(), m_object(apObject), m_count(aCount), m_reason(aReason),
              m_moveTo(apMoveTo), m_pos(apPos), m_rot(apRot)
        {
            if (aStackIndex != 0xFFFFFFFFu) {
                m_stacks.Add(static_cast<int>(aStackIndex));
            }
        }

        ~RemoveItemData() {}   // the stack list frees itself through the array's own cleanup

        StackIndexArray m_stacks;      // 0x00 the inventory stacks the item is taken from
        TESBoundObject* m_object;      // 0x20
        int m_count;                   // 0x28
        int m_reason;                  // 0x2C
        TESObjectREFR* m_moveTo;       // 0x30
        NiPoint3 const* m_pos;         // 0x38
        NiPoint3 const* m_rot;         // 0x40
    };

    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108();
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);

    // The reference whose outfit items are being walked, and one outfit slot of its inventory.
    class HandleOutfitItemsFunctor {
    public:
        typedef int SecondData;

        char pad00[0x28];      // 0x08
        TESObjectREFR* refr;   // 0x30
        char pad38[8];         // 0x38
    };
};

// The pair the outfit walk yields: the item and the inventory stack it sits in.
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class RemoveOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple);
};

BSContainer::ForEachResult RemoveOutfitItemsFunctor::operator()(BSTTuple<TESBoundObject*, SecondData> const& arTuple)
{
    TESObjectREFR::RemoveItemData data(arTuple.first, 1, 0, static_cast<uint32_t>(arTuple.second), 0, 0, 0);
    BSPointerHandle<TESObjectREFR> dropped = refr->RemoveItem(data);
    (void)dropped;
    data.m_stacks.Release();
    return BSContainer::kContinue;
}
}   // namespace ns_RemoveOutfitItemsFunctor_operator_call_TESObjectREFR

// @f4 0x140428ae0
namespace ns_RemoveOutfitItemsFunctor_operator_call_BGSInventoryItem {
struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t count;
    uint32_t unk24;
    void* data;
};

void BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor(Entry* source, Entry* entry);

int RemoveOutfitItemsFunctor_operator_call(Entry* entry, Entry* source)
{
    void* data = *reinterpret_cast<void**>(&source->unk00);

    entry->count = 0;
    entry->data = data;

    BGSInventoryItem_ForEachExtraList_TESObjectREFR_HandleOutfitItemsFunctor(source, entry);

    return 1;
}
}   // namespace ns_RemoveOutfitItemsFunctor_operator_call_BGSInventoryItem

// @f4 0x140428b60
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_TESObjectREFR {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_TESObjectREFR(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428bb0
namespace ns_BSTEventSink_BSActiveGraphIfInactiveEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSActiveGraphIfInactiveEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSActiveGraphIfInactiveEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSActiveGraphIfInactiveEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSActiveGraphIfInactiveEvent_scalar_deleting_dtor

// @f4 0x140428c00
namespace ns_BSTEventSink_BSAnimationGraphEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSAnimationGraphEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSAnimationGraphEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSAnimationGraphEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSAnimationGraphEvent_scalar_deleting_dtor

// @f4 0x140428c50
namespace ns_BSTEventSink_BGSInventoryListEvent_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BGSInventoryListEvent_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BGSInventoryListEvent_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BGSInventoryListEvent_Event_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BGSInventoryListEvent_Event_scalar_deleting_dtor

// @f4 0x140428ca0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<ushort, bool>: one slot of the hash table.
struct UshortBoolEntry {
    uint16_t key;
    bool value;
    UshortBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UshortBoolEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UshortBoolEntry* UshortBoolEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428cf0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_2 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_2(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m10 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectREFR_2

// @f4 0x140428d90
namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESObjectREFR {
// Releases the object held by a smart pointer and reports the release to the
// allocation tracker.  The tracker is bypassed while its state is 2.

extern "C" {
void BipedAnim_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* tracker, void* state);
void MemoryManager_Deallocate(void* tracker, void* ptr, void* tag);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
}

extern "C" long _InterlockedDecrement(volatile long* value);

struct RefCounted {
    long refCount;
};

struct ManagedPointer {
    RefCounted* object;

    ManagedPointer* BSTSmartPointer_scalar_deleting_dtor_TESObjectREFR(unsigned int flags);
};

ManagedPointer* ManagedPointer::BSTSmartPointer_scalar_deleting_dtor_TESObjectREFR(unsigned int flags) {
    RefCounted* object = this->object;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            BipedAnim_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428e30
namespace ns_BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_TESObjectREFR {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_TESObjectREFR(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSInputEnableManager_DebugNameFunctor_lambda_9011be17_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428e80
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_TESObjectREFR {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpEventHandlerInputConstHknpEventConstGlobalSlotVoidCdeclHknpEventHandlerInputConstHknpEventConst; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpEventHandlerInputConstHknpEventConstGlobalSlotVoidCdeclHknpEventHandlerInputConstHknpEventConst(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428ec0
namespace ns_NiTMap_scalar_deleting_dtor_TESObjectREFR {
void NiTMapBase_RemoveAll_TESObjectREFR(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMap_vftable_2[];
extern const void* const NiTMapBase_vftable_3[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSPointerHandleTESObjectREFRBSUntypedPointerHandle215; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_vftable_2;
    NiTMapBase_RemoveAll_TESObjectREFR(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_3;
    NiTMapBase_RemoveAll_TESObjectREFR(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428f40
namespace ns_NiTMapBase_scalar_deleting_dtor_TESObjectREFR {
void NiTMapBase_RemoveAll_TESObjectREFR(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMapBase_vftable_3[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBase; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBase(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_3;
    NiTMapBase_RemoveAll_TESObjectREFR(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_TESObjectREFR

// @f4 0x140428fb0
namespace ns_ActorValueOwner_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner() {}
    ActorValueOwner* ActorValueOwner_scalar_deleting_dtor(uint32_t deleteFlags);
};

ActorValueOwner* ActorValueOwner::ActorValueOwner_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->ActorValueOwner::~ActorValueOwner();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_ActorValueOwner_scalar_deleting_dtor

// @f4 0x140429000
namespace ns_BGSInventoryList_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSInventoryList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSInventoryList_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSInventoryList_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSInventoryList_scalar_deleting_dtor

// @f4 0x140429060
namespace ns_BSHandleRefObject_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern long NiRefObject_ms_uiObjects;    // count of live reference-counted objects

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

class NiRefObject
{
public:
    uint32_t refCount;

    virtual ~NiRefObject()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
};

class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject()
    {
        refCount &= 0x3ff;
    }
};

BSHandleRefObject* BSHandleRefObject_scalar_deleting_dtor(BSHandleRefObject* object, unsigned int flags)
{
    object->BSHandleRefObject::~BSHandleRefObject();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSHandleRefObject_scalar_deleting_dtor

// @f4 0x1404290c0
namespace ns_BSTextureExtra_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void NiExtraData_dtor(void* object) throw();                            // NiExtraData destructor body

class __declspec(novtable) NiRefObject
{
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() throw();

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    T* m_pObject;
};

class __declspec(novtable) NiExtraData : public NiRefObject
{
public:
    virtual ~NiExtraData() { NiExtraData_dtor(this); }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    const char* m_kName;  // 10 (BSFixedString)
};

namespace
{
    // src: RTTI (BSTextureExtra in an anonymous namespace, derived from NiExtraData).
    class __declspec(novtable) BSTextureExtra : public NiExtraData
    {
    public:
        virtual ~BSTextureExtra() throw() {}

        void* ScalarDeletingDestructor(unsigned int flags);

        NiPointer<NiRefObject> texture;  // 18
    };
}

// src: RTTI. BSTextureExtra, virtual slot 0 (scalar deleting destructor).
void* BSTextureExtra::ScalarDeletingDestructor(unsigned int flags)
{
    this->BSTextureExtra::~BSTextureExtra();
    if (flags & 1)
        NiExtraData::operator delete(this);
    return this;
}
}   // namespace ns_BSTextureExtra_scalar_deleting_dtor

// @f4 0x140429130
namespace ns_LOADED_REF_DATA_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSModelDB_HandleListHead_Clear(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* LOADED_REF_DATA_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    BSModelDB_HandleListHead_Clear(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_LOADED_REF_DATA_scalar_deleting_dtor

// @f4 0x1404291a0
namespace ns_OwnedCameraEffectController_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void ReferenceEffectController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* OwnedCameraEffectController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[3]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    ReferenceEffectController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_OwnedCameraEffectController_scalar_deleting_dtor
