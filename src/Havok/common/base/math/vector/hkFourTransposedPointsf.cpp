// Functions of Havok/common/base/math/vector/hkFourTransposedPointsf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418023f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkFourTransposedPointsf_setTransformedInverseDir_hkFourTransposedPointsf {
// hkFourTransposedPointsf::setTransformedInverseDir  // src: PC_PDB_2019 0x1418023f0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/Vector/hkFourTransposedPointsf.h and .inl).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.h (the members this file uses); a private
// stand-in until include/ has the class
class hkFourTransposedPointsf
{
public:
    void setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void _setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v);
    __forceinline void dot3(hkVector4fParameter a, hkVector4f& dotOut) const;

    hkVector4f m_vertices[3];
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// The dot3 of each of the four points with a.
inline void hkFourTransposedPointsf::dot3(hkVector4fParameter a, hkVector4f& dotOut) const
{
    hkVector4f ax; ax.setBroadcast<0>(a);
    hkVector4f ay; ay.setBroadcast<1>(a);
    hkVector4f az; az.setBroadcast<2>(a);

    ax.mul(m_vertices[0]);
    ay.mul(m_vertices[1]);
    az.mul(m_vertices[2]);

    dotOut.setAdd(ax, ay);
    dotOut.add(az);
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector/hkFourTransposedPointsf.inl
// Sets this = Transpose(m) * v.
inline void hkFourTransposedPointsf::_setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    hkVector4f vDots0; v.dot3(m.getColumn<0>(), vDots0);
    hkVector4f vDots1; v.dot3(m.getColumn<1>(), vDots1);
    hkVector4f vDots2; v.dot3(m.getColumn<2>(), vDots2);

    m_vertices[0] = vDots0;
    m_vertices[1] = vDots1;
    m_vertices[2] = vDots2;
}

void hkFourTransposedPointsf::setTransformedInverseDir(const hkMatrix3f& m, const hkFourTransposedPointsf& v)
{
    _setTransformedInverseDir(m, v);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInverseDir_hkFourTransposedPointsf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418024d0
namespace ns_hkFourTransposedPointsf_setTransformedInversePos_hkFourTransposedPointsf {
void hkFourTransposedPointsf_setTransformedInverseDir(void* object, void* origin, void* offset);

struct Vec
{
    __declspec(align(16)) float components[4];
};

struct Object
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void hkFourTransposedPointsf_setTransformedInversePos_hkFourTransposedPointsf(void* object, Object* actor, Vec* target)
{
    __m128 origin = *(__m128*)actor->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)target->components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&target->components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&target->components[8], c);

    hkFourTransposedPointsf_setTransformedInverseDir(object, actor, result);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInversePos_hkFourTransposedPointsf

// @f4 0x1418028e0
namespace ns_hkArrayBase_hkFourTransposedPointsf_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x1418028e0
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkFourTransposedPointsf
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template hkFourTransposedPointsf* hkArrayBase<hkFourTransposedPointsf>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkFourTransposedPointsf_expandBy

// @f4 0x141802950
namespace ns_hkArrayBase_hkFourTransposedPointsf_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141802950
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkFourTransposedPointsf_reserve

// @f4 0x141802a60
namespace ns_hkFourTransposedPointsf_setTransformedInverseDir_hkFourTransposedPointsf_2 {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3]; // Three coordinate vectors holding four points.
    void _setTransformedInverseDir(hkMatrix3f const&, hkFourTransposedPointsf const&);
};

// src: PC_PDB_2019 0x141802a60
void hkFourTransposedPointsf::_setTransformedInverseDir(hkMatrix3f const& m, hkFourTransposedPointsf const& v)
{
    hkVector4f xX, xY, xZ;
    xX.setMul(v.m_vertices[0], m.getColumn<0>().getComponent<0>());
    xY.setMul(v.m_vertices[1], m.getColumn<0>().getComponent<1>());
    xZ.setMul(v.m_vertices[2], m.getColumn<0>().getComponent<2>());

    hkVector4f yX, yY, yZ;
    yX.setMul(v.m_vertices[0], m.getColumn<1>().getComponent<0>());
    yY.setMul(v.m_vertices[1], m.getColumn<1>().getComponent<1>());
    yZ.setMul(v.m_vertices[2], m.getColumn<1>().getComponent<2>());

    hkVector4f zX, zY, zZ;
    zX.setMul(v.m_vertices[0], m.getColumn<2>().getComponent<0>());
    zY.setMul(v.m_vertices[1], m.getColumn<2>().getComponent<1>());
    zZ.setMul(v.m_vertices[2], m.getColumn<2>().getComponent<2>());

    xX.add(xY);
    m_vertices[0].setAdd(xX, xZ);
    yX.add(yY);
    m_vertices[1].setAdd(yX, yZ);
    zX.add(zY);
    m_vertices[2].setAdd(zX, zZ);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInverseDir_hkFourTransposedPointsf_2

// @f4 0x141802b30
namespace ns_hkFourTransposedPointsf_setTransformedInversePos_hkFourTransposedPointsf_2 {
void hkFourTransposedPointsf_setTransformedInverseDir(void* object, void* origin, void* offset);

struct Vec
{
    __declspec(align(16)) float components[4];
};

struct Actor
{
    uint8_t unk000[0x30];
    __declspec(align(16)) float position[4];
};

void hkFourTransposedPointsf_setTransformedInversePos_hkFourTransposedPointsf_2(void* object, Actor* actor, Vec* target)
{
    __m128 origin = *(__m128*)actor->position;
    __m128 a = _mm_shuffle_ps(origin, origin, 0);
    __m128 b = _mm_shuffle_ps(origin, origin, 0x55);
    __m128 c = _mm_shuffle_ps(origin, origin, 0xaa);

    __declspec(align(16)) float result[3][4];
    *(__m128*)result[0] = _mm_sub_ps(*(__m128*)target->components, a);
    *(__m128*)result[1] = _mm_sub_ps(*(__m128*)&target->components[4], b);
    *(__m128*)result[2] = _mm_sub_ps(*(__m128*)&target->components[8], c);

    hkFourTransposedPointsf_setTransformedInverseDir(object, actor, result);
}
}   // namespace ns_hkFourTransposedPointsf_setTransformedInversePos_hkFourTransposedPointsf_2

// @f4 0x141802b80
namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkFourTransposedPointsf
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141802b80
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkFourTransposedPointsf* hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkFourTransposedPointsf_hkContainerHeapAllocator_expandBy
