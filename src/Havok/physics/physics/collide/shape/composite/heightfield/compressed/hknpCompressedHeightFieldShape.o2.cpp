// Functions of Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>

// @f4 0x1414ff0a0
namespace ns_hknpCompressedHeightFieldShape_getQuadInfoAt {
class hknpCompressedHeightFieldShape {
public:
    void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const;

    __forceinline int index(int x, int z) const
    {
        int cx = hkMath::clamp(x, 0, m_numX);
        int cz = hkMath::clamp(z, 0, m_numZ);
        return cz * (m_numX + 1) + cx;
    }

    __forceinline float toFloat(hkUint16 h) const
    {
        return float(h) * m_scale + m_offset;
    }

    char m_pad0[0xa0];
    int m_numX;
    int m_numZ;
    char m_pad1[0x48];
    hkArray<hkUint16> m_heights;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

// src: PC_PDB_2019 0x1414ff0a0
void hknpCompressedHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const
{
    *flipOut = m_triangleFlip;
    if (m_shapeTags.isEmpty()) {
        *infoOut = 0xffff;
    } else {
        *infoOut = m_shapeTags[index(x, z)];
    }
    const int x1 = x + 1;
    const int z1 = z + 1;
    hkUint16 h11 = m_heights[index(x1, z1)];
    hkUint16 h01 = m_heights[index(x, z + 1)];
    hkUint16 h10 = m_heights[index(x + 1, z)];
    hkUint16 h00 = m_heights[index(x, z)];
    heightsOut->set(toFloat(h00), toFloat(h10), toFloat(h01), toFloat(h11));
}
}   // namespace ns_hknpCompressedHeightFieldShape_getQuadInfoAt

// @f4 0x1414ff2d0
namespace ns_hknpCompressedHeightFieldShape_getType {
struct Obj
{
    int hknpCompressedHeightFieldShape_getType();
};

int Obj::hknpCompressedHeightFieldShape_getType()
{
    return 0xa;
}
}   // namespace ns_hknpCompressedHeightFieldShape_getType

// @f4 0x1414ff2e0
namespace ns_hkArrayBase_unsigned_short_isEmpty {
// src: reasoned layout: a count at +8
struct Counted {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* hkArrayBase_unsigned_short_isEmpty(const Counted* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace ns_hkArrayBase_unsigned_short_isEmpty

// @f4 0x1414ff2f0
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_setSize_int {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint16_t, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint16_t));
    }
    m_size = n;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_setSize_int
