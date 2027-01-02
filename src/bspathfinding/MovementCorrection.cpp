// Functions of bspathfinding/MovementCorrection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/Point3.h"
#include "enums/MovementCorrection_CORRECTION_TYPE.h"

// @f4 0x142536d20  bspathfinding/MovementCorrection.cpp:45
// Clears the first 32-bit field and the 20 bytes at +0x7C (two 64-bit values and a 32-bit value); returns the object.
char* MovementCorrection_ctor(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x7C) = 0;
    *reinterpret_cast<uint64_t*>(object + 0x84) = 0;
    *reinterpret_cast<uint32_t*>(object + 0x8C) = 0;
    return object;
}

// @f4 0x142536d40  bspathfinding/MovementCorrection.cpp:51
// Does nothing (an empty override or callback).
void MovementCorrection_dtor()
{
}

// @f4 0x142536d50  bspathfinding/MovementCorrection.cpp:63
namespace ns_MovementCorrection_ctor_2 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MovementCorrection {
    uint32_t eCorrectionType;
    uint8_t unk04[0x78];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

extern "C" MovementCorrection* MovementCorrection_ctor_2(MovementCorrection* dst, const MovementCorrection& arCorrection)
{
    dst->eCorrectionType = arCorrection.eCorrectionType;
    dst->fCorrectionStartTime = arCorrection.fCorrectionStartTime;
    dst->fCorrectionEndTime = arCorrection.fCorrectionEndTime;
    dst->fCorrectionStartRotateTime = arCorrection.fCorrectionStartRotateTime;
    dst->fCorrectionEndRotateTime = arCorrection.fCorrectionEndRotateTime;
    dst->fTotalTime = arCorrection.fTotalTime;
    memcpy_s(&dst->eCorrectionType + 1, 0x78, &arCorrection.eCorrectionType + 1, 0x78);
    return dst;
}
}   // namespace ns_MovementCorrection_ctor_2

// @f4 0x142536dc0  bspathfinding/MovementCorrection.cpp:72
namespace ns_MovementCorrection_operator_assign {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct MovementCorrection {
    uint32_t eCorrectionType;
    uint8_t unk04[0x78];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

extern "C" MovementCorrection* MovementCorrection_operator_assign(MovementCorrection* dst, MovementCorrection* arCorrection)
{
    dst->eCorrectionType = arCorrection->eCorrectionType;
    dst->fCorrectionStartTime = arCorrection->fCorrectionStartTime;
    dst->fCorrectionEndTime = arCorrection->fCorrectionEndTime;
    dst->fCorrectionStartRotateTime = arCorrection->fCorrectionStartRotateTime;
    dst->fCorrectionEndRotateTime = arCorrection->fCorrectionEndRotateTime;
    dst->fTotalTime = arCorrection->fTotalTime;
    memcpy_s(&dst->eCorrectionType + 1, 0x78, &arCorrection->eCorrectionType + 1, 0x78);
    return dst;
}
}   // namespace ns_MovementCorrection_operator_assign

// @f4 0x142536e30  bspathfinding/MovementCorrection.cpp:116
namespace ns_MovementCorrection_SetupCorrectionTargetPosVelAndIdle {
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t MovementData_fDuration;
    float MovementData_fTweenStart;
    float MovementData_fTweenEnd;
    float MovementData_fRotationTweenStart;
    float MovementData_fRotationTweenEnd;
};
class MovementCorrection {
public:
    void SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionTargetPosVelAndIdle(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.MovementData_fTweenStart;
    fCorrectionEndTime = arAnimData.MovementData_fTweenEnd;
    fCorrectionStartRotateTime = arAnimData.MovementData_fRotationTweenStart;
    fCorrectionEndRotateTime = arAnimData.MovementData_fRotationTweenEnd;
    uint32_t t = arAnimData.MovementData_fDuration;
    eCorrectionType = MovementCorrection_CORRECTION_TYPE::CORRECTION_TYPE_TARGET_POS_VEL_AND_IDLE;
    fTotalTime = t;
}
}   // namespace ns_MovementCorrection_SetupCorrectionTargetPosVelAndIdle

// @f4 0x142536f60  bspathfinding/MovementCorrection.cpp:92
// Rotation stored as a quaternion.
struct Quaternion
{
    float w;
    float x;
    float y;
    float z;
};

// Source transform: two points, a scale and a rotation.
struct SourceTransform
{
    Point3 origin;          // 0x00
    float pad0c;
    Point3 direction;       // 0x10
    uint8_t pad1c[0x84];
    float MovementData_fDuration;            // 0xa0
    Quaternion rotation;    // 0xa4
};

// A typed shape record built from a source transform and two endpoints.
struct ShapeRecord
{
    uint32_t eCorrectionType;
    Point3 start;           // 0x04
    Point3 end;             // 0x10
    uint8_t pad1c[0xc];
    Point3 origin;          // 0x28
    Point3 direction;       // 0x34
    uint8_t pad40[0x3c];
    Quaternion rotation;    // 0x7c
    float fTotalTime;            // 0x8c
};

// Fills the record as a type-2 shape between start and end.
void MovementCorrection_SetupCorrectionFixedDelta(ShapeRecord* record, const SourceTransform* arAnimData, const Point3* arTranslation, const Point3* arRotation)
{
    record->start = *arTranslation;
    record->end = *arRotation;
    record->origin = arAnimData->origin;
    record->direction = arAnimData->direction;
    record->rotation = arAnimData->rotation;
    record->fTotalTime = arAnimData->MovementData_fDuration;
    record->eCorrectionType = 2;
}

// @f4 0x142537000  bspathfinding/MovementCorrection.cpp:146
struct IdleResultMovementData {
    NiPoint3 p0; float pad0;
    NiPoint3 p1; float pad1;
    NiPoint3 p2; float pad2;
    NiPoint3 p3; float pad3;
    NiPoint3 p4; float pad4;
    NiPoint3 p5; float pad5;
    char pad6[0xa0 - 0x60];
    uint32_t MovementData_fDuration;
    float MovementData_fTweenStart;
    float MovementData_fTweenEnd;
    float MovementData_fRotationTweenStart;
    float MovementData_fRotationTweenEnd;
};
class MovementCorrection {
public:
    void SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed);
    uint32_t eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    uint32_t fTotalTime;
};

void MovementCorrection::SetupCorrectionUpdateToFaceTarget(const IdleResultMovementData& arAnimData, const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrientation, const NiPoint3& arTargetVelocity, const NiPoint3& arTargetRotSpeed) {
    Parameters[0] = arTargetLocation;
    Parameters[1] = arTargetOrientation;
    Parameters[2] = arTargetVelocity;
    Parameters[3] = arAnimData.p0;
    Parameters[4] = arAnimData.p1;
    Parameters[5] = arAnimData.p2;
    Parameters[6] = arAnimData.p3;
    Parameters[7] = arTargetRotSpeed;
    Parameters[8] = arAnimData.p4;
    Parameters[9] = arAnimData.p5;
    fCorrectionStartTime = arAnimData.MovementData_fTweenStart;
    fCorrectionEndTime = arAnimData.MovementData_fTweenEnd;
    fCorrectionStartRotateTime = arAnimData.MovementData_fRotationTweenStart;
    fCorrectionEndRotateTime = arAnimData.MovementData_fRotationTweenEnd;
    uint32_t t = arAnimData.MovementData_fDuration;
    eCorrectionType = MovementCorrection_CORRECTION_TYPE::CORRECTION_TYPE_UPDATE_TO_FACE_TARGET;
    fTotalTime = t;
}

// @f4 0x142537130  bspathfinding/MovementCorrection.cpp:168
struct Obj {
    int eCorrectionType;
};

void MovementCorrection_ClearCorrection(Obj* self) { self->eCorrectionType = 0; }

// @f4 0x142537140  bspathfinding/MovementCorrection.cpp:178
bool MovementCorrection_ComputeCorrectionTargetPosVelAndIdle(void* object, void* first, void* second);
bool MovementCorrection_ComputeCorrectionFixedDelta(void* object, void* first, void* second);

// Dispatches on the kind in the first field: kinds 1 and 3 go to MovementCorrection_ComputeCorrectionTargetPosVelAndIdle, kind 2 to MovementCorrection_ComputeCorrectionFixedDelta; any other
// kind answers false.
bool MovementCorrection_ComputeCorrection(uint32_t* object, void* arState, void* arOutCorrection)
{
    switch (*object) {
    case 1:
    case 3:
        return MovementCorrection_ComputeCorrectionTargetPosVelAndIdle(object, arState, arOutCorrection);
    case 2:
        return MovementCorrection_ComputeCorrectionFixedDelta(object, arState, arOutCorrection);
    }
    return false;
}

// @f4 0x142537170  bspathfinding/MovementCorrection.cpp:382
struct Cls_142537170 {
    uint8_t unk00[0xc];
    float f0c[28];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

struct Vtbl_142537170 {
    uint8_t unk00[8];
    void (*fn08)(void* self, float value);
    uint8_t unk10[0x10];
    void (*DoWrite)(void* self, uint32_t value);
};

extern "C" void MovementCorrection_Write(Cls_142537170* self, void* arStream)
{
    Vtbl_142537170* vtbl = *reinterpret_cast<Vtbl_142537170**>(arStream);
    vtbl->DoWrite(arStream, *reinterpret_cast<uint32_t*>(self));
    float* p = self->f0c;
    for (int i = 0; i < 10; ++i) {
        Vtbl_142537170* v = *reinterpret_cast<Vtbl_142537170**>(arStream);
        v->fn08(arStream, *(p - 2));
        v = *reinterpret_cast<Vtbl_142537170**>(arStream);
        v->fn08(arStream, *(p - 1));
        v = *reinterpret_cast<Vtbl_142537170**>(arStream);
        v->fn08(arStream, *p);
        p += 3;
    }
    Vtbl_142537170* v = *reinterpret_cast<Vtbl_142537170**>(arStream);
    v->fn08(arStream, self->fCorrectionStartTime);
    v = *reinterpret_cast<Vtbl_142537170**>(arStream);
    v->fn08(arStream, self->fCorrectionEndTime);
    v = *reinterpret_cast<Vtbl_142537170**>(arStream);
    v->fn08(arStream, self->fTotalTime);
    v = *reinterpret_cast<Vtbl_142537170**>(arStream);
    v->fn08(arStream, self->fCorrectionStartRotateTime);
    v = *reinterpret_cast<Vtbl_142537170**>(arStream);
    v->fn08(arStream, self->fCorrectionEndRotateTime);
}

// @f4 0x142537250  bspathfinding/MovementCorrection.cpp:399
namespace ns_MovementCorrection_Read {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSPathingStreamRead;
struct MovementCorrection;

struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void vf1(void*);
    virtual void vf2();
    virtual void vf3();
    virtual void DoRead(void*);
};

struct MovementCorrection
{
    void Read(BSPathingStreamRead& arStream);
    int eCorrectionType; // +0x0
    uint8_t pad4[0x8];
    unsigned char Parameters_0_z; // +0xc
    uint8_t padd[0x6f];
    unsigned char fCorrectionStartTime; // +0x7c
    uint8_t pad7d[0x3];
    unsigned char fCorrectionEndTime; // +0x80
    uint8_t pad81[0x3];
    unsigned char fCorrectionStartRotateTime; // +0x84
    uint8_t pad85[0x3];
    unsigned char fCorrectionEndRotateTime; // +0x88
    uint8_t pad89[0x3];
    float fTotalTime; // +0x8c
};


// src: PC_PDB_2019 0x142537250
void MovementCorrection::Read(BSPathingStreamRead& arStream)
{
    {
        int tmp;
        arStream.DoRead(&tmp);
        this->eCorrectionType = tmp;
    }
    void* cur = &this->Parameters_0_z;
    __int64 cur2 = 0xa;
    do
    {
        arStream.vf1((uint8_t*)cur - 8);
        arStream.vf1((uint8_t*)cur - 4);
        arStream.vf1(cur);
        cur = (uint8_t*)cur + 0xc;
        --cur2;
    } while ((cur2) != 0);
    arStream.vf1(&this->fCorrectionStartTime);
    arStream.vf1(&this->fCorrectionEndTime);
    arStream.vf1(&this->fTotalTime);
    arStream.vf1(&this->fCorrectionStartRotateTime);
    arStream.vf1(&this->fCorrectionEndRotateTime);
}
}   // namespace ns_MovementCorrection_Read

// @f4 0x142537330  bspathfinding/MovementCorrection.cpp:421
struct Source_142537330 { int x, y, z; };
struct Target_142537330 { int eCorrectionType, value0, value1, value2; };

bool MovementCorrection_SetTargetLocation(Target_142537330* self, const Source_142537330* arTargetLocation)
{
    bool ok = (self->eCorrectionType == 1 || self->eCorrectionType == 3);
    if (ok)
    {
        self->value0 = arTargetLocation->x;
        self->value1 = arTargetLocation->y;
        self->value2 = arTargetLocation->z;
    }
    return ok;
}

// @f4 0x142537e00  bspathfinding/bspathingstream.h:142
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142537e00 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*areRetValue` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementCorrection_CORRECTION_TYPE(Source142537e00* source, uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = source->GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}

// @f4 0x142b3c5a0  bscore/bscoremath.h:47
extern float DEG_1_MovementCorrection;
extern float DEG_15_MovementCorrection;

void init_DEG_15_MovementCorrection()
{
	DEG_15_MovementCorrection = 15.0f * DEG_1_MovementCorrection;
}

// @f4 0x142b3c5c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementCorrection;
extern float DEG_1_MovementCorrection;

void init_DEG_1_MovementCorrection()
{
    DEG_1_MovementCorrection = DEG_TO_RAD_MovementCorrection;
}

// @f4 0x142b3c5e0  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementCorrection;
extern float fMaxAngleToConsiderForwardC_MovementCorrection;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementCorrection()
{
    fMaxAngleToConsiderForwardC_MovementCorrection = DEG_15_MovementCorrection;
}

// @f4 0x142b3c600  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementCorrection;
extern float fSmallAngleS_MovementCorrection;

void init_Movement_Constants_fSmallAngleS_MovementCorrection()
{
    fSmallAngleS_MovementCorrection = DEG_1_MovementCorrection;
}

// @f4 0x142b3c620  bspathfinding/MovementDefines.h:208
extern float DEG_1_MovementCorrection;
extern float fSmallAngleSpeedS_MovementCorrection;

void init_Movement_Constants_fSmallAngleSpeedS_MovementCorrection()
{
    fSmallAngleSpeedS_MovementCorrection = DEG_1_MovementCorrection;
}
