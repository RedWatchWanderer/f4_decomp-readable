// Functions of Havok/behavior/utilities/classes/reflections/hkbVdbCommandsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141deb0a0
namespace ns_hkbAuxiliaryNodeInfo_ctor {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)

class hkFinishLoadedObjectFlag { public: int m_finishing; };

extern const void* const hkbAuxiliaryNodeInfo_vftable[];

extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, hkFinishLoadedObjectFlag flag);

struct hkxVertexAnimation_141a98a50
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* hkbAuxiliaryNodeInfo_ctor(hkxVertexAnimation_141a98a50* self, hkFinishLoadedObjectFlag flag)
{
    self->m_vtable = hkbAuxiliaryNodeInfo_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&self->m_vertData, flag);
    return self;
}
}   // namespace ns_hkbAuxiliaryNodeInfo_ctor

// @f4 0x141deb370
namespace ns_hkArray_hkRefPtr_hkbAuxiliaryNodeInfo_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141deb370
template <>
hkArray<hkRefPtr<hkbAuxiliaryNodeInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbAuxiliaryNodeInfo_hkContainerHeapAllocator_dtor

// @f4 0x141deb440
namespace ns_hkArray_hkRefPtr_hkbBehaviorGraph_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbBehaviorGraph : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141deb440
template <>
hkArray<hkRefPtr<hkbBehaviorGraph>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbBehaviorGraph_hkContainerHeapAllocator_dtor

// @f4 0x141deb540
namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAuxiliaryNodeInfo_dtor

// @f4 0x141deb5a0
namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraphInternalState_dtor

// @f4 0x141deb600
namespace ns_hkbBehaviorInfo_IdToNamePair_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void hkbBehaviorInfo_IdToNamePair_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_hkbBehaviorInfo_IdToNamePair_dtor

// @f4 0x141deb640
namespace ns_hkbAuxiliaryNodeInfo_dtor {
class Object_141de0800;
void hkStringPtr_dtor(void*);

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;

class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

struct Object_141deb640
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern char hkBaseObject_vftable;

void hkbAuxiliaryNodeInfo_dtor(Object_141deb640* object)
{
    void** data = object->data;
    for (int index = (int)object->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&data[index]);

    uint32_t capacity = object->capacity;
    object->size = 0;
    if ((int)capacity >= 0)
        Allocator()->unk20(object->data, (capacity & 0x3fffffff) * 8);
    object->data = 0;
    object->capacity = 0x80000000;
    hkStringPtr_dtor(&object->unk18);
    object->vtable = reinterpret_cast<uint8_t*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbAuxiliaryNodeInfo_dtor

// @f4 0x141deb6d0
namespace ns_hkbBehaviorEventsInfo_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern const void* hkBaseObject_vftable[];

class hkbBehaviorEventsInfo
{
public:
    void hkbBehaviorEventsInfo_dtor();

    const void* const* vtable;
    uint16_t m_referenceCount;
    uint16_t m_memSize;
    uint64_t m_characterId;
    hkArray<short, hkContainerHeapAllocator> m_externalEventIds;
    int m_padding;
};

// Destructor body: release the event id array, then fall back to the hkBaseObject vtable.
void hkbBehaviorEventsInfo::hkbBehaviorEventsInfo_dtor()
{
    m_externalEventIds.~hkArray();
    vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkbBehaviorEventsInfo_dtor

// @f4 0x141deb8b0
namespace ns_hkbBehaviorInfo_dtor {
class hkbBehaviorGraphData : public hkReferencedObject
{
};

class hkbBehaviorInfo : public hkReferencedObject
{
public:
    struct IdToNamePair
    {
        hkStringPtr m_behaviorName;
        hkStringPtr m_nodeName;
        hkInt16 m_toolType;
        hkInt16 m_id;
    };

    void hkbBehaviorInfo_dtor() throw();

    hkUint64 m_characterId;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkArray<hkbBehaviorInfo::IdToNamePair, hkContainerHeapAllocator> m_idToNamePairs;
};

// src: PC_PDB_2019 0x141deb8b0 (virtual hkbBehaviorInfo::~hkbBehaviorInfo, written as its teardown)
void hkbBehaviorInfo::hkbBehaviorInfo_dtor() throw()
{
    m_idToNamePairs.clearAndDeallocate();
    m_data.~hkRefPtr<hkbBehaviorGraphData>();
    hkReferencedObject::~hkReferencedObject();
}
}   // namespace ns_hkbBehaviorInfo_dtor

// @f4 0x141debc10
namespace ns_hkbCharacterSkinInfo_dtor {
// src: reasoned 0x141debc10
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad; char pad2[8];
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hkbCharacterSkinInfo_dtor(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 8);
    hkArrayClear(self->children, 8);
    new ((void*)self) hkBaseObject();
}
}   // namespace ns_hkbCharacterSkinInfo_dtor

// @f4 0x141debcb0
namespace ns_hkbCharacterSteppedInfo_dtor {
class Object_141de0800;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141de0800 hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct DynArray {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct Object_141debcb0 {
    const void* const* vtable;
    uint8_t unk08[0x48];
    DynArray array50;
    DynArray array60;
};

static void FreeArray(DynArray* array)
{
    array->field08 = 0;
    if (array->count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(array->count & 0x3fffffff) * 48;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->count = static_cast<int32_t>(0x80000000u);
}

void hkbCharacterSteppedInfo_dtor(Object_141debcb0* object)
{
    FreeArray(&object->array60);
    FreeArray(&object->array50);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbCharacterSteppedInfo_dtor

// @f4 0x141debd50
namespace ns_hkbEventRaisedInfo_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbEventRaisedInfo_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbEventRaisedInfo_dtor

// @f4 0x141debd80
namespace ns_hkbLinkedSymbolInfo_dtor {
// src: PC_PDB_2019 0x141debd80

class __declspec(novtable) hkbLinkedSymbolInfo : public hkReferencedObject {
public:
    virtual ~hkbLinkedSymbolInfo() throw();
    hkArray<hkStringPtr> m_eventNames;     // +0x10
    hkArray<hkStringPtr> m_variableNames;  // +0x20
};

hkbLinkedSymbolInfo::~hkbLinkedSymbolInfo() throw()
{
}
}   // namespace ns_hkbLinkedSymbolInfo_dtor
