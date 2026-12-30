// Functions of gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x141c32400
namespace ns_NiBlendPoint3Interpolator_CopyMembers {
struct NiBlendPoint3Interpolator;
struct Arg1;

struct NiBlendPoint3Interpolator
{
	char pad00[0x48];
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned char m_bValidValue;
    void CopyMembers(Arg1* apArg1);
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

void NiBlendPoint3Interpolator::CopyMembers(Arg1* apArg1)
{
	NiBlendInterpolator_CopyMembers();
	apArg1->u48 = u48;
	apArg1->u4c = u4c;
	apArg1->u50 = u50;
	unsigned char u542 = m_bValidValue;
	apArg1->u54 = (unsigned char)u542;
}
}   // namespace ns_NiBlendPoint3Interpolator_CopyMembers

// @f4 0x141c324b0
void NiBlendInterpolator_LinkObject();

void NiBlendPoint3Interpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c324c0
void NiBlendInterpolator_RegisterStreamables();

void NiBlendPoint3Interpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c324d0
extern "C" {
    void NiBlendInterpolator_SaveBinary(void* param1, void* param2);
    void NiPoint3_SaveBinary(void* param1, void* param2);
}

void NiBlendPoint3Interpolator_SaveBinary(void* self, void* kStream) {
    void* rbx = self;
    void* rdi = kStream;

    NiBlendInterpolator_SaveBinary(rbx, rdi);

    void* arg_rcx = (uint8_t*)rbx + 0x48;
    void* arg_rdx = rdi;

    NiPoint3_SaveBinary(arg_rcx, arg_rdx);
}

// @f4 0x141c32640
namespace ns_NiBlendPoint3Interpolator_ctor_bool {
class NiBlendInterpolator_ctor_bool_
{
public:
    NiBlendInterpolator_ctor_bool_() throw();
    virtual ~NiBlendInterpolator_ctor_bool_() throw();

    char pad08[0x48 - 8];
};

struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;  // NiPoint3::INVALID_POINT

class NiBlendPoint3Interpolator : public NiBlendInterpolator_ctor_bool_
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
}   // namespace ns_NiBlendPoint3Interpolator_ctor_bool

// @f4 0x141c326a0
namespace ns_NiBlendPoint3Interpolator_Update_NiPoint3 {
class NiObjectNET;
struct NiPoint3;

// src: RTTI (.?AVNiBlendPoint3Interpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendPoint3Interpolator {
    void* vtable;
    void* unk08;
    float m_fLastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t m_ucInterpCount;     // 1A
};

bool NiBlendPoint3Interpolator_StoreSingleValue(NiBlendPoint3Interpolator* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendPoint3Interpolator* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendPoint3Interpolator_BlendValues(NiBlendPoint3Interpolator* interpolator, float time, NiObjectNET* target, NiPoint3& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 42, overridden by NiBlendPoint3Interpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendPoint3Interpolator* interpolator, float time, NiObjectNET* target, NiPoint3& value)
{
    bool result = false;
    if (interpolator->m_ucInterpCount == 1) {
        result = NiBlendPoint3Interpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->m_ucInterpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendPoint3Interpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->m_fLastTime = time;
    return result;
}
}   // namespace ns_NiBlendPoint3Interpolator_Update_NiPoint3

// @f4 0x141c32720
class NiBlendPoint3Interpolator;

bool NiBlendPoint3Interpolator_IsPoint3ValueSupported(const NiBlendPoint3Interpolator*)
{
    return true;
}

// @f4 0x141c32730
namespace ns_NiBlendPoint3Interpolator_ctor {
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
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x;
    float y;
    float z;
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
}   // namespace ns_NiBlendPoint3Interpolator_ctor

// @f4 0x141c32790
namespace ns_NiBlendPoint3Interpolator_InterpolatorIsCorrectType {
// NiBlendPoint3Interpolator_InterpolatorIsCorrectType: calls virtual function 49 of the given object (this object is not used).
// src: reasoned (name unknown)
class NiInterpolator {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();  // 188
};

struct NiBlendPoint3Interpolator {
    uint64_t unk00;  // 00

    void NiBlendPoint3Interpolator_InterpolatorIsCorrectType(NiInterpolator* a_object);
};

void NiBlendPoint3Interpolator::NiBlendPoint3Interpolator_InterpolatorIsCorrectType(NiInterpolator* a_object)
{
    a_object->IsPoint3ValueSupported();
}
}   // namespace ns_NiBlendPoint3Interpolator_InterpolatorIsCorrectType

// @f4 0x141c32a80
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendPoint3Interpolator_CreateObject();

void CreateNS_NiBlendPoint3Interpolator_Create(void)
{
    NiBlendPoint3Interpolator_CreateObject();
    return;
}

// @f4 0x141c32aa0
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
void NiInterpolator_Update();

void NiBlendPoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c32b20
void NiInterpolator_Update_NiColorA();

void NiBlendPoint3Interpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c32b30
void NiInterpolator_Update_NiQuatTransform();

void NiBlendPoint3Interpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c32b40
void NiInterpolator_Update_NiQuaternion();

void NiBlendPoint3Interpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c32b50
void NiInterpolator_Update_bool();

void NiBlendPoint3Interpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af14e0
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
