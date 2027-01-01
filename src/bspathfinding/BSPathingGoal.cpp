// Functions of bspathfinding/BSPathingGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "types/BSPathingFaceTarget.h"
#include "layout/BSPathingGoal.h"

// @f4 0x1425035e0  bspathfinding/BSPathingGoal.cpp:132
float BSPathingGoal_SetFaceTarget(layout::BSPathingGoal* self, BSPathingFaceTarget* arTarget)
{
    const uint32_t value1 = arTarget->eType;
    if (!(value1 == 0)) {
        if (!(value1 == 1)) {
            if (!((value1 + 0xfffffffeu) > 1)) {
                const uint32_t value221 = *reinterpret_cast<uint32_t*>(&arTarget->Point.x);
                *reinterpret_cast<uint32_t*>(&self->TargetPoint.x) = value221;
                const uint32_t value271 = *reinterpret_cast<uint32_t*>(&arTarget->Point.y);
                *reinterpret_cast<uint32_t*>(&self->TargetPoint.y) = value271;
                const uint32_t value331 = *reinterpret_cast<uint32_t*>(&arTarget->Point.z);
                *reinterpret_cast<uint32_t*>(&self->TargetPoint.z) = value331;
                const uint32_t value391 = arTarget->eType;
                const uint8_t value551 = self->Location.uiClientData;
                self->Location.uiClientData = (static_cast<uint8_t>((value391 == 2) ? 8 : 12) | (static_cast<uint8_t>(static_cast<uint32_t>(value551)) & 0xf3));
            }
        } else {
            self->Location.uiClientData = (self->Location.uiClientData & 0xf7);
            self->Location.uiClientData = (self->Location.uiClientData | 4);
            const uint32_t value781 = *reinterpret_cast<uint32_t*>(&arTarget->fAngle);
            *reinterpret_cast<uint32_t*>(&self->TargetPoint.x) = value781;
        }
    } else {
        self->Location.uiClientData = (self->Location.uiClientData & 0xf3);
    }
    const float value891 = arTarget->fAngleToleranceCW;
    const float value941 = arTarget->fAngleToleranceCCW;
    if (!(value941 >= value891)) {
        self->fTargetAngleTolerance = value941;
    } else {
        self->fTargetAngleTolerance = value891;
    }
    return value891;
}

// @f4 0x1425038b0  bspathfinding/BSPathingGoal.cpp:158
// src: PDB 1.10.155 name BSPathingGoal::ExtractFaceTarget.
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
    uint32_t eType;                // 00
    Vector3u Point;   // 04
    uint32_t fAngle;              // 10
    float fAngleToleranceCCW;             // 14
    float fAngleToleranceCW;             // 18
};

void BSPathingGoal_ExtractFaceTarget(const LightSource& light, LightDesc& arOutFaceTarget)
{
    switch (light.flags & 0xc) {
    case 0:
        arOutFaceTarget.eType = 0;
        break;
    case 4:
        arOutFaceTarget.eType = 1;
        arOutFaceTarget.fAngle = light.position.x;
        break;
    case 8:
    case 0xc:
        arOutFaceTarget.eType = ((light.flags & 0xc) != 8) + 2;
        arOutFaceTarget.Point = light.position;
        break;
    }
    arOutFaceTarget.fAngleToleranceCCW = arOutFaceTarget.fAngleToleranceCW = light.intensity;
}

// @f4 0x142503970  bspathfinding/BSPathingGoal.cpp:23
uint64_t BSPathingLocation_Write(uint64_t);
class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_69 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DoWrite(float) = 0;
};

uint64_t BSPathingGoal_Write(layout::BSPathingGoal* self, uint64_t arStream)
{
    BSPathingLocation_Write((reinterpret_cast<uint64_t>(&self->Location)));
    const float value3 = self->fGoalRadius;
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->DoWrite(value3);
    const float value6 = self->fZDelta;
    reinterpret_cast<DispatchInterface_32*>(arStream)->DoWrite(value6);
    const float value9 = self->TargetPoint.x;
    reinterpret_cast<DispatchInterface_3f*>(arStream)->DoWrite(value9);
    const float value12 = self->TargetPoint.y;
    reinterpret_cast<DispatchInterface_4d*>(arStream)->DoWrite(value12);
    const float value15 = self->TargetPoint.z;
    reinterpret_cast<DispatchInterface_5b*>(arStream)->DoWrite(value15);
    const float value18 = self->fTargetAngleTolerance;
    reinterpret_cast<DispatchInterface_69*>(arStream)->DoWrite(value18);
    const float value21 = self->fNormalizedSpeedAtGoal;
    return reinterpret_cast<DispatchInterface_81*>(arStream)->DoWrite(value21);
}

// @f4 0x142503a00  bspathfinding/BSPathingGoal.cpp:36
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual bool DoRead(void* value);
};

struct BSPathingGoal {
    float TargetPoint_x;
    float TargetPoint_y;
    float TargetPoint_z;
    float fTargetAngleTolerance;
    char Location[0x30];
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
    void Read(BSPathingStreamRead& s);
};

void BSPathingLocation_Read(void* sub);

void BSPathingGoal::Read(BSPathingStreamRead& arStream) {
    BSPathingLocation_Read(Location);
    arStream.DoRead(&fGoalRadius);
    arStream.DoRead(&fZDelta);
    arStream.DoRead(&TargetPoint_x);
    arStream.DoRead(&TargetPoint_y);
    arStream.DoRead(&TargetPoint_z);
    arStream.DoRead(&fTargetAngleTolerance);
    arStream.DoRead(&fNormalizedSpeedAtGoal);
}
