// Functions of Havok/behavior/utilities/classes/reflections/hkbAssetLoaderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3470
namespace ns_finishLoadedObjecthkbAssetBundle {
// Same code as 0x141a97c80 (matched). Original name unknown.

extern void* hkbAssetBundle_vftable;

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* ptr);

void finishLoadedObjecthkbAssetBundle(void* self)
{
    if (self != 0)
    {
        *(void**)self = &hkbAssetBundle_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)self + 0x20);
    }
}
}   // namespace ns_finishLoadedObjecthkbAssetBundle

// @f4 0x1419b34a0
namespace ns_cleanupLoadedObjecthkbAssetBundle {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAssetBundle(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAssetBundle

// @f4 0x1419b34b0
namespace ns_getVtablehkbAssetBundle {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct Target
{
    void* m_vtable;
    __int64 m_pad0;
    __int64 m_pad1;
    __int64 m_pad2;
    unsigned __int64 m_base[1];
};

extern "C" char hkbAssetBundle_vftable;
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, hkFinishLoadedObjectFlag);

// src: PC_PDB_2019 0x1419b34b0
void* getVtablehkbAssetBundle()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    Target u;
    u.m_vtable = &hkbAssetBundle_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.m_base, flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbAssetBundle

// @f4 0x1419b34e0
namespace ns_finishLoadedObjecthkbAssetBundleStringData {
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p, int finishing);

// src: PC_PDB_2019 0x1419b34e0
void finishLoadedObjecthkbAssetBundleStringData(void* p, int finishing) {
    if (p) {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p, finishing);
    }
}
}   // namespace ns_finishLoadedObjecthkbAssetBundleStringData

// @f4 0x1419b3500
namespace ns_cleanupLoadedObjecthkbAssetBundleStringData {
void hkbAssetBundleStringData_dtor();

void cleanupLoadedObjecthkbAssetBundleStringData(void)
{
    hkbAssetBundleStringData_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkbAssetBundleStringData

// @f4 0x1419b3510
namespace ns_hkArray_hkRefVariant_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419b3510  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct hkArray_hkRefVariant_hkContainerHeapAllocator_ctor
{
    hkArray_hkRefVariant_hkContainerHeapAllocator_ctor();
};

hkArray_hkRefVariant_hkContainerHeapAllocator_ctor::hkArray_hkRefVariant_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkRefVariant_hkContainerHeapAllocator_ctor

// @f4 0x1419b3520
namespace ns_hkArrayBase_hkRefVariant_ctor {
// src: PC_PDB_2019 0x1419b3520  hkArrayBase<hkRefVariant>::hkArrayBase<hkRefVariant>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkRefVariant_ctor
{
    hkArrayBase_hkRefVariant_ctor();
};

hkArrayBase_hkRefVariant_ctor::hkArrayBase_hkRefVariant_ctor()
{
}
}   // namespace ns_hkArrayBase_hkRefVariant_ctor

// @f4 0x1419b3530
namespace ns_hkEnum_hkbAssetBundle_BundleType_signed_char_ctor {
// src: PC_PDB_2019 0x1419b3530  hkEnum<hkbAssetBundle::BundleType,signed char>::hkEnum<hkbAssetBundle::BundleType,signed char>()
struct hkEnum_hkbAssetBundle_BundleType_signed_char_ctor
{
    hkEnum_hkbAssetBundle_BundleType_signed_char_ctor();
};

hkEnum_hkbAssetBundle_BundleType_signed_char_ctor::hkEnum_hkbAssetBundle_BundleType_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkbAssetBundle_BundleType_signed_char_ctor

// @f4 0x1419b3570
namespace ns_hkbAssetBundleStringData_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbAssetBundleStringData_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkbAssetBundleStringData_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419b3680
namespace ns_hkbAssetBundleStringData_dtor {
// src: PC_PDB_2019 0x1419b3680

extern "C" void hkStringPtr_dtor(void* str);
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// src: Havok SDK
struct StringPtr { void* data; };
struct Bundle {
    uint8_t pad[8];
    StringPtr* strings;
    int32_t count;
    uint32_t capacity;
    ~Bundle();
};

Bundle::~Bundle() {

    StringPtr* arr = strings;
    for (int32_t i = count - 1; i >= 0; --i) hkStringPtr_dtor(&arr[i]);
    uint32_t cap = capacity;
    count = 0;
    if ((int32_t)cap >= 0) {
        void* mgr = hkContainerHeapAllocator_s_alloc;
        void** fn = *(void***)mgr;
        uint32_t bytes = (cap & 0x3fffffff) * 8;
        ((void (*)(void*, void*, uint32_t))fn[4])(mgr, strings, bytes);
    }
    strings = nullptr;
    capacity = 0x80000000;
    hkStringPtr_dtor(this);
}
}   // namespace ns_hkbAssetBundleStringData_dtor

// @f4 0x1419b3730
namespace ns_hkbAssetBundle_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbAssetBundle_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbAssetBundle_operator_delete

// @f4 0x1419b3780
namespace ns_hkbAssetBundleStringData_operator_delete {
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

void hkbAssetBundleStringData_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbAssetBundleStringData_operator_delete

// @f4 0x1419b37c0
namespace ns_hkbAssetBundle_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAssetBundle_dtor(void* self);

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
    hkbAssetBundle_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAssetBundle_scalar_deleting_dtor

// @f4 0x1419b3820
namespace ns_hkbAssetBundleStringData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbAssetBundleStringData_dtor(void* self);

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
    hkbAssetBundleStringData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkbAssetBundleStringData_scalar_deleting_dtor

// @f4 0x142ae4820
namespace ns_init_hkbAssetBundleClass {
extern unsigned char hkbAssetBundleEnums[];
extern unsigned char hkbAssetBundleClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbAssetBundleClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAssetBundleClass()
{
    hkClass_ctor(hkbAssetBundleClass, "hkbAssetBundle", hkReferencedObjectClass_2, 48, 0, 0, hkbAssetBundleEnums, 1, hkbAssetBundleClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAssetBundleClass

// @f4 0x142ae4890
namespace ns_init_hkbAssetBundleClass_Members {
extern uint64_t hkbAssetBundleBundleTypeEnum;
extern uint64_t hkbAssetBundleClass_Members_2_m_enum;

void init_hkbAssetBundleClass_Members()
{
    hkbAssetBundleClass_Members_2_m_enum = hkbAssetBundleBundleTypeEnum;
}
}   // namespace ns_init_hkbAssetBundleClass_Members

// @f4 0x142ae48a0
namespace ns_init_hkbAssetBundleStringDataClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbAssetBundleStringDataClass;
extern hkClassMember const hkbAssetBundleStringDataClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbAssetBundleStringData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbAssetBundleStringData()
{
    hkClass_ctor(&hkbAssetBundleStringDataClass, "hkbAssetBundleStringData", 0, 0x18, 0, 0, 0, 0, hkbAssetBundleStringDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAssetBundleStringDataClass

// @f4 0x142ae4900
namespace ns_init_hkbAssetBundleTypeInfo {
extern const char* hkbAssetBundleTypeInfo;
extern const char* hkbAssetBundleTypeInfo_m_scopedName;
extern void* hkbAssetBundleTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAssetBundleTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAssetBundleTypeInfo_m_vtable;
extern unsigned __int64 hkbAssetBundleTypeInfo_m_size;
void* getVtablehkbAssetBundle_hkbAssetLoaderReflection();
void finishLoadedObjecthkbAssetBundle(void* apObject);
void cleanupLoadedObjecthkbAssetBundle(void* apObject);

void init_hkbAssetBundleTypeInfo()
{
	void* pType = getVtablehkbAssetBundle_hkbAssetLoaderReflection();
	hkbAssetBundleTypeInfo = "hkbAssetBundle";
	hkbAssetBundleTypeInfo_m_scopedName = "!hkbAssetBundle";
	hkbAssetBundleTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAssetBundle;
	hkbAssetBundleTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAssetBundle;
	hkbAssetBundleTypeInfo_m_vtable = pType;
	hkbAssetBundleTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbAssetBundleTypeInfo
