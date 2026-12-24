// Functions of gamebryo/corelibs/nianimation/NiBlendTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141c24620
namespace ns_NiBlendTransformInterpolator_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiBlendTransformInterpolator_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor_void(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c24620_Tls {
    uint32_t prev;
    _141c24620_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_141c24620_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _141c24620_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _141c24620_Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _141c24620_Obj* obj = (_141c24620_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (obj) {
        NiBlendInterpolator_ctor_void(obj);
        obj->vtbl = NiBlendTransformInterpolator_vftable;
    } else {
        obj = 0;
    }
    NiBlendInterpolator_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_NiBlendTransformInterpolator_CreateClone

// @f4 0x141c24700
namespace ns_NiBlendTransformInterpolator_LoadBinary {
void NiBlendInterpolator_LoadBinary();

void NiBlendTransformInterpolator_LoadBinary(void)
{
    NiBlendInterpolator_LoadBinary();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_LoadBinary

// @f4 0x141c24710
namespace ns_NiBlendTransformInterpolator_LinkObject {
void NiBlendInterpolator_LinkObject();

void NiBlendTransformInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_LinkObject

// @f4 0x141c24720
namespace ns_NiBlendTransformInterpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendTransformInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_RegisterStreamables

// @f4 0x141c24730
namespace ns_NiBlendTransformInterpolator_SaveBinary {
void NiBlendInterpolator_SaveBinary();

void NiBlendTransformInterpolator_SaveBinary(void)
{
    NiBlendInterpolator_SaveBinary();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_SaveBinary

// @f4 0x141c24740
namespace ns_NiBlendTransformInterpolator_IsEqual {
unsigned char NiBlendInterpolator_IsEqual();

bool NiBlendTransformInterpolator_IsEqual()
{
    unsigned char result = NiBlendInterpolator_IsEqual();
    return result != 0;
}
}   // namespace ns_NiBlendTransformInterpolator_IsEqual

// @f4 0x141c24760
namespace ns_NiBlendTransformInterpolator_CreateObject {
class NiBlendInterpolator
{
public:
    virtual void vm00();
};

class NiBlendTransformInterpolator
{
public:
    virtual void vm00();
};

// Per-thread heap guard: .tls + 0x9c0 (template VA 0x146a8c9c0).
extern __declspec(thread) int etMemContextS_2[1];

extern unsigned char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, unsigned int* state);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int align, unsigned int flags);
void NiBlendInterpolator_ctor_void(void* self);

// The saved guard value kept in a holder object.
struct Holder
{
    int saved;
};

NiBlendTransformInterpolator* NiBlendTransformInterpolator_CreateObject()
{
    Holder holder;
    holder.saved = etMemContextS_2[0];
    etMemContextS_2[0] = 0x74;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x48, 0, 0);
    if (mem != 0)
    {
        NiBlendInterpolator_ctor_void(mem);
        ((NiBlendTransformInterpolator*)mem)
            ->NiBlendTransformInterpolator::NiBlendTransformInterpolator();
        etMemContextS_2[0] = holder.saved;
        return (NiBlendTransformInterpolator*)mem;
    }
    etMemContextS_2[0] = holder.saved;
    return 0;
}
}   // namespace ns_NiBlendTransformInterpolator_CreateObject

// @f4 0x141c24810
namespace ns_NiBlendTransformInterpolator_ctor_bool_float_u_char {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiBlendInterpolator_ctor_bool_float_u_char(ConstructedObject* object);

extern const char NiBlendTransformInterpolator_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* NiBlendTransformInterpolator_ctor_bool_float_u_char(ConstructedObject* object)
{
    NiBlendInterpolator_ctor_bool_float_u_char(object);
    object->vtable = &NiBlendTransformInterpolator_vftable;
    return object;
}
}   // namespace ns_NiBlendTransformInterpolator_ctor_bool_float_u_char

// @f4 0x141c24840
namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVNiBlendTransformInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendTransformInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendTransformInterpolator_StoreSingleValue(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendTransformInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendTransformInterpolator_BlendValues(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by NiBlendTransformInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendTransformInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendTransformInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendTransformInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c248c0
namespace ns_NiBlendTransformInterpolator_IsTransformValueSupported {
class NiBlendTransformInterpolator;

bool NiBlendTransformInterpolator_IsTransformValueSupported(const NiBlendTransformInterpolator*)
{
    return true;
}
}   // namespace ns_NiBlendTransformInterpolator_IsTransformValueSupported

// @f4 0x141c248d0
namespace ns_NiBlendTransformInterpolator_CreateCloneInPlace {
void NiBlendInterpolator_CopyMembers();

void NiBlendTransformInterpolator_CreateCloneInPlace(void)
{
    NiBlendInterpolator_CopyMembers();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_CreateCloneInPlace

// @f4 0x141c248e0
namespace ns_NiBlendTransformInterpolator_ctor_void {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiBlendTransformInterpolator_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiBlendTransformInterpolator_ctor_void();
};
// Base class constructor.
void NiBlendInterpolator_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiBlendTransformInterpolator_ctor_void()
{
    NiBlendInterpolator_ctor_void(this);
    vftable = NiBlendTransformInterpolator_vftable;
    return this;
}
}   // namespace ns_NiBlendTransformInterpolator_ctor_void

// @f4 0x141c24910
namespace ns_NiBlendTransformInterpolator_InterpolatorIsCorrectType {
// NiBlendTransformInterpolator_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object {
    uint64_t unk00;  // 00

    void NiBlendTransformInterpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBlendTransformInterpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk33();
}
}   // namespace ns_NiBlendTransformInterpolator_InterpolatorIsCorrectType

// @f4 0x141c24f60
namespace ns_CreateNS_NiBlendTransformInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendTransformInterpolator_CreateObject();

void CreateNS_NiBlendTransformInterpolator_Create(void)
{
    NiBlendTransformInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBlendTransformInterpolator_Create

// @f4 0x141c24f70
namespace ns_NiBlendTransformInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendTransformInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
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
}   // namespace ns_NiBlendTransformInterpolator_scalar_deleting_dtor

// @f4 0x141c25000
namespace ns_NiBlendTransformInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendTransformInterpolator_ms_RTTI;

class NiBlendTransformInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendTransformInterpolator::GetRTTI() const
{
    return &NiBlendTransformInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendTransformInterpolator_GetRTTI

// @f4 0x141c25060
namespace ns_NiQuaternion_SetValues {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

void NiQuaternion_SetValues(Vector4* object, float x, float y, float z, float w)
{
    object->x = x;
    object->y = y;
    object->w = w;
    object->z = z;
}
}   // namespace ns_NiQuaternion_SetValues

// @f4 0x141c25080
namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_float {
// src: PC_PDB_2019 0x141c25080
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& kValue);
};

class NiBlendInterpolator : public NiInterpolator
{
};

class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
};

// src: PC_PDB_2019 0x141c25080
bool NiBlendTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    return NiInterpolator::Update(fTime, pkInterpTarget, kValue.x);
}
}   // namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c25090
namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBlendTransformInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c250a0
namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBlendTransformInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c250b0
namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBlendTransformInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c250c0
namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBlendTransformInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBlendTransformInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af0ba0
namespace ns_init_NiBlendTransformInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendTransformInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendTransformInterpolator type by name.  src: STRING "NiBlendTransformInterpolator"
void init_NiBlendTransformInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendTransformInterpolator_ms_RTTI, "NiBlendTransformInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBlendTransformInterpolator_ms_RTTI
