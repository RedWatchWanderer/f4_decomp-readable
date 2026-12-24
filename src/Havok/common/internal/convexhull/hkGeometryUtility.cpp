// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x14169e4a0
namespace ns_hkGeometryUtility_createConvexGeometry_hkStridedVertices_hkGeometry {
struct Stream {
    char data[0x30];
};

struct Options {
    uint8_t flag;
    char data[0xf];
};

void hkgpConvexHull_ctor(Stream* self) throw();
void hkgpConvexHull_dtor(Stream* self) throw();
void hkgpConvexHull_BuildConfig_ctor(Options* self) throw();
int hkgpConvexHull_build_hkStridedVertices_hkgpConvexHull_BuildConfig(Stream* self, void* a, Options* options);
void hkgpConvexHull_generateGeometry(Stream* self, int a, void* b, int c, bool d);

void hkGeometryUtility_createConvexGeometry_hkStridedVertices_hkGeometry(void* first, void* second)
{
    Stream stream;
    hkgpConvexHull_ctor(&stream);
    Options options;
    hkgpConvexHull_BuildConfig_ctor(&options);
    options.flag = 1;
    if (hkgpConvexHull_build_hkStridedVertices_hkgpConvexHull_BuildConfig(&stream, first, &options) != -1)
        hkgpConvexHull_generateGeometry(&stream, 1, second, -1, true);
    hkgpConvexHull_dtor(&stream);
}
}   // namespace ns_hkGeometryUtility_createConvexGeometry_hkStridedVertices_hkGeometry

// @f4 0x14169e520
namespace ns_hkGeometryUtility_createConvexGeometry_hkGeometryUtility {
// Havok geometry-processing convex hull (src: RTTI ??_7hkgpConvexHull@@6B@ in its constructor and
// destructor callees). Fields below the workspace pointer are opaque to this unit.
struct hkgpConvexHull {
    void* vftable;
    unsigned int unk08;
    unsigned int pad0c;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// hkArray-style vertex list: { data, count, capacityAndFlags }.
struct HullPointList {
    void* data;
    int count;
    int capacity;
};

// 16-byte settings block initialized by FUN_141850 (word 0, float 0.99999, dword 0x1000100, word 0, byte 0);
// this unit only sets the first flag byte to 1 after construction.
struct HullSettings {
    unsigned char flag;
    unsigned char pad01;
    unsigned short pad02;
    float unk04;
    unsigned int unk08;
    unsigned short unk0c;
    unsigned char pad0e;
    unsigned char pad0f;
};

// Descriptor with two embedded vertex lists read by the second build step.
struct HullMeshDesc {
    unsigned char pad00[0x10];
    HullPointList list10;
    HullPointList list20;
};

void hkgpConvexHull_ctor(hkgpConvexHull* hull);
void hkgpConvexHull_BuildConfig_ctor(HullSettings* settings);
int hkgpConvexHull_build_hkStridedVertices_hkgpConvexHull_BuildConfig(hkgpConvexHull* hull, HullPointList* points, HullSettings* settings);
void hkgpConvexHull_generateGeometry(hkgpConvexHull* hull, int mode, HullMeshDesc* desc, int arg4, bool flag);
void hkgpConvexHull_buildIndices(hkgpConvexHull* hull, float tolerance, bool flag);
void hkgpConvexHull_fetchPlanes(hkgpConvexHull* hull, HullPointList* out);
void hkgpConvexHull_dtor(hkgpConvexHull* hull);

// Builds a convex hull over a vertex list: constructs the hull and its settings block, runs the build
// step (result -1 means the build failed and the post-processing and copy are skipped), then copies
// the hull's result into the caller's output list. The hull object is released on both paths.
void hkGeometryUtility_createConvexGeometry_hkGeometryUtility(HullPointList* points, HullMeshDesc* desc, HullPointList* out) {
    hkgpConvexHull hull;
    HullSettings settings;
    hkgpConvexHull_ctor(&hull);
    hkgpConvexHull_BuildConfig_ctor(&settings);
    settings.flag = 1;
    if (hkgpConvexHull_build_hkStridedVertices_hkgpConvexHull_BuildConfig(&hull, points, &settings) != -1) {
        hkgpConvexHull_generateGeometry(&hull, 1, desc, -1, true);
        hkgpConvexHull_buildIndices(&hull, 0.99998999f, false);
        hkgpConvexHull_fetchPlanes(&hull, out);
    }
    hkgpConvexHull_dtor(&hull);
}
}   // namespace ns_hkGeometryUtility_createConvexGeometry_hkGeometryUtility

// @f4 0x14169e5d0
namespace ns_hkGeometryUtility_createVerticesFromPlaneEquations {
extern void hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(void*, void*, void*);

void hkGeometryUtility_createVerticesFromPlaneEquations(void* a, void* b)
{
    BSSpinLock lock;
    hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(&lock, a, b);
}
}   // namespace ns_hkGeometryUtility_createVerticesFromPlaneEquations

// @f4 0x14169e5f0
namespace ns_hkGeometryUtility_createGeometryFromPlaneEquations {
struct StackObj30
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0xc];
    int m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkGeometryUtility_createConvexGeometry_hkStridedVertices_hkGeometry(void*, void*);
void hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(void*, void*, void*);

void hkGeometryUtility_createGeometryFromPlaneEquations(void* apArg1, Object* apArg2)
{
    __int64 tmp;
    StackObj20 verts;
    StackObj30 stridedVertices;
    verts.mc = 0x80000000;
    verts.m0 = 0;
    verts.m8 = 0;
    hkPlaneEquationUtil_getConvexVerticesFromPlaneEquations(&tmp, apArg1, &verts);
    int count = verts.m8;
    if (count > 0)
    {
        stridedVertices.m0 = verts.m0;
        stridedVertices.m8 = count;
        stridedVertices.mc = 0x10;
        hkGeometryUtility_createConvexGeometry_hkStridedVertices_hkGeometry(&stridedVertices, apArg2);
    }
    else
    {
        apArg2->m28 = 0;
        apArg2->m18 = 0;
    }
    unsigned int capacity = verts.mc;
    verts.m8 = 0;
    if ((int)capacity >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(verts.m0, (capacity & 0x3fffffff) * 0x10);
    }
}
}   // namespace ns_hkGeometryUtility_createGeometryFromPlaneEquations

// @f4 0x14169e6a0
namespace ns_hkGeometryUtility_getAxesFromCovariance {
struct Result {char value; Result(){} };
struct Matrix { __m128 c0,c1,c2; };
extern const __m128 g_vectorfConstants_29_m128_f32_0,g_vectorfConstants_30_m128_f32_0,g_vectorfConstants_31_m128_f32_0;
Result makeEigenvectors_hkGeometryUtility(Matrix&,int);
Result hkGeometryUtility_getAxesFromCovariance(Matrix& m,__m128* o0,__m128* o1,__m128* o2){
 Result result=makeEigenvectors_hkGeometryUtility(m,30);
 if(result.value==0){*o0=g_vectorfConstants_29_m128_f32_0;*o1=g_vectorfConstants_30_m128_f32_0;*o2=g_vectorfConstants_31_m128_f32_0;return result;}
 *o0=m.c0;*o1=m.c1;*o2=m.c2;
 __m128 a=*o0,b=*o1;
 __m128 left=_mm_mul_ps(_mm_shuffle_ps(b,b,0xc9),a);
 __m128 right=_mm_mul_ps(_mm_shuffle_ps(a,a,0xc9),b);
 __m128 cross=_mm_sub_ps(left,right);
 cross=_mm_shuffle_ps(cross,cross,0xc9);
 __m128 product=_mm_mul_ps(cross,*o2);
 __m128 det=_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(product,product,0x55),_mm_shuffle_ps(product,product,0)),_mm_shuffle_ps(product,product,0xaa));
 __m128i negative=_mm_castps_si128(_mm_cmplt_ps(det,_mm_setzero_ps()));
 __m128 sign=_mm_castsi128_ps(_mm_slli_epi32(_mm_srli_epi32(negative,31),31));
 *o2=_mm_xor_ps(sign,*o2);
 return result;
}
}   // namespace ns_hkGeometryUtility_getAxesFromCovariance

// @f4 0x14169ef10
namespace ns_hkGeometryUtility_createMinBoundingSphere_hkStridedVertices_float {
void hkGeometryUtility_createMinBoundingSphere_hkStridedVertices(void* apThis);

void* hkGeometryUtility_createMinBoundingSphere_hkStridedVertices_float(void* apThis)
{
	hkGeometryUtility_createMinBoundingSphere_hkStridedVertices(apThis);
	return apThis;
}
}   // namespace ns_hkGeometryUtility_createMinBoundingSphere_hkStridedVertices_float

// @f4 0x14169ef30
namespace ns_hkGeometryUtility_expandPlanes {
struct VecArray {
    __m128* data;
    int size;
    int capacity;

    void hkGeometryUtility_expandPlanes(float w);
};

void VecArray::hkGeometryUtility_expandPlanes(float w) {
    __m128 splat = _mm_load_ss(&w);
    splat = _mm_shuffle_ps(splat, splat, 0);
    __m128 zero = _mm_setzero_ps();
    __m128 hi = _mm_unpackhi_ps(zero, splat);
    __m128 offset = _mm_shuffle_ps(zero, hi, 0xc4);
    for (int i = 0; i < size; ++i) {
        data[i] = _mm_sub_ps(data[i], offset);
    }
}
}   // namespace ns_hkGeometryUtility_expandPlanes

// @f4 0x1416a2080
namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_dtor

// @f4 0x1416a20e0
namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_dtor

// @f4 0x1416a2200
namespace ns_MinBoundingSphereFinder_dtor {
extern "C" void MinBoundingSphereFinder_SimplexBoundingSphere_dtor(void* self);

extern "C" void MinBoundingSphereFinder_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x380;
    int count = 4;
    do {
        p -= 0xB0;
        MinBoundingSphereFinder_SimplexBoundingSphere_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_MinBoundingSphereFinder_dtor

// @f4 0x1416a2240
namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct Object{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;ArrayStorage first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;ArrayStorage second;void MinBoundingSphereFinder_SimplexBoundingSphere_dtor();};void Object::MinBoundingSphereFinder_SimplexBoundingSphere_dtor(){second.release(16);first.release(16);}
}   // namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_dtor

// @f4 0x1416a22e0
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign {
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {__m128* data;int count,capacity;Array& hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign(const Array&);};
Array& Array::hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_operator_assign

// @f4 0x1416a2390
namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign {
// Family reference: local matched task-0842. This target was independently reviewed; all four allocator RIP bindings resolve to 0x14382a4d0.
// Reference: FNV hkpinertiatensorcomputer.cpp copyFromArray and typed allocator wrappers; target SIMD stride 16 and global allocator.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);template<class T>void FreeArray(T* data,int count){Free(data,count*(int)sizeof(T));}template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {__m128* data;int count,capacity;Array& hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign(const Array&);};
Array& Array::hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign(const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.FreeArray(data,capacity&0x3fffffff);int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkInplaceArray_hkVector4f_2_hkContainerHeapAllocator_operator_assign

// @f4 0x1416a2440
namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign {
struct HavokAllocator
{
    virtual void* BlockAlloc(int bytes);
    virtual void BlockFree(void* memory, int bytes);
    virtual void* BufRealloc(void* memory, int oldBytes, int& bytes);
    virtual void* BufAlloc(int& bytes);
    virtual void BufFree(void* memory, int bytes);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

struct VectorArray
{
    __m128* data;
    int32_t size;
    int32_t capacityAndFlags;

    VectorArray& hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign(const VectorArray& source);
};

VectorArray& VectorArray::hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign(const VectorArray& source)
{
    HavokAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < source.size)
    {
        if (capacityAndFlags >= 0)
            allocator->BufFree(data, capacity * static_cast<int>(sizeof(*data)));

        int bytes = source.size * static_cast<int>(sizeof(*data));
        data = static_cast<__m128*>(allocator->BufAlloc(bytes));
        capacityAndFlags = bytes / static_cast<int>(sizeof(*data));
    }

    const int32_t count = source.size;
    __m128* destination = data;
    size = count;
    const __m128* origin = source.data;
    for (int32_t i = 0; i < count; ++i)
        destination[i] = origin[i];
    return *this;
}
}   // namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_operator_assign

// @f4 0x1416a24f0
namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* (*Allocate)(Heap*,int*);void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void* Allocate(int* n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;struct Array{__m128* data;int count,capacity;Array& operator=(const Array& rhs){if((capacity&0x3fffffff)<rhs.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*16);int bytes=rhs.count*16;data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);capacity=bytes/16;}count=rhs.count;for(int i=0;i<count;++i)data[i]=rhs.data[i];return *this;}};static void Copy(__m128* dest,const __m128* src,int n){for(int i=0;i<n;++i)dest[i]=src[i];}struct Prefix{__m128 a,b,c;Prefix& operator=(const Prefix& other){a=other.a;b=other.b;c=other.c;return *this;}};struct Object{Prefix prefix;Array first;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;Array second;Object& MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign(const Object&);};Object& Object::MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign(const Object& rhs){prefix=rhs.prefix;if((first.capacity&0x3fffffff)<rhs.first.count){if(first.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(first.data,(first.capacity&0x3fffffff)*16);int bytes=rhs.first.count*16;first.data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);first.capacity=bytes/16;}first.count=rhs.first.count;Copy(first.data,rhs.first.data,first.count);if((second.capacity&0x3fffffff)<rhs.second.count){if(second.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(second.data,(second.capacity&0x3fffffff)*16);int bytes=rhs.second.count*16;second.data=(__m128*)hkContainerHeapAllocator_s_alloc.Allocate(&bytes);second.capacity=bytes/16;}second.count=rhs.second.count;Copy(second.data,rhs.second.data,second.count);return *this;}
}   // namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_operator_assign

// @f4 0x1416a2720
namespace ns_hkArrayBase_hkVector4f_expandBy {
// src: reasoned name
struct Element10 {
    char unknown00[0x10];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData10 {
    Element10* data;
    int size;
    int capacity;

    Element10* hkArrayBase_hkVector4f_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element10* ArrayData10::hkArrayBase_hkVector4f_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element10));
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkVector4f_expandBy

// @f4 0x1416a27c0
namespace ns_hkArrayBase_hkVector4f_copyFromArray {
struct Allocator;struct Vtable {void* slots[3];void* (*Allocate)(Allocator*,int&);void (*Free)(Allocator*,void*,int);};struct Allocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};
struct Array{__m128* data;int count,capacity;Array& hkArrayBase_hkVector4f_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_hkVector4f_copyFromArray(Allocator& allocator,const Array& other){
 int cap=capacity&0x3fffffff;
 if(cap<other.count){if(capacity>=0)allocator.Free(data,cap*16);int bytes=other.count*16;data=(__m128*)allocator.Allocate(bytes);capacity=bytes/16;}
 int n=other.count;count=n;
 __m128* destination=data;const __m128* source=other.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 return *this;
}
}   // namespace ns_hkArrayBase_hkVector4f_copyFromArray

// @f4 0x1416a2880
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 16-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x10];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1416a2880
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase1416a2880<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandBy)
template <class T>
class hkArray1416a2880 : public hkArrayBase1416a2880<T>
{
public:
    T* expandBy(int n) { return this->_expandBy(hkContainerHeapAllocator_s_alloc, n); }
};

template class hkArray1416a2880<Element>;
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandBy
