// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1424ee480
namespace ns_MovementControllerAI_GetMovementArbiterForStage {
class Target {
public:
    virtual void Destroy(uint32_t flags) throw();
    long count;
};

bool FindArbiterByStageFunctor_MovementArbiter_BSFixedString(Target* t, void* key) throw();

struct Array {
    uint32_t capacityAndFlags;      // 0x10
    uint32_t pad14;
    uint64_t* data;                 // 0x18
    uint8_t pad20[8];
    uint32_t size;                  // 0x28

    uint64_t* Base() {
        if (capacityAndFlags & 0x80000000)
            return (uint64_t*)&data;
        return data;
    }
};

struct Owner {
    uint8_t pad00[0x10];
    Array array;

    bool MovementControllerAI_GetMovementArbiterForStage(void* key, Target** out);
};

bool Owner::MovementControllerAI_GetMovementArbiterForStage(void* key, Target** out)
{
    uint32_t n = array.size;
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < n && found == 0xffffffff; ++i) {
        if (FindArbiterByStageFunctor_MovementArbiter_BSFixedString((Target*)(array.Base()[i] & ~1ULL), key))
            found = i;
    }
    bool ok = found != 0xffffffff;
    if (ok) {
        Target* newVal = (Target*)(array.Base()[found] & ~1ULL);
        Target* old = *out;
        if (newVal != old) {
            if (newVal)
                _InterlockedIncrement(&newVal->count);
            *out = newVal;
            if (old && _InterlockedDecrement(&old->count) == 0)
                old->Destroy(1);
        }
    }
    return ok;
}
}   // namespace ns_MovementControllerAI_GetMovementArbiterForStage

// @f4 0x1424ee570
namespace ns_MovementControllerAI_GetMovementArbiter {
// An entry held by counted reference: the count follows the vtable and the first virtual function destroys it.
class CountedEntry {
public:
    virtual void Destroy(uint32_t flags);

    volatile long refCount;
};

bool FindArbiterByNameFunctor(CountedEntry* entry, void* key);

// A counted reference to an entry.
struct CountedEntryPointer {
    CountedEntryPointer& operator=(CountedEntry* newEntry)
    {
        CountedEntry* oldEntry = entry;
        if (newEntry != oldEntry) {
            if (newEntry) {
                _InterlockedIncrement(&newEntry->refCount);
            }
            entry = newEntry;
            if (oldEntry && _InterlockedDecrement(&oldEntry->refCount) == 0) {
                oldEntry->Destroy(1);
            }
        }
        return *this;
    }

    CountedEntry* entry;
};

// A small array of tagged entry pointers (bit 0 is a flag) that lives in place until it outgrows its inline slot.
struct TaggedEntryArray {
    uintptr_t* Data() { return (capacity & 0x80000000) ? reinterpret_cast<uintptr_t*>(&heapData) : heapData; }
    CountedEntry* operator[](uint32_t index)
    {
        return reinterpret_cast<CountedEntry*>(Data()[index] & ~static_cast<uintptr_t>(1));
    }

    uint32_t capacity;
    uint32_t unk04;
    uintptr_t* heapData;
    uint64_t unk10;
    uint32_t size;
};

struct EntryOwner {
    bool MovementControllerAI_GetMovementArbiter(void* key, CountedEntryPointer* result);

    uint64_t unk00;
    uint64_t unk08;
    TaggedEntryArray entries;
};

// Finds the first entry that matches the key and, when there is one, stores a counted reference to it in `result`.
// Returns whether an entry matched.
bool EntryOwner::MovementControllerAI_GetMovementArbiter(void* key, CountedEntryPointer* result)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = entries.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (FindArbiterByNameFunctor(entries[i], key)) {
            found = i;
        }
    }
    bool matched = found != 0xFFFFFFFF;
    if (matched) {
        *result = entries[found];
    }
    return matched;
}
}   // namespace ns_MovementControllerAI_GetMovementArbiter

// @f4 0x1424ee660
namespace ns_MovementControllerAI_GetMovementAgent {
class BSStringPool {
public:
    class Entry;
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, unsigned int N>
class BSTSmallArray {
public:
    uint32_t flags;
    union {
        T inlineItems[N];
        T* heapItems;
    };
    uint32_t count;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
};

class BSIntrusiveRefCounted {
public:
    long refCount;
};

extern "C" bool FindAgentByNameFunctor_MovementAgent_BSFixedString(MovementAgent* agent, BSFixedString const& name);

class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    struct ActiveArbiterSmartPtr {
        uintptr_t tagged;
    };
    struct ActiveAgentSmartPtr {
        uintptr_t tagged;
    };

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;

    bool GetMovementAgent(BSFixedString const& arAgentIdentifier,
                          BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arRetAgent) const;
};

// src: PC_PDB_2019 0x1424ee660
bool MovementControllerAI::GetMovementAgent(BSFixedString const& arAgentIdentifier,
                                            BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& arRetAgent) const
{
    uint32_t foundIndex = 0xffffffffu;
    uint32_t i = 0;
    const uint32_t count = this->spAgentsA.count;
    for (; i < count; ++i) {
        if (foundIndex != 0xffffffffu) {
            break;
        }
        const ActiveAgentSmartPtr* items = (this->spAgentsA.flags & 0x80000000) ? this->spAgentsA.inlineItems : this->spAgentsA.heapItems;
        MovementAgent* agent = reinterpret_cast<MovementAgent*>(items[i].tagged & ~static_cast<uintptr_t>(1));
        if (FindAgentByNameFunctor_MovementAgent_BSFixedString(agent, arAgentIdentifier)) {
            foundIndex = i;
        }
    }

    const bool found = foundIndex != 0xffffffffu;
    if (found) {
        const ActiveAgentSmartPtr* items = (this->spAgentsA.flags & 0x80000000) ? this->spAgentsA.inlineItems : this->spAgentsA.heapItems;
        MovementAgent* newAgent = reinterpret_cast<MovementAgent*>(items[foundIndex].tagged & ~static_cast<uintptr_t>(1));
        MovementAgent* oldAgent = arRetAgent.pPtr;
        if (newAgent != oldAgent) {
            if (newAgent) {
                _InterlockedIncrement(&newAgent->refCount);
            }
            arRetAgent.pPtr = newAgent;
            if (oldAgent && _InterlockedDecrement(&oldAgent->refCount) == 0) {
                delete oldAgent;
            }
        }
    }
    return found;
}
}   // namespace ns_MovementControllerAI_GetMovementAgent

// @f4 0x1424ee750
namespace ns_MovementControllerAI_DestroyAllAgents {
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
};

class IMovementArbiter : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementArbiter();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10(); // +0x50
    virtual void VFunc11(); // +0x58
    virtual void VFunc12(); // +0x60
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17(); // +0x88
};

class IMovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementAgent();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08(); // +0x40
    virtual void VFunc09(); // +0x48
    virtual void VFunc10(); // +0x50
};

template <class T>
class ActiveSmartPtr {
public:
    ~ActiveSmartPtr() {
        uiRaw &= ~static_cast<uintptr_t>(1);
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(&p->uiRefCount) == 0) {
                delete p;
            }
        }
    }

    T* GetPointer() const {
        return reinterpret_cast<T*>(uiRaw & ~static_cast<uintptr_t>(1));
    }

    T* operator->() const {
        return GetPointer();
    }

    union {
        T* pObject;
        uintptr_t uiRaw;
    };
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetData() {
        return bLocal ? static_cast<void*>(kData.aLocal) : kData.pHeap;
    }

    union {
        void* pHeap;
        char aLocal[LocalSize];
    } kData;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(this->GetData())[index];
    }

    void Clear() {
        if (this->GetData()) {
            uint32_t uiCount = size;
            T* pData = static_cast<T*>(this->GetData());
            for (uint32_t i = 0; i < uiCount; ++i) {
                pData[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
    }
};

class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    typedef ActiveSmartPtr<IMovementArbiter> ActiveArbiterSmartPtr;
    typedef ActiveSmartPtr<IMovementAgent> ActiveAgentSmartPtr;

private:
    void DestroyAllAgents();

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
};

// src: PC_PDB_2019 0x1424ee750
void MovementControllerAI::DestroyAllAgents() {
    for (uint32_t i = 0; i < spArbitersA.size; ++i) {
        spArbitersA[i]->VFunc17();
        spArbitersA[i]->VFunc10();
        spArbitersA[i]->VFunc11();
        spArbitersA[i]->VFunc12();
    }
    spArbitersA.Clear();

    for (uint32_t i = 0; i < spAgentsA.size; ++i) {
        spAgentsA[i]->VFunc08();
        spAgentsA[i]->VFunc09();
        spAgentsA[i]->VFunc10();
    }
    spAgentsA.Clear();
}
}   // namespace ns_MovementControllerAI_DestroyAllAgents

// @f4 0x1424ee970
namespace ns_MovementControllerAI_PreUpdateSmallDelta {
class MovementControllerAI;

void MovementControllerAI_PreUpdateSmallDelta(MovementControllerAI*)
{
}
}   // namespace ns_MovementControllerAI_PreUpdateSmallDelta

// @f4 0x1424ee980
namespace ns_MovementControllerAI_PostUpdateSmallDelta {
class MovementControllerAI;

void MovementControllerAI_PostUpdateSmallDelta(MovementControllerAI*)
{
}
}   // namespace ns_MovementControllerAI_PostUpdateSmallDelta

// @f4 0x1424ef0d0
namespace ns_IMovementInterface_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementInterface_vftable[];
}

void IMovementInterface_dtor(void* self)
{
    *(void**)self = IMovementInterface_vftable;
}
}   // namespace ns_IMovementInterface_dtor

// @f4 0x1424ef0f0
namespace ns_IPipelineStageInterface_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPipelineStageInterface_vftable[];
}

void IPipelineStageInterface_dtor(void* self)
{
    *(void**)self = IPipelineStageInterface_vftable;
}
}   // namespace ns_IPipelineStageInterface_dtor

// @f4 0x1424ef110
namespace ns_IMovementControllerDataTracker_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementControllerDataTracker_vftable[];
}

void IMovementControllerDataTracker_dtor(void* self)
{
    *(void**)self = IMovementControllerDataTracker_vftable;
}
}   // namespace ns_IMovementControllerDataTracker_dtor

// @f4 0x1424ef130
namespace ns_MovementControllerNullDataTracker_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementControllerDataTracker_vftable[];
}

void MovementControllerNullDataTracker_dtor(void* self)
{
    *(void**)self = IMovementControllerDataTracker_vftable;
}
}   // namespace ns_MovementControllerNullDataTracker_dtor

// @f4 0x1424ef150
namespace ns_MovementControllerNullDataTracker_TrackData {
class MovementControllerNullDataTracker;

void MovementControllerNullDataTracker_TrackData(MovementControllerNullDataTracker*)
{
}
}   // namespace ns_MovementControllerNullDataTracker_TrackData

// @f4 0x1424ef160
namespace ns_IMovementQueryAnimDeltas_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementInterface_vftable[];
}

void IMovementQueryAnimDeltas_dtor(void* self)
{
    *(void**)self = IMovementInterface_vftable;
}
}   // namespace ns_IMovementQueryAnimDeltas_dtor

// @f4 0x1424ef180
namespace ns_IMovementQueryDesiredDeltas_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementInterface_vftable[];
}

void IMovementQueryDesiredDeltas_dtor(void* self)
{
    *(void**)self = IMovementInterface_vftable;
}
}   // namespace ns_IMovementQueryDesiredDeltas_dtor

// @f4 0x1424ef1a0
namespace ns_FindArbiterByNameFunctor {
struct Self {
    virtual void Unused0();
    virtual void Unused1();
    virtual void** GetKey();
};

// Answers whether the object exists and the key its third virtual function reports equals the key given.
bool FindArbiterByNameFunctor(Self* object, void* const* key)
{
    if (object && *object->GetKey() == *key) {
        return true;
    }
    return false;
}
}   // namespace ns_FindArbiterByNameFunctor

// @f4 0x1424ef1e0
namespace ns_FindArbiterByStageFunctor {
struct ObjectKey
{
    uint64_t value;
};

struct KeyedObject
{
    virtual ~KeyedObject();
    virtual const ObjectKey& GetKey() const;
};

bool FindArbiterByStageFunctor_MovementArbiter_BSFixedString(const KeyedObject* object, const ObjectKey& key)
{
    return object && object->GetKey().value == key.value;
}
}   // namespace ns_FindArbiterByStageFunctor

// @f4 0x1424ef220
namespace ns_FindAgentByNameFunctor {
// src: reasoned (an object whose key is returned by slot 1)
class Keyed
{
public:
    virtual void         Unk00();
    virtual const void** GetKey(); // slot 1
};

// Whether the object exists and its key equals the given key.
bool FindAgentByNameFunctor_MovementAgent_BSFixedString(Keyed* object, const void* const* key)
{
    if (object && *object->GetKey() == *key)
        return true;
    return false;
}
}   // namespace ns_FindAgentByNameFunctor

// @f4 0x1424ef290
namespace ns_MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr {
struct Tagged {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Notify();
};

// Calls the seventh virtual function of the object the tagged pointer refers to (bit 0 masked off); returns 1.
uint32_t MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr(uintptr_t* tagged)
{
    reinterpret_cast<Tagged*>(*tagged & ~static_cast<uintptr_t>(1))->Notify();
    return 1;
}
}   // namespace ns_MovementControllerAI_Activate_MovementControllerAI_ActiveAgentSmartPtr

// @f4 0x1424ef2b0
namespace ns_MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr {
struct Tagged {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Notify();
};

// Masks bit 0 off the tagged pointer, calls the seventh virtual function of the object it refers to, and returns 1.
uint32_t MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr(uintptr_t* tagged)
{
    reinterpret_cast<Tagged*>(*tagged & ~static_cast<uintptr_t>(1))->Notify();
    return 1;
}
}   // namespace ns_MovementControllerAI_Activate_MovementControllerAI_ActiveArbiterSmartPtr

// @f4 0x1424ef2d0
namespace ns_BSTArray_Add_BSFixedString_IMovementInterface {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedString_ctor_BSFixedString(void* a1, void* a2);

struct Functor {
    void* m_o00;
    void* m_o08;
};

uint32_t BSTArray_Add_BSFixedString_IMovementInterface(void* a1, void* a2, uint64_t a3) {
    Functor functor;
    functor.m_o00 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_vftable;
    functor.m_o08 = a1;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)a1 + 0xb8, &functor, *(uint32_t*)a1 & 0x7FFFFFFF, 0x10);
    functor.m_o00 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* base = (*(uint32_t*)a1 & 0x80000000) ? ((char*)a1 + 8) : *(char**)((char*)a1 + 8);
        char* elem = base + (uint64_t)idx * 0x10;
        if (elem) {
            BSFixedString_ctor_BSFixedString(elem, a2);
            *(uint64_t*)(elem + 8) = a3;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_BSFixedString_IMovementInterface

// @f4 0x1424ef380
namespace ns_BSTArray_Add_MovementArbiter {
// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add<MovementArbiter *>  // src: PDB 1.10.155

// `vftable' of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

class ScrapHeap;  // src: PDB 1.10.155

// MovementArbiter  // src: PDB 1.10.155
struct MovementArbiter
{
    void* vtable;            // 0x00
    volatile long refCount;  // 0x08
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    MovementArbiter** pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ArbiterArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

uint32_t BSTArray_Add_MovementArbiter(ArbiterArray* self, MovementArbiter* aP0)
{
    ScrapAllocatorFunctor functor;
    functor.__vftable = (const void*)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &self->allocator;
    uint32_t uiAllocSize = self->allocator.uiAllocSize;
    uint32_t result = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), uiAllocSize, 8);
    if (result != 0xFFFFFFFF)
    {
        MovementArbiter** dest = &self->allocator.pBuffer[result];
        if (dest != nullptr)
        {
            *dest = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->refCount);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_MovementArbiter

// @f4 0x1424ef3f0
namespace ns_BSTArray_Add_char_u_int {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_char_u_int(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_char_u_int(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace ns_BSTArray_Add_char_u_int

// @f4 0x1424ef640
namespace ns_BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_Adopt_1 {
// src: PC_PDB_2019 0x1424ef640
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Adopt(BSTSmallArrayHeapAllocatorCore& arOther, unsigned int auiSize, unsigned int auiItemSize, unsigned int auiLocalSize);
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
};

class MovementAgent
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    long uiRefCount;
    void DecRef() { if (_InterlockedDecrement(&uiRefCount) == 0) DeleteThis(1); }
};

namespace MovementControllerAI
{
    class ActiveAgentSmartPtr
    {
    public:
        ~ActiveAgentSmartPtr()
        {
            pAgent = (MovementAgent*)((unsigned __int64)pAgent & ~(unsigned __int64)1);
            if (pAgent)
                pAgent->DecRef();
        }
        MovementAgent* pAgent;
    };
}

template <class T, unsigned int N> class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore
{
public:
    union
    {
        T* pHeap;
        char cBuffer[N * sizeof(T)];
    };
    unsigned int uiSize;

    T* GetData() { return (uiCapacityAndFlag >> 31) ? (T*)cBuffer : pHeap; }
    template <unsigned int M> void Adopt(BSTSmallArray<T, M>& arOther);
};

template <class T, unsigned int N> template <unsigned int M> void BSTSmallArray<T, N>::Adopt(BSTSmallArray<T, M>& arOther)
{
    if (GetData())
    {
        unsigned int uiCount = uiSize;
        T* p = GetData();
        if (uiCount)
        {
            unsigned __int64 n = uiCount;
            do
            {
                p->~T();
                ++p;
            } while (--n);
        }
        uiSize = 0;
    }
    BSTSmallArrayHeapAllocatorCore::Adopt(arOther, arOther.uiSize, sizeof(T), N * sizeof(T));
    uiSize = arOther.uiSize;
    arOther.uiSize = 0;
}

template void BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>::Adopt<1>(BSTSmallArray<MovementControllerAI::ActiveAgentSmartPtr, 1>&);
}   // namespace ns_BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_Adopt_1

// @f4 0x1424ef6f0
namespace ns_BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_Adopt_2 {
// MovementArbiter: intrusive reference count at offset +8. // src: PDB 1.10.155
struct MovementArbiter
{
    virtual ~MovementArbiter() {}
    long uiRefCount;
};

// ActiveArbiterSmartPtr: a pointer with a tag bit stored in its low bit. // src: PDB 1.10.155
struct ActiveArbiterSmartPtr
{
    unsigned __int64 storage;
};

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer> // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    ActiveArbiterSmartPtr* pExternal;
};

// BSTSmallArrayHeapAllocatorCore // src: PDB 1.10.155
struct SmallArrayCore
{
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    SmallArrayBuffer Buffer;
};

// BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr,2> // src: PDB 1.10.155
struct ActiveArbiterArray
{
    union
    {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[24];
    } ExtendedBuffer;
    unsigned int size;
};

// BSTSmallArrayHeapAllocatorCore::Adopt // src: PDB 1.10.155
void BSTSmallArrayHeapAllocatorCore_Adopt(SmallArrayCore* core, SmallArrayCore* other, unsigned int count,
                   unsigned int elementSize, unsigned int inlineCapacity);

// BSTSmallArray<MovementControllerAI::ActiveArbiterSmartPtr,2>::Adopt<2> // src: PC_PDB_2019 0x1424ef6f0
void BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_Adopt_2(ActiveArbiterArray* arArray, ActiveArbiterArray* arOther)
{
    unsigned int flags = *reinterpret_cast<unsigned int*>(arArray);
    SmallArrayCore* core = &arArray->ExtendedBuffer.Core;
    ActiveArbiterSmartPtr* pBuffer = reinterpret_cast<ActiveArbiterSmartPtr*>(&core->Buffer);
    ActiveArbiterSmartPtr* pExternal = pBuffer;
    if ((flags >> 31) == 0)
        pExternal = core->Buffer.pExternal;

    if (pExternal != nullptr)
    {
        unsigned int count = arArray->size;
        if ((flags >> 31) == 0)
            pBuffer = core->Buffer.pExternal;
        if (count != 0)
        {
            __int64 iSize = count;
            do
            {
                pBuffer->storage &= ~static_cast<unsigned __int64>(1);
                MovementArbiter* pObject = reinterpret_cast<MovementArbiter*>(pBuffer->storage);
                if (pObject != nullptr && _InterlockedDecrement(&pObject->uiRefCount) == 0)
                    delete pObject;
                ++pBuffer;
            } while (--iSize != 0);
        }
        arArray->size = 0;
    }

    BSTSmallArrayHeapAllocatorCore_Adopt(core, &arOther->ExtendedBuffer.Core, arOther->size, 8, 16);
    arArray->size = arOther->size;
    arOther->size = 0;
}
}   // namespace ns_BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_Adopt_2

// @f4 0x1424ef7a0
namespace ns_BSTSmallArrayHeapAllocator_8_Adopt_8 {
void BSTSmallArrayHeapAllocatorCore_Adopt(void* target, void* source, uint32_t first, uint32_t second, uint32_t itemSize);

// Calls the shared small-array copy BSTSmallArrayHeapAllocatorCore_Adopt for 8-byte items, with every other argument passed through.
void BSTSmallArrayHeapAllocator_8_Adopt_8(void* target, void* source, uint32_t first, uint32_t second)
{
    BSTSmallArrayHeapAllocatorCore_Adopt(target, source, first, second, 8);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_8_Adopt_8

// @f4 0x1424ef7c0
namespace ns_BSTSmallArrayHeapAllocator_16_Adopt_16 {
void BSTSmallArrayHeapAllocatorCore_Adopt(void* target, void* source, uint32_t first, uint32_t second, uint32_t itemSize);

// Calls the shared small-array copy BSTSmallArrayHeapAllocatorCore_Adopt for 16-byte items, with every other argument passed through.
void BSTSmallArrayHeapAllocator_16_Adopt_16(void* target, void* source, uint32_t first, uint32_t second)
{
    BSTSmallArrayHeapAllocatorCore_Adopt(target, source, first, second, 0x10);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_16_Adopt_16

// @f4 0x1424ef9b0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFixedString_IMovementInterface {
struct FixedStr_BSFixedString_ctor_BSFixedString {
    FixedStr_BSFixedString_ctor_BSFixedString(const FixedStr_BSFixedString_ctor_BSFixedString& o) throw();
    void* data;
};

struct Entry {
    FixedStr_BSFixedString_ctor_BSFixedString name;
    void* value;
    Entry(const FixedStr_BSFixedString_ctor_BSFixedString& n, void* v) throw() : name(n), value(v) {}
};

struct EntryArray {
    uint32_t flags;             // bit 31: inline storage
    uint32_t pad;
    union {
        Entry* heapData;
        char inlineData[8];
    };

    void BSTArray_ConstructItems_u_int_u_int_BSFixedString_IMovementInterface(uint32_t index, uint32_t count, const FixedStr_BSFixedString_ctor_BSFixedString& name, void* value);
};

void EntryArray::BSTArray_ConstructItems_u_int_u_int_BSFixedString_IMovementInterface(uint32_t index, uint32_t count, const FixedStr_BSFixedString_ctor_BSFixedString& name, void* value)
{
    Entry* base = (flags & 0x80000000) ? (Entry*)inlineData : heapData;
    Entry* p = base + index;
    for (uint32_t i = 0; i < count; ++i, ++p)
        new (p) Entry(name, value);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSFixedString_IMovementInterface

// @f4 0x1424efc00
namespace ns_Find_MovementControllerAI {
class BSFixedString;
class MovementAgent;
class MovementControllerAI {
public:
    class ActiveAgentSmartPtr {
        uintptr_t taggedAgent;
    public:
        operator const MovementAgent*() const {
            return reinterpret_cast<const MovementAgent*>(taggedAgent & ~uintptr_t(1));
        }
    };
};
template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        const void* entries = (this->capacity & 0x80000000u) ? this->storage.local : this->storage.heap;
        return static_cast<const T*>(entries)[index];
    }
};
template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x1424efc00
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, F& arFunctor) {
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
typedef MovementControllerAI::ActiveAgentSmartPtr AgentPtr;
typedef bool AgentPredicate(const MovementAgent*, const BSFixedString&);
typedef BSTSmallArrayHeapAllocator<8> AgentAllocator;
template unsigned Find<AgentPtr, AgentPredicate, AgentAllocator, BSFixedString>(
    const BSTArray<AgentPtr, AgentAllocator>&, const BSFixedString&, unsigned, AgentPredicate&);
}   // namespace ns_Find_MovementControllerAI

// @f4 0x1424efca0
namespace ns_Find_MovementControllerAI_2 {
struct TaggedPointerArray {
    uint32_t flags;
    uint32_t unk04;
    union {
        uintptr_t* heapItems;
        uintptr_t inlineItems[2];
    };
    BSTArrayBase base;
};

typedef bool (*FindPredicate)(void* item, void* context);

uint32_t Find_MovementControllerAI(TaggedPointerArray* array, void* context, uint32_t startIndex, FindPredicate predicate)
{
    uint32_t count = array->base.size;
    uint32_t found = UINT32_MAX;

    for (uint32_t index = startIndex; index < count && found == UINT32_MAX; ++index)
    {
        uintptr_t* slots;
        if (array->flags & 0x80000000)
            slots = array->inlineItems;
        else
            slots = array->heapItems;
        void* item = reinterpret_cast<void*>(slots[index] & ~static_cast<uintptr_t>(1));
        if (predicate(item, context))
            found = index;
    }

    return found;
}
}   // namespace ns_Find_MovementControllerAI_2

// @f4 0x1424efd40
namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI {
// src: PC_PDB_2019 0x1424efd40
// MovementControllerAI::ForEachAgentMapping
//   <unsigned int (BSTTuple<unsigned int,unsigned int> const&),
//    BSContainer::ForEachResult (MovementControllerAI::ActiveAgentSmartPtr&),
//    BSTTuple<unsigned int,unsigned int> >

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

template<class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template<class T>
class BSScrapArray
{
public:
    char pad0[8];
    T* m_pData;
    char pad10[8];
    unsigned int m_uiSize;
    char pad1c[4];
};

class MovementControllerAI
{
public:
    class ActiveAgentSmartPtr
    {
    public:
        void* m_pAgent;
    };

    class SmallAgentsArray
    {
    public:
        unsigned int m_uiFlags;
        unsigned int m_uiSize;
        ActiveAgentSmartPtr* m_pData;
    };

    char pad0[0x30];
    SmallAgentsArray spAgentsA;

    template<class F1, class F2, class T>
    bool ForEachAgentMapping(F1& arMappingFunctor, F2& arModifyFunctor,
                             BSScrapArray<T> const& arMappingArray);
};

template<class F1, class F2, class T>
bool MovementControllerAI::ForEachAgentMapping(F1& arMappingFunctor, F2& arModifyFunctor,
                                               BSScrapArray<T> const& arMappingArray)
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    unsigned int i = 0;
    if (arMappingArray.m_uiSize > 0)
    {
        do
        {
            if (result != BSContainer::ForEachResult_Continue)
                break;
            unsigned int idxTmp = i;
            T const* pBase = arMappingArray.m_pData;
            unsigned int index = arMappingFunctor(*(pBase + idxTmp));
            SmallAgentsArray& arr = spAgentsA;
            ActiveAgentSmartPtr* pAgents =
                (arr.m_uiFlags & 0x80000000u)
                    ? (ActiveAgentSmartPtr*)((char*)&arr + 8)
                    : arr.m_pData;
            result = arModifyFunctor(pAgents[index]);
            ++i;
        } while (i < arMappingArray.m_uiSize);
    }
    return result == BSContainer::ForEachResult_Continue;
}

typedef unsigned int MappingFn(BSTTuple<unsigned int, unsigned int> const&);
typedef BSContainer::ForEachResult ModifyFn(MovementControllerAI::ActiveAgentSmartPtr&);

template bool MovementControllerAI::ForEachAgentMapping<MappingFn, ModifyFn,
    BSTTuple<unsigned int, unsigned int> >(MappingFn&, ModifyFn&,
    BSScrapArray<BSTTuple<unsigned int, unsigned int> > const&);
}   // namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI

// @f4 0x1424efdd0
namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI_2 {
struct Handler {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint64_t value) = 0;
};

struct DispatchContext {
    uint8_t unk00[0x30];
    uint32_t flags;
    uintptr_t* handlers;
};

struct ItemArray {
    uint8_t unk00[0x08];
    uint64_t* items;
    uint8_t unk10[0x08];
    uint32_t count;
};

bool MovementControllerAI_ForEachAgentMapping_MovementControllerAI(DispatchContext* context,
                   uint32_t (*callback)(uint64_t* item),
                   uint64_t* argument,
                   ItemArray* array)
{
    for (uint32_t i = 0; i < array->count; ++i) {
        uint64_t* items = array->items;
        uint32_t index = callback(&items[i]);
        uintptr_t* table = (context->flags & 0x80000000)
            ? reinterpret_cast<uintptr_t*>(&context->handlers)
            : context->handlers;
        Handler* handler =
            reinterpret_cast<Handler*>(table[index] & ~uintptr_t(1));
        handler->unk20(*argument);
    }
    return true;
}
}   // namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI_2

// @f4 0x1424efe60
namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI_3 {
struct DispatchState {
    uint8_t unk00[0x30];
    uint32_t flags;
    union {
        uint64_t* indirectTable;
        uint64_t inlineTable[2];
    };
};

struct ListElement {
    uint64_t value;
};

struct ItemList {
    uint8_t unk00[0x08];
    ListElement* items;
    uint8_t unk10[0x08];
    uint32_t count;
};

int AddAgentToArbiters_operator_call(void* context, uint64_t target);

bool MovementControllerAI_ForEachAgentMapping_MovementControllerAI_2(DispatchState* state,
                    uint64_t (*callback)(ListElement* element),
                    void* context,
                    ItemList* list)
{
    int result = 1;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (result != 1)
            break;
        ListElement* items = list->items;
        uint64_t selector = callback(&items[i]);
        uint64_t* table;
        if (state->flags & 0x80000000u)
            table = state->inlineTable;
        else
            table = state->indirectTable;
        result = AddAgentToArbiters_operator_call(context, table[(uint32_t)selector] & ~1ull);
    }
    return result == 1;
}
}   // namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI_3

// @f4 0x1424efef0
namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI_4 {
struct IdArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct IdList {
    void* owner;
    IdArray ids;
};

struct SmallArray {
    uint32_t capacity;
    void* data;
    uint32_t IsInline() const { return capacity >> 31; }
    uint64_t* Data() { return IsInline() ? (uint64_t*)&data : (uint64_t*)data; }
};

int MovementControllerAI_KillAgentFunctor_operator_call(void* context, void* slot);

bool MovementControllerAI_ForEachAgentMapping_MovementControllerAI_3(uint8_t* self, uint32_t (*lookup)(uint32_t), void* context, IdList* list)
{
    int result = 1;
    for (uint32_t i = 0; i < list->ids.size && result == 1; ++i) {
        uint32_t* items = (uint32_t*)list->ids.data;
        uint32_t index = lookup(items[i]);
        SmallArray* table = (SmallArray*)(self + 0x30);
        result = MovementControllerAI_KillAgentFunctor_operator_call(context, table->Data() + index);
    }
    return result == 1;
}
}   // namespace ns_MovementControllerAI_ForEachAgentMapping_MovementControllerAI_4

// @f4 0x1424eff80
namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI {
struct SourceItem
{
    uint64_t value;
};

struct TargetItem
{
    uint64_t value;
};

// Small array of targets: inline storage at 0x18 when bit 31 of the flags is set, otherwise a heap pointer there.
struct TargetSmallArray
{
    uint8_t unknown00[0x10];
    uint32_t capacityAndFlags;  // 0x10
    uint32_t pad14;
    union
    {
        TargetItem* heapItems;
        TargetItem localItems[1];
    };  // 0x18
};

// Holder of the source items: a BSTArray at 0x08.
struct SourceList
{
    uint64_t unknown00;
    BSTArrayHeapAllocator allocator;  // 0x08
    BSTArrayBase base;                // 0x18
};

typedef uint32_t (*IndexFunction)(SourceItem* item);
typedef int (*VisitFunction)(TargetItem* item);

// Maps every source item to a target index and visits that target; stops at the first result other than 1.
bool MovementControllerAI_ForEachArbiterMapping_MovementControllerAI(TargetSmallArray* targets, IndexFunction indexOf, VisitFunction visit, SourceList* sources)
{
    int result = 1;
    for (uint32_t i = 0; i < sources->base.size && result == 1; ++i)
    {
        SourceItem* sourceItems = static_cast<SourceItem*>(sources->allocator.data);
        uint32_t index = indexOf(&sourceItems[i]);
        TargetItem* items = (targets->capacityAndFlags & 0x80000000) ? targets->localItems : targets->heapItems;
        result = visit(&items[index]);
    }
    return result == 1;
}
}   // namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI

// @f4 0x1424f0010
namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_2 {
struct TaggedObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(void* arg) = 0;
};

struct HandleTable {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint64_t handles;
};

struct ElementSource {
    uint8_t unk00[0x08];
    uint64_t* elements;
    uint8_t unk10[0x08];
    uint32_t count;
};

bool MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_2(HandleTable* context,
                   uint32_t (*callback)(uint64_t*, uint64_t*),
                   void** arg3,
                   ElementSource* array)
{
    for (uint32_t i = 0; i < array->count; ++i) {
        uint64_t* elements = array->elements;
        uint32_t index = callback(&elements[i], elements);
        uint64_t* table;
        if ((context->flags & 0x80000000u) != 0)
            table = &context->handles;
        else
            table = reinterpret_cast<uint64_t*>(context->handles);
        uint64_t bits = table[index] & ~uint64_t(1);
        TaggedObject* object = reinterpret_cast<TaggedObject*>(bits);
        object->unk20(*arg3);
    }
    return true;
}
}   // namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_2

// @f4 0x1424f00a0
namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_3 {
// One element reachable through the indexed table.  src: reasoned name
struct Element;

struct ElementVtbl {
    void* pad000[0xf];                  // +0x00 .. +0x77
    void (*apply)(Element* self, void* context);   // +0x78
};

struct Element {
    ElementVtbl* vtable;
};

// Indexed table with small-buffer inline storage.  src: reasoned name
struct IndexTable {
    void* pad000[2];
    uint32_t flags10;       // +0x10, high bit selects the inline storage
    char pad014[4];
    void** inline18;        // +0x18
};

// List of objects passed to the callback.  src: reasoned name
struct CallbackList {
    char pad000[8];
    void* data;             // +8
    char pad010[8];
    uint32_t count;         // +0x18
    uint32_t pad01c;
};

// Selects the index for one element.  src: reasoned name
uint32_t (*MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_3_callback)(void* element);

// Applies the element for every list entry.  src: reasoned name
bool MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_3(IndexTable* self, uint32_t (*callback)(void*), void* context,
                   CallbackList* list)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        char* base = (char*)list->data;
        uint32_t index = callback(base + (size_t)i * 8);

        void** table;
        if (self->flags10 & 0x80000000)
            table = (void**)&self->inline18;
        else
            table = (void**)self->inline18;

        Element* element = (Element*)((uintptr_t)table[index] & ~(uintptr_t)1);
        element->vtable->apply(element, context);
    }
    return true;
}
}   // namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_3

// @f4 0x1424f0130
namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_4 {
struct EntryVtbl {
    void* unk00;
    uint64_t (*getKey)(void* self);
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
    void (*unk80)(void* self, void* handler);
};

struct Object {
    EntryVtbl* vtbl;
};

struct HandlerVtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* (*process)(void* self, uint64_t key);
};

struct Handler {
    HandlerVtbl* vtbl;
};

struct State {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint64_t* table;
};

struct Object2 {
    uint64_t unk00;
    uint64_t* data;
    uint64_t unk10;
    uint32_t count;
};

bool MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_4(State* state, uint32_t (*callback)(uint64_t* element, uint64_t* base),
                   Handler** handler, Object2* array)
{
    for (uint32_t i = 0; i < array->count; ++i) {
        uint64_t* data = array->data;
        uint32_t index = callback(&data[i], data);
        uint64_t* table = (state->flags & 0x80000000) ? (uint64_t*)&state->table : state->table;
        Object* entry = (Object*)(table[index] & ~(uint64_t)1);
        Handler* h = *handler;
        if (h->vtbl->process(h, entry->vtbl->getKey(entry)) != 0)
            entry->vtbl->unk80(entry, handler);
    }
    return true;
}
}   // namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_4

// @f4 0x1424f0200
namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_5 {
// src: PC_PDB_2019 0x1424f0200

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// A resizable array of unsigned ints holding its allocator state and its elements on the heap.
template <class T>
class BSScrapArray {
public:
    uint32_t size() const { return uiSize; }
    const T* begin() const { return pData; }

    uint64_t qwAllocator;   // 0x00
    T*       pData;         // 0x08
    uint64_t uiCapacity;    // 0x10
    uint32_t uiSize;        // 0x18
};

// A small array that keeps up to N elements inline and moves to the heap when it grows.
template <class T, uint32_t N>
class BSTSmallArray {
public:
    T* data() { return (uiSizeAndFlags & kInlineFlag) ? local : pData; }
    T& operator[](uint32_t index) { return data()[index]; }

    enum { kInlineFlag = 0x80000000 };

    uint32_t uiSizeAndFlags;   // 0x00
    uint32_t uiCapacity;       // 0x04
    union {
        T* pData;              // 0x08
        T  local[N];
    };
};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
    public:
        void* pArbiter;
    };

    // Calls arMappingFunctor on every index in arMappingArray, hands the resulting arbiter to arModifyFunctor and
    // stops as soon as a functor asks it to.
    template <class MappingFunctor, class ModifyFunctor, class T>
    bool ForEachArbiterMapping(MappingFunctor& arMappingFunctor, ModifyFunctor& arModifyFunctor,
                               BSScrapArray<T> const& arMappingArray)
    {
        BSContainer::ForEachResult result = BSContainer::ForEachResult::kContinue;
        for (uint32_t i = 0; i < arMappingArray.size(); i++) {
            if (result != BSContainer::ForEachResult::kContinue)
                break;
            result = arModifyFunctor(spArbitersA[arMappingFunctor(arMappingArray.begin()[i])]);
        }
        return result == BSContainer::ForEachResult::kContinue;
    }

    uint64_t qwRefCount;      // 0x00
    uint64_t qwInterface;     // 0x08
    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;   // 0x10
};

template bool MovementControllerAI::ForEachArbiterMapping<
    unsigned int (unsigned int),
    BSContainer::ForEachResult (MovementControllerAI::ActiveArbiterSmartPtr&),
    unsigned int>(unsigned int (&)(unsigned int),
                  BSContainer::ForEachResult (&)(MovementControllerAI::ActiveArbiterSmartPtr&),
                  BSScrapArray<unsigned int> const&);
}   // namespace ns_MovementControllerAI_ForEachArbiterMapping_MovementControllerAI_5

// @f4 0x1424f0290
namespace ns_MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr {
// An object with 64-bit flags at +0x0.
struct Flags
{
	unsigned __int64 m_flags;  // 00

	int MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr();
};

// Sets bit 0 and returns 1.
int Flags::MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr()
{
	m_flags |= 1;
	return 1;
}
}   // namespace ns_MovementControllerAI_SetActive_MovementControllerAI_ActiveAgentSmartPtr

// @f4 0x1424f02a0
namespace ns_MovementControllerAI_SetActive {
// An object with 64-bit flags at +0x0.
struct Flags
{
	unsigned __int64 m_flags;  // 00

	int MovementControllerAI_SetActive();
};

// Sets bit 0 and returns 1.
int Flags::MovementControllerAI_SetActive()
{
	m_flags |= 1;
	return 1;
}
}   // namespace ns_MovementControllerAI_SetActive

// @f4 0x1424f02b0
namespace ns_BSScrapArray_BSTTuple_char_unsigned_int_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<char*,uint>>: a BSTArray<BSTTuple<char*,uint>, BSScrapArrayAllocator>.
class BSTTupleCharUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCharUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCharUintScrapArray* BSTTupleCharUintScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<char*,uint>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_char_unsigned_int_ctor

// @f4 0x1424f0320
namespace ns_BSScrapArray_ctor_MovementControllerAI {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>>: a BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>.
class BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray* BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_MovementControllerAI

// @f4 0x1424f0390
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<char*,uint>, BSScrapArrayAllocator>
class BSTTupleCharUintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCharUintScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCharUintScrapBSTArray* BSTTupleCharUintScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(BSTTuple<char*,uint>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x1424f0400
namespace ns_BSTArray_ctor_MovementControllerAI {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTArray_ctor_MovementControllerAI(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0xb8);
    return self;
}
}   // namespace ns_BSTArray_ctor_MovementControllerAI

// @f4 0x1424f0430
namespace ns_BSTArray_ctor_MovementControllerAI_2 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 8  /* sizeof(BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_MovementControllerAI_2

// @f4 0x1424f04a0
namespace ns_BSTArray_ctor_MovementControllerAI_3 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace ns_BSTArray_ctor_MovementControllerAI_3

// @f4 0x1424f0500
namespace ns_BSTArray_ctor_MovementControllerAI_4 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_MovementControllerAI_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_MovementControllerAI_4

// @f4 0x1424f0530
namespace ns_BSTArray_ctor_MovementControllerAI_5 {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace ns_BSTArray_ctor_MovementControllerAI_5

// @f4 0x1424f0590
namespace ns_BSTArray_ctor_MovementControllerAI_6 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_MovementControllerAI_3(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_MovementControllerAI_6

// @f4 0x1424f05e0
namespace ns_BSTObjectArena_ctor_MovementControllerAI {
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

void* BSTObjectArena_ctor_MovementControllerAI(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_MovementControllerAI

// @f4 0x1424f0620
namespace ns_BSTObjectArena_ctor_MovementControllerAI_2 {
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

void* BSTObjectArena_ctor_MovementControllerAI_2(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_MovementControllerAI_2

// @f4 0x1424f06f0
namespace ns_BSTSmallArray_BSTTuple_BSFixedString_IMovementInterface_11_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTSmallArray_BSTTuple_BSFixedString_IMovementInterface_11_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0xb8);
    return self;
}
}   // namespace ns_BSTSmallArray_BSTTuple_BSFixedString_IMovementInterface_11_ctor

// @f4 0x1424f0720
namespace ns_BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_ctor_u_int {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace ns_BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_ctor_u_int

// @f4 0x1424f0780
namespace ns_BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_ctor_void {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_MovementControllerAI_ActiveAgentSmartPtr_1_ctor_void

// @f4 0x1424f07b0
namespace ns_BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_ctor_u_int {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x8);
    return fields;
}
}   // namespace ns_BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_ctor_u_int

// @f4 0x1424f0810
namespace ns_BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_ctor_void {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_MovementControllerAI_ActiveArbiterSmartPtr_2_ctor_void

// @f4 0x1424f08e0
namespace ns_BSTTuple_BSFixedString_IMovementInterface_ctor {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTTuple_BSFixedString_IMovementInterface_ctor(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_IMovementInterface_ctor

// @f4 0x1424f0b20
namespace ns_MovementHandlerUpdateDataSmallDelta_ctor {
// src: PC_PDB_2019 0x1424f0b20
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arOther) : NiPoint3(arOther) {}
    float w;
};

extern const NiPoint3 NiPoint3_ZERO_2;

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();
    void* m_pScrap;
};

class BSTObjectArenaMovingSphere : public BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaMovingSphere();
    void* m_pField08;
    void* m_pField10;
    void* m_pField18;
    void* m_pField20;
    void* m_pField28;
    void* m_pField30;
    unsigned int m_uiField38;
};

inline BSTObjectArenaMovingSphere::BSTObjectArenaMovingSphere()
{
    m_pField18 = 0;
    m_pField20 = 0;
    m_pField08 = 0;
    m_pField10 = &m_pField08;
    m_pField28 = 0;
    m_pField30 = 0;
    m_uiField38 = 0;
}

typedef BSTObjectArenaMovingSphere BSTObjectArenaObstaclePolygon;

class MovementVector
{
public:
    MovementVector() : EulerAngles(NiPoint3_ZERO_2), fSpeed(0.0f) {}
    NiPoint3A EulerAngles;
    float fSpeed;
};

class MovementHandlerUpdateDataSmallDelta
{
public:
    MovementHandlerUpdateDataSmallDelta(float afTimeDelta);

    BSTObjectArenaMovingSphere MovingSphereObstacles;   // 0x00
    BSTObjectArenaObstaclePolygon PolygonObstacles;     // 0x40
    MovementVector Translation;                         // 0x80
    NiPoint3 Angle;                                     // 0xa0
    bool bValidGoalData;                                // 0xac
    float fPredictedGoalPathingDistance;                // 0xb0
    float fPredictedGoalSpeedAtGoal;                    // 0xb4
    bool bPredictedGoalSoftGoalRadius;                  // 0xb8
    bool bValidActionData;                              // 0xb9
    float fDistanceUntilAction;                         // 0xbc
    float fRequestedSpeedAtAction;                      // 0xc0
    float fTimeDelta;                                   // 0xc4
    float fMaxAcceleration;                             // 0xc8
    float fMaxDeceleration;                             // 0xcc
    NiPoint3 MaxRotationSpeed;                          // 0xd0
    float fAngleAcceleration;                           // 0xdc
};

MovementHandlerUpdateDataSmallDelta::MovementHandlerUpdateDataSmallDelta(float afTimeDelta)
    : Angle(NiPoint3_ZERO_2)
{
    fTimeDelta = afTimeDelta;
    bValidGoalData = false;
    fPredictedGoalPathingDistance = 0.0f;
    fPredictedGoalSpeedAtGoal = 0.0f;
    bPredictedGoalSoftGoalRadius = false;
    bValidActionData = false;
    fDistanceUntilAction = 0.0f;
    fRequestedSpeedAtAction = 0.0f;
    fMaxAcceleration = 0.0f;
    fMaxDeceleration = 0.0f;
    MaxRotationSpeed.x = 0.0f;
    MaxRotationSpeed.y = 0.0f;
    MaxRotationSpeed.z = 0.0f;
    fAngleAcceleration = 0.0f;
}
}   // namespace ns_MovementHandlerUpdateDataSmallDelta_ctor

// @f4 0x1424f0cc0
namespace ns_MovementUpdateDataSmallDelta_ctor {
struct Object;

struct Object
{
    float m0; // +0x0
    int m4; // +0x4
    float m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xdf];
    float mf0; // +0xf0
    float mf4; // +0xf4
    float mf8; // +0xf8
    uint8_t padfc[0x4];
    float m100; // +0x100
    float m104; // +0x104
    float m108; // +0x108
    uint8_t pad10c[0x4];
    int m110; // +0x110
    uint8_t pad114[0xc];
    float m120; // +0x120
    uint8_t pad124[0xc];
    float m130; // +0x130
    float m134; // +0x134
    float m138; // +0x138
    float m13c; // +0x13c
    float m140; // +0x140
    float m144; // +0x144
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void MovementHandlerUpdateDataSmallDelta_ctor(void*);

Object* MovementUpdateDataSmallDelta_ctor(Object* apArg1, float apArg2)
{
    apArg1->m4 = 0;
    (&apArg1->m0)[0] = apArg2;
    apArg1->m8 = apArg2;
    MovementHandlerUpdateDataSmallDelta_ctor(&apArg1->m10);
    apArg1->mf0 = NiPoint3_ZERO_2;
    apArg1->mf4 = NiPoint3_ZERO_y;
    apArg1->mf8 = NiPoint3_ZERO_z;
    apArg1->m100 = NiPoint3_ZERO_2;
    apArg1->m104 = NiPoint3_ZERO_y;
    (&apArg1->m108)[0] = NiPoint3_ZERO_z;
    apArg1->m120 = apArg2;
    apArg1->m110 = 0;
    apArg1->m130 = NiPoint3_ZERO_2;
    apArg1->m134 = NiPoint3_ZERO_y;
    apArg1->m138 = NiPoint3_ZERO_z;
    apArg1->m13c = NiPoint3_ZERO_2;
    apArg1->m140 = NiPoint3_ZERO_y;
    apArg1->m144 = NiPoint3_ZERO_z;
    return apArg1;
}
}   // namespace ns_MovementUpdateDataSmallDelta_ctor

// @f4 0x1424f0dd0
namespace ns_BSScrapArray_BSTTuple_char_unsigned_int_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_char_unsigned_int_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_char_unsigned_int_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_char_unsigned_int_dtor

// @f4 0x1424f0e10
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x1424f0e40
namespace ns_BSTArray_dtor_MovementControllerAI {
class BSFixedString
{
public:
	~BSFixedString();

	const char* data;
};

struct NamedEntry {
	BSFixedString name;
	uint64_t value;
};

// Inline storage for eleven entries, or a heap block when bit 31 of the capacity is clear.
class SmallEntryAllocator
{
public:
	void BSTSmallArrayHeapAllocatorCore_Deallocate();

	uint32_t IsLocal() const { return capacity >> 31; }
	NamedEntry* GetData() { return IsLocal() ? reinterpret_cast<NamedEntry*>(storage.local) : storage.heap; }

	uint32_t capacity;
	uint32_t pad04;
	union {
		NamedEntry* heap;
		char local[0xb0];
	} storage;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

struct NamedEntryArray : SmallEntryAllocator, BSTArrayBase {
	void BSTArray_dtor_MovementControllerAI();
};

// Releases every entry's name, frees the block and empties the array.
void NamedEntryArray::BSTArray_dtor_MovementControllerAI()
{
	if (GetData()) {
		uint32_t count = size;
		NamedEntry* item = GetData();
		for (uint32_t i = 0; i < count; ++i) {
			item->~NamedEntry();
			++item;
		}
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		size = 0;
	}
	BSTArrayBase_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MovementControllerAI

// @f4 0x1424f0ec0
namespace ns_BSTArray_dtor_MovementControllerAI_2 {
// A refcounted object: vtable at +0, refcount at +8.
struct RefObject {
    virtual void Release(int flags);
    long refCount;
};

// The owning structure: an 8-byte lock, then the heap allocator block, then the element count.
struct BSTRefArray {
    BSSpinLock lock;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void BSScrapArrayAllocator_Deallocate(BSTRefArray* array);
extern void* BSTArrayBase_dtor(void* sizeField);

void* BSTArray_dtor_MovementControllerAI_2(BSTRefArray* self)
{
    RefObject** data = static_cast<RefObject**>(self->allocator.data);
    if (data) {
        unsigned int count = self->base.size;
        if (count != 0) {
            RefObject** it = data;
            size_t n = count;
            do {
                RefObject* object = *it;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    object->Release(1);
                }
                ++it;
            } while (--n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->base.size = 0;
    }
    return BSTArrayBase_dtor(&self->base.size);
}
}   // namespace ns_BSTArray_dtor_MovementControllerAI_2

// @f4 0x1424f0f30
namespace ns_BSTArray_dtor_MovementControllerAI_3 {
// src: PC_PDB_2019 0x1424f0f30
// BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> >::~BSTArray()
// (BSPathfinding/MovementControllerAI.cpp): releases the agents, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// A movement agent (reduced: reference count at +8, deleted through its virtual destructor).
class MovementAgent
{
public:
    virtual ~MovementAgent();

    volatile long uiRefCount;   // 08
};

class MovementControllerAI
{
public:
    // src: PC_PDB_2019 (MovementControllerAI::ActiveAgentSmartPtr: an agent pointer whose low bit is a flag)
    class ActiveAgentSmartPtr
    {
    public:
        ~ActiveAgentSmartPtr()
        {
            uiBits &= ~(uintptr_t)1;
            MovementAgent* agent = (MovementAgent*)uiBits;
            if (agent && _InterlockedDecrement(&agent->uiRefCount) == 0)
                delete agent;
        }

        uintptr_t uiBits;
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<MovementControllerAI::ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> >;
}   // namespace ns_BSTArray_dtor_MovementControllerAI_3

// @f4 0x1424f0fc0
namespace ns_BSTArray_dtor_MovementControllerAI_4 {
struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long references;
};

struct TaggedReference
{
    uintptr_t value;

    void Release()
    {
        if (value &= ~uintptr_t(1))
        {
            RefCounted* object = reinterpret_cast<RefCounted*>(value);
            if (_InterlockedDecrement(&object->references) == 0)
            {
                object->Destroy(1);
            }
        }
    }
};

struct SmallReferenceArray
{
    uint32_t capacityAndStorage;
    union
    {
        TaggedReference* allocated;
        TaggedReference local[2];
    } entries;
    uint32_t count;

    TaggedReference* Data()
    {
        const uint32_t inlineStorage = capacityAndStorage >> 31;
        return inlineStorage ? entries.local : entries.allocated;
    }

    void BSTArray_dtor_MovementControllerAI_4();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void SmallReferenceArray::BSTArray_dtor_MovementControllerAI_4()
{
    if (Data())
    {
        const uint32_t entryCount = count;
        TaggedReference* entry = Data();
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                entry->Release();
                ++entry;
            }
            while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        count = 0;
    }
    return BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_MovementControllerAI_4

// @f4 0x1424f1060
namespace ns_BSTObjectArena_dtor_MovementControllerAI {
extern "C" void VelocityObstacle_ObstacleMovingSphere_dtor(void* item);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint8_t data[28];

    ~Item() { VelocityObstacle_ObstacleMovingSphere_dtor(this); }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_MovementControllerAI

// @f4 0x1424f1180
namespace ns_BSTObjectArena_dtor_MovementControllerAI_2 {
extern "C" void VelocityObstacle_ObstaclePolygon_dtor(void* item);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint8_t data[168];
    ~Item() { VelocityObstacle_ObstaclePolygon_dtor(this); }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_MovementControllerAI_2

// @f4 0x1424f13c0
namespace ns_MovementHandlerUpdateDataSmallDelta_dtor {
extern "C" {
    void BSTObjectArena_dtor_MovementControllerAI_2(void* param);
    void BSTObjectArena_dtor_MovementControllerAI(void* param);
}

void MovementHandlerUpdateDataSmallDelta_dtor(void* self) {
    BSTObjectArena_dtor_MovementControllerAI_2((uint8_t*)self + 0x40);
    BSTObjectArena_dtor_MovementControllerAI(self);
}
}   // namespace ns_MovementHandlerUpdateDataSmallDelta_dtor

// @f4 0x1424f13e0
namespace ns_MovementUpdateDataLargeDelta_dtor {
// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();

    const char* data;
};

class BSTArray_1424f13e0 : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~BSTArray_1424f13e0() throw()
    {
        if (data)
        {
            if (size != 0)
            {
                BSFixedString_dtor_* item = (BSFixedString_dtor_*)data;
                for (size_t n = size; n != 0; --n, ++item)
                    item->~BSFixedString_dtor_();
            }
            Deallocate();
            size = 0;
        }
    }
};

struct MovementUpdateDataLargeDelta
{
    ~MovementUpdateDataLargeDelta() throw();
    char pad00[0x20];
    BSTArray_1424f13e0 names;
};
// src: PC_PDB_2019 0x1424f13e0
MovementUpdateDataLargeDelta::~MovementUpdateDataLargeDelta() throw()
{
}
}   // namespace ns_MovementUpdateDataLargeDelta_dtor

// @f4 0x1424f1450
namespace ns_MovementUpdateDataSmallDelta_dtor {
void BSTObjectArena_dtor_MovementControllerAI_2(void* member);
void BSTObjectArena_dtor_MovementControllerAI(void* member);

// Tears down the part at +0x10: first its member at +0x40 (BSTObjectArena_dtor_MovementControllerAI_2), then the part itself (BSTObjectArena_dtor_MovementControllerAI).
void MovementUpdateDataSmallDelta_dtor(char* object)
{
    char* part = object + 0x10;
    BSTObjectArena_dtor_MovementControllerAI_2(part + 0x40);
    BSTObjectArena_dtor_MovementControllerAI(part);
}
}   // namespace ns_MovementUpdateDataSmallDelta_dtor

// @f4 0x1424f16d0
namespace ns_RegisterWithController_MovementAgent_operator_call {
struct MovementContext;
struct MovementStage;

struct MovementStageDispatch
{
    void (*destroy)(MovementStage* stage);
    void (*initialize)(MovementStage* stage);
    void (*start)(MovementStage* stage);
    void (*stop)(MovementStage* stage);
    void (*setContext)(MovementStage* stage, MovementContext* context);
};

struct MovementStage
{
    const MovementStageDispatch* dispatch;
};

struct StageContextVisitor
{
    MovementContext* context;

    uint32_t RegisterWithController_MovementAgent_operator_call(MovementStage* stage);
};

uint32_t StageContextVisitor::RegisterWithController_MovementAgent_operator_call(MovementStage* stage)
{
    stage->dispatch->setContext(stage, context);
    return 1;
}
}   // namespace ns_RegisterWithController_MovementAgent_operator_call

// @f4 0x1424f16f0
namespace ns_RegisterWithController_MovementArbiter_operator_call {
struct Visitor {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Visit(void* value);
};

// Lets the visitor it is given visit the pointer the object holds in its first field (the visitor's fifth virtual
// function); returns 1.
uint32_t RegisterWithController_MovementArbiter_operator_call(void** object, Visitor* visitor)
{
    visitor->Visit(*object);
    return 1;
}
}   // namespace ns_RegisterWithController_MovementArbiter_operator_call

// @f4 0x1424f1710
namespace ns_AddAgentToArbiters_AddAgentToArbiter_operator_call {
struct Visitor {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's sixteenth virtual function); returns 1.
uint32_t AddAgentToArbiters_AddAgentToArbiter_operator_call(void* object, Visitor* visitor)
{
    visitor->Visit(object);
    return 1;
}
}   // namespace ns_AddAgentToArbiters_AddAgentToArbiter_operator_call

// @f4 0x1424f1730
namespace ns_AddAgentToArbiters_operator_call {
// src: PC_PDB_2019 0x1424f1730

namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 1,
        ForEachResult_Stop = 2
    };
}

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

template <class T>
struct BSScrapArray
{
    char pad0[8];
    T* m_pData;
    char pad10[8];
    unsigned int m_uiSize;
    char pad1c[4];
};

struct MovementAgent
{
    void* m_vtable;
    volatile long m_refCount;
    char pad[4];
    void* pMovementState;
};

struct ActiveAgentSmartPtr
{
    MovementAgent* m_p;

    ActiveAgentSmartPtr(MovementAgent* p) throw() : m_p(p)
    {
        if (p)
            _InterlockedIncrement(&p->m_refCount);
    }
    ~ActiveAgentSmartPtr() throw() {}
};

static inline void releaseAgent(MovementAgent* p) throw()
{
    if (p && _InterlockedDecrement(&p->m_refCount) == 0)
        ((void (*)(MovementAgent*, int))(*(void***)p)[0])(p, 1);
}

struct ArbiterSmartPtr
{
    void* m_bits;
    void* get() const throw() { return (void*)((uintptr_t)m_bits & ~(uintptr_t)1); }
};

struct ActiveAgentArray
{
    char pad0[0x10];
    unsigned int m_uFlags;
    unsigned int m_uUnused;
    union
    {
        ArbiterSmartPtr* m_pData;
        ArbiterSmartPtr m_inline[1];
    };
};

struct AddAgentToArbiters
{
    ActiveAgentArray* m_pAgents;
    BSScrapArray<BSTTuple<unsigned int, unsigned int> >* m_pMappingArray;

    BSContainer::ForEachResult operator()(MovementAgent* apAgent) throw();
};

extern "C" unsigned int TupleFirstIndexMapping_BSTTuple_u_int_u_int(BSTTuple<unsigned int, unsigned int> const&);

// src: PC_PDB_2019 0x1424f1730
BSContainer::ForEachResult AddAgentToArbiters::operator()(MovementAgent* apAgent) throw()
{
    ActiveAgentSmartPtr attachAgent(apAgent);
    BSScrapArray<BSTTuple<unsigned int, unsigned int> > const& arMappingArray = *m_pMappingArray;
    ActiveAgentArray& arbiters = *m_pAgents;

    for (unsigned int i = 0; i < arMappingArray.m_uiSize; ++i)
    {
        BSTTuple<unsigned int,unsigned int> const* const tupleData = arMappingArray.m_pData;
        unsigned int index = TupleFirstIndexMapping_BSTTuple_u_int_u_int(tupleData[i]);
        ArbiterSmartPtr* data = (arbiters.m_uFlags & 0x80000000u)
            ? (ArbiterSmartPtr*)arbiters.m_inline : arbiters.m_pData;
        ArbiterSmartPtr& arbiter = data[index];
        void* obj = arbiter.get();
        ((void (*)(void*, ActiveAgentSmartPtr*))(*(void***)obj)[0x78 / 8])(obj, &attachAgent);
    }
    releaseAgent(attachAgent.m_p);
    return BSContainer::ForEachResult_Continue;
}
}   // namespace ns_AddAgentToArbiters_operator_call

// @f4 0x1424f17f0
namespace ns_MovementControllerAI_KillAgentFunctor_DetachAgentFromArbiter_operator_call {
class Node
{
public:
    virtual void v0();
    virtual void* GetKey();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15();
    virtual void Visit(void* context);
};

class Lookup
{
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* Find(void* key);
};

struct Context
{
    Lookup* lookup;
};

uint64_t MovementControllerAI_KillAgentFunctor_DetachAgentFromArbiter_operator_call(Context* context, Node* node)
{
    Lookup* lookup = context->lookup;
    if (lookup->Find(node->GetKey()))
        node->Visit(context);
    return 1;
}
}   // namespace ns_MovementControllerAI_KillAgentFunctor_DetachAgentFromArbiter_operator_call

// @f4 0x1424f19a0
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_MovementControllerAI {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTArrayAllocatorFunctor_scalar_deleting_dtor_MovementControllerAI(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTArrayAllocatorFunctor_scalar_deleting_dtor_MovementControllerAI(uint32_t flags)
{
    vftable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_MovementControllerAI

// @f4 0x1424f19f0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_MovementControllerAI {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_MovementControllerAI(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_MovementControllerAI

// @f4 0x1424f1a60
namespace ns_BSTSmartPointer_scalar_deleting_dtor_MovementControllerAI_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_MovementControllerAI_2(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_MovementControllerAI_2

// @f4 0x1424f1ad0
namespace ns_BSTTuple_BSFixedString_IMovementInterface_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_IMovementInterface_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_BSFixedString_IMovementInterface_scalar_deleting_dtor

// @f4 0x1424f1b30
namespace ns_MovementControllerAI_ActiveAgentSmartPtr_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

extern "C" void* MovementControllerAI_ActiveAgentSmartPtr_scalar_deleting_dtor(uint64_t* self, int flags)
{
    *self &= 0xFFFFFFFFFFFFFFFEULL;
    RefCounted* obj = reinterpret_cast<RefCounted*>(*self);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_MovementControllerAI_ActiveAgentSmartPtr_scalar_deleting_dtor

// @f4 0x1424f1ba0
namespace ns_MovementControllerAI_ActiveArbiterSmartPtr_scalar_deleting_dtor {
// A reference-counted object behind the holder's value word.
struct RefCounted
{
    void** vtable;     // 0x00
    long count;        // 0x08
};

// A holder whose value word is a reference-counted pointer with one low flag bit.
struct Holder
{
    uint64_t value;  // 0x00
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

// Drops the holder's reference and, when asked to, runs the release pass.
Holder* MovementControllerAI_ActiveArbiterSmartPtr_scalar_deleting_dtor(Holder* holder, int flags)
{
    holder->value &= ~(uint64_t)1;
    RefCounted* object = (RefCounted*)holder->value;
    if (object != nullptr)
    {
        if (_InterlockedDecrement(&object->count) == 0)
            ((void (*)(RefCounted*, int))object->vtable[0])(object, 1);
    }

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }
    return holder;
}
}   // namespace ns_MovementControllerAI_ActiveArbiterSmartPtr_scalar_deleting_dtor

// @f4 0x1424f1c10
namespace ns_BSPathingStreamSimpleBufferRead_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSPathingStreamRead, vtable slot 0 is its scalar deleting destructor)
class BSPathingStreamRead
{
public:
	virtual ~BSPathingStreamRead() {}

	void* BSPathingStreamSimpleBufferRead_scalar_deleting_dtor(unsigned int flags);
};

void* BSPathingStreamRead::BSPathingStreamSimpleBufferRead_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPathingStreamRead::~BSPathingStreamRead();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPathingStreamSimpleBufferRead_scalar_deleting_dtor

// @f4 0x1424f1c60
namespace ns_IMovementControllerDataTracker_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementControllerDataTracker, vtable slot 0 is its scalar deleting destructor)
class IMovementControllerDataTracker
{
public:
	virtual ~IMovementControllerDataTracker() {}

	void* IMovementControllerDataTracker_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementControllerDataTracker::IMovementControllerDataTracker_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementControllerDataTracker::~IMovementControllerDataTracker();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementControllerDataTracker_scalar_deleting_dtor

// @f4 0x1424f1cb0
namespace ns_IMovementControllerRegisterInterface_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementControllerRegisterInterface, vtable slot 0 is its scalar deleting destructor)
class IMovementControllerRegisterInterface
{
public:
	virtual ~IMovementControllerRegisterInterface() {}

	void* IMovementControllerRegisterInterface_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementControllerRegisterInterface::IMovementControllerRegisterInterface_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementControllerRegisterInterface::~IMovementControllerRegisterInterface();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementControllerRegisterInterface_scalar_deleting_dtor

// @f4 0x1424f1d00
namespace ns_MovementControllerAI_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x20];
};

struct Member30
{
	char data[0x18];
};

struct Member48
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	Member30 k30;
	Member48 k48;
};
extern void* MovementControllerAI_vftable[];
void MovementControllerAI_DestroyAllAgents(Object* apThis);
void BSTArray_dtor_MovementControllerAI(void* apThis);
void BSTArray_dtor_MovementControllerAI_3(void* apThis);
void BSTArray_dtor_MovementControllerAI_4(void* apThis);
extern void* IMovementControllerRegisterInterface_vftable[];

Object* MovementControllerAI_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MovementControllerAI_vftable;
	MovementControllerAI_DestroyAllAgents(apThis);
	BSTArray_dtor_MovementControllerAI(&apThis->k48);
	BSTArray_dtor_MovementControllerAI_3(&apThis->k30);
	BSTArray_dtor_MovementControllerAI_4(&apThis->k10);
	apThis->pVtable = IMovementControllerRegisterInterface_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MovementControllerAI_scalar_deleting_dtor

// @f4 0x1424f1d90
namespace ns_MovementControllerNullDataTracker_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMovementControllerDataTracker, vtable slot 0 is its scalar deleting destructor)
class IMovementControllerDataTracker
{
public:
	virtual ~IMovementControllerDataTracker() {}

	void* MovementControllerNullDataTracker_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementControllerDataTracker::MovementControllerNullDataTracker_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementControllerDataTracker::~IMovementControllerDataTracker();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementControllerNullDataTracker_scalar_deleting_dtor

// @f4 0x1424f1de0
namespace ns_VelocityObstacle_ObstacleMovingSphere_scalar_deleting_dtor {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void VelocityObstacle_ObstacleMovingSphere_dtor(void* object);
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: reasoned name; invokes destruction and optionally frees the object.
void* DestroyAndOptionallyFreeObject(void* object, unsigned int flags)
{
    VelocityObstacle_ObstacleMovingSphere_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_VelocityObstacle_ObstacleMovingSphere_scalar_deleting_dtor

// @f4 0x1424f1e40
namespace ns_VelocityObstacle_ObstaclePolygon_scalar_deleting_dtor {
extern "C" void VelocityObstacle_ObstaclePolygon_dtor(void* a, int b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

// VelocityObstacle_ObstaclePolygon_scalar_deleting_dtor: staged object, name unknown.
void* VelocityObstacle_ObstaclePolygon_scalar_deleting_dtor(void* thisPtr, int arg) {
    VelocityObstacle_ObstaclePolygon_dtor(thisPtr, arg);
    if (arg & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_VelocityObstacle_ObstaclePolygon_scalar_deleting_dtor

// @f4 0x1424f1ea0
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_Add {
// BSTTuple<uint,uint>
struct BSTTupleUintUint {
    BSTTupleUintUint(const BSTTupleUintUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<uint,uint>, BSScrapArrayAllocator>
struct BSTTupleUintUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArrayScrap::Add(const BSTTupleUintUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintUint*>(data)[index]) BSTTupleUintUint(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSScrapArrayAllocator_Add

// @f4 0x1424f1f10
namespace ns_BSTArray_Add_MovementControllerAI_ActiveAgentSmartPtr {
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];

struct SceneObject
{
    const void* dispatch;
    volatile long references;
};

struct TaggedReference
{
    uintptr_t value;

    TaggedReference(const TaggedReference& source)
        : value(source.value & ~uintptr_t(1))
    {
        if (value)
            _InterlockedIncrement(&reinterpret_cast<SceneObject*>(value)->references);
        value = source.value;
    }
};

struct SmallArray
{
    uint32_t capacityAndMode;
    union
    {
        TaggedReference* heapEntries;
        uintptr_t inlineEntry;
    };
    uint32_t size;

    TaggedReference* Data()
    {
        if (capacityAndMode & 0x80000000u)
            return reinterpret_cast<TaggedReference*>(&inlineEntry);
        return heapEntries;
    }
};

struct AllocationPolicy
{
    const void* dispatch;
    SmallArray* array;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* size, AllocationPolicy* policy, uint32_t capacity, uint32_t stride);

uint32_t BSTArray_Add_MovementControllerAI_ActiveAgentSmartPtr(SmallArray* array, const TaggedReference& entry)
{
    uint32_t capacity = array->capacityAndMode & 0x7fffffffu;
    AllocationPolicy policy = { BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->size, &policy, capacity, sizeof(TaggedReference));
    if (index != uint32_t(-1))
        new (array->Data() + index) TaggedReference(entry);
    return index;
}
}   // namespace ns_BSTArray_Add_MovementControllerAI_ActiveAgentSmartPtr

// @f4 0x1424f1fa0
namespace ns_BSTArray_Add_MovementControllerAI_ActiveArbiterSmartPtr {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* GetData() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(local) : heap; }
    __forceinline uint32_t GetCapacity() const { return capacityAndFlags & 0x7fffffff; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

inline void* operator new(size_t, void* where) { return where; }

struct RefCounted {
    uint64_t unk00;
    volatile long refCount;
};

struct TaggedPointer {
    __forceinline TaggedPointer(const TaggedPointer& other) {
        uintptr_t object = other.value & ~static_cast<uintptr_t>(1);
        value = object;
        if (object) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(object)->refCount);
        }
        value = other.value;
    }

    uintptr_t value;
};

struct TaggedPointerList {
    uint32_t BSTArray_Add_MovementControllerAI_ActiveArbiterSmartPtr(const TaggedPointer* pointer);

    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// Appends a copy of pointer; returns its index.
uint32_t TaggedPointerList::BSTArray_Add_MovementControllerAI_ActiveArbiterSmartPtr(const TaggedPointer* pointer) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.GetCapacity(), sizeof(TaggedPointer));
    if (index != 0xffffffff) {
        new (&static_cast<TaggedPointer*>(allocator.GetData())[index]) TaggedPointer(*pointer);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MovementControllerAI_ActiveArbiterSmartPtr

// @f4 0x1424f2030
namespace ns_BSTArray_AddUninitialized_MovementControllerAI {
struct BSTTupleCharUint;  // BSTTuple<char*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<char*,uint>, BSScrapArrayAllocator>
struct BSTTupleCharUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCharUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<char*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerAI

// @f4 0x1424f2070
namespace ns_BSTArray_AddUninitialized_MovementControllerAI_2 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0xb0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_MovementControllerAI();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_MovementControllerAI()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0xb0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerAI_2

// @f4 0x1424f20b0
namespace ns_BSTArray_AddUninitialized_MovementControllerAI_3 {
struct BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerMovementArbiterBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<MovementArbiter,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerAI_3

// @f4 0x1424f20f0
namespace ns_BSTArray_AddUninitialized_MovementControllerAI_4 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized_MovementControllerAI_2(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerAI_4

// @f4 0x1424f2130
namespace ns_BSTArray_AddUninitialized_MovementControllerAI_5 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_MovementControllerAI_3();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_MovementControllerAI_3()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementControllerAI_5

// @f4 0x1424f2170
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 176); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Allocate

// @f4 0x1424f2180
namespace ns_BSTSmallArrayHeapAllocator_176_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_176_Allocate(void* apArg1, void* apArg2, void* apArg3)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, apArg2, apArg3, 0xb0);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_176_Allocate

// @f4 0x1424f2190
namespace ns_ArrayIndexMapping {
// Returns the argument unchanged.
int ArrayIndexMapping_u_int(int value) { return value; }
}   // namespace ns_ArrayIndexMapping

// @f4 0x1424f21a0
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_Clear {
struct ScratchHeap;

struct ScratchArray
{
    ScratchHeap* heap;
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_Clear(bool releaseStorage);
};

void BSScrapArrayAllocator_Deallocate(ScratchArray* array);

void ScratchArray::BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_Clear(bool releaseStorage)
{
    if (entries)
    {
        if (releaseStorage)
            BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x1424f21d0
namespace ns_BSTArray_Clear_MovementControllerAI {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_1424f21d0 {
    uint8_t raw[0x10];
    ~_Elem_1424f21d0() { BSFixedString_dtor(this); }
};

struct _SmallArr_1424f21d0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0xb0];
    };
    uint32_t size;

    _Elem_1424f21d0* Data() {
        return local ? (_Elem_1424f21d0*)inlineBuf : (_Elem_1424f21d0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_1424f21d0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_1424f21d0();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_1424f21d0::ClearElements(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_1424f21d0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementControllerAI

// @f4 0x1424f2260
namespace ns_BSTArray_Clear_MovementControllerAI_2 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public: // members
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A reference-counted object deleted through its virtual destructor.
class ScrapArrayRefObject {
public: // members
    virtual ~ScrapArrayRefObject();

    volatile long refCount;
};

// A BSTArray of smart pointers on the scrap heap.
struct RefObjectScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(RefObjectScrapArray* array);  // frees the allocator's block

// src: reasoned name (releases every item, optionally frees the block, and empties the array)
void BSTArray_Clear_MovementControllerAI(RefObjectScrapArray* array, bool freeMemory)
{
    ScrapArrayRefObject** entry = static_cast<ScrapArrayRefObject**>(array->allocator.data);
    if (entry) {
        if (array->base.size) {
            uint64_t remaining = array->base.size;
            do {
                ScrapArrayRefObject* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                    delete object;
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementControllerAI_2

// @f4 0x1424f22e0
namespace ns_BSTArray_Clear_MovementControllerAI_3 {
struct RefObj
{
    virtual void DeleteThis(int doFree);
    volatile long refCount;   // 0x08
};

struct PtrArray
{
    unsigned int flags;       // 0x00, bit 31 = inline storage
    RefObj* storage; // 0x08
    unsigned int count;       // 0x10
    RefObj** Data() { return (flags >> 31) ? &storage : (RefObj**)storage; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
    void BSTArray_Clear_MovementControllerAI_2(bool freeStorage);
};

void PtrArray::BSTArray_Clear_MovementControllerAI_2(bool freeStorage)
{
    if (Data())
    {
        unsigned int n = count;
        RefObj** data = Data();
        for (unsigned int i = 0; i < n; ++i)
        {
            uintptr_t* slot = (uintptr_t*)&data[i];
            *slot &= ~(uintptr_t)1;
            RefObj* p = (RefObj*)*slot;
            if (p && _InterlockedDecrement(&p->refCount) == 0)
                p->DeleteThis(1);
        }
        if (freeStorage) BSTSmallArrayHeapAllocatorCore_Deallocate();
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementControllerAI_3

// @f4 0x1424f2370
namespace ns_BSTArray_Clear_MovementControllerAI_4 {
struct RefCounted
{
    virtual void Destroy(uint32_t flags);
    long references;
};

struct TaggedReference
{
    uintptr_t value;

    void Release()
    {
        if (value &= ~uintptr_t(1))
        {
            RefCounted* object = reinterpret_cast<RefCounted*>(value);
            if (_InterlockedDecrement(&object->references) == 0)
            {
                object->Destroy(1);
            }
        }
    }
};

struct SmallReferenceArray
{
    uint32_t capacityAndStorage;
    union
    {
        TaggedReference* allocated;
        TaggedReference local[2];
    } entries;
    uint32_t count;

    TaggedReference* Data()
    {
        const uint32_t inlineStorage = capacityAndStorage >> 31;
        return inlineStorage ? entries.local : entries.allocated;
    }

    void BSTArray_Clear_MovementControllerAI_3(bool freeStorage);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallReferenceArray* array);


void SmallReferenceArray::BSTArray_Clear_MovementControllerAI_3(bool freeStorage)
{
    if (Data())
    {
        const uint32_t entryCount = count;
        TaggedReference* entry = Data();
        if (entryCount)
        {
            size_t remaining = entryCount;
            do
            {
                entry->Release();
                ++entry;
            }
            while (--remaining);
        }
        if (freeStorage)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        count = 0;
    }

}
}   // namespace ns_BSTArray_Clear_MovementControllerAI_4

// @f4 0x1424f2400
namespace ns_BSTObjectArena_Clear_MovementControllerAI {
extern "C" void VelocityObstacle_ObstacleMovingSphere_dtor(void* item);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint8_t data[28];

    ~Item() {
        VelocityObstacle_ObstacleMovingSphere_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_MovementControllerAI

// @f4 0x1424f2550
namespace ns_BSTObjectArena_Clear_MovementControllerAI_2 {
extern "C" void VelocityObstacle_ObstaclePolygon_dtor(void* item);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint8_t data[168];

    ~Item() {
        VelocityObstacle_ObstaclePolygon_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_MovementControllerAI_2

// @f4 0x1424f26a0
namespace ns_BSTObjectArena_ClearFront_MovementControllerAI {
void VelocityObstacle_ObstacleMovingSphere_dtor(void* item);
void BSTObjectArena_RemoveHeadPage_MovementControllerAI(void* allocator, bool flag);

// Destroys the current 0x1C-byte item (VelocityObstacle_ObstacleMovingSphere_dtor) and steps the cursor (+0x30); past the end of the 0x380-byte
// block (+0x8) moves on with BSTObjectArena_RemoveHeadPage_MovementControllerAI. Lowers the count at +0x38 either way.
void BSTObjectArena_ClearFront_MovementControllerAI(char** allocator, bool flag)
{
    VelocityObstacle_ObstacleMovingSphere_dtor(allocator[6]);
    char* blockEnd = allocator[1] + 0x380;
    allocator[6] += 0x1C;
    if (allocator[6] >= blockEnd) {
        BSTObjectArena_RemoveHeadPage_MovementControllerAI(allocator, flag);
    }
    --*reinterpret_cast<uint32_t*>(allocator + 7);
}
}   // namespace ns_BSTObjectArena_ClearFront_MovementControllerAI

// @f4 0x1424f26f0
namespace ns_BSTObjectArena_ClearFront_MovementControllerAI_2 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x20];
	unsigned __int64 u30;
	unsigned int u38;
};

void VelocityObstacle_ObstaclePolygon_dtor(unsigned __int64);
void BSTObjectArena_RemoveHeadPage_MovementControllerAI_2(Object*, unsigned int);

void BSTObjectArena_ClearFront_MovementControllerAI_2(Object* apThis, unsigned char auiArg1)
{
	VelocityObstacle_ObstaclePolygon_dtor(apThis->u30);
	unsigned __int64 v0 = apThis->u8;
	apThis->u30 = apThis->u30 + 0xa8;
	if (apThis->u30 >= (v0 + 0x1500))
	{
	BSTObjectArena_RemoveHeadPage_MovementControllerAI_2(apThis, (unsigned char)((unsigned char)auiArg1));
	}
	--apThis->u38;
}
}   // namespace ns_BSTObjectArena_ClearFront_MovementControllerAI_2

// @f4 0x1424f2740
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_176_Deallocate

// @f4 0x1424f2750
namespace ns_BSTSmallArrayHeapAllocator_176_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_176_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_176_Deallocate

// @f4 0x1424f2760
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_DestructItems

// @f4 0x1424f2770
namespace ns_BSTArray_DestructItems_MovementControllerAI {
struct BSFixedString
{
    ~BSFixedString();
    uint8_t unknown000[0x10];
};

struct StringArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    BSFixedString* strings;
};

void BSTArray_DestructItems_MovementControllerAI(StringArray* object, uint32_t index, uint32_t count)
{
    BSFixedString* base;
    if (object->flags & 0x80000000)
        base = (BSFixedString*)&object->strings;
    else
        base = object->strings;
    BSFixedString* current = base + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            current->BSFixedString::~BSFixedString();
            ++current;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_MovementControllerAI

// @f4 0x1424f27c0
namespace ns_BSTArray_DestructItems_MovementControllerAI_2 {
// Base of reference-counted engine objects (NiRefObject).
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 0x08
};

// Smart pointer holding one reference (NiPointer).
struct RefObjectPointer
{
    NiRefObject* object;

    ~RefObjectPointer()
    {
        NiRefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

// Array of smart pointers with its element block at 0x08.
struct RefObjectArray
{
    void* vtable;
    RefObjectPointer* items;  // 0x08

    void BSTArray_DestructItems_MovementControllerAI_2(uint32_t first, uint32_t count);
};

// Releases count elements starting at first.
void RefObjectArray::BSTArray_DestructItems_MovementControllerAI_2(uint32_t first, uint32_t count)
{
    RefObjectPointer* item = &items[first];
    for (uint32_t i = 0; i < count; ++i)
        item[i].~RefObjectPointer();
}
}   // namespace ns_BSTArray_DestructItems_MovementControllerAI_2

// @f4 0x1424f2810
namespace ns_BSTArray_DestructItems_MovementControllerAI_3 {
struct HkObject
{
    virtual void Destroy(uint32_t flags);

    volatile long refCount;
};

struct HkArray
{
    uint32_t flags;                 // 0x00 (top bit: inline storage)
    uint32_t pad04;
    uint64_t slots[1];              // 0x08 (inline storage, or a pointer when the top bit of flags is clear)

    void BSTArray_DestructItems_MovementControllerAI_3(uint32_t first, uint32_t count);
};

void HkArray::BSTArray_DestructItems_MovementControllerAI_3(uint32_t first, uint32_t count)
{
    uint64_t* base = (flags & 0x80000000) ? slots : *(uint64_t**)&slots[0];
    uint64_t* p = base + first;
    for (uint32_t i = 0; i < count; ++i)
    {
        *p &= ~1ULL;
        HkObject* o = (HkObject*)*p;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
        ++p;
    }
}
}   // namespace ns_BSTArray_DestructItems_MovementControllerAI_3

// @f4 0x1424f2870
namespace ns_BSTArray_DestructItems_MovementControllerAI_4 {
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    long refCount;
};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
        uintptr_t taggedArbiter;
    public:
        ~ActiveArbiterSmartPtr() {
            taggedArbiter &= ~uintptr_t(1);
            MovementArbiter* arbiter = reinterpret_cast<MovementArbiter*>(taggedArbiter);
            if (arbiter && _InterlockedDecrement(&arbiter->refCount) == 0)
                delete arbiter;
        }
    };
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1424f2870
void BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> >::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    MovementControllerAI::ActiveArbiterSmartPtr* first = static_cast<MovementControllerAI::ActiveArbiterSmartPtr*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~ActiveArbiterSmartPtr();
}
}   // namespace ns_BSTArray_DestructItems_MovementControllerAI_4

// @f4 0x1424f28d0
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_InitialReserve

// @f4 0x1424f2910
namespace ns_BSTArray_InitialReserve_MovementControllerAI {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_MovementControllerAI(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_MovementControllerAI(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_MovementControllerAI

// @f4 0x1424f2950
namespace ns_BSTArray_InitialReserve_MovementControllerAI_2 {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x10), callback, count, 0x8);
}
}   // namespace ns_BSTArray_InitialReserve_MovementControllerAI_2

// @f4 0x1424f2990
namespace ns_BSTArray_InitialReserve_MovementControllerAI_3 {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x8);
}
}   // namespace ns_BSTArray_InitialReserve_MovementControllerAI_3

// @f4 0x1424f29d0
namespace ns_MovementControllerAI_KillArbiter {
class DispatchInterface_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_27 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t MovementControllerAI_KillArbiter(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = (*reinterpret_cast<const uint64_t*>(arg1) & 0xfffffffffffffffeULL);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface_17*>((value2 & 0xfffffffffffffffeULL))->Invoke();
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface_27*>((value5 & 0xfffffffffffffffeULL))->Invoke();
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface_34*>((value8 & 0xfffffffffffffffeULL))->Invoke();
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    reinterpret_cast<DispatchInterface_41*>((value11 & 0xfffffffffffffffeULL))->Invoke();
    return 1;
}
}   // namespace ns_MovementControllerAI_KillArbiter

// @f4 0x1424f2a20
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_MoveItems {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_MoveItems(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_MoveItems

// @f4 0x1424f2a50
namespace ns_BSTArray_MoveItems_MovementControllerAI {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array : public BSTSmallArrayHeapAllocator<0xB0>, public BSTArrayBase {
};

// Moves `count` 16-byte items of an array with a 0xB0-byte inline buffer from index `source` to index `target`.
void BSTArray_MoveItems_MovementControllerAI(Array* array, uint32_t target, uint32_t source, uint32_t count)
{
    array->MoveItems(array->GetData(), target, source, count, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_MovementControllerAI

// @f4 0x1424f2a90
namespace ns_BSTArray_MoveItems_MovementControllerAI_2 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace ns_BSTArray_MoveItems_MovementControllerAI_2

// @f4 0x1424f2ad0
namespace ns_BSTArray_MoveItems_MovementControllerAI_3 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace ns_BSTArray_MoveItems_MovementControllerAI_3

// @f4 0x1424f2bd0
namespace ns_BSTSingletonImplicit_MovementControllerNullDataTracker_QInstance {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int BSTSingletonImplicit_initBarrier_50;
extern uint32_t BSTSingletonImplicit_local_static_guard_59;
extern StaticObject BSTSingletonImplicit_instance_49;
extern char MovementControllerNullDataTracker_vftable;
extern void atexit_BSTSingletonImplicit_instance_MovementControllerAI();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_MovementControllerNullDataTracker_QInstance()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_50);
    if ((BSTSingletonImplicit_local_static_guard_59 & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_59 |= 1;
        BSTSingletonImplicit_instance_49.vtable = &MovementControllerNullDataTracker_vftable;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_MovementControllerAI);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_50 = 2;
    }
    return &BSTSingletonImplicit_instance_49;
}
}   // namespace ns_BSTSingletonImplicit_MovementControllerNullDataTracker_QInstance

// @f4 0x1424f2d10
namespace ns_BSTArray_Remove_MovementControllerAI {
// src: PC_PDB_2019 0x1424f2d10
struct BSFixedString {
    ~BSFixedString();
};

struct IMovementInterface {
};

struct MoveElement {
    BSFixedString key;
    IMovementInterface* iface;
};

// Stand-in for BSTArray<BSTTuple<BSFixedString, IMovementInterface*>, BSTSmallArrayHeapAllocator<176>>.
// The high bit of flags selects the inline buffer at +8; otherwise +8 holds the heap pointer.
struct ArrayStorage {
    uint32_t flags;
    uint32_t reserved;
    union {
        MoveElement* data;
        uint8_t buffer[176];
    };
    BSTArrayBase base;

    MoveElement* DataShift() const { return (flags >> 31) ? (MoveElement*)buffer : data; }
    MoveElement* DataBit() const { return (flags & 0x80000000) ? (MoveElement*)buffer : data; }

    void BSTArray_Remove_MovementControllerAI(unsigned int aiIndex, unsigned int aiHowMany);
};

void ArrayStorage::BSTArray_Remove_MovementControllerAI(unsigned int aiIndex, unsigned int aiHowMany)
{
    const uint32_t size = base.size;
    if (aiHowMany == size) {
        if (DataShift()) {
            MoveElement* q = DataShift();
            for (uint32_t i = 0; i < size; ++i) {
                q->~MoveElement();
                ++q;
            }
            base.size = 0;
        }
    } else {
        MoveElement* q = DataBit() + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i) {
            q->~MoveElement();
            ++q;
        }
        const uint32_t count = base.size - aiIndex - aiHowMany;
        base.MoveItems(DataBit(), aiIndex, aiIndex + aiHowMany, count, sizeof(MoveElement));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_MovementControllerAI

// @f4 0x1424f2e20
namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_RemoveFast {
void BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace ns_BSTArray_BSTTuple_char_unsigned_int_BSScrapArrayAllocator_RemoveFast

// @f4 0x1424f2e80
namespace ns_BSTArray_RemoveFast_MovementControllerAI {
class MovementAgent {
public:
    virtual ~MovementAgent();
    long refCount;
};

class MovementControllerAI {
public:
    class ActiveAgentSmartPtr {
        uintptr_t taggedAgent;
    public:
        ~ActiveAgentSmartPtr() {
            taggedAgent &= ~uintptr_t(1);
            MovementAgent* agent = reinterpret_cast<MovementAgent*>(taggedAgent);
            if (agent && _InterlockedDecrement(&agent->refCount) == 0)
                delete agent;
        }
    };
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    } Buffer;
    void* GetData() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef MovementControllerAI::ActiveAgentSmartPtr ActiveAgentSmartPtr;

template<>
// src: PC_PDB_2019 0x1424f2e80
void BSTArray<ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> >::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    ActiveAgentSmartPtr* item = static_cast<ActiveAgentSmartPtr*>(GetData()) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i, ++item)
        item->~ActiveAgentSmartPtr();
    const unsigned sourceIndex = size - moved;
    MoveItems(GetData(), aiIndex, sourceIndex, moved, sizeof(ActiveAgentSmartPtr));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MovementControllerAI

// @f4 0x1424f2f50
namespace ns_BSTArray_RemoveFast_MovementControllerAI_2 {
struct Reference;
struct ReferenceDispatch
{
    void (*destroy)(Reference* reference, uint32_t flags);
};

struct Reference
{
    const ReferenceDispatch* dispatch;
    volatile long references;
};

struct TaggedReference
{
    uintptr_t value;

    void Release()
    {
        value &= ~uintptr_t(1);
        Reference* reference = reinterpret_cast<Reference*>(value);
        if (reference && !_InterlockedDecrement(&reference->references))
        {
            reference->dispatch->destroy(reference, 1);
        }
    }
};

struct ReferenceArray
{
    uint32_t capacityFlags;
    union
    {
        TaggedReference* heapEntries;
        TaggedReference inlineEntries[2];
    };
    uint32_t size;

    TaggedReference* GetEntries()
    {
        return (capacityFlags & 0x80000000) ? inlineEntries : heapEntries;
    }

    void BSTArray_RemoveFast_MovementControllerAI(uint32_t first, uint32_t count);
};

void BSTArrayBase_MoveItems(uint32_t* size, TaggedReference* entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

void ReferenceArray::BSTArray_RemoveFast_MovementControllerAI(uint32_t first, uint32_t count)
{
    const uint32_t tail = size - first - count;
    const uint32_t moveCount = tail < count ? tail : count;
    TaggedReference* entry = &GetEntries()[first];
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        }
        while (--remaining);
    }
    const uint32_t source = size - moveCount;
    BSTArrayBase_MoveItems(&size, GetEntries(), first, source, moveCount, sizeof(TaggedReference));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_MovementControllerAI_2

// @f4 0x142b39840
namespace ns_init_IMovementMessageInterface_TypeString {
class BSFixedString;

extern BSFixedString IMovementMessageInterface_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementMessageInterface_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementMessageInterfaceFixedString()
{
    BSFixedString_ctor_char(&IMovementMessageInterface_TypeString, "IMovementMessageInterface");
    atexit_atonexit(atexit_IMovementMessageInterface_TypeString);
}
}   // namespace ns_init_IMovementMessageInterface_TypeString

// @f4 0x142b39870
namespace ns_init_IMovementMotionDrivenControl_TypeString {
class BSFixedString;

extern BSFixedString IMovementMotionDrivenControl_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementMotionDrivenControl_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementMotionDrivenControlFixedString()
{
    BSFixedString_ctor_char(&IMovementMotionDrivenControl_TypeString, "IMovementMotionDrivenControl");
    atexit_atonexit(atexit_IMovementMotionDrivenControl_TypeString);
}
}   // namespace ns_init_IMovementMotionDrivenControl_TypeString

// @f4 0x142b398a0
namespace ns_init_IMovementQueryAnimDeltas_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryAnimDeltas_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryAnimDeltas_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryAnimDeltasInterfaceFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryAnimDeltas_TypeString, "IMovementQueryAnimDeltasInterface");
    atexit_atonexit(atexit_IMovementQueryAnimDeltas_TypeString);
}
}   // namespace ns_init_IMovementQueryAnimDeltas_TypeString

// @f4 0x142b398d0
namespace ns_init_IMovementQueryDesiredDeltas_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryDesiredDeltas_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryDesiredDeltas_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryDesiredDeltasInterfaceFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryDesiredDeltas_TypeString, "IMovementQueryDesiredDeltasInterface");
    atexit_atonexit(atexit_IMovementQueryDesiredDeltas_TypeString);
}
}   // namespace ns_init_IMovementQueryDesiredDeltas_TypeString

// @f4 0x142b39900
namespace ns_init_IMovementSelectIdle_TypeString {
class BSFixedString;

extern BSFixedString IMovementSelectIdle_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementSelectIdle_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSelectIdleFixedString()
{
    BSFixedString_ctor_char(&IMovementSelectIdle_TypeString, "IMovementSelectIdle");
    atexit_atonexit(atexit_IMovementSelectIdle_TypeString);
}
}   // namespace ns_init_IMovementSelectIdle_TypeString

// @f4 0x142b39930
namespace ns_init_IMovementSetTweener_TypeString {
class BSFixedString;

extern BSFixedString IMovementSetTweener_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementSetTweener_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetTweenerFixedString()
{
    BSFixedString_ctor_char(&IMovementSetTweener_TypeString, "IMovementSetTweener");
    atexit_atonexit(atexit_IMovementSetTweener_TypeString);
}
}   // namespace ns_init_IMovementSetTweener_TypeString

// @f4 0x142b39960
namespace ns_init_DEG_15_MovementControllerAI {
extern float DEG_1_MovementControllerAI;
extern float real_41700000;
extern float DEG_15_MovementControllerAI;

void init_DEG_15_MovementControllerAI()
{
	DEG_15_MovementControllerAI = real_41700000 * DEG_1_MovementControllerAI;
}
}   // namespace ns_init_DEG_15_MovementControllerAI

// @f4 0x142b39980
namespace ns_init_DEG_1_MovementControllerAI {
extern float DEG_TO_RAD_MovementControllerAI;
extern float DEG_1_MovementControllerAI;

void init_DEG_1_MovementControllerAI()
{
    DEG_1_MovementControllerAI = DEG_TO_RAD_MovementControllerAI;
}
}   // namespace ns_init_DEG_1_MovementControllerAI

// @f4 0x142b399a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementControllerAI {
extern float DEG_15_MovementControllerAI;
extern float fMaxAngleToConsiderForwardC_MovementControllerAI;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementControllerAI()
{
    fMaxAngleToConsiderForwardC_MovementControllerAI = DEG_15_MovementControllerAI;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementControllerAI

// @f4 0x142b399c0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementControllerAI {
extern float DEG_1_MovementControllerAI;
extern float fSmallAngleS_MovementControllerAI;

void init_Movement_Constants_fSmallAngleS_MovementControllerAI()
{
    fSmallAngleS_MovementControllerAI = DEG_1_MovementControllerAI;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementControllerAI

// @f4 0x142b399e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementControllerAI {
extern float DEG_1_MovementControllerAI;
extern float fSmallAngleSpeedS_MovementControllerAI;

void init_Movement_Constants_fSmallAngleSpeedS_MovementControllerAI()
{
    fSmallAngleSpeedS_MovementControllerAI = DEG_1_MovementControllerAI;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementControllerAI

// @f4 0x142c022f0
namespace ns_atexit_IMovementMessageInterface_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementMessageInterface_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementMessageInterface_TypeString() { BSFixedString_dtor(&IMovementMessageInterface_TypeString); }
}   // namespace ns_atexit_IMovementMessageInterface_TypeString

// @f4 0x142c02300
namespace ns_atexit_IMovementMotionDrivenControl_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementMotionDrivenControl_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementMotionDrivenControl_TypeString() { BSFixedString_dtor(&IMovementMotionDrivenControl_TypeString); }
}   // namespace ns_atexit_IMovementMotionDrivenControl_TypeString

// @f4 0x142c02310
namespace ns_atexit_IMovementQueryAnimDeltas_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryAnimDeltas_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryAnimDeltas_TypeString() { BSFixedString_dtor(&IMovementQueryAnimDeltas_TypeString); }
}   // namespace ns_atexit_IMovementQueryAnimDeltas_TypeString

// @f4 0x142c02320
namespace ns_atexit_IMovementQueryDesiredDeltas_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryDesiredDeltas_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryDesiredDeltas_TypeString() { BSFixedString_dtor(&IMovementQueryDesiredDeltas_TypeString); }
}   // namespace ns_atexit_IMovementQueryDesiredDeltas_TypeString

// @f4 0x142c02330
namespace ns_atexit_IMovementSelectIdle_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSelectIdle_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSelectIdle_TypeString() { BSFixedString_dtor(&IMovementSelectIdle_TypeString); }
}   // namespace ns_atexit_IMovementSelectIdle_TypeString

// @f4 0x142c02340
namespace ns_atexit_IMovementSetTweener_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetTweener_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetTweener_TypeString() { BSFixedString_dtor(&IMovementSetTweener_TypeString); }
}   // namespace ns_atexit_IMovementSetTweener_TypeString

// @f4 0x142c02350
namespace ns_atexit_BSTSingletonImplicit_instance_MovementControllerAI {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementControllerDataTracker_vftable;
extern void* BSTSingletonImplicit_instance_49;

void atexit_BSTSingletonImplicit_instance_MovementControllerAI()
{
    BSTSingletonImplicit_instance_49 = &IMovementControllerDataTracker_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MovementControllerAI
