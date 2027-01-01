#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include "types/ExtraDataList.h"

class BGSExplosion
{
public:
    uint8_t pad00[0x120];
    float fDamage;
};


template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <>
class BSTArray<BSTTuple<BGSExplosion*, float>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    template <class U1, class U2>
    uint32_t Add(U1 aFirst, U2 aSecond);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct DestructibleObjectStage
{
    uint8_t cModelDamageStage;
    uint8_t cHealthPercentage;
    uint8_t cFlags;
    uint8_t pad03;
    uint32_t iSelfDamagePerSecond;
    BGSExplosion* pExplosion;
};

struct DestructibleObjectData
{
    uint32_t iHealth;
    uint8_t cNumStages;
    uint8_t cFlags;
    uint8_t pad06[2];
    DestructibleObjectStage** pStagesArray;
};

class BGSDestructibleObjectForm
{
public:
    uint8_t pad00[8];
    DestructibleObjectData* pData;

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    static bool CalculateDangerousExplosionResults(TESObjectREFR& arRef, float afDPS, float afTime,
                                                   BSScrapArray<BSTTuple<BGSExplosion*, float> >& arExplosionArray);
};

float FloatCeil(float afValue);

// src: PC_PDB_2019 0x14013cea0
bool BGSDestructibleObjectForm::CalculateDangerousExplosionResults(
    TESObjectREFR& arRef, float afDPS, float afTime,
    BSScrapArray<BSTTuple<BGSExplosion*, float> >& arExplosionArray)
{
    BGSDestructibleObjectForm* pdestructionForm = GetDestructionForm(reinterpret_cast<TESForm*>(arRef.data.pObjectReference));
    if ((static_cast<uint8_t>(arRef.iFormFlags >> 24) & 1) != 0 && (static_cast<uint8_t>(arRef.iFormFlags >> 23) & 1) == 0 && pdestructionForm)
    {
        DestructibleObjectData* pdata = pdestructionForm->pData;
        if (pdata && (static_cast<uint8_t>(pdata->cFlags & 0x80)) > 0)
        {
            float fcurrentHealth = arRef.spExtraList.pPtr->GetObjectHealth();
            uint8_t ucHealthPercent;
            if (fcurrentHealth == -1.0f)
            {
                ucHealthPercent = 100;
            }
            else
            {
                ucHealthPercent = static_cast<uint8_t>(FloatCeil((fcurrentHealth * 100.0f) / static_cast<float>(pdata->iHealth)));
            }

            if (ucHealthPercent != 0)
            {
                float ftotalTime = 0.0f;
                DestructibleObjectStage* ppreviousStage = nullptr;
                for (uint32_t i = 0; i < pdata->cNumStages && ftotalTime < afTime; ++i)
                {
                    DestructibleObjectStage* pstage = pdata->pStagesArray[i];
                    uint8_t ucStagePct = pstage->cHealthPercentage;
                    if (ucStagePct < ucHealthPercent)
                    {
                        uint32_t uiPctDiff = ppreviousStage ? (ppreviousStage->cHealthPercentage - ucStagePct) : (ucHealthPercent - ucStagePct);
                        float fdamage = static_cast<float>(pdata->iHealth * uiPctDiff) * 0.01f;
                        uint32_t uiSelfDPS = ppreviousStage ? ppreviousStage->iSelfDamagePerSecond : 0;
                        ftotalTime += fdamage / (static_cast<float>(uiSelfDPS) + afDPS);

                        BGSExplosion* pExplosion = pstage->pExplosion;
                        if (pExplosion && pExplosion->fDamage > 0.0f && ftotalTime < afTime)
                        {
                            arExplosionArray.Add(pExplosion, ftotalTime);
                        }
                    }
                    ppreviousStage = pstage;
                }
            }
        }
    }

    return arExplosionArray.size != 0;
}
