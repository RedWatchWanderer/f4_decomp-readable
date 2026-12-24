// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <new>

// @f4 0x140fba9c0
namespace ns_lambda_3917b636_operator_call_Hazard {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_Hazard(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Hazard

// @f4 0x140fbaa10
namespace ns_lambda_4b841932_operator_call_Hazard {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Hazard(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_Hazard

// @f4 0x140fbaa60
namespace ns_SpawnData_InheritAndScale {
struct Info {
    uint8_t unk00[0x14];
    uint32_t flags;
};

struct Self {
    void* entry;
    uint8_t unk08[0x38];
    float field40;
    float field44;
    float field48;
};

struct Object {
    uint8_t unk00[0x70];
    uint32_t flags;
};

Info* BGSHazard_GetData(void* entry);
int MagicItem_GetLongestDuration(void* arg);
int MagicItem_GetLargestArea(void* arg);

void SpawnData_InheritAndScale(Self* self, void* arg, Object* mod, bool flag, float multiplier)
{
    if (self->entry != 0 && arg != 0)
    {
        void* entry = self->entry;
        Info* info = BGSHazard_GetData(entry);
        if (((uint8_t)(info->flags >> 1) & 1) != 0)
            self->field40 = (float)MagicItem_GetLongestDuration(arg);

        info = BGSHazard_GetData(self->entry);
        if (((uint8_t)(info->flags >> 3) & 1) != 0)
            self->field44 = (float)MagicItem_GetLargestArea(arg);

        if (flag && mod != 0)
        {
            if (((uint8_t)(mod->flags >> 0x16) & 1) != 0)
                self->field40 = multiplier * self->field40;
            if (((uint8_t)(mod->flags >> 0x15) & 1) != 0)
                self->field48 = multiplier * self->field48;
        }
    }
}
}   // namespace ns_SpawnData_InheritAndScale

// @f4 0x140fbab40
namespace ns_Hazard_Manager_Add {
// addr: 0x140fbab40
// src: PC_PDB_2019 0x140fbab40 (Hazard::Manager::Add)

// The engine's per-thread memory context, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) unsigned int etMemContextS_2;

// The value a pointer handle holds when it names nothing.
extern const unsigned int BSUntypedPointerHandle_21_5_hNull;

// A handle to one hazard: only the number the handle manager gave it.
// src: PC_PDB_2019 (BSPointerHandle<Hazard>)
class HazardHandle
{
public:
    HazardHandle();

    unsigned int handle;
};

// The engine's dynamic array of hazard handles over the heap allocator:
// the allocator's block comes first, then the count.
class HazardHandleArray
{
public:
    unsigned int Find(const HazardHandle& arItem) const
    {
        unsigned int uiIndex = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < base.size && uiIndex == static_cast<unsigned int>(-1); ++i)
        {
            if (static_cast<HazardHandle*>(allocator.data)[i].handle == arItem.handle)
                uiIndex = i;
        }
        return uiIndex;
    }

    void Push(const HazardHandle& arItem)
    {
        unsigned int uiAdded = base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity,
            sizeof(HazardHandle));
        if (uiAdded != static_cast<unsigned int>(-1))
        {
            HazardHandle* pItem =
                &static_cast<HazardHandle*>(allocator.data)[uiAdded];
            if (pItem)
                pItem->handle = arItem.handle;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A hazard reference: the form part, then the handle-counted part.
// src: PC_PDB_2019 (Hazard)
class Hazard_140fbab40
{
public:
    unsigned char formData[0x20];    // 0x00
    void* pRefObjectVtable;          // 0x20
    unsigned int uiRefCount;         // 0x28
};

// The hazard manager.
// src: PC_PDB_2019 (Hazard::Manager)
class HazardManager
{
public:
    void Hazard_Manager_Add(Hazard_140fbab40* apHazard);

    void* pUnk00;                                // 0x00
    HazardHandleArray listData;        // 0x08
};

// Creates a handle for a hazard through its handle manager.
// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Hazard>::CreateHandle)
HazardHandle BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(Hazard_140fbab40* apHazard);

// Sets the thread's memory context until it is put back.
// src: reasoned name
class ThreadMemoryContextScope
{
public:
    explicit ThreadMemoryContextScope(unsigned int aContext)
        : m_savedContext(etMemContextS_2) { etMemContextS_2 = aContext; }
    void Leave() { etMemContextS_2 = m_savedContext; }

private:
    unsigned int m_savedContext;
};

// Registers a hazard with the manager: it takes a handle for the hazard and puts it in the list, once.
// src: PC_PDB_2019 0x140fbab40
void HazardManager::Hazard_Manager_Add(Hazard_140fbab40* apHazard)
{
    ThreadMemoryContextScope contextScope(0x5B);
    if (apHazard && (apHazard->uiRefCount & 0x3FF) != 0)
    {
        HazardHandle hHandle = BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(apHazard);
        const HazardHandle hCopy = hHandle;
        if (hCopy.handle != BSUntypedPointerHandle_21_5_hNull &&
            listData.Find(hCopy) == static_cast<unsigned int>(-1))
            listData.Push(hCopy);
    }
    contextScope.Leave();
}
}   // namespace ns_Hazard_Manager_Add

// @f4 0x140fbac50
namespace ns_Hazard_Manager_Remove {
// src: RTTI and modding community
class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t GetRefCount() const { return NiRefObject::GetRefCount() & 0x3FF; }
};

// src: PC_PDB_2019 base of Hazard
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 0x140fbac50
class Hazard : public TESObjectREFR
{
public:
    class Manager;
};

// src: PC_PDB_2019 0x140c5ee30
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned name for the encoded handle
};

// src: PC_PDB_2019 0x140c5ee30
template <class T, class UntypedHandle>
class BSPointerHandle
{
public:
    explicit BSPointerHandle(uint32_t value) { handle.value = value; }
    bool operator==(const BSPointerHandle& other) const
    {
        return handle.value == other.handle.value;
    }

private:
    UntypedHandle handle; // src: reasoned name for handle storage
};

class HandleManager; // src: PC_PDB_2019 0x140c5ee30

// src: PC_PDB_2019 0x140c5ee30
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object) throw(); // Q14: The scoped memory context has no exception cleanup.
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140fbac50
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140fbac50
struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Policy>
struct BSTSingletonSDM
{
    bool singletonInitialized; // src: reasoned name for singleton state
};

// src: PC_PDB_2019 0x140fbac50
class Hazard::Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Remove(Hazard* apHazard);

private:
    // src: reasoned name for the bounds-checked array removal
    void RemoveAt(uint32_t index)
    {
        if (index < listData.size)
            RemoveAtChecked(index);
    }

    // src: PC_PDB_2019 0x140fbb120
    void RemoveAtChecked(uint32_t index) throw(); // Q14: The scoped memory context has no exception cleanup.
    BSTArray<BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> listData;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: reasoned name for the handle lookup with a null-handle fallback
template <class T>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetPointerHandle(T* object)
{
    if (object->BSHandleRefObject::GetRefCount() == 0)
        return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
}

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Key>
struct ArrayEqualFunctor
{
    bool operator()(const Element& element, const Key& key) const
    {
        const Element listedHandle = element;
        const Element& keyHandle = GetPointerHandle(key);
        return keyHandle == listedHandle;
    }
};

// src: PC_PDB_2019 0x140fbcce0
template <class Element, class Equal, class Allocator, class Key>
inline uint32_t Find(const BSTArray<Element, Allocator>& array, const Key& key,
                     uint32_t start, const Equal& equal)
{
    const uint32_t count = array.size;
    uint32_t foundIndex = UINT32_MAX;
    for (uint32_t index = start; index < count && foundIndex == UINT32_MAX; ++index)
    {
        if (equal(array[index], key))
            foundIndex = index;
    }
    return foundIndex;
}

// src: PC_PDB_2019 0x140fbac50
void Hazard::Manager::Remove(Hazard* apHazard)
{
    AutoMemContext memoryContext(0x5B);
    if (apHazard)
    {
        typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;
        RemoveAt(Find(listData, apHazard, 0, ArrayEqualFunctor<HazardHandle, Hazard*>()));
    }
}
}   // namespace ns_Hazard_Manager_Remove

// @f4 0x140fbadc0
namespace ns_Hazard_Manager_Update_void {
extern float appTimer_fDelta;
void Hazard_Manager_Update_float(void*, float);

void Hazard_Manager_Update_void(void* apArg1)
{
    Hazard_Manager_Update_float(apArg1, appTimer_fDelta);
}
}   // namespace ns_Hazard_Manager_Update_void

// @f4 0x140fbb120
namespace ns_Hazard_Manager_RemoveAtChecked {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS_2;

// Releases the sound handle held by one element.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy(uint32_t* pHandle);

// One 4-byte array element.  src: reasoned name
struct Element {
    uint32_t m_uHandle;   // +0x00
};

// The array: data at +0x08, capacity at +0x10, size at +0x18.
// src: reasoned name
struct ElementArray {
    uint8_t m_pad00[0x08];
    BSTArrayHeapAllocator m_kAllocator;   // +0x08
    BSTArrayBase m_kBase;                 // +0x18
};

// Saves the thread's allocation tag for the duration of the call.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Erases the element at the given index, compacting the tail.
// src: reasoned name
void Hazard_Manager_RemoveAtChecked(ElementArray* self, uint32_t index)
{
    TagScope scope;
    scope.savedTag = etMemContextS_2;
    etMemContextS_2 = 0x5b;

    BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy(&((Element*)self->m_kAllocator.data)[index].m_uHandle);

    uint32_t size = self->m_kBase.size;
    uint32_t count = 1;
    uint32_t remaining = size - index - 1;
    if (remaining < count)
        count = remaining;

    self->m_kBase.MoveItems(self->m_kAllocator.data, index, size - count, count,
                            sizeof(Element));
    --self->m_kBase.size;

    etMemContextS_2 = scope.savedTag;
}
}   // namespace ns_Hazard_Manager_RemoveAtChecked

// @f4 0x140fbb1d0
namespace ns_operator_eq_BSPointerHandle_Hazard_BSUntypedPointerHandle_21_5_Hazard {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool operator_eq_BSPointerHandle_Hazard_BSUntypedPointerHandle_21_5_Hazard(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_21_5_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace ns_operator_eq_BSPointerHandle_Hazard_BSUntypedPointerHandle_21_5_Hazard

// @f4 0x140fbb230
namespace ns_Hazard_ctor_void {
// src: RTTI (??_7Hazard@@6B... secondary vftables at 0x142d56e50..0x142d56fb8) —
// default constructor of the Hazard reference object.

extern "C" void TESObjectREFR_ctor(void* self);

extern "C" char Hazard_vftable[];  // ??_7Hazard@@6B@
extern "C" char Hazard_vftable_2[];  // ??_7Hazard@@6BBSHandleRefObject@@@
extern "C" char Hazard_vftable_3[];  // ??_7Hazard@@6B?$BSTEventSink@UBSActiveGraphIfInactiveEvent@@@@@
extern "C" char Hazard_vftable_4[];  // ??_7Hazard@@6B?$BSTEventSink@UBSAnimationGraphEvent@@@@@
extern "C" char Hazard_vftable_5[];  // ??_7Hazard@@6B?$BSTEventSink@UEvent@BGSInventoryListEvent@@@@@
extern "C" char Hazard_vftable_6[];  // ??_7Hazard@@6BIAnimationGraphManagerHolder@@@
extern "C" char Hazard_vftable_7[];  // ??_7Hazard@@6BIKeywordFormBase@@@
extern "C" char Hazard_vftable_8[];  // ??_7Hazard@@6BActorValueOwner@@@

struct Hazard
{
    void* m_pVtable;              // 0x00 primary vftable
    uint8_t m_auPad08[0x12];      // 0x08
    uint8_t m_uFormSubtype;       // 0x1a
    uint8_t m_auPad1b[0x05];      // 0x1b
    void* m_pVtableHandleRef;     // 0x20 BSHandleRefObject
    uint8_t m_auPad28[0x08];      // 0x28
    void* m_pVtableSinkActive;    // 0x30 BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* m_pVtableSinkAnim;      // 0x38 BSTEventSink<BSAnimationGraphEvent>
    void* m_pVtableSinkInventory; // 0x40 BSTEventSink<BGSInventoryListEvent::Event>
    void* m_pVtableAnimHolder;    // 0x48 IAnimationGraphManagerHolder
    void* m_pVtableKeywordForm;   // 0x50 IKeywordFormBase
    void* m_pVtableActorValue;    // 0x58 ActorValueOwner
    uint8_t m_auPad60[0x110 - 0x60];
    void* m_p110;                 // 0x110
    void* m_p118;                 // 0x118
    void* m_p120;                 // 0x120
    void* m_p128;                 // 0x128
    void* m_p130;                 // 0x130
    void* m_p138;                 // 0x138
    int32_t m_i140;               // 0x140
    uint8_t m_u144;               // 0x144
    uint8_t m_u145;               // 0x145
    uint8_t m_auPad146[2];        // 0x146
    int32_t m_i148;               // 0x148
    uint8_t m_auTail[4];          // 0x14c

    Hazard();
};

Hazard::Hazard()
{
    TESObjectREFR_ctor(this);

    m_pVtable = Hazard_vftable;
    m_pVtableHandleRef = Hazard_vftable_2;
    m_pVtableSinkActive = Hazard_vftable_3;
    m_pVtableSinkAnim = Hazard_vftable_4;
    m_pVtableSinkInventory = Hazard_vftable_5;
    m_pVtableAnimHolder = Hazard_vftable_6;
    m_pVtableKeywordForm = Hazard_vftable_7;
    m_pVtableActorValue = Hazard_vftable_8;

    m_p110 = 0;
    m_p118 = 0;
    m_p120 = 0;
    m_p128 = 0;
    m_p130 = 0;
    m_p138 = 0;
    m_u144 = 0;
    m_u145 = 0;
    {
        int32_t& none = m_i140;
        none = -1;
    }
    m_i148 = 0;
    m_uFormSubtype = 0x49;
}
}   // namespace ns_Hazard_ctor_void

// @f4 0x140fbb430
namespace ns_Hazard_dtor {
// addr: 0x140fbb430
// src: PC_PDB_2019 0x140fbb430
// src: public symbol name, PC_PDB_2019 0x140fbb430 (Hazard destructor)

extern void* Hazard_vftable[];   // Hazard vftable for TESForm
extern void* Hazard_vftable_2[];   // Hazard vftable for BSHandleRefObject
extern void* Hazard_vftable_3[];   // Hazard vftable for BSTEventSink of BSActiveGraphIfInactiveEvent
extern void* Hazard_vftable_4[];   // Hazard vftable for BSTEventSink of BSAnimationGraphEvent
extern void* Hazard_vftable_5[];   // Hazard vftable for BSTEventSink of BGSInventoryListEvent
extern void* Hazard_vftable_6[];   // Hazard vftable for IAnimationGraphManagerHolder
extern void* Hazard_vftable_7[];   // Hazard vftable for IKeywordFormBase
extern void* Hazard_vftable_8[];   // Hazard vftable for ActorValueOwner

// BSResource::EntryBase
struct EntryBase_140fbb430;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase_140fbb430* apEntry) throw();

// BSResource::EntryQueue
struct EntryQueue_140fbb430
{
    EntryBase_140fbb430* pHead;
    EntryBase_140fbb430* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_BGSDeferredPathHelper(EntryBase_140fbb430* apEntry) throw();
};

// BSResource::EntryDB for models
struct EntryDB_140fbb430
{
    uint8_t pad00000[0x88700];
    EntryQueue_140fbb430 queues[512];
    uint32_t uiQueueIndex;
};

extern EntryDB_140fbb430* BSTSingletonSDMBase_pinstanceS_4;

// BSResource::RHandleType
struct RHandle
{
    EntryBase_140fbb430* pEntry;

    ~RHandle()
    {
        EntryBase_140fbb430* pOld = pEntry;
        if (pOld)
        {
            EntryDB_140fbb430* pDB = BSTSingletonSDMBase_pinstanceS_4;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((EntryQueue_140fbb430*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_BGSDeferredPathHelper(pOld);
            }
        }
    }
};

// NiRefObject
struct NiRefObject_140fbb430
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

// NiPointer
struct NiPointer_140fbb430
{
    NiRefObject_140fbb430* m_pObject;

    ~NiPointer_140fbb430()
    {
        NiRefObject_140fbb430* pObject = m_pObject;
        if (pObject != 0)
        {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (lNewCount == 0)
                pObject->DeleteThis();
        }
    }
};

// TESObjectREFR
struct TESObjectREFR_140fbb430
{
    void* vftable;          // 0x00
    char pad08[0x18];
    void* vftable20;        // 0x20
    char pad28[0x8];
    void* vftable30;        // 0x30
    void* vftable38;        // 0x38
    void* vftable40;        // 0x40
    void* vftable48;        // 0x48
    void* vftable50;        // 0x50
    void* vftable58;        // 0x58
    char pad60[0x110 - 0x60];

    // destructor
    void TESObjectREFR_dtor() throw();
};

// Hazard
struct Hazard_140fbb430 : TESObjectREFR_140fbb430
{
    RHandle spArt;            // 0x110
    uint32_t hOwner;                    // 0x118
    float fAge;                         // 0x11c
    float fLifetime;                    // 0x120
    float fTargetTimer;                 // 0x124
    float fRadius;                      // 0x128
    float fMagnitude;                   // 0x12c
    void* pHazard;                      // 0x130
    NiPointer_140fbb430 spLight;        // 0x138

    void Hazard_dtor();
};

void Hazard_140fbb430::Hazard_dtor()
{
    vftable = Hazard_vftable;
    vftable20 = Hazard_vftable_2;
    vftable30 = Hazard_vftable_3;
    vftable38 = Hazard_vftable_4;
    vftable40 = Hazard_vftable_5;
    vftable48 = Hazard_vftable_6;
    vftable50 = Hazard_vftable_7;
    vftable58 = Hazard_vftable_8;
    spLight.~NiPointer_140fbb430();
    spArt.~RHandle();
    TESObjectREFR_dtor();
}
}   // namespace ns_Hazard_dtor

// @f4 0x140fbb810
namespace ns_Hazard_Kill {
uint64_t TaskQueueInterface_QueueKillHazard(uint64_t, uint64_t);

extern uint64_t TaskQueueInterface_pInstance;

void Hazard_Kill(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x148);
    if ((static_cast<uint8_t>((value1 >> 3)) & 1) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x148) = (value1 | 8);
    const uint64_t value3 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueKillHazard(value3, arg1);
    return;
}
}   // namespace ns_Hazard_Kill

// @f4 0x140fbb8d0
namespace ns_Hazard_Release3DRelatedData {
class ProcessLists;
class HazardCell;

// src: reasoned layout from this function: the hazard's 3D node (slot 4 gives its controller)
class HazardNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void* v04();
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function; slot 140 gives its 3D node
class HazardView {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual HazardNode* v140();

    uint8_t unk008[0xb0];
    void* unkB8;          // B8 (its cell data)
    uint8_t unk0C0[0x80];
    uint8_t sound[8];     // 140 (a BSSoundHandle)
};

extern ProcessLists* TaskQueueInterface_pInstance;                          // the process lists (modding-community name)
void TESObjectREFR_Release3DRelatedData(HazardView* hazard);                      // the base reference's step
bool TESObjectREFR_HasAddonFlags(void* controller);                        // whether the controller is active
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* controller);                        // stops the controller
void TaskQueueInterface_QueueDetachHazardLight(ProcessLists* lists, HazardView* hazard); // removes the hazard from the lists
void BSSoundHandle_Stop(void* sound);                             // releases the sound handle (declared as in this unit)
HazardCell* TESObjectCELL_GetPortalGraph(void* data);                       // the hazard's cell
void BSPortalGraph_DetachAlwaysRenderChild(HazardCell* cell, HazardNode* node);      // detaches the node from the cell

// src: RTTI (slot 135 of Hazard's vtable); the function's name is not known. Runs the base step; with a 3D node,
// stops its active controller, removes the hazard from the process lists, releases its sound and detaches the node
// from its cell.
void Hazard_Release3DRelatedData(HazardView* hazard)
{
    TESObjectREFR_Release3DRelatedData(hazard);
    HazardNode* node = hazard->v140();
    if (node) {
        void* controller = node->v04();
        if (controller && TESObjectREFR_HasAddonFlags(controller)) {
            TESObjectREFR_RemoveMasterParticleAddonNodes(controller);
        }
        TaskQueueInterface_QueueDetachHazardLight(TaskQueueInterface_pInstance, hazard);
        BSSoundHandle_Stop(hazard->sound);
        if (hazard->unkB8) {
            HazardCell* cell = TESObjectCELL_GetPortalGraph(hazard->unkB8);
            if (cell) {
                BSPortalGraph_DetachAlwaysRenderChild(cell, node);
            }
        }
    }
}
}   // namespace ns_Hazard_Release3DRelatedData

// @f4 0x140fbb980
namespace ns_Hazard_Update {
extern "C" bool Hazard_CheckInit3D(void* self);
extern "C" void TaskQueueInterface_QueueUpdateHazardLight(void* queue, void* hazard, float delta);
extern "C" void Hazard_Kill(void* self);
extern "C" void Hazard_FindTargets(void* self);
extern "C" void* TaskQueueInterface_pInstance;

union HazardFlags {
    uint32_t raw;
    struct {
        uint32_t bit0 : 1;
        uint32_t bit1 : 1;
        uint32_t rest : 30;
    } bits;
};

struct Hazard {
    char pad0[0x10];
    uint32_t flags10;
    char pad1[0xa4];
    void* pParentCell;
    char pad2[0x5c];
    float fAge;
    float fLifetime;
    float fTargetTimer;
    char pad3[8];
    void* pHazard;
    char pad4[0x10];
    HazardFlags flags;

    inline bool IsBit1() const { return (flags.raw >> 1) & 1; }
    inline bool IsFlag20() const { return (flags10 >> 5) & 1; }
};

struct VTable {
    char gap[0x140];
    void (*Virtual)(void* self, bool arg);
};

// src: PC_PDB_2019 0x140fbb980
void Hazard_Update(Hazard* self, float afDelta)
{
    if (!Hazard_CheckInit3D(self))
        return;

    if (self->IsBit1()) {
        if (self->IsFlag20())
            return;
        VTable* vt = *(VTable**)self;
        vt->Virtual(self, true);
        return;
    }

    TaskQueueInterface_QueueUpdateHazardLight(TaskQueueInterface_pInstance, self, afDelta);

    if ((bool)(self->flags.raw & 1)) {
        self->fAge += afDelta;
        if (self->fAge > self->fLifetime)
            self->flags.bits.bit1 = 1;
        return;
    }

    if (self->fLifetime > 0.0f && !(self->fLifetime >= self->fAge))
        Hazard_Kill(self);

    float delta = afDelta;
    self->fAge = delta + self->fAge;
    self->fTargetTimer = delta + self->fTargetTimer;

    if (!(self->fTargetTimer >= *(float*)((char*)self->pHazard + 0xd0)))
        return;

    void* cell = self->pParentCell;
    if (!cell)
        return;
    if (*(uint8_t*)((char*)cell + 0x44) != 8)
        return;
    self->fTargetTimer = 0.0f;
    Hazard_FindTargets(self);
}
}   // namespace ns_Hazard_Update

// @f4 0x140fbbab0
namespace ns_Hazard_GetAllowPromoteToPersistent {
class Hazard;

bool Hazard_GetAllowPromoteToPersistent(const Hazard*)
{
    return false;
}
}   // namespace ns_Hazard_GetAllowPromoteToPersistent

// @f4 0x140fbbac0
namespace ns_Hazard_InitItemImpl {
uint64_t TESObjectREFR_InitItemImpl();
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t Hazard_Manager_Add(uint64_t, uint64_t);

extern unsigned char BGSHazard_RTTI_Type_Descriptor[];
extern unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_264;

uint64_t Hazard_InitItemImpl(uint64_t arg1)
{
    TESObjectREFR_InitItemImpl();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t callResult2 = RTDynamicCast(value2, 0, reinterpret_cast<uintptr_t>(TESBoundObject_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSHazard_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x120) = 0xbf800000u;
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = callResult2;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(callResult2 + 0xc4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x128) = value6;
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_264;
    return Hazard_Manager_Add(value8, arg1);
}
}   // namespace ns_Hazard_InitItemImpl

// @f4 0x140fbbb30
namespace ns_Hazard_SaveGame {
extern "C" unsigned char DAT_f4d_fold[];

class TESForm;
struct Actor;
struct BGSSaveGameBuffer;
struct BGSSaveFormBuffer;
struct BGSSaveLoadFormHeader;
struct TESObjectREFR;
struct Hazard;

extern "C" void TESObjectREFR_SaveGame(void* self, void* buffer);              // TESObjectREFR::SaveGame
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, unsigned int size);       // ExpandBuffer
extern "C" __declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* handle, void* pointer);           // GetSmartPointer

struct BSIntrusiveRefCounted {
    virtual void Destroy();
    virtual void ReleaseRef();
    volatile long refCount;
    void DecRefCount() {
        const uint32_t previous = static_cast<uint32_t>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((previous & 0x3ffu) == 0) {
            ReleaseRef();
        }
    }
};

class TESForm {
public:
    uint8_t padding[0x20];
    BSIntrusiveRefCounted refObj;
};

struct Actor : TESForm {};

struct BSPointerHandleValue {
    uint32_t value;
};

struct NiPointerActor {
    Actor* ptr;
    NiPointerActor() : ptr(0) {}
};

struct BGSSaveGameBuffer {
    void* vftable;
    void* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

    void SaveFormID(const TESForm* form, unsigned int flags);

    void WriteFloat(float value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *(float*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }

    void WriteUInt(unsigned int value) {
        const unsigned int end = iBufferPosition + 4;
        if (end > iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(this, end);
        }
        *(unsigned int*)((char*)Buffer + iBufferPosition) = value;
        iBufferPosition = end;
    }
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer {
    BGSSaveLoadFormHeader* Header;
    TESForm* pForm;
};

struct BGSSaveLoadFormHeader {
    uint8_t data[16];
};

struct TESObjectREFR {
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    uint8_t padding[0x108];
};

struct Hazard : TESObjectREFR {
    uint64_t hHazardDBHandle;
    BSPointerHandleValue hOwnerActor;
    float fAge;
    float fLifetime;
    float fTargetTimer;
    float fRadius;
    float fMagnitude;
    TESForm* pHazard;
    uint8_t padding2[0x10];
    unsigned int uiFlags;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer); // src: PC_PDB_2019 0x140fbbb30
};

void Hazard::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) // src: PC_PDB_2019 0x140fbbb30
{
    BGSSaveGameBuffer* buffer = 0;
    if (&DAT_f4d_fold) { buffer = (BGSSaveGameBuffer*)apSaveGameBuffer; }
    TESObjectREFR_SaveGame(this, apSaveGameBuffer);
    buffer->WriteFloat(fAge);
    buffer->WriteFloat(fLifetime);
    buffer->WriteFloat(fTargetTimer);
    buffer->WriteFloat(fRadius);
    buffer->WriteFloat(fMagnitude);
    buffer->WriteUInt(uiFlags);
    buffer->SaveFormID(pHazard, 0);

    BSPointerHandleValue handle = hOwnerActor;
    NiPointerActor pointer;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &pointer);
    Actor* owner = pointer.ptr;
    buffer->SaveFormID(owner, 0);
    if (owner) {
        owner->refObj.DecRefCount();
    }
}
}   // namespace ns_Hazard_SaveGame

// @f4 0x140fbbcc0
namespace ns_Hazard_LoadGame {
class BGSHazard : public TESForm
{
};

struct LoadSource;

void BGSLoadGameBuffer_LoadDataEndian(LoadSource* a_source, void* a_buffer, unsigned int a_size, unsigned int a_elementSize);
bool BGSLoadGameBuffer_LoadFormID(LoadSource* a_source, unsigned int* a_formID);
TESForm* TESForm_GetFormByNumericID(unsigned int a_formID);
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(LoadSource* a_source, void* a_data);

// Reads a form ID and looks the form up as the wanted type.
template <class T>
inline void LoadFormPointer(LoadSource* a_source, T** a_form)
{
	unsigned int formID = 0;
	BGSLoadGameBuffer_LoadFormID(a_source, &formID);
	*a_form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
}

struct HazardRecord;

void TESObjectREFR_LoadGame(HazardRecord* a_record, LoadSource* a_source);

// The base part (loaded by TESObjectREFR_LoadGame) to +0x118, then a part loaded last, six values and the hazard form.
struct HazardRecord
{
	uint64_t   unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t   unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t   unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t   unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t   unk100, unk108, unk110;                                          // 100-117
	uint32_t   m_data118;   // 118
	uint32_t   m_value11C;  // 11C
	uint32_t   m_value120;  // 120
	uint32_t   m_value124;  // 124
	uint32_t   m_value128;  // 128
	uint32_t   m_value12C;  // 12C
	BGSHazard* m_hazard;    // 130
	uint64_t   unk138;      // 138
	uint64_t   unk140;      // 140
	uint32_t   m_value148;  // 148

	void Hazard_LoadGame(LoadSource* a_source);
};

void HazardRecord::Hazard_LoadGame(LoadSource* a_source)
{
	TESObjectREFR_LoadGame(this, a_source);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value11C, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value120, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value124, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value128, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value12C, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(a_source, &m_value148, 4, 4);
	LoadFormPointer(a_source, &m_hazard);
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(a_source, &m_data118);
}
}   // namespace ns_Hazard_LoadGame

// @f4 0x140fbbdd0
namespace ns_Hazard_FinishLoadGame {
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
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_264;
extern unsigned __int64 TaskQueueInterface_pInstance;
void Hazard_Manager_Add(unsigned __int64, Object*);
void TaskQueueInterface_QueueAttachHazardLight(unsigned __int64, Object*);
void Hazard_StartSounds(Object*);

void Hazard_FinishLoadGame(Object* apThis)
{
	Hazard_Manager_Add(BSTSingletonSDMBase_pinstanceS_264, apThis);
	unsigned int v0 = apThis->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	TaskQueueInterface_QueueAttachHazardLight(TaskQueueInterface_pInstance, apThis);
	Hazard_StartSounds(apThis);
	return;
	}
	}
	apThis->V135();
}
}   // namespace ns_Hazard_FinishLoadGame

// @f4 0x140fbbe30
namespace ns_Hazard_Revert {
extern int BSUntypedPointerHandle_21_5_hNull;  // a global value each hazard starts from (read once per reset)

// src: modding community (Gamebryo NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class HazardRefObject {
public:
    virtual ~HazardRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: modding community (Gamebryo NiPointer: assignment releases the old object)
struct HazardRefPointer {
    HazardRefObject* object;

    HazardRefPointer& operator=(HazardRefObject* other)
    {
        if (object != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            HazardRefObject* old = object;
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVHazard@@, a TESObjectREFR); fields from this function
struct HazardView {
    uint8_t unk000[0x118];
    int unk118;                  // 118
    uint32_t unk11C[4];          // 11C
    uint32_t unk12C;             // 12C
    uint8_t unk130[8];
    HazardRefPointer unk138;     // 138 (a reference-counted pointer)
    uint8_t unk140[8];           // 140
    uint32_t unk148;             // 148
};

void TESObjectREFR_Revert(HazardView* hazard);  // the same slot of the base reference class
void BSSoundHandle_Stop(void* field);         // resets the member at +0x140

// src: RTTI (slot 21 of Hazard's vtable); the function's name is not known. It runs the base reference's version,
// then clears the hazard's own state: the value at +0x118 from a global, the block at +0x11C, the counter at +0x148,
// the reference-counted pointer at +0x138, and the member at +0x140.
void Hazard_Revert(HazardView* hazard)
{
    TESObjectREFR_Revert(hazard);
    hazard->unk118 = BSUntypedPointerHandle_21_5_hNull;
    hazard->unk11C[0] = 0;
    hazard->unk11C[1] = 0;
    hazard->unk11C[2] = 0;
    hazard->unk11C[3] = 0;
    hazard->unk12C = 0;
    hazard->unk148 = 0;
    hazard->unk138 = 0;
    BSSoundHandle_Stop(hazard->unk140);
}
}   // namespace ns_Hazard_Revert

// @f4 0x140fbbea0
namespace ns_Hazard_ProcessEvent {
extern void* FixedStrings_strEndAnim; // the watched object

struct Hazard_ProcessEvent_Event
{
    uint64_t unk00;
    void*    source; // 0x08
};

// Reasoned: an event sink: flags this object when the event comes from the watched object; continues.
struct Hazard_ProcessEvent_Sink
{
    int32_t Hazard_ProcessEvent(const Hazard_ProcessEvent_Event* event);

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

int32_t Hazard_ProcessEvent_Sink::Hazard_ProcessEvent(const Hazard_ProcessEvent_Event* event)
{
    if (event->source == FixedStrings_strEndAnim)
        flags |= 2;
    return 0;
}
}   // namespace ns_Hazard_ProcessEvent

// @f4 0x140fbbec0
namespace ns_Hazard_SetActorCause {
// Sets the hazard's actor cause: its owner becomes the cause's actor (the null handle without a cause), then the cause is set as on any reference.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// Handles after CommonLibF4 BSPointerHandle.h.
class Actor;

class BSUntypedPointerHandle
{
public:
    uint32_t _handle;
};

template <class T>
class BSPointerHandle
{
public:
    BSPointerHandle& operator=(BSPointerHandle other)
    {
        _handle = other._handle;
        return *this;
    }

    BSUntypedPointerHandle _handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle

// src: RTTI (ActorCause); the actor field is named in our own words
class ActorCause
{
public:
    ActorHandle actor;   // 000
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    void SetActorCause(ActorCause* cause);   // TESObjectREFR's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)
};

// src: RTTI (Hazard); ownerActor after CommonLibF4 TESObjectREFRs.h
class Hazard : public TESObjectREFR
{
public:
    void SetActorCause(ActorCause* cause);

    unsigned char unknown008[0x110];
    ActorHandle ownerActor;   // 118
};

void Hazard::SetActorCause(ActorCause* cause)
{
    if (cause)
        ownerActor = cause->actor;
    else
        ownerActor = BSUntypedPointerHandle_21_5_hNull;
    TESObjectREFR::SetActorCause(cause);
}
}   // namespace ns_Hazard_SetActorCause

// @f4 0x140fbbef0
namespace ns_Hazard_AttachLight {
// src: PC_PDB_2019 0x140fbbef0

class NiAVObject {
public:
    virtual void Unk0();
    virtual void Unk1();
    volatile long refCount;
    uint8_t pad[8];
};
extern "C" NiAVObject* TESObjectLIGH_GenDynamic(void* self, void* refr, void* parent, bool a, bool b, bool c, void* light, float f, bool d);

class Hazard {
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
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiAVObject* GetLight();
    uint8_t pad[0x128];
    void* field130;
    NiAVObject* field138;
    void AttachLight();
};

void Hazard::AttachLight()
{
    NiAVObject* obj = GetLight();
    if (obj == nullptr) return;
    void* lightdata = *(void**)((uint8_t*)field130 + 0xe0);
    if (lightdata == nullptr) return;
    NiAVObject* result = TESObjectLIGH_GenDynamic(lightdata, this, obj, true, true, false, nullptr, 0.0f, false);
    NiAVObject* old = field138;
    if (old != result) {
        if (result) _InterlockedIncrement(&result->refCount);
        field138 = result;
        if (old) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void* ovt = *(void**)old;
                ((void (*)(NiAVObject*))((void**)ovt)[1])(old);
            }
        }
    }
}
}   // namespace ns_Hazard_AttachLight

// @f4 0x140fbbf90
namespace ns_Hazard_UpdateLight {
struct ControllerOwner;
struct TimedTarget;
struct TimedController;

void TESObjectLIGH_Update_NiPointer_NiLight_TESObjectREFR_float(void* handler, TimedTarget** target, TimedController* controller, float delta);
void TaskQueueInterface_QueueDetachHazardLight(void* manager, TimedController* controller);

extern void* TaskQueueInterface_pInstance;

// Owner object: only the handler pointer at +0xE0 is used here.
struct ControllerOwner {
    void* Handler() const { return *(void* const*)((const char*)this + 0xE0); }
};

// Target object: only the countdown at +0x144 is used here.
struct TimedTarget {
    float& Remaining() { return *(float*)((char*)this + 0x144); }
};

// Controller: owner at +0x130, target at +0x138, flags at +0x148.
struct TimedController {
    ControllerOwner* Owner() const { return *(ControllerOwner* const*)((const char*)this + 0x130); }
    TimedTarget** TargetSlot() { return (TimedTarget**)((char*)this + 0x138); }
    uint8_t Flags() const { return *((const uint8_t*)this + 0x148); }

    void Hazard_UpdateLight(float delta);
};

// Counts the target's timer down while bit 0 is set and notifies the manager when it runs out; otherwise hands
// the target to the owner's handler.
void TimedController::Hazard_UpdateLight(float delta)
{
    TimedTarget** slot = TargetSlot();
    TimedTarget* target = *slot;
    if (target) {
        if (Flags() & 1) {
            float remaining = target->Remaining() - delta;
            if (!(remaining > 0.0f))
                TaskQueueInterface_QueueDetachHazardLight(TaskQueueInterface_pInstance, this);
            else
                target->Remaining() = remaining;
            return;
        }
        void* handler = Owner()->Handler();
        if (handler)
            TESObjectLIGH_Update_NiPointer_NiLight_TESObjectREFR_float(handler, slot, this, delta);
    }
}
}   // namespace ns_Hazard_UpdateLight

// @f4 0x140fbd1c0
namespace ns_IsInArray_Hazard {
// IsInArray_Hazard: reports whether an array of 32-bit values contains a_item.

struct UIntArray
{
    bool IsInArray_Hazard(const uint32_t& a_item) const;

    uint32_t* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool UIntArray::IsInArray_Hazard(const uint32_t& a_item) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == a_item) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace ns_IsInArray_Hazard

// @f4 0x140fbd220
namespace ns_IsInArray_Hazard_2 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_Hazard_2

// @f4 0x140fbd280
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHazard {
// src: RTTI
class BGSHazard : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSHazard; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSHazard(Reader* reader, BGSHazard** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSHazard

// @f4 0x140fbd400
namespace ns_ArrayEqualFunctor_operator_call_BSPointerHandle_Hazard_BSUntypedPointerHandle_21_5_Hazard {
// The part of a handle-bearing object this comparison inspects.  src: reasoned
// name (BSHandleRefObject and its handle word)
struct HandleRefObject {
    unsigned char pad00[0x28];
    uint32_t handleBits;             // 0x28
};

// The handle value that means "no object".  src: modded community
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

// Gets the object's handle, creating one when it does not have it yet.
// src: reasoned name (handle get-or-create)
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(uint32_t* apHandle, HandleRefObject* apObject);

// Compares a stored handle with the handle of the given object.  src: reasoned
// name (handle equality test)
bool ArrayEqualFunctor_operator_call_BSPointerHandle_Hazard_BSUntypedPointerHandle_21_5_Hazard(void* unused, const uint32_t* value, HandleRefObject** objectPtr)
{
    (void)unused;

    uint32_t stored = *value;
    HandleRefObject* object = *objectPtr;

    if (object) {
        uint32_t handle;
        if ((object->handleBits & 0x3ff) == 0)
            handle = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Hazard_HandleManager_CreateHandle(&handle, object);

        if (handle == stored)
            goto pass;
    } else if (stored == BSUntypedPointerHandle_21_5_hNull) {
        // A null object only matches the "no object" handle.
        goto pass;
    }

    return false;

pass:
    return true;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BSPointerHandle_Hazard_BSUntypedPointerHandle_21_5_Hazard

// @f4 0x140fbd460
namespace ns_CheckHazardLimitVisitor_operator_call {
// src: PC_PDB_2019 0x140fbd460

class Hazard;
class HandleManager;

template <int N, int M>
class BSUntypedPointerHandle {};

template <class T, class U>
class BSPointerHandle {
public:
    unsigned int m_bits;
};

struct RefObj {
    void** m_vtable;             // +0x00
    volatile long m_refCount;    // +0x08
};

class Hazard {
public:
    uint8_t pad0[0x20];
    RefObj m_refObj;             // +0x20
    uint8_t pad1[0x118 - 0x30];
    int m_118;                   // +0x118
    float m_11c;                 // +0x11c
    uint8_t pad2[0x130 - 0x120];
    void* m_130;                 // +0x130
    uint8_t pad3[0x148 - 0x138];
    unsigned int m_148;          // +0x148
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseHazard(Hazard* p) throw() {
    RefObj* rc = (RefObj*)((char*)p + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        typedef void (*ReleaseFn)(RefObj*) throw();
        ((ReleaseFn)rc->m_vtable[1])(rc);
    }
}

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& aOut) throw();
};

struct HolderTarget {
    int m_0;                     // +0x00
};

struct Holder {
    void* m_0;                   // +0x00
    uint8_t pad0[0x38 - 0x08];
    HolderTarget* m_38;          // +0x38
};

class CheckHazardLimitVisitor {
public:
    Holder* m_holder;            // +0x00
    Hazard* m_bestHazard;        // +0x08
    int m_count;                 // +0x10
};

int CheckHazardLimitVisitor_operator_call(CheckHazardLimitVisitor* self,
                  BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> >& ahHazard)
{
    NiPointer<Hazard> sphazard;
    BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(ahHazard, sphazard);

    Hazard* hazard = sphazard.m_pObject;
    if (hazard) {
        Holder* holder = self->m_holder;
        HolderTarget* target = holder->m_38;
        if (target &&
            target->m_0 == hazard->m_118 &&
            hazard->m_130 == holder->m_0) {
            bool bit = ((hazard->m_148 >> 3) & 1) != 0;
            if (!bit) {
                Hazard* best = self->m_bestHazard;
                ++self->m_count;
                if (!best || hazard->m_11c > best->m_11c)
                    self->m_bestHazard = hazard;
            }
        }
        releaseHazard(hazard);
    }
    return 1;
}
}   // namespace ns_CheckHazardLimitVisitor_operator_call

// @f4 0x140fbd760
namespace ns_RadiusCheckVisitor_operator_call {
struct NiRefObject
{
    void* __vftable;             // +0x00
    volatile long m_uiRefCount;  // +0x08
};

struct BGSHazard;
struct Hazard;

struct BSPointerHandle_Hazard
{
    unsigned int iBits;
};

struct BSPointerHandleSmartPointer_Hazard
{
    Hazard* m_pObject;
};

struct BSPointerHandle_Actor
{
    unsigned int iBits;
};

struct ActorCause
{
    BSPointerHandle_Actor hActor;  // +0x00
};

struct SpawnData
{
    BGSHazard* pHazard;      // +0x00
    void* pCell;             // +0x08
    NiPoint3 Location;       // +0x10
    NiPoint3 ImpactNormal;   // +0x1c
    NiPoint3 ForwardVector;  // +0x28
    char pad_34[4];          // +0x34
    ActorCause* pActorCause; // +0x38
};

struct Hazard
{
    char pad_00[0x20];                  // +0x00
    NiRefObject BSHandleRefObject;      // +0x20
    char pad_30[0xA0];                  // +0x30
    NiPoint3 data_Location;             // +0xd0
    char pad_dc[0x3C];                  // +0xdc
    BSPointerHandle_Actor hOwnerActor;  // +0x118
    char pad_11c[0xC];                  // +0x11c
    float fRadius;                      // +0x128
    char pad_12c[4];                    // +0x12c
    BGSHazard* pHazard;                 // +0x130
};

struct RadiusCheckVisitor
{
    const SpawnData* pSpawnData;  // +0x00
    bool bResult;                 // +0x08
};

extern float fBSUnitsPerFoot_uValue_str;
extern float fHazardSpacingMult_uValue_str;

// BSPointerHandleManagerInterface<Hazard,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
extern "C" void BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(const BSPointerHandle_Hazard* handle, BSPointerHandleSmartPointer_Hazard* spRef);

int RadiusCheckVisitor_operator_call(RadiusCheckVisitor* visitor, const BSPointerHandle_Hazard* ahHazard)
{
    BSPointerHandleSmartPointer_Hazard spHazard;
    int result = 1;

    spHazard.m_pObject = nullptr;
    BSPointerHandleManagerInterface_Hazard_HandleManager_GetSmartPointer(ahHazard, &spHazard);
    Hazard* hazard = spHazard.m_pObject;
    if (hazard != nullptr)
    {
        const SpawnData* spawn = visitor->pSpawnData;
        ActorCause* cause = spawn->pActorCause;
        if (cause != nullptr
            && hazard->hOwnerActor.iBits == cause->hActor.iBits
            && hazard->pHazard == spawn->pHazard)
        {
            float dx = spawn->Location.x - hazard->data_Location.x;
            float threshold =
                (fBSUnitsPerFoot_uValue_str * hazard->fRadius) * (fBSUnitsPerFoot_uValue_str * hazard->fRadius) * fHazardSpacingMult_uValue_str;
            float dy = spawn->Location.y - hazard->data_Location.y;
            float dz = spawn->Location.z - hazard->data_Location.z;
            float distSquared = (dy * dy + dx * dx) + dz * dz;
            if (!(distSquared >= threshold))
            {
                visitor->bResult = true;
                result = 0;
            }
        }

        NiRefObject* refObj = &hazard->BSHandleRefObject;
        if ((_InterlockedDecrement(&refObj->m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = (void**)refObj->__vftable;
            ((void(__fastcall*)(void*))vtable[1])(refObj);
        }
    }
    return result;
}
}   // namespace ns_RadiusCheckVisitor_operator_call

// @f4 0x140fbd8a0
namespace ns_Hazard_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Hazard;

void Hazard_dtor(Hazard* object);  // Hazard's destructor

// src: RTTI (slot 0 of Hazard's vtable, .?AVHazard@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Hazard* object, unsigned int flags)
{
    Hazard_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_Hazard_scalar_deleting_dtor

// @f4 0x140fbd900
namespace ns_BSTArray_Add_Hazard {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_Hazard(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace ns_BSTArray_Add_Hazard

// @f4 0x140fbd960
namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy {
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);

struct RefObj {
    union {
        volatile long refCountRaw;
        struct {
            uint32_t refCount : 10;
            uint32_t flags : 22;
        };
    };
    virtual ~RefObj();
    virtual void Destroy();
};

struct PoolEntry {
    uint32_t next : 21;
    uint32_t gen : 5;
    uint32_t valid : 1;
    uint32_t pad : 5;
    RefObj* obj;
};

struct Handle {
    uint32_t value;
    void Release();
};

extern "C" uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;
extern "C" volatile uint32_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail;
extern "C" uint64_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
extern "C" PoolEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Releases a pooled handle and pushes its slot onto the free list under the pool write lock.
// src: reasoned name
void Handle::Release() {
    if (value != 0) {
        BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
        uint32_t h = value;
        uint32_t idx = h & 0x1fffff;
        PoolEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        if (entry->valid && ((entry->gen ^ (h >> 21)) & 0x1f) == 0) {
            entry->obj->flags = 0;
            RefObj* obj = entry->obj;
            if (obj) {
                entry->obj = NULL;
                if ((_InterlockedDecrement(&obj->refCountRaw) & 0x3ff) == 0) {
                    obj->Destroy();
                }
            }
            entry->valid = 0;
            if (BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail == 0xffffffffu) {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead = idx;
            } else {
                BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail].next = idx;
            }
            entry->next = idx;
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListTail = idx;
        }
        value = 0;
        BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
    }
}
}   // namespace ns_BSPointerHandleManagerInterface_Hazard_HandleManager_Destroy

// @f4 0x140fbda60
namespace ns_BGSHazard_IsFlagSet {
struct BGSHazard_IsFlagSet_Data
{
    uint8_t  unk00[0x14];
    uint32_t flags; // 0x14
};

// Reasoned: whether any of the mask's flags are set in this object's data.
struct BGSHazard_IsFlagSet_Object
{
    BGSHazard_IsFlagSet_Data* BGSHazard_GetData();
    bool BGSHazard_IsFlagSet(uint32_t mask);
};

bool BGSHazard_IsFlagSet_Object::BGSHazard_IsFlagSet(uint32_t mask)
{
    return (BGSHazard_GetData()->flags & mask) != 0;
}
}   // namespace ns_BGSHazard_IsFlagSet

// @f4 0x140fbda90
namespace ns_BSTArray_MoveItems_Hazard {
struct BSPointerHandleHazardBSUntypedPointerHandle215;  // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleHazardBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleHazardBSUntypedPointerHandle215Array::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_MoveItems_Hazard

// @f4 0x140fbdc00
namespace ns_BSTArray_RemoveFast_Hazard {
void BSTArray_RemoveFast_Hazard(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 4);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Hazard

// @f4 0x142ab5380
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard

// @f4 0x142ab53b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Hazard {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Hazard()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Hazard

// @f4 0x142ab53c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard();

void init_BSResource_StreamerTraits_MaxKeyValue_Hazard()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard

// @f4 0x142ab53d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_2();

void init_BSResource_StreamerTraits_MaxKeyValue_Hazard_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_2

// @f4 0x142ab53e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_3();

void init_BSResource_StreamerTraits_MaxKeyValue_Hazard_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_3

// @f4 0x142ab53f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_4();

void init_BSResource_StreamerTraits_MaxKeyValue_Hazard_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_4

// @f4 0x142ab5400
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_5 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_5();

void init_BSResource_StreamerTraits_MaxKeyValue_Hazard_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_5

// @f4 0x142ab5410
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_6 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_6();

void init_BSResource_StreamerTraits_MaxKeyValue_Hazard_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_Hazard_6

// @f4 0x142ab5420
namespace ns_init_DEG_15_Hazard {
extern float DEG_1_Hazard;
extern float DEG_15_Hazard;

// Derives one global setting from another at startup.
void init_DEG_15_Hazard()
{
    DEG_15_Hazard = DEG_1_Hazard * 15.0f;
}
}   // namespace ns_init_DEG_15_Hazard

// @f4 0x142ab5440
namespace ns_init_DEG_1_Hazard {
extern float DEG_TO_RAD_Hazard;
extern float DEG_1_Hazard;

void init_DEG_1_Hazard()
{
    DEG_1_Hazard = DEG_TO_RAD_Hazard;
}
}   // namespace ns_init_DEG_1_Hazard

// @f4 0x142ab5460
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Hazard {
extern unsigned char EmptyIdentifierSC_Hazard[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Hazard()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_Hazard, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_Hazard

// @f4 0x142ab54d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_Hazard {
extern float fHk2BSScaleSC_Hazard;
extern float fBS2HkScaleSC_Hazard;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Hazard()
{
    fBS2HkScaleSC_Hazard = 1.0f / fHk2BSScaleSC_Hazard;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Hazard

// @f4 0x142ab54f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Hazard {
extern float DEG_15_Hazard;
extern float fMaxAngleToConsiderForwardC_Hazard;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Hazard()
{
    fMaxAngleToConsiderForwardC_Hazard = DEG_15_Hazard;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Hazard

// @f4 0x142ab5510
namespace ns_init_Movement_Constants_fSmallAngleS_Hazard {
extern float DEG_1_Hazard;
extern float fSmallAngleS_Hazard;

void init_Movement_Constants_fSmallAngleS_Hazard()
{
    fSmallAngleS_Hazard = DEG_1_Hazard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Hazard

// @f4 0x142ab5530
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Hazard {
extern float DEG_1_Hazard;
extern float fSmallAngleSpeedS_Hazard;

void init_Movement_Constants_fSmallAngleSpeedS_Hazard()
{
    fSmallAngleSpeedS_Hazard = DEG_1_Hazard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Hazard

// @f4 0x142ab5550
namespace ns_init_bhkConvert_vBS2HkScaleSC_Hazard {
extern float fBS2HkScaleSC_Hazard;
extern float vBS2HkScaleSC_Hazard;
extern float vBS2HkScaleSC_m128_f32_1_Hazard;
extern float vBS2HkScaleSC_m128_f32_2_Hazard;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Hazard()
{
    vBS2HkScaleSC_Hazard = fBS2HkScaleSC_Hazard;
    vBS2HkScaleSC_m128_f32_1_Hazard = fBS2HkScaleSC_Hazard;
    vBS2HkScaleSC_m128_f32_2_Hazard = fBS2HkScaleSC_Hazard;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Hazard

// @f4 0x142ab5580
namespace ns_init_bhkConvert_vHk2BSScaleSC_Hazard {
extern float fHk2BSScaleSC_Hazard;
extern float vHk2BSScaleSC_Hazard;
extern float vHk2BSScaleSC_m128_f32_1_Hazard;
extern float vHk2BSScaleSC_m128_f32_2_Hazard;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_Hazard()
{
    vHk2BSScaleSC_Hazard = fHk2BSScaleSC_Hazard;
    vHk2BSScaleSC_m128_f32_1_Hazard = fHk2BSScaleSC_Hazard;
    vHk2BSScaleSC_m128_f32_2_Hazard = fHk2BSScaleSC_Hazard;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Hazard

// @f4 0x142be8890
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Hazard

// @f4 0x142be88f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard

// @f4 0x142be8900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_2

// @f4 0x142be8910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_3

// @f4 0x142be8920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_4

// @f4 0x142be8930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_5

// @f4 0x142be8940
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Hazard_6
