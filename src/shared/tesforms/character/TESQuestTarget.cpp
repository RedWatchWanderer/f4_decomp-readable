// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include <atomic>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x1405fabe0
namespace ns_TESQuestTarget_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESQuestTarget_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESQuestTarget_lambda_3917b636_operator_call

// @f4 0x1405fac30
namespace ns_TESQuestTarget_lambda_4b841932_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESQuestTarget_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESQuestTarget_lambda_4b841932_operator_call

// @f4 0x1405fad30
namespace ns_TESQuestTarget_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class BGSKeyword;

class TESCondition
{
public:
    TESCondition() throw();
    void* pHead;
};

class TESQuestTarget
{
public:
    struct REF_DATA;
    TESQuestTarget() throw();

    uint8_t cFlags;                         // 0x00
    TESCondition objConditions;             // 0x08
    uint32_t uiTargetAlias;                 // 0x10
    BGSKeyword* pKeyword;                   // 0x18
    LocalBSTArray<REF_DATA*> TargetA;  // 0x20
};

// src: PC_PDB_2019 0x1405fad30
TESQuestTarget::TESQuestTarget() throw()
{
    cFlags = 0;
    pKeyword = 0;
}
}   // namespace ns_TESQuestTarget_ctor

// @f4 0x1405fae00
namespace ns_TESQuestTarget_Load {
// The record reader the parser reads from.  src: reasoned name
struct Reader;

// The QSTA record payload the parser fills.  src: reasoned name
// (a four-byte id, a value and a flag)
struct ParsedRecord {
    uint32_t signature;   // 0x00
    uint32_t value;       // 0x04
    uint8_t flag;         // 0x08
    uint8_t pad009[3];    // 0x09
};

// The record the caller receives.  src: reasoned name (call site)
struct Record {
    uint8_t flag;          // 0x00
    uint8_t pad001[0x0f];  // 0x01
    uint32_t value;        // 0x10
    uint32_t pad014;       // 0x14
    uint64_t signature;    // 0x18
};

// The reader's current record id.  src: traced callee
extern "C" unsigned int TESFile_GetTESChunk(Reader* reader);
// Parses the record payload.  src: traced callee
extern "C" void TESFile_GetChunkDataStructStream_QUEST_TARGET_FILEDATA(Reader* reader, ParsedRecord* parsed);

// Parses a QSTA record into the caller's record structure.
// src: reasoned name (QSTA record parser; 0x41545351 is "QSTA")
void TESQuestTarget_Load(Record* out, Reader* reader)
{
    if (!reader)
        return;

    if (TESFile_GetTESChunk(reader) != 0x41545351)
        return;

    ParsedRecord parsed = {};
    TESFile_GetChunkDataStructStream_QUEST_TARGET_FILEDATA(reader, &parsed);

    out->flag = parsed.flag;
    out->value = parsed.value;
    out->signature = parsed.signature;
}
}   // namespace ns_TESQuestTarget_Load

// @f4 0x1405fae70
namespace ns_TESQuestTarget_InitItem {
// src: PC_PDB_2019 0x1405fae70
// v3: g_ data names for RTTI (no DAT_ leftovers).

class TESFile;
class BGSKeyword;
class TESForm;

class TESCondition {
public:
	void InitItem(TESForm* apOwner);

	void* pHead;
};

class TESForm {
public:
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int aiFormID);
};

class TESQuestTarget {
public:
	unsigned char cFlags;
	char _pad01[7];
	TESCondition objConditions;
	unsigned int uiTargetAlias;
	char _pad14[4];
	BGSKeyword* pKeyword;

	void InitItem(TESForm* apOwner);
};

extern void* __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);
extern char TESForm_RTTI_Type_Descriptor;
extern char BGSKeyword_RTTI_Type_Descriptor;

void TESQuestTarget::InitItem(TESForm* apOwner)
{
	TESCondition* pCond = &objConditions;
	if (pCond)
		pCond->InitItem(apOwner);

	unsigned int uiid = *reinterpret_cast<unsigned int*>(&pKeyword);
	if (uiid && apOwner) {
		TESFile* pFile = apOwner->GetFile(-1);
		TESForm::AddCompileIndex(uiid, pFile);
		TESForm* pForm = TESForm::GetFormByNumericID(uiid);
		pKeyword = reinterpret_cast<BGSKeyword*>(
			__RTDynamicCast(pForm, 0, &TESForm_RTTI_Type_Descriptor, &BGSKeyword_RTTI_Type_Descriptor, 0));
	}
}
}   // namespace ns_TESQuestTarget_InitItem

// @f4 0x1405faf00
namespace ns_TESQuestTarget_SetConditions {
// The temporary constructor.  src: traced callee
extern "C" void TESCondition_ctor(void* tmp);

// The temporary destructor.  src: traced callee
extern "C" void TESCondition_dtor(void* tmp);

// The setter.  src: traced callee
extern "C" void TESCondition_Copy(void* self, void* a2, void* a3);

// The temporary object.  src: reasoned name
struct Tmp {
    void* m_pValue;
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[8];
};

// Sets the object, through a temporary when no object is supplied.
// src: reasoned name
void TESQuestTarget_SetConditions(Self* self, void* a2)
{
    if (a2)
    {
        TESCondition_Copy((char*)self + 8, a2, 0);
    }
    else
    {
        Tmp tmp;
        TESCondition_ctor(&tmp);
        TESCondition_Copy((char*)self + 8, &tmp, 0);
        TESCondition_dtor(&tmp);
    }
}
}   // namespace ns_TESQuestTarget_SetConditions

// @f4 0x1405faf50
namespace ns_TESQuestTarget_REF_DATA_GetReference {
class TESObjectREFR;
class HandleManager;

template <unsigned int ID_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle()
    {
        this->handle = 0;
    }

    BSPointerHandle(const BSPointerHandle& other)
    {
        this->handle = other.handle;
    }
};

class BSHandleRefObject
{
public:
    virtual void Destruct(bool freeMemory) {}
    virtual void DeleteThis() {}

    volatile long refCount;
};

inline void ReleaseRefObject(BSHandleRefObject* refObj)
{
    if ((_InterlockedDecrement(&refObj->refCount) & 0x3FF) == 0)
    {
        refObj->DeleteThis();
    }
}

struct PtrHolder { TESObjectREFR* p; };

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
};

class TESObjectREFR
{
public:
    uint64_t vtable;
    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
    BSHandleRefObject refObject;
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
    uint64_t unkF8;
    ExtraDataList* extraList;

    bool IsDeleted() const
    {
        return (formFlags >> 5) & 1;
    }
};

template <class T>
class NiPointer
{
public:
    T* ptr;

    NiPointer() : ptr(0) {}

    void Release()
    {
        if (ptr)
        {
            BSHandleRefObject* refObj = &ptr->refObject;
            if ((_InterlockedDecrement(&refObj->refCount) & 0x3FF) == 0)
            {
                refObj->DeleteThis();
            }
        }
    }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& outPtr);
};

class TESQuestTarget
{
public:
    struct REF_DATA
    {
        uint64_t teleportPath00;
        uint64_t teleportPath08;
        uint64_t teleportPath10;
        uint64_t teleportPath18;
        uint64_t teleportPath20;
        uint64_t teleportPath28;
        uint64_t teleportPath30;
        uint64_t teleportPath38;
        uint64_t teleportPath40;
        uint64_t teleportPath48;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
        void* spPathMessageQueue;
        bool ForceRebuildQueued;

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetReference(bool abAllowPickUpActor) const;
    };
};

// src: PC_PDB_2019 0x1405faf50
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > TESQuestTarget::REF_DATA::GetReference(bool abAllowPickUpActor) const
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > result = hReference;
    if (abAllowPickUpActor)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(result, spref);
        PtrHolder holder;
        holder.p = spref.ptr;
        if (holder.p)
        {
            if (holder.p->IsDeleted())
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hactor = holder.p->extraList->GetContainerReferenceHandle();
                NiPointer<TESObjectREFR> spActor;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hactor, spActor);
                if (spActor.ptr)
                {
                    spActor.Release();
                    result = hactor;
                    holder.p = spref.ptr;
                }
            }
            ReleaseRefObject(&holder.p->refObject);
        }
    }
    return result;
}
}   // namespace ns_TESQuestTarget_REF_DATA_GetReference

// @f4 0x1405fb040
namespace ns_TESQuestTarget_REF_DATA_GetTrackingRef {
// src: PC_PDB_2019 0x1405fb040

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle();
    uint32_t handleBits;
};

class TESObjectREFR;

template <class T, class Untyped>
class BSPointerHandle : public Untyped {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

template <int IndexBits, int AgeBits>
inline BSUntypedPointerHandle<IndexBits, AgeBits>::BSUntypedPointerHandle()
    : handleBits(BSUntypedPointerHandle_21_5_hNull.handleBits)
{
}

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

struct TeleportDoor {
    TESObjectREFR* door;
};

struct TeleportPath {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTArrayHeapAllocator doorsAlloc;
    BSTArrayBase doorsBase;

    uint32_t GetDoorCount() const { return doorsBase.size; }
    TeleportDoor& GetDoor(uint32_t index) const {
        return static_cast<TeleportDoor*>(doorsAlloc.data)[index];
    }
};

class TESQuestTarget {
public:
    struct REF_DATA {
        ObjectRefHandle GetReference(bool aAllowTeleport) const;
        ObjectRefHandle GetTrackingRef() const;

        TeleportPath _TeleportPath;
    };
};

ObjectRefHandle TESQuestTarget::REF_DATA::GetTrackingRef() const
{
    ObjectRefHandle result;
    if (_TeleportPath.GetDoorCount() > 0) {
        if (_TeleportPath.GetDoor(0).door) {
            result = _TeleportPath.GetDoor(0).door->GetHandle();
        } else {
            result = BSUntypedPointerHandle_21_5_hNull;
        }
    } else {
        result = GetReference(true);
    }
    return result;
}
}   // namespace ns_TESQuestTarget_REF_DATA_GetTrackingRef

// @f4 0x1405fb3c0
namespace ns_TESQuestTarget_UpdateTargetRef {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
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

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (!arFunctor(*it))
                break;
        }
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

template <class T, class Handle>
inline bool operator==(const BSPointerHandle<T, Handle>& arLhs, const BSPointerHandle<T, Handle>& arRhs)
{
    return arLhs.kHandle.uiBits == arRhs.kHandle.uiBits;
}

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESCondition;
class BGSKeyword;

// src: PC_PDB_2019 (TESQuestTarget, 56 bytes)
class TESQuestTarget
{
public:
    // A target reference and its path data.  src: PC_PDB_2019 (TESQuestTarget::REF_DATA: the reference handle at 0x50)
    struct REF_DATA
    {
        char cData[0x50];
        BSPointerHandle<TESObjectREFR> hRef;
    };

    void UpdateTargetRef(TESObjectREFR* apUpdateRef);

    unsigned char cFlags;
    TESCondition* objConditions;
    unsigned int uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArray<REF_DATA*> TargetA;
};

void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA* apData, bool abFlag1, bool abFlag4);   // `anonymous namespace'::DeferredBuildPathToTarget

// Rebuilds the path to the target data of the updated reference.
struct UpdateTargetRefFunctor
{
    UpdateTargetRefFunctor(const BSPointerHandle<TESObjectREFR>& arHandle, TESQuestTarget* apTarget) : rHandle(arHandle), pTarget(apTarget) {}
    __forceinline bool operator()(TESQuestTarget::REF_DATA* apData) const
    {
        if (apData->hRef == rHandle)
        {
            DeferredBuildPathToTarget(apData, (pTarget->cFlags & 1) > 0, (pTarget->cFlags & 4) > 0);
            return false;
        }
        return true;
    }
    const BSPointerHandle<TESObjectREFR>& rHandle;
    TESQuestTarget* pTarget;
};

// src: PC_PDB_2019 0x1405fb3c0
void TESQuestTarget::UpdateTargetRef(TESObjectREFR* apUpdateRef)
{
    if (apUpdateRef)
    {
        const BSPointerHandle<TESObjectREFR> hupdate = apUpdateRef->GetHandle();
        UpdateTargetRefFunctor kFunctor(hupdate, this);
        TargetA.ForEach(kFunctor);
    }
}
}   // namespace ns_TESQuestTarget_UpdateTargetRef

// @f4 0x1405fb440
namespace ns_TESQuestTarget_lambda_e9195cdc_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESQuestTarget_lambda_e9195cdc_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_TESQuestTarget_lambda_e9195cdc_operator_call

// @f4 0x1405fb470
namespace ns_TESQuestTarget_lambda_e9195cdc_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESQuestTarget_lambda_e9195cdc_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_TESQuestTarget_lambda_e9195cdc_helper_func_cdecl

// @f4 0x1405fbb70
namespace ns_ProcessActiveTargetHelper {
void CheckForDeferredBuildResults(void* object, uint8_t flag, uint8_t first, uint8_t second);
void DeferredBuildPathToTarget(void* object, uint8_t first, uint8_t second);

struct ObjectState
{
    char unk00[0x58];
    void* unk58;
    uint8_t unk60;
};

void ProcessActiveTargetHelper(ObjectState* object, uint8_t flag, uint8_t first, uint8_t second)
{
    if (!object)
        return;

    CheckForDeferredBuildResults(object, flag, first, second);

    if (!flag && object->unk60 == flag)
        return;

    if (object->unk58 != 0)
        return;

    object->unk60 = 0;
    DeferredBuildPathToTarget(object, first, second);
}
}   // namespace ns_ProcessActiveTargetHelper

// @f4 0x1405fbd70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESQuestTarget_lambda_23e71211_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1405fbd70
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arRhs) : m_pObject(arRhs.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arRhs)
    {
        if (m_pObject != arRhs.m_pObject) {
            T* pOldObject = m_pObject;
            if (arRhs.m_pObject) arRhs.m_pObject->IncRefCount();
            m_pObject = arRhs.m_pObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOldObject = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject) pOldObject->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};
class HandleManager {
public:
    struct HandleEntry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };

};

extern HandleManager::HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        typename Manager::HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef NiPointer<TESObjectREFR> RefPointer;
struct ConditionCheckParams { TESObjectREFR* pActionRef; };
class TESCondition {
public:
    void* pHead;
    bool IsTrue(ConditionCheckParams&) const;
};
class TESQuestTarget {
public:
    struct REF_DATA {
        unsigned char unknown00[0x50];
        RefHandle hReference;
        unsigned char unknown54[0x14];
        REF_DATA();
        static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    };
    unsigned char cFlags;
    TESCondition objConditions;
    unsigned char unknown10[0x10];
    BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;
};
struct lambda_closure {
    TESQuestTarget* target;
    ConditionCheckParams* apCheckParams;
    bool abForceRepath;
};
typedef TESQuestTarget::REF_DATA Entry;
extern "C" void ProcessActiveTargetHelper(Entry*, bool, bool, bool);
extern "C" void DeferredBuildPathToTarget(Entry*, bool, bool);

extern "C" int TESQuestTarget_lambda_23e71211_operator_call(const lambda_closure* capture, RefHandle& ahRef)
{
    RefPointer spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref.m_pObject)
    {
        unsigned int count = capture->target->TargetA.size;
        unsigned int found = -1;
        for (unsigned int i = 0; i < count && found == -1; ++i)
        {
            if ([ahRef](Entry* e) { return e && e->hReference == ahRef; }(static_cast<Entry**>(capture->target->TargetA.data)[i]))
                found = i;
        }
        if (found != -1)
        {
            ProcessActiveTargetHelper(static_cast<Entry**>(capture->target->TargetA.data)[found],
                capture->abForceRepath, (capture->target->cFlags & 1u) > 0, (capture->target->cFlags & 4u) > 0);
        }
        else
        {
            bool create = true;
            if (capture->apCheckParams)
            {
                capture->apCheckParams->pActionRef = spref.m_pObject;
                create = !capture->target->objConditions.pHead ||
                    capture->target->objConditions.IsTrue(*capture->apCheckParams);
                capture->apCheckParams->pActionRef = 0;
            }
            if (create)
            {
                Entry* entry = new Entry;
                entry->hReference = ahRef;
                DeferredBuildPathToTarget(entry, (capture->target->cFlags & 1u) > 0, (capture->target->cFlags & 4u) > 0);
                BSTArray<Entry*, BSTArrayHeapAllocator>& array = capture->target->TargetA;
                unsigned int index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array), array.capacity, sizeof(Entry*));
                if (index != -1)
                {
                    Entry** slot = static_cast<Entry**>(array.data) + index;
                    if (slot)
                        *slot = entry;
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_TESQuestTarget_lambda_23e71211_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405fbfb0
namespace ns_TESQuestTarget_lambda_4145e4e0_operator_call {
// The bit-flag callback.  src: reasoned name
extern "C" void DeferredBuildPathToTarget(void* a1, bool a2, bool a3);

// The owner.  src: reasoned name
struct Self
{
    int* m_p0;            // 0x00
    unsigned char* m_p8;  // 0x08
};

// The compared record.  src: reasoned name
struct Other
{
    char pad000[0x50];
    int m_u50;  // 0x50
};

// Compares the record id and runs the flag callback.
// src: reasoned name
int TESQuestTarget_lambda_4145e4e0_operator_call(Self* self, Other* a2)
{
    if (a2->m_u50 == *self->m_p0)
    {
        DeferredBuildPathToTarget(a2, (unsigned)(*self->m_p8 & 1) > 0, (unsigned)(*self->m_p8 & 4) > 0);
        return 0;
    }
    return 1;
}
}   // namespace ns_TESQuestTarget_lambda_4145e4e0_operator_call

// @f4 0x1405fc010
namespace ns_TESQuestTarget_lambda_9b048329_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESQuestTarget_lambda_9b048329_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESQuestTarget_lambda_9b048329_operator_call

// @f4 0x1405fc090
namespace ns_TESQuestTarget_lambda_4dbb7d2d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESQuestTarget_lambda_4dbb7d2d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESQuestTarget_lambda_4dbb7d2d_operator_call

// @f4 0x1405fc120
namespace ns_TESQuestTarget_lambda_f0c59f94_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESQuestTarget_lambda_f0c59f94_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESQuestTarget_lambda_f0c59f94_operator_call

// @f4 0x1405fc170
namespace ns_TESQuestTarget_lambda_f0c59f94_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESQuestTarget_lambda_f0c59f94_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESQuestTarget_lambda_f0c59f94_helper_func_cdecl

// @f4 0x1405fc1f0
namespace ns_TESQuestTarget_lambda_ed9cf08c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESQuestTarget_lambda_ed9cf08c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESQuestTarget_lambda_ed9cf08c_operator_call

// @f4 0x1405fc210
namespace ns_TESQuestTarget_lambda_ed9cf08c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESQuestTarget_lambda_ed9cf08c_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESQuestTarget_lambda_ed9cf08c_helper_func_cdecl

// @f4 0x1405fc2e0
namespace ns_ClearArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator {
// Clears an array of owned records: destroys every element, then frees the block when asked.

// The empty functor handed to the element-destroy pass.
struct DestroyFunctor {
};

// An array of record pointers: heap block, then the element count.
struct RecordArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_ForEach_TESQuestTarget_REF_DATA(RecordArray* array, DestroyFunctor* functor);

void ClearArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator(RecordArray* array, bool freeMemory)
{
    DestroyFunctor functor;
    BSTArray_ForEach_TESQuestTarget_REF_DATA(array, &functor);
    if (array->heap.data) {
        if (freeMemory) {
            array->heap.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_ClearArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator

// @f4 0x1405fc4c0
namespace ns_Find_REF_DATA {
// An object handle: the four-byte index-and-age pair the engine compares by value.
struct BSPointerHandle
{
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    bool operator==(const BSPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    unsigned int uiHandle;   // 0x0
};

// The engine's dynamic array: the allocator's block first, the element count at 0x10.
template <class T>
class BSTArray
{
public:
    T* pData;                // 0x00
    unsigned int uiCapacity; // 0x08
    unsigned int uiPad;      // 0x0c
    unsigned int uiSize;     // 0x10
};

// One target a quest can point at, with the reference handle it resolves to.
struct RefData
{
    unsigned char ucUnknown[0x50];   // 0x00
    BSPointerHandle Handle;          // 0x50
};

// The search predicate: the stored handle of an entry against the wanted one.
struct CompareTarget
{
    bool operator()(const RefData* pData, BSPointerHandle aValue) const
    {
        return pData && pData->Handle == aValue;
    }
};

// src: PC_PDB_2019 0x1405fc4c0
unsigned int Find(const BSTArray<RefData*>& arArray, const BSPointerHandle& arValue,
                  unsigned int aiStartIndex, const CompareTarget& arFunctor)
{
    unsigned int uiResult = (unsigned int)-1;
    for (unsigned int i = aiStartIndex; i < arArray.uiSize && uiResult == (unsigned int)-1; ++i)
    {
        if (arFunctor(arArray.pData[i], arValue))
        {
            uiResult = i;
        }
    }
    return uiResult;
}
}   // namespace ns_Find_REF_DATA

// @f4 0x1405fc5e0
namespace ns_BSTArray_ForEach_lambda_23e71211 {
// BSTArray_ForEach_lambda_23e71211: hands each 32-bit value of a small array to TESQuestTarget_lambda_23e71211_operator_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps up to two
// values in place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class IdVisitor;

uint32_t TESQuestTarget_lambda_23e71211_operator_call(IdVisitor& visitor, const uint32_t& id);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[8];
    };
};

struct SmallIdArray
{
    uint32_t BSTArray_ForEach_lambda_23e71211(IdVisitor& visitor);

    bool empty() const { return base.size == 0; }
    uint32_t* begin() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()); }
    uint32_t* end() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallIdArray::BSTArray_ForEach_lambda_23e71211(IdVisitor& visitor)
{
    uint32_t result = 1;
    for (uint32_t id : *this)
    {
        result = TESQuestTarget_lambda_23e71211_operator_call(visitor, id);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_23e71211

// @f4 0x1405fc680
namespace ns_BSTArray_ForEach_lambda_4145e4e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct TESQuestTarget
{
    struct REF_DATA
    {
        uint64_t uiField00;
        uint64_t uiField08;
        uint64_t uiField10;
        uint64_t uiField18;
        uint64_t uiField20;
        uint64_t uiField28;
        uint64_t uiField30;
        uint64_t uiField38;
        uint64_t uiField40;
        uint64_t uiField48;
        uint32_t hReferenceBits;
    };
};

struct TargetHandle
{
    uint32_t iBits;
};

struct TargetFlagsOwner
{
    uint8_t cFlags;
};

struct UpdateTargetRefFunctor
{
    TargetHandle* pHandle;
    TargetFlagsOwner* pOwner;

    BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData) const;
};

void DeferredBuildPathToTarget(TESQuestTarget::REF_DATA* apRefData, bool abFlag1, bool abFlag4);

inline BSContainer::ForEachResult UpdateTargetRefFunctor::operator()(TESQuestTarget::REF_DATA* apData) const
{
    if (apData->hReferenceBits == pHandle->iBits)
    {
        DeferredBuildPathToTarget(
            apData,
            (static_cast<uint32_t>(pOwner->cFlags) & 1u) > 0u,
            (static_cast<uint32_t>(pOwner->cFlags) & 4u) > 0u);
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return !this->size ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return !this->size ? 0 : static_cast<T*>(this->data) + this->size;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor);
};

// src: PC_PDB_2019 0x1405fc680
template <>
template <>
BSContainer::ForEachResult BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>::ForEach<UpdateTargetRefFunctor>(const UpdateTargetRefFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (TESQuestTarget::REF_DATA** pIt = begin(), **pEnd = end(); pIt != pEnd; ++pIt)
    {
        eResult = arFunctor(*pIt);
        if (eResult == BSContainer::kStop)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_4145e4e0

// @f4 0x1405fc6f0
namespace ns_TESQuest_ForEachRefInAlias_lambda_23e71211 {
struct Element
{
    char pad[24];
    void BSTArray_ForEach_lambda_23e71211(void* arg);
};

struct Owner
{
    char pad00[0xb8];
    Element* elements;    // 0xb8

    uint32_t TESQuest_GetAliasIndex_uint(uint32_t key);
    void TESQuest_ForEachRefInAlias_lambda_23e71211(void* arg, uint32_t key);
};

void Owner::TESQuest_ForEachRefInAlias_lambda_23e71211(void* arg, uint32_t key)
{
    uint32_t index = TESQuest_GetAliasIndex_uint(key);
    if (index != 0xffffffff)
        elements[index].BSTArray_ForEach_lambda_23e71211(arg);
}
}   // namespace ns_TESQuest_ForEachRefInAlias_lambda_23e71211

// @f4 0x1405fc740
namespace ns_TESFile_GetChunkDataStructStream_QUEST_TARGET_FILEDATA {
// Reads a record's raw data: the locked buffer plus a cursor and the form version.
struct RecordReader {
    uint8_t ReadByte() { return *cursor++; }

    const uint8_t* data;
    uint32_t size;
    uint32_t unk0c;
    const uint8_t* cursor;
    uint16_t version;
};

void BSStreamer_ScrapAllocator_Allocate(RecordReader* reader);
void BSStreamer_ScrapAllocator_Free(RecordReader* reader);

struct ColorRecord {
    uint8_t first[4];
    uint8_t second[4];
    uint8_t flags;
};

struct LoadedForm {
    uint8_t unk00[0x2b0];
    uint16_t version;
    uint8_t unk2b2[6];
    uint32_t dataSize;

    bool TESFile_GetChunkDataStructStream_QUEST_TARGET_FILEDATA(ColorRecord* record);
};

bool TESFile_GetChunkData_uint(LoadedForm* form, const uint8_t* data, uint32_t size);

// Loads the colour record; files before version 0x52 have no first colour.
bool LoadedForm::TESFile_GetChunkDataStructStream_QUEST_TARGET_FILEDATA(ColorRecord* record) {
    RecordReader reader;
    reader.size = dataSize;
    BSStreamer_ScrapAllocator_Allocate(&reader);
    reader.cursor = reader.data;
    reader.version = version;
    bool loaded = TESFile_GetChunkData_uint(this, reader.data, reader.size);
    if (loaded) {
        record->second[0] = reader.ReadByte();
        record->second[1] = reader.ReadByte();
        record->second[2] = reader.ReadByte();
        record->second[3] = reader.ReadByte();
        record->flags = *reader.cursor;
        reader.cursor += 4;
        if (reader.version >= 0x52) {
            record->first[0] = reader.ReadByte();
            record->first[1] = reader.ReadByte();
            record->first[2] = reader.ReadByte();
            record->first[3] = reader.ReadByte();
        }
    }
    BSStreamer_ScrapAllocator_Free(&reader);
    return loaded;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_QUEST_TARGET_FILEDATA

// @f4 0x1405fc850
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x1405fc8d0
namespace ns_TESQuestTarget_REF_DATA_ctor {
struct Object;

struct Object
{
	char pad00[0x50];
	unsigned int u50;
	char pad54[0x4];
	unsigned __int64 u58;
	unsigned char u60;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
void TeleportPath_ctor();

Object* TESQuestTarget_REF_DATA_ctor(Object* apThis)
{
	TeleportPath_ctor();
	apThis->u50 = BSUntypedPointerHandle_21_5_hNull;
	apThis->u58 = 0;
	apThis->u60 = 0;
	return apThis;
}
}   // namespace ns_TESQuestTarget_REF_DATA_ctor

// @f4 0x1405fc900
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_dtor {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestTarget_REF_DATAPtrArray::BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_dtor

// @f4 0x1405fc990
namespace ns_TESQuestTarget_REF_DATA_dtor {
uint64_t TeleportPath_dtor(uint64_t);
uint64_t BSActorPathingMessageQueue_scalar_deleting_dtor(uint64_t, uint32_t);

uint64_t TESQuestTarget_REF_DATA_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value1 == 0) {
        return TeleportPath_dtor(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return TeleportPath_dtor(arg1);
    }
    BSActorPathingMessageQueue_scalar_deleting_dtor(value1, 1);
    return TeleportPath_dtor(arg1);
}
}   // namespace ns_TESQuestTarget_REF_DATA_dtor

// @f4 0x1405fc9d0
namespace ns_BSTSmartPointer_operator_assign_QuestPathingRequest {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_QuestPathingRequest(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_QuestPathingRequest(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_QuestPathingRequest

// @f4 0x1405fca90
namespace ns_BSContainer_ArrayElementDeleter_TESQuestTarget_REF_DATA_operator_call {
struct Arg1;
struct Type1_58;

struct Arg1
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	volatile long u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSActorPathingMessageQueue_scalar_deleting_dtor(Type1_58*, unsigned int);
void TeleportPath_dtor(Arg1*);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_ArrayElementDeleter_TESQuestTarget_REF_DATA_operator_call(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_58* v0 = apArg1->p58;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	BSActorPathingMessageQueue_scalar_deleting_dtor(v0, 1);
	}
	}
	TeleportPath_dtor(apArg1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apArg1, false);
	}
	return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_TESQuestTarget_REF_DATA_operator_call

// @f4 0x1405fcb00
namespace ns_TESQuestTarget_REF_DATA_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void* TeleportPath_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESQuestTarget_REF_DATA_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m58 != 0)
    {
        void* value = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m0) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value, 1);
        }
    }
    TeleportPath_dtor(apArg1);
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
}   // namespace ns_TESQuestTarget_REF_DATA_scalar_deleting_dtor

// @f4 0x1405fcc30
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Clear {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestTarget_REF_DATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Clear

// @f4 0x1405fcc90
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_MoveItems {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestTarget_REF_DATAPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESQuestTarget_REF_DATA*));
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405fcd10
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Remove {
void BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Remove

// @f4 0x1405fcd70
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1405fce10
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1405fcea0
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_uint {
void BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1405fcf00
namespace ns_BSPathingRequest_SetDestination {
struct Object;

struct Member58_Object
{
	char data[0x2b];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
	unsigned char u83;
};

unsigned __int64 BSPathingLocation_operator_assign(void*);

void BSPathingRequest_SetDestination(Object* apThis)
{
	unsigned char v0 = apThis->u83;
	unsigned __int64 r0 = BSPathingLocation_operator_assign(&apThis->k58);
	unsigned __int64 v1 = r0;
	apThis->u83 = (unsigned char)v0;
}
}   // namespace ns_BSPathingRequest_SetDestination

// @f4 0x1405fcf50
namespace ns_BSPathingGoal_SetLocation {
struct Object;

struct Member10_Object
{
	char data[0x2b];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned char u3b;
};

unsigned __int64 BSPathingLocation_operator_assign(void*);

void BSPathingGoal_SetLocation(Object* apThis)
{
	unsigned char v0 = apThis->u3b;
	unsigned __int64 r0 = BSPathingLocation_operator_assign(&apThis->k10);
	unsigned __int64 v1 = r0;
	apThis->u3b = (unsigned char)v0;
}
}   // namespace ns_BSPathingGoal_SetLocation

// @f4 0x1429d7780
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget

// @f4 0x1429d77b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuestTarget {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuestTarget(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuestTarget

// @f4 0x1429d77c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget

// @f4 0x1429d77d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget

// @f4 0x1429d77e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget

// @f4 0x1429d77f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget

// @f4 0x1429d7800
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget

// @f4 0x1429d7810
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget

// @f4 0x1429d7820
namespace ns_init_DEG_15_TESQuestTarget {
// init_DEG_15_TESQuestTarget: static initialiser: DEG_15_TESQuestTarget = DEG_1_TESQuestTarget * 15.

extern float DEG_15_TESQuestTarget;
extern float DEG_1_TESQuestTarget;

void init_DEG_15_TESQuestTarget()
{
    DEG_15_TESQuestTarget = DEG_1_TESQuestTarget * 15.0f;
}
}   // namespace ns_init_DEG_15_TESQuestTarget

// @f4 0x1429d7840
namespace ns_init_DEG_1_TESQuestTarget {
extern float DEG_TO_RAD_TESQuestTarget;
extern float DEG_1_TESQuestTarget;

void init_DEG_1_TESQuestTarget()
{
    DEG_1_TESQuestTarget = DEG_TO_RAD_TESQuestTarget;
}
}   // namespace ns_init_DEG_1_TESQuestTarget

// @f4 0x1429d7860
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESQuestTarget {
extern unsigned char EmptyIdentifierSC_TESQuestTarget[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESQuestTarget()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESQuestTarget, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESQuestTarget

// @f4 0x1429d7870
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESQuestTarget {
extern float fHk2BSScaleSC_TESQuestTarget;
extern float fBS2HkScaleSC_TESQuestTarget;

float init_bhkConvert_fBS2HkScaleSC_TESQuestTarget()
{
    fBS2HkScaleSC_TESQuestTarget = 1.0f / fHk2BSScaleSC_TESQuestTarget;
    return 1.0f / fHk2BSScaleSC_TESQuestTarget;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESQuestTarget

// @f4 0x1429d7890
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuestTarget {
extern float DEG_15_TESQuestTarget;
extern float fMaxAngleToConsiderForwardC_TESQuestTarget;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuestTarget()
{
    fMaxAngleToConsiderForwardC_TESQuestTarget = DEG_15_TESQuestTarget;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuestTarget

// @f4 0x1429d78b0
namespace ns_init_Movement_Constants_fSmallAngleS_TESQuestTarget {
extern float DEG_1_TESQuestTarget;
extern float fSmallAngleS_TESQuestTarget;

void init_Movement_Constants_fSmallAngleS_TESQuestTarget()
{
    fSmallAngleS_TESQuestTarget = DEG_1_TESQuestTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESQuestTarget

// @f4 0x1429d78d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESQuestTarget {
extern float DEG_1_TESQuestTarget;
extern float fSmallAngleSpeedS_TESQuestTarget;

void init_Movement_Constants_fSmallAngleSpeedS_TESQuestTarget()
{
    fSmallAngleSpeedS_TESQuestTarget = DEG_1_TESQuestTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESQuestTarget

// @f4 0x1429d78f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESQuestTarget {
extern float fBS2HkScaleSC_TESQuestTarget;
extern float vBS2HkScaleSC_TESQuestTarget;
extern float vBS2HkScaleSC_m128_f32_1_TESQuestTarget;
extern float vBS2HkScaleSC_m128_f32_2_TESQuestTarget;

void init_bhkConvert_vBS2HkScaleSC_TESQuestTarget()
{
	vBS2HkScaleSC_TESQuestTarget = fBS2HkScaleSC_TESQuestTarget;
	vBS2HkScaleSC_m128_f32_1_TESQuestTarget = fBS2HkScaleSC_TESQuestTarget;
	vBS2HkScaleSC_m128_f32_2_TESQuestTarget = fBS2HkScaleSC_TESQuestTarget;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESQuestTarget

// @f4 0x1429d7920
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESQuestTarget {
struct Point3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC_TESQuestTarget;
extern Point3 vHk2BSScaleSC_TESQuestTarget;

void init_bhkConvert_vHk2BSScaleSC_TESQuestTarget()
{
    const float component = fHk2BSScaleSC_TESQuestTarget;
    vHk2BSScaleSC_TESQuestTarget.x = component;
    vHk2BSScaleSC_TESQuestTarget.y = component;
    vHk2BSScaleSC_TESQuestTarget.z = component;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESQuestTarget

// @f4 0x142b6f370
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestTarget

// @f4 0x142b6f3d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestTarget

// @f4 0x142b6f3e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESQuestTarget

// @f4 0x142b6f3f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestTarget

// @f4 0x142b6f400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESQuestTarget

// @f4 0x142b6f410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESQuestTarget

// @f4 0x142b6f420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestTarget
