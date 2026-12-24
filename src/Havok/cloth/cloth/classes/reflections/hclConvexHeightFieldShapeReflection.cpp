// Functions of Havok/cloth/cloth/classes/reflections/hclConvexHeightFieldShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb0c0
namespace ns_hclConvexHeightFieldShape_staticClass {
extern char hclConvexHeightFieldShapeClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclConvexHeightFieldShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclConvexHeightFieldShape_staticClass() const
{
    return &hclConvexHeightFieldShapeClass;
}
}   // namespace ns_hclConvexHeightFieldShape_staticClass

// @f4 0x141dfb0d0
namespace ns_finishLoadedObjecthclConvexHeightFieldShape {
extern void* hclConvexHeightFieldShape_vftable[]; // ??_7hclConvexHeightFieldShape@@6B@

// src: RTTI (hclConvexHeightFieldShape, finished in place after loading: the type and the vtable)
struct LocalHclConvexHeightFieldShape
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexHeightFieldShape(LocalHclConvexHeightFieldShape* shape)
{
    if (shape)
    {
        shape->type = 5;
        shape->vtable = hclConvexHeightFieldShape_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthclConvexHeightFieldShape

// @f4 0x141dfb0f0
namespace ns_cleanupLoadedObjecthclConvexHeightFieldShape {
// Tail call through the object's vtable: the first virtual slot is invoked
// with a single zeroed integer argument.  src: instruction bytes at 0x141dfb0f0
struct DispatchHost {
    virtual void primary(int arg);

    void cleanupLoadedObjecthclConvexHeightFieldShape();
};

void DispatchHost::cleanupLoadedObjecthclConvexHeightFieldShape() {
    primary(0);
}
}   // namespace ns_cleanupLoadedObjecthclConvexHeightFieldShape

// @f4 0x141dfb100
namespace ns_getVtablehclConvexHeightFieldShape {
// src: reasoned name

extern unsigned char hclConvexHeightFieldShape_vftable[];

void* getVtablehclConvexHeightFieldShape()
{
    return hclConvexHeightFieldShape_vftable;
}
}   // namespace ns_getVtablehclConvexHeightFieldShape

// @f4 0x141dfb110
namespace ns_hclConvexHeightFieldShape_ctor {
// src: RTTI
class hclShape
{
public:
    hclShape(int32_t t) : type(t) {}
    virtual ~hclShape();

    uint64_t unk08;
    int32_t  type; // 0x10
};

// src: RTTI
class hclConvexHeightFieldShape : public hclShape
{
public:
    hclConvexHeightFieldShape();
    virtual ~hclConvexHeightFieldShape();
};

// Constructor: shape type 5.
hclConvexHeightFieldShape::hclConvexHeightFieldShape() : hclShape(5)
{
}
}   // namespace ns_hclConvexHeightFieldShape_ctor

// @f4 0x141dfb130
namespace ns_hclConvexHeightFieldShape_operator_new {
void* hclConvexHeightFieldShape_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hclConvexHeightFieldShape_operator_new

// @f4 0x141dfb140
namespace ns_hclConvexHeightFieldShape_operator_delete {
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
void hclConvexHeightFieldShape_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclConvexHeightFieldShape_operator_delete

// @f4 0x141dfb190
namespace ns_hclConvexHeightFieldShape_scalar_deleting_dtor {
void hclConvexHeightFieldShape_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexHeightFieldShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexHeightFieldShape(void* object, uint32_t flags) {
    hclConvexHeightFieldShape_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 176 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclConvexHeightFieldShape_scalar_deleting_dtor

// @f4 0x141dfb1f0
namespace ns_hclConvexHeightFieldShape_createTransformedShapeVirtual {
void hclConvexHeightFieldShape_createTransformedShape();

void hclConvexHeightFieldShape_createTransformedShapeVirtual(void)
{
    hclConvexHeightFieldShape_createTransformedShape();
    return;
}
}   // namespace ns_hclConvexHeightFieldShape_createTransformedShapeVirtual

// @f4 0x141dfb200
namespace ns_hclConvexHeightFieldShape_getClosestPoint4Virtual {
void hclConvexHeightFieldShape_getClosestPoint4();

void hclConvexHeightFieldShape_getClosestPoint4Virtual(void)
{
    hclConvexHeightFieldShape_getClosestPoint4();
    return;
}
}   // namespace ns_hclConvexHeightFieldShape_getClosestPoint4Virtual

// @f4 0x141dfb210
namespace ns_hclConvexHeightFieldShape_getClosestPointVirtual {
void hclConvexHeightFieldShape_getClosestPoint();

void hclConvexHeightFieldShape_getClosestPointVirtual(void)
{
    hclConvexHeightFieldShape_getClosestPoint();
    return;
}
}   // namespace ns_hclConvexHeightFieldShape_getClosestPointVirtual

// @f4 0x142b0c3c0
namespace ns_init_hclConvexHeightFieldShapeClass {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;
struct hkCustomAttributes;

extern hkClass hclConvexHeightFieldShapeClass;
extern hkClass hclShapeClass;
extern const hkClassMember hclConvexHeightFieldShape_Members[];

// hkClass constructor: name, parent, object size, interfaces, enums, members, defaults, attributes, flags, version.
hkClass* hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSize,
    const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
    int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int describedVersion);

// Static initializer: registers the reflection class of hclConvexHeightFieldShape.
void init_hclConvexHeightFieldShapeClass()
{
    hkClass_ctor(&hclConvexHeightFieldShapeClass, "hclConvexHeightFieldShape", &hclShapeClass, 0xb0, 0, 0, 0, 0,
        hclConvexHeightFieldShape_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hclConvexHeightFieldShapeClass

// @f4 0x142b0c430
namespace ns_init_hclConvexHeightFieldShapeTypeInfo {
const void* getVtablehclConvexHeightFieldShape();
void finishLoadedObjecthclConvexHeightFieldShape(void* object, int32_t finishing);
void cleanupLoadedObjecthclConvexHeightFieldShape(void* object);

extern const char* hclConvexHeightFieldShapeTypeInfo;
extern const char* hclConvexHeightFieldShapeTypeInfo_m_scopedName;
extern void (*hclConvexHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction)(void*, int32_t);
extern void (*hclConvexHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction)(void*);
extern const void* hclConvexHeightFieldShapeTypeInfo_m_vtable;
extern size_t hclConvexHeightFieldShapeTypeInfo_m_size;

void init_hclConvexHeightFieldShapeTypeInfo()
{
    const void* vtable = getVtablehclConvexHeightFieldShape();
    hclConvexHeightFieldShapeTypeInfo = "hclConvexHeightFieldShape";
    hclConvexHeightFieldShapeTypeInfo_m_scopedName = "!hclConvexHeightFieldShape";
    hclConvexHeightFieldShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclConvexHeightFieldShape;
    hclConvexHeightFieldShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclConvexHeightFieldShape;
    hclConvexHeightFieldShapeTypeInfo_m_vtable = vtable;
    hclConvexHeightFieldShapeTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hclConvexHeightFieldShapeTypeInfo
