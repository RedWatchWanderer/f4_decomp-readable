// Functions of gamebryo/corelibs/nimain/NiDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141bc2c00
namespace ns_NiDirectionalLight_CopyMembers {
extern "C" void NiLight_CopyMembers(void* self, void* other);

struct Object {
    uint8_t unk00[0x170];
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
};

extern "C" void NiDirectionalLight_CopyMembers(Object* self, Object* other)
{
    NiLight_CopyMembers(self, other);
    other->unk170 = self->unk170;
    other->unk174 = self->unk174;
    other->unk178 = self->unk178;
}
}   // namespace ns_NiDirectionalLight_CopyMembers

// @f4 0x141bc2c50
namespace ns_NiDirectionalLight_LoadBinary {
void NiLight_LoadBinary();

void NiDirectionalLight_LoadBinary(void)
{
    NiLight_LoadBinary();
    return;
}
}   // namespace ns_NiDirectionalLight_LoadBinary

// @f4 0x141bc2c60
namespace ns_NiDirectionalLight_LinkObject {
void NiLight_LinkObject();

void NiDirectionalLight_LinkObject(void)
{
    NiLight_LinkObject();
    return;
}
}   // namespace ns_NiDirectionalLight_LinkObject

// @f4 0x141bc2c70
namespace ns_NiDirectionalLight_RegisterStreamables {
void NiLight_RegisterStreamables();

void NiDirectionalLight_RegisterStreamables(void)
{
    NiLight_RegisterStreamables();
    return;
}
}   // namespace ns_NiDirectionalLight_RegisterStreamables

// @f4 0x141bc2c80
namespace ns_NiDirectionalLight_SaveBinary {
void NiLight_SaveBinary();

void NiDirectionalLight_SaveBinary(void)
{
    NiLight_SaveBinary();
    return;
}
}   // namespace ns_NiDirectionalLight_SaveBinary

// @f4 0x141bc2c90
namespace ns_NiDirectionalLight_IsEqual {
void NiLight_IsEqual();

void NiDirectionalLight_IsEqual(void)
{
    NiLight_IsEqual();
    return;
}
}   // namespace ns_NiDirectionalLight_IsEqual

// @f4 0x141bc2d70
namespace ns_NiDirectionalLight_ctor {
// src: RTTI
struct NiDirectionalLight;

void NiLight_ctor(NiDirectionalLight* light);

extern const char NiDirectionalLight_vftable;

// src: RTTI
struct NiDirectionalLight {
    const void* vtable;
    uint8_t unk08[0x170 - 0x08];
    uint64_t unk170;
    uint32_t unk178;
    uint8_t unk17c[0x184 - 0x17c];
    uint32_t unk184;
};

NiDirectionalLight* NiDirectionalLight_ctor(NiDirectionalLight* light)
{
    NiLight_ctor(light);
    light->vtable = &NiDirectionalLight_vftable;
    *(uint64_t*)&light->unk17c[0] = 0;
    light->unk184 = 0;
    light->unk178 = 0;
    light->unk170 = 0x3f800000;
    return light;
}
}   // namespace ns_NiDirectionalLight_ctor

// @f4 0x141bc2dc0
namespace ns_NiDirectionalLight_UpdateWorldData {
// Updates the light's world data as any object does, then copies the first row of its world rotation to +0x170.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class NiUpdateData;

struct NiMatrix3
{
    float entry[3][4];
};

struct NiTransform
{
    NiMatrix3 rotate;     // 00
    NiPoint3 translate;   // 30
    float scale;          // 3C
};

// src: RTTI (NiAVObject); world after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();
    void UpdateWorldData(NiUpdateData* data);   // NiAVObject's UpdateWorldData (src: CommonLibF4 NiAVObject.h, slot 34)

    unsigned char unknown008[0x68];
    NiTransform world;   // 070
};

// src: RTTI (NiDirectionalLight; bases NiLight, NiAVObject); its field is named by its offset
class NiDirectionalLight : public NiAVObject
{
public:
    void UpdateWorldData(NiUpdateData* data);   // NiDirectionalLight's UpdateWorldData

    unsigned char unknown0B0[0xC0];
    NiPoint3 unknown170;   // 170
};

void NiDirectionalLight::UpdateWorldData(NiUpdateData* data)
{
    NiAVObject::UpdateWorldData(data);
    unknown170.x = world.rotate.entry[0][0];
    unknown170.y = world.rotate.entry[0][1];
    unknown170.z = world.rotate.entry[0][2];
}
}   // namespace ns_NiDirectionalLight_UpdateWorldData

// @f4 0x141bc2e20
namespace ns_NiDirectionalLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiLight_dtor(void*, int);

void* NiDirectionalLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiLight_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiDirectionalLight_scalar_deleting_dtor

// @f4 0x141bc2e80
namespace ns_NiDirectionalLight_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiDirectionalLight_ms_RTTI;

class NiDirectionalLight {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiDirectionalLight::GetRTTI() const
{
    return &NiDirectionalLight_ms_RTTI;
}
}   // namespace ns_NiDirectionalLight_GetRTTI

// @f4 0x142aef510
namespace ns_init_NiDirectionalLight_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiDirectionalLight_ms_RTTI;
extern TypeInfo NiLight_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiDirectionalLight type by name.  src: STRING "NiDirectionalLight"
void init_NiDirectionalLight_ms_RTTI()
{
    NiRTTI_ctor(&NiDirectionalLight_ms_RTTI, "NiDirectionalLight", &NiLight_ms_RTTI);
}
}   // namespace ns_init_NiDirectionalLight_ms_RTTI
