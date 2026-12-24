// Functions of gamebryo/corelibs/niparticle/NiPSysInitialRotAngleCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141c73f40
namespace ns_NiPSysInitialRotAngleCtlr_CreateClone {
extern __declspec(thread) uint32_t etMemContextS_2; // per-thread memory context id
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const NiPSysInitialRotAngleCtlr_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class NiCloningProcess;
class NiPSysInitialRotAngleCtlr;
extern void NiPSysModifierFloatCtlr_ctor_void(NiPSysInitialRotAngleCtlr* controller) throw();
extern void NiPSysModifierFloatCtlr_CopyMembers(NiPSysInitialRotAngleCtlr* source, NiPSysInitialRotAngleCtlr* clone, NiCloningProcess& cloning) throw();

// src: RTTI NiPSysInitialRotAngleCtlr
class NiPSysInitialRotAngleCtlr {
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
    }
    NiPSysInitialRotAngleCtlr()
    {
        NiPSysModifierFloatCtlr_ctor_void(this);
        vtable = NiPSysInitialRotAngleCtlr_vftable;
    }
    NiPSysInitialRotAngleCtlr* CreateClone(NiCloningProcess& cloning);

    const void* const* vtable;
    char baseData[0x58];
};

// src: RTTI NiPSysInitialRotAngleCtlr, virtual slot 26 (NiObject::CreateClone)
NiPSysInitialRotAngleCtlr* NiPSysInitialRotAngleCtlr::CreateClone(NiCloningProcess& cloning)
{
    ScopedMemoryContext context(0x3e);
    NiPSysInitialRotAngleCtlr* clone = new NiPSysInitialRotAngleCtlr;
    NiPSysModifierFloatCtlr_CopyMembers(this, clone, cloning);
    return clone;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_CreateClone

// @f4 0x141c74020
namespace ns_NiPSysInitialRotAngleCtlr_LoadBinary {
void NiPSysModifierFloatCtlr_LoadBinary();

void NiPSysInitialRotAngleCtlr_LoadBinary(void)
{
    NiPSysModifierFloatCtlr_LoadBinary();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_LoadBinary

// @f4 0x141c74030
namespace ns_NiPSysInitialRotAngleCtlr_LinkObject {
void NiPSysModifierFloatCtlr_LinkObject();

void NiPSysInitialRotAngleCtlr_LinkObject(void)
{
    NiPSysModifierFloatCtlr_LinkObject();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_LinkObject

// @f4 0x141c74040
namespace ns_NiPSysInitialRotAngleCtlr_RegisterStreamables {
void NiPSysModifierFloatCtlr_RegisterStreamables();

void NiPSysInitialRotAngleCtlr_RegisterStreamables(void)
{
    NiPSysModifierFloatCtlr_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_RegisterStreamables

// @f4 0x141c74050
namespace ns_NiPSysInitialRotAngleCtlr_SaveBinary {
void NiPSysModifierFloatCtlr_SaveBinary();

void NiPSysInitialRotAngleCtlr_SaveBinary(void)
{
    NiPSysModifierFloatCtlr_SaveBinary();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_SaveBinary

// @f4 0x141c74060
namespace ns_NiPSysInitialRotAngleCtlr_IsEqual {
void NiPSysModifierFloatCtlr_IsEqual();

void NiPSysInitialRotAngleCtlr_IsEqual(void)
{
    NiPSysModifierFloatCtlr_IsEqual();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_IsEqual

// @f4 0x141c74120
namespace ns_NiPSysInitialRotAngleCtlr_ctor_char {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysInitialRotAngleCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_char(DispatchObject* self);

DispatchObject* NiPSysInitialRotAngleCtlr_ctor_char(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_char(self);
    self->dispatch = NiPSysInitialRotAngleCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_ctor_char

// @f4 0x141c74150
namespace ns_NiPSysInitialRotAngleCtlr_ctor_void {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysInitialRotAngleCtlr_vftable[];
void NiPSysModifierFloatCtlr_ctor_void(DispatchObject* self);

DispatchObject* NiPSysInitialRotAngleCtlr_ctor_void(DispatchObject* self)
{
    NiPSysModifierFloatCtlr_ctor_void(self);
    self->dispatch = NiPSysInitialRotAngleCtlr_vftable;
    return self;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_ctor_void

// @f4 0x141c74180
namespace ns_NiPSysInitialRotAngleCtlr_InterpTargetIsCorrectType {
extern "C" extern const void* NiPSysRotationModifier_ms_RTTI[];

struct RTTI {
    uint64_t unk00;
    RTTI* base;
};

struct Item {
    virtual ~Item();
    virtual void fn08();
    virtual RTTI* GetRTTI();
    uint64_t unk08;
    uint64_t unk10;
};

struct Node {
    Node* next;
    uint64_t unk08;
    Item* item;
};

struct Arg2 {
    uint64_t unk00[46];
    Node* head;
};

struct Host {
    uint64_t unk00[10];
    uint64_t unk50;
};

extern "C" bool NiPSysModifierCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2);

bool NiPSysInitialRotAngleCtlr_InterpTargetIsCorrectType(Host* self, Arg2* arg2) {
    if (!NiPSysModifierCtlr_InterpTargetIsCorrectType(self, arg2)) {
        return false;
    }
    for (Node* n = arg2->head; n; ) {
        Item** pItem = &n->item;
        n = n->next;
        Item* item = *pItem;
        if (item && item->unk10 == self->unk50) {
            for (RTTI* r = item->GetRTTI(); r; r = r->base) {
                if (r == (RTTI*)NiPSysRotationModifier_ms_RTTI) {
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_InterpTargetIsCorrectType

// @f4 0x141c74220
namespace ns_NiPSysInitialRotAngleCtlr_GetTargetFloatValue {
struct Inner
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

struct Object
{
    void NiPSysInitialRotAngleCtlr_GetTargetFloatValue(uint32_t* value) const;

    uint8_t unk00[0x58];
    Inner* inner; // 0x58
};

// Copies the inner object's value out.
void Object::NiPSysInitialRotAngleCtlr_GetTargetFloatValue(uint32_t* value) const
{
    *value = inner->value;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_GetTargetFloatValue

// @f4 0x141c74230
namespace ns_NiPSysInitialRotAngleCtlr_SetTargetFloatValue {
// NiPSysInitialRotAngleCtlr_SetTargetFloatValue: sets the float at +0x38 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    float    value;  // 38
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void NiPSysInitialRotAngleCtlr_SetTargetFloatValue(float a_value);
};

void Object::NiPSysInitialRotAngleCtlr_SetTargetFloatValue(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_SetTargetFloatValue

// @f4 0x141c74240
namespace ns_CreateNS_NiPSysInitialRotAngleCtlr_Create {
void NiPSysInitialRotAngleCtlr_CreateObject();

void CreateNS_NiPSysInitialRotAngleCtlr_Create(void)
{
    NiPSysInitialRotAngleCtlr_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysInitialRotAngleCtlr_Create

// @f4 0x141c74250
namespace ns_NiPSysInitialRotAngleCtlr_dtor {
void NiPSysModifierCtlr_dtor();

void NiPSysInitialRotAngleCtlr_dtor(void)
{
    NiPSysModifierCtlr_dtor();
    return;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_dtor

// @f4 0x141c74260
namespace ns_NiPSysInitialRotAngleCtlr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifierCtlr_dtor(void*, int);

void* NiPSysInitialRotAngleCtlr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifierCtlr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_scalar_deleting_dtor

// @f4 0x141c742d0
namespace ns_NiPSysInitialRotAngleCtlr_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysInitialRotAngleCtlr_ms_RTTI;

class NiPSysInitialRotAngleCtlr {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysInitialRotAngleCtlr::GetRTTI() const
{
    return &NiPSysInitialRotAngleCtlr_ms_RTTI;
}
}   // namespace ns_NiPSysInitialRotAngleCtlr_GetRTTI

// @f4 0x141c742e0
namespace ns_NiPSysRotationModifier_SetInitialRotAngle {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
void NiPSysRotationModifier_SetInitialRotAngle(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_NiPSysRotationModifier_SetInitialRotAngle

// @f4 0x142af3860
namespace ns_init_NiPSysInitialRotAngleCtlr_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysInitialRotAngleCtlr_ms_RTTI;
extern TypeInfo NiPSysModifierFloatCtlr_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysInitialRotAngleCtlr type by name.  src: STRING "NiPSysInitialRotAngleCtlr"
void init_NiPSysInitialRotAngleCtlr_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysInitialRotAngleCtlr_ms_RTTI, "NiPSysInitialRotAngleCtlr", &NiPSysModifierFloatCtlr_ms_RTTI);
}
}   // namespace ns_init_NiPSysInitialRotAngleCtlr_ms_RTTI
