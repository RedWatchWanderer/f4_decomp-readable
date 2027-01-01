// Functions of shared/magic/EffectSettingCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/TESDataHandler.h"
#include "MemoryManager.h"

// @f4 0x140072d40  shared/magic/EffectSettingCollection.cpp:249
class ActorValueInfo;
namespace MagicSystem { enum CastingType { CONSTANT_EFFECT }; enum Delivery { SELF }; }
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, unsigned __int64, unsigned, bool);

class TESForm {
public:
    struct Table {
        void *base[0x3b];
        bool (*SetEditorID)(TESForm *, const char *);
        void *other[5];
        void (*SetFormID)(TESForm *, unsigned, bool);
    } *table;
};
class EffectSetting : public TESForm {
public:
    char baseData[0x68];
    unsigned data_iFlags;
    float data_fBaseCost;
    TESForm* data_pAssociatedForm;
    ActorValueInfo *data_pAssociatedSkill, *data_pResistVariable;
    char effectData[0x3c];
    float data_fSecondaryAVWeight;
    char archetypeData[8];
    ActorValueInfo *data_pPrimaryAV;
    char artData[0x10];
    MagicSystem::CastingType data_eCastingType;
    MagicSystem::Delivery data_eDelivery;
    ActorValueInfo *data_pSecondaryAV;
    char remaining[0xb0];
    EffectSetting();
    static void *operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern void EffectSetting_SetEffectName(EffectSetting *, const char *);
extern void EffectSetting_SetEffectArchetype(EffectSetting *, int);
extern bool TESDataHandler_AddFormToDataHandler(TESDataHandler *, TESForm *);
class EffectSettingCollection {
    static EffectSetting *CreateDefaultEffect(unsigned, const char *, const char *, ActorValueInfo *, float,
        ActorValueInfo *, ActorValueInfo *, float, unsigned, ActorValueInfo *, int, MagicSystem::CastingType, MagicSystem::Delivery);
};

// src: PC_PDB_2019 0x140072d40
EffectSetting *EffectSettingCollection::CreateDefaultEffect(unsigned aiFormID, const char *acEditorID,
    const char *apEffectName, ActorValueInfo *apAssociatedSkill, float afBaseCost,
    ActorValueInfo *apPrimaryAV, ActorValueInfo *apSecondaryAV, float afSecondaryAVWeight,
    unsigned aiFlags, ActorValueInfo *apResistVariable, int aiEffectArchetype,
    MagicSystem::CastingType aeCastingType, MagicSystem::Delivery aeDelivery) {
    if (TESForm_GetFormByNumericID(aiFormID))
        return 0;
    EffectSetting *psettings = new EffectSetting;
    psettings->table->SetFormID(psettings, aiFormID, true);
    psettings->table->SetEditorID(psettings, acEditorID);
    psettings->data_iFlags = aiFlags;
    EffectSetting_SetEffectName(psettings, apEffectName);
    psettings->data_fBaseCost = afBaseCost;
    psettings->data_pPrimaryAV = apPrimaryAV;
    psettings->data_pSecondaryAV = apSecondaryAV;
    psettings->data_fSecondaryAVWeight = apSecondaryAV ? afSecondaryAVWeight : 0.0f;
    psettings->data_pAssociatedSkill = apAssociatedSkill;
    psettings->data_pResistVariable = apResistVariable;
    EffectSetting_SetEffectArchetype(psettings, aiEffectArchetype);
    psettings->data_eCastingType = aeCastingType;
    psettings->data_eDelivery = aeDelivery;
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, psettings);
    return psettings;
}
