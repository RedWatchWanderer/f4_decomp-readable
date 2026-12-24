// Functions of Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dff2b0
namespace ns_cleanupLoadedObjecthclOutputConvertOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclOutputConvertOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclOutputConvertOperator

// @f4 0x141dff2f0
namespace ns_hclOutputConvertOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclOutputConvertOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator();
    virtual ~hclOutputConvertOperator();
};

hclOutputConvertOperator::hclOutputConvertOperator()
{
    type = 15;
}
}   // namespace ns_hclOutputConvertOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dff340
namespace ns_hclOutputConvertOperator_operator_delete {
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
void hclOutputConvertOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclOutputConvertOperator_operator_delete

// @f4 0x141dff390
namespace ns_hclOutputConvertOperator_scalar_deleting_dtor {
void hclOutputConvertOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclOutputConvertOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclOutputConvertOperator(void* object, uint32_t flags) {
    hclOutputConvertOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 88 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclOutputConvertOperator_scalar_deleting_dtor

// @f4 0x142b0d670
namespace ns_init_hclOutputConvertOperatorClass {
extern unsigned char hclOutputConvertOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclOutputConvertOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclOutputConvertOperatorClass()
{
    hkClass_ctor(hclOutputConvertOperatorClass, "hclOutputConvertOperator", hclOperatorClass, 88, 0, 0, 0, 0, hclOutputConvertOperatorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclOutputConvertOperatorClass

// @f4 0x142b0d6e0
namespace ns_init_hclOutputConvertOperatorTypeInfo {
extern const void* hclOutputConvertOperatorTypeInfo;
extern const void* hclOutputConvertOperatorTypeInfo_m_scopedName;
extern void (*hclOutputConvertOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclOutputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclOutputConvertOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclOutputConvertOperatorTypeInfo_m_size;
extern char str_hclOutputConvertOperator[];
extern char str_hclOutputConvertOperator_2[];
void* getVtablehclOutputConvertOperator();
void finishLoadedObjecthclOutputConvertOperator();
void cleanupLoadedObjecthclOutputConvertOperator();

void init_hclOutputConvertOperatorTypeInfo()
{
	void* pResult = getVtablehclOutputConvertOperator();
	hclOutputConvertOperatorTypeInfo = str_hclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_scopedName = str_hclOutputConvertOperator_2;
	hclOutputConvertOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclOutputConvertOperator;
	hclOutputConvertOperatorTypeInfo_m_vtable = pResult;
	hclOutputConvertOperatorTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hclOutputConvertOperatorTypeInfo
