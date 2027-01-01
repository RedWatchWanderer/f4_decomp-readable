// Functions of game/interface/menus/RobotModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "enums/BSContainer.h"

// @f4 0x140bb0960  game/interface/menus/RobotModMenu.cpp:1482
namespace ns_RobotModMenu_lambda_544ecaf4_operator_call {
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual float GetValue();
};

struct ValueOwner {
    uint8_t unk00[0x58];
    TESObjectREFR source;
};

struct BSTTuple_unsigned_int_float {
    uint32_t First;
    float Second;
};

struct BSScrapArray_BSTTuple_unsigned_int_float {
    uint64_t pScrapHeap;
    BSTTuple_unsigned_int_float* pBuffer;
    uint64_t unk10;
    uint32_t iSize;
};

struct AccumulateContext {
    ValueOwner** sprobot;
    BSScrapArray_BSTTuple_unsigned_int_float* compareResistInfo;
};

struct ActorValue {
    uint8_t unk00[0x188];
    void* pPOISON_RESISTANCE;
    uint8_t unk190[0x170];
    void* pRAD_INGESTION_RESISTANCE;
    void* pRAD_EXPOSURE_RESISTANCE;
};

class TESForm;
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
uint32_t InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(TESForm* form);

// Adds the owner's current value to form's running total unless form is one of the three excluded singletons.
uint32_t RobotModMenu_lambda_544ecaf4_operator_call(AccumulateContext* context, TESForm* arInfo) {
    float resistVal = (*context->sprobot)->source.GetValue();
    if (arInfo != BSTSingletonImplicit_ActorValue_QInstance()->pPOISON_RESISTANCE && arInfo != BSTSingletonImplicit_ActorValue_QInstance()->pRAD_EXPOSURE_RESISTANCE && arInfo != BSTSingletonImplicit_ActorValue_QInstance()->pRAD_INGESTION_RESISTANCE && resistVal != 0.0f) {
        uint32_t resistIdx = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(arInfo);
        BSScrapArray_BSTTuple_unsigned_int_float* totals = context->compareResistInfo;
        uint32_t index = 0xffffffff;
        uint32_t size = totals->iSize;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (resistIdx == totals->pBuffer[i].First) {
                index = i;
            }
        }
        if (index != 0xffffffff) {
            totals->pBuffer[index].Second += resistVal;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_544ecaf4_operator_call

// @f4 0x140bb0f40  game/interface/menus/RobotModMenu.cpp:1737
namespace ns_RobotModMenu_lambda_5d7d6ba5_operator_call {
extern "C" __int64 BSTSingletonImplicit_ActorValue_QInstance();
extern "C" unsigned int InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(__int64 actorValue);

struct ModSlotEntry
{
    unsigned int id;
    float value;
};

struct RobotModManager
{
    uint8_t pad0[0x848];
    ModSlotEntry* entries;
    uint8_t pad850[0x8];
    unsigned int count;
};

int RobotModMenu_lambda_5d7d6ba5_operator_call(__int64* ctx, __int64 arInfo)
{
    __int64 owner = *ctx;
    __int64 obj = *(__int64*)owner;
    __int64 vt = *(__int64*)(obj + 0x58);
    float resistVal = ((float (*)(__int64))(*(__int64*)(vt + 8)))(obj + 0x58);

    if (arInfo != *(__int64*)(BSTSingletonImplicit_ActorValue_QInstance() + 0x188)
        && arInfo != *(__int64*)(BSTSingletonImplicit_ActorValue_QInstance() + 0x308)
        && arInfo != *(__int64*)(BSTSingletonImplicit_ActorValue_QInstance() + 0x300)
        && resistVal != 0.0f) {
        unsigned int resistIdx = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(arInfo);
        RobotModManager* manager = (RobotModManager*)ctx[1];
        unsigned int i = 0;
        unsigned int count = manager->count;
        unsigned int index = -1;

        if (count != 0) {
            do {
                if (index != -1)
                    break;
                if (resistIdx == manager->entries[i].id)
                    index = i;
                i++;
            } while (i < count);

            if (index != -1)
                manager->entries[index].value += resistVal;
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_5d7d6ba5_operator_call
