// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include <type_traits>
#include <memory>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Actor.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "BSScript_IVirtualMachine.h"
#include <stdlib.h>
#include "BSScrapArray.h"

// @f4 0x1413fb5d0
namespace ns_BGSTESObjectREFRBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectREFRBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_3917b636_operator_call

// @f4 0x1413fb620
namespace ns_BGSTESObjectREFRBindings_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectREFRBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_4b841932_operator_call

// @f4 0x1413fb6b0
namespace ns_BGSTESObjectREFRBindings_lambda_be147a70_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTESObjectREFRBindings_lambda_be147a70_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_be147a70_operator_call

// @f4 0x1413fb6e0
namespace ns_BGSTESObjectREFRBindings_lambda_bfaea952_operator_call {
// Appends one element to a BSTArray-like container. src: callee's use of BSTArrayBase::AddUninitialized
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* array, const void* element);

// Appends an element to the container held by the wrapper. src: reasoned name
uint32_t ScrapArrayOwnerAppend(void** owner, const void* element)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner, element);
    return true;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_bfaea952_operator_call

// @f4 0x1413fb700
namespace ns_GameScript_GetItemCount {
struct Inventory;
struct ScriptVM;

struct Form {};
struct ObjectReference : Form {};

Inventory* TESObjectREFR_HasContainer(ObjectReference* reference);
bool TESObjectREFR_GetItemCount(ObjectReference* reference, int32_t* count, Form* item, bool countOptions);
void GameScript_LogFormError_TESForm(Form* form, const char* message, ScriptVM* vm, uint32_t stackId, uint32_t severity);

int32_t GameScript_GetItemCount(ObjectReference* container, Form* item, bool countOptions,
                    ScriptVM* vm, uint32_t stackId)
{
    int32_t count = 0;
    if (!TESObjectREFR_HasContainer(container))
        GameScript_LogFormError_TESForm(container, "is not a container", vm, stackId, 2);
    else if (!TESObjectREFR_GetItemCount(container, &count, item, countOptions))
        GameScript_LogFormError_TESForm(item, "is not a valid inventory item", vm, stackId, 2);
    return count;
}
}   // namespace ns_GameScript_GetItemCount

// @f4 0x1413fb7a0
namespace ns_GameScript_DeleteRefr {
uint8_t TESObjectREFR_GetRefPersists();
char* TESObjectREFR_GetHandle(char*, uint64_t*);
void DeferredDeleter_Add_BSPointerHandle(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_DeleteRefr(char* arg0)
{
    uint64_t out1;
    if (arg0 != 0) {
        uint8_t result1 = TESObjectREFR_GetRefPersists();
        if (result1 == 0) {
            char* result2 = TESObjectREFR_GetHandle(arg0, &out1);
            DeferredDeleter_Add_BSPointerHandle(result2);
        }
    }
}
}   // namespace ns_GameScript_DeleteRefr

// @f4 0x1413fb7e0
namespace ns_GameScript_FindInventoryObj {
class TESContainer {
public:
    void ForEachContainerObject(const void* visitor);
};
class TESObjectCELL;
struct LOADED_REF_DATA;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
    struct Event;
}

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

// src: PC_PDB_2019 and the inventory traversal
class ExtraDataList {
public:
    void GetUniqueID(unsigned short& uniqueID, unsigned int& baseID) const throw();  // Q14: The lookup runs without an exception frame.
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

private:
    T* ptr;
};

// src: PC_PDB_2019 iterator return type
namespace BSContainer {
    enum ForEachResult {
        kContinue,
        kStop
    };
}

// src: PC_PDB_2019 iterator type
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* position) : position(position) {}

    const T& operator*() const { return *position; }
    bool operator!=(const BSTArrayConstIterator& other) const { return position != other.position; }

    BSTArrayConstIterator& operator++() {
        ++position;
        return *this;
    }

private:
    const T* position;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }

    template <class Visitor>
    void ForEach(const Visitor& visit) const {
        for (const T& item : *this) {
            if (visit(item) == BSContainer::kStop) {
                break;
            }
        }
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

class BSHandleRefObject : public NiRefObject {};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    unsigned int owningThread;
    unsigned int lockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    class Stack : public NiRefObject {
    public:
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtraData;
    };

    static BGSInventoryItem& GetScratchItem();

    template <class Visitor>
    void ForEachStack(const Visitor& visit) const {
        const Stack* stack = spStackData.get();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (result == BSContainer::kContinue) {
            if (!stack) {
                break;
            }
            result = visit(*stack);
            stack = stack->spNextStack.get();
        }
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    BSTArray<BGSInventoryItem> items;
    float cachedWeight;
    unsigned int ownerHandle;
    mutable BSReadWriteLock rwLock;

    template <class Visitor>
    void ForEach(const Visitor& visit) const {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(rwLock);
        items.ForEach(visit);
    }
};

// src: PC_PDB_2019 layout
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    std::aligned_storage<48, 8>::type data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;

    TESContainer* TESObjectREFR_HasContainer() const;

    template <class Visitor>
    void ForEachInventoryItem(const Visitor& visit) const {
        if (BGSInventoryList* inventory = pInventoryList) {
            inventory->ForEach(visit);
        } else if (TESContainer* container = TESObjectREFR_HasContainer()) {
            struct ContainerObjectSearch {
                BGSInventoryItem& scratchItem;
                const Visitor& search;
            };
            const ContainerObjectSearch fallback = {BGSInventoryItem::GetScratchItem(), visit};
            container->ForEachContainerObject(&fallback);
        }
    }
};

namespace GameScript {
namespace {

// src: reasoned from the unique ID search
struct InventoryObjectSearch {
    unsigned short uniqueID;
    TESBoundObject*& object;
    unsigned int& stackID;
    bool& found;

    InventoryObjectSearch(unsigned short uniqueID, TESBoundObject*& object, unsigned int& stackID, bool& found)
        : uniqueID(uniqueID), object(object), stackID(stackID), found(found) {}

    struct StackSearch {
        unsigned short targetID;
        bool& matched;
        unsigned int& index;

        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
            const ExtraDataList* extraData = stack.spExtraData.get();
            unsigned short stackUniqueID = 0;
            unsigned int baseID = 0;
            extraData->GetUniqueID(stackUniqueID, baseID);
            if (stackUniqueID == targetID) {
                matched = true;
            } else {
                ++index;
            }
            return matched ? BSContainer::kStop : BSContainer::kContinue;
        }
    };

    BSContainer::ForEachResult operator()(const BGSInventoryItem& item) const {
        unsigned int stackIDInItem = 0;
        const StackSearch visit = {uniqueID, found, stackIDInItem};
        item.ForEachStack(visit);
        if (found) {
            object = item.pObject;
            stackID = stackIDInItem;
        }
        return object ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1413fb7e0
bool FindInventoryObj(const TESObjectREFR& arContainer, unsigned short ausUniqueID,
                      TESBoundObject*& arpBoundObj, unsigned int& aruiStackID) {
    bool bretVal = false;
    arContainer.ForEachInventoryItem(InventoryObjectSearch(ausUniqueID, arpBoundObj, aruiStackID, bretVal));
    return bretVal;
}

}  // namespace
}  // namespace GameScript
}   // namespace ns_GameScript_FindInventoryObj

// @f4 0x1413fb990
namespace ns_BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call {
class ExtraDataList
{
public:
    void GetUniqueID(uint16_t& id, uint32_t& flags) const;
};

struct UniqueId { uint16_t id; uint32_t flags; };

struct Node
{
    char pad00[0x10];
    Node* next;             // 0x10
    ExtraDataList* extra;   // 0x18
};

struct Container
{
    void* first;            // 0x00
    Node* head;             // 0x08
};

struct FindFunctor
{
    int BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call(Container* container);

    uint16_t id;            // 0x00
    void** outFirst;        // 0x08
    int* outIndex;          // 0x10
    bool* found;            // 0x18
};

int FindFunctor::BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call(Container* container)
{
    uint16_t wanted = id;
    bool* flag = found;
    int index = 0;
    Node* node = container->head;
    do
    {
        if (!node)
            break;
        ExtraDataList* extra = node->extra;
        uint16_t uid = 0;
        uint32_t flags = 0;
        extra->GetUniqueID(uid, flags);
        if (uid == wanted)
            *flag = true;
        else
            ++index;
        node = node->next;
    } while (!*flag);
    if (*found)
    {
        *outFirst = container->first;
        *outIndex = index;
    }
    return *outFirst == 0;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call

// @f4 0x1413fba60
namespace ns_BGSTESObjectREFRBindings_lambda_47568879_operator_call {
void ExtraDataList_GetUniqueID(char*, uint16_t*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSTESObjectREFRBindings_lambda_47568879_operator_call(char* arg0, char* arg1)
{
    uint16_t out1;
    uint32_t out2;
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1 = 0;
    out2 = 0;
    ExtraDataList_GetUniqueID(value1, &out1, &out2);
    uint16_t value3 = *reinterpret_cast<uint16_t*>(arg0);
    uint16_t value4 = out1;
    if (value4 == value3) {
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        *reinterpret_cast<uint8_t*>(value6) = 1;
    } else {
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        *reinterpret_cast<uint32_t*>(value5) += 1;
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0x10));
    uint8_t value9 = *reinterpret_cast<uint8_t*>(value8);
    bool value10 = value9 == 0;
    return value10;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_47568879_operator_call

// @f4 0x1413fbf20
namespace ns_BGSTESObjectREFRBindings_lambda_535f721e_operator_call {
void TESLeveledList_AddCalcedObject(char*, char*, uint32_t, uint32_t, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSTESObjectREFRBindings_lambda_535f721e_operator_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(arg1))[46](arg1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
            uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
            char* value5 = *reinterpret_cast<char**>(arg0);
            TESLeveledList_AddCalcedObject(value5, arg1, value4, 0, 0, 0);
        }
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_535f721e_operator_call

// @f4 0x1413fbf90
namespace ns_BGSTESObjectREFRBindings_lambda_b3309bff_operator_call {
struct BGSTESObjectREFRBindings_lambda_b3309bff_operator_call_A;
struct BGSTESObjectREFRBindings_lambda_b3309bff_operator_call_B;
bool ActorUtils_ShouldRedressForObject(BGSTESObjectREFRBindings_lambda_b3309bff_operator_call_A* a, BGSTESObjectREFRBindings_lambda_b3309bff_operator_call_B* b);

// Reasoned: predicate; true when the two do not match.
int32_t BGSTESObjectREFRBindings_lambda_b3309bff_operator_call(BGSTESObjectREFRBindings_lambda_b3309bff_operator_call_A*** a, BGSTESObjectREFRBindings_lambda_b3309bff_operator_call_B** b)
{
    return !ActorUtils_ShouldRedressForObject(**a, *b);
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_b3309bff_operator_call

// @f4 0x1413fc6c0
namespace ns_GameScript_AddItemFunctor_SaveImpl {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0, kFailed = 1 };
class StreamBuffer {
public:
    char header[16];
    char* pCurrent;
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual BSStorageDefs::ErrorCode WriteBytes(uint64_t size, const void* data);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode eError = PrepareStreamBuffer(sizeof(T));
            if (eError != BSStorageDefs::kNone)
                return eError;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            *(T*)pBuffer->pCurrent = aValue;
            pBuffer->pCurrent += sizeof(T);
            return BSStorageDefs::kNone;
        }
        return WriteBytes(sizeof(T), &aValue);
    }

    char intrusiveBase[8];
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);
};

template <int A, int B> class BSUntypedPointerHandle { public: unsigned int h; };
template <class T, class U> class BSPointerHandle { public: unsigned int h; };
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace GameScript {
bool SaveObjectReferenceHandle(BSStorage& arStorage, const ObjectRefHandle& ahRefr);
bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);
}

class FunctorBase {
public:
    virtual ~FunctorBase();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    char base[8];
};

namespace GameScript {
namespace {

class AddItemFunctor : public FunctorBase {
public:
    virtual bool SaveImpl(BSStorage& arStorage) const;

    ObjectRefHandle hRefr;
    unsigned int uiFormID;
    unsigned int uiCount;
    unsigned short usFlags;
    unsigned char ucFlag;
};

// src: PC_PDB_2019 0x1413fc6c0
bool AddItemFunctor::SaveImpl(BSStorage& arStorage) const
{
    if (SaveObjectReferenceHandle(arStorage, hRefr) && WriteFormIDToSave(arStorage, uiFormID) &&
        arStorage.Write<unsigned short>(usFlags) == BSStorageDefs::kNone &&
        arStorage.Write<unsigned int>(uiCount) == BSStorageDefs::kNone &&
        arStorage.Write<bool>(ucFlag != 0) == BSStorageDefs::kNone)
        return true;
    return false;
}

}
}
}   // namespace ns_GameScript_AddItemFunctor_SaveImpl

// @f4 0x1413fc830
namespace ns_GameScript_AddItemFunctor_LoadImpl {
// GameScript::`anonymous namespace'::AddItemFunctor::LoadImpl
// src: PC_PDB_2019 0x1413fc830
namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const; // slot 4
    template <class T> bool Load(T& arValue) const
    {
        T kValue;
        if (Read(sizeof(T), (char*)&kValue) != BSStorageDefs::kSuccess)
            return false;
        arValue = kValue;
        return true;
    }
    volatile long iRefCount;
};

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long iRefCount; // +0x08
    };
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM; // +0xb0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM; // GameVM::pinstanceS

namespace GameScript {

bool LoadObjectReferenceHandle(const BSStorage& aStorage, BSPointerHandle<TESObjectREFR>& arHandle, bool& arDataValid);
bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& arFormID);

class DelayFunctor
{
public:
    virtual ~DelayFunctor();
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
    volatile long iRefCount;
    unsigned int uiStackID;
};

namespace {

class AddItemFunctor : public DelayFunctor
{
public:
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
    BSPointerHandle<TESObjectREFR> hTarget;            // +0x10
    unsigned int uiItemID;                             // +0x14
    unsigned int uiCount;                              // +0x18
    unsigned short usExtra;                            // +0x1c
    bool bSilent;                                      // +0x1e
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // +0x20
};

bool AddItemFunctor::LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid)
{
    bool bResult = LoadObjectReferenceHandle(aStorage, hTarget, arDataValid) && ReadFormIDFromSave(aStorage, uiItemID);
    if (aScriptSaveVersion >= 7)
        bResult = bResult && aStorage.Load(usExtra);
    else
        usExtra = 0;
    bResult = bResult && aStorage.Load(uiCount);
    unsigned char ucSilent = 0;
    bResult = bResult && aStorage.Load(ucSilent);
    bSilent = ucSilent != 0;
    spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
    return bResult;
}

}

}
}   // namespace ns_GameScript_AddItemFunctor_LoadImpl

// @f4 0x1413fd3b0
namespace ns_BGSTESObjectREFRBindings_lambda_740c9704_operator_call {
// src: PC_PDB_2019 0x1413fd3b0 (declaration types; members are read and written at byte offsets)

uint32_t TESObjectREFR_GetKeywordItemCount(uint8_t*, uint8_t*, int32_t, bool, uint8_t*);
uint32_t AddUnique_TESForm_BSScrapArrayAllocator(uint8_t*, uint8_t*);
uint32_t BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent(uint8_t*, uint8_t*);
void TESObjectREFR_GetComponentItems(uint8_t*, uint8_t*, uint8_t*);

uint32_t BGSTESObjectREFRBindings_lambda_740c9704_operator_call(uint8_t* a0, uint64_t a1)
{
    uint8_t* a1_in = (uint8_t*)a1;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint8_t* v5;
    uint8_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint32_t r4;
    uint64_t t5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint32_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t r13;
    uint8_t* t14;
    uint64_t t15;
    a1 = (uint64_t)a1_in;
    if (((uint64_t)a1_in != (uint64_t)0)) {
        t0 = *(uint8_t*)(a1_in + 0x1a);
        if (((uint8_t)t0 == (uint8_t)0x4)) {
            t1 = *(uint64_t*)(a0);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
            if ((t2 != (uint64_t)0)) {
                t3 = *(uint64_t*)(a0 + 0x8);
                r4 = TESObjectREFR_GetKeywordItemCount((uint8_t*)t2, a1_in, 0, false, (uint8_t*)t3);
                v0 = (uint64_t)r4;
            } else {
                v0 = t1;
            }
            t5 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)((uint8_t*)(uint8_t*)t5) = (uint8_t)0x1;
            v4 = t5;
        } else {
            if (((uint8_t)t0 == (uint8_t)0x8)) {
                t6 = *(uint64_t*)(a0);
                t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t6);
                if ((t7 != (uint64_t)0)) {
                    t8 = *(uint64_t*)(a0 + 0x8);
                    TESObjectREFR_GetComponentItems((uint8_t*)t7, a1_in, (uint8_t*)t8);
                    t9 = *(uint64_t*)(a0 + 0x18);
                    r10 = BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent((uint8_t*)t9, a1_in);
                    v1 = (uint64_t)r10;
                } else {
                    v1 = t6;
                }
                t11 = *(uint64_t*)(a0 + 0x10);
                *(uint8_t*)((uint8_t*)(uint8_t*)t11) = (uint8_t)0x1;
                v3 = t11;
            } else {
                t12 = *(uint64_t*)(a1_in);
                r13 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x170))(a1_in);
                t14 = *(uint8_t**)((uint8_t*)(uint8_t*)t12 + 0x170);
                if (((uint8_t)r13 != (uint8_t)0x0)) {
                    AddUnique_TESForm_BSScrapArrayAllocator((uint8_t*)*(uint64_t*)(a0 + 0x8), (uint8_t*)&a1);
                    t15 = *(uint64_t*)(a0 + 0x10);
                    *(uint8_t*)((uint8_t*)(uint8_t*)t15) = (uint8_t)0x1;
                    v2 = t15;
                } else {
                    v2 = (uint64_t)0;
                }
                v3 = v2;
            }
            v4 = v3;
        }
        v5 = a1_in;
    } else {
        v5 = 0;
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_740c9704_operator_call

// @f4 0x1413fd730
namespace ns_GameScript_RemoveItemFunctor_SaveImpl {
// The memory block a save stream writes into directly.
struct SaveBuffer {
    char* begin;    // 00
    char* end;      // 08
    char* cursor;   // 10
};

struct SaveStream;

int BSStorage_PrepareStreamBuffer(SaveStream* stream, size_t size);

// A save-game output stream: writes go straight into the buffer when it is attached, else through Write.
struct SaveStream {
    virtual ~SaveStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int Write(size_t size, const void* data);

    void* unk08;            // 08
    SaveBuffer* buffer;     // 10
    bool direct;            // 18

    template <class T>
    int WriteValue(const T& value)
    {
        if (direct && buffer) {
            int error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (error != 0)
                return error;
            SaveBuffer* block = buffer;
            *reinterpret_cast<T*>(block->cursor) = value;
            block->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }
};

bool GameScript_SaveObjectReferenceHandle(SaveStream* stream, const void* id);
bool GameScript_WriteFormIDToSave(SaveStream* stream, uint32_t value);

struct SavedRecord {
    void* unk00;        // 00
    void* unk08;        // 08
    void* unk10;        // 10
    uint32_t unk18;     // 18
    uint32_t unk1c;     // 1c
    uint32_t unk20;     // 20
    uint32_t unk24;     // 24
    uint16_t unk28;     // 28
    uint8_t unk2a;      // 2a

    bool GameScript_RemoveItemFunctor_SaveImpl(SaveStream* stream);
};

bool SavedRecord::GameScript_RemoveItemFunctor_SaveImpl(SaveStream* stream)
{
    if (!GameScript_SaveObjectReferenceHandle(stream, &unk18) || !GameScript_SaveObjectReferenceHandle(stream, &unk1c) || !GameScript_WriteFormIDToSave(stream, unk20))
        return false;
    {
        uint16_t value = unk28;
        if (stream->WriteValue(value) != 0)
            return false;
    }
    {
        uint32_t value = unk24;
        if (stream->WriteValue(value) != 0)
            return false;
    }
    {
        bool value = unk2a != 0;
        if (stream->WriteValue(value) != 0)
            return false;
    }
    return true;
}
}   // namespace ns_GameScript_RemoveItemFunctor_SaveImpl

// @f4 0x1413fd8b0
namespace ns_GameScript_RemoveItemFunctor_LoadImpl {
// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown_Object {
public:
    virtual ~Unknown_Object();

    uint32_t refCount;
};

// Holds a counted reference to an Unknown_Object.
class Unknown_Ptr {
public:
    Unknown_Ptr& operator=(Unknown_Object* other)
    {
        Unknown_Object* old = object;
        if (other != old) {
            if (other) {
                _InterlockedIncrement(reinterpret_cast<long*>(&other->refCount));
            }
            object = other;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount))) {
                delete old;
            }
        }
        return *this;
    }

    Unknown_Object* object;
};

// The save-game buffer the record is read from.
class Unknown_Buffer {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int32_t Read(uint32_t size, void* out);

    template <class T>
    bool ReadValue(T* out)
    {
        T value;
        if (Read(sizeof(T), &value) != 0) {
            return false;
        }
        *out = value;
        return true;
    }
};

// The global whose object at 0xB0 the record keeps.
struct Unknown_Global {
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
    Unknown_Object* unkB0;
};

class Unknown_Arg;

extern Unknown_Global* BSTSingletonSDMBase_pinstanceS_GameVM;
bool GameScript_LoadObjectReferenceHandle(Unknown_Buffer* buffer, uint32_t* value, Unknown_Arg* arg);
bool GameScript_ReadFormIDFromSave(Unknown_Buffer* buffer, uint32_t* value);

// A record loaded from a save; the class is not identified yet.
class Unknown {
public:
    bool GameScript_RemoveItemFunctor_LoadImpl(Unknown_Buffer* buffer, uint32_t version, Unknown_Arg* arg);

    uint64_t unk00;
    uint64_t unk08;
    Unknown_Ptr unk10;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint16_t unk28;
    bool unk2A;
};

// Reads the record's fields; files before version 7 have no 16-bit value.
bool Unknown::GameScript_RemoveItemFunctor_LoadImpl(Unknown_Buffer* buffer, uint32_t version, Unknown_Arg* arg)
{
    bool result = GameScript_LoadObjectReferenceHandle(buffer, &unk18, arg) && GameScript_LoadObjectReferenceHandle(buffer, &unk1C, arg) && GameScript_ReadFormIDFromSave(buffer, &unk20);
    if (version >= 7) {
        result = result && buffer->ReadValue(&unk28);
    } else {
        unk28 = 0;
    }
    result = result && buffer->ReadValue(&unk24);
    uint8_t flag = 0;
    result = result && buffer->ReadValue(&flag);
    unk2A = flag != 0;
    unk10 = BSTSingletonSDMBase_pinstanceS_GameVM->unkB0;
    return result;
}
}   // namespace ns_GameScript_RemoveItemFunctor_LoadImpl

// @f4 0x1413fdd10
namespace ns_GameScript_RemoveComponentFunctor_SaveImpl {
struct ValueSource
{
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t intValue;
    uint8_t boolValue;
};

union ValueUnion
{
    uint32_t intValue;
    uint8_t boolValue;
};

struct WriteBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    void* cursor;
};

struct WriteStream
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28(int size, void* value);
    uint64_t field08;
    WriteBuffer* buffer;
    uint8_t directWrite;
};

bool GameScript_SaveObjectReferenceHandle(void* stream, void* value);
bool GameScript_WriteFormIDToSave(void* stream, uint32_t value);
int BSStorage_PrepareStreamBuffer(void* stream, int count);

bool GameScript_RemoveComponentFunctor_SaveImpl(ValueSource* source, WriteStream* stream)
{
    if (GameScript_SaveObjectReferenceHandle(stream, &source->unk18)
        && GameScript_WriteFormIDToSave(stream, source->unk1c))
    {
        ValueUnion value;
        value.intValue = source->intValue;

        if (stream->directWrite && stream->buffer != 0)
        {
            if (BSStorage_PrepareStreamBuffer(stream, 4) != 0)
                return false;

            WriteBuffer* buffer = stream->buffer;
            *(uint32_t*)buffer->cursor = value.intValue;
            buffer->cursor = (uint8_t*)buffer->cursor + 4;
        }
        else
        {
            if (stream->unk28(4, &value.intValue) != 0)
                return false;
        }

        value.boolValue = (source->boolValue != 0);

        if (stream->directWrite && stream->buffer != 0)
        {
            if (BSStorage_PrepareStreamBuffer(stream, 1) != 0)
                return false;

            WriteBuffer* buffer = stream->buffer;
            *(uint8_t*)buffer->cursor = value.boolValue;
            buffer->cursor = (uint8_t*)buffer->cursor + 1;
        }
        else
        {
            if (stream->unk28(1, &value.boolValue) != 0)
                return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_RemoveComponentFunctor_SaveImpl

// @f4 0x1413fde20
namespace ns_GameScript_RemoveComponentFunctor_LoadImpl {
struct LocalGlobal;
struct Reader;

struct Object
{
    virtual void unk00(uint32_t freeMemory);
    long refCount;
};

struct Source
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint32_t unk20(uint32_t selector, void* out);
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    Object* assigned;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t value;
    uint8_t flag;
};

struct Global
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
    uint64_t unka0;
    uint64_t unka8;
    Object* assigned;
};

extern LocalGlobal* BSTSingletonSDMBase_pinstanceS_GameVM;

bool GameScript_LoadObjectReferenceHandle(Source* source, uint32_t* out, void* arg);
bool GameScript_ReadFormIDFromSave(Reader*,void*);

bool GameScript_RemoveComponentFunctor_LoadImpl(Target* target, Source* source, void* unused, void* fourth)
{
    bool success;
    if (GameScript_LoadObjectReferenceHandle(source, &target->unk18, fourth))
    {
        if (GameScript_ReadFormIDFromSave((Reader*)source, (void*)&target->unk1c))
        {
            uint32_t value;
            if (source->unk20(4, &value) == 0)
            {
                target->value = value;
                success = true;
            }
            else
                success = false;
        }
        else
            success = false;
    }
    else
        success = false;

    uint8_t byteValue = 0;
    bool flag;
    if (success)
    {
        uint8_t local;
        if (source->unk20(1, &local) == 0)
        {
            byteValue = local;
            flag = true;
        }
        else
            flag = false;
    }
    else
        flag = false;
    (&target->flag)[0] = (byteValue != 0);

    Global* global = (*reinterpret_cast<Global**>(&BSTSingletonSDMBase_pinstanceS_GameVM));
    Object* oldPtr = target->assigned;
    Object* newPtr = global->assigned;
    if (newPtr != oldPtr)
    {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        target->assigned = newPtr;
        if (oldPtr)
        {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0)
                oldPtr->unk00(1);
        }
    }

    return flag;
}
}   // namespace ns_GameScript_RemoveComponentFunctor_LoadImpl

// @f4 0x1413fe0a0
namespace ns_GameScript_IsRefLoadedOrWontLoad {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0xb0];
	unsigned __int64 ub8;
};

extern unsigned __int64 tes_2;
unsigned char TES_IsCellLoaded(unsigned __int64, unsigned __int64, unsigned int);
unsigned char TESObjectCELL_CheckRefWants3D(unsigned __int64, Object*);

unsigned char GameScript_IsRefLoadedOrWontLoad(Object* apThis)
{
	unsigned __int64 r0 = apThis->V140();
	if (!r0)
	{
	unsigned char r1 = TES_IsCellLoaded(tes_2, apThis->ub8, 0);
	if ((unsigned char)r1)
	{
	unsigned char r2 = TESObjectCELL_CheckRefWants3D(apThis->ub8, apThis);
	unsigned __int64 v0 = r2;
	if ((unsigned char)v0)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace ns_GameScript_IsRefLoadedOrWontLoad

// @f4 0x1413fe600
namespace ns_GameScript_DropRefFunctor_SaveImpl {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void V01();
	virtual void V02();
	virtual void V03();
	virtual void V04();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline bool WriteData(T aData)
	{
		if (UseStreamBuffer && upStreamBuffer)
		{
			if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
				return false;
			BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
			*(T*)pBuffer->pCurrent = aData;
			pBuffer->pCurrent += sizeof(T);
			return true;
		}
		return Write(sizeof(T), &aData) == BSStorageDefs::kSuccess;
	}

protected:
	BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

	namespace
	{
		class DropRefFunctor
		{
		public:
			virtual ~DropRefFunctor();
			virtual bool SaveImpl(BSStorage& arStorage) const;

			char pad08[0x18 - 0x8];
			unsigned int uiRefFormID;
			unsigned short usCount;
			char cSilent;
		};

		// src: PC_PDB_2019 0x1413fe600 (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp)
		bool DropRefFunctor::SaveImpl(BSStorage& arStorage) const
		{
			bool bResult = false;
			if (WriteFormIDToSave(arStorage, uiRefFormID))
			{
				if (arStorage.WriteData(usCount))
				{
					if (arStorage.WriteData(cSilent != 0))
						bResult = true;
				}
			}
			return bResult;
		}
	}
}

bool (GameScript::DropRefFunctor::*const keep_SaveImpl)(BSStorage&) const = &GameScript::DropRefFunctor::SaveImpl;
}   // namespace ns_GameScript_DropRefFunctor_SaveImpl

// @f4 0x1413fe700
namespace ns_GameScript_DropRefFunctor_LoadImpl {
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int Read(uint32_t auiBytes, void* apBuffer) const;

    template <typename T>
    bool ReadValue(T& arValue) const
    {
        T value;
        if (Read(sizeof(T), &value) == 0)
        {
            arValue = value;
            return true;
        }
        return false;
    }
};

// Reference-counted object released through its first virtual function.
class RefCountedObject
{
public:
    virtual void DeleteThis(int32_t aiFlags);

    long iRefCount;

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class RefCountedPointer
{
public:
    RefCountedObject* pObject;

    RefCountedPointer& operator=(RefCountedObject* apObject)
    {
        RefCountedObject* pOld = pObject;
        if (apObject != pOld)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
};

struct ScriptGlobalState
{
    void* pVtable;
    uint8_t unk08[0xa8];
    RefCountedObject* pDropRefObject;
};

extern ScriptGlobalState* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
bool ReadFormIDFromSave(const BSStorage& aStorage, unsigned int& auiFormID);

namespace
{
class DropRefFunctor
{
public:
    virtual bool LoadImpl(const BSStorage& aStorage, unsigned int, bool&);

    void* pUnk08;
    RefCountedPointer spObject;
    unsigned int uiFormID;
    uint16_t usCount;
    bool bFlag;
};

// src: PC_PDB_2019 0x1413fe700
bool DropRefFunctor::LoadImpl(const BSStorage& aStorage, unsigned int, bool&)
{
    bool bLoaded = ReadFormIDFromSave(aStorage, uiFormID) && aStorage.ReadValue(usCount);
    uint8_t ucFlag = 0;
    bLoaded = bLoaded && aStorage.ReadValue(ucFlag);
    bFlag = ucFlag != 0;
    spObject = BSTSingletonSDMBase_pinstanceS_GameVM->pDropRefObject;
    return bLoaded;
}
}
}
}   // namespace ns_GameScript_DropRefFunctor_LoadImpl

// @f4 0x1413fede0
namespace ns_GameScript_MoveToBaseFunctor_SaveBaseData {
// Saves a form ID and a 16-bit value from an object to a save-game stream.

namespace BSStorageDefs {
    // src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kSuccess = 0,
        kBufferFull = 1
    };
}

// The buffer a storage fills before it flushes.  src: reasoned name
struct BSStorageStreamBuffer {
    size_t capacity;
    char* start;
    char* current;
};

// A save-game stream.  src: PC_PDB_2019 (class name)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t offset, int origin) const;
    virtual BSStorageDefs::ErrorCode Read(size_t size, char* buffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t size, const char* buffer);

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (useStreamBuffer && streamBuffer) {
            BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::kSuccess) {
                return error;
            }
            BSStorageStreamBuffer* buffer = streamBuffer;
            *reinterpret_cast<T*>(buffer->current) = value;
            buffer->current += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const char*>(&value));
    }

protected:
    // src: PC_PDB_2019 0x140466520
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t size);

    uint32_t refCount;
    BSStorageStreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

namespace GameScript {
    // src: PC_PDB_2019 0x141359470
    bool WriteFormIDToSave(BSStorage& storage, unsigned int formID);
}

// The object whose form ID and value are saved.  src: reasoned name
struct Unknown_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t formID;
    uint16_t value;
};

bool GameScript_MoveToBaseFunctor_SaveBaseData(Unknown_Object* object, BSStorage& storage)
{
    if (GameScript::WriteFormIDToSave(storage, object->formID)) {
        uint16_t value = object->value;
        if (storage.Write(value) == BSStorageDefs::kSuccess) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_MoveToBaseFunctor_SaveBaseData

// @f4 0x1413fee80
namespace ns_GameScript_MoveToBaseFunctor_LoadBaseData {
struct RefCounted {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unk0c;
};

struct Global {
    uint8_t unk00[0xb0];
    RefCounted* object;
};

struct Reader {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int unk20(uint32_t type, uint16_t* out);
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* object;
    uint32_t unk18;
    uint16_t value;
    uint8_t unk1e;
};

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;

bool GameScript_ReadFormIDFromSave(Reader* reader, void* data);

bool GameScript_MoveToBaseFunctor_LoadBaseData(Target* target, Reader* reader)
{
    bool result;
    if (GameScript_ReadFormIDFromSave(reader, &target->unk18)) {
        uint16_t value;
        if (reader->unk20(2, &value) == 0) {
            target->value = value;
            result = true;
        } else {
            result = false;
        }
    } else {
        result = false;
    }

    RefCounted* incoming = BSTSingletonSDMBase_pinstanceS_GameVM->object;
    RefCounted* previous = target->object;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        target->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    target->unk1e = 0;
    return result;
}
}   // namespace ns_GameScript_MoveToBaseFunctor_LoadBaseData

// @f4 0x1413fef20
namespace ns_GameScript_MoveToBaseFunctor_LogObjMoveError {
char* TESForm_GetFormByNumericID(uint32_t);
void GameScript_LogFormError_ushort(char*, uint16_t, char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_MoveToBaseFunctor_LogObjMoveError(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0xC));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
    char* result4 = TESForm_GetFormByNumericID(value3);
    uint16_t value5 = *reinterpret_cast<uint16_t*>((arg0 + 0x1C));
    GameScript_LogFormError_ushort(result4, value5, arg1, value2, value1, 0x2);
}
}   // namespace ns_GameScript_MoveToBaseFunctor_LogObjMoveError

// @f4 0x1413ff200
namespace ns_GameScript_MoveToFunctor_SaveImpl {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int BSStorage_PrepareStreamBuffer(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct MoveVector { float x,y,z; };
struct MoveToFunctor {
    char baseState[0x28];
    unsigned target;
    MoveVector position, rotation;
    unsigned char matchRotation, useTargetCoordinates;
};
extern bool GameScript_MoveToBaseFunctor_SaveBaseData(const MoveToFunctor*, BinaryOutput*);
extern bool GameScript_SaveObjectReferenceHandle(BinaryOutput*, const unsigned&);

bool GameScript_MoveToFunctor_SaveImpl(const MoveToFunctor* move, BinaryOutput* stream) {
    if (!GameScript_MoveToBaseFunctor_SaveBaseData(move, stream) || !GameScript_SaveObjectReferenceHandle(stream,move->target)) return false;
    {
        float value = move->position.x;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->position.y;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->position.z;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->rotation.x;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->rotation.y;
        if (stream->put(value)) goto failed;
    }
    {
        float value = move->rotation.z;
        if (stream->put(value)) goto failed;
    }
    {
        unsigned char value = move->matchRotation != 0;
        if (stream->put(value)) goto failed;
    }
    {
        unsigned char value = move->useTargetCoordinates != 0;
        if (stream->put(value)) goto failed;
    }
    return true;
failed:
    return false;
}
}   // namespace ns_GameScript_MoveToFunctor_SaveImpl

// @f4 0x1413ff570
namespace ns_GameScript_MoveToFunctor_LoadImpl {
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const;
  virtual size_t GetPosition() const;
  virtual unsigned Seek(size_t, unsigned) const;
  virtual unsigned Read(size_t, void *) const;
  template <class T> bool read(T &value) const {
    T local;
    if (Read(sizeof(T), &local))
      return false;
    value = local;
    return true;
  }
};
struct FloatRead {
  float value;
  unsigned error;
  bool read(const BSStorage &storage, float &destination) {
    error = storage.Read(sizeof(value), &value);
    if (error)
      return false;
    destination = value;
    return true;
  }
};
struct ScriptPolicy {
  virtual ~ScriptPolicy();
  volatile long references;
};
struct PolicyPtr {
  ScriptPolicy *policy;
  void assign(ScriptPolicy *next) {
    ScriptPolicy *old = policy;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->references);
      policy = next;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->references);
        if (!count)
          delete old;
      }
    }
  }
};
struct ScriptRuntime {
  char state[0xb0];
  ScriptPolicy *policy;
};
extern ScriptRuntime *BSTSingletonSDMBase_pinstanceS_GameVM;
extern bool GameScript_ReadFormIDFromSave(const BSStorage &, unsigned &);
extern bool GameScript_LoadObjectReferenceHandle(const BSStorage &, unsigned &, bool &);
extern bool GameScript_MoveToBaseFunctor_LoadBaseData(void *, const BSStorage &);
namespace GameScript {
namespace {
class MoveToFunctor {
  char baseState[8];
  PolicyPtr policy;
  unsigned container;
  unsigned short uniqueID;
  bool resolved;

  char baseTail[8];
  unsigned handle;
  struct Point {
    float x, y, z;
  } position, rotation;
  bool matchRotation, useTargetCoordinates;

protected:
  virtual bool LoadImpl(const BSStorage &, unsigned, bool &);
};
unsigned const legacyVersion = 7;
// src: PC_PDB_2019 0x1413ff570
bool MoveToFunctor::LoadImpl(const BSStorage &aStorage,
                             unsigned aScriptSaveVersion, bool &arDataValid) {
  bool success;
  if (aScriptSaveVersion >= legacyVersion)
    success = GameScript_MoveToBaseFunctor_LoadBaseData(this, aStorage);
  else {
    unsigned refOrContainer = 0;
    success = GameScript_ReadFormIDFromSave(aStorage, refOrContainer);
    uniqueID = 0;
    container = refOrContainer;
    policy.assign(BSTSingletonSDMBase_pinstanceS_GameVM->policy);
    resolved = false;
  }
  if (success && GameScript_LoadObjectReferenceHandle(aStorage, handle, arDataValid)) {
    {
      FloatRead input;
      if (!input.read(aStorage, position.x))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, position.y))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, position.z))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, rotation.x))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, rotation.y))
        goto failed;
    }
    {
      FloatRead input;
      if (!input.read(aStorage, rotation.z))
        goto failed;
    }
    success = true;
  } else {
  failed:
    success = false;
  }
  unsigned char flag = 0;
  success = success && aStorage.read(flag);
  matchRotation = flag != 0;
  success = success && aStorage.read(flag);
  useTargetCoordinates = flag != 0;
  return success;
}
} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_MoveToFunctor_LoadImpl

// @f4 0x1413ff7a0
namespace ns_GameScript_MoveToOwnEditorLocFunctor_MoveObject {
union Word
{
    uint64_t all;
    uint32_t low;
};

struct Result
{
    Word unk00;
    uint64_t unk08;
};

extern Word BSScript_Variable_QNoneValue_noneVar;
extern uint64_t noneVar_uiValue;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern uint8_t atexit_BSScript_Variable_QNoneValue_noneVar;

void TESObjectREFR_MoveToEditorLocation(void* tag, int first, int second);
void atexit_atonexit(void* ptr);
void BSScript_Variable_Assign(Result* result, const Word* state);

Result* GameScript_MoveToOwnEditorLocFunctor_MoveObject(void* unused, Result* result, void* tag)
{
    TESObjectREFR_MoveToEditorLocation(tag, 0, 0);

    uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if ((flags & 1) == 0)
    {
        BSScript_Variable_QNoneValue_noneVar.all = 0;
        BSScript_Variable_QNoneValue_noneVar.low = 0;
        noneVar_uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    result->unk00.all = 0;
    (&result->unk00.low)[0] = 0;
    result->unk08 = 0;
    BSScript_Variable_Assign(result, &BSScript_Variable_QNoneValue_noneVar);
    return result;
}
}   // namespace ns_GameScript_MoveToOwnEditorLocFunctor_MoveObject

// @f4 0x1413ff820
namespace ns_GameScript_MoveToOwnEditorLocFunctor_SaveImpl {
void GameScript_MoveToBaseFunctor_SaveBaseData();

void GameScript_MoveToOwnEditorLocFunctor_SaveImpl(void)
{
    GameScript_MoveToBaseFunctor_SaveBaseData();
    return;
}
}   // namespace ns_GameScript_MoveToOwnEditorLocFunctor_SaveImpl

// @f4 0x1413ff830
namespace ns_GameScript_MoveToOwnEditorLocFunctor_LoadImpl {
// Script latent functor: restores the reference to move from a save.


// src: RTTI
class BSStorage;

struct Object
{
    virtual void unk00();
    virtual void unk08();  // +0x08
    long refCount;     // +0x08
};

struct ObjectRef
{
    char pad00[0x14];
    unsigned int formID;           // +0x14
    char pad18[0x08];
    Object handleRef;  // +0x20
};

struct ObjectRefPtr
{
    ObjectRef* p;

    ObjectRefPtr() : p(0) {}
};

struct VMObject
{
    virtual ~VMObject();
    long refCount;  // +0x08
};

struct VMPtr
{
    VMObject* p;

    VMPtr& operator=(const VMPtr& rhs)
    {
        VMObject* other = rhs.p;
        VMObject* old = p;
        if (other != old) {
            if (other)
                _InterlockedIncrement(&other->refCount);
            p = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

struct Object2
{
    char pad00[0xb0];
    VMPtr impl;  // +0xb0
};

struct Global;
struct Source;
struct Target;
struct Reader;

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;

bool GameScript_LoadObjectReferenceHandle(Source*,uint32_t*,void*);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int& arHandle, ObjectRefPtr& arPtr);
bool GameScript_MoveToBaseFunctor_LoadBaseData(Target*,Reader*);

class MoveToOwnEditorLocFunctor
{
public:
    void* vtable;             // +0x00
    void* pad08;               // +0x08
    VMPtr vm;        // +0x10
    unsigned int stackID;      // +0x18
    unsigned short status;     // +0x1c
    bool done;                 // +0x1e

    bool GameScript_MoveToOwnEditorLocFunctor_LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
};

// src: PC_PDB_2019 0x1413ff830
bool MoveToOwnEditorLocFunctor::GameScript_MoveToOwnEditorLocFunctor_LoadImpl(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid)
{
    if (aScriptSaveVersion < 11) {
        unsigned int objToMove = 0;
        bool result = GameScript_LoadObjectReferenceHandle((Source*)&aStorage, &objToMove, &arDataValid);
        ObjectRefPtr spobj;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(objToMove, spobj);
        if (spobj.p) {
            stackID = spobj.p->formID;
            status = 0;
            vm = ((Object2*)BSTSingletonSDMBase_pinstanceS_GameVM)->impl;
            done = false;
            Object* ref = &spobj.p->handleRef;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
                ref->unk08();
        }
        return result;
    }
    return GameScript_MoveToBaseFunctor_LoadBaseData((Target*)this, (Reader*)&aStorage);
}
}   // namespace ns_GameScript_MoveToOwnEditorLocFunctor_LoadImpl

// @f4 0x1413ffbe0
namespace ns_GameScript_DamageObjectFunctor_SaveImpl {
// src: PC_PDB_2019 0x1413ffbe0
// GameScript::`anonymous namespace'::DamageObjectFunctor::SaveImpl, virtual function slot 5.
// Saves the damage functor: the object reference handle and then the damage amount.

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
        kError   = 1
    };

    class StreamBuffer
    {
    public:
        uint32_t uiBufferSize;   // +0x00
        uint32_t uiBufferUsed;   // +0x04
        void*    pBufferStart;   // +0x08
        void*    pCurrent;       // +0x10
    };
}

class BSStorage
{
public:
    virtual BSStorageDefs::ErrorCode GetSize(uint64_t& uiSize) const = 0;
    virtual BSStorageDefs::ErrorCode Open(const char* pcPath, bool bWrite) = 0;
    virtual BSStorageDefs::ErrorCode Close() = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t iOffset, int eMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(void* pData, uint64_t uiSize) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t uiSize, const uint8_t* pData) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(const T& data)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;

            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            *static_cast<T*>(pBuffer->pCurrent) = data;
            pBuffer->pCurrent = static_cast<char*>(pBuffer->pCurrent) + sizeof(T);
            return BSStorageDefs::kSuccess;
        }

        return Write(sizeof(T), reinterpret_cast<const uint8_t*>(&data));
    }

    uint64_t unk08;                                       // +0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer;          // +0x10
    bool UseStreamBuffer;                                 // +0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t uiSize);
};

bool GameScript_SaveObjectReferenceHandle(BSStorage& arStorage, const void* pcHandle);

namespace GameScript
{
namespace
{
    class DamageObjectFunctor
    {
    public:
        virtual bool SaveImpl(BSStorage& arStorage) const;

        uint64_t unk00;       // +0x00
        uint32_t objRef;      // +0x10
        float    fDamage;     // +0x14
    };

    bool DamageObjectFunctor::SaveImpl(BSStorage& arStorage) const
    {
        if (GameScript_SaveObjectReferenceHandle(arStorage, &objRef))
        {
            float fStoredDamage = fDamage;

            if (arStorage.Write(fStoredDamage) == BSStorageDefs::kSuccess)
                return true;
        }

        return false;
    }
}
}
}   // namespace ns_GameScript_DamageObjectFunctor_SaveImpl

// @f4 0x1413ffc90
namespace ns_GameScript_DamageObjectFunctor_LoadImpl {
class SaveGameBuffer {
public:
    virtual ~SaveGameBuffer();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual int Read(uint32_t size, void* data);
};

class IVirtualMachine {
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

template <class T>
struct BSTSmartPointer {
    T* object;

    void operator=(const BSTSmartPointer& other)
    {
        T* old = object;
        T* incoming = other.object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->Destroy(1);
            }
        }
    }
};

struct GameVM {
    BSTSmartPointer<IVirtualMachine>& GetVM() { return *reinterpret_cast<BSTSmartPointer<IVirtualMachine>*>(reinterpret_cast<uint8_t*>(this) + 0xb0); }
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct ObjectHandleData;

bool GameScript_LoadObjectReferenceHandle(SaveGameBuffer* buffer, ObjectHandleData* target, void* context);

struct DamageObjectFunctor {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t target;
    float damage;
    BSTSmartPointer<IVirtualMachine> vm;

    ObjectHandleData* GetTarget() { return reinterpret_cast<ObjectHandleData*>(&target); }

    bool LoadImpl(SaveGameBuffer* buffer, void* unused, void* context);
};

// Loads the functor's target and damage from the save, then takes the current script VM.
bool DamageObjectFunctor::LoadImpl(SaveGameBuffer* buffer, void*, void* context)
{
    bool loaded;
    float value;
    if (GameScript_LoadObjectReferenceHandle(buffer, GetTarget(), context) && buffer->Read(4, &value) == 0) {
        damage = value;
        loaded = true;
    } else {
        loaded = false;
    }
    vm = BSTSingletonSDMBase_pinstanceS_GameVM->GetVM();
    return loaded;
}
}   // namespace ns_GameScript_DamageObjectFunctor_LoadImpl

// @f4 0x141400270
namespace ns_GameScript_EnableFunctor_SaveImpl {
struct SaveWriter;

struct SaveWriterDispatch
{
    const void* inheritedSlots[5];
    int (*write)(SaveWriter* writer, uint32_t count, const void* bytes);
};

struct SaveBuffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* cursor;
};

struct SaveWriter
{
    const SaveWriterDispatch* dispatch;
    void* stream;
    SaveBuffer* buffer;
    bool useBuffer;
};

int BSStorage_PrepareStreamBuffer(SaveWriter* writer, uint32_t count);

struct ObjectHandle
{
    uint32_t value;
};

bool GameScript_SaveObjectReferenceHandle(SaveWriter* writer, const ObjectHandle& target);

struct EnableFunctor
{
    uint8_t functorState[0x20];
    ObjectHandle target;
    bool fade;

    bool SaveImpl(SaveWriter* writer) const;
};

bool EnableFunctor::SaveImpl(SaveWriter* writer) const
{
    if (GameScript_SaveObjectReferenceHandle(writer, target))
    {
        const uint8_t fadeValue = fade;
        if (writer->useBuffer && writer->buffer)
        {
            if (BSStorage_PrepareStreamBuffer(writer, sizeof(fadeValue)) != 0)
                return false;
            SaveBuffer* buffer = writer->buffer;
            *buffer->cursor++ = fadeValue;
        }
        else if (writer->dispatch->write(writer, sizeof(fadeValue), &fadeValue) != 0)
        {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_GameScript_EnableFunctor_SaveImpl

// @f4 0x141400310
namespace ns_GameScript_EnableFunctor_LoadImpl {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Ptr {
    RefObj* p;
    void Set(RefObj* n) {
        RefObj* old = p;
        if (n != old) {
            if (n) _InterlockedIncrement(&n->refs);
            p = n;
            if (old && _InterlockedDecrement(&old->refs) == 0) old->Delete(1);
        }
    }
};
struct Holder { char pad[0xb0]; RefObj* current; };
extern Holder* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* appTimer_uiLastTime;
struct VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual int GetResult(int index, bool* out);
    bool GameScript_LoadObjectReferenceHandle(void* stack, void* arg);
};
struct EnableFunctor {
    void* vt; char pad[8]; Ptr ref; void* time; char stack[4]; unsigned char result;
    bool LoadImpl(VM* vm, void* unused, void* arg);
};
bool EnableFunctor::LoadImpl(VM* vm, void* unused, void* arg) {
    unsigned char value = 0;
    bool ok;
    bool out;
    if (vm->GameScript_LoadObjectReferenceHandle(stack, arg) && vm->GetResult(1, &out) == 0) {
        value = out;
        ok = true;
    } else {
        ok = false;
    }
    result = value;
    ref.Set(BSTSingletonSDMBase_pinstanceS_GameVM->current);
    time = appTimer_uiLastTime;
    return ok;
}
}   // namespace ns_GameScript_EnableFunctor_LoadImpl

// @f4 0x141400590
namespace ns_GameScript_DisableFunctor_SaveImpl {
class TESObjectREFR;
template <int N, int M> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class U> class BSPointerHandle { public: U kHandle; };
namespace BSStorageDefs
{
enum ErrorCode { kNone = 0, kError = 1 };
class StreamBuffer
{
public:
    char unk00[0x10];
    unsigned char* pCurr;
};
}
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void sv01();
    virtual void sv02();
    virtual void sv03();
    virtual void sv04();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned __int64 auiSize, const void* apData);
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
public:
    BSStorageDefs::ErrorCode WriteBool(const bool& abValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eErr = PrepareStreamBuffer(1);
            if (eErr)
                return eErr;
            BSStorageDefs::StreamBuffer* pBuf = upStreamBuffer;
            *pBuf->pCurr = abValue;
            ++pBuf->pCurr;
            return BSStorageDefs::kNone;
        }
        return WriteImpl(1, &abValue);
    }
};
namespace GameScript
{
bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle);
namespace
{
class DisableFunctor
{
public:
    virtual ~DisableFunctor();
    virtual void dv01();
    virtual void dv02();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    char unk08[0x10];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kTarget;
    bool bDisable;
};
// src: PC_PDB_2019 0x141400590
bool DisableFunctor::SaveImpl(BSStorage& arStorage) const
{
    if (SaveObjectReferenceHandle(arStorage, kTarget))
    {
        bool bValue = bDisable;
        if (!arStorage.WriteBool(bValue))
            return true;
    }
    return false;
}
}
}
}   // namespace ns_GameScript_DisableFunctor_SaveImpl

// @f4 0x141400630
namespace ns_GameScript_DisableFunctor_LoadImpl {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    NiObjectPointer& operator=(NiRefObject* incoming) {
        NiRefObject* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    NiRefObject* object;
};

class ValueReader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int32_t ReadByte(uint32_t count, uint8_t* value);
};

struct GameManager {
    uint8_t unk00[0xb0];
    NiRefObject* defaultObject;
};

extern GameManager* BSTSingletonSDMBase_pinstanceS_GameVM;
extern void* appTimer_uiLastTime;
bool GameScript_LoadObjectReferenceHandle(ValueReader* reader, void* id, void* context);

struct ByteSetting {
    bool GameScript_DisableFunctor_LoadImpl(ValueReader* reader, void* unused, void* context);

    uint8_t unk00[0x10];
    void* defaults;
    uint32_t id;
    uint8_t value;
    uint8_t unk1d[3];
    NiObjectPointer object;
};

// Loads the byte value (0 when it cannot be read) and resets the object and defaults; true when loaded.
bool ByteSetting::GameScript_DisableFunctor_LoadImpl(ValueReader* reader, void* unused, void* context) {
    uint8_t loadedValue = 0;
    bool loaded;
    uint8_t read;
    if (GameScript_LoadObjectReferenceHandle(reader, &id, context) && reader->ReadByte(1, &read) == 0) {
        loadedValue = read;
        loaded = true;
    } else {
        loaded = false;
    }
    value = loadedValue;
    object = BSTSingletonSDMBase_pinstanceS_GameVM->defaultObject;
    defaults = appTimer_uiLastTime;
    return loaded;
}
}   // namespace ns_GameScript_DisableFunctor_LoadImpl

// @f4 0x141400860
namespace ns_GameScript_DeleteFunctor_SaveImpl {
// GameScript_DeleteFunctor_SaveImpl: GameScript DeleteFunctor, virtual function slot 5: hands the functor's
// target list to the given object.

struct FunctorTargets
{
    void* data;
};

struct FunctorReceiver
{
    void GameScript_SaveObjectReferenceHandle(FunctorTargets* a_targets);
};

struct DeleteFunctorBody
{
    void GameScript_DeleteFunctor_SaveImpl(FunctorReceiver* a_receiver);

    unsigned char pad00[0x10];
    FunctorTargets targets;
};

void DeleteFunctorBody::GameScript_DeleteFunctor_SaveImpl(FunctorReceiver* a_receiver)
{
    a_receiver->GameScript_SaveObjectReferenceHandle(&targets);
}
}   // namespace ns_GameScript_DeleteFunctor_SaveImpl

// @f4 0x141400880
namespace ns_GameScript_DeleteFunctor_LoadImpl {
// src: PC_PDB_2019 0x141400880

class BSStorage;
class TESObjectREFR;

template <int A, int B>
class BSUntypedPointerHandle;

template <class T, class U = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    unsigned int m_handle;
};

namespace GameScript {
    bool LoadObjectReferenceHandle(
        const BSStorage& aStorage,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle,
        bool& arDataValid
    );
}

class IVirtualMachine
{
public:
    volatile long m_refCount;
    virtual ~IVirtualMachine();
};

template <class T>
class BSTSmartPointer
{
public:
    T* m_ptr;

    BSTSmartPointer() : m_ptr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        T* old = m_ptr;
        T* new_ptr = a_rhs.m_ptr;
        if (new_ptr != old)
        {
            if (new_ptr)
            {
                _InterlockedIncrement(&new_ptr->m_refCount);
            }
            m_ptr = new_ptr;
            if (old)
            {
                if (_InterlockedDecrement(&old->m_refCount) == 0)
                {
                    delete old;
                }
            }
        }
        return *this;
    }
};

struct GameVM
{
    char pad[0xb0];
    BSTSmartPointer<IVirtualMachine> m_virtualMachine;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {
    namespace {
        class DeleteFunctor
        {
        public:
            virtual ~DeleteFunctor();
            char pad_08[8];
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > m_refHandle;
            BSTSmartPointer<IVirtualMachine> m_virtualMachine;

            virtual bool LoadImpl(const BSStorage& aStorage, unsigned int, bool& arDataValid);
        };
    }
}

bool GameScript::DeleteFunctor::LoadImpl(const BSStorage& aStorage, unsigned int, bool& arDataValid)
{
    bool ret = GameScript::LoadObjectReferenceHandle(aStorage, m_refHandle, arDataValid);
    m_virtualMachine = BSTSingletonSDMBase_pinstanceS_GameVM->m_virtualMachine;
    return ret;
}
}   // namespace ns_GameScript_DeleteFunctor_LoadImpl

// @f4 0x141400900
namespace ns_GameScript_SetPositionFunctor_MoveObject {
// GameScript_SetPositionFunctor_MoveObject — GameScript::`anonymous namespace'::SetPositionFunctor, virtual slot 7 (src: RTTI).

extern "C" {
    void* TESObjectREFR_GetWorldSpace(void* a1);
    void GameScript_MoveObjectTo(void* a1, uint32_t* a2, void* a3, void* a4, void* a5, void* a6);
    void atexit_atonexit(void* a1);
    void BSScript_Variable_Assign(void* a1, void* a2);

    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
    extern char atexit_BSScript_Variable_QNoneValue_noneVar;
}

union WordPair {
    uint64_t q;
    uint32_t d[2];
};

struct GlobalState {
    WordPair field0;
    uint64_t field8;
    uint32_t flags;
};
extern "C" GlobalState BSScript_Variable_QNoneValue_noneVar;

struct PositionInput {
    uint8_t pad[0xb8];
    void* fieldB8;
    uint8_t fieldC0[16];
};

struct FunctorState {
    uint8_t pad[0x20];
    uint8_t field20[16];
};

struct Result {
    WordPair field0;
    uint64_t field8;
};

Result* GameScript_SetPositionFunctor_MoveObject(FunctorState* self, Result* out, PositionInput* input)
{
    uint32_t v = BSUntypedPointerHandle_21_5_hNull;
    void* b8 = input->fieldB8;
    GameScript_MoveObjectTo(input, &v, b8, TESObjectREFR_GetWorldSpace(input), &self->field20, &input->fieldC0);

    uint32_t flags = BSScript_Variable_QNoneValue_noneVar.flags;
    if ((flags & 1) == 0) {
        BSScript_Variable_QNoneValue_noneVar.field0.q = 0;
        BSScript_Variable_QNoneValue_noneVar.field0.d[0] = 0;
        BSScript_Variable_QNoneValue_noneVar.field8 = 0;
        BSScript_Variable_QNoneValue_noneVar.flags = flags | 1;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    out->field0.q = 0;
    out->field0.d[0] = 0;
    out->field8 = 0;
    BSScript_Variable_Assign(out, &BSScript_Variable_QNoneValue_noneVar);
    return out;
}
}   // namespace ns_GameScript_SetPositionFunctor_MoveObject

// @f4 0x1414009d0
namespace ns_GameScript_SetPositionFunctor_SaveImpl {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = arValue;
            char* pNext = pBuffer->pCurrent + sizeof(T);
            pBuffer->pCurrent = pNext;
            *reinterpret_cast<T*>(pNext - sizeof(T)) = kValue;
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
// Saves the target position of a scripted SetPosition.  src: PC_PDB_2019 (`anonymous namespace'::SetPositionFunctor)
class SetPositionFunctor
{
public:
    virtual ~SetPositionFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    bool GameScript_MoveToBaseFunctor_SaveBaseData(BSStorage& arStorage) const;

    unsigned __int64 uiTargetHandle;
    unsigned __int64 uiBaseHandle;
    unsigned __int64 uiBaseFlags;
    float fPositionX;
    float fPositionY;
    float fPositionZ;
};

// src: PC_PDB_2019 0x1414009d0
bool SetPositionFunctor::SaveImpl(BSStorage& arStorage) const
{
    bool bResult = false;
    if (GameScript_MoveToBaseFunctor_SaveBaseData(arStorage))
    {
        float fValue = fPositionX;
        if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
        {
            fValue = fPositionY;
            if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
            {
                fValue = fPositionZ;
                if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                    bResult = true;
            }
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_SetPositionFunctor_SaveImpl

// @f4 0x141400b40
namespace ns_GameScript_SetPositionFunctor_LoadImpl {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object4* m10;
    int m18;
    unsigned short m1c;
    unsigned char m1e;
    uint8_t pad1f[0x1];
    float m20;
    float m24;
    float m28;
};

struct Object2
{
    uint8_t pad0[0xb0];
    Object3* mb0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

extern "C" Object2* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" unsigned char GameScript_ReadFormIDFromSave(void*, void*, int);
extern "C" unsigned char GameScript_MoveToBaseFunctor_LoadBaseData(void*, void*, int);

bool GameScript_SetPositionFunctor_LoadImpl(Object* apArg1, Object5* apArg2, int apArg3)
{
    int tmp;
    float tmp2[4];
    unsigned char value9;
    if ((unsigned int)apArg3 >= 7)
    {
        value9 = GameScript_MoveToBaseFunctor_LoadBaseData(apArg1, apArg2, apArg3);
    }
    else
    {
        tmp = 0;
        value9 = GameScript_ReadFormIDFromSave(apArg2, &tmp, apArg3);
        apArg1->m1c = 0;
        (&apArg1->m18)[0] = tmp;
        Object3* newRef = BSTSingletonSDMBase_pinstanceS_GameVM->mb0;
        Object4* oldRef = apArg1->m10;
        if (newRef != (Object3*)oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->m8);
            }
            apArg1->m10 = (Object4*)newRef;
            if (oldRef != 0)
            {
                long result3 = _InterlockedExchangeAdd((long*)&oldRef->m8, -1);
                if ((result3 - 1) == 0)
                {
                    oldRef->vf0(1);
                }
            }
        }
        apArg1->m1e = 0;
    }
    if (value9 != 0)
    {
        int result5 = apArg2->vf4(4, &tmp2[0]);
        if (result5 == 0)
        {
            apArg1->m20 = tmp2[0];
            int result6 = apArg2->vf4(4, &tmp2[2]);
            if (result6 == 0)
            {
                apArg1->m24 = tmp2[2];
                int result7 = apArg2->vf4(4, &tmp2[4]);
                if (result7 == 0)
                {
                    apArg1->m28 = tmp2[4];
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_GameScript_SetPositionFunctor_LoadImpl

// @f4 0x141400c70
namespace ns_GameScript_SetAngleFunctor_MoveObject {
extern unsigned char atexit_BSScript_Variable_QNoneValue_noneVar[];
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char BSScript_Variable_QNoneValue_noneVar[];
extern __int64 noneVar_uiValue;
extern int BSScript_Variable_QNoneValue_local_static_guard;
__int64 TESObjectREFR_GetWorldSpace(__int64);
void GameScript_MoveObjectTo(__int64, __int64, __int64, __int64, __int64, __int64);
void BSScript_Variable_Assign(__int64, __int64);
void atexit_atonexit(__int64);

__int64 GameScript_SetAngleFunctor_MoveObject(__int64 value, __int64 obj, __int64 obj2)
{
    unsigned int value7;
    unsigned int value2 = BSUntypedPointerHandle_21_5_hNull;
    __int64 value3 = *(__int64*)((char*)obj2 + 0xb8);
    __int64 value4 = value + 32;
    int value5 = value2;
    GameScript_MoveObjectTo(obj2, (__int64)&value5, value3, TESObjectREFR_GetWorldSpace(obj2), obj2 + 208, value4);
    unsigned int value6 = BSScript_Variable_QNoneValue_local_static_guard;
    if (((unsigned char)value6 & 1) == 0) {
        value7 = value6 | 1;
        *(__int64*)BSScript_Variable_QNoneValue_noneVar = 0;
        *(int*)BSScript_Variable_QNoneValue_noneVar = 0;
        noneVar_uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard = value7;
        atexit_atonexit((__int64)atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    *(__int64*)obj = 0;
    *(int*)obj = 0;
    (&*(__int64*)((char*)obj + 8))[0] = 0;
    BSScript_Variable_Assign(obj, (__int64)BSScript_Variable_QNoneValue_noneVar);
    return obj;
}
}   // namespace ns_GameScript_SetAngleFunctor_MoveObject

// @f4 0x141400d40
namespace ns_GameScript_SetAngleFunctor_SaveImpl {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = arValue;
            char* pNext = pBuffer->pCurrent + sizeof(T);
            pBuffer->pCurrent = pNext;
            *reinterpret_cast<T*>(pNext - sizeof(T)) = kValue;
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace GameScript
{
// Saves the target angle of a scripted SetAngle.  src: PC_PDB_2019 (`anonymous namespace'::SetAngleFunctor)
class SetAngleFunctor
{
public:
    virtual ~SetAngleFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    bool GameScript_MoveToBaseFunctor_SaveBaseData(BSStorage& arStorage) const;

    unsigned __int64 uiTargetHandle;
    unsigned __int64 uiBaseHandle;
    unsigned __int64 uiBaseFlags;
    float fAngleX;
    float fAngleY;
    float fAngleZ;
};

// src: PC_PDB_2019 0x141400d40
bool SetAngleFunctor::SaveImpl(BSStorage& arStorage) const
{
    bool bResult = false;
    if (GameScript_MoveToBaseFunctor_SaveBaseData(arStorage))
    {
        float fValue = fAngleX;
        if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
        {
            fValue = fAngleY;
            if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
            {
                fValue = fAngleZ;
                if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                    bResult = true;
            }
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_SetAngleFunctor_SaveImpl

// @f4 0x141400eb0
namespace ns_GameScript_SetAngleFunctor_LoadImpl {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object4* m10;
    int m18;
    unsigned short m1c;
    unsigned char m1e;
    uint8_t pad1f[0x1];
    float m20;
    float m24;
    float m28;
};

struct Object2
{
    uint8_t pad0[0xb0];
    Object3* mb0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

extern "C" Object2* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" unsigned char GameScript_ReadFormIDFromSave(void*, void*, int);
extern "C" unsigned char GameScript_MoveToBaseFunctor_LoadBaseData(void*, void*, int);

bool GameScript_SetAngleFunctor_LoadImpl(Object* apArg1, Object5* apArg2, int apArg3)
{
    int tmp;
    float tmp2[4];
    unsigned char value9;
    if ((unsigned int)apArg3 >= 7)
    {
        value9 = GameScript_MoveToBaseFunctor_LoadBaseData(apArg1, apArg2, apArg3);
    }
    else
    {
        tmp = 0;
        value9 = GameScript_ReadFormIDFromSave(apArg2, &tmp, apArg3);
        apArg1->m1c = 0;
        (&apArg1->m18)[0] = tmp;
        Object3* newRef = BSTSingletonSDMBase_pinstanceS_GameVM->mb0;
        Object4* oldRef = apArg1->m10;
        if (newRef != (Object3*)oldRef)
        {
            if (newRef != 0)
            {
                _InterlockedIncrement((long*)&newRef->m8);
            }
            apArg1->m10 = (Object4*)newRef;
            if (oldRef != 0)
            {
                long result3 = _InterlockedExchangeAdd((long*)&oldRef->m8, -1);
                if ((result3 - 1) == 0)
                {
                    oldRef->vf0(1);
                }
            }
        }
        apArg1->m1e = 0;
    }
    if (value9 != 0)
    {
        int result5 = apArg2->vf4(4, &tmp2[0]);
        if (result5 == 0)
        {
            apArg1->m20 = tmp2[0];
            int result6 = apArg2->vf4(4, &tmp2[2]);
            if (result6 == 0)
            {
                apArg1->m24 = tmp2[2];
                int result7 = apArg2->vf4(4, &tmp2[4]);
                if (result7 == 0)
                {
                    apArg1->m28 = tmp2[4];
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_GameScript_SetAngleFunctor_LoadImpl

// @f4 0x141401220
namespace ns_GameScript_DropObjectFunctor_SaveImpl {
struct StreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

class Stream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Write(uint64_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    uint8_t buffered;
};

struct Owner {
    uint8_t pad00[0x10];
    uint32_t first;
    uint32_t second;
    uint32_t value;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Stream* s, uint64_t size);
bool GameScript_SaveObjectReferenceHandle(Stream* s, void* data);
bool GameScript_WriteFormIDToSave(Stream* s, uint32_t value);

bool GameScript_DropObjectFunctor_SaveImpl(Owner* self, Stream* stream)
{
    if (GameScript_SaveObjectReferenceHandle(stream, &self->first)) {
        if (GameScript_WriteFormIDToSave(stream, self->second)) {
            {
                uint32_t word = self->value;
                if (stream->buffered && stream->buffer) {
                    if (BSStorage_PrepareStreamBuffer(stream, 4))
                        return false;
                    StreamBuffer* b = stream->buffer;
                    *(uint32_t*)b->cursor = word;
                    b->cursor += 4;
                } else {
                    if (stream->Write(4, &word))
                        return false;
                }
            }
            {
                uint8_t byte = self->flag;
                if (stream->buffered && stream->buffer) {
                    if (BSStorage_PrepareStreamBuffer(stream, 1))
                        return false;
                    StreamBuffer* b = stream->buffer;
                    *b->cursor = byte;
                    b->cursor += 1;
                } else {
                    if (stream->Write(1, &byte))
                        return false;
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_GameScript_DropObjectFunctor_SaveImpl

// @f4 0x141401330
namespace ns_GameScript_DropObjectFunctor_LoadImpl {
class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Read(uint32_t size, void* out);     // slot 4 (+0x20)
};

class Counted
{
public:
    virtual ~Counted();
    long refCount;                  // 0x08
};

struct Globals
{
    char pad00[0xb0];
    Counted* object;      // 0xb0
};

extern Globals* BSTSingletonSDMBase_pinstanceS_GameVM;

bool GameScript_LoadObjectReferenceHandle(Stream* stream, void* out, void* arg);
bool GameScript_ReadFormIDFromSave(Stream* stream, void* out);

class DropObjectFunctor
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool GameScript_DropObjectFunctor_LoadImpl(Stream* stream, uint32_t version, void* arg);

    char pad08[8];
    uint32_t first;                 // 0x10
    uint32_t second;                // 0x14
    uint32_t third;                 // 0x18
    uint8_t flag;                   // 0x1c
    Counted* object;      // 0x20
};

bool DropObjectFunctor::GameScript_DropObjectFunctor_LoadImpl(Stream* stream, uint32_t version, void* arg)
{
    bool ok;
    uint32_t value;
    if (GameScript_LoadObjectReferenceHandle(stream, &first, arg) && GameScript_ReadFormIDFromSave(stream, &second) && stream->Read(4, &value) == 0)
    {
        third = value;
        ok = true;
    }
    else
    {
        ok = false;
    }
    if (version >= 0x11)
    {
        uint8_t b;
        if (ok && stream->Read(1, &b) == 0)
        {
            flag = b;
            ok = true;
        }
        else
        {
            ok = false;
        }
    }
    else
    {
        flag = 0;
    }
    Counted* newObject = BSTSingletonSDMBase_pinstanceS_GameVM->object;
    Counted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        object = newObject;
        if (oldObject && _InterlockedDecrement(&oldObject->refCount) == 0)
            delete oldObject;
    }
    return ok;
}
}   // namespace ns_GameScript_DropObjectFunctor_LoadImpl

// @f4 0x141401640
namespace ns_GameScript_ForceAddRemoveRagdollFunctor_SaveImpl {
struct ByteSink {
    void* field_00;
    void* field_08;
    uint8_t* cursor;
};

// Stand-in for the request object passed to the functor. Slot 5 of its vtable is virtual.
class RagdollRequest {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int mode, bool* flag);

    void* field_08;
    ByteSink* sink;
    bool field_18;
};

// src: RTTI (GameScript::anonymous namespace ForceAddRemoveRagdollFunctor)
class ForceAddRemoveRagdollFunctor {
public:
    bool SaveImpl(RagdollRequest* request);

    void* vtable;
    void* field_08;
    void* field_10;
    uint64_t field_18;
    bool field_20;
};

extern "C++" int BSStorage_PrepareStreamBuffer(RagdollRequest* request, int mode);
bool GameScript_SaveObjectReferenceHandle(RagdollRequest* request, void* reference);

bool ForceAddRemoveRagdollFunctor::SaveImpl(RagdollRequest* request)
{
    if (GameScript_SaveObjectReferenceHandle(request, &field_10)) {
        bool flag = field_20 != 0;
        if (request->field_18 != 0 && request->sink != nullptr) {
            if (BSStorage_PrepareStreamBuffer(request, 1) == 0) {
                ByteSink* sink = request->sink;
                *sink->cursor = flag;
                sink->cursor++;
                return true;
            }
            return false;
        }
        if (request->VirtualSlot5(1, &flag) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_ForceAddRemoveRagdollFunctor_SaveImpl

// @f4 0x1414016e0
namespace ns_GameScript_ForceAddRemoveRagdollFunctor_LoadImpl {
// An object shared through a reference count and deleted through its virtual destructor.
class CountedObject {
public:
    virtual ~CountedObject() throw();

    void IncRef() throw() { _InterlockedIncrement(&refCount); }
    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    volatile long refCount;
};

// Holds one reference to a counted object.
struct CountedPointer {
    void Assign(CountedObject* other) throw()
    {
        CountedObject* previous = object;
        if (other != previous) {
            if (other) {
                other->IncRef();
            }
            object = other;
            if (previous) {
                previous->DecRef();
            }
        }
    }

    CountedObject* object;
};

// The buffer saved data is read from; its fifth virtual function reads bytes and returns zero on success.
class LoadBuffer {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual int32_t Read(uint32_t size, void* destination) throw();

    bool ReadByte(uint8_t& value) throw()
    {
        uint8_t loaded;
        if (Read(1, &loaded) == 0) {
            value = loaded;
            return true;
        }
        return false;
    }
};

struct HandlePolicy;
bool GameScript_LoadObjectReferenceHandle(LoadBuffer* buffer, uint64_t* handle, HandlePolicy* policy) throw();

// The script system; it owns the counted object the functor keeps a reference to.
struct ScriptSystem {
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
    CountedObject* machine;
};

extern ScriptSystem* BSTSingletonSDMBase_pinstanceS_GameVM;

struct RagdollFunctor {
    bool GameScript_ForceAddRemoveRagdollFunctor_LoadImpl(LoadBuffer* buffer, void* unused, HandlePolicy* policy) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t handle;
    CountedPointer machine;
    bool add;
};

// Loads the functor: its handle and its flag from the buffer, and the machine from the script system.
bool RagdollFunctor::GameScript_ForceAddRemoveRagdollFunctor_LoadImpl(LoadBuffer* buffer, void* unused, HandlePolicy* policy) throw()
{
    uint8_t value = 0;
    bool loaded = GameScript_LoadObjectReferenceHandle(buffer, &handle, policy) && buffer->ReadByte(value);
    add = value != 0;
    machine.Assign(BSTSingletonSDMBase_pinstanceS_GameVM->machine);
    return loaded;
}
}   // namespace ns_GameScript_ForceAddRemoveRagdollFunctor_LoadImpl

// @f4 0x141401a00
namespace ns_GameScript_ApplyHavokImpulseFunctor_SaveImpl {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = arValue;
            char* pNext = pBuffer->pCurrent + sizeof(T);
            pBuffer->pCurrent = pNext;
            *reinterpret_cast<T*>(pNext - sizeof(T)) = kValue;
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

namespace GameScript
{
bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR>& arHandle);

// Saves a scripted ApplyHavokImpulse.  src: PC_PDB_2019 (`anonymous namespace'::ApplyHavokImpulseFunctor)
class ApplyHavokImpulseFunctor
{
public:
    virtual ~ApplyHavokImpulseFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;

    unsigned __int64 uiFunctorData;
    BSPointerHandle<TESObjectREFR> hTarget;
    float fDirectionX;
    float fDirectionY;
    float fDirectionZ;
    float fMagnitude;
};

// src: PC_PDB_2019 0x141401a00
bool ApplyHavokImpulseFunctor::SaveImpl(BSStorage& arStorage) const
{
    bool bResult = false;
    if (SaveObjectReferenceHandle(arStorage, hTarget))
    {
        float fValue = fDirectionX;
        if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
        {
            fValue = fDirectionY;
            if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
            {
                fValue = fDirectionZ;
                if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                {
                    fValue = fMagnitude;
                    if (arStorage.Write(fValue) == BSStorageDefs::kSuccess)
                        bResult = true;
                }
            }
        }
    }
    return bResult;
}
} // namespace GameScript
}   // namespace ns_GameScript_ApplyHavokImpulseFunctor_SaveImpl

// @f4 0x141401be0
namespace ns_GameScript_ApplyHavokImpulseFunctor_LoadImpl {
// Loads this object from a_stream: the base data at +0x10, then four floats (+0x14..+0x20), each read as 4 bytes;
// afterwards it refreshes the counted pointer at +0x28 from the global object's +0xB0. Returns whether every read
// succeeded.

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

class LoadStream
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_out);  // 20

	bool GameScript_LoadObjectReferenceHandle(void* a_base, void* a_arg);
};

struct Globals
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	RefCounted* current;  // B0
};

extern Globals* BSTSingletonSDMBase_pinstanceS_GameVM;

struct Loadable
{
	bool GameScript_ApplyHavokImpulseFunctor_LoadImpl(LoadStream* a_stream, void* a_unused, void* a_arg);

	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	uint32_t base;         // 10
	float value14;         // 14
	float value18;         // 18
	float value1C;         // 1C
	float value20;         // 20
	uint32_t unk24;        // 24
	RefCounted* current;   // 28
};

bool Loadable::GameScript_ApplyHavokImpulseFunctor_LoadImpl(LoadStream* a_stream, void* a_unused, void* a_arg)
{
	bool result;
	float value;
	__declspec(align(8)) float second;
	__declspec(align(8)) float third;
	__declspec(align(8)) float fourth;
	if (a_stream->GameScript_LoadObjectReferenceHandle(&base, a_arg) && a_stream->Read(4, &value) == 0) {
		value14 = value;
		if (a_stream->Read(4, &second) == 0) {
			value18 = second;
			if (a_stream->Read(4, &third) == 0) {
				value1C = third;
				if (a_stream->Read(4, &fourth) == 0) {
					value20 = fourth;
					result = true;
					goto done;
				}
			}
		}
	}
	result = false;
done:
	RefCounted* object = BSTSingletonSDMBase_pinstanceS_GameVM->current;
	RefCounted* old = current;
	if (object != old) {
		if (object)
			_InterlockedIncrement(&object->refCount);
		current = object;
		if (old && _InterlockedDecrement(&old->refCount) == 0)
			old->DeleteThis(1);
	}
	return result;
}
}   // namespace ns_GameScript_ApplyHavokImpulseFunctor_LoadImpl

// @f4 0x141401d10
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSTESObjectREFRBindings_lambda_c823770f_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_CONTINUE = 0,
    };
}

// Collision filter info of a body (4 bytes).
class CFilter
{
public:
    unsigned int uiFilter;
};

// Havok hknpBodyId.
struct hknpBodyId
{
    int m_serialAndIndex;
};

// Havok hknpMotionId.
struct hknpMotionId
{
    int m_value;
};

// Havok hknpThreadSafetyCheck.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// Havok hknpBody (0x90 bytes).
class hknpBody
{
public:
    char cData00[0x44];
    CFilter m_collisionFilterInfo;   // 0x44
    char cData48[0x60 - 0x48];
    hknpBodyId m_id;                 // 0x60
    int m_padding64;                 // 0x64
    hknpMotionId m_motionId;         // 0x68
    char cData6C[0x90 - 0x6c];
};

// Havok hknpMotion (0x80 bytes).
class hknpMotion
{
public:
    char cData00[0x20];
    hkHalf m_inverseInertia[4];      // 0x20 (the fourth is the inverse mass)
    char cData28[0x80 - 0x28];
};

// Havok hknpWorld.
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0xe0 - 0x28];
    hknpMotion* m_motions;                       // 0xe0
    char cDataE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// The game collision object of a body.
class bhkNPCollisionObject
{
public:
    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    float ScaleGameplayImpulseForce(float afForce, CFilter aFilter, float afMass, bool abFlag);
}

extern float fBS2HkScaleSC_BGSTESObjectREFRBindings;   // fBS2HkScaleSC: game units to Havok units

// hknpBSWorld::applyBodyAngularImpulse
void hknpBSWorld_applyBodyLinearImpulse(hknpWorld* apWorld, hknpBodyId aBodyId, const NiPoint4& arImpulse);

// The body of an id, read under the world's read check.
inline const hknpBody& GetBody(hknpWorld* apWorld, hknpBodyId aBodyId)
{
    const hknpBody* pBody;
    {
        hknpReadLock kLock(apWorld->m_threadSafetyCheck);
        pBody = &apWorld->m_bodies[aBodyId.m_serialAndIndex];
    }
    return *pBody;
}

// The motion of a body, read under the world's read check.
inline const hknpMotion& GetMotion(hknpWorld* apWorld, hknpMotionId aMotionId)
{
    const hknpMotion* pMotion;
    {
        hknpReadLock kLock(apWorld->m_threadSafetyCheck);
        pMotion = &apWorld->m_motions[aMotionId.m_value];
    }
    return *pMotion;
}

// Converts a game-space vector to a Havok-space one (scaled, w = 0).
inline void ToHavokVector(const NiPoint3& arPoint, NiPoint4& arOut)
{
    arOut.v.x = arPoint.x * fBS2HkScaleSC_BGSTESObjectREFRBindings;
    arOut.v.y = arPoint.y * fBS2HkScaleSC_BGSTESObjectREFRBindings;
    arOut.v.z = arPoint.z * fBS2HkScaleSC_BGSTESObjectREFRBindings;
    arOut.v.w = 0.0f;
}

// The data the impulse is taken from: direction and force.
struct ImpulseData
{
    char cData00[0x14];
    NiPoint3 kDirection;   // 0x14
    float fForce;          // 0x20
};

// The closure: the world and the impulse data, both captured by reference.
struct ApplyImpulseClosure
{
    hknpWorld*& rpWorld;          // 0x00
    const ImpulseData& rData;     // 0x08
};

// A lambda in BGSTESObjectREFRBindings.cpp, applied to each collision object of a reference: pushes the body with
// a turning impulse along the captured direction, scaled by the body's mass and the captured force.
// src: PC_PDB_2019 0x141401d10
BSContainer::ForEachResult BGSTESObjectREFRBindings_lambda_c823770f_operator_call(ApplyImpulseClosure* apThis, bhkNPCollisionObject* apColObj)
{
    if (apColObj->GetBodyId().m_serialAndIndex != 0x7fffffff)
    {
        const hknpBody& rBody = GetBody(apThis->rpWorld, apColObj->GetBodyId());
        const hknpMotion& rMotion = GetMotion(apThis->rpWorld, rBody.m_motionId);
        hkVector4f kInverseInertia;
        kInverseInertia.load<4>(rMotion.m_inverseInertia);
        hkSimdFloat32 kMass;
        kMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(kInverseInertia.getComponent<3>());
        float fImpulse = TESHavokUtilities::ScaleGameplayImpulseForce(apThis->rData.fForce, rBody.m_collisionFilterInfo, kMass.m_real.m128_f32[0], false);
        NiPoint4 hkimpulse;
        ToHavokVector(fImpulse * apThis->rData.kDirection, hkimpulse);
        hknpBSWorld_applyBodyLinearImpulse(apThis->rpWorld, rBody.m_id, hkimpulse);
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_c823770f_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1414021f0
namespace ns_GameScript_ResetFunctor_SaveImpl {
struct Object;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member14_Object k14;
};

unsigned char GameScript_SaveObjectReferenceHandle(unsigned __int64, void*);

unsigned char GameScript_ResetFunctor_SaveImpl(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = GameScript_SaveObjectReferenceHandle(auiArg1, &apThis->k10);
	if ((unsigned char)r0)
	{
	unsigned char r1 = GameScript_SaveObjectReferenceHandle(auiArg1, &apThis->k14);
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_GameScript_ResetFunctor_SaveImpl

// @f4 0x141402240
namespace ns_GameScript_ResetFunctor_LoadImpl {
// src: PDB 1.10.155
class BSStorage;

// A reference-counted scripting object; the first word is its vtable.
// src: CommonLibF4
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();  // 00

    long refCount;  // 08
};

// BSTSmartPointer<IVirtualMachine>: one owning pointer.
// src: CommonLibF4
struct SmartVMPointer
{
    IVirtualMachine* pPtr;  // 00
};

// The scripting virtual machine singleton; impl sits after the client interfaces.
// src: CommonLibF4
struct GameVM
{
    char pad0[0xb0];
    SmartVMPointer impl;  // B0
};

// A delayed script functor that resets a reference and its target.
// src: PDB 1.10.155
struct ResetFunctor
{
    void* vtable;                  // 00
    long refCount;                 // 08
    unsigned int stackID;          // 0C
    unsigned int hkObjectToReset;  // 10
    unsigned int hkTargetObject;   // 14
    SmartVMPointer pVM;            // 18
};

extern "C" GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;  // GameVM::pinstanceS, src: PDB 1.10.155

// Reads one object reference handle from the save data.
extern "C" bool GameScript_LoadObjectReferenceHandle(const BSStorage* apStorage, unsigned int* apHandle, bool* apDataValid);

bool GameScript_ResetFunctor_LoadImpl(ResetFunctor* this_, const BSStorage* apStorage, unsigned int aScriptSaveVersion, bool* apDataValid)
{
    bool valid = GameScript_LoadObjectReferenceHandle(apStorage, &this_->hkObjectToReset, apDataValid) &&
                 GameScript_LoadObjectReferenceHandle(apStorage, &this_->hkTargetObject, apDataValid);

    GameVM* gameVM = BSTSingletonSDMBase_pinstanceS_GameVM;
    IVirtualMachine* pOldVM = this_->pVM.pPtr;
    IVirtualMachine* pNewVM = gameVM->impl.pPtr;
    if (pNewVM != pOldVM)
    {
        if (pNewVM != nullptr)
            _InterlockedIncrement(&pNewVM->refCount);
        this_->pVM.pPtr = pNewVM;
        if (pOldVM != nullptr && _InterlockedDecrement(&pOldVM->refCount) == 0)
            delete pOldVM;
    }

    return valid;
}
}   // namespace ns_GameScript_ResetFunctor_LoadImpl

// @f4 0x1414023e0
namespace ns_GameScript_WaitFor3DFunctor_SaveImpl {
struct ByteSink {
    void* field_00;
    void* field_08;
    uint8_t* cursor;
};

// Stand-in for the request object passed to the functor. Slot 5 of its vtable is virtual.
class RagdollRequest {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int mode, bool* flag);

    void* field_08;
    ByteSink* sink;
    bool field_18;
};

// src: RTTI (GameScript::anonymous namespace ForceAddRemoveRagdollFunctor)
class ForceAddRemoveRagdollFunctor {
public:
    bool GameScript_WaitFor3DFunctor_SaveImpl(RagdollRequest* request);

    void* vtable;
    void* field_08;
    void* field_10;
    uint64_t field_18;
    bool field_20;
};

extern "C++" int BSStorage_PrepareStreamBuffer(RagdollRequest* request, int mode);
bool GameScript_SaveObjectReferenceHandle(RagdollRequest* request, void* reference);

bool ForceAddRemoveRagdollFunctor::GameScript_WaitFor3DFunctor_SaveImpl(RagdollRequest* request)
{
    if (GameScript_SaveObjectReferenceHandle(request, &field_10)) {
        bool flag = field_20 != 0;
        if (request->field_18 != 0 && request->sink != nullptr) {
            if (BSStorage_PrepareStreamBuffer(request, 1) == 0) {
                ByteSink* sink = request->sink;
                *sink->cursor = flag;
                sink->cursor++;
                return true;
            }
            return false;
        }
        if (request->VirtualSlot5(1, &flag) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_WaitFor3DFunctor_SaveImpl

// @f4 0x141402480
namespace ns_GameScript_WaitFor3DFunctor_LoadImpl {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Pad08();
    virtual void Pad10();
    virtual void Pad18();
    virtual uint32_t Read(uint32_t auiSize, void* apData) const;
};

struct Handle {
    uint32_t uiHandle;
};

bool GameScript_LoadObjectReferenceHandle(const BSStorage& arStorage, Handle& arHandle, bool& arDataValid);

class RefCounted {
public:
    virtual void Destroy(uint32_t auiFlags);
    volatile long uiRefCount;
};

struct GlobalHolder {
    uint64_t uiPad00[22];
    RefCounted* pObject;
};

extern GlobalHolder* BSTSingletonSDMBase_pinstanceS_GameVM;

struct RefCountedPtr {
    RefCounted* pObject;

    void operator=(RefCounted* apNew) {
        RefCounted* pOld = pObject;
        if (apNew != pOld) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObject = apNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0) {
                pOld->Destroy(1);
            }
        }
    }
};

class WaitFor3DFunctor {
public:
    virtual bool LoadImpl(const BSStorage& aStorage, uint32_t auiVersion, bool& arDataValid);
    uint64_t uiPad08;
    Handle kHandle;
    uint32_t uiPad14;
    RefCountedPtr kObject;
    bool bFlag;
};

// src: PC_PDB_2019 0x141402480
bool WaitFor3DFunctor::LoadImpl(const BSStorage& aStorage, uint32_t, bool& arDataValid)
{
    uint8_t ucFlag = 0;
    bool bResult;
    if (GameScript_LoadObjectReferenceHandle(aStorage, kHandle, arDataValid)) {
        uint8_t ucTemp;
        if (aStorage.Read(1, &ucTemp) == 0) {
            ucFlag = ucTemp;
            bResult = true;
        } else {
            bResult = false;
        }
    } else {
        bResult = false;
    }

    bFlag = (ucFlag != 0);
    kObject = BSTSingletonSDMBase_pinstanceS_GameVM->pObject;
    return bResult;
}
}   // namespace ns_GameScript_WaitFor3DFunctor_LoadImpl

// @f4 0x141402620
namespace ns_GameScript_WaitForResourceRecalcFunctor_SaveImpl {
struct ByteSink {
    void* field_00;
    void* field_08;
    uint8_t* cursor;
};

// Stand-in for the request object passed to the functor. Slot 5 of its vtable is virtual.
class RagdollRequest {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual int VirtualSlot5(int mode, bool* flag);

    void* field_08;
    ByteSink* sink;
    bool field_18;
};

// src: RTTI (GameScript::anonymous namespace ForceAddRemoveRagdollFunctor)
class ForceAddRemoveRagdollFunctor {
public:
    bool GameScript_WaitForResourceRecalcFunctor_SaveImpl(RagdollRequest* request);

    void* vtable;
    void* field_08;
    void* field_10;
    uint64_t field_18;
    bool field_20;
};

extern "C++" int BSStorage_PrepareStreamBuffer(RagdollRequest* request, int mode);
bool GameScript_SaveObjectReferenceHandle(RagdollRequest* request, void* reference);

bool ForceAddRemoveRagdollFunctor::GameScript_WaitForResourceRecalcFunctor_SaveImpl(RagdollRequest* request)
{
    if (GameScript_SaveObjectReferenceHandle(request, &field_10)) {
        bool flag = field_20 != 0;
        if (request->field_18 != 0 && request->sink != nullptr) {
            if (BSStorage_PrepareStreamBuffer(request, 1) == 0) {
                ByteSink* sink = request->sink;
                *sink->cursor = flag;
                sink->cursor++;
                return true;
            }
            return false;
        }
        if (request->VirtualSlot5(1, &flag) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_SaveImpl

// @f4 0x1414026c0
namespace ns_GameScript_WaitForResourceRecalcFunctor_LoadImpl {
struct RefObj { virtual void Delete(unsigned int); long refs; };
struct Ptr {
    RefObj* p;
    void Set(RefObj* n) {
        RefObj* old = p;
        if (n != old) {
            if (n) _InterlockedIncrement(&n->refs);
            p = n;
            if (old && _InterlockedDecrement(&old->refs) == 0) old->Delete(1);
        }
    }
};
struct Holder { char pad[0xb0]; RefObj* current; };
extern Holder* BSTSingletonSDMBase_pinstanceS_GameVM;
struct VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual int GetResult(int index, bool* out);
    bool GameScript_LoadObjectReferenceHandle(void* stack, void* arg);
};
struct WaitForResourceRecalcFunctor {
    void* vt; char pad[8]; char stack[8]; Ptr ref; bool result;
    bool LoadImpl(VM* vm, void* unused, void* arg);
};
bool WaitForResourceRecalcFunctor::LoadImpl(VM* vm, void* unused, void* arg) {
    unsigned char value = 0;
    bool ok;
    bool out;
    if (vm->GameScript_LoadObjectReferenceHandle(stack, arg) && vm->GetResult(1, &out) == 0) {
        value = out;
        ok = true;
    } else {
        ok = false;
    }
    result = value != 0;
    ref.Set(BSTSingletonSDMBase_pinstanceS_GameVM->current);
    return ok;
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_LoadImpl

// @f4 0x1414028b0
namespace ns_GameScript_ClearDestructionFunctor_SaveImpl {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void GameScript_SaveObjectReferenceHandle(unsigned __int64, void*);
void GameScript_ClearDestructionFunctor_SaveImpl(Obj* self, unsigned __int64 a) { GameScript_SaveObjectReferenceHandle(a, self->m_arr); }
}   // namespace ns_GameScript_ClearDestructionFunctor_SaveImpl

// @f4 0x1414028d0
namespace ns_GameScript_ClearDestructionFunctor_LoadImpl {
// src: Bethesda engine (BSScript::IVirtualMachine: virtual dtor, intrusive count at +8)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    volatile long refCount;  // 08
};

// src: Bethesda engine (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
struct VirtualMachinePtr
{
    VirtualMachinePtr& operator=(IVirtualMachine* object)
    {
        IVirtualMachine* old = ptr;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            ptr = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }

    IVirtualMachine* ptr;
};

// src: RTTI (GameScript::Internal::VirtualMachine, the game's script VM; its IVirtualMachine pointer at +0xB0)
class GameVM
{
public:
    IVirtualMachine* GetVM() const { return *(IVirtualMachine* const*)((const char*)this + 0xB0); }
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;  // the game VM singleton

class BSStorage;

bool GameScript_LoadObjectReferenceHandle(const BSStorage* storage, void* handle, void* loadInfo);  // reads a form ID and resolves a reference handle

namespace GameScript
{
    // src: RTTI. GameScript::`anonymous namespace'::ClearDestructionFunctor (a DelayFunctor)
    class ClearDestructionFunctor
    {
    public:
        virtual ~ClearDestructionFunctor();

        bool LoadImpl(const BSStorage* storage, uint32_t version, void* loadInfo);

        volatile long     refCount;      // 08
        uint32_t          stackID;       // 0C
        uint32_t          targetHandle;  // 10
        VirtualMachinePtr vm;            // 18
    };

    // src: RTTI, virtual slot 6; reasoned name (DelayFunctor load: restores the target, then re-attaches the VM)
    bool ClearDestructionFunctor::LoadImpl(const BSStorage* storage, uint32_t version, void* loadInfo)
    {
        bool result = GameScript_LoadObjectReferenceHandle(storage, &targetHandle, loadInfo);
        vm = BSTSingletonSDMBase_pinstanceS_GameVM->GetVM();
        return result;
    }
}
}   // namespace ns_GameScript_ClearDestructionFunctor_LoadImpl

// @f4 0x141402a10
namespace ns_GameScript_mem_ObjectReference_AddDependentAnimatedObjectReference {
class ExtraDataList;
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* m_pObject;
};

namespace BSScript {
struct ErrorLogger { enum Severity { kError = 2 }; };
class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T const& message, unsigned int stackID,
                           ErrorLogger::Severity severity) const;
};
}

struct IAnimationGraphManagerHolder {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& out);
};

class TESObjectREFR {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void Notify(unsigned int flags);
    char pad[0xf8];
    ExtraDataList* pExtraDataList;
};

class ExtraDataList {
public:
    void AddScriptedAnimDependentRefr(TESObjectREFR& ref);
};

class BSAnimationGraphManager {
public:
    bool AddDependentManager(BSTSmartPointer<BSAnimationGraphManager> const& manager,
                             bool flag);
};

namespace GameScript {
void LogFormError(TESForm const* form, char const* message,
                  BSScript::IVirtualMachine* vm, unsigned int stackID,
                  BSScript::ErrorLogger::Severity severity);
}

struct RefBase {
    void** vtbl;
    volatile long refCount;
};

extern "C" const char str_Cannot_attach_dependent_object_to_an_una[];

// src: PC_PDB_2019 0x141402a10
bool GameScript_mem_ObjectReference_AddDependentAnimatedObjectReference(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                   TESObjectREFR* apSelf, TESObjectREFR* arg1)
{
    BSTSmartPointer<BSAnimationGraphManager> spselfManager;
    BSTSmartPointer<BSAnimationGraphManager> spdependentManager;
    spselfManager.m_pObject = 0;
    spdependentManager.m_pObject = 0;
    bool result = false;

    if (((IAnimationGraphManagerHolder*)((char*)apSelf + 0x48))
            ->GetAnimationGraphManager(spselfManager)) {
        if (arg1) {
            if (((IAnimationGraphManagerHolder*)((char*)arg1 + 0x48))
                    ->GetAnimationGraphManager(spdependentManager)) {
                result = spselfManager.m_pObject->AddDependentManager(
                    spdependentManager, false);
                apSelf->pExtraDataList->AddScriptedAnimDependentRefr(*arg1);
                apSelf->Notify(0x80000000);
            } else {
                GameScript::LogFormError(
                    (TESForm const*)arg1,
                    "Cannot make unanimated object dependent.", apVM,
                    auiStackID, BSScript::ErrorLogger::kError);
            }
        } else {
            apVM->PostErrorToLogger("Cannot make none object dependent.",
                                    auiStackID, BSScript::ErrorLogger::kError);
        }
    } else {
        GameScript::LogFormError((TESForm const*)apSelf, str_Cannot_attach_dependent_object_to_an_una,
                                 apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    int delta = -1;
    BSAnimationGraphManager* dependent = spdependentManager.m_pObject;
    if (dependent) {
        long old = _InterlockedExchangeAdd(
            &((RefBase*)dependent)->refCount, delta);
        if (--old == 0)
            ((void (__cdecl*)(void*, unsigned int))((RefBase*)dependent)->vtbl[0])(
                dependent, delta + 2);
    }
    BSAnimationGraphManager* self = spselfManager.m_pObject;
    if (self) {
        if (_InterlockedDecrement(&((RefBase*)self)->refCount) == 0)
            ((void (__cdecl*)(void*, unsigned int))((RefBase*)self)->vtbl[0])(
                self, 1);
    }
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_AddDependentAnimatedObjectReference

// @f4 0x141402f00
namespace ns_BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call {
extern "C" void ExtraDataList_AddKeywordOverride(void* self, void* ptr, uint8_t flag);
extern "C" void TESObjectREFR_PostKeywordsModified(void* self);

struct BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call(BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call_Struct* self, void* param)
{
    ExtraDataList_AddKeywordOverride(param, self->unk00, 1);
    void* target = *self->unk08;
    if (target != nullptr) {
        TESObjectREFR_PostKeywordsModified(target);
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call

// @f4 0x141402f40
namespace ns_GameScript_mem_ObjectReference_AddTextReplacementData {
struct Form;
struct FormVtbl { void* pad[51]; __int64 (*Check)(Form*); };            // +0x198
struct Form { const FormVtbl* vtbl; };

struct Actor;
struct ActorVtbl { void* pad[60]; void (*Handle)(Actor*, void*, int, int); };   // +0x1e0
struct Actor { const ActorVtbl* vtbl; };

struct Target { char pad[256]; __int64 data; };                            // +0x100
struct Params {
    Target* target;             // +0x00
    __int64 list;               // +0x08
    unsigned short kind;        // +0x10
};

struct Scope { __int64 handle; Form* form; };

struct FnImpl;
struct FnImplVtbl { void* pad[4]; void (*Destroy)(FnImpl*, bool heap); };
struct FnImpl { const FnImplVtbl* vtbl; };
struct Callback { char buf[24]; FnImpl* impl; };                            // impl at +0x18

struct Filter { const void* vtbl; unsigned short kind; char pad[14]; };
struct Options { const void* vtbl; bool on; bool off; char pad[6]; };
struct Event { const void* vtbl; const void* vtbl2; };

struct DirectFrame {            // the form path
    Scope scope;                // +0x00
    Filter filter;              // +0x10
    Options options;            // +0x28
    Callback cb;                // +0x38
};
struct ActorFrame {             // the actor path
    char pad[16];
    Event event;                // +0x10
    Scope scope;                // +0x20
};
union Frame { DirectFrame d; ActorFrame a; };

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char GameScript_UniqueIDCompareFunctor_vftable_2[];
extern unsigned char GameScript_WriteStackWrapper_vftable[];
extern unsigned char str_cannot_be_set_as_text_replacement_data[];
extern unsigned char str_Cannot_add_text_replacement_pair_for_mis[];
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(__int64, Filter*, Options*, int);
void GameScript_LogFormError_TESForm(Form*, const void*, Actor*, int, int);
void BGSTESObjectREFRBindings_lambda_d82ec403_operator_call(Scope*, __int64);
void BSCore_CreateThreadScrapFunction_lambda_d82ec403(Callback*, Scope*);
void BSFixedString_ctor(Scope*);
void BSFixedString_ctor_2(Scope*, __int64);
void BSFixedString_dtor(Scope*);
int BSFixedString_QLength(__int64);
void BSScript_ICachedErrorMessage_ctor(Event*);
void BSScript_ICachedErrorMessage_dtor(Event*);

void GameScript_mem_ObjectReference_AddTextReplacementData(Actor* self, int arg, Params* params, __int64 handle, Form* form)
{
    Frame f;
    if (BSFixedString_QLength(handle) && form) {
        if (form->vtbl->Check(form) == 0) {
            BSFixedString_ctor_2(&f.d.scope, handle);
            Target* target = params->target;
            f.d.scope.form = form;
            if (target) {
                BGSTESObjectREFRBindings_lambda_d82ec403_operator_call(&f.d.scope, target->data);
                BSFixedString_dtor(&f.d.scope);
                return;
            }
            __int64 list = params->list;
            f.d.filter.vtbl = GameScript_UniqueIDCompareFunctor_vftable_2;
            f.d.filter.kind = params->kind;
            f.d.options.on = true;
            f.d.options.off = false;
            f.d.options.vtbl = GameScript_WriteStackWrapper_vftable;
            BSCore_CreateThreadScrapFunction_lambda_d82ec403(&f.d.cb, &f.d.scope);
            f.d.options.on = true;
            f.d.options.off = false;
            TESObjectREFR_FindAndWriteStackDataForInventoryItem(list, &f.d.filter, &f.d.options, 0);
            FnImpl* impl = f.d.cb.impl;
            if (impl)
                impl->vtbl->Destroy(impl, impl != (FnImpl*)&f.d.cb);
            BSFixedString_dtor(&f.d.scope);
            return;
        }
        GameScript_LogFormError_TESForm(form, str_cannot_be_set_as_text_replacement_data, self, arg, 2);
        return;
    }
    BSScript_ICachedErrorMessage_ctor(&f.a.event);
    f.a.event.vtbl = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    f.a.event.vtbl2 = str_Cannot_add_text_replacement_pair_for_mis;
    BSFixedString_ctor(&f.a.scope);
    self->vtbl->Handle(self, &f.a.event, arg, 2);
    BSFixedString_dtor(&f.a.scope);
    BSScript_ICachedErrorMessage_dtor(&f.a.event);
}
}   // namespace ns_GameScript_mem_ObjectReference_AddTextReplacementData

// @f4 0x1414030e0
namespace ns_BGSTESObjectREFRBindings_lambda_d82ec403_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BGSTESObjectREFRBindings_lambda_d82ec403_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_2(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_d82ec403_ctor

// @f4 0x141403110
namespace ns_BGSTESObjectREFRBindings_lambda_d82ec403_operator_call {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

class BSReadWriteLock
{
public:
	void LockForWrite() throw();  // lock for writing
	void UnlockWrite() throw();

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSWriteLockGuard
{
	explicit BSWriteLockGuard(BSReadWriteLock* a_lock) : lock(a_lock) { lock->LockForWrite(); }
	~BSWriteLockGuard()
	{
		if (lock)
			lock->UnlockWrite();
	}

	BSReadWriteLock* lock;
};

class BSExtraData
{
public:
	void ExtraTextDisplayData_SetTextPair(void* a_owner, uint64_t a_value) throw();
};

class ExtraTextDisplayData : public BSExtraData
{
public:
	ExtraTextDisplayData* ExtraTextDisplayData_ctor_ExtraDataList() throw();  // constructor
};

struct BaseExtraList
{
	void AddExtra(BSExtraData* a_extra) throw();  // add
};

class ExtraDataList
{
public:
	uint64_t        unk00;  // 00
	BaseExtraList   extra;  // 08
	uint64_t        unk10;  // 10
	uint64_t        unk18;  // 18
	BSReadWriteLock lock;   // 20
};

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* a_list) throw();

struct TextDisplaySource
{
	uint64_t unk00;  // 00
	uint64_t value;  // 08
};

// src: reasoned - finds or adds the list's text display data and applies the source to it.
void BGSTESObjectREFRBindings_lambda_d82ec403_operator_call(TextDisplaySource* a_source, ExtraDataList* a_list)
{
	BSExtraData* data = GetTextDisplayDataExtraData(a_list);
	if (!data) {
		void* memory = MemoryManager::GetSingleton().Allocate(0x48, 0, false);
		data = memory ? static_cast<ExtraTextDisplayData*>(memory)->ExtraTextDisplayData_ctor_ExtraDataList() : 0;
		BSWriteLockGuard guard(&a_list->lock);
		a_list->extra.AddExtra(data);
	}
	data->ExtraTextDisplayData_SetTextPair(a_source, a_source->value);
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_d82ec403_operator_call

// @f4 0x1414031d0
namespace ns_GameScript_mem_ObjectReference_AddToMap {
// src: PC_PDB_2019 0x1414031d0
// GameScript::`anonymous namespace'::mem_ObjectReference_AddToMap (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp):
// the Papyrus ObjectReference.AddToMap native; shows the marker on the map (optionally fast-travel enabled) and
// announces newly added markers on the HUD.

// src: PC_PDB_2019 (TESForm, reduced; slot 13 is AddChange)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(int aiChangeFlags);   // 13
};

// src: PC_PDB_2019 (MapMarkerData, reduced)
class MapMarkerData
{
public:
    const char* GetLocationName() const;
    bool GetVisible() const;
    void SetVisible(bool abVisible);
    bool GetTravelLoc() const;
    void SetTravelLoc(bool abTravelLoc);
    bool GetHidden() const;
    void SetHidden(bool abHidden);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle / BSPointerHandle, reduced)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle();
    Handle kHandle;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm
{
public:
    enum
    {
        CHANGE_REFR_MAP_MARKER_FLAGS = 0x80000000
    };

    MapMarkerData* GetMapMarkerData();
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace BSScript
{
    class IVirtualMachine;

    // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };
}

namespace GameScript
{
    void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace TravelMarkerStateChange
{
    void NotifyOfChange(const BSPointerHandle<TESObjectREFR>& arMarker, const MapMarkerData* apData, unsigned int auiType,
                        bool abMapAdded);
}

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

// map marker "added" HUD text (game setting string)
extern const char* sMapMarkerAdded_uValue_str;

namespace GameScript
{
    namespace
    {
        void mem_ObjectReference_AddToMap(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                          bool arg1)
        {
            if (apSelf->GetMapMarkerData())
            {
                MapMarkerData* pData = apSelf->GetMapMarkerData();
                bool mapAdded = !pData->GetVisible() || pData->GetHidden();
                pData->SetVisible(true);
                pData->SetHidden(false);
                apSelf->AddChange(TESObjectREFR::CHANGE_REFR_MAP_MARKER_FLAGS);
                if (arg1)
                {
                    mapAdded |= !pData->GetTravelLoc();
                    apSelf->GetMapMarkerData()->SetTravelLoc(true);
                }
                if (mapAdded)
                {
                    char acBuffer[260];
                    const char* pFormat = sMapMarkerAdded_uValue_str;
                    FormatTextBuffer(acBuffer, sizeof(acBuffer), pFormat, pData->GetLocationName());
                    SendHUDMessage::ShowHUDMessage(acBuffer, 0, true, true);
                }
                TravelMarkerStateChange::NotifyOfChange(apSelf->GetHandle(), pData, 0, mapAdded);
            }
            else
            {
                LogFormError(apSelf, "is not a map marker", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_AddToMap

// @f4 0x1414035c0
namespace ns_GameScript_mem_ObjectReference_ApplyFanMotor {
extern "C" void BGSMotorAction_Add(void* self, void* a2, void* a3, uint8_t a4);

extern "C" void GameScript_mem_ObjectReference_ApplyFanMotor(void* self, void* a2, void* a3, void* a4, float a6, float a7, float a8, float a9, uint8_t a5)
{
    __m128 v = _mm_set_ps(a9, a8, a7, a6);
    BGSMotorAction_Add(a3, a4, &v, a5);
}
}   // namespace ns_GameScript_mem_ObjectReference_ApplyFanMotor

// @f4 0x141403610
namespace ns_GameScript_mem_ObjectReference_FanMotorOn {
namespace BSScript { class IVirtualMachine; }
class TESObjectREFR;
namespace BGSMotorAction { bool SetOn(TESObjectREFR& arRef, bool abOn); }

namespace GameScript {

// src: STRING "FanMotorOn" (native function of the script class ObjectReference)
bool mem_ObjectReference_FanMotorOn(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abOn)
{
    return BGSMotorAction::SetOn(*apRef, abOn);
}

}
}   // namespace ns_GameScript_mem_ObjectReference_FanMotorOn

// @f4 0x141403630
namespace ns_GameScript_mem_ObjectReference_IsFanMotorOn {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSMotorAction_IsOn(void*, void*, void*);

void GameScript_mem_ObjectReference_IsFanMotorOn(void* apArg1, void* apArg2, void* apArg3)
{
    BGSMotorAction_IsOn(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsFanMotorOn

// @f4 0x141403640
namespace ns_GameScript_mem_ObjectReference_ApplyConveyorBelt {
// The script VM.  src: PC_PDB_2019
class IVirtualMachine
{
public:
    char pad000[0x10];
};


// A 4-float vector.  src: reasoned
struct hkVector4f
{
    __m128 m_quad;
};

// The conveyor-belt add.  src: PC_PDB_2019
extern "C" int BGSConveyorBelt_Add_BSFixedString(TESObjectREFR* apSelf, const BSFixedString* arg1,
                             const hkVector4f* velForce, bool arg5, bool arg6);

// src: PC_PDB_2019 0x141403640
void GameScript_mem_ObjectReference_ApplyConveyorBelt(IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                   BSFixedString const& arg1, float arg2, float arg3, float arg4,
                   bool arg5, bool arg6)
{
    hkVector4f velForce;
    velForce.m_quad = _mm_setr_ps(arg2, arg3, arg4, 0.0f);
    BGSConveyorBelt_Add_BSFixedString(apSelf, &arg1, &velForce, arg5, arg6);
}
}   // namespace ns_GameScript_mem_ObjectReference_ApplyConveyorBelt

// @f4 0x1414036a0
namespace ns_GameScript_mem_ObjectReference_ConveyorBeltOn {
void BGSConveyorBelt_SetOn(void*, bool);

void GameScript_mem_ObjectReference_ConveyorBeltOn(void*, void*, void* object, bool value)
{
    BGSConveyorBelt_SetOn(object, value);
}
}   // namespace ns_GameScript_mem_ObjectReference_ConveyorBeltOn

// @f4 0x1414036c0
namespace ns_GameScript_mem_ObjectReference_IsConveyorBeltOn {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSConveyorBelt_IsOn(void*, void*, void*);

void GameScript_mem_ObjectReference_IsConveyorBeltOn(void* apArg1, void* apArg2, void* apArg3)
{
    BGSConveyorBelt_IsOn(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsConveyorBeltOn

// @f4 0x1414036d0
namespace ns_GameScript_mem_ObjectReference_ReverseConveyorBelt {
void BGSConveyorBelt_SetReverse(void*, bool);

void GameScript_mem_ObjectReference_ReverseConveyorBelt(void*, void*, void* object, bool value)
{
    BGSConveyorBelt_SetReverse(object, value);
}
}   // namespace ns_GameScript_mem_ObjectReference_ReverseConveyorBelt

// @f4 0x1414036f0
namespace ns_GameScript_mem_ObjectReference_SetConveyorBeltVelocity {
extern "C" void BGSConveyorBelt_SetLinVelLocalSpace(void* ctx, void* v);

void GameScript_mem_ObjectReference_SetConveyorBeltVelocity(void* a1, void* a2, void* a3,
                   float f4, float f5, float f6)
{
    __m128 v = _mm_set_ps(0.0f, f6, f5, f4);
    BGSConveyorBelt_SetLinVelLocalSpace(a3, &v);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetConveyorBeltVelocity

// @f4 0x141403730
namespace ns_GameScript_PostModifyInventoryItemMod {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

struct TESBoundObject;
struct BGSEquipSlot;
struct Actor;
struct TBO_InstanceData;
struct BGSObjectInstance;

extern "C" {
BGSObjectInstance* TESObjectREFR_GetInventoryItem(const Actor* container, const TESBoundObject* object);
bool BGSInventoryItem_IsEquipped_uint(const BGSObjectInstance* item, unsigned int index);
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* result, const TESBoundObject* object, TBO_InstanceData* instanceData);
bool ActorEquipManager_UnequipObject(void* manager, Actor* actor, const BGSObjectInstance& object, unsigned int count,
                   const BGSEquipSlot* slot, unsigned int flags, bool a7, bool a8, bool a9, bool a10, void* a11);
bool ActorEquipManager_EquipObject(void* manager, Actor* actor, const BGSObjectInstance& object, unsigned int count,
                   unsigned int slotIndex, const BGSEquipSlot* slot, bool a7, bool a8, bool a9, bool a10, bool a11);
}

struct InstanceDataVTable {
    void (*destroy)(TBO_InstanceData* self, int flags);
};

struct TBO_InstanceData {
    InstanceDataVTable* vtable;
    long refCount;
};

struct InstanceDataRef {
    TBO_InstanceData* pPtr;
};

struct BGSObjectInstance {
    const TESBoundObject* pObject;
    InstanceDataRef spInstanceData;
};

struct ActorVTable {
    unsigned char reserved[0x390];
    void (*setEquipStateLocked)(Actor* self, const TESBoundObject* object, bool locked);
};

struct Actor {
    ActorVTable* vtable;
    unsigned char gap[0x12];
    unsigned char formType;
};

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x141403730
void PostModifyInventoryItemMod(Actor* apContainer, const TESBoundObject* apBoundObj, bool abEquipLocked)
{
    BGSObjectInstance* item = TESObjectREFR_GetInventoryItem(apContainer, apBoundObj);
    if (BGSInventoryItem_IsEquipped_uint(item, 0u))
    {
        Actor* actor = (apContainer->formType == 0x41u) ? apContainer : nullptr;
        if (actor != nullptr)
        {
            if (abEquipLocked)
                actor->vtable->setEquipStateLocked(actor, apBoundObj, false);

            BGSObjectInstance unequipped;
            BGSObjectInstance_ctor_TESForm(&unequipped, apBoundObj, nullptr);
            ActorEquipManager_UnequipObject((void*)BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, unequipped, 1u, nullptr, 0xFFFFFFFFu,
                          false, false, true, false, nullptr);

            TBO_InstanceData* data = unequipped.spInstanceData.pPtr;
            if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
                data->vtable->destroy(data, 1);

            BGSObjectInstance equipped;
            BGSObjectInstance_ctor_TESForm(&equipped, apBoundObj, nullptr);
            ActorEquipManager_EquipObject((void*)BSTSingletonSDMBase_pinstanceS_ActorEquipManager, actor, equipped, 0u, 1u, nullptr,
                          true, false, true, false, false);

            data = equipped.spInstanceData.pPtr;
            if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
                data->vtable->destroy(data, 1);

            if (abEquipLocked)
                actor->vtable->setEquipStateLocked(actor, apBoundObj, true);
        }
    }
}

} // namespace
} // namespace GameScript
}   // namespace ns_GameScript_PostModifyInventoryItemMod

// @f4 0x1414038b0
namespace ns_GameScript_ModifyInventoryItemMod_BSScript {
class TESBoundObject;
class TESObjectREFR;

namespace BSScript
{
class IVirtualMachine;

namespace ErrorLogger
{
enum Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};
} // namespace ErrorLogger
} // namespace BSScript

namespace BGSMod
{
namespace Attachment
{
class Mod;
} // namespace Attachment
} // namespace BGSMod

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual void Unk000();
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
    virtual bool IsBoundObject() const; // 0x170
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
    virtual const char* GetFullName() const; // 0x1d0

    unsigned int GetFormID() const { return iFormID; }

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor
    {
    public:
        virtual bool UseDefaultStackIfNoMatch() const;
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiStackID) : uiStackID(auiStackID) {}
        virtual bool UseDefaultStackIfNoMatch() const;

        unsigned int uiStackID;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl();

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ModifyModDataFunctor : public StackDataWriteFunctor
    {
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod* apMod, char acRank, bool abAttach, bool* apSuccess)
            : pMod(apMod), pFoundObj(0), pSuccess(apSuccess), cRank(acRank), bAttach(abAttach), bNeedsReset(false)
        {
        }
        virtual void WriteDataImpl();

        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObj;
        bool* pSuccess;
        char cRank;
        bool bAttach;
        bool bNeedsReset;
    };
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apObj1, TESBoundObject* apObj2);
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare, BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apObjCompFn)(TESBoundObject*, TESBoundObject*), bool abAllStacks);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

extern const char str_does_not_contain_item_s_08X_for_modifica[];
extern const char str_contains_too_many_s_08X_Can_only_mod_sin[];

void GameScript_PostModifyInventoryItemMod(TESObjectREFR* apContainer, TESBoundObject* apObject, bool abNeedsReset);

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
} // namespace GameScript

// GameScript::`anonymous namespace'::ModifyInventoryItemMod
// src: PC_PDB_2019 0x1414038b0
bool GameScript_ModifyInventoryItemMod_BSScript(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apContainer, TESForm* apBaseObject, BGSMod::Attachment::Mod* apMod, bool abAttach)
{
    TESBoundObject* ptemp = (apBaseObject && apBaseObject->IsBoundObject()) ? reinterpret_cast<TESBoundObject*>(apBaseObject) : 0;
    bool bsuccess = false;
    if (!ptemp)
    {
        GameScript::LogFormError(apBaseObject, "is not a valid inventory item", apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
    }
    else
    {
        unsigned int uiCount = apContainer->GetInventoryObjectCount(ptemp);
        if (uiCount == 0)
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, sizeof(sbuffer), str_does_not_contain_item_s_08X_for_modifica, apBaseObject->GetFullName(), apBaseObject->GetFormID());
            GameScript::LogFormError(reinterpret_cast<TESForm*>(apContainer), sbuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
        else if (uiCount > 1)
        {
            char sbuffer[1024];
            FormatTextBuffer(sbuffer, sizeof(sbuffer), str_contains_too_many_s_08X_Can_only_mod_sin, apBaseObject->GetFullName(), apBaseObject->GetFormID());
            GameScript::LogFormError(reinterpret_cast<TESForm*>(apContainer), sbuffer, apVM, auiStackID, BSScript::ErrorLogger::Severity_Error);
        }
        else
        {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            int cRank = 0xff;
            if (abAttach)
                cRank = 0;
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(apMod, cRank, abAttach, &bsuccess);
            bsuccess = true;
            apContainer->FindAndWriteStackDataForInventoryItem(ptemp, compareFunc, recreateFunc, BGSInventoryList::StandardObjectCompareCallbackFn, false);
            GameScript_PostModifyInventoryItemMod(apContainer, ptemp, recreateFunc.bNeedsReset);
        }
    }
    return bsuccess;
}
}   // namespace ns_GameScript_ModifyInventoryItemMod_BSScript

// @f4 0x141403a70
namespace ns_GameScript_ModifyInventoryItemMod_ushort {
extern char GameScript_UniqueIDCompareFunctor_vftable_2[];
extern unsigned char BGSInventoryItem_ModifyModDataFunctor_vftable[];
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(void*, void*, void*, unsigned int);
void GameScript_PostModifyInventoryItemMod(void*, void*, unsigned int);

struct CompareFunctor
{
    void* vftable;
    unsigned short uniqueID;
};

struct RecreateFunctor
{
    void* vftable;
    uint8_t m8;
    uint8_t m9;
    uint8_t pada[0x6];
    void* mod;
    void* m18;
    bool* outSuccess;
    uint8_t attachIndex;
    uint8_t attach;
    uint8_t success;
};

bool GameScript_ModifyInventoryItemMod_ushort(void* apContainer, unsigned short ausUniqueID, void* apMod, unsigned char aucAttachIndex, bool abAttach)
{
    CompareFunctor compareFunc;
    RecreateFunctor recreateFunc;
    bool bsuccess;

    recreateFunc.m8 = 1;
    recreateFunc.m9 = 0;
    recreateFunc.mod = apMod;
    recreateFunc.attachIndex = aucAttachIndex;
    recreateFunc.m18 = 0;
    compareFunc.vftable = GameScript_UniqueIDCompareFunctor_vftable_2;
    recreateFunc.vftable = BGSInventoryItem_ModifyModDataFunctor_vftable;
    compareFunc.uniqueID = ausUniqueID;
    recreateFunc.outSuccess = &bsuccess;
    recreateFunc.success = 0;
    bsuccess = true;
    recreateFunc.attach = abAttach;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(apContainer, &compareFunc, &recreateFunc, 0);
    GameScript_PostModifyInventoryItemMod(apContainer, recreateFunc.m18, recreateFunc.success);
    return bsuccess;
}
}   // namespace ns_GameScript_ModifyInventoryItemMod_ushort

// @f4 0x141403bf0
namespace ns_GameScript_mem_ObjectReference_AttachModToInventoryItem {
void GameScript_ModifyInventoryItemMod_BSScript(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void GameScript_mem_ObjectReference_AttachModToInventoryItem(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	GameScript_ModifyInventoryItemMod_BSScript(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 1);
}
}   // namespace ns_GameScript_mem_ObjectReference_AttachModToInventoryItem

// @f4 0x141403d70
namespace ns_GameScript_mem_ObjectReference_AttachTo {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void GameScript_AttachRefHelper(void* self, void* other);
extern "C" void GameScript_LogFormError_TESForm(void* self, const char* msg, void* a, uint32_t b, uint32_t c);
extern "C" char str_is_not_a_created_ref_and_so_cannot_be_at;

extern "C" void GameScript_mem_ObjectReference_AttachTo(void* self, uint32_t edx, void* r8, void* r9)
{
    if (r9 != nullptr) {
        if (TESForm_IsCreated(r8)) {
            GameScript_AttachRefHelper(r9, r8);
        } else {
            GameScript_LogFormError_TESForm(r8, &str_is_not_a_created_ref_and_so_cannot_be_at, self, edx, 2);
        }
    } else {
        GameScript_LogFormError_TESForm(r8, "cannot be attached to a None reference", self, edx, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_AttachTo

// @f4 0x141403f20
namespace ns_GameScript_mem_ObjectReference_CanFastTravelToMarker {
char* TESObjectREFR_GetMapMarkerData(char*);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);
bool MapMarkerData_GetTravelLoc(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_ObjectReference_CanFastTravelToMarker(char* arg0, uint32_t arg1, char* arg2)
{
    char* result1 = TESObjectREFR_GetMapMarkerData(arg2);
    if (result1 != 0) {
        return MapMarkerData_GetTravelLoc(result1);
    }
    GameScript_LogFormError_TESForm(arg2, "is not a marker", arg0, arg1, 0x2);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_CanFastTravelToMarker

// @f4 0x141403f90
namespace ns_GameScript_mem_ObjectReference_CanProduceForWorkshop {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Workshop_CanProduce(void*, void*, void*);

void GameScript_mem_ObjectReference_CanProduceForWorkshop(void* apArg1, void* apArg2, void* apArg3)
{
    Workshop_CanProduce(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_CanProduceForWorkshop

// @f4 0x141403fa0
namespace ns_GameScript_latentMem_ObjectReference_ClearDestruction {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// A handle to a reference.
struct ObjectRefHandle {
    uint32_t value;
};

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle() throw();
};

// The script machine; counted, with the count after the virtual table.
class VirtualMachine {
public:
    virtual ~VirtualMachine() throw();

    long refCount;
};

// Holds one reference to the script machine.
struct MachinePointer {
    MachinePointer(VirtualMachine* machine) throw() : machine(machine)
    {
        if (this->machine) {
            _InterlockedIncrement(&this->machine->refCount);
        }
    }

    VirtualMachine* machine;
};

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) StackFunctor {
public:
    StackFunctor(uint32_t stackId) throw() : refCount(0), stackId(stackId) {}
    virtual ~StackFunctor() throw();

    void* operator new(size_t size) throw() { return GetMemoryManager()->Allocate(size, 0, false); }

    long refCount;
    uint32_t stackId;
};

// The virtual function table of the functor that clears a reference's destruction. That class lives in an unnamed
// namespace in the game (GameScript, ClearDestructionFunctor), so its table is referred to by address here.
extern const void* const GameScript_ClearDestructionFunctor_vftable[];

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) ClearDestructionTable : public StackFunctor {
public:
    ClearDestructionTable(uint32_t stackId) throw() : StackFunctor(stackId)
    {
        *reinterpret_cast<const void* const**>(this) = GameScript_ClearDestructionFunctor_vftable;
    }
};

// Clears the destruction of a reference when it is run.
class __declspec(novtable) ClearDestructionFunctor : public ClearDestructionTable {
public:
    ClearDestructionFunctor(const ObjectRefHandle& handle, VirtualMachine* machine, uint32_t stackId) throw()
        : ClearDestructionTable(stackId), handle(handle), machine(machine)
    {
    }

    ObjectRefHandle handle;
    MachinePointer machine;
};

// Holds one reference to a functor.
struct FunctorPointer {
    FunctorPointer(StackFunctor* functor) throw() : functor(functor)
    {
        if (this->functor) {
            _InterlockedIncrement(&this->functor->refCount);
        }
    }
    ~FunctorPointer() throw()
    {
        StackFunctor* current = functor;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }

    StackFunctor* functor;
};

struct GameMachine;
bool GameVM_QueuePostRenderCall(GameMachine* game, FunctorPointer* functor) throw();
extern GameMachine* BSTSingletonSDMBase_pinstanceS_GameVM;

// Script function: queues clearing the destruction of the reference; true when it was queued.
bool GameScript_latentMem_ObjectReference_ClearDestruction(VirtualMachine* machine, uint32_t stackId, TESObjectREFR* reference)
{
    FunctorPointer functor(new ClearDestructionFunctor(reference->GetHandle(), machine, stackId));
    return GameVM_QueuePostRenderCall(BSTSingletonSDMBase_pinstanceS_GameVM, &functor);
}
}   // namespace ns_GameScript_latentMem_ObjectReference_ClearDestruction

// @f4 0x141404090
namespace ns_GameScript_mem_ObjectReference_ClearFromOldLocations {
extern const char str_was_not_created_in_game_and_thus_cannot[];

bool TESForm_IsCreated(void* object) throw();
void BGSLocation_RemoveNewRefFromInvalidLocations(void* object) throw();
void GameScript_LogFormError_TESForm(void* object, const char* text, void* self, uint32_t id, uint32_t level) throw();

void GameScript_mem_ObjectReference_ClearFromOldLocations(void* self, uint32_t id, void* object)
{
    if (TESForm_IsCreated(object)) {
        BGSLocation_RemoveNewRefFromInvalidLocations(object);
    } else {
        GameScript_LogFormError_TESForm(object, str_was_not_created_in_game_and_thus_cannot, self, id, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_ClearFromOldLocations

// @f4 0x141404100
namespace ns_GameScript_mem_ObjectReference_CountActorsLinkedToMe {
struct Arg2;
struct Local18;
struct Localm28;
struct Local20;

struct Arg2
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	unsigned int u0;
};

struct Localm28
{
	void** pVtable;
	void* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Local20
{
	void* p0;
};

extern void* GameScript_LinkParentFunctor_lambda_3bab0297_vftable[];
void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(unsigned __int64, void*);

unsigned int GameScript_mem_ObjectReference_CountActorsLinkedToMe(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm28 kLocalm28;
	Local18 kLocal18;
	Local20 kLocal20;
	unsigned __int64 v0 = apArg2->u100;
	kLocal20.p0 = &kLocal18;
	kLocal18.u0 = 0;
	kLocalm28.pVtable = GameScript_LinkParentFunctor_lambda_3bab0297_vftable;
	kLocalm28.u10 = auiArg3;
	kLocalm28.p8 = &kLocal20;
	kLocalm28.u18 = auiArg4;
	ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(v0, &kLocalm28);
	return kLocal18.u0;
}
}   // namespace ns_GameScript_mem_ObjectReference_CountActorsLinkedToMe

// @f4 0x141404170
namespace ns_BGSTESObjectREFRBindings_lambda_3bab0297_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSTESObjectREFRBindings_lambda_3bab0297_operator_call(char* arg0, char* arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg1 + 0x1A));
    char* value2 = value1 == 0x41 ? arg1 : 0;
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        uint8_t result4 = (*reinterpret_cast<uint8_t (***)(char*, uint32_t)>(value2))[192](value2, 0);
        if (result4 == 0) {
            char* value5 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<uint32_t*>(value5) += 1;
        }
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_3bab0297_operator_call

// @f4 0x1414041b0
namespace ns_GameScript_mem_ObjectReference_CountRefsLinkedToMe {
struct Arg2;
struct Local18;
struct Localm28;
struct Local20;

struct Arg2
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	unsigned int u0;
};

struct Localm28
{
	void** pVtable;
	void* p8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Local20
{
	void* p0;
};

extern void* GameScript_LinkParentFunctor_lambda_c273be97_vftable[];
void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(unsigned __int64, void*);

unsigned int GameScript_mem_ObjectReference_CountRefsLinkedToMe(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm28 kLocalm28;
	Local18 kLocal18;
	Local20 kLocal20;
	unsigned __int64 v0 = apArg2->u100;
	kLocal20.p0 = &kLocal18;
	kLocal18.u0 = 0;
	kLocalm28.pVtable = GameScript_LinkParentFunctor_lambda_c273be97_vftable;
	kLocalm28.u10 = auiArg3;
	kLocalm28.p8 = &kLocal20;
	kLocalm28.u18 = auiArg4;
	ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(v0, &kLocalm28);
	return kLocal18.u0;
}
}   // namespace ns_GameScript_mem_ObjectReference_CountRefsLinkedToMe

// @f4 0x141404240
namespace ns_GameScript_mem_ObjectReference_CountLinkedRefChain {
// src: PC_PDB_2019 0x141404240

// Papyrus native ObjectReference.CountLinkedRefChain: walks the linked-ref chain for a keyword, stopping on a repeat.

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_vftable;

struct TESObjectREFR;
struct BGSKeyword;

struct ICachedErrorMessage {
    void* vtable;
};

struct CachedErrorMessageImpl : ICachedErrorMessage {
    void* lambda;
    BSFixedString name;
};

struct CountLambda {
    unsigned int* maxExpected;
};

struct VirtualMachine {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void LogError(const ICachedErrorMessage& message, unsigned int stackId, int severity);
};

struct BTreeNode {
    TESObjectREFR* keys[6];
    BTreeNode* children[7];
    unsigned int count;
};

struct ScrapSet {
    char allocBase[8];
    unsigned int size;
    unsigned int depth;
    BTreeNode* root;
    void* last;
};

void BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* self, BGSKeyword* keyword);
void BSTObjectArenaScrapAllocBase_ctor(ScrapSet* set);
void* BSTObjectArenaScrapAlloc_Allocate(ScrapSet* set, unsigned int size);
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(ScrapSet* set, TESObjectREFR** key, TESObjectREFR** value);
void BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(ScrapSet* set);

unsigned int GameScript_mem_ObjectReference_CountLinkedRefChain(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* self, BGSKeyword* keyword, unsigned int maxExpected)
{
    if (maxExpected > 0x80) {
        maxExpected = 0x80;
        CountLambda lambda;
        lambda.maxExpected = &maxExpected;
        CachedErrorMessageImpl message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7e875a23_vftable;
        message.lambda = &lambda;
        BSFixedString_ctor(&message.name);
        vm->LogError(message, stackId, 1);
        BSFixedString_dtor(&message.name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
    TESObjectREFR* pnext = TESObjectREFR_GetLinkedRef(self, keyword);
    ScrapSet alreadyFoundSet;
    BSTObjectArenaScrapAllocBase_ctor(&alreadyFoundSet);
    alreadyFoundSet.size = 0;
    alreadyFoundSet.depth = 6;
    alreadyFoundSet.root = 0;
    alreadyFoundSet.last = 0;
    BTreeNode* root = (BTreeNode*)BSTObjectArenaScrapAlloc_Allocate(&alreadyFoundSet, 0x80);
    root->count = 0;
    root->children[0] = 0;
    alreadyFoundSet.root = root;
    while (pnext != 0 && alreadyFoundSet.size < maxExpected) {
        BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(&alreadyFoundSet, &pnext, &pnext);
        pnext = TESObjectREFR_GetLinkedRef(pnext, keyword);
        if (pnext == 0)
            break;
        BTreeNode* node = alreadyFoundSet.root;
        while (node != 0) {
            unsigned int count = node->count;
            unsigned int low = 0;
            unsigned int high = count;
            while (low < high) {
                unsigned int mid = (low + high) >> 1;
                if ((uintptr_t)pnext <= (uintptr_t)node->keys[mid])
                    high = mid;
                else
                    low = mid + 1;
            }
            if (high < count && node->keys[high] == pnext) {
                pnext = 0;
                break;
            }
            node = node->children[high];
        }
    }
    unsigned int result = alreadyFoundSet.size;
    BSTBTreePolicy_dtor_TESObjectREFR_BSTScrapSet(&alreadyFoundSet);
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_CountLinkedRefChain

// @f4 0x1414043f0
namespace ns_BGSTESObjectREFRBindings_lambda_7e875a23_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Limiting_max_chain_length_to_u_u_is_too[];

extern "C" void* BGSTESObjectREFRBindings_lambda_7e875a23_operator_call(uint32_t** self, void* out)
{
    char buffer[0x400];
    uint32_t value = **self;
    BSsprintf_char_uint64(buffer, 0x400, str_Limiting_max_chain_length_to_u_u_is_too, 0x80, value);
    return BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_7e875a23_operator_call

// @f4 0x141404440
namespace ns_GameScript_mem_ObjectReference_CreateDetectionEvent {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};


struct TESObjectREFR;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
NiPoint3* TESObjectREFR_GetObjectCenter(TESObjectREFR* object, NiPoint3* center);
void AIProcess_SetActorsDetectionEvent(AIProcess* process, Actor* owner, NiPoint3* center, int soundLevel, TESObjectREFR* object);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_generate_a_detection_event_with_a;

// Papyrus native: raises a detection event from the owner actor at the reference's center.
void GameScript_mem_ObjectReference_CreateDetectionEvent(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* object, Actor* owner, int soundLevel)
{
    if (owner != nullptr) {
        AIProcess* process = owner->pCurrentProcess;
        if (process != nullptr) {
            NiPoint3 center;
            NiPoint3* centerPoint = TESObjectREFR_GetObjectCenter(object, &center);
            AIProcess_SetActorsDetectionEvent(process, owner, centerPoint, soundLevel, object);
        }
    } else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = &str_Cannot_generate_a_detection_event_with_a;
        BSFixedString_ctor(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_CreateDetectionEvent

// @f4 0x141404d40
namespace ns_GameScript_latentMem_ObjectReference_Disable {
// The callee takes the target, a byte-sized mode, an enable flag, the source
// object and the value.  src: reasoned name
extern "C" void GameScript_DisableImpl(void* target, unsigned char mode, bool enabled, void* source, uint32_t value);

// Applies the mode and value to the target on behalf of the source.
// src: reasoned name
void GameScript_latentMem_ObjectReference_Disable(void* source, uint32_t value, void* target, bool mode)
{
    GameScript_DisableImpl(target, mode, true, source, value);
}
}   // namespace ns_GameScript_latentMem_ObjectReference_Disable

// @f4 0x141404d70
namespace ns_GameScript_mem_ObjectReference_DisableLinkChain {
// src: PC_PDB_2019 0x1414055e0
// GameScript::`anonymous namespace'::mem_ObjectReference_EnableLinkChain
// (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp)

class BGSKeyword;

namespace BSScript
{
	class IVirtualMachine;
}

class TESObjectREFR
{
public:
	TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) throw();
};

struct BSTObjectArenaScrapAllocBase
{
	BSTObjectArenaScrapAllocBase();

	void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const throw();
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
};

template <class Key, class Value, class EntryT, class Allocator, unsigned int NODE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
	struct Node
	{
		Key keys[6];
		Node* children[7];
		unsigned int uiCount;
	};

	BSTBTreePolicy() : uiSize(0), uiMaxKeys(6), pRoot(0), pFreeNode(0)
	{
		Node* pNode = (Node*)this->Allocate(NODE_SIZE);
		pNode->uiCount = 0;
		pNode->children[0] = 0;
		pRoot = pNode;
	}

	~BSTBTreePolicy();

	bool SetAtImpl(const Key& arKey, const Value& arValue) throw();

	bool Contains(const Key& arKey) const
	{
		for (const Node* pNode = pRoot; pNode; )
		{
			unsigned int uiLow = 0;
			unsigned int uiHigh = pNode->uiCount;
			if (uiHigh)
			{
				do
				{
					unsigned int uiMid = (uiLow + uiHigh) >> 1;
					if (arKey <= pNode->keys[uiMid])
						uiHigh = uiMid;
					else
						uiLow = uiMid + 1;
				} while (uiLow < uiHigh);
				if (uiHigh < pNode->uiCount && pNode->keys[uiHigh] == arKey)
					return true;
			}
			pNode = pNode->children[uiHigh];
		}
		return false;
	}

	unsigned int uiSize;
	unsigned int uiMaxKeys;
	Node* pRoot;
	Node* pFreeNode;
};

void GameScript_DisableImpl(TESObjectREFR* apRef, bool abFadeIn, bool abUnused, BSScript::IVirtualMachine* apVM, unsigned int auiStackID) throw();

namespace GameScript
{
	namespace
	{
		void mem_ObjectReference_EnableLinkChain(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, bool arg2)
		{
			TESObjectREFR* pnext = apSelf->GetLinkedRef(arg1);
			BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> alreadyFoundSet;
			while (pnext)
			{
				alreadyFoundSet.SetAtImpl(pnext, pnext);
				GameScript_DisableImpl(pnext, arg2, false, apVM, auiStackID);
				pnext = pnext->GetLinkedRef(arg1);
				if (pnext && alreadyFoundSet.Contains(pnext))
					pnext = 0;
			}
		}
	}
}
}   // namespace ns_GameScript_mem_ObjectReference_DisableLinkChain

// @f4 0x141404ed0
namespace ns_GameScript_mem_ObjectReference_DisableNoWait {
void GameScript_DisableImpl(void* a1, unsigned char a2, unsigned char a3, void* a4, int a5);

void GameScript_mem_ObjectReference_DisableNoWait(void* a1, int a2, void* a3, unsigned char a4)
{
    GameScript_DisableImpl(a3, a4, 0, a1, a2);
}
}   // namespace ns_GameScript_mem_ObjectReference_DisableNoWait

// @f4 0x141405240
namespace ns_GameScript_latentMem_ObjectReference_DropFirstObject {
struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Data {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Handle {
    Form* form;
    Data* data;
};

Handle* TESObjectREFR_GetInventoryItemAt(void* object, uint32_t flags);
void GameScript_DropObjectHelper(void* self, uint32_t id, void* object, Form* form, uint32_t count, uint8_t flag);

void GameScript_latentMem_ObjectReference_DropFirstObject(void* self, uint32_t id, void* object, uint8_t flag)
{
    Handle* handle = TESObjectREFR_GetInventoryItemAt(object, 0);
    uint32_t count = 1;
    Form* form;
    if (handle)
    {
        form = handle->form;
        if (form && form->formType == 0x2c)
            count = handle->data->count;
    }
    else
        form = 0;
    GameScript_DropObjectHelper(self, id, object, form, count, flag);
}
}   // namespace ns_GameScript_latentMem_ObjectReference_DropFirstObject

// @f4 0x1414052d0
namespace ns_GameScript_latentMem_ObjectReference_DropObject {
void GameScript_DropObjectHelper(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char);

void GameScript_latentMem_ObjectReference_DropObject(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	GameScript_DropObjectHelper(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, 0);
}
}   // namespace ns_GameScript_latentMem_ObjectReference_DropObject

// @f4 0x141405500
namespace ns_GameScript_latentMem_ObjectReference_Enable {
// src: reasoned name (queue a scatter job with the default argument slot).

extern "C" void GameScript_EnableImpl(void* target, uint8_t kind, uint8_t enabled, void* owner,
                              int32_t value);

void GameScript_latentMem_ObjectReference_Enable(void* owner, int32_t value, void* target, uint8_t kind)
{
    GameScript_EnableImpl(target, kind, 1, owner, value);
}
}   // namespace ns_GameScript_latentMem_ObjectReference_Enable

// @f4 0x141405530
namespace ns_GameScript_mem_ObjectReference_EnableFastTravel {
// src: reasoned (a reference with a change-flag setter in slot 13)
class TESObjectREFR
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void AddChange(uint32_t flags); // slot 13
};

void* TESObjectREFR_GetMapMarkerData(TESObjectREFR* ref);                    // the map marker data, or NULL
void  MapMarkerData_SetTravelLoc(void* marker, bool flag);                         // sets the marker's flag
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* buffer);  // the reference's handle
void  TravelMarkerStateChange_NotifyOfChange(void* handle, void* marker, void* unk1, void* unk2);
void  GameScript_LogFormError_TESForm(TESObjectREFR* ref, const char* error, void* vm, uint32_t stackId, uint32_t severity);

// Papyrus native: sets the map marker flag of the reference, or reports that it is not a map marker.
void GameScript_mem_ObjectReference_EnableFastTravel(void* vm, uint32_t stackId, TESObjectREFR* ref, bool flag)
{
    if (TESObjectREFR_GetMapMarkerData(ref))
    {
        MapMarkerData_SetTravelLoc(TESObjectREFR_GetMapMarkerData(ref), flag);
        ref->AddChange(0x80000000);
        void* marker = TESObjectREFR_GetMapMarkerData(ref);
        uint32_t buffer;
        TravelMarkerStateChange_NotifyOfChange(TESObjectREFR_GetHandle(ref, &buffer), marker, NULL, NULL);
    }
    else
    {
        GameScript_LogFormError_TESForm(ref, "is not a map marker", vm, stackId, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_EnableFastTravel

// @f4 0x1414055e0
namespace ns_GameScript_mem_ObjectReference_EnableLinkChain {
// src: PC_PDB_2019 0x1414055e0
// GameScript::`anonymous namespace'::mem_ObjectReference_EnableLinkChain
// (Game/Script/Bindings/BGSTESObjectREFRBindings.cpp)

class BGSKeyword;

namespace BSScript
{
	class IVirtualMachine;
}

class TESObjectREFR
{
public:
	TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword) throw();
};

struct BSTObjectArenaScrapAllocBase
{
	BSTObjectArenaScrapAllocBase();

	void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const throw();
};

template <class T>
class BSTScrapSet
{
public:
	struct Entry
	{
	};
};

template <class Key, class Value, class EntryT, class Allocator, unsigned int NODE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
	struct Node
	{
		Key keys[6];
		Node* children[7];
		unsigned int uiCount;
	};

	BSTBTreePolicy() : uiSize(0), uiMaxKeys(6), pRoot(0), pFreeNode(0)
	{
		Node* pNode = (Node*)this->Allocate(NODE_SIZE);
		pNode->uiCount = 0;
		pNode->children[0] = 0;
		pRoot = pNode;
	}

	~BSTBTreePolicy();

	bool SetAtImpl(const Key& arKey, const Value& arValue) throw();

	bool Contains(const Key& arKey) const
	{
		for (const Node* pNode = pRoot; pNode; )
		{
			unsigned int uiLow = 0;
			unsigned int uiHigh = pNode->uiCount;
			if (uiHigh)
			{
				do
				{
					unsigned int uiMid = (uiLow + uiHigh) >> 1;
					if (arKey <= pNode->keys[uiMid])
						uiHigh = uiMid;
					else
						uiLow = uiMid + 1;
				} while (uiLow < uiHigh);
				if (uiHigh < pNode->uiCount && pNode->keys[uiHigh] == arKey)
					return true;
			}
			pNode = pNode->children[uiHigh];
		}
		return false;
	}

	unsigned int uiSize;
	unsigned int uiMaxKeys;
	Node* pRoot;
	Node* pFreeNode;
};

void GameScript_EnableImpl(TESObjectREFR* apRef, bool abFadeIn, bool abUnused, BSScript::IVirtualMachine* apVM, unsigned int auiStackID) throw();

namespace GameScript
{
	namespace
	{
		void mem_ObjectReference_EnableLinkChain(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, bool arg2)
		{
			TESObjectREFR* pnext = apSelf->GetLinkedRef(arg1);
			BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> alreadyFoundSet;
			while (pnext)
			{
				alreadyFoundSet.SetAtImpl(pnext, pnext);
				GameScript_EnableImpl(pnext, arg2, false, apVM, auiStackID);
				pnext = pnext->GetLinkedRef(arg1);
				if (pnext && alreadyFoundSet.Contains(pnext))
					pnext = 0;
			}
		}
	}
}
}   // namespace ns_GameScript_mem_ObjectReference_EnableLinkChain

// @f4 0x141405740
namespace ns_GameScript_mem_ObjectReference_EnableNoWait {
void GameScript_EnableImpl(void*, uint8_t, uint32_t, void*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_EnableNoWait(void* p0, uint32_t p1, void* p2, uint8_t p3)
{
    GameScript_EnableImpl(p2, p3, 0, p0, p1);
}
}   // namespace ns_GameScript_mem_ObjectReference_EnableNoWait

// @f4 0x141405ab0
namespace ns_BGSTESObjectREFRBindings_lambda_f0f57a00_operator_call {
// <lambda_f0f57a000f897cf3460a25989eb48a00>::operator()  src: PDB 1.10.155
// Collector body of the reference-binding pass: appends every bound object whose form
// the pass visits to the caller's array, and always continues the walk.

// Element vtable slots of the form hierarchy up to IsBoundObject (slot 0x2E, first at the
// base component's destructor).  src: PDB 1.10.155
class BaseFormComponent {
public:
    virtual void Destroy(bool a_delete);      // 00
    virtual uint32_t GetFormComponentType();  // 01
    virtual void InitializeDataComponent();   // 02
    virtual void ClearDataComponent();        // 03
    virtual void InitComponent();             // 04
    virtual void CopyComponent();             // 05
    virtual void CopyComponentTo();           // 06
};

class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();                             // 07
    virtual void ClearData();                                  // 08
    virtual bool Load(void* apFile);                           // 09
    virtual bool LoadPartial(void* apFile);                    // 0A
    virtual bool LoadEdit(void* apFile);                       // 0B
    virtual TESForm* CreateDuplicateForm(bool a_newEditorID);  // 0C
    virtual bool AddChange(uint32_t a_flags);                  // 0D
    virtual void RemoveChange(uint32_t a_flags);               // 0E
    virtual bool FindInFileFast(void* apFile);                  // 0F
    virtual bool CheckSaveGame(void* apBuffer);                 // 10
    virtual void SaveGame(void* apBuffer);                      // 11
    virtual void LoadGame(void* apBuffer);                      // 12
    virtual void InitLoadGame(void* apBuffer);                  // 13
    virtual void FinishLoadGame(void* apBuffer);                // 14
    virtual void Revert(void* apBuffer);                        // 15
    virtual void InitItemImpl();                                // 16
    virtual void* GetRevertFile();                              // 17
    virtual void* GetDescriptionOwnerFile();                    // 18
    virtual int32_t GetSavedFormType();                         // 19
    virtual void GetFormDetailedString(char* apDest, uint32_t a_size);  // 1A
    virtual bool GetKnown();                                    // 1B
    virtual bool GetRandomAnim();                               // 1C
    virtual bool GetPlayable(void* apData);                     // 1D
    virtual bool IsHeadingMarker();                             // 1E
    virtual bool IsHeadtrackMarker();                           // 1F
    virtual bool GetDangerous();                                // 20
    virtual bool QHasCurrents();                                // 21
    virtual bool GetObstacle();                                 // 22
    virtual bool QIsLODLandObject();                            // 23
    virtual bool GetOnLocalMap();                               // 24
    virtual bool GetMustUpdate();                               // 25
    virtual void SetOnLocalMap(bool a_val);                      // 26
    virtual bool GetIgnoredBySandbox();                         // 27
    virtual void SetDelete(bool a_deleted);                      // 28
    virtual void SetAltered(bool a_altered);                     // 29
    virtual void SaveObjectBound();                              // 2A
    virtual void LoadObjectBound(void* apFile);                  // 2B
    virtual void SavePreviewTransform(int32_t a_chunk);           // 2C
    virtual void LoadPreviewTransform(void* apFile);              // 2D
    virtual bool IsBoundObject();                                // 2E
};

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>; its layout is the callee's business.
class BSTArrayScrapBoundObjects;

uint32_t AddUnique_TESBoundObject_BSScrapArrayAllocator(BSTArrayScrapBoundObjects* apArray, TESForm* const* apItem);

__int64 BGSTESObjectREFRBindings_lambda_f0f57a00_operator_call(BSTArrayScrapBoundObjects** apArray, TESForm* apOther)
{
    if (apOther != nullptr && apOther->IsBoundObject()) {
        TESForm* apItem = apOther;
        AddUnique_TESBoundObject_BSScrapArrayAllocator(*apArray, &apItem);
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_f0f57a00_operator_call

// @f4 0x141405e30
namespace ns_BGSTESObjectREFRBindings_lambda_c7f7a956_operator_call {
uint64_t AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(uint64_t, uint64_t);

uint32_t BGSTESObjectREFRBindings_lambda_c7f7a956_operator_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    if (arg2 == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 4) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = arg2;
    AddUnique_BGSKeyword_BSScrapArrayAllocator_BGSAttachParentArray(value2, reinterpret_cast<uintptr_t>(&outputValue1));
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_c7f7a956_operator_call

// @f4 0x141406050
namespace ns_GameScript_mem_ObjectReference_GetActorOwner {
// The descriptor the caller supplies for the lookup.
struct LookupHandle {
    void*    entry;  // +0x00
    void*    table;  // +0x08
    uint16_t index;  // +0x10
};

// Entry reached through the handle; the form to test sits at +0x100.
struct LookupEntry {
    uint8_t pad[0x100];
    void*   form;  // +0x100
};

// The resolved form carries a one-byte kind selector at +0x1a.
struct ResolvedForm {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t  unk14, unk15, unk16, unk17, unk18, unk19;
    uint8_t  kind;  // +0x1a
};

void* ExtraDataList_GetOwner(void* form);
void GameScript_ReadInventoryObj_lambda_3586aa96(void* table, uint16_t index, void**** out);

// GameScript_mem_ObjectReference_GetActorOwner: resolves the form named by the handle, falling back to a
// table lookup when the handle carries no direct entry.
void* GameScript_mem_ObjectReference_GetActorOwner(void* unusedA, void* unusedB, LookupHandle* handle)
{
    void* result = nullptr;
    void** slot = &result;
    void*** holder;

    if (handle->entry != nullptr)
    {
        void* form = ExtraDataList_GetOwner(((LookupEntry*)handle->entry)->form);
        if (form != nullptr && ((ResolvedForm*)form)->kind == '-')
            *slot = form;
    }
    else
    {
        holder = &slot;
        GameScript_ReadInventoryObj_lambda_3586aa96(handle->table, handle->index, &holder);
    }

    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetActorOwner

// @f4 0x1414060e0
namespace ns_BGSTESObjectREFRBindings_lambda_527243cd_operator_call {
char* ExtraDataList_GetOwner(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_527243cd_operator_call(char* arg0, char* arg1)
{
    char* result1 = ExtraDataList_GetOwner(arg1);
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        if (value2 == 0x2D) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<char**>(value3) = result1;
        }
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_527243cd_operator_call

// @f4 0x141406110
namespace ns_GameScript_mem_ObjectReference_GetActorRefOwner {
uint64_t GameScript_ReadExtraData_lambda_77ed0261(uint64_t, uint64_t);

uint64_t GameScript_mem_ObjectReference_GetActorRefOwner(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = reinterpret_cast<uintptr_t>(&outputValue2);
    outputValue2 = 0;
    GameScript_ReadExtraData_lambda_77ed0261(arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue2;
    return value4;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetActorRefOwner

// @f4 0x141406160
namespace ns_BGSTESObjectREFRBindings_lambda_77ed0261_operator_call {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

unsigned __int64 ExtraDataList_GetOwnerAsRef(unsigned __int64);

void BGSTESObjectREFRBindings_lambda_77ed0261_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = ExtraDataList_GetOwnerAsRef(auiArg1);
	unsigned __int64 v0 = r0;
	apThis->p0->u0 = v0;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_77ed0261_operator_call

// @f4 0x141406190
namespace ns_GameScript_mem_ObjectReference_GetActorsLinkedToMe {
// src: PC_PDB_2019 0x141406190
// GameScript::`anonymous namespace'::mem_ObjectReference_GetActorsLinkedToMe

extern "C" void* BSScript_ArrayWrapper_Actor_QTypeInfo(void* sret, void* vm);
extern "C" void BSScript_Variable_Cleanup(void* var);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, void* functor, unsigned int a, unsigned int b);
extern "C" void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(void* list, void* functor);
extern "C" void BSScript_ArrayWrapper_Actor_ReplaceArray_BSScrapArrayAllocator(void* result, void* array, void* vm);
extern "C" void BSScrapArrayAllocator_Deallocate(void* alloc);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

// vtables used by the inline functors: src: RTTI
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern char GameScript_LinkParentFunctor_lambda_10580ac7_vftable[];

struct Actor;
struct BGSKeyword;

struct TESObjectREFR {
    uint8_t pad[0x100];
    void* extraList;
};

struct ScrapAlloc {
    uint64_t field0;
    uint64_t field1;
    uint32_t field2;
};

struct MyArray {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

struct ScrapFunctor {
    void* vptr;
    ScrapAlloc* alloc;
};

struct LinkLambda {
    ScrapAlloc* array;
};

struct LinkFunctor {
    void* vptr;
    LinkLambda* lambda;
    BGSKeyword* arg1;
    BGSKeyword* arg2;
};

struct VariableScratch {
    uint64_t field0;
    uint64_t field1;
};

struct ResultScratch {
    union {
        uint64_t word;
        uint32_t dword;
    } first;
    uint64_t second;
};

union EarlyScratch {
    uint64_t typeInfo;
    LinkLambda lambda;
};

union LateScratch {
    VariableScratch var;
    ScrapFunctor sf;
    LinkFunctor lf;
};

struct Frame {
    LateScratch late;
    MyArray array;
};

ResultScratch* GameScript_mem_ObjectReference_GetActorsLinkedToMe(ResultScratch* out, void* vm, unsigned int stackId,
                             TESObjectREFR* self, BGSKeyword* arg1, BGSKeyword* arg2)
{
    out->first.word = 0;
    out->first.dword = 0;
    out->second = 0;

    EarlyScratch early;
    void* tiRet = BSScript_ArrayWrapper_Actor_QTypeInfo(&early, vm);

    Frame frame;
    uint64_t save0 = out->first.word;
    out->first.word = *(uint64_t*)tiRet;
    frame.late.var.field0 = save0;
    uint64_t save1 = out->second;
    out->second = 0;
    frame.late.var.field1 = save1;
    BSScript_Variable_Cleanup(&frame.late.var);

    frame.array.alloc.field0 = 0;
    frame.array.alloc.field1 = 0;
    frame.array.alloc.field2 = 0;
    BSTArrayBase_ctor(&frame.array.base);

    frame.late.sf.vptr = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    frame.late.sf.alloc = &frame.array.alloc;
    unsigned int count = 8;
    BSTArrayBase_InitialReserve(&frame.array.base, &frame.late.sf, count, count);

    void* list = self->extraList;

    early.lambda.array = &frame.array.alloc;

    frame.late.lf.vptr = GameScript_LinkParentFunctor_lambda_10580ac7_vftable;
    frame.late.lf.lambda = &early.lambda;
    frame.late.lf.arg1 = arg1;
    frame.late.lf.arg2 = arg2;

    ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(list, &frame.late.lf);
    BSScript_ArrayWrapper_Actor_ReplaceArray_BSScrapArrayAllocator(out, &frame.array, vm);

    if (frame.array.alloc.field1 != 0) {
        BSScrapArrayAllocator_Deallocate(&frame.array.alloc);
        frame.array.base.size = 0;
    }
    BSTArrayBase_dtor(&frame.array.base);
    return out;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetActorsLinkedToMe

// @f4 0x1414062c0
namespace ns_BGSTESObjectREFRBindings_lambda_10580ac7_operator_call {
// src: PC_PDB_2019 0x1414062c0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t BGSTESObjectREFRBindings_lambda_10580ac7_operator_call(uint64_t a0, uint8_t* a1)
{
    uint64_t l18[2];
    uint8_t t0;
    uint64_t t1;
    uint64_t r2;
    uint64_t t3;
    uint32_t t4;
    uint32_t r5;
    t0 = *(uint8_t*)(a1 + 0x1a);
    if ((((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0) != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0));
        r2 = ((uint64_t (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x600))(((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0), 0);
        if (((uint8_t)r2 == (uint8_t)0x0)) {
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)a0);
            t4 = *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x10);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t3;
            r5 = BSTArrayBase_AddUninitialized((uint8_t*)(t3 + (uint64_t)0x18), ((uint8_t*)l18), t4, 8);
            if ((r5 != 0xffffffffu)) {
                if (((*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + ((uint64_t)r5 * (uint64_t)8)) != (uint64_t)0)) {
                    *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) + ((uint64_t)r5 * (uint64_t)8))) = ((t0 == (uint8_t)0x41) ? (uint64_t)a1 : (uint64_t)0);
                    return 1;
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_10580ac7_operator_call

// @f4 0x141406360
namespace ns_GameScript_mem_ObjectReference_GetRefsLinkedToMe {
// src: PC_PDB_2019 0x141406190
// GameScript::`anonymous namespace'::mem_ObjectReference_GetActorsLinkedToMe

extern "C" void* BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(void* sret, void* vm);
extern "C" void BSScript_Variable_Cleanup(void* var);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, void* functor, unsigned int a, unsigned int b);
extern "C" void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(void* list, void* functor);
extern "C" void BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(void* result, void* array, void* vm);
extern "C" void BSScrapArrayAllocator_Deallocate(void* alloc);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

// vtables used by the inline functors: src: RTTI
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern char GameScript_LinkParentFunctor_lambda_e776a429_vftable[];

struct Actor;
struct BGSKeyword;

struct TESObjectREFR {
    uint8_t pad[0x100];
    void* extraList;
};

struct ScrapAlloc {
    uint64_t field0;
    uint64_t field1;
    uint32_t field2;
};

struct MyArray {
    ScrapAlloc alloc;
    BSTArrayBase base;
};

struct ScrapFunctor {
    void* vptr;
    ScrapAlloc* alloc;
};

struct LinkLambda {
    ScrapAlloc* array;
};

struct LinkFunctor {
    void* vptr;
    LinkLambda* lambda;
    BGSKeyword* arg1;
    BGSKeyword* arg2;
};

struct VariableScratch {
    uint64_t field0;
    uint64_t field1;
};

struct ResultScratch {
    union {
        uint64_t word;
        uint32_t dword;
    } first;
    uint64_t second;
};

union EarlyScratch {
    uint64_t typeInfo;
    LinkLambda lambda;
};

union LateScratch {
    VariableScratch var;
    ScrapFunctor sf;
    LinkFunctor lf;
};

struct Frame {
    LateScratch late;
    MyArray array;
};

ResultScratch* GameScript_mem_ObjectReference_GetRefsLinkedToMe(ResultScratch* out, void* vm, unsigned int stackId,
                             TESObjectREFR* self, BGSKeyword* arg1, BGSKeyword* arg2)
{
    out->first.word = 0;
    out->first.dword = 0;
    out->second = 0;

    EarlyScratch early;
    void* tiRet = BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(&early, vm);

    Frame frame;
    uint64_t save0 = out->first.word;
    out->first.word = *(uint64_t*)tiRet;
    frame.late.var.field0 = save0;
    uint64_t save1 = out->second;
    out->second = 0;
    frame.late.var.field1 = save1;
    BSScript_Variable_Cleanup(&frame.late.var);

    frame.array.alloc.field0 = 0;
    frame.array.alloc.field1 = 0;
    frame.array.alloc.field2 = 0;
    BSTArrayBase_ctor(&frame.array.base);

    frame.late.sf.vptr = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    frame.late.sf.alloc = &frame.array.alloc;
    unsigned int count = 8;
    BSTArrayBase_InitialReserve(&frame.array.base, &frame.late.sf, count, count);

    void* list = self->extraList;

    early.lambda.array = &frame.array.alloc;

    frame.late.lf.vptr = GameScript_LinkParentFunctor_lambda_e776a429_vftable;
    frame.late.lf.lambda = &early.lambda;
    frame.late.lf.arg1 = arg1;
    frame.late.lf.arg2 = arg2;

    ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(list, &frame.late.lf);
    BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(out, &frame.array, vm);

    if (frame.array.alloc.field1 != 0) {
        BSScrapArrayAllocator_Deallocate(&frame.array.alloc);
        frame.array.base.size = 0;
    }
    BSTArrayBase_dtor(&frame.array.base);
    return out;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetRefsLinkedToMe

// @f4 0x141406490
namespace ns_BGSTESObjectREFRBindings_lambda_e776a429_operator_call {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A scrap array of pointers.
struct PointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t Push(void* a_item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(void*));
        if (index != 0xFFFFFFFF)
            new (&static_cast<void**>(data)[index]) void*(a_item);
        return index;
    }
};

// Something that collects pointers into a scrap array it does not own.
struct PointerCollector {
    PointerScrapArray* m_array;

    uint32_t BGSTESObjectREFRBindings_lambda_e776a429_operator_call(void* a_item);
};

// Appends a_item to the collector's array (nothing is stored when the array could not grow); always returns 1, so
// the caller goes on to the next item.
uint32_t PointerCollector::BGSTESObjectREFRBindings_lambda_e776a429_operator_call(void* a_item)
{
    m_array->Push(a_item);
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_e776a429_operator_call

// @f4 0x141406510
namespace ns_GameScript_mem_ObjectReference_GetAngleX {
namespace BSScript { class IVirtualMachine; }

extern float RAD_TO_DEG_BGSTESObjectREFRBindings;   // degrees per radian

namespace GameScript {

// src: STRING "GetAngleX" (native function of the script class ObjectReference)
float mem_ObjectReference_GetAngleX(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef)
{
    return RAD_TO_DEG_BGSTESObjectREFRBindings * apRef->data.Angle.x;
}

}
}   // namespace ns_GameScript_mem_ObjectReference_GetAngleX

// @f4 0x141406530
namespace ns_GameScript_mem_ObjectReference_GetAngleY {
namespace BSScript { class IVirtualMachine; }

extern float RAD_TO_DEG_BGSTESObjectREFRBindings;   // degrees per radian

namespace GameScript {

// src: STRING "GetAngleY" (native function of the script class ObjectReference)
float mem_ObjectReference_GetAngleY(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef)
{
    return RAD_TO_DEG_BGSTESObjectREFRBindings * apRef->data.Angle.y;
}

}
}   // namespace ns_GameScript_mem_ObjectReference_GetAngleY

// @f4 0x141406550
namespace ns_GameScript_mem_ObjectReference_GetAngleZ {
namespace BSScript { class IVirtualMachine; }

extern float RAD_TO_DEG_BGSTESObjectREFRBindings;   // degrees per radian

namespace GameScript {

// src: STRING "GetAngleZ" (native function of the script class ObjectReference)
float mem_ObjectReference_GetAngleZ(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef)
{
    return RAD_TO_DEG_BGSTESObjectREFRBindings * apRef->data.Angle.z;
}

}
}   // namespace ns_GameScript_mem_ObjectReference_GetAngleZ

// @f4 0x141406570
namespace ns_GameScript_mem_ObjectReference_GetAnimationVariableBool {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_cannot_fetch_variable_named_s_of_type_bo[];

class Source
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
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
    virtual void v20();
    virtual bool V21(void* key, bool* result);
};

struct Context
{
    char pad00[0x48];
    Source source;           // 0x48
};

const char* BSFixedString_QString(void* key);
void GameScript_LogFormError_TESForm(Context* ctx, const char* text, void* self, int arg, int severity);

class Owner
{
public:
    bool GameScript_mem_ObjectReference_GetAnimationVariableBool(int arg, Context* ctx, void* key);
};

bool Owner::GameScript_mem_ObjectReference_GetAnimationVariableBool(int arg, Context* ctx, void* key)
{
    char buffer[0x400];
    bool result = false;
    if (!ctx->source.V21(key, &result))
    {
        FormatTextBuffer(buffer, sizeof(buffer), str_cannot_fetch_variable_named_s_of_type_bo, BSFixedString_QString(key));
        GameScript_LogFormError_TESForm(ctx, buffer, this, arg, 2);
    }
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetAnimationVariableBool

// @f4 0x141406620
namespace ns_GameScript_mem_ObjectReference_GetAnimationVariableInt {
class BSFixedString
{
public:
	const char* QString() const;

	struct Entry* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

class BSHandleRefObject
{
public:
	virtual ~BSHandleRefObject();

	volatile long m_uiRefCount;
};

template <class Event> class BSTEventSink
{
public:
	virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
struct BGSInventoryListEventEvent;

// src: modding community (virtual function order)
class IAnimationGraphManagerHolder
{
public:
	virtual ~IAnimationGraphManagerHolder();
	virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl(bool abActive);
	virtual bool GetAnimationGraphManagerImpl(void* arManager) const;
	virtual bool SetAnimationGraphManagerImpl(const void* arManager);
	virtual bool PopulateGraphNodesToTarget(void* arNodes) const;
	virtual bool ConstructAnimationGraph(void* arGraph);
	virtual bool InitializeAnimationGraphVariables(const void* arGraph) const;
	virtual bool SetupAnimEventSinks(const void* arGraph);
	virtual void DestroyAnimationGraph();
	virtual void* GetAnimationGraphManagerLock() const;
	virtual void PostChangeAnimationManager(const void* arOldGraph, const void* arNewGraph);
	virtual bool ShouldUpdateAnimation();
	virtual uint32_t GetGraphVariableCacheSize() const;
	virtual bool GetGraphVariableFloatByID(uint32_t auiVariableID, float& arValue) const;
	virtual bool GetGraphVariableBoolByID(uint32_t auiVariableID, bool& arValue) const;
	virtual bool GetGraphVariableIntByID(uint32_t auiVariableID, int& arValue) const;
	virtual bool GetGraphVariableFloat(const BSFixedString& arVariable, float& arValue) const;
	virtual bool GetGraphVariableBool(const BSFixedString& arVariable, bool& arValue) const;
	virtual bool GetGraphVariableInt(const BSFixedString& arVariable, int& arValue) const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEventEvent>,
                      public IAnimationGraphManagerHolder
{
};

namespace BSScript
{
	class IVirtualMachine;

	class ErrorLogger
	{
	public:
		enum Severity
		{
			kInfo,
			kWarning,
			kError,
			kFatal
		};
	};
}

namespace GameScript
{
	void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
	                  BSScript::ErrorLogger::Severity aeSeverity);

	// src: PC_PDB_2019 0x141406620
	int mem_ObjectReference_GetAnimationVariableInt(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
	                                                const BSFixedString& arg1)
	{
		int iret = 0;
		if (!apSelf->GetGraphVariableInt(arg1, iret))
		{
			char smessageBuffer[1024];
			FormatTextBuffer(smessageBuffer, sizeof(smessageBuffer), "cannot fetch variable named %s of type int, returning 0",
			                 arg1.QString());
			LogFormError(apSelf, smessageBuffer, apVM, auiStackID, BSScript::ErrorLogger::kError);
		}
		return iret;
	}
}
}   // namespace ns_GameScript_mem_ObjectReference_GetAnimationVariableInt

// @f4 0x1414066d0
namespace ns_GameScript_mem_ObjectReference_GetAnimationVariableFloat {
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

class TESForm;

// Value lookup interface; slot 19 reads a form's value.
class ValueProvider
{
public:
    virtual void Function000();
    virtual void Function001();
    virtual void Function002();
    virtual void Function003();
    virtual void Function004();
    virtual void Function005();
    virtual void Function006();
    virtual void Function007();
    virtual void Function008();
    virtual void Function009();
    virtual void Function010();
    virtual void Function011();
    virtual void Function012();
    virtual void Function013();
    virtual void Function014();
    virtual void Function015();
    virtual void Function016();
    virtual void Function017();
    virtual void Function018();
    virtual bool GetValue(TESForm* form, float* value);
};

// Object that owns a value provider at 0x48 and reports errors.
struct ValueOwner
{
    uint8_t pad00[0x48];
    ValueProvider provider;  // 0x48
};

struct ErrorSource;

extern const char str_cannot_fetch_variable_named_s_of_type_fl[];

const char* BSFixedString_QString(TESForm* form);
void GameScript_LogFormError_TESForm(ValueOwner* owner, const char* message, ErrorSource* source, uint32_t line, int severity);

// Reads a form's value from the owner, reporting an error naming the form when it has none.
float GameScript_mem_ObjectReference_GetAnimationVariableFloat(ErrorSource* source, uint32_t line, ValueOwner* owner, TESForm* form)
{
    float value = 0.0f;
    if (!owner->provider.GetValue(form, &value))
    {
        char message[1024];
        FormatTextBuffer(message, sizeof(message), str_cannot_fetch_variable_named_s_of_type_fl, BSFixedString_QString(form));
        GameScript_LogFormError_TESForm(owner, message, source, line, 2);
    }
    return value;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetAnimationVariableFloat

// @f4 0x141406780
namespace ns_GameScript_mem_ObjectReference_GetBaseObject {
struct Sub {
    uint8_t unk00[0xE0];
    void* pE0;
    uint8_t unkE8[0x18];
    void* p100;
};

struct Arg3 {
    Sub* sub;
    void* p08;
    uint16_t w10;
};

extern void* ExtraDataList_GetLevCreaOriginalBase(void* p100);
extern void GameScript_ReadInventoryObj_lambda_1bf5c43d(void* p8, uint16_t w10, void** outPtr);

// src: reasoned from disassembly
void* GameScript_mem_ObjectReference_GetBaseObject(int a1, int a2, Arg3* arg3) {
    Sub* b = arg3->sub;
    void* res = 0;
    if (b) {
        res = ExtraDataList_GetLevCreaOriginalBase(b->p100);
        if (res) {
            return res;
        }
        return b->pE0;
    }
    void* tmp = &res;
    GameScript_ReadInventoryObj_lambda_1bf5c43d(arg3->p08, arg3->w10, &tmp);
    return res;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetBaseObject

// @f4 0x141406800
namespace ns_BGSTESObjectREFRBindings_lambda_1bf5c43d_operator_call {
char* ExtraDataList_GetLevCreaOriginalBase(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_1bf5c43d_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg2 + 0x18));
    char* result2 = ExtraDataList_GetLevCreaOriginalBase(value1);
    char* value3 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>(value3) = result2;
    char* value4 = *reinterpret_cast<char**>(arg0);
    char* value5 = *reinterpret_cast<char**>(value4);
    if (value5 == 0) {
        char* value6 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(value4) = value6;
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_1bf5c43d_operator_call

// @f4 0x1414068e0
namespace ns_GameScript_mem_ObjectReference_GetCurrentDestructionStage {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSDestructibleObjectForm_CalcDestructionStage(void*, void*, void*);

void GameScript_mem_ObjectReference_GetCurrentDestructionStage(void* apArg1, void* apArg2, void* apArg3)
{
    BGSDestructibleObjectForm_CalcDestructionStage(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_GetCurrentDestructionStage

// @f4 0x1414069a0
namespace ns_GameScript_mem_ObjectReference_GetFactionOwner {
// The lookup handle passed in by the caller.
struct LookupHandle {
    void*       entry;      // +0x00
    void*       table;      // +0x08
    uint16_t    index;      // +0x10
};

// The resolved object's descriptor byte at +0x1a identifies its kind (14 = expected).
struct ResolvedObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t  unk14, unk15, unk16, unk17, unk18, unk19;
    uint8_t  kind;
};

void* ExtraDataList_GetOwner(void* p);
void GameScript_ReadInventoryObj_lambda_c071646b(void* table, uint16_t index, void**** out);

void* GameScript_mem_ObjectReference_GetFactionOwner(void* unusedA, void* unusedB, LookupHandle* handle)
{
    void* result = nullptr;
    void** slot = &result;
    void*** holder;

    if (handle->entry != nullptr)
    {
        void* obj = ExtraDataList_GetOwner(*(void**)((char*)handle->entry + 0x100));
        if (obj != nullptr && ((ResolvedObject*)obj)->kind == 14)
            *slot = obj;
    }
    else
    {
        holder = &slot;
        GameScript_ReadInventoryObj_lambda_c071646b(handle->table, handle->index, &holder);
    }

    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetFactionOwner

// @f4 0x141406a30
namespace ns_BGSTESObjectREFRBindings_lambda_6569a06e_operator_call {
char* ExtraDataList_GetOwner(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_6569a06e_operator_call(char* arg0, char* arg1)
{
    char* result1 = ExtraDataList_GetOwner(arg1);
    if (result1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((result1 + 0x1A));
        if (value2 == 0xE) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<char**>(value3) = result1;
        }
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_6569a06e_operator_call

// @f4 0x141406bb0
namespace ns_GameScript_mem_ObjectReference_GetHeight {
// A record read by the comparison; the scalar of interest lives at +8.
struct ValueRecord {
    uint64_t unk00;
    float value;
};

// The small block each query fills in.
struct QueryResult {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

// Two output blocks kept together in one local object.
struct QueryPair {
    QueryResult first;
    QueryResult second;
};

// Table of query entries.  The two used slots are at +0x498 and +0x4a0.
typedef ValueRecord* (*QueryFn)(void* self, QueryResult* out);

struct QueryTable {
    QueryFn entries[149];
};

struct QueryObject {
    QueryTable* table;
};

// Difference between the values returned by the object's two queries.
// src: reasoned name (two vtable slots and a float subtraction)
float GameScript_mem_ObjectReference_GetHeight(int index, int flags, QueryObject* object) {
    QueryPair pair;
    ValueRecord* a = object->table->entries[148](object, &pair.first);
    ValueRecord* b = object->table->entries[147](object, &pair.second);
    return a->value - b->value;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetHeight

// @f4 0x141406c00
namespace ns_GameScript_mem_ObjectReference_GetItemCount {
void GameScript_GetItemCount(void*, void*, int, void*, uint32_t);

void GameScript_mem_ObjectReference_GetItemCount(void* object, uint32_t value, void* object2, void* object3)
{
    GameScript_GetItemCount(object2, object3, 0, object, value);
}
}   // namespace ns_GameScript_mem_ObjectReference_GetItemCount

// @f4 0x141406c30
namespace ns_GameScript_mem_ObjectReference_GetComponentCount {
void GameScript_GetItemCount(void*, void*, bool, void*, uint32_t);

void GameScript_mem_ObjectReference_GetComponentCount(void* object, uint32_t value, void* object2, void* object3)
{
    GameScript_GetItemCount(object2, object3, true, object, value);
}
}   // namespace ns_GameScript_mem_ObjectReference_GetComponentCount

// @f4 0x141406c60
namespace ns_GameScript_mem_ObjectReference_GetContainer {
struct Record
{
    unsigned char unknown[8];
    unsigned __int64 value;
};

unsigned __int64 GameScript_mem_ObjectReference_GetContainer(void*, void*, const Record* self)
{
    return self->value;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetContainer

// @f4 0x141406c70
namespace ns_GameScript_mem_ObjectReference_GetKey {
char* TESObjectREFR_GetLock(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_mem_ObjectReference_GetKey(char* arg0, char* arg1, char* arg2)
{
    char* result1 = TESObjectREFR_GetLock(arg2);
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>((result1 + 0x8));
        return value2;
    }
    return result1;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetKey

// @f4 0x141406ca0
namespace ns_GameScript_mem_ObjectReference_GetLength {
struct Scratch {
    uint8_t unknown000[0xc];
};

struct Result {
    uint8_t unknown000[4];
    float unknown004;
};

struct Object {
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void unknown120() = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void unknown140() = 0;
    virtual void unknown148() = 0;
    virtual void unknown150() = 0;
    virtual void unknown158() = 0;
    virtual void unknown160() = 0;
    virtual void unknown168() = 0;
    virtual void unknown170() = 0;
    virtual void unknown178() = 0;
    virtual void unknown180() = 0;
    virtual void unknown188() = 0;
    virtual void unknown190() = 0;
    virtual void unknown198() = 0;
    virtual void unknown1a0() = 0;
    virtual void unknown1a8() = 0;
    virtual void unknown1b0() = 0;
    virtual void unknown1b8() = 0;
    virtual void unknown1c0() = 0;
    virtual void unknown1c8() = 0;
    virtual void unknown1d0() = 0;
    virtual void unknown1d8() = 0;
    virtual void unknown1e0() = 0;
    virtual void unknown1e8() = 0;
    virtual void unknown1f0() = 0;
    virtual void unknown1f8() = 0;
    virtual void unknown200() = 0;
    virtual void unknown208() = 0;
    virtual void unknown210() = 0;
    virtual void unknown218() = 0;
    virtual void unknown220() = 0;
    virtual void unknown228() = 0;
    virtual void unknown230() = 0;
    virtual void unknown238() = 0;
    virtual void unknown240() = 0;
    virtual void unknown248() = 0;
    virtual void unknown250() = 0;
    virtual void unknown258() = 0;
    virtual void unknown260() = 0;
    virtual void unknown268() = 0;
    virtual void unknown270() = 0;
    virtual void unknown278() = 0;
    virtual void unknown280() = 0;
    virtual void unknown288() = 0;
    virtual void unknown290() = 0;
    virtual void unknown298() = 0;
    virtual void unknown2a0() = 0;
    virtual void unknown2a8() = 0;
    virtual void unknown2b0() = 0;
    virtual void unknown2b8() = 0;
    virtual void unknown2c0() = 0;
    virtual void unknown2c8() = 0;
    virtual void unknown2d0() = 0;
    virtual void unknown2d8() = 0;
    virtual void unknown2e0() = 0;
    virtual void unknown2e8() = 0;
    virtual void unknown2f0() = 0;
    virtual void unknown2f8() = 0;
    virtual void unknown300() = 0;
    virtual void unknown308() = 0;
    virtual void unknown310() = 0;
    virtual void unknown318() = 0;
    virtual void unknown320() = 0;
    virtual void unknown328() = 0;
    virtual void unknown330() = 0;
    virtual void unknown338() = 0;
    virtual void unknown340() = 0;
    virtual void unknown348() = 0;
    virtual void unknown350() = 0;
    virtual void unknown358() = 0;
    virtual void unknown360() = 0;
    virtual void unknown368() = 0;
    virtual void unknown370() = 0;
    virtual void unknown378() = 0;
    virtual void unknown380() = 0;
    virtual void unknown388() = 0;
    virtual void unknown390() = 0;
    virtual void unknown398() = 0;
    virtual void unknown3a0() = 0;
    virtual void unknown3a8() = 0;
    virtual void unknown3b0() = 0;
    virtual void unknown3b8() = 0;
    virtual void unknown3c0() = 0;
    virtual void unknown3c8() = 0;
    virtual void unknown3d0() = 0;
    virtual void unknown3d8() = 0;
    virtual void unknown3e0() = 0;
    virtual void unknown3e8() = 0;
    virtual void unknown3f0() = 0;
    virtual void unknown3f8() = 0;
    virtual void unknown400() = 0;
    virtual void unknown408() = 0;
    virtual void unknown410() = 0;
    virtual void unknown418() = 0;
    virtual void unknown420() = 0;
    virtual void unknown428() = 0;
    virtual void unknown430() = 0;
    virtual void unknown438() = 0;
    virtual void unknown440() = 0;
    virtual void unknown448() = 0;
    virtual void unknown450() = 0;
    virtual void unknown458() = 0;
    virtual void unknown460() = 0;
    virtual void unknown468() = 0;
    virtual void unknown470() = 0;
    virtual void unknown478() = 0;
    virtual void unknown480() = 0;
    virtual void unknown488() = 0;
    virtual void unknown490() = 0;
    virtual Result* unknown498(Scratch* scratch) = 0;
    virtual Result* unknown4a0(Scratch* scratch) = 0;
};

float GameScript_mem_ObjectReference_GetLength(void* context, void* value, Object* object)
{
    Scratch scratch[2];
    Result* first = object->unknown4a0(&scratch[0]);
    Result* second = object->unknown498(&scratch[1]);
    return first->unknown004 - second->unknown004;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetLength

// @f4 0x141406ef0
namespace ns_BGSTESObjectREFRBindings_lambda_9b68ddba_operator_call {
extern "C" int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char str_Limiting_max_chain_length_to_u_u_is_too[];

extern "C" void* BGSTESObjectREFRBindings_lambda_9b68ddba_operator_call(uint32_t** self, void* out)
{
    char buffer[0x400];
    uint32_t value = **self;
    BSsprintf_char_uint64(buffer, 0x400, str_Limiting_max_chain_length_to_u_u_is_too, 0x80, value);
    return BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_9b68ddba_operator_call

// @f4 0x141406f40
namespace ns_GameScript_mem_ObjectReference_GetLinkedRefChildren {
struct Result {
    uint64_t unk00;
    void* unk08;
};

struct ResultPrefix {
    uint32_t unk00;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct BaseArray {
    uint32_t size;
};

struct Source {
    uint8_t unk00[0x100];
    void* unk100;
};

struct CallArgs {
    void** argSlot;
    Object* array;
};

struct Locals {
    CallArgs args;
    Object array;
    BaseArray base;
};

void BSTArrayBase_ctor(BaseArray* base);
void BSTArrayBase_dtor(BaseArray* base);
void ExtraDataList_ForEachLinkedRefChildPair_lambda_815e26d7(void* source, CallArgs* args);
void BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(Result* result, Object* array, void* arg2);
void BSScrapArrayAllocator_Deallocate(Object* array);

Result* GameScript_mem_ObjectReference_GetLinkedRefChildren(Result* result, void* arg2, void* arg3, Source* source, void* arg5)
{
    Locals locals;
    locals.array.unk00 = 0;
    locals.array.unk08 = 0;
    locals.array.unk10 = 0;

    BSTArrayBase_ctor(&locals.base);

    void* sourcePtr = source->unk100;
    locals.args.argSlot = &arg5;
    locals.args.array = &locals.array;
    ExtraDataList_ForEachLinkedRefChildPair_lambda_815e26d7(sourcePtr, &locals.args);

    result->unk00 = 0;
    ((ResultPrefix*)result)->unk00 = 0;
    (&result->unk08)[0] = 0;

    BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(result, &locals.array, arg2);

    if (locals.array.unk08 != 0) {
        BSScrapArrayAllocator_Deallocate(&locals.array);
        locals.base.size = 0;
    }
    BSTArrayBase_dtor(&locals.base);

    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetLinkedRefChildren

// @f4 0x141407020
namespace ns_BGSTESObjectREFRBindings_lambda_815e26d7_operator_call {
// BGSTESObjectREFRBindings_lambda_815e26d7_operator_call: handle visitor: resolves the handle to a reference and, when the key matches
// the one being collected, adds the reference to the output list; then drops the lookup's
// reference. Always continues (returns 1).

struct HandleRefCount
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct HandleTarget
{
    unsigned char pad00[0x20];
    HandleRefCount handleRef;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a_handle, HandleTarget** a_out);

struct HandleTargetList
{
    void AddUnique_TESObjectREFR_BSScrapArrayAllocator(HandleTarget** a_item);
};

struct HandleCollector
{
    unsigned int BGSTESObjectREFRBindings_lambda_815e26d7_operator_call(void* a_key, void* a_handle);

    void** key;
    HandleTargetList* list;
};

unsigned int HandleCollector::BGSTESObjectREFRBindings_lambda_815e26d7_operator_call(void* a_key, void* a_handle)
{
    HandleTarget* target = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(a_handle, &target);
    HandleTarget* found = target;
    if (found) {
        if (a_key == *key) {
            HandleTarget* item = found;
            list->AddUnique_TESObjectREFR_BSScrapArrayAllocator(&item);
        }
        HandleRefCount* ref = &found->handleRef;
        if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_815e26d7_operator_call

// @f4 0x1414070b0
namespace ns_GameScript_mem_ObjectReference_GetLockLevel {
void REFR_LOCK_GetLevel(void*, void*);
void* TESObjectREFR_GetLock(void*);

void GameScript_mem_ObjectReference_GetLockLevel(void*, void*, void* object)
{
    void* result = TESObjectREFR_GetLock(object);
    if (result != 0) {
        REFR_LOCK_GetLevel(result, object);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_GetLockLevel

// @f4 0x141407250
namespace ns_GameScript_mem_ObjectReference_GetMass {
void TESHavokUtilities_GetSceneGraphMass(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_GetMass(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg2))[140](arg2);
    TESHavokUtilities_GetSceneGraphMass(result2);
}
}   // namespace ns_GameScript_mem_ObjectReference_GetMass

// @f4 0x141407280
namespace ns_GameScript_mem_ObjectReference_GetNthLinkedRef {
// Stand-in for the script VM; this function does not use it.
struct VirtualMachine;
struct ObjectReference;
struct BGSKeyword;

ObjectReference* TESObjectREFR_GetLinkedRef(ObjectReference* object, BGSKeyword* keyword);

// Papyrus native: follows the given number of links from the reference, optionally filtered by keyword, and
// returns the last reference found (or the starting reference when no link is found).
ObjectReference* GameScript_mem_ObjectReference_GetNthLinkedRef(VirtualMachine* virtualMachine, uint32_t stackId, ObjectReference* object, uint32_t linkCount, BGSKeyword* keyword)
{
    ObjectReference* result = object;
    ObjectReference* current = object;
    for (uint32_t index = 0; index < linkCount; index++) {
        if (current == 0) {
            break;
        }
        current = TESObjectREFR_GetLinkedRef(current, keyword);
        if (current != 0) {
            result = current;
        }
    }
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetNthLinkedRef

// @f4 0x1414072f0
namespace ns_GameScript_mem_ObjectReference_GetOpenState {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void BGSOpenCloseForm_GetOpenState(void*, void*, void*);

void GameScript_mem_ObjectReference_GetOpenState(void* apArg1, void* apArg2, void* apArg3)
{
    BGSOpenCloseForm_GetOpenState(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_GetOpenState

// @f4 0x141407300
namespace ns_GameScript_mem_ObjectReference_GetPositionX {
struct Record
{
    unsigned char unknown[0xd0];
    float value;
};

float GameScript_mem_ObjectReference_GetPositionX(void*, void*, const Record* self)
{
    return self->value;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetPositionX

// @f4 0x141407310
namespace ns_GameScript_mem_ObjectReference_GetPositionY {
struct Record
{
    unsigned char unknown[0xd4];
    float value;
};

float GameScript_mem_ObjectReference_GetPositionY(void*, void*, const Record* self)
{
    return self->value;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetPositionY

// @f4 0x141407320
namespace ns_GameScript_mem_ObjectReference_GetPositionZ {
struct Record
{
    unsigned char unknown[0xd8];
    float value;
};

float GameScript_mem_ObjectReference_GetPositionZ(void*, void*, const Record* self)
{
    return self->value;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetPositionZ

// @f4 0x141407330
namespace ns_GameScript_mem_ObjectReference_GetRadioFrequency {
struct ScriptVM;
struct ObjectReference;
struct RadioStation;

struct RadioSettings
{
    RadioStation* station;
    float frequency;
    float volume;
    bool enabled;
    bool hasCustomFrequency;
};

float RadioManager_QInvalidStation();
bool TESObjectREFR_GetCurrentReceiverData(ObjectReference* receiver, RadioSettings* settings);
void GameScript_LogFormError_TESForm(ObjectReference* receiver, const char* error, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

float GameScript_mem_ObjectReference_GetRadioFrequency(ScriptVM* vm, uint32_t stackId, ObjectReference* receiver)
{
    const float fallback = RadioManager_QInvalidStation();
    RadioSettings settings;
    settings.station = 0;
    settings.frequency = 0.0f;
    settings.volume = 1.0f;
    settings.enabled = true;
    settings.hasCustomFrequency = false;
    if (TESObjectREFR_GetCurrentReceiverData(receiver, &settings))
        return settings.frequency;

    GameScript_LogFormError_TESForm(receiver, "is not a radio receiver", vm, stackId, 2);
    return fallback;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetRadioFrequency

// @f4 0x1414073d0
namespace ns_GameScript_mem_ObjectReference_GetRadioVolume {
// src: PC_PDB_2019 0x1414073d0

namespace BSScript
{
	class ErrorLogger
	{
	public:
		enum Severity
		{
			kInfo = 0,
			kWarning = 1,
			kError = 2,
			kFatal = 3
		};
	};

	class IVirtualMachine;
}

namespace TESObjectACTIDefs
{
	struct RadioReceiverData
	{
		void*		pTalkingActivator;	// 00
		float		unk08;				// 08
		float		frequency;			// 0C
		bool		bTuned;				// 10
		bool		bUnk11;				// 11
	};
}

struct TESObjectREFR : TESForm
{
	bool GetCurrentReceiverData(TESObjectACTIDefs::RadioReceiverData& aReceiverData) const;
};

namespace GameScript
{
	void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, uint32_t auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

	namespace
	{
		float mem_ObjectReference_GetRadioVolume(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, TESObjectREFR* apSelf)
		{
			TESObjectACTIDefs::RadioReceiverData receiverData;
			receiverData.pTalkingActivator = nullptr;
			receiverData.unk08 = 0;
			receiverData.frequency = 1.0f;
			receiverData.bTuned = true;
			receiverData.bUnk11 = false;
			if (apSelf->GetCurrentReceiverData(receiverData)) {
				return receiverData.frequency;
			}
			LogFormError(apSelf, "is not a radio receiver", apVM, auiStackID, BSScript::ErrorLogger::kError);
			return 0.0f;
		}
	}
}
}   // namespace ns_GameScript_mem_ObjectReference_GetRadioVolume

// @f4 0x141407470
namespace ns_GameScript_mem_ObjectReference_GetResourceDamage {
class ActorValueInfo
{
public:
    char pad00[0x16c];
    unsigned int uFlags;            // 0x16c
    bool GetIsDeleted() const { return (uFlags >> 1) & 1; }
    int eAVType;                    // 0x170 (ActorValue::AVType)
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

class TESObjectREFR
{
public:
    char pad00[0x58];
    ActorValueOwner kActorValueOwner;   // 0x58
};

struct ActorValueInfoArray
{
    ActorValueInfo** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    ActorValueInfo** begin() { return size == 0 ? 0 : data; }
    ActorValueInfo** end() { return size == 0 ? 0 : data + size; }
};

class TESDataHandler
{
public:
    char pad00[0x998];
    ActorValueInfoArray ActorValueInfoA;  // 0x998
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstance

namespace BSScript { class IVirtualMachine; }

// The by-reference lambda of the original; its operator() is BGSTESObjectREFRBindings_lambda_e7061bee_operator_call.
struct ResourceDamageLambda
{
    float* pfresult;
    TESObjectREFR** ppSelf;

    int BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(ActorValueInfo* apInfo);
};

// src: PC_PDB_2019 0x141407470 (GameScript::`anonymous namespace'::mem_ObjectReference_GetResourceDamage)
float GameScript_mem_ObjectReference_GetResourceDamage(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, const ActorValueInfo* arg1)
{
    float fresult = 0.0f;
    if (arg1)
    {
        fresult = apSelf->kActorValueOwner.GetBaseActorValue(*arg1) - apSelf->kActorValueOwner.GetActorValue(*arg1);
    }
    else
    {
        ResourceDamageLambda kLambda = { &fresult, &apSelf };
        ActorValueInfoArray& kArray = BSTSingletonSDMBase_pinstanceS_TESDataHandler->ActorValueInfoA;
        ActorValueInfo** it = kArray.begin();
        ActorValueInfo** last = kArray.end();
        for (; it != last; ++it)
        {
            ActorValueInfo* pInfo = *it;
            if (pInfo && pInfo->eAVType == 9 && !pInfo->GetIsDeleted())
            {
                if (!kLambda.BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(pInfo))
                    break;
            }
        }
    }
    return fresult;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetResourceDamage

// @f4 0x141407580
namespace ns_BGSTESObjectREFRBindings_lambda_e7061bee_operator_call {
class ActorValueInfo;

// The interface an actor's values are read through.
class ActorValueOwner {
public:
    virtual void Slot00() throw();
    virtual float GetValue(ActorValueInfo* info) throw();
    virtual void Slot02() throw();
    virtual float GetBaseValue(ActorValueInfo* info) throw();
};

struct Actor {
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
    ActorValueOwner valueOwner;
};

// Adds up, over the actor values it is run on, how far each base value is above the current one.
struct ValueGapFunctor {
    uint32_t BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(ActorValueInfo* info) throw();

    float* total;
    Actor** actor;
};

uint32_t ValueGapFunctor::BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(ActorValueInfo* info) throw()
{
    *total += (*actor)->valueOwner.GetBaseValue(info) - (*actor)->valueOwner.GetValue(info);
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_e7061bee_operator_call

// @f4 0x141407880
namespace ns_GameScript_mem_ObjectReference_GetValue {
struct FixedString
{
    const char* data;
};

void BSFixedString_ctor(FixedString* self) throw();
void BSFixedString_dtor(FixedString* self) throw();
void BSScript_ICachedErrorMessage_dtor(void* self) throw();

namespace BSScript {

class __declspec(novtable) ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    ErrorMessageBase_BSScript_ICachedErrorMessage_ctor() throw();
    virtual void Dummy0() = 0;
    virtual void Dummy1() = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ErrorMessageBase_BSScript_ICachedErrorMessage_ctor
{
public:
    CachedErrorMessageImpl(T v) throw() : value(v) { BSFixedString_ctor(&text); }
    virtual void Dummy0() {}
    virtual void Dummy1() {}
    T value;
    FixedString text;
};

template class CachedErrorMessageImpl<const char*>;

}

}

class LocalVM
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Log(void* msg, uint32_t stackId, int severity);
};

class Target
{
public:
    virtual void Unk00();
    virtual float GetValue(void* arg);      // slot 1
};

struct Object
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
    char pad14[0x1a - 0x14];
    uint8_t type;               // 0x1a
    char pad1b[0x58 - 0x1b];
    Target source;    // 0x58

    bool IsBit11() const { return (uint8_t)(flags >> 11) & 1; }
};

struct Holder
{
    char pad00[0x130];
    Target target;    // 0x130
};

Holder* Actor_GetActorBase(Object* obj);

float GameScript_mem_ObjectReference_GetValue(LocalVM* vm, uint32_t stackId, Object* obj, void* arg)
{
    if (arg)
    {
        if (!obj->IsBit11())
            return obj->source.GetValue(arg);
        Object* form = obj->type == 0x41 ? obj : 0;
        if (form)
            return Actor_GetActorBase(form)->target.GetValue(arg);
    }
    else
    {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message("Cannot GetValue with None ActorValue");
        vm->Log(&message, stackId, 2);
        BSFixedString_dtor(&message.text);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
    return 0.0f;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetValue

// @f4 0x141407a50
namespace ns_GameScript_mem_ObjectReference_GetWorkshopResourceDamage {
bool Workshop_IsWorkshopActi(void*);  // Workshop::IsWorkshopActi (src: PDB 1.10.155)
float Workshop_GetWorkshopResourceDamage(void*, void*);  // Workshop::GetWorkshopResourceDamage (src: PDB 1.10.155)
void BSScript_IVirtualMachine_PostErrorToLogger_char_60_uint(void*, char*, uint32_t, int);
void GameScript_LogFormError_TESForm(void*, char*, void*, uint32_t, int);

float GameScript_mem_ObjectReference_GetWorkshopResourceDamage(void* object, uint32_t value, void* entry, void* node)
{
    bool flag;
    float amount;

    flag = Workshop_IsWorkshopActi(entry);
    if (flag)
    {
        if (node != NULL)
        {
            amount = Workshop_GetWorkshopResourceDamage(entry, node);
            return amount;
        }
        BSScript_IVirtualMachine_PostErrorToLogger_char_60_uint(object, "No Resource Actor Value passed to GetWorkshopResourceDamage", value, 2);
    }
    else
    {
        GameScript_LogFormError_TESForm(entry, "is not Workshop activator", object, value, 2);
    }
    return 0.0f;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetWorkshopResourceDamage

// @f4 0x141407af0
namespace ns_GameScript_mem_ObjectReference_GetWorkshopOwnedObjects {
extern const char str_Cannot_find_owned_Workshop_references_fo[];
extern const char str_Only_Workshop_references_can_contain_Wor[];
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

extern void* BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(void* out, void* vm);
extern void BSScript_Variable_Cleanup(void* var);
extern bool Workshop_IsWorkshopActi(void* refr);
extern void BSTArrayBase_ctor(void* base);
extern void* Workshop_GetWorkshopLinkedRefKeyword(void);
extern void ExtraDataList_ForEachLinkedRefChild_GetWorkshopOwnedObjectsLinkedRefChildVisitor(void* list, void* visitor, void* keyword);
extern void BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(void* result, void* array, void* vm);
extern void BSScrapArrayAllocator_Deallocate(void* array);
extern void BSTArrayBase_dtor(void* base);
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(void* vm, const char* msg, unsigned id, int severity);
extern void BSScript_ICachedErrorMessage_ctor(void* err);
extern void BSFixedString_ctor(void* str);
extern void BSFixedString_dtor(void* str);
extern void BSScript_ICachedErrorMessage_dtor(void* err);

// The wrapped script value: a type union followed by the value.
struct WrappedVar {
    union {
        void* pComplexTypeInfo;
        unsigned int eRawType;
    };
    void* uiValue;
};

// Shared scratch slot: script variable, visitor and cached error all use 16 bytes.
struct ScrapArray;
struct Actor;

struct WorkSlot {
    ScrapArray* rArray;
    Actor* rOwner;
};

struct BSFixedString {
    void* data;
};

struct ScrapArray {
    void* buffer;
    uint64_t countAndCapacity;
    uint32_t reserved;
    uint32_t padding;
    BSTArrayBase base;
};

struct TempHolder {
    union {
        uint64_t lead;
        BSFixedString fixedString;
    };
    ScrapArray arr;
};

WrappedVar* GameScript_mem_ObjectReference_GetWorkshopOwnedObjects(WrappedVar* result,
                                     void* apVM, unsigned int auiStackID,
                                     void* apSelf, void* arg1)
{
    WorkSlot work;
    TempHolder holder;
    char typeInfo[8];

    result->pComplexTypeInfo = nullptr;
    result->eRawType = 0;
    result->uiValue = nullptr;

    struct UData { uint64_t value; };
    UData uData = *(UData*)BSScript_ArrayWrapper_TESObjectREFR_QTypeInfo(typeInfo, apVM);
    work.rArray = (ScrapArray*)result->pComplexTypeInfo;
    *(UData*)result = uData;
    work.rOwner = (Actor*)result->uiValue;
    result->uiValue = nullptr;
    BSScript_Variable_Cleanup(&work);

    if (Workshop_IsWorkshopActi(apSelf)) {
        if (arg1 != nullptr) {
            holder.arr.buffer = nullptr;
            holder.arr.countAndCapacity = 0;
            holder.arr.reserved = 0;
            BSTArrayBase_ctor(&holder.arr.base);

            work.rOwner = (Actor*)arg1;
            void* extraList = *(void**)((char*)apSelf + 0x100);
            work.rArray = &holder.arr;
            void* keyword = Workshop_GetWorkshopLinkedRefKeyword();
            ExtraDataList_ForEachLinkedRefChild_GetWorkshopOwnedObjectsLinkedRefChildVisitor(extraList, &work, keyword);
            BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(result, &holder.arr, apVM);

            if (holder.arr.countAndCapacity != 0) {
                BSScrapArrayAllocator_Deallocate(&holder.arr);
                holder.arr.base.size = 0;
            }
            BSTArrayBase_dtor(&holder.arr.base);
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_char_55_uint(apVM, str_Cannot_find_owned_Workshop_references_fo, auiStackID, 2);
        }
    } else {
        BSScript_ICachedErrorMessage_ctor(&work);
        work.rArray = (ScrapArray*)BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        work.rOwner = (Actor*)str_Only_Workshop_references_can_contain_Wor;
        BSFixedString_ctor(&holder.fixedString);
        void** vtable = *(void***)apVM;
        ((void (*)(void*, void*, unsigned int, int))vtable[60])(apVM, &work, auiStackID, 2);
        BSFixedString_dtor(&holder.fixedString);
        BSScript_ICachedErrorMessage_dtor(&work);
    }
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetWorkshopOwnedObjects

// @f4 0x141407f30
namespace ns_GameScript_mem_ObjectReference_GetTeleportCell {
char* TESObjectREFR_GetTeleport(char*);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);
uint32_t DoorTeleportData_GetTeleportCell(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_mem_ObjectReference_GetTeleportCell(char* arg0, uint32_t arg1, char* arg2)
{
    char* result1 = TESObjectREFR_GetTeleport(arg2);
    if (result1 != 0) {
        char* result3 = TESObjectREFR_GetTeleport(arg2);
        return DoorTeleportData_GetTeleportCell(result3);
    }
    GameScript_LogFormError_TESForm(arg2, "is not a teleport door", arg0, arg1, 0x2);
    return 0;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetTeleportCell

// @f4 0x141407fb0
namespace ns_GameScript_mem_ObjectReference_GetTransitionCell {
struct GameScript_mem_ObjectReference_GetTransitionCell_Reference;

void** TESObjectREFR_GetTeleport(GameScript_mem_ObjectReference_GetTransitionCell_Reference* reference);
void GameScript_LogFormError_TESForm(GameScript_mem_ObjectReference_GetTransitionCell_Reference* reference, const char* message, void* vm, uint32_t stackId, int severity);

// Papyrus native: returns the door's linked teleport destination, or logs an error when the reference is not a teleport door.
void* GameScript_mem_ObjectReference_GetTransitionCell(void* vm, uint32_t stackId, GameScript_mem_ObjectReference_GetTransitionCell_Reference* reference)
{
    if (TESObjectREFR_GetTeleport(reference)) {
        return *TESObjectREFR_GetTeleport(reference);
    }
    GameScript_LogFormError_TESForm(reference, "is not a teleport door", vm, stackId, 2);
    return 0;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetTransitionCell

// @f4 0x141408110
namespace ns_GameScript_mem_ObjectReference_GetWidth {
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5A();
    virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E();
    virtual void Unk6F(); virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77(); virtual void Unk78();
    virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D();
    virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80(); virtual void Unk81(); virtual void Unk82();
    virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C();
    virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F(); virtual void Unk90(); virtual void Unk91();
    virtual void Unk92();
    virtual NiPoint3 GetBoundMin() const;  // slot 0x93
    virtual NiPoint3 GetBoundMax() const;  // slot 0x94
};

namespace BSScript
{
    class IVirtualMachine;
}

namespace PapyrusObjectReference
{
    // Papyrus native ObjectReference.GetWidth: extent of the reference's bounds along x.
    float GetWidth(BSScript::IVirtualMachine& vm, uint32_t stackID, TESObjectREFR* reference);  // src: STRING "GetWidth"
}

float PapyrusObjectReference::GetWidth(BSScript::IVirtualMachine& vm, uint32_t stackID, TESObjectREFR* reference)
{
    return reference->GetBoundMax().x - reference->GetBoundMin().x;
}
}   // namespace ns_GameScript_mem_ObjectReference_GetWidth

// @f4 0x141408160
namespace ns_GameScript_mem_ObjectReference_HasActorRefOwner {
uint64_t GameScript_ReadExtraData_lambda_ea0ff11a(uint64_t, uint64_t);

uint32_t GameScript_mem_ObjectReference_HasActorRefOwner(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    uint8_t outputValue2;
    outputValue1 = reinterpret_cast<uintptr_t>(&outputValue2);
    outputValue2 = 0;
    GameScript_ReadExtraData_lambda_ea0ff11a(arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint8_t value4 = outputValue2;
    return static_cast<uint32_t>(value4);
}
}   // namespace ns_GameScript_mem_ObjectReference_HasActorRefOwner

// @f4 0x1414081a0
namespace ns_BGSTESObjectREFRBindings_lambda_ea0ff11a_operator_call {
extern "C" {
    bool ExtraDataList_HasOwnerRef(void* param);
}

void BGSTESObjectREFRBindings_lambda_ea0ff11a_operator_call(void* self, void* param) {
    bool result = ExtraDataList_HasOwnerRef(param);
    void* target = *(void**)self;
    ((uint8_t*)target)[0] = (uint8_t)result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_ea0ff11a_operator_call

// @f4 0x141408480
namespace ns_BGSTESObjectREFRBindings_lambda_15176b79_operator_call {
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;
    TBO_InstanceData* GetInstanceData() const;
    bool HasKeyWordOnAlias(const BGSKeyword* apKeyword) const;
    bool ApplyKeywordOverrides(const BGSKeyword& arKeyword, bool abHasKeyword) const;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> KeywordArena;

// Tests each keyword against one inventory stack.  src: PC_PDB_2019 (HasKeywordsImpl inventory lambda)
struct HasStackKeywordsVisitor
{
    void BGSTESObjectREFRBindings_lambda_15176b79_operator_call(const BGSInventoryItem& aItem, const BGSInventoryItem::Stack& aStack) const;

    bool& retVal;
    const KeywordArena& aKeywords;
};

// <lambda_15176b79d9197eb1540083fe5aad869a>::operator()
// src: PC_PDB_2019 0x141408480
void HasStackKeywordsVisitor::BGSTESObjectREFRBindings_lambda_15176b79_operator_call(const BGSInventoryItem& aItem, const BGSInventoryItem::Stack& aStack) const
{
    const ExtraDataList* pExtra = aStack.spExtra.get();
    const TESForm* pForm = pExtra->GetLevCreaOriginalBase();
    if (!pForm)
        pForm = aItem.pObject;
    const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(pForm);
    const TBO_InstanceData* pInstanceData = pExtra->GetInstanceData();
    const KeywordArena& kKeywords = aKeywords;
    for (KeywordArena::Iterator kIter = kKeywords.begin(), kEnd = kKeywords.end(); kIter != kEnd; ++kIter)
    {
        const BGSKeyword* pKeyword = *kIter;
        if (pKeywordForm)
            retVal = pKeywordForm->HasKeyword(pKeyword, pInstanceData);
        if (!retVal)
            retVal = pExtra->HasKeyWordOnAlias(pKeyword);
        retVal = pExtra->ApplyKeywordOverrides(*pKeyword, retVal);
        if (retVal)
            break;
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_15176b79_operator_call

// @f4 0x141408880
namespace ns_BGSTESObjectREFRBindings_lambda_547439b2_operator_call {
char* BSTObjectArena_BGSKeyword_BSTObjectArenaScrapAlloc_32_Reserve(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSTESObjectREFRBindings_lambda_547439b2_operator_call(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>((arg2 + 0x1A));
        if (value1 == 4) {
            char* value2 = *reinterpret_cast<char**>(arg0);
            char* result3 = BSTObjectArena_BGSKeyword_BSTObjectArenaScrapAlloc_32_Reserve(value2);
            if (result3 != 0) {
                *reinterpret_cast<char**>(result3) = arg2;
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_547439b2_operator_call

// @f4 0x141408a30
namespace ns_GameScript_mem_ObjectReference_HasSharedPowerGrid {
struct BSFixedString
{
    void* entry; // +0x0
};

struct ICachedErrorMessage
{
    void* vftable; // +0x0
    const char* message; // +0x8
    BSFixedString cached; // +0x10
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

extern "C" bool Workshop_HaveSharedPowerGrid(void*, void*);
extern "C" void BSScript_ICachedErrorMessage_ctor(void*) throw();
extern "C" void BSFixedString_ctor(void*);
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSScript_ICachedErrorMessage_dtor(void*);
extern char str_Cannot_compare_power_grid_with_a_None_re[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

bool GameScript_mem_ObjectReference_HasSharedPowerGrid(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    bool hasLocationRefType = false;
    if (arg1)
        hasLocationRefType = Workshop_HaveSharedPowerGrid(apSelf, arg1);
    else
    {
        ICachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.message = str_Cannot_compare_power_grid_with_a_None_re;
        BSFixedString_ctor(&error.cached);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
        BSFixedString_dtor(&error.cached);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
    return hasLocationRefType;
}
}   // namespace ns_GameScript_mem_ObjectReference_HasSharedPowerGrid

// @f4 0x141408ad0
namespace ns_GameScript_mem_ObjectReference_IgnoreFriendlyHits {
void TESForm_SetIgnoreFriendlyHits(char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_IgnoreFriendlyHits(void* p0, void* p1, char* p2, uint8_t p3)
{
    TESForm_SetIgnoreFriendlyHits(p2, p3);
    char* v2 = *reinterpret_cast<char**>(p2);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p2))[13](p2, 1);
}
}   // namespace ns_GameScript_mem_ObjectReference_IgnoreFriendlyHits

// @f4 0x141408b90
namespace ns_GameScript_mem_ObjectReference_Is3DLoaded {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool GameScript_mem_ObjectReference_Is3DLoaded(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[140](value1);
        bool value4 = result3 != 0;
        return value4;
    }
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_Is3DLoaded

// @f4 0x141408bc0
namespace ns_GameScript_mem_ObjectReference_IsActivateChild {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

namespace {
bool RecursiveParentSearch(unsigned int auiParentID, TESObjectREFR* apChild);
}

// src: STRING "IsActivateChild" (native function of the script class ObjectReference)
bool mem_ObjectReference_IsActivateChild(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, TESObjectREFR* apChild)
{
    return apChild ? RecursiveParentSearch(apRef->iFormID, apChild) : false;
}

}
}   // namespace ns_GameScript_mem_ObjectReference_IsActivateChild

// @f4 0x141408be0
namespace ns_GameScript_mem_ObjectReference_IsActivationBlocked {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_IsActivationBlocked(void*, void*, void*);

void GameScript_mem_ObjectReference_IsActivationBlocked(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_IsActivationBlocked(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsActivationBlocked

// @f4 0x141408bf0
namespace ns_GameScript_IsAnyMarkerUsedFunctor_operator_call {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct ResolvedReference
{
    Reference* pointer;

    void Release()
    {
        if (pointer)
            pointer->count.Release();
    }
};

struct ConditionSource;
struct TimedReferenceList;

bool TESObjectREFR_GetMarkerUsed(ConditionSource* source, uint32_t key, bool includePending);
uint32_t* ExtraReservedMarkers_GetMarkerReserver(const TimedReferenceList* list, uint32_t* result, uint32_t key);
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, Reference** result);

struct ReferenceSearch
{
    ConditionSource* source;
    TimedReferenceList* timedReferences;
    uint8_t found;

    uint32_t GameScript_IsAnyMarkerUsedFunctor_operator_call(uint32_t key);
};

uint32_t ReferenceSearch::GameScript_IsAnyMarkerUsedFunctor_operator_call(uint32_t key)
{
    found = (found || TESObjectREFR_GetMarkerUsed(source, key, true)) ? 1 : 0;
    if (!found && timedReferences)
    {
        uint32_t handle;
        const uint32_t* selected = ExtraReservedMarkers_GetMarkerReserver(timedReferences, &handle, key);
        ResolvedReference reference = { 0 };
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(selected, &reference.pointer);
        found = reference.pointer != 0;
        reference.Release();
    }
    return !found;
}
}   // namespace ns_GameScript_IsAnyMarkerUsedFunctor_operator_call

// @f4 0x141408ca0
namespace ns_GameScript_mem_ObjectReference_IsFurnitureInUse {
struct ReadWriteLock
{
    uint64_t lockData;
};

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    ReadWriteLock* lock;
};

struct ExtraData;
struct ProcessData;

// Extra data list (ExtraDataList): the entries and their lock.
struct ExtraDataList
{
    uint64_t unk00;
    uint8_t entries[0x18];  // 0x08
    ReadWriteLock lock;     // 0x20
};

// Reference whose process and extra data are inspected.
struct InspectedActor
{
    uint8_t headerData[0xe0];
    ProcessData* process;     // 0xe0
    uint8_t pade8[0x18];
    ExtraDataList* extra;     // 0x100
};

// Visitor state: the actor, its extra entry of type 0x7e, and the result.
struct ProcessVisitor
{
    InspectedActor* actor;
    ExtraData* extraEntry;  // 0x08
    bool found;             // 0x10
};

bool TESObjectREFR_IsFurniture(InspectedActor* actor);
ExtraData* BaseExtraList_GetExtraData(void* entries, uint8_t type) throw();
void TESFurniture_ForEachEnabledMarkerIndex_GameScript_IsAnyMarkerUsedFunctor(ProcessData* process, ProcessVisitor* visitor) throw();

// Runs the process visitor over the actor (with its type-0x7e extra data unless told to skip it) under the extra-data lock.
bool GameScript_mem_ObjectReference_IsFurnitureInUse(void* context, void* unused, InspectedActor* actor, bool skipExtra)
{
    if (TESObjectREFR_IsFurniture(actor))
    {
        ReadWriteLock* lock = &actor->extra->lock;
        ProcessData* process = actor->process;
        ReadLocker locker(lock);
        ExtraData* entry;
        if (skipExtra)
        {
            entry = 0;
        }
        else
        {
            ExtraDataList* extra = actor->extra;
            ReadLocker entryLocker(&extra->lock);
            entry = BaseExtraList_GetExtraData(extra->entries, 0x7e);
        }
        ProcessVisitor visitor = { actor, entry, false };
        TESFurniture_ForEachEnabledMarkerIndex_GameScript_IsAnyMarkerUsedFunctor(process, &visitor);
        return visitor.found;
    }
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsFurnitureInUse

// @f4 0x141408d80
namespace ns_GameScript_mem_ObjectReference_IsFurnitureMarkerInUse {
extern "C" bool TESObjectREFR_IsFurniture(void* self);
extern "C" bool TESObjectREFR_GetMarkerUsed(void* self, uint32_t a, uint8_t b);

extern "C" bool GameScript_mem_ObjectReference_IsFurnitureMarkerInUse(void* self, uint32_t a, void* obj, uint32_t c, uint8_t d)
{
    if (TESObjectREFR_IsFurniture(obj)) {
        if (TESObjectREFR_GetMarkerUsed(obj, c, d)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsFurnitureMarkerInUse

// @f4 0x141408dd0
namespace ns_GameScript_mem_ObjectReference_IsInDialogueWithPlayer {
template <unsigned A, unsigned B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle {
public:
    uint32_t handle;
};

class TESForm {
public:
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    char pad1b[0xe0 - 0x1b];
    TESForm* pBaseObject;   // 0xe0
};

class Actor : public TESObjectREFR {
public:
    bool IsInDialogue() const { return ((flags >> 3) & 1) == 1; }

    char pad[0x440 - sizeof(TESObjectREFR)];
    uint32_t flags;         // 0x440
};

class MenuTopicManager {
public:
    char pad00[0x14];
    uint32_t speakerHandle; // 0x14
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class IVirtualMachine;

// src: PC_PDB_2019 0x141408dd0
bool GameScript_mem_ObjectReference_IsInDialogueWithPlayer(IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
{
    Actor* actor = apSelf->formType == 0x41 ? (Actor*)apSelf : 0;
    bool result = false;
    if (actor)
        result = actor->IsInDialogue();
    else if (apSelf->pBaseObject->formType == 0x1c)
    {
        uint32_t speaker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->speakerHandle;
        result = speaker == apSelf->GetHandle().handle;
    }
    return result;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsInDialogueWithPlayer

// @f4 0x141408e40
namespace ns_GameScript_mem_ObjectReference_IsLockBroken {
void REFR_LOCK_IsBroken(void*);
void* TESObjectREFR_GetLock(void*);

void GameScript_mem_ObjectReference_IsLockBroken(void*, void*, void* object)
{
    void* result = TESObjectREFR_GetLock(object);
    if (result != 0) {
        REFR_LOCK_IsBroken(result);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_IsLockBroken

// @f4 0x141408e70
namespace ns_GameScript_mem_ObjectReference_IsLocked {
struct GameScript_mem_ObjectReference_IsLocked_Data
{
    uint8_t unk00[0x10];
    uint8_t flag : 1; // 0x10
    uint8_t unkHigh : 7;
};

struct GameScript_mem_ObjectReference_IsLocked_Ref;
GameScript_mem_ObjectReference_IsLocked_Data* TESObjectREFR_GetLock(GameScript_mem_ObjectReference_IsLocked_Ref* ref);

// Reasoned: whether the reference's data has flag bit 0 (0x10) set.
bool GameScript_mem_ObjectReference_IsLocked(void* unused1, void* unused2, GameScript_mem_ObjectReference_IsLocked_Ref* ref)
{
    GameScript_mem_ObjectReference_IsLocked_Data* data = TESObjectREFR_GetLock(ref);
    if (data)
        return data->flag;
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsLocked

// @f4 0x141408ea0
namespace ns_GameScript_mem_ObjectReference_IsMapMarkerVisible {
void* TESObjectREFR_GetMapMarkerData(void* reference);
bool MapMarkerData_GetVisible(void* marker);
void GameScript_LogFormError_TESForm(void* reference, const char* message, void* vm, uint32_t stackID, int severity);

// Script native (src: STRING "is not a marker"): forwards to MapMarkerData_GetVisible for the reference's marker,
// or reports that the reference is not a marker.
bool GameScript_mem_ObjectReference_IsMapMarkerVisible(void* vm, uint32_t stackID, void* reference)
{
    void* marker = TESObjectREFR_GetMapMarkerData(reference);
    if (marker)
        return MapMarkerData_GetVisible(marker);
    GameScript_LogFormError_TESForm(reference, "is not a marker", vm, stackID, 2);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsMapMarkerVisible

// @f4 0x141408f10
namespace ns_GameScript_mem_ObjectReference_IsOwnedBy {
namespace BSScript { class IVirtualMachine; }
class Actor;
class TESObjectREFR
{
public:
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;
};

namespace GameScript {

// src: STRING "IsOwnedBy" (native function of the script class ObjectReference)
bool mem_ObjectReference_IsOwnedBy(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, Actor* apOwner)
{
    return apRef->IsAnOwner(apOwner, true, true);
}

}
}   // namespace ns_GameScript_mem_ObjectReference_IsOwnedBy

// @f4 0x141408f30
namespace ns_GameScript_mem_ObjectReference_IsPowered {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void Workshop_IsPowered(void*, void*, void*);

void GameScript_mem_ObjectReference_IsPowered(void* apArg1, void* apArg2, void* apArg3)
{
    Workshop_IsPowered(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsPowered

// @f4 0x141408f40
namespace ns_GameScript_mem_ObjectReference_IsQuestItem {
uint64_t GameScript_ReadExtraData_lambda_fc5a5468(uint64_t, uint64_t);

uint32_t GameScript_mem_ObjectReference_IsQuestItem(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    uint8_t outputValue2;
    outputValue1 = reinterpret_cast<uintptr_t>(&outputValue2);
    outputValue2 = 0;
    GameScript_ReadExtraData_lambda_fc5a5468(arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint8_t value4 = outputValue2;
    return static_cast<uint32_t>(value4);
}
}   // namespace ns_GameScript_mem_ObjectReference_IsQuestItem

// @f4 0x141408f80
namespace ns_BGSTESObjectREFRBindings_lambda_fc5a5468_operator_call {
extern "C" {
    bool ExtraDataList_HasQuestObjectAlias(void* param);
}

void BGSTESObjectREFRBindings_lambda_fc5a5468_operator_call(void* self, void* param) {
    bool result = ExtraDataList_HasQuestObjectAlias(param);
    void* target = *(void**)self;
    ((uint8_t*)target)[0] = (uint8_t)result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_fc5a5468_operator_call

// @f4 0x141408fb0
namespace ns_GameScript_mem_ObjectReference_IsRadioOn {
struct VirtualMachine;

// Query block the helper fills in: a zeroed 64-bit field, two floats, then a flag and a spare byte.
struct RadioQuery {
    uint64_t field_00;
    float field_08;
    float field_0c;
    bool isRadioOn;
    uint8_t field_11;
};

extern float real_3f800000;

bool TESObjectREFR_GetCurrentReceiverData(void* object, RadioQuery* query);
void GameScript_LogFormError_TESForm(void* form, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);

// Papyrus native: true when the reference is a radio receiver that is switched on.
bool GameScript_mem_ObjectReference_IsRadioOn(VirtualMachine* virtualMachine, unsigned int stackId, void* self)
{
    RadioQuery query;
    query.field_00 = 0;
    query.field_08 = 0.0f;
    query.field_0c = real_3f800000;
    query.isRadioOn = true;
    query.field_11 = 0;
    if (TESObjectREFR_GetCurrentReceiverData(self, &query)) {
        return query.isRadioOn;
    }
    GameScript_LogFormError_TESForm(self, "is not a radio receiver", virtualMachine, stackId, 2);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsRadioOn

// @f4 0x141409050
namespace ns_GameScript_mem_ObjectReference_IsRefInTransitionCell {
struct VirtualMachine;
struct TESObjectCELL;
struct TESObjectREFR;
struct PlayerCharacter;

struct DoorTeleportData
{
    TESObjectCELL* cell;
    uint32_t linkedDoor;
    uint8_t field_0c[0x18];
    uint8_t flags;
};

extern void* tes_2;
extern char str_Cannot_check_if_a_None_ref_is_in_a_trans;
extern char str_does_not_have_its_transition_cell_loaded;

DoorTeleportData* TESObjectREFR_GetTeleport(TESObjectREFR* reference);
bool TES_IsCellLoaded(void* manager, TESObjectCELL* cell, bool flag);
bool TESObjectDOOR_IsRefInTransitionCell(PlayerCharacter* player, TESObjectREFR* reference);
void GameScript_LogFormError_TESForm(TESObjectREFR* object, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);
void BSScript_IVirtualMachine_PostErrorToLogger_char_51(VirtualMachine* virtualMachine, const char* message, unsigned int stackId, int severity);

// Papyrus native body: reports whether the reference's transition cell is loaded and the given reference is in it.
bool GameScript_mem_ObjectReference_IsRefInTransitionCell(VirtualMachine* virtualMachine, unsigned int stackId, TESObjectREFR* door, PlayerCharacter* player)
{
    if (TESObjectREFR_GetTeleport(door) != nullptr && TESObjectREFR_GetTeleport(door)->cell != nullptr) {
        if (TES_IsCellLoaded(tes_2, TESObjectREFR_GetTeleport(door)->cell, false)) {
            if (player != nullptr) {
                return TESObjectDOOR_IsRefInTransitionCell(player, door);
            }
            BSScript_IVirtualMachine_PostErrorToLogger_char_51(virtualMachine, &str_Cannot_check_if_a_None_ref_is_in_a_trans, stackId, 2);
            return false;
        }
        GameScript_LogFormError_TESForm(door, &str_does_not_have_its_transition_cell_loaded, virtualMachine, stackId, 2);
        return false;
    }
    GameScript_LogFormError_TESForm(door, "is not a teleport door with a transition cell", virtualMachine, stackId, 2);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsRefInTransitionCell

// @f4 0x141409330
namespace ns_BGSTESObjectREFRBindings_lambda_c1995f41_operator_call {
uint8_t TES_IsCellLoaded(char*, char*, uint32_t);
uint8_t ModelLoader_IsFileQueuedForCell(char*, char*, uint32_t);
uint8_t TESObjectCELL_HasLoadedCombinedObjects(char*);
uint8_t TESObjectCELL_HasPrecomputedVisibilityData(char*);
void TESObjectCELL_QueueCombinedObjectArt(char*);
extern char* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern char* tes_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSTESObjectREFRBindings_lambda_c1995f41_operator_call(char* arg0, char* arg1)
{
    char* value1 = tes_2;
    uint8_t result2 = TES_IsCellLoaded(value1, arg1, 0);
    if (result2 != 0) {
        char* value3 = BSTSingletonSDMBase_pinstanceS_ModelLoader;
        uint8_t result4 = ModelLoader_IsFileQueuedForCell(value3, arg1, 0);
        if (result4 == 0) {
            uint8_t result6 = TESObjectCELL_HasLoadedCombinedObjects(arg1);
            if (result6 != 0) {
                uint16_t value7 = *reinterpret_cast<uint16_t*>((arg1 + 0xEC));
                if (value7 != 0) {
                    uint8_t result8 = TESObjectCELL_HasPrecomputedVisibilityData(arg1);
                    if (result8 != 0) {
                        char* value10 = *reinterpret_cast<char**>((arg0 + 0x8));
                        *reinterpret_cast<uint32_t*>(value10) += 1;
                        return 1;
                    }
                    TESObjectCELL_QueueCombinedObjectArt(arg1);
                    return 1;
                }
                char* value11 = *reinterpret_cast<char**>((arg0 + 0x8));
                *reinterpret_cast<uint32_t*>(value11) += 1;
                return 1;
            }
            TESObjectCELL_QueueCombinedObjectArt(arg1);
            return 1;
        }
        char* value5 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>(value5) = 0;
        return 1;
    }
    char* value13 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint8_t*>(value13) = 0;
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_c1995f41_operator_call

// @f4 0x1414093e0
namespace ns_GameScript_mem_ObjectReference_IsWithinBuildableArea {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct TESObjectREFR;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
bool Workshop_IsWorkshopActi(TESObjectREFR* object);
bool Workshop_IsReferenceWithinBuildableArea(TESObjectREFR* object, TESObjectREFR* other);
void GameScript_LogFormError_TESForm(TESObjectREFR* object, const char* message, VirtualMachine* vm, unsigned int stackId, int severity);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_check_the_buildable_area_of_a_Non;

// Papyrus native body: reports whether the reference lies within the buildable area of the other reference.
bool GameScript_mem_ObjectReference_IsWithinBuildableArea(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* self, TESObjectREFR* object)
{
    if (object != nullptr) {
        if (Workshop_IsWorkshopActi(object)) {
            return Workshop_IsReferenceWithinBuildableArea(object, self);
        }
        GameScript_LogFormError_TESForm(object, "is not a Workshop activator.", vm, stackId, 2);
        return false;
    }
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    errorMessage.message = &str_Cannot_check_the_buildable_area_of_a_Non;
    BSFixedString_ctor(&errorMessage.name);
    vm->LogError(&errorMessage, stackId, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_IsWithinBuildableArea

// @f4 0x1414094b0
namespace ns_GameScript_mem_ObjectReference_KnockAreaEffect {
namespace BSScript { class IVirtualMachine; }
class TESObjectREFR;
class BGSImpactManager
{
public:
    void KnockAreaEffect(TESObjectREFR* apRef, float afMagnitude, float afRadius);
};
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;   // the impact manager

namespace GameScript {

// src: STRING "KnockAreaEffect" (native function of the script class ObjectReference)
void mem_ObjectReference_KnockAreaEffect(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, float afMagnitude, float afRadius)
{
    BSTSingletonSDMBase_pinstanceS_BGSImpactManager->KnockAreaEffect(apRef, afMagnitude, afRadius);
}

}
}   // namespace ns_GameScript_mem_ObjectReference_KnockAreaEffect

// @f4 0x1414094d0
namespace ns_GameScript_mem_ObjectReference_Lock {
struct Object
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
    virtual void unk148(bool flag);
};

bool TESObjectREFR_GetAction(Object* object, int mode);
void BGSOpenCloseForm_SetOpenState(Object* object, int mode, bool flag);
void* TESObjectREFR_GetLock(Object* object);
void* TESObjectREFR_AddLock(Object* object);
void REFR_LOCK_SetLocked(void* target, uint8_t flag);
void TESObjectREFR_AddLockChange(Object* object);
void* TESObjectREFR_GetTeleport(Object* object);
void DoorTeleportData_SetConnectedCellsPublic(void* target, Object* object, bool flag);

void GameScript_mem_ObjectReference_Lock(Object* object, int unused, Object* other, bool flag)
{
    if (flag) {
        if (TESObjectREFR_GetAction(other, 4))
            BGSOpenCloseForm_SetOpenState(other, 0, true);
    }

    void* target = TESObjectREFR_GetLock(other);
    if (target == 0) {
        if (!flag)
            return;
        target = TESObjectREFR_AddLock(other);
        if (target == 0)
            return;
    }

    REFR_LOCK_SetLocked(target, flag);
    TESObjectREFR_AddLockChange(other);

    if (*(uint8_t*)((uint8_t*)&flag + 0x08) != 0) {
        void* extra = TESObjectREFR_GetTeleport(other);
        if (extra != 0)
            DoorTeleportData_SetConnectedCellsPublic(extra, other, !flag);
    }

    other->unk148(true);
}
}   // namespace ns_GameScript_mem_ObjectReference_Lock

// @f4 0x141409690
namespace ns_GameScript_mem_ObjectReference_ModValue {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

struct ActorValueInfo {
    unsigned char field_0000[0x16c];
    unsigned int flags;
};

struct ValueModifier {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06(int mode, ActorValueInfo* actorValue, float amount) {}
};

struct TESObjectREFR {
    unsigned char field_0000[0x58];
    ValueModifier modifier;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);
void GameScript_LogOPError(ActorValueInfo* actorValue, const char* message, VirtualMachine* vm, unsigned int stackId);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern char str_Cannot_ModValue_with_None_ActorValue;

// Papyrus native body: modifies an actor value on the reference through its modifier, unless the value is script-locked.
void GameScript_mem_ObjectReference_ModValue(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* object, ActorValueInfo* actorValue, float amount)
{
    if (actorValue != nullptr) {
        bool scriptLocked = ((actorValue->flags >> 3) & 1) != 0;
        if (!scriptLocked) {
            object->modifier.Slot06(0, actorValue, amount);
            return;
        }
        GameScript_LogOPError(actorValue, "cannot be modified in scripts", vm, stackId);
        return;
    }
    {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = &str_Cannot_ModValue_with_None_ActorValue;
        BSFixedString_ctor(&errorMessage.name);
        vm->LogError(&errorMessage, stackId, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_ModValue

// @f4 0x141409760
namespace ns_GameScript_CanBeMovedByScript {
struct Object;
struct Type1_e0;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

unsigned char TESObjectREFR_CanBeMoved();

unsigned char GameScript_CanBeMovedByScript(Object* apThis)
{
	unsigned char r0 = TESObjectREFR_CanBeMoved();
	if ((unsigned char)r0)
	{
	Type1_e0* v0 = apThis->pe0;
	if (apThis->pe0->u1a != 0x5a)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_GameScript_CanBeMovedByScript

// @f4 0x14140a380
namespace ns_GameScript_latentMem_ObjectReference_OpenWorkshopSettlementMenu {
class BGSKeyword;
class BGSLocation;
class BGSListForm;
template <int HandleType, int HandleBits>
class BSUntypedPointerHandle {};
template <class T, class Handle>
class BSPointerHandle {
public:
    uint64_t value;
};

class TESForm {
public:
    uint64_t formIdentity;
    uint64_t formFlags;
    uint64_t formIdAndType;
    uint64_t formData;
};

class TESFullName {
public:
    void** vtable;
};

class BGSMessage : public TESForm, public TESFullName {};

namespace BSScript {
class IVirtualMachine;
struct Variable {
    union {
        uint64_t value;
        struct {
            uint32_t type;
            uint32_t padding;
        };
    };
    uint64_t data;
};
}

namespace BSScript {
class IVirtualMachine {
public:
    void** vtable;
};
}

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

struct WorkshopMenuText {
    char* data;
    uint32_t length;
};

extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_Set(WorkshopMenuText*, const char*, size_t);
extern "C" bool nsWS_Caravan_ShowMenu(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&, const BGSKeyword*, const WorkshopMenuText&, const BGSLocation*, const BGSListForm*, const BGSListForm*, bool, bool, bool, bool, bool, BSScript::IVirtualMachine*, unsigned int);
extern "C" void MemoryManager_Deallocate(void*, void*, bool);
extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);
extern "C" void atexit_atonexit(void (*)());
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

extern char str_empty[];
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace GameScript {
namespace {
bool latentMem_ObjectReference_OpenWorkshopSettlementMenu(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3) { // src: PC_PDB_2019 0x14140a380
    WorkshopMenuText text;
    text.data = 0;
    text.length = 0;
    const char* messageText;
    if (arg2 != 0) {
        messageText = reinterpret_cast<const char* (*)(TESFullName*)>(arg2->TESFullName::vtable[8])(static_cast<TESFullName*>(arg2));
    } else {
        messageText = str_empty;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&text, messageText, 0);

    bool shown = nsWS_Caravan_ShowMenu(apSelf->GetHandle(), arg1, text, arg3, 0, 0, false, true, false, false, false, apVM, auiStackID);

    if (!shown) {
        if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            BSScript_Variable_QNoneValue_noneVar.value = 0;
            BSScript_Variable_QNoneValue_noneVar.type = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        reinterpret_cast<void (*)(BSScript::IVirtualMachine*, unsigned int, BSScript::Variable*)>(apVM->vtable[49])(apVM, auiStackID, &BSScript_Variable_QNoneValue_noneVar);
    }

    char* textBuffer = text.data;
    if (textBuffer != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, textBuffer, false);
    }
    return true;
}
}
}
}   // namespace ns_GameScript_latentMem_ObjectReference_OpenWorkshopSettlementMenu

// @f4 0x14140a6b0
namespace ns_GameScript_mem_ObjectReference_RaidTargetsAvailable {
typedef uint64_t vfunc_t(...);

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(uint8_t *, char *, uint64_t);
void TESDescription_GetDescription(uint8_t *, uint8_t *, uint8_t *);
struct Handle { uint32_t handle; };
struct Owner { Handle TESObjectREFR_GetHandle(); };
uint32_t nsWS_Caravan_CanShowMenu(const Handle &, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, bool, bool, bool, bool, bool, uint8_t *, uint32_t);
void MemoryManager_Deallocate(uint8_t *, uint8_t *, bool);
void MemoryManager_UpdateInitState(char *, uint32_t *);

uint32_t GameScript_mem_ObjectReference_RaidTargetsAvailable(uint8_t *a1,uint32_t a2,Owner *a3,uint8_t *a4, int64_t a5,uint8_t *a6,uint8_t *a7,uint8_t *a8, bool a9,bool a10,bool a11,bool a12,bool a13)
{
    uint8_t *v1;
    uint32_t v2;
    char *v3;
    struct { uint8_t *f0; uint32_t f1; } m_s18;

    m_s18.f0 = (uint8_t *)0x0;
    m_s18.f1 = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set((uint8_t *)&m_s18.f0,"",0);
    if (a5 != 0) {
        v3 = (char *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(a5 + 0x20) + 0x40)))(a5 + 0x20);
        BSStringT_char_1_DynamicMemoryManagementPol_Set((uint8_t *)&m_s18.f0,v3,0);
        if ((short)m_s18.f1 == 0) {
            TESDescription_GetDescription((uint8_t *)(a5 + 0x30),(uint8_t *)&m_s18.f0,(uint8_t *)0x0);
        }
    }
    v2 = nsWS_Caravan_CanShowMenu(a3->TESObjectREFR_GetHandle(),a4,(uint8_t *)&m_s18.f0, a6,a7,a8,a9,a10,a11,a12,a13,a1, a2);
    v1 = m_s18.f0;
    if (m_s18.f0 != (uint8_t *)0x0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((char *)(&MemoryManager_Instance_cbuffer),(uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate((uint8_t *)&MemoryManager_Instance_cbuffer,v1,false);
    }
    return v2;
}
}   // namespace ns_GameScript_mem_ObjectReference_RaidTargetsAvailable

// @f4 0x14140bb10
namespace ns_GameScript_latentMem_ObjectReference_PlayAnimationAndWait {
// src: PC_PDB_2019 0x14140bb10

struct BSFixedString {
    const char* data;
};

struct FixedStringBuffer260 {
    char text[0x108];
    const char* ptr;
    uint32_t size;
};

struct IAnimationGraphManagerHolder {
    virtual void Slot00();
    virtual bool NotifyAnimationGraph(const BSFixedString& eventName);
};

union TypeInfo {
    uint64_t raw;
    struct {
        uint32_t type;
        uint32_t reserved;
    } value;
    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

struct Variable {
    TypeInfo type;
    uint64_t data;
    Variable(const TypeInfo& t) : type(t), data(0) {}
};

struct BSScriptVM {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void SetResult(uint32_t stackId, const Variable& value);
};

struct AnimEvent {
    uint32_t id;
    BSFixedString name;
};

struct TESObjectREFR {
    char pad00[0x10];
    uint32_t flags;
    uint32_t refId;
    char pad18[0x1a - 0x18];
    uint8_t formType;
    char pad1b[0x48 - 0x1b];
    IAnimationGraphManagerHolder animGraph;
    char pad50[0x10a - 0x50];
    uint8_t loadedState;
};


extern char str_failed_to_register_for_animation_callbac[];
extern char str_model_was_not_loaded_when_we_tried_to_pl[];
extern char str_model_was_not_loaded_when_we_tried_to_pl_2[];
extern char str_is_considered_loaded_but_does_not_have_a[];
extern char str_the_animation_graph_s_cannot_currently_p[];
extern char str_empty[];
extern char str_is_available_only_for_non_actors_Returni[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

void BSFixedString_ctor(BSFixedString* self);
void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* other);
void BSFixedString_dtor(BSFixedString* self);
const char* BSFixedString_QString(const BSFixedString* self);
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(const IAnimationGraphManagerHolder* holder);
void IAnimationGraphManagerHolder_GetAnimationGraphProjectName(const IAnimationGraphManagerHolder* holder, BSFixedString* out);
int BSScript_TypeInfo_GetRawType(const TypeInfo* info);
void BSScript_Variable_Cleanup(Variable* variable);
bool GameScript_AnimCallbackMgr_AddLatent(void* mgr, AnimEvent* event, BSScriptVM* vm, uint32_t stackId);
int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(FixedStringBuffer260* buf, const char* fmt, ...);
void GameScript_LogFormError_TESForm(TESObjectREFR* self, const char* text, BSScriptVM* vm, uint32_t stackId, int severity);

bool GameScript_latentMem_ObjectReference_PlayAnimationAndWait(BSScriptVM* vm, uint32_t stackId, TESObjectREFR* self, const BSFixedString& animation, const BSFixedString& eventName)
{
    bool result = false;
    TESObjectREFR* actor = self->formType == 0x41 ? self : 0;
    if (!actor) {
        result = self->animGraph.NotifyAnimationGraph(animation);
        if (result) {
            AnimEvent event;
            event.id = self->refId;
            BSFixedString_ctor_2(&event.name, &eventName);
            bool failed = !GameScript_AnimCallbackMgr_AddLatent(BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr, &event, vm, stackId);
            BSFixedString_dtor(&event.name);
            if (!failed)
                return true;
            GameScript_LogFormError_TESForm(self, str_failed_to_register_for_animation_callbac, vm, stackId, 1);
        } else if (self->loadedState != 2) {
            bool fl = ((self->flags >> 11) & 1) != 0;
            if (fl)
                GameScript_LogFormError_TESForm(self, str_model_was_not_loaded_when_we_tried_to_pl, vm, stackId, 2);
            else
                GameScript_LogFormError_TESForm(self, str_model_was_not_loaded_when_we_tried_to_pl_2, vm, stackId, 2);
        } else if (!IAnimationGraphManagerHolder_HasAnimationGraphManager(&self->animGraph)) {
            GameScript_LogFormError_TESForm(self, str_is_considered_loaded_but_does_not_have_a, vm, stackId, 2);
        } else {
            BSFixedString projectName;
            BSFixedString_ctor(&projectName);
            IAnimationGraphManagerHolder_GetAnimationGraphProjectName(&self->animGraph, &projectName);
            FixedStringBuffer260 warning;
            warning.ptr = 0;
            warning.size = 0;
            const char* a = BSFixedString_QString(&animation);
            const char* b = BSFixedString_QString(&projectName);
            BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&warning, str_the_animation_graph_s_cannot_currently_p, b, a);
            GameScript_LogFormError_TESForm(self, warning.ptr ? warning.ptr : str_empty, vm, stackId, 2);
            warning.ptr = 0;
            BSFixedString_dtor(&projectName);
        }
    } else {
        GameScript_LogFormError_TESForm(self, str_is_available_only_for_non_actors_Returni, vm, stackId, 2);
    }
    {
        TypeInfo info(5);
        Variable value(info);
        if (BSScript_TypeInfo_GetRawType(&value.type) == 5)
            value.data = result != 0;
        vm->SetResult(stackId, value);
        BSScript_Variable_Cleanup(&value);

    }
    return true;
}
}   // namespace ns_GameScript_latentMem_ObjectReference_PlayAnimationAndWait

// @f4 0x14140bd60
namespace ns_GameScript_mem_ObjectReference_PlayGamebryoAnimation {
// src: PC_PDB_2019 0x14140bd60

// Papyrus native ObjectReference.PlayGamebryoAnimation: starts a named Gamebryo sequence on the reference's 3D.

extern const char* animGroupInfo;
extern char str_has_no_animation_controller_manager_and;
extern char str_has_no_3d_and_cannot_have_an_animation_p;

struct NiAVObject;
struct NiControllerManager;
struct VirtualMachine;
class NiControllerSequence;

class NiControllerSequence {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual bool Deactivate(float easeOutTime, bool transition);
    unsigned char field_0008[0x8];
    BSFixedString name;
    bool Activate(char priority, bool startOver, float weight, float easeInTime, NiControllerSequence* timeSyncSequence, bool transition);
};

struct NiControllerManager {
    unsigned char field_0000[0x10];
    unsigned short flags;
    unsigned char field_0012[0x3e];
    NiControllerSequence** sequences;
    unsigned char field_0058[2];
    unsigned short sequenceCount;
};

struct TESObjectREFR {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(int flags);
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41(bool flag);
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual NiAVObject* Get3D();
};

NiControllerManager* NiControllerManager_GetNiControllerManager(NiAVObject* object);
NiControllerSequence* NiControllerManager_GetSequenceByName(NiControllerManager* manager, const BSFixedString& name);
const char* BSFixedString_QString(const BSFixedString* text);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void GameScript_LogFormError_TESForm(TESObjectREFR* form, const char* text, VirtualMachine* vm, unsigned int stackId, int severity);

bool GameScript_mem_ObjectReference_PlayGamebryoAnimation(VirtualMachine* vm, unsigned int stackId, TESObjectREFR* self, const BSFixedString& animation, bool startOver, float easeInTime)
{
    bool ret = false;
    NiAVObject* root = self->Get3D();
    if (root) {
        NiControllerManager* manager = NiControllerManager_GetNiControllerManager(root);
        if (manager) {
            NiControllerSequence* sequence = NiControllerManager_GetSequenceByName(manager, animation);
            if (sequence) {
                self->Slot13(0x10000000);
                for (unsigned int i = 0; i < manager->sequenceCount; ++i) {
                    NiControllerSequence* other = manager->sequences[i];
                    if (_stricmp(BSFixedString_QString(&other->name), animGroupInfo) != 0)
                        other->Deactivate(0.0f, false);
                }
                sequence->Activate(0, startOver, 1.0f, easeInTime, 0, false);
                manager->flags |= 8;
                self->Slot41(true);
                ret = true;
            } else {
                char serror[1024];
                BSsprintf_char_uint64(serror, 0x400, "does not have an animation named \"%s\"", BSFixedString_QString(&animation));
                GameScript_LogFormError_TESForm(self, serror, vm, stackId, 2);
            }
        } else {
            GameScript_LogFormError_TESForm(self, &str_has_no_animation_controller_manager_and, vm, stackId, 2);
        }
    } else {
        GameScript_LogFormError_TESForm(self, &str_has_no_3d_and_cannot_have_an_animation_p, vm, stackId, 2);
    }
    return ret;
}
}   // namespace ns_GameScript_mem_ObjectReference_PlayGamebryoAnimation

// @f4 0x14140bf30
namespace ns_GameScript_mem_ObjectReference_PlayImpactEffect {
extern void* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;

struct VirtualMachine;
struct BSFixedString;
struct BGSImpactDataSet;

void* TESObjectCELL_GetbhkWorld(TESObjectCELL* cell);
void GameScript_LogFormError_TESForm(TESObjectREFR* object, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);
bool BGSImpactManager_PlayImpactEffect(void* manager, TESObjectREFR* object, BGSImpactDataSet* impactData, const BSFixedString* nodeName, NiPoint3* pickDirection, float pickLength, bool applyNodeRotation, bool useNodeLocalRotation);

// Papyrus native body: plays an impact effect on the reference's havok world along a pick direction, or traces why it cannot.
bool GameScript_mem_ObjectReference_PlayImpactEffect(VirtualMachine* virtualMachine, unsigned int stackId, TESObjectREFR* object, BGSImpactDataSet* impactData, const BSFixedString* nodeName, float pickDirX, float pickDirY, float pickDirZ, float pickLength, bool applyNodeRotation, bool useNodeLocalRotation)
{
    if (object->pParentCell != nullptr && TESObjectCELL_GetbhkWorld(object->pParentCell) != nullptr) {
        if (impactData != nullptr) {
            NiPoint3 pickDirection;
            pickDirection.x = pickDirX;
            pickDirection.y = pickDirY;
            pickDirection.z = pickDirZ;
            return BGSImpactManager_PlayImpactEffect(BSTSingletonSDMBase_pinstanceS_BGSImpactManager, object, impactData, nodeName, &pickDirection, pickLength, applyNodeRotation, useNodeLocalRotation);
        }
        GameScript_LogFormError_TESForm(object, "cannot play a None impact effect", virtualMachine, stackId, 2);
        return false;
    }
    GameScript_LogFormError_TESForm(object, "has no parent cell or world space", virtualMachine, stackId, 2);
    return false;
}
}   // namespace ns_GameScript_mem_ObjectReference_PlayImpactEffect

// @f4 0x14140c030
namespace ns_GameScript_mem_ObjectReference_PlaySyncedAnimationSS {
// src: PC_PDB_2019 0x14140c030 (function name, parameters and locals)
// src: PDB 1.10.155 (class, member, method, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    BSFixedString& operator=(const BSFixedString& arString) throw();

    void* pData;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

class BSAnimationGraphManager;
class BSAnimationGraphChannel;
class BShkbAnimationGraph;
class NiAVObject;
template <class T> class BSScrapArray;
template <class T, template <class> class TRefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class, virtual slots, NotifyAnimationGraph and its parameter; a private stand-in because the shared header declares no NotifyAnimationGraph)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder() throw();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName) throw();
public:
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool PopulateGraphNodesToTarget(BSScrapArray<NiAVObject*>&) const;
    virtual bool ConstructAnimationGraph(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) = 0;
    virtual bool InitializeAnimationGraphVariables(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual bool SetupAnimEventSinks(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&);
    virtual void DoFailedToLoadGraph() const;
    virtual bool CreateAnimationChannels(BSScrapArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> >&);
    virtual void PostCreateAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostChangeAnimationManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual bool ShouldUpdateAnimation() const;
    virtual unsigned int GetGraphVariableCacheSize() const;
private:
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, bool& arbOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, int& ariOut) const;
    virtual bool GetGraphVariableImpl(const BSFixedString& arVariable, float& arfOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, int& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, float& arOut) const;
public:
    virtual void PreUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PostUpdateAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&) const;
    virtual void PreLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
    virtual void PostLoadAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);

    bool NotifyAnimationGraph(const BSFixedString& arEventName) throw() { return NotifyAnimationGraphImpl(arEventName); }
};

// src: PDB 1.10.155 (bases, the size, 0x110; a private stand-in because the shared header declares no virtual list)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    uint8_t unknown0b8[0x58];
};

namespace BSScript
{
    // src: PDB 1.10.155 (enumeration)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3
        };
    };

    // src: PDB 1.10.155 (class, virtual slots)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
        virtual void GetErrorMsg(BSFixedString& arMessage) const throw() = 0;
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (class template, members)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) throw() : kMessage(aMessage) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const throw();

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    // src: PDB 1.10.155 (member)
    struct BSIntrusiveRefCounted
    {
        unsigned int uiRefCount;
    };

    // src: PDB 1.10.155 (class, virtual slots; the PostCachedErrorToLogger overloads are declared in descending slot order)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();    // 000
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
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, ErrorLogger::Severity) const throw();    // 1e8
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage&, unsigned int, ErrorLogger::Severity) const throw();    // 1e0
    };
}

namespace GameScript
{
    // src: PC_PDB_2019 0x141359110
    void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                      BSScript::ErrorLogger::Severity aeSeverity) throw();

    namespace
    {
        bool mem_ObjectReference_PlaySyncedAnimationSS(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                                       const BSFixedString& arg1, TESObjectREFR* arg2, const BSFixedString& arg3) throw();
    }
}

// a string literal with no name in the shared map, read at its use through its placeholder
extern const char str_is_an_Actor_and_should_not_be_passed_to[];
extern const char str_is_an_Actor_and_PlaySyncedAnimationSS_sh[];

namespace GameScript
{
    namespace
    {
        bool mem_ObjectReference_PlaySyncedAnimationSS(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf,
                                                       const BSFixedString& arg1, TESObjectREFR* arg2, const BSFixedString& arg3) throw()
        {
    BSFixedString sanim1(arg1);
    BSFixedString sanim2(arg3);
    bool bResult = false;  // Q14: result accumulator, kept for the bytes (the PDB lists no such local)
    TESObjectREFR* pSelf = (apSelf->cFormType == 0x41 ? apSelf : (TESObjectREFR*)0);  // Q14: form-type-checked self, kept for the bytes (the PDB lists no such local)

    if (arg2)
    {
        if (pSelf == 0)
        {
            if ((arg2->cFormType == 0x41 ? arg2 : (TESObjectREFR*)0) == 0)
            {
                bResult = apSelf->NotifyAnimationGraph(sanim1);
                bResult = arg2->NotifyAnimationGraph(sanim2) || bResult;
            }
            else
            {
                LogFormError(arg2, str_is_an_Actor_and_should_not_be_passed_to, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
            }
        }
        else
        {
            LogFormError(apSelf, str_is_an_Actor_and_PlaySyncedAnimationSS_sh, apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
        }
    }
    else
    {
        apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot play an animation on a None object"),
                                       auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }

            return bResult;
        }
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_PlaySyncedAnimationSS

// @f4 0x14140c6e0
namespace ns_GameScript_mem_ObjectReference_PreloadExteriorCell {
extern void* tes_2;

struct Ref
{
    char pad00[0xd0];
    float posX;     // 0xd0
    float posY;     // 0xd4
};

void* TESObjectREFR_GetWorldSpace(Ref* ref) throw();
void TES_PreloadWorld(void* world, void* cell, int x, int y, bool flag) throw();
void GameScript_LogFormError_TESForm(Ref* ref, const char* text, void* self, uint32_t id, uint32_t level) throw();

static float FloorF(float v)
{
    float t = (float)(int)v;
    if (!(v - t >= 0.0f))
        t -= 1.0f;
    return t;
}

void GameScript_mem_ObjectReference_PreloadExteriorCell(void* self, uint32_t id, Ref* ref)
{
    void* cell = TESObjectREFR_GetWorldSpace(ref);
    if (cell) {
        float fy = FloorF(ref->posY);
        float fx = FloorF(ref->posX);
        TES_PreloadWorld(tes_2, cell, (int)fx >> 12, (int)fy >> 12, true);
    } else {
        GameScript_LogFormError_TESForm(ref, "PreloadExteriorCell called on non-exterior ref.", self, id, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_PreloadExteriorCell

// @f4 0x14140ce90
namespace ns_GameScript_mem_ObjectReference_RemoveAllItems {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

enum ITEM_REMOVE_REASON
{
};

class TESObjectREFR : public TESForm
{
public:
    void RemoveAllItems(TESObjectREFR* target, ITEM_REMOVE_REASON reason);
};

namespace BSScript
{
    class IVirtualMachine;

    namespace ErrorLogger
    {
        enum Severity
        {
        };
    }
}

class PlayerCharacter
{
public:
    void CheckForQuestTargetUpdate(TESObjectREFR* object);
};

namespace GameScript
{
    void LogFormError(TESForm const* form, char const* message, BSScript::IVirtualMachine* machine, unsigned int index, BSScript::ErrorLogger::Severity severity);
}

extern PlayerCharacter* pPlayer_2;
extern char str_Cannot_remove_all_items_from_a_ref_and_g[];

void GameScript_mem_ObjectReference_RemoveAllItems(BSScript::IVirtualMachine* machine, unsigned int index, TESObjectREFR* source, TESObjectREFR* target, uint8_t reason)
{
    if (source != target)
    {
        source->RemoveAllItems(target, (ITEM_REMOVE_REASON)(reason != 0));
        pPlayer_2->CheckForQuestTargetUpdate(source);
        return;
    }
    GameScript::LogFormError(source, str_Cannot_remove_all_items_from_a_ref_and_g, machine, index, (BSScript::ErrorLogger::Severity)2);
}
}   // namespace ns_GameScript_mem_ObjectReference_RemoveAllItems

// @f4 0x14140d630
namespace ns_GameScript_mem_ObjectReference_RemoveKeyword {
// Vtables and constant data used by the keyword-remove bindings.
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const unsigned char GameScript_UniqueIDCompareFunctor_vftable_2[];
extern const unsigned char GameScript_WriteStackWrapper_vftable[];
extern const char str_Cannot_remove_a_None_keyword[];       // "Cannot remove a None keyword"
extern const unsigned char std_Func_impl_vftable_lambda_cb557151[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" {
void ExtraDataList_AddKeywordOverride(void* pExtraList, const void* pKeyword, bool bFlag);
void TESObjectREFR_PostKeywordsModified(void* pRef);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(void* pContainer, void* pCompare, void* pWrite, bool bFlag);
void MemoryManager_UpdateInitState(void* pBuffer, unsigned* pFence);
void* MemoryManager_GetThreadScrapHeap(void* pBuffer);
void* ScrapHeap_Allocate(void* pHeap, size_t nBytes, size_t nAlign);
void BSFixedString_ctor(void* pString);
void BSFixedString_dtor(void* pString);
void BSScript_ICachedErrorMessage_ctor(void* pError);
void BSScript_ICachedErrorMessage_dtor(void* pError);
}

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char pad[0x100];
    void* pExtraDataList;
};

// src: PDB 1.10.155
struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    unsigned short usUniqueID;
};

// src: PDB 1.10.155
struct BSFixedString
{
    unsigned __int64 data;
};

// src: PDB 1.10.155
struct CachedErrorMessage
{
    void* vftable;
    const char* text;
};

// src: PDB 1.10.155
struct StackDataWriteFunctor
{
    void* vftable;
    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
};

// Captured state of the keyword-removal lambda.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;
    const void* pKeyword;
    void* pSelf;
    unsigned char reserved[8];
};

// Tail of the scrap-function implementation vtable.
struct FuncImplVtable
{
    void* reserved[4];
    void (__fastcall* destroy)(void*, bool);
};

// Zeroed state published before the memory-manager init check.
struct Guard
{
    volatile int state;
};

struct Locals
{
    union
    {
        struct
        {
            void* vftable;
            unsigned short uniqueID;
        } compare;
        CachedErrorMessage error;
    };
    BSFixedString errorString;
    StackDataWriteFunctor writeFunctor;
    unsigned char localStorage[24];
    void* funcImpl;
};

// GameScript::`anonymous namespace'::mem_ObjectReference_RemoveKeyword
// src: PC_PDB_2019 0x14140d630
extern "C" void GameScript_mem_ObjectReference_RemoveKeyword(
    void* apVM,
    unsigned int auiStackID,
    RefrOrInventoryObj* apSelf,
    const void* arg1)
{
    Locals locals;
    Guard guard;
    guard.state = 0;

    if (arg1 != nullptr)
    {
        if (apSelf->pRef != nullptr)
        {
            ExtraDataList_AddKeywordOverride(apSelf->pRef->pExtraDataList, arg1, false);
            if (apSelf->pRef != nullptr)
                TESObjectREFR_PostKeywordsModified(apSelf->pRef);
        }
        else
        {
            void* pContainer = apSelf->pContainer;
            locals.compare.vftable = (void*)GameScript_UniqueIDCompareFunctor_vftable_2;
            unsigned short uniqueID = apSelf->usUniqueID;
            locals.writeFunctor.bShouldSplitStacks = true;
            locals.writeFunctor.bTransferEquippedToSplitStack = false;
            locals.compare.uniqueID = uniqueID;
            locals.writeFunctor.vftable = (void*)GameScript_WriteStackWrapper_vftable;

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
            FuncImpl* impl = (FuncImpl*)ScrapHeap_Allocate(heap, sizeof(FuncImpl), __alignof(FuncImpl));
            if (impl != nullptr)
            {
                const void** vt = &impl->vftable;
                *vt = std_Func_impl_vftable_lambda_cb557151;
                impl->pKeyword = arg1;
                impl->pSelf = apSelf;
            }
            locals.funcImpl = impl;
            locals.writeFunctor.bShouldSplitStacks = true;
            locals.writeFunctor.bTransferEquippedToSplitStack = false;

            TESObjectREFR_FindAndWriteStackDataForInventoryItem(pContainer, &locals.compare, &locals.writeFunctor, false);

            if (locals.funcImpl != nullptr)
            {
                FuncImplVtable* vt = *(FuncImplVtable**)locals.funcImpl;
                vt->destroy(locals.funcImpl, locals.funcImpl != locals.localStorage);
            }
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&locals.error);
        locals.error.vftable = (void*)BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        locals.error.text = str_Cannot_remove_a_None_keyword;
        BSFixedString_ctor(&locals.errorString);
        void** vmVtable = *(void***)apVM;
        ((void(__fastcall*)(void*, const void*, unsigned int, unsigned int))vmVtable[60])(
            apVM, &locals.error, auiStackID, 2);
        BSFixedString_dtor(&locals.errorString);
        BSScript_ICachedErrorMessage_dtor(&locals.error);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_RemoveKeyword

// @f4 0x14140d7f0
namespace ns_BGSTESObjectREFRBindings_lambda_cb557151_operator_call {
extern "C" void ExtraDataList_AddKeywordOverride(void* self, void* param, uint32_t flags);
extern "C" void TESObjectREFR_PostKeywordsModified(void* self);

struct BGSTESObjectREFRBindings_lambda_cb557151_operator_call_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void BGSTESObjectREFRBindings_lambda_cb557151_operator_call(BGSTESObjectREFRBindings_lambda_cb557151_operator_call_Struct* self, void* param)
{
    ExtraDataList_AddKeywordOverride(param, self->unk00, 0);
    void* ptr = *self->unk08;
    if (ptr != nullptr) {
        TESObjectREFR_PostKeywordsModified(ptr);
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_cb557151_operator_call

// @f4 0x14140d830
namespace ns_GameScript_A0x4e78afc4_Reload3DHelper {
extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

bool TES_IsCellLoaded(void* manager, void* target, uint32_t flags);
bool ModelLoader_IsReferenceQueued(void* global, void* object);
uint32_t TES_GetCellPriority(void* manager, void* target, uint32_t flags);
void ModelLoader_QueueReference(void* global, void* object, uint32_t value, uint32_t extra);

struct Object
{
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8() = 0;
    virtual void unk2f0() = 0;
    virtual void unk2f8() = 0;
    virtual void unk300() = 0;
    virtual void unk308() = 0;
    virtual void unk310() = 0;
    virtual void unk318() = 0;
    virtual void unk320() = 0;
    virtual void unk328() = 0;
    virtual void unk330() = 0;
    virtual void unk338() = 0;
    virtual void unk340() = 0;
    virtual void unk348() = 0;
    virtual void unk350() = 0;
    virtual void unk358() = 0;
    virtual void unk360() = 0;
    virtual void unk368() = 0;
    virtual void unk370() = 0;
    virtual void unk378() = 0;
    virtual void unk380() = 0;
    virtual void unk388() = 0;
    virtual void unk390() = 0;
    virtual void unk398() = 0;
    virtual void unk3a0() = 0;
    virtual void unk3a8() = 0;
    virtual void unk3b0() = 0;
    virtual void unk3b8(uint32_t code) = 0;
    virtual void unk3c0() = 0;
    virtual void unk3c8() = 0;
    virtual void unk3d0() = 0;
    virtual void unk3d8() = 0;
    virtual void unk3e0() = 0;
    virtual void unk3e8() = 0;
    virtual void unk3f0() = 0;
    virtual void unk3f8() = 0;
    virtual void unk400() = 0;
    virtual void unk408() = 0;
    virtual void unk410() = 0;
    virtual void unk418() = 0;
    virtual void unk420() = 0;
    virtual void unk428() = 0;
    virtual void unk430() = 0;
    virtual void unk438() = 0;
    virtual void unk440(uint32_t mode, uint8_t flag) = 0;
    virtual void unk448() = 0;
    virtual void unk450() = 0;
    virtual void unk458() = 0;
    virtual void* unk460() = 0;

    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t kind;
    uint8_t unk1b[0x9d];
    void* target;
};

void GameScript_A0x4e78afc4_Reload3DHelper(Object* object)
{
    Object* match = (object->kind == 0x41) ? object : nullptr;
    if (match)
        return object->unk3b8(0x37);

    object->unk440(0, 1);

    void* initialTarget = object->target;
    object->flags |= 0x08000000u;
    if (!initialTarget)
        return;

    if (!TES_IsCellLoaded(tes_2, initialTarget, 0))
        return;

    if (object->unk460())
        return;

    if (ModelLoader_IsReferenceQueued(BSTSingletonSDMBase_pinstanceS_ModelLoader, object))
        return;

    void* manager = BSTSingletonSDMBase_pinstanceS_ModelLoader;
    uint32_t value = TES_GetCellPriority(tes_2, object->target, 0);
    ModelLoader_QueueReference(manager, object, value, 0);
}
}   // namespace ns_GameScript_A0x4e78afc4_Reload3DHelper

// @f4 0x14140d900
namespace ns_GameScript_mem_ObjectReference_RemoveAllMods {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct Sub100 {
    uint8_t unk00[0x08];
    uint8_t unk08[0x18];
    BSReadWriteLock lock;
};

struct Obj {
    uint8_t unk00[0x100];
    Sub100* sub100;
};

struct Arg3 {
    Obj* obj;
    uint64_t a;
    uint16_t b;
};

extern "C" bool BaseExtraList_RemoveExtra_uchar(void* target, uint8_t val);
extern "C" void GameScript_A0x4e78afc4_Reload3DHelper(Obj* obj);
extern "C" void GameScript_ModifyInventoryItemMod_ushort(uint64_t a, uint16_t b, uint32_t c, uint8_t d, uint8_t e);

void LocalFn(void*, void*, Arg3* arg3) {
    Obj* obj = arg3->obj;
    if (obj) {
        Sub100* s = obj->sub100;
        bool res;
        {
            AutoWriteLock guard(&s->lock);
            res = BaseExtraList_RemoveExtra_uchar(s->unk08, 0x35);
        }
        if (res) {
            GameScript_A0x4e78afc4_Reload3DHelper(obj);
        }
    } else {
        GameScript_ModifyInventoryItemMod_ushort(arg3->a, arg3->b, 0, 0xff, 0);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_RemoveAllMods

// @f4 0x14140d990
namespace ns_GameScript_mem_ObjectReference_RemoveAllModsFromInventoryItem {
void GameScript_ModifyInventoryItemMod_BSScript(void*, void*, void*, void*, uint64_t, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_RemoveAllModsFromInventoryItem(void* p0, void* p1, void* p2, void* p3)
{
    GameScript_ModifyInventoryItemMod_BSScript(p0, p1, p2, p3, 0x0, 0x0);
}
}   // namespace ns_GameScript_mem_ObjectReference_RemoveAllModsFromInventoryItem

// @f4 0x14140db60
namespace ns_GameScript_mem_ObjectReference_RemoveModFromInventoryItem {
void GameScript_ModifyInventoryItemMod_BSScript(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void GameScript_mem_ObjectReference_RemoveModFromInventoryItem(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	GameScript_ModifyInventoryItemMod_BSScript(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 0);
}
}   // namespace ns_GameScript_mem_ObjectReference_RemoveModFromInventoryItem

// @f4 0x14140db90
namespace ns_GameScript_mem_ObjectReference_Repair {
// Same code as 0x1413b11e0 (matched). Original name unknown.

extern void* TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRepairWorkshopObject(void*, void*, void*);

void GameScript_mem_ObjectReference_Repair(void* apArg1, void* apArg2, void* apArg3)
{
    TaskQueueInterface_QueueRepairWorkshopObject(TaskQueueInterface_pInstance, apArg3, apArg3);
}
}   // namespace ns_GameScript_mem_ObjectReference_Repair

// @f4 0x14140dea0
namespace ns_BGSTESObjectREFRBindings_lambda_2836ae45_operator_call {
void ExtraDataList_RemoveKeywordOverride(char*, char*);
void TESObjectREFR_PostKeywordsModified(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_2836ae45_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    ExtraDataList_RemoveKeywordOverride(arg1, value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value4 = *reinterpret_cast<char**>(value3);
    if (value4 != 0) {
        TESObjectREFR_PostKeywordsModified(value4);
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_2836ae45_operator_call

// @f4 0x14140e300
namespace ns_GameScript_mem_ObjectReference_Say {
class Actor;
class TESTopic;
class TESTopicInfo;

namespace GameScript {

void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
void SayTopic(TESObjectREFR* apSpeaker, TESTopic* apTopic, TESTopicInfo* apTopicInfo, Actor* apActorToSpeakAs, TESObjectREFR* apTarget, bool abSpeakInPlayersHead);
}

// src: STRING "Say" (native function of the script class ObjectReference)
void mem_ObjectReference_Say(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apRef, TESTopic* apTopic, Actor* apActorToSpeakAs, bool abSpeakInPlayersHead, TESObjectREFR* apTarget)
{
    if (apTopic)
        SayTopic(apRef, apTopic, nullptr, apActorToSpeakAs, apTarget, abSpeakInPlayersHead);
    else
        LogFormError(apRef, "cannot speak a None topic info", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}
}   // namespace ns_GameScript_mem_ObjectReference_Say

// @f4 0x14140e360
namespace ns_GameScript_mem_ObjectReference_SayCustom {
struct ScriptLog;
struct ObjectReference;
struct Keyword;
struct Package;
struct PackageManager;

struct PackageMatch {
    uintptr_t reserved00;
    uintptr_t reserved08;
    uintptr_t reserved10;
    uintptr_t reserved18;
    Package* package;
};

extern PackageManager* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern PackageMatch* BGSStoryTeller_GetRunningQuestTopicInfo(PackageManager*, uint32_t, uint32_t, ObjectReference*, ObjectReference*, const void*, const void*, Keyword*);
extern void GameScript_SayTopic(ObjectReference*, Package*, PackageMatch*, ObjectReference*, ObjectReference*, bool);
extern void GameScript_LogFormError_TESForm(ObjectReference*, const char*, ScriptLog*, uint32_t, uint32_t);

void GameScript_mem_ObjectReference_SayCustom(ScriptLog* log, uint32_t stackId, ObjectReference* subject, Keyword* keyword,
                   ObjectReference* target, bool usePlayer, ObjectReference* partner)
{
    if (keyword) {
        Package* package = 0;
        PackageMatch* match = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, 0, 0, subject, partner, 0, 0, keyword);
        if (match) {
            package = match->package;
        }
        return GameScript_SayTopic(subject, package, match, target, partner, usePlayer);
    }
    return GameScript_LogFormError_TESForm(subject, "no keyword supplied", log, stackId, 2);
}
}   // namespace ns_GameScript_mem_ObjectReference_SayCustom

// @f4 0x14140e410
namespace ns_GameScript_mem_ObjectReference_SendStealAlarm {
struct RefObject
{
    virtual void release(int);
    uint32_t refCount;
};

struct BGSObjectInstance
{
    uint64_t data;
    RefObject* object;
};

void* ExtraDataList_GetInstanceData(void*);
int16_t ExtraDataList_GetCount(void*);
void BGSObjectInstance_ctor_TESForm(void*, void*, void*);
void Actor_StealAlarm(void*, void*, void*, int, int, void*, bool);
void GameScript_LogFormError_TESForm(void*, const char*, void*, unsigned int, int);

void GameScript_mem_ObjectReference_SendStealAlarm(void* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    void* form = *(void**)((uint8_t*)apSelf + 0xe0);
    void* instanceData = ExtraDataList_GetInstanceData(*(void**)((uint8_t*)apSelf + 0x100));
    BGSObjectInstance objInstance;
    BGSObjectInstance_ctor_TESForm(&objInstance, form, instanceData);

    if (arg1 != 0)
    {
        int count = ExtraDataList_GetCount(*(void**)((uint8_t*)apSelf + 0x100));
        bool flag = false;
        Actor_StealAlarm(arg1, apSelf, &objInstance, count, 0, 0, flag);
    }
    else
    {
        GameScript_LogFormError_TESForm(apSelf, "cannot be stolen by a None actor", apVM, auiStackID, 2);
    }

    RefObject* object = objInstance.object;
    if (object != 0)
    {
        if (_InterlockedDecrement((long*)&object->refCount) == 0)
        {
            object->release(1);
        }
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SendStealAlarm

// @f4 0x14140e4f0
namespace ns_GameScript_mem_ObjectReference_SetActivateTextOverride {
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void ExtraDataList_SetActivateText(unsigned __int64, unsigned __int64);

void GameScript_mem_ObjectReference_SetActivateTextOverride(void*, void*, Arg2* apArg2, unsigned __int64 auiArg3)
{
	ExtraDataList_SetActivateText(apArg2->u100, auiArg3);
	apArg2->V13(0x80000000);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetActivateTextOverride

// @f4 0x14140e530
namespace ns_GameScript_mem_ObjectReference_SetActorCause {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Target
{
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot(void* arg);
};

void* ActorCause_ctor_Actor(void* memory, void* arg) throw();
inline void* NewItem(void* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x18, 0, false);
    return memory ? ActorCause_ctor_Actor(memory, source) : 0;
}
//(void* memory, void* arg) throw();

void GameScript_mem_ObjectReference_SetActorCause(void* unused0, void* unused1, Target* target, void* source)
{
    target->Slot(source ? NewItem(source) : 0);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetActorCause

// @f4 0x14140eb30
namespace ns_GameScript_mem_ObjectReference_SetAnimationVariableBool {
struct ScriptSource;
struct ScriptVariableName;

// src: reasoned name from the variable lookup and diagnostic.
struct ScriptVariableTable {
    uintptr_t unk00;
};

struct ScriptVariableContext {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    ScriptVariableTable variables;
};

bool IAnimationGraphManagerHolder_SetGraphVariable_bool(ScriptVariableTable* variables, const ScriptVariableName* name, bool lookupFlag);
const char* BSFixedString_QString(const ScriptVariableName* name);
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void GameScript_LogFormError_TESForm(ScriptVariableContext* context, const char* message, const ScriptSource* source,
                   unsigned int line, int severity);

// src: reasoned name for the lookup that reports a missing variable.
void FindScriptVariableOrReport(const ScriptSource* source, unsigned int line, ScriptVariableContext* context,
                                const ScriptVariableName* name, bool lookupFlag) {
    if (!IAnimationGraphManagerHolder_SetGraphVariable_bool(&context->variables, name, lookupFlag)) {
        char message[1024];
        FormatTextBuffer(message, sizeof(message), "cannot find variable named %s", BSFixedString_QString(name));
        GameScript_LogFormError_TESForm(context, message, source, line, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetAnimationVariableBool

// @f4 0x14140ebd0
namespace ns_GameScript_mem_ObjectReference_SetAnimationVariableFloat {
extern char str_cannot_find_variable_named_s[];
int BSsprintf_char_uint64(char*, size_t, const char*, ...);
uint8_t IAnimationGraphManagerHolder_SetGraphVariable_float(void*, void*, float);
void* BSFixedString_QString(void*);
void GameScript_LogFormError_TESForm(void*, const char*, void*, uint32_t, int);

void GameScript_mem_ObjectReference_SetAnimationVariableFloat(void* a, uint32_t b, void* c, void* d, float e)
{
    char buf[0x400];
    if (!IAnimationGraphManagerHolder_SetGraphVariable_float((uint8_t*)c + 0x48, d, e))
    {
        BSsprintf_char_uint64(buf, 0x400, str_cannot_find_variable_named_s, BSFixedString_QString(d));
        GameScript_LogFormError_TESForm(c, buf, a, b, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetAnimationVariableFloat

// @f4 0x14140ec70
namespace ns_GameScript_mem_ObjectReference_SetAnimationVariableInt {
struct ScriptVM;
struct FixedString;
struct VariableTable
{
    void* entries;
};

struct Reference
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint64_t formData;
    void* baseObject;
    float rotation[3];
    float position[3];
    void* parentCell;
    VariableTable variables;
};
bool IAnimationGraphManagerHolder_SetGraphVariable_int(VariableTable* variables, const FixedString& name, uint32_t value);
const char* BSFixedString_QString(const FixedString* name);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void GameScript_LogFormError_TESForm(Reference* reference, const char* message, ScriptVM* vm,
                   uint32_t stackId, uint32_t severity);

void GameScript_mem_ObjectReference_SetAnimationVariableInt(ScriptVM* vm, uint32_t stackId, Reference* reference,
                   const FixedString& name, uint32_t value)
{
    if (!IAnimationGraphManagerHolder_SetGraphVariable_int(&reference->variables, name, value))
    {
        char message[1024];
        BSsprintf_char_uint64(message, sizeof(message), "cannot find variable named %s", BSFixedString_QString(&name));
        GameScript_LogFormError_TESForm(reference, message, vm, stackId, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetAnimationVariableInt

// @f4 0x14140ed10
namespace ns_GameScript_mem_ObjectReference_SetAttractionActive {
class BGSKeyword;
void TESObjectREFR_SetAttractionActive(TESObjectREFR* apRef, BGSKeyword* apKeyword, bool abActive);

namespace GameScript {

void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: STRING "SetAttractionActive" (native function of the script class ObjectReference)
void mem_ObjectReference_SetAttractionActive(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apRef, BGSKeyword* apKeyword, bool abActive)
{
    if (apKeyword)
        TESObjectREFR_SetAttractionActive(apRef, apKeyword, abActive);
    else
        LogFormError(apRef, "No keyword specified.", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}
}   // namespace ns_GameScript_mem_ObjectReference_SetAttractionActive

// @f4 0x14140ed50
namespace ns_GameScript_mem_ObjectReference_SetDirectAtTarget {
namespace BSScript
{
    class IVirtualMachine;
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;
};

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList
{
public:
    void SetDirectAtTarget(ObjectRefHandle target);
};

class TESObjectREFR
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(uint32_t changeFlags);  // slot 13

    ObjectRefHandle GetHandle();

    uint8_t unk08[0x100 - 8];
    ExtraDataList* spExtraList;  // 100
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// Papyrus ObjectReference.SetDirectAtTarget: stores the target's handle in the reference's extra data.
void GameScript_mem_ObjectReference_SetDirectAtTarget(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, TESObjectREFR* arg1)
{
    apSelf->Slot13(0x80000000);
    apSelf->spExtraList->SetDirectAtTarget(arg1 ? ObjectRefHandle(arg1->GetHandle()) : BSUntypedPointerHandle_21_5_hNull);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetDirectAtTarget

// @f4 0x14140edc0
namespace ns_GameScript_SetScaleFunctor_SaveImpl {
// GameScript::`anonymous namespace'::SetScaleFunctor::SaveImpl
// src: PC_PDB_2019 0x14140edc0
namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

struct StreamBuffer
{
    char pad[0x10];
    char* pCurrent; // +0x10
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes); // slot 5
    template <class T> __forceinline bool Save(T aValue)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            T*& rpCur = (T*&)pStreamBuffer->pCurrent;
            *rpCur++ = aValue;
            return true;
        }
        return Write(sizeof(T), (const char*)&aValue) == BSStorageDefs::kSuccess;
    }
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
public:
    volatile long iRefCount;               // +0x08
    StreamBuffer* pStreamBuffer; // +0x10
    bool bUseStreamBuffer;                 // +0x18
};

class TESObjectREFR;
template <int A, int B> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

namespace GameScript {

bool SaveObjectReferenceHandle(BSStorage& arStorage, const BSPointerHandle<TESObjectREFR>& arHandle);

class DelayFunctor
{
public:
    virtual ~DelayFunctor();
    virtual bool SaveImpl(BSStorage& arStorage) const;
    volatile long iRefCount;
    unsigned int uiStackID;
};

namespace {

class SetScaleFunctor : public DelayFunctor
{
public:
    virtual bool SaveImpl(BSStorage& arStorage) const;
    BSPointerHandle<TESObjectREFR> hRef; // +0x10
    float fScale;                        // +0x14
};

bool SetScaleFunctor::SaveImpl(BSStorage& arStorage) const
{
    return SaveObjectReferenceHandle(arStorage, hRef) && arStorage.Save(fScale);
}

}

}
}   // namespace ns_GameScript_SetScaleFunctor_SaveImpl

// @f4 0x14140ee70
namespace ns_GameScript_SetScaleFunctor_LoadImpl {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3];
    float m14; // +0x14
    Object5* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct Object3
{
    uint8_t pad0[0xb0];
    Object4* mb0; // +0xb0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern Object3* BSTSingletonSDMBase_pinstanceS_GameVM;
unsigned char GameScript_LoadObjectReferenceHandle(void*, void*, void*);

unsigned char GameScript_SetScaleFunctor_LoadImpl(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4)
{
    float tmp;
    int value3;
    unsigned char result;
    int result2;
    void* value8;
    Object5* value9;
    void* value6;
    void* value7;
    void* result3;
    result = GameScript_LoadObjectReferenceHandle(apArg2, &apArg1->m10, apArg4);
    unsigned char value5;
    if (result != 0)
    {
        result2 = apArg2->vf4(4, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_49;
        }
        apArg1->m14 = tmp;
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_49: ;
        value5 = 0;
    }
    if ((void*)BSTSingletonSDMBase_pinstanceS_GameVM->mb0 != (void*)apArg1->m18)
    {
        value8 = BSTSingletonSDMBase_pinstanceS_GameVM->mb0;
        value9 = apArg1->m18;
        if (BSTSingletonSDMBase_pinstanceS_GameVM->mb0 != 0)
        {
            value6 = apArg1->m18;
            value7 = BSTSingletonSDMBase_pinstanceS_GameVM->mb0;
            _InterlockedIncrement((long*)&BSTSingletonSDMBase_pinstanceS_GameVM->mb0->m8);
            value8 = value7;
            value9 = (Object5*)value6;
        }
        apArg1->m18 = (Object5*)value8;
        if (value9 != 0)
        {
            if (_InterlockedDecrement((long*)&value9->m8) == 0)
            {
                result3 = value9->vf0(1);
            }
        }
    }
    return value5;
}
}   // namespace ns_GameScript_SetScaleFunctor_LoadImpl

// @f4 0x14140f1a0
namespace ns_GameScript_mem_ObjectReference_SetHarvested {
uint8_t TESProduceForm_SetHarvested(char*, uint8_t);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_SetHarvested(char* arg0, uint32_t arg1, char* arg2, uint8_t arg3)
{
    uint8_t result1 = TESProduceForm_SetHarvested(arg2, arg3);
    if (result1 == 0) {
        GameScript_LogFormError_TESForm(arg2, "is not a Produce form", arg0, arg1, 0x2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetHarvested

// @f4 0x14140f200
namespace ns_GameScript_mem_ObjectReference_SetLockLevel {
extern "C" void* TESObjectREFR_GetLock(void* self);
extern "C" void* TESObjectREFR_AddLock(void* self);
extern "C" void REFR_LOCK_SetLocked(void* self, int value);
extern "C" void TESObjectREFR_AddLockChange(void* self);

extern "C" void GameScript_mem_ObjectReference_SetLockLevel(void* self, void* a2, void* a3, uint32_t a4)
{
    void* rbx = a3;
    uint8_t sil = static_cast<uint8_t>(a4);
    uint8_t dil = 0;
    void* rax = TESObjectREFR_GetLock(rbx);
    if (rax == nullptr) {
        dil = 1;
        rax = TESObjectREFR_AddLock(rbx);
        if (rax == nullptr) {
            return;
        }
    }
    *reinterpret_cast<uint8_t*>(rax) = sil;
    if (dil != 0) {
        REFR_LOCK_SetLocked(rax, 0);
    }
    TESObjectREFR_AddLockChange(rbx);
    void** vtbl = *reinterpret_cast<void***>(rbx);
    reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x29])(rbx, 1);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetLockLevel

// @f4 0x14140f280
namespace ns_GameScript_mem_ObjectReference_SetLocRefType {
struct VirtualMachine;
struct ObjectReference;
struct BGSLocation;
struct TESForm;

extern char str_Cannot_set_loc_ref_type_on_a_ref_for_a_N;
extern char str_has_a_loc_ref_type_forced_from_the_base;
extern char str_was_not_created_in_game_and_thus_cannot_2;

bool TESForm_IsCreated(ObjectReference* object);
void* TESObjectREFR_GetBaseLocationRefType(ObjectReference* object);
void BGSLocation_AddNewSpecialRef(BGSLocation* location, ObjectReference* object, TESForm* refType);
void BSScript_IVirtualMachine_PostErrorToLogger_char_53(VirtualMachine* virtualMachine, const char* message, unsigned int stackId, int severity);
void GameScript_LogFormError_TESForm(ObjectReference* object, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);

// Papyrus native: sets the location reference type of an object reference, or reports why it cannot.
void GameScript_mem_ObjectReference_SetLocRefType(VirtualMachine* virtualMachine, unsigned int stackId, ObjectReference* object, BGSLocation* location, TESForm* refType)
{
    if (TESForm_IsCreated(object)) {
        if (TESObjectREFR_GetBaseLocationRefType(object) == 0) {
            if (location != 0) {
                BGSLocation_AddNewSpecialRef(location, object, refType);
            } else {
                BSScript_IVirtualMachine_PostErrorToLogger_char_53(virtualMachine, &str_Cannot_set_loc_ref_type_on_a_ref_for_a_N, stackId, 2);
            }
        } else {
            GameScript_LogFormError_TESForm(object, &str_has_a_loc_ref_type_forced_from_the_base, virtualMachine, stackId, 2);
        }
    } else {
        GameScript_LogFormError_TESForm(object, &str_was_not_created_in_game_and_thus_cannot_2, virtualMachine, stackId, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetLocRefType

// @f4 0x14140f330
namespace ns_GameScript_SetMotionTypeFunctor_SaveImpl {
struct StreamBuffer {
    uint8_t unk00[0x10];
    uint8_t* cursor;
};

class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual int32_t Write(uint32_t size, const void* data);

    uint64_t unk08;
    StreamBuffer* buffer;
    bool buffered;
};

int32_t BSStorage_PrepareStreamBuffer(SaveStream* stream, uint32_t size);
bool GameScript_SaveObjectReferenceHandle(SaveStream* stream, void* data);

inline bool WriteByte(SaveStream* stream, const uint8_t* value) {
    if (stream->buffered && stream->buffer) {
        if (BSStorage_PrepareStreamBuffer(stream, 1)) {
            return false;
        }
        StreamBuffer* buffer = stream->buffer;
        *buffer->cursor = *value;
        ++buffer->cursor;
        return true;
    }
    return stream->Write(1, value) == 0;
}

struct SavedFlags {
    bool GameScript_SetMotionTypeFunctor_SaveImpl(SaveStream* stream);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t header;
    uint8_t mode;
    uint8_t unk15[0xb];
    bool enabled;
};

// Saves the header, mode byte and enabled flag.
bool SavedFlags::GameScript_SetMotionTypeFunctor_SaveImpl(SaveStream* stream) {
    if (GameScript_SaveObjectReferenceHandle(stream, &header)) {
        uint8_t value = mode;
        if (WriteByte(stream, &value)) {
            value = enabled != 0;
            if (WriteByte(stream, &value)) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_GameScript_SetMotionTypeFunctor_SaveImpl

// @f4 0x14140f430
namespace ns_GameScript_SetMotionTypeFunctor_LoadImpl {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
	{
		T* newPtr = a_rhs.ptr;
		T* old = ptr;
		if (newPtr != old) {
			if (newPtr)
				newPtr->IncRef();
			ptr = newPtr;
			if (old)
				old->DecRef();
		}
		return *this;
	}

	T* ptr;
};

class IStorage
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);  // 20

	template <class T>
	bool ReadValue(T& a_value)
	{
		T value;
		if (Read(sizeof(T), &value) != 0)
			return false;
		a_value = value;
		return true;
	}
};

struct GlobalData
{
	uint8_t                         unk00[0xB0];
	BSTSmartPointer<RefCountedBase> unkB0;  // B0
};

extern GlobalData* BSTSingletonSDMBase_pinstanceS_GameVM;

bool GameScript_LoadObjectReferenceHandle(IStorage* a_storage, void* a_target, void* a_context);

class SavedFlags
{
public:
	bool GameScript_SetMotionTypeFunctor_LoadImpl(IStorage* a_storage, void* a_unused, void* a_context);

	uint8_t                         unk00[0x10];
	uint32_t                        unk10;  // 10
	uint32_t                        unk14;  // 14
	BSTSmartPointer<RefCountedBase> unk18;  // 18
	bool                            unk20;  // 20
};

bool SavedFlags::GameScript_SetMotionTypeFunctor_LoadImpl(IStorage* a_storage, void*, void* a_context)
{
	uint8_t value = 0;
	bool ok = GameScript_LoadObjectReferenceHandle(a_storage, &unk10, a_context) && a_storage->ReadValue(value);
	unk14 = value;
	ok = ok && a_storage->ReadValue(value);
	unk20 = value != 0;
	unk18 = BSTSingletonSDMBase_pinstanceS_GameVM->unkB0;
	return ok;
}
}   // namespace ns_GameScript_SetMotionTypeFunctor_LoadImpl

// @f4 0x14140f510
namespace ns_GameScript_latentMem_ObjectReference_SetMotionType {
struct RefHandle {
  unsigned value;
  RefHandle() {}
  RefHandle(const RefHandle &rhs) : value(rhs.value) {}
};
struct MotionReference : TESObjectREFR {
  RefHandle TESObjectREFR_GetHandle() throw();
};
class NiAVObject : public NiRefObject {
public:
  void Release() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) == 0)
      DeleteThis();
  }
};
struct ReferenceScene {
  struct Methods {
    void *preceding[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
  } *methods;
};
namespace BSScript {
struct Variable {
  union {
    uint64_t bits;
    unsigned kind;
  } type;
  uint64_t data;
  Variable() {
    type.bits = 0;
    type.kind = 0;
    data = 0;
  }
};
struct CachedError {
  const void *methods;
  const char *message;
  BSFixedString cached;
};
struct IVirtualMachine {
  struct Methods {
    void *beforeReturn[49];
    void (*Return)(IVirtualMachine *, unsigned, const Variable &);
    void *beforeLog[10];
    void (*Log)(IVirtualMachine *, const CachedError &, unsigned, int);
  } *methods;
  long refCount;
};
} // namespace BSScript
extern void BSScript_ICachedErrorMessage_ctor(BSScript::CachedError *);
extern void BSScript_ICachedErrorMessage_dtor(BSScript::CachedError *);
extern void BSFixedString_ctor(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);
extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern unsigned BSScript_Variable_QNoneValue_local_static_guard;
extern void atexit_BSScript_Variable_QNoneValue_noneVar();
extern const char str_Internal_error_could_not_queue_SetMotion[], str_has_no_3d_and_so_cannot_have_its_motion[];
extern void GameScript_LogFormError_TESForm(const TESForm *, const char *,
                          BSScript::IVirtualMachine *, unsigned, int);
class GameVM;
extern GameVM *BSTSingletonSDMBase_pinstanceS_GameVM;
namespace GameScript {

struct __declspec(novtable) DelayFunctor {
  virtual ~DelayFunctor() throw();
  long refCount;
  unsigned stackID;
  DelayFunctor(unsigned stack) : refCount(0), stackID(stack) {}
};
namespace {
struct SetMotionTypeFunctor : DelayFunctor {
  virtual ~SetMotionTypeFunctor() throw();
  RefHandle ownerHandle;
  unsigned motionType;
  BSScript::IVirtualMachine *vm;
  bool allowActivate;
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  SetMotionTypeFunctor(BSScript::IVirtualMachine *, unsigned, const RefHandle &,
                       unsigned, bool) throw();
};

__forceinline SetMotionTypeFunctor::SetMotionTypeFunctor(
    BSScript::IVirtualMachine *machine, unsigned stack, const RefHandle &owner,
    unsigned motion, bool activate) throw()
    : DelayFunctor(stack), ownerHandle(owner), motionType(motion), vm(machine) {
  if (machine)
    _InterlockedIncrement(&machine->refCount);
  allowActivate = activate;
}
} // namespace
struct DelayFunctorPointer {
  SetMotionTypeFunctor *ptr;
  DelayFunctorPointer(SetMotionTypeFunctor *object) : ptr(object) {
    if (object)
      _InterlockedIncrement(&object->refCount);
  }
  ~DelayFunctorPointer() {
    SetMotionTypeFunctor *released = ptr;
    if (released && !_InterlockedDecrement(&released->refCount))
      delete released;
  }
};
extern bool GameVM_QueuePostRenderCall(GameVM *, const DelayFunctorPointer &) throw();

extern void BSScript_IVirtualMachine_PostErrorToLogger_char_58_uint(BSScript::IVirtualMachine *, const char *, unsigned,
                          unsigned);

bool SetMotionType(BSScript::IVirtualMachine *apVM, unsigned auiStackID,
                   TESObjectREFR *apSelf, unsigned motionType,
                   bool allowActivate) {
  bool returnNone = false;
  bool result = true;
  switch (motionType) {
  case 1:
  case 2: {
    NiAVObject *root =
        reinterpret_cast<ReferenceScene *>(apSelf)->methods->Get3D(apSelf);
    if (root) {
      root->IncRefCount();
      SetMotionTypeFunctor *functor = new SetMotionTypeFunctor(
          apVM, auiStackID,
          static_cast<MotionReference *>(apSelf)->TESObjectREFR_GetHandle(), motionType,
          allowActivate);
      result = GameVM_QueuePostRenderCall(BSTSingletonSDMBase_pinstanceS_GameVM, functor);
      if (!result) {
        returnNone = true;
        BSScript_IVirtualMachine_PostErrorToLogger_char_58_uint(apVM, str_Internal_error_could_not_queue_SetMotion, auiStackID, 2);
      }
      root->Release();
    } else {
      GameScript_LogFormError_TESForm(apSelf, str_has_no_3d_and_so_cannot_have_its_motion, apVM, auiStackID, 2);
      returnNone = true;
    }
    break;
  }
  default: {
    BSScript::CachedError error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.methods = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    error.message = "Attempting to set an invalid motion type";
    BSFixedString_ctor(&error.cached);
    apVM->methods->Log(apVM, error, auiStackID, 2);
    BSFixedString_dtor(&error.cached);
    BSScript_ICachedErrorMessage_dtor(&error);
    returnNone = true;
    break;
  }
  }
  if (returnNone) {
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
      BSScript_Variable_QNoneValue_local_static_guard |= 1;
      new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
      atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    apVM->methods->Return(apVM, auiStackID, BSScript_Variable_QNoneValue_noneVar);
  }
  return result;
}
} // namespace GameScript
}   // namespace ns_GameScript_latentMem_ObjectReference_SetMotionType

// @f4 0x14140f760
namespace ns_GameScript_mem_ObjectReference_SetOpen {
namespace BSScript
{
    class IVirtualMachine;
}

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly,
                     bool abFromScript, bool abLooping);
    void SetLastFinishedSequence(const char* apSequence);

    char cUnknown000[0x100];
    ExtraDataList* pExtraList;      // 100 (BSTSmartPointer<ExtraDataList>)
};

// src: PC_PDB_2019 (BGSOpenCloseForm, reduced)
class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

bool RemoveSavedAnimationExtraData(ExtraDataList* apExtraList);

namespace GameScript
{
namespace
{

// src: PC_PDB_2019 0x14140f760
// ObjectReference.SetOpen(abOpen): activates the reference when it is not already open (or closed), records the
// finished animation sequence and drops any saved animation state.
void mem_ObjectReference_SetOpen(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf, bool arg1)
{
    BGSOpenCloseForm::OPEN_STATE eState = BGSOpenCloseForm::GetOpenState(apSelf);
    if (arg1)
    {
        if (eState == BGSOpenCloseForm::OPEN_STATE_CLOSED || eState == BGSOpenCloseForm::OPEN_STATE_CLOSING)
            apSelf->ActivateRef(0, 0, 1, false, false, false);
        apSelf->SetLastFinishedSequence("Open");
    }
    else
    {
        if (eState == BGSOpenCloseForm::OPEN_STATE_OPEN || eState == BGSOpenCloseForm::OPEN_STATE_OPENING)
            apSelf->ActivateRef(0, 0, 1, false, false, false);
        apSelf->SetLastFinishedSequence("Close");
    }
    RemoveSavedAnimationExtraData(apSelf->pExtraList);
}

}
}
}   // namespace ns_GameScript_mem_ObjectReference_SetOpen

// @f4 0x14140f810
namespace ns_GameScript_mem_ObjectReference_SetPersistLoc {
struct Script;
struct Target;
struct Reference;

extern const char str_was_not_created_in_game_and_thus_cannot_3[];

bool TESForm_IsCreated(Target* target);
void BGSLocation_AddNewUnloadedRef(Reference* reference, Target* target);
void BSScript_IVirtualMachine_PostErrorToLogger_char_37_uint(Script* script, const char* message, uint32_t stackId, uint32_t severity);
void GameScript_LogFormError_TESForm(Target* target, const char* message, Script* script, uint32_t stackId, uint32_t severity);

void GameScript_mem_ObjectReference_SetPersistLoc(Script* script, uint32_t stackId, Target* target, Reference* reference)
{
    if (TESForm_IsCreated(target))
    {
        if (reference)
            BGSLocation_AddNewUnloadedRef(reference, target);
        else
            BSScript_IVirtualMachine_PostErrorToLogger_char_37_uint(script, "Cannot set None persist loc on a ref", stackId, 2);
    }
    else
    {
        GameScript_LogFormError_TESForm(target, str_was_not_created_in_game_and_thus_cannot_3, script, stackId, 2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetPersistLoc

// @f4 0x14140f9f0
namespace ns_BGSTESObjectREFRBindings_lambda_c385c76f_operator_call {
// src: reasoned (a form with a change-flag setter in slot 13)
class Form
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void AddChange(uint32_t flags); // slot 13
};

void ExtraDataList_SetExtraFlag(void* target, uint32_t flag, bool set);

// src: reasoned
struct Setter
{
    void BGSTESObjectREFRBindings_lambda_c385c76f_operator_call(void* target);

    bool             value; // 0x00
    uint8_t          unk01[7];
    Form** form;  // 0x08
};

// Sets flag 0x20 on the target and marks the form changed.
void Setter::BGSTESObjectREFRBindings_lambda_c385c76f_operator_call(void* target)
{
    ExtraDataList_SetExtraFlag(target, 0x20, value);
    if (*form)
        (*form)->AddChange(0x80000000);
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_c385c76f_operator_call

// @f4 0x14140fc70
namespace ns_GameScript_mem_ObjectReference_SetRadioOn {
uint8_t TESObjectREFR_SetReceiverActive(char*, uint8_t);
void BGSOpenCloseForm_SetOpenState(char*, uint8_t, uint32_t);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_SetRadioOn(char* arg0, uint32_t arg1, char* arg2, uint8_t arg3)
{
    uint8_t result1 = TESObjectREFR_SetReceiverActive(arg2, arg3);
    if (result1 == 0) {
        GameScript_LogFormError_TESForm(arg2, "is not a radio receiver", arg0, arg1, 0x2);
    } else {
        BGSOpenCloseForm_SetOpenState(arg2, arg3, 0);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetRadioOn

// @f4 0x14140fcf0
namespace ns_GameScript_mem_ObjectReference_SetRadioFrequency {
uint8_t TESObjectREFR_SetReceiverFrequency(char*, float);
void GameScript_LogFormError_TESForm(char*, const char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_mem_ObjectReference_SetRadioFrequency(char* arg0, uint32_t arg1, char* arg2, float arg3)
{
    uint8_t result1 = TESObjectREFR_SetReceiverFrequency(arg2, arg3);
    if (result1 == 0) {
        GameScript_LogFormError_TESForm(arg2, "is not a radio receiver", arg0, arg1, 0x2);
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_SetRadioFrequency

// @f4 0x14140fd50
namespace ns_GameScript_mem_ObjectReference_SetRadioVolume {
struct VirtualMachine;
struct ObjectReference;

bool TESObjectREFR_SetReceiverVolume(ObjectReference* reference, float frequency);
void GameScript_LogFormError_TESForm(ObjectReference* reference, const char* message, VirtualMachine* vm, uint32_t stackID, int severity);

// Papyrus native: tunes the reference's radio receiver, reporting an error when it has none.
void GameScript_mem_ObjectReference_SetRadioVolume(VirtualMachine* vm, uint32_t stackID, ObjectReference* reference, float frequency)
{
    if (!TESObjectREFR_SetReceiverVolume(reference, frequency))
        GameScript_LogFormError_TESForm(reference, "is not a radio receiver", vm, stackID, 2);
}
}   // namespace ns_GameScript_mem_ObjectReference_SetRadioVolume

// @f4 0x1414104e0
namespace ns_GameScript_mem_ObjectReference_StartWorkshop {
struct Localm38;

struct Localm38
{
	char pad00[0x30];
};

extern unsigned __int64 pPlayer_2;
extern char str_StartWorkshop_called_on_non_workshop_ref[];
unsigned char Workshop_IsWorkshopActi(unsigned __int64);
unsigned char Workshop_QEnabled();
void Workshop_ContextData_ctor(void*, unsigned __int64);
void Workshop_ToggleWorkshopMode(void*, unsigned __int64);
void GameScript_LogFormError_TESForm(unsigned __int64, void*, unsigned __int64, unsigned int, unsigned int);

void GameScript_mem_ObjectReference_StartWorkshop(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	Localm38 kLocalm38;
	unsigned char r0 = Workshop_IsWorkshopActi(auiArg2);
	if ((unsigned char)r0)
	{
	unsigned char r1 = Workshop_QEnabled();
	if ((unsigned char)((unsigned char)auiArg3) != (unsigned char)r1)
	{
	Workshop_ContextData_ctor(&kLocalm38, pPlayer_2);
	Workshop_ToggleWorkshopMode(&kLocalm38, auiArg2);
	}
	}
	else
	{
	GameScript_LogFormError_TESForm(auiArg2, str_StartWorkshop_called_on_non_workshop_ref, auiArg0, (unsigned int)auiArg1, 1);
	}
}
}   // namespace ns_GameScript_mem_ObjectReference_StartWorkshop

// @f4 0x1414106f0
namespace ns_GameScript_mem_ObjectReference_StoreInWorkshop {
// src: PC_PDB_2019 0x1414106f0 (declaration types; members are read and written at byte offsets)

extern uint8_t str_StoreInWorkshop_called_with_a_form_that[];
extern uint8_t str_StoreInWorkshop_called_with_an_invalid_c[];
extern uint8_t str_StoreInWorkshop_called_with_a_none_Base[];
extern uint8_t str_StoreInWorkshop_called_on_non_workshop_r[];
bool Workshop_IsWorkshopActi(uint8_t*);
uint8_t* Workshop_GetRecipe_uint(uint32_t);
void Workshop_AddStoredItem(uint8_t*, uint8_t*, uint32_t);
void GameScript_LogFormError_TESForm(uint8_t*, uint8_t*, uint8_t*, uint32_t, int32_t);

void GameScript_mem_ObjectReference_StoreInWorkshop(uint64_t a0, uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4)
{
    uint64_t v0;
    uint64_t v1;
    bool r0;
    uint32_t t1;
    uint8_t* r2;
    r0 = Workshop_IsWorkshopActi((uint8_t*)a2);
    if (((uint8_t)r0 != (uint8_t)0x0)) {
        if ((a3 != (uint64_t)0)) {
            if ((a4 > 0)) {
                t1 = *(uint32_t*)((uint8_t*)(uint8_t*)a3 + 0x14);
                r2 = Workshop_GetRecipe_uint(t1);
                if (((uint64_t)r2 == (uint64_t)0)) {
                    GameScript_LogFormError_TESForm((uint8_t*)a2, str_StoreInWorkshop_called_with_a_form_that, (uint8_t*)a0, a1, 1);
                } else {
                    Workshop_AddStoredItem((uint8_t*)a2, (uint8_t*)a3, a4);
                }
            } else {
                GameScript_LogFormError_TESForm((uint8_t*)a2, str_StoreInWorkshop_called_with_an_invalid_c, (uint8_t*)a0, a1, 1);
            }
            v0 = a3;
        } else {
            GameScript_LogFormError_TESForm((uint8_t*)a2, str_StoreInWorkshop_called_with_a_none_Base, (uint8_t*)a0, a1, 1);
            v0 = (uint64_t)0;
        }
        v1 = v0;
    } else {
        GameScript_LogFormError_TESForm((uint8_t*)a2, str_StoreInWorkshop_called_on_non_workshop_r, (uint8_t*)a0, a1, 1);
        v1 = a3;
    }
}
}   // namespace ns_GameScript_mem_ObjectReference_StoreInWorkshop

// @f4 0x141410a30
namespace ns_GameScript_latentMem_ObjectReference_WaitForAnimationEvent {
struct BSFixedString;
struct AnimEvent;
struct AnimCallbackMgr;
struct IVirtualMachine;
struct TESForm;
struct TypeInfo;
struct Variable;

extern AnimCallbackMgr* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

BSFixedString* BSFixedString_ctor_2(BSFixedString* self, const BSFixedString& other) throw();
void BSFixedString_dtor(BSFixedString* self) throw();
bool GameScript_AnimCallbackMgr_AddLatent(AnimCallbackMgr* __restrict mgr, const AnimEvent& ev, IVirtualMachine* vm, uint32_t stackID) throw();
void GameScript_LogFormError_TESForm(const TESForm* form, const char* msg, IVirtualMachine* vm, uint32_t stackID, int32_t severity) throw();
uint32_t BSScript_TypeInfo_GetRawType(const TypeInfo* self) throw();
void BSScript_Variable_Cleanup(Variable* self) throw();

struct BSFixedString {
    const char* data;

    BSFixedString(const BSFixedString& other) throw() {
        BSFixedString_ctor_2(this, other);
    }
    ~BSFixedString() throw() {
        BSFixedString_dtor(this);
    }
};

struct AnimEvent {
    uint32_t formID;
    BSFixedString eventName;

    AnimEvent(uint32_t id, const BSFixedString& name) throw()
        : formID(id), eventName(name) {}
};

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t rawType;
    };

    TypeInfo(uint32_t t) throw() {
        raw = 0;
        rawType = t;
    }

    uint32_t GetRawType() const throw() {
        return BSScript_TypeInfo_GetRawType(this);
    }
};

struct Variable {
    TypeInfo type;
    uint64_t value;

    Variable(TypeInfo t) throw()
        : type(t), value(0) {}

    void SetBool(bool b) throw() {
        if (type.GetRawType() == 5) {
            value = b ? 1 : 0;
        }
    }

    void Cleanup() throw() {
        BSScript_Variable_Cleanup(this);
    }
};

struct TESForm {
    void** vtable;
    uint8_t pad8[0xc];
    uint32_t formID;

    void* Get3D() const {
        typedef void* (*Fn)(const TESForm*);
        return ((Fn)vtable[0x460 / 8])(this);
    }
};

struct IVirtualMachine {
    void** vtable;

    void ReturnFromLatent(uint32_t stackID, const Variable& val) {
        typedef void (*Fn)(IVirtualMachine*, uint32_t, const Variable&);
        ((Fn)vtable[0x188 / 8])(this, stackID, val);
    }
};

bool GameScript_latentMem_ObjectReference_WaitForAnimationEvent(IVirtualMachine* vm, uint32_t stackID, TESForm* obj, const BSFixedString& eventName) {
    bool added = GameScript_AnimCallbackMgr_AddLatent(BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr, AnimEvent(obj->formID, eventName), vm, stackID);
    if (!added) {
        if (!(!obj->Get3D())) {
            GameScript_LogFormError_TESForm(obj, "failed to register for animation callbacks. Returning immediately.", vm, stackID, 1);
        } else {
            GameScript_LogFormError_TESForm(obj, "currently does not have 3d and cannot register for animation callbacks. Returning immediately.", vm, stackID, 1);
        }

        Variable result(TypeInfo(5));
        result.SetBool(true);
        vm->ReturnFromLatent(stackID, result);
        result.Cleanup();
    }
    return true;
}
}   // namespace ns_GameScript_latentMem_ObjectReference_WaitForAnimationEvent

// @f4 0x141410b40
namespace ns_GameScript_latentMem_ObjectReference_WaitFor3DLoad {
struct Variable;

union TypeInfo
{
    uint64_t all;
    struct RawType
    {
        uint32_t rawType;
        uint32_t unk04;
    } fields;
};

struct LocalVariable
{
    TypeInfo type;
    uint64_t value;
};

struct Functor
{
    virtual void unk00(uint32_t flags);

    long refCount;
};

struct SmartRef
{
    Functor* object;
};

struct Form;

struct FormHandle
{
    Form* form;
    uintptr_t unk08;
};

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
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void* unk460();

    uint64_t unk08Slot;
    uint32_t flags;
    uint8_t unk14[0xA4];
    void* cell;
};

struct ScriptObject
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
    virtual void unk188(int value, LocalVariable* variable);
};

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_GameVM;

void* operator_new(size_t size);
bool TES_IsCellLoaded(void* tes, void* cell, bool flag);
Functor* GameScript_WaitFor3DFunctor_ctor(void* memory, Form* form, ScriptObject* script, int value);
uint32_t BSScript_TypeInfo_GetRawType(const TypeInfo* info);
bool GameVM_QueuePostRenderCall(void* gameVM, const SmartRef& ref);
void BSScript_Variable_Cleanup(Variable*);

bool GameScript_latentMem_ObjectReference_WaitFor3DLoad(ScriptObject* script, int value, FormHandle* handle)
{
    bool isOther = false;
    SmartRef ref;
    TypeInfo info;
    LocalVariable var;
    void* memory;
    Functor* functor;
    bool result;
    Functor* held;
    bool failed;
    uint8_t bit;

    if (handle->unk08 != 0ull)
        goto assignment;

    Form* form = handle->form;
    if (form == 0)
        goto assignment;

    if (form->unk460() == 0)
    {
        bit = (uint8_t)(form->flags >> 0xB);
        if ((bit & 1) != 0)
            goto assignment;

        if (!TES_IsCellLoaded(tes_2, form->cell, false))
            goto assignment;

        memory = operator_new(0ull + 0x28);
        functor = memory ? GameScript_WaitFor3DFunctor_ctor(memory, form, script, value) : 0;

        ref.object = functor;
        if (ref.object)
            _InterlockedIncrement(&ref.object->refCount);

        result = GameVM_QueuePostRenderCall(BSTSingletonSDMBase_pinstanceS_GameVM, ref);
        held = ref.object;
        failed = !result;

        if (held && _InterlockedDecrement(&held->refCount) == 0)
            held->unk00(1);

        if (failed != 0)
            goto assignment;
        goto epilogue;
    }
    else
    {
        isOther = true;
    }

assignment:
    info.all = 0ull;
    info.fields.rawType = 5;

    (&var.value)[0] = 0ull;
    (&var.type)[0] = info;

    if (BSScript_TypeInfo_GetRawType(&var.type) == 5)
        (&var.value)[0] = isOther ? 1 : 0ull;

    script->unk188(value, &var);
    BSScript_Variable_Cleanup((Variable*)&var);

epilogue:
    return true;
}
}   // namespace ns_GameScript_latentMem_ObjectReference_WaitFor3DLoad

// @f4 0x141410e20
namespace ns_GameScript_BindTESObjectREFRTypeToScript {
// src: STRING "ObjectReference" (the script object type name it passes); reasoned name. It forwards the type id 0x40 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindTESObjectREFRTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x40, "ObjectReference");
}
}   // namespace ns_GameScript_BindTESObjectREFRTypeToScript

// @f4 0x141416250
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetCurrentLocation_ObjectReference_GetCurrentLocation {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetCurrentLocation(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetCurrentLocation_ObjectReference_GetCurrentLocation(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetCurrentLocation(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetCurrentLocation_ObjectReference_GetCurrentLocation

// @f4 0x141416260
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetCurrentScene_ObjectReference_GetCurrentScene {
struct Object;
struct Operations
{
    void* preceding[92];
    void (*invoke)(Object*);
};
struct Object { Operations* operations; };

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetCurrentScene_ObjectReference_GetCurrentScene(void*, void*, Object* self)
{
    self->operations->invoke(self);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetCurrentScene_ObjectReference_GetCurrentScene

// @f4 0x141416280
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetEditorLocation_ObjectReference_GetEditorLocation {
struct Object;
struct Operations
{
    void* preceding[76];
    void (*invoke)(Object*);
};
struct Object { Operations* operations; };

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetEditorLocation_ObjectReference_GetEditorLocation(void*, void*, Object* self)
{
    self->operations->invoke(self);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetEditorLocation_ObjectReference_GetEditorLocation

// @f4 0x1414162a0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetEncounterZone_ObjectReference_GetEncounterZone {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetEncounterZone(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetEncounterZone_ObjectReference_GetEncounterZone(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetEncounterZone(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetEncounterZone_ObjectReference_GetEncounterZone

// @f4 0x1414162b0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetInventoryValue_ObjectReference_GetInventoryValue {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetInventoryValue(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetInventoryValue_ObjectReference_GetInventoryValue(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetInventoryValue(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetInventoryValue_ObjectReference_GetInventoryValue

// @f4 0x1414162c0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetItemHealthPercent_ObjectReference_GetIte {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetItemHealthPercent(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetItemHealthPercent_ObjectReference_GetIte(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetItemHealthPercent(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetItemHealthPercent_ObjectReference_GetIte

// @f4 0x1414162d0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetLinkedRef_ObjectReference_GetLinkedRef {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class TESObjectREFR
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

namespace GameScript {

// src: STRING "GetLinkedRef" (native function of the script class ObjectReference)
TESObjectREFR* mem_ObjectReference_GetLinkedRef(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, BGSKeyword* apKeyword)
{
    return apRef->GetLinkedRef(apKeyword);
}

}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetLinkedRef_ObjectReference_GetLinkedRef

// @f4 0x1414162f0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetParentCell_ObjectReference_GetParentCell {
struct Record
{
    unsigned char unknown[0xb8];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetParentCell_ObjectReference_GetParentCell(void*, void*, const Record* self)
{
    return self->value;
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetParentCell_ObjectReference_GetParentCell

// @f4 0x141416300
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetScale_ObjectReference_GetScale {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetScale(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetScale_ObjectReference_GetScale(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetScale(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetScale_ObjectReference_GetScale

// @f4 0x141416310
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetTriggerObjectCount_ObjectReference_GetTr {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetObjectsInZone(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetTriggerObjectCount_ObjectReference_GetTr(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetObjectsInZone(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetTriggerObjectCount_ObjectReference_GetTr

// @f4 0x141416320
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetVoiceType_ObjectReference_GetVoiceType {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetVoiceType(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetVoiceType_ObjectReference_GetVoiceType(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetVoiceType(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetVoiceType_ObjectReference_GetVoiceType

// @f4 0x141416330
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetWorldSpace_ObjectReference_GetWorldSpace {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESObjectREFR_GetWorldSpace(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetWorldSpace_ObjectReference_GetWorldSpace(void* apArg1, void* apArg2, void* apArg3)
{
    TESObjectREFR_GetWorldSpace(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_GetWorldSpace_ObjectReference_GetWorldSpace

// @f4 0x141416340
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_HasEffectKeyword_ObjectReference_HasEffectKeyword {
void TESObjectREFR_HasEffectKeyword(void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_HasEffectKeyword_ObjectReference_HasEffectKeyword(void*, void*, void* object, void* value)
{
    TESObjectREFR_HasEffectKeyword(object, value);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_HasEffectKeyword_ObjectReference_HasEffectKeyword

// @f4 0x141416360
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsCreated_ObjectReference_IsCreated {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESForm_IsCreated(void*, void*, void*);

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsCreated_ObjectReference_IsCreated(void* apArg1, void* apArg2, void* apArg3)
{
    TESForm_IsCreated(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsCreated_ObjectReference_IsCreated

// @f4 0x141416370
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDeleted_ObjectReference_IsDeleted {
struct Record
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDeleted_ObjectReference_IsDeleted(void*, void*, const Record* self)
{
    return (self->value & 0x20u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDeleted_ObjectReference_IsDeleted

// @f4 0x141416380
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDestroyed_ObjectReference_IsDestroyed {
struct Record
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDestroyed_ObjectReference_IsDestroyed(void*, void*, const Record* self)
{
    return (self->value & 0x800000u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDestroyed_ObjectReference_IsDestroyed

// @f4 0x141416390
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDisabled_ObjectReference_IsDisabled {
struct Record
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDisabled_ObjectReference_IsDisabled(void*, void*, const Record* self)
{
    return (self->value & 0x800u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsDisabled_ObjectReference_IsDisabled

// @f4 0x1414163a0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsIgnoringFriendlyHits_ObjectReference_IsIg {
struct Record
{
    unsigned char unknown[0x10];
    unsigned value;
};

unsigned char GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsIgnoringFriendlyHits_ObjectReference_IsIg(void*, void*, const Record* self)
{
    return (self->value & 0x100000u) != 0;
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_IsIgnoringFriendlyHits_ObjectReference_IsIg

// @f4 0x1414163b0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_MakeRadioReceiver_ObjectReference_MakeRadioReceiver {
namespace BSScript { class IVirtualMachine; }
class BGSSoundOutput;
class TESObjectREFR
{
public:
    void MakeReceiver(float afFrequency, float afVolume, BGSSoundOutput* apOutputModel, bool abActive, bool abNoStatic);
};

namespace GameScript {

// src: STRING "MakeRadioReceiver" (native function of the script class ObjectReference)
void mem_ObjectReference_MakeRadioReceiver(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, float afFrequency, float afVolume, BGSSoundOutput* apOutputModel, bool abActive, bool abNoStatic)
{
    apRef->MakeReceiver(afFrequency, afVolume, apOutputModel, abActive, abNoStatic);
}

}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_MakeRadioReceiver_ObjectReference_MakeRadioReceiver

// @f4 0x1414163e0
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_PauseAudio_ObjectReference_PauseAudio {
struct Object;
struct Operations
{
    void* preceding[99];
    void (*invoke)(Object*);
};
struct Object { Operations* operations; };

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_PauseAudio_ObjectReference_PauseAudio(void*, void*, Object* self)
{
    self->operations->invoke(self);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_PauseAudio_ObjectReference_PauseAudio

// @f4 0x141416400
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_ResumeAudio_ObjectReference_ResumeAudio {
struct Object;
struct Operations
{
    void* preceding[100];
    void (*invoke)(Object*);
};
struct Object { Operations* operations; };

void GameScript_BindTESObjectREFRToScript_mem_ObjectReference_ResumeAudio_ObjectReference_ResumeAudio(void*, void*, Object* self)
{
    self->operations->invoke(self);
}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_ResumeAudio_ObjectReference_ResumeAudio

// @f4 0x141416420
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_SetDestroyed_ObjectReference_SetDestroyed {
namespace BSScript { class IVirtualMachine; }
class TESForm
{
public:
    void SetDestroyed(bool abDestroyed);
};

class TESObjectREFR : public TESForm
{
};

namespace GameScript {

// src: STRING "SetDestroyed" (native function of the script class ObjectReference)
void mem_ObjectReference_SetDestroyed(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abDestroyed)
{
    apRef->SetDestroyed(abDestroyed);
}

}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_SetDestroyed_ObjectReference_SetDestroyed

// @f4 0x141416440
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_SetLinkedRef_ObjectReference_SetLinkedRef {
namespace BSScript { class IVirtualMachine; }
class BGSKeyword;
class TESObjectREFR
{
public:
    void SetLinkedRef(TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);
};

namespace GameScript {

// src: STRING "SetLinkedRef" (native function of the script class ObjectReference)
void mem_ObjectReference_SetLinkedRef(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword)
{
    apRef->SetLinkedRef(apLinkedRef, apKeyword);
}

}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_SetLinkedRef_ObjectReference_SetLinkedRef

// @f4 0x141416460
namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_SetNoFavorAllowed_ObjectReference_SetNoFavorAllowed {
namespace BSScript { class IVirtualMachine; }
enum { IN_GAME_FORM_NO_FAVOR_ALLOWED = 0x10 };

class TESForm
{
public:
    void SetInGameFormFlags(unsigned short ausFlags, bool abSet);
};

class TESObjectREFR : public TESForm
{
};

namespace GameScript {

// src: STRING "SetNoFavorAllowed" (native function of the script class ObjectReference)
void mem_ObjectReference_SetNoFavorAllowed(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, bool abNoFavor)
{
    apRef->SetInGameFormFlags(IN_GAME_FORM_NO_FAVOR_ALLOWED, abNoFavor);
}

}
}   // namespace ns_GameScript_BindTESObjectREFRToScript_mem_ObjectReference_SetNoFavorAllowed_ObjectReference_SetNoFavorAllowed

// @f4 0x141416480
namespace ns_GameScript_CleanupTESObjectREFRBindings {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// BSTDefaultScatterTable  // src: PDB 1.10.155
struct WaitingObjectsTable
{
    char pad00[0x20];
};

// GameScript::AnimCallbackMgr  // src: PDB 1.10.155
struct AnimCallbackMgr
{
    char pad00[0x18];
    WaitingObjectsTable kWaitingObjects; // 0x18  // src: PDB 1.10.155
};

extern AnimCallbackMgr* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

// BSTScatterTableBase::KillTable  // src: PDB 1.10.155
extern void BSTScatterTableBase_KillTable_AnimationCallbacks(WaitingObjectsTable* apTable, void (*apFunctor)(), bool abFlag);

// BSTScatterTableKernel::NoOpFunctor  // src: PDB 1.10.155
extern void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks();

struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// GameScript::CleanupTESObjectREFRBindings  // src: PDB 1.10.155
void GameScript_CleanupTESObjectREFRBindings(void* apVM)
{
    (void)apVM;
    AllocationTagScope scope(23);
    AnimCallbackMgr* mgr = BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
    if (mgr)
    {
        BSTScatterTableBase_KillTable_AnimationCallbacks(&mgr->kWaitingObjects, BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks, true);
        BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = 0;
    }
    etMemContextS = scope.saved;
}
}   // namespace ns_GameScript_CleanupTESObjectREFRBindings

// @f4 0x1414164f0
namespace ns_GameScript_ClearTESObjectREFRBindingData {
extern BSSpinLock kFadeStatusLock;
extern BSTArrayHeapAllocator kItemsFading;
extern uint32_t kItemsFading_iSize;

void BSSpinLock_Lock(BSSpinLock* lock, int flags);

void GameScript_ClearTESObjectREFRBindingData()
{
    BSSpinLock_Lock(&kFadeStatusLock, 0);

    if (kItemsFading.data != nullptr)
    {
        kItemsFading.Deallocate();
        kItemsFading_iSize = 0;
    }

    uint32_t count = kFadeStatusLock.lockCount;
    uint32_t next = count - 1;
    if (next == 0)
    {
        kFadeStatusLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&kFadeStatusLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&kFadeStatusLock.lockCount);
    }
}
}   // namespace ns_GameScript_ClearTESObjectREFRBindingData

// @f4 0x141416930
namespace ns_BGSTESObjectREFRBindings_lambda_452ccf4d_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSTESObjectREFRBindings_lambda_452ccf4d_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_452ccf4d_operator_call

// @f4 0x1414169b0
namespace ns_BGSTESObjectREFRBindings_lambda_1dbc605c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectREFRBindings_lambda_1dbc605c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_1dbc605c_operator_call

// @f4 0x141416a30
namespace ns_BGSTESObjectREFRBindings_lambda_02d69a04_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESObjectREFRBindings_lambda_02d69a04_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_02d69a04_operator_call

// @f4 0x141416aa0
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSTESObjectREFRBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSTESObjectREFRBindings(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings

// @f4 0x141416d10
namespace ns_BGSTESObjectREFRBindings_lambda_9e24cb7d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectREFRBindings_lambda_9e24cb7d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSTESObjectREFRBindings_lambda_9e24cb7d_operator_call

// @f4 0x141416d60
namespace ns_BGSTESObjectREFRBindings_lambda_9e24cb7d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectREFRBindings_lambda_9e24cb7d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSTESObjectREFRBindings_lambda_9e24cb7d_helper_func_cdecl

// @f4 0x141416de0
namespace ns_BGSTESObjectREFRBindings_lambda_270e5ef0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESObjectREFRBindings_lambda_270e5ef0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_270e5ef0_operator_call

// @f4 0x141416e00
namespace ns_BGSTESObjectREFRBindings_lambda_270e5ef0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSTESObjectREFRBindings_lambda_270e5ef0_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_270e5ef0_helper_func_cdecl

// @f4 0x141416e70
namespace ns_BGSTESObjectREFRBindings_lambda_b62b0ff5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectREFRBindings_lambda_b62b0ff5_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_b62b0ff5_operator_call

// @f4 0x141416ec0
namespace ns_BGSTESObjectREFRBindings_lambda_b62b0ff5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESObjectREFRBindings_lambda_b62b0ff5_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_b62b0ff5_helper_func_cdecl

// @f4 0x141417150
namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_Actor_BGSTESObjectREFRBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x41: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x41, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x41, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_Actor_BGSTESObjectREFRBindings(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings

// @f4 0x1414175b0
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSTESObjectREFRBindings {

struct RefCounted {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct Factory {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct Context {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, RefCounted** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, RefCounted** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, RefCounted** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual Factory* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeDesc* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeDesc* result, RefCounted** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSTESObjectREFRBindings(RefCounted** object, void* name, Factory* factory, Context* context);
TypeDesc* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, RefCounted** object);
int BSScript_Object_DecRef(RefCounted* object);
void BSScript_Object_dtor(RefCounted* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(RefCounted* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSTESObjectREFRBindings(void* name, Context* context)
{
    Variable result;
    if (name != 0) {
        RefCounted* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (context->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        RefCounted* found = 0;
        void* handle = context->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!context->slot_1f(handle, key, 0, &found, false)) {
            if (context->slot_17(&info->field_10, &found)) {
                if (found != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSTESObjectREFRBindings(&found, name, context->slot_33(), context);
            }
        }
        if (found != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_ObjectTypeInfo(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &found);
        }
        ReleaseObject(found);
    }
    return result;
}

}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSTESObjectREFRBindings

// @f4 0x141418750
namespace ns_BGSTESObjectREFRBindings_lambda_0b74b3ce_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t BGSTESObjectREFRBindings_lambda_0b74b3ce_operator_call(const FormTypeFilter* filter, TESForm* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_0b74b3ce_operator_call

// @f4 0x141418790
namespace ns_BGSTESObjectREFRBindings_lambda_61dbd2bb_operator_call {
struct EntryArray;
struct ArrayEntry;

uint32_t BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(EntryArray* array, const ArrayEntry& entry);

struct EntryDestination
{
    EntryArray* array;
};

struct AppendEntryVisitor
{
    EntryDestination* destination;

    int32_t BGSTESObjectREFRBindings_lambda_61dbd2bb_operator_call(const ArrayEntry& entry);
};

int32_t AppendEntryVisitor::BGSTESObjectREFRBindings_lambda_61dbd2bb_operator_call(const ArrayEntry& entry)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(destination->array, entry);
    return 1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_61dbd2bb_operator_call

// @f4 0x1414188a0
namespace ns_BGSTESObjectREFRBindings_lambda_3586aa96_operator_call {
char* ExtraDataList_GetOwner(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_3586aa96_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    char* result3 = ExtraDataList_GetOwner(value2);
    if (result3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((result3 + 0x1A));
        if (value4 == 0x2D) {
            char* value5 = *reinterpret_cast<char**>(value1);
            *reinterpret_cast<char**>(value5) = result3;
        }
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_3586aa96_operator_call

// @f4 0x1414188e0
namespace ns_BGSTESObjectREFRBindings_lambda_383d2147_operator_call {
// BGSTESObjectREFRBindings_lambda_383d2147_operator_call stores the pointer returned by ExtraDataList_GetOwnerAsRef into a slot
// reached through two levels of indirection from the first argument.
// The target's real name is not known; the placeholder is retained.

struct ResultSlot {
    void* value;            // +0x00
};

struct SlotHolder {
    ResultSlot* slot;       // +0x00
};

struct SlotRoot {
    SlotHolder* holder;     // +0x00
};

struct LookupSource {
    void* field0;           // +0x00
    void* field8;           // +0x08
    void* field10;          // +0x10
    void* query;            // +0x18
};

extern "C" void* ExtraDataList_GetOwnerAsRef(void* query);

void BGSTESObjectREFRBindings_lambda_383d2147_operator_call(SlotRoot* root, void* context, LookupSource* source)
{
    SlotHolder* holder = root->holder;
    void* result = ExtraDataList_GetOwnerAsRef(source->query);
    holder->slot->value = result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_383d2147_operator_call

// @f4 0x141418930
namespace ns_BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call {
struct ExtraDataList;
struct TESBoundObject;

// src: CommonLibF4 (BGSInventoryItem.h) + reasoned
struct InventoryStack
{
    void* vtable;                 // 00
    uint32_t refCount;            // 08
    uint32_t pad0C;               // 0C
    InventoryStack* spNextStack;  // 10
    ExtraDataList* spExtra;       // 18
};

// src: CommonLibF4 (BGSInventoryItem.h)
struct BGSInventoryItem
{
    TESBoundObject* object;     // 00
    InventoryStack* stackData;  // 08
};

// Captured state of the inventory scan
struct InventoryScanState
{
    uint16_t formID;            // 00
    char pad02[6];              // 02
    TESBoundObject*** pppBase;  // 08
};

extern void ExtraDataList_GetUniqueID(ExtraDataList* extra, uint16_t* uniqueID, uint32_t* value);
extern TESBoundObject* ExtraDataList_GetLevCreaOriginalBase(ExtraDataList* extra);

// src: reasoned - walks the item's stack chain for a matching unique ID and
// stores the level-creature original base in the captured result slot.
uint32_t BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call(InventoryScanState* scan, const BGSInventoryItem* item)
{
    uint16_t formID = scan->formID;
    TESBoundObject*** pppBase = scan->pppBase;
    InventoryStack* stack = item->stackData;
    uint32_t result = 1;

    do
    {
        if (stack == nullptr)
            break;
        ExtraDataList* extra = stack->spExtra;
        uint16_t uniqueID = 0;
        uint32_t value = 0;
        ExtraDataList_GetUniqueID(extra, &uniqueID, &value);
        result = 1;
        if (uniqueID == formID)
        {
            result = 0;
            **pppBase = ExtraDataList_GetLevCreaOriginalBase(stack->spExtra);
            if (**pppBase == nullptr)
                **pppBase = item->object;
        }
        stack = stack->spNextStack;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call

// @f4 0x1414189e0
namespace ns_BGSTESObjectREFRBindings_lambda_c071646b_operator_call {
char* ExtraDataList_GetOwner(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_c071646b_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    char* result3 = ExtraDataList_GetOwner(value2);
    if (result3 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>((result3 + 0x1A));
        if (value4 == 0xE) {
            char* value5 = *reinterpret_cast<char**>(value1);
            *reinterpret_cast<char**>(value5) = result3;
        }
    }
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_c071646b_operator_call

// @f4 0x141418ae0
namespace ns_BGSTESObjectREFRBindings_lambda_3df06eb0_operator_call {
uint8_t ExtraDataList_HasOwnerRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_3df06eb0_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    uint8_t result3 = ExtraDataList_HasOwnerRef(value2);
    char* value4 = *reinterpret_cast<char**>(value1);
    *reinterpret_cast<uint8_t*>(value4) = result3;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_3df06eb0_operator_call

// @f4 0x141418b30
namespace ns_BGSTESObjectREFRBindings_lambda_356215e0_operator_call {
// BGSTESObjectREFRBindings_lambda_356215e0_operator_call: walks a linked list of extra-data holders and stops at the
// first entry whose unique ID matches the captured one.

class ExtraDataList
{
public:
    void GetUniqueID(uint16_t& a_id, uint32_t& a_value) const;
};

struct ExtraDataNode
{
    uint8_t m_unk00[0x10];
    ExtraDataNode* m_pkNext;
    ExtraDataList* m_pkExtraData;
};

struct ExtraDataOwner
{
    uint8_t m_unk00[0x08];
    ExtraDataNode* m_pkHead;
};

struct ExtraDataFilter
{
    uint16_t m_id;
    uint16_t m_unk02;
    uint32_t m_unk04;
    void* m_pkOwner;
};

void BGSTESObjectREFRBindings_lambda_15176b79_operator_call(void* a_owner, ExtraDataOwner* a_list, ExtraDataNode* a_node);

int BGSTESObjectREFRBindings_lambda_356215e0_operator_call(const ExtraDataFilter* a_filter, ExtraDataOwner* a_list)
{
    uint16_t targetID = a_filter->m_id;
    void* owner = a_filter->m_pkOwner;
    ExtraDataNode* node = a_list->m_pkHead;
    int result = 1;

    do
    {
        if (!node)
            break;

        ExtraDataList* extraData = node->m_pkExtraData;
        uint16_t id = 0;
        uint32_t value = 0;
        extraData->GetUniqueID(id, value);

        result = 1;
        if (id == targetID)
        {
            result = 0;
            BGSTESObjectREFRBindings_lambda_15176b79_operator_call(owner, a_list, node);
        }

        node = node->m_pkNext;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_356215e0_operator_call

// @f4 0x141418bd0
namespace ns_BGSTESObjectREFRBindings_lambda_3bda610e_operator_call {
uint8_t ExtraDataList_HasQuestObjectAlias(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSTESObjectREFRBindings_lambda_3bda610e_operator_call(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>((arg2 + 0x18));
    uint8_t result3 = ExtraDataList_HasQuestObjectAlias(value2);
    char* value4 = *reinterpret_cast<char**>(value1);
    *reinterpret_cast<uint8_t*>(value4) = result3;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_3bda610e_operator_call

// @f4 0x141418c00
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSTESObjectREFRBindings {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSTESObjectREFRBindings(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSTESObjectREFRBindings

// @f4 0x141418cd0
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSTESObjectREFRBindings {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSTESObjectREFRBindings(Owner* owner, void* key, Container* container, RegistryEx* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSTESObjectREFRBindings

// @f4 0x141418da0
namespace ns_BSScript_Internal_BindCObject_Actor_BGSTESObjectREFRBindings {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSTESObjectREFRBindings(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSTESObjectREFRBindings

// @f4 0x141418e70
namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectREFRBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x2d, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESNPC_BGSTESObjectREFRBindings

// @f4 0x141418f40
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSTESObjectREFRBindings {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSTESObjectREFRBindings

// @f4 0x141419010
namespace ns_BSScript_Internal_BindCObject_BGSScene {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x7e, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSScene

// @f4 0x1414190e0
namespace ns_BSScript_Internal_BindCObject_BGSEncounterZone {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x6a, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSEncounterZone

// @f4 0x1414191b0
namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectREFRBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0xe, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESFaction_BGSTESObjectREFRBindings

// @f4 0x141419280
namespace ns_BSScript_Internal_BindCObject_TESKey {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x2f, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESKey

// @f4 0x141419350
namespace ns_BSScript_Internal_BindCObject_TESObjectCELL {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x3f, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectCELL

// @f4 0x141419420
namespace ns_BSScript_Internal_BindCObject_BGSVoiceType {
struct ScriptValue;

// Intrusively counted object (NiRefObject): deleted through its virtual destructor on the last release.
class RefObject
{
public:
    virtual ~RefObject();

    volatile long refCount;  // 0x08
};

// Holder of a counted object, with the identifying data at 0x10.
class DataObject : public RefObject
{
public:
    uint8_t identity[0x10];  // 0x10
};

// Record the binding reads its object from.
struct BindingSource
{
    void* unk00;
    DataObject* object;  // 0x08
};

// Lookup table the value is fetched from.
class ValueTable
{
public:
    virtual ~ValueTable();
    virtual bool IsValidIndex(uint32_t index, ScriptValue* value);
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual ScriptValue* GetDefault();
    virtual ScriptValue* GetValue(uint32_t kind, void* key);
};

struct ValueSink;

// Resolver that maps identity data to an index and owns the value sink.
class ValueResolver
{
public:
    virtual ~ValueResolver();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual bool FindIndex(void* identity, uint32_t* index);
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual ValueSink* GetSink();
};

// Binding from a source record to a value.
struct ValueBinding
{
    BindingSource* source;

    void BSScript_Internal_BindCObject_BGSVoiceType(void* key, ValueTable* table, ValueResolver* resolver);
};

void BSScript_ObjectBindPolicy_BindObject(ValueSink* sink, ValueBinding* binding, ScriptValue* value);

// Looks up the bound object's value and hands it to the resolver's sink when it is valid or the default.
void ValueBinding::BSScript_Internal_BindCObject_BGSVoiceType(void* key, ValueTable* table, ValueResolver* resolver)
{
    uint32_t index = 0;
    DataObject* object = 0;
    if (source->object)
    {
        object = source->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (resolver->FindIndex(object->identity, &index))
    {
        ScriptValue* value = table->GetValue(0x65, key);
        if (table->IsValidIndex(index, value) || value == table->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(resolver->GetSink(), this, value);
    }
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSVoiceType

// @f4 0x1414194f0
namespace ns_BSScript_Internal_BindCObject_TESWorldSpace {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x4a, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESWorldSpace

// @f4 0x1414195e0
namespace ns_BGSTESObjectREFRBindings_lambda_cc1291a8_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
} // namespace BSContainer

class TESActorBase;

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& ausUniqueID, unsigned int& auiContainerID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

// src: PC_PDB_2019 (BGSInventoryItem::Stack)
class InventoryStack
{
public:
    void* pVTable;
    unsigned int uiRefCount;
    InventoryStack* pNextStack;
    ExtraDataList* pExtra;
};

// Finds the original leveled base of the stack with a given unique ID.  src: reasoned (lambda in BGSTESObjectREFRBindings.cpp)
struct FindStackLevBaseFunctor
{
    BSContainer::ForEachResult BGSTESObjectREFRBindings_lambda_cc1291a8_operator_call(const InventoryStack& arStack) const;

    unsigned short usUniqueID;
    TESForm*** pppBase;
    TESForm** ppItemObject;
};

// src: PC_PDB_2019 0x1414195e0
BSContainer::ForEachResult FindStackLevBaseFunctor::BGSTESObjectREFRBindings_lambda_cc1291a8_operator_call(const InventoryStack& arStack) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    unsigned short usitemID = 0;
    unsigned int uicontainerID = 0;
    arStack.pExtra->GetUniqueID(usitemID, uicontainerID);
    if (usitemID == usUniqueID)
    {
        TESForm** ppItem = ppItemObject;
        TESForm*** ppBase = pppBase;
        **ppBase = reinterpret_cast<TESForm*>(arStack.pExtra->GetLevCreaOriginalBase());
        if (!**ppBase)
            **ppBase = *ppItem;
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_cc1291a8_operator_call

// @f4 0x141419690
namespace ns_BGSTESObjectREFRBindings_lambda_a840b857_operator_call {
struct Source {
    uint16_t unk00;
    uint8_t unk02[6];
    void* unk08;
    void* unk10;
};

struct Context {
    uint8_t unk00[0x18];
    void* unk18;
};

void ExtraDataList_GetUniqueID(void* obj, uint16_t* outWord, uint32_t* outDword);
void BGSTESObjectREFRBindings_lambda_15176b79_operator_call(void* a, void* b, void* c);

int BGSTESObjectREFRBindings_lambda_a840b857_operator_call(Source* source, Context* context)
{
    uint16_t word = 0;
    uint32_t dword = 0;
    int result = 1;
    ExtraDataList_GetUniqueID(context->unk18, &word, &dword);

    if (word == source->unk00)
    {
        BGSTESObjectREFRBindings_lambda_15176b79_operator_call(source->unk08, source->unk10, context);
        result = 0;
    }
    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_a840b857_operator_call

// @f4 0x141419960
namespace ns_BGSTESObjectREFRBindings_lambda_e3ea3abe_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t BGSTESObjectREFRBindings_lambda_e3ea3abe_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_e3ea3abe_operator_call

// @f4 0x1414199c0
namespace ns_BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call {
struct Form {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct ValueSlot {
    Form** target;
};

struct ResultRef {
    ValueSlot* slot;
};

struct SearchContext {
    uint16_t key;
    uint16_t unk02;
    uint32_t unk04;
    ResultRef* result;
};

struct ListNode {
    uint64_t unk00;
    uint64_t unk08;
    ListNode* next;
    void* object;
};

struct ListOwner {
    uint64_t unk00;
    ListNode* head;
};

void ExtraDataList_GetUniqueID(void* object, uint16_t* keyOut, uint32_t* flagsOut);
Form* ExtraDataList_GetOwner(void* object);

static inline void queryOutputs(void* object, uint16_t* keyOut, uint32_t* flagsOut)
{
    *keyOut = 0;
    *flagsOut = 0;
    ExtraDataList_GetUniqueID(object, keyOut, flagsOut);
}

int BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call(SearchContext* context, ListOwner* owner)
{
    const uint16_t key = context->key;
    ResultRef* result = context->result;
    ListNode* node = owner->head;
    int matched = 1;

    while (node != 0)
    {
        uint16_t keyOut;
        uint32_t flagsOut;
        queryOutputs(node->object, &keyOut, &flagsOut);
        matched = 1;
        if (keyOut == key)
        {
            ValueSlot* slot = result->slot;
            matched = 0;
            Form* form = ExtraDataList_GetOwner(node->object);
            if (form != 0 && form->formType == 0x2d)
                *slot->target = form;
        }
        node = node->next;
        if (matched == 1)
            continue;
        break;
    }
    return matched;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call

// @f4 0x141419a80
namespace ns_BGSTESObjectREFRBindings_lambda_ca0d0b9c_operator_call {
__int64 ExtraDataList_GetOwnerAsRef(__int64);
void ExtraDataList_GetUniqueID(__int64, __int64, __int64);

int BGSTESObjectREFRBindings_lambda_ca0d0b9c_operator_call(__int64 a0, __int64 a1)
{
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    unsigned short v_lh0;
    int v_lh1;
    __int64 v1028;
    __int64 v1029;
    __int64 v1034;
    __int64 v1043;
    unsigned int v1044;
    v1007 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a0))));
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    v1010 = (unsigned int)((int)1);
    v1011 = (unsigned int)((unsigned int)0);
    LocalL:;
    if (v1009 != (__int64)0) {
        v1012 = (__int64)(*(__int64*)((char*)(v1009) + 24));
        v1013 = (__int64)((__int64)&v_lh1);
        v1014 = (__int64)((__int64)&v_lh0);
        v_lh0 = (unsigned short)((unsigned short)(v1011));
        v_lh1 = (int)(v1011);
        ExtraDataList_GetUniqueID((__int64)(v1012), (__int64)(v1014), (__int64)(v1013));
        v1010 = (unsigned int)((int)1);
        if (v_lh0 == (unsigned short)(v1007)) {
            v1028 = (__int64)(*(__int64*)((char*)(v1009) + 24));
            v1029 = (__int64)(*(__int64*)((char*)(v1008)));
            v1010 = (unsigned int)(v1011);
            v1034 = (__int64)ExtraDataList_GetOwnerAsRef((__int64)(v1028));
            v1043 = (__int64)(*(__int64*)((char*)(v1029)));
            *(__int64*)((char*)(v1043)) = (__int64)(v1034);
        }
        v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
        if (v1010 == (unsigned int)1) goto LocalL;
    }
    v1044 = (unsigned int)(v1010);
    return (int)((int)(v1044));
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_ca0d0b9c_operator_call

// @f4 0x141419ba0
namespace ns_BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call {
struct Form
{
	char pad[0x1a];
	uint8_t type;           // 0x1a
};

struct Item
{
	char pad[0x18];
};

struct Node
{
	char pad00[0x10];
	Node* next;   // 0x10
	void* item;             // 0x18
};

struct List
{
	char pad00[8];
	Node* head;   // 0x08
};

struct Slot
{
	Form* form;
};

struct Capture
{
	uint16_t id;            // 0x00
	Slot*** out;  // 0x08

	int BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call(List* list);
};

void ExtraDataList_GetUniqueID(void* item, uint16_t* id, uint32_t* extra);
Form* ExtraDataList_GetOwner(void* item);

int Capture::BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call(List* list)
{
	uint16_t wanted = id;
	Slot*** target = out;
	Node* node = list->head;
	int result = 1;
	do {
		if (!node)
			break;
		void* item = node->item;
		uint16_t found = 0;
		uint32_t extra = 0;
		ExtraDataList_GetUniqueID(item, &found, &extra);
		result = 1;
		if (found == wanted) {
			Slot** slot = *target;
			result = 0;
			Form* form = ExtraDataList_GetOwner(node->item);
			if (form && form->type == 0xe)
				(*slot)->form = form;
		}
		node = node->next;
	} while (result == 1);
	return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call

// @f4 0x141419c60
namespace ns_BGSTESObjectREFRBindings_lambda_4856fa62_operator_call {
struct Node;

struct Holder {
    uint8_t* value;
};

struct Spec {
    uint16_t targetId;
    uint16_t unk02;
    uint32_t unk04;
    Holder** holderSlot;
};

struct Context {
    void* unk00;
    Node* head;
};

struct Node {
    void* unk00;
    void* unk08;
    Node* next;
    void* object;
};
void ExtraDataList_GetUniqueID(void*,uint16_t*,uint32_t*);
int ExtraDataList_HasOwnerRef(void* object);

int BGSTESObjectREFRBindings_lambda_4856fa62_operator_call(Spec* spec, Context* context)
{
    uint16_t targetId = spec->targetId;
    Holder** holderSlot = spec->holderSlot;
    Node* node = context->head;
    int status = 1;

    while (node != 0) {
        void* object = node->object;
        uint16_t foundId = 0;
        uint32_t foundData = 0;
        ExtraDataList_GetUniqueID(object, &foundId, &foundData);
        status = 1;
        if (foundId == targetId) {
            Holder* holder = *holderSlot;
            status = 0;
            *holder->value = ExtraDataList_HasOwnerRef(node->object);
        }
        node = node->next;
        if (status == 1)
            continue;
        break;
    }

    return status;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_4856fa62_operator_call

// @f4 0x141419d80
namespace ns_BGSTESObjectREFRBindings_lambda_4843f1a1_operator_call {
struct ExtraDataList;
struct ItemForm;
struct InventoryStack {
    void* dispatch;
    uint32_t references;
    InventoryStack* next;
    ExtraDataList* extraData;
};

struct InventoryEntry {
    ItemForm* item;
    InventoryStack* firstStack;
};

struct StackResult {
    bool* isOwned;

    void Set(bool value) { *isOwned = value; }
};

void ExtraDataList_GetUniqueID(ExtraDataList* list, uint16_t* uniqueId, uint32_t* baseId);
bool ExtraDataList_HasQuestObjectAlias(ExtraDataList* list);

struct StackVisitor {
    uint16_t wantedId;
    StackResult** result;

    uint32_t BGSTESObjectREFRBindings_lambda_4843f1a1_operator_call(const InventoryEntry* entry) const;
};

uint32_t StackVisitor::BGSTESObjectREFRBindings_lambda_4843f1a1_operator_call(const InventoryEntry* entry) const
{
    const uint16_t id = wantedId;
    StackResult** output = result;
    uint32_t status = 1;
    for (InventoryStack* stack = entry->firstStack; status == 1 && stack; stack = stack->next) {
        uint16_t uniqueId = 0;
        uint32_t baseId = 0;
        ExtraDataList_GetUniqueID(stack->extraData, &uniqueId, &baseId);
        status = 1;
        if (uniqueId == id) {
            StackResult* destination = *output;
            status = 0;
            destination->Set(ExtraDataList_HasQuestObjectAlias(stack->extraData));
        }
    }
    return status;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_4843f1a1_operator_call

// @f4 0x141419e10
namespace ns_BSScript_Internal_BindCObject_BGSLocationRefType {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(5, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocationRefType

// @f4 0x141419f00
namespace ns_BGSTESObjectREFRBindings_lambda_14b10196_operator_call {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;
};

struct ExtraDataList;

struct TESObjectREFRBindingCapture
{
    uint16_t containerID;
    uint8_t pad02[6];
    TESForm*** output;
};

struct TESObjectREFRBindingEntry
{
    uint8_t pad00[0x18];
    ExtraDataList* extraData;
};

extern "C" void ExtraDataList_GetUniqueID(ExtraDataList* extraData, uint16_t* uicontainerID, uint32_t* usitemID);
extern "C" TESForm* ExtraDataList_GetOwner(ExtraDataList* extraData);

// src: PC_PDB_2019 0x141419f00
int BGSTESObjectREFRBindings_lambda_14b10196_operator_call(TESObjectREFRBindingCapture* aStack, TESObjectREFRBindingEntry* obj)
{
    uint16_t uicontainerID = 0;
    uint32_t usitemID = 0;
    ExtraDataList_GetUniqueID(obj->extraData, &uicontainerID, &usitemID);
    int result = 1;
    if (uicontainerID == aStack->containerID)
    {
        TESForm*** holder = *(TESForm****)aStack->output;
        TESForm* owner = ExtraDataList_GetOwner(obj->extraData);
        TESForm* checkedOwner = owner;
        if (checkedOwner != nullptr && checkedOwner->formType == 0x2d)
        {
            TESForm** target = *holder;
            *target = checkedOwner;
        }
        result = 0;
    }
    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_14b10196_operator_call

// @f4 0x141419fb0
namespace ns_BGSTESObjectREFRBindings_lambda_5dee284a_operator_call {
void ExtraDataList_GetUniqueID(__int64, __int64, __int64);
__int64 ExtraDataList_GetOwnerAsRef(__int64);

int BGSTESObjectREFRBindings_lambda_5dee284a_operator_call(__int64 a0, __int64 a1)
{
    unsigned int result;
    unsigned int zero;
    unsigned short usitemID;
    unsigned int uicontainerID;

    result = 1;
    zero = 0;
    usitemID = (unsigned short)zero;
    uicontainerID = zero;
    ExtraDataList_GetUniqueID(*(__int64*)((uint8_t*)a1 + 0x18), (__int64)&usitemID, (__int64)&uicontainerID);
    result = 1;
    if (usitemID == *(unsigned short*)((uint8_t*)a0))
    {
        void** holder = *(void***)((uint8_t*)a0 + 8);
        void** inner = (void**)*holder;
        __int64 value = ExtraDataList_GetOwnerAsRef(*(__int64*)((uint8_t*)a1 + 0x18));
        *(__int64*)*inner = value;
        result = zero;
    }
    return (int)result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_5dee284a_operator_call

// @f4 0x14141a060
namespace ns_BGSTESObjectREFRBindings_lambda_0ec14f25_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
} // namespace BSContainer

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    void* pVTable;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& ausUniqueID, unsigned int& auiContainerID) const;
    TESForm* GetOwner() const;
};

// src: PC_PDB_2019 (BGSInventoryItem::Stack)
class InventoryStack
{
public:
    void* pVTable;
    unsigned int uiRefCount;
    InventoryStack* pNextStack;
    ExtraDataList* pExtra;
};

// Finds the faction owner of the stack with a given unique ID.  src: reasoned (lambda in BGSTESObjectREFRBindings.cpp)
struct FindStackFactionOwnerFunctor
{
    BSContainer::ForEachResult BGSTESObjectREFRBindings_lambda_0ec14f25_operator_call(const InventoryStack& arStack) const;

    unsigned short usUniqueID;
    TESForm**** ppppOwner;
};

// src: PC_PDB_2019 0x14141a060
BSContainer::ForEachResult FindStackFactionOwnerFunctor::BGSTESObjectREFRBindings_lambda_0ec14f25_operator_call(const InventoryStack& arStack) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    unsigned short usitemID = 0;
    unsigned int uicontainerID = 0;
    arStack.pExtra->GetUniqueID(usitemID, uicontainerID);
    if (usitemID == usUniqueID)
    {
        TESForm*** pppOwner = *ppppOwner;
        TESForm* pOwner = arStack.pExtra->GetOwner();
        if (pOwner && pOwner->cFormType == 0xe)
            **pppOwner = pOwner;
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_0ec14f25_operator_call

// @f4 0x14141a110
namespace ns_BGSTESObjectREFRBindings_lambda_d2c58d7f_operator_call {
struct Item
{
    char pad00[0x18];
    void* data;                 // 0x18
};

struct LocalVisitor
{
    uint16_t id;                // 0x00
    bool*** result;             // 0x08
};

void ExtraDataList_GetUniqueID(void* data, uint16_t* id, uint32_t* extra);
bool ExtraDataList_HasOwnerRef(void* data);

// Visitor: when the item's id matches, stores ExtraDataList_HasOwnerRef for it through the result pointer and stops (0);
// otherwise continues (1).
int BGSTESObjectREFRBindings_lambda_d2c58d7f_operator_call(LocalVisitor* visitor, Item* item)
{
    int result = 1;
    uint16_t id = 0;
    uint32_t extra = 0;
    ExtraDataList_GetUniqueID(item->data, &id, &extra);
    if (id == visitor->id)
    {
        bool** out = *visitor->result;
        **out = ExtraDataList_HasOwnerRef(item->data);
        result = 0;
    }
    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_d2c58d7f_operator_call

// @f4 0x14141a1c0
namespace ns_BGSTESObjectREFRBindings_lambda_c22c3fca_operator_call {
struct Item
{
    char pad00[0x18];
    void* data;                 // 0x18
};

struct LocalVisitor
{
    uint16_t id;                // 0x00
    bool*** result;             // 0x08
};

void ExtraDataList_GetUniqueID(void* data, uint16_t* id, uint32_t* extra);
bool ExtraDataList_HasQuestObjectAlias(void* data);

// Visitor: when the item's id matches, stores ExtraDataList_HasQuestObjectAlias for it through the result pointer and stops (0);
// otherwise continues (1).
int BGSTESObjectREFRBindings_lambda_c22c3fca_operator_call(LocalVisitor* visitor, Item* item)
{
    int result = 1;
    uint16_t id = 0;
    uint32_t extra = 0;
    ExtraDataList_GetUniqueID(item->data, &id, &extra);
    if (id == visitor->id)
    {
        bool** out = *visitor->result;
        **out = ExtraDataList_HasQuestObjectAlias(item->data);
        result = 0;
    }
    return result;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_c22c3fca_operator_call

// @f4 0x14141a550
namespace ns_std_Func_impl_ctor_BGSTESObjectREFRBindings {
// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char std_Func_impl_vftable_lambda_d82ec403[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl::FuncImpl(const Lambda& callee)
    : m_pVTable(std_Func_impl_vftable_lambda_d82ec403), m_callee(callee)
{
}
}   // namespace ns_std_Func_impl_ctor_BGSTESObjectREFRBindings

// @f4 0x14141a840
namespace ns_std_Callable_base_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings {
void BSFixedString_ctor_2(void*);
void* std_Callable_base_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_std_Callable_base_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings

// @f4 0x14141a870
namespace ns_std_Callable_obj_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings {
void BSFixedString_ctor_2(void*);
void* std_Callable_obj_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_std_Callable_obj_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings

// @f4 0x14141a8a0
namespace ns_std_Func_impl_ctor_BGSTESObjectREFRBindings_2 {
// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char std_Func_impl_vftable_lambda_d82ec403[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl::FuncImpl(const Lambda& callee)
    : m_pVTable(std_Func_impl_vftable_lambda_d82ec403), m_callee(callee)
{
}
}   // namespace ns_std_Func_impl_ctor_BGSTESObjectREFRBindings_2

// @f4 0x14141ace0
namespace ns_BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_d82ec403 {
void BSCore_CreateThreadScrapFunction_lambda_d82ec403(void* apThis);

void* BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_d82ec403(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_d82ec403(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_d82ec403

// @f4 0x14141ade0
namespace ns_std_Func_impl_ctor_BGSTESObjectREFRBindings_3 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// The _Func_impl vtable.  src: RTTI (_Func_impl lambda_d82ec403d6fa397ed31c217cc4b28817)
extern "C" char std_Func_impl_vftable_lambda_d82ec403[];

// The engine's interned string.  src: RTTI (BSFixedString)
class BSFixedString {
public:
    void* m_pData;   // +0x00
    BSFixedString(const BSFixedString& other);
};

// The captured callable.  src: RTTI (_Callable_obj lambda_d82ec403d6fa397ed31c217cc4b28817)
struct Lambda {
    BSFixedString m_name;   // +0x00
    void* m_pList;          // +0x08
};

// The std::function implementation.  src: RTTI (_Func_impl)
struct FuncImpl {
    void* m_pVTable;   // +0x00
    Lambda m_callee;   // +0x08
    FuncImpl(const Lambda& callee);
};

// Copies the captured callable into the std::function.  src: reasoned name
FuncImpl::FuncImpl(const Lambda& callee)
    : m_pVTable(std_Func_impl_vftable_lambda_d82ec403), m_callee(callee)
{
}
}   // namespace ns_std_Func_impl_ctor_BGSTESObjectREFRBindings_3

// @f4 0x14141ae50
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_2836ae45 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_2836ae45(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_2836ae45(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_2836ae45

// @f4 0x14141af60
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_ad0c2d3e {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_ad0c2d3e(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_ad0c2d3e(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_ad0c2d3e

// @f4 0x14141b070
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_454aa4e7 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_454aa4e7(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_454aa4e7(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_454aa4e7

// @f4 0x14141b180
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_95c29fd7 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_95c29fd7(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_95c29fd7(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_95c29fd7

// @f4 0x14141b290
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_cb557151 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_cb557151(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_cb557151(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_cb557151

// @f4 0x14141b3a0
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_08aeb2b6 {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_08aeb2b6(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_08aeb2b6(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_08aeb2b6

// @f4 0x14141b4b0
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_c385c76f {
// GameScript::(anonymous namespace)::WriteStackWrapper: two flags, then the wrapped stack writer.  src: RTTI
struct WriteStackWrapperData {
    void* data[4];
};
struct LocalWriteStackWrapper {
    const void* const* vtable;
    bool first;
    bool second;
    WriteStackWrapperData writer;
};

// vtable of GameScript::(anonymous namespace)::WriteStackWrapper (src: RTTI)
extern const void* const GameScript_WriteStackWrapper_vftable[];
// constructor of the wrapped writer
void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_c385c76f(WriteStackWrapperData* writer, void* stack);

// src: RTTI (??_7WriteStackWrapper@?A0x98048b72@GameScript@@6B@): one of its per-unit constructor copies
LocalWriteStackWrapper* ConstructWriteStackWrapper(LocalWriteStackWrapper* wrapper, void* stack, bool first, bool second)
{
    wrapper->first = true;
    wrapper->second = false;
    wrapper->vtable = GameScript_WriteStackWrapper_vftable;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_c385c76f(&wrapper->writer, stack);
    wrapper->first = first;
    wrapper->second = second;
    return wrapper;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_c385c76f

// @f4 0x14141b500
namespace ns_std_function_void_cdecl_ExtraDataList_ctor_lambda_cb557151 {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* a, void* b);
extern void* MemoryManager_GetThreadScrapHeap(void* a);
extern void* ScrapHeap_Allocate(void* a, uint32_t b, uint32_t c);
extern char std_Func_impl_vftable_lambda_cb557151;
}

struct ExtraDataList;

// The heap-allocated callable stored inside a std::function.
struct CallbackImpl {
    void* vtable;
    void* first;
    void* second;
    void* allocator;
};

struct CallbackOwner {
    uint64_t reserved[3];
    CallbackImpl* callback;
};

struct LambdaCapture {
    void* first;
    void* second;
};

// Installs an ExtraDataList callback into its owner. // src: RTTI (lambda std::function impl vtable)
extern "C" CallbackOwner* InstallExtraDataListCallback(CallbackOwner* self, void* arg2, void* arg3,
                                        const LambdaCapture* capture)
{
    uint32_t f = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* allocator = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    CallbackImpl* impl = (CallbackImpl*)ScrapHeap_Allocate(allocator, sizeof(CallbackImpl),
                                                      sizeof(CallbackImpl) - 3 * sizeof(void*));
    if (impl) {
        impl->vtable = &std_Func_impl_vftable_lambda_cb557151;
        impl->first = capture->first;
        impl->second = capture->second;
        self->callback = (CallbackImpl*)&f; self->callback = impl;
    } else {
        self->callback = (CallbackImpl*)&f; self->callback = 0;
    }
    return self;
}
}   // namespace ns_std_function_void_cdecl_ExtraDataList_ctor_lambda_cb557151

// @f4 0x14141b5a0
namespace ns_std_Callable_base_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings_2 {
void BSFixedString_ctor_2(void*);
void* std_Callable_base_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings_2(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_std_Callable_base_lambda_d82ec403_0_ctor_BGSTESObjectREFRBindings_2

// @f4 0x14141b5d0
namespace ns_GameScript_WriteStackWrapper_ctor_lambda_d82ec403 {
// Vtable data of the stack-write functor wrapper.
extern const unsigned char GameScript_WriteStackWrapper_vftable[];

// Copies the callable into the thread-scrap function's storage.
extern "C" void BSCore_CreateThreadScrapFunction_lambda_d82ec403(void* pFunctorStorage, const void* pFunctor);

namespace BGSInventoryItem
{
    // src: PDB 1.10.155
    struct StackDataWriteFunctor
    {
        void* __vftable;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };
}

// src: PDB 1.10.155 (msvc::function<void (ExtraDataList &)>)
struct BSTThreadScrapFunction
{
    void* pCallable;
    void* pImpl;
};

// src: PDB 1.10.155
struct GameScript__WriteStackWrapper : BGSInventoryItem::StackDataWriteFunctor
{
    BSTThreadScrapFunction ScrapFunctor;

    GameScript__WriteStackWrapper* GameScript_WriteStackWrapper_ctor(const void* aFunctor, bool abSplitStack, bool abTransferEquipped);
};

// GameScript::`anonymous namespace'::WriteStackWrapper::WriteStackWrapper<<lambda_c02cdffee8e177b1ec51843ca9a2d93c> >
// src: PDB 1.10.155
GameScript__WriteStackWrapper* GameScript__WriteStackWrapper::GameScript_WriteStackWrapper_ctor(
    const void* aFunctor, bool abSplitStack, bool abTransferEquipped)
{
    bShouldSplitStacks = true;
    bTransferEquippedToSplitStack = false;
    __vftable = (void*)GameScript_WriteStackWrapper_vftable;
    BSCore_CreateThreadScrapFunction_lambda_d82ec403(&ScrapFunctor, aFunctor);
    bShouldSplitStacks = abSplitStack;
    bTransferEquippedToSplitStack = abTransferEquipped;
    return this;
}
}   // namespace ns_GameScript_WriteStackWrapper_ctor_lambda_d82ec403

// @f4 0x14141b710
namespace ns_BSScript_ArrayWrapper_TESObjectREFR_ctor_BSScrapArrayAllocator {
struct Handle {
    union {
        void* value;
        uint32_t id;
    };
    Handle() : value(0) {}
};

struct HandlePair {
    Handle first;
    void* second;
    HandlePair(void* source, void* context);
};

void BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(HandlePair* pair, void* source, void* context);

// src: reasoned name (zero-initialises the pair, then fills it from the source)
HandlePair::HandlePair(void* source, void* context) {
    first.id = 0;
    second = 0;
    BSScript_ArrayWrapper_TESObjectREFR_ReplaceArray_BSScrapArrayAllocator(this, source, context);
}
}   // namespace ns_BSScript_ArrayWrapper_TESObjectREFR_ctor_BSScrapArrayAllocator

// @f4 0x14141ba60
namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void** data;
    uint32_t capacity;
};

struct BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent_Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer to the scrap-allocated array; returns the new index.
uint32_t BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent(BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent_Array* array, void* value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** slot = array->allocator.data + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_Add_BGSComponent

// @f4 0x14141bac0
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_Add_TESBoundObject {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_TESForm_BSScrapArrayAllocator_Add_TESBoundObject(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_Add_TESBoundObject

// @f4 0x14141bb20
namespace ns_BSTArray_Add_BGSTESObjectREFRBindings {

struct SharedVal
{
    uint32_t value;
};

class FormValueArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

uint32_t BSTArray_Add_BGSTypedFormValuePair(FormValueArray* array, void* form, SharedVal value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t result = array->AddUninitialized(functor, array->capacity, 0x10);
    if (result != 0xFFFFFFFF)
    {
        void* dst = (uint8_t*)array->data + (((uint64_t)result) << 4);
        uint32_t field = value.value;
        if (dst != 0)
        {
            *(void**)dst = form;
            *(uint32_t*)((uint8_t*)dst + 8) = field;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_BGSTESObjectREFRBindings

// @f4 0x14141bb90
namespace ns_AddUnique_TESBoundObject_BSScrapArrayAllocator {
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

uint32_t AddUnique_TESBoundObject_BSScrapArrayAllocator(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace ns_AddUnique_TESBoundObject_BSScrapArrayAllocator

// @f4 0x14141c4d0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4ccff2b4 {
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

uint32_t BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4ccff2b4(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4ccff2b4

// @f4 0x14141c540
namespace ns_BGSInventoryList_ForEach_lambda_4ccff2b4 {
extern "C" {
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4ccff2b4(void* entries, void* entry);
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
}

// Owner of a tracked entry list, together with the lock guarding that list.
struct EntryOwner {
    char header[0x58];
    char entries[0x20];
    BSSpinLock lock;
};

// Keeps the lock pointer for one protected operation.
struct LockScope {
    BSSpinLock* lock;

    void Lock() { BSReadWriteLock_LockForRead(lock); }
    void Unlock() {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void BGSInventoryList_ForEach_lambda_4ccff2b4(EntryOwner* owner, void* entry) {
    LockScope scope;
    scope.lock = &owner->lock;
    scope.Lock();
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4ccff2b4(&owner->entries, entry);
    scope.Unlock();
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_4ccff2b4

// @f4 0x14141c590
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e8bbcd97 {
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

uint32_t BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e8bbcd97(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e8bbcd97

// @f4 0x14141c600
namespace ns_BGSInventoryList_ForEach_lambda_e8bbcd97 {
class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForRead();  // lock for read
    void BSReadWriteLock_UnlockRead();  // unlock read

    uint32_t writerThread;  // 00
    uint32_t lockCount;     // 04
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

class EntryVisitor;

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e8bbcd97(EntryVisitor& visitor);
};

struct EntryOwner
{
    uint8_t unk00[0x58];
    EntryArray entries;    // 58
    uint8_t unk70[0x8];
    BSReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e8bbcd97(EntryVisitor& visitor);
};

// Visits every entry while holding the read lock.
void EntryOwner::BGSInventoryList_ForEach_lambda_e8bbcd97(EntryVisitor& visitor)
{
    ReadLockScope scope = { &lock };
    scope.lock->BSReadWriteLock_LockForRead();
    entries.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e8bbcd97(visitor);
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e8bbcd97

// @f4 0x14141c650
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c {
class Actor;
class TESBoundObject;

// src: callee symbols
class ExtraDataList {
public:
    Actor* GetOwnerAsRef() const;
    void GetUniqueID(uint16_t& uniqueID, uint32_t& ownerFormID) const;
};

// src: reasoned inventory stack layout
struct InventoryStack {
    virtual ~InventoryStack();

    uint32_t refCount;
    InventoryStack* next;
    ExtraDataList* extraData;
};

// src: reasoned owner search output layout
struct StackOwnerResult {
    Actor** owner;
};

enum VisitResult {
    Stop,
    Continue
};

// src: reasoned owner search layout
struct StackOwnerSearch {
    uint16_t uniqueID;
    StackOwnerResult** result;

    VisitResult operator()(const InventoryStack& stack) const
    {
        uint16_t stackID = 0;
        uint32_t ownerFormID = 0;
        stack.extraData->GetUniqueID(stackID, ownerFormID);
        VisitResult flow = Continue;
        if (stackID == uniqueID) {
            StackOwnerResult* target = *result;
            flow = Stop;
            *target->owner = stack.extraData->GetOwnerAsRef();
        }
        return flow;
    }
};

// src: reasoned inventory entry layout
struct InventoryEntry {
    TESBoundObject* object;
    InventoryStack* firstStack;

    VisitResult VisitStacks(uint16_t uniqueID, StackOwnerResult** output) const
    {
        StackOwnerSearch search = { uniqueID, output };
        VisitResult result = Continue;
        for (const InventoryStack* stack = firstStack; result == Continue && stack; stack = stack->next) {
            result = search(*stack);
        }
        return result;
    }
};

// src: reasoned array layout
struct InventoryEntries : BSTArrayHeapAllocator, BSTArrayBase {
    struct const_iterator {
        const InventoryEntry* entry;

        const_iterator() : entry(nullptr) {}
        explicit const_iterator(const InventoryEntry* item) : entry(item) {}

        const InventoryEntry* get() const { return entry; }
        const InventoryEntry* operator->() const { return entry; }
        const InventoryEntry& operator*() const { return *entry; }
        bool operator!=(const InventoryEntry* other) const { return entry != other; }
        const_iterator& operator++()
        {
            ++entry;
            return *this;
        }
    };

    const_iterator begin() const
    {
        if (size == 0) {
            return const_iterator();
        }
        return const_iterator(static_cast<const InventoryEntry*>(data));
    }

    const InventoryEntry* end() const
    {
        if (size == 0) {
            return nullptr;
        }
        return static_cast<const InventoryEntry*>(data) + size;
    }
};

// src: reasoned name for lookup of a stack owner by unique ID
VisitResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(const InventoryEntries& entries, const StackOwnerSearch& search)
{
    VisitResult result = Continue;
    InventoryEntries::const_iterator entry = entries.begin();
    const InventoryEntry* end = entries.end();
    for (; entry != end; ++entry) {
        result = entry->VisitStacks(search.uniqueID, search.result);
        if (result != Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c

// @f4 0x14141c760
namespace ns_BGSInventoryList_ForEach_lambda_ca0d0b9c {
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

    void BGSInventoryList_ForEach_lambda_ca0d0b9c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_ca0d0b9c(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_ca0d0b9c

// @f4 0x14141c7b0
namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_b3309bff {
class TestTarget;

// src: reasoned name. One 0x58-byte entry; the walk only looks at its first field.
struct WideEntry {
    void* key;                 // 00
    char unk08[0x58 - 0x08];   // 08
};

// src: reasoned name. The object the entries are tested against.
class TestTarget {
public:
    bool ActorUtils_ShouldRedressForObject(void* key);  // whether the target accepts the key
};

// src: reasoned name. A visitor holding a pointer to the target pointer.
struct RejectKeyVisitor {
    TestTarget** target;  // 00
};

// src: reasoned name. A scrap-allocator array of wide entries (block at +8, count at +0x18).
class WideEntryArray {
public:
    uint32_t BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_b3309bff(RejectKeyVisitor& visitor);

    void* heap;         // 00
    WideEntry* data;    // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Walks the entries while the target rejects their keys; returns 0 at the first key it accepts, 1 otherwise.
uint32_t WideEntryArray::BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_b3309bff(RejectKeyVisitor& visitor)
{
    WideEntry* it = size == 0 ? 0 : data;
    WideEntry* end = size == 0 ? 0 : data + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = !(*visitor.target)->ActorUtils_ShouldRedressForObject(it->key);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_CALCED_OBJECT_BSScrapArrayAllocator_ForEach_lambda_b3309bff

// @f4 0x14141c840
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e419f8ef {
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

uint32_t BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e419f8ef(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e419f8ef

// @f4 0x14141c8b0
namespace ns_BGSInventoryList_ForEach_lambda_e419f8ef {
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

    void BGSInventoryList_ForEach_lambda_e419f8ef(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e419f8ef(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e419f8ef on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_e419f8ef(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e419f8ef(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e419f8ef

// @f4 0x14141c900
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
    bool HasOwnerRef() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records whether the stack has an owner reference.
    class HasOwnerRefFunctor
    {
    public:
        void operator()(const BGSInventoryItem&, const BGSInventoryItem::Stack& arStack) const
        {
            bool*& rpbResult = rpbHasOwnerRef;
            *rpbResult = arStack.spExtra->HasOwnerRef();
        }

        bool*& rpbHasOwnerRef;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // The lambda in BGSTESObjectREFRBindings.cpp that finds the stack with the unique ID: what it captures, in order.
    class lambda_4856fa62169c2c3a01cca1b6b1a9708e
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<HasOwnerRefFunctor> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const HasOwnerRefFunctor& rFunctor;
    };
}

// src: PC_PDB_2019 0x14141c900
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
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

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<GameScript::lambda_4856fa62169c2c3a01cca1b6b1a9708e>(
    const GameScript::lambda_4856fa62169c2c3a01cca1b6b1a9708e& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62

// @f4 0x14141ca10
namespace ns_BGSInventoryList_ForEach_lambda_4856fa62 {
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

    void BGSInventoryList_ForEach_lambda_4856fa62(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_4856fa62(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_4856fa62

// @f4 0x14141ca60
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // A lambda in BGSTESObjectREFRBindings.cpp that reads one stack; its operator() is out of line.
    class lambda_15176b79d9197eb1540083fe5aad869a
    {
    public:
        void operator()(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack& arStack) const { BGSTESObjectREFRBindings_lambda_15176b79_operator_call(arItem, arStack); }
        void BGSTESObjectREFRBindings_lambda_15176b79_operator_call(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack& arStack) const;   // operator(), out of line

        void* pCapture;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // Visits the items of an inventory array until the visitor stops.
    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0(const BSTArray<BGSInventoryItem>& arItems,
                                             const ReadInventoryObjVisitor<lambda_15176b79d9197eb1540083fe5aad869a>& arVisitor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
        {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0

// @f4 0x14141cb60
namespace ns_BGSInventoryList_ForEach_lambda_356215e0 {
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

    void BGSInventoryList_ForEach_lambda_356215e0(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_356215e0(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_356215e0

// @f4 0x14141cbb0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

class TESContainer;
class TESForm;

class TESBoundObject
{
};

class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusUniqueID, unsigned int& aruiOwnerFormID) const;
    TESActorBase* GetLevCreaOriginalBase() const;
    bool HasQuestObjectAlias() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

namespace GameScript
{
    // The lambda in BGSTESObjectREFRBindings.cpp that records whether the stack has a quest object alias.
    class HasQuestObjectAliasFunctor
    {
    public:
        void operator()(const BGSInventoryItem&, const BGSInventoryItem::Stack& arStack) const
        {
            bool*& rpbResult = rpbHasQuestObjectAlias;
            *rpbResult = arStack.spExtra->HasQuestObjectAlias();
        }

        bool*& rpbHasQuestObjectAlias;
    };

    // Checks one stack of an item against the unique ID.
    template <class F>
    struct ReadInventoryObjStackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            unsigned short usStackID = 0;
            unsigned int uiOwnerFormID = 0;
            arStack.spExtra->GetUniqueID(usStackID, uiOwnerFormID);
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (usStackID == usUniqueID)
            {
                eResult = BSContainer::Stop;
                rFunctor(rItem, arStack);
            }
            return eResult;
        }

        unsigned short usUniqueID;
        const F& rFunctor;
        const BGSInventoryItem& rItem;
    };

    // Finds the stack with the unique ID and hands it to the functor.
    template <class F>
    struct ReadInventoryObjVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
        {
            ReadInventoryObjStackVisitor<F> kStackVisitor = { usUniqueID, rFunctor, arItem };
            return arItem.ForEachStack(kStackVisitor);
        }

        unsigned short usUniqueID;
        const F& rFunctor;
    };

    // Visits the items of an inventory array until the visitor stops.
    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(const BSTArray<BGSInventoryItem>& arItems,
                                             const ReadInventoryObjVisitor<HasQuestObjectAliasFunctor>& arVisitor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
        {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1

// @f4 0x14141ccc0
namespace ns_BGSInventoryList_ForEach_lambda_4843f1a1 {
// Bucket table behind the holder: a bucket array of 16-byte chains.
// src: reasoned from the chains the lookup walks (no RTTI or string binds it)
struct BucketTable {
    void* buckets;
    uint32_t capacity;
    uint32_t unused;
    uint32_t count;
    uint32_t pad;
};

class KeywordHolder {
public:
    void BGSInventoryList_ForEach_lambda_4843f1a1(void* entry);

    char pad00[0x58];
    BucketTable table;   // +0x58
    char pad70[0x08];
    BSSpinLock lock;     // +0x78
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(BucketTable* table, void* entry);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the owner's spin lock for the life of the scope.
struct ScopedSpinLock {
    BSSpinLock* lock;

    explicit ScopedSpinLock(BSSpinLock* value) : lock(value) { BSReadWriteLock_LockForRead(lock); }
    ~ScopedSpinLock() {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Runs the bucket lookup while the holder's lock is held.
void KeywordHolder::BGSInventoryList_ForEach_lambda_4843f1a1(void* entry)
{
    ScopedSpinLock guard(&this->lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(&this->table, entry);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_4843f1a1

// @f4 0x14141cd10
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ec1a0ce4 {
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

uint32_t BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ec1a0ce4(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ec1a0ce4

// @f4 0x14141cd80
namespace ns_BGSInventoryList_ForEach_lambda_ec1a0ce4 {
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

    void BGSInventoryList_ForEach_lambda_ec1a0ce4(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ec1a0ce4(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ec1a0ce4 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_ec1a0ce4(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ec1a0ce4(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_ec1a0ce4

// @f4 0x14141cdd0
namespace ns_ActorValue_ForEachActorValue_lambda_a27eebe4 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_a27eebe4(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_a27eebe4

// @f4 0x14141ceb0
namespace ns_ActorValue_ForEachActorValue_lambda_e7061bee {
class ActorValueInfo;
class TESForm;

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit {
    static T& QInstance();
};

// src: PC_PDB_2019 (BSTArray<T> as used here: storage, capacity, count)
template <class T>
class ArrayView {
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && arFunctor(*it) == 0)
                break;
        }
    }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0c
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo {
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    uint32_t uiFlags;       // 16c
    uint32_t eType;         // 170
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    enum AVType {
        kDerived = 5,
        kAll = 10
    };

    // ForEachActorValue<lambda> (its lambda type name cannot be written in source)
    static void ForEachActorValue(const struct SumDamageLambda& arFunctor, AVType aeType);

    ActorValueInfo* pNamedValues[0x87];             // 000 the named actor values (pABSORB_CHANCE...)
    ArrayView<ActorValueInfo*> DerivedA;   // 438
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler {
public:
    char unk000[0x998];
    ArrayView<ActorValueInfo*> ActorValueInfoA;   // 998 formArrays[ACTOR_VALUE_INFO]
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

class Actor {
public:
    char unk00[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of the binding: sums base - current over the actor values.
struct SumDamageLambda {
    float& rfTotal;     // 00
    Actor*& rpActor;    // 08

    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        rfTotal += rpActor->kActorValueOwner.GetBaseActorValue(*apInfo) - rpActor->kActorValueOwner.GetActorValue(*apInfo);
        return BSContainer::kContinue;
    }

    // The same call operator, as compiled out of line in the game.
    BSContainer::ForEachResult BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(ActorValueInfo* apInfo) const;
};

// The filter of ForEachActorValue: the values of a type that are not hidden.
struct FilteredActorValueVisitor {
    FilteredActorValueVisitor(const SumDamageLambda& arFunctor, ActorValue::AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if ((eType == ActorValue::kAll || apInfo->eType == (uint32_t)eType) && !apInfo->GetIsHidden())
            return rFunctor.BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(apInfo);
        return BSContainer::kContinue;
    }
    const SumDamageLambda& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x14141ceb0
void ActorValue::ForEachActorValue(const SumDamageLambda& arFunctor, AVType aeType)
{
    if (aeType == kDerived)
    {
        QInstance().DerivedA.ForEach(arFunctor);
    }
    else
    {
        FilteredActorValueVisitor kVisitor(arFunctor, aeType);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ActorValueInfoA.ForEach(kVisitor);
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_e7061bee

// @f4 0x14141cfe0
namespace ns_GridCellArray_ForEachCell_lambda_c1995f41 {
// The routine walks a two-dimensional index space held by the caller object and
// counts the entries that survive a sequence of filters.  Its real name is not
// known; the placeholder is kept so the address stays bound to this definition.

struct FilterOwner {
    void* unk00;
    void* unk08;
    uint32_t count;
};

struct FilterResults {
    bool* accepted;
    uint32_t* matches;
};

struct Candidate {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    uint32_t unkE8;
    uint16_t unkEC;
};

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

Candidate** GridCellArray_Get(FilterOwner* owner, uint32_t outer, uint32_t inner);
bool TES_IsCellLoaded(void* context, Candidate* candidate, uint32_t flags);
bool ModelLoader_IsFileQueuedForCell(void* context, Candidate* candidate, uint32_t flags);
bool TESObjectCELL_HasLoadedCombinedObjects(Candidate* candidate);
bool TESObjectCELL_HasPrecomputedVisibilityData(Candidate* candidate);
void TESObjectCELL_QueueCombinedObjectArt(Candidate* candidate);

int GridCellArray_ForEachCell_lambda_c1995f41(FilterOwner* owner, FilterResults* results)
{
    for (uint32_t outer = 0; outer < owner->count; ++outer) {
        for (uint32_t inner = 0; inner < owner->count; ++inner) {
            Candidate* candidate = *GridCellArray_Get(owner, outer, inner);
            if (!candidate)
                continue;

            if (!TES_IsCellLoaded(tes_2, candidate, 0) ||
                ModelLoader_IsFileQueuedForCell(BSTSingletonSDMBase_pinstanceS_ModelLoader, candidate, 0)) {
                *results->accepted = false;
                continue;
            }
            if (!TESObjectCELL_HasLoadedCombinedObjects(candidate) ||
                (candidate->unkEC != 0 && !TESObjectCELL_HasPrecomputedVisibilityData(candidate))) {
                TESObjectCELL_QueueCombinedObjectArt(candidate);
                continue;
            }
            ++*results->matches;
        }
    }
    return 1;
}
}   // namespace ns_GridCellArray_ForEachCell_lambda_c1995f41

// @f4 0x14141d0e0
namespace ns_TESContainer_ForEachContainerObject_lambda_db3841b3 {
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

uint32_t BGSTESObjectREFRBindings_lambda_4856fa62_operator_call(void* owner, Target* target);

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
        result = BGSTESObjectREFRBindings_lambda_4856fa62_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_db3841b3(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_db3841b3

// @f4 0x14141d170
namespace ns_TESContainer_ForEachContainerObject_lambda_98c64037 {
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

uint32_t BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call(void* owner, Target* target);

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
        result = BGSTESObjectREFRBindings_lambda_ec1a0ce4_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_98c64037(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_98c64037

// @f4 0x14141d200
namespace ns_TESContainer_ForEachContainerObject_lambda_2c5b313d {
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

uint32_t BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call(void* owner, Target* target);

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
        result = BGSTESObjectREFRBindings_lambda_e8bbcd97_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_2c5b313d(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_2c5b313d

// @f4 0x14141d290
namespace ns_TESContainer_ForEachContainerObject_lambda_c6f33770 {
struct Target {
    char unk00[0x20];
    uint32_t count;
};

struct VisitContext {
    void* current;
    Target* target;

    void SetCurrent(uint32_t count, void* object) {
        current = object;
        if (target)
            target->count = count < 1 ? 1 : count;
    }
};

struct Entry {
    uint32_t count;
    void* object;
};

struct EntryList {
    void* unk00;
    Entry** entries;
    uint32_t size;
};

int BGSTESObjectREFRBindings_lambda_ca0d0b9c_operator_call(void* owner, VisitContext* context);

struct Visitor {
    VisitContext* context;
    void* owner;

    int Visit(Entry* entry) {
        int result = 1;
        if (entry) {
            context->SetCurrent(entry->count, entry->object);
            result = BGSTESObjectREFRBindings_lambda_ca0d0b9c_operator_call(owner, context);
        }
        return result;
    }
};

// src: reasoned name (visits each entry until the callback stops returning 1)
int TESContainer_ForEachContainerObject_lambda_c6f33770(EntryList* list, Visitor* visitor) {
    int result = 1;
    for (uint32_t i = 0; i < list->size; ++i) {
        result = visitor->Visit(list->entries[i]);
        if (result != 1)
            i = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c6f33770

// @f4 0x14141d320
namespace ns_TESContainer_ForEachContainerObject_lambda_c23c2480 {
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

uint32_t BGSTESObjectREFRBindings_lambda_4843f1a1_operator_call(void* owner, Target* target);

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
        result = BGSTESObjectREFRBindings_lambda_4843f1a1_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_c23c2480(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c23c2480

// @f4 0x14141d3b0
namespace ns_TESContainer_ForEachContainerObject_lambda_636e3314 {
struct Form;
struct InventoryVisitor;
struct InventoryExtraData;

struct InventoryEntry
{
    uint32_t quantity;
    Form* form;
};

struct InventoryStack
{
    void* operations;
    void* owner;
    InventoryStack* next;
    InventoryExtraData* extraData;
    uint32_t quantity;
};

struct InventorySelection
{
    Form* form;
    InventoryStack* stack;

    void Set(const InventoryEntry& entry)
    {
        Form* selectedForm = entry.form;
        const uint32_t quantity = entry.quantity;
        form = selectedForm;
        if (stack)
            stack->quantity = quantity < 1 ? 1 : quantity;
    }
};

struct InventoryTraversal
{
    InventorySelection* selection;
    InventoryVisitor* visitor;
};

struct InventoryEntries
{
    void* allocator;
    InventoryEntry** entries;
    uint32_t count;
};

uint32_t BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call(InventoryVisitor* visitor, InventorySelection* selection);

inline uint32_t VisitEntry(InventoryTraversal& traversal, const InventoryEntry* entry)
{
    uint32_t result = 1;
    if (entry)
    {
        traversal.selection->Set(*entry);
        result = BGSTESObjectREFRBindings_lambda_4ccff2b4_operator_call(traversal.visitor, traversal.selection);
    }
    return result;
}

uint32_t TESContainer_ForEachContainerObject_lambda_636e3314(const InventoryEntries* inventory, InventoryTraversal& traversal)
{
    const uint32_t continueTraversal = 1;
    uint32_t result = continueTraversal;
    for (uint32_t index = 0; index < inventory->count; ++index)
    {
        const InventoryEntry* entry = inventory->entries[index];
        const uint32_t visited = VisitEntry(traversal, entry);
        result = visited;
        if (visited != continueTraversal)
            index = inventory->count;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_636e3314

// @f4 0x14141d440
namespace ns_TESContainer_ForEachContainerObject_lambda_d20464cd {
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

uint32_t TESObjectREFR_FindLeveledItemObjectFunctor_operator_call(void* owner, Target* target);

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
        result = TESObjectREFR_FindLeveledItemObjectFunctor_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_d20464cd(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_d20464cd

// @f4 0x14141d4d0
namespace ns_TESContainer_ForEachContainerObject_lambda_cc843142 {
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

uint32_t BGSTESObjectREFRBindings_lambda_356215e0_operator_call(void* owner, Target* target);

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
        result = BGSTESObjectREFRBindings_lambda_356215e0_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_cc843142(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_cc843142

// @f4 0x14141d560
namespace ns_TESContainer_ForEachContainerObject_lambda_455d5a69 {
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

uint32_t BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call(void* owner, Target* target);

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
        result = BGSTESObjectREFRBindings_lambda_e419f8ef_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_455d5a69(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_455d5a69

// @f4 0x14141d6e0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_c97253a8 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_c97253a8(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (BGSTESObjectREFRBindings_lambda_a27eebe4_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c97253a8

// @f4 0x14141d770
namespace ns_TESDataHandler_ForEachFormOfType_lambda_8c2c1fc8 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_8c2c1fc8(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (BGSTESObjectREFRBindings_lambda_e7061bee_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_8c2c1fc8

// @f4 0x14141d800
namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_547439b2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x8];
    unsigned int m30;
    uint8_t pad34[0x4];
    Object5* m38;
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned int m10;
};

struct Object6
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

Object6* TESForm_GetFormByNumericID(int);
Object4* BSTObjectArena_BGSKeyword_BSTObjectArenaScrapAlloc_32_Reserve(void*);

void BGSListForm_ForEachIDAndItemInList_lambda_547439b2(Object* apArg1, Object3* apArg2)
{
    int value4 = 0;
    int cur = value4;
    if (apArg1->m30 > (unsigned int)value4)
    {
        Object2* sub;
        do
        {
            sub = (Object2*)(((void**)apArg1->m20)[(unsigned int)cur]);
            if (sub != 0 && sub->m1a == 4)
            {
                Object4* result = (Object4*)BSTObjectArena_BGSKeyword_BSTObjectArenaScrapAlloc_32_Reserve(apArg2->m0);
                if (result != 0)
                {
                    result->m0 = sub;
                }
            }
            cur = cur + 1;
        } while (((unsigned int)cur) < apArg1->m30);
    }
    if (apArg1->m38 != 0 && apArg1->m38->m10 > (unsigned int)value4)
    {
        Object5* cur2 = apArg1->m38;
        int cur3 = value4;
        Object6* result2;
        do
        {
            result2 = (Object6*)(TESForm_GetFormByNumericID(((int*)cur2->m0)[(unsigned int)cur3]));
            if (result2 != 0 && result2->m1a == 4)
            {
                Object4* result3 = (Object4*)BSTObjectArena_BGSKeyword_BSTObjectArenaScrapAlloc_32_Reserve(apArg2->m0);
                if (result3 != 0)
                {
                    result3->m0 = result2;
                }
            }
            cur2 = apArg1->m38;
            cur3 = cur3 + 1;
        } while (((unsigned int)cur3) < cur2->m10);
    }
}
}   // namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_547439b2

// @f4 0x14141d8c0
namespace ns_BGSListForm_ForEachInList_lambda_c7f7a956 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESFile;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The files that define a form.  src: PC_PDB_2019 TESForm (field type)
class TESFileContainer {
public:
    TESFile** pArray;
};

// src: PC_PDB_2019 TESForm (layout)
class TESForm {
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown_Iterator<T>(last);
    }
};

// A BSScrapArray<TESForm*>.
class Unknown_FormArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESForm* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (static_cast<TESForm**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESForm* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(data) + index) TESForm*(item);
        }
    }
};

// The capture of the lambda: the list of forms filled.
struct Unknown_Lambda {
    Unknown_FormArray* pFormsA;
};

// A list of forms.  src: PC_PDB_2019 0x14141d8c0
class BGSListForm : public TESForm {
public:
    // Collects each form of type 4 in the list once.  src: PC_PDB_2019 0x14141d8c0 (BGSListForm::ForEachInList)
    void ForEachInList(const Unknown_Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::ForEachInList(const Unknown_Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 4) {
            Unknown_FormArray& rFormsA = *arFunc.pFormsA;
            if (rFormsA.GetItemIndex(pListForm) == 0xffffffff) {
                rFormsA.Add(pListForm);
            }
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_c7f7a956

// @f4 0x14141d9d0
namespace ns_BGSListForm_ForEachInList_lambda_f0f57a00 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// A BSScrapArray<TESForm*>.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESForm* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (static_cast<TESForm* const*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESForm* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESForm*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESForm**>(pBuffer) + index) TESForm*(item);
        }
    }
};

// The lambda's captures: the array each matching form is added to once.
struct Unknown_Lambda {
    Unknown_ScrapArray& rForms;
};

// A position in a BSTArray.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(TESForm** item) : item(item) {}
    TESForm*& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        TESForm** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then arrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x14141d9d0 (BGSListForm::ForEachInList<lambda>)
    void ForEachInList(const Unknown_Lambda& arFunc);

    Unknown_Array arrayOfForms;
};

void BGSListForm::ForEachInList(const Unknown_Lambda& arFunc)
{
    for (auto& pForm : arrayOfForms) {
        TESForm* apForm = pForm;
        if (apForm && apForm->Unk2e()) {
            Unknown_ScrapArray& rForms = arFunc.rForms;
            if (rForms.GetItemIndex(apForm) == 0xffffffff) {
                rForms.Add(apForm);
            }
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_f0f57a00

// @f4 0x14141daf0
namespace ns_BGSListForm_ForEachInList_lambda_535f721e {
// BGSListForm_ForEachInList_lambda_535f721e: adds every bound object of a form list to a calced-object array
struct CALCED_OBJECT;
template <class T> class BSScrapArray;
class TESBoundObject;
class ContainerItemExtra;
struct INSTANCE_FILTER;

class TESLeveledList
{
public:
    static TESLeveledList* AddCalcedObject(BSScrapArray<CALCED_OBJECT>& arCalcedObjects, TESBoundObject* apObject, int aiCount, const ContainerItemExtra* apExtra, const INSTANCE_FILTER* apFilter, const char* apName);
};

class TESForm
{
public:
    virtual void vf000();
    bool IsBoundObject() const { return (*(bool (**)(const TESForm*))((*(char**)this) + 0x170))(this); }
};

struct Functor
{
    BSScrapArray<CALCED_OBJECT>* pCalcedObjects;
    int* piCount;
};

template <class T> class FormArray
{
public:
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
    void BGSListForm_ForEachInList_lambda_535f721e(Functor& arFunctor) const;
    char pad00[0x20];
    T* pData;             // +0x20
    unsigned int uiCapacity;
    unsigned int pad2c;
    unsigned int uiSize;  // +0x30
};

template <class T> void FormArray<T>::BGSListForm_ForEachInList_lambda_535f721e(Functor& arFunctor) const
{
    for (T* it = begin(), *last = end(); it != last; ++it)
    {
        TESForm* pForm = *it;
        if (pForm && pForm->IsBoundObject())
            TESLeveledList::AddCalcedObject(*arFunctor.pCalcedObjects, (TESBoundObject*)pForm, *arFunctor.piCount, 0, 0, 0);
    }
}

template void FormArray<TESForm*>::BGSListForm_ForEachInList_lambda_535f721e(Functor&) const;
}   // namespace ns_BGSListForm_ForEachInList_lambda_535f721e

// @f4 0x14141db90
namespace ns_BGSListForm_ForEachInList_lambda_740c9704 {
int BGSTESObjectREFRBindings_lambda_740c9704_operator_call(void* visitor, void* item) throw();

struct List
{
    char pad00[0x20];
    void** data;                // 0x20
    char pad28[8];
    uint32_t size;              // 0x30

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

void BGSListForm_ForEachInList_lambda_740c9704(List* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    for (; it != last; ++it)
    {
        if (BGSTESObjectREFRBindings_lambda_740c9704_operator_call(visitor, *it) == 0)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_740c9704

// @f4 0x14141df50
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_4843f1a1 {
// The inner object whose members are updated under a spin lock.  src: reasoned name
struct LockedInner
{
    unsigned char unknown00[0x58];  // 0x00
    unsigned char field58[0x20];    // 0x58
    BSSpinLock lock;                // 0x78
};

// The object that owns the inner object and the manager looked up when it is absent.
// src: reasoned name
struct LockedOwner
{
    unsigned char unknown00[0xe0];  // 0x00
    void* manager;                  // 0xe0
    unsigned char unknownE8[0x10];  // 0xe8
    LockedInner* inner;             // 0xf8

    void Update(void* arg, bool skip);
};

// The pair handed to the manager's update.  src: reasoned name
struct UpdatePair
{
    void* first;   // 0x00
    void* second;  // 0x08
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" void* TESObjectREFR_HasContainer(LockedOwner* owner);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(void* target, void* arg);
extern "C" void TESContainer_ForEachContainerObject_lambda_c23c2480(void* manager, UpdatePair* pair);

// Updates the inner object under its lock, or hands the update to the manager when
// the owner has no inner object.
// src: reasoned name
void LockedOwner::Update(void* arg, bool skip)
{
    LockedInner* inner = this->inner;
    if (inner)
    {
        BSSpinLock* lock = &inner->lock;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(inner->field58, arg);
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
    else if (!skip)
    {
        void* manager = TESObjectREFR_HasContainer(this);
        if (manager)
        {
            UpdatePair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arg;
            TESContainer_ForEachContainerObject_lambda_c23c2480(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_4843f1a1

// @f4 0x14141e070
namespace ns_ExtraDataList_ForEachLinkedRefChild_GetWorkshopOwnedObjectsLinkedRefChildVisitor {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker
{
    ReadLocker(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Pair
{
    void*    key;   // 0x00
    uint32_t value; // 0x08
    uint32_t unk0C;
};

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray
{
    Pair* Data() { return (capacity & 0x80000000) ? reinterpret_cast<Pair*>(&heap) : heap; }
    Pair* begin() { return size == 0 ? NULL : Data(); }
    Pair* end() { return size == 0 ? NULL : Data() + size; }

    uint32_t        capacity; // 0x00
    uint32_t        unk04;
    Pair* heap;     // 0x08
    uint64_t        unk10;
    uint32_t        size;     // 0x18
};

struct Extra
{
    uint8_t              unk00[0x18];
    SmallArray pairs; // 0x18
};

struct ExtraList
{
    Extra* BaseExtraList_GetExtraData(uint8_t type) throw(); // finds extra data by type
};

struct Visitor
{
    uint32_t GameScript_GetWorkshopOwnedObjectsLinkedRefChildVisitor_operator_call(uint32_t* value) throw(); // 1 to continue
};

struct Owner
{
    void ExtraDataList_ForEachLinkedRefChild_GetWorkshopOwnedObjectsLinkedRefChildVisitor(Visitor* visitor, void* key);

    uint64_t                  unk00;
    ExtraList       extra; // 0x08
    uint8_t                   unk09[0x17];
    BSReadWriteLock lock;  // 0x20
};

// Visits the value of every pair with the key in the 0x51 extra data, until the visitor stops.
void Owner::ExtraDataList_ForEachLinkedRefChild_GetWorkshopOwnedObjectsLinkedRefChildVisitor(Visitor* visitor, void* key)
{
    Extra* data;
    {
        ReadLocker locker(&lock);
        data = extra.BaseExtraList_GetExtraData(0x51);
    }
    if (data)
    {
        for (Pair* it = data->pairs.begin(), *last = data->pairs.end(); it != last; ++it)
        {
            if (it->key == key)
            {
                uint32_t value = it->value;
                if (visitor->GameScript_GetWorkshopOwnedObjectsLinkedRefChildVisitor_operator_call(&value) != 1)
                {
                    return;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_GetWorkshopOwnedObjectsLinkedRefChildVisitor

// @f4 0x14141e3e0
namespace ns_BGSBodyPartData_ForEachPart_lambda_e6c0786c {
class SlotHandler;

// src: reasoned name. One filled slot: its owner key at +0x100 and a flag byte at +0x114.
struct SlotData {
    char unk000[0x100];
    void* owner;        // 100
    char unk108[0xc];
    uint8_t flags;      // 114  0x20: the slot wants the handler
};

// src: reasoned name. Called for each matching slot.
class SlotHandler {
public:
    void Actor_OnCrippleLimb(SlotData* slot);
};

// src: reasoned name. An object with 26 slot pointers at +0x58.
class SlotOwner {
public:
    void BGSBodyPartData_ForEachPart_lambda_e6c0786c(void* owner, SlotHandler** const& handler);

    char unk00[0x58];
    SlotData* slots[26];  // 58
};

// Hands each slot that belongs to owner and has flag 0x20 set to the handler.
void SlotOwner::BGSBodyPartData_ForEachPart_lambda_e6c0786c(void* owner, SlotHandler** const& handler)
{
    for (int i = 0; i < 26; ++i) {
        SlotData* slot = slots[i];
        if (slot && slot->owner == owner && (slot->flags & 0x20)) {
            (*handler)->Actor_OnCrippleLimb(slot);
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_e6c0786c

// @f4 0x14141e450
namespace ns_GameScript_ForEachRefLinkedToMe_lambda_10580ac7 {
extern const void* const GameScript_LinkParentFunctor_lambda_10580ac7_vftable[];
struct LinkParentFunctor { const void* const* vtable; void* c; void* a; void* b; };
void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(void* list, LinkParentFunctor* functor);
struct LinkOwner { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner::LinkParents(void* a, void* b, void* c) { LinkParentFunctor f; f.vtable = GameScript_LinkParentFunctor_lambda_10580ac7_vftable; f.a = a; f.c = c; f.b = b; ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(list, &f); }
}   // namespace ns_GameScript_ForEachRefLinkedToMe_lambda_10580ac7

// @f4 0x14141e490
namespace ns_GameScript_ForEachRefLinkedToMe_lambda_3bab0297 {
extern const void* const GameScript_LinkParentFunctor_lambda_3bab0297_vftable[];
struct LinkParentFunctor { const void* const* vtable; void* c; void* a; void* b; };
void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(void* list, LinkParentFunctor* functor);
struct LinkOwner { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner::LinkParents(void* a, void* b, void* c) { LinkParentFunctor f; f.vtable = GameScript_LinkParentFunctor_lambda_3bab0297_vftable; f.a = a; f.c = c; f.b = b; ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(list, &f); }
}   // namespace ns_GameScript_ForEachRefLinkedToMe_lambda_3bab0297

// @f4 0x14141e4d0
namespace ns_GameScript_ForEachRefLinkedToMe_lambda_c273be97 {
extern const void* const GameScript_LinkParentFunctor_lambda_c273be97_vftable[];
struct LinkParentFunctor { const void* const* vtable; void* c; void* a; void* b; };
void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(void* list, LinkParentFunctor* functor);
struct LinkOwner { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner::LinkParents(void* a, void* b, void* c) { LinkParentFunctor f; f.vtable = GameScript_LinkParentFunctor_lambda_c273be97_vftable; f.a = a; f.c = c; f.b = b; ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(list, &f); }
}   // namespace ns_GameScript_ForEachRefLinkedToMe_lambda_c273be97

// @f4 0x14141e510
namespace ns_GameScript_ForEachRefLinkedToMe_lambda_e776a429 {
extern const void* const GameScript_LinkParentFunctor_lambda_e776a429_vftable[];
struct LinkParentFunctor { const void* const* vtable; void* c; void* a; void* b; };
void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(void* list, LinkParentFunctor* functor);
struct LinkOwner { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner::LinkParents(void* a, void* b, void* c) { LinkParentFunctor f; f.vtable = GameScript_LinkParentFunctor_lambda_e776a429_vftable; f.a = a; f.c = c; f.b = b; ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(list, &f); }
}   // namespace ns_GameScript_ForEachRefLinkedToMe_lambda_e776a429

// @f4 0x14141e550
namespace ns_BGSInventoryItem_ForEachStack_lambda_14b10196 {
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
    // ExtraDataList::GetUniqueID  // src: modding community (Buffout 4 PDB)
    void ExtraDataList_GetUniqueID(uint16_t& uniqueID, uint32_t& baseID);
    // ExtraDataList::GetOwner  // src: modding community (Buffout 4 PDB)
    TESForm* ExtraDataList_GetOwner();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// A form, as far as this file reads it.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kNPC_ = 0x2d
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
        bool IsFlag8() const { return (flags & 8) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_0ec14f2510d2a54b14afd6d30c75838c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_14b10196(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_0ec14f2510d2a54b14afd6d30c75838c_: finds the stack with one unique id and reads its owner when that is an
// actor base (its type has no name in C++).
struct UniqueIDOwner0ec14f25 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        uint16_t id = 0;
        uint32_t baseID = 0;
        stack.extra->ExtraDataList_GetUniqueID(id, baseID);
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (id == uniqueID) {
            TESForm*** slot = found;
            result = BSContainer::kStop;
            TESForm* owner = stack.extra->ExtraDataList_GetOwner();
            if (owner && owner->formType == kNPC_) {
                **slot = owner;
            }
        }
        return result;
    }

    uint16_t uniqueID;
    TESForm***& found;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_14b10196<UniqueIDOwner0ec14f25>(UniqueIDOwner0ec14f25& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_14b10196

// @f4 0x14141e5f0
namespace ns_BGSInventoryItem_ForEachStack_lambda_c22c3fca {
struct Cell
{
    uint8_t value;
};

struct Target
{
    uint16_t id;
    uint8_t unk02[6];
    Cell*** result;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    void* object;
};

struct Container
{
    uint64_t unk00;
    Node* head;
};

void ExtraDataList_GetUniqueID(void* object, uint16_t* found, uint32_t* extra);
uint32_t ExtraDataList_HasQuestObjectAlias(void* object, Cell*** result);

uint32_t BGSInventoryItem_ForEachStack_lambda_d2c58d7f(Container* container, Target* target)
{
    Node* node = container->head;
    uint32_t status = 1;
    while (node != 0)
    {
        uint16_t found;
        uint32_t extra;
        void* object = node->object;
        uint32_t* extraPtr = &extra;
        uint16_t* foundPtr = &found;
        *foundPtr = 0;
        *extraPtr = 0;
        ExtraDataList_GetUniqueID(object, foundPtr, extraPtr);
        uint16_t id = target->id;
        status = 1;
        if (found == id)
        {
            Cell*** result = target->result;
            status = 0;
            Cell** cell = *result;
            (*cell)->value = ExtraDataList_HasQuestObjectAlias(node->object, result);
        }
        node = node->next;
        if (status == 1)
            continue;
        break;
    }
    return status;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_c22c3fca

// @f4 0x14141e680
namespace ns_BGSInventoryItem_ForEachStack_lambda_a840b857 {
struct ExtraDataList;
struct Form;
struct StackOutput;
struct ScriptContext;

struct InventoryStack
{
    void** dispatch;
    uint64_t stackState;
    InventoryStack* next;
    ExtraDataList* extraData;
};

struct InventoryEntry
{
    Form* item;
    InventoryStack* firstStack;
};

void ExtraDataList_GetUniqueID(ExtraDataList* list, uint16_t* uniqueID, uint32_t* baseID);
void BGSTESObjectREFRBindings_lambda_15176b79_operator_call(StackOutput* output, ScriptContext* context, InventoryStack* stack);

struct StackVisitor
{
    uint16_t wantedID;
    StackOutput* output;
    ScriptContext* context;

    uint32_t Visit(InventoryStack* stack) const
    {
        uint16_t uniqueID = 0;
        uint32_t baseID = 0;
        ExtraDataList_GetUniqueID(stack->extraData, &uniqueID, &baseID);
        uint32_t outcome = 1;
        if (uniqueID == wantedID)
        {
            outcome = 0;
            BGSTESObjectREFRBindings_lambda_15176b79_operator_call(output, context, stack);
        }
        return outcome;
    }
};

uint32_t BGSInventoryItem_ForEachStack_lambda_a840b857(const InventoryEntry* entry, const StackVisitor& visitor)
{
    uint32_t outcome = 1;
    for (InventoryStack* stack = entry->firstStack; outcome == 1 && stack; stack = stack->next)
        outcome = visitor.Visit(stack);
    return outcome;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_a840b857

// @f4 0x14141e700
namespace ns_BGSInventoryItem_ForEachStack_lambda_47568879 {
struct Item_BGSInventoryItem_ForEachStack_lambda_47568879;

struct Node_BGSInventoryItem_ForEachStack_lambda_47568879 {
    void* unk00;
    void* unk08;
    Node_BGSInventoryItem_ForEachStack_lambda_47568879* next;
    Item_BGSInventoryItem_ForEachStack_lambda_47568879* item;
};

struct List_BGSInventoryItem_ForEachStack_lambda_47568879 {
    void* unk00;
    Node_BGSInventoryItem_ForEachStack_lambda_47568879* head;
};

struct Ctx_BGSInventoryItem_ForEachStack_lambda_47568879 {
    uint16_t id;
    uint16_t flags;
    uint32_t extra;
    int32_t* counter;
    uint8_t* found;
};

void ExtraDataList_GetUniqueID(Item_BGSInventoryItem_ForEachStack_lambda_47568879* item, uint16_t* outId, uint32_t* outExtra);
uint32_t BGSInventoryItem_ForEachStack_lambda_47568879(List_BGSInventoryItem_ForEachStack_lambda_47568879* self, Ctx_BGSInventoryItem_ForEachStack_lambda_47568879* ctx) {
    uint32_t keepGoing = 1;
    uint32_t zero = 0;
    Node_BGSInventoryItem_ForEachStack_lambda_47568879* node = self->head;
    while (node) {
        Item_BGSInventoryItem_ForEachStack_lambda_47568879* item = node->item;
        uint16_t id = 0;
        uint32_t extra = 0;
        ExtraDataList_GetUniqueID(item, &id, &extra);
        if (id == ctx->id) {
            *ctx->found = 1;
        } else {
            ++*ctx->counter;
        }
        node = node->next;
        keepGoing = (*ctx->found == zero);
        if (keepGoing == 1) {
            continue;
        }
        break;
    }
    return keepGoing;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_47568879

// @f4 0x14141e780
namespace ns_BGSInventoryItem_ForEachStack_lambda_5dee284a {
struct Target { uint16_t id; uint8_t unk02[6]; void**** result; };
struct Node { uint64_t unk00; uint64_t unk08; Node* next; void* object; };
struct Container { uint64_t unk00; Node* head; };
void ExtraDataList_GetUniqueID(void* object, uint16_t* found, uint32_t* extra);
void* ResolveType41FormFromExtraData(const void* object);
static inline void StoreResult(void* object, void**** result)
{
    void*** cell = *result;
    **cell = ResolveType41FormFromExtraData(object);
}
uint32_t BGSInventoryItem_ForEachStack_lambda_5dee284a(Container* container, Target* target)
{
    Node* node = container->head;
    uint32_t status = 1;
    while (node != 0)
    {
        uint16_t found; uint32_t extra; void* object = node->object;
        uint32_t* extraPtr = &extra; uint16_t* foundPtr = &found;
        *foundPtr = 0; *extraPtr = 0;
        ExtraDataList_GetUniqueID(object, foundPtr, extraPtr);
        uint16_t id = target->id; status = 1;
        if (found == id)
        {
            status = 0;
            StoreResult(node->object, target->result);
        }
        node = node->next;
        if (status == 1) continue;
        break;
    }
    return status;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_5dee284a

// @f4 0x14141e810
namespace ns_BGSInventoryItem_ForEachStack_lambda_0ec14f25 {
struct ExtraDataList;

struct Form
{
    void** dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
};

struct InventoryStack
{
    void** dispatch;
    uint64_t stackState;
    InventoryStack* next;
    ExtraDataList* extraData;
};

struct InventoryEntry
{
    Form* item;
    InventoryStack* firstStack;
};

struct OwnerLookup
{
    Form** faction;
};

void ExtraDataList_GetUniqueID(ExtraDataList* list, uint16_t* uniqueId, uint32_t* baseId);
Form* ExtraDataList_GetOwner(ExtraDataList* list);

struct StackVisitor
{
    uint16_t wantedId;
    OwnerLookup** lookup;

    uint32_t Visit(InventoryStack* stack) const
    {
        uint16_t uniqueId = 0;
        uint32_t baseId = 0;
        ExtraDataList_GetUniqueID(stack->extraData, &uniqueId, &baseId);
        uint32_t outcome = 1;
        if (uniqueId == wantedId)
        {
            OwnerLookup* output = *lookup;
            outcome = 0;
            Form* owner = ExtraDataList_GetOwner(stack->extraData);
            if (owner && owner->formType == 0x0e)
                *output->faction = owner;
        }
        return outcome;
    }
};

uint32_t BGSInventoryItem_ForEachStack_lambda_0ec14f25(const InventoryEntry* entry, const StackVisitor& visitor)
{
    uint32_t outcome = 1;
    for (InventoryStack* stack = entry->firstStack; outcome == 1 && stack; stack = stack->next)
        outcome = visitor.Visit(stack);
    return outcome;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_0ec14f25

// @f4 0x14141e8b0
namespace ns_BGSInventoryItem_ForEachStack_lambda_cc1291a8 {
class TESBoundObject {};
class TESActorBase : public TESBoundObject {};

class ExtraDataList {
public:
    void GetUniqueID(unsigned short&, unsigned int&) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Stands in for the lambda in the PDB; capture names inferred from use.
struct FindOriginalBaseByUniqueID {
    unsigned short uniqueID;
    TESBoundObject**& result;
    TESBoundObject*& fallback;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        unsigned short stackID = 0;
        unsigned int ownerID = 0;
        stack.spExtra.pPtr->GetUniqueID(stackID, ownerID);
        BSContainer::ForEachResult visitResult = BSContainer::kContinue;
        if (stackID == uniqueID) {
            visitResult = BSContainer::kStop;
            TESBoundObject*& base = fallback;
            TESBoundObject**& output = result;
            *output = stack.spExtra.pPtr->GetLevCreaOriginalBase();
            if (!*output)
                *output = base;
        }
        return visitResult;
    }
};

// src: PC_PDB_2019 0x14141e8b0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindOriginalBaseByUniqueID>(
    const FindOriginalBaseByUniqueID& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.pPtr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.pPtr;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_cc1291a8

// @f4 0x14141e950
namespace ns_BGSInventoryItem_ForEachStack_lambda_d2c58d7f {
struct Cell
{
    uint8_t value;
};

struct Target
{
    uint16_t id;
    uint8_t unk02[6];
    Cell*** result;
};

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    Node* next;
    void* object;
};

struct Container
{
    uint64_t unk00;
    Node* head;
};

void ExtraDataList_GetUniqueID(void* object, uint16_t* found, uint32_t* extra);
uint32_t ExtraDataList_HasOwnerRef(void* object, Cell*** result);

uint32_t BGSInventoryItem_ForEachStack_lambda_d2c58d7f(Container* container, Target* target)
{
    Node* node = container->head;
    uint32_t status = 1;
    while (node != 0)
    {
        uint16_t found;
        uint32_t extra;
        void* object = node->object;
        uint32_t* extraPtr = &extra;
        uint16_t* foundPtr = &found;
        *foundPtr = 0;
        *extraPtr = 0;
        ExtraDataList_GetUniqueID(object, foundPtr, extraPtr);
        uint16_t id = target->id;
        status = 1;
        if (found == id)
        {
            Cell*** result = target->result;
            status = 0;
            Cell** cell = *result;
            (*cell)->value = ExtraDataList_HasOwnerRef(node->object, result);
        }
        node = node->next;
        if (status == 1)
            continue;
        break;
    }
    return status;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_d2c58d7f

// @f4 0x14141ea10
namespace ns_GameScript_ModifyExtraData_lambda_2836ae45 {
void GameScript_WriteInventoryObj_lambda_ad0c2d3e(char*, uint16_t, char*);
void ExtraDataList_RemoveKeywordOverride(char*, char*);
void TESObjectREFR_PostKeywordsModified(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ModifyExtraData_lambda_2836ae45(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        ExtraDataList_RemoveKeywordOverride(value5, value4);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            TESObjectREFR_PostKeywordsModified(value8);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    GameScript_WriteInventoryObj_lambda_ad0c2d3e(value3, value2, arg1);
}
}   // namespace ns_GameScript_ModifyExtraData_lambda_2836ae45

// @f4 0x14141ead0
namespace ns_GameScript_ModifyExtraData_lambda_ad0c2d3e {
struct Reference {
    char pad000[0x100];
    void* extraList;  // 100
};

// The functor's arguments: a value and a pointer to the object to refresh.
struct Arguments {
    void* value;          // 00
    void** target;        // 08
};

// Store the value in the extra list (with update).
void ExtraDataList_AddKeywordOverride(void* extraList, void* value, bool update);
// Refresh the object.
void TESObjectREFR_PostKeywordsModified(void* object);
// Report the missing reference on the VM stack.
void GameScript_WriteInventoryObj_lambda_cb557151(void* vm, uint16_t stackId, Arguments* arguments);

struct Functor {
    Reference* reference;  // 00
    void* vm;                       // 08
    uint16_t stackId;               // 10

    void GameScript_ModifyExtraData_lambda_ad0c2d3e(Arguments* arguments);
};

// Apply the value to the reference and refresh the target, or report the missing reference.
void Functor::GameScript_ModifyExtraData_lambda_ad0c2d3e(Arguments* arguments)
{
    if (reference != NULL)
    {
        ExtraDataList_AddKeywordOverride(reference->extraList, arguments->value, true);
        void* object = *arguments->target;
        if (object != NULL)
        {
            TESObjectREFR_PostKeywordsModified(object);
        }
        return;
    }
    GameScript_WriteInventoryObj_lambda_cb557151(vm, stackId, arguments);
}
}   // namespace ns_GameScript_ModifyExtraData_lambda_ad0c2d3e

// @f4 0x14141eb30
namespace ns_GameScript_ModifyExtraData_lambda_c385c76f {
void GameScript_WriteInventoryObj_lambda_08aeb2b6(char*, uint16_t, char*);
void ExtraDataList_SetExtraFlag(char*, uint32_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ModifyExtraData_lambda_c385c76f(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        ExtraDataList_SetExtraFlag(value5, 0x20, value4);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            char* value9 = *reinterpret_cast<char**>(value8);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value8))[13](value8, 0x80000000);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    GameScript_WriteInventoryObj_lambda_08aeb2b6(value3, value2, arg1);
}
}   // namespace ns_GameScript_ModifyExtraData_lambda_c385c76f

// @f4 0x14141eb90
namespace ns_GameScript_ModifyExtraData_lambda_cb557151 {
void GameScript_WriteInventoryObj_lambda_c385c76f(char*, uint16_t, char*);
void ExtraDataList_AddKeywordOverride(char*, char*, uint32_t);
void TESObjectREFR_PostKeywordsModified(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_ModifyExtraData_lambda_cb557151(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        ExtraDataList_AddKeywordOverride(value5, value4, 0);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            TESObjectREFR_PostKeywordsModified(value8);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    GameScript_WriteInventoryObj_lambda_c385c76f(value3, value2, arg1);
}
}   // namespace ns_GameScript_ModifyExtraData_lambda_cb557151

// @f4 0x14141ecb0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_23_uint {
// A lazily formatted script error message: the captured text and the cached string.  src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    const char* capture;
    void* message;
};

struct ScriptErrorSink;
typedef void (*ReportErrorFn)(ScriptErrorSink* sink, CachedErrorMessage* error,
                                       uint32_t severity, uint32_t stackId);

struct ScriptErrorSink {
    void** vtable;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);

// src: reasoned name (wraps a plain-text message in a cached script error and reports it through virtual slot 60)
void ReportScriptErrorText(ScriptErrorSink* sink, const char* text, uint32_t severity,
                                    uint32_t stackId)
{
    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    error.capture = text;
    BSFixedString_ctor(&error.message);
    reinterpret_cast<ReportErrorFn>(sink->vtable[60])(sink, &error, severity, stackId);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_23_uint

// @f4 0x14141ed40
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_23_BGSTESObjectREFRBindings {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_23(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_23_BGSTESObjectREFRBindings

// @f4 0x14141f1b0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9b68ddba {
struct ScriptErrorContext;
struct CachedErrorMessage;
struct ScriptMachine;

struct ErrorText
{
    void* buffer;
    void* allocator;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_vftable;
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(ErrorText* text);
void BSFixedString_dtor(ErrorText* text);

struct CachedErrorMessage
{
    const void* dispatch;
    const ScriptErrorContext* context;
    ErrorText text;

    __forceinline CachedErrorMessage(const ScriptErrorContext* source)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        context = source;
        dispatch = &BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_vftable;
        BSFixedString_ctor(&text);
    }

    void Release()
    {
        BSFixedString_dtor(&text);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};

typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t, uint32_t);

struct ScriptMachine
{
    ReportError* dispatch;
};

void BSScript_IVirtualMachine_PostErrorToLogger_lambda_9b68ddba(ScriptMachine* machine, const ScriptErrorContext* context, uint32_t stackId, uint32_t severity)
{
    CachedErrorMessage error(context);
    machine->dispatch[60](machine, &error, stackId, severity);
    error.Release();
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_9b68ddba

// @f4 0x14141f240
namespace ns_BSStorage_Read_float {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSStorage_Read_float(char* arg0, char* arg1)
{
    float out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, float*)>(arg0))[4](arg0, 4, &out1);
    if (result2 == 0) {
        float value3 = out1;
        *reinterpret_cast<float*>(arg1) = value3;
    }
}
}   // namespace ns_BSStorage_Read_float

// @f4 0x14141f270
namespace ns_GameScript_ReadExtraData_lambda_77ed0261 {
struct DataObject;

struct SubObject {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    void* unk100;
};

struct MidObject {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0;
    DataObject* unkf8;
};

struct Group58 {
    uint64_t unk00, unk08, unk10, unk18;
};

struct Group78 {
    uint64_t unk00, unk08, unk10, unk18;
};

struct DataObject {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    Group58 unk58;
    Group78 unk78;
};

struct SourceObject {
    SubObject* unk00;
    MidObject* unk08;
    uint16_t unk10;
};

struct OutSlot {
    void** unk00;
};

struct LocalA {
    uint16_t unk00;
    OutSlot** unk08;
};

struct LocalB {
    void* unk00;
    LocalA* unk08;
};

extern "C" {
void* ExtraDataList_GetOwnerAsRef(void* object);
void BSReadWriteLock_LockForRead(Group78* context);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(Group58* group, LocalA* state);
void BSReadWriteLock_UnlockRead(Group78* context);
void* TESObjectREFR_HasContainer(MidObject* context);
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c6f33770(void* object, LocalB* state);
}

void GameScript_ReadExtraData_lambda_77ed0261(SourceObject* source, OutSlot* out)
{
    SubObject* sub = source->unk00;
    if (sub != 0) {
        void* result = ExtraDataList_GetOwnerAsRef(sub->unk100);
        *out->unk00 = result;
        return;
    }

    uint16_t code = source->unk10;
    OutSlot* outCopy = out;
    MidObject* context = source->unk08;
    DataObject* data = context->unkf8;

    LocalA local;
    local.unk00 = code;
    local.unk08 = &outCopy;

    if (data != 0) {
        Group78* lock = &data->unk78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(&data->unk58, &local);
        if (lock != 0)
            BSReadWriteLock_UnlockRead(lock);
    } else {
        void* created = TESObjectREFR_HasContainer(context);
        if (created != 0) {
            void* extra = BGSInventoryItem_GetScratchItem();
            LocalB info;
            info.unk00 = extra;
            info.unk08 = &local;
            TESContainer_ForEachContainerObject_lambda_c6f33770(created, &info);
        }
    }
}
}   // namespace ns_GameScript_ReadExtraData_lambda_77ed0261

// @f4 0x14141f340
namespace ns_GameScript_ReadExtraData_lambda_ea0ff11a {
struct ObjA {
    uint8_t pad0[0x100];
    void* target;
};

struct ObjB {
    uint8_t pad0[0xf8];
    void* inner;
};

struct Obj {
    ObjA* a;
    ObjB* b;
    uint16_t val;
};

struct Out {
    uint8_t* ptr;
};

struct Pair {
    uint16_t val;
    uint8_t pad2[0x6];
    Out** out;
};

struct Pair2 {
    void* x;
    Pair* pair;
};

uint8_t ExtraDataList_HasOwnerRef(void* p) throw();
void BSReadWriteLock_LockForRead(void* lock) throw();
void BSReadWriteLock_UnlockRead(void* lock) throw();
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62(void* a, Pair* b) throw();
void* TESObjectREFR_HasContainer(ObjB* b) throw();
void* BGSInventoryItem_GetScratchItem() throw();
void TESContainer_ForEachContainerObject_lambda_db3841b3(void* mgr, Pair2* p) throw();

struct AutoLock {
    void* lock;
    AutoLock(void* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~AutoLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

void GameScript_ReadExtraData_lambda_ea0ff11a(Obj* obj, Out* out)
{
    if (obj->a) {
        *out->ptr = ExtraDataList_HasOwnerRef(obj->a->target);
        return;
    }

    uint16_t v = obj->val;
    Out* localOut = out;
    ObjB* b = obj->b;
    void* inner = b->inner;

    Pair pair;
    pair.val = v;
    pair.out = &localOut;

    if (inner) {
        AutoLock lock((uint8_t*)inner + 0x78);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62((uint8_t*)inner + 0x58, &pair);
    } else {
        void* mgr = TESObjectREFR_HasContainer(b);
        if (mgr) {
            Pair2 pair2;
            pair2.x = BGSInventoryItem_GetScratchItem();
            pair2.pair = &pair;
            TESContainer_ForEachContainerObject_lambda_db3841b3(mgr, &pair2);
        }
    }
}
}   // namespace ns_GameScript_ReadExtraData_lambda_ea0ff11a

// @f4 0x14141f4e0
namespace ns_GameScript_ReadExtraData_lambda_6569a06e {
struct ExtraDataList;

struct TESObjectREFR
{
    void* __vftable;                  // 0x00
    char pad[0x100 - 0x08];
    ExtraDataList* spExtraList;       // 0x100
};

struct TESFaction
{
    char pad[0x1a];
    unsigned char cFormType;          // 0x1a
};

struct RefrOrInventoryObj
{
    TESObjectREFR* pRef;              // 0x00
    void* pContainer;                 // 0x08
    unsigned short usUniqueID;        // 0x10
};

// src: PDB 1.10.155 -- ExtraDataList::GetOwner
TESFaction* ExtraDataList_GetOwner(ExtraDataList* aExtraList);

// src: PDB 1.10.155 -- GameScript::ReadInventoryObj<lambda>
void GameScript_ReadInventoryObj_lambda_c071646b(void* aContainer, unsigned short aUniqueID, const RefrOrInventoryObj** aFunctor);

// Reads extra data from a reference, or falls back to reading an inventory object.
// src: PDB 1.10.155 -- GameScript::`anonymous namespace'::ReadExtraData<lambda>
void GameScript_ReadExtraData_lambda_6569a06e(const RefrOrInventoryObj* aObj, const RefrOrInventoryObj* aFunctor)
{
    if (aObj->pRef != nullptr)
    {
        TESFaction* owner = ExtraDataList_GetOwner(aObj->pRef->spExtraList);
        if (owner != nullptr && owner->cFormType == 14)
            aFunctor->pRef->__vftable = owner;
    }
    else
    {
        const RefrOrInventoryObj* aObja = aFunctor;
        GameScript_ReadInventoryObj_lambda_c071646b(aObj->pContainer, aObj->usUniqueID, &aObja);
    }
}
}   // namespace ns_GameScript_ReadExtraData_lambda_6569a06e

// @f4 0x14141f540
namespace ns_GameScript_ReadExtraData_lambda_527243cd {
uint64_t GameScript_ReadInventoryObj_lambda_3586aa96(uint64_t, uint32_t, uint64_t);
uint64_t ExtraDataList_GetOwner(uint64_t);

void GameScript_ReadExtraData_lambda_527243cd(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x100);
        const uint64_t callResult1 = ExtraDataList_GetOwner(value2);
        if (!(callResult1 == 0)) {
            const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
            if (!(value4 != 0x2d)) {
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
                *reinterpret_cast<uint64_t*>(value5) = callResult1;
                return;
            }
            return;
        }
        return;
    }
    outputValue1 = arg2;
    const uint16_t value3 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t callResult1 = GameScript_ReadInventoryObj_lambda_3586aa96(value4, static_cast<uint32_t>(value3), reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace ns_GameScript_ReadExtraData_lambda_527243cd

// @f4 0x14141f720
namespace ns_GameScript_ReadInventoryObj_lambda_3bda610e {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_lambda_c23c2480(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void GameScript_ReadInventoryObj_lambda_3bda610e(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4843f1a1(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_lambda_c23c2480(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace ns_GameScript_ReadInventoryObj_lambda_3bda610e

// @f4 0x14141f930
namespace ns_GameScript_ReadInventoryObj_lambda_3df06eb0 {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_lambda_db3841b3(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void GameScript_ReadInventoryObj_lambda_3df06eb0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_4856fa62(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_lambda_db3841b3(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace ns_GameScript_ReadInventoryObj_lambda_3df06eb0

// @f4 0x14141f9c0
namespace ns_GameScript_ReadInventoryObj_lambda_15176b79 {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_lambda_cc843142(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void GameScript_ReadInventoryObj_lambda_15176b79(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_356215e0(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_lambda_cc843142(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace ns_GameScript_ReadInventoryObj_lambda_15176b79

// @f4 0x14141fbd0
namespace ns_GameScript_ReadInventoryObj_lambda_383d2147 {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_lambda_c6f33770(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void GameScript_ReadInventoryObj_lambda_383d2147(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState1.value1 = static_cast<uint16_t>(arg2);
    localState1.value2 = arg3;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ca0d0b9c(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState1));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState2.value1 = callResult2;
        localState2.value2 = reinterpret_cast<uintptr_t>(&localState1);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_lambda_c6f33770(callResult1, reinterpret_cast<uintptr_t>(&localState2));
        return;
    }
    return;
}
}   // namespace ns_GameScript_ReadInventoryObj_lambda_383d2147

// @f4 0x141420210
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c823770f {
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

int BGSTESObjectREFRBindings_lambda_c823770f_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_c823770f(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = BGSTESObjectREFRBindings_lambda_c823770f_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_c823770f(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c823770f

// @f4 0x1414202f0
namespace ns_BSStorage_Write_float {
// src: PC_PDB_2019 0x1414202f0
// BSStorage::Write<float>: appends a float to the storage, through the stream buffer when it is in use.

namespace BSStorageDefs
{
    // src: PC_PDB_2019
    enum ErrorCode
    {
        kSuccess = 0
    };

    enum SeekMode
    {
    };

    struct StreamBuffer
    {
        char* pStart;      // 00
        char* pEnd;        // 08
        char* pCurrent;    // 10
    };
}

// src: PC_PDB_2019 (BSStorage, reduced to the members this writer uses)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual size_t GetSize() const;
    virtual size_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(size_t auiOffset, BSStorageDefs::SeekMode aeMode) const;
    virtual BSStorageDefs::ErrorCode Read(size_t auiBytes, char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(size_t auiBytes, const char* apBuffer);

    // BSStorage::Write<float> (src: PC_PDB_2019); a plain member here so the target is found by name
    BSStorageDefs::ErrorCode Write(float akValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiBytes);

public:
    uint32_t uiRefCount;                          // 08
    BSStorageDefs::StreamBuffer* upStreamBuffer;  // 10
    bool UseStreamBuffer;                         // 18
};

BSStorageDefs::ErrorCode BSStorage::Write(float akValue)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(float));
        if (eResult == BSStorageDefs::kSuccess)
        {
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            float fValue = akValue;
            char* pNext = pBuffer->pCurrent + sizeof(float);
            pBuffer->pCurrent = pNext;
            *(float*)(pNext - sizeof(float)) = fValue;
        }
        return eResult;
    }
    return Write(sizeof(float), (const char*)&akValue);
}
}   // namespace ns_BSStorage_Write_float

// @f4 0x141420370
namespace ns_BSStorage_Write_bool {
// Writes one bool to a storage: through the stream buffer when the storage uses one (after making room for it), and
// otherwise through the storage's own Write of a byte block; answers the error code.
// Names from the PDB (src: PDB 1.10.155): BSStorage with Write, PrepareStreamBuffer (in a comment), upStreamBuffer,
// UseStreamBuffer and its virtual slots up to Write, BSIntrusiveRefCounted with uiRefCount, BSStorageDefs with
// ErrorCode and its values, SeekMode and StreamBuffer with its members. The types are private stand-ins until
// include/ has them.

namespace BSStorageDefs {

// src: PDB 1.10.155
enum ErrorCode
{
    NONE = 0,
    FAILED = 1,
    NOTSUPPORTED = 2
};

enum SeekMode {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct StreamBuffer
{
    uint64_t Capacity;
    uint8_t  Buffer[0x8];
    uint8_t* pHead;
};

}

// src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

// src: RTTI; slots and members from PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, uint8_t* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const uint8_t* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value);

    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);   // PrepareStreamBuffer (src: PDB 1.10.155)

    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool                                         UseStreamBuffer;
};

template <>
BSStorageDefs::ErrorCode BSStorage::Write<bool>(bool value)
{
    if (UseStreamBuffer && upStreamBuffer)
    {
        BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(value));
        if (result == BSStorageDefs::NONE)
        {
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
            *buffer->pHead = value;
            ++buffer->pHead;
        }
        return result;
    }
    return Write(sizeof(value), reinterpret_cast<const uint8_t*>(&value));
}
}   // namespace ns_BSStorage_Write_bool

// @f4 0x141420460
namespace ns_GameScript_WriteInventoryObj_lambda_ad0c2d3e {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_ad0c2d3e(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_ad0c2d3e(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_ad0c2d3e(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_ad0c2d3e

// @f4 0x1414204e0
namespace ns_GameScript_WriteInventoryObj_lambda_454aa4e7 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_454aa4e7(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_454aa4e7(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_454aa4e7(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_454aa4e7

// @f4 0x141420560
namespace ns_GameScript_WriteInventoryObj_lambda_95c29fd7 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_95c29fd7(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_95c29fd7(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_95c29fd7(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_95c29fd7

// @f4 0x1414205e0
namespace ns_GameScript_WriteInventoryObj_lambda_cb557151 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_cb557151(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_cb557151(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_cb557151(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_cb557151

// @f4 0x141420660
namespace ns_GameScript_WriteInventoryObj_lambda_08aeb2b6 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_08aeb2b6(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_08aeb2b6(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_08aeb2b6(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_08aeb2b6

// @f4 0x1414206e0
namespace ns_GameScript_WriteInventoryObj_lambda_c385c76f {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_c385c76f(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_c385c76f(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSTThreadScrapFunction_void_cdecl_ExtraDataList_ctor_lambda_c385c76f(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_c385c76f

// @f4 0x141420760
namespace ns_GameScript_WriteInventoryObj_lambda_d82ec403 {
// The call interface of a stored callable (std::function's implementation base, MSVC 2012 layout).  src: reasoned name
class FunctionImpl {
public:
    virtual void Copy(void* where) const;
    virtual void Move(void* where);
    virtual void Call();
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// A callable with small-object storage (std::function layout).  src: reasoned name
struct Function {
    char storage[0x18];
    FunctionImpl* impl;

    void Tidy()
    {
        if (impl)
            impl->DeleteThis(impl != (FunctionImpl*)storage);
    }
};

// Compares stack entries by unique ID; vtable set by hand.  src: RTTI (GameScript::UniqueIDCompareFunctor)
struct UniqueIDCompareFunctor {
    const void* vtable;
    uint16_t id;
};

// Writes to a stack through a callable; vtable set by hand.  src: RTTI (GameScript::WriteStackWrapper)
struct WriteStackWrapper {
    const void* vtable;
    bool pending;
    bool done;
    Function write;
};

struct Source;
struct Manager;

extern const char GameScript_UniqueIDCompareFunctor_vftable_2[];  // UniqueIDCompareFunctor vftable
extern const char GameScript_WriteStackWrapper_vftable[];  // WriteStackWrapper vftable

void BSCore_CreateThreadScrapFunction_lambda_d82ec403(Function* function, Source* source);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Manager* manager, UniqueIDCompareFunctor* compare, WriteStackWrapper* writer, void* extra);

// Runs the writer over the stack whose unique ID matches.
void GameScript_WriteInventoryObj_lambda_d82ec403(Manager* manager, uint16_t id, Source* source)
{
    UniqueIDCompareFunctor compare;
    compare.vtable = GameScript_UniqueIDCompareFunctor_vftable_2;
    compare.id = id;
    WriteStackWrapper writer;
    writer.vtable = GameScript_WriteStackWrapper_vftable;
    writer.pending = true; writer.done = false;
    BSCore_CreateThreadScrapFunction_lambda_d82ec403(&writer.write, source);
    writer.pending = true; writer.done = false;
    TESObjectREFR_FindAndWriteStackDataForInventoryItem(manager, &compare, &writer, 0);
    writer.write.Tidy();
}
}   // namespace ns_GameScript_WriteInventoryObj_lambda_d82ec403

// @f4 0x141420800
namespace ns_std_Callable_obj_lambda_2836ae45_0_ApplyX_void_ExtraDataList {
struct Object
{
    void TESObjectREFR_PostKeywordsModified();
};

void ExtraDataList_RemoveKeywordOverride(void* item, void* value);

// Visit callback: applies the captured value to the item, then updates the captured object if any.
struct ApplyVisitor
{
    void std_Callable_obj_lambda_2836ae45_0_ApplyX_void_ExtraDataList(void* item);

    void* value;                    // 0x00
    Object** object;      // 0x08
};

void ApplyVisitor::std_Callable_obj_lambda_2836ae45_0_ApplyX_void_ExtraDataList(void* item)
{
    ExtraDataList_RemoveKeywordOverride(item, value);
    Object* target = *object;
    if (target)
        target->TESObjectREFR_PostKeywordsModified();
}
}   // namespace ns_std_Callable_obj_lambda_2836ae45_0_ApplyX_void_ExtraDataList

// @f4 0x141420880
namespace ns_std_Callable_obj_lambda_ad0c2d3e_0_ApplyX_void_ExtraDataList {
extern "C" void ExtraDataList_AddKeywordOverride(void* self, void* ptr, uint8_t flag);
extern "C" void TESObjectREFR_PostKeywordsModified(void* self);

struct BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void std_Callable_obj_lambda_ad0c2d3e_0_ApplyX_void_ExtraDataList(BGSTESObjectREFRBindings_lambda_ad0c2d3e_operator_call_Struct* self, void* param)
{
    ExtraDataList_AddKeywordOverride(param, self->unk00, 1);
    void* target = *self->unk08;
    if (target != nullptr) {
        TESObjectREFR_PostKeywordsModified(target);
    }
}
}   // namespace ns_std_Callable_obj_lambda_ad0c2d3e_0_ApplyX_void_ExtraDataList

// @f4 0x1414208c0
namespace ns_std_Callable_obj_lambda_c385c76f_0_ApplyX_void_ExtraDataList {
struct ExtraDataList;
struct ChangeTarget;

struct ChangeDispatch
{
    void* lifecycleAndQueryMethods[13];
    void (*markChanged)(ChangeTarget*, uint32_t);
};

struct ChangeTarget
{
    ChangeDispatch* dispatch;
};

struct EntryUpdate
{
    uint8_t value;
    ChangeTarget** target;
};

void ExtraDataList_SetExtraFlag(ExtraDataList* list, uint32_t type, uint8_t value);

void std_Callable_obj_lambda_c385c76f_0_ApplyX_void_ExtraDataList(EntryUpdate* update, ExtraDataList* list)
{
    ExtraDataList_SetExtraFlag(list, 0x20, update->value);
    ChangeTarget* target = *update->target;
    if (target)
        return target->dispatch->markChanged(target, 0x80000000u);
}
}   // namespace ns_std_Callable_obj_lambda_c385c76f_0_ApplyX_void_ExtraDataList

// @f4 0x141420900
namespace ns_std_Callable_obj_lambda_cb557151_0_ApplyX_void_ExtraDataList {
extern "C" void ExtraDataList_AddKeywordOverride(void* self, void* param, uint32_t flags);
extern "C" void TESObjectREFR_PostKeywordsModified(void* self);

struct BGSTESObjectREFRBindings_lambda_cb557151_operator_call_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void std_Callable_obj_lambda_cb557151_0_ApplyX_void_ExtraDataList(BGSTESObjectREFRBindings_lambda_cb557151_operator_call_Struct* self, void* param)
{
    ExtraDataList_AddKeywordOverride(param, self->unk00, 0);
    void* ptr = *self->unk08;
    if (ptr != nullptr) {
        TESObjectREFR_PostKeywordsModified(ptr);
    }
}
}   // namespace ns_std_Callable_obj_lambda_cb557151_0_ApplyX_void_ExtraDataList

// @f4 0x141421690
namespace ns_BGSTESObjectREFRBindings_lambda_d82ec403_ctor_2 {
void BSFixedString_ctor_2(void*);
void* BGSTESObjectREFRBindings_lambda_d82ec403_ctor_2(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BGSTESObjectREFRBindings_lambda_d82ec403_ctor_2

// @f4 0x1414216c0
namespace ns_BSScript_ArrayWrapper_float_ctor_IVirtualMachine {
void BSScript_Variable_Cleanup(void* variable) throw();

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kArrayStart = 10
    };

    void SetArray() { eRawType += kArrayStart; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    void ChangeType(const TypeInfo& arType) throw()
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        void* oldValue = value.p;
        value.p = 0;
        kOld.value.p = oldValue;
        BSScript_Variable_Cleanup(&kOld);
    }

    TypeInfo varType;
    union
    {
        int i;
        void* volatile p;
    } value;
};

struct InitializedVariable : Variable
{
    InitializedVariable() throw()
    {
        varType.uiData = 0;
        varType.eRawType = 0;
    }
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM) throw();

    InitializedVariable kWrappedVar;
};

// src: PC_PDB_2019 0x1414216c0
template <> ArrayWrapper<float>::ArrayWrapper(IVirtualMachine&) throw()
{
    TypeInfo kElementType;
    kElementType.uiData = 0;
    kWrappedVar.value.p = 0;
    kElementType.eRawType = TypeInfo::kFloat;
    TypeInfo kType = kElementType;
    kType.SetArray();
    kWrappedVar.ChangeType(kType);
}
}
}   // namespace ns_BSScript_ArrayWrapper_float_ctor_IVirtualMachine

// @f4 0x141421720
namespace ns_BSScript_ArrayWrapper_float_ctor_BGSTESObjectREFRBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_float_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_float_ctor_BGSTESObjectREFRBindings

// @f4 0x141421750
namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_ctor_IVirtualMachine {
class BGSLocationRefType;

namespace BSScript {

class IVirtualMachine;

// The script type descriptor (8 bytes; non-trivially copyable, so it is
// returned through a hidden pointer).  src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo {
public:
    uint64_t m_uValue;

    TypeInfo(const TypeInfo& aRhs) : m_uValue(aRhs.m_uValue) {}
};

// The script variable: an 8-byte value/type union plus an object pointer.
// src: PC_PDB_2019 (BSScript::Variable)
class Variable {
public:
    Variable() {}

    Variable& operator=(TypeInfo aType);

    union {
        uint64_t m_uValue;   // +0x00
        uint32_t m_eType;    // +0x00 (low dword)
    };
    void* m_pObject;         // +0x08

private:
    void Cleanup();
};

// Installs a new type, releasing whatever value the variable held.  The old
// value is lifted out field by field, interleaved with the new one, so the
// two 8-byte halves are copied in order.
inline Variable& Variable::operator=(TypeInfo aType)
{
    Variable old;
    old.m_uValue = m_uValue;
    m_uValue = aType.m_uValue;
    old.m_pObject = m_pObject;
    m_pObject = 0;
    old.Cleanup();
    return *this;
}

// src: PC_PDB_2019 0x141421750 (BSScript::ArrayWrapper<BGSLocationRefType*>)
template <class T>
class ArrayWrapper : public Variable {
public:
    ArrayWrapper(IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

}

// The array type for this element type, and the release of the old value.
// src: PC_PDB_2019 (their decorated names bind to 0x1413ae9a0 / 0x1426f0960)

template <class T>
BSScript::ArrayWrapper<T>::ArrayWrapper(BSScript::IVirtualMachine& arVM)
{
    m_uValue = 0;
    m_eType = 0;
    m_pObject = 0;

    Variable::operator=(QTypeInfo(arVM));
}

template BSScript::ArrayWrapper<BGSLocationRefType*>::ArrayWrapper(BSScript::IVirtualMachine& arVM);
}   // namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_ctor_IVirtualMachine

// @f4 0x1414217b0
namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_ctor_BGSTESObjectREFRBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_BGSLocationRefType_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_ctor_BGSTESObjectREFRBindings

// @f4 0x1414217e0
namespace ns_BSScript_ArrayWrapper_TESObjectREFR_ctor_IVirtualMachine {
// src: PC_PDB_2019 0x1414217e0
class TESObjectREFR;
namespace BSScript {
class IVirtualMachine;
class TypeInfo { public: union { uint64_t raw; struct { uint32_t type; uint32_t pad; }; }; TypeInfo() { raw = 0; type = 0; } };
class Variable {
public:
    TypeInfo varType;
    uint64_t value;
private:
    void Cleanup();
public:
    void Reset(TypeInfo t) {
        Variable old;
        old.varType = varType;
        varType = t;
        old.value = value;
        value = 0;
        old.Cleanup();
    }
};
template <class T> class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& vm);
};
}

BSScript::Variable* BSScript_ArrayWrapper_TESObjectREFR_ctor_IVirtualMachine(BSScript::Variable* self, BSScript::IVirtualMachine& arVM) {
    self->varType.raw = 0;
    self->varType.type = 0;
    self->value = 0;
    self->Reset(BSScript::ArrayWrapper<TESObjectREFR*>::QTypeInfo(arVM));
    return self;
}
}   // namespace ns_BSScript_ArrayWrapper_TESObjectREFR_ctor_IVirtualMachine

// @f4 0x141421840
namespace ns_BSScript_ArrayWrapper_TESObjectREFR_ctor_BGSTESObjectREFRBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_TESObjectREFR_ctor_BGSTESObjectREFRBindings(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_TESObjectREFR_ctor_BGSTESObjectREFRBindings

// @f4 0x141421870
namespace ns_BSScrapArray_BGSLocationRefType_ctor {
class BGSLocationRefType;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSLocationRefType*>: a BSTArray<BGSLocationRefType*, BSScrapArrayAllocator>.
class BGSLocationRefTypePtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSLocationRefTypePtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSLocationRefTypePtrScrapArray* BGSLocationRefTypePtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSLocationRefType*));
    return this;
}
}   // namespace ns_BSScrapArray_BGSLocationRefType_ctor

// @f4 0x1414218e0
namespace ns_BSScrapArray_BGSComponent_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BGSComponent_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BGSComponent_ctor
