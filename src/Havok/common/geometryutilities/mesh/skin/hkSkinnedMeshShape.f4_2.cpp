// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f59230
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x141f59230
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMeshShape;

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

class hkSkinnedMeshShape
{
public:
    struct BoneSection
    {
        BoneSection();

        hkRefPtr<hkMeshShape> m_meshBuffer;
        short                 m_startBoneSetId;
        short                 m_numBoneSets;
    };
};

template hkSkinnedMeshShape::BoneSection& hkArrayBase<hkSkinnedMeshShape::BoneSection>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_expandOne

// @f4 0x141f59710
namespace ns_hkArray_expandOne_hkSkinnedMeshShape {
class hkMemoryAllocator;
struct hkContainerHeapAllocator { char pad; };
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct hkSkinnedMeshShape
{
    struct BoneSection
    {
        BoneSection();
        void* m_meshBuffer;
        unsigned short m_startBoneSetId;
        short m_numBoneSets;
    };
};

template <typename T, typename A>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f59710
template <>
hkSkinnedMeshShape::BoneSection& hkArray<hkSkinnedMeshShape::BoneSection, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(*(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc, this, sizeof(hkSkinnedMeshShape::BoneSection));
    new (m_data + m_size) hkSkinnedMeshShape::BoneSection();
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkSkinnedMeshShape
