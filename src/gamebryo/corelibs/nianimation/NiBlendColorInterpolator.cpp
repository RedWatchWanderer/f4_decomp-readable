// Functions of gamebryo/corelibs/nianimation/NiBlendColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include <new>

// @f4 0x141c31ab0
namespace ns_NiBlendColorInterpolator_CopyMembers {
class NiCloningProcess;

// src: reasoned - Gamebryo-style CopyMembers: base members first, then this class's five fields.
class ClonedObject
{
public:
	void NiBlendInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning);  // base CopyMembers
	void NiBlendColorInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning);

	uint8_t  unk00[0x48];
	float    value48;  // 48
	float    value4C;  // 4C
	float    value50;  // 50
	float    value54;  // 54
	bool     flag58;   // 58
};

void ClonedObject::NiBlendColorInterpolator_CopyMembers(ClonedObject* a_dest, NiCloningProcess& a_cloning)
{
	NiBlendInterpolator_CopyMembers(a_dest, a_cloning);
	a_dest->value48 = value48;
	a_dest->value4C = value4C;
	a_dest->value50 = value50;
	a_dest->value54 = value54;
	a_dest->flag58 = flag58;
}
}   // namespace ns_NiBlendColorInterpolator_CopyMembers

// @f4 0x141c31b80
namespace ns_NiBlendColorInterpolator_LinkObject {
// src: PC_PDB_2019 0x141c31b80
class NiStream;

class NiBlendInterpolator
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    virtual bool RegisterStreamables(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c31b80
extern "C" bool NiBlendInterpolator_LinkObject(NiBlendInterpolator* interpolator, NiStream& kStream);

// src: PC_PDB_2019 0x141c31b80
bool NiBlendColorInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator_LinkObject(this, kStream);
}
}   // namespace ns_NiBlendColorInterpolator_LinkObject

// @f4 0x141c31b90
namespace ns_NiBlendColorInterpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendColorInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBlendColorInterpolator_RegisterStreamables

// @f4 0x141c31ba0
namespace ns_NiBlendColorInterpolator_SaveBinary {
// Writes a blend color interpolator: its base class's data, then its color value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_SaveBinary_NiStream(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator
{
public:
    void NiBlendInterpolator_SaveBinary(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown000[0x48];
};

// src: RTTI (NiBlendColorInterpolator); the value field as the NIF format names it (NifTools nif.xml).
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    void NiBlendColorInterpolator_SaveBinary(NiStream& stream);

    NiColorA value;
};

void NiBlendColorInterpolator::NiBlendColorInterpolator_SaveBinary(NiStream& stream)
{
    NiBlendInterpolator::NiBlendInterpolator_SaveBinary(stream);
    value.NiColorA_SaveBinary_NiStream(stream);
}
}   // namespace ns_NiBlendColorInterpolator_SaveBinary

// @f4 0x141c31d30
namespace ns_NiBlendColorInterpolator_ctor_bool_float_u_char {
extern "C" void NiBlendInterpolator_ctor_bool_float_u_char(void* self);
extern "C" void* NiBlendColorInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_COLORA;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_g;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_b;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_a;

struct NiBlendColorInterpolator_141c31d30 {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
};

extern "C" NiBlendColorInterpolator_141c31d30* NiBlendColorInterpolator_ctor_bool_float_u_char(NiBlendColorInterpolator_141c31d30* self)
{
    NiBlendInterpolator_ctor_bool_float_u_char(self);
    self->vtable = &NiBlendColorInterpolator_vftable;
    self->unk48 = NiInterpolator_INVALID_COLORA;
    self->unk4c = NiInterpolator_INVALID_COLORA_g;
    self->unk50 = NiInterpolator_INVALID_COLORA_b;
    self->unk54 = NiInterpolator_INVALID_COLORA_a;
    self->unk58 = 0;
    return self;
}
}   // namespace ns_NiBlendColorInterpolator_ctor_bool_float_u_char

// @f4 0x141c31d80
namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiColorA {
class NiObjectNET;
struct NiColorA;

// src: RTTI (.?AVNiBlendColorInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendColorInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendColorInterpolator_StoreSingleValue(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendColorInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendColorInterpolator_BlendValues(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 41, overridden by NiBlendColorInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendColorInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiColorA& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendColorInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendColorInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c31e00
namespace ns_NiBlendColorInterpolator_IsColorAValueSupported {
class NiBlendColorInterpolator;

bool NiBlendColorInterpolator_IsColorAValueSupported(const NiBlendColorInterpolator*)
{
    return true;
}
}   // namespace ns_NiBlendColorInterpolator_IsColorAValueSupported

// @f4 0x141c31e10
namespace ns_NiBlendColorInterpolator_ctor_void {
extern "C" void NiBlendInterpolator_ctor_void(void* self);
extern "C" void* NiBlendColorInterpolator_vftable;
extern "C" uint32_t NiInterpolator_INVALID_COLORA;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_g;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_b;
extern "C" uint32_t NiInterpolator_INVALID_COLORA_a;

struct NiBlendColorInterpolator_141c31d30 {
    void* vtable;
    uint8_t unk08[0x40];
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
};

extern "C" NiBlendColorInterpolator_141c31d30* NiBlendColorInterpolator_ctor_void(NiBlendColorInterpolator_141c31d30* self)
{
    NiBlendInterpolator_ctor_void(self);
    self->vtable = &NiBlendColorInterpolator_vftable;
    self->unk48 = NiInterpolator_INVALID_COLORA;
    self->unk4c = NiInterpolator_INVALID_COLORA_g;
    self->unk50 = NiInterpolator_INVALID_COLORA_b;
    self->unk54 = NiInterpolator_INVALID_COLORA_a;
    self->unk58 = 0;
    return self;
}
}   // namespace ns_NiBlendColorInterpolator_ctor_void

// @f4 0x141c31e60
namespace ns_NiBlendColorInterpolator_InterpolatorIsCorrectType {
// NiBlendColorInterpolator_InterpolatorIsCorrectType: calls virtual function 50 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c31e60 {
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
    virtual void Unk32();  // 190
};

struct Object_141c31e60 {
    uint64_t unk00;  // 00

    void NiBlendColorInterpolator_InterpolatorIsCorrectType(Inner_141c31e60* a_object);
};

void Object_141c31e60::NiBlendColorInterpolator_InterpolatorIsCorrectType(Inner_141c31e60* a_object)
{
    a_object->Unk32();
}
}   // namespace ns_NiBlendColorInterpolator_InterpolatorIsCorrectType

// @f4 0x141c32190
namespace ns_CreateNS_NiBlendColorInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendColorInterpolator_CreateObject();

void CreateNS_NiBlendColorInterpolator_Create(void)
{
    NiBlendColorInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBlendColorInterpolator_Create

// @f4 0x141c32230
namespace ns_NiBlendColorInterpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendColorInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiBlendColorInterpolator_scalar_deleting_dtor

// @f4 0x141c32290
namespace ns_NiBlendColorInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendColorInterpolator_ms_RTTI;

class NiBlendColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendColorInterpolator::GetRTTI() const
{
    return &NiBlendColorInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendColorInterpolator_GetRTTI

// @f4 0x141c322a0
namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBlendColorInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c322b0
namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void NiBlendColorInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c322c0
namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBlendColorInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c322d0
namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBlendColorInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c322e0
namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBlendColorInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBlendColorInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af14c0
namespace ns_init_NiBlendColorInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendColorInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendColorInterpolator type by name.  src: STRING "NiBlendColorInterpolator"
void init_NiBlendColorInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendColorInterpolator_ms_RTTI, "NiBlendColorInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBlendColorInterpolator_ms_RTTI
