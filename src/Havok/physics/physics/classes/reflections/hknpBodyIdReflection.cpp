// Functions of Havok/physics/physics/classes/reflections/hknpBodyIdReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e039d0
namespace ns_hknpBodyReference_staticClass {
extern char hknpBodyReferenceClass;

class BGSProcedureRangeExecState
{
public:
    const void* hknpBodyReference_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpBodyReference_staticClass() const
{
    return &hknpBodyReferenceClass;
}
}   // namespace ns_hknpBodyReference_staticClass

// @f4 0x141e039e0
namespace ns_finishLoadedObjecthknpBodyReference {
extern void* hknpBodyReference_vftable[]; // ??_7hknpBodyReference@@6B@

// src: RTTI (hknpBodyReference, finished in place after loading: only the vtable is set)
struct hknpBodyReference_141e039e0
{
    void** vtable;
};

void finishLoadedObjecthknpBodyReference(hknpBodyReference_141e039e0* object)
{
    if (object)
        object->vtable = hknpBodyReference_vftable;
}
}   // namespace ns_finishLoadedObjecthknpBodyReference

// @f4 0x141e03a00
namespace ns_cleanupLoadedObjecthknpBodyReference {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpBodyReference();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthknpBodyReference()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBodyReference

// @f4 0x141e03a10
namespace ns_getVtablehknpBodyReference {
// src: reasoned name

extern unsigned char hknpBodyReference_vftable[];

void* getVtablehknpBodyReference()
{
    return hknpBodyReference_vftable;
}
}   // namespace ns_getVtablehknpBodyReference

// @f4 0x141e03a20
namespace ns_hknpBodyId_ctor_hkFinishLoadedObjectFlag {
void* hknpBodyId_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}
}   // namespace ns_hknpBodyId_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e03a30
namespace ns_hknpBodyReference_ctor {
struct DispatchObject { const void* dispatch; };
extern const char hknpBodyReference_vftable[];

DispatchObject* hknpBodyReference_ctor(DispatchObject* self)
{
    self->dispatch = hknpBodyReference_vftable;
    return self;
}
}   // namespace ns_hknpBodyReference_ctor

// @f4 0x141e03a40
namespace ns_hknpBodyReference_dtor {
extern char hkBaseObject_vftable;

void hknpBodyReference_dtor(void *object) {
  *reinterpret_cast<char **>(object) = &hkBaseObject_vftable;
}
}   // namespace ns_hknpBodyReference_dtor

// @f4 0x141e03a50
namespace ns_hknpBodyReference_operator_new {
void* hknpBodyReference_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hknpBodyReference_operator_new

// @f4 0x141e03a60
namespace ns_hknpBodyReference_operator_delete {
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
void hknpBodyReference_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpBodyReference_operator_delete

// @f4 0x141e03ab0
namespace ns_hknpBodyReference_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBodyReference_scalar_deleting_dtor

// @f4 0x142b0f760
namespace ns_init_hknpBodyReferenceClass {
struct hkClassMember;

class hkClass
{
public:
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize, const hkClass** interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass hknpBodyReferenceClass;
extern hkClass hkReferencedObjectClass_2;
extern hkClassMember hknpBodyReferenceClass_Members;

// Static initializer of the hknpBodyReference reflection class (one declared member, 0x18 bytes).
void init_hknpBodyReferenceClass()
{
    hknpBodyReferenceClass.hkClass_ctor("hknpBodyReference", &hkReferencedObjectClass_2, 0x18, 0, 0, 0, 0, &hknpBodyReferenceClass_Members, 1, 0, 0, 0,
                                0);
}
}   // namespace ns_init_hknpBodyReferenceClass

// @f4 0x142b0f7d0
namespace ns_init_hknpBodyReferenceTypeInfo {
extern const char* hknpBodyReferenceTypeInfo;
extern const char* hknpBodyReferenceTypeInfo_m_scopedName;
extern void* hknpBodyReferenceTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpBodyReferenceTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpBodyReferenceTypeInfo_m_vtable;
extern unsigned __int64 hknpBodyReferenceTypeInfo_m_size;
void* getVtablehknpBodyReference();
void finishLoadedObjecthknpBodyReference(void* apObject);
void cleanupLoadedObjecthknpBodyReference(void* apObject);

void init_hknpBodyReferenceTypeInfo()
{
	void* pType = getVtablehknpBodyReference();
	hknpBodyReferenceTypeInfo = "hknpBodyReference";
	hknpBodyReferenceTypeInfo_m_scopedName = "!hknpBodyReference";
	hknpBodyReferenceTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpBodyReference;
	hknpBodyReferenceTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpBodyReference;
	hknpBodyReferenceTypeInfo_m_vtable = pType;
	hknpBodyReferenceTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hknpBodyReferenceTypeInfo
