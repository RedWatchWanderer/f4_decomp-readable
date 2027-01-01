#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// Fallout 4 animation stance types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1416b1850



struct AnimationBoneTransform
{
    float Rotate[4];    // 0x00
    NiPoint3 Translate; // 0x10
    float Scale;        // 0x1c
};

class AnimationBoneTransformData;

struct BSTPoint2Char
{
    char x;
    char y;
    BSTPoint2Char& operator=(const BSTPoint2Char& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct BSTPoint2Float
{
    float x;
    float y;
    BSTPoint2Float& operator=(const BSTPoint2Float& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct FireLocationData
{
    NiPoint3 FireLocation;            // 0x00
    BSTPoint2Char GridExtents;        // 0x0c
    BSTPoint2Float GridStart;         // 0x10
    BSTPoint2Float GridSize;          // 0x18
    NiPoint3* pFireLocationGridArray; // 0x20
};

extern "C" void AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(const void*, void*);

void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

extern "C" void AnimationStanceFireLocationData_NiPoint3_Init(FireLocationData* self, const AnimationBoneTransformData& arFireLocationTransformData,
                              const BSTPoint2Char& arGridExtents, const BSTPoint2Float& arGridStart,
                              const BSTPoint2Float& arGridSize)
{
    AnimationBoneTransform transform;
    AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(&arFireLocationTransformData, &transform);

    self->FireLocation.x = transform.Translate.x;
    self->FireLocation.y = transform.Translate.y;
    self->FireLocation.z = transform.Translate.z;

    self->GridExtents = arGridExtents;
    self->GridStart = arGridStart;
    self->GridSize = arGridSize;

    unsigned int uigridSize = (unsigned int)(self->GridExtents.x * self->GridExtents.y);
    if (uigridSize != 0)
    {
        self->pFireLocationGridArray = new NiPoint3[uigridSize];
        memset(self->pFireLocationGridArray, 0, uigridSize * sizeof(NiPoint3));
    }
}
