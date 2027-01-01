// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <atomic>
#include "shared/ConstructedObject.h"
#include "shared/Less.h"
#include "shared/Member10_Object.h"
#include "shared/Member28_Object.h"
#include "shared/Member8_Object.h"
#include "shared/Pointer.h"
#include "shared/TableType.h"
#include "shared/TargetStruct.h"
#include "shared/AllocInfo.h"
#include "shared/RefCounted.h"
#include "shared/ASStringNode.h"
#include "shared/RefPtr.h"
#include "types/Scaleform_GFx_AS3_InstanceTraits_Traits.h"
#include "types/Scaleform_Render_MeshProvider.h"
#include "types/Scaleform_Render_ContextImpl_EntryData.h"
#include "layout/AS3_Instances_fl_Namespace.h"
#include "layout/AS3_SlotInfo.h"
#include "layout/AS3_Value.h"
#include "layout/AS3_ValueStack.h"
#include "layout/ASStringNode.h"
#include "layout/Abc_ClassTable.h"
#include "layout/Abc_MbiInd.h"
#include "layout/Abc_MetadataTable.h"
#include "layout/Abc_MethodBodyTable.h"
#include "layout/Abc_MethodTable.h"
#include "layout/Abc_ScriptTable.h"
#include "layout/Abc_TraitTable.h"
#include "layout/ArrayData_ClassInfo.h"
#include "layout/ArrayData_MetadataInfo.h"
#include "layout/ArrayData_MethodBodyInfo.h"
#include "layout/ArrayData_MethodInfo_AllocatorLH_POD_MethodInfo.h"
#include "layout/ArrayData_ScriptInfo.h"
#include "layout/ArrayData_TraitInfo.h"
#include "layout/ArrayDefaultPolicy.h"
#include "layout/ArrayLH_POD_ClassInfo.h"
#include "layout/ArrayLH_POD_MetadataInfo.h"
#include "layout/ArrayLH_POD_MethodBodyInfo.h"
#include "layout/ArrayLH_POD_MethodInfo.h"
#include "layout/ArrayLH_POD_ScriptInfo.h"
#include "layout/ArrayLH_POD_TraitInfo.h"
#include "layout/AutoPtr_ArrayLH_WeakPtr_DisplayObject.h"
#include "layout/HashNode_int.h"
#include "layout/InstanceTraits_Traits.h"
#include "layout/KeyModifiers.h"
#include "layout/Ptr_ASStringNode.h"
#include "layout/Ptr_MovieDefImpl.h"
#include "layout/Ptr_WeakPtrProxy.h"
#include "layout/SlotContainerType_Pair.h"
#include "layout/Slots_Pair.h"
#include "layout/String.h"
#include "layout/WeakPtr_DisplayObject.h"
#include "shared/Scaleform_GFx_AS3_ThunkFunc.h"

namespace Scaleform { namespace GFx { class ASString; } }
namespace Scaleform { namespace GFx { namespace AS3 { struct ClassInfo; } } }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; } } }
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class Multiname; } } } }

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc { class MbiInd; } } } }
namespace Scaleform { namespace GFx { namespace AS3 { class CallFrame; } } }

// @f4 0x142050370  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace Scaleform { namespace GFx { namespace AS3 { template struct ThunkFunc0<Class, 1358, Value>; }}}

// @f4 0x142050390  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Func {
extern int Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method)(long long, unsigned int*);

struct VM {
    unsigned char field_00[0xa8];
    unsigned char HandleException;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct VU {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Value {
    unsigned int Flags;
    unsigned int field_04;
    long long Bonus;
    VU value;
};

struct Scaleform_GFx_AS3_UnboxArgV0_long {
    VM* Vm;
    Value* Result;
    unsigned int r;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Func(void* unused, VM* vm, Source* obj, Value* record, unsigned int,
    const Scaleform::GFx::AS3::Value*)
{
    Scaleform_GFx_AS3_UnboxArgV0_long args;
    args.Vm = vm;
    args.Result = record;
    args.r = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method_at_8) + obj->offset, &args.r);
    if (args.Vm->HandleException == 0) {
        Value* target = args.Result;
        unsigned int code = args.r;
        unsigned int flags = target->Flags;
        target->Flags = (flags & 0xffffffe2) | 2;
        VU result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Func

// @f4 0x1420504c0  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328 {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor(const Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328::Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor(const Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor

// @f4 0x142050500  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_AmpStats {
    Object* pObject;

    Scaleform_Ptr_Scaleform_AmpStats* Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All(const Scaleform_Ptr_Scaleform_AmpStats& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_AmpStats* Scaleform_Ptr_Scaleform_AmpStats::Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All(const Scaleform_Ptr_Scaleform_AmpStats& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All

// @f4 0x142050550  Scaleform/gfx/as3/as3_value.h:399
namespace ns_Scaleform_GFx_AS3_Value_ctor_PickType {
// src: PC_PDB_2019 0x142050550
namespace Scaleform { namespace GFx { namespace AS3 {
struct Array550;
struct SPtr550 { Array550*  pObject; };
struct Value550 {
 volatile uint32_t Flags;
 uint8_t pad04[4];
 volatile uint64_t Bonus;
 uint64_t value0;
 volatile uint64_t value1;
 Value550(SPtr550& v, uint32_t pickType);
};
struct Uninitialized550 { uint64_t a; volatile uint64_t x; Uninitialized550() {} };
Value550::Value550(SPtr550& v, uint32_t pickType) {
 Uninitialized550 u;
 Flags = 0; Bonus = 0;
 uint32_t f=Flags; uint64_t p=(uint64_t)v.pObject; Flags=(f&0xffffffec)|0xc; value0=p; value1=u.x;
 v.pObject = nullptr;
}
} } }
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_PickType

// @f4 0x142050590  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_Array_Pickable {
// src: PC_PDB_2019 0x142050590

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value590
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    volatile uint64_t Bonus;   // 0x08
    volatile uint64_t value[2];// 0x10

    Value590(uint64_t v);
};

struct Uninitialized590
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized590() {}
};

Value590::Value590(uint64_t v)
{
    Uninitialized590 u;
    Flags = 0;
    Bonus = 0;
    uint64_t saved = u.x;
    Flags &= 0xffffffec;
    Flags |= 0xc;
    value[0] = v;
    value[1] = saved;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Array_Pickable

// @f4 0x1420505c0  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_Catch {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Value
{
    unsigned int Flags;  // 0x00
    char pad004[0x04];
    void* Bonus;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Value* Scaleform_GFx_AS3_Value_ctor_Catch(Value* self, void* v)
{
    Pair pair;
    memset(&self->Flags, 0, sizeof(self->Flags));
    memset(&self->Bonus, 0, sizeof(self->Bonus));
    void* local = pair.m_pB;
    self->Flags &= 0xFFFFFFEC;
    self->Flags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = v;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Catch

// @f4 0x1420505f0  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_CheckTypeTF {
struct Value
{
	unsigned long Flags;
	char pad04[0x4];
	unsigned __int64 Bonus;
};
void Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction(Value* apThis);

Value* Scaleform_GFx_AS3_Value_ctor_CheckTypeTF(Value* apThis)
{
	apThis->Flags = 0;
	apThis->Bonus = 0;
	Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_CheckTypeTF

// @f4 0x142050630  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_Function {
struct Value
{
	unsigned long Flags;
	char pad04[0x4];
	unsigned __int64 Bonus;
};
void Scaleform_GFx_AS3_Value_PickUnsafe_Function(Value* apThis);

Value* Scaleform_GFx_AS3_Value_ctor_Function(Value* apThis)
{
	apThis->Flags = 0;
	apThis->Bonus = 0;
	Scaleform_GFx_AS3_Value_PickUnsafe_Function(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Function

// @f4 0x142050650  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_GlobalObjectCPP {
// src: PC_PDB_2019 0x142050650

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct GlobalObjectCPP650;
struct SPtr650 { GlobalObjectCPP650* volatile pObject; };
struct GASObj650 { uint8_t pad[0x20]; volatile uint32_t refCount; };

struct Value650
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    volatile uint64_t Bonus;   // 0x08
    volatile uint64_t value0;  // 0x10
    volatile uint64_t value1;  // 0x18

    Value650(SPtr650& v);
};

struct Uninitialized650
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized650() {}
};

Value650::Value650(SPtr650& v)
{
    Uninitialized650 u;
    Flags = 0;
    Bonus = 0;
    uint64_t p = (uint64_t)v.pObject;
    uint32_t f = Flags;
    value0 = p;
    Flags = (f & 0xffffffec) | 0xc;
    uint64_t saved = u.x;
    value1 = saved;
    if (p)
    {
        GASObj650* o = (GASObj650*)p;
        uint32_t r = o->refCount;
        ++r;
        r &= 0x8fbfffff;
        o->refCount = r;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_GlobalObjectCPP

// @f4 0x1420506a0  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_Instance {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Value
{
    unsigned int Flags;  // 0x00
    char pad004[0x04];
    void* Bonus;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Value* Scaleform_GFx_AS3_Value_ctor_Instance(Value* self, void* v)
{
    Pair pair;
    memset(&self->Flags, 0, sizeof(self->Flags));
    memset(&self->Bonus, 0, sizeof(self->Bonus));
    void* local = pair.m_pB;
    self->Flags &= 0xFFFFFFEC;
    self->Flags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = v;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Instance

// @f4 0x142050710  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor(const Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC::Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor(const Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor

// @f4 0x142050760  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_Object_Pickable {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Value
{
    unsigned int Flags;  // 0x00
    char pad004[0x04];
    void* Bonus;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Value* Scaleform_GFx_AS3_Value_ctor_Object_Pickable(Value* self, void* v)
{
    Pair pair;
    memset(&self->Flags, 0, sizeof(self->Flags));
    memset(&self->Bonus, 0, sizeof(self->Bonus));
    void* local = pair.m_pB;
    self->Flags &= 0xFFFFFFEC;
    self->Flags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = v;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Object_Pickable

// @f4 0x1420507b0  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_UserDefinedFunction {
extern "C" {
    void Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase(void* param);
}

struct TargetObject {
    uint32_t field_0;
    uint64_t field_8;
};

void* Scaleform_GFx_AS3_Value_ctor_UserDefinedFunction(void* self) {
    TargetObject* obj = (TargetObject*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_UserDefinedFunction

// @f4 0x142050810  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLElement_Pickable {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Value
{
    unsigned int Flags;  // 0x00
    char pad004[0x04];
    void* Bonus;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Value* Scaleform_GFx_AS3_Value_ctor_XMLElement_Pickable(Value* self, void* v)
{
    Pair pair;
    memset(&self->Flags, 0, sizeof(self->Flags));
    memset(&self->Bonus, 0, sizeof(self->Bonus));
    void* local = pair.m_pB;
    self->Flags &= 0xFFFFFFEC;
    self->Flags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = v;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLElement_Pickable

// @f4 0x142050850  Scaleform/kernel/SF_RefCount.h:438
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);


extern "C" RefCounted* Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3(RefCounted** self, RefCounted** other)
{
    RefCounted* incoming = *other;
    if (incoming != nullptr) {
        ++incoming->refCount;
    }
    RefCounted* current = *self;
    if (current != nullptr) {
        Scaleform_RefCountNTSImpl_Release(current);
    }
    *self = *other;
    return reinterpret_cast<RefCounted*>(self);
}

// @f4 0x142050890  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_Object(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x1420508b0  Scaleform/kernel/SF_RefCount.h:438
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Sprite {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Sprite(Holder* destination, Holder* src)
{
    RefCounted* replacement = src->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Sprite

// @f4 0x1420508f0  Scaleform/gfx/GFx_ASString.h:869
namespace ns_Scaleform_GFx_ASString_operator_assign_String {
struct StrData {
    uint64_t sizeFlags;
    uint32_t refCount;
    char chars[1];
};

struct ASStringNode {
    void* pData;
    void* pManager;
    uint32_t pad10;
    uint32_t pad14;
    int RefCount;
};

struct Scaleform_GFx_ASString {
    ASStringNode* pNode;
};

ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(void* allocator, const char* data, uint64_t length);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* rep);
static const char* CharsOf(const uint64_t* s)
{
    return ((StrData*)(*s & 0xfffffffffffffffcULL))->chars;
}

static uint64_t SizeOf(const char* chars)
{
    return ((const StrData*)(chars - offsetof(StrData, chars)))->sizeFlags & 0x7fffffffffffffffULL;
}

void Scaleform_GFx_ASString_operator_assign_String(Scaleform_GFx_ASString* self, uint64_t* str)
{
    const char* chars = CharsOf(str);
    uint64_t len = SizeOf(chars);
    void* alloc = self->pNode->pManager;
    ASStringNode* n = Scaleform_GFx_ASStringManager_CreateStringNode_char_uint64_2(alloc, chars, len);
    ++n->RefCount;
    ASStringNode* old = self->pNode;
    if (--old->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    self->pNode = n;
}
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_String

// @f4 0x142050960  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Class(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Classes(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Class(apThis);
	return apThis;
}

// @f4 0x142050980  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_XMLList(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}

// @f4 0x1420513d0  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_ClassTraits {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

struct Scaleform_GFx_AS3_Instances_fl_Namespace
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x8];
    Node* Uri;
};

struct Scaleform_GFx_AS3_MultinameHash_Key
{
    Node* Name;
    Scaleform_GFx_AS3_Instances_fl_Namespace* pNs;
};

struct Scaleform_HashNode_NodeRef
{
    Scaleform_GFx_AS3_MultinameHash_Key* pFirst;
};

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(void* object, void* source, Scaleform_HashNode_NodeRef* context, uint64_t hash);

void Scaleform_HashSetBase_Add_ClassTraits(void* object, void* pmemAddr, Scaleform_HashNode_NodeRef* key)
{
    Scaleform_GFx_AS3_MultinameHash_Key* entry = key->pFirst;
    Scaleform_GFx_AS3_Instances_fl_Namespace* data = entry->pNs;
    Node* firstNode = data->Uri;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(data->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((firstNode->HashFlags & 0xffffffu) << 2);
    Node* secondNode = entry->Name;
    hash ^= (uint64_t)(secondNode->HashFlags & 0xffffffu);
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(object, pmemAddr, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Add_ClassTraits

// @f4 0x142051470  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_MultinameHash_Key {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

struct Scaleform_GFx_AS3_Instances_fl_Namespace
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x8];
    Node* Uri;
};

struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key
{
    Node* Name;
    Scaleform_GFx_AS3_Instances_fl_Namespace* pNs;
};

struct Scaleform_HashNode_NodeRef
{
    Scaleform_GFx_AS3_MultinameHash_bool_2_Key* pFirst;
};

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(void* object, void* source, Scaleform_HashNode_NodeRef* context, uint64_t hash);

void Scaleform_HashSetBase_Add_MultinameHash_bool(void* object, void* pmemAddr, Scaleform_HashNode_NodeRef* key)
{
    Scaleform_GFx_AS3_MultinameHash_bool_2_Key* entry = key->pFirst;
    Scaleform_GFx_AS3_Instances_fl_Namespace* data = entry->pNs;
    Node* firstNode = data->Uri;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(data->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((firstNode->HashFlags & 0xffffffu) << 2);
    Node* secondNode = entry->Name;
    hash ^= (uint64_t)(secondNode->HashFlags & 0xffffffu);
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(object, pmemAddr, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Add_MultinameHash_Key

// @f4 0x1420518a0  Scaleform/gfx/as3/as3_value.h:615
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_GlobalObjectCPP {
// src: PC_PDB_2019 0x1420518a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct GlobalObjectCPP518;
struct SPtr518 { GlobalObjectCPP518* volatile pObject; };
struct GASObj518 { uint8_t pad[0x20]; volatile uint32_t refCount; };

struct Value518
{
    volatile uint32_t Flags;   // 0x00
    uint8_t pad04[4];
    uint64_t Bonus;            // 0x08
    volatile uint64_t value0;  // 0x10
    volatile uint64_t value1;  // 0x18

    void AssignUnsafe(SPtr518& v);
};

struct Uninitialized518
{
    uint64_t a;
    volatile uint64_t x;
    Uninitialized518() {}
};

void Value518::AssignUnsafe(SPtr518& v)
{
    Uninitialized518 u;
    uint64_t p = (uint64_t)v.pObject;
    uint32_t f = Flags;
    value0 = p;
    Flags = (f & 0xffffffec) | 0xc;
    uint64_t saved = u.x;
    value1 = saved;
    if (p)
    {
        GASObj518* o = (GASObj518*)p;
        uint32_t r = o->refCount;
        ++r;
        r &= 0x8fbfffff;
        o->refCount = r;
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_GlobalObjectCPP

// @f4 0x142051a90  Scaleform/kernel/sf_allocator.h:67
namespace ns_Scaleform_Construct_Scaleform_Render_TreeShape_NodeData {
extern "C" void* Scaleform_Render_TreeShape_NodeData_vftable[];
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(void* self, int mode);
struct NodeData { void* vtable; unsigned char pad08[0x88]; void* field90; unsigned int field98; };
NodeData* Scaleform_Construct_Scaleform_Render_TreeShape_NodeData(NodeData* p)
{
    NodeData* result = NULL;
    if (p != NULL) {
        Scaleform_Render_TreeNode_NodeData_ctor_EntryData(p, Scaleform::Render::ContextImpl::EntryData::ET_Shape);
        void*& vtable = p->vtable;
        vtable = Scaleform_Render_TreeShape_NodeData_vftable;
        p->field90 = NULL;
        p->field98 = 0;
        result = p;
    }
    return result;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_TreeShape_NodeData

// @f4 0x142051ba0  Scaleform/kernel/sf_allocator.h:80
namespace ns_Scaleform_ConstructAlt_TreeShape_NodeData {
// A reference-counted subobject of the payload.  src: reasoned name
struct MeshProvider_RCImpl
{
    virtual void Unknown0();  // +0x00
    virtual void AddRef();    // +0x08
};

// The payload reached through the source's pointer.  src: reasoned name
struct Payload
{
    unsigned char unknown00[0x10];
    MeshProvider_RCImpl object;  // +0x10
};

// The object being copy-constructed and the object copied from.  src: reasoned name
namespace Scaleform {
namespace Render {
struct TreeShape {
struct NodeData
{
    void* vtable;              // +0x00
    unsigned char unknown08[0x88];
    Payload* payload;          // +0x90
    uint32_t count;            // +0x98
};
};
}
}

extern "C" unsigned char Scaleform_Render_TreeShape_NodeData_vftable[];  // src: RTTI - vtable
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(Scaleform::Render::TreeShape::NodeData* self, const Scaleform::Render::TreeShape::NodeData* other);

// Copy-constructs a Self into the supplied storage.  src: reasoned name
Scaleform::Render::TreeShape::NodeData* Self_Copy(Scaleform::Render::TreeShape::NodeData* p, const Scaleform::Render::TreeShape::NodeData* source)
{
    if (p)
    {
        Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(p, source);
        p->vtable = Scaleform_Render_TreeShape_NodeData_vftable;
        if (source->payload)
            source->payload->object.AddRef();
        p->payload = source->payload;
        p->count = source->count;
        return p;
    }
    return 0;
}
}   // namespace ns_Scaleform_ConstructAlt_TreeShape_NodeData

// @f4 0x142051c10  Scaleform/gfx/as3/as3_vm.h:2400
void Scaleform_GFx_AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_fl_display(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}

// @f4 0x142051c70  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_long {
struct VU
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
};

struct Value
{
    uint32_t unknown000 : 5;
    uint8_t unknown004[0x0c];
    VU value;
};

void Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_long(Value* to, const uint32_t& from)
{
    uint32_t copy = from;
    to->unknown000 = 2;
    VU data;
    data.unknown000 = copy;
    to->value = data;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_long

// @f4 0x142051ca0  Scaleform/gfx/as3/as3_marshalling.h:1201
struct Scaleform_GFx_AS3_ConvertUnsafe_ASStringNode;

// Target pointer plus an extra word, copied as one unit.
struct Scaleform_GFx_AS3_ConvertUnsafe_ASStringRef {
    Scaleform_GFx_AS3_ConvertUnsafe_ASStringNode* target;
    uint64_t value;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct Value {
    uint32_t Flags;
    uint32_t pad04;
    uint64_t pad08;
    Scaleform_GFx_AS3_ConvertUnsafe_ASStringRef value;
};
}
}
}

struct Scaleform_GFx_AS3_ConvertUnsafe_ASStringNode {
    uint64_t pad00;
    Scaleform_GFx_AS3_ConvertUnsafe_ASStringNode* owner;
    uint64_t pad10;
    int32_t useCount;
};

void Scaleform_GFx_AS3_ConvertUnsafe_ASString(Scaleform::GFx::AS3::Value* out, Scaleform_GFx_AS3_ConvertUnsafe_ASStringNode** pp)
{
    Scaleform_GFx_AS3_ConvertUnsafe_ASStringRef ref;
    if (reinterpret_cast<char*>(*pp) == reinterpret_cast<char*>((*pp)->owner) + 0x68) {
        out->Flags = (out->Flags & ~0x13u) | 0xcu;
        ref.target = 0;
        out->value = ref;
    } else {
        out->Flags = (out->Flags & ~0x15u) | 0xau;
        ref.target = *pp;
        out->value = ref;
        out->value.target->useCount++;
    }
}

// @f4 0x142051d00  Scaleform/render/Render_Context.h:744
namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeShape {
extern "C" {
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(void* object, uint32_t mode);
void* Scaleform_Render_ContextImpl_Context_createEntryHelper(void* owner, void* object);
extern char Scaleform_Render_TreeShape_NodeData_vftable;
}

// Source of per-object storage; the allocation entry is virtual slot 10.
struct MemoryHeap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void* allocate(uint32_t size, uint32_t alignment) = 0;
};

struct Scaleform_Render_ContextImpl_Context {
    MemoryHeap* pHeap;
};

struct Item {
    void* vtable;
    __declspec(align(0x80)) void* anchor;
    void* tailField88;
    void* trailingLink;
    uint32_t trailingCount;
};

// Creates one item from the owner's storage provider and registers it.
void* Scaleform_Render_ContextImpl_Context_CreateEntry_TreeShape(Scaleform_Render_ContextImpl_Context* owner) {
    MemoryHeap* storage = owner->pHeap;
    Item* item = static_cast<Item*>(storage->allocate(0xa0, 0));
    if (item) {
        Scaleform_Render_TreeNode_NodeData_ctor_EntryData(item, Scaleform::Render::ContextImpl::EntryData::ET_Shape);
        item->vtable = &Scaleform_Render_TreeShape_NodeData_vftable;
        item->trailingLink = nullptr;
        item->trailingCount = 0;
    }
    return Scaleform_Render_ContextImpl_Context_createEntryHelper(owner, item);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeShape

// @f4 0x142051de0  Scaleform/gfx/as3/as3_slot.cpp:700
namespace ns_Scaleform_GFx_AS3_Destruct_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x142051de0

struct Manager { void** vtable; };
extern Manager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Scaleform {
struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void*);
};
}

class Value
{
public:
    int32_t Flags;       // 0x00
    void* Bonus;         // 0x08
    uint64_t value[2];   // 0x10, 0x18
};

template <class T> void Destruct(char* addr);

template <> void Destruct<Value>(char* addr)
{
    Value* v = (Value*)addr;
    int32_t flags = v->Flags;
    int32_t type = flags & 0x1f;
    if (type <= 9)
        return;
    if (((uint8_t)((uint32_t)flags >> 9) & 1) != 0)
    {
        void* p = v->Bonus;
        if (--*(uint32_t*)p == 0)
        {
            Manager* mgr = Scaleform_Memory_pGlobalHeap;
            reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(p);
        }
        v->Bonus = 0;
        v->Flags &= 0xfffffde0;
        v->value[0] = 0;
        v->value[1] = 0;
    }
    else
    {
        Scaleform_GFx_AS3_Value_ReleaseInternal(v);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Destruct_Scaleform_GFx_AS3_Value

// @f4 0x142051e40  Scaleform/kernel/sf_allocator.h:112
namespace ns_Scaleform_Destruct_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x142051e40

struct Manager { void** vtable; };
extern Manager* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    int32_t Flags;       // 0x00
    void* Bonus;         // 0x08
    uint64_t value[2];   // 0x10, 0x18
};

}}}

namespace Scaleform {

template <class T> void Destruct(GFx::AS3::Value* pobj);

namespace Scaleform {
struct MemoryHeap {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void*);
};
}

template <> void Destruct<GFx::AS3::Value>(GFx::AS3::Value* pobj)
{
    GFx::AS3::Value* v = pobj;
    int32_t flags = v->Flags;
    int32_t type = flags & 0x1f;
    if (type <= 9)
        return;
    if (((uint8_t)((uint32_t)flags >> 9) & 1) != 0)
    {
        void* p = v->Bonus;
        if (--*(uint32_t*)p == 0)
        {
            Manager* mgr = Scaleform_Memory_pGlobalHeap;
            reinterpret_cast<Scaleform::MemoryHeap*>(mgr)->Free(p);
        }
        v->Bonus = 0;
        v->Flags &= 0xfffffde0;
        v->value[0] = 0;
        v->value[1] = 0;
    }
    else
    {
        Scaleform_GFx_AS3_Value_ReleaseInternal(v);
    }
}

}
}   // namespace ns_Scaleform_Destruct_Scaleform_GFx_AS3_Value

// @f4 0x142051ea0  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_int64 {
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_int64(void* self, void* key, uint64_t hash);

struct Cls {
    void* unk00;
    uint64_t unk08;
};

struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    int64_t Index;
};

extern "C" Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_FindAlt_int64(Cls* self, Scaleform_HashSetBase_Iterator* result, void** key)
{
    void* node = self->unk00;
    if (node != nullptr) {
        uint64_t hash = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*key) + 0x1c)) & *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8);
        int64_t idx = Scaleform_HashSetBase_findIndexCore_int64(self, key, hash);
        if (idx >= 0) {
            result->Index = idx;
            result->pHash = self;
            return result;
        }
    }
    result->pHash = nullptr;
    result->Index = 0;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_int64

// @f4 0x142051f10  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_ulong {
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_ulong(void* self, void* key, uint64_t hash);

struct Cls {
    void* unk00;
    uint64_t unk08;
};

struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    int64_t Index;
};

extern "C" Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_FindAlt_ulong(Cls* self, Scaleform_HashSetBase_Iterator* result, layout::Ptr_ASStringNode* key)
{
    void* node = self->unk00;
    if (node != nullptr) {
        uint64_t hash = static_cast<uint64_t>(static_cast<uint32_t>(key->pObject->HashFlags)) & *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8);
        int64_t idx = Scaleform_HashSetBase_findIndexCore_ulong(self, key, hash);
        if (idx >= 0) {
            result->Index = idx;
            result->pHash = self;
            return result;
        }
    }
    result->pHash = nullptr;
    result->Index = 0;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_ulong

// @f4 0x142051f80  Scaleform/gfx/as3/as3_value.h:1887
typedef void (*Visitor)(void* context, uint64_t* pointer);

void Scaleform_GFx_AS3_STPtr_ForEachChild_GC_328(uint64_t* self, void* context, Visitor visitor)
{
    if (*self)
    {
        int tag = *self & 6;
        uint64_t pointer = *self & ~6ull;
        visitor(context, &pointer);
        *self = pointer | tag;
    }
}

// @f4 0x142052430  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_int {
// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" bool Scaleform_MsgFormat_NextFormatter(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* Scaleform_LongFormatter_ctor_MsgFormat_int(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
extern "C" void Scaleform_MsgFormat_Bind(void* self, void* formatter, bool bind);  // Scaleform::MsgFormat::Bind  // src: PDB 1.10.155

struct MemoryHeapVTable
{
    char reserved[0x48];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 alignment, const void* info);
};

struct MemoryHeap
{
    MemoryHeapVTable* vtable;
};

struct StackMemPool
{
    MemoryHeap* pHeap;
    char Buff[0x200];
    char* BuffPtr;
    unsigned __int64 BuffSize;
};

struct MsgFormat
{
    void* vtable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned char pad0A[0x1D6];
    StackMemPool MemPool;
};

extern "C" void Scaleform_MsgFormat_FormatD1_int(MsgFormat* self, int* v)
{
    if (Scaleform_MsgFormat_NextFormatter(self))
    {
        StackMemPool* pool = &self->MemPool;
        while (true)
        {
            char* buffer;
            if (pool->BuffSize >= 0x60)
            {
                buffer = pool->BuffPtr;
                pool->BuffPtr = (char*)((((unsigned __int64)buffer + 0x5F) & ~7ull) + 8);
                unsigned __int64 used = (unsigned __int64)pool->BuffPtr - (unsigned __int64)pool - 8;
                pool->BuffSize = (used < 0x200) ? (0x200 - used) : 0;
            }
            else
            {
                if (pool->pHeap != nullptr)
                    buffer = (char*)(pool->pHeap->vtable)->Alloc(pool->pHeap, 0x60, 8, nullptr);
                else
                    buffer = (char*)((MemoryHeapVTable*)((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->vtable)->Alloc((MemoryHeap*)Scaleform_Memory_pGlobalHeap, 0x60, 8, nullptr);
            }

            Scaleform_MsgFormat_Bind(self, buffer ? Scaleform_LongFormatter_ctor_MsgFormat_int(buffer, self, *v) : nullptr, true);
            if (!Scaleform_MsgFormat_NextFormatter(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_int

// @f4 0x142052520  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_long {
struct Node;

// Heap interface; slot 9 allocates aligned memory.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void* Allocate(uint64_t size, uint64_t alignment, uint64_t flags);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Small fixed buffer handed out front to back, falling back to an allocator when it runs out.
struct Scaleform_StackMemPool_512_8_Scaleform_MemPoolImmediateFree
{
    MemoryHeap* pHeap;
    uint8_t Buff[0x200];  // 0x008
    uint8_t* BuffPtr;        // 0x208
    uint64_t BuffSize;     // 0x210

    void* Allocate(uint64_t size)
    {
        if (BuffSize >= size)
        {
            void* memory = BuffPtr;
            // Advance past the block to the end of the 8-byte slot holding its last byte.
            BuffPtr = reinterpret_cast<uint8_t*>(((reinterpret_cast<uint64_t>(BuffPtr) + size - 1) & ~7ull) + 8);
            uint64_t used = BuffPtr - Buff;
            BuffSize = used < sizeof(Buff) ? sizeof(Buff) - used : 0;
            return memory;
        }
        if (pHeap)
            return pHeap->Allocate(size, 8, 0);
        return Scaleform_Memory_pGlobalHeap->Allocate(size, 8, 0);
    }
};

// Builder that keeps creating nodes while more input is pending.
struct MsgFormat
{
    uint8_t unk00[9];
    uint8_t FirstArgNum;  // 0x09
    uint8_t pad0a[0x1e0 - 0xa];
    Scaleform_StackMemPool_512_8_Scaleform_MemPoolImmediateFree MemPool;  // 0x1e0
    void FormatD1(const uint32_t* kind);
};

bool Scaleform_MsgFormat_NextFormatter(MsgFormat* builder);
Node* Scaleform_LongFormatter_ctor_MsgFormat_long(void* memory, MsgFormat* builder, uint32_t kind);
void Scaleform_MsgFormat_Bind(MsgFormat* builder, Node* node, bool attach);

// Creates and attaches one node per pending entry, then counts one more level.
void MsgFormat::FormatD1(const uint32_t* v)
{
    while (Scaleform_MsgFormat_NextFormatter(this))
    {
        void* memory = MemPool.Allocate(0x60);
        Node* node = memory ? Scaleform_LongFormatter_ctor_MsgFormat_long(memory, this, *v) : 0;
        Scaleform_MsgFormat_Bind(this, node, true);
    }
    ++FirstArgNum;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_long

// @f4 0x142052610  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_long {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" bool Scaleform_MsgFormat_NextFormatter(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* Scaleform_LongFormatter_ctor_MsgFormat_ulong(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
extern "C" void Scaleform_MsgFormat_Bind(void* self, void* formatter, bool bind);  // Scaleform::MsgFormat::Bind  // src: PDB 1.10.155

struct MemoryHeapVTable
{
    char reserved[0x48];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 alignment, const void* info);
};

struct MemoryHeap
{
    MemoryHeapVTable* vtable;
};

struct StackMemPool
{
    MemoryHeap* pHeap;
    char Buff[0x200];
    char* BuffPtr;
    unsigned __int64 BuffSize;
};

struct MsgFormat
{
    void* vtable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned char pad0A[0x1D6];
    StackMemPool MemPool;
};

// Scaleform::MsgFormat::FormatD1<unsigned long> in the 2019 PC symbols; placeholder name kept (template: Scaleform::MsgFormat::FormatD1<unsigned long>)
extern "C" void Scaleform_MsgFormat_FormatD1_unsigned_long(MsgFormat* self, int* v)
{
    if (Scaleform_MsgFormat_NextFormatter(self))
    {
        StackMemPool* pool = &self->MemPool;
        while (true)
        {
            char* buffer;
            if (pool->BuffSize >= 0x60)
            {
                buffer = pool->BuffPtr;
                pool->BuffPtr = (char*)((((unsigned __int64)buffer + 0x5F) & ~7ull) + 8);
                unsigned __int64 used = (unsigned __int64)pool->BuffPtr - (unsigned __int64)pool - 8;
                pool->BuffSize = (used < 0x200) ? (0x200 - used) : 0;
            }
            else
            {
                if (pool->pHeap != nullptr)
                    buffer = (char*)((MemoryHeapVTable*)pool->pHeap->vtable)->Alloc(pool->pHeap, 0x60, 8, nullptr);
                else
                    buffer = (char*)((MemoryHeapVTable*)((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->vtable)->Alloc((MemoryHeap*)Scaleform_Memory_pGlobalHeap, 0x60, 8, nullptr);
            }

            Scaleform_MsgFormat_Bind(self, buffer ? Scaleform_LongFormatter_ctor_MsgFormat_ulong(buffer, self, *v) : nullptr, true);
            if (!Scaleform_MsgFormat_NextFormatter(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_long

// @f4 0x142052700  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_double {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x1a8];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class DoubleFormatter : public Formatter {
public:
    DoubleFormatter(MsgFormat& f, double v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char FirstArgNum; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const double& v);
};

void MsgFormat::FormatD1(const double& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) DoubleFormatter(*this, v), true);
    }
    ++FirstArgNum;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_double

// @f4 0x142052800  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_char {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x28];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class StrFormatter : public Formatter {
public:
    StrFormatter(MsgFormat& f, const char* v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char FirstArgNum; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const char* const& v);
};

void MsgFormat::FormatD1(const char* const& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) StrFormatter(*this, v), true);
    }
    ++FirstArgNum;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_char

// @f4 0x1420528f0  Scaleform/kernel/SF_MsgFormat.h:1041
namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_StringDataPtr {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MsgFormat;
class StringDataPtr;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return Scaleform_Memory_pGlobalHeap->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x28];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class StrFormatter : public Formatter {
public:
    StrFormatter(MsgFormat& f, const StringDataPtr& v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char FirstArgNum; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1(const StringDataPtr& v);
};

void MsgFormat::FormatD1(const StringDataPtr& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) StrFormatter(*this, v), true);
    }
    ++FirstArgNum;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_StringDataPtr

// @f4 0x142052a60  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_ASString {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_ASString(Object*, const Scaleform::GFx::ASString&);

void* Scaleform_HashSetBase_Get_ASString(Object* object, const Scaleform::GFx::ASString& key)
{
    int64_t index = Scaleform_HashSetBase_findIndex_ASString(object, key);
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_ASString

// @f4 0x142052a90  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_HashNode_int_AutoPtr_AS3_All {
struct Slot
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

struct Scaleform_HashSetBase
{
    Slot* pTable;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_AutoPtr(Scaleform_HashSetBase* object, const int32_t& index, uint64_t mask);

uint8_t* Scaleform_HashSetBase_GetAlt_HashNode_int_AutoPtr_AS3_All(Scaleform_HashSetBase* object, const int32_t& key)
{
    Slot* slots = object->pTable;
    if (slots != 0)
    {
        uint64_t mask = slots->unknown008 & (uint64_t)(int64_t)key;
        int64_t slot = Scaleform_HashSetBase_findIndexCore_AutoPtr(object, key, mask);
        if (slot >= 0)
            return slots[slot].unknown018;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_HashNode_int_AutoPtr_AS3_All

// @f4 0x142052ad0  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_HashNode_int_AutoPtr_AS3_All_2 {
struct Slot
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

struct Scaleform_HashSetBase
{
    Slot* pTable;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_AutoPtr(Scaleform_HashSetBase* object, const int32_t& index, uint64_t mask);

uint8_t* Scaleform_HashSetBase_GetAlt_HashNode_int_AutoPtr_AS3_All_2(Scaleform_HashSetBase* object, const int32_t& key)
{
    Slot* slots = object->pTable;
    if (slots != 0)
    {
        uint64_t mask = slots->unknown008 & (uint64_t)(int64_t)key;
        int64_t slot = Scaleform_HashSetBase_findIndexCore_AutoPtr(object, key, mask);
        if (slot >= 0)
            return slots[slot].unknown018;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_HashNode_int_AutoPtr_AS3_All_2

// @f4 0x142052b10  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_Function {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Function(Object* object, const unsigned long&);

Element* Scaleform_HashSetBase_GetAlt_Function(Object* object, const unsigned long& key)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Function(object, key);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Function

// @f4 0x142052b40  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_int64 {
// A form keyed by its id at 0x1c.
struct ASStringNode
{
    uint8_t  unk00[0x1c];
    uint32_t HashFlags; // 0x1c
};

// A 24-byte entry.
struct Entry
{
    uint8_t unk00[0x18];
};

// The table: a hash mask, then the entries at 0x18.
struct Table
{
    uint64_t  unk00;
    uint64_t  mask;       // 0x08
    uint64_t  unk10;
    Entry  entries[1]; // 0x18
};

struct Scaleform_HashSetBase;
int64_t Scaleform_HashSetBase_findIndexCore_int64(Scaleform_HashSetBase* map, ASStringNode* const* key, uint64_t bucket);

struct Scaleform_HashSetBase
{
    Entry* Scaleform_HashSetBase_GetAlt_int64(ASStringNode* const* key); // find

    Table* pTable; // 0x00
};

Entry* Scaleform_HashSetBase::Scaleform_HashSetBase_GetAlt_int64(ASStringNode* const* key)
{
    Table* t = pTable;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_int64(this, key, t->mask & (*key)->HashFlags);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_int64

// @f4 0x142052b80  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_GASRefCountBase {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_GASRefCountBase(Object* object, Scaleform::GFx::AS3::GASRefCountBase* const&);

Element* Scaleform_HashSetBase_GetAlt_GASRefCountBase(Object* object, Scaleform::GFx::AS3::GASRefCountBase* const& key)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_GASRefCountBase(object, key);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_GASRefCountBase

// @f4 0x142052bb0  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_MovieDefImpl {
// A 32-byte entry.
struct Entry
{
    uint8_t unk00[0x20];
};

// The table: a hash mask, then the entries at 0x18.
struct Table
{
    uint64_t        unk00;
    uint64_t        mask;       // 0x08
    uint64_t        unk10;
    Entry entries[1]; // 0x18
};

struct Scaleform_HashSetBase;
int64_t Scaleform_HashSetBase_findIndexCore_MovieDefImpl(Scaleform_HashSetBase* map, const uint64_t* key, uint64_t bucket);

struct Scaleform_HashSetBase
{
    Entry* Scaleform_HashSetBase_GetAlt_MovieDefImpl(const uint64_t* key); // find

    Table* pTable; // 0x00
};

Entry* Scaleform_HashSetBase::Scaleform_HashSetBase_GetAlt_MovieDefImpl(const uint64_t* key)
{
    Table* t = pTable;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_MovieDefImpl(this, key, t->mask & *key);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_MovieDefImpl

// @f4 0x142052bf0  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_HashNode_GFx_AS3_All {
// src: PC_PDB_2019 0x142052bf0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, Value>>::GetAlt: finds a dynamic attribute by name (cached
// string hash) in the object's attribute table and returns its node, or null when it is not there.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashFlags & 0x00FFFFFF; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
            unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
        };

        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

        unsigned int Flags;
        ASString Name;
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    template <class K>
    bool operator==(const K& key) const
    {
        return First == key;
    }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    Entry& E(unsigned __int64 index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::AS3::Object::DynAttrsKey AttrKey;
typedef HashNode<AttrKey, GFx::AS3::Value, AttrKey::HashFunctor> AttrNode;
typedef HashsetCachedNodeEntry<AttrNode, AttrNode::NodeHashF> AttrEntry;

template <>
template <>
AttrNode* HashSetBase<AttrNode, AttrNode::NodeHashF, AttrNode::NodeAltHashF, AllocatorLH<AttrKey, 2>,
                      AttrEntry>::GetAlt<AttrKey>(const AttrKey& key)
{
    __int64 index = findIndexAlt(key);
    if (index >= 0)
        return &E(index).Value;
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_HashNode_GFx_AS3_All

// @f4 0x142052c60  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_AbcMultinameHash {
// A 16-byte key, hashed and compared byte for byte.
struct HashKey
{
	void* NsInd;   // 00
	void* NextMnInd;  // 08
};

// The item stored in the set: its key and a value.
struct HashItem
{
	HashKey First;  // 00
	void* Second;            // 10
};

// One entry of the open hash table: the next index in its chain (-1 ends it, -2 marks an empty slot), the hash, the item.
struct HashEntry
{
	__int64 m_nextInChain;        // 00
	unsigned __int64 m_hashValue; // 08
	HashItem m_item;    // 10
};

// The table header; the entries follow it.
struct HashTable
{
	unsigned __int64 EntryCount;  // 00
	unsigned __int64 SizeMask;    // 08
};

// A hash set of items by key: a pointer to its table (none while empty).
struct Scaleform_HashSetBase
{
	HashTable* pTable;  // 00

	HashEntry& Entry(__int64 a_index) const { return reinterpret_cast<HashEntry*>(pTable + 1)[a_index]; }

	HashItem* Scaleform_HashSetBase_GetAlt_AbcMultinameHash(const HashKey& a_key) const;
};

// Finds the index of the key's entry, -1 when absent.
__int64 Scaleform_HashSetBase_findIndexAlt_AbcMultinameHash(const Scaleform_HashSetBase* a_set, const HashKey& a_key);

// Returns the item stored under the key, or none.
HashItem* Scaleform_HashSetBase::Scaleform_HashSetBase_GetAlt_AbcMultinameHash(const HashKey& key) const
{
	__int64 index = Scaleform_HashSetBase_findIndexAlt_AbcMultinameHash(this, key);
	if (index >= 0)
		return &Entry(index).m_item;
	return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AbcMultinameHash

// @f4 0x142052c90  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_ClassTraits {
// src: PC_PDB_2019 0x142052c90
struct ASStringNode { char Pad[0x1c]; uint32_t HashFlags; };
struct Scaleform_GFx_AS3_Instances_fl_Namespace { char Pad0[0x28]; int64_t Field28; char Pad1[8]; ASStringNode* Uri; };
struct Scaleform_GFx_AS3_MultinameHash_Key { ASStringNode* Name; Scaleform_GFx_AS3_Instances_fl_Namespace* pNs; };
struct W4Node40 { int64_t Next,F8,F10,F18,F20; };
struct W4Table40 { int64_t Pad0,SizeMask; char Pad1[0x10]; W4Node40 Nodes[1]; };
struct Scaleform_HashSetBase { W4Table40* pTable; };
__int64 Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All(const Scaleform_HashSetBase* self, const Scaleform_GFx_AS3_MultinameHash_Key* key, unsigned __int64 hash);

W4Node40* Scaleform_HashSetBase_GetAlt_ClassTraits(Scaleform_HashSetBase* self, const Scaleform_GFx_AS3_MultinameHash_Key& key) {
    W4Table40* table = self->pTable;
    if (table) {
        Scaleform_GFx_AS3_Instances_fl_Namespace* second = key.pNs;
        uint32_t h1 = (uint32_t)second->Uri->HashFlags & 0xffffffu;
        uint32_t h2 = (uint32_t)key.Name->HashFlags & 0xffffffu;
        uint64_t hs = (uint32_t)((int64_t)(second->Field28 << 60) >> 60);
        uint64_t hash = (((uint64_t)(h1 << 2)) ^ hs ^ (uint64_t)h2) & (uint64_t)table->SizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All(self, &key, hash);
        if (index >= 0) return &table->Nodes[index];
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ClassTraits

// @f4 0x142052d10  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_bool {
// One hashed object, referenced by the lookup.  src: reasoned name
struct ASStringNode
{
    char pad0[0x1C];
    unsigned int HashFlags;  // +0x1C
};

// The secondary key the lookup carries.  src: reasoned name
struct Namespace
{
    char pad28[0x28];
    unsigned long long m_uiField28;  // +0x28
    char pad30[0x38 - 0x30];
    ASStringNode* Uri;            // +0x38
};

// The lookup arguments.  src: reasoned name
struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key
{
    ASStringNode* Name;  // +0x00
    Namespace* pNs;   // +0x08
};

// One hash entry.  src: reasoned name
struct HashEntry
{
    unsigned long long m_uiNext;  // +0x00
    unsigned long long m_uiHash;  // +0x08
    void* m_pValue;               // +0x10
    void* m_pKey2;                // +0x18
    void* m_pField20;             // +0x20
};

// The hash table.  src: reasoned name
struct HashTable
{
    unsigned long long m_uiField0;  // +0x00
    unsigned long long m_uiMask;    // +0x08
    HashEntry m_entries[1];         // +0x10
};

// The hash map.  src: reasoned name
struct Scaleform_HashSetBase
{
    HashTable* pTable;  // +0x00
};

// Finds the entry index for the lookup.  src: reasoned name
extern "C" long long Scaleform_HashSetBase_findIndexCore_MultinameHash_bool(Scaleform_HashSetBase* aMap, Scaleform_GFx_AS3_MultinameHash_bool_2_Key* aLookup, unsigned long long aHash);

// Looks up the value for the two-part key.
// src: reasoned name
void* Scaleform_HashSetBase_GetAlt_bool(Scaleform_HashSetBase* self, Scaleform_GFx_AS3_MultinameHash_bool_2_Key* key)
{
    HashTable* table = self->pTable;
    if (table != NULL)
    {
        ASStringNode* first = key->Name;
        Namespace* second = key->pNs;

        unsigned int part1 = (second->Uri->HashFlags & 0xFFFFFFu) << 2;
        unsigned int part2 = (unsigned int)((long long)(second->m_uiField28 << 60) >> 60);
        unsigned int part3 = first->HashFlags & 0xFFFFFFu;
        unsigned long long hash = ((unsigned long long)part1 ^ (unsigned long long)part2 ^ (unsigned long long)part3) & table->m_uiMask;

        long long index = Scaleform_HashSetBase_findIndexCore_MultinameHash_bool(self, key, hash);
        if (index >= 0)
            return &table->m_entries[index].m_pValue;
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_bool

// @f4 0x142052d90  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_ASStringNodePtrHashFunc {
// A form keyed by its id at 0x1c.
struct Form
{
    uint8_t  unk00[0x1c];
    uint32_t formID; // 0x1c
};

// A 24-byte entry.
struct Entry
{
    uint8_t unk00[0x18];
};

// The table: a hash mask, then the entries at 0x18.
struct Table
{
    uint64_t  unk00;
    uint64_t  mask;       // 0x08
    uint64_t  unk10;
    Entry  entries[1]; // 0x18
};

struct Scaleform_HashSetBase;
int64_t Scaleform_HashSetBase_findIndexCore_ulong(Scaleform_HashSetBase* map, Form* const* key, uint64_t bucket);

struct Scaleform_HashSetBase
{
    Entry* Scaleform_HashSetBase_GetAlt_ASStringNodePtrHashFunc(Form* const* key); // find

    Table* pTable; // 0x00
};

Entry* Scaleform_HashSetBase::Scaleform_HashSetBase_GetAlt_ASStringNodePtrHashFunc(Form* const* key)
{
    Table* t = pTable;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_ulong(this, key, t->mask & (*key)->formID);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ASStringNodePtrHashFunc

// @f4 0x142052dd0  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_MovieImpl {
// A form keyed by its id at 0x1c.
struct Form
{
    uint8_t  unk00[0x1c];
    uint32_t formID; // 0x1c
};

// A 24-byte entry.
struct Entry
{
    uint8_t unk00[0x18];
};

// The table: a hash mask, then the entries at 0x18.
struct Table
{
    uint64_t  unk00;
    uint64_t  mask;       // 0x08
    uint64_t  unk10;
    Entry  entries[1]; // 0x18
};

struct Scaleform_HashSetBase;
int64_t Scaleform_HashSetBase_findIndexCore_MovieImpl(Scaleform_HashSetBase* map, Form* const* key, uint64_t bucket);

struct Scaleform_HashSetBase
{
    Entry* Scaleform_HashSetBase_GetAlt_MovieImpl(Form* const* key); // find

    Table* pTable; // 0x00
};

Entry* Scaleform_HashSetBase::Scaleform_HashSetBase_GetAlt_MovieImpl(Form* const* key)
{
    Table* t = pTable;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_MovieImpl(this, key, t->mask & (*key)->formID);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_MovieImpl

// @f4 0x142052e10  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_ASString_Value {
struct HashKey {
    uint8_t unk00[0x1c];
    uint32_t hash;
};

struct HashEntry {
    uint64_t key;
    uint8_t value[0x28];
};

struct HashTable {
    uint64_t unk00;
    uint64_t mask;
    HashEntry entries[1];
};

struct Scaleform_HashSetBase {
    void* Scaleform_HashSetBase_GetAlt_ASString_Value(HashKey** key);
    int64_t Scaleform_HashSetBase_findIndexCore_ASString_Value(HashKey** key, uint64_t bucket);

    HashTable* pTable;
};

// Returns the value stored for key, or null.
void* Scaleform_HashSetBase::Scaleform_HashSetBase_GetAlt_ASString_Value(HashKey** key) {
    HashTable* map = pTable;
    if (map) {
        int64_t index = Scaleform_HashSetBase_findIndexCore_ASString_Value(key, map->mask & (*key)->hash);
        if (index >= 0) {
            return map->entries[index].value;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ASString_Value

// @f4 0x142052e50  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_Abc {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Abc(Object* object, const Scaleform::GFx::AS3::Abc::MbiInd&);

Element* Scaleform_HashSetBase_GetAlt_Abc(Object* object, const Scaleform::GFx::AS3::Abc::MbiInd& key)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Abc(object, key);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Abc

// @f4 0x142052f10  Scaleform/kernel/sf_alg.h:515
namespace ns_Scaleform_Alg_LowerBoundSliced_ArrayDH_POD {
typedef bool (*CompareFunc)(const void*, void*);

struct Scaleform_ArrayDH_POD_unsigned___int64_328 {
    void** Data_Data;
};

extern "C" uint64_t Scaleform_Alg_LowerBoundSliced_ArrayDH_POD(Scaleform_ArrayDH_POD_unsigned___int64_328* arr, uint64_t start, uint64_t end, void* val, CompareFunc less)
{
    uint64_t first = start;
    int64_t len = static_cast<int64_t>(end) - static_cast<int64_t>(start);
    if (len > 0) {
        do {
            void** base = arr->Data_Data;
            int64_t half = len >> 1;
            uint64_t mid = static_cast<uint64_t>(half) + first;
            if (less(base + mid, val)) {
                first = mid + 1;
                len += -1 - half;
            } else {
                len = half;
            }
        } while (len > 0);
    }
    return first;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_ArrayDH_POD

// @f4 0x142053090  Scaleform/gfx/GFx_InteractiveObject.h:340
namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Sprite {
// The object whose flags select the path.
struct InteractiveObject
{
    unsigned char padB8[0xb8];
    uint32_t Flags;           // 0xb8
};

extern "C" void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(InteractiveObject* self);
extern "C" int32_t Scaleform_GFx_Sprite_CheckAdvanceStatus(InteractiveObject* self, char flag);

// Runs the check and either clears the failure or calls the next stage.
extern "C" void Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Sprite(InteractiveObject* self)
{
    uint32_t flags = self->Flags;
    bool first = ((flags >> 0x15) & 1) != 0;
    bool second = ((flags >> 0x16) & 1) != 0;
    int32_t result = Scaleform_GFx_Sprite_CheckAdvanceStatus(self, first && !second);
    if (result != -1)
    {
        if (result == 1)
            Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(self);
        return;
    }
    self->Flags |= 0x400000;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_Sprite

// @f4 0x142053100  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Object: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Object(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}

// @f4 0x142053110  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Classes_UserDefined: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Class. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Class(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Classes_UserDefined(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Class(a_first, a_last, a_pred);
}

// @f4 0x142053120  Scaleform/gfx/as3/as3_value.h:675
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLList: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLList(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}

// @f4 0x142053130  Scaleform/gfx/as3/as3_value.h:670
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_SPtr {
// src: PC_PDB_2019 0x142053130
namespace Scaleform { namespace GFx { namespace AS3 {
struct Array531;
struct SPtr531 { Array531*  pObject; };
struct Value531 {
 volatile uint32_t Flags;
 uint8_t pad04[4];
 uint64_t Bonus;
 uint64_t value0;
 volatile uint64_t value1;
 void PickUnsafe(SPtr531& v);
};
struct Uninitialized531 { uint64_t a; volatile uint64_t x; Uninitialized531() {} };
void Value531::PickUnsafe(SPtr531& v) {
 Uninitialized531 u;
 uint32_t f = Flags;
 uint64_t p = (uint64_t)v.pObject;
 Flags=(f&0xffffffec)|0xc; value0=p; value1=u.x; v.pObject=nullptr;
}
} } }
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_SPtr

// @f4 0x142053160  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_Pickable {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union VU
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	VU(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct Value
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  Bonus;       // 08
	VU value;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void Value::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array(void* v)
{
	m_kind = 12;
	value = VU(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_Pickable

// @f4 0x142053180  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union VU
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	VU(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct Value
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  Bonus;       // 08
	VU value;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void Value::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch(void* v)
{
	m_kind = 12;
	value = VU(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch

// @f4 0x1420531a0  Scaleform/gfx/as3/as3_value.h:677
// Scaleform_GFx_AS3_Value_PickUnsafe_CheckTypeTF: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_PickUnsafe_CheckTypeTF(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_ThunkFunction(a_first, a_last, a_pred);
}

// @f4 0x1420531b0  Scaleform/gfx/as3/as3_value.h:677
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_Function: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_PickUnsafe_Function. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_PickUnsafe_Function(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_Function(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_Function(a_first, a_last, a_pred);
}

// @f4 0x1420531c0  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union VU
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	VU(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct Value
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  Bonus;       // 08
	VU value;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void Value::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance(void* v)
{
	m_kind = 12;
	value = VU(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance

// @f4 0x1420531e0  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union VU
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	VU(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct Value
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  Bonus;       // 08
	VU value;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void Value::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object(void* v)
{
	m_kind = 12;
	value = VU(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x142053200  Scaleform/gfx/as3/as3_value.h:677
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_UserDefinedFunction: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_UserDefinedFunction(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_FunctionBase(a_first, a_last, a_pred);
}

// @f4 0x142053210  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_XMLElement {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union VU
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	VU(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct Value
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  Bonus;       // 08
	VU value;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_XMLElement(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void Value::Scaleform_GFx_AS3_Value_PickUnsafe_XMLElement(void* v)
{
	m_kind = 12;
	value = VU(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_XMLElement

// @f4 0x1420533f0  Scaleform/gfx/as3/as3_vm.h:2616
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Catch {
struct Scaleform_GFx_ASStringNode
{
    void* pData;
    void* pManager;
    uint64_t state;
    uint32_t RefCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct Scaleform_GFx_ASString
{
    Scaleform_GFx_ASStringNode* pNode;

    void Release()
    {
        Scaleform_GFx_ASStringNode* retainedKey = pNode;
        if (--retainedKey->RefCount == 0)
            retainedKey->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
};

struct ResourceLibrary;
struct ResourceData;
struct Scaleform_GFx_AS3_InstanceTraits_Traits
{
    virtual void* GetType();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetName();
    virtual Scaleform_GFx_ASString* GetKey(Scaleform_GFx_ASString* result);

    uint8_t ownerState[0xc0];
    ResourceData* Ns;
};

struct ResourceRequest
{
    uint8_t requestState[0xc8];
    Scaleform_GFx_AS3_InstanceTraits_Traits* ITraits;
};

struct VMAppDomain
{
    uint8_t contextState[0x30];
    ResourceLibrary* ClassTraitsSet_Entries_mHash_pTable;
};

void Scaleform_GFx_AS3_MultinameHash_Add(ResourceLibrary** library, Scaleform_GFx_ASString* key,
                   ResourceData* resource, ResourceRequest** request);

struct VM
{
    uint8_t loaderState[0x198];
    VMAppDomain* SystemDomain;

    ResourceRequest** Scaleform_GFx_AS3_VM_PrepareClassTraits_Catch(ResourceRequest** output, ResourceRequest* request);
};

ResourceRequest** VM::Scaleform_GFx_AS3_VM_PrepareClassTraits_Catch(ResourceRequest** output, ResourceRequest* p)
{
    VMAppDomain* resourceContext = SystemDomain;
    Scaleform_GFx_AS3_InstanceTraits_Traits* owner = p->ITraits;
    ResourceData* resource = owner->Ns;
    ResourceRequest* entry;
    Scaleform_GFx_ASString key;
    Scaleform_GFx_ASString* resourceKey = owner->GetKey(&key);
    entry = p;
    Scaleform_GFx_AS3_MultinameHash_Add(&resourceContext->ClassTraitsSet_Entries_mHash_pTable, resourceKey, resource, &entry);
    key.Release();
    *output = p;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Catch

// @f4 0x1420534d0  Scaleform/gfx/as3/as3_vm.h:2616
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Domain {
namespace Scaleform { namespace GFx {

// src: Scaleform SDK (ASStringNode: data, manager, next, ref count)
struct ASStringNode
{
    const char* pData;        // 00
    void* pManager;           // 08
    ASStringNode* nextAlloc; // 10
    uint32_t RefCount;       // 18

    void Release()
    {
        if (--RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
    static void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node) throw();
};

// src: Scaleform SDK (ASString: a ref-counted handle to an ASStringNode)
class ASString
{
public:
    ~ASString() throw() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Traits;

// An AS3 object: its traits sit at +0xc8.
struct Object
{
    char unknown[0xc8];
    Traits* ITraits;  // c8
};

class Traits
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual ASString GetName() const throw();

    char unknown[0xc0];
    void* Ns;  // c8
};

void Scaleform_GFx_AS3_MultinameHash_Add(void* entries, const ASString& name, void* ns, Object* const& object) throw();

struct ObjectTable
{
    void Add(const ASString& name, void* ns, Object* object)
    {
        Scaleform_GFx_AS3_MultinameHash_Add(entries, name, ns, object);
    }

    char unknown[0x30];
    char entries[1];  // 30
};


struct ObjectRef
{
    ObjectRef(Object* object) : object(object) {}
    Object* object;
};

class Owner
{
public:
    ObjectRef Scaleform_GFx_AS3_VM_PrepareClassTraits_Domain(Object* object);

    char unknown[0x198];
    ObjectTable* SystemDomain;  // 198
};

ObjectRef Owner::Scaleform_GFx_AS3_VM_PrepareClassTraits_Domain(Object* p)
{
    ObjectTable* t = SystemDomain;
    Traits* traits = p->ITraits;
    void* ns = traits->Ns;
    t->Add(traits->GetName(), ns, p);
    return ObjectRef(p);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Domain

// @f4 0x142053620  Scaleform/gfx/as3/as3_vm.h:2616
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Number {
// Scaleform_GFx_AS3_VM_PrepareClassTraits_Number
struct Scaleform_GFx_ASStringNode {
    char pad[0x18];
    int RefCount;
};

struct Inner {
    char pad[0xc8];
    void* field_c8;
};

struct Scaleform_GFx_AS3_InstanceTraits_Traits {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* GetName(Scaleform_GFx_ASStringNode** out);
    char pad[0xc8 - 8];
    void* Ns;
};

struct Scaleform_GFx_AS3_ClassTraits_fl_Number {
    char pad[0xc8];
    Scaleform_GFx_AS3_InstanceTraits_Traits* ITraits;
};

struct VMAppDomain {
    char pad[0x30];
    char table[1];
};

struct Owner {
    char pad[0x198];
    VMAppDomain* sub;
};

struct Wrap {
    Scaleform_GFx_AS3_ClassTraits_fl_Number* p;
    Wrap(Scaleform_GFx_AS3_ClassTraits_fl_Number* a) : p(a) {}
    Wrap(const Wrap& o) : p(o.p) {}
};
void Scaleform_GFx_AS3_MultinameHash_Add(void* table, void* a, void* b, Wrap c);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* p);

struct Scaleform_Pickable_Scaleform_GFx_AS3_ClassTraits_fl_Number {
    Scaleform_GFx_AS3_ClassTraits_fl_Number* pV;
};

struct VM {
    char pad[0x198];
    VMAppDomain* SystemDomain;
    Scaleform_Pickable_Scaleform_GFx_AS3_ClassTraits_fl_Number* Scaleform_GFx_AS3_VM_PrepareClassTraits_Number(Scaleform_Pickable_Scaleform_GFx_AS3_ClassTraits_fl_Number* out, Scaleform_GFx_AS3_ClassTraits_fl_Number* arg);
};

Scaleform_Pickable_Scaleform_GFx_AS3_ClassTraits_fl_Number* VM::Scaleform_GFx_AS3_VM_PrepareClassTraits_Number(Scaleform_Pickable_Scaleform_GFx_AS3_ClassTraits_fl_Number* out, Scaleform_GFx_AS3_ClassTraits_fl_Number* p)
{
    VMAppDomain* s = SystemDomain;
    Scaleform_GFx_AS3_InstanceTraits_Traits* mid = p->ITraits;
    void* fld = mid->Ns;
    Scaleform_GFx_ASStringNode* tmp;
    void* r = mid->GetName(&tmp);
    Scaleform_GFx_AS3_MultinameHash_Add(s->table, r, fld, Wrap(p));
    Scaleform_GFx_ASStringNode* t = tmp;
    if (--t->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(t);
    out->pV = p;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Number

// @f4 0x142053850  Scaleform/gfx/as3/as3_vm.h:2616
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_String {
struct Owner;

// Scaleform_GFx_AS3_MultinameHash_Add and Scaleform_GFx_ASStringNode_ReleaseNode are engine helpers bound by address in the symbol map.
void Scaleform_GFx_AS3_MultinameHash_Add(void* a1, void* a2, void* a3, Owner** a4);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* a1);

// A handle whose lifetime is tracked by a reference count at offset 0x18.
struct Scaleform_GFx_ASStringNode {
    char reserved[0x18];
    uint32_t RefCount;
};

// An interface whose fifth virtual slot hands out a reference-counted handle and
// returns an auxiliary context pointer.  src: vtable layout at the call site.
struct Scaleform_GFx_AS3_InstanceTraits_Traits {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void* GetName(Scaleform_GFx_ASStringNode** out) = 0;

    char reserved[0xc0];
    void* Ns;
};

// The owner object referenced by the third argument.
struct Owner {
    char reserved[0xc8];
    Scaleform_GFx_AS3_InstanceTraits_Traits* ITraits;
};

// The sub-object of the first argument's node whose address is handed onward.
struct Node {
    char reserved[0x30];
    char entry[8];
};

struct Scaleform_GFx_AS3_VM {
    char reserved[0x198];
    Node* SystemDomain;
};

// Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_String: name kept at the bound address; real name unknown (Q9).
Owner** Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_String(Scaleform_GFx_AS3_VM* self, Owner** out, Owner* p) {
    Node* node = self->SystemDomain;
    Scaleform_GFx_AS3_InstanceTraits_Traits* provider = p->ITraits;
    void* sibling = provider->Ns;
    Owner* slot;
    Scaleform_GFx_ASStringNode* ref;
    void* context = provider->GetName(&ref);
    slot = p;
    Scaleform_GFx_AS3_MultinameHash_Add(&node->entry, context, sibling, &slot);
    Scaleform_GFx_ASStringNode* doomed = ref;
    if (--doomed->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(doomed);
    *out = p;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_String

// @f4 0x1420539a0  Scaleform/gfx/as3/as3_vm.h:2616
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_uint {
struct Scaleform_GFx_ASStringNode
{
    void* pData;
    void* pManager;
    uint64_t state;
    uint32_t RefCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct Scaleform_GFx_ASString
{
    Scaleform_GFx_ASStringNode* pNode;

    void Release()
    {
        Scaleform_GFx_ASStringNode* retainedKey = pNode;
        if (--retainedKey->RefCount == 0)
            retainedKey->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
};

struct ResourceLibrary;
struct ResourceData;
struct Scaleform_GFx_AS3_InstanceTraits_Traits
{
    virtual void* GetType();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetName();
    virtual Scaleform_GFx_ASString* GetKey(Scaleform_GFx_ASString* result);

    uint8_t ownerState[0xc0];
    ResourceData* Ns;
};

struct ResourceRequest
{
    uint8_t requestState[0xc8];
    Scaleform_GFx_AS3_InstanceTraits_Traits* ITraits;
};

struct VMAppDomain
{
    uint8_t contextState[0x30];
    ResourceLibrary* ClassTraitsSet_Entries_mHash_pTable;
};

void Scaleform_GFx_AS3_MultinameHash_Add(ResourceLibrary** library, Scaleform_GFx_ASString* key,
                   ResourceData* resource, ResourceRequest** request);

struct VM
{
    uint8_t loaderState[0x198];
    VMAppDomain* SystemDomain;

    ResourceRequest** Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_uint(ResourceRequest** output, ResourceRequest* request);
};

ResourceRequest** VM::Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_uint(ResourceRequest** output, ResourceRequest* p)
{
    VMAppDomain* resourceContext = SystemDomain;
    Scaleform_GFx_AS3_InstanceTraits_Traits* owner = p->ITraits;
    ResourceData* resource = owner->Ns;
    ResourceRequest* entry;
    Scaleform_GFx_ASString key;
    Scaleform_GFx_ASString* resourceKey = owner->GetKey(&key);
    entry = p;
    Scaleform_GFx_AS3_MultinameHash_Add(&resourceContext->ClassTraitsSet_Entries_mHash_pTable, resourceKey, resource, &entry);
    key.Release();
    *output = p;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Vector_uint

// @f4 0x142053c30  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_GASRefCountBase {
// src: PC_PDB_2019 0x142053c30

struct HashEntry {
    int64_t NextInChain;
    uint64_t Index;
    uint64_t Key;
    uint64_t Value;
};

struct HashTable {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct HashSetBase {
    HashTable* pTable;
};

static inline uint64_t hashPtr(const void* keyPtr) {
    const uint8_t* p = (const uint8_t*)keyPtr;
    uint64_t i = 8;
    uint64_t h = 0x1505;
    while (i) {
        --i;
        h = h * 0x1003f + p[i];
    }
    return h;
}

void target(HashSetBase* self, const uint64_t* key) {
    HashTable* t = self->pTable;
    if (!t) {
        return;
    }

    uint64_t hash = hashPtr(key);
    uint64_t idx = hash & t->SizeMask;
    HashEntry* e = &t->Entries[idx];
    if (e->NextInChain == -2 || e->Index != idx) {
        return;
    }

    uint64_t rootIdx = idx;
    int64_t prevIdx = -1;
    for (;;) {
        if (e->Index == rootIdx && e->Key == *key) {
            int64_t next = e->NextInChain;
            if (rootIdx == idx) {
                if (next != -1) {
                    e->NextInChain = -2;
                    HashEntry* n = &t->Entries[next];
                    *e = *n;
                    e = n;
                }
            } else {
                t->Entries[prevIdx].NextInChain = next;
            }
            e->NextInChain = -2;
            --self->pTable->EntryCount;
            return;
        }
        prevIdx = (int64_t)idx;
        idx = (uint64_t)e->NextInChain;
        if ((int64_t)idx == -1) {
            return;
        }
        e = &t->Entries[idx];
    }
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_GASRefCountBase

// @f4 0x142053e60  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_Object {
// src: PC_PDB_2019 0x142053e60
// Removes the node with a matching key from a dynamic-attribute hash set: finds the
// key's bucket, follows the collision chain and moves a chained node into a freed slot.

extern "C" void Scaleform_HashNode_dtor_Object(void* pnode);                    // ~HashNode<DynAttrsKey, Value, HashFunctor>
extern "C" void Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(void* pnode, const void* psrc);  // HashNode<...>(const HashNode&)

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Interned string node; the cached hash word lives at +0x1c.
class ASStringNode
{
public:
    char            Text[0x1c];
    unsigned int    HashFlags;
};

// Handle to an interned string node.
class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashFlags & 0xffffff; }
    bool operator==(const ASString& other) const { return pNode == other.pNode; }

    ASStringNode*   pNode;
};

// Key of a dynamic property: the attribute flags plus the property name.
struct DynAttrsKey
{
    struct HashFunctor
    {
        unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
    };

    bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

    mutable unsigned long Flags;
    ASString              Name;
};

// Storage of one ActionScript value; only its size matters for a node copy.
struct Value
{
    char    Storage[0x20];
};

} // AS3
} // GFx

// One (key, value) pair of a hash table.
template<class K, class V, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template<class T>
        unsigned __int64 operator()(const T& data) const { return data.GetHash(); }
    };

    struct NodeAltHashF
    {
        template<class T>
        unsigned __int64 operator()(const T& data) const { return HashF()(data); }
    };

    template<class T>
    bool operator==(const T& src) const { return First == src; }

    K   First;
    V   Second;
};

// Hash table entry that caches the hash of its node.
template<class Node, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue)
    {
        Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(&Value, &e.Value);
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

    void Clear()
    {
        Scaleform_HashNode_dtor_Object(&Value);
        NextInChain = -2;
    }

    __int64             NextInChain;
    unsigned __int64    HashValue;
    Node                Value;
};

typedef HashNode<GFx::AS3::DynAttrsKey, GFx::AS3::Value, GFx::AS3::DynAttrsKey::HashFunctor> DynAttrsNode;
typedef HashsetCachedNodeEntry<DynAttrsNode, DynAttrsNode::NodeHashF> DynAttrsEntry;

// Dynamic-attribute hash set of an AS3 Object.
struct DynAttrsSet
{
    struct TableType
    {
        unsigned __int64    EntryCount;
        unsigned __int64    SizeMask;
    };

    DynAttrsEntry& E(unsigned __int64 index)
    {
        return *(((DynAttrsEntry*)(pTable + 1)) + index);
    }

    TableType*  pTable;
};

} // Scaleform

void Scaleform_HashSetBase_RemoveAlt_Object(Scaleform::DynAttrsSet* self, const Scaleform::GFx::AS3::DynAttrsKey& key)
{
    typedef Scaleform::DynAttrsEntry Entry;

    if (self->pTable == NULL)
        return;

    unsigned __int64 hashValue = Scaleform::DynAttrsNode::NodeAltHashF()(key);
    __int64          index     = (__int64)(hashValue & self->pTable->SizeMask);

    Entry* e = &self->E((unsigned __int64)index);

    if (e->IsEmpty() || (e->GetCachedHash(self->pTable->SizeMask) != (unsigned __int64)index))
        return;

    __int64 naturalIndex = index;
    __int64 prevIndex    = -1;

    while ((e->GetCachedHash(self->pTable->SizeMask) != (unsigned __int64)naturalIndex) ||
           !(e->Value == key))
    {
        prevIndex = index;
        index     = e->NextInChain;
        if (index == -1)
            return;
        e = &self->E((unsigned __int64)index);
    }

    if (naturalIndex == index)
    {
        if (!e->IsEndOfChain())
        {
            Entry* enext = &self->E((unsigned __int64)e->NextInChain);
            e->Clear();
            new (e) Entry(*enext);
            e = enext;
        }
    }
    else
    {
        self->E((unsigned __int64)prevIndex).NextInChain = e->NextInChain;
    }

    e->Clear();
    self->pTable->EntryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Object

// @f4 0x142053f70  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_MultinameHash {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;
    typedef unsigned long UInt32;

    namespace GFx
    {
        struct ASStringNode
        {
            const char* pData;
            void* pManager;
            ASStringNode* pNextAlloc;
            unsigned RefCount;
            unsigned HashFlags;
        };

        class ASString
        {
        public:
            UInt32 GetHash() const { return pNode->HashFlags & 0xFFFFFF; }
            bool operator==(const ASString& o) const { return pNode == o.pNode; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        enum NamespaceKind { NS_Public = 0 };

                        NamespaceKind GetKind() const { return static_cast<NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }
                        bool operator==(const Namespace& o) const { return o.Uri == Uri && Kind == o.Kind; }
                        UPInt GetHash() const { return (UInt32)GetKind() ^ (Uri.GetHash() << 2); }

                        void* unk00[5];
                        SPInt Kind : 4;
                        void* VMRef;
                        ASString Uri;
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            struct Key
            {
                bool operator==(const Key& o) const { return Name == o.Name && *o.pNs == *pNs; }

                ASString Name;
                const Instances::fl::Namespace* pNs;
            };

            struct KeyHashF
            {
                UPInt operator()(const Key& k) const
                {
                    return k.Name.GetHash() ^ k.pNs->GetHash();
                }
            };

            struct Node
            {
                bool operator==(const Key& k) const { return First == k; }

                Key First;
                ClassTraits::Traits* Second;
            };

            struct Entry
            {
                bool IsEmpty() const { return NextInChain == -2; }
                bool IsEndOfChain() const { return NextInChain == -1; }
                UPInt GetCachedHash(UPInt) const { return HashValue; }
                // Clear()
                void Scaleform_HashsetCachedNodeEntry_Clear_ClassTraits();
                // HashsetCachedNodeEntry(const HashsetCachedNodeEntry&)
                void Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits(const Entry& e);

                SPInt NextInChain;
                UPInt HashValue;
                Node Value;
            };

            struct HashSet
            {
                struct TableType
                {
                    UPInt EntryCount;
                    UPInt SizeMask;
                };

                Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }

                void Scaleform_HashSetBase_RemoveAlt_MultinameHash(const Key& key);

                TableType* pTable;
            };

            // src: PC_PDB_2019 0x142053f70 (HashSetBase<...MultinameHash<Traits*,329>::Key...>::RemoveAlt<Key>)
            void HashSet::Scaleform_HashSetBase_RemoveAlt_MultinameHash(const Key& key)
            {
                if (pTable == 0)
                    return;

                UPInt hashValue = KeyHashF()(key);
                SPInt index = hashValue & pTable->SizeMask;

                Entry* e = &E(index);

                if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != (UPInt)index))
                    return;

                SPInt naturalIndex = index;
                SPInt prevIndex = -1;

                while ((e->GetCachedHash(pTable->SizeMask) != (UPInt)naturalIndex) || !(e->Value == key))
                {
                    prevIndex = index;
                    index = e->NextInChain;
                    if (index == -1)
                        return;
                    e = &E(index);
                }

                if (naturalIndex == index)
                {
                    if (!e->IsEndOfChain())
                    {
                        Entry* enext = &E(e->NextInChain);
                        e->Scaleform_HashsetCachedNodeEntry_Clear_ClassTraits();
                        e->Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits(*enext);
                        e = enext;
                    }
                }
                else
                {
                    E(prevIndex).NextInChain = e->NextInChain;
                }

                e->Scaleform_HashsetCachedNodeEntry_Clear_ClassTraits();
                pTable->EntryCount--;
            }
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_MultinameHash

// @f4 0x142054090  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_ASString {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString {
    ASStringNode* pNode;
    __forceinline ASString(const ASString& o) : pNode(o.pNode) { ++pNode->RefCount; }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) { Scaleform_GFx_ASStringNode_ReleaseNode(n); }
    }
};

struct HashNode {
    ASString First;
    void* Second;
    __forceinline HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t mask) const { return Value.First.pNode->HashFlags & mask; }
    __forceinline void Clear() {
        Value.~HashNode();
        NextInChain = -2;
    }
};

struct HashSetBase {
    TableType* pTable;
    __forceinline Entry& E(uintptr_t i) { return *(((Entry*)(pTable + 1)) + i); }
    void RemoveAlt(const ASString& key);
};

// src: PC_PDB_2019 0x142054090
void HashSetBase::RemoveAlt(const ASString& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = key.pNode->HashFlags;
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || e->Value.First.pNode != key.pNode) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_ASString

// @f4 0x1420541b0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_ASStringNode {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

struct ASStringNode {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint32_t RefCount;
    uint32_t HashFlags;

    void AddRef() {
        RefCount++;
    }

    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

template <typename T>
struct Ptr {
    T* pObject;

    Ptr(T* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }

    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

struct ASStringNodePtrHashFunc {
    uint64_t operator()(const Ptr<ASStringNode>& key) const {
        return key.pObject->HashFlags;
    }
};

struct HashsetEntry {
    int64_t nextInChain;
    Ptr<ASStringNode> value;
};

struct TableType {
    uint64_t entryCount;
    uint64_t sizeMask;
    HashsetEntry entries[1];
};

struct HashSetBase {
    TableType* pTable;

    void Set(void* pmemAddr, ASStringNode* const& key);
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_ASStringNodePtrHashFunc_340(const HashSetBase* self, ASStringNode* const& key, uint64_t hashValue);
extern "C" void Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All(HashSetBase* self, void* pmemAddr, ASStringNode* const& key, uint64_t hashValue);

void HashSetBase::Set(void* pmemAddr, ASStringNode* const& key)
{
    uint64_t hashValue = ASStringNodePtrHashFunc()(key);
    TableType* table = pTable;
    int64_t index = -1;
    if (table != 0) {
        index = ns_Scaleform_HashSetBase_Set_ASStringNode::Scaleform_HashSetBase_findIndexCore_ASStringNodePtrHashFunc_340(this, key, hashValue & table->sizeMask);
    }
    if (index >= 0) {
        table->entries[index].value = key;
    } else {
        ns_Scaleform_HashSetBase_Set_ASStringNode::Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All(this, pmemAddr, key, hashValue);
    }
}
}   // namespace ns_Scaleform_HashSetBase_Set_ASStringNode

// @f4 0x142054280  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_GASRefCountBase {
// Scaleform-style hash set Set(): hashes the key with an SDBM fixed-size hash,
// overwrites the matching entry if present, otherwise adds a new entry.

struct RefCountedObject
{
    void* vtable;
    void* unk08;
    void* unk10;
    unsigned long long unk18;
    unsigned int RefCount;

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountedObject* object);

struct ObjectPtr
{
    RefCountedObject* object;

    ObjectPtr(const ObjectPtr& other) : object(other.object)
    {
        if (object)
            object->AddRef();
    }

    ~ObjectPtr()
    {
        RefCountedObject* current = object;
        if (current) {
            if ((unsigned long long)current & 1) {
                object = (RefCountedObject*)((char*)current - 1);
            } else {
                unsigned int count = current->RefCount;
                if (count & 0x3FFFFF) {
                    current->RefCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
    }
};

struct ObjectPtrHash
{
    unsigned long long operator()(const ObjectPtr data) const
    {
        const unsigned char* bytes = (const unsigned char*)&data;
        unsigned long long size = sizeof(data);
        unsigned long long h = 5381;
        while (size > 0) {
            size--;
            h = (h << 16) + (h << 6) - h + (unsigned long long)bytes[size];
        }
        return h;
    }
};

struct HashEntry
{
    long long nextInChain;
    unsigned long long hashValue;
    ObjectPtr value;
};

struct Scaleform_HashSetBase_TableType
{
    unsigned long long EntryCount;
    unsigned long long SizeMask;

    HashEntry& E(unsigned long long i) { return reinterpret_cast<HashEntry*>(this + 1)[i]; }
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(ObjectPtr* slot, RefCountedObject* object);

struct Scaleform_HashSetBase
{
    Scaleform_HashSetBase_TableType* pTable;

    HashEntry& E(unsigned long long index) const { return pTable->E(index); }

    long long FindIndexCore(const ObjectPtr& key, unsigned long long hashValue) const
    {
        long long index = (long long)hashValue;
        const HashEntry* e = &E(index);
        if (e->nextInChain == -2 || e->hashValue != (unsigned long long)index)
            return -1;
        for (;;) {
            if (e->hashValue == hashValue && e->value.object == key.object)
                return index;
            index = e->nextInChain;
            if (index == -1)
                break;
            e = &E(index);
        }
        return -1;
    }

    void Scaleform_HashSetBase_add_GASRefCountBase_Object(void* heapAddr, const ObjectPtr& key, unsigned long long hashValue);
    void Scaleform_HashSetBase_Set_GASRefCountBase(void* heapAddr, const ObjectPtr& key);
};

void Scaleform_HashSetBase::Scaleform_HashSetBase_Set_GASRefCountBase(void* pmemAddr, const ObjectPtr& key)
{
    unsigned long long hashValue = ObjectPtrHash()(key);
    long long index = -1;
    if (pTable != 0)
        index = FindIndexCore(key, hashValue & pTable->SizeMask);
    if (index >= 0)
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(&E(index).value, key.object);
    else
        Scaleform_HashSetBase_add_GASRefCountBase_Object(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_GASRefCountBase

// @f4 0x1420543a0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_DynAttrsKey {
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    void Scaleform_GFx_ASStringNode_ReleaseNode();   // ReleaseNode

    char pad00[0x18];
    int32_t RefCount;       // 0x18
    uint32_t HashFlags;     // 0x1c
};

struct Value
{
    Value& Scaleform_GFx_AS3_Value_Assign_AS3_All(const Value& source);   // Assign

    char data[0x20];
};

// Object::DynAttrsKey
struct DynAttrsKey
{
    uint32_t Flags;                        // 0x00
    ASStringNode* Name;       // 0x08
};

// HashNode<DynAttrsKey, Value>::NodeRef
struct Scaleform_HashNode_NodeRef
{
    const DynAttrsKey* pFirst;
    const Value* pSecond;
};

struct Entry
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;                // 0x00
    uint64_t hashValue;                 // 0x08
    DynAttrsKey key;          // 0x10
    Value value;              // 0x20
};

struct TableType
{
    uint64_t entryCount;                // 0x00
    uint64_t sizeMask;                  // 0x08
    Entry entries[1];         // 0x10
};

class Scaleform_HashSetBase
{
public:
    Entry& E(uint64_t index) const { return pTable->entries[index]; }
    void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_6(void* pmemAddr, const Scaleform_HashNode_NodeRef& key, uint64_t hashValue);   // add
    void Scaleform_HashSetBase_Set_DynAttrsKey(void* pmemAddr, const Scaleform_HashNode_NodeRef& key);                          // Set

    int64_t FindIndex(const ASStringNode* name, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->key.Name == name)
                return index;
            index = e->nextInChain;
            if (index == (uint64_t)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

void Scaleform_HashSetBase::Scaleform_HashSetBase_Set_DynAttrsKey(void* pmemAddr, const Scaleform_HashNode_NodeRef& key)
{
    const DynAttrsKey* k = key.pFirst;
    ASStringNode* name = k->Name;
    uint64_t hashValue = name->HashFlags & 0xffffff;
    if (pTable)
    {
        int64_t index = FindIndex(name, hashValue & pTable->sizeMask);
        if (index >= 0)
        {
            Entry& entry = E(index);
            entry.key.Flags = k->Flags;
            ASStringNode* newName = k->Name;
            newName->AddRef();
            entry.key.Name->Release();
            entry.key.Name = newName;
            entry.value.Scaleform_GFx_AS3_Value_Assign_AS3_All(*key.pSecond);
            return;
        }
    }
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_6(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_DynAttrsKey

// @f4 0x142054490  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_MultinameHash {
struct ASStringNode {
    uint32_t u00, u04, u08, u0c, u10, u14, RefCount;
    uint32_t HashFlags;
};
struct Namespace {
    uint64_t u00, u08, u10, u18, u20;
    int64_t kind : 4;
    uint64_t VMRef;
    ASStringNode* Uri;
};
struct Key {
    ASStringNode* Name;
    Namespace* pNs;
};
struct NodeRef { const Key* pFirst; void* const* pSecond; };
struct Entry {
    int64_t nextInChain;
    uint64_t cachedHash;
    Key first;
    void* second;
};
struct Table { uint64_t entryCount; uint64_t sizeMask; Entry entries[1]; };
extern "C" {
int64_t Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All_2(const void* self, const NodeRef& key, uint64_t hash);
void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(Key* dst, const Key* src);
void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(void* self, void* pmemAddr, const NodeRef& key, uint64_t hash);
}
struct Scaleform_HashSetBase {
    Table* pTable;
    void Set(void* pmemAddr, const NodeRef& key);
};
// src: PC_PDB_2019 0x142054490
void Scaleform_HashSetBase::Set(void* pmemAddr, const NodeRef& key) {
    const Key* k = key.pFirst;
    Namespace* ns = k->pNs;
    uint32_t h1 = static_cast<uint32_t>(ns->kind);
    uint32_t h2 = (ns->Uri->HashFlags & 0xffffffU) << 2;
    uint32_t h3 = k->Name->HashFlags & 0xffffffU;
    uint64_t hashValue = static_cast<uint64_t>(h1) ^ static_cast<uint64_t>(h2) ^ static_cast<uint64_t>(h3);
    Table* tbl = pTable;
    if (tbl != 0) {
        int64_t index = Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All_2(this, key, hashValue & tbl->sizeMask);
        if (index >= 0) {
            Entry& e = tbl->entries[index];
            Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(&e.first, k);
            e.second = *key.pSecond;
            return;
        }
    }
    Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_MultinameHash

// @f4 0x142054580  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_MovieImpl {
// src: PC_PDB_2019 0x142054580 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members RefCount, HashFlags, ReleaseNode)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            unsigned char unknown000[0x18];
            int RefCount;
            unsigned HashFlags;
        };

        // src: PDB 1.10.155 (class, member pNode)
        class ASString
        {
        public:
            unsigned GetHashFlags() const { return pNode->HashFlags; }
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHashFlags(); }
        };

        // src: PDB 1.10.155 (class, nested struct of the movie)
        class MovieImpl
        {
        public:
            struct StickyVarNode;
        };
    }

    // src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        UPInt GetHash() const { return HashT()(First); }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry)
    template <class ValT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashT()(Value) & maskValue; }

        SPInt NextInChain;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef HashNode<GFx::ASString, GFx::MovieImpl::StickyVarNode*, GFx::ASStringHashFunctor> StickyNode;
    typedef HashSetBase<StickyNode, StickyNode::NodeHashF, StickyNode::NodeAltHashF,
        AllocatorLH<GFx::ASString, 324>, HashsetNodeEntry<StickyNode, StickyNode::NodeHashF> > StickySetBase;

    template void StickySetBase::Set<StickyNode::NodeRef>(void*, const StickyNode::NodeRef&);
}
}   // namespace ns_Scaleform_HashSetBase_Set_MovieImpl

// @f4 0x142054630  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_ASString_ASStringHashFunctor {
// src: PC_PDB_2019 0x142054630 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; names of the library's hash table templates)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    template <class ValT, int StatTag>
    struct AllocatorLH
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, members RefCount, HashFlags, ReleaseNode)
        class ASStringNode
        {
        public:
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            unsigned char unknown000[0x18];
            int RefCount;
            unsigned HashFlags;
        };

        // src: PDB 1.10.155 (class, member pNode)
        class ASString
        {
        public:
            unsigned GetHashFlags() const { return pNode->HashFlags; }
            bool operator==(const ASString& other) const { return pNode == other.pNode; }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (struct, the string hash functor)
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.GetHashFlags(); }
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (class, Assign and the assignment); the members are one gap
            class Value
            {
            public:
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const Value& other);

            private:
                unsigned char unknown000[0x20];
            };
        }
    }

    // src: PDB 1.10.155 (struct template of the library's hash node, its nested reference and functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        KeyT First;
        ValT Second;

        struct NodeRef
        {
            const KeyT* pFirst;
            const ValT* pSecond;

            NodeRef(const KeyT& f, const ValT& s) : pFirst(&f), pSecond(&s) {}

            UPInt GetHash() const { return HashT()(*pFirst); }
            operator const KeyT&() const { return *pFirst; }
        };

        template <class QueryT>
        bool operator==(const QueryT& src) const { return First == src; }

        UPInt GetHash() const { return HashT()(First); }

        void operator=(const NodeRef& src)
        {
            First = *src.pFirst;
            Second = *src.pSecond;
        }

        template <class QueryT>
        static UPInt CalcHash(const QueryT& data) { return HashT()(data); }

        struct NodeHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return data.GetHash(); }
        };
        struct NodeAltHashF
        {
            template <class QueryT>
            UPInt operator()(const QueryT& data) const { return HashNode<KeyT, ValT, HashT>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template, the chained table entry)
    template <class ValT, class HashT>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashT()(Value) & maskValue; }

        SPInt NextInChain;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, members pTable, Set, findIndexCore, add)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        EntryT& E(UPInt index) const
        {
            return *(((EntryT*)(pTable + 1)) + index);
        }

    private:
        template <class QueryT>
        SPInt findIndexCore(const QueryT& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const EntryT* e = &E(index);

            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;

            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;

                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;

                e = &E(index);
            }
            return -1;
        }

        template <class QueryT>
        void add(void* pmemAddr, const QueryT& key, UPInt hashValue);

    public:
        template <class RefT>
        void Set(void* pmemAddr, const RefT& key)
        {
            UPInt hashValue = HashT()(key);
            SPInt index = (SPInt)-1;

            if (pTable != 0)
                index = findIndexCore(key, hashValue & pTable->SizeMask);

            if (index >= 0)
            {
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;
    };

    typedef HashNode<GFx::ASString, GFx::AS3::Value, GFx::ASStringHashFunctor> ValueNode;
    typedef HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
        AllocatorLH<GFx::ASString, 324>, HashsetNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueSetBase;

    template void ValueSetBase::Set<ValueNode::NodeRef>(void*, const ValueNode::NodeRef&);
}
}   // namespace ns_Scaleform_HashSetBase_Set_ASString_ASStringHashFunctor

// @f4 0x1420546f0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_Instances {
struct SPtr { void* pObject; };
struct Entry {
    int64_t nextInChain;
    uint64_t cachedHash;
    SPtr value;
};
struct Table { uint64_t entryCount; uint64_t sizeMask; Entry entries[1]; };
extern "C" {
void Scaleform_GFx_AS3_SPtr_operator_assign_GlobalObjectScript(SPtr* dst, const SPtr& src);
void Scaleform_HashSetBase_add_GlobalObjectScript(void* self, void* pmemAddr, const SPtr& key, uint64_t hash);
}
static inline uint64_t FixedHash8(const void* data) {
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t size = 8;
    uint64_t h = 5381;
    while (size) {
        --size;
        h = ((h << 16) + (h << 6) - h) + p[size];
    }
    return h;
}
struct Scaleform_HashSetBase {
    Table* pTable;
    int64_t FindIndexCore(const SPtr& key, uint64_t hashValue) const {
        if (!pTable) return -1;
        uint64_t index = hashValue;
        const Entry* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value.pObject == key.pObject) return static_cast<int64_t>(index);
            index = static_cast<uint64_t>(e->nextInChain);
            if (index == static_cast<uint64_t>(-1)) return -1;
            e = &pTable->entries[index];
        }
    }
    void Set(void* pmemAddr, const SPtr& key);
};
// src: PC_PDB_2019 0x1420546f0
void Scaleform_HashSetBase::Set(void* pmemAddr, const SPtr& key) {
    uint64_t hashValue = FixedHash8(&key);
    if (pTable != 0) {
        int64_t index = FindIndexCore(key, hashValue & pTable->sizeMask);
        if (index >= 0) {
            Scaleform_GFx_AS3_SPtr_operator_assign_GlobalObjectScript(&pTable->entries[index].value, key);
            return;
        }
    }
    Scaleform_HashSetBase_add_GlobalObjectScript(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_Instances

// @f4 0x1420547c0  Scaleform/gfx/as3/as3_value.h:2540
namespace ns_Scaleform_Alg_Swap_Scaleform_GFx_AS3_Value {
// src: Scaleform/GFx/AS3/AS3_All.cpp
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                union Extra
                {
                    uint64_t uiValue;
                    void* pvValue;
                };

                union VU
                {
                    uint64_t auValue[2];
                    void* apvValue[2];
                };

                Value()
                {
                }

                Value(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;

                }

                Value& operator=(const Value& r)
                {
                    Flags = r.Flags;
                    Bonus = r.Bonus;
                    value = r.value;

                    return *this;
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }

    namespace Alg
    {
        template <class T>
        void Swap(T& l, T& r)
        {
            T t = r;
            r = l;
            l = t;
        }
    }
}

// src: PC_PDB_2019 0x1420547c0
template void Scaleform::Alg::Swap<Scaleform::GFx::AS3::Value>(Scaleform::GFx::AS3::Value& l,
                                                                Scaleform::GFx::AS3::Value& r);
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_GFx_AS3_Value

// @f4 0x142054810  Scaleform/gfx/as3/as3_codeexecute.h:61
namespace ns_Scaleform_GFx_AS3_ToType_long {
struct Value
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern unsigned char Scaleform_GFx_AS3_ToType_long_tmp[];

uint8_t* Scaleform_GFx_AS3_Value_Convert2Int32(void* object, uint32_t* result, uint32_t* out);
void Scaleform_GFx_AS3_Value_SetSInt32(void* object, uint32_t value);

uint8_t* Scaleform_GFx_AS3_ToType_long(Value* v, uint8_t* flag)
{
    int success = 0;
    uint32_t result = 0;
    uint32_t out;

    if (*flag != 0)
    {
        uint8_t* status = Scaleform_GFx_AS3_Value_Convert2Int32(v, &result, &out);
        if (*status != 0)
        {
            Scaleform_GFx_AS3_Value_SetSInt32(v, out);
            success = 1;
        }
    }

    *flag = success;
    return *flag ? &v->unknown010 : Scaleform_GFx_AS3_ToType_long_tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_ToType_long

// @f4 0x142054880  Scaleform/gfx/as3/as3_codeexecute.h:70
namespace ns_Scaleform_GFx_AS3_ToType_unsigned_long {
struct Value
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern unsigned char Scaleform_GFx_AS3_ToType_unsigned_long_tmp[];

uint8_t* Scaleform_GFx_AS3_Value_Convert2UInt32(void* object, uint32_t* result, uint32_t* out);
void Scaleform_GFx_AS3_Value_SetUInt32(void* object, uint32_t value);

uint8_t* Scaleform_GFx_AS3_ToType_unsigned_long(Value* v, uint8_t* flag)
{
    int success = 0;
    uint32_t result = 0;
    uint32_t out;

    if (*flag != 0)
    {
        uint8_t* status = Scaleform_GFx_AS3_Value_Convert2UInt32(v, &result, &out);
        if (*status != 0)
        {
            Scaleform_GFx_AS3_Value_SetUInt32(v, out);
            success = 1;
        }
    }

    *flag = success;
    return *flag ? &v->unknown010 : Scaleform_GFx_AS3_ToType_unsigned_long_tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_ToType_unsigned_long

// @f4 0x1420548f0  Scaleform/gfx/as3/as3_codeexecute.h:79
struct Result_Scaleform_GFx_AS3_ToType_double {
    uint32_t valid;
};

extern "C" uint8_t Scaleform_GFx_AS3_ToType_double_tmp[];

struct Owner_Scaleform_GFx_AS3_ToType_double {
    void* vtable;
    void* Bonus;
    uint8_t member10;
};

void Scaleform_GFx_AS3_Value_Convert2NumberInline(Owner_Scaleform_GFx_AS3_ToType_double* self, Result_Scaleform_GFx_AS3_ToType_double* res, double* value);
void Scaleform_GFx_AS3_Value_SetNumber(Owner_Scaleform_GFx_AS3_ToType_double* self, double value);

uint8_t* Scaleform_GFx_AS3_ToType_double(Owner_Scaleform_GFx_AS3_ToType_double* self, uint8_t* flag) {
    uint32_t ok = 0;
    Result_Scaleform_GFx_AS3_ToType_double res;
    double value;
    res.valid = 0;
    if (*flag) {
        Scaleform_GFx_AS3_Value_Convert2NumberInline(self, &res, &value);
        if ((uint8_t)res.valid) {
            Scaleform_GFx_AS3_Value_SetNumber(self, value);
            ok = 1;
        }
    }
    *flag = (uint8_t)ok;
    if ((uint8_t)ok) {
        return &self->member10;
    }
    return Scaleform_GFx_AS3_ToType_double_tmp;
}

// @f4 0x142054970  Scaleform/gfx/as3/as3_codeexecute.h:47
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* self);
extern "C" void Scaleform_GFx_AS3_Value_SetBool(void* self, uint8_t flag);
extern "C" char Scaleform_GFx_AS3_ToType_bool_tmp;

extern "C" char* Scaleform_GFx_AS3_ToType_bool(void* self, uint8_t* flag)
{
    if (*flag != 0) {
        bool result = Scaleform_GFx_AS3_Value_Convert2Boolean(self);
        Scaleform_GFx_AS3_Value_SetBool(self, static_cast<uint8_t>(result));
        return reinterpret_cast<char*>(self) + 0x10;
    }
    return &Scaleform_GFx_AS3_ToType_bool_tmp;
}

// @f4 0x1420549d0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct Ptr {
    ASStringNode* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(ASStringNode* p) {
        if (p) { ++p->RefCount; }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { ++o.pObject->RefCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        ASStringNode* p = pObject;
        if (p && --p->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { ++o.pObject->RefCount; }
        ASStringNode* old = pObject;
        if (old && --old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(ASStringNode* p) {
        if (p) { ++p->RefCount; }
        ASStringNode* old = pObject;
        if (old && --old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = p;
        return *this;
    }
};

struct Scaleform_HashSetBase_TableType {
    intptr_t EntryCount;
    Ptr SizeMask;

    __forceinline Scaleform_HashSetBase_TableType(const Scaleform_HashSetBase_TableType& e) : EntryCount(e.EntryCount), SizeMask(e.SizeMask) {}
    template<class K>
    __forceinline Scaleform_HashSetBase_TableType(const K& k, intptr_t next) : EntryCount(next), SizeMask(k) {}
    __forceinline bool IsEmpty() const { return EntryCount == -2; }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Scaleform_HashSetBase_TableType& E(uintptr_t index) {
        return *(((Scaleform_HashSetBase_TableType*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, ASStringNode* const& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x1420549d0
void HashSetBase::add(void* pmemAddr, ASStringNode* const& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Scaleform_HashSetBase_TableType* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Scaleform_HashSetBase_TableType(Ptr(key), -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Scaleform_HashSetBase_TableType* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->SizeMask.pObject->HashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Scaleform_HashSetBase_TableType(*naturalEntry);
            naturalEntry->SizeMask = key;
            naturalEntry->EntryCount = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->SizeMask.pObject->HashFlags & pTable->SizeMask);
            for (;;) {
                Scaleform_HashSetBase_TableType* e = &E((uintptr_t)collidedIndex);
                if (e->EntryCount == index) {
                    new (blankEntry) Scaleform_HashSetBase_TableType(*naturalEntry);
                    e->EntryCount = blankIndex;
                    break;
                }
                collidedIndex = e->EntryCount;
            }
            naturalEntry->SizeMask = key;
            naturalEntry->EntryCount = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All

// @f4 0x142054ba0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_GASRefCountBase_Object {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(const void* p);
void* __fastcall Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(void* self, void* p);
}

namespace Scaleform {

struct RefBase {
    uint8_t pad00[0x20];
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if (((size_t)this & 1) == 0) {
            uint32_t r = RefCount;
            if ((r & 0x3fffff) != 0) {
                RefCount = r - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
            }
        }
    }
};

struct SPtr {
    RefBase* pObject;
    SPtr(RefBase* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            pObject->Release();
        }
    }
    void operator=(RefBase* p) { Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(this, p); }
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    SPtr Value;
    Entry(const SPtr& v, intptr_t next) : NextInChain(next), Value(v) {}
    Entry(const Entry& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, RefBase* const& key, size_t hashValue);
};

// Inserts a GC smart pointer cached entry into the coalesced hash set.
// src: PC_PDB_2019 0x142054ba0
void HashSetBase::add(void* pmemAddr, RefBase* const& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        new (pe) Entry(SPtr(key), -1);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->Value = key;
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->Value = key;
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_GASRefCountBase_Object

// @f4 0x142054d80  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_int_AutoPtr_AS3_All {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_AutoPtr(void* self, void* pmemAddr);
void __fastcall Scaleform_AutoPtr_operator_assign_WeakPtr(void* dst, const void* src);
}

namespace Scaleform {

struct LocalAutoPtr {
    void* pObject;
    mutable bool Owner;
    LocalAutoPtr(const LocalAutoPtr& o) : pObject(0) {
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void Construct(const LocalAutoPtr& o) {
        pObject = 0;
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void operator=(const LocalAutoPtr& o) {
        Scaleform_AutoPtr_operator_assign_WeakPtr(this, &o);
    }
};

struct HashNode {
    int32_t First;
    LocalAutoPtr Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts an integer-keyed AutoPtr entry into the coalesced hash set.
// src: PC_PDB_2019 0x142054d80
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_AutoPtr(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = key.First;
        pe->Value.Second.Construct(key.Second);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry* pblank = &E(blankIndex);
    size_t naturalIndex = (size_t)(intptr_t)pe->Value.First & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry(*pe);
        pe->Value.First = key.First;
        pe->Value.Second = key.Second;
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->Value.First = key.First;
        pe->Value.Second = key.Second;
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_int_AutoPtr_AS3_All

// @f4 0x142054f10  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All {
struct Scaleform_GFx_AS3_InstanceTraits_Function {
    unsigned long long field_00;
    unsigned long long field_08;
    unsigned long long field_10;
    unsigned long long field_18;
    unsigned int RefCount;
};

struct Scaleform_HashNode {
    int First;
    Scaleform_GFx_AS3_InstanceTraits_Function* Second;
};

struct Entry {
    unsigned long long next;
    unsigned long long key;
    Scaleform_HashNode value;
};

struct TableData {
    unsigned long long counter;
    unsigned long long mask;
    Entry entries[1];
};

struct Scaleform_HashSetBase {
    TableData* pTable;
};

void Scaleform_HashSetBase_CheckExpand_Function(Scaleform_HashSetBase* table);
void Scaleform_HashNode_operator_assign_ulong_AS3_All(Scaleform_HashNode* destination, const Scaleform_HashNode* source);

inline void CopyValue(Scaleform_HashNode* destination, const Scaleform_HashNode* source)
{
    destination->First = source->First;
    destination->Second = source->Second;
    if (destination->Second)
        destination->Second->RefCount = (destination->Second->RefCount + 1) & 0x8FBFFFFF;
}

// Inserts a value at the bucket for an index, relocating the occupant to a free slot when needed.
void Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All(Scaleform_HashSetBase* table, void* pmemAddr, Scaleform_HashNode* value, unsigned long long hashValue)
{
    Scaleform_HashSetBase_CheckExpand_Function(table);
    hashValue &= table->pTable->mask;
    ++table->pTable->counter;
    TableData* data = table->pTable;
    Entry* node = &data->entries[hashValue];
    unsigned long long next = node->next;
    if (next == 0xFFFFFFFFFFFFFFFEull) {
        node->next = 0xFFFFFFFFFFFFFFFFull;
        CopyValue(&node->value, value);
    } else {
        unsigned long long mask = data->mask;
        unsigned long long freeIndex = hashValue;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (data->entries[freeIndex].next != 0xFFFFFFFFFFFFFFFEull);
        Entry* freeSlot = &data->entries[freeIndex];
        if (node->key == hashValue) {
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            Scaleform_HashNode_operator_assign_ulong_AS3_All(&node->value, value);
            node->next = freeIndex;
        } else {
            Entry* previous = &data->entries[node->key];
            while (previous->next != hashValue)
                previous = &data->entries[previous->next];
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            previous->next = freeIndex;
            Scaleform_HashNode_operator_assign_ulong_AS3_All(&node->value, value);
            node->next = 0xFFFFFFFFFFFFFFFFull;
        }
    }
    node->key = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All

// @f4 0x142055090  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All {
// Open-addressing hash set of AS3 string nodes.
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pNext;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct Scaleform_HashNode
{
    ASStringNode* First;
    __int64 Second;
};

struct AS3StringSetEntry
{
    unsigned __int64 HashKey;
    Scaleform_HashNode Value;
};

struct AS3StringSetTable
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    AS3StringSetEntry Entries[1];
};

struct Scaleform_HashSetBase
{
    AS3StringSetTable* pTable;
};

const unsigned __int64 kEmptyHashKey = (unsigned __int64)-2;
const unsigned __int64 kLastHashKey = (unsigned __int64)-1;

void Scaleform_HashSetBase_CheckExpand_int64(Scaleform_HashSetBase* set, const void* pmemAddr);  // HashSetBase::CheckExpand  // src: PDB 1.10.155

// Scaleform::HashSetBase<...>::add  // src: PDB 1.10.155
void Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All(Scaleform_HashSetBase* set, const void* pmemAddr, const Scaleform_HashNode* key,
                   unsigned __int64 hashValue)
{
    Scaleform_HashSetBase_CheckExpand_int64(set, pmemAddr);

    hashValue &= set->pTable->SizeMask;
    ++set->pTable->EntryCount;
    AS3StringSetTable* pTable = set->pTable;

    if (pTable->Entries[hashValue].HashKey == kEmptyHashKey)
    {
        pTable->Entries[hashValue].HashKey = kLastHashKey;
        pTable->Entries[hashValue].Value.First = key->First;
        pTable->Entries[hashValue].Value.Second = key->Second;
        return;
    }

    unsigned __int64 sizeMask = pTable->SizeMask;
    unsigned __int64 next = hashValue;
    do
        next = sizeMask & (next + 1);
    while (pTable->Entries[next].HashKey != kEmptyHashKey);

    AS3StringSetEntry* pnext = &pTable->Entries[next];
    unsigned __int64 owner = (unsigned __int64)pTable->Entries[hashValue].Value.First->HashFlags & sizeMask;
    if (owner == hashValue)
    {
        if (pnext)
        {
            pnext->HashKey = pTable->Entries[hashValue].HashKey;
            pnext->Value.First = pTable->Entries[hashValue].Value.First;
            pnext->Value.Second = pTable->Entries[hashValue].Value.Second;
        }
        pTable->Entries[hashValue].Value.First = key->First;
        pTable->Entries[hashValue].Value.Second = key->Second;
        pTable->Entries[hashValue].HashKey = next;
    }
    else
    {
        AS3StringSetEntry* pprev = &pTable->Entries[owner];
        while (pprev->HashKey != hashValue)
            pprev = &pTable->Entries[pprev->HashKey];
        if (pnext)
        {
            pnext->HashKey = pTable->Entries[hashValue].HashKey;
            pnext->Value.First = pTable->Entries[hashValue].Value.First;
            pnext->Value.Second = pTable->Entries[hashValue].Value.Second;
        }
        pprev->HashKey = next;
        pTable->Entries[hashValue].Value.First = key->First;
        pTable->Entries[hashValue].Value.Second = key->Second;
        pTable->Entries[hashValue].HashKey = kLastHashKey;
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All

// @f4 0x1420551d0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx { namespace AS3 {
class GASRefCountBase {};
class WeakProxy {};
}}

typedef GFx::AS3::GASRefCountBase* KeyT;
typedef GFx::AS3::WeakProxy* SecT;
typedef HashNode<KeyT, SecT, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420551d0
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All

// @f4 0x142055310  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_MovieDefImpl_AS3_All {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_MovieDefImpl(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_GFx_Resource_Release(void* p);
void* __fastcall Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All(void* dst, const void* src);
}

namespace Scaleform {

struct Val {
    void* pObject;
    uint32_t UseCnt;
    void Construct(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        pObject = src.pObject;
        UseCnt = src.UseCnt;
    }
    void operator=(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        if (pObject) {
            Scaleform_GFx_Resource_Release(pObject);
        }
        pObject = src.pObject;
        UseCnt = src.UseCnt;
    }
};

struct HashNode {
    void* First;
    Val Second;
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) {
        Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All(this, &o);
    }
    void SetValue(const HashNode& k) {
        Value.First = k.First;
        Value.Second = k.Second;
    }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts a pointer-keyed refcounted value entry into the coalesced hash set.
// src: PC_PDB_2019 0x142055310
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_MovieDefImpl(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = key.First;
        pe->Value.Second.Construct(key.Second);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = (size_t)pe->Value.First & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_MovieDefImpl_AS3_All

// @f4 0x142055630  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_3 {
namespace Scaleform
{
struct Namespace  // src: PDB 1.10.155
{
    char pad[0x20];        // 0x00
    unsigned int RefCount; // 0x20
};

struct HashNode  // src: PDB 1.10.155
{
    unsigned __int64 NsInd;      // 0x00
    unsigned __int64 NextMnInd;  // 0x08
    Namespace* pObject;          // 0x10
};  // 0x18

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;  // 0x00
    unsigned __int64 SizeMask;    // 0x08
};  // 0x10

struct EntryTail  // the three fields between the chain link and the object pointer
{
    unsigned __int64 HashValue;
    unsigned __int64 NsInd;
    unsigned __int64 NextMnInd;
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

extern "C" void Scaleform_HashSetBase_CheckExpand_AbcMultinameHash(Scaleform::HashSetBase* set, void* pmemAddr);  // HashSetBase::CheckExpand  // src: PDB 1.10.155
extern "C" void Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All(Scaleform::HashNode* dst, const Scaleform::HashNode& src);  // HashNode::operator=  // src: PDB 1.10.155

// Scaleform::HashSetBase<...>::add  // src: PC_PDB_2019 0x142055630
void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_2(Scaleform::HashSetBase* self, void* pmemAddr,
                   const Scaleform::HashNode& key, unsigned __int64 hashValue)
{
    Scaleform_HashSetBase_CheckExpand_AbcMultinameHash(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;
    Scaleform::TableType* pTable = self->pTable;

    unsigned __int64* v10 = &pTable[1].EntryCount + 5 * hashValue;
    unsigned __int64 v9 = v10[0];

    if (v9 == (unsigned __int64)-2)
    {
        v10[0] = (unsigned __int64)-1;
        v10[2] = key.NsInd;
        v10[3] = key.NextMnInd;
        Scaleform::Namespace* pObject = key.pObject;
        v10[4] = (unsigned __int64)pObject;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    }
    else
    {
        unsigned __int64 v12 = hashValue;
        do
            v12 = pTable->SizeMask & (v12 + 1);
        while (*(&pTable[1].EntryCount + 5 * v12) != (unsigned __int64)-2);

        unsigned __int64* v13 = &pTable[2 * v12 + 1].EntryCount + v12;
        unsigned __int64 v14 = v10[1];
        if (v14 == hashValue)
        {
            if (v13 != nullptr)
            {
                v13[0] = v9;
                *(Scaleform::EntryTail*)(v13 + 1) = *(Scaleform::EntryTail*)(v10 + 1);
                Scaleform::Namespace* pObject = (Scaleform::Namespace*)v10[4];
                v13[4] = (unsigned __int64)pObject;
                if (pObject != nullptr)
                    pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
            }
            Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All((Scaleform::HashNode*)&v10[2], key);
            v10[0] = v12;
        }
        else
        {
            unsigned __int64* i = &pTable[2 * v14 + 1].EntryCount + v14;
            while (*i != hashValue)
                i = &pTable[2 * *i + 1].EntryCount + *i;
            if (v13 != nullptr)
            {
                v13[0] = v9;
                *(Scaleform::EntryTail*)(v13 + 1) = *(Scaleform::EntryTail*)(v10 + 1);
                Scaleform::Namespace* pObject = (Scaleform::Namespace*)v10[4];
                v13[4] = (unsigned __int64)pObject;
                if (pObject != nullptr)
                    pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
            }
            i[0] = v12;
            Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All((Scaleform::HashNode*)&v10[2], key);
            v10[0] = (unsigned __int64)-1;
        }
    }
    v10[1] = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_3

// @f4 0x1420557e0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_4 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct Namespace {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct GCPtr {
    Namespace* pObject;

    GCPtr(const GCPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyValue {
    ASString Name;
    GCPtr pNs;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    uint64_t Second;

    void operator=(const HashNode& src)
    {
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(&First, &src.First);
        Second = src.Second;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct Scaleform_HashSetBase {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_CheckExpand_ClassTraits(Scaleform_HashSetBase* self, void* pmemAddr);   // HashSetBase::checkExpand

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_3(Scaleform_HashSetBase* self, void* pmemAddr, const HashNode& key, uint64_t hashValue)
{
    Scaleform_HashSetBase_CheckExpand_ClassTraits(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_4

// @f4 0x1420559b0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_5 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct Namespace {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct GCPtr {
    Namespace* pObject;

    GCPtr(const GCPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyValue {
    ASString Name;
    GCPtr pNs;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    bool Second;

    void operator=(const HashNode& src)
    {
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(&First, &src.First);
        Second = src.Second;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct Scaleform_HashSetBase {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_CheckExpand_MultinameHash_bool(Scaleform_HashSetBase* self, void* pmemAddr);   // HashSetBase::checkExpand

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_4(Scaleform_HashSetBase* self, void* pmemAddr, const HashNode& key, uint64_t hashValue)
{
    Scaleform_HashSetBase_CheckExpand_MultinameHash_bool(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_5

// @f4 0x142055b80  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct Ptr {
    ASStringNode* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(ASStringNode* p) {
        if (p) { ++p->RefCount; }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { ++o.pObject->RefCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        ASStringNode* p = pObject;
        if (p && --p->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { ++o.pObject->RefCount; }
        ASStringNode* old = pObject;
        if (old && --old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(ASStringNode* p) {
        if (p) { ++p->RefCount; }
        ASStringNode* old = pObject;
        if (old && --old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = p;
        return *this;
    }
};

struct HashNode {
    Ptr First;
    uint32_t Second;
    __forceinline HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode& operator=(const HashNode& o) {
        First = o.First;
        Second = o.Second;
        return *this;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const HashNode& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142055b80
void HashSetBase::add(void* pmemAddr, const HashNode& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.First.pObject->HashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pObject->HashFlags & pTable->SizeMask);
            for (;;) {
                Entry* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All

// @f4 0x142055d70  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_MovieImpl(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct LocalASString {
    ASStringNode* pNode;
    LocalASString(const LocalASString& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const LocalASString& o) {
        ASStringNode* n = o.pNode;
        n->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = n;
    }
};

struct HashNode {
    LocalASString First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const HashNode& o) {
        First = o.First;
        Second = o.Second;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const HashNode& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts an ASString-keyed node into the coalesced hash set.
// src: PC_PDB_2019 0x142055d70
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_MovieImpl(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.First.pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = key.Second;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All

// @f4 0x142056060  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_6 {
struct Scaleform_GFx_AS3_InstanceTraits_Traits {
    unsigned long long field_00;
    unsigned long long field_08;
    unsigned long long field_10;
    unsigned long long field_18;
    unsigned int RefCount;
};

struct Scaleform_HashNode {
    int First;
    Scaleform_GFx_AS3_InstanceTraits_Traits* Second;
};

struct Entry {
    unsigned long long next;
    unsigned long long key;
    Scaleform_HashNode value;
};

struct TableData {
    unsigned long long counter;
    unsigned long long mask;
    Entry entries[1];
};

struct Scaleform_HashSetBase {
    TableData* pTable;
};

void Scaleform_HashSetBase_CheckExpand_Abc(Scaleform_HashSetBase* table);
void Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All(Scaleform_HashNode* destination, const Scaleform_HashNode* source);

inline void CopyValue(Scaleform_HashNode* destination, const Scaleform_HashNode* source)
{
    destination->First = source->First;
    destination->Second = source->Second;
    if (destination->Second)
        destination->Second->RefCount = (destination->Second->RefCount + 1) & 0x8FBFFFFF;
}

// Inserts a value at the bucket for an index, relocating the occupant to a free slot when needed.
void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_5(Scaleform_HashSetBase* table, void* pmemAddr, Scaleform_HashNode* value, unsigned long long hashValue)
{
    Scaleform_HashSetBase_CheckExpand_Abc(table);
    hashValue &= table->pTable->mask;
    ++table->pTable->counter;
    TableData* data = table->pTable;
    Entry* node = &data->entries[hashValue];
    unsigned long long next = node->next;
    if (next == 0xFFFFFFFFFFFFFFFEull) {
        node->next = 0xFFFFFFFFFFFFFFFFull;
        CopyValue(&node->value, value);
    } else {
        unsigned long long mask = data->mask;
        unsigned long long freeIndex = hashValue;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (data->entries[freeIndex].next != 0xFFFFFFFFFFFFFFFEull);
        Entry* freeSlot = &data->entries[freeIndex];
        if (node->key == hashValue) {
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All(&node->value, value);
            node->next = freeIndex;
        } else {
            Entry* previous = &data->entries[node->key];
            while (previous->next != hashValue)
                previous = &data->entries[previous->next];
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            previous->next = freeIndex;
            Scaleform_HashNode_operator_assign_GFx_AS3_Abc_AS3_All(&node->value, value);
            node->next = 0xFFFFFFFFFFFFFFFFull;
        }
    }
    node->key = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_6

// @f4 0x1420561e0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_int_AutoPtr_AS3_All_2 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_AutoPtr(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_AutoPtr_operator_assign_WeakPtr(void* dst, const void* src);
}

namespace Scaleform {

struct LocalAutoPtr {
    void* pObject;
    mutable bool Owner;
    LocalAutoPtr(const LocalAutoPtr& o) : pObject(0) {
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void Construct(const LocalAutoPtr& o) {
        pObject = 0;
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void operator=(const LocalAutoPtr& o) {
        Scaleform_AutoPtr_operator_assign_WeakPtr(this, &o);
    }
};

struct NodeRef {
    const int32_t* pFirst;
    const LocalAutoPtr* pSecond;
};
struct HashNode {
    int32_t First;
    LocalAutoPtr Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts an integer-keyed AutoPtr entry into the coalesced hash set.
// src: PC_PDB_2019 0x1420561e0
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AutoPtr(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AutoPtr(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = *key.pFirst;
        pe->Value.Second.Construct(*key.pSecond);
        return;
    }
    size_t blankIndex = hashValue;
    do {
        blankIndex = (blankIndex + 1) & pTable->SizeMask;
    } while (E(blankIndex).NextInChain != -2);
    Entry* pblank = &E(blankIndex);
    size_t naturalIndex = (size_t)(intptr_t)pe->Value.First & pTable->SizeMask;
    if (naturalIndex == hashValue) {
        new (pblank) Entry(*pe);
        pe->Value.First = *key.pFirst;
        pe->Value.Second = *key.pSecond;
        pe->NextInChain = (intptr_t)blankIndex;
    } else {
        Entry* pprev = &E(naturalIndex);
        while (pprev->NextInChain != (intptr_t)hashValue) {
            pprev = &E(pprev->NextInChain);
        }
        new (pblank) Entry(*pe);
        pprev->NextInChain = (intptr_t)blankIndex;
        pe->Value.First = *key.pFirst;
        pe->Value.Second = *key.pSecond;
        pe->NextInChain = -1;
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_int_AutoPtr_AS3_All_2

// @f4 0x1420563b0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All_2 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <>
class IdentityHash<int> {
public:
    __forceinline uint64_t operator()(const int& data) const {
        return static_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    void operator=(const NodeRef& src);

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx { namespace AS3 {
template <int SID>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    __forceinline void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    __forceinline void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;
    __forceinline SPtr(T* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    SPtr& SetPtr(T* p);
    __forceinline SPtr& operator=(T* p) { return SetPtr(p); }
    __forceinline ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};
}}

namespace GFx { namespace AS3 { namespace InstanceTraits {
class Function : public RefCountBaseGC<0x148> {};
}}}

typedef HashNode<unsigned long, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Function>, FixedSizeHash<unsigned long> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<unsigned long, 0x154>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420563b0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All_2

// @f4 0x142056570  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All_2 {
extern void Scaleform_HashSetBase_setRawCapacity_int64(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct LocalASStringNode {
    uint8_t pad00[0x1c];
    uint32_t HashFlags;
};

struct NodeRef {
    LocalASStringNode* const* pFirst;
    int64_t const* pSecond;
};

struct HashNode {
    LocalASStringNode* First;
    int64_t Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts an ASStringNode-keyed entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142056570
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_int64(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_int64(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = (size_t)pe->Value.First->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All_2

// @f4 0x142056700  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    __forceinline void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx { namespace AS3 {
class GASRefCountBase {};
class WeakProxy {};
}}

typedef GFx::AS3::GASRefCountBase* KeyT;
typedef GFx::AS3::WeakProxy* SecT;
typedef HashNode<KeyT, SecT, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorGH<KeyT, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x142056700
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7

// @f4 0x142056890  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_MovieDefImpl_AS3_All_2 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_MovieDefImpl(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_GFx_Resource_Release(void* p);
void* __fastcall Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All(void* dst, const void* src);
}

namespace Scaleform {

struct Val {
    void* pObject;
    uint32_t UseCnt;
    void Construct(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        pObject = src.pObject;
        UseCnt = src.UseCnt;
    }
    void operator=(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        if (pObject) {
            Scaleform_GFx_Resource_Release(pObject);
        }
        pObject = src.pObject;
        UseCnt = src.UseCnt;
    }
};

struct NodeRef {
    void* const* pFirst;
    const Val* pSecond;
};
struct HashNode {
    void* First;
    Val Second;
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) {
        Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All(this, &o);
    }
    void SetValue(const NodeRef& k) {
        Value.First = *k.pFirst;
        Value.Second = *k.pSecond;
    }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts a pointer-keyed refcounted value entry into the coalesced hash set.
// src: PC_PDB_2019 0x142056890
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_MovieDefImpl(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_MovieDefImpl(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First = *key.pFirst;
        pe->Value.Second.Construct(*key.pSecond);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = (size_t)pe->Value.First & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_MovieDefImpl_AS3_All_2

// @f4 0x142056a60  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8 {

struct DynAttrsKey
{
    unsigned int Flags;
    unsigned char pad[4];
    ASStringNode* pNode;
};

struct NodeRef
{
    const DynAttrsKey* pFirst;
    const unsigned __int64* pSecond;
};

struct Bucket
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    unsigned __int64 Link;
    unsigned __int64 Hash;
    DynAttrsKey Key;
    unsigned __int64 Value[2];
};

struct Scaleform_HashSetBase
{
    Bucket* pTable;
};

extern "C"
{
    void Scaleform_HashSetBase_setRawCapacity_DynAttrsKey(Scaleform_HashSetBase* self, void* pmemAddr, unsigned __int64 newCapacity);
    void Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(void* dest, const NodeRef* key);
    void Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(void* dest, const DynAttrsKey* src);
    void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* value, const unsigned __int64* src);
    void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);
}

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_6(Scaleform_HashSetBase* self, void* pmemAddr, const NodeRef& key, unsigned __int64 hashValue)
{
    Bucket* pTable = self->pTable;
    if (pTable == nullptr)
    {
        Scaleform_HashSetBase_setRawCapacity_DynAttrsKey(self, pmemAddr, 8);
    }
    else
    {
        unsigned __int64 sizeMask = pTable->SizeMask;
        if (5 * pTable->EntryCount <= 4 * sizeMask + 4)
        {
        }
        else
        {
            Scaleform_HashSetBase_setRawCapacity_DynAttrsKey(self, pmemAddr, 2 * sizeMask + 2);
        }
    }

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;
    Bucket* table = self->pTable;
    unsigned __int64 oldLink = table[hashValue].Link;

    if (oldLink == (unsigned __int64)-2)
    {
        table[hashValue].Link = (unsigned __int64)-1;
        Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(&table[hashValue].Key, &key);
        table[hashValue].Hash = hashValue;
        return;
    }

    unsigned __int64 probe = hashValue;
    do
    {
        probe = (probe + 1) & table->SizeMask;
    } while (table[probe].Link != (unsigned __int64)-2);

    unsigned __int64* freeEntry = &table[probe].Link;

    if (table[hashValue].Hash == hashValue)
    {
        if (freeEntry != nullptr)
        {
            freeEntry[0] = oldLink;
            freeEntry[1] = table[hashValue].Hash;
            Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(freeEntry + 2, &table[hashValue].Key);
        }
        const DynAttrsKey* pFirst = key.pFirst;
        table[hashValue].Key.Flags = pFirst->Flags;
        ASStringNode* pNode = pFirst->pNode;
        ++pNode->RefCount;
        ASStringNode* oldNode = table[hashValue].Key.pNode;
        if (--oldNode->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
        table[hashValue].Key.pNode = pNode;
        Scaleform_GFx_AS3_Value_Assign_AS3_All(table[hashValue].Value, key.pSecond);
        table[hashValue].Link = probe;
        table[hashValue].Hash = hashValue;
    }
    else
    {
        unsigned __int64* chain = &table[table[hashValue].Hash].Link;
        while (*chain != hashValue)
            chain = &table[*chain].Link;
        if (freeEntry != nullptr)
        {
            freeEntry[0] = oldLink;
            freeEntry[1] = table[hashValue].Hash;
            Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(freeEntry + 2, &table[hashValue].Key);
        }
        *chain = probe;
        const DynAttrsKey* pFirst = key.pFirst;
        table[hashValue].Key.Flags = pFirst->Flags;
        ASStringNode* pNode = pFirst->pNode;
        ++pNode->RefCount;
        ASStringNode* oldNode = table[hashValue].Key.pNode;
        if (--oldNode->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
        table[hashValue].Key.pNode = pNode;
        Scaleform_GFx_AS3_Value_Assign_AS3_All(table[hashValue].Value, key.pSecond);
        table[hashValue].Link = (unsigned __int64)-1;
        table[hashValue].Hash = hashValue;
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8

// @f4 0x142056c30  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct Scaleform_GFx_AS3_Instances_fl_Namespace {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace {
    Scaleform_GFx_AS3_Instances_fl_Namespace* pObject;

    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace(const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyPair {
    uint64_t NsInd;
    uint64_t NextMnInd;
};

struct HashNode;
extern void Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All_2(HashNode* self, const void* src);    // HashNode::operator=(const NodeRef&)

struct HashNode {
    KeyPair First;
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace Second;

    struct NodeRef {
        const KeyPair* pFirst;
        const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src) { Scaleform_HashNode_operator_assign_GFx_AS3_AbcMultinameHash_AS3_All_2(this, &src); }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode::NodeRef& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct Scaleform_HashSetBase {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash(Scaleform_HashSetBase* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_7(Scaleform_HashSetBase* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
    }

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9

// @f4 0x142056e20  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_10 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct GCObject {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct GCPtr {
    GCObject* pObject;

    GCPtr(const GCPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyValue {
    ASString Name;
    GCPtr pNs;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    uint64_t Second;

    struct NodeRef {
        const KeyValue* pFirst;
        const uint64_t* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_ClassTraits(&First, src.pFirst);
        Second = *src.pSecond;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode::NodeRef& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct Scaleform_HashSetBase {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_ClassTraits(Scaleform_HashSetBase* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_8(Scaleform_HashSetBase* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_ClassTraits(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_ClassTraits(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
    }

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_10

// @f4 0x142057030  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_11 {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct GCObject {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct GCPtr {
    GCObject* pObject;

    GCPtr(const GCPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

struct KeyValue {
    ASString Name;
    GCPtr pNs;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    bool Second;

    struct NodeRef {
        const KeyValue* pFirst;
        const bool* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_bool(&First, src.pFirst);
        Second = *src.pSecond;
    }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;

    HashEntry(const HashNode::NodeRef& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct Scaleform_HashSetBase {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_MultinameHash_bool(Scaleform_HashSetBase* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_9(Scaleform_HashSetBase* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_MultinameHash_bool(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_MultinameHash_bool(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
    }

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_11

// @f4 0x142057240  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All_2 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct Ptr {
    ASStringNode* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(ASStringNode* p) {
        if (p) { ++p->RefCount; }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { ++o.pObject->RefCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        ASStringNode* p = pObject;
        if (p && --p->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { ++o.pObject->RefCount; }
        ASStringNode* old = pObject;
        if (old && --old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(ASStringNode* p) {
        if (p) { ++p->RefCount; }
        ASStringNode* old = pObject;
        if (old && --old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = p;
        return *this;
    }
};

struct NodeRef {
    const Ptr* pFirst;
    const uint32_t* pSecond;
};
struct HashNode {
    Ptr First;
    uint32_t Second;
    __forceinline HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    __forceinline HashNode(const NodeRef& o) : First(*o.pFirst), Second(*o.pSecond) {}
    __forceinline HashNode& operator=(const NodeRef& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
        return *this;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const NodeRef& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142057240
void HashSetBase::add(void* pmemAddr, const NodeRef& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry(key, -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.First.pObject->HashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pObject->HashFlags & pTable->SizeMask);
            for (;;) {
                Entry* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All_2

// @f4 0x142057420  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All_3 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_MovieImpl(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct LocalASString {
    ASStringNode* pNode;
    LocalASString(const LocalASString& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const LocalASString& o) {
        ASStringNode* n = o.pNode;
        n->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = n;
    }
};

struct LocalNodeRef {
    const LocalASString* pFirst;
    void* const* pSecond;
};

struct HashNode {
    LocalASString First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const LocalNodeRef& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const LocalNodeRef& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const LocalNodeRef& key, size_t hashValue);
};

// Inserts an ASString-keyed NodeRef into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142057420
void HashSetBase::add(void* pmemAddr, const LocalNodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_MovieImpl(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_MovieImpl(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.pFirst->pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = *key.pSecond;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All_3

// @f4 0x1420577a0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_12 {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <>
class IdentityHash<int> {
public:
    __forceinline uint64_t operator()(const int& data) const {
        return static_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = reinterpret_cast<const uint8_t*>(&data);
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    __forceinline HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    void operator=(const NodeRef& src);

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx { namespace AS3 {
template <int SID>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    __forceinline void AddRef() const {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }
    __forceinline void Release() const {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;
    __forceinline SPtr(T* p) : pObject(p) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    __forceinline SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    SPtr& SetPtr(T* p);
    __forceinline SPtr& operator=(T* p) { return SetPtr(p); }
    __forceinline ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }
};
}}

namespace GFx { namespace AS3 {
namespace Abc { class MbiInd { public: int32_t v; }; }
namespace InstanceTraits {
class Traits : public RefCountBaseGC<0x148> {};
}
}}

typedef GFx::AS3::Abc::MbiInd KeyT;
typedef HashNode<KeyT, GFx::AS3::SPtr<GFx::AS3::InstanceTraits::Traits>, FixedSizeHash<KeyT> > ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<KeyT, 0x154>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1420577a0
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_12

// @f4 0x142057960  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All_2 {
// CheckExpand for the string-node hash set.
void Scaleform_HashSetBase_CheckExpand_HashsetEntry(void* aSet, void* aMem);

// Scaleform::GFx::ASStringNode layout used by the hash table.
struct ASStringNode  // src: PDB 1.10.155
{
    char pad[0x18];
    int RefCount;            // 0x18
    unsigned int HashFlags;  // 0x1c
};

struct Scaleform_Ptr_Scaleform_GFx_ASStringNode  // src: PDB 1.10.155
{
    ASStringNode* pObject;  // 0x00
};

struct HashEntry  // src: PDB 1.10.155
{
    long long Next;          // 0x00 - chain link, -2 empty, -1 end
    ASStringNode* pObject;   // 0x08
};

struct HashSetTable  // src: PDB 1.10.155
{
    long long EntryCount;    // 0x00
    long long SizeMask;      // 0x08
    HashEntry Entries[1];    // 0x10
};

struct Scaleform_HashSetBase  // src: PDB 1.10.155
{
    HashSetTable* pTable;    // 0x00
};

// Releases a string node when its reference count reaches zero.
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* aNode);

// Scaleform::HashSetBase<...>::add<Scaleform::Ptr<ASStringNode> >  // src: PDB 1.10.155
void Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All_2(Scaleform_HashSetBase* aSet, void* pmemAddr, const Scaleform_Ptr_Scaleform_GFx_ASStringNode* key, unsigned __int64 hashValue)
{
    Scaleform_HashSetBase*& setRef = aSet;
    HashSetTable*& pTable = aSet->pTable;
    Scaleform_HashSetBase_CheckExpand_HashsetEntry(setRef, pmemAddr);

    hashValue = pTable->SizeMask & hashValue;
    ++pTable->EntryCount;

    HashEntry* entry = &pTable->Entries[hashValue];
    long long oldLink = entry->Next;
    pTable = aSet->pTable;

    if (oldLink == -2)
    {
        entry->Next = -1;
        if (key->pObject)
            ++key->pObject->RefCount;
        ASStringNode*& slot = entry->pObject;
        slot = key->pObject;
    }
    else
    {
        unsigned long long probe = hashValue;
        long long sizeMask = pTable->SizeMask;
        do
        {
            probe = sizeMask & (probe + 1);
        } while (pTable->Entries[probe].Next != -2);

        long long home = (unsigned int)entry->pObject->HashFlags & sizeMask;
        HashEntry* freeEntry = &pTable->Entries[probe];
        if (home == (long long)hashValue)
        {
            if (freeEntry)
            {
                freeEntry->Next = oldLink;
                if (entry->pObject)
                    ++entry->pObject->RefCount;
                freeEntry->pObject = entry->pObject;
            }
            if (key->pObject)
                ++key->pObject->RefCount;
            ASStringNode* oldNode = entry->pObject;
            if (oldNode)
            {
                if (--oldNode->RefCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
            }
            ASStringNode*& slot = entry->pObject;
            slot = key->pObject;
            entry->Next = probe;
        }
        else
        {
            HashEntry* chain = &pTable->Entries[home];
            while (chain->Next != (long long)hashValue)
                chain = &pTable->Entries[chain->Next];
            if (freeEntry)
            {
                freeEntry->Next = oldLink;
                if (entry->pObject)
                    ++entry->pObject->RefCount;
                freeEntry->pObject = entry->pObject;
            }
            chain->Next = probe;
            ASStringNode*& oldNode = entry->pObject;
            if (key->pObject)
                ++key->pObject->RefCount;
            if (oldNode)
            {
                ASStringNode* releasing = oldNode;
                if (--oldNode->RefCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(releasing);
            }
            ASStringNode*& slot = entry->pObject;
            slot = key->pObject;
            entry->Next = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_Ptr_GFx_ASStringNode_AS3_All_2

// @f4 0x142057ae0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_SPtr_GASRefCountBase {
namespace Scaleform {

struct GASRefCountBase {
    void* __vftable;    // 0x00
    char pad_0[0x18];
    uint32_t RefCount;  // 0x20
};

template <typename T>
struct SPtr {
    T* pObject;
};

struct TableType {
    uint64_t EntryCount;   // 0x00
    uint64_t SizeMask;     // 0x08
};

struct HashSetGAS {
    TableType* pTable;     // 0x00
};

}  // namespace Scaleform

extern "C" void Scaleform_HashSetBase_CheckExpand_SPtr_GASRefCountBase(void* thisPtr, void* pmemAddr);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_AS3_All(Scaleform::SPtr<Scaleform::GASRefCountBase>* dest,
                              const Scaleform::SPtr<Scaleform::GASRefCountBase>* src);

// src: PDB 1.10.155
// Scaleform::HashSetBase<...>::add (instantiation for SPtr<GASRefCountBase>)
// An entry is 24 bytes: {next (-2 empty, -1 chain end, else bucket), hash, value}.
void Scaleform_HashSetBase_add_SPtr_GASRefCountBase(Scaleform::HashSetGAS* self, void* pmemAddr, const Scaleform::SPtr<Scaleform::GASRefCountBase>* key, uint64_t hashValue)
{
    using namespace Scaleform;

    Scaleform_HashSetBase_CheckExpand_SPtr_GASRefCountBase(self, pmemAddr);

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;

    TableType* pTable = self->pTable;
    uint64_t v9 = *(&pTable[1].EntryCount + 3 * hashValue);
    uint64_t* v10 = &pTable[1].EntryCount + 3 * hashValue;

    if (v9 == (uint64_t)-2) {
        v10[0] = (uint64_t)-1;
        GASRefCountBase* pObject = key->pObject;
        v10[2] = (uint64_t)pObject;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;
    } else {
        uint64_t v12 = hashValue;
        do
            v12 = pTable->SizeMask & (v12 + 1);
        while (*(&pTable[1].EntryCount + 3 * v12) != (uint64_t)-2);

        uint64_t* v13 = &pTable[v12 + 1].EntryCount + v12;
        uint64_t v14 = v10[1];
        if (v14 == hashValue) {
            if (v13 != nullptr) {
                v13[0] = v9;
                v13[1] = v10[1];
                GASRefCountBase* v15 = (GASRefCountBase*)v10[2];
                v13[2] = (uint64_t)v15;
                if (v15 != nullptr)
                    v15->RefCount = (v15->RefCount + 1) & 0x8FBFFFFF;
            }
            Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_AS3_All((SPtr<GASRefCountBase>*)&v10[2], key);
            v10[0] = v12;
        } else {
            uint64_t* i = &pTable[v14 + 1].EntryCount + v14;
            while (*i != hashValue)
                i = &pTable[*i + 1].EntryCount + *i;
            if (v13 != nullptr) {
                v13[0] = v9;
                v13[1] = v10[1];
                GASRefCountBase* v20 = (GASRefCountBase*)v10[2];
                v13[2] = (uint64_t)v20;
                if (v20 != nullptr)
                    v20->RefCount = (v20->RefCount + 1) & 0x8FBFFFFF;
            }
            i[0] = v12;
            Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_AS3_All((SPtr<GASRefCountBase>*)&v10[2], key);
            v10[0] = (uint64_t)-1;
        }
    }

    v10[1] = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_SPtr_GASRefCountBase

// @f4 0x142057c50  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_GlobalObjectScript {
// src: Scaleform SF_Hash.h (HashSetBase::add, HashsetCachedEntry, HashNode::NodeRef) -- reasoned from the code shape

struct ASStringNode {
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    uint32_t RefCount;          // +0x18

    void AddRef() { ++RefCount; }
};

struct GlobalObjectScript {
    uint8_t unk00[0x20];
    uint32_t RefCount;          // +0x20

    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
};

struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
};

struct Scaleform_GFx_AS3_SPtr {
    GlobalObjectScript* pObject;

    Scaleform_GFx_AS3_SPtr(const Scaleform_GFx_AS3_SPtr& src) : pObject(src.pObject)
    {
        if (pObject) {
            pObject->AddRef();
        }
    }
};

extern void Scaleform_GFx_AS3_SPtr_operator_assign_GlobalObjectScript(Scaleform_GFx_AS3_SPtr* self, const Scaleform_GFx_AS3_SPtr* src);   // GCPtr::operator=

struct GCValue : public Scaleform_GFx_AS3_SPtr {
    GCValue(const Scaleform_GFx_AS3_SPtr& src) : Scaleform_GFx_AS3_SPtr(src) {}
    void operator=(const Scaleform_GFx_AS3_SPtr& src) { Scaleform_GFx_AS3_SPtr_operator_assign_GlobalObjectScript(this, &src); }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    GCValue Value;

    HashEntry(const Scaleform_GFx_AS3_SPtr& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct Scaleform_HashSetBase {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(Scaleform_HashSetBase* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_GlobalObjectScript(Scaleform_HashSetBase* self, void* pmemAddr, const Scaleform_GFx_AS3_SPtr& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
    }

    hashValue &= self->pTable->SizeMask;
    uint64_t index = hashValue;
    self->pTable->EntryCount++;

    HashEntry* naturalEntry = &self->E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & self->pTable->SizeMask;
        } while (!self->E(blankIndex).IsEmpty());

        HashEntry* blankEntry = &self->E(blankIndex);

        if (naturalEntry->GetCachedHash(self->pTable->SizeMask) == index) {
            new (blankEntry) HashEntry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = naturalEntry->GetCachedHash(self->pTable->SizeMask);
            for (;;) {
                HashEntry* e = &self->E(collidedIndex);
                if (e->NextInChain == (int64_t)index) {
                    new (blankEntry) HashEntry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_add_GlobalObjectScript

// @f4 0x142057df0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_ASString_AllocatorDH {
// Reference-counted script object; the count lives at +0x18.
struct ASStringNode {
    const void* const* pData;
    void* pManager;
    void* unk10;
    int32_t RefCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

// Non-null strong reference to a counted object.
struct ASString {
    ASStringNode* pNode;

    ASString(const ASString& other) : pNode(other.pNode) { ++pNode->RefCount; }
    ASString& operator=(const ASString& other)
    {
        ASStringNode* incoming = other.pNode;
        ++incoming->RefCount;
        ASStringNode* current = pNode;
        if (--current->RefCount == 0)
            current->Scaleform_GFx_ASStringNode_ReleaseNode();
        pNode = incoming;
        return *this;
    }
};

// Open-addressing hash entry with a cached hash; next == -2 marks a free slot, -1 ends a chain.
struct HashEntry {
    int64_t next;
    uint64_t hashValue;
    ASString value;

    HashEntry(const ASString& key, int64_t nextInChain) : next(nextInChain), value(key) {}
    bool IsEmpty() const { return next == -2; }
};

struct Scaleform_HashSetBase_TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase {
    Scaleform_HashSetBase_TableType* pTable;

    HashEntry& GetEntry(uint64_t index) { return reinterpret_cast<HashEntry*>(pTable + 1)[index]; }
    void Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH(void* heap, uint64_t newSize);
    void Scaleform_HashSetBase_add_ASString_AllocatorDH(void* heap, const ASString& key, uint64_t hashValue);
};

// Inserts a key, growing the table past 80% load and relinking the collision chain it lands in.
void Scaleform_HashSetBase::Scaleform_HashSetBase_add_ASString_AllocatorDH(void* pmemAddr, const ASString& key, uint64_t hashValue)
{
    if (pTable == 0)
        Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH(pmemAddr, 8);
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
        Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH(pmemAddr, (pTable->SizeMask + 1) * 2);

    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    int64_t index = hashValue;
    HashEntry* natural = &GetEntry(index);
    if (natural->IsEmpty()) {
        new (natural) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!GetEntry(blankIndex).IsEmpty());
        HashEntry* blank = &GetEntry(blankIndex);

        if (natural->hashValue == static_cast<uint64_t>(index)) {
            new (blank) HashEntry(*natural);
            natural->value = key;
            natural->next = blankIndex;
        } else {
            int64_t collided = natural->hashValue;
            for (;;) {
                HashEntry* entry = &GetEntry(collided);
                if (entry->next == index) {
                    new (blank) HashEntry(*natural);
                    entry->next = blankIndex;
                    break;
                }
                collided = entry->next;
            }
            natural->value = key;
            natural->next = -1;
        }
    }
    natural->hashValue = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_ASString_AllocatorDH

// @f4 0x142057f80  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_ASString {
// Scaleform HashSetBase<HashNode<uint32_t, V>, FixedSizeHash<uint32_t>, ...>::findIndex (cached-hash entries).

typedef uint64_t UPInt;
typedef int64_t SPInt;

inline UPInt SDBM_Hash(const void* dataIn, UPInt size, UPInt seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

struct ASString { void* pNode; };

struct LocalFixedSizeHash
{
    UPInt operator()(const ASString& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(ASString);
        return SDBM_Hash(p, size);
    }
};

struct Node
{
    ASString first;

    bool operator==(const ASString& key) const { return first.pNode == key.pNode; }
};

struct Entry
{
    UPInt nextInChain;    // 0x00: -2 when the slot is empty, -1 at the end of a chain
    UPInt hashValue;      // 0x08
    Node value;           // 0x10

    bool IsEmpty() const { return nextInChain == (UPInt)-2; }
    UPInt GetCachedHash(UPInt maskValue) const { return hashValue; }
};

struct TableType
{
    UPInt EntryCount;
    UPInt SizeMask;
};

struct Scaleform_HashSetBase
{
    TableType* pTable;

    const Entry& E(UPInt index) const
    {
        return ((const Entry*)(pTable + 1))[index];
    }

    SPInt FindIndexCore(const ASString& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt Scaleform_HashSetBase_findIndex_ASString(const ASString& key) const;
};

SPInt Scaleform_HashSetBase::Scaleform_HashSetBase_findIndex_ASString(const ASString& key) const
{
    if (!pTable)
        return -1;
    UPInt hashValue = LocalFixedSizeHash()(key) & pTable->SizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_ASString

// @f4 0x142058010  Scaleform/kernel/sf_hash.h:690
struct Scaleform_HashSetBase_findIndexAlt_AutoPtr_Data
{
    uint64_t EntryCount;
    uint64_t SizeMask; // 0x08
};

// Reasoned: a hash table; finds a key's slot (-1 without storage).
struct Scaleform_HashSetBase_findIndexAlt_AutoPtr_Table
{
    int64_t Scaleform_HashSetBase_findIndexCore_AutoPtr(const int32_t* key, uint64_t bucket);
    int64_t Scaleform_HashSetBase_findIndexAlt_AutoPtr(const int32_t* key);

    Scaleform_HashSetBase_findIndexAlt_AutoPtr_Data* data; // 0x00
};

int64_t Scaleform_HashSetBase_findIndexAlt_AutoPtr_Table::Scaleform_HashSetBase_findIndexAlt_AutoPtr(const int32_t* key)
{
    if (!data)
        return -1;
    return Scaleform_HashSetBase_findIndexCore_AutoPtr(key, data->SizeMask & (int64_t)*key);
}

// @f4 0x142058030  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_Function {
struct Entry { __int64 next; unsigned __int64 hash; unsigned int key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct Scaleform_HashSetBase {
    Table* pTable;
    __int64 FindCore(const unsigned int& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &pTable->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &pTable->e[index];
        }
        return index;
    }
    __int64 Scaleform_HashSetBase_findIndexAlt_Function(const unsigned int& key);
};
__int64 Scaleform_HashSetBase::Scaleform_HashSetBase_findIndexAlt_Function(const unsigned int& key) {
    if (!pTable) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & pTable->mask);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Function

// @f4 0x1420580c0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_int64 {
struct Scaleform_HashSetBase_TableType
{
    uint8_t unknown000[0x8];
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase
{
    Scaleform_HashSetBase_TableType* pTable;
};

struct ValueData
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct TargetData
{
    ValueData* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexCore_int64(Scaleform_HashSetBase* object, TargetData* target, uint64_t masked, Scaleform_HashSetBase_TableType* holder);

int64_t Scaleform_HashSetBase_findIndexAlt_int64(Scaleform_HashSetBase* object, TargetData* key)
{
    Scaleform_HashSetBase_TableType* holder = object->pTable;
    if (holder == 0)
        return -1;
    ValueData* value = key->unknown000;
    uint64_t masked = value->unknown01c & holder->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_int64(object, key, masked, holder);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_int64

// @f4 0x1420580e0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_GASRefCountBase {
struct Entry { __int64 next; unsigned __int64 hash; void* key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct Scaleform_HashSetBase {
    Table* pTable;
    __int64 FindCore(void* const& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &pTable->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &pTable->e[index];
        }
        return index;
    }
    __int64 Scaleform_HashSetBase_findIndexAlt_GASRefCountBase(void* const& key);
};
__int64 Scaleform_HashSetBase::Scaleform_HashSetBase_findIndexAlt_GASRefCountBase(void* const& key) {
    if (!pTable) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & pTable->mask);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_GASRefCountBase

// @f4 0x142058170  Scaleform/kernel/sf_hash.h:690
struct Scaleform_HashSetBase_findIndexAlt_MovieDefImpl_Data
{
    uint64_t EntryCount;
    uint64_t SizeMask; // 0x08
};

// Reasoned: a hash table; finds a key's slot (-1 without storage).
struct Scaleform_HashSetBase_findIndexAlt_MovieDefImpl_Table
{
    int64_t Scaleform_HashSetBase_findIndexCore_MovieDefImpl(const uint64_t* key, uint64_t bucket);
    int64_t Scaleform_HashSetBase_findIndexAlt_MovieDefImpl(const uint64_t* key);

    Scaleform_HashSetBase_findIndexAlt_MovieDefImpl_Data* data; // 0x00
};

int64_t Scaleform_HashSetBase_findIndexAlt_MovieDefImpl_Table::Scaleform_HashSetBase_findIndexAlt_MovieDefImpl(const uint64_t* key)
{
    if (!data)
        return -1;
    return Scaleform_HashSetBase_findIndexCore_MovieDefImpl(key, data->SizeMask & *key);
}

// @f4 0x142058190  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_Object {
// src: PC_PDB_2019 0x142058190
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, Value>>::findIndexAlt: finds a dynamic attribute by name
// (cached string hash) in the object's attribute table and returns its index, or -1 when it is not there.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashFlags & 0x00FFFFFF; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
            unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
        };

        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

        unsigned int Flags;
        ASString Name;
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    template <class K>
    bool operator==(const K& key) const
    {
        return First == key;
    }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    Entry& E(unsigned __int64 index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::AS3::Object::DynAttrsKey AttrKey;
typedef HashNode<AttrKey, GFx::AS3::Value, AttrKey::HashFunctor> AttrNode;
typedef HashsetCachedNodeEntry<AttrNode, AttrNode::NodeHashF> AttrEntry;

template <>
template <>
__int64 HashSetBase<AttrNode, AttrNode::NodeHashF, AttrNode::NodeAltHashF, AllocatorLH<AttrKey, 2>,
                    AttrEntry>::findIndexAlt<AttrKey>(const AttrKey& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = AttrNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Object

// @f4 0x142058200  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_AbcMultinameHash {
struct Scaleform_GFx_AS3_AbcMultinameHash_Key {
    uint64_t NsInd;
    uint64_t NextMnInd;
};

struct HashEntry {
    int64_t next;
    uint64_t hash;
    Scaleform_GFx_AS3_AbcMultinameHash_Key key;
    uint64_t value;
};

struct HashTableData {
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

struct Scaleform_HashSetBase {
    int64_t Scaleform_HashSetBase_findIndexAlt_AbcMultinameHash(const Scaleform_GFx_AS3_AbcMultinameHash_Key& key) const;

    HashTableData* pTable;
};

__forceinline uint64_t SDBM_Hash(const void* dataIn, size_t size, uint64_t seed = 5381) {
    const uint8_t* data = static_cast<const uint8_t*>(dataIn);
    uint64_t h = seed;
    while (size > 0) {
        size--;
        h = static_cast<uint64_t>(data[size]) + h * 65599;
    }
    return h;
}

__forceinline int64_t FindIndexCore(const HashTableData* table, const Scaleform_GFx_AS3_AbcMultinameHash_Key& key, uint64_t hashValue) {
    uint64_t index = hashValue;
    const HashEntry* e = &table->entries[index];
    if (e->next == -2 || e->hash != index) {
        return -1;
    }
    for (;;) {
        if (e->hash == hashValue && e->key.NsInd == key.NsInd && e->key.NextMnInd == key.NextMnInd) {
            return index;
        }
        index = e->next;
        if (index == static_cast<uint64_t>(-1)) {
            break;
        }
        e = &table->entries[index];
    }
    return -1;
}

// Returns the index of key, or -1.
int64_t Scaleform_HashSetBase::Scaleform_HashSetBase_findIndexAlt_AbcMultinameHash(const Scaleform_GFx_AS3_AbcMultinameHash_Key& key) const {
    if (!pTable) {
        return -1;
    }
    uint64_t hashValue = SDBM_Hash(&key, sizeof(Scaleform_GFx_AS3_AbcMultinameHash_Key)) & pTable->mask;
    return FindIndexCore(pTable, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_AbcMultinameHash

// @f4 0x1420582a0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ClassTraits {
struct Scaleform_GFx_ASStringNode {
    uint8_t unk00[0x1c];
    uint32_t HashFlags;
};

struct Scaleform_GFx_AS3_MultinameHash_Key {
    Scaleform_GFx_ASStringNode* Name;
    struct {
        uint8_t unk00[0x28];
        int64_t f28;
        uint8_t unk30[8];
        Scaleform_GFx_ASStringNode* f38;
    }* pNs;
};

struct Scaleform_HashSetBase_TableType {
    uint8_t unk00[8];
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase {
    Scaleform_HashSetBase_TableType* pTable;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All(Scaleform_HashSetBase* self, const Scaleform_GFx_AS3_MultinameHash_Key* key, uint64_t hash);

int64_t LocalFn(Scaleform_HashSetBase* self, const Scaleform_GFx_AS3_MultinameHash_Key* key) {
    if (!self->pTable) {
        return -1;
    }
    uint64_t h1 = (uint32_t)((key->pNs->f28 << 0x3c) >> 0x3c);
    uint64_t h2 = (key->pNs->f38->HashFlags & 0xffffff) << 2;
    uint64_t h3 = key->Name->HashFlags & 0xffffff;
    uint64_t hash = (h1 ^ h2 ^ h3) & self->pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All(self, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ClassTraits

// @f4 0x1420582f0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_MultinameHash_bool {
// A form identity record.  src: reasoned from the dword at +0x1c being masked to 24 bits (a :24 bitfield).
struct ASStringNode {
    uint32_t reserved00;
    uint32_t reserved04;
    uint32_t reserved08;
    uint32_t reserved0c;
    uint32_t reserved10;
    uint32_t reserved14;
    uint32_t reserved18;
    uint32_t formId : 24;
    uint32_t reserved1f : 8;
};

// The reference whose load-order index and form id take part in the hash.
struct Namespace {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    int64_t modIndex : 4;
    uint64_t reserved28 : 60;
    uint64_t reserved30;
    ASStringNode* Uri;
};

struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
    ASStringNode* Name;
    Namespace* pNs;
};

struct Scaleform_HashSetBase_TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase {
    Scaleform_HashSetBase_TableType* pTable;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_MultinameHash_bool(Scaleform_HashSetBase* table, Scaleform_GFx_AS3_MultinameHash_bool_2_Key* pair, uint64_t hash);

int64_t Scaleform_HashSetBase_findIndexAlt_MultinameHash(Scaleform_HashSetBase* self, Scaleform_GFx_AS3_MultinameHash_bool_2_Key* key) {
    Scaleform_HashSetBase_TableType* header = self->pTable;
    if (!header) return -1;

    Namespace* ref = key->pNs;
    uint64_t hash = ((uint32_t)key->Name->formId ^
                     (uint32_t)((uint32_t)ref->Uri->formId << 2) ^
                     (uint32_t)ref->modIndex) & header->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_MultinameHash_bool(self, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_MultinameHash_bool

// @f4 0x142058340  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ASStringNodePtrHashFunc {
struct LookupTable
{
    uint64_t  EntryCount;
    uint64_t SizeMask;
};

struct Key
{
    uint64_t pData;
    uint64_t pManager;
    uint64_t field10;
    uint32_t RefCount;
    uint32_t HashFlags;
};

uint64_t Scaleform_HashSetBase_findIndexCore_ulong(LookupTable **table, Key **key, uint64_t bucket, LookupTable *data);

uint64_t Scaleform_HashSetBase_findIndexAlt_ASStringNodePtrHashFunc(LookupTable **table, Key **key)
{
    LookupTable *data = *table;
    if (!data)
        return static_cast<uint64_t>(-1);
    return Scaleform_HashSetBase_findIndexCore_ulong(table, key, (*key)->HashFlags & data->SizeMask, data);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ASStringNodePtrHashFunc

// @f4 0x142058360  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_MovieImpl {
struct Scaleform_HashSetBase_TableType
{
    uint8_t unknown000[0x8];
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase
{
    Scaleform_HashSetBase_TableType* pTable;
};

struct ASStringNode
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

struct ASString
{
    ASStringNode* pNode;
};

int64_t Scaleform_HashSetBase_findIndexCore_MovieImpl(Scaleform_HashSetBase* object, ASString* target, uint64_t masked, Scaleform_HashSetBase_TableType* holder);

int64_t Scaleform_HashSetBase_findIndexAlt_MovieImpl(Scaleform_HashSetBase* object, ASString* key)
{
    Scaleform_HashSetBase_TableType* holder = object->pTable;
    if (holder == 0)
        return -1;
    ASStringNode* value = key->pNode;
    uint64_t masked = value->HashFlags & holder->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_MovieImpl(object, key, masked, holder);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_MovieImpl

// @f4 0x142058380  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ASString_ASStringHashFunctor {
struct Scaleform_HashSetBase_TableType
{
    uint8_t unknown000[0x8];
    uint64_t SizeMask;
};

struct Scaleform_HashSetBase
{
    Scaleform_HashSetBase_TableType* pTable;
};

struct ASStringNode
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

struct ASString
{
    ASStringNode* pNode;
};

int64_t Scaleform_HashSetBase_findIndexCore_ASString_Value(Scaleform_HashSetBase* object, ASString* target, uint64_t masked, Scaleform_HashSetBase_TableType* holder);

int64_t Scaleform_HashSetBase_findIndexAlt_ASString_Value(Scaleform_HashSetBase* object, ASString* key)
{
    Scaleform_HashSetBase_TableType* holder = object->pTable;
    if (holder == 0)
        return -1;
    ASStringNode* value = key->pNode;
    uint64_t masked = value->HashFlags & holder->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_ASString_Value(object, key, masked, holder);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ASString_ASStringHashFunctor

// @f4 0x1420583a0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_Abc {
// Scaleform HashSetBase<HashNode<uint32_t, V>, FixedSizeHash<uint32_t>, ...>::findIndex (cached-hash entries).

typedef uint64_t UPInt;
typedef int64_t SPInt;

inline UPInt SDBM_Hash(const void* dataIn, UPInt size, UPInt seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

struct LocalFixedSizeHash
{
    UPInt operator()(const uint32_t& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(uint32_t);
        return SDBM_Hash(p, size);
    }
};

struct Node
{
    uint32_t first;         // 0x10 in the entry
    uint32_t pad;
    uint64_t second;

    bool operator==(const uint32_t& key) const { return first == key; }
};

struct Entry
{
    UPInt nextInChain;    // 0x00: -2 when the slot is empty, -1 at the end of a chain
    UPInt hashValue;      // 0x08
    Node value;           // 0x10

    bool IsEmpty() const { return nextInChain == (UPInt)-2; }
    UPInt GetCachedHash(UPInt maskValue) const { return hashValue; }
};

struct TableType
{
    UPInt EntryCount;
    UPInt SizeMask;
};

struct Scaleform_HashSetBase
{
    TableType* pTable;

    const Entry& E(UPInt index) const
    {
        return ((const Entry*)(pTable + 1))[index];
    }

    SPInt FindIndexCore(const uint32_t& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt Scaleform_HashSetBase_findIndexAlt_Abc(const uint32_t& key) const;
};

SPInt Scaleform_HashSetBase::Scaleform_HashSetBase_findIndexAlt_Abc(const uint32_t& key) const
{
    if (!pTable)
        return -1;
    UPInt hashValue = LocalFixedSizeHash()(key) & pTable->SizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Abc

// @f4 0x142058430  Scaleform/kernel/sf_hash.h:700
// src: PC_PDB_2019 0x142058430
// HashSetBase<HashNode<int,AutoPtr<ArrayLH<WeakPtr<DisplayObject>>>>,IdentityHash<int>>::findIndexCore<int>
struct W4Node32 { int64_t Next; int32_t Hash; char Pad[0x14]; };
struct W4Table32 { int64_t Pad0; int64_t SizeMask; W4Node32 Nodes[1]; };
struct W4Set32 { W4Table32* pTable; };

__int64 FindIndexCoreI32(const W4Set32* self, const int& key, unsigned __int64 hashValue)
{
    int64_t index = (int64_t)hashValue;
    W4Node32* node = &self->pTable->Nodes[index];
    if (node->Next == -2) return -1;
    int64_t mask = self->pTable->SizeMask;
    if (((int64_t)node->Hash & mask) != (int64_t)hashValue) return -1;
    for (;;)
    {
        int64_t h = (int64_t)node->Hash;
        if ((h & mask) == (int64_t)hashValue && (int32_t)h == key) return index;
        int64_t next = node->Next;
        if (next == -1) return -1;
        index = next;
        node = &self->pTable->Nodes[index];
    }
}

// @f4 0x142058500  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_int64 {
namespace Scaleform
{

// The string node whose cached hash sits at +0x1c.
class ASStringNode
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

namespace GFx
{
struct ASStringNodeHashFunc
{
    size_t operator()(const ASStringNode* key) const { return key->m_hash; }
};
} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<ASStringNode*, int64_t, GFx::ASStringNodeHashFunc> StringNode;
typedef HashsetNodeEntry<StringNode, StringNode::NodeHashF> StringEntry;
typedef HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
                    AllocatorLH<ASStringNode*, 333>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x142058500
template <>
template <>
intptr_t StringHashSet::findIndexCore<ASStringNode*>(ASStringNode* const& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty &&
        (GFx::ASStringNodeHashFunc()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringNodeHashFunc()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_int64

// @f4 0x142058580  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ASStringNodePtrHashFunc_340 {
struct ASStringNode
{
    uint8_t unknown000[0x1c];
    uint32_t HashFlags;
};

struct Entry
{
    uint64_t next;
    ASStringNode* node;
};

struct Table
{
    uint8_t unknown000[0x8];
    uint64_t mask;
    Entry entries[1];
};

struct Scaleform_HashSetBase
{
    Table* pTable;
};

uint64_t Scaleform_HashSetBase_findIndexCore_ASStringNodePtrHashFunc_340(Scaleform_HashSetBase* object, ASStringNode** key, uint64_t hashValue)
{
    Table* table = object->pTable;
    uint64_t result = hashValue;
    Entry* entry = &table->entries[hashValue];
    if (entry->next == (uint64_t)-2)
        return (uint64_t)-1;
    if ((table->mask & entry->node->HashFlags) != hashValue)
        return (uint64_t)-1;
    while (true)
    {
        ASStringNode* node = entry->node;
        if ((table->mask & node->HashFlags) == hashValue)
        {
            if (node == *key)
                return result;
        }
        result = entry->next;
        if (result == (uint64_t)-1)
            break;
        entry = &table->entries[result];
    }
    return (uint64_t)-1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ASStringNodePtrHashFunc_340

// @f4 0x142058660  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_MovieDefImpl {
// Slot of an open hash set keyed by its own value (Scaleform HashSet layout): chain link, value, payload.
struct HashEntry
{
    int64_t nextInChain;  // -2 empty, -1 end of chain
    uint64_t value;       // 0x08
    uint64_t payload[2];  // 0x10

    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t sizeMask) const { return value & sizeMask; }
};

// Table storage: entry count, mask, then the slots.
struct HashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;      // 0x08
    HashEntry entries[1];   // 0x10
};

// Hash set handle.
struct Scaleform_HashSetBase
{
    HashTable* pTable;

    int64_t Scaleform_HashSetBase_findIndexCore_MovieDefImpl(const uint64_t& key, uint64_t hashValue) const;
};

// Index of key in the chain starting at its home slot hashValue, or -1.
int64_t Scaleform_HashSetBase::Scaleform_HashSetBase_findIndexCore_MovieDefImpl(const uint64_t& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const HashEntry* entry = &pTable->entries[index];
    if (entry->IsEmpty() || entry->GetCachedHash(pTable->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (entry->GetCachedHash(pTable->sizeMask) == hashValue && entry->value == key)
            return index;
        index = entry->nextInChain;
        if (index == (uint64_t)-1)
            break;
        entry = &pTable->entries[index];
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_MovieDefImpl

// @f4 0x1420587f0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All {
namespace Scaleform
{

template <class T, int N>
struct AllocatorDH
{
};

namespace GFx
{
namespace AS3
{

namespace ClassTraits
{
class Traits
{
    char pad0[0x28];

public:
    bool IsSame(const Traits& other) const
    {
        return Type == other.Type && ((Flags ^ other.Flags) & 0x0F) == 0;
    }

public:
    unsigned char Flags;

private:
    char pad1[0x0F];

public:
    uint64_t Type;
};
}

template <class T, int N>
struct MultinameHash
{
    struct Key
    {
        uint64_t Name;
        ClassTraits::Traits* Traits;

        struct HashFunctor
        {
            size_t operator()(const Key& key) const
            {
                return static_cast<size_t>(key.Name);
            }
        };

        bool operator==(const Key& other) const
        {
            return Name == other.Name && Traits->IsSame(*other.Traits);
        }
    };
};

}
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::MultinameHash<GFx::AS3::ClassTraits::Traits*, 329> MultinameTraitsHash;
typedef MultinameTraitsHash::Key MultinameKey;
typedef HashNode<MultinameKey, GFx::AS3::ClassTraits::Traits*, MultinameKey::HashFunctor> MultinameNode;
typedef HashsetCachedNodeEntry<MultinameNode, MultinameNode::NodeHashF> MultinameEntry;
typedef HashSetBase<MultinameNode, MultinameNode::NodeHashF, MultinameNode::NodeAltHashF,
                    AllocatorDH<MultinameNode, 329>, MultinameEntry> MultinameHashSet;

// src: PC_PDB_2019 0x1420587f0
template <>
template <>
intptr_t MultinameHashSet::findIndexCore<MultinameKey>(const MultinameKey& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const MultinameEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != MultinameEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == MultinameEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return MultinameEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All

// @f4 0x142058880  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_MultinameHash_bool {
namespace Scaleform
{

template <class T, int N>
struct AllocatorDH
{
};

namespace GFx
{
namespace AS3
{

namespace ClassTraits
{
class Traits
{
    char pad0[0x28];

public:
    bool IsSame(const Traits& other) const
    {
        return Type == other.Type && ((Flags ^ other.Flags) & 0x0F) == 0;
    }

public:
    unsigned char Flags;

private:
    char pad1[0x0F];

public:
    uint64_t Type;
};
}

template <class T, int N>
struct MultinameHash
{
    struct Key
    {
        uint64_t Name;
        ClassTraits::Traits* Traits;

        struct HashFunctor
        {
            size_t operator()(const Key& key) const
            {
                return static_cast<size_t>(key.Name);
            }
        };

        bool operator==(const Key& other) const
        {
            return Name == other.Name && Traits->IsSame(*other.Traits);
        }
    };
};

}
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::MultinameHash<bool, 2> MultinameBoolHash;
typedef MultinameBoolHash::Key MultinameKey;
typedef HashNode<MultinameKey, bool, MultinameKey::HashFunctor> MultinameNode;
typedef HashsetCachedNodeEntry<MultinameNode, MultinameNode::NodeHashF> MultinameEntry;
typedef HashSetBase<MultinameNode, MultinameNode::NodeHashF, MultinameNode::NodeAltHashF,
                    AllocatorDH<MultinameNode, 2>, MultinameEntry> MultinameHashSet;

// src: PC_PDB_2019 0x142058880
template <>
template <>
intptr_t MultinameHashSet::findIndexCore<MultinameKey>(const MultinameKey& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const MultinameEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != MultinameEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == MultinameEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return MultinameEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_MultinameHash_bool

// @f4 0x142058970  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All_2 {
// permuter: matched under flags: /O2 /GS /MD /GR
// Scaleform hash-set lookup: finds the cached entry index for a key.  src: PDB 1.10.155

struct Namespace {
    const void* pName;    // 0x00
    const void* pParent;  // 0x08
    const void* pPackage; // 0x10
    const void* pTraits;  // 0x18
    const void* pNext;    // 0x20
    uint8_t     Flags;    // 0x28
    uint8_t     Kind;     // 0x29
    uint16_t    Reserved; // 0x2a
    uint32_t    RefCount; // 0x2c
    const void* VMRef;   // 0x30
    const void* Uri;     // 0x38
};

struct Scaleform_GFx_AS3_MultinameHash_Key {
    const void*      Name;      // 0x00
    const Namespace* pNs; // 0x08
};

struct Scaleform_HashNode_NodeRef {
    const Scaleform_GFx_AS3_MultinameHash_Key* pFirst;
};

struct HashEntry {
    int64_t          Next;       // 0x00
    uint64_t         HashValue;  // 0x08
    const void*      pName;      // 0x10
    const Namespace* pNamespace; // 0x18
    const void*      pNode;      // 0x20
};

struct HashTable {
    uint64_t  TableSize;   // 0x00
    uint64_t  EntryCount;  // 0x08
    HashEntry Entries[1];  // 0x10
};

struct Scaleform_HashSetBase {
    HashTable* pTable;
};

int64_t Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All_2(const Scaleform_HashSetBase* __restrict self, const Scaleform_HashNode_NodeRef& key, uint64_t hashValue)
{
    int64_t index = (int64_t)hashValue;
    HashEntry* pentry;
    pentry = &self->pTable->Entries[index];

    if (pentry->Next == -2)
        return -1;
    if (pentry->HashValue != hashValue)
        return -1;

    for (;;)
    {
        if (pentry->HashValue == hashValue)
        {
            if (pentry->pName == key.pFirst->Name)
            {
                uint8_t flags = key.pFirst->pNs->Flags;
                if (pentry->pNamespace->Uri == key.pFirst->pNs->Uri)
                {
                    if (((pentry->pNamespace->Flags ^ key.pFirst->pNs->Flags) & 0x0f) == 0)
                        return index;
                }
            }
        }

        index = pentry->Next;
        if (index == -1)
            return -1;
        pentry = &self->pTable->Entries[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_AS3_AS3_All_2

// @f4 0x142058a00  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All {
namespace Scaleform
{
namespace GFx
{

// The string object an ASString handle refers to; its cached hash sits at +0x1c.
class ASStringObj
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

class ASString
{
public:
    const ASStringObj* m_pObj;

    size_t GetHash() const { return m_pObj->m_hash; }

    bool operator==(const ASString& other) const { return m_pObj == other.m_pObj; }
};

struct ASStringHashFunctor
{
    size_t operator()(const ASString& key) const { return key.GetHash(); }
};

} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeRef
    {
        const Key* pFirst;
        const Value* pSecond;
    };

    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::ASString, void*, GFx::ASStringHashFunctor> AStringNode;
typedef HashsetNodeEntry<AStringNode, AStringNode::NodeHashF> AStringEntry;
typedef HashSetBase<AStringNode, AStringNode::NodeHashF, AStringNode::NodeAltHashF,
                    AllocatorLH<GFx::ASString, 324>, AStringEntry> AStringHashSet;

// src: PC_PDB_2019 0x142058a00
template <>
template <>
intptr_t AStringHashSet::findIndexCore<AStringNode::NodeRef>(const AStringNode::NodeRef& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const AStringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != AStringEntry::Empty &&
        (GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == *key.pFirst)
                return index;

            index = entry->NextInChain;
            if (index == AStringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return AStringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All

// @f4 0x142058a80  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All_2 {
struct Key {
    uint8_t pad0[0x1c];
    uint32_t hash;
};

struct Node {
    int64_t next;
    Key* key;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
};

struct Table {
    uint64_t unk0;
    uint64_t mask;
    Node nodes[1];
};

struct KeyRef {
    void* pNode;
};

struct Scaleform_HashSetBase {
    Table* pTable;
    int64_t Find(KeyRef** ref, uint64_t index);
};

int64_t Scaleform_HashSetBase::Find(KeyRef** ref, uint64_t hashValue)
{
    int64_t result = (int64_t)hashValue;
    Table* t = pTable;
    Node* n = &t->nodes[hashValue];
    if (n->next != -2) {
        uint64_t mask = t->mask;
        if (((uint64_t)n->key->hash & mask) == hashValue) {
            for (;;) {
                Key* k = n->key;
                if (((uint64_t)k->hash & mask) == hashValue) {
                    if (k == (Key*)(*(void**)(*ref)))
                        return result;
                }
                result = n->next;
                if (result == -1)
                    break;
                n = &t->nodes[result];
            }
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All_2

// @f4 0x142058b00  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ulong {
namespace Scaleform
{

// The object a Ptr<ASStringNode> handle refers to; its cached hash sits at +0x1c.
class ASStringNode
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

template <class T>
class Ptr
{
public:
    T* m_pObj;

    size_t GetHash() const { return m_pObj->m_hash; }

    bool operator==(const Ptr& other) const { return m_pObj == other.m_pObj; }
};

namespace GFx
{
struct ASStringNodePtrHashFunc
{
    size_t operator()(const Ptr<ASStringNode>& key) const { return key.GetHash(); }
};
} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<Ptr<ASStringNode>, unsigned long, GFx::ASStringNodePtrHashFunc> StringNode;
typedef HashsetNodeEntry<StringNode, StringNode::NodeHashF> StringEntry;
typedef HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
                    AllocatorLH<Ptr<ASStringNode>, 333>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x142058b00
template <>
template <>
intptr_t StringHashSet::findIndexCore<Ptr<ASStringNode>>(const Ptr<ASStringNode>& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty &&
        (GFx::ASStringNodePtrHashFunc()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringNodePtrHashFunc()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ulong

// @f4 0x142058bd0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All_3 {
// src: PC_PDB_2019 0x142058bd0
// Scaleform HashSetBase<HashNode<ASString, MovieImpl::StickyVarNode*>>::findIndexCore<ASString>: walks the
// natural bucket chain (hashes recomputed from the stored names) and returns the entry index of the name, or -1.

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashFlags; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
    unsigned __int64 operator()(const ASString& str) const { return str.GetHash(); }
};

class MovieImpl
{
public:
    struct StickyVarNode;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef HashNode<GFx::ASString, GFx::MovieImpl::StickyVarNode*, GFx::ASStringHashFunctor> StickyNode;
typedef HashsetNodeEntry<StickyNode, StickyNode::NodeHashF> StickyEntry;

template <>
template <>
__int64 HashSetBase<StickyNode, StickyNode::NodeHashF, StickyNode::NodeAltHashF, AllocatorLH<GFx::ASString, 324>,
                    StickyEntry>::findIndexCore<GFx::ASString>(const GFx::ASString& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const StickyEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All_3

// @f4 0x142058c50  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All_4 {
struct Item {
    uint8_t unk00[0x1c];
    uint32_t HashFlags;
};

struct Entry {
    int64_t next;
    Item* item;
    uint8_t unk10[0x20];
};

struct Table {
    uint64_t unk00;
    uint64_t mask;
    Entry entries[1];
};

struct Scaleform_HashSetBase {
    Table* pTable;
};

int64_t Scaleform_HashSetBase_findIndexCore_ASString_Value(Scaleform_HashSetBase* self, Item** key, int64_t hashValue)
{
    Table* table = self->pTable;
    int64_t index = hashValue;
    Entry* entry = &table->entries[index];
    if (entry->next != -2 && (entry->item->HashFlags & table->mask) == hashValue)
    {
        for (;;)
        {
            Item* item = entry->item;
            if ((item->HashFlags & table->mask) == hashValue && item == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_HashNode_GFx_ASString_AS3_All_4

// @f4 0x142058d70  Scaleform/gfx/GFx_ASString.h:907
namespace ns_Scaleform_GFx_ASStringBuiltinManagerT_ctor {
namespace Scaleform { namespace GFx {

struct ASStringNodeHolder { void* pNode; };

class ASStringManager
{
public:
    void InitBuiltinArray(ASStringNodeHolder* builtins, const char** strings, unsigned count);
};

// src: PC_PDB_2019 0x142058d70
class ASStringBuiltinManagerT
{
public:
    ASStringNodeHolder Builtins[65];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

    ASStringBuiltinManagerT(ASStringManager* stringManager, const char** textStrings);
};

ASStringBuiltinManagerT::ASStringBuiltinManagerT(ASStringManager* stringManager, const char** textStrings)
{
    for (unsigned i = 0; i < 65; ++i)
        Builtins[i].pNode = 0;
    pStringManager = stringManager;
    pStaticStrings = textStrings;
    stringManager->InitBuiltinArray(Builtins, textStrings, 65);
}

}}
}   // namespace ns_Scaleform_GFx_ASStringBuiltinManagerT_ctor

// @f4 0x142058e40  Scaleform/kernel/sf_array.h:804
void Scaleform_ArrayData_ctor_int(void* apThis, int);

void* Scaleform_Array_ctor_GFx(void* apThis, int size)
{
	Scaleform_ArrayData_ctor_int(apThis, size);
	return apThis;
}

// @f4 0x142059220  Scaleform/kernel/sf_array.h:434
namespace ns_Scaleform_ArrayBase_ctor_Abc {
extern "C" {
    void Scaleform_ArrayData_Append_Abc(void* param1, void* param2, void* param3);
}

struct Scaleform_ArrayBase {
    uint64_t Data_Data;
    uint64_t Data_Size;
    uint64_t Data_Policy;
};

struct SourceObject {
    void* Data_Data;
    void* Data_Size;
};

Scaleform_ArrayBase* Scaleform_ArrayBase_ctor_Abc(Scaleform_ArrayBase* self, SourceObject* a) {
    self->Data_Data = 0;
    self->Data_Size = 0;
    self->Data_Policy = 0;

    void* unk_field_22 = a->Data_Size;
    void* rdx = a->Data_Data;

    Scaleform_ArrayData_Append_Abc(self, rdx, unk_field_22);

    return self;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_Abc

// @f4 0x142059290  Scaleform/kernel/sf_array.h:432
void Scaleform_ArrayData_ctor_int(void* apThis, int);

void* Scaleform_ArrayBase_ctor_int(void* apThis, int size)
{
	Scaleform_ArrayData_ctor_int(apThis, size);
	return apThis;
}

// @f4 0x1420592f0  Scaleform/kernel/sf_array.h:434
namespace ns_Scaleform_ArrayBase_ctor_Value_331 {
// A 32-byte script value: kind in the low five bits of flags, then the bonus pointer and the payload.
struct AS3Value {
    uint32_t Flags;
    void* Bonus;
    void* value;
    void* extra;
};

void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(AS3Value* destination, size_t count, const AS3Value* source);

// Capacity of a heap array; a new or copied array starts with none.
struct ArrayCapacityPolicy {
    size_t capacity;

    ArrayCapacityPolicy() : capacity(0) {}
};

// Storage of a heap array of script values: data, size and the capacity policy.
struct AS3ValueArrayBase {
    AS3Value* data;
    size_t size;
    ArrayCapacityPolicy policy;

    AS3ValueArrayBase() : data(0), size(0) {}
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(const void* heapAddress, size_t newSize);
};

// Heap array of script values.
struct AS3ValueArray : AS3ValueArrayBase {
    AS3ValueArray(const AS3ValueArray& other);

    void Append(const AS3Value* items, size_t count)
    {
        if (count) {
            size_t oldSize = size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(this, size + count);
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(data + oldSize, count, items);
        }
    }
};

// Copy constructor: starts empty (the capacity is not copied), then appends copies of the other array's values.
// src: reasoned name (array whose items are 32-byte script values with refcounted kinds above 9)
AS3ValueArray::AS3ValueArray(const AS3ValueArray& a)
{
    Append(a.data, a.size);
}
}   // namespace ns_Scaleform_ArrayBase_ctor_Value_331

// @f4 0x1420593a0  Scaleform/kernel/sf_array.h:434
namespace ns_Scaleform_ArrayBase_ctor_uint64_338 {
extern "C" {
    void Scaleform_ArrayData_Append_AllocatorLH_POD_338(void* param1, void* param2, void* param3);
}

struct Scaleform_ArrayBase {
    uint64_t Data_Data;
    uint64_t Data_Size;
    uint64_t Data_Policy;
};

struct SourceObject {
    void* Data_Data;
    void* Data_Size;
};

Scaleform_ArrayBase* Scaleform_ArrayBase_ctor_uint64_338(Scaleform_ArrayBase* self, SourceObject* a) {
    self->Data_Data = 0;
    self->Data_Size = 0;
    self->Data_Policy = 0;

    void* unk_field_22 = a->Data_Size;
    void* rdx = a->Data_Data;

    Scaleform_ArrayData_Append_AllocatorLH_POD_338(self, rdx, unk_field_22);

    return self;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_uint64_338

// @f4 0x142059470  Scaleform/kernel/sf_array.h:434
void Scaleform_ArrayDataDH_ctor_AS3(void* apThis);

void* Scaleform_ArrayBase_ctor_ArrayDataDH_Value(void* apThis)
{
	Scaleform_ArrayDataDH_ctor_AS3(apThis);
	return apThis;
}

// @f4 0x142059530  Scaleform/kernel/sf_array.h:922
void Scaleform_ArrayDataDH_ctor_AS3(void* apThis);

void* Scaleform_ArrayDH_ctor_AS3(void* apThis)
{
	Scaleform_ArrayDataDH_ctor_AS3(apThis);
	return apThis;
}

// @f4 0x142059970  Scaleform/kernel/sf_array.h:225
namespace ns_Scaleform_ArrayData_ctor_Abc {
extern "C" {
    void Scaleform_ArrayData_Append_Abc(void* param1, void* param2, void* param3);
}

struct Scaleform_ArrayData {
    uint64_t Data;
    uint64_t Size;
    uint64_t Policy;
};

struct SourceObject {
    void* Data;
    void* Size;
};

Scaleform_ArrayData* Scaleform_ArrayData_ctor_Abc(Scaleform_ArrayData* self, SourceObject* a) {
    self->Data = 0;
    self->Size = 0;
    self->Policy = 0;

    void* unk_field_22 = a->Size;
    void* rdx = a->Data;

    Scaleform_ArrayData_Append_Abc(self, rdx, unk_field_22);

    return self;
}
}   // namespace ns_Scaleform_ArrayData_ctor_Abc

// @f4 0x1420599e0  Scaleform/kernel/sf_array.h:222
namespace ns_Scaleform_ArrayData_ctor_int {
struct Value
{
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t unk10;
    uint64_t unk18;
};

struct Scaleform_ArrayData
{
    Value* Data;
    uint64_t Size;
    uint64_t Policy;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH(Scaleform_ArrayData* array, Scaleform_ArrayData* source, int64_t count);

Scaleform_ArrayData* Scaleform_ArrayData_ctor_int(Scaleform_ArrayData* array, int32_t count)
{
    array->Size = 0;
    array->Data = 0;
    (&array->Policy)[0] = 0;

    uint64_t oldSize = array->Size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorGH(array, array, count);

    if ((uint64_t)count > oldSize)
    {
        Value* element = array->Data + oldSize;
        for (uint64_t remaining = (uint64_t)count - oldSize; remaining != 0; --remaining)
        {
            if (element != 0)
            {
                element->Flags = 0;
                element->Bonus = 0;
            }
            ++element;
        }
    }

    return array;
}
}   // namespace ns_Scaleform_ArrayData_ctor_int

// @f4 0x142059aa0  Scaleform/kernel/sf_array.h:225
namespace ns_Scaleform_ArrayData_ctor_Value_331 {
// A 32-byte Scaleform value (a type word, then its payload); opaque here.
struct Value
{
	unsigned int Flags;  // 00
	void* Bonus;         // 08
	void* m_unk10;         // 10
	void* m_unk18;         // 18
};

// Allocator::ConstructArray: copy-constructs a_count values at a_items from a_source.
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Value* a_items, unsigned __int64 a_count, const Value* a_source);

// A Scaleform array of such values: data, size, capacity (the size policy).
struct Scaleform_ArrayData
{
	Value* Data;       // 00
	unsigned __int64 Size;       // 08
	unsigned __int64 Policy;   // 10

	// ArrayDataBase::ResizeNoConstruct: the heap is found from the address given.
	void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(const void* a_heapAddress, unsigned __int64 a_newSize);

	void Append(const Value* a_values, unsigned __int64 a_count)
	{
		if (a_count) {
			unsigned __int64 oldSize = Size;
			Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(this, Size + a_count);
			Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Data + oldSize, a_count, a_values);
		}
	}

	Scaleform_ArrayData* Scaleform_ArrayData_ctor_Value_331(const Scaleform_ArrayData& a_other);
};

// Copy constructor: cleared to empty, then appends copies of every value of a_other.
Scaleform_ArrayData* Scaleform_ArrayData::Scaleform_ArrayData_ctor_Value_331(const Scaleform_ArrayData& a)
{
	memset(this, 0, sizeof(*this));
	Append(a.Data, a.Size);
	return this;
}
}   // namespace ns_Scaleform_ArrayData_ctor_Value_331

// @f4 0x142059b50  Scaleform/kernel/sf_array.h:225
namespace ns_Scaleform_ArrayData_ctor_uint64_338 {
extern "C" {
    void Scaleform_ArrayData_Append_AllocatorLH_POD_338(void* param1, void* param2, void* param3);
}

struct Scaleform_ArrayData {
    uint64_t Data;
    uint64_t Size;
    uint64_t Policy;
};

struct SourceObject {
    void* Data;
    void* Size;
};

Scaleform_ArrayData* Scaleform_ArrayData_ctor_uint64_338(Scaleform_ArrayData* self, SourceObject* a) {
    self->Data = 0;
    self->Size = 0;
    self->Policy = 0;

    void* unk_field_22 = a->Size;
    void* rdx = a->Data;

    Scaleform_ArrayData_Append_AllocatorLH_POD_338(self, rdx, unk_field_22);

    return self;
}
}   // namespace ns_Scaleform_ArrayData_ctor_uint64_338

// @f4 0x14205a1e0  Scaleform/kernel/sf_array.h:290
namespace ns_Scaleform_ArrayDataDH_ctor_AS3 {
// 32-byte script value element.
struct Value {
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    void* unk10;
    void* unk18;
};

// Copy-constructs count values from items into raw storage at destination.
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Value* destination, size_t count, const Value* items);

// Array storage: data, size and capacity.
struct ArrayPolicy {
    size_t capacity;
    ArrayPolicy() : capacity(0) {}
};

struct ValueArrayData {
    Value* data;
    size_t size;
    ArrayPolicy policy;
    ValueArrayData() : data(0), size(0) {}
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* heap, size_t newSize);
};

// Array storage that remembers the heap it allocates from.
struct Scaleform_ArrayDataDH : ValueArrayData {
    void* pHeap;
    void Append(const Value* items, size_t count) {
        if (count) {
            size_t oldSize = size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(pHeap, size + count);
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(data + oldSize, count, items);
        }
    }
    Scaleform_ArrayDataDH(const Scaleform_ArrayDataDH& other);
};

// Copy constructor: empty storage on the other array's heap, then append its values.
Scaleform_ArrayDataDH::Scaleform_ArrayDataDH(const Scaleform_ArrayDataDH& a) : pHeap(a.pHeap) {
    Append(a.data, a.size);
}
}   // namespace ns_Scaleform_ArrayDataDH_ctor_AS3

// @f4 0x14205a560  Scaleform/kernel/sf_array.h:876
namespace ns_Scaleform_ArrayLH_ctor_AS3 {
// A 32-byte Scaleform value (a type word, then its payload); opaque here.
struct Value
{
	unsigned int Flags;  // 00
	void* Bonus;         // 08
	void* m_unk10;         // 10
	void* m_unk18;         // 18
};

// Allocator::ConstructArray: copy-constructs a_count values at a_items from a_source.
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Value* a_items, unsigned __int64 a_count, const Value* a_source);

// A Scaleform array of such values: data, size, capacity (the size policy).
struct ValueArray
{
	Value* m_data;       // 00
	unsigned __int64 m_size;       // 08
	unsigned __int64 m_capacity;   // 10

	// ArrayDataBase::ResizeNoConstruct: the heap is found from the address given.
	void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(const void* a_heapAddress, unsigned __int64 a_newSize);

	void Append(const Value* a_values, unsigned __int64 a_count)
	{
		if (a_count) {
			unsigned __int64 oldSize = m_size;
			Scaleform_ArrayDataBase_ResizeNoConstruct_Value_331(this, m_size + a_count);
			Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(m_data + oldSize, a_count, a_values);
		}
	}

	ValueArray* Scaleform_ArrayData_ctor_Value_331(const ValueArray& a_other);
};

// The same array type as used by another owner here (a separately named stand-in, no extra members).
struct LocalValueArray : ValueArray
{
	LocalValueArray* Scaleform_ArrayLH_ctor_AS3(const LocalValueArray& a_other);
};

// Copy constructor: cleared to empty, then appends copies of every value of a_other.
LocalValueArray* LocalValueArray::Scaleform_ArrayLH_ctor_AS3(const LocalValueArray& a)
{
	memset(this, 0, sizeof(*this));
	Append(a.m_data, a.m_size);
	return this;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_AS3

// @f4 0x14205a6d0  Scaleform/kernel/sf_array.h:900
namespace ns_Scaleform_ArrayLH_POD_ctor_GFx {
extern "C" {
    void Scaleform_ArrayData_Append_Abc(void* param1, void* param2, void* param3);
}

struct Scaleform_ArrayLH_POD {
    uint64_t Data_Data;
    uint64_t Data_Size;
    uint64_t Data_Policy;
};

struct SourceObject {
    void* Data_Data;
    void* Data_Size;
};

Scaleform_ArrayLH_POD* Scaleform_ArrayLH_POD_ctor_GFx(Scaleform_ArrayLH_POD* self, SourceObject* a) {
    self->Data_Data = 0;
    self->Data_Size = 0;
    self->Data_Policy = 0;

    void* unk_field_22 = a->Data_Size;
    void* rdx = a->Data_Data;

    Scaleform_ArrayData_Append_Abc(self, rdx, unk_field_22);

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_POD_ctor_GFx

// @f4 0x14205a720  Scaleform/kernel/sf_array.h:900
namespace ns_Scaleform_ArrayLH_POD_ctor_uint64 {
extern "C" {
    void Scaleform_ArrayData_Append_AllocatorLH_POD_338(void* param1, void* param2, void* param3);
}

struct Scaleform_ArrayLH_POD_unsigned___int64_338 {
    uint64_t Data_Data;
    uint64_t Data_Size;
    uint64_t Data_Policy;
};

struct SourceObject {
    void* Data_Data;
    void* Data_Size;
};

Scaleform_ArrayLH_POD_unsigned___int64_338* Scaleform_ArrayLH_POD_ctor_uint64(Scaleform_ArrayLH_POD_unsigned___int64_338* self, SourceObject* a) {
    self->Data_Data = 0;
    self->Data_Size = 0;
    self->Data_Policy = 0;

    void* unk_field_22 = a->Data_Size;
    void* rdx = a->Data_Data;

    Scaleform_ArrayData_Append_AllocatorLH_POD_338(self, rdx, unk_field_22);

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_POD_ctor_uint64

// @f4 0x14205a7b0  Scaleform/kernel/sf_arraypaged.h:536
namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_ctor {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
};

void Scaleform_GFx_AS3_CallFrame_ctor_AS3_All(void*, const Scaleform::GFx::AS3::CallFrame&);

Object* Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_ctor(Object* apThis, const Scaleform::GFx::AS3::CallFrame& v)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	Scaleform_GFx_AS3_CallFrame_ctor_AS3_All(&apThis->k28, v);
	return apThis;
}
}   // namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_ctor

// @f4 0x14205a8a0
// Base constructor of the object.
void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(ConstructedObject* object);

extern const char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeShape;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeShape_ContextData_ImplMixin(ConstructedObject* object)
{
    Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(object);
    object->vtable = &Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeShape;
    return object;
}

// @f4 0x14205a8d0  Scaleform/render/Render_Context.h:960
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeShape_EntryData {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeShape[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeShape_EntryData();
};
// Base class constructor.
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeShape_EntryData()
{
    Scaleform_Render_TreeNode_NodeData_ctor_EntryData(this);
    vftable = Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeShape;
    return this;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeShape_EntryData

// @f4 0x14205a900  Scaleform/gfx/as3/as3_marshalling.h:713
union Value16_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor { int i; void* p[2]; };
struct Scaleform_GFx_AS3_Value { unsigned int Flags; unsigned int pad4; void* Bonus; Value16_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor value; };

struct Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor {
    Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor* Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor(Scaleform_GFx_AS3_Value* h, const int* v);
};

Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor* Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor::Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor(Scaleform_GFx_AS3_Value* h, const int* v)
{
    int x = *v;
    h->Flags = (h->Flags & 0xffffffe2) | 2;
    Value16_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor t;
    t.i = x;
    h->value = t;
    return this;
}

// @f4 0x14205a930  Scaleform/gfx/as3/as3_marshalling.h:758
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ASString {
struct Value
{
    uint32_t Flags;             // 0x00
    uint8_t pad[12];
    uint64_t volatile p10;      // 0x10
    uint64_t volatile p18;      // 0x18
};
struct SrcObj
{
    uint8_t pad[8];
    uint64_t pManager;                // 0x08
};
union VU { uint64_t volatile q[2]; uint32_t d[4]; };

// src: PC_PDB_2019 0x14205a930
void* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ASString(void* ret, Value* to, SrcObj** from)
{
    SrcObj* o = *from;
    VU vu;
    if ((uint64_t)o == o->pManager + 0x68)
    {
        uint64_t v = vu.q[1];
        to->Flags &= 0xffffffec;
        to->Flags |= 0xc;
        to->p10 = 0;
        to->p18 = v;
    }
    else
    {
        to->Flags &= 0xffffffea;
        to->Flags |= 0xa;
        to->p10 = (uint64_t)(*from);
        to->p18 = vu.q[1];
        ++*(uint32_t*)(to->p10 + 0x18);
    }
    return ret;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ASString

// @f4 0x14205a990  Scaleform/kernel/sf_bitset.h:42
namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_AS3_All {
// src: PC_PDB_2019 0x14205a990
extern "C" void memcpy_2(void* dst, const void* src, uint64_t n);
struct AllocVtbl {
    uint64_t pad0[10];
    void* (*init)(void* self, uint64_t size, void* ext);
    uint64_t pad58[4];
    void* (*GetAllocHeap)(void* self, void* data);
};
struct AllocObject { AllocVtbl* vtbl; };
extern AllocObject* Scaleform_Memory_pGlobalHeap;
struct ExtFlags {
    uint32_t value;
    ExtFlags() : value(0x155) {}
};
struct FixedBitSetBase {
    unsigned char* pData;
    uint32_t BitsCount;
    FixedBitSetBase(const FixedBitSetBase& other);
};
FixedBitSetBase::FixedBitSetBase(const FixedBitSetBase& other)
{
    this->BitsCount = other.BitsCount;
    uint32_t nbytes = (this->BitsCount + 7) >> 3;
    void* p = Scaleform_Memory_pGlobalHeap->vtbl->GetAllocHeap(Scaleform_Memory_pGlobalHeap, other.pData);
    AllocVtbl* vt = ((AllocObject*)p)->vtbl;
    ExtFlags ext;
    unsigned char* result = (unsigned char*)vt->init(p, nbytes, &ext);
    this->pData = result;
    memcpy_2(result, other.pData, nbytes);
}
}   // namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_AS3_All

// @f4 0x14205aa00  Scaleform/kernel/sf_bitset.h:35
namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_uint {
// What an allocation is for.
struct AllocInfo {
    AllocInfo(uint32_t id) : statId(id) {}

    uint32_t statId;
};

// A memory heap; only the allocating function is used here.
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(size_t size, const AllocInfo& info);
};

// A set of bits kept in a block from a heap.
struct Scaleform_FixedBitSetBase {
    Scaleform_FixedBitSetBase(MemoryHeap* heap, uint32_t count);

    uint8_t* pData;
    uint32_t BitsCount;
};

// Allocates room for the given number of bits and clears them all.
Scaleform_FixedBitSetBase::Scaleform_FixedBitSetBase(MemoryHeap* pheapAddr, uint32_t bitsCount) : BitsCount(bitsCount)
{
    uint32_t byteCount = (bitsCount + 7) >> 3;
    pData = static_cast<uint8_t*>(pheapAddr->Alloc(byteCount, AllocInfo(0x155)));
    memset(pData, 0, byteCount);
}
}   // namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_uint

// @f4 0x14205aa60  Scaleform/kernel/sf_bitset.h:35
namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor {
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void* AllocAutoHeap(void* owner, size_t size, int32_t* flags);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Scaleform_FixedBitSetBase {
    Scaleform_FixedBitSetBase* Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor(void* owner, uint32_t count);

    uint8_t* pData;
    uint32_t BitsCount;
};

// Allocates and clears storage for count bits.
Scaleform_FixedBitSetBase* Scaleform_FixedBitSetBase::Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor(void* pheapAddr, uint32_t count) {
    this->BitsCount = count;
    uint32_t bytes = (count + 7) >> 3;
    int32_t flags = 0x143;
    pData = static_cast<uint8_t*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, bytes, &flags));
    memset(pData, 0, bytes);
    return this;
}
}   // namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor

// @f4 0x14205aac0
void Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(void* apThis);

void* Scaleform_FixedBitSetDH_341_ctor_AS3_All(void* apThis)
{
	Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(apThis);
	return apThis;
}

// @f4 0x14205aae0  Scaleform/kernel/sf_bitset.h:114
namespace Scaleform {
struct MemoryHeap {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* Alloc(size_t size, const uint32_t* hint) = 0;
};
}

struct FixedBitSetData {
    void* pData;
    uint32_t BitsCount;
};

// src: PDB 1.10.155
FixedBitSetData* Scaleform_FixedBitSetDH_341_ctor_MemoryHeap(FixedBitSetData* self, Scaleform::MemoryHeap* alloc, uint32_t bitCount)
{
    uint32_t byteCount = (bitCount + 7) >> 3;
    self->BitsCount = bitCount;
    uint32_t hint = 341;
    void* data = alloc->Alloc(byteCount, &hint);
    self->pData = data;
    memset(data, 0, byteCount);
    return self;
}

// @f4 0x14205ab40  Scaleform/kernel/sf_bitset.h:105
namespace ns_Scaleform_FixedBitSetLH_323_ctor {
// src: Scaleform SDK, Src/Kernel/SF_BitSet.h (FixedBitSetBase / FixedBitSetLH)
struct Scaleform_FixedBitSetLH_323
{
    unsigned char* pData;    // 0x00
    unsigned int BitsCount;  // 0x08
};


struct MemoryHeap
{
    void** vtable;
};

typedef void* (*AllocAutoHeapFn)(MemoryHeap* heap, const void* heapAddr,
                                  size_t size, const AllocInfo* info);

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void memset_2(void* dst, int value, size_t count);

// Allocates and clears a bit set of bitsCount bits from the Scaleform global heap.
Scaleform_FixedBitSetLH_323* Scaleform_FixedBitSetLH_323_ctor(Scaleform_FixedBitSetLH_323* self, unsigned int bitsCount)
{
    self->BitsCount = bitsCount;
    unsigned int dataLen = (self->BitsCount + 7) / 8;
    AllocInfo info;
    info.StatId = 0x143;
    self->pData = (unsigned char*)((AllocAutoHeapFn)Scaleform_Memory_pGlobalHeap->vtable[14])(
        Scaleform_Memory_pGlobalHeap, self, dataLen, &info);
    memset_2(self->pData, 0, dataLen);
    return self;
}
}   // namespace ns_Scaleform_FixedBitSetLH_323_ctor

// @f4 0x14205ae70  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDefImpl_AS3_All {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct Scaleform_HashNode {
    void* First;
    void* Second_pMovieDef;
    uint32_t Second_UseCnt;
    uint32_t unk14;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_ctor_GFx_MovieDefImpl_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* src)
{
    self->First = src->First;
    void* p = src->Second_pMovieDef;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->Second_pMovieDef = src->Second_pMovieDef;
    self->Second_UseCnt = src->Second_UseCnt;
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDefImpl_AS3_All

// @f4 0x14205aeb0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_NodeRef {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Src {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Scaleform_HashNode {
    void* First;
    void* Second_pMovieDef;
    uint32_t Second_UseCnt;
    uint32_t unk14;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_ctor_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_NodeRef(Scaleform_HashNode* self, Src* src)
{
    void* v = *reinterpret_cast<void**>(src->unk00);
    self->First = v;
    void* p = src->unk08;
    void* q = *reinterpret_cast<void**>(p);
    if (q != nullptr) {
        Scaleform_GFx_Resource_AddRef(q);
    }
    self->Second_pMovieDef = *reinterpret_cast<void**>(p);
    self->Second_UseCnt = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_NodeRef

// @f4 0x14205af00  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All {
struct Scaleform_HashNode {
    uint32_t First_Flags;
    uint8_t unknown4[4];
    uint64_t First_Name;
    uint32_t Second_Flags;
    uint8_t unknown14[4];
    uint64_t Second_Bonus;
    uint64_t field20;
    uint64_t Second_value_2;
};

struct ObservedLayout1 {
    uint32_t First_Flags;
    uint8_t unknown4[4];
    uint64_t First_Name;
    uint32_t Second_Flags;
    uint8_t unknown14[4];
    uint64_t Second_Bonus;
    uint64_t field20;
    uint64_t Second_value_2;
};

uint64_t Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(ObservedLayout1* typed1, const Scaleform_HashNode* src)
{
    const uint32_t value1 = src->First_Flags;
    typed1->First_Flags = value1;
    const uint64_t value71 = src->First_Name;
    typed1->First_Name = value71;
    *reinterpret_cast<uint32_t*>(value71 + 0x18) = (*reinterpret_cast<const uint32_t*>(value71 + 0x18) + 1);
    const uint32_t value181 = src->Second_Flags;
    typed1->Second_Flags = value181;
    const uint64_t value241 = src->Second_Bonus;
    typed1->Second_Bonus = value241;
    const uint64_t value321 = src->field20;
    typed1->field20 = value321;
    const uint64_t value401 = src->Second_value_2;
    typed1->Second_value_2 = value401;
    const uint32_t value481 = src->Second_Flags;
    if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value481 >> 9)) & 1) == 0)) {
            const uint64_t value691 = src->Second_Bonus;
            *reinterpret_cast<uint32_t*>(value691) = (*reinterpret_cast<const uint32_t*>(value691) + 1);
        } else {
            if (!((value481 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value481 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value961 = src->Second_value_2;
                            if (!(value961 == 0)) {
                                const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value961 + 0x20);
                                *reinterpret_cast<uint32_t*>(value961 + 0x20) = ((value1111 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1021 = src->field20;
                        if (!(value1021 == 0)) {
                            const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value1021 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1021 + 0x20) = ((value1111 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1281 = src->field20;
                *reinterpret_cast<uint32_t*>(value1281 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1281 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All

// @f4 0x14205af90  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef {
struct ObservedLayout2 {
    uint64_t pFirst;
    uint64_t pSecond;
};

struct Scaleform_HashNode {
    uint32_t First_Flags;
    uint8_t unknown4[4];
    uint64_t First_Name;
    uint32_t Second_Flags;
    uint8_t unknown14[4];
    uint64_t Second_Bonus;
    uint64_t field20;
    uint64_t Second_value_2;
};

uint64_t Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(Scaleform_HashNode* typed1, const ObservedLayout2* src)
{
    const uint64_t value1 = src->pFirst;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(value1);
    typed1->First_Flags = value61;
    const uint64_t value111 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    typed1->First_Name = value111;
    *reinterpret_cast<uint32_t*>(value111 + 0x18) = (*reinterpret_cast<const uint32_t*>(value111 + 0x18) + 1);
    const uint64_t value221 = src->pSecond;
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(value221);
    typed1->Second_Flags = value261;
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value221 + 0x8);
    typed1->Second_Bonus = value321;
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
    typed1->field20 = value401;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value221 + 0x18);
    typed1->Second_value_2 = value481;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(value221);
    if (!(static_cast<int32_t>((value561 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value561 >> 9)) & 1) == 0)) {
            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(value221 + 0x8);
            *reinterpret_cast<uint32_t*>(value771) = (*reinterpret_cast<const uint32_t*>(value771) + 1);
        } else {
            if (!((value561 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value561 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value561 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value561 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(value221 + 0x18);
                            if (!(value1041 == 0)) {
                                const uint32_t value1191 = *reinterpret_cast<const uint32_t*>(value1041 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1041 + 0x20) = ((value1191 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1101 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
                        if (!(value1101 == 0)) {
                            const uint32_t value1191 = *reinterpret_cast<const uint32_t*>(value1101 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1101 + 0x20) = ((value1191 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
                *reinterpret_cast<uint32_t*>(value1361 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1361 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef

// @f4 0x14205b030  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_AbcMultinameHash_AS3_All {
struct Key { unsigned __int64 NsInd; __int64 NextMnInd; };   // the members used here
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace { layout::AS3_Instances_fl_Namespace* pObject; };   // the members used here
struct HashNode { Key First; Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace Second; };   // the members used here

uint64_t Scaleform_HashNode_ctor_GFx_AS3_AbcMultinameHash_AS3_All(HashNode* self, HashNode* src)
{
    const uint64_t value1 = src->First.NsInd;
    self->First.NsInd = value1;
    const uint64_t value3 = src->First.NextMnInd;
    self->First.NextMnInd = value3;
    layout::AS3_Instances_fl_Namespace* value5 = src->Second.pObject;
    self->Second.pObject = value5;
    if (value5 == 0) {
        return reinterpret_cast<uint64_t>(self);
    }
    const uint32_t value7 = value5->RefCount;
    value5->RefCount = ((value7 + 1) & 0x8fbfffffu);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_AbcMultinameHash_AS3_All

// @f4 0x14205b060  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_AbcMultinameHash_AS3_All_2 {
struct Scaleform_GFx_AS3_AbcMultinameHash_Key
{
    uint64_t NsInd;
    uint64_t NextMnInd;
};

struct SourceB
{
    uint64_t unk00;
};

struct Scaleform_HashNode
{
    uint64_t First_NsInd;
    uint64_t First_NextMnInd;
    void* Second;
};

struct Scaleform_GFx_AS3_Instances_fl_Namespace
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
};

struct Scaleform_HashNode_NodeRef
{
    Scaleform_GFx_AS3_AbcMultinameHash_Key* pFirst;
    SourceB* pSecond;
};

Scaleform_HashNode* Scaleform_HashNode_ctor_GFx_AS3_AbcMultinameHash_AS3_All_2(Scaleform_HashNode* out, Scaleform_HashNode_NodeRef* src)
{
    Scaleform_GFx_AS3_AbcMultinameHash_Key* a = src->pFirst;
    out->First_NsInd = a->NsInd;
    out->First_NextMnInd = a->NextMnInd;

    Scaleform_GFx_AS3_Instances_fl_Namespace* flagged = (Scaleform_GFx_AS3_Instances_fl_Namespace*)src->pSecond->unk00;
    out->Second = flagged;
    if (flagged != 0)
    {
        uint32_t flags = flagged->RefCount;
        flags = (flags + 1) & 0x8fbfffff;
        flagged->RefCount = flags;
    }
    return out;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_AbcMultinameHash_AS3_All_2

// @f4 0x14205b0a0  Scaleform/kernel/sf_hash.h:1147
struct LocalA
{
    char pad00[0x18];
    uint32_t RefCount;      // 0x18
};

struct LocalB
{
    char pad00[0x20];
    uint32_t RefCount;         // 0x20
};

struct Handle
{
    LocalA* First_Name;     // 0x00
    LocalB* First_pNs;    // 0x08
    void* Second;            // 0x10

    Handle* Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_AS3_All(const Handle* other);
};

Handle* Handle::Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_AS3_All(const Handle* other)
{
    First_Name = other->First_Name;
    ++First_Name->RefCount;
    First_pNs = other->First_pNs;
    if (First_pNs)
        First_pNs->RefCount = (First_pNs->RefCount + 1) & 0x8fbfffff;
    Second = other->Second;
    return this;
}

// @f4 0x14205b0e0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_AS3_All_2 {
struct Inner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Mid {
    Inner* unk00;
    Inner* unk08;
};

struct Scaleform_HashNode_NodeRef {
    Mid* pFirst;
    void* pSecond;
};

struct Scaleform_HashNode {
    Inner* First_Name;
    Inner* First_pNs;
    void* Second;
};

extern "C" Scaleform_HashNode* Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_AS3_All_2(Scaleform_HashNode* self, Scaleform_HashNode_NodeRef* src)
{
    Mid* mid = src->pFirst;
    Inner* a = mid->unk00;
    self->First_Name = a;
    ++a->unk18;
    Inner* b = mid->unk08;
    self->First_pNs = b;
    if (b != nullptr) {
        uint32_t v = b->unk20;
        ++v;
        v &= 0x8FBFFFFF;
        b->unk20 = v;
    }
    Mid* mid2 = static_cast<Mid*>(src->pSecond);
    self->Second = mid2->unk00;
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_AS3_All_2

// @f4 0x14205b120  Scaleform/kernel/sf_hash.h:1147
uint64_t Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_bool_AS3_All(uint64_t self, uint64_t src)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(src);
    *reinterpret_cast<uint64_t*>(self) = value1;
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1 + 0x18) + 1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(src + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value4;
    if (value4 == 0) {
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(src + 0x10);
        *reinterpret_cast<uint8_t*>(self + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        return self;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value4 + 0x20);
    *reinterpret_cast<uint32_t*>(value4 + 0x20) = ((value6 + 1) & 0x8fbfffffu);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(src + 0x10);
    *reinterpret_cast<uint8_t*>(self + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return self;
}

// @f4 0x14205b150  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_bool_2_Key_HashFunctor_NodeRef {

// Flags object linked from the source block.  src: reasoned name
struct Namespace {
    char pad000[0x20];
    uint32_t RefCount;     // +0x20
};

// Two pointers selected by the source.  src: reasoned name
struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
    ASStringNode* Name;  // +0
    Namespace* pNs; // +8
};

// Source of the copy.  src: reasoned name
struct Scaleform_HashNode_NodeRef {
    Scaleform_GFx_AS3_MultinameHash_bool_2_Key* pFirst; // +0
    uint8_t* pSecond;      // +8
};

// Result of the copy.  src: reasoned name
struct Scaleform_HashNode {
    ASStringNode* First_Name;  // +0
    Namespace* First_pNs; // +8
    uint8_t Second;       // +0x10
};

// Copies the selected object, its flags and the mode byte.  src: reasoned name
Scaleform_HashNode* Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_bool_2_Key_HashFunctor_NodeRef(Scaleform_HashNode* dst, Scaleform_HashNode_NodeRef* src)
{
    Scaleform_GFx_AS3_MultinameHash_bool_2_Key* block = src->pFirst;
    ASStringNode* object = block->Name;
    dst->First_Name = object;
    ++object->RefCount;

    Namespace* flags = block->pNs;
    dst->First_pNs = flags;
    if (flags) {
        uint32_t value = flags->RefCount;
        value = (value + 1) & 0x8fbfffff;
        flags->RefCount = value;
    }

    dst->Second = *src->pSecond;
    return dst;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_MultinameHash_bool_2_Key_HashFunctor_NodeRef

// @f4 0x14205b190  Scaleform/kernel/sf_hash.h:1147
struct Scaleform_HashNode_ctor_ASStringNode_Src {
    uint64_t First;
    uint32_t Second;
};

struct Scaleform_HashNode_ctor_ASStringNode_Ref {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" Scaleform_HashNode_ctor_ASStringNode_Src* Scaleform_HashNode_ctor_ASStringNode(Scaleform_HashNode_ctor_ASStringNode_Src* self, Scaleform_HashNode_ctor_ASStringNode_Src* src)
{
    uint64_t ptr = src->First;
    if (ptr != 0)
    {
        Scaleform_HashNode_ctor_ASStringNode_Ref* ref = reinterpret_cast<Scaleform_HashNode_ctor_ASStringNode_Ref*>(ptr);
        ++ref->unk18;
    }

    self->First = src->First;
    self->Second = src->Second;
    return self;
}

// @f4 0x14205b1b0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_Ptr_GFx_ASStringNode_ulong_AS3_ASStringNodePtrHashFunc_NodeRef {
// src: PC_PDB_2019 0x14205b1b0
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNode
{
public:
    uint8_t pad[0x18];
    volatile uint32_t RefCount;   // 0x18
    void AddRef() { ++RefCount; }
};
class Ptr
{
public:
    ASStringNode* pObject;
    Ptr() : pObject(0) {}
    Ptr(const Ptr& o)
    {
        if (o.pObject)
            o.pObject->AddRef();
        pObject = o.pObject;
    }
};
}}}

struct NodeRef
{
    const Scaleform::GFx::AS3::Ptr* pFirst;   // 0x00
    const uint32_t* pSecond;                  // 0x08
};
struct HashNode
{
    Scaleform::GFx::AS3::Ptr First;  // 0x00
    uint32_t Second;                 // 0x08
    HashNode(const NodeRef& src);
};

HashNode::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}
}   // namespace ns_Scaleform_HashNode_ctor_Ptr_GFx_ASStringNode_ulong_AS3_ASStringNodePtrHashFunc_NodeRef

// @f4 0x14205b1e0  Scaleform/kernel/sf_hash.h:1147
struct Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Shared
{
    uint8_t  unk00[0x18];
    uint32_t RefCount; // 0x18
};

// Reasoned: a handle (a counted reference and an owner); the copy constructor.
struct Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Handle
{
    Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Handle* Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All(const Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Handle& other);

    Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Shared* First; // 0x00
    void*                 Second;  // 0x08
};

Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Handle* Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Handle::Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All(const Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_AS3_All_Handle& other)
{
    First = other.First;
    ++First->RefCount;
    Second = other.Second;
    return this;
}

// @f4 0x14205b200  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_StickyVarNode_ASStringHashFunctor_NodeRef {
struct RefCounted {
  uint64_t data0;
  uint64_t data1;
  uint64_t data2;
  uint32_t references;
};

struct Scaleform_HashNode_NodeRef {
  RefCounted **pFirst;
  RefCounted **pSecond;
};

struct Scaleform_HashNode {
  RefCounted *First;
  RefCounted *Second;
};

Scaleform_HashNode *Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_StickyVarNode_ASStringHashFunctor_NodeRef(Scaleform_HashNode *output, Scaleform_HashNode_NodeRef *src) {
  output->First = *src->pFirst;
  ++output->First->references;
  output->Second = *src->pSecond;
  return output;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_ASString_MovieImpl_StickyVarNode_ASStringHashFunctor_NodeRef

// @f4 0x14205b220  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All {
struct Scaleform_HashNode {
    uint64_t First;
    uint32_t Second_Flags;
    uint8_t unknownc[4];
    uint64_t Second_Bonus;
    uint64_t field18;
    uint64_t Second_value_2;
};

struct ObservedLayout1 {
    uint64_t First;
    uint32_t Second_Flags;
    uint8_t unknownc[4];
    uint64_t Second_Bonus;
    uint64_t field18;
    uint64_t Second_value_2;
};

uint64_t Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All(ObservedLayout1* typed1, const Scaleform_HashNode* src)
{
    const uint64_t value1 = src->First;
    typed1->First = value1;
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1 + 0x18) + 1);
    const uint32_t value121 = src->Second_Flags;
    typed1->Second_Flags = value121;
    const uint64_t value181 = src->Second_Bonus;
    typed1->Second_Bonus = value181;
    const uint64_t value261 = src->field18;
    typed1->field18 = value261;
    const uint64_t value341 = src->Second_value_2;
    typed1->Second_value_2 = value341;
    const uint32_t value421 = src->Second_Flags;
    if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value421 >> 9)) & 1) == 0)) {
            const uint64_t value631 = src->Second_Bonus;
            *reinterpret_cast<uint32_t*>(value631) = (*reinterpret_cast<const uint32_t*>(value631) + 1);
        } else {
            if (!((value421 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value421 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value901 = src->Second_value_2;
                            if (!(value901 == 0)) {
                                const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value901 + 0x20);
                                *reinterpret_cast<uint32_t*>(value901 + 0x20) = ((value1051 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value961 = src->field18;
                        if (!(value961 == 0)) {
                            const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value961 + 0x20);
                            *reinterpret_cast<uint32_t*>(value961 + 0x20) = ((value1051 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1221 = src->field18;
                *reinterpret_cast<uint32_t*>(value1221 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1221 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All

// @f4 0x14205b2b0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_NodeRef {
struct ObservedLayout2 {
    uint64_t pFirst;
    uint64_t pSecond;
};

struct Scaleform_HashNode {
    uint64_t First;
    uint32_t Second_Flags;
    uint8_t unknownc[4];
    uint64_t Second_Bonus;
    uint64_t field18;
    uint64_t Second_value_2;
};

uint64_t Scaleform_HashNode_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_NodeRef(Scaleform_HashNode* typed1, const ObservedLayout2* src)
{
    const uint64_t value1 = src->pFirst;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(value1);
    typed1->First = value61;
    *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    const uint64_t value161 = src->pSecond;
    const uint32_t value201 = *reinterpret_cast<const uint32_t*>(value161);
    typed1->Second_Flags = value201;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
    typed1->Second_Bonus = value261;
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
    typed1->field18 = value341;
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value161 + 0x18);
    typed1->Second_value_2 = value421;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(value161);
    if (!(static_cast<int32_t>((value501 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value501 >> 9)) & 1) == 0)) {
            const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
            *reinterpret_cast<uint32_t*>(value711) = (*reinterpret_cast<const uint32_t*>(value711) + 1);
        } else {
            if (!((value501 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value501 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value501 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value501 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value981 = *reinterpret_cast<const uint64_t*>(value161 + 0x18);
                            if (!(value981 == 0)) {
                                const uint32_t value1131 = *reinterpret_cast<const uint32_t*>(value981 + 0x20);
                                *reinterpret_cast<uint32_t*>(value981 + 0x20) = ((value1131 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
                        if (!(value1041 == 0)) {
                            const uint32_t value1131 = *reinterpret_cast<const uint32_t*>(value1041 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1041 + 0x20) = ((value1131 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1301 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
                *reinterpret_cast<uint32_t*>(value1301 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1301 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_NodeRef

// @f4 0x14205b340  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Abc_AS3_All {
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits { layout::InstanceTraits_Traits* pObject; };   // the members used here
struct Scaleform_HashNode { layout::Abc_MbiInd First; char pad04[0x4]; Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits Second; };   // the members used here

uint64_t Scaleform_HashNode_ctor_GFx_AS3_Abc_AS3_All(Scaleform_HashNode* self, Scaleform_HashNode* src)
{
    const uint32_t value1 = src->First.Ind;
    self->First.Ind = value1;
    layout::InstanceTraits_Traits* value3 = src->Second.pObject;
    self->Second.pObject = value3;
    if (value3 == 0) {
        return reinterpret_cast<uint64_t>(self);
    }
    const uint32_t value5 = value3->RefCount;
    value3->RefCount = ((value5 + 1) & 0x8fbfffffu);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Abc_AS3_All

// @f4 0x14205b370  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Abc_AS3_All_2 {
struct Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits { layout::InstanceTraits_Traits* pObject; };   // the members used here
struct Scaleform_HashNode { layout::Abc_MbiInd First; char pad04[0x4]; Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits Second; };   // the members used here
struct NodeRef { const layout::Abc_MbiInd* pFirst; const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits* pSecond; };   // the members used here

uint64_t Scaleform_HashNode_ctor_GFx_AS3_Abc_AS3_All_2(Scaleform_HashNode* self, NodeRef* src)
{
    const layout::Abc_MbiInd* value1 = src->pFirst;
    const uint32_t value2 = value1->Ind;
    self->First.Ind = value2;
    const Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_InstanceTraits_Traits* value4 = src->pSecond;
    layout::InstanceTraits_Traits* value5 = value4->pObject;
    self->Second.pObject = value5;
    if (value5 == 0) {
        return reinterpret_cast<uint64_t>(self);
    }
    const uint32_t value7 = value5->RefCount;
    value5->RefCount = ((value7 + 1) & 0x8fbfffffu);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_AS3_Abc_AS3_All_2

// @f4 0x14205b3a0  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_ParagraphFormat(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b3b0  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_TextFormat(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b3c0  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_AutoPtr(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b3d0  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_Function(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b3e0  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_int64(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b3f0  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_WeakProxy(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b400  Scaleform/kernel/sf_hash.h:914
struct Scaleform_HashSet_ctor_MovieDefImpl_Object {
    void* pTable;
};

// Constructor: clears the single pointer member.
Scaleform_HashSet_ctor_MovieDefImpl_Object* Scaleform_HashSet_ctor_MovieDefImpl(Scaleform_HashSet_ctor_MovieDefImpl_Object* object)
{
    object->pTable = 0;
    return object;
}

// @f4 0x14205b410  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_Object(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b420  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_AbcMultinameHash(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b430  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_ulong_ASStringNodePtrHashFunc(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b440  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_ASString(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b450  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_Abc(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b460  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_HashsetEntry(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b470  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_SPtr_GASRefCountBase(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b480  Scaleform/kernel/sf_hash.h:914
Pointer* Scaleform_HashSet_ctor_GlobalObjectScript(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b490  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_ParagraphFormat(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b4a0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_TextFormat(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b4b0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_AutoPtr(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b4c0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_Function(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b4d0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_int64(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b4e0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_WeakProxy(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b4f0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_MovieDefImpl(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b500  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_Object(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b510  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_AbcMultinameHash(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b520  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_ClassTraits(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b530  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_bool(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b540  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_ulong_ASStringNodePtrHashFunc(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b550  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_MovieImpl(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b560  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_Value_ASStringHashFunctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b570  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_Abc(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b580  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_HashsetEntry(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b590  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_SPtr_GASRefCountBase(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b5a0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_GlobalObjectScript(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b5b0  Scaleform/kernel/sf_hash.h:196
Pointer* Scaleform_HashSetBase_ctor_ASString_AllocatorDH(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b5c0  Scaleform/kernel/sf_hash.h:995
namespace ns_Scaleform_HashSetDH_ctor_ClassTraits {
// A pair of an empty link and a value pointer.
struct Scaleform_HashSetDH
{
	void* pTable;   // 00
	void* pHeap;  // 08

	Scaleform_HashSetDH* Scaleform_HashSetDH_ctor_ClassTraits(void* a_value);
};

// Clears the link and sets the value; returns this pair.
Scaleform_HashSetDH* Scaleform_HashSetDH::Scaleform_HashSetDH_ctor_ClassTraits(void* pheap)
{
	pTable = 0;
	pHeap = pheap;
	return this;
}
}   // namespace ns_Scaleform_HashSetDH_ctor_ClassTraits

// @f4 0x14205b5d0  Scaleform/kernel/sf_hash.h:995
namespace ns_Scaleform_HashSetDH_ctor_bool {
// A pair of an empty link and a value pointer.
struct Scaleform_HashSetDH
{
	void* pTable;   // 00
	void* pHeap;  // 08

	Scaleform_HashSetDH* Scaleform_HashSetDH_ctor_bool(void* a_value);
};

// Clears the link and sets the value; returns this pair.
Scaleform_HashSetDH* Scaleform_HashSetDH::Scaleform_HashSetDH_ctor_bool(void* pheap)
{
	pTable = 0;
	pHeap = pheap;
	return this;
}
}   // namespace ns_Scaleform_HashSetDH_ctor_bool

// @f4 0x14205b5e0  Scaleform/kernel/sf_hash.h:995
namespace ns_Scaleform_HashSetDH_ctor_ASString {
// A pair of an empty link and a value pointer.
struct Scaleform_HashSetDH
{
	void* pTable;   // 00
	void* pHeap;  // 08

	Scaleform_HashSetDH* Scaleform_HashSetDH_ctor_ASString(void* a_value);
};

// Clears the link and sets the value; returns this pair.
Scaleform_HashSetDH* Scaleform_HashSetDH::Scaleform_HashSetDH_ctor_ASString(void* pheap)
{
	pTable = 0;
	pHeap = pheap;
	return this;
}
}   // namespace ns_Scaleform_HashSetDH_ctor_ASString

// @f4 0x14205b5f0  Scaleform/kernel/sf_hash.h:973
Pointer* Scaleform_HashSetLH_ctor_ParagraphFormat(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b600  Scaleform/kernel/sf_hash.h:973
Pointer* Scaleform_HashSetLH_ctor_TextFormat(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b610  Scaleform/kernel/sf_hash.h:973
Pointer* Scaleform_HashSetLH_ctor_GASRefCountBase(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b620  Scaleform/kernel/sf_hash.h:973
Pointer* Scaleform_HashSetLH_ctor_Instances(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b630  Scaleform/kernel/sf_hash.h:1079
Pointer* Scaleform_HashSetUncachedLH_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b640  Scaleform/kernel/sf_hash.h:1477
Pointer* Scaleform_HashUncachedLH_ctor_int(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b650  Scaleform/kernel/sf_hash.h:1477
Pointer* Scaleform_HashUncachedLH_ctor_int64(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b660  Scaleform/kernel/sf_hash.h:1477
Pointer* Scaleform_HashUncachedLH_ctor_MovieDefImpl(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b670  Scaleform/kernel/sf_hash.h:1477
Pointer* Scaleform_HashUncachedLH_ctor_Ptr(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b680  Scaleform/kernel/sf_hash.h:1477
Pointer* Scaleform_HashUncachedLH_ctor_ASString(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x14205b690  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_GASRefCountBase_AS3_All {
struct Scaleform_HashsetCachedEntry
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint64_t Value;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_Source
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint64_t Value;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

extern "C" Scaleform_HashsetCachedEntry* Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash(Scaleform_HashsetCachedEntry* self, Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_Source* e)
{
    self->NextInChain = e->NextInChain;
    self->HashValue = e->HashValue;

    uint64_t counter_ptr_raw = e->Value;
    self->Value = counter_ptr_raw;

    if (counter_ptr_raw != 0)
    {
        Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_CounterObject* counter_obj = (Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_CounterObject*)counter_ptr_raw;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_GASRefCountBase_AS3_All

// @f4 0x14205b6c0  Scaleform/kernel/sf_hash.h:155
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_GASRefCountBase_FixedSizeHash_int64 {
// The reference-counted payload whose flags word is at +0x20.  src: reasoned name
struct GASRefCountBase {
    char pad00[0x20];
    uint32_t RefCount;   // +0x20
};

// The object filled in here.  src: reasoned name
struct Scaleform_HashsetCachedEntry {
    void* NextInChain;      // +0x00
    char pad08[0x08];
    GASRefCountBase* Value; // +0x10
};

// Stores the value and the payload, taking the payload reference.  src: reasoned name
Scaleform_HashsetCachedEntry* Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_int64(Scaleform_HashsetCachedEntry* self, GASRefCountBase** key, void* next)
{
    self->NextInChain = next;

    GASRefCountBase* payload = *key;
    self->Value = payload;
    if (payload != NULL) {
        payload->RefCount = (payload->RefCount + 1) & 0x8fbfffff;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_GASRefCountBase_FixedSizeHash_int64

// @f4 0x14205b6f0  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_Instances_AS3_All {
struct Scaleform_HashsetCachedEntry
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint64_t Value;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_Source
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint64_t Value;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

extern "C" Scaleform_HashsetCachedEntry* Scaleform_HashsetCachedEntry_ctor_AS3_All(Scaleform_HashsetCachedEntry* self, Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_Source* e)
{
    self->NextInChain = e->NextInChain;
    self->HashValue = e->HashValue;

    uint64_t counter_ptr_raw = e->Value;
    self->Value = counter_ptr_raw;

    if (counter_ptr_raw != 0)
    {
        Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_CounterObject* counter_obj = (Scaleform_HashsetCachedEntry_ctor_AS3_SPtr_GASRefCountBase_FixedSizeHash_CounterObject*)counter_ptr_raw;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_Instances_AS3_All

// @f4 0x14205b720  Scaleform/kernel/sf_hash.h:155
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_Instances_fl_GlobalObjectScript_FixedSizeHash_int64 {
struct GlobalObjectScript { char pad00[0x20]; unsigned long RefCount; };   // the members used here
struct Scaleform_GFx_AS3_SPtr { GlobalObjectScript* pObject; };   // the members used here
struct HashsetCachedEntry { __int64 NextInChain; char pad08[0x8]; Scaleform_GFx_AS3_SPtr Value; };   // the members used here

uint64_t Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_Instances_fl_GlobalObjectScript_FixedSizeHash_int64(HashsetCachedEntry* self, Scaleform_GFx_AS3_SPtr* key, uint64_t next)
{
    self->NextInChain = next;
    GlobalObjectScript* value2 = key->pObject;
    self->Value.pObject = value2;
    if (value2 == 0) {
        return reinterpret_cast<uint64_t>(self);
    }
    const uint32_t value4 = value2->RefCount;
    value2->RefCount = ((value4 + 1) & 0x8fbfffffu);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_SPtr_Instances_fl_GlobalObjectScript_FixedSizeHash_int64

// @f4 0x14205b750  Scaleform/kernel/sf_hash.h:153
struct Scaleform_HashsetCachedEntry_ctor_ASString_FixedSizeHash_Struct {
    uint64_t NextInChain;
    uint64_t HashValue;
    struct Scaleform_HashsetCachedEntry_ctor_ASString_FixedSizeHash_Target {
        uint64_t pData;
        uint64_t pManager;
        uint64_t unk10;
        uint32_t RefCount;
    }* Value;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_ASString_FixedSizeHash_Struct* Scaleform_HashsetCachedEntry_ctor_ASString_FixedSizeHash(Scaleform_HashsetCachedEntry_ctor_ASString_FixedSizeHash_Struct* self, Scaleform_HashsetCachedEntry_ctor_ASString_FixedSizeHash_Struct* source)
{
    self->NextInChain = source->NextInChain;
    self->HashValue = source->HashValue;
    self->Value = source->Value;
    self->Value->RefCount++;

    return self;
}

// @f4 0x14205b770  Scaleform/kernel/sf_hash.h:155
// An object with a plain (non-atomic) reference count at 0x18.
struct Scaleform_HashsetCachedEntry_ctor_ASString_int64_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// Reasoned: a handle holding an owner and a counted reference.
struct Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle
{
    Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle(Scaleform_HashsetCachedEntry_ctor_ASString_int64_Shared* const& s, void* o) : NextInChain(o), shared(s) { ++shared->refCount; }
    Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle* Scaleform_HashsetCachedEntry_ctor_ASString_int64(Scaleform_HashsetCachedEntry_ctor_ASString_int64_Shared* const& shared, void* owner);

    void*                 NextInChain;  // 0x00
    uint64_t              HashValue;
    Scaleform_HashsetCachedEntry_ctor_ASString_int64_Shared* shared; // 0x10
};

Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle* Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle::Scaleform_HashsetCachedEntry_ctor_ASString_int64(Scaleform_HashsetCachedEntry_ctor_ASString_int64_Shared* const& s, void* o)
{
    this->Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle::Scaleform_HashsetCachedEntry_ctor_ASString_int64_Handle(s, o);
    return this;
}

// @f4 0x14205b790  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All {
struct Scaleform_HashNode
{
    uint32_t First;
    uint8_t unknown004[0x4];
    void* Second;
};

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain;
    uint8_t unknown008[0x8];
    uint32_t Value_First;
    uint8_t unknown014[0x4];
    void* Value_Second;
};

struct Counter
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All(Scaleform_HashsetCachedNodeEntry* result, const Scaleform_HashNode* key, void* next)
{
    result->NextInChain = next;
    result->Value_First = key->First;
    void* pointer = key->Second;
    result->Value_Second = pointer;
    if (pointer != nullptr)
    {
        Counter* counter = static_cast<Counter*>(pointer);
        counter->count = (counter->count + 1) & 0x8fbfffff;
    }
    return result;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All

// @f4 0x14205b7c0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_2 {
struct Function
{
    uint8_t unknown000[0x20];
    uint32_t RefCount;
};

struct Scaleform_HashNode_NodeRef
{
    uint32_t* pFirst;
    Function** pSecond;
};

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain;
    uint8_t unknown008[0x8];
    uint32_t Value_First;
    uint8_t unknown014[0x4];
    Function* Value_Second;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_2(Scaleform_HashsetCachedNodeEntry* object, Scaleform_HashNode_NodeRef* keyRef, void* next)
{
    object->NextInChain = next;
    object->Value_First = *keyRef->pFirst;
    Function* nested = *keyRef->pSecond;
    object->Value_Second = nested;
    if (nested != nullptr)
    {
        nested->RefCount = (nested->RefCount + 1) & 0x8fbfffff;
    }
    return object;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_2

// @f4 0x14205b7f0  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3 {
struct Scaleform_HashsetCachedNodeEntry
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint32_t Value_First;
    uint64_t Value_Second;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_Source
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint32_t Value_First;
    uint64_t Value_Second;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
    uint32_t padding;
};

extern "C" Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3(Scaleform_HashsetCachedNodeEntry* self, Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_Source* e)
{
    self->NextInChain = e->NextInChain;
    self->HashValue = e->HashValue;
    self->Value_First = e->Value_First;

    uint64_t counter_ptr = e->Value_Second;
    self->Value_Second = counter_ptr;

    if (counter_ptr != 0)
    {
        Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_CounterObject* counter_obj = (Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_CounterObject*)counter_ptr;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3

// @f4 0x14205b830  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_GASRefCountBase_WeakProxy_FixedSizeHash_int64 {
struct Scaleform_HashsetCachedNodeEntry;
struct Arg1;

struct Scaleform_HashsetCachedNodeEntry
{
	unsigned __int64 NextInChain;
	char pad08[0x8];
	unsigned __int64 Value_First;
	unsigned __int64 Value_Second;
};

struct Arg1
{
	unsigned __int64 First;
	unsigned __int64 Second;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_GASRefCountBase(Scaleform_HashsetCachedNodeEntry* apThis, Arg1* key, unsigned __int64 next)
{
	apThis->NextInChain = next;
	apThis->Value_First = key->First;
	apThis->Value_Second = key->Second;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_GASRefCountBase_WeakProxy_FixedSizeHash_int64

// @f4 0x14205b850  Scaleform/kernel/sf_hash.h:1236
// src: PDB 1.10.155 name Scaleform::HashsetCachedNodeEntry::HashsetCachedNodeEntry; description (ours): initializes a value field and two fields read through the input pointers.
uintptr_t* Scaleform_HashsetCachedNodeEntry_HashNode_GASRefCountBase_ptr_NodeHashF_ctor(uintptr_t* fields, const uintptr_t* const* source, uintptr_t value) {
    fields[0] = value;
    fields[2] = source[0][0];
    fields[3] = source[1][0];
    return fields;
}

// @f4 0x14205b870  Scaleform/kernel/sf_hash.h:1232
// src: PDB 1.10.155 name Scaleform::HashsetCachedNodeEntry::HashsetCachedNodeEntry; description (ours): copies the observed fields in order.
uint64_t* Scaleform_HashsetCachedNodeEntry_HashNode_GASRefCountBase_ptr_NodeHashF_ctor(uint64_t* dest, const uint64_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
    return dest;
}

// @f4 0x14205b8a0  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_int64 {
struct Scaleform_HashsetCachedNodeEntry;

struct Scaleform_HashsetCachedNodeEntry
{
	unsigned __int64 NextInChain;
	char pad08[0x8];
	Member10_Object k10;
};

void Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(void*);

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_int64(Scaleform_HashsetCachedNodeEntry* apThis, void*, unsigned __int64 next)
{
	apThis->NextInChain = next;
	Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(&apThis->k10);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_int64

// @f4 0x14205b8c0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef {
struct Scaleform_HashsetCachedNodeEntry;

struct Scaleform_HashsetCachedNodeEntry
{
	unsigned __int64 NextInChain;
	char pad08[0x8];
	Member10_Object k10;
};

void Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(void*);

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(Scaleform_HashsetCachedNodeEntry* apThis, void*, unsigned __int64 next)
{
	apThis->NextInChain = next;
	Scaleform_HashNode_ctor_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef(&apThis->k10);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_DynAttrsKey_Value_HashFunctor_NodeRef

// @f4 0x14205b8e0  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_AS3_All {
// Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All copies the embedded subobject (refcounted handle).  src: modding community
void Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(void* destination, const void* source);

struct Embedded {
    // Opaque subobject copied by Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All.  src: modding community
};

struct Scaleform_HashsetCachedNodeEntry {
    uint64_t NextInChain;
    uint64_t HashValue;
    Embedded embedded;
};

// Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_AS3_All: copy one block into another, then copy the embedded handle.
// src: modding community (address-bound name; real name unknown)
Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_AS3_All(Scaleform_HashsetCachedNodeEntry* destination, const Scaleform_HashsetCachedNodeEntry* e) {
    destination->NextInChain = e->NextInChain;
    destination->HashValue = e->HashValue;
    Scaleform_HashNode_ctor_GFx_AS3_Object_AS3_All(&destination->embedded, &e->embedded);
    return destination;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_Object_AS3_All

// @f4 0x14205ba50  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits {
struct Scaleform_HashsetCachedNodeEntry {
    uint64_t NextInChain;
    uint64_t HashValue;
    uint64_t Value_First_Name;
    uint64_t Value_First_pNs;
    uint64_t Value_Second;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits_Ref {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits(Scaleform_HashsetCachedNodeEntry* self, Scaleform_HashsetCachedNodeEntry* e)
{
    self->NextInChain = e->NextInChain;
    self->HashValue = e->HashValue;
    self->Value_First_Name = e->Value_First_Name;
    Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits_Ref* ref = reinterpret_cast<Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits_Ref*>(self->Value_First_Name);
    ++ref->unk18;
    self->Value_First_pNs = e->Value_First_pNs;
    if (self->Value_First_pNs != 0) {
        Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits_Ref* ref2 = reinterpret_cast<Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits_Ref*>(self->Value_First_pNs);
        ref2->unk20 = (ref2->unk20 + 1) & 0x8FBFFFFF;
    }
    self->Value_Second = e->Value_Second;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_ClassTraits

// @f4 0x14205baa0  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All {

struct Namespace
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
};

struct Scaleform_HashNode
{
    ASStringNode* First_Name;
    Namespace* First_pNs;
    uint8_t Second;
};

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain;
    uint64_t HashValue;
    ASStringNode* Value_First_Name;
    Namespace* Value_First_pNs;
    uint8_t Value_Second;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All(Scaleform_HashsetCachedNodeEntry* dest, Scaleform_HashNode* key, void* next)
{
    dest->NextInChain = next;

    ASStringNode* ref = key->First_Name;
    dest->Value_First_Name = ref;
    ++ref->RefCount;

    Namespace* flagged = key->First_pNs;
    dest->Value_First_pNs = flagged;
    if (flagged != 0)
    {
        uint32_t flags = flagged->RefCount;
        ++flags;
        flags &= 0x8fbfffff;
        flagged->RefCount = flags;
    }

    dest->Value_Second = key->Second;
    return dest;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All

// @f4 0x14205bae0  Scaleform/kernel/sf_hash.h:1236
struct Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Outer {
    void* NextInChain;
    uint32_t unk08;
    uint32_t unk0c;
    Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner* Value_First_Name;
    Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner* Value_First_pNs;
    uint8_t Value_Second;
};

extern "C" Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Outer* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2(Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Outer* self, void** src, void* value)
{
    self->NextInChain = value;
    Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner** slot = (Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner**)*src;
    Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner* inner = *slot;
    self->Value_First_Name = inner;
    inner->unk18++;
    Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_2_Inner* other = slot[1];
    self->Value_First_pNs = other;
    if (other != nullptr) {
        other->unk20 = (other->unk20 + 1) & 0x8FBFFFFF;
    }
    uint8_t* flag = *(uint8_t**)((uint8_t*)src + 8);
    self->Value_Second = *flag;
    return self;
}

// @f4 0x14205bb20  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_3 {
// The reference-counted object behind the pointer at +0x10.  src: reasoned name
struct ASStringNode {
    char pad00[0x18];
    uint32_t RefCount;   // +0x18
};

// The object behind the pointer at +0x18.  src: reasoned name
struct Namespace {
    char pad00[0x20];
    uint32_t RefCount;      // +0x20
};

// The copied structure.  src: reasoned name
struct Scaleform_HashsetCachedNodeEntry {
    void* NextInChain;          // +0x00
    void* HashValue;         // +0x08
    ASStringNode* Value_First_Name;         // +0x10
    Namespace* Value_First_pNs;   // +0x18
    uint8_t Value_Second;         // +0x20
};

// Copies the structure, taking the extra references.  src: reasoned name
Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_3(Scaleform_HashsetCachedNodeEntry* dest, const Scaleform_HashsetCachedNodeEntry* e)
{
    dest->NextInChain = e->NextInChain;
    dest->HashValue = e->HashValue;
    dest->Value_First_Name = e->Value_First_Name;
    ++dest->Value_First_Name->RefCount;

    dest->Value_First_pNs = e->Value_First_pNs;
    if (dest->Value_First_pNs != NULL) {
        uint32_t flags = dest->Value_First_pNs->RefCount;
        flags = (flags + 1) & 0x8fbfffff;
        dest->Value_First_pNs->RefCount = flags;
    }

    dest->Value_Second = e->Value_Second;
    return dest;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_3

// @f4 0x14205bb60  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_4 {
struct Scaleform_HashNode
{
    uint32_t First;
    uint8_t unknown004[0x4];
    void* Second;
};

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain;
    uint8_t unknown008[0x8];
    uint32_t Value_First;
    uint8_t unknown014[0x4];
    void* Value_Second;
};

struct Counter
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_4(Scaleform_HashsetCachedNodeEntry* result, const Scaleform_HashNode* key, void* next)
{
    result->NextInChain = next;
    result->Value_First = key->First;
    void* pointer = key->Second;
    result->Value_Second = pointer;
    if (pointer != nullptr)
    {
        Counter* counter = static_cast<Counter*>(pointer);
        counter->count = (counter->count + 1) & 0x8fbfffff;
    }
    return result;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_4

// @f4 0x14205bb90  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_5 {
struct Traits
{
    uint8_t unknown000[0x20];
    uint32_t RefCount;
};

struct Scaleform_HashNode_NodeRef
{
    uint32_t* pFirst;
    Traits** pSecond;
};

struct Scaleform_HashsetCachedNodeEntry
{
    void* NextInChain;
    uint8_t unknown008[0x8];
    uint32_t Value_First;
    uint8_t unknown014[0x4];
    Traits* Value_Second;
};

Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_5(Scaleform_HashsetCachedNodeEntry* object, Scaleform_HashNode_NodeRef* keyRef, void* next)
{
    object->NextInChain = next;
    object->Value_First = *keyRef->pFirst;
    Traits* nested = *keyRef->pSecond;
    object->Value_Second = nested;
    if (nested != nullptr)
    {
        nested->RefCount = (nested->RefCount + 1) & 0x8fbfffff;
    }
    return object;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_5

// @f4 0x14205bbc0  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_6 {
struct Scaleform_HashsetCachedNodeEntry
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint32_t Value_First;
    uint64_t Value_Second;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_Source
{
    uint64_t NextInChain;
    uint64_t HashValue;
    uint32_t Value_First;
    uint64_t Value_Second;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
    uint32_t padding;
};

extern "C" Scaleform_HashsetCachedNodeEntry* Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_6(Scaleform_HashsetCachedNodeEntry* self, Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_Source* e)
{
    self->NextInChain = e->NextInChain;
    self->HashValue = e->HashValue;
    self->Value_First = e->Value_First;

    uint64_t counter_ptr = e->Value_Second;
    self->Value_Second = counter_ptr;

    if (counter_ptr != 0)
    {
        Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_CounterObject* counter_obj = (Scaleform_HashsetCachedNodeEntry_ctor_HashNode_ulong_GFx_AS3_All_3_CounterObject*)counter_ptr;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_AS3_AS3_All_6

// @f4 0x14205bc00  Scaleform/kernel/sf_hash.h:117
struct Scaleform_HashsetEntry_ctor_AS3_All_Src {
    uint64_t NextInChain;
    void* Value;
};

struct Scaleform_HashsetEntry_ctor_AS3_All_Ref {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" Scaleform_HashsetEntry_ctor_AS3_All_Src* Scaleform_HashsetEntry_ctor_AS3_All(Scaleform_HashsetEntry_ctor_AS3_All_Src* self, Scaleform_HashsetEntry_ctor_AS3_All_Src* src)
{
    uint64_t val0 = src->NextInChain;
    self->NextInChain = val0;
    void* ptr = src->Value;
    if (ptr != nullptr)
    {
        Scaleform_HashsetEntry_ctor_AS3_All_Ref* ref = reinterpret_cast<Scaleform_HashsetEntry_ctor_AS3_All_Ref*>(ptr);
        ++ref->unk18;
    }
    ptr = src->Value;
    self->Value = ptr;
    return self;
}

// @f4 0x14205bc20  Scaleform/kernel/sf_hash.h:119
namespace ns_Scaleform_HashsetEntry_ctor_int64 {
struct RenderContext;

struct ASStringNode
{
    unsigned char dataState[0x18];
    uint32_t referenceCount;
};

struct Scaleform_HashsetEntry
{
    RenderContext* NextInChain;
    ASStringNode* Value;

    Scaleform_HashsetEntry* Scaleform_HashsetEntry_ctor_int64(ASStringNode* const& source, RenderContext* owner);
};

Scaleform_HashsetEntry* Scaleform_HashsetEntry::Scaleform_HashsetEntry_ctor_int64(ASStringNode* const& key, RenderContext* next)
{
    NextInChain = next;
    if (key)
        ++key->referenceCount;
    Value = key;
    return this;
}
}   // namespace ns_Scaleform_HashsetEntry_ctor_int64

// @f4 0x14205bc40  Scaleform/kernel/sf_hash.h:1199
uint64_t * Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All(uint64_t *self,uint32_t *key,uint64_t next)

{

  *self = next;

  *(uint32_t *)(self + 1) = *key;

  self[2] = 0;

  *(uint8_t *)(self + 3) = *(uint8_t *)(key + 4);

  *(uint8_t *)(key + 4) = 0;

  self[2] = *(uint64_t *)(key + 2);

  return self;

}

// @f4 0x14205bc70  Scaleform/kernel/sf_hash.h:1201
namespace ns_Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_2 {
struct HashsetNodeEntry { __int64 NextInChain; layout::HashNode_int Value; };   // the members used here
struct NodeRef { const int* pFirst; const layout::AutoPtr_ArrayLH_WeakPtr_DisplayObject* pSecond; };   // the members used here

// Stand-in for the entry's handle member: a pointer adopted from the source node plus a
// one-byte counter that lives in the pointee. Assigning adopts the target, copies the
// counter and clears the source's counter.
struct Scaleform_AutoPtr
{
  uint64_t *pObject;
  uint8_t Owner;

  Scaleform_AutoPtr& operator=(Scaleform_AutoPtr& other)
  {
    pObject = 0;
    Owner = other.Owner;
    uint64_t *adopted = other.pObject;
    other.Owner = 0;
    pObject = adopted;
    return *this;
  }
};

uint64_t * Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_2(HashsetNodeEntry* self,NodeRef* keyRef,uint64_t next)
{
  Scaleform_AutoPtr *value1;
  Scaleform_AutoPtr &destHandle = *(Scaleform_AutoPtr *)&self->Value.Second;

  self->NextInChain = next;
  self->Value.First = *(uint32_t *)keyRef->pFirst;
  value1 = (Scaleform_AutoPtr *)keyRef->pSecond;
  destHandle = *value1;
  return reinterpret_cast<uint64_t*>(self);
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_2

// @f4 0x14205bca0  Scaleform/kernel/sf_hash.h:1197
struct Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_3_Struct
{
    uint64_t NextInChain;
    uint32_t Value_First;
    uint32_t unk0c;
    uint64_t Value_Second_pObject;
    uint8_t Value_Second_Owner;
};

extern "C" Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_3_Struct* Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_3(Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_3_Struct* self, Scaleform_HashsetNodeEntry_ctor_int_AutoPtr_ArrayLH_AS3_All_3_Struct* source)
{
    self->NextInChain = source->NextInChain;
    self->Value_First = source->Value_First;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->Value_Second_pObject = 0;
    self->Value_Second_Owner = source->Value_Second_Owner;
    source->Value_Second_Owner = 0;
    self->Value_Second_pObject = source->Value_Second_pObject;

    return self;
}

// @f4 0x14205bcd0  Scaleform/kernel/sf_hash.h:1199
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ASStringNode_int64_AS3_All {
struct Scaleform_HashsetNodeEntry;
struct Scaleform_HashNode;

struct Scaleform_HashsetNodeEntry
{
	unsigned __int64 NextInChain;
	unsigned __int64 Value_First;
	unsigned __int64 Value_Second;
};

struct Scaleform_HashNode
{
	unsigned __int64 First;
	unsigned __int64 Second;
};

Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_ASStringNode(Scaleform_HashsetNodeEntry* apThis, Scaleform_HashNode* key, unsigned __int64 next)
{
	apThis->NextInChain = next;
	apThis->Value_First = key->First;
	apThis->Value_Second = key->Second;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ASStringNode_int64_AS3_All

// @f4 0x14205bcf0  Scaleform/kernel/sf_hash.h:1201
// src: PDB 1.10.155 name Scaleform::HashsetNodeEntry::HashsetNodeEntry; description (ours): initializes a value field and two fields read through the input pointers.
uintptr_t* Scaleform_HashsetNodeEntry_HashNode_ASStringNode_ptr_NodeHashF_ctor(uintptr_t* fields, const uintptr_t* const* source, uintptr_t value) {
    fields[0] = value;
    fields[1] = source[0][0];
    fields[2] = source[1][0];
    return fields;
}

// @f4 0x14205bd10  Scaleform/kernel/sf_hash.h:1197
namespace ns_CopyQword0To0And8To8And10To10 {
struct Scaleform_HashNode { layout::ASStringNode* First; __int64 Second; };   // the members used here
struct HashsetNodeEntry { __int64 NextInChain; Scaleform_HashNode Value; };   // the members used here

// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8And10To10(HashsetNodeEntry* dest, const HashsetNodeEntry* src) {
    dest->NextInChain = src->NextInChain;
    dest->Value.First = src->Value.First;
    dest->Value.Second = src->Value.Second;
    return reinterpret_cast<uint64_t*>(dest);
}
}   // namespace ns_CopyQword0To0And8To8And10To10

// @f4 0x14205bd30  Scaleform/kernel/sf_hash.h:1199
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_int64 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Scaleform_HashNode {
    uint64_t First;
    uint64_t Second_pMovieDef;
    uint32_t Second_UseCnt;
};

struct Scaleform_HashsetNodeEntry {
    uint64_t NextInChain;
    uint64_t Value_First;
    uint64_t Value_Second_pMovieDef;
    uint32_t Value_Second_UseCnt;
};

extern "C" Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_int64(Scaleform_HashsetNodeEntry* self, Scaleform_HashNode* key, uint64_t next)
{
    self->NextInChain = next;
    self->Value_First = key->First;
    void* p = reinterpret_cast<void*>(key->Second_pMovieDef);
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->Value_Second_pMovieDef = key->Second_pMovieDef;
    self->Value_Second_UseCnt = key->Second_UseCnt;
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_MovieRoot_LoadedMovieDefInfo_IdentityHash_int64

// @f4 0x14205bd80  Scaleform/kernel/sf_hash.h:1201
namespace ns_Scaleform_HashsetNodeEntry_ctor_MovieDefImpl_MovieRoot_LoadedMovieDefInfo_NodeRef {
struct LoadedMovieDefInfo { layout::Ptr_MovieDefImpl pMovieDef; unsigned int UseCnt; };   // the members used here
struct NodeRef { layout::MovieDefImpl** pFirst; const LoadedMovieDefInfo* pSecond; };   // the members used here

extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct Scaleform_HashsetNodeEntry {
    void* NextInChain;
    void* Value_First;
    void* Value_Second_pMovieDef;
    uint32_t Value_Second_UseCnt;
    uint32_t unk1c;
};

extern "C" Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_MovieDefImpl_MovieRoot_LoadedMovieDefInfo_NodeRef(Scaleform_HashsetNodeEntry* self, NodeRef* keyRef, void* next)
{
    self->NextInChain = next;
    void* p = keyRef->pFirst;
    self->Value_First = *reinterpret_cast<void**>(p);
    const LoadedMovieDefInfo* q = keyRef->pSecond;
    void* r = q->pMovieDef.pObject;
    if (r != nullptr) {
        Scaleform_GFx_Resource_AddRef(r);
    }
    self->Value_Second_pMovieDef = q->pMovieDef.pObject;
    self->Value_Second_UseCnt = q->UseCnt;
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_MovieDefImpl_MovieRoot_LoadedMovieDefInfo_NodeRef

// @f4 0x14205bdd0  Scaleform/kernel/sf_hash.h:1197
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Scaleform_HashsetNodeEntry {
    uint64_t NextInChain;
    uint64_t Value_First;
    void* Value_Second_pMovieDef;
    uint32_t Value_Second_UseCnt;
    uint32_t unk1c;
};

extern "C" Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All(Scaleform_HashsetNodeEntry* self, Scaleform_HashsetNodeEntry* e)
{
    self->NextInChain = e->NextInChain;
    self->Value_First = e->Value_First;
    void* p = e->Value_Second_pMovieDef;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->Value_Second_pMovieDef = e->Value_Second_pMovieDef;
    self->Value_Second_UseCnt = e->Value_Second_UseCnt;
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_MovieDefImpl_AS3_All

// @f4 0x14205bf00  Scaleform/kernel/sf_hash.h:1199
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_int64 {
struct Scaleform_HashsetNodeEntry;

struct Scaleform_HashsetNodeEntry
{
	unsigned __int64 NextInChain;
	Member8_Object k8;
};

void Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All(void*);

Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_int64(Scaleform_HashsetNodeEntry* apThis, void*, unsigned __int64 next)
{
	apThis->NextInChain = next;
	Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All(&apThis->k8);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_int64

// @f4 0x14205bf20  Scaleform/kernel/sf_hash.h:1201
namespace ns_Scaleform_HashsetNodeEntry_ctor_ASString_Value_ASStringHashFunctor_NodeRef {
struct Scaleform_HashsetNodeEntry;

struct Scaleform_HashsetNodeEntry
{
	unsigned __int64 NextInChain;
	Member8_Object k8;
};

void Scaleform_HashNode_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_NodeRef(void*);

Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_ASString_Value_ASStringHashFunctor_NodeRef(Scaleform_HashsetNodeEntry* apThis, void*, unsigned __int64 next)
{
	apThis->NextInChain = next;
	Scaleform_HashNode_ctor_GFx_ASString_AS3_Value_ASStringHashFunctor_NodeRef(&apThis->k8);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_ASString_Value_ASStringHashFunctor_NodeRef

// @f4 0x14205bf40  Scaleform/kernel/sf_hash.h:1197
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ASString_AS3_All {

// Assigns the reference-counted pointer member at offset 8 from another object.
void Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All(RefPtr* self, const RefPtr* rhs);

struct Scaleform_HashsetNodeEntry {
    int64_t NextInChain;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
Scaleform_HashsetNodeEntry* Scaleform_HashsetNodeEntry_ctor_GFx_ASString_AS3_All(Scaleform_HashsetNodeEntry* self, const Scaleform_HashsetNodeEntry* e)
{
    self->NextInChain = e->NextInChain;
    Scaleform_HashNode_ctor_GFx_ASString_AS3_AS3_All(&self->unk08, &e->unk08);
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ASString_AS3_All

// @f4 0x14205c3b0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_ComplexFill {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_ComplexFill* Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor(const Scaleform_Ptr_Scaleform_Render_ComplexFill& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_Render_ComplexFill* Scaleform_Ptr_Scaleform_Render_ComplexFill::Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor(const Scaleform_Ptr_Scaleform_Render_ComplexFill& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor

// @f4 0x14205c420  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_ASSupport {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_ASSupport* Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_GFx_ASSupport* Scaleform_Ptr_Scaleform_GFx_ASSupport::Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor

// @f4 0x14205c460  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer* Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer* Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer::Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor

// @f4 0x14205c4b0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_AmpStats {
    Object* pObject;

    Scaleform_Ptr_Scaleform_AmpStats* Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All_2(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_AmpStats* Scaleform_Ptr_Scaleform_AmpStats::Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_AS3_All_2

// @f4 0x14205c5d0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File* Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor(const Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File* Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File::Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor(const Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor

// @f4 0x14205c620  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_FilterSet {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_FilterSet* Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All(const Scaleform_Ptr_Scaleform_Render_FilterSet& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_Render_FilterSet* Scaleform_Ptr_Scaleform_Render_FilterSet::Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All(const Scaleform_Ptr_Scaleform_Render_FilterSet& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All

// @f4 0x14205c670  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_Text_FontHandle {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_Text_FontHandle* Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All(const Scaleform_Ptr_Scaleform_Render_Text_FontHandle& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_Render_Text_FontHandle* Scaleform_Ptr_Scaleform_Render_Text_FontHandle::Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All(const Scaleform_Ptr_Scaleform_Render_Text_FontHandle& src)
{
    if (src.pObject)
        Scaleform_RefCountImpl_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All

// @f4 0x14205c6b0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_Render_Text_FontHandle {
    Object* pObject;

    Scaleform_Ptr_Scaleform_Render_Text_FontHandle* Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All_2(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_Render_Text_FontHandle* Scaleform_Ptr_Scaleform_Render_Text_FontHandle::Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All_2(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_AS3_All_2

// @f4 0x14205c7c0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl* Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl* Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl::Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor

// @f4 0x14205c800  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All(const Scaleform_Ptr_Scaleform_GFx_MovieDefImpl& other);
};

// Copies the other pointer, taking a reference.
Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All(const Scaleform_Ptr_Scaleform_GFx_MovieDefImpl& src)
{
    if (src.pObject)
        Scaleform_GFx_Resource_AddRef(src.pObject);
    pObject = src.pObject;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All

// @f4 0x14205c840  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All_2 {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All_2(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_GFx_MovieDefImpl* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All_2(Object* pobj)
{
    if (pobj)
        Scaleform_GFx_Resource_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_AS3_All_2

// @f4 0x14205c8c0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef {
    Object* pObject;

    Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef* Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor(Object* other);
};

// Takes a reference to the new object.
Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef* Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef::Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_GFx_Resource_AddRef(pobj);
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor

// @f4 0x14205c920  Scaleform/kernel/SF_RefCount.h:402
struct Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj {
    void* unk00;
};


extern "C" Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj* Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All(Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj* out, Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj** src)
{
    Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All_Obj* p = *src;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(p) + 0x10);
        typedef void (*ReleaseFn)(void*);
        ReleaseFn fn = reinterpret_cast<ReleaseFn>(vtable[1]);
        fn(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    out->unk00 = *src;
    return out;
}

// @f4 0x14205cdd0  Scaleform/gfx/as3/as3_codeexecute.h:181
namespace ns_Scaleform_GFx_AS3_SH1_1_bool_ctor {
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* self);
extern "C" void Scaleform_GFx_AS3_Value_SetBool(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t f10;
};

extern "C" Cls* Scaleform_GFx_AS3_SH1_1_bool_ctor(uint8_t* out, Cls** _stack)
{
    out[0] = 1;
    Cls* obj = *_stack;
    bool flag = Scaleform_GFx_AS3_Value_Convert2Boolean(obj);
    Scaleform_GFx_AS3_Value_SetBool(obj, static_cast<uint8_t>(flag));
    out[1] = obj->f10;
    *_stack = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(*_stack) - 0x20);
    return reinterpret_cast<Cls*>(out);
}
}   // namespace ns_Scaleform_GFx_AS3_SH1_1_bool_ctor

// @f4 0x14205dc30  Scaleform/kernel/SF_RefCount.h:685
extern "C" void* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(void* self);

extern "C" void* Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_ctor(layout::WeakPtr_DisplayObject* self, void* arg)
{
    if (arg != nullptr) {
        self->pProxy.pObject = reinterpret_cast<layout::WeakPtrProxy*>(Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(arg));
    } else {
        self->pProxy.pObject = nullptr;
    }
    return self;
}

// @f4 0x14205dcc0  Scaleform/gfx/gfx_asmovierootbase.h:53
namespace ns_Scaleform_GFx_ASMovieRootBase_ctor {
// src: PC_PDB_2019 0x14205dcc0  Scaleform::GFx::ASMovieRootBase::ASMovieRootBase
extern const void* const Scaleform_RefCountImplCore_vftable[];
extern const void* const Scaleform_GFx_ASMovieRootBase_vftable[];

namespace Scaleform { namespace GFx {
class ASSupport
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual bool GetAVMVersion();
};
void Scaleform_RefCountImpl_AddRef(ASSupport*);

class ASMovieRootBase
{
public:
    ASMovieRootBase(ASSupport* asSupport);
    volatile const void* const* vtable;   // 0x00
    volatile int32_t RefCount;            // 0x08
    void* pMovieImpl;            // 0x10
    ASSupport* pASSupport;       // 0x18
    bool AVMVersion;             // 0x20
};

ASMovieRootBase::ASMovieRootBase(ASSupport* asSupport)
{
    vtable = Scaleform_RefCountImplCore_vftable;
    RefCount = 1;
    pMovieImpl = 0;
    vtable = Scaleform_GFx_ASMovieRootBase_vftable;
    if (asSupport)
        Scaleform_RefCountImpl_AddRef(asSupport);
    pASSupport = asSupport;
    AVMVersion = asSupport->GetAVMVersion();
}
}}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_ctor

// @f4 0x14205dd20  Scaleform/gfx/as3/as3_gc.cpp:40
namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_ctor {
// AS3::RefCountCollector<328>::ListRootNode vftable
extern const void* const Scaleform_GFx_AS3_RefCountCollector_ListRootNode_vftable[];
// AS3::ASRefCountCollector vftable
extern const void* const Scaleform_GFx_AS3_ASRefCountCollector_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        C* pObject;
    };

    template <class K, class V>
    class Hash
    {
    public:
        Hash() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;
            class PtrReleaseProxy;

            // Stand-in without virtuals: the GC refcount base (its vftables here have no symbol-map names).
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                RefCountBaseGC() : RefCount(1) { pRCCRaw = 0; }

                const void* const* vfptr;
                void* pRCCRaw;
                void* pPrevRoot;
                void* pNextRoot;
                unsigned RefCount;
            };

            class GASRefCountBase;

            template <int Stat>
            class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
            {
            public:
                struct RootDesc
                {
                    RefCountBaseGC<Stat>* pFirst;
                    UPInt Count;
                };

                class ListRootNode : public RefCountBaseGC<Stat>
                {
                public:
                    ListRootNode() { this->vfptr = Scaleform_GFx_AS3_RefCountCollector_ListRootNode_vftable; }
                };

                RefCountCollector() : Flags(0), pExcludedRoots(0)
                {
                    CurrentMaxGen = 2;
                    pLastPtr = &ListRoot;
                    memset(Roots, 0, sizeof(Roots));
                    memset(&FinalizeRoots, 0, sizeof(FinalizeRoots));
                }

                RootDesc Roots[3];
                RootDesc FinalizeRoots;
                void (*CollectorFunc)(RefCountBaseGC<Stat>*);
                ListRootNode ListRoot;
                const RefCountBaseGC<Stat>* pLastPtr;
                Hash<GASRefCountBase*, WeakProxy*> WProxyHash;
                unsigned CurrentMaxGen;
                unsigned char Flags;
                Ptr<PtrReleaseProxy> HeadDelayedPtrRelease;
                const RefCountBaseGC<Stat>* pExcludedRoots;
            };

            // The game's ASRefCountCollector vftable (Scaleform_GFx_AS3_ASRefCountCollector_vftable) has no symbol-map name,
            // so the ctor stores it by hand.
            class __declspec(novtable) ASRefCountCollector : public RefCountCollector<328>
            {
            public:
                ASRefCountCollector();

                unsigned FrameCnt;
                unsigned MaxRootCount;
                unsigned PeakRootCount;
                unsigned LastRootCount;
                unsigned LastCollectedRoots;
                unsigned LastPeakRootCount;
                unsigned TotalFramesCount;
                unsigned LastCollectionFrameNum;
                unsigned PresetMaxRootCount;
                unsigned MaxFramesBetweenCollections;
                unsigned RunsCnt;
                unsigned RunsToUpgradeGen;
                unsigned RunsToCollectYoung;
                unsigned RunsToCollectOld;
                unsigned CollectionScheduledFlags;
                unsigned char SuspendCnt;
            };

            // src: PC_PDB_2019 0x14205dd20
            ASRefCountCollector::ASRefCountCollector()
                : FrameCnt((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_ASRefCountCollector_vftable, 0u)), PeakRootCount(0), LastRootCount(0),
                  LastCollectedRoots(0), LastPeakRootCount(0), TotalFramesCount(0), LastCollectionFrameNum(0),
                  RunsToCollectOld(10), CollectionScheduledFlags(0), SuspendCnt(0)
            {
                MaxFramesBetweenCollections = 0;
                RunsCnt = 0;
                MaxRootCount = 1000;
                PresetMaxRootCount = 1000;
                RunsToUpgradeGen = 5;
                RunsToCollectYoung = 5;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ASRefCountCollector_ctor

// @f4 0x14205de10  Scaleform/gfx/GFx_ASString.h:402
namespace ns_Scaleform_GFx_ASString_ctor_AS3_All {
// A reference-counted object with its count at +0x18.
struct ASStringNode
{
	void* unk00;
	void* unk08;
	void* unk10;
	unsigned int m_refCount;  // 18
};

// A pointer that holds a reference on its object.
struct ASString
{
	ASStringNode* m_object;  // 00

	ASString& Scaleform_GFx_ASString_ctor(const ASString& a_other);
};

// Takes the other pointer's object and adds a reference to it.
ASString& ASString::Scaleform_GFx_ASString_ctor(const ASString& src)
{
	m_object = src.m_object;
	++m_object->m_refCount;
	return *this;
}
}   // namespace ns_Scaleform_GFx_ASString_ctor_AS3_All

// @f4 0x14205de20  Scaleform/gfx/GFx_ASString.h:390
namespace ns_Scaleform_GFx_ASString_ctor_ASStringNode {
struct Object
{
    unsigned __int64 pData, pManager, field10;
    unsigned int RefCount;
};

// src: reasoned - stores an object pointer and increments its reference count.
Object** StoreAndRetainObject(Object** destination, Object* pnode)
{
    *destination = pnode;
    ++pnode->RefCount;
    return destination;
}
}   // namespace ns_Scaleform_GFx_ASString_ctor_ASStringNode

// @f4 0x14205de30  Scaleform/gfx/GFx_ASString.h:129
void* Scaleform_GFx_ASStringNodeHolder_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14205de40  Scaleform/gfx/as3/as3_movieroot.cpp:52
// src: PDB 1.10.155 name Scaleform::GFx::AS3::ASVM::ASVM.
extern const void* const Scaleform_GFx_AS3_ASVM_vftable[];

void Scaleform_GFx_AS3_VM_ctor(void* self, void* movie, void* script, void* library);
void* Scaleform_GFx_AS3_VM_GetClass(void* self, const uintptr_t* name, void* domain);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void** cache, void* type);
template <class T> static inline T& VMField(void* vm, size_t off) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(vm) + off);
}

template <size_t N>
static inline void CacheClass(void* vm, void** slot, const char (&text)[N]) {
    const uintptr_t name[2] = { reinterpret_cast<uintptr_t>(text), N - 1 };
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(slot, Scaleform_GFx_AS3_VM_GetClass(vm, name, VMField<void*>(vm, 0x1a0)));
}

// src: string flash.display.Graphics; initializes the VM and caches references to built-in Flash classes.
void* Scaleform_GFx_AS3_ASVM_ctor(void* vm, void* owner, void* movie, void* script, void* library) {
    Scaleform_GFx_AS3_VM_ctor(vm, movie, script, library);
    VMField<void*>(vm, 0x2d0) = owner;
    static_cast<const void* const**>(vm)[0] = Scaleform_GFx_AS3_ASVM_vftable;
    VMField<void*>(vm, 0x2d8) = nullptr;
    VMField<void*>(vm, 0x2e0) = nullptr;
    VMField<void*>(vm, 0x2e8) = nullptr;
    VMField<void*>(vm, 0x2f0) = nullptr;
    VMField<void*>(vm, 0x2f8) = nullptr;
    VMField<void*>(vm, 0x300) = nullptr;
    VMField<void*>(vm, 0x308) = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[0] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[1] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[2] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[3] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[4] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[5] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[6] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[7] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[8] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[9] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[10] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[11] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[12] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[13] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[14] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[15] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[16] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[17] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[18] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[19] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[20] = nullptr;
    reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[21] = nullptr;
    VMField<bool>(vm, 0x3c0) = false;
    CacheClass(vm, &VMField<void*>(vm, 0x2d8), "flash.display.Graphics");
    CacheClass(vm, &VMField<void*>(vm, 0x2e0), "flash.geom.Transform");
    CacheClass(vm, &VMField<void*>(vm, 0x2e8), "flash.geom.Matrix");
    CacheClass(vm, &VMField<void*>(vm, 0x2f0), "flash.geom.Matrix3D");
    CacheClass(vm, &VMField<void*>(vm, 0x2f8), "flash.geom.PerspectiveProjection");
    CacheClass(vm, &VMField<void*>(vm, 0x300), "flash.geom.ColorTransform");
    CacheClass(vm, &VMField<void*>(vm, 0x308), "flash.events.Event");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[0], "flash.events.MouseEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[2], "flash.events.KeyboardEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[5], "flash.events.FocusEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[7], "flash.events.TextEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[4], "scaleform.gfx.GamePadAnalogEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[1], "scaleform.gfx.MouseEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[3], "scaleform.gfx.KeyboardEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[6], "scaleform.gfx.FocusEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[8], "scaleform.gfx.TextEventEx");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[9], "flash.events.TimerEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[10], "flash.events.ProgressEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[13], "flash.events.StatusEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[14], "flash.events.AccelerometerEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[15], "flash.events.GeolocationEvent");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[16], "flash.geom.Point");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[17], "flash.geom.Rectangle");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[18], "flash.text.TextFormat");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[19], "flash.events.EventDispatcher");
    CacheClass(vm, &reinterpret_cast<void**>(static_cast<unsigned char*>(vm) + 0x310)[20], "flash.geom.Vector3D");
    return vm;
}

// @f4 0x14205e4f0  Scaleform/gfx/as3/as3_movieroot.h:348
namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_ctor {
struct AbcFileWithMovieDef;

struct AbcFileWithMovieDef
{
	char* p0;
	char pad08[0x168];
	unsigned __int64 pDefImpl;
	unsigned __int64 pAbcData;
};

extern char Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable[];
void Scaleform_GFx_AS3_Abc_File_ctor();
void Scaleform_GFx_Resource_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

AbcFileWithMovieDef* Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_ctor(AbcFileWithMovieDef* apThis, unsigned __int64 pdefImpl, unsigned __int64 data)
{
	Scaleform_GFx_AS3_Abc_File_ctor();
	apThis->p0 = Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable;
	if (pdefImpl)
	{
	Scaleform_GFx_Resource_AddRef(pdefImpl);
	}
	apThis->pDefImpl = pdefImpl;
	if (data)
	{
	Scaleform_RefCountImpl_AddRef(data);
	}
	apThis->pAbcData = data;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_ctor

// @f4 0x14205e5b0  Scaleform/gfx/as3/as3_movieroot.h:1038
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_ctor {
struct ActionEntry;
struct Object2;
struct MemoryHeap;

struct ActionEntry
{
    void* pNextEntry;
    int Type;
    uint8_t padc[0x4];
    void* pCharacter;
    void* pAS3Obj;
    void* m20;
    int mEventId_KeyCode;
    unsigned char mEventId_AsciiCode;
    uint8_t pad2d[0x3];
    int m30;
    uint8_t pad34[0x4];
    unsigned int Function_Flags;
    uint8_t pad3c[0x4];
    void* Function_Bonus;
    void* Function_value_VNumber;
    void* Function_value_2;
    void* CFunction;
    void* pNLoadInitCL;
};

struct Object2
{
    uint8_t pad0[0x20];
    int RefCount;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object2*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountNTSImpl_Release(void*);

void* Scaleform_GFx_AS3_MovieRoot_ActionEntry_ctor(ActionEntry* apArg1)
{
    apArg1->pCharacter = 0;
    apArg1->pAS3Obj = 0;
    apArg1->m20 = 0;
    apArg1->mEventId_KeyCode = 0;
    (&apArg1->mEventId_AsciiCode)[0] = 0;
    apArg1->m30 = 0xff00;
    apArg1->Function_Flags = 0;
    apArg1->Function_Bonus = 0;
    apArg1->pNLoadInitCL = 0;
    (&apArg1->pNextEntry)[0] = 0;
    apArg1->Type = 0;
    if (apArg1->pCharacter != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pCharacter);
    }
    (&apArg1->pCharacter)[0] = 0;
    if (apArg1->pAS3Obj != 0)
    {
        if ((((unsigned __int64)apArg1->pAS3Obj) & 1) != 0)
        {
            apArg1->pAS3Obj = (void*)((uint8_t*)apArg1->pAS3Obj - 1);
        }
        else
        {
            Object2* sub = (Object2*)apArg1->pAS3Obj;
            if ((sub->RefCount & 0x3fffff) != 0)
            {
                void* value4 = apArg1->pAS3Obj;
                sub->RefCount = sub->RefCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((Object2*)value4);
            }
        }
        (&apArg1->pAS3Obj)[0] = 0;
    }
    (&apArg1->CFunction)[0] = 0;
    uint32_t value = apArg1->Function_Flags;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            void* value7 = apArg1->Function_Bonus;
            if (--(*(int*)apArg1->Function_Bonus) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(value7);
            }
            (&apArg1->Function_Flags)[0] &= -0x220;
            (&apArg1->Function_Bonus)[0] = 0;
            (&apArg1->Function_value_VNumber)[0] = 0;
            (&apArg1->Function_value_2)[0] = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->Function_Flags);
        }
    }
    (&apArg1->Function_Flags)[0] &= -0x20;
    if (apArg1->pNLoadInitCL != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pNLoadInitCL);
    }
    (&apArg1->pNLoadInitCL)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_ctor

// @f4 0x14205e7a0  Scaleform/render/text/Text_Core.h:562
extern uint8_t Scaleform_Render_Text_Allocator_vftable[];
void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(uint64_t, uint64_t);

uint64_t * Scaleform_Render_Text_Allocator_ctor(uint64_t *self,uint64_t pheap,uint8_t flags)
{
  *(uint32_t *)(self + 1) = 1;
  *self = (uint64_t)Scaleform_Render_Text_Allocator_vftable;
  self[2] = 0;
  self[3] = 0;
  *(uint32_t *)(self + 4) = 100;
  *(uint32_t *)((int64_t)self + 0x24) = 100;
  *(uint32_t *)(self + 5) = 1;
  self[6] = pheap;
  Scaleform_Render_Text_TextFormat_ctor_MemoryHeap((uint64_t)(self + 7), (uint64_t)(pheap));
  *(uint8_t *)(self + 0x11) = flags;
  return self;
}

// @f4 0x14205e810
namespace ns_Scaleform_AmpMovieObjectDesc_ctor {
// src: PC_PDB_2019 0x14205e810
// Scaleform::AmpMovieObjectDesc::AmpMovieObjectDesc()

extern "C" {
extern char Scaleform_RefCountImplCore_vftable[];
extern char Scaleform_AmpMovieObjectDesc_vftable[];
void Scaleform_StringLH_ctor_SF_String(void*);
}

namespace Scaleform {
typedef void* volatile VolatilePtr;
inline void storeVt1(void* vt, uintptr_t p) { *(VolatilePtr*)(p - 0x10) = vt; }
class AmpMovieObjectDesc {
public:
    AmpMovieObjectDesc();
    void** vftable;
    uint32_t RefCount;
    char pad0c[4];
    char Description[8];
    struct ChildrenType { void* Data_Data; size_t Data_Size; size_t Data_Policy; } Children;
};
}
Scaleform::AmpMovieObjectDesc::AmpMovieObjectDesc() {
    Scaleform::storeVt1((void*)Scaleform_RefCountImplCore_vftable, (uintptr_t)this + 0x10);
    uintptr_t p = (uintptr_t)this + 0x10;
    *(uint32_t*)(p - 8) = 1;
    *(Scaleform::VolatilePtr*)(p - 0x10) = (void*)Scaleform_AmpMovieObjectDesc_vftable;
    Scaleform_StringLH_ctor_SF_String((void*)p);
    Children.Data_Data = 0; Children.Data_Size = 0; Children.Data_Policy = 0;
}
}   // namespace ns_Scaleform_AmpMovieObjectDesc_ctor

// @f4 0x14205e860  Scaleform/gfx/as3/as3_instance.cpp:149
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor {
extern "C" void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void* self, void* param_rdx, void* param_r8);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void* self, void* param_rdx);

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Anonimous_CInfo;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Anonimous_vftable;

struct Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pConstructor;
};

struct Anonimous {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t FirstOwnSlotNum;
    uint64_t Parent;
    uint64_t VArray_Data_Data;
    uint64_t VArray_Data_Size;
    uint64_t VArray_Data_Policy;
    uint64_t Set;
    uint64_t FirstOwnSlotInd;
    uint64_t FixedValueSlotNumber;
    uint64_t unk68;
    uint64_t Flags;
    uint64_t unk78;
    uint64_t pVM;
    uint64_t pConstructor;
};

struct VM {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t StringManagerRef;
    uint64_t GC;
    uint64_t UI;
    uint64_t unk28;
    uint64_t MHeap;
    uint64_t XMLSupport_;
    uint64_t OpStack_pCurrent;
    uint64_t OpStack_pStack;
    uint64_t OpStack_pCurrentPage;
    uint64_t OpStack_pReserved;
    uint64_t unk60;
    uint64_t RegisterFile_pRF;
    uint64_t unk70;
    uint64_t RegisterFile_pCurrentPage;
    uint64_t RegisterFile_pReserved;
    uint64_t ScopeStack_Data_Data;
    uint64_t ScopeStack_Data_Size;
    uint64_t ScopeStack_Data_Policy;
    uint64_t ScopeStack_Data_pHeap;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t ExceptionObj_Bonus;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t GlobalObjects_Data_Data;
    uint64_t GlobalObjects_Data_Size;
    uint64_t GlobalObjects_Data_Policy;
    uint64_t unke8;
    uint64_t CallStack_Size;
    uint64_t CallStack_NumPages;
    uint64_t CallStack_MaxPages;
    uint64_t CallStack_Pages;
    uint64_t unk110;
    uint64_t CallStack_DefaultValue_ScopeStackBaseInd;
    uint64_t CallStack_DefaultValue_CP;
    uint64_t CallStack_DefaultValue_pRegisterFile;
    uint64_t CallStack_DefaultValue_pHeap;
    uint64_t CallStack_DefaultValue_pFile;
    uint64_t unk140;
    uint64_t CallStack_DefaultValue_pSavedScope;
    uint64_t CallStack_DefaultValue_OriginationTraits;
    uint64_t CallStack_DefaultValue_pScopeStack;
    uint64_t CallStack_DefaultValue_PrevInitialStackPos;
    uint64_t CallStack_DefaultValue_DefXMLNamespace;
    uint64_t CallStack_DefaultValue_PrevFirstStackPos;
    uint64_t unk178;
    uint64_t CallStack_DefaultValue_Invoker_Bonus;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t SystemDomain;
    uint64_t CurrentDomain;
    uint64_t PublicNamespace;
    uint64_t AS3Namespace;
    uint64_t VectorNamespace;
    uint64_t ProxyNamespace;
    uint64_t XMLNamespace;
    uint64_t TraitsClassClass;
    uint64_t TraitsObject;
};

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor(Anonimous* self, VM* vm)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(self, vm, &Scaleform_GFx_AS3_InstanceTraits_Anonimous_CInfo);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
    Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub* sub = *(Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub**)(vm->TraitsObject + 0xc8);
    if (sub->pConstructor == 0) {
        ((Scaleform::GFx::AS3::InstanceTraits::Traits *)sub)->InitOnDemand();
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr((uint8_t*)self + 0x88, (void*)sub->pConstructor);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Anonimous_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor

// @f4 0x14205e900  Scaleform/gfx/as3/as3_avmbitmap.cpp:30
namespace ns_Scaleform_GFx_AS3_AvmBitmap_ctor {
// Reference-holding pointer member.
template <class T>
struct Ptr
{
    T* pObject;

    T* operator->() const { return pObject; }
};

// Resource id: passed by value through a copy (user-declared copy constructor).
struct ResourceId
{
    uint32_t Id;

    ResourceId(const ResourceId& other) : Id(other.Id) {}
    bool IsValid() const { return Id != 0x40000; }
};

// Reference-counted resource (slot 2 returns the type code).
struct Resource
{
    virtual ~Resource();
    virtual void* GetKey();
    virtual uint32_t GetResourceTypeCode() const;
};

void Scaleform_GFx_Resource_AddRef(void* object);
void Scaleform_GFx_Resource_Release(void* object);

// Resource reference held either as a pointer (type 0) or as a binding index.
struct ResourceHandle
{
    uint32_t HType;
    Resource* resource;

    ResourceHandle() : HType(0), resource(0) {}
    Resource* GetResource(void* binding) const;
    void Release()
    {
        if (HType == 0 && resource)
            Scaleform_GFx_Resource_Release(resource);
    }
};

struct ResourceLib
{
    bool Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle(ResourceHandle* handle, ResourceId id);
};

struct MovieDataDef
{
    uint8_t unk00[0x40];
    Ptr<ResourceLib> pData;

    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return pData->Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle(handle, id); }
};

struct BindTaskData
{
    uint8_t unk00[0x18];
    MovieDataDef* pDataDef;
    uint8_t unk20[0x10];
    uint8_t ResourceBinding_pHeap[8];

    MovieDataDef* GetDataDef() const { return pDataDef; }
};

struct MovieDefImpl
{
    uint8_t unk00[0x38];
    BindTaskData* bindData;

    MovieDataDef* GetDataDef() const { return bindData->GetDataDef(); }
};

struct CharacterCreateInfo
{
    void* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_RefCountBaseWeakSupport[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_LogBase[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable[];

struct Base90
{
    const void* const* vtable;

    void Scaleform_GFx_AS3_AvmDisplayObj_ctor(void* owner);
};

struct AvmBitmap
{
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* vtable18;
    uint8_t unk20[0x70];
    Base90 base90;
    uint8_t unk98[0x30];
    MovieDefImpl* pDefImpl;
    Resource* pImage;

    AvmBitmap* Scaleform_GFx_AS3_AvmBitmap_ctor(void* movie, CharacterCreateInfo* info, void* parent, ResourceId id);
};

void Scaleform_GFx_DisplayObject_ctor(AvmBitmap* self, void* movie, void* parent, ResourceId id);

// Builds the object on its two bases, keeps a reference to the binding movie definition and
// takes the image resource named by id (or the creation default) when it is an image.
AvmBitmap* AvmBitmap::Scaleform_GFx_AS3_AvmBitmap_ctor(void* pasRoot, CharacterCreateInfo* ccinfo, void* pparent, ResourceId id)
{
    Scaleform_GFx_DisplayObject_ctor(this, pasRoot, pparent, id);
    base90.Scaleform_GFx_AS3_AvmDisplayObj_ctor(this);
    vtable = Scaleform_GFx_AS3_AvmBitmap_vftable_RefCountBaseWeakSupport;
    vtable18 = Scaleform_GFx_AS3_AvmBitmap_vftable_LogBase;
    base90.vtable = Scaleform_GFx_AS3_AvmBitmap_vftable;

    MovieDefImpl** slot = &pDefImpl;
    MovieDefImpl* impl = ccinfo->pBindDefImpl;
    if (impl)
        Scaleform_GFx_Resource_AddRef(impl);
    *slot = impl;
    pImage = 0;

    Resource* found = ccinfo->pResource;
    if (id.IsValid())
    {
        ResourceHandle rh;
        if (pDefImpl->GetDataDef()->GetResourceHandle(&rh, id))
            found = rh.GetResource(pDefImpl->bindData->ResourceBinding_pHeap);
        rh.Release();
    }
    if (found && (found->GetResourceTypeCode() & 0xff00) == 0x100)
    {
        Scaleform_GFx_Resource_AddRef(found);
        if (pImage)
            Scaleform_GFx_Resource_Release(pImage);
        pImage = found;
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_ctor

// @f4 0x14205ea50  Scaleform/gfx/as3/as3_avmbutton.cpp:117
namespace ns_Scaleform_GFx_AS3_AvmButton_ctor {
extern unsigned char Scaleform_GFx_AS3_AvmButton_vftable_AvmDisplayObj[];
extern unsigned char Scaleform_GFx_AS3_AvmButton_vftable_AvmInteractiveObjBase[];
extern unsigned char Scaleform_GFx_AS3_AvmButton_vftable[];

void Scaleform_GFx_AS3_AvmDisplayObj_ctor();

struct AvmButton
{
    void* unknown000;
    uint8_t unknown008[0x30];
    void* unknown038;
    uint8_t unknown040[2];
    uint8_t unknown042[6];
    void* unknown048;
};

struct Button
{
    uint8_t unknown000[0xb8];
    uint32_t Flags;
    int16_t TabIndex;
};

AvmButton* Scaleform_GFx_AS3_AvmButton_ctor(AvmButton* object, Button* pbutton)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor();
    object->unknown040[0] = 0;
    object->unknown040[1] = 0;
    pbutton->TabIndex = -1;
    object->unknown000 = Scaleform_GFx_AS3_AvmButton_vftable_AvmDisplayObj;
    object->unknown038 = Scaleform_GFx_AS3_AvmButton_vftable_AvmInteractiveObjBase;
    object->unknown048 = Scaleform_GFx_AS3_AvmButton_vftable;
    pbutton->Flags |= 0x60;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ctor

// @f4 0x14205eac0  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:34
namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ctor {
// Scaleform::GFx::AS3::AvmDisplayObj::AvmDisplayObj: the constructor. 184 bytes, equal to the game's code.
// VM::GetFrameAppDomain() is inlined: the call stack's size is tested in memory, then read again for the last frame.

// AvmDisplayObj vftable (two slots: the vector and scalar deleting destructors).
extern const void* const Scaleform_GFx_AS3_AvmDisplayObj_vftable[];
extern bool Scaleform_GFx_AS3_VMAppDomain_Enabled;

namespace Scaleform
{
typedef unsigned __int64 UPInt;

namespace GFx
{
class AvmDisplayObjBase;
class MovieImpl;

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase() {}
    virtual void SetMovie(MovieImpl* pmovie) {}
    virtual void AdvanceFrame(bool doAdvance) {}
    virtual void ChangeMouseCursorType(unsigned cursorIndex, unsigned cursorAnchor) {}
    virtual bool CheckAvm() const { return true; }
};

class DisplayObjectBase
{
public:
    ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
    void BindAvmObj(AvmDisplayObjBase* p);

    void* unk00[4];
    ASMovieRootBase* pASRoot;
};

class DisplayObject : public DisplayObjectBase
{
};

class AvmDisplayObjBase
{
public:
    AvmDisplayObjBase(const void* const* vtable) : vfptr(vtable) {}

    const void* const* vfptr;
};

namespace AS3
{
class VMAppDomain;
class VM;
class MovieRoot;
}

class ASMovieRootBase;

namespace AS3
{
class VMFile
{
public:
    void* unk00[6];
    VMAppDomain* AppDomain;
};

struct CallFrame
{
    void* unk00[5];
    VMFile* pFile;
    char unk30[0x58];
};

template <class T>
class ArrayPagedCC
{
public:
    UPInt GetSize() const { return Size; }
    // Q14: the size read of Back() is a compiler barrier in the game (the size is re-read after the flag test)
    UPInt GetSizeV() const volatile { return Size; }
    T& Back() const
    {
        UPInt i = GetSizeV() - 1;
        return Pages[i >> 6][i & 63];
    }

    UPInt Size;
    void* unk08[2];
    T** Pages;
};

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const
    {
        if (CallStack.Size != 0 && Scaleform_GFx_AS3_VMAppDomain_Enabled)
            return *CallStack.Back().pFile->AppDomain;
        return *CurrentDomain;
    }

    char unk00[0xf0];
    ArrayPagedCC<CallFrame> CallStack;
    char unk110[0x90];
    VMAppDomain* CurrentDomain;
};

class MovieRoot : public ASMovieRootBase
{
public:
    VM* GetAVM() const { return pAVM; }

    void* unk08[8];
    VM* pAVM;
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

class AvmDisplayObj : public AvmDisplayObjBase
{
public:
    AvmDisplayObj(DisplayObject* pdispObj);

    MovieRoot* GetAS3Root() const { return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot()); }

    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// src: PC_PDB_2019 0x14205eac0
AvmDisplayObj::AvmDisplayObj(DisplayObject* pdispObj)
    : AvmDisplayObjBase(Scaleform_GFx_AS3_AvmDisplayObj_vftable), pDispObj(pdispObj), pClassName(0)
{
    pdispObj->GetASMovieRoot()->CheckAvm();
    // Q14: shaped for the bytes: the reference to the member, given the member's own value, leaves no instruction,
    // but makes the movie root take rcx and the VM rax, as the game's code does.
    VMAppDomain*& pAppDomain = AppDomain;
    pAppDomain = AppDomain;
    AppDomain = &static_cast<MovieRoot*>(pDispObj->GetASMovieRoot())->GetAVM()->GetFrameAppDomain();
    Flags = 0;
    pdispObj->BindAvmObj(this);
    pAS3RawPtr = 0;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObj_ctor

// @f4 0x14205eb90  Scaleform/gfx/as3/as3_avmdisplayobjcontainer.h:46
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ctor {
extern const void* Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmDisplayObj[];
extern const void* Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmInteractiveObjBase[];
extern const void* Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable[];

struct DisplayObjContainer
{
    void SetDepth(int16_t depth)
    {
        const size_t depthOffset = 0xbc;
        *reinterpret_cast<int16_t*>(reinterpret_cast<char*>(this) + depthOffset) = depth;
    }
};

struct AvmDisplayObjContainer
{
    const void* displayDispatch;
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
    DisplayObjContainer* pDispObj;
    void* pClassName;
    void* AppDomain;
    bool eventPending;
    const void* eventDispatch;
    bool MouseOverCnt;
    bool handlesInput;
    const void* interactionDispatch;
};

void Scaleform_GFx_AS3_AvmDisplayObj_ctor(AvmDisplayObjContainer* adapter, DisplayObjContainer* state);

AvmDisplayObjContainer* Scaleform_GFx_AS3_AvmDisplayObjContainer_ctor(AvmDisplayObjContainer* adapter, DisplayObjContainer* pobj)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(adapter, pobj);
    adapter->MouseOverCnt = false;
    adapter->handlesInput = false;
    pobj->SetDepth(-1);
    adapter->displayDispatch = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmDisplayObj;
    adapter->eventDispatch = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmInteractiveObjBase;
    adapter->interactionDispatch = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable;
    return adapter;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ctor

// @f4 0x14205ec00  Scaleform/gfx/as3/as3_avminteractiveobj.cpp:31
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ctor {
struct AvmInteractiveObj;
struct InteractiveObject;

struct AvmInteractiveObj
{
    void* m0; // +0x0
    char pad8[0x30];
    void* m38; // +0x38
    uint8_t MouseOverCnt;
    uint8_t Flags; // +0x40
};

struct InteractiveObject
{
    uint8_t pad0[0xbc];
    short TabIndex; // +0xbc
};

extern unsigned char Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj[];
extern unsigned char Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmInteractiveObjBase[];
void Scaleform_GFx_AS3_AvmDisplayObj_ctor(void*, void*);

void* Scaleform_GFx_AS3_AvmInteractiveObj_ctor(AvmInteractiveObj* apThis, InteractiveObject* pdispObj)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(apThis, pdispObj);
    apThis->MouseOverCnt = 0x0; apThis->Flags = 0x0;
    apThis->m0 = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmDisplayObj;
    apThis->m38 = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_AvmInteractiveObjBase;
    pdispObj->TabIndex = -1;
    return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ctor

// @f4 0x14205ec60  Scaleform/gfx/as3/as3_avmloader.cpp:29
namespace ns_Scaleform_GFx_AS3_AvmLoader_ctor {
// AS3::AvmDisplayObjContainer vftables (AvmInteractiveObjBase part, AvmDisplayObjContainerBase part)
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmInteractiveObjBase[];
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable[];
// AS3::AvmLoader vftables (DisplayObjContainer parts, AvmDisplayObjContainer parts)
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_RefCountBaseWeakSupport[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_LogBase[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_AvmDisplayObj[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_AvmInteractiveObjBase[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable[];

namespace Scaleform
{
    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        // stand-ins without virtuals: the game's vftables here have no symbol-map names,
        // so the ctors store them by hand.
        class DisplayObject
        {
        public:
            const void* const* vfptr;
            void* unk08[2];
            const void* const* vfptr18;
            void* unk20[14];
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            void* unk90[5];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        class DisplayObjContainer : public InteractiveObject
        {
        public:
            DisplayObjContainer(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);

            void* mDisplayList[6];
            void* pRootNode;
        };

        class AvmDisplayObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmInteractiveObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmDisplayObjContainerBase
        {
        public:
            const void* const* vfptr;
        };

        namespace AS3
        {
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                AvmDisplayObj(DisplayObject* pdispObj);

                void* pAS3CollectiblePtr;
                void* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                AvmInteractiveObj(InteractiveObject* pobj) : AvmDisplayObj(pobj), MouseOverCnt(0), Flags(0)
                {
                    pobj->TabIndex = -1;
                }

                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                AvmDisplayObjContainer(DisplayObjContainer* pobj) : AvmInteractiveObj(pobj)
                {
                    static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmInteractiveObjBase;
                    static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable;
                }
            };

            class AvmLoader : public DisplayObjContainer, public AvmDisplayObjContainer
            {
            public:
                AvmLoader(ASMovieRootBase* pasRoot, MovieDefImpl* pdefImpl, InteractiveObject* pparent, ResourceId id);
            };

            // src: PC_PDB_2019 0x14205ec60
            AvmLoader::AvmLoader(ASMovieRootBase* pasRoot, MovieDefImpl* pdefImpl, InteractiveObject* pparent, ResourceId id)
                : DisplayObjContainer(pdefImpl, pasRoot, pparent, id), AvmDisplayObjContainer(this)
            {
                DisplayObjContainer::vfptr = Scaleform_GFx_AS3_AvmLoader_vftable_RefCountBaseWeakSupport;
                vfptr18 = Scaleform_GFx_AS3_AvmLoader_vftable_LogBase;
                static_cast<AvmDisplayObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmLoader_vftable_AvmDisplayObj;
                static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmLoader_vftable_AvmInteractiveObjBase;
                static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmLoader_vftable;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_ctor

// @f4 0x14205ed20  Scaleform/gfx/as3/as3_avmsprite.cpp:38
namespace ns_Scaleform_GFx_AS3_AvmSprite_ctor {
// AS3::AvmDisplayObjContainer vftables (AvmInteractiveObjBase part, AvmDisplayObjContainerBase part)
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmInteractiveObjBase[];
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable[];
// AS3::AvmSprite vftables (AvmDisplayObj, AvmInteractiveObjBase, AvmDisplayObjContainerBase, AvmSpriteBase parts)
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObj[];
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmInteractiveObjBase[];
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObjContainer[];
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_AvmSpriteBase[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena();
        virtual void DestroyArena();
        virtual bool ArenaIsEmpty();
        virtual MemoryHeap* CreateHeap();
        virtual void SetLimitHandler();
        virtual void SetLimit();
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc();
        virtual void* AllocAligned();
        virtual void* Realloc();
        virtual void Free();
        virtual void* AllocAutoHeapPtr();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    template <int Stat>
    class FixedBitSetLH
    {
    public:
        FixedBitSetLH(unsigned numBits) : BitsCount(numBits)
        {
            unsigned bytes = (numBits + 7) / 8;
            pData = (unsigned char*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bytes, AllocInfo(Stat));
            memset(pData, 0, bytes);
        }

        unsigned char* pData;
        unsigned BitsCount;
    };

    namespace GFx
    {
        class ASMovieRootBase;
        class MovieDefImpl;

        class ResourceId
        {
        public:
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            unsigned long Id;
        };

        class DisplayObject
        {
        public:
            const void* const* vfptr;
            void* DisplayBaseData[2];
            const void* const* SecondaryVfptr;
            void* DisplayObjectData[14];
        };

        class InteractiveObject : public DisplayObject
        {
        public:
            void* InteractiveBaseData[5];
            unsigned long Flags;
            short TabIndex;
            unsigned short FocusGroupMask;
            unsigned char RollOverCnt;
            void* pDisplayCallback;
            void* DisplayCallbackUserPtr;
        };

        class DisplayObjContainer : public InteractiveObject
        {
        public:
            void* mDisplayList[6];
            void* pRootNode;
        };

        class TimelineDef
        {
        public:
            virtual ~TimelineDef();
            virtual void GetResourceTypeCode();
            virtual void GetResourceReport();
            virtual void GetVersion();
            virtual void GetFrameRate();
            virtual void GetFrameRect();
            virtual void GetSWFFlags();
            virtual void GetTagCount();
            virtual void GetLoadingFrame();
            virtual void GetResourceId();
            virtual unsigned GetFrameCount() const;
        };

        class Sprite : public DisplayObjContainer
        {
        public:
            TimelineDef* pDef;
            unsigned PlayStatePriv;
            unsigned CurrentFrame;
            void* pDrawingAPI;
            void* pHitAreaHandle;
            Sprite* pHitAreaHolder;
            unsigned char Flags;

            void SetLoaded(bool v)
            {
                Flags = v ? (Flags | 0x20) : (Flags & ~0x20);
            }
        };

        class AvmSpriteBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmDisplayObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmInteractiveObjBase
        {
        public:
            const void* const* vfptr;
        };

        class AvmDisplayObjContainerBase
        {
        public:
            const void* const* vfptr;
        };

        namespace AS3
        {
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                AvmDisplayObj(DisplayObject* pdispObj);

                void* pAS3CollectiblePtr;
                void* pAS3RawPtr;
                DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
            {
            public:
                AvmInteractiveObj(InteractiveObject* pobj) : AvmDisplayObj(pobj), MouseOverCnt(0), Flags(0)
                {
                    pobj->TabIndex = -1;
                }

                unsigned char MouseOverCnt;
                unsigned char Flags;
            };

            class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
            {
            public:
                AvmDisplayObjContainer(DisplayObjContainer* pobj) : AvmInteractiveObj(pobj)
                {
                    static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_AvmInteractiveObjBase;
                    static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable;
                }
            };

            // The game's AvmSprite vftables have no symbol-map names, so the ctor stores them by hand.
            class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
            {
            public:
                AvmSprite(Sprite* psprite);

                Sprite* GetSprite() const { return static_cast<Sprite*>(pDispObj); }

                FixedBitSetLH<323> InitActionsExecuted;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x14205ed20
            AvmSprite::AvmSprite(Sprite* psprite)
                : AvmDisplayObjContainer(psprite),
                  InitActionsExecuted((static_cast<AvmDisplayObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObj,
                                       static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_AvmInteractiveObjBase,
                                       static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_AvmDisplayObjContainer,
                                       static_cast<AvmSpriteBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_AvmSpriteBase,
                                       GetSprite()->pDef->GetFrameCount())),
                  Flags(0)
            {
                GetSprite()->SetLoaded(false);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ctor

// @f4 0x14205ee00  Scaleform/gfx/as3/as3_avmstage.h:125
namespace ns_Scaleform_GFx_AS3_AvmStage_ctor {
struct AvmStage
{
    void* vtable;
    uint8_t unk08[0x38 - 0x08];
    void* unk38;
    uint8_t MouseOverCnt;
    uint8_t Flags;
    uint8_t unk42[0x48 - 0x42];
    void* unk48;
};

struct DisplayObjContainer
{
    uint8_t unk00[0xbc];
    int16_t TabIndex;
};

extern uint8_t Scaleform_GFx_AS3_AvmStage_vftable_AvmDisplayObj;
extern uint8_t Scaleform_GFx_AS3_AvmStage_vftable_AvmInteractiveObjBase;
extern uint8_t Scaleform_GFx_AS3_AvmStage_vftable;

void Scaleform_GFx_AS3_AvmDisplayObj_ctor(AvmStage* object, DisplayObjContainer* other);

AvmStage* Scaleform_GFx_AS3_AvmStage_ctor(AvmStage* object, DisplayObjContainer* pobj)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(object, pobj);
    object->MouseOverCnt = 0x0; object->Flags = 0x0;
    pobj->TabIndex = -1;
    object->vtable = &Scaleform_GFx_AS3_AvmStage_vftable_AvmDisplayObj;
    object->unk38 = &Scaleform_GFx_AS3_AvmStage_vftable_AvmInteractiveObjBase;
    object->unk48 = &Scaleform_GFx_AS3_AvmStage_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_ctor

// @f4 0x14205ee60  Scaleform/gfx/as3/as3_avmstatictext.cpp:24
namespace ns_Scaleform_GFx_AS3_AvmStaticText_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_AvmStaticText_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_AvmStaticText_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_AvmDisplayObj_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_AvmStaticText_ctor()
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(this);
    vftable = Scaleform_GFx_AS3_AvmStaticText_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmStaticText_ctor

// @f4 0x14205ee90  Scaleform/gfx/as3/as3_avmtextfield.cpp:29
namespace ns_Scaleform_GFx_AS3_AvmTextField_ctor {
// Vtables of the three bases (no RTTI for these classes).
extern void* const Scaleform_GFx_AS3_AvmTextField_vftable_AvmDisplayObj[];
extern void* const Scaleform_GFx_AS3_AvmTextField_vftable_AvmInteractiveObjBase[];
extern void* const Scaleform_GFx_AS3_AvmTextField_vftable[];

struct TextField {
    void* unk000;
    void* unk008;
    void* pWeakProxy;
    void* unk018;
    void* pASRoot;
    void* unk028;
    void* unk030;
    void* pParent;
    void* unk040;
    void* pRenNode;
    void* pGeomData;
    void* pPerspectiveData;
    void* pIndXFormData;
    void* unk068;
    void* pNameHandle;
    void* pMaskCharacter;
    void* pScrollRect;
    void* unk088;
    void* pPlayNext;
    void* pPlayPrev;
    void* pPlayNextOpt;
    void* pPlayPrevOpt;
    void* pDefImpl;
    uint32_t unk0B8;
    int16_t TabIndex;          // 0xBC
    uint16_t FocusGroupMask;
    void* unk0C0;
    void* pDisplayCallback;
    void* DisplayCallbackUserPtr;
    void* pDef;
    void* pDocument;
    void* pBinding;
    void* pFilters;
    uint32_t Alignment;
    uint32_t Flags;         // 0xFC
};

struct AvmTextField;
AvmTextField* Scaleform_GFx_AS3_AvmDisplayObj_ctor(AvmTextField* self, TextField* owner);
void Scaleform_GFx_TextField_SetSelection(TextField* owner, void* first, void* second);

struct AvmTextField {
    void* const* vtable0;   // 0x00
    void* pAS3CollectiblePtr;
    void* pAS3RawPtr;
    void* pDispObj;
    void* pClassName;
    void* AppDomain;
    void* unk30;
    void* const* vtable38;  // 0x38
    uint8_t MouseOverCnt;         // 0x40
    uint8_t Flags;        // 0x41
    uint16_t unk42;
    uint32_t unk44;
    void* const* vtable48;  // 0x48

    AvmTextField* Scaleform_GFx_AS3_AvmTextField_ctor(TextField* owner);
};

// Constructs the node on top of its base, detaches the owner's index and flags the owner for an update.
AvmTextField* AvmTextField::Scaleform_GFx_AS3_AvmTextField_ctor(TextField* ptf)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(this, ptf);
    MouseOverCnt = 0;
    Flags = 0;
    ptf->TabIndex = -1;
    vtable0 = Scaleform_GFx_AS3_AvmTextField_vftable_AvmDisplayObj;
    vtable38 = Scaleform_GFx_AS3_AvmTextField_vftable_AvmInteractiveObjBase;
    vtable48 = Scaleform_GFx_AS3_AvmTextField_vftable;
    ptf->Flags |= 2;
    Scaleform_GFx_TextField_SetSelection(ptf, 0, 0);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ctor

// @f4 0x14205f360  Scaleform/gfx/as3/as3_vm.cpp:1460
namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_AS3_All {
struct Scaleform_GFx_AS3_CallFrame {
    uint8_t DiscardResult;
    uint8_t unknown1[7];
    uint64_t ScopeStackBaseInd;
    uint64_t CP;
    uint64_t pRegisterFile;
    uint64_t pHeap;
    uint64_t pFile;
    uint32_t MBIIndex;
    uint8_t unknown34[4];
    uint64_t pSavedScope;
    uint64_t OriginationTraits;
    uint64_t pScopeStack;
    uint64_t PrevInitialStackPos;
    uint64_t DefXMLNamespace;
    uint64_t PrevFirstStackPos;
    uint32_t Invoker_Flags;
    uint8_t unknown6c[4];
    uint64_t Invoker_Bonus;
    uint64_t field78;
    uint64_t Invoker_value_2;
};

struct CallFrame {
    uint8_t DiscardResult;
    uint8_t ACopy;
    uint8_t unknown2[6];
    uint64_t ScopeStackBaseInd;
    uint64_t CP;
    uint64_t pRegisterFile;
    uint64_t pHeap;
    uint64_t pFile;
    uint32_t MBIIndex;
    uint8_t unknown34[4];
    uint64_t pSavedScope;
    uint64_t OriginationTraits;
    uint64_t pScopeStack;
    uint64_t PrevInitialStackPos;
    uint64_t DefXMLNamespace;
    uint64_t PrevFirstStackPos;
    uint32_t Invoker_Flags;
    uint8_t unknown6c[4];
    uint64_t Invoker_Bonus;
    uint64_t Invoker_value_VNumber;
    uint64_t Invoker_value_2;
};

uint64_t Scaleform_GFx_AS3_CallFrame_ctor_AS3_All(CallFrame* typed1, const Scaleform_GFx_AS3_CallFrame* other)
{
    const uint8_t value1 = other->DiscardResult;
    typed1->ACopy = 1;
    typed1->DiscardResult = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint64_t value91 = other->ScopeStackBaseInd;
    typed1->ScopeStackBaseInd = value91;
    const uint64_t value171 = other->CP;
    typed1->CP = value171;
    const uint64_t value251 = other->pRegisterFile;
    typed1->pRegisterFile = value251;
    const uint64_t value331 = other->pHeap;
    typed1->pHeap = value331;
    const uint64_t value411 = other->pFile;
    typed1->pFile = value411;
    const uint32_t value491 = other->MBIIndex;
    typed1->MBIIndex = value491;
    const uint64_t value551 = other->pSavedScope;
    typed1->pSavedScope = value551;
    const uint64_t value631 = other->OriginationTraits;
    typed1->OriginationTraits = value631;
    const uint64_t value711 = other->pScopeStack;
    typed1->pScopeStack = value711;
    const uint64_t value791 = other->PrevInitialStackPos;
    typed1->PrevInitialStackPos = value791;
    const uint64_t value871 = other->DefXMLNamespace;
    typed1->DefXMLNamespace = value871;
    if (!(value871 == 0)) {
        const uint32_t value1001 = *reinterpret_cast<const uint32_t*>(value871 + 0x20);
        *reinterpret_cast<uint32_t*>(value871 + 0x20) = ((value1001 + 1) & 0x8fbfffffu);
    }
    const uint64_t value1151 = other->PrevFirstStackPos;
    typed1->PrevFirstStackPos = value1151;
    const uint32_t value1231 = other->Invoker_Flags;
    typed1->Invoker_Flags = value1231;
    const uint64_t value1291 = other->Invoker_Bonus;
    typed1->Invoker_Bonus = value1291;
    const uint64_t value1371 = other->field78;
    typed1->Invoker_value_VNumber = value1371;
    const uint64_t value1451 = other->Invoker_value_2;
    typed1->Invoker_value_2 = value1451;
    const uint32_t value1591 = other->Invoker_Flags;
    if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value1591 >> 9)) & 1) == 0)) {
            const uint64_t value1841 = other->Invoker_Bonus;
            *reinterpret_cast<uint32_t*>(value1841) = (*reinterpret_cast<const uint32_t*>(value1841) + 1);
        } else {
            if (!((value1591 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value1591 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value2111 = other->Invoker_value_2;
                            if (!(value2111 == 0)) {
                                const uint32_t value2231 = *reinterpret_cast<const uint32_t*>(value2111 + 0x20);
                                *reinterpret_cast<uint32_t*>(value2111 + 0x20) = ((value2231 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value2421 = other->field78;
                        if (!(value2421 == 0)) {
                            const uint32_t value2511 = *reinterpret_cast<const uint32_t*>(value2421 + 0x20);
                            *reinterpret_cast<uint32_t*>(value2421 + 0x20) = ((value2511 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value2701 = other->field78;
                *reinterpret_cast<uint32_t*>(value2701 + 0x18) = (*reinterpret_cast<const uint32_t*>(value2701 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_AS3_All

// @f4 0x14205f480  Scaleform/gfx/as3/as3_vm.h:2992
namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_Value {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);
void Scaleform_GFx_AS3_ValueRegisterFile_Reserve(__int64, int);
void Scaleform_GFx_AS3_ValueStack_Reserve(__int64, unsigned short, __int64);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2(__int64, __int64);

struct CallFrameStub
{
    unsigned char pad0[88u];
    __int64 DefXMLNamespace;
};

static inline void Help_1(__int64& a0, __int64& v1009, __int64& v1010, __int64& a2, __int64& v1011, __int64& v1012, __int64& a5)
{
    *(__int64*)((char*)((__int64)(a0)) + 24) = (__int64)(v1009);
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1011 = (__int64)(*(__int64*)((char*)(v1010) + 48));
    v1012 = (__int64)((__int64)(a5));
}

__int64 Scaleform_GFx_AS3_CallFrame_ctor_Value(__int64 self, __int64 invoker, __int64 file, int mbi_ind, bool discard_result, __int64 _saved_scope, __int64 ot)
{
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;
    unsigned int v1026;

    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    unsigned int v1039;
    unsigned short v1040;
    unsigned int v1054;
    __int64 v1069;
    __int64 v1055;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1087;
    __int64 v1088;
    unsigned int v1090;
    __int64 v1089;
    unsigned int v1091;
    __int64 v1107;
    unsigned char t2;
    unsigned char t19;
    unsigned int t21;
    v1004 = (unsigned int)((unsigned char)(discard_result));
    *(unsigned char*)((char*)((__int64)(self)) + 1) = (unsigned char)((unsigned char)0);
    v1005 = (__int64)((__int64)(self));
    *(unsigned char*)((char*)((__int64)(self))) = (unsigned char)((unsigned char)(v1004));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(file)) + 40));
    v1007 = (__int64)(*(__int64*)((char*)(v1006) + 144));
    *(__int64*)((char*)((__int64)(self)) + 16) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)(self)) + 8) = (__int64)(v1007);
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(file)) + 40));
    v1009 = (__int64)(v1008 + (__int64)96);
    {
        __int64& a0_in1 = self;
        __int64& v1009_in1 = v1009;
        __int64& v1010_in1 = v1010;
        __int64& a2_in1 = file;
        __int64& v1011_in1 = v1011;
        __int64& v1012_in1 = v1012;
        __int64& a5_in1 = _saved_scope;
        *(__int64*)((char*)((__int64)(a0_in1)) + 24) = (__int64)(v1009_in1);
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a2_in1)) + 40));
        v1011_in1 = (__int64)(*(__int64*)((char*)(v1010_in1) + 48));
        v1012_in1 = (__int64)((__int64)(a5_in1));
    }
    *(__int64*)((char*)(v1005) + 40) = (__int64)((__int64)(file));
    *(__int64*)((char*)(v1005) + 56) = (__int64)(v1012);
    v1013 = (__int64)((__int64)(ot));
    *(__int64*)((char*)(v1005) + 32) = (__int64)(v1011);
    *(__int64*)((char*)(v1005) + 64) = (__int64)(v1013);
    *(int*)((char*)(v1005) + 48) = (int)((unsigned int)(mbi_ind));
    v1014 = (__int64)(*(__int64*)((char*)((__int64)(file)) + 40));
    v1015 = (__int64)(v1014 + (__int64)136);
    *(__int64*)((char*)(v1005) + 72) = (__int64)(v1015);
    (&((CallFrameStub*)v1005)->DefXMLNamespace)[0] = (__int64)((__int64)0);
    v1016 = (unsigned int)(*(int*)((char*)((__int64)(invoker))));
    *(int*)((char*)(v1005) + 104) = (int)(v1016);
    v1017 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 8));
    *(__int64*)((char*)(v1005) + 112) = (__int64)(v1017);
    v1018 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 16));
    *(__int64*)((char*)(v1005) + 120) = (__int64)(v1018);
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 24));
    *(__int64*)((char*)(v1005) + 128) = (__int64)(v1019);
    v1020 = (unsigned int)(*(int*)((char*)((__int64)(invoker))));
    v1021 = (unsigned int)(v1020);
    v1022 = (unsigned int)(v1021 & (unsigned int)31);
    unsigned int v1027;
    if ((int)(v1022) > (int)9) {
        v1023 = (unsigned int)(v1020 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1023) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1024 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 8));
            *(int*)((char*)(v1024)) += (int)1;
            goto LocalL;
        }
        if (v1022 != (unsigned int)10) {
            if ((int)(v1022) <= (int)10) goto LocalL;
            if ((int)(v1022) > (int)15) {
                if ((int)(v1022) > (int)17) goto LocalL;
                v1025 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 24));
            } else {
                v1025 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 16));
            }
            if (v1025 == (__int64)0) goto LocalL;
            v1026 = (unsigned int)(*(int*)((char*)(v1025) + 32));
            v1027 = (unsigned int)(v1026 + (unsigned int)1);
            v1028 = (unsigned int)(v1027 & (unsigned int)(-1883242497));
            *(int*)((char*)(v1025) + 32) = (int)(v1028);
            goto LocalL;
        }
        v1029 = (__int64)(*(__int64*)((char*)((__int64)(invoker)) + 16));
        *(int*)((char*)(v1029) + 24) += (int)1;
    }
    LocalL:;
    v1030 = (__int64)(*(__int64*)((char*)((__int64)(file)) + 40));
    v1031 = (__int64)(*(int*)((char*)(v1005) + 48));
    v1032 = (__int64)(*(__int64*)((char*)(v1030) + 64));
    v1033 = (__int64)(v1030 + (__int64)64);
    *(__int64*)((char*)(v1005) + 80) = (__int64)(v1032);
    v1034 = (__int64)(*(__int64*)((char*)(v1033) + 8));
    *(__int64*)((char*)(v1005) + 96) = (__int64)(v1034);
    v1035 = (__int64)(*(__int64*)((char*)(v1005) + 40));
    v1036 = (__int64)(*(__int64*)((char*)(v1035) + 152));
    v1037 = (__int64)(*(__int64*)((char*)(v1036) + 344));
    v1038 = (__int64)(*(__int64*)((char*)(v1037) + (v1031)*8));
    v1039 = (unsigned int)(*(unsigned short*)((char*)(v1038) + 28));
    v1040 = (unsigned short)((unsigned short)(v1039) + (unsigned short)1);
    Scaleform_GFx_AS3_ValueStack_Reserve((__int64)(v1033), (unsigned short)(v1040), (__int64)(v1031));
    v1054 = (unsigned int)(*(unsigned short*)((char*)(v1038) + 32));
    v1055 = (__int64)(*(__int64*)((char*)(v1005) + 24));
    Scaleform_GFx_AS3_ValueRegisterFile_Reserve((__int64)(v1055), (int)((int)(v1054)));
    v1069 = (__int64)(*(__int64*)((char*)(v1005) + 40));
    v1070 = (__int64)(*(__int64*)((char*)(v1069) + 40));
    v1071 = (__int64)(v1070 + (__int64)640);
    v1072 = (__int64)(*(__int64*)((char*)(v1071)));
    if (v1072 != (__int64)0) {
        v1073 = (__int64)(v1005 + (__int64)88);
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Namespace_SetPtr_AS3_All_2((__int64)(v1073), (__int64)(v1072));
        v1087 = (__int64)((__int64)&_saved_scope);
        if (v1087 != v1071) {
            v1088 = (__int64)(*(__int64*)((char*)(v1071)));
            if (v1088 != (__int64)0) {
                t19 = (unsigned char)((unsigned char)(v1088) & (unsigned char)1);
                if (t19 != (unsigned char)0) {
                    v1089 = (__int64)(v1088 + (__int64)(-1));
                    *(__int64*)((char*)(v1071)) = (__int64)(v1089);
                    goto LCopy;
                }
                v1090 = (unsigned int)(*(int*)((char*)(v1088) + 32));
                t21 = (unsigned int)(v1090 & (unsigned int)4194303);
                if (t21 != (unsigned int)0) {
                    v1091 = (unsigned int)(v1090 - (unsigned int)1);
                    *(int*)((char*)(v1088) + 32) = (int)(v1091);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((__int64)(v1088));
                }
            }
            LCopy:;
            *(__int64*)((char*)(v1071)) = (__int64)((__int64)0);
        }
    }
    v1107 = (__int64)(v1005);
    return (__int64)(v1107);
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_Value

// @f4 0x14205f680
namespace ns_Scaleform_GFx_CharPosInfo_ctor_AS3_All {
struct Shared;

struct CharPosInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    float Matrix_1_M[2][4]; // +0x20
    Shared* pFilters;   // 0x40
    uint32_t Ratio;
    uint32_t Depth;
    uint32_t CharacterId;
    uint64_t ClassName;
    uint16_t ClipDepth;
    uint16_t Flags;
    uint8_t BlendMode;
    uint8_t Visible;
};

void Scaleform_RefCountImpl_AddRef(Shared* shared);

CharPosInfo* Scaleform_GFx_CharPosInfo_ctor(CharPosInfo* self, const CharPosInfo* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->Matrix_1_M[0][0] = other->Matrix_1_M[0][0];
    self->Matrix_1_M[0][1] = other->Matrix_1_M[0][1];
    self->Matrix_1_M[0][2] = other->Matrix_1_M[0][2];
    self->Matrix_1_M[0][3] = other->Matrix_1_M[0][3];
    self->Matrix_1_M[1][0] = other->Matrix_1_M[1][0];
    self->Matrix_1_M[1][1] = other->Matrix_1_M[1][1];
    self->Matrix_1_M[1][2] = other->Matrix_1_M[1][2];
    self->Matrix_1_M[1][3] = other->Matrix_1_M[1][3];
    if (other->pFilters)
        Scaleform_RefCountImpl_AddRef(other->pFilters);
    self->pFilters = other->pFilters;
    self->Ratio = other->Ratio;
    self->Depth = other->Depth;
    self->CharacterId = other->CharacterId;
    self->ClassName = other->ClassName;
    self->ClipDepth = other->ClipDepth;
    self->Flags = other->Flags;
    self->BlendMode = other->BlendMode;
    self->Visible = other->Visible;
    return self;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_ctor_AS3_All

// @f4 0x14205f740  Scaleform/gfx/gfx_charposinfo.h:117
namespace ns_Scaleform_GFx_CharPosInfo_ctor_AS3_All_2 {
// src: PC_PDB_2019 0x14205f740
namespace Scaleform { namespace Render {
class Cxform
{
public:
    uint8_t pad[32];
    Cxform();
};
}}

struct CharPosInfo
{
    Scaleform::Render::Cxform ColorTransform;  // 0x00
    float Matrix_1[8];              // 0x20
    uint64_t pFilters;       // 0x40
    volatile uint64_t RatioDepth;   // 0x48 (Ratio + Depth)
    uint32_t CharacterId;    // 0x50
    uint32_t pad50;
    const char* volatile ClassName; // 0x58
    volatile uint32_t ClipFlags;    // 0x60 (ClipDepth + Flags)
    uint8_t BlendMode;       // 0x64
    uint8_t Visible;         // 0x65
    CharPosInfo();
};

CharPosInfo::CharPosInfo()
    : ColorTransform()
{
    this->Matrix_1[0] = 1.0f;
    this->Matrix_1[1] = 0.0f;
    this->Matrix_1[2] = 0.0f;
    this->Matrix_1[3] = 0.0f;
    this->Matrix_1[4] = 0.0f;
    this->Matrix_1[5] = 1.0f;
    this->Matrix_1[6] = 0.0f;
    this->Matrix_1[7] = 0.0f;
    this->pFilters = 0;
    this->CharacterId = 0x40000;
    this->ClipFlags = 0;
    this->RatioDepth = 0;
    this->ClassName = 0;
    this->BlendMode = 0;
    this->Visible = 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_ctor_AS3_All_2

// @f4 0x14205f840  Scaleform/gfx/as3/as3_object.cpp:1952
namespace ns_Scaleform_GFx_AS3_Class_ctor {
struct Traits;
struct VM;
struct Class;
struct Object4;
struct Object5;
struct Object6;
struct Scaleform_GFx_AS3_InstanceTraits_Traits;
struct Scaleform_GFx_AS3_Class;

struct Traits
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
    uint8_t pad24[0x5c];
    VM* pVM; // +0x80
    uint8_t pad88[0x8];
    Object4* pParent; // +0x90
    uint8_t pad98[0x30];
    Scaleform_GFx_AS3_InstanceTraits_Traits* ITraits; // +0xc8
};

struct VM
{
    uint8_t pad0[0x18];
    void* GC; // +0x18
};

struct Class
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    int RefCount; // +0x20
    uint8_t pad24[0x4];
    void* pTraits; // +0x28
    void* DynAttrs; // +0x30
    void* pUserDataHolder; // +0x38
    void* ParentClass; // +0x40
    void* pPrototype; // +0x48
};

struct Object4
{
    uint8_t pad0[0xc8];
    Object5* mc8; // +0xc8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(Traits*, void*);
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

struct Object6
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

struct Scaleform_GFx_AS3_InstanceTraits_Traits
{
    uint8_t pad0[0x88];
    Scaleform_GFx_AS3_Class* pConstructor; // +0x88
};

struct Scaleform_GFx_AS3_Class
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

extern unsigned char Scaleform_GFx_AS3_Object_vftable[];
extern unsigned char Scaleform_GFx_AS3_Class_vftable[];
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void* Scaleform_GFx_AS3_Class_ctor(Class* apThis, Traits* t)
{
    void* value2 = t->pVM->GC;
    apThis->RefCount = 1;
    (&apThis->m0)[0] = Scaleform_GFx_AS3_Object_vftable;
    apThis->m8 = value2;
    apThis->pTraits = t;
    t->RefCount = (t->RefCount + 1) & 0x8fbfffff;
    apThis->DynAttrs = 0;
    (&apThis->m0)[0] = Scaleform_GFx_AS3_Class_vftable;
    apThis->pUserDataHolder = 0;
    Object6* value7;
    if (t->pParent != 0)
    {
        Object5* value6 = t->pParent->mc8;
        if (t->pParent->mc8->m88 == 0)
        {
            void* value4 = t->pParent->mc8;
            t->pParent->mc8->vf10(t, value2);
            value6 = (Object5*)value4;
        }
        value7 = (Object6*)value6->m88;
    }
    else
    {
        value7 = 0;
    }
    apThis->ParentClass = value7;
    if (value7 != 0)
    {
        value7->RefCount = (value7->RefCount + 1) & 0x8fbfffff;
    }
    apThis->pPrototype = 0;
    void* value17 = t->ITraits;
    if ((void*)apThis != (void*)t->ITraits->pConstructor)
    {
        Scaleform_GFx_AS3_InstanceTraits_Traits* value16 = t->ITraits;
        if (t->ITraits->pConstructor != 0)
        {
            void* value15;
            if ((((unsigned __int64)t->ITraits->pConstructor) & 1) != 0)
            {
                void* value10 = t->ITraits;
                t->ITraits->pConstructor = (Scaleform_GFx_AS3_Class*)((uint8_t*)t->ITraits->pConstructor - 1);
                value15 = value10;
            }
            else
            {
                void* value14 = t->ITraits;
                if ((t->ITraits->pConstructor->RefCount & 0x3fffff) != 0)
                {
                    void* value11 = t->ITraits->pConstructor;
                    void* value12 = t->ITraits;
                    t->ITraits->pConstructor->RefCount = t->ITraits->pConstructor->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value11);
                    value14 = value12;
                }
                value15 = value14;
            }
            value16 = (Scaleform_GFx_AS3_InstanceTraits_Traits*)value15;
        }
        value16->pConstructor = (Scaleform_GFx_AS3_Class*)apThis;
        value17 = value16;
    }
    return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_ctor

// @f4 0x14205fa60  Scaleform/gfx/as3/as3_movieroot.h:490
namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor {
// Same code as 0x1400aa410 (matched). Original: Scaleform::GFx::AS3::MovieRoot::MouseState::DoubleClickInfo::DoubleClickInfo

struct DoubleClickInfo {
    int PrevClickTime;
};

DoubleClickInfo* Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor(DoubleClickInfo* integer)
{
    integer->PrevClickTime = 0;
    return integer;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor

// @f4 0x14205fd00
namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor {
// Source record: two pointer-sized values pulled out of the caller's record.
struct Exception {
    void* info_Data_Data;
    void* info_Data_Size;
};

// Destination object: three leading pointer-sized slots are cleared.
struct Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception {
    void* info_Data_Data;
    void* info_Data_Size;
    void* info_Data_Policy;
};

extern "C" void Scaleform_ArrayData_Append_Abc(void* target, void* first, void* second);

// Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor: clear the target's head, then seed it from the source record.
Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception* Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor(Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception* target, const Exception* source)
{
    target->info_Data_Data = NULL;
    target->info_Data_Size = NULL;
    target->info_Data_Policy = NULL;
    Scaleform_ArrayData_Append_Abc(target, source->info_Data_Data, source->info_Data_Size);
    return target;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor

// @f4 0x14205fd60  Scaleform/gfx/as3/abc/AS3_Abc.h:1640
namespace ns_Scaleform_GFx_AS3_Abc_File_ctor {
struct ConstPool { char pad00[0xb8]; };   // the members used here
struct File   // the members used here
{
    char pad00[0x10];
    unsigned long DataSize;   // 0x10
    char pad14[0x4];
    layout::String Source;   // 0x18
    char pad20[0x8];
    ConstPool Const_Pool;   // 0x28
    layout::Abc_MethodTable Methods;   // 0xe0
    layout::Abc_MetadataTable Metadata;   // 0xf8
    layout::Abc_TraitTable Traits;   // 0x110
    layout::Abc_ClassTable AS3_Classes;   // 0x128
    layout::Abc_ScriptTable Scripts;   // 0x140
    layout::Abc_MethodBodyTable MethodBodies;   // 0x158
};

// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14205fd60 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_AS3_Abc_File_vftable[];
uint8_t* Scaleform_String_ctor_SF_String_2(uint8_t*);
uint8_t* Scaleform_GFx_AS3_Abc_ConstPool_ctor(uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_GFx_AS3_Abc_File_ctor(File* self)
{
    *(uint64_t*)(self) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(self))->f = 1;
    self->DataSize = 0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_GFx_AS3_Abc_File_vftable;
    Scaleform_String_ctor_SF_String_2((reinterpret_cast<uint8_t*>(&self->Source)));
    Scaleform_GFx_AS3_Abc_ConstPool_ctor((reinterpret_cast<uint8_t*>(&self->Const_Pool)));
    self->Methods.Info.Data.Data = nullptr;
    self->Methods.Info.Data.Size = 0;
    self->Methods.Info.Data.Policy.Capacity = 0;
    self->Metadata.Info.Data.Data = nullptr;
    self->Metadata.Info.Data.Size = 0;
    self->Metadata.Info.Data.Policy.Capacity = 0;
    self->Traits.TraitInfos.Data.Data = nullptr;
    self->Traits.TraitInfos.Data.Size = 0;
    self->Traits.TraitInfos.Data.Policy.Capacity = 0;
    self->AS3_Classes.Info.Data.Data = nullptr;
    self->AS3_Classes.Info.Data.Size = 0;
    self->AS3_Classes.Info.Data.Policy.Capacity = 0;
    self->Scripts.Info.Data.Data = nullptr;
    self->Scripts.Info.Data.Size = 0;
    self->Scripts.Info.Data.Policy.Capacity = 0;
    self->MethodBodies.Info.Data.Data = nullptr;
    self->MethodBodies.Info.Data.Size = 0;
    self->MethodBodies.Info.Data.Policy.Capacity = 0;
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_File_ctor

// @f4 0x14205fe30
namespace ns_Scaleform_Render_FillStyleType_ctor {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct FillStyleType {
    uint32_t Color;
    uint32_t unk04;
    void* pFill;
};

extern "C" FillStyleType* Scaleform_Render_FillStyleType_ctor(FillStyleType* self, FillStyleType* src)
{
    self->Color = src->Color;
    void* p = src->pFill;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    self->pFill = src->pFill;
    return self;
}
}   // namespace ns_Scaleform_Render_FillStyleType_ctor

// @f4 0x14205feb0  Scaleform/gfx/as3/as3_avmstage.cpp:37
namespace ns_Scaleform_GFx_AS3_FrameCounter_ctor {
// src: PC_PDB_2019 0x14205feb0
extern uint8_t Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport[];
extern uint8_t Scaleform_GFx_AS3_FrameCounter_vftable_LogBase[];
struct ResourceId { unsigned int Id; };
void Scaleform_GFx_InteractiveObject_ctor(void* self, void* a, void* b, void* c, ResourceId* id);

struct FrameCounter
{
    uint64_t vptr0;
    uint8_t pad08[0x10];
    uint64_t vptr18;
    uint8_t pad20[0xb8];
    volatile uint64_t pRoot;
    FrameCounter(void* def, void* root, void* parent, ResourceId* id);
};

FrameCounter::FrameCounter(void* pbindingDefImpl, void* pasRoot, void* pparent, ResourceId* id)
{
    ResourceId local = *id;
    Scaleform_GFx_InteractiveObject_ctor(this, pbindingDefImpl, pasRoot, pparent, &local);
    this->vptr0 = (uint64_t)Scaleform_GFx_AS3_FrameCounter_vftable_RefCountBaseWeakSupport;
    this->vptr18 = (uint64_t)Scaleform_GFx_AS3_FrameCounter_vftable_LogBase;
    this->pRoot = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_ctor

// @f4 0x142060270  Scaleform/gfx/as3/as3_instance.cpp:391
namespace ns_Scaleform_GFx_AS3_Instance_ctor_InstanceTraits {
// src: PC_PDB_2019 0x142060270
extern uint8_t Scaleform_GFx_AS3_Object_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instance_vftable[];
void Scaleform_GFx_AS3_Traits_ConstructTail(void* traits, void* obj);

struct NsObj
{
    uint8_t pad[0x18];
    volatile uint64_t GC;
};

struct Traits
{
    uint8_t pad[0x20];
    volatile uint32_t RefCount;   // 0x20
    uint8_t pad24[0x5c];          // to 0x80
    NsObj* pVM;                    // 0x80
};

struct Instance
{
    volatile uint64_t vptr;        // 0
    volatile uint64_t field8;      // 8
    uint8_t pad10[0x10];           // 0x10..0x1f
    volatile uint32_t RefCount;     // 0x20
    uint8_t pad24[4];
    volatile uint64_t pTraits;     // 0x28
    volatile uint64_t DynAttrs;     // 0x30
    volatile uint64_t pUserDataHolder;     // 0x38
    Instance(Traits& t);
};

Instance::Instance(Traits& t)
{
    NsObj* ns = t.pVM;
    uint64_t v8 = ns->GC;
    this->RefCount = 1;
    this->vptr = (uint64_t)Scaleform_GFx_AS3_Object_vftable;
    this->field8 = v8;
    this->pTraits = (uint64_t)&t;
    uint32_t r = t.RefCount;
    ++r;
    r &= 0x8fbfffff;
    t.RefCount = r;
    this->DynAttrs = 0;
    this->pUserDataHolder = 0;
    this->vptr = (uint64_t)Scaleform_GFx_AS3_Instance_vftable;
    Scaleform_GFx_AS3_Traits_ConstructTail(&t, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_ctor_InstanceTraits

// @f4 0x1420602e0  Scaleform/gfx/as3/as3_intervaltimer.cpp:27
namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Value {
// src: PC_PDB_2019 0x1420602e0 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::IntervalTimer::IntervalTimer(const Value& function, unsigned delay, bool timeout) (symbols file)

extern uint8_t Scaleform_RefCountImplCore_vftable[];     // Scaleform::RefCountImplCore::`vftable'
extern uint8_t Scaleform_GFx_AS3_IntervalTimer_vftable[];     // Scaleform::GFx::AS3::IntervalTimer::`vftable'

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Scaleform::RefCountImplCore: the reference count starts at 1.
struct LocalRefCountImplCore
{
    const void* vt;
    volatile int RefCount;

    LocalRefCountImplCore() : vt(Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~LocalRefCountImplCore();
};

// Scaleform::GFx::ASIntervalTimerIntf (RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem>)
struct LocalASIntervalTimerIntf : LocalRefCountImplCore
{
    LocalASIntervalTimerIntf() { vt = Scaleform_GFx_AS3_IntervalTimer_vftable; }
};

struct WeakProxy
{
    int RefCount;
    void AddRef() { ++RefCount; }
};

struct ASStringNode
{
    uint8_t pad00[0x18];
    uint32_t RefCount;
    void AddRef() { ++RefCount; }
};

struct GASRefCountBase
{
    uint8_t pad00[0x20];
    uint32_t RefCount;
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    struct VStr
    {
        void* _1;
        void* _2;
    };

    uint32_t Flags;
    WeakProxy* pWeakProxy;
    VStr VS;

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            pWeakProxy->AddRef();
        else
            AddRefInternal();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            ((ASStringNode*)VS._1)->AddRef();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            if (VS._1)
                ((GASRefCountBase*)VS._1)->AddRef();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            if (VS._2)
                ((GASRefCountBase*)VS._2)->AddRef();
            break;
        default:
            break;
        }
    }
};

// SPtr<Instances::fl_utils::Timer>; Init() sets it to null.
struct LocalSPtr
{
    void* pObject;
    void Init() { pObject = 0; }
};

// ArrayLH<T>; Init() leaves it empty with no storage.
template<class T>
struct LocalArrayLH
{
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    void Init() { Data = 0; Size = 0; Capacity = 0; }
};

class IntervalTimer : public LocalASIntervalTimerIntf
{
public:
    IntervalTimer(const Value& function, unsigned delay, bool timeout);

    Value Function;                     // 0x10
    LocalSPtr TimerObj;             // 0x30
    LocalArrayLH<Value> Params;     // 0x38
    unsigned CurrentCount;              // 0x50
    unsigned RepeatCount;               // 0x54
    unsigned Interval;                  // 0x58 (microseconds)
    uint64_t InvokeTime;                // 0x60
    int Id;                             // 0x68
    bool Active;                        // 0x6c
    bool Timeout;                       // 0x6d
};

// Copies the callback (taking a reference on it), clears the timer object and the
// argument list, and stores the delay in microseconds.
IntervalTimer::IntervalTimer(const Value& function, unsigned delay, bool timeOut)
{
    Function.Flags = function.Flags;
    Function.pWeakProxy = function.pWeakProxy;
    Function.VS = function.VS;
    if (function.IsRefCounted())
        function.AddRef();
    TimerObj.Init();
    Params.Init();
    CurrentCount = 0;
    RepeatCount = 0;
    Interval = delay * 1000;
    InvokeTime = 0;
    Id = 0;
    Active = true;
    Timeout = timeOut;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Value

// @f4 0x1420603c0  Scaleform/gfx/as3/as3_intervaltimer.cpp:35
namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Instances {
struct IntervalTimer;
struct Timer;

struct IntervalTimer
{
    void* volatile m0; // +0x0
    volatile int RefCount; // +0x8
    uint8_t padc[0x4];
    volatile int Function_Flags; // +0x10
    uint8_t pad14[0x4];
    void* volatile Function_Bonus; // +0x18
    uint8_t pad20[0x10];
    void* TimerObj; // +0x30
    void* Params_Data_Data; // +0x38
    void* Params_Data_Size; // +0x40
    void* Params_Data_Policy; // +0x48
    int CurrentCount; // +0x50
    int RepeatCount; // +0x54
    int Interval; // +0x58
    uint8_t pad5c[0x4];
    void* InvokeTime; // +0x60
    int Id; // +0x68
    uint8_t Active;
    uint8_t Timeout; // +0x6c
};

struct Timer
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_AS3_IntervalTimer_vftable[];

IntervalTimer* Scaleform_GFx_AS3_IntervalTimer_ctor(IntervalTimer* apArg1, Timer* timerObj, unsigned int delay, unsigned int curCount, unsigned int repeatCount)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    apArg1->RefCount = 1;
    apArg1->m0 = Scaleform_GFx_AS3_IntervalTimer_vftable;
    apArg1->Function_Flags = 0;
    apArg1->Function_Bonus = 0;
    (&apArg1->TimerObj)[0] = timerObj;
    if (timerObj != 0)
    {
        timerObj->RefCount = (timerObj->RefCount + 1) & 0x8fbfffff;
    }
    apArg1->Params_Data_Data = 0;
    (&apArg1->Params_Data_Size)[0] = 0;
    (&apArg1->Params_Data_Policy)[0] = 0;
    apArg1->RepeatCount = repeatCount;
    apArg1->CurrentCount = curCount;
    apArg1->Interval = delay * 0x3e8;
    apArg1->InvokeTime = 0;
    apArg1->Id = 0;
    apArg1->Active = 0x1; apArg1->Timeout = 0x0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Instances

// @f4 0x142060430  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_int {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_int(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_int

// @f4 0x142060440  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_Function {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_Function(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_Function

// @f4 0x142060450  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_ASStringNodeHashFunc {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_ASStringNodeHashFunc(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_ASStringNodeHashFunc

// @f4 0x142060460  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_Object {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_Object(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_Object

// @f4 0x142060470  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AbcMultinameHash {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_AbcMultinameHash(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AbcMultinameHash

// @f4 0x142060480  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_MultinameHash {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_MultinameHash(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_MultinameHash

// @f4 0x142060490  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_Ptr {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_Ptr(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_Ptr

// @f4 0x1420604a0  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_Abc {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_Abc(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_Abc

// @f4 0x1420604b0  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_GASRefCountBase {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_GASRefCountBase(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_GASRefCountBase

// @f4 0x1420604c0  Scaleform/kernel/sf_hash.h:631
namespace ns_Scaleform_HashSetBase_Iterator_ctor_GlobalObjectScript {
// Private stand-in (Q5 debt): a two-pointer record.
struct Scaleform_HashSetBase_Iterator {
    void* pHash;
    void* Index;
};

// Initializes the record from the two arguments and returns it.
Scaleform_HashSetBase_Iterator* Scaleform_HashSetBase_Iterator_ctor_GlobalObjectScript(Scaleform_HashSetBase_Iterator* self, void* h, void* index)
{
    self->pHash = h;
    self->Index = index;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_GlobalObjectScript

// @f4 0x1420604d0  Scaleform/gfx/as3/as3_vm.h:288

extern "C" TargetStruct* Scaleform_GFx_AS3_AbcMultinameHash_Key_ctor(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}

// @f4 0x1420604f0  Scaleform/gfx/as3/as3_vm.h:287
// src: PDB 1.10.155 name Scaleform::GFx::AS3::AbcMultinameHash::Key::Key.
// One stored pair: a pointer and a signed value.
struct ValuePair {
    void* NsInd;      // +0x00
    int64_t NextMnInd;  // +0x08
};

// Stores the pair and returns the object.
ValuePair* Scaleform_GFx_AS3_AbcMultinameHash_SPtr_Namespace_Key_ctor(ValuePair* self, void* ptr, int32_t value)
{
    self->NsInd = ptr;
    self->NextMnInd = value;
    return self;
}

// @f4 0x142060500  Scaleform/gfx/as3/as3_vm.h:187
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_ClassTraits {

struct Namespace {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t RefCount;
};

struct Scaleform_GFx_AS3_MultinameHash_Key {
    ASStringNode* Name;
    Namespace* pNs;
};

Scaleform_GFx_AS3_MultinameHash_Key* Scaleform_GFx_AS3_MultinameHash_Key_ctor_ClassTraits(Scaleform_GFx_AS3_MultinameHash_Key* dest, const Scaleform_GFx_AS3_MultinameHash_Key* other)
{
    ASStringNode* first = other->Name;
    dest->Name = first;
    ++first->RefCount;

    Namespace* second = other->pNs;
    dest->pNs = second;
    if (second != 0) {
        uint32_t flags = second->RefCount + 1;
        second->RefCount = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_ClassTraits

// @f4 0x142060530  Scaleform/gfx/as3/as3_vm.h:186
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_ClassTraits_Traits_329_ASString {

struct Namespace
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    int RefCount;
};

struct Scaleform_GFx_AS3_MultinameHash_Key
{
    ASStringNode* Name;
    Namespace* pNs;
};

Scaleform_GFx_AS3_MultinameHash_Key* Scaleform_GFx_AS3_MultinameHash_Key_ctor_ClassTraits_Traits_329_ASString(Scaleform_GFx_AS3_MultinameHash_Key* result, ASStringNode** name, Namespace* ns)
{
    ASStringNode* first = *name;
    result->Name = first;
    ++first->RefCount;

    result->pNs = ns;
    if (ns != 0) {
        int flags = ns->RefCount + 1;
        ns->RefCount = flags & 0x8fbfffff;
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_ClassTraits_Traits_329_ASString

// @f4 0x142060560  Scaleform/gfx/as3/as3_vm.h:187
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_bool {

struct Namespace {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t RefCount;
};

struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
    ASStringNode* Name;
    Namespace* pNs;
};

Scaleform_GFx_AS3_MultinameHash_bool_2_Key* Scaleform_GFx_AS3_MultinameHash_Key_ctor_bool(Scaleform_GFx_AS3_MultinameHash_bool_2_Key* dest, const Scaleform_GFx_AS3_MultinameHash_bool_2_Key* other)
{
    ASStringNode* first = other->Name;
    dest->Name = first;
    ++first->RefCount;

    Namespace* second = other->pNs;
    dest->pNs = second;
    if (second != 0) {
        uint32_t flags = second->RefCount + 1;
        second->RefCount = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_bool

// @f4 0x142060590  Scaleform/gfx/as3/as3_vm.h:186
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_bool_2_ASString {

struct Namespace
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int RefCount;
};

struct Scaleform_GFx_AS3_MultinameHash_bool_2_Key
{
    ASStringNode* Name;
    Namespace* pNs;
};

Scaleform_GFx_AS3_MultinameHash_bool_2_Key* Scaleform_GFx_AS3_MultinameHash_Key_ctor_bool_2_ASString(Scaleform_GFx_AS3_MultinameHash_bool_2_Key* result, ASStringNode** name, Namespace* ns)
{
    ASStringNode* first = *name;
    result->Name = first;
    ++first->RefCount;

    result->pNs = ns;
    if (ns != 0) {
        int flags = ns->RefCount + 1;
        ns->RefCount = flags & 0x8fbfffff;
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_bool_2_ASString

// @f4 0x1420605c0  Scaleform/kernel/sf_keycodes.h:193
// src: reasoned - stores a byte with its high bit set and returns its address.
layout::KeyModifiers* StoreByteWithHighBit(layout::KeyModifiers* output, unsigned char value)
{
    output->States = value | 0x80;
    return output;
}

// @f4 0x1420605d0
struct Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Src {
    uint32_t Level;
    void* pSprite;
};

struct Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Ref {
    uint8_t unk00[0x8];
    uint32_t unk08;
};

extern "C" Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Src* Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All(Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Src* self, Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Src* src)
{
    self->Level = src->Level;
    void* ptr = src->pSprite;
    if (ptr != nullptr)
    {
        Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Ref* ref = reinterpret_cast<Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_Ref*>(ptr);
        ++ref->unk08;
    }
    ptr = src->pSprite;
    self->pSprite = ptr;
    return self;
}

// @f4 0x1420605f0
struct LevelInfo
{
	char pad00[0x8];
	unsigned __int64 pSprite;
};


LevelInfo* Scaleform_GFx_MovieImpl_LevelInfo_ctor_AS3_All_2(LevelInfo* apThis)
{
	apThis->pSprite = 0;
	return apThis;
}

// @f4 0x142060600  Scaleform/gfx/as3/as3_gc.h:457
namespace ns_Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ctor {
struct Scaleform_GFx_AS3_RefCountCollector_328_ListRootNode
{
	void** pVtable;
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned int RefCount;
};
extern void* Scaleform_GFx_AS3_RefCountCollector_ListRootNode_vftable[];

Scaleform_GFx_AS3_RefCountCollector_328_ListRootNode* Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ctor(Scaleform_GFx_AS3_RefCountCollector_328_ListRootNode* apThis)
{
	apThis->RefCount = 1;
	apThis->u8 = 0;
	apThis->pVtable = Scaleform_GFx_AS3_RefCountCollector_ListRootNode_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ctor

// @f4 0x142060620  Scaleform/gfx/as3/as3_movieroot.cpp:3073
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_utils {
extern char Scaleform_GFx_LoadQueueEntry_vftable[];
extern char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_String_ctor_char_SF_String_2(void*, const char*);
void Scaleform_String_ctor_SF_String_2(void*);
extern "C" void Scaleform_String_operator_assign_SF_String(void*, const void*);
extern "C" void Scaleform_GFx_AS3_SPtr_SetPtr_Loader(void*, void*);
extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void Scaleform_AutoPtr_operator_assign_ArrayPOD(void*, void*);
extern "C" void Scaleform_ArrayData_Resize_AllocatorGH_POD(void*, uint64_t);

typedef void (*FreeFunc)(void*, void*);
typedef void* (*AllocFunc)(void*, void*, int64_t, void*);

struct HeapVtable
{
    void* operations[12];
    FreeFunc freeFunc;
    void* allocAligned;
    AllocFunc allocFunc;
    __forceinline HeapVtable(const HeapVtable& rhs_) : freeFunc(rhs_.freeFunc), allocAligned(rhs_.allocAligned), allocFunc((&rhs_.allocFunc)[0]) { memcpy(operations, rhs_.operations, sizeof(operations)); }
    HeapVtable() {}
};

struct LocalString
{
    uintptr_t data;

    __forceinline explicit LocalString(const char* text)
    {
        Scaleform_String_ctor_char_SF_String_2(this, text);
    }
};

struct StringRefData
{
    uint64_t length;
    volatile long refCount;
    ~StringRefData() throw() {}
};

struct ByteArray
{
    uint8_t pad0[0x48];
    unsigned int Length;
    uint8_t pad4c[0x4];
    void* Data_Data_Data;
};

struct ArrayData
{
    void* data;
    uint64_t size;
};

struct ArrayPOD
{
    uint64_t data;
    int64_t size;
    uint64_t capacity;
};

struct LoadQueueEntry
{
    void* vtable;
    uint64_t pNext;
    uint32_t Type;
    int Method;
    uintptr_t URL;
    uint32_t EntryTime;
    uint16_t field24;
    uint64_t mLoader;
    uint64_t mURLLoader;
    uint64_t mURLRequest;
    uint64_t mBytes;
    uint8_t mBytes_Owner;
    void* volatile NotifyLoadInitCInterface;
    volatile bool FirstExec;

    LoadQueueEntry* Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_utils(ByteArray* bytes, void* loader, int method);
};

LoadQueueEntry* LoadQueueEntry::Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_utils(ByteArray* bytes, void* loader, int method)
{
    LoadQueueEntry* entry = this;
    {
        const LocalString& name = LocalString("");

        ((void**)entry)[0] = (void*)&Scaleform_GFx_LoadQueueEntry_vftable;
        Scaleform_String_ctor_SF_String_2(&entry->URL);


        {
          uint32_t flag;
          uintptr_t flagExpr = (name.data & ~(uintptr_t)3) + 0xc;
          if (flagExpr == 0)
              flag = 1u;
          else
              flag = 0u;
          entry->Method = method;
          entry->pNext = 0;
          entry->Type = flag;
        }
        auto* fieldPtr1 = &entry->URL;
        Scaleform_String_operator_assign_SF_String(fieldPtr1, &name);

        __declspec(align(16)) StringRefData* refData = reinterpret_cast<StringRefData*>(name.data & ~(uintptr_t)3);
        (&entry->EntryTime)[0] = 0xffffffffu;
        (&entry->field24)[0] = 0;
        if ((_InterlockedDecrement(&refData->refCount)) == 0)
        {
            HeapVtable* heapVtable = *(HeapVtable**)Scaleform_Memory_pGlobalHeap;
            heapVtable->freeFunc(Scaleform_Memory_pGlobalHeap, refData);
        }
    }

    ((void**)entry)[0] = (void*)&Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    uint64_t* loaderSlot = &entry->mLoader;
    loaderSlot[0] = 0;
    (&entry->mURLLoader)[0] = 0;
    (&entry->mURLRequest)[0] = 0;
    (&entry->mBytes)[0] = 0;
    (&entry->mBytes_Owner)[0] = 1;
    entry->NotifyLoadInitCInterface = 0;
    Scaleform_GFx_AS3_SPtr_SetPtr_Loader(loaderSlot, loader);

    entry->FirstExec = true;
    void* notify = entry->NotifyLoadInitCInterface;
    if (notify)
        Scaleform_RefCountImpl_Release(notify);
    entry->NotifyLoadInitCInterface = 0;

    int allocType = 2;
    HeapVtable* heapVtable = *(HeapVtable**)Scaleform_Memory_pGlobalHeap;
    void* allocated;
    allocated = heapVtable->allocFunc(Scaleform_Memory_pGlobalHeap, entry, 0x18, &allocType);
    if (allocated)
    {
        ArrayPOD* pod = (ArrayPOD*)allocated;
        pod->data = 0;
        pod->size = 0;
        pod->capacity = 0;
    }
    else
    {
        allocated = 0;
    }
    auto* fieldPtr2 = &entry->mBytes;
    Scaleform_AutoPtr_operator_assign_ArrayPOD(fieldPtr2, allocated);

    Scaleform_ArrayData_Resize_AllocatorGH_POD((void*)entry->mBytes, bytes->Length);
    ArrayData* array = (ArrayData*)entry->mBytes;
    memcpy(array->data, bytes->Data_Data_Data, array->size);
    return entry;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_utils

// @f4 0x142060780  Scaleform/gfx/as3/as3_movieroot.cpp:3064
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_net_URLRequest {
struct Object;
struct Object2;
struct LoadQueueEntry;
struct Object4;
struct MemoryHeap;
struct Scaleform_GFx_AS3_SPtr;

struct Object
{
    Object2* m0;
};

struct Object2
{
    void* m0;
};

struct LoadQueueEntry
{
    void* m0;
    void* pNext;
    int Type;
    int Method;
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned int EntryTime;
    unsigned char QuietOpen;
    unsigned char Canceled;
    uint8_t pad26[0x2];
    unsigned char m28;
    uint8_t pad29[0x7];
    void* mURLLoader;
    void* mURLRequest;
    void* mBytes_pObject;
    unsigned char mBytes_Owner;
    uint8_t pad49[0x7];
    void* NotifyLoadInitCInterface;
    unsigned char FirstExec;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(Object4*);
};

struct Scaleform_GFx_AS3_SPtr
{
    void* pObject;
};

struct StackObj40
{
    void* m0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LoadQueueEntry_vftable[];
extern unsigned char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
void* Scaleform_GFx_AS3_SPtr_SetPtr_Loader(Scaleform_GFx_AS3_SPtr*, void*);
void* Scaleform_GFx_AS3_SPtr_SetPtr_URLRequest(void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_String_ctor_char_SF_String_2(void*, void*);
void* Scaleform_String_ctor_SF_String_2(void*);
void* Scaleform_String_operator_assign_SF_String(void*, void*);
Object* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(void*, void*, void*, int);

void* Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_net_URLRequest(LoadQueueEntry* apArg1, void* request, void* loader, int method, bool quietOpen)
{
    StackObj40 tmp;
    void* value2;
    if (request != 0)
    {
        Object* result = (Object*)(Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(request, request, loader, method));
        value2 = result->m0->m0;
    }
    else
    {
        value2 = "";
    }
    Scaleform_String_ctor_char_SF_String_2(&tmp, value2);
    apArg1->m0 = Scaleform_GFx_LoadQueueEntry_vftable;
    Scaleform_String_ctor_SF_String_2(&apArg1->m18);
    int zero = 0;
    unsigned __int64 val = ((unsigned __int64)tmp.m0 & 0xfffffffffffffffcULL) + 0xc;
    apArg1->Type = (val == 0) ? 1 : zero;
    apArg1->Method = method;
    apArg1->pNext = (void *)(zero);
    Scaleform_String_operator_assign_SF_String(&apArg1->m18, &tmp);
    apArg1->EntryTime = 0xffffffff;
    apArg1->QuietOpen = quietOpen;
    apArg1->Canceled = 0;
    Object4* sub = (Object4*)(((unsigned __int64)tmp.m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    apArg1->m0 = Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    Scaleform_GFx_AS3_SPtr* sub2 = (Scaleform_GFx_AS3_SPtr*)&apArg1->m28;
    sub2->pObject = 0;
    apArg1->mURLLoader = 0;
    apArg1->mURLRequest = 0;
    apArg1->mBytes_pObject = 0;
    apArg1->mBytes_Owner = 1;
    apArg1->NotifyLoadInitCInterface = 0;
    Scaleform_GFx_AS3_SPtr_SetPtr_Loader(sub2, loader);
    Scaleform_GFx_AS3_SPtr_SetPtr_URLRequest(&apArg1->mURLRequest, request);
    (&apArg1->FirstExec)[0] = 1;
    void* rcx = apArg1->NotifyLoadInitCInterface;
    if (rcx != 0)
    {
        Scaleform_RefCountImpl_Release(rcx);
    }
    apArg1->NotifyLoadInitCInterface = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_fl_net_URLRequest

// @f4 0x1420608b0  Scaleform/gfx/as3/as3_movieroot.cpp:3084
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_URLLoader {
struct Object;
struct Object2;
struct LoadQueueEntry;
struct Object4;
struct MemoryHeap;
struct Scaleform_GFx_AS3_SPtr;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct LoadQueueEntry
{
    void* m0; // +0x0
    void* pNext; // +0x8
    int Type; // +0x10
    int Method; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned int EntryTime; // +0x20
    unsigned char QuietOpen; // +0x24
    unsigned char Canceled; // +0x25
    uint8_t pad26[0x2];
    void* mLoader; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* mURLRequest; // +0x38
    void* mBytes_pObject; // +0x40
    unsigned char mBytes_Owner; // +0x48
    uint8_t pad49[0x7];
    void* NotifyLoadInitCInterface; // +0x50
    unsigned char FirstExec; // +0x58
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(Object4*);
};

struct Scaleform_GFx_AS3_SPtr
{
    void* pObject; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_LoadQueueEntry_vftable[];
extern unsigned char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
void* Scaleform_GFx_AS3_SPtr_SetPtr_URLLoader(Scaleform_GFx_AS3_SPtr*, void*);
void* Scaleform_GFx_AS3_SPtr_SetPtr_URLRequest(void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_String_ctor_char_SF_String_2(void*, void*);
void* Scaleform_String_ctor_SF_String_2(void*);
void* Scaleform_String_operator_assign_SF_String(void*, void*);
Object* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(void*, void*, void*, int);

void* Scaleform_GFx_AS3_LoadQueueEntry_ctor_URLLoader(LoadQueueEntry* apArg1, void* request, void* loader, int method, bool quietOpen)
{
    StackObj40 tmp;
    void* value2;
    if (request != 0)
    {
        Object* result = (Object*)(Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(request, request, loader, method));
        value2 = result->m0->m0;
    }
    else
    {
        value2 = "";
    }
    Scaleform_String_ctor_char_SF_String_2(&tmp, value2);
    apArg1->m0 = Scaleform_GFx_LoadQueueEntry_vftable;
    Scaleform_String_ctor_SF_String_2(&apArg1->m18);
    apArg1->Method = method;
    apArg1->pNext = 0;
    apArg1->Type = 4;
    Scaleform_String_operator_assign_SF_String(&apArg1->m18, &tmp);
    apArg1->EntryTime = 0xffffffff;
    apArg1->QuietOpen = quietOpen;
    apArg1->Canceled = 0;
    Object4* sub = (Object4*)(((unsigned __int64)tmp.m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    apArg1->mLoader = 0;
    Scaleform_GFx_AS3_SPtr* sub2 = (Scaleform_GFx_AS3_SPtr*)&apArg1->m30;
    sub2->pObject = 0;
    apArg1->mURLRequest = 0;
    apArg1->mBytes_pObject = 0;
    apArg1->mBytes_Owner = 1;
    apArg1->NotifyLoadInitCInterface = 0;
    Scaleform_GFx_AS3_SPtr_SetPtr_URLLoader(sub2, loader);
    Scaleform_GFx_AS3_SPtr_SetPtr_URLRequest(&apArg1->mURLRequest, request);
    (&apArg1->FirstExec)[0] = 1;
    if (apArg1->NotifyLoadInitCInterface != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->NotifyLoadInitCInterface);
    }
    apArg1->NotifyLoadInitCInterface = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_URLLoader

// @f4 0x1420609c0  Scaleform/gfx/GFx_PlayerTasks.h:99
namespace ns_Scaleform_GFx_LoadQueueEntry_ctor {
struct TaggedTarget {
    uint8_t unk00[0xc];
    uint32_t value;
};

struct TaggedKey {
    uintptr_t bits;

    TaggedTarget* Target() const { return reinterpret_cast<TaggedTarget*>(bits & ~static_cast<uintptr_t>(3)); }
};

struct String {
    uint64_t pData;
};

void Scaleform_String_ctor_SF_String_2(String* holder);
void Scaleform_String_operator_assign_SF_String(String* holder, const TaggedKey* key);

extern const void* const Scaleform_GFx_LoadQueueEntry_vftable[];

// A keyed slot: remembers the key, a mode (4 when forced, otherwise whether the key has no target) and an index.
struct LoadQueueEntry {
    const void* const* vtable;
    uint64_t pNext;
    uint32_t Type;
    uint32_t Method;
    String URL;
    int32_t EntryTime;
    bool QuietOpen;
    bool Canceled;
};

LoadQueueEntry* Scaleform_GFx_LoadQueueEntry_ctor(LoadQueueEntry* slot, const TaggedKey* url, uint32_t method, bool loadingVars, bool quietOpen) {
    slot->vtable = Scaleform_GFx_LoadQueueEntry_vftable;
    Scaleform_String_ctor_SF_String_2(&slot->URL);
    slot->Type = loadingVars ? 4 : (&url->Target()->value == 0);
    slot->Method = method;
    slot->pNext = 0;
    Scaleform_String_operator_assign_SF_String(&slot->URL, url);
    slot->QuietOpen = quietOpen;
    slot->EntryTime = -1;
    slot->Canceled = false;
    return slot;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntry_ctor

// @f4 0x142060b70
namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_AS3_All {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct LoadedMovieDefInfo {
    void* pMovieDef;
    uint32_t UseCnt;
    uint32_t pad0c;
};

extern "C" LoadedMovieDefInfo* Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_AS3_All(LoadedMovieDefInfo* self, LoadedMovieDefInfo* src)
{
    void* p = src->pMovieDef;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->pMovieDef = src->pMovieDef;
    self->UseCnt = src->UseCnt;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_AS3_All

// @f4 0x142060bb0  Scaleform/gfx/as3/as3_movieroot.h:675
namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_MovieDefImpl {
struct LoadedMovieDefInfo
{
    void*    pMovieDef;
    uint32_t UseCnt;
};

extern "C" void Scaleform_GFx_Resource_AddRef(void* p);

LoadedMovieDefInfo* Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_MovieDefImpl(LoadedMovieDefInfo* self, void* def)
{
    if (def)
        Scaleform_GFx_Resource_AddRef(def);
    self->pMovieDef = def;
    uint32_t* p = &self->UseCnt;
    *p = 1;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_MovieDefImpl

// @f4 0x142060bf0  Scaleform/gfx/GFx_Loader.h:623
namespace Scaleform {
struct String
{
    uintptr_t taggedData;
};
}

void Scaleform_String_ctor_SF_String(Scaleform::String* destination, const Scaleform::String* source);

struct TextBinding
{
    uint32_t Use;
    Scaleform::String FileName;
    Scaleform::String ParentPath;

    TextBinding* Scaleform_GFx_URLBuilder_LocationInfo_ctor(uint32_t bindingId, const Scaleform::String& bindingName,
                              const Scaleform::String& bindingValue);
};

TextBinding* TextBinding::Scaleform_GFx_URLBuilder_LocationInfo_ctor(uint32_t bindingId, const Scaleform::String& bindingName,
                                      const Scaleform::String& bindingValue)
{
    Use = bindingId;
    Scaleform_String_ctor_SF_String(&FileName, &bindingName);
    Scaleform_String_ctor_SF_String(&ParentPath, &bindingValue);
    return this;
}

// @f4 0x142060c50  Scaleform/gfx/as3/as3_movieroot.h:445
namespace ns_Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct MemContextPtr {
    Object* pObject;

    MemContextPtr* Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor(Object* other);
};

// Takes a reference to the new object.
MemContextPtr* MemContextPtr::Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor(Object* p)
{
    if (p)
        Scaleform_RefCountImpl_AddRef(p);
    pObject = p;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor

// @f4 0x142060cd0
namespace ns_Scaleform_GFx_AS3_MethodInfo_ctor {
// src: PC_PDB_2019 0x142060cd0
void Scaleform_ArrayData_Append_Abc(void* a, void* b, void* c);
void Scaleform_ArrayData_Append_AllocatorLH_POD_338(void* a, void* b, void* c);

struct ArrayPOD
{
    uint64_t f0;
    uint64_t f8;
    uint64_t f10;
};

struct MethodInfo
{
    uint64_t MaxOpStackSize;
    ArrayPOD OpCode;
    ArrayPOD Exception;
    MethodInfo(const MethodInfo& that);
};

MethodInfo::MethodInfo(const MethodInfo& that)
{
    this->MaxOpStackSize = that.MaxOpStackSize;
    ArrayPOD* dst = &this->OpCode;
    dst->f0 = 0;
    dst->f8 = 0;
    dst->f10 = 0;
    Scaleform_ArrayData_Append_AllocatorLH_POD_338(dst, (void*)that.OpCode.f0, (void*)that.OpCode.f8);
    dst = &this->Exception;
    dst->f0 = 0;
    dst->f8 = 0;
    dst->f10 = 0;
    Scaleform_ArrayData_Append_Abc(dst, (void*)that.Exception.f0, (void*)that.Exception.f8);
}
}   // namespace ns_Scaleform_GFx_AS3_MethodInfo_ctor

// @f4 0x142060e60  Scaleform/gfx/as3/as3_movieroot.cpp:216
namespace ns_Scaleform_GFx_AS3_MovieRoot_ctor {
struct MovieRoot;
struct ASSupport;
struct MemoryContextImpl;
struct Scaleform_GFx_AS3_MemoryContextImpl;
struct MovieImpl;
struct MemoryHeap;
struct Scaleform_GFx_Value_ObjectInterface;
struct Scaleform_GFx_MovieImpl;

struct ASSupport
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char GetAVMVersion();
};

struct MemoryContextImpl
{
    uint8_t pad0[0x10];
    void* Heap;
};

struct Scaleform_GFx_AS3_MemoryContextImpl
{
    uint8_t pad0[0x18];
    void* StringMgr;
};

struct MovieImpl
{
    uint8_t pad0[0x40];
    MemoryHeap* pHeap;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Scaleform_GFx_Value_ObjectInterface* Alloc(int, int);
};

struct Scaleform_GFx_Value_ObjectInterface
{
    void* m0;
    void* pMovieRoot;
};

struct Scaleform_GFx_MovieImpl
{
    uint8_t pad0[0x38];
    void* pObjectInterface;
    uint8_t pad40[0x2f40];
    int Flags;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_Value_ObjectInterface_vftable[];
extern unsigned char Scaleform_GFx_ASMovieRootBase_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_ASMovieRootBase[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_FlashUI[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_KeyboardState[];
extern "C" void* Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor(void*);
void* vector_constructor_iterator(void*, uint64_t, int, void* (*)(void*));
void* Scaleform_GFx_AS3_StringManager_ctor(void*, void*);
void* Scaleform_GFx_MovieImpl_SetASMovieRoot(void*, MovieRoot*);
void* Scaleform_GFx_MovieImpl_SetKeyboardListener(void*, void*);
void* Scaleform_RefCountImpl_AddRef(void*);

struct MovieRoot
{
    void* volatile m0;
    int RefCount;
    uint8_t padc[0x4];
    MovieImpl* pMovieImpl;
    void* pASSupport;
    volatile unsigned char AVMVersion;
    uint8_t pad21[0x7];
    void* m28;
    int State;
    unsigned char NeedToCheck;
    uint8_t pad35[0x3];
    void* m38;
    Scaleform_GFx_AS3_MemoryContextImpl* MemContext;
    void* pAVM_pObject;
    unsigned char pAVM_Owner;
    uint8_t pad51[0x7];
    int ExternalIntfRetVal_Flags;
    uint8_t pad5c[0x4];
    void* ExternalIntfRetVal_Bonus;
    uint8_t pad68[0x10];
    void* m78;
    void* pInvokeAliases;
    void* m88;
    void* m90;
    void* m98;
    void* ma0;
    void* ma8;
    void* mb0;
    void* mb8;
    void* mc0;
    void* mc8;
    void* md0;
    void* md8;
    void* me0;
    void* me8;
    void* mf0;
    void* mf8;
    void* m100;
    void* m108;
    void* m110;
    void* m118;
    void* m120;
    void* m128;
    int ActionQueue_ModId;
    uint8_t pad134[0x4];
    void* ActionQueue_pFreeEntry;
    int ActionQueue_FreeEntriesCount;
    uint8_t pad144[0x4];
    void* ActionQueue_pHeap;
    void* mEventChains;
    void* pStage;
    unsigned char m160;
    uint8_t pad161[0x217];
    int ASFramesToExecute;
    uint8_t pad37c[0x4];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    unsigned char m3a0;
    uint8_t pad3a1[0xbf];
    unsigned char StageInvalidated;
    unsigned char MainLoaderInfoEventsState;
    uint8_t pad462[0x6];
    void* LoadedMovieDefs;
    unsigned char Flags;
    uint8_t pad471[0x7];
    void* AccelerometerArray_pObject;
    unsigned char AccelerometerArray_Owner;
    uint8_t pad481[0x7];
    void* GeolocationArray_pObject;
    unsigned char GeolocationArray_Owner;
    uint8_t pad491[0x7];
    void* ExtensionContextArray_pObject;
    unsigned char ExtensionContextArray_Owner;

    MovieRoot* Scaleform_GFx_AS3_MovieRoot_ctor(MemoryContextImpl* memContext, Scaleform_GFx_MovieImpl* pmovie, ASSupport* pas);
};

MovieRoot* MovieRoot::Scaleform_GFx_AS3_MovieRoot_ctor(MemoryContextImpl* memContext, Scaleform_GFx_MovieImpl* pmovie, ASSupport* pas)
{
    MovieRoot& self = *this;
    self.m0 = Scaleform_RefCountImplCore_vftable;
    self.m0 = Scaleform_GFx_ASMovieRootBase_vftable;
    self.RefCount = 1;
    self.pMovieImpl = 0;
    if (pas)
    {
        Scaleform_RefCountImpl_AddRef(pas);
    }
    self.pASSupport = pas;
    self.AVMVersion = pas->GetAVMVersion();
    (&self.State)[0] = 0;
    (&self.NeedToCheck)[0] = 0;
    (&self.m0)[0] = Scaleform_GFx_AS3_MovieRoot_vftable_ASMovieRootBase;
    self.m28 = Scaleform_GFx_AS3_MovieRoot_vftable_FlashUI;
    self.m38 = Scaleform_GFx_AS3_MovieRoot_vftable_KeyboardState;
    if (memContext != 0)
    {
        Scaleform_RefCountImpl_AddRef(memContext);
    }
    (&self.MemContext)[0] = (Scaleform_GFx_AS3_MemoryContextImpl*)memContext;
    self.pAVM_pObject = 0;
    self.pAVM_Owner = 1;
    self.ExternalIntfRetVal_Flags = 0;
    self.ExternalIntfRetVal_Bonus = 0;
    self.m78 = 0;
    void* value4 = memContext->Heap;
    self.m90 = 0;
    self.m98 = 0;
    self.m88 = 0;
    self.ma8 = 0;
    self.mb0 = 0;
    self.ma0 = 0;
    self.mc0 = 0;
    self.mc8 = 0;
    self.mb8 = 0;
    self.md8 = 0;
    self.me0 = 0;
    self.md0 = 0;
    self.mf0 = 0;
    self.mf8 = 0;
    self.me8 = 0;
    self.m108 = 0;
    self.m110 = 0;
    self.m100 = 0;
    self.m120 = 0;
    self.m128 = 0;
    self.m118 = 0;
    (&self.ActionQueue_pHeap)[0] = value4;
    self.ActionQueue_ModId = 1;
    self.ActionQueue_pFreeEntry = 0;
    self.ActionQueue_FreeEntriesCount = 0;
    self.mEventChains = 0;
    (&self.pStage)[0] = 0;
    Scaleform_GFx_AS3_StringManager_ctor(&self.m160, self.MemContext->StringMgr);
    self.m380 = 0;
    (&self.m388)[0] = 0;
    auto* fieldPtr1 = &self.m390;
    (fieldPtr1)[0] = 0;
    self.m398 = 0;
    vector_constructor_iterator(&self.m3a0, 0xc, 0x10, Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor);
    self.StageInvalidated = 0;
    self.LoadedMovieDefs = 0;
    self.Flags = 0;
    self.AccelerometerArray_pObject = 0;
    self.AccelerometerArray_Owner = 1;
    self.GeolocationArray_pObject = 0;
    self.GeolocationArray_Owner = 1;
    self.ExtensionContextArray_pObject = 0;
    (&self.ExtensionContextArray_Owner)[0] = 1;
    self.ASFramesToExecute = 0;
    self.pMovieImpl = (MovieImpl*)pmovie;
    Scaleform_GFx_MovieImpl_SetASMovieRoot(pmovie, this);
    Scaleform_GFx_Value_ObjectInterface* result7 = (Scaleform_GFx_Value_ObjectInterface*)(self.pMovieImpl->pHeap->Alloc(0x10, 0));
    Scaleform_GFx_Value_ObjectInterface* value9;
    if (result7 != 0)
    {
        result7->pMovieRoot = pmovie;
        (&result7->m0)[0] = Scaleform_GFx_Value_ObjectInterface_vftable;
        value9 = result7;
    }
    else
    {
        value9 = 0;
    }
    pmovie->pObjectInterface = value9;
    Scaleform_GFx_MovieImpl_SetKeyboardListener(pmovie, &self.m38);
    self.pInvokeAliases = 0;
    pmovie->Flags &= -0x20800001;
    (*(decltype(pmovie->Flags)*)((char*)pmovie + 0x2f80)) |= 0x10400000;
    self.MainLoaderInfoEventsState = 0;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ctor

// @f4 0x142061100  Scaleform/gfx/as3/as3_object.cpp:474
namespace ns_Scaleform_GFx_AS3_Multiname_ctor_Instances {
extern "C" void Scaleform_GFx_AS3_Multiname_SetRTNameUnsafe(void* self, void* arg);

struct Multiname {
    uint32_t Kind;
    uint32_t unk04;
    void* Obj;
    uint32_t Name_Flags;
    uint32_t unk14;
    void* Name_Bonus;
};

struct Namespace {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

extern "C" Multiname* Scaleform_GFx_AS3_Multiname_ctor_Instances(Multiname* self, Namespace* ns, void* name)
{
    self->Kind = 0;
    self->Obj = ns;
    if (ns != nullptr) {
        uint32_t f = ns->RefCount;
        f = (f + 1) & 0x8FBFFFFF;
        ns->RefCount = f;
    }
    self->Name_Flags = 0;
    self->Name_Bonus = nullptr;
    Scaleform_GFx_AS3_Multiname_SetRTNameUnsafe(self, name);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_ctor_Instances

// @f4 0x1420615e0  Scaleform/gfx/as3/as3_object.cpp:559
namespace ns_Scaleform_GFx_AS3_Multiname_ctor_AS3_All {
struct Scaleform_GFx_AS3_Multiname {
    uint32_t Kind;
    uint8_t unknown4[4];
    uint64_t Obj;
    uint32_t Name_Flags;
    uint8_t unknown14[4];
    uint64_t Name_Bonus;
    uint64_t field20;
    uint64_t Name_value_2;
};

struct Multiname {
    uint32_t Kind;
    uint8_t unknown4[4];
    uint64_t Obj;
    uint32_t Name_Flags;
    uint8_t unknown14[4];
    uint64_t Name_Bonus;
    uint64_t field20;
    uint64_t Name_value_2;
};

uint64_t Scaleform_GFx_AS3_Multiname_ctor_AS3_All(Multiname* typed1, const Scaleform_GFx_AS3_Multiname* other)
{
    const uint32_t value1 = other->Kind;
    typed1->Kind = value1;
    const uint64_t value41 = other->Obj;
    typed1->Obj = value41;
    if (!(value41 == 0)) {
        const uint32_t value171 = *reinterpret_cast<const uint32_t*>(value41 + 0x20);
        *reinterpret_cast<uint32_t*>(value41 + 0x20) = ((value171 + 1) & 0x8fbfffffu);
    }
    const uint32_t value321 = other->Name_Flags;
    typed1->Name_Flags = value321;
    const uint64_t value381 = other->Name_Bonus;
    typed1->Name_Bonus = value381;
    const uint64_t value461 = other->field20;
    typed1->field20 = value461;
    const uint64_t value541 = other->Name_value_2;
    typed1->Name_value_2 = value541;
    const uint32_t value621 = other->Name_Flags;
    if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value621 >> 9)) & 1) == 0)) {
            const uint64_t value871 = other->Name_Bonus;
            *reinterpret_cast<uint32_t*>(value871) = (*reinterpret_cast<const uint32_t*>(value871) + 1);
        } else {
            if (!((value621 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value621 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1141 = other->Name_value_2;
                            if (!(value1141 == 0)) {
                                const uint32_t value1231 = *reinterpret_cast<const uint32_t*>(value1141 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1141 + 0x20) = ((value1231 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1421 = other->field20;
                        if (!(value1421 == 0)) {
                            const uint32_t value1511 = *reinterpret_cast<const uint32_t*>(value1421 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1421 + 0x20) = ((value1511 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1701 = other->field20;
                *reinterpret_cast<uint32_t*>(value1701 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1701 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_ctor_AS3_All

// @f4 0x142061b30
namespace ns_Scaleform_Render_TreeNode_NodeData_ctor_AS3_All {
// src: reasoned name for the independently copied scalar configuration.
struct CopyConfiguration {
    uint32_t mode;
    uint32_t flags;
    uint32_t category;
    uint32_t priority;
    uint32_t index;
    uint32_t count;
    uint32_t limit;
    uint32_t mask;
    uint32_t state;
    uint32_t options;
    uint32_t group;
    uint32_t version;
};

// src: reasoned name for the separately constructed sixteen-byte member.
struct StateBag {
    void* pInterface;
    uint64_t pData;
};

// src: reasoned name for a tagged three-component value.
struct Scaleform_Render_Rect_float {
    Scaleform_Render_Rect_float& operator=(const Scaleform_Render_Rect_float& other)
    {
        uint32_t valueTag = other.tag;
        float valueZ = other.z;
        float valueY = other.y;
        float valueX = other.x;
        tag = valueTag;
        x = valueX;
        y = valueY;
        z = valueZ;
        return *this;
    }

    uint32_t tag;
    float x;
    float y;
    float z;
};

// src: reasoned name for the object whose members are copied here.
struct NodeData {
    void* vtable;
    uint16_t Type;
    uint16_t Flags;
    __declspec(align(16)) CopyConfiguration configuration;
    StateBag States;
    void* owner;
    void* context;
    void* source;
    void* target;
    Scaleform_Render_Rect_float AproxLocalBounds;
    Scaleform_Render_Rect_float AproxParentBounds;
};

extern "C" unsigned char Scaleform_Render_ContextImpl_EntryData_vftable;
extern "C" unsigned char Scaleform_Render_TreeNode_NodeData_vftable;
extern void Scaleform_Render_StateBag_ctor(StateBag* destination, const StateBag* source);

// src: reasoned name for construction from an existing object's members.
NodeData* Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(NodeData* destination, const NodeData* source)
{
    destination->vtable = &Scaleform_Render_ContextImpl_EntryData_vftable;
    destination->Type = source->Type;
    destination->Flags = source->Flags;
    destination->vtable = &Scaleform_Render_TreeNode_NodeData_vftable;
    destination->configuration = source->configuration;
    Scaleform_Render_StateBag_ctor(&destination->States, &source->States);
    destination->owner = source->owner;
    destination->context = source->context;
    destination->source = source->source;
    destination->target = source->target;
    destination->AproxLocalBounds = source->AproxLocalBounds;
    destination->AproxParentBounds = source->AproxParentBounds;
    return destination;
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_ctor_AS3_All

// @f4 0x142061c50  Scaleform/render/Render_TreeNode.h:68
extern uint8_t Scaleform_Render_TreeNode_NodeData_vftable[];
void memset_2(uint64_t, uint64_t, uint64_t);
void Scaleform_Render_Cxform_ctor(uint64_t);

uint64_t * Scaleform_Render_TreeNode_NodeData_ctor_EntryData(uint64_t *self,uint16_t type)

{
  *(uint16_t *)(self + 1) = type;
  *(uint16_t *)((int64_t)self + 10) = 1;
  *self = (uint64_t)Scaleform_Render_TreeNode_NodeData_vftable;
  memset_2((uint64_t)(self + 2),(uint64_t)(0),(uint64_t)(0x30));
  *(uint32_t *)(self + 2) = 0x3f800000;
  *(uint32_t *)((int64_t)self + 0x24) = 0x3f800000;
  *(uint32_t *)(self + 7) = 0x3f800000;
  self[8] = 0;
  self[9] = 0;
  Scaleform_Render_Cxform_ctor((uint64_t)(self + 10));
  self[0xe] = 0;
  self[0xf] = 0;
  self[0x10] = 0;
  self[0x11] = 0;
  return self;
}

// @f4 0x142061cd0
namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_AS3_All {
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(void* self, void* src);
extern "C" void* Scaleform_Render_TreeShape_NodeData_vftable;

struct NodeData {
    void* vtable;
    uint8_t unk08[0x88];
    void* pMeshProvider;
    uint32_t MorphRatio;
};

extern "C" NodeData* Scaleform_Render_TreeShape_NodeData_ctor_AS3_All(NodeData* self, NodeData* src)
{
    Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(self, src);
    self->vtable = &Scaleform_Render_TreeShape_NodeData_vftable;
    void* p = src->pMeshProvider;
    if (p != nullptr) {
        reinterpret_cast<Scaleform::Render::MeshProvider*>(static_cast<uint8_t*>(p) + 0x10)->AddRef();
    }
    self->pMeshProvider = src->pMeshProvider;
    self->MorphRatio = src->MorphRatio;
    return self;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_AS3_All

// @f4 0x142061d30  Scaleform/render/Render_TreeShape.h:43
namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_AS3_All_2 {
struct NodeData;

struct NodeData
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 pMeshProvider;
	unsigned int MorphRatio;
};

extern char Scaleform_Render_TreeShape_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(NodeData*, unsigned int);

NodeData* Scaleform_Render_TreeShape_NodeData_ctor_AS3_All_2(NodeData* apThis)
{
	Scaleform_Render_TreeNode_NodeData_ctor_EntryData(apThis, Scaleform::Render::ContextImpl::EntryData::ET_Shape);
	apThis->p0 = Scaleform_Render_TreeShape_NodeData_vftable;
	apThis->pMeshProvider = 0;
	apThis->MorphRatio = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_AS3_All_2

// @f4 0x142061e40  Scaleform/gfx/as3/as3_object.cpp:1361
namespace ns_Scaleform_GFx_AS3_Object_ctor_VM {
struct VM;
struct Object;

struct VM
{
	char pad00[0x18];
	unsigned __int64 GC;
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned int RefCount;
	char pad24[0x4];
	unsigned __int64 pTraits;
	unsigned __int64 DynAttrs;
	unsigned __int64 pUserDataHolder;
};

extern char Scaleform_GFx_AS3_Object_vftable[];

Object* Scaleform_GFx_AS3_Object_ctor_VM(Object* apThis, VM* vm)
{
	unsigned __int64 u182 = vm->GC;
	apThis->RefCount = 1;
	apThis->u8 = u182;
	apThis->p0 = Scaleform_GFx_AS3_Object_vftable;
	apThis->pTraits = 0;
	apThis->DynAttrs = 0;
	apThis->pUserDataHolder = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_ctor_VM

// @f4 0x142061e70  Scaleform/gfx/as3/as3_object.cpp:1351
extern uint8_t Scaleform_GFx_AS3_Object_vftable[];

uint64_t * Scaleform_GFx_AS3_Object_ctor_Traits(uint64_t *self,int64_t t)

{
  uint64_t value1;

  value1 = *(uint64_t *)(*(int64_t *)(t + 0x80) + 0x18);
  *(uint32_t *)(self + 4) = 1;
  *self = (uint64_t)Scaleform_GFx_AS3_Object_vftable;
  self[1] = value1;
  self[5] = t;
  *(uint32_t *)(t + 0x20) = *(int *)(t + 0x20) + 1U & 0x8fbfffff;
  self[6] = 0;
  self[7] = 0;
  return self;
}

// @f4 0x142061eb0  Scaleform/gfx/gfx_player.h:685
namespace ns_Scaleform_GFx_Value_ObjectInterface_ctor {
struct ObjectInterface {
    void* m_vt;
    void* pMovieRoot;
};

extern "C" char Scaleform_GFx_Value_ObjectInterface_vftable;
ObjectInterface* Scaleform_GFx_Value_ObjectInterface_ctor(ObjectInterface* self, void* pmovieRoot) { self->pMovieRoot = pmovieRoot; self->m_vt = &Scaleform_GFx_Value_ObjectInterface_vftable; return self; }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_ctor

// @f4 0x142061ed0
uint64_t Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(uint64_t, uint64_t);

layout::SlotContainerType_Pair* Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_AS3_All(layout::SlotContainerType_Pair* self, layout::SlotContainerType_Pair* arg2)
{
    layout::ASStringNode* value61 = arg2->Key.pObject;
    if (!(value61 == 0)) {
        value61->RefCount = (value61->RefCount + 1);
    }
    layout::ASStringNode* value201 = arg2->Key.pObject;
    self->Key.pObject = value201;
    const uint64_t value351 = arg2->Prev;
    self->Prev = value351;
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All((reinterpret_cast<uint64_t>(&self->Value)), (reinterpret_cast<uint64_t>(&arg2->Value)));
    return self;
}

// @f4 0x142061f10  Scaleform/gfx/as3/as3_slot.h:352
namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_SlotInfo {

struct Pair
{
    ASStringNode* Key;
    uint64_t Prev;
};

void Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(Pair* next);

Pair* Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_SlotInfo(Pair* container, void* _1, ASStringNode* const* _2)
{
    ASStringNode* counted = *_2;
    if (counted != NULL)
        ++counted->RefCount;

    Pair* next = container + 1;
    next[-1].Key = *_2;
    next[-1].Prev = -1;
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(next);
    return container;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_SlotInfo

// @f4 0x142061f50
uint64_t Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(uint64_t, uint64_t);

layout::Slots_Pair* Scaleform_GFx_AS3_Slots_Pair_ctor_AS3_All(layout::Slots_Pair* self, layout::Slots_Pair* arg2)
{
    layout::ASStringNode* value61 = arg2->Key.pObject;
    if (!(value61 == 0)) {
        value61->RefCount = (value61->RefCount + 1);
    }
    layout::ASStringNode* value201 = arg2->Key.pObject;
    self->Key.pObject = value201;
    const uint64_t value351 = arg2->Prev;
    self->Prev = value351;
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All((reinterpret_cast<uint64_t>(&self->Value)), (reinterpret_cast<uint64_t>(&arg2->Value)));
    return self;
}

// @f4 0x142061f90  Scaleform/gfx/as3/as3_traits.h:252
namespace ns_Scaleform_GFx_AS3_Slots_Pair_ctor_SlotInfo {
extern "C" void Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(void* self);

struct Pair {
    void* Key;
    void* Prev;
    void* ptr10;
    uint64_t Value_pNs;
};

extern "C" Pair* Scaleform_GFx_AS3_Slots_Pair_ctor_SlotInfo(Pair* self, void* _1, layout::Ptr_ASStringNode* _2)
{
    layout::ASStringNode* p = _2->pObject;
    if (p != nullptr) {
        ++p->RefCount;
    }
    void* q = _2->pObject;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(rcx - 0x10) = q;
    *reinterpret_cast<uint64_t*>(rcx - 8) = 0xFFFFFFFFFFFFFFFFULL;
    Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(rcx);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_Pair_ctor_SlotInfo

// @f4 0x142062010  Scaleform/gfx/as3/as3_object.h:293
namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Value_SlotInfo {
struct PropRef {
    uint64_t field0;
    uint64_t SlotIndex;
    uint32_t This_Flags;
    uint8_t unknown14[4];
    uint64_t This_Bonus;
    uint64_t field20;
    uint64_t This_value_2;
};

struct Value {
    uint32_t Flags;
    uint8_t unknown4[4];
    uint64_t Bonus;
    uint64_t field10;
    uint64_t value_2;
};

uint64_t Scaleform_GFx_AS3_PropRef_ctor_Value(PropRef* typed1, const Value* _this, uint64_t si, uint64_t index)
{
    typed1->field0 = si;
    typed1->SlotIndex = index;
    const uint32_t value71 = _this->Flags;
    typed1->This_Flags = value71;
    const uint64_t value121 = _this->Bonus;
    typed1->This_Bonus = value121;
    const uint64_t value231 = _this->field10;
    typed1->field20 = value231;
    const uint64_t value311 = _this->value_2;
    typed1->This_value_2 = value311;
    const uint32_t value391 = _this->Flags;
    if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value391 >> 9)) & 1) == 0)) {
            const uint64_t value591 = _this->Bonus;
            *reinterpret_cast<uint32_t*>(value591) = (*reinterpret_cast<const uint32_t*>(value591) + 1);
        } else {
            if (!((value391 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value391 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value861 = _this->value_2;
                            if (!(value861 == 0)) {
                                const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(value861 + 0x20);
                                *reinterpret_cast<uint32_t*>(value861 + 0x20) = ((value1011 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value921 = _this->field10;
                        if (!(value921 == 0)) {
                            const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(value921 + 0x20);
                            *reinterpret_cast<uint32_t*>(value921 + 0x20) = ((value1011 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1181 = _this->field10;
                *reinterpret_cast<uint32_t*>(value1181 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1181 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Value_SlotInfo

// @f4 0x1420620a0  Scaleform/gfx/as3/as3_object.h:298
// src: reasoned 0x1420620a0
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct Object
{
    uint8_t pad[0x20];
    volatile uint32_t RefCount;   // 0x20
};
}
}
}
struct PropRef
{
    volatile uint64_t flags;   // 0x00
    uint64_t pad8;             // 0x08
    volatile uint32_t This_Flags;    // 0x10
    uint32_t pad14;            // 0x14
    volatile uint64_t This_Bonus; // 0x18
    Scaleform::GFx::AS3::Object* volatile obj;      // 0x20
    PropRef(Scaleform::GFx::AS3::Object* o, uint64_t f);
};

PropRef::PropRef(Scaleform::GFx::AS3::Object* o, uint64_t f)
{
    this->flags = f | 1;
    this->This_Flags = 0xc;
    this->This_Bonus = 0;
    this->obj = o;
    if (o)
    {
        uint32_t r = o->RefCount;
        ++r;
        r &= 0x8fbfffff;
        o->RefCount = r;
    }
}

// @f4 0x1420620d0  Scaleform/gfx/as3/as3_object.h:287
namespace ns_Scaleform_GFx_AS3_PropRef_ctor_SlotInfo_uint64 {
// The reference-counted payload whose flags word is at +0x20.  src: reasoned name
struct Object {
    char pad00[0x20];
    uint32_t RefCount;   // +0x20
};

// The object initialised here.  src: reasoned name
struct PropRef {
    void* pSI;      // +0x00
    void* SlotIndex;     // +0x08
    uint32_t This_Flags;    // +0x10
    char pad14[0x04];
    void* This_Bonus;    // +0x18
    Object* This_value_VNumber; // +0x20
};

// Initialises the holder and takes the payload reference.  src: reasoned name
PropRef* Scaleform_GFx_AS3_PropRef_ctor_Object_SlotInfo(PropRef* self, Object* _this, void* si, void* index)
{
    self->pSI = si;
    self->SlotIndex = index;
    self->This_Flags = 0xc;
    self->This_Bonus = NULL;
    self->This_value_VNumber = _this;

    if (self->This_value_VNumber != NULL) {
        Object* p = self->This_value_VNumber;
        p->RefCount = (p->RefCount + 1) & 0x8fbfffff;
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_ctor_SlotInfo_uint64

// @f4 0x142062100  Scaleform/gfx/as3/as3_object.h:281
// src: PDB 1.10.155 name Scaleform::GFx::AS3::PropRef::PropRef; description (ours): initializes the selected object fields to their observed default values.
uint8_t* Scaleform_GFx_AS3_PropRef_ctor(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    return fields;
}

// @f4 0x142062120  Scaleform/gfx/as3/as3_instance.cpp:133
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All {
struct Prototype;
struct VM;
struct Type2_1d8;
class Traits;

struct Member88_Object
{
	char pObject[0x8];
};

struct Prototype
{
	char* p0;
	char pad08[0x80];
	Member88_Object pConstructor;
};

struct VM
{
	char pad00[0x1d8];
	Type2_1d8* TraitsObject;
};

struct Type2_1d8
{
	char pad00[0xc8];
	Traits* pc8;
};

class Traits
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void InitOnDemand();
	char pad08[0x80];
	unsigned __int64 pConstructor;
};

extern char Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(Prototype*, VM*, const Scaleform::GFx::AS3::ClassInfo&);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, unsigned __int64);

Prototype* Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All(Prototype* apThis, VM* vm, const Scaleform::GFx::AS3::ClassInfo& ci)
{
	Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apThis, vm, ci);
	apThis->p0 = Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
	Traits* pc82 = vm->TraitsObject->pc8;
	if (!pc82->pConstructor)
	{
	pc82->InitOnDemand();
	}
	Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apThis->pConstructor, pc82->pConstructor);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All

// @f4 0x142062190  Scaleform/gfx/as3/as3_instance.cpp:138
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Class {
struct Scaleform_GFx_AS3_InstanceTraits_Prototype;

struct Member88_Object
{
	char pObject[0x8];
};

struct Scaleform_GFx_AS3_InstanceTraits_Prototype
{
	char* p0;
	char pad08[0x80];
	Member88_Object pConstructor;
};

extern char Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, unsigned __int64);

Scaleform_GFx_AS3_InstanceTraits_Prototype* Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Class(Scaleform_GFx_AS3_InstanceTraits_Prototype* apThis, void*, void*, unsigned __int64 c)
{
	Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
	apThis->p0 = Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
	Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apThis->pConstructor, c);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Class

// @f4 0x1420621d0  Scaleform/gfx/as3/as3_instance.cpp:285
namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor {
struct RenderContext;
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct VM;
}
}
}
struct Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Namespace
{
    RenderContext* pV;
};


struct ResourceReference
{
    ASStringNode* pNode;

    ResourceReference(const ResourceReference& source) : pNode(source.pNode)
    {
        ++pNode->RefCount;
    }
};

struct Traits
{
    const void* dispatch;
    uint8_t baseState[0xc0];
};

struct RTraits : Traits
{
    RenderContext* Ns;
    ResourceReference Name;

    RTraits* Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(Scaleform::GFx::AS3::VM* owner, const ResourceReference& resource,
        Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Namespace renderContext, Traits* parent, bool enabled, bool deferred);
};

extern const char Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable;
void Scaleform_GFx_AS3_Traits_ctor(Traits*, Scaleform::GFx::AS3::VM*, Traits*, bool, bool);

RTraits* RTraits::Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(Scaleform::GFx::AS3::VM* vm, const ResourceReference& n,
    Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Namespace ns, Traits* pt, bool isDynamic, bool isFinal)
{
    Scaleform_GFx_AS3_Traits_ctor(this, vm, pt, isDynamic, isFinal);
    Ns = ns.pV;
    dispatch = &Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable;
    Name.ResourceReference::ResourceReference(n);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor

// @f4 0x142062230  Scaleform/gfx/as3/as3_vmread.cpp:85
namespace ns_Scaleform_GFx_AS3_ReadArgs_ctor {
// src: PC_PDB_2019 0x142062230 (function name, class names)
// src: PDB 1.10.155 (class, struct, union, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class)
    class MemoryHeap
    {
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, member pHeap)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        explicit ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

        MemoryHeap* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, the constructor from a heap, Resize, GetDataPtr)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        explicit ArrayBase(MemoryHeap* heap) : Data(heap) {}

        void Resize(unsigned __int64 newSize);
        T* GetDataPtr() const { return Data.Data; }

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    public:
        explicit ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >(heap) {}
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the default constructor; the rest is a gap)
            class Value
            {
            public:
                Value() : Flags(0), Bonus() {}

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    void* pWeakProxy;
                };

                unsigned long Flags;
                Extra Bonus;
                unsigned char unknown010[0x10];
            };

            typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

            // src: PDB 1.10.155 (class, members pCurrent and pStack, TopN, ReleaseN)
            class VSBase
            {
            public:
                Value& TopN(unsigned short n) const { return *(pCurrent - n); }
                void ReleaseN(unsigned __int64 n) { pCurrent -= n; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members pHeap and OpStack, GetMemoryHeap); the members between are gaps
            class VM
            {
            public:
                MemoryHeap* GetMemoryHeap() const { return pHeap; }

                unsigned char unknown000[0x30];
                MemoryHeap* pHeap;
                unsigned char unknown038[8];
                ValueStack OpStack;
                unsigned char unknown060[0x270];
            };

            // src: PDB 1.10.155 (class, members VMRef and OpStack, the constructor, GetOpStack)
            class StackReader
            {
            public:
                StackReader(VM& vm)
                    : VMRef(vm)
                    , OpStack(vm.OpStack)
                {
                }

            protected:
                ValueStack& GetOpStack() const { return OpStack; }

            private:
                VM& VMRef;
                ValueStack& OpStack;
            };

            // src: PDB 1.10.155 (struct, base, members ArgNum, FixedArr and CallArgs, the constructor)
            struct ReadArgs : public StackReader
            {
                ReadArgs(VM& vm, unsigned long arg_count);

            private:
                enum { eFixedArrSize = 8 };

                const unsigned ArgNum;
                Value FixedArr[eFixedArrSize];
                ValueArrayDH CallArgs;
            };

            // The call arguments are taken off the operand stack: up to eight stay in the fixed array, more go to the
            // heap array; the stack drops them
            // src: PC_PDB_2019 0x142062230 (function name)
            // written after the Scaleform GFx 4.3 source
            ReadArgs::ReadArgs(VM& vm, unsigned long arg_count)
                : StackReader(vm)
                , ArgNum(arg_count)
                , CallArgs(vm.GetMemoryHeap())
            {
                if (arg_count)
                {
                    ValueStack& stackRef = GetOpStack();

                    if (arg_count <= eFixedArrSize)
                    {
                        memcpy(FixedArr, &stackRef.TopN(static_cast<unsigned short>(arg_count - 1)), arg_count * sizeof(Value));
                    }
                    else
                    {
                        CallArgs.Resize(arg_count);
                        memcpy(CallArgs.GetDataPtr(), &stackRef.TopN(static_cast<unsigned short>(arg_count - 1)), arg_count * sizeof(Value));
                    }

                    stackRef.ReleaseN(arg_count);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgs_ctor

// @f4 0x142062590  Scaleform/gfx/as3/as3_vmread.h:231
namespace ns_Scaleform_GFx_AS3_ReadArgsMn_ctor {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct VMFile;
}
}
}
struct Scaleform_GFx_AS3_ReadArgsMn;

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct VMFile
{
	char pad00[0x28];
	unsigned __int64 VMRef;
};
}
}
}

struct Member138_Object
{
	char data[0x8];
};

struct Scaleform_GFx_AS3_ReadArgsMn
{
	char pad00[0x138];
	Member138_Object k138;
};

void Scaleform_GFx_AS3_ReadArgs_ctor(Scaleform_GFx_AS3_ReadArgsMn*, unsigned __int64);
void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void*, Scaleform::GFx::AS3::VMFile*, unsigned __int64);
void Scaleform_GFx_AS3_StackReader_Read(Scaleform_GFx_AS3_ReadArgsMn*, void*);

Scaleform_GFx_AS3_ReadArgsMn* Scaleform_GFx_AS3_ReadArgsMn_ctor(Scaleform_GFx_AS3_ReadArgsMn* apThis, Scaleform::GFx::AS3::VMFile* file, void*, unsigned __int64 mn)
{
	Scaleform_GFx_AS3_ReadArgs_ctor(apThis, file->VMRef);
	Scaleform_GFx_AS3_Multiname_ctor_VMFile(&apThis->k138, file, mn);
	Scaleform_GFx_AS3_StackReader_Read(apThis, &apThis->k138);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMn_ctor

// @f4 0x1420625f0  Scaleform/gfx/as3/as3_tracer.h:829
uint64_t Scaleform_GFx_AS3_TR_ReadArgs_ctor(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Multiname_ctor_VMFile(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_TR_StackReader_Read(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_TR_ReadArgsMn_ctor(uint64_t self, uint64_t file, uint64_t s, uint64_t arg_count, uint64_t mn_index)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(file + 0x28);
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(self, value1);
    *reinterpret_cast<uint64_t*>(self + 0x140) = file;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(file + 0x98);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0xb0);
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(self + 0x148, file, ((static_cast<uint64_t>(static_cast<uint32_t>(mn_index)) << 4) + value5));
    const uint64_t callResult3 = Scaleform_GFx_AS3_TR_StackReader_Read(self, self + 0x148);
    *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) + static_cast<uint32_t>(callResult3));
    return self;
}

// @f4 0x142062660  Scaleform/gfx/as3/as3_vmread.h:249
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_ctor {
struct VMFile;
struct ReadArgsMnObject;
struct ValueStack;
struct Value;
struct Object5;

struct VMFile
{
    uint8_t pad0[0x28];
    void* VMRef;
};

struct ReadArgsMnObject
{
    uint8_t pad0[0x8];
    ValueStack* OpStack;
    uint8_t pad10[0x128];
    unsigned char m138;
    uint8_t pad139[0x2f];
    unsigned char ArgObject[0x20];
};

struct ValueStack
{
    Value* pCurrent;
};

struct Value
{
    int Flags;
    uint8_t pad4[0x4];
    void* Bonus;
    void* m10;
    void* value_2;
};

struct Object5
{
    int m0;
    uint8_t pad4[0x4];
    void* Bonus;
    void* m10;
    void* value_2;
};

extern "C" void Scaleform_GFx_AS3_ReadArgs_ctor(void*, void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_StackReader_Read(void*, void*);
extern "C" void Scaleform_GFx_AS3_StackReader_CheckObject(void*, Object5*, void*);

void* Scaleform_GFx_AS3_ReadArgsMnObject_ctor(ReadArgsMnObject* apArg1, VMFile* file, void* arg_count, void* mn)
{
    Scaleform_GFx_AS3_ReadArgs_ctor(apArg1, file->VMRef, arg_count, mn);
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(&apArg1->m138, file, mn);
    Scaleform_GFx_AS3_StackReader_Read(apArg1, &apArg1->m138);
    Object5* sub = (Object5*)apArg1->ArgObject;
    ValueStack* value3 = apArg1->OpStack;
    sub->m0 = value3->pCurrent->Flags;
    sub->Bonus = value3->pCurrent->Bonus;
    Value* value4 = value3->pCurrent;
    sub->m10 = value4->m10;
    sub->value_2 = value4->value_2;
    (*(__int64*)&value3->pCurrent) += -0x20;
    Scaleform_GFx_AS3_StackReader_CheckObject(apArg1, sub, value3);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_ctor

// @f4 0x142062700  Scaleform/gfx/as3/as3_tracer.h:847
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMnObject_ctor {
struct Scaleform_GFx_AS3_VMAbcFile;
struct Object;
struct Type2_98;
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {
struct State;
}
}
}
}

struct Scaleform_GFx_AS3_VMAbcFile
{
	char pad00[0x28];
	unsigned __int64 VMRef;
	char pad30[0x68];
	Type2_98* File;
};

struct Member148_Object
{
	char data[0x30];
};

struct Member178_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int Num;
	char pad14[0x12c];
	Scaleform_GFx_AS3_VMAbcFile* File;
	Member148_Object ArgMN;
	Member178_Object k178;
};

struct Type2_98
{
	char pad00[0xb0];
	unsigned __int64 ub0;
};

struct Member38_Arg2
{
	char data[0x8];
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {
struct State
{
	char pad00[0x38];
	Member38_Arg2 k38;
};
}
}
}
}

void Scaleform_GFx_AS3_TR_ReadArgs_ctor(Object*, unsigned __int64);
void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void*, Scaleform_GFx_AS3_VMAbcFile*, unsigned __int64);
unsigned int Scaleform_GFx_AS3_TR_StackReader_Read(Object*, void*);
void Scaleform_ArrayBase_Pop_AS3(void*, void*);

Object* Scaleform_GFx_AS3_TR_ReadArgsMnObject_ctor(Object* apThis, Scaleform_GFx_AS3_VMAbcFile* file, Scaleform::GFx::AS3::TR::State* s, void*, unsigned long mn_index)
{
	Scaleform_GFx_AS3_TR_ReadArgs_ctor(apThis, file->VMRef);
	apThis->File = file;
	Scaleform_GFx_AS3_Multiname_ctor_VMFile(&apThis->ArgMN, file, ((unsigned __int64)((unsigned int)mn_index) << 4) + file->File->ub0);
	unsigned int k1482 = Scaleform_GFx_AS3_TR_StackReader_Read(apThis, &apThis->ArgMN);
	apThis->Num = apThis->Num + (unsigned int)k1482;
	Scaleform_ArrayBase_Pop_AS3(&s->k38, &apThis->k178);
	++apThis->Num;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMnObject_ctor

// @f4 0x142062790  Scaleform/gfx/as3/as3_vmread.h:267
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObjectRef_ctor {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct VMFile;
}
}
}
struct Scaleform_GFx_AS3_ReadArgsMnObjectRef;
struct Type2_8;

namespace Scaleform {
namespace GFx {
namespace AS3 {
struct VMFile
{
	char pad00[0x28];
	unsigned __int64 VMRef;
};
}
}
}

struct Member138_Object
{
	char data[0x30];
};

struct Scaleform_GFx_AS3_ReadArgsMnObjectRef
{
	char pad00[0x8];
	Type2_8* OpStack;
	char pad10[0x128];
	Member138_Object ArgMN;
	unsigned __int64 ArgObject;
};

struct Type2_8
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_ReadArgs_ctor(Scaleform_GFx_AS3_ReadArgsMnObjectRef*, unsigned __int64);
void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void*, Scaleform::GFx::AS3::VMFile*, unsigned __int64);
void Scaleform_GFx_AS3_StackReader_Read(Scaleform_GFx_AS3_ReadArgsMnObjectRef*, void*);
void Scaleform_GFx_AS3_StackReader_CheckObject(Scaleform_GFx_AS3_ReadArgsMnObjectRef*, unsigned __int64);

Scaleform_GFx_AS3_ReadArgsMnObjectRef* Scaleform_GFx_AS3_ReadArgsMnObjectRef_ctor(Scaleform_GFx_AS3_ReadArgsMnObjectRef* apThis, Scaleform::GFx::AS3::VMFile* file, void*, unsigned __int64 mn)
{
	Scaleform_GFx_AS3_ReadArgs_ctor(apThis, file->VMRef);
	Scaleform_GFx_AS3_Multiname_ctor_VMFile(&apThis->ArgMN, file, mn);
	Scaleform_GFx_AS3_StackReader_Read(apThis, &apThis->ArgMN);
	unsigned __int64 v0 = apThis->OpStack->u0;
	apThis->ArgObject = v0;
	Scaleform_GFx_AS3_StackReader_CheckObject(apThis, v0);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMnObjectRef_ctor

// @f4 0x142062810  Scaleform/gfx/as3/as3_vmread.h:181
namespace ns_Scaleform_GFx_AS3_ReadArgsObject_ctor {
struct ValueStack;

struct ValueData
{
    uint64_t lo;
    uint64_t hi;
};

struct Value
{
    uint32_t Flags;
    void* Bonus;
    ValueData value;

    void PickTop(ValueStack& stack);
};

struct ValueStack
{
    Value* pCurrent;
};

inline void Value::PickTop(ValueStack& stack)
{
    Flags = stack.pCurrent->Flags;
    Bonus = stack.pCurrent->Bonus;
    value = stack.pCurrent->value;
    --stack.pCurrent;
}

struct VM;

struct ExtraArgs
{
    Value* data;
    uint64_t size;
    uint64_t capacity;
    void* heap;
};

// Reads the call arguments off the operand stack, then pops the receiver into `self`.
struct ReadArgsObject
{
    VM* VMRef;
    ValueStack* OpStack;
    uint32_t ArgNum;
    Value FixedArr[8];
    ExtraArgs CallArgs;
    Value ArgObject;

    ReadArgsObject* Scaleform_GFx_AS3_ReadArgsObject_ctor(VM* machine, unsigned long count);
    ReadArgsObject* Scaleform_GFx_AS3_ReadArgs_ctor(VM* machine, uint32_t count);
    void Scaleform_GFx_AS3_StackReader_CheckObject(const Value& object);
};

ReadArgsObject* ReadArgsObject::Scaleform_GFx_AS3_ReadArgsObject_ctor(VM* vm, unsigned long arg_count)
{
    Scaleform_GFx_AS3_ReadArgs_ctor(vm, arg_count);
    ArgObject.PickTop(*OpStack);
    Scaleform_GFx_AS3_StackReader_CheckObject(ArgObject);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObject_ctor

// @f4 0x142062870  Scaleform/gfx/as3/as3_tracer.h:793
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObject_ctor {
extern "C" void Scaleform_GFx_AS3_TR_ReadArgs_ctor(void* self);
extern "C" void Scaleform_ArrayBase_Pop_AS3(void* a, void* b);

struct ReadArgsObject {
    uint8_t unk00[0x10];
    uint32_t Num;
    uint8_t unk14[0x12C];
};

extern "C" ReadArgsObject* Scaleform_GFx_AS3_TR_ReadArgsObject_ctor(ReadArgsObject* self, void* vm, uint8_t* s)
{
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(self);
    Scaleform_ArrayBase_Pop_AS3(s + 0x38, reinterpret_cast<uint8_t*>(self) + 0x140);
    self->Num++;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObject_ctor

// @f4 0x1420628b0  Scaleform/gfx/as3/as3_vmread.h:199
namespace ns_Scaleform_GFx_AS3_ReadArgsObjectRef_ctor {
struct ReadArgsObjectRef;
struct ValueStack;

struct ReadArgsObjectRef
{
	char pad00[0x8];
	ValueStack* OpStack;
	char pad10[0x128];
	unsigned __int64 ArgObject;
};

struct ValueStack
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_ReadArgs_ctor(ReadArgsObjectRef*, Scaleform::GFx::AS3::VM&, unsigned long);
void Scaleform_GFx_AS3_StackReader_CheckObject(ReadArgsObjectRef*, unsigned __int64);

ReadArgsObjectRef* Scaleform_GFx_AS3_ReadArgsObjectRef_ctor(ReadArgsObjectRef* apThis, Scaleform::GFx::AS3::VM& vm, unsigned long arg_count)
{
	Scaleform_GFx_AS3_ReadArgs_ctor(apThis, vm, arg_count);
	unsigned __int64 v0 = apThis->OpStack->u0;
	apThis->ArgObject = v0;
	Scaleform_GFx_AS3_StackReader_CheckObject(apThis, v0);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObjectRef_ctor

// @f4 0x1420628e0  Scaleform/gfx/as3/as3_vmread.h:217
namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

struct AS3Value
{
    unsigned int Flags;
    unsigned char pad04[4];
    unsigned long long data[3];
};

class ReadArgs
{
public:
    void* stack;
    unsigned char pad08[0x130];
};

class ReadArgsObjectValue : public ReadArgs
{
public:
    ReadArgsObjectValue(VM& vm, unsigned long arg_count);
    unsigned char pad138[0x20];
    AS3Value value;
};

} } }

extern "C" void Scaleform_GFx_AS3_ReadArgs_ctor(void* obj, void* vm, unsigned long arg_count);
extern "C" void Scaleform_GFx_AS3_StackReader_CheckObject(void* obj, const void* value);

// src: PC_PDB_2019 0x1420628e0
Scaleform::GFx::AS3::ReadArgsObjectValue::ReadArgsObjectValue(Scaleform::GFx::AS3::VM& vm, unsigned long arg_count)
{
    Scaleform_GFx_AS3_ReadArgs_ctor(this, &vm, arg_count);

    unsigned char** stack = (unsigned char**)((unsigned char*)this + 8);
    unsigned char* stackPtr = *stack;
    Scaleform::GFx::AS3::AS3Value* target = (Scaleform::GFx::AS3::AS3Value*)((unsigned char*)this + 0x138);

    Scaleform::GFx::AS3::AS3Value* first = *(Scaleform::GFx::AS3::AS3Value**)stackPtr;
    target->Flags = first->Flags;
    target->data[0] = (*(Scaleform::GFx::AS3::AS3Value**)stackPtr)->data[0];
    Scaleform::GFx::AS3::AS3Value* firstAlt = *(Scaleform::GFx::AS3::AS3Value**)stackPtr;
    target->data[1] = firstAlt->data[1];
    target->data[2] = firstAlt->data[2];
    *(unsigned long long*)stackPtr -= 0x20;

    Scaleform_GFx_AS3_StackReader_CheckObject(this, target);

    unsigned char* stackPtr2 = *(unsigned char**)((unsigned char*)this + 8);
    Scaleform::GFx::AS3::AS3Value* second = *(Scaleform::GFx::AS3::AS3Value**)stackPtr2;
    value.Flags = second->Flags;
    value.data[0] = (*(Scaleform::GFx::AS3::AS3Value**)stackPtr2)->data[0];
    Scaleform::GFx::AS3::AS3Value* secondAlt2 = *(Scaleform::GFx::AS3::AS3Value**)stackPtr2;
    value.data[1] = secondAlt2->data[1];
    value.data[2] = secondAlt2->data[2];
    *(unsigned long long*)stackPtr2 -= 0x20;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_ctor

// @f4 0x142062970  Scaleform/gfx/as3/as3_tracer.h:813
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_ctor {
struct Field { char pad[0x20]; };

struct State
{
    char pad00[0x38];
    Field OpStack;      // 0x38
};

struct ReadArgsObjectValue
{
    char pad00[0x10];
    int32_t Num;              // 0x10
    char pad14[0x140 - 0x14];
    Field ArgObject;      // 0x140
    Field value;     // 0x160
};

void Scaleform_GFx_AS3_TR_ReadArgs_ctor(ReadArgsObjectValue* self, void* a, State* source, unsigned long);
void Scaleform_ArrayBase_Pop_AS3(Field* from, Field* to);

ReadArgsObjectValue* Scaleform_GFx_AS3_TR_ReadArgsObjectValue_ctor(ReadArgsObjectValue* self, void* vm, State* s, unsigned long arg_count)
{
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(self, vm, s, arg_count);
    Scaleform_ArrayBase_Pop_AS3(&s->OpStack, &self->ArgObject);
    ++self->Num;
    Scaleform_ArrayBase_Pop_AS3(&s->OpStack, &self->value);
    ++self->Num;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_ctor

// @f4 0x1420629c0  Scaleform/gfx/as3/as3_vmread.h:285
namespace ns_Scaleform_GFx_AS3_ReadMn_ctor {
struct VMFile;
struct ReadMn;

struct VMFile
{
	char pad00[0x28];
	unsigned __int64 VMRef;
};

struct ReadMn
{
	unsigned __int64 VMRef;
	unsigned __int64 OpStack;
	Member10_Object k10;
};

void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void*, VMFile*, const Scaleform::GFx::AS3::Abc::Multiname&);
void Scaleform_GFx_AS3_StackReader_Read(ReadMn*, void*);

ReadMn* Scaleform_GFx_AS3_ReadMn_ctor(ReadMn* apThis, VMFile* file, const Scaleform::GFx::AS3::Abc::Multiname& mn)
{
	unsigned __int64 u282 = file->VMRef;
	apThis->VMRef = u282;
	apThis->OpStack = u282 + 0x40;
	Scaleform_GFx_AS3_Multiname_ctor_VMFile(&apThis->k10, file, mn);
	Scaleform_GFx_AS3_StackReader_Read(apThis, &apThis->k10);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadMn_ctor

// @f4 0x142062a00  Scaleform/gfx/as3/as3_tracer.h:868
namespace ns_Scaleform_GFx_AS3_TR_ReadMn_ctor {
// src: PC_PDB_2019 0x142062a00
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile { public: uint8_t pad[0x28]; void* f28; };
namespace Abc { class File {}; }
class Multiname { public: uint8_t pad[16]; };
namespace TR { class StackReader {}; }
void Scaleform_GFx_AS3_Multiname_ctor_VMFile(Multiname* self, VMFile& f, const Abc::File& a);
int  Scaleform_GFx_AS3_TR_StackReader_Read(void* self, Multiname& m);

}}}

using namespace Scaleform::GFx::AS3;

struct VMAbcFile : VMFile
{
    uint8_t pad[0x68];
    void* File;                 // 0x98
};
struct State { uint8_t pad[0x38]; uint8_t f38[8]; };

struct ReadMn : TR::StackReader
{
    void* volatile VMRef;             // 0x00
    State* volatile StateRef;            // 0x08
    int volatile Num;              // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;       // 0x18
    Multiname mn;                  // 0x20
    ReadMn(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMn::ReadMn(VMAbcFile& file, State& s, unsigned long mn_index)
{
    void* f28 = file.f28;
    this->StateRef = &s;
    this->Num = 0;
    this->VMRef = f28;
    this->f18 = &file;
    uint8_t* base = *(uint8_t**)((uint8_t*)&file + 0x98);
    uint64_t idx = mn_index;
    Abc::File* elem = (Abc::File*)(*(uint8_t**)(base + 0xb0) + idx * 16);
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(&this->mn, file, *elem);
    int r = Scaleform_GFx_AS3_TR_StackReader_Read(this, this->mn);
    this->Num += r;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMn_ctor

// @f4 0x142062aa0  Scaleform/gfx/as3/as3_tracer.h:948
namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_ctor {
// src: PC_PDB_2019 0x142062aa0
void Scaleform_ArrayBase_Pop_AS3(void* a, void* b);

struct VMAbcFile
{
    uint8_t pad0[0x28];
    void* VMRef;          // 0x28
    uint8_t pad2[0x68];
    void* File;          // 0x98
};
struct State
{
    uint8_t pad0[0x38];
    uint8_t f38[8];     // 0x38
};
struct Value { uint8_t data[0x20]; };

struct ReadMnCt
{
    void* f0;           // 0x00
    State* f8;          // 0x08
    uint32_t f10;       // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;  // 0x18
    void* f20;          // 0x20
};

struct ReadMnCtValue : ReadMnCt
{
    Value value;        // 0x28
    ReadMnCtValue(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMnCtValue::ReadMnCtValue(VMAbcFile& file, State& s, unsigned long mn_index)
{
    this->f0 = file.VMRef;
    this->f8 = &s;
    this->f10 = 0;
    this->f18 = &file;
    void* arr = file.File;
    this->f20 = (uint8_t*)*(void**)((uint8_t*)arr + 0xb0) + (uint64_t)mn_index * 16;
    Scaleform_ArrayBase_Pop_AS3(&s.f38, &this->value);
    ++this->f10;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_ctor

// @f4 0x142062b00  Scaleform/gfx/as3/as3_tracer.h:1025
namespace ns_Scaleform_GFx_AS3_TR_ReadMnObject_ctor {
// src: PC_PDB_2019 0x142062b00
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile { public: uint8_t pad[0x28]; void* f28; };
namespace Abc { class File {}; }
class Multiname { public: uint8_t pad[16]; };
namespace TR { class StackReader {}; }
void Scaleform_GFx_AS3_Multiname_ctor_VMFile(Multiname* self, VMFile& f, const Abc::File& a);
int  Scaleform_GFx_AS3_TR_StackReader_Read(void* self, Multiname& m);

struct Value { uint32_t Flags; uint8_t pad[12]; uint64_t p10; uint64_t p18; };
void Scaleform_ArrayBase_Pop_AS3(void* self, Value& out);

}}}

using namespace Scaleform::GFx::AS3;

struct VMAbcFile : VMFile
{
    uint8_t pad[0x68];
    void* File;                 // 0x98
};
struct State
{
    uint8_t pad[0x38];
    uint8_t OpStack[0x40];     // 0x38
};

struct ReadMnObject : TR::StackReader
{
    void* volatile VMRef;             // 0x00
    State* volatile StateRef;            // 0x08
    int volatile Num;              // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;       // 0x18
    Multiname mn;                  // 0x20
    uint8_t pad2[0x20];            // 0x30 .. 0x4f
    Value ArgObject;               // 0x50
    ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMnObject::ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index)
{
    void* f28 = file.f28;
    this->StateRef = &s;
    this->Num = 0;
    this->VMRef = f28;
    this->f18 = &file;
    uint8_t* base = *(uint8_t**)((uint8_t*)&file + 0x98);
    uint64_t idx = mn_index;
    Abc::File* elem = (Abc::File*)(*(uint8_t**)(base + 0xb0) + idx * 16);
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(&this->mn, file, *elem);
    int r = Scaleform_GFx_AS3_TR_StackReader_Read(this, this->mn);
    this->Num += r;
    Scaleform_ArrayBase_Pop_AS3(&s.OpStack[0], this->ArgObject);
    ++this->Num;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMnObject_ctor

// @f4 0x142062b80  Scaleform/gfx/as3/as3_vmread.h:431
namespace ns_Scaleform_GFx_AS3_ReadMnObjectRef_ctor {
extern "C" void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void* self);
extern "C" void Scaleform_GFx_AS3_StackReader_Read(void* self, void* ptr);
extern "C" void Scaleform_GFx_AS3_StackReader_CheckObject(void* self, void* value);

struct ReadMnObjectRef {
    uint8_t unk00[0x08];
    void* OpStack;
    void* unk10;
    void* ArgMN_Obj;
    uint8_t unk20[0x20];
    void* ArgObject;
};

extern "C" ReadMnObjectRef* Scaleform_GFx_AS3_ReadMnObjectRef_ctor(ReadMnObjectRef* self, void* file)
{
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(file) + 0x28);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(rcx - 0x10) = p;
    void* q = static_cast<uint8_t*>(p) + 0x40;
    *reinterpret_cast<void**>(rcx - 8) = q;
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(rcx);
    Scaleform_GFx_AS3_StackReader_Read(self, &self->unk10);
    void** v = static_cast<void**>(self->OpStack);
    void* value = *v;
    self->ArgObject = value;
    Scaleform_GFx_AS3_StackReader_CheckObject(self, value);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadMnObjectRef_ctor

// @f4 0x142062be0  Scaleform/gfx/as3/as3_tracer.h:928
namespace ns_Scaleform_GFx_AS3_TR_ReadObject_ctor {
// A tagged, reference-counted value.  src: reasoned name
struct Value {
    int32_t Flags;    // 0x00
    int32_t pad04;   // 0x04
    void* Bonus;       // 0x08
    void* data10;    // 0x10
    void* data18;    // 0x18
};

// The container holding the values.  src: reasoned name
struct ValueArray {
    Value* Data_Data;     // 0x00
    uint64_t Data_Size;    // 0x08
    void* Data_Policy;     // 0x10
    void* Data_pHeap;     // 0x18
};

// The object whose last value is snapshotted.  src: reasoned name
struct State {
    unsigned char unknown000[0x38];
    ValueArray OpStack;  // 0x38
};

// The snapshot entry: who owns it, the source and the copied value.
// src: reasoned name
struct ReadObject {
    void* VMRef;       // 0x00
    void* StateRef;      // 0x08
    uint32_t Num;    // 0x10
    Value ArgObject;       // 0x18
};

// Copies the last value of the container into the out slot.  src: reasoned name
extern "C" void Scaleform_ArrayBase_Pop_AS3(ValueArray* array, Value* out);

// Builds a snapshot from the source's newest value and returns it.
// src: reasoned name
void* Scaleform_GFx_AS3_TR_ReadObject_ctor(ReadObject* self, void* vm, State* s)
{
    self->VMRef = vm;
    self->StateRef = s;
    self->Num = 0;
    Scaleform_ArrayBase_Pop_AS3(&s->OpStack, &self->ArgObject);
    ++self->Num;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadObject_ctor

// @f4 0x142062c10  Scaleform/gfx/as3/as3_vmread.h:340
namespace ns_Scaleform_GFx_AS3_ReadObjectRef_ctor {
struct VM { char pad00[0x40]; layout::AS3_ValueStack OpStack; };   // the members used here
struct ReadObjectRef { VM* VMRef; layout::AS3_ValueStack* OpStack; layout::AS3_Value* ArgObject; };   // the members used here

uint64_t Scaleform_GFx_AS3_StackReader_CheckObject(uint64_t, layout::AS3_Value*);

ReadObjectRef* Scaleform_GFx_AS3_ReadObjectRef_ctor(ReadObjectRef* self, VM* vm)
{
    self->VMRef = vm;
    self->OpStack = reinterpret_cast<layout::AS3_ValueStack*>(reinterpret_cast<uint64_t>(vm) + 0x40);
    layout::AS3_Value* value3 = vm->OpStack.pCurrent;
    self->ArgObject = value3;
    Scaleform_GFx_AS3_StackReader_CheckObject(reinterpret_cast<uint64_t>(self), value3);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadObjectRef_ctor

// @f4 0x142062c80  Scaleform/gfx/as3/as3_tracer.h:910
namespace ns_Scaleform_GFx_AS3_TR_ReadValue_ctor {
class State;
class VM;
struct ReadValue { VM* VMRef; State* StateRef; int Num; char pad14[0x4]; layout::AS3_Value ArgValue; };   // the members used here

uint64_t Scaleform_ArrayBase_Pop_AS3(uint64_t, uint64_t);

ReadValue* Scaleform_GFx_AS3_TR_ReadValue_ctor(ReadValue* self, uint64_t vm, uint64_t s)
{
    self->VMRef = reinterpret_cast<VM*>(vm);
    self->StateRef = reinterpret_cast<State*>(s);
    self->Num = 0;
    Scaleform_ArrayBase_Pop_AS3(s + 0x38, reinterpret_cast<uint64_t>(&self->ArgValue));
    self->Num = (self->Num + 1);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValue_ctor

// @f4 0x142062d30  Scaleform/gfx/as3/as3_tracer.h:987
uint64_t Scaleform_ArrayBase_Pop_AS3(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Multiname_ctor_VMFile(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_TR_StackReader_Read(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_TR_ReadValueMn_ctor(uint64_t self, uint64_t file, uint64_t s, uint32_t mn_index)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(file + 0x28);
    *reinterpret_cast<uint64_t*>(self + 0x8) = s;
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self) = value1;
    Scaleform_ArrayBase_Pop_AS3(s + 0x38, self + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) + 1);
    *reinterpret_cast<uint64_t*>(self + 0x38) = file;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(file + 0x98);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0xb0);
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(self + 0x40, file, ((static_cast<uint64_t>(mn_index) << 4) + value9));
    const uint64_t callResult3 = Scaleform_GFx_AS3_TR_StackReader_Read(self, self + 0x40);
    *reinterpret_cast<uint32_t*>(self + 0x10) = (*reinterpret_cast<const uint32_t*>(self + 0x10) + static_cast<uint32_t>(callResult3));
    return self;
}

// @f4 0x142062dc0  Scaleform/gfx/as3/as3_vmread.h:413
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct ReadValueMnObject
            {
                char pad0[0x8];
                __int64 OpStack; // +0x8
            };
        }
    }
}

void Scaleform_GFx_AS3_Multiname_ctor_VMFile(__int64, __int64, __int64, __int64);
void Scaleform_GFx_AS3_StackReader_CheckObject(__int64, __int64, __int64);
void Scaleform_GFx_AS3_StackReader_Read(__int64, __int64);

__int64 Scaleform_GFx_AS3_ReadValueMnObject_ctor(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr = *(__int64*)(obj2 + 0x28);
    *(__int64*)obj = ptr;
    __int64 ptr2 = ptr + 64;
    __int64 ptr3 = obj + 48;
    *(__int64*)((char*)ptr3 - 0x28) = ptr2;
    *(int*)((char*)ptr3 - 0x20) = (unsigned int)*(int*)*(__int64*)ptr2;
    __int64 value2 = *(__int64*)((char*)*(__int64*)ptr2 + 8);
    *(__int64*)((char*)ptr3 - 0x18) = value2;
    __int64 ptr4 = *(__int64*)ptr2;
    *(__int64*)((char*)ptr3 - 0x10) = *(__int64*)((char*)ptr4 + 0x10);
    *(__int64*)((char*)ptr3 - 8) = *(__int64*)((char*)ptr4 + 0x18);
    *(__int64*)ptr2 += (__int64)-32;
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(ptr3, obj2, value, value2);
    Scaleform_GFx_AS3_StackReader_Read(obj, obj + 48);
    __int64 ptr5 = ((Scaleform::GFx::AS3::ReadValueMnObject*)obj)->OpStack;
    __int64 ptr6 = obj + 96;
    *(int*)ptr6 = (unsigned int)*(int*)*(__int64*)ptr5;
    *(__int64*)((char*)ptr6 + 8) = *(__int64*)((char*)*(__int64*)ptr5 + 8);
    __int64 ptr7 = *(__int64*)ptr5;
    *(__int64*)((char*)ptr6 + 0x10) = *(__int64*)((char*)ptr7 + 0x10);
    *(__int64*)((char*)ptr6 + 0x18) = *(__int64*)((char*)ptr7 + 0x18);
    *(__int64*)ptr5 += (__int64)-32;
    Scaleform_GFx_AS3_StackReader_CheckObject(obj, ptr6, ptr5);
    return obj;
}

// @f4 0x142062e70  Scaleform/gfx/as3/as3_tracer.h:1005
namespace ns_Scaleform_GFx_AS3_TR_ReadValueMnObject_ctor {
struct VMAbcFile;
struct State
{
    char pad00[0x38];
    char OpStack_Data_Data[8];                   // 0x38
};

struct File
{
    char pad00[0xb0];
    char* Const_Pool_const_multiname_Data_Data;                  // 0xb0
};

struct Mid
{
    char pad00[0x98];
    File* table;         // 0x98
};

struct VMAbcFile
{
    char pad00[0x28];
    void* VMRef;                    // 0x28
    char pad30[0x68];
    File* table;         // 0x98
};

struct ReadValueMnObject
{
    void* VMRef;                    // 0x00
    State* StateRef;       // 0x08
    int Num;                      // 0x10
    char pad14[4];
    char ArgValue[0x20];                // 0x18
    VMAbcFile* File;       // 0x38
    char ArgMN[0x30];               // 0x40
    char tail[0x10];                // 0x70
};

void Scaleform_ArrayBase_Pop_AS3(void* list, void* link);
void Scaleform_GFx_AS3_Multiname_ctor_VMFile(void* block, VMAbcFile* source, char* entry);
int Scaleform_GFx_AS3_TR_StackReader_Read(ReadValueMnObject* node, void* block);

ReadValueMnObject* Scaleform_GFx_AS3_TR_ReadValueMnObject_ctor(ReadValueMnObject* node, VMAbcFile* file, State* s, unsigned long mn_index)
{
    node->VMRef = file->VMRef;
    node->StateRef = s;
    node->Num = 0;
    Scaleform_ArrayBase_Pop_AS3(s->OpStack_Data_Data, node->ArgValue);
    ++node->Num;
    node->File = file;
    Scaleform_GFx_AS3_Multiname_ctor_VMFile(node->ArgMN, file, file->table->Const_Pool_const_multiname_Data_Data + ((uint64_t)mn_index << 4));
    node->Num += Scaleform_GFx_AS3_TR_StackReader_Read(node, node->ArgMN);
    Scaleform_ArrayBase_Pop_AS3(s->OpStack_Data_Data, node->tail);
    ++node->Num;
    return node;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueMnObject_ctor

// @f4 0x142062f20  Scaleform/gfx/as3/as3_vmread.h:377
namespace ns_Scaleform_GFx_AS3_ReadValueObject_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint8_t pad04[4];
    uint64_t Bonus;
    uint64_t field10;
    uint64_t field18;
};

struct ValueStack {
    Value* pCurrent;
};

struct VM {
    uint8_t pad00[0x40];
    ValueStack OpStack;
};

extern void Scaleform_GFx_AS3_StackReader_CheckObject(void* self, const Value& value);

struct ReadValue {
    VM* vm;
    ValueStack* stack;
    Value first;
    Value second;
};

struct ReadValueObject : ReadValue {
    ReadValueObject(VM& vm);
};

// src: PC_PDB_2019 0x142062f20
ReadValueObject::ReadValueObject(VM& vm)
{
    this->vm = &vm;
    ValueStack* stack = &vm.OpStack;
    this->stack = stack;
    this->first.Flags = stack->pCurrent->Flags;
    this->first.Bonus = stack->pCurrent->Bonus;
    Value* source = stack->pCurrent;
    this->first.field10 = source->field10;
    this->first.field18 = source->field18;
    Value* dest = &this->second;
    stack->pCurrent = (Value*)((uint8_t*)stack->pCurrent - 0x20);
    ValueStack* current = this->stack;
    source = current->pCurrent;
    dest->Flags = source->Flags;
    source = current->pCurrent;
    dest->Bonus = source->Bonus;
    source = current->pCurrent;
    dest->field10 = source->field10;
    dest->field18 = source->field18;
    current->pCurrent = (Value*)((uint8_t*)current->pCurrent - 0x20);
    Scaleform_GFx_AS3_StackReader_CheckObject(this, this->second);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadValueObject_ctor

// @f4 0x142062fa0  Scaleform/gfx/as3/as3_tracer.h:966
// Scaleform_GFx_AS3_TR_ReadValueObject_ctor: sets up a two-slot snapshot of a source's state: records the owner and the
// source, then copies the source's state into both slots, counting them. Returns the snapshot.

struct StateSlot
{
    unsigned char pad00[0x20];
};

struct SourceState
{
    void Scaleform_ArrayBase_Pop_AS3(StateSlot* a_slot);
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace TR {
struct State
{
    unsigned char pad00[0x38];
    SourceState state;
};
}
}
}
}

struct StateSnapshot
{
    StateSnapshot* Scaleform_GFx_AS3_TR_ReadValueObject_ctor(void* a_owner, Scaleform::GFx::AS3::TR::State* a_source);

    void* VMRef;
    Scaleform::GFx::AS3::TR::State* StateRef;
    uint32_t Num;
    uint32_t pad14;
    StateSlot slots[2];
};

StateSnapshot* StateSnapshot::Scaleform_GFx_AS3_TR_ReadValueObject_ctor(void* a_owner, Scaleform::GFx::AS3::TR::State* a_source)
{
    VMRef = a_owner;
    StateRef = a_source;
    Num = 0;
    SourceState* state = &a_source->state;
    state->Scaleform_ArrayBase_Pop_AS3(&slots[0]);
    ++Num;
    state->Scaleform_ArrayBase_Pop_AS3(&slots[1]);
    ++Num;
    return this;
}

// @f4 0x142063290  Scaleform/gfx/as3/as3_avmdisplayobj.cpp:791
namespace ns_Scaleform_GFx_AS3_ShapeObject_ctor {
namespace Scaleform {
namespace GFx {
class Resource;
}
}
uint8_t * Scaleform_GFx_AS3_ShapeObject_ctor(uint8_t *self,uint8_t *a1,uint64_t a2,uint64_t a3, uint32_t *a5);
namespace Scaleform {
namespace GFx {
class Resource {
public:
    void AddRef();
};
}
}

extern uint8_t* Scaleform_GFx_AS3_ShapeObject_vftable_RefCountBaseWeakSupport;
extern uint8_t* Scaleform_GFx_AS3_ShapeObject_vftable_LogBase;
extern uint8_t* Scaleform_GFx_AS3_ShapeObject_vftable;
uint8_t Scaleform_GFx_AS3_AvmDisplayObj_ctor(uint8_t *, uint8_t *);

#ifdef __clang__
// ResourceId has a copy constructor, so the Windows ABI passes a pointer to
// a temporary. Keep the name used by the unit's original symbol table.
void Scaleform_GFx_DisplayObject_ctor(uint8_t *, uint8_t *, uint8_t *, uint32_t *)
    __asm__("?Scaleform_GFx_DisplayObject_ctor@ns_Scaleform_GFx_AS3_ShapeObject_ctor@@YAEPEAE00E@Z");
#else
uint8_t Scaleform_GFx_DisplayObject_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t);
#endif

uint8_t * Scaleform_GFx_AS3_ShapeObject_ctor(uint8_t *self,uint8_t *pdef,uint64_t pasRoot,uint64_t pparent, uint32_t *a5)
{
#ifdef __clang__
    uint32_t id = *a5;
    Scaleform_GFx_DisplayObject_ctor(self, (uint8_t *)pasRoot, (uint8_t *)pparent, &id);
#else
    (*(uint32_t *)((uint8_t *)&a5 + 0)) = *a5;
    Scaleform_GFx_DisplayObject_ctor((uint8_t *)self,(uint8_t *)(pasRoot),(uint8_t *)(pparent),(uint8_t)(&a5));
#endif
    Scaleform_GFx_AS3_AvmDisplayObj_ctor((uint8_t *)(self + 0x90),(uint8_t *)self);
    *(uint8_t ***)self = &Scaleform_GFx_AS3_ShapeObject_vftable_RefCountBaseWeakSupport;
    *(uint8_t ***)(self + 0x18) = &Scaleform_GFx_AS3_ShapeObject_vftable_LogBase;
    *(uint8_t ***)(self + 0x90) = &Scaleform_GFx_AS3_ShapeObject_vftable;
    if (pdef != (uint8_t *)0x0) {
        ((Scaleform::GFx::Resource *)(pdef))->AddRef();
    }
    *(uint8_t **)(self + 200) = pdef;
    *(uint64_t *)(self + 0xd0) = 0;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_ctor

// @f4 0x142063420  Scaleform/gfx/as3/as3_slot.cpp:120
namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x14207db60 (reference-count base)
template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() const
    {
        RefCount = (RefCount + 1) & ~AddRefClearMask;
    }

protected:
    virtual void Finalize_GC();

private:
    // src: reasoned names for the collector, list links, and packed count
    RefCountCollector<Stat>* Collector;
    RefCountBaseGC* Prev;
    RefCountBaseGC* Next;
    mutable unsigned int RefCount;

    static const unsigned int AddRefClearMask = 0x70400000;
};

// src: PC_PDB_2019 0x142063420 (smart pointer and its pointee types)
namespace Instances {
namespace fl {
class Namespace : public RefCountBaseGC<0x148> {};
}
}

namespace ClassTraits {
class Traits : public RefCountBaseGC<0x148> {};
}

class VMAbcFile : public RefCountBaseGC<0x148> {};

namespace Abc {
class TraitInfo;
}

template <class T>
class SPtr {
public:
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }

    ~SPtr();

private:
    T* pObject; // src: reasoned name for the owned pointer
};

// src: PC_PDB_2019 0x142063420
class SlotInfo {
public:
    SlotInfo(const SlotInfo& other);

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};

// src: PC_PDB_2019 0x142063420
SlotInfo::SlotInfo(const SlotInfo& other)
    : ReadOnly(other.ReadOnly),
      DontEnum(other.DontEnum & 3L),
      DontDelete(other.DontDelete),
      Internal(other.Internal),
      CppBinding(other.CppBinding),
      BindType(other.BindType),
      ValueInd(other.ValueInd),
      Padding01(0),
      pNs(other.pNs),
      CTraits(other.CTraits),
      File(other.File),
      TI(other.TI)
{
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All

// @f4 0x1420634f0  Scaleform/gfx/as3/as3_slot.cpp:71
namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_Pickable {
struct SlotInfo;
struct Traits;

struct SlotInfo
{
    unsigned int m0; // +0x0
    int Padding01; // +0x4
    void* pNs; // +0x8
    void* CTraits; // +0x10
    void* File; // +0x18
    void* TI; // +0x20
};

struct Traits
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};


void* Scaleform_GFx_AS3_SlotInfo_ctor_Pickable(SlotInfo* apArg1, void* ns, Traits* ctraits, int a)
{
    apArg1->m0 = 0xffff8000;
    apArg1->Padding01 = 0;
    apArg1->pNs = ns;
    apArg1->CTraits = ctraits;
    if (ctraits != 0)
    {
        ctraits->RefCount = (ctraits->RefCount + 1) & 0x8fbfffff;
    }
    (&apArg1->File)[0] = 0;
    apArg1->m0 &= -0x400;
    apArg1->TI = 0;
    apArg1->m0 |= ((((((((((unsigned int)a >> 4) & 1) * 4) | (((unsigned int)a >> 3) & 1)) * 4) | (((unsigned int)a >> 2) & 1)) * 4) | (((unsigned int)a >> 1) & 1)) * 4) | (a & 1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_Pickable
