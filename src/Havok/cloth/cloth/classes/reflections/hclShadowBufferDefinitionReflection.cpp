// Functions of Havok/cloth/cloth/classes/reflections/hclShadowBufferDefinitionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141dffd70
namespace ns_finishLoadedObjecthclShadowBufferDefinition {
extern const void* hclBufferDefinition_vftable[];
extern const void* hclShadowBufferDefinition_vftable[];

struct ShadowBufferDefinitionStorage
{
    const void* vtable;
    unsigned __int64 referenceState;
    void* name;
};

extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* name);

// src: RTTI hclBufferDefinition and hclShadowBufferDefinition vtables; reasoned initialization name.
void InitializeShadowBufferDefinition(ShadowBufferDefinitionStorage* definition)
{
    if (definition) {
        definition->vtable = hclBufferDefinition_vftable;
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(&definition->name);
        definition->vtable = hclShadowBufferDefinition_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthclShadowBufferDefinition

// @f4 0x141dffdb0
namespace ns_cleanupLoadedObjecthclShadowBufferDefinition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclShadowBufferDefinition(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclShadowBufferDefinition

// @f4 0x141dffdc0
namespace ns_getVtablehclShadowBufferDefinition {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclBufferDefinition_vftable[];
extern const void* const hclShadowBufferDefinition_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x50];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclShadowBufferDefinition()
{
    ConstraintSet object;
    object.vftable = hclBufferDefinition_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(object.name, 0);
    return hclShadowBufferDefinition_vftable;
}
}   // namespace ns_getVtablehclShadowBufferDefinition

// @f4 0x141dffdf0
namespace ns_hclShadowBufferDefinition_ctor_hkFinishLoadedObjectFlag {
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
extern void* hclBufferDefinition_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);
extern void* hclShadowBufferDefinition_vftable[];

Object* hclShadowBufferDefinition_ctor_hkFinishLoadedObjectFlag(Object* apThis)
{
	apThis->pVtable = hclBufferDefinition_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->k10);
	apThis->pVtable = hclShadowBufferDefinition_vftable;
	return apThis;
}
}   // namespace ns_hclShadowBufferDefinition_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dffe20
namespace ns_hclShadowBufferDefinition_dtor {
// vftable of hkBaseObject.  src: RTTI
extern const void* const hkBaseObject_vftable[];

// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A Havok object with a member at +0x10 and an hkArray<hkUint16> at +0x48.
struct HavokObject {
    const void* const* vftable;  // 00
    char pad08[8];
    char member[0x38];           // 10
    uint16_t* indices;           // 48
    int32_t indexCount;          // 50
    int32_t indexCapacity;       // 54

    void hclShadowBufferDefinition_dtor();
};
// Destructor of the member at +0x10.
void hkStringPtr_dtor(void* member);

// Destructor: free the index array, destroy the member, then become an hkBaseObject.
void HavokObject::hclShadowBufferDefinition_dtor()
{
    indexCount = 0;
    if (indexCapacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(indices, (indexCapacity & 0x3fffffff) * static_cast<int32_t>(sizeof(uint16_t)));
    }
    indices = NULL;
    indexCapacity = static_cast<int32_t>(0x80000000);
    hkStringPtr_dtor(member);
    vftable = hkBaseObject_vftable;
}
}   // namespace ns_hclShadowBufferDefinition_dtor

// @f4 0x141dffe90
namespace ns_hclShadowBufferDefinition_operator_delete {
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
void hclShadowBufferDefinition_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclShadowBufferDefinition_operator_delete

// @f4 0x141dffee0
namespace ns_hclShadowBufferDefinition_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct Callback{virtual void v0();virtual void v1();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;Callback* callback;};extern void* hkBaseObject_vftable[];struct Member{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void hkStringPtr_dtor();};struct Owner{void* vtable;unsigned short field08,size;unsigned field0c;Member member;ArrayStorage array;void* field58;Owner* hclShadowBufferDefinition_scalar_deleting_dtor(unsigned);};Owner* Owner::hclShadowBufferDefinition_scalar_deleting_dtor(unsigned flags){array.release(2);member.hkStringPtr_dtor();vtable=hkBaseObject_vftable;if(flags&1){unsigned bytes=size==0xffff?0x60:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclShadowBufferDefinition_scalar_deleting_dtor

// @f4 0x142b0daa0
namespace ns_init_hclShadowBufferDefinitionClass {
extern unsigned char hclShadowBufferDefinitionClass_Members[];
extern unsigned char hclBufferDefinitionClass[];
extern unsigned char hclShadowBufferDefinitionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclShadowBufferDefinitionClass()
{
    hkClass_ctor(hclShadowBufferDefinitionClass, "hclShadowBufferDefinition", hclBufferDefinitionClass, 96, 0, 0, 0, 0, hclShadowBufferDefinitionClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclShadowBufferDefinitionClass

// @f4 0x142b0db10
namespace ns_init_hclShadowBufferDefinitionTypeInfo {
typedef void (*Callback)();

extern const char* hclShadowBufferDefinitionTypeInfo;
extern const char* hclShadowBufferDefinitionTypeInfo_m_scopedName;
extern Callback hclShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction;
extern char* hclShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclShadowBufferDefinitionTypeInfo_m_vtable;
extern uint64_t hclShadowBufferDefinitionTypeInfo_m_size;

extern char cleanupLoadedObjecthclShadowBufferDefinition;
void* getVtablehclShadowBufferDefinition();
void finishLoadedObjecthclShadowBufferDefinition();

// Registers a type descriptor: names, callback, data pointer, parent and size.
void init_hclShadowBufferDefinitionTypeInfo() {
    void* parent = getVtablehclShadowBufferDefinition();
    hclShadowBufferDefinitionTypeInfo = "hclShadowBufferDefinition";
    hclShadowBufferDefinitionTypeInfo_m_scopedName = "!hclShadowBufferDefinition";
    hclShadowBufferDefinitionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclShadowBufferDefinition;
    hclShadowBufferDefinitionTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthclShadowBufferDefinition;
    hclShadowBufferDefinitionTypeInfo_m_vtable = parent;
    hclShadowBufferDefinitionTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hclShadowBufferDefinitionTypeInfo
