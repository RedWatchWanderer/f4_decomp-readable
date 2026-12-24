// Functions of gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141c32b60
namespace ns_NiBlendQuaternionInterpolator_CreateClone {
struct ColorA {
    float r, g, b, a;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiBlendQuaternionInterpolator_vftable[];
extern ColorA NiInterpolator_INVALID_QUATERNION;
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiBlendInterpolator_ctor_void(void* mem);
void NiBlendInterpolator_CopyMembers(void* self, void* dst, void* arg);
}

struct TlsGuard {
    uint32_t prev;
    TlsGuard(uint32_t v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
    ~TlsGuard() { etMemContextS_2 = prev; }
};

struct Obj {
    void* vtbl;
    uint8_t pad08[0x40];
    ColorA color;
    Obj() {
        NiBlendInterpolator_ctor_void(this);
        vtbl = NiBlendQuaternionInterpolator_vftable;
        color = NiInterpolator_INVALID_QUATERNION;
    }
};

// Clones the NiObject instance under TLS category 0x74 and copies its color field.
// src: PC_PDB_2019 0x141c32b60
Obj* CreateClone(Obj* self, void* arg) {
    TlsGuard guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false);
    Obj* obj = mem ? new (mem) Obj() : 0;
    NiBlendInterpolator_CopyMembers(self, obj, arg);
    obj->color = self->color;
    return obj;
}
}   // namespace ns_NiBlendQuaternionInterpolator_CreateClone

// @f4 0x141c32c70
namespace ns_NiBlendQuaternionInterpolator_CopyMembers {
struct CopyableState {
    unsigned char baseState[0x48];
    float first;
    float second;
    float third;
    float fourth;
};

extern "C" void NiBlendInterpolator_CopyMembers(const CopyableState*, CopyableState*);

void NiBlendQuaternionInterpolator_CopyMembers(const CopyableState* source, CopyableState* destination)
{
    NiBlendInterpolator_CopyMembers(source, destination);
    destination->first = source->first;
    destination->second = source->second;
    destination->third = source->third;
    destination->fourth = source->fourth;
}
}   // namespace ns_NiBlendQuaternionInterpolator_CopyMembers

// @f4 0x141c32cb0
namespace ns_NiBlendQuaternionInterpolator_LoadBinary {
struct Stream;

struct Member
{
    void NiQuaternion_LoadBinary(Stream* stream) throw();
};

class NiBlendQuaternionInterpolator
{
public:
    void LoadBinary(Stream* stream) throw();
    void NiBlendInterpolator_LoadBinary(Stream* stream) throw();

    char pad[0x48];
    Member member;    // 0x48
};

void NiBlendQuaternionInterpolator::LoadBinary(Stream* stream) throw()
{
    NiBlendInterpolator_LoadBinary(stream);
    member.NiQuaternion_LoadBinary(stream);
}
}   // namespace ns_NiBlendQuaternionInterpolator_LoadBinary

// @f4 0x141c32cf0
namespace ns_NiBlendQuaternionInterpolator_LinkObject {
void NiBlendInterpolator_LinkObject();

void NiBlendQuaternionInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_LinkObject

// @f4 0x141c32d00
namespace ns_NiBlendQuaternionInterpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendQuaternionInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_RegisterStreamables

// @f4 0x141c32d10
namespace ns_NiBlendQuaternionInterpolator_SaveBinary {
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiQuaternion_SaveBinary(void* param1, void* param2);
}

void NiBlendQuaternionInterpolator_SaveBinary(void* param_rcx, void* param_rdx) {
    void* rbx = param_rcx;
    void* rdi = param_rdx;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiQuaternion_SaveBinary(arg_rcx, arg_rdx);
}
}   // namespace ns_NiBlendQuaternionInterpolator_SaveBinary

// @f4 0x141c32e90
namespace ns_NiBlendQuaternionInterpolator_ctor_bool_float_u_char {
extern "C" void NiBlendInterpolator_ctor_bool_float_u_char(void* self);
extern "C" void* NiBlendQuaternionInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fX;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fY;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fZ;

struct NiBlendQuaternionInterpolator {
    void* vtable;
    uint64_t unk08[8];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" NiBlendQuaternionInterpolator* NiBlendQuaternionInterpolator_ctor_bool_float_u_char(NiBlendQuaternionInterpolator* self)
{
    NiBlendInterpolator_ctor_bool_float_u_char(self);
    self->vtable = &NiBlendQuaternionInterpolator_vftable;
    self->unk48 = NiInterpolator_INVALID_QUATERNION;
    self->unk4c = NiInterpolator_INVALID_QUATERNION_m_fX;
    self->unk50 = NiInterpolator_INVALID_QUATERNION_m_fY;
    self->unk54 = NiInterpolator_INVALID_QUATERNION_m_fZ;
    return self;
}
}   // namespace ns_NiBlendQuaternionInterpolator_ctor_bool_float_u_char

// @f4 0x141c32ee0
namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiQuaternion {
class NiObjectNET;
struct NiQuaternion;

// src: RTTI (.?AVNiBlendQuaternionInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendQuaternionInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendQuaternionInterpolator_StoreSingleValue(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendQuaternionInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendQuaternionInterpolator_BlendValues(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 43, overridden by NiBlendQuaternionInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendQuaternionInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuaternion& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendQuaternionInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendQuaternionInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c32f60
namespace ns_NiBlendQuaternionInterpolator_IsQuaternionValueSupported {
class NiBlendQuaternionInterpolator;

bool NiBlendQuaternionInterpolator_IsQuaternionValueSupported(const NiBlendQuaternionInterpolator*)
{
    return true;
}
}   // namespace ns_NiBlendQuaternionInterpolator_IsQuaternionValueSupported

// @f4 0x141c32f70
namespace ns_NiBlendQuaternionInterpolator_ctor_void {
extern "C" void NiBlendInterpolator_ctor_void(void* self);
extern "C" void* NiBlendQuaternionInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fX;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fY;
extern "C" uint32_t NiInterpolator_INVALID_QUATERNION_m_fZ;

struct NiBlendQuaternionInterpolator {
    void* vtable;
    uint64_t unk08[8];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
};

extern "C" NiBlendQuaternionInterpolator* NiBlendQuaternionInterpolator_ctor_void(NiBlendQuaternionInterpolator* self)
{
    NiBlendInterpolator_ctor_void(self);
    self->vtable = &NiBlendQuaternionInterpolator_vftable;
    self->unk48 = NiInterpolator_INVALID_QUATERNION;
    self->unk4c = NiInterpolator_INVALID_QUATERNION_m_fX;
    self->unk50 = NiInterpolator_INVALID_QUATERNION_m_fY;
    self->unk54 = NiInterpolator_INVALID_QUATERNION_m_fZ;
    return self;
}
}   // namespace ns_NiBlendQuaternionInterpolator_ctor_void

// @f4 0x141c32fc0
namespace ns_NiBlendQuaternionInterpolator_InterpolatorIsCorrectType {
// NiBlendQuaternionInterpolator_InterpolatorIsCorrectType: calls virtual function 48 of the given object (this object is not used).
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
    virtual void Unk30();  // 180
};

struct Object {
    uint64_t unk00;  // 00

    void NiBlendQuaternionInterpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBlendQuaternionInterpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk30();
}
}   // namespace ns_NiBlendQuaternionInterpolator_InterpolatorIsCorrectType

// @f4 0x141c33420
namespace ns_CreateNS_NiBlendQuaternionInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendQuaternionInterpolator_CreateObject();

void CreateNS_NiBlendQuaternionInterpolator_Create(void)
{
    NiBlendQuaternionInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBlendQuaternionInterpolator_Create

// @f4 0x141c33440
namespace ns_NiBlendQuaternionInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendQuaternionInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiBlendQuaternionInterpolator_scalar_deleting_dtor

// @f4 0x141c334a0
namespace ns_NiBlendQuaternionInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendQuaternionInterpolator_ms_RTTI;

class NiBlendQuaternionInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendQuaternionInterpolator::GetRTTI() const
{
    return &NiBlendQuaternionInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendQuaternionInterpolator_GetRTTI

// @f4 0x141c334b0
namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBlendQuaternionInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c334c0
namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c334d0
namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c334e0
namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c334f0
namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBlendQuaternionInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBlendQuaternionInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1500
namespace ns_init_NiBlendQuaternionInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendQuaternionInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendQuaternionInterpolator type by name.  src: STRING "NiBlendQuaternionInterpolator"
void init_NiBlendQuaternionInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendQuaternionInterpolator_ms_RTTI, "NiBlendQuaternionInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBlendQuaternionInterpolator_ms_RTTI
