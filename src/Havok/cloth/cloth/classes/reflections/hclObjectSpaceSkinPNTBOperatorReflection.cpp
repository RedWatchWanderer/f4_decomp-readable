// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141dfee00
namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator

// @f4 0x141dfee40
namespace ns_hclObjectSpaceSkinPNTBOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceSkinPNTBOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (25).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator();
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator()
{
    type = 25;
}
}   // namespace ns_hclObjectSpaceSkinPNTBOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfee90
namespace ns_hclObjectSpaceSkinPNTBOperator_operator_delete {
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
void hclObjectSpaceSkinPNTBOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceSkinPNTBOperator_operator_delete

// @f4 0x141dfeee0
namespace ns_hclObjectSpaceSkinPNTBOperator_scalar_deleting_dtor {
void hclObjectSpaceSkinPNTBOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclObjectSpaceSkinPNTBOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclObjectSpaceSkinPNTBOperator(void* object, uint32_t flags) {
    hclObjectSpaceSkinPNTBOperator_dtor(object);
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
}   // namespace ns_hclObjectSpaceSkinPNTBOperator_scalar_deleting_dtor

// @f4 0x142b0d400
namespace ns_init_hclObjectSpaceSkinPNTBOperatorClass {
extern unsigned char hclObjectSpaceSkinPNTBOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPNTBOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPNTBOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPNTBOperatorClass, "hclObjectSpaceSkinPNTBOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPNTBOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceSkinPNTBOperatorClass

// @f4 0x142b0d470
namespace ns_init_hclObjectSpaceSkinPNTBOperatorTypeInfo {
extern const void* hclObjectSpaceSkinPNTBOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPNTBOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPNTBOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPNTBOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPNTBOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceSkinPNTBOperator[];
extern char str_hclObjectSpaceSkinPNTBOperator_2[];
void* getVtablehclObjectSpaceSkinPNTBOperator();
void finishLoadedObjecthclObjectSpaceSkinPNTBOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator();

void init_hclObjectSpaceSkinPNTBOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPNTBOperator();
	hclObjectSpaceSkinPNTBOperatorTypeInfo = str_hclObjectSpaceSkinPNTBOperator;
	hclObjectSpaceSkinPNTBOperatorTypeInfo_m_scopedName = str_hclObjectSpaceSkinPNTBOperator_2;
	hclObjectSpaceSkinPNTBOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPNTBOperator;
	hclObjectSpaceSkinPNTBOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPNTBOperator;
	hclObjectSpaceSkinPNTBOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPNTBOperatorTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hclObjectSpaceSkinPNTBOperatorTypeInfo
