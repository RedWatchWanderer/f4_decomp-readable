// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1400414d0
namespace ns_BGSBodyPartData_ForEachPart_lambda_efe74f4e {
struct ValueOwner
{
    virtual ~ValueOwner();
    virtual float Unk01(void* info);
};

struct Subject
{
    uint8_t unk00[0x58];
    ValueOwner values;
};

struct SlotItem
{
    uint8_t unk000[0x100];
    void* info;
};

struct ResultList
{
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint32_t unk18;
};

void DoUpdate_BSScrapArray_ModDamageData_BSFadeNode_BGSBodyPart_float(ResultList* list, void* source, SlotItem* item, float value);

struct SlotVisitor
{
    Subject** subject;
    bool* force;
    ResultList* list;
    void** source;
};

struct SlotOwner
{
    uint8_t unk00[0x58];
    SlotItem* slots[26];

    void BGSBodyPartData_ForEachPart_lambda_efe74f4e(SlotVisitor& visitor);
};

void SlotOwner::BGSBodyPartData_ForEachPart_lambda_efe74f4e(SlotVisitor& visitor)
{
    for (int i = 0; i < 26; ++i)
    {
        SlotItem* item = slots[i];
        if (item && item->info)
        {
            float value = (*visitor.subject)->values.Unk01(item->info);
            if (value < 100.0f || *visitor.force)
            {
                DoUpdate_BSScrapArray_ModDamageData_BSFadeNode_BGSBodyPart_float(visitor.list, *visitor.source, item, value);
                if (visitor.list->unk08)
                    visitor.list->unk18 = 0;
            }
        }
    }
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_efe74f4e
