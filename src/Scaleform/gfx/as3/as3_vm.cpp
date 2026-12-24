// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <stddef.h>
#include <atomic>

// @f4 0x142050370
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_All {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_All(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method(Scaleform_GFx_AS3_ThunkFunc0_Method_part + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_All

// @f4 0x142050390
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Func {
extern int Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method_part;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Func(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method_part) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Func

// @f4 0x1420504c0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_ctor

// @f4 0x142050500
namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_Ptr_Scaleform_AmpStats {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_Ptr_Scaleform_AmpStats(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_Ptr_Scaleform_AmpStats(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_Ptr_Scaleform_AmpStats

// @f4 0x142050550
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_All

// @f4 0x142050590
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array {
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
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x1420505c0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Catch {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Catch(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Catch

// @f4 0x1420505f0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};
void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction(Object* apThis);

Object* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF

// @f4 0x142050630
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_Function {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};
void Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All(Object* apThis);

Object* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_Function(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_Function

// @f4 0x142050650
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_All_2

// @f4 0x1420506a0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instance {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instance(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instance

// @f4 0x142050710
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_NotifyLoadInitC_ctor

// @f4 0x142050760
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x1420507b0
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_UserDefinedFunction {
extern "C" {
    void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase(void* param);
}

struct TargetObject {
    uint32_t field_0;
    uint64_t field_8;
};

void* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_UserDefinedFunction(void* self) {
    TargetObject* obj = (TargetObject*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_UserDefinedFunction

// @f4 0x142050810
namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement {
// A pair with an empty constructor (members left uninitialised).
// src: reasoned name
struct Pair
{
    void* m_pA;
    void* m_pB;
    Pair() {}
};

// The object being constructed.  src: reasoned name
struct Owner
{
    unsigned int m_uFlags;  // 0x00
    char pad004[0x04];
    void* m_p8;             // 0x08
    void* m_p10;            // 0x10
    void* m_p18;            // 0x18
};

// Constructs the object.  src: reasoned name
Owner* Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement(Owner* self, void* a2)
{
    Pair pair;
    memset(&self->m_uFlags, 0, sizeof(self->m_uFlags));
    memset(&self->m_p8, 0, sizeof(self->m_p8));
    void* local = pair.m_pB;
    self->m_uFlags &= 0xFFFFFFEC;
    self->m_uFlags |= 0xC;
    void** p10 = &self->m_p10;
    *p10 = a2;
    self->m_p18 = local;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement

// @f4 0x142050850
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_AvmBitmap {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* self);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
};

extern "C" RefCounted* Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_AvmBitmap(RefCounted** self, RefCounted** other)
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
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_AS3_AvmBitmap

// @f4 0x142050890
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x1420508b0
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_Sprite {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_Sprite(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_Scaleform_Ptr_Scaleform_GFx_Sprite

// @f4 0x1420508f0
namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_String {
struct StrData {
    uint64_t sizeFlags;
    uint32_t refCount;
    char chars[1];
};

struct StrRep {
    void* unk00;
    void* allocator;
    uint32_t pad10;
    uint32_t pad14;
    int refCount;
};

struct StrHolder {
    StrRep* rep;
};

StrRep* Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(void* allocator, const char* data, uint64_t length);
void Scaleform_GFx_ASStringNode_ReleaseNode(StrRep* rep);
static const char* CharsOf(const uint64_t* s)
{
    return ((StrData*)(*s & 0xfffffffffffffffcULL))->chars;
}

static uint64_t SizeOf(const char* chars)
{
    return ((const StrData*)(chars - offsetof(StrData, chars)))->sizeFlags & 0x7fffffffffffffffULL;
}

void Scaleform_GFx_ASString_operator_assign_Scaleform_String(StrHolder* self, uint64_t* source)
{
    const char* chars = CharsOf(source);
    uint64_t len = SizeOf(chars);
    void* alloc = self->rep->allocator;
    StrRep* n = Scaleform_GFx_ASStringManager_CreateStringNode_char_u_int64(alloc, chars, len);
    ++n->refCount;
    StrRep* old = self->rep;
    if (--old->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    self->rep = n;
}
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_String

// @f4 0x142050960
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Classes_UserDefined {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Class(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Classes_UserDefined(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Class(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Classes_UserDefined

// @f4 0x142050980
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLList

// @f4 0x1420513d0
namespace ns_Scaleform_HashSetBase_Add_AS3_All {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct Data
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Entry
{
    Node* unknown000;
    Data* unknown008;
};

struct Holder
{
    Entry* unknown000;
};

void Scaleform_HashSetBase_add_AS3_All_20(void* object, void* source, Holder* context, uint64_t hash);

void Scaleform_HashSetBase_Add_AS3_All(void* object, void* source, Holder* context)
{
    Entry* entry = context->unknown000;
    Data* data = entry->unknown008;
    Node* firstNode = data->unknown038;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(data->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((firstNode->unknown01c & 0xffffffu) << 2);
    Node* secondNode = entry->unknown000;
    hash ^= (uint64_t)(secondNode->unknown01c & 0xffffffu);
    Scaleform_HashSetBase_add_AS3_All_20(object, source, context, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Add_AS3_All

// @f4 0x142051470
namespace ns_Scaleform_HashSetBase_Add_AS3_All_2 {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t unknown01c;
};

struct Data
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x8];
    Node* unknown038;
};

struct Entry
{
    Node* unknown000;
    Data* unknown008;
};

struct Holder
{
    Entry* unknown000;
};

void Scaleform_HashSetBase_add_AS3_All_21(void* object, void* source, Holder* context, uint64_t hash);

void Scaleform_HashSetBase_Add_AS3_All_2(void* object, void* source, Holder* context)
{
    Entry* entry = context->unknown000;
    Data* data = entry->unknown008;
    Node* firstNode = data->unknown038;
    uint64_t hash = (uint64_t)(uint32_t)((int64_t)(data->unknown028 << 0x3c) >> 0x3c)
                  ^ (uint64_t)((firstNode->unknown01c & 0xffffffu) << 2);
    Node* secondNode = entry->unknown000;
    hash ^= (uint64_t)(secondNode->unknown01c & 0xffffffu);
    Scaleform_HashSetBase_add_AS3_All_21(object, source, context, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Add_AS3_All_2

// @f4 0x1420518a0
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_AS3_All {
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
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_AS3_All

// @f4 0x142051a90
namespace ns_Scaleform_Construct_Scaleform_Render_TreeShape_NodeData {
extern "C" void* Scaleform_Render_TreeShape_NodeData_vftable[];
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(void* self, int mode);
struct Object { void* vtable; unsigned char pad08[0x88]; void* field90; unsigned int field98; };
Object* Scaleform_Construct_Scaleform_Render_TreeShape_NodeData(Object* self)
{
    Object* result = NULL;
    if (self != NULL) {
        Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(self, 3);
        void*& vtable = self->vtable;
        vtable = Scaleform_Render_TreeShape_NodeData_vftable;
        self->field90 = NULL;
        self->field98 = 0;
        result = self;
    }
    return result;
}
}   // namespace ns_Scaleform_Construct_Scaleform_Render_TreeShape_NodeData

// @f4 0x142051ba0
namespace ns_Scaleform_ConstructAlt_void_Scaleform_Render_TreeShape_NodeData {
// A reference-counted subobject of the payload.  src: reasoned name
struct RefCounted
{
    virtual void Unknown0();  // +0x00
    virtual void IncRef();    // +0x08
};

// The payload reached through the source's pointer.  src: reasoned name
struct Payload
{
    unsigned char unknown00[0x10];
    RefCounted object;  // +0x10
};

// The object being copy-constructed and the object copied from.  src: reasoned name
struct Self
{
    void* vtable;              // +0x00
    unsigned char unknown08[0x88];
    Payload* payload;          // +0x90
    uint32_t count;            // +0x98
};

extern "C" unsigned char Scaleform_Render_TreeShape_NodeData_vftable[];  // src: RTTI - vtable
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(Self* self, const Self* other);

// Copy-constructs a Self into the supplied storage.  src: reasoned name
Self* Self_Copy(Self* self, const Self* other)
{
    if (self)
    {
        Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(self, other);
        self->vtable = Scaleform_Render_TreeShape_NodeData_vftable;
        if (other->payload)
            other->payload->object.IncRef();
        self->payload = other->payload;
        self->count = other->count;
        return self;
    }
    return 0;
}
}   // namespace ns_Scaleform_ConstructAlt_void_Scaleform_Render_TreeShape_NodeData

// @f4 0x142051c10
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_All {
void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_All(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_All

// @f4 0x142051c70
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_long {
struct Data
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    uint64_t unknown008;
};

struct Target
{
    uint32_t unknown000 : 5;
    uint8_t unknown004[0x0c];
    Data unknown010;
};

void Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_long(Target* object, const uint32_t& value)
{
    uint32_t copy = value;
    object->unknown000 = 2;
    Data data;
    data.unknown000 = copy;
    object->unknown010 = data;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_long

// @f4 0x142051ca0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString {
struct Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringNode;

// Target pointer plus an extra word, copied as one unit.
struct Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringRef {
    Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringNode* target;
    uint64_t value;
};

struct Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringHandle {
    uint32_t flags;
    uint32_t pad04;
    uint64_t pad08;
    Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringRef ref;
};

struct Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringNode {
    uint64_t pad00;
    Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringNode* owner;
    uint64_t pad10;
    int32_t useCount;
};

void Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString(Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringHandle* out, Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringNode** pp)
{
    Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASStringRef ref;
    if (reinterpret_cast<char*>(*pp) == reinterpret_cast<char*>((*pp)->owner) + 0x68) {
        out->flags = (out->flags & ~0x13u) | 0xcu;
        ref.target = 0;
        out->ref = ref;
    } else {
        out->flags = (out->flags & ~0x15u) | 0xau;
        ref.target = *pp;
        out->ref = ref;
        out->ref.target->useCount++;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString

// @f4 0x142051d00
namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_AS3_All {
extern "C" {
void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(void* object, uint32_t mode);
void* Scaleform_Render_ContextImpl_Context_createEntryHelper(void* owner, void* object);
extern char Scaleform_Render_TreeShape_NodeData_vftable;
}

// Source of per-object storage; the allocation entry is virtual slot 10.
struct StorageProvider {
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

struct Owner {
    StorageProvider* storage;
};

struct Item {
    void* vtable;
    __declspec(align(0x80)) void* anchor;
    void* tailField88;
    void* trailingLink;
    uint32_t trailingCount;
};

// Creates one item from the owner's storage provider and registers it.
void* Scaleform_Render_ContextImpl_Context_CreateEntry_AS3_All(Owner* owner) {
    StorageProvider* storage = owner->storage;
    Item* item = static_cast<Item*>(storage->allocate(0xa0, 0));
    if (item) {
        Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(item, 3);
        item->vtable = &Scaleform_Render_TreeShape_NodeData_vftable;
        item->trailingLink = nullptr;
        item->trailingCount = 0;
    }
    return Scaleform_Render_ContextImpl_Context_createEntryHelper(owner, item);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_AS3_All

// @f4 0x142051de0
namespace ns_Scaleform_GFx_AS3_Destruct_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 0x142051de0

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
            ((void(*)(Manager*, void*))mgr->vtable[12])(mgr, p);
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

// @f4 0x142051e40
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
            ((void(*)(Manager*, void*))mgr->vtable[12])(mgr, p);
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

// @f4 0x142051ea0
namespace ns_Scaleform_HashSetBase_FindAlt_Scaleform_GFx_ASStringNode {
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_AS3_All(void* self, void* key, uint64_t hash);

struct Cls {
    void* unk00;
    uint64_t unk08;
};

struct Result {
    void* owner;
    int64_t index;
};

extern "C" Result* Scaleform_HashSetBase_FindAlt_Scaleform_GFx_ASStringNode(Cls* self, Result* result, void** key)
{
    void* node = self->unk00;
    if (node != nullptr) {
        uint64_t hash = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*key) + 0x1c)) & *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8);
        int64_t idx = Scaleform_HashSetBase_findIndexCore_AS3_All(self, key, hash);
        if (idx >= 0) {
            result->index = idx;
            result->owner = self;
            return result;
        }
    }
    result->owner = nullptr;
    result->index = 0;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_Scaleform_GFx_ASStringNode

// @f4 0x142051f10
namespace ns_Scaleform_HashSetBase_FindAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode {
extern "C" int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(void* self, void* key, uint64_t hash);

struct Cls {
    void* unk00;
    uint64_t unk08;
};

struct Result {
    void* owner;
    int64_t index;
};

extern "C" Result* Scaleform_HashSetBase_FindAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode(Cls* self, Result* result, void** key)
{
    void* node = self->unk00;
    if (node != nullptr) {
        uint64_t hash = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(*key) + 0x1c)) & *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8);
        int64_t idx = Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(self, key, hash);
        if (idx >= 0) {
            result->index = idx;
            result->owner = self;
            return result;
        }
    }
    result->owner = nullptr;
    result->index = 0;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode

// @f4 0x142051f80
namespace ns_Scaleform_GFx_AS3_STPtr_ForEachChild_GC_328 {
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
}   // namespace ns_Scaleform_GFx_AS3_STPtr_ForEachChild_GC_328

// @f4 0x142052430
namespace ns_Scaleform_MsgFormat_FormatD1_int {
// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" bool Scaleform_MsgFormat_NextFormatter(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* Scaleform_LongFormatter_ctor_Scaleform_MsgFormat_int(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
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

extern "C" void Scaleform_MsgFormat_FormatD1_int(MsgFormat* self, int* value)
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

            Scaleform_MsgFormat_Bind(self, buffer ? Scaleform_LongFormatter_ctor_Scaleform_MsgFormat_int(buffer, self, *value) : nullptr, true);
            if (!Scaleform_MsgFormat_NextFormatter(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_int

// @f4 0x142052520
namespace ns_Scaleform_MsgFormat_FormatD1_long {
struct Node;

// Heap interface; slot 9 allocates aligned memory.
struct Allocator
{
    virtual ~Allocator();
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

extern Allocator* Scaleform_Memory_pGlobalHeap;

// Small fixed buffer handed out front to back, falling back to an allocator when it runs out.
struct ScratchArena
{
    Allocator* allocator;
    uint8_t buffer[0x200];  // 0x008
    uint8_t* cursor;        // 0x208
    uint64_t remaining;     // 0x210

    void* Allocate(uint64_t size)
    {
        if (remaining >= size)
        {
            void* memory = cursor;
            // Advance past the block to the end of the 8-byte slot holding its last byte.
            cursor = reinterpret_cast<uint8_t*>(((reinterpret_cast<uint64_t>(cursor) + size - 1) & ~7ull) + 8);
            uint64_t used = cursor - buffer;
            remaining = used < sizeof(buffer) ? sizeof(buffer) - used : 0;
            return memory;
        }
        if (allocator)
            return allocator->Allocate(size, 8, 0);
        return Scaleform_Memory_pGlobalHeap->Allocate(size, 8, 0);
    }
};

// Builder that keeps creating nodes while more input is pending.
struct NodeBuilder
{
    uint8_t unk00[9];
    uint8_t depth;  // 0x09
    uint8_t pad0a[0x1e0 - 0xa];
    ScratchArena arena;  // 0x1e0
};

bool Scaleform_MsgFormat_NextFormatter(NodeBuilder* builder);
Node* Scaleform_LongFormatter_ctor_Scaleform_MsgFormat_long(void* memory, NodeBuilder* builder, uint32_t kind);
void Scaleform_MsgFormat_Bind(NodeBuilder* builder, Node* node, bool attach);

// Creates and attaches one node per pending entry, then counts one more level.
void Scaleform_MsgFormat_FormatD1_long(NodeBuilder* builder, const uint32_t* kind)
{
    while (Scaleform_MsgFormat_NextFormatter(builder))
    {
        void* memory = builder->arena.Allocate(0x60);
        Node* node = memory ? Scaleform_LongFormatter_ctor_Scaleform_MsgFormat_long(memory, builder, *kind) : 0;
        Scaleform_MsgFormat_Bind(builder, node, true);
    }
    ++builder->depth;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_long

// @f4 0x142052610
namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_long {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

extern "C" bool Scaleform_MsgFormat_NextFormatter(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* Scaleform_LongFormatter_ctor_Scaleform_MsgFormat_u_long(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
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
extern "C" void Scaleform_MsgFormat_FormatD1_unsigned_long(MsgFormat* self, int* value)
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

            Scaleform_MsgFormat_Bind(self, buffer ? Scaleform_LongFormatter_ctor_Scaleform_MsgFormat_u_long(buffer, self, *value) : nullptr, true);
            if (!Scaleform_MsgFormat_NextFormatter(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_unsigned_long

// @f4 0x142052700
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
    unsigned char DataSize; // +0x09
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
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_double

// @f4 0x142052800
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
    unsigned char DataSize; // +0x09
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
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_char

// @f4 0x1420528f0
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
    unsigned char DataSize; // +0x09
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
    ++DataSize;
}

}
}   // namespace ns_Scaleform_MsgFormat_FormatD1_Scaleform_StringDataPtr

// @f4 0x142052a60
namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_ASString {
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

int64_t Scaleform_HashSetBase_findIndex_Scaleform_GFx_ASString();

void* Scaleform_HashSetBase_Get_Scaleform_GFx_ASString(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_Scaleform_GFx_ASString();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_Scaleform_GFx_ASString

// @f4 0x142052a90
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All {
struct Slot
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

struct Object
{
    Slot* unknown000;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All(Object* object, const int32_t& index, uint64_t mask);

uint8_t* Scaleform_HashSetBase_GetAlt_AS3_All(Object* object, const int32_t& index)
{
    Slot* slots = object->unknown000;
    if (slots != 0)
    {
        uint64_t mask = slots->unknown008 & (uint64_t)(int64_t)index;
        int64_t slot = Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All(object, index, mask);
        if (slot >= 0)
            return slots[slot].unknown018;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All

// @f4 0x142052ad0
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_2 {
struct Slot
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010[8];
    uint8_t unknown018[8];
};

struct Object
{
    Slot* unknown000;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All(Object* object, const int32_t& index, uint64_t mask);

uint8_t* Scaleform_HashSetBase_GetAlt_AS3_All_2(Object* object, const int32_t& index)
{
    Slot* slots = object->unknown000;
    if (slots != 0)
    {
        uint64_t mask = slots->unknown008 & (uint64_t)(int64_t)index;
        int64_t slot = Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All(object, index, mask);
        if (slot >= 0)
            return slots[slot].unknown018;
    }
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_2

// @f4 0x142052b10
namespace ns_Scaleform_HashSetBase_GetAlt_u_long {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_u_long(Object* object);

Element* Scaleform_HashSetBase_GetAlt_u_long(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_u_long(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_u_long

// @f4 0x142052b40
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ASStringNode {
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

struct Map;
int64_t Scaleform_HashSetBase_findIndexCore_AS3_All(Map* map, Form* const* key, uint64_t bucket);

struct Map
{
    Entry* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ASStringNode(Form* const* key); // find

    Table* table; // 0x00
};

Entry* Map::Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ASStringNode(Form* const* key)
{
    Table* t = table;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_AS3_All(this, key, t->mask & (*key)->formID);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_ASStringNode

// @f4 0x142052b80
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_GASRefCountBase {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_GASRefCountBase(Object* object);

Element* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_GASRefCountBase(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_GASRefCountBase(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_GASRefCountBase

// @f4 0x142052bb0
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_MovieDefImpl {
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

struct Map;
int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64(Map* map, const uint64_t* key, uint64_t bucket);

struct Map
{
    Entry* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_MovieDefImpl(const uint64_t* key); // find

    Table* table; // 0x00
};

Entry* Map::Scaleform_HashSetBase_GetAlt_Scaleform_GFx_MovieDefImpl(const uint64_t* key)
{
    Table* t = table;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64(this, key, t->mask & *key);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_MovieDefImpl

// @f4 0x142052bf0
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Object_DynAttrsKey_AS3_All {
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
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Object_DynAttrsKey_AS3_All

// @f4 0x142052c60
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_3 {
// A 16-byte key, hashed and compared byte for byte.
struct HashKey
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// The item stored in the set: its key and a value.
struct HashItem
{
	HashKey m_key;  // 00
	void* m_value;            // 10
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
	unsigned __int64 m_entryCount;  // 00
	unsigned __int64 m_sizeMask;    // 08
};

// A hash set of items by key: a pointer to its table (none while empty).
struct HashSet
{
	HashTable* m_table;  // 00

	HashEntry& Entry(__int64 a_index) const { return reinterpret_cast<HashEntry*>(m_table + 1)[a_index]; }

	HashItem* Scaleform_HashSetBase_GetAlt_AS3_All_3(const HashKey& a_key) const;
};

// Finds the index of the key's entry, -1 when absent.
__int64 Scaleform_HashSetBase_findIndexAlt_AS3_All(const HashSet* a_set, const HashKey& a_key);

// Returns the item stored under the key, or none.
HashItem* HashSet::Scaleform_HashSetBase_GetAlt_AS3_All_3(const HashKey& a_key) const
{
	__int64 index = Scaleform_HashSetBase_findIndexAlt_AS3_All(this, a_key);
	if (index >= 0)
		return &Entry(index).m_item;
	return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_3

// @f4 0x142052c90
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_4 {
// src: PC_PDB_2019 0x142052c90
struct W4HashObj { char Pad[0x1c]; uint32_t HashFlags; };
struct W4KeyPart { char Pad0[0x28]; int64_t Field28; char Pad1[8]; W4HashObj* p38; };
struct W4MultiKey { W4HashObj* First; W4KeyPart* Second; };
struct W4Node40 { int64_t Next,F8,F10,F18,F20; };
struct W4Table40 { int64_t Pad0,SizeMask; char Pad1[0x10]; W4Node40 Nodes[1]; };
struct W4MultiSet { W4Table40* pTable; };
__int64 Scaleform_HashSetBase_findIndexCore_AS3_All_3(const W4MultiSet* self, const W4MultiKey* key, unsigned __int64 hash);

W4Node40* Scaleform_HashSetBase_GetAlt_AS3_All_4(W4MultiSet* self, const W4MultiKey& key) {
    W4Table40* table = self->pTable;
    if (table) {
        W4KeyPart* second = key.Second;
        uint32_t h1 = (uint32_t)second->p38->HashFlags & 0xffffffu;
        uint32_t h2 = (uint32_t)key.First->HashFlags & 0xffffffu;
        uint64_t hs = (uint32_t)((int64_t)(second->Field28 << 60) >> 60);
        uint64_t hash = (((uint64_t)(h1 << 2)) ^ hs ^ (uint64_t)h2) & (uint64_t)table->SizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_AS3_All_3(self, &key, hash);
        if (index >= 0) return &table->Nodes[index];
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_4

// @f4 0x142052d10
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
// One hashed object, referenced by the lookup.  src: reasoned name
struct HashPart
{
    char pad0[0x1C];
    unsigned int m_uiField1C;  // +0x1C
};

// The secondary key the lookup carries.  src: reasoned name
struct HashKey
{
    char pad28[0x28];
    unsigned long long m_uiField28;  // +0x28
    char pad30[0x38 - 0x30];
    HashPart* m_pField38;            // +0x38
};

// The lookup arguments.  src: reasoned name
struct HashLookup
{
    HashPart* m_pField0;  // +0x00
    HashKey* m_pField8;   // +0x08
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
struct HashMap
{
    HashTable* m_pTable;  // +0x00
};

// Finds the entry index for the lookup.  src: reasoned name
extern "C" long long Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_MultinameHash_bool_2_Key_u_int64(HashMap* aMap, HashLookup* aLookup, unsigned long long aHash);

// Looks up the value for the two-part key.
// src: reasoned name
void* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(HashMap* self, HashLookup* aLookup)
{
    HashTable* table = self->m_pTable;
    if (table != NULL)
    {
        HashPart* first = aLookup->m_pField0;
        HashKey* second = aLookup->m_pField8;

        unsigned int part1 = (second->m_pField38->m_uiField1C & 0xFFFFFFu) << 2;
        unsigned int part2 = (unsigned int)((long long)(second->m_uiField28 << 60) >> 60);
        unsigned int part3 = first->m_uiField1C & 0xFFFFFFu;
        unsigned long long hash = ((unsigned long long)part1 ^ (unsigned long long)part2 ^ (unsigned long long)part3) & table->m_uiMask;

        long long index = Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_MultinameHash_bool_2_Key_u_int64(self, aLookup, hash);
        if (index >= 0)
            return &table->m_entries[index].m_pValue;
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_MultinameHash_bool_2_Key

// @f4 0x142052d90
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode {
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

struct Map;
int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(Map* map, Form* const* key, uint64_t bucket);

struct Map
{
    Entry* Scaleform_HashSetBase_GetAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode(Form* const* key); // find

    Table* table; // 0x00
};

Entry* Map::Scaleform_HashSetBase_GetAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode(Form* const* key)
{
    Table* t = table;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(this, key, t->mask & (*key)->formID);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode

// @f4 0x142052dd0
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_5 {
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

struct Map;
int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_5(Map* map, Form* const* key, uint64_t bucket);

struct Map
{
    Entry* Scaleform_HashSetBase_GetAlt_AS3_All_5(Form* const* key); // find

    Table* table; // 0x00
};

Entry* Map::Scaleform_HashSetBase_GetAlt_AS3_All_5(Form* const* key)
{
    Table* t = table;
    if (t)
    {
        int64_t index = Scaleform_HashSetBase_findIndexCore_AS3_All_5(this, key, t->mask & (*key)->formID);
        if (index >= 0)
        {
            return &t->entries[index];
        }
    }
    return NULL;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_5

// @f4 0x142052e10
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_6 {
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

struct HashMapRef {
    void* Scaleform_HashSetBase_GetAlt_AS3_All_6(HashKey** key);
    int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_6(HashKey** key, uint64_t bucket);

    HashTable* table;
};

// Returns the value stored for key, or null.
void* HashMapRef::Scaleform_HashSetBase_GetAlt_AS3_All_6(HashKey** key) {
    HashTable* map = table;
    if (map) {
        int64_t index = Scaleform_HashSetBase_findIndexCore_AS3_All_6(key, map->mask & (*key)->hash);
        if (index >= 0) {
            return map->entries[index].value;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_All_6

// @f4 0x142052e50
namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Abc_MbiInd {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Abc_MbiInd(Object* object);

Element* Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Abc_MbiInd(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Abc_MbiInd(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_Scaleform_GFx_AS3_Abc_MbiInd

// @f4 0x142052f10
namespace ns_Scaleform_Alg_LowerBoundSliced_AS3_All {
typedef bool (*CompareFunc)(const void*, void*);

struct Cls {
    void** data;
};

extern "C" uint64_t Scaleform_Alg_LowerBoundSliced_AS3_All(Cls* self, uint64_t lo, uint64_t hi, void* ctx, CompareFunc cmp)
{
    uint64_t first = lo;
    int64_t len = static_cast<int64_t>(hi) - static_cast<int64_t>(lo);
    if (len > 0) {
        do {
            void** base = self->data;
            int64_t half = len >> 1;
            uint64_t mid = static_cast<uint64_t>(half) + first;
            if (cmp(base + mid, ctx)) {
                first = mid + 1;
                len += -1 - half;
            } else {
                len = half;
            }
        } while (len > 0);
    }
    return first;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_AS3_All

// @f4 0x142053090
namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_AS3_All {
// The object whose flags select the path.
struct Self
{
    unsigned char padB8[0xb8];
    uint32_t flags;           // 0xb8
};

extern "C" void Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(Self* self);
extern "C" int32_t Scaleform_GFx_Sprite_CheckAdvanceStatus(Self* self, char flag);

// Runs the check and either clears the failure or calls the next stage.
extern "C" void Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_AS3_All(Self* self)
{
    uint32_t flags = self->flags;
    bool first = ((flags >> 0x15) & 1) != 0;
    bool second = ((flags >> 0x16) & 1) != 0;
    int32_t result = Scaleform_GFx_Sprite_CheckAdvanceStatus(self, first && !second);
    if (result != -1)
    {
        if (result == 1)
            Scaleform_GFx_InteractiveObject_AddToOptimizedPlayList(self);
        return;
    }
    self->flags |= 0x400000;
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_ModifyOptimizedPlayListLocal_AS3_All

// @f4 0x142053100
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Object {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Object: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Object(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x142053110
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Classes_UserDefined {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Classes_UserDefined: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Class. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Class(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Classes_UserDefined(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Class(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Classes_UserDefined

// @f4 0x142053120
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLList {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLList: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLList(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLList

// @f4 0x142053130
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array {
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
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x142053160
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload m_payload;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload(a_pointer);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Array_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x142053180
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload m_payload;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload(a_pointer);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Catch

// @f4 0x1420531a0
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF {
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_ThunkFunction(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_CheckTypeTF

// @f4 0x1420531b0
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_Function {
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_Function: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_Function(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_AS3_Obj_All(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_Function

// @f4 0x1420531c0
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload m_payload;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload(a_pointer);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instance

// @f4 0x1420531e0
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload m_payload;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload(a_pointer);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x142053200
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_UserDefinedFunction {
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_UserDefinedFunction: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_UserDefinedFunction(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_FunctionBase(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_UserDefinedFunction

// @f4 0x142053210
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement {
// The 16-byte payload of a tagged value: a pointer in the first half; the second half is only meaningful for
// other kinds and is copied as it stands.
union ValuePayload
{
	struct
	{
		void* m_first;   // 00
		void* m_second;  // 08
	} m_pair;

	ValuePayload(void* a_pointer) { m_pair.m_first = a_pointer; }
};

// A tagged value: kind in the low five bits of the flags word, a bonus word, then the payload.
struct TaggedValue
{
	uint32_t               m_kind : 5;    // 00
	uint32_t               m_flags : 27;  // 00
	void*                  m_bonus;       // 08
	ValuePayload m_payload;     // 10

	void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement(void* a_pointer);
};

// Stores a pointer as a value of kind 12.
void TaggedValue::Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement(void* a_pointer)
{
	m_kind = 12;
	m_payload = ValuePayload(a_pointer);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_XMLElement

// @f4 0x1420533f0
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Catch {
struct ResourceKey
{
    void* dispatch;
    void* owner;
    uint64_t state;
    uint32_t referenceCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct KeyReference
{
    ResourceKey* key;

    void Release()
    {
        ResourceKey* retainedKey = key;
        if (--retainedKey->referenceCount == 0)
            retainedKey->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
};

struct ResourceLibrary;
struct ResourceData;
struct ResourceOwner
{
    virtual void* GetType();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetName();
    virtual KeyReference* GetKey(KeyReference* result);

    uint8_t ownerState[0xc0];
    ResourceData* resource;
};

struct ResourceRequest
{
    uint8_t requestState[0xc8];
    ResourceOwner* owner;
};

struct ResourceContext
{
    uint8_t contextState[0x30];
    ResourceLibrary* library;
};

void Scaleform_GFx_AS3_MultinameHash_Add(ResourceLibrary** library, KeyReference* key,
                   ResourceData* resource, ResourceRequest** request);

struct ResourceLoader
{
    uint8_t loaderState[0x198];
    ResourceContext* context;

    ResourceRequest** Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Catch(ResourceRequest** output, ResourceRequest* request);
};

ResourceRequest** ResourceLoader::Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Catch(ResourceRequest** output, ResourceRequest* request)
{
    ResourceContext* resourceContext = context;
    ResourceOwner* owner = request->owner;
    ResourceData* resource = owner->resource;
    ResourceRequest* entry;
    KeyReference key;
    KeyReference* resourceKey = owner->GetKey(&key);
    entry = request;
    Scaleform_GFx_AS3_MultinameHash_Add(&resourceContext->library, resourceKey, resource, &entry);
    key.Release();
    *output = request;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Catch

// @f4 0x1420534d0
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Domain {
namespace Scaleform { namespace GFx {

// src: Scaleform SDK (ASStringNode: data, manager, next, ref count)
struct ASStringNode
{
    const char* data;        // 00
    void* manager;           // 08
    ASStringNode* nextAlloc; // 10
    uint32_t refCount;       // 18

    void Release()
    {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
    static void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node) throw();
};

// src: Scaleform SDK (ASString: a ref-counted handle to an ASStringNode)
class ASString
{
public:
    ~ASString() throw() { node->Release(); }

    ASStringNode* node;
};

namespace AS3 {

class Traits;

// An AS3 object: its traits sit at +0xc8.
struct Object
{
    char unknown[0xc8];
    Traits* traits;  // c8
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
    void* ns;  // c8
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
    ObjectRef Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Domain(Object* object);

    char unknown[0x198];
    ObjectTable* table;  // 198
};

ObjectRef Owner::Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Domain(Object* object)
{
    ObjectTable* t = table;
    Traits* traits = object->traits;
    void* ns = traits->ns;
    t->Add(traits->GetName(), ns, object);
    return ObjectRef(object);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Domain

// @f4 0x142053620
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Number {
// Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Number
struct Counted {
    char pad[0x18];
    int refCount;
};

struct Inner {
    char pad[0xc8];
    void* field_c8;
};

struct Mid {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* GetThing(Counted** out);
    char pad[0xc8 - 8];
    void* field_c8;
};

struct Arg {
    char pad[0xc8];
    Mid* mid;
};

struct Sub {
    char pad[0x30];
    char table[1];
};

struct Owner {
    char pad[0x198];
    Sub* sub;
};

struct Wrap {
    Arg* p;
    Wrap(Arg* a) : p(a) {}
    Wrap(const Wrap& o) : p(o.p) {}
};
void Scaleform_GFx_AS3_MultinameHash_Add(void* table, void* a, void* b, Wrap c);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* p);

struct Out {
    Arg* arg;
};

struct Holder {
    char pad[0x198];
    Sub* sub;
    Out* Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Number(Out* out, Arg* arg);
};

Out* Holder::Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Number(Out* out, Arg* arg)
{
    Sub* s = sub;
    Mid* mid = arg->mid;
    void* fld = mid->field_c8;
    Counted* tmp;
    void* r = mid->GetThing(&tmp);
    Scaleform_GFx_AS3_MultinameHash_Add(s->table, r, fld, Wrap(arg));
    Counted* t = tmp;
    if (--t->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(t);
    out->arg = arg;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_Number

// @f4 0x142053850
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String {
struct Owner;

// Scaleform_GFx_AS3_MultinameHash_Add and Scaleform_GFx_ASStringNode_ReleaseNode are engine helpers bound by address in the symbol map.
void Scaleform_GFx_AS3_MultinameHash_Add(void* a1, void* a2, void* a3, Owner** a4);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* a1);

// A handle whose lifetime is tracked by a reference count at offset 0x18.
struct RefCounted {
    char reserved[0x18];
    uint32_t refCount;
};

// An interface whose fifth virtual slot hands out a reference-counted handle and
// returns an auxiliary context pointer.  src: vtable layout at the call site.
struct HandleProvider {
    virtual void unused0() = 0;
    virtual void unused1() = 0;
    virtual void unused2() = 0;
    virtual void unused3() = 0;
    virtual void* acquire(RefCounted** out) = 0;

    char reserved[0xc0];
    void* sibling;
};

// The owner object referenced by the third argument.
struct Owner {
    char reserved[0xc8];
    HandleProvider* provider;
};

// The sub-object of the first argument's node whose address is handed onward.
struct Node {
    char reserved[0x30];
    char entry[8];
};

struct Self {
    char reserved[0x198];
    Node* node;
};

// Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String: name kept at the bound address; real name unknown (Q9).
Owner** Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String(Self* self, Owner** out, Owner* value) {
    Node* node = self->node;
    HandleProvider* provider = value->provider;
    void* sibling = provider->sibling;
    Owner* slot;
    RefCounted* ref;
    void* context = provider->acquire(&ref);
    slot = value;
    Scaleform_GFx_AS3_MultinameHash_Add(&node->entry, context, sibling, &slot);
    RefCounted* doomed = ref;
    if (--doomed->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(doomed);
    *out = value;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String

// @f4 0x1420539a0
namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint {
struct ResourceKey
{
    void* dispatch;
    void* owner;
    uint64_t state;
    uint32_t referenceCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct KeyReference
{
    ResourceKey* key;

    void Release()
    {
        ResourceKey* retainedKey = key;
        if (--retainedKey->referenceCount == 0)
            retainedKey->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
};

struct ResourceLibrary;
struct ResourceData;
struct ResourceOwner
{
    virtual void* GetType();
    virtual void AddRef();
    virtual void Release();
    virtual void* GetName();
    virtual KeyReference* GetKey(KeyReference* result);

    uint8_t ownerState[0xc0];
    ResourceData* resource;
};

struct ResourceRequest
{
    uint8_t requestState[0xc8];
    ResourceOwner* owner;
};

struct ResourceContext
{
    uint8_t contextState[0x30];
    ResourceLibrary* library;
};

void Scaleform_GFx_AS3_MultinameHash_Add(ResourceLibrary** library, KeyReference* key,
                   ResourceData* resource, ResourceRequest** request);

struct ResourceLoader
{
    uint8_t loaderState[0x198];
    ResourceContext* context;

    ResourceRequest** Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint(ResourceRequest** output, ResourceRequest* request);
};

ResourceRequest** ResourceLoader::Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint(ResourceRequest** output, ResourceRequest* request)
{
    ResourceContext* resourceContext = context;
    ResourceOwner* owner = request->owner;
    ResourceData* resource = owner->resource;
    ResourceRequest* entry;
    KeyReference key;
    KeyReference* resourceKey = owner->GetKey(&key);
    entry = request;
    Scaleform_GFx_AS3_MultinameHash_Add(&resourceContext->library, resourceKey, resource, &entry);
    key.Release();
    *output = request;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_PrepareClassTraits_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint

// @f4 0x142053c30
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_AS3_GASRefCountBase {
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
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_AS3_GASRefCountBase

// @f4 0x142053e60
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_AS3_Object_DynAttrsKey {
// src: PC_PDB_2019 0x142053e60
// Removes the node with a matching key from a dynamic-attribute hash set: finds the
// key's bucket, follows the collision chain and moves a chained node into a freed slot.

extern "C" void Scaleform_HashNode_dtor_AS3_All_2(void* pnode);                    // ~HashNode<DynAttrsKey, Value, HashFunctor>
extern "C" void Scaleform_HashNode_ctor_AS3_All_3(void* pnode, const void* psrc);  // HashNode<...>(const HashNode&)

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Interned string node; the cached hash word lives at +0x1c.
class ASStringNode
{
public:
    char            Text[0x1c];
    unsigned int    HashCode;
};

// Handle to an interned string node.
class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashCode & 0xffffff; }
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
        Scaleform_HashNode_ctor_AS3_All_3(&Value, &e.Value);
    }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

    void Clear()
    {
        Scaleform_HashNode_dtor_AS3_All_2(&Value);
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

void Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_AS3_Object_DynAttrsKey(Scaleform::DynAttrsSet* self, const Scaleform::GFx::AS3::DynAttrsKey& key)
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
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_AS3_Object_DynAttrsKey

// @f4 0x142053f70
namespace ns_Scaleform_HashSetBase_RemoveAlt_AS3_All {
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
                        void* unk30;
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
                void Scaleform_HashsetCachedNodeEntry_Clear_AS3_All_2();
                // HashsetCachedNodeEntry(const HashsetCachedNodeEntry&)
                void Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8(const Entry& e);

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

                void Scaleform_HashSetBase_RemoveAlt_AS3_All(const Key& key);

                TableType* pTable;
            };

            // src: PC_PDB_2019 0x142053f70 (HashSetBase<...MultinameHash<Traits*,329>::Key...>::RemoveAlt<Key>)
            void HashSet::Scaleform_HashSetBase_RemoveAlt_AS3_All(const Key& key)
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
                        e->Scaleform_HashsetCachedNodeEntry_Clear_AS3_All_2();
                        e->Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8(*enext);
                        e = enext;
                    }
                }
                else
                {
                    E(prevIndex).NextInChain = e->NextInChain;
                }

                e->Scaleform_HashsetCachedNodeEntry_Clear_AS3_All_2();
                pTable->EntryCount--;
            }
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_AS3_All

// @f4 0x142054090
namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_ASString {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct ASString {
    ASStringNode* pNode;
    __forceinline ASString(const ASString& o) : pNode(o.pNode) { ++pNode->refCount; }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->refCount == 0) { Scaleform_GFx_ASStringNode_ReleaseNode(n); }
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
    __forceinline uintptr_t GetCachedHash(uintptr_t mask) const { return Value.First.pNode->hashFlags & mask; }
    __forceinline void Clear() {
        Value.~HashNode();
        NextInChain = -2;
    }
};

struct TableType { uintptr_t EntryCount; uintptr_t SizeMask; };

struct HashSetBase {
    TableType* pTable;
    __forceinline Entry& E(uintptr_t i) { return *(((Entry*)(pTable + 1)) + i); }
    void RemoveAlt(const ASString& key);
};

// src: PC_PDB_2019 0x142054090
void HashSetBase::RemoveAlt(const ASString& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = key.pNode->hashFlags;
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
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Scaleform_GFx_ASString

// @f4 0x1420541b0
namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_GFx_ASStringNode {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

struct ASStringNode {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint32_t refCount;
    uint32_t hashFlags;

    void AddRef() {
        refCount++;
    }

    void Release() {
        if (--refCount == 0) {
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
        return key.pObject->hashFlags;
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

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_2(const HashSetBase* self, ASStringNode* const& key, uint64_t hashValue);
extern "C" void Scaleform_HashSetBase_add_void_Scaleform_GFx_ASStringNode_u_int64(HashSetBase* self, void* pmemAddr, ASStringNode* const& key, uint64_t hashValue);

void HashSetBase::Set(void* pmemAddr, ASStringNode* const& key)
{
    uint64_t hashValue = ASStringNodePtrHashFunc()(key);
    TableType* table = pTable;
    int64_t index = -1;
    if (table != 0) {
        index = ns_Scaleform_HashSetBase_Set_void_Scaleform_GFx_ASStringNode::Scaleform_HashSetBase_findIndexCore_AS3_All_2(this, key, hashValue & table->sizeMask);
    }
    if (index >= 0) {
        table->entries[index].value = key;
    } else {
        ns_Scaleform_HashSetBase_Set_void_Scaleform_GFx_ASStringNode::Scaleform_HashSetBase_add_void_Scaleform_GFx_ASStringNode_u_int64(this, pmemAddr, key, hashValue);
    }
}
}   // namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_GFx_ASStringNode

// @f4 0x142054280
namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_GFx_AS3_Object {
// Scaleform-style hash set Set(): hashes the key with an SDBM fixed-size hash,
// overwrites the matching entry if present, otherwise adds a new entry.

struct RefCountedObject
{
    void* vtable;
    void* unk08;
    void* unk10;
    unsigned long long unk18;
    unsigned int refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8FBFFFFF; }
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
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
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

struct HashTable
{
    unsigned long long entryCount;
    unsigned long long sizeMask;

    HashEntry& E(unsigned long long i) { return reinterpret_cast<HashEntry*>(this + 1)[i]; }
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(ObjectPtr* slot, RefCountedObject* object);

struct ObjectHashSet
{
    HashTable* table;

    HashEntry& E(unsigned long long index) const { return table->E(index); }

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

    void Scaleform_HashSetBase_add_void_Scaleform_GFx_AS3_Object_u_int64(void* heapAddr, const ObjectPtr& key, unsigned long long hashValue);
    void Scaleform_HashSetBase_Set_void_Scaleform_GFx_AS3_Object(void* heapAddr, const ObjectPtr& key);
};

void ObjectHashSet::Scaleform_HashSetBase_Set_void_Scaleform_GFx_AS3_Object(void* heapAddr, const ObjectPtr& key)
{
    unsigned long long hashValue = ObjectPtrHash()(key);
    long long index = -1;
    if (table != 0)
        index = FindIndexCore(key, hashValue & table->sizeMask);
    if (index >= 0)
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_SetPtr(&E(index).value, key.object);
    else
        Scaleform_HashSetBase_add_void_Scaleform_GFx_AS3_Object_u_int64(heapAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_void_Scaleform_GFx_AS3_Object

// @f4 0x1420543a0
namespace ns_Scaleform_HashSetBase_Set_AS3_All {
struct ASStringNode
{
    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    void Scaleform_GFx_ASStringNode_ReleaseNode();   // ReleaseNode

    char pad00[0x18];
    int32_t refCount;       // 0x18
    uint32_t hashFlags;     // 0x1c
};

struct Value_1420543a0
{
    Value_1420543a0& Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(const Value_1420543a0& source);   // Assign

    char data[0x20];
};

// Object::DynAttrsKey
struct DynAttrsKey_1420543a0
{
    uint32_t ns;                        // 0x00
    ASStringNode* name;       // 0x08
};

// HashNode<DynAttrsKey, Value>::NodeRef
struct NodeRef_1420543a0
{
    const DynAttrsKey_1420543a0* pFirst;
    const Value_1420543a0* pSecond;
};

struct Entry
{
    bool IsEmpty() const { return nextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }

    int64_t nextInChain;                // 0x00
    uint64_t hashValue;                 // 0x08
    DynAttrsKey_1420543a0 key;          // 0x10
    Value_1420543a0 value;              // 0x20
};

struct TableType
{
    uint64_t entryCount;                // 0x00
    uint64_t sizeMask;                  // 0x08
    Entry entries[1];         // 0x10
};

class HashSet
{
public:
    Entry& E(uint64_t index) const { return pTable->entries[index]; }
    void Scaleform_HashSetBase_add_AS3_All_18(void* pmemAddr, const NodeRef_1420543a0& key, uint64_t hashValue);   // add
    void Scaleform_HashSetBase_Set_AS3_All(void* pmemAddr, const NodeRef_1420543a0& key);                          // Set

    int64_t FindIndex(const ASStringNode* name, uint64_t hashValue) const
    {
        uint64_t index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->key.name == name)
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

void HashSet::Scaleform_HashSetBase_Set_AS3_All(void* pmemAddr, const NodeRef_1420543a0& key)
{
    const DynAttrsKey_1420543a0* k = key.pFirst;
    ASStringNode* name = k->name;
    uint64_t hashValue = name->hashFlags & 0xffffff;
    if (pTable)
    {
        int64_t index = FindIndex(name, hashValue & pTable->sizeMask);
        if (index >= 0)
        {
            Entry& entry = E(index);
            entry.key.ns = k->ns;
            ASStringNode* newName = k->name;
            newName->AddRef();
            entry.key.name->Release();
            entry.key.name = newName;
            entry.value.Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(*key.pSecond);
            return;
        }
    }
    Scaleform_HashSetBase_add_AS3_All_18(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_AS3_All

// @f4 0x142054490
namespace ns_Scaleform_HashSetBase_Set_AS3_All_2 {
struct ASStringNode {
    uint32_t u00, u04, u08, u0c, u10, u14, u18;
    uint32_t hashFlags;
};
struct Namespace {
    uint64_t u00, u08, u10, u18, u20;
    int64_t kind : 4;
    uint64_t u30;
    ASStringNode* uri;
};
struct Key {
    ASStringNode* name;
    Namespace* ns;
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
int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_4(const void* self, const NodeRef& key, uint64_t hash);
void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(Key* dst, const Key* src);
void Scaleform_HashSetBase_add_AS3_All_20(void* self, void* pmemAddr, const NodeRef& key, uint64_t hash);
}
struct HashSet {
    Table* pTable;
    void Set(void* pmemAddr, const NodeRef& key);
};
// src: PC_PDB_2019 0x142054490
void HashSet::Set(void* pmemAddr, const NodeRef& key) {
    const Key* k = key.pFirst;
    Namespace* ns = k->ns;
    uint32_t h1 = static_cast<uint32_t>(ns->kind);
    uint32_t h2 = (ns->uri->hashFlags & 0xffffffU) << 2;
    uint32_t h3 = k->name->hashFlags & 0xffffffU;
    uint64_t hashValue = static_cast<uint64_t>(h1) ^ static_cast<uint64_t>(h2) ^ static_cast<uint64_t>(h3);
    Table* tbl = pTable;
    if (tbl != 0) {
        int64_t index = Scaleform_HashSetBase_findIndexCore_AS3_All_4(this, key, hashValue & tbl->sizeMask);
        if (index >= 0) {
            Entry& e = tbl->entries[index];
            Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(&e.first, k);
            e.second = *key.pSecond;
            return;
        }
    }
    Scaleform_HashSetBase_add_AS3_All_20(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_AS3_All_2

// @f4 0x142054580
namespace ns_Scaleform_HashSetBase_Set_AS3_All_3 {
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
}   // namespace ns_Scaleform_HashSetBase_Set_AS3_All_3

// @f4 0x142054630
namespace ns_Scaleform_HashSetBase_Set_AS3_All_4 {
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
}   // namespace ns_Scaleform_HashSetBase_Set_AS3_All_4

// @f4 0x1420546f0
namespace ns_Scaleform_HashSetBase_Set_AS3_All_5 {
struct SPtr { void* pObject; };
struct Entry {
    int64_t nextInChain;
    uint64_t cachedHash;
    SPtr value;
};
struct Table { uint64_t entryCount; uint64_t sizeMask; Entry entries[1]; };
extern "C" {
void Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4(SPtr* dst, const SPtr& src);
void Scaleform_HashSetBase_add_AS3_All_26(void* self, void* pmemAddr, const SPtr& key, uint64_t hash);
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
struct HashSet {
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
void HashSet::Set(void* pmemAddr, const SPtr& key) {
    uint64_t hashValue = FixedHash8(&key);
    if (pTable != 0) {
        int64_t index = FindIndexCore(key, hashValue & pTable->sizeMask);
        if (index >= 0) {
            Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4(&pTable->entries[index].value, key);
            return;
        }
    }
    Scaleform_HashSetBase_add_AS3_All_26(this, pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_AS3_All_5

// @f4 0x1420547c0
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

// @f4 0x142054810
namespace ns_Scaleform_GFx_AS3_ToType_long {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern unsigned char Scaleform_GFx_AS3_ToType_long_tmp[];

uint8_t* Scaleform_GFx_AS3_Value_Convert2Int32(void* object, uint32_t* result, uint32_t* out);
void Scaleform_GFx_AS3_Value_SetSInt32(void* object, uint32_t value);

uint8_t* Scaleform_GFx_AS3_ToType_long(Object* object, uint8_t* flag)
{
    int success = 0;
    uint32_t result = 0;
    uint32_t out;

    if (*flag != 0)
    {
        uint8_t* status = Scaleform_GFx_AS3_Value_Convert2Int32(object, &result, &out);
        if (*status != 0)
        {
            Scaleform_GFx_AS3_Value_SetSInt32(object, out);
            success = 1;
        }
    }

    *flag = success;
    return *flag ? &object->unknown010 : Scaleform_GFx_AS3_ToType_long_tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_ToType_long

// @f4 0x142054880
namespace ns_Scaleform_GFx_AS3_ToType_unsigned_long {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern unsigned char Scaleform_GFx_AS3_ToType_unsigned_long_tmp[];

uint8_t* Scaleform_GFx_AS3_Value_Convert2UInt32(void* object, uint32_t* result, uint32_t* out);
void Scaleform_GFx_AS3_Value_SetUInt32(void* object, uint32_t value);

uint8_t* Scaleform_GFx_AS3_ToType_unsigned_long(Object* object, uint8_t* flag)
{
    int success = 0;
    uint32_t result = 0;
    uint32_t out;

    if (*flag != 0)
    {
        uint8_t* status = Scaleform_GFx_AS3_Value_Convert2UInt32(object, &result, &out);
        if (*status != 0)
        {
            Scaleform_GFx_AS3_Value_SetUInt32(object, out);
            success = 1;
        }
    }

    *flag = success;
    return *flag ? &object->unknown010 : Scaleform_GFx_AS3_ToType_unsigned_long_tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_ToType_unsigned_long

// @f4 0x1420548f0
namespace ns_Scaleform_GFx_AS3_ToType_double {
struct Result_Scaleform_GFx_AS3_ToType_double {
    uint32_t valid;
};

extern "C" uint8_t Scaleform_GFx_AS3_ToType_double_tmp[];

struct Owner_Scaleform_GFx_AS3_ToType_double {
    void* vtable;
    void* head;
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
}   // namespace ns_Scaleform_GFx_AS3_ToType_double

// @f4 0x142054970
namespace ns_Scaleform_GFx_AS3_ToType_bool {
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
}   // namespace ns_Scaleform_GFx_AS3_ToType_bool

// @f4 0x1420549d0
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_ASStringNode_u_int64_AS3_All {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct Ptr {
    ASStringNode* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(ASStringNode* p) {
        if (p) { ++p->refCount; }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        ASStringNode* p = pObject;
        if (p && --p->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        ASStringNode* old = pObject;
        if (old && --old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(ASStringNode* p) {
        if (p) { ++p->refCount; }
        ASStringNode* old = pObject;
        if (old && --old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = p;
        return *this;
    }
};

struct Entry {
    intptr_t NextInChain;
    Ptr Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template<class K>
    __forceinline Entry(const K& k, intptr_t next) : NextInChain(next), Value(k) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, ASStringNode* const& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_14(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x1420549d0
void HashSetBase::add(void* pmemAddr, ASStringNode* const& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_14(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_14(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) Entry(Ptr(key), -1);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry* blankEntry = &E((uintptr_t)blankIndex);
        if ((naturalEntry->Value.pObject->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.pObject->hashFlags & pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_ASStringNode_u_int64_AS3_All

// @f4 0x142054ba0
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_AS3_Object_u_int64 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_AS3_All_15(void* self, void* pmemAddr, size_t newSize);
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
        Scaleform_HashSetBase_setRawCapacity_AS3_All_15(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_15(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_AS3_Object_u_int64

// @f4 0x142054d80
namespace ns_Scaleform_HashSetBase_add_AS3_All_3 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_AS3_All(void* self, void* pmemAddr);
void __fastcall Scaleform_AutoPtr_operator_assign_AS3_All_4(void* dst, const void* src);
}

namespace Scaleform {

struct AutoPtr_142054d80 {
    void* pObject;
    mutable bool Owner;
    AutoPtr_142054d80(const AutoPtr_142054d80& o) : pObject(0) {
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void Construct(const AutoPtr_142054d80& o) {
        pObject = 0;
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void operator=(const AutoPtr_142054d80& o) {
        Scaleform_AutoPtr_operator_assign_AS3_All_4(this, &o);
    }
};

struct HashNode {
    int32_t First;
    AutoPtr_142054d80 Second;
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
    Scaleform_HashSetBase_CheckExpand_AS3_All(this, pmemAddr);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_3

// @f4 0x142054f10
namespace ns_Scaleform_HashSetBase_add_AS3_All_4 {
struct RefCounted {
    unsigned long long field_00;
    unsigned long long field_08;
    unsigned long long field_10;
    unsigned long long field_18;
    unsigned int refCount;
};

struct Value {
    int number;
    RefCounted* object;
};

struct Entry {
    unsigned long long next;
    unsigned long long key;
    Value value;
};

struct TableData {
    unsigned long long counter;
    unsigned long long mask;
    Entry entries[1];
};

struct Table {
    TableData* data;
};

void Scaleform_HashSetBase_CheckExpand_AS3_All_2(Table* table);
void Scaleform_HashNode_operator_assign_AS3_All_2(Value* destination, const Value* source);

inline void CopyValue(Value* destination, const Value* source)
{
    destination->number = source->number;
    destination->object = source->object;
    if (destination->object)
        destination->object->refCount = (destination->object->refCount + 1) & 0x8FBFFFFF;
}

// Inserts a value at the bucket for an index, relocating the occupant to a free slot when needed.
void Scaleform_HashSetBase_add_AS3_All_3(Table* table, void* unused, Value* value, unsigned long long index)
{
    Scaleform_HashSetBase_CheckExpand_AS3_All_2(table);
    index &= table->data->mask;
    ++table->data->counter;
    TableData* data = table->data;
    Entry* node = &data->entries[index];
    unsigned long long next = node->next;
    if (next == 0xFFFFFFFFFFFFFFFEull) {
        node->next = 0xFFFFFFFFFFFFFFFFull;
        CopyValue(&node->value, value);
    } else {
        unsigned long long mask = data->mask;
        unsigned long long freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (data->entries[freeIndex].next != 0xFFFFFFFFFFFFFFFEull);
        Entry* freeSlot = &data->entries[freeIndex];
        if (node->key == index) {
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            Scaleform_HashNode_operator_assign_AS3_All_2(&node->value, value);
            node->next = freeIndex;
        } else {
            Entry* previous = &data->entries[node->key];
            while (previous->next != index)
                previous = &data->entries[previous->next];
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            previous->next = freeIndex;
            Scaleform_HashNode_operator_assign_AS3_All_2(&node->value, value);
            node->next = 0xFFFFFFFFFFFFFFFFull;
        }
    }
    node->key = index;
}
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_4

// @f4 0x142055090
namespace ns_Scaleform_HashSetBase_add_AS3_All_5 {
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

struct AS3StringSetNode
{
    ASStringNode* First;
    __int64 Second;
};

struct AS3StringSetEntry
{
    unsigned __int64 HashKey;
    AS3StringSetNode Value;
};

struct AS3StringSetTable
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    AS3StringSetEntry Entries[1];
};

struct AS3StringSet
{
    AS3StringSetTable* pTable;
};

const unsigned __int64 kEmptyHashKey = (unsigned __int64)-2;
const unsigned __int64 kLastHashKey = (unsigned __int64)-1;

void Scaleform_HashSetBase_CheckExpand_AS3_All_3(AS3StringSet* set, const void* pmemAddr);  // HashSetBase::CheckExpand  // src: PDB 1.10.155

// Scaleform::HashSetBase<...>::add  // src: PDB 1.10.155
void Scaleform_HashSetBase_add_AS3_All_4(AS3StringSet* set, const void* pmemAddr, const AS3StringSetNode* key,
                   unsigned __int64 hashValue)
{
    Scaleform_HashSetBase_CheckExpand_AS3_All_3(set, pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_5

// @f4 0x1420551d0
namespace ns_Scaleform_HashSetBase_add_AS3_All_6 {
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_6

// @f4 0x142055310
namespace ns_Scaleform_HashSetBase_add_AS3_All_7 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_AS3_All_5(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_GFx_Resource_Release(void* p);
void* __fastcall Scaleform_HashsetNodeEntry_ctor_AS3_All_7(void* dst, const void* src);
}

namespace Scaleform {

struct Val {
    void* pObject;
    uint32_t Flags;
    void Construct(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
    }
    void operator=(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        if (pObject) {
            Scaleform_GFx_Resource_Release(pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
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
        Scaleform_HashsetNodeEntry_ctor_AS3_All_7(this, &o);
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
    Scaleform_HashSetBase_CheckExpand_AS3_All_5(this, pmemAddr);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_7

// @f4 0x142055630
namespace ns_Scaleform_HashSetBase_add_AS3_All_9 {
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

extern "C" void Scaleform_HashSetBase_CheckExpand_AS3_All_7(Scaleform::HashSetBase* set, void* pmemAddr);  // HashSetBase::CheckExpand  // src: PDB 1.10.155
extern "C" void Scaleform_HashNode_operator_assign_AS3_All_8(Scaleform::HashNode* dst, const Scaleform::HashNode& src);  // HashNode::operator=  // src: PDB 1.10.155

// Scaleform::HashSetBase<...>::add  // src: PC_PDB_2019 0x142055630
void Scaleform_HashSetBase_add_AS3_All_6(Scaleform::HashSetBase* self, void* pmemAddr,
                   const Scaleform::HashNode& key, unsigned __int64 hashValue)
{
    Scaleform_HashSetBase_CheckExpand_AS3_All_7(self, pmemAddr);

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
            Scaleform_HashNode_operator_assign_AS3_All_8((Scaleform::HashNode*)&v10[2], key);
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
            Scaleform_HashNode_operator_assign_AS3_All_8((Scaleform::HashNode*)&v10[2], key);
            v10[0] = (unsigned __int64)-1;
        }
    }
    v10[1] = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_9

// @f4 0x1420557e0
namespace ns_Scaleform_HashSetBase_add_AS3_All_10 {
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
    GCPtr Object;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    uint64_t Second;

    void operator=(const HashNode& src)
    {
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(&First, &src.First);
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

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_CheckExpand_AS3_All_8(HashSet* self, void* pmemAddr);   // HashSetBase::checkExpand

void Scaleform_HashSetBase_add_AS3_All_7(HashSet* self, void* pmemAddr, const HashNode& key, uint64_t hashValue)
{
    Scaleform_HashSetBase_CheckExpand_AS3_All_8(self, pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_10

// @f4 0x1420559b0
namespace ns_Scaleform_HashSetBase_add_AS3_All_11 {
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
    GCPtr Object;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

struct HashNode {
    KeyValue First;
    bool Second;

    void operator=(const HashNode& src)
    {
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(&First, &src.First);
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

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_CheckExpand_AS3_All_9(HashSet* self, void* pmemAddr);   // HashSetBase::checkExpand

void Scaleform_HashSetBase_add_AS3_All_8(HashSet* self, void* pmemAddr, const HashNode& key, uint64_t hashValue)
{
    Scaleform_HashSetBase_CheckExpand_AS3_All_9(self, pmemAddr);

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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_11

// @f4 0x142055b80
namespace ns_Scaleform_HashSetBase_add_AS3_All_12 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct Ptr {
    ASStringNode* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(ASStringNode* p) {
        if (p) { ++p->refCount; }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        ASStringNode* p = pObject;
        if (p && --p->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        ASStringNode* old = pObject;
        if (old && --old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(ASStringNode* p) {
        if (p) { ++p->refCount; }
        ASStringNode* old = pObject;
        if (old && --old->refCount == 0) {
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

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const HashNode& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_10(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142055b80
void HashSetBase::add(void* pmemAddr, const HashNode& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_10(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_10(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
        if ((naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_12

// @f4 0x142055d70
namespace ns_Scaleform_HashSetBase_add_AS3_All_13 {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_AS3_All_11(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_142055d70 {
    ASStringNode* pNode;
    ASString_142055d70(const ASString_142055d70& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_142055d70& o) {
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
    ASString_142055d70 First;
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
    Scaleform_HashSetBase_CheckExpand_AS3_All_11(this, pmemAddr);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_13

// @f4 0x142056060
namespace ns_Scaleform_HashSetBase_add_AS3_All_15 {
struct RefCounted {
    unsigned long long field_00;
    unsigned long long field_08;
    unsigned long long field_10;
    unsigned long long field_18;
    unsigned int refCount;
};

struct Value {
    int number;
    RefCounted* object;
};

struct Entry {
    unsigned long long next;
    unsigned long long key;
    Value value;
};

struct TableData {
    unsigned long long counter;
    unsigned long long mask;
    Entry entries[1];
};

struct Table {
    TableData* data;
};

void Scaleform_HashSetBase_CheckExpand_AS3_All_13(Table* table);
void Scaleform_HashNode_operator_assign_AS3_All_20(Value* destination, const Value* source);

inline void CopyValue(Value* destination, const Value* source)
{
    destination->number = source->number;
    destination->object = source->object;
    if (destination->object)
        destination->object->refCount = (destination->object->refCount + 1) & 0x8FBFFFFF;
}

// Inserts a value at the bucket for an index, relocating the occupant to a free slot when needed.
void Scaleform_HashSetBase_add_AS3_All_12(Table* table, void* unused, Value* value, unsigned long long index)
{
    Scaleform_HashSetBase_CheckExpand_AS3_All_13(table);
    index &= table->data->mask;
    ++table->data->counter;
    TableData* data = table->data;
    Entry* node = &data->entries[index];
    unsigned long long next = node->next;
    if (next == 0xFFFFFFFFFFFFFFFEull) {
        node->next = 0xFFFFFFFFFFFFFFFFull;
        CopyValue(&node->value, value);
    } else {
        unsigned long long mask = data->mask;
        unsigned long long freeIndex = index;
        do {
            freeIndex = (freeIndex + 1) & mask;
        } while (data->entries[freeIndex].next != 0xFFFFFFFFFFFFFFFEull);
        Entry* freeSlot = &data->entries[freeIndex];
        if (node->key == index) {
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            Scaleform_HashNode_operator_assign_AS3_All_20(&node->value, value);
            node->next = freeIndex;
        } else {
            Entry* previous = &data->entries[node->key];
            while (previous->next != index)
                previous = &data->entries[previous->next];
            if (freeSlot) {
                freeSlot->next = next;
                freeSlot->key = node->key;
                CopyValue(&freeSlot->value, &node->value);
            }
            previous->next = freeIndex;
            Scaleform_HashNode_operator_assign_AS3_All_20(&node->value, value);
            node->next = 0xFFFFFFFFFFFFFFFFull;
        }
    }
    node->key = index;
}
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_15

// @f4 0x1420561e0
namespace ns_Scaleform_HashSetBase_add_AS3_All_16 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_AS3_All(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_AutoPtr_operator_assign_AS3_All_4(void* dst, const void* src);
}

namespace Scaleform {

struct AutoPtr_1420561e0 {
    void* pObject;
    mutable bool Owner;
    AutoPtr_1420561e0(const AutoPtr_1420561e0& o) : pObject(0) {
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void Construct(const AutoPtr_1420561e0& o) {
        pObject = 0;
        Owner = o.Owner;
        void* p = o.pObject;
        o.Owner = false;
        pObject = p;
    }
    void operator=(const AutoPtr_1420561e0& o) {
        Scaleform_AutoPtr_operator_assign_AS3_All_4(this, &o);
    }
};

struct NodeRef {
    const int32_t* pFirst;
    const AutoPtr_1420561e0* pSecond;
};
struct HashNode {
    int32_t First;
    AutoPtr_1420561e0 Second;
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
        Scaleform_HashSetBase_setRawCapacity_AS3_All(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_16

// @f4 0x1420563b0
namespace ns_Scaleform_HashSetBase_add_AS3_All_17 {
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_17

// @f4 0x142056570
namespace ns_Scaleform_HashSetBase_add_AS3_All_18 {
extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_3(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct ASStringNode_142056570 {
    uint8_t pad00[0x1c];
    uint32_t HashFlags;
};

struct NodeRef {
    ASStringNode_142056570* const* pFirst;
    int64_t const* pSecond;
};

struct HashNode {
    ASStringNode_142056570* First;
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
        Scaleform_HashSetBase_setRawCapacity_AS3_All_3(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_3(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_18

// @f4 0x142056700
namespace ns_Scaleform_HashSetBase_add_AS3_All_19 {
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_19

// @f4 0x142056890
namespace ns_Scaleform_HashSetBase_add_AS3_All_20 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_AS3_All_5(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_GFx_Resource_Release(void* p);
void* __fastcall Scaleform_HashsetNodeEntry_ctor_AS3_All_7(void* dst, const void* src);
}

namespace Scaleform {

struct Val {
    void* pObject;
    uint32_t Flags;
    void Construct(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
    }
    void operator=(const Val& src) {
        if (src.pObject) {
            Scaleform_GFx_Resource_AddRef(src.pObject);
        }
        if (pObject) {
            Scaleform_GFx_Resource_Release(pObject);
        }
        pObject = src.pObject;
        Flags = src.Flags;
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
        Scaleform_HashsetNodeEntry_ctor_AS3_All_7(this, &o);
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
        Scaleform_HashSetBase_setRawCapacity_AS3_All_5(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_5(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_20

// @f4 0x142056a60
namespace ns_Scaleform_HashSetBase_add_AS3_All_21 {
struct ASStringNode
{
    unsigned char pad[0x18];
    int RefCount;
};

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

struct HashSet
{
    Bucket* pTable;
};

extern "C"
{
    void Scaleform_HashSetBase_setRawCapacity_AS3_All_6(HashSet* self, void* pmemAddr, unsigned __int64 newCapacity);
    void Scaleform_HashNode_ctor_AS3_All_4(void* dest, const NodeRef* key);
    void Scaleform_HashNode_ctor_AS3_All_3(void* dest, const DynAttrsKey* src);
    void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void* value, const unsigned __int64* src);
    void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);
}

void Scaleform_HashSetBase_add_AS3_All_18(HashSet* self, void* pmemAddr, const NodeRef& key, unsigned __int64 hashValue)
{
    Bucket* pTable = self->pTable;
    if (pTable == nullptr)
    {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_6(self, pmemAddr, 8);
    }
    else
    {
        unsigned __int64 sizeMask = pTable->SizeMask;
        if (5 * pTable->EntryCount <= 4 * sizeMask + 4)
        {
        }
        else
        {
            Scaleform_HashSetBase_setRawCapacity_AS3_All_6(self, pmemAddr, 2 * sizeMask + 2);
        }
    }

    hashValue &= self->pTable->SizeMask;
    ++self->pTable->EntryCount;
    Bucket* table = self->pTable;
    unsigned __int64 oldLink = table[hashValue].Link;

    if (oldLink == (unsigned __int64)-2)
    {
        table[hashValue].Link = (unsigned __int64)-1;
        Scaleform_HashNode_ctor_AS3_All_4(&table[hashValue].Key, &key);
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
            Scaleform_HashNode_ctor_AS3_All_3(freeEntry + 2, &table[hashValue].Key);
        }
        const DynAttrsKey* pFirst = key.pFirst;
        table[hashValue].Key.Flags = pFirst->Flags;
        ASStringNode* pNode = pFirst->pNode;
        ++pNode->RefCount;
        ASStringNode* oldNode = table[hashValue].Key.pNode;
        if (--oldNode->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
        table[hashValue].Key.pNode = pNode;
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(table[hashValue].Value, key.pSecond);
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
            Scaleform_HashNode_ctor_AS3_All_3(freeEntry + 2, &table[hashValue].Key);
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
        Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(table[hashValue].Value, key.pSecond);
        table[hashValue].Link = (unsigned __int64)-1;
        table[hashValue].Hash = hashValue;
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_21

// @f4 0x142056c30
namespace ns_Scaleform_HashSetBase_add_AS3_All_22 {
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

struct KeyPair {
    uint64_t a;
    uint64_t b;
};

struct HashNode;
extern void Scaleform_HashNode_operator_assign_AS3_All_9(HashNode* self, const void* src);    // HashNode::operator=(const NodeRef&)

struct HashNode {
    KeyPair First;
    GCPtr Second;

    struct NodeRef {
        const KeyPair* pFirst;
        const GCPtr* pSecond;
    };

    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src) { Scaleform_HashNode_operator_assign_AS3_All_9(this, &src); }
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

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_7(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_AS3_All_19(HashSet* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_7(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_7(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_22

// @f4 0x142056e20
namespace ns_Scaleform_HashSetBase_add_AS3_All_23 {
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
    GCPtr Object;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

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
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_AS3_All(&First, src.pFirst);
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

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_8(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_AS3_All_20(HashSet* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_8(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_8(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_23

// @f4 0x142057030
namespace ns_Scaleform_HashSetBase_add_AS3_All_24 {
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
    GCPtr Object;
};

extern void Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(KeyValue* dst, const KeyValue* src);    // KeyValue::operator=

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
        Scaleform_GFx_AS3_MultinameHash_Key_operator_assign_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(&First, src.pFirst);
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

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_9(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_AS3_All_21(HashSet* self, void* pmemAddr, const HashNode::NodeRef& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_9(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_9(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_24

// @f4 0x142057240
namespace ns_Scaleform_HashSetBase_add_AS3_All_25 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t refCount;
    uint32_t hashFlags;
};

struct Ptr {
    ASStringNode* pObject;
    __forceinline Ptr() {}
    __forceinline Ptr(ASStringNode* p) {
        if (p) { ++p->refCount; }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        ASStringNode* p = pObject;
        if (p && --p->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) { ++o.pObject->refCount; }
        ASStringNode* old = pObject;
        if (old && --old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(ASStringNode* p) {
        if (p) { ++p->refCount; }
        ASStringNode* old = pObject;
        if (old && --old->refCount == 0) {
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

struct TableType {
    uintptr_t EntryCount;
    uintptr_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void add(void* pmemAddr, const NodeRef& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_10(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

// src: PC_PDB_2019 0x142057240
void HashSetBase::add(void* pmemAddr, const NodeRef& key, uintptr_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_10(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_10(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
        if ((naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(naturalEntry->Value.First.pObject->hashFlags & pTable->SizeMask);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_25

// @f4 0x142057420
namespace ns_Scaleform_HashSetBase_add_AS3_All_26 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_AS3_All_11(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_142057420 {
    ASStringNode* pNode;
    ASString_142057420(const ASString_142057420& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_142057420& o) {
        ASStringNode* n = o.pNode;
        n->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = n;
    }
};

struct NodeRef_142057420 {
    const ASString_142057420* pFirst;
    void* const* pSecond;
};

struct HashNode {
    ASString_142057420 First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_142057420& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef_142057420& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_142057420& key, size_t hashValue);
};

// Inserts an ASString-keyed NodeRef into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142057420
void HashSetBase::add(void* pmemAddr, const NodeRef_142057420& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_11(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_11(this, pmemAddr, (pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_26

// @f4 0x1420577a0
namespace ns_Scaleform_HashSetBase_add_AS3_All_28 {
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_28

// @f4 0x142057960
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64 {
// CheckExpand for the string-node hash set.
void Scaleform_HashSetBase_CheckExpand_AS3_All_14(void* aSet, void* aMem);

// Scaleform::GFx::ASStringNode layout used by the hash table.
struct ASStringNode  // src: PDB 1.10.155
{
    char pad[0x18];
    int RefCount;            // 0x18
    unsigned int HashFlags;  // 0x1c
};

struct StringNodePtr  // src: PDB 1.10.155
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

struct StringNodeHashSet  // src: PDB 1.10.155
{
    HashSetTable* pTable;    // 0x00
};

// Releases a string node when its reference count reaches zero.
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* aNode);

// Scaleform::HashSetBase<...>::add<Scaleform::Ptr<ASStringNode> >  // src: PDB 1.10.155
void Scaleform_HashSetBase_add_void_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(StringNodeHashSet* aSet, void* aMem, const StringNodePtr* aKey, unsigned __int64 aHash)
{
    StringNodeHashSet*& setRef = aSet;
    HashSetTable*& pTable = aSet->pTable;
    Scaleform_HashSetBase_CheckExpand_AS3_All_14(setRef, aMem);

    aHash = pTable->SizeMask & aHash;
    ++pTable->EntryCount;

    HashEntry* entry = &pTable->Entries[aHash];
    long long oldLink = entry->Next;
    pTable = aSet->pTable;

    if (oldLink == -2)
    {
        entry->Next = -1;
        if (aKey->pObject)
            ++aKey->pObject->RefCount;
        ASStringNode*& slot = entry->pObject;
        slot = aKey->pObject;
    }
    else
    {
        unsigned long long probe = aHash;
        long long sizeMask = pTable->SizeMask;
        do
        {
            probe = sizeMask & (probe + 1);
        } while (pTable->Entries[probe].Next != -2);

        long long home = (unsigned int)entry->pObject->HashFlags & sizeMask;
        HashEntry* freeEntry = &pTable->Entries[probe];
        if (home == (long long)aHash)
        {
            if (freeEntry)
            {
                freeEntry->Next = oldLink;
                if (entry->pObject)
                    ++entry->pObject->RefCount;
                freeEntry->pObject = entry->pObject;
            }
            if (aKey->pObject)
                ++aKey->pObject->RefCount;
            ASStringNode* oldNode = entry->pObject;
            if (oldNode)
            {
                if (--oldNode->RefCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
            }
            ASStringNode*& slot = entry->pObject;
            slot = aKey->pObject;
            entry->Next = probe;
        }
        else
        {
            HashEntry* chain = &pTable->Entries[home];
            while (chain->Next != (long long)aHash)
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
            if (aKey->pObject)
                ++aKey->pObject->RefCount;
            if (oldNode)
            {
                ASStringNode* releasing = oldNode;
                if (--oldNode->RefCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(releasing);
            }
            ASStringNode*& slot = entry->pObject;
            slot = aKey->pObject;
            entry->Next = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64

// @f4 0x142057ae0
namespace ns_Scaleform_HashSetBase_add_AS3_All_29 {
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

extern "C" void Scaleform_HashSetBase_CheckExpand_AS3_All_15(void* thisPtr, void* pmemAddr);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase(Scaleform::SPtr<Scaleform::GASRefCountBase>* dest,
                              const Scaleform::SPtr<Scaleform::GASRefCountBase>* src);

// src: PDB 1.10.155
// Scaleform::HashSetBase<...>::add (instantiation for SPtr<GASRefCountBase>)
// An entry is 24 bytes: {next (-2 empty, -1 chain end, else bucket), hash, value}.
void Scaleform_HashSetBase_add_AS3_All_25(Scaleform::HashSetGAS* self, void* pmemAddr, const Scaleform::SPtr<Scaleform::GASRefCountBase>* key, uint64_t hashValue)
{
    using namespace Scaleform;

    Scaleform_HashSetBase_CheckExpand_AS3_All_15(self, pmemAddr);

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
            Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase((SPtr<GASRefCountBase>*)&v10[2], key);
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
            Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase_operator_assign_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_GASRefCountBase((SPtr<GASRefCountBase>*)&v10[2], key);
            v10[0] = (uint64_t)-1;
        }
    }

    v10[1] = hashValue;
}
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_29

// @f4 0x142057c50
namespace ns_Scaleform_HashSetBase_add_AS3_All_30 {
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

extern void Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4(GCPtr* self, const GCPtr* src);   // GCPtr::operator=

struct GCValue : public GCPtr {
    GCValue(const GCPtr& src) : GCPtr(src) {}
    void operator=(const GCPtr& src) { Scaleform_GFx_AS3_SPtr_operator_assign_AS3_All_4(this, &src); }
};

struct HashEntry {
    int64_t NextInChain;
    uint64_t HashValue;
    GCValue Value;

    HashEntry(const GCPtr& key, int64_t next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    HashEntry Entries[1];
};

struct HashSet {
    TableType* pTable;

    HashEntry& E(uint64_t index) { return pTable->Entries[index]; }
};

extern void Scaleform_HashSetBase_setRawCapacity_AS3_All_16(HashSet* self, void* pmemAddr, uint64_t newSize);   // HashSetBase::setRawCapacity

void Scaleform_HashSetBase_add_AS3_All_26(HashSet* self, void* pmemAddr, const GCPtr& key, uint64_t hashValue)
{
    if (self->pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_16(self, pmemAddr, 8);
    } else if (self->pTable->EntryCount * 5 > (self->pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_All_16(self, pmemAddr, (self->pTable->SizeMask + 1) * 2);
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
}   // namespace ns_Scaleform_HashSetBase_add_AS3_All_30

// @f4 0x142057df0
namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_ASString_u_int64 {
// Reference-counted script object; the count lives at +0x18.
struct CountedObject {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    int32_t refCount;

    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

// Non-null strong reference to a counted object.
struct ObjectRef {
    CountedObject* object;

    ObjectRef(const ObjectRef& other) : object(other.object) { ++object->refCount; }
    ObjectRef& operator=(const ObjectRef& other)
    {
        CountedObject* incoming = other.object;
        ++incoming->refCount;
        CountedObject* current = object;
        if (--current->refCount == 0)
            current->Scaleform_GFx_ASStringNode_ReleaseNode();
        object = incoming;
        return *this;
    }
};

// Open-addressing hash entry with a cached hash; next == -2 marks a free slot, -1 ends a chain.
struct HashEntry {
    int64_t next;
    uint64_t hashValue;
    ObjectRef value;

    HashEntry(const ObjectRef& key, int64_t nextInChain) : next(nextInChain), value(key) {}
    bool IsEmpty() const { return next == -2; }
};

struct HashTable {
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct HashSet {
    HashTable* table;

    HashEntry& GetEntry(uint64_t index) { return reinterpret_cast<HashEntry*>(table + 1)[index]; }
    void Scaleform_HashSetBase_setRawCapacity_AS3_All_17(void* heap, uint64_t newSize);
    void Scaleform_HashSetBase_add_void_Scaleform_GFx_ASString_u_int64(void* heap, const ObjectRef& key, uint64_t hashValue);
};

// Inserts a key, growing the table past 80% load and relinking the collision chain it lands in.
void HashSet::Scaleform_HashSetBase_add_void_Scaleform_GFx_ASString_u_int64(void* heap, const ObjectRef& key, uint64_t hashValue)
{
    if (table == 0)
        Scaleform_HashSetBase_setRawCapacity_AS3_All_17(heap, 8);
    else if (table->entryCount * 5 > (table->sizeMask + 1) * 4)
        Scaleform_HashSetBase_setRawCapacity_AS3_All_17(heap, (table->sizeMask + 1) * 2);

    hashValue &= table->sizeMask;
    table->entryCount++;

    int64_t index = hashValue;
    HashEntry* natural = &GetEntry(index);
    if (natural->IsEmpty()) {
        new (natural) HashEntry(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & table->sizeMask;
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
}   // namespace ns_Scaleform_HashSetBase_add_void_Scaleform_GFx_ASString_u_int64

// @f4 0x142057f80
namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_ASString {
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

struct FixedSizeHash_142057f80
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
    UPInt entryCount;
    UPInt sizeMask;
};

struct HashSet
{
    TableType* table;

    const Entry& E(UPInt index) const
    {
        return ((const Entry*)(table + 1))[index];
    }

    SPInt FindIndexCore(const ASString& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(table->sizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(table->sizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt Scaleform_HashSetBase_findIndex_Scaleform_GFx_ASString(const ASString& key) const;
};

SPInt HashSet::Scaleform_HashSetBase_findIndex_Scaleform_GFx_ASString(const ASString& key) const
{
    if (!table)
        return -1;
    UPInt hashValue = FixedSizeHash_142057f80()(key) & table->sizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_Scaleform_GFx_ASString

// @f4 0x142058010
namespace ns_Scaleform_HashSetBase_findIndexAlt_int_AS3_All {
struct Scaleform_HashSetBase_findIndexAlt_int_AS3_All_Data
{
    uint64_t unk00;
    uint64_t mask; // 0x08
};

// Reasoned: a hash table; finds a key's slot (-1 without storage).
struct Scaleform_HashSetBase_findIndexAlt_int_AS3_All_Table
{
    int64_t Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All(const int32_t* key, uint64_t bucket);
    int64_t Scaleform_HashSetBase_findIndexAlt_int_AS3_All(const int32_t* key);

    Scaleform_HashSetBase_findIndexAlt_int_AS3_All_Data* data; // 0x00
};

int64_t Scaleform_HashSetBase_findIndexAlt_int_AS3_All_Table::Scaleform_HashSetBase_findIndexAlt_int_AS3_All(const int32_t* key)
{
    if (!data)
        return -1;
    return Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All(key, data->mask & (int64_t)*key);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_int_AS3_All

// @f4 0x142058030
namespace ns_Scaleform_HashSetBase_findIndexAlt_u_long {
struct Entry { __int64 next; unsigned __int64 hash; unsigned int key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct HashSet {
    Table* table;
    __int64 FindCore(const unsigned int& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &table->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &table->e[index];
        }
        return index;
    }
    __int64 Scaleform_HashSetBase_findIndexAlt_u_long(const unsigned int& key);
};
__int64 HashSet::Scaleform_HashSetBase_findIndexAlt_u_long(const unsigned int& key) {
    if (!table) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & table->mask);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_u_long

// @f4 0x1420580c0
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ASStringNode {
struct MaskHolder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ObjectData
{
    MaskHolder* unknown000;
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

int64_t Scaleform_HashSetBase_findIndexCore_AS3_All(ObjectData* object, TargetData* target, uint64_t masked, MaskHolder* holder);

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ASStringNode(ObjectData* object, TargetData* target)
{
    MaskHolder* holder = object->unknown000;
    if (holder == 0)
        return -1;
    ValueData* value = target->unknown000;
    uint64_t masked = value->unknown01c & holder->mask;
    return Scaleform_HashSetBase_findIndexCore_AS3_All(object, target, masked, holder);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_ASStringNode

// @f4 0x1420580e0
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_GASRefCountBase {
struct Entry { __int64 next; unsigned __int64 hash; void* key; void* value; };
struct Table { __int64 count; unsigned __int64 mask; Entry e[1]; };
inline unsigned __int64 HashBytes(const void* data, unsigned __int64 size) {
    const unsigned char* b = (const unsigned char*)data;
    unsigned __int64 h = 5381;
    while (size > 0) { --size; h = h * 65599 + b[size]; }
    return h;
}
struct HashSet {
    Table* table;
    __int64 FindCore(void* const& key, unsigned __int64 hashValue) {
        __int64 index = (__int64)hashValue;
        Entry* e = &table->e[index];
        if (e->next == -2 || e->hash != hashValue) return -1;
        for (;;) {
            if (e->hash == hashValue && e->key == key) break;
            index = e->next;
            if (index == -1) return -1;
            e = &table->e[index];
        }
        return index;
    }
    __int64 Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_GASRefCountBase(void* const& key);
};
__int64 HashSet::Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_GASRefCountBase(void* const& key) {
    if (!table) return -1;
    return FindCore(key, HashBytes(&key, sizeof(key)) & table->mask);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_GASRefCountBase

// @f4 0x142058170
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl {
struct Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl_Data
{
    uint64_t unk00;
    uint64_t mask; // 0x08
};

// Reasoned: a hash table; finds a key's slot (-1 without storage).
struct Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl_Table
{
    int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64(const uint64_t* key, uint64_t bucket);
    int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl(const uint64_t* key);

    Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl_Data* data; // 0x00
};

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl_Table::Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl(const uint64_t* key)
{
    if (!data)
        return -1;
    return Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64(key, data->mask & *key);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_MovieDefImpl

// @f4 0x142058190
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Object_DynAttrsKey {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Object_DynAttrsKey

// @f4 0x142058200
namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All {
struct HashKey {
    uint64_t a;
    uint64_t b;
};

struct HashEntry {
    int64_t next;
    uint64_t hash;
    HashKey key;
    uint64_t value;
};

struct HashTableData {
    uint64_t count;
    uint64_t mask;
    HashEntry entries[1];
};

struct HashSet {
    int64_t Scaleform_HashSetBase_findIndexAlt_AS3_All(const HashKey& key) const;

    HashTableData* table;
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

__forceinline int64_t FindIndexCore(const HashTableData* table, const HashKey& key, uint64_t hashValue) {
    uint64_t index = hashValue;
    const HashEntry* e = &table->entries[index];
    if (e->next == -2 || e->hash != index) {
        return -1;
    }
    for (;;) {
        if (e->hash == hashValue && e->key.a == key.a && e->key.b == key.b) {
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
int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_AS3_All(const HashKey& key) const {
    if (!table) {
        return -1;
    }
    uint64_t hashValue = SDBM_Hash(&key, sizeof(HashKey)) & table->mask;
    return FindIndexCore(table, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All

// @f4 0x1420582a0
namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All_2 {
struct S_elem {
    uint8_t unk00[0x1c];
    uint32_t f1c;
};

struct S_key {
    S_elem* a;
    struct {
        uint8_t unk00[0x28];
        int64_t f28;
        uint8_t unk30[8];
        S_elem* f38;
    }* b;
};

struct S_tbl {
    uint8_t unk00[8];
    uint64_t mask;
};

struct S_1420582a0 {
    S_tbl* tbl;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_3(S_1420582a0* self, const S_key* key, uint64_t hash);

int64_t fn_1420582a0(S_1420582a0* self, const S_key* key) {
    if (!self->tbl) {
        return -1;
    }
    uint64_t h1 = (uint32_t)((key->b->f28 << 0x3c) >> 0x3c);
    uint64_t h2 = (key->b->f38->f1c & 0xffffff) << 2;
    uint64_t h3 = key->a->f1c & 0xffffff;
    uint64_t hash = (h1 ^ h2 ^ h3) & self->tbl->mask;
    return Scaleform_HashSetBase_findIndexCore_AS3_All_3(self, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All_2

// @f4 0x1420582f0
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
// A form identity record.  src: reasoned from the dword at +0x1c being masked to 24 bits (a :24 bitfield).
struct FormRecord {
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
struct FormRef {
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    int64_t modIndex : 4;
    uint64_t reserved28 : 60;
    uint64_t reserved30;
    FormRecord* formData;
};

struct LookupPair {
    FormRecord* first;
    FormRef* second;
};

struct HashTableHeader {
    uint64_t bucketCount;
    uint64_t hashMask;
};

struct HashTable {
    HashTableHeader* table;
};

extern "C" int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_MultinameHash_bool_2_Key_u_int64(HashTable* table, LookupPair* pair, uint64_t hash);

int64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(HashTable* self, LookupPair* pair) {
    HashTableHeader* header = self->table;
    if (!header) return -1;

    FormRef* ref = pair->second;
    uint64_t hash = ((uint32_t)pair->first->formId ^
                     (uint32_t)((uint32_t)ref->formData->formId << 2) ^
                     (uint32_t)ref->modIndex) & header->hashMask;
    return Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_MultinameHash_bool_2_Key_u_int64(self, pair, hash);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_MultinameHash_bool_2_Key

// @f4 0x142058340
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode {
struct LookupTable
{
    void *entries;
    uint64_t mask;
};

struct Key
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint32_t field18;
    uint32_t hash;
};

uint64_t Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(LookupTable **table, Key **key, uint64_t bucket, LookupTable *data);

uint64_t Scaleform_HashSetBase_findIndexAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode(LookupTable **table, Key **key)
{
    LookupTable *data = *table;
    if (!data)
        return static_cast<uint64_t>(-1);
    return Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64(table, key, (*key)->hash & data->mask, data);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_Ptr_Scaleform_GFx_ASStringNode

// @f4 0x142058360
namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All_3 {
struct MaskHolder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ObjectData
{
    MaskHolder* unknown000;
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

int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_5(ObjectData* object, TargetData* target, uint64_t masked, MaskHolder* holder);

int64_t Scaleform_HashSetBase_findIndexAlt_AS3_All_2(ObjectData* object, TargetData* target)
{
    MaskHolder* holder = object->unknown000;
    if (holder == 0)
        return -1;
    ValueData* value = target->unknown000;
    uint64_t masked = value->unknown01c & holder->mask;
    return Scaleform_HashSetBase_findIndexCore_AS3_All_5(object, target, masked, holder);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All_3

// @f4 0x142058380
namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All_4 {
struct MaskHolder
{
    uint8_t unknown000[0x8];
    uint64_t mask;
};

struct ObjectData
{
    MaskHolder* unknown000;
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

int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_6(ObjectData* object, TargetData* target, uint64_t masked, MaskHolder* holder);

int64_t Scaleform_HashSetBase_findIndexAlt_AS3_All_3(ObjectData* object, TargetData* target)
{
    MaskHolder* holder = object->unknown000;
    if (holder == 0)
        return -1;
    ValueData* value = target->unknown000;
    uint64_t masked = value->unknown01c & holder->mask;
    return Scaleform_HashSetBase_findIndexCore_AS3_All_6(object, target, masked, holder);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_AS3_All_4

// @f4 0x1420583a0
namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Abc_MbiInd {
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

struct FixedSizeHash_1420583a0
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
    UPInt entryCount;
    UPInt sizeMask;
};

struct HashSet
{
    TableType* table;

    const Entry& E(UPInt index) const
    {
        return ((const Entry*)(table + 1))[index];
    }

    SPInt FindIndexCore(const uint32_t& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(table->sizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(table->sizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Abc_MbiInd(const uint32_t& key) const;
};

SPInt HashSet::Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Abc_MbiInd(const uint32_t& key) const
{
    if (!table)
        return -1;
    UPInt hashValue = FixedSizeHash_1420583a0()(key) & table->sizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_Scaleform_GFx_AS3_Abc_MbiInd

// @f4 0x142058430
namespace ns_Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_int_u_int64_AS3_All

// @f4 0x142058500
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All

// @f4 0x142058580
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_2 {
struct Node
{
    uint8_t unknown000[0x1c];
    uint32_t hash;
};

struct Entry
{
    uint64_t next;
    Node* node;
};

struct Table
{
    uint8_t unknown000[0x8];
    uint64_t mask;
    Entry entries[1];
};

struct Object
{
    Table* table;
};

uint64_t Scaleform_HashSetBase_findIndexCore_AS3_All_2(Object* object, Node** found, uint64_t index)
{
    Table* table = object->table;
    uint64_t result = index;
    Entry* entry = &table->entries[index];
    if (entry->next == (uint64_t)-2)
        return (uint64_t)-1;
    if ((table->mask & entry->node->hash) != index)
        return (uint64_t)-1;
    while (true)
    {
        Node* node = entry->node;
        if ((table->mask & node->hash) == index)
        {
            if (node == *found)
                return result;
        }
        result = entry->next;
        if (result == (uint64_t)-1)
            break;
        entry = &table->entries[result];
    }
    return (uint64_t)-1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_2

// @f4 0x142058660
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64 {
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
struct HashSet
{
    HashTable* table;

    int64_t Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64(const uint64_t& key, uint64_t hashValue) const;
};

// Index of key in the chain starting at its home slot hashValue, or -1.
int64_t HashSet::Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64(const uint64_t& key, uint64_t hashValue) const
{
    uint64_t index = hashValue;
    const HashEntry* entry = &table->entries[index];
    if (entry->IsEmpty() || entry->GetCachedHash(table->sizeMask) != index)
        return -1;
    for (;;)
    {
        if (entry->GetCachedHash(table->sizeMask) == hashValue && entry->value == key)
            return index;
        index = entry->nextInChain;
        if (index == (uint64_t)-1)
            break;
        entry = &table->entries[index];
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_MovieDefImpl_u_int64

// @f4 0x1420587f0
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_3 {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_3

// @f4 0x142058880
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_MultinameHash_bool_2_Key_u_int64 {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_GFx_AS3_MultinameHash_bool_2_Key_u_int64

// @f4 0x142058970
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_4 {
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
    const void* pOwner;   // 0x30
    const void* pUri;     // 0x38
};

struct Multiname {
    const void*      pName;      // 0x00
    const Namespace* pNamespace; // 0x08
};

struct Key {
    const Multiname* pMultiname;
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

struct HashSet {
    HashTable* pTable;
};

int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_4(const HashSet* __restrict self, const Key& key, uint64_t hashValue)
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
            if (pentry->pName == key.pMultiname->pName)
            {
                uint8_t flags = key.pMultiname->pNamespace->Flags;
                if (pentry->pNamespace->pUri == key.pMultiname->pNamespace->pUri)
                {
                    if (((pentry->pNamespace->Flags ^ key.pMultiname->pNamespace->Flags) & 0x0f) == 0)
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_4

// @f4 0x142058a00
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_5 {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_5

// @f4 0x142058a80
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_6 {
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
    void* value;
};

struct Map {
    Table* table;
    int64_t Find(KeyRef** ref, uint64_t index);
};

int64_t Map::Find(KeyRef** ref, uint64_t index)
{
    int64_t result = (int64_t)index;
    Table* t = table;
    Node* n = &t->nodes[index];
    if (n->next != -2) {
        uint64_t mask = t->mask;
        if (((uint64_t)n->key->hash & mask) == index) {
            for (;;) {
                Key* k = n->key;
                if (((uint64_t)k->hash & mask) == index) {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_6

// @f4 0x142058b00
namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64 {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Scaleform_Ptr_Scaleform_GFx_ASStringNode_u_int64

// @f4 0x142058bd0
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_7 {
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
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_7

// @f4 0x142058c50
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_8 {
struct Item {
    uint8_t unk00[0x1c];
    uint32_t hash;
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

struct HashMap {
    Table* table;
};

int64_t Scaleform_HashSetBase_findIndexCore_AS3_All_6(HashMap* self, Item** key, int64_t bucket)
{
    Table* table = self->table;
    int64_t index = bucket;
    Entry* entry = &table->entries[index];
    if (entry->next != -2 && (entry->item->hash & table->mask) == bucket)
    {
        for (;;)
        {
            Item* item = entry->item;
            if ((item->hash & table->mask) == bucket && item == *key)
                return index;
            index = entry->next;
            if (index == -1)
                break;
            entry = &table->entries[index];
        }
    }
    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_All_8

// @f4 0x142058d70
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

// @f4 0x142058e40
namespace ns_Scaleform_Array_ctor_int {
void Scaleform_ArrayData_ctor_int(void* apThis);

void* Scaleform_Array_ctor_int(void* apThis)
{
	Scaleform_ArrayData_ctor_int(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Array_ctor_int

// @f4 0x142059220
namespace ns_Scaleform_ArrayBase_ctor_AS3_All {
extern "C" {
    void Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* Scaleform_ArrayBase_ctor_AS3_All(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(self, rdx, r8);

    return self;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_AS3_All

// @f4 0x142059290
namespace ns_Scaleform_ArrayBase_ctor_int {
void Scaleform_ArrayData_ctor_int(void* apThis);

void* Scaleform_ArrayBase_ctor_int(void* apThis)
{
	Scaleform_ArrayData_ctor_int(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_int

// @f4 0x1420592f0
namespace ns_Scaleform_ArrayBase_ctor_AS3_All_2 {
// A 32-byte script value: kind in the low five bits of flags, then the bonus pointer and the payload.
struct AS3Value {
    uint32_t flags;
    void* bonus;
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
    void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(const void* heapAddress, size_t newSize);
};

// Heap array of script values.
struct AS3ValueArray : AS3ValueArrayBase {
    AS3ValueArray(const AS3ValueArray& other);

    void Append(const AS3Value* items, size_t count)
    {
        if (count) {
            size_t oldSize = size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(this, size + count);
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(data + oldSize, count, items);
        }
    }
};

// Copy constructor: starts empty (the capacity is not copied), then appends copies of the other array's values.
// src: reasoned name (array whose items are 32-byte script values with refcounted kinds above 9)
AS3ValueArray::AS3ValueArray(const AS3ValueArray& other)
{
    Append(other.data, other.size);
}
}   // namespace ns_Scaleform_ArrayBase_ctor_AS3_All_2

// @f4 0x1420593a0
namespace ns_Scaleform_ArrayBase_ctor_AS3_All_3 {
extern "C" {
    void Scaleform_ArrayData_Append_u_int64_u_int64(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* Scaleform_ArrayBase_ctor_AS3_All_2(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    Scaleform_ArrayData_Append_u_int64_u_int64(self, rdx, r8);

    return self;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_AS3_All_3

// @f4 0x142059470
namespace ns_Scaleform_ArrayBase_ctor_AS3_All_4 {
void Scaleform_ArrayDataDH_ctor_AS3_All(void* apThis);

void* Scaleform_ArrayBase_ctor_AS3_All_3(void* apThis)
{
	Scaleform_ArrayDataDH_ctor_AS3_All(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_AS3_All_4

// @f4 0x142059530
namespace ns_Scaleform_ArrayDH_ctor_AS3_All {
void Scaleform_ArrayDataDH_ctor_AS3_All(void* apThis);

void* Scaleform_ArrayDH_ctor_AS3_All(void* apThis)
{
	Scaleform_ArrayDataDH_ctor_AS3_All(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_ArrayDH_ctor_AS3_All

// @f4 0x142059970
namespace ns_Scaleform_ArrayData_ctor_AS3_All {
extern "C" {
    void Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* Scaleform_ArrayData_ctor_AS3_All(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(self, rdx, r8);

    return self;
}
}   // namespace ns_Scaleform_ArrayData_ctor_AS3_All

// @f4 0x1420599e0
namespace ns_Scaleform_ArrayData_ctor_int {
struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Object
{
    Element* data;
    uint64_t size;
    uint64_t capacity;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_24(Object* array, Object* source, int64_t count);

Object* Scaleform_ArrayData_ctor_int(Object* array, int32_t count)
{
    array->size = 0;
    array->data = 0;
    (&array->capacity)[0] = 0;

    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_24(array, array, count);

    if ((uint64_t)count > oldSize)
    {
        Element* element = array->data + oldSize;
        uint64_t remaining = (uint64_t)count - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element != 0)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }

    return array;
}
}   // namespace ns_Scaleform_ArrayData_ctor_int

// @f4 0x142059aa0
namespace ns_Scaleform_ArrayData_ctor_AS3_All_2 {
// A 32-byte Scaleform value (a type word, then its payload); opaque here.
struct Value
{
	unsigned int m_flags;  // 00
	void* m_unk08;         // 08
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
	void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(const void* a_heapAddress, unsigned __int64 a_newSize);

	void Append(const Value* a_values, unsigned __int64 a_count)
	{
		if (a_count) {
			unsigned __int64 oldSize = m_size;
			Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(this, m_size + a_count);
			Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(m_data + oldSize, a_count, a_values);
		}
	}

	ValueArray* Scaleform_ArrayData_ctor_AS3_All_2(const ValueArray& a_other);
};

// Copy constructor: cleared to empty, then appends copies of every value of a_other.
ValueArray* ValueArray::Scaleform_ArrayData_ctor_AS3_All_2(const ValueArray& a_other)
{
	memset(this, 0, sizeof(*this));
	Append(a_other.m_data, a_other.m_size);
	return this;
}
}   // namespace ns_Scaleform_ArrayData_ctor_AS3_All_2

// @f4 0x142059b50
namespace ns_Scaleform_ArrayData_ctor_AS3_All_3 {
extern "C" {
    void Scaleform_ArrayData_Append_u_int64_u_int64(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* Scaleform_ArrayData_ctor_AS3_All_3(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    Scaleform_ArrayData_Append_u_int64_u_int64(self, rdx, r8);

    return self;
}
}   // namespace ns_Scaleform_ArrayData_ctor_AS3_All_3

// @f4 0x14205a1e0
namespace ns_Scaleform_ArrayDataDH_ctor_AS3_All {
// 32-byte script value element.
struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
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
    void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(void* heap, size_t newSize);
};

// Array storage that remembers the heap it allocates from.
struct ValueArrayDH : ValueArrayData {
    void* heap;
    void Append(const Value* items, size_t count) {
        if (count) {
            size_t oldSize = size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_23(heap, size + count);
            Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(data + oldSize, count, items);
        }
    }
    ValueArrayDH(const ValueArrayDH& other);
};

// Copy constructor: empty storage on the other array's heap, then append its values.
ValueArrayDH::ValueArrayDH(const ValueArrayDH& other) : heap(other.heap) {
    Append(other.data, other.size);
}
}   // namespace ns_Scaleform_ArrayDataDH_ctor_AS3_All

// @f4 0x14205a560
namespace ns_Scaleform_ArrayLH_ctor_AS3_All {
// A 32-byte Scaleform value (a type word, then its payload); opaque here.
struct Value
{
	unsigned int m_flags;  // 00
	void* m_unk08;         // 08
	void* m_unk10;         // 10
	void* m_unk18;         // 18
};

// Allocator::ConstructArray: copy-constructs a_count values at a_items from a_source.
void Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(Value* a_items, unsigned __int64 a_count, const Value* a_source);

// A Scaleform array of such values: data, size, capacity (the size policy).
struct ValueArray_142059aa0
{
	Value* m_data;       // 00
	unsigned __int64 m_size;       // 08
	unsigned __int64 m_capacity;   // 10

	// ArrayDataBase::ResizeNoConstruct: the heap is found from the address given.
	void Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(const void* a_heapAddress, unsigned __int64 a_newSize);

	void Append(const Value* a_values, unsigned __int64 a_count)
	{
		if (a_count) {
			unsigned __int64 oldSize = m_size;
			Scaleform_ArrayDataBase_ResizeNoConstruct_AS3_All_26(this, m_size + a_count);
			Scaleform_ConstructorMov_Scaleform_GFx_AS3_Value_ConstructArray(m_data + oldSize, a_count, a_values);
		}
	}

	ValueArray_142059aa0* Scaleform_ArrayData_ctor_AS3_All_2(const ValueArray_142059aa0& a_other);
};

// The same array type as used by another owner here (a separately named stand-in, no extra members).
struct ValueArray_14205a560 : ValueArray_142059aa0
{
	ValueArray_14205a560* Scaleform_ArrayLH_ctor_AS3_All(const ValueArray_14205a560& a_other);
};

// Copy constructor: cleared to empty, then appends copies of every value of a_other.
ValueArray_14205a560* ValueArray_14205a560::Scaleform_ArrayLH_ctor_AS3_All(const ValueArray_14205a560& a_other)
{
	memset(this, 0, sizeof(*this));
	Append(a_other.m_data, a_other.m_size);
	return this;
}
}   // namespace ns_Scaleform_ArrayLH_ctor_AS3_All

// @f4 0x14205a6d0
namespace ns_Scaleform_ArrayLH_POD_ctor_AS3_All {
extern "C" {
    void Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* Scaleform_ArrayLH_POD_ctor_AS3_All(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(self, rdx, r8);

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_POD_ctor_AS3_All

// @f4 0x14205a720
namespace ns_Scaleform_ArrayLH_POD_ctor_AS3_All_2 {
extern "C" {
    void Scaleform_ArrayData_Append_u_int64_u_int64(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* Scaleform_ArrayLH_POD_ctor_AS3_All_2(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    Scaleform_ArrayData_Append_u_int64_u_int64(self, rdx, r8);

    return self;
}
}   // namespace ns_Scaleform_ArrayLH_POD_ctor_AS3_All_2

// @f4 0x14205a7b0
namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_ctor {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
};

void Scaleform_GFx_AS3_CallFrame_ctor_Scaleform_GFx_AS3_CallFrame(void*);

Object* Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	Scaleform_GFx_AS3_CallFrame_ctor_Scaleform_GFx_AS3_CallFrame(&apThis->k28);
	return apThis;
}
}   // namespace ns_Scaleform_ArrayPagedCC_Scaleform_GFx_AS3_CallFrame_6_64_329_ctor

// @f4 0x14205a8a0
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_AS3_All {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(ConstructedObject* object);

extern const char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_AS3_All(ConstructedObject* object)
{
    Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(object);
    object->vtable = &Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable;
    return object;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_AS3_All

// @f4 0x14205a8d0
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType_AS3_All {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType_AS3_All();
};
// Base class constructor.
void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType_AS3_All()
{
    Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(this);
    vftable = Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable;
    return this;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType_AS3_All

// @f4 0x14205a900
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor {
union Value16_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor { int i; void* p[2]; };
struct Holder_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor { unsigned int flags; unsigned int pad4; void* p8; Value16_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor value; };

struct Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor {
    Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor* Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor(Holder_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor* h, const int* v);
};

Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor* Setter_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor::Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor(Holder_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor* h, const int* v)
{
    int x = *v;
    h->flags = (h->flags & 0xffffffe2) | 2;
    Value16_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor t;
    t.i = x;
    h->value = t;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_long_Scaleform_GFx_AS3_Value_ctor

// @f4 0x14205a930
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString {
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
    uint64_t f8;                // 0x08
};
union VU { uint64_t volatile q[2]; uint32_t d[4]; };

// src: PC_PDB_2019 0x14205a930
void* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString(void* ret, Value* to, SrcObj** from)
{
    SrcObj* o = *from;
    VU vu;
    if ((uint64_t)o == o->f8 + 0x68)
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
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_ASString

// @f4 0x14205a990
namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_u_char_341 {
// src: PC_PDB_2019 0x14205a990
extern "C" void memcpy_2(void* dst, const void* src, uint64_t n);
struct AllocVtbl {
    uint64_t pad0[10];
    void* (*init)(void* self, uint64_t size, void* ext);
    uint64_t pad58[4];
    void* (*alloc)(void* self, void* data);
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
    void* p = Scaleform_Memory_pGlobalHeap->vtbl->alloc(Scaleform_Memory_pGlobalHeap, other.pData);
    AllocVtbl* vt = ((AllocObject*)p)->vtbl;
    ExtFlags ext;
    unsigned char* result = (unsigned char*)vt->init(p, nbytes, &ext);
    this->pData = result;
    memcpy_2(result, other.pData, nbytes);
}
}   // namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_u_char_341

// @f4 0x14205aa00
namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_void_u_int {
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
struct BitSet {
    BitSet(MemoryHeap* heap, uint32_t count);

    uint8_t* bits;
    uint32_t bitCount;
};

// Allocates room for the given number of bits and clears them all.
BitSet::BitSet(MemoryHeap* heap, uint32_t count) : bitCount(count)
{
    uint32_t byteCount = (count + 7) >> 3;
    bits = static_cast<uint8_t*>(heap->Alloc(byteCount, AllocInfo(0x155)));
    memset(bits, 0, byteCount);
}
}   // namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor_void_u_int

// @f4 0x14205aa60
namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor {
class BufferAllocator {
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
    virtual void* Allocate(void* owner, size_t size, int32_t* flags);
};

extern BufferAllocator* Scaleform_Memory_pGlobalHeap;

struct BitArray {
    BitArray* Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor(void* owner, uint32_t count);

    uint8_t* bits;
    uint32_t count;
};

// Allocates and clears storage for count bits.
BitArray* BitArray::Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor(void* owner, uint32_t count) {
    this->count = count;
    uint32_t bytes = (count + 7) >> 3;
    int32_t flags = 0x143;
    bits = static_cast<uint8_t*>(Scaleform_Memory_pGlobalHeap->Allocate(owner, bytes, &flags));
    memset(bits, 0, bytes);
    return this;
}
}   // namespace ns_Scaleform_FixedBitSetBase_Scaleform_AllocatorLH_unsigned_char_323_ctor

// @f4 0x14205aac0
namespace ns_Scaleform_FixedBitSetDH_341_ctor_Scaleform_FixedBitSetDH_341 {
void Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(void* apThis);

void* Scaleform_FixedBitSetDH_341_ctor_Scaleform_FixedBitSetDH_341(void* apThis)
{
	Scaleform_FixedBitSetBase_Scaleform_AllocatorDH_unsigned_char_341_ctor(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_FixedBitSetDH_341_ctor_Scaleform_FixedBitSetDH_341

// @f4 0x14205aae0
namespace ns_Scaleform_FixedBitSetDH_341_ctor_Scaleform_MemoryHeap_u_int {
struct ScaleformAllocator {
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
    virtual void* Allocate(size_t size, const uint32_t* hint) = 0;
};

struct FixedBitSetData {
    void* data;
    uint32_t bitCount;
};

// src: PDB 1.10.155
FixedBitSetData* Scaleform_FixedBitSetDH_341_ctor_Scaleform_MemoryHeap_u_int(FixedBitSetData* self, ScaleformAllocator* alloc, uint32_t bitCount)
{
    uint32_t byteCount = (bitCount + 7) >> 3;
    self->bitCount = bitCount;
    uint32_t hint = 341;
    void* data = alloc->Allocate(byteCount, &hint);
    self->data = data;
    memset(data, 0, byteCount);
    return self;
}
}   // namespace ns_Scaleform_FixedBitSetDH_341_ctor_Scaleform_MemoryHeap_u_int

// @f4 0x14205ab40
namespace ns_Scaleform_FixedBitSetLH_323_ctor {
// src: Scaleform SDK, Src/Kernel/SF_BitSet.h (FixedBitSetBase / FixedBitSetLH)
struct FixedBitSetLH_323
{
    unsigned char* pData;    // 0x00
    unsigned int BitsCount;  // 0x08
};

// src: Scaleform SDK, Src/Kernel/SF_AllocInfo.h
struct AllocInfo
{
    unsigned int StatId;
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
FixedBitSetLH_323* Scaleform_FixedBitSetLH_323_ctor(FixedBitSetLH_323* self, unsigned int bitsCount)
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

// @f4 0x14205ae70
namespace ns_Scaleform_HashNode_ctor_AS3_All {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct Src {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Src* Scaleform_HashNode_ctor_AS3_All(Src* self, Src* src)
{
    self->unk00 = src->unk00;
    void* p = src->unk08;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All

// @f4 0x14205aeb0
namespace ns_Scaleform_HashNode_ctor_AS3_All_2 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Src {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Dst {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Dst* Scaleform_HashNode_ctor_AS3_All_2(Dst* self, Src* src)
{
    void* v = *reinterpret_cast<void**>(src->unk00);
    self->unk00 = v;
    void* p = src->unk08;
    void* q = *reinterpret_cast<void**>(p);
    if (q != nullptr) {
        Scaleform_GFx_Resource_AddRef(q);
    }
    self->unk08 = *reinterpret_cast<void**>(p);
    self->unk10 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_2

// @f4 0x14205af00
namespace ns_Scaleform_HashNode_ctor_AS3_All_3 {
struct ObservedLayout2 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ObservedLayout1 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

uint64_t Scaleform_HashNode_ctor_AS3_All_3(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint32_t value1 = typed2->field0;
    typed1->field0 = value1;
    const uint64_t value71 = typed2->field8;
    typed1->field8 = value71;
    *reinterpret_cast<uint32_t*>(value71 + 0x18) = (*reinterpret_cast<const uint32_t*>(value71 + 0x18) + 1);
    const uint32_t value181 = typed2->field10;
    typed1->field10 = value181;
    const uint64_t value241 = typed2->field18;
    typed1->field18 = value241;
    const uint64_t value321 = typed2->field20;
    typed1->field20 = value321;
    const uint64_t value401 = typed2->field28;
    typed1->field28 = value401;
    const uint32_t value481 = typed2->field10;
    if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value481 >> 9)) & 1) == 0)) {
            const uint64_t value691 = typed2->field18;
            *reinterpret_cast<uint32_t*>(value691) = (*reinterpret_cast<const uint32_t*>(value691) + 1);
        } else {
            if (!((value481 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value481 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value961 = typed2->field28;
                            if (!(value961 == 0)) {
                                const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value961 + 0x20);
                                *reinterpret_cast<uint32_t*>(value961 + 0x20) = ((value1111 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1021 = typed2->field20;
                        if (!(value1021 == 0)) {
                            const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value1021 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1021 + 0x20) = ((value1111 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1281 = typed2->field20;
                *reinterpret_cast<uint32_t*>(value1281 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1281 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_3

// @f4 0x14205af90
namespace ns_Scaleform_HashNode_ctor_AS3_All_4 {
struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

uint64_t Scaleform_HashNode_ctor_AS3_All_4(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value1 = typed2->field0;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(value1);
    typed1->field0 = value61;
    const uint64_t value111 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    typed1->field8 = value111;
    *reinterpret_cast<uint32_t*>(value111 + 0x18) = (*reinterpret_cast<const uint32_t*>(value111 + 0x18) + 1);
    const uint64_t value221 = typed2->field8;
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(value221);
    typed1->field10 = value261;
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value221 + 0x8);
    typed1->field18 = value321;
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
    typed1->field20 = value401;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value221 + 0x18);
    typed1->field28 = value481;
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
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_4

// @f4 0x14205b030
namespace ns_Scaleform_HashNode_ctor_AS3_All_5 {
uint64_t Scaleform_HashNode_ctor_AS3_All_5(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value5;
    if (value5 == 0) {
        return arg1;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = ((value7 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_5

// @f4 0x14205b060
namespace ns_Scaleform_HashNode_ctor_AS3_All_6 {
struct SourceA
{
    uint64_t unk00;
    uint64_t unk08;
};

struct SourceB
{
    uint64_t unk00;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Flagged
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct SourcePair
{
    SourceA* first;
    SourceB* second;
};

Target* Scaleform_HashNode_ctor_AS3_All_6(Target* out, SourcePair* source)
{
    SourceA* a = source->first;
    out->unk00 = a->unk00;
    out->unk08 = a->unk08;

    Flagged* flagged = (Flagged*)source->second->unk00;
    out->unk10 = flagged;
    if (flagged != 0)
    {
        uint32_t flags = flagged->flags;
        flags = (flags + 1) & 0x8fbfffff;
        flagged->flags = flags;
    }
    return out;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_6

// @f4 0x14205b0a0
namespace ns_Scaleform_HashNode_ctor_AS3_All_7 {
struct A_14205b0a0
{
    char pad00[0x18];
    uint32_t refCount;      // 0x18
};

struct B_14205b0a0
{
    char pad00[0x20];
    uint32_t flags;         // 0x20
};

struct Handle
{
    A_14205b0a0* first;     // 0x00
    B_14205b0a0* second;    // 0x08
    void* third;            // 0x10

    Handle* Scaleform_HashNode_ctor_AS3_All_7(const Handle* other);
};

Handle* Handle::Scaleform_HashNode_ctor_AS3_All_7(const Handle* other)
{
    first = other->first;
    ++first->refCount;
    second = other->second;
    if (second)
        second->flags = (second->flags + 1) & 0x8fbfffff;
    third = other->third;
    return this;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_7

// @f4 0x14205b0e0
namespace ns_Scaleform_HashNode_ctor_AS3_All_8 {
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

struct Src {
    Mid* unk00;
    void* unk08;
};

struct Out {
    Inner* unk00;
    Inner* unk08;
    void* unk10;
};

extern "C" Out* Scaleform_HashNode_ctor_AS3_All_8(Out* self, Src* src)
{
    Mid* mid = src->unk00;
    Inner* a = mid->unk00;
    self->unk00 = a;
    ++a->unk18;
    Inner* b = mid->unk08;
    self->unk08 = b;
    if (b != nullptr) {
        uint32_t v = b->unk20;
        ++v;
        v &= 0x8FBFFFFF;
        b->unk20 = v;
    }
    Mid* mid2 = static_cast<Mid*>(src->unk08);
    self->unk10 = mid2->unk00;
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_8

// @f4 0x14205b120
namespace ns_Scaleform_HashNode_ctor_AS3_All_9 {
uint64_t Scaleform_HashNode_ctor_AS3_All_9(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1 + 0x18) + 1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
    if (value4 == 0) {
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        return arg1;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value4 + 0x20);
    *reinterpret_cast<uint32_t*>(value4 + 0x20) = ((value6 + 1) & 0x8fbfffffu);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_9

// @f4 0x14205b150
namespace ns_Scaleform_HashNode_ctor_AS3_All_10 {
// Reference-counted object stored in the source block.  src: reasoned name
struct RefObject {
    char pad000[0x18];
    uint32_t refCount;  // +0x18
};

// Flags object linked from the source block.  src: reasoned name
struct FlagsObject {
    char pad000[0x20];
    uint32_t flags;     // +0x20
};

// Two pointers selected by the source.  src: reasoned name
struct SourceBlock {
    RefObject* object;  // +0
    FlagsObject* flags; // +8
};

// Source of the copy.  src: reasoned name
struct CopySource {
    SourceBlock* block; // +0
    uint8_t* mode;      // +8
};

// Result of the copy.  src: reasoned name
struct CopyResult {
    RefObject* object;  // +0
    FlagsObject* flags; // +8
    uint8_t mode;       // +0x10
};

// Copies the selected object, its flags and the mode byte.  src: reasoned name
CopyResult* Scaleform_HashNode_ctor_AS3_All_10(CopyResult* dst, CopySource* src)
{
    SourceBlock* block = src->block;
    RefObject* object = block->object;
    dst->object = object;
    ++object->refCount;

    FlagsObject* flags = block->flags;
    dst->flags = flags;
    if (flags) {
        uint32_t value = flags->flags;
        value = (value + 1) & 0x8fbfffff;
        flags->flags = value;
    }

    dst->mode = *src->mode;
    return dst;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_10

// @f4 0x14205b190
namespace ns_Scaleform_HashNode_ctor_AS3_All_11 {
struct Scaleform_HashNode_ctor_AS3_All_11_Src {
    uint64_t unk00;
    uint32_t unk08;
};

struct Scaleform_HashNode_ctor_AS3_All_11_Ref {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" Scaleform_HashNode_ctor_AS3_All_11_Src* Scaleform_HashNode_ctor_AS3_All_11(Scaleform_HashNode_ctor_AS3_All_11_Src* self, Scaleform_HashNode_ctor_AS3_All_11_Src* src)
{
    uint64_t ptr = src->unk00;
    if (ptr != 0)
    {
        Scaleform_HashNode_ctor_AS3_All_11_Ref* ref = reinterpret_cast<Scaleform_HashNode_ctor_AS3_All_11_Ref*>(ptr);
        ++ref->unk18;
    }

    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_11

// @f4 0x14205b1b0
namespace ns_Scaleform_HashNode_ctor_AS3_All_12 {
// src: PC_PDB_2019 0x14205b1b0
namespace Scaleform { namespace GFx { namespace AS3 {
class ASStringNode
{
public:
    uint8_t pad[0x18];
    volatile uint32_t refCount;   // 0x18
    void AddRef() { ++refCount; }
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
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_12

// @f4 0x14205b1e0
namespace ns_Scaleform_HashNode_ctor_AS3_All_13 {
struct Scaleform_HashNode_ctor_AS3_All_12_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// Reasoned: a handle (a counted reference and an owner); the copy constructor.
struct Scaleform_HashNode_ctor_AS3_All_12_Handle
{
    Scaleform_HashNode_ctor_AS3_All_12_Handle* Scaleform_HashNode_ctor_AS3_All_12(const Scaleform_HashNode_ctor_AS3_All_12_Handle& other);

    Scaleform_HashNode_ctor_AS3_All_12_Shared* shared; // 0x00
    void*                 owner;  // 0x08
};

Scaleform_HashNode_ctor_AS3_All_12_Handle* Scaleform_HashNode_ctor_AS3_All_12_Handle::Scaleform_HashNode_ctor_AS3_All_12(const Scaleform_HashNode_ctor_AS3_All_12_Handle& other)
{
    shared = other.shared;
    ++shared->refCount;
    owner = other.owner;
    return this;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_13

// @f4 0x14205b200
namespace ns_Scaleform_HashNode_ctor_AS3_All_14 {
struct RefCounted {
  uint64_t data0;
  uint64_t data1;
  uint64_t data2;
  uint32_t references;
};

struct InputPair {
  RefCounted **first;
  RefCounted **second;
};

struct OutputPair {
  RefCounted *first;
  RefCounted *second;
};

OutputPair *Scaleform_HashNode_ctor_AS3_All_13(OutputPair *output, InputPair *input) {
  output->first = *input->first;
  ++output->first->references;
  output->second = *input->second;
  return output;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_14

// @f4 0x14205b220
namespace ns_Scaleform_HashNode_ctor_AS3_All_15 {
struct ObservedLayout2 {
    uint64_t field0;
    uint32_t field8;
    uint8_t unknownc[4];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint32_t field8;
    uint8_t unknownc[4];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

uint64_t Scaleform_HashNode_ctor_AS3_All_14(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value1 = typed2->field0;
    typed1->field0 = value1;
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1 + 0x18) + 1);
    const uint32_t value121 = typed2->field8;
    typed1->field8 = value121;
    const uint64_t value181 = typed2->field10;
    typed1->field10 = value181;
    const uint64_t value261 = typed2->field18;
    typed1->field18 = value261;
    const uint64_t value341 = typed2->field20;
    typed1->field20 = value341;
    const uint32_t value421 = typed2->field8;
    if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value421 >> 9)) & 1) == 0)) {
            const uint64_t value631 = typed2->field10;
            *reinterpret_cast<uint32_t*>(value631) = (*reinterpret_cast<const uint32_t*>(value631) + 1);
        } else {
            if (!((value421 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value421 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value421 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value901 = typed2->field20;
                            if (!(value901 == 0)) {
                                const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value901 + 0x20);
                                *reinterpret_cast<uint32_t*>(value901 + 0x20) = ((value1051 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value961 = typed2->field18;
                        if (!(value961 == 0)) {
                            const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(value961 + 0x20);
                            *reinterpret_cast<uint32_t*>(value961 + 0x20) = ((value1051 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1221 = typed2->field18;
                *reinterpret_cast<uint32_t*>(value1221 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1221 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_15

// @f4 0x14205b2b0
namespace ns_Scaleform_HashNode_ctor_AS3_All_16 {
struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint32_t field8;
    uint8_t unknownc[4];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

uint64_t Scaleform_HashNode_ctor_AS3_All_15(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value1 = typed2->field0;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(value1);
    typed1->field0 = value61;
    *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    const uint64_t value161 = typed2->field8;
    const uint32_t value201 = *reinterpret_cast<const uint32_t*>(value161);
    typed1->field8 = value201;
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
    typed1->field10 = value261;
    const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value161 + 0x10);
    typed1->field18 = value341;
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value161 + 0x18);
    typed1->field20 = value421;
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
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_16

// @f4 0x14205b340
namespace ns_Scaleform_HashNode_ctor_AS3_All_17 {
uint64_t Scaleform_HashNode_ctor_AS3_All_16(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value3;
    if (value3 == 0) {
        return arg1;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3 + 0x20);
    *reinterpret_cast<uint32_t*>(value3 + 0x20) = ((value5 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_17

// @f4 0x14205b370
namespace ns_Scaleform_HashNode_ctor_AS3_All_18 {
uint64_t Scaleform_HashNode_ctor_AS3_All_17(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
    *reinterpret_cast<uint32_t*>(arg1) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value5;
    if (value5 == 0) {
        return arg1;
    }
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + 0x20);
    *reinterpret_cast<uint32_t*>(value5 + 0x20) = ((value7 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_All_18

// @f4 0x14205b3a0
namespace ns_Scaleform_HashSet_ctor_AS3_All {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All

// @f4 0x14205b3b0
namespace ns_Scaleform_HashSet_ctor_AS3_All_2 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_2

// @f4 0x14205b3c0
namespace ns_Scaleform_HashSet_ctor_AS3_All_3 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_3(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_3

// @f4 0x14205b3d0
namespace ns_Scaleform_HashSet_ctor_AS3_All_4 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_4(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_4

// @f4 0x14205b3e0
namespace ns_Scaleform_HashSet_ctor_AS3_All_5 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_5(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_5

// @f4 0x14205b3f0
namespace ns_Scaleform_HashSet_ctor_AS3_All_6 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_6(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_6

// @f4 0x14205b400
namespace ns_Scaleform_HashSet_ctor_AS3_All_7 {
struct Scaleform_HashSet_ctor_AS3_All_7_Object {
    void* data;
};

// Constructor: clears the single pointer member.
Scaleform_HashSet_ctor_AS3_All_7_Object* Scaleform_HashSet_ctor_AS3_All_7(Scaleform_HashSet_ctor_AS3_All_7_Object* object)
{
    object->data = 0;
    return object;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_7

// @f4 0x14205b410
namespace ns_Scaleform_HashSet_ctor_AS3_All_8 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_8(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_8

// @f4 0x14205b420
namespace ns_Scaleform_HashSet_ctor_AS3_All_9 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_9(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_9

// @f4 0x14205b430
namespace ns_Scaleform_HashSet_ctor_AS3_All_10 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_10(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_10

// @f4 0x14205b440
namespace ns_Scaleform_HashSet_ctor_AS3_All_11 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_11(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_11

// @f4 0x14205b450
namespace ns_Scaleform_HashSet_ctor_AS3_All_12 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_12(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_12

// @f4 0x14205b460
namespace ns_Scaleform_HashSet_ctor_AS3_All_13 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_13(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_13

// @f4 0x14205b470
namespace ns_Scaleform_HashSet_ctor_AS3_All_14 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_14(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_14

// @f4 0x14205b480
namespace ns_Scaleform_HashSet_ctor_AS3_All_15 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSet_ctor_AS3_All_15(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSet_ctor_AS3_All_15

// @f4 0x14205b490
namespace ns_Scaleform_HashSetBase_ctor_AS3_All {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All

// @f4 0x14205b4a0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_2 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_2

// @f4 0x14205b4b0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_3 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_3(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_3

// @f4 0x14205b4c0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_4 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_4(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_4

// @f4 0x14205b4d0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_5 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_5(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_5

// @f4 0x14205b4e0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_6 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_6(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_6

// @f4 0x14205b4f0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_7 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_7(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_7

// @f4 0x14205b500
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_8 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_8(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_8

// @f4 0x14205b510
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_9 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_9(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_9

// @f4 0x14205b520
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_10 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_10(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_10

// @f4 0x14205b530
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_11 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_11(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_11

// @f4 0x14205b540
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_12 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_12(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_12

// @f4 0x14205b550
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_13 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_13(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_13

// @f4 0x14205b560
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_14 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_14(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_14

// @f4 0x14205b570
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_15 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_15(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_15

// @f4 0x14205b580
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_16 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_16(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_16

// @f4 0x14205b590
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_17 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_17(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_17

// @f4 0x14205b5a0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_18 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_18(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_18

// @f4 0x14205b5b0
namespace ns_Scaleform_HashSetBase_ctor_AS3_All_19 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetBase_ctor_AS3_All_19(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetBase_ctor_AS3_All_19

// @f4 0x14205b5c0
namespace ns_Scaleform_HashSetDH_ctor_AS3_All {
// A pair of an empty link and a value pointer.
struct LinkAndValue
{
	void* m_link;   // 00
	void* m_value;  // 08

	LinkAndValue* Scaleform_HashSetDH_ctor_AS3_All(void* a_value);
};

// Clears the link and sets the value; returns this pair.
LinkAndValue* LinkAndValue::Scaleform_HashSetDH_ctor_AS3_All(void* a_value)
{
	m_link = 0;
	m_value = a_value;
	return this;
}
}   // namespace ns_Scaleform_HashSetDH_ctor_AS3_All

// @f4 0x14205b5d0
namespace ns_Scaleform_HashSetDH_ctor_AS3_All_2 {
// A pair of an empty link and a value pointer.
struct LinkAndValue
{
	void* m_link;   // 00
	void* m_value;  // 08

	LinkAndValue* Scaleform_HashSetDH_ctor_AS3_All_2(void* a_value);
};

// Clears the link and sets the value; returns this pair.
LinkAndValue* LinkAndValue::Scaleform_HashSetDH_ctor_AS3_All_2(void* a_value)
{
	m_link = 0;
	m_value = a_value;
	return this;
}
}   // namespace ns_Scaleform_HashSetDH_ctor_AS3_All_2

// @f4 0x14205b5e0
namespace ns_Scaleform_HashSetDH_ctor_AS3_All_3 {
// A pair of an empty link and a value pointer.
struct LinkAndValue
{
	void* m_link;   // 00
	void* m_value;  // 08

	LinkAndValue* Scaleform_HashSetDH_ctor_AS3_All_3(void* a_value);
};

// Clears the link and sets the value; returns this pair.
LinkAndValue* LinkAndValue::Scaleform_HashSetDH_ctor_AS3_All_3(void* a_value)
{
	m_link = 0;
	m_value = a_value;
	return this;
}
}   // namespace ns_Scaleform_HashSetDH_ctor_AS3_All_3

// @f4 0x14205b5f0
namespace ns_Scaleform_HashSetLH_ctor_AS3_All {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetLH_ctor_AS3_All(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetLH_ctor_AS3_All

// @f4 0x14205b600
namespace ns_Scaleform_HashSetLH_ctor_AS3_All_2 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetLH_ctor_AS3_All_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetLH_ctor_AS3_All_2

// @f4 0x14205b610
namespace ns_Scaleform_HashSetLH_ctor_AS3_All_3 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetLH_ctor_AS3_All_3(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetLH_ctor_AS3_All_3

// @f4 0x14205b620
namespace ns_Scaleform_HashSetLH_ctor_AS3_All_4 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetLH_ctor_AS3_All_4(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetLH_ctor_AS3_All_4

// @f4 0x14205b630
namespace ns_Scaleform_HashSetUncachedLH_ctor {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashSetUncachedLH_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashSetUncachedLH_ctor

// @f4 0x14205b640
namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashUncachedLH_ctor_AS3_All(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All

// @f4 0x14205b650
namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_2 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashUncachedLH_ctor_AS3_All_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_2

// @f4 0x14205b660
namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_3 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashUncachedLH_ctor_AS3_All_3(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_3

// @f4 0x14205b670
namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_4 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashUncachedLH_ctor_AS3_All_4(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_4

// @f4 0x14205b680
namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_5 {
struct Pointer {
    void* ptr;
};

Pointer* Scaleform_HashUncachedLH_ctor_AS3_All_5(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_Scaleform_HashUncachedLH_ctor_AS3_All_5

// @f4 0x14205b690
namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All {
struct Scaleform_HashsetCachedEntry_ctor_AS3_All_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_All_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_All_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_AS3_All_Target* Scaleform_HashsetCachedEntry_ctor_AS3_All(Scaleform_HashsetCachedEntry_ctor_AS3_All_Target* self, Scaleform_HashsetCachedEntry_ctor_AS3_All_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;

    uint64_t counter_ptr_raw = src->unk10;
    self->unk10 = counter_ptr_raw;

    if (counter_ptr_raw != 0)
    {
        Scaleform_HashsetCachedEntry_ctor_AS3_All_CounterObject* counter_obj = (Scaleform_HashsetCachedEntry_ctor_AS3_All_CounterObject*)counter_ptr_raw;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All

// @f4 0x14205b6c0
namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_2 {
// The reference-counted payload whose flags word is at +0x20.  src: reasoned name
struct Payload {
    char pad00[0x20];
    uint32_t flags;   // +0x20
};

// The object filled in here.  src: reasoned name
struct Holder {
    void* value;      // +0x00
    char pad08[0x08];
    Payload* payload; // +0x10
};

// Stores the value and the payload, taking the payload reference.  src: reasoned name
Holder* Scaleform_HashsetCachedEntry_ctor_AS3_All_2(Holder* self, Payload** source, void* value)
{
    self->value = value;

    Payload* payload = *source;
    self->payload = payload;
    if (payload != NULL) {
        payload->flags = (payload->flags + 1) & 0x8fbfffff;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_2

// @f4 0x14205b6f0
namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_3 {
struct Scaleform_HashsetCachedEntry_ctor_AS3_All_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_All_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Scaleform_HashsetCachedEntry_ctor_AS3_All_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_AS3_All_Target* Scaleform_HashsetCachedEntry_ctor_AS3_All_3(Scaleform_HashsetCachedEntry_ctor_AS3_All_Target* self, Scaleform_HashsetCachedEntry_ctor_AS3_All_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;

    uint64_t counter_ptr_raw = src->unk10;
    self->unk10 = counter_ptr_raw;

    if (counter_ptr_raw != 0)
    {
        Scaleform_HashsetCachedEntry_ctor_AS3_All_CounterObject* counter_obj = (Scaleform_HashsetCachedEntry_ctor_AS3_All_CounterObject*)counter_ptr_raw;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_3

// @f4 0x14205b720
namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_4 {
uint64_t Scaleform_HashsetCachedEntry_ctor_AS3_All_4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg3;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value2;
    if (value2 == 0) {
        return arg1;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value2 + 0x20);
    *reinterpret_cast<uint32_t*>(value2 + 0x20) = ((value4 + 1) & 0x8fbfffffu);
    return arg1;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_4

// @f4 0x14205b750
namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_5 {
struct Scaleform_HashsetCachedEntry_ctor_AS3_All_5_Struct {
    uint64_t unk00;
    uint64_t unk08;
    struct Scaleform_HashsetCachedEntry_ctor_AS3_All_5_Target {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
    }* target;
};

extern "C" Scaleform_HashsetCachedEntry_ctor_AS3_All_5_Struct* Scaleform_HashsetCachedEntry_ctor_AS3_All_5(Scaleform_HashsetCachedEntry_ctor_AS3_All_5_Struct* self, Scaleform_HashsetCachedEntry_ctor_AS3_All_5_Struct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    self->target = source->target;
    self->target->unk18++;

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_All_5

// @f4 0x14205b770
namespace ns_Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64 {
// An object with a plain (non-atomic) reference count at 0x18.
struct Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Shared
{
    uint8_t  unk00[0x18];
    uint32_t refCount; // 0x18
};

// Reasoned: a handle holding an owner and a counted reference.
struct Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle
{
    Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle(Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Shared* const& s, void* o) : owner(o), shared(s) { ++shared->refCount; }
    Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle* Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64(Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Shared* const& shared, void* owner);

    void*                 owner;  // 0x00
    uint64_t              unk08;
    Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Shared* shared; // 0x10
};

Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle* Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle::Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64(Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Shared* const& s, void* o)
{
    this->Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle::Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64_Handle(s, o);
    return this;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_Scaleform_GFx_ASString_int64

// @f4 0x14205b790
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All {
struct Data
{
    uint32_t value;
    uint8_t unknown004[0x4];
    void* pointer;
};

struct Result
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t value;
    uint8_t unknown014[0x4];
    void* pointer;
};

struct Counter
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

Result* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All(Result* result, const Data* data, void* source)
{
    result->unknown000 = source;
    result->value = data->value;
    void* pointer = data->pointer;
    result->pointer = pointer;
    if (pointer != nullptr)
    {
        Counter* counter = static_cast<Counter*>(pointer);
        counter->count = (counter->count + 1) & 0x8fbfffff;
    }
    return result;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All

// @f4 0x14205b7c0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_2 {
struct Nested
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

struct Input
{
    uint32_t* unknown000;
    Nested** unknown008;
};

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
    uint8_t unknown014[0x4];
    Nested* unknown018;
};

Object* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_2(Object* object, Input* input, void* value)
{
    object->unknown000 = value;
    object->unknown010 = *input->unknown000;
    Nested* nested = *input->unknown008;
    object->unknown018 = nested;
    if (nested != nullptr)
    {
        nested->unknown020 = (nested->unknown020 + 1) & 0x8fbfffff;
    }
    return object;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_2

// @f4 0x14205b7f0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3 {
struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
    uint32_t padding;
};

extern "C" Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Target* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3(Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Target* self, Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;

    uint64_t counter_ptr = src->unk18;
    self->unk18 = counter_ptr;

    if (counter_ptr != 0)
    {
        Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_CounterObject* counter_obj = (Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_CounterObject*)counter_ptr;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3

// @f4 0x14205b830
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_4 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

Object* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_4(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u10 = apArg1->u0;
	apThis->u18 = apArg1->u8;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_4

// @f4 0x14205b850
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_5 {
// src: REASONED initializes a value field and two fields read through the input pointers.
uintptr_t* InitializeWithIndirectQwordsAt0And10And18(uintptr_t* fields, const uintptr_t* const* source, uintptr_t value) {
    fields[0] = value;
    fields[2] = source[0][0];
    fields[3] = source[1][0];
    return fields;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_5

// @f4 0x14205b870
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_6 {
// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8And10To10And18To18(uint64_t* dest, const uint64_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
    return dest;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_6

// @f4 0x14205b8a0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_7 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void Scaleform_HashNode_ctor_AS3_All_3(void*);

Object* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_5(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	Scaleform_HashNode_ctor_AS3_All_3(&apThis->k10);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_7

// @f4 0x14205b8c0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Object k10;
};

void Scaleform_HashNode_ctor_AS3_All_4(void*);

Object* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_6(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	Scaleform_HashNode_ctor_AS3_All_4(&apThis->k10);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8

// @f4 0x14205b8e0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_9 {
// Scaleform_HashNode_ctor_AS3_All_3 copies the embedded subobject (refcounted handle).  src: modding community
void Scaleform_HashNode_ctor_AS3_All_3(void* destination, const void* source);

struct Embedded {
    // Opaque subobject copied by Scaleform_HashNode_ctor_AS3_All_3.  src: modding community
};

struct Block {
    uint64_t first;
    uint64_t second;
    Embedded embedded;
};

// Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_7: copy one block into another, then copy the embedded handle.
// src: modding community (address-bound name; real name unknown)
Block* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_7(Block* destination, const Block* source) {
    destination->first = source->first;
    destination->second = source->second;
    Scaleform_HashNode_ctor_AS3_All_3(&destination->embedded, &source->embedded);
    return destination;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_9

// @f4 0x14205ba50
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10 {
struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Src {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Ref {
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

extern "C" Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Src* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8(Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Src* self, Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Src* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Ref* ref = reinterpret_cast<Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Ref*>(self->unk10);
    ++ref->unk18;
    self->unk18 = src->unk18;
    if (self->unk18 != 0) {
        Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Ref* ref2 = reinterpret_cast<Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_8_Ref*>(self->unk18);
        ref2->unk20 = (ref2->unk20 + 1) & 0x8FBFFFFF;
    }
    self->unk20 = src->unk20;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10

// @f4 0x14205baa0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_11 {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct Flagged
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

struct Source
{
    RefCounted* ref;
    Flagged* flagged;
    uint8_t byte10;
};

struct Dest
{
    void* unk00;
    uint64_t unk08;
    RefCounted* ref;
    Flagged* flagged;
    uint8_t byte20;
};

Dest* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_9(Dest* dest, Source* source, void* value)
{
    dest->unk00 = value;

    RefCounted* ref = source->ref;
    dest->ref = ref;
    ++ref->refCount;

    Flagged* flagged = source->flagged;
    dest->flagged = flagged;
    if (flagged != 0)
    {
        uint32_t flags = flagged->flags;
        ++flags;
        flags &= 0x8fbfffff;
        flagged->flags = flags;
    }

    dest->byte20 = source->byte10;
    return dest;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_11

// @f4 0x14205bae0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_12 {
struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Outer {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner* unk10;
    Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner* unk18;
    uint8_t unk20;
};

extern "C" Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Outer* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10(Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Outer* self, void** src, void* value)
{
    self->unk00 = value;
    Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner** slot = (Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner**)*src;
    Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner* inner = *slot;
    self->unk10 = inner;
    inner->unk18++;
    Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_10_Inner* other = slot[1];
    self->unk18 = other;
    if (other != nullptr) {
        other->unk20 = (other->unk20 + 1) & 0x8FBFFFFF;
    }
    uint8_t* flag = *(uint8_t**)((uint8_t*)src + 8);
    self->unk20 = *flag;
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_12

// @f4 0x14205bb20
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_13 {
// The reference-counted object behind the pointer at +0x10.  src: reasoned name
struct Inner {
    char pad00[0x18];
    uint32_t refCount;   // +0x18
};

// The object behind the pointer at +0x18.  src: reasoned name
struct FlagsObject {
    char pad00[0x20];
    uint32_t flags;      // +0x20
};

// The copied structure.  src: reasoned name
struct Copied {
    void* first;          // +0x00
    void* second;         // +0x08
    Inner* inner;         // +0x10
    FlagsObject* flags;   // +0x18
    uint8_t last;         // +0x20
};

// Copies the structure, taking the extra references.  src: reasoned name
Copied* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_11(Copied* dest, const Copied* source)
{
    dest->first = source->first;
    dest->second = source->second;
    dest->inner = source->inner;
    ++dest->inner->refCount;

    dest->flags = source->flags;
    if (dest->flags != NULL) {
        uint32_t flags = dest->flags->flags;
        flags = (flags + 1) & 0x8fbfffff;
        dest->flags->flags = flags;
    }

    dest->last = source->last;
    return dest;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_13

// @f4 0x14205bb60
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_14 {
struct Data
{
    uint32_t value;
    uint8_t unknown004[0x4];
    void* pointer;
};

struct Result
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t value;
    uint8_t unknown014[0x4];
    void* pointer;
};

struct Counter
{
    uint8_t unknown000[0x20];
    uint32_t count;
};

Result* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_12(Result* result, const Data* data, void* source)
{
    result->unknown000 = source;
    result->value = data->value;
    void* pointer = data->pointer;
    result->pointer = pointer;
    if (pointer != nullptr)
    {
        Counter* counter = static_cast<Counter*>(pointer);
        counter->count = (counter->count + 1) & 0x8fbfffff;
    }
    return result;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_14

// @f4 0x14205bb90
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_15 {
struct Nested
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

struct Input
{
    uint32_t* unknown000;
    Nested** unknown008;
};

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
    uint8_t unknown014[0x4];
    Nested* unknown018;
};

Object* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_13(Object* object, Input* input, void* value)
{
    object->unknown000 = value;
    object->unknown010 = *input->unknown000;
    Nested* nested = *input->unknown008;
    object->unknown018 = nested;
    if (nested != nullptr)
    {
        nested->unknown020 = (nested->unknown020 + 1) & 0x8fbfffff;
    }
    return object;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_15

// @f4 0x14205bbc0
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_16 {
struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
};

struct Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_CounterObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t counter;
    uint32_t padding;
};

extern "C" Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Target* Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_14(Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Target* self, Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_Source* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;

    uint64_t counter_ptr = src->unk18;
    self->unk18 = counter_ptr;

    if (counter_ptr != 0)
    {
        Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_CounterObject* counter_obj = (Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_3_CounterObject*)counter_ptr;
        uint32_t val = counter_obj->counter;
        val++;
        val &= 0x8FBFFFFF;
        counter_obj->counter = val;
    }

    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_All_16

// @f4 0x14205bc00
namespace ns_Scaleform_HashsetEntry_ctor_AS3_All {
struct Scaleform_HashsetEntry_ctor_AS3_All_Src {
    uint64_t unk00;
    void* unk08;
};

struct Scaleform_HashsetEntry_ctor_AS3_All_Ref {
    uint8_t unk00[0x18];
    uint32_t unk18;
};

extern "C" Scaleform_HashsetEntry_ctor_AS3_All_Src* Scaleform_HashsetEntry_ctor_AS3_All(Scaleform_HashsetEntry_ctor_AS3_All_Src* self, Scaleform_HashsetEntry_ctor_AS3_All_Src* src)
{
    uint64_t val0 = src->unk00;
    self->unk00 = val0;
    void* ptr = src->unk08;
    if (ptr != nullptr)
    {
        Scaleform_HashsetEntry_ctor_AS3_All_Ref* ref = reinterpret_cast<Scaleform_HashsetEntry_ctor_AS3_All_Ref*>(ptr);
        ++ref->unk18;
    }
    ptr = src->unk08;
    self->unk08 = ptr;
    return self;
}
}   // namespace ns_Scaleform_HashsetEntry_ctor_AS3_All

// @f4 0x14205bc20
namespace ns_Scaleform_HashsetEntry_ctor_Scaleform_Ptr_Scaleform_GFx_ASStringNode_int64 {
struct RenderContext;

struct SharedRenderData
{
    unsigned char dataState[0x18];
    uint32_t referenceCount;
};

struct RenderDataOwner
{
    RenderContext* context;
    SharedRenderData* data;

    RenderDataOwner* Scaleform_HashsetEntry_ctor_Scaleform_Ptr_Scaleform_GFx_ASStringNode_int64(SharedRenderData* const& source, RenderContext* owner);
};

RenderDataOwner* RenderDataOwner::Scaleform_HashsetEntry_ctor_Scaleform_Ptr_Scaleform_GFx_ASStringNode_int64(SharedRenderData* const& source, RenderContext* owner)
{
    context = owner;
    if (source)
        ++source->referenceCount;
    data = source;
    return this;
}
}   // namespace ns_Scaleform_HashsetEntry_ctor_Scaleform_Ptr_Scaleform_GFx_ASStringNode_int64

// @f4 0x14205bc40
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All {
uint64_t * Scaleform_HashsetNodeEntry_ctor_AS3_All(uint64_t *argument1,uint32_t *argument2,uint64_t argument3)

{

  *argument1 = argument3;

  *(uint32_t *)(argument1 + 1) = *argument2;

  argument1[2] = 0;

  *(uint8_t *)(argument1 + 3) = *(uint8_t *)(argument2 + 4);

  *(uint8_t *)(argument2 + 4) = 0;

  argument1[2] = *(uint64_t *)(argument2 + 2);

  return argument1;

}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All

// @f4 0x14205bc70
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_2 {
// Stand-in for the entry's handle member: a pointer adopted from the source node plus a
// one-byte counter that lives in the pointee. Assigning adopts the target, copies the
// counter and clears the source's counter.
struct NodeHandle
{
  uint64_t *target;
  uint8_t flags;

  NodeHandle& operator=(NodeHandle& other)
  {
    target = 0;
    flags = other.flags;
    uint64_t *adopted = other.target;
    other.flags = 0;
    target = adopted;
    return *this;
  }
};

uint64_t * Scaleform_HashsetNodeEntry_ctor_AS3_All_2(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  NodeHandle *value1;
  NodeHandle &destHandle = *(NodeHandle *)&argument1[2];

  *argument1 = argument3;
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)*argument2;
  value1 = (NodeHandle *)argument2[1];
  destHandle = *value1;
  return argument1;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_2

// @f4 0x14205bca0
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_3 {
struct Scaleform_HashsetNodeEntry_ctor_AS3_All_3_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint8_t unk18;
};

extern "C" Scaleform_HashsetNodeEntry_ctor_AS3_All_3_Struct* Scaleform_HashsetNodeEntry_ctor_AS3_All_3(Scaleform_HashsetNodeEntry_ctor_AS3_All_3_Struct* self, Scaleform_HashsetNodeEntry_ctor_AS3_All_3_Struct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk10 = 0;
    self->unk18 = source->unk18;
    source->unk18 = 0;
    self->unk10 = source->unk10;

    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_3

// @f4 0x14205bcd0
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_4 {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

Object* Scaleform_HashsetNodeEntry_ctor_AS3_All_4(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	apThis->u8 = apArg1->u0;
	apThis->u10 = apArg1->u8;
	return apThis;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_4

// @f4 0x14205bcf0
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_5 {
// src: REASONED initializes a value field and two fields read through the input pointers.
uintptr_t* InitializeWithIndirectQwordsAt0And8And10(uintptr_t* fields, const uintptr_t* const* source, uintptr_t value) {
    fields[0] = value;
    fields[1] = source[0][0];
    fields[2] = source[1][0];
    return fields;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_5

// @f4 0x14205bd10
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_6 {
// src: REASONED copies the observed fields in order.
uint64_t* CopyQword0To0And8To8And10To10(uint64_t* dest, const uint64_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    return dest;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_6

// @f4 0x14205bd30
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_7 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" Dst* Scaleform_HashsetNodeEntry_ctor_AS3_All_5(Dst* self, Src* src, uint64_t value)
{
    self->unk00 = value;
    self->unk08 = src->unk00;
    void* p = reinterpret_cast<void*>(src->unk08);
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->unk10 = src->unk08;
    self->unk18 = src->unk10;
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_7

// @f4 0x14205bd80
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_8 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct Scaleform_HashsetNodeEntry_ctor_AS3_All_6_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" Scaleform_HashsetNodeEntry_ctor_AS3_All_6_Struct* Scaleform_HashsetNodeEntry_ctor_AS3_All_6(Scaleform_HashsetNodeEntry_ctor_AS3_All_6_Struct* self, void** src, void* value)
{
    self->unk00 = value;
    void* p = *src;
    self->unk08 = *reinterpret_cast<void**>(p);
    void** q = reinterpret_cast<void**>(src[1]);
    void* r = *q;
    if (r != nullptr) {
        Scaleform_GFx_Resource_AddRef(r);
    }
    self->unk10 = *q;
    self->unk18 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(q) + 8);
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_8

// @f4 0x14205bdd0
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_9 {
extern "C" void Scaleform_GFx_Resource_AddRef(void* ptr);

struct Src {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" Src* Scaleform_HashsetNodeEntry_ctor_AS3_All_7(Src* self, Src* src)
{
    self->unk00 = src->unk00;
    self->unk08 = src->unk08;
    void* p = src->unk10;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->unk10 = src->unk10;
    self->unk18 = src->unk18;
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_9

// @f4 0x14205bf00
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_10 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void Scaleform_HashNode_ctor_AS3_All_14(void*);

Object* Scaleform_HashsetNodeEntry_ctor_AS3_All_8(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	Scaleform_HashNode_ctor_AS3_All_14(&apThis->k8);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_10

// @f4 0x14205bf20
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_11 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	Member8_Object k8;
};

void Scaleform_HashNode_ctor_AS3_All_15(void*);

Object* Scaleform_HashsetNodeEntry_ctor_AS3_All_9(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u0 = auiArg2;
	Scaleform_HashNode_ctor_AS3_All_15(&apThis->k8);
	return apThis;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_11

// @f4 0x14205bf40
namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_12 {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void Scaleform_HashNode_ctor_AS3_All_14(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* Scaleform_HashsetNodeEntry_ctor_AS3_All_10(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    Scaleform_HashNode_ctor_AS3_All_14(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_AS3_All_12

// @f4 0x14205c3b0
namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ComplexFill_ctor

// @f4 0x14205c420
namespace ns_Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ASSupport_ctor

// @f4 0x14205c460
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_AbcDataBuffer_ctor

// @f4 0x14205c4b0
namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_AmpStats {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_AmpStats(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_AmpStats(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_AmpStats_ctor_Scaleform_AmpStats

// @f4 0x14205c5d0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_Abc_File_ctor

// @f4 0x14205c620
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_ctor_AS3_All

// @f4 0x14205c670
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Ptr_Scaleform_Render_Text_FontHandle {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Ptr_Scaleform_Render_Text_FontHandle(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Ptr_Scaleform_Render_Text_FontHandle(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_RefCountImpl_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Ptr_Scaleform_Render_Text_FontHandle

// @f4 0x14205c6b0
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_FontHandle_ctor_Scaleform_Render_Text_FontHandle

// @f4 0x14205c7c0
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_MemoryContextImpl_ctor

// @f4 0x14205c800
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl(const ObjectPtr& other)
{
    if (other.object)
        Scaleform_GFx_Resource_AddRef(other.object);
    object = other.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl

// @f4 0x14205c840
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_GFx_MovieDefImpl {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_GFx_MovieDefImpl(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_GFx_MovieDefImpl(Object* other)
{
    if (other)
        Scaleform_GFx_Resource_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_ctor_Scaleform_GFx_MovieDefImpl

// @f4 0x14205c8c0
namespace ns_Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor(Object* other)
{
    if (other)
        Scaleform_GFx_Resource_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ShapeBaseCharacterDef_ctor

// @f4 0x14205c920
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All {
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
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_AS3_All

// @f4 0x14205cdd0
namespace ns_Scaleform_GFx_AS3_SH1_1_bool_ctor {
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* self);
extern "C" void Scaleform_GFx_AS3_Value_SetBool(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t f10;
};

extern "C" Cls* Scaleform_GFx_AS3_SH1_1_bool_ctor(uint8_t* out, Cls** cursor)
{
    out[0] = 1;
    Cls* obj = *cursor;
    bool flag = Scaleform_GFx_AS3_Value_Convert2Boolean(obj);
    Scaleform_GFx_AS3_Value_SetBool(obj, static_cast<uint8_t>(flag));
    out[1] = obj->f10;
    *cursor = reinterpret_cast<Cls*>(reinterpret_cast<uint8_t*>(*cursor) - 0x20);
    return reinterpret_cast<Cls*>(out);
}
}   // namespace ns_Scaleform_GFx_AS3_SH1_1_bool_ctor

// @f4 0x14205dc30
namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_ctor {
extern "C" void* Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(void* self);

extern "C" void* Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_ctor(void** self, void* arg)
{
    if (arg != nullptr) {
        *self = Scaleform_RefCountWeakSupportImpl_CreateWeakProxy(arg);
    } else {
        *self = nullptr;
    }
    return self;
}
}   // namespace ns_Scaleform_WeakPtr_Scaleform_GFx_DisplayObject_ctor

// @f4 0x14205dcc0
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
    virtual bool IsReady();
};
void Scaleform_RefCountImpl_AddRef(ASSupport*);

class ASMovieRootBase
{
public:
    ASMovieRootBase(ASSupport* asSupport);
    volatile const void* const* vtable;   // 0x00
    volatile int32_t refCount;            // 0x08
    void* pMovieImpl;            // 0x10
    ASSupport* pASSupport;       // 0x18
    bool AVMVersion;             // 0x20
};

ASMovieRootBase::ASMovieRootBase(ASSupport* asSupport)
{
    vtable = Scaleform_RefCountImplCore_vftable;
    refCount = 1;
    pMovieImpl = 0;
    vtable = Scaleform_GFx_ASMovieRootBase_vftable;
    if (asSupport)
        Scaleform_RefCountImpl_AddRef(asSupport);
    pASSupport = asSupport;
    AVMVersion = asSupport->IsReady();
}
}}
}   // namespace ns_Scaleform_GFx_ASMovieRootBase_ctor

// @f4 0x14205dd20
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

// @f4 0x14205de10
namespace ns_Scaleform_GFx_ASString_ctor_Scaleform_GFx_ASString {
// A reference-counted object with its count at +0x18.
struct Counted
{
	void* unk00;
	void* unk08;
	void* unk10;
	unsigned int m_refCount;  // 18
};

// A pointer that holds a reference on its object.
struct CountedPtr
{
	Counted* m_object;  // 00

	CountedPtr& Scaleform_GFx_ASString_ctor(const CountedPtr& a_other);
};

// Takes the other pointer's object and adds a reference to it.
CountedPtr& CountedPtr::Scaleform_GFx_ASString_ctor(const CountedPtr& a_other)
{
	m_object = a_other.m_object;
	++m_object->m_refCount;
	return *this;
}
}   // namespace ns_Scaleform_GFx_ASString_ctor_Scaleform_GFx_ASString

// @f4 0x14205de20
namespace ns_Scaleform_GFx_ASString_ctor_Scaleform_GFx_ASStringNode {
struct Object
{
    unsigned __int64 field00, field08, field10;
    unsigned int references;
};

// src: reasoned - stores an object pointer and increments its reference count.
Object** StoreAndRetainObject(Object** destination, Object* object)
{
    *destination = object;
    ++object->references;
    return destination;
}
}   // namespace ns_Scaleform_GFx_ASString_ctor_Scaleform_GFx_ASStringNode

// @f4 0x14205de30
namespace ns_Scaleform_GFx_ASStringNodeHolder_ctor {
void* Scaleform_GFx_ASStringNodeHolder_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_Scaleform_GFx_ASStringNodeHolder_ctor

// @f4 0x14205de40
namespace ns_Scaleform_GFx_AS3_ASVM_ctor {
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
void* InitializeFlashClassCache(void* vm, void* owner, void* movie, void* script, void* library) {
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
}   // namespace ns_Scaleform_GFx_AS3_ASVM_ctor

// @f4 0x14205e4f0
namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_ctor {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x168];
	unsigned __int64 u170;
	unsigned __int64 u178;
};

extern char Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable[];
void Scaleform_GFx_AS3_Abc_File_ctor();
void Scaleform_GFx_Resource_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_AddRef(unsigned __int64);

Object* Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Scaleform_GFx_AS3_Abc_File_ctor();
	apThis->p0 = Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_vftable;
	if (auiArg1)
	{
	Scaleform_GFx_Resource_AddRef(auiArg1);
	}
	apThis->u170 = auiArg1;
	if (auiArg2)
	{
	Scaleform_RefCountImpl_AddRef(auiArg2);
	}
	apThis->u178 = auiArg2;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ASVM_AbcFileWithMovieDef_ctor

// @f4 0x14205e5b0
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
    int m28;
    unsigned char m2c;
    uint8_t pad2d[0x3];
    int m30;
    uint8_t pad34[0x4];
    unsigned int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    void* m60;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object2*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountNTSImpl_Release(void*);

void* Scaleform_GFx_AS3_MovieRoot_ActionEntry_ctor(Object* apArg1)
{
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0;
    apArg1->m30 = 0xff00;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m60 = 0;
    (&apArg1->m0)[0] = 0;
    apArg1->m8 = 0;
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (void*)((uint8_t*)apArg1->m18 - 1);
        }
        else
        {
            Object2* sub = (Object2*)apArg1->m18;
            if ((sub->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg1->m18;
                sub->m20 = sub->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((Object2*)value4);
            }
        }
        (&apArg1->m18)[0] = 0;
    }
    (&apArg1->m58)[0] = 0;
    uint32_t value = apArg1->m38;
    if ((int)(value & 0x1f) > 9)
    {
        if (((uint8_t)(value >> 9) & 1) != 0)
        {
            void* value7 = apArg1->m40;
            if (--(*(int*)apArg1->m40) == 0)
            {
                Scaleform_Memory_pGlobalHeap->vf12(value7);
            }
            (&apArg1->m38)[0] &= -0x220;
            (&apArg1->m40)[0] = 0;
            (&apArg1->m48)[0] = 0;
            (&apArg1->m50)[0] = 0;
        }
        else
        {
            Scaleform_GFx_AS3_Value_ReleaseInternal(&apArg1->m38);
        }
    }
    (&apArg1->m38)[0] &= -0x20;
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m60);
    }
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_ctor

// @f4 0x14205e7a0
namespace ns_Scaleform_Render_Text_Allocator_ctor {
extern uint8_t Scaleform_Render_Text_Allocator_vftable[];
void Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap(uint64_t, uint64_t);

uint64_t * Scaleform_Render_Text_Allocator_ctor(uint64_t *arg1,uint64_t arg2,uint8_t arg3)
{
  *(uint32_t *)(arg1 + 1) = 1;
  *arg1 = (uint64_t)Scaleform_Render_Text_Allocator_vftable;
  arg1[2] = 0;
  arg1[3] = 0;
  *(uint32_t *)(arg1 + 4) = 100;
  *(uint32_t *)((int64_t)arg1 + 0x24) = 100;
  *(uint32_t *)(arg1 + 5) = 1;
  arg1[6] = arg2;
  Scaleform_Render_Text_TextFormat_ctor_Scaleform_MemoryHeap((uint64_t)(arg1 + 7), (uint64_t)(arg2));
  *(uint8_t *)(arg1 + 0x11) = arg3;
  return arg1;
}
}   // namespace ns_Scaleform_Render_Text_Allocator_ctor

// @f4 0x14205e810
namespace ns_Scaleform_AmpMovieObjectDesc_ctor {
// src: PC_PDB_2019 0x14205e810
// Scaleform::AmpMovieObjectDesc::AmpMovieObjectDesc()

extern "C" {
extern char Scaleform_RefCountImplCore_vftable[];
extern char Scaleform_AmpMovieObjectDesc_vftable[];
void Scaleform_StringLH_ctor_void(void*);
}

namespace Scaleform {
typedef void* volatile VolatilePtr;
inline void storeVt1(void* vt, uintptr_t p) { *(VolatilePtr*)(p - 0x10) = vt; }
class AmpMovieObjectDesc {
public:
    AmpMovieObjectDesc();
    void** vftable;
    uint32_t refCount;
    char pad0c[4];
    char description[8];
    struct ChildrenType { void* data; size_t count; size_t capacity; } children;
};
}
Scaleform::AmpMovieObjectDesc::AmpMovieObjectDesc() {
    Scaleform::storeVt1((void*)Scaleform_RefCountImplCore_vftable, (uintptr_t)this + 0x10);
    uintptr_t p = (uintptr_t)this + 0x10;
    *(uint32_t*)(p - 8) = 1;
    *(Scaleform::VolatilePtr*)(p - 0x10) = (void*)Scaleform_AmpMovieObjectDesc_vftable;
    Scaleform_StringLH_ctor_void((void*)p);
    children.data = 0; children.count = 0; children.capacity = 0;
}
}   // namespace ns_Scaleform_AmpMovieObjectDesc_ctor

// @f4 0x14205e860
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
    uint64_t unk88;
};

struct Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Obj {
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
    uint64_t unk88;
};

struct Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Arg {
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
};

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor(Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Obj* self, Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Arg* arg)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(self, arg, &Scaleform_GFx_AS3_InstanceTraits_Anonimous_CInfo);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
    Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub* sub = *(Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor_Sub**)((uint8_t*)arg->unk1d8 + 0xc8);
    if (sub->unk88 == 0) {
        void** vtable = *(void***)sub;
        typedef void (*FUN_VTBL)(void*);
        ((FUN_VTBL)vtable[0x50 / 8])(sub);
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr((uint8_t*)self + 0x88, (void*)sub->unk88);
    self->unk00 = (uint64_t)&Scaleform_GFx_AS3_InstanceTraits_Anonimous_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Anonimous_ctor

// @f4 0x14205e900
namespace ns_Scaleform_GFx_AS3_AvmBitmap_ctor {
// Reference-holding pointer member.
template <class T>
struct Ptr
{
    T* object;

    T* operator->() const { return object; }
};

// Resource id: passed by value through a copy (user-declared copy constructor).
struct ResourceId
{
    uint32_t id;

    ResourceId(const ResourceId& other) : id(other.id) {}
    bool IsValid() const { return id != 0x40000; }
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
    uint32_t type;
    Resource* resource;

    ResourceHandle() : type(0), resource(0) {}
    Resource* GetResource(void* binding) const;
    void Release()
    {
        if (type == 0 && resource)
            Scaleform_GFx_Resource_Release(resource);
    }
};

struct ResourceLib
{
    bool Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle(ResourceHandle* handle, ResourceId id);
};

struct LoaderState
{
    uint8_t unk00[0x40];
    Ptr<ResourceLib> library;

    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return library->Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle(handle, id); }
};

struct BindData
{
    uint8_t unk00[0x18];
    LoaderState* state;
    uint8_t unk20[0x10];
    uint8_t binding[8];

    LoaderState* GetDataDef() const { return state; }
};

struct MovieDefImpl
{
    uint8_t unk00[0x38];
    BindData* bindData;

    LoaderState* GetDataDef() const { return bindData->GetDataDef(); }
};

struct CreateInfo
{
    void* unk00;
    MovieDefImpl* bindDefImpl;
    Resource* defaultResource;
};

extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_2[];
extern const void* Scaleform_GFx_AS3_AvmBitmap_vftable_3[];

struct Base90
{
    const void* const* vtable;

    void Scaleform_GFx_AS3_AvmDisplayObj_ctor(void* owner);
};

struct ResourceObject
{
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* vtable18;
    uint8_t unk20[0x70];
    Base90 base90;
    uint8_t unk98[0x30];
    MovieDefImpl* defImpl;
    Resource* resource;

    ResourceObject* Scaleform_GFx_AS3_AvmBitmap_ctor(void* movie, CreateInfo* info, void* parent, ResourceId id);
};

void Scaleform_GFx_DisplayObject_ctor(ResourceObject* self, void* movie, void* parent, ResourceId id);

// Builds the object on its two bases, keeps a reference to the binding movie definition and
// takes the image resource named by id (or the creation default) when it is an image.
ResourceObject* ResourceObject::Scaleform_GFx_AS3_AvmBitmap_ctor(void* movie, CreateInfo* info, void* parent, ResourceId id)
{
    Scaleform_GFx_DisplayObject_ctor(this, movie, parent, id);
    base90.Scaleform_GFx_AS3_AvmDisplayObj_ctor(this);
    vtable = Scaleform_GFx_AS3_AvmBitmap_vftable;
    vtable18 = Scaleform_GFx_AS3_AvmBitmap_vftable_2;
    base90.vtable = Scaleform_GFx_AS3_AvmBitmap_vftable_3;

    MovieDefImpl** slot = &defImpl;
    MovieDefImpl* impl = info->bindDefImpl;
    if (impl)
        Scaleform_GFx_Resource_AddRef(impl);
    *slot = impl;
    resource = 0;

    Resource* found = info->defaultResource;
    if (id.IsValid())
    {
        ResourceHandle handle;
        if (defImpl->GetDataDef()->GetResourceHandle(&handle, id))
            found = handle.GetResource(defImpl->bindData->binding);
        handle.Release();
    }
    if (found && (found->GetResourceTypeCode() & 0xff00) == 0x100)
    {
        Scaleform_GFx_Resource_AddRef(found);
        if (resource)
            Scaleform_GFx_Resource_Release(resource);
        resource = found;
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmBitmap_ctor

// @f4 0x14205ea50
namespace ns_Scaleform_GFx_AS3_AvmButton_ctor {
extern unsigned char Scaleform_GFx_AS3_AvmButton_vftable[];
extern unsigned char Scaleform_GFx_AS3_AvmButton_vftable_2[];
extern unsigned char Scaleform_GFx_AS3_AvmButton_vftable_3[];

void Scaleform_GFx_AS3_AvmDisplayObj_ctor();

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x30];
    void* unknown038;
    uint8_t unknown040[2];
    uint8_t unknown042[6];
    void* unknown048;
};

struct Target
{
    uint8_t unknown000[0xb8];
    uint32_t unknown0b8;
    int16_t unknown0bc;
};

Object* Scaleform_GFx_AS3_AvmButton_ctor(Object* object, Target* target)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor();
    object->unknown040[0] = 0;
    object->unknown040[1] = 0;
    target->unknown0bc = -1;
    object->unknown000 = Scaleform_GFx_AS3_AvmButton_vftable;
    object->unknown038 = Scaleform_GFx_AS3_AvmButton_vftable_2;
    object->unknown048 = Scaleform_GFx_AS3_AvmButton_vftable_3;
    target->unknown0b8 |= 0x60;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmButton_ctor

// @f4 0x14205eac0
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

// @f4 0x14205eb90
namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ctor {
extern const void* Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable[];
extern const void* Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_2[];
extern const void* Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_3[];

struct DisplayState
{
    void SetDepth(int16_t depth)
    {
        const size_t depthOffset = 0xbc;
        *reinterpret_cast<int16_t*>(reinterpret_cast<char*>(this) + depthOffset) = depth;
    }
};

struct DisplayAdapter
{
    const void* displayDispatch;
    void* resource;
    void* parent;
    DisplayState* state;
    void* eventContext;
    void* movieContext;
    bool eventPending;
    const void* eventDispatch;
    bool hasFocus;
    bool handlesInput;
    const void* interactionDispatch;
};

void Scaleform_GFx_AS3_AvmDisplayObj_ctor(DisplayAdapter* adapter, DisplayState* state);

DisplayAdapter* Scaleform_GFx_AS3_AvmDisplayObjContainer_ctor(DisplayAdapter* adapter, DisplayState* state)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(adapter, state);
    adapter->hasFocus = false;
    adapter->handlesInput = false;
    state->SetDepth(-1);
    adapter->displayDispatch = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable;
    adapter->eventDispatch = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_2;
    adapter->interactionDispatch = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_3;
    return adapter;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmDisplayObjContainer_ctor

// @f4 0x14205ec00
namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ctor {
struct AvmInteractiveObj;
struct Object2;

struct AvmInteractiveObj
{
    void* m0; // +0x0
    char pad8[0x30];
    void* m38; // +0x38
    uint8_t m40;
    uint8_t m40_hi; // +0x40
};

struct Object2
{
    uint8_t pad0[0xbc];
    short mbc; // +0xbc
};

extern unsigned char Scaleform_GFx_AS3_AvmInteractiveObj_vftable[];
extern unsigned char Scaleform_GFx_AS3_AvmInteractiveObj_vftable_2[];
void Scaleform_GFx_AS3_AvmDisplayObj_ctor(void*, void*);

void* Scaleform_GFx_AS3_AvmInteractiveObj_ctor(AvmInteractiveObj* apThis, Object2* pdispObj)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(apThis, pdispObj);
    apThis->m40 = 0x0; apThis->m40_hi = 0x0;
    apThis->m0 = Scaleform_GFx_AS3_AvmInteractiveObj_vftable;
    apThis->m38 = Scaleform_GFx_AS3_AvmInteractiveObj_vftable_2;
    pdispObj->mbc = -1;
    return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmInteractiveObj_ctor

// @f4 0x14205ec60
namespace ns_Scaleform_GFx_AS3_AvmLoader_ctor {
// AS3::AvmDisplayObjContainer vftables (AvmInteractiveObjBase part, AvmDisplayObjContainerBase part)
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_2[];
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_3[];
// AS3::AvmLoader vftables (DisplayObjContainer parts, AvmDisplayObjContainer parts)
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_2[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_3[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_4[];
extern const void* const Scaleform_GFx_AS3_AvmLoader_vftable_5[];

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
                    static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_2;
                    static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_3;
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
                DisplayObjContainer::vfptr = Scaleform_GFx_AS3_AvmLoader_vftable;
                vfptr18 = Scaleform_GFx_AS3_AvmLoader_vftable_2;
                static_cast<AvmDisplayObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmLoader_vftable_3;
                static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmLoader_vftable_4;
                static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmLoader_vftable_5;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmLoader_ctor

// @f4 0x14205ed20
namespace ns_Scaleform_GFx_AS3_AvmSprite_ctor {
// AS3::AvmDisplayObjContainer vftables (AvmInteractiveObjBase part, AvmDisplayObjContainerBase part)
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_2[];
extern const void* const Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_3[];
// AS3::AvmSprite vftables (AvmDisplayObj, AvmInteractiveObjBase, AvmDisplayObjContainerBase, AvmSpriteBase parts)
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable[];
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_2[];
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_3[];
extern const void* const Scaleform_GFx_AS3_AvmSprite_vftable_4[];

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
        FixedBitSetLH(unsigned numBits) : NumBits(numBits)
        {
            unsigned bytes = (numBits + 7) / 8;
            pData = (unsigned char*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bytes, AllocInfo(Stat));
            memset(pData, 0, bytes);
        }

        unsigned char* pData;
        unsigned NumBits;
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
                    static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_2;
                    static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmDisplayObjContainer_vftable_3;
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
                  InitActionsExecuted((static_cast<AvmDisplayObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable,
                                       static_cast<AvmInteractiveObjBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_2,
                                       static_cast<AvmDisplayObjContainerBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_3,
                                       static_cast<AvmSpriteBase*>(this)->vfptr = Scaleform_GFx_AS3_AvmSprite_vftable_4,
                                       GetSprite()->pDef->GetFrameCount())),
                  Flags(0)
            {
                GetSprite()->SetLoaded(false);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmSprite_ctor

// @f4 0x14205ee00
namespace ns_Scaleform_GFx_AS3_AvmStage_ctor {
struct ObjectA
{
    void* vtable;
    uint8_t unk08[0x38 - 0x08];
    void* unk38;
    uint8_t unk40;
    uint8_t unk40_hi;
    uint8_t unk42[0x48 - 0x42];
    void* unk48;
};

struct ObjectB
{
    uint8_t unk00[0xbc];
    int16_t unkbc;
};

extern uint8_t Scaleform_GFx_AS3_AvmStage_vftable;
extern uint8_t Scaleform_GFx_AS3_AvmStage_vftable_2;
extern uint8_t Scaleform_GFx_AS3_AvmStage_vftable_3;

void Scaleform_GFx_AS3_AvmDisplayObj_ctor(ObjectA* object, ObjectB* other);

ObjectA* Scaleform_GFx_AS3_AvmStage_ctor(ObjectA* object, ObjectB* other)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(object, other);
    object->unk40 = 0x0; object->unk40_hi = 0x0;
    other->unkbc = -1;
    object->vtable = &Scaleform_GFx_AS3_AvmStage_vftable;
    object->unk38 = &Scaleform_GFx_AS3_AvmStage_vftable_2;
    object->unk48 = &Scaleform_GFx_AS3_AvmStage_vftable_3;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmStage_ctor

// @f4 0x14205ee60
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

// @f4 0x14205ee90
namespace ns_Scaleform_GFx_AS3_AvmTextField_ctor {
// Vtables of the three bases (no RTTI for these classes).
extern void* const Scaleform_GFx_AS3_AvmTextField_vftable[];
extern void* const Scaleform_GFx_AS3_AvmTextField_vftable_2[];
extern void* const Scaleform_GFx_AS3_AvmTextField_vftable_3[];

struct NodeOwner {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    uint32_t unk0B8;
    int16_t index;          // 0xBC
    uint16_t unk0BE;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    uint32_t unk0F8;
    uint32_t flags;         // 0xFC
};

struct OwnedNode;
OwnedNode* Scaleform_GFx_AS3_AvmDisplayObj_ctor(OwnedNode* self, NodeOwner* owner);
void Scaleform_GFx_TextField_SetSelection(NodeOwner* owner, void* first, void* second);

struct OwnedNode {
    void* const* vtable0;   // 0x00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* const* vtable38;  // 0x38
    uint8_t active;         // 0x40
    uint8_t pending;        // 0x41
    uint16_t unk42;
    uint32_t unk44;
    void* const* vtable48;  // 0x48

    OwnedNode* Scaleform_GFx_AS3_AvmTextField_ctor(NodeOwner* owner);
};

// Constructs the node on top of its base, detaches the owner's index and flags the owner for an update.
OwnedNode* OwnedNode::Scaleform_GFx_AS3_AvmTextField_ctor(NodeOwner* owner)
{
    Scaleform_GFx_AS3_AvmDisplayObj_ctor(this, owner);
    active = 0;
    pending = 0;
    owner->index = -1;
    vtable0 = Scaleform_GFx_AS3_AvmTextField_vftable;
    vtable38 = Scaleform_GFx_AS3_AvmTextField_vftable_2;
    vtable48 = Scaleform_GFx_AS3_AvmTextField_vftable_3;
    owner->flags |= 2;
    Scaleform_GFx_TextField_SetSelection(owner, 0, 0);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ctor

// @f4 0x14205f360
namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_Scaleform_GFx_AS3_CallFrame {
struct ObservedLayout2 {
    uint8_t field0;
    uint8_t unknown1[7];
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint32_t field30;
    uint8_t unknown34[4];
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint32_t field68;
    uint8_t unknown6c[4];
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
};

struct ObservedLayout1 {
    uint8_t field0;
    uint8_t field1;
    uint8_t unknown2[6];
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint32_t field30;
    uint8_t unknown34[4];
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint32_t field68;
    uint8_t unknown6c[4];
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
};

uint64_t Scaleform_GFx_AS3_CallFrame_ctor_Scaleform_GFx_AS3_CallFrame(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint8_t value1 = typed2->field0;
    typed1->field1 = 1;
    typed1->field0 = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint64_t value91 = typed2->field8;
    typed1->field8 = value91;
    const uint64_t value171 = typed2->field10;
    typed1->field10 = value171;
    const uint64_t value251 = typed2->field18;
    typed1->field18 = value251;
    const uint64_t value331 = typed2->field20;
    typed1->field20 = value331;
    const uint64_t value411 = typed2->field28;
    typed1->field28 = value411;
    const uint32_t value491 = typed2->field30;
    typed1->field30 = value491;
    const uint64_t value551 = typed2->field38;
    typed1->field38 = value551;
    const uint64_t value631 = typed2->field40;
    typed1->field40 = value631;
    const uint64_t value711 = typed2->field48;
    typed1->field48 = value711;
    const uint64_t value791 = typed2->field50;
    typed1->field50 = value791;
    const uint64_t value871 = typed2->field58;
    typed1->field58 = value871;
    if (!(value871 == 0)) {
        const uint32_t value1001 = *reinterpret_cast<const uint32_t*>(value871 + 0x20);
        *reinterpret_cast<uint32_t*>(value871 + 0x20) = ((value1001 + 1) & 0x8fbfffffu);
    }
    const uint64_t value1151 = typed2->field60;
    typed1->field60 = value1151;
    const uint32_t value1231 = typed2->field68;
    typed1->field68 = value1231;
    const uint64_t value1291 = typed2->field70;
    typed1->field70 = value1291;
    const uint64_t value1371 = typed2->field78;
    typed1->field78 = value1371;
    const uint64_t value1451 = typed2->field80;
    typed1->field80 = value1451;
    const uint32_t value1591 = typed2->field68;
    if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value1591 >> 9)) & 1) == 0)) {
            const uint64_t value1841 = typed2->field70;
            *reinterpret_cast<uint32_t*>(value1841) = (*reinterpret_cast<const uint32_t*>(value1841) + 1);
        } else {
            if (!((value1591 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value1591 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value1591 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value2111 = typed2->field80;
                            if (!(value2111 == 0)) {
                                const uint32_t value2231 = *reinterpret_cast<const uint32_t*>(value2111 + 0x20);
                                *reinterpret_cast<uint32_t*>(value2111 + 0x20) = ((value2231 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value2421 = typed2->field78;
                        if (!(value2421 == 0)) {
                            const uint32_t value2511 = *reinterpret_cast<const uint32_t*>(value2421 + 0x20);
                            *reinterpret_cast<uint32_t*>(value2421 + 0x20) = ((value2511 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value2701 = typed2->field78;
                *reinterpret_cast<uint32_t*>(value2701 + 0x18) = (*reinterpret_cast<const uint32_t*>(value2701 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_Scaleform_GFx_AS3_CallFrame

// @f4 0x14205f480
namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_AS3_All {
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

__int64 Scaleform_GFx_AS3_CallFrame_ctor_AS3_All(__int64 a0, __int64 a1, __int64 a2, int a3, unsigned char a4, __int64 a5, __int64 a6)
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
    v1004 = (unsigned int)((unsigned char)(a4));
    *(unsigned char*)((char*)((__int64)(a0)) + 1) = (unsigned char)((unsigned char)0);
    v1005 = (__int64)((__int64)(a0));
    *(unsigned char*)((char*)((__int64)(a0))) = (unsigned char)((unsigned char)(v1004));
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1007 = (__int64)(*(__int64*)((char*)(v1006) + 144));
    *(__int64*)((char*)((__int64)(a0)) + 16) = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)(a0)) + 8) = (__int64)(v1007);
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1009 = (__int64)(v1008 + (__int64)96);
    {
        __int64& a0_in1 = a0;
        __int64& v1009_in1 = v1009;
        __int64& v1010_in1 = v1010;
        __int64& a2_in1 = a2;
        __int64& v1011_in1 = v1011;
        __int64& v1012_in1 = v1012;
        __int64& a5_in1 = a5;
        *(__int64*)((char*)((__int64)(a0_in1)) + 24) = (__int64)(v1009_in1);
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a2_in1)) + 40));
        v1011_in1 = (__int64)(*(__int64*)((char*)(v1010_in1) + 48));
        v1012_in1 = (__int64)((__int64)(a5_in1));
    }
    *(__int64*)((char*)(v1005) + 40) = (__int64)((__int64)(a2));
    *(__int64*)((char*)(v1005) + 56) = (__int64)(v1012);
    v1013 = (__int64)((__int64)(a6));
    *(__int64*)((char*)(v1005) + 32) = (__int64)(v1011);
    *(__int64*)((char*)(v1005) + 64) = (__int64)(v1013);
    *(int*)((char*)(v1005) + 48) = (int)((unsigned int)(a3));
    v1014 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
    v1015 = (__int64)(v1014 + (__int64)136);
    *(__int64*)((char*)(v1005) + 72) = (__int64)(v1015);
    (&((CallFrameStub*)v1005)->DefXMLNamespace)[0] = (__int64)((__int64)0);
    v1016 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    *(int*)((char*)(v1005) + 104) = (int)(v1016);
    v1017 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
    *(__int64*)((char*)(v1005) + 112) = (__int64)(v1017);
    v1018 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
    *(__int64*)((char*)(v1005) + 120) = (__int64)(v1018);
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 24));
    *(__int64*)((char*)(v1005) + 128) = (__int64)(v1019);
    v1020 = (unsigned int)(*(int*)((char*)((__int64)(a1))));
    v1021 = (unsigned int)(v1020);
    v1022 = (unsigned int)(v1021 & (unsigned int)31);
    unsigned int v1027;
    if ((int)(v1022) > (int)9) {
        v1023 = (unsigned int)(v1020 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1023) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1024 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 8));
            *(int*)((char*)(v1024)) += (int)1;
            goto L14205f56e;
        }
        if (v1022 != (unsigned int)10) {
            if ((int)(v1022) <= (int)10) goto L14205f56e;
            if ((int)(v1022) > (int)15) {
                if ((int)(v1022) > (int)17) goto L14205f56e;
                v1025 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 24));
            } else {
                v1025 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
            }
            if (v1025 == (__int64)0) goto L14205f56e;
            v1026 = (unsigned int)(*(int*)((char*)(v1025) + 32));
            v1027 = (unsigned int)(v1026 + (unsigned int)1);
            v1028 = (unsigned int)(v1027 & (unsigned int)(-1883242497));
            *(int*)((char*)(v1025) + 32) = (int)(v1028);
            goto L14205f56e;
        }
        v1029 = (__int64)(*(__int64*)((char*)((__int64)(a1)) + 16));
        *(int*)((char*)(v1029) + 24) += (int)1;
    }
    L14205f56e:;
    v1030 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 40));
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
        v1087 = (__int64)((__int64)&a5);
        if (v1087 != v1071) {
            v1088 = (__int64)(*(__int64*)((char*)(v1071)));
            if (v1088 != (__int64)0) {
                t19 = (unsigned char)((unsigned char)(v1088) & (unsigned char)1);
                if (t19 != (unsigned char)0) {
                    v1089 = (__int64)(v1088 + (__int64)(-1));
                    *(__int64*)((char*)(v1071)) = (__int64)(v1089);
                    goto L14205f60d;
                }
                v1090 = (unsigned int)(*(int*)((char*)(v1088) + 32));
                t21 = (unsigned int)(v1090 & (unsigned int)4194303);
                if (t21 != (unsigned int)0) {
                    v1091 = (unsigned int)(v1090 - (unsigned int)1);
                    *(int*)((char*)(v1088) + 32) = (int)(v1091);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((__int64)(v1088));
                }
            }
            L14205f60d:;
            *(__int64*)((char*)(v1071)) = (__int64)((__int64)0);
        }
    }
    v1107 = (__int64)(v1005);
    return (__int64)(v1107);
}
}   // namespace ns_Scaleform_GFx_AS3_CallFrame_ctor_AS3_All

// @f4 0x14205f680
namespace ns_Scaleform_GFx_CharPosInfo_ctor_Scaleform_GFx_CharPosInfo {
struct Shared;

struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    Shared* shared;   // 0x40
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint64_t unk58;
    uint16_t unk60;
    uint16_t unk62;
    uint8_t unk64;
    uint8_t unk65;
};

void Scaleform_RefCountImpl_AddRef(Shared* shared);

Record* Scaleform_GFx_CharPosInfo_ctor(Record* self, const Record* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    self->unk10 = other->unk10;
    self->unk18 = other->unk18;
    self->unk20 = other->unk20;
    self->unk24 = other->unk24;
    self->unk28 = other->unk28;
    self->unk2c = other->unk2c;
    self->unk30 = other->unk30;
    self->unk34 = other->unk34;
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    if (other->shared)
        Scaleform_RefCountImpl_AddRef(other->shared);
    self->shared = other->shared;
    self->unk48 = other->unk48;
    self->unk4c = other->unk4c;
    self->unk50 = other->unk50;
    self->unk58 = other->unk58;
    self->unk60 = other->unk60;
    self->unk62 = other->unk62;
    self->unk64 = other->unk64;
    self->unk65 = other->unk65;
    return self;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_ctor_Scaleform_GFx_CharPosInfo

// @f4 0x14205f740
namespace ns_Scaleform_GFx_CharPosInfo_ctor_void {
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
    float m[8];              // 0x20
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
    this->m[0] = 1.0f;
    this->m[1] = 0.0f;
    this->m[2] = 0.0f;
    this->m[3] = 0.0f;
    this->m[4] = 0.0f;
    this->m[5] = 1.0f;
    this->m[6] = 0.0f;
    this->m[7] = 0.0f;
    this->pFilters = 0;
    this->CharacterId = 0x40000;
    this->ClipFlags = 0;
    this->RatioDepth = 0;
    this->ClassName = 0;
    this->BlendMode = 0;
    this->Visible = 1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_ctor_void

// @f4 0x14205f840
namespace ns_Scaleform_GFx_AS3_Class_ctor {
struct Object;
struct Object2;
struct Class;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
    uint8_t pad24[0x5c];
    Object2* m80; // +0x80
    uint8_t pad88[0x8];
    Object4* m90; // +0x90
    uint8_t pad98[0x30];
    Object7* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Class
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x10];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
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
    virtual void* vf10(Object*, void*);
    uint8_t pad8[0x80];
    void* m88; // +0x88
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object7
{
    uint8_t pad0[0x88];
    Object8* m88; // +0x88
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char Scaleform_GFx_AS3_Object_vftable[];
extern unsigned char Scaleform_GFx_AS3_Class_vftable[];
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void* Scaleform_GFx_AS3_Class_ctor(Class* apThis, Object* t)
{
    void* value2 = t->m80->m18;
    apThis->m20 = 1;
    (&apThis->m0)[0] = Scaleform_GFx_AS3_Object_vftable;
    apThis->m8 = value2;
    apThis->m28 = t;
    t->m20 = (t->m20 + 1) & 0x8fbfffff;
    apThis->m30 = 0;
    (&apThis->m0)[0] = Scaleform_GFx_AS3_Class_vftable;
    apThis->m38 = 0;
    Object6* value7;
    if (t->m90 != 0)
    {
        Object5* value6 = t->m90->mc8;
        if (t->m90->mc8->m88 == 0)
        {
            void* value4 = t->m90->mc8;
            t->m90->mc8->vf10(t, value2);
            value6 = (Object5*)value4;
        }
        value7 = (Object6*)value6->m88;
    }
    else
    {
        value7 = 0;
    }
    apThis->m40 = value7;
    if (value7 != 0)
    {
        value7->m20 = (value7->m20 + 1) & 0x8fbfffff;
    }
    apThis->m48 = 0;
    void* value17 = t->mc8;
    if ((void*)apThis != (void*)t->mc8->m88)
    {
        Object7* value16 = t->mc8;
        if (t->mc8->m88 != 0)
        {
            void* value15;
            if ((((unsigned __int64)t->mc8->m88) & 1) != 0)
            {
                void* value10 = t->mc8;
                t->mc8->m88 = (Object8*)((uint8_t*)t->mc8->m88 - 1);
                value15 = value10;
            }
            else
            {
                void* value14 = t->mc8;
                if ((t->mc8->m88->m20 & 0x3fffff) != 0)
                {
                    void* value11 = t->mc8->m88;
                    void* value12 = t->mc8;
                    t->mc8->m88->m20 = t->mc8->m88->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value11);
                    value14 = value12;
                }
                value15 = value14;
            }
            value16 = (Object7*)value15;
        }
        value16->m88 = (Object8*)apThis;
        value17 = value16;
    }
    return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Class_ctor

// @f4 0x14205fa60
namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor {
// Same code as 0x1400aa410 (matched). Original name unknown.

struct Integer {
    int value;
};

Integer* Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor

// @f4 0x14205fd00
namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor {
// Source record: two pointer-sized values pulled out of the caller's record.
struct InitSource {
    void* first;
    void* second;
};

// Destination object: three leading pointer-sized slots are cleared.
struct InitTarget {
    void* slot0;
    void* slot1;
    void* slot2;
};

extern "C" void Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(void* target, void* first, void* second);

// Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor: clear the target's head, then seed it from the source record.
InitTarget* Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor(InitTarget* target, const InitSource* source)
{
    target->slot0 = NULL;
    target->slot1 = NULL;
    target->slot2 = NULL;
    Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(target, source->first, source->second);
    return target;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_MethodBodyInfo_Exception_ctor

// @f4 0x14205fd60
namespace ns_Scaleform_GFx_AS3_Abc_File_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14205fd60 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_GFx_AS3_Abc_File_vftable[];
uint8_t* Scaleform_String_ctor_void(uint8_t*);
uint8_t* Scaleform_GFx_AS3_Abc_ConstPool_ctor(uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_GFx_AS3_Abc_File_ctor(uint8_t* a0)
{
    *(uint64_t*)(a0) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(a0))->f = 1;
    *(uint32_t*)(a0 + 0x10) = 0;
    *(uint64_t*)(a0) = (uint64_t)Scaleform_GFx_AS3_Abc_File_vftable;
    Scaleform_String_ctor_void((a0 + 0x18));
    Scaleform_GFx_AS3_Abc_ConstPool_ctor((a0 + 0x28));
    *(uint64_t*)(a0 + 0xe0) = (uint64_t)0;
    *(uint64_t*)(a0 + 0xe8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0xf0) = (uint64_t)0;
    *(uint64_t*)(a0 + 0xf8) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x100) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x108) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x110) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x118) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x120) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x128) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x130) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x138) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x140) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x148) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x150) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x158) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x160) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x168) = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace ns_Scaleform_GFx_AS3_Abc_File_ctor

// @f4 0x14205fe30
namespace ns_Scaleform_Render_FillStyleType_ctor {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct Scaleform_Render_FillStyleType_ctor_Struct {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

extern "C" Scaleform_Render_FillStyleType_ctor_Struct* Scaleform_Render_FillStyleType_ctor(Scaleform_Render_FillStyleType_ctor_Struct* self, Scaleform_Render_FillStyleType_ctor_Struct* src)
{
    self->unk00 = src->unk00;
    void* p = src->unk08;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    self->unk08 = src->unk08;
    return self;
}
}   // namespace ns_Scaleform_Render_FillStyleType_ctor

// @f4 0x14205feb0
namespace ns_Scaleform_GFx_AS3_FrameCounter_ctor {
// src: PC_PDB_2019 0x14205feb0
extern uint8_t Scaleform_GFx_AS3_FrameCounter_vftable[];
extern uint8_t Scaleform_GFx_AS3_FrameCounter_vftable_2[];
struct ResourceId { unsigned int value; };
void Scaleform_GFx_InteractiveObject_ctor(void* self, void* a, void* b, void* c, ResourceId* id);

struct FrameCounter
{
    uint64_t vptr0;
    uint8_t pad08[0x10];
    uint64_t vptr18;
    uint8_t pad20[0xb8];
    volatile uint64_t field_d8;
    FrameCounter(void* def, void* root, void* parent, ResourceId* id);
};

FrameCounter::FrameCounter(void* def, void* root, void* parent, ResourceId* id)
{
    ResourceId local = *id;
    Scaleform_GFx_InteractiveObject_ctor(this, def, root, parent, &local);
    this->vptr0 = (uint64_t)Scaleform_GFx_AS3_FrameCounter_vftable;
    this->vptr18 = (uint64_t)Scaleform_GFx_AS3_FrameCounter_vftable_2;
    this->field_d8 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_FrameCounter_ctor

// @f4 0x142060270
namespace ns_Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits {
// src: PC_PDB_2019 0x142060270
extern uint8_t Scaleform_GFx_AS3_Object_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instance_vftable[];
void Scaleform_GFx_AS3_Traits_ConstructTail(void* traits, void* obj);

struct NsObj
{
    uint8_t pad[0x18];
    volatile uint64_t field18;
};

struct Traits
{
    uint8_t pad[0x20];
    volatile uint32_t refCount;   // 0x20
    uint8_t pad24[0x5c];          // to 0x80
    NsObj* Ns;                    // 0x80
};

struct Instance
{
    volatile uint64_t vptr;        // 0
    volatile uint64_t field8;      // 8
    uint8_t pad10[0x10];           // 0x10..0x1f
    volatile uint32_t field20;     // 0x20
    uint8_t pad24[4];
    volatile uint64_t pTraits;     // 0x28
    volatile uint64_t field30;     // 0x30
    volatile uint64_t field38;     // 0x38
    Instance(Traits& t);
};

Instance::Instance(Traits& t)
{
    NsObj* ns = t.Ns;
    uint64_t v8 = ns->field18;
    this->field20 = 1;
    this->vptr = (uint64_t)Scaleform_GFx_AS3_Object_vftable;
    this->field8 = v8;
    this->pTraits = (uint64_t)&t;
    uint32_t r = t.refCount;
    ++r;
    r &= 0x8fbfffff;
    t.refCount = r;
    this->field30 = 0;
    this->field38 = 0;
    this->vptr = (uint64_t)Scaleform_GFx_AS3_Instance_vftable;
    Scaleform_GFx_AS3_Traits_ConstructTail(&t, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits

// @f4 0x1420602e0
namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Scaleform_GFx_AS3_Value_u_int_bool {
// src: PC_PDB_2019 0x1420602e0 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::IntervalTimer::IntervalTimer(const Value& function, unsigned delay, bool timeout) (symbols file)

extern uint8_t Scaleform_RefCountImplCore_vftable[];     // Scaleform::RefCountImplCore::`vftable'
extern uint8_t Scaleform_GFx_AS3_IntervalTimer_vftable[];     // Scaleform::GFx::AS3::IntervalTimer::`vftable'

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Scaleform::RefCountImplCore: the reference count starts at 1.
struct RefCountImplCore1420602e0
{
    const void* vt;
    volatile int RefCount;

    RefCountImplCore1420602e0() : vt(Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~RefCountImplCore1420602e0();
};

// Scaleform::GFx::ASIntervalTimerIntf (RefCountBase<ASIntervalTimerIntf, StatMV_ActionScript_Mem>)
struct ASIntervalTimerIntf1420602e0 : RefCountImplCore1420602e0
{
    ASIntervalTimerIntf1420602e0() { vt = Scaleform_GFx_AS3_IntervalTimer_vftable; }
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
        kMethodInd = 9,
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
    bool IsRefCounted() const { return GetKind() > kMethodInd; }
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
struct SPtr1420602e0
{
    void* pObject;
    void Init() { pObject = 0; }
};

// ArrayLH<T>; Init() leaves it empty with no storage.
template<class T>
struct ArrayLH1420602e0
{
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    void Init() { Data = 0; Size = 0; Capacity = 0; }
};

class IntervalTimer : public ASIntervalTimerIntf1420602e0
{
public:
    IntervalTimer(const Value& function, unsigned delay, bool timeout);

    Value Function;                     // 0x10
    SPtr1420602e0 TimerObj;             // 0x30
    ArrayLH1420602e0<Value> Params;     // 0x38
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
IntervalTimer::IntervalTimer(const Value& function, unsigned delay, bool timeout)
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
    Timeout = timeout;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Scaleform_GFx_AS3_Value_u_int_bool

// @f4 0x1420603c0
namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Scaleform_GFx_AS3_Instances_fl_utils_Timer_u_int_u_int_u_int {
struct Object;
struct Object2;

struct Object
{
    void* volatile m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    volatile int m10; // +0x10
    uint8_t pad14[0x4];
    void* volatile m18; // +0x18
    uint8_t pad20[0x10];
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
    int m68; // +0x68
    uint8_t m6c;
    uint8_t m6c_hi; // +0x6c
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_AS3_IntervalTimer_vftable[];

Object* Scaleform_GFx_AS3_IntervalTimer_ctor(Object* apArg1, Object2* apArg2, int apArg3, int apArg4, int apArg5)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_GFx_AS3_IntervalTimer_vftable;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m30)[0] = apArg2;
    if (apArg2 != 0)
    {
        apArg2->m20 = (apArg2->m20 + 1) & 0x8fbfffff;
    }
    apArg1->m38 = 0;
    (&apArg1->m40)[0] = 0;
    (&apArg1->m48)[0] = 0;
    apArg1->m54 = apArg5;
    apArg1->m50 = apArg4;
    apArg1->m58 = apArg3 * 0x3e8;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m6c = 0x1; apArg1->m6c_hi = 0x0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_IntervalTimer_ctor_Scaleform_GFx_AS3_Instances_fl_utils_Timer_u_int_u_int_u_int

// @f4 0x142060430
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All

// @f4 0x142060440
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_2 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_2(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_2

// @f4 0x142060450
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_3 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_3(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_3

// @f4 0x142060460
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_4 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_4(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_4

// @f4 0x142060470
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_5 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_5(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_5

// @f4 0x142060480
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_6 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_6(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_6

// @f4 0x142060490
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_7 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_7(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_7

// @f4 0x1420604a0
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_8 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_8(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_8

// @f4 0x1420604b0
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_9 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_9(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_9

// @f4 0x1420604c0
namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_10 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* Scaleform_HashSetBase_Iterator_ctor_AS3_All_10(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_ctor_AS3_All_10

// @f4 0x1420604d0
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Key_ctor_AS3_All {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* Scaleform_GFx_AS3_AbcMultinameHash_Key_ctor(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Key_ctor_AS3_All

// @f4 0x1420604f0
namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Key_ctor_u_int64_long {
// One stored pair: a pointer and a signed value.  src: reasoned name
struct ValuePair {
    void* m_ptr;      // +0x00
    int64_t m_value;  // +0x08
};

// Stores the pair and returns the object.  src: reasoned name
ValuePair* MakeValuePair(ValuePair* self, void* ptr, int32_t value)
{
    self->m_ptr = ptr;
    self->m_value = value;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AbcMultinameHash_Key_ctor_u_int64_long

// @f4 0x142060500
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All {
struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct FlaggedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Pair {
    RefCounted* first;
    FlaggedObject* second;
};

Pair* Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All(Pair* dest, const Pair* src)
{
    RefCounted* first = src->first;
    dest->first = first;
    ++first->refCount;

    FlaggedObject* second = src->second;
    dest->second = second;
    if (second != 0) {
        uint32_t flags = second->flags + 1;
        second->flags = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All

// @f4 0x142060530
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All_2 {
struct RefCountedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct FlaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int flags;
};

struct Pair
{
    RefCountedObject* first;
    FlaggedObject* second;
};

Pair* Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All_2(Pair* result, RefCountedObject** source, FlaggedObject* flagSource)
{
    RefCountedObject* first = *source;
    result->first = first;
    ++first->refCount;

    result->second = flagSource;
    if (flagSource != 0) {
        int flags = flagSource->flags + 1;
        flagSource->flags = flags & 0x8fbfffff;
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All_2

// @f4 0x142060560
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_Scaleform_GFx_AS3_MultinameHash_bool_2_Key {
struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct FlaggedObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Pair {
    RefCounted* first;
    FlaggedObject* second;
};

Pair* Scaleform_GFx_AS3_MultinameHash_Key_ctor_Scaleform_GFx_AS3_MultinameHash_bool_2_Key(Pair* dest, const Pair* src)
{
    RefCounted* first = src->first;
    dest->first = first;
    ++first->refCount;

    FlaggedObject* second = src->second;
    dest->second = second;
    if (second != 0) {
        uint32_t flags = second->flags + 1;
        second->flags = flags & 0x8fbfffff;
    }

    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_Scaleform_GFx_AS3_MultinameHash_bool_2_Key

// @f4 0x142060590
namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All_3 {
struct RefCountedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct FlaggedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int flags;
};

struct Pair
{
    RefCountedObject* first;
    FlaggedObject* second;
};

Pair* Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All_3(Pair* result, RefCountedObject** source, FlaggedObject* flagSource)
{
    RefCountedObject* first = *source;
    result->first = first;
    ++first->refCount;

    result->second = flagSource;
    if (flagSource != 0) {
        int flags = flagSource->flags + 1;
        flagSource->flags = flags & 0x8fbfffff;
    }

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_MultinameHash_Key_ctor_AS3_All_3

// @f4 0x1420605c0
namespace ns_Scaleform_KeyModifiers_ctor {
// src: reasoned - stores a byte with its high bit set and returns its address.
unsigned char* StoreByteWithHighBit(unsigned char* output, unsigned char value)
{
    *output = value | 0x80;
    return output;
}
}   // namespace ns_Scaleform_KeyModifiers_ctor

// @f4 0x1420605d0
namespace ns_Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo {
struct Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Src {
    uint32_t unk00;
    void* unk08;
};

struct Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Ref {
    uint8_t unk00[0x8];
    uint32_t unk08;
};

extern "C" Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Src* Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo(Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Src* self, Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Src* src)
{
    self->unk00 = src->unk00;
    void* ptr = src->unk08;
    if (ptr != nullptr)
    {
        Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Ref* ref = reinterpret_cast<Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo_Ref*>(ptr);
        ++ref->unk08;
    }
    ptr = src->unk08;
    self->unk08 = ptr;
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_LevelInfo_ctor_Scaleform_GFx_MovieImpl_LevelInfo

// @f4 0x1420605f0
namespace ns_Scaleform_GFx_MovieImpl_LevelInfo_ctor_void {
struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};


Object* Scaleform_GFx_MovieImpl_LevelInfo_ctor_void(Object* apThis)
{
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_MovieImpl_LevelInfo_ctor_void

// @f4 0x142060600
namespace ns_Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ctor {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned int u20;
};
extern void* Scaleform_GFx_AS3_RefCountCollector_ListRootNode_vftable[];

Object* Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ctor(Object* apThis)
{
	apThis->u20 = 1;
	apThis->u8 = 0;
	apThis->pVtable = Scaleform_GFx_AS3_RefCountCollector_ListRootNode_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_ListRootNode_ctor

// @f4 0x142060620
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All {
extern const char string_2[];
extern char Scaleform_GFx_LoadQueueEntry_vftable[];
extern char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
extern void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_String_ctor_char(void*, const char*);
void Scaleform_String_ctor_void(void*);
extern "C" void Scaleform_String_operator_assign_Scaleform_String(void*, const void*);
extern "C" void Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader(void*, void*);
extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void Scaleform_AutoPtr_operator_assign_Scaleform_ArrayPOD_u_char_2_Scaleform_ArrayDefaultPolicy(void*, void*);
extern "C" void Scaleform_ArrayData_Resize_AS3_All(void*, uint64_t);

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
        Scaleform_String_ctor_char(this, text);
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
    unsigned int size;
    uint8_t pad4c[0x4];
    void* data;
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
    uint64_t field8;
    uint32_t field10;
    int method;
    uintptr_t string18;
    uint32_t field20;
    uint16_t field24;
    uint64_t mLoader;
    uint64_t mURLLoader;
    uint64_t mURLRequest;
    uint64_t mBytes;
    uint8_t loadingBytes;
    void* volatile NotifyLoadInitCInterface;
    volatile bool FirstExec;

    LoadQueueEntry* Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All(ByteArray* bytes, void* loader, int method);
};

LoadQueueEntry* LoadQueueEntry::Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All(ByteArray* bytes, void* loader, int method)
{
    LoadQueueEntry* entry = this;
    {
        const LocalString& name = LocalString(string_2);

        ((void**)entry)[0] = (void*)&Scaleform_GFx_LoadQueueEntry_vftable;
        Scaleform_String_ctor_void(&entry->string18);


        {
          uint32_t flag;
          uintptr_t flagExpr = (name.data & ~(uintptr_t)3) + 0xc;
          if (flagExpr == 0)
              flag = 1u;
          else
              flag = 0u;
          entry->method = method;
          entry->field8 = 0;
          entry->field10 = flag;
        }
        auto* fieldPtr1 = &entry->string18;
        Scaleform_String_operator_assign_Scaleform_String(fieldPtr1, &name);

        __declspec(align(16)) StringRefData* refData = reinterpret_cast<StringRefData*>(name.data & ~(uintptr_t)3);
        (&entry->field20)[0] = 0xffffffffu;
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
    (&entry->loadingBytes)[0] = 1;
    entry->NotifyLoadInitCInterface = 0;
    Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader(loaderSlot, loader);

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
    Scaleform_AutoPtr_operator_assign_Scaleform_ArrayPOD_u_char_2_Scaleform_ArrayDefaultPolicy(fieldPtr2, allocated);

    Scaleform_ArrayData_Resize_AS3_All((void*)entry->mBytes, bytes->size);
    ArrayData* array = (ArrayData*)entry->mBytes;
    memcpy(array->data, bytes->data, array->size);
    return entry;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All

// @f4 0x142060780
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    void* m0;
    void* m8;
    int m10;
    int m14;
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned int m20;
    unsigned char m24;
    unsigned char m25;
    uint8_t pad26[0x2];
    unsigned char m28;
    uint8_t pad29[0x7];
    void* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    unsigned char m58;
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8;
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
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object4*);
};

struct Object6
{
    void* m0;
};

struct StackObj40
{
    void* m0;
};

extern Object5* Scaleform_Memory_pGlobalHeap;
extern unsigned char string_2[];
extern unsigned char Scaleform_GFx_LoadQueueEntry_vftable[];
extern unsigned char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
void* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader(Object6*, void*);
void* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest(void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_String_ctor_char(void*, void*);
void* Scaleform_String_ctor_void(void*);
void* Scaleform_String_operator_assign_Scaleform_String(void*, void*);
Object* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(void*, void*, void*, int);

void* Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All_2(Object3* apArg1, void* apArg2, void* apArg3, int apArg4, unsigned char apArg5)
{
    StackObj40 tmp;
    void* value2;
    if (apArg2 != 0)
    {
        Object* result = (Object*)(Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(apArg2, apArg2, apArg3, apArg4));
        value2 = result->m0->m0;
    }
    else
    {
        value2 = string_2;
    }
    Scaleform_String_ctor_char(&tmp, value2);
    apArg1->m0 = Scaleform_GFx_LoadQueueEntry_vftable;
    Scaleform_String_ctor_void(&apArg1->m18);
    int zero = 0;
    unsigned __int64 val = ((unsigned __int64)tmp.m0 & 0xfffffffffffffffcULL) + 0xc;
    apArg1->m10 = (val == 0) ? 1 : zero;
    apArg1->m14 = apArg4;
    apArg1->m8 = (void *)(zero);
    Scaleform_String_operator_assign_Scaleform_String(&apArg1->m18, &tmp);
    apArg1->m20 = 0xffffffff;
    apArg1->m24 = apArg5;
    apArg1->m25 = 0;
    Object4* sub = (Object4*)(((unsigned __int64)tmp.m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    apArg1->m0 = Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    Object6* sub2 = (Object6*)&apArg1->m28;
    sub2->m0 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 1;
    apArg1->m50 = 0;
    Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader(sub2, apArg3);
    Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest(&apArg1->m38, apArg2);
    (&apArg1->m58)[0] = 1;
    void* rcx = apArg1->m50;
    if (rcx != 0)
    {
        Scaleform_RefCountImpl_Release(rcx);
    }
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All_2

// @f4 0x1420608b0
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All_3 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned int m20; // +0x20
    unsigned char m24; // +0x24
    unsigned char m25; // +0x25
    uint8_t pad26[0x2];
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(Object4*);
};

struct Object6
{
    void* m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
};


extern Object5* Scaleform_Memory_pGlobalHeap;
extern unsigned char string_2[];
extern unsigned char Scaleform_GFx_LoadQueueEntry_vftable[];
extern unsigned char Scaleform_GFx_AS3_LoadQueueEntry_vftable[];
void* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLLoader(Object6*, void*);
void* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest(void*, void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_String_ctor_char(void*, void*);
void* Scaleform_String_ctor_void(void*);
void* Scaleform_String_operator_assign_Scaleform_String(void*, void*);
Object* Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(void*, void*, void*, int);

void* Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All_3(Object3* apArg1, void* apArg2, void* apArg3, int apArg4, unsigned char apArg5)
{
    StackObj40 tmp;
    void* value2;
    if (apArg2 != 0)
    {
        Object* result = (Object*)(Scaleform_GFx_AS3_Instances_fl_net_URLRequest_GetUrl(apArg2, apArg2, apArg3, apArg4));
        value2 = result->m0->m0;
    }
    else
    {
        value2 = string_2;
    }
    Scaleform_String_ctor_char(&tmp, value2);
    apArg1->m0 = Scaleform_GFx_LoadQueueEntry_vftable;
    Scaleform_String_ctor_void(&apArg1->m18);
    apArg1->m14 = apArg4;
    apArg1->m8 = 0;
    apArg1->m10 = 4;
    Scaleform_String_operator_assign_Scaleform_String(&apArg1->m18, &tmp);
    apArg1->m20 = 0xffffffff;
    apArg1->m24 = apArg5;
    apArg1->m25 = 0;
    Object4* sub = (Object4*)(((unsigned __int64)tmp.m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_LoadQueueEntry_vftable;
    apArg1->m28 = 0;
    Object6* sub2 = (Object6*)&apArg1->m30;
    sub2->m0 = 0;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 1;
    apArg1->m50 = 0;
    Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLLoader(sub2, apArg3);
    Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_net_URLRequest(&apArg1->m38, apArg2);
    (&apArg1->m58)[0] = 1;
    if (apArg1->m50 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m50);
    }
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_ctor_AS3_All_3

// @f4 0x1420609c0
namespace ns_Scaleform_GFx_LoadQueueEntry_ctor {
struct TaggedTarget {
    uint8_t unk00[0xc];
    uint32_t value;
};

struct TaggedKey {
    uintptr_t bits;

    TaggedTarget* Target() const { return reinterpret_cast<TaggedTarget*>(bits & ~static_cast<uintptr_t>(3)); }
};

struct KeyHolder {
    uint64_t unk00;
};

void Scaleform_String_ctor_void(KeyHolder* holder);
void Scaleform_String_operator_assign_Scaleform_String(KeyHolder* holder, const TaggedKey* key);

extern const void* const Scaleform_GFx_LoadQueueEntry_vftable[];

// A keyed slot: remembers the key, a mode (4 when forced, otherwise whether the key has no target) and an index.
struct KeyedSlot {
    const void* const* vtable;
    uint64_t unk08;
    uint32_t mode;
    uint32_t index;
    KeyHolder key;
    int32_t position;
    bool enabled;
    bool active;
};

KeyedSlot* Scaleform_GFx_LoadQueueEntry_ctor(KeyedSlot* slot, const TaggedKey* key, uint32_t index, bool forced, bool enabled) {
    slot->vtable = Scaleform_GFx_LoadQueueEntry_vftable;
    Scaleform_String_ctor_void(&slot->key);
    slot->mode = forced ? 4 : (&key->Target()->value == 0);
    slot->index = index;
    slot->unk08 = 0;
    Scaleform_String_operator_assign_Scaleform_String(&slot->key, key);
    slot->enabled = enabled;
    slot->position = -1;
    slot->active = false;
    return slot;
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntry_ctor

// @f4 0x142060b70
namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo {
extern "C" void Scaleform_GFx_Resource_AddRef(void* self);

struct Src {
    void* ptr;
    uint32_t unk08;
    uint32_t pad0c;
};

extern "C" Src* Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo(Src* self, Src* src)
{
    void* p = src->ptr;
    if (p != nullptr) {
        Scaleform_GFx_Resource_AddRef(p);
    }
    self->ptr = src->ptr;
    self->unk08 = src->unk08;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo

// @f4 0x142060bb0
namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_Scaleform_GFx_MovieDefImpl {
struct Self
{
    void*    m_pField0;
    uint32_t m_uField8;
};

extern "C" void Scaleform_GFx_Resource_AddRef(void* p);

Self* Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_Scaleform_GFx_MovieDefImpl(Self* self, void* a2)
{
    if (a2)
        Scaleform_GFx_Resource_AddRef(a2);
    self->m_pField0 = a2;
    uint32_t* p = &self->m_uField8;
    *p = 1;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_LoadedMovieDefInfo_ctor_Scaleform_GFx_MovieDefImpl

// @f4 0x142060bf0
namespace ns_Scaleform_GFx_URLBuilder_LocationInfo_ctor {
struct ScaleformString
{
    uintptr_t taggedData;
};

void Scaleform_String_ctor_Scaleform_String(ScaleformString* destination, const ScaleformString* source);

struct TextBinding
{
    uint32_t id;
    ScaleformString name;
    ScaleformString value;

    TextBinding* Scaleform_GFx_URLBuilder_LocationInfo_ctor(uint32_t bindingId, const ScaleformString& bindingName,
                              const ScaleformString& bindingValue);
};

TextBinding* TextBinding::Scaleform_GFx_URLBuilder_LocationInfo_ctor(uint32_t bindingId, const ScaleformString& bindingName,
                                      const ScaleformString& bindingValue)
{
    id = bindingId;
    Scaleform_String_ctor_Scaleform_String(&name, &bindingName);
    Scaleform_String_ctor_Scaleform_String(&value, &bindingValue);
    return this;
}
}   // namespace ns_Scaleform_GFx_URLBuilder_LocationInfo_ctor

// @f4 0x142060c50
namespace ns_Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor(Object* other)
{
    if (other)
        Scaleform_RefCountImpl_AddRef(other);
    object = other;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_MemContextPtr_ctor

// @f4 0x142060cd0
namespace ns_Scaleform_GFx_AS3_MethodInfo_ctor {
// src: PC_PDB_2019 0x142060cd0
void Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(void* a, void* b, void* c);
void Scaleform_ArrayData_Append_u_int64_u_int64(void* a, void* b, void* c);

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
    ArrayPOD Except;
    MethodInfo(const MethodInfo& that);
};

MethodInfo::MethodInfo(const MethodInfo& that)
{
    this->MaxOpStackSize = that.MaxOpStackSize;
    ArrayPOD* dst = &this->OpCode;
    dst->f0 = 0;
    dst->f8 = 0;
    dst->f10 = 0;
    Scaleform_ArrayData_Append_u_int64_u_int64(dst, (void*)that.OpCode.f0, (void*)that.OpCode.f8);
    dst = &this->Except;
    dst->f0 = 0;
    dst->f8 = 0;
    dst->f10 = 0;
    Scaleform_ArrayData_Append_Scaleform_GFx_AS3_Abc_MethodBodyInfo_ExceptionInfo_u_int64(dst, (void*)that.Except.f0, (void*)that.Except.f8);
}
}   // namespace ns_Scaleform_GFx_AS3_MethodInfo_ctor

// @f4 0x142060e60
namespace ns_Scaleform_GFx_AS3_MovieRoot_ctor {
struct MovieRoot;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6();
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object5
{
    uint8_t pad0[0x40];
    Object6* m40;
};

struct Object6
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
    virtual Object7* vf10(int, int);
};

struct Object7
{
    void* m0;
    void* m8;
};

struct Object8
{
    uint8_t pad0[0x38];
    void* m38;
    uint8_t pad40[0x2f40];
    int m2f80;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_Value_ObjectInterface_vftable[];
extern unsigned char Scaleform_GFx_ASMovieRootBase_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_2[];
extern unsigned char Scaleform_GFx_AS3_MovieRoot_vftable_3[];
extern "C" void* Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor(void*);
void* vector_constructor_iterator(void*, uint64_t, int, void* (*)(void*));
void* Scaleform_GFx_AS3_StringManager_ctor(void*, void*);
void* Scaleform_GFx_MovieImpl_SetASMovieRoot(void*, MovieRoot*);
void* Scaleform_GFx_MovieImpl_SetKeyboardListener(void*, void*);
void* Scaleform_RefCountImpl_AddRef(void*);

struct MovieRoot
{
    void* volatile m0;
    int m8;
    uint8_t padc[0x4];
    Object5* m10;
    void* m18;
    volatile unsigned char m20;
    uint8_t pad21[0x7];
    void* m28;
    int m30;
    unsigned char m34;
    uint8_t pad35[0x3];
    void* m38;
    Object4* m40;
    void* m48;
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    uint8_t pad68[0x10];
    void* m78;
    void* m80;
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
    int m130;
    uint8_t pad134[0x4];
    void* m138;
    int m140;
    uint8_t pad144[0x4];
    void* m148;
    void* m150;
    void* m158;
    unsigned char m160;
    uint8_t pad161[0x217];
    int m378;
    uint8_t pad37c[0x4];
    void* m380;
    void* m388;
    void* m390;
    void* m398;
    unsigned char m3a0;
    uint8_t pad3a1[0xbf];
    unsigned char m460;
    unsigned char m461;
    uint8_t pad462[0x6];
    void* m468;
    unsigned char m470;
    uint8_t pad471[0x7];
    void* m478;
    unsigned char m480;
    uint8_t pad481[0x7];
    void* m488;
    unsigned char m490;
    uint8_t pad491[0x7];
    void* m498;
    unsigned char m4a0;

    MovieRoot* Scaleform_GFx_AS3_MovieRoot_ctor(Object3* memContext, Object8* pmovie, Object2* pas);
};

MovieRoot* MovieRoot::Scaleform_GFx_AS3_MovieRoot_ctor(Object3* memContext, Object8* pmovie, Object2* pas)
{
    MovieRoot& self = *this;
    self.m0 = Scaleform_RefCountImplCore_vftable;
    self.m0 = Scaleform_GFx_ASMovieRootBase_vftable;
    self.m8 = 1;
    self.m10 = 0;
    if (pas)
    {
        Scaleform_RefCountImpl_AddRef(pas);
    }
    self.m18 = pas;
    self.m20 = pas->vf6();
    (&self.m30)[0] = 0;
    (&self.m34)[0] = 0;
    (&self.m0)[0] = Scaleform_GFx_AS3_MovieRoot_vftable;
    self.m28 = Scaleform_GFx_AS3_MovieRoot_vftable_2;
    self.m38 = Scaleform_GFx_AS3_MovieRoot_vftable_3;
    if (memContext != 0)
    {
        Scaleform_RefCountImpl_AddRef(memContext);
    }
    (&self.m40)[0] = (Object4*)memContext;
    self.m48 = 0;
    self.m50 = 1;
    self.m58 = 0;
    self.m60 = 0;
    self.m78 = 0;
    void* value4 = memContext->m10;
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
    (&self.m148)[0] = value4;
    self.m130 = 1;
    self.m138 = 0;
    self.m140 = 0;
    self.m150 = 0;
    (&self.m158)[0] = 0;
    Scaleform_GFx_AS3_StringManager_ctor(&self.m160, self.m40->m18);
    self.m380 = 0;
    (&self.m388)[0] = 0;
    auto* fieldPtr1 = &self.m390;
    (fieldPtr1)[0] = 0;
    self.m398 = 0;
    vector_constructor_iterator(&self.m3a0, 0xc, 0x10, Scaleform_GFx_AS3_MovieRoot_MouseState_DoubleClickInfo_ctor);
    self.m460 = 0;
    self.m468 = 0;
    self.m470 = 0;
    self.m478 = 0;
    self.m480 = 1;
    self.m488 = 0;
    self.m490 = 1;
    self.m498 = 0;
    (&self.m4a0)[0] = 1;
    self.m378 = 0;
    self.m10 = (Object5*)pmovie;
    Scaleform_GFx_MovieImpl_SetASMovieRoot(pmovie, this);
    Object7* result7 = (Object7*)(self.m10->m40->vf10(0x10, 0));
    Object7* value9;
    if (result7 != 0)
    {
        result7->m8 = pmovie;
        (&result7->m0)[0] = Scaleform_GFx_Value_ObjectInterface_vftable;
        value9 = result7;
    }
    else
    {
        value9 = 0;
    }
    pmovie->m38 = value9;
    Scaleform_GFx_MovieImpl_SetKeyboardListener(pmovie, &self.m38);
    self.m80 = 0;
    pmovie->m2f80 &= -0x20800001;
    (*(decltype(pmovie->m2f80)*)((char*)pmovie + 0x2f80)) |= 0x10400000;
    self.m461 = 0;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ctor

// @f4 0x142061100
namespace ns_Scaleform_GFx_AS3_Multiname_ctor_AS3_All {
extern "C" void Scaleform_GFx_AS3_Multiname_SetRTNameUnsafe(void* self, void* arg);

struct Obj {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

struct Target {
    uint8_t unk00[0x20];
    uint32_t flags;
};

extern "C" Obj* Scaleform_GFx_AS3_Multiname_ctor_AS3_All(Obj* self, Target* target, void* arg)
{
    self->unk00 = 0;
    self->unk08 = target;
    if (target != nullptr) {
        uint32_t f = target->flags;
        f = (f + 1) & 0x8FBFFFFF;
        target->flags = f;
    }
    self->unk10 = 0;
    self->unk18 = nullptr;
    Scaleform_GFx_AS3_Multiname_SetRTNameUnsafe(self, arg);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_ctor_AS3_All

// @f4 0x1420615e0
namespace ns_Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_Multiname {
struct ObservedLayout2 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ObservedLayout1 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

uint64_t Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_Multiname(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint32_t value1 = typed2->field0;
    typed1->field0 = value1;
    const uint64_t value41 = typed2->field8;
    typed1->field8 = value41;
    if (!(value41 == 0)) {
        const uint32_t value171 = *reinterpret_cast<const uint32_t*>(value41 + 0x20);
        *reinterpret_cast<uint32_t*>(value41 + 0x20) = ((value171 + 1) & 0x8fbfffffu);
    }
    const uint32_t value321 = typed2->field10;
    typed1->field10 = value321;
    const uint64_t value381 = typed2->field18;
    typed1->field18 = value381;
    const uint64_t value461 = typed2->field20;
    typed1->field20 = value461;
    const uint64_t value541 = typed2->field28;
    typed1->field28 = value541;
    const uint32_t value621 = typed2->field10;
    if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value621 >> 9)) & 1) == 0)) {
            const uint64_t value871 = typed2->field18;
            *reinterpret_cast<uint32_t*>(value871) = (*reinterpret_cast<const uint32_t*>(value871) + 1);
        } else {
            if (!((value621 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value621 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value621 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1141 = typed2->field28;
                            if (!(value1141 == 0)) {
                                const uint32_t value1231 = *reinterpret_cast<const uint32_t*>(value1141 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1141 + 0x20) = ((value1231 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1421 = typed2->field20;
                        if (!(value1421 == 0)) {
                            const uint32_t value1511 = *reinterpret_cast<const uint32_t*>(value1421 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1421 + 0x20) = ((value1511 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1701 = typed2->field20;
                *reinterpret_cast<uint32_t*>(value1701 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1701 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_Multiname

// @f4 0x142061b30
namespace ns_Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData {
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
struct CopyStorage {
    void* data;
    uint64_t size;
};

// src: reasoned name for a tagged three-component value.
struct TaggedVector {
    TaggedVector& operator=(const TaggedVector& other)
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
struct CopyObject {
    void* vtable;
    uint16_t memoryFlags;
    uint16_t referenceCount;
    __declspec(align(16)) CopyConfiguration configuration;
    CopyStorage storage;
    void* owner;
    void* context;
    void* source;
    void* target;
    TaggedVector position;
    TaggedVector direction;
};

extern "C" unsigned char Scaleform_Render_ContextImpl_EntryData_vftable;
extern "C" unsigned char Scaleform_Render_TreeNode_NodeData_vftable;
extern void Scaleform_Render_StateBag_ctor(CopyStorage* destination, const CopyStorage* source);

// src: reasoned name for construction from an existing object's members.
CopyObject* Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(CopyObject* destination, const CopyObject* source)
{
    destination->vtable = &Scaleform_Render_ContextImpl_EntryData_vftable;
    destination->memoryFlags = source->memoryFlags;
    destination->referenceCount = source->referenceCount;
    destination->vtable = &Scaleform_Render_TreeNode_NodeData_vftable;
    destination->configuration = source->configuration;
    Scaleform_Render_StateBag_ctor(&destination->storage, &source->storage);
    destination->owner = source->owner;
    destination->context = source->context;
    destination->source = source->source;
    destination->target = source->target;
    destination->position = source->position;
    destination->direction = source->direction;
    return destination;
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData

// @f4 0x142061c50
namespace ns_Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType {
extern uint8_t Scaleform_Render_TreeNode_NodeData_vftable[];
void memset_2(uint64_t, uint64_t, uint64_t);
void Scaleform_Render_Cxform_ctor(uint64_t);

uint64_t * Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(uint64_t *argument1,uint16_t argument2)

{
  *(uint16_t *)(argument1 + 1) = argument2;
  *(uint16_t *)((int64_t)argument1 + 10) = 1;
  *argument1 = (uint64_t)Scaleform_Render_TreeNode_NodeData_vftable;
  memset_2((uint64_t)(argument1 + 2),(uint64_t)(0),(uint64_t)(0x30));
  *(uint32_t *)(argument1 + 2) = 0x3f800000;
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0x3f800000;
  *(uint32_t *)(argument1 + 7) = 0x3f800000;
  argument1[8] = 0;
  argument1[9] = 0;
  Scaleform_Render_Cxform_ctor((uint64_t)(argument1 + 10));
  argument1[0xe] = 0;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  return argument1;
}
}   // namespace ns_Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType

// @f4 0x142061cd0
namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_Scaleform_Render_TreeShape_NodeData {
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(void* self, void* src);
extern "C" void* Scaleform_Render_TreeShape_NodeData_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x88];
    void* ptr90;
    uint32_t unk98;
};

extern "C" Cls* Scaleform_Render_TreeShape_NodeData_ctor_Scaleform_Render_TreeShape_NodeData(Cls* self, Cls* src)
{
    Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_TreeNode_NodeData(self, src);
    self->vtable = &Scaleform_Render_TreeShape_NodeData_vftable;
    void* p = src->ptr90;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(static_cast<uint8_t*>(p) + 0x10);
        reinterpret_cast<void(*)(void*)>(vt[1])(static_cast<uint8_t*>(p) + 0x10);
    }
    self->ptr90 = src->ptr90;
    self->unk98 = src->unk98;
    return self;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_Scaleform_Render_TreeShape_NodeData

// @f4 0x142061d30
namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_void {
struct Object;

struct Object
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned int u98;
};

extern char Scaleform_Render_TreeShape_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(Object*, unsigned int);

Object* Scaleform_Render_TreeShape_NodeData_ctor_void(Object* apThis)
{
	Scaleform_Render_TreeNode_NodeData_ctor_Scaleform_Render_ContextImpl_EntryData_EntryType(apThis, 3);
	apThis->p0 = Scaleform_Render_TreeShape_NodeData_vftable;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeShape_NodeData_ctor_void

// @f4 0x142061e40
namespace ns_Scaleform_GFx_AS3_Object_ctor_Scaleform_GFx_AS3_VM {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	char pad10[0x10];
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

extern char Scaleform_GFx_AS3_Object_vftable[];

Object* Scaleform_GFx_AS3_Object_ctor_Scaleform_GFx_AS3_VM(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u18;
	apThis->u20 = 1;
	apThis->u8 = v0;
	apThis->p0 = Scaleform_GFx_AS3_Object_vftable;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_ctor_Scaleform_GFx_AS3_VM

// @f4 0x142061e70
namespace ns_Scaleform_GFx_AS3_Object_ctor_Scaleform_GFx_AS3_Traits {
extern uint8_t Scaleform_GFx_AS3_Object_vftable[];

uint64_t * Scaleform_GFx_AS3_Object_ctor_Scaleform_GFx_AS3_Traits(uint64_t *argument1,int64_t argument2)

{
  uint64_t value1;

  value1 = *(uint64_t *)(*(int64_t *)(argument2 + 0x80) + 0x18);
  *(uint32_t *)(argument1 + 4) = 1;
  *argument1 = (uint64_t)Scaleform_GFx_AS3_Object_vftable;
  argument1[1] = value1;
  argument1[5] = argument2;
  *(uint32_t *)(argument2 + 0x20) = *(int *)(argument2 + 0x20) + 1U & 0x8fbfffff;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Object_ctor_Scaleform_GFx_AS3_Traits

// @f4 0x142061eb0
namespace ns_Scaleform_GFx_Value_ObjectInterface_ctor {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char Scaleform_GFx_Value_ObjectInterface_vftable;
Obj* Scaleform_GFx_Value_ObjectInterface_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &Scaleform_GFx_Value_ObjectInterface_vftable; return self; }
}   // namespace ns_Scaleform_GFx_Value_ObjectInterface_ctor

// @f4 0x142061ed0
namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_Scaleform_GFx_AS3_SlotContainerType_Pair {
uint64_t Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_Scaleform_GFx_AS3_SlotContainerType_Pair(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    }
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value201;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value351;
    Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_Scaleform_GFx_AS3_SlotContainerType_Pair

// @f4 0x142061f10
namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_AS3_All {
struct Counted
{
    uint8_t unknown000[0x18];
    int32_t count;
};

struct Container
{
    Counted* object;
    uint64_t index;
};

void Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo(Container* next);

Container* Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_AS3_All(Container* container, void* context, Counted* const* source)
{
    Counted* counted = *source;
    if (counted != NULL)
        ++counted->count;

    Container* next = container + 1;
    next[-1].object = *source;
    next[-1].index = -1;
    Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo(next);
    return container;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotContainerType_Pair_ctor_AS3_All

// @f4 0x142061f50
namespace ns_Scaleform_GFx_AS3_Slots_Pair_ctor_Scaleform_GFx_AS3_Slots_Pair {
uint64_t Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_Slots_Pair_ctor_Scaleform_GFx_AS3_Slots_Pair(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint32_t*>(value61 + 0x18) = (*reinterpret_cast<const uint32_t*>(value61 + 0x18) + 1);
    }
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = value201;
    const uint64_t value351 = *reinterpret_cast<const uint64_t*>((arg2 + 16) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x8) = value351;
    Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo((arg1 + 16), (arg2 + 16));
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_Pair_ctor_Scaleform_GFx_AS3_Slots_Pair

// @f4 0x142061f90
namespace ns_Scaleform_GFx_AS3_Slots_Pair_ctor_AS3_All {
extern "C" void Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo(void* self);

struct Cls {
    void* unk00;
    void* unk08;
    void* ptr10;
    uint64_t unk18;
};

extern "C" Cls* Scaleform_GFx_AS3_Slots_Pair_ctor_AS3_All(Cls* self, void* a, void** b)
{
    void* p = *b;
    if (p != nullptr) {
        ++*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    }
    void* q = *b;
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(rcx - 0x10) = q;
    *reinterpret_cast<uint64_t*>(rcx - 8) = 0xFFFFFFFFFFFFFFFFULL;
    Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo(rcx);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Slots_Pair_ctor_AS3_All

// @f4 0x142062010
namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_SlotInfo_u_int64 {
struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ObservedLayout2 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint64_t field10;
    uint64_t field18;
};

uint64_t Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_SlotInfo_u_int64(ObservedLayout1* typed1, const ObservedLayout2* typed2, uint64_t arg3, uint64_t arg4)
{
    typed1->field0 = arg3;
    typed1->field8 = arg4;
    const uint32_t value71 = typed2->field0;
    typed1->field10 = value71;
    const uint64_t value121 = typed2->field8;
    typed1->field18 = value121;
    const uint64_t value231 = typed2->field10;
    typed1->field20 = value231;
    const uint64_t value311 = typed2->field18;
    typed1->field28 = value311;
    const uint32_t value391 = typed2->field0;
    if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value391 >> 9)) & 1) == 0)) {
            const uint64_t value591 = typed2->field8;
            *reinterpret_cast<uint32_t*>(value591) = (*reinterpret_cast<const uint32_t*>(value591) + 1);
        } else {
            if (!((value391 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value391 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value391 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value861 = typed2->field18;
                            if (!(value861 == 0)) {
                                const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(value861 + 0x20);
                                *reinterpret_cast<uint32_t*>(value861 + 0x20) = ((value1011 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value921 = typed2->field10;
                        if (!(value921 == 0)) {
                            const uint32_t value1011 = *reinterpret_cast<const uint32_t*>(value921 + 0x20);
                            *reinterpret_cast<uint32_t*>(value921 + 0x20) = ((value1011 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1181 = typed2->field10;
                *reinterpret_cast<uint32_t*>(value1181 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1181 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Value_Scaleform_GFx_AS3_SlotInfo_u_int64

// @f4 0x1420620a0
namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_Value {
// src: reasoned 0x1420620a0
struct GASObj
{
    uint8_t pad[0x20];
    volatile uint32_t refCount;   // 0x20
};
struct PropRef
{
    volatile uint64_t flags;   // 0x00
    uint64_t pad8;             // 0x08
    volatile uint32_t kind;    // 0x10
    uint32_t pad14;            // 0x14
    volatile uint64_t field18; // 0x18
    GASObj* volatile obj;      // 0x20
    PropRef(GASObj* o, uint64_t f);
};

PropRef::PropRef(GASObj* o, uint64_t f)
{
    this->flags = f | 1;
    this->kind = 0xc;
    this->field18 = 0;
    this->obj = o;
    if (o)
    {
        uint32_t r = o->refCount;
        ++r;
        r &= 0x8fbfffff;
        o->refCount = r;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_Value

// @f4 0x1420620d0
namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_SlotInfo_u_int64 {
// The reference-counted payload whose flags word is at +0x20.  src: reasoned name
struct Payload {
    char pad00[0x20];
    uint32_t flags;   // +0x20
};

// The object initialised here.  src: reasoned name
struct Holder {
    void* first;      // +0x00
    void* second;     // +0x08
    uint32_t kind;    // +0x10
    char pad14[0x04];
    void* field18;    // +0x18
    Payload* payload; // +0x20
};

// Initialises the holder and takes the payload reference.  src: reasoned name
Holder* Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_SlotInfo_u_int64(Holder* self, Payload* payload, void* first, void* second)
{
    self->first = first;
    self->second = second;
    self->kind = 0xc;
    self->field18 = NULL;
    self->payload = payload;

    if (self->payload != NULL) {
        Payload* p = self->payload;
        p->flags = (p->flags + 1) & 0x8fbfffff;
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_ctor_Scaleform_GFx_AS3_Object_Scaleform_GFx_AS3_SlotInfo_u_int64

// @f4 0x142062100
namespace ns_Scaleform_GFx_AS3_PropRef_ctor_void {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And18(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    return fields;
}
}   // namespace ns_Scaleform_GFx_AS3_PropRef_ctor_void

// @f4 0x142062120
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo {
struct Object;
struct Arg1;
struct Type2_1d8;
class Type3_c8;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x80];
	Member88_Object k88;
};

struct Arg1
{
	char pad00[0x1d8];
	Type2_1d8* p1d8;
};

struct Type2_1d8
{
	char pad00[0xc8];
	Type3_c8* pc8;
};

class Type3_c8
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
	virtual void V10();
	char pad08[0x80];
	unsigned __int64 u88;
};

extern char Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, unsigned __int64);

Object* Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo(Object* apThis, Arg1* apArg1)
{
	Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
	apThis->p0 = Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
	Type3_c8* v0 = apArg1->p1d8->pc8;
	if (!v0->u88)
	{
	v0->V10();
	}
	Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apThis->k88, v0->u88);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_Scaleform_GFx_AS3_VM_Scaleform_GFx_AS3_ClassInfo

// @f4 0x142062190
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	char pad08[0x80];
	Member88_Object k88;
};

extern char Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, unsigned __int64);

Object* Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All(Object* apThis, void*, void*, unsigned __int64 auiArg3)
{
	Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
	apThis->p0 = Scaleform_GFx_AS3_InstanceTraits_Prototype_vftable;
	Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apThis->k88, auiArg3);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Prototype_ctor_AS3_All

// @f4 0x1420621d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor {
struct RenderContext;
struct RenderOwner;
struct ContextHandle
{
    RenderContext* context;
};

struct SharedResource
{
    uint8_t resourceState[0x18];
    uint32_t referenceCount;
};

struct ResourceReference
{
    SharedResource* resource;

    ResourceReference(const ResourceReference& source) : resource(source.resource)
    {
        ++resource->referenceCount;
    }
};

struct RenderBase
{
    const void* dispatch;
    uint8_t baseState[0xc0];
};

struct RenderObject : RenderBase
{
    RenderContext* context;
    ResourceReference reference;

    RenderObject* Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(RenderOwner* owner, const ResourceReference& resource,
        ContextHandle renderContext, RenderBase* parent, bool enabled, bool deferred);
};

extern const char Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable;
void Scaleform_GFx_AS3_Traits_ctor(RenderBase*, RenderOwner*, RenderBase*, bool, bool);

RenderObject* RenderObject::Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(RenderOwner* owner, const ResourceReference& resource,
    ContextHandle renderContext, RenderBase* parent, bool enabled, bool deferred)
{
    Scaleform_GFx_AS3_Traits_ctor(this, owner, parent, enabled, deferred);
    context = renderContext.context;
    dispatch = &Scaleform_GFx_AS3_InstanceTraits_RTraits_vftable;
    reference.ResourceReference::ResourceReference(resource);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor

// @f4 0x142062230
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

// @f4 0x142062590
namespace ns_Scaleform_GFx_AS3_ReadArgsMn_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Member138_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x138];
	Member138_Object k138;
};

void Scaleform_GFx_AS3_ReadArgs_ctor(Object*, unsigned __int64);
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void*, Arg1*, unsigned __int64);
void Scaleform_GFx_AS3_StackReader_Read(Object*, void*);

Object* Scaleform_GFx_AS3_ReadArgsMn_ctor(Object* apThis, Arg1* apArg1, void*, unsigned __int64 auiArg3)
{
	Scaleform_GFx_AS3_ReadArgs_ctor(apThis, apArg1->u28);
	Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&apThis->k138, apArg1, auiArg3);
	Scaleform_GFx_AS3_StackReader_Read(apThis, &apThis->k138);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMn_ctor

// @f4 0x1420625f0
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMn_ctor {
uint64_t Scaleform_GFx_AS3_TR_ReadArgs_ctor(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_TR_StackReader_Read(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_TR_ReadArgsMn_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(arg1, value1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x140) = arg2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0xb0);
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(arg1 + 0x148, arg2, ((static_cast<uint64_t>(static_cast<uint32_t>(arg5)) << 4) + value5));
    const uint64_t callResult3 = Scaleform_GFx_AS3_TR_StackReader_Read(arg1, arg1 + 0x148);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + static_cast<uint32_t>(callResult3));
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMn_ctor

// @f4 0x142062660
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    uint8_t pad10[0x128];
    unsigned char m138;
    uint8_t pad139[0x2f];
    unsigned char m168;
};

struct Object3
{
    Object4* m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

struct Object5
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern "C" void Scaleform_GFx_AS3_ReadArgs_ctor(void*, void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void*, void*, void*);
extern "C" void Scaleform_GFx_AS3_StackReader_Read(void*, void*);
extern "C" void Scaleform_GFx_AS3_StackReader_CheckObject(void*, Object5*, void*);

void* Scaleform_GFx_AS3_ReadArgsMnObject_ctor(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4)
{
    Scaleform_GFx_AS3_ReadArgs_ctor(apArg1, apArg2->m28, apArg3, apArg4);
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&apArg1->m138, apArg2, apArg4);
    Scaleform_GFx_AS3_StackReader_Read(apArg1, &apArg1->m138);
    Object5* sub = (Object5*)&apArg1->m168;
    Object3* value3 = apArg1->m8;
    sub->m0 = value3->m0->m0;
    sub->m8 = value3->m0->m8;
    Object4* value4 = value3->m0;
    sub->m10 = value4->m10;
    sub->m18 = value4->m18;
    (*(__int64*)&value3->m0) += -0x20;
    Scaleform_GFx_AS3_StackReader_CheckObject(apArg1, sub, value3);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMnObject_ctor

// @f4 0x142062700
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMnObject_ctor {
struct Arg1;
struct Object;
struct Type2_98;
struct Arg2;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x68];
	Type2_98* p98;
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
	unsigned int u10;
	char pad14[0x12c];
	Arg1* p140;
	Member148_Object k148;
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

struct Arg2
{
	char pad00[0x38];
	Member38_Arg2 k38;
};

void Scaleform_GFx_AS3_TR_ReadArgs_ctor(Object*, unsigned __int64);
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void*, Arg1*, unsigned __int64);
unsigned int Scaleform_GFx_AS3_TR_StackReader_Read(Object*, void*);
void Scaleform_ArrayBase_Pop_AS3_All(void*, void*);

Object* Scaleform_GFx_AS3_TR_ReadArgsMnObject_ctor(Object* apThis, Arg1* apArg1, Arg2* apArg2, void*, unsigned int auiArg4)
{
	Scaleform_GFx_AS3_TR_ReadArgs_ctor(apThis, apArg1->u28);
	apThis->p140 = apArg1;
	Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&apThis->k148, apArg1, ((unsigned __int64)((unsigned int)auiArg4) << 4) + apArg1->p98->ub0);
	unsigned int r2 = Scaleform_GFx_AS3_TR_StackReader_Read(apThis, &apThis->k148);
	apThis->u10 = apThis->u10 + (unsigned int)r2;
	Scaleform_ArrayBase_Pop_AS3_All(&apArg2->k38, &apThis->k178);
	++apThis->u10;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsMnObject_ctor

// @f4 0x142062790
namespace ns_Scaleform_GFx_AS3_ReadArgsMnObjectRef_ctor {
struct Arg1;
struct Object;
struct Type2_8;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Member138_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x8];
	Type2_8* p8;
	char pad10[0x128];
	Member138_Object k138;
	unsigned __int64 u168;
};

struct Type2_8
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_ReadArgs_ctor(Object*, unsigned __int64);
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void*, Arg1*, unsigned __int64);
void Scaleform_GFx_AS3_StackReader_Read(Object*, void*);
void Scaleform_GFx_AS3_StackReader_CheckObject(Object*, unsigned __int64);

Object* Scaleform_GFx_AS3_ReadArgsMnObjectRef_ctor(Object* apThis, Arg1* apArg1, void*, unsigned __int64 auiArg3)
{
	Scaleform_GFx_AS3_ReadArgs_ctor(apThis, apArg1->u28);
	Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&apThis->k138, apArg1, auiArg3);
	Scaleform_GFx_AS3_StackReader_Read(apThis, &apThis->k138);
	unsigned __int64 v0 = apThis->p8->u0;
	apThis->u168 = v0;
	Scaleform_GFx_AS3_StackReader_CheckObject(apThis, v0);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsMnObjectRef_ctor

// @f4 0x142062810
namespace ns_Scaleform_GFx_AS3_ReadArgsObject_ctor {
struct OpStack;

struct ValueData
{
    uint64_t lo;
    uint64_t hi;
};

struct Value
{
    uint32_t flags;
    void* bonus;
    ValueData value;

    void PickTop(OpStack& stack);
};

struct OpStack
{
    Value* top;
};

inline void Value::PickTop(OpStack& stack)
{
    flags = stack.top->flags;
    bonus = stack.top->bonus;
    value = stack.top->value;
    --stack.top;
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
    VM* vm;
    OpStack* opStack;
    uint32_t argCount;
    Value fixedArgs[8];
    ExtraArgs extraArgs;
    Value self;

    ReadArgsObject* Scaleform_GFx_AS3_ReadArgsObject_ctor(VM* machine, uint32_t count);
    ReadArgsObject* Scaleform_GFx_AS3_ReadArgs_ctor(VM* machine, uint32_t count);
    void Scaleform_GFx_AS3_StackReader_CheckObject(const Value& object);
};

ReadArgsObject* ReadArgsObject::Scaleform_GFx_AS3_ReadArgsObject_ctor(VM* machine, uint32_t count)
{
    Scaleform_GFx_AS3_ReadArgs_ctor(machine, count);
    self.PickTop(*opStack);
    Scaleform_GFx_AS3_StackReader_CheckObject(self);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObject_ctor

// @f4 0x142062870
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObject_ctor {
extern "C" void Scaleform_GFx_AS3_TR_ReadArgs_ctor(void* self);
extern "C" void Scaleform_ArrayBase_Pop_AS3_All(void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x12C];
};

extern "C" Cls* Scaleform_GFx_AS3_TR_ReadArgsObject_ctor(Cls* self, void* arg2, uint8_t* arg3)
{
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(self);
    Scaleform_ArrayBase_Pop_AS3_All(arg3 + 0x38, reinterpret_cast<uint8_t*>(self) + 0x140);
    self->unk10++;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObject_ctor

// @f4 0x1420628b0
namespace ns_Scaleform_GFx_AS3_ReadArgsObjectRef_ctor {
struct Object;
struct Type1_8;

struct Object
{
	char pad00[0x8];
	Type1_8* p8;
	char pad10[0x128];
	unsigned __int64 u138;
};

struct Type1_8
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_ReadArgs_ctor();
void Scaleform_GFx_AS3_StackReader_CheckObject(Object*, unsigned __int64);

Object* Scaleform_GFx_AS3_ReadArgsObjectRef_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_ReadArgs_ctor();
	unsigned __int64 v0 = apThis->p8->u0;
	apThis->u138 = v0;
	Scaleform_GFx_AS3_StackReader_CheckObject(apThis, v0);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObjectRef_ctor

// @f4 0x1420628e0
namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

struct AS3Value
{
    unsigned int type;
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
    target->type = first->type;
    target->data[0] = (*(Scaleform::GFx::AS3::AS3Value**)stackPtr)->data[0];
    Scaleform::GFx::AS3::AS3Value* firstAlt = *(Scaleform::GFx::AS3::AS3Value**)stackPtr;
    target->data[1] = firstAlt->data[1];
    target->data[2] = firstAlt->data[2];
    *(unsigned long long*)stackPtr -= 0x20;

    Scaleform_GFx_AS3_StackReader_CheckObject(this, target);

    unsigned char* stackPtr2 = *(unsigned char**)((unsigned char*)this + 8);
    Scaleform::GFx::AS3::AS3Value* second = *(Scaleform::GFx::AS3::AS3Value**)stackPtr2;
    value.type = second->type;
    value.data[0] = (*(Scaleform::GFx::AS3::AS3Value**)stackPtr2)->data[0];
    Scaleform::GFx::AS3::AS3Value* secondAlt2 = *(Scaleform::GFx::AS3::AS3Value**)stackPtr2;
    value.data[1] = secondAlt2->data[1];
    value.data[2] = secondAlt2->data[2];
    *(unsigned long long*)stackPtr2 -= 0x20;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArgsObjectValue_ctor

// @f4 0x142062970
namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_ctor {
struct Field { char pad[0x20]; };

struct Source
{
    char pad00[0x38];
    Field field;      // 0x38
};

struct Object
{
    char pad00[0x10];
    int32_t count;              // 0x10
    char pad14[0x140 - 0x14];
    Field first;      // 0x140
    Field second;     // 0x160
};

void Scaleform_GFx_AS3_TR_ReadArgs_ctor(Object* self, void* a, Source* source);
void Scaleform_ArrayBase_Pop_AS3_All(Field* from, Field* to);

Object* Scaleform_GFx_AS3_TR_ReadArgsObjectValue_ctor(Object* self, void* a, Source* source)
{
    Scaleform_GFx_AS3_TR_ReadArgs_ctor(self, a, source);
    Scaleform_ArrayBase_Pop_AS3_All(&source->field, &self->first);
    ++self->count;
    Scaleform_ArrayBase_Pop_AS3_All(&source->field, &self->second);
    ++self->count;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadArgsObjectValue_ctor

// @f4 0x1420629c0
namespace ns_Scaleform_GFx_AS3_ReadMn_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x28];
	unsigned __int64 u28;
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
};

void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void*);
void Scaleform_GFx_AS3_StackReader_Read(Object*, void*);

Object* Scaleform_GFx_AS3_ReadMn_ctor(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u28;
	apThis->u0 = v0;
	apThis->u8 = v0 + 0x40;
	Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&apThis->k10);
	Scaleform_GFx_AS3_StackReader_Read(apThis, &apThis->k10);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadMn_ctor

// @f4 0x142062a00
namespace ns_Scaleform_GFx_AS3_TR_ReadMn_ctor {
// src: PC_PDB_2019 0x142062a00
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile { public: uint8_t pad[0x28]; void* f28; };
namespace Abc { class File {}; }
class Multiname { public: uint8_t pad[16]; };
namespace TR { class StackReader {}; }
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(Multiname* self, VMFile& f, const Abc::File& a);
int  Scaleform_GFx_AS3_TR_StackReader_Read(void* self, Multiname& m);

}}}

using namespace Scaleform::GFx::AS3;

struct VMAbcFile : VMFile
{
    uint8_t pad[0x68];
    void* f98;                 // 0x98
};
struct State { uint8_t pad[0x38]; uint8_t f38[8]; };

struct ReadMn : TR::StackReader
{
    void* volatile f0;             // 0x00
    State* volatile f8;            // 0x08
    int volatile f10;              // 0x10
    uint8_t pad[4];
    VMAbcFile* volatile f18;       // 0x18
    Multiname mn;                  // 0x20
    ReadMn(VMAbcFile& file, State& s, unsigned long mn_index);
};

ReadMn::ReadMn(VMAbcFile& file, State& s, unsigned long mn_index)
{
    void* f28 = file.f28;
    this->f8 = &s;
    this->f10 = 0;
    this->f0 = f28;
    this->f18 = &file;
    uint8_t* base = *(uint8_t**)((uint8_t*)&file + 0x98);
    uint64_t idx = mn_index;
    Abc::File* elem = (Abc::File*)(*(uint8_t**)(base + 0xb0) + idx * 16);
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&this->mn, file, *elem);
    int r = Scaleform_GFx_AS3_TR_StackReader_Read(this, this->mn);
    this->f10 += r;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMn_ctor

// @f4 0x142062aa0
namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_ctor {
// src: PC_PDB_2019 0x142062aa0
void Scaleform_ArrayBase_Pop_AS3_All(void* a, void* b);

struct VMAbcFile
{
    uint8_t pad0[0x28];
    void* f28;          // 0x28
    uint8_t pad2[0x68];
    void* f98;          // 0x98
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
    this->f0 = file.f28;
    this->f8 = &s;
    this->f10 = 0;
    this->f18 = &file;
    void* arr = file.f98;
    this->f20 = (uint8_t*)*(void**)((uint8_t*)arr + 0xb0) + (uint64_t)mn_index * 16;
    Scaleform_ArrayBase_Pop_AS3_All(&s.f38, &this->value);
    ++this->f10;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMnCtValue_ctor

// @f4 0x142062b00
namespace ns_Scaleform_GFx_AS3_TR_ReadMnObject_ctor {
// src: PC_PDB_2019 0x142062b00
namespace Scaleform { namespace GFx { namespace AS3 {

class VMFile { public: uint8_t pad[0x28]; void* f28; };
namespace Abc { class File {}; }
class Multiname { public: uint8_t pad[16]; };
namespace TR { class StackReader {}; }
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(Multiname* self, VMFile& f, const Abc::File& a);
int  Scaleform_GFx_AS3_TR_StackReader_Read(void* self, Multiname& m);

struct Value { uint32_t Flags; uint8_t pad[12]; uint64_t p10; uint64_t p18; };
void Scaleform_ArrayBase_Pop_AS3_All(void* self, Value& out);

}}}

using namespace Scaleform::GFx::AS3;

struct VMAbcFile : VMFile
{
    uint8_t pad[0x68];
    void* f98;                 // 0x98
};
struct State
{
    uint8_t pad[0x38];
    uint8_t OpStack[0x40];     // 0x38
};

struct ReadMnObject : TR::StackReader
{
    void* volatile f0;             // 0x00
    State* volatile f8;            // 0x08
    int volatile f10;              // 0x10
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
    this->f8 = &s;
    this->f10 = 0;
    this->f0 = f28;
    this->f18 = &file;
    uint8_t* base = *(uint8_t**)((uint8_t*)&file + 0x98);
    uint64_t idx = mn_index;
    Abc::File* elem = (Abc::File*)(*(uint8_t**)(base + 0xb0) + idx * 16);
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(&this->mn, file, *elem);
    int r = Scaleform_GFx_AS3_TR_StackReader_Read(this, this->mn);
    this->f10 += r;
    Scaleform_ArrayBase_Pop_AS3_All(&s.OpStack[0], this->ArgObject);
    ++this->f10;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadMnObject_ctor

// @f4 0x142062b80
namespace ns_Scaleform_GFx_AS3_ReadMnObjectRef_ctor {
extern "C" void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void* self);
extern "C" void Scaleform_GFx_AS3_StackReader_Read(void* self, void* ptr);
extern "C" void Scaleform_GFx_AS3_StackReader_CheckObject(void* self);

struct Cls {
    uint8_t unk00[0x08];
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20[0x20];
    void* unk40;
};

extern "C" Cls* Scaleform_GFx_AS3_ReadMnObjectRef_ctor(Cls* self, void* src)
{
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(src) + 0x28);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(rcx - 0x10) = p;
    void* q = static_cast<uint8_t*>(p) + 0x40;
    *reinterpret_cast<void**>(rcx - 8) = q;
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(rcx);
    Scaleform_GFx_AS3_StackReader_Read(self, &self->unk10);
    void** v = static_cast<void**>(self->unk08);
    self->unk40 = *v;
    Scaleform_GFx_AS3_StackReader_CheckObject(self);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadMnObjectRef_ctor

// @f4 0x142062be0
namespace ns_Scaleform_GFx_AS3_TR_ReadObject_ctor {
// A tagged, reference-counted value.  src: reasoned name
struct Value {
    int32_t type;    // 0x00
    int32_t pad04;   // 0x04
    void* ref;       // 0x08
    void* data10;    // 0x10
    void* data18;    // 0x18
};

// The container holding the values.  src: reasoned name
struct ValueArray {
    Value* items;     // 0x00
    uint64_t size;    // 0x08
    void* data10;     // 0x10
    void* data18;     // 0x18
};

// The object whose last value is snapshotted.  src: reasoned name
struct Source {
    unsigned char unknown000[0x38];
    ValueArray values;  // 0x38
};

// The snapshot entry: who owns it, the source and the copied value.
// src: reasoned name
struct Snapshot {
    void* owner;       // 0x00
    void* source;      // 0x08
    uint32_t count;    // 0x10
    Value value;       // 0x18
};

// Copies the last value of the container into the out slot.  src: reasoned name
extern "C" void Scaleform_ArrayBase_Pop_AS3_All(ValueArray* array, Value* out);

// Builds a snapshot from the source's newest value and returns it.
// src: reasoned name
void* Scaleform_GFx_AS3_TR_ReadObject_ctor(Snapshot* self, void* owner, Source* source)
{
    self->owner = owner;
    self->source = source;
    self->count = 0;
    Scaleform_ArrayBase_Pop_AS3_All(&source->values, &self->value);
    ++self->count;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadObject_ctor

// @f4 0x142062c10
namespace ns_Scaleform_GFx_AS3_ReadObjectRef_ctor {
uint64_t Scaleform_GFx_AS3_StackReader_CheckObject(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_ReadObjectRef_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2 + 0x40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value3;
    Scaleform_GFx_AS3_StackReader_CheckObject(arg1, value3);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ReadObjectRef_ctor

// @f4 0x142062c80
namespace ns_Scaleform_GFx_AS3_TR_ReadValue_ctor {
uint64_t Scaleform_ArrayBase_Pop_AS3_All(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_TR_ReadValue_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    Scaleform_ArrayBase_Pop_AS3_All(arg3 + 0x38, arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValue_ctor

// @f4 0x142062d30
namespace ns_Scaleform_GFx_AS3_TR_ReadValueMn_ctor {
uint64_t Scaleform_ArrayBase_Pop_AS3_All(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_TR_StackReader_Read(uint64_t, uint64_t);

uint64_t Scaleform_GFx_AS3_TR_ReadValueMn_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint32_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    Scaleform_ArrayBase_Pop_AS3_All(arg3 + 0x38, arg1 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = arg2;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0xb0);
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(arg1 + 0x40, arg2, ((static_cast<uint64_t>(arg4) << 4) + value9));
    const uint64_t callResult3 = Scaleform_GFx_AS3_TR_StackReader_Read(arg1, arg1 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x10) + static_cast<uint32_t>(callResult3));
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueMn_ctor

// @f4 0x142062dc0
namespace ns_Scaleform_GFx_AS3_ReadValueMnObject_ctor {
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(__int64, __int64, __int64, __int64);
void Scaleform_GFx_AS3_StackReader_CheckObject(__int64, __int64, __int64);
void Scaleform_GFx_AS3_StackReader_Read(__int64, __int64);

__int64 Scaleform_GFx_AS3_ReadValueMnObject_ctor(__int64 obj, __int64 obj2, __int64 value)
{
    __int64 ptr = *(__int64*)((char*)obj2 + 0x28);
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
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(ptr3, obj2, value, value2);
    Scaleform_GFx_AS3_StackReader_Read(obj, obj + 48);
    __int64 ptr5 = *(__int64*)((char*)obj + 8);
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
}   // namespace ns_Scaleform_GFx_AS3_ReadValueMnObject_ctor

// @f4 0x142062e70
namespace ns_Scaleform_GFx_AS3_TR_ReadValueMnObject_ctor {
struct Source;
struct Parent
{
    char pad00[0x38];
    char list[8];                   // 0x38
};

struct Table
{
    char pad00[0xb0];
    char* entries;                  // 0xb0
};

struct Mid
{
    char pad00[0x98];
    Table* table;         // 0x98
};

struct Source
{
    char pad00[0x28];
    void* first;                    // 0x28
    char pad30[0x68];
    Table* table;         // 0x98
};

struct Node
{
    void* first;                    // 0x00
    Parent* parent;       // 0x08
    int count;                      // 0x10
    char pad14[4];
    char link[0x20];                // 0x18
    Source* source;       // 0x38
    char block[0x30];               // 0x40
    char tail[0x10];                // 0x70
};

void Scaleform_ArrayBase_Pop_AS3_All(void* list, void* link);
void Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(void* block, Source* source, char* entry);
int Scaleform_GFx_AS3_TR_StackReader_Read(Node* node, void* block);

Node* Scaleform_GFx_AS3_TR_ReadValueMnObject_ctor(Node* node, Source* source, Parent* parent, uint32_t index)
{
    node->first = source->first;
    node->parent = parent;
    node->count = 0;
    Scaleform_ArrayBase_Pop_AS3_All(parent->list, node->link);
    ++node->count;
    node->source = source;
    Scaleform_GFx_AS3_Multiname_ctor_Scaleform_GFx_AS3_VMFile_Scaleform_GFx_AS3_Abc_Multiname(node->block, source, source->table->entries + ((uint64_t)index << 4));
    node->count += Scaleform_GFx_AS3_TR_StackReader_Read(node, node->block);
    Scaleform_ArrayBase_Pop_AS3_All(parent->list, node->tail);
    ++node->count;
    return node;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueMnObject_ctor

// @f4 0x142062f20
namespace ns_Scaleform_GFx_AS3_ReadValueObject_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint8_t pad04[4];
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct ValueStack {
    Value* data;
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
    this->first.Flags = stack->data->Flags;
    this->first.field08 = stack->data->field08;
    Value* source = stack->data;
    this->first.field10 = source->field10;
    this->first.field18 = source->field18;
    Value* dest = &this->second;
    stack->data = (Value*)((uint8_t*)stack->data - 0x20);
    ValueStack* current = this->stack;
    source = current->data;
    dest->Flags = source->Flags;
    source = current->data;
    dest->field08 = source->field08;
    source = current->data;
    dest->field10 = source->field10;
    dest->field18 = source->field18;
    current->data = (Value*)((uint8_t*)current->data - 0x20);
    Scaleform_GFx_AS3_StackReader_CheckObject(this, this->second);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadValueObject_ctor

// @f4 0x142062fa0
namespace ns_Scaleform_GFx_AS3_TR_ReadValueObject_ctor {
// Scaleform_GFx_AS3_TR_ReadValueObject_ctor: sets up a two-slot snapshot of a source's state: records the owner and the
// source, then copies the source's state into both slots, counting them. Returns the snapshot.

struct StateSlot
{
    unsigned char pad00[0x20];
};

struct SourceState
{
    void Scaleform_ArrayBase_Pop_AS3_All(StateSlot* a_slot);
};

struct StateSource
{
    unsigned char pad00[0x38];
    SourceState state;
};

struct StateSnapshot
{
    StateSnapshot* Scaleform_GFx_AS3_TR_ReadValueObject_ctor(void* a_owner, StateSource* a_source);

    void* owner;
    StateSource* source;
    uint32_t count;
    uint32_t pad14;
    StateSlot slots[2];
};

StateSnapshot* StateSnapshot::Scaleform_GFx_AS3_TR_ReadValueObject_ctor(void* a_owner, StateSource* a_source)
{
    owner = a_owner;
    source = a_source;
    count = 0;
    SourceState* state = &a_source->state;
    state->Scaleform_ArrayBase_Pop_AS3_All(&slots[0]);
    ++count;
    state->Scaleform_ArrayBase_Pop_AS3_All(&slots[1]);
    ++count;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_TR_ReadValueObject_ctor

// @f4 0x142063290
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

extern uint8_t* Scaleform_GFx_AS3_ShapeObject_vftable;
extern uint8_t* Scaleform_GFx_AS3_ShapeObject_vftable_2;
extern uint8_t* Scaleform_GFx_AS3_ShapeObject_vftable_3;
uint8_t Scaleform_GFx_AS3_AvmDisplayObj_ctor(uint8_t *, uint8_t *);

uint8_t Scaleform_GFx_DisplayObject_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t);

uint8_t * Scaleform_GFx_AS3_ShapeObject_ctor(uint8_t *self,uint8_t *a1,uint64_t a2,uint64_t a3, uint32_t *a5)
{
    (*(uint32_t *)((uint8_t *)&a5 + 0)) = *a5;
    Scaleform_GFx_DisplayObject_ctor((uint8_t *)self,(uint8_t *)(a2),(uint8_t *)(a3),(uint8_t)(&a5));
    Scaleform_GFx_AS3_AvmDisplayObj_ctor((uint8_t *)(self + 0x90),(uint8_t *)self);
    *(uint8_t ***)self = &Scaleform_GFx_AS3_ShapeObject_vftable;
    *(uint8_t ***)(self + 0x18) = &Scaleform_GFx_AS3_ShapeObject_vftable_2;
    *(uint8_t ***)(self + 0x90) = &Scaleform_GFx_AS3_ShapeObject_vftable_3;
    if (a1 != (uint8_t *)0x0) {
        ((Scaleform::GFx::Resource *)(a1))->AddRef();
    }
    *(uint8_t **)(self + 200) = a1;
    *(uint64_t *)(self + 0xd0) = 0;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ShapeObject_ctor

// @f4 0x142063420
namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo {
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
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_Scaleform_GFx_AS3_SlotInfo

// @f4 0x1420634f0
namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All {
struct Object;
struct Object2;

struct Object
{
    unsigned int m0; // +0x0
    int m4; // +0x4
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};


void* Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All(Object* apArg1, void* apArg2, Object2* apArg3, int apArg4)
{
    apArg1->m0 = 0xffff8000;
    apArg1->m4 = 0;
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    if (apArg3 != 0)
    {
        apArg3->m20 = (apArg3->m20 + 1) & 0x8fbfffff;
    }
    (&apArg1->m18)[0] = 0;
    apArg1->m0 &= -0x400;
    apArg1->m20 = 0;
    apArg1->m0 |= ((((((((((unsigned int)apArg4 >> 4) & 1) * 4) | (((unsigned int)apArg4 >> 3) & 1)) * 4) | (((unsigned int)apArg4 >> 2) & 1)) * 4) | (((unsigned int)apArg4 >> 1) & 1)) * 4) | (apArg4 & 1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SlotInfo_ctor_AS3_All
