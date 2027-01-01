// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400414d0  shared/tesforms/character/BGSBodyPartData.h:75
struct ValueOwner
{
    virtual ~ValueOwner();
    virtual float GetActorValue(void* info);
};

struct Actor
{
    uint8_t unk00[0x58];
    ValueOwner values;
};

class ActorValueInfo;
struct BGSBodyPart
{
    uint8_t unk000[0x100];
    ActorValueInfo* Data_pActorValue;
};

struct ResultList
{
    void* pScrapHeap;
    void* pBuffer;
    uint8_t unk10[8];
    uint32_t iSize;
};

void DoUpdate_BSScrapArray(ResultList* list, void* source, BGSBodyPart* item, float value);

struct SlotVisitor
{
    Actor** pactor;
    bool* abForce;
    ResultList* modData;
    void** pactorRoot;
};

struct BGSBodyPartData
{
    uint8_t unk00[0x58];
    BGSBodyPart* pPartArray[26];

    void BGSBodyPartData_ForEachPart_lambda_efe74f4e(SlotVisitor& visitor);
};

void BGSBodyPartData::BGSBodyPartData_ForEachPart_lambda_efe74f4e(SlotVisitor& arFunctor)
{
    for (int i = 0; i < 26; ++i)
    {
        BGSBodyPart* item = pPartArray[i];
        if (item && item->Data_pActorValue)
        {
            float value = (*arFunctor.pactor)->values.GetActorValue(item->Data_pActorValue);
            if (value < 100.0f || *arFunctor.abForce)
            {
                DoUpdate_BSScrapArray(arFunctor.modData, *arFunctor.pactorRoot, item, value);
                if (arFunctor.modData->pBuffer)
                    arFunctor.modData->iSize = 0;
            }
        }
    }
}
