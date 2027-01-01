// hkbAlignBoneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;

class hkbAlignBoneModifier : public hkbModifier
{
public:
    // src: PC_PDB_2019
    enum AlignTargetMode
    {
        ALIGN_TARGET_MODE_CHARACTER_WORLD_FROM_MODEL,
        ALIGN_TARGET_MODE_RAGDOLL_SKELETON_BONE,
        ALIGN_TARGET_MODE_ANIMATION_SKELETON_BONE,
        ALIGN_TARGET_MODE_USER_SPECIFIED_FRAME_OF_REFERENCE,
    };

    // src: PC_PDB_2019
    enum AlignModeABAM
    {
        ALIGN_MODE_CHARACTER_WORLD_FROM_MODEL,
        ALIGN_MODE_ANIMATION_SKELETON_BONE,
    };

    virtual ~hkbAlignBoneModifier();
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    uint8_t m_alignMode[0x1];   // hkEnum<enum hkbAlignBoneModifier::AlignModeABAM,signed char>, 0x58
    uint8_t m_alignTargetMode[0x1];   // hkEnum<enum hkbAlignBoneModifier::AlignTargetMode,signed char>, 0x59
    hkBool m_alignSingleAxis;   // 0x5a
    hkVector4f m_alignAxis;   // 0x60
    hkVector4f m_alignTargetAxis;   // 0x70
    hkQuaternionf m_frameOfReference;   // 0x80
    float m_duration;   // 0x90
    int m_alignModeIndex;   // 0x94
    int m_alignTargetModeIndex;   // 0x98
    float m_time;   // 0x9c
    float m_timeSinceLastModify;   // 0xa0
};   // 0xb0
