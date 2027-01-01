// Functions of game/script/BGSGameScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include "NiObject.h"
#include <atomic>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/DatabaseHandles.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/HashNode.h"
#include "shared/InitObject.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/MessageObject.h"
#include "shared/RefCountedBlock.h"
#include "shared/ScatterTable.h"
#include "shared/StringHandle.h"
#include "BSTArray_inst.h"
#include "shared/HashTable.h"
#include "shared/NoOpFunctor.h"
#include "shared/BSStorage.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "TESForm.h"
#include "enums/BSContainer.h"
#include "types/TESActorBaseData.h"
#include "BSScript_IVirtualMachine.h"
#include "types/BSScript_IObjectHandlePolicy.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSScript_MergedBoundScript.h"
#include "layout/BSScript_Variable.h"
#include "layout/BSTScatterTableEntry_BSFixedString_SimpleValue.h"
#include "layout/BSTScatterTableEntry_BSFixedString_Variable.h"
#include "layout/BSTSmartPointer_BoundScript.h"
#include "layout/BSTSmartPointer_Object.h"
#include "layout/BSTSmartPointer_StructTypeInfo.h"
#include "layout/BoundScript_SimpleValue.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x14131be20  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSGameScriptObjectBindPolicy_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14131be40  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSGameScriptObjectBindPolicy_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x14131be80  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptObjectBindPolicy_lambda_fe69b2fa_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x14131beb0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptObjectBindPolicy_lambda_fe69b2fa_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x14131c310  game/script/BGSGameScriptObjectBindPolicy.cpp:692
namespace ns_GameScript_ObjectBindPolicy_StartSaveLoad {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ObjectBindPolicy {
    uint8_t unk00[0x50];
    BSSpinLock kQueueLock;
    uint8_t bResolveCalled;
    uint8_t bIgnoringClear;
    void StartSaveLoad();
};

void ObjectBindPolicy::StartSaveLoad() {
    LockGuard guard(&kQueueLock);
    bResolveCalled = 0;
    bIgnoringClear = 1;
}
}   // namespace ns_GameScript_ObjectBindPolicy_StartSaveLoad

// @f4 0x14131c370  game/script/BGSGameScriptObjectBindPolicy.cpp:703
namespace ns_GameScript_ObjectBindPolicy_EndSaveLoad {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ObjectBindPolicy {
    uint8_t unk00[0x50];
    BSSpinLock kQueueLock;
    uint8_t bResolveCalled;
    uint8_t bIgnoringClear;
    void EndSaveLoad();
};

extern "C" void GameScript_ObjectBindPolicy_ResolveScriptProperties(ObjectBindPolicy* self);

void ObjectBindPolicy::EndSaveLoad() {
    LockGuard guard(&kQueueLock);
    bIgnoringClear = 0;
    GameScript_ObjectBindPolicy_ResolveScriptProperties(this);
}
}   // namespace ns_GameScript_ObjectBindPolicy_EndSaveLoad

// @f4 0x14131c3d0  game/script/BGSGameScriptObjectBindPolicy.cpp:711
namespace ns_GameScript_ObjectBindPolicy_ResetAllScripts {
// BSTScatterTableEntry<unsigned __int64, unsigned __int64, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct BSTScatterTableEntry {
    unsigned __int64 Item;                 // 00
    BSTScatterTableEntry* pNext;       // 08
};

// BSTSet<unsigned __int64, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct BSTSet_unsigned___int64 {
    char pad00[0x0C];
    unsigned int uiSize;                   // 0C
    char pad10[0x18];
    BSTScatterTableEntry* pTable;      // 28
};

// GameScript::ObjectBindPolicy::InitScripts  // src: PDB 1.10.155
extern void GameScript_ObjectBindPolicy_InitScripts(void* aThis, unsigned __int64 aItem) throw();

namespace GameScript {

// src: PC_PDB_2019 0x14131c3d0
class ObjectBindPolicy {
public:
    void ResetAllScripts();

private:
    char base00[0x50];
    BSSpinLock kQueueLock;                                  // 50
    bool bResolveCalled;                                    // 58
    bool bIgnoringClear;                                    // 59
    bool bInitialLoadDone;                                  // 5A
    char pad5B[5];
    char kQueuedObjects[0x30];                              // 60
    char kQueuedAliases[0x18];                              // 90
    BSTSet_unsigned___int64 kInitiallyLoadedObjects; // A8
};

} // namespace GameScript

// src: PC_PDB_2019 0x14131c3d0
void GameScript::ObjectBindPolicy::ResetAllScripts()
{
    BSAutoLock<BSSpinLock> guard(kQueueLock);

    BSTScatterTableEntry* pTable = kInitiallyLoadedObjects.pTable;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* scanEnd = nullptr;
    BSTScatterTableEntry* end;

    if (pTable != nullptr) {
        current = kInitiallyLoadedObjects.pTable;
        scanEnd = &pTable[kInitiallyLoadedObjects.uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (kInitiallyLoadedObjects.pTable != nullptr)
        end = &pTable[kInitiallyLoadedObjects.uiSize];
    else
        end = nullptr;

    while (current != end) {
        GameScript_ObjectBindPolicy_InitScripts(this, current->Item);
        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResetAllScripts

// @f4 0x14131c580  game/script/BGSGameScriptObjectBindPolicy.cpp:733
namespace ns_GameScript_ObjectBindPolicy_ResolveNPCTemplate {
// BSScript::ObjectBindPolicy::ResolveNPCTemplate
// src: PDB 1.10.155

struct BSTSmartPointerIntrusiveRefCount;

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void* GameScript_GetScriptedNPCBase(void* a_form);
extern void MemoryManager_UpdateInitState(char* a_manager, unsigned int* a_flags);
extern void MemoryManager_Deallocate(void* a_manager, void* a_memory, bool a_flag);
extern void BSTArrayBase_ctor(void* a_base);
extern void BSTArrayBase_dtor(void* a_base);

class BSFixedString {
public:
    ~BSFixedString();

private:
    void* pData;
};

class NamedEntryList {
public:
    void Clear();
};


class BSScrapArrayAllocator {
public:
    void Deallocate();
};

class IObjectHandlePolicy;

class IVirtualMachine {
public:
    virtual void vf00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void vf22();
    virtual void vf23();
    virtual void CreateStruct();
    virtual void vf25();
    virtual void vf26();
    virtual void BindNativeMethod();
    virtual void vf28();
    virtual void vf29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void vf37();
    virtual void vf38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void vf45();
    virtual void vf46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

class IObjectHandlePolicy {
public:
    virtual void vf00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t a_type, TESForm* a_form);
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual TESForm* GetObjectForHandle(uint32_t a_type, uint64_t a_handle);
};

namespace BSScript {

class BoundScript : public NamedEntryList {
public:
    long uiRefCount;
    int32_t unk04;
    BSFixedString sType;
};

}  // namespace BSScript

template <class T, class TRefCountPolicy>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSScrapArray() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) { BSTArrayBase_ctor(&m_base); }

    void* pScrapHeap;
    T* pBuffer;
    uint32_t uiAllocSize;
    uint32_t m_unk14;
    BSTArrayBase m_base;
};

namespace BSScript {

class ObjectBindPolicy {
public:
    void GetBoundInfoDiff(uint64_t a_handle,
        BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff) const;
    void AddBoundInfo(uint64_t a_handle,
        const BSScrapArray<BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>>& a_diff);

    void* m_unk00;
    void* pVM;
};

}  // namespace BSScript

void GameScript_ObjectBindPolicy_ResolveNPCTemplate(BSScript::ObjectBindPolicy* a_self, uint64_t auiNPCHandle)
{
    typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPointer;
    typedef BSScrapArray<BoundScriptPointer> BoundScriptArray;

    IVirtualMachine* lookup = static_cast<IVirtualMachine*>(a_self->pVM);
    IObjectHandlePolicy* manager = lookup->GetObjectHandlePolicy();
    TESForm* form = manager->GetObjectForHandle(0x2D, auiNPCHandle);
    if (!form)
        return;
    if (form->IsCreated())
        return;
    TESForm* base = static_cast<TESForm*>(GameScript_GetScriptedNPCBase(form));
    if (!base)
        return;
    if (base == form)
        return;

    uint64_t hbaseObjHandle = manager->GetHandleForObject(0x2D, base);
    BoundScriptArray kboundInfo;
    a_self->GetBoundInfoDiff(hbaseObjHandle, kboundInfo);
    a_self->AddBoundInfo(auiNPCHandle, kboundInfo);

    BoundScriptPointer* p = kboundInfo.pBuffer;
    if (p) {
        if (kboundInfo.m_base.size) {
            uint64_t n = kboundInfo.m_base.size;
            do {
                BSScript::BoundScript* object = p->pPtr;
                if (object) {
                    if (_InterlockedDecrement(&object->uiRefCount) == 0) {
                        object->Clear();
                        object->sType.~BSFixedString();
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
                    }
                }
                ++p;
            } while (--n);
        }
        kboundInfo.Deallocate();
        kboundInfo.m_base.size = 0;
    }
    BSTArrayBase_dtor(&kboundInfo.m_base);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveNPCTemplate

// @f4 0x14131c7c0  game/script/BGSGameScriptObjectBindPolicy.cpp:769
namespace ns_GameScript_ObjectBindPolicy_EnsureBaseDataLoaded {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, void* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();
extern void BSScript_BoundScript_ClearProperties(void* self) throw();

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() throw() {
        pAllocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            uint32_t n = size;
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void reserve(uint32_t auiSize) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, &functor, auiSize, sizeof(T));
    }
    void push_back(const T& item) throw() {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) throw() { _InterlockedIncrement(&apObject->refCount); }
    template <class T>
    static void Release(T* apObject) throw() {
        if (apObject && _InterlockedDecrement(&apObject->refCount) == 0)
            delete apObject;
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer() throw() {
        RefCount::Release(pPtr);
    }
    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

namespace BSScript {
class BoundScript {
public:
    ~BoundScript() throw() { BSScript_BoundScript_ClearProperties(this); }
    static void operator delete(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
    volatile long refCount;
    BSFixedString sType;
};

class MergedBoundScript {
public:
    MergedBoundScript(const BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arChild) : spChildScript(arChild) {}
    ~MergedBoundScript() throw() {}
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
    BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
};

class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle);
};

class IVirtualMachine {
public:
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk16();
    virtual void Unk17();
    virtual void CreateStruct();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void BindNativeMethod();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk25();
    virtual void Unk26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();
    IVirtualMachine* pVM;
};
}

class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t formID;
};

namespace GameScript {
class FragmentSystem {
public:
    bool GetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& arBoundScript) const throw();
};

class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    void InitScripts(unsigned __int64 auiCObjHandle) throw();
protected:
    virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
private:
    void InitScriptsImpl(unsigned __int64 auiObject, const BSScrapArray<BSScript::MergedBoundScript>& aBoundInfoA, bool abCreateIfNecessary) throw();
};
}

class GameVM {
public:
    uint8_t pad00[0x368];
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PC_PDB_2019 0x14131c7c0
void GameScript::ObjectBindPolicy::EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle)
{
    InitScripts(auiCObjHandle);
    BSScript::IObjectHandlePolicy* pHandlePolicy = pVM->GetObjectHandlePolicy();
    if (pHandlePolicy->HandleIsType(0, auiCObjHandle)) {
        TESForm* pform = static_cast<TESForm*>(pHandlePolicy->GetObjectForHandle(0, auiCObjHandle));
        if (pform) {
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pfragmentBindInfo;
            if (BSTSingletonSDMBase_pinstanceS_GameVM->fragmentSystem.GetFragmentBoundInfo(pform->formID, pfragmentBindInfo) && pfragmentBindInfo) {
                BSScrapArray<BSScript::MergedBoundScript> fragmentScriptA;
                fragmentScriptA.reserve(1);
                fragmentScriptA.push_back(BSScript::MergedBoundScript(pfragmentBindInfo));
                InitScriptsImpl(auiCObjHandle, fragmentScriptA, false);
            }
        }
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_EnsureBaseDataLoaded

// @f4 0x14131c9c0  game/script/BGSGameScriptObjectBindPolicy.cpp:798
namespace ns_GameScript_ObjectBindPolicy_ObjectNoLongerNeeded {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x14131c9c0 (declaration types; members are read and written at byte offsets)

extern uint8_t GameScript_UniqueIDCompareFunctor_vftable[];
extern uint8_t GameScript_RemoveUniqueIDAndRefrFunctor_vftable[];
bool GameScript_IsInContainer_RefrOrInventoryObj(uint8_t*);
uint8_t* GameScript_RefrOrInventoryObj_ctor_uint64(uint8_t*, uint64_t);
void TESForm_SetFormRetainsID(uint8_t*, bool);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(uint8_t*, uint8_t*, uint8_t*, bool);

void GameScript_ObjectBindPolicy_ObjectNoLongerNeeded(uint8_t* self, uint64_t aCObjHandle)
{
    uint64_t cleanItem[2];
    uint64_t findUniqueID[2];
    uint64_t refr[3];
    bool refrOrInventoryObj;
    uint64_t t1;
    GameScript_RefrOrInventoryObj_ctor_uint64(((uint8_t*)refr), aCObjHandle);
    if ((*(uint64_t*)(refr) != (uint64_t)0)) {
        TESForm_SetFormRetainsID((uint8_t*)*(uint64_t*)(refr), false);
    }
    refrOrInventoryObj = GameScript_IsInContainer_RefrOrInventoryObj(((uint8_t*)refr));
    if (((uint8_t)refrOrInventoryObj != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)refr + 0x8);
        *(uint64_t*)(findUniqueID) = (uint64_t)GameScript_UniqueIDCompareFunctor_vftable;
        *(uint16_t*)((uint8_t*)findUniqueID + 0x8) = (uint16_t)*(uint16_t*)((uint8_t*)refr + 0x10);
        *(uint64_t*)(cleanItem) = (uint64_t)GameScript_RemoveUniqueIDAndRefrFunctor_vftable;
        *(uint8_t*)((uint8_t*)cleanItem + 0x8) = (uint8_t)0x0; *(uint8_t*)(((uint8_t*)cleanItem + 0x8) + 1) = (uint8_t)0x0;
        TESObjectREFR_FindAndWriteStackDataForInventoryItem((uint8_t*)t1, ((uint8_t*)findUniqueID), ((uint8_t*)cleanItem), false);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ObjectNoLongerNeeded

// @f4 0x14131d0b0  game/script/BGSGameScriptObjectBindPolicy.cpp:933
namespace ns_GameScript_ObjectBindPolicy_PostBindObject {
extern "C" void* TESForm_SetFormRetainsID(void* self, uint8_t flag);

struct VTable {
    uint64_t unk_field_1[12];
    void* (__fastcall* GetObjectForHandle)(void* self, uint32_t size, void* arg);
};

struct VTable2 {
    uint64_t unk_field_2[51];
    void* (__fastcall* GetObjectHandlePolicy)(void* self);
};

struct ObjectBindPolicy {
    uint64_t unk00;
    void* pVM;
};

extern "C" void* GameScript_ObjectBindPolicy_PostBindObject(ObjectBindPolicy* self, void* aCObjHandle)
{
    void* inner = self->pVM;
    VTable2* vt2 = *reinterpret_cast<VTable2**>(inner);
    void* robjHandlePolicy = vt2->GetObjectHandlePolicy(inner);
    VTable* vt = *reinterpret_cast<VTable**>(robjHandlePolicy);
    void* prefr = vt->GetObjectForHandle(robjHandlePolicy, 0x40, aCObjHandle);
    if (prefr != nullptr) {
        return TESForm_SetFormRetainsID(prefr, 1);
    }
    return nullptr;
}
}   // namespace ns_GameScript_ObjectBindPolicy_PostBindObject

// @f4 0x14131d100  game/script/BGSGameScriptObjectBindPolicy.cpp:954
namespace ns_GameScript_ObjectBindPolicy_ReadExtraInfo {

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicy
{
    virtual void pad0() = 0;
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) = 0;
    virtual void GetHandleType() = 0;
    virtual void IsHandleLoaded() = 0;
    virtual void IsHandleObjectAvailable() = 0;
    virtual void ShouldAttemptToCleanHandle() = 0;
    virtual void EmptyHandle() = 0;
    virtual void GetHandleForObject() = 0;
    virtual void HasParent() = 0;
    virtual void GetParentHandle() = 0;
    virtual void GetHandleScriptsMovedFrom() = 0;
    virtual void GetSaveRemappedHandle() = 0;
    virtual const void *GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) = 0;
};

// BSScript::IVirtualMachine  // src: PDB 1.10.155
struct IVirtualMachine
{
    virtual void v0() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual void RegisterObjectType() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void GetTypeIDForScriptObject() = 0;
    virtual void GetScriptObjectsWithATypeID() = 0;
    virtual void GetParentNativeType() = 0;
    virtual void TypeIsValid() = 0;
    virtual void ReloadType() = 0;
    virtual void TasksToJobs() = 0;
    virtual void CalculateFullReloadList() = 0;
    virtual void GetScriptStructType() = 0;
    virtual void GetScriptStructTypeNoLoad() = 0;
    virtual void GetChildStructTypes() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void CreateStruct() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void BindNativeMethod() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void ForEachBoundObject() = 0;
    virtual void FindBoundObject() = 0;
    virtual void MoveBoundObjects() = 0;
    virtual void ResetAllBoundObjects() = 0;
    virtual void CastObject() = 0;
    virtual void SetPropertyValue() = 0;
    virtual void GetPropertyValue() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void HandleImplementsEvent() = 0;
    virtual void AddEventRelay() = 0;
    virtual void RemoveEventRelay() = 0;
    virtual void RemoveAllEventRelays() = 0;
    virtual void SendEvent() = 0;
    virtual void DispatchStaticCall() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void DispatchUnboundMethodCall() = 0;
    virtual void IsWaitingOnLatent() = 0;
    virtual void ReturnFromLatent() = 0;
    virtual void GetErrorLogger() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
};


// GameScript::ObjectBindPolicy  // src: PDB 1.10.155
struct ObjectBindPolicy
{
    void *vftable;
    IVirtualMachine *pVM;
};

struct TESForm
{
    char pad00[0x14];
    unsigned int iFormID;
    char pad18[2];
    unsigned char cFormType;
};

extern void GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadAliases(ObjectBindPolicy *, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo(ObjectBindPolicy *, unsigned int, unsigned char, const void *, unsigned __int16, BSStorage *);
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(IVirtualMachine *, const char *, unsigned int);

// GameScript::ObjectBindPolicy::ReadExtraInfo  // src: PDB 1.10.155
void GameScript_ObjectBindPolicy_ReadExtraInfo(ObjectBindPolicy *aThis, unsigned __int64 auiCObjHandle,
                   unsigned __int16 ausHandleVersion, const void *akHandleReaderWriter,
                   BSStorage *akStorage)
{
    IObjectHandlePolicy *robjHandlePolicy = aThis->pVM->GetObjectHandlePolicy();
    if (!robjHandlePolicy->HandleIsType(0, auiCObjHandle))
        return;

    const TESForm *pform = (const TESForm *)robjHandlePolicy->GetObjectForHandle(0, auiCObjHandle);
    if (!pform)
        return;

    unsigned int uiformID = pform->iFormID;
    unsigned char fragmentKind = pform->cFormType;
    unsigned char version;

    if (fragmentKind == 'P')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
        {
            GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo(aThis, uiformID, version, akHandleReaderWriter, ausHandleVersion, akStorage);
            GameScript_ObjectBindPolicy_ReadAliases(aThis, akHandleReaderWriter, ausHandleVersion, akStorage);
        }
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, "Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
    }
    else if (fragmentKind == 'O')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo(aThis, uiformID, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, "Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
    }
    else if (fragmentKind == '~')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo(aThis, uiformID, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, "Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
    }
    else if (fragmentKind == 'R')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo(aThis, uiformID, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, "Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
    }
    else if (fragmentKind == '_')
    {
        if (akStorage->Read(1, &version) == 0 && version >= 2)
            GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo(aThis, uiformID, version, akHandleReaderWriter, ausHandleVersion, akStorage);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(aThis->pVM, "Extra bind data version too old. Must be version 2 or newer", BSScript::ErrorLogger::ERR_ERROR);
    }
    else if (fragmentKind == '7')
    {
        unsigned char terminalVersion = 0;
        if (akStorage->Read(1, &version) == 0)
            terminalVersion = version;
        GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo(aThis, uiformID, terminalVersion, akHandleReaderWriter, ausHandleVersion, akStorage);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadExtraInfo

// @f4 0x14131d380  game/script/BGSGameScriptObjectBindPolicy.cpp:1030
namespace ns_GameScript_ObjectBindPolicy_IsIgnoringClear {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct ObjectBindPolicy {
    uint8_t unk00[0x50];
    BSSpinLock kQueueLock;
    uint8_t bResolveCalled;
    bool bIgnoringClear;
};

bool GameScript_ObjectBindPolicy_IsIgnoringClear(ObjectBindPolicy* self) {
    LockGuard guard(&self->kQueueLock);
    return self->bIgnoringClear;
}
}   // namespace ns_GameScript_ObjectBindPolicy_IsIgnoringClear

// @f4 0x14131d3e0  game/script/BGSGameScriptObjectBindPolicy.cpp:1190
namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_BoundScript {
// src: PC_PDB_2019 0x14131d3e0

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Variable;
void MemoryManager_UpdateInitState(void* allocator, uint32_t* initState);
void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
void BSTScatterTableBase_dtor_Variable(void* table);
}

struct BSTScrapHashMap_BSFixedString_BSScript_Variable
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    uint64_t pTable;
};

struct IVMObjectBindInterface
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual bool InitObjectProperties(void* object, BSTScrapHashMap_BSFixedString_BSScript_Variable* properties, uint32_t nonConvertedCount, bool initValues);
};

struct ObjectBindPolicy
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void slot20();
    virtual void slot28();
    virtual void slot30();
    virtual void slot38();
    virtual void slot40();
    virtual void slot48();
    virtual void slot50();
    virtual void slot58();
    virtual void slot60();
    virtual void slot68();
    virtual void slot70();
    virtual void ConvertProperties(uint64_t objTarget, void* boundScript, bool postSaveConstOnly, BSTScrapHashMap_BSFixedString_BSScript_Variable* properties, uint32_t* nonConvertedCount);

    void* pVM;
    IVMObjectBindInterface* pBindInterface;
};

void GameScript_ObjectBindPolicy_ResolveProperties_BoundScript(ObjectBindPolicy* policy, uint64_t auiCObjTarget, void* akObject, void* akBoundScript, bool abPostSaveConstOnly)
{
    BSTScrapHashMap_BSFixedString_BSScript_Variable kproperties;
    uint32_t uinonConvertedProperties;

    kproperties.pTerminator = &BSTScatterTableKernel_deadbeef_Variable;
    kproperties.uiSize = 0;
    kproperties.uiFree = 0;
    kproperties.uiLastFree = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* scrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);

    kproperties.pTable = 0;
    uinonConvertedProperties = 0;
    kproperties.pThreadScrapHeap = scrapHeap;

    policy->ConvertProperties(auiCObjTarget, akBoundScript, abPostSaveConstOnly, &kproperties, &uinonConvertedProperties);

    policy->pBindInterface->InitObjectProperties(akObject, &kproperties, uinonConvertedProperties, !abPostSaveConstOnly);
    BSTScatterTableBase_dtor_Variable(&kproperties.unk08);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_BoundScript

// @f4 0x14131d4d0  game/script/BGSGameScriptObjectBindPolicy.cpp:1205
namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript {
struct ScriptRequest;
struct ScriptContext;
struct ArgumentList;
struct ArgumentTable
{
    uint32_t entryLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    void* allocator;
    void* entries;
};

// The table the arguments are prepared in: a word, then the table itself.
struct PreparedArguments
{
    void* unknown000;
    ArgumentTable table;
};

struct IVMObjectBindInterface;
struct DispatcherOperations
{
    void (*reserved[10])();
    void (*InitObjectProperties)(IVMObjectBindInterface*, ScriptContext*, const PreparedArguments*, uint32_t, bool);
};

struct IVMObjectBindInterface
{
    const DispatcherOperations* operations;
};

struct ObjectBindPolicy;
struct ScriptCallOperations
{
    void (*reserved[14])();
    void (*prepare)(ObjectBindPolicy*, ScriptRequest*, const ArgumentList*, bool, PreparedArguments*, uint32_t*);
};

struct ObjectBindPolicy
{
    const ScriptCallOperations* operations;
    void* pVM;
    IVMObjectBindInterface* pBindInterface;

    void GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript(ScriptRequest* request, ScriptContext* context,
                       const ArgumentList* arguments, bool deferred);
};

uint32_t BSScript_MergedBoundScript_GetMaxPropertyCount(const ArgumentList* arguments);
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(ArgumentTable* table, uint32_t capacity);
void BSTScatterTableBase_dtor_Variable(ArgumentTable* table);

void ObjectBindPolicy::GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript(ScriptRequest* auiCObjTarget, ScriptContext* akObject,
                              const ArgumentList* akBoundScript, bool abPostSaveConstOnly)
{
    PreparedArguments kproperties;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(&kproperties.table, BSScript_MergedBoundScript_GetMaxPropertyCount(akBoundScript));
    uint32_t uinonConvertedProperties = 0;

    operations->prepare(this, auiCObjTarget, akBoundScript, abPostSaveConstOnly, &kproperties, &uinonConvertedProperties);
    pBindInterface->operations->InitObjectProperties(pBindInterface, akObject, &kproperties, uinonConvertedProperties, !abPostSaveConstOnly);
    BSTScatterTableBase_dtor_Variable(&kproperties.table);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveProperties_MergedBoundScript

// @f4 0x14131e460  game/script/BGSGameScriptObjectBindPolicy.cpp:1332
namespace ns_GameScript_ObjectBindPolicy_ReadAliases {
// A stream that saved data is read from.
class BSStorage {
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int32_t Read(uint32_t size, void* buffer);

    // Reads a 16-bit count; a failed read counts as nothing.
    uint16_t ReadCount()
    {
        uint16_t count = 0;
        uint16_t stored;
        if (Read(sizeof(stored), &stored) == 0) {
            count = stored;
        }
        return count;
    }
};

// Decides what object handles mean.
class IObjectHandlePolicy {
public:
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual uint64_t EmptyHandle();
};

// The script machine; only the function that gives the handle policy is used here.
class IVirtualMachine {
public:
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk16();
    virtual void Unk17();
    virtual void CreateStruct();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void BindNativeMethod();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk25();
    virtual void Unk26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct LoadContext;

void BSScript_ObjectBindPolicy_ReadObjectHandle(BSStorage* reader, LoadContext* context, uint16_t version, uint64_t* handle);

// Loads saved objects into the script machine.
struct ObjectBindPolicy {
    void GameScript_ObjectBindPolicy_ReadAliases(LoadContext* context, uint16_t version, BSStorage* reader);
    void BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer(uint64_t handle, LoadContext* context, BSStorage* reader);

    uint64_t unk00;
    IVirtualMachine* pVM;
};

// Reads a count, then that many handles, loading the object behind each one.
void ObjectBindPolicy::GameScript_ObjectBindPolicy_ReadAliases(LoadContext* arkHandleReaderWriter, uint16_t ausHandleVersion, BSStorage* arkStorage)
{
    uint16_t count = arkStorage->ReadCount();
    uint64_t halias = pVM->GetObjectHandlePolicy()->EmptyHandle();
    for (uint16_t uscurAlias = 0; uscurAlias < count; ++uscurAlias) {
        BSScript_ObjectBindPolicy_ReadObjectHandle(arkStorage, arkHandleReaderWriter, ausHandleVersion, &halias);
        BSScript_ObjectBindPolicy_LoadFromBoundInfoBuffer(halias, arkHandleReaderWriter, arkStorage);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadAliases

// @f4 0x14131f100  game/script/BGSGameScriptObjectBindPolicy.cpp:1572
void BSScript_ObjectBindPolicy_ReadString(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void GameScript_ObjectBindPolicy_ReadFragment(char* akStorage, char* arsObjName, char* arsFuncName)
{
    uint64_t out1;
    uint32_t value1 = etMemContextS;
    etMemContextS = 0x16;
    char* value2 = *reinterpret_cast<char**>(akStorage);
    (*reinterpret_cast<void (***)(char*, uint32_t, uint64_t*)>(akStorage))[4](akStorage, 1, &out1);
    BSScript_ObjectBindPolicy_ReadString(akStorage, arsObjName);
    BSScript_ObjectBindPolicy_ReadString(akStorage, arsFuncName);
    etMemContextS = value1;
}

// @f4 0x14131f190  game/script/BGSGameScriptObjectBindPolicy.cpp:1585
struct GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Source
{
    uint64_t kCreatedObject;
    uint64_t kBoundInfo_pkChildScript;
    uint64_t kBoundInfo_pkParentScript;
};

struct GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Target
{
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
    virtual void ResolveProperties(uint64_t, GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Source*, uint64_t*, bool);
};

struct GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Object
{
    uint64_t kHandle;
    GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Target* rObjBindPolicy;
};

int GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call(GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Object* object, GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Source* arQueuedObj)
{
    if (arQueuedObj->kCreatedObject != 0)
    {
        uint64_t* second = &arQueuedObj->kBoundInfo_pkChildScript;
        if (arQueuedObj->kBoundInfo_pkChildScript != 0 || second[1] != 0)
        {
            GameScript_ObjectBindPolicy_ResolveQueuedObjectFunctor_operator_call_Target* target = object->rObjBindPolicy;
            uint64_t firstArg = object->kHandle;
            target->ResolveProperties(firstArg, arQueuedObj, second, false);
        }
    }
    return BSContainer::Continue;
}

// @f4 0x14131f1e0  game/script/BGSGameScriptObjectBindPolicy.cpp:1597
namespace ns_GameScript_ObjectBindPolicy_ResolveObjectListFunctor_operator_call {
namespace BSScript { class Object; class BoundScript; }
struct BSTSmartPointerIntrusiveRefCount;

namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{
    struct MergedBoundScript
    {
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spChildScript;
        BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount> spParentScript;
        bool IsValid() const { return spChildScript.pObject || spParentScript.pObject; }
    };
}

namespace GameScript
{
    class ObjectBindPolicy
    {
    public:
        typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
        typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> ScriptPtr;

        struct QueuedObject
        {
            ObjectPtr spObject;         // 0x00
            BSScript::MergedBoundScript kScript;   // 0x08
        };

        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5();
        virtual void Slot6();
        virtual void Slot7();
        virtual void Slot8();
        virtual void Slot9();
        virtual void Slot10();
        virtual void Slot11();
        virtual void ResolveProperties(unsigned __int64 akHandle, const ObjectPtr& aspObject, const BSScript::MergedBoundScript& akScript, bool abFlag);

        class ResolveObjectListFunctor;
    };
}

template <class T>
class BSTSmallSharedArray
{
public:
    T* GetData() { return uiSize > 1 ? pExternalStorage : reinterpret_cast<T*>(InternalStorage); }

    uint32_t uiSize;    // 0x00
    union
    {
        T* pExternalStorage;            // 0x08
        unsigned char InternalStorage[24];
    };
};

class GameScript::ObjectBindPolicy::ResolveObjectListFunctor
{
public:
    BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList);

    ObjectBindPolicy& rObjBindPolicy;
};

// src: PC_PDB_2019 0x14131f1e0
BSContainer::ForEachResult GameScript::ObjectBindPolicy::ResolveObjectListFunctor::operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<QueuedObject>& akList)
{
    ObjectBindPolicy& policy = rObjBindPolicy;
    QueuedObject* data = const_cast<BSTSmallSharedArray<QueuedObject>&>(akList).GetData();
    for (uint32_t i = 0; i < akList.uiSize; ++i)
    {
        const QueuedObject& obj = data[i];
        if (obj.spObject.pObject && obj.kScript.IsValid())
            policy.ResolveProperties(akHandle, obj.spObject, obj.kScript, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveObjectListFunctor_operator_call

// @f4 0x14131f280  game/script/BGSGameScriptObjectBindPolicy.cpp:1607
namespace ns_GameScript_ObjectBindPolicy_InitQueuedObjects_operator_call {
struct Target;
void GameScript_ObjectBindPolicy_InitScripts(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int GameScript_ObjectBindPolicy_InitQueuedObjects_operator_call(Target** slot)
{
    GameScript_ObjectBindPolicy_InitScripts(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_ObjectBindPolicy_InitQueuedObjects_operator_call

// @f4 0x14131f2a0  game/script/BGSGameScriptObjectBindPolicy.cpp:1617
namespace ns_GameScript_ObjectBindPolicy_ClearQueuedObjects_operator_call {
struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject {
    uint32_t uiSize;
    uint32_t unk04;
    union {
        uint64_t raw;
        void* pointer;
    } payload;
    uint64_t unk30;
    uint64_t unk38;
};

extern "C" void GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(void* dest, void* source);
extern "C" void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject* value);
extern "C" void GameScript_ObjectBindPolicy_QueuedObject_dtor(void* dest);

void GameScript_ObjectBindPolicy_ClearQueuedObjects_operator_call(void* unused1, void* akHandle, BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject* arValue)
{
    BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject toClear;
    toClear.uiSize = arValue->uiSize;
    if (arValue->uiSize == 1)
        GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(&toClear.payload, &arValue->payload);
    else
        toClear.payload.raw = arValue->payload.raw;
    BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(&toClear);
    if (toClear.uiSize == 1)
        GameScript_ObjectBindPolicy_QueuedObject_dtor(&toClear.payload);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ClearQueuedObjects_operator_call

// @f4 0x141320610  game/script/BGSGameScriptObjectBindPolicy.cpp:279
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call {
struct DiagnosticText
{
    void* pData;
};

struct ScriptDiagnosticRecord
{
    void* hCObjHandle;
    void* pObjType;
    void* rVM;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* __this;
    const char** asElementErrorName;
    void* asPropName;
};

extern void BSFixedString_ctor(DiagnosticText* text);
extern const char* BSFixedString_QString(const void* text);
extern void BSFixedString_dtor(DiagnosticText* text);
extern void BSFixedString_operator_shl(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be bound because an array could not be created".
void FormatScriptArrayCreationBindingError(ScriptDiagnosticContext* context, void* arsError)
{
    DiagnosticText attachedName;
    BSFixedString_ctor(&attachedName);
    void* object = context->__this->rVM;
    void* service = &reinterpret_cast<BSScript::IVirtualMachine*>(object)->GetObjectHandlePolicy();
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->__this->hCObjHandle, &attachedName);
    const char* attached = BSFixedString_QString(&attachedName);
    const char* script = BSFixedString_QString(
        static_cast<char*>(context->__this->pObjType) + 0x10);
    const char* member = BSFixedString_QString(context->asPropName);
    char smsg[512];
    FormatTextBuffer(smsg, 512,
        "%s %s on script %s attached to %s cannot be bound because an array could not be created",
        *context->asElementErrorName, member, script, attached);
    BSFixedString_operator_shl(arsError, smsg);
    BSFixedString_dtor(&attachedName);
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call

// @f4 0x141320710  game/script/BGSGameScriptObjectBindPolicy.cpp:333
namespace ns_BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();
    const char* pData;
};

struct Name
{
    const char* pData;
};
typedef Name Name_BSFixedString_dtor;
Name_BSFixedString_dtor* BSFixedString_ctor(Name_BSFixedString_dtor* self) throw();
void BSFixedString_dtor(Name_BSFixedString_dtor* self) throw();
const char* BSFixedString_QString(const void* name) throw();

struct Key;

class IObjectHandlePolicy
{
public:
    virtual void r0() throw();
    virtual void HandleIsType() throw();
    virtual void GetHandleType() throw();
    virtual void IsHandleLoaded() throw();
    virtual void IsHandleObjectAvailable() throw();
    virtual void ShouldAttemptToCleanHandle() throw();
    virtual void EmptyHandle() throw();
    virtual void GetHandleForObject() throw();
    virtual void HasParent() throw();
    virtual void GetParentHandle() throw();
    virtual void GetHandleScriptsMovedFrom() throw();
    virtual void GetSaveRemappedHandle() throw();
    virtual void GetObjectForHandle() throw();
    virtual void PersistHandle() throw();
    virtual void ReleaseHandle() throw();
    virtual void ConvertHandleToString(Key* key, Name_BSFixedString_dtor* out) throw();
};

class IVirtualMachine
{
public:
    virtual void p0() throw();
    virtual void SetLoader() throw();
    virtual void SetLinkedCallback() throw();
    virtual void Update() throw();
    virtual void UpdateTasklets() throw();
    virtual void SetOverstressed() throw();
    virtual void IsCompletelyFrozen() throw();
    virtual void RegisterObjectType() throw();
    virtual void p8() throw();
    virtual void p9() throw();
    virtual void p10() throw();
    virtual void p11() throw();
    virtual void GetTypeIDForScriptObject() throw();
    virtual void GetScriptObjectsWithATypeID() throw();
    virtual void GetParentNativeType() throw();
    virtual void TypeIsValid() throw();
    virtual void ReloadType() throw();
    virtual void TasksToJobs() throw();
    virtual void CalculateFullReloadList() throw();
    virtual void GetScriptStructType() throw();
    virtual void GetScriptStructTypeNoLoad() throw();
    virtual void GetChildStructTypes() throw();
    virtual void p22() throw();
    virtual void p23() throw();
    virtual void CreateStruct() throw();
    virtual void p25() throw();
    virtual void p26() throw();
    virtual void BindNativeMethod() throw();
    virtual void p28() throw();
    virtual void p29() throw();
    virtual void ForEachBoundObject() throw();
    virtual void FindBoundObject() throw();
    virtual void MoveBoundObjects() throw();
    virtual void ResetAllBoundObjects() throw();
    virtual void CastObject() throw();
    virtual void SetPropertyValue() throw();
    virtual void GetPropertyValue() throw();
    virtual void p37() throw();
    virtual void p38() throw();
    virtual void HandleImplementsEvent() throw();
    virtual void AddEventRelay() throw();
    virtual void RemoveEventRelay() throw();
    virtual void RemoveAllEventRelays() throw();
    virtual void SendEvent() throw();
    virtual void DispatchStaticCall() throw();
    virtual void p45() throw();
    virtual void p46() throw();
    virtual void DispatchUnboundMethodCall() throw();
    virtual void IsWaitingOnLatent() throw();
    virtual void ReturnFromLatent() throw();
    virtual void GetErrorLogger() throw();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy() throw();
};


struct Entry
{
    Key* hCObjHandle;
    char* pObjType;
    IVirtualMachine* rVM;
};

struct Owner
{
    Entry* __this;     // 0x00
    void** asElementErrorName;               // 0x08
    void* asPropName;                 // 0x10

    void BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(BSFixedString* out);
};

void Owner::BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(BSFixedString* arsError)
{
    Name_BSFixedString_dtor sobjAttachedToString;
    BSFixedString_ctor(&sobjAttachedToString);
    IObjectHandlePolicy* resolver = __this->rVM->GetObjectHandlePolicy();
    resolver->ConvertHandleToString(__this->hCObjHandle, &sobjAttachedToString);
    const char* a = BSFixedString_QString(&sobjAttachedToString);
    const char* b = BSFixedString_QString(__this->pObjType + 0x10);
    const char* c = BSFixedString_QString(asPropName);
    char smsg[0x200];
    FormatTextBuffer(smsg, 0x200, "%s %s on script %s attached to %s cannot be bound because var type property values are unsupported in plugins", *asElementErrorName, c, b, a);
    *arsError = smsg;
    BSFixedString_dtor(&sobjAttachedToString);
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call

// @f4 0x141320820  game/script/BGSGameScriptObjectBindPolicy.cpp:378
namespace ns_BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call {
void BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint64_t string4;
  uint8_t auStackX_8 [8];
  uint8_t smsg [512];

  BSFixedString_ctor((uint64_t)(auStackX_8));
  reinterpret_cast<BSScript::IObjectHandlePolicy*>(*self)->ConvertHandleToString((uint64_t)(*(uint64_t *)self[1]), *reinterpret_cast<BSFixedString*>(auStackX_8));
  string = BSFixedString_QString((uint64_t)(self[4]));
  string2 = BSFixedString_QString((uint64_t)(auStackX_8));
  string3 = BSFixedString_QString((uint64_t)(*(int64_t *)(self[1] + 8) + 0x10));
  string4 = BSFixedString_QString((uint64_t)(self[3]));
  BSsprintf_char_uint64((uint64_t)(smsg),(uint64_t)(0x200),(uint64_t)("%s %s on script %s attached to %s cannot be bound because an object of type %s could not be created"),(uint64_t)(*(uint64_t *)self[2]),(uint64_t)(string4),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(smsg));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  return;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call

// @f4 0x141320940  game/script/BGSGameScriptObjectBindPolicy.cpp:395
namespace ns_BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call {
void BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call(uint64_t *self,uint64_t arsError)

{
  uint64_t string;
  uint64_t string2;
  uint64_t string3;
  uint64_t string4;
  uint8_t auStackX_8 [8];
  uint8_t sobjToBindString [8];
  uint8_t smsg [512];

  BSFixedString_ctor((uint64_t)(sobjToBindString));
  reinterpret_cast<BSScript::IObjectHandlePolicy*>(*self)->ConvertHandleToString((uint64_t)(*(uint64_t *)self[1]), *reinterpret_cast<BSFixedString*>(sobjToBindString));
  BSFixedString_ctor((uint64_t)(auStackX_8));
  reinterpret_cast<BSScript::IObjectHandlePolicy*>(*self)->ConvertHandleToString((uint64_t)(*(uint64_t *)self[2]), *reinterpret_cast<BSFixedString*>(auStackX_8));
  string = BSFixedString_QString((uint64_t)(sobjToBindString));
  string2 = BSFixedString_QString((uint64_t)(auStackX_8));
  string3 = BSFixedString_QString((uint64_t)(*(int64_t *)(self[2] + 8) + 0x10));
  string4 = BSFixedString_QString((uint64_t)(self[4]));
  BSsprintf_char_uint64((uint64_t)(smsg),(uint64_t)(0x200),(uint64_t)("%s %s on script %s attached to %s cannot be bound because %s is not the right type"),(uint64_t)(*(uint64_t *)self[3]),(uint64_t)(string4),(uint64_t)(string3),(uint64_t)(string2),(uint64_t)(string));
  BSFixedString_operator_shl((uint64_t)(arsError),(uint64_t)(smsg));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  BSFixedString_dtor((uint64_t)(sobjToBindString));
  return;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call

// @f4 0x141320a90  game/script/BGSGameScriptObjectBindPolicy.cpp:435
namespace ns_BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call {
class ConvertPropertyFunctor;
class Struct;
struct BSTSmartPointer_BSScript_Struct { Struct* pPtr; };   // the members used here
struct lambda_6431ab12   // the members used here
{
    layout::BSTSmartPointer_StructTypeInfo* pstructType;   // 0x00
    bool* bretVal;   // 0x08
    ConvertPropertyFunctor* __this;   // 0x10
    const BSFixedString* asPropName;   // 0x18
    BSTSmartPointer_BSScript_Struct* pnewStruct;   // 0x20
    const char** asElementErrorName;   // 0x28
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable[];
unsigned char GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar(__int64, __int64, __int64, __int64, __int64, __int64);
int BSScript_StructTypeInfo_GetVariableIndex(__int64);
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_Variable_Cleanup(__int64);
void BSScript_Variable_Assign(__int64, __int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_StructTypeInfo_GetVariable(__int64, __int64, __int64, unsigned char);

static __forceinline void postError(void* obj, void* err)
{
    ((BSScript::IVirtualMachine *)obj)->PostCachedErrorToLogger(*(const BSScript::ICachedErrorMessage *)err, (BSScript::ErrorLogger::Severity)1);
}

int BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(lambda_6431ab12* self, __int64 asElementName, __int64 aElementValue)
{
    struct { __int64 q[8]; } elementVar;
    layout::BSTSmartPointer_StructTypeInfo* v1006;
    lambda_6431ab12* v1007;
    __int64 v1008;
    layout::BSScript_StructTypeInfo* v1009;
    __int64 v1010;
    unsigned int variableIndex;
    __int64 v1024;
    __int64 v1025;
    layout::BSTSmartPointer_StructTypeInfo* v1026;
    __int64 v1027;
    unsigned char v1028;
    layout::BSScript_StructTypeInfo* v1029;
    __int64 v1030;
    const BSFixedString* v1044;
    ConvertPropertyFunctor* v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    unsigned char convertSimpleValueToVar;
    __int64 v1063;
    __int64 v1064;
    BSTSmartPointer_BSScript_Struct* v1065;
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1083;
    __int64 v1097;
    __int64 v1098;
    const BSFixedString* v1099;
    layout::BSTSmartPointer_StructTypeInfo* v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1117;
    __int64 v1118;
    __int64 v1119;
    __int64 v1150;
    __int64 v1164;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    __int64 v1181;
    unsigned int v1182;
    unsigned int v1183;
    __int64 v_lh0;
    __int64 v_l24;
    __int64 v_w_rsp;
    v1006 = self->pstructType;
    v1007 = self;
    v1008 = (__int64)((__int64)(aElementValue));
    v1009 = v1006->pPtr;
    v1010 = (__int64)((__int64)(asElementName));
    variableIndex = (int)BSScript_StructTypeInfo_GetVariableIndex((__int64)(v1009));
    v1024 = (unsigned int)((unsigned int)0);
    v1025 = (unsigned int)(variableIndex);
    if (variableIndex != (unsigned int)(-1)) {
        v1026 = v1007->pstructType;
        v1027 = (__int64)((__int64)&v_lh0);
        v1028 = (unsigned char)((unsigned char)1);
        v1029 = v1026->pPtr;
        v1030 = (__int64)(v1010);
        BSScript_StructTypeInfo_GetVariable((__int64)(v1029), (__int64)(v1027), (__int64)(v1030), (unsigned char)(v1028));
        v1044 = v1007->asPropName;
        v1045 = v1007->__this;
        v1046 = (__int64)((__int64)&elementVar);
        *(__int64*)((char*)((__int64)&elementVar)) = (__int64)(v1024);
        v1047 = (__int64)((__int64)&v_lh0);
        v1048 = (__int64)"Struct variable of property";
        v1049 = (__int64)(v1008);
        *(int*)((char*)((__int64)&elementVar)) = (int)((unsigned int)(v1024));
        *(__int64*)((char*)((__int64)&elementVar) + 8) = (__int64)(v1024);
        convertSimpleValueToVar = (unsigned char)GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar((__int64)(v1045), (__int64)(v1049), (__int64)(v1047), (__int64)(v1044), (__int64)(v1048), (__int64)(v1046));
        v1063 = (__int64)(v1007->bretVal);
        *(unsigned char*)((char*)(v1063)) = (unsigned char)(convertSimpleValueToVar);
        v1064 = (__int64)(v1007->bretVal);
        if ((unsigned char)*(unsigned char*)((char*)(v1064)) != (unsigned char)(v1024)) {
            v1065 = v1007->pnewStruct;
            v1066 = (__int64)(v1025 + (__int64)2);
            v1067 = (__int64)((__int64)&elementVar);
            v1068 = (__int64)(v1066 << (unsigned char)4);
            v1069 = (__int64)(v1068 + (__int64)v1065->pPtr);
            BSScript_Variable_Assign((__int64)(v1069), (__int64)&elementVar);
        }
        v1083 = (__int64)((__int64)&elementVar);
        BSScript_Variable_Cleanup((__int64)(v1083));
    } else {
        v1097 = (__int64)(v1007->asElementErrorName);
        v1098 = (__int64)(reinterpret_cast<__int64>(v1007) + (__int64)16);
        *(__int64*)((char*)((__int64)&elementVar) + 48) = (__int64)(v1010);
        *(__int64*)((char*)((__int64)&elementVar) + 32) = (__int64)(v1097);
        v1099 = v1007->asPropName;
        *(__int64*)((char*)((__int64)&elementVar) + 24) = (__int64)(v1098);
        *(__int64*)((char*)((__int64)&elementVar) + 40) = (__int64)(v1099);
        v1100 = v1007->pstructType;
        *(__int64*)((char*)((__int64)&elementVar) + 56) = (__int64)(v1100);
        v1101 = (__int64)(*(__int64*)((char*)(v1098)));
        v1102 = (__int64)((__int64)&elementVar);
        v1103 = (__int64)(*(__int64*)((char*)(v1101) + 16));
        BSScript_ICachedErrorMessage_ctor((__int64)(v1102));
        v1117 = (__int64)((__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable);
        *(__int64*)((char*)((__int64)&elementVar)) = (__int64)(v1117);
        v1118 = (__int64)((__int64)&elementVar + (__int64)24);
        v1119 = (__int64)((__int64)&elementVar + (__int64)16);
        *(__int64*)((char*)((__int64)&elementVar) + 8) = (__int64)(v1118);
        BSFixedString_ctor((__int64)(v1119));
        postError((void*)v1103, (void*)&elementVar);
        v1150 = (__int64)((__int64)&elementVar + (__int64)16);
        BSFixedString_dtor((__int64)(v1150));
        v1164 = (__int64)((__int64)&elementVar);
        BSScript_ICachedErrorMessage_dtor((__int64)(v1164));
    }
    v1178 = (__int64)(v1007->bretVal);
    v1179 = (__int64)((__int64)&v_l24);
    v1180 = (__int64)(*(__int64*)((char*)(v1179) + 40));
    v1181 = (__int64)(*(__int64*)((char*)(v1179) + 48));
    v1182 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1178)) != (unsigned char)(v1024));
    v1183 = (unsigned int)(v1182);
    v_w_rsp = (__int64)(v1179);
    return (int)((int)(v1183));
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call

// @f4 0x141320d40  game/script/BGSGameScriptObjectBindPolicy.cpp:496
namespace ns_BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call {
struct DiagnosticText
{
    void* pData;
};

struct ScriptDiagnosticRecord
{
    void* hCObjHandle;
    void* pObjType;
    void* rVM;
};

struct ScriptDiagnosticContext
{
    ScriptDiagnosticRecord* __this;
    const char** asElementErrorName;
    void* asPropName;
};

extern void BSFixedString_ctor(DiagnosticText* text);
extern const char* BSFixedString_QString(const void* text);
extern void BSFixedString_dtor(DiagnosticText* text);
extern void BSFixedString_operator_shl(void* output, const char* text);
extern int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

// src: STRING "cannot be initialized because the value is the incorrect type".
void FormatScriptInitializationTypeError(ScriptDiagnosticContext* context, void* arsError)
{
    DiagnosticText attachedName;
    BSFixedString_ctor(&attachedName);
    typedef void* (*GetDescriptionService)(void*);
    void* object = context->__this->rVM;
    void* service = ((GetDescriptionService)(*static_cast<void***>(object))[51])(object);
    typedef void (*DescribeValue)(void*, void*, DiagnosticText*);
    ((DescribeValue)(*static_cast<void***>(service))[15])(
        service, context->__this->hCObjHandle, &attachedName);
    const char* attached = BSFixedString_QString(&attachedName);
    const char* script = BSFixedString_QString(
        static_cast<char*>(context->__this->pObjType) + 0x10);
    const char* member = BSFixedString_QString(context->asPropName);
    char smsg[512];
    FormatTextBuffer(smsg, 512,
        "%s %s on script %s attached to %s cannot be initialized because the value is the incorrect type",
        *context->asElementErrorName, member, script, attached);
    BSFixedString_operator_shl(arsError, smsg);
    BSFixedString_dtor(&attachedName);
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call

// @f4 0x141320f70  game/script/BGSGameScriptObjectBindPolicy.cpp:545
namespace ns_GameScript_GetScriptedNPCBase {
struct TESForm;

// A form component that holds other forms by slot.
struct SlotComponent {
    bool TESActorBaseData_GetTemplateUseFlag(uint32_t slot);
    TESForm* TESActorBaseData_GetTemplateForm(uint32_t slot);
};

struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    SlotComponent slots;
};

// Follows slot 9 from form to form for as long as it leads to another form of type 0x2D; returns the last one.
TESForm* GameScript_GetScriptedNPCBase(TESForm* apNPC)
{
    TESForm* result = apNPC;
    for (TESForm* current = apNPC; current;) {
        SlotComponent* slots = &current->slots;
        current = slots->TESActorBaseData_GetTemplateUseFlag(TESActorBaseData::TU_SCRIPT) ? slots->TESActorBaseData_GetTemplateForm(TESActorBaseData::TU_SCRIPT) : 0;
        if (current && current->cFormType == 0x2D) {
            result = current;
        } else {
            current = 0;
        }
    }
    return result;
}
}   // namespace ns_GameScript_GetScriptedNPCBase

// @f4 0x141321100  game/script/BGSGameScriptObjectBindPolicy.cpp:1125
namespace ns_BGSGameScriptObjectBindPolicy_lambda_a06d8d10_operator_call {
char* BSScript_MergedBoundScript_GetType(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptObjectBindPolicy_lambda_a06d8d10_operator_call(char* self, char* akCurObj)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    char* result2 = BSScript_MergedBoundScript_GetType(value1);
    char* result3 = BSScript_MergedBoundScript_GetType((akCurObj + 0x8));
    char* value4 = *reinterpret_cast<char**>(result2);
    char* value5 = *reinterpret_cast<char**>(result3);
    char* value6 = *reinterpret_cast<char**>(self);
    bool value7 = value5 == value4;
    *value6 = value7;
    char* value8 = *reinterpret_cast<char**>(self);
    uint8_t value9 = *value8;
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_a06d8d10_operator_call

// @f4 0x141321170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    unsigned char stateBeforePriorityQueue[0x200];

    ResourcePriorityQueue* PriorityQueue()
    {
        return reinterpret_cast<ResourcePriorityQueue*>(stateBeforePriorityQueue + sizeof(stateBeforePriorityQueue));
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call(Resource* const& aHandle) const
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->PriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_25004a50_operator_call

// @f4 0x1413211f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptObjectBindPolicy_lambda_8ba19924_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptObjectBindPolicy_lambda_8ba19924_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_8ba19924_operator_call

// @f4 0x141321280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptObjectBindPolicy_lambda_ffcece57_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_operator_call

// @f4 0x1413212d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptObjectBindPolicy_lambda_ffcece57_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ffcece57_helper_func_cdecl

// @f4 0x141321350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptObjectBindPolicy_lambda_17ebe91c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_operator_call

// @f4 0x141321370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptObjectBindPolicy_lambda_17ebe91c_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_17ebe91c_helper_func_cdecl

// @f4 0x1413213c0  bscore/bstsmallsharedarray.h:386
namespace ns_BSTSmallSharedArray_Add_GameScript {
// One pending object bind: the script object plus its bound script info.  // src: PDB 1.10.155
struct MergedBoundScript
{
    char pad[16];
};

// A queued object bind.  // src: PDB 1.10.155
struct QueuedObject
{
    void* kCreatedObject;           // src: PDB 1.10.155
    MergedBoundScript kBoundInfo;   // src: PDB 1.10.155
};

// Small array that keeps one element inline and moves to the heap from two on.  // src: PDB 1.10.155
struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject
{
    unsigned int uiSize;   // src: PDB 1.10.155
    union
    {
        QueuedObject* pExternalStorage;   // src: PDB 1.10.155
        QueuedObject local;
    };
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(void* pItem, const void* arItemInitializer1, const void* arItemInitializer2);
void* MemoryManager_Allocate(void* aBuffer, size_t uiSize, void* pArg, unsigned char aFlag);
void MemoryManager_Deallocate(void* aBuffer, void* pBlock, unsigned char aFlag);
void MemoryManager_UpdateInitState(void* aBuffer, void* pState);

// Appends one element, growing the storage when a second element arrives.
// QueuedObjectArray::Add  // src: PDB 1.10.155
void BSTSmallSharedArray_Add_GameScript(BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject* array, const void* arItemInitializer1, const void* arItemInitializer2)
{
    unsigned int uiSize = array->uiSize;
    if (uiSize == 0)
    {
        QueuedObject* pLocal = &array->local;
        if (pLocal != nullptr)
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(pLocal, arItemInitializer1, arItemInitializer2);
        array->uiSize = 1;
        return;
    }

    size_t uiNewSize = uiSize + 1;
    array->uiSize = (unsigned int)uiNewSize;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    size_t uiByteSize = uiNewSize * sizeof(QueuedObject);
    QueuedObject* pnewArray = (QueuedObject*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiByteSize, nullptr, false);
    if (uiSize == 1)
    {
        memcpy_s(pnewArray, uiByteSize, &array->local, sizeof(QueuedObject));
    }
    else
    {
        memcpy_s(pnewArray, uiByteSize, array->pExternalStorage, (size_t)uiSize * sizeof(QueuedObject));
        QueuedObject* pExternalStorage = array->pExternalStorage;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pExternalStorage, false);
    }

    QueuedObject* pItem = &pnewArray[uiSize];
    if (pItem != nullptr)
        GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(pItem, arItemInitializer1, arItemInitializer2);
    array->pExternalStorage = pnewArray;
}
}   // namespace ns_BSTSmallSharedArray_Add_GameScript

// @f4 0x141321510  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy {
// src: PC_PDB_2019 0x141321510

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject {
    unsigned char pad[8];
    ~QueuedObject();
};
}
}

typedef GameScript::ObjectBindPolicy::QueuedObject QueuedObject;

template <class T>
class BSTSmallSharedArray {
public:
    unsigned int m_count;
    unsigned char _pad0[4];
    T m_elem;
    unsigned char _pad1[0x10];

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& other);
};

static inline void releaseValue(BSTSmallSharedArray<QueuedObject>* p)
{
    if (p->m_count == 1)
        p->m_elem.~QueuedObject();
}

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage { K key; V value; };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor {
        mapped_type* m_pDest;
        bool operator()(const entry_type& e) {
            *m_pDest = e.value;
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
        bool bRemoved = false;
        if (apTable) {
            entry_type* pentry = &apTable[auiHashValue & (uiSize - 1)];
            if (pentry->pNext) {
                entry_type* pprev = 0;
                do {
                    if (pentry->key == arKey && arFunctor(*pentry)) {
                        bRemoved = true;
                        entry_type* pfree = pentry->pNext;
                        if (pfree == pTerminator) {
                            if (pprev)
                                pprev->pNext = pTerminator;
                            pentry->pNext = 0;
                            releaseValue(&pentry->value);
                        } else {
                            pentry->pNext = 0;
                            releaseValue(&pentry->value);
                            memcpy_s(pentry, sizeof(entry_type), pfree, sizeof(entry_type));
                            pfree->pNext = 0;
                        }
                        ++uiFree;
                    } else {
                        pprev = pentry;
                        pentry = pentry->pNext;
                    }
                } while (!bRemoved && pentry != pTerminator);
            }
        }
        return bRemoved;
    }
};

typedef BSTScatterTableTraits<
    unsigned __int64,
    BSTSmallSharedArray<QueuedObject>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
    8
> ObjectBindTraits;

typedef BSTScatterTableKernel<ObjectBindTraits> ObjectBindKernel;

template bool ObjectBindKernel::ConditionalRemoveAt<ObjectBindKernel::AlwaysMatchExtractValueFunctor>(
    BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    unsigned __int64 const&,
    ObjectBindKernel::AlwaysMatchExtractValueFunctor&
);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy

// @f4 0x141321670  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_uint64_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex,
    const ArrayEqualFunctor<unsigned __int64,unsigned __int64>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1413216c0  bscore/bstarrayalg.h:220
namespace ns_Find_unsigned_int64_BSTArrayHeapAllocator_unsigned_int64 {
struct BSTArray_unsigned___int64 {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_unsigned_int64_BSTArrayHeapAllocator_unsigned_int64(BSTArray_unsigned___int64* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_unsigned_int64_BSTArrayHeapAllocator_unsigned_int64

// @f4 0x141321710  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_SimpleValue {
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

struct SimpleValue { uint64_t a; uint64_t b; uint64_t c; };

// the lambda declared in BGSGameScriptObjectBindPolicy.cpp; its operator() is BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call
struct Functor
{
    BSContainer::ForEachResult BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call(SimpleValue& value) const;
};

class ScrapHeap;
struct BSScrapArrayAllocator
{
    ScrapHeap* allocator;                 // 0x00
    SimpleValue* data;     // 0x08
    uint32_t capacity;               // 0x10
};

struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    SimpleValue* begin() { return size == 0 ? 0 : data; }
    SimpleValue* end() { return size == 0 ? 0 : data + size; }
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// src: PC_PDB_2019 0x141321710
BSContainer::ForEachResult Array::ForEach(const Functor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (SimpleValue* it = begin(), *last = end(); it != last; ++it)
    {
        result = functor.BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_SimpleValue

// @f4 0x141321790  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_lambda_a06d8d10 {
struct QueuedObject
{
    char pad00[8];
    uint64_t key;               // 0x08
    char pad10[8];
};

struct Pad
{
    uint64_t value;
};

struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject
{
    uint32_t uiSize;              // 0x00
    char pad04[4];
    QueuedObject* external;   // 0x08 (inline storage starts here when size <= 1)

    QueuedObject* data() { return uiSize > 1 ? external : (QueuedObject*)&external; }

    int BSTSmallSharedArray_ForEach_lambda_a06d8d10(void* visitor);
};

struct Visitor
{
    bool* out;                  // 0x00
    void* key;                  // 0x08
};

uint64_t* BSScript_MergedBoundScript_GetType(void* p) throw();

int BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject::BSTSmallSharedArray_ForEach_lambda_a06d8d10(void* arFunctor)
{
    Visitor* visitor = (Visitor*)arFunctor;
    QueuedObject* base = data();
    int result = 1;
    for (uint32_t uiindex = 0; uiindex < uiSize && result == 1; ++uiindex)
    {
        uint64_t* wanted = BSScript_MergedBoundScript_GetType(visitor->key);
        uint64_t* actual = BSScript_MergedBoundScript_GetType(&base[uiindex].key);
        *visitor->out = *actual == *wanted;
        result = *visitor->out == 0;
    }
    return result;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_lambda_a06d8d10

// @f4 0x141321870  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_uint64 {
class Node;

extern "C" void GameScript_ObjectBindPolicy_InitScripts(void* object, Node* element);

class NodeArray
{
public:
    uint32_t BSTArray_ForEach_uint64(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach_uint64(NodeArray* functor)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        GameScript_ObjectBindPolicy_InitScripts(*(void**)functor, *current);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_uint64

// @f4 0x1413218d0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_GameScript {
namespace GameScript {
struct ObjectBindPolicy { void InitScripts(uint64_t a_uiKey); };
struct InitQueuedObjects {
    ObjectBindPolicy& rObjBindPolicy;
    void operator()(uint64_t key) const { rObjBindPolicy.InitScripts(key); }
};
}

struct BSTScatterTableEntry { uint64_t Item; uint64_t pNext; };
struct BSTSetBase {
    char pad00[0xc];
    uint32_t uiSize;
    char pad10[0x18];
    BSTScatterTableEntry* pTable;
};

// src: PC_PDB_2019 0x1413218d0
void BSTSetBase_ForEach_GameScript(BSTSetBase const* _this, GameScript::InitQueuedObjects& arFunctor)
{
    BSTScatterTableEntry* p = 0;
    BSTScatterTableEntry* end1 = 0;
    if (_this->pTable) {
        p = _this->pTable;
        end1 = _this->pTable + _this->uiSize;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->pNext != 0) { done = true; break; }
            ++p;
        } while (!done);
    }
    BSTScatterTableEntry* end2 = _this->pTable ? _this->pTable + _this->uiSize : 0;
    if (p != end2) {
        do {
            arFunctor(p->Item);
            do { ++p; } while (p < end1 && p->pNext == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTSetBase_ForEach_GameScript

// @f4 0x141321970  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RemoveDiskLoadedAliasFunctor {
struct BGSBaseAlias;
struct ObjectBindPolicy;

struct IObjectHandlePolicy {
    virtual void VFunc00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(ObjectBindPolicy* apPolicy, uint64_t auiHandle);

struct RemoveDiskLoadedAliasFunctor {
    ObjectBindPolicy* rkBindPolicy;
    IObjectHandlePolicy* rkHandlePolicy;
};

struct AliasArray {
    BGSBaseAlias** pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;

    BGSBaseAlias** begin() const {
        return uiSize == 0 ? 0 : pData;
    }

    BGSBaseAlias** end() const {
        return uiSize == 0 ? 0 : pData + uiSize;
    }

    int32_t BSTArray_ForEach_RemoveDiskLoadedAliasFunctor(RemoveDiskLoadedAliasFunctor& arFunctor);
};

int32_t AliasArray::BSTArray_ForEach_RemoveDiskLoadedAliasFunctor(RemoveDiskLoadedAliasFunctor& functor) {
    BGSBaseAlias** pCur = begin();
    BGSBaseAlias** pEnd = end();
    for (; pCur != pEnd; ++pCur) {
        BGSBaseAlias* pAlias = *pCur;
        if (pAlias) {
            uint64_t uiHandle = functor.rkHandlePolicy->GetHandleForObject(0xa0, pAlias);
            BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(functor.rkBindPolicy, uiHandle);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_RemoveDiskLoadedAliasFunctor

// @f4 0x1413219f0  bscore/bstsmallsharedarray.h:201
namespace ns_BSTSmallSharedArray_ForEach_ResolveQueuedObjectFunctor {
struct QueuedObject {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject {
    uint32_t uiSize;
    uint8_t unk04[4];
    union {
        QueuedObject* items;
        QueuedObject inlineItem;
    };
};

struct ObjectBindPolicy {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void ResolveProperties(void* context, QueuedObject* item, void** values, bool flag) = 0;
};

struct ResolveQueuedObjectFunctor {
    void* kHandle;
    ObjectBindPolicy* rObjBindPolicy;
};

// src: PC_PDB_2019 0x1413219f0
int BSTSmallSharedArray_ForEach_ResolveQueuedObjectFunctor(BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject* list, ResolveQueuedObjectFunctor* arFunctor)
{
    uint32_t count = list->uiSize;
    QueuedObject* items;
    if (count > 1)
        items = list->items;
    else
        items = &list->inlineItem;

    for (uint32_t uiindex = 0; uiindex < list->uiSize; ++uiindex) {
        QueuedObject* item = &items[uiindex];
        if (item->unk00 != 0) {
            void** values = &item->unk08;
            if (values[0] != 0 || values[1] != 0)
                arFunctor->rObjBindPolicy->ResolveProperties(arFunctor->kHandle, item, values, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSmallSharedArray_ForEach_ResolveQueuedObjectFunctor

// @f4 0x141321aa0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6431ab12 {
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
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        BSFixedString Key;
        BSScript::BoundScript::SimpleValue Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_6431ab121f50d37dcf41edb9deea62fc_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_6431ab12(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_6431ab121f50d37dcf41edb9deea62fc_: the work done on each property (its type has no name in C++).
struct Work6431ab12 {
    // _lambda_6431ab121f50d37dcf41edb9deea62fc_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return BGSGameScriptObjectBindPolicy_lambda_6431ab12_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_6431ab12<Work6431ab12>(Work6431ab12& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6431ab12

// @f4 0x141321b40  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_InitQueuedObjects {
extern void GameScript_ObjectBindPolicy_InitScripts(void* apPolicy, uint64_t auiHandle);

namespace {

struct ScatterEntry {
    uint64_t Item;
    ScatterEntry* pNext;
};

struct ScatterIterator {
    ScatterEntry* pCurrent;
    ScatterEntry* pEnd;

    ScatterIterator() : pCurrent(0), pEnd(0) {}

    void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
        pCurrent = apFirst;
        pEnd = apLast;
        bool bFound = false;
        while (!bFound && pCurrent < pEnd) {
            if (pCurrent->pNext) {
                bFound = true;
            } else {
                ++pCurrent;
            }
        }
    }

    void Advance() {
        do {
            ++pCurrent;
        } while (pCurrent < pEnd && pCurrent->pNext == 0);
    }
};

struct InitQueuedObjectsFunctor {
    void* rObjBindPolicy;

    void operator()(uint64_t auiHandle) const {
        GameScript_ObjectBindPolicy_InitScripts(rObjBindPolicy, auiHandle);
    }
};

struct SetForEachShimFunctor {
    InitQueuedObjectsFunctor* rFunctor;
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t uiPad08[3];
    ScatterEntry* pEntries;

    ScatterIterator Begin() const {
        ScatterIterator kIter;
        if (pEntries) {
            kIter.Start(pEntries, pEntries + uiCapacity);
        }
        return kIter;
    }

    ScatterEntry* End() const {
        return pEntries ? pEntries + uiCapacity : 0;
    }
};

}  // namespace

void BSTScatterTableBase_ForEachImpl_InitQueuedObjects(const ScatterTable* apTable, SetForEachShimFunctor* aFunctor) {
    ScatterIterator kIter;
    if (apTable->pEntries) {
        kIter.Start(apTable->pEntries, apTable->pEntries + apTable->uiCapacity);
    }
    ScatterEntry* pEnd = apTable->pEntries ? apTable->pEntries + apTable->uiCapacity : 0;
    while (kIter.pCurrent != pEnd) {
        (*aFunctor->rFunctor)(kIter.pCurrent->Item);
        kIter.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_InitQueuedObjects

// @f4 0x141321be0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor {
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
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString Key;
        BSScript::BoundScript::SimpleValue Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::ConvertPropertyFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace GameScript {
namespace {
// Converts each property.  src: modding community (Buffout 4 PDB, name)
struct ConvertPropertyFunctor {
    // ConvertPropertyFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_ConvertPropertyFunctor_operator_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return GameScript_ConvertPropertyFunctor_operator_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor<GameScript::ConvertPropertyFunctor>(GameScript::ConvertPropertyFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ConvertPropertyFunctor

// @f4 0x141321c80  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_QueuedObject {
namespace BSContainer {
enum ForEachResult { Continue = 1, Stop = 0 };
}

template <class T> class BSTSmallSharedArray { public: unsigned char _pad[0x20]; };

namespace GameScript {
namespace ObjectBindPolicy {
struct QueuedObject { unsigned char _pad[8]; };
struct ResolveObjectListFunctor {
    void* rObjBindPolicy;
    BSContainer::ForEachResult operator()(unsigned __int64, BSTSmallSharedArray<QueuedObject> const&);
};
}
}

struct BSTScatterTableEntry {
    unsigned __int64 Key;                          // +0x00
    BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> Value; // +0x08 .. 0x27
    unsigned __int64 pNext;                         // +0x28
};                                                 // 0x30

struct BSTScatterTableBase {
    unsigned char _pad0[4];   // +0x00
    unsigned int  uiSize;      // +0x04
    unsigned char _pad1[0x18];// +0x08..0x1f
    BSTScatterTableEntry* pTable;     // +0x20
};

// src: PC_PDB_2019 0x141321c80
void BSTScatterTableBase_ForEachImpl_QueuedObject(BSTScatterTableBase const* _this, GameScript::ObjectBindPolicy::ResolveObjectListFunctor& aFunctor)
{
    BSTScatterTableEntry* p = 0;
    BSTScatterTableEntry* end1 = 0;
    if (_this->pTable) {
        p = _this->pTable;
        end1 = _this->pTable + _this->uiSize;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->pNext != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    BSTScatterTableEntry* end2 = _this->pTable ? _this->pTable + _this->uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (p != end2) {
        do {
            if (result != BSContainer::Continue) break;
            result = aFunctor(p->Key, p->Value);
            do { p += 1; } while (p < end1 && p->pNext == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_QueuedObject

// @f4 0x141321d30  bsscript/BSScriptBoundScript.h:302
namespace ns_BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor {
struct Visitor;

struct Elem
{
    char pad00[8];
    char payload[0x18];             // 0x08
};

int GameScript_ConvertPropertyFunctor_operator_call(Visitor* visitor, Elem* elem, void* payload);

struct List
{
    char pad00[0x10];
    uint32_t sizeBytes;               // 0x10
    char pad14[4];
    Elem elems[1];          // 0x18

    int BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor(Visitor* visitor);
};

int List::BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor(Visitor* arFunc)
{
    uint32_t uicount = sizeBytes >> 3;
    int eresult = 1;
    for (uint32_t uiprop = 0; uiprop < uicount && eresult == 1; ++uiprop)
    {
        Elem* rprop = &elems[uiprop];
        eresult = GameScript_ConvertPropertyFunctor_operator_call(arFunc, rprop, rprop->payload);
    }
    return eresult;
}
}   // namespace ns_BSScript_BoundScript_ForEachProperty_GameScript_ConvertPropertyFunctor

// @f4 0x141321da0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy {
struct BSTScatterTableEntry_BSFixedString_unsigned_int {
    void* Key;
    uint32_t Value;
    BSTScatterTableEntry_BSFixedString_unsigned_int* pNext;
};

struct BSTScatterTableKernel {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t field_08;
    BSTScatterTableEntry_BSFixedString_unsigned_int* pTerminator;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_unsigned_int* apTable, uint32_t auiHashValue, BSFixedString* aKey, uint32_t* aValue)
{
    BSTScatterTableEntry_BSFixedString_unsigned_int* found = 0;
    if (apTable) {
        BSTScatterTableEntry_BSFixedString_unsigned_int* node = &apTable[(table->uiSize - 1) & auiHashValue];
        if (node && node->pNext) {
            do {
                if (node->Key == reinterpret_cast<void*>(aKey->pData)) {
                    found = node;
                    break;
                }
                node = node->pNext;
            } while (node && node != table->pTerminator);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->Value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy

// @f4 0x141321e10  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy {
// Value stored in the table (32 bytes); assigned through its copy routine.
struct TableValue
{
    uint64_t data[4];
};

void BSTSmallSharedArray_operator_assign_GameScript(TableValue* dest, const TableValue* source);

struct BSTScatterTableEntry
{
    uint64_t    Key;    // 00
    TableValue  Value;  // 08
    BSTScatterTableEntry* pNext;   // 28
};

// Hash table with chained entries (BSTScatterTable layout).
struct BSTScatterTableKernel
{
    uint32_t    unk00;      // 00
    uint32_t    uiSize;   // 04
    uint64_t    unk08;      // 08
    BSTScatterTableEntry* pTerminator;   // 10

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t& key, TableValue& value) const;
};

// Looks up key in its hash chain and copies the value out when found.
bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, TableValue& aValue) const
{
    BSTScatterTableEntry* found = 0;
    if (apTable)
    {
        BSTScatterTableEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
        BSTSmallSharedArray_operator_assign_GameScript(&aValue, &found->Value);
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy

// @f4 0x141321e80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SimpleValue {
struct Heap;
struct BSFixedString {
    const void* pData;
    void BSFixedString_dtor();
};
struct ScatterValue {
    uint64_t content[3];
    void BSScript_BoundScript_SimpleValue_dtor();
};
struct BSTScatterTableEntry;
struct ScatterLink {
    ScatterValue Value;
    BSTScatterTableEntry* pNext;
};
struct BSTScatterTableEntry {
    BSFixedString Key;
    ScatterLink link;
};

void ScrapHeap_Deallocate(Heap*, BSTScatterTableEntry* entries);
typedef void (*EntryCleanup)(BSFixedString* key, ScatterValue* value);

struct ScatterTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    BSTScatterTableEntry* endOfChain;
    Heap* heap;
    BSTScatterTableEntry* entries;

    void BSTScatterTableBase_KillTable_SimpleValue(EntryCleanup cleanup, bool releaseStorage);
};

void ScatterTable::BSTScatterTableBase_KillTable_SimpleValue(EntryCleanup aFunctor, bool abFreeMemory)
{
    ScatterLink* link;
    BSTScatterTableEntry* pentry = entries;
    if (pentry) {
        uint32_t uisize = capacity;
        if (uisize) {
            link = &pentry->link;
            do {
                --uisize;
                if (link->pNext) {
                    aFunctor(&pentry->Key, &link->Value);
                    link->pNext = 0;
                    link->Value.BSScript_BoundScript_SimpleValue_dtor();
                    pentry->Key.BSFixedString_dtor();
                }
                ++pentry;
                link = reinterpret_cast<ScatterLink*>(
                    reinterpret_cast<char*>(link) + sizeof(BSTScatterTableEntry));
            } while (uisize);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(heap, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    freeSlotHint = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SimpleValue

// @f4 0x141321f40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Variable {
struct Variable;

// A script value. src: reasoned name
struct Variable
{
    uint64_t VarType;                 // 0x00
    uint64_t uiValue;                 // 0x08
};
void BSFixedString_dtor(void** string);
void BSScript_Variable_Cleanup(Variable*);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct BSTScatterTableEntry_BSFixedString_BSScript_Variable
{
    void* key;                      // 0x00
    Variable Value;       // 0x08
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pNext;       // 0x18
};

// src: reasoned name
struct BSTScatterTableBase
{
    uint32_t unk00;                 // 0x00
    uint32_t uiSize;                 // 0x04
    uint32_t uiFree;                 // 0x08
    uint32_t uiLastFree;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* pThreadScrapHeap;                // 0x18
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pTable;    // 0x20
};

typedef void (*EntryCallback)(BSTScatterTableEntry_BSFixedString_BSScript_Variable* entry, Variable* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_Variable(BSTScatterTableBase* map, EntryCallback aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pentry = map->pTable;
    if (pentry != 0) {
        uint32_t uisize = map->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext != 0) {
                    aFunctor(pentry, &pentry->Value);
                    pentry->pNext = 0;
                    BSScript_Variable_Cleanup((Variable*)&pentry->Value);
                    BSFixedString_dtor(&pentry->key);
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->pThreadScrapHeap, map->pTable);
            map->uiSize = 0;
            map->pTable = 0;
        }
    } else {
        map->uiSize = 0;
    }
    map->uiFree = map->uiSize;
    map->uiLastFree = map->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Variable

// @f4 0x141322000  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClearQueuedObjects {
struct BSTScatterTableBase;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct BSTScatterTableBase
{
    uint8_t pad0[0x4];
    int uiSize;
    int uiFree;
    int uiLastFree;
    uint8_t pad10[0x10];
    Object2* pTable;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    Object4* m10;
    Object5* m18;
    Object6* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    int m0;
};

struct Object6
{
    int m0;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject
{
    int uiSize;
    uint8_t pad4[0x4];
    void* m8;
    StackObj30 m10;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSScript_MergedBoundScript_dtor(void*);
void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
void BSScript_Object_IncRef(void*);
int BSScript_Object_DecRef(void*);

void BSTScatterTableBase_KillTable_ClearQueuedObjects(BSTScatterTableBase* apArg1, void* aFunctor, unsigned char abFreeMemory)
{
    BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject tmp;
    Object2* table;
    int uisize;
    Object3* cur;
    int value;
    void* obj;
    int refs;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    void* value6;
    void* value7;
    table = apArg1->pTable;
    if (table != 0)
    {
        uisize = apArg1->uiSize;
        if (uisize != 0)
        {
            cur = (Object3*)&table->m18;
            do
            {
                uisize = uisize - 1;
                if (((Object3*)((uint8_t*)cur - 0x10))->m20 != 0)
                {
                    tmp.uiSize = ((Object3*)((uint8_t*)cur - 0x10))->m0;
                    if (tmp.uiSize == 1)
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                        if (obj != 0)
                        {
                            BSScript_Object_IncRef(obj);
                        }
                        value2 = ((Object3*)((uint8_t*)cur - 0x10))->m10;
                        (&tmp.m10.m0)[0] = value2;
                        if (value2 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object4*)value2)->m0);
                        }
                        value3 = ((Object3*)((uint8_t*)cur - 0x10))->m18;
                        (&tmp.m10.m8)[0] = value3;
                        if (value3 != 0)
                        {
                            _InterlockedIncrement((long*)&((Object5*)value3)->m0);
                        }
                    }
                    else
                    {
                        obj = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        (&tmp.m8)[0] = obj;
                    }
                    BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear(&tmp);
                    if (tmp.uiSize == 1)
                    {
                        BSScript_MergedBoundScript_dtor(&tmp.m10);
                        value4 = tmp.m8;
                        if (value4 != 0)
                        {
                            refs = BSScript_Object_DecRef(value4);
                            if (refs == 0)
                            {
                                BSScript_Object_dtor(value4);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                {
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                }
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
                            }
                        }
                    }
                    (&((Object3*)((uint8_t*)cur - 0x10))->m20)[0] = 0;
                    if (((Object3*)((uint8_t*)cur - 0x10))->m0 == 1)
                    {
                        BSScript_MergedBoundScript_dtor(cur);
                        value5 = ((Object3*)((uint8_t*)cur - 0x10))->m8;
                        if (value5 != 0)
                        {
                            refs = BSScript_Object_DecRef(value5);
                            if (refs == 0)
                            {
                                BSScript_Object_dtor(value5);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                {
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                }
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                            }
                        }
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x30);
            } while (uisize != 0);
        }
        if (abFreeMemory != 0)
        {
            value6 = apArg1->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                value7 = apArg1->pTable;
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                value6 = value7;
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value6, 0);
            (&apArg1->uiSize)[0] = 0;
            (&apArg1->pTable)[0] = 0;
        }
    }
    else
    {
        (&apArg1->uiSize)[0] = 0;
    }
    value = apArg1->uiSize;
    (&apArg1->uiFree)[0] = value;
    (&apArg1->uiLastFree)[0] = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClearQueuedObjects

// @f4 0x1413221d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_512 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable_2;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_512

// @f4 0x141322250  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy {
struct IVirtualMachine;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct IVirtualMachine
{
    typedef void (*ReportError)(IVirtualMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(const char* message, uint32_t severity);
};

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy(const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_60_BGSGameScriptObjectBindPolicy

// @f4 0x1413222d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_033381a3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_033381a3

// @f4 0x141322350  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_172af002 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_172af002

// @f4 0x1413223d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_83812416 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_83812416

// @f4 0x141322450  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9ca7a24b {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9ca7a24b

// @f4 0x1413224d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba40e40a {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ba40e40a

// @f4 0x141322550  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_cf21a741 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_cf21a741

// @f4 0x1413225d0  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d261d8e3 {
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot16();
    virtual void Slot17();
    virtual void CreateStruct();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void BindNativeMethod();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot25();
    virtual void Slot26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
public:
    void PostErrorToLogger(char* text, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void IVirtualMachine::PostErrorToLogger(char* aFunctorOrString, uint32_t aSeverity)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
    message.text = aFunctorOrString;
    BSFixedString_ctor(&message.name);
    Report(&message, aSeverity);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d261d8e3

// @f4 0x141322650  bsscript/BSScriptIVirtualMachine.h:537
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502 {
struct IVirtualMachine;

struct CachedErrorMessage
{
    const void* dispatch;
    const char* message;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct IVirtualMachine
{
    typedef void (*ReportError)(IVirtualMachine*, CachedErrorMessage*, uint32_t);
    static const size_t reportErrorSlot = 61;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502(const char* message, uint32_t severity);
};

void IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502(const char* aFunctorOrString, uint32_t aSeverity)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.message = aFunctorOrString;
    error.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable;
    BSFixedString_ctor(&error.cachedText);
    dispatch[reportErrorSlot](this, &error, aSeverity);
    BSFixedString_dtor(&error.cachedText);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ed07b502

// @f4 0x1413226d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo: the raw type word, 8 bytes)
class TypeInfo
{
public:
    enum RawType
    {
        kNone
    };

    TypeInfo()
    {
        uiRaw = 0;
        eRawType = kNone;
    }

    union
    {
        unsigned __int64 uiRaw;
        RawType eRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable: type + 8-byte value, copied through the private Assign 0x1426f0fb0)
class Variable
{
public:
    Variable(const Variable& arVariable)
    {
        uiValue = 0;
        Assign(arVariable);
    }
    Variable& operator=(const Variable& arVariable)
    {
        Assign(arVariable);
        return *this;
    }

private:
    void Assign(const Variable& arVariable) throw();   // Q14: declared nothrow (see BSFixedString)

    TypeInfo VarType;          // 0x00
    unsigned __int64 uiValue;  // 0x08
};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* phead = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!phead->pNext)
            {
                ConstructEntry(phead, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = phead;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pcoll = &apTable[(*this)(phead->key) & (uiCapacity - 1)];
                        if (phead == pcoll)
                        {
                            ConstructEntry(pFree, phead->pNext, aKey, aValue);
                            phead->pNext = pFree;
                        }
                        else
                        {
                            while (pcoll->pNext != phead)
                                pcoll = pcoll->pNext;
                            memcpy_s(pFree, sizeof(Entry), phead, sizeof(Entry));
                            pcoll->pNext = pFree;
                            ConstructEntry(phead, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage> >, 8>
    StringVariableMapTraits_t;
typedef BSTScatterTableKernel<StringVariableMapTraits_t> StringVariableMapKernel_t;

// src: PC_PDB_2019 0x1413226d0
template bool StringVariableMapKernel_t::SetAt<StringVariableMapKernel_t::NoOpPreviousValueFunctor>(
    StringVariableMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringVariableMapKernel_t::Key& aKey, const StringVariableMapKernel_t::Value& aValue,
    StringVariableMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322850  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct ValueT {
    char data[32];
    ValueT& BSTSmallSharedArray_operator_assign_GameScript(const ValueT& arOther);
};
struct BSTScatterTableEntry {
    unsigned __int64 Key;
    ValueT Value;
    BSTScatterTableEntry* pNext;
    void BSTScatterTableEntry_ctor_ObjectBindPolicy(BSTScatterTableEntry* apNext, const unsigned __int64& aKey, const ValueT& aValue);
};

class BSTScatterTableKernel {
public:
    char pad00[4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy(BSTScatterTableEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(BSTScatterTableEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141322850
bool BSTScatterTableKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(BSTScatterTableEntry* apTable, unsigned int auiHashValue, const unsigned __int64& aKey, const ValueT& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[auiHashValue & (uiSize - 1)];
        if (!phead->pNext) {
            BSTScatterTableEntry* pSent = pTerminator;
            phead->BSTScatterTableEntry_ctor_ObjectBindPolicy(pTerminator, aKey, aValue);
            --uiFree;
            bResult = true;
        } else {
            BSTScatterTableEntry* pIter = phead;
            bool bFound = false;
            do {
                if (pIter->Key == aKey) {
                    pIter->Value.BSTSmallSharedArray_operator_assign_GameScript(aValue);
                    bFound = true;
                    break;
                }
                pIter = pIter->pNext;
            } while (pIter != pTerminator);
            if (bFound) {
                bResult = true;
            } else {
                BSTScatterTableEntry* pFree = BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, phead->Key, 0);
                    BSTScatterTableEntry* pHome = &apTable[uiHash & (uiSize - 1)];
                    if (phead == pHome) {
                        pFree->BSTScatterTableEntry_ctor_ObjectBindPolicy(phead->pNext, aKey, aValue);
                        phead->pNext = pFree;
                    } else {
                        BSTScatterTableEntry* pPrev = pHome;
                        while (pPrev->pNext != phead)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pPrev->pNext = pFree;
                        phead->BSTScatterTableEntry_ctor_ObjectBindPolicy(pTerminator, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy

// @f4 0x1413229d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy {
void BSTScatterTableBase_Rehash_Variable(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Variable(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322a60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy {
void BSTScatterTableBase_Rehash_ObjectBindPolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ObjectBindPolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy

// @f4 0x141322b10  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_BGSGameScriptObjectBindPolicy {
struct BSScrapArray { ScrapHeap* pScrapHeap; void* pBuffer; unsigned int uiAllocSize; };   // the members used here

void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_ctor_BGSGameScriptObjectBindPolicy(BSScrapArray* apThis)
{
	apThis->pScrapHeap = nullptr;
	apThis->pBuffer = nullptr;
	apThis->uiAllocSize = 0;
	BSTArrayBase_ctor(reinterpret_cast<void**>(apThis) + 3);
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSScrapArray_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141322b40  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSScript_MergedBoundScript_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSScript::MergedBoundScript>: a BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>.
class BSScript_MergedBoundScriptScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapArray* BSScript_MergedBoundScriptScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSScript_MergedBoundScript_ctor_uint

// @f4 0x141322bb0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct BSScrapArray_BSScript_BoundScript_SimpleValue {
    void* pScrapHeap;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

BSScrapArray_BSScript_BoundScript_SimpleValue* BSScrapArray_BSScript_BoundScript_SimpleValue_ctor(BSScrapArray_BSScript_BoundScript_SimpleValue* self)
{
    self->pScrapHeap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_ctor

// @f4 0x141322be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSGameScriptObjectBindPolicy {
// The allocator constructor of 0x141b10d00 is not declared in the shared headers yet.
void BSTArrayBase_ctor(BSTArrayHeapAllocator* allocator);

// An array head: the heap block at the end, the heap block and element count of
// the array it belongs to in front of it.
// src: reasoned name
struct ArrayHead {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase uiAllocSize;
    uint32_t gap;
    BSTArrayHeapAllocator block;
};

ArrayHead* BSTArray_ctor_BGSGameScriptObjectBindPolicy(ArrayHead* array) {
    BSTArrayHeapAllocator* block = &array->block;
    memset(&array->allocator, 0, sizeof(array->allocator) + sizeof(array->uiAllocSize));
    BSTArrayBase_ctor(block);
    return array;
}
}   // namespace ns_BSTArray_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141322c10  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
class BSScript_MergedBoundScriptScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_MergedBoundScriptScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_MergedBoundScriptScrapBSTArray* BSScript_MergedBoundScriptScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BSScript::MergedBoundScript) */);
    return this;
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_ctor_uint

// @f4 0x141322c80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_ctor {
struct BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator { ScrapHeap* pScrapHeap; void* pBuffer; unsigned int uiAllocSize; };   // the members used here

void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_ctor(BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator* apThis)
{
	apThis->pScrapHeap = nullptr;
	apThis->pBuffer = nullptr;
	apThis->uiAllocSize = 0;
	BSTArrayBase_ctor(reinterpret_cast<void**>(apThis) + 3);
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_ctor

// @f4 0x141322d00  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_BoundScript_SimpleValue {
extern const char BSTScatterTableKernel_deadbeef_SimpleValue[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable* BSTDefaultScrapScatterTable_ctor_BSScript_BoundScript_SimpleValue(BSTDefaultScrapScatterTable* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_SimpleValue;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScript_BoundScript_SimpleValue

// @f4 0x141322d60  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_uint

// @f4 0x141322d80  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy {
extern const char BSTScatterTableKernel_deadbeef_Variable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable* BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy(BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_Variable;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141322de0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_SimpleValue;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_SimpleValue;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322e40  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void*);

void* BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BSTDefaultScrapScatterTable_uint

// @f4 0x141322e60  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy {
class HeapManager;
class ScrapHeap;
struct ScatterTableEntry;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern ScatterTableEntry BSTScatterTableKernel_deadbeef_Variable;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);

struct BSTHashMapBase {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterTableEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    ScatterTableEntry* pTable;
    BSTHashMapBase* BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy();
};

// Sets up an empty table whose entries come from the thread's scrap heap.
BSTHashMapBase* BSTHashMapBase::BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy()
{
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    pTerminator = &BSTScatterTableKernel_deadbeef_Variable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    pThreadScrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScatterTableEntry** slot = &pTable;
    *slot = 0;
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy

// @f4 0x141322ec0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy {
extern const char BSTScatterTableKernel_deadbeef_SimpleValue[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_SimpleValue;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_BoundScript_BGSGameScriptObjectBindPolicy

// @f4 0x141322f20  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_Variable;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct BSTScatterTableEntry_BSFixedString_BSScript_Variable {
    uint64_t payload[3];
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pNext;
};

struct ScrapStorage {
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pTable;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        pThreadScrapHeap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        BSTScatterTableEntry_BSFixedString_BSScript_Variable* e = storage.pTable;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->pNext = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_Variable),
      lastFreeIndex(capacity)
{
    storage.pTable = auiSize != 0
        ? static_cast<BSTScatterTableEntry_BSFixedString_BSScript_Variable*>(ScrapHeap_Allocate(storage.pThreadScrapHeap, static_cast<size_t>(capacity) * sizeof(BSTScatterTableEntry_BSFixedString_BSScript_Variable), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy

// @f4 0x141323010  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy_2 {
extern const char BSTScatterTableKernel_deadbeef_Variable[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy_2(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_Variable;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy_2

// @f4 0x141323070  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_ctor {
// The BSFixedString copy constructor.  src: traced callee
extern "C" void BSFixedString_ctor_2(void* pString, void* pSource);

// The inner object's initialiser.  src: traced callee
extern "C" void BSScript_Variable_Assign(void* pInner, void* pArg);

// The inner object: two overlapping zero views and a second word.
// src: reasoned name
struct Variable {
    union {
        uint64_t VarType;   // +0x00
        uint32_t VarType_uData_eRawType;  // +0x00
    };
    uint64_t uiValue;       // +0x08
};

// The object holding the string and the inner object.  src: reasoned name
struct BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable {
    uint64_t Key;         // +0x00
    Variable Value;       // +0x08
};

// Copies the string and initialises the inner object.  src: reasoned name
BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_ctor(BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable* self, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(self, aKey);

    Variable* pInner = &self->Value;
    pInner->VarType = 0;
    pInner->VarType_uData_eRawType = 0;
    pInner->uiValue = 0;

    BSScript_Variable_Assign(pInner, aValue);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_ctor

// @f4 0x1413230b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjectBindPolicy {
uint64_t GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(uint64_t, uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_ctor_ObjectBindPolicy(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(aKey);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(aValue);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value3;
    if (!(value3 != 1)) {
        if (!((self + 16) == 0)) {
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy((self + 16), aValue + 0x8);
            return self;
        }
        return self;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(aValue + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value5;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ObjectBindPolicy

// @f4 0x141323100  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_Variable {
// Copies a BSFixedString into the object's first member.  src: shared symbol map (0x141b41d70)
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

// Initializes the stream member at self+8 from the description at arg4.  src: reasoned name
extern "C" void BSScript_Variable_Assign(void* member, void* description);

// The head of the stream member: either a pointer or a dword, whichever the source selects.
union MemberHead {
    volatile uint64_t uData;
    volatile uint32_t value;
};

// The stream member: the head at 0x00 and its second pointer at 0x08.  src: reasoned name
struct BSScript_Variable {
    MemberHead VarType;        // 0x00
    volatile uint64_t uiValue; // 0x08
};

// The object being built: the name at 0x00, the stream member at 0x08 and the owner pointer at 0x18.
// src: reasoned name
struct BSTScatterTableEntry_BSFixedString_BSScript_Variable {
    void* name;           // 0x00 (BSFixedString)
    BSScript_Variable Value;   // 0x08
    void* pNext;        // 0x18
};

// Builds the owner around the supplied name, stream description and owner pointer.  src: reasoned name
void* InfoStreamOwner_Init(BSTScatterTableEntry_BSFixedString_BSScript_Variable* self, void* apNext, const void* aKey, void* aValue)
{
    BSFixedString_ctor_2(&self->name, aKey);

    BSScript_Variable* member = &self->Value;
    member->VarType.uData = 0;
    member->VarType.value = 0;
    member->uiValue = 0;
    BSScript_Variable_Assign(member, aValue);

    self->pNext = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_Variable

// @f4 0x141323150  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ObjectBindPolicy {
// BSTScatterTableEntry constructor for unsigned __int64 key and BSTSmallSharedArray value // src: PDB 1.10.155

struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject {
    uint32_t uiSize;
    uint32_t pad04;
    uint64_t data;
};

struct BSTScatterTableEntry {
    uint64_t Key;        // +0x00
    uint32_t uiSize;     // +0x08
    uint32_t pad0c;      // +0x0c
    uint64_t Value;      // +0x10
    uint64_t pad18;      // +0x18
    uint64_t pNext;      // +0x20
    uint64_t pad28;      // +0x28
};

void GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(void* dest, const void* src);

BSTScatterTableEntry* BSTScatterTableEntry_ctor_ObjectBindPolicy(
    BSTScatterTableEntry* self,
    BSTScatterTableEntry* apNext,
    const uint64_t* aKey,
    const BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject* aValue)
{
    self->Key = *aKey;
    uint32_t uiSize = aValue->uiSize;
    self->uiSize = uiSize;
    if (uiSize == 1) {
        void* pValue = (char*)self + 0x10;
        if (pValue != nullptr) {
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(pValue, (const void*)((char*)aValue + 8));
            self->pad28 = (uint64_t)apNext;
            return self;
        }
        self->pad28 = (uint64_t)apNext;
        return self;
    }
    uint64_t value = aValue->data;
    self->Value = value;
    uint64_t* pNextSlot = &self->pad28;
    *pNextSlot = (uint64_t)apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ObjectBindPolicy

// @f4 0x141323250  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SimpleValue {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

void* BSTScatterTableScrapAllocator_ctor_SimpleValue(BSTScatterTableScrapAllocator* apArg1)
{
    apArg1->pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SimpleValue

// @f4 0x141323290  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_Variable {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

void* BSTScatterTableScrapAllocator_ctor_Variable(BSTScatterTableScrapAllocator* apArg1)
{
    apArg1->pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_Variable

// @f4 0x1413232d0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_BGSGameScriptObjectBindPolicy {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_SimpleValue;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_BGSGameScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_SimpleValue;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_BoundScript_SimpleValue_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x141323330  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_uint

// @f4 0x141323350  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_Variable;
void MemoryManager_UpdateInitState(void*,uint32_t*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_Variable;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_Variable_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x1413233b0  bscore/bstsmallsharedarray.h:111
namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_ctor {
uint64_t GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(uint64_t, uint64_t);

uint64_t BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_ctor(uint64_t self, uint64_t arOther)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arOther);
    *reinterpret_cast<uint32_t*>(self) = value1;
    if (!(value1 != 1)) {
        if (!((self + 8) == 0)) {
            GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy((self + 8), (arOther + 8));
            return self;
        }
        return self;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arOther + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    return self;
}
}   // namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_ctor

// @f4 0x141323450  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_ctor

// @f4 0x141323490  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_ctor

// @f4 0x1413234d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_ctor

// @f4 0x141323510  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_ctor

// @f4 0x141323550  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_ctor

// @f4 0x141323590  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_ctor

// @f4 0x1413235d0  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_ctor

// @f4 0x141323610  bsscript/BSScriptErrorLogger.h:159
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_ctor(CachedErrorMessageImpl* object, void* aFunctor)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->Functor = aFunctor;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_vftable;
    BSFixedString_ctor(&object->sCachedValue);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_ctor

// @f4 0x141323740
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy {
struct QueuedObject   // the members used here
{
    layout::BSTSmartPointer_Object kCreatedObject;   // 0x00
    layout::BSScript_MergedBoundScript kBoundInfo;   // 0x08
};

void BSScript_Object_IncRef(layout::BSScript_Object*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
QueuedObject* GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy(QueuedObject* self, QueuedObject* arg1)
{
    layout::BSScript_Object* value1 = arg1->kCreatedObject.pPtr;
    self->kCreatedObject.pPtr = value1;
    layout::BSScript_Object* value2 = arg1->kCreatedObject.pPtr;
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    layout::BSScript_BoundScript* value5 = arg1->kBoundInfo.pkChildScript.pPtr;
    self->kBoundInfo.pkChildScript.pPtr = value5;
    layout::BSScript_BoundScript* value6 = arg1->kBoundInfo.pkChildScript.pPtr;
    if (value6 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    layout::BSScript_BoundScript* value8 = arg1->kBoundInfo.pkParentScript.pPtr;
    self->kBoundInfo.pkParentScript.pPtr = value8;
    layout::BSScript_BoundScript* value9 = arg1->kBoundInfo.pkParentScript.pPtr;
    if (value9 != 0) {
        long interlockedIncrement2 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return self;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BGSGameScriptObjectBindPolicy

// @f4 0x1413237a0  game/script/BGSGameScriptObjectBindPolicy.h:144
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer {
struct QueuedObject   // the members used here
{
    layout::BSTSmartPointer_Object kCreatedObject;   // 0x00
    layout::BSScript_MergedBoundScript kBoundInfo;   // 0x08
};

void BSScript_Object_IncRef(layout::BSScript_Object*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
QueuedObject* GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer(QueuedObject* self, layout::BSTSmartPointer_Object* akCreatedObject, layout::BSScript_MergedBoundScript* akBoundInfo)
{
    layout::BSScript_Object* value1 = akCreatedObject->pPtr;
    self->kCreatedObject.pPtr = value1;
    layout::BSScript_Object* value2 = akCreatedObject->pPtr;
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    layout::BSScript_BoundScript* value5 = akBoundInfo->pkChildScript.pPtr;
    self->kBoundInfo.pkChildScript.pPtr = value5;
    layout::BSScript_BoundScript* value6 = akBoundInfo->pkChildScript.pPtr;
    if (value6 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    layout::BSScript_BoundScript* value8 = akBoundInfo->pkParentScript.pPtr;
    self->kBoundInfo.pkParentScript.pPtr = value8;
    layout::BSScript_BoundScript* value9 = akBoundInfo->pkParentScript.pPtr;
    if (value9 != 0) {
        long interlockedIncrement2 = _InterlockedIncrement(reinterpret_cast<long*>(value9));
    }
    return self;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_ctor_BSTSmartPointer

// @f4 0x141323870
namespace ns_BSScrapArray_dtor_BoundScript {
void BSTArray_Clear_BSScript_BoundScript(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_dtor_BoundScript(void* apArg1)
{
    BSTArray_Clear_BSScript_BoundScript(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_dtor_BoundScript

// @f4 0x141323890
namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_dtor {
struct ArrayEntry
{
    void BSScript_BoundScript_SimpleValue_dtor();

    void* unk00;
    void* unk08;
    void* unk10;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

struct EntryArray : BSScrapArrayAllocator, BSTArrayBase
{
    void BSScrapArray_BSScript_BoundScript_SimpleValue_dtor();
};

// Destroys every entry, frees the block and tears down the array base.
void EntryArray::BSScrapArray_BSScript_BoundScript_SimpleValue_dtor()
{
    ArrayEntry* items = static_cast<ArrayEntry*>(data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].BSScript_BoundScript_SimpleValue_dtor();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSScript_BoundScript_SimpleValue_dtor

// @f4 0x1413238f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BoundScript {
void BSTArray_Clear_BSScript_BoundScript(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BoundScript(void* apArg1)
{
    BSTArray_Clear_BSScript_BoundScript(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_dtor_BoundScript

// @f4 0x141323910  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_dtor {
struct BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator
{
    uint8_t unknown000[8];
    uint8_t* pBuffer;
    uint8_t unknown010[8];
    uint32_t iSize;
};

void BSScript_BoundScript_SimpleValue_dtor(uint8_t* element);
void BSScrapArrayAllocator_Deallocate(BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_dtor(BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator* object)
{
    uint8_t* element = object->pBuffer;
    if (element != NULL)
    {
        uint32_t count = object->iSize;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSScript_BoundScript_SimpleValue_dtor(element);
                element += 0x18;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_dtor

// @f4 0x141323a00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BoundScript {
extern "C" void BSTScatterTableKernel_NoOpFunctor_SimpleValue(void* key, void* value);
extern "C" void ScrapHeap_Deallocate(void* scrapHeap, void* table);
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSScript_BoundScript_SimpleValue_dtor(void* value);

struct ScrapHeap;

// src: PDB 1.10.155
struct SimpleValue {
    uint32_t eType : 16;
    int32_t eDiffType : 16;
    uint64_t data[2];
};

struct Entry;

// The value and the entry's chain pointer share one storage slot.
struct ValueSlot {
    SimpleValue value;
    Entry* pNext;
};

// src: PDB 1.10.155
struct Entry {
    BSFixedString Key;
    ValueSlot slot;
};

// src: PDB 1.10.155
struct BSTScatterTableBase {
    char gap0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableBase_dtor_BoundScript(BSTScatterTableBase* table)
{
    Entry* pEntry = table->pTable;
    if (pEntry != nullptr)
    {
        uint32_t uiSize = table->uiSize;
        if (uiSize != 0)
        {
            ValueSlot* pSlot = &pEntry->slot;
            do
            {
                --uiSize;
                if (pSlot->pNext != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_SimpleValue(pEntry, &pSlot->value);
                    pSlot->pNext = nullptr;
                    BSScript_BoundScript_SimpleValue_dtor(&pSlot->value);
                    BSFixedString_dtor(&pEntry->Key);
                }
                ++pEntry;
                pSlot = (ValueSlot*)((char*)pSlot + sizeof(Entry));
            } while (uiSize != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = nullptr;
        table->uiLastFree = 0;
    }
    else
    {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BoundScript

// @f4 0x141323ac0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Variable {
struct Count {
    uint32_t uiSize;
    uint32_t uiFree;
};

// A nested record held by each entry.
struct SubRecord {
    char unk00[0x10];
    void* ref;
};

// Each entry in the owner's table is 0x20 bytes.
struct Entry {
    void* unk00;
    SubRecord sub;
};

// The container that owns the entry table.
struct BSTScatterTableBase {
    uint32_t unk00;
    Count count;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_Variable(Entry* entry, SubRecord* sub);
void BSScript_Variable_Cleanup(SubRecord* sub);
void BSFixedString_dtor(Entry* entry);
void ScrapHeap_Deallocate(void* holder, Entry* entries);

void BSTScatterTableBase_dtor_Variable(BSTScatterTableBase* self)
{
    Entry* entry = self->pTable;
    if (entry != nullptr) {
        uint32_t remaining = self->count.uiSize;
        if (remaining != 0) {
            SubRecord* sub = &entry->sub;
            while (remaining--) {
                if (sub->ref != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_Variable(entry, sub);
                    sub->ref = nullptr;
                    BSScript_Variable_Cleanup(sub);
                    BSFixedString_dtor(entry);
                }
                entry = (Entry*)((char*)entry + sizeof(Entry));
                sub = (SubRecord*)((char*)sub + sizeof(Entry));
            }
        }
        ScrapHeap_Deallocate(self->pThreadScrapHeap, self->pTable);
        self->count.uiSize = 0;
        self->count.uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        self->count.uiSize = 0;
        self->count.uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_Variable

// @f4 0x141323b80
namespace ns_BSTScatterTableDefaultKVStorage_dtor_SimpleValue {
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_BoundScript_SimpleValue_dtor(void* member);

// A named entry: the name, then its data.
struct BSTScatterTableDefaultKVStorage {
    FixedString Key;  // 00
    char data[8];               // 08

    void BSTScatterTableDefaultKVStorage_dtor_SimpleValue();
};

// Destructor: destroy the data, then the name.
void BSTScatterTableDefaultKVStorage::BSTScatterTableDefaultKVStorage_dtor_SimpleValue()
{
    BSScript_BoundScript_SimpleValue_dtor(data);
    BSFixedString_dtor(&Key);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_SimpleValue

// @f4 0x141323ba0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor {
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_Variable_Cleanup(void* member);

// A named entry: the name, then its data.
struct BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable {
    FixedString Key;  // 00
    char Value_VarType[8];               // 08

    void BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor();
};

// Destructor: destroy the data, then the name.
void BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable::BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor()
{
    BSScript_Variable_Cleanup(Value_VarType);
    BSFixedString_dtor(&Key);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_dtor

// @f4 0x141323be0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SimpleValue {
void BSFixedString_dtor(char*);
void BSScript_BoundScript_SimpleValue_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_SimpleValue(layout::BSTScatterTableEntry_BSFixedString_SimpleValue* self)
{
    self->pNext = nullptr;
    BSScript_BoundScript_SimpleValue_dtor((reinterpret_cast<char*>(&self->Value)));
    BSFixedString_dtor(reinterpret_cast<char*>(self));
}
}   // namespace ns_BSTScatterTableEntry_dtor_SimpleValue

// @f4 0x141323c10  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_Variable {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* pData;
};

struct Variant
{
    char data[0x10];
};

void BSScript_Variable_Cleanup(Variant* value) throw();

struct BSTScatterTableEntry_BSFixedString_BSScript_Variable
{
    BSFixedString Key;         // 0x00
    Variant Value;    // 0x08
    void* pNext;                // 0x18

    void BSTScatterTableEntry_dtor_Variable() throw();
};

void BSTScatterTableEntry_BSFixedString_BSScript_Variable::BSTScatterTableEntry_dtor_Variable() throw()
{
    pNext = 0;
    BSScript_Variable_Cleanup(&Value);
    Key.~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_Variable

// @f4 0x141323cd0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_dtor {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Struct_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void*,uint32_t*);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_dtor(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BSScript_Struct_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (uint32_t*)&MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_BSScript_Struct_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x141323d50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_dtor

// @f4 0x141323d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_dtor

// @f4 0x141323d90
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}

// @f4 0x141323db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_dtor

// @f4 0x141323dd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_dtor

// @f4 0x141323df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_dtor

// @f4 0x141323e10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_dtor

// @f4 0x141323e30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_dtor

// @f4 0x141323e90
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class MergedBoundScript
{
public:
    ~MergedBoundScript() throw();

    void* pkChildScript;
};

class Object
{
public:
    ~Object() throw();
    int BSScript_Object_DecRef() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct QueuedObject
{
    Object* kCreatedObject;   // 0x00
    MergedBoundScript member;    // 0x08
};

void GameScript_ObjectBindPolicy_QueuedObject_dtor(QueuedObject* holder)
{
    holder->member.~MergedBoundScript();
    Object* shared = holder->kCreatedObject;
    if (shared && shared->BSScript_Object_DecRef() == 0)
        delete shared;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_dtor

// @f4 0x141323f00  bsscript/BSScriptStruct.h:40
namespace ns_BSScript_Struct_operator_delete {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSScript_Struct_operator_delete(void* apMem)
{
    if (apMem != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMem, 0);
    }
}
}   // namespace ns_BSScript_Struct_operator_delete

// @f4 0x141324010  bssystem/BSTSmartPointer.h:194
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual ~RefCounted();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_BGSGameScriptObjectBindPolicy(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptObjectBindPolicy(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* ptmp = object;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}

// @f4 0x141324050  bsscript/BSScriptBoundScript.h:250
namespace ns_BSScript_MergedBoundScript_operator_assign {
void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(NiObject* object1, NiObject* object2);

NiObject* BSScript_MergedBoundScript_operator_assign(NiObject* object1, NiObject* arkOther)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(object1, arkOther);
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(arkOther) + 8));
    return object1;
}
}   // namespace ns_BSScript_MergedBoundScript_operator_assign

// @f4 0x1413240a0
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_operator_assign {
// Smart-pointer assignment helpers. // src: PDB 1.10.155
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* aDest, const void* aSrc);
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* aDest, const void* aSrc);

// src: PDB 1.10.155 - BSScript::MergedBoundScript.
struct QueuedObjectBoundInfo
{
    void* pkChildScript;   // src: PDB 1.10.155
    void* pkParentScript;  // src: PDB 1.10.155

    QueuedObjectBoundInfo& operator=(const QueuedObjectBoundInfo& other)
    {
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&pkChildScript, &other.pkChildScript);
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(&pkParentScript, &other.pkParentScript);
        return *this;
    }
};

// src: PDB 1.10.155 - GameScript::ObjectBindPolicy::QueuedObject.
struct QueuedObject
{
    void* kCreatedObject;                 // src: PDB 1.10.155
    QueuedObjectBoundInfo kBoundInfo;     // src: PDB 1.10.155
};

// GameScript::ObjectBindPolicy::QueuedObject::operator=  // src: PDB 1.10.155
QueuedObject& GameScript_ObjectBindPolicy_QueuedObject_operator_assign(QueuedObject* self, const QueuedObject& other)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&self->kCreatedObject, &other.kCreatedObject);
    self->kBoundInfo = other.kBoundInfo;
    return *self;
}
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_operator_assign

// @f4 0x1413242a0  bscore/bstset.h:136
namespace ns_BSTSetBase_SetForEachShimFunctor_operator_call_uint64 {
void GameScript_ObjectBindPolicy_InitScripts(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BSTSetBase_SetForEachShimFunctor_operator_call_uint64(char* self, char* akKey)
{
    char* v1 = *reinterpret_cast<char**>(self);
    char* v2 = *reinterpret_cast<char**>(akKey);
    char* v3 = *reinterpret_cast<char**>(v1);
    GameScript_ObjectBindPolicy_InitScripts(v3, v2);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_operator_call_uint64

// @f4 0x1413242c0  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_GameScript {
void BSTSmallSharedArray_operator_assign_GameScript(void*, void*);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_GameScript(void* apArg1, void* apArg2, void* arValue)
{
    BSTSmallSharedArray_operator_assign_GameScript(*(void**)apArg1, arValue);
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_GameScript

// @f4 0x1413242e0  game/script/BGSGameScriptObjectBindPolicy.cpp:523
namespace ns_GameScript_RemoveDiskLoadedAliasFunctor_operator_call {
void BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_RemoveDiskLoadedAliasFunctor_operator_call(char* arg0, char* apkAlias)
{
    if (apkAlias != 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
        char* halias = reinterpret_cast<char*>(reinterpret_cast<BSScript::IObjectHandlePolicy*>(value1)->GetHandleForObject(0xA0, apkAlias));
        char* value4 = *reinterpret_cast<char**>(arg0);
        BSScript_ObjectBindPolicy_ClearDiskLoadedBoundInfo(value4, halias);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_RemoveDiskLoadedAliasFunctor_operator_call

// @f4 0x141324320
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SimpleValue {
struct BSTScatterTableEntry;

struct BSTScatterTableEntry
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    void* pNext; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_SimpleValue_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_SimpleValue(BSTScatterTableEntry* apArg1, int apArg2)
{
    apArg1->pNext = 0;
    BSScript_BoundScript_SimpleValue_dtor(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SimpleValue

// @f4 0x141324390
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Variable {
struct BSTScatterTableEntry_BSFixedString_BSScript_Variable;

struct BSTScatterTableEntry_BSFixedString_BSScript_Variable
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* pNext; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_Variable_Cleanup(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_Variable(BSTScatterTableEntry_BSFixedString_BSScript_Variable* apArg1, int apArg2)
{
    apArg1->pNext = 0;
    BSScript_Variable_Cleanup(&apArg1->m8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Variable

// @f4 0x141324400
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjectBindPolicy {
// src: PC_PDB_2019 0x141324400
// Game/Script/BGSGameScriptObjectBindPolicy.cpp
// BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
//                      BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace GameScript
{
namespace ObjectBindPolicy
{
struct QueuedObject
{
    ~QueuedObject();

    unsigned __int64 uiHandle;
    void* pObject;
    unsigned int uiFlags;
};
}
}

// A shared array that stores a single element in place.
template <class T>
struct BSTSmallSharedArray
{
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&kData)->~T();
    }

    unsigned int uiSize;
    // One element is stored in place; more live in a shared heap block.
    union
    {
        T* pHeap;
        unsigned __int64 auiLocal[(sizeof(T) + 7) / 8];
    } kData;
};

template <class KEY, class VALUE, class STORAGE>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }

    KEY Key;
    VALUE Value;
    BSTScatterTableEntry* pNext;
};


typedef BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>,
                             BSTScatterTableDefaultKVStorage> QueuedObjectEntry;

void* BSTScatterTableEntry_scalar_deleting_dtor_ObjectBindPolicy(QueuedObjectEntry* pEntry, unsigned int uiFlags)
{
    pEntry->~QueuedObjectEntry();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pEntry, false);
    return pEntry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ObjectBindPolicy

// @f4 0x141324470
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BoundScript {
struct BSTSmartPointer_BSScript_BoundScript;
struct BoundScript;

struct BSTSmartPointer_BSScript_BoundScript
{
    BoundScript* pPtr; // +0x0
};

struct BoundScript
{
    int uiRefCount; // +0x0
    uint8_t pad4[0x4];
    void* sType; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*, int);

BSTSmartPointer_BSScript_BoundScript* BSTSmartPointer_scalar_deleting_dtor_BoundScript(BSTSmartPointer_BSScript_BoundScript* apArg1, int apArg2)
{
    void* value6 = apArg1->pPtr;
    if (apArg1->pPtr != 0)
    {
        BoundScript* value = apArg1->pPtr;
        if (_InterlockedDecrement((long*)&apArg1->pPtr->uiRefCount) == 0)
        {
            BSScript_BoundScript_ClearProperties(value, apArg2);
            BSFixedString_dtor(&value->sType);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value6 = value;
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
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BoundScript

// @f4 0x141324520
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_033381a3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_033381a3

// @f4 0x141324590
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_172af002 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_172af002

// @f4 0x141324600
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_83812416 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_83812416

// @f4 0x141324670
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9ca7a24b {
struct ErrorDetails;


struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorDetails* Functor;
    FixedString sCachedValue;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(FixedString*);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t* state);
void MemoryManager_Deallocate(MemoryManager*, void* allocation, bool aligned);

CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9ca7a24b(CachedErrorMessage* error, uint32_t deletionFlags)
{
    BSFixedString_dtor(&error->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(error);

    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, error, false);
    }
    return error;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9ca7a24b

// @f4 0x1413246e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ba40e40a {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ba40e40a

// @f4 0x141324750
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf21a741 {
// The cached error message object of a script lambda: its base part, then a member at +0x10.
struct CachedErrorMessage
{
    void* vtable;
    void* Functor;
    void* sCachedValue;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void** member);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf21a741(CachedErrorMessage* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->sCachedValue);
    BSScript_ICachedErrorMessage_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_cf21a741

// @f4 0x1413247c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d261d8e3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_d261d8e3

// @f4 0x141324830
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ed07b502 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* Functor;
    void* sCachedValue;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&sCachedValue);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ed07b502

// @f4 0x1413248a0
namespace ns_GameScript_ObjectBindPolicy_QueuedObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_ObjectBindPolicy_QueuedObject_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_ObjectBindPolicy_QueuedObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_ObjectBindPolicy_QueuedObject_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_ObjectBindPolicy_QueuedObject_scalar_deleting_dtor

// @f4 0x141324900
namespace ns_BSScript_BoundScript_SimpleValue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_BoundScript_SimpleValue_dtor(void*, int);

void* BSScript_BoundScript_SimpleValue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_BoundScript_SimpleValue_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_BoundScript_SimpleValue_scalar_deleting_dtor

// @f4 0x141324960
namespace ns_BSScript_Struct_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Struct_dtor(void*, int);

void* BSScript_Struct_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_Struct_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_Struct_scalar_deleting_dtor

// @f4 0x1413249d0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BGSGameScriptObjectBindPolicy {

struct BoundScript {
    volatile long uiRefCount;
};

struct MergedBoundScript {
    BoundScript* pkChildScript;
    BoundScript* pkParentScript;
};

struct ElementArray : BSScrapArrayAllocator, BSTArrayBase {
};

uint32_t BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BGSGameScriptObjectBindPolicy(ElementArray* array, MergedBoundScript* amValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(MergedBoundScript));
    MergedBoundScript* ploc = (MergedBoundScript*)array->data + index;
    if (ploc) {
        ploc->pkChildScript = amValue->pkChildScript;
        if (amValue->pkChildScript) {
            _InterlockedIncrement(&amValue->pkChildScript->uiRefCount);
        }
        ploc->pkParentScript = amValue->pkParentScript;
        if (amValue->pkParentScript) {
            _InterlockedIncrement(&amValue->pkParentScript->uiRefCount);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_Add_BGSGameScriptObjectBindPolicy

// @f4 0x141324a50  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Add {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_unsigned_int64_BSTArrayHeapAllocator_Add(PointerArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[iindex];
        if (slot) {
            *slot = *aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Add

// @f4 0x141324ab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MergedBoundScript {
struct BSScript_MergedBoundScript;  // BSScript::MergedBoundScript
class ScrapHeap;

// BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>
struct BSScript_MergedBoundScriptArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_MergedBoundScriptArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSScript::MergedBoundScript) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MergedBoundScript

// @f4 0x141324af0  bscore/BSTArray.inl:731
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_AddUninitialized {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UInt64Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(unsigned___int64) */);
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141324b30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ObjectBindPolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ObjectBindPolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 48;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ObjectBindPolicy

// @f4 0x141324c20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSScript_BoundScript {
struct BSTArray;
struct Object2;
struct BSScript_BoundScript;

struct BSTArray
{
    uint8_t pad0[0x8];
    void* pBuffer; // +0x8
    uint8_t pad10[0x8];
    int iSize; // +0x18
};

struct Object2
{
    BSScript_BoundScript* m0; // +0x0
};

struct BSScript_BoundScript
{
    int uiRefCount; // +0x0
    uint8_t pad4[0x4];
    void* sType; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScrapArrayAllocator_Deallocate(BSTArray*);
void* BSFixedString_dtor(void*);
void* BSScript_BoundScript_ClearProperties(void*);

void BSTArray_Clear_BSScript_BoundScript(BSTArray* apArg1, unsigned char abFreeMemory)
{
    Object2* value13 = (Object2*)apArg1->pBuffer;
    if (apArg1->pBuffer != 0)
    {
        Object2* value11 = (Object2*)apArg1->pBuffer;
        if (apArg1->iSize != 0)
        {
            void* value = apArg1->pBuffer;
            int value2 = apArg1->iSize;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            void* value10;
            do
            {
                value10 = cur->m0;
                if (cur->m0 != 0)
                {
                    BSScript_BoundScript* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        BSScript_BoundScript_ClearProperties(value5);
                        BSFixedString_dtor(&value5->sType);
                        if (MemoryManager_Instance_uiinitFence != 2)
                        {
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        }
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value5, 0);
                    }
                    value10 = value5;
                }
                cur = (Object2*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1);
        }
        apArg1->iSize = 0;
        value13 = value11;
    }
}
}   // namespace ns_BSTArray_Clear_BSScript_BoundScript

// @f4 0x141324ce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_Clear {
struct BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; char pad10[0x8]; unsigned int iSize; };   // the members used here

void BSScript_BoundScript_SimpleValue_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_Clear(BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator* self,char abFreeMemory)

{

  int64_t value1;

  uint64_t value2;

  value1 = reinterpret_cast<int64_t>(self->pBuffer);

  if (value1 != 0) {

    if (self->iSize != 0) {

      value2 = (uint64_t)self->iSize;

      do {

        BSScript_BoundScript_SimpleValue_dtor((uint64_t)(value1));

        value1 = value1 + 0x18;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (abFreeMemory != '\0') {

      BSScrapArrayAllocator_Deallocate((uint64_t)(self));

    }

    self->iSize = 0;

  }

  return;

}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_Clear

// @f4 0x141324d50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Clear {
struct UInt64;  // unsigned___int64

// BSTArray<unsigned___int64, BSTArrayHeapAllocator>
struct UInt64Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UInt64Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_Clear

// @f4 0x141324da0  bscore/bstsmallsharedarray.h:297
namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Payload;

struct Entry
{
    Payload* payload;   // 0x00
    char sub[0x10];               // 0x08
};

void GameScript_ObjectBindPolicy_QueuedObject_dtor(void* single) throw();
void BSScript_MergedBoundScript_dtor(void* sub) throw();
int BSScript_Object_DecRef(Payload* p) throw();
void BSScript_Object_dtor(Payload* p) throw();

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject
{
    uint32_t uiSize;       // 0x00
    uint32_t pad04;
    union
    {
        char single[16];
        Entry* entries;   // 0x08
    };

    void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear();
};

void BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject::BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear()
{
    if (uiSize == 1)
    {
        GameScript_ObjectBindPolicy_QueuedObject_dtor(single);
        uiSize = 0;
        return;
    }
    if (uiSize > 1)
    {
        for (uint32_t uiindex = 0; uiindex < uiSize; ++uiindex)
        {
            Entry* e = &entries[uiindex];
            BSScript_MergedBoundScript_dtor(e->sub);
            Payload* p = e->payload;
            if (p && !BSScript_Object_DecRef(p))
            {
                BSScript_Object_dtor(p);
                Free(p);
            }
        }
        Free(entries);
        uiSize = 0;
        return;
    }
    uiSize = 0;
}
}   // namespace ns_BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_Clear

// @f4 0x141324eb0  game/script/BGSGameScriptObjectBindPolicy.cpp:576

// One stack of an inventory item.
struct InventoryStack {
    const void* const* vtable;
    uint32_t uiRefCount;
    uint32_t unk0C;
    InventoryStack* spNextStack;
    ExtraDataList* spExtra;      // +0x18
};

// Matches inventory stacks by their unique id.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* const* vtable;
    uint16_t usTargetID;         // +0x08

    bool CompareData(const InventoryStack& stack) const;
};

// True when the stack's extra data carries this functor's unique id.
bool UniqueIDCompareFunctor::CompareData(const InventoryStack& stack) const
{
    uint16_t stackID = 0;
    uint32_t baseID = 0;
    stack.spExtra->GetUniqueID(stackID, baseID);
    return stackID == usTargetID;
}

// @f4 0x141325020  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ObjectBindPolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ObjectBindPolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ObjectBindPolicy

// @f4 0x141325080  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_SimpleValue {
void BSFixedString_dtor(char*);
void BSScript_BoundScript_SimpleValue_dtor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry_BoundScript(layout::BSTScatterTableEntry_BSFixedString_SimpleValue* apEntry)
{
    apEntry->pNext = nullptr;
    BSScript_BoundScript_SimpleValue_dtor((reinterpret_cast<char*>(&apEntry->Value)));
    BSFixedString_dtor(reinterpret_cast<char*>(apEntry));
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_SimpleValue

// @f4 0x1413250b0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_Variable {
void BSFixedString_dtor(char*);
void BSScript_Variable_Cleanup(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_DestructEntry_Variable(layout::BSTScatterTableEntry_BSFixedString_Variable* apEntry)
{
    apEntry->pNext = nullptr;
    BSScript_Variable_Cleanup((reinterpret_cast<char*>(&apEntry->Value)));
    BSFixedString_dtor(reinterpret_cast<char*>(apEntry));
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_Variable

// @f4 0x141325190  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SimpleValue {
// BSScript::BoundScript::SimpleValue (24 bytes)
struct BSScript_BoundScript_SimpleValue {
    // BSScript::BoundScript::SimpleValue::~SimpleValue  // src: modding community (Buffout 4 PDB)
    void BSScript_BoundScript_SimpleValue_dtor();

    uint8_t bytes[24];
};
class ScrapHeap;

// BSTArray<BSScript::BoundScript::SimpleValue, BSScrapArrayAllocator>
struct BSScript_BoundScript_SimpleValueArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSScript_BoundScript_SimpleValueArrayScrap::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSScript_BoundScript_SimpleValue* ploc = &static_cast<BSScript_BoundScript_SimpleValue*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        ploc->BSScript_BoundScript_SimpleValue_dtor();
        ++ploc;
    }
}
}   // namespace ns_BSTArray_DestructItems_SimpleValue

// @f4 0x141325260  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy_2 {
struct BSTScatterTableKernel
{
    uint8_t unknown000[4];
    uint32_t uiSize;
    uint8_t unknown008[8];
    HashNode* pTerminator;
};

HashNode* BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy_2(BSTScatterTableKernel* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* presult = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->uiSize - 1) & aHashValue;
        HashNode* pentry = &apTable[bucket];
        if (pentry != NULL && pentry->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (pentry->key == target)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry != NULL && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptObjectBindPolicy_2

// @f4 0x1413252c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2 {
struct BSTScatterTableEntry
{
    void* Key;
    uint8_t unknown008[0x20];
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint8_t unknown000[0x4];
    uint32_t uiSize;
    uint8_t unknown008[0x8];
    BSTScatterTableEntry* pTerminator;
};

BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(BSTScatterTableKernel* map, BSTScatterTableEntry* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    BSTScatterTableEntry* presult = NULL;
    if (apTable != NULL)
    {
        uint32_t mask = map->uiSize - 1;
        BSTScatterTableEntry* pentry = &apTable[mask & aHashValue];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (pentry->Key == target)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            }
            while (pentry != NULL && pentry != map->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2

// @f4 0x141325320  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

struct BSTScatterTableEntry_BSFixedString_unsigned_int {
    const void *Key;
    uint64_t value;
    BSTScatterTableEntry_BSFixedString_unsigned_int *pNext;
};

struct BSTScatterTableBase {
    uint32_t unk000;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BSFixedString_unsigned_int *pTerminator;
    uint64_t unk018;
    BSTScatterTableEntry_BSFixedString_unsigned_int *pTable;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_uint(BSTScatterTableBase *table, const BSFixedString* aKey, uint32_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey->pData, 0);

    BSTScatterTableEntry_BSFixedString_unsigned_int *found = 0;
    BSTScatterTableEntry_BSFixedString_unsigned_int *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_BSFixedString_unsigned_int *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == reinterpret_cast<void*>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = *(uint32_t *)((uint8_t *)found + 8);

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_uint

// @f4 0x1413253c0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ObjectBindPolicy {
struct EntryKey
{
    const char* name;
};

struct ScriptEntryValue
{
    uint32_t uiSize;
    void* payload;
    void* inputType;
    void* outputType;
};

struct ScriptEntry
{
    EntryKey key;
    ScriptEntryValue value;
    ScriptEntry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* text, uint32_t seed);
void BSTSmallSharedArray_operator_assign_GameScript(ScriptEntryValue* destination, const ScriptEntryValue* source);

struct ScriptEntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeIndex;
    uint32_t reserved;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;

    const ScriptEntry* Find(const EntryKey& key, uint32_t hash) const
    {
        const ScriptEntry* found = 0;
        ScriptEntry* buckets = entries;
        if (buckets)
        {
            const ScriptEntry* entry = buckets + (hash & (capacity - 1));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.name == key.name)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableBase_GetAtImpl_ObjectBindPolicy(const ScriptEntryTable* table, const EntryKey& aKey, ScriptEntryValue& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey.name, 0);
    const ScriptEntry* entry = table->Find(aKey, hash);
    bool found = entry ? true : false;
    if (found)
        BSTSmallSharedArray_operator_assign_GameScript(&aValue, &entry->value);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ObjectBindPolicy

// @f4 0x141325460  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_GetErrorMsg {
class BSFixedString;
void BSFixedString_ctor_char(BSFixedString* str, const char* text);
BSFixedString* BSFixedString_operator_assign(BSFixedString* str, const BSFixedString* other);

// Interned engine string handle.  src: modding community
class BSFixedString
{
public:
    const char* pData;  // 00
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;  // initialization guard bits
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty_address();
int atexit_atonexit(void (*function)());

void BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call(void* owner, BSFixedString* name);

class NamedEntry
{
public:
    BSFixedString* GetName(BSFixedString* out);

    void* vtable;        // 00
    void* Functor;         // 08
    BSFixedString sCachedValue;  // 10
};

// src: reasoned name (returns the entry's name, resolving it from the owner while it is still empty)
BSFixedString* NamedEntry::GetName(BSFixedString* arMessage)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (sCachedValue.pData == BSFixedString_QEmptyString_empty.pData)
        BGSGameScriptObjectBindPolicy_lambda_033381a3_operator_call(Functor, &sCachedValue);
    return BSFixedString_operator_assign(arMessage, &sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_033381a3_GetErrorMsg

// @f4 0x1413254e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_GetErrorMsg {
// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* pData;
};

extern BSFixedString BSFixedString_QEmptyString_empty;        // the shared empty script string
extern const unsigned char str_empty[];// the "" literal the shared empty string is built from
extern unsigned BSFixedString_QEmptyString_local_static_guard;             // one-time-initialization guard of the shared empty string

// The captured lambda that formats the error message on first use. // src: PDB 1.10.155
struct ErrorFormatFunctor;

void BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(ErrorFormatFunctor* apFunctor, BSFixedString* apValue); // lambda operator()
void BSFixedString_ctor_char(BSFixedString* apString, const unsigned char* apSource);// BSFixedString::BSFixedString
void BSFixedString_operator_assign(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void atexit_atonexit(void (*apCallback)(void));                              // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                      // dynamic atexit destructor for 'empty'

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedErrorMessageImpl
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	ErrorFormatFunctor* Functor; // +0x08 the formatting lambda
	BSFixedString sCachedValue;  // +0x10 cached text
};

// CachedErrorMessageImpl::GetErrorMsg // src: PDB 1.10.155
// Formats the message into the cache the first time it is requested, then copies it out.
void BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_GetErrorMsg(CachedErrorMessageImpl* apError, BSFixedString* arMessage)
{
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	if (apError->sCachedValue.pData == BSFixedString_QEmptyString_empty.pData)
		BGSGameScriptObjectBindPolicy_lambda_172af002_operator_call(apError->Functor, &apError->sCachedValue);

	return BSFixedString_operator_assign(arMessage, &apError->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_172af002_GetErrorMsg

// @f4 0x141325560  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_83812416_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_83812416_GetErrorMsg

// @f4 0x1413255e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9ca7a24b_GetErrorMsg

// @f4 0x141325660  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_ba40e40a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ba40e40a_GetErrorMsg

// @f4 0x1413256e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_cf21a741_GetErrorMsg

// @f4 0x141325760  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_GetErrorMsg {
// Virtual slot 1 of CachedErrorMessageImpl<lambda> in BSScript::Internal.
// The shared message text is built once and cached in a process-wide slot;
// an exit callback releases it.  // src: RTTI (owner in the claim)

extern "C" {
    void BSFixedString_ctor_char(void* self, const char* text);
    void atexit_atonexit(void (__cdecl* function)(void));
    void BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call(void* owner, void* string);
    void BSFixedString_operator_assign(void* target, void* string);
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern void* BSFixedString_QEmptyString_empty;
    extern char atexit_BSFixedString_QEmptyString_empty_address;
}

struct CachedErrorMessageImpl {
    void* vtable;      // +0x00
    void* Functor;       // +0x08
    void* sCachedValue;     // +0x10
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_GetErrorMsg(CachedErrorMessageImpl* self, void* arMessage)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    if (self->sCachedValue == BSFixedString_QEmptyString_empty)
        BGSGameScriptObjectBindPolicy_lambda_d261d8e3_operator_call(self->Functor, &self->sCachedValue);
    BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d261d8e3_GetErrorMsg

// @f4 0x1413257e0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_GetErrorMsg {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_GetErrorMsg(MessageObject* object, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(arMessage, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ed07b502_GetErrorMsg

// @f4 0x141325860  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Variable {
struct BSTScatterTableEntry_BSFixedString_BSScript_Variable
{
    char field_0[0x18];
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pNext;
};


// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
BSTScatterTableEntry_BSFixedString_BSScript_Variable* BSTScatterTableKernel_GetNewEntry_Variable(HashTable* table, BSTScatterTableEntry_BSFixedString_BSScript_Variable* apTable)
{
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* presult = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            BSTScatterTableEntry_BSFixedString_BSScript_Variable* pentry = &apTable[table->freeCursor];
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        table->freeCount = count - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Variable

// @f4 0x1413258b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy {
namespace GameScript {
namespace ObjectBindPolicy {
// src: PC_PDB_2019 (GameScript::ObjectBindPolicy::QueuedObject)
struct QueuedObject;
}
}

// src: PC_PDB_2019 (BSTSmallSharedArray<T>): a count and either one inline element or a shared buffer.
template <class T>
class BSTSmallSharedArray
{
public:
    uint32_t uiSize;
    T*       pBuffer;
    void*    pInline[2];
};


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<K>)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<...>)
template <class K, class V, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy HashPolicyType;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::Entry Entry;

    Entry* GetNewEntry(Entry* apTable);

    uint32_t uiSize;       // 04
    uint32_t uiFree;       // 08
    uint32_t uiLastFree;   // 0c
    Entry*   pTerminator;  // 10
};

// src: PC_PDB_2019 0x1413258b0
template <class Traits>
typename BSTScatterTableKernel<Traits>::Entry* BSTScatterTableKernel<Traits>::GetNewEntry(Entry* apTable)
{
    Entry* presult = 0;
    if (uiFree > 0)
    {
        const uint32_t uimask = uiSize - 1;
        do
        {
            Entry* pentry = &apTable[uiLastFree = (uiLastFree - 1) & uimask];
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        --uiFree;
    }
    return presult;
}

typedef BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject> QueuedObjectArray;
template class BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, QueuedObjectArray, BSTScatterTableDefaultKVStorage> >, 8> >;
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ObjectBindPolicy

// @f4 0x141325910  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_SimpleValue {
// BSTScatterTableKernel_GetOccupied_SimpleValue: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Key;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    pNext;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_SimpleValue(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_SimpleValue

// @f4 0x141325930  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_ObjectBindPolicy {
// BSTScatterTableKernel_GetOccupied_GameScript: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Key;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    pNext;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_GameScript(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_ObjectBindPolicy

// @f4 0x141325950  bsscript/BSScriptStructTypeInfo.h:118
namespace ns_BSScript_StructTypeInfo_GetVariableIndex {
// src: PC_PDB_2019 0x141325950
// Game/Script/BGSGameScriptObjectBindPolicy.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& kOther) const { return pData == kOther.pData; }

    void* pData;  // BSStringPool::Entry*
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};


template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class ObjectTypeInfo;

    class IComplexType
    {
    public:
        virtual ~IComplexType();

        unsigned int uiRefCount;
    };

    class StructTypeInfo : public IComplexType
    {
    public:
        struct StructVar;
        enum LinkValidState
        {
        };

        unsigned int GetVariableIndex(const BSFixedString& asName) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pContainingObjTypeInfo;
        BSTArray<StructVar, BSTArrayHeapAllocator> VariablesA;
        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> VarNameIndexMap;
        LinkValidState eLinkedValid;
    };
}

unsigned int BSScript::StructTypeInfo::GetVariableIndex(const BSFixedString& asName) const
{
    unsigned int uiIndex = 0xFFFFFFFF;
    VarNameIndexMap.GetValue(asName, uiIndex);
    return uiIndex;
}
}   // namespace ns_BSScript_StructTypeInfo_GetVariableIndex

// @f4 0x141325aa0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve {
// BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 16-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_InitialReserve

// @f4 0x141325b20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_unsigned_int64_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_unsigned_int64_BSTArrayHeapAllocator_MoveItems

// @f4 0x141325b50  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_SimpleValue {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SimpleValue()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SimpleValue

// @f4 0x141325b60  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Variable {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Variable()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Variable

// @f4 0x141325b70  bsscript/BSScriptBoundScript.h:69
namespace ns_BSScript_BoundScript_SimpleValue_QDiffType {
struct SimpleValue {
    uint16_t unk00;
    int16_t unk02;
    int QDiffType();
};

int SimpleValue::QDiffType() {
    return unk02;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_QDiffType

// @f4 0x141325b80  bsscript/BSScriptBoundScript.h:258
namespace ns_BSScript_MergedBoundScript_QHasData {
struct MergedBoundScript
{
    uint64_t pkChildScript;
    uint64_t pkParentScript;
    bool QHasData();
};

bool MergedBoundScript::QHasData()
{
    if (pkChildScript == 0 && pkParentScript == 0)
        return false;
    return true;
}
}   // namespace ns_BSScript_MergedBoundScript_QHasData

// @f4 0x141325ba0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x141325bb0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_SimpleValue(void* value)
{
    return value;
}

// @f4 0x141325bc0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QKey(void* value)
{
    return value;
}

// @f4 0x141325bd0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_ObjectBindPolicy(void* value)
{
    return value;
}

// @f4 0x141325be0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSFixedString_uint(void* value)
{
    return value;
}

// @f4 0x141325bf0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_SimpleValue(void* value)
{
    return value;
}

// @f4 0x141325c00  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_Variable(void* value)
{
    return value;
}

// @f4 0x141325c10  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_ObjectBindPolicy(void* value)
{
    return value;
}

// @f4 0x141325c20  bsscript/BSScriptStructTypeInfo.h:87
namespace ns_BSScript_StructTypeInfo_QName {
struct StructTypeInfo {
    uint64_t unk00;
    uint64_t unk08;
    void* sName;
    void* QName();
};

void* StructTypeInfo::QName() {
    return &sName;
}
}   // namespace ns_BSScript_StructTypeInfo_QName

// @f4 0x141325c30  game/script/BGSGameScriptObjectBindPolicy.cpp:151
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int uiNonConvertedProperties;
};
int GameScript_ConvertPropertyFunctor_QNonConvertedProperties(const UnknownRecord* record)
{
    return record->uiNonConvertedProperties;
}

// @f4 0x141325c40  bsscript/BSScriptBoundScript.h:172
// src: reasoned - returns a 32-byte record address after a 24-byte prefix.
unsigned char* GetRecord32Address(unsigned char* base, unsigned int index)
{
    return base + (static_cast<unsigned __int64>(index) * 32 + 24);
}

// @f4 0x141325c50  bsscript/BSScriptBoundScript.h:166
struct Record
{
    unsigned int uiRefCount;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
};
unsigned int BSScript_BoundScript_QPropertyCount(const Record* record)
{
    return record->unk10 >> 0x3u;
}

// @f4 0x141325c60  bscore/bstsmallsharedarray.h:228
void* BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_QPtr_BGSGameScriptObjectBindPolicy(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}

// @f4 0x141325c70  bscore/bstsmallsharedarray.h:235
void* BSTSmallSharedArray_GameScript_ObjectBindPolicy_QueuedObject_QPtr_BGSGameScriptObjectBindPolicy_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}

// @f4 0x141325c80  bsscript/BSScriptStruct.h:52
namespace ns_BSScript_Struct_QStructType {
struct StructTypeInfo
{
    virtual ~StructTypeInfo();

    long uiRefCount;
};

struct Struct
{
    uint8_t unk00[0x10];
    StructTypeInfo* pType;
    void QStructType(StructTypeInfo** slot);
};

void Struct::QStructType(StructTypeInfo** arType)
{
    StructTypeInfo* incoming = pType;
    StructTypeInfo* previous = *arType;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);

        *arType = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            delete previous;
    }
}
}   // namespace ns_BSScript_Struct_QStructType

// @f4 0x141325cb0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_SimpleValue {
// Returns the address of a global object. Name unknown.
extern char BSTScatterTableKernel_deadbeef_SimpleValue;

void* BSTScatterTableKernel_QTerminatorAddr_SimpleValue()
{
    return &BSTScatterTableKernel_deadbeef_SimpleValue;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_SimpleValue

// @f4 0x141325cc0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Variable {
extern char BSTScatterTableKernel_deadbeef_Variable;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Variable() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Variable() const
{
    return &BSTScatterTableKernel_deadbeef_Variable;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Variable

// @f4 0x141325cd0  bsscript/BSScriptBoundScript.h:151
namespace ns_BSScript_BoundScript_QType {
struct BoundScript {
    uint64_t unk00;
    void* sType;
    void* QType();
};

void* BoundScript::QType() {
    return &sType;
}
}   // namespace ns_BSScript_BoundScript_QType

// @f4 0x141325ce0  bsscript/BSScriptBoundScript.h:68
unsigned short BSScript_BoundScript_SimpleValue_QType(const unsigned short* value)
{
    return *value;
}

// @f4 0x141325cf0  bsscript/bsscripttypetraitsstruct.inl:113
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_TypeTraits_QTypeInfo_BSTSmartPointer(char* p0)
{
    *reinterpret_cast<char**>(p0) = 0;
    *reinterpret_cast<uint32_t*>(p0) = 0x7;
    return p0;
}

// @f4 0x141325d10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QValue {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_QValue

// @f4 0x141325d20  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_SimpleValue {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x18];
};

void* BSTScatterTableDefaultKVStorage_QValue_SimpleValue(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_SimpleValue

// @f4 0x141325d30  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSScript_Variable_QValue

// @f4 0x141325d40  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_ObjectBindPolicy {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x20];
};

void* BSTScatterTableDefaultKVStorage_QValue_ObjectBindPolicy(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_ObjectBindPolicy

// @f4 0x141325d50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedString_uint {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_BSFixedString_uint(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedString_uint

// @f4 0x141325d60  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_SimpleValue {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x18];
};

void* BSTScatterTableEntry_QValue_SimpleValue(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_SimpleValue

// @f4 0x141325d70  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_Variable {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Variable(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Variable

// @f4 0x141325d80  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ObjectBindPolicy {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x20];
};

void* BSTScatterTableEntry_QValue_ObjectBindPolicy(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ObjectBindPolicy

// @f4 0x141325d90  bsscript/BSScriptStruct.h:142
namespace ns_BSScript_Struct_QVariables {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSScript_Struct_QVariables(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSScript_Struct_QVariables

// @f4 0x141325da0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Variable {
// BSTScatterTableBase_Rehash_Variable: grows a scatter table keyed by 64-bit values: allocates twice as many entries (8 for an empty table)
// from the table's allocator, marks them all free, re-inserts every entry in use from the old block, then returns
// the old block to the allocator. The table is a private stand-in of BSTScatterTable (field names after CommonLibF4
// BSTHashMap.h) until include/ has the type.

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class TableAllocator;

void* ScrapHeap_Allocate(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block
void ScrapHeap_Deallocate(TableAllocator* allocator, void* block);                          // frees a block

class BSTScatterTableBase
{
public:
    struct Pair
    {
        uint64_t Key;
        uint8_t unknown008[0x10];
    };

    struct Entry
    {
        Pair pair;
        Entry* pNext;
    };

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(Entry* table, uint32_t hash, const Pair& pair);   // inserts into a table with room
    void BSTScatterTableBase_Rehash_Variable();

    unsigned char unknown000[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;  // ends every chain
    TableAllocator* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_Rehash_Variable()
{
    uint32_t uioldsize = uiSize;
    Entry* poldTable = pTable;
    uint32_t uinewsize = uioldsize ? uioldsize * 2 : 8;
    Entry* newEntries = static_cast<Entry*>(ScrapHeap_Allocate(pThreadScrapHeap, uinewsize * sizeof(Entry), 0x10));
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = uinewsize; count; --count)
        {
            entry->pNext = 0;
            ++entry;
        }
    }
    if (poldTable)
    {
        Entry* entry = poldTable;
        while (uioldsize--)
        {
            if (entry->pNext)
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(pTable, HashKey(entry->pair.Key), entry->pair);
            ++entry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Variable

// @f4 0x141325e70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ObjectBindPolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned __int64 Key;
    void* Value[4];
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_ObjectBindPolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(Table_BSTScatterTableBase_Rehash_ObjectBindPolicy* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_ObjectBindPolicy(Table_BSTScatterTableBase_Rehash_ObjectBindPolicy* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ObjectBindPolicy

// @f4 0x141325f80  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Struct_Release {
class MemoryManager;

struct Struct {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSScript_Struct_dtor(Struct* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(Struct* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        BSScript_Struct_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSScript_Struct_Release

// @f4 0x141325ff0  bscore/BSTArray.inl:1040
void BSTArray_unsigned_int64_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x141326050  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_ObjectBindPolicy {
// Callees bound to their own addresses, declared with the signatures used here.
void BSCRC32_GenerateCRC_uint64(int* out, const void* key, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(void* object, const void* value, int code, void* owner, void** result);

// A command entry carries a target pointer at offset 0x20.
struct CommandRecord {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    const void* target;
};

struct Container {
    void* unk00;
    CommandRecord command;
};

struct Source {
    const void* key;
};

// Resolve a source's code, then dispatch the command with the caller's value.
void BSTHashMapBase_RemoveAt_ObjectBindPolicy(Container* container, Source* aKey, void* value) {
    CommandRecord* cmd = &container->command;
    int code;
    BSCRC32_GenerateCRC_uint64(&code, aKey->key, 0);

    __declspec(align(16)) void* result = value;
    BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(cmd, cmd->target, code, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ObjectBindPolicy

// @f4 0x1413260b0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_GameScript {
void BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_GameScript(void* object, void* apTable, void* auiHashValue, void* aKey, void* aValue)
{
    void* functor = aValue;
    BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(object, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_GameScript

// @f4 0x1413260e0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy {
// BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ObjectBindPolicy(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ObjectBindPolicy

// @f4 0x141326190  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2 {
struct BSTScatterTableEntry_BSFixedString_BSScript_Variable
{
    uint64_t Key;
    uint64_t Value[2];
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry_BSFixedString_BSScript_Variable* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_BSScript_Variable* entries)
{
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry_BSFixedString_BSScript_Variable* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(BSTScatterTableKernel* table, BSTScatterTableEntry_BSFixedString_BSScript_Variable* entries, uint32_t auiHashValue, const BSTScatterTableEntry_BSFixedString_BSScript_Variable* apEntry)
{
    if (entries) {
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
    BSTScatterTableEntry_BSFixedString_BSScript_Variable* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2

// @f4 0x141326330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2 {
extern "C" uint32_t __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct BSTScatterTableEntry {
    uint64_t Key;
    uint8_t Value[0x20];
    BSTScatterTableEntry* pNext;
};


class BSTScatterTableKernel {
public:
    uint32_t unk0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    // src: reasoned name
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const BSTScatterTableEntry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool BSTScatterTableKernel::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry) {
    if (entries) {
        uint32_t mask = uiSize - 1;
        BSTScatterTableEntry* slot = entries + (auiHashValue & mask);
        if (!slot->pNext) {
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->pNext = pTerminator;
            --uiFree;
            return true;
        }
        BSTScatterTableEntry* freeSlot = 0;
        if (uiFree) {
            do {
                uiLastFree = (uiLastFree - 1) & mask;
                BSTScatterTableEntry* cand = entries + uiLastFree;
                if (!cand->pNext) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --uiFree;
        }
        uint32_t bh;
        BSCRC32_GenerateCRC_uint64(&bh, slot->Key, 0);
        BSTScatterTableEntry* head = entries + (bh & (uiSize - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), apEntry, sizeof(*slot));
            freeSlot->pNext = slot->pNext;
            slot->pNext = freeSlot;
        } else {
            BSTScatterTableEntry* prev = head;
            while (prev->pNext != slot) {
                prev = prev->pNext;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->pNext = freeSlot;
            memcpy_s(slot, sizeof(*slot), apEntry, sizeof(*slot));
            slot->pNext = pTerminator;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2

// @f4 0x1413264d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Variable(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_Variable(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BGSGameScriptObjectBindPolicy_2

// @f4 0x141326560  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ObjectBindPolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ObjectBindPolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BGSGameScriptObjectBindPolicy_2

// @f4 0x142ad3450  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptObjectBindPolicy[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptObjectBindPolicy()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptObjectBindPolicy, 0);
}

// @f4 0x142ad3460  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptObjectBindPolicy {
extern float fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
extern float fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptObjectBindPolicy()
{
    fBS2HkScaleSC_BGSGameScriptObjectBindPolicy = 1.0f / fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3480  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptObjectBindPolicy, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad34b0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy {
extern unsigned char sEmptyStateNameC_BGSGameScriptObjectBindPolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptObjectBindPolicy, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad34e0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptObjectBindPolicy, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3510  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptObjectBindPolicy, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3540  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy {
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad3570  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptObjectBindPolicy {
extern float fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
extern float vBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptObjectBindPolicy()
{
	vBS2HkScaleSC_BGSGameScriptObjectBindPolicy = fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy = fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy = fBS2HkScaleSC_BGSGameScriptObjectBindPolicy;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptObjectBindPolicy

// @f4 0x142ad35a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptObjectBindPolicy {
extern float fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
extern float vHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptObjectBindPolicy()
{
	vHk2BSScaleSC_BGSGameScriptObjectBindPolicy = fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptObjectBindPolicy = fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptObjectBindPolicy = fHk2BSScaleSC_BGSGameScriptObjectBindPolicy;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7470
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptObjectBindPolicy()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bf7500
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7510
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7520
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7530
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptObjectBindPolicy

// @f4 0x142bf7540
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptObjectBindPolicy
