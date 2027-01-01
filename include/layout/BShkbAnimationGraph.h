// BShkbAnimationGraph: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"
#include "layout/BSTArray_BSFlattenedBoneRef.h"
#include "layout/hkbCharacter.h"

class hkbGeneratorOutput;

namespace layout {
struct BShkbHkxDB_ProjectDBData;

struct BShkbAnimationGraph
{
    char pad00[0x1c8];
    hkbCharacter CharacterInstance;   // 0x1c8
    BSTArray_BSFlattenedBoneRef BoneMappingA;   // 0x2a0
    char pad2b8[0xa8];
    BSFixedString ProjectName;   // 0x360
    char pad368[0x8];
    BShkbHkxDB_ProjectDBData* pProjectDBData;   // 0x370
    char pad378[0x18];
    ::hkbGeneratorOutput* pOutput;   // 0x390
    char pad398[0x28];
    unsigned short usNumBones;   // 0x3c0
    char pad3c2[0xe];
};   // 0x3d0
}
