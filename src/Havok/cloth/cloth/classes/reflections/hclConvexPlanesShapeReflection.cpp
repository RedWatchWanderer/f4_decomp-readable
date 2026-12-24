// Functions of Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb220
namespace ns_hclConvexPlanesShape_staticClass {
extern char hclConvexPlanesShapeClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclConvexPlanesShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclConvexPlanesShape_staticClass() const
{
    return &hclConvexPlanesShapeClass;
}
}   // namespace ns_hclConvexPlanesShape_staticClass

// @f4 0x141dfb230
namespace ns_finishLoadedObjecthclConvexPlanesShape {
extern void* hclConvexPlanesShape_vftable[]; // ??_7hclConvexPlanesShape@@6B@

// src: RTTI (hclConvexPlanesShape, finished in place after loading: the type and the vtable)
struct LocalHclConvexPlanesShape
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexPlanesShape(LocalHclConvexPlanesShape* shape)
{
    if (shape)
    {
        shape->type = 0xb;
        shape->vtable = hclConvexPlanesShape_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthclConvexPlanesShape

// @f4 0x141dfb250
namespace ns_cleanupLoadedObjecthclConvexPlanesShape {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclConvexPlanesShape();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthclConvexPlanesShape()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclConvexPlanesShape

// @f4 0x141dfb260
namespace ns_getVtablehclConvexPlanesShape {
// src: reasoned name

extern unsigned char hclConvexPlanesShape_vftable[];

void* getVtablehclConvexPlanesShape()
{
    return hclConvexPlanesShape_vftable;
}
}   // namespace ns_getVtablehclConvexPlanesShape

// @f4 0x141dfb270
namespace ns_hclConvexPlanesShape_ctor_hkFinishLoadedObjectFlag {
// The hclConvexPlanesShape vtable.  src: RTTI (??_7hclConvexPlanesShape@@6B@)
extern "C" uint8_t hclConvexPlanesShape_vftable[];

// The convex planes shape object being initialised.  src: reasoned name
struct ConvexPlanesShape
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[8];
    int32_t m_iTypeTag;   // 0x10
};

// src: reasoned name — sets the shape up as type 0xb.
ConvexPlanesShape* hclConvexPlanesShape_ctor_hkFinishLoadedObjectFlag(ConvexPlanesShape* self)
{
    self->m_pVtable = hclConvexPlanesShape_vftable;
    self->m_iTypeTag = 0xb;
    return self;
}
}   // namespace ns_hclConvexPlanesShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfb290
namespace ns_hclConvexPlanesShape_operator_new {
void* hclConvexPlanesShape_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hclConvexPlanesShape_operator_new

// @f4 0x141dfb2a0
namespace ns_hclConvexPlanesShape_operator_delete {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclConvexPlanesShape_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclConvexPlanesShape_operator_delete

// @f4 0x141dfb2f0
namespace ns_hclConvexPlanesShape_scalar_deleting_dtor {
void hclConvexPlanesShape_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexPlanesShape(void* object, uint32_t flags) {
    hclConvexPlanesShape_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 224 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclConvexPlanesShape_scalar_deleting_dtor

// @f4 0x141dfb350
namespace ns_hclConvexPlanesShape_createTransformedShapeVirtual {
void hclConvexPlanesShape_createTransformedShape();

void hclConvexPlanesShape_createTransformedShapeVirtual(void)
{
    hclConvexPlanesShape_createTransformedShape();
    return;
}
}   // namespace ns_hclConvexPlanesShape_createTransformedShapeVirtual

// @f4 0x141dfb360
namespace ns_hclConvexPlanesShape_getClosestPoint4 {
// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace ns_hclConvexPlanesShape_getClosestPoint4

// @f4 0x141dfb4d0
namespace ns_hclConvexPlanesShape_getClosestPoint4Virtual {
// Forward declarations of Havok types (not in shared headers)
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;
};

// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace ns_hclConvexPlanesShape_getClosestPoint4Virtual

// @f4 0x141dfb640
namespace ns_hclConvexPlanesShape_getClosestPointVirtual {
void hclConvexPlanesShape_getClosestPoint();

void hclConvexPlanesShape_getClosestPointVirtual(void)
{
    hclConvexPlanesShape_getClosestPoint();
    return;
}
}   // namespace ns_hclConvexPlanesShape_getClosestPointVirtual

// @f4 0x142b0c490
namespace ns_init_hclConvexPlanesShapeClass {
extern unsigned char hclConvexPlanesShape_Members[];
extern unsigned char hclShapeClass[];
extern unsigned char hclConvexPlanesShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclConvexPlanesShapeClass()
{
    hkClass_ctor(hclConvexPlanesShapeClass, "hclConvexPlanesShape", hclShapeClass, 224, 0, 0, 0, 0, hclConvexPlanesShape_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclConvexPlanesShapeClass

// @f4 0x142b0c500
namespace ns_init_hclConvexPlanesShapeTypeInfo {
extern const void* hclConvexPlanesShapeTypeInfo;
extern const void* hclConvexPlanesShapeTypeInfo_m_scopedName;
extern void (*hclConvexPlanesShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclConvexPlanesShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclConvexPlanesShapeTypeInfo_m_vtable;
extern unsigned __int64 hclConvexPlanesShapeTypeInfo_m_size;
extern char str_hclConvexPlanesShape[];
extern char str_hclConvexPlanesShape_2[];
void* getVtablehclConvexPlanesShape();
void finishLoadedObjecthclConvexPlanesShape();
void cleanupLoadedObjecthclConvexPlanesShape();

void init_hclConvexPlanesShapeTypeInfo()
{
	void* pResult = getVtablehclConvexPlanesShape();
	hclConvexPlanesShapeTypeInfo = str_hclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_scopedName = str_hclConvexPlanesShape_2;
	hclConvexPlanesShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_vtable = pResult;
	hclConvexPlanesShapeTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hclConvexPlanesShapeTypeInfo
