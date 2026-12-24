// Functions of bspathfinding/BSPathingFaceTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1425345b0
namespace ns_BSPathingFaceTarget_Write {
class DispatchInterface_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_34 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_50 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_5e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_76 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t BSPathingFaceTarget_Write(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    reinterpret_cast<DispatchInterface_18*>(arg2)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg1 + 0x10);
    reinterpret_cast<DispatchInterface_26*>(arg2)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface_34*>(arg2)->Invoke(value8);
    const float value11 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface_42*>(arg2)->Invoke(value11);
    const float value14 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface_50*>(arg2)->Invoke(value14);
    const float value17 = *reinterpret_cast<const float*>(arg1 + 0x14);
    reinterpret_cast<DispatchInterface_5e*>(arg2)->Invoke(value17);
    const float value20 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return reinterpret_cast<DispatchInterface_76*>(arg2)->Invoke(value20);
}
}   // namespace ns_BSPathingFaceTarget_Write

// @f4 0x142534630
namespace ns_BSPathingFaceTarget_Read {
class BSPathingStreamRead
{
public:
    virtual void unk00();
    virtual void Read(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void ReadType(uint32_t* value);
};

struct BSPathingFaceTarget
{
    enum FACE_TARGET_TYPE : uint32_t
    {
        FACE_TARGET_TYPE_NONE = 0
    };

    FACE_TARGET_TYPE eType;
    NiPoint3 Point;
    float fAngle;
    float fAngleToleranceCCW;
    float fAngleToleranceCW;

    void Read(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x142534630
void BSPathingFaceTarget::Read(BSPathingStreamRead& arStream)
{
    uint32_t type;
    arStream.ReadType(&type);
    eType = static_cast<FACE_TARGET_TYPE>(type);
    NiPoint3* pPoint = &Point;
    arStream.Read(&fAngle);
    arStream.Read(&pPoint->x);
    arStream.Read(&pPoint->y);
    arStream.Read(&pPoint->z);
    arStream.Read(&fAngleToleranceCCW);
    arStream.Read(&fAngleToleranceCW);
}
}   // namespace ns_BSPathingFaceTarget_Read

// @f4 0x1425346c0
namespace ns_BSPathingFaceTarget_HasFaceTarget {
struct Object
{
    bool BSPathingFaceTarget_HasFaceTarget() const;

    uint32_t value; // 0x00
};

// Compares the field with zero.
bool Object::BSPathingFaceTarget_HasFaceTarget() const
{
    return value != 0;
}
}   // namespace ns_BSPathingFaceTarget_HasFaceTarget

// @f4 0x1425346d0
namespace ns_BSPathingFaceTarget_ComputeTargetAngle_IMovementState_NiPoint3 {
struct Source {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(void* out) = 0;
    virtual void unk20(void* out, void* tag) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual float unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0(void* out1, void* out2) = 0;
    virtual bool unkd8() = 0;
};

struct FloatData {
    uint64_t unk00;
    float value;
};

struct OpaqueData {
    uint64_t unk00;
    uint64_t unk08;
};

void BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3_bool(void* result, void* out1, void* out2, void* out3, void* out4, void* tag, bool valid);

void BSPathingFaceTarget_ComputeTargetAngle_IMovementState_NiPoint3(void* result, Source* source, void* tag)
{
    FloatData first;
    OpaqueData second;
    OpaqueData third;
    OpaqueData fourth;

    source->unk20(&second, tag);
    source->unk18(&first);
    first.value += source->unk80();
    source->unkd0(&fourth, &third);
    bool valid = source->unkd8();

    BSPathingFaceTarget_ComputeTargetAngle_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3A_NiPoint3_bool(result, &fourth, &third, &first, &second, tag, valid);
}
}   // namespace ns_BSPathingFaceTarget_ComputeTargetAngle_IMovementState_NiPoint3

// @f4 0x142b3c2b0
namespace ns_init_DEG_15_BSPathingFaceTarget {
extern float DEG_1_BSPathingFaceTarget;
extern float real_41700000;
extern float DEG_15_BSPathingFaceTarget;

void init_DEG_15_BSPathingFaceTarget()
{
	DEG_15_BSPathingFaceTarget = real_41700000 * DEG_1_BSPathingFaceTarget;
}
}   // namespace ns_init_DEG_15_BSPathingFaceTarget

// @f4 0x142b3c2d0
namespace ns_init_DEG_1_BSPathingFaceTarget {
extern float DEG_TO_RAD_BSPathingFaceTarget;
extern float DEG_1_BSPathingFaceTarget;

void init_DEG_1_BSPathingFaceTarget()
{
    DEG_1_BSPathingFaceTarget = DEG_TO_RAD_BSPathingFaceTarget;
}
}   // namespace ns_init_DEG_1_BSPathingFaceTarget

// @f4 0x142b3c2f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingFaceTarget {
extern float DEG_15_BSPathingFaceTarget;
extern float fMaxAngleToConsiderForwardC_BSPathingFaceTarget;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingFaceTarget()
{
    fMaxAngleToConsiderForwardC_BSPathingFaceTarget = DEG_15_BSPathingFaceTarget;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingFaceTarget

// @f4 0x142b3c380
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingFaceTarget {
extern float DEG_1_BSPathingFaceTarget;
extern float fSmallAngleS_BSPathingFaceTarget;

void init_Movement_Constants_fSmallAngleS_BSPathingFaceTarget()
{
    fSmallAngleS_BSPathingFaceTarget = DEG_1_BSPathingFaceTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingFaceTarget

// @f4 0x142b3c3a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathingFaceTarget {
extern float DEG_1_BSPathingFaceTarget;
extern float fSmallAngleSpeedS_BSPathingFaceTarget;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingFaceTarget()
{
    fSmallAngleSpeedS_BSPathingFaceTarget = DEG_1_BSPathingFaceTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathingFaceTarget
