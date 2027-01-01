// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include <cmath>
#include "BSTSingletonImplicit.h"
#include "shared/TESObjectWEAP.h"
#include "shared/NiQuaternion.h"
#include "ActorValue.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTArrayIterator.h"
#include "NiPointer.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/Point3.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSConstructibleObject.h"
#include "types/TESValueForm.h"
#include "Actor.h"
#include "types/NiCamera.h"
#include "NiMatrix3.h"
#include "types/bhkWorld.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/BSContainer.h"
#include "ActorValueOwner.h"

// @f4 0x1401ee770  shared/misc/Workshop.cpp:15339
extern uint32_t Workshop_Budget_TriangleCount;
extern uint32_t Workshop_Budget_MaxTriangles;
extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_MaxDraws;

float Workshop_GetBudgetFraction()
{
    float ratio1 = (float)Workshop_Budget_TriangleCount / (float)Workshop_Budget_MaxTriangles;
    float ratio2 = (float)Workshop_Budget_DrawCount / (float)Workshop_Budget_MaxDraws;
    if (ratio2 <= ratio1)
        ratio2 = ratio1;
    float result = 1.0f;
    if (ratio2 < result)
        result = ratio2;
    return result;
}

// @f4 0x1401f3000  shared/misc/Workshop.cpp:6576
namespace ns_Workshop_IsResourceObject {
class ActorValueInfo;
class TESObjectREFR;

class TESBoundObject
{
public:
    int GetFormType() const { return cFormType; }

    uint8_t formData[0x1a];
    uint8_t cFormType;
};

class TESFurniture : public TESBoundObject
{
public:
    bool CanSleepOn();
};

class ActorValueOwner
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Slot008();
    virtual void Slot010();
    virtual void Slot018();
    virtual void Slot020();
    virtual void Slot028();
    virtual void Slot030();
    virtual void Slot038();
    virtual void Slot040();
    virtual void Slot048();
    virtual void Slot050();
    virtual void Slot058();
    virtual void Slot060();
    virtual void Slot068();
    virtual void Slot070();
    virtual void Slot078();
    virtual void Slot080();
    virtual void Slot088();
    virtual void Slot090();
    virtual void Slot098();
    virtual void Slot0A0();
    virtual void Slot0A8();
    virtual void Slot0B0();
    virtual void Slot0B8();
    virtual void Slot0C0();
    virtual void Slot0C8();
    virtual void Slot0D0();
    virtual void Slot0D8();
    virtual void Slot0E0();
    virtual void Slot0E8();
    virtual void Slot0F0();
    virtual void Slot0F8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void Slot1E8();
    virtual void Slot1F0();
    virtual void Slot1F8();
    virtual void Slot200();
    virtual void Slot208();
    virtual void Slot210();
    virtual void Slot218();
    virtual void Slot220();
    virtual void Slot228();
    virtual void Slot230();
    virtual void Slot238();
    virtual void Slot240();
    virtual void Slot248();
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2A0();
    virtual void Slot2A8();
    virtual void Slot2B0();
    virtual void Slot2B8();
    virtual void Slot2C0();
    virtual void Slot2C8();
    virtual void Slot2D0();
    virtual void Slot2D8();
    virtual void Slot2E0();
    virtual void Slot2E8();
    virtual void Slot2F0();
    virtual void Slot2F8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3A0();
    virtual void Slot3A8();
    virtual void Slot3B0();
    virtual void Slot3B8();
    virtual void Slot3C0();
    virtual void Slot3C8();
    virtual void Slot3D0();
    virtual void Slot3D8();
    virtual void Slot3E0();
    virtual void Slot3E8();
    virtual void Slot3F0();
    virtual void Slot3F8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual void Slot460();
    virtual void Slot468();
    virtual void Slot470();
    virtual void Slot478();
    virtual void Slot480();
    virtual void Slot488();
    virtual void Slot490();
    virtual void Slot498();
    virtual void Slot4A0();
    virtual void Slot4A8();
    virtual void Slot4B0();
    virtual void Slot4B8();
    virtual void Slot4C0();
    virtual void Slot4C8();
    virtual void Slot4D0();
    virtual void Slot4D8();
    virtual void Slot4E0();
    virtual void Slot4E8();
    virtual void Slot4F0();
    virtual void Slot4F8();
    virtual void Slot500();
    virtual void Slot508();
    virtual void Slot510();
    virtual void Slot518();
    virtual void Slot520();
    virtual void Slot528();
    virtual void Slot530();
    virtual void Slot538();
    virtual void Slot540();
    virtual void Slot548();
    virtual void Slot550();
    virtual void Slot558();
    virtual void Slot560();
    virtual void Slot568();
    virtual void Slot570();
    virtual void Slot578();
    virtual void Slot580();
    virtual void Slot588();
    virtual void Slot590();
    virtual void Slot598();
    virtual void Slot5A0();
    virtual void Slot5A8();
    virtual void Slot5B0();
    virtual void Slot5B8();
    virtual void Slot5C0();
    virtual void Slot5C8();
    virtual void Slot5D0();
    virtual void Slot5D8();
    virtual void Slot5E0();
    virtual void Slot5E8();
    virtual void Slot5F0();
    virtual void Slot5F8();
    virtual bool IsDead(bool abOption);

    bool IsSpline() const;
    bool IsFurniture() const;
    int GetFormType() const { return cFormType; }
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    uint8_t formData[0x12];
    uint8_t cFormType;
    uint8_t handleAndSinks[0x3d];
    ActorValueOwner kActorValues;
    uint8_t eventSourceAndCell[0x80];
    TESBoundObject* pObjectReference;
};

class Actor : public TESObjectREFR
{
public:
    bool IsImmobile() const;
};

extern ActorValueInfo* Workshop_WorkshopResourceObjectAV_pForm;

namespace Workshop
{

bool IsMannequin(const TESObjectREFR* apRefr);
bool IsResourceObject(TESObjectREFR& arRefr);

inline Actor* AsActor(TESObjectREFR& arRefr)
{
    return arRefr.GetFormType() == 0x41 ? static_cast<Actor*>(&arRefr) : 0;
}

// src: PC_PDB_2019 0x1401f3000
bool IsResourceObject(TESObjectREFR& arRefr)
{
    const int formType = arRefr.GetObjectReference()->GetFormType();
    if (!arRefr.IsSpline())
    {
        switch (formType)
        {
        case 0x20:
        case 0x22:
        case 0x24:
            break;
        default:
        {
            TESFurniture* pfurniture = arRefr.IsFurniture() ? static_cast<TESFurniture*>(arRefr.GetObjectReference()) : 0;
            if ((pfurniture && pfurniture->CanSleepOn()) ||
                (AsActor(arRefr) && AsActor(arRefr)->IsImmobile() && !IsMannequin(&arRefr)) ||
                (AsActor(arRefr) && !arRefr.IsDead(true)))
            {
                return true;
            }
            ActorValueInfo* presourceObjectActorValue = Workshop_WorkshopResourceObjectAV_pForm;
            if (!presourceObjectActorValue || arRefr.kActorValues.GetBaseActorValue(*presourceObjectActorValue) != 0.0f)
                return true;
            break;
        }
        }
    }
    return false;
}

}
}   // namespace ns_Workshop_IsResourceObject

// @f4 0x1401f3100  shared/misc/Workshop.cpp:15193
namespace ns_Workshop_GetNavmeshLayer {
// addr: 0x1401f3100
// src: reasoned name

extern "C" void* CanBePowered_pForm;
extern "C" void* CanBePoweredAV_pForm;

struct CheckVtbl {
    void* pad000;
    bool (*check)(void* self, void* key, int mode);
};
struct ValueVtbl {
    void* pad000;
    float (*value)(void* self, void* key);
};
struct SubCheck { CheckVtbl* vtable; };
struct SubValue { ValueVtbl* vtable; };
struct TESObjectREFR {
    char pad000[0x50];
    SubCheck sub50;
    SubValue sub58;
};

bool Workshop_IsPowered(void* self);
int32_t BGSOpenCloseForm_GetOpenState(void* self);

struct Ret { bool value; };

Ret Workshop_GetNavmeshLayer(TESObjectREFR* apRef)
{
    Ret r = { false };
    if (apRef) {
        SubCheck* sub = &apRef->sub50;
        bool ok = sub->vtable->check(sub, CanBePowered_pForm, 0);
        if (!ok && CanBePoweredAV_pForm != 0) {
            SubValue* value = &apRef->sub58;
            ok = !(value->vtable->value(value, CanBePoweredAV_pForm) == 0.0f);
        }
        if (ok) {
            if (Workshop_IsPowered(apRef)) {
                r.value = true;
                return r;
            }
            return r;
        }
        int32_t eopenState = BGSOpenCloseForm_GetOpenState(apRef);
        if (eopenState == 0) return r;
        switch (eopenState) {
        case 1:
            r.value = true;
            return r;
        default:
            return r;
        }
    }
    return r;
}
}   // namespace ns_Workshop_GetNavmeshLayer

// @f4 0x1401f5820  shared/misc/Workshop.cpp:16594
namespace ns_Workshop_ShouldHideHappinessBar {
struct Callback
{
    virtual void unknown000();
    virtual float GetActorValue(void* value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* Workshop_WorkshopHideHappinessBarAVObject_pForm;

bool Workshop_ShouldHideHappinessBar(TESObjectREFR& arWorkshop)
{
    void* pav = Workshop_WorkshopHideHappinessBarAVObject_pForm;
    if (pav != NULL)
    {
        if (arWorkshop.unknown058.GetActorValue(pav) != 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_ShouldHideHappinessBar

// @f4 0x1401f6290  shared/misc/Workshop.cpp:6519
namespace ns_Workshop_CanProduce {
class ActorValueInfo;
class TESBoundObject;
class TESObjectREFR;

void* TESObjectREFR_GetOriginalObjectReference(const void*);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
};

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword*, bool) const;
};

class TESObjectREFR {
private:
    struct VirtualFunctions {
        void* preceding[192];
        bool (*IsDead)(const TESObjectREFR*, bool);
    };

    const VirtualFunctions* functions;
    char precedingFormType[0x12];

public:
    enum { kActor = 0x41 };
    uint8_t cFormType;

private:
    char precedingKeywordForm[0x35];

public:
    IKeywordFormBase keywords;
    ActorValueOwner actorValues;

private:
    char precedingBaseObject[0x80];

public:
    TESBoundObject* data_pObjectReference;

private:
    char precedingExtraList[0x18];

public:
    ExtraDataList* spExtraList;

    bool IsDead(bool checkPending) const { return functions->IsDead(this, checkPending); }
    bool IsFurniture() const;
    TESBoundObject* GetBaseObject() const
    {
        const TESObjectREFR* actor = cFormType == kActor ? this : nullptr;
        if (actor) {
            return static_cast<TESBoundObject*>(TESObjectREFR_GetOriginalObjectReference(this));
        }
        return data_pObjectReference;
    }
    BSExtraData* GetExtraData(uint8_t) const;
};

class TESFurniture {
public:
    bool CanSleepOn();
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
private:
    char precedingPowerRequired[0x350];

public:
    ActorValueInfo* powerRequired;

private:
    char precedingBed[0x18];

public:
    ActorValueInfo* bed;
};

namespace PowerUtils {
class PowerGrid;
bool ItemInterruptsPower(TESObjectREFR&);
}

extern "C" BGSKeyword* WorkShopObject_DO_pForm;
extern "C" BGSKeyword* CanBePowered_pForm;
extern "C" ActorValueInfo* CanBePoweredAV_pForm;
extern "C" BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

void* ResolveType41FormFromExtraData(const void*);

namespace Workshop {
class ExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR&);
};

bool ItemNeedsRepair(const TESObjectREFR*);
bool IsPowered(TESObjectREFR&);

// src: PC_PDB_2019 0x1401f6290
bool CanProduce(TESObjectREFR& arRefr)
{
    bool canSupplyResources;
    bool canProduce = !ItemNeedsRepair(&arRefr);
    if (canProduce && arRefr.keywords.HasKeyword(WorkShopObject_DO_pForm, nullptr)) {
        const TESObjectREFR* actor = static_cast<const TESObjectREFR*>(ResolveType41FormFromExtraData(arRefr.spExtraList));
        canProduce = actor && !actor->IsDead(false);
    }

    bool requiresPower = arRefr.keywords.HasKeyword(CanBePowered_pForm, nullptr);
    if (!requiresPower && CanBePoweredAV_pForm) {
        requiresPower = arRefr.actorValues.GetActorValue(*CanBePoweredAV_pForm) != 0.0f;
    }

    if (!(canProduce && (!requiresPower || IsPowered(arRefr)))) {
        if (!requiresPower) {
            return false;
        }
        const ActorValueInfo& powerRequired = *ActorValue::QInstance().powerRequired;
        if (arRefr.actorValues.GetBaseActorValue(powerRequired) != 0.0f) {
            return false;
        }
        TESObjectREFR* pworkshop = arRefr.spExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
        if (!pworkshop) {
            return false;
        }
        const uint8_t kWorkshopExtraData = 0xbf;
        ExtraData* pworkbenchExtra = reinterpret_cast<ExtraData*>(pworkshop->GetExtraData(kWorkshopExtraData));
        if (!pworkbenchExtra || !pworkbenchExtra->GetPowerGrid(arRefr) || ItemNeedsRepair(&arRefr)) {
            return false;
        }
    }
    if (PowerUtils::ItemInterruptsPower(arRefr)) {
        return false;
    }
    if (arRefr.IsFurniture()) {
        TESFurniture* pfurniture = reinterpret_cast<TESFurniture*>(arRefr.GetBaseObject());
        if (pfurniture && pfurniture->CanSleepOn()) {
            const ActorValueInfo& currentBed = *ActorValue::QInstance().bed;
            const ActorValueInfo& baseBed = *ActorValue::QInstance().bed;
            const float current = arRefr.actorValues.GetActorValue(currentBed);
            const float base = arRefr.actorValues.GetBaseActorValue(baseBed);
            canSupplyResources = current >= base;
        } else {
            canSupplyResources = true;
        }
    } else {
        canSupplyResources = true;
    }
    return canSupplyResources;

    return false;
}
}
}   // namespace ns_Workshop_CanProduce

// @f4 0x1401f6490  shared/misc/Workshop.cpp:6740
namespace ns_Workshop_GetWorkshopResourceDamage {
// src: PC_PDB_2019 0x1401f6490

class ActorValueInfo;

struct ActorValueOwner
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
};

struct ResourceDamageVisitor
{
    float* fresult;
    const ActorValueInfo* arResource;
};

struct TESObjectREFR
{
    void* formVtable;                        // +0x00 TESForm
    void* SourceFiles;                       // +0x08
    uint32_t iFormFlags;                      // +0x10
    uint32_t iFormID;                         // +0x14
    uint16_t sInGameFormFlags;                // +0x18
    uint8_t cFormType;                        // +0x1a
    void* handleRefVtable;                   // +0x20
    uint32_t m_uiRefCount;                 // +0x28
    void* activateEventSinkVtable;           // +0x30
    void* deathEventSinkVtable;              // +0x38
    void* stopHitEventSinkVtable;            // +0x40
    void* moveEventSinkVtable;               // +0x48
    void* animGraphHolderVtable;             // +0x50
    ActorValueOwner actorValues;   // +0x58
    uint8_t referenceState[0xa0];            // +0x60
    void* spExtraList;                         // +0x100
};

extern void* Workshop_WorkshopItemKeyword_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_cd295c8a(void* apExtraList, ResourceDamageVisitor* apVisitor, void* apKeyword);

// Sums the damage recorded against arResource on the workshop's linked objects.
float Workshop_GetWorkshopResourceDamage(TESObjectREFR& arWorkshop, const ActorValueInfo& arResource)
{
    float fresult = 0.0f;
    if (arWorkshop.actorValues.GetBaseActorValue(arResource) != 0.0f)
    {
        ResourceDamageVisitor visitor;
        visitor.fresult = &fresult;
        visitor.arResource = &arResource;
        ExtraDataList_ForEachLinkedRefChild_lambda_cd295c8a(arWorkshop.spExtraList, &visitor, Workshop_WorkshopItemKeyword_pForm);
    }
    return fresult;
}
}   // namespace ns_Workshop_GetWorkshopResourceDamage

// @f4 0x1401fb000  shared/misc/Workshop.cpp:184
// src: PDB 1.10.155 name Workshop::AdjustComponentCount.
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;

// src: the setting is named fWorkshopRepairComponentMult.
unsigned int Workshop_AdjustComponentCount(bool abRepair, unsigned int auiCount)
{
    if (abRepair) {
        float scaled = auiCount * Workshop_fWorkshopRepairComponentMult_uValue_str;
        auiCount = static_cast<unsigned int>(scaled < 1.0f ? 1.0f : scaled);
    }
    return auiCount;
}

// @f4 0x1401fc140  shared/misc/Workshop.cpp:2014
namespace ns_PowerUtils_ItemIsPowerReceiver {
struct ActorValue;

extern unsigned __int64 CanBePowered_pForm;  // CanBePowered
extern unsigned __int64 CanBePoweredAV_pForm;  // CanBePoweredAV
extern unsigned __int64 PowerUtils_PowerConnectionKeyword_pForm;  // PowerConnectionKeyword

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

struct ActorValue  // src: PDB 1.10.155
{
    unsigned char pad0[0x348];
    ActorValue* pPOWER_RADIATION;
    unsigned char pad1[0x3F8 - 0x350];
    ActorValue* pWORKSHOP_SNAP_TRANSMITS_POWER;
    ActorValue* pWORKSHOP_POWER_CONNECTION;
};

struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apArgument);  // src: PDB 1.10.155
};

struct ActorValueOwner  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual float GetActorValue(const ActorValue* apValue);  // src: PDB 1.10.155
    virtual void slot2();
    virtual float GetBaseActorValue(const ActorValue* apValue);  // src: PDB 1.10.155
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad[0x50];
    IKeywordFormBase keywordForm;
    ActorValueOwner actorValueOwner;
};

// PowerUtils::ItemIsPowerReceiver  // src: PDB 1.10.155
bool __fastcall PowerUtils_ItemIsPowerReceiver(TESObjectREFR* arRefr)
{
    IKeywordFormBase* keywords = &arRefr->keywordForm;

    if (keywords->HasKeyword(reinterpret_cast<BGSKeyword*>(CanBePowered_pForm), nullptr)
        || (CanBePoweredAV_pForm != 0
            && arRefr->actorValueOwner.GetActorValue(
                   reinterpret_cast<ActorValue*>(CanBePoweredAV_pForm)) != 0.0f))
    {
        ActorValue* powerValues = BSTSingletonImplicit_ActorValue_QInstance();
        if (arRefr->actorValueOwner.GetActorValue(powerValues->pWORKSHOP_POWER_CONNECTION) == 0.0f
            && !keywords->HasKeyword(reinterpret_cast<BGSKeyword*>(PowerUtils_PowerConnectionKeyword_pForm), nullptr))
        {
            ActorValue* radiationValues = BSTSingletonImplicit_ActorValue_QInstance();
            if (arRefr->actorValueOwner.GetBaseActorValue(radiationValues->pPOWER_RADIATION) <= 0.0f)
            {
                ActorValue* transmitValues = BSTSingletonImplicit_ActorValue_QInstance();
                if (arRefr->actorValueOwner.GetActorValue(
                        transmitValues->pWORKSHOP_SNAP_TRANSMITS_POWER) == 0.0f)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_PowerUtils_ItemIsPowerReceiver

// @f4 0x1401fc320  shared/misc/Workshop.cpp:2004
namespace ns_PowerUtils_TransmitsPowerWhenSnapped {
extern void *BSTSingletonImplicit_ActorValue_QInstance();

// src: reasoned test of a virtual scalar for the active registry property.
bool HasNonzeroRegistryScalar(void *arItem) {
  void *registry = BSTSingletonImplicit_ActorValue_QInstance();
  void *property = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(registry) + 0x3F8);
  void *component = static_cast<uint8_t *>(arItem) + 0x58;
  float value = reinterpret_cast<ActorValueOwner*>(component)->GetActorValue(*reinterpret_cast<const ActorValueInfo*>(property));
  if (value != 0.0f)
    return true;
  return false;
}
}   // namespace ns_PowerUtils_TransmitsPowerWhenSnapped

// @f4 0x1401fc400  shared/misc/Workshop.cpp:460
namespace ns_RewardWorkshopExperience {
// src: reasoned name unknown; kept as the placeholder.




extern Actor* pPlayer;
extern float fWorkshopExperienceMult_uValue_str;
extern float fWorkshopExperienceBase_uValue_str;
extern float fWorkshopExperienceMax_uValue_str;

// Gives the player experience for building a workshop object, scaled by its value and capped.
void RewardWorkshopExperience(BGSConstructibleObject& arObject)
{
    float fMult = fWorkshopExperienceMult_uValue_str;
    float fBase = fWorkshopExperienceBase_uValue_str;
    float fExperience = floorf((float)TESValueForm::GetFormValue(&arObject, 0) * fMult + fBase);
    float fxp = 0.0f;
    if (fExperience >= 0.0f)
        fxp = fExperience;
    float fCap = fWorkshopExperienceMax_uValue_str;
    if (fxp >= fCap)
        fxp = fCap;
    pPlayer->RewardExperience(fxp, false, 0, 0);
}
}   // namespace ns_RewardWorkshopExperience

// @f4 0x1401ff200  shared/misc/Workshop.cpp:1153
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_Workshop_lambda_5a6045c1_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1401ff200 (function name and parameter)
// src: PDB 1.10.155 (class, struct, enum, member, method and parameter names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (base, the conversion to __m128, the constructor from __m128, the operators and SqrLength; the size, 0x10)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator-(const NiPoint3A& pt) const;
    NiPoint3A& operator+=(const NiPoint3A& pt);

    float SqrLength() const;
};

// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        NiPoint3A result;
        result.x = pt.x * m_pEntry[0].m_pt[0] + pt.y * m_pEntry[1].m_pt[0] + pt.z * m_pEntry[2].m_pt[0];
        result.y = pt.x * m_pEntry[0].m_pt[1] + pt.y * m_pEntry[1].m_pt[1] + pt.z * m_pEntry[2].m_pt[1];
        result.z = pt.x * m_pEntry[0].m_pt[2] + pt.y * m_pEntry[1].m_pt[2] + pt.z * m_pEntry[2].m_pt[2];
        return result;
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members and the point product)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const
    {
        return (m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
    }

    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3c
};


namespace BSConnectPoint
{
// src: PDB 1.10.155 (base and members; the size, 0x38)
class Parent : public BSIntrusiveRefCounted
{
public:
    BSFixedString ParentName;  // 08
    BSFixedString Name;        // 10
    NiQuaternion Rot;          // 18
    NiPoint3 Pos;              // 28
    float fScale;              // 34
};
}

// src: PDB 1.10.155 (struct BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member and the assignment's parameter)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);

    T* pPtr;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

namespace
{
// src: PDB 1.10.155 (enumeration, the enumerators)
enum SnappedReferencePointStatusEnum
{
    SRPS_NO_REFERENCE = 0,
    SRPS_NO_SNAP_POINT = 1,
    SRPS_SNAP_POINT_FOUND = 2,
    SRPS_NON_REFERENCE_HIT = 3,
    SRPS_COUNT = 4
};

// src: PDB 1.10.155 (members; the size, 0x10)
struct SnappedReferencePointStatus
{
    SnappedReferencePointStatusEnum Status;                                                                 // 00
    uint8_t unknown004[0x4];
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spFoundSnapPoint;  // 08
};

// src: PC_PDB_2019 0x1401fc4e0
bool IsValidSnapPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspItemConnectPoint);

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside `anonymous namespace'::GetSnappedReference: its captures in their order and its call operator)
class lambda_5a6045c16f6fe1a592ed05ef81bcbebb
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspItemSnapPoint) const;

    const NiTransform& detectRefTransf;
    const NiPoint3& arConnectPointWS;
    SnappedReferencePointStatus& arStatus;
};
}

// src: PDB 1.10.155 0x1401ff200 (the lambda's call operator)
BSContainer::ForEachResult lambda_5a6045c16f6fe1a592ed05ef81bcbebb::operator()(
    const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspItemSnapPoint) const
{
    if (IsValidSnapPoint(arspItemSnapPoint))
    {
        NiPoint3 kConnectPointWS = detectRefTransf * arspItemSnapPoint.pPtr->Pos;  // Q14: the transformed snap point, kept for the bytes (the PDB lists no such local); 345 B with it, 379 B without
        NiPoint3 delta = kConnectPointWS - arConnectPointWS;  // Q14: the difference to the connect point, kept for the bytes (the PDB lists no such local); 345 B with it, 372 B without
        if (delta.Dot(delta) < 4.0f)
        {
            arStatus.Status = SRPS_SNAP_POINT_FOUND;
            arStatus.spFoundSnapPoint = arspItemSnapPoint;
        }
    }

    return arStatus.Status == SRPS_SNAP_POINT_FOUND ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_5a6045c1_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1401ff910  shared/misc/Workshop.cpp:1251
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_Workshop_lambda_251b328c_operator_call {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

static inline NiMatrix3 product(const NiMatrix3& left, const NiMatrix3& right)
{
    NiMatrix3 result;
    const AxisValue xAxis = _mm_load_ps(left.m_pEntry[0].m_pt);
#ifdef __clang__
    const AxisValue yAxis = _mm_load_ps(left.m_pEntry[1].m_pt);
#else
    const __m128 yAxis = _mm_load_ps(left.m_pEntry[1].m_pt);
#endif
    const AxisValue zAxis = _mm_load_ps(left.m_pEntry[2].m_pt);
    const AxisValue first = _mm_load_ps(right.m_pEntry[0].m_pt);
    const AxisValue second = _mm_load_ps(right.m_pEntry[1].m_pt);
    const AxisValue& firstX = first.splat<0>();
    const AxisValue& firstY = first.splat<1>();
    const AxisValue col0 = (firstY * yAxis + firstX * xAxis) + first.splat<2>() * zAxis;
    _mm_store_ps(result.m_pEntry[0].m_pt, col0);

    const AxisValue& secondX = second.splat<0>();
    const AxisValue& secondY = second.splat<1>();
    const AxisValue& secondYProduct = secondY * yAxis;
    const AxisValue& secondZ = second.splat<2>();
    const AxisValue col1 = (secondYProduct + secondX * xAxis) + secondZ * zAxis;
    _mm_store_ps(result.m_pEntry[1].m_pt, col1);

    const AxisValue third = _mm_load_ps(right.m_pEntry[2].m_pt);
    const AxisValue col2 = (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis;
    _mm_store_ps(result.m_pEntry[2].m_pt, col2);

    return result;
}


class NiAVObject
{
  public:
    char objectAndLocalTransform[0x70];
    NiTransform world;
};

// Get3D occupies slot 140 on the reference's primary virtual table.
struct ReferenceTable
{
    void (*other[140])();
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

struct SnapPoint
{
    char objectHeader[0x10];
    BSFixedString Name;
    NiQuaternion Rot;
    NiPoint3 Pos;
};

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

extern bool ConnectPointNamesMatch(class BSFixedString const* apParentName, class BSFixedString const* apChildName);
extern class TESObjectREFR* GetSnappedReference_Workshop(class TESObjectREFR const& arRefr,
                                          class NiPoint3 const& arConnectPointWS,
                                          class bhkWorld const& arPhysicsWorld, float aRadius);

extern const float DEG_180_Workshop;
extern const float real_3c23d70a;

struct lambda_251b328ca0810e9aa5057e781d3511e9
{
    TESObjectREFR* arTarget;
    TESObjectREFR* const* apSnappedItem;
    SnapPoint* const* arspSnappedToPoint;
    bool* bfoundTargetPoint;
    SnapPoint* const* arspItemSnapPoint;
    int* uiMatchingPoints;
    const NiMatrix3* ktargetRotateM;
    const NiPoint3* kitemRotate;
    bool* bresult;
    const float* fradiusSquared;
    bhkWorld* const* pphysicsWorld;
    int* uiRejectedPoints;
    // The argument holds one pointer, read through the incoming reference.
    BSContainer::ForEachResult operator()(SnapPoint* const& arspTargetSnapPoint) const;
};

// src: PC_PDB_2019 0x1401ff910
BSContainer::ForEachResult lambda_251b328ca0810e9aa5057e781d3511e9::operator()(
    SnapPoint* const& arspTargetSnapPoint) const
{
    if (arTarget == *apSnappedItem && arspTargetSnapPoint == *arspSnappedToPoint)
    {
        *bfoundTargetPoint = true;
    }
    else if (ConnectPointNamesMatch(&(*arspItemSnapPoint)->Name, &arspTargetSnapPoint->Name))
    {
        ++*uiMatchingPoints;
        const SnapPoint* item = *arspItemSnapPoint;
        const NiPoint3& targetPoint = arspTargetSnapPoint->Pos;
        NiPoint3 diff = item->Pos - targetPoint;
        const ReferenceTable* table = *reinterpret_cast<const ReferenceTable* const*>(arTarget);
        const NiTransform& world = table->Get3D(arTarget)->world;
        __declspec(align(16)) NiPoint3A translate;
        translate.x = world.m_Translate.x;
        translate.y = world.m_Translate.y;
        translate.z = world.m_Translate.z;
        const float py = targetPoint.y, px = targetPoint.x, pz = targetPoint.z;
        __declspec(align(16)) NiPoint3A rotated;
        rotated.x = px * world.m_Rotate.m_pEntry[0].m_pt[0] + py * world.m_Rotate.m_pEntry[1].m_pt[0] +
                    pz * world.m_Rotate.m_pEntry[2].m_pt[0];
        rotated.y = px * world.m_Rotate.m_pEntry[0].m_pt[1] + py * world.m_Rotate.m_pEntry[1].m_pt[1] +
                    pz * world.m_Rotate.m_pEntry[2].m_pt[1];
        rotated.z = px * world.m_Rotate.m_pEntry[0].m_pt[2] + py * world.m_Rotate.m_pEntry[1].m_pt[2] +
                    pz * world.m_Rotate.m_pEntry[2].m_pt[2];
        translate += NiPoint3A(_mm_mul_ps(_mm_set1_ps(world.m_fScale), _mm_load_ps(&rotated.x)));
        __m128 ws = _mm_load_ps(&translate.x);
        NiPoint3 targetPointWS;
        targetPointWS.x = _mm_cvtss_f32(ws);
        targetPointWS.y = _mm_cvtss_f32(_mm_shuffle_ps(ws, ws, 0x55));
        targetPointWS.z = _mm_cvtss_f32(_mm_shuffle_ps(ws, ws, 0xaa));
        NiMatrix3 targetPointRotLS;
        arspTargetSnapPoint->Rot.ToRotation(targetPointRotLS);
        {
            NiMatrix3 targetPointRotateWS;
            const AxisValue first = _mm_load_ps(targetPointRotLS.m_pEntry[0].m_pt);
            const AxisValue xAxis = _mm_load_ps(ktargetRotateM->m_pEntry[0].m_pt);
            const AxisValue yAxis = _mm_load_ps(ktargetRotateM->m_pEntry[1].m_pt);
            const AxisValue zAxis = _mm_load_ps(ktargetRotateM->m_pEntry[2].m_pt);
            const AxisValue second = _mm_load_ps(targetPointRotLS.m_pEntry[1].m_pt);
            const AxisValue& firstY = first.splat<1>();
            const AxisValue& firstX = first.splat<0>();
            const AxisValue& firstZ = first.splat<2>();
            const AxisValue col0 = (firstX * xAxis + firstY * yAxis) + firstZ * zAxis;
            _mm_store_ps(targetPointRotateWS.m_pEntry[0].m_pt, col0);

            const AxisValue third = _mm_load_ps(targetPointRotLS.m_pEntry[2].m_pt);
            const AxisValue col1 = (second.splat<0>() * xAxis + second.splat<1>() * yAxis) + second.splat<2>() * zAxis;
            _mm_store_ps(targetPointRotateWS.m_pEntry[1].m_pt, col1);

            const AxisValue& thirdY = third.splat<1>();
            const AxisValue& thirdX = third.splat<0>();
            const AxisValue& thirdZ = third.splat<2>();
            const AxisValue col2 = (thirdX * xAxis + thirdY * yAxis) + thirdZ * zAxis;
            _mm_store_ps(targetPointRotateWS.m_pEntry[2].m_pt, col2);

            _mm_store_ps(targetPointRotLS.m_pEntry[0].m_pt, _mm_load_ps(targetPointRotateWS.m_pEntry[0].m_pt));
            _mm_store_ps(targetPointRotLS.m_pEntry[1].m_pt, _mm_load_ps(targetPointRotateWS.m_pEntry[1].m_pt));
            _mm_store_ps(targetPointRotLS.m_pEntry[2].m_pt, _mm_load_ps(targetPointRotateWS.m_pEntry[2].m_pt));
        }
        NiMatrix3 itemRotInv;
        targetPointRotLS.Inverse(itemRotInv);
        NiMatrix3 diffRot;
        diffRot = product(itemRotInv, *ktargetRotateM);
        NiPoint3 eulerDiff;
        diffRot.ToEulerAnglesZXY(eulerDiff.z, eulerDiff.x, eulerDiff.y);
        *bresult = diff.Dot(diff) <= *fradiusSquared &&
                   fabsf(eulerDiff.z - DEG_180_Workshop - kitemRotate->z) < real_3c23d70a &&
                   !GetSnappedReference_Workshop(*arTarget, targetPointWS, **pphysicsWorld, 4.0f);
        if (!*bresult)
            ++*uiRejectedPoints;
    }
    return *bresult ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_251b328c_operator_call
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x1401ffdb0  shared/misc/Workshop.cpp:1326
namespace ns_Workshop_lambda_0c7c8bb8_operator_call {
extern "C" float Workshop_fWorkshopRepairComponentMult_uValue_str;

class TESBoundObject : public TESForm {};
class BGSComponent : public TESForm {};

class TESObjectREFR
{
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    unsigned int GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

struct lambda_0c7c8bb89cd00506b9e868a4b338ae87
{
    const bool& abRepair;
    TESObjectREFR* const& inventory;
    unsigned char& bhasAll;
    unsigned int& uiminimumBuildCount;

    unsigned int operator()(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x1401ffdb0
unsigned int lambda_0c7c8bb89cd00506b9e868a4b338ae87::operator()(TESForm* apForm, unsigned int auiCount) const
{
    unsigned int uiadjustedCount;
    if (abRepair) {
        float minimum = 1.0f;
        float scaledCount = static_cast<float>(auiCount) * Workshop_fWorkshopRepairComponentMult_uValue_str;
        if (scaledCount >= minimum)
            minimum = scaledCount;
        uiadjustedCount = static_cast<unsigned int>(minimum);
    } else {
        uiadjustedCount = auiCount;
    }

    const unsigned int unavailable = 0;
    if (apForm && uiadjustedCount) {
        unsigned int uihas = unavailable;
        if (apForm->IsBoundObject()) {
            TESObjectREFR* container = inventory;
            uihas = container->GetInventoryObjectCount(static_cast<TESBoundObject*>(apForm));
        }
        const unsigned char componentFormType = 8;
        if (apForm->cFormType == componentFormType)
            uihas += inventory->GetComponentItemCount(static_cast<BGSComponent*>(apForm), true);

        if (uihas < uiadjustedCount) {
            bhasAll = static_cast<unsigned char>(unavailable);
        } else {
            const float ratio = static_cast<float>(uihas) / static_cast<float>(uiadjustedCount);
            unsigned int affordable = static_cast<unsigned int>(floorf(ratio));
            if (uiminimumBuildCount < affordable)
                affordable = uiminimumBuildCount;
            uiminimumBuildCount = affordable;
        }
    }
    return bhasAll != unavailable;
}
}   // namespace ns_Workshop_lambda_0c7c8bb8_operator_call

// @f4 0x1401fff50  shared/misc/Workshop.cpp:1446
extern float fWorkshopWireMaxLength_uValue_str;
extern float fWorkshopSplineMaxSlack_uValue_str;
extern float fWorkshopSplineMinSlack_uValue_str;

float SplineUtils_GetSplineSlack(float afLengthSquared)
{
    float fmaxLength = fWorkshopWireMaxLength_uValue_str * fWorkshopWireMaxLength_uValue_str;
    float fcurrentLength = afLengthSquared;
    if (!(afLengthSquared < fmaxLength))
        fcurrentLength = fmaxLength;
    float f;
    if (fmaxLength != 0.0f)
        f = 1.0f - (fmaxLength - fcurrentLength) / fmaxLength;
    else
        f = 1.0f;
    return (fWorkshopSplineMaxSlack_uValue_str - fWorkshopSplineMinSlack_uValue_str) * f + fWorkshopSplineMinSlack_uValue_str;
}

// @f4 0x140200590  shared/misc/Workshop.cpp:1576
namespace ns_Workshop_lambda_7cb17451_operator_call {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct __declspec(align(16)) MarkerVector : NiPoint3 {
  MarkerVector(float a, float b, float c) : NiPoint3(a, b, c) {}
  MarkerVector(const NiPoint3 &p) : NiPoint3(p.x, p.y, p.z) {}
  MarkerVector(__m128 v) { _mm_store_ps(&x, v); }
  MarkerVector operator+(const MarkerVector &p) const {
    return _mm_add_ps(packed(), p.packed());
  }
  MarkerVector operator*(float a) const {
    return _mm_mul_ps(packed(), _mm_set1_ps(a));
  }
  __m128 packed() const { return _mm_load_ps(&x); }
};
struct __declspec(align(16)) NiMatrix3 {
  float m_pEntry[3][4];
  MarkerVector operator*(const NiPoint3 &v) const {
    return MarkerVector(
        v.x * m_pEntry[0][0] + v.y * m_pEntry[1][0] + v.z * m_pEntry[2][0],
        v.x * m_pEntry[0][1] + v.y * m_pEntry[1][1] + v.z * m_pEntry[2][1],
        v.x * m_pEntry[0][2] + v.y * m_pEntry[1][2] + v.z * m_pEntry[2][2]);
  }
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiPoint3 apply(const NiPoint3 &v) const {
    return (m_Rotate * v) * m_fScale + MarkerVector(m_Translate);
  }
  MarkerVector NiTransform_operator_mul_NiPoint3(const NiPoint3 &) const;
};
struct NiNode {
  char sceneState[0x70];
  NiTransform m_kWorld;
};
struct SceneOwner;
struct SceneOwnerMethods {
  void *baseMethods[4];
  NiNode *(*getNode)(SceneOwner *);
};
struct SceneOwner {
  SceneOwnerMethods *methods;
};
struct TESObjectREFR {
  char formState[0x1a];
  unsigned char cFormType;
};
struct MarkerActor : TESObjectREFR {
  enum { FormType = 65 };
};
struct Marker {
  void *methods;
  void *ParentName;
  void *Name;
  float Rot[4];
  NiPoint3 Pos;
};
struct MarkerSearch {
  bool *arHasLinks;
  SceneOwner **owner;
  TESObjectREFR **apRef;
  NiTransform *transf;
  NiPoint3 *arContactPoint;
  float *closest;
  unsigned *aPreviousLinkType;
  bool *found;
  unsigned *arLinkType;
};
extern void *FixedStrings_strWorkshopPowerInputString;
extern void *FixedStrings_strWorkshopPowerOutputString;
extern void *FixedStrings_strWorkshopSnapPointString;
void *BSFixedString_QString(void **);
NiNode *BSConnectPoint_Parent_FindParent(Marker *, NiNode *, void *, NiNode *);
unsigned Workshop_lambda_7cb17451_operator_call(MarkerSearch *search, Marker *const &snapPoint) {
  unsigned linkType = snapPoint->Name == FixedStrings_strWorkshopPowerInputString   ? 1
                  : snapPoint->Name == FixedStrings_strWorkshopPowerOutputString ? 2
                                                  : 0;
  if (linkType || snapPoint->Name == FixedStrings_strWorkshopSnapPointString) {
    *search->arHasLinks = true;
    NiNode *proot = (*search->owner)->methods->getNode(*search->owner);
    TESObjectREFR *form = *search->apRef;
    MarkerActor *actor = form->cFormType == MarkerActor::FormType
                             ? static_cast<MarkerActor *>(form)
                             : 0;
    NiPoint3 snapLocationWS;
    if (actor && proot) {
      NiNode *parent =
          BSConnectPoint_Parent_FindParent(snapPoint, proot, BSFixedString_QString(&snapPoint->ParentName), 0);
      if (parent)
        snapLocationWS = parent->m_kWorld.NiTransform_operator_mul_NiPoint3(snapPoint->Pos);
    } else
      snapLocationWS = search->transf->apply(snapPoint->Pos);
    const NiPoint3 &point = *search->arContactPoint;
    float dx = point.x - snapLocationWS.x;
    float dy = point.y - snapLocationWS.y;
    float dz = point.z - snapLocationWS.z;
    float distance = dx * dx + dy * dy + dz * dz;
    if (distance < *search->closest &&
        (!linkType || linkType != *search->aPreviousLinkType)) {
      *search->found = true;
      *search->arLinkType = linkType;
      *search->closest = distance;
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_7cb17451_operator_call

// @f4 0x140200b50  shared/misc/Workshop.cpp:1753
namespace ns_SplineUtils_UpdateSpline_uint {
// Three-component vector.
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float SquaredLength() const { return x * x + y * y + z * z; }
};

struct Path;
struct SceneNode;
struct ProcessManager;
struct Linker;

// Reference placed between two path points.
class TESObjectREFR
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual bool AddChange(uint32_t flags);

    char unk08[0xf8];
    SceneNode* spExtraList;
};

extern float fWorkshopWireMaxLength_uValue_str; // longest span
extern float fWorkshopSplineMinSlack_uValue_str; // scale of a zero-length span
extern float fWorkshopSplineMaxSlack_uValue_str; // scale of the longest span
extern ProcessManager* TaskQueueInterface_pInstance;

void SplineUtils_GetSplineSnapPointLocation(Path* path, uint32_t index, NiPoint3* point);
void TESObjectREFR_SetLocationOnReference(TESObjectREFR* reference, const NiPoint3* position);
void ExtraDataList_SetBendableSplineInfo(SceneNode* node, void* unused, float* scale, NiPoint3* extent, void* data);
void TaskQueueInterface_QueueRebuildBendableSpline(ProcessManager* manager, TESObjectREFR* reference, bool update, void* data);
bool Workshop_CheckSplineIntersections(Linker* linker, TESObjectREFR* reference, Path* first, Path* second);
bool Workshop_IsSplineValid(TESObjectREFR* reference);

// Centres the reference between the two path points, scales it by the span length and links it.
bool SplineUtils_UpdateSpline(Linker* linker, TESObjectREFR& arSpline, Path* arEndpoint0, uint32_t aLinkType0, Path* arEndpoint1,
                   uint32_t aLinkType1)
{
    NiPoint3 endPos0;
    SplineUtils_GetSplineSnapPointLocation(arEndpoint0, aLinkType0, &endPos0);
    NiPoint3 endPos1;
    SplineUtils_GetSplineSnapPointLocation(arEndpoint1, aLinkType1, &endPos1);
    NiPoint3 splineLoc = (endPos0 + endPos1) * 0.5f;
    TESObjectREFR_SetLocationOnReference(&arSpline, &splineLoc);
    NiPoint3 delta = endPos1 - endPos0;
    NiPoint3 halfExtents3 = delta * 0.5f;
    float squaredLength = delta.SquaredLength();
    float squaredLimit = fWorkshopWireMaxLength_uValue_str * fWorkshopWireMaxLength_uValue_str;
    if (squaredLength >= squaredLimit)
        squaredLength = squaredLimit;
    float ratio = 1.0f;
    if (squaredLimit != 0.0f)
        ratio = 1.0f - (squaredLimit - squaredLength) / squaredLimit;
    float fslack = (fWorkshopSplineMaxSlack_uValue_str - fWorkshopSplineMinSlack_uValue_str) * ratio + fWorkshopSplineMinSlack_uValue_str;
    ExtraDataList_SetBendableSplineInfo(arSpline.spExtraList, 0, &fslack, &halfExtents3, 0);
    TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, &arSpline, true, 0);
    arSpline.AddChange(0x80000000);
    return !(linker && Workshop_CheckSplineIntersections(linker, &arSpline, arEndpoint0, arEndpoint1)) && Workshop_IsSplineValid(&arSpline);
}
}   // namespace ns_SplineUtils_UpdateSpline_uint

// @f4 0x140201150  shared/misc/Workshop.cpp:1957
namespace ns_PowerUtils_ItemCanBePowered {
struct Setting;
struct ConditionQuery
{
    virtual ~ConditionQuery();
    virtual bool Test(const Setting* setting, bool defaultValue);
};
struct FloatQuery
{
    virtual ~FloatQuery();
    virtual float GetActorValue(const Setting* setting);
};
struct TESObjectREFR
{
    uint8_t providerState[0x50];
    ConditionQuery condition;
    FloatQuery value;
};

extern Setting* CanBePowered_pForm;
extern Setting* CanBePoweredAV_pForm;

bool PowerUtils_ItemCanBePowered(TESObjectREFR* arRefr)
{
    bool result = arRefr->condition.Test(CanBePowered_pForm, false);
    if (!result && CanBePoweredAV_pForm)
    {
        if (arRefr->value.GetActorValue(CanBePoweredAV_pForm) != 0.0f)
            return true;
        return false;
    }
    return result;
}
}   // namespace ns_PowerUtils_ItemCanBePowered

// @f4 0x1402011b0  shared/misc/Workshop.cpp:1976
namespace ns_PowerUtils_ItemIsPowerConnection {
extern void* PowerUtils_PowerConnectionKeyword_pForm;

struct Stage0Probe {
    virtual void Slot0();
    virtual float GetFormComponentType(void* a);
};

struct Stage1Probe {
    virtual void Slot0();
    virtual bool GetFormComponentType(void* a, void* b);
};

struct ActorValue {
    char pad_000[0x400];
    void* pWORKSHOP_POWER_CONNECTION;
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

class TESObjectREFR {
public:
    char pad_000[0x50];
    Stage1Probe probe_50;
    Stage0Probe probe_58;

    bool PowerUtils_ItemIsPowerConnection();
};

bool TESObjectREFR::PowerUtils_ItemIsPowerConnection()
{
    ActorValue* owner = BSTSingletonImplicit_ActorValue_QInstance();
    float v = probe_58.GetFormComponentType(owner->pWORKSHOP_POWER_CONNECTION);
    if (v != 0.0f || probe_50.GetFormComponentType(PowerUtils_PowerConnectionKeyword_pForm, nullptr)) {
        return true;
    }
    return false;
}
}   // namespace ns_PowerUtils_ItemIsPowerConnection

// @f4 0x140202b50  shared/misc/Workshop.cpp:3009
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_Workshop_lambda_752d9629_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}



class TESObjectACTI
{
public:
    static bool IsSwitch(const TESForm* apForm);
};



template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes, unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    bool QContainsKeyImpl(const KeyType& arKey) const
    {
        const Node* pNode = pRoot;
        while (pNode)
        {
            unsigned int uiLow = 0;
            unsigned int uiHigh = pNode->uiUsedEntries;
            if (uiHigh > 0)
            {
                while (uiLow < uiHigh)
                {
                    unsigned int uiMid = (uiLow + uiHigh) / 2;
                    if (arKey <= pNode->Entries[uiMid].Elem)
                        uiHigh = uiMid;
                    else
                        uiLow = uiMid + 1;
                }
                if (uiHigh < pNode->uiUsedEntries && pNode->Entries[uiHigh].Elem == arKey)
                    return true;
            }
            pNode = pNode->pNodes[uiHigh];
        }
        return false;
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };

    bool GetIsElement(const T& arElem) const { return Map.QContainsKeyImpl(arElem); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

struct GateInputEntry
{
    TESObjectREFR* pSourceRef;
    float fPowerValue;
    uint32_t uiPadding;
    uint64_t uiConnectionData;
};


template <class T, class TAllocator>
BSTArrayIterator<T> begin(BSTArray<T, TAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}

template <class T, class TAllocator>
BSTArrayIterator<T> end(BSTArray<T, TAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class TAllocator>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arValue);

extern bool Workshop_lambda_26acf42a_operator_call(void* apContext, TESObjectREFR* apRef);

struct InterruptsPowerFunctor
{
    bool operator()(TESObjectREFR* apRef)
    {
        return Workshop_lambda_26acf42a_operator_call(this, apRef);
    }
};

// Evaluates a logic gate's inputs during Workshop power propagation and queues it if unfinished.
// src: PC_PDB_2019 0x140202b50
class lambda_752d96296264bc5b6a9f808d6546998f
{
public:
    BSContainer::ForEachResult operator()(TESObjectREFR* apGate, BSTArray<GateInputEntry, BSTArrayHeapAllocator>* apInputsA) const;

    BSTScrapSet<TESObjectREFR*>& processedNodeSet;
    InterruptsPowerFunctor& interruptsPowerFn;
    BSScrapArray<TESObjectREFR*>& nodeQueue;
    bool& repeatPass;
};

static inline bool IsLogicGate(TESObjectREFR* apRef)
{
    if (!apRef)
        return false;
    const ActorValueInfo* pLogicOp = ActorValue::QInstance().pLOGIC_OPERATION;
    return static_cast<int>(apRef->GetActorValue(*pLogicOp)) != 0;
}

static inline float GetLogicOutput(TESObjectREFR* apRef)
{
    const ActorValueInfo* pLogicOutput = ActorValue::QInstance().pLOGIC_OUTPUT;
    return apRef->GetActorValue(*pLogicOutput);
}

BSContainer::ForEachResult lambda_752d96296264bc5b6a9f808d6546998f::operator()(TESObjectREFR* apGate, BSTArray<GateInputEntry, BSTArrayHeapAllocator>* apInputsA) const
{
    unsigned int uiZeroInputCount = 0;
    unsigned int uiInputCount = 0;
    bool bHasNegativeInput = false;

    if (apGate && apInputsA && !processedNodeSet.GetIsElement(apGate))
    {
        if (GetLogicOutput(apGate) < 0.0f)
        {
            for (GateInputEntry& rInput : *apInputsA)
            {
                ++uiInputCount;
                if (rInput.fPowerValue < 0.0f)
                {
                    if (IsLogicGate(rInput.pSourceRef) || (TESObjectACTI::IsSwitch(rInput.pSourceRef) && interruptsPowerFn(rInput.pSourceRef)))
                        rInput.fPowerValue = 0.0f;
                    bHasNegativeInput = true;
                }
                if (rInput.fPowerValue == 0.0f)
                    ++uiZeroInputCount;
            }
            if (bHasNegativeInput && uiInputCount != uiZeroInputCount)
            {
                AddUnique(nodeQueue, apGate);
                repeatPass = true;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_752d9629_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140203400  shared/misc/Workshop.cpp:2576
namespace ns_Workshop_lambda_188a7328_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct Cls {
    uint8_t* foundConnector;
};

struct PowerUtils_GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};

extern "C" bool Workshop_lambda_188a7328_operator_call(Cls* self, PowerUtils_GridConnection* arGridConnection)
{
    uint8_t* p = self->foundConnector;
    *p = (arGridConnection->uiConnector != 0);
    if (*self->foundConnector == 0) {
        void* rdi = TESForm_GetFormByNumericID(arGridConnection->uiConnection);
        if (rdi != nullptr) {
            void* rax = BSTSingletonImplicit_ActorValue_QInstance();
            void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rdi) + 0x58);
            void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x3f8);
            float f = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(rdi) + 0x58, rdx);
            if (f != 0.0f) {
                *self->foundConnector = 1;
            }
        }
    }
    return *self->foundConnector == 0;
}
}   // namespace ns_Workshop_lambda_188a7328_operator_call

// @f4 0x1402038f0  shared/misc/Workshop.cpp:3791
namespace ns_PowerUtils_UpdateReferencePower {
extern unsigned char FixedStrings_strPowered[];
extern unsigned char FixedStrings_strUnpowered[];
extern unsigned __int64 CanBePowered_pForm;
extern unsigned __int64 CanBePoweredAV_pForm;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;

namespace
{
struct NiMatrix3
{
    float m[12];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct ActorValue
{
    char gap[0xd8];
    void* pHEALTH;
};

struct BSHandleRefObject
{
    virtual void Unused() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

struct IAnimationGraphManagerHolder
{
    virtual void Unused() {}
    virtual void NotifyAnimationGraphImpl(const void* name) {}
};

struct IKeywordFormBase
{
    virtual void Unused() {}
    virtual bool HasKeyword(void* keyword, void* arg) { return false; }
};

struct ActorValueOwner
{
    virtual void Unused() {}
    virtual float GetActorValue(void* value) { return 0.0f; }
};

struct TESObjectREFR
{
    char base[0x1a];
    unsigned char cFormType;
    char gap0[5];
    BSHandleRefObject handleRef;
    char gap1[0x18];
    IAnimationGraphManagerHolder animGraph;
    IKeywordFormBase keywordBase;
    ActorValueOwner valueOwner;
};

struct ActorTurret
{
    char gap[0x58];
    ActorValueOwner valueOwner;
};

struct PowerOnEvent
{
    void* spItem;
    void* spPowerSource;
};

struct PowerOffEvent
{
    void* spItem;
};
} // namespace

extern "C"
{
void* BSTSingletonImplicit_ActorValue_QInstance();
void* Workshop_IsTurret(void*);
bool Workshop_IsMannequin(void*);
unsigned char Workshop_GetNavmeshLayer(void*);
void* Workshop_QSource_Workshop_PowerOffEvent();
void* Workshop_QSource_Workshop_PowerOnEvent();
void BSTEventSource_Workshop_PowerOffEvent_Notify(void*, const PowerOffEvent*);
void BSTEventSource_Workshop_PowerOnEvent_Notify(void*, const PowerOnEvent*);
void TESObjectLIGH_SwitchLight(void*, bool);
void TESObjectREFR_GetTransform(void*, NiTransform*);
void Actor_SetUnconscious(void*, bool);
bool Actor_IsImmobile(void*);
void DynamicNavmesh_UpdateNavmeshTransformsForObject(void*, void*, NiTransform*, unsigned char);
} // extern "C"

namespace PowerUtils
{

void UpdateReferencePower(TESObjectREFR& arReference, bool abDeactivated) // src: PC_PDB_2019 0x1402038f0
{
    TESObjectREFR* ref = &arReference;
    bool canPower = ref->keywordBase.HasKeyword((void*)CanBePowered_pForm, nullptr);
    void* actor = nullptr;

    if (!canPower)
    {
        void* poweredAV = (void*)CanBePoweredAV_pForm;
        if (poweredAV != nullptr)
            canPower = ref->valueOwner.GetActorValue(poweredAV) != 0.0f;
    }

    if (canPower)
    {
        if (abDeactivated)
        {
            PowerOffEvent offEvent;
            offEvent.spItem = ref;
            _InterlockedIncrement(&ref->handleRef.m_uiRefCount);
            void* source = Workshop_QSource_Workshop_PowerOffEvent();
            BSTEventSource_Workshop_PowerOffEvent_Notify(source, &offEvent);
            if (offEvent.spItem != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)offEvent.spItem + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            ref->animGraph.NotifyAnimationGraphImpl(&FixedStrings_strUnpowered);
        }
        else
        {
            PowerOnEvent onEvent;
            onEvent.spItem = ref;
            _InterlockedIncrement(&ref->handleRef.m_uiRefCount);
            onEvent.spPowerSource = nullptr;
            void* source = Workshop_QSource_Workshop_PowerOnEvent();
            BSTEventSource_Workshop_PowerOnEvent_Notify(source, &onEvent);
            if (onEvent.spPowerSource != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)onEvent.spPowerSource + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            if (onEvent.spItem != nullptr)
            {
                BSHandleRefObject* handle = (BSHandleRefObject*)((char*)onEvent.spItem + 0x20);
                if ((_InterlockedDecrement(&handle->m_uiRefCount) & 0x3ff) == 0)
                    handle->DeleteThis();
            }
            ref->animGraph.NotifyAnimationGraphImpl(&FixedStrings_strPowered);
        }

        void* navActor = ref->cFormType == ACHR_ID ? ref : nullptr;
        if (navActor == nullptr)
        {
            NiTransform parentXF;
            parentXF.m_fScale = 1.0f;
            TESObjectREFR_GetTransform(ref, &parentXF);
            void* navmesh = (void*)BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
            unsigned char layer = Workshop_GetNavmeshLayer(ref);
            DynamicNavmesh_UpdateNavmeshTransformsForObject(navmesh, ref, &parentXF, layer);
        }
    }

    TESObjectLIGH_SwitchLight(ref, abDeactivated);

    actor = ref->cFormType == ACHR_ID ? ref : nullptr;
    if (actor != nullptr && Actor_IsImmobile(actor) && !Workshop_IsMannequin(ref))
    {
        void* turret = Workshop_IsTurret(ref);
        if (turret == nullptr)
        {
            if (canPower)
                Actor_SetUnconscious(actor, abDeactivated);
        }
        else
        {
            ActorValue* values = (ActorValue*)BSTSingletonImplicit_ActorValue_QInstance();
            float health = ((ActorTurret*)turret)->valueOwner.GetActorValue(values->pHEALTH);
            if (health > 0.0f && canPower)
                Actor_SetUnconscious(actor, abDeactivated);
        }
    }
}

} // namespace PowerUtils
}   // namespace ns_PowerUtils_UpdateReferencePower

// @f4 0x140203f40  shared/misc/Workshop.cpp:4114
namespace ns_SoundUtils_RefWantsAcousticSpace {
class ActorValueInfo : public TESForm {
public:
    enum { kFormType = 0x62 };
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const = 0;
};
class TESObjectREFR {
public:
    const ActorValueOwner& ActorValues() const {
        return *reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};
class BGSDefaultObject : public TESForm {
public:
    TESForm* object;
    template <class T> T* Get() const {
        T* value = 0;
        if (object && object->cFormType == T::kFormType)
            value = static_cast<T*>(object);
        return value;
    }
};
// src: STRING "WorkshopAcousticSpaceAV_DO"
extern "C" BGSDefaultObject WorkshopAcousticSpaceAV_DO;
namespace SoundUtils {
    // src: PC_PDB_2019 0x140203f40
    bool RefWantsAcousticSpace(const TESObjectREFR& arRef)
    {
        bool wantsAcousticSpace = false;
        if (const ActorValueInfo* value = WorkshopAcousticSpaceAV_DO.Get<ActorValueInfo>())
            wantsAcousticSpace = arRef.ActorValues().GetActorValue(*value) != 0.0f;
        return wantsAcousticSpace;
    }
}
}   // namespace ns_SoundUtils_RefWantsAcousticSpace

// @f4 0x140204e30  shared/misc/Workshop.cpp:4622
namespace ns_Workshop_ItemStacksWhenSnapped {
struct Callback
{
    virtual void unknown000();
    virtual float GetActorValue(void* value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* WorkshopStacksWhenSnappedAV_pForm;

bool Workshop_ItemStacksWhenSnapped(TESObjectREFR& arRef)
{
    void* pactorValue = WorkshopStacksWhenSnappedAV_pForm;
    if (pactorValue != NULL)
    {
        if (arRef.unknown058.GetActorValue(pactorValue) != 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_ItemStacksWhenSnapped

// @f4 0x140209c20  shared/misc/Workshop.cpp:10273
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Workshop_SnapToTransform {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct PackedRotation {
  __m128 row[3];

  __m128 rotate(__m128 v) const {
    // Q14: Broadcast the lanes and weight the basis in XYZ order.
    PackedRotation lanes;
    lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
    lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
    lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
    weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
    weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
    return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline AffineMatrix loadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.setVector(_mm_load_ps(&src.m_Translate.x));
  return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.vector());
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
  AffineMatrix product;
  PackedRotation basis = loadTransform(left).rotation;
  PackedRotation input;
  input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  product.rotation.row[0] = basis.rotate(input.row[0]);
  input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  product.rotation.row[1] = basis.rotate(input.row[1]);
  product.rotation.row[2] = basis.rotate(input.row[2]);
  __m128 origin = _mm_load_ps(&left.m_Translate.x);
  __m128 position = _mm_load_ps(&right.m_Translate.x);
  __m128 rotated = Rotate(left.m_Rotate, position);
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
  __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
  NiTransform result;
  result.m_fScale = 1.0f;
  storeTransform(result, product);
  return result;
}

extern float Workshop_fSnapHorizontalUnits_uValue_str, Workshop_fSnapVerticalUnits_uValue_str, Workshop_fSnapRotationDegrees_uValue_str, TWOPI_Workshop,
    RAD_TO_DEG_Workshop, DEG_TO_RAD_Workshop;
inline int roundStep(float value) {
  int whole = static_cast<int>(value);
  return whole + int(value - whole >= 0.5f);
}
inline float positiveStep(float step) { return step > 0.f ? step : 1.f; }
namespace Workshop {
// src: PC_PDB_2019 0x140209c20
void SnapToTransform(const NiTransform &arSnapTransf, NiPoint3 &arCurTransl,
                     NiPoint3 &arCurEulerRot, bool abZeroOutTranslZ) {
  float xy = positiveStep(Workshop_fSnapHorizontalUnits_uValue_str), fsnapVerticalUnits = positiveStep(Workshop_fSnapVerticalUnits_uValue_str),
        fsnapRotationDegrees = positiveStep(Workshop_fSnapRotationDegrees_uValue_str);
  NiTransform snapTransfInv;
  snapTransfInv.m_fScale = 1.f;
  NiTransform itemTransf;
  itemTransf.m_fScale = 1.f;
  InvertTransform(snapTransfInv, TransposePairs::Load(arSnapTransf));
  itemTransf.m_Translate = arCurTransl;
  itemTransf.m_Rotate.FromEulerAnglesZXY(arCurEulerRot.z, arCurEulerRot.x,
                                         arCurEulerRot.y);
  itemTransf.m_fScale = 1.f;
  NiTransform itemTransfLS = compose(snapTransfInv, itemTransf);
  itemTransfLS.m_Translate.x = roundStep(itemTransfLS.m_Translate.x / xy) * xy;
  itemTransfLS.m_Translate.y = roundStep(itemTransfLS.m_Translate.y / xy) * xy;
  itemTransfLS.m_Translate.z =
      abZeroOutTranslZ ? 0.f : roundStep(itemTransfLS.m_Translate.z / fsnapVerticalUnits) * fsnapVerticalUnits;
  NiPoint3 itemEulerAngLS;
  itemTransfLS.m_Rotate.ToEulerAnglesZXY(itemEulerAngLS.z, itemEulerAngLS.x,
                                         itemEulerAngLS.y);
  float period = TWOPI_Workshop, rotation = itemEulerAngLS.z;
  if (period >= 0.f) {
    if (rotation > period)
      rotation = fmodf(rotation, period);
    else if (rotation < 0.f)
      rotation = fmodf(rotation, period) + period;
  }
  itemEulerAngLS.z =
      roundStep(RAD_TO_DEG_Workshop * rotation / fsnapRotationDegrees) * fsnapRotationDegrees * DEG_TO_RAD_Workshop;
  itemTransfLS.m_Rotate.FromEulerAnglesZXY(itemEulerAngLS.z, itemEulerAngLS.x,
                                           itemEulerAngLS.y);
  NiTransform itemSnapWS = arSnapTransf * itemTransfLS;
  arCurTransl = itemSnapWS.m_Translate;
  itemSnapWS.m_Rotate.ToEulerAnglesZXY(arCurEulerRot.z, arCurEulerRot.x,
                                       arCurEulerRot.y);
}
} // namespace Workshop
}   // namespace ns_Workshop_SnapToTransform
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14020a0a0  shared/misc/Workshop.cpp:11823
namespace ns_Workshop_IsPlacementLocationInsideFrustum {
struct NiPoint3 {
  float x, y, z;

  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 NiPoint3_UnitCross(const NiPoint3 &other) const;
  NiPoint3 operator+(const NiPoint3 &other) const {
    return NiPoint3(x + other.x, y + other.y, z + other.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float Dot(const NiPoint3 &other) const {
    return x * other.x + y * other.y + z * other.z;
  }
  NiPoint3 Cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }

  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 UnitCross(const NiPoint3 &other) const {
    NiPoint3 normal = Cross(other);
    float length = sqrtf(normal.Dot(normal));
    if (length > 1.0e-6f) {
      float inverseLength = 1.0f / length;
      return normal * inverseLength;
    }
    return NiPoint3(0.0f, 0.0f, 0.0f);
  }
};

extern const NiPoint3 NiPoint3_UNIT_Z;
extern bool Workshop_bAdjustMode;
extern NiPoint3 Workshop_PlacementItemTranslLS;
struct ContextData {
  NiPoint3 LookPos;
  NiPoint3 LookDir;
};

struct PlacementTarget;
extern PlacementTarget *Main_WorldRootCamera();
extern bool PointInFrustum(const NiPoint3 &, PlacementTarget *, float);
extern const float Workshop_fPointInFrustumRadius_uValue_str;

bool Workshop_IsPlacementLocationInsideFrustum(const ContextData &arContext) {
  NiPoint3 right;
  {
    NiPoint3 rightVector = NiPoint3_UNIT_Z.NiPoint3_UnitCross(arContext.LookDir);
    right = rightVector;
  }
  NiPoint3 upVector =
      !Workshop_bAdjustMode ? right.UnitCross(arContext.LookDir) : NiPoint3_UNIT_Z;
  NiPoint3 lookVector = !Workshop_bAdjustMode ? arContext.LookDir : right.UnitCross(upVector);
  return PointInFrustum(arContext.LookPos + lookVector * Workshop_PlacementItemTranslLS.y +
                           right * Workshop_PlacementItemTranslLS.x + upVector * Workshop_PlacementItemTranslLS.z,
                       Main_WorldRootCamera(), Workshop_fPointInFrustumRadius_uValue_str);
}
}   // namespace ns_Workshop_IsPlacementLocationInsideFrustum

// @f4 0x14020a7d0  shared/misc/Workshop.cpp:12300
namespace ns_Workshop_UpdatePlacementItemTransl {
struct NiPoint3 {
    float x, y, z;

    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 NiPoint3_UnitCross(const NiPoint3& other) const;
    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }
    float Dot(const NiPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
    NiPoint3 Cross(const NiPoint3 &v) const {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }

    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
    NiPoint3 UnitCross(const NiPoint3& other) const {
        NiPoint3 normal = Cross(other);
        float length = sqrtf(normal.Dot(normal));
        if (length > 1.0e-6f) {
            float inverseLength = 1.0f / length;
            return normal * inverseLength;
        }
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
};

extern const NiPoint3 NiPoint3_UNIT_Z;
extern bool Workshop_bAdjustMode;
extern NiPoint3 Workshop_PlacementItemTranslLS;
struct ContextData {
    NiPoint3 LookPos;
    NiPoint3 LookDir;
};

void Workshop_UpdatePlacementItemTransl(const NiPoint3& arItemTransl, const ContextData& arContext) {
    NiPoint3 placementVector = arItemTransl - arContext.LookPos;
    NiPoint3 rightVector = NiPoint3_UNIT_Z.NiPoint3_UnitCross(arContext.LookDir);
    NiPoint3 upVector = !Workshop_bAdjustMode ? rightVector.UnitCross(arContext.LookDir) : NiPoint3_UNIT_Z;
    NiPoint3 lookVector = !Workshop_bAdjustMode ? arContext.LookDir : rightVector.UnitCross(upVector);
    Workshop_PlacementItemTranslLS.x = rightVector.Dot(placementVector);
    Workshop_PlacementItemTranslLS.y = lookVector.Dot(placementVector);
    Workshop_PlacementItemTranslLS.z = upVector.Dot(placementVector);
}
}   // namespace ns_Workshop_UpdatePlacementItemTransl

// @f4 0x14020b290  shared/misc/Workshop.cpp:13872
// Steps the current value (Workshop_PlacementItemTranslLS_y) up or down by the step rate (Workshop_fItemHoldDistantSpeed_uValue_str) times `delta`, clamped to the
// maximum (Workshop_fMaxPushAwayDistance_uValue_str) going up and the minimum (Workshop_fKeepDistanceFromContextCamera) going down, then applies it (Workshop_CheckFreeMovePosition); when
// applying fails the previous value is restored. Real names unknown.

extern float Workshop_fItemHoldDistantSpeed_uValue_str;   // step rate
extern float Workshop_fMaxPushAwayDistance_uValue_str;   // maximum
extern float Workshop_fKeepDistanceFromContextCamera;   // minimum
extern float Workshop_PlacementItemTranslLS_y;   // current value

bool Workshop_CheckFreeMovePosition();

struct Handler
{
    void Step(bool abPushAway, float afGain);
};

void Handler::Step(bool abPushAway, float afGain)
{
    float value = Workshop_fItemHoldDistantSpeed_uValue_str * afGain;
    float prev = Workshop_PlacementItemTranslLS_y;
    if (!abPushAway)
        value = -value;
    value += prev;
    if (abPushAway) {
        if (value < Workshop_fMaxPushAwayDistance_uValue_str)
            Workshop_PlacementItemTranslLS_y = value;
        else
            Workshop_PlacementItemTranslLS_y = Workshop_fMaxPushAwayDistance_uValue_str;
    } else {
        if (value > Workshop_fKeepDistanceFromContextCamera)
            Workshop_PlacementItemTranslLS_y = value;
        else
            Workshop_PlacementItemTranslLS_y = Workshop_fKeepDistanceFromContextCamera;
    }
    if (!Workshop_CheckFreeMovePosition())
        Workshop_PlacementItemTranslLS_y = prev;
}

// @f4 0x1402103f0  shared/misc/Workshop.cpp:6363
namespace ns_Workshop_lambda_fda6ddcd_operator_call {
class TESObjectREFR
{
public:
    virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent();
    virtual float GetValue();
    virtual void InitComponent(); virtual void v05();
    virtual void Subtract(int mode, void* arg, float amount);
    virtual void InitializeData();
    virtual void Add(void* arg, float amount);
};

struct Owner
{
    char pad00[0x58];
    TESObjectREFR target;        // 0x58
};

struct Context
{
    Owner* arTurret;         // 0x00
    bool* destroyed;                   // 0x08
};

int Workshop_lambda_fda6ddcd_operator_call(Context* ctx, void* arInfo)
{
    float fbase = ctx->arTurret->target.GetValue();
    if (fbase != 0.0f)
    {
        if (*ctx->destroyed)
            ctx->arTurret->target.Subtract(2, arInfo, -fbase);
        else
            ctx->arTurret->target.Add(arInfo, fbase);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_fda6ddcd_operator_call

// @f4 0x140210680  shared/misc/Workshop.cpp:6437
namespace ns_Workshop_lambda_73807de3_operator_call {
class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER {
    ACTOR_VALUE_MODIFIER_PERMANENT,
    ACTOR_VALUE_MODIFIER_TEMPORARY,
    ACTOR_VALUE_MODIFIER_DAMAGE,
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
    virtual float GetPermanentActorValue(const ActorValueInfo& info);
    virtual float GetBaseActorValue(const ActorValueInfo& info);
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
    virtual void ModBaseActorValue(const ActorValueInfo& info, float delta);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info, float delta);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& info);
    virtual void RestoreActorValue(const ActorValueInfo& info, float amount);
};

// The reference's actor value interface sits at +0x58.
class ObjectReference {
public:
    ActorValueOwner& GetActorValueOwner() { return *reinterpret_cast<ActorValueOwner*>(reinterpret_cast<uint8_t*>(this) + 0x58); }
};

// Per-value visitor: clears damage from values the reference has a base for.
struct ResetDamageVisitor {
    int Workshop_lambda_73807de3_operator_call(const ActorValueInfo& arInfo) const;

    ObjectReference& arReference;
    const bool& aDestroyed;
    const bool& aRepaired;
};

int ResetDamageVisitor::Workshop_lambda_73807de3_operator_call(const ActorValueInfo& arInfo) const
{
    float fbase = arReference.GetActorValueOwner().GetBaseActorValue(arInfo);
    if (fbase != 0.0f) {
        float currentDamage = arReference.GetActorValueOwner().GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, arInfo);
        if (aDestroyed && currentDamage == 0.0f) {
            arReference.GetActorValueOwner().ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, arInfo, -fbase);
        } else if (aRepaired && currentDamage < 0.0f) {
            arReference.GetActorValueOwner().RestoreActorValue(arInfo, 1.0f - currentDamage);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_73807de3_operator_call

// @f4 0x140210840  shared/misc/Workshop.cpp:6630
namespace ns_Workshop_lambda_b030d93a_operator_call {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER {
    kAVMod_Permanent = 0,
    kAVMod_Temporary = 1,
    kAVMod_Damage = 2
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeMod, const ActorValueInfo& arInfo, float afValue);
};

class RefBase : public TESForm {
public:
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
};

class TESObjectREFR : public RefBase, public ActorValueOwner {
public:
    Actor* AsActor() {
        return cFormType == ACHR_ID ? reinterpret_cast<Actor*>(this) : 0;
    }

    const Actor* AsActor() const {
        return cFormType == ACHR_ID ? reinterpret_cast<const Actor*>(this) : 0;
    }
};


namespace Workshop {
bool IsMannequin(const TESObjectREFR* apRef);
bool CanProduce(TESObjectREFR& arRef);
}

extern ActorValueInfo* WorkshopPopulation_DO_pForm;

inline bool CanClampActor(const TESObjectREFR* apRef) {
    const Actor* pActor = apRef ? apRef->AsActor() : 0;
    if (!pActor || !pActor->IsImmobile()) {
        return true;
    }
    return Workshop::IsMannequin(apRef);
}


struct WorkshopValueVisitor {
    NiPointer<TESObjectREFR>& spitem;
    NiPointer<TESObjectREFR>& __this;

    BSContainer::ForEachResult Workshop_lambda_b030d93a_operator_call(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 0x140210840
BSContainer::ForEachResult WorkshopValueVisitor::Workshop_lambda_b030d93a_operator_call(const ActorValueInfo& arInfo) const {
    float fbase = spitem->GetBaseActorValue(arInfo);
    if (spitem->AsActor() && CanClampActor(spitem)) {
        if (&arInfo == WorkshopPopulation_DO_pForm && fbase > 1.0f) {
            fbase = 1.0f;
        }
    }
    if (fbase != 0.0f) {
        __this->ModBaseActorValue(arInfo, fbase);
        if (!Workshop::CanProduce(*spitem)) {
            __this->ModActorValue(kAVMod_Damage, arInfo, -fbase);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_b030d93a_operator_call

// @f4 0x140210c50  shared/misc/Workshop.cpp:6793
namespace ns_Workshop_lambda_62556a53_operator_call {
// addr: 0x140210c50
// src: PC_PDB_2019 0x140210c50
// src: public symbol name, PC_PDB_2019 0x140210c50

struct ActorValueInfo;
struct PowerGrid;
struct WorkshopExtraData;

extern BGSKeyword* CanBePowered_pForm;
extern ActorValueInfo* CanBePoweredAV_pForm;

struct ActorValue
{
    char pad[0x350];
    ActorValueInfo* pPowerRequired;
};

ActorValue& BSTSingletonImplicit_ActorValue_QInstance() throw();

struct IKeywordFormBase
{
    virtual void V00() throw();
    virtual bool HasKeyword(const BGSKeyword* keyword, const void* data) const throw();
};

struct ActorValueOwner
{
    virtual void V00() throw();
    virtual float GetActorValue(const ActorValueInfo& info) const throw();
    virtual void GetPermanentActorValue() throw();
    virtual float GetBaseActorValue(const ActorValueInfo& info) const throw();
};

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct LocalTESForm
{
    virtual void V00() throw();
    char pad08[0x18];
};

struct EventSinks
{
    virtual void V00() throw();
    char pad38[0x18];
};

struct TESObjectREFR : LocalTESForm, BSHandleRefObject, EventSinks, IKeywordFormBase, ActorValueOwner
{
};

struct NiPointer
{
    TESObjectREFR* m_pObject;
    NiPointer(TESObjectREFR* p) throw() : m_pObject(p) {}
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject* o = m_pObject;
            if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    TESObjectREFR* operator->() const throw() { return m_pObject; }
    operator TESObjectREFR*() const throw() { return m_pObject; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR*& out) throw();
PowerGrid* Workshop_ExtraData_GetPowerGrid(WorkshopExtraData* pExtraData, TESObjectREFR& ref) throw();

struct WorkshopLambda
{
    bool* allReceiversPowered;
    WorkshopExtraData** pworkbenchExtra;
    int Workshop_lambda_62556a53_operator_call(const uint32_t& arhItem) const throw();
};

int WorkshopLambda::Workshop_lambda_62556a53_operator_call(const uint32_t& arhItem) const throw()
{
    TESObjectREFR* pRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&arhItem, pRef);
    NiPointer spitem(pRef);
    if (spitem)
    {
        if (spitem->HasKeyword(CanBePowered_pForm, 0)
            || (CanBePoweredAV_pForm && spitem->GetActorValue(*CanBePoweredAV_pForm) != 0.0f))
        {
            ActorValueOwner* owner = spitem.m_pObject;
            const ActorValueInfo& info = *BSTSingletonImplicit_ActorValue_QInstance().pPowerRequired;
            if (owner->GetBaseActorValue(info) > 0.0f)
            {
                bool hasGrid = Workshop_ExtraData_GetPowerGrid(*pworkbenchExtra, *spitem) != 0;
                *allReceiversPowered &= hasGrid;
            }
        }
    }
    return *allReceiversPowered ? 1 : 0;
}
}   // namespace ns_Workshop_lambda_62556a53_operator_call

// @f4 0x140214ea0  shared/misc/Workshop.cpp:9954
namespace ns_Workshop_lambda_d1f6400f_operator_call {
// addr: 0x140214ea0
// src: reasoned

class Base
{
};

class ActorValueInfo;


class SubObj
{
public:
    const void* const* vtable;
};

class TESObjectREFR : public Base
{
public:
    const void* const* vtable;
    char pad[0x48];
    SubObj a50;
    SubObj b58;
};

class Owner
{
public:
    TESObjectREFR** sproot;
};

typedef void* (*GetFn)(TESObjectREFR*);
typedef float (*FloatFn)(SubObj*, void*);
typedef bool (*CheckFn)(SubObj*, void*, int);

extern void* PowerUtils_PowerConnectionKeyword_pForm;
namespace Workshop { bool CheckSplineConnectionDistance(const TESObjectREFR& a, const TESObjectREFR& b); }
void SetHightlightedItem(void* data);

int Workshop_lambda_d1f6400f_operator_call(Owner* owner, TESObjectREFR* apRefr)
{
    if (!apRefr)
        return BSContainer::Continue;
    ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
    if (((FloatFn)apRefr->b58.vtable[1])(&apRefr->b58, av.pWORKSHOP_POWER_CONNECTION) == 0.0f)
    {
        if (!((CheckFn)apRefr->a50.vtable[1])(&apRefr->a50, PowerUtils_PowerConnectionKeyword_pForm, 0))
            return BSContainer::Continue;
    }
    if (!((GetFn)apRefr->vtable[0x460 / 8])(apRefr))
        return BSContainer::Continue;
    TESObjectREFR* cur = *owner->sproot;
    if (cur == apRefr)
        return BSContainer::Continue;
    if (cur && !Workshop::CheckSplineConnectionDistance(*cur, *apRefr))
        return BSContainer::Continue;
    SetHightlightedItem(((GetFn)apRefr->vtable[0x460 / 8])(apRefr));
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_d1f6400f_operator_call

// @f4 0x140217150  shared/misc/Workshop.cpp:11490
namespace ns_Workshop_GetPlacementRestrictions {
class TESForm {
public:
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;  // +0x1a
};

class ActorValueInfo : public TESForm {
};

enum { kFormType_AVIF = 0x62 };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo) const;
};

class TESObjectREFR {
public:
    uint64_t unk0;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner actorValueOwner;  // +0x58 (ActorValueOwner base)
    bool IsSpline() const;
};

extern TESForm* Workshop_WorkshopPlacementWaterOnlyTerrainAV_pForm;
extern TESForm* Workshop_WorkshopPlacementWaterOnlyAV_pForm;
extern TESForm* Workshop_WorkshopPlacementWaterAllowedAV_pForm;

static inline ActorValueInfo* AsActorValueInfo(TESForm* apForm)
{
    if (apForm && apForm->formType == kFormType_AVIF)
        return static_cast<ActorValueInfo*>(apForm);
    return 0;
}

namespace Workshop {

enum PlacementRestrictions {
    NORMAL = 0,
    WATER_ONLY = 1,
    WATER_ALLOWED = 2,
    TERRAIN_ONLY = 3
};

// src: PC_PDB_2019 0x140217150
PlacementRestrictions GetPlacementRestrictions(TESObjectREFR const& arRef)
{
    PlacementRestrictions eResult = NORMAL;
    if (!arRef.IsSpline()) {
        ActorValueInfo* pterrainOnlyAV = AsActorValueInfo(Workshop_WorkshopPlacementWaterOnlyTerrainAV_pForm);
        if (pterrainOnlyAV && arRef.actorValueOwner.GetActorValue(*pterrainOnlyAV) != 0.0f) {
            eResult = TERRAIN_ONLY;
        } else {
            ActorValueInfo* pwaterOnlyAV = AsActorValueInfo(Workshop_WorkshopPlacementWaterOnlyAV_pForm);
            ActorValueInfo* pwaterAllowedAV = AsActorValueInfo(Workshop_WorkshopPlacementWaterAllowedAV_pForm);
            if (pwaterOnlyAV && arRef.actorValueOwner.GetActorValue(*pwaterOnlyAV) != 0.0f)
                eResult = WATER_ONLY;
            else if (pwaterAllowedAV && arRef.actorValueOwner.GetActorValue(*pwaterAllowedAV) != 0.0f)
                eResult = WATER_ALLOWED;
        }
    }
    return eResult;
}

}
}   // namespace ns_Workshop_GetPlacementRestrictions

// @f4 0x140217400  shared/misc/Workshop.cpp:11849
namespace ns_Workshop_CheckPlayerPosition {

namespace Workshop {
struct BuildableAreaEvent {
    bool bExit;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);
};

extern "C" TESObjectREFR* pPlayer; // Player character.
extern "C" float fPlayerOutsideBuildAreaTimer;         // Remaining time before an automatic Workshop exit.
extern "C" SettingT<GameSettingCollection> Workshop_fPlayerOutsideBuildAreaTimerDuration; // fPlayerOutsideBuildAreaTimerDuration
extern "C" float appTimer_fDelta; // Frame time.
extern "C" bool Workshop_ExitSignaled;   // Exit requested.
extern "C" bool Workshop_AllowReentryOnExit;   // Automatic exit.
extern SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage;
extern SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage;
extern SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage;

int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* message, const char* sound, bool cancel, bool queue);
}

namespace Workshop {
bool IsReferenceWithinBuildableArea(const TESObjectREFR& workshop, const TESObjectREFR& reference);

template <class Event>
BSTEventSource<Event>& QSource();

// src: PC_PDB_2019 0x140217400
void CheckPlayerPosition(TESObjectREFR* apWorkshop)
{
    bool boutside = false;
    if (apWorkshop)
        boutside = !IsReferenceWithinBuildableArea(*apWorkshop, *pPlayer);

    if (boutside) {
        if (fPlayerOutsideBuildAreaTimer == 0.0f) {
            fPlayerOutsideBuildAreaTimer = Workshop_fPlayerOutsideBuildAreaTimerDuration.uValue.f;
            BuildableAreaEvent event = { true };
            QSource<BuildableAreaEvent>().Notify(event);
            char cbuffer[260];
            FormatTextBuffer(cbuffer, sizeof(cbuffer), sWorkshopOutsideBuildableAreaMessage.uValue.str,
                             static_cast<double>(Workshop_fPlayerOutsideBuildAreaTimerDuration.uValue.f));
            SendHUDMessage::ShowHUDMessage(cbuffer, nullptr, true, true);
        } else {
            fPlayerOutsideBuildAreaTimer -= appTimer_fDelta;
            if (!(fPlayerOutsideBuildAreaTimer > 0.0f)) {
                SendHUDMessage::ShowHUDMessage(sWorkshopLeaveWorkshopModeMessage.uValue.str, nullptr, true, true);
                Workshop_ExitSignaled = true;
                Workshop_AllowReentryOnExit = true;
                fPlayerOutsideBuildAreaTimer = 0.0f;
            }
        }
    } else if (fPlayerOutsideBuildAreaTimer > 0.0f) {
        SendHUDMessage::ShowHUDMessage(sWorkshopAutExitCanceledMessage.uValue.str, nullptr, true, true);
        BuildableAreaEvent event = { false };
        QSource<BuildableAreaEvent>().Notify(event);
        fPlayerOutsideBuildAreaTimer = 0.0f;
    }
}
}
}   // namespace ns_Workshop_CheckPlayerPosition

// @f4 0x1402250a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_188a7328 {
// src: PC_PDB_2019 0x1402250a0

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};
}

class ActorValueInfo;

struct ActorValue
{
	char pad00[0x3F8];
	ActorValueInfo* pWORKSHOP_SNAP_TRANSMITS_POWER;
};

class ActorValueOwner
{
public:
	virtual ~ActorValueOwner();
	virtual float GetValue(const ActorValueInfo& aInfo) const;
};

class TESForm;
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t aID);
extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

class TESForm
{
public:
	char pad00[0x58];
	ActorValueOwner avOwner;
};

namespace PowerUtils
{
	struct GridConnection
	{
		uint32_t uiConnection;
		uint32_t uiConnector;
	};
}


template <class T>
class BSTScatterTableDefaultHashPolicy;


template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
	Value Item;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
class BSTScatterTableTraits
{
};

template <class T, template <class> class HashPolicy, template <class> class Allocator>
class BSTSetTraits
{
};


typedef BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy> GridEntry;
static inline bool isEmpty(const GridEntry* cur, const GridEntry* end)
{
	return cur < end && cur->pNext == nullptr;
}

template <class Traits>
class BSTSetBase
{
public:
	template <class Functor>
	class SetForEachConstShimFunctor
	{
	public:
		const Functor* rFunctor;
	};
};

namespace PowerUtils
{
	struct PowerGrid
	{
		struct GatherPoweredLambda
		{
			bool* foundConnector;

			BSContainer::ForEachResult operator()(const GridConnection& aConn) const
			{
				*foundConnector = aConn.uiConnector != 0;
				if (!*foundConnector) {
					TESForm* form = TESForm_GetFormByNumericID(aConn.uiConnection);
					if (form != nullptr) {
						ActorValue* av = BSTSingletonImplicit_ActorValue_QInstance();
						if (form->avOwner.GetValue(*av->pWORKSHOP_SNAP_TRANSMITS_POWER) != 0.0f) {
							*foundConnector = true;
						}
					}
				}
				return *foundConnector ? BSContainer::Stop : BSContainer::Continue;
			}
		};
	};
}

template <class Traits>
class BSTScatterTableBase
{
public:
	struct ConstIterator
	{
		BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pCurr;
		const BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pEnd;

		ConstIterator& operator++()
		{
			do {
				++pCurr;
			} while (pCurr < pEnd && pCurr->pNext == nullptr);
			return *this;
		}

		bool operator!=(const ConstIterator& aRhs) const
		{
			return pCurr != aRhs.pCurr;
		}

		const PowerUtils::GridConnection& operator*() const
		{
			return pCurr->Item;
		}
	};

	ConstIterator begin() const
	{
		ConstIterator it;
		it.pCurr = nullptr;
		it.pEnd = nullptr;
		if (pTable != nullptr) {
			it.pCurr = pTable;
			it.pEnd = pTable + uiSize;
			while (isEmpty(it.pCurr, it.pEnd)) {
				++it.pCurr;
			}
		}
		return it;
	}

	ConstIterator end() const
	{
		ConstIterator it;
		it.pCurr = pTable != nullptr ? pTable + uiSize : nullptr;
		it.pEnd = nullptr;
		return it;
	}

	template <class Functor>
	void ForEachImpl(const Functor& aFunctor) const;

	uint32_t uiCapacity;
	uint32_t uiSize;
	char pad08[0x18];
	BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy>* pTable;
};

template <>
template <>
void BSTScatterTableBase<BSTScatterTableTraits<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<PowerUtils::GridConnection, PowerUtils::GridConnection, BSTSetKeyValuePolicy> >, 8> >::ForEachImpl<BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<PowerUtils::PowerGrid::GatherPoweredLambda> >(
	const BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::SetForEachConstShimFunctor<PowerUtils::PowerGrid::GatherPoweredLambda>& aFunctor) const
{
	ConstIterator curr = begin();
	ConstIterator last = end();
	BSContainer::ForEachResult eresult = BSContainer::Continue;
	for (; curr != last && eresult == BSContainer::Continue; ++curr) {
		eresult = (*aFunctor.rFunctor)(*curr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_188a7328

// @f4 0x14023fc00  shared/misc/Workshop.cpp:2467
namespace ns_PowerUtils_PowerGrid_AreDirectlyConnected {
class ActorValueInfo;
class ActorValue {
public:
  char avData[0x3f8];
  ActorValueInfo *pPowerRadiation;
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};

class TESObjectREFR {
public:
  char formHeader[0x14];
  unsigned formID;
  char refrData[0x58 - 0x18];
  ActorValueOwner avOwner;
  float GetPowerRadiation() const {
    const ActorValueInfo &av = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerRadiation;
    return avOwner.GetActorValue(av);
  }
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

namespace PowerUtils {
struct GridConnection {
  unsigned aToNode;
  unsigned aConnection;
};
struct ConnSet;

struct MapEntry {
  unsigned key;
  ConnSet *value;
  MapEntry *next;
};

struct AdjacencyTable {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  MapEntry *sentinel;
  void *allocator;
  MapEntry *entries;
  __forceinline MapEntry *Find(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    MapEntry *match = 0;
    if (entries) {
      MapEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(unsigned key, ConnSet *&out) const {
    MapEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out = e->value;
    return hit;
  }
};

struct ConnectionVisitor {
  const TESObjectREFR *arRefr0;
  bool *directConnection;
  bool *result;
};
struct ReverseConnectionVisitor {
  const TESObjectREFR *pOther;
  bool *pDirectConnection;
  bool *pResult;
};

class PowerGrid {
public:
  AdjacencyTable AdjacencyMap;
  bool AreDirectlyConnected(const TESObjectREFR &arRefr0,
                            const TESObjectREFR &arRefr1);
};
}

extern void BSTSetBase_ForEach_lambda_2ddf7558(PowerUtils::ConnSet *apSet,
                          PowerUtils::ConnectionVisitor *apVisitor);
extern void BSTSetBase_ForEach_lambda_f102c039(PowerUtils::ConnSet *apSet,
                          PowerUtils::ReverseConnectionVisitor *apVisitor);

// src: PC_PDB_2019 0x14023fc00
bool PowerUtils::PowerGrid::AreDirectlyConnected(const TESObjectREFR &arRefr0,
                                                 const TESObjectREFR &arRefr1) {
  bool result = false;
  bool directConnection = arRefr0.GetPowerRadiation() != 0.0f && arRefr1.GetPowerRadiation() != 0.0f;
  {
    ConnSet *pSet;
    if (AdjacencyMap.GetAt(arRefr0.formID, pSet) && pSet) {
      ConnectionVisitor visitor = {&arRefr1, &directConnection, &result};
      BSTSetBase_ForEach_lambda_2ddf7558(pSet, &visitor);
    }
  }
  if (!result) {
    ConnSet *pSet;
    if (AdjacencyMap.GetAt(arRefr1.formID, pSet) && pSet) {
      ReverseConnectionVisitor visitor = {&arRefr0, &directConnection, &result};
      BSTSetBase_ForEach_lambda_f102c039(pSet, &visitor);
    }
  }
  return result;
}
}   // namespace ns_PowerUtils_PowerGrid_AreDirectlyConnected

// @f4 0x140240330  bscore/bscoremath.inl:188
// src: PDB 1.10.155 name ClampAngle.
extern "C" float fmodf(float value, float divisor);
extern float DEG_360_Workshop;

// src: reasoned from the floating remainder and negative result adjustment.
float ClampAngle(float afAngle)
{
    float fangle = fmodf(afAngle, DEG_360_Workshop);
    if (fangle < 0.0f)
        fangle += DEG_360_Workshop;
    return fangle;
}

// @f4 0x140240360  shared/misc/Workshop.cpp:5475
namespace ns_Workshop_GroundInfo_ClampToGround {

bool PointInFrustum(NiPoint3 point, NiCamera* camera, float margin);
extern "C" NiCamera* Main_WorldRootCamera(); // Gets the current world camera.
extern float Workshop_fDropModeCastDist_uValue_str; // Maximum ground clearance in workshop units.
extern float fHk2BSScaleSC_Workshop; // World units per workshop unit.
extern float Workshop_fPointInFrustumRadius_uValue_str; // Placement frustum margin.

namespace Workshop {
struct PlacementItemData {
    char precedingData[0x80];
    float SinkDepth;
    float ZOffset;
    char placementOptions[0x2D];
    bool ClampUp;
    bool ForwardCast;
};

struct GroundInfo {
    char precedingData[0x38];
    float GroundHeight;
    char groundHitData[0x1C];
    bool SinkValid;

    bool ClampToGround(const PlacementItemData& item, NiPoint3& position, bool force);
};

// src: PC_PDB_2019 0x140240360
bool GroundInfo::ClampToGround(const PlacementItemData& arItemData, NiPoint3& arLocation, bool aAlwaysDrop)
{
    if (arItemData.ClampUp) {
        if (arLocation.z - arItemData.ZOffset >= GroundHeight) {
            return false;
        }
        arLocation.z = GroundHeight + arItemData.ZOffset;
        return false;
    }

    if (arItemData.SinkDepth != 0.0f && SinkValid) {
        return false;
    }

    if (GroundHeight > -FLT_MAX) {
        if (!aAlwaysDrop && arLocation.z - arItemData.ZOffset - GroundHeight > fHk2BSScaleSC_Workshop * Workshop_fDropModeCastDist_uValue_str) {
            return false;
        }

        NiPoint3 grounded;
        grounded.z = GroundHeight + arItemData.ZOffset;
        grounded.x = arLocation.x;
        grounded.y = arLocation.y;
        if (aAlwaysDrop || !(fabsf(arLocation.z - grounded.z) >= 10.0f) ||
            PointInFrustum(grounded, Main_WorldRootCamera(), Workshop_fPointInFrustumRadius_uValue_str)) {
            if (!arItemData.ForwardCast || grounded.z > arLocation.z) {
                arLocation.z = grounded.z;
                return true;
            }
        }
    }
    return false;
}
}
}   // namespace ns_Workshop_GroundInfo_ClampToGround

// @f4 0x1402419b0  shared/misc/Workshop.cpp:5440
// The timing block of a timed event (from offset 0x38 of the event).
struct EventTiming
{
    float duration;
    float elapsed;
    float delay;
    float rate;
    float windowStart;
    float windowEnd;
    float fadeIn;
    float fadeOut;
    bool fired;
    bool leadEnabled;
};

// The clock block of an event's source (from offset 0x80 of the source).
struct SourceClock
{
    float lead;
    float startTime;
    float values[11];
    bool stopped;
    bool paused;
};

class TimedEvent
{
public:
    void Workshop_GroundInfo_CorrectZLocation(const void* arItemData, float* arfZLocation);
};

// Moves the event's time so that it ends a duration after the source's start; with a lead, schedules the event once,
// a lead earlier, when its window is not longer than its duration.
void TimedEvent::Workshop_GroundInfo_CorrectZLocation(const void* arItemData, float* arfZLocation)
{
    EventTiming* timing = (EventTiming*)(this + 0x38);
    const SourceClock* clock = (const SourceClock*)((const char*)arItemData + 0x80);
    if (clock->paused)
        return;
    float lead = clock->lead;
    if (lead != 0.0f && timing->leadEnabled)
    {
        float duration = timing->duration;
        if (duration > -FLT_MAX && !timing->fired && !(timing->windowEnd - timing->windowStart > duration))
        {
            *arfZLocation = duration - lead + clock->startTime;
            timing->fired = true;
        }
        return;
    }
    float duration = timing->duration;
    if (duration > -FLT_MAX)
    {
        float startTime = clock->startTime;
        if (*arfZLocation - startTime < duration)
            *arfZLocation = startTime + duration;
    }
}

// @f4 0x140244840  gamebryo/corelibs/nimain/NiMatrix3.inl:326
namespace ns_NiMatrix3_Inverse_Workshop {
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Scale3(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        w = 0.0f;
    }
};

class NiMatrix3 {
    NiPoint4 m_pEntry[3];
public:
    bool Inverse(NiMatrix3& inv) const;
};

// src: PC_PDB_2019 0x140244840
bool NiMatrix3::Inverse(NiMatrix3& inv) const {
    inv.m_pEntry[0].x = m_pEntry[1].y * m_pEntry[2].z - m_pEntry[1].z * m_pEntry[2].y;
    inv.m_pEntry[0].y = m_pEntry[0].z * m_pEntry[2].y - m_pEntry[0].y * m_pEntry[2].z;
    inv.m_pEntry[0].z = m_pEntry[0].y * m_pEntry[1].z - m_pEntry[0].z * m_pEntry[1].y;
    inv.m_pEntry[1].x = m_pEntry[1].z * m_pEntry[2].x - m_pEntry[1].x * m_pEntry[2].z;
    inv.m_pEntry[1].y = m_pEntry[0].x * m_pEntry[2].z - m_pEntry[0].z * m_pEntry[2].x;
    inv.m_pEntry[1].z = m_pEntry[0].z * m_pEntry[1].x - m_pEntry[0].x * m_pEntry[1].z;
    inv.m_pEntry[2].x = m_pEntry[1].x * m_pEntry[2].y - m_pEntry[1].y * m_pEntry[2].x;
    inv.m_pEntry[2].y = m_pEntry[0].y * m_pEntry[2].x - m_pEntry[0].x * m_pEntry[2].y;
    inv.m_pEntry[2].z = m_pEntry[0].x * m_pEntry[1].y - m_pEntry[0].y * m_pEntry[1].x;
    float fDet = m_pEntry[0].x * inv.m_pEntry[0].x + m_pEntry[0].y * inv.m_pEntry[1].x + m_pEntry[0].z * inv.m_pEntry[2].x;
    if (fabsf(fDet) <= 1.0e-6f)
        return false;
    float scale = 1.0f / fDet;
    for (int row = 0; row < 3; ++row)
        inv.m_pEntry[row].Scale3(scale);
    return true;
}
}   // namespace ns_NiMatrix3_Inverse_Workshop

// @f4 0x140244aa0  shared/misc/Workshop.cpp:8742
namespace ns_Workshop_FindCurrentPowerGenerator_IsValid {
class ActorValueInfo;
class TBO_InstanceData;

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() throw();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const throw();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() throw();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const throw();
};

class TESObjectREFREventSinks {
public:
    virtual ~TESObjectREFREventSinks() throw();
    void *otherSinks[3];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFREventSinks, public IKeywordFormBase, public ActorValueOwner {
public:
    bool IsSpline() const throw();
    BSExtraData *GetExtraData(unsigned char aType) const throw();
};

class ActorValue {
public:
    char avData[0x400];
    ActorValueInfo *workshopPowerConnection;
};

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    bool AreDirectlyConnected(TESObjectREFR &arRefr0, TESObjectREFR &arRefr1) throw();
};
}

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) throw() : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


extern BGSKeyword *PowerUtils_PowerConnectionKeyword_pForm;
extern ObjectRefHandle Workshop_hPlacementItem;
extern ObjectRefHandle Workshop_hFirstPowerConnection;
extern ObjectRefHandle Workshop_hCurrentWorkshop;

namespace Workshop {
class FindCurrentPowerGenerator {
public:
    bool IsValid(TESObjectREFR &arRefr) const;
};

// src: PC_PDB_2019 0x140244aa0
bool FindCurrentPowerGenerator::IsValid(TESObjectREFR &arRefr) const {
    const ActorValueInfo *pinfo = BSTSingletonImplicit<ActorValue>::QInstance().workshopPowerConnection;
    bool bValid = arRefr.GetActorValue(*pinfo) != 0.0f || arRefr.HasKeyword(PowerUtils_PowerConnectionKeyword_pForm, 0);
    NiPointer<TESObjectREFR> spplacementItem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spplacementItem);
    if (bValid && spplacementItem && spplacementItem->IsSpline()) {
        NiPointer<TESObjectREFR> spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hFirstPowerConnection, spotherEnd);
        if (spotherEnd && spotherEnd != &arRefr) {
            NiPointer<TESObjectREFR> spworkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
            if (spworkshop) {
                ExtraData *pextra = static_cast<ExtraData *>(spworkshop->GetExtraData(0xbf));
                if (pextra && pextra->AreDirectlyConnected(arRefr, *spotherEnd))
                    bValid = false;
            }
        }
    }
    return bValid;
}
}
}   // namespace ns_Workshop_FindCurrentPowerGenerator_IsValid

// @f4 0x140251230  shared/misc/Workshop.cpp:5355
extern "C" void* TESHavokUtilities_FindBodyIdRef(void* self, uint32_t id);
extern "C" float Workshop_GetRestrictedBuildRadius(void* self);
extern "C" void hknpAnyHitCollector_addHit(void* self, void* arg);

struct CheckBuildRadiusCollector {
    uint8_t unk00[0x90];
    void* pIgnoreRef;
    void* pPhysicsWorld;
};

struct hknpCollisionResult {
    uint8_t unk00[0x40];
    uint32_t m_hitBodyInfo_m_bodyId;
};

extern "C" void Workshop_CheckBuildRadiusCollector_addHit(CheckBuildRadiusCollector* self, hknpCollisionResult* arHit)
{
    void* pdetectRefr = TESHavokUtilities_FindBodyIdRef(self->pPhysicsWorld, arHit->m_hitBodyInfo_m_bodyId);
    if (pdetectRefr != nullptr && pdetectRefr != self->pIgnoreRef) {
        if (Workshop_GetRestrictedBuildRadius(pdetectRefr) != 0.0f) {
            hknpAnyHitCollector_addHit(self, arHit);
        }
    }
}

// @f4 0x140253f00  shared/misc/Workshop.cpp:9407
namespace ns_Workshop_hknpClosestConnectPointCollector_getClosestSnapPointTransf {
// addr: 0x140253f00
// src: reasoned name -- PC_PDB_2019 0x140253f00 Workshop::hknpClosestConnectPointCollector::getClosestSnapPointTransf

struct ConnectPointParent;

struct ParentPointer
{
    ConnectPointParent* pPtr;
};

extern "C" const ParentPointer* BSTSmartPointer_operator_assign_Workshop(ParentPointer* self, const ParentPointer* other) throw();





struct MatchingConnectPoint
{
    char pad00[8];
    ParentPointer spConnectPoint;     // 0x08
    char pad10[0x10];
    NiTransform ConnectPointTransf;        // 0x20
    float fDistance;                            // 0x60
    char pad64[0xc];
};

struct BSTArray_Workshop_MatchingConnectPoint_ptr
{
    MatchingConnectPoint** pBuffer;
    uint32_t iAllocSize;
    char pad0c[4];
    uint32_t iSize;
    char pad14[0xc];
};

struct hknpClosestConnectPointCollector
{
    char pad000[0x420];
    BSTArray_Workshop_MatchingConnectPoint_ptr CandidatesA;                 // 0x420
    MatchingConnectPoint ClosestConnectPoint;   // 0x440

    bool Workshop_hknpClosestConnectPointCollector_getClosestSnapPointTransf(NiTransform& arTransfOut, ParentPointer& arClosestItemPoint, unsigned int aCandidateIndex) const;
};

bool hknpClosestConnectPointCollector::Workshop_hknpClosestConnectPointCollector_getClosestSnapPointTransf(NiTransform& arTransfOut, ParentPointer& arClosestItemPoint, unsigned int aCandidateIndex) const
{
    bool result = false;
    if (3.402823466e+38f != ClosestConnectPoint.fDistance)
    {
        const MatchingConnectPoint* point;
        if (aCandidateIndex == 0 || aCandidateIndex > CandidatesA.iSize)
            point = &ClosestConnectPoint;
        else
            point = CandidatesA.pBuffer[aCandidateIndex - 1];
        if (point)
        {
            arTransfOut = point->ConnectPointTransf;
            BSTSmartPointer_operator_assign_Workshop(&arClosestItemPoint, &point->spConnectPoint);
            result = true;
        }
    }
    return result;
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_getClosestSnapPointTransf

// @f4 0x140254390  shared/misc/Workshop.cpp:9429
namespace ns_Workshop_hknpClosestConnectPointCollector_getSnappedToPoint {
// addr: 0x140254390
// src: reasoned; PC_PDB_2019 0x140254390 (Workshop::hknpClosestConnectPointCollector::getSnappedToPoint, params arSnappedToPoint, aCandidateIndex)

struct ParentPtr
{
    void* pPtr;
};

// smart pointer copy assignment
const ParentPtr& BSTSmartPointer_operator_assign_Workshop(ParentPtr* apThis, const ParentPtr& arOther);

struct MatchingConnectPoint
{
    char pad00[0x10];
    ParentPtr spConnectPoint;   // 0x10
    char pad18[0x48];
    float fDistance;                      // 0x60
    char pad64[0xc];
};

struct hknpClosestConnectPointCollector
{
    char pad000[0x420];
    MatchingConnectPoint** CandidatesA_pBuffer;         // 0x420
    char pad428[8];
    unsigned int CandidatesA_iSize;                        // 0x430
    char pad434[0xc];
    MatchingConnectPoint ClosestConnectPoint;   // 0x440
    bool getSnappedToPoint(ParentPtr& arSnappedToPoint, unsigned int aCandidateIndex) const;
};

bool hknpClosestConnectPointCollector::getSnappedToPoint(ParentPtr& arSnappedToPoint, unsigned int aCandidateIndex) const
{
    bool result = false;
    if (3.402823466e+38F != ClosestConnectPoint.fDistance) {
        const MatchingConnectPoint* pPoint;
        if (aCandidateIndex != 0 && aCandidateIndex <= CandidatesA_iSize)
            pPoint = CandidatesA_pBuffer[aCandidateIndex - 1];
        else
            pPoint = &ClosestConnectPoint;
        if (pPoint) {
            BSTSmartPointer_operator_assign_Workshop(&arSnappedToPoint, pPoint->spConnectPoint);
            result = true;
        }
    }
    return result;
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_getSnappedToPoint
