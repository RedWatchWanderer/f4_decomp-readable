// Functions of gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x141c32400
namespace ns_NiBlendPoint3Interpolator_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

struct Arg1
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char u54;
};

void NiBlendInterpolator_CopyMembers();

void NiBlendPoint3Interpolator_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiBlendInterpolator_CopyMembers();
	apArg1->u48 = apThis->u48;
	apArg1->u4c = apThis->u4c;
	apArg1->u50 = apThis->u50;
	unsigned char v0 = apThis->u54;
	apArg1->u54 = (unsigned char)v0;
}
}   // namespace ns_NiBlendPoint3Interpolator_CopyMembers

// @f4 0x141c324b0
namespace ns_NiBlendPoint3Interpolator_LinkObject {
void NiBlendInterpolator_LinkObject();

void NiBlendPoint3Interpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_LinkObject

// @f4 0x141c324c0
namespace ns_NiBlendPoint3Interpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void NiBlendPoint3Interpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_RegisterStreamables

// @f4 0x141c324d0
namespace ns_NiBlendPoint3Interpolator_SaveBinary {
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiPoint3_SaveBinary_NiStream(void* param1, void* param2);
}

void NiBlendPoint3Interpolator_SaveBinary(void* param_rcx, void* param_rdx) {
    void* rbx = param_rcx;
    void* rdi = param_rdx;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiPoint3_SaveBinary_NiStream(arg_rcx, arg_rdx);
}
}   // namespace ns_NiBlendPoint3Interpolator_SaveBinary

// @f4 0x141c32640
namespace ns_NiBlendPoint3Interpolator_ctor_bool_float_u_char {
class NiBlendInterpolator_ctor_bool_float_u_char_
{
public:
    NiBlendInterpolator_ctor_bool_float_u_char_() throw();
    virtual ~NiBlendInterpolator_ctor_bool_float_u_char_() throw();

    char pad08[0x48 - 8];
};

struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;  // NiPoint3::INVALID_POINT

class NiBlendPoint3Interpolator : public NiBlendInterpolator_ctor_bool_float_u_char_
{
public:
    NiBlendPoint3Interpolator() throw();
    virtual ~NiBlendPoint3Interpolator() throw();

    NiPoint3 m_kPoint3Value;    // 0x48
    bool m_bValidValue;         // 0x54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator() throw()
    : m_kPoint3Value(NiInterpolator_INVALID_POINT3), m_bValidValue(false)
{
}
}   // namespace ns_NiBlendPoint3Interpolator_ctor_bool_float_u_char

// @f4 0x141c326a0
namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiPoint3 {
class NiObjectNET;
struct NiPoint3;

// src: RTTI (.?AVNiBlendPoint3Interpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendPoint3InterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendPoint3Interpolator_StoreSingleValue(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendPoint3InterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendPoint3Interpolator_BlendValues(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 42, overridden by NiBlendPoint3Interpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendPoint3InterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiPoint3& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendPoint3Interpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendPoint3Interpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c32720
namespace ns_NiBlendPoint3Interpolator_IsPoint3ValueSupported {
class NiBlendPoint3Interpolator;

bool NiBlendPoint3Interpolator_IsPoint3ValueSupported(const NiBlendPoint3Interpolator*)
{
    return true;
}
}   // namespace ns_NiBlendPoint3Interpolator_IsPoint3ValueSupported

// @f4 0x141c32730
namespace ns_NiBlendPoint3Interpolator_ctor_void {
// src: PC_PDB_2019 0x141c32730 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class NiBlendInterpolator
{
protected:
    NiBlendInterpolator();
    virtual ~NiBlendInterpolator();
    uint8_t pad08[0x40];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
public:
protected:
    NiBlendPoint3Interpolator();

public:
    NiPoint3 m_kPoint3Value;   // 48 NiPoint3
    bool m_bValidValue;   // 54
};

NiBlendPoint3Interpolator::NiBlendPoint3Interpolator()
    : NiBlendInterpolator(), m_kPoint3Value(NiInterpolator_INVALID_POINT3), m_bValidValue(false)
{
}
}   // namespace ns_NiBlendPoint3Interpolator_ctor_void

// @f4 0x141c32790
namespace ns_NiBlendPoint3Interpolator_InterpolatorIsCorrectType {
// NiBlendPoint3Interpolator_InterpolatorIsCorrectType: calls virtual function 49 of the given object (this object is not used).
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
    virtual void Unk31();  // 188
};

struct Object {
    uint64_t unk00;  // 00

    void NiBlendPoint3Interpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBlendPoint3Interpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk31();
}
}   // namespace ns_NiBlendPoint3Interpolator_InterpolatorIsCorrectType

// @f4 0x141c32a80
namespace ns_CreateNS_NiBlendPoint3Interpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendPoint3Interpolator_CreateObject();

void CreateNS_NiBlendPoint3Interpolator_Create(void)
{
    NiBlendPoint3Interpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiBlendPoint3Interpolator_Create

// @f4 0x141c32aa0
namespace ns_NiBlendPoint3Interpolator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendPoint3Interpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiBlendPoint3Interpolator_scalar_deleting_dtor

// @f4 0x141c32b00
namespace ns_NiBlendPoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendPoint3Interpolator_ms_RTTI;

class NiBlendPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendPoint3Interpolator::GetRTTI() const
{
    return &NiBlendPoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiBlendPoint3Interpolator_GetRTTI

// @f4 0x141c32b10
namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiBlendPoint3Interpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_float

// @f4 0x141c32b20
namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c32b30
namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c32b40
namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c32b50
namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiBlendPoint3Interpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_float_NiObjectNET_bool

// @f4 0x142af14e0
namespace ns_init_NiBlendPoint3Interpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendPoint3Interpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendPoint3Interpolator type by name.  src: STRING "NiBlendPoint3Interpolator"
void init_NiBlendPoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendPoint3Interpolator_ms_RTTI, "NiBlendPoint3Interpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_NiBlendPoint3Interpolator_ms_RTTI
