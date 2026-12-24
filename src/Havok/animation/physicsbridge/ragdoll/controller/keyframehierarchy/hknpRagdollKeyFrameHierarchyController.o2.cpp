// Functions of Havok/animation/physicsbridge/ragdoll/controller/keyframehierarchy/hknpRagdollKeyFrameHierarchyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a77030
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_pushBack {
struct EntryArray_141a7d8b0;

struct Object
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct EntryArray_141a77030
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,EntryArray_141a7d8b0*,int32_t);

void hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_pushBack(EntryArray_141a77030* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (EntryArray_141a7d8b0*)array, 0x30);

    Object* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_ControlData_pushBack

// @f4 0x141a770d0
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_reserve

// @f4 0x141a77120
namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a77120
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpRagdollKeyFrameHierarchyUtility_Output_setSize

// @f4 0x141a771f0
namespace ns_hkArray_pushBack_hknpRagdollKeyFrameHierarchyUtility_ControlData {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hknpRagdollKeyFrameHierarchyUtility
{
    struct ControlData
    {
        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141a771f0
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::ControlData, hkContainerHeapAllocator>::pushBack(const hknpRagdollKeyFrameHierarchyUtility::ControlData& e)
{
    typedef hknpRagdollKeyFrameHierarchyUtility::ControlData T;
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
    new (m_data + m_size) T(e);
    m_size++;
}
}   // namespace ns_hkArray_pushBack_hknpRagdollKeyFrameHierarchyUtility_ControlData

// @f4 0x141a77290
namespace ns_hkArray_setSize_hknpRagdollKeyFrameHierarchyController {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem); };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hknpRagdollKeyFrameHierarchyUtility {
public:
    struct Output { float m_value; };
};

// src: PC_PDB_2019 0x141a77290
template <>
void hkArray<hknpRagdollKeyFrameHierarchyUtility::Output, hkContainerHeapAllocator>::setSize(int size) {
    const int cap = this->getCapacity();
    if (cap < size) {
        int cc = (size < 2 * cap) ? 2 * cap : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, cc, sizeof(hknpRagdollKeyFrameHierarchyUtility::Output));
    }
    this->m_size = size;
}
}   // namespace ns_hkArray_setSize_hknpRagdollKeyFrameHierarchyController
