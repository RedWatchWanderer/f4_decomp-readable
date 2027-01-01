// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <new>
#include <string.h>
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include "shared/ArrayCount.h"
#include "shared/BGSAimModel.h"
#include "shared/BGSAimModelData.h"
#include "shared/BGSModPropertyValue.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "shared/RecordTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TESObjectWEAP.h"
#include "shared/Vector3.h"
#include "shared/VtableObject.h"
#include "shared/BGSPreloadable.h"
#include "shared/Visitor.h"
#include "shared/IFormFactory.h"
#include "Actor.h"
#include "shared/QueuedFile.h"
#include "shared/SubgraphIdentifier.h"
#include "ENUM_FORM_ID.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSZoomData.h"
#include "types/TESFullName.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESIcon.h"
#include "types/TESEnchantableForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/TESDescription.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSProjectileData.h"
#include "types/TESModel.h"
#include "types/TESObject.h"
#include "types/TESLeveledList.h"
#include "types/IRaceSubGraphDataFunctor.h"
#include "types/ScrapHeap.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/TESRace.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/LEVELED_OBJECT.h"
#include "enums/BGSMod_Filter.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/MELEE_ATTACK_SPEED.h"
#include "enums/WEAPON_ATTACK_TYPE.h"
#include "enums/WEAPON_TYPE.h"
#include "types/BGSKeyword.h"
#include "types/BGSMod_Template_Items.h"
#include "types/TESBoundObject.h"
#include "types/AMMO_DATA.h"
#include "types/BGSImpactData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTScatterTableBase_unsigned_int_MELEE_ATTACK_SPEED.h"
#include "layout/HandleListHead_HandleList.h"
#include "layout/TESObjectWEAP.h"
#include "layout/TESObjectWEAP_Data.h"
#include "layout/TESObjectWEAP_InstanceData.h"

// @f4 0x140347f60  bsmain/BSModelDB.h:365
namespace ns_TESObjectWEAP_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectWEAP_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_TESObjectWEAP_lambda_3763db3e_ctor

// @f4 0x140347f80  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectWEAP_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::TESObjectWEAP_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x140347fc0  shared/tesforms/objects/TESObjectWEAP.cpp:231
namespace ns_WeaponUtils_GetWeaponBoneName {
void WeaponUtils_InitializeArrays();
extern uint64_t WeaponUtils_weaponToWeaponBoneName[];
extern uint64_t WeaponUtils_InitializeArrays_data_12;

uint64_t* WeaponUtils_GetWeaponBoneName(int aeType)
{
    WeaponUtils_InitializeArrays();
    if ((unsigned)aeType <= WEAPON_TYPE_COUNT)
        return &WeaponUtils_weaponToWeaponBoneName[aeType];
    return &WeaponUtils_InitializeArrays_data_12;
}
}   // namespace ns_WeaponUtils_GetWeaponBoneName

// @f4 0x140348000  shared/tesforms/objects/TESObjectWEAP.cpp:244
namespace ns_WeaponUtils_IsWeaponAttachBone {
extern uint64_t FixedStrings_strShieldBone;
extern uint64_t FixedStrings_strQuiverBone;
extern uint64_t WeaponUtils_weaponToWeaponBoneName[12];

bool WeaponUtils_IsWeaponAttachBone(uint64_t* arNodeName) {
    uint64_t v = *arNodeName;
    bool bresult = v == FixedStrings_strShieldBone || v == FixedStrings_strQuiverBone;
    for (uint32_t i = 0; i < 12 && !bresult; ++i)
        bresult = v == WeaponUtils_weaponToWeaponBoneName[i];
    return bresult;
}
}   // namespace ns_WeaponUtils_IsWeaponAttachBone

// @f4 0x140348080  shared/tesforms/objects/TESObjectWEAP.cpp:2870
namespace ns_TESObjectWEAP_RangedData_ctor {
struct RangedData {
    void* pOverrideProjectile;
    float fFireSeconds;
    float fFiringRumbleLeftMotorStrength;
    float fFiringRumbleRightMotorStrength;
    float fFiringRumbleDuration;
    float fReloadSeconds;
    float fBoltChargeSeconds;
    float fSightedTransitionSeconds;
    int32_t fRumblePeriod;
    int32_t eRumblePattern;
    bool cNumProjectiles;
};

RangedData* TESObjectWEAP_RangedData_ctor(RangedData* object) {
    object->fFiringRumbleLeftMotorStrength = 0.5f;
    object->fFiringRumbleRightMotorStrength = 1.0f;
    object->pOverrideProjectile = nullptr;
    object->fFireSeconds = 0;
    object->fFiringRumbleDuration = 0.33f;
    object->fReloadSeconds = 0;
    object->fBoltChargeSeconds = 0;
    object->fSightedTransitionSeconds = 0.25f;
    object->fRumblePeriod = 0;
    object->eRumblePattern = 0;
    object->cNumProjectiles = true;
    return object;
}
}   // namespace ns_TESObjectWEAP_RangedData_ctor

// @f4 0x1403480c0  shared/tesforms/objects/TESObjectWEAP.cpp:2876
namespace BSStreamer {
struct ScrapStreamer {
  const unsigned char *begin;
  unsigned length;
  const unsigned char *pLoc;
  unsigned short usVersion;

  template <class T>
  void read(T &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *pLoc;
      ++pLoc;
    }
  }
};
}

struct VersionedRecord {
  unsigned __int64 reference;
  unsigned values[9];
  unsigned char flags;
};

void TESObjectWEAP_RangedData_LoadFrom(VersionedRecord &record, BSStreamer::ScrapStreamer &reader) {
  unsigned uiid = 0;
  reader.read(record.values[0]);
  reader.read(record.values[1]);
  reader.read(record.values[2]);
  reader.read(record.values[3]);
  reader.read(record.values[4]);
  if (reader.usVersion >= 85)
    reader.read(record.values[5]);
  if (reader.usVersion >= 102)
    reader.read(record.values[6]);
  reader.read(record.flags);
  if (reader.usVersion >= 80)
    reader.read(uiid);
  record.reference = uiid;
  if (reader.usVersion >= 126)
    reader.read(record.values[8]);
  if (reader.usVersion >= 126)
    reader.read(record.values[7]);
}

// @f4 0x1403483f0  shared/tesforms/objects/TESObjectWEAP.cpp:766
namespace ns_TESObjectWEAP_InstanceData_ctor {
// src: PC_PDB_2019 0x1403483f0

class TBO_InstanceData
{
public:
    TBO_InstanceData() { m_uiUnk08 = 0; }

    unsigned int m_uiUnk08;      // 0x08
    unsigned int m_uiUnk0c;      // 0x0c
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData();

        virtual void Unk() {}

        void* pAttackSound;             // 0x10
        void* pAttackSound2D;           // 0x18
        void* pAttackLoop;              // 0x20
        void* pAttackFailSound;         // 0x28
        void* pIdleSound;               // 0x30
        void* pEquipSound;              // 0x38
        void* pUnEquipSound;            // 0x40
        void* pFastEquipSound;          // 0x48
        void* pBlockBashData;           // 0x50
        void* pImpactDataSet;           // 0x58
        void* pNPCAddAmmoList;          // 0x60
        void* pAmmo;                    // 0x68
        void* pEquipSlot;               // 0x70
        void* pEffect;                  // 0x78
        void* pKeywords;                // 0x80
        void* pAimModel;                // 0x88
        void* pZoomData;                // 0x90
        void* pRangedData;              // 0x98
        void* pEnchantments;            // 0xa0
        void* pMaterialSwapA;           // 0xa8
        void* pDamageTypesA;            // 0xb0
        void* pActorValuesA;            // 0xb8
        float fAttackSeconds;           // 0xc0
        float fReloadSpeed;             // 0xc4
        float fSpeed;                   // 0xc8
        float fReach;                   // 0xcc
        float fMinRange;                // 0xd0
        float fMaxRange;                // 0xd4
        float fAttackDelaySec;          // 0xd8
        float fDamageToWeaponMult;      // 0xdc
        float fOutOfRangeDamageMult;    // 0xe0
        float fSecondaryDamage;         // 0xe4
        float fCriticalChargeBonus;     // 0xe8
        float fWeight;                  // 0xec
        float fSoundLevelMult;          // 0xf0
        float fAttackActionPointCost;   // 0xf4
        float fFullPowerSeconds;        // 0xf8
        float fMinPowerPerShot;         // 0xfc
        float fColorRemappingIndex;     // 0x100
        float fCriticalDamageMult;      // 0x104
        unsigned int eStaggerValue;     // 0x108
        unsigned int uiValue;           // 0x10c
        unsigned int uiFlags;           // 0x110
        unsigned int eSoundLevel;       // 0x114
        unsigned int eHitBehavior;      // 0x118
        void* pSkill;                   // 0x120
        void* pResistance;              // 0x128
        unsigned short usAmmoCapacity;  // 0x130
        unsigned short usAttackDamage;  // 0x132
        unsigned short usRank;          // 0x134
        unsigned char  cAccuracyBonus;  // 0x136
        char           eType;           // 0x137
    };
};

TESObjectWEAP::InstanceData::InstanceData()
{
    pAttackSound = 0;
    pAttackSound2D = 0;
    pAttackLoop = 0;
    pAttackFailSound = 0;
    pIdleSound = 0;
    pEquipSound = 0;
    pUnEquipSound = 0;
    pFastEquipSound = 0;
    pBlockBashData = 0;
    pImpactDataSet = 0;
    pNPCAddAmmoList = 0;
    pAmmo = 0;
    pEquipSlot = 0;
    pEffect = 0;
    pKeywords = 0;
    pAimModel = 0;
    pZoomData = 0;
    pRangedData = 0;
    pEnchantments = 0;
    pMaterialSwapA = 0;
    pDamageTypesA = 0;
    pActorValuesA = 0;
    fAttackSeconds = 0.3f;
    fReloadSpeed = 0.0f;
    fSpeed = 0.0f;
    fReach = 0.0f;
    fMinRange = 500.0f;
    fMaxRange = 2000.0f;
    fAttackDelaySec = 0.0f;
    fDamageToWeaponMult = 1.0f;
    fOutOfRangeDamageMult = 0.5f;
    fSecondaryDamage = 0.0f;
    fCriticalChargeBonus = 0.0f;
    fWeight = 0.0f;
    fSoundLevelMult = 1.0f;
    fAttackActionPointCost = 20.0f;
    fFullPowerSeconds = 0.0f;
    fMinPowerPerShot = 0.0f;
    fColorRemappingIndex = 3.402823466e+38f;
    fCriticalDamageMult = 2.0f;
    eStaggerValue = 2;
    uiValue = 0;
    uiFlags = 0x100;
    eSoundLevel = 1;
    eHitBehavior = 0;
    pSkill = 0;
    pResistance = 0;
    usAmmoCapacity = 0;
    usAttackDamage = 0;
    usRank = 0;
    cAccuracyBonus = 0;
    eType = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_ctor

// @f4 0x140348520  shared/tesforms/objects/TESObjectWEAP.cpp:771
namespace ns_TESObjectWEAP_InstanceData_dtor {
extern void* TESObjectWEAP_InstanceData_vftable[];
void TESObjectWEAP_InstanceData_Clear(void* apThis);
void TBO_InstanceData_dtor(void* apThis);

void TESObjectWEAP_InstanceData_dtor(void** apThis)
{
	*apThis = TESObjectWEAP_InstanceData_vftable;
	TESObjectWEAP_InstanceData_Clear(apThis);
	TBO_InstanceData_dtor(apThis);
}
}   // namespace ns_TESObjectWEAP_InstanceData_dtor

// @f4 0x140348550  shared/tesforms/objects/TESObjectWEAP.cpp:781
namespace ns_TESObjectWEAP_InstanceData_operator_assign {
// Assignment of a form's instance data: copies the plain fields, then makes
// the owned sub-objects match the source (copy into, create, or free).

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);

static inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual void Slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy(TESForm* source);

    void SetTemporary();
    bool IsTemporary() const { return (bool)((iFormFlags >> 14) & 1); }

    TESFileArray*    SourceFiles;        // +0x08
    uint32_t iFormFlags;              // +0x10
};

class BGSBlockBashData
{
public:
    virtual ~BGSBlockBashData();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void CopyFrom(BGSBlockBashData* source);
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void CopyFrom(BGSKeywordForm* source);

    uint64_t unk08;
    uint64_t pKeywordsA;
    int      uiNumKeywords;              // +0x18
};

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ItemArray;
struct Array98;

BGSBlockBashData* BGSBlockBashData_ctor(void* memory);
BGSKeywordForm* BGSKeywordForm_ctor(void* memory);
TESForm*     BGSAimModel_ctor(void* memory);
TESForm*     BGSZoomData_ctor(void* memory);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArray_CopyTo_EnchantmentItem(HeapArray* source, HeapArray* target);
void BSTArray_CopyTo_BGSMaterialSwap(HeapArray* source, HeapArray* target);
void CopyItemArray(ItemArray** target, ItemArray* source);
void BGSTypedFormValuePair_Clear(ItemArray** target);

struct InstanceData
{
    uint64_t     unk00;
    uint64_t     unk08;
    void*        unk10;
    void*        unk18;
    void*        unk20;
    void*        unk28;
    void*        unk30;
    void*        unk38;
    void*        unk40;
    void*        unk48;
    BGSBlockBashData* unk50;
    void*        unk58;
    void*        unk60;
    void*        unk68;
    void*        unk70;
    void*        unk78;
    BGSKeywordForm* unk80;
    TESForm*     unk88;
    TESForm*     unk90;
    Array98*     unk98;
    HeapArray*   unka0;
    HeapArray*   unka8;
    ItemArray*   unkb0;
    ItemArray*   unkb8;
    uint32_t     unkc0;
    uint32_t     unkc4;
    uint32_t     unkc8;
    uint32_t     unkcc;
    uint32_t     unkd0;
    uint32_t     unkd4;
    uint32_t     unkd8;
    uint32_t     unkdc;
    uint32_t     unke0;
    uint32_t     unke4;
    uint32_t     unke8;
    uint32_t     unkec;
    uint32_t     unkf0;
    uint32_t     unkf4;
    uint32_t     unkf8;
    uint32_t     unkfc;
    uint32_t     unk100;
    uint32_t     unk104;
    uint32_t     unk108;
    uint32_t     unk10c;
    uint32_t     unk110;
    uint32_t     unk114;
    uint32_t     unk118;
    uint64_t     unk120;
    uint64_t     unk128;
    uint16_t     unk130;
    uint16_t     unk132;
    uint16_t     unk134;
    uint8_t      unk136;
    uint8_t      unk137;

    void SetupBowData(Array98* source);
    InstanceData& TESObjectWEAP_InstanceData_operator_assign(const InstanceData& src);
};

InstanceData& InstanceData::TESObjectWEAP_InstanceData_operator_assign(const InstanceData& arData)
{
    unkc8 = arData.unkc8;
    unkc4 = arData.unkc4;
    unkcc = arData.unkcc;
    unkd0 = arData.unkd0;
    unkd4 = arData.unkd4;
    unkc0 = arData.unkc0;
    unkd8 = arData.unkd8;
    unkdc = arData.unkdc;
    unke0 = arData.unke0;
    unk110 = arData.unk110;
    unk118 = arData.unk118;
    unk120 = arData.unk120;
    unk128 = arData.unk128;
    unk130 = arData.unk130;
    unke4 = arData.unke4;
    unke8 = arData.unke8;
    unk104 = arData.unk104;
    unk137 = arData.unk137;
    unkec = arData.unkec;
    unk10c = arData.unk10c;
    unk132 = arData.unk132;
    unk134 = arData.unk134;
    unk58 = arData.unk58;
    unk68 = arData.unk68;
    unk60 = arData.unk60;
    unk70 = arData.unk70;
    unk78 = arData.unk78;
    unk10 = arData.unk10;
    unk18 = arData.unk18;
    unk20 = arData.unk20;
    unk28 = arData.unk28;
    unk30 = arData.unk30;
    unk38 = arData.unk38;
    unk40 = arData.unk40;
    unk48 = arData.unk48;
    unk114 = arData.unk114;
    unkf0 = arData.unkf0;
    unk136 = arData.unk136;
    unkf4 = arData.unkf4;
    unkf8 = arData.unkf8;
    unkfc = arData.unkfc;
    unk100 = arData.unk100;
    unk108 = arData.unk108;

    if (arData.unk98) {
        SetupBowData(arData.unk98);
    } else {
        HeapFree(unk98);
        unk98 = 0;
    }

    if (arData.unk80 && arData.unk80->uiNumKeywords != 0) {
        if (!unk80) {
            void* memory = HeapAllocate(0x20);
            unk80 = memory ? BGSKeywordForm_ctor(memory) : 0;
        }
        unk80->CopyFrom(arData.unk80);
    } else {
        delete unk80;
        unk80 = 0;
    }

    if (arData.unka0 && arData.unka0->size > 0) {
        if (!unka0) {
            HeapArray* a = (HeapArray*)HeapAllocate(0x18);
            if (a) {
                BSTArrayHeapAllocator_ctor(a);
                BSTArrayBase_ctor(a);
            } else {
                a = 0;
            }
            unka0 = a;
        }
        BSTArray_CopyTo_EnchantmentItem(arData.unka0, unka0);
    } else {
        HeapArray* a = unka0;
        if (a) {
            if (a->data) {
                a->Deallocate();
                a->size = 0;
            }
            BSTArrayBase_dtor(a);
            BSTArrayHeapAllocator_dtor(a);
            HeapFree(a);
        }
        unka0 = 0;
    }

    if (arData.unka8 && arData.unka8->size > 0) {
        if (!unka8) {
            HeapArray* a = (HeapArray*)HeapAllocate(0x18);
            if (a) {
                BSTArrayHeapAllocator_ctor(a);
                BSTArrayBase_ctor(a);
            } else {
                a = 0;
            }
            unka8 = a;
        }
        BSTArray_CopyTo_BGSMaterialSwap(arData.unka8, unka8);
    } else {
        HeapArray* a = unka8;
        if (a) {
            if (a->data) {
                a->Deallocate();
                a->size = 0;
            }
            BSTArrayBase_dtor(a);
            BSTArrayHeapAllocator_dtor(a);
            HeapFree(a);
        }
        unka8 = 0;
    }

    if (arData.unk50) {
        if (!unk50) {
            void* memory = HeapAllocate(0x18);
            unk50 = memory ? BGSBlockBashData_ctor(memory) : 0;
        }
        unk50->CopyFrom(arData.unk50);
    } else {
        delete unk50;
        unk50 = 0;
    }

    if (arData.unk88) {
        if (arData.unk88->IsTemporary()) {
            if (!unk88 || !unk88->IsTemporary()) {
                void* memory = HeapAllocate(0x60);
                unk88 = memory ? BGSAimModel_ctor(memory) : 0;
                unk88->SetTemporary();
            }
            unk88->Copy(arData.unk88);
        } else {
            if (unk88 && unk88->IsTemporary())
                delete unk88;
            unk88 = arData.unk88;
        }
    } else {
        if (unk88 && unk88->IsTemporary())
            delete unk88;
        unk88 = 0;
    }

    if (arData.unk90) {
        if (arData.unk90->IsTemporary()) {
            if (!unk90 || !unk90->IsTemporary()) {
                void* memory = HeapAllocate(0x40);
                unk90 = memory ? BGSZoomData_ctor(memory) : 0;
                unk90->SetTemporary();
            }
            unk90->Copy(arData.unk90);
        } else {
            if (unk90 && unk90->IsTemporary())
                delete unk90;
            unk90 = arData.unk90;
        }
    } else {
        if (unk90 && unk90->IsTemporary())
            delete unk90;
        unk90 = 0;
    }

    if (arData.unkb0)
        CopyItemArray(&unkb0, arData.unkb0);
    else
        BGSTypedFormValuePair_Clear(&unkb0);

    if (arData.unkb8)
        CopyItemArray(&unkb8, arData.unkb8);
    else
        BGSTypedFormValuePair_Clear(&unkb8);

    return *this;
}
}   // namespace ns_TESObjectWEAP_InstanceData_operator_assign

// @f4 0x140349070  shared/tesforms/objects/TESObjectWEAP.cpp:1470
namespace ns_TESObjectWEAP_InstanceData_Clear {
class InstanceData;
class BGSAimModel;
class BGSZoomData;

struct Memberb0_Object
{
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

class InstanceData
{

public:
	virtual void V0();
	virtual void GetKeywordData();
	virtual void DeleteKeywordData();
	virtual void CreateKeywordData();
	virtual void GetBlockBashData();
	virtual void DeleteBlockBashData();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	char pad08[0x80];
	BGSAimModel* pAimModel;
	BGSZoomData* pZoomData;
	unsigned __int64 pRangedData;
	char pada0[0x10];
	Memberb0_Object pDamageTypesA;
	Memberb8_Object pActorValuesA;
public:
    void Clear();
};

class BGSAimModel
{

public:
	virtual ~BGSAimModel();
	char pad08[0x8];
	unsigned int iFormFlags;
};

class BGSZoomData
{

public:
	virtual ~BGSZoomData();
	char pad08[0x8];
	unsigned int iFormFlags;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BGSTypedFormValuePair_Clear(void*);

void InstanceData::Clear()
{
	unsigned __int64 u982 = pRangedData;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u982, false);
	pRangedData = 0;
	DeleteKeywordData();
	V8();
	DeleteBlockBashData();
	BGSAimModel* p882 = pAimModel;
	if (p882)
	{
	if (((unsigned char)(p882->iFormFlags >> 0xe) & 1))
	{
	delete p882;
	pAimModel = 0;
	}
	}
	BGSZoomData* p902 = pZoomData;
	if (p902)
	{
	if (((unsigned char)(p902->iFormFlags >> 0xe) & 1))
	{
	delete p902;
	pZoomData = 0;
	}
	}
	BGSTypedFormValuePair_Clear(&pDamageTypesA);
	BGSTypedFormValuePair_Clear(&pActorValuesA);
}
}   // namespace ns_TESObjectWEAP_InstanceData_Clear

// @f4 0x1403492e0  shared/tesforms/objects/TESObjectWEAP.cpp:2740
namespace ns_TESObjectWEAP_InstanceData_GetKeywordData {
class BGSKeywordForm;

class TESObjectWEAP
{
public:
    class InstanceData
    {
    public:
        virtual ~InstanceData();
        virtual BGSKeywordForm* GetKeywordData() const;

        char pad08[0x78];
        BGSKeywordForm* pKeywords;  // 0x80
    };
};

// src: modding community (TBO_InstanceData::GetKeywordData, vtable slot 1)
BGSKeywordForm* TESObjectWEAP::InstanceData::GetKeywordData() const
{
    return pKeywords;
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetKeywordData

// @f4 0x1403492f0  shared/tesforms/objects/TESObjectWEAP.cpp:2746
namespace ns_TESObjectWEAP_InstanceData_CreateKeywordData {
class InstanceData;

class InstanceData
{

public:
	virtual void V0();
	virtual void V1();
	virtual void DeleteKeywordData();
	char pad08[0x78];
	unsigned __int64 pKeywords;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BGSKeywordForm_ctor(unsigned __int64);

void TESObjectWEAP_InstanceData_CreateKeywordData(InstanceData* apThis)
{
	apThis->DeleteKeywordData();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = BGSKeywordForm_ctor(r2);
	apThis->pKeywords = r3;
	return;
	}
	apThis->pKeywords = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateKeywordData

// @f4 0x140349370  shared/tesforms/objects/TESObjectWEAP.cpp:2753
namespace ns_TESObjectWEAP_InstanceData_DeleteKeywordData {
// src: reasoned (an owned object with a deleting destructor in slot 0)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm(); // slot 0
};

// src: RTTI (TESObjectWEAP::InstanceData)
struct InstanceData
{
    void TESObjectWEAP_InstanceData_DeleteKeywordData();

    uint8_t          unk00[0x80];
    BGSKeywordForm* pKeywords; // 0x80
};

// Virtual slot 2: deletes the extra data.
void InstanceData::TESObjectWEAP_InstanceData_DeleteKeywordData()
{
    if (pKeywords)
        delete pKeywords;
    pKeywords = NULL;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteKeywordData

// @f4 0x1403493b0  shared/tesforms/objects/TESObjectWEAP.cpp:2761
namespace ns_TESObjectWEAP_InstanceData_GetBlockBashData {
class BGSBlockBashData;
struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pAttackSound;
    uint64_t pAttackSound2D;
    uint64_t pAttackLoop;
    uint64_t pAttackFailSound;
    uint64_t pIdleSound;
    uint64_t pEquipSound;
    uint64_t pUnEquipSound;
    uint64_t pFastEquipSound;
    void* pBlockBashData;
};

void* TESObjectWEAP_InstanceData_GetBlockBashData(InstanceData* self) {
    return self->pBlockBashData;
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetBlockBashData

// @f4 0x1403493c0  shared/tesforms/objects/TESObjectWEAP.cpp:2767
namespace ns_TESObjectWEAP_InstanceData_CreateBlockBashData {
class InstanceData;

class InstanceData
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void DeleteBlockBashData();
	char pad08[0x48];
	unsigned __int64 pBlockBashData;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BGSBlockBashData_ctor(unsigned __int64);

void TESObjectWEAP_InstanceData_CreateBlockBashData(InstanceData* apThis)
{
	apThis->DeleteBlockBashData();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = BGSBlockBashData_ctor(r2);
	apThis->pBlockBashData = r3;
	return;
	}
	apThis->pBlockBashData = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateBlockBashData

// @f4 0x140349430  shared/tesforms/objects/TESObjectWEAP.cpp:2774
namespace ns_TESObjectWEAP_InstanceData_DeleteBlockBashData {
struct BGSBlockBashData {
    virtual ~BGSBlockBashData();
};

struct InstanceData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pAttackSound;
    uint64_t pAttackSound2D;
    uint64_t pAttackLoop;
    uint64_t pAttackFailSound;
    uint64_t pIdleSound;
    uint64_t pEquipSound;
    uint64_t pUnEquipSound;
    uint64_t pFastEquipSound;
    BGSBlockBashData* pBlockBashData;
};

void TESObjectWEAP_InstanceData_DeleteBlockBashData(InstanceData* owner) {
    if (owner->pBlockBashData != 0)
        delete owner->pBlockBashData;
    owner->pBlockBashData = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteBlockBashData

// @f4 0x140349460  shared/tesforms/objects/TESObjectWEAP.cpp:2782
namespace ns_TESObjectWEAP_InstanceData_GetEnchantmentArray {
struct InstanceData {
    char m_pad_0x0[0xa0];
    void* pEnchantments;
};

void* TESObjectWEAP_InstanceData_GetEnchantmentArray(InstanceData* self) { return self->pEnchantments; }
}   // namespace ns_TESObjectWEAP_InstanceData_GetEnchantmentArray

// @f4 0x140349470  shared/tesforms/objects/TESObjectWEAP.cpp:2788
namespace ns_TESObjectWEAP_InstanceData_CreateEnchantmentArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct InstanceData {
    uint8_t unk00[0xa0];
    void* pEnchantments;
};

extern "C" void TESObjectWEAP_InstanceData_CreateEnchantmentArray(InstanceData* self)
{
    reinterpret_cast<TBO_InstanceData*>(self)->DeleteEnchantmentArray();
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, false, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->pEnchantments = mem;
    } else {
        self->pEnchantments = nullptr;
    }
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateEnchantmentArray

// @f4 0x140349500  shared/tesforms/objects/TESObjectWEAP.cpp:2795
namespace ns_TESObjectWEAP_InstanceData_DeleteEnchantmentArray {
struct BSTArray_EnchantmentItem_ptr { void* pBuffer; char pad08[0x8]; unsigned int iSize; };   // the members used here
struct InstanceData { char pad00[0xa0]; BSTArray_EnchantmentItem_ptr* pEnchantments; };   // the members used here

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void TESObjectWEAP_InstanceData_DeleteEnchantmentArray(InstanceData* self)

{
  BSTArray_EnchantmentItem_ptr* value1;

  value1 = self->pEnchantments;
  if (value1 != 0) {
    if (value1->pBuffer != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      value1->iSize = 0;
    }
    BSTArrayBase_dtor((uint64_t)(reinterpret_cast<int64_t*>(value1) + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self->pEnchantments = nullptr;
    return;
  }
  self->pEnchantments = nullptr;
  return;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteEnchantmentArray

// @f4 0x1403495a0  shared/tesforms/objects/TESObjectWEAP.cpp:2803
namespace ns_TESObjectWEAP_InstanceData_GetMaterialSwapArray {
struct InstanceData {
    char m_pad_0x0[0xa8];
    void* pMaterialSwapA;
};

void* TESObjectWEAP_InstanceData_GetMaterialSwapArray(InstanceData* self) { return self->pMaterialSwapA; }
}   // namespace ns_TESObjectWEAP_InstanceData_GetMaterialSwapArray

// @f4 0x1403495b0  shared/tesforms/objects/TESObjectWEAP.cpp:2809
namespace ns_TESObjectWEAP_InstanceData_CreateMaterialSwapArray {
// src: PDB 1.10.155
struct TESLevItem;
struct TESAmmo;
struct SpellItem;

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* buffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate  // src: PDB 1.10.155
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);                 // BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);                          // BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
};


// src: PDB 1.10.155
namespace TESObjectWEAP {
    struct InstanceData : TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        void* pRangedData;
        void* pEnchantments;
        BSTArray<BGSMaterialSwap*>* pMaterialSwapA;

        // TESObjectWEAP::InstanceData::CreateMaterialSwapArray  // src: PDB 1.10.155
        virtual void CreateMaterialSwapArray();
    };
}

// TESObjectWEAP::InstanceData::CreateMaterialSwapArray  // src: PDB 1.10.155
void TESObjectWEAP::InstanceData::CreateMaterialSwapArray()
{
    DeleteMaterialSwapArray();
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSTArray<BGSMaterialSwap*>* array = (BSTArray<BGSMaterialSwap*>*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (array)
    {
        BSTArrayHeapAllocator_ctor(array);
        BSTArrayBase_ctor(array);
        pMaterialSwapA = array;
    }
    else
    {
        pMaterialSwapA = nullptr;
    }
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateMaterialSwapArray

// @f4 0x140349640  shared/tesforms/objects/TESObjectWEAP.cpp:2816
namespace ns_TESObjectWEAP_InstanceData_DeleteMaterialSwapArray {
struct BSTArray_BGSMaterialSwap_ptr { void* pBuffer; char pad08[0x8]; unsigned int iSize; };   // the members used here
struct InstanceData { char pad00[0xa8]; BSTArray_BGSMaterialSwap_ptr* pMaterialSwapA; };   // the members used here

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void TESObjectWEAP_InstanceData_DeleteMaterialSwapArray(InstanceData* self)

{
  BSTArray_BGSMaterialSwap_ptr* value1;

  value1 = self->pMaterialSwapA;
  if (value1 != 0) {
    if (value1->pBuffer != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      value1->iSize = 0;
    }
    BSTArrayBase_dtor((uint64_t)(reinterpret_cast<int64_t*>(value1) + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self->pMaterialSwapA = nullptr;
    return;
  }
  self->pMaterialSwapA = nullptr;
  return;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteMaterialSwapArray

// @f4 0x1403496e0  shared/tesforms/objects/TESObjectWEAP.cpp:2824
namespace ns_TESObjectWEAP_InstanceData_GetWeight {
struct InstanceData {
    char m_pad_0x0[0xec];
    float fWeight;
};

float TESObjectWEAP_InstanceData_GetWeight(InstanceData* self) { return self->fWeight; }
}   // namespace ns_TESObjectWEAP_InstanceData_GetWeight

// @f4 0x1403496f0  shared/tesforms/objects/TESObjectWEAP.cpp:2831
struct TESObjectWEAP_InstanceData {
    long long unk00;
    long long unk08;
    long long pAttackSound;
    long long pAttackSound2D;
    long long pAttackLoop;
    long long pAttackFailSound;
    long long pIdleSound;
    long long pEquipSound;
    long long pUnEquipSound;
    long long pFastEquipSound;
    long long pBlockBashData;
    long long pImpactDataSet;
    long long pNPCAddAmmoList;
    long long pAmmo;
    long long pEquipSlot;
    long long pEffect;
    long long pKeywords;
    long long pAimModel;
    long long pZoomData;
    long long pRangedData;
    long long pEnchantments;
    long long pMaterialSwapA;
    long long pDamageTypesA;
    long long pActorValuesA;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    unsigned char pad108;
    unsigned char pad109;
    unsigned char pad10a;
    unsigned char pad10b;
    unsigned int uiValue;
};

unsigned int TESObjectWEAP_InstanceData_GetValue(TESObjectWEAP_InstanceData* self)
{
    return self->uiValue;
}

// @f4 0x140349700  shared/tesforms/objects/TESObjectWEAP.cpp:2838
namespace ns_TESObjectWEAP_InstanceData_GetColorRemappingIndex {
float TESObjectWEAP_InstanceData_GetColorRemappingIndex(const layout::TESObjectWEAP_InstanceData* self)
{
    return self->fColorRemappingIndex;
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetColorRemappingIndex

// @f4 0x140349710  shared/tesforms/objects/TESObjectWEAP.cpp:2845
namespace ns_TESObjectWEAP_InstanceData_PostApplyMods {
class TESBoundObject;
// src: PC_PDB_2019 0x140349710
void WeaponUtils_FillInstanceAnimationTimes(void* obj, void* data);
struct Globals { uint8_t pad[0x10]; volatile uint32_t flags; };
extern Globals* pPlayer;
struct InstanceData { void PostApplyMods(const void* apObj); };
void InstanceData::PostApplyMods(const void* apObj)
{
    auto f = pPlayer->flags;
    if ((((unsigned char)(f >> 3)) & 1) && apObj)
        WeaponUtils_FillInstanceAnimationTimes((void*)apObj, this);
}
}   // namespace ns_TESObjectWEAP_InstanceData_PostApplyMods

// @f4 0x140349740  shared/tesforms/objects/TESObjectWEAP.cpp:1055
namespace ns_TESObjectWEAP_InstanceData_PostAttach3D {
class TESObjectREFR;
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

extern char TESObjectWEAP_AutomaticWeaponCombinationS;

struct Node
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual Node* IsNode();      // slot 4, +0x20
	char pad08[0x108 - 8];
	uint64_t m_uFlags;                     // 0x108
};

struct Target
{
	virtual void v0();
	virtual void Destroy();             // +8
	volatile long refCount;             // 0x08 (shared with vptr slot; see below)
};

struct NiAVObject
{
	virtual void v0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void v3();
	virtual Node* IsNode();      // +0x20
};

struct NiNode
{
	virtual void v0();
	virtual void DeleteThis();
	volatile long m_uiRefCount;             // 0x08
	char pad0c[0x108 - 0xc];
	uint64_t m_uFlags;                     // 0x108
};

struct Visitor
{
	NiNode** spnodeToCombine;
};

void TBO_InstanceData_PostAttach3D(void* self);
void BSVisit_TraverseScenegraphNodes_lambda_addf6805(void* node, Visitor* v);
void BSGraphics_Utility_CombineIntoCombinedTriShapes(NiNode* ref, bool a, int b, int c);

void TESObjectWEAP_InstanceData_PostAttach3D(void* self, NiAVObject* ap3D, TESObjectREFR* apRef)
{
	TBO_InstanceData_PostAttach3D(self);
	if (ap3D)
	{
		Node* pcurNode = ap3D->IsNode();
		if (pcurNode && TESObjectWEAP_AutomaticWeaponCombinationS)
		{
			if (pcurNode->IsNode())
			{
				NiNode* spnodeToCombine = 0;
				Visitor findNodeToCombine;
				findNodeToCombine.spnodeToCombine = &spnodeToCombine;
				BSVisit_TraverseScenegraphNodes_lambda_addf6805(pcurNode, &findNodeToCombine);
				BSGraphics_Utility_CombineIntoCombinedTriShapes(spnodeToCombine, true, 0, 0);
				spnodeToCombine->m_uFlags &= 0xffffffffbfffffffULL;
				NiNode* p = spnodeToCombine;
				if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
					p->DeleteThis();
			}
		}
	}
}
}   // namespace ns_TESObjectWEAP_InstanceData_PostAttach3D

// @f4 0x1403497f0  shared/tesforms/objects/TESObjectWEAP.cpp:1193
// The file a record is loaded from; only its format version is used here.
struct SourceFile
{
    char pad000[0x2B0];
    unsigned short m_currentform_sFormVersion;   // 0x2B0
};

// A form looked up by its identifier.
struct LinkedForm
{
    char pad00[0x14];
    unsigned int iFormID;            // 0x14
};

// The settings block filled from the record, field by field.
struct Settings
{
    char pad000[0x10];
    unsigned __int64 pAttackSound;       // 0x10
    unsigned __int64 pAttackSound2D;       // 0x18
    unsigned __int64 pAttackLoop;       // 0x20
    unsigned __int64 pAttackFailSound;       // 0x28
    unsigned __int64 pIdleSound;       // 0x30
    unsigned __int64 pEquipSound;       // 0x38
    unsigned __int64 pUnEquipSound;       // 0x40
    unsigned __int64 pFastEquipSound;       // 0x48
    char pad050[0x68 - 0x50];
    unsigned __int64 pAmmo;       // 0x68
    char pad070[0xC0 - 0x70];
    float fAttackSeconds;             // 0xC0
    float fReloadSpeed;             // 0xC4
    float fSpeed;             // 0xC8
    float fReach;             // 0xCC
    float fMinRange;             // 0xD0
    float fMaxRange;             // 0xD4
    float fAttackDelaySec;             // 0xD8
    float fDamageToWeaponMult;             // 0xDC
    float fOutOfRangeDamageMult;             // 0xE0
    float fSecondaryDamage;             // 0xE4
    char padE8[0xEC - 0xE8];
    float fWeight;             // 0xEC
    char padF0[0xF4 - 0xF0];
    float fAttackActionPointCost;             // 0xF4
    float fFullPowerSeconds;             // 0xF8
    float fMinPowerPerShot;             // 0xFC
    char pad100[0x108 - 0x100];
    unsigned int eStaggerValue;            // 0x108
    unsigned int uiValue;            // 0x10C
    unsigned int uiFlags;          // 0x110
    unsigned int eSoundLevel;            // 0x114
    unsigned int eHitBehavior;            // 0x118
    char pad11C[0x120 - 0x11C];
    unsigned __int64 pSkill;         // 0x120
    unsigned __int64 pResistance;         // 0x128
    unsigned short usAmmoCapacity;          // 0x130
    unsigned short usAttackDamage;          // 0x132
    unsigned short usRank;          // 0x134
    unsigned char cAccuracyBonus;           // 0x136
    unsigned char eType;           // 0x137
};

// A record's data and the read position in it.
struct RecordCursor
{
    char data[0x138];
    const char* position;       // 0x138
    unsigned short unk140;      // 0x140
};

bool TESFile_GetChunkData_uint(SourceFile* file, void* buffer, unsigned int size);
LinkedForm* ActorValue_RemapActorValueIndex(unsigned int formID);

// Copies sizeof(T) bytes from the cursor into the value, one byte at a time.
template <class T>
inline void ReadValue(RecordCursor& cursor, T& value)
{
    char* out = (char*)&value;
    for (unsigned int i = 0; i < sizeof(T); ++i)
    {
        out[i] = *cursor.position++;
    }
}

void TESObjectWEAP_Data_Load(Settings* settings, SourceFile* file)
{
    RecordCursor cursor;
    cursor.position = cursor.data;
    cursor.unk140 = 0;
    TESFile_GetChunkData_uint(file, cursor.data, 0x138);

    bool boldFlags = file->m_currentform_sFormVersion < 0x2E;

    unsigned int uiid;
    ReadValue(cursor, uiid);
    unsigned int linkIDA = 0;
    unsigned int uiresistance = 0;
    ReadValue(cursor, settings->fSpeed);
    if (file->m_currentform_sFormVersion >= 0x3D)
    {
        ReadValue(cursor, settings->fReloadSpeed);
    }
    ReadValue(cursor, settings->fReach);
    ReadValue(cursor, settings->fMinRange);
    ReadValue(cursor, settings->fMaxRange);
    ReadValue(cursor, settings->fAttackDelaySec);
    ReadValue(cursor, settings->fDamageToWeaponMult);
    if (file->m_currentform_sFormVersion < 0x57)
    {
        cursor.position += 4;
    }
    ReadValue(cursor, settings->fOutOfRangeDamageMult);
    ReadValue(cursor, settings->eHitBehavior);
    ReadValue(cursor, linkIDA);
    ReadValue(cursor, uiresistance);
    if (file->m_currentform_sFormVersion < 0x4E)
    {
        LinkedForm* formA = ActorValue_RemapActorValueIndex(linkIDA);
        settings->pSkill = formA ? (unsigned __int64)formA->iFormID : 0;
        LinkedForm* formB = ActorValue_RemapActorValueIndex(uiresistance);
        settings->pResistance = formB ? (unsigned __int64)formB->iFormID : 0;
    }
    else
    {
        settings->pSkill = linkIDA;
        settings->pResistance = uiresistance;
    }
    if (file->m_currentform_sFormVersion < 0x48)
    {
        settings->fAttackDelaySec = 0;
    }
    settings->pAmmo = uiid;

    if (boldFlags)
    {
        unsigned short oldFlags;
        ReadValue(cursor, oldFlags);
        settings->uiFlags = oldFlags & 0x34FF;
    }
    else
    {
        ReadValue(cursor, settings->uiFlags);
    }
    ReadValue(cursor, settings->usAmmoCapacity);
    if (file->m_currentform_sFormVersion < 0x43)
    {
        ReadValue(cursor, settings->cAccuracyBonus);
        cursor.position += 1;
    }
    if (file->m_currentform_sFormVersion < 0x4C)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->eType);
    if (boldFlags)
    {
        unsigned char extraFlags;
        ReadValue(cursor, extraFlags);
        settings->uiFlags |= (extraFlags & 0xBB) << 14;
    }
    if (file->m_currentform_sFormVersion < 0x4D)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->fSecondaryDamage);
    if (file->m_currentform_sFormVersion >= 0x36)
    {
        ReadValue(cursor, settings->fWeight);
        ReadValue(cursor, settings->uiValue);
        ReadValue(cursor, settings->usAttackDamage);
    }
    if (file->m_currentform_sFormVersion >= 0x37)
    {
        ReadValue(cursor, settings->eSoundLevel);
        ReadValue(cursor, uiid);
        settings->pAttackSound = uiid;
        ReadValue(cursor, uiid);
        settings->pAttackSound2D = uiid;
        ReadValue(cursor, uiid);
        settings->pAttackLoop = uiid;
        ReadValue(cursor, uiid);
        settings->pAttackFailSound = uiid;
        ReadValue(cursor, uiid);
        settings->pIdleSound = uiid;
        ReadValue(cursor, uiid);
        settings->pEquipSound = uiid;
        ReadValue(cursor, uiid);
        settings->pUnEquipSound = uiid;
        if (file->m_currentform_sFormVersion >= 0x7B)
        {
            ReadValue(cursor, uiid);
            settings->pFastEquipSound = uiid;
        }
    }
    unsigned short version = file->m_currentform_sFormVersion;
    if (version >= 0x43)
    {
        if (version < 0x6C)
        {
            float oldValue = 0.0f;
            ReadValue(cursor, oldValue);
            settings->cAccuracyBonus = (unsigned char)(unsigned int)oldValue;
        }
        else
        {
            ReadValue(cursor, settings->cAccuracyBonus);
        }
    }
    if (file->m_currentform_sFormVersion >= 0x4A)
    {
        ReadValue(cursor, settings->fAttackSeconds);
    }
    if (file->m_currentform_sFormVersion >= 0x4B)
    {
        ReadValue(cursor, settings->usRank);
    }
    if (file->m_currentform_sFormVersion >= 0x4D)
    {
        ReadValue(cursor, settings->fAttackActionPointCost);
    }
    if (file->m_currentform_sFormVersion >= 0x67)
    {
        ReadValue(cursor, settings->fFullPowerSeconds);
    }
    if (file->m_currentform_sFormVersion >= 0x69)
    {
        ReadValue(cursor, settings->fMinPowerPerShot);
    }
    if (file->m_currentform_sFormVersion >= 0x57)
    {
        ReadValue(cursor, settings->eStaggerValue);
    }
}

// @f4 0x14034a2c0  shared/tesforms/objects/TESObjectWEAP.cpp:1348
namespace ns_TESObjectWEAP_Data_LoadCriticalData {
// src: PC_PDB_2019 0x14034a2c0

class TESFile {
public:
    uint8_t unk00[0x2b0];
    uint16_t m_currentform_sFormVersion;

    bool GetChunkData(void* data, uint32_t maxSize);
};

namespace TESObjectWEAP {

struct Data {
    uint8_t unk00[0x78];
    uint64_t pEffect;
    uint8_t unk80[0x68];
    float fCriticalChargeBonus;
    uint8_t unkEC[0x18];
    float fCriticalDamageMult;
    uint8_t unk108[8];
    uint32_t uiFlags;

    void LoadCriticalData(TESFile* file);
};

struct ChunkReader {
    uint8_t BufferA[0x20];
    uint8_t* pLoc;
    uint16_t usVersion;

    uint8_t ReadByte() {
        return *pLoc++;
    }
    void Skip(int n) {
        pLoc += n;
    }
    void Read4(uint8_t* dst) {
        dst[0] = ReadByte();
        dst[1] = ReadByte();
        dst[2] = ReadByte();
        dst[3] = ReadByte();
    }
};

void Data::LoadCriticalData(TESFile* apFile) {
    ChunkReader buffer;
    buffer.usVersion = 0;
    buffer.pLoc = buffer.BufferA;
    apFile->GetChunkData(buffer.BufferA, 0x20);
    uint16_t ver = apFile->m_currentform_sFormVersion;
    bool boldData = ver < 0x2e;
    if (ver < 0x75) {
        buffer.Skip(2);
    } else {
        buffer.Read4(reinterpret_cast<uint8_t*>(&fCriticalDamageMult));
    }
    if (boldData) {
        buffer.Skip(2);
    }
    buffer.Read4(reinterpret_cast<uint8_t*>(&fCriticalChargeBonus));
    if (boldData) {
        bool b = buffer.ReadByte() != 0;
        if (b) {
            uiFlags |= 0x100;
        }
        buffer.Skip(3);
    }
    uint32_t uiid;
    buffer.Read4(reinterpret_cast<uint8_t*>(&uiid));
    pEffect = uiid;
}

}
}   // namespace ns_TESObjectWEAP_Data_LoadCriticalData

// @f4 0x14034a410  shared/tesforms/objects/TESObjectWEAP.cpp:1396
namespace ns_TESObjectWEAP_Data_Init {
struct PluginFile;
struct SoundDescriptor;

class SpellItem : public TESForm {};
class TESAmmo : public TESForm {};
class TESLevItem : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSProjectile : public TESForm {};

PluginFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* id, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);
SoundDescriptor* BGSAudio_GetSoundDescriptor_uint(uint32_t id);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId && owner)
        {
            TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

template<>
inline void FormLink<SoundDescriptor>::Resolve(TESForm* owner, uint32_t& formId)
{
    formId = id;
    if (formId && owner) {
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
        form = BGSAudio_GetSoundDescriptor_uint(formId);
    }
}

struct RangedData {
    FormLink<BGSProjectile> pOverrideProjectile;
};

struct Data {
    void* methods;
    uint32_t uiRefCount;
    FormLink<SoundDescriptor> pAttackSound;
    FormLink<SoundDescriptor> pAttackSound2D;
    FormLink<SoundDescriptor> pAttackLoop;
    FormLink<SoundDescriptor> pAttackFailSound;
    FormLink<SoundDescriptor> pIdleSound;
    FormLink<SoundDescriptor> pEquipSound;
    FormLink<SoundDescriptor> pUnEquipSound;
    FormLink<SoundDescriptor> pFastEquipSound;
    void* pBlockBashData;
    FormLink<BGSImpactDataSet> pImpactDataSet;
    FormLink<TESLevItem> pNPCAddAmmoList;
    FormLink<TESAmmo> pAmmo;
    void* pEquipSlot;
    FormLink<SpellItem> pEffect;
    void* pKeywords;
    FormLink<BGSAimModel> pAimModel;
    FormLink<BGSZoomData> pZoomData;
    RangedData* pRangedData;
    void* pEnchantments;
    void* pMaterialSwapA;
    void* pDamageTypesA;
    void* pActorValuesA;
    float fAttackSeconds, fReloadSpeed, fSpeed, fReach, fMinRange, fMaxRange, fAttackDelaySec;
    unsigned char otherWeaponStats[0x44];
    FormLink<ActorValueInfo> pSkill;
    FormLink<ActorValueInfo> pResistance;
    void Init(TESForm* owner);
};

// Normalize weapon data and resolve the file-local references in the instance.
void Data::Init(TESForm* apOwner)
{
    if (fSpeed <= 0) fSpeed = 1;
    if (fReloadSpeed <= 0) fReloadSpeed = 1;
    if (fAttackDelaySec < 0) fAttackDelaySec = 0;
    if (fReach <= 0) fReach = 1;
    uint32_t itempInt;
    pAmmo.Resolve(apOwner, itempInt);
    pNPCAddAmmoList.Resolve(apOwner, itempInt);
    pAttackSound.Resolve(apOwner, itempInt);
    pAttackSound2D.Resolve(apOwner, itempInt);
    pAttackLoop.Resolve(apOwner, itempInt);
    pAttackFailSound.Resolve(apOwner, itempInt);
    pIdleSound.Resolve(apOwner, itempInt);
    pEquipSound.Resolve(apOwner, itempInt);
    pUnEquipSound.Resolve(apOwner, itempInt);
    pFastEquipSound.Resolve(apOwner, itempInt);
    pEffect.Resolve(apOwner, itempInt);
    pImpactDataSet.Resolve(apOwner, itempInt);
    pAimModel.Resolve(apOwner, itempInt);
    pZoomData.Resolve(apOwner, itempInt);
    if (pSkill.form) pSkill.Resolve(apOwner, itempInt);
    if (pResistance.form) pResistance.Resolve(apOwner, itempInt);
    if (pRangedData && pRangedData->pOverrideProjectile.form)
        pRangedData->pOverrideProjectile.Resolve(apOwner, itempInt);
}
}   // namespace ns_TESObjectWEAP_Data_Init

// @f4 0x14034a920  shared/tesforms/objects/TESObjectWEAP.cpp:151
namespace ns_GetComponentsWEAP {
// The list of attach points an item offers for modifications.
class BGSAttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18;
};
}}

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28;
    BGSMod::Template::Items objectTemplate;   // 0x30
    uint64_t unk50, unk58, unk60;
};


// The first part of the class: up to the components this function returns.
class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    uint64_t unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0;
    uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210;
    uint64_t unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250;
    uint64_t unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290;
    uint64_t unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8, unk2D0;
    uint64_t unk2D8, unk2E0;
    BGSAttachParentArray attachParents;   // 0x2e8
};

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041,   // the attach parent points
    COMPONENT_ID_OBJT = 0x544a424f,   // the object template
    COMPONENT_ID_CINR = 0x524e4943,   // the instance naming rules
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a weapon, or null.
BaseFormComponent* GetComponentsWEAP(TESForm* apForm, unsigned int auiType)
{
    TESObjectWEAP* const item = static_cast<TESObjectWEAP*>(apForm);
    if (auiType == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (auiType == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (auiType == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (auiType == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace ns_GetComponentsWEAP

// @f4 0x14034a970  shared/tesforms/objects/TESObjectWEAP.cpp:695
namespace ns_TESObjectWEAP_RegisterWeaponFiredEvent {
void BSTEventSource_WeaponFiredEvent_RegisterSink(void* owner, void* object);

extern unsigned char WeaponUtils_WeaponFiredEventSource[];

void TESObjectWEAP_RegisterWeaponFiredEvent(void* apSink)
{
    BSTEventSource_WeaponFiredEvent_RegisterSink(WeaponUtils_WeaponFiredEventSource, apSink);
}
}   // namespace ns_TESObjectWEAP_RegisterWeaponFiredEvent

// @f4 0x14034a990  shared/tesforms/objects/TESObjectWEAP.cpp:701
namespace ns_TESObjectWEAP_UnregisterWeaponFiredEvent {
extern unsigned char WeaponUtils_WeaponFiredEventSource[];
void BSTEventSource_WeaponFiredEvent_UnregisterSink(void*, void*);

void TESObjectWEAP_UnregisterWeaponFiredEvent(void* apSink)
{
    BSTEventSource_WeaponFiredEvent_UnregisterSink(WeaponUtils_WeaponFiredEventSource, apSink);
}
}   // namespace ns_TESObjectWEAP_UnregisterWeaponFiredEvent

// @f4 0x14034a9b0  shared/tesforms/objects/TESObjectWEAP.cpp:707
namespace ns_TESObjectWEAP_SendWeaponFiredEvent {
// src: reasoned name

extern unsigned char WeaponUtils_WeaponFiredEventSource[];
void* BSTEventSource_WeaponFiredEvent_Notify(void*, void*);

void* TESObjectWEAP_SendWeaponFiredEvent(char* arEvt)
{
    return BSTEventSource_WeaponFiredEvent_Notify(WeaponUtils_WeaponFiredEventSource, arEvt);
}
}   // namespace ns_TESObjectWEAP_SendWeaponFiredEvent

// @f4 0x14034aec0  shared/tesforms/objects/TESObjectWEAP.cpp:1496
namespace ns_TESObjectWEAP_ctor {
extern void* TESFullName_vftable[];
extern void* BGSPreloadable_vftable[];
extern void* TESObjectWEAP_vftable_TESBoundObject[];
extern void* TESObjectWEAP_vftable_TESFullName[];
extern void* TESObjectWEAP_vftable_BGSModelMaterialSwap[];
extern void* TESObjectWEAP_vftable_TESIcon[];
extern void* TESObjectWEAP_vftable_TESEnchantableForm[];
extern void* TESObjectWEAP_vftable_BGSDestructibleObjectForm[];
extern void* TESObjectWEAP_vftable_BGSEquipType[];
extern void* TESObjectWEAP_vftable_BGSPreloadable[];
extern void* TESObjectWEAP_vftable_BGSMessageIcon[];
extern void* TESObjectWEAP_vftable_BGSPickupPutdownSounds[];
extern void* TESObjectWEAP_vftable_BGSBlockBashData[];
extern void* TESObjectWEAP_vftable_BaseFormComponent[];
extern void* TESObjectWEAP_vftable_IKeywordFormBase[];
extern void* TESObjectWEAP_vftable_TESDescription[];
extern void* TESObjectWEAP_vftable_BGSInstanceNamingRulesForm[];
extern void* TESObjectWEAP_Data_vftable[];
struct Part70{void* StringData;void BGSLocalizedString_ctor();};
struct Part78{void* field00; void* cModel; void* pTexturesA; void* pMaterialsA; void* pAddonsA; void* field28; void* pSwapForm; void* field38;void BGSModelMaterialSwap_ctor();};
struct Partb8{void* field00; void* TextureName;void TESIcon_ctor();};
struct Partc8{void* field00; void* pFormEnchanting; void* field10;void TESEnchantableForm_ctor();};
struct Parte0{void* field00; void* pData;void BGSDestructibleObjectForm_ctor();};
struct Partf0{void* field00; void* pEquipSlot;void BGSEquipType_ctor();};
struct Part108{void* field00; void* field08; void* Icon_TextureName;void BGSMessageIcon_ctor();};
struct Part120{void* field00; void* pPickupSound; void* pPutdownSound;void BGSPickupPutdownSounds_ctor();};
struct Part138{void* field00; void* pBlockBashImpactDataSet; void* pAltBlockMaterialType;void BGSBlockBashData_ctor();};
struct Part150{void* field00; void* field08; void* pKeywordsA; void* field18;void BGSKeywordForm_ctor();};
struct Part170{void* field00; void* field08; void* field10;void TESDescription_ctor();};
struct Part188{void* field00; void* pInstanceNamingRules;void BGSInstanceNamingRulesForm_ctor();};
struct Part198{void* field00; void* field08; void* pAttackSound; void* pAttackSound2D; void* pAttackLoop; void* pAttackFailSound; void* pIdleSound; void* pEquipSound; void* pUnEquipSound; void* pFastEquipSound; void* pBlockBashData; void* pImpactDataSet; void* pNPCAddAmmoList; void* pAmmo; void* pEquipSlot; void* pEffect; void* pKeywords; void* pAimModel; void* pZoomData; void* pRangedData; void* pEnchantments; void* pMaterialSwapA; void* pDamageTypesA; void* pActorValuesA; void* fieldc0; void* fieldc8; void* fieldd0; void* fieldd8; void* fielde0; void* fielde8; void* fieldf0; void* fieldf8; void* field100; void* field108; void* field110; void* field118; void* pSkill; void* pResistance; void* field130;void TESObjectWEAP_InstanceData_ctor();};
struct Part2e8{void* field00;void BGSAttachParentArray_ctor();};
struct TESObjectWEAP{void* vtable;unsigned long long SourceFiles,unk10;unsigned short sInGameFormFlags;unsigned char cFormType,unk1b;unsigned unk1c;unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long ObjectTemplate_ItemA_pBuffer; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long PreviewTransform_pTransform; unsigned long long SoundTagComponent;void* vt068;Part70 strFullName;Part78 part78;Partb8 partb8;Partc8 partc8;Parte0 parte0;Partf0 partf0;void* vt100;Part108 part108;Part120 part120;Part138 part138;Part150 part150;Part170 part170;Part188 part188;Part198 WeaponData;void* p1stPersonModel;unsigned long long pTemplate,pEmbeddedWeaponMod;Part2e8 part2e8;void TESBoundObject_ctor();void TESObjectWEAP_InitializeData();TESObjectWEAP* TESObjectWEAP_ctor();};
TESObjectWEAP* TESObjectWEAP::TESObjectWEAP_ctor(){TESBoundObject_ctor();vt068=TESFullName_vftable;strFullName.BGSLocalizedString_ctor();part78.BGSModelMaterialSwap_ctor();partb8.TESIcon_ctor();partc8.TESEnchantableForm_ctor();parte0.BGSDestructibleObjectForm_ctor();partf0.BGSEquipType_ctor();vt100=BGSPreloadable_vftable;part108.BGSMessageIcon_ctor();part120.BGSPickupPutdownSounds_ctor();part138.BGSBlockBashData_ctor();part150.BGSKeywordForm_ctor();part170.TESDescription_ctor();part188.BGSInstanceNamingRulesForm_ctor();vtable=TESObjectWEAP_vftable_TESBoundObject;vt068=TESObjectWEAP_vftable_TESFullName;part78.field00=TESObjectWEAP_vftable_BGSModelMaterialSwap;partb8.field00=TESObjectWEAP_vftable_TESIcon;partc8.field00=TESObjectWEAP_vftable_TESEnchantableForm;parte0.field00=TESObjectWEAP_vftable_BGSDestructibleObjectForm;partf0.field00=TESObjectWEAP_vftable_BGSEquipType;vt100=TESObjectWEAP_vftable_BGSPreloadable;part108.field00=TESObjectWEAP_vftable_BGSMessageIcon;part120.field00=TESObjectWEAP_vftable_BGSPickupPutdownSounds;part138.field00=TESObjectWEAP_vftable_BGSBlockBashData;part150.field00=TESObjectWEAP_vftable_BaseFormComponent;part150.field08=TESObjectWEAP_vftable_IKeywordFormBase;part170.field00=TESObjectWEAP_vftable_TESDescription;part188.field00=TESObjectWEAP_vftable_BGSInstanceNamingRulesForm;WeaponData.TESObjectWEAP_InstanceData_ctor();WeaponData.field00=TESObjectWEAP_Data_vftable;p1stPersonModel=0;part2e8.BGSAttachParentArray_ctor();cFormType=0x2b;TESObjectWEAP_InitializeData();return this;}
}   // namespace ns_TESObjectWEAP_ctor

// @f4 0x14034b0c0  shared/tesforms/objects/TESObjectWEAP.cpp:1504
namespace ns_TESObjectWEAP_dtor {
extern uint8_t BaseFormComponent_vftable[];
extern uint8_t TESObjectWEAP_InstanceData_vftable[];
extern uint8_t TESObjectWEAP_vftable_TESBoundObject[];
extern uint8_t TESObjectWEAP_vftable_TESFullName[];
extern uint8_t TESObjectWEAP_vftable_BGSModelMaterialSwap[];
extern uint8_t TESObjectWEAP_vftable_TESIcon[];
extern uint8_t TESObjectWEAP_vftable_TESEnchantableForm[];
extern uint8_t TESObjectWEAP_vftable_BGSDestructibleObjectForm[];
extern uint8_t TESObjectWEAP_vftable_BGSEquipType[];
extern uint8_t TESObjectWEAP_vftable_BGSPreloadable[];
extern uint8_t TESObjectWEAP_vftable_BGSMessageIcon[];
extern uint8_t TESObjectWEAP_vftable_BGSPickupPutdownSounds[];
extern uint8_t TESObjectWEAP_vftable_BGSBlockBashData[];
extern uint8_t TESObjectWEAP_vftable_BaseFormComponent[];
extern uint8_t TESObjectWEAP_vftable_IKeywordFormBase[];
extern uint8_t TESObjectWEAP_vftable_TESDescription[];
extern uint8_t TESObjectWEAP_vftable_BGSInstanceNamingRulesForm[];
extern void BGSAttachParentArray_dtor(uint64_t);
extern void BGSModelMaterialSwap_dtor(uint64_t);
extern void BGSDestructibleObjectForm_dtor(uint64_t);
extern void BGSKeywordForm_dtor(uint64_t);
extern void BGSMessageIcon_dtor(uint64_t);
extern void BGSPickupPutdownSounds_dtor(uint64_t);
extern void TESTexture_dtor(uint64_t);
extern void TBO_InstanceData_dtor(uint64_t);
extern void TESBoundObject_dtor(uint64_t);
extern void TESObjectWEAP_InstanceData_Clear(uint64_t);
extern void TESObjectWEAP_ClearData(void);
extern void BSFixedStringCS_dtor(uint64_t);

void TESObjectWEAP_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESBoundObject);
  self[0xd] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESFullName);
  self[0xf] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSModelMaterialSwap);
  self[0x17] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESIcon);
  self[0x19] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESEnchantableForm);
  self[0x1c] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSDestructibleObjectForm);
  self[0x1e] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSEquipType);
  self[0x20] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSPreloadable);
  self[0x21] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSMessageIcon);
  self[0x24] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSPickupPutdownSounds);
  self[0x27] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSBlockBashData);
  self[0x2a] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BaseFormComponent);
  self[0x2b] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_IKeywordFormBase);
  self[0x2e] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESDescription);
  self[0x31] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSInstanceNamingRulesForm);
  TESObjectWEAP_ClearData();
  BGSAttachParentArray_dtor((uint64_t)(self + 0x5d));
  self[0x33] = reinterpret_cast<uint64_t>(TESObjectWEAP_InstanceData_vftable);
  TESObjectWEAP_InstanceData_Clear((uint64_t)(self + 0x33));
  TBO_InstanceData_dtor((uint64_t)(self + 0x33));
  self[0x31] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  self[0x2e] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSKeywordForm_dtor((uint64_t)(self + 0x2a));
  self[0x27] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSPickupPutdownSounds_dtor((uint64_t)(self + 0x24));
  BGSMessageIcon_dtor((uint64_t)(self + 0x21));
  self[0x20] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  self[0x1e] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSDestructibleObjectForm_dtor((uint64_t)(self + 0x1c));
  self[0x19] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESTexture_dtor((uint64_t)(self + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(self + 0xf));
  BSFixedStringCS_dtor((uint64_t)(self + 0xe));
  self[0xd] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESBoundObject_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_TESObjectWEAP_dtor

// @f4 0x14034b290  shared/tesforms/objects/TESObjectWEAP.cpp:1510
namespace ns_TESObjectWEAP_InitializeData {
struct WeaponTemplate;
struct WeaponAttachment;

extern __declspec(thread) int32_t etMemContextS;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern WeaponTemplate* WeaponEquipSlot_pForm;

void* TESObjectWEAP_InstanceData_ctor(void* instance);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class TESObjectWEAP
{
public:
    class Data
    {
    public:
        struct Dispatch
        {
            void* (*destroy)(Data*, uint32_t);
        };

        const Dispatch* dispatch;
        long uiRefCount;

        Data() throw()
        {
            TESObjectWEAP_InstanceData_ctor(this);
            extern const Dispatch TESObjectWEAP_Data_vftable;
            dispatch = &TESObjectWEAP_Data_vftable;
        }
    };

    void InitializeData();

private:
    template <class T>
    T& Field(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<uint8_t*>(this) + offset);
    }

    const Data::Dispatch* DataDispatch() { return Field<const Data::Dispatch*>(0x198); }
    Data* EmbeddedData() { return reinterpret_cast<Data*>(reinterpret_cast<uintptr_t>(this) + 0x198); }
    WeaponAttachment*& FirstAttachment() { return Field<WeaponAttachment*>(0x2d8); }
    WeaponAttachment*& SecondAttachment() { return Field<WeaponAttachment*>(0x2e0); }
    WeaponTemplate*& Template() { return Field<WeaponTemplate*>(0xf8); }
};

void TESObjectWEAP::InitializeData()
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    if (EmbeddedData()->uiRefCount)
        _InterlockedDecrement(&EmbeddedData()->uiRefCount);

    Data* data = EmbeddedData();
    DataDispatch()->destroy(data, 0);
    if (data)
        new (data) Data;
    _InterlockedIncrement(&EmbeddedData()->uiRefCount);

    FirstAttachment() = 0;
    SecondAttachment() = 0;
    WeaponTemplate* weaponTemplate = 0;
    if (!TESDataHandler_bSaveLoad)
        weaponTemplate = WeaponEquipSlot_pForm;
    Template() = weaponTemplate;
    allocation.Leave();
}
}   // namespace ns_TESObjectWEAP_InitializeData

// @f4 0x14034c0b0  shared/tesforms/objects/TESObjectWEAP.cpp:1567
namespace ns_TESObjectWEAP_InitItemImpl {
// src: target RTTI descriptors identify TESForm, TESObjectWEAP and BGSMod::Attachment::Mod.
class TESForm {public:virtual ~TESForm();unsigned f8,fc,iFormFlags,iFormID;void* GetFile(int);void InitItem();void SetInitialized(bool);bool IsDeleted()const{return (iFormFlags>>3)&1;}};
namespace BGSMod{namespace Attachment{class Mod:public TESForm{};}}
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);extern bool bForceNPCsUseAmmo_uValue_str;
struct Part {void* p;void BGSTypedFormValuePair_InitItem(TESForm*);void TESObjectWEAP_Data_Init(TESForm*);void BGSModelMaterialSwap_ClearDataComponent();void BGSModelMaterialSwap_InitializeDataComponent();};
struct BGSModelMaterialSwap {virtual void v0();virtual void GetFormComponentType();virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent(TESForm*);};
class TESObjectWEAP:public TESForm {public:
void* p18;void* p20;void* p28;void* p30;void* ObjectTemplate_ItemA_pBuffer;void* p40;void* p48;void* p50;void* PreviewTransform_pTransform;void* p60;void* p68;void* strFullName;Part p78;void* cModel;void* pTexturesA;void* pMaterialsA;void* pAddonsA;void* pa0;void* pSwapForm;void* pb0;void* pb8;void* TextureName;void* pc8;void* pFormEnchanting;void* pd8;void* pe0;void* pData;void* pf0;void* pEquipSlot;void* p100;void* p108;void* p110;void* Icon_TextureName;void* p120;void* pPickupSound;void* pPutdownSound;void* p138;void* pBlockBashImpactDataSet;void* pAltBlockMaterialType;void* p150;void* p158;void* pKeywordsA;void* p168;void* p170;void* p178;void* p180;void* p188;void* pInstanceNamingRules;Part p198;void* p1a0;void* WeaponData_pAttackSound;void* WeaponData_pAttackSound2D;void* WeaponData_pAttackLoop;void* WeaponData_pAttackFailSound;void* WeaponData_pIdleSound;void* WeaponData_pEquipSound;void* WeaponData_pUnEquipSound;void* WeaponData_pFastEquipSound;void* WeaponData_pBlockBashData;void* WeaponData_pImpactDataSet;void* WeaponData_pNPCAddAmmoList;void* WeaponData_pAmmo;void* WeaponData_pEquipSlot;void* WeaponData_pEffect;void* WeaponData_pKeywords;void* WeaponData_pAimModel;void* WeaponData_pZoomData;void* WeaponData_pRangedData;void* WeaponData_pEnchantments;void* WeaponData_pMaterialSwapA;Part WeaponData_pDamageTypesA;Part WeaponData_pActorValuesA;void* p258;void* p260;void* p268;void* p270;void* p278;void* p280;void* p288;void* p290;void* p298;void* p2a0;unsigned WeaponData_uiFlags,WeaponData_eSoundLevel;void* p2b0;void* WeaponData_pSkill;void* WeaponData_pResistance;void* p2c8;BGSModelMaterialSwap* p1stPersonModel;TESObjectWEAP* pTemplate;BGSMod::Attachment::Mod* pEmbeddedWeaponMod;bool HasFlag19()const{return (WeaponData_uiFlags>>19)&1;}void CopyFromTemplate();void InitItemImpl();};
void TESObjectWEAP::InitItemImpl(){if(IsDeleted())return;
 WeaponData_pDamageTypesA.BGSTypedFormValuePair_InitItem(this);WeaponData_pActorValuesA.BGSTypedFormValuePair_InitItem(this);
 unsigned uitempint=0;
 if(pEmbeddedWeaponMod){uitempint=(unsigned)(size_t)pEmbeddedWeaponMod;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));pEmbeddedWeaponMod=dynamic_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(uitempint));}}
 if(pTemplate){uitempint=(unsigned)(size_t)pTemplate;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));pTemplate=dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(uitempint));}}
 if(pTemplate){if(!pTemplate->IsDeleted())pTemplate->InitItem();CopyFromTemplate();}
 else{if(p1stPersonModel)p1stPersonModel->InitComponent(this);p198.TESObjectWEAP_Data_Init(this);if(bForceNPCsUseAmmo_uValue_str)WeaponData_uiFlags|=2;}
 WeaponData_pEquipSlot=pEquipSlot;
 if(HasFlag19()){p78.BGSModelMaterialSwap_ClearDataComponent();p78.BGSModelMaterialSwap_InitializeDataComponent();}
 SetInitialized(true);
}
}   // namespace ns_TESObjectWEAP_InitItemImpl

// @f4 0x14034c250  shared/tesforms/objects/TESObjectWEAP.cpp:1887
namespace ns_TESObjectWEAP_CopyHelper {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// The member at 0x08 of the extra data; the class is not identified yet.
class BSFixedString {
public:
    int BSFixedString_QLength();

    void* pData;
};

// Extra data the object owns at 0x2d0 (0x40 bytes); the class is not identified yet.
class BGSModelMaterialSwap {
public:
    virtual ~BGSModelMaterialSwap();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void CopyComponent(BGSModelMaterialSwap* source);

    BSFixedString cModel;
};

BGSModelMaterialSwap* BGSModelMaterialSwap_ctor(void* memory);

// The member at 0x198; the class is not identified yet.
class Data {
public:
    void TESObjectWEAP_InstanceData_operator_assign(Data* source);

    void* unk00;
};

// The object being copied; the class is not identified yet.
class BGSAimModel;
class BGSZoomData;
class TESObjectWEAP {
public:
    bool IsFlag3Set() const { return (iFormFlags >> 3) & 1; }
    bool IsFlag14Set() const { return (iFormFlags >> 14) & 1; }

    int TESObjectWEAP_GetMeleeAttackSpeed();
    void TESObjectWEAP_SetMeleeAttackSpeed(int value);
    void TESObjectWEAP_CopyHelper(TESObjectWEAP* source);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName;
    uint64_t unk78;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unka0;
    uint64_t pSwapForm;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t TextureName;
    uint64_t unkc8;
    uint64_t pFormEnchanting;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t pData;
    uint64_t unkf0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    Data unk198;
    uint64_t unk1a0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    uint64_t WeaponData_pAmmo;
    uint64_t WeaponData_pEquipSlot;
    uint64_t WeaponData_pEffect;
    uint64_t WeaponData_pKeywords;
    BGSAimModel* WeaponData_pAimModel;
    BGSZoomData* WeaponData_pZoomData;
    uint64_t WeaponData_pRangedData;
    uint64_t WeaponData_pEnchantments;
    uint64_t WeaponData_pMaterialSwapA;
    uint64_t WeaponData_pDamageTypesA;
    uint64_t WeaponData_pActorValuesA;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t WeaponData_pSkill;
    uint64_t WeaponData_pResistance;
    uint64_t unk2c8;
    BGSModelMaterialSwap* p1stPersonModel;
    TESObjectWEAP* pTemplate;
    void* pEmbeddedWeaponMod;
};

// Copies the value at 0x2e0, keeps the extra data at 0x2d0 in step with the source's (creating it when bit 14 is
// set or the source has entries, deleting it otherwise), clears 0x220/0x228 unless bit 3 is set, then copies the
// member at 0x198.
void TESObjectWEAP::TESObjectWEAP_CopyHelper(TESObjectWEAP* apCopy)
{
    pEmbeddedWeaponMod = apCopy->pEmbeddedWeaponMod;
    if (IsFlag14Set() || (apCopy->p1stPersonModel && apCopy->p1stPersonModel->cModel.BSFixedString_QLength() != 0)) {
        if (!p1stPersonModel) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* memory = MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
            p1stPersonModel = memory ? BGSModelMaterialSwap_ctor(memory) : nullptr;
        }
    } else if (!IsFlag14Set() && p1stPersonModel && !(apCopy->p1stPersonModel && apCopy->p1stPersonModel->cModel.BSFixedString_QLength() != 0)) {
        delete p1stPersonModel;
        p1stPersonModel = nullptr;
    }
    if (p1stPersonModel && (apCopy->p1stPersonModel && apCopy->p1stPersonModel->cModel.BSFixedString_QLength() != 0)) {
        p1stPersonModel->CopyComponent(apCopy->p1stPersonModel);
    }
    if (!IsFlag3Set()) {
        WeaponData_pAimModel = nullptr;
        WeaponData_pZoomData = nullptr;
    }
    unk198.TESObjectWEAP_InstanceData_operator_assign(&apCopy->unk198);
    TESObjectWEAP_SetMeleeAttackSpeed(apCopy->TESObjectWEAP_GetMeleeAttackSpeed());
}
}   // namespace ns_TESObjectWEAP_CopyHelper

// @f4 0x14034c3d0  shared/tesforms/objects/TESObjectWEAP.cpp:1995
#pragma push_macro("OFS")
#pragma push_macro("SUB")
namespace ns_TESObjectWEAP_CopyFromTemplate {
// src: PC_PDB_2019 0x14034c3d0
class BGSModelMaterialSwap { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESTexture { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSDestructibleObjectForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSMessageIcon { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSPickupPutdownSounds { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSBlockBashData { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSKeywordForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESDescription { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class BGSInstanceNamingRulesForm { public: virtual void CopyComponent(BaseFormComponent* apCopyFC); };
class TESObjectWEAP {
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void* GetObjectTemplate();
    void CopyFromTemplate();
    void CopyHelper(TESObjectWEAP* apTemplate);
    char pad[0x2d8 - 8];
    TESObjectWEAP* pTemplate;
};


#define OFS(p, o) ((BaseFormComponent*)((p) ? (char*)(p) + (o) : 0))
#define SUB(T, o) ((T*)((char*)this + (o)))

void TESObjectWEAP::CopyFromTemplate()
{
    if (!pTemplate)
        return;
    SUB(BGSModelMaterialSwap, 0x78)->BGSModelMaterialSwap::CopyComponent(OFS(pTemplate, 0x78));
    SUB(TESTexture, 0xb8)->TESTexture::CopyComponent(OFS(pTemplate, 0xb8));
    SUB(BGSDestructibleObjectForm, 0xe0)->BGSDestructibleObjectForm::CopyComponent(OFS(pTemplate, 0xe0));
    SUB(BGSMessageIcon, 0x108)->BGSMessageIcon::CopyComponent(OFS(pTemplate, 0x108));
    SUB(BGSPickupPutdownSounds, 0x120)->BGSPickupPutdownSounds::CopyComponent(OFS(pTemplate, 0x120));
    SUB(BGSBlockBashData, 0x138)->BGSBlockBashData::CopyComponent(OFS(pTemplate, 0x138));
    SUB(BGSKeywordForm, 0x150)->BGSKeywordForm::CopyComponent(OFS(pTemplate, 0x150));
    SUB(TESDescription, 0x170)->TESDescription::CopyComponent(OFS(pTemplate, 0x170));
    SUB(BGSInstanceNamingRulesForm, 0x188)->BGSInstanceNamingRulesForm::CopyComponent(OFS(pTemplate, 0x188));
    void* sub = (char*)this + 0x30;
    ((BGSMod::Template::Items *)sub)->CopyComponent((BaseFormComponent *)pTemplate->GetObjectTemplate(), (TESForm *)this);
    CopyHelper(pTemplate);
}
}   // namespace ns_TESObjectWEAP_CopyFromTemplate
#pragma pop_macro("OFS")
#pragma pop_macro("SUB")

// @f4 0x14034c570  shared/tesforms/objects/tesobjectweapbridge.cxx:735
namespace ns_TESObjectWEAP_CreateInstanceData {

class TESObjectWEAP {
public:
    virtual TBO_InstanceData* CreateInstanceData(TBO_InstanceData const* apCopyFrom) const;
    uint8_t unk08[0x190];
    uint8_t WeaponData[0x138];
};

struct TESObjectWEAP_InstanceData {
    uint8_t base[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" {
    void MemoryManager_UpdateInitState(void* manager, int* state);
    void* MemoryManager_Allocate(void* manager, uint64_t size, unsigned int alignment, bool inPlace);
    TESObjectWEAP_InstanceData* TESObjectWEAP_InstanceData_ctor(TESObjectWEAP_InstanceData* instance);
    TESObjectWEAP_InstanceData& TESObjectWEAP_InstanceData_operator_assign(TESObjectWEAP_InstanceData* instance, const TESObjectWEAP_InstanceData* source);
}

// src: PC_PDB_2019 0x14034c570
TBO_InstanceData* TESObjectWEAP::CreateInstanceData(TBO_InstanceData const* apCopyFrom) const
{
    TESObjectWEAP_InstanceData* pretdata;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, false);
    if (memory)
        pretdata = TESObjectWEAP_InstanceData_ctor((TESObjectWEAP_InstanceData*)memory);
    else
        pretdata = 0;

    if (apCopyFrom)
        TESObjectWEAP_InstanceData_operator_assign(pretdata, (const TESObjectWEAP_InstanceData*)apCopyFrom);
    else
        TESObjectWEAP_InstanceData_operator_assign(pretdata, (const TESObjectWEAP_InstanceData*)((uint8_t*)this + 0x198));
    return (TBO_InstanceData*)pretdata;
}
}   // namespace ns_TESObjectWEAP_CreateInstanceData

// @f4 0x14034c600  shared/tesforms/objects/TESObjectWEAP.cpp:2733
namespace ns_TESObjectWEAP_GetDefaultKeyword {
// TESObjectWEAP_GetDefaultKeyword: the pointer at +0x788 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    void*    value;  // 788
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESObjectWEAP_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}
}   // namespace ns_TESObjectWEAP_GetDefaultKeyword

// @f4 0x14034c620  shared/tesforms/objects/TESObjectWEAP.cpp:2295
namespace ns_TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot {
namespace BGSMod { namespace Attachment { class Mod; } }
class BGSEquipSlot;
template <class T> class BSScrapArray;

class TESObjectWEAP {
public:
    static TESObjectWEAP* FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA);
};

enum ForEachResult { Stop = 0, Continue = 1 };

struct WeaponArray {
    TESObjectWEAP** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    struct iterator { TESObjectWEAP** p; iterator(TESObjectWEAP** a) : p(a) {} bool operator!=(const iterator& o) const { return p != o.p; } void operator++() { ++p; } TESObjectWEAP*& operator*() const { return *p; } };
    iterator begin() { return !size ? 0 : data; }
    iterator end() { return !size ? 0 : data + size; }
};

struct TESDataHandler {
    uint8_t pad000[0x470];
    WeaponArray Weapons;

    template <class F>
    void ForEachWeapon(F& func) {
        for (TESObjectWEAP* w : Weapons) {
            if (w && func.TESObjectWEAP_lambda_17f8f1b3_operator_call(w) == Stop)
                break;
        }
    }
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct FindEmbeddedWeaponLambda {
    BGSMod::Attachment::Mod** apMod;
    BGSEquipSlot** apSlot;
    TESObjectWEAP** pretweap;
    BSScrapArray<TESObjectWEAP*>** apAllMatchingA;
    TESObjectWEAP** pbackup;
    ForEachResult TESObjectWEAP_lambda_17f8f1b3_operator_call(TESObjectWEAP* apWeap) const;
};

// src: PC_PDB_2019 0x14034c620
TESObjectWEAP* TESObjectWEAP::FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA)
{
    TESObjectWEAP* pretweap = 0;
    TESObjectWEAP* pbackup = 0;
    FindEmbeddedWeaponLambda func = { &apMod, &apSlot, &pretweap, &apAllMatchingA, &pbackup };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachWeapon(func);
    return pretweap ? pretweap : pbackup;
}
}   // namespace ns_TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot

// @f4 0x14034c6e0  shared/tesforms/objects/TESObjectWEAP.cpp:2058
namespace ns_TESObjectWEAP_SetFireSeconds {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BGSProjectile;

// src: modding community (TESObjectWEAP::RangedData), defaults from its constructor
class TESObjectWEAP
{
public:
    struct RangedData
    {
        RangedData()
            : pOverrideProjectile(0),
              fFireSeconds(0.0f),
              fFiringRumbleLeftMotorStrength(0.5f),
              fFiringRumbleRightMotorStrength(1.0f),
              fFiringRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              fRumblePeriod(0),
              eRumblePattern(0),
              cNumProjectiles(1)
        {
        }

        static void* operator new(size_t size)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
        }
        static void operator delete(void* block);

        BGSProjectile* pOverrideProjectile;   // +0x00
        float fFireSeconds;                   // +0x08
        float fFiringRumbleLeftMotorStrength;       // +0x0c
        float fFiringRumbleRightMotorStrength;      // +0x10
        float fFiringRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t fRumblePeriod;              // +0x24
        uint32_t eRumblePattern;             // +0x28
        uint8_t cNumProjectiles;             // +0x2c
    };

    void SetFireSeconds(float afVal);

    char m_pad[0x230];
    RangedData* pRangedData;  // +0x230 (WeaponData +0x98)
};

// src: PC_PDB_2019 0x14034c6e0
void TESObjectWEAP::SetFireSeconds(float afVal)
{
    if (!pRangedData)
    {
        MemoryContextScope scope(0x62);
        pRangedData = new RangedData;
    }
    if (pRangedData)
        pRangedData->fFireSeconds = afVal;
}
}   // namespace ns_TESObjectWEAP_SetFireSeconds

// @f4 0x14034c870  shared/tesforms/objects/TESObjectWEAP.cpp:2099
namespace ns_TESObjectWEAP_GetProjectile {
struct TESAmmo { char pad00[0x160]; AMMO_DATA data; };   // the members used here

inline void *ResolvePreferredOverrideValue(const void *primary,
                                           const void *overrideSource) {
  void *value = 0;
  const void *const *overrideValue =
      overrideSource ? *reinterpret_cast<const void *const *const *>(
                           static_cast<const uint8_t *>(overrideSource) + 0x98)
                     : 0;
  if (overrideValue)
    value = const_cast<void *>(*overrideValue);
  else {
    const void *const *primaryValue =
        *reinterpret_cast<const void *const *const *>(
            static_cast<const uint8_t *>(primary) + 0x230);
    if (primaryValue)
      value = const_cast<void *>(*primaryValue);
  }
  return value;
}
// src: reasoned selection of an override value and two fallback sources.
void *ResolveOverrideWithFallbacks(const void *primary, const TESAmmo* apAmmo,
                                   const void *apData) {
  void *value = ResolvePreferredOverrideValue(primary, apData);
  if (!value && apAmmo)
    value = apAmmo->data.pProjectile;
  return value;
}
}   // namespace ns_TESObjectWEAP_GetProjectile

// @f4 0x14034c8b0  shared/tesforms/objects/TESObjectWEAP.cpp:2168
namespace ns_TESObjectWEAP_SetOverrideProjectile {
void SetRangedData_lambda_9a19d451_BGSProjectile(__int64, __int64, int, __int64);

void TESObjectWEAP_SetOverrideProjectile(__int64 self, __int64 apProj)
{
    __int64 v1001;
    {
      __int64 v1002;
      __int64 v1003;
      {
        int v1004;
        {
          __int64 v_lh0;
          v1001 = (__int64)((__int64)(apProj));
          v1002 = (__int64)((__int64)(self) + (__int64)408);
          v1003 = (__int64)((__int64)&v_lh0);
        }
        v1004 = (unsigned int)((unsigned int)0);
        SetRangedData_lambda_9a19d451_BGSProjectile((__int64)(v1003), (__int64)(v1002), (int)((int)(v1004)), (__int64)(v1001));
      }
    }
    return;
}
}   // namespace ns_TESObjectWEAP_SetOverrideProjectile

// @f4 0x14034c8d0  shared/tesforms/objects/TESObjectWEAP.cpp:2070
namespace ns_TESObjectWEAP_GetIronSightFOV {
extern const float BGSZoomData_fDefaultFOVMult;
// src: reasoned — resolves a scalar from instance data, base data or the shared
// default.
float GetInstanceOrBaseScalar(const layout::TESObjectWEAP* owner, const layout::TESObjectWEAP_InstanceData* apData) {
  if (apData) {
    const void *data = apData->pZoomData;
    if (data)
      return *reinterpret_cast<const float *>(
          static_cast<const uint8_t *>(data) + 0x20);
  }
  const void *data = owner->WeaponData.pZoomData;
  if (data)
    return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(data) +
                                            0x20);
  return BGSZoomData_fDefaultFOVMult;
}
}   // namespace ns_TESObjectWEAP_GetIronSightFOV

// @f4 0x14034caa0  shared/tesforms/objects/TESObjectWEAP.cpp:2960
namespace ns_TESObjectWEAP_QDefaultFOVMult {
extern float BGSZoomData_fDefaultFOVMult;

float TESObjectWEAP_QDefaultFOVMult()
{
    return BGSZoomData_fDefaultFOVMult;
}
}   // namespace ns_TESObjectWEAP_QDefaultFOVMult

// @f4 0x14034cab0  shared/tesforms/objects/TESObjectWEAP.cpp:3682
struct FoundPointerArgument {
  void *arOutArray;
};
extern void *BGSKeywordForm_GetInstanceKeywordData(void *collection, const void *key);
extern void BGSKeywordForm_ForEachKeyword_lambda_dcb01f63(void *object, const FoundPointerArgument *argument);
// src: reasoned — finds a collection entry and forwards a captured pointer.
void UpdateFoundCollectionEntry(void *owner, void *value, const void *key) {
  void *pkeyworddata = BGSKeywordForm_GetInstanceKeywordData(static_cast<uint8_t *>(owner) + 0x150, key);
  if (pkeyworddata) {
    FoundPointerArgument argument = {value};
    BGSKeywordForm_ForEachKeyword_lambda_dcb01f63(pkeyworddata, &argument);
  }
}

// @f4 0x14034cbc0  shared/tesforms/objects/TESObjectWEAP.cpp:2194
namespace ns_TESObjectWEAP_Set1stPersonModel {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
int BSFixedString_QLength(void* arg);
void* BGSModelMaterialSwap_ctor(void* memory);

struct BGSModelMaterialSwap
{
    virtual ~BGSModelMaterialSwap();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void CopyComponent(void* arg);
};

struct TESObjectWEAP
{
    uint8_t unk00[0x2d0];
    BGSModelMaterialSwap* p1stPersonModel;
    void Set1stPersonModel(BGSModelMaterialSwap* arg);
};

void TESObjectWEAP::Set1stPersonModel(BGSModelMaterialSwap* apModel)
{
    if (apModel != 0 && BSFixedString_QLength((uint8_t*)apModel + 8) != 0)
    {
        if (p1stPersonModel == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
            p1stPersonModel = memory ? (BGSModelMaterialSwap*)BGSModelMaterialSwap_ctor(memory) : 0;
        }
        p1stPersonModel->CopyComponent(apModel);
    }
    else
    {
        BGSModelMaterialSwap* handler = p1stPersonModel;
        if (handler != 0)
        {
            delete handler;
            p1stPersonModel = 0;
        }
    }
}
}   // namespace ns_TESObjectWEAP_Set1stPersonModel

// @f4 0x14034cc80  shared/tesforms/objects/TESObjectWEAP.cpp:2027
namespace ns_TESObjectWEAP_GetDecalTextureSet {
class TESObjectWEAP;
extern "C" BGSImpactData* BGSImpactDataSet_GetImpactData_uint(void* self);

extern "C" void* TESObjectWEAP_GetDecalTextureSet(layout::TESObjectWEAP* self, void* aehkMatType, layout::TESObjectWEAP_InstanceData* apData)
{
    BGSImpactDataSet* pset;
    if (apData != nullptr) {
        pset = apData->pImpactDataSet;
    } else {
        pset = self->WeaponData.pImpactDataSet;
    }
    if (pset != nullptr) {
        BGSImpactData* pdata = BGSImpactDataSet_GetImpactData_uint(pset);
        if (pdata != nullptr) {
            return pdata->pDecalTextureSet;
        }
    }
    return nullptr;
}
}   // namespace ns_TESObjectWEAP_GetDecalTextureSet

// @f4 0x14034ccc0  shared/tesforms/objects/TESObjectWEAP.cpp:2046
namespace ns_TESObjectWEAP_GetImpactData {
extern void *BGSImpactDataSet_GetImpactData_uint(void *state);
// src: reasoned — resolves state from an override object or the owner's
// default.
void *ResolveOverrideOrOwnerState(layout::TESObjectWEAP* owner, void *aehkMatType,
                                  const layout::TESObjectWEAP_InstanceData* apData) {
  (void)aehkMatType;
  BGSImpactDataSet *pset =
      apData
          ? apData->pImpactDataSet
          : owner->WeaponData.pImpactDataSet;
  return pset ? BGSImpactDataSet_GetImpactData_uint(pset) : 0;
}
}   // namespace ns_TESObjectWEAP_GetImpactData

// @f4 0x14034ccf0  shared/tesforms/objects/TESObjectWEAP.cpp:2284
namespace ns_TESObjectWEAP_GetDamagePerSecond {
// A reference-counted engine object: vtable at +0, intrusive count at +8.
// src: RTTI and the shared lock-inc/lock-dec idiom in the executable.
struct TBO_InstanceData {
    virtual ~TBO_InstanceData() {}
    volatile long refCount;
};

// Stand-in for the argument object; the referenced object lives at +0x68.
struct InstanceData {
    uint64_t f000;
    uint64_t f008;
    uint64_t pAttackSound;
    uint64_t pAttackSound2D;
    uint64_t pAttackLoop;
    uint64_t pAttackFailSound;
    uint64_t pIdleSound;
    uint64_t pEquipSound;
    uint64_t pUnEquipSound;
    uint64_t pFastEquipSound;
    uint64_t pBlockBashData;
    uint64_t pImpactDataSet;
    uint64_t pNPCAddAmmoList;
    TBO_InstanceData* obj;
};

// Stand-in for the owner; the fallback object lives at +0x200.
struct TESObjectWEAP {
    uint64_t f000;
    uint64_t SourceFiles;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t f068;
    uint64_t strFullName;
    uint64_t f078;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t f0a0;
    uint64_t pSwapForm;
    uint64_t f0b0;
    uint64_t f0b8;
    uint64_t TextureName;
    uint64_t f0c8;
    uint64_t pFormEnchanting;
    uint64_t f0d8;
    uint64_t f0e0;
    uint64_t pData;
    uint64_t f0f0;
    uint64_t pEquipSlot;
    uint64_t f100;
    uint64_t f108;
    uint64_t f110;
    uint64_t Icon_TextureName;
    uint64_t f120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t f138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t f150;
    uint64_t f158;
    uint64_t pKeywordsA;
    uint64_t f168;
    uint64_t f170;
    uint64_t f178;
    uint64_t f180;
    uint64_t f188;
    uint64_t pInstanceNamingRules;
    uint64_t f198;
    uint64_t f1a0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    TBO_InstanceData* WeaponData_pAmmo;
    int GetDamagePerSecond(InstanceData* arg);
};

// Context filled in by the resolver; the counted pointer lives at +8.
struct ResolveContext {
    void* pObject;
    TBO_InstanceData* spInstanceData;
};

void BGSObjectInstance_ctor_TESForm(ResolveContext* out, void* owner, void* arg);
float CombatFormulas_CalcWeaponDamagePerSecond(int a, int b, ResolveContext* ctx, void* object);

int TESObjectWEAP::GetDamagePerSecond(InstanceData* apData) {
    TBO_InstanceData* object = apData ? apData->obj : WeaponData_pAmmo;
    ResolveContext ctx;
    BGSObjectInstance_ctor_TESForm(&ctx, this, apData);
    int result = (int)CombatFormulas_CalcWeaponDamagePerSecond(0, 0, &ctx, object);
    TBO_InstanceData* held = ctx.spInstanceData;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    return result;
}
}   // namespace ns_TESObjectWEAP_GetDamagePerSecond

// @f4 0x14034cdd0  shared/tesforms/objects/TESObjectWEAP.cpp:2634
extern int AiFormulas_GetSoundLevelValue(uint32_t mode, float value);
// src: reasoned — evaluates mode and scalar parameters from instance or base
// data.
int EvaluateInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const uint8_t *data = static_cast<const uint8_t *>(instance);
    return AiFormulas_GetSoundLevelValue(*reinterpret_cast<const uint32_t *>(data + 0x114),
                         *reinterpret_cast<const float *>(data + 0xF0));
  }
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  return AiFormulas_GetSoundLevelValue(*reinterpret_cast<const uint32_t *>(data + 0x2AC),
                       *reinterpret_cast<const float *>(data + 0x288));
}

// @f4 0x14034ce10  shared/tesforms/objects/TESObjectWEAP.cpp:2249
namespace ns_TESObjectWEAP_GetCombatWeaponType {
// src: PDB 1.10.155 (enumeration COMBAT_WEAPON_TYPE)
enum COMBAT_WEAPON_TYPE
{
    COMBAT_WEAPON_MELEE = 0,
    COMBAT_WEAPON_BOW = 1,
    COMBAT_WEAPON_GUN = 2,
    COMBAT_WEAPON_GRENADE = 3,
    COMBAT_WEAPON_THROWN = 4,
    COMBAT_WEAPON_STAFF = 5,
    COMBAT_WEAPON_MINE = 6,
    COMBAT_WEAPON_TYPE_COUNT = 7,
    COMBAT_WEAPON_NONE = 7,
    COMBAT_WEAPON_TYPE_FULL_COUNT = 8
};

// src: PDB 1.10.155 (enumeration WEAPON_TYPE)
enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

class EnchantmentItem;
class SpellItem;
class TESLevItem;
class TESAmmo;
template <class T0, class T1> struct BSTTuple;

namespace BGSMod { namespace Attachment
{
    class Mod;
}}

// The typed value of a damage type or actor value entry of an instance data.
class BGSTypedFormValuePair
{
public:
    union SharedVal;
};


// src: PDB 1.10.155 (class BGSProjectile: TESForm at 0, its other bases up to 0xC0 are not in the shared headers
// yet and stay unnamed, Data at 0xC0)
class BGSProjectile : public TESForm
{
public:
    unsigned long long unk020;        // 0x020
    unsigned long long unk028;        // 0x028
    unsigned long long unk030;        // 0x030
    unsigned long long ObjectTemplate_ItemA_pBuffer;        // 0x038
    unsigned long long unk040;        // 0x040
    unsigned long long unk048;        // 0x048
    unsigned long long unk050;        // 0x050
    unsigned long long PreviewTransform_pTransform;        // 0x058
    unsigned long long SoundTagComponent;        // 0x060
    unsigned long long unk068;        // 0x068
    unsigned long long strFullName;        // 0x070
    unsigned long long unk078;        // 0x078
    unsigned long long cModel;        // 0x080
    unsigned long long pTexturesA;        // 0x088
    unsigned long long pMaterialsA;        // 0x090
    unsigned long long pAddonsA;        // 0x098
    unsigned long long unk0A0;        // 0x0A0
    unsigned long long unk0A8;        // 0x0A8
    unsigned long long unk0B0;        // 0x0B0
    unsigned long long pData;        // 0x0B8
    BGSProjectileData Data;           // 0x0C0

    // bit 2 of the flags: the projectile explodes
    bool GetHasExplosion() const { return ((Data.iFlags >> 2) & 1) != 0; }
};


// src: PC_PDB_2019 0x14034ce10 (class layout of TESObjectWEAP, the size 0x300): TESForm at 0, then TESBoundObject and the
// thirteen form components up to 0x198 (not in the shared headers yet: each keeps its size under its own name), then
// the weapon's own data
class TESObjectWEAP : public TESForm
{
public:
    struct RangedData;

    // src: PC_PDB_2019 0x14034ce10 (class layout of TESObjectWEAP::InstanceData, the size 0x138)
    struct InstanceData : public TBO_InstanceData
    {
        BGSSoundDescriptorForm* pAttackSound;                                 // 0x010
        BGSSoundDescriptorForm* pAttackSound2D;                               // 0x018
        BGSSoundDescriptorForm* pAttackLoop;                                  // 0x020
        BGSSoundDescriptorForm* pAttackFailSound;                             // 0x028
        BGSSoundDescriptorForm* pIdleSound;                                   // 0x030
        BGSSoundDescriptorForm* pEquipSound;                                  // 0x038
        BGSSoundDescriptorForm* pUnEquipSound;                                // 0x040
        BGSSoundDescriptorForm* pFastEquipSound;                              // 0x048
        BGSBlockBashData* pBlockBashData;                                     // 0x050
        BGSImpactDataSet* pImpactDataSet;                                     // 0x058
        TESLevItem* pNPCAddAmmoList;                                          // 0x060
        TESAmmo* pAmmo;                                                       // 0x068
        BGSEquipSlot* pEquipSlot;                                             // 0x070
        SpellItem* pEffect;                                                   // 0x078
        BGSKeywordForm* pKeywords;                                            // 0x080
        BGSAimModel* pAimModel;                                               // 0x088
        BGSZoomData* pZoomData;                                               // 0x090
        RangedData* pRangedData;                                              // 0x098
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;     // 0x0A0
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;    // 0x0A8
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;   // 0x0B0
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pActorValuesA;  // 0x0B8
        float fAttackSeconds;                                                 // 0x0C0
        float fReloadSpeed;                                                   // 0x0C4
        float fSpeed;                                                         // 0x0C8
        float fReach;                                                         // 0x0CC
        float fMinRange;                                                      // 0x0D0
        float fMaxRange;                                                      // 0x0D4
        float fAttackDelaySec;                                                // 0x0D8
        float fDamageToWeaponMult;                                            // 0x0DC
        float fOutOfRangeDamageMult;                                          // 0x0E0
        float fSecondaryDamage;                                               // 0x0E4
        float fCriticalChargeBonus;                                           // 0x0E8
        float fWeight;                                                        // 0x0EC
        float fSoundLevelMult;                                                // 0x0F0
        float fAttackActionPointCost;                                         // 0x0F4
        float fFullPowerSeconds;                                              // 0x0F8
        float fMinPowerPerShot;                                               // 0x0FC
        float fColorRemappingIndex;                                           // 0x100
        float fCriticalDamageMult;                                            // 0x104
        unsigned int eStaggerValue;                                           // 0x108  STAGGER_MAGNITUDE
        unsigned int uiValue;                                                 // 0x10C
        unsigned int uiFlags;                                                 // 0x110
        unsigned int eSoundLevel;                                             // 0x114  SOUND_LEVEL
        unsigned int eHitBehavior;                                            // 0x118  WEAPONHITBEHAVIOR
        class ActorValueInfo* pSkill;                                         // 0x120
        class ActorValueInfo* pResistance;                                    // 0x128
        unsigned short usAmmoCapacity;                                        // 0x130
        unsigned short usAttackDamage;                                        // 0x132
        unsigned short usRank;                                                // 0x134
        unsigned char cAccuracyBonus;                                         // 0x136
        char eType;                                                           // 0x137
    };

    // the weapon form's own instance data
    struct Data : public InstanceData
    {
    };

    // src: PC_PDB_2019 0x14034c870
    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const;
    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData* apData) const;

private:
    unsigned char tesBoundObject[0x48];                                   // 0x020  TESBoundObject (base)
    unsigned char tesFullName[0x10];                                      // 0x068  TESFullName (base)
    unsigned char bgsModelMaterialSwap[0x40];                             // 0x078  BGSModelMaterialSwap (base)
    unsigned char tesIcon[0x10];                                          // 0x0B8  TESIcon (base)
    unsigned char tesEnchantableForm[0x18];                               // 0x0C8  TESEnchantableForm (base)
    unsigned char bgsDestructibleObjectForm[0x10];                        // 0x0E0  BGSDestructibleObjectForm (base)
    unsigned char bgsEquipType[0x10];                                     // 0x0F0  BGSEquipType (base)
    unsigned char bgsPreloadable[0x08];                                   // 0x100  BGSPreloadable (base)
    unsigned char bgsMessageIcon[0x18];                                   // 0x108  BGSMessageIcon (base)
    unsigned char bgsPickupPutdownSounds[0x18];                           // 0x120  BGSPickupPutdownSounds (base)
    unsigned char bgsBlockBashData[0x18];                                 // 0x138  BGSBlockBashData (base)
    unsigned char bgsKeywordForm[0x20];                                   // 0x150  BGSKeywordForm (base)
    unsigned char tesDescription[0x18];                                   // 0x170  TESDescription (base)
    unsigned char bgsInstanceNamingRulesForm[0x10];                       // 0x188  BGSInstanceNamingRulesForm (base)
    Data WeaponData;                                                      // 0x198
    BGSModelMaterialSwap* p1stPersonModel;                                // 0x2D0
    TESObjectWEAP* pTemplate;                                             // 0x2D8
    BGSMod::Attachment::Mod* pEmbeddedWeaponMod;                          // 0x2E0
    unsigned char AttachParents[0x18];                                    // 0x2E8  BGSAttachParentArray
};

// src: PC_PDB_2019 0x14034ce10
COMBAT_WEAPON_TYPE TESObjectWEAP::GetCombatWeaponType(const InstanceData* apData) const
{
    COMBAT_WEAPON_TYPE result = COMBAT_WEAPON_NONE;
    const int eWeaponType = WeaponData.eType;
    if (eWeaponType >= WEAPON_NONE && eWeaponType <= WEAPON_TWO_HAND_AXE)
    {
        result = COMBAT_WEAPON_MELEE;
    }
    else
    {
        switch (eWeaponType)
        {
        case WEAPON_BOW:
            result = COMBAT_WEAPON_BOW;
            break;
        case WEAPON_STAFF:
            result = COMBAT_WEAPON_STAFF;
            break;
        case WEAPON_GUN:
            result = COMBAT_WEAPON_GUN;
            break;
        case WEAPON_GRENADE:
        {
            TESAmmo* pAmmo = apData ? apData->pAmmo : WeaponData.pAmmo;
            BGSProjectile* pprojectile = GetProjectile(pAmmo, apData);
            // Q14: the timer test is spelled with <= (thrown unless the timer is positive): the compiler then compares
            // a zeroed register with the member, as the original does; `> 0.0f` loads the member into a register first
            if (!pprojectile || !pprojectile->GetHasExplosion() || pprojectile->Data.fExplosionTimer <= 0.0f)
                result = COMBAT_WEAPON_THROWN;
            else
                result = COMBAT_WEAPON_GRENADE;
            break;
        }
        case WEAPON_MINE:
            result = COMBAT_WEAPON_MINE;
            break;
        }
    }
    return result;
}
}   // namespace ns_TESObjectWEAP_GetCombatWeaponType

// @f4 0x14034cee0  shared/tesforms/objects/TESObjectWEAP.cpp:2276
namespace ns_TESObjectWEAP_GetWeaponAttackType {
// addr: 0x14034cee0
// src: reasoned name

struct TESObjectWEAP {
    char pad0[0x2a8];
    volatile unsigned int WeaponData_uiFlags;
    char pad1[0x2cf - 0x2ac];
    uint8_t WeaponData_eType;
};

struct InstanceData {
    char pad0[0x110];
    volatile unsigned int uiFlags;
};

int TESObjectWEAP_GetWeaponAttackType(const TESObjectWEAP* self, InstanceData* apData)
{
    uint8_t state = self->WeaponData_eType;
    if (state < 10 || state > 11)
    {
        bool b;
        if (apData)
            b = (apData->uiFlags >> 15) & 1;
        else
            b = (self->WeaponData_uiFlags >> 15) & 1;
        return b != 0;
    }
    return THROWN;
}
}   // namespace ns_TESObjectWEAP_GetWeaponAttackType

// @f4 0x14034cf30  shared/tesforms/objects/TESObjectWEAP.cpp:2640
namespace ns_TESObjectWEAP_GetFireNodeName {
// src: reasoned name

extern unsigned char WEAPON_PROJECTILE_NODE[];

void* TESObjectWEAP_GetFireNodeName()
{
    return WEAPON_PROJECTILE_NODE;
}
}   // namespace ns_TESObjectWEAP_GetFireNodeName

// @f4 0x14034cf40  shared/tesforms/objects/TESObjectWEAP.cpp:2672
namespace ns_TESObjectWEAP_GetFireNode {
// A scene-graph object.  src: reasoned name

// The "ProjectileNode" name.  src: traced string
extern "C" char WEAPON_PROJECTILE_NODE[];
// The "##ProjectileNode" name.  src: traced string
extern "C" char WEAPON_PROJECTILE_NODE_BACKUP[];

// The object that owns the projectile type byte at +0x2cf.  src: reasoned name
struct TESObjectWEAP {
    uint8_t m_pad000[0x2cf];  // +0x000
    uint8_t WeaponData_eType;          // +0x2cf
    NiAVObject* GetFireNode(NiAVObject* pObject, NiAVObject* pNode, bool bFlag);
};



// The recursive node search context.  src: reasoned name
struct NodeSearch {
    int32_t* iresult;       // +0x00
    NiAVObject* arFlattenedBoneTree;         // +0x08
    const void* arName;     // +0x10
};

// Finds or creates the named child.  src: reasoned name
extern "C" NiAVObject* BSUtilities_GetObjectByName(NiAVObject* pOwner, const void* pName, bool bLookup, bool bCreate);

// Walks up the parent chain.  src: reasoned name
extern "C" NiAVObject* BSFlattenedBoneTree_Find_2(NiAVObject* pObject, int32_t iDepth);

// Looks the name up in the node's table and returns its index.  src: reasoned name
extern "C" int32_t BSFlattenedBoneTree_GetBoneIndex(NiAVObject* pNode, const void* pName);

// Searches the child at the index.  src: reasoned name
extern "C" bool BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(NiAVObject* pNode, int32_t iIndex, NodeSearch* pSearch);

// Builds the child at the index.  src: reasoned name
extern "C" NiAVObject* BSFlattenedBoneTree_GetOrCreateBoneNode_int(NiAVObject* pNode, int32_t iIndex, bool* pbFlag);

// Returns the projectile node for the object.
// src: reasoned name
NiAVObject* TESObjectWEAP::GetFireNode(NiAVObject* pObject, NiAVObject* apWeaponBone, bool abActorShooter)
{
    NiAVObject* pChosen = apWeaponBone != NULL ? apWeaponBone : pObject;
    if ((WeaponData_eType == WEAPON_GRENADE || WeaponData_eType == WEAPON_MINE) && abActorShooter)
        return pChosen;

    bool bCreate = true;
    NiAVObject* pFound = BSUtilities_GetObjectByName(pChosen, WEAPON_PROJECTILE_NODE, bCreate, bCreate);
    if (pFound == NULL)
    {
        if (pObject != pChosen)
        {
            NiAVObject* pParent = BSFlattenedBoneTree_Find_2(pObject, 1);
            if (pParent != NULL)
            {
                int32_t ifireNodeRootIndex = BSFlattenedBoneTree_GetBoneIndex(pParent, &pChosen->m_kName);
                int32_t ifireNodeIndex = -1;
                if (ifireNodeRootIndex >= 0)
                {
                    int32_t iChild = -1;
                    NodeSearch kSearch = { &iChild, pParent, WEAPON_PROJECTILE_NODE };
                    BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(pParent, ifireNodeRootIndex, &kSearch);
                    ifireNodeIndex = iChild;
                }

                bool bdefer = true;
                if (ifireNodeIndex >= 0)
                {
                    pFound = BSFlattenedBoneTree_GetOrCreateBoneNode_int(pParent, ifireNodeIndex, &bdefer);
                    if (pFound != NULL)
                        return pFound;
                }
            }
        }

        pFound = BSUtilities_GetObjectByName(pChosen, WEAPON_PROJECTILE_NODE_BACKUP, bCreate, bCreate);
    }

    return pFound;
}
}   // namespace ns_TESObjectWEAP_GetFireNode

// @f4 0x14034d040  shared/tesforms/objects/TESObjectWEAP.cpp:2718
struct ScalarSetting {
  const char *name;
  float value;
};
extern const ScalarSetting *CombatSneakAttackMultipliersA[];
// src: reasoned — resolves one of twelve category settings with a unit default.
float GetObjectCategoryFactor(const layout::TESObjectWEAP* object) {
  int8_t category = object->WeaponData.eType;
  if (static_cast<uint8_t>(category) <= 11)
    return CombatSneakAttackMultipliersA[category]->value;
  return 1.0f;
}

// @f4 0x14034d070  shared/tesforms/objects/TESObjectWEAP.cpp:2966
namespace ns_TESObjectWEAP_CalculateAttackDamage {
struct TESAmmo { char pad00[0x160]; AMMO_DATA data; };   // the members used here

// src: reasoned — combines a stored base magnitude with an instance
// contribution.
float GetObjectBaseAndInstanceMagnitude(const layout::TESObjectWEAP_InstanceData* arData,
                                        const TESAmmo* apAmmo) {
  const layout::TESObjectWEAP_InstanceData* data = arData;
  float value =
      static_cast<float>(data->usAttackDamage);
  if (apAmmo)
    return value + apAmmo->data.fDamage;
  if (static_cast<uint8_t>(data->eType) == 9)
    value = data->fSecondaryDamage;
  return value;
}
}   // namespace ns_TESObjectWEAP_CalculateAttackDamage

// @f4 0x14034d0b0  shared/tesforms/objects/TESObjectWEAP.cpp:3703
namespace ns_TESObjectWEAP_GetShotsPerSecond {
struct RangedData
{
    void* pOverrideProjectile;
    float fFireSeconds;
    float fFiringRumbleLeftMotorStrength;
    float fFiringRumbleRightMotorStrength;
    float fFiringRumbleDuration;
    float fReloadSeconds;
    float fBoltChargeSeconds;
};

struct InstanceData
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t pAttackSound;
    uint64_t pAttackSound2D;
    uint64_t pAttackLoop;
    uint64_t pAttackFailSound;
    uint64_t pIdleSound;
    uint64_t pEquipSound;
    uint64_t pUnEquipSound;
    uint64_t pFastEquipSound;
    uint64_t pBlockBashData;
    uint64_t pImpactDataSet;
    uint64_t pNPCAddAmmoList;
    uint64_t pAmmo;
    uint64_t pEquipSlot;
    uint64_t pEffect;
    uint64_t pKeywords;
    uint64_t pAimModel;
    uint64_t pZoomData;
    RangedData* pRangedData;
    uint64_t pEnchantments;
    uint64_t pMaterialSwapA;
    uint64_t pDamageTypesA;
    uint64_t pActorValuesA;
    float fAttackSeconds;
    float fReloadSpeed;
    float fSpeed;
    float fReach;
    float fMinRange;
    float fMaxRange;
    float fAttackDelaySec;
    float fDamageToWeaponMult;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    struct
    {
        uint32_t firingMode : 3;
        uint32_t useAnimationTiming : 1;
        uint32_t fireControl : 11;
        uint32_t useBurstTiming : 1;
        uint32_t effectFlags : 6;
        uint32_t useChargeTiming : 1;
        uint32_t attackFlags : 9;
    } uiFlags;
    uint32_t eSoundLevel;
    uint64_t unk118;
    uint64_t pSkill;
    uint64_t pResistance;
    uint16_t usAmmoCapacity;
    uint8_t attackSubmode;
    uint8_t deliveryMode;
    uint16_t usRank;
    uint8_t cAccuracyBonus;
    int8_t eType;
};

struct TESObjectWEAP
{
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName;
    uint64_t unk078;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0A0;
    uint64_t pSwapForm;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t TextureName;
    uint64_t unk0C8;
    uint64_t pFormEnchanting;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t pData;
    uint64_t unk0F0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    InstanceData WeaponData;
    float GetShotsPerSecond(const InstanceData* instance) const;
};

float TESObjectWEAP::GetShotsPerSecond(const InstanceData* apInstanceData) const
{
    float result = 0.0f;
    float rate;
    const bool useChargeTiming = apInstanceData ? apInstanceData->uiFlags.useChargeTiming : WeaponData.uiFlags.useChargeTiming;
    if (useChargeTiming)
    {
        const float chargeTime = apInstanceData ? apInstanceData->fAttackSeconds : WeaponData.fAttackSeconds;
        float timing;
        if (apInstanceData && apInstanceData->pRangedData)
        {
            timing = apInstanceData->pRangedData->fBoltChargeSeconds;
        }
        else
        {
            const RangedData* attackTiming = WeaponData.pRangedData;
            timing = attackTiming ? attackTiming->fBoltChargeSeconds : 0.0f;
        }
        const float speed = apInstanceData ? apInstanceData->fSpeed : WeaponData.fSpeed;
        rate = timing / speed + chargeTime;
    }
    else
    {
        bool useAnimationTiming = true;
        if ((apInstanceData ? apInstanceData->usAmmoCapacity : WeaponData.usAmmoCapacity) != 1)
        {
            useAnimationTiming = apInstanceData ? apInstanceData->uiFlags.useAnimationTiming : WeaponData.uiFlags.useAnimationTiming;
        }
        if (useAnimationTiming)
        {
            float timing = 0.0f;
            const RangedData* attackTiming = apInstanceData ? apInstanceData->pRangedData : 0;
            if (!attackTiming)
            {
                attackTiming = WeaponData.pRangedData;
            }
            if (attackTiming)
            {
                timing = attackTiming->fReloadSeconds;
            }
            const float speed = apInstanceData ? apInstanceData->fReloadSpeed : WeaponData.fReloadSpeed;
            rate = timing / speed;
        }
        else
        {
            const bool useBurstTiming = apInstanceData ? apInstanceData->uiFlags.useBurstTiming : WeaponData.uiFlags.useBurstTiming;
            if (useBurstTiming)
            {
                const float chargeTime = apInstanceData ? apInstanceData->fAttackSeconds : WeaponData.fAttackSeconds;
                const float speed = apInstanceData ? apInstanceData->fSpeed : WeaponData.fSpeed;
                rate = chargeTime / speed;
                if (rate > 0.0f)
                {
                    const int animationType = WeaponData.eType;
                    result = static_cast<uint32_t>(animationType + 1) <= 7 ? 5.0f / rate : 20.0f / rate;
                }
                return result;
            }
            const float interval = apInstanceData ? apInstanceData->fAttackDelaySec : WeaponData.fAttackDelaySec;
            const float speed = apInstanceData ? apInstanceData->fSpeed : WeaponData.fSpeed;
            rate = interval / speed;
        }
    }

    if (rate > 0.0f)
    {
        result = 1.0f / rate;
    }
    return result;
}
}   // namespace ns_TESObjectWEAP_GetShotsPerSecond

// @f4 0x14034d280  shared/tesforms/objects/TESObjectWEAP.cpp:3742
namespace ns_TESObjectWEAP_GetMeleeAttackSpeed {
// src: PC_PDB_2019 0x14034d280
// Shared/TESForms/Objects/TESObjectWEAP.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

enum MELEE_ATTACK_SPEED
{
    MAS_MEDIUM = 2
};


class TESObjectWEAP : public TESForm
{
public:
    MELEE_ATTACK_SPEED GetMeleeAttackSpeed() const;
};

// the melee attack speed of each weapon form, by form ID
extern BSTHashMap<unsigned int, MELEE_ATTACK_SPEED, BSTDefaultScatterTable> MeleeAttackSpeedMap;

MELEE_ATTACK_SPEED TESObjectWEAP::GetMeleeAttackSpeed() const
{
    MELEE_ATTACK_SPEED eSpeed = MAS_MEDIUM;
    MeleeAttackSpeedMap.GetValue(GetFormID(), eSpeed);
    return eSpeed;
}
}   // namespace ns_TESObjectWEAP_GetMeleeAttackSpeed

// @f4 0x14034d310  shared/tesforms/objects/TESObjectWEAP.cpp:3754
namespace ns_TESObjectWEAP_SetMeleeAttackSpeed {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

// src: PC_PDB_2019
enum MELEE_ATTACK_SPEED
{
};

typedef BSTScatterTableTraits<uint32_t, MELEE_ATTACK_SPEED, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, MELEE_ATTACK_SPEED,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MeleeSpeedTraits;

extern BSTScatterTable<MeleeSpeedTraits> MeleeAttackSpeedMap_at_8;     // weapon form ID -> melee attack speed


// src: PC_PDB_2019
class TESObjectWEAP : public TESForm
{
public:
    void SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed);
};

// src: PC_PDB_2019 0x14034d310
void TESObjectWEAP::SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed)
{
    if (aSpeed == MAS_MEDIUM)
        MeleeAttackSpeedMap_at_8.Remove(GetFormID());
    else
        MeleeAttackSpeedMap_at_8.SetAt(GetFormID(), aSpeed);
}
}   // namespace ns_TESObjectWEAP_SetMeleeAttackSpeed

// @f4 0x14034d470  shared/tesforms/objects/TESObjectWEAP.cpp:3771
extern void* pMeleeAttackSpeedLabels[];

void* TESObjectWEAP_GetMeleeAttackSpeedLabel(int32_t aSpeed)
{
    return pMeleeAttackSpeedLabels[aSpeed];
}

// @f4 0x14034ddd0  shared/tesforms/objects/TESObjectWEAP.cpp:3646
namespace ns_TESObjectWEAP_GetFilledSlotsImpl {
struct TESObjectWEAP
{
    uint8_t unk00[0x2cf];
    int8_t WeaponData_eType;
};

extern "C" {
    extern uint32_t weaponToBipedObject[];
}

extern "C" uint32_t TESObjectWEAP_GetFilledSlotsImpl(const TESObjectWEAP* self)
{
    int32_t type = (int32_t)self->WeaponData_eType;

    if (type != -1 && type < 0xc)
    {
        return weaponToBipedObject[type];
    }

    return 0xffffffff;
}
}   // namespace ns_TESObjectWEAP_GetFilledSlotsImpl

// @f4 0x14034de00  shared/tesforms/objects/TESObjectWEAP.cpp:3656
namespace ns_TESObjectWEAP_GetDesirability {
class TBO_InstanceData;
// GetDesirability: TESObjectWEAP, virtual function slot 73. Builds the weapon instance for
// a_extra and evaluates the value for a_actor from the instance data, falling back to the
// base weapon data when the instance has none.

class InstanceData
{
public:
    virtual ~InstanceData() throw();

    volatile long uiRefCount;
    unsigned char pad0c[0x5c];
    void* weaponData;
};

class TESObjectWEAP;

struct BGSObjectInstanceT_TESObjectWEAP
{
    BGSObjectInstanceT_TESObjectWEAP() throw() : pObject(0), spInstanceData(0) {}

    ~BGSObjectInstanceT_TESObjectWEAP() throw()
    {
        InstanceData* counted = spInstanceData;
        if (counted && _InterlockedDecrement(&counted->uiRefCount) == 0) {
            delete counted;
        }
    }

    TESObjectWEAP* pObject;
    InstanceData* spInstanceData;
};

BGSObjectInstanceT_TESObjectWEAP BGSObjectInstance_ctor_TESForm(TESObjectWEAP* a_weapon, void* a_extra) throw();


float CombatFormulas_CalcCombatWeaponDPS(Actor* a_actor, int a_unk1, BGSObjectInstanceT_TESObjectWEAP* a_instance, void* a_data, void* a_unk2) throw();

class TESAmmo;
class TESObjectWEAP
{
public:
    virtual void Unk_00();

    float GetDesirability(TBO_InstanceData* a_extra, Actor* a_actor);

    unsigned char pad008[0x1f8];
    TESAmmo* weaponData;
};

float TESObjectWEAP::GetDesirability(TBO_InstanceData* apInstanceData, Actor* apUser)
{
    BGSObjectInstanceT_TESObjectWEAP weapon = BGSObjectInstance_ctor_TESForm(this, apInstanceData);
    void* data = weapon.spInstanceData ? weapon.spInstanceData->weaponData : weaponData;
    return CombatFormulas_CalcCombatWeaponDPS(apUser, 0, &weapon, data, 0);
}
}   // namespace ns_TESObjectWEAP_GetDesirability

// @f4 0x14034de90  shared/tesforms/objects/TESObjectWEAP.cpp:2611
namespace ns_TESObjectWEAP_QueueModelsImpl {
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0,
    IO_TASK_PRIORITY_VERY_HIGH = 1,
    IO_TASK_PRIORITY_HIGH = 2,
    IO_TASK_PRIORITY_MID = 3,
    IO_TASK_PRIORITY_LOW = 4,
    IO_TASK_PRIORITY_VERY_LOW = 5,
    IO_TASK_PRIORITY_COUNT = 6,
    IO_TASK_PRIORITY_INVALID = 7,
    IO_TASK_PRIORITY_HIGHEST = 0,
    IO_TASK_PRIORITY_LOWEST = 5
};

enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

enum WEAPON_TYPE
{
    WEAPON_NONE = -1,
    WEAPON_HAND_TO_HAND = 0,
    WEAPON_ONE_HAND_SWORD = 1,
    WEAPON_ONE_HAND_DAGGER = 2,
    WEAPON_ONE_HAND_AXE = 3,
    WEAPON_ONE_HAND_MACE = 4,
    WEAPON_TWO_HAND_SWORD = 5,
    WEAPON_TWO_HAND_AXE = 6,
    WEAPON_BOW = 7,
    WEAPON_STAFF = 8,
    WEAPON_GUN = 9,
    WEAPON_GRENADE = 10,
    WEAPON_MINE = 11,
    WEAPON_TYPE_COUNT = 12
};

class TESAmmo;
class BGSProjectile;
class BGSImpactDataSet;

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

template <class T>
struct BSTSmartPointerGamebryoRefCount;

template <class T, template <class> class U>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType(
                ENUM_LOD_MULT aeLODFadeMult = LOD_MULT_NONE,
                bool abPrepareAfterLoad = true,
                bool abFaceGenModel = false,
                unsigned int auiTextureLoadLevel = 0,
                bool abUseErrorMarker = true,
                bool abPerformProcess = true,
                bool abCreateFadeNode = true,
                bool abLoadTextures = true)
                : eLODFadeMult(aeLODFadeMult)
                , uiLoadLevel(auiTextureLoadLevel)
                , bPrepareAfterLoad(abPrepareAfterLoad)
                , bFaceGenModel(abFaceGenModel)
                , bUseErrorMarker(abUseErrorMarker)
                , bPerformProcess(abPerformProcess)
                , bCreateFadeNode(abCreateFadeNode)
                , bLoadTextures(abLoadTextures)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
    };
}

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    virtual ~BSAutoQueuedResourceCollection();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParent;
    IO_TASK_PRIORITY ePriority;
};


class TES
{
public:
    static ENUM_LOD_MULT GetLODMult(TESObject* apObject);
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};


class BGSPreloadable : public BaseFormComponent
{
public:
    void QueueModels(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent,
        const TBO_InstanceData* apData = 0)
    {
        QueueModelsImpl(arQueued, aePriority, apParent, apData);
    }

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent,
        const TBO_InstanceData* apData) = 0;
};

class BGSImpactDataSet : public TESForm, public BGSPreloadable
{
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t ImpactMap_pTerminator;
    uint64_t unk48;
    uint64_t ImpactMap_pTable;
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable
{
public:
    uint64_t unkB0;
};

struct AMMO_DATA
{
    BGSProjectile* pProjectile;
    unsigned int uiHealth;
    unsigned char cFlags;
    float fDamage;
};

class TESAmmo : public TESBoundObject
{
public:
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unkA0;
    uint64_t pSwapForm;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t TextureName_pData;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t Icon_TextureName_pData;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t pData;
    uint64_t unk100;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pKeywordsA;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    AMMO_DATA data;
    uint64_t ShortDesc;
    TESModel ShellCasing;
};


class TESObjectWEAP
    : public TESBoundObject
    , public TESFullName
    , public BGSModelMaterialSwap
    , public TESIcon
    , public TESEnchantableForm
    , public BGSDestructibleObjectForm
    , public BGSEquipType
    , public BGSPreloadable
{
public:
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;
    };

    struct InstanceData : public TBO_InstanceData
    {
        uint64_t pAttackSound;
        uint64_t pAttackSound2D;
        uint64_t pAttackLoop;
        uint64_t pAttackFailSound;
        uint64_t pIdleSound;
        uint64_t pEquipSound;
        uint64_t pUnEquipSound;
        uint64_t pFastEquipSound;
        uint64_t pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        uint64_t pNPCAddAmmoList;
        TESAmmo* pAmmo;
        uint64_t pEquipSlot;
        uint64_t pEffect;
        uint64_t pKeywords;
        uint64_t pAimModel;
        uint64_t pZoomData;
        RangedData* pRangedData;
        uint64_t pEnchantments;
        uint64_t pMaterialSwapA;
        uint64_t pDamageTypesA;
        uint64_t pActorValuesA;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
        uint64_t unkF0;
        uint64_t unkF8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t Icon_TextureName_pData;
        uint64_t pSkill;
        uint64_t pResistance;
        uint32_t unk130;
        uint16_t usRank;
        uint8_t cAccuracyBonus;
        char eType;
    };

    struct Data : public InstanceData
    {
    };

    BGSImpactDataSet* GetImpactDataSet(const InstanceData* apData) const
    {
        return apData ? apData->pImpactDataSet : WeaponData.pImpactDataSet;
    }

    TESAmmo* GetAmmo(const InstanceData* apData) const
    {
        return apData ? apData->pAmmo : WeaponData.pAmmo;
    }

    // Q14: separate inline helper preserves the unthreaded null check after ranged-data fallback
    BGSProjectile* GetOverrideProjectile(const InstanceData* apData) const
    {
        BGSProjectile* pProjectile = 0;
        if (apData && apData->pRangedData)
        {
            pProjectile = apData->pRangedData->pOverrideProjectile;
        }
        else if (WeaponData.pRangedData)
        {
            pProjectile = WeaponData.pRangedData->pOverrideProjectile;
        }
        return pProjectile;
    }

    // Q14: inline copy of TESObjectWEAP::GetProjectile (renamed to avoid a duplicate symbol)
    BGSProjectile* ResolveProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const
    {
        BGSProjectile* pProjectile = GetOverrideProjectile(apData);
        if (!pProjectile && apAmmo)
        {
            pProjectile = apAmmo->data.pProjectile;
        }
        return pProjectile;
    }

    // Q14: inline member accesses WeaponData.eType via TESObjectWEAP* rather than BGSPreloadable*
    bool IsThrown() const
    {
        return WeaponData.eType == WEAPON_GRENADE || WeaponData.eType == WEAPON_MINE;
    }

private:
    virtual void QueueModelsImpl(
        BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
        IO_TASK_PRIORITY aePriority,
        QueuedFile* apParent,
        const TBO_InstanceData* apData);

public:
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    Data WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    TESObjectWEAP* pTemplate;
    BGSMod::Attachment::Mod* pEmbeddedWeaponMod;
    uint64_t unk2E8;
    uint64_t AttachParents_pArray;
    uint64_t unk2F8;
};

// src: PC_PDB_2019 0x14034de90
void TESObjectWEAP::QueueModelsImpl(
    BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
    IO_TASK_PRIORITY aePriority,
    QueuedFile* apParent,
    const TBO_InstanceData* apData)
{
    const InstanceData* pInstanceData = static_cast<const InstanceData*>(apData);

    BGSImpactDataSet* pipds = GetImpactDataSet(pInstanceData);
    if (pipds)
    {
        pipds->QueueModels(arQueued, aePriority, apParent);
    }

    TESAmmo* pammo = GetAmmo(pInstanceData);
    if (pammo)
    {
        arQueued->AddRequest(&pammo->ShellCasing, BSModelDB::DBTraits::ArgsType(LOD_MULT_ITEMS));
    }

    BGSProjectile* pProjectile = ResolveProjectile(pammo, pInstanceData);
    if (pProjectile)
    {
        pProjectile->QueueModels(arQueued, aePriority, apParent, apData);
    }

    if (IsThrown())
    {
        arQueued->AddRequest(this, BSModelDB::DBTraits::ArgsType(TES::GetLODMult(this)));
    }
}
}   // namespace ns_TESObjectWEAP_QueueModelsImpl

// @f4 0x14034e010  shared/tesforms/objects/TESObjectWEAP.cpp:3671
namespace ns_WeaponFiredEvent_ctor {
struct TESObjectREFR
{
    uint8_t       unk00[0x28];
    volatile long m_uiRefCount; // 0x28
};

struct NiPointer_TESObjectREFR
{
    NiPointer_TESObjectREFR(const NiPointer_TESObjectREFR& other) : m_pObject(other.m_pObject)
    {
        TESObjectREFR* o = other.m_pObject;
        if (o)
            _InterlockedIncrement(&o->m_uiRefCount);
        m_pObject = o;
    }
    TESObjectREFR* m_pObject;
};

// Reasoned: constructor (owner, object reference, extra).
struct WeaponFiredEvent
{
    WeaponFiredEvent(void* owner, const NiPointer_TESObjectREFR& object, void* extra);

    void*             rWeapon;  // 0x00
    NiPointer_TESObjectREFR spShooter; // 0x08
    void*             rLaunchedProjectileA;  // 0x10
};

WeaponFiredEvent::WeaponFiredEvent(void* arWeapon, const NiPointer_TESObjectREFR& aspShooter, void* arLaunchedProjectileA) : rWeapon(arWeapon), spShooter(aspShooter), rLaunchedProjectileA(arLaunchedProjectileA)
{
}
}   // namespace ns_WeaponFiredEvent_ctor

// @f4 0x14034e040  shared/tesforms/objects/TESObjectWEAP.cpp:3675
namespace ns_WeaponFiredEvent_dtor {
// An object whose handle-refcounted base sits at +0x20.
struct TESObjectREFR {
    char pad00[0x20];
    HandleRefObject handleRef;  // 20
};

struct WeaponFiredEvent {
    void* rWeapon;            // 00
    TESObjectREFR* spShooter;  // 08

    void WeaponFiredEvent_dtor();
};

// Drop the reference to the held object.
void WeaponFiredEvent::WeaponFiredEvent_dtor()
{
    if (spShooter != NULL)
    {
        HandleRefObject* handleRef = &spShooter->handleRef;
        if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
        {
            handleRef->DeleteThis();
        }
    }
}
}   // namespace ns_WeaponFiredEvent_dtor

// @f4 0x14034e070  shared/tesforms/objects/TESObjectWEAP.cpp:307
namespace ns_WeaponUtils_HasObject {

struct TESBoundObject
{
    char pad00[0x14];
    uint32_t iFormID;                    // 0x14
    char pad18[2];
    uint8_t cFormType;                   // 0x1a
    char pad1b[0x68 - 0x1b];
    TESLeveledList leveledList;     // 0x68
};

struct ContainerObject
{
    char pad[8];
    TESBoundObject* pObj;         // 0x08
};

struct TESObjectWEAP
{
    char pad[0x14];
    uint32_t iFormID;                    // 0x14
};

struct TESRace
{
    char pad[0x5f8];
    TESObjectWEAP* pUnarmedWeapon;           // 0x5f8
};

struct Functor;

struct List
{
    void BSTArray_ForEach_lambda_6f217846(Functor* functor);
    void* head;
};

struct Registry
{
    char pad[8];
    List list;            // 0x08
};

struct Functor
{
    bool* bresult;
    uint32_t* aiFormID;
};


class TESNPC
{
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot50();
    virtual void Slot51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual Registry* GetRegistry();      // 0x220

    bool WeaponUtils_HasObject(uint32_t id);

    char pad08[0xd0];
    ContainerObject** pContainerObjectsA;         // 0xd8
    uint32_t uiNumContainerObjects;                 // 0xe0
    char pad0e4[0x1b8 - 0xe4];
    TESRace* pFormRace;         // 0x1b8
};

bool TESNPC::WeaponUtils_HasObject(uint32_t aiFormID)
{
    TESObjectWEAP* slot = pFormRace->pUnarmedWeapon;
    if (!slot || slot->iFormID != aiFormID)
    {
        int missing = 1;
        for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
        {
            TESBoundObject* entry = pContainerObjectsA[i]->pObj;
            if (entry->iFormID == aiFormID || (entry->cFormType == LVLI_ID && entry->leveledList.HasObject(aiFormID)))
            {
                missing = 0;
                i = uiNumContainerObjects;
            }
            else
                missing = 1;
        }
        if (missing)
        {
            bool result = false;
            Functor functor = { &result, &aiFormID };
            Registry* registry = GetRegistry();
            registry->list.BSTArray_ForEach_lambda_6f217846(&functor);
            return result;
        }
    }
    return true;
}
}   // namespace ns_WeaponUtils_HasObject

// @f4 0x14034e460  shared/tesforms/objects/TESObjectWEAP.cpp:513
namespace ns_WeaponUtils_FindImportantWeaponSubgraphs {
class TESForm {
public:
  char pad00[0x14];
  unsigned int iFormID;
  char pad18[2];
  unsigned char cFormType;
};
class TESRace : public TESForm {};
template <class T> class BSTScrapSet;

class BGSAnimationSubGraphDataSingleton {
public:
  void ForEachDataOfRace(unsigned int auiRaceFormID,
                         IRaceSubGraphDataFunctor &arFunctor) const throw();
};
extern BGSAnimationSubGraphDataSingleton *BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;


class BSScrapArrayAllocator {
public:
  void Deallocate() throw();
  ScrapHeap* heap;
  void *data;
  unsigned int capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned int, unsigned int) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[]; // BSTArrayAllocatorFunctor<BSScrapArrayAllocator>
extern const void *WeaponUtils_CollectCalculationIdentifiers_vftable[]; // WeaponUtils::`anonymous'::CollectCalculationIdentifiers

struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};

template <class T> struct FormArrayT : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const {
    if (!size)
      return 0;
    return static_cast<T *>(data);
  }
  T *end() const {
    if (!size)
      return 0;
    return static_cast<T *>(data) + size;
  }
};

class TESDataHandler {
public:
  char pad000[0x200];
  FormArrayT<TESForm *> raceArray;
  char pad218[0x470 - 0x218];
  FormArrayT<TESForm *> formArray;
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArray(unsigned int n) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    ScrapFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &f, n, 8);
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~ScrapArray() {
    clear();
    BSTArrayBase_dtor(this);
  }
};
extern unsigned int BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(ScrapArray *, TESRace *) throw();

struct CollectCalculationIdentifiers {
  const void *const *vtable;
  BSTScrapSet<SubgraphIdentifier> *rImportantIdentifiersA;
  ScrapArray *rRaceKeywordBaseA;
};

struct FindLambda {
  ScrapArray *identifierA;
  bool *bfoundData;
  BSTScrapSet<SubgraphIdentifier> *arImportantIdentifiersA;
};
extern int TESObjectWEAP_lambda_8cecbd2a_operator_call(FindLambda *, TESForm *) throw();

namespace WeaponUtils {
bool FindImportantWeaponSubgraphs(BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA);
}

// src: PC_PDB_2019 0x14034e460
bool WeaponUtils::FindImportantWeaponSubgraphs(
    BSTScrapSet<SubgraphIdentifier> &arImportantIdentifiersA) {
  bool bfoundData = false;
  ScrapArray raceKeywordBaseArray(1);
  CollectCalculationIdentifiers collector;
  collector.vtable = WeaponUtils_CollectCalculationIdentifiers_vftable;
  collector.rImportantIdentifiersA = &arImportantIdentifiersA;
  collector.rRaceKeywordBaseA = &raceKeywordBaseArray;
  {
    FormArrayT<TESForm *> &races = BSTSingletonSDMBase_pinstanceS_TESDataHandler->raceArray;
    auto it = races.begin();
    TESForm **end = races.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && form->cFormType == 0x11) {
        TESRace *race = static_cast<TESRace *>(form);
        BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(&raceKeywordBaseArray, race);
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->ForEachDataOfRace(
            race->iFormID,
            reinterpret_cast<IRaceSubGraphDataFunctor &>(collector));
        raceKeywordBaseArray.clear();
      }
    }
  }
  ScrapArray identifierA(8);
  {
    FindLambda lambda = {&identifierA, &bfoundData, &arImportantIdentifiersA};
    FormArrayT<TESForm *> &forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArray;
    auto it = forms.begin();
    TESForm **end = forms.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && !TESObjectWEAP_lambda_8cecbd2a_operator_call(&lambda, form))
        break;
    }
  }
  return bfoundData;
}
}   // namespace ns_WeaponUtils_FindImportantWeaponSubgraphs

// @f4 0x14034e670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectWEAP_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_3917b636_operator_call

// @f4 0x14034e6c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectWEAP_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_4b841932_operator_call

// @f4 0x14034e730  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int TESObjectWEAP_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14034e790  bsmain/Setting.h:728
namespace ns_TESObjectWEAP_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* bres;
    Checker* __this;
};

// Folds the checker's answer for the item into the result; always continues.
int TESObjectWEAP_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->bres &= state->__this->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_8070c6ed_operator_call

// @f4 0x14034e7e0  game/ai/AIProcess.h:1380
namespace ns_TESObjectWEAP_lambda_06749956_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectWEAP_lambda_06749956_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_06749956_operator_call

// @f4 0x14034e810  game/ai/AIProcess.h:1395
namespace ns_TESObjectWEAP_lambda_2b784756_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectWEAP_lambda_2b784756_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_2b784756_operator_call

// @f4 0x14034e890  shared/tesforms/objects/tesobjectweapbridge.cxx:41
namespace ns_WeaponProperties_ModKeywords {
void BGSKeywordForm_ModKeywords();

void WeaponProperties_ModKeywords(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace ns_WeaponProperties_ModKeywords

// @f4 0x14034e8a0  shared/tesforms/objects/tesobjectweapbridge.cxx:51
namespace ns_WeaponProperties_ModDamageTypes {
namespace BGSMod {
namespace Property {
class Mod;
}
}
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* pDamageTypesA;  // +0xb0
};

class TESObjectWEAP
{
public:
    char m_pad[0x248];
    DamageTypeArray* damageTypes;  // +0x248 (the weapon's own instance data starts at +0x198)
};

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void BGSTypedFormValuePair_ModValues(DamageTypeArray** list, const BGSMod::Property::Mod* mod, TESObjectWEAP* baseObject, DamageTypeArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vdDamageTypeValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponDamageTypeValuesProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSTypedFormValuePair_ModValues(&arData->pDamageTypesA, arMod, apObj, apObj->damageTypes, acRank);
}
}   // namespace ns_WeaponProperties_ModDamageTypes

// @f4 0x14034e8d0  shared/tesforms/objects/tesobjectweapbridge.cxx:57
namespace ns_WeaponProperties_GetDamageTypes {
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* pDamageTypesA;  // +0xb0
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSMod_Filter_Value
{
    void SetPairList(void* value)
    {
        eOP = 3;
        p = value;
    }

    unsigned int eOP;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vdDamageTypeValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDamageTypeValuesProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetPairList(arData->pDamageTypesA);
    return true;
}
}   // namespace ns_WeaponProperties_GetDamageTypes

// @f4 0x14034e8f0  shared/tesforms/objects/tesobjectweapbridge.cxx:68
namespace ns_WeaponProperties_ModActorValues {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* pActorValuesA;  // +0xb8
};

class BGSMod_Property_Mod;

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void BGSTypedFormValuePair_ModValues(ActorValueArray** list, const BGSMod_Property_Mod* mod, TESBoundObject* baseObject, ActorValueArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vaActorValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponActorValuesProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    BGSTypedFormValuePair_ModValues(&arData->pActorValuesA, arMod, apObj, apObj->GetBaseInstanceData()->pActorValuesA, acRank);
}
}   // namespace ns_WeaponProperties_ModActorValues

// @f4 0x14034e960  shared/tesforms/objects/tesobjectweapbridge.cxx:77
namespace ns_WeaponProperties_GetActorValues {
struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* pActorValuesA;  // +0xb8
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSMod_Filter_Value
{
    void SetPairList(void* value)
    {
        eOP = 3;
        p = value;
    }

    unsigned int eOP;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vaActorValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponActorValuesProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetPairList(arData->pActorValuesA);
    return true;
}
}   // namespace ns_WeaponProperties_GetActorValues

// @f4 0x14034e980  shared/tesforms/objects/tesobjectweapbridge.cxx:88
void EnchantmentItem_ModEnchantments();

void WeaponProperties_ModEnchantments(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}

// @f4 0x14034e990  shared/tesforms/objects/tesobjectweapbridge.cxx:98
namespace ns_WeaponProperties_ModMaterialSwaps {
void BGSMaterialSwap_ModMaterialSwaps();

void WeaponProperties_ModMaterialSwaps(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace ns_WeaponProperties_ModMaterialSwaps

// @f4 0x14034e9a0  shared/tesforms/objects/tesobjectweapbridge.cxx:108
namespace ns_WeaponProperties_ModAimModel {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int iFormFlags;       // +0x10
    unsigned int iFormID;      // +0x14
    char m_pad18[0x2];
    unsigned char cFormType;   // +0x1a
};

class BGSAimModel : public TESForm
{
public:
    enum { kTypeID = 0x8d };  // AMDL
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};


// One property mod: its value, then the operation bits.
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "paAimModel" weapon instance property (the string sits next to it in the
// property table): only an aim model form is taken; a temporary aim model the instance owned is deleted first.
void SetWeaponAimModelProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* baseWeapon, unsigned char acRank)
{
    TESForm* pform = arMod->Data.form;
    if (pform && pform->cFormType == BGSAimModel::kTypeID)
    {
        BGSAimModel* oldAimModel = arData->pAimModel;
        if (oldAimModel && oldAimModel->IsTemporary())
            delete oldAimModel;
        arData->pAimModel = static_cast<BGSAimModel*>(pform);
    }
}
}   // namespace ns_WeaponProperties_ModAimModel

// @f4 0x14034ea00  shared/tesforms/objects/tesobjectweapbridge.cxx:127
namespace ns_WeaponProperties_ModZoomData {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int iFormFlags;       // +0x10
    unsigned int iFormID;      // +0x14
    char m_pad18[0x2];
    unsigned char cFormType;   // +0x1a
};

class BGSZoomData : public TESForm
{
public:
    enum { kTypeID = 0x92 };  // ZOOM
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* pZoomData;  // +0x90
};


// One property mod: its value, then the operation bits.
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pzZoomData" weapon instance property (the string sits next to it in the
// property table): only a zoom data form is taken; a temporary zoom data the instance owned is deleted first.
void SetWeaponZoomDataProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* baseWeapon, unsigned char acRank)
{
    TESForm* pform = arMod->Data.form;
    if (pform && pform->cFormType == BGSZoomData::kTypeID)
    {
        BGSZoomData* oldZoomData = arData->pZoomData;
        if (oldZoomData && oldZoomData->IsTemporary())
            delete oldZoomData;
        arData->pZoomData = static_cast<BGSZoomData*>(pform);
    }
}
}   // namespace ns_WeaponProperties_ModZoomData

// @f4 0x14034ea90  shared/tesforms/objects/tesobjectweapbridge.cxx:155
namespace ns_WeaponProperties_GetOriginalRangedData {
struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Vtbl {
    uint8_t unk00[0x2b8];
    void* (__fastcall* fn2b8)(void*);
};

struct Obj {
    Vtbl* vtable;
};

struct Res {
    uint8_t unk00[0x98];
    Cls* ptr98;
};

extern "C" void WeaponProperties_GetOriginalRangedData(Cls* arData, Obj* apObj)
{
    if (apObj == nullptr) {
        return;
    }
    Res* res = static_cast<Res*>(apObj->vtable->fn2b8(apObj));
    Cls* porigranged = res->ptr98;
    if (porigranged != nullptr) {
        arData->unk00 = porigranged->unk00;
        arData->unk08 = porigranged->unk08;
        arData->unk10 = porigranged->unk10;
        arData->unk18 = porigranged->unk18;
        arData->unk20 = porigranged->unk20;
        arData->unk28 = porigranged->unk28;
    }
}
}   // namespace ns_WeaponProperties_GetOriginalRangedData

// @f4 0x14034eb20  shared/tesforms/objects/tesobjectweapbridge.cxx:177
namespace ns_WeaponProperties_GetOrCreateZoomData {
// src: PC_PDB_2019 0x14034eb20
// WeaponProperties::`anonymous namespace'::GetOrCreateZoomData

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

class BGSZoomData;
class MemoryManager
{
    friend class BGSZoomData;
protected:
    static void UpdateInitState(char* buffer, unsigned* state) throw();
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESForm
{
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void vslot58();
    virtual void vslot59();
    virtual void vslot60();
    virtual void vslot61();
    virtual void vslot62();
    virtual void vslot63();
    virtual void vslot64();
    virtual void SetFormID(uint32_t a, bool b);
    void SetTemporary() throw();

    uint8_t pad08[8];
    uint32_t flags;             // 0x10

    bool IsTemporaryFlag() const { return (flags >> 14) & 1; }
};

class BGSZoomData : public TESForm
{
public:
    BGSZoomData() throw();
    BGSZoomData(const BGSZoomData& other) throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, (unsigned*)&MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    uint8_t pad[0x40 - 0x18];
};

struct InstanceData
{
    uint8_t pad00[0x90];
    BGSZoomData* pZoomData;     // 0x90
};

BGSZoomData* WeaponProperties_GetOrCreateZoomData(InstanceData* arData)
{
    if (!arData->pZoomData)
    {
        arData->pZoomData = new BGSZoomData();
    }
    else if (!arData->pZoomData->IsTemporaryFlag())
    {
        arData->pZoomData = new BGSZoomData(*arData->pZoomData);
    }
    arData->pZoomData->SetTemporary();
    arData->pZoomData->SetFormID(0, true);
    return arData->pZoomData;
}
}   // namespace ns_WeaponProperties_GetOrCreateZoomData

// @f4 0x14034ec10  shared/tesforms/objects/tesobjectweapbridge.cxx:195
namespace ns_WeaponProperties_ModZDCameraOffsetX {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class Data
{
public:
    Data() throw();
    ~Data() throw() { BGSZoomData_Data_dtor(this); }

    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

// Copies one zoom data record into another.
Data* BGSZoomData_Data_operator_assign(Data* zoomData, const Data* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
namespace BGSMod {
namespace Property {
class Mod;
}
}

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetXProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    Data data;
    if (apObj && apObj->zoomData)
        BGSZoomData_Data_operator_assign(&data, &apObj->zoomData->ZoomData);
    float fbaseval = data.CameraOffset_x;
    BGSZoomData* pzd = WeaponProperties_GetOrCreateZoomData(arData);
    pzd->ZoomData.CameraOffset_x = BGSMod_Property_Mod_StepValue_float(arMod, pzd->ZoomData.CameraOffset_x, fbaseval, acRank);
}
}   // namespace ns_WeaponProperties_ModZDCameraOffsetX

// @f4 0x14034ecc0  shared/tesforms/objects/tesobjectweapbridge.cxx:210
namespace ns_WeaponProperties_GetZDCameraOffsetX {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class Data
{
public:
    Data() throw();
    ~Data() throw() { BGSZoomData_Data_dtor(this); }

    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* pZoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetXProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    if (arData->pZoomData)
    {
        arDest->SetFloat(arData->pZoomData->ZoomData.CameraOffset_x);
    }
    else
    {
        Data data;
        arDest->SetFloat(data.CameraOffset_x);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZDCameraOffsetX

// @f4 0x14034ed20  shared/tesforms/objects/tesobjectweapbridge.cxx:227
namespace ns_WeaponProperties_ModZDCameraOffsetY {
struct ScaleBlock;
void BGSZoomData_Data_operator_assign(ScaleBlock* dst, const ScaleBlock* src) throw();
void BGSZoomData_Data_dtor(ScaleBlock* block) throw();

// 0x18-byte value block: ctor sets the leading float to 1.0, the rest to zero.
struct ScaleBlock
{
    ScaleBlock();
    ~ScaleBlock() { BGSZoomData_Data_dtor(this); }
    ScaleBlock& operator=(const ScaleBlock& rhs)
    {
        BGSZoomData_Data_operator_assign(this, &rhs);
        return *this;
    }

    float    fScale;   // 00
    float    fOffset;  // 04
    uint64_t uiFlags;  // 08
    float    fValue;   // 10
    uint32_t uiExtra;  // 14
};

struct ScaleSource
{
    char                pad00[0x20];
    ScaleBlock block;  // 20
};

struct ScaleOwner
{
    char         pad00[0x228];
    ScaleSource* pSource;  // 228
};

struct BGSZoomData
{
    char  pad00[0x30];
    float ZoomData_CameraOffset_y;  // 30
};

namespace BGSMod {
namespace Property {
struct Mod;
}
}
float BGSMod_Property_Mod_StepValue_float(BGSMod::Property::Mod* modifier, float current, float scale, uint8_t level) throw();

struct TESObjectWEAP {
struct InstanceData;
};
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TESObjectWEAP::InstanceData* target) throw();

void WeaponProperties_ModZDCameraOffsetY(TESObjectWEAP::InstanceData* arData, BGSMod::Property::Mod* arMod, ScaleOwner* apObj, uint8_t acRank)
{
    ScaleBlock data;
    if (apObj && apObj->pSource)
        data = apObj->pSource->block;
    float fbaseval = data.fValue;
    BGSZoomData* pzd = WeaponProperties_GetOrCreateZoomData(arData);
    pzd->ZoomData_CameraOffset_y = BGSMod_Property_Mod_StepValue_float(arMod, pzd->ZoomData_CameraOffset_y, fbaseval, acRank);
}
}   // namespace ns_WeaponProperties_ModZDCameraOffsetY

// @f4 0x14034edd0  shared/tesforms/objects/tesobjectweapbridge.cxx:237
namespace ns_WeaponProperties_GetZDCameraOffsetY {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class Data
{
public:
    Data() throw();
    ~Data() throw() { BGSZoomData_Data_dtor(this); }

    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* pZoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetY" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetYProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    if (arData->pZoomData)
    {
        arDest->SetFloat(arData->pZoomData->ZoomData.CameraOffset_y);
    }
    else
    {
        Data data;
        arDest->SetFloat(data.CameraOffset_y);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZDCameraOffsetY

// @f4 0x14034ee30  shared/tesforms/objects/tesobjectweapbridge.cxx:254
namespace ns_WeaponProperties_ModZDCameraOffsetZ {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class Data
{
public:
    Data() throw();
    ~Data() throw() { BGSZoomData_Data_dtor(this); }

    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

// Copies one zoom data record into another.
Data* BGSZoomData_Data_operator_assign(Data* zoomData, const Data* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
namespace BGSMod {
namespace Property {
class Mod;
}
}

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetZProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    Data data;
    if (apObj && apObj->zoomData)
        BGSZoomData_Data_operator_assign(&data, &apObj->zoomData->ZoomData);
    float fbaseval = data.CameraOffset_z;
    BGSZoomData* pzd = WeaponProperties_GetOrCreateZoomData(arData);
    pzd->ZoomData.CameraOffset_z = BGSMod_Property_Mod_StepValue_float(arMod, pzd->ZoomData.CameraOffset_z, fbaseval, acRank);
}
}   // namespace ns_WeaponProperties_ModZDCameraOffsetZ

// @f4 0x14034eee0  shared/tesforms/objects/tesobjectweapbridge.cxx:264
namespace ns_WeaponProperties_GetZDCameraOffsetZ {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class Data
{
public:
    Data() throw();
    ~Data() throw() { BGSZoomData_Data_dtor(this); }

    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* pZoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetZProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    if (arData->pZoomData)
    {
        arDest->SetFloat(arData->pZoomData->ZoomData.CameraOffset_z);
    }
    else
    {
        Data data;
        arDest->SetFloat(data.CameraOffset_z);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZDCameraOffsetZ

// @f4 0x14034ef40  shared/tesforms/objects/tesobjectweapbridge.cxx:281
namespace ns_WeaponProperties_ModZoomOverlay {
// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
struct Data
{
    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        void* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "eoZoomDataOverlay" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponZoomDataOverlayProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(arData);
    if (zoomData && !(arMod->operationFlags & 0x1800))
        zoomData->ZoomData.uiOverlay = arMod->Data.i;
}
}   // namespace ns_WeaponProperties_ModZoomOverlay

// @f4 0x14034ef70  shared/tesforms/objects/tesobjectweapbridge.cxx:288
namespace ns_WeaponProperties_GetZoomOverlay {
struct Data
{
    float fFOVMult;
    uint32_t uiOverlay;
    float uiISModFormID;
    float CameraOffset_x;
    float CameraOffset_y;
    float CameraOffset_z;
};

struct ZoomForm
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    uint32_t editorData;
    Data parameters;
};

struct TESObjectWEAP {
struct InstanceData
{
    const ZoomForm* GetZoomForm() const
    {
        const size_t zoomFormOffset = 0x90;
        return *reinterpret_cast<const ZoomForm* const*>(
            this + zoomFormOffset);
    }
};
};

struct BGSMod_Filter_Value
{
    enum Type
    {
        Float,
        Object
    };

    Type eOP;
    union
    {
        uint32_t integer;
        float decimal;
        void* object;
    };

    void SetInteger(uint32_t value)
    {
        eOP = Object;
        integer = value;
    }
};

void BGSZoomData_Data_ctor(Data* parameters);
void BGSZoomData_Data_dtor(Data* parameters);

bool WeaponProperties_GetZoomOverlay(const TESObjectWEAP::InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    const ZoomForm* zoom = arData->GetZoomForm();
    if (zoom)
    {
        arDest->SetInteger(zoom->parameters.uiOverlay);
    }
    else
    {
        Data data;
        BGSZoomData_Data_ctor(&data);
        arDest->SetInteger(data.uiOverlay);
        BGSZoomData_Data_dtor(&data);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZoomOverlay

// @f4 0x14034efd0  shared/tesforms/objects/tesobjectweapbridge.cxx:306
namespace ns_WeaponProperties_ModZoomIS {
class TESForm
{
public:
    char m_pad[0x1a];
    unsigned char formType;  // +0x1a
};

class TESImageSpaceModifier : public TESForm
{
public:
    enum { kTypeID = 0x5d };  // IMAD
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESImageSpaceModifier* pISMod;  // +0x38
};


// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but an image space modifier clears it.
void SetWeaponZoomDataImageSpaceProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* baseWeapon, unsigned char acRank)
{
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(arData);
    if (zoomData && !(arMod->operationFlags & 0x1800))
    {
        TESForm* form = arMod->Data.form;
        zoomData->pISMod = (form && form->formType == TESImageSpaceModifier::kTypeID) ? static_cast<TESImageSpaceModifier*>(form) : 0;
    }
}
}   // namespace ns_WeaponProperties_ModZoomIS

// @f4 0x14034f010  shared/tesforms/objects/tesobjectweapbridge.cxx:318
namespace ns_WeaponProperties_GetZoomIS {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESForm* pISMod;  // +0x38
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* pZoomData;  // +0x90
};

// src: reasoned name. Getter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataImageSpaceProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    TESForm* imageSpace = arData->pZoomData ? arData->pZoomData->pISMod : 0;
    arDest->SetInt(imageSpace ? imageSpace->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetZoomIS

// @f4 0x14034f050  shared/tesforms/objects/tesobjectweapbridge.cxx:333
void BGSBlockBashData_ModBlockBashImpactData();

void WeaponProperties_ModBlockBashImpactData(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}

// @f4 0x14034f060  shared/tesforms/objects/tesobjectweapbridge.cxx:343
void BGSBlockBashData_ModBlockBashMaterial();

void WeaponProperties_ModBlockBashMaterial(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}

// @f4 0x14034f070  shared/tesforms/objects/tesobjectweapbridge.cxx:351
namespace ns_WeaponProperties_GetOrCreateAimModel {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AimModel
{
    const void* const* vtable;
    void* SourceFiles;
    uint32_t iFormFlags;

    bool IsRegistered() const
    {
        return (static_cast<uint8_t>(iFormFlags >> 14) & 1) != 0;
    }

    void SetFormIdentifier(uint32_t identifier, bool update)
    {
        typedef void (*SetIdentifier)(AimModel*, uint32_t, bool);
        const size_t setIdentifierSlot = 65;
        reinterpret_cast<SetIdentifier>(vtable[setIdentifierSlot])(this, identifier, update);
    }
};

AimModel* BGSAimModel_ctor(void* storage);
AimModel* BGSAimModel_ctor_2(void* storage, const AimModel* source);
void TESForm_SetTemporary(AimModel* model);

inline void* AllocateAimModel()
{
    const size_t aimModelSize = 0x60;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aimModelSize, 0, false);
}

struct WeaponAimData
{
    AimModel* WeaponProperties_GetOrCreateAimModel();

    AimModel*& Model()
    {
        const size_t modelOffset = 0x88;
        uint8_t* fields = reinterpret_cast<uint8_t*>(this);
        return *reinterpret_cast<AimModel**>(fields + modelOffset);
    }
};

AimModel* WeaponAimData::WeaponProperties_GetOrCreateAimModel()
{
    if (!Model())
    {
        void* storage = AllocateAimModel();
        Model() = storage ? BGSAimModel_ctor(storage) : 0;
    }
    else if (!Model()->IsRegistered())
    {
        void* storage = AllocateAimModel();
        Model() = storage ? BGSAimModel_ctor_2(storage, Model()) : 0;
    }
    TESForm_SetTemporary(Model());
    Model()->SetFormIdentifier(0, true);
    return Model();
}
}   // namespace ns_WeaponProperties_GetOrCreateAimModel

// @f4 0x14034f160  shared/tesforms/objects/tesobjectweapbridge.cxx:367
namespace ns_WeaponProperties_GetOrCreateRangedData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* pool, int* initFlag);
void* MemoryManager_Allocate(MemoryManager* pool, size_t size, uint32_t alignment, bool aligned);

namespace TESObjectWEAP {
struct RangedData {
    void* pOverrideProjectile;
    uint32_t fFireSeconds;
    uint32_t fFiringRumbleLeftMotorStrength;
    uint32_t fFiringRumbleRightMotorStrength;
    uint32_t fFiringRumbleDuration;
    uint32_t fReloadSeconds;
    uint32_t fBoltChargeSeconds;
    uint64_t qword20;
    uint32_t eRumblePattern;
    uint8_t cNumProjectiles;
    uint8_t pad2D[3];
};

struct InstanceData {
    uint8_t pad00[0x98];
    RangedData* pRangedData;
};
}

namespace WeaponProperties {
namespace {

// src: PC_PDB_2019 0x14034f160
TESObjectWEAP::RangedData* GetOrCreateRangedData(TESObjectWEAP::InstanceData& arData)
{
    TESObjectWEAP::RangedData* pret = arData.pRangedData;
    if (!pret) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        pret = static_cast<TESObjectWEAP::RangedData*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
        if (pret) {
            pret->pOverrideProjectile = nullptr;
            pret->fFireSeconds = 0;
            pret->fFiringRumbleLeftMotorStrength = 0x3f000000;
            pret->fFiringRumbleRightMotorStrength = 0x3f800000;
            pret->fFiringRumbleDuration = 0x3ea8f5c3;
            pret->fReloadSeconds = 0;
            pret->fBoltChargeSeconds = 0;
            pret->qword20 = 0x3e800000;
            pret->eRumblePattern = 0;
            pret->cNumProjectiles = 1;
        } else {
            pret = nullptr;
        }
        arData.pRangedData = pret;
    }
    return pret;
}

}
}
}   // namespace ns_WeaponProperties_GetOrCreateRangedData

// @f4 0x14034f200  shared/tesforms/objects/tesobjectweapbridge.cxx:385
namespace ns_WeaponProperties_ModRangedOverrideProj {
class TESForm
{
public:
    char m_pad[0x1a];
    unsigned char formType;  // +0x1a
};

class BGSProjectile : public TESForm
{
public:
    enum { kTypeID = 0x33 };  // PROJ
};

struct TESObjectWEAP_RangedData
{
    BGSProjectile* pOverrideProjectile;  // +0x00
};


// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own firing data, cloning the shared one first when needed.
TESObjectWEAP_RangedData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "ppOverrideProjectile" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but a projectile clears it.
void SetWeaponOverrideProjectileProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* baseWeapon, unsigned char acRank)
{
    TESObjectWEAP_RangedData* firingData = WeaponProperties_GetOrCreateRangedData(arData);
    if (firingData && !(arMod->operationFlags & 0x1800))
    {
        TESForm* form = arMod->Data.form;
        firingData->pOverrideProjectile = (form && form->formType == BGSProjectile::kTypeID) ? static_cast<BGSProjectile*>(form) : 0;
    }
}
}   // namespace ns_WeaponProperties_ModRangedOverrideProj

// @f4 0x14034f240  shared/tesforms/objects/tesobjectweapbridge.cxx:534
namespace ns_WeaponProperties_ModfSpeed {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float fSpeed;  // +0xc8
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fspeed" weapon instance property (the string sits next to it in
// the property table): mods the speed, using the base object's own speed for multiplied mods.
void WeaponProperties_ModfSpeed(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fSpeed;
    else
        basedata = 0.0f;
    arData->fSpeed = BGSMod_Property_Mod_StepValue_float(arMod, arData->fSpeed, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfSpeed

// @f4 0x14034f2d0  shared/tesforms/objects/tesobjectweapbridge.cxx:534
namespace ns_WeaponProperties_GetfSpeed {
class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float fSpeed;  // +0xc8
};

// A typed property value: type 0 holds a float.
struct Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        uValue_f = value;
    }

    unsigned int eOP;
    union
    {
        float uValue_f;
        void* uValue;
    };
};

// Getter of the "fspeed" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfSpeed(const TBO_InstanceData* arData, Value* arDest)
{
    arDest->SetFloat(arData->fSpeed);
    return true;
}
}   // namespace ns_WeaponProperties_GetfSpeed

// @f4 0x14034f2f0  shared/tesforms/objects/tesobjectweapbridge.cxx:535
namespace ns_WeaponProperties_ModfReloadSpeed {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float fReloadSpeed;  // +0xc4
};

class BGSMod_Property_Mod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod_Property_Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fReloadSpeed" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponReloadSpeedProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fReloadSpeed;
    else
        basedata = 0.0f;
    arData->fReloadSpeed = BGSMod_Property_Mod_StepValue_float(arMod, arData->fReloadSpeed, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfReloadSpeed

// @f4 0x14034f380  shared/tesforms/objects/tesobjectweapbridge.cxx:535
namespace ns_WeaponProperties_GetfReloadSpeed {
class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float fReloadSpeed;  // +0xc4
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fReloadSpeed" weapon instance property (the string sits next to it in the property table).
bool GetWeaponReloadSpeedProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fReloadSpeed);
    return true;
}
}   // namespace ns_WeaponProperties_GetfReloadSpeed

// @f4 0x14034f3a0  shared/tesforms/objects/tesobjectweapbridge.cxx:536
namespace ns_WeaponProperties_ModfReach {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float fReach;  // +0xcc
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "freach" weapon instance property (the string sits next to it in
// the property table): mods the reach, using the base object's own reach for multiplied mods.
void WeaponProperties_ModfReach(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fReach;
    else
        basedata = 0.0f;
    arData->fReach = BGSMod_Property_Mod_StepValue_float(arMod, arData->fReach, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfReach

// @f4 0x14034f430  shared/tesforms/objects/tesobjectweapbridge.cxx:536
namespace ns_WeaponProperties_GetfReach {
class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float fReach;  // +0xcc
};

// A typed property value: type 0 holds a float.
struct Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        uValue_f = value;
    }

    unsigned int eOP;
    union
    {
        float uValue_f;
        void* uValue;
    };
};

// Getter of the "freach" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfReach(const TBO_InstanceData* arData, Value* arDest)
{
    arDest->SetFloat(arData->fReach);
    return true;
}
}   // namespace ns_WeaponProperties_GetfReach

// @f4 0x14034f450  shared/tesforms/objects/tesobjectweapbridge.cxx:537
namespace ns_WeaponProperties_ModfMinRange {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float fMinRange;  // +0xd0
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fminrange" weapon instance property (the string sits next to it in
// the property table): mods the minimum range, using the base object's own minimum range for multiplied mods.
void WeaponProperties_ModfMinRange(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fMinRange;
    else
        basedata = 0.0f;
    arData->fMinRange = BGSMod_Property_Mod_StepValue_float(arMod, arData->fMinRange, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfMinRange

// @f4 0x14034f4e0  shared/tesforms/objects/tesobjectweapbridge.cxx:537
namespace ns_WeaponProperties_GetfMinRange {
class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float fMinRange;  // +0xd0
};

// A typed property value: type 0 holds a float.
struct Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        uValue_f = value;
    }

    unsigned int eOP;
    union
    {
        float uValue_f;
        void* uValue;
    };
};

// Getter of the "fminrange" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfMinRange(const TBO_InstanceData* arData, Value* arDest)
{
    arDest->SetFloat(arData->fMinRange);
    return true;
}
}   // namespace ns_WeaponProperties_GetfMinRange

// @f4 0x14034f500  shared/tesforms/objects/tesobjectweapbridge.cxx:538
namespace ns_WeaponProperties_ModfMaxRange {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float fMaxRange;  // +0xd4
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fmaxrange" weapon instance property (the string sits next to it in
// the property table): mods the maximum range, using the base object's own maximum range for multiplied mods.
void WeaponProperties_ModfMaxRange(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fMaxRange;
    else
        basedata = 0.0f;
    arData->fMaxRange = BGSMod_Property_Mod_StepValue_float(arMod, arData->fMaxRange, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfMaxRange

// @f4 0x14034f590  shared/tesforms/objects/tesobjectweapbridge.cxx:538
namespace ns_WeaponProperties_GetfMaxRange {
class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float fMaxRange;  // +0xd4
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fmaxrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMaxRangeProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fMaxRange);
    return true;
}
}   // namespace ns_WeaponProperties_GetfMaxRange

// @f4 0x14034f5b0  shared/tesforms/objects/tesobjectweapbridge.cxx:539
namespace ns_WeaponProperties_ModfAttackDelaySec {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float fAttackDelaySec;  // +0xd8
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fattackDelaySec" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackDelaySecProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fAttackDelaySec;
    else
        basedata = 0.0f;
    arData->fAttackDelaySec = BGSMod_Property_Mod_StepValue_float(arMod, arData->fAttackDelaySec, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfAttackDelaySec

// @f4 0x14034f640  shared/tesforms/objects/tesobjectweapbridge.cxx:539
namespace ns_WeaponProperties_GetfAttackDelaySec {
class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float fAttackDelaySec;  // +0xd8
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fattackDelaySec" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDelaySecProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fAttackDelaySec);
    return true;
}
}   // namespace ns_WeaponProperties_GetfAttackDelaySec

// @f4 0x14034f660  shared/tesforms/objects/tesobjectweapbridge.cxx:540
namespace ns_WeaponProperties_ModfDamageToWeaponMult {
extern "C" float BGSMod_Property_Mod_StepValue_float(void* a, float b, float c, uint8_t d);

struct InstanceData {
    uint8_t unk00[0xdc];
    float fDamageToWeaponMult;
};

struct WeaponProperties_ModfDamageToWeaponMult_Sub {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct WeaponProperties_ModfDamageToWeaponMult_Vtbl {
    uint8_t unk00[0x2b8];
    WeaponProperties_ModfDamageToWeaponMult_Sub* (__fastcall* func2b8)(void*);
};

struct TESBoundObject {
    WeaponProperties_ModfDamageToWeaponMult_Vtbl* vtable;
};

extern "C" void WeaponProperties_ModfDamageToWeaponMult(InstanceData* arData, void* arMod, TESBoundObject* apObj, uint8_t acRank)
{
    float xmm2;
    if (apObj != nullptr) {
        WeaponProperties_ModfDamageToWeaponMult_Sub* result = apObj->vtable->func2b8(apObj);
        if (result != nullptr) {
            WeaponProperties_ModfDamageToWeaponMult_Sub* result2 = apObj->vtable->func2b8(apObj);
            xmm2 = result2->unkdc;
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = arData->fDamageToWeaponMult;
    float xmm0 = BGSMod_Property_Mod_StepValue_float(arMod, xmm1, xmm2, acRank);
    arData->fDamageToWeaponMult = xmm0;
}
}   // namespace ns_WeaponProperties_ModfDamageToWeaponMult

// @f4 0x14034f710  shared/tesforms/objects/tesobjectweapbridge.cxx:541
namespace ns_WeaponProperties_ModfOutOfRangeDamageMult {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float fOutOfRangeDamageMult;  // +0xe0
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "foutofrangedamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponOutOfRangeDamageMultProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fOutOfRangeDamageMult;
    else
        basedata = 0.0f;
    arData->fOutOfRangeDamageMult = BGSMod_Property_Mod_StepValue_float(arMod, arData->fOutOfRangeDamageMult, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfOutOfRangeDamageMult

// @f4 0x14034f7a0  shared/tesforms/objects/tesobjectweapbridge.cxx:541
namespace ns_WeaponProperties_GetfOutOfRangeDamageMult {
class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float fOutOfRangeDamageMult;  // +0xe0
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "foutofrangedamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponOutOfRangeDamageMultProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fOutOfRangeDamageMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetfOutOfRangeDamageMult

// @f4 0x14034f7c0  shared/tesforms/objects/tesobjectweapbridge.cxx:542
namespace ns_WeaponProperties_ModfSecondaryDamage {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float fSecondaryDamage;  // +0xe4
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fsecondarydamage" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSecondaryDamageProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fSecondaryDamage;
    else
        basedata = 0.0f;
    arData->fSecondaryDamage = BGSMod_Property_Mod_StepValue_float(arMod, arData->fSecondaryDamage, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfSecondaryDamage

// @f4 0x14034f850  shared/tesforms/objects/tesobjectweapbridge.cxx:542
namespace ns_WeaponProperties_GetfSecondaryDamage {
class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float fSecondaryDamage;  // +0xe4
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fsecondarydamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSecondaryDamageProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fSecondaryDamage);
    return true;
}
}   // namespace ns_WeaponProperties_GetfSecondaryDamage

// @f4 0x14034f870  shared/tesforms/objects/tesobjectweapbridge.cxx:543
namespace ns_WeaponProperties_ModfCriticalChargeBonus {
namespace BGSMod {
namespace Property {
struct Mod;
}
}

struct InstanceData
{
    const void* methods;
    uint32_t uiRefCount;
    const void* pAttackSound;
    const void* pAttackSound2D;
    const void* pAttackLoop;
    const void* pAttackFailSound;
    const void* pIdleSound;
    const void* pEquipSound;
    const void* pUnEquipSound;
    const void* pFastEquipSound;
    const void* pBlockBashData;
    const void* pImpactDataSet;
    const void* pNPCAddAmmoList;
    const void* pAmmo;
    const void* pEquipSlot;
    const void* pEffect;
    const void* pKeywords;
    const void* pAimModel;
    const void* pZoomData;
    const void* pRangedData;
    const void* pEnchantments;
    const void* pMaterialSwapA;
    const void* pDamageTypesA;
    const void* pActorValuesA;
    float fAttackSeconds;
    float fReloadSpeed;
    float fSpeed;
    float fReach;
    float fMinRange;
    float fMaxRange;
    float fAttackDelaySec;
    float fDamageToWeaponMult;
    float fOutOfRangeDamageMult;
    float fSecondaryDamage;
    float fCriticalChargeBonus;
};

struct TESBoundObject
{
    typedef const InstanceData* (*GetInstanceMethod)(const TESBoundObject* weapon);

    const InstanceData* GetBaseInstance() const
    {
        return reinterpret_cast<GetInstanceMethod>(methods[0x57])(this);
    }

    const void* const* methods;
};

float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* modifier, float current, float base,
                    uint8_t rank);

void WeaponProperties_ModfCriticalChargeBonus(InstanceData* arData, const BGSMod::Property::Mod* arMod,
                   const TESBoundObject* apObj, uint8_t acRank)
{
    const float basedata = apObj && apObj->GetBaseInstance()
        ? apObj->GetBaseInstance()->fCriticalChargeBonus : 0.0f;
    arData->fCriticalChargeBonus =
        BGSMod_Property_Mod_StepValue_float(arMod, arData->fCriticalChargeBonus, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfCriticalChargeBonus

// @f4 0x14034f900  shared/tesforms/objects/tesobjectweapbridge.cxx:543
namespace ns_WeaponProperties_GetfCriticalChargeBonus {
class TBO_InstanceData
{
public:
    char m_pad[0xe8];
    float fCriticalChargeBonus;  // +0xe8
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticalchargebonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalChargeBonusProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fCriticalChargeBonus);
    return true;
}
}   // namespace ns_WeaponProperties_GetfCriticalChargeBonus

// @f4 0x14034f920  shared/tesforms/objects/tesobjectweapbridge.cxx:544
namespace ns_WeaponProperties_ModeHitBehavior {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int eHitBehavior;  // +0x118
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
    } value;
    float value2;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ehhitbehavior" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponHitBehaviorProperty(TBO_InstanceData* arData, const BGSModPropertyMod* arMod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->eHitBehavior = arMod->value.i;
}
}   // namespace ns_WeaponProperties_ModeHitBehavior

// @f4 0x14034f940  shared/tesforms/objects/tesobjectweapbridge.cxx:544
namespace ns_WeaponProperties_GeteHitBehavior {
class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int eHitBehavior;  // +0x118
};

// src: reasoned name. Getter of the "ehhitbehavior" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHitBehaviorProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->eHitBehavior);
    return true;
}
}   // namespace ns_WeaponProperties_GeteHitBehavior

// @f4 0x14034f960  shared/tesforms/objects/tesobjectweapbridge.cxx:545
namespace ns_WeaponProperties_ModusRank {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short usRank;  // +0x134
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to an unsigned short value (set, multiply-add or add, scaled by rank).
unsigned short BGSMod_Property_Mod_StepValue_int(const BGSMod::Property::Mod* mod, unsigned short value, unsigned short baseValue, unsigned char modRank);

// src: reasoned name. Setter of the "irank" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponRankProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    unsigned short baseObjectValue;
    if (apObj && apObj->GetBaseInstanceData())
        baseObjectValue = apObj->GetBaseInstanceData()->usRank;
    else
        baseObjectValue = 0;
    arData->usRank = BGSMod_Property_Mod_StepValue_int(arMod, arData->usRank, baseObjectValue, acRank);
}
}   // namespace ns_WeaponProperties_ModusRank

// @f4 0x14034f9f0  shared/tesforms/objects/tesobjectweapbridge.cxx:545
namespace ns_WeaponProperties_GetusRank {
class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short usRank;  // +0x134
};


// src: reasoned name. Getter of the "irank" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRankProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->usRank);
    return true;
}
}   // namespace ns_WeaponProperties_GetusRank

// @f4 0x14034fa10  shared/tesforms/objects/tesobjectweapbridge.cxx:546
namespace ns_WeaponProperties_ModusAmmoCapacity {
struct FormWithInstanceData;
namespace BGSMod {
namespace Property {
struct Mod;
}
}

struct FormInstanceDispatch
{
    void (*formOperations[87])();
    FormWithInstanceData* (*getInstanceData)(FormWithInstanceData* form);
};

struct FormWithInstanceData
{
    const FormInstanceDispatch* dispatch;
    uint8_t formState[0x128];
    uint16_t instanceFlags;

    FormWithInstanceData* GetInstanceData()
    {
        return dispatch->getInstanceData(this);
    }
};

uint16_t BGSMod_Property_Mod_StepValue_int(BGSMod::Property::Mod* context, uint16_t currentFlags,
                      uint16_t sourceFlags, bool useOverride);

void WeaponProperties_ModusAmmoCapacity(FormWithInstanceData* arData, BGSMod::Property::Mod* arMod,
                   FormWithInstanceData* apObj, bool acRank)
{
    uint16_t sourceFlags;
    if (apObj && apObj->GetInstanceData())
    {
        sourceFlags = apObj->GetInstanceData()->instanceFlags;
    }
    else
    {
        sourceFlags = 0;
    }
    arData->instanceFlags = BGSMod_Property_Mod_StepValue_int(arMod, arData->instanceFlags, sourceFlags, acRank);
}
}   // namespace ns_WeaponProperties_ModusAmmoCapacity

// @f4 0x14034faa0  shared/tesforms/objects/tesobjectweapbridge.cxx:546
namespace ns_WeaponProperties_GetusAmmoCapacity {
class TBO_InstanceData
{
public:
    char m_pad[0x130];
    unsigned short usAmmoCapacity;  // +0x130
};

// src: reasoned name. Getter of the "iammocapacity" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoCapacityProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->usAmmoCapacity);
    return true;
}
}   // namespace ns_WeaponProperties_GetusAmmoCapacity

// @f4 0x14034fac0  shared/tesforms/objects/tesobjectweapbridge.cxx:547
namespace ns_WeaponProperties_ModfCriticalDamageMult {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float fCriticalDamageMult;  // +0x104
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcriticaldamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponCriticalDamageMultProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fCriticalDamageMult;
    else
        basedata = 0.0f;
    arData->fCriticalDamageMult = BGSMod_Property_Mod_StepValue_float(arMod, arData->fCriticalDamageMult, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfCriticalDamageMult

// @f4 0x14034fb50  shared/tesforms/objects/tesobjectweapbridge.cxx:547
namespace ns_WeaponProperties_GetfCriticalDamageMult {
class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float fCriticalDamageMult;  // +0x104
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticaldamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalDamageMultProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fCriticalDamageMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetfCriticalDamageMult

// @f4 0x14034fb70  shared/tesforms/objects/tesobjectweapbridge.cxx:548
namespace ns_WeaponProperties_ModeType {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char eType;  // +0x137
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
    } value;
    float value2;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ewtype" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponTypeProperty(TBO_InstanceData* arData, const BGSModPropertyMod* arMod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->eType = (signed char)arMod->value.i;
}
}   // namespace ns_WeaponProperties_ModeType

// @f4 0x14034fb90  shared/tesforms/objects/tesobjectweapbridge.cxx:548
namespace ns_WeaponProperties_GeteType {
class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char eType;  // +0x137
};

// src: reasoned name. Getter of the "ewtype" weapon instance property (the string sits next to it in the property table).
bool GetWeaponTypeProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->eType);
    return true;
}
}   // namespace ns_WeaponProperties_GeteType

// @f4 0x14034fbb0  shared/tesforms/objects/tesobjectweapbridge.cxx:549
namespace ns_WeaponProperties_ModPlayerOnly {
class TESBoundObject;
namespace BGSMod {
namespace Property {
class Mod;
}
}

class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 0 = player only
};

// Applies one property mod to a bool value.
bool BGSMod_Property_Mod_StepValue_bool(const BGSMod::Property::Mod* mod, bool value, bool baseValue);

// src: reasoned name. Setter of the "bplayeronly" weapon instance property (the string sits next to it
// in the property table): applies the mod to the player-only flag.
void SetWeaponPlayerOnlyProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (arData->uiFlags & 1) != 0, false))
        arData->uiFlags |= 1;
    else
        arData->uiFlags &= ~1u;
}
}   // namespace ns_WeaponProperties_ModPlayerOnly

// @f4 0x14034fc00  shared/tesforms/objects/tesobjectweapbridge.cxx:549
namespace ns_WeaponProperties_GetPlayerOnly {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 0 = player only
};

// src: reasoned name. Getter of the "bplayeronly" weapon instance property (the string sits next to it in the property table).
bool GetWeaponPlayerOnlyProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((bool)(arData->uiFlags & 1));
    return true;
}
}   // namespace ns_WeaponProperties_GetPlayerOnly

// @f4 0x14034fc20  shared/tesforms/objects/tesobjectweapbridge.cxx:550
namespace ns_WeaponProperties_ModNPCUseAmmo {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNPCUseAmmo(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 1;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModNPCUseAmmo

// @f4 0x14034fc70  shared/tesforms/objects/tesobjectweapbridge.cxx:550
struct WeaponProperties_GetNPCUseAmmo_Result
{
    uint32_t eOP;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports bit 1 of the flags at 0x110 as a kind-1 result.
struct WeaponProperties_GetNPCUseAmmo_Object
{
    bool WeaponProperties_GetNPCUseAmmo(WeaponProperties_GetNPCUseAmmo_Result* arDest) const;

    uint8_t  unk000[0x110];
    uint32_t uiFlags; // 0x110
};

bool WeaponProperties_GetNPCUseAmmo_Object::WeaponProperties_GetNPCUseAmmo(WeaponProperties_GetNPCUseAmmo_Result* arDest) const
{
    uint32_t f = uiFlags;
    arDest->eOP = 1;
    arDest->value = (f >> 1) & 1;
    return true;
}

// @f4 0x14034fc90  shared/tesforms/objects/tesobjectweapbridge.cxx:551
namespace ns_WeaponProperties_ModJam {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModJam(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 2;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModJam

// @f4 0x14034fd00  shared/tesforms/objects/tesobjectweapbridge.cxx:552
namespace ns_WeaponProperties_ModCharge {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCharge(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 3;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModCharge

// @f4 0x14034fd50  shared/tesforms/objects/tesobjectweapbridge.cxx:552
namespace ns_WeaponProperties_GetCharge {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 3 = charging reload
};

// src: reasoned name. Getter of the "bchargingreload" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingReloadProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 8) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetCharge

// @f4 0x14034fd70  shared/tesforms/objects/tesobjectweapbridge.cxx:553
namespace ns_WeaponProperties_ModChargeAttack {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModChargeAttack(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 9;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModChargeAttack

// @f4 0x14034fdc0  shared/tesforms/objects/tesobjectweapbridge.cxx:553
namespace ns_WeaponProperties_GetChargeAttack {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 9 = charging-attack
};

// src: reasoned name. Getter of the "bChargingAttack" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingAttackProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x200) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetChargeAttack

// @f4 0x14034fde0  shared/tesforms/objects/tesobjectweapbridge.cxx:554
namespace ns_WeaponProperties_ModCrime {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCrime(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 4;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModCrime

// @f4 0x14034fe30  shared/tesforms/objects/tesobjectweapbridge.cxx:554
namespace ns_WeaponProperties_GetCrime {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 4 = minor crime
};

// src: reasoned name. Getter of the "bminorcrime" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinorCrimeProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x10) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetCrime

// @f4 0x14034fe50  shared/tesforms/objects/tesobjectweapbridge.cxx:555
namespace ns_WeaponProperties_ModFixedRange {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModFixedRange(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 5;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModFixedRange

// @f4 0x14034fea0  shared/tesforms/objects/tesobjectweapbridge.cxx:555
namespace ns_WeaponProperties_GetFixedRange {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 5 = fixed range
};

// src: reasoned name. Getter of the "bfixedrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFixedRangeProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x20) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetFixedRange

// @f4 0x14034fec0  shared/tesforms/objects/tesobjectweapbridge.cxx:556
namespace ns_WeaponProperties_ModPreventUse {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModPreventUse(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 6;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModPreventUse

// @f4 0x14034ff30  shared/tesforms/objects/tesobjectweapbridge.cxx:557
namespace ns_WeaponProperties_ModOverrideDamage {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModOverrideDamage(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 7;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModOverrideDamage

// @f4 0x14034ffa0  shared/tesforms/objects/tesobjectweapbridge.cxx:558
namespace ns_WeaponProperties_ModEffectOnDeath {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModEffectOnDeath(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 8;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModEffectOnDeath

// @f4 0x14034fff0  shared/tesforms/objects/tesobjectweapbridge.cxx:558
namespace ns_WeaponProperties_GetEffectOnDeath {
struct InstanceData {
    uint8_t unk00[0x110];
    uint32_t uiFlags;
};

extern "C" uint8_t WeaponProperties_GetEffectOnDeath(InstanceData* arData, uint32_t* arDest)
{
    uint32_t val = arData->uiFlags;
    arDest[0] = 1;
    arDest[2] = (val >> 8) & 1;
    return 1;
}
}   // namespace ns_WeaponProperties_GetEffectOnDeath

// @f4 0x140350010  shared/tesforms/objects/tesobjectweapbridge.cxx:559
namespace ns_WeaponProperties_ModAlternateRumble {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAlternateRumble(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 10;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModAlternateRumble

// @f4 0x140350060  shared/tesforms/objects/tesobjectweapbridge.cxx:559
namespace ns_WeaponProperties_GetAlternateRumble {
// A game object whose state word at offset 0x110 encodes a boolean flag in bit 10.
struct InstanceData {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t uiRefCount;
    uint32_t unk00c;
    uint32_t unk010;
    uint32_t unk014;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t unk028;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t unk060;
    uint32_t unk064;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t unk070;
    uint32_t unk074;
    uint32_t unk078;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t unk088;
    uint32_t unk08c;
    uint32_t unk090;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t unk0a0;
    uint32_t unk0a4;
    uint32_t unk0a8;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t fAttackSeconds;
    uint32_t fReloadSpeed;
    uint32_t fSpeed;
    uint32_t fReach;
    uint32_t fMinRange;
    uint32_t fMaxRange;
    uint32_t fAttackDelaySec;
    uint32_t fDamageToWeaponMult;
    uint32_t fOutOfRangeDamageMult;
    uint32_t fSecondaryDamage;
    uint32_t fCriticalChargeBonus;
    uint32_t fWeight;
    uint32_t fSoundLevelMult;
    uint32_t fAttackActionPointCost;
    uint32_t fFullPowerSeconds;
    uint32_t fMinPowerPerShot;
    uint32_t fColorRemappingIndex;
    uint32_t fCriticalDamageMult;
    uint32_t eStaggerValue;
    uint32_t uiValue;
    uint32_t uiFlags; // bit 10 is the flag extracted below
};

// Output block written by the target.
struct Value {
    int eOP;
    int unk04;
    int uValue_f;
};

bool WeaponProperties_GetAlternateRumble(InstanceData* arData, Value* arDest) {
    uint32_t state = arData->uiFlags;
    arDest->eOP = BGSMod::Filter::OP_INT;
    arDest->uValue_f = (int)((state >> 10) & 1u);
    return true;
}
}   // namespace ns_WeaponProperties_GetAlternateRumble

// @f4 0x140350080  shared/tesforms/objects/tesobjectweapbridge.cxx:560
namespace ns_WeaponProperties_ModHoldInputToPower {
struct BGSMod_Property_Mod;
struct InstanceData;

bool BGSMod_Property_Mod_StepValue_bool(const BGSMod_Property_Mod* condition, bool currentValue, bool defaultValue, const void* context);

struct InstanceData
{
    uint32_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x110;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }

    void WeaponProperties_ModHoldInputToPower(const BGSMod_Property_Mod* condition, bool defaultValue, const void* context);
};

void InstanceData::WeaponProperties_ModHoldInputToPower(const BGSMod_Property_Mod* arMod, bool defaultValue, const void* acRank)
{
    const uint32_t conditionPassed = 1u << 11;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (StateFlags() >> 11) & 1, false, acRank))
        StateFlags() |= conditionPassed;
    else
        StateFlags() &= ~conditionPassed;
}
}   // namespace ns_WeaponProperties_ModHoldInputToPower

// @f4 0x1403500d0  shared/tesforms/objects/tesobjectweapbridge.cxx:560
namespace ns_WeaponProperties_GetHoldInputToPower {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 11 = hold-input-to-power
};

// src: reasoned name. Getter of the "bHoldInputToPower" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHoldInputToPowerProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x800) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetHoldInputToPower

// @f4 0x1403500f0  shared/tesforms/objects/tesobjectweapbridge.cxx:561
namespace ns_WeaponProperties_ModRepeatableSingleFire {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModRepeatableSingleFire(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 16;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModRepeatableSingleFire

// @f4 0x140350140  shared/tesforms/objects/tesobjectweapbridge.cxx:561
namespace ns_WeaponProperties_GetRepeatableSingleFire {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 16 = repeatable-single-fire
};

// src: reasoned name. Getter of the "bRepeatableSingleFire" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRepeatableSingleFireProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((bool)((arData->uiFlags >> 16) & 1));
    return true;
}
}   // namespace ns_WeaponProperties_GetRepeatableSingleFire

// @f4 0x140350160  shared/tesforms/objects/tesobjectweapbridge.cxx:562
namespace ns_WeaponProperties_ModNonHostile {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonHostile(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 12;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModNonHostile

// @f4 0x1403501b0  shared/tesforms/objects/tesobjectweapbridge.cxx:562
namespace ns_WeaponProperties_GetNonHostile {
// src: reasoned — exports object flag 12 into a tagged output value.
bool ExportObjectFlag12(const void *arData, uint32_t *arDest) {
  uint32_t flags = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(arData) + 0x110);
  arDest[0] = 1;
  arDest[2] = (flags >> 12) & 1;
  return true;
}
}   // namespace ns_WeaponProperties_GetNonHostile

// @f4 0x1403501d0  shared/tesforms/objects/tesobjectweapbridge.cxx:563
namespace ns_WeaponProperties_ModBound {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBound(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 13;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModBound

// @f4 0x140350240  shared/tesforms/objects/tesobjectweapbridge.cxx:564
namespace ns_WeaponProperties_ModIgnoreResist {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModIgnoreResist(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 14;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModIgnoreResist

// @f4 0x140350290  shared/tesforms/objects/tesobjectweapbridge.cxx:564
namespace ns_WeaponProperties_GetIgnoreResist {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 14 = ignore resistance
};

// src: reasoned name. Getter of the "bignoreresist" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIgnoreResistProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x4000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetIgnoreResist

// @f4 0x1403502b0  shared/tesforms/objects/tesobjectweapbridge.cxx:565
namespace ns_WeaponProperties_ModAutomatic {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAutomatic(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 15;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModAutomatic

// @f4 0x140350300  shared/tesforms/objects/tesobjectweapbridge.cxx:565
namespace ns_WeaponProperties_GetAutomatic {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 15 = automatic
};

// src: reasoned name. Getter of the "bautomatic" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAutomaticProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x8000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetAutomatic

// @f4 0x140350320  shared/tesforms/objects/tesobjectweapbridge.cxx:566
namespace ns_WeaponProperties_ModCantDrop {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCantDrop(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 17;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModCantDrop

// @f4 0x140350370  shared/tesforms/objects/tesobjectweapbridge.cxx:566
namespace ns_WeaponProperties_GetCantDrop {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 17 = can't drop
};

// src: reasoned name. Getter of the "bcantdrop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCantDropProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x20000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetCantDrop

// @f4 0x140350390  shared/tesforms/objects/tesobjectweapbridge.cxx:567
namespace ns_WeaponProperties_ModHidePackpack {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHidePackpack(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 18;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModHidePackpack

// @f4 0x140350400  shared/tesforms/objects/tesobjectweapbridge.cxx:568
namespace ns_WeaponProperties_ModNonPlayable {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonPlayable(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 20;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModNonPlayable

// @f4 0x140350450  shared/tesforms/objects/tesobjectweapbridge.cxx:568
namespace ns_WeaponProperties_GetNonPlayable {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 20 = non-playable
};

// src: reasoned name. Getter of the "bnonplayable" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNonPlayableProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x100000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetNonPlayable

// @f4 0x140350470  shared/tesforms/objects/tesobjectweapbridge.cxx:569
namespace ns_WeaponProperties_ModusAttackDamage {
struct InstanceData {
    uint8_t unk000[0x132];
    uint16_t usAttackDamage;
};

struct TESBoundObject {
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual InstanceData* GetBaseInstanceData();
};

uint16_t BGSMod_Property_Mod_StepValue_int(void* target, uint16_t first, uint32_t second, uint8_t flag);

void WeaponProperties_ModusAttackDamage(InstanceData* arData, void* arMod, TESBoundObject* apObj, uint8_t acRank)
{
    int ibasedata;
    if (apObj && apObj->GetBaseInstanceData())
        ibasedata = apObj->GetBaseInstanceData()->usAttackDamage;
    else
        ibasedata = 0;

    arData->usAttackDamage = BGSMod_Property_Mod_StepValue_int(arMod, arData->usAttackDamage, ibasedata, acRank);
}
}   // namespace ns_WeaponProperties_ModusAttackDamage

// @f4 0x140350500  shared/tesforms/objects/tesobjectweapbridge.cxx:569
namespace ns_WeaponProperties_GetusAttackDamage {
class TBO_InstanceData
{
public:
    char m_pad[0x132];
    unsigned short usAttackDamage;  // +0x132
};

// src: reasoned name. Getter of the "iattackdamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDamageProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->usAttackDamage);
    return true;
}
}   // namespace ns_WeaponProperties_GetusAttackDamage

// @f4 0x140350520  shared/tesforms/objects/tesobjectweapbridge.cxx:570
namespace ns_WeaponProperties_ModuiValue {
class TESBoundObject;
extern "C" uint32_t BGSMod_Property_Mod_StepValue_int(void* a, uint32_t b, uint32_t c, uint8_t d);

struct InstanceData {
    uint8_t unk00[0x10c];
    uint32_t uiValue;
};

extern "C" void WeaponProperties_ModuiValue(InstanceData* arData, void* arMod, void* apObj, uint8_t acRank)
{
    uint32_t r8d;
    if (apObj != nullptr) {
        void* rax = (void *)((::TESBoundObject *)apObj)->GetBaseInstanceData();
        if (rax != nullptr) {
            void* rax2 = (void *)((::TESBoundObject *)apObj)->GetBaseInstanceData();
            r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10c);
        } else {
            r8d = 0;
        }
    } else {
        r8d = 0;
    }
    uint32_t edx = arData->uiValue;
    int ival = BGSMod_Property_Mod_StepValue_int(arMod, edx, r8d, acRank);
    arData->uiValue = ival;
}
}   // namespace ns_WeaponProperties_ModuiValue

// @f4 0x1403505b0  shared/tesforms/objects/tesobjectweapbridge.cxx:570
namespace ns_WeaponProperties_GetuiValue {
class TBO_InstanceData
{
public:
    char m_pad[0x10c];
    int uiValue;  // +0x10c
};

// src: reasoned name. Getter of the "ivalue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponValueProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->uiValue);
    return true;
}
}   // namespace ns_WeaponProperties_GetuiValue

// @f4 0x1403505d0  shared/tesforms/objects/tesobjectweapbridge.cxx:571
namespace ns_WeaponProperties_ModfWeight {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float fWeight;  // +0xec
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fweight" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponWeightProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fWeight;
    else
        basedata = 0.0f;
    arData->fWeight = BGSMod_Property_Mod_StepValue_float(arMod, arData->fWeight, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfWeight

// @f4 0x140350660  shared/tesforms/objects/tesobjectweapbridge.cxx:571
namespace ns_WeaponProperties_GetfWeight {
class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float fWeight;  // +0xec
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fweight" weapon instance property (the string sits next to it in the property table).
bool GetWeaponWeightProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fWeight);
    return true;
}
}   // namespace ns_WeaponProperties_GetfWeight

// @f4 0x140350680  shared/tesforms/objects/tesobjectweapbridge.cxx:572
namespace ns_WeaponProperties_GetpAimModel {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    TESForm* pAimModel;  // +0x88
};

// src: reasoned name. Getter of the "paAimModel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAimModelProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pAimModel ? arData->pAimModel->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAimModel

// @f4 0x1403506b0  shared/tesforms/objects/tesobjectweapbridge.cxx:573
namespace ns_WeaponProperties_ModAMfAimModelMinConeDegrees {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMinConeDegreesProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.minConeDegrees = BGSMod_Property_Mod_StepValue_float(arMod, amdata.minConeDegrees, amorigdata.minConeDegrees, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelMinConeDegrees

// @f4 0x140350770  shared/tesforms/objects/tesobjectweapbridge.cxx:573
namespace ns_WeaponProperties_GetAMfAimModelMinConeDegrees {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMinConeDegreesProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.minConeDegrees);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelMinConeDegrees

// @f4 0x1403507d0  shared/tesforms/objects/tesobjectweapbridge.cxx:574
namespace ns_WeaponProperties_ModAMfAimModelMaxConeDegrees {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMaxConeDegreesProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.maxConeDegrees = BGSMod_Property_Mod_StepValue_float(arMod, amdata.maxConeDegrees, amorigdata.maxConeDegrees, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelMaxConeDegrees

// @f4 0x140350890  shared/tesforms/objects/tesobjectweapbridge.cxx:574
namespace ns_WeaponProperties_GetAMfAimModelMaxConeDegrees {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMaxConeDegreesProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.maxConeDegrees);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelMaxConeDegrees

// @f4 0x1403508f0  shared/tesforms/objects/tesobjectweapbridge.cxx:575
namespace ns_WeaponProperties_ModAMfAimModelConeIncreasePerShot {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class BGSMod_Property_Mod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod_Property_Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIncreasePerShotProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.coneIncreasePerShot = BGSMod_Property_Mod_StepValue_float(arMod, amdata.coneIncreasePerShot, amorigdata.coneIncreasePerShot, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeIncreasePerShot

// @f4 0x1403509b0  shared/tesforms/objects/tesobjectweapbridge.cxx:575
namespace ns_WeaponProperties_GetAMfAimModelConeIncreasePerShot {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeIncreasePerShotProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.coneIncreasePerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeIncreasePerShot

// @f4 0x140350a10  shared/tesforms/objects/tesobjectweapbridge.cxx:576
namespace ns_WeaponProperties_ModAMfAimModelConeDecreasePerSec {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreasePerSecProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.coneDecreasePerSec = BGSMod_Property_Mod_StepValue_float(arMod, amdata.coneDecreasePerSec, amorigdata.coneDecreasePerSec, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeDecreasePerSec

// @f4 0x140350ad0  shared/tesforms/objects/tesobjectweapbridge.cxx:576
namespace ns_WeaponProperties_GetAMfAimModelConeDecreasePerSec {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreasePerSecProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.coneDecreasePerSec);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeDecreasePerSec

// @f4 0x140350b30  shared/tesforms/objects/tesobjectweapbridge.cxx:577
namespace ns_WeaponProperties_ModAMuAimModelConeDecreaseDelayMs {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int BGSMod_Property_Mod_StepValue_int(const BGSMod::Property::Mod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreaseDelayMsProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.coneDecreaseDelayMs = BGSMod_Property_Mod_StepValue_int(arMod, amdata.coneDecreaseDelayMs, amorigdata.coneDecreaseDelayMs, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMuAimModelConeDecreaseDelayMs

// @f4 0x140350bf0  shared/tesforms/objects/tesobjectweapbridge.cxx:577
namespace ns_WeaponProperties_GetAMuAimModelConeDecreaseDelayMs {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// src: reasoned name. Getter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreaseDelayMsProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetInt(amdata.coneDecreaseDelayMs);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMuAimModelConeDecreaseDelayMs

// @f4 0x140350c50  shared/tesforms/objects/tesobjectweapbridge.cxx:578
namespace ns_WeaponProperties_ModAMfAimModelConeSneakMultiplier {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeSneakMultiplierProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.coneSneakMultiplier = BGSMod_Property_Mod_StepValue_float(arMod, amdata.coneSneakMultiplier, amorigdata.coneSneakMultiplier, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeSneakMultiplier

// @f4 0x140350d10  shared/tesforms/objects/tesobjectweapbridge.cxx:578
namespace ns_WeaponProperties_GetAMfAimModelConeSneakMultiplier {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeSneakMultiplierProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.coneSneakMultiplier);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeSneakMultiplier

// @f4 0x140350d70  shared/tesforms/objects/tesobjectweapbridge.cxx:579
namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSpringForce {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSpringForce" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSpringForceProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilDiminishSpringForce = BGSMod_Property_Mod_StepValue_float(arMod, amdata.recoilDiminishSpringForce, amorigdata.recoilDiminishSpringForce, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSpringForce

// @f4 0x140350e30  shared/tesforms/objects/tesobjectweapbridge.cxx:579
namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce {
// Accumulated values; only the one read back here is named.
struct Data
{
    uint8_t leadingValues[0x18];
    float fAimModelRecoilDiminishSpringForce;  // 0x18
    uint8_t trailingValues[0x24];
};

// The part of the attached record that is merged into the set.
struct BGSAimModel
{
    uint8_t headerData[0x20];
    Data AimModelData;  // 0x20
};

struct InstanceData
{
    uint8_t headerData[0x88];
    BGSAimModel* pAimModel;  // 0x88
};

// Answer written back to the caller.
struct Value
{
    uint32_t eOP;
    uint32_t reserved;
    float uValue_f;  // 0x08
};

void BGSAimModel_Data_ctor(Data* values);
void BGSAimModel_Data_operator_assign(Data* values, const Data* source);

// Builds the value set from the owner's record (if any) and reports its result.
bool WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce(InstanceData* arData, Value* arDest)
{
    Data amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->AimModelData);
    arDest->eOP = BGSMod::Filter::OP_FLOAT;
    arDest->uValue_f = amdata.fAimModelRecoilDiminishSpringForce;
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce

// @f4 0x140350e90  shared/tesforms/objects/tesobjectweapbridge.cxx:580
namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSightsMult {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSightsMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSightsMultProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilDiminishSightsMult = BGSMod_Property_Mod_StepValue_float(arMod, amdata.recoilDiminishSightsMult, amorigdata.recoilDiminishSightsMult, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSightsMult

// @f4 0x140350f50  shared/tesforms/objects/tesobjectweapbridge.cxx:580
namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult {
struct BGSAimModel_Data
{
    uint8_t unk00[0x1c];
    float fAimModelRecoilDiminishSightsMult;
    uint8_t unk20[0x20];
};

struct Node
{
    uint8_t unk00[0x20];
    uint8_t bounds[1];
};

struct TESObjectWEAP_InstanceData
{
    uint8_t unk00[0x88];
    Node* pAimModel;

    bool WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult(Vector3* result);
};

BGSAimModel_Data* BGSAimModel_Data_ctor(BGSAimModel_Data* transform);
void BGSAimModel_Data_operator_assign(BGSAimModel_Data* transform, void* bounds);

// Writes the node transform's height into the result's third component (x is cleared) and reports success.
bool TESObjectWEAP_InstanceData::WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult(Vector3* arDest)
{
    BGSAimModel_Data amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (pAimModel)
    {
        BGSAimModel_Data_operator_assign(&amdata, pAimModel->bounds);
    }
    arDest->x = 0.0f;
    arDest->z = amdata.fAimModelRecoilDiminishSightsMult;
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult

// @f4 0x140350fb0  shared/tesforms/objects/tesobjectweapbridge.cxx:581
namespace ns_WeaponProperties_ModAMfAimModelRecoilMaxDegPerShot {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilMaxDegPerShotProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilMaxDegPerShot = BGSMod_Property_Mod_StepValue_float(arMod, amdata.recoilMaxDegPerShot, amorigdata.recoilMaxDegPerShot, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilMaxDegPerShot

// @f4 0x140351070  shared/tesforms/objects/tesobjectweapbridge.cxx:581
namespace ns_WeaponProperties_GetAMfAimModelRecoilMaxDegPerShot {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMaxDegPerShotProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.recoilMaxDegPerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilMaxDegPerShot

// @f4 0x1403510d0  shared/tesforms/objects/tesobjectweapbridge.cxx:582
namespace ns_WeaponProperties_ModAMfAimModelRecoilMinDegPerShot {
struct BGSAimModel_Data
{
    float fAimModelMinConeDegrees;
    float fAimModelMaxConeDegrees;
    float fAimModelConeIncreasePerShot;
    float fAimModelConeDecreasePerSec;
    uint32_t uAimModelConeDecreaseDelayMs;
    float fAimModelConeSneakMultiplier;
    float fAimModelRecoilDiminishSpringForce;
    float fAimModelRecoilDiminishSightsMult;
    float fAimModelRecoilMaxDegPerShot;
    float fAimModelRecoilMinDegPerShot;
    float fAimModelRecoilHipMult;
    uint32_t uAimModelRecoilShotsForRunaway;
    float fAimModelRecoilArcDeg;
    float fAimModelRecoilArcRotateDeg;
    float fAimModelConeIronSightsMultiplier;
    float fAimModelBaseStability;
};

struct AimModel
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t formTail;
    BGSAimModel_Data data;
};

struct Weapon;
struct TESObjectWEAP_InstanceData;
struct BGSMod_Property_Mod;

BGSAimModel_Data* BGSAimModel_Data_ctor(BGSAimModel_Data* settings);
BGSAimModel_Data* BGSAimModel_Data_operator_assign(BGSAimModel_Data* settings, const BGSAimModel_Data* source);
AimModel* WeaponProperties_GetOrCreateAimModel(TESObjectWEAP_InstanceData* weapon);
float BGSMod_Property_Mod_StepValue_float(const BGSMod_Property_Mod* modifier, float current, float base, uint8_t rank);

void WeaponProperties_ModAMfAimModelRecoilMinDegPerShot(TESObjectWEAP_InstanceData* arData, const BGSMod_Property_Mod* arMod,
                   const Weapon* apObj, uint8_t acRank)
{
    BGSAimModel_Data amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj)
    {
        const size_t aimModelOffset = 0x220;
        const unsigned char* storage = reinterpret_cast<const unsigned char*>(apObj);
        AimModel* baseModel = *reinterpret_cast<AimModel* const*>(storage + aimModelOffset);
        if (baseModel)
            BGSAimModel_Data_operator_assign(&amorigdata, &baseModel->data);
    }

    AimModel* model = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModel_Data amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &model->data);
    amdata.fAimModelRecoilMinDegPerShot = BGSMod_Property_Mod_StepValue_float(arMod, amdata.fAimModelRecoilMinDegPerShot,
                                                    amorigdata.fAimModelRecoilMinDegPerShot, acRank);
    BGSAimModel_Data_operator_assign(&model->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilMinDegPerShot

// @f4 0x140351190  shared/tesforms/objects/tesobjectweapbridge.cxx:582
namespace ns_WeaponProperties_GetAMfAimModelRecoilMinDegPerShot {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMinDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMinDegPerShotProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.recoilMinDegPerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilMinDegPerShot

// @f4 0x1403511f0  shared/tesforms/objects/tesobjectweapbridge.cxx:583
namespace ns_WeaponProperties_ModAMfAimModelRecoilHipMult {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilHipMultProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilHipMult = BGSMod_Property_Mod_StepValue_float(arMod, amdata.recoilHipMult, amorigdata.recoilHipMult, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilHipMult

// @f4 0x1403512b0  shared/tesforms/objects/tesobjectweapbridge.cxx:583
namespace ns_WeaponProperties_GetAMfAimModelRecoilHipMult {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilHipMultProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.recoilHipMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilHipMult

// @f4 0x140351310  shared/tesforms/objects/tesobjectweapbridge.cxx:584
namespace ns_WeaponProperties_ModAMuAimModelRecoilShotsForRunaway {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int BGSMod_Property_Mod_StepValue_int(const BGSMod::Property::Mod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilShotsForRunawayProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilShotsForRunaway = BGSMod_Property_Mod_StepValue_int(arMod, amdata.recoilShotsForRunaway, amorigdata.recoilShotsForRunaway, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMuAimModelRecoilShotsForRunaway

// @f4 0x1403513d0  shared/tesforms/objects/tesobjectweapbridge.cxx:584
namespace ns_WeaponProperties_GetAMuAimModelRecoilShotsForRunaway {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// src: reasoned name. Getter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilShotsForRunawayProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetInt(amdata.recoilShotsForRunaway);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMuAimModelRecoilShotsForRunaway

// @f4 0x140351430  shared/tesforms/objects/tesobjectweapbridge.cxx:585
namespace ns_WeaponProperties_ModAMfAimModelRecoilArcDeg {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcDegProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilArcDeg = BGSMod_Property_Mod_StepValue_float(arMod, amdata.recoilArcDeg, amorigdata.recoilArcDeg, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilArcDeg

// @f4 0x1403514f0  shared/tesforms/objects/tesobjectweapbridge.cxx:585
namespace ns_WeaponProperties_GetAMfAimModelRecoilArcDeg {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcDegProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.recoilArcDeg);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilArcDeg

// @f4 0x140351550  shared/tesforms/objects/tesobjectweapbridge.cxx:586
namespace ns_WeaponProperties_ModAMfAimModelRecoilArcRotateDeg {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcRotateDegProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.recoilArcRotateDeg = BGSMod_Property_Mod_StepValue_float(arMod, amdata.recoilArcRotateDeg, amorigdata.recoilArcRotateDeg, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilArcRotateDeg

// @f4 0x140351610  shared/tesforms/objects/tesobjectweapbridge.cxx:586
namespace ns_WeaponProperties_GetAMfAimModelRecoilArcRotateDeg {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcRotateDegProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.recoilArcRotateDeg);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilArcRotateDeg

// @f4 0x140351670  shared/tesforms/objects/tesobjectweapbridge.cxx:587
namespace ns_WeaponProperties_ModAMfAimModelConeIronSightsMultiplier {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIronSightsMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIronSightsMultiplierProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    BGSAimModelData amorigdata;
    BGSAimModel_Data_ctor(&amorigdata);
    if (apObj && apObj->aimModel)
        BGSAimModel_Data_operator_assign(&amorigdata, &apObj->aimModel->data);
    BGSAimModel* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    BGSAimModel_Data_operator_assign(&amdata, &pam->data);
    amdata.coneIronSightsMultiplier = BGSMod_Property_Mod_StepValue_float(arMod, amdata.coneIronSightsMultiplier, amorigdata.coneIronSightsMultiplier, acRank);
    BGSAimModel_Data_operator_assign(&pam->data, &amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeIronSightsMultiplier

// @f4 0x140351730  shared/tesforms/objects/tesobjectweapbridge.cxx:587
namespace ns_WeaponProperties_GetAMfAimModelConeIronSightsMultiplier {
struct BGSAimModel_Data
{
    float fAimModelMinConeDegrees;
    float fAimModelMaxConeDegrees;
    float fAimModelConeIncreasePerShot;
    float fAimModelConeDecreasePerSec;
    uint32_t uAimModelConeDecreaseDelayMs;
    float fAimModelConeSneakMultiplier;
    float fAimModelRecoilDiminishSpringForce;
    float fAimModelRecoilDiminishSightsMult;
    float fAimModelRecoilMaxDegPerShot;
    float fAimModelRecoilMinDegPerShot;
    float fAimModelRecoilHipMult;
    uint32_t uAimModelRecoilShotsForRunaway;
    float fAimModelRecoilArcDeg;
    float fAimModelRecoilArcRotateDeg;
    float fAimModelConeIronSightsMultiplier;
    float fAimModelBaseStability;
};

// Field names and offsets follow CommonLibF4's BGSAimModel and TESObjectWEAP::InstanceData.
struct AimModel
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
    uint32_t formTail;
    BGSAimModel_Data data;
};

struct SoundDescriptor;
struct BlockBashData;
struct ImpactDataSet;
struct LeveledItem;
struct Ammo;
struct EquipSlot;
struct Spell;
struct KeywordForm;

struct InstanceData
{
    void* vtable;
    uint32_t uiRefCount;
    uint32_t instanceFlags;
    SoundDescriptor* pAttackSound;
    SoundDescriptor* pAttackSound2D;
    SoundDescriptor* pAttackLoop;
    SoundDescriptor* pAttackFailSound;
    SoundDescriptor* pIdleSound;
    SoundDescriptor* pEquipSound;
    SoundDescriptor* pUnEquipSound;
    SoundDescriptor* pFastEquipSound;
    BlockBashData* pBlockBashData;
    ImpactDataSet* pImpactDataSet;
    LeveledItem* pNPCAddAmmoList;
    Ammo* pAmmo;
    EquipSlot* pEquipSlot;
    Spell* pEffect;
    KeywordForm* pKeywords;
    AimModel* pAimModel;
};

struct Value
{
    uint32_t eOP;
    uint32_t flags;
    float uValue_f;
};

BGSAimModel_Data* BGSAimModel_Data_ctor(BGSAimModel_Data* settings);
BGSAimModel_Data* BGSAimModel_Data_operator_assign(BGSAimModel_Data* settings, const BGSAimModel_Data* overrides);

bool WeaponProperties_GetAMfAimModelConeIronSightsMultiplier(const InstanceData* arData, Value* arDest)
{
    BGSAimModel_Data amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);

    arDest->eOP = BGSMod::Filter::OP_FLOAT;
    arDest->uValue_f = amdata.fAimModelConeIronSightsMultiplier;
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeIronSightsMultiplier

// @f4 0x140351790  shared/tesforms/objects/tesobjectweapbridge.cxx:588
namespace ns_WeaponProperties_ModAMfAimModelBaseStability {
extern "C" void BGSAimModel_Data_ctor(void* self);
extern "C" void BGSAimModel_Data_operator_assign(void* dst, void* src);
extern "C" void* WeaponProperties_GetOrCreateAimModel(void* self);
extern "C" float BGSMod_Property_Mod_StepValue_float(void* self, float a, float b, uint8_t c);

struct Cls {
    uint8_t unk00[0x220];
    void* unk220;
};

extern "C" void WeaponProperties_ModAMfAimModelBaseStability(Cls* arData, void* arMod, Cls* apObj, uint8_t acRank)
{
    uint8_t amorigdata[0x40];
    uint8_t amdata[0x40];
    BGSAimModel_Data_ctor(amorigdata);
    if (apObj != nullptr) {
        void* p = apObj->unk220;
        if (p != nullptr) {
            BGSAimModel_Data_operator_assign(amorigdata, reinterpret_cast<uint8_t*>(p) + 0x20);
        }
    }
    void* pam = WeaponProperties_GetOrCreateAimModel(arData);
    BGSAimModel_Data_ctor(amdata);
    BGSAimModel_Data_operator_assign(amdata, reinterpret_cast<uint8_t*>(pam) + 0x20);
    float f1 = *reinterpret_cast<float*>(amorigdata + 0x3c);
    float f2 = *reinterpret_cast<float*>(amdata + 0x3c);
    float r = BGSMod_Property_Mod_StepValue_float(arMod, f2, f1, acRank);
    *reinterpret_cast<float*>(amdata + 0x3c) = r;
    BGSAimModel_Data_operator_assign(reinterpret_cast<uint8_t*>(pam) + 0x20, amdata);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelBaseStability

// @f4 0x140351850  shared/tesforms/objects/tesobjectweapbridge.cxx:588
namespace ns_WeaponProperties_GetAMfAimModelBaseStability {
// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* pAimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelBaseStability" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelBaseStabilityProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    BGSAimModelData amdata;
    BGSAimModel_Data_ctor(&amdata);
    if (arData->pAimModel)
        BGSAimModel_Data_operator_assign(&amdata, &arData->pAimModel->data);
    arDest->SetFloat(amdata.baseStability);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelBaseStability

// @f4 0x1403518b0  shared/tesforms/objects/tesobjectweapbridge.cxx:589
namespace ns_WeaponProperties_GetpZoomData {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    TESForm* pZoomData;  // +0x90
};

// src: reasoned name. Getter of the "pzZoomData" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pZoomData ? arData->pZoomData->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpZoomData

// @f4 0x1403518e0  shared/tesforms/objects/tesobjectweapbridge.cxx:590
namespace ns_WeaponProperties_ModZDfFOVMult {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class Data
{
public:
    Data() throw();
    ~Data() throw() { BGSZoomData_Data_dtor(this); }

    float fFOVMult;              // +0x00
    unsigned int uiOverlay;       // +0x04
    unsigned int uiISModFormID;  // +0x08
    float CameraOffset_x;        // +0x0c
    float CameraOffset_y;        // +0x10
    float CameraOffset_z;        // +0x14
};

// Copies one zoom data record into another.
Data* BGSZoomData_Data_operator_assign(Data* zoomData, const Data* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    Data ZoomData;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSMod_Property_Mod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod_Property_Mod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataFOVMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom FOV multiplier, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataFOVMultProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESObjectWEAP* apObj, unsigned char acRank)
{
    Data zoomorigdata;
    if (apObj && apObj->zoomData)
        BGSZoomData_Data_operator_assign(&zoomorigdata, &apObj->zoomData->ZoomData);
    BGSZoomData* pzd = WeaponProperties_GetOrCreateZoomData(arData);
    pzd->ZoomData.fFOVMult = BGSMod_Property_Mod_StepValue_float(arMod, pzd->ZoomData.fFOVMult, zoomorigdata.fFOVMult, acRank);
}
}   // namespace ns_WeaponProperties_ModZDfFOVMult

// @f4 0x140351980  shared/tesforms/objects/tesobjectweapbridge.cxx:590
namespace ns_WeaponProperties_GetZDfFOVMult {
// A temporary scale block (name bound in the shared symbol map).
struct BGSZoomData_Data {
    BGSZoomData_Data();
    float fFOVMult;       // 00
    char pad04[0x1c];
};
// Its destructor.
void BGSZoomData_Data_dtor(BGSZoomData_Data* block);

struct BGSZoomData {
    char pad00[0x20];
    float ZoomData_fFOVMult;  // 20
};

struct Value {
    void SetFloat(float value)
    {
        eOP = 0;
        scale = value;
    }

    uint32_t eOP;  // 00
    char pad04[4];
    float scale;    // 08
};

struct InstanceData {
    char pad00[0x90];
    BGSZoomData* pZoomData;  // 90

    bool WeaponProperties_GetZDfFOVMult(Value* result);
};

// The object's scale: from its scale source, or from a default scale block.
bool InstanceData::WeaponProperties_GetZDfFOVMult(Value* arDest)
{
    BGSZoomData* source = pZoomData;
    if (source != NULL)
    {
        arDest->SetFloat(source->ZoomData_fFOVMult);
        return true;
    }
    BGSZoomData_Data data;
    arDest->SetFloat(data.fFOVMult);
    BGSZoomData_Data_dtor(&data);
    return true;
}
}   // namespace ns_WeaponProperties_GetZDfFOVMult

// @f4 0x1403519e0  shared/tesforms/objects/tesobjectweapbridge.cxx:591
namespace ns_WeaponProperties_ModHasScope {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHasScope(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 21;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModHasScope

// @f4 0x140351a30  shared/tesforms/objects/tesobjectweapbridge.cxx:591
namespace ns_WeaponProperties_GetHasScope {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 21 = has scope
};

// src: reasoned name. Getter of the "bHasScope" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHasScopeProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x200000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetHasScope

// @f4 0x140351a50  shared/tesforms/objects/tesobjectweapbridge.cxx:592
namespace ns_WeaponProperties_ModRDfFireSeconds {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct TESObjectWEAP_RangedData
{
    BGSProjectile* pOverrideProjectile;   // +0x00
    float fFireSeconds;                   // +0x08
    float fFiringRumbleLeftMotorStrength; // +0x0c
    float fFiringRumbleRightMotorStrength;// +0x10
    float fFiringRumbleDuration;          // +0x14
    float fReloadSeconds;                   // +0x18
    float fBoltChargeSeconds;             // +0x1c
    float fSightedTransitionSeconds;      // +0x20
    unsigned int fRumblePeriod;         // +0x24
    unsigned int eRumblePattern;         // +0x28
    unsigned char cNumProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    TESObjectWEAP_RangedData* pRangedData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class BGSMod_Property_Mod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod_Property_Mod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
TESObjectWEAP_RangedData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// src: reasoned name. Setter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's fire time, using the base object's for multiplied mods.
void SetWeaponFireSecondsProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float baseValue = 0.0f;
    if (apObj)
    {
        TESObjectWEAP_RangedData* baseFiring = apObj->GetBaseInstanceData()->pRangedData;
        if (baseFiring)
        {
            TESObjectWEAP_RangedData rangeorigdata = *baseFiring;
            baseValue = rangeorigdata.fFireSeconds;
        }
    }
    TESObjectWEAP_RangedData* rangeorigdata = WeaponProperties_GetOrCreateRangedData(arData);
    rangeorigdata->fFireSeconds = BGSMod_Property_Mod_StepValue_float(arMod, rangeorigdata->fFireSeconds, baseValue, acRank);
}
}   // namespace ns_WeaponProperties_ModRDfFireSeconds

// @f4 0x140351b10  shared/tesforms/objects/tesobjectweapbridge.cxx:592
namespace ns_WeaponProperties_GetRDfFireSeconds {
// Firing settings an instance gets when a mod sets its fire time.
struct TESObjectWEAP_RangedData
{
    char m_pad[0x8];
    float fFireSeconds;  // +0x08
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    TESObjectWEAP_RangedData* pRangedData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponFireSecondsProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->pRangedData ? arData->pRangedData->fFireSeconds : 0.0f);
    return true;
}
}   // namespace ns_WeaponProperties_GetRDfFireSeconds

// @f4 0x140351b50  shared/tesforms/objects/tesobjectweapbridge.cxx:593
namespace ns_WeaponProperties_ModRDfSightedTransitionSeconds {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct TESObjectWEAP_RangedData
{
    BGSProjectile* pOverrideProjectile;   // +0x00
    float fFireSeconds;                   // +0x08
    float fFiringRumbleLeftMotorStrength; // +0x0c
    float fFiringRumbleRightMotorStrength;// +0x10
    float fFiringRumbleDuration;          // +0x14
    float fReloadSeconds;                   // +0x18
    float fBoltChargeSeconds;             // +0x1c
    float fSightedTransitionSeconds;      // +0x20
    unsigned int fRumblePeriod;         // +0x24
    unsigned int eRumblePattern;         // +0x28
    unsigned char cNumProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    TESObjectWEAP_RangedData* pRangedData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
TESObjectWEAP_RangedData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// Default sighted transition time (0.25 s), used when the base object has no firing data.

// src: reasoned name. Setter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's sighted transition time, using the base object's for multiplied mods.
void SetWeaponSightedTransitionSecondsProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float baseValue = 0.25f;
    if (apObj)
    {
        TESObjectWEAP_RangedData* baseFiring = apObj->GetBaseInstanceData()->pRangedData;
        if (baseFiring)
        {
            TESObjectWEAP_RangedData rangeorigdata = *baseFiring;
            baseValue = rangeorigdata.fSightedTransitionSeconds;
        }
    }
    TESObjectWEAP_RangedData* rangeorigdata = WeaponProperties_GetOrCreateRangedData(arData);
    rangeorigdata->fSightedTransitionSeconds = BGSMod_Property_Mod_StepValue_float(arMod, rangeorigdata->fSightedTransitionSeconds, baseValue, acRank);
}
}   // namespace ns_WeaponProperties_ModRDfSightedTransitionSeconds

// @f4 0x140351c10  shared/tesforms/objects/tesobjectweapbridge.cxx:593
namespace ns_WeaponProperties_GetRDfSightedTransitionSeconds {
// Firing settings of a weapon instance (fire time, sighted transition time).
struct TESObjectWEAP_RangedData
{
    char m_pad[0x20];
    float fSightedTransitionSeconds;  // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    TESObjectWEAP_RangedData* pRangedData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponSightedTransitionSecondsProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->pRangedData ? arData->pRangedData->fSightedTransitionSeconds : 0.0f);
    return true;
}
}   // namespace ns_WeaponProperties_GetRDfSightedTransitionSeconds

// @f4 0x140351c50  shared/tesforms/objects/tesobjectweapbridge.cxx:594
namespace ns_WeaponProperties_ModRDcNumProjectiles {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct TESObjectWEAP_RangedData
{
    BGSProjectile* pOverrideProjectile;   // +0x00
    float fFireSeconds;                   // +0x08
    float fFiringRumbleLeftMotorStrength; // +0x0c
    float fFiringRumbleRightMotorStrength;// +0x10
    float fFiringRumbleDuration;          // +0x14
    float fReloadSeconds;                   // +0x18
    float fBoltChargeSeconds;             // +0x1c
    float fSightedTransitionSeconds;      // +0x20
    unsigned int fRumblePeriod;         // +0x24
    unsigned int eRumblePattern;         // +0x28
    unsigned char cNumProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    TESObjectWEAP_RangedData* pRangedData;  // +0x98
};


// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int BGSMod_Property_Mod_StepValue_int(const BGSMod::Property::Mod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
TESObjectWEAP_RangedData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// src: reasoned name. Setter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): mods the instance's projectile count, using the base object's for multiplied mods.
void SetWeaponNumProjectilesProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    unsigned char baseValue = 1;
    if (apObj)
    {
        TESObjectWEAP_RangedData* baseFiring = apObj->GetBaseInstanceData()->pRangedData;
        if (baseFiring)
        {
            TESObjectWEAP_RangedData rangeorigdata = *baseFiring;
            baseValue = rangeorigdata.cNumProjectiles;
        }
    }
    TESObjectWEAP_RangedData* rangeorigdata = WeaponProperties_GetOrCreateRangedData(arData);
    rangeorigdata->cNumProjectiles = (unsigned char)BGSMod_Property_Mod_StepValue_int(arMod, rangeorigdata->cNumProjectiles, baseValue, acRank);
}
}   // namespace ns_WeaponProperties_ModRDcNumProjectiles

// @f4 0x140351d10  shared/tesforms/objects/tesobjectweapbridge.cxx:594
namespace ns_WeaponProperties_GetRDcNumProjectiles {
// Firing settings of a weapon instance (fire time, projectile count).
struct TESObjectWEAP_RangedData
{
    char m_pad[0x2c];
    unsigned char cNumProjectiles;  // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    TESObjectWEAP_RangedData* pRangedData;  // +0x98
};

// src: reasoned name. Getter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponNumProjectilesProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pRangedData ? arData->pRangedData->cNumProjectiles : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetRDcNumProjectiles

// @f4 0x140351d40  shared/tesforms/objects/tesobjectweapbridge.cxx:595
namespace ns_WeaponProperties_ModpAttackSound {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    BGSSoundDescriptorForm* pAttackSound;  // +0x10
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSoundProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pAttackSound = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpAttackSound

// @f4 0x140351d60  shared/tesforms/objects/tesobjectweapbridge.cxx:595
namespace ns_WeaponProperties_GetpAttackSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    TESForm* pAttackSound;  // +0x10
};

// src: reasoned name. Getter of the "psAttackSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSoundProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pAttackSound ? arData->pAttackSound->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackSound

// @f4 0x140351d90  shared/tesforms/objects/tesobjectweapbridge.cxx:596
namespace ns_WeaponProperties_ModpAttackSound2D {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    BGSSoundDescriptorForm* pAttackSound2D;  // +0x18
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound2D" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSound2DProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pAttackSound2D = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpAttackSound2D

// @f4 0x140351db0  shared/tesforms/objects/tesobjectweapbridge.cxx:596
namespace ns_WeaponProperties_GetpAttackSound2D {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    TESForm* pAttackSound2D;  // +0x18
};

// src: reasoned name. Getter of the "psAttackSound2D" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSound2DProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pAttackSound2D ? arData->pAttackSound2D->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackSound2D

// @f4 0x140351de0  shared/tesforms/objects/tesobjectweapbridge.cxx:597
namespace ns_WeaponProperties_ModpAttackLoop {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    BGSSoundDescriptorForm* pAttackLoop;  // +0x20
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackLoop" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackLoopProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pAttackLoop = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpAttackLoop

// @f4 0x140351e00  shared/tesforms/objects/tesobjectweapbridge.cxx:597
namespace ns_WeaponProperties_GetpAttackLoop {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    TESForm* pAttackLoop;  // +0x20
};

// src: reasoned name. Getter of the "psAttackLoop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackLoopProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pAttackLoop ? arData->pAttackLoop->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackLoop

// @f4 0x140351e30  shared/tesforms/objects/tesobjectweapbridge.cxx:598
namespace ns_WeaponProperties_ModpAttackFailSound {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    BGSSoundDescriptorForm* pAttackFailSound;  // +0x28
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackFailSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackFailSoundProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pAttackFailSound = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpAttackFailSound

// @f4 0x140351e50  shared/tesforms/objects/tesobjectweapbridge.cxx:598
namespace ns_WeaponProperties_GetpAttackFailSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    TESForm* pAttackFailSound;  // +0x28
};

// src: reasoned name. Getter of the "psAttackFailSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackFailSoundProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pAttackFailSound ? arData->pAttackFailSound->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackFailSound

// @f4 0x140351e80  shared/tesforms/objects/tesobjectweapbridge.cxx:599
namespace ns_WeaponProperties_ModpIdleSound {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    BGSSoundDescriptorForm* pIdleSound;  // +0x30
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psIdleSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponIdleSoundProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pIdleSound = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpIdleSound

// @f4 0x140351ea0  shared/tesforms/objects/tesobjectweapbridge.cxx:599
namespace ns_WeaponProperties_GetpIdleSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    TESForm* pIdleSound;  // +0x30
};

// src: reasoned name. Getter of the "psIdleSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIdleSoundProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pIdleSound ? arData->pIdleSound->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpIdleSound

// @f4 0x140351ed0  shared/tesforms/objects/tesobjectweapbridge.cxx:600
namespace ns_WeaponProperties_ModpEquipSound {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    BGSSoundDescriptorForm* pEquipSound;  // +0x38
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSoundProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pEquipSound = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpEquipSound

// @f4 0x140351ef0  shared/tesforms/objects/tesobjectweapbridge.cxx:600
namespace ns_WeaponProperties_GetpEquipSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    TESForm* pEquipSound;  // +0x38
};

// src: reasoned name. Getter of the "psEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSoundProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pEquipSound ? arData->pEquipSound->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpEquipSound

// @f4 0x140351f20  shared/tesforms/objects/tesobjectweapbridge.cxx:601
namespace ns_WeaponProperties_ModpUnEquipSound {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    BGSSoundDescriptorForm* pUnEquipSound;  // +0x40
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psUnEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponUnEquipSoundProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pUnEquipSound = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpUnEquipSound

// @f4 0x140351f40  shared/tesforms/objects/tesobjectweapbridge.cxx:601
namespace ns_WeaponProperties_GetpUnEquipSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    TESForm* pUnEquipSound;  // +0x40
};

// src: reasoned name. Getter of the "psUnEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponUnEquipSoundProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pUnEquipSound ? arData->pUnEquipSound->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpUnEquipSound

// @f4 0x140351f70  shared/tesforms/objects/tesobjectweapbridge.cxx:602
namespace ns_WeaponProperties_ModpFastEquipSound {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    BGSSoundDescriptorForm* pFastEquipSound;  // +0x48
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psFastEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponFastEquipSoundProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pFastEquipSound = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpFastEquipSound

// @f4 0x140351f90  shared/tesforms/objects/tesobjectweapbridge.cxx:602
namespace ns_WeaponProperties_GetpFastEquipSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    TESForm* pFastEquipSound;  // +0x48
};

// src: reasoned name. Getter of the "psFastEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFastEquipSoundProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pFastEquipSound ? arData->pFastEquipSound->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpFastEquipSound

// @f4 0x140351fc0  shared/tesforms/objects/tesobjectweapbridge.cxx:603
namespace ns_WeaponProperties_ModpImpactDataSet {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    BGSImpactDataSet* pImpactDataSet;  // +0x58
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSImpactDataSet* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "piImpactDataSet" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponImpactDataSetProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pImpactDataSet = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpImpactDataSet

// @f4 0x140351fe0  shared/tesforms/objects/tesobjectweapbridge.cxx:603
namespace ns_WeaponProperties_GetpImpactDataSet {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    TESForm* pImpactDataSet;  // +0x58
};

// src: reasoned name. Getter of the "piImpactDataSet" weapon instance property (the string sits next to it in the property table).
bool GetWeaponImpactDataSetProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pImpactDataSet ? arData->pImpactDataSet->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpImpactDataSet

// @f4 0x140352010  shared/tesforms/objects/tesobjectweapbridge.cxx:604
namespace ns_WeaponProperties_ModpAmmo {
class TESBoundObject;
class TESAmmo;

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESAmmo* pAmmo;  // +0x68
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        TESAmmo* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "poAmmo" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAmmoProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pAmmo = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpAmmo

// @f4 0x140352030  shared/tesforms/objects/tesobjectweapbridge.cxx:604
namespace ns_WeaponProperties_GetpAmmo {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESForm* pAmmo;  // +0x68
};

// src: reasoned name. Getter of the "poAmmo" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pAmmo ? arData->pAmmo->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAmmo

// @f4 0x140352060  shared/tesforms/objects/tesobjectweapbridge.cxx:605
namespace ns_WeaponProperties_ModpNPCAddAmmoList {
class TESBoundObject;
class TESLevItem;

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESLevItem* pNPCAddAmmoList;  // +0x60
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        TESLevItem* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pnNPCammoList" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponNPCAmmoListProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pNPCAddAmmoList = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpNPCAddAmmoList

// @f4 0x140352080  shared/tesforms/objects/tesobjectweapbridge.cxx:605
namespace ns_WeaponProperties_GetpNPCAddAmmoList {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESForm* pNPCAddAmmoList;  // +0x60
};

// src: reasoned name. Getter of the "pnNPCammoList" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNPCAmmoListProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pNPCAddAmmoList ? arData->pNPCAddAmmoList->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpNPCAddAmmoList

// @f4 0x1403520b0  shared/tesforms/objects/tesobjectweapbridge.cxx:606
namespace ns_WeaponProperties_ModpEquipSlot {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    BGSEquipSlot* pEquipSlot;  // +0x70
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        BGSEquipSlot* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ptEquipSlot" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSlotProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pEquipSlot = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpEquipSlot

// @f4 0x1403520d0  shared/tesforms/objects/tesobjectweapbridge.cxx:606
namespace ns_WeaponProperties_GetpEquipSlot {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    TESForm* pEquipSlot;  // +0x70
};

// src: reasoned name. Getter of the "ptEquipSlot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSlotProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pEquipSlot ? arData->pEquipSlot->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpEquipSlot

// @f4 0x140352100  shared/tesforms/objects/tesobjectweapbridge.cxx:607
namespace ns_WeaponProperties_ModpEffect {
class TESBoundObject;
class SpellItem;

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    SpellItem* pEffect;  // +0x78
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        SpellItem* form;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "plCritEffect" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponCritEffectProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char acRank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->pEffect = arMod->Data.form;
}
}   // namespace ns_WeaponProperties_ModpEffect

// @f4 0x140352120  shared/tesforms/objects/tesobjectweapbridge.cxx:607
namespace ns_WeaponProperties_GetpEffect {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int iFormID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    TESForm* pEffect;  // +0x78
};

// src: reasoned name. Getter of the "plCritEffect" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCritEffectProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->pEffect ? arData->pEffect->iFormID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpEffect

// @f4 0x140352150  shared/tesforms/objects/tesobjectweapbridge.cxx:608
namespace ns_WeaponProperties_ModeSoundLevel {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int eSoundLevel;  // +0x114
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "elSoundLevel" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponSoundLevelProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->eSoundLevel = arMod->Data.i;
}
}   // namespace ns_WeaponProperties_ModeSoundLevel

// @f4 0x140352170  shared/tesforms/objects/tesobjectweapbridge.cxx:608
namespace ns_WeaponProperties_GeteSoundLevel {
class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int eSoundLevel;  // +0x114
};

// src: reasoned name. Getter of the "elSoundLevel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->eSoundLevel);
    return true;
}
}   // namespace ns_WeaponProperties_GeteSoundLevel

// @f4 0x140352190  shared/tesforms/objects/tesobjectweapbridge.cxx:610
namespace ns_WeaponProperties_ModfSoundLevelMult {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float fSoundLevelMult;  // +0xf0
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fSoundLevelMult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSoundLevelMultProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fSoundLevelMult;
    else
        basedata = 0.0f;
    arData->fSoundLevelMult = BGSMod_Property_Mod_StepValue_float(arMod, arData->fSoundLevelMult, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfSoundLevelMult

// @f4 0x140352220  shared/tesforms/objects/tesobjectweapbridge.cxx:610
namespace ns_WeaponProperties_GetfSoundLevelMult {
class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float fSoundLevelMult;  // +0xf0
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSoundLevelMult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelMultProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fSoundLevelMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetfSoundLevelMult

// @f4 0x140352240  shared/tesforms/objects/tesobjectweapbridge.cxx:611
namespace ns_WeaponProperties_ModcAccuracyBonus {
uint64_t BGSMod_Property_Mod_StepValue_int(uint64_t, uint64_t, uint64_t, uint64_t);

void WeaponProperties_ModcAccuracyBonus(layout::TESObjectWEAP_InstanceData* arData,uint64_t arMod,int64_t *apObj,uint8_t acRank)

{
  uint8_t value1;
  int64_t value2;

  if (apObj != (int64_t *)0x0) {
    value2 = reinterpret_cast<uint64_t>(reinterpret_cast<TESBoundObject*>(apObj)->GetBaseInstanceData());
    if (value2 != 0) {
      value2 = reinterpret_cast<uint64_t>(reinterpret_cast<TESBoundObject*>(apObj)->GetBaseInstanceData());
      value1 = *(uint8_t *)(value2 + 0x136);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint8_t)(BGSMod_Property_Mod_StepValue_int((uint64_t)(arMod),(uint64_t)(arData->cAccuracyBonus),(uint64_t)(value1),(uint64_t)(acRank)));
  arData->cAccuracyBonus = value1;
  return;
}
}   // namespace ns_WeaponProperties_ModcAccuracyBonus

// @f4 0x1403522d0  shared/tesforms/objects/tesobjectweapbridge.cxx:611
namespace ns_WeaponProperties_GetcAccuracyBonus {
class TBO_InstanceData
{
public:
    char m_pad[0x136];
    unsigned char cAccuracyBonus;  // +0x136
};

// src: reasoned name. Getter of the "cAccuracyBonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAccuracyBonusProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->cAccuracyBonus);
    return true;
}
}   // namespace ns_WeaponProperties_GetcAccuracyBonus

// @f4 0x1403522f0  shared/tesforms/objects/tesobjectweapbridge.cxx:612
namespace ns_WeaponProperties_ModfAttackSeconds {
class TESBoundObject;
extern "C" float BGSMod_Property_Mod_StepValue_float(void* a, float b, float c, uint8_t d);

struct InstanceData {
    uint8_t unk00[0xc0];
    float fAttackSeconds;
};

extern "C" float WeaponProperties_ModfAttackSeconds(InstanceData* arData, void* arMod, void* apObj, uint8_t acRank)
{
    float xmm2;
    if (apObj != nullptr) {
        void* r = (void *)((::TESBoundObject *)apObj)->GetBaseInstanceData();
        if (r != nullptr) {
            void* r2 = (void *)((::TESBoundObject *)apObj)->GetBaseInstanceData();
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0xc0);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float result = BGSMod_Property_Mod_StepValue_float(arMod, arData->fAttackSeconds, xmm2, acRank);
    arData->fAttackSeconds = result;
    return result;
}
}   // namespace ns_WeaponProperties_ModfAttackSeconds

// @f4 0x1403523a0  shared/tesforms/objects/tesobjectweapbridge.cxx:613
namespace ns_WeaponProperties_ModfAttackActionPointCost {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float fAttackActionPointCost;  // +0xf4
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAttackActionPointCost" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackActionPointCostProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fAttackActionPointCost;
    else
        basedata = 0.0f;
    arData->fAttackActionPointCost = BGSMod_Property_Mod_StepValue_float(arMod, arData->fAttackActionPointCost, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfAttackActionPointCost

// @f4 0x140352430  shared/tesforms/objects/tesobjectweapbridge.cxx:613
namespace ns_WeaponProperties_GetfAttackActionPointCost {
class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float fAttackActionPointCost;  // +0xf4
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAttackActionPointCost" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackActionPointCostProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fAttackActionPointCost);
    return true;
}
}   // namespace ns_WeaponProperties_GetfAttackActionPointCost

// @f4 0x140352450  shared/tesforms/objects/tesobjectweapbridge.cxx:614
namespace ns_WeaponProperties_ModfFullPowerSeconds {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fFullPowerSeconds;  // +0xf8
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fFullPowerSeconds" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponFullPowerSecondsProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fFullPowerSeconds;
    else
        basedata = 0.0f;
    arData->fFullPowerSeconds = BGSMod_Property_Mod_StepValue_float(arMod, arData->fFullPowerSeconds, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfFullPowerSeconds

// @f4 0x1403524e0  shared/tesforms/objects/tesobjectweapbridge.cxx:614
namespace ns_WeaponProperties_GetfFullPowerSeconds {
class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fFullPowerSeconds;  // +0xf8
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFullPowerSeconds" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFullPowerSecondsProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fFullPowerSeconds);
    return true;
}
}   // namespace ns_WeaponProperties_GetfFullPowerSeconds

// @f4 0x140352500  shared/tesforms/objects/tesobjectweapbridge.cxx:615
namespace ns_WeaponProperties_ModfMinPowerPerShot {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float fMinPowerPerShot;  // +0xfc
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fMinPowerPerShot" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponMinPowerPerShotProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fMinPowerPerShot;
    else
        basedata = 0.0f;
    arData->fMinPowerPerShot = BGSMod_Property_Mod_StepValue_float(arMod, arData->fMinPowerPerShot, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfMinPowerPerShot

// @f4 0x140352590  shared/tesforms/objects/tesobjectweapbridge.cxx:615
namespace ns_WeaponProperties_GetfMinPowerPerShot {
class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float fMinPowerPerShot;  // +0xfc
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fMinPowerPerShot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinPowerPerShotProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fMinPowerPerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetfMinPowerPerShot

// @f4 0x1403525b0  shared/tesforms/objects/tesobjectweapbridge.cxx:616
namespace ns_WeaponProperties_ModBoltAction {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBoltAction(layout::TESObjectWEAP_InstanceData* arData, void* arMod, unsigned int, void* acRank)
{
    uint32_t& flags = arData->uiFlags;
    const uint32_t mask = 1u << 22;
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (flags & mask) != 0, 0, acRank))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModBoltAction

// @f4 0x140352600  shared/tesforms/objects/tesobjectweapbridge.cxx:616
namespace ns_WeaponProperties_GetBoltAction {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 22 = bolt-action
};

// src: reasoned name. Getter of the "bBoltAction" weapon instance property (the string sits next to it in the property table).
bool GetWeaponBoltActionProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x400000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetBoltAction

// @f4 0x140352620  shared/tesforms/objects/tesobjectweapbridge.cxx:617
namespace ns_WeaponProperties_ModDisableShells {
namespace BGSMod {
namespace Property {
struct Mod;
}
}

// Holds a flag word; only the bit this function updates is named.
class InstanceData
{
public:
    enum
    {
        kFlagBit = 0x1000000
    };

    void WeaponProperties_ModDisableShells(BGSMod::Property::Mod* source);

    uint8_t baseData[0x110];
    uint32_t uiFlags;  // 0x110
};

bool BGSMod_Property_Mod_StepValue_bool(BGSMod::Property::Mod* source, bool current, bool force);

// Asks the source whether the flag should be set, given its current value, and stores the answer.
void InstanceData::WeaponProperties_ModDisableShells(BGSMod::Property::Mod* arMod)
{
    if (BGSMod_Property_Mod_StepValue_bool(arMod, (uiFlags >> 24) & 1, false))
        uiFlags |= kFlagBit;
    else
        uiFlags &= ~kFlagBit;
}
}   // namespace ns_WeaponProperties_ModDisableShells

// @f4 0x140352670  shared/tesforms/objects/tesobjectweapbridge.cxx:617
namespace ns_WeaponProperties_GetDisableShells {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int uiFlags;  // +0x110, bit 24 = disable-shells
};

// src: reasoned name. Getter of the "bDisableShells" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDisableShellsProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt((arData->uiFlags & 0x1000000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetDisableShells

// @f4 0x140352690  shared/tesforms/objects/tesobjectweapbridge.cxx:618
namespace ns_WeaponProperties_ModeStaggerValue {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int eStaggerValue;  // +0x108
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSMod_Property_Mod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } Data;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "esStaggerValue" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponStaggerValueProperty(TBO_InstanceData* arData, const BGSMod_Property_Mod* arMod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(arMod->operationFlags & 0x1800))
        arData->eStaggerValue = arMod->Data.i;
}
}   // namespace ns_WeaponProperties_ModeStaggerValue

// @f4 0x1403526b0  shared/tesforms/objects/tesobjectweapbridge.cxx:618
namespace ns_WeaponProperties_GeteStaggerValue {
class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int eStaggerValue;  // +0x108
};

// src: reasoned name. Getter of the "esStaggerValue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponStaggerValueProperty(const TBO_InstanceData* arData, BGSModPropertyValue* arDest)
{
    arDest->SetInt(arData->eStaggerValue);
    return true;
}
}   // namespace ns_WeaponProperties_GeteStaggerValue

// @f4 0x1403526d0  shared/tesforms/objects/tesobjectweapbridge.cxx:619
namespace ns_WeaponProperties_ModfColorRemappingIndex {
class TBO_InstanceData;

// Only the slot this function calls is named; the earlier slots keep the layout.
class TESBoundObject
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();  // slot 87
};

class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float fColorRemappingIndex;  // +0x100
};

namespace BGSMod {
namespace Property {
class Mod;
}
}

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSMod::Property::Mod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcolorremappingindex" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponColorRemappingIndexProperty(TBO_InstanceData* arData, const BGSMod::Property::Mod* arMod, TESBoundObject* apObj, unsigned char acRank)
{
    float basedata;
    if (apObj && apObj->GetBaseInstanceData())
        basedata = apObj->GetBaseInstanceData()->fColorRemappingIndex;
    else
        basedata = 0.0f;
    arData->fColorRemappingIndex = BGSMod_Property_Mod_StepValue_float(arMod, arData->fColorRemappingIndex, basedata, acRank);
}
}   // namespace ns_WeaponProperties_ModfColorRemappingIndex

// @f4 0x140352760  shared/tesforms/objects/tesobjectweapbridge.cxx:619
namespace ns_WeaponProperties_GetfColorRemappingIndex {
class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float fColorRemappingIndex;  // +0x100
};

// A typed property value: type 0 holds a float.
struct BGSMod_Filter_Value
{
    void SetFloat(float value)
    {
        eOP = 0;
        f = value;
    }

    unsigned int eOP;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcolorremappingindex" weapon instance property (the string sits next to it in the property table).
bool GetWeaponColorRemappingIndexProperty(const TBO_InstanceData* arData, BGSMod_Filter_Value* arDest)
{
    arDest->SetFloat(arData->fColorRemappingIndex);
    return true;
}
}   // namespace ns_WeaponProperties_GetfColorRemappingIndex

// @f4 0x1403529f0  shared/tesforms/objects/TESObjectWEAP.cpp:309
namespace ns_TESObjectWEAP_lambda_9cf8ae9f_operator_call {
// src: reasoned name unknown; kept as the placeholder.


// A form: its id, its type and (for leveled lists) the list at +0x68.
struct Form {
    uint8_t unk00[0x14];
    uint32_t iFormID;
    uint8_t unk18[2];
    uint8_t cFormType;
    uint8_t unk1b[0x68 - 0x1b];
    TESLeveledList LeveledList;
};

struct ContainerObject {
    void* pKey;
    Form* pObj;
};

// Skips one form id: stops at that form, or at a leveled list that contains it.
struct ExcludeFilter {
    const uint32_t* aiFormID;

    uint32_t TESObjectWEAP_lambda_9cf8ae9f_operator_call(ContainerObject* apEntry);
};

uint32_t ExcludeFilter::TESObjectWEAP_lambda_9cf8ae9f_operator_call(ContainerObject* apObject)
{
    Form* pForm = apObject->pObj;
    uint32_t uiExcluded = *aiFormID;
    if (pForm->iFormID != uiExcluded && (pForm->cFormType != 0x38 || !pForm->LeveledList.HasObject(uiExcluded)))
        return BSContainer::Continue;
    return BSContainer::Stop;
}
}   // namespace ns_TESObjectWEAP_lambda_9cf8ae9f_operator_call

// @f4 0x140352a50  shared/tesforms/objects/TESObjectWEAP.cpp:314
namespace ns_TESObjectWEAP_lambda_6f217846_operator_call {
struct lambda_6f217846 { bool* bresult; unsigned int* aiFormID; };   // the members used here

uint64_t BGSMod_Container_ForEachPropertyMod_lambda_fb832080(uint64_t, uint64_t);
uint64_t BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(uint64_t, uint64_t);

bool TESObjectWEAP_lambda_6f217846_operator_call(lambda_6f217846* self, uint64_t apItem)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value101 = reinterpret_cast<uint64_t>(self->bresult);
    localState1.value1 = value101;
    const uint64_t value251 = reinterpret_cast<uint64_t>(self->aiFormID);
    localState1.value2 = value251;
    const uint64_t callResult421 = BGSMod_Container_ForEachPropertyMod_lambda_fb832080(apItem + 0x10, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult421) != 1)) {
        localState2 = reinterpret_cast<uintptr_t>(&localState1);
        BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(apItem + 0x10, reinterpret_cast<uintptr_t>(&localState2));
    }
    const uint64_t value751 = reinterpret_cast<uint64_t>(self->bresult);
    const uint8_t value851 = *reinterpret_cast<const uint8_t*>(value751);
    return value851 == static_cast<uint8_t>(0);
}
}   // namespace ns_TESObjectWEAP_lambda_6f217846_operator_call

// @f4 0x140352ae0  shared/tesforms/objects/TESObjectWEAP.cpp:316
namespace ns_TESObjectWEAP_lambda_fb832080_operator_call {
// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member, method, parameter, enumeration and layout names of the stand-in types; untouched ranges are gaps named by their offset)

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

// src: PDB 1.10.155 (enumeration ENUM_FORM_ID: the enumerator the code uses)
enum ENUM_FORM_ID
{
    LVLI_ID = 0x38
};


// src: PDB 1.10.155 (class TESBoundObject: the base and the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};


// src: PDB 1.10.155 (class TESLevItem: bases TESBoundObject and TESLeveledList, the leveled-list base at 0x68, the size, 0x98)
class TESLevItem : public TESBoundObject, public TESLeveledList
{
};

namespace BGSMod
{
    namespace Property
    {
        // src: PDB 1.10.155 (enumeration TYPE)
        enum TYPE
        {
            T_INT = 0,
            T_FLOAT = 1,
            T_BOOL = 2,
            T_STRING = 3,
            T_FORM = 4,
            T_ENUM = 5,
            T_PAIR = 6,
            T_COUNT = 7
        };

        // src: PDB 1.10.155 (class Mod: the constructor, members at their offsets, the size, 0x10)
        class Mod
        {
        public:
            // src: PDB 1.10.155 (union DATATYPE: the member the code uses, pform, and a gap at the union's size, 0x8)
            union DATATYPE
            {
                TESForm* pform;
                unsigned char unknown000[0x8];
            };

            Mod(unsigned int auiTarget);

            TYPE QType() const { return TYPE(eType); }
            TESForm* QForm() const { return Data.pform; }

            DATATYPE Data;            // 0x00
            unsigned int uiTarget : 11;
            unsigned int eOp : 2;
            unsigned int eType : 3;
            short sStep;              // 0x0c
        };
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside the outer lambda of WeaponUtils::HasObject: its captures in their order and its call operator)
class lambda_fb832080b2847d2d5842650945f27d49
{
public:
    BSContainer::ForEachResult operator()(const BGSMod::Property::Mod& arMod) const;

    bool& bresult;
    unsigned int& aiFormID;
};

// src: PDB 1.10.155 0x140352ae0 (the lambda's call operator)
BSContainer::ForEachResult lambda_fb832080b2847d2d5842650945f27d49::operator()(const BGSMod::Property::Mod& arMod) const
{
    TESForm* pform = arMod.QType() == BGSMod::Property::T_FORM ? arMod.QForm() : 0;
    bresult = pform && (pform->iFormID == aiFormID || (pform->cFormType == LVLI_ID && static_cast<TESLevItem*>(pform)->HasObject(aiFormID)));
    return bresult ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_fb832080_operator_call

// @f4 0x140352f60  shared/tesforms/objects/TESObjectWEAP.cpp:359
namespace ns_TESObjectWEAP_lambda_f4cfbecd_operator_call {
// Search functor: stores a_item in the result slot when it matches the key's ID (null otherwise) and returns 1 to
// keep searching while nothing has been found.

struct Item
{
	bool WeaponUtils_HasObject(uint32_t a_id);
};

struct TESObjectWEAP
{
	uint64_t unk00;  // 00
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
	uint32_t iFormFlags;  // 10
	uint32_t iFormID;     // 14
};

struct FindItemFunctor
{
	uint32_t TESObjectWEAP_lambda_f4cfbecd_operator_call(Item* a_item);  // 1 = continue

	Item** pnpc;  // 00
	TESObjectWEAP* arWeapon;       // 08
};

uint32_t FindItemFunctor::TESObjectWEAP_lambda_f4cfbecd_operator_call(Item* apForm)
{
	*pnpc = apForm->WeaponUtils_HasObject(arWeapon->iFormID) ? apForm : 0;
	return *pnpc == 0;
}
}   // namespace ns_TESObjectWEAP_lambda_f4cfbecd_operator_call

// @f4 0x140352fb0  shared/tesforms/objects/TESObjectWEAP.cpp:471
namespace ns_WeaponUtils_GetAnyKeywordInjured {
void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(void* apThis, bool** appResult);

bool WeaponUtils_GetAnyKeywordInjured(void* arKeywordToMatchA)
{
	bool bfoundInjured = false;
	bool* pResult = &bfoundInjured;
	BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(arKeywordToMatchA, &pResult);
	return bfoundInjured;
}
}   // namespace ns_WeaponUtils_GetAnyKeywordInjured

// @f4 0x140352ff0  shared/tesforms/objects/TESObjectWEAP.cpp:474
namespace ns_TESObjectWEAP_lambda_ebd8bfbe_operator_call {
// src: PC_PDB_2019 0x140352ff0
class BGSKeyword {
public:
    enum KeywordType { WeaponType = 17 };
    bool IsType(KeywordType) const;
};
struct Visitor { unsigned char& bfoundInjured; };
enum VisitResult { Stop,Continue };
VisitResult TESObjectWEAP_lambda_ebd8bfbe_operator_call(Visitor* visit,const BGSKeyword* apKeywordToTest) {
    unsigned hasType = (apKeywordToTest && apKeywordToTest->IsType(BGSKeyword::WeaponType)) ? 1u : 0u;
    visit->bfoundInjured = static_cast<unsigned char>(hasType);
    return static_cast<VisitResult>(visit->bfoundInjured == 0);
}
}   // namespace ns_TESObjectWEAP_lambda_ebd8bfbe_operator_call

// @f4 0x140353060  shared/tesforms/objects/TESObjectWEAP.cpp:520
namespace ns_TESObjectWEAP_lambda_be64ae6f_operator_call {
class TESFileArray;
class TESForm {
public:
    void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct FormScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class FormTable;

void BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(FormScrapArray* list, TESForm* form);
void BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(FormTable* table, uint32_t formID, void* value);

extern FormTable* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

struct FormVisitor {
    FormScrapArray* raceKeywordBaseArray;
    void* collector;

    int TESObjectWEAP_lambda_be64ae6f_operator_call(TESForm* form);
};

// Collects forms of type 0x11 into the scratch list, files them in the table and clears the list again.
int FormVisitor::TESObjectWEAP_lambda_be64ae6f_operator_call(TESForm* apRaceForm)
{
    if (apRaceForm && apRaceForm->cFormType == 0x11) {
        BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(raceKeywordBaseArray, apRaceForm);
        BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, apRaceForm->iFormID, collector);
        raceKeywordBaseArray->Clear();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_be64ae6f_operator_call

// @f4 0x1403533b0  shared/tesforms/objects/TESObjectWEAP.cpp:546
namespace ns_TESObjectWEAP_lambda_8c043d91_operator_call {
// Looks up/inserts a key using the seed stored in the holder object.
bool WeaponUtils_HasObject(void* key, unsigned int seed);

// +0x14 dword is the only field this function reads.
struct Inner
{
    void* unk00;          // +0x00
    void* unk08;          // +0x08
    unsigned int unk10;   // +0x10
    unsigned int seed14;  // +0x14
};

// Holds a pointer to the inner object.
struct Holder
{
    Inner* inner; // +0x00
};

// Container view: a result slot and the holder.
struct Self
{
    void** pnpc;                  // +0x00
    Holder* apWeaponForm;    // +0x08
};

int TESObjectWEAP_lambda_8c043d91_operator_call(Self* self, void* apForm)
{
    unsigned int seed = self->apWeaponForm->inner->seed14;
    bool ok = WeaponUtils_HasObject(apForm, seed);

    self->pnpc[0] = ok ? apForm : 0;
    return self->pnpc[0] == 0;
}
}   // namespace ns_TESObjectWEAP_lambda_8c043d91_operator_call

// @f4 0x140353430  shared/tesforms/objects/TESObjectWEAP.cpp:561
namespace ns_TESObjectWEAP_lambda_ea9bc667_operator_call {
struct SubgraphIdentifier;  // src: PC_PDB_2019 0x14035af70

// src: PC_PDB_2019 0x14035af70
template <class Key, class Value, class Entry, class Allocator, int Capacity, int Policy>
struct BSTBTreePolicy
{
    bool SetAtIfNotPresentImpl(const Key& key, const Value& value);
};

template <class Value>
struct BSTScrapSet
{
    struct Entry;
};

struct BSTObjectArenaScrapAlloc;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                       BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>
    SubgraphIdentifierTree;  // src: reasoned name for the insertion target

struct SubgraphInsertionCapture  // src: reasoned name for the lambda captures
{
    bool* insertedAny;
    SubgraphIdentifierTree* identifiers;
};

// src: PC_PDB_2019 0x140353430
int TESObjectWEAP_lambda_ea9bc667_operator_call(const SubgraphInsertionCapture& captures, const SubgraphIdentifier& arIdentifier)
{
    *captures.insertedAny =
        captures.identifiers->SetAtIfNotPresentImpl(arIdentifier, arIdentifier) || *captures.insertedAny;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_ea9bc667_operator_call

// @f4 0x140353490  shared/tesforms/objects/TESObjectWEAP.cpp:1065
namespace ns_TESObjectWEAP_lambda_addf6805_operator_call {
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis(); // +0x08
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void* IsFadeNode(); // +0x30

    long m_uiRefCount; // +0x08
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk10[0x128 - 0x10];
    NiAVObject** m_kChildren_m_pBase; // 0x128
    uint16_t m_kChildren_m_usMaxSize;     // 0x130
    uint16_t m_kChildren_m_usSize;        // 0x132

    template <class Func>
    inline int ForEachChild(const Func& func)
    {
        int status = 1;
        for (uint32_t i = 0; status == 1 && i < m_kChildren_m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren_m_pBase[i];
            if (child)
            {
                status = func(child);
            }
        }
        return status;
    }
};

struct NiPointer_NiNode
{
    NiNode* m_pObject;

    void Assign(NiNode* next)
    {
        NiNode* old = m_pObject;
        if (old != next)
        {
            if (next)
            {
                _InterlockedIncrement(&next->m_uiRefCount);
            }
            m_pObject = next;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }
};

struct FindFadeNodeFunctor
{
    NiPointer_NiNode* spnodeToCombine;

    int TESObjectWEAP_lambda_addf6805_operator_call(NiNode* apNode) const;
};

int FindFadeNodeFunctor::TESObjectWEAP_lambda_addf6805_operator_call(NiNode* apNode) const
{
    if (apNode)
    {
        bool hasFadeNodeChild = false;
        apNode->ForEachChild([&hasFadeNodeChild](NiAVObject* child) -> int
        {
            if (child->IsFadeNode())
            {
                hasFadeNodeChild = true;
                return BSVisit::Continue;
            }
            return BSVisit::Stop;
        });
        if (hasFadeNodeChild)
        {
            return BSVisit::Continue;
        }
    }
    spnodeToCombine->Assign(apNode);
    return BSVisit::Stop;
}
}   // namespace ns_TESObjectWEAP_lambda_addf6805_operator_call

// @f4 0x140353570  shared/tesforms/objects/TESObjectWEAP.cpp:1071
// src: reasoned — stops iteration when the object's virtual query finds a
// value.
uint32_t StopWhenObjectHasValue(bool **found, void *apObj) {
  if (((NiAVObject *)apObj)->IsFadeNode()) {
    **found = true;
    return 0;
  }
  return 1;
}

// @f4 0x1403537c0  shared/tesforms/objects/TESObjectWEAP.cpp:2300
namespace ns_TESObjectWEAP_lambda_17f8f1b3_operator_call {
// src: PDB 1.10.155  vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: PDB 1.10.155  BGSEquipSlot::UsesSlot.
extern bool BGSEquipSlot_UsesSlot(void* aSlot, const void* aOtherSlot, bool aCheckBoth);

// Component of a form that exposes the equip slot.  src: PDB 1.10.155
struct TESObjectWEAP
{
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual void unused6() {}
    virtual void* getEquipSlot(__int64 aDefault) { return nullptr; }
};

// Layout of the form as used by this predicate.  src: PDB 1.10.155
struct TestedForm
{
    char reserved0[0xF0];
    TESObjectWEAP equipSlot;       // +0xF0
    char reserved1[0x1E8];
    void* matchedDestructor;            // +0x2E0
};

// The array whose elements are TESForm pointers.  src: PDB 1.10.155
struct BSScrapArray_TESObjectWEAP_ptr
{
    void* pScrapHeap;                // +0x00
    void** pBuffer;                    // +0x08
    uint32_t uiAllocSize;                  // +0x10
    char reserved[0x4];
    BSTArrayBase base;                  // +0x18
};

// The array allocator functor passed by reference to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;
    BSScrapArray_TESObjectWEAP_ptr* allocator;
};

// Captures of the predicate lambda.  src: PDB 1.10.155
struct PredicateCaptures
{
    void** apMod;       // +0x00
    void** apSlot;         // +0x08
    TestedForm** pretweap;             // +0x10
    BSScrapArray_TESObjectWEAP_ptr** apAllMatchingA;            // +0x18
    TestedForm** pbackup;         // +0x20
};

// <lambda_17f8f1b3d0dcfa383457c266680a240b>::operator()  // src: PDB 1.10.155
int TESObjectWEAP_lambda_17f8f1b3_operator_call(PredicateCaptures* self, TestedForm* apForm)
{
    void* expectedDestructor = *self->apMod;
    if (apForm->matchedDestructor == expectedDestructor)
    {
        void* pweaponslot = apForm->equipSlot.getEquipSlot(0);
        void* sourceElements = *self->apSlot;
        if (sourceElements == nullptr ||
            (pweaponslot != nullptr && BGSEquipSlot_UsesSlot(pweaponslot, sourceElements, true)))
        {
            *self->pretweap = apForm;
            BSScrapArray_TESObjectWEAP_ptr* array = *self->apAllMatchingA;
            if (array != nullptr)
            {
                uint32_t count = array->uiAllocSize;
                AllocatorFunctor functor;
                functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = array;
                uint32_t index = array->base.AddUninitialized(
                    reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, 8);
                if (index != (uint32_t)-1)
                {
                    void** destination = array->pBuffer + index;
                    if (destination != nullptr)
                        *destination = apForm;
                }
            }
        }
        else
        {
            if (*self->pbackup == nullptr)
                *self->pbackup = apForm;
        }
    }
    return *self->pretweap == nullptr || *self->apAllMatchingA != nullptr;
}
}   // namespace ns_TESObjectWEAP_lambda_17f8f1b3_operator_call

// @f4 0x1403538e0  shared/tesforms/objects/TESObjectWEAP.cpp:2529
namespace ns_TESObjectWEAP_lambda_d3dcc050_operator_call {
namespace BSContainer
{
// src: PDB 1.10.155
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};
}

namespace BSVisit
{
// src: PDB 1.10.155
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
};
}


typedef BSTSmartPointer<::BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> ConnectPointParentPtr;

// <lambda_29ed50abf55c93a13eeecc69e36f3717>::operator()  // src: PC_PDB_2019 0x1403539d0
BSContainer::ForEachResult TESObjectWEAP_lambda_29ed50ab_operator_call(const void* apFunctor, const ConnectPointParentPtr* apParent);

// Extra-data key for connect-point parents ("CPA")  // src: reasoned
extern BSFixedString BSConnectPoint_Parents_TagS;

namespace BSConnectPoint
{
// BSConnectPoint::Parents: connect-point parent array stored as NiExtraData  // src: PC_PDB_2019
class Parents : public NiExtraData
{
public:
    BSTArray<ConnectPointParentPtr, BSTArrayHeapAllocator> kParents;   // 0x18
};

// Visits every connect-point parent attached to apNode using a local copy of the functor.  // src: PC_PDB_2019 0x140356380
template <class Functor>
bool ForEachParent(NiAVObject* apNode, const Functor& arFunctor)
{
    if (apNode != nullptr)
    {
        Parents* pParents = static_cast<Parents*>(apNode->GetExtraData(BSConnectPoint_Parents_TagS));
        if (pParents != nullptr)
        {
            Functor kFunctor = arFunctor;
            ConnectPointParentPtr* pParent;
            if (pParents->kParents.size == 0)
                pParent = nullptr;
            else
                pParent = static_cast<ConnectPointParentPtr*>(pParents->kParents.data);
            ConnectPointParentPtr* pParentEnd;
            if (pParents->kParents.size == 0)
                pParentEnd = nullptr;
            else
                pParentEnd = static_cast<ConnectPointParentPtr*>(pParents->kParents.data) + pParents->kParents.size;
            for (; pParent != pParentEnd; ++pParent)
            {
                if (TESObjectWEAP_lambda_29ed50ab_operator_call(&kFunctor, pParent) != BSContainer::kContinue)
                    break;
            }
            return true;
        }
    }
    return false;
}
}

// src: PC_PDB_2019 0x1403538e0
class lambda_d3dcc05097b6353b366b2e9bbaa480d5
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apNode) const;

    bool* bfoundCasingConnect;          // 0x00
    NiPoint3* shellTranslate;   // 0x08
    NiMatrix3* shellRotate;  // 0x10
};

// Visits a weapon-model node and scans its connect-point parents for the shell-casing parent.  // src: PC_PDB_2019 0x1403538e0
BSVisit::BSVisitControl lambda_d3dcc05097b6353b366b2e9bbaa480d5::operator()(NiAVObject* apNode) const
{
    if (apNode != nullptr)
    {
        // Q14: capture &apNode and the three outer closure pointers in a C++11 lambda matching
        // <lambda_29ed50abf55c93a13eeecc69e36f3717>'s layout so &apNode stays live in r15 across GetExtraData.
        bool* pbIsFound = bfoundCasingConnect;
        NiPoint3* pkOutPosition = shellTranslate;
        NiMatrix3* pkOutRotation = shellRotate;
        BSConnectPoint::ForEachParent(
            apNode,
            [&apNode, pbIsFound, pkOutPosition, pkOutRotation](const ConnectPointParentPtr&) -> BSContainer::ForEachResult
            {
                return BSContainer::kContinue;
            });
    }
    return *bfoundCasingConnect ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace ns_TESObjectWEAP_lambda_d3dcc050_operator_call

// @f4 0x1403539d0  shared/tesforms/objects/TESObjectWEAP.cpp:2532
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectWEAP_lambda_29ed50ab_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  operator __m128() const { return _mm_load_ps(&x); }
  NiPoint4 &operator=(__m128 v) {
    _mm_store_ps(&x, v);
    return *this;
  }
  void Set(float px, float py, float pz, float pw) {
    x = px;
    y = py;
    z = pz;
    w = pw;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  NiPoint3 apply(const NiPoint3 &v) const {
    NiPoint3 result(
        v.x * m_pEntry[0].x + v.y * m_pEntry[1].x + v.z * m_pEntry[2].x,
        v.x * m_pEntry[0].y + v.y * m_pEntry[1].y + v.z * m_pEntry[2].y,
        v.x * m_pEntry[0].z + v.y * m_pEntry[1].z + v.z * m_pEntry[2].z);
    return result;
  }
  NiMatrix3 operator*(const NiMatrix3 &other) const {
    NiMatrix3 result;
    AxisValue xAxis(m_pEntry[0]);
    AxisValue yAxis(m_pEntry[1]);
    AxisValue zAxis(m_pEntry[2]);
    AxisValue first(other.m_pEntry[0]);
    AxisValue second(other.m_pEntry[1]);
    // Q14: the first row's x term is named so its splat comes first, as in
    // the matched sibling 0x140734560; rows two and three stay inline.
    AxisValue firstX = first.splat<0>() * xAxis;
    const __m128 v0 =
        (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
    const __m128 v1 =
        (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
        second.splat<2>() * zAxis;
    result.m_pEntry[0] = v0;
    result.m_pEntry[1] = v1;
    AxisValue third(other.m_pEntry[2]);
    result.m_pEntry[2] =
        (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
        third.splat<2>() * zAxis;
    return result;
  }
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  char objectAndParent[0x30];
  NiTransform m_kLocal, m_kWorld;
};
class NiNode : public NiAVObject {};
class NiQuaternion {
public:
  float w, x, y, z;
  void ToRotation(NiMatrix3 &) const;
};
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &other) const {
    return data == other.data;
  }
};
extern BSFixedString strCasingConnect;
namespace BSConnectPoint {
class Parent {
public:
  long uiRefCount;
  BSFixedString ParentName, Name;
  NiQuaternion Rot;
  NiPoint3 Pos;
  float fScale;
  NiNode *FindParent(NiNode *apRoot, const char *apSuffix,
                     NiNode *apAltSearchRoot) const;
};
} // namespace BSConnectPoint
template <class T> struct BSTSmartPointer {
  T *pPtr;
  T *operator->() const { return pPtr; }
};
// The lambda's captures, in capture order (all by reference).
struct Closure {
  NiNode *&apNode;
  bool &bfoundCasingConnect;
  NiPoint3 &shellTranslate;
  NiMatrix3 &shellRotate;
};
// src: PC_PDB_2019 0x1403539d0
// <lambda_29ed50abf55c93a13eeecc69e36f3717>::operator() (TESObjectWEAP.obj),
// written as a plain function over its closure (kit lambda route).
unsigned TESObjectWEAP_lambda_29ed50ab_operator_call(Closure *self,
                       const BSTSmartPointer<BSConnectPoint::Parent> &aspParent) {
  if (aspParent->Name == strCasingConnect) {
    NiNode *node = aspParent->FindParent(self->apNode, 0, 0);
    if (node) {
      const NiTransform &world = node->m_kWorld;
      self->bfoundCasingConnect = true;
      self->shellTranslate =
          world.m_Rotate.apply(aspParent->Pos) + world.m_Translate;
      aspParent->Rot.ToRotation(self->shellRotate);
      self->shellRotate = world.m_Rotate * self->shellRotate;
    }
  }
  return !self->bfoundCasingConnect;
}
}   // namespace ns_TESObjectWEAP_lambda_29ed50ab_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140353c00  shared/tesforms/objects/TESObjectWEAP.cpp:2654
namespace ns_FindBoneIndex {
struct IndexQueryCapture {
  int32_t *iresult;
  void *arFlattenedBoneTree;
  void *arName;
};
extern void BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(void *owner, const void *key,
                          const IndexQueryCapture *capture);
// src: reasoned — runs an indexed lookup with a not-found sentinel and captured
// context.
int32_t FindIndexWithContext(void *arFlattenedBoneTree, const void *aiBoneIndex, void *arName) {
  int32_t result = -1;
  IndexQueryCapture capture = {&result, arFlattenedBoneTree, arName};
  BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(arFlattenedBoneTree, aiBoneIndex, &capture);
  return result;
}
}   // namespace ns_FindBoneIndex

// @f4 0x140353c60  shared/tesforms/objects/TESObjectWEAP.cpp:2658
namespace ns_TESObjectWEAP_lambda_78d495c7_operator_call {
// src: reasoned name. Search step over an owner's 0xa0-byte entries: when the entry at index has the wanted key the
// index is the result, otherwise a nested search starting at that entry (BSFlattenedBoneTree_ForEachChild_lambda_78d495c7) fills it (-1 if none).
// Returns true to keep searching while nothing was found.

struct BSFlattenedBoneTree_FlattenedBone
{
    char unk00[0x90];
    void* Name;             // 90
    char unk98[0xa0 - 0x98];
};

struct BSFlattenedBoneTree
{
    char unk000[0x148];
    BSFlattenedBoneTree_FlattenedBone* pBoneA;  // 148
};

struct NestedSearchArgs
{
    int32_t* iresult;
    BSFlattenedBoneTree* arFlattenedBoneTree;
    void* const* arName;
};

void BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(BSFlattenedBoneTree* owner, int32_t index, NestedSearchArgs* args);

struct FindKeyedEntryFunctor
{
    int32_t* iresult;
    BSFlattenedBoneTree* arFlattenedBoneTree;
    void* const* arName;

    bool operator()(void* unused, int32_t index);
};

bool FindKeyedEntryFunctor::operator()(void* unused, int32_t index)
{
    if (arFlattenedBoneTree->pBoneA[index].Name != *arName) {
        int32_t found = -1;
        NestedSearchArgs args = { &found, arFlattenedBoneTree, arName };
        BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(arFlattenedBoneTree, index, &args);
        index = found;
    }
    *iresult = index;
    return *iresult < 0;
}
}   // namespace ns_TESObjectWEAP_lambda_78d495c7_operator_call

// @f4 0x140353cf0  shared/tesforms/objects/TESObjectWEAP.cpp:3687
namespace ns_TESObjectWEAP_lambda_dcb01f63_operator_call {
struct Obj { void* arOutArray; };
uint16_t BGSKeyword_GetIndexForTypedKeyword(void* b, int kind);
void BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword(void* slot, void* b);
// Forwards b to the slot when its kind query returns a valid token.
int TESObjectWEAP_lambda_dcb01f63_operator_call(Obj* a, void* apKeyword)
{
    if (apKeyword) {
        uint16_t r = BGSKeyword_GetIndexForTypedKeyword(apKeyword, BGSKeyword::Sound);
        if (r != 0xffff)
            BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword(a->arOutArray, apKeyword);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_dcb01f63_operator_call

// @f4 0x140353d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectWEAP_lambda_ce02c7b6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_ce02c7b6_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_ce02c7b6_operator_call

// @f4 0x140353dd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectWEAP_lambda_d376db1a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_d376db1a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_d376db1a_operator_call

// @f4 0x140353e50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESObjectWEAP_lambda_3f3880f5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_3f3880f5_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_3f3880f5_operator_call

// @f4 0x140353ee0  shared/tesforms/objects/BGSMod_Bridge.h:107
namespace ns_TESObjectWEAP_lambda_e1763dd9_operator_call {
struct Dispatch
{
    void** apData;
    void** apObj;
};

struct BGSMod_Attachment_Mod
{
    uint8_t unknown000[0xc2];
    uint8_t cTargetFormType;
};

struct Entry
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

typedef void (*Handler)(void*, Entry*, void*, void*);

extern Handler BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

int TESObjectWEAP_lambda_e1763dd9_operator_call(Dispatch* object, BGSMod_Attachment_Mod* apMod, Entry* arProp, void* acRank)
{
    if (apMod != NULL)
    {
        uint8_t flag = apMod->cTargetFormType;
        if (flag != 0)
        {
            if (flag != 0x2b)
                return BSContainer::Continue;
        }
    }

    uint32_t kind = arProp->unknown008 & 0x7ff;
    if (kind >= 0x5f)
        return BSContainer::Continue;

    uint64_t index = kind;
    Handler handler = BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[index * 6];
    if (handler == NULL)
        return BSContainer::Continue;

    handler(*object->apData, arProp, *object->apObj, acRank);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_e1763dd9_operator_call

// @f4 0x140353f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_8e7a55f0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectWEAP_lambda_8e7a55f0_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_8e7a55f0_operator_call

// @f4 0x140353fb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_8e7a55f0_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectWEAP_lambda_8e7a55f0_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_8e7a55f0_helper_func_cdecl

// @f4 0x140354000  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_810f933c_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectWEAP_lambda_810f933c_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_810f933c_operator_call

// @f4 0x140354050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_810f933c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectWEAP_lambda_810f933c_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_810f933c_helper_func_cdecl

// @f4 0x1403540b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_7673480f_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectWEAP_lambda_7673480f_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_7673480f_operator_call

// @f4 0x140354100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESObjectWEAP_lambda_7673480f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectWEAP_lambda_7673480f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_7673480f_helper_func_cdecl

// @f4 0x140354180  game/ai/AIProcess.h:1441
namespace ns_TESObjectWEAP_lambda_ad2dd58e_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_ad2dd58e_operator_call

// @f4 0x1403541c0  game/ai/AIProcess.h:1453
namespace ns_TESObjectWEAP_lambda_0ab7c751_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectWEAP_lambda_0ab7c751_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_0ab7c751_operator_call

// @f4 0x140354240  shared/formcomponents/BGSMod_Container.h:329
namespace ns_TESObjectWEAP_lambda_c1c4039a_operator_call {
extern "C" int BGSMod_Container_ForEachPropertyMod_lambda_fb832080(void* p, void* v);
extern "C" void BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(void* p, void* out);

struct Self { void* arFunctor; };
struct Other { void* unused; };

void TESObjectWEAP_lambda_c1c4039a_operator_call(Self* self, Other* apMod)
{
    void* v = self->arFunctor;
    void* p = (char*)apMod + 0x88;
    if (BGSMod_Container_ForEachPropertyMod_lambda_fb832080(p, v) == BSContainer::Continue) {
        void* local = v;
        BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(p, &local);
    }
}
}   // namespace ns_TESObjectWEAP_lambda_c1c4039a_operator_call

// @f4 0x140354300  shared/extradata/BGSObjectInstanceExtra.h:212
namespace ns_TESObjectWEAP_lambda_62943b9f_operator_call {
// The object being acted on, with its type byte.
struct Target
{
    unsigned char pad[0xc2];
    unsigned char type;   // 0xc2
};

// The two pointers handed to the registered handler.
struct Arguments
{
    void** apData;         // 0x00
    void** apObj;        // 0x08
};

// The event data: flags select the handler.
struct Event
{
    unsigned char pad08[8];
    uint32_t flags;       // 0x08
};

// One handler slot: the function pointer and its data.
struct HandlerEntry
{
    void* handler;        // 0x00
    unsigned char pad08[0x28];
};

// The dispatcher state.
struct Dispatcher
{
    int32_t* efilter;        // 0x00
    bool* bfoundmul;      // 0x08
    bool* bfoundadd;     // 0x10
    Arguments* arFunctor; // 0x18
    void** pcurrentmod;        // 0x20
    bool* ccurrentrank;      // 0x28
};

typedef void (*Handler)(void* first, void* event, void* second, bool flag);

extern "C" unsigned char BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

// Dispatches the event to the handler registered for its type.
extern "C" int32_t TESObjectWEAP_lambda_62943b9f_operator_call(Dispatcher* self, Event* arProp)
{
    if (*self->efilter != 3)
    {
        uint32_t selection = (arProp->flags >> 0xb) & 3;
        if (selection == 1)
            *self->bfoundmul = true;
        else if (selection == 2)
            *self->bfoundadd = true;
    }

    if (*self->efilter == 3 || ((arProp->flags >> 0xb) & 3) == (uint32_t)*self->efilter)
    {
        bool flag = *self->ccurrentrank;
        Target* target = (Target*)*self->pcurrentmod;
        Arguments* arguments = self->arFunctor;
        if (target == 0 || target->type == 0 || target->type == 0x2b)
        {
            uint32_t index = arProp->flags & 0x7ff;
            if (index < 0x5f)
            {
                Handler handler = (Handler)((HandlerEntry*)BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA)[index].handler;
                if (handler != 0)
                    handler(*arguments->apData, arProp, *arguments->apObj, flag);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_62943b9f_operator_call

// @f4 0x1403544a0  shared/extradata/BGSObjectInstanceExtra.h:289
namespace ns_TESObjectWEAP_lambda_097ce7c2_operator_call {
extern "C" void BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(void* self, void* param);

struct TESObjectARMO_lambda_f59740d4_operator_call_Struct
{
    uint8_t* abInOpOrder;
    uint8_t* cpri;
    void** pcurrentmod;
    uint8_t* ccurrentrank;
    void* propvisitor;
};

extern "C" int32_t TESObjectWEAP_lambda_097ce7c2_operator_call(TESObjectARMO_lambda_f59740d4_operator_call_Struct* self, uint8_t* arMod, void* param_r8, uint8_t acRank)
{
    if (*self->abInOpOrder != 0)
    {
        uint8_t val = *self->cpri;
        if (arMod[0xc5] != val)
        {
            return BSContainer::Continue;
        }
    }

    *self->pcurrentmod = arMod;
    *self->ccurrentrank = acRank;
    BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(arMod + 0x88, self->propvisitor);
    *self->pcurrentmod = nullptr;
    *self->ccurrentrank = 1;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_097ce7c2_operator_call

// @f4 0x140354530  game/ai/AIProcess.h:1441
namespace ns_TESObjectWEAP_lambda_249f2ae0_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESObjectWEAP_lambda_249f2ae0_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_249f2ae0_operator_call

// @f4 0x140354630  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_TESObjectWEAP_lambda_78aefcec_operator_call {
struct BGSMod_Attachment_Mod;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* abInOpOrder;            // 0x00
    uint8_t* cpri;       // 0x08
    BGSMod_Attachment_Mod** pcurrentmod;     // 0x10
    uint8_t* ccurrentrank;         // 0x18
    void* propvisitor;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* abIgnoreCollections;           // 0x00
    WorkState* arFunctor;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct BGSMod_Attachment_Mod
{
    uint8_t unknown00[0x10];
    uint32_t iFormFlags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t cPriority;        // 0xC5
};

// The request that describes the work to perform.
struct BGSMod_ObjectIndexData
{
    uint8_t unknown0[5];
    uint8_t ucRank;       // 0x05
    bool bDisabled;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(WorkSection* section, void* context);

int TESObjectWEAP_lambda_78aefcec_operator_call(WorkerContext* context, BGSMod_Attachment_Mod* arMod, BGSMod_ObjectIndexData* arData)
{
    if (arData->bDisabled)
        return BSContainer::Continue;

    if (*context->abIgnoreCollections)
    {
        const bool selected = ((arMod->iFormFlags >> 7) & 1) != 0;
        if (selected)
            return BSContainer::Continue;
    }

    uint8_t priority = arData->ucRank;
    WorkState* state = context->arFunctor;
    if (*state->abInOpOrder && arMod->cPriority != *state->cpri)
        return BSContainer::Continue;

    *state->pcurrentmod = arMod;
    *state->ccurrentrank = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(&arMod->section, state->propvisitor);
    *state->pcurrentmod = 0;
    *state->ccurrentrank = 1;
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_78aefcec_operator_call

// @f4 0x1403546d0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_TESObjectWEAP_lambda_9134dd72_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct BGSMod_Attachment_Mod
{
    char unknown000[0x10];
    uint32_t iFormFlags;

    bool IsFlag7() const { return (iFormFlags >> 7) & 1; }
};

BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct BGSMod_ObjectIndexData
{
    uint32_t uiObjectID;
    bool ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

struct Target;

int32_t TESObjectWEAP_lambda_8da482c9_operator_call(Target* target, BGSMod_Attachment_Mod* form, bool option);

struct VisitContext
{
    bool* abIgnoreCollections;
    Target* arFunctor;

    int32_t Visit(BGSMod_Attachment_Mod* form, const BGSMod_ObjectIndexData* entry)
    {
        int32_t result = 1;
        if (!entry->bDisabled && (!*abIgnoreCollections || !form->IsFlag7()))
            result = TESObjectWEAP_lambda_8da482c9_operator_call(arFunctor, form, entry->ucIndex);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* arFunctor;

    int32_t TESObjectWEAP_lambda_9134dd72_operator_call(const BGSMod_ObjectIndexData* entry);
};

int32_t EntryVisitor::TESObjectWEAP_lambda_9134dd72_operator_call(const BGSMod_ObjectIndexData* arData)
{
    int32_t eres = BSContainer::Continue;
    BGSMod_Attachment_Mod* pmod = BGSObjectInstanceExtra_GetModFromID(arData->uiObjectID);
    if (pmod)
        eres = arFunctor->Visit(pmod, arData);
    return eres;
}
}   // namespace ns_TESObjectWEAP_lambda_9134dd72_operator_call

// @f4 0x140354750  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_TESObjectWEAP_lambda_30344ac8_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int TESObjectWEAP_lambda_78aefcec_operator_call(void* object, void* found, uint32_t* source);

int TESObjectWEAP_lambda_30344ac8_operator_call(void** object, uint32_t* arData)
{
    void* pmod = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (pmod != NULL)
        return TESObjectWEAP_lambda_78aefcec_operator_call(*object, pmod, arData);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_30344ac8_operator_call

// @f4 0x140354bd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectWEAP {
// The interface forms implement when they hold keywords.
class IKeywordFormBase {
public:
    int unk00;
};

// The fields of a weapon before its keyword component (0x158 bytes in the 2019 layout).
class TESObjectWEAPPrefix {
public:
    int unk000;
    char unk004[0x154];
};

// A weapon; its keyword interface object is the second base, at 0x158.
class TESObjectWEAP : public TESObjectWEAPPrefix, public IKeywordFormBase {
};

// The engine's dynamic array over a scrap allocator.
template <class T, class Alloc>
class BSTArray {
public:
    Alloc allocator;
    BSTArrayBase base;

    template <class U>
    unsigned int Add(U* aP0);
};

template <class T, class Alloc>
template <class U>
unsigned int BSTArray<T, Alloc>::Add(U* aP0) {
    uint32_t iindex = base.AddUninitialized(BSTArrayAllocatorFunctor<Alloc>(&allocator),
                                           allocator.capacity, sizeof(T));
    if (iindex != static_cast<uint32_t>(-1)) {
        T* p = &static_cast<T*>(allocator.data)[iindex];
        if (p)
            *p = aP0;
    }
    return iindex;
}

// src: PC_PDB_2019 0x140354bd0
template unsigned int BSTArray<IKeywordFormBase const*, BSScrapArrayAllocator>::Add<TESObjectWEAP>(TESObjectWEAP* aP0);
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectWEAP

// @f4 0x140354c50  bscore/BSTArray.inl:629
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace {
// Vtable of the scrap-array allocator functor.
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];


namespace {

// Scrap-heap based array allocator.  src: PDB 1.10.155
struct ScrapHeap;

// Array of keyword-form pointers with a scrap-heap allocator.  src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase {
};

// Stored vtable pointer and owner of an allocator functor.
struct AllocatorFunctorStorage {
    const void* vftable;
    KeywordFormArray* allocator;
};

}  // namespace


// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESRace *>  src: PDB 1.10.155
uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(KeywordFormArray* this_, TESRace* aP0)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t iindex = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (iindex != 0xFFFFFFFFu) {
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + iindex;
        if (slot != nullptr)
            *slot = aP0;
    }
    return iindex;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace

// @f4 0x140354cd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_Projectile_BSPointerHandleSmartPointer {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly


struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};


struct LocalProjectile : public TESForm, public BSHandleRefObject
{
};

struct BSPointerHandleSmartPointer
{
    LocalProjectile* m_pObject;
};

struct BSTArray_NiPointer_Projectile_BSScrapArrayAllocator
{
    void* pScrapHeap;                 // 0x00
    void* pBuffer;                 // 0x08
    uint32_t uiAllocSize;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t BSTArray_Add_Projectile_BSPointerHandleSmartPointer(BSTArray_NiPointer_Projectile_BSScrapArrayAllocator* arr, BSPointerHandleSmartPointer* aP0)
{
    uint32_t capacity = arr->uiAllocSize;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        LocalProjectile* tmp = aP0->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject*>(tmp)->m_uiRefCount));
        LocalProjectile** element = reinterpret_cast<LocalProjectile**>(arr->pBuffer) + index;
        if (element)
        {
            *element = tmp;
            if (tmp)
                _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject*>(tmp)->m_uiRefCount));
            *element = tmp;
        }
        if (tmp)
        {
            BSHandleRefObject* ref = tmp;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    if (aP0->m_pObject)
    {
        BSHandleRefObject* ref = aP0->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Projectile_BSPointerHandleSmartPointer

// @f4 0x140354da0  shared/tesforms/objects/BGSMod_Property.h:176
namespace ns_BGSMod_Property_Mod_Apply_unsigned_char {
uint8_t BGSMod_Property_Mod_StepValue_int(void* context, uint8_t a, uint8_t b);

void BGSMod_Property_Mod_Apply_unsigned_char(void* context, uint8_t* arData, const uint8_t* arBaseData)
{
    *arData = BGSMod_Property_Mod_StepValue_int(context, *arData, *arBaseData);
}
}   // namespace ns_BGSMod_Property_Mod_Apply_unsigned_char

// @f4 0x140354dc0  bscore/BSTScatterTable.h:606
struct ScatterEntry {
    uint32_t Key;
    uint32_t Value;
    ScatterEntry* pNext;
};

struct OutFunctor {
    uint32_t* pValueStore;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0C;
    ScatterEntry* pTerminator;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140354dc0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry* pentry = &entries[hash & (uiSize - 1)];
        if (pentry->pNext) {
            uint32_t k = key;
            ScatterEntry* prev = 0;
            do {
                if (pentry->Key == k) {
                    removed = true;
                    *out.pValueStore = pentry->Value;
                    ScatterEntry* pfree = pentry->pNext;
                    if (pfree == pTerminator) {
                        if (prev) {
                            prev->pNext = pTerminator;
                        }
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(ScatterEntry), pfree, sizeof(ScatterEntry));
                        pfree->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    prev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != pTerminator);
        }
    }
    return removed;
}

// @f4 0x140354ff0  bscore/bstarrayalg.h:197
namespace ns_Find_WeaponFiredEvent_ArrayEqualFunctor {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_WeaponFiredEvent_ArrayEqualFunctor(BSTEventSinkWeaponFiredEventPtrArray& arArray, BSTEventSinkWeaponFiredEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWeaponFiredEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWeaponFiredEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_WeaponFiredEvent_ArrayEqualFunctor

// @f4 0x140355040  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_WeaponFiredEvent {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_WeaponFiredEvent(BSTEventSinkWeaponFiredEventPtrArray& arArray, BSTEventSinkWeaponFiredEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_WeaponFiredEvent

// @f4 0x140355090  shared/formcomponents/BGSMod_Container.h:325
namespace ns_BGSMod_Container_ForAllPropertyMods_lambda_fb832080 {
uint64_t BGSMod_Container_ForEachPropertyMod_lambda_fb832080();
uint64_t BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(uint64_t, uint64_t);

uint64_t BGSMod_Container_ForAllPropertyMods_lambda_fb832080(uint64_t self, uint64_t arFunctor)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = BGSMod_Container_ForEachPropertyMod_lambda_fb832080();
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arFunctor;
    const uint64_t callResult2 = BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(self, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_BGSMod_Container_ForAllPropertyMods_lambda_fb832080

// @f4 0x1403550d0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_37f12461 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESObjectWEAP_lambda_29ed50ab_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_37f12461(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESObjectWEAP_lambda_29ed50ab_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_37f12461

// @f4 0x140355150  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe {
bool BGSKeyword_IsType(void* obj, uint32_t type);

struct BSTArray_BGSKeyword_ptr_BSTSmallArrayHeapAllocator_8 {
    uint32_t capacity;
    uint32_t pad4;
    union {
        void** heap;
        void* local[1];
    };
    uint32_t iSize;

    bool empty() const {
        return iSize == 0;
    }
    void** data() {
        return (capacity & 0x80000000) ? local : heap;
    }
    void** begin() {
        return empty() ? nullptr : data();
    }
    void** end() {
        return empty() ? nullptr : data() + iSize;
    }
};

int BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(BSTArray_BGSKeyword_ptr_BSTSmallArrayHeapAllocator_8* arr, bool** functor)
{
    void** it = arr->begin();
    void** end = arr->end();
    int result = 1;
    while (it != end) {
        void* item = *it;
        **functor = item && BGSKeyword_IsType(item, BGSKeyword::AnimInjured);
        result = (**functor == false);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe

// @f4 0x140355210  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_6f217846 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}  // namespace BSContainer

struct BGSModTemplateItem;  // src: PDB 1.10.155

// BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator>  src: PDB 1.10.155
class ModItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSModTemplateItem** begin() const
    {
        BGSModTemplateItem** p;
        if (size == 0)
            p = nullptr;
        else
            p = static_cast<BGSModTemplateItem**>(data);
        return p;
    }

    BGSModTemplateItem** end() const
    {
        BGSModTemplateItem** p;
        if (size == 0)
            p = nullptr;
        else
            p = static_cast<BGSModTemplateItem**>(data) + size;
        return p;
    }
};

// The closure captured by the HasObject lambda.  src: PDB 1.10.155
struct HasObjectFunctor {
    bool* bresult;  // +0x00
    void* context;  // +0x08
};

// BGSMod::Container::ForEachPropertyMod  src: PDB 1.10.155
BSContainer::ForEachResult BGSMod_Container_ForEachPropertyMod_lambda_fb832080(void* container, HasObjectFunctor* functor);

// BGSMod::Container::ForEachAttachmentMod  src: PDB 1.10.155
void BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(void* container, void** functorPtr);

// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::ForEach<<lambda_6f21784653a1b39cf7874370a81a1852> >  // src: PC_PDB_2019 0x140355210
BSContainer::ForEachResult BSTArray_ForEach_lambda_6f217846(ModItemArray* array, const HasObjectFunctor* functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BGSModTemplateItem** it = array->begin(), **itEnd = array->end(); it != itEnd; ++it)
    {
        HasObjectFunctor arFunctor = *functor;
        char* container = reinterpret_cast<char*>(*it) + 0x10;
        if (BGSMod_Container_ForEachPropertyMod_lambda_fb832080(container, &arFunctor) == BSContainer::Continue)
        {
            void* arFunctorPtr = &arFunctor;
            BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(container, &arFunctorPtr);
        }
        result = *functor->bresult ? BSContainer::Stop : BSContainer::Continue;
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6f217846

// @f4 0x1403552e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d90d7c4f {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d90d7c4f(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d90d7c4f

// @f4 0x140355360  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_ea9bc667 {
struct BSTArray_SubgraphIdentifier_BSScrapArrayAllocator;
struct Object2;
struct Object3;

struct BSTArray_SubgraphIdentifier_BSScrapArrayAllocator
{
    uint8_t pad0[0x8];
    void* pBuffer; // +0x8
    uint8_t pad10[0x8];
    int iSize; // +0x18
};

struct Object2
{
    Object3* bfoundData; // +0x0
    void* arImportantIdentifiersA; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
};

unsigned char BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(void*, void*, void*);

int BSTArray_ForEach_lambda_ea9bc667(BSTArray_SubgraphIdentifier_BSScrapArrayAllocator* apArg1, Object2* functor)
{
    void* value;
    if (apArg1->iSize == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->pBuffer;
    }
    void* value2;
    if (apArg1->iSize == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->pBuffer + ((unsigned __int64)(unsigned int)apArg1->iSize) * 8;
    }
    void* value7 = value;
    if (value != value2)
    {
        void* cur = value;
        void* value6;
        do
        {
            int value5;
            if ((BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(functor->arImportantIdentifiersA, cur, cur)) == 0 && functor->bfoundData->m0 == 0)
            {
                value5 = 0;
            }
            else
            {
                value5 = 1;
            }
            value6 = functor->bfoundData;
            functor->bfoundData->m0 = value5;
            cur = (uint8_t*)cur + 0x8;
        } while (((void*)(cur)) != value2);
        value7 = cur;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_ea9bc667

// @f4 0x1403553f0  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8da482c9 {
struct Target;
struct Object;

// The arguments handed to the visitor.
struct Arguments
{
    bool*             flag;   // 0x00
    Object* object; // 0x08
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(Target* target, Arguments** arguments);

// Visits the target with the object and the flag.
void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8da482c9(Target* target, Object* arFunctor, bool abIgnoreCollections)
{
    Arguments arguments;
    arguments.flag = &abIgnoreCollections;
    arguments.object = arFunctor;
    Arguments* pointer = &arguments;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(target, &pointer);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8da482c9

// @f4 0x140355420  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_097ce7c2 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_097ce7c2(void* object, void* arFunctor, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = arFunctor;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_097ce7c2

// @f4 0x140355450  shared/formcomponents/BGSMod_Container.h:221
namespace ns_BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a {
class BGSMod;

// Header of one packed section: 24-bit byte size, 8-bit section type (0xFF ends the table).
struct SectionHeader
{
    uint32_t size : 24;
    uint32_t type : 8;
};

// One attachment: the mod attached at this point.
struct AttachmentRecord
{
    BGSMod* mod;
    uint64_t unk08;
};

struct AttachmentRange
{
    AttachmentRange(AttachmentRecord* r, uint32_t n) : records(r), count(n) {}

    AttachmentRecord* records;
    uint32_t count;
};

// The visitor passed down the attachment tree (one captured pointer).
struct ModVisitor
{
    void* capture;
};

struct Container
{
    uint8_t* pBuffer;          // 00
    uint32_t uiSize;  // 08

    AttachmentRange GetAttachments() const
    {
        const uint8_t* base = pBuffer;
        if (base)
        {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + uiSize);
            if (header)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i)
                {
                    uint8_t type = header->type;
                    if (type == 0)
                        return AttachmentRange(reinterpret_cast<AttachmentRecord*>(pBuffer + offset), header->size / 16);
                    if (type == 0xFF)
                        break;
                    offset += header->size;
                    ++header;
                }
            }
        }
        return AttachmentRange(0, 0);
    }

    int BGSMod_Container_ForEachPropertyMod_lambda_fb832080(ModVisitor visitor);
    int BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(const ModVisitor& visitor);
};

class BGSMod
{
public:
    uint8_t unk00[0x88];
    Container container;     // 88
};

int Container::BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(const ModVisitor& arFunctor)
{
    AttachmentRange range = GetAttachments();
    int result = 1;
    for (uint32_t i = 0; result == 1 && i < range.count; ++i)
    {
        BGSMod* mod = range.records[i].mod;
        if (mod)
        {
            void* capture = arFunctor.capture;
            Container& child = mod->container;
            ModVisitor first = { capture };
            result = child.BGSMod_Container_ForEachPropertyMod_lambda_fb832080(first);
            if (result == 1)
            {
                ModVisitor copy = { capture };
                result = child.BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(copy);
            }
        }
    }
    return result;
}
}   // namespace ns_BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a

// @f4 0x140355540  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10 {
struct ArrayAllocator // src: reasoned
{
    void* data;
    uint32_t capacity;
};

template <class T>
struct ArrayContainer : ArrayAllocator // src: reasoned
{
    uint32_t iSize;

    bool empty() const
    {
        return iSize == 0;
    }

    T* begin() const
    {
        return empty() ? nullptr : static_cast<T*>( data );
    }

    T* end() const
    {
        return empty() ? nullptr : ( static_cast<T*>( data ) + iSize );
    }
};

class ActorValueInfo;
struct BGSEquipSlot // src: reasoned
{
    uint64_t unk00[4];
    ArrayContainer<BGSEquipSlot*> ParentSlotA;
    uint32_t uiFlags;
    uint32_t unk3C;
    ActorValueInfo* pConditionActorValue;

    bool IsEnabled() const
    {
        return ( ( uiFlags >> 1 ) & 1 ) == 0;
    }

    int BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10( void* arg2, void*** arg3 );
};

int BGSEquipSlot::BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10( void* arCheckSlotFunctor, void*** arFunctor )
{
    if ( !ParentSlotA.empty() )
    {
        if ( IsEnabled() )
        {
            int status = 1;
            BGSEquipSlot** it = ParentSlotA.begin();
            BGSEquipSlot** last = ParentSlotA.end();
            while ( it != last )
            {
                status = ( *it )->BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10( arCheckSlotFunctor, arFunctor );
                if ( status != 1 )
                {
                    break;
                }
                ++it;
            }
            return status;
        }
        return BSContainer::Continue;
    }
    return ( pConditionActorValue != **arFunctor ) ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10

// @f4 0x140355610  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:353
namespace ns_BSFlattenedBoneTree_ForEachChild_lambda_78d495c7 {
namespace BSContainer {
enum ForEachResult : int { Stop, Continue };
}

class NiNode;
template<> class NiPointer<NiNode> {
public:
    NiNode* m_pObject;
};
class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
    };

    char nodeState[0x140];
    int iBoneCount, iExpandedBoneCount;
    FlattenedBone* pBoneA;

    template<class F>
    BSContainer::ForEachResult ForEachChild(int aBoneIndex, const F& arFunctor) const;
};

// The callback captures an output index, the tree to search, and the requested bone name.
struct FindNamedBone {
    int& iresult;
    const BSFlattenedBoneTree* arFlattenedBoneTree;
    const BSFixedString& arName;
    BSContainer::ForEachResult operator()(int child) const;
};

template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int, const FindNamedBone&) const;

static __forceinline int FindDescendant(const BSFlattenedBoneTree* tree, int child, const BSFixedString& name) {
    if (tree->pBoneA[child].Name.pData == name.pData)
        return child;
    int found = -1;
    FindNamedBone search = {found, tree, name};
    tree->ForEachChild(child, search);
    return found;
}

__forceinline BSContainer::ForEachResult FindNamedBone::operator()(int child) const {
    iresult = FindDescendant(arFlattenedBoneTree, child, arName);
    return iresult < 0 ? BSContainer::Continue : BSContainer::Stop;
}

// src: PC_PDB_2019 0x140355610
template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const FindNamedBone& arFunctor) const {
    const FlattenedBone& rbone = pBoneA[aBoneIndex];
    int childCount = rbone.uiChildCount;
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (childCount) {
        short childIndex = rbone.iFirstChild;
        for (int i = 0; i < childCount; ++i) {
            const FlattenedBone& rchild = pBoneA[childIndex];
            result = arFunctor(childIndex);
            if (result == BSContainer::Stop)
                break;
            childIndex = rchild.iNextSibling;
        }
    }
    return result;
}
}   // namespace ns_BSFlattenedBoneTree_ForEachChild_lambda_78d495c7

// @f4 0x140355730  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_de1f74cc {
struct Component;
struct ComponentValue;

struct ComponentVtable
{
    void* reserved00;
    void* reserved08;
    void* reserved10;
    void* reserved18;
    void* reserved20;
    void* reserved28;
    ComponentValue* (*getValue)(Component* component);
};

struct Component
{
    const ComponentVtable* vtable;
};

struct NiNode
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t reserved30;
    uint64_t reserved38;
    uint64_t reserved40;
    uint64_t reserved48;
    uint64_t reserved50;
    uint64_t reserved58;
    uint64_t reserved60;
    uint64_t reserved68;
    uint64_t reserved70;
    uint64_t reserved78;
    uint64_t reserved80;
    uint64_t reserved88;
    uint64_t reserved90;
    uint64_t reserved98;
    uint64_t reserveda0;
    uint64_t reserveda8;
    uint64_t reservedb0;
    uint64_t reservedb8;
    uint64_t reservedc0;
    uint64_t reservedc8;
    uint64_t reservedd0;
    uint64_t reservedd8;
    uint64_t reservede0;
    uint64_t reservede8;
    uint64_t reservedf0;
    uint64_t reservedf8;
    uint64_t m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t reserved118;
    uint64_t reserved120;
    Component** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct ValueSearch
{
    bool* hasFadeNodeChild;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

inline VisitResult VisitComponent(Component* component, const ValueSearch* search)
{
    if (component->vtable->getValue(component))
    {
        *search->hasFadeNodeChild = true;
        return Stop;
    }
    return Continue;
}

VisitResult NiNode_ForEachChild_lambda_de1f74cc(NiNode* collection, const ValueSearch* aFunctor)
{
    VisitResult econtinue = Continue;
    for (uint32_t uicurChild = 0; econtinue == Continue && uicurChild < collection->m_kChildren_m_usSize; ++uicurChild)
    {
        Component* pchild = collection->m_kChildren_m_pBase[uicurChild];
        if (pchild)
        {
            econtinue = VisitComponent(pchild, aFunctor);
        }
    }
    return econtinue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_de1f74cc

// @f4 0x1403557a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_9cf8ae9f {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}


struct TESForm {
    void* vtable;          // 0x00
    uint32_t flags;        // 0x08
    uint32_t refCount;     // 0x0C
    uint32_t iFormFlags;        // 0x10
    uint32_t iFormID;       // 0x14
    uint16_t sInGameFormFlags;        // 0x18
    uint8_t cFormType;      // 0x1A
    uint8_t unk1B;         // 0x1B
    uint8_t unk1C[0x4C];   // 0x1C
};

struct TESLevItem : TESForm {
    TESLeveledList leveledList;  // 0x68
};

struct ContainerObject {
    uint64_t unk00;  // 0x00
    TESForm* pObj;   // 0x08
};

class TESContainer {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachContainerObject(Func const& arFunc);

    void* vtable;                 // 0x00
    ContainerObject** pContainerObjectsA;  // 0x08
    uint32_t uiNumContainerObjects;                // 0x10
};

struct FindObjectFunc {
    uint32_t* formID;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        return (form->iFormID == *formID
                || (form->cFormType == 0x38
                    && static_cast<TESLevItem*>(form)->leveledList.HasObject(*formID)))
                   ? BSContainer::Stop
                   : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1403557a0
template <class Func>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(Func const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]->pObj);
        if (result == BSContainer::Stop)
            i = uiNumContainerObjects;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<FindObjectFunc>(FindObjectFunc const&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9cf8ae9f

// @f4 0x140355830  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_17f8f1b3 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int TESObjectWEAP_lambda_17f8f1b3_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && TESObjectWEAP_lambda_17f8f1b3_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_17f8f1b3

// @f4 0x1403558a0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_8c043d91 {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}};
class TESNPC:public TESForm {};class TESObjectWEAP:public TESForm {};
namespace WeaponUtils {bool HasObject(TESNPC&,unsigned);}
class WeaponOwnerMatch {public:TESNPC*& pnpc;TESObjectWEAP*const& apWeaponForm;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(this+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1403558a0
// lambda_8c043d9193f81a921979c7ae59cfeb7c capture equivalent WeaponOwnerMatch.
template<>void TESDataHandler::ForEachFormOfType<WeaponOwnerMatch>(ENUM_FORM_ID type,const WeaponOwnerMatch&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESNPC*npc=static_cast<TESNPC*>(form);
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(npc){
   functor.pnpc=WeaponUtils::HasObject(*npc,functor.apWeaponForm->FormID())?npc:0;
   result=static_cast<BSContainer::ForEachResult>(functor.pnpc==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_8c043d91

// @f4 0x140355940  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_8cecbd2a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int TESObjectWEAP_lambda_8cecbd2a_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && TESObjectWEAP_lambda_8cecbd2a_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_8cecbd2a

// @f4 0x140355a60  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_f4cfbecd {
// TESDataHandler::ForEachFormOfType<<lambda_f4cfbecd6b50c89926aaa3e725d0cecb> >
// src: PC_PDB_2019 0x140355a60
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

class TESForm
{
public:
    char pad[0x14];
    unsigned int formID; // +0x14
};
class TESNPC : public TESForm {};

namespace WeaponUtils { bool HasObject(TESNPC& arNPC, unsigned int auiFormID); }

struct FormArray
{
    TESForm** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    TESForm** begin() { return uiSize == 0 ? NULL : pData; }
    TESForm** end() { return uiSize == 0 ? NULL : pData + uiSize; }
};

// lambda: [&pResult, &pWeapon](TESForm* apForm)
struct Lambda
{
    TESNPC*& rpResult;
    TESForm& rWeapon;
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        TESNPC* pNPC = static_cast<TESNPC*>(apForm);
        if (pNPC)
        {
            rpResult = WeaponUtils::HasObject(*pNPC, rWeapon.formID) ? pNPC : 0;
            return (BSContainer::ForEachResult)(rpResult == 0);
        }
        return BSContainer::Continue;
    }
};

class TESDataHandler
{
public:
    char pad[0x68];
    FormArray formArrays[200]; // +0x68

    void ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda& arFunc);
};

void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const Lambda& arFunc)
{
    FormArray& kArray = formArrays[aeType];
    for (TESForm** it = kArray.begin(), **last = kArray.end(); it != last; ++it)
    {
        if (arFunc(*it) == BSContainer::Stop)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_f4cfbecd

// @f4 0x140355b10  shared/formcomponents/BGSKeywordForm.h:81
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_dcb01f63 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BGSKeyword::GetIndexForTypedKeyword)
class BGSKeyword {
public:
    enum KeywordType {
        KT_6 = 6
    };

    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

// A BSScrapArray<const BGSKeyword*>.
class Unknown_KeywordArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSKeyword* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(const BGSKeyword*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            const BGSKeyword** slot = static_cast<const BGSKeyword**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The capture of the lambda: the list filled.
struct Unknown_Lambda {
    Unknown_KeywordArray& rKeywords;
};

// Adds the keyword to the list when it is a typed keyword of type 6.
inline void Unknown_Visit(const Unknown_Lambda& arFunc, const BGSKeyword* apKeyword)
{
    if (apKeyword && BGSKeyword::GetIndexForTypedKeyword(apKeyword, BGSKeyword::KT_6) != 0xffff) {
        arFunc.rKeywords.Add(apKeyword);
    }
}


// src: PC_PDB_2019 BGSKeywordForm
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual BGSKeyword* Unknown38() const;

    // Calls the function on every keyword of the form and then on the extra keyword.  src: PC_PDB_2019 0x140355b10
    void ForEachKeyword(const Unknown_Lambda& arFunc) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

void BGSKeywordForm::ForEachKeyword(const Unknown_Lambda& arFunc) const
{
    for (uint32_t i = 0; i < uiNumKeywords; ++i) {
        Unknown_Visit(arFunc, pKeywordsA[i]);
    }
    Unknown_Visit(arFunc, Unknown38());
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_lambda_dcb01f63

// @f4 0x140355c40  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_01fbb2e5 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_01fbb2e5(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_01fbb2e5

// @f4 0x140355c60  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_78aefcec {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_78aefcec(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_78aefcec

// @f4 0x140355c80  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct BGSMod_ObjectIndexData {
    uint32_t uiObjectID;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int TESObjectWEAP_lambda_78aefcec_operator_call(void* context, void* record, BGSMod_ObjectIndexData* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(void* object, void* arFunctor)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)arFunctor;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    BGSMod_ObjectIndexData* entries = 0;
    uint32_t i;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (BGSMod_ObjectIndexData*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (i = 0; i < count; ++i)
    {
        BGSMod_ObjectIndexData* entry = &entries[i];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->uiObjectID);
        if (record != 0)
        {
            if (TESObjectWEAP_lambda_78aefcec_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8

// @f4 0x140355d50  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct BSTDataBuffer_1_BSDataBufferHeapAllocator {
    uint8_t* pBuffer;
    uint32_t uiSize;
};

struct Context {
    char* abIgnoreCollections;
    void* arFunctor;
};

struct BGSMod_Attachment_Mod {
    uint8_t pad[0x10];
    uint32_t iFormFlags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    BSTDataBuffer_1_BSDataBufferHeapAllocator* pValues;
};

extern BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int TESObjectWEAP_lambda_8da482c9_operator_call(void* target, BGSMod_Attachment_Mod* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    BSTDataBuffer_1_BSDataBufferHeapAllocator* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->pBuffer;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->uiSize);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        BGSMod_Attachment_Mod* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->abIgnoreCollections || !(static_cast<bool>(object->iFormFlags >> 7 & 1)))) {
                if (!TESObjectWEAP_lambda_8da482c9_operator_call(current->arFunctor, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72

// @f4 0x140355e40  shared/formcomponents/TESLeveledList.h:245
namespace ns_TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf {



TESLeveledList* TESLeveledList_GetFormAsLeveledList(TESForm* item);
int TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf(TESLeveledList* tree, int** key);

int TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf(TESLeveledList* tree, int** arFunc)
{
    int eresult = 1;
    for (uint32_t i = 0; i < tree->ucBaseListCount; i++)
    {
        if (eresult != 1)
        {
            break;
        }
        TESForm* item = tree->pLeveledListA[i].pForm;
        if (item)
        {
            TESLeveledList* plist = TESLeveledList_GetFormAsLeveledList(item);
            if (plist)
            {
                eresult = TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf(plist, arFunc);
            }
            else
            {
                eresult = (tree->pLeveledListA[i].pForm->iFormID != **arFunc) ? 1 : 0;
            }
        }
    }
    return eresult;
}
}   // namespace ns_TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf

// @f4 0x140356380  bshavok/BSConnectPoint.h:404
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSConnectPoint_ForEachParent_lambda_29ed50ab {
#define BSTARRAYHEAP_SPECIAL_MEMBERS


template<class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    const_iterator begin() const {
        const T* result = 0;
        if (size) result = static_cast<const T*>(QBuffer());
        return const_iterator(result);
    }
    const_iterator end() const {
        const T* result = 0;
        if (size) result = static_cast<const T*>(QBuffer()) + size;
        return const_iterator(result);
    }

    template<class Func>
    int ForEach(const Func& functor) const {
        for (const T& item : *this) {
            int result = functor(item);
            if (result != 1) {
                return result;
            }
        }
        return 1;
    }
};

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSConnectPoint {
    class Parent;
    typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

    class Parents : public NiExtraData {
    public:
        BSTArray<ParentPtr> parents;
    };

    template<class Func>
    bool ForEachParent(NiAVObject* apObject, const Func& arFunc);
}

class ParentVisitor;
extern int TESObjectWEAP_lambda_29ed50ab_operator_call(const ParentVisitor* visitor, const BSConnectPoint::ParentPtr& parent);

class ParentVisitor {
public:
    int operator()(const BSConnectPoint::ParentPtr& parent) const { return TESObjectWEAP_lambda_29ed50ab_operator_call(this, parent); }
    void* apNode;
    void* bfoundCasingConnect;
    void* shellTranslate;
    void* shellRotate;
};

extern BSFixedString BSConnectPoint_Parents_TagS;

// src: PC_PDB_2019 0x140356380
template<>
bool BSConnectPoint::ForEachParent<ParentVisitor>(NiAVObject* apObject, const ParentVisitor& arFunc)
{
    bool found = false;
    const Parents* parents = apObject ? static_cast<Parents*>(apObject->GetExtraData(BSConnectPoint_Parents_TagS)) : 0;
    if (parents) {
        ParentVisitor func = arFunc;
        parents->parents.ForEach(func);
        found = true;
    }
    return found;
}

}   // namespace ns_BSConnectPoint_ForEachParent_lambda_29ed50ab
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140356420  shared/formcomponents/BGSMod_Container.h:312
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_62943b9f {
struct TableEntry {
    uint64_t Data;
    uint64_t unk08;
};

int TESObjectWEAP_lambda_62943b9f_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(RecordTable* table, void* arFunctor)
{
    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t i = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (i >= count)
            break;
        result = TESObjectWEAP_lambda_62943b9f_operator_call(arFunctor, &entries[i]);
        ++i;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_62943b9f

// @f4 0x1403564d0  shared/formcomponents/BGSMod_Container.h:269
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fb832080 {
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}


class TESLevItem : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    TESLeveledList kLeveledList;
};

namespace BGSMod {
    namespace Property {
        struct Mod {
            TESForm* pForm;
            unsigned int uiData;
            unsigned int uiPad;

            TESForm* QForm() const { return pForm; }
        };
    }

    class Container {
    public:
        uint8_t* pBuffer;
        unsigned int uiSize;

        uint8_t* GetHeaders() const {
            return pBuffer ? (pBuffer + uiSize) : 0;
        }

        template <class T>
        unsigned int GetBuffer(unsigned char aucID, T*& arArray) const {
            uint8_t* pEntry = GetHeaders();
            if (pEntry) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 2; ++i) {
                    uint8_t ucType = pEntry[3];
                    if (ucType == aucID) {
                        arArray = reinterpret_cast<T*>(pBuffer + uiOffset);
                        return (*reinterpret_cast<unsigned int*>(pEntry) >> 4) & 0xFFFFF;
                    }
                    if (ucType == 0xFF) {
                        break;
                    }
                    uiOffset += *reinterpret_cast<unsigned int*>(pEntry) & 0xFFFFFF;
                    pEntry += 4;
                }
            }
            arArray = 0;
            return 0;
        }

        template <class Functor>
        BSContainer::ForEachResult ForEachPropertyMod(const Functor& arFunctor);
    };
}

struct WeaponModHasFormFunctor {
    bool& bFound;
    unsigned int& uiFormID;

    BSContainer::ForEachResult operator()(const BGSMod::Property::Mod& arMod) const {
        TESForm* pForm = ((arMod.uiData & 0xE000) == 0x8000) ? arMod.QForm() : 0;
        bFound = pForm &&
            (pForm->GetFormID() == uiFormID ||
             (pForm->cFormType == 0x38 && static_cast<TESLevItem*>(pForm)->kLeveledList.HasObject(uiFormID)));
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1403564d0
template <>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod<WeaponModHasFormFunctor>(
    const WeaponModHasFormFunctor& arFunctor) {
    BGSMod::Property::Mod* pMods;
    unsigned int uicount = GetBuffer<BGSMod::Property::Mod>(1, pMods);
    BSContainer::ForEachResult eres = BSContainer::Continue;
    unsigned int i = 0;
    while (eres == BSContainer::Continue) {
        if (i >= uicount) {
            break;
        }
        eres = arFunctor(pMods[i]);
        ++i;
    }
    return eres;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fb832080

// @f4 0x140356700  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")
namespace ns_TESForm_InitItemTT_BGSAimModel_TESForm_DefaultFormIDResolver_BGSAimModel {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSAimModel_DEFINED
#define F4_FORM_REFERENCE_BGSAimModel_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSAimModel_TESForm_DefaultFormIDResolver_BGSAimModel(FormReference<BGSAimModel>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSAimModel*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSAimModel_TESForm_DefaultFormIDResolver_BGSAimModel
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")

// @f4 0x140356780  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSZoomData_TESForm_DefaultFormIDResolver_BGSZoomData {

struct PluginFile;

union ZoomDataReference
{
    uint32_t formId;
    BGSZoomData* data;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
PluginFile* TESForm_GetFile(TESForm* owner, int32_t masterIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);

bool TESForm_InitItemTT_BGSZoomData_TESForm_DefaultFormIDResolver_BGSZoomData(ZoomDataReference* apData, uint32_t* auiID, TESForm* apOwner)
{
    *auiID = apData->formId;
    if (*auiID && apOwner)
    {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(*auiID);
        BGSZoomData* zoom = dynamic_cast<BGSZoomData*>(form);
        const bool found = zoom != 0 ? true : false;
        apData->data = zoom;
        return found;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSZoomData_TESForm_DefaultFormIDResolver_BGSZoomData

// @f4 0x140356800  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")
namespace ns_TESForm_InitItemTT_TESAmmo_TESForm_DefaultFormIDResolver_TESAmmo {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESAmmo_DEFINED
#define F4_FORM_REFERENCE_TESAmmo_DEFINED
class TESAmmo : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESAmmo_TESForm_DefaultFormIDResolver_TESAmmo(FormReference<TESAmmo>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESAmmo*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_TESAmmo_TESForm_DefaultFormIDResolver_TESAmmo
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")

// @f4 0x140356880  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")
namespace ns_TESForm_InitItemTT_TESLevItem_TESForm_DefaultFormIDResolver_TESLevItem {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESLevItem_DEFINED
#define F4_FORM_REFERENCE_TESLevItem_DEFINED
class TESLevItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESLevItem_TESForm_DefaultFormIDResolver_TESLevItem(FormReference<TESLevItem>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESLevItem*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_TESLevItem_TESForm_DefaultFormIDResolver_TESLevItem
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")

// @f4 0x140356900  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect {
struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
  bool operator<=(const SubgraphIdentifier &other) const { return ulIdentifier <= other.ulIdentifier; }
  bool operator==(const SubgraphIdentifier &other) const { return ulIdentifier == other.ulIdentifier; }
};
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                       BSTScrapSet<SubgraphIdentifier>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    SubgraphScrapTree;

template <>
class BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                     BSTScrapSet<SubgraphIdentifier>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef SubgraphIdentifier Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_SubgraphIdentifier(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_SubgraphIdentifier(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PC_PDB_2019 0x140356900
template <>
bool SubgraphScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned uiused = apNode->size;
  unsigned uileft = 0, hi = uiused;
  while (uileft < hi) {
    const unsigned mid = (uileft + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      uileft = mid + 1;
  }
  if (hi < uiused && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Node *pnextNode = apNode->children[hi];
  EntryAccum accum;
  accum.right = 0;
  if (pnextNode) {
    bool ok = InsertEntry(pnextNode, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (uiused < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_SubgraphIdentifier(hi, uiused);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = uiused + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_SubgraphIdentifier(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_SubgraphIdentifier(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect

// @f4 0x140356c10  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet {
struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, SubgraphIdentifier const &arKey, SubgraphIdentifier const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> SubgraphTree;
template <>
class BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier, BSTScrapSet<SubgraphIdentifier>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<SubgraphIdentifier>::Entry Entry;
    struct Node {
        Entry keys[6];
        Node *children[7];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const SubgraphIdentifier &arKey, const SubgraphIdentifier &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x140356c10
bool SubgraphTree::InsertEntry(Node *&arpNode, const SubgraphIdentifier &arKey, const SubgraphIdentifier &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    EntryAccum accum;
    Node *pnode = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool bresult = BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect(this, pnode, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 6;
        }
        root->size = 1;
        root->children[0] = pnode;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet

// @f4 0x140356d10  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy {
    char field_00[0xc];
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet(BSTBTreePolicy* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier(BSTBTreePolicy* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->pRoot) {
        Node* node = pool->pAvailNodes;
        if (node) {
            pool->pAvailNodes = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 6;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet(pool, &pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier

// @f4 0x140356db0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_WeaponFiredEvent_ArrayEqualFunctor {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WeaponFiredEvent>*, BSTEventSink<WeaponFiredEvent>*>: tells whether two items are the same.
struct BSTEventSinkWeaponFiredEventEqualFunctor {
    bool operator()(const BSTEventSinkWeaponFiredEvent* a, const BSTEventSinkWeaponFiredEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_WeaponFiredEvent_ArrayEqualFunctor(BSTEventSinkWeaponFiredEventPtrArray& arArray, BSTEventSinkWeaponFiredEvent*& arValue, BSTEventSinkWeaponFiredEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWeaponFiredEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_WeaponFiredEvent_ArrayEqualFunctor

// @f4 0x140356e10  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_WeaponFiredEvent {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_WeaponFiredEvent(BSTEventSinkWeaponFiredEventPtrArray& arArray, BSTEventSinkWeaponFiredEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_WeaponFiredEvent

// @f4 0x140356e70  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_MELEE_ATTACK_SPEED {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_MELEE_ATTACK_SPEED(layout::BSTScatterTableBase_unsigned_int_MELEE_ATTACK_SPEED* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(reinterpret_cast<unsigned char*>(table) + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(&table->pTable);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t uisize = counts.capacity; uisize--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MELEE_ATTACK_SPEED
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140356f30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* BSTScatterTableKernel_GetNewEntry_MELEE_ATTACK_SPEED(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* entry, BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* next, const uint32_t* key, const uint32_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* start, const uint32_t* key)
{
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* freeEntry = BSTScatterTableKernel_GetNewEntry_MELEE_ATTACK_SPEED(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(freeEntry, phead->pNext, aKey, aValue);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
                        pcoll->pNext = freeEntry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor

// @f4 0x1403570a0  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_NoOpFunctor

// @f4 0x1403570c0  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(void* map, void* table, uint32_t hash, uint32_t* key, uint64_t a3, uint64_t a4);
void BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

// BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableKernel: insert with retry after growing.
void BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableKernel(Map* map, uint32_t* key, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(map, map->pTable, h, key, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(map);
    }
}

// @f4 0x140357260  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_37800fb6_unsigned_int {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, int, int, int) throw();

struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct TESObjectWEAP_RangedData {
    void* pad00;
    uint32_t pad08;
    float fFiringRumbleLeftMotorStrength;
    float fFiringRumbleRightMotorStrength;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint8_t pad2c;
    uint8_t pad2d[3];
};

struct TESObjectWEAP_InstanceData {
    char pad00[0x98];
    TESObjectWEAP_RangedData* pRangedData;
};

struct SetRangedDataLambda {
    uint8_t dummy;
};

void SetRangedData_lambda_37800fb6_unsigned_int(SetRangedDataLambda const& arSetValueFunc, TESObjectWEAP_InstanceData& arData, unsigned int aDefaultValue, unsigned int aSetValue)
{
    if (aSetValue != aDefaultValue && arData.pRangedData == 0)
    {
        ScopedMemoryContext context(0x62);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        TESObjectWEAP_RangedData* ranged = (TESObjectWEAP_RangedData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x30, 0, 0);
        if (ranged)
        {
            ranged->pad00 = 0;
            ranged->pad08 = 0;
            ranged->fFiringRumbleLeftMotorStrength = 0.5f;
            ranged->fFiringRumbleRightMotorStrength = 1.0f;
            *(uint64_t*)((uint8_t*)ranged + 0x14) = 0x3ea8f5c3;
            ranged->pad1c = 0;
            *(uint64_t*)((uint8_t*)ranged + 0x20) = 0x3e800000;
            ranged->pad28 = 0;
            ranged->pad2c = 1;
        }
        else
        {
            ranged = 0;
        }
        arData.pRangedData = ranged;
    }
    if (arData.pRangedData)
    {
        *(uint32_t*)((uint8_t*)arData.pRangedData + 0x24) = aSetValue;
    }
}
}   // namespace ns_SetRangedData_lambda_37800fb6_unsigned_int

// @f4 0x140357580  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_74d39317_unsigned_char {
struct MemoryManager;
class BGSProjectile;

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

struct RangedData
{
    RangedData()
        : pOverrideProjectile(0), fOverrideRange(0.0f), fZoomFOVMult(0.5f), fRangeMult(1.0f),
          fMinConeDegrees(0.33f), uiNumProjectiles(0), uiAmmoUsed(0), fSightedTransition(0.25f),
          fRecoilHipMult(0.0f), uiFlags(0), cNumProjectiles(1)
    {
    }

    BGSProjectile* pOverrideProjectile; // 0x00
    float fOverrideRange;               // 0x08
    float fZoomFOVMult;                 // 0x0c
    float fRangeMult;                   // 0x10
    float fMinConeDegrees;              // 0x14
    uint32_t uiNumProjectiles;          // 0x18
    uint32_t uiAmmoUsed;                // 0x1c
    float fSightedTransition;           // 0x20
    float fRecoilHipMult;               // 0x24
    uint32_t uiFlags;                   // 0x28
    uint8_t cNumProjectiles;            // 0x2c
};

inline void* AllocateRangedData(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct TESObjectWEAP_InstanceData
{
    char header[0x98];
    RangedData* pRangedData; // 0x98
};

// Stores the projectile count into the ranged data.
struct SetProjectileCount
{
    void operator()(RangedData& arData, uint8_t aValue) const { arData.cNumProjectiles = aValue; }
};

// Creates the weapon's ranged data when a non-default value is set, then applies the value through the setter.
void SetRangedData_lambda_74d39317_unsigned_char(const SetProjectileCount& arSetValueFunc, TESObjectWEAP_InstanceData& arData, uint8_t aDefaultValue, uint8_t aSetValue)
{
    if (aSetValue != aDefaultValue && !arData.pRangedData)
    {
        AllocationContextScope scope;
        scope.Enter(0x62);
        void* memory = AllocateRangedData(sizeof(RangedData));
        arData.pRangedData = memory ? new (memory) RangedData : 0;
        scope.Leave();
    }
    if (arData.pRangedData)
    {
        arSetValueFunc(*arData.pRangedData, aSetValue);
    }
}
}   // namespace ns_SetRangedData_lambda_74d39317_unsigned_char

// @f4 0x140357790  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_9a19d451_BGSProjectile {
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

struct MemoryContextGuard {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

inline void* AllocateGameMemory(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class BGSProjectile;

struct RangedData {
    BGSProjectile* pOverrideProjectile;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    uint8_t cNumProjectiles;
    uint8_t pad2D;
    uint16_t pad2E;

    void Init() {
        pOverrideProjectile = 0;
        unk08 = 0.0f;
        unk0C = 0.5f;
        unk10 = 1.0f;
        unk14 = 0.33f;
        unk18 = 0.0f;
        unk1C = 0.0f;
        unk20 = 0.25f;
        unk24 = 0.0f;
        unk28 = 0.0f;
        cNumProjectiles = 1;
    }
};

struct TESObjectWEAP_InstanceData {
    uint64_t unk00[19];
    RangedData* pRangedData;
};

struct SetProjectileFunctor {
    void operator()(RangedData& data, BGSProjectile* value) const {
        data.pOverrideProjectile = value;
    }
};

// src: PC_PDB_2019 0x140357790
void SetRangedData_lambda_9a19d451_BGSProjectile(const SetProjectileFunctor& arSetValueFunc, TESObjectWEAP_InstanceData& arData, BGSProjectile* aDefaultValue, BGSProjectile* aSetValue) {
    if (aSetValue != aDefaultValue && !arData.pRangedData) {
        MemoryContextGuard guard;
        guard.Enter(0x62);
        RangedData* mem = static_cast<RangedData*>(AllocateGameMemory(sizeof(RangedData)));
        if (mem) {
            mem->Init();
        } else {
            mem = 0;
        }
        arData.pRangedData = mem;
        guard.Leave();
    }
    if (arData.pRangedData) {
        arSetValueFunc(*arData.pRangedData, aSetValue);
    }
}
}   // namespace ns_SetRangedData_lambda_9a19d451_BGSProjectile

// @f4 0x140357890  shared/tesforms/objects/TESObjectWEAP.cpp:2117
namespace ns_SetRangedData_lambda_bd6032ff_WEAPON_RUMBLE_PATTERN {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

class BGSProjectile;

// src: modding community (TESObjectWEAP::RangedData), defaults from its constructor
class TESObjectWEAP
{
public:
    struct RangedData
    {
        RangedData()
            : pOverrideProjectile(0),
              fFireSeconds(0.0f),
              fFiringRumbleLeftMotorStrength(0.5f),
              fFiringRumbleRightMotorStrength(1.0f),
              fFiringRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              fRumblePeriod(0),
              eRumblePattern(0),
              cNumProjectiles(1)
        {
        }

        static void* operator new(size_t size)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
        }
        static void operator delete(void* block);

        BGSProjectile* pOverrideProjectile;   // +0x00
        float fFireSeconds;                   // +0x08
        float fFiringRumbleLeftMotorStrength;       // +0x0c
        float fFiringRumbleRightMotorStrength;      // +0x10
        float fFiringRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t fRumblePeriod;              // +0x24
        uint32_t eRumblePattern;             // +0x28
        uint8_t cNumProjectiles;             // +0x2c
    };

};

enum WEAPON_RUMBLE_PATTERN
{
    RUMBLE_CONSTANT = 0
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData, only the field used here)
struct TESObjectWEAP_InstanceData
{
    char m_unk00[0x98];
    TESObjectWEAP::RangedData* pRangedData;   // +0x98
};

// stands in for the lambda of the caller: stores the rumble pattern
struct SetRumblePatternFunc
{
    void operator()(TESObjectWEAP::RangedData& arRangedData, WEAPON_RUMBLE_PATTERN aValue) const { arRangedData.eRumblePattern = aValue; }
};

// src: PC_PDB_2019 0x140357890 (`anonymous namespace'::SetRangedData<lambda, WEAPON_RUMBLE_PATTERN>)
void SetRangedData_lambda_bd6032ff_WEAPON_RUMBLE_PATTERN(const SetRumblePatternFunc& arSetValueFunc, TESObjectWEAP_InstanceData& arData, WEAPON_RUMBLE_PATTERN aDefaultValue, WEAPON_RUMBLE_PATTERN aSetValue)
{
    if (aSetValue != aDefaultValue && !arData.pRangedData)
    {
        MemoryContextScope scope(0x62);
        arData.pRangedData = new TESObjectWEAP::RangedData;
    }
    if (arData.pRangedData)
        arSetValueFunc(*arData.pRangedData, aSetValue);
}
}   // namespace ns_SetRangedData_lambda_bd6032ff_WEAPON_RUMBLE_PATTERN

// @f4 0x140357bb0  bsmain/bsnodevisitation.h:55
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_addf6805 {
// BSVisit_TraverseScenegraphNodes_lambda_addf6805: walks a scene graph depth first. Each node is handed to TESObjectWEAP_lambda_addf6805_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** m_pBase;
    uint8_t unknown010[0x2];
    uint16_t m_usSize;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray m_kChildren;
};


uint32_t TESObjectWEAP_lambda_addf6805_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_addf6805(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* pnode = ap3D->IsNode();
        if (pnode)
        {
            result = TESObjectWEAP_lambda_addf6805_operator_call(visitor, pnode);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t icount = pnode->m_kChildren.m_usSize;
                for (uint32_t i = 0; i < icount && result != 1; ++i)
                {
                    NiAVObject* pthing = pnode->m_kChildren.m_pBase[i];
                    if (pthing)
                        result = BSVisit_TraverseScenegraphNodes_lambda_addf6805(pthing, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_addf6805

// @f4 0x140357c70  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_d3dcc050 {
// BSVisit_TraverseScenegraphNodes_lambda_d3dcc050: walks a scene graph depth first. Each node is handed to TESObjectWEAP_lambda_d3dcc050_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** m_pBase;
    uint8_t unknown010[0x2];
    uint16_t m_usSize;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray m_kChildren;
};


uint32_t TESObjectWEAP_lambda_d3dcc050_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_d3dcc050(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* pnode = ap3D->IsNode();
        if (pnode)
        {
            result = TESObjectWEAP_lambda_d3dcc050_operator_call(visitor, pnode);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t icount = pnode->m_kChildren.m_usSize;
                for (uint32_t i = 0; i < icount && result != 1; ++i)
                {
                    NiAVObject* pthing = pnode->m_kChildren.m_pBase[i];
                    if (pthing)
                        result = BSVisit_TraverseScenegraphNodes_lambda_d3dcc050(pthing, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_d3dcc050

// @f4 0x140357d50  bsmain/bspointerhandlesmartpointer.h:79
extern "C" {
    void BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_TESObjectWEAP(void* param1, void* param2);
}

struct TargetObject {
    void* m_pObject;
};

TargetObject* BSPointerHandleSmartPointer_ctor_TESObjectWEAP(TargetObject* self, void* unk_arg1) {
    self->m_pObject = nullptr;
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_TESObjectWEAP(unk_arg1, self);
    return self;
}

// @f4 0x140357d80  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_NiPointer_Projectile_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_NiPointer_Projectile_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_NiPointer_Projectile_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357df0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPoint2_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class BSScrapArray_NiPoint2 {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSScrapArray_NiPoint2* BSScrapArray_NiPoint2_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSScrapArray_NiPoint2* BSScrapArray_NiPoint2::BSScrapArray_NiPoint2_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiPoint2_ctor

// @f4 0x140357e20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140357e40  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357eb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class BSTArray_NiPoint2_BSScrapArrayAllocator {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSTArray_NiPoint2_BSScrapArrayAllocator* BSTArray_NiPoint2_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSTArray_NiPoint2_BSScrapArrayAllocator* BSTArray_NiPoint2_BSScrapArrayAllocator::BSTArray_NiPoint2_BSScrapArrayAllocator_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_ctor

// @f4 0x140357f20  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_WeaponFiredEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct BSTEventSource_WeaponFiredEvent {
    EventLockState mLock;
    EventSinkList pSinksA;
    EventSinkList pPendingRegistersA;
    EventSinkList pPendingUnregistersA;
    int8_t cNotifying;

    void Initialize()
    {
        mLock.Reset();
        pSinksA.Initialize();
        pPendingRegistersA.Initialize();
        pPendingUnregistersA.Initialize();
        cNotifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
BSTEventSource_WeaponFiredEvent* BSTEventSource_WeaponFiredEvent_ctor(BSTEventSource_WeaponFiredEvent* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140358100  shared/tesforms/objects/TESObject.h:147
namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESObjectWEAP_43_vftable[];
extern unsigned char ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_vftable[];

uint64_t ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_ctor(uint64_t self, uint64_t apName, uint64_t apBridge)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESObjectWEAP_43_vftable);
    IFormFactory_RegisterFormFactory(0x2b, self);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x10) = apBridge;
    return self;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_ctor

// @f4 0x140358150  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_ctor {

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectWEAP, 43>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(43, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectWEAP_43_ctor

// @f4 0x140358280
namespace ns_TESObjectWEAP_Data_ctor {
extern char TESObjectWEAP_Data_vftable;

void TESObjectWEAP_InstanceData_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESObjectWEAP_Data_ctor(VtableObject* object)
{
    TESObjectWEAP_InstanceData_ctor(object);
    object->vtable = &TESObjectWEAP_Data_vftable;
    return object;
}
}   // namespace ns_TESObjectWEAP_Data_ctor

// @f4 0x1403582c0  bscore/bstscrapset.h:24
namespace ns_BSTScrapSet_Entry_ctor_SubgraphIdentifier {
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* apThis);

void* BSTScrapSet_Entry_ctor_SubgraphIdentifier(void* apThis)
{
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(apThis);
	return apThis;
}
}   // namespace ns_BSTScrapSet_Entry_ctor_SubgraphIdentifier

// @f4 0x140358310  bscore/bstbtree.h:135
namespace ns_BSTBTreePolicy_EntryAccum_ctor_SubgraphIdentifier {
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*);

void* BSTBTreePolicy_EntryAccum_ctor_SubgraphIdentifier(void* apArg1)
{
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_SubgraphIdentifier

// @f4 0x140358370
namespace ns_BSScrapArray_NiPoint2_dtor {
struct NiPoint2;  // NiPoint2
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NiPoint2, BSScrapArrayAllocator>
struct NiPoint2ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NiPoint2_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiPoint2ArrayScrap::BSScrapArray_NiPoint2_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NiPoint2_dtor

// @f4 0x1403583a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWeaponFiredEventPtrArray::BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1403583e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct NiPointer_Projectile {
    RefCounted* m_pObject;
};

struct BSTArray_NiPointer_Projectile_BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    NiPointer_Projectile* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    uint32_t iSize;
};

extern "C" void BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_dtor(BSTArray_NiPointer_Projectile_BSScrapArrayAllocator* self)
{
    NiPointer_Projectile* data = self->pBuffer;
    if (data != nullptr) {
        uint32_t size = self->iSize;
        if (size != 0) {
            NiPointer_Projectile* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                RefCounted* obj = p->m_pObject;
                if (obj != nullptr) {
                    RefCounted* inner = reinterpret_cast<RefCounted*>(
                        reinterpret_cast<uint8_t*>(obj) + 0x20);
                    long prev = _InterlockedExchangeAdd(&inner->refCount, -1);
                    if ((prev - 1) & 0x3ff) {
                    } else {
                        FUN_VTABLE_DTOR dtor =
                            reinterpret_cast<FUN_VTABLE_DTOR>(inner->vtable[1]);
                        dtor(inner);
                    }
                }
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->iSize = 0;
    }
    BSTArrayBase_dtor(&self->iSize);
}
}   // namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_dtor

// @f4 0x140358460  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_dtor {
struct BSTArray_NiPoint2_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiPoint2_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_NiPoint2_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_NiPoint2_BSScrapArrayAllocator::BSTArray_NiPoint2_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_dtor

// @f4 0x1403584c0
namespace ns_BSTEventSource_WeaponFiredEvent_dtor {
struct WeaponFiredEventSink;  // BSTEventSink<WeaponFiredEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct WeaponFiredEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<WeaponFiredEvent>
struct BSTEventSource_WeaponFiredEvent {
    BSSpinLock mLock;
    WeaponFiredEventSinkPtrArray pSinksA;
    WeaponFiredEventSinkPtrArray pPendingRegistersA;
    WeaponFiredEventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_WeaponFiredEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_WeaponFiredEvent::BSTEventSource_WeaponFiredEvent_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_dtor

// @f4 0x140358590  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_MELEE_ATTACK_SPEED(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED(layout::BSTScatterTableBase_unsigned_int_MELEE_ATTACK_SPEED* self) {
    uint8_t* table = reinterpret_cast<uint8_t*>(self->pTable);
    if (table != nullptr) {
        uint32_t i = self->uiSize;
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_MELEE_ATTACK_SPEED(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(self->pTable);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
        return;
    }
    self->uiSize = 0;
    self->uiFree = 0;
    self->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED

// @f4 0x1403586b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_dtor {


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(43);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectWEAP_43_dtor

// @f4 0x140358760
namespace ns_TESObjectWEAP_Data_dtor {
extern void* TESObjectWEAP_InstanceData_vftable[];
void TESObjectWEAP_InstanceData_Clear(void* apThis);
void TBO_InstanceData_dtor(void* apThis);

void TESObjectWEAP_Data_dtor(void** apThis)
{
	*apThis = TESObjectWEAP_InstanceData_vftable;
	TESObjectWEAP_InstanceData_Clear(apThis);
	TBO_InstanceData_dtor(apThis);
}
}   // namespace ns_TESObjectWEAP_Data_dtor

// @f4 0x1403587b0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_Projectile_operator_assign_TESObjectWEAP {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct NiRefObject {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, NiRefObject {
};

struct NiPointer_Projectile {
    RefObject* m_pObject;

    NiPointer_Projectile* NiPointer_Projectile_operator_assign_TESObjectWEAP(RefObject* rhs);
};

NiPointer_Projectile* NiPointer_Projectile::NiPointer_Projectile_operator_assign_TESObjectWEAP(RefObject* apObject)
{
    RefObject* prev = this->m_pObject;
    if (prev != apObject) {
        if (apObject != 0) {
            _InterlockedIncrement(&apObject->refCount);
        }
        this->m_pObject = apObject;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace ns_NiPointer_Projectile_operator_assign_TESObjectWEAP

// @f4 0x140358810
namespace ns_TESObjectWEAP_Data_operator_assign {
void TESObjectWEAP_InstanceData_operator_assign(void* apThis);

void* TESObjectWEAP_Data_operator_assign(void* apThis)
{
	TESObjectWEAP_InstanceData_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_TESObjectWEAP_Data_operator_assign

// @f4 0x140358890  shared/tesforms/objects/BGSMod_Bridge.h:326
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectWEAP {
struct Entry { char pad00[0x10]; const char* pName; };   // the members used here

extern int (*imp_stricmp)(const char *, const char *);

bool BGSMod_Property_Bridge_Entry_operator_eq_TESObjectWEAP(const Entry* object, const char *apName) {
  const char *first = object->pName;
  return first && apName ? imp_stricmp(first, apName) == 0 : false;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectWEAP

// @f4 0x1403588e0  shared/tesforms/objects/TESObjectWEAP.h:204
namespace ns_TESObjectWEAP_RangedData_operator_ne {
unsigned char TESObjectWEAP_RangedData_operator_eq();

bool TESObjectWEAP_RangedData_operator_ne()
{
    unsigned char result = TESObjectWEAP_RangedData_operator_eq();
    return result == 0;
}
}   // namespace ns_TESObjectWEAP_RangedData_operator_ne

// @f4 0x1403589c0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSAimModel_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSAimModel.
BGSAimModel* TESForm_DefaultFormIDResolver_BGSAimModel_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSAimModel*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSAimModel_operator_call

// @f4 0x1403589f0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSZoomData_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSZoomData.
BGSZoomData* TESForm_DefaultFormIDResolver_BGSZoomData_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSZoomData*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSZoomData_operator_call

// @f4 0x140358a20  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESAmmo_operator_call {
// src: RTTI
class TESAmmo : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESAmmo.
TESAmmo* TESForm_DefaultFormIDResolver_TESAmmo_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESAmmo*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESAmmo_operator_call

// @f4 0x140358a50  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESLevItem_operator_call {
// src: RTTI
class TESLevItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESLevItem.
TESLevItem* TESForm_DefaultFormIDResolver_TESLevItem_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESLevItem*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESLevItem_operator_call

// @f4 0x140358a90  shared/tesforms/objects/BGSMod_Bridge.h:298
extern "C" void BGSMod_Property_Bridge_Entry_operator_call_TESObjectWEAP(void* self, void* arData, void* arMod, void* apObj, uint8_t acRank)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(arData, arMod, apObj, acRank);
    }
}

// @f4 0x140358ba0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MELEE_ATTACK_SPEED {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, MELEE_ATTACK_SPEED>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* BSTScatterTableEntry_scalar_deleting_dtor_MELEE_ATTACK_SPEED(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED* BSTScatterTableEntry_unsigned_int_MELEE_ATTACK_SPEED::BSTScatterTableEntry_scalar_deleting_dtor_MELEE_ATTACK_SPEED(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MELEE_ATTACK_SPEED

// @f4 0x140358bf0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteBoundObjectFormFactory_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteBoundObjectFormFactory_scalar_deleting_dtor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358c60
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteFormFactory_TESObjectWEAP_43_scalar_deleting_dtor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectWEAP_43_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358cd0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectWEAP;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectWEAP, 43>* ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_scalar_deleting_dtor(ConcreteFormFactory<TESObjectWEAP, 43>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectWEAP, 43>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectWEAP_43_12_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140358d40
namespace ns_NiPointer_Projectile_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class NiRefObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Target
{
    char pad00[0x20];
    NiRefObject counted;  // 0x20
};

struct Ref
{
    ~Ref()
    {
        if (ptr)
        {
            NiRefObject* c = &ptr->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    Target* ptr;
};

struct Holder
{
    static void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }

    void* NiPointer_Projectile_scalar_deleting_dtor(uint32_t flags);

    Ref ref;
};

void* Holder::NiPointer_Projectile_scalar_deleting_dtor(uint32_t flags)
{
    this->~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_NiPointer_Projectile_scalar_deleting_dtor

// @f4 0x140358dc0
namespace ns_TESObjectWEAP_Data_scalar_deleting_dtor {
void TESObjectWEAP_InstanceData_Clear(void* object);
extern const void* const TESObjectWEAP_InstanceData_vftable[];
void TBO_InstanceData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI TESObjectWEAPData; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESObjectWEAPData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = TESObjectWEAP_InstanceData_vftable;
    TESObjectWEAP_InstanceData_Clear(object);
    TBO_InstanceData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESObjectWEAP_Data_scalar_deleting_dtor

// @f4 0x140358e30
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_SubgraphIdentifier {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_SubgraphIdentifier(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_SubgraphIdentifier

// @f4 0x140358e80
namespace ns_TESObjectWEAP_InstanceData_scalar_deleting_dtor {
void TESObjectWEAP_InstanceData_Clear(void* object);
extern const void* const TESObjectWEAP_InstanceData_vftable[];
void TBO_InstanceData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI TESObjectWEAPInstanceData; REASONED destroys the object and conditionally releases its storage.
void* DeleteTESObjectWEAPInstanceData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = TESObjectWEAP_InstanceData_vftable;
    TESObjectWEAP_InstanceData_Clear(object);
    TBO_InstanceData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESObjectWEAP_InstanceData_scalar_deleting_dtor

// @f4 0x140358ef0
namespace ns_TESObjectWEAP_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectWEAP_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectWEAP_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectWEAP_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectWEAP_scalar_deleting_dtor

// @f4 0x140358f70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Add

// @f4 0x140358fd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add {
uint32_t BSTArrayBase_AddUninitialized( void* base, void* functor, uint32_t capacity, uint32_t elemSize );


template <class T>
struct ScrapArray : BSScrapArrayAllocator // src: reasoned
{
    BSTArrayBase base;

    uint32_t BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add( const T& item );
};

template <class T>
uint32_t ScrapArray<T>::BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add( const T& aValue )
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor( this );
    uint32_t iindex = BSTArrayBase_AddUninitialized( &base, &functor, capacity, sizeof( T ) );
    if ( iindex != static_cast<uint32_t>( -1 ) )
    {
        T* entries = static_cast<T*>( data );
        new ( &entries[iindex] ) T( aValue );
    }
    return iindex;
}

template struct ScrapArray<uint64_t>;
}   // namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add

// @f4 0x140359040  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_WeaponFiredEvent {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWeaponFiredEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWeaponFiredEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_WeaponFiredEvent

// @f4 0x140359080  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_AddUninitialized {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectWEAPPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectWEAP*));
}
}   // namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403590c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_AddUninitialized {
struct NiPointerProjectile;  // NiPointer<Projectile>
class ScrapHeap;

// BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>
struct NiPointerProjectileArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerProjectileArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Projectile>) */);
}
}   // namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140359100  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_SubgraphIdentifier {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t Entry;
    uint64_t pNode;
};

struct BSTBTreePolicy_Node
{
    uint64_t Entries[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_SubgraphIdentifier(Output* output, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->Entries[auiIndex], 8);
    output->pNode = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_SubgraphIdentifier

// @f4 0x140359150  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_MELEE_ATTACK_SPEED {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MELEE_ATTACK_SPEED(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MELEE_ATTACK_SPEED

// @f4 0x1403591a0  shared/tesforms/objects/BGSMod_Bridge.h:105
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_BGSObjectInstanceExtra {
struct InstanceData
{
    virtual void unknown000();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual void GetValue();
    virtual void GetHealth();
    virtual void GetColorRemappingIndex();
    virtual void PostAttach3D();
    virtual void PostApplyMods(void* value);
};

struct ArgList
{
    void* apData;
    void* apObj;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9(void* context, ArgList* args, void* value, bool flag);

void BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_BGSObjectInstanceExtra(void* owner, InstanceData* apData, void* arExtra, void* apObj)
{
    ArgList args;
    args.apData = &apData;
    args.apObj = &apObj;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9(arExtra, &args, apObj, true);
    if (apData != 0)
        apData->PostApplyMods(apObj);
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_BGSObjectInstanceExtra

// @f4 0x140359200  shared/tesforms/objects/BGSMod_Bridge.h:127
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_Mod {
extern "C" unsigned char BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

typedef void(__fastcall* SetFunc)(void*, const void*, const void*, unsigned char);

// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods  // src: PDB 1.10.155
void BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_Mod(void* apThis, void* apData, const char* aModA,
                   const void* apObj, unsigned int auiCount)
{
    unsigned int count = auiCount;
    const void* obj = apObj;
    if (count != 0)
    {
        for (__int64 i = count; i != 0; --i)
        {
            unsigned int target = *(const unsigned int*)(aModA + 8);
            target &= 0x7ff;
            if (target < 0x5f)
            {
                unsigned __int64 index = (unsigned __int64)target * 6;
                SetFunc setter = ((SetFunc*)BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA)[index];
                if (setter != nullptr)
                    setter(apData, aModA, obj, 1);
            }
            aModA += 16;
        }
    }
    if (apData != nullptr)
    {
        void** vtable = *(void***)apData;
        ((void(__fastcall*)(void*, const void*))vtable[0x12])(apData, obj);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_Mod

// @f4 0x1403592b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponFiredEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Clear
