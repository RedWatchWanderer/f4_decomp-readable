// Functions of Havok/cloth/cloth/classes/reflections/hclTransformSetDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03b20
namespace ns_finishLoadedObjecthclTransformSetDefinition {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclTransformSetDefinition_vftable[];

void finishLoadedObjecthclTransformSetDefinition(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclTransformSetDefinition_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclTransformSetDefinition

// @f4 0x141e03b50
namespace ns_cleanupLoadedObjecthclTransformSetDefinition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclTransformSetDefinition(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclTransformSetDefinition

// @f4 0x141e03b60
namespace ns_getVtablehclTransformSetDefinition {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*, int);

class hclTransformSetDefinition {
public:
    virtual void Update();
    uint8_t pad8[0x8];
    uint8_t member[16];
};

void* getVtablehclTransformSetDefinition()
{
    hclTransformSetDefinition obj;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(obj.member, 0);
    return *(void**)&obj;
}
}   // namespace ns_getVtablehclTransformSetDefinition

// @f4 0x141e03b90
namespace ns_hclTransformSetDefinition_ctor_hkFinishLoadedObjectFlag {
extern void* hclTransformSetDefinition_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclTransformSetDefinition_ctor(void** apThis)
{
	*apThis = hclTransformSetDefinition_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}
}   // namespace ns_hclTransformSetDefinition_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e03bc0
namespace ns_hclTransformSetDefinition_dtor {
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void* apThis);

void hclTransformSetDefinition_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}
}   // namespace ns_hclTransformSetDefinition_dtor

// @f4 0x141e03c00
namespace ns_hclTransformSetDefinition_operator_delete {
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
void hclTransformSetDefinition_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclTransformSetDefinition_operator_delete

// @f4 0x141e03c50
namespace ns_hclTransformSetDefinition_scalar_deleting_dtor {
struct Object;
struct Result1;
class Type2_58;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	Member10_Object k10;
};

struct Result1
{
	char pad00[0x58];
	Type2_58* p58;
};

class Type2_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* hclTransformSetDefinition_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x20;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_hclTransformSetDefinition_scalar_deleting_dtor

// @f4 0x142b0f830
namespace ns_init_hclTransformSetDefinitionClass {
extern unsigned char hclTransformSetDefinitionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclTransformSetDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclTransformSetDefinitionClass()
{
    hkClass_ctor(hclTransformSetDefinitionClass, "hclTransformSetDefinition", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hclTransformSetDefinitionClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclTransformSetDefinitionClass

// @f4 0x142b0f8a0
namespace ns_init_hclTransformSetDefinitionTypeInfo {
// Havok runtime type information for a reflected class (hkTypeInfo layout).
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;      // 0x08
    void (*m_finishLoadedObjectFunction)();   // 0x10
    void (*m_cleanupLoadedObjectFunction)();  // 0x18
    const void* m_vtable;          // 0x20
    size_t m_size;                 // 0x28
};

extern hkTypeInfo hclTransformSetDefinitionTypeInfo;

const void* getVtablehclTransformSetDefinition();
void finishLoadedObjecthclTransformSetDefinition();
void cleanupLoadedObjecthclTransformSetDefinition();

// Static initializer: fills in the type information of hclTransformSetDefinition.
void init_hclTransformSetDefinitionTypeInfo()
{
    const void* vtable = getVtablehclTransformSetDefinition();
    hclTransformSetDefinitionTypeInfo.m_typeName = "hclTransformSetDefinition";
    hclTransformSetDefinitionTypeInfo.m_scopedName = "!hclTransformSetDefinition";
    hclTransformSetDefinitionTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthclTransformSetDefinition;
    hclTransformSetDefinitionTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclTransformSetDefinition;
    hclTransformSetDefinitionTypeInfo.m_vtable = vtable;
    hclTransformSetDefinitionTypeInfo.m_size = 0x20;
}
}   // namespace ns_init_hclTransformSetDefinitionTypeInfo
