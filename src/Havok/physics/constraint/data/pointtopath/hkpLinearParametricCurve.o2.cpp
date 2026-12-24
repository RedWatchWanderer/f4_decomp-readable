// Functions of Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141f750d0
namespace ns_hkpLinearParametricCurve_getPointsToDraw {
struct hkVector4f
{
    float v[4];
};

struct hkArrayBaseVector4f
{
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkArrayVector4f
{
    hkArrayBaseVector4f m_storage;
};

struct hkArrayBaseFloat
{
    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkArrayFloat
{
    hkArrayBaseFloat m_storage;
};

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

class hkpParametricCurve
{
public:
    virtual ~hkpParametricCurve();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void getPointsToDraw(hkArrayVector4f& pathPoints) const;
};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    float m_smoothingFactor;
    int m_closedLoop;
    uint8_t pad14[12];
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArrayVector4f m_points;
    hkArrayFloat m_distance;

    virtual void getPointsToDraw(hkArrayVector4f& pathPoints) const;
};

// src: PC_PDB_2019 0x141f750d0
void hkpLinearParametricCurve::getPointsToDraw(hkArrayVector4f& pathPoints) const
{
    int oldCapacityAndFlags = pathPoints.m_storage.m_capacityAndFlags;
    int oldCapacity = oldCapacityAndFlags & 0x3fffffff;
    if (oldCapacity < m_points.m_storage.m_size)
    {
        if (oldCapacityAndFlags >= 0)
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(pathPoints.m_storage.m_data, oldCapacity * 16);
        int allocSize = m_points.m_storage.m_size * 16;
        pathPoints.m_storage.m_data = (hkVector4f*)reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufAlloc(allocSize);
        pathPoints.m_storage.m_capacityAndFlags = allocSize / 16;
    }
    int count = m_points.m_storage.m_size;
    hkVector4f* dst = pathPoints.m_storage.m_data;
    pathPoints.m_storage.m_size = count;
    hkVector4f* src = m_points.m_storage.m_data;
    for (int i = 0; i < count; ++i)
        *(__m128*)&dst[i] = *(__m128*)&src[i];
}
}   // namespace ns_hkpLinearParametricCurve_getPointsToDraw

// @f4 0x141f751a0
namespace ns_hkpLinearParametricCurve_transformPoints {
// Havok's four-float vector.
class hkVector4f {
public:
    void setRotatedDir(const class hkRotationf& r, const hkVector4f& v);
    void setTransformedPos(const class hkTransformf& t, const hkVector4f& v);

    __m128 m_quad;
};

// A 3x3 rotation stored as three column vectors.
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

// A rotation and a translation.
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

inline void hkVector4f::setRotatedDir(const hkRotationf& r, const hkVector4f& v)
{
    const __m128 v0 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 v1 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 v2 = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 a = _mm_mul_ps(r.m_col0.m_quad, v0);
    const __m128 b = _mm_mul_ps(r.m_col1.m_quad, v1);
    const __m128 c = _mm_mul_ps(r.m_col2.m_quad, v2);
    m_quad = _mm_add_ps(_mm_add_ps(b, a), c);
}

inline void hkVector4f::setTransformedPos(const hkTransformf& t, const hkVector4f& v)
{
    hkVector4f rotated;
    rotated.setRotatedDir(t.m_rotation, v);
    m_quad = _mm_add_ps(rotated.m_quad, t.m_translation.m_quad);
}

// Havok's array: data, size, capacity and flags.
template <class T, class Allocator>
class hkArray {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

// A reference-counted Havok object.
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}

    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};

// A path a point-to-path constraint follows.
class hkpParametricCurve : public hkReferencedObject {
};

// A path made of straight segments between points.
class hkpLinearParametricCurve : public hkpParametricCurve {
public:
    virtual void transformPoints(const hkTransformf& transformation);

    float m_smoothingFactor;
    bool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// Moves every point of the path by the transform.  src: PC_PDB_2019 0x141f751a0
void hkpLinearParametricCurve::transformPoints(const hkTransformf& transformation)
{
    const int numPoints = m_points.getSize();
    for (int i = 0; i < numPoints; i++)
    {
        m_points[i].setTransformedPos(transformation, m_points[i]);
    }
}
}   // namespace ns_hkpLinearParametricCurve_transformPoints

// @f4 0x141f753d0
namespace ns_hkpLinearParametricCurve_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkpLinearParametricCurve_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkpLinearParametricCurve_operator_new
