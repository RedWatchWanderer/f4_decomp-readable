#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "MemoryManager.h"

void* __cdecl operator new[](size_t auiSize);

// src: PC_PDB_2019 0x141bb3790

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A& operator=(const NiPoint3A& p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); return *this; }
    float w;
    static void operator delete[](void* p) { MemoryManager::Instance().Deallocate(p, false); }
};

namespace BSSkin {

class Instance
{
public:
    void SetScales(const NiPoint3A* apScaleA, unsigned int auiSize);
    char pad00[0x38];
    unsigned int BoneTransA_iSize;   // +0x38 (BoneTransA size)
    char pad3c[0x14];
    NiPoint3A* pScaleA;              // +0x50
};

void Instance::SetScales(const NiPoint3A* apScaleA, unsigned int auiSize)
{
    if (apScaleA)
    {
        if (auiSize == BoneTransA_iSize)
        {
            if (!pScaleA)
                pScaleA = new NiPoint3A[BoneTransA_iSize];
            for (unsigned int i = 0; i < BoneTransA_iSize; ++i)
                pScaleA[i] = apScaleA[i];
        }
    }
    else if (pScaleA)
    {
        delete[] pScaleA;
        pScaleA = 0;
    }
}

}
