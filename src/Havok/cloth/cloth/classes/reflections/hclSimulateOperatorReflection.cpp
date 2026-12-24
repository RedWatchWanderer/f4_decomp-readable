// Functions of Havok/cloth/cloth/classes/reflections/hclSimulateOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141e012f0
namespace ns_cleanupLoadedObjecthclSimulateOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimulateOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimulateOperator

// @f4 0x141e01330
namespace ns_hclSimulateOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclSimulateOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (1).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator();
    virtual ~hclSimulateOperator();
};

hclSimulateOperator::hclSimulateOperator()
{
    type = 1;
}
}   // namespace ns_hclSimulateOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e01370
namespace ns_hclSimulateOperator_dtor {
// Havok's memory allocator interface.  src: RTTI; layout: Havok SDK
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// The allocator Havok containers use (hkContainerHeapAllocator::s_alloc).  src: Havok SDK
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Returns a container buffer to the container allocator.  src: Havok SDK (hkContainerHeapAllocator)
inline void FreeBuffer(void* p, int numBytes) throw()
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->bufFree(p, numBytes);
}

// A Havok dynamic array; capacity's top bit means the buffer is not owned.  src: Havok SDK
template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            FreeBuffer(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkStringPtr;
void hkStringPtr_dtor(hkStringPtr* string) throw();

// A string pointer whose low bit marks ownership.  src: Havok SDK
struct hkStringPtr {
    const char* m_stringAndFlag;
    ~hkStringPtr() throw() { hkStringPtr_dtor(this); }
};

// src: RTTI; layout: Havok SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// A cloth operator.  src: RTTI; layout: Havok SDK
class hclOperator : public hkBaseObject {
public:
    virtual ~hclOperator() throw() {}

    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    hkStringPtr m_name;
    uint32_t m_operatorID;
};

// src: RTTI
class hclSimulateOperator : public hclOperator {
public:
    virtual ~hclSimulateOperator() throw();

    char unknown020[0x10];
    hkArray<uint32_t> m_entries;
};

hclSimulateOperator::~hclSimulateOperator() throw()
{
}
}   // namespace ns_hclSimulateOperator_dtor

// @f4 0x141e01400
namespace ns_hclSimulateOperator_operator_delete {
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
void hclSimulateOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimulateOperator_operator_delete

// @f4 0x141e01450
namespace ns_hclSimulateOperator_scalar_deleting_dtor {
void hclSimulateOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimulateOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimulateOperator(void* object, uint32_t flags) {
    hclSimulateOperator_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 72 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimulateOperator_scalar_deleting_dtor

// @f4 0x142b0e620
namespace ns_init_hclSimulateOperatorClass {
extern unsigned char hclSimulateOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclSimulateOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimulateOperatorClass()
{
    hkClass_ctor(hclSimulateOperatorClass, "hclSimulateOperator", hclOperatorClass, 72, 0, 0, 0, 0, hclSimulateOperatorClass_Members, 5, 0, 0, 0, 3);
}
}   // namespace ns_init_hclSimulateOperatorClass

// @f4 0x142b0e690
namespace ns_init_hclSimulateOperatorTypeInfo {
extern const void* hclSimulateOperatorTypeInfo;
extern const void* hclSimulateOperatorTypeInfo_m_scopedName;
extern void (*hclSimulateOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSimulateOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSimulateOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclSimulateOperatorTypeInfo_m_size;
extern char str_hclSimulateOperator[];
extern char str_hclSimulateOperator_2[];
void* getVtablehclSimulateOperator();
void finishLoadedObjecthclSimulateOperator();
void cleanupLoadedObjecthclSimulateOperator();

void init_hclSimulateOperatorTypeInfo()
{
	void* pResult = getVtablehclSimulateOperator();
	hclSimulateOperatorTypeInfo = str_hclSimulateOperator;
	hclSimulateOperatorTypeInfo_m_scopedName = str_hclSimulateOperator_2;
	hclSimulateOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSimulateOperator;
	hclSimulateOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSimulateOperator;
	hclSimulateOperatorTypeInfo_m_vtable = pResult;
	hclSimulateOperatorTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hclSimulateOperatorTypeInfo
