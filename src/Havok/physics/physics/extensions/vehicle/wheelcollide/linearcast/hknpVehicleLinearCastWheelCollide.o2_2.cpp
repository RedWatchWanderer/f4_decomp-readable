// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f9d0f0
namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_reserve {
struct HashSlot_141f94f20;
struct HashTable_141f94f20;

struct HashSlot_141f9d0f0
{
    uint32_t value;
};

struct HashTable_141f9d0f0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f94f20*,void*,HashTable_141f94f20*,int,int);

HashSlot_141f9d0f0* hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_reserve(HashTable_141f9d0f0* table, HashSlot_141f9d0f0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f94f20*)slot, key, (HashTable_141f94f20*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_reserve

// @f4 0x141f9d140
namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9d140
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
}   // namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_setSize

// @f4 0x141f9d230
namespace ns_hkArray_setSize_hknpVehicleLinearCastWheelCollide {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f9d230 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[128];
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9d230
template <>
void hkArray<Elem, Alloc_141f9d230>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f9d230::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hknpVehicleLinearCastWheelCollide
