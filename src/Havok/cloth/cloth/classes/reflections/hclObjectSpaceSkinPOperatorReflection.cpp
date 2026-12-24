// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dff120
namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclObjectSpaceSkinPOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclObjectSpaceSkinPOperator

// @f4 0x141dff160
namespace ns_hclObjectSpaceSkinPOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclObjectSpaceSkinPOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (22).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator();
    virtual ~hclObjectSpaceSkinPOperator();
};

hclObjectSpaceSkinPOperator::hclObjectSpaceSkinPOperator()
{
    type = 22;
}
}   // namespace ns_hclObjectSpaceSkinPOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dff1b0
namespace ns_hclObjectSpaceSkinPOperator_operator_delete {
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
void hclObjectSpaceSkinPOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclObjectSpaceSkinPOperator_operator_delete

// @f4 0x141dff200
namespace ns_hclObjectSpaceSkinPOperator_scalar_deleting_dtor {
extern void hclObjectSpaceSkinPOperator_dtor(void* object);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: reasoned name; deletes a sized object through the thread-local memory router.
void* DeleteThreadAllocatedSizedObject(void* object, unsigned int flags)
{
    hclObjectSpaceSkinPOperator_dtor(object);
    if (flags & 1) {
        unsigned short recordedSize = *reinterpret_cast<unsigned short*>(static_cast<char*>(object) + 0xa);
        unsigned int size = 0xc0;
        if (recordedSize != 0xffff)
            size = recordedSize;
        void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = *reinterpret_cast<void**>(static_cast<char*>(router) + 0x58);
        void** vtable = *static_cast<void***>(allocator);
        typedef void (*FreeSized)(void*, void*, unsigned int);
        ((FreeSized)vtable[2])(allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclObjectSpaceSkinPOperator_scalar_deleting_dtor

// @f4 0x142b0d5a0
namespace ns_init_hclObjectSpaceSkinPOperatorClass {
extern unsigned char hclObjectSpaceSkinPOperatorClass_Members[];
extern unsigned char hclObjectSpaceSkinOperatorClass[];
extern unsigned char hclObjectSpaceSkinPOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclObjectSpaceSkinPOperatorClass()
{
    hkClass_ctor(hclObjectSpaceSkinPOperatorClass, "hclObjectSpaceSkinPOperator", hclObjectSpaceSkinOperatorClass, 192, 0, 0, 0, 0, hclObjectSpaceSkinPOperatorClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclObjectSpaceSkinPOperatorClass

// @f4 0x142b0d610
namespace ns_init_hclObjectSpaceSkinPOperatorTypeInfo {
extern const void* hclObjectSpaceSkinPOperatorTypeInfo;
extern const void* hclObjectSpaceSkinPOperatorTypeInfo_m_scopedName;
extern void (*hclObjectSpaceSkinPOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclObjectSpaceSkinPOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclObjectSpaceSkinPOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclObjectSpaceSkinPOperatorTypeInfo_m_size;
extern char str_hclObjectSpaceSkinPOperator[];
extern char str_hclObjectSpaceSkinPOperator_2[];
void* getVtablehclObjectSpaceSkinPOperator();
void finishLoadedObjecthclObjectSpaceSkinPOperator();
void cleanupLoadedObjecthclObjectSpaceSkinPOperator();

void init_hclObjectSpaceSkinPOperatorTypeInfo()
{
	void* pResult = getVtablehclObjectSpaceSkinPOperator();
	hclObjectSpaceSkinPOperatorTypeInfo = str_hclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_scopedName = str_hclObjectSpaceSkinPOperator_2;
	hclObjectSpaceSkinPOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclObjectSpaceSkinPOperator;
	hclObjectSpaceSkinPOperatorTypeInfo_m_vtable = pResult;
	hclObjectSpaceSkinPOperatorTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hclObjectSpaceSkinPOperatorTypeInfo
