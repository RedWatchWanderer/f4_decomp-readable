// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141da9030
namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkRootLevelContainer_NamedVariant {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void hkStringPtr_ctor_hkStringPtr(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkRootLevelContainer_NamedVariant_ctor_hkRootLevelContainer_NamedVariant(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_hkStringPtr(apArg1, apArg2);
    hkStringPtr_ctor_hkStringPtr(&apArg1->m8, &apArg2->m8);
    if (apArg2->m10 != 0)
    {
        HkAddReference(apArg2->m10);
    }
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_hkRootLevelContainer_NamedVariant

// @f4 0x141da90d0
namespace ns_BSScrapArray_BSDynamicTriShape_dtor {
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

    void BSScrapArray_BSDynamicTriShape_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSDynamicTriShape_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSDynamicTriShape_dtor

// @f4 0x141da9100
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor

// @f4 0x141da9130
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_dtor {
void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_dtor

// @f4 0x141da9160
namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_dtor {
// A BSTArray of Havok reference-counted pointers (hkRefPtr): its clear() drops each
// element's 16-bit reference count and calls the object's deleteThis when it reaches zero.
// src: reasoned name (element release pattern of hkReferencedObject)
struct HkRefPtrArray
{
    ~HkRefPtrArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

void BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(HkRefPtrArray* array, bool freeMemory);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

HkRefPtrArray::~HkRefPtrArray()
{
    BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(this, true);
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_dtor

// @f4 0x141da91c0
namespace ns_BSTObjectArena_dtor_BSClothExtraData {
extern "C" {
void __fastcall BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
void __fastcall BSTArrayBase_dtor(void* base);
void __fastcall BSTObjectArenaScrapAllocBase_dtor(void* q);
}

struct MeshItem {
    uint64_t f00;
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad1c;
    uint32_t size;
    uint32_t pad24;
    __forceinline ~MeshItem() {
        if (data) {
            BSScrapArrayAllocator_Deallocate(&scrapHeap);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};
struct MeshPage {
    MeshItem items[32];
    MeshPage* next;
};
struct MeshArena {
    uint64_t unk00;
    MeshPage* head;
    MeshPage** tailNext;
    MeshPage* tail;
    MeshPage* freeList;
    MeshItem* headPtr;
    MeshItem* curItem;
    uint32_t count;
    void PopFrontPage(MeshPage* cur, MeshPage* next) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }
    // src: PC_PDB_2019 0x141da91c0
    ~MeshArena();
};
MeshArena::~MeshArena() {
    while (count != 0) {
        curItem->~MeshItem();
        MeshPage* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next);
    }
    tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
    while (freeList != 0) {
        MeshPage* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSClothExtraData

// @f4 0x141da9320
namespace ns_BSTScatterTableEntry_dtor_BSClothExtraData {
// Releases a handle: clears its second word, then, when the object is live (upper half of its count word set),
// atomically decrements the 16-bit reference count in the low half of +8 and destroys the object (virtual slot 3)
// when it reaches zero; finally clears the object pointer. Real names unknown.

class Counted
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Destroy();   // slot 3

    bool DecRef() throw()
    {
        long oldValue, newValue;
        do {
            oldValue = refCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(&refCount, newValue, oldValue) != oldValue);
        return (uint16_t)newValue == 0;
    }

    union
    {
        volatile long refCount;   // 08: low 16 bits count, high 16 bits live marker
        struct
        {
            uint16_t count;       // 08
            uint16_t live;        // 0a
        };
    };
};

struct CountedPtr
{
    void Reset() throw()
    {
        Counted* p = object;
        if (p && p->live != 0) {
            if (p->DecRef())
                p->Destroy();
        }
        object = 0;
    }

    Counted* object;   // 00
};

struct Handle
{
    void Release();

    CountedPtr ptr;    // 00
    void* extra;                // 08
};

void Handle::Release()
{
    extra = 0;
    ptr.Reset();
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSClothExtraData

// @f4 0x141da9400
namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_dtor

// @f4 0x141da9460
namespace ns_hkRefPtr_hclClothData_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hclClothData_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hclClothData_dtor

// @f4 0x141da94c0
namespace ns_hkRefPtr_hclClothInstance_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hclClothInstance_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hclClothInstance_dtor

// @f4 0x141da9520
namespace ns_BSClothUtils_BSInstantiationUtil_dtor {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
void BSTObjectArena_dtor_BSClothExtraData(void* apThis);
extern void* hkBaseObject_vftable[];

void BSClothUtils_BSInstantiationUtil_dtor(Object* apThis)
{
	BSTObjectArena_dtor_BSClothExtraData(&apThis->k28);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_dtor

// @f4 0x141da9560
namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_dtor {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void BSClothUtils_BSInstantiationUtil_Mesh_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_dtor

// @f4 0x141da95e0
namespace ns_hkRefPtr_hclBSWorld_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hclBSWorld_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hclBSWorld_operator_assign

// @f4 0x141da9670
namespace ns_hkRefPtr_hclClothData_operator_assign {
// A reference-counted object with a packed 32-bit word: the low half is the
// reference count and the high half is a lock/flag word.
struct RefCountedObject {
    void* vtable;            // 0x00
    uint16_t refCount;       // 0x08
    uint16_t refFlags;       // 0x0a
};

struct RefHandle {
    RefCountedObject* object; // 0x00

    // src: reasoned name from interlocked intrusive-refcount reassignment
    void assign(const RefHandle& other);
};

static uint32_t adjustRefCount(RefCountedObject* object, uint32_t delta)
{
    uint32_t* word = (uint32_t*)&object->refCount;
    uint32_t old;
    uint32_t next;
    for (;;) {
        old = *word;
        next = (old & 0xFFFF0000u) | ((old + delta) & 0xFFFFu);
        if (_InterlockedCompareExchange((long*)word, (long)next, (long)old) == (long)old)
            break;
    }
    return next;
}

void RefHandle::assign(const RefHandle& other)
{
    RefHandle* self = this;
    RefCountedObject* incoming = other.object;
    if (incoming && incoming->refFlags)
        adjustRefCount(incoming, 1u);

    RefCountedObject* previous = self->object;
    if (previous && previous->refFlags) {
        uint32_t left = adjustRefCount(previous, 0xFFFFFFFFu);
        if ((uint16_t)left == 0) {
            void** vt = (void**)previous->vtable;
            ((void (__fastcall*)(RefCountedObject*))vt[3])(previous);
        }
    }
    self->object = other.object;
}
}   // namespace ns_hkRefPtr_hclClothData_operator_assign

// @f4 0x141da9850
namespace ns_BSTSetBase_CopyValues_operator_call_hkRefPtr_hkaSkeleton {
void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_hkRefPtr_hkaSkeleton(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_hkRefPtr_hkaSkeleton

// @f4 0x141da9870
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(Outer* object, void* source)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(&inner->unknown000->unknown008, source, source);
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton

// @f4 0x141da98b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSClothExtraData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor_BSClothExtraData(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSClothExtraData(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_BSClothExtraData(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSClothExtraData

// @f4 0x141da9910
namespace ns_hkRefPtr_hclClothData_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141da9910 {
    hkRefPtr_141da9910& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141da9910& hkRefPtr_141da9910::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hclClothData_scalar_deleting_dtor

// @f4 0x141da9980
namespace ns_hkRefPtr_hclClothInstance_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141da9980 {
    hkRefPtr_141da9980& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_141da9980& hkRefPtr_141da9980::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hclClothInstance_scalar_deleting_dtor

// @f4 0x141da99f0
namespace ns_BSClothExtraData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSClothExtraData_dtor(void*, int);

void* BSClothExtraData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSClothExtraData_dtor(apArg1, apArg2);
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
}   // namespace ns_BSClothExtraData_scalar_deleting_dtor

// @f4 0x141da9a50
namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141da9a50

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];        // cbuffer
    extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);     // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(char*, void*, bool);       // MemoryManager::Deallocate
    void BSScrapArrayAllocator_Deallocate(void*);                    // BSScrapArrayAllocator::Deallocate
    void BSTArrayBase_dtor(void*);                    // BSTArrayBase::~BSTArrayBase
}

// The allocator subobject of BSScrapArray<T>.
typedef struct {
    void* scrapHeap;
    void* data;
    unsigned int capacity;
} BSScrapArrayAllocatorData;

// The array object: allocator at +0, BSTArrayBase (size) at +0x10.
typedef struct {
    BSScrapArrayAllocatorData alloc;
    unsigned int size;
} ScrapArrayData;

// BSClothUtils::BSInstantiationUtil::Mesh: pName at +0, SectionA at +8.
class Mesh {
public:
    char* pName;
    ScrapArrayData SectionA;
};

extern "C" void* BSClothUtils_BSInstantiationUtil_Mesh_scalar_deleting_dtor(Mesh* pArray, unsigned int uiFlags)
{
    unsigned int* pSize = &pArray->SectionA.size;
    if (pArray->SectionA.alloc.data != 0) {
        BSScrapArrayAllocator_Deallocate(&pArray->SectionA.alloc);
        *pSize = 0;
    }
    BSTArrayBase_dtor(pSize);

    if (uiFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pArray, false);
    }
    return pArray;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_scalar_deleting_dtor

// @f4 0x141da9ad0
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add {
// Reference-counted base of the Havok objects held by the array.  src: Havok 2014.1.0 SDK
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    int getMemorySizeAndFlags() const
    {
        return (m_memSizeAndRefCount >> 16) & 0xFFFF;
    }

    uint32_t m_memSizeAndRefCount;
};

inline void hkReferencedObject::addReference() const
{
    if (getMemorySizeAndFlags() != 0)
    {
        uint32_t* address = const_cast<uint32_t*>(&m_memSizeAndRefCount);
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = *address;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) + 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(address), static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
    }
}

// Smart pointer that adds a reference to the object it copies.  src: Havok 2014.1.0 SDK
template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
        {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    T* m_pntr;
};

struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add(ArrayStorage* array, const hkRefPtr<hkReferencedObject>& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(hkRefPtr<hkReferencedObject>));
    if (index != static_cast<uint32_t>(-1))
    {
        hkRefPtr<hkReferencedObject>* slot = static_cast<hkRefPtr<hkReferencedObject>*>(array->allocator.data) + index;
        if (slot)
        {
            new (slot) hkRefPtr<hkReferencedObject>(value);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add

// @f4 0x141da9b70
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_AddUninitialized {
struct HkRefPtrHclClothData;  // hkRefPtr<hclClothData>

// BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothData>) */);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141da9bb0
namespace ns_BSTArray_AddUninitialized_BSClothExtraData {
struct HkRefPtrHclClothInstance;  // hkRefPtr<hclClothInstance>

// BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothInstance>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSClothExtraData

// @f4 0x141da9bf0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSClothExtraData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSClothExtraData(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSClothExtraData

// @f4 0x141da9c40
namespace ns_BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_Begin_void {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_Begin_void(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x141da9cf0
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear

// @f4 0x141da9d20
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(RefCountedArray* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear

// @f4 0x141da9dd0
namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear {
// A reference-counted element: slot 3 destroys it, and the low word of the
// state field is the count with the flag word above it.  src: reasoned name
struct Element {
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Destroy();

    union {
        volatile long state;
        struct {
            short refcount;  // +0x08
            short flags;     // +0x0a
        };
    };
};

// The array of element pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Releases every element and optionally frees the block.  src: reasoned name
void ReleaseAll(ElementArray* self, bool deallocate)
{
    if (self->allocator.data != NULL) {
        if (self->base.size != 0) {
            size_t count = self->base.size;
            Element** cursor = (Element**)self->allocator.data;
            do {
                Element* element = *cursor;
                if (element != NULL && element->flags != 0) {
                    long old;
                    for (;;) {
                        old = element->state;
                        long next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
                        if (_InterlockedCompareExchange(&element->state, next, old) == old) {
                            if ((short)next == 0)
                                element->Destroy();
                            break;
                        }
                    }
                }
                *cursor = NULL;
                ++cursor;
            } while (--count != 0);
        }

        if (deallocate)
            self->allocator.Deallocate();

        self->base.size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear

// @f4 0x141da9e80
namespace ns_BSTObjectArena_Clear_BSClothExtraData {
extern "C" {
void __fastcall BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
void __fastcall BSTArrayBase_dtor(void* base);
}

struct MeshItem {
    uint64_t f00;
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad1c;
    uint32_t size;
    uint32_t pad24;
    __forceinline ~MeshItem() {
        if (data) {
            BSScrapArrayAllocator_Deallocate(&scrapHeap);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};
struct MeshPage {
    MeshItem items[32];
    MeshPage* next;
};
struct MeshArena {
    uint64_t unk00;
    MeshPage* head;
    MeshPage** tailNext;
    MeshPage* tail;
    MeshPage* freeList;
    MeshItem* headPtr;
    MeshItem* curItem;
    uint32_t count;
    void PopFrontPage(MeshPage* cur, MeshPage* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList; freeList = head;
        }
        head = next;
    }
    // src: PC_PDB_2019 0x141da9e80
    void Clear(bool freePages);
};
void MeshArena::Clear(bool freePages) {
    while (count != 0) {
        curItem->~MeshItem();
        MeshPage* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
    if (freePages) {
        while (freeList != 0) {
            MeshPage* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSClothExtraData

// @f4 0x141daa010
namespace ns_BSTObjectArena_ClearFront_BSClothExtraData {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSClothExtraData(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    uint32_t unk38;
};

struct Sub {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18[8];
    uint32_t unk20;
};

extern "C" void BSTObjectArena_ClearFront_BSClothExtraData(Cls* self, uint8_t flag)
{
    Sub* rdi = static_cast<Sub*>(self->unk30);
    if (rdi->unk10 != nullptr) {
        BSScrapArrayAllocator_Deallocate(&rdi->unk08);
        rdi->unk20 = 0;
    }
    BSTArrayBase_dtor(&rdi->unk20);
    void* rax = static_cast<uint8_t*>(self->unk08) + 0x500;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x28;
    if (self->unk30 < rax) {
        --self->unk38;
        return;
    }
    BSTObjectArena_RemoveHeadPage_BSClothExtraData(self, flag);
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSClothExtraData

// @f4 0x141daa0c0
namespace ns_BSTScatterTableKernel_ConstructEntry_BSClothExtraData {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141daa0c0 {
    // Takes a reference.
    hkRefPtr_141daa0c0(const hkRefPtr_141daa0c0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object paired with a second pointer.  src: reasoned
struct hkRefPtrPair {
    // Copies the reference, keeps the pointer.
    hkRefPtrPair(void* second, const hkRefPtr_141daa0c0& first) : first(first), second(second) {}
    hkRefPtr_141daa0c0 first;
    void* second;
};

// src: reasoned name (constructs a pair in place)
void ConstructHavokReferencePair(void* where, void* second, const hkRefPtr_141daa0c0& first)
{
    new (where) hkRefPtrPair(second, first);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSClothExtraData

// @f4 0x141daa110
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSClothExtraData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSClothExtraData(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSClothExtraData

// @f4 0x141daa170
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems

// @f4 0x141daa1f0
namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_DestructItems {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_DestructItems

// @f4 0x141daa2e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSClothExtraData {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSClothExtraData(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSClothExtraData

// @f4 0x141daa330
namespace ns_BSTScatterTableKernel_GetOccupied_BSClothExtraData {
// BSTScatterTableKernel_GetOccupied_BSClothExtraData: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSClothExtraData(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSClothExtraData

// @f4 0x141daa350
namespace ns_BSClothExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSClothExtraData_ms_RTTI;

class BSClothExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSClothExtraData::GetRTTI() const
{
    return &BSClothExtraData_ms_RTTI;
}
}   // namespace ns_BSClothExtraData_GetRTTI

// @f4 0x141daa360
namespace ns_BSTScatterTableDefaultHashPolicy_hkRefPtr_hkaSkeleton_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_hkRefPtr_hkaSkeleton_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hkRefPtr_hkaSkeleton_Hash

// @f4 0x141daa3d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton

// @f4 0x141daa3e0
namespace ns_BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x141daa3f0
namespace ns_BSTObjectArena_PageEndT_BSClothExtraData {
void* BSTObjectArena_PageEndT_BSClothExtraData(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSClothExtraData

// @f4 0x141daa400
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_QAllocSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_QAllocSize

// @f4 0x141daa410
namespace ns_BSTObjectArena_QEmpty_BSClothExtraData {
bool BSTObjectArena_QEmpty_BSClothExtraData(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x38) == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSClothExtraData

// @f4 0x141daa420
namespace ns_BSTScatterTableEntry_QKey_BSClothExtraData {
void* BSTScatterTableEntry_QKey_BSClothExtraData(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSClothExtraData

// @f4 0x141daa430
namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QKey {
void* BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QKey(void* value)
{
    return value;
}
}   // namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QKey

// @f4 0x141daa440
namespace ns_BSTScrapSet_Entry_QKey_BSClothExtraData {
// Returns its argument unchanged.
void* BSTScrapSet_Entry_QKey_BSClothExtraData(void* object)
{
    return object;
}
}   // namespace ns_BSTScrapSet_Entry_QKey_BSClothExtraData

// @f4 0x141daa450
namespace ns_bhkWorld_QNumClothUpdateSteps {
// mov eax, dword ptr [rip -> bhkWorld_uiNumClothStepsS]. // src: reasoned name

extern "C" { extern int bhkWorld_uiNumClothStepsS; }

int bhkWorld_QNumClothUpdateSteps(void)
{
    return bhkWorld_uiNumClothStepsS;
}
}   // namespace ns_bhkWorld_QNumClothUpdateSteps

// @f4 0x141daa460
namespace ns_BSClothUtils_BSTransformSet_QSkeleton {
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* BSClothUtils_BSTransformSet_QSkeleton(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}
}   // namespace ns_BSClothUtils_BSTransformSet_QSkeleton

// @f4 0x141daa470
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSClothExtraData {
extern char BSTScatterTableKernel_deadbeef_378;

char *BSTScatterTableKernel_QTerminatorAddr_BSClothExtraData() { return &BSTScatterTableKernel_deadbeef_378; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSClothExtraData

// @f4 0x141daa480
namespace ns_BSTScatterTableEntry_QValue_BSClothExtraData {
void* BSTScatterTableEntry_QValue_BSClothExtraData(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSClothExtraData

// @f4 0x141daa490
namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QValue {
void* BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QValue(void* value)
{
    return value;
}
}   // namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QValue

// @f4 0x141daa4a0
namespace ns_BSTScrapSet_Entry_QValue_BSClothExtraData {
void* BSTScrapSet_Entry_QValue_BSClothExtraData(void* value)
{
    return value;
}
}   // namespace ns_BSTScrapSet_Entry_QValue_BSClothExtraData

// @f4 0x141daa4b0
namespace ns_BSTScatterTableBase_Rehash_BSClothExtraData {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSClothExtraData
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BSClothExtraData* next;
};

struct Table_BSTScatterTableBase_Rehash_BSClothExtraData
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSClothExtraData* entries;
};

void BSTScatterTableKernel_SetAt_BSClothExtraData_2(Table_BSTScatterTableBase_Rehash_BSClothExtraData* table, Entry_BSTScatterTableBase_Rehash_BSClothExtraData* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSClothExtraData* source);

void BSTScatterTableBase_Rehash_BSClothExtraData(Table_BSTScatterTableBase_Rehash_BSClothExtraData* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSClothExtraData* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSClothExtraData* entries = (Entry_BSTScatterTableBase_Rehash_BSClothExtraData*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSClothExtraData), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSClothExtraData* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSClothExtraData_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSClothExtraData

// @f4 0x141daa5c0
namespace ns_BSTObjectArena_RemoveHeadPage_BSClothExtraData {
// Scrap-arena page. The link / cell pointer sits at offset 0x500.
struct ClothArenaPage
{
    char reserved[0x500];
    union
    {
        char* cBuffer;
        ClothArenaPage* pNext;
    };
};

// Object arena state.
struct ClothObjectArena
{
    char reserved0[8];
    ClothArenaPage* pHead;
    ClothArenaPage** ppTail;
    ClothArenaPage* pCurr;
    ClothArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(ClothObjectArena* arena, ClothArenaPage* page);

// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage  // src: PDB 1.10.155
void BSTObjectArena_RemoveHeadPage_BSClothExtraData(ClothObjectArena* arena, bool abFreeMemory)
{
    ClothArenaPage** headSlot = &arena->pHead;
    ClothArenaPage* head = arena->pHead;
    char* cell = head->cBuffer;

    if (head == arena->pCurr)
    {
        arena->ppTail = headSlot;
        arena->pCurrAddPos = nullptr;
        arena->pCurrHeadPos = nullptr;
        arena->pCurr = nullptr;
    }
    else
    {
        arena->pCurrHeadPos = cell;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(arena, head);
        *headSlot = reinterpret_cast<ClothArenaPage*>(cell);
    }
    else
    {
        head->pNext = arena->pAvail;
        ClothArenaPage* previousHead = *headSlot;
        *headSlot = reinterpret_cast<ClothArenaPage*>(cell);
        arena->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSClothExtraData

// @f4 0x141daa640
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141daa680
namespace ns_BSTScatterTableKernel_SetAt_BSClothExtraData_2 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSClothExtraData_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSClothExtraData_2

// @f4 0x141daa820
namespace ns_BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSClothExtraData(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSClothExtraData(HashMap* map);

void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSClothExtraData(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSClothExtraData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton

// @f4 0x141daa8c0
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem {
    hkRefObj* ptr;
    Elem() : ptr(0) {}
    ~Elem() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize : public HeapAlloc, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem* p = static_cast<Elem*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141daa8c0
bool BSTArraySetSize::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem* p = static_cast<Elem*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems(this, newSize, size - newSize);
    } else {
        ConstructDefaultItemsInline(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetSize

// @f4 0x141daab80
namespace ns_BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_begin_BSClothExtraData {
struct StreamBlock
{
    uint8_t bytes[256];
    const uint8_t* continuation;
};

struct StreamSource;
struct StreamCursor
{
    const uint8_t* position;
    StreamSource* source;

    StreamCursor(const uint8_t* cursor, StreamSource* owner)
        : position(cursor), source(owner)
    {
    }

    StreamCursor(const StreamCursor& other)
        : position(other.position), source(other.source)
    {
    }
};

struct StreamReader
{
    void* dispatch;
    StreamSource* source;
    StreamBlock* firstBlock;
    StreamBlock* activeBlock;
    StreamBlock* finalBlock;
    const uint8_t* position;
    const uint8_t* limit;

    const uint8_t* GetContinuation() const
    {
        const uint8_t* cursor = position;
        if (activeBlock && cursor >= activeBlock->bytes + sizeof(activeBlock->bytes))
        {
            if (activeBlock->continuation)
                cursor = activeBlock->continuation;
        }
        return cursor;
    }

    StreamCursor BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_begin_BSClothExtraData() const;
};

StreamCursor StreamReader::BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_begin_BSClothExtraData() const
{
    return limit == position
        ? StreamCursor(GetContinuation(), 0)
        : StreamCursor(source ? limit : 0, source);
}
}   // namespace ns_BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_begin_BSClothExtraData

// @f4 0x141daace0
namespace ns_hkArray_pushBack_hkRootLevelContainer_NamedVariant {
extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, void*, int) throw();
void hkStringPtr_ctor_hkStringPtr(void*, const void*) throw();

struct hkStringPtr {
    void* m_stringAndFlag;

    hkStringPtr(const hkStringPtr& other) throw() {
        hkStringPtr_ctor_hkStringPtr(this, &other);
    }
};

struct hkReferencedObject {
    void* vtbl;
    union {
        volatile long m_combined;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefVariant {
    hkReferencedObject* m_pntr;

    hkRefVariant(const hkRefVariant& other) throw() {
        hkReferencedObject* p = other.m_pntr;
        if (p) {
            if (p->m_memSizeAndFlags != 0) {
                long oldVal;
                long newVal;
                do {
                    oldVal = p->m_combined;
                    newVal = (oldVal & 0xffff0000u) | ((oldVal + 1) & 0xffffu);
                } while (_InterlockedCompareExchange(&p->m_combined, newVal, oldVal) != oldVal);
            }
        }
        m_pntr = other.m_pntr;
    }
};

struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;

    __forceinline NamedVariant(const NamedVariant& other) throw()
        : m_name(other.m_name)
        , m_className(other.m_className)
        , m_variant(other.m_variant)
    {
    }
};

class hkArray {
public:
    NamedVariant* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const NamedVariant& e);
};

void hkArray::pushBack(const NamedVariant& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x18);
    }
    new (&m_data[m_size]) NamedVariant(e);
    m_size++;
}
}   // namespace ns_hkArray_pushBack_hkRootLevelContainer_NamedVariant

// @f4 0x142c00110
namespace ns_atexit_BSClothExtraData_ExtraDataStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSClothExtraData_ExtraDataStr;
void BSFixedString_dtor(void *object);

void atexit_BSClothExtraData_ExtraDataStr() { BSFixedString_dtor(&BSClothExtraData_ExtraDataStr); }
}   // namespace ns_atexit_BSClothExtraData_ExtraDataStr
