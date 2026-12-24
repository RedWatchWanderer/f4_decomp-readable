// Functions of gamebryo/corelibs/nimain/BSSegmentedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bc5080
namespace ns_BSSegmentedTriShape_CopyMembers {
struct Arg1;

struct Member150_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x150];
	Member150_Arg1 k150;
};

void NiTriShape_CopyMembers();
void BSGeometrySegmentData_CopyMembers(void*, void*, unsigned __int64);

void BSSegmentedTriShape_CopyMembers(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	NiTriShape_CopyMembers();
	BSGeometrySegmentData_CopyMembers(&apArg1->k150, &apArg1->k150, auiArg2);
}
}   // namespace ns_BSSegmentedTriShape_CopyMembers

// @f4 0x141bc50c0
namespace ns_BSSegmentedTriShape_LoadBinary {
extern "C" void NiTriShape_LoadBinary(void* self);

struct VTable {
    uint64_t unk_field_1[27];
    void* slot_d8;
};

struct Object {
    uint64_t unk_field_2[42];
    VTable* vtable;
};

extern "C" void BSSegmentedTriShape_LoadBinary(Object* self, void* arg)
{
    NiTriShape_LoadBinary(self);
    VTable* vt = self->vtable;
    void* fn = vt->slot_d8;
    reinterpret_cast<void (*)(void*, void*)>(fn)(reinterpret_cast<uint8_t*>(self) + 0x150, arg);
}
}   // namespace ns_BSSegmentedTriShape_LoadBinary

// @f4 0x141bc5100
namespace ns_BSSegmentedTriShape_LinkObject {
void NiTriShape_LinkObject();

void BSSegmentedTriShape_LinkObject(void)
{
    NiTriShape_LinkObject();
    return;
}
}   // namespace ns_BSSegmentedTriShape_LinkObject

// @f4 0x141bc5110
namespace ns_BSSegmentedTriShape_RegisterStreamables {
void NiTriShape_RegisterStreamables();

void BSSegmentedTriShape_RegisterStreamables(void)
{
    NiTriShape_RegisterStreamables();
    return;
}
}   // namespace ns_BSSegmentedTriShape_RegisterStreamables

// @f4 0x141bc5120
namespace ns_BSSegmentedTriShape_SaveBinary {
extern "C" void NiTriShape_SaveBinary(void* self);

struct Cls {
    uint8_t unk00[0x150];
    void* vtable;
};

extern "C" void BSSegmentedTriShape_SaveBinary(Cls* self, void* arg)
{
    NiTriShape_SaveBinary(self);
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x150);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vtbl[0x1e]);
    fn(reinterpret_cast<uint8_t*>(self) + 0x150, arg);
}
}   // namespace ns_BSSegmentedTriShape_SaveBinary

// @f4 0x141bc5160
namespace ns_BSSegmentedTriShape_IsEqual {
void NiTriShape_IsEqual();

void BSSegmentedTriShape_IsEqual(void)
{
    NiTriShape_IsEqual();
    return;
}
}   // namespace ns_BSSegmentedTriShape_IsEqual

// @f4 0x141bc5170
namespace ns_BSSegmentedTriShape_CreateObject {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// base class: ctor at 0x141bca4a0
class BSTriShape_NiTriShape_ctor
{
public:
    BSTriShape_NiTriShape_ctor() throw();
    virtual ~BSTriShape_NiTriShape_ctor() throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }

    char data08[0x150 - 0x8];
};

// segment data member: ctor at 0x141b9c4b0
struct Segments_BSGeometrySegmentData_ctor
{
    Segments_BSGeometrySegmentData_ctor() throw();

    char data[0x40];
};

// src: RTTI
class BSSegmentedTriShape : public BSTriShape_NiTriShape_ctor
{
public:
    virtual ~BSSegmentedTriShape() throw();

    Segments_BSGeometrySegmentData_ctor segments;    // 0x150
};

BSSegmentedTriShape* BSSegmentedTriShape_CreateObject()
{
    ScopedMemoryContext context(0x3b);
    return new BSSegmentedTriShape;
}
}   // namespace ns_BSSegmentedTriShape_CreateObject

// @f4 0x141bc52e0
namespace ns_BSSegmentedTriShape_dtor {
struct Member150
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x148];
	Member150 k150;
};
extern void* BSSegmentedTriShape_vftable[];
void BSGeometrySegmentData_dtor(void* apThis);
void NiTriShape_dtor(Object* apThis);

void BSSegmentedTriShape_dtor(Object* apThis)
{
	apThis->pVtable = BSSegmentedTriShape_vftable;
	BSGeometrySegmentData_dtor(&apThis->k150);
	NiTriShape_dtor(apThis);
}
}   // namespace ns_BSSegmentedTriShape_dtor

// @f4 0x141bc5390
namespace ns_BSSegmentedTriShape_ctor {
struct Member150
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x148];
	Member150 k150;
};
void NiTriShape_ctor(Object* apThis);
extern void* BSSegmentedTriShape_vftable[];
void BSGeometrySegmentData_ctor(void* apThis);

Object* BSSegmentedTriShape_ctor(Object* apThis)
{
	NiTriShape_ctor(apThis);
	apThis->pVtable = BSSegmentedTriShape_vftable;
	BSGeometrySegmentData_ctor(&apThis->k150);
	return apThis;
}
}   // namespace ns_BSSegmentedTriShape_ctor

// @f4 0x141bc5400
namespace ns_BSSegmentedTriShape_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x148];
    unsigned char m150; // +0x150
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSSegmentedTriShape_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometrySegmentData_dtor(void*, int);
void* NiTriShape_dtor(void*);

void* BSSegmentedTriShape_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSSegmentedTriShape_vftable;
    BSGeometrySegmentData_dtor(&apArg1->m150, apArg2);
    NiTriShape_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSSegmentedTriShape_scalar_deleting_dtor

// @f4 0x141bc5480
namespace ns_NiGeometry_AttachProperty {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x120.  src: reasoned name
struct Holder {
    char unknown000[0x120];
    RefObject* object;

    void NiGeometry_AttachProperty(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::NiGeometry_AttachProperty(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_NiGeometry_AttachProperty

// @f4 0x141bc54c0
namespace ns_BSSegmentedTriShape_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSSegmentedTriShape_ms_RTTI;

class BSSegmentedTriShape {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSSegmentedTriShape::GetRTTI() const
{
    return &BSSegmentedTriShape_ms_RTTI;
}
}   // namespace ns_BSSegmentedTriShape_GetRTTI

// @f4 0x141bc54d0
namespace ns_BSSegmentedTriShape_GetSegmentData {
struct Obj { char m_pad[1]; };
Obj* BSSegmentedTriShape_GetSegmentData(Obj* self) { return (Obj*)((char*)self + 0x150); }
}   // namespace ns_BSSegmentedTriShape_GetSegmentData

// @f4 0x141bc54e0
namespace ns_NiGeometry_IsMultiIndexTriShape {
class BSSegmentedTriShape;

int NiGeometry_IsMultiIndexTriShape(const BSSegmentedTriShape*)
{
    return 0;
}
}   // namespace ns_NiGeometry_IsMultiIndexTriShape

// @f4 0x141bc54f0
namespace ns_NiGeometry_IsNiGeometry {
class BSSegmentedTriShape;

BSSegmentedTriShape* NiGeometry_IsNiGeometry(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace ns_NiGeometry_IsNiGeometry

// @f4 0x141bc5500
namespace ns_NiTriBasedGeom_IsNiTriBasedGeom {
class BSSegmentedTriShape;

BSSegmentedTriShape* NiTriBasedGeom_IsNiTriBasedGeom(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace ns_NiTriBasedGeom_IsNiTriBasedGeom

// @f4 0x141bc5510
namespace ns_NiTriShape_IsNiTriShape {
class BSSegmentedTriShape;

BSSegmentedTriShape* NiTriShape_IsNiTriShape(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace ns_NiTriShape_IsNiTriShape

// @f4 0x141bc5520
namespace ns_BSSegmentedTriShape_IsSegmentedTriShape {
class BSSegmentedTriShape;

BSSegmentedTriShape* BSSegmentedTriShape_IsSegmentedTriShape(BSSegmentedTriShape* self)
{
    return self;
}
}   // namespace ns_BSSegmentedTriShape_IsSegmentedTriShape

// @f4 0x142aef680
namespace ns_init_BSSegmentedTriShape_ms_RTTI {
struct NiRTTI;

extern NiRTTI BSSegmentedTriShape_ms_RTTI;
extern const NiRTTI NiTriShape_ms_RTTI;
NiRTTI* NiRTTI_ctor(NiRTTI* type, const char* name, const NiRTTI* baseType);

NiRTTI* init_BSSegmentedTriShape_ms_RTTI()
{
    return NiRTTI_ctor(&BSSegmentedTriShape_ms_RTTI, "BSSegmentedTriShape", &NiTriShape_ms_RTTI);
}
}   // namespace ns_init_BSSegmentedTriShape_ms_RTTI
