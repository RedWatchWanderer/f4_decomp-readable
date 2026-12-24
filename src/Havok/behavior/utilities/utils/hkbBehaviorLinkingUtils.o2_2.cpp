// Functions of Havok/behavior/utilities/utils/hkbBehaviorLinkingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <limits.h>
#include <new>

// @f4 0x1418b1cc0
namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils {
class Allocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t size);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
inline Allocator& GetAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct ScrapArray {
    void* data;
    uint32_t size;
    int32_t capacity;
    ScrapArray() : data(0), size(0), capacity(0x80000000) {}
    uint32_t Count() const { return capacity & 0x3fffffff; }
};

struct Entry { uint64_t a; uint64_t b; };
struct Item {
    uint8_t pad[0x1ab];
    uint8_t skip;
};

struct Inner {
    uint8_t pad[0xb0];
    void* table;
};

struct Manager {
    uint8_t pad[0x40];
    Inner* inner;
};

struct Owner {
    uint8_t pad[0x78];
    Manager* manager;
};

void hkbBehaviorLinkingUtils_linkCharacterProperties(Manager* m, void* a);
void hkbBehaviorLinkingUtils_linkBehavior(Item* item, void* a, void* b, void* c, void* d);
void hkbBehaviorLinkingUtils_linkClipBindings(void* table, Item* item, ScrapArray* out);

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils(Owner* self, Item* item, void* a, void* b, void* c, void* d)
{
    if (!item) return;
    Manager* m = self->manager;
    if (item->skip) return;
    hkbBehaviorLinkingUtils_linkCharacterProperties(m, d);
    hkbBehaviorLinkingUtils_linkBehavior(item, a, b, c, d);
    Inner* inner = m->inner;
    ScrapArray out;
    hkbBehaviorLinkingUtils_linkClipBindings(inner->table, item, &out);
    int32_t cap = out.capacity;
    out.size = 0;
    if (cap >= 0)
        GetAllocator().Free(out.data, ((uint32_t)cap & 0x3fffffff) * sizeof(Entry));
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils

// @f4 0x1418b1db0
namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils_2 {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
};

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils(apThis, apThis->u80, auiArg1, auiArg2, auiArg3, auiArg4);
}
}   // namespace ns_hkbBehaviorLinkingUtils_linkCharacterAndBehaviors_hkbBehaviorLinkingUtils_2

// @f4 0x1418b1de0
namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter_hkbBehaviorGraph {
// src: reasoned layout: a flag at +0x1ab
struct Item {
    char unk000[0x1ab];
    bool active;  // 1ab
};

void hkbBehaviorLinkingUtils_unlinkBehavior(Item* item);

// src: reasoned; hkbBehaviorLinkingUtils_unlinkBehavior on the item when it is set and active. Name unknown.
void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter_hkbBehaviorGraph(void* unused, Item* item)
{
    if (item && item->active) {
        hkbBehaviorLinkingUtils_unlinkBehavior(item);
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter_hkbBehaviorGraph

// @f4 0x1418b1e00
namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter {
// src: reasoned layout: an item pointer at +0x80
struct Owner {
    char unk00[0x80];
    void* item;  // 80
};

void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter_hkbBehaviorGraph(void* unused, void* item);

// src: reasoned; hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter_hkbBehaviorGraph on the owner and its +0x80 item. Name unknown.
void hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter(Owner* owner)
{
    hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter_hkbBehaviorGraph(owner, owner->item);
}
}   // namespace ns_hkbBehaviorLinkingUtils_unlinkCharacterAndBehaviors_hkbCharacter

// @f4 0x1418b33e0
namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbBehaviorLinkingUtils_3 {
struct hkContainerHeapAllocator
{
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    uint64_t unk00[3];
};

struct hkReferencedObject
{
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteReferencedObject();

    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldVal;
            long newVal;
            do
            {
                oldVal = m_refAndFlags;
                newVal = (oldVal & ~0xffff) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refAndFlags, newVal, oldVal) != oldVal);

            if (static_cast<uint16_t>(newVal) == 0)
            {
                deleteReferencedObject();
            }
        }
    }
};

struct TriggerEntry
{
    uint64_t unk00;
    uint64_t unk08;
    hkReferencedObject* payload;

    void Clear()
    {
        if (payload)
        {
            payload->removeReference();
        }
        payload = 0;
    }
};

template <class T>
void destructArray(T* data, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
    {
        data[i].Clear();
    }
}

class hkbAnimationBindingWithTriggers
{
public:
    uint64_t unk00;
    uint64_t unk08;
    void* m_binding;
    TriggerEntry* m_triggersData;
    int32_t m_triggersSize;
    int32_t m_triggersCapacityAndFlags;

    void clearTriggers()
    {
        destructArray(m_triggersData, m_triggersSize);
        m_triggersSize = 0;
    }
};

class hkbAnimationBindingSet
{
public:
    uint64_t unk00;
    uint64_t unk08;
    hkbAnimationBindingWithTriggers** m_bindingsData;
    int32_t m_bindingsSize;
    int32_t m_bindingsCapacityAndFlags;
};

class hkbBehaviorLinkingUtils
{
public:
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingWithTriggers* binding,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
    static void convertAnnotationsToTriggers(
        hkbAnimationBindingSet* animationBindingSet,
        hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap);
};

// src: PC_PDB_2019 0x1418b33e0
void hkbBehaviorLinkingUtils::convertAnnotationsToTriggers(
    hkbAnimationBindingSet* animationBindingSet,
    hkStringMap<int, hkContainerHeapAllocator> const& annotationToEventIdMap)
{
    int32_t numBindings = animationBindingSet->m_bindingsSize;
    for (int32_t i = 0; i < numBindings; ++i)
    {
        hkbAnimationBindingWithTriggers* binding = animationBindingSet->m_bindingsData[i];
        binding->clearTriggers();
        if (binding->m_binding != 0)
        {
            convertAnnotationsToTriggers(binding, annotationToEventIdMap);
        }
    }
}
}   // namespace ns_hkbBehaviorLinkingUtils_convertAnnotationsToTriggers_hkbBehaviorLinkingUtils_3

// @f4 0x1418b34e0
namespace ns_hkbBehaviorLinkingUtils_removeAnnotationTriggers {
struct PhysicsWorld;
struct PhysicsBody
{
    uint8_t bodyState[0xc0];
    PhysicsWorld* world;
};
struct CollisionObject
{
    uint8_t objectState[0x43];
    uint8_t type;
};
struct OverlapEntry
{
    CollisionObject* object;
    uintptr_t contact;
};

struct PhysicsAllocator
{
    virtual void* Allocate(int32_t bytes);
    virtual void* AllocateBuffer(int32_t& bytes);
    virtual void Free(void* address, int32_t bytes);
    virtual void Reserve(int32_t bytes);
    virtual void FreeBuffer(void* address, int32_t bytes);
};
extern PhysicsAllocator hkContainerTempAllocator_s_alloc;

struct OverlapArray
{
    OverlapEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    OverlapArray() : entries(0), count(0), capacityAndFlags(INT_MIN) {}

    void ClearAndFree()
    {
        const int32_t capacity = capacityAndFlags;
        count = 0;
        if (capacity >= 0)
        {
            PhysicsAllocator* allocator = &hkContainerTempAllocator_s_alloc;
            allocator->FreeBuffer(entries, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(OverlapEntry)));
        }
    }
};

void hkbUtils_collectNodesLeafFirst(PhysicsWorld* world, PhysicsBody* body, int32_t queryType, OverlapArray* overlaps);
void hkbClipGenerator_removeAnnotationTriggers(CollisionObject* object);

void hkbBehaviorLinkingUtils_removeAnnotationTriggers(PhysicsBody* body)
{
    OverlapArray overlaps;
    hkbUtils_collectNodesLeafFirst(body->world, body, 4, &overlaps);
    ptrdiff_t remaining = overlaps.count;
    if (remaining > 0)
    {
        size_t index = 0;
        do
        {
            CollisionObject* object = overlaps.entries[index].object;
            if (object->type == 4)
                hkbClipGenerator_removeAnnotationTriggers(object);
            ++index;
        } while (--remaining != 0);
    }
    overlaps.ClearAndFree();
}
}   // namespace ns_hkbBehaviorLinkingUtils_removeAnnotationTriggers

// @f4 0x1418b7010
namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_pushBack {
struct IntArray;

struct Object {
    uint32_t key;
    uint16_t value;
};

struct EntryArray {
    Object* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

void hkArray_hkbVariableInfo_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 6);

    int64_t index = (int64_t)array->size;
    Object* slot = (Object*)((char*)array->items + index * 6);
    if (slot != 0)
    {
        slot->key = entry->key;
        slot->value = entry->value;
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkbVariableInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1418b7070
namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkbVariableValue
{
public:
    int unk00;
};

// src: PC_PDB_2019 0x1418b7070
template <>
void hkArray<hkbVariableValue, hkContainerHeapAllocator>::pushBack(hkbVariableValue const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_pushBack

// @f4 0x1418b70c0
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418b70c0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418b70c0
template <>
hkResult hkArray<Elem, Alloc_1418b70c0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418b70c0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_reserve

// @f4 0x1418b7120
namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_setSize {
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class __declspec(novtable) hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable long m_refCountWord;
        struct { uint16_t m_referenceCount; uint16_t m_memSizeAndFlags; };
    };
};
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    __forceinline ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkResult { hkResult() {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
    template <typename T>
    static __forceinline void destruct(T* p, int n) {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    template <typename T>
    static __forceinline void construct(T* p, int n) {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
    }
};
template <typename T, typename Allocator>
class hkArray {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void reserve(int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbAssetBundle : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418b7120
template <>
void hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    hkArrayUtil::destruct(m_data + size, m_size - size);
    hkArrayUtil::construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace ns_hkArray_hkRefPtr_hkbAssetBundle_hkContainerHeapAllocator_setSize
