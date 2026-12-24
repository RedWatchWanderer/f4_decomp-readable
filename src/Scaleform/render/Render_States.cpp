// Functions of Scaleform/render/Render_States in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142326220
namespace ns_Scaleform_Render_FilterState_ctor {
extern "C" void* Scaleform_Render_FilterState_InterfaceImpl;
extern "C" void Scaleform_Render_FilterSet_Freeze(void* self);

struct Scaleform_Render_FilterState_ctor_Struct {
    void* vtable;
    void* unk08;
};

extern "C" Scaleform_Render_FilterState_ctor_Struct* Scaleform_Render_FilterState_ctor(Scaleform_Render_FilterState_ctor_Struct* self, void* arg)
{
    self->vtable = &Scaleform_Render_FilterState_InterfaceImpl;
    self->unk08 = arg;
    void** vtbl = reinterpret_cast<void**>(Scaleform_Render_FilterState_InterfaceImpl);
    typedef void (*VFunc)(void*, void*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[1]);
    func(&Scaleform_Render_FilterState_InterfaceImpl, arg, nullptr);
    Scaleform_Render_FilterSet_Freeze(arg);
    return self;
}
}   // namespace ns_Scaleform_Render_FilterState_ctor

// @f4 0x142326270
namespace ns_Scaleform_Render_MaskNodeState_Interface_ctor {
struct Object;

struct Object
{
	char* p0;
};

extern char Scaleform_Render_MaskNodeState_Interface_vftable[];
void Scaleform_Render_StateData_Interface_ctor(Object*, unsigned int);

Object* Scaleform_Render_MaskNodeState_Interface_ctor(Object* apThis)
{
	Scaleform_Render_StateData_Interface_ctor(apThis, 4);
	apThis->p0 = Scaleform_Render_MaskNodeState_Interface_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_ctor

// @f4 0x1423262a0
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_ctor {
struct Object;

struct Object
{
	char* p0;
};

extern char Scaleform_Render_OrigScale9ParentState_Interface_vftable[];
void Scaleform_Render_StateData_Interface_ctor(Object*, unsigned int);

Object* Scaleform_Render_OrigScale9ParentState_Interface_ctor(Object* apThis)
{
	Scaleform_Render_StateData_Interface_ctor(apThis, 8);
	apThis->p0 = Scaleform_Render_OrigScale9ParentState_Interface_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_ctor

// @f4 0x1423262d0
namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_Render_StateData_Interface_ctor(ConstructedObject* object);

extern const char Scaleform_Render_StateData_Interface_RefCountImpl_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_Render_StateData_Interface_RefCountImpl_ctor(ConstructedObject* object)
{
    Scaleform_Render_StateData_Interface_ctor(object);
    object->vtable = &Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    return object;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_ctor

// @f4 0x142326300
namespace ns_Scaleform_Render_StateData_Interface_Value_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_Render_StateData_Interface_Value_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_Render_StateData_Interface_Value_ctor();
};
// Base class constructor.
void Scaleform_Render_StateData_Interface_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_Render_StateData_Interface_Value_ctor()
{
    Scaleform_Render_StateData_Interface_ctor(this);
    vftable = Scaleform_Render_StateData_Interface_Value_vftable;
    return this;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_Value_ctor

// @f4 0x142326330
namespace ns_Scaleform_Render_State_ctor {
struct Scaleform_Render_State_ctor_Struct {
    void* unk00;
    void* unk08;
};

extern "C" Scaleform_Render_State_ctor_Struct* Scaleform_Render_State_ctor(Scaleform_Render_State_ctor_Struct* self, void* a2, void* a3)
{
    void* r10 = a3;
    void* r9 = a2;
    self->unk00 = a2;
    self->unk08 = a3;
    if (a2 != nullptr) {
        void** vtable = *reinterpret_cast<void***>(a2);
        typedef void (*VFunc)(void*, void*, void*);
        VFunc func = reinterpret_cast<VFunc>(vtable[1]);
        func(r9, r10, nullptr);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_State_ctor

// @f4 0x1423263d0
namespace ns_Scaleform_Render_MaskNodeState_Interface_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_MaskNodeState_Interface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_scalar_deleting_dtor

// @f4 0x142326400
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_OrigScale9ParentState_Interface_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_scalar_deleting_dtor

// @f4 0x142326430
namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_StateData_Interface_RefCountImpl_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_scalar_deleting_dtor

// @f4 0x142326460
namespace ns_Scaleform_Render_StateData_Interface_Value_scalar_deleting_dtor {
extern void* Scaleform_Render_StateData_Interface_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_StateData_Interface_Value_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_StateData_Interface_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_StateData_Interface_Value_scalar_deleting_dtor

// @f4 0x142326490
namespace ns_Scaleform_Render_MaskNodeState_Interface_AddRef {
void Scaleform_Render_MaskNodeState_Interface_AddRef(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg3) == 1)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg2 + 0x8) + 1);
    }
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_AddRef

// @f4 0x1423264a0
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_AddRef {
void Scaleform_Render_OrigScale9ParentState_Interface_AddRef(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(static_cast<uint32_t>(arg3) == 1)) {
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg2 + 0x8) + 1);
    }
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_AddRef

// @f4 0x1423264b0
namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_AddRef {
extern void Scaleform_RefCountImpl_AddRef(void* value);

void Scaleform_Render_StateData_Interface_RefCountImpl_AddRef(void*, void* value)
{
    Scaleform_RefCountImpl_AddRef(value);
}
}   // namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_AddRef

// @f4 0x1423264c0
namespace ns_Scaleform_Render_StateData_Interface_Value_AddRef {
// Does nothing (an empty override or callback).
void Scaleform_Render_StateData_Interface_Value_AddRef()
{
}
}   // namespace ns_Scaleform_Render_StateData_Interface_Value_AddRef

// @f4 0x1423264d0
namespace ns_Scaleform_Render_FilterState_GetFilter {
class PinnedArrayAllocator;
void Scaleform_Render_FilterSet_GetFilter(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void Scaleform_Render_FilterState_GetFilter();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::Scaleform_Render_FilterState_GetFilter()
{
    Scaleform_Render_FilterSet_GetFilter(allocator);
}
}   // namespace ns_Scaleform_Render_FilterState_GetFilter

// @f4 0x1423264e0
namespace ns_Scaleform_Render_FilterState_GetFilterCount {
uint32_t Scaleform_Render_FilterSet_GetFilterCount(void* object);

// Reasoned: Scaleform_Render_FilterSet_GetFilterCount of the object at 0x08, widened.
struct Scaleform_Render_FilterState_GetFilterCount_Owner
{
    uint64_t Scaleform_Render_FilterState_GetFilterCount() const;

    uint64_t unk00;
    void*    object; // 0x08
};

uint64_t Scaleform_Render_FilterState_GetFilterCount_Owner::Scaleform_Render_FilterState_GetFilterCount() const
{
    return Scaleform_Render_FilterSet_GetFilterCount(object);
}
}   // namespace ns_Scaleform_Render_FilterState_GetFilterCount

// @f4 0x142326500
namespace ns_Scaleform_Render_FilterState_GetFilters {
// Stand-in for the object whose pointer field at offset 8 this accessor returns.
struct Unk {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8 of the object.
void* Scaleform_Render_FilterState_GetFilters(Unk* obj) {
    return obj->unk08;
}
}   // namespace ns_Scaleform_Render_FilterState_GetFilters

// @f4 0x142326510
namespace ns_Scaleform_Render_StateData_InitDefaultStates_ForceLink {
// Does nothing (an empty override or callback).
void Scaleform_Render_StateData_InitDefaultStates_ForceLink()
{
}
}   // namespace ns_Scaleform_Render_StateData_InitDefaultStates_ForceLink

// @f4 0x142326520
namespace ns_Scaleform_Render_BlendState_IsTargetAllocationNeededForBlendMode {
// True for the values 2, 7, 13 and 14.  src: reasoned name
// What the values stand for is not known yet.
bool IsInValueSet2_7_13_14(unsigned int value)
{
    switch (value) {
    case 2:
    case 7:
    case 13:
    case 14:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_Scaleform_Render_BlendState_IsTargetAllocationNeededForBlendMode

// @f4 0x142326540
namespace ns_Scaleform_Render_MaskNodeState_Interface_Release {
struct Object
{
    uint8_t unknown000[8];
    uint64_t refCount;
};

void Scaleform_Render_ContextImpl_Entry_destroyHelper(Object* object);

void Scaleform_Render_MaskNodeState_Interface_Release(void* owner, Object* object, uint32_t flag)
{
    if (flag != 1)
    {
        if (--object->refCount == 0)
            Scaleform_Render_ContextImpl_Entry_destroyHelper(object);
    }
}
}   // namespace ns_Scaleform_Render_MaskNodeState_Interface_Release

// @f4 0x142326560
namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_Release {
void Scaleform_Render_ContextImpl_Entry_destroyHelper(void *object);

void Scaleform_Render_OrigScale9ParentState_Interface_Release(void *, void *object, int flag) {
  if (flag == 1) {
    return;
  }
  uint64_t *count =
      reinterpret_cast<uint64_t *>(static_cast<char *>(object) + 8);
  --*count;
  if (*count == 0) {
    Scaleform_Render_ContextImpl_Entry_destroyHelper(object);
  }
}
}   // namespace ns_Scaleform_Render_OrigScale9ParentState_Interface_Release

// @f4 0x142326580
namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_Release {
void Scaleform_RefCountImpl_Release(void* object); // releases a reference

// Reasoned: releases the object unless the mode is 2 (the owner is not used).
struct Scaleform_Render_StateData_Interface_RefCountImpl_Release_Owner
{
    void Scaleform_Render_StateData_Interface_RefCountImpl_Release(void* object, int32_t mode);
};

void Scaleform_Render_StateData_Interface_RefCountImpl_Release_Owner::Scaleform_Render_StateData_Interface_RefCountImpl_Release(void* object, int32_t mode)
{
    if (mode != 2)
        Scaleform_RefCountImpl_Release(object);
}
}   // namespace ns_Scaleform_Render_StateData_Interface_RefCountImpl_Release

// @f4 0x142326590
namespace ns_Scaleform_Render_StateData_Interface_Value_Release {
// Does nothing (an empty override or callback).
void Scaleform_Render_StateData_Interface_Value_Release()
{
}
}   // namespace ns_Scaleform_Render_StateData_Interface_Value_Release

// @f4 0x142b24670
namespace ns_init_Scaleform_Render_BlendState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_Value_vftable[];
extern void* Scaleform_Render_BlendState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_BlendState_InterfaceImpl();

void init_Scaleform_Render_BlendState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_BlendState_InterfaceImpl, 1);
    Scaleform_Render_BlendState_InterfaceImpl = Scaleform_Render_StateData_Interface_Value_vftable;
    atexit_atonexit(atexit_Scaleform_Render_BlendState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_BlendState_InterfaceImpl

// @f4 0x142b246b0
namespace ns_init_Scaleform_Render_FilterState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_FilterState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_FilterState_InterfaceImpl();

void init_Scaleform_Render_FilterState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_FilterState_InterfaceImpl, 3);
    Scaleform_Render_FilterState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_FilterState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_FilterState_InterfaceImpl

// @f4 0x142b246f0
namespace ns_init_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_Value_vftable[];
extern void* Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl();

void init_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl, 9);
    Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl = Scaleform_Render_StateData_Interface_Value_vftable;
    atexit_atonexit(atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl

// @f4 0x142b24730
namespace ns_init_Scaleform_Render_MaskNodeState_InterfaceImpl {
extern unsigned char Scaleform_Render_MaskNodeState_Interface_vftable[];
extern void* Scaleform_Render_MaskNodeState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_MaskNodeState_InterfaceImpl();

void init_Scaleform_Render_MaskNodeState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_MaskNodeState_InterfaceImpl, 4);
    Scaleform_Render_MaskNodeState_InterfaceImpl = Scaleform_Render_MaskNodeState_Interface_vftable;
    atexit_atonexit(atexit_Scaleform_Render_MaskNodeState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_MaskNodeState_InterfaceImpl

// @f4 0x142b24770
namespace ns_init_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_OrigNodeBoundsState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl();

void init_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_OrigNodeBoundsState_InterfaceImpl, 0xa);
    Scaleform_Render_OrigNodeBoundsState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl

// @f4 0x142b247b0
namespace ns_init_Scaleform_Render_OrigScale9ParentState_InterfaceImpl {
extern unsigned char Scaleform_Render_OrigScale9ParentState_Interface_vftable[];
extern void* Scaleform_Render_OrigScale9ParentState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl();

void init_Scaleform_Render_OrigScale9ParentState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_OrigScale9ParentState_InterfaceImpl, 8);
    Scaleform_Render_OrigScale9ParentState_InterfaceImpl = Scaleform_Render_OrigScale9ParentState_Interface_vftable;
    atexit_atonexit(atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_OrigScale9ParentState_InterfaceImpl

// @f4 0x142b247f0
namespace ns_init_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl();

void init_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl, 6);
    Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl

// @f4 0x142b24830
namespace ns_init_Scaleform_Render_Scale9State_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_Scale9State_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_Scale9State_InterfaceImpl();

void init_Scaleform_Render_Scale9State_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_Scale9State_InterfaceImpl, 2);
    Scaleform_Render_Scale9State_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_Scale9State_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_Scale9State_InterfaceImpl

// @f4 0x142b24870
namespace ns_init_Scaleform_Render_UserDataState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_UserDataState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_UserDataState_InterfaceImpl();

void init_Scaleform_Render_UserDataState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_UserDataState_InterfaceImpl, 7);
    Scaleform_Render_UserDataState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_UserDataState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_UserDataState_InterfaceImpl

// @f4 0x142b248b0
namespace ns_init_Scaleform_Render_ViewMatrix3DState_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_RefCountImpl_vftable[];
extern void* Scaleform_Render_ViewMatrix3DState_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl();

void init_Scaleform_Render_ViewMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_ViewMatrix3DState_InterfaceImpl, 5);
    Scaleform_Render_ViewMatrix3DState_InterfaceImpl = Scaleform_Render_StateData_Interface_RefCountImpl_vftable;
    atexit_atonexit(atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_ViewMatrix3DState_InterfaceImpl

// @f4 0x142b248f0
namespace ns_init_Scaleform_Render_StateNone_InterfaceImpl {
extern unsigned char Scaleform_Render_StateData_Interface_Value_vftable[];
extern void* Scaleform_Render_StateNone_InterfaceImpl;
void Scaleform_Render_StateData_Interface_ctor(void*, int);
void atexit_atonexit(void (*)());
void atexit_Scaleform_Render_StateNone_InterfaceImpl();

void init_Scaleform_Render_StateNone_InterfaceImpl()
{
    Scaleform_Render_StateData_Interface_ctor(&Scaleform_Render_StateNone_InterfaceImpl, 0);
    Scaleform_Render_StateNone_InterfaceImpl = Scaleform_Render_StateData_Interface_Value_vftable;
    atexit_atonexit(atexit_Scaleform_Render_StateNone_InterfaceImpl);
}
}   // namespace ns_init_Scaleform_Render_StateNone_InterfaceImpl

// @f4 0x142c01850
namespace ns_atexit_Scaleform_Render_BlendState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_BlendState_InterfaceImpl;

void atexit_Scaleform_Render_BlendState_InterfaceImpl()
{
    Scaleform_Render_BlendState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_BlendState_InterfaceImpl

// @f4 0x142c01860
namespace ns_atexit_Scaleform_Render_FilterState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_FilterState_InterfaceImpl;

void atexit_Scaleform_Render_FilterState_InterfaceImpl()
{
    Scaleform_Render_FilterState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_FilterState_InterfaceImpl

// @f4 0x142c01870
namespace ns_atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl;

void atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl()
{
    Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_Internal_MaskOwnerState_InterfaceImpl

// @f4 0x142c01880
namespace ns_atexit_Scaleform_Render_MaskNodeState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_MaskNodeState_InterfaceImpl;

void atexit_Scaleform_Render_MaskNodeState_InterfaceImpl()
{
    Scaleform_Render_MaskNodeState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_MaskNodeState_InterfaceImpl

// @f4 0x142c01890
namespace ns_atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_OrigNodeBoundsState_InterfaceImpl;

void atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl()
{
    Scaleform_Render_OrigNodeBoundsState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_OrigNodeBoundsState_InterfaceImpl

// @f4 0x142c018a0
namespace ns_atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_OrigScale9ParentState_InterfaceImpl;

void atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl()
{
    Scaleform_Render_OrigScale9ParentState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_OrigScale9ParentState_InterfaceImpl

// @f4 0x142c018b0
namespace ns_atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl;

void atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_ProjectionMatrix3DState_InterfaceImpl

// @f4 0x142c018c0
namespace ns_atexit_Scaleform_Render_Scale9State_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_Scale9State_InterfaceImpl;

void atexit_Scaleform_Render_Scale9State_InterfaceImpl()
{
    Scaleform_Render_Scale9State_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_Scale9State_InterfaceImpl

// @f4 0x142c018d0
namespace ns_atexit_Scaleform_Render_UserDataState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_UserDataState_InterfaceImpl;

void atexit_Scaleform_Render_UserDataState_InterfaceImpl()
{
    Scaleform_Render_UserDataState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_UserDataState_InterfaceImpl

// @f4 0x142c018e0
namespace ns_atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_ViewMatrix3DState_InterfaceImpl;

void atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl()
{
    Scaleform_Render_ViewMatrix3DState_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_ViewMatrix3DState_InterfaceImpl

// @f4 0x142c018f0
namespace ns_atexit_Scaleform_Render_StateNone_InterfaceImpl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char Scaleform_Render_StateData_Interface_vftable;
extern void* Scaleform_Render_StateNone_InterfaceImpl;

void atexit_Scaleform_Render_StateNone_InterfaceImpl()
{
    Scaleform_Render_StateNone_InterfaceImpl = &Scaleform_Render_StateData_Interface_vftable;
}
}   // namespace ns_atexit_Scaleform_Render_StateNone_InterfaceImpl
