#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BGSDebris.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/DestructibleObjectStage.h"
#include "MemoryManager.h"

struct BSStringPoolEntry;  // src: PDB 1.10.155
struct BGSExplosion;       // src: PDB 1.10.155

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}


void BSFixedString_ctor(BSFixedString* self);  // BSFixedString::BSFixedString  // src: PDB 1.10.155


// BGSDestructibleObjectForm::AllocateStages  // src: PDB 1.10.155
DestructibleObjectStage**BGSDestructibleObjectForm::AllocateStages(unsigned __int8 acStagesCount)
{
    if (acStagesCount == 0)
        return nullptr;

    DestructibleObjectStage** pstages = new DestructibleObjectStage*[acStagesCount];

    for (unsigned int i = 0; i < acStagesCount; ++i)
    {
        DestructibleObjectStage* stage = (DestructibleObjectStage*)MemoryManager::Instance().Allocate(sizeof(DestructibleObjectStage), 0, false);
        if (stage != nullptr)
        {
            stage->cModelDamageStage = 0;
            stage->cHealthPercentage = 0;
            stage->cFlags = 0;
            stage->iSelfDamagePerSecond = 0;
            stage->pExplosion = nullptr;
            stage->pDebris = nullptr;
            stage->iDebrisCount = 0;
            stage->pReplacementModel = nullptr;
            BSFixedString_ctor(&stage->cSequenceName);
        }
        else
        {
            stage = nullptr;
        }
        pstages[i] = stage;
    }

    return pstages;
}
