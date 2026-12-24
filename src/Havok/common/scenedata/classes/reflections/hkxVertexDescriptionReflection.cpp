// Functions of Havok/common/scenedata/classes/reflections/hkxVertexDescriptionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ab4a00
namespace ns_hkxVertexDescription_staticClass {
extern unsigned char hkxVertexDescriptionClass[];

void* hkxVertexDescription_staticClass()
{
    return hkxVertexDescriptionClass;
}
}   // namespace ns_hkxVertexDescription_staticClass

// @f4 0x141ab4a10
namespace ns_hkxVertexDescription_ElementDecl_staticClass {
extern unsigned char hkxVertexDescriptionElementDeclClass[];

void* hkxVertexDescription_ElementDecl_staticClass()
{
    return hkxVertexDescriptionElementDeclClass;
}
}   // namespace ns_hkxVertexDescription_ElementDecl_staticClass

// @f4 0x141ab4a20
namespace ns_finishLoadedObjecthkxVertexDescriptionElementDecl {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkxVertexDescriptionElementDecl(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)object + 0x10);
}
}   // namespace ns_finishLoadedObjecthkxVertexDescriptionElementDecl

// @f4 0x141ab4a40
namespace ns_cleanupLoadedObjecthkxVertexDescriptionElementDecl {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxVertexDescriptionElementDecl(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
}
}   // namespace ns_cleanupLoadedObjecthkxVertexDescriptionElementDecl

// @f4 0x141ab4a50
namespace ns_finishLoadedObjecthkxVertexDescription {
void hkxVertexDescription_ctor(void* object);

void finishLoadedObjecthkxVertexDescription(void* object)
{
    if (object != 0)
        hkxVertexDescription_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkxVertexDescription

// @f4 0x141ab4a70
namespace ns_cleanupLoadedObjecthkxVertexDescription {
void hkxVertexDescription_dtor();

void cleanupLoadedObjecthkxVertexDescription(void)
{
    hkxVertexDescription_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkxVertexDescription

// @f4 0x141ab4a80
namespace ns_hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor {
// src: PC_PDB_2019 0x141ab4a80  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor
{
    hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor();
};

hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor::hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor()
{
}
}   // namespace ns_hkEnum_hkxVertexDescription_DataType_unsigned_short_ctor

// @f4 0x141ab4a90
namespace ns_hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor {
// src: PC_PDB_2019 0x141ab4a90  hkEnum<hkxVertexDescription::DataUsage,unsigned short>::hkEnum<hkxVertexDescription::DataUsage,unsigned short>()
struct hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor
{
    hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor();
};

hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor::hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor()
{
}
}   // namespace ns_hkEnum_hkxVertexDescription_DataUsage_unsigned_short_ctor

// @f4 0x141ab4aa0
namespace ns_hkxVertexDescription_ElementDecl_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkxVertexDescription_ElementDecl_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hkxVertexDescription_ElementDecl_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ab4ae0
namespace ns_hkxVertexDescription_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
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
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkxVertexDescription_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkxVertexDescription_operator_delete

// @f4 0x141ab4b20
namespace ns_hkxVertexDescription_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexDescription_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkxVertexDescription_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkxVertexDescription_scalar_deleting_dtor

// @f4 0x142aea580
namespace ns_init_hkxVertexDescriptionClass {
extern unsigned char hkxVertexDescriptionClass_Members[];
extern unsigned char hkxVertexDescriptionEnums[];
extern unsigned char hkxVertexDescriptionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionClass()
{
    hkClass_ctor(hkxVertexDescriptionClass, "hkxVertexDescription", 0, 16, 0, 0, hkxVertexDescriptionEnums, 2, hkxVertexDescriptionClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxVertexDescriptionClass

// @f4 0x142aea5f0
namespace ns_init_hkxVertexDescriptionElementDeclClass {
extern unsigned char hkxVertexDescription_ElementDeclClass_Members[];
extern unsigned char hkxVertexDescriptionElementDeclClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexDescriptionElementDeclClass()
{
    hkClass_ctor(hkxVertexDescriptionElementDeclClass, "hkxVertexDescriptionElementDecl", 0, 24, 0, 0, 0, 0, hkxVertexDescription_ElementDeclClass_Members, 6, 0, 0, 0, 4);
}
}   // namespace ns_init_hkxVertexDescriptionElementDeclClass

// @f4 0x142aea660
namespace ns_init_hkxVertexDescription_ElementDeclClass_Members {
extern uint64_t hkxVertexDescriptionDataTypeEnum;
extern uint64_t hkxVertexDescription_ElementDeclClass_Members_1_m_enum;
extern uint64_t hkxVertexDescriptionDataUsageEnum;
extern uint64_t hkxVertexDescription_ElementDeclClass_Members_2_m_enum;

// src: REASONED; Copies two static values in order.
void init_hkxVertexDescription_ElementDeclClass_Members() {
    hkxVertexDescription_ElementDeclClass_Members_1_m_enum = hkxVertexDescriptionDataTypeEnum;
    hkxVertexDescription_ElementDeclClass_Members_2_m_enum = hkxVertexDescriptionDataUsageEnum;
}
}   // namespace ns_init_hkxVertexDescription_ElementDeclClass_Members
