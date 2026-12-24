// Functions of Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174c640
namespace ns_hkRootLevelContainer_staticClass {
extern unsigned char hkRootLevelContainerClass[];

void* hkRootLevelContainer_staticClass()
{
    return hkRootLevelContainerClass;
}
}   // namespace ns_hkRootLevelContainer_staticClass

// @f4 0x14174c650
namespace ns_hkRootLevelContainer_NamedVariant_staticClass {
extern unsigned char hkRootLevelContainerNamedVariantClass[];

void* hkRootLevelContainer_NamedVariant_staticClass()
{
    return hkRootLevelContainerNamedVariantClass;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_staticClass

// @f4 0x14174c660
namespace ns_finishLoadedObjecthkRootLevelContainerNamedVariant {
void hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag(void* param);

void finishLoadedObjecthkRootLevelContainerNamedVariant(void* param)
{
    if (param != nullptr)
    {
        hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag(param);
    }
}
}   // namespace ns_finishLoadedObjecthkRootLevelContainerNamedVariant

// @f4 0x14174c680
namespace ns_cleanupLoadedObjecthkRootLevelContainerNamedVariant {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};


void hkStringPtr_dtor(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthkRootLevelContainerNamedVariant(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    hkStringPtr_dtor(&apArg1->m8);
    hkStringPtr_dtor(apArg1);
}
}   // namespace ns_cleanupLoadedObjecthkRootLevelContainerNamedVariant

// @f4 0x14174c6f0
namespace ns_finishLoadedObjecthkRootLevelContainer {
void hkRootLevelContainer_ctor(void* param);

void finishLoadedObjecthkRootLevelContainer(void* param)
{
    if (param != nullptr)
    {
        hkRootLevelContainer_ctor(param);
    }
}
}   // namespace ns_finishLoadedObjecthkRootLevelContainer

// @f4 0x14174c710
namespace ns_cleanupLoadedObjecthkRootLevelContainer {
// src: PC_PDB_2019 0x14174c710
// The reflection cleanup invokes the object's scalar deleting destructor with
// the "keep allocation" flag cleared.
extern "C" void hkRootLevelContainer_scalar_deleting_dtor(void* p, int flags);

void cleanupLoadedObjecthkRootLevelContainer(void* p)
{
    hkRootLevelContainer_scalar_deleting_dtor(p, 0);
}
}   // namespace ns_cleanupLoadedObjecthkRootLevelContainer

// @f4 0x14174c820
namespace ns_hkRootLevelContainer_operator_delete {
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

void hkRootLevelContainer_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkRootLevelContainer_operator_delete

// @f4 0x142ae18f0
namespace ns_init_hkRootLevelContainerClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRootLevelContainerClass_Members[];
extern unsigned char hkRootLevelContainerClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRootLevelContainerClass()
{
    hkClass_ctor(hkRootLevelContainerClass, "hkRootLevelContainer", 0, 16,
                  0, 0, 0, 0, hkRootLevelContainerClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRootLevelContainerClass

// @f4 0x142ae1950
namespace ns_init_hkRootLevelContainerNamedVariantClass {
extern unsigned char hkRootLevelContainer_NamedVariant_Members[];
extern unsigned char hkRootLevelContainerNamedVariantClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkRootLevelContainerNamedVariantClass()
{
    hkClass_ctor(hkRootLevelContainerNamedVariantClass, "hkRootLevelContainerNamedVariant", 0, 24, 0, 0, 0, 0, hkRootLevelContainer_NamedVariant_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkRootLevelContainerNamedVariantClass
