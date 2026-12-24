// Functions of Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f95060
namespace ns_hknpVehicleInstance_getChassisTransform {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x668];
    unsigned char m690; // +0x690
};

void hknpThreadSafetyCheck_acquireReadAccess(void*);
void hknpThreadSafetyCheck_releaseReadAccess(void*);

void* hknpVehicleInstance_getChassisTransform(Object* apArg1)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m18;
    hknpThreadSafetyCheck_acquireReadAccess(&apArg1->m20->m690);
    void* value3 = (uint8_t*)value->m20 + (value2 * 144);
    hknpThreadSafetyCheck_releaseReadAccess(&value->m690);
    return value3;
}
}   // namespace ns_hknpVehicleInstance_getChassisTransform

// @f4 0x141f950c0
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack(EntryArray* array, const Entry* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_pushBack

// @f4 0x141f95120
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f95120 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141f95120
template <>
void hkArray<Elem, Alloc_141f95120>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f95120::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_setSize
