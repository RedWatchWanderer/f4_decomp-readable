// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141a95d40
namespace ns_finishLoadedObjecthkbVariableBindingSetBinding {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbVariableBindingSetBinding(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbVariableBindingSetBinding

// @f4 0x141a95d60
namespace ns_cleanupLoadedObjecthkbVariableBindingSetBinding {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbVariableBindingSetBinding(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkbVariableBindingSetBinding

// @f4 0x141a95d70
namespace ns_finishLoadedObjecthkbVariableBindingSet {
extern uint8_t hkbVariableBindingSet_vftable;

void finishLoadedObjecthkbVariableBindingSet(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbVariableBindingSet_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbVariableBindingSet

// @f4 0x141a95d90
namespace ns_cleanupLoadedObjecthkbVariableBindingSet {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbVariableBindingSet(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbVariableBindingSet

// @f4 0x141a95da0
namespace ns_getVtablehkbVariableBindingSet {
extern unsigned char hkbVariableBindingSet_vftable[];

void* getVtablehkbVariableBindingSet()
{
    return hkbVariableBindingSet_vftable;
}
}   // namespace ns_getVtablehkbVariableBindingSet

// @f4 0x141a95db0
namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141a95db0  hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>::hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>()
struct hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag
{
    hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag();
};

hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag::hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a95dc0
namespace ns_hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141a95dc0  hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase<hkbVariableBindingSet::Binding>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag
{
    hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag();
};

hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag::hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag()
{
}
}   // namespace ns_hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a95dd0
namespace ns_hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor {
// src: PC_PDB_2019 0x141a95dd0  hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>::hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>()
struct hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor
{
    hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor();
};

hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor::hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor

// @f4 0x141a95de0
namespace ns_hkEnum_hkClassMember_Type_unsigned_char_ctor_void {
// src: PC_PDB_2019 0x141a95de0  hkEnum<hkClassMember::Type,unsigned char>::hkEnum<hkClassMember::Type,unsigned char>()
struct hkEnum_hkClassMember_Type_unsigned_char_ctor_void
{
    hkEnum_hkClassMember_Type_unsigned_char_ctor_void();
};

hkEnum_hkClassMember_Type_unsigned_char_ctor_void::hkEnum_hkClassMember_Type_unsigned_char_ctor_void()
{
}
}   // namespace ns_hkEnum_hkClassMember_Type_unsigned_char_ctor_void

// @f4 0x141a95df0
namespace ns_hkFlags_ctor {
// src: PC_PDB_2019 0x141a95df0
struct hkFlags_ctor
{
    hkFlags_ctor();
};

hkFlags_ctor::hkFlags_ctor()
{
}
}   // namespace ns_hkFlags_ctor

// @f4 0x141a95e00
namespace ns_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag
