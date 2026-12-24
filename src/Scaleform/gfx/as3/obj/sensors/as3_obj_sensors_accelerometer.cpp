// Functions of Scaleform/gfx/as3/obj/sensors/as3_obj_sensors_accelerometer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x1424184f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_sensors_Accelerometer_0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_sensors_Accelerometer_0_bool(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_sensors_Accelerometer_0

// @f4 0x142418560
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_MakeClassTraits {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char Scaleform_GFx_AS3_fl_sensors_AccelerometerCI;
extern char Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable;
extern char Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable;
extern char Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void Scaleform_GFx_AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(primary, params, &Scaleform_GFx_AS3_fl_sensors_AccelerometerCI);
        primary->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(secondary, params, &Scaleform_GFx_AS3_fl_sensors_AccelerometerCI);
        secondary->vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable;
    }
    else
        secondary = 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        Scaleform_GFx_AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable;
    }
    return holder;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_MakeClassTraits

// @f4 0x142418650
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_sensors {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_sensors(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = Scaleform_GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors(Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors_at_8 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_sensors

// @f4 0x1424186e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_sensors_Accelerometer {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_sensors_Accelerometer_0(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_sensors_Accelerometer

// @f4 0x142418750
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_fl_sensors {
void Scaleform_GFx_AS3_Value_Pick_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_sensors(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_fl_sensors

// @f4 0x142418780
namespace ns_Scaleform_GFx_AS3_Value_Pick_fl_sensors {
// Scaleform_GFx_AS3_Value_Pick_fl_sensors: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_fl_sensors(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_fl_sensors

// @f4 0x1424187a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor {
struct Object;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(Object* object); // base class constructor

extern void* Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable[]; // the class's vtable (no RTTI name)

struct Object
{
    Object* Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor();

    void** vtable; // 0x00
};

// Constructor: builds the base, then installs the vtable.
Object* Object::Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vtable = Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_ctor

// @f4 0x1424187d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_ctor

// @f4 0x142418800
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_ctor

// @f4 0x142418830
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_ctor {
// The subsystem the object registers with.
struct System
{
    unsigned char m_pad000[0x10];  // 0x00
    void* m_field10;               // 0x10
};

// The owner the object hangs off; the system pointer sits far into it.
struct Owner
{
    unsigned char m_pad000[0x2d0];  // 0x000
    System* m_field2d0;             // 0x2d0
};

// The object under construction.
struct TrackedObject
{
    void* m_vtbl;                    // 0x00
    unsigned char m_pad008[0x38];    // 0x08
    Owner* m_field40;                // 0x40
    unsigned char m_pad048[0x10];    // 0x48
    unsigned int m_id;               // 0x58
};

extern "C" void* Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern "C" unsigned int Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;

extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(TrackedObject* self, void* arg);
extern "C" void Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(System* system, TrackedObject* self);
extern "C" void Scaleform_GFx_MovieImpl_RegisterAccelerometer(void* target, unsigned int id);

// Builds the tracked object on top of its base and registers it with the
// subsystem of the owner it was given.
TrackedObject* Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_ctor(TrackedObject* self, void* arg)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(self, arg);
    self->m_vtbl = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
    self->m_id = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount++;

    Owner* owner = self->m_field40;
    Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(owner->m_field2d0, self);
    Scaleform_GFx_MovieImpl_RegisterAccelerometer(owner->m_field2d0->m_field10, self->m_id);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_ctor

// @f4 0x142418890
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_dtor {
struct MovieBinding
{
    unsigned char bindingState[0x20];
    uint32_t refsAndFlags;
};

struct MovieInstance
{
    unsigned char movieState[0xc8];
    uintptr_t taggedBinding;
};

void Scaleform_GFx_AS3_Traits_dtor(MovieInstance* movie);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(MovieBinding* binding);

void Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_dtor(MovieInstance* movie)
{
    const uintptr_t tagged = movie->taggedBinding;
    if (tagged)
    {
        if (tagged & 1)
        {
            movie->taggedBinding = tagged - 1;
            return Scaleform_GFx_AS3_Traits_dtor(movie);
        }

        MovieBinding* binding = reinterpret_cast<MovieBinding*>(tagged);
        const uint32_t refsAndFlags = binding->refsAndFlags;
        if (refsAndFlags & 0x3fffff)
        {
            binding->refsAndFlags = refsAndFlags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(binding);
        }
    }
    return Scaleform_GFx_AS3_Traits_dtor(movie);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_dtor

// @f4 0x142418910
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_dtor {
struct Object;
struct Type1_40;
struct Type2_2d0;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
void Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Object*);
void Scaleform_GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Object*);

void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_dtor(Object* apThis)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	unsigned int v2 = apThis->u58;
	Scaleform_GFx_MovieImpl_UnregisterAccelerometer(v1, apThis->u58);
	}
	}
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_dtor

// @f4 0x142418970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x1424189e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x142418a20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x142418a60
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_scalar_deleting_dtor {
struct Object;
struct Type1_40;
struct Type2_2d0;
class Type;

struct Object
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x9];
	unsigned char u9;
	char pad0a[0x2c6];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

class Type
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
	virtual void V11();
	virtual void V12(Object*);
};

extern char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(unsigned int, Object*);
void Scaleform_GFx_MovieImpl_UnregisterAccelerometer(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Object*);

Object* Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	Type1_40* v0 = apThis->p40;
	apThis->p0 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
	if (!v0->u9)
	{
	if (!v0->p2d0)
	{
	Scaleform_GFx_AS3_MovieRoot_RemoveFromAccelerometers(0, apThis);
	}
	unsigned __int64 v1 = v0->p2d0->u10;
	if (v1)
	{
	Scaleform_GFx_MovieImpl_UnregisterAccelerometer(v1, apThis->u58);
	}
	}
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_scalar_deleting_dtor

// @f4 0x142418b00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(uint64_t, uint64_t);
uint64_t Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(uint64_t, uint64_t);
uint64_t Scaleform_GFx_MovieImpl_RegisterAccelerometer(uint64_t, uint32_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern uint32_t Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable);
        const uint32_t value4 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x58) = value4;
        Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount = (Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount + 1);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x40);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(value8, callResult1);
        const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x58);
        const uint64_t value12 = *reinterpret_cast<const uint64_t*>(value10 + 0x10);
        Scaleform_GFx_MovieImpl_RegisterAccelerometer(value12, value11);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeInstance

// @f4 0x142418ba0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeObject {
struct Result0;
struct Type1_40;
struct Type2_2d0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	Type1_40* p40;
	char pad48[0x10];
	unsigned int u58;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

extern char Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable[];
extern unsigned int Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(Type2_2d0*, Result0*);
void Scaleform_GFx_MovieImpl_RegisterAccelerometer(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_Value_Pick_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = Scaleform_GFx_AS3_Traits_Alloc(auiArg2);
	Result0* v1;
	if (r0)
	{
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(r0, auiArg2);
	r0->p0 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_vftable;
	r0->u58 = Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
	++Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_AccelerometerIdCount;
	Type1_40* v0 = r0->p40;
	Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(v0->p2d0, r0);
	Scaleform_GFx_MovieImpl_RegisterAccelerometer(v0->p2d0->u10, r0->u58);
	v1 = r0;
	}
	else
	{
	v1 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Object(auiArg1, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_sensors_Accelerometer_MakeObject

// @f4 0x142418c30
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener {
struct DisplayObject;
struct DisplayObjectList;
struct ObjectClass;
struct ObjectInitData;

struct ClassReference
{
    ObjectClass* value;
};

struct MovieClasses
{
    unsigned char stateBeforeTrackedClass[0x1e0];
    ObjectClass* trackedClass;
};

struct MovieContext
{
    unsigned char stateBeforeClasses[0x10];
    MovieClasses* classes;
    unsigned char stateBeforeTracker[0x2b8];
    DisplayObjectList* trackedObjects;
};

struct DisplayObject
{
    unsigned char stateBeforeMovie[0x40];
    MovieContext* movie;

    void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener(void* parent, const ClassReference& objectClass, ObjectInitData* init,
                       bool initialize, uint32_t flags, bool update);
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener(DisplayObject* object, void* parent, const ClassReference& objectClass,
                   ObjectInitData* init, bool initialize, uint32_t flags, bool update);
void Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(DisplayObjectList* list, DisplayObject* object);

void DisplayObject::Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener(void* parent, const ClassReference& objectClass,
                                 ObjectInitData* init, bool initialize, uint32_t flags, bool update)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_addEventListener(this, parent, objectClass, init, initialize, flags, update);
    if (movie->classes->trackedClass == objectClass.value)
        Scaleform_GFx_AS3_MovieRoot_AddToAccelerometers(movie->trackedObjects, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_addEventListener

// @f4 0x142418c90
namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet {
uint64_t Scaleform_GFx_MovieImpl_IsAccelerometerSupported(uint64_t);

uint64_t Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x80);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x2d0);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x10);
    const uint64_t callResult1 = Scaleform_GFx_MovieImpl_IsAccelerometerSupported(value4);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet

// @f4 0x142418cc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet {
struct Object;
struct Type1_40;
struct Type2_2d0;
struct Arg1;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

struct Type1_40
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Type2_2d0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char Scaleform_GFx_MovieImpl_IsAccelerometerMuted(unsigned __int64);

void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet(Object* apThis, Arg1* apArg1)
{
	Type1_40* v0 = apThis->p40;
	unsigned char r0 = Scaleform_GFx_MovieImpl_IsAccelerometerMuted(apThis->p40->p2d0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned char)v1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet

// @f4 0x142418cf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval {
// The Scaleform value the conversion reads.  src: reasoned name (RTTI family)
struct LookupValue {
    int32_t type;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t payload;  // +0x08
    double number;     // +0x10
};

// Converts the value and reports the result.  src: traced callee
extern "C" bool* Scaleform_GFx_AS3_Value_Convert2Int32(LookupValue* value, bool* converted, int32_t* number);

// Releases the value's payload.  src: traced callee
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LookupValue* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(LookupValue* value);

// Forwards the converted number to the value sink.  src: traced callee
extern "C" void Scaleform_GFx_MovieImpl_SetAccelerometerInterval(void* sink, int32_t id, int32_t number);

// The object that owns the value sink.  src: reasoned name
struct ValueOwner {
    char pad00[0x40];
    void* field40;   // +0x40
    char pad48[0x10];
    int32_t field58; // +0x58
};

// Converts a double to the owner's number slot and forwards it.  src: reasoned name
void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval(ValueOwner* self, double unused, double number)
{
    LookupValue value;
    value.number = number;
    value.type = 4;
    value.payload = 0;

    bool converted;
    int32_t result;
    bool ok = *Scaleform_GFx_AS3_Value_Convert2Int32(&value, &converted, &result);

    if ((value.type & 0x1f) > 9) {
        // Bit 9 of the tag selects which release path the payload needs.
        uint8_t flags = (uint8_t)((uint32_t)value.type >> 9);
        if (flags & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
    }

    if (ok) {
        void* manager = *reinterpret_cast<void**>(static_cast<char*>(self->field40) + 0x2d0);
        void* sink = *reinterpret_cast<void**>(static_cast<char*>(manager) + 0x10);
        Scaleform_GFx_MovieImpl_SetAccelerometerInterval(sink, self->field58, result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval

// @f4 0x142b37cf0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Sensors_All {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Sensors_All

// @f4 0x142b37d30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer = &MemberOwner::Scaleform_GFx_AS3_Classes_fl_sensors_Accelerometer_isSupportedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_sensors_Accelerometer

// @f4 0x142b37d60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0()
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0 = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_mutedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_sensors_Accelerometer_0

// @f4 0x142b37d90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval();
};

extern void (MemberOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors()
{
	Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors = &MemberOwner::Scaleform_GFx_AS3_Instances_fl_sensors_Accelerometer_setRequestedUpdateInterval;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_sensors
