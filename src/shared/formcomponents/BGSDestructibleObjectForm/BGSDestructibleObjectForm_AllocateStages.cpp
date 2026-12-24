#include "f4_common.h"

struct BSStringPoolEntry;  // src: PDB 1.10.155
struct BGSExplosion;       // src: PDB 1.10.155
struct BGSDebris;          // src: PDB 1.10.155
struct BGSModelMaterialSwap; // src: PDB 1.10.155
struct BGSDestructibleObjectForm; // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* buffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate  // src: PDB 1.10.155

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

// BSFixedString is one pointer wide.  // src: PDB 1.10.155
struct BSFixedString
{
    BSStringPoolEntry* pData;
};

void BSFixedString_ctor_void(BSFixedString* self);  // BSFixedString::BSFixedString  // src: PDB 1.10.155

// DestructibleObjectStage layout.  // src: PDB 1.10.155
struct DestructibleObjectStage
{
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
    BGSDebris* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// BGSDestructibleObjectForm::AllocateStages  // src: PDB 1.10.155
DestructibleObjectStage** BGSDestructibleObjectForm_AllocateStages(BGSDestructibleObjectForm* this_ptr, unsigned __int8 acStagesCount)
{
    if (acStagesCount == 0)
        return nullptr;

    DestructibleObjectStage** stages = new DestructibleObjectStage*[acStagesCount];

    for (unsigned int i = 0; i < acStagesCount; ++i)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        DestructibleObjectStage* stage = (DestructibleObjectStage*)MemoryManager_Allocate(
            MemoryManager_Instance_cbuffer, sizeof(DestructibleObjectStage), 0, false);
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
            BSFixedString_ctor_void(&stage->cSequenceName);
        }
        else
        {
            stage = nullptr;
        }
        stages[i] = stage;
    }

    return stages;
}
