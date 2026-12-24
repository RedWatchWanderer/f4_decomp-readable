// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141dfe980
namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNOperator

// @f4 0x141dfe9c0
namespace ns_hclObjectSpaceSkinOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceSkinOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (0).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinOperator : public hclOperator {
public:
    hclObjectSpaceSkinOperator();
    virtual ~hclObjectSpaceSkinOperator();
};

hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator()
{
    type = 0;
}
}   // namespace ns_hclObjectSpaceSkinOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfea00
namespace ns_hclObjectSpaceSkinPNOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceSkinPNOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (23).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator();
    virtual ~hclObjectSpaceSkinPNOperator();
};

hclObjectSpaceSkinPNOperator::hclObjectSpaceSkinPNOperator()
{
    type = 23;
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfea50
namespace ns_hclObjectSpaceSkinOperator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkReferencedObject
{
    const void* const* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the thread's Havok heap, using the size recorded in the object when it has one.
void hclObjectSpaceSkinOperator_operator_delete(hkReferencedObject* object, size_t size)
{
    size_t numBytes = size;
    if (object->memSize != 0xffff)
        numBytes = object->memSize;
    void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(static_cast<uint8_t*>(router) + 0x58);
    heap->blockFree(object, static_cast<int>(numBytes));
}
}   // namespace ns_hclObjectSpaceSkinOperator_operator_delete

// @f4 0x141dfeaa0
namespace ns_hclObjectSpaceSkinPNOperator_operator_delete {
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
void hclObjectSpaceSkinPNOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_operator_delete

// @f4 0x141dfeaf0
namespace ns_hclObjectSpaceSkinOperator_scalar_deleting_dtor {
void hclObjectSpaceSkinOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinOperator(void* object, uint32_t flags) {
    hclObjectSpaceSkinOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceSkinOperator_scalar_deleting_dtor

// @f4 0x141dfeb50
namespace ns_hclObjectSpaceSkinPNOperator_scalar_deleting_dtor {
void hclObjectSpaceSkinPNOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinPNOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinPNOperator(void* object, uint32_t flags) {
    hclObjectSpaceSkinPNOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 192 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_scalar_deleting_dtor

// @f4 0x142b0d140
namespace ns_init_hclObjectSpaceSkinPNOperatorClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hclObjectSpaceSkinPNOperatorClass;
extern const hkClass hclObjectSpaceSkinOperatorClass;
extern const hkClassMember hclObjectSpaceSkinPNOperatorClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hclObjectSpaceSkinPNOperatorClass()
{
    hkClass_ctor(&hclObjectSpaceSkinPNOperatorClass, "hclObjectSpaceSkinPNOperator", &hclObjectSpaceSkinOperatorClass, 0xc0,
        0, 0, 0, 0, hclObjectSpaceSkinPNOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceSkinPNOperatorClass

// @f4 0x142b0d1b0
namespace ns_init_hclObjectSpaceSkinPNOperatorTypeInfo {
extern const void* hclObjectSpaceSkinPNOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPNOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPNOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPNOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPNOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPNOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceSkinPNOperator[];
extern char str_hclObjectSpaceSkinPNOperator_2[];
void* getVtablehclObjectSpaceSkinPNOperator();
void finishLoadedObjecthclObjectSpaceSkinPNOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNOperator();

void init_hclObjectSpaceSkinPNOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNOperator();
	hclObjectSpaceSkinPNOperatorTypeInfo = str_hclObjectSpaceSkinPNOperator;
	hclObjectSpaceSkinPNOperatorTypeInfo_m_scopedName = str_hclObjectSpaceSkinPNOperator_2;
	hclObjectSpaceSkinPNOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPNOperator;
	hclObjectSpaceSkinPNOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPNOperator;
	hclObjectSpaceSkinPNOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPNOperatorTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hclObjectSpaceSkinPNOperatorTypeInfo
