// Functions of Scaleform/gfx/as3/obj/security/as3_obj_security_iuridereferencer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1424173f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_security_XMLSignatureValidatorCI;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(newRoot, context, &Scaleform_GFx_AS3_fl_security_XMLSignatureValidatorCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(child, context, &Scaleform_GFx_AS3_fl_security_XMLSignatureValidatorCI);
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_MakeClassTraits

// @f4 0x1424174d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_security_IURIDereferencerCI;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
MovieChild* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(newRoot, context, &Scaleform_GFx_AS3_fl_security_IURIDereferencerCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        child = Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(child, context, &Scaleform_GFx_AS3_fl_security_IURIDereferencerCI);
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_MakeClassTraits

// @f4 0x1424175b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_ctor

// @f4 0x1424175e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_ctor

// @f4 0x142417610
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor {
struct Counted
{
    char pad00[0x20];
    uint32_t refs;              // 0x20
};

class Owner
{
public:
    void Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor();
    void Scaleform_GFx_AS3_Traits_dtor();

    char pad00[0xc8];
    uintptr_t tagged;           // 0xc8
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* object);

void Owner::Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor()
{
    uintptr_t value = tagged;
    if (value)
    {
        if (value & 1)
        {
            tagged = value - 1;
            Scaleform_GFx_AS3_Traits_dtor();
            return;
        }
        Counted* object = (Counted*)value;
        uint32_t count = object->refs;
        if (count & 0x3fffff)
        {
            object->refs = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_dtor

// @f4 0x142417670
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_dtor {
struct ScriptObject
{
    void* dispatch;
    uintptr_t taggedCollector;
    ScriptObject* next;
    ScriptObject* previous;
    uint32_t referenceState;
};

struct ScriptBinding
{
    std::aligned_storage<0xc8, 8>::type bindingState;
    uintptr_t taggedObject;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ScriptObject* object);
void Scaleform_GFx_AS3_Traits_dtor(ScriptBinding* binding);

void Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_dtor(ScriptBinding* binding)
{
    const uintptr_t taggedObject = binding->taggedObject;
    if (taggedObject)
    {
        if (static_cast<uint8_t>(taggedObject) & 1)
        {
            binding->taggedObject = taggedObject - 1;
            return Scaleform_GFx_AS3_Traits_dtor(binding);
        }

        ScriptObject* object = reinterpret_cast<ScriptObject*>(taggedObject);
        const uint32_t state = object->referenceState;
        if (state & 0x3fffff)
        {
            object->referenceState = state - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }

    return Scaleform_GFx_AS3_Traits_dtor(binding);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_dtor

// @f4 0x1424176d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_IURIDereferencer_scalar_deleting_dtor

// @f4 0x142417740
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_security_XMLSignatureValidator_scalar_deleting_dtor

// @f4 0x142b37cb0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Security_All {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Security_All
