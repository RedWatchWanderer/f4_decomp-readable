// Functions of bspathfinding/BSPathingGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1425035e0
namespace ns_BSPathingGoal_SetFaceTarget {
float BSPathingGoal_SetFaceTarget(uint64_t self, uint64_t arTarget)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arTarget);
    if (!(value1 == 0)) {
        if (!(value1 == 1)) {
            if (!((value1 + 0xfffffffeu) > 1)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arTarget + 0x4);
                *reinterpret_cast<uint32_t*>(self) = value221;
                const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arTarget + 0x8);
                *reinterpret_cast<uint32_t*>(self + 0x4) = value271;
                const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arTarget + 0xc);
                *reinterpret_cast<uint32_t*>(self + 0x8) = value331;
                const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arTarget);
                const uint8_t value551 = *reinterpret_cast<const uint8_t*>(self + 0x3b);
                *reinterpret_cast<uint8_t*>(self + 0x3b) = (static_cast<uint8_t>((value391 == 2) ? 8 : 12) | (static_cast<uint8_t>(static_cast<uint32_t>(value551)) & 0xf3));
            }
        } else {
            *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) & 0xf7);
            *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) | 4);
            const uint32_t value781 = *reinterpret_cast<const uint32_t*>(arTarget + 0x10);
            *reinterpret_cast<uint32_t*>(self) = value781;
        }
    } else {
        *reinterpret_cast<uint8_t*>(self + 0x3b) = (*reinterpret_cast<const uint8_t*>(self + 0x3b) & 0xf3);
    }
    const float value891 = *reinterpret_cast<const float*>(arTarget + 0x18);
    const float value941 = *reinterpret_cast<const float*>(arTarget + 0x14);
    if (!(value941 >= value891)) {
        *reinterpret_cast<float*>(self + 0xc) = value941;
    } else {
        *reinterpret_cast<float*>(self + 0xc) = value891;
    }
    return value891;
}
}   // namespace ns_BSPathingGoal_SetFaceTarget

// @f4 0x1425038b0
namespace ns_BSPathingGoal_ExtractFaceTarget {
// Fills a light description from a light's settings: the light kind (bits 2-3 of +0x3b) picks the output type
// (0, 1 with the first value as radius, or 2/3 with the position), and the intensity (+0xc) goes to both output
// slots. Real names unknown.

struct Vector3u
{
    uint32_t x, y, z;
};

struct LightSource
{
    Vector3u position;   // 00
    float intensity;              // 0c
    char unk10[0x3b - 0x10];
    uint8_t flags;                // 3b
};

struct LightDesc
{
    uint32_t type;                // 00
    Vector3u position;   // 04
    uint32_t radius;              // 10
    float intensity0;             // 14
    float intensity1;             // 18
};

void FillLightDesc(const LightSource& light, LightDesc& desc)
{
    switch (light.flags & 0xc) {
    case 0:
        desc.type = 0;
        break;
    case 4:
        desc.type = 1;
        desc.radius = light.position.x;
        break;
    case 8:
    case 0xc:
        desc.type = ((light.flags & 0xc) != 8) + 2;
        desc.position = light.position;
        break;
    }
    desc.intensity0 = desc.intensity1 = light.intensity;
}
}   // namespace ns_BSPathingGoal_ExtractFaceTarget

// @f4 0x142503970
namespace ns_BSPathingGoal_Write {
uint64_t BSPathingLocation_Write(uint64_t);
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_69 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t BSPathingGoal_Write(uint64_t self, uint64_t arStream)
{
    BSPathingLocation_Write((self + 16));
    const float value3 = *reinterpret_cast<const float*>(self + 0x44);
    reinterpret_cast<DispatchInterface_24*>(arStream)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(self + 0x40);
    reinterpret_cast<DispatchInterface_32*>(arStream)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(self);
    reinterpret_cast<DispatchInterface_3f*>(arStream)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(self + 0x4);
    reinterpret_cast<DispatchInterface_4d*>(arStream)->Invoke(value12);
    const float value15 = *reinterpret_cast<const float*>(self + 0x8);
    reinterpret_cast<DispatchInterface_5b*>(arStream)->Invoke(value15);
    const float value18 = *reinterpret_cast<const float*>(self + 0xc);
    reinterpret_cast<DispatchInterface_69*>(arStream)->Invoke(value18);
    const float value21 = *reinterpret_cast<const float*>(self + 0x48);
    return reinterpret_cast<DispatchInterface_81*>(arStream)->Invoke(value21);
}
}   // namespace ns_BSPathingGoal_Write

// @f4 0x142503a00
namespace ns_BSPathingGoal_Read {
class Stream {
public:
    virtual void Unk00();
    virtual void Serialize(void* value);
};

struct Obj {
    float f00;
    float f04;
    float f08;
    float f0c;
    char sub[0x30];
    float f40;
    float f44;
    float f48;
};

void BSPathingLocation_Read(void* sub);

void BSPathingGoal_Read(Obj* self, Stream* s) {
    BSPathingLocation_Read(self->sub);
    s->Serialize(&self->f44);
    s->Serialize(&self->f40);
    s->Serialize(&self->f00);
    s->Serialize(&self->f04);
    s->Serialize(&self->f08);
    s->Serialize(&self->f0c);
    s->Serialize(&self->f48);
}
}   // namespace ns_BSPathingGoal_Read
