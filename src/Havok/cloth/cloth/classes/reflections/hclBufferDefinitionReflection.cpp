// Functions of Havok/cloth/cloth/classes/reflections/hclBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141df7f90
namespace ns_finishLoadedObjecthclBufferDefinition {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclBufferDefinition_vftable[];

void finishLoadedObjecthclBufferDefinition(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclBufferDefinition_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclBufferDefinition

// @f4 0x141df7fc0
namespace ns_cleanupLoadedObjecthclBufferDefinition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBufferDefinition(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBufferDefinition

// @f4 0x141df7fd0
namespace ns_getVtablehclBufferDefinition {
// The hclBufferDefinition vtable, used as the class's key.  src: RTTI
extern "C" char hclBufferDefinition_vftable[];

// Returns the pointer it is given.  src: reasoned name
extern "C" char* hkStringPtr_ctor_hkFinishLoadedObjectFlag(char* object, int value);

// The temporary the class registration builds: its vtable slot and the buffer
// the helper fills.  src: reasoned name
struct TempDefinition {
    void* vtable;       // +0x00
    char pad08[8];
    char storage[0x40]; // +0x10
};

// Produces the vtable pointer the class registration stores.  src: reasoned name
void* getVtablehclBufferDefinition()
{
    TempDefinition temp;
    temp.vtable = hclBufferDefinition_vftable;

    hkStringPtr_ctor_hkFinishLoadedObjectFlag(temp.storage, 0);

    return temp.vtable;
}
}   // namespace ns_getVtablehclBufferDefinition

// @f4 0x141df8050
namespace ns_hclBufferDefinition_ctor_hkFinishLoadedObjectFlag {
extern void* hclBufferDefinition_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclBufferDefinition_ctor_hkFinishLoadedObjectFlag(void** apThis)
{
	*apThis = hclBufferDefinition_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}
}   // namespace ns_hclBufferDefinition_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df8090
namespace ns_hclBufferDefinition_dtor {
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void* apThis);

void hclBufferDefinition_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}
}   // namespace ns_hclBufferDefinition_dtor

// @f4 0x141df80d0
namespace ns_hclBufferDefinition_operator_delete {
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
void hclBufferDefinition_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBufferDefinition_operator_delete

// @f4 0x141df8120
namespace ns_hclBufferDefinition_scalar_deleting_dtor {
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

Object* hclBufferDefinition_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x48;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_hclBufferDefinition_scalar_deleting_dtor

// @f4 0x142b0ba60
namespace ns_init_hclBufferDefinitionClass {
extern const char str_hclBufferDefinition[];          // "hclBufferDefinition"
extern const unsigned char hclBufferDefinitionClass_Members[]; // member descriptions
extern unsigned char hkReferencedObjectClass_2[];       // hkReferencedObjectClass
extern unsigned char hclBufferDefinitionClass[];       // hclBufferDefinitionClass

extern "C" void* hkClass_ctor(const void* cls, const char* name, const void* parent,
                               int size, const void* a5, int a6, const void* a7, int a8,
                               const void* members, int memberCount, const void* a11,
                               const void* a12, int a13, unsigned int a14);

void* init_hclBufferDefinitionClass() // src: PDB 1.10.155 dynamic initializer for 'hclBufferDefinitionClass'
{
    return hkClass_ctor(hclBufferDefinitionClass, str_hclBufferDefinition, hkReferencedObjectClass_2, 72,
                         nullptr, 0, nullptr, 0, hclBufferDefinitionClass_Members, 6,
                         nullptr, nullptr, 0, 1u);
}
}   // namespace ns_init_hclBufferDefinitionClass

// @f4 0x142b0bad0
namespace ns_init_hclBufferDefinitionTypeInfo {
extern const void* hclBufferDefinitionTypeInfo;
extern const void* hclBufferDefinitionTypeInfo_m_scopedName;
extern void (*hclBufferDefinitionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBufferDefinitionTypeInfo_m_vtable;
extern unsigned __int64 hclBufferDefinitionTypeInfo_m_size;
extern char str_hclBufferDefinition[];
extern char str_hclBufferDefinition_2[];
void* getVtablehclBufferDefinition();
void finishLoadedObjecthclBufferDefinition();
void cleanupLoadedObjecthclBufferDefinition();

void init_hclBufferDefinitionTypeInfo()
{
	void* pResult = getVtablehclBufferDefinition();
	hclBufferDefinitionTypeInfo = str_hclBufferDefinition;
	hclBufferDefinitionTypeInfo_m_scopedName = str_hclBufferDefinition_2;
	hclBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBufferDefinition;
	hclBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBufferDefinition;
	hclBufferDefinitionTypeInfo_m_vtable = pResult;
	hclBufferDefinitionTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hclBufferDefinitionTypeInfo
