// Functions of Havok/cloth/cloth/classes/reflections/hclCopyVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141dfb650
namespace ns_hclCopyVerticesOperator_staticClass {
extern char hclCopyVerticesOperatorClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclCopyVerticesOperator_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclCopyVerticesOperator_staticClass() const
{
    return &hclCopyVerticesOperatorClass;
}
}   // namespace ns_hclCopyVerticesOperator_staticClass

// @f4 0x141dfb6a0
namespace ns_cleanupLoadedObjecthclCopyVerticesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclCopyVerticesOperator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclCopyVerticesOperator

// @f4 0x141dfb6b0
namespace ns_getVtablehclCopyVerticesOperator {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclOperator_vftable[];
extern const void* const hclCopyVerticesOperator_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclCopyVerticesOperator()
{
    ConstraintSet object;
    object.vftable = hclOperator_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(object.name, 0);
    return hclCopyVerticesOperator_vftable;
}
}   // namespace ns_getVtablehclCopyVerticesOperator

// @f4 0x141dfb6e0
namespace ns_hclCopyVerticesOperator_ctor_hkFinishLoadedObjectFlag {
// The default constructor of hclCopyVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator();
    virtual ~hclCopyVerticesOperator();
};

hclCopyVerticesOperator::hclCopyVerticesOperator()
{
    type = 4;
}
}   // namespace ns_hclCopyVerticesOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfb720
namespace ns_hclCopyVerticesOperator_dtor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* hclOperator_vftable[];
void hkStringPtr_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void hclCopyVerticesOperator_dtor(Object* apThis)
{
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hclCopyVerticesOperator_dtor

// @f4 0x141dfb760
namespace ns_hclCopyVerticesOperator_operator_delete {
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
void hclCopyVerticesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclCopyVerticesOperator_operator_delete

// @f4 0x141dfb7b0
namespace ns_hclCopyVerticesOperator_scalar_deleting_dtor {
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
extern void* hclOperator_vftable[];
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

Object* hclCopyVerticesOperator_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x38;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_hclCopyVerticesOperator_scalar_deleting_dtor

// @f4 0x142b0c560
namespace ns_init_hclCopyVerticesOperatorClass {
extern unsigned char hclCopyVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclCopyVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclCopyVerticesOperatorClass()
{
    hkClass_ctor(hclCopyVerticesOperatorClass, "hclCopyVerticesOperator", hclOperatorClass, 56, 0, 0, 0, 0, hclCopyVerticesOperatorClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hclCopyVerticesOperatorClass

// @f4 0x142b0c5d0
namespace ns_init_hclCopyVerticesOperatorTypeInfo {
extern const void* hclCopyVerticesOperatorTypeInfo;
extern const void* hclCopyVerticesOperatorTypeInfo_m_scopedName;
extern void (*hclCopyVerticesOperatorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclCopyVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclCopyVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclCopyVerticesOperatorTypeInfo_m_size;
extern char str_hclCopyVerticesOperator[];
extern char str_hclCopyVerticesOperator_2[];
void* getVtablehclCopyVerticesOperator();
void finishLoadedObjecthclCopyVerticesOperator();
void cleanupLoadedObjecthclCopyVerticesOperator();

void init_hclCopyVerticesOperatorTypeInfo()
{
	void* pResult = getVtablehclCopyVerticesOperator();
	hclCopyVerticesOperatorTypeInfo = str_hclCopyVerticesOperator;
	hclCopyVerticesOperatorTypeInfo_m_scopedName = str_hclCopyVerticesOperator_2;
	hclCopyVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclCopyVerticesOperator;
	hclCopyVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclCopyVerticesOperator;
	hclCopyVerticesOperatorTypeInfo_m_vtable = pResult;
	hclCopyVerticesOperatorTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hclCopyVerticesOperatorTypeInfo
